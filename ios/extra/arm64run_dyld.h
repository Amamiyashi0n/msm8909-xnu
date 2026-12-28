#ifndef ARM64RUN_DYLD_H
#define ARM64RUN_DYLD_H

/*
 * Freestanding Mach-O-64 & Universal (FAT_MAGIC) dynamic loader supporting:
 *   - FAT_MAGIC universal binary slice selection (ARM64 preferred, ARM64E supported)
 *   - LC_SEGMENT_64 (PIE slide + __PAGEZERO skip)
 *   - LC_LOAD_DYLIB, LC_LOAD_WEAK_DYLIB, LC_REEXPORT_DYLIB, LC_RPATH
 *   - Transitive dependency BFS loading with deduplication & bottom-up ctor order
 *   - LC_DYLD_EXPORTS_TRIE (iterative ULEB128 radix trie + EXPORT_SYMBOL_FLAGS_REEXPORT)
 *   - LC_DYLD_CHAINED_FIXUPS (ptr_fmt 6=64_OFFSET, 2=64, 1=ARM64E, 12=ARM64E_USERLAND24 24-bit ord)
 *   - S_MOD_INIT_FUNC_POINTERS (0x9) & S_INIT_FUNC_OFFSETS (0x16) constructors
 *   - Runtime dlopen/dlsym/dlclose & _dyld_image_count/_dyld_get_image_header support
 *   - Full host envp forwarding onto guest 64-bit stack
 */
#include "arm64run_vm.h"

#define A64_EXP_FLAG_REEXPORT 0x08u

struct a64_loaded_img {
	uint64_t slide;
	uint64_t text_base;
	uint64_t entry_pc;
	int      have_entry;
	uint32_t loaded;
	uint32_t refcnt;
	uint32_t ctors_done;
	char     install_name[96];
	const uint8_t *file;
	uint32_t file_sz;
	uint32_t exp_off;
	uint32_t exp_sz;
	uint32_t fix_off;
	uint32_t fix_sz;
	uint32_t n_deps;
	char     deps[A64_MAX_DYLIBS][96];
	uint8_t  dep_weak[A64_MAX_DYLIBS];
	uint8_t  dep_reexp[A64_MAX_DYLIBS];
	int      dep_idx[A64_MAX_DYLIBS]; /* resolved index into dylibs[], or -1 */
	uint32_t n_rpaths;
	char     rpaths[4][64];
	uint32_t n_init_abs;
	uint64_t init_abs[16];
	uint32_t n_init_off;
	uint32_t init_off[16];
	uint32_t n_seg_vma;
	uint64_t seg_vma[8];
	uint64_t seg_vmsz[8];
};

static inline uint32_t a64_be32(const uint8_t *p) {
	return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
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
	*out_slice = file;
	*out_sz = file_sz;
	*out_is_fat = 0;
	if (file_sz < 8u || a64_be32(file) != A64_FAT_MAGIC) return 0;
	uint32_t nfat = a64_be32(file + 4);
	if (nfat == 0u || nfat > 16u || 8u + nfat * 20u > file_sz) return -1;
	int best = -1;
	uint32_t best_off = 0u, best_sz = 0u;
	for (uint32_t i = 0u; i < nfat; i++) {
		const uint8_t *fa = file + 8u + i * 20u;
		uint32_t ct = a64_be32(fa + 0);
		uint32_t sub = a64_be32(fa + 4) & 0x00ffffffu;
		uint32_t off = a64_be32(fa + 8);
		uint32_t sz = a64_be32(fa + 12);
		if (ct != A64_CPU_TYPE_ARM64 || sz < 32u || off > file_sz || sz > file_sz - off) continue;
		if (best < 0 || sub == 0u) {
			best = (int)i;
			best_off = off;
			best_sz = sz;
			if (sub == 0u) break; /* prefer plain arm64 if both present */
		}
	}
	if (best < 0) return -3;
	*out_slice = file + best_off;
	*out_sz = best_sz;
	*out_is_fat = 1;
	return 0;
}

