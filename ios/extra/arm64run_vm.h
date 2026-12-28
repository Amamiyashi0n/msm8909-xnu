#ifndef ARM64RUN_VM_H
#define ARM64RUN_VM_H

/*
 * Freestanding, alignment-safe AArch64 / ARM64e (ARMv8-A + v8.1 LSE + v8.3 PAC/BTI
 * compat + scalar FP64/FP32 + 128-bit AdvSIMD integer subset) interpreter and
 * Mach-O-64 loader for 32-bit ARMv7k hosts.
 */

#ifdef ARM64RUN_HOST_TEST
#include <stdint.h>
#include <stddef.h>
#else
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned int size_t;
#endif

#define A64_MH_MAGIC_64         0xfeedfacfu
#define A64_FAT_MAGIC           0xcafebabeu
#define A64_CPU_TYPE_ARM64      0x0100000cu
#define A64_CPU_SUBTYPE_ARM64E  2u
#define A64_MH_EXECUTE          2u
#define A64_MH_DYLIB            6u
#define A64_LC_LOAD_DYLIB       0x0cu
#define A64_LC_LOAD_WEAK_DYLIB  0x80000018u
#define A64_LC_RPATH            0x8000001cu
#define A64_LC_REEXPORT_DYLIB   0x8000001fu
#define A64_LC_SEGMENT_64       0x19u
#define A64_LC_UNIXTHREAD       0x05u
#define A64_LC_BUILD_VERSION    0x32u
#define A64_LC_MAIN             0x80000028u
#define A64_LC_DYLD_EXPORTS_TRIE 0x80000033u
#define A64_LC_DYLD_CHAINED_FIXUPS 0x80000034u
#define A64_PLATFORM_IOS        2u
#define A64_ARM_THREAD_STATE64  6u

#define A64_MAX_SEGS            64u
#define A64_MAX_DYLIBS          12u
#define A64_MAX_MMAPS           32u
#define A64_STACK_BASE          0x0000007000000000ull
#define A64_STACK_SIZE          0x00010000u /* 64 KB */
#define A64_MMAP_BASE           0x0000006000000000ull
#define A64_DYLIB_BASE_STEP     0x0000000010000000ull
#define A64_DYLIB_BASE_START    0x0000000200000000ull
#define A64_MAIN_PIE_BASE       0x0000000100000000ull
#define A64_RET_SENTINEL        0x0000007ffffff000ull
#define A64_PAC_MASK            0x0000007fffffffffull
#define A64_DEFAULT_MAX_STEPS   50000000ull

#define A64_NZCV_N (1u << 31)
#define A64_NZCV_Z (1u << 30)
#define A64_NZCV_C (1u << 29)
#define A64_NZCV_V (1u << 28)

struct arm64_seg {
	uint64_t vmaddr;
	uint64_t vmsize;
	uint32_t prot;
	uint8_t *host;
};

struct arm64_vm;

struct arm64_host_ops {
	void (*syscall64)(struct arm64_vm *vm);
	uint64_t (*cntvct)(struct arm64_vm *vm);
	uint64_t (*cntfrq)(struct arm64_vm *vm);
	int (*load_dylib)(const char *install_name, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz);
};

struct a64_mmap_blk {
	uint32_t off;
	uint32_t size;
	uint32_t used;
	uint32_t seg_idx;
};

struct arm64_vm {
	uint64_t x[31];
	uint8_t  v[32][16];
	uint64_t sp;
	uint64_t pc;
	uint64_t tpidr_el0;
	uint32_t nzcv;
	uint32_t excl_valid;
	uint64_t excl_addr;
	uint32_t is_arm64e;
	uint32_t is_fat_univ;
	struct arm64_seg segs[A64_MAX_SEGS];
	uint32_t nsegs;
	uint8_t *mmap_pool;
	uint32_t mmap_cap;
	uint32_t mmap_used;
	struct a64_mmap_blk mmap_blks[A64_MAX_MMAPS];
	uint32_t nmmap_blks;
	uint32_t has_build_ver;
	uint32_t bv_platform;
	uint32_t bv_minos;
	uint32_t bv_sdk;
	uint32_t ndylibs_loaded;
	uint32_t ctors_run;
	uint32_t fixups_applied;
	uint64_t entry_pc;
	uint64_t steps;
	uint64_t max_steps;
	uint64_t syscall_count;
	int halted;
	int exit_code;
	int fault_code;
	uint64_t fault_pc;
	uint64_t fault_addr;
	uint32_t fault_insn;
	const struct arm64_host_ops *ops;
};

#include "arm64run_fp.h"

