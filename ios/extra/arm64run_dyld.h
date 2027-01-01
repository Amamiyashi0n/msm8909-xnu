#ifndef ARM64RUN_DYLD_H
#define ARM64RUN_DYLD_H

/*
 * Freestanding Mach-O-64 & Universal (FAT_MAGIC / FAT_MAGIC_64) dynamic loader:
 *   - FAT_MAGIC & FAT_MAGIC_64 slice selection (ARM64 preferred, ARM64E supported)
 *   - LC_SEGMENT_64 (PIE slide + __PAGEZERO skip)
 *   - LC_LOAD_DYLIB, LC_LOAD_WEAK_DYLIB, LC_REEXPORT_DYLIB, LC_RPATH
 *   - Transitive dependency BFS with deduplication, real @loader_path/@rpath search
 *   - LC_DYLD_EXPORTS_TRIE (+ EXPORT_SYMBOL_FLAGS_REEXPORT) & LC_SYMTAB fallback
 *   - LC_DYLD_CHAINED_FIXUPS (ptr_fmt 1, 2, 6, 12)
 *   - Classic LC_DYLD_INFO / LC_DYLD_INFO_ONLY (rebase, bind, weak_bind, lazy_bind)
 *   - S_THREAD_LOCAL_VARIABLES (0x13) / REGULAR (0x11) / ZEROFILL (0x12) TLS descriptors
 *   - S_MOD_INIT_FUNC_POINTERS (0x9) & S_INIT_FUNC_OFFSETS (0x16) bottom-up ctors
 *   - Runtime dlopen/dlsym/dlclose/dladdr & _dyld_image_count/_dyld_get_image_header
 */
#include "arm64run_vm.h"

#define A64_EXP_FLAG_REEXPORT 0x08u
#define A64_EXP_FLAG_STUB_RES 0x10u
#define A64_LC_VER_MIN_IPHONE 0x25u
#define A64_LC_LAZY_LOAD_DYLIB 0x20u
#define A64_LC_LOAD_UPWARD_DYLIB 0x80000023u

struct a64_loaded_img {
	uint64_t slide;
	uint64_t text_base;
	uint64_t entry_pc;
	int      have_entry;
	uint32_t loaded;
	uint32_t refcnt;
	uint32_t ctors_done;
	uint8_t  is_inserted;
	char     install_name[96];
	char     resolved_path[128];
	const uint8_t *file;
	uint32_t file_sz;
	uint32_t exp_off, exp_sz;
	uint32_t fix_off, fix_sz;
	uint32_t rebase_off, rebase_sz;
	uint32_t bind_off, bind_sz;
	uint32_t weak_bind_off, weak_bind_sz;
	uint32_t lazy_bind_off, lazy_bind_sz;
	uint32_t sym_off, nsyms, str_off, str_sz;
	uint32_t n_deps;
	char     deps[A64_MAX_DYLIBS][96];
	uint8_t  dep_weak[A64_MAX_DYLIBS];
	uint8_t  dep_reexp[A64_MAX_DYLIBS];
	int      dep_idx[A64_MAX_DYLIBS];
	uint32_t n_rpaths;
	char     rpaths[8][64];
	uint32_t n_init_abs;
	uint64_t init_abs[32];
	uint32_t n_init_off;
	uint32_t init_off[32];
	uint32_t n_seg_vma;
	uint64_t seg_vma[16];
	uint64_t seg_vmsz[16];
	uint64_t tlv_vars_va, tlv_vars_sz;
	uint64_t tlv_data_va, tlv_data_sz, tlv_zero_sz;
	uint64_t tlv_key;
	uint64_t interpose_va, interpose_sz;
};

