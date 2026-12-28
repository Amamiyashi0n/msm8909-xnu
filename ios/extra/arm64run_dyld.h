#ifndef ARM64RUN_DYLD_H
#define ARM64RUN_DYLD_H

/*
 * Freestanding Mach-O-64 dynamic loader supporting:
 *   - LC_SEGMENT_64 (PIE slide + __PAGEZERO skip)
 *   - LC_LOAD_DYLIB (resolves /usr/lib/libSystem.B.dylib -> /extra/libSystem64.dylib)
 *   - LC_DYLD_EXPORTS_TRIE (iterative ULEB128 radix trie export lookup)
 *   - LC_DYLD_CHAINED_FIXUPS (ptr_fmt 6=64_OFFSET, 2=64, 1=ARM64E, 12=ARM64E_USERLAND24)
 *   - S_MOD_INIT_FUNC_POINTERS (0x9) & S_INIT_FUNC_OFFSETS (0x16) constructors
 *   - LC_MAIN & LC_UNIXTHREAD (ARM_THREAD_STATE64) + LC_BUILD_VERSION
 */
#include "arm64run_vm.h"

struct a64_loaded_img {
	uint64_t slide;
	uint64_t text_base;
	uint64_t entry_pc;
	int      have_entry;
	const uint8_t *file;
	uint32_t file_sz;
	uint32_t exp_off;
	uint32_t exp_sz;
	uint32_t fix_off;
	uint32_t fix_sz;
	uint32_t n_deps;
	char     deps[A64_MAX_DYLIBS][64];
	uint32_t n_init_abs;
	uint64_t init_abs[16];
	uint32_t n_init_off;
	uint32_t init_off[16];
	uint32_t n_seg_vma;
	uint64_t seg_vma[8];
	uint64_t seg_vmsz[8];
};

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

/* Iterative ULEB128 export trie lookup (zero recursion risk on ARMv7k) */
static inline int a64_trie_lookup(const uint8_t *trie, uint32_t trie_sz, const char *sym, uint64_t *out_off) {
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
			uint64_t flags = 0ull, sym_off = 0ull;
			if (a64_read_uleb128(&p, end, &flags) != 0) return -1;
			if (flags & 0x08u) return -1; /* re-export not supported here */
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
			p++; /* skip NUL */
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
	uint64_t force_base, int is_main,
	uint8_t *img_arena, uint32_t arena_sz, uint32_t *arena_used,
	struct a64_loaded_img *img)
{
	a64_zero(img, sizeof(*img));
	img->file = file;
	img->file_sz = file_sz;
	if (file_sz < 32u || a64_ld32(file) != A64_MH_MAGIC_64) return -2;
	if (a64_ld32(file + 4) != A64_CPU_TYPE_ARM64) return -3;
	uint32_t cpusub = a64_ld32(file + 8) & 0x00ffffffu;
	uint32_t ftype = a64_ld32(file + 12);
	if (is_main && ftype != A64_MH_EXECUTE) return -4;
	if (!is_main && ftype != A64_MH_DYLIB) return -4;
	if (is_main && cpusub == A64_CPU_SUBTYPE_ARM64E) vm->is_arm64e = 1u;

	uint32_t ncmds = a64_ld32(file + 16), sizeofcmds = a64_ld32(file + 20);
	if (32u + sizeofcmds > file_sz || ncmds > 256u) return -5;