static inline void a64_zero(void *p, size_t n) {
	uint8_t *b = (uint8_t *)p;
	for (size_t i = 0; i < n; i++) b[i] = 0u;
}
static inline void a64_copy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static inline int a64_streq(const char *a, const char *b) {
	while (*a && *a == *b) { a++; b++; }
	return (*a == '\0' && *b == '\0');
}
static inline uint16_t a64_ld16(const uint8_t *p) {
	return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static inline uint32_t a64_ld32(const uint8_t *p) {
	return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static inline uint64_t a64_ld64(const uint8_t *p) {
	return (uint64_t)a64_ld32(p) | ((uint64_t)a64_ld32(p + 4) << 32);
}
static inline void a64_st16(uint8_t *p, uint16_t v) {
	p[0] = (uint8_t)(v & 0xffu); p[1] = (uint8_t)(v >> 8);
}
static inline void a64_st32(uint8_t *p, uint32_t v) {
	p[0] = (uint8_t)(v & 0xffu); p[1] = (uint8_t)((v >> 8) & 0xffu);
	p[2] = (uint8_t)((v >> 16) & 0xffu); p[3] = (uint8_t)((v >> 24) & 0xffu);
}
static inline void a64_st64(uint8_t *p, uint64_t v) {
	a64_st32(p, (uint32_t)(v & 0xffffffffull));
	a64_st32(p + 4, (uint32_t)(v >> 32));
}
static inline uint64_t a64_strip_pac(const struct arm64_vm *vm, uint64_t ptr) {
	return vm->is_arm64e ? (ptr & A64_PAC_MASK) : ptr;
}
static inline uint64_t a64_sext(uint64_t v, unsigned bits) {
	uint64_t sh = 64u - bits;
	return (uint64_t)(((int64_t)(v << sh)) >> sh);
}
static inline uint64_t a64_ror64(uint64_t v, unsigned n) {
	n &= 63u;
	return n ? ((v >> n) | (v << (64u - n))) : v;
}
static inline uint32_t a64_ror32(uint32_t v, unsigned n) {
	n &= 31u;
	return n ? ((v >> n) | (v << (32u - n))) : v;
}

static inline uint8_t *a64_g2h(struct arm64_vm *vm, uint64_t gva, uint64_t len, int want_w) {
	if (len == 0ull) return (uint8_t *)0;
	gva = a64_strip_pac(vm, gva);
	for (uint32_t i = 0u; i < vm->nsegs; i++) {
		const struct arm64_seg *s = &vm->segs[i];
		if (gva >= s->vmaddr && gva - s->vmaddr <= s->vmsize && len <= s->vmsize - (gva - s->vmaddr)) {
			if (want_w && (s->prot & 2u) == 0u) return (uint8_t *)0;
			return s->host + (size_t)(gva - s->vmaddr);
		}
	}
	return (uint8_t *)0;
}

static inline uint64_t a64_guest_mmap(struct arm64_vm *vm, uint64_t len) {
	uint64_t alen = (len + 4095ull) & ~4095ull;
	if (!vm->mmap_pool || alen == 0ull || alen > (uint64_t)vm->mmap_cap) return (uint64_t)-1;
	uint32_t need = (uint32_t)alen;
	/* Reuse best-fit freed block from munmap() free-list */
	int best = -1;
	for (uint32_t i = 0u; i < vm->nmmap_blks; i++) {
		struct a64_mmap_blk *b = &vm->mmap_blks[i];
		if (!b->used && b->size >= need) {
			if (best < 0 || b->size < vm->mmap_blks[best].size) best = (int)i;
		}
	}
	if (best >= 0) {
		struct a64_mmap_blk *b = &vm->mmap_blks[best];
		uint32_t orig_sz = b->size;
		uint64_t base = A64_MMAP_BASE + (uint64_t)b->off;
		uint8_t *host = vm->mmap_pool + b->off;
		a64_zero(host, need);
		if (orig_sz > need && vm->nmmap_blks < A64_MAX_MMAPS && vm->nsegs < A64_MAX_SEGS) {
			struct a64_mmap_blk *rem = &vm->mmap_blks[vm->nmmap_blks++];
			rem->off = b->off + need;
			rem->size = orig_sz - need;
			rem->used = 0u;
			rem->seg_idx = 0xffffffffu;
			b->size = need;
		}
		b->used = 1u;
		if (b->seg_idx < vm->nsegs) {
			vm->segs[b->seg_idx].vmaddr = base;
			vm->segs[b->seg_idx].vmsize = b->size;
			vm->segs[b->seg_idx].prot = 3u;
			vm->segs[b->seg_idx].host = host;
		} else if (vm->nsegs < A64_MAX_SEGS) {
			b->seg_idx = vm->nsegs++;
			vm->segs[b->seg_idx].vmaddr = base;
			vm->segs[b->seg_idx].vmsize = b->size;
			vm->segs[b->seg_idx].prot = 3u;
			vm->segs[b->seg_idx].host = host;
		} else {
			return (uint64_t)-1;
		}
		return base;
	}
	if (need > (vm->mmap_cap - vm->mmap_used) || vm->nsegs >= A64_MAX_SEGS || vm->nmmap_blks >= A64_MAX_MMAPS) {
		return (uint64_t)-1;
	}
	uint32_t off = vm->mmap_used;
	uint64_t base = A64_MMAP_BASE + (uint64_t)off;
	uint8_t *host = vm->mmap_pool + off;
	a64_zero(host, need);
	vm->mmap_used += need;
	uint32_t si = vm->nsegs++;
	vm->segs[si].vmaddr = base;
	vm->segs[si].vmsize = need;
	vm->segs[si].prot = 3u;
	vm->segs[si].host = host;
	struct a64_mmap_blk *b = &vm->mmap_blks[vm->nmmap_blks++];
	b->off = off; b->size = need; b->used = 1u; b->seg_idx = si;
	return base;
}

static inline int a64_guest_munmap(struct arm64_vm *vm, uint64_t gva, uint64_t len) {
	(void)len;
	if (gva < A64_MMAP_BASE) return 0;
	uint64_t rel = gva - A64_MMAP_BASE;
	for (uint32_t i = 0u; i < vm->nmmap_blks; i++) {
		struct a64_mmap_blk *b = &vm->mmap_blks[i];
		if (b->used && (uint64_t)b->off == rel) {
			b->used = 0u;
			if (b->seg_idx < vm->nsegs) vm->segs[b->seg_idx].prot = 0u;
			return 0;
		}
	}
	return 0;
}

static inline int a64_guest_mprotect(struct arm64_vm *vm, uint64_t gva, uint64_t len, uint32_t prot) {
	if (len == 0ull) return 0;
	gva = a64_strip_pac(vm, gva);
	for (uint32_t i = 0u; i < vm->nsegs; i++) {
		struct arm64_seg *s = &vm->segs[i];
		if (gva >= s->vmaddr && gva - s->vmaddr <= s->vmsize) {
			s->prot = prot & 7u;
			return 0;
		}
	}
	return -1;
}

static inline uint64_t a64_get_x(const struct arm64_vm *vm, uint32_t r) { return (r == 31u) ? 0ull : vm->x[r]; }
static inline uint64_t a64_get_xsp(const struct arm64_vm *vm, uint32_t r) { return (r == 31u) ? vm->sp : vm->x[r]; }
static inline void a64_set_x(struct arm64_vm *vm, uint32_t r, uint64_t v, int is64) {
	if (r != 31u) vm->x[r] = is64 ? v : (uint64_t)(uint32_t)v;
}
static inline void a64_set_xsp(struct arm64_vm *vm, uint32_t r, uint64_t v, int is64) {
	if (r == 31u) vm->sp = is64 ? v : (uint64_t)(uint32_t)v;
	else vm->x[r] = is64 ? v : (uint64_t)(uint32_t)v;
}

static inline int a64_cond(uint32_t nzcv, uint32_t cond) {
	int n = (nzcv & A64_NZCV_N) != 0u, z = (nzcv & A64_NZCV_Z) != 0u;
	int c = (nzcv & A64_NZCV_C) != 0u, v = (nzcv & A64_NZCV_V) != 0u;
	int res = 0;
	switch (cond >> 1) {
	case 0: res = z; break;
	case 1: res = c; break;
	case 2: res = n; break;
	case 3: res = v; break;
	case 4: res = c && !z; break;
	case 5: res = (n == v); break;
	case 6: res = (n == v) && !z; break;
	default: res = 1; break;
	}
	if ((cond & 1u) != 0u && cond != 15u) res = !res;
	return res;
}

static inline uint64_t a64_addsub(uint64_t a, uint64_t b, int sub, int is64, uint32_t carry_in, int setflags, uint32_t *nzcv) {
	if (!is64) {
		uint32_t ua = (uint32_t)a, ub = sub ? ~(uint32_t)b : (uint32_t)b;
		uint64_t sum = (uint64_t)ua + (uint64_t)ub + (uint64_t)carry_in;
		uint32_t r32 = (uint32_t)sum;
		if (setflags) {
			uint32_t fl = 0u;
			if (r32 & 0x80000000u) fl |= A64_NZCV_N;
			if (r32 == 0u) fl |= A64_NZCV_Z;
			if (sum >> 32) fl |= A64_NZCV_C;
			if (((~(ua ^ ub)) & (ua ^ r32)) & 0x80000000u) fl |= A64_NZCV_V;
			*nzcv = fl;
		}
		return (uint64_t)r32;
	}
	uint64_t ub = sub ? ~b : b;
	uint64_t r64 = a + ub + (uint64_t)carry_in;
	if (setflags) {
		uint32_t fl = 0u;
		if (r64 >> 63) fl |= A64_NZCV_N;
		if (r64 == 0ull) fl |= A64_NZCV_Z;
		uint64_t c1 = (r64 < a) ? 1ull : 0ull;
		uint64_t c2 = (carry_in && (a + ub) == 0xffffffffffffffffull) ? 1ull : 0ull;
		if (c1 || c2 || (ub > 0xffffffffffffffffull - a)) fl |= A64_NZCV_C;
		if (((~(a ^ ub)) & (a ^ r64)) >> 63) fl |= A64_NZCV_V;
		*nzcv = fl;
	}
	return r64;
}

static inline uint64_t a64_logic_flags(uint64_t r, int is64, uint32_t *nzcv) {
	uint32_t fl = 0u;
	if (is64) { if (r >> 63) fl |= A64_NZCV_N; if (r == 0ull) fl |= A64_NZCV_Z; }
	else {
		uint32_t r32 = (uint32_t)r;
		if (r32 & 0x80000000u) fl |= A64_NZCV_N;
		if (r32 == 0u) fl |= A64_NZCV_Z;
		r = (uint64_t)r32;
	}
	*nzcv = fl;
	return r;
}

static inline int a64_decode_bitmasks(uint32_t N, uint32_t imms, uint32_t immr, uint32_t datasize, uint64_t *wmask_out, uint64_t *tmask_out) {
	uint32_t x = (N << 6) | ((~imms) & 0x3fu);
	int len = -1;
	for (int b = 6; b >= 1; b--) { if ((x >> b) & 1u) { len = b; break; } }
	if (len < 1) return -1;
	uint32_t levels = (1u << len) - 1u, S = imms & levels, R = immr & levels, esize = 1u << len;
	if (esize > datasize || S == levels) return -1;
	uint32_t diff = (S - R) & levels;
	uint64_t welem = (S + 1u >= 64u) ? ~0ull : ((1ull << (S + 1u)) - 1ull);
	uint64_t telem = (diff + 1u >= 64u) ? ~0ull : ((1ull << (diff + 1u)) - 1ull);
	uint64_t emask = (esize >= 64u) ? ~0ull : ((1ull << esize) - 1ull);
	uint64_t wrot = ((welem >> R) | (welem << (esize - R))) & emask;
	uint64_t wmask = 0ull, tmask = 0ull;
	for (uint32_t off = 0u; off < datasize; off += esize) {
		wmask |= wrot << off; tmask |= telem << off;
	}
	if (datasize == 32u) { wmask &= 0xffffffffull; tmask &= 0xffffffffull; }
	*wmask_out = wmask; *tmask_out = tmask;
	return 0;
}

static inline uint64_t a64_extend_reg(uint64_t val, uint32_t opt, uint32_t shift) {
	switch (opt & 7u) {
	case 0: val = (uint64_t)(uint8_t)val; break;
	case 1: val = (uint64_t)(uint16_t)val; break;
	case 2: val = (uint64_t)(uint32_t)val; break;
	case 4: val = a64_sext(val & 0xffull, 8u); break;
	case 5: val = a64_sext(val & 0xffffull, 16u); break;
	case 6: val = a64_sext(val & 0xffffffffull, 32u); break;
	default: break;
	}
	return val << shift;
}

static inline uint64_t a64_shift_reg(uint64_t val, uint32_t st, uint32_t amt, int is64) {
	if (!is64) {
		uint32_t v = (uint32_t)val; amt &= 31u;
		if (st == 0u) return (uint64_t)(v << amt);
		if (st == 1u) return (uint64_t)(v >> amt);
		if (st == 2u) return (uint64_t)(uint32_t)(((int32_t)v) >> amt);
		return (uint64_t)a64_ror32(v, amt);
	}
	amt &= 63u;
	if (st == 0u) return val << amt;
	if (st == 1u) return val >> amt;
	if (st == 2u) return (uint64_t)(((int64_t)val) >> amt);
	return a64_ror64(val, amt);
}

static inline int64_t a64_sdiv64(int64_t a, int64_t b) {
	if (b == 0) return 0;
	if ((uint64_t)a == 0x8000000000000000ull && b == -1) return a;
	return a / b;
}

static inline int a64_fault(struct arm64_vm *vm, int code, uint64_t addr, uint32_t insn) {
	vm->halted = 1; vm->fault_code = code; vm->fault_pc = vm->pc;
	vm->fault_addr = addr; vm->fault_insn = insn;
	return code;
}

static inline uint64_t a64_vget_u64(const struct arm64_vm *vm, uint32_t r, uint32_t lane) {
	return a64_ld64(vm->v[r] + lane * 8u);
}
static inline uint32_t a64_vget_u32(const struct arm64_vm *vm, uint32_t r, uint32_t lane) {
	return a64_ld32(vm->v[r] + lane * 4u);
}
static inline uint16_t a64_vget_u16(const struct arm64_vm *vm, uint32_t r, uint32_t lane) {
	return a64_ld16(vm->v[r] + lane * 2u);
}
static inline void a64_vset_s(struct arm64_vm *vm, uint32_t r, uint32_t v) {
	a64_zero(vm->v[r], 16u); a64_st32(vm->v[r], v);
}
static inline void a64_vset_d(struct arm64_vm *vm, uint32_t r, uint64_t v) {
	a64_zero(vm->v[r], 16u); a64_st64(vm->v[r], v);
}

static inline int a64_step_fpsimd(struct arm64_vm *vm, uint32_t insn, uint64_t next_pc) {
	uint32_t rd = insn & 31u, rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u;

	if ((insn & 0x5f200000u) == 0x1e000000u && ((insn >> 24) & 0x1fu) == 0x1eu && ((insn >> 10) & 0x3fu) != 0x00u) {
		/* Conversion between floating-point and fixed-point (FCVTZS/FCVTZU/SCVTF/UCVTF #fbits) */
		int sf = (insn >> 31) != 0u;
		uint32_t ftype = (insn >> 22) & 3u, rmode = (insn >> 19) & 3u, opcode = (insn >> 16) & 7u;
		uint32_t fbits = 64u - ((insn >> 10) & 0x3fu);
		if (rmode == 3u && (opcode == 0u || opcode == 1u)) {
			uint64_t df = (ftype == 1u) ? a64_vget_u64(vm, rn, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
			uint64_t s, m; int32_t e;
			int t = a64_f64_unpack(df, &s, &e, &m);
			if (t == 0) df = a64_f64_pack(s, e + (int32_t)fbits, m);
			a64_set_x(vm, rd, (opcode == 0u) ? (uint64_t)a64_f64_to_i64(df) : a64_f64_to_u64(df), sf);
			vm->pc = next_pc; return 0;
		}
		if (rmode == 0u && (opcode == 2u || opcode == 3u)) {
			uint64_t gx = sf ? a64_get_x(vm, rn) : ((opcode == 2u) ? a64_sext((uint32_t)a64_get_x(vm, rn), 32u) : (uint64_t)(uint32_t)a64_get_x(vm, rn));
			uint64_t df = (opcode == 2u) ? a64_i64_to_f64((int64_t)gx) : a64_u64_to_f64(gx);
			uint64_t s, m; int32_t e;
			int t = a64_f64_unpack(df, &s, &e, &m);
			if (t == 0) df = a64_f64_pack(s, e - (int32_t)fbits, m);
			if (ftype == 1u) a64_vset_d(vm, rd, df); else a64_vset_s(vm, rd, a64_f64_to_f32(df));
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x5f200000u) == 0x1e200000u && ((insn >> 24) & 0x1fu) == 0x1eu && ((insn >> 10) & 0x3fu) == 0x00u) {
		int sf = (insn >> 31) != 0u;
		uint32_t ftype = (insn >> 22) & 3u, rmode = (insn >> 19) & 3u, opcode = (insn >> 16) & 7u;
		if (rmode == 0u && opcode == 7u) { /* FMOV D/S <- X/W */
			if (ftype == 1u && sf) a64_vset_d(vm, rd, a64_get_x(vm, rn));
			else if (ftype == 0u && !sf) a64_vset_s(vm, rd, (uint32_t)a64_get_x(vm, rn));
			else return a64_fault(vm, -60, vm->pc, insn);
		} else if (rmode == 0u && opcode == 6u) { /* FMOV X/W <- D/S */
			if (ftype == 1u && sf) a64_set_x(vm, rd, a64_vget_u64(vm, rn, 0u), 1);
			else if (ftype == 0u && !sf) a64_set_x(vm, rd, (uint64_t)a64_vget_u32(vm, rn, 0u), 0);
			else return a64_fault(vm, -60, vm->pc, insn);
		} else if (rmode == 0u && (opcode == 2u || opcode == 3u)) {
			uint64_t gx = sf ? a64_get_x(vm, rn) : ((opcode == 2u) ? a64_sext((uint32_t)a64_get_x(vm, rn), 32u) : (uint64_t)(uint32_t)a64_get_x(vm, rn));
			uint64_t df = (opcode == 2u) ? a64_i64_to_f64((int64_t)gx) : a64_u64_to_f64(gx);
			if (ftype == 1u) a64_vset_d(vm, rd, df);
			else if (ftype == 0u) a64_vset_s(vm, rd, a64_f64_to_f32(df));
			else return a64_fault(vm, -60, vm->pc, insn);
		} else if (rmode == 3u && (opcode == 0u || opcode == 1u)) {
			uint64_t df = (ftype == 1u) ? a64_vget_u64(vm, rn, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
			a64_set_x(vm, rd, (opcode == 0u) ? (uint64_t)a64_f64_to_i64(df) : a64_f64_to_u64(df), sf);
		} else return a64_fault(vm, -60, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f201fe0u) == 0x1e201000u) {
		uint32_t ftype = (insn >> 22) & 3u, imm8 = (insn >> 13) & 0xffu;
		if (ftype == 1u) a64_vset_d(vm, rd, a64_fp_expand_imm(imm8, 1));
		else if (ftype == 0u) a64_vset_s(vm, rd, (uint32_t)a64_fp_expand_imm(imm8, 0));
		else return a64_fault(vm, -61, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f207c00u) == 0x1e204000u) {
		uint32_t ftype = (insn >> 22) & 3u, opc = (insn >> 15) & 0x3fu;
		uint64_t df = (ftype == 1u) ? a64_vget_u64(vm, rn, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
		if (opc == 0u) { if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u)); else a64_vset_s(vm, rd, a64_vget_u32(vm, rn, 0u)); }
		else if (opc == 1u) { if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u) & 0x7fffffffffffffffull); else a64_vset_s(vm, rd, a64_vget_u32(vm, rn, 0u) & 0x7fffffffu); }
		else if (opc == 2u) { if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u) ^ (1ull << 63)); else a64_vset_s(vm, rd, a64_vget_u32(vm, rn, 0u) ^ 0x80000000u); }
		else if (opc == 3u) { uint64_t dr = a64_f64_sqrt(df); if (ftype == 1u) a64_vset_d(vm, rd, dr); else a64_vset_s(vm, rd, a64_f64_to_f32(dr)); }
		else if (opc == 4u) a64_vset_s(vm, rd, a64_f64_to_f32(df));
		else if (opc == 5u) a64_vset_d(vm, rd, df);
		else if (opc >= 8u && opc <= 15u && opc != 13u) {
			int rmode = (opc == 8u || opc == 14u || opc == 15u) ? 0 : (opc == 9u) ? 1 : (opc == 10u) ? 2 : (opc == 11u) ? 3 : 4;
			uint64_t dr = a64_f64_rint(df, rmode);
			if (ftype == 1u) a64_vset_d(vm, rd, dr); else a64_vset_s(vm, rd, a64_f64_to_f32(dr));
		}
		else return a64_fault(vm, -62, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f203c00u) == 0x1e202000u) {
		uint32_t ftype = (insn >> 22) & 3u;
		uint64_t da = (ftype == 1u) ? a64_vget_u64(vm, rn, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
		uint64_t db = (insn & 8u) ? 0ull : ((ftype == 1u) ? a64_vget_u64(vm, rm, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rm, 0u)));
		vm->nzcv = a64_f64_cmp_nzcv(da, db);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f200c00u) == 0x1e200c00u) {
		uint32_t ftype = (insn >> 22) & 3u, src = a64_cond(vm->nzcv, (insn >> 12) & 0xfu) ? rn : rm;
		if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, src, 0u)); else a64_vset_s(vm, rd, a64_vget_u32(vm, src, 0u));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f000000u) == 0x1f000000u) {
		uint32_t ftype = (insn >> 22) & 3u, o1 = (insn >> 21) & 1u, o0 = (insn >> 15) & 1u;
		uint32_t ra = (insn >> 10) & 31u;
		uint64_t dn = (ftype == 1u) ? a64_vget_u64(vm, rn, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
		uint64_t dm = (ftype == 1u) ? a64_vget_u64(vm, rm, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rm, 0u));
		uint64_t da = (ftype == 1u) ? a64_vget_u64(vm, ra, 0u) : a64_f32_to_f64(a64_vget_u32(vm, ra, 0u));
		if (o1) da ^= (1ull << 63);
		if (o1 ^ o0) dn ^= (1ull << 63);
		uint64_t dr = a64_f64_add_raw(da, a64_f64_mul(dn, dm), 0);
		if (ftype == 1u) a64_vset_d(vm, rd, dr); else a64_vset_s(vm, rd, a64_f64_to_f32(dr));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f200c00u) == 0x1e200800u) {
		uint32_t ftype = (insn >> 22) & 3u, op = (insn >> 12) & 0xfu;
		uint64_t da = (ftype == 1u) ? a64_vget_u64(vm, rn, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
		uint64_t db = (ftype == 1u) ? a64_vget_u64(vm, rm, 0u) : a64_f32_to_f64(a64_vget_u32(vm, rm, 0u));
		uint64_t dr;
		if (op == 0u) dr = a64_f64_mul(da, db);
		else if (op == 1u) dr = a64_f64_div(da, db);
		else if (op == 2u) dr = a64_f64_add_raw(da, db, 0);
		else if (op == 3u) dr = a64_f64_add_raw(da, db, 1);
		else if (op == 4u) dr = a64_f64_minmax(da, db, 1, 0);
		else if (op == 5u) dr = a64_f64_minmax(da, db, 0, 0);
		else if (op == 6u) dr = a64_f64_minmax(da, db, 1, 1);
		else if (op == 7u) dr = a64_f64_minmax(da, db, 0, 1);
		else if (op == 8u) dr = a64_f64_mul(da, db) ^ (1ull << 63);
		else return a64_fault(vm, -63, vm->pc, insn);
		if (ftype == 1u) a64_vset_d(vm, rd, dr); else a64_vset_s(vm, rd, a64_f64_to_f32(dr));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9fe08400u) == 0x0e000400u) {
		uint32_t q = (insn >> 30) & 1u, imm5 = (insn >> 16) & 0x1fu, op4 = (insn >> 11) & 0xfu;
		uint32_t bytes = q ? 16u : 8u;
		if (op4 == 1u) {
			uint64_t gv = a64_get_x(vm, rn); a64_zero(vm->v[rd], 16u);
			if (imm5 & 1u) { for (uint32_t i = 0u; i < bytes; i++) vm->v[rd][i] = (uint8_t)gv; }
			else if (imm5 & 2u) { for (uint32_t i = 0u; i < bytes; i += 2u) a64_st16(vm->v[rd] + i, (uint16_t)gv); }
			else if (imm5 & 4u) { for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(vm->v[rd] + i, (uint32_t)gv); }
			else if (imm5 & 8u) { for (uint32_t i = 0u; i < bytes; i += 8u) a64_st64(vm->v[rd] + i, gv); }
			else return a64_fault(vm, -64, vm->pc, insn);
			vm->pc = next_pc; return 0;
		}
		if (op4 == 3u) {
			uint64_t gv = a64_get_x(vm, rn);
			if (imm5 & 1u) vm->v[rd][(imm5 >> 1) & 15u] = (uint8_t)gv;
			else if (imm5 & 2u) a64_st16(vm->v[rd] + (((imm5 >> 2) & 7u) * 2u), (uint16_t)gv);
			else if (imm5 & 4u) a64_st32(vm->v[rd] + (((imm5 >> 3) & 3u) * 4u), (uint32_t)gv);
			else if (imm5 & 8u) a64_st64(vm->v[rd] + (((imm5 >> 4) & 1u) * 8u), gv);
			vm->pc = next_pc; return 0;
		}
		if (op4 == 7u) {
			if (imm5 & 1u) a64_set_x(vm, rd, vm->v[rn][(imm5 >> 1) & 15u], 0);
			else if (imm5 & 2u) a64_set_x(vm, rd, a64_vget_u16(vm, rn, (imm5 >> 2) & 7u), 0);
			else if (imm5 & 4u) a64_set_x(vm, rd, a64_vget_u32(vm, rn, (imm5 >> 3) & 3u), 0);
			else if (imm5 & 8u) a64_set_x(vm, rd, a64_vget_u64(vm, rn, (imm5 >> 4) & 1u), 1);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9ff80000u) == 0x0f000000u) {
		uint32_t q = (insn >> 30) & 1u, op = (insn >> 29) & 1u;
		uint32_t imm8 = (((insn >> 16) & 7u) << 5) | ((insn >> 5) & 0x1fu);
		uint32_t cmode = (insn >> 12) & 0xfu, bytes = q ? 16u : 8u;
		a64_zero(vm->v[rd], 16u);
		if (op == 1u && cmode == 0xeu) {
			uint64_t m64 = 0ull;
			for (uint32_t i = 0u; i < 8u; i++) if ((imm8 >> i) & 1u) m64 |= 0xffull << (i * 8u);
			for (uint32_t i = 0u; i < bytes; i += 8u) a64_st64(vm->v[rd] + i, m64);
		} else if (op == 0u && cmode == 0xeu) {
			for (uint32_t i = 0u; i < bytes; i++) vm->v[rd][i] = (uint8_t)imm8;
		} else if (op == 0u && (cmode & 0x9u) == 0x0u) {
			uint32_t v32 = imm8 << (((cmode >> 1) & 3u) * 8u);
			for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(vm->v[rd] + i, v32);
		} else if (op == 0u && (cmode & 0xdu) == 0x8u) {
			uint16_t v16 = (uint16_t)(imm8 << (((cmode >> 1) & 1u) * 8u));
			for (uint32_t i = 0u; i < bytes; i += 2u) a64_st16(vm->v[rd] + i, v16);
		} else return a64_fault(vm, -65, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e201c00u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) {
			uint8_t a = vm->v[rn][i], b = vm->v[rm][i], d = vm->v[rd][i];
			tmp[i] = !u ? ((size == 0u) ? (a & b) : (size == 1u) ? (a & (uint8_t)~b) : (size == 2u) ? (a | b) : (a | (uint8_t)~b))
			            : ((size == 0u) ? (a ^ b) : (size == 1u) ? ((a & d) | (b & (uint8_t)~d)) : (size == 2u) ? ((a & b) | (d & (uint8_t)~b)) : ((a & (uint8_t)~b) | (d & b)));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf3ffc00u) == 0x2e205800u) { /* AdvSIMD NOT / MVN 8B/16B */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) tmp[i] = (uint8_t)~vm->v[rn][i];
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xfffffc00u) == 0x5ef1b800u) { /* Scalar AdvSIMD ADDP Dd, Vn.2D */
		a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u) + a64_vget_u64(vm, rn, 1u));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20fc00u) == 0x2e208c00u) { /* AdvSIMD CMEQ (register) */
		uint32_t q = (insn >> 30) & 1u, size = (insn >> 22) & 3u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		if (size == 0u) { for (uint32_t i = 0u; i < bytes; i++) tmp[i] = (vm->v[rn][i] == vm->v[rm][i]) ? 0xffu : 0u; }
		else if (size == 1u) { for (uint32_t i = 0u; i < bytes; i += 2u) a64_st16(tmp + i, (a64_ld16(vm->v[rn]+i) == a64_ld16(vm->v[rm]+i)) ? 0xffffu : 0u); }
		else if (size == 2u) { for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(tmp + i, (a64_ld32(vm->v[rn]+i) == a64_ld32(vm->v[rm]+i)) ? 0xffffffffu : 0u); }
		else { for (uint32_t i = 0u; i < bytes; i += 8u) a64_st64(tmp + i, (a64_ld64(vm->v[rn]+i) == a64_ld64(vm->v[rm]+i)) ? ~0ull : 0ull); }
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e208400u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		if (size == 0u) { for (uint32_t i = 0u; i < bytes; i++) tmp[i] = u ? (uint8_t)(vm->v[rn][i] - vm->v[rm][i]) : (uint8_t)(vm->v[rn][i] + vm->v[rm][i]); }
		else if (size == 1u) { for (uint32_t i = 0u; i < bytes; i += 2u) a64_st16(tmp + i, u ? (uint16_t)(a64_ld16(vm->v[rn]+i) - a64_ld16(vm->v[rm]+i)) : (uint16_t)(a64_ld16(vm->v[rn]+i) + a64_ld16(vm->v[rm]+i))); }
		else if (size == 2u) { for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(tmp + i, u ? (a64_ld32(vm->v[rn]+i) - a64_ld32(vm->v[rm]+i)) : (a64_ld32(vm->v[rn]+i) + a64_ld32(vm->v[rm]+i))); }
		else { for (uint32_t i = 0u; i < bytes; i += 8u) a64_st64(tmp + i, u ? (a64_ld64(vm->v[rn]+i) - a64_ld64(vm->v[rm]+i)) : (a64_ld64(vm->v[rn]+i) + a64_ld64(vm->v[rm]+i))); }
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbfe08400u) == 0x2e000000u) { /* AdvSIMD EXT */
		uint32_t q = (insn >> 30) & 1u, imm4 = (insn >> 11) & 0xfu, bytes = q ? 16u : 8u;
		uint8_t cat[32], tmp[16]; a64_zero(tmp, 16u);
		a64_copy(cat, vm->v[rn], bytes);
		a64_copy(cat + bytes, vm->v[rm], bytes);
		a64_copy(tmp, cat + (imm4 & (bytes - 1u)), bytes);
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f800400u) == 0x0f000400u && (((insn >> 11) & 0x1fu) == 0x0au || ((insn >> 11) & 0x1fu) == 0x00u)) {
		/* AdvSIMD SHL (u=0, op=0x0a) / USHR (u=1, op=0x00) / SSHR (u=0, op=0x00) */
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, immh = (insn >> 19) & 0xfu, immb = (insn >> 16) & 7u;
		uint32_t op5 = (insn >> 11) & 0x1fu, bytes = q ? 16u : 8u;
		uint32_t sh_raw = (immh << 3) | immb;
		uint32_t esz = (immh >= 8u) ? 8u : (immh >= 4u) ? 4u : (immh >= 2u) ? 2u : 1u;
		uint32_t amt = (op5 == 0x0au) ? (sh_raw - esz * 8u) : (esz * 16u - sh_raw);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t val = (esz == 1u) ? vm->v[rn][off] : (esz == 2u) ? a64_ld16(vm->v[rn]+off) : (esz == 4u) ? a64_ld32(vm->v[rn]+off) : a64_ld64(vm->v[rn]+off);
			uint64_t out = (op5 == 0x0au) ? (val << (amt & 63u)) : (u ? (val >> (amt & 63u)) : (uint64_t)(((int64_t)a64_sext(val, esz * 8u)) >> (amt & 63u)));
			if (esz == 1u) tmp[off] = (uint8_t)out; else if (esz == 2u) a64_st16(tmp+off, (uint16_t)out);
			else if (esz == 4u) a64_st32(tmp+off, (uint32_t)out); else a64_st64(tmp+off, out);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	return a64_fault(vm, -69, vm->pc, insn);
}