static inline uint32_t a64_be32(const uint8_t *p) {
	return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static inline uint64_t a64_be64(const uint8_t *p) {
	return ((uint64_t)a64_be32(p) << 32) | (uint64_t)a64_be32(p + 4);
}
static inline void a64_strcpy_n(char *dst, const char *src, size_t cap) {
	size_t i = 0u;
	if (cap == 0u) return;
	while (src[i] && i + 1u < cap) { dst[i] = src[i]; i++; }
	dst[i] = '\0';
}
static inline const char *a64_basename(const char *s) {
	const char *b = s;
	for (size_t i = 0u; s[i]; i++) if (s[i] == '/') b = s + i + 1u;
	return b;
}

static inline int a64_select_fat_slice(const uint8_t *file, uint32_t file_sz, const uint8_t **out_slice, uint32_t *out_sz, int *out_is_fat) {
	*out_slice = file; *out_sz = file_sz; *out_is_fat = 0;
	if (file_sz < 8u) return 0;
	uint32_t mg = a64_be32(file);
	if (mg != A64_FAT_MAGIC && mg != A64_FAT_MAGIC_64) return 0;
	uint32_t nfat = a64_be32(file + 4);
	uint32_t esz = (mg == A64_FAT_MAGIC_64) ? 32u : 20u;
	if (nfat == 0u || nfat > 16u || 8u + nfat * esz > file_sz) return -1;
	int best = -1;
	uint64_t best_off = 0ull, best_sz = 0ull;
	for (uint32_t i = 0u; i < nfat; i++) {
		const uint8_t *fa = file + 8u + i * esz;
		uint32_t ct = a64_be32(fa + 0);
		uint32_t sub = a64_be32(fa + 4) & 0x00ffffffu;
		uint64_t off = (mg == A64_FAT_MAGIC_64) ? a64_be64(fa + 8) : (uint64_t)a64_be32(fa + 8);
		uint64_t sz = (mg == A64_FAT_MAGIC_64) ? a64_be64(fa + 16) : (uint64_t)a64_be32(fa + 12);
		if (ct != A64_CPU_TYPE_ARM64 || sz < 32ull || off > (uint64_t)file_sz || sz > (uint64_t)file_sz - off) continue;
		if (best < 0 || sub == 0u) {
			best = (int)i; best_off = off; best_sz = sz;
			if (sub == 0u) break;
		}
	}
	if (best < 0) return -3;
	*out_slice = file + (size_t)best_off;
	*out_sz = (uint32_t)best_sz;
	*out_is_fat = 1;
	return 0;
}

static inline int a64_read_uleb128(const uint8_t **pp, const uint8_t *end, uint64_t *out) {
	uint64_t val = 0ull; uint32_t sh = 0u;
	while (*pp < end && sh < 64u) {
		uint8_t b = *(*pp)++;
		val |= (uint64_t)(b & 0x7fu) << sh;
		if ((b & 0x80u) == 0u) { *out = val; return 0; }
		sh += 7u;
	}
	return -1;
}
static inline int a64_read_sleb128(const uint8_t **pp, const uint8_t *end, int64_t *out) {
	uint64_t val = 0ull; uint32_t sh = 0u; uint8_t b = 0u;
	while (*pp < end && sh < 64u) {
		b = *(*pp)++;
		val |= (uint64_t)(b & 0x7fu) << sh;
		sh += 7u;
		if ((b & 0x80u) == 0u) {
			if (sh < 64u && (b & 0x40u)) val |= ~((1ull << sh) - 1ull);
			*out = (int64_t)val; return 0;
		}
	}
	return -1;
}

static inline int a64_trie_lookup_raw(
	const uint8_t *trie, uint32_t trie_sz, const char *sym,
	uint64_t *out_off, uint32_t *out_reexp_ord, char *out_reexp_sym, size_t reexp_cap)
{
	if (!trie || trie_sz == 0u || !sym) return -1;
	const uint8_t *end = trie + trie_sz;
	uint32_t node_off = 0u; size_t pos = 0u;
	for (uint32_t depth = 0u; depth < 64u; depth++) {
		if (node_off >= trie_sz) return -1;
		const uint8_t *p = trie + node_off;
		uint64_t term_sz = 0ull;
		if (a64_read_uleb128(&p, end, &term_sz) != 0) return -1;
		if (sym[pos] == '\0') {
			if (term_sz == 0ull || p + term_sz > end) return -1;
			uint64_t flags = 0ull;
			if (a64_read_uleb128(&p, end, &flags) != 0) return -1;
			if (flags & A64_EXP_FLAG_REEXPORT) {
				uint64_t ord = 0ull;
				if (a64_read_uleb128(&p, end, &ord) != 0) return -1;
				if (out_reexp_ord) *out_reexp_ord = (uint32_t)ord;
				if (out_reexp_sym && reexp_cap > 0u) {
					if (p < end && *p != 0u) {
						size_t k = 0u;
						while (p < end && *p != 0u && k + 1u < reexp_cap) out_reexp_sym[k++] = (char)*p++;
						out_reexp_sym[k] = '\0';
					} else a64_strcpy_n(out_reexp_sym, sym, reexp_cap);
				}
				return 1;
			}
			uint64_t sym_off = 0ull;
			if (a64_read_uleb128(&p, end, &sym_off) != 0) return -1;
			*out_off = sym_off;
			return 0;
		}
		if (p + term_sz >= end) return -1;
		p += (size_t)term_sz;
		uint8_t n_edges = *p++;
		int matched = 0;
		for (uint8_t e = 0u; e < n_edges; e++) {
			size_t k = 0u; int ok = 1;
			while (p < end && *p != 0u) { if (sym[pos + k] != (char)*p) ok = 0; p++; k++; }
			if (p >= end) return -1;
			p++;
			uint64_t child_off = 0ull;
			if (a64_read_uleb128(&p, end, &child_off) != 0) return -1;
			if (ok && k > 0u) { pos += k; node_off = (uint32_t)child_off; matched = 1; break; }
		}
		if (!matched) return -1;
	}
	return -1;
}

static inline int a64_map_image(
	struct arm64_vm *vm,
	const uint8_t *file, uint32_t file_sz,
	uint64_t force_base, int is_main, const char *fallback_name,
	uint8_t *img_arena, uint32_t arena_sz, uint32_t *arena_used,
	struct a64_loaded_img *img)
{
	struct arm64_shared *sh = a64_sh(vm);
	a64_zero(img, sizeof(*img));
	img->file = file; img->file_sz = file_sz; img->loaded = 1u; img->refcnt = 1u;
	if (fallback_name) {
		a64_strcpy_n(img->install_name, fallback_name, sizeof(img->install_name));
		a64_strcpy_n(img->resolved_path, fallback_name, sizeof(img->resolved_path));
	}
	for (uint32_t k = 0u; k < A64_MAX_DYLIBS; k++) img->dep_idx[k] = -1;

	if (file_sz < 32u || a64_ld32(file) != A64_MH_MAGIC_64) return -2;
	if (a64_ld32(file + 4) != A64_CPU_TYPE_ARM64) return -3;
	uint32_t cpusub = a64_ld32(file + 8) & 0x00ffffffu;
	uint32_t ftype = a64_ld32(file + 12);
	if (is_main && ftype != A64_MH_EXECUTE) return -4;
	if (!is_main && ftype != A64_MH_DYLIB) return -4;
	if (is_main && cpusub == A64_CPU_SUBTYPE_ARM64E) sh->is_arm64e = 1u;

	uint32_t ncmds = a64_ld32(file + 16), sizeofcmds = a64_ld32(file + 20);
	if (32u + sizeofcmds > file_sz || ncmds > 256u) return -5;

	uint64_t min_vm = 0xffffffffffffffffull;
	uint32_t off = 32u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		if (off + 8u > 32u + sizeofcmds) return -6;
		uint32_t cmd = a64_ld32(file + off), cmdsize = a64_ld32(file + off + 4);
		if (cmdsize < 8u || off + cmdsize > 32u + sizeofcmds) return -6;
		if (cmd == A64_LC_SEGMENT_64 && cmdsize >= 72u) {
			uint64_t vmaddr = a64_ld64(file + off + 24), vmsize = a64_ld64(file + off + 32);
			uint32_t initprot = a64_ld32(file + off + 60);
			if (initprot != 0u && vmsize > 0ull && vmaddr < min_vm) min_vm = vmaddr;
		}
		off += cmdsize;
	}
	if (min_vm == 0xffffffffffffffffull) return -7;
	img->slide = (force_base != 0ull) ? (force_base - min_vm) : 0ull;

	uint64_t entry_off = 0ull; int have_entry_off = 0;
	off = 32u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = a64_ld32(file + off), cmdsize = a64_ld32(file + off + 4);
		if (cmd == A64_LC_SEGMENT_64 && cmdsize >= 72u) {
			uint64_t vmaddr = a64_ld64(file + off + 24);
			uint64_t vmsize = a64_ld64(file + off + 32);
			uint64_t fileoff = a64_ld64(file + off + 40);
			uint64_t filesize = a64_ld64(file + off + 48);
			uint32_t initprot = a64_ld32(file + off + 60);
			uint32_t nsects = a64_ld32(file + off + 64);
			uint64_t load_addr = vmaddr + img->slide;
			if (img->n_seg_vma < 16u) {
				img->seg_vma[img->n_seg_vma] = load_addr;
				img->seg_vmsz[img->n_seg_vma] = vmsize;
				img->n_seg_vma++;
			}
			if (initprot != 0u && vmsize > 0ull) {
				if (fileoff + filesize > (uint64_t)file_sz || filesize > vmsize) return -7;
				uint64_t avm = (vmsize + 15ull) & ~15ull;
				if (avm > (uint64_t)(arena_sz - *arena_used) || sh->nsegs >= A64_MAX_SEGS) return -8;
				uint8_t *dst = img_arena + *arena_used;
				a64_zero(dst, (size_t)avm);
				if (filesize > 0ull) a64_copy(dst, file + (size_t)fileoff, (size_t)filesize);
				uint32_t si = sh->nsegs;
				sh->segs[si].vmaddr = load_addr; sh->segs[si].vmsize = avm;
				sh->segs[si].prot = initprot; sh->segs[si].host = dst;
				a64_dmb();
				sh->nsegs = si + 1u;
				*arena_used += (uint32_t)avm;
				if (fileoff == 0ull && filesize > 0ull && img->text_base == 0ull) img->text_base = load_addr;
			}
			for (uint32_t si = 0u; si < nsects && off + 72u + (si + 1u) * 80u <= off + cmdsize; si++) {
				const uint8_t *sec = file + off + 72u + si * 80u;
				uint64_t saddr = a64_ld64(sec + 32), ssize = a64_ld64(sec + 40);
				uint32_t soff = a64_ld32(sec + 48), stype = a64_ld32(sec + 64) & 0xffu;
				if (stype == 0x09u) {
					for (uint32_t k = 0u; k + 8u <= (uint32_t)ssize && img->n_init_abs < 32u; k += 8u)
						img->init_abs[img->n_init_abs++] = saddr + img->slide + (uint64_t)k;
				} else if (stype == 0x16u && soff + (uint32_t)ssize <= file_sz) {
					for (uint32_t k = 0u; k + 4u <= (uint32_t)ssize && img->n_init_off < 32u; k += 4u)
						img->init_off[img->n_init_off++] = a64_ld32(file + soff + k);
				} else if (stype == 0x13u) { /* S_THREAD_LOCAL_VARIABLES */
					img->tlv_vars_va = saddr + img->slide;
					img->tlv_vars_sz = ssize;
				} else if (stype == 0x11u) { /* S_THREAD_LOCAL_REGULAR */
					if (img->tlv_data_va == 0ull) img->tlv_data_va = saddr + img->slide;
					img->tlv_data_sz += ssize;
				} else if (stype == 0x12u) { /* S_THREAD_LOCAL_ZEROFILL */
					img->tlv_zero_sz += ssize;
				} else if (stype == 0x0eu || (sec[0] == '_' && sec[1] == '_' && sec[2] == 'i' && sec[3] == 'n' &&
				           sec[4] == 't' && sec[5] == 'e' && sec[6] == 'r' && sec[7] == 'p' &&
				           sec[8] == 'o' && sec[9] == 's' && sec[10] == 'e' && sec[11] == '\0')) {
					img->interpose_va = saddr + img->slide;
					img->interpose_sz = ssize;
				}
			}
		} else if (cmd == A64_LC_SYMTAB && cmdsize >= 24u) {
			img->sym_off = a64_ld32(file + off + 8);
			img->nsyms = a64_ld32(file + off + 12);
			img->str_off = a64_ld32(file + off + 16);
			img->str_sz = a64_ld32(file + off + 20);
		} else if (cmd == A64_LC_ID_DYLIB && cmdsize >= 24u && !is_main) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 95u && file[off + n_off + w] != 0u) {
					img->install_name[w] = (char)file[off + n_off + w]; w++;
				}
				img->install_name[w] = '\0';
			}
		} else if (cmd == A64_LC_BUILD_VERSION && cmdsize >= 24u && is_main) {
			sh->has_build_ver = 1u;
			sh->bv_platform = a64_ld32(file + off + 8);
			sh->bv_minos = a64_ld32(file + off + 12);
			sh->bv_sdk = a64_ld32(file + off + 16);
		} else if (cmd == A64_LC_VER_MIN_IPHONE && cmdsize >= 16u && is_main && !sh->has_build_ver) {
			sh->has_build_ver = 1u;
			sh->bv_platform = A64_PLATFORM_IOS;
			sh->bv_minos = a64_ld32(file + off + 8);
			sh->bv_sdk = a64_ld32(file + off + 12);
		} else if (cmd == A64_LC_MAIN && cmdsize >= 24u && is_main) {
			entry_off = a64_ld64(file + off + 8); have_entry_off = 1;
		} else if (cmd == A64_LC_UNIXTHREAD && cmdsize >= 16u + 34u * 8u && is_main) {
			if (a64_ld32(file + off + 8) == A64_ARM_THREAD_STATE64 && a64_ld32(file + off + 12) >= 66u) {
				const uint8_t *st = file + off + 16;
				for (uint32_t r = 0u; r < 31u; r++) vm->x[r] = a64_ld64(st + r * 8u);
				vm->sp = a64_ld64(st + 31u * 8u);
				img->entry_pc = a64_ld64(st + 32u * 8u) + img->slide;
				img->have_entry = 1;
			}
		} else if ((cmd == A64_LC_DYLD_INFO || cmd == A64_LC_DYLD_INFO_ONLY) && cmdsize >= 48u) {
			img->rebase_off = a64_ld32(file + off + 8);  img->rebase_sz = a64_ld32(file + off + 12);
			img->bind_off = a64_ld32(file + off + 16);   img->bind_sz = a64_ld32(file + off + 20);
			img->weak_bind_off = a64_ld32(file + off + 24); img->weak_bind_sz = a64_ld32(file + off + 28);
			img->lazy_bind_off = a64_ld32(file + off + 32); img->lazy_bind_sz = a64_ld32(file + off + 36);
			if (img->exp_sz == 0u) {
				img->exp_off = a64_ld32(file + off + 40);
				img->exp_sz = a64_ld32(file + off + 44);
			}
		} else if (cmd == A64_LC_DYLD_EXPORTS_TRIE && cmdsize >= 16u) {
			img->exp_off = a64_ld32(file + off + 8); img->exp_sz = a64_ld32(file + off + 12);
		} else if (cmd == A64_LC_DYLD_CHAINED_FIXUPS && cmdsize >= 16u) {
			img->fix_off = a64_ld32(file + off + 8); img->fix_sz = a64_ld32(file + off + 12);
		} else if ((cmd == A64_LC_LOAD_DYLIB || cmd == A64_LC_LOAD_WEAK_DYLIB || cmd == A64_LC_REEXPORT_DYLIB ||
		            cmd == A64_LC_LAZY_LOAD_DYLIB || cmd == A64_LC_LOAD_UPWARD_DYLIB) &&
		           cmdsize >= 24u && img->n_deps < A64_MAX_DYLIBS) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 95u && file[off + n_off + w] != 0u) {
					img->deps[img->n_deps][w] = (char)file[off + n_off + w]; w++;
				}
				img->deps[img->n_deps][w] = '\0';
				img->dep_weak[img->n_deps] = (cmd == A64_LC_LOAD_WEAK_DYLIB) ? 1u : 0u;
				img->dep_reexp[img->n_deps] = (cmd == A64_LC_REEXPORT_DYLIB) ? 1u : 0u;
				img->n_deps++;
			}
		} else if (cmd == A64_LC_RPATH && cmdsize >= 12u && img->n_rpaths < 8u) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 63u && file[off + n_off + w] != 0u) {
					img->rpaths[img->n_rpaths][w] = (char)file[off + n_off + w]; w++;
				}
				img->rpaths[img->n_rpaths][w] = '\0';
				img->n_rpaths++;
			}
		}
		off += cmdsize;
	}
	if (img->tlv_vars_sz >= 24u && sh->ntlv_tmpls < A64_MAX_TLV_TMPLS) {
		uint64_t key = (uint64_t)(sh->ntlv_tmpls + 1u);
		img->tlv_key = key;
		struct a64_tlv_tmpl *t = &sh->tlv_tmpls[sh->ntlv_tmpls++];
		t->key = key;
		t->data_va = img->tlv_data_va;
		t->data_size = img->tlv_data_sz;
		t->total_size = img->tlv_data_sz + img->tlv_zero_sz;
		if (t->total_size < 16ull) t->total_size = 16ull;
	}
	if (is_main && !img->have_entry && have_entry_off && img->text_base != 0ull) {
		img->entry_pc = img->text_base + entry_off; img->have_entry = 1;
	}
	return (is_main && !img->have_entry) ? -9 : 0;
}