	/* First pass: find lowest nonzero segment vmaddr to compute PIE/dylib slide */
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
				if (stype == 0x09u) { /* S_MOD_INIT_FUNC_POINTERS */
					for (uint32_t k = 0u; k + 8u <= (uint32_t)ssize && img->n_init_abs < 16u; k += 8u) {
						img->init_abs[img->n_init_abs++] = saddr + img->slide + (uint64_t)k;
					}
				} else if (stype == 0x16u && soff + (uint32_t)ssize <= file_sz) { /* S_INIT_FUNC_OFFSETS */
					for (uint32_t k = 0u; k + 4u <= (uint32_t)ssize && img->n_init_off < 16u; k += 4u) {
						img->init_off[img->n_init_off++] = a64_ld32(file + soff + k);
					}
				}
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
		} else if (cmd == A64_LC_LOAD_DYLIB && cmdsize >= 24u && img->n_deps < A64_MAX_DYLIBS) {
			uint32_t n_off = a64_ld32(file + off + 8);
			if (n_off < cmdsize) {
				uint32_t w = 0u;
				while (n_off + w < cmdsize && w < 63u && file[off + n_off + w] != 0u) {
					img->deps[img->n_deps][w] = (char)file[off + n_off + w];
					w++;
				}
				img->deps[img->n_deps][w] = '\0';
				img->n_deps++;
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

static inline int a64_resolve_sym(const struct a64_loaded_img *dylibs, uint32_t ndylibs, int lib_ord, const char *name, uint64_t *out_addr) {
	if (lib_ord >= 1 && (uint32_t)lib_ord <= ndylibs) {
		const struct a64_loaded_img *d = &dylibs[lib_ord - 1];
		uint64_t soff = 0ull;
		if (d->exp_off + d->exp_sz <= d->file_sz && a64_trie_lookup(d->file + d->exp_off, d->exp_sz, name, &soff) == 0) {
			*out_addr = d->text_base + soff;
			return 0;
		}
	}
	for (uint32_t i = 0u; i < ndylibs; i++) {
		const struct a64_loaded_img *d = &dylibs[i];
		uint64_t soff = 0ull;
		if (d->exp_off + d->exp_sz <= d->file_sz && a64_trie_lookup(d->file + d->exp_off, d->exp_sz, name, &soff) == 0) {
			*out_addr = d->text_base + soff;
			return 0;
		}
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
			for (uint32_t guard = 0u; guard < 1024u; guard++) {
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
						uint32_t noff = imp >> 9;
						if (syms_off + noff >= img->fix_sz) return -14;
						uint64_t sym_va = 0ull;
						if (a64_resolve_sym(dylibs, ndylibs, lib_ord, (const char *)(base + syms_off + noff), &sym_va) != 0) {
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
						uint32_t ord = (uint32_t)(raw & 0xffffull);
						if (ord >= imp_cnt || imp_off + (ord + 1u) * 4u > img->fix_sz) return -14;
						uint32_t imp = a64_ld32(base + imp_off + ord * 4u);
						int lib_ord = (int)(imp & 0xffu);
						uint32_t noff = imp >> 9;
						if (syms_off + noff >= img->fix_sz) return -14;
						uint64_t sym_va = 0ull;
						if (a64_resolve_sym(dylibs, ndylibs, lib_ord, (const char *)(base + syms_off + noff), &sym_va) != 0) {
							return -15;
						}
						a64_st64(hp, sym_va); /* strip PAC bits for 32-on-64 arm64e compat */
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

static inline int a64_setup_stack(struct arm64_vm *vm, uint8_t *stack_buf, uint32_t stack_sz, int argc, const char *const *argv) {
	if (vm->nsegs >= A64_MAX_SEGS || stack_sz < 4096u) return -10;
	a64_zero(stack_buf, stack_sz);
	struct arm64_seg *ss = &vm->segs[vm->nsegs++];
	ss->vmaddr = A64_STACK_BASE; ss->vmsize = stack_sz; ss->prot = 3u; ss->host = stack_buf;

	uint64_t str_cursor = A64_STACK_BASE + stack_sz - 256ull;
	uint64_t gargv[16];
	int ac = (argc > 15) ? 15 : ((argc < 0) ? 0 : argc);
	for (int i = ac - 1; i >= 0; i--) {
		const char *s = argv[i] ? argv[i] : "";
		size_t sl = 0u;
		while (s[sl] && sl < 120u) sl++;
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
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, 0ull);
	vm->sp = sp;
	vm->x[0] = (uint64_t)ac;
	vm->x[1] = sp + 8u;
	vm->x[2] = sp + 8u + (uint64_t)(ac + 1) * 8u;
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
	a64_zero(vm, sizeof(*vm));
	vm->ops = ops;
	vm->mmap_pool = mmap_pool;
	vm->mmap_cap = mmap_cap;
	vm->max_steps = A64_DEFAULT_MAX_STEPS;

	/* Detect PIE/dynamic vs fixed-base static Mach-O-64 */
	uint32_t flags = (file_sz >= 32u) ? a64_ld32(file + 24) : 0u;
	uint64_t main_base = (flags & 0x00200000u /* MH_PIE */) ? A64_MAIN_PIE_BASE : 0ull;
	uint32_t arena_used = 0u;

	int rc = a64_map_image(vm, file, file_sz, main_base, 1, img_arena, img_arena_sz, &arena_used, main_img);
	if (rc != 0) return rc;

	uint32_t ndylibs = 0u;
	for (uint32_t i = 0u; i < main_img->n_deps && ndylibs < A64_MAX_DYLIBS; i++) {
		uint32_t dsz = 0u;
		uint8_t *dbuf = dylib_file_bufs + ndylibs * dylib_buf_sz;
#ifdef ARM64RUN_HOST_TEST
		if (!ops || !ops->load_dylib || ops->load_dylib(main_img->deps[i], dbuf, dylib_buf_sz, &dsz) != 0) return -17;
#else
		extern int host_load_dylib(const char *install_name, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz);
		if (host_load_dylib(main_img->deps[i], dbuf, dylib_buf_sz, &dsz) != 0) return -17;
#endif
		uint64_t dbase = A64_DYLIB_BASE_START + (uint64_t)ndylibs * A64_DYLIB_BASE_STEP;
		rc = a64_map_image(vm, dbuf, dsz, dbase, 0, img_arena, img_arena_sz, &arena_used, &dylib_imgs[ndylibs]);
		if (rc != 0) return rc;
		ndylibs++;
	}
	vm->ndylibs_loaded = ndylibs;

	for (uint32_t i = 0u; i < ndylibs; i++) {
		rc = a64_apply_chained_fixups(vm, &dylib_imgs[i], dylib_imgs, ndylibs);
		if (rc != 0) return rc;
	}
	rc = a64_apply_chained_fixups(vm, main_img, dylib_imgs, ndylibs);
	if (rc != 0) return rc;

	rc = a64_setup_stack(vm, stack_buf, stack_sz, argc, argv);
	if (rc != 0) return rc;

	vm->entry_pc = main_img->entry_pc;
	vm->pc = main_img->entry_pc;
	return 0;
}

static inline int a64_run_ctors(struct arm64_vm *vm, const struct a64_loaded_img *main_img, const struct a64_loaded_img *dylib_imgs) {
	for (uint32_t i = 0u; i < vm->ndylibs_loaded; i++) {
		const struct a64_loaded_img *d = &dylib_imgs[i];
		for (uint32_t k = 0u; k < d->n_init_off; k++) {
			int rc = a64_call_fn(vm, d->text_base + d->init_off[k]);
			if (rc != 0) return rc;
			vm->ctors_run++;
		}
		for (uint32_t k = 0u; k < d->n_init_abs; k++) {
			uint8_t *p = a64_g2h(vm, d->init_abs[k], 8u, 0);
			if (!p) return -18;
			int rc = a64_call_fn(vm, a64_ld64(p));
			if (rc != 0) return rc;
			vm->ctors_run++;
		}
	}
	for (uint32_t k = 0u; k < main_img->n_init_off; k++) {
		int rc = a64_call_fn(vm, main_img->text_base + main_img->init_off[k]);
		if (rc != 0) return rc;
		vm->ctors_run++;
	}
	for (uint32_t k = 0u; k < main_img->n_init_abs; k++) {
		uint8_t *p = a64_g2h(vm, main_img->init_abs[k], 8u, 0);
		if (!p) return -18;
		int rc = a64_call_fn(vm, a64_ld64(p));
		if (rc != 0) return rc;
		vm->ctors_run++;
	}
	return 0;
}

#endif /* ARM64RUN_DYLD_H */