static inline int a64_step(struct arm64_vm *vm) {
	uint8_t *ip = a64_g2h(vm, vm->pc, 4u, 0);
	if (!ip) return a64_fault(vm, -20, vm->pc, 0u);
	uint32_t insn = a64_ld32(ip);
	uint64_t next_pc = vm->pc + 4ull;
	vm->steps++;

	uint32_t op0 = (insn >> 25) & 0xfu;

	if ((op0 & 0xeu) == 0x8u) {
		uint32_t op1 = (insn >> 23) & 0x7u;
		if ((op1 & 0x6u) == 0x0u) {
			int is_adrp = (insn >> 31) != 0u;
			uint32_t rd = insn & 31u;
			uint64_t imm = a64_sext((((insn >> 5) & 0x7ffffu) << 2) | ((insn >> 29) & 0x3u), 21u);
			uint64_t base = is_adrp ? (vm->pc & ~0xfffull) : vm->pc;
			a64_set_x(vm, rd, is_adrp ? (base + (imm << 12)) : (base + imm), 1);
		} else if ((op1 & 0x6u) == 0x2u) {
			int is64 = (insn >> 31) != 0u, sub = ((insn >> 30) & 1u) != 0u, setf = ((insn >> 29) & 1u) != 0u;
			uint64_t imm = (uint64_t)((insn >> 10) & 0xfffu) << (((insn >> 22) & 1u) ? 12u : 0u);
			uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t res = a64_addsub(a64_get_xsp(vm, rn), imm, sub, is64, sub ? 1u : 0u, setf, &vm->nzcv);
			if (setf) a64_set_x(vm, rd, res, is64); else a64_set_xsp(vm, rd, res, is64);
		} else if (op1 == 0x4u) {
			int is64 = (insn >> 31) != 0u;
			uint32_t opc = (insn >> 29) & 3u, N = (insn >> 22) & 1u, immr = (insn >> 16) & 0x3fu, imms = (insn >> 10) & 0x3fu;
			uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t imm = 0ull, tmask = 0ull;
			if (a64_decode_bitmasks(N, imms, immr, is64 ? 64u : 32u, &imm, &tmask) != 0) return a64_fault(vm, -21, vm->pc, insn);
			uint64_t a = a64_get_x(vm, rn);
			uint64_t res = (opc == 0u) ? (a & imm) : (opc == 1u) ? (a | imm) : (opc == 2u) ? (a ^ imm) : (a & imm);
			if (opc == 3u) { res = a64_logic_flags(res, is64, &vm->nzcv); a64_set_x(vm, rd, res, is64); }
			else a64_set_xsp(vm, rd, res, is64);
		} else if (op1 == 0x5u) {
			int is64 = (insn >> 31) != 0u;
			uint32_t opc = (insn >> 29) & 3u, hw = (insn >> 21) & 3u, rd = insn & 31u;
			uint64_t imm = (uint64_t)((insn >> 5) & 0xffffu);
			uint32_t sh = hw * 16u;
			if (!is64 && sh >= 32u) return a64_fault(vm, -22, vm->pc, insn);
			if (opc == 1u) return a64_fault(vm, -22, vm->pc, insn);
			uint64_t res = (opc == 0u) ? ~(imm << sh) : (opc == 2u) ? (imm << sh) : ((a64_get_x(vm, rd) & ~(0xffffull << sh)) | (imm << sh));
			a64_set_x(vm, rd, res, is64);
		} else if (op1 == 0x6u) {
			int is64 = (insn >> 31) != 0u;
			uint32_t opc = (insn >> 29) & 3u, N = (insn >> 22) & 1u, immr = (insn >> 16) & 0x3fu, imms = (insn >> 10) & 0x3fu;
			uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u, ds = is64 ? 64u : 32u;
			if (N != (uint32_t)is64) return a64_fault(vm, -23, vm->pc, insn);
			uint64_t wmask = 0ull, tmask = 0ull;
			if (a64_decode_bitmasks(N, imms, immr, ds, &wmask, &tmask) != 0) {
				uint64_t src = a64_get_x(vm, rn), dst = a64_get_x(vm, rd), mask = is64 ? ~0ull : 0xffffffffull;
				uint64_t bot = (is64 ? a64_ror64(src, immr) : (uint64_t)a64_ror32((uint32_t)src, immr)) & mask;
				if (opc == 0u) {
					uint64_t top = ((src >> imms) & 1ull) ? mask : 0ull;
					uint64_t w = (imms >= immr) ? ((1ull << (imms - immr + 1u)) - 1ull) : 0ull;
					a64_set_x(vm, rd, (imms == ds - 1u && immr == 0u) ? src : ((top & ~w) | (bot & w)), is64);
				} else if (opc == 1u) a64_set_x(vm, rd, dst, is64);
				else if (opc == 2u) a64_set_x(vm, rd, bot, is64);
				else return a64_fault(vm, -23, vm->pc, insn);
			} else {
				uint64_t src = a64_get_x(vm, rn), dst = (opc == 1u) ? a64_get_x(vm, rd) : 0ull;
				uint64_t bot = (dst & ~wmask) | ((is64 ? a64_ror64(src, immr) : (uint64_t)a64_ror32((uint32_t)src, immr)) & wmask);
				uint64_t top = (opc == 0u && ((src >> imms) & 1ull)) ? (is64 ? ~0ull : 0xffffffffull) : 0ull;
				a64_set_x(vm, rd, (top & ~tmask) | (bot & tmask), is64);
			}
		} else if (op1 == 0x7u) {
			int is64 = (insn >> 31) != 0u;
			uint32_t rm = (insn >> 16) & 31u, imms = (insn >> 10) & 0x3fu, rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t a = a64_get_x(vm, rn), b = a64_get_x(vm, rm);
			uint64_t res = !is64 ? (((((a & 0xffffffffull) << 32) | (b & 0xffffffffull)) >> (imms & 31u)) & 0xffffffffull)
			                     : ((imms == 0u) ? b : ((b >> imms) | (a << (64u - imms))));
			a64_set_x(vm, rd, res, is64);
		} else return a64_fault(vm, -24, vm->pc, insn);
		vm->pc = next_pc;
		return 0;
	}

	if ((op0 & 0xeu) == 0xau) {
		if ((insn & 0x7c000000u) == 0x14000000u) {
			if (insn >> 31) vm->x[30] = next_pc;
			next_pc = (uint64_t)((int64_t)vm->pc + ((int64_t)a64_sext(insn & 0x03ffffffu, 26u) << 2));
		} else if ((insn & 0xfe000010u) == 0x54000000u) {
			if (a64_cond(vm->nzcv, insn & 0xfu))
				next_pc = (uint64_t)((int64_t)vm->pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
		} else if ((insn & 0x7e000000u) == 0x34000000u) {
			uint64_t v = (insn >> 31) ? a64_get_x(vm, insn & 31u) : (uint64_t)(uint32_t)a64_get_x(vm, insn & 31u);
			if ((v != 0ull) == (((insn >> 24) & 1u) != 0u))
				next_pc = (uint64_t)((int64_t)vm->pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
		} else if ((insn & 0x7e000000u) == 0x36000000u) {
			uint32_t bit = ((insn >> 31) << 5) | ((insn >> 19) & 31u);
			if ((int)((a64_get_x(vm, insn & 31u) >> bit) & 1ull) == (int)((insn >> 24) & 1u))
				next_pc = (uint64_t)((int64_t)vm->pc + ((int64_t)a64_sext((insn >> 5) & 0x3fffu, 14u) << 2));
		} else if ((insn & 0xfe1ffc1fu) == 0xd61f0000u || (insn & 0xfefff800u) == 0xd61f0800u || (insn & 0xfefff800u) == 0xd63f0800u || (insn & 0xfffff800u) == 0xd65f0800u) {
			uint32_t opc = (insn >> 21) & 3u;
			uint32_t rn = (opc == 2u && (insn & 0x00000800u)) ? 30u : ((insn >> 5) & 31u);
			uint64_t tgt = a64_strip_pac(vm, a64_get_x(vm, rn));
			if (opc == 1u) vm->x[30] = next_pc;
			next_pc = tgt;
		} else if ((insn & 0xffe0001fu) == 0xd4000001u) {
			uint32_t imm = (insn >> 5) & 0xffffu;
			if (imm != 0x80u) return a64_fault(vm, -26, (uint64_t)imm, insn);
#ifdef ARM64RUN_HOST_TEST
			if (!vm->ops || !vm->ops->syscall64) return a64_fault(vm, -26, (uint64_t)imm, insn);
			vm->syscall_count++; vm->pc = next_pc; vm->ops->syscall64(vm);
#else
			extern void host_syscall64(struct arm64_vm *vm);
			vm->syscall_count++; vm->pc = next_pc; host_syscall64(vm);
#endif
			return 0;
		} else if ((insn & 0xffe0001fu) == 0xd4200000u) {
			return a64_fault(vm, -27, (uint64_t)((insn >> 5) & 0xffffu), insn);
		} else if ((insn & 0xfffff000u) == 0xd5032000u) {
			/* NOP / HINT / PACIASP / AUTIASP / PACIBSP / AUTIBSP / BTI */
		} else if ((insn & 0xfffff000u) == 0xd5033000u) {
			if ((insn & 0xffu) == 0x5fu) vm->excl_valid = 0u;
		} else if ((insn & 0xffc00000u) == 0xd5000000u) {
			int l = ((insn >> 21) & 1u) != 0u;
			uint32_t sysreg = (insn >> 5) & 0xffffu, rt = insn & 31u;
			if (l) {
				uint64_t v = 0ull;
#ifdef ARM64RUN_HOST_TEST
				if (sysreg == 0xdf02u && vm->ops && vm->ops->cntvct) v = vm->ops->cntvct(vm);
				else if (sysreg == 0xdf00u && vm->ops && vm->ops->cntfrq) v = vm->ops->cntfrq(vm);
#else
				extern uint64_t host_cntvct(struct arm64_vm *vm);
				extern uint64_t host_cntfrq(struct arm64_vm *vm);
				if (sysreg == 0xdf02u) v = host_cntvct(vm);
				else if (sysreg == 0xdf00u) v = host_cntfrq(vm);
#endif
				else if (sysreg == 0xde82u || sysreg == 0xde83u) v = vm->tpidr_el0;
				else if (sysreg == 0xda10u) v = (uint64_t)vm->nzcv;
				a64_set_x(vm, rt, v, 1);
			} else {
				uint64_t v = a64_get_x(vm, rt);
				if (sysreg == 0xde82u) vm->tpidr_el0 = v;
				else if (sysreg == 0xda10u) vm->nzcv = (uint32_t)v & 0xf0000000u;
			}
		} else return a64_fault(vm, -28, vm->pc, insn);
		vm->pc = next_pc;
		return 0;
	}

	if ((op0 & 0x5u) == 0x4u) {
		uint32_t top = (insn >> 24) & 0x3fu;
		int is_vec = ((insn >> 26) & 1u) != 0u;

		if ((top & 0x3bu) == 0x18u) {
			uint32_t opc = (insn >> 30) & 3u, rt = insn & 31u;
			uint64_t addr = (uint64_t)((int64_t)vm->pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
			uint32_t sz = is_vec ? (4u << opc) : ((opc == 1u) ? 8u : 4u);
			uint8_t *hp = a64_g2h(vm, addr, sz, 0);
			if (!hp) return a64_fault(vm, -30, addr, insn);
			if (is_vec) { a64_zero(vm->v[rt], 16u); a64_copy(vm->v[rt], hp, sz); }
			else if (opc == 0u) a64_set_x(vm, rt, a64_ld32(hp), 0);
			else if (opc == 1u) a64_set_x(vm, rt, a64_ld64(hp), 1);
			else if (opc == 2u) a64_set_x(vm, rt, a64_sext(a64_ld32(hp), 32u), 1);
			else return a64_fault(vm, -30, addr, insn);
			vm->pc = next_pc; return 0;
		}
		if ((top & 0x38u) == 0x28u) {
			uint32_t opc = (insn >> 30) & 3u, mode = (insn >> 23) & 3u;
			int is_load = ((insn >> 22) & 1u) != 0u;
			uint32_t rt2 = (insn >> 10) & 31u, rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint32_t scale = is_vec ? (2u + opc) : ((opc == 2u) ? 3u : 2u);
			if (is_vec && opc > 2u) return a64_fault(vm, -31, vm->pc, insn);
			uint32_t sz = 1u << scale;
			int64_t off = (int64_t)a64_sext((insn >> 15) & 0x7fu, 7u) << scale;
			uint64_t base = a64_get_xsp(vm, rn);
			uint64_t addr = (mode == 1u) ? base : (uint64_t)((int64_t)base + off);
			uint8_t *hp = a64_g2h(vm, addr, sz * 2u, !is_load);
			if (!hp) return a64_fault(vm, -32, addr, insn);
			if (is_vec) {
				if (is_load) { a64_zero(vm->v[rt], 16u); a64_copy(vm->v[rt], hp, sz); a64_zero(vm->v[rt2], 16u); a64_copy(vm->v[rt2], hp + sz, sz); }
				else { a64_copy(hp, vm->v[rt], sz); a64_copy(hp + sz, vm->v[rt2], sz); }
			} else if (is_load) {
				if (opc == 0u) { a64_set_x(vm, rt, a64_ld32(hp), 0); a64_set_x(vm, rt2, a64_ld32(hp + 4), 0); }
				else if (opc == 1u) { a64_set_x(vm, rt, a64_sext(a64_ld32(hp), 32u), 1); a64_set_x(vm, rt2, a64_sext(a64_ld32(hp + 4), 32u), 1); }
				else { a64_set_x(vm, rt, a64_ld64(hp), 1); a64_set_x(vm, rt2, a64_ld64(hp + 8), 1); }
			} else {
				if (opc == 2u) { a64_st64(hp, a64_get_x(vm, rt)); a64_st64(hp + 8, a64_get_x(vm, rt2)); }
				else { a64_st32(hp, (uint32_t)a64_get_x(vm, rt)); a64_st32(hp + 4, (uint32_t)a64_get_x(vm, rt2)); }
			}
			if (mode == 1u || mode == 3u) a64_set_xsp(vm, rn, (uint64_t)((int64_t)base + off), 1);
			vm->pc = next_pc; return 0;
		}
		if (!is_vec && (insn & 0x3f000000u) == 0x08000000u) {
			uint32_t size = (insn >> 30) & 3u, sz = 1u << size;
			int is_load = ((insn >> 22) & 1u) != 0u;
			int is_cas = ((insn >> 23) & 1u) == 1u && ((insn >> 21) & 1u) == 1u && ((insn >> 10) & 0x1fu) == 0x1fu;
			uint32_t rs = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint64_t addr = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, addr, sz, !is_load || is_cas);
			if (!hp) return a64_fault(vm, -33, addr, insn);
			if (is_cas) {
				uint64_t oldv = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				uint64_t mask = (sz == 8u) ? ~0ull : ((1ull << (sz * 8u)) - 1ull);
				if ((oldv & mask) == (a64_get_x(vm, rs) & mask)) {
					uint64_t nv = a64_get_x(vm, rt);
					if (sz == 1u) hp[0] = (uint8_t)nv; else if (sz == 2u) a64_st16(hp, (uint16_t)nv);
					else if (sz == 4u) a64_st32(hp, (uint32_t)nv); else a64_st64(hp, nv);
				}
				a64_set_x(vm, rs, oldv, size == 3u);
				vm->pc = next_pc; return 0;
			}
			int is_excl = ((insn >> 23) & 1u) == 0u;
			if (is_load) {
				uint64_t v = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				a64_set_x(vm, rt, v, size == 3u);
				if (is_excl) { vm->excl_valid = 1u; vm->excl_addr = addr; }
			} else {
				uint64_t v = a64_get_x(vm, rt);
				int do_st = !is_excl || (vm->excl_valid && vm->excl_addr == addr);
				if (do_st) {
					if (sz == 1u) hp[0] = (uint8_t)v; else if (sz == 2u) a64_st16(hp, (uint16_t)v);
					else if (sz == 4u) a64_st32(hp, (uint32_t)v); else a64_st64(hp, v);
				}
				if (is_excl) { a64_set_x(vm, rs, do_st ? 0ull : 1ull, 0); vm->excl_valid = 0u; }
			}
			vm->pc = next_pc; return 0;
		}
		if (!is_vec && (insn & 0x3f200c00u) == 0x38200000u) {
			uint32_t size = (insn >> 30) & 3u, sz = 1u << size, opc = (insn >> 12) & 7u;
			uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint8_t *hp = a64_g2h(vm, a64_get_xsp(vm, rn), sz, 1);
			if (!hp) return a64_fault(vm, -33, a64_get_xsp(vm, rn), insn);
			uint64_t oldv = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
			uint64_t val = a64_get_x(vm, rm);
			uint64_t nv = ((insn >> 15) & 1u) ? val : ((opc == 0u) ? (oldv + val) : (opc == 1u) ? (oldv & ~val) : (opc == 2u) ? (oldv ^ val) : (oldv | val));
			if (sz == 1u) hp[0] = (uint8_t)nv; else if (sz == 2u) a64_st16(hp, (uint16_t)nv);
			else if (sz == 4u) a64_st32(hp, (uint32_t)nv); else a64_st64(hp, nv);
			a64_set_x(vm, rt, oldv, size == 3u);
			vm->pc = next_pc; return 0;
		}
		if ((insn & 0x3b000000u) == 0x38000000u || (insn & 0x3b000000u) == 0x39000000u) {
			uint32_t size = (insn >> 30) & 3u, opc = (insn >> 22) & 3u;
			uint32_t scale = is_vec ? (size + ((opc >> 1) ? 4u : 0u)) : size;
			if (is_vec && scale > 4u) return a64_fault(vm, -34, vm->pc, insn);
			uint32_t sz = 1u << scale;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint64_t base = a64_get_xsp(vm, rn), addr;
			int wb = 0; int64_t wb_off = 0;
			if ((insn >> 24) & 1u) addr = base + ((uint64_t)((insn >> 10) & 0xfffu) << scale);
			else if (((insn >> 21) & 1u) && ((insn >> 10) & 3u) == 2u) addr = base + a64_extend_reg(a64_get_x(vm, (insn >> 16) & 31u), (insn >> 13) & 7u, ((insn >> 12) & 1u) ? scale : 0u);
			else {
				uint32_t mode = (insn >> 10) & 3u;
				wb_off = (int64_t)a64_sext((insn >> 12) & 0x1ffu, 9u);
				if (mode == 1u) { addr = base; wb = 1; } else { addr = (uint64_t)((int64_t)base + wb_off); wb = (mode == 3u); }
			}
			int is_store = is_vec ? ((opc & 1u) == 0u) : (opc == 0u);
			if (!is_vec && !is_store && opc == 2u && size == 3u) { vm->pc = next_pc; return 0; }
			uint8_t *hp = a64_g2h(vm, addr, sz, is_store);
			if (!hp) return a64_fault(vm, -34, addr, insn);
			if (is_vec) {
				if (is_store) a64_copy(hp, vm->v[rt], sz); else { a64_zero(vm->v[rt], 16u); a64_copy(vm->v[rt], hp, sz); }
			} else if (is_store) {
				uint64_t v = a64_get_x(vm, rt);
				if (sz == 1u) hp[0] = (uint8_t)v; else if (sz == 2u) a64_st16(hp, (uint16_t)v);
				else if (sz == 4u) a64_st32(hp, (uint32_t)v); else a64_st64(hp, v);
			} else if (opc == 1u) {
				uint64_t v = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				a64_set_x(vm, rt, v, size == 3u);
			} else {
				uint64_t v = (sz == 1u) ? a64_sext(hp[0], 8u) : (sz == 2u) ? a64_sext(a64_ld16(hp), 16u) : a64_sext(a64_ld32(hp), 32u);
				a64_set_x(vm, rt, v, opc == 2u);
			}
			if (wb) a64_set_xsp(vm, rn, (uint64_t)((int64_t)base + wb_off), 1);
			vm->pc = next_pc; return 0;
		}
		return a64_fault(vm, -35, vm->pc, insn);
	}

	if ((op0 & 0x7u) == 0x7u) return a64_step_fpsimd(vm, insn, next_pc);

	if ((op0 & 0x7u) == 0x5u) {
		int is64 = (insn >> 31) != 0u;
		uint32_t rd = insn & 31u, rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u;
		uint32_t op1_bit = (insn >> 28) & 1u, op2 = (insn >> 21) & 0xfu;

		if (op1_bit == 0u && ((op2 & 0x8u) == 0u)) {
			uint32_t opc = (insn >> 29) & 3u, shift = (insn >> 22) & 3u, amt = (insn >> 10) & 0x3fu;
			uint64_t a = a64_get_x(vm, rn), b = a64_shift_reg(a64_get_x(vm, rm), shift, amt, is64);
			if ((insn >> 21) & 1u) b = ~b;
			uint64_t res = (opc == 0u) ? (a & b) : (opc == 1u) ? (a | b) : (opc == 2u) ? (a ^ b) : (a & b);
			if (opc == 3u) res = a64_logic_flags(res, is64, &vm->nzcv);
			a64_set_x(vm, rd, res, is64);
		} else if (op1_bit == 0u && ((op2 & 0x8u) != 0u)) {
			int sub = ((insn >> 30) & 1u) != 0u, setf = ((insn >> 29) & 1u) != 0u;
			uint64_t a, b;
			if ((insn >> 21) & 1u) { a = a64_get_xsp(vm, rn); b = a64_extend_reg(a64_get_x(vm, rm), (insn >> 13) & 7u, (insn >> 10) & 7u); }
			else { a = a64_get_x(vm, rn); b = a64_shift_reg(a64_get_x(vm, rm), (insn >> 22) & 3u, (insn >> 10) & 0x3fu, is64); }
			uint64_t res = a64_addsub(a, b, sub, is64, sub ? 1u : 0u, setf, &vm->nzcv);
			if (setf) a64_set_x(vm, rd, res, is64); else a64_set_xsp(vm, rd, res, is64);
		} else if (op1_bit == 1u && op2 == 0x0u) {
			int sub = ((insn >> 30) & 1u) != 0u, setf = ((insn >> 29) & 1u) != 0u;
			a64_set_x(vm, rd, a64_addsub(a64_get_x(vm, rn), a64_get_x(vm, rm), sub, is64, (vm->nzcv & A64_NZCV_C) ? 1u : 0u, setf, &vm->nzcv), is64);
		} else if (op1_bit == 1u && op2 == 0x2u) {
			int sub = ((insn >> 30) & 1u) != 0u;
			if (a64_cond(vm->nzcv, (insn >> 12) & 0xfu)) {
				uint64_t b = ((insn >> 11) & 1u) ? (uint64_t)((insn >> 16) & 31u) : a64_get_x(vm, rm);
				(void)a64_addsub(a64_get_x(vm, rn), b, sub, is64, sub ? 1u : 0u, 1, &vm->nzcv);
			} else vm->nzcv = (insn & 0xfu) << 28;
		} else if (op1_bit == 1u && op2 == 0x4u) {
			uint32_t op = (insn >> 30) & 1u, o2 = (insn >> 10) & 1u;
			uint64_t res = a64_cond(vm->nzcv, (insn >> 12) & 0xfu) ? a64_get_x(vm, rn)
			    : (op && o2) ? (0ull - a64_get_x(vm, rm)) : op ? ~a64_get_x(vm, rm) : o2 ? (a64_get_x(vm, rm) + 1ull) : a64_get_x(vm, rm);
			a64_set_x(vm, rd, res, is64);
		} else if (op1_bit == 1u && op2 == 0x6u) {
			uint32_t opcode2 = (insn >> 10) & 0x3fu;
			if (((insn >> 30) & 1u) == 1u) {
				uint64_t v = a64_get_x(vm, rn), res = 0ull;
				if (opcode2 == 0x0u) { uint32_t bits = is64 ? 64u : 32u; for (uint32_t i = 0u; i < bits; i++) res = (res << 1) | ((v >> i) & 1ull); }
				else if (opcode2 == 0x1u) res = is64 ? (((v & 0x00ff00ff00ff00ffull) << 8) | ((v >> 8) & 0x00ff00ff00ff00ffull)) : (uint64_t)((((uint32_t)v & 0x00ff00ffu) << 8) | (((uint32_t)v >> 8) & 0x00ff00ffu));
				else if (opcode2 == 0x2u) { res = (uint64_t)(((v & 0xffu) << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | ((v >> 24) & 0xffu)); if (is64) { uint64_t hi = v >> 32; res |= (((hi & 0xffu) << 24) | ((hi & 0xff00u) << 8) | ((hi >> 8) & 0xff00u) | ((hi >> 24) & 0xffu)) << 32; } }
				else if (opcode2 == 0x3u) { for (uint32_t i = 0u; i < 8u; i++) res = (res << 8) | ((v >> (i * 8u)) & 0xffull); }
				else if (opcode2 == 0x4u) res = is64 ? a64_fp_clz64(v) : (a64_fp_clz64((uint64_t)(uint32_t)v) - 32u);
				else if (opcode2 == 0x5u) { uint64_t top = is64 ? (v >> 63) : ((v >> 31) & 1ull); uint64_t x = top ? ~v : v; res = (is64 ? a64_fp_clz64(x) : (a64_fp_clz64((uint64_t)(uint32_t)x) - 32u)) - 1u; }
				else if (opcode2 == 0x10u || opcode2 == 0x11u) res = a64_strip_pac(vm, v);
				else return a64_fault(vm, -40, vm->pc, insn);
				a64_set_x(vm, rd, res, is64);
			} else {
				uint64_t a = a64_get_x(vm, rn), b = a64_get_x(vm, rm), res;
				if (opcode2 == 0x2u) res = is64 ? (b ? (a / b) : 0ull) : (((uint32_t)b) ? ((uint32_t)a / (uint32_t)b) : 0u);
				else if (opcode2 == 0x3u) res = is64 ? (uint64_t)a64_sdiv64((int64_t)a, (int64_t)b) : (((int32_t)(uint32_t)b == 0) ? 0u : (((int32_t)(uint32_t)a == (int32_t)0x80000000 && (int32_t)(uint32_t)b == -1) ? (uint32_t)a : (uint32_t)((int32_t)(uint32_t)a / (int32_t)(uint32_t)b)));
				else if (opcode2 == 0x8u) res = a64_shift_reg(a, 0u, (uint32_t)b, is64);
				else if (opcode2 == 0x9u) res = a64_shift_reg(a, 1u, (uint32_t)b, is64);
				else if (opcode2 == 0xau) res = a64_shift_reg(a, 2u, (uint32_t)b, is64);
				else if (opcode2 == 0xbu) res = a64_shift_reg(a, 3u, (uint32_t)b, is64);
				else if (opcode2 == 0x0u || opcode2 == 0x1u || opcode2 == 0x4u || opcode2 == 0x5u) res = a;
				else return a64_fault(vm, -41, vm->pc, insn);
				a64_set_x(vm, rd, res, is64);
			}
		} else if (op1_bit == 1u && (op2 & 0x8u) != 0u) {
			uint32_t op31 = (insn >> 21) & 7u, ra = (insn >> 10) & 31u;
			int o0 = ((insn >> 15) & 1u) != 0u;
			uint64_t a = a64_get_x(vm, rn), b = a64_get_x(vm, rm), c = a64_get_x(vm, ra);
			if (op31 == 0u) a64_set_x(vm, rd, o0 ? (c - a * b) : (c + a * b), is64);
			else if (op31 == 1u && is64) a64_set_x(vm, rd, o0 ? (c - (uint64_t)((int64_t)(int32_t)(uint32_t)a * (int64_t)(int32_t)(uint32_t)b)) : (c + (uint64_t)((int64_t)(int32_t)(uint32_t)a * (int64_t)(int32_t)(uint32_t)b)), 1);
			else if (op31 == 5u && is64) a64_set_x(vm, rd, o0 ? (c - (uint64_t)(uint32_t)a * (uint64_t)(uint32_t)b) : (c + (uint64_t)(uint32_t)a * (uint64_t)(uint32_t)b), 1);
			else if (op31 == 2u && is64) { int64_t hi = 0; uint64_t lo = 0; a64_i64_mul128((int64_t)a, (int64_t)b, &hi, &lo); a64_set_x(vm, rd, (uint64_t)hi, 1); }
			else if (op31 == 6u && is64) { uint64_t hi = 0, lo = 0; a64_u64_mul128(a, b, &hi, &lo); a64_set_x(vm, rd, hi, 1); }
			else return a64_fault(vm, -42, vm->pc, insn);
		} else return a64_fault(vm, -43, vm->pc, insn);
		vm->pc = next_pc;
		return 0;
	}

	return a64_fault(vm, -49, vm->pc, insn);
}

static inline int a64_run_until_halt(struct arm64_vm *vm) {
	while (!vm->halted) {
		if (vm->steps >= vm->max_steps) return a64_fault(vm, -99, vm->pc, 0u);
		if (vm->pc == A64_RET_SENTINEL) return 0;
		int rc = a64_step(vm);
		if (rc != 0) return rc;
	}
	return vm->exit_code;
}

static inline int a64_call_fn(struct arm64_vm *vm, uint64_t fn_pc) {
	uint64_t saved_pc = vm->pc, saved_lr = vm->x[30];
	vm->pc = a64_strip_pac(vm, fn_pc);
	vm->x[30] = A64_RET_SENTINEL;
	vm->halted = 0;
	int rc = a64_run_until_halt(vm);
	if (vm->halted) return rc;
	vm->pc = saved_pc; vm->x[30] = saved_lr;
	return 0;
}

static inline int a64_run(struct arm64_vm *vm) {
	return a64_run_until_halt(vm);
}

#endif /* ARM64RUN_VM_H */