static inline const char *a64_canon_sys_dylib(const char *name) {
	if (!name || !name[0]) return (const char *)0;
	if (a64_streq(name, "/usr/lib/libSystem.B.dylib") ||
	    a64_streq(name, "/usr/lib/libSystem.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_kernel.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_pthread.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_malloc.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_c.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_m.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_platform.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_blocks.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_notify.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_info.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_darwin.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_trace.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_sandbox.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_asl.dylib") ||
	    a64_streq(name, "/usr/lib/system/libsystem_dnssd.dylib") ||
	    a64_streq(name, "/usr/lib/system/libxpc.dylib") ||
	    a64_streq(name, "/usr/lib/system/libdispatch.dylib") ||
	    a64_streq(name, "/usr/lib/system/libdyld.dylib") ||
	    a64_streq(name, "/usr/lib/system/libcommonCrypto.dylib") ||
	    a64_streq(name, "/usr/lib/libcommonCrypto.dylib") ||
	    a64_streq(name, "/System/Library/Frameworks/Security.framework/Security") ||
	    a64_streq(name, "/usr/lib/libc++.1.dylib") ||
	    a64_streq(name, "/usr/lib/libc++abi.dylib"))
		return "/extra/libSystem64.dylib";
	if (a64_streq(name, "/usr/lib/libz.1.dylib") ||
	    a64_streq(name, "/usr/lib/libz.dylib"))
		return "/extra/libz.1.dylib";
	if (a64_streq(name, "/usr/lib/libmbedtls.dylib"))
		return "/extra/libmbedtls.dylib";
	if (a64_streq(name, "/usr/lib/libbz2.1.0.dylib") ||
	    a64_streq(name, "/usr/lib/libbz2.dylib"))
		return "/extra/libbz2.1.0.dylib";
	if (a64_streq(name, "/usr/lib/libexpat.1.dylib") ||
	    a64_streq(name, "/usr/lib/libexpat.dylib"))
		return "/extra/libexpat.1.dylib";
	if (a64_streq(name, "/usr/lib/libjson-c.dylib"))
		return "/extra/libjson-c.dylib";
	if (a64_streq(name, "/usr/lib/libnghttp2.14.dylib") ||
	    a64_streq(name, "/usr/lib/libnghttp2.dylib"))
		return "/extra/libnghttp2.14.dylib";
	if (a64_streq(name, "/usr/lib/libzstd.1.dylib") ||
	    a64_streq(name, "/usr/lib/libzstd.dylib"))
		return "/extra/libzstd.1.dylib";
	if (a64_streq(name, "/usr/lib/libpcre.1.dylib") ||
	    a64_streq(name, "/usr/lib/libpcre.dylib"))
		return "/extra/libpcre.1.dylib";
	if (a64_streq(name, "/usr/lib/libyaml-0.2.dylib") ||
	    a64_streq(name, "/usr/lib/libyaml.dylib"))
		return "/extra/libyaml-0.2.dylib";
	if (a64_streq(name, "/usr/lib/liblzma.5.dylib") ||
	    a64_streq(name, "/usr/lib/liblzma.dylib"))
		return "/extra/liblzma.5.dylib";
	if (a64_streq(name, "/usr/lib/libsodium.23.dylib") ||
	    a64_streq(name, "/usr/lib/libsodium.dylib"))
		return "/extra/libsodium.23.dylib";
	if (a64_streq(name, "/usr/lib/libucode.dylib"))
		return "/extra/libucode.dylib";
	if (a64_streq(name, "/usr/lib/libmd.0.dylib") ||
	    a64_streq(name, "/usr/lib/libmd.dylib"))
		return "/extra/libmd.0.dylib";
	if (a64_streq(name, "/usr/lib/libjansson.4.dylib") ||
	    a64_streq(name, "/usr/lib/libjansson.dylib"))
		return "/extra/libjansson.4.dylib";
	if (a64_streq(name, "/usr/lib/libev.4.dylib") ||
	    a64_streq(name, "/usr/lib/libev.dylib"))
		return "/extra/libev.4.dylib";
	if (a64_streq(name, "/usr/lib/libubox.dylib"))
		return "/extra/libubox.dylib";
	if (a64_streq(name, "/usr/lib/libnettle.8.dylib") ||
	    a64_streq(name, "/usr/lib/libnettle.dylib"))
		return "/extra/libnettle.8.dylib";
	if (a64_streq(name, "/usr/lib/libcares.2.dylib") ||
	    a64_streq(name, "/usr/lib/libcares.dylib"))
		return "/extra/libcares.2.dylib";
	if (a64_streq(name, "/usr/lib/libuci.dylib"))
		return "/extra/libuci.dylib";
	if (a64_streq(name, "/usr/lib/libjsonfilter.dylib"))
		return "/extra/libjsonfilter.dylib";
	if (a64_streq(name, "/usr/lib/libwolfssl.dylib"))
		return "/extra/libwolfssl.dylib";
	if (a64_streq(name, "/usr/lib/libgmp.10.dylib") ||
	    a64_streq(name, "/usr/lib/libgmp.dylib"))
		return "/extra/libgmp.10.dylib";
	if (a64_streq(name, "/usr/lib/libudns.0.dylib") ||
	    a64_streq(name, "/usr/lib/libudns.dylib"))
		return "/extra/libudns.0.dylib";
	if (a64_streq(name, "/usr/lib/libusign.dylib"))
		return "/extra/libusign.dylib";
	if (a64_streq(name, "/usr/lib/libucl.dylib"))
		return "/extra/libucl.dylib";
	if (a64_streq(name, "/usr/lib/liblucihttp.dylib"))
		return "/extra/liblucihttp.dylib";
	if (a64_streq(name, "/usr/lib/libuuid.1.dylib") ||
	    a64_streq(name, "/usr/lib/libuuid.dylib"))
		return "/extra/libuuid.1.dylib";
	if (a64_streq(name, "/usr/lib/libustream-ssl.dylib"))
		return "/extra/libustream-ssl.dylib";
	if (a64_streq(name, "/usr/lib/libobjc.A.dylib") ||
	    a64_streq(name, "/usr/lib/libobjc.dylib"))
		return "/extra/libobjc64.dylib";
	if (a64_streq(name, "/System/Library/Frameworks/Foundation.framework/Foundation") ||
	    a64_streq(name, "/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation") ||
	    a64_streq(name, "/System/Library/Frameworks/CFNetwork.framework/CFNetwork"))
		return "/extra/Foundation64.dylib";
	if (a64_streq(name, "/System/Library/Frameworks/UIKit.framework/UIKit") ||
	    a64_streq(name, "/System/Library/PrivateFrameworks/UIKitCore.framework/UIKitCore") ||
	    a64_streq(name, "/System/Library/Frameworks/CoreGraphics.framework/CoreGraphics") ||
	    a64_streq(name, "/System/Library/Frameworks/CoreText.framework/CoreText") ||
	    a64_streq(name, "/System/Library/Frameworks/QuartzCore.framework/QuartzCore"))
		return "/extra/UIKit64.dylib";
	return (const char *)0;
}

static inline int a64_find_loaded_dylib(const struct a64_loaded_img *dylibs, uint32_t ndylibs, const char *name) {
	const char *bn = a64_basename(name);
	const char *canon = a64_canon_sys_dylib(name);
	for (uint32_t i = 0u; i < ndylibs; i++) {
		if (!dylibs[i].loaded) continue;
		if (a64_streq(dylibs[i].install_name, name) ||
		    a64_streq(a64_basename(dylibs[i].install_name), bn) ||
		    (dylibs[i].resolved_path[0] && a64_streq(dylibs[i].resolved_path, name)))
			return (int)i;
		if (canon) {
			const char *dcanon = a64_canon_sys_dylib(dylibs[i].install_name);
			if ((dylibs[i].resolved_path[0] && a64_streq(dylibs[i].resolved_path, canon)) ||
			    (dcanon && a64_streq(dcanon, canon)))
				return (int)i;
		}
	}
	return -1;
}