static inline int a64_read_uleb128(const uint8_t **pp, const uint8_t *end, uint64_t *out) {
	uint64_t val = 0ull;
	uint32_t sh = 0u;
	while (*pp < end && sh < 64u) {
		uint8_t b = *(*pp)++;
		val |= (uint64_t)(b & 0x7fu) << sh;
		if ((b & 0x80u) == 0u) { *out = val; return 0; }
		sh += 7u;
	}
	return -1;
}

/* Iterative ULEB128 export trie lookup; returns 0=found offset, 1=re-export, -1=miss */
static inline int a64_trie_lookup_raw(
	const uint8_t *trie, uint32_t trie_sz, const char *sym,
	uint64_t *out_off, uint32_t *out_reexp_ord, char *out_reexp_sym, size_t reexp_cap)
{
	if (!trie || trie_sz == 0u || !sym) return -1;
	const uint8_t *end = trie + trie_sz;
	uint32_t node_off = 0u;
	size_t pos = 0u;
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
					} else {
						a64_strcpy_n(out_reexp_sym, sym, reexp_cap);
					}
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
			size_t k = 0u;
			int ok = 1;
			while (p < end && *p != 0u) {
				if (sym[pos + k] != (char)*p) ok = 0;
				p++; k++;
			}
			if (p >= end) return -1;
			p++;
			uint64_t child_off = 0ull;
			if (a64_read_uleb128(&p, end, &child_off) != 0) return -1;
			if (ok && k > 0u) {
				pos += k;
				node_off = (uint32_t)child_off;
				matched = 1;
				break;
			}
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
	a64_zero(img, sizeof(*img));
	img->file = file;
	img->file_sz = file_sz;
	img->loaded = 1u;
	img->refcnt = 1u;
	if (fallback_name) a64_strcpy_n(img->install_name, fallback_name, sizeof(img->install_name));
	for (uint32_t k = 0u; k < A64_MAX_DYLIBS; k++) img->dep_idx[k] = -1;

	if (file_sz < 32u || a64_ld32(file) != A64_MH_MAGIC_64) return -2;
	if (a64_ld32(file + 4) != A64_CPU_TYPE_ARM64) return -3;
	uint32_t cpusub = a64_ld32(file + 8) & 0x00ffffffu;
	uint32_t ftype = a64_ld32(file + 12);
	if (is_main && ftype != A64_MH_EXECUTE) return -4;
	if (!is_main && ftype != A64_MH_DYLIB) return -4;
	if (is_main && cpusub == A64_CPU_SUBTYPE_ARM64E) vm->is_arm64e = 1u;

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

	uint64_t entry_off = 0ull;
	int have_entry_off = 0;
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
			if (img->n_seg_vma < 8u) {
				img->seg_vma[img->n_seg_vma] = load_addr;
				img->seg_vmsz[img->n_seg_vma] = vmsize;
				img->n_seg_vma++;
			}
			if (initprot != 0u && vmsize > 0ull) {
				if (fileoff + filesize > (uint64_t)file_sz || filesize > vmsize) return -7;
				uint64_t avm = (vmsize + 15ull) & ~15ull;
				if (avm > (uint64_t)(arena_sz - *arena_used) || vm->nsegs >= A64_MAX_SEGS) return -8;
				uint8_t *dst = img_arena + *arena_used;
				a64_zero(dst, (size_t)avm);
				if (filesize > 0ull) a64_copy(dst, file + (size_t)fileoff, (size_t)filesize);
				struct arm64_seg *s = &vm->segs[vm->nsegs++];
				s->vmaddr = load_addr; s->vmsize = avm; s->prot = initprot; s->host = dst;
				*arena_used += (uint32_t)avm;
				if (fileoff == 0ull && filesize > 0ull && img->text_base == 0ull) img->text_base = load_addr;
			}
			for (uint32_t si = 0u; si < nsects && off + 72u + (si + 1u) * 80u <= off + cmdsize; si++) {
				const uint8_t *sec = file + off + 72u + si * 80u;
				uint64_t saddr = a64_ld64(sec + 32);
				uint64_t ssize = a64_ld64(sec + 40);
				uint32_t soff = a64_ld32(sec + 48);
				uint32_t stype = a64_ld32(sec + 64) & 0xffu;
				if (stype == 0x09u) {
					for (uint32_t k = 0u; k + 8u <= (uint32_t)ssize && img->n_init_abs < 16u; k += 8u) {
						img->init_abs[img->n_init_abs++] = saddr + img->slide + (uint64_t)k;
					}
				} else if (stype == 0x16u && soff + (uint32_t)ssize <= file_sz) {
					for (uint32_t k = 0u; k + 4u <= (uint32_t)ssize && img->n_init_off < 16u; k += 4u) {
						img->init_off[img->n_init_off++] = a64_ld32(file + soff + k);
					}
				}
			}
		} else if (cmd == 0x0du /* LC_ID_DYLIB */ && cmdsize >= 24u && !is_main) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 95u && file[off + n_off + w] != 0u) {
					img->install_name[w] = (char)file[off + n_off + w];
					w++;
				}
				img->install_name[w] = '\0';
			}
		} else if (cmd == A64_LC_BUILD_VERSION && cmdsize >= 24u && is_main) {
			vm->has_build_ver = 1u;
			vm->bv_platform = a64_ld32(file + off + 8);
			vm->bv_minos = a64_ld32(file + off + 12);
			vm->bv_sdk = a64_ld32(file + off + 16);
		} else if (cmd == A64_LC_MAIN && cmdsize >= 24u && is_main) {
			entry_off = a64_ld64(file + off + 8);
			have_entry_off = 1;
		} else if (cmd == A64_LC_UNIXTHREAD && cmdsize >= 16u + 34u * 8u && is_main) {
			if (a64_ld32(file + off + 8) == A64_ARM_THREAD_STATE64 && a64_ld32(file + off + 12) >= 66u) {
				const uint8_t *st = file + off + 16;
				for (uint32_t r = 0u; r < 31u; r++) vm->x[r] = a64_ld64(st + r * 8u);
				vm->sp = a64_ld64(st + 31u * 8u);
				img->entry_pc = a64_ld64(st + 32u * 8u) + img->slide;
				img->have_entry = 1;
			}
		} else if (cmd == A64_LC_DYLD_EXPORTS_TRIE && cmdsize >= 16u) {
			img->exp_off = a64_ld32(file + off + 8);
			img->exp_sz = a64_ld32(file + off + 12);
		} else if (cmd == A64_LC_DYLD_CHAINED_FIXUPS && cmdsize >= 16u) {
			img->fix_off = a64_ld32(file + off + 8);
			img->fix_sz = a64_ld32(file + off + 12);
		} else if ((cmd == A64_LC_LOAD_DYLIB || cmd == A64_LC_LOAD_WEAK_DYLIB || cmd == A64_LC_REEXPORT_DYLIB) &&
		           cmdsize >= 24u && img->n_deps < A64_MAX_DYLIBS) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 95u && file[off + n_off + w] != 0u) {
					img->deps[img->n_deps][w] = (char)file[off + n_off + w];
					w++;
				}
				img->deps[img->n_deps][w] = '\0';
				img->dep_weak[img->n_deps] = (cmd == A64_LC_LOAD_WEAK_DYLIB) ? 1u : 0u;
				img->dep_reexp[img->n_deps] = (cmd == A64_LC_REEXPORT_DYLIB) ? 1u : 0u;
				img->n_deps++;
			}
		} else if (cmd == A64_LC_RPATH && cmdsize >= 12u && img->n_rpaths < 4u) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 63u && file[off + n_off + w] != 0u) {
					img->rpaths[img->n_rpaths][w] = (char)file[off + n_off + w];
					w++;
				}
				img->rpaths[img->n_rpaths][w] = '\0';
				img->n_rpaths++;
			}
		}
		off += cmdsize;
	}
	if (is_main && !img->have_entry && have_entry_off && img->text_base != 0ull) {
		img->entry_pc = img->text_base + entry_off;
		img->have_entry = 1;
	}
	return (is_main && !img->have_entry) ? -9 : 0;
}