static inline int a64_symtab_lookup_img(const struct a64_loaded_img *img, const char *sym, uint64_t *out_addr) {
	if (!img->sym_off || !img->str_off || img->nsyms == 0u || img->nsyms > 8192u) return -1;
	if (img->sym_off + img->nsyms * 16u > img->file_sz || img->str_off + img->str_sz > img->file_sz) return -1;
	for (uint32_t i = 0u; i < img->nsyms; i++) {
		const uint8_t *nl = img->file + img->sym_off + i * 16u;
		uint32_t strx = a64_ld32(nl);
		uint8_t ntype = nl[4];
		uint64_t nval = a64_ld64(nl + 8);
		if ((ntype & 0xe0u) != 0u || (ntype & 0x0eu) != 0x0eu || strx >= img->str_sz) continue;
		const char *nm = (const char *)(img->file + img->str_off + strx);
		if (a64_streq(nm, sym)) { *out_addr = nval + img->slide; return 0; }
	}
	return -1;
}

static inline int a64_lookup_in_image(
	const struct a64_loaded_img *dylibs, uint32_t ndylibs,
	const struct a64_loaded_img *start_img, const char *name, uint64_t *out_addr)
{
	const struct a64_loaded_img *cur = start_img;
	char sym_buf[128]; a64_strcpy_n(sym_buf, name, sizeof(sym_buf));
	for (uint32_t hop = 0u; hop < 8u && cur && cur->loaded; hop++) {
		if (cur->exp_off + cur->exp_sz <= cur->file_sz && cur->exp_sz > 0u) {
			uint64_t soff = 0ull; uint32_t rord = 0u; char next_sym[128]; next_sym[0] = '\0';
			int tr = a64_trie_lookup_raw(cur->file + cur->exp_off, cur->exp_sz, sym_buf, &soff, &rord, next_sym, sizeof(next_sym));
			if (tr == 0) { *out_addr = cur->text_base + soff; return 0; }
			if (tr == 1) {
				if (rord >= 1u && rord <= cur->n_deps && cur->dep_idx[rord - 1u] >= 0) {
					cur = &dylibs[cur->dep_idx[rord - 1u]];
					a64_strcpy_n(sym_buf, next_sym, sizeof(sym_buf));
					continue;
				}
				return -1;
			}
		} else if (a64_symtab_lookup_img(cur, sym_buf, out_addr) == 0) {
			return 0;
		}
		for (uint32_t di = 0u; di < cur->n_deps; di++) {
			if (cur->dep_reexp[di] && cur->dep_idx[di] >= 0 && cur->dep_idx[di] < (int)ndylibs) {
				if (a64_lookup_in_image(dylibs, ndylibs, &dylibs[cur->dep_idx[di]], sym_buf, out_addr) == 0) return 0;
			}
		}
		break;
	}
	return -1;
}

static inline int a64_resolve_sym(
	const struct a64_loaded_img *img,
	const struct a64_loaded_img *dylibs, uint32_t ndylibs,
	int lib_ord, const char *name, uint64_t *out_addr)
{
	if (img && lib_ord >= 1 && (uint32_t)lib_ord <= img->n_deps) {
		int didx = img->dep_idx[lib_ord - 1];
		if (didx >= 0 && (uint32_t)didx < ndylibs) {
			if (a64_lookup_in_image(dylibs, ndylibs, &dylibs[didx], name, out_addr) == 0) return 0;
		}
	}
	if (lib_ord >= 1 && (uint32_t)lib_ord <= ndylibs) {
		if (a64_lookup_in_image(dylibs, ndylibs, &dylibs[lib_ord - 1], name, out_addr) == 0) return 0;
	}
	for (uint32_t i = 0u; i < ndylibs; i++) {
		if (dylibs[i].loaded && a64_lookup_in_image(dylibs, ndylibs, &dylibs[i], name, out_addr) == 0) return 0;
	}
	return -1;
}

static inline void a64_patch_tlv_descs(struct arm64_vm *vm, const struct a64_loaded_img *img, const struct a64_loaded_img *dylibs, uint32_t ndylibs) {
	if (img->tlv_vars_va == 0ull || img->tlv_vars_sz < 24ull || img->tlv_key == 0ull) return;
	uint64_t bs = 0ull;
	if (a64_resolve_sym(img, dylibs, ndylibs, 0, "__tlv_bootstrap", &bs) != 0) return;
	for (uint64_t off = 0ull; off + 24ull <= img->tlv_vars_sz; off += 24ull) {
		uint8_t *d = a64_g2h(vm, img->tlv_vars_va + off, 24u, 1);
		if (!d) break;
		a64_st64(d + 0, bs);
		a64_st64(d + 8, img->tlv_key);
	}
}

static inline int a64_apply_rebase_opcodes(struct arm64_vm *vm, const struct a64_loaded_img *img) {
	struct arm64_shared *sh = a64_sh(vm);
	if (img->rebase_sz == 0u || img->rebase_off + img->rebase_sz > img->file_sz) return 0;
	const uint8_t *p = img->file + img->rebase_off, *end = p + img->rebase_sz;
	uint32_t seg_idx = 0u; uint64_t seg_off = 0ull; uint8_t rtype = 1u;
	while (p < end) {
		uint8_t b = *p++, op = b & 0xf0u, imm = b & 0x0fu;
		uint64_t uval = 0ull;
		if (op == 0x00u) break; /* DONE */
		else if (op == 0x10u) rtype = imm; /* SET_TYPE_IMM */
		else if (op == 0x20u) { if (a64_read_uleb128(&p, end, &uval) != 0) return -14; seg_idx = imm; seg_off = uval; }
		else if (op == 0x30u) { if (a64_read_uleb128(&p, end, &uval) != 0) return -14; seg_off += uval; }
		else if (op == 0x40u) { seg_off += (uint64_t)imm * 8ull; }
		else if (op == 0x50u || op == 0x60u || op == 0x70u || op == 0x80u) {
			uint64_t count = (op == 0x50u) ? (uint64_t)imm : (op == 0x70u) ? 1ull : 0ull, skip = 0ull;
			if (op == 0x60u || op == 0x80u) { if (a64_read_uleb128(&p, end, &count) != 0) return -14; }
			if (op == 0x70u || op == 0x80u) { if (a64_read_uleb128(&p, end, &skip) != 0) return -14; }
			if (rtype == 1u && seg_idx < img->n_seg_vma) {
				for (uint64_t k = 0ull; k < count; k++) {
					uint8_t *hp = a64_g2h(vm, img->seg_vma[seg_idx] + seg_off, 8u, 1);
					if (hp) { a64_st64(hp, a64_ld64(hp) + img->slide); sh->fixups_applied++; sh->classic_fixups++; }
					seg_off += 8ull + skip;
				}
			}
		} else continue;
	}
	return 0;
}

static inline int a64_dyld_pfx(const char *s, const char *p) {
	while (*p) { if (*s++ != *p++) return 0; }
	return 1;
}
static inline uint64_t a64_apply_interpose(
	const struct arm64_shared *sh, uint64_t caller_base, uint64_t sym_va)
{
	if (!sh || sym_va == 0ull || sh->n_interposes == 0u) return sym_va;
	for (uint32_t i = 0u; i < sh->n_interposes; i++) {
		if (sh->interposes[i].replacee == sym_va && sh->interposes[i].owner_base != caller_base)
			return sh->interposes[i].replacement;
	}
	return sym_va;
}

static inline void a64_register_interposes(struct arm64_vm *vm, const struct a64_loaded_img *img) {
	if (!img || !img->loaded || img->interpose_va == 0ull || img->interpose_sz < 16ull) return;
	struct arm64_shared *sh = a64_sh(vm);
	uint32_t cnt = (uint32_t)(img->interpose_sz / 16ull);
	if (cnt > 64u) cnt = 64u;
	for (uint32_t i = 0u; i < cnt && sh->n_interposes < A64_MAX_INTERPOSES; i++) {
		uint8_t *ep = a64_g2h(vm, img->interpose_va + (uint64_t)i * 16ull, 16u, 0);
		if (!ep) break;
		uint64_t repl = a64_ld64(ep), orig = a64_ld64(ep + 8);
		if (repl && orig) {
			sh->interposes[sh->n_interposes].replacement = repl;
			sh->interposes[sh->n_interposes].replacee = orig;
			sh->interposes[sh->n_interposes].owner_base = img->text_base;
			sh->n_interposes++;
		}
	}
}

static inline int a64_apply_bind_stream(
	struct arm64_vm *vm, const struct a64_loaded_img *img,
	const struct a64_loaded_img *dylibs, uint32_t ndylibs,
	uint32_t boff, uint32_t bsz, int is_weak)
{
	struct arm64_shared *sh = a64_sh(vm);
	if (bsz == 0u || boff + bsz > img->file_sz) return 0;
	const uint8_t *p = img->file + boff, *end = p + bsz;
	uint32_t seg_idx = 0u; uint64_t seg_off = 0ull; int lib_ord = 0; int64_t addend = 0;
	const char *sym = (const char *)0; uint8_t flags = 0u;
	while (p < end) {
		uint8_t b = *p++, op = b & 0xf0u, imm = b & 0x0fu;
		uint64_t uval = 0ull;
		if (op == 0x00u) { /* DONE (continue for lazy stream) */
			if (p < end) continue;
			break;
		} else if (op == 0x10u) lib_ord = (int)imm;
		else if (op == 0x20u) { if (a64_read_uleb128(&p, end, &uval) != 0) return -14; lib_ord = (int)uval; }
		else if (op == 0x30u) lib_ord = (imm == 0u) ? 0 : -(int)(16u - imm);
		else if (op == 0x40u) { flags = imm; sym = (const char *)p; while (p < end && *p) p++; if (p < end) p++; }
		else if (op == 0x50u) { /* SET_TYPE_IMM */ }
		else if (op == 0x60u) { if (a64_read_sleb128(&p, end, &addend) != 0) return -14; }
		else if (op == 0x70u) { if (a64_read_uleb128(&p, end, &uval) != 0) return -14; seg_idx = imm; seg_off = uval; }
		else if (op == 0x80u) { if (a64_read_uleb128(&p, end, &uval) != 0) return -14; seg_off += uval; }
		else if (op == 0x90u || op == 0xa0u || op == 0xb0u || op == 0xc0u) {
			uint64_t count = 1ull, skip = 0ull;
			if (op == 0xa0u) { if (a64_read_uleb128(&p, end, &uval) != 0) return -14; }
			else if (op == 0xb0u) { skip = (uint64_t)imm * 8ull; }
			else if (op == 0xc0u) {
				if (a64_read_uleb128(&p, end, &count) != 0) return -14;
				if (a64_read_uleb128(&p, end, &skip) != 0) return -14;
			}
			uint64_t sym_va = 0ull;
			int found = (sym && a64_resolve_sym(img, dylibs, ndylibs, lib_ord, sym, &sym_va) == 0);
			if (!found && sym && sym[0] != '_') {
				char usym[128]; usym[0] = '_'; a64_strcpy_n(usym + 1, sym, sizeof(usym) - 1u);
				found = (a64_resolve_sym(img, dylibs, ndylibs, lib_ord, usym, &sym_va) == 0);
			}
			if (!found && !(is_weak || (flags & 1u))) {
				if (sym) a64_strcpy_n(sh->last_err_sym, sym, sizeof(sh->last_err_sym));
				return -15;
			}
			if (found) sym_va = a64_apply_interpose(sh, img->text_base, sym_va);
			for (uint64_t k = 0ull; k < count; k++) {
				if (seg_idx < img->n_seg_vma) {
					uint8_t *hp = a64_g2h(vm, img->seg_vma[seg_idx] + seg_off, 8u, 1);
					if (hp) { a64_st64(hp, found ? (uint64_t)((int64_t)sym_va + addend) : 0ull); sh->fixups_applied++; sh->classic_fixups++; }
				}
				seg_off += 8ull + skip;
			}
			if (op == 0xa0u) seg_off += uval;
		}
	}
	return 0;
}

static inline int a64_read_chained_import(
	const uint8_t *base, uint32_t fix_sz, uint32_t imp_off, uint32_t syms_off,
	uint32_t imp_cnt, uint32_t imp_fmt, uint32_t ord,
	int *lib_ord_out, int *weak_out, const char **name_out, int64_t *addend_out)
{
	if (ord >= imp_cnt) return -14;
	if (imp_fmt == 1u) { /* DYLD_CHAINED_IMPORT (4 B) */
		if (imp_off + (ord + 1u) * 4u > fix_sz) return -14;
		uint32_t imp = a64_ld32(base + imp_off + ord * 4u);
		uint32_t lo = imp & 0xffu, noff = imp >> 9;
		if (syms_off + noff >= fix_sz) return -14;
		*lib_ord_out = (lo >= 0xf1u) ? (int)(signed char)lo : (int)lo;
		*weak_out = ((imp >> 8) & 1u) != 0u;
		*name_out = (const char *)(base + syms_off + noff);
		*addend_out = 0;
		return 0;
	}
	if (imp_fmt == 2u) { /* DYLD_CHAINED_IMPORT_ADDEND (8 B) */
		if (imp_off + (ord + 1u) * 8u > fix_sz) return -14;
		uint32_t imp = a64_ld32(base + imp_off + ord * 8u);
		int32_t add = (int32_t)a64_ld32(base + imp_off + ord * 8u + 4u);
		uint32_t lo = imp & 0xffu, noff = imp >> 9;
		if (syms_off + noff >= fix_sz) return -14;
		*lib_ord_out = (lo >= 0xf1u) ? (int)(signed char)lo : (int)lo;
		*weak_out = ((imp >> 8) & 1u) != 0u;
		*name_out = (const char *)(base + syms_off + noff);
		*addend_out = (int64_t)add;
		return 0;
	}
	if (imp_fmt == 3u) { /* DYLD_CHAINED_IMPORT_ADDEND64 (16 B) */
		if (imp_off + (ord + 1u) * 16u > fix_sz) return -14;
		uint64_t w0 = a64_ld64(base + imp_off + ord * 16u);
		uint64_t w1 = a64_ld64(base + imp_off + ord * 16u + 8u);
		uint32_t lo = (uint32_t)(w0 & 0xffffull), noff = (uint32_t)(w0 >> 32);
		if (syms_off + noff >= fix_sz) return -14;
		*lib_ord_out = (lo >= 0xfff1u) ? (int)(int16_t)lo : (int)lo;
		*weak_out = ((w0 >> 16) & 1ull) != 0ull;
		*name_out = (const char *)(base + syms_off + noff);
		*addend_out = (int64_t)w1;
		return 0;
	}
	return -12;
}

static inline int a64_apply_chained_fixups(
	struct arm64_vm *vm, const struct a64_loaded_img *img,
	const struct a64_loaded_img *dylibs, uint32_t ndylibs)
{
	struct arm64_shared *sh = a64_sh(vm);
	if (img->fix_off == 0u || img->fix_sz < 28u || img->fix_off + img->fix_sz > img->file_sz) {
		int rc = a64_apply_rebase_opcodes(vm, img);
		if (rc != 0) return rc;
		rc = a64_apply_bind_stream(vm, img, dylibs, ndylibs, img->bind_off, img->bind_sz, 0);
		if (rc != 0) return rc;
		rc = a64_apply_bind_stream(vm, img, dylibs, ndylibs, img->weak_bind_off, img->weak_bind_sz, 1);
		if (rc != 0) return rc;
		rc = a64_apply_bind_stream(vm, img, dylibs, ndylibs, img->lazy_bind_off, img->lazy_bind_sz, 0);
		if (rc != 0) return rc;
		a64_patch_tlv_descs(vm, img, dylibs, ndylibs);
		return 0;
	}
	const uint8_t *base = img->file + img->fix_off;
	uint32_t starts_off = a64_ld32(base + 4), imp_off = a64_ld32(base + 8);
	uint32_t syms_off = a64_ld32(base + 12), imp_cnt = a64_ld32(base + 16), imp_fmt = a64_ld32(base + 20);
	if (starts_off + 4u > img->fix_sz || imp_fmt < 1u || imp_fmt > 3u) return -12;

	const uint8_t *st = base + starts_off;
	uint32_t seg_cnt = a64_ld32(st);
	for (uint32_t si = 0u; si < seg_cnt && si < img->n_seg_vma; si++) {
		uint32_t sio = a64_ld32(st + 4u + si * 4u);
		if (sio == 0u || starts_off + sio + 24u > img->fix_sz) continue;
		const uint8_t *si_ptr = st + sio;
		uint16_t pg_sz = a64_ld16(si_ptr + 4), ptr_fmt = a64_ld16(si_ptr + 6);
		uint64_t seg_off = a64_ld64(si_ptr + 8);
		uint16_t pg_cnt = a64_ld16(si_ptr + 20);
		uint32_t stride = (ptr_fmt == 1u || ptr_fmt == 9u || ptr_fmt == 12u) ? 8u : 4u;
		uint64_t seg_va = img->text_base + seg_off;
		for (uint16_t pi = 0u; pi < pg_cnt; pi++) {
			uint16_t pstart = a64_ld16(si_ptr + 22u + (uint32_t)pi * 2u);
			if (pstart == 0xffffu) continue;
			uint64_t cur_va = seg_va + (uint64_t)pi * (uint64_t)pg_sz + (uint64_t)pstart;
			for (uint32_t guard = 0u; guard < 8192u; guard++) {
				uint8_t *hp = a64_g2h(vm, cur_va, 8u, 1);
				if (!hp) return -13;
				uint64_t raw = a64_ld64(hp);
				uint32_t next = 0u;
				if (ptr_fmt == 6u || ptr_fmt == 2u) {
					int is_bind = (raw >> 63) != 0ull;
					next = (uint32_t)((raw >> 51) & 0xfffu);
					if (is_bind) {
						uint32_t ord = (uint32_t)(raw & 0xffffffull);
						int64_t addend = (int64_t)((raw >> 24) & 0xffull), imp_add = 0;
						int lib_ord = 0, weak_imp = 0; const char *sname = (const char *)0;
						int irc = a64_read_chained_import(base, img->fix_sz, imp_off, syms_off, imp_cnt, imp_fmt, ord, &lib_ord, &weak_imp, &sname, &imp_add);
						if (irc != 0) return irc;
						uint64_t sym_va = 0ull;
						if (a64_resolve_sym(img, dylibs, ndylibs, lib_ord, sname, &sym_va) != 0) {
							if (weak_imp) { a64_st64(hp, 0ull); sh->fixups_applied++; if (next == 0u) break; cur_va += (uint64_t)next * (uint64_t)stride; continue; }
							if (sname) a64_strcpy_n(sh->last_err_sym, sname, sizeof(sh->last_err_sym));
							return -15;
						}
						sym_va = a64_apply_interpose(sh, img->text_base, sym_va);
						a64_st64(hp, (uint64_t)((int64_t)sym_va + addend + imp_add));
					} else {
						uint64_t tgt = raw & 0xfffffffffull, hi8 = (raw >> 36) & 0xffull;
						a64_st64(hp, ((ptr_fmt == 6u) ? (img->text_base + tgt) : (img->slide + tgt)) | (hi8 << 56));
					}
				} else if (ptr_fmt == 1u || ptr_fmt == 9u || ptr_fmt == 12u) {
					int is_auth = (raw >> 63) != 0ull, is_bind = ((raw >> 62) & 1ull) != 0ull;
					next = (uint32_t)((raw >> 51) & 0x7ffu);
					if (is_bind) {
						uint32_t ord = (ptr_fmt == 12u) ? (uint32_t)(raw & 0xffffffull) : (uint32_t)(raw & 0xffffull);
						int64_t inline_add = is_auth ? 0 : (int64_t)a64_sext((raw >> 32) & 0x7ffffull, 19u);
						int64_t imp_add = 0; int lib_ord = 0, weak_imp = 0; const char *sname = (const char *)0;
						int irc = a64_read_chained_import(base, img->fix_sz, imp_off, syms_off, imp_cnt, imp_fmt, ord, &lib_ord, &weak_imp, &sname, &imp_add);
						if (irc != 0) return irc;
						uint64_t sym_va = 0ull;
						if (a64_resolve_sym(img, dylibs, ndylibs, lib_ord, sname, &sym_va) != 0) {
							if (weak_imp) { a64_st64(hp, 0ull); sh->fixups_applied++; if (next == 0u) break; cur_va += (uint64_t)next * (uint64_t)stride; continue; }
							if (sname) a64_strcpy_n(sh->last_err_sym, sname, sizeof(sh->last_err_sym));
							return -15;
						}
						sym_va = a64_apply_interpose(sh, img->text_base, sym_va);
						if (is_auth) {
							uint32_t k_sel = (uint32_t)((raw >> 49) & 3u);
							uint64_t div = (raw >> 32) & 0xffffull;
							uint64_t mod = ((raw >> 48) & 1ull) ? ((cur_va & 0xffffffffffffull) | (div << 48)) : div;
							a64_st64(hp, a64_pac_sign(&sh->pac_keys, sym_va, mod, k_sel));
						} else {
							a64_st64(hp, (uint64_t)((int64_t)sym_va + inline_add + imp_add));
						}
					} else if (is_auth) {
						uint32_t k_sel = (uint32_t)((raw >> 49) & 3u);
						uint64_t div = (raw >> 32) & 0xffffull;
						uint64_t mod = ((raw >> 48) & 1ull) ? ((cur_va & 0xffffffffffffull) | (div << 48)) : div;
						a64_st64(hp, a64_pac_sign(&sh->pac_keys, img->text_base + (raw & 0xffffffffull), mod, k_sel));
					} else {
						uint64_t tgt = raw & 0x7ffffffffffull, hi8 = (raw >> 43) & 0xffull;
						a64_st64(hp, ((ptr_fmt == 12u || ptr_fmt == 9u) ? (img->text_base + tgt) : (img->slide + tgt)) | (hi8 << 56));
					}
				} else return -16;
				sh->fixups_applied++;
				if (next == 0u) break;
				cur_va += (uint64_t)next * (uint64_t)stride;
			}
		}
	}
	a64_patch_tlv_descs(vm, img, dylibs, ndylibs);
	return 0;
}