static inline int a64_find_loaded_dylib(const struct a64_loaded_img *dylibs, uint32_t ndylibs, const char *name) {
	const char *bn = a64_basename(name);
	for (uint32_t i = 0u; i < ndylibs; i++) {
		if (!dylibs[i].loaded) continue;
		if (a64_streq(dylibs[i].install_name, name) || a64_streq(a64_basename(dylibs[i].install_name), bn)) {
			return (int)i;
		}
	}
	return -1;
}

static inline int a64_lookup_in_image(
	const struct a64_loaded_img *dylibs, uint32_t ndylibs,
	const struct a64_loaded_img *start_img, const char *name, uint64_t *out_addr)
{
	const struct a64_loaded_img *cur = start_img;
	char sym_buf[128];
	a64_strcpy_n(sym_buf, name, sizeof(sym_buf));
	for (uint32_t hop = 0u; hop < 8u && cur && cur->loaded; hop++) {
		if (cur->exp_off + cur->exp_sz <= cur->file_sz && cur->exp_sz > 0u) {
			uint64_t soff = 0ull;
			uint32_t rord = 0u;
			char next_sym[128];
			next_sym[0] = '\0';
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
		}
		/* Follow LC_REEXPORT_DYLIB children */
		int followed = 0;
		for (uint32_t di = 0u; di < cur->n_deps; di++) {
			if (cur->dep_reexp[di] && cur->dep_idx[di] >= 0 && cur->dep_idx[di] < (int)ndylibs) {
				if (a64_lookup_in_image(dylibs, ndylibs, &dylibs[cur->dep_idx[di]], sym_buf, out_addr) == 0) return 0;
				followed = 1;
			}
		}
		(void)followed;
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

static inline int a64_apply_chained_fixups(
	struct arm64_vm *vm, const struct a64_loaded_img *img,
	const struct a64_loaded_img *dylibs, uint32_t ndylibs)
{
	if (img->fix_off == 0u || img->fix_sz < 28u || img->fix_off + img->fix_sz > img->file_sz) return 0;
	const uint8_t *base = img->file + img->fix_off;
	uint32_t starts_off = a64_ld32(base + 4);
	uint32_t imp_off = a64_ld32(base + 8);
	uint32_t syms_off = a64_ld32(base + 12);
	uint32_t imp_cnt = a64_ld32(base + 16);
	uint32_t imp_fmt = a64_ld32(base + 20);
	if (starts_off + 4u > img->fix_sz || imp_fmt != 1u) return -12;

	const uint8_t *st = base + starts_off;
	uint32_t seg_cnt = a64_ld32(st);
	for (uint32_t si = 0u; si < seg_cnt && si < img->n_seg_vma; si++) {
		uint32_t sio = a64_ld32(st + 4u + si * 4u);
		if (sio == 0u || starts_off + sio + 24u > img->fix_sz) continue;
		const uint8_t *si_ptr = st + sio;
		uint16_t pg_sz = a64_ld16(si_ptr + 4);
		uint16_t ptr_fmt = a64_ld16(si_ptr + 6);
		uint64_t seg_off = a64_ld64(si_ptr + 8);
		uint16_t pg_cnt = a64_ld16(si_ptr + 20);
		uint32_t stride = (ptr_fmt == 1u || ptr_fmt == 12u) ? 8u : 4u;
		uint64_t seg_va = img->text_base + seg_off;
		for (uint16_t pi = 0u; pi < pg_cnt; pi++) {
			uint16_t pstart = a64_ld16(si_ptr + 22u + (uint32_t)pi * 2u);
			if (pstart == 0xffffu) continue;
			uint64_t cur_va = seg_va + (uint64_t)pi * (uint64_t)pg_sz + (uint64_t)pstart;
			for (uint32_t guard = 0u; guard < 2048u; guard++) {
				uint8_t *hp = a64_g2h(vm, cur_va, 8u, 1);
				if (!hp) return -13;
				uint64_t raw = a64_ld64(hp);
				uint32_t next = 0u;
				if (ptr_fmt == 6u || ptr_fmt == 2u) {
					int is_bind = (raw >> 63) != 0ull;
					next = (uint32_t)((raw >> 51) & 0xfffu);
					if (is_bind) {
						uint32_t ord = (uint32_t)(raw & 0xffffffull);
						uint64_t addend = (raw >> 24) & 0xffull;
						if (ord >= imp_cnt || imp_off + (ord + 1u) * 4u > img->fix_sz) return -14;
						uint32_t imp = a64_ld32(base + imp_off + ord * 4u);
						int lib_ord = (int)(imp & 0xffu);
						int weak_imp = ((imp >> 8) & 1u) != 0u;
						uint32_t noff = imp >> 9;
						if (syms_off + noff >= img->fix_sz) return -14;
						uint64_t sym_va = 0ull;
						if (a64_resolve_sym(img, dylibs, ndylibs, lib_ord, (const char *)(base + syms_off + noff), &sym_va) != 0) {
							if (weak_imp) { a64_st64(hp, 0ull); vm->fixups_applied++; if (next == 0u) break; cur_va += (uint64_t)next * (uint64_t)stride; continue; }
							return -15;
						}
						a64_st64(hp, sym_va + addend);
					} else {
						uint64_t tgt = raw & 0xfffffffffull;
						uint64_t hi8 = (raw >> 36) & 0xffull;
						uint64_t patched = (ptr_fmt == 6u) ? (img->text_base + tgt) : (img->slide + tgt);
						a64_st64(hp, patched | (hi8 << 56));
					}
				} else if (ptr_fmt == 1u || ptr_fmt == 12u) {
					int is_auth = (raw >> 63) != 0ull;
					int is_bind = ((raw >> 62) & 1ull) != 0ull;
					next = (uint32_t)((raw >> 51) & 0x7ffu);
					if (is_bind) {
						uint32_t ord = (ptr_fmt == 12u) ? (uint32_t)(raw & 0xffffffull) : (uint32_t)(raw & 0xffffull);
						if (ord >= imp_cnt || imp_off + (ord + 1u) * 4u > img->fix_sz) return -14;
						uint32_t imp = a64_ld32(base + imp_off + ord * 4u);
						int lib_ord = (int)(imp & 0xffu);
						int weak_imp = ((imp >> 8) & 1u) != 0u;
						uint32_t noff = imp >> 9;
						if (syms_off + noff >= img->fix_sz) return -14;
						uint64_t sym_va = 0ull;
						if (a64_resolve_sym(img, dylibs, ndylibs, lib_ord, (const char *)(base + syms_off + noff), &sym_va) != 0) {
							if (weak_imp) { a64_st64(hp, 0ull); vm->fixups_applied++; if (next == 0u) break; cur_va += (uint64_t)next * (uint64_t)stride; continue; }
							return -15;
						}
						a64_st64(hp, sym_va);
					} else if (is_auth) {
						uint64_t tgt = raw & 0xffffffffull;
						a64_st64(hp, img->text_base + tgt);
					} else {
						uint64_t tgt = raw & 0x7ffffffffffull;
						uint64_t hi8 = (raw >> 43) & 0xffull;
						uint64_t patched = (ptr_fmt == 12u) ? (img->text_base + tgt) : (img->slide + tgt);
						a64_st64(hp, patched | (hi8 << 56));
					}
				} else {
					return -16;
				}
				vm->fixups_applied++;
				if (next == 0u) break;
				cur_va += (uint64_t)next * (uint64_t)stride;
			}
		}
	}
	return 0;
}

static inline int a64_setup_stack_ex(
	struct arm64_vm *vm, uint8_t *stack_buf, uint32_t stack_sz,
	int argc, const char *const *argv, int envc, const char *const *envp)
{
	if (vm->nsegs >= A64_MAX_SEGS || stack_sz < 4096u) return -10;
	a64_zero(stack_buf, stack_sz);
	struct arm64_seg *ss = &vm->segs[vm->nsegs++];
	ss->vmaddr = A64_STACK_BASE; ss->vmsize = stack_sz; ss->prot = 3u; ss->host = stack_buf;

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
		a64_copy(hp, s, sl); hp[sl] = 0u;
		genvp[i] = str_cursor;
	}
	for (int i = ac - 1; i >= 0; i--) {
		const char *s = argv[i] ? argv[i] : "";
		size_t sl = 0u; while (s[sl] && sl < 120u) sl++;
		str_cursor -= (uint64_t)(sl + 1u);
		uint8_t *hp = a64_g2h(vm, str_cursor, (uint64_t)(sl + 1u), 1);
		if (!hp) return -11;
		a64_copy(hp, s, sl); hp[sl] = 0u;
		gargv[i] = str_cursor;
	}
	uint64_t sp = (str_cursor - 256ull) & ~15ull;
	uint64_t slot = sp;
	uint8_t *hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, (uint64_t)ac); slot += 8u;
	for (int i = 0; i < ac; i++) {
		hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
		a64_st64(hp, gargv[i]); slot += 8u;
	}
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, 0ull); slot += 8u;
	uint64_t env_ptr = slot;
	for (int i = 0; i < ec; i++) {
		hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
		a64_st64(hp, genvp[i]); slot += 8u;
	}
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, 0ull);
	vm->sp = sp;
	vm->x[0] = (uint64_t)ac;
	vm->x[1] = sp + 8u;
	vm->x[2] = env_ptr;
	return 0;
}