static inline int a64_setup_stack_ex(
	struct arm64_vm *vm, uint8_t *stack_buf, uint32_t stack_sz,
	int argc, const char *const *argv, int envc, const char *const *envp)
{
	struct arm64_shared *sh = a64_sh(vm);
	if (sh->nsegs >= A64_MAX_SEGS || stack_sz < 4096u) return -10;
	a64_zero(stack_buf, stack_sz);
	uint32_t si = sh->nsegs;
	sh->segs[si].vmaddr = A64_STACK_BASE; sh->segs[si].vmsize = stack_sz;
	sh->segs[si].prot = 3u; sh->segs[si].host = stack_buf;
	a64_dmb();
	sh->nsegs = si + 1u;

	uint64_t str_cursor = A64_STACK_BASE + stack_sz - 256ull;
	uint64_t gargv[16], genvp[16];
	int ac = (argc > 15) ? 15 : ((argc < 0) ? 0 : argc);
	int ec = (envc > 15) ? 15 : ((envc < 0) ? 0 : envc);
	for (int i = ec - 1; i >= 0; i--) {
		const char *s = envp[i] ? envp[i] : "";
		size_t sl = 0u; while (s[sl] && sl < 120u) sl++;
		str_cursor -= (uint64_t)(sl + 1u);
		uint8_t *hp = a64_g2h(vm, str_cursor, (uint64_t)(sl + 1u), 1);
		if (!hp) return -11;
		a64_copy(hp, s, sl); hp[sl] = 0u; genvp[i] = str_cursor;
	}
	for (int i = ac - 1; i >= 0; i--) {
		const char *s = argv[i] ? argv[i] : "";
		size_t sl = 0u; while (s[sl] && sl < 120u) sl++;
		str_cursor -= (uint64_t)(sl + 1u);
		uint8_t *hp = a64_g2h(vm, str_cursor, (uint64_t)(sl + 1u), 1);
		if (!hp) return -11;
		a64_copy(hp, s, sl); hp[sl] = 0u; gargv[i] = str_cursor;
	}
	uint64_t sp = (str_cursor - 256ull) & ~15ull, slot = sp;
	uint8_t *hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, (uint64_t)ac); slot += 8u;
	for (int i = 0; i < ac; i++) { hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11; a64_st64(hp, gargv[i]); slot += 8u; }
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11; a64_st64(hp, 0ull); slot += 8u;
	uint64_t env_ptr = slot;
	for (int i = 0; i < ec; i++) { hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11; a64_st64(hp, genvp[i]); slot += 8u; }
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11; a64_st64(hp, 0ull);
	vm->sp = sp; vm->x[0] = (uint64_t)ac; vm->x[1] = sp + 8u; vm->x[2] = env_ptr;
	return 0;
}

static inline int a64_setup_stack(struct arm64_vm *vm, uint8_t *stack_buf, uint32_t stack_sz, int argc, const char *const *argv) {
	return a64_setup_stack_ex(vm, stack_buf, stack_sz, argc, argv, 0, (const char *const *)0);
}

static inline int a64_resolve_deps_bfs(
	struct arm64_vm *vm, struct a64_loaded_img *root_img, struct a64_loaded_img *dylibs,
	uint8_t *img_arena, uint32_t img_arena_sz, uint32_t *arena_used,
	uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz, uint32_t *out_start_idx)
{
	struct arm64_shared *sh = a64_sh(vm);
	uint32_t start = sh->ndylibs_loaded;
	if (out_start_idx) *out_start_idx = start;

	struct a64_loaded_img *queue[A64_MAX_DYLIBS + 1u];
	uint32_t qh = 0u, qt = 0u;
	queue[qt++] = root_img;
	while (qh < qt) {
		struct a64_loaded_img *cur = queue[qh++];
		for (uint32_t i = 0u; i < cur->n_deps; i++) {
			int existing = a64_find_loaded_dylib(dylibs, sh->ndylibs_loaded, cur->deps[i]);
			if (existing >= 0) { cur->dep_idx[i] = existing; dylibs[existing].refcnt++; continue; }
			if (sh->ndylibs_loaded >= A64_MAX_DYLIBS) { if (cur->dep_weak[i]) continue; return -17; }
			uint32_t idx = sh->ndylibs_loaded, dsz = 0u;
			uint8_t *dbuf = dylib_file_bufs + idx * dylib_buf_sz;
			int lrc = -1;
#ifdef ARM64RUN_HOST_TEST
			if (sh->ops && sh->ops->load_dylib) lrc = sh->ops->load_dylib(cur->deps[i], dbuf, dylib_buf_sz, &dsz);
#else
			extern int host_load_dylib_ex(const char *install_name, const struct a64_loaded_img *loader, const struct a64_loaded_img *main_img, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz, char out_path[128]);
			char rpath_buf[128]; rpath_buf[0] = '\0';
			lrc = host_load_dylib_ex(cur->deps[i], cur, root_img, dbuf, dylib_buf_sz, &dsz, rpath_buf);
			if (lrc == 0 && rpath_buf[0]) {
				int dup = a64_find_loaded_dylib(dylibs, sh->ndylibs_loaded, rpath_buf);
				if (dup >= 0) { cur->dep_idx[i] = dup; dylibs[dup].refcnt++; continue; }
			}
#endif
			if (lrc != 0) {
				if (cur->dep_weak[i]) continue;
				a64_strcpy_n(sh->last_err_sym, cur->deps[i], sizeof(sh->last_err_sym));
				return -17;
			}
			const uint8_t *slice = dbuf; uint32_t slice_sz = dsz; int is_fat = 0;
			if (a64_select_fat_slice(dbuf, dsz, &slice, &slice_sz, &is_fat) != 0) return -17;
			uint64_t dbase = A64_DYLIB_BASE_START + (uint64_t)idx * A64_DYLIB_BASE_STEP;
#ifndef ARM64RUN_HOST_TEST
			extern uint64_t host_dsc_base(const char *path);
			if (rpath_buf[0]) {
				uint64_t dsc_va = host_dsc_base(rpath_buf);
				if (dsc_va != 0ull) dbase = dsc_va;
			}
#endif
			int mrc = a64_map_image(vm, slice, slice_sz, dbase, 0, cur->deps[i], img_arena, img_arena_sz, arena_used, &dylibs[idx]);
			if (mrc != 0) return mrc;
#ifndef ARM64RUN_HOST_TEST
			if (rpath_buf[0]) a64_strcpy_n(dylibs[idx].resolved_path, rpath_buf, sizeof(dylibs[idx].resolved_path));
#endif
			cur->dep_idx[i] = (int)idx;
			sh->ndylibs_loaded++;
			if (qt < A64_MAX_DYLIBS + 1u) queue[qt++] = &dylibs[idx];
		}
	}
	return 0;
}