static inline int a64_setup_stack(struct arm64_vm *vm, uint8_t *stack_buf, uint32_t stack_sz, int argc, const char *const *argv) {
	return a64_setup_stack_ex(vm, stack_buf, stack_sz, argc, argv, 0, (const char *const *)0);
}

static inline int a64_resolve_deps_bfs(
	struct arm64_vm *vm,
	struct a64_loaded_img *root_img,
	struct a64_loaded_img *dylibs,
	uint8_t *img_arena, uint32_t img_arena_sz, uint32_t *arena_used,
	uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz,
	uint32_t *out_start_idx)
{
	uint32_t start = vm->ndylibs_loaded;
	if (out_start_idx) *out_start_idx = start;

	/* Iterative BFS over root_img and newly discovered transitive dylibs */
	struct a64_loaded_img *queue[A64_MAX_DYLIBS + 1u];
	uint32_t qh = 0u, qt = 0u;
	queue[qt++] = root_img;

	while (qh < qt) {
		struct a64_loaded_img *cur = queue[qh++];
		for (uint32_t i = 0u; i < cur->n_deps; i++) {
			int existing = a64_find_loaded_dylib(dylibs, vm->ndylibs_loaded, cur->deps[i]);
			if (existing >= 0) {
				cur->dep_idx[i] = existing;
				dylibs[existing].refcnt++;
				continue;
			}
			if (vm->ndylibs_loaded >= A64_MAX_DYLIBS) {
				if (cur->dep_weak[i]) continue;
				return -17;
			}
			uint32_t idx = vm->ndylibs_loaded;
			uint32_t dsz = 0u;
			uint8_t *dbuf = dylib_file_bufs + idx * dylib_buf_sz;
			int lrc = -1;
#ifdef ARM64RUN_HOST_TEST
			if (vm->ops && vm->ops->load_dylib) lrc = vm->ops->load_dylib(cur->deps[i], dbuf, dylib_buf_sz, &dsz);
#else
			extern int host_load_dylib(const char *install_name, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz);
			lrc = host_load_dylib(cur->deps[i], dbuf, dylib_buf_sz, &dsz);
#endif
			if (lrc != 0) {
				if (cur->dep_weak[i]) continue;
				return -17;
			}
			const uint8_t *slice = dbuf;
			uint32_t slice_sz = dsz;
			int is_fat = 0;
			if (a64_select_fat_slice(dbuf, dsz, &slice, &slice_sz, &is_fat) != 0) return -17;
			uint64_t dbase = A64_DYLIB_BASE_START + (uint64_t)idx * A64_DYLIB_BASE_STEP;
			int mrc = a64_map_image(vm, slice, slice_sz, dbase, 0, cur->deps[i], img_arena, img_arena_sz, arena_used, &dylibs[idx]);
			if (mrc != 0) return mrc;
			cur->dep_idx[i] = (int)idx;
			vm->ndylibs_loaded++;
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
	vm->ops = ops;
	vm->mmap_pool = mmap_pool;
	vm->mmap_cap = mmap_cap;
	vm->max_steps = A64_DEFAULT_MAX_STEPS;

	const uint8_t *slice = file;
	uint32_t slice_sz = file_sz;
	int is_fat = 0;
	int frc = a64_select_fat_slice(file, file_sz, &slice, &slice_sz, &is_fat);
	if (frc != 0) return frc;
	vm->is_fat_univ = is_fat ? 1u : 0u;

	uint32_t flags = (slice_sz >= 32u) ? a64_ld32(slice + 24) : 0u;
	uint64_t main_base = (flags & 0x00200000u) ? A64_MAIN_PIE_BASE : 0ull;
	uint32_t arena_used = 0u;

	int rc = a64_map_image(vm, slice, slice_sz, main_base, 1, argv && argv[0] ? argv[0] : "", img_arena, img_arena_sz, &arena_used, main_img);
	if (rc != 0) return rc;

	rc = a64_resolve_deps_bfs(vm, main_img, dylib_imgs, img_arena, img_arena_sz, &arena_used, dylib_file_bufs, dylib_buf_sz, (uint32_t *)0);
	if (rc != 0) return rc;

	for (uint32_t i = 0u; i < vm->ndylibs_loaded; i++) {
		rc = a64_apply_chained_fixups(vm, &dylib_imgs[i], dylib_imgs, vm->ndylibs_loaded);
		if (rc != 0) return rc;
	}
	rc = a64_apply_chained_fixups(vm, main_img, dylib_imgs, vm->ndylibs_loaded);
	if (rc != 0) return rc;

	rc = a64_setup_stack_ex(vm, stack_buf, stack_sz, argc, argv, envc, envp);
	if (rc != 0) return rc;

	if (out_arena_used) *out_arena_used = arena_used;
	vm->entry_pc = main_img->entry_pc;
	vm->pc = main_img->entry_pc;
	return 0;
}

static inline int a64_load_and_link(
	struct arm64_vm *vm,
	const uint8_t *file, uint32_t file_sz,
	uint8_t *img_arena, uint32_t img_arena_sz,
	uint8_t *stack_buf, uint32_t stack_sz,
	uint8_t *mmap_pool, uint32_t mmap_cap,
	uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz,
	int argc, const char *const *argv,
	const struct arm64_host_ops *ops,
	struct a64_loaded_img *main_img,
	struct a64_loaded_img *dylib_imgs)
{
	return a64_load_and_link_ex(vm, file, file_sz, img_arena, img_arena_sz, (uint32_t *)0,
	    stack_buf, stack_sz, mmap_pool, mmap_cap, dylib_file_bufs, dylib_buf_sz,
	    argc, argv, 0, (const char *const *)0, ops, main_img, dylib_imgs);
}

static inline int a64_run_one_img_ctors(struct arm64_vm *vm, struct a64_loaded_img *img) {
	if (!img->loaded || img->ctors_done) return 0;
	img->ctors_done = 1u;
	uint64_t saved_x[31];
	for (int r = 0; r < 31; r++) saved_x[r] = vm->x[r];
	uint32_t saved_nzcv = vm->nzcv;
	for (uint32_t k = 0u; k < img->n_init_off; k++) {
		int rc = a64_call_fn(vm, img->text_base + img->init_off[k]);
		if (rc != 0) return rc;
		vm->ctors_run++;
	}
	for (uint32_t k = 0u; k < img->n_init_abs; k++) {
		uint8_t *p = a64_g2h(vm, img->init_abs[k], 8u, 0);
		if (!p) return -18;
		int rc = a64_call_fn(vm, a64_ld64(p));
		if (rc != 0) return rc;
		vm->ctors_run++;
	}
	for (int r = 0; r < 31; r++) vm->x[r] = saved_x[r];
	vm->nzcv = saved_nzcv;
	return 0;
}

/* Bottom-up topological init: deepest dependencies run constructors first */
static inline int a64_run_ctors(struct arm64_vm *vm, struct a64_loaded_img *main_img, struct a64_loaded_img *dylib_imgs) {
	for (int i = (int)vm->ndylibs_loaded - 1; i >= 0; i--) {
		int rc = a64_run_one_img_ctors(vm, &dylib_imgs[i]);
		if (rc != 0) return rc;
	}
	return a64_run_one_img_ctors(vm, main_img);
}

static inline uint64_t a64_dlopen_runtime(
	struct arm64_vm *vm, const char *path,
	struct a64_loaded_img *dylibs,
	uint8_t *img_arena, uint32_t img_arena_sz, uint32_t *arena_used,
	uint8_t *dylib_file_bufs, uint32_t dylib_buf_sz)
{
	int existing = a64_find_loaded_dylib(dylibs, vm->ndylibs_loaded, path);
	if (existing >= 0) {
		dylibs[existing].refcnt++;
		return (uint64_t)(existing + 1);
	}
	if (vm->ndylibs_loaded >= A64_MAX_DYLIBS) return 0ull;
	uint32_t idx = vm->ndylibs_loaded;
	uint32_t dsz = 0u;
	uint8_t *dbuf = dylib_file_bufs + idx * dylib_buf_sz;
	int lrc = -1;
#ifdef ARM64RUN_HOST_TEST
	if (vm->ops && vm->ops->load_dylib) lrc = vm->ops->load_dylib(path, dbuf, dylib_buf_sz, &dsz);
#else
	extern int host_load_dylib(const char *install_name, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz);
	lrc = host_load_dylib(path, dbuf, dylib_buf_sz, &dsz);
#endif
	if (lrc != 0) return 0ull;
	const uint8_t *slice = dbuf; uint32_t slice_sz = dsz; int is_fat = 0;
	if (a64_select_fat_slice(dbuf, dsz, &slice, &slice_sz, &is_fat) != 0) return 0ull;
	uint64_t dbase = A64_DYLIB_BASE_START + (uint64_t)idx * A64_DYLIB_BASE_STEP;
	if (a64_map_image(vm, slice, slice_sz, dbase, 0, path, img_arena, img_arena_sz, arena_used, &dylibs[idx]) != 0) return 0ull;
	vm->ndylibs_loaded++;

	uint32_t extra_start = vm->ndylibs_loaded;
	if (a64_resolve_deps_bfs(vm, &dylibs[idx], dylibs, img_arena, img_arena_sz, arena_used, dylib_file_bufs, dylib_buf_sz, &extra_start) != 0) return 0ull;
	for (uint32_t i = extra_start; i < vm->ndylibs_loaded; i++) {
		if (a64_apply_chained_fixups(vm, &dylibs[i], dylibs, vm->ndylibs_loaded) != 0) return 0ull;
	}
	if (a64_apply_chained_fixups(vm, &dylibs[idx], dylibs, vm->ndylibs_loaded) != 0) return 0ull;
	for (int i = (int)vm->ndylibs_loaded - 1; i >= (int)extra_start; i--) {
		if (a64_run_one_img_ctors(vm, &dylibs[i]) != 0) return 0ull;
	}
	if (a64_run_one_img_ctors(vm, &dylibs[idx]) != 0) return 0ull;
	return (uint64_t)(idx + 1);
}

static inline uint64_t a64_dlsym_runtime(const struct a64_loaded_img *dylibs, uint32_t ndylibs, uint64_t handle, const char *sym) {
	if (!sym || !sym[0]) return 0ull;
	char ms[128];
	if (sym[0] == '_') a64_strcpy_n(ms, sym, sizeof(ms));
	else { ms[0] = '_'; a64_strcpy_n(ms + 1, sym, sizeof(ms) - 1u); }
	uint64_t addr = 0ull;
	if (handle >= 1ull && handle <= (uint64_t)ndylibs) {
		if (a64_lookup_in_image(dylibs, ndylibs, &dylibs[handle - 1ull], ms, &addr) == 0) return addr;
		return 0ull;
	}
	for (uint32_t i = 0u; i < ndylibs; i++) {
		if (dylibs[i].loaded && a64_lookup_in_image(dylibs, ndylibs, &dylibs[i], ms, &addr) == 0) return addr;
	}
	return 0ull;
}

#endif /* ARM64RUN_DYLD_H */