static inline int a64_load_and_link_ex(
	struct arm64_vm *vm,
	const uint8_t *file, uint32_t file_sz,
	uint8_t *img_arena, uint32_t img_arena_sz, uint32_t *out_arena_used,
	uint8_t *stack_buf, uint32_t stack_sz,
	uint8_t *mmap_pool, uint32_t mmap_cap,
	uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz,
	int argc, const char *const *argv,
	int envc, const char *const *envp,
	const struct arm64_host_ops *ops,
	struct a64_loaded_img *main_img,
	struct a64_loaded_img *dylib_imgs)
{
	a64_zero(vm, sizeof(*vm));
	vm->sh = &vm->inline_sh;
	struct arm64_shared *sh = vm->sh;
	sh->ops = ops; sh->mmap_pool = mmap_pool; sh->mmap_cap = mmap_cap;
	vm->max_steps = A64_DEFAULT_MAX_STEPS;
#ifdef ARM64RUN_HOST_TEST
	a64_pac_init_fallback(&sh->pac_keys, 0x18e05450deadbeefull ^ (uint64_t)(uintptr_t)vm);
#else
	extern void host_pac_seed(struct a64_pac_keys *pk);
	host_pac_seed(&sh->pac_keys);
#endif

	const uint8_t *slice = file; uint32_t slice_sz = file_sz; int is_fat = 0;
	int frc = a64_select_fat_slice(file, file_sz, &slice, &slice_sz, &is_fat);
	if (frc != 0) return frc;
	sh->is_fat_univ = is_fat ? 1u : 0u;

	uint32_t flags = (slice_sz >= 32u) ? a64_ld32(slice + 24) : 0u;
	uint64_t main_base = (flags & 0x00200000u) ? A64_MAIN_PIE_BASE : 0ull;
	uint32_t arena_used = 0u;

	int rc = a64_map_image(vm, slice, slice_sz, main_base, 1, argv && argv[0] ? argv[0] : "", img_arena, img_arena_sz, &arena_used, main_img);
	if (rc != 0) return rc;

	/* Parse DYLD_INSERT_LIBRARIES=path1:path2 for real interposition/hook dylib injection (#539) */
	uint32_t ins_count = 0u;
	for (int ei = 0; ei < envc; ei++) {
		const char *ev = envp ? envp[ei] : (const char *)0;
		if (!ev || !a64_dyld_pfx(ev, "DYLD_INSERT_LIBRARIES=")) continue;
		const char *p = ev + 22;
		while (*p && ins_count < 4u && sh->ndylibs_loaded < A64_MAX_DYLIBS) {
			char ipath[128]; uint32_t w = 0u;
			while (*p && *p != ':' && w < 127u) ipath[w++] = *p++;
			ipath[w] = '\0';
			if (*p == ':') p++;
			if (w == 0u) continue;
			if (a64_find_loaded_dylib(dylib_imgs, sh->ndylibs_loaded, ipath) >= 0) continue;
			uint32_t idx = sh->ndylibs_loaded, dsz = 0u;
			uint8_t *dbuf = dylib_file_bufs + idx * dylib_buf_sz;
			int lrc = -1;
#ifdef ARM64RUN_HOST_TEST
			if (sh->ops && sh->ops->load_dylib) lrc = sh->ops->load_dylib(ipath, dbuf, dylib_buf_sz, &dsz);
#else
			extern int host_load_dylib_ex(const char *install_name, const struct a64_loaded_img *loader, const struct a64_loaded_img *main_img, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz, char out_path[128]);
			char rpath_buf[128]; rpath_buf[0] = '\0';
			lrc = host_load_dylib_ex(ipath, main_img, main_img, dbuf, dylib_buf_sz, &dsz, rpath_buf);
#endif
			if (lrc != 0) { a64_strcpy_n(sh->last_err_sym, ipath, sizeof(sh->last_err_sym)); return -17; }
			const uint8_t *isl = dbuf; uint32_t isz = dsz; int is_f = 0;
			if (a64_select_fat_slice(dbuf, dsz, &isl, &isz, &is_f) != 0) return -17;
			uint64_t dbase = A64_DYLIB_BASE_START + (uint64_t)idx * A64_DYLIB_BASE_STEP;
			int mrc = a64_map_image(vm, isl, isz, dbase, 0, ipath, img_arena, img_arena_sz, &arena_used, &dylib_imgs[idx]);
			if (mrc != 0) return mrc;
#ifndef ARM64RUN_HOST_TEST
			if (rpath_buf[0]) a64_strcpy_n(dylib_imgs[idx].resolved_path, rpath_buf, sizeof(dylib_imgs[idx].resolved_path));
#endif
			dylib_imgs[idx].is_inserted = 1u;
			sh->ndylibs_loaded++;
			ins_count++;
		}
	}
	uint32_t pre_ins_n = sh->ndylibs_loaded;
	for (uint32_t i = 0u; i < pre_ins_n; i++) {
		rc = a64_resolve_deps_bfs(vm, &dylib_imgs[i], dylib_imgs, img_arena, img_arena_sz, &arena_used, dylib_file_bufs, dylib_buf_sz, (uint32_t *)0);
		if (rc != 0) return rc;
	}

	rc = a64_resolve_deps_bfs(vm, main_img, dylib_imgs, img_arena, img_arena_sz, &arena_used, dylib_file_bufs, dylib_buf_sz, (uint32_t *)0);
	if (rc != 0) return rc;

	/* Fix up non-inserted dylibs first, then inserted hook dylibs (seeing originals), register __interpose, then link main_img */
	for (uint32_t i = 0u; i < sh->ndylibs_loaded; i++) {
		if (dylib_imgs[i].is_inserted) continue;
		rc = a64_apply_chained_fixups(vm, &dylib_imgs[i], dylib_imgs, sh->ndylibs_loaded);
		if (rc != 0) return rc;
	}
	for (uint32_t i = 0u; i < sh->ndylibs_loaded; i++) {
		if (!dylib_imgs[i].is_inserted) continue;
		rc = a64_apply_chained_fixups(vm, &dylib_imgs[i], dylib_imgs, sh->ndylibs_loaded);
		if (rc != 0) return rc;
		a64_register_interposes(vm, &dylib_imgs[i]);
	}
	for (uint32_t i = 0u; i < sh->ndylibs_loaded; i++) {
		if (!dylib_imgs[i].is_inserted) a64_register_interposes(vm, &dylib_imgs[i]);
	}
	rc = a64_apply_chained_fixups(vm, main_img, dylib_imgs, sh->ndylibs_loaded);
	if (rc != 0) return rc;

	rc = a64_setup_stack_ex(vm, stack_buf, stack_sz, argc, argv, envc, envp);
	if (rc != 0) return rc;

	if (out_arena_used) *out_arena_used = arena_used;
	sh->entry_pc = main_img->entry_pc;
	vm->pc = main_img->entry_pc;
	vm->x[30] = A64_RET_SENTINEL;
	return 0;
}

static inline int a64_load_and_link(
	struct arm64_vm *vm, const uint8_t *file, uint32_t file_sz,
	uint8_t *img_arena, uint32_t img_arena_sz, uint8_t *stack_buf, uint32_t stack_sz,
	uint8_t *mmap_pool, uint32_t mmap_cap, uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz,
	int argc, const char *const *argv, const struct arm64_host_ops *ops,
	struct a64_loaded_img *main_img, struct a64_loaded_img *dylib_imgs)
{
	return a64_load_and_link_ex(vm, file, file_sz, img_arena, img_arena_sz, (uint32_t *)0,
	    stack_buf, stack_sz, mmap_pool, mmap_cap, dylib_file_bufs, dylib_buf_sz,
	    argc, argv, 0, (const char *const *)0, ops, main_img, dylib_imgs);
}

static inline int a64_run_one_img_ctors(struct arm64_vm *vm, struct a64_loaded_img *img) {
	if (!img->loaded || img->ctors_done) return 0;
	img->ctors_done = 1u;
	struct arm64_shared *sh = a64_sh(vm);
	uint64_t saved_x[31]; for (int r = 0; r < 31; r++) saved_x[r] = vm->x[r];
	uint32_t saved_nzcv = vm->nzcv;
	for (uint32_t k = 0u; k < img->n_init_off; k++) {
		int rc = a64_call_fn(vm, img->text_base + img->init_off[k]);
		if (rc != 0) return rc;
		sh->ctors_run++;
	}
	for (uint32_t k = 0u; k < img->n_init_abs; k++) {
		uint8_t *p = a64_g2h(vm, img->init_abs[k], 8u, 0);
		if (!p) return -18;
		int rc = a64_call_fn(vm, a64_ld64(p));
		if (rc != 0) return rc;
		sh->ctors_run++;
	}
	for (int r = 0; r < 31; r++) vm->x[r] = saved_x[r];
	vm->nzcv = saved_nzcv;
	return 0;
}

static inline int a64_run_ctors(struct arm64_vm *vm, struct a64_loaded_img *main_img, struct a64_loaded_img *dylib_imgs) {
	struct arm64_shared *sh = a64_sh(vm);
	for (int i = (int)sh->ndylibs_loaded - 1; i >= 0; i--) {
		int rc = a64_run_one_img_ctors(vm, &dylib_imgs[i]);
		if (rc != 0) return rc;
	}
	return a64_run_one_img_ctors(vm, main_img);
}

static inline uint64_t a64_dlopen_runtime(
	struct arm64_vm *vm, const char *path,
	struct a64_loaded_img *main_img, struct a64_loaded_img *dylibs,
	uint8_t *img_arena, uint32_t img_arena_sz, uint32_t *arena_used,
	uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz)
{
	struct arm64_shared *sh = a64_sh(vm);
	a64_spin_lock(&sh->vm_lock);
	int existing = a64_find_loaded_dylib(dylibs, sh->ndylibs_loaded, path);
	if (existing >= 0) { dylibs[existing].refcnt++; a64_spin_unlock(&sh->vm_lock); return (uint64_t)(existing + 1); }
	if (sh->ndylibs_loaded >= A64_MAX_DYLIBS) { a64_spin_unlock(&sh->vm_lock); return 0ull; }
	uint32_t idx = sh->ndylibs_loaded, dsz = 0u;
	uint8_t *dbuf = dylib_file_bufs + idx * dylib_buf_sz;
	int lrc = -1;
	char rpath_buf[128]; rpath_buf[0] = '\0';
#ifdef ARM64RUN_HOST_TEST
	if (sh->ops && sh->ops->load_dylib) lrc = sh->ops->load_dylib(path, dbuf, dylib_buf_sz, &dsz);
#else
	extern int host_load_dylib_ex(const char *install_name, const struct a64_loaded_img *loader, const struct a64_loaded_img *main_img, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz, char out_path[128]);
	lrc = host_load_dylib_ex(path, main_img, main_img, dbuf, dylib_buf_sz, &dsz, rpath_buf);
	if (lrc == 0 && rpath_buf[0]) {
		int dup = a64_find_loaded_dylib(dylibs, sh->ndylibs_loaded, rpath_buf);
		if (dup >= 0) { dylibs[dup].refcnt++; a64_spin_unlock(&sh->vm_lock); return (uint64_t)(dup + 1); }
	}
#endif
	if (lrc != 0) { a64_spin_unlock(&sh->vm_lock); return 0ull; }
	const uint8_t *slice = dbuf; uint32_t slice_sz = dsz; int is_fat = 0;
	if (a64_select_fat_slice(dbuf, dsz, &slice, &slice_sz, &is_fat) != 0) { a64_spin_unlock(&sh->vm_lock); return 0ull; }
	uint64_t dbase = A64_DYLIB_BASE_START + (uint64_t)idx * A64_DYLIB_BASE_STEP;
#ifndef ARM64RUN_HOST_TEST
	extern uint64_t host_dsc_base(const char *path);
	if (rpath_buf[0]) {
		uint64_t dsc_va = host_dsc_base(rpath_buf);
		if (dsc_va != 0ull) dbase = dsc_va;
	}
#endif
	if (a64_map_image(vm, slice, slice_sz, dbase, 0, path, img_arena, img_arena_sz, arena_used, &dylibs[idx]) != 0) {
		a64_spin_unlock(&sh->vm_lock); return 0ull;
	}
	if (rpath_buf[0]) a64_strcpy_n(dylibs[idx].resolved_path, rpath_buf, sizeof(dylibs[idx].resolved_path));
	sh->ndylibs_loaded++;
	uint32_t extra_start = sh->ndylibs_loaded;
	if (a64_resolve_deps_bfs(vm, &dylibs[idx], dylibs, img_arena, img_arena_sz, arena_used, dylib_file_bufs, dylib_buf_sz, &extra_start) != 0) {
		a64_spin_unlock(&sh->vm_lock); return 0ull;
	}
	for (uint32_t i = extra_start; i < sh->ndylibs_loaded; i++) {
		if (a64_apply_chained_fixups(vm, &dylibs[i], dylibs, sh->ndylibs_loaded) != 0) { a64_spin_unlock(&sh->vm_lock); return 0ull; }
	}
	if (a64_apply_chained_fixups(vm, &dylibs[idx], dylibs, sh->ndylibs_loaded) != 0) { a64_spin_unlock(&sh->vm_lock); return 0ull; }
	uint32_t end_n = sh->ndylibs_loaded;
	a64_spin_unlock(&sh->vm_lock);

	for (int i = (int)end_n - 1; i >= (int)extra_start; i--) {
		if (a64_run_one_img_ctors(vm, &dylibs[i]) != 0) return 0ull;
	}
	if (a64_run_one_img_ctors(vm, &dylibs[idx]) != 0) return 0ull;
	return (uint64_t)(idx + 1);
}

static inline uint64_t a64_dlsym_runtime_pc(const struct a64_loaded_img *main_img, const struct a64_loaded_img *dylibs, uint32_t ndylibs, uint64_t handle, const char *sym, uint64_t caller_pc) {
	if (!sym || !sym[0]) return 0ull;
	char ms[128];
	if (sym[0] == '_') a64_strcpy_n(ms, sym, sizeof(ms));
	else { ms[0] = '_'; a64_strcpy_n(ms + 1, sym, sizeof(ms) - 1u); }
	uint64_t addr = 0ull;
	if (handle == 0xffffffffffffffffull /* RTLD_NEXT */) {
		int start_i = 0;
		for (uint32_t i = 0u; i <= ndylibs; i++) {
			const struct a64_loaded_img *im = (i == 0u) ? main_img : &dylibs[i - 1u];
			if (!im || !im->loaded) continue;
			for (uint32_t s = 0u; s < im->n_seg_vma; s++) {
				if (caller_pc >= im->seg_vma[s] && caller_pc - im->seg_vma[s] < im->seg_vmsz[s]) {
					start_i = (int)i; i = ndylibs + 1u; break;
				}
			}
		}
		for (uint32_t i = (uint32_t)start_i; i < ndylibs; i++) {
			if (dylibs[i].loaded && a64_lookup_in_image(dylibs, ndylibs, &dylibs[i], ms, &addr) == 0) return addr;
		}
		return 0ull;
	}
	if (handle == 0xfffffffffffffffbull /* RTLD_MAIN_ONLY */) {
		if (main_img && main_img->loaded && a64_lookup_in_image(dylibs, ndylibs, main_img, ms, &addr) == 0) return addr;
		return 0ull;
	}
	if (handle == 0xfffffffffffffffdull /* RTLD_SELF */) {
		int start_i = 0;
		for (uint32_t i = 0u; i <= ndylibs; i++) {
			const struct a64_loaded_img *im = (i == 0u) ? main_img : &dylibs[i - 1u];
			if (!im || !im->loaded) continue;
			for (uint32_t s = 0u; s < im->n_seg_vma; s++) {
				if (caller_pc >= im->seg_vma[s] && caller_pc - im->seg_vma[s] < im->seg_vmsz[s]) {
					if (a64_lookup_in_image(dylibs, ndylibs, im, ms, &addr) == 0) return addr;
					start_i = (int)i; i = ndylibs + 1u; break;
				}
			}
		}
		for (uint32_t i = (uint32_t)start_i; i < ndylibs; i++) {
			if (dylibs[i].loaded && a64_lookup_in_image(dylibs, ndylibs, &dylibs[i], ms, &addr) == 0) return addr;
		}
		return 0ull;
	}
	if (handle >= 1ull && handle <= (uint64_t)ndylibs) {
		if (a64_lookup_in_image(dylibs, ndylibs, &dylibs[handle - 1ull], ms, &addr) == 0) return addr;
		return 0ull;
	}
	if (main_img && main_img->loaded && a64_lookup_in_image(dylibs, ndylibs, main_img, ms, &addr) == 0) return addr;
	for (uint32_t i = 0u; i < ndylibs; i++) {
		if (dylibs[i].loaded && a64_lookup_in_image(dylibs, ndylibs, &dylibs[i], ms, &addr) == 0) return addr;
	}
	return 0ull;
}
static inline uint64_t a64_dlsym_runtime(const struct a64_loaded_img *main_img, const struct a64_loaded_img *dylibs, uint32_t ndylibs, uint64_t handle, const char *sym) {
	return a64_dlsym_runtime_pc(main_img, dylibs, ndylibs, handle, sym, 0ull);
}

static inline int a64_dladdr_lookup(
	const struct a64_loaded_img *main_img, const struct a64_loaded_img *dylibs, uint32_t ndylibs,
	uint64_t target_va, const struct a64_loaded_img **out_img, const char **out_sname, uint64_t *out_saddr)
{
	const struct a64_loaded_img *hit = (const struct a64_loaded_img *)0;
	for (uint32_t i = 0u; i <= ndylibs; i++) {
		const struct a64_loaded_img *im = (i == 0u) ? main_img : &dylibs[i - 1u];
		if (!im->loaded) continue;
		for (uint32_t s = 0u; s < im->n_seg_vma; s++) {
			if (target_va >= im->seg_vma[s] && target_va - im->seg_vma[s] < im->seg_vmsz[s]) {
				hit = im; break;
			}
		}
		if (hit) break;
	}
	if (!hit) return -1;
	*out_img = hit; *out_sname = (const char *)0; *out_saddr = 0ull;
	uint64_t best_va = 0ull;
	if (hit->sym_off && hit->str_off && hit->nsyms > 0u && hit->nsyms <= 8192u &&
	    hit->sym_off + hit->nsyms * 16u <= hit->file_sz && hit->str_off + hit->str_sz <= hit->file_sz) {
		for (uint32_t k = 0u; k < hit->nsyms; k++) {
			const uint8_t *nl = hit->file + hit->sym_off + k * 16u;
			uint32_t strx = a64_ld32(nl);
			uint8_t ntype = nl[4];
			uint64_t nval = a64_ld64(nl + 8) + hit->slide;
			if ((ntype & 0xe0u) != 0u || (ntype & 0x0eu) != 0x0eu || strx >= hit->str_sz) continue;
			if (nval <= target_va && nval >= best_va) {
				const char *nm = (const char *)(hit->file + hit->str_off + strx);
				if (nm[0] == '_' && nm[1] != '\0') { best_va = nval; *out_sname = nm + 1; *out_saddr = nval; }
			}
		}
	}
	return 0;
}

#endif /* ARM64RUN_DYLD_H */
