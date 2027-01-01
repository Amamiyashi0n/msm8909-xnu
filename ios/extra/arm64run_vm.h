#ifndef ARM64RUN_VM_H
#define ARM64RUN_VM_H

/*
 * Freestanding, alignment-safe AArch64 / ARM64e (ARMv8-A + v8.1 LSE + v8.3 PAC/BTI
 * compat + CRC32 + scalar FP64/FP32 + AdvSIMD integer/float + LD1/ST1) interpreter
 * with multi-thread-safe shared memory/dyld state for 32-bit ARMv7k hosts.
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

#define A64_MH_MAGIC_64            0xfeedfacfu
#define A64_FAT_MAGIC              0xcafebabeu
#define A64_FAT_MAGIC_64           0xcafebabfu
#define A64_CPU_TYPE_ARM64         0x0100000cu
#define A64_CPU_SUBTYPE_ARM64E     2u
#define A64_MH_EXECUTE             2u
#define A64_MH_DYLIB               6u
#define A64_LC_SYMTAB              0x02u
#define A64_LC_UNIXTHREAD          0x05u
#define A64_LC_LOAD_DYLIB          0x0cu
#define A64_LC_ID_DYLIB            0x0du
#define A64_LC_SEGMENT_64          0x19u
#define A64_LC_LOAD_WEAK_DYLIB     0x80000018u
#define A64_LC_RPATH               0x8000001cu
#define A64_LC_REEXPORT_DYLIB      0x8000001fu
#define A64_LC_DYLD_INFO           0x22u
#define A64_LC_DYLD_INFO_ONLY      0x80000022u
#define A64_LC_MAIN                0x80000028u
#define A64_LC_BUILD_VERSION       0x32u
#define A64_LC_DYLD_EXPORTS_TRIE   0x80000033u
#define A64_LC_DYLD_CHAINED_FIXUPS 0x80000034u
#define A64_PLATFORM_IOS           2u
#define A64_ARM_THREAD_STATE64     6u

#define A64_MAX_SEGS               128u
#define A64_MAX_DYLIBS             28u
#define A64_MAX_INTERPOSES         32u
#define A64_MAX_MMAPS              128u
#define A64_MAX_TLV_TMPLS          16u
#define A64_STACK_BASE             0x0000007000000000ull
#define A64_STACK_SIZE             0x00010000u /* 64 KB */
#define A64_THREAD_STACK_STRIDE    0x00020000ull
#define A64_MMAP_BASE              0x0000006000000000ull
#define A64_DYLIB_BASE_STEP        0x0000000010000000ull
#define A64_DYLIB_BASE_START       0x0000000200000000ull
#define A64_MAIN_PIE_BASE          0x0000000100000000ull
#define A64_RET_SENTINEL           0x0000007ffffff000ull
#define A64_PAC_MASK               0x0000007fffffffffull
#define A64_DEFAULT_MAX_STEPS      50000000ull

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

struct a64_tlv_tmpl {
	uint64_t key;
	uint64_t data_va;
	uint64_t data_size;
	uint64_t total_size;
};

#include "arm64run_pac.h"

struct a64_inval_ent {
	uint64_t va;
	uint32_t len;
	uint32_t _pad;
};
#define A64_INVAL_RING_SZ 16u

struct arm64_shared {
	volatile uint32_t vm_lock;
	volatile uint32_t atomic_lock;
	volatile uint32_t vm_epoch;
	volatile uint32_t code_epoch;
	volatile uint32_t inval_seq;
	struct a64_inval_ent inval_ring[A64_INVAL_RING_SZ];
	uint64_t excl_seq;
	struct arm64_seg segs[A64_MAX_SEGS];
	volatile uint32_t nsegs;
	uint8_t *mmap_pool;
	uint32_t mmap_cap;
	uint32_t mmap_used;
	struct a64_mmap_blk mmap_blks[A64_MAX_MMAPS];
	uint32_t nmmap_blks;
	struct a64_tlv_tmpl tlv_tmpls[A64_MAX_TLV_TMPLS];
	uint32_t ntlv_tmpls;
	uint32_t is_arm64e;
	uint32_t is_fat_univ;
	uint32_t has_build_ver;
	uint32_t bv_platform;
	uint32_t bv_minos;
	uint32_t bv_sdk;
	uint32_t ndylibs_loaded;
	uint32_t ctors_run;
	uint32_t fixups_applied;
	uint32_t classic_fixups;
	uint64_t entry_pc;
	struct a64_pac_keys pac_keys;
	struct { uint64_t replacement; uint64_t replacee; uint64_t owner_base; } interposes[A64_MAX_INTERPOSES];
	uint32_t n_interposes;
	char last_err_sym[96];
	const struct arm64_host_ops *ops;
};

struct arm64_vm {
	uint64_t x[31];
	uint8_t  v[32][16];
	uint64_t sp;
	uint64_t pc;
	uint64_t tpidr_el0;
	uint32_t nzcv;
	uint32_t fpcr;
	uint32_t fpsr;
	uint32_t excl_valid;
	uint64_t excl_addr;
	uint64_t excl_seq;
	uint64_t steps;
	uint64_t max_steps;
	uint64_t syscall_count;
	uint32_t thread_id;
	int halted;
	int exit_code;
	int fault_code;
	uint64_t fault_pc;
	uint64_t fault_addr;
	uint32_t fault_insn;
	struct arm64_seg tlb[8];
	uint32_t tlb_epoch[8];
	uint64_t last_vmaddr;
	uint64_t last_vmsize;
	uint8_t *last_host;
	uint32_t last_prot;
	uint32_t last_epoch;
	struct arm64_shared *sh;
	struct arm64_shared inline_sh;
};

static inline struct arm64_shared *a64_sh(struct arm64_vm *vm) {
	return vm->sh ? vm->sh : &vm->inline_sh;
}
static inline const struct arm64_shared *a64_shc(const struct arm64_vm *vm) {
	return vm->sh ? vm->sh : &vm->inline_sh;
}

/* Pure ARM32 ldrex/strex spinlock (0-blx, SMP-safe across 4 Cortex-A7 cores) */
static inline void a64_spin_lock(volatile uint32_t *lk) {
#ifdef ARM64RUN_HOST_TEST
	while (__atomic_test_and_set(lk, __ATOMIC_ACQUIRE)) {}
#else
	uint32_t tmp = 0u, res = 0u;
	__asm__ volatile(
		"1: ldrex %0, [%2]\n\t"
		"   cmp %0, #0\n\t"
		"   bne 1b\n\t"
		"   mov %0, #1\n\t"
		"   strex %1, %0, [%2]\n\t"
		"   cmp %1, #0\n\t"
		"   bne 1b\n\t"
		"   dmb sy\n\t"
		: "=&r"(tmp), "=&r"(res)
		: "r"(lk)
		: "memory", "cc");
#endif
}
static inline void a64_spin_unlock(volatile uint32_t *lk) {
#ifdef ARM64RUN_HOST_TEST
	__atomic_clear(lk, __ATOMIC_RELEASE);
#else
	__asm__ volatile("dmb sy" ::: "memory");
	*lk = 0u;
#endif
}
static inline void a64_dmb(void) {
#ifdef ARM64RUN_HOST_TEST
	__atomic_thread_fence(__ATOMIC_SEQ_CST);
#else
	__asm__ volatile("dmb sy" ::: "memory");
#endif
}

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
	return a64_shc(vm)->is_arm64e ? (ptr & A64_PAC_MASK) : ptr;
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
	struct arm64_shared *sh = a64_sh(vm);
	if (sh->is_arm64e && ((gva >> 53) & 3u) != 0u) return (uint8_t *)0;
	gva = a64_strip_pac(vm, gva);
	uint32_t ep = sh->vm_epoch;
	if (vm->last_epoch == ep && ep != 0u &&
	    gva >= vm->last_vmaddr && gva - vm->last_vmaddr <= vm->last_vmsize &&
	    len <= vm->last_vmsize - (gva - vm->last_vmaddr)) {
		if (want_w && (vm->last_prot & 2u) == 0u) return (uint8_t *)0;
		return vm->last_host + (size_t)(gva - vm->last_vmaddr);
	}
	uint32_t slot = (uint32_t)((gva >> 16) ^ (gva >> 22)) & 7u;
	if (vm->tlb_epoch[slot] == ep && ep != 0u &&
	    gva >= vm->tlb[slot].vmaddr && gva - vm->tlb[slot].vmaddr <= vm->tlb[slot].vmsize &&
	    len <= vm->tlb[slot].vmsize - (gva - vm->tlb[slot].vmaddr)) {
		if (want_w && (vm->tlb[slot].prot & 2u) == 0u) return (uint8_t *)0;
		vm->last_vmaddr = vm->tlb[slot].vmaddr; vm->last_vmsize = vm->tlb[slot].vmsize;
		vm->last_host = vm->tlb[slot].host; vm->last_prot = vm->tlb[slot].prot; vm->last_epoch = ep;
		return vm->tlb[slot].host + (size_t)(gva - vm->tlb[slot].vmaddr);
	}
	uint32_t ns = sh->nsegs;
	for (uint32_t i = 0u; i < ns; i++) {
		const struct arm64_seg *s = &sh->segs[i];
		if (gva >= s->vmaddr && gva - s->vmaddr <= s->vmsize && len <= s->vmsize - (gva - s->vmaddr)) {
			if (want_w && (s->prot & 2u) == 0u) return (uint8_t *)0;
			if (ep == 0u) { sh->vm_epoch = 1u; ep = 1u; }
			vm->tlb[slot] = *s; vm->tlb_epoch[slot] = ep;
			vm->last_vmaddr = s->vmaddr; vm->last_vmsize = s->vmsize;
			vm->last_host = s->host; vm->last_prot = s->prot; vm->last_epoch = ep;
			return s->host + (size_t)(gva - s->vmaddr);
		}
	}
	return (uint8_t *)0;
}

static inline uint64_t a64_guest_mmap(struct arm64_vm *vm, uint64_t len) {
	struct arm64_shared *sh = a64_sh(vm);
	uint64_t alen = (len + 4095ull) & ~4095ull;
	if (!sh->mmap_pool || alen == 0ull || alen > (uint64_t)sh->mmap_cap) return (uint64_t)-1;
	uint32_t need = (uint32_t)alen;
	a64_spin_lock(&sh->vm_lock);
	int best = -1;
	for (uint32_t i = 0u; i < sh->nmmap_blks; i++) {
		struct a64_mmap_blk *b = &sh->mmap_blks[i];
		if (!b->used && b->size >= need) {
			if (best < 0 || b->size < sh->mmap_blks[best].size) best = (int)i;
		}
	}
	if (best >= 0) {
		struct a64_mmap_blk *b = &sh->mmap_blks[best];
		uint32_t orig_sz = b->size;
		uint64_t base = A64_MMAP_BASE + (uint64_t)b->off;
		uint8_t *host = sh->mmap_pool + b->off;
		a64_zero(host, need);
		if (orig_sz > need && sh->nmmap_blks < A64_MAX_MMAPS && sh->nsegs < A64_MAX_SEGS) {
			struct a64_mmap_blk *rem = &sh->mmap_blks[sh->nmmap_blks++];
			rem->off = b->off + need;
			rem->size = orig_sz - need;
			rem->used = 0u;
			rem->seg_idx = 0xffffffffu;
			b->size = need;
		}
		b->used = 1u;
		if (b->seg_idx < sh->nsegs) {
			sh->segs[b->seg_idx].vmaddr = base;
			sh->segs[b->seg_idx].vmsize = b->size;
			sh->segs[b->seg_idx].host = host;
			a64_dmb();
			sh->segs[b->seg_idx].prot = 3u;
		} else if (sh->nsegs < A64_MAX_SEGS) {
			uint32_t si = sh->nsegs;
			b->seg_idx = si;
			sh->segs[si].vmaddr = base;
			sh->segs[si].vmsize = b->size;
			sh->segs[si].prot = 3u;
			sh->segs[si].host = host;
			a64_dmb();
			sh->nsegs = si + 1u;
		} else {
			a64_spin_unlock(&sh->vm_lock);
			return (uint64_t)-1;
		}
		a64_dmb();
		sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
		a64_spin_unlock(&sh->vm_lock);
		return base;
	}
	if (need > (sh->mmap_cap - sh->mmap_used) || sh->nsegs >= A64_MAX_SEGS || sh->nmmap_blks >= A64_MAX_MMAPS) {
		a64_spin_unlock(&sh->vm_lock);
		return (uint64_t)-1;
	}
	uint32_t off = sh->mmap_used;
	uint64_t base = A64_MMAP_BASE + (uint64_t)off;
	uint8_t *host = sh->mmap_pool + off;
	a64_zero(host, need);
	sh->mmap_used += need;
	uint32_t si = sh->nsegs;
	sh->segs[si].vmaddr = base;
	sh->segs[si].vmsize = need;
	sh->segs[si].prot = 3u;
	sh->segs[si].host = host;
	a64_dmb();
	sh->nsegs = si + 1u;
	sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
	struct a64_mmap_blk *b = &sh->mmap_blks[sh->nmmap_blks++];
	b->off = off; b->size = need; b->used = 1u; b->seg_idx = si;
	a64_spin_unlock(&sh->vm_lock);
	return base;
}

static inline int a64_guest_munmap(struct arm64_vm *vm, uint64_t gva, uint64_t len) {
	(void)len;
	if (gva < A64_MMAP_BASE) return 0;
	struct arm64_shared *sh = a64_sh(vm);
	uint64_t rel = gva - A64_MMAP_BASE;
	a64_spin_lock(&sh->vm_lock);
	for (uint32_t i = 0u; i < sh->nmmap_blks; i++) {
		struct a64_mmap_blk *b = &sh->mmap_blks[i];
		if (b->used && (uint64_t)b->off == rel) {
			uint32_t old_prot = (b->seg_idx < sh->nsegs) ? sh->segs[b->seg_idx].prot : 0u;
			b->used = 0u;
			if (b->seg_idx < sh->nsegs) sh->segs[b->seg_idx].prot = 0u;
			/* Coalesce adjacent free blocks to eliminate fragmentation */
			int merged = 1;
			while (merged) {
				merged = 0;
				for (uint32_t j = 0u; j < sh->nmmap_blks; j++) {
					if (j == i || sh->mmap_blks[j].used || sh->mmap_blks[j].size == 0u) continue;
					struct a64_mmap_blk *o = &sh->mmap_blks[j];
					if (b->off + b->size == o->off) {
						b->size += o->size;
						if (o->seg_idx < sh->nsegs) { old_prot |= sh->segs[o->seg_idx].prot; sh->segs[o->seg_idx].prot = 0u; }
						o->size = 0u; o->off = 0xffffffffu; o->seg_idx = 0xffffffffu;
						merged = 1;
					} else if (o->off + o->size == b->off) {
						b->off = o->off; b->size += o->size;
						if (o->seg_idx < sh->nsegs) { old_prot |= sh->segs[o->seg_idx].prot; sh->segs[o->seg_idx].prot = 0u; }
						o->size = 0u; o->off = 0xffffffffu; o->seg_idx = 0xffffffffu;
						merged = 1;
					}
				}
			}
			a64_dmb();
			if (old_prot & 4u) {
				uint32_t sidx = sh->inval_seq & (A64_INVAL_RING_SZ - 1u);
				sh->inval_ring[sidx].va = gva;
				sh->inval_ring[sidx].len = (uint32_t)((len > 0x01000000ull) ? 0x01000000ull : len);
				a64_dmb();
				sh->inval_seq++;
			}
			sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
			break;
		}
	}
	a64_spin_unlock(&sh->vm_lock);
	return 0;
}

static inline int a64_guest_mprotect(struct arm64_vm *vm, uint64_t gva, uint64_t len, uint32_t prot) {
	if (len == 0ull) return 0;
	struct arm64_shared *sh = a64_sh(vm);
	gva = a64_strip_pac(vm, gva);
	a64_spin_lock(&sh->vm_lock);
	for (uint32_t i = 0u; i < sh->nsegs; i++) {
		struct arm64_seg *s = &sh->segs[i];
		if (s->prot != 0u && gva >= s->vmaddr && gva - s->vmaddr < s->vmsize) {
			uint32_t old_prot = s->prot;
			s->prot = prot & 7u;
			a64_dmb();
			if ((old_prot | s->prot) & 4u) {
				uint32_t sidx = sh->inval_seq & (A64_INVAL_RING_SZ - 1u);
				sh->inval_ring[sidx].va = gva;
				sh->inval_ring[sidx].len = (uint32_t)((len > 0x01000000ull) ? 0x01000000ull : len);
				a64_dmb();
				sh->inval_seq++;
			}
			sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
			a64_spin_unlock(&sh->vm_lock);
			return 0;
		}
	}
	a64_spin_unlock(&sh->vm_lock);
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

/* Exact ARMv8 BitfieldMove covering BFM(opc=1), SBFM(opc=0), UBFM(opc=2) */
static inline uint64_t a64_bfm(uint64_t dst, uint64_t src, uint32_t opc, uint32_t immr, uint32_t imms, int is64) {
	uint32_t ds = is64 ? 64u : 32u;
	uint64_t mask = is64 ? ~0ull : 0xffffffffull;
	uint32_t r = immr & (ds - 1u);
	uint32_t s = imms & (ds - 1u);
	uint64_t s_src = src & mask;
	uint64_t bot = (r == 0u) ? s_src : ((is64 ? a64_ror64(s_src, r) : (uint64_t)a64_ror32((uint32_t)s_src, r)) & mask);
	uint64_t wmask, tmask;
	if (s >= r) {
		uint32_t diff = s - r;
		wmask = (diff >= 63u) ? ~0ull : (((1ull << (diff + 1u)) - 1ull) & mask);
		tmask = wmask;
	} else {
		uint32_t width = s + 1u;
		uint32_t lsb = ds - r;
		wmask = (((width >= 64u) ? ~0ull : ((1ull << width) - 1ull)) << lsb) & mask;
		tmask = (lsb + width >= 64u) ? mask : (((1ull << (lsb + width)) - 1ull) & mask);
	}
	uint64_t base_dst = (opc == 1u) ? (dst & mask) : 0ull;
	uint64_t kept = (opc == 1u) ? (dst & mask) : ((opc == 0u && ((s_src >> s) & 1ull)) ? mask : 0ull);
	uint64_t merged = (base_dst & ~wmask) | (bot & wmask);
	return ((kept & ~tmask) | (merged & tmask)) & mask;
}

static inline uint32_t a64_crc32_step(uint32_t crc, uint64_t data, uint32_t nbytes, int castagnoli) {
	uint32_t poly = castagnoli ? 0x82f63b78u : 0xedb88320u;
	for (uint32_t i = 0u; i < nbytes; i++) {
		crc ^= (uint32_t)((data >> (i * 8u)) & 0xffu);
		for (int b = 0; b < 8; b++) crc = (crc & 1u) ? ((crc >> 1) ^ poly) : (crc >> 1);
	}
	return crc;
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
static inline uint64_t a64_vread_elem(const uint8_t reg[16], uint32_t off, uint32_t esz) {
	if (esz == 1u) return reg[off];
	if (esz == 2u) return a64_ld16(reg + off);
	if (esz == 4u) return a64_ld32(reg + off);
	return a64_ld64(reg + off);
}
static inline void a64_vwrite_elem(uint8_t reg[16], uint32_t off, uint32_t esz, uint64_t val) {
	if (esz == 1u) reg[off] = (uint8_t)val;
	else if (esz == 2u) a64_st16(reg + off, (uint16_t)val);
	else if (esz == 4u) a64_st32(reg + off, (uint32_t)val);
	else a64_st64(reg + off, val);
}
static inline uint8_t a64_popcnt8(uint8_t b) {
	uint8_t c = 0u;
	while (b) { c += (uint8_t)(b & 1u); b >>= 1; }
	return c;
}

static const uint8_t a64_aes_sbox[256] = {
	0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
	0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
	0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
	0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
	0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
	0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
	0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
	0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
	0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
	0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
	0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
	0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
	0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
	0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
	0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
	0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};
static const uint8_t a64_aes_isbox[256] = {
	0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb,
	0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb,
	0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e,
	0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25,
	0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92,
	0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84,
	0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06,
	0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b,
	0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73,
	0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e,
	0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b,
	0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4,
	0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f,
	0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef,
	0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61,
	0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d
};
static inline uint8_t a64_gf_mul(uint8_t a, uint8_t b) {
	uint8_t p = 0u;
	for (uint32_t i = 0u; i < 8u; i++) {
		if (b & 1u) p ^= a;
		uint8_t hi = a & 0x80u;
		a <<= 1; if (hi) a ^= 0x1bu;
		b >>= 1;
	}
	return p;
}
static inline void a64_aes_op(uint8_t dst[16], const uint8_t src[16], uint32_t op) {
	uint8_t st[16];
	if (op == 0u) { /* AESE: ShiftRows(SubBytes(dst ^ src)) */
		static const uint8_t sr[16] = { 0,5,10,15, 4,9,14,3, 8,13,2,7, 12,1,6,11 };
		for (uint32_t i = 0u; i < 16u; i++) st[i] = a64_aes_sbox[dst[sr[i]] ^ src[sr[i]]];
	} else if (op == 1u) { /* AESD: InvShiftRows(InvSubBytes(dst ^ src)) */
		static const uint8_t isr[16] = { 0,13,10,7, 4,1,14,11, 8,5,2,15, 12,9,6,3 };
		for (uint32_t i = 0u; i < 16u; i++) st[i] = a64_aes_isbox[dst[isr[i]] ^ src[isr[i]]];
	} else if (op == 2u) { /* AESMC */
		for (uint32_t c = 0u; c < 16u; c += 4u) {
			uint8_t a0 = src[c], a1 = src[c + 1u], a2 = src[c + 2u], a3 = src[c + 3u];
			st[c + 0u] = (uint8_t)(a64_gf_mul(a0, 2u) ^ a64_gf_mul(a1, 3u) ^ a2 ^ a3);
			st[c + 1u] = (uint8_t)(a0 ^ a64_gf_mul(a1, 2u) ^ a64_gf_mul(a2, 3u) ^ a3);
			st[c + 2u] = (uint8_t)(a0 ^ a1 ^ a64_gf_mul(a2, 2u) ^ a64_gf_mul(a3, 3u));
			st[c + 3u] = (uint8_t)(a64_gf_mul(a0, 3u) ^ a1 ^ a2 ^ a64_gf_mul(a3, 2u));
		}
	} else { /* AESIMC */
		for (uint32_t c = 0u; c < 16u; c += 4u) {
			uint8_t a0 = src[c], a1 = src[c + 1u], a2 = src[c + 2u], a3 = src[c + 3u];
			st[c + 0u] = (uint8_t)(a64_gf_mul(a0, 14u) ^ a64_gf_mul(a1, 11u) ^ a64_gf_mul(a2, 13u) ^ a64_gf_mul(a3, 9u));
			st[c + 1u] = (uint8_t)(a64_gf_mul(a0, 9u)  ^ a64_gf_mul(a1, 14u) ^ a64_gf_mul(a2, 11u) ^ a64_gf_mul(a3, 13u));
			st[c + 2u] = (uint8_t)(a64_gf_mul(a0, 13u) ^ a64_gf_mul(a1, 9u)  ^ a64_gf_mul(a2, 14u) ^ a64_gf_mul(a3, 11u));
			st[c + 3u] = (uint8_t)(a64_gf_mul(a0, 11u) ^ a64_gf_mul(a1, 13u) ^ a64_gf_mul(a2, 9u)  ^ a64_gf_mul(a3, 14u));
		}
	}
	a64_copy(dst, st, 16u);
}

static inline void a64_sha256_hash(uint8_t dst[16], const uint8_t src[16], const uint8_t wk[16], int part1) {
	uint32_t x[4], y[4], w[4];
	const uint8_t *xp = part1 ? dst : src;
	const uint8_t *yp = part1 ? src : dst;
	for (uint32_t i = 0u; i < 4u; i++) {
		x[i] = a64_ld32(xp + i * 4u);
		y[i] = a64_ld32(yp + i * 4u);
		w[i] = a64_ld32(wk + i * 4u);
	}
	for (uint32_t e = 0u; e < 4u; e++) {
		uint32_t ch = (y[0] & y[1]) ^ ((~y[0]) & y[2]);
		uint32_t maj = (x[0] & x[1]) ^ (x[0] & x[2]) ^ (x[1] & x[2]);
		uint32_t s0 = a64_ror32(x[0], 2u) ^ a64_ror32(x[0], 13u) ^ a64_ror32(x[0], 22u);
		uint32_t s1 = a64_ror32(y[0], 6u) ^ a64_ror32(y[0], 11u) ^ a64_ror32(y[0], 25u);
		uint32_t t = y[3] + s1 + ch + w[e];
		uint32_t nx = t + s0 + maj;
		uint32_t ny = t + x[3];
		x[3] = x[2]; x[2] = x[1]; x[1] = x[0]; x[0] = nx;
		y[3] = y[2]; y[2] = y[1]; y[1] = y[0]; y[0] = ny;
	}
	const uint32_t *out = part1 ? x : y;
	for (uint32_t i = 0u; i < 4u; i++) a64_st32(dst + i * 4u, out[i]);
}
static inline void a64_sha256_su0(uint8_t dst[16], const uint8_t src[16]) {
	uint32_t d[4], t[4];
	for (uint32_t i = 0u; i < 4u; i++) d[i] = a64_ld32(dst + i * 4u);
	t[0] = d[1]; t[1] = d[2]; t[2] = d[3]; t[3] = a64_ld32(src);
	for (uint32_t i = 0u; i < 4u; i++) {
		uint32_t s = a64_ror32(t[i], 7u) ^ a64_ror32(t[i], 18u) ^ (t[i] >> 3);
		a64_st32(dst + i * 4u, d[i] + s);
	}
}
static inline void a64_sha256_su1(uint8_t dst[16], const uint8_t nsrc[16], const uint8_t msrc[16]) {
	uint32_t d[4], n[4], m[4], o[4];
	for (uint32_t i = 0u; i < 4u; i++) {
		d[i] = a64_ld32(dst + i * 4u);
		n[i] = a64_ld32(nsrc + i * 4u);
		m[i] = a64_ld32(msrc + i * 4u);
	}
	uint32_t t0 = m[2], t1 = m[3];
	o[0] = d[0] + n[1] + (a64_ror32(t0, 17u) ^ a64_ror32(t0, 19u) ^ (t0 >> 10));
	o[1] = d[1] + n[2] + (a64_ror32(t1, 17u) ^ a64_ror32(t1, 19u) ^ (t1 >> 10));
	o[2] = d[2] + n[3] + (a64_ror32(o[0], 17u) ^ a64_ror32(o[0], 19u) ^ (o[0] >> 10));
	o[3] = d[3] + m[0] + (a64_ror32(o[1], 17u) ^ a64_ror32(o[1], 19u) ^ (o[1] >> 10));
	for (uint32_t i = 0u; i < 4u; i++) a64_st32(dst + i * 4u, o[i]);
}

static inline void a64_vset_h(struct arm64_vm *vm, uint32_t r, uint16_t h) {
	a64_zero(vm->v[r], 16u);
	a64_st16(vm->v[r], h);
}

static inline uint64_t a64_f64_cvt_int(uint64_t bits, int is_uns, int is64, int rmode) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(bits, &s, &e, &m);
	if (t == 2) return 0ull; /* NaN -> 0 */
	if (t == 1) {
		if (is_uns) return s ? 0ull : (is64 ? 0xffffffffffffffffull : 0xffffffffull);
		return s ? (is64 ? 0x8000000000000000ull : 0x80000000ull)
		         : (is64 ? 0x7fffffffffffffffull : 0x7fffffffull);
	}
	uint64_t r = (rmode == 3) ? bits : a64_f64_rint(bits, rmode);
	t = a64_f64_unpack(r, &s, &e, &m);
	if (t == 1) {
		if (is_uns) return s ? 0ull : (is64 ? 0xffffffffffffffffull : 0xffffffffull);
		return s ? (is64 ? 0x8000000000000000ull : 0x80000000ull)
		         : (is64 ? 0x7fffffffffffffffull : 0x7fffffffull);
	}
	if (t != 0 || e < 0) return 0ull;
	if (is_uns) {
		if (s) return 0ull;
		int32_t lim = is64 ? 64 : 32;
		if (e >= lim) return is64 ? 0xffffffffffffffffull : 0xffffffffull;
		return (e >= 52) ? (m << (e - 52)) : (m >> (52 - e));
	}
	int32_t lim = is64 ? 63 : 31;
	if (e >= lim) {
		return s ? (is64 ? 0x8000000000000000ull : 0x80000000ull)
		         : (is64 ? 0x7fffffffffffffffull : 0x7fffffffull);
	}
	uint64_t mag = (e >= 52) ? (m << (e - 52)) : (m >> (52 - e));
	return s ? (0ull - mag) : mag;
}

static inline uint32_t a64_fjcvtzs_eval(uint64_t bits, uint32_t *nzcv_out) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(bits, &s, &e, &m);
	if (t == 2 || t == 1) { *nzcv_out = 0u; return 0u; }
	if (t == -1) { *nzcv_out = s ? 0u : A64_NZCV_Z; return 0u; }
	if (e < 0) { *nzcv_out = 0u; return 0u; }
	if (e >= 84) { *nzcv_out = 0u; return 0u; }
	uint64_t frac = (e < 52) ? (m & ((1ull << (52 - e)) - 1ull)) : 0ull;
	uint64_t mag = (e >= 52) ? ((e - 52 >= 64) ? 0ull : (m << (e - 52))) : (m >> (52 - e));
	uint32_t res = (uint32_t)(s ? (0ull - mag) : mag);
	int exact = (frac == 0ull) && (e < 31 || (e == 31 && s && mag == 0x80000000ull));
	*nzcv_out = exact ? A64_NZCV_Z : 0u;
	return res;
}

static inline uint64_t a64_fp_read_scalar(const struct arm64_vm *vm, uint32_t r, uint32_t ftype) {
	if (ftype == 1u) return a64_vget_u64(vm, r, 0u);
	if (ftype == 3u) return a64_f16_to_f64(a64_vget_u16(vm, r, 0u));
	return a64_f32_to_f64(a64_vget_u32(vm, r, 0u));
}

static inline void a64_fp_write_scalar(struct arm64_vm *vm, uint32_t r, uint32_t ftype, uint64_t df) {
	if (ftype == 1u) a64_vset_d(vm, r, df);
	else if (ftype == 3u) a64_vset_h(vm, r, a64_f64_to_f16(df));
	else a64_vset_s(vm, r, a64_f64_to_f32(df));
}

static inline int a64_step_fpsimd(struct arm64_vm *vm, uint32_t insn, uint64_t next_pc) {
	uint32_t rd = insn & 31u, rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u;

	if ((insn & 0x5f200000u) == 0x1e000000u && ((insn >> 24) & 0x1fu) == 0x1eu && ((insn >> 10) & 0x3fu) != 0x00u) {
		int sf = (insn >> 31) != 0u;
		uint32_t ftype = (insn >> 22) & 3u, rmode = (insn >> 19) & 3u, opcode = (insn >> 16) & 7u;
		uint32_t fbits = 64u - ((insn >> 10) & 0x3fu);
		if (rmode == 3u && (opcode == 0u || opcode == 1u)) {
			uint64_t df = a64_fp_read_scalar(vm, rn, ftype);
			uint64_t s, m; int32_t e;
			int t = a64_f64_unpack(df, &s, &e, &m);
			if (t == 0) df = a64_f64_pack(s, e + (int32_t)fbits, m);
			a64_set_x(vm, rd, a64_f64_cvt_int(df, opcode == 1u, sf, 3), sf);
			vm->pc = next_pc; return 0;
		}
		if (rmode == 0u && (opcode == 2u || opcode == 3u)) {
			uint64_t gx = sf ? a64_get_x(vm, rn) : ((opcode == 2u) ? a64_sext((uint32_t)a64_get_x(vm, rn), 32u) : (uint64_t)(uint32_t)a64_get_x(vm, rn));
			uint64_t df = (opcode == 2u) ? a64_i64_to_f64((int64_t)gx) : a64_u64_to_f64(gx);
			uint64_t s, m; int32_t e;
			int t = a64_f64_unpack(df, &s, &e, &m);
			if (t == 0) df = a64_f64_pack(s, e - (int32_t)fbits, m);
			a64_fp_write_scalar(vm, rd, ftype, df);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x5f200000u) == 0x1e200000u && ((insn >> 24) & 0x1fu) == 0x1eu && ((insn >> 10) & 0x3fu) == 0x00u) {
		int sf = (insn >> 31) != 0u;
		uint32_t ftype = (insn >> 22) & 3u, rmode = (insn >> 19) & 3u, opcode = (insn >> 16) & 7u;
		if (rmode == 0u && opcode == 7u) {
			if (ftype == 1u && sf) a64_vset_d(vm, rd, a64_get_x(vm, rn));
			else if (ftype == 0u && !sf) a64_vset_s(vm, rd, (uint32_t)a64_get_x(vm, rn));
			else if (ftype == 3u) a64_vset_h(vm, rd, (uint16_t)a64_get_x(vm, rn));
			else return a64_fault(vm, -60, vm->pc, insn);
		} else if (rmode == 0u && opcode == 6u) {
			if (ftype == 1u && sf) a64_set_x(vm, rd, a64_vget_u64(vm, rn, 0u), 1);
			else if (ftype == 0u && !sf) a64_set_x(vm, rd, (uint64_t)a64_vget_u32(vm, rn, 0u), 0);
			else if (ftype == 3u) a64_set_x(vm, rd, (uint64_t)a64_vget_u16(vm, rn, 0u), sf);
			else return a64_fault(vm, -60, vm->pc, insn);
		} else if (rmode == 1u && ftype == 2u && sf && opcode == 6u) { /* FMOV Xd, Vn.D[1] */
			a64_set_x(vm, rd, a64_vget_u64(vm, rn, 1u), 1);
		} else if (rmode == 1u && ftype == 2u && sf && opcode == 7u) { /* FMOV Vd.D[1], Xn */
			a64_st64(vm->v[rd] + 8u, a64_get_x(vm, rn));
		} else if (rmode == 3u && ftype == 1u && !sf && opcode == 6u) { /* ARMv8.3 FJCVTZS Wd, Dn */
			uint32_t nz = 0u;
			uint32_t res = a64_fjcvtzs_eval(a64_vget_u64(vm, rn, 0u), &nz);
			vm->nzcv = nz;
			a64_set_x(vm, rd, (uint64_t)res, 0);
		} else if (rmode == 0u && (opcode == 2u || opcode == 3u) && ftype != 2u) { /* SCVTF / UCVTF */
			uint64_t gx = sf ? a64_get_x(vm, rn) : ((opcode == 2u) ? a64_sext((uint32_t)a64_get_x(vm, rn), 32u) : (uint64_t)(uint32_t)a64_get_x(vm, rn));
			uint64_t df = (opcode == 2u) ? a64_i64_to_f64((int64_t)gx) : a64_u64_to_f64(gx);
			a64_fp_write_scalar(vm, rd, ftype, df);
		} else if (ftype != 2u && ((opcode == 0u || opcode == 1u) || (rmode == 0u && (opcode == 4u || opcode == 5u)))) {
			/* FCVT{N,P,M,Z,A}{S,U} (H/S/D -> W/X) */
			int rm_idx = (opcode >= 4u) ? 4 : (int)rmode;
			int is_uns = (int)(opcode & 1u);
			uint64_t df = a64_fp_read_scalar(vm, rn, ftype);
			a64_set_x(vm, rd, a64_f64_cvt_int(df, is_uns, sf, rm_idx), sf);
		} else return a64_fault(vm, -60, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f201fe0u) == 0x1e201000u) {
		uint32_t ftype = (insn >> 22) & 3u, imm8 = (insn >> 13) & 0xffu;
		if (ftype == 1u) a64_vset_d(vm, rd, a64_fp_expand_imm(imm8, 1));
		else if (ftype == 0u) a64_vset_s(vm, rd, (uint32_t)a64_fp_expand_imm(imm8, 0));
		else if (ftype == 3u) a64_vset_h(vm, rd, a64_f64_to_f16(a64_fp_expand_imm(imm8, 1)));
		else return a64_fault(vm, -61, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f207c00u) == 0x1e204000u) {
		uint32_t ftype = (insn >> 22) & 3u, opc = (insn >> 15) & 0x3fu;
		uint64_t df = a64_fp_read_scalar(vm, rn, ftype);
		if (opc == 0u) {
			if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u));
			else if (ftype == 3u) a64_vset_h(vm, rd, a64_vget_u16(vm, rn, 0u));
			else a64_vset_s(vm, rd, a64_vget_u32(vm, rn, 0u));
		} else if (opc == 1u) {
			if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u) & 0x7fffffffffffffffull);
			else if (ftype == 3u) a64_vset_h(vm, rd, (uint16_t)(a64_vget_u16(vm, rn, 0u) & 0x7fffu));
			else a64_vset_s(vm, rd, a64_vget_u32(vm, rn, 0u) & 0x7fffffffu);
		} else if (opc == 2u) {
			if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u) ^ (1ull << 63));
			else if (ftype == 3u) a64_vset_h(vm, rd, (uint16_t)(a64_vget_u16(vm, rn, 0u) ^ 0x8000u));
			else a64_vset_s(vm, rd, a64_vget_u32(vm, rn, 0u) ^ 0x80000000u);
		} else if (opc == 3u) {
			a64_fp_write_scalar(vm, rd, ftype, a64_f64_sqrt(df));
		} else if (opc == 4u) a64_vset_s(vm, rd, a64_f64_to_f32(df));
		else if (opc == 5u) a64_vset_d(vm, rd, df);
		else if (opc == 7u) a64_vset_h(vm, rd, a64_f64_to_f16(df));
		else if (opc >= 8u && opc <= 15u && opc != 13u) {
			int rmode = (opc == 8u || opc == 14u || opc == 15u) ? 0 : (opc == 9u) ? 1 : (opc == 10u) ? 2 : (opc == 11u) ? 3 : 4;
			a64_fp_write_scalar(vm, rd, ftype, a64_f64_rint(df, rmode));
		}
		else return a64_fault(vm, -62, vm->pc, insn);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f200c00u) == 0x1e200400u) { /* FCCMP / FCCMPE */
		uint32_t ftype = (insn >> 22) & 3u, cond = (insn >> 12) & 0xfu;
		if (a64_cond(vm->nzcv, cond)) {
			uint64_t da = a64_fp_read_scalar(vm, rn, ftype);
			uint64_t db = a64_fp_read_scalar(vm, rm, ftype);
			vm->nzcv = a64_f64_cmp_nzcv(da, db);
		} else {
			vm->nzcv = (insn & 0xfu) << 28;
		}
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f203c00u) == 0x1e202000u) {
		uint32_t ftype = (insn >> 22) & 3u;
		uint64_t da = a64_fp_read_scalar(vm, rn, ftype);
		uint64_t db = (insn & 8u) ? 0ull : a64_fp_read_scalar(vm, rm, ftype);
		vm->nzcv = a64_f64_cmp_nzcv(da, db);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f200c00u) == 0x1e200c00u) {
		uint32_t ftype = (insn >> 22) & 3u, src = a64_cond(vm->nzcv, (insn >> 12) & 0xfu) ? rn : rm;
		if (ftype == 1u) a64_vset_d(vm, rd, a64_vget_u64(vm, src, 0u));
		else if (ftype == 3u) a64_vset_h(vm, rd, a64_vget_u16(vm, src, 0u));
		else a64_vset_s(vm, rd, a64_vget_u32(vm, src, 0u));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f000000u) == 0x1f000000u) {
		uint32_t ftype = (insn >> 22) & 3u, o1 = (insn >> 21) & 1u, o0 = (insn >> 15) & 1u;
		uint32_t ra = (insn >> 10) & 31u;
		uint64_t dn = a64_fp_read_scalar(vm, rn, ftype);
		uint64_t dm = a64_fp_read_scalar(vm, rm, ftype);
		uint64_t da = a64_fp_read_scalar(vm, ra, ftype);
		if (o1) da ^= (1ull << 63);
		if (o1 ^ o0) dn ^= (1ull << 63);
		uint64_t dr = a64_f64_add_raw(da, a64_f64_mul(dn, dm), 0);
		a64_fp_write_scalar(vm, rd, ftype, dr);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x5f200c00u) == 0x1e200800u) {
		uint32_t ftype = (insn >> 22) & 3u, op = (insn >> 12) & 0xfu;
		uint64_t da = a64_fp_read_scalar(vm, rn, ftype);
		uint64_t db = a64_fp_read_scalar(vm, rm, ftype);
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
		a64_fp_write_scalar(vm, rd, ftype, dr);
		vm->pc = next_pc; return 0;
	}
	/* AdvSIMD INS (element): 01101110000imm5 0imm4 1 Rn Rd */
	if ((insn & 0xffe08400u) == 0x6e000400u) {
		uint32_t imm5 = (insn >> 16) & 0x1fu, imm4 = (insn >> 11) & 0xfu;
		if (imm5 != 0u) {
			uint32_t esz = (imm5 & 1u) ? 1u : (imm5 & 2u) ? 2u : (imm5 & 4u) ? 4u : 8u;
			uint32_t di = (esz == 1u) ? (imm5 >> 1) : (esz == 2u) ? (imm5 >> 2) : (esz == 4u) ? (imm5 >> 3) : (imm5 >> 4);
			uint32_t si = (esz == 1u) ? imm4 : (esz == 2u) ? (imm4 >> 1) : (esz == 4u) ? (imm4 >> 2) : (imm4 >> 3);
			if ((di + 1u) * esz <= 16u && (si + 1u) * esz <= 16u) {
				uint64_t val = a64_vread_elem(vm->v[rn], si * esz, esz);
				a64_vwrite_elem(vm->v[rd], di * esz, esz, val);
				vm->pc = next_pc; return 0;
			}
		}
	}
	/* AdvSIMD BSL / BIT / BIF: 0Q101110 op(1..3) 1 Rm 000111 Rn Rd */
	if ((insn & 0xbf20fc00u) == 0x2e201c00u && ((insn >> 22) & 3u) >= 1u) {
		uint32_t op = (insn >> 22) & 3u, bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) {
			uint8_t d = vm->v[rd][i], n = vm->v[rn][i], m = vm->v[rm][i];
			tmp[i] = (op == 1u) ? (uint8_t)((d & n) | ((uint8_t)~d & m))
			       : (op == 2u) ? (uint8_t)((n & m) | (d & (uint8_t)~m))
			       :              (uint8_t)((n & (uint8_t)~m) | (d & m));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	/* AdvSIMD DUP (element, vector & scalar): 0Q001110000imm5 000001 Rn Rd / 01011110000imm5 000001 Rn Rd */
	if ((insn & 0xbfe0fc00u) == 0x0e000400u || (insn & 0xffe0fc00u) == 0x5e000400u) {
		uint32_t is_sc = ((insn >> 28) & 1u), q = (insn >> 30) & 1u, imm5 = (insn >> 16) & 0x1fu;
		if (imm5 != 0u) {
			uint32_t esz = (imm5 & 1u) ? 1u : (imm5 & 2u) ? 2u : (imm5 & 4u) ? 4u : 8u;
			uint32_t idx = (esz == 1u) ? (imm5 >> 1) : (esz == 2u) ? (imm5 >> 2) : (esz == 4u) ? (imm5 >> 3) : (imm5 >> 4);
			if ((idx + 1u) * esz <= 16u) {
				uint64_t val = a64_vread_elem(vm->v[rn], idx * esz, esz);
				uint8_t tmp[16]; a64_zero(tmp, 16u);
				if (is_sc) a64_vwrite_elem(tmp, 0u, esz, val);
				else {
					uint32_t bytes = q ? 16u : 8u;
					for (uint32_t off = 0u; off < bytes; off += esz) a64_vwrite_elem(tmp, off, esz, val);
				}
				a64_copy(vm->v[rd], tmp, 16u);
				vm->pc = next_pc; return 0;
			}
		}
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
	/* AdvSIMD TBL / TBX (1..4-reg table lookup): 0Q001110000 Rm 0 len T 00 Rn Rd */
	if ((insn & 0xbfe08c00u) == 0x0e000000u) {
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint32_t limit = (((insn >> 13) & 3u) + 1u) * 16u;
		uint32_t is_tbx = (insn >> 12) & 1u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) {
			uint8_t idx = vm->v[rm][i];
			tmp[i] = (idx < limit) ? vm->v[(rn + (idx >> 4)) & 31u][idx & 15u] : (is_tbx ? vm->v[rd][i] : 0u);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	/* AdvSIMD PMULL / PMULL2 (8b->8h / 16b->8h): 0Q001110001 Rm 111000 Rn Rd */
	if ((insn & 0xbfe0fc00u) == 0x0e20e000u) {
		uint32_t part = ((insn >> 30) & 1u) ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < 8u; i++) {
			uint32_t a = vm->v[rn][part + i], b = vm->v[rm][part + i], r = 0u;
			for (uint32_t bit = 0u; bit < 8u; bit++) if ((b >> bit) & 1u) r ^= (a << bit);
			a64_st16(tmp + i * 2u, (uint16_t)r);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	/* AdvSIMD XTN / XTN2, SQXTN / SQXTN2, UQXTN / UQXTN2 */
	if ((insn & 0xbf3ffc00u) == 0x0e212800u || (insn & 0xbf3ffc00u) == 0x0e214800u || (insn & 0xbf3ffc00u) == 0x2e214800u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u;
		uint32_t is_sat = ((insn >> 14) & 1u) != 0u;
		if (size > 2u) return a64_fault(vm, -65, vm->pc, insn);
		uint32_t dsz = 1u << size, ssz = dsz * 2u, n = 8u / dsz;
		uint8_t tmp[16]; a64_copy(tmp, vm->v[rd], 16u);
		if (!q) a64_zero(tmp, 16u);
		uint32_t dst_off = q ? 8u : 0u;
		for (uint32_t i = 0u; i < n; i++) {
			uint64_t raw = a64_vread_elem(vm->v[rn], i * ssz, ssz);
			uint64_t out = raw;
			if (is_sat) {
				if (u) {
					uint64_t mx = (dsz == 1u) ? 0xffull : (dsz == 2u) ? 0xffffull : 0xffffffffull;
					out = (raw > mx) ? mx : raw;
				} else {
					int64_t sv = (ssz == 2u) ? (int64_t)(int16_t)raw : (ssz == 4u) ? (int64_t)(int32_t)raw : (int64_t)raw;
					int64_t mn = (dsz == 1u) ? -128ll : (dsz == 2u) ? -32768ll : -2147483648ll;
					int64_t mx = (dsz == 1u) ? 127ll : (dsz == 2u) ? 32767ll : 2147483647ll;
					if (sv < mn) sv = mn; else if (sv > mx) sv = mx;
					out = (uint64_t)sv;
				}
			}
			a64_vwrite_elem(tmp, dst_off + i * dsz, dsz, out);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	/* AdvSIMD SHRN / SHRN2 (shift right narrow by immediate): 0Q0011110 immh immb 100001 Rn Rd */
	if ((insn & 0xbf80fc00u) == 0x0f008400u && ((insn >> 19) & 0xfu) != 0u) {
		uint32_t q = (insn >> 30) & 1u, immh = (insn >> 19) & 0xfu, immb = (insn >> 16) & 7u;
		uint32_t dsz = (immh & 4u) ? 4u : (immh & 2u) ? 2u : (immh & 1u) ? 1u : 0u;
		if (dsz == 0u || (immh & 8u)) return a64_fault(vm, -65, vm->pc, insn);
		uint32_t ssz = dsz * 2u, shift = (dsz * 16u) - ((immh << 3) | immb), n = 8u / dsz;
		uint8_t tmp[16]; a64_copy(tmp, vm->v[rd], 16u);
		if (!q) a64_zero(tmp, 16u);
		uint32_t dst_off = q ? 8u : 0u;
		for (uint32_t i = 0u; i < n; i++) {
			uint64_t raw = a64_vread_elem(vm->v[rn], i * ssz, ssz);
			uint64_t out = (shift >= 64u) ? 0ull : (raw >> shift);
			a64_vwrite_elem(tmp, dst_off + i * dsz, dsz, out);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	/* AdvSIMD ZIP1/ZIP2/UZP1/UZP2: 0Q001110 size 0 Rm 0 op2 10 Rn Rd */
	if ((insn & 0xbf208c00u) == 0x0e000800u && ((insn >> 12) & 7u) != 0u && (((insn >> 10) & 3u) == 2u)) {
		uint32_t q = (insn >> 30) & 1u, size = (insn >> 22) & 3u, op = (insn >> 12) & 7u;
		uint32_t esz = 1u << size, bytes = q ? 16u : 8u, n = bytes / esz;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		if (op == 1u || op == 5u) { /* UZP1 / UZP2 */
			uint32_t part = (op == 5u) ? 1u : 0u;
			for (uint32_t i = 0u; i < n; i++) {
				uint32_t idx = i * 2u + part;
				uint64_t v = (idx < n) ? a64_vread_elem(vm->v[rn], idx * esz, esz) : a64_vread_elem(vm->v[rm], (idx - n) * esz, esz);
				a64_vwrite_elem(tmp, i * esz, esz, v);
			}
			a64_copy(vm->v[rd], tmp, 16u); vm->pc = next_pc; return 0;
		}
		if (op == 2u || op == 6u) { /* TRN1 / TRN2 */
			uint32_t part = (op == 6u) ? 1u : 0u;
			for (uint32_t i = 0u; i < n; i += 2u) {
				a64_vwrite_elem(tmp, i * esz, esz, a64_vread_elem(vm->v[rn], (i + part) * esz, esz));
				a64_vwrite_elem(tmp, (i + 1u) * esz, esz, a64_vread_elem(vm->v[rm], (i + part) * esz, esz));
			}
			a64_copy(vm->v[rd], tmp, 16u); vm->pc = next_pc; return 0;
		}
		if (op == 3u || op == 7u) { /* ZIP1 / ZIP2 */
			uint32_t base_i = (op == 7u) ? (n / 2u) : 0u;
			for (uint32_t i = 0u; i < n / 2u; i++) {
				a64_vwrite_elem(tmp, (i * 2u) * esz, esz, a64_vread_elem(vm->v[rn], (base_i + i) * esz, esz));
				a64_vwrite_elem(tmp, (i * 2u + 1u) * esz, esz, a64_vread_elem(vm->v[rm], (base_i + i) * esz, esz));
			}
			a64_copy(vm->v[rd], tmp, 16u); vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9ff80000u) == 0x0f000000u) {
		uint32_t q = (insn >> 30) & 1u, op = (insn >> 29) & 1u;
		uint32_t imm8 = (((insn >> 16) & 7u) << 5) | ((insn >> 5) & 0x1fu);
		uint32_t cmode = (insn >> 12) & 0xfu, bytes = q ? 16u : 8u;
		if (op == 1u && cmode == 0xeu) {
			a64_zero(vm->v[rd], 16u);
			uint64_t m64 = 0ull;
			for (uint32_t i = 0u; i < 8u; i++) if ((imm8 >> i) & 1u) m64 |= 0xffull << (i * 8u);
			for (uint32_t i = 0u; i < bytes; i += 8u) a64_st64(vm->v[rd] + i, m64);
		} else if (op == 0u && cmode == 0xeu) {
			a64_zero(vm->v[rd], 16u);
			for (uint32_t i = 0u; i < bytes; i++) vm->v[rd][i] = (uint8_t)imm8;
		} else if ((cmode & 0x9u) == 0x0u) { /* MOVI / MVNI 32-bit shifted */
			uint32_t v32 = imm8 << (((cmode >> 1) & 3u) * 8u);
			if (op) v32 = ~v32;
			a64_zero(vm->v[rd], 16u);
			for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(vm->v[rd] + i, v32);
		} else if ((cmode & 0x9u) == 0x1u) { /* ORR / BIC 32-bit shifted */
			uint32_t v32 = imm8 << (((cmode >> 1) & 3u) * 8u);
			for (uint32_t i = 0u; i < bytes; i += 4u) {
				uint32_t cur = a64_ld32(vm->v[rd] + i);
				a64_st32(vm->v[rd] + i, op ? (cur & ~v32) : (cur | v32));
			}
			if (!q) a64_zero(vm->v[rd] + 8u, 8u);
		} else if ((cmode & 0xdu) == 0x8u) { /* MOVI / MVNI 16-bit shifted */
			uint16_t v16 = (uint16_t)(imm8 << (((cmode >> 1) & 1u) * 8u));
			if (op) v16 = (uint16_t)~v16;
			a64_zero(vm->v[rd], 16u);
			for (uint32_t i = 0u; i < bytes; i += 2u) a64_st16(vm->v[rd] + i, v16);
		} else if ((cmode & 0xdu) == 0x9u) { /* ORR / BIC 16-bit shifted */
			uint16_t v16 = (uint16_t)(imm8 << (((cmode >> 1) & 1u) * 8u));
			for (uint32_t i = 0u; i < bytes; i += 2u) {
				uint16_t cur = a64_ld16(vm->v[rd] + i);
				a64_st16(vm->v[rd] + i, (uint16_t)(op ? (cur & (uint16_t)~v16) : (cur | v16)));
			}
			if (!q) a64_zero(vm->v[rd] + 8u, 8u);
		} else if ((cmode & 0xeu) == 0xcu) { /* MOVI / MVNI 32-bit MSL ones */
			uint32_t sh = (cmode & 1u) ? 16u : 8u;
			uint32_t v32 = (imm8 << sh) | ((1u << sh) - 1u);
			if (op) v32 = ~v32;
			a64_zero(vm->v[rd], 16u);
			for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(vm->v[rd] + i, v32);
		} else if (cmode == 0xeu && op == 1u && q == 1u) { /* MOVI 2D #imm64 */
			uint64_t v64 = 0ull;
			for (uint32_t b = 0u; b < 8u; b++) if ((imm8 >> b) & 1u) v64 |= (0xffull << (b * 8u));
			a64_st64(vm->v[rd] + 0u, v64);
			a64_st64(vm->v[rd] + 8u, v64);
		} else if (cmode == 0xfu && op == 0u) { /* FMOV vector 2S/4S #imm */
			uint32_t s = (imm8 >> 7) & 1u, b6 = (imm8 >> 6) & 1u;
			uint32_t exp = ((!b6) << 7) | (b6 ? 0x7cu : 0x00u) | ((imm8 >> 4) & 3u);
			uint32_t f32 = (s << 31) | (exp << 23) | ((imm8 & 0xfu) << 19);
			a64_zero(vm->v[rd], 16u);
			for (uint32_t i = 0u; i < bytes; i += 4u) a64_st32(vm->v[rd] + i, f32);
		} else if (cmode == 0xfu && op == 1u && q == 1u) { /* FMOV vector 2D #imm */
			uint64_t s = (uint64_t)((imm8 >> 7) & 1u), b6 = (uint64_t)((imm8 >> 6) & 1u);
			uint64_t exp = ((!b6) << 10) | (b6 ? 0x3fcu : 0x000u) | (uint64_t)((imm8 >> 4) & 3u);
			uint64_t f64 = (s << 63) | (exp << 52) | ((uint64_t)(imm8 & 0xfu) << 48);
			a64_st64(vm->v[rd] + 0u, f64);
			a64_st64(vm->v[rd] + 8u, f64);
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
	if ((insn & 0xbffffc00u) == 0x0e205800u) { /* AdvSIMD CNT 8B/16B */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) tmp[i] = a64_popcnt8(vm->v[rn][i]);
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbffffc00u) == 0x2e205800u) { /* AdvSIMD NOT / MVN 8B/16B */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) tmp[i] = (uint8_t)~vm->v[rn][i];
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf3ffc00u) == 0x0e200800u || (insn & 0xbf3ffc00u) == 0x2e200800u || (insn & 0xbf3ffc00u) == 0x0e201800u) {
		/* REV64 / REV32 / REV16 (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint32_t size = (insn >> 22) & 3u, esz = 1u << size;
		uint32_t span = ((insn & 0x00001000u) != 0u) ? 2u : (((insn >> 29) & 1u) ? 4u : 8u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += span) {
			uint32_t ne = span / esz;
			for (uint32_t j = 0u; j < ne; j++) {
				a64_vwrite_elem(tmp, off + j * esz, esz, a64_vread_elem(vm->v[rn], off + (ne - 1u - j) * esz, esz));
			}
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf3ffc00u) == 0x0e31b800u && ((insn >> 22) & 3u) < 3u) {
		/* AdvSIMD ADDV (B/H/S) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint32_t esz = 1u << ((insn >> 22) & 3u);
		uint64_t sum = 0ull;
		for (uint32_t off = 0u; off < bytes; off += esz) sum += a64_vread_elem(vm->v[rn], off, esz);
		a64_zero(vm->v[rd], 16u);
		a64_vwrite_elem(vm->v[rd], 0u, esz, sum);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f3efc00u) == 0x0e30a800u && ((insn >> 22) & 3u) < 3u) {
		/* AdvSIMD SMAXV / SMINV / UMAXV / UMINV (B/H/S) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint32_t esz = 1u << ((insn >> 22) & 3u);
		int is_uns = ((insn >> 29) & 1u) != 0u, is_min = ((insn >> 16) & 1u) != 0u;
		uint64_t acc = a64_vread_elem(vm->v[rn], 0u, esz);
		for (uint32_t off = esz; off < bytes; off += esz) {
			uint64_t v = a64_vread_elem(vm->v[rn], off, esz);
			if (is_uns) { if (is_min ? (v < acc) : (v > acc)) acc = v; }
			else {
				int64_t sa = (int64_t)a64_sext(acc, esz * 8u), sb = (int64_t)a64_sext(v, esz * 8u);
				if (is_min ? (sb < sa) : (sb > sa)) acc = v;
			}
		}
		a64_zero(vm->v[rd], 16u);
		a64_vwrite_elem(vm->v[rd], 0u, esz, acc);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20fc00u) == 0x0e208c00u) { /* AdvSIMD CMTST (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t a = a64_vread_elem(vm->v[rn], off, esz), b = a64_vread_elem(vm->v[rm], off, esz);
			a64_vwrite_elem(tmp, off, esz, ((a & b) != 0ull) ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20f400u) == 0x0e203400u) { /* AdvSIMD CMGT/CMGE (signed) & CMHI/CMHS (unsigned) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		int is_uns = ((insn >> 29) & 1u) != 0u, is_eq = ((insn >> 11) & 1u) != 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t ua = a64_vread_elem(vm->v[rn], off, esz), ub = a64_vread_elem(vm->v[rm], off, esz);
			int res = 0;
			if (is_uns) res = is_eq ? (ua >= ub) : (ua > ub);
			else {
				int64_t sa = (esz == 1u) ? (int64_t)(signed char)ua : (esz == 2u) ? (int64_t)(int16_t)ua : (esz == 4u) ? (int64_t)(int32_t)ua : (int64_t)ua;
				int64_t sb = (esz == 1u) ? (int64_t)(signed char)ub : (esz == 2u) ? (int64_t)(int16_t)ub : (esz == 4u) ? (int64_t)(int32_t)ub : (int64_t)ub;
				res = is_eq ? (sa >= sb) : (sa > sb);
			}
			a64_vwrite_elem(tmp, off, esz, res ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xfffffc00u) == 0x5ef1b800u) {
		a64_vset_d(vm, rd, a64_vget_u64(vm, rn, 0u) + a64_vget_u64(vm, rn, 1u));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf3ffc00u) == 0x0e209800u) { /* AdvSIMD CMEQ #0 */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			a64_vwrite_elem(tmp, off, esz, (a64_vread_elem(vm->v[rn], off, esz) == 0ull) ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20fc00u) == 0x2e208c00u) {
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			a64_vwrite_elem(tmp, off, esz, (a64_vread_elem(vm->v[rn], off, esz) == a64_vread_elem(vm->v[rm], off, esz)) ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20fc00u) == 0x0e209c00u) { /* AdvSIMD MUL (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			a64_vwrite_elem(tmp, off, esz, a64_vread_elem(vm->v[rn], off, esz) * a64_vread_elem(vm->v[rm], off, esz));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e209400u) { /* AdvSIMD MLA / MLS (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		int is_sub = ((insn >> 29) & 1u) != 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t p = a64_vread_elem(vm->v[rn], off, esz) * a64_vread_elem(vm->v[rm], off, esz);
			uint64_t acc = a64_vread_elem(vm->v[rd], off, esz);
			a64_vwrite_elem(tmp, off, esz, is_sub ? (acc - p) : (acc + p));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xaf807400u) == 0x0f801000u && (((insn >> 12) & 0xfu) == 1u || ((insn >> 12) & 0xfu) == 5u || ((insn >> 12) & 0xfu) == 9u)) {
		/* AdvSIMD scalar & vector FMLA / FMLS / FMUL (by element, S/D) */
		uint32_t q = (insn >> 30) & 1u, is_scalar = (insn >> 28) & 1u;
		if (!(is_scalar && !q)) {
			uint32_t sz = (insn >> 22) & 1u, lbit = (insn >> 21) & 1u, hbit = (insn >> 11) & 1u;
			uint32_t op4 = (insn >> 12) & 0xfu, esz = sz ? 8u : 4u;
			uint32_t idx = sz ? hbit : ((hbit << 1) | lbit);
			uint64_t de = (esz == 8u) ? a64_ld64(vm->v[rm] + idx * 8u) : a64_f32_to_f64(a64_ld32(vm->v[rm] + idx * 4u));
			uint32_t bytes = is_scalar ? esz : (q ? 16u : 8u);
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) {
				uint64_t dn = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
				uint64_t prod = a64_f64_mul(dn, de);
				uint64_t dr;
				if (op4 == 9u) dr = prod;
				else {
					uint64_t da = (esz == 8u) ? a64_ld64(vm->v[rd] + off) : a64_f32_to_f64(a64_ld32(vm->v[rd] + off));
					dr = a64_f64_add_raw(da, prod, op4 == 5u);
				}
				if (esz == 8u) a64_st64(tmp + off, dr); else a64_st32(tmp + off, a64_f64_to_f32(dr));
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xbf20fc00u) == 0x0e20cc00u) { /* AdvSIMD FMLA / FMLS (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint32_t is_sub = ((insn >> 23) & 1u), szbit = ((insn >> 22) & 1u);
		uint32_t esz = szbit ? 8u : 4u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t da = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint64_t db = (esz == 8u) ? a64_ld64(vm->v[rm] + off) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off));
			uint64_t dc = (esz == 8u) ? a64_ld64(vm->v[rd] + off) : a64_f32_to_f64(a64_ld32(vm->v[rd] + off));
			uint64_t dr = a64_f64_add_raw(dc, a64_f64_mul(da, db), is_sub);
			if (esz == 8u) a64_st64(tmp + off, dr); else a64_st32(tmp + off, a64_f64_to_f32(dr));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e20e400u) { /* AdvSIMD FCMEQ / FCMGE / FCMGT (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint32_t op_u = (insn >> 29) & 1u, op_b23 = (insn >> 23) & 1u, szbit = (insn >> 22) & 1u;
		uint32_t esz = szbit ? 8u : 4u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t da = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint64_t db = (esz == 8u) ? a64_ld64(vm->v[rm] + off) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off));
			uint32_t fl = a64_f64_cmp_nzcv(da, db);
			int res = 0;
			if (!op_u && !op_b23) res = (fl & A64_NZCV_Z) != 0u;       /* EQ */
			else if (op_u && !op_b23) res = a64_cond(fl, 10u);         /* GE */
			else if (op_u && op_b23) res = a64_cond(fl, 12u);          /* GT */
			a64_vwrite_elem(tmp, off, esz, res ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbfa0fc00u) == 0x2e20d400u) { /* AdvSIMD FADDP (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = ((insn >> 22) & 1u) ? 8u : 4u;
		uint32_t half = bytes / 2u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < half; off += esz) {
			uint64_t a0 = (esz == 8u) ? a64_ld64(vm->v[rn] + off * 2u) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off * 2u));
			uint64_t a1 = (esz == 8u) ? a64_ld64(vm->v[rn] + off * 2u + esz) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off * 2u + esz));
			uint64_t b0 = (esz == 8u) ? a64_ld64(vm->v[rm] + off * 2u) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off * 2u));
			uint64_t b1 = (esz == 8u) ? a64_ld64(vm->v[rm] + off * 2u + esz) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off * 2u + esz));
			uint64_t r0 = a64_f64_add_raw(a0, a1, 0), r1 = a64_f64_add_raw(b0, b1, 0);
			if (esz == 8u) { a64_st64(tmp + off, r0); a64_st64(tmp + half + off, r1); }
			else { a64_st32(tmp + off, a64_f64_to_f32(r0)); a64_st32(tmp + half + off, a64_f64_to_f32(r1)); }
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20fc00u) == 0x0e20bc00u) { /* AdvSIMD ADDP (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		uint32_t half = bytes / 2u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < half; off += esz) {
			a64_vwrite_elem(tmp, off, esz, a64_vread_elem(vm->v[rn], off * 2u, esz) + a64_vread_elem(vm->v[rn], off * 2u + esz, esz));
			a64_vwrite_elem(tmp, half + off, esz, a64_vread_elem(vm->v[rm], off * 2u, esz) + a64_vread_elem(vm->v[rm], off * 2u + esz, esz));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20f400u) == 0x0e206400u) { /* AdvSIMD SMAX/SMIN/UMAX/UMIN */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, u = (insn >> 29) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), is_min = (insn >> 11) & 1u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t a = a64_vread_elem(vm->v[rn], off, esz), b = a64_vread_elem(vm->v[rm], off, esz), r;
			if (u) r = is_min ? ((a < b) ? a : b) : ((a > b) ? a : b);
			else {
				int64_t sa = (int64_t)a64_sext(a, esz * 8u), sb = (int64_t)a64_sext(b, esz * 8u);
				r = (uint64_t)(is_min ? ((sa < sb) ? sa : sb) : ((sa > sb) ? sa : sb));
			}
			a64_vwrite_elem(tmp, off, esz, r);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e20c000u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD SMULL / UMULL / SMULL2 / UMULL2 */
		uint32_t hi = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, size = (insn >> 22) & 3u;
		uint32_t esz = 1u << size, dsz = esz * 2u, cnt = 16u / dsz, off0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < cnt; i++) {
			uint64_t a = a64_vread_elem(vm->v[rn], off0 + i * esz, esz);
			uint64_t b = a64_vread_elem(vm->v[rm], off0 + i * esz, esz);
			uint64_t p = is_uns ? (a * b) : (uint64_t)((int64_t)a64_sext(a, esz * 8u) * (int64_t)a64_sext(b, esz * 8u));
			a64_vwrite_elem(tmp, i * dsz, dsz, p);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f80fc00u) == 0x0f00a400u) { /* AdvSIMD SSHLL / USHLL (and SXTL / UXTL #0) */
		uint32_t hi = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u;
		uint32_t immh = (insn >> 19) & 0xfu, immb = (insn >> 16) & 7u;
		if (immh != 0u && immh < 8u) {
			uint32_t esz = (immh >= 4u) ? 4u : (immh >= 2u) ? 2u : 1u, dsz = esz * 2u;
			uint32_t sh_amt = ((immh << 3) | immb) - esz * 8u;
			uint32_t cnt = 16u / dsz, off0 = hi ? 8u : 0u;
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t i = 0u; i < cnt; i++) {
				uint64_t v = a64_vread_elem(vm->v[rn], off0 + i * esz, esz);
				uint64_t ext = is_uns ? v : a64_sext(v, esz * 8u);
				a64_vwrite_elem(tmp, i * dsz, dsz, ext << sh_amt);
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xbf3ffc00u) == 0x2e213800u) { /* AdvSIMD SHLL / SHLL2 (by element size) */
		uint32_t hi = (insn >> 30) & 1u, sz = (insn >> 22) & 3u;
		if (sz < 3u) {
			uint32_t esz = 1u << sz, dsz = esz * 2u, cnt = 16u / dsz, off0 = hi ? 8u : 0u;
			uint32_t sh_amt = esz * 8u;
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t i = 0u; i < cnt; i++) {
				uint64_t v = a64_vread_elem(vm->v[rn], off0 + i * esz, esz);
				a64_vwrite_elem(tmp, i * dsz, dsz, v << sh_amt);
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9f20dc00u) == 0x0e200c00u && ((insn >> 10) & 3u) == 3u) { /* AdvSIMD SQADD / UQADD / SQSUB / UQSUB */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_uns = (insn >> 29) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), is_sub = (insn >> 13) & 1u;
		uint32_t bits = esz * 8u;
		uint64_t umax = (bits == 64u) ? ~0ull : ((1ull << bits) - 1ull);
		int64_t smax = (bits == 64u) ? (int64_t)0x7fffffffffffffffull : (int64_t)((1ull << (bits - 1u)) - 1ull);
		int64_t smin = -smax - 1;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t ua = a64_vread_elem(vm->v[rn], off, esz), ub = a64_vread_elem(vm->v[rm], off, esz), out;
			if (is_uns) {
				if (is_sub) out = (ua < ub) ? 0ull : (ua - ub);
				else out = (ua > umax - ub) ? umax : (ua + ub);
			} else {
				int64_t sa = (int64_t)a64_sext(ua, bits), sb = (int64_t)a64_sext(ub, bits);
				if (is_sub) {
					if (sb < 0 && sa > smax + sb) out = (uint64_t)smax;
					else if (sb > 0 && sa < smin + sb) out = (uint64_t)smin;
					else out = (uint64_t)(sa - sb);
				} else {
					if (sb > 0 && sa > smax - sb) out = (uint64_t)smax;
					else if (sb < 0 && sa < smin - sb) out = (uint64_t)smin;
					else out = (uint64_t)(sa + sb);
				}
			}
			a64_vwrite_elem(tmp, off, esz, out);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f3ffc00u) == 0x0e20b800u) { /* AdvSIMD ABS / NEG (vector integer) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_neg = (insn >> 29) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), bits = esz * 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t u = a64_vread_elem(vm->v[rn], off, esz);
			int64_t s = (int64_t)a64_sext(u, bits);
			uint64_t r = is_neg ? (0ull - u) : ((s < 0) ? (0ull - u) : u);
			a64_vwrite_elem(tmp, off, esz, r);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9fbefc00u) == 0x0ea0f800u) { /* AdvSIMD FABS / FNEG / FSQRT (vector FP) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_u = (insn >> 29) & 1u;
		uint32_t esz = ((insn >> 22) & 1u) ? 8u : 4u, is_sqrt = (insn >> 16) & 1u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			if (is_sqrt) {
				uint64_t d = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
				uint64_t r = a64_f64_sqrt(d);
				if (esz == 8u) a64_st64(tmp + off, r); else a64_st32(tmp + off, a64_f64_to_f32(r));
			} else if (esz == 8u) {
				uint64_t d = a64_ld64(vm->v[rn] + off);
				a64_st64(tmp + off, is_u ? (d ^ (1ull << 63)) : (d & 0x7fffffffffffffffull));
			} else {
				uint32_t f = a64_ld32(vm->v[rn] + off);
				a64_st32(tmp + off, is_u ? (f ^ 0x80000000u) : (f & 0x7fffffffu));
			}
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9fbffc00u) == 0x0e21d800u) { /* AdvSIMD SCVTF / UCVTF (vector) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_uns = (insn >> 29) & 1u;
		uint32_t esz = ((insn >> 22) & 1u) ? 8u : 4u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t v = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : (uint64_t)a64_ld32(vm->v[rn] + off);
			uint64_t dr;
			if (is_uns) dr = a64_u64_to_f64(v);
			else dr = a64_i64_to_f64((esz == 8u) ? (int64_t)v : (int64_t)(int32_t)(uint32_t)v);
			if (esz == 8u) a64_st64(tmp + off, dr); else a64_st32(tmp + off, a64_f64_to_f32(dr));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9fbfcc00u) == 0x0ea0c800u) { /* AdvSIMD FCMEQ/FCMGT/FCMGE/FCMLT/FCMLE #0.0 */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_u = (insn >> 29) & 1u;
		uint32_t esz = ((insn >> 22) & 1u) ? 8u : 4u, op2 = (insn >> 12) & 3u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t da = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint32_t fl = a64_f64_cmp_nzcv(da, 0ull);
			int res = 0;
			if (!is_u && op2 == 0u) res = a64_cond(fl, 12u);       /* GT */
			else if (is_u && op2 == 0u) res = a64_cond(fl, 10u);   /* GE */
			else if (!is_u && op2 == 1u) res = (fl & A64_NZCV_Z) != 0u; /* EQ */
			else if (is_u && op2 == 1u) res = a64_cond(fl, 13u);   /* LE */
			else if (!is_u && op2 == 2u) res = a64_cond(fl, 11u);  /* LT */
			a64_vwrite_elem(tmp, off, esz, res ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffffcc00u) == 0x4e284800u) { /* ARMv8 Crypto AESE / AESD / AESMC / AESIMC */
		a64_aes_op(vm->v[rd], vm->v[rn], (insn >> 12) & 3u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0x5e004000u) { /* SHA256H */
		a64_sha256_hash(vm->v[rd], vm->v[rn], vm->v[rm], 1);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0x5e005000u) { /* SHA256H2 */
		a64_sha256_hash(vm->v[rd], vm->v[rn], vm->v[rm], 0);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xfffffc00u) == 0x5e282800u) { /* SHA256SU0 */
		a64_sha256_su0(vm->v[rd], vm->v[rn]);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0x5e006000u) { /* SHA256SU1 */
		a64_sha256_su1(vm->v[rd], vm->v[rn], vm->v[rm]);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0cc00u) == 0x5e000000u && ((insn >> 10) & 3u) == 0u) { /* SHA1C/P/M/SU0 */
		uint32_t op = (insn >> 12) & 3u;
		uint32_t xd[4], xn[4], xm[4];
		for (uint32_t i = 0u; i < 4u; i++) {
			xd[i] = a64_ld32(vm->v[rd] + i * 4u);
			xn[i] = a64_ld32(vm->v[rn] + i * 4u);
			xm[i] = a64_ld32(vm->v[rm] + i * 4u);
		}
		if (op == 3u) { /* SHA1SU0 */
			uint32_t r0 = xd[2] ^ xd[0] ^ xm[0], r1 = xd[3] ^ xd[1] ^ xm[1];
			uint32_t r2 = xn[0] ^ xd[2] ^ xm[2], r3 = xn[1] ^ xd[3] ^ xm[3];
			a64_st32(vm->v[rd], r0); a64_st32(vm->v[rd] + 4u, r1);
			a64_st32(vm->v[rd] + 8u, r2); a64_st32(vm->v[rd] + 12u, r3);
		} else {
			uint32_t y = xn[0];
			for (uint32_t e = 0u; e < 4u; e++) {
				uint32_t t = (op == 0u) ? ((xd[1] & xd[2]) | (~xd[1] & xd[3]))
				           : (op == 1u) ? (xd[1] ^ xd[2] ^ xd[3])
				                        : ((xd[1] & xd[2]) | (xd[1] & xd[3]) | (xd[2] & xd[3]));
				uint32_t ny = y + ((xd[0] << 5) | (xd[0] >> 27)) + t + xm[e];
				uint32_t oy = xd[3];
				xd[3] = xd[2]; xd[2] = (xd[1] << 30) | (xd[1] >> 2); xd[1] = xd[0]; xd[0] = ny; y = oy;
			}
			for (uint32_t i = 0u; i < 4u; i++) a64_st32(vm->v[rd] + i * 4u, xd[i]);
		}
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xfffffc00u) == 0x5e280800u) { /* SHA1H */
		uint32_t x = a64_ld32(vm->v[rn]);
		a64_vset_s(vm, rd, (x << 30) | (x >> 2));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xfffffc00u) == 0x5e281800u) { /* SHA1SU1 */
		uint32_t t0 = a64_ld32(vm->v[rd]) ^ a64_ld32(vm->v[rn] + 4u);
		uint32_t t1 = a64_ld32(vm->v[rd] + 4u) ^ a64_ld32(vm->v[rn] + 8u);
		uint32_t t2 = a64_ld32(vm->v[rd] + 8u) ^ a64_ld32(vm->v[rn] + 12u);
		uint32_t t3 = a64_ld32(vm->v[rd] + 12u);
		uint32_t r0 = (t0 << 1) | (t0 >> 31);
		uint32_t r1 = (t1 << 1) | (t1 >> 31);
		uint32_t r2 = (t2 << 1) | (t2 >> 31);
		uint32_t s3 = t3 ^ r0;
		uint32_t r3 = (s3 << 1) | (s3 >> 31);
		a64_st32(vm->v[rd], r0); a64_st32(vm->v[rd] + 4u, r1);
		a64_st32(vm->v[rd] + 8u, r2); a64_st32(vm->v[rd] + 12u, r3);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf60dc00u) == 0x0e401400u) { /* ARMv8.2 FP16 vector FADD/FSUB/FMAX/FMIN (.4h/.8h) */
		uint32_t q = (insn >> 30) & 1u, is_sub_or_min = (insn >> 23) & 1u, is_mm = (insn >> 13) & 1u;
		uint32_t bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += 2u) {
			uint64_t da = a64_f16_to_f64(a64_ld16(vm->v[rn] + off));
			uint64_t db = a64_f16_to_f64(a64_ld16(vm->v[rm] + off));
			uint64_t dr = is_mm ? a64_f64_minmax(da, db, !is_sub_or_min, 0) : a64_f64_add_raw(da, db, (int)is_sub_or_min);
			a64_st16(tmp + off, a64_f64_to_f16(dr));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbfe0dc00u) == 0x2e401c00u) { /* ARMv8.2 FP16 vector FMUL/FDIV (.4h/.8h) */
		uint32_t q = (insn >> 30) & 1u, is_div = (insn >> 13) & 1u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += 2u) {
			uint64_t da = a64_f16_to_f64(a64_ld16(vm->v[rn] + off));
			uint64_t db = a64_f16_to_f64(a64_ld16(vm->v[rm] + off));
			uint64_t dr = is_div ? a64_f64_div(da, db) : a64_f64_mul(da, db);
			a64_st16(tmp + off, a64_f64_to_f16(dr));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e20b400u) { /* AdvSIMD SQDMULH / SQRDMULH (.4h/.8h/.2s/.4s) */
		uint32_t q = (insn >> 30) & 1u, is_r = (insn >> 29) & 1u, size = (insn >> 22) & 3u;
		if (size == 1u || size == 2u) {
			uint32_t esz = 1u << size, bytes = q ? 16u : 8u;
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) {
				int64_t a = (esz == 2u) ? (int64_t)(int16_t)a64_ld16(vm->v[rn] + off) : (int64_t)(int32_t)a64_ld32(vm->v[rn] + off);
				int64_t b = (esz == 2u) ? (int64_t)(int16_t)a64_ld16(vm->v[rm] + off) : (int64_t)(int32_t)a64_ld32(vm->v[rm] + off);
				int64_t p = a * b * 2ll;
				if (is_r) p += (esz == 2u) ? (1ll << 15) : (1ll << 31);
				int64_t r = (esz == 2u) ? (p >> 16) : (p >> 32);
				int64_t hi = (esz == 2u) ? 32767ll : 2147483647ll;
				int64_t lo = (esz == 2u) ? -32768ll : -2147483648ll;
				if (r > hi) r = hi; else if (r < lo) r = lo;
				a64_vwrite_elem(tmp, off, esz, (uint64_t)r);
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xbf20f400u) == 0x2e008400u) { /* ARMv8.1 SQRDMLAH / SQRDMLSH (.4h/.8h/.2s/.4s) */
		uint32_t q = (insn >> 30) & 1u, is_sub = (insn >> 11) & 1u, size = (insn >> 22) & 3u;
		if (size == 1u || size == 2u) {
			uint32_t esz = 1u << size, bytes = q ? 16u : 8u;
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) {
				int64_t d = (esz == 2u) ? (int64_t)(int16_t)a64_ld16(vm->v[rd] + off) : (int64_t)(int32_t)a64_ld32(vm->v[rd] + off);
				int64_t a = (esz == 2u) ? (int64_t)(int16_t)a64_ld16(vm->v[rn] + off) : (int64_t)(int32_t)a64_ld32(vm->v[rn] + off);
				int64_t b = (esz == 2u) ? (int64_t)(int16_t)a64_ld16(vm->v[rm] + off) : (int64_t)(int32_t)a64_ld32(vm->v[rm] + off);
				int64_t sh = (esz == 2u) ? 16 : 32;
				int64_t acc = (d << sh) + (is_sub ? -2ll * a * b : 2ll * a * b) + (1ll << (sh - 1));
				int64_t r = acc >> sh;
				int64_t hi = (esz == 2u) ? 32767ll : 2147483647ll;
				int64_t lo = (esz == 2u) ? -32768ll : -2147483648ll;
				if (r > hi) r = hi; else if (r < lo) r = lo;
				a64_vwrite_elem(tmp, off, esz, (uint64_t)r);
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9fe0fc00u) == 0x0e809400u) { /* ARMv8.2 SDOT / UDOT (vector) */
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, lanes = q ? 4u : 2u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < lanes; i++) {
			int32_t acc = (int32_t)a64_ld32(vm->v[rd] + i * 4u);
			for (uint32_t k = 0u; k < 4u; k++) {
				int32_t a = u ? (int32_t)vm->v[rn][i * 4u + k] : (int32_t)(signed char)vm->v[rn][i * 4u + k];
				int32_t b = u ? (int32_t)vm->v[rm][i * 4u + k] : (int32_t)(signed char)vm->v[rm][i * 4u + k];
				acc += a * b;
			}
			a64_st32(tmp + i * 4u, (uint32_t)acc);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9fc0f400u) == 0x0f80e000u) { /* ARMv8.2 SDOT / UDOT (by element) */
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, lanes = q ? 4u : 2u;
		uint32_t idx = (((insn >> 11) & 1u) << 1) | ((insn >> 21) & 1u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < lanes; i++) {
			int32_t acc = (int32_t)a64_ld32(vm->v[rd] + i * 4u);
			for (uint32_t k = 0u; k < 4u; k++) {
				int32_t a = u ? (int32_t)vm->v[rn][i * 4u + k] : (int32_t)(signed char)vm->v[rn][i * 4u + k];
				int32_t b = u ? (int32_t)vm->v[rm][idx * 4u + k] : (int32_t)(signed char)vm->v[rm][idx * 4u + k];
				acc += a * b;
			}
			a64_st32(tmp + i * 4u, (uint32_t)acc);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbfbffc00u) == 0x0e217800u && (((insn >> 22) & 1u) == 0u)) { /* AdvSIMD FCVTL / FCVTL2 (4h -> 4s) */
		uint32_t hi = (insn >> 30) & 1u, off0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < 4u; i++) {
			uint16_t hv = a64_ld16(vm->v[rn] + off0 + i * 2u);
			a64_st32(tmp + i * 4u, a64_f64_to_f32(a64_f16_to_f64(hv)));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbffffc00u) == 0x0e617800u) { /* AdvSIMD FCVTL / FCVTL2 (2s -> 2d) */
		uint32_t hi = (insn >> 30) & 1u, off0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < 2u; i++) {
			uint32_t fv = a64_ld32(vm->v[rn] + off0 + i * 4u);
			a64_st64(tmp + i * 8u, a64_f32_to_f64(fv));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbfbffc00u) == 0x0e216800u && (((insn >> 22) & 1u) == 0u)) { /* AdvSIMD FCVTN / FCVTN2 (4s -> 4h) */
		uint32_t hi = (insn >> 30) & 1u, dst0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_copy(tmp, vm->v[rd], 16u);
		if (!hi) a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < 4u; i++) {
			uint32_t fv = a64_ld32(vm->v[rn] + i * 4u);
			a64_st16(tmp + dst0 + i * 2u, a64_f64_to_f16(a64_f32_to_f64(fv)));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbffffc00u) == 0x0e616800u) { /* AdvSIMD FCVTN / FCVTN2 (2d -> 2s) */
		uint32_t hi = (insn >> 30) & 1u, dst0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_copy(tmp, vm->v[rd], 16u);
		if (!hi) a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < 2u; i++) {
			uint64_t dv = a64_ld64(vm->v[rn] + i * 8u);
			a64_st32(tmp + dst0 + i * 4u, a64_f64_to_f32(dv));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbffffc00u) == 0x2e605800u) { /* AdvSIMD RBIT 8B/16B */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < bytes; i++) {
			uint8_t x = vm->v[rn][i], r = 0u;
			for (int b = 0; b < 8; b++) r = (uint8_t)((r << 1) | ((x >> b) & 1u));
			tmp[i] = r;
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf3ffc00u) == 0x2e204800u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD CLZ (B/H/S) */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u);
		uint32_t bits = esz * 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t v = a64_vread_elem(vm->v[rn], off, esz);
			uint64_t lz = (v == 0ull) ? (uint64_t)bits : (a64_fp_clz64(v) - (64u - bits));
			a64_vwrite_elem(tmp, off, esz, lz);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20ec00u) == 0x0e200400u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD SHADD / UHADD / SRHADD / URHADD */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_uns = (insn >> 29) & 1u;
		uint32_t is_rnd = (insn >> 12) & 1u, esz = 1u << ((insn >> 22) & 3u), bits = esz * 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t a = a64_vread_elem(vm->v[rn], off, esz), b = a64_vread_elem(vm->v[rm], off, esz);
			uint64_t sum = is_uns ? (a + b + is_rnd) : (uint64_t)((int64_t)a64_sext(a, bits) + (int64_t)a64_sext(b, bits) + (int64_t)is_rnd);
			uint64_t out = is_uns ? (sum >> 1) : (uint64_t)((int64_t)sum >> 1);
			a64_vwrite_elem(tmp, off, esz, out);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xff3fcc00u) == 0x6e30c800u && (((insn >> 22) & 1u) == 0u)) { /* AdvSIMD FMAXV / FMINV / FMAXNMV / FMINNMV (4S) */
		int is_min = ((insn >> 23) & 1u) != 0u, is_nm = (((insn >> 12) & 3u) == 0u);
		uint64_t acc = a64_f32_to_f64(a64_ld32(vm->v[rn]));
		for (uint32_t i = 1u; i < 4u; i++) {
			uint64_t v = a64_f32_to_f64(a64_ld32(vm->v[rn] + i * 4u));
			acc = a64_f64_minmax(acc, v, !is_min, is_nm);
		}
		a64_vset_s(vm, rd, a64_f64_to_f32(acc));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x8fbffc00u) == 0x0ea1d800u) { /* Scalar & Vector FRECPE / FRSQRTE (S/D) */
		uint32_t is_sc = (insn >> 28) & 1u, q = (insn >> 30) & 1u;
		uint32_t is_rsq = (insn >> 29) & 1u, is_d = (insn >> 22) & 1u;
		uint32_t esz = is_d ? 8u : 4u, bytes = is_sc ? esz : (q ? 16u : 8u);
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t d = is_d ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint64_t one = 0x3ff0000000000000ull;
			uint64_t r = is_rsq ? a64_f64_div(one, a64_f64_sqrt(d)) : a64_f64_div(one, d);
			if (is_d) a64_st64(tmp + off, r); else a64_st32(tmp + off, a64_f64_to_f32(r));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xaf20fc00u) == 0x0e20fc00u) { /* Scalar & Vector FRECPS / FRSQRTS (S/D) */
		uint32_t is_sc = (insn >> 28) & 1u, q = (insn >> 30) & 1u;
		uint32_t is_rsq = (insn >> 23) & 1u, is_d = (insn >> 22) & 1u;
		uint32_t esz = is_d ? 8u : 4u, bytes = is_sc ? esz : (q ? 16u : 8u);
		uint64_t two = 0x4000000000000000ull, three = 0x4008000000000000ull, half = 0x3fe0000000000000ull;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t a = is_d ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint64_t b = is_d ? a64_ld64(vm->v[rm] + off) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off));
			uint64_t prod = a64_f64_mul(a, b);
			uint64_t r = is_rsq ? a64_f64_mul(a64_f64_add_raw(three, prod, 1), half)
			                    : a64_f64_add_raw(two, prod, 1);
			if (is_d) a64_st64(tmp + off, r); else a64_st32(tmp + off, a64_f64_to_f32(r));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe08000u) == 0xce000000u || (insn & 0xffe08000u) == 0xce200000u) { /* ARMv8.2 EOR3 / BCAX */
		uint32_t ra = (insn >> 10) & 31u;
		int is_bcax = ((insn >> 21) & 1u) != 0u;
		uint8_t tmp[16];
		for (uint32_t i = 0u; i < 16u; i++) {
			tmp[i] = is_bcax ? (uint8_t)(vm->v[rn][i] ^ (vm->v[rm][i] & (uint8_t)~vm->v[ra][i]))
			                 : (uint8_t)(vm->v[rn][i] ^ vm->v[rm][i] ^ vm->v[ra][i]);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0xce608c00u) { /* ARMv8.2 RAX1 */
		uint8_t tmp[16];
		for (uint32_t i = 0u; i < 2u; i++) {
			uint64_t a = a64_ld64(vm->v[rn] + i * 8u), b = a64_ld64(vm->v[rm] + i * 8u);
			a64_st64(tmp + i * 8u, a ^ ((b << 1) | (b >> 63)));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe00000u) == 0xce800000u) { /* ARMv8.2 XAR */
		uint32_t imm6 = (insn >> 10) & 0x3fu;
		uint8_t tmp[16];
		for (uint32_t i = 0u; i < 2u; i++) {
			uint64_t x = a64_ld64(vm->v[rn] + i * 8u) ^ a64_ld64(vm->v[rm] + i * 8u);
			a64_st64(tmp + i * 8u, a64_ror64(x, imm6));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0xce608000u) { /* ARMv8.2 SHA512H */
		uint64_t x0 = a64_ld64(vm->v[rn]), x1 = a64_ld64(vm->v[rn] + 8u);
		uint64_t y0 = a64_ld64(vm->v[rm]), y1 = a64_ld64(vm->v[rm] + 8u);
		uint64_t w0 = a64_ld64(vm->v[rd]), w1 = a64_ld64(vm->v[rd] + 8u);
		uint64_t ms1 = a64_ror64(y1, 14u) ^ a64_ror64(y1, 18u) ^ a64_ror64(y1, 41u);
		uint64_t v1 = ((y1 & x0) ^ ((~y1) & x1)) + ms1 + w1;
		uint64_t t = v1 + y0;
		ms1 = a64_ror64(t, 14u) ^ a64_ror64(t, 18u) ^ a64_ror64(t, 41u);
		uint64_t v0 = ((t & y1) ^ ((~t) & x0)) + ms1 + w0;
		a64_st64(vm->v[rd], v0); a64_st64(vm->v[rd] + 8u, v1);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0xce608400u) { /* ARMv8.2 SHA512H2 */
		uint64_t x0 = a64_ld64(vm->v[rn]), x1 = a64_ld64(vm->v[rn] + 8u);
		uint64_t y1 = a64_ld64(vm->v[rm] + 8u);
		uint64_t w0 = a64_ld64(vm->v[rd]), w1 = a64_ld64(vm->v[rd] + 8u);
		uint64_t ms0 = a64_ror64(y1, 28u) ^ a64_ror64(y1, 34u) ^ a64_ror64(y1, 39u);
		uint64_t v1 = ((y1 & x0) ^ (y1 & x1) ^ (x0 & x1)) + ms0 + w1;
		ms0 = a64_ror64(v1, 28u) ^ a64_ror64(v1, 34u) ^ a64_ror64(v1, 39u);
		uint64_t v0 = ((v1 & y1) ^ (v1 & x0) ^ (y1 & x0)) + ms0 + w0;
		a64_st64(vm->v[rd], v0); a64_st64(vm->v[rd] + 8u, v1);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xfffffc00u) == 0xcec08000u) { /* ARMv8.2 SHA512SU0 */
		uint64_t d0 = a64_ld64(vm->v[rd]), d1 = a64_ld64(vm->v[rd] + 8u);
		uint64_t n0 = a64_ld64(vm->v[rn]);
		uint64_t s0 = a64_ror64(d1, 1u) ^ a64_ror64(d1, 8u) ^ (d1 >> 7);
		uint64_t s1 = a64_ror64(n0, 1u) ^ a64_ror64(n0, 8u) ^ (n0 >> 7);
		a64_st64(vm->v[rd], d0 + s0); a64_st64(vm->v[rd] + 8u, d1 + s1);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xffe0fc00u) == 0xce608800u) { /* ARMv8.2 SHA512SU1 */
		uint64_t d0 = a64_ld64(vm->v[rd]), d1 = a64_ld64(vm->v[rd] + 8u);
		uint64_t n0 = a64_ld64(vm->v[rn]), n1 = a64_ld64(vm->v[rn] + 8u);
		uint64_t m0 = a64_ld64(vm->v[rm]), m1 = a64_ld64(vm->v[rm] + 8u);
		uint64_t s0 = a64_ror64(n0, 19u) ^ a64_ror64(n0, 61u) ^ (n0 >> 6);
		uint64_t s1 = a64_ror64(n1, 19u) ^ a64_ror64(n1, 61u) ^ (n1 >> 6);
		a64_st64(vm->v[rd], d0 + s0 + m0); a64_st64(vm->v[rd] + 8u, d1 + s1 + m1);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20ec00u) == 0x2e00e400u) { /* ARMv8.3 FCADD (.4h/.8h/.2s/.4s/.2d) */
		uint32_t q = (insn >> 30) & 1u, sz = (insn >> 22) & 3u, rot = (insn >> 12) & 1u;
		uint32_t esz = (sz == 1u) ? 2u : (sz == 2u) ? 4u : (sz == 3u) ? 8u : 0u;
		uint32_t bytes = q ? 16u : 8u;
		if (esz && !(sz == 3u && !q)) {
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz * 2u) {
				uint64_t nr = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rn] + off))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rn] + off))
				            : a64_ld64(vm->v[rn] + off);
				uint64_t ni = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rn] + off + esz))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rn] + off + esz))
				            : a64_ld64(vm->v[rn] + off + esz);
				uint64_t mr = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rm] + off))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rm] + off))
				            : a64_ld64(vm->v[rm] + off);
				uint64_t mi = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rm] + off + esz))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rm] + off + esz))
				            : a64_ld64(vm->v[rm] + off + esz);
				/* rot=0 (#90):  (nr - mi, ni + mr); rot=1 (#270): (nr + mi, ni - mr) */
				uint64_t rr = a64_f64_add_raw(nr, mi, !rot);
				uint64_t ri = a64_f64_add_raw(ni, mr, (int)rot);
				if (esz == 2u) { a64_st16(tmp + off, a64_f64_to_f16(rr)); a64_st16(tmp + off + 2u, a64_f64_to_f16(ri)); }
				else if (esz == 4u) { a64_st32(tmp + off, a64_f64_to_f32(rr)); a64_st32(tmp + off + 4u, a64_f64_to_f32(ri)); }
				else { a64_st64(tmp + off, rr); a64_st64(tmp + off + 8u, ri); }
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xbf20e400u) == 0x2e00c400u) { /* ARMv8.3 FCMLA (.4h/.8h/.2s/.4s/.2d) */
		uint32_t q = (insn >> 30) & 1u, sz = (insn >> 22) & 3u, rot = (insn >> 11) & 3u;
		uint32_t esz = (sz == 1u) ? 2u : (sz == 2u) ? 4u : (sz == 3u) ? 8u : 0u;
		uint32_t bytes = q ? 16u : 8u;
		if (esz && !(sz == 3u && !q)) {
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz * 2u) {
				uint64_t dr = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rd] + off))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rd] + off))
				            : a64_ld64(vm->v[rd] + off);
				uint64_t di = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rd] + off + esz))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rd] + off + esz))
				            : a64_ld64(vm->v[rd] + off + esz);
				uint64_t nr = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rn] + off))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rn] + off))
				            : a64_ld64(vm->v[rn] + off);
				uint64_t ni = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rn] + off + esz))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rn] + off + esz))
				            : a64_ld64(vm->v[rn] + off + esz);
				uint64_t mr = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rm] + off))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rm] + off))
				            : a64_ld64(vm->v[rm] + off);
				uint64_t mi = (esz == 2u) ? a64_f16_to_f64(a64_ld16(vm->v[rm] + off + esz))
				            : (esz == 4u) ? a64_f32_to_f64(a64_ld32(vm->v[rm] + off + esz))
				            : a64_ld64(vm->v[rm] + off + esz);
				uint64_t e1 = (rot & 1u) ? ni : nr;
				uint64_t e2 = (rot & 1u) ? mi : mr;
				uint64_t e3 = (rot & 1u) ? nr : ni;
				uint64_t e4 = (rot & 1u) ? mr : mi;
				int sub_r = (rot == 1u || rot == 2u);
				int sub_i = (rot == 2u || rot == 3u);
				uint64_t rr = a64_f64_add_raw(dr, a64_f64_mul(e1, e2), sub_r);
				uint64_t ri = a64_f64_add_raw(di, a64_f64_mul(e1, (rot & 1u) ? e4 : mi), sub_i);
				(void)e3;
				if (esz == 2u) { a64_st16(tmp + off, a64_f64_to_f16(rr)); a64_st16(tmp + off + 2u, a64_f64_to_f16(ri)); }
				else if (esz == 4u) { a64_st32(tmp + off, a64_f64_to_f32(rr)); a64_st32(tmp + off + 4u, a64_f64_to_f32(ri)); }
				else { a64_st64(tmp + off, rr); a64_st64(tmp + off + 8u, ri); }
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xbf3ffc00u) == 0x0e201800u || (insn & 0x9f3ffc00u) == 0x0e200800u) { /* AdvSIMD REV16 / REV32 / REV64 */
		uint32_t q = (insn >> 30) & 1u, sz = (insn >> 22) & 3u, bytes = q ? 16u : 8u;
		uint32_t esz = 1u << sz;
		uint32_t csz = ((insn >> 12) & 1u) ? 2u : (((insn >> 29) & 1u) ? 4u : 8u);
		if (csz > esz && esz <= 4u) {
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t co = 0u; co < bytes; co += csz) {
				uint32_t cnt = csz / esz;
				for (uint32_t i = 0u; i < cnt; i++) {
					a64_copy(tmp + co + i * esz, vm->v[rn] + co + (cnt - 1u - i) * esz, esz);
				}
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xbf3ffc00u) == 0x0e204800u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD CLS */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, esz = 1u << ((insn >> 22) & 3u), bits = esz * 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t v = a64_vread_elem(vm->v[rn], off, esz);
			uint64_t top = (v >> (bits - 1u)) & 1ull;
			uint64_t x = top ? ((~v) & ((bits == 64u) ? ~0ull : ((1ull << bits) - 1ull))) : v;
			uint64_t lz = (x == 0ull) ? (uint64_t)bits : (a64_fp_clz64(x) - (64u - bits));
			a64_vwrite_elem(tmp, off, esz, lz - 1ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20f400u) == 0x0e20a400u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD SMAXP / SMINP / UMAXP / UMINP */
		uint32_t q = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, is_min = (insn >> 11) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), bits = esz * 8u, bytes = q ? 16u : 8u, half = bytes / esz;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < half; i++) {
			const uint8_t *src = (i < half / 2u) ? vm->v[rn] : vm->v[rm];
			uint32_t bi = (i < half / 2u) ? (i * 2u) : ((i - half / 2u) * 2u);
			uint64_t a = a64_vread_elem(src, bi * esz, esz), b = a64_vread_elem(src, (bi + 1u) * esz, esz);
			int take_b;
			if (is_uns) take_b = is_min ? (b < a) : (b > a);
			else { int64_t sa = (int64_t)a64_sext(a, bits), sb = (int64_t)a64_sext(b, bits); take_b = is_min ? (sb < sa) : (sb > sa); }
			a64_vwrite_elem(tmp, i * esz, esz, take_b ? b : a);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x8f3ffc00u) == 0x0e207800u) { /* Scalar & Vector SQABS / SQNEG */
		uint32_t is_sc = (insn >> 28) & 1u, q = (insn >> 30) & 1u, is_neg = (insn >> 29) & 1u;
		uint32_t sz = (insn >> 22) & 3u, esz = 1u << sz, bits = esz * 8u;
		uint32_t bytes = is_sc ? esz : (q ? 16u : 8u);
		if (is_sc || sz < 3u) {
			uint64_t smax = (bits == 64u) ? 0x7fffffffffffffffull : ((1ull << (bits - 1u)) - 1ull);
			uint64_t smin = (bits == 64u) ? 0x8000000000000000ull : (1ull << (bits - 1u));
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) {
				uint64_t raw = a64_vread_elem(vm->v[rn], off, esz);
				uint64_t res;
				if (raw == smin) res = smax;
				else if (is_neg) res = 0ull - raw;
				else res = ((int64_t)a64_sext(raw, bits) < 0) ? (0ull - raw) : raw;
				a64_vwrite_elem(tmp, off, esz, res);
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9f20dc00u) == 0x0e200000u && ((insn >> 10) & 3u) == 0u && ((insn >> 22) & 3u) < 3u) {
		/* AdvSIMD SADDL/SADDL2/UADDL/UADDL2/SSUBL/SSUBL2/USUBL/USUBL2 */
		uint32_t hi = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, is_sub = (insn >> 13) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), dsz = esz * 2u, cnt = 16u / dsz, off0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < cnt; i++) {
			uint64_t a = a64_vread_elem(vm->v[rn], off0 + i * esz, esz);
			uint64_t b = a64_vread_elem(vm->v[rm], off0 + i * esz, esz);
			uint64_t ea = is_uns ? a : a64_sext(a, esz * 8u);
			uint64_t eb = is_uns ? b : a64_sext(b, esz * 8u);
			a64_vwrite_elem(tmp, i * dsz, dsz, is_sub ? (ea - eb) : (ea + eb));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20dc00u) == 0x0e201000u && ((insn >> 10) & 3u) == 0u && ((insn >> 22) & 3u) < 3u) {
		/* AdvSIMD SADDW/SADDW2/UADDW/UADDW2/SSUBW/SSUBW2/USUBW/USUBW2 */
		uint32_t hi = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, is_sub = (insn >> 13) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), dsz = esz * 2u, cnt = 16u / dsz, off0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < cnt; i++) {
			uint64_t a = a64_vread_elem(vm->v[rn], i * dsz, dsz);
			uint64_t b = a64_vread_elem(vm->v[rm], off0 + i * esz, esz);
			uint64_t eb = is_uns ? b : a64_sext(b, esz * 8u);
			a64_vwrite_elem(tmp, i * dsz, dsz, is_sub ? (a - eb) : (a + eb));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20dc00u) == 0x0e208000u && ((insn >> 10) & 3u) == 0u && ((insn >> 22) & 3u) < 3u) {
		/* AdvSIMD SMLAL/SMLAL2/UMLAL/UMLAL2/SMLSL/SMLSL2/UMLSL/UMLSL2 */
		uint32_t hi = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, is_sub = (insn >> 13) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), dsz = esz * 2u, cnt = 16u / dsz, off0 = hi ? 8u : 0u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t i = 0u; i < cnt; i++) {
			uint64_t a = a64_vread_elem(vm->v[rn], off0 + i * esz, esz);
			uint64_t b = a64_vread_elem(vm->v[rm], off0 + i * esz, esz);
			uint64_t acc = a64_vread_elem(vm->v[rd], i * dsz, dsz);
			uint64_t prod = is_uns ? (a * b) : (uint64_t)((int64_t)a64_sext(a, esz * 8u) * (int64_t)a64_sext(b, esz * 8u));
			a64_vwrite_elem(tmp, i * dsz, dsz, is_sub ? (acc - prod) : (acc + prod));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf80ec00u) == 0x2f004400u) { /* AdvSIMD SLI / SRI */
		uint32_t q = (insn >> 30) & 1u, immh = (insn >> 19) & 0xfu, immb = (insn >> 16) & 7u;
		uint32_t op5 = (insn >> 11) & 0x1fu, bytes = q ? 16u : 8u;
		if (immh != 0u && (op5 == 0x0au || op5 == 0x08u)) {
			uint32_t sh_raw = (immh << 3) | immb;
			uint32_t esz = (immh >= 8u) ? 8u : (immh >= 4u) ? 4u : (immh >= 2u) ? 2u : 1u;
			uint32_t bits = esz * 8u;
			uint64_t emask = (bits == 64u) ? ~0ull : ((1ull << bits) - 1ull);
			uint32_t amt = (op5 == 0x0au) ? (sh_raw - bits) : (bits * 2u - sh_raw);
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) {
				uint64_t sv = a64_vread_elem(vm->v[rn], off, esz);
				uint64_t dv = a64_vread_elem(vm->v[rd], off, esz);
				uint64_t ins_mask = (op5 == 0x0au) ? ((amt >= bits) ? 0ull : ((emask << amt) & emask))
				                                   : ((amt >= bits) ? 0ull : (emask >> amt));
				uint64_t sval = (op5 == 0x0au) ? ((amt >= bits) ? 0ull : (sv << amt))
				                               : ((amt >= bits) ? 0ull : (sv >> amt));
				a64_vwrite_elem(tmp, off, esz, (dv & ~ins_mask) | (sval & ins_mask));
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9f20fc00u) == 0x0e20c400u || (insn & 0x9f20fc00u) == 0x0e20f400u) {
		/* AdvSIMD FMAX/FMIN/FMAXNM/FMINNM & pairwise FMAXP/FMINP/FMAXNMP/FMINNMP */
		uint32_t bytes = ((insn >> 30) & 1u) ? 16u : 8u, is_pair = (insn >> 29) & 1u;
		int is_min = ((insn >> 23) & 1u) != 0u, is_nm = (((insn >> 12) & 3u) == 0u);
		uint32_t esz = ((insn >> 22) & 1u) ? 8u : 4u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		if (is_pair) {
			uint32_t half = bytes / 2u;
			for (uint32_t off = 0u; off < half; off += esz) {
				uint64_t a0 = (esz == 8u) ? a64_ld64(vm->v[rn] + off * 2u) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off * 2u));
				uint64_t a1 = (esz == 8u) ? a64_ld64(vm->v[rn] + off * 2u + esz) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off * 2u + esz));
				uint64_t b0 = (esz == 8u) ? a64_ld64(vm->v[rm] + off * 2u) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off * 2u));
				uint64_t b1 = (esz == 8u) ? a64_ld64(vm->v[rm] + off * 2u + esz) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off * 2u + esz));
				uint64_t r0 = a64_f64_minmax(a0, a1, !is_min, is_nm), r1 = a64_f64_minmax(b0, b1, !is_min, is_nm);
				if (esz == 8u) { a64_st64(tmp + off, r0); a64_st64(tmp + half + off, r1); }
				else { a64_st32(tmp + off, a64_f64_to_f32(r0)); a64_st32(tmp + half + off, a64_f64_to_f32(r1)); }
			}
		} else {
			for (uint32_t off = 0u; off < bytes; off += esz) {
				uint64_t da = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
				uint64_t db = (esz == 8u) ? a64_ld64(vm->v[rm] + off) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off));
				uint64_t dr = a64_f64_minmax(da, db, !is_min, is_nm);
				if (esz == 8u) a64_st64(tmp + off, dr); else a64_st32(tmp + off, a64_f64_to_f32(dr));
			}
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f3fcc00u) == 0x0e208800u && !(((insn >> 29) & 1u) && (((insn >> 12) & 3u) == 2u))) {
		/* AdvSIMD integer compare zero: CMGT / CMGE / CMEQ / CMLE / CMLT #0 */
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u;
		uint32_t sub = (insn >> 12) & 3u, esz = 1u << size, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			int64_t sv = (int64_t)a64_sext(a64_vread_elem(vm->v[rn], off, esz), esz * 8u);
			int hit = (sub == 0u) ? (u ? (sv >= 0) : (sv > 0))
			        : (sub == 1u) ? (u ? (sv <= 0) : (sv == 0))
			        : (sv < 0);
			a64_vwrite_elem(tmp, off, esz, hit ? ~0ull : 0ull);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbf20fc00u) == 0x0e20d400u || (insn & 0xbf20fc00u) == 0x2e20dc00u || (insn & 0xbf20fc00u) == 0x2e20fc00u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, szbit = (insn >> 22) & 1u;
		uint32_t is_sub = ((insn >> 23) & 1u) != 0u && u == 0u;
		uint32_t is_div = ((insn & 0xbf20fc00u) == 0x2e20fc00u);
		uint32_t is_mul = ((insn & 0xbf20fc00u) == 0x2e20dc00u);
		uint32_t esz = szbit ? 8u : 4u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t da = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint64_t db = (esz == 8u) ? a64_ld64(vm->v[rm] + off) : a64_f32_to_f64(a64_ld32(vm->v[rm] + off));
			uint64_t dr = is_div ? a64_f64_div(da, db) : is_mul ? a64_f64_mul(da, db) : a64_f64_add_raw(da, db, is_sub);
			if (esz == 8u) a64_st64(tmp + off, dr); else a64_st32(tmp + off, a64_f64_to_f32(dr));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e208400u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u, bytes = q ? 16u : 8u;
		uint32_t esz = 1u << size;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t a = a64_vread_elem(vm->v[rn], off, esz), b = a64_vread_elem(vm->v[rm], off, esz);
			a64_vwrite_elem(tmp, off, esz, u ? (a - b) : (a + b));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xbfe08400u) == 0x2e000000u) {
		uint32_t q = (insn >> 30) & 1u, imm4 = (insn >> 11) & 0xfu, bytes = q ? 16u : 8u;
		uint8_t cat[32], tmp[16]; a64_zero(tmp, 16u);
		a64_copy(cat, vm->v[rn], bytes);
		a64_copy(cat + bytes, vm->v[rm], bytes);
		a64_copy(tmp, cat + (imm4 & (bytes - 1u)), bytes);
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f800400u) == 0x0f000400u && (((insn >> 11) & 0x1fu) == 0x0au || ((insn >> 11) & 0x1fu) == 0x00u || ((insn >> 11) & 0x1fu) == 0x02u)) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, immh = (insn >> 19) & 0xfu, immb = (insn >> 16) & 7u;
		uint32_t op5 = (insn >> 11) & 0x1fu, bytes = q ? 16u : 8u;
		if (immh != 0u) {
			uint32_t sh_raw = (immh << 3) | immb;
			uint32_t esz = (immh >= 8u) ? 8u : (immh >= 4u) ? 4u : (immh >= 2u) ? 2u : 1u;
			uint32_t amt = (op5 == 0x0au) ? (sh_raw - esz * 8u) : (esz * 16u - sh_raw);
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) {
				uint64_t val = a64_vread_elem(vm->v[rn], off, esz);
				uint64_t out = (op5 == 0x0au) ? (val << (amt & 63u)) : (u ? (val >> (amt & 63u)) : (uint64_t)(((int64_t)a64_sext(val, esz * 8u)) >> (amt & 63u)));
				if (op5 == 0x02u) out += a64_vread_elem(vm->v[rd], off, esz); /* SSRA / USRA */
				a64_vwrite_elem(tmp, off, esz, out);
			}
			a64_copy(vm->v[rd], tmp, 16u);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0x9f3fbc00u) == 0x0e202800u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD SADDLP / UADDLP / SADALP / UADALP */
		uint32_t q = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, is_acc = (insn >> 14) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), dsz = esz * 2u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += dsz) {
			uint64_t a = a64_vread_elem(vm->v[rn], off, esz);
			uint64_t b = a64_vread_elem(vm->v[rn], off + esz, esz);
			uint64_t ea = is_uns ? a : a64_sext(a, esz * 8u);
			uint64_t eb = is_uns ? b : a64_sext(b, esz * 8u);
			uint64_t sum = ea + eb;
			if (is_acc) sum += a64_vread_elem(vm->v[rd], off, dsz);
			a64_vwrite_elem(tmp, off, dsz, sum);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f3ffc00u) == 0x0e303800u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD SADDLV / UADDLV */
		uint32_t q = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), dsz = esz * 2u, bytes = q ? 16u : 8u;
		uint64_t sum = 0ull;
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t v = a64_vread_elem(vm->v[rn], off, esz);
			sum += is_uns ? v : a64_sext(v, esz * 8u);
		}
		a64_zero(vm->v[rd], 16u);
		a64_vwrite_elem(vm->v[rd], 0u, dsz, sum);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20f400u) == 0x0e207400u && ((insn >> 22) & 3u) < 3u) { /* AdvSIMD SABD / UABD / SABA / UABA */
		uint32_t q = (insn >> 30) & 1u, is_uns = (insn >> 29) & 1u, is_acc = (insn >> 11) & 1u;
		uint32_t esz = 1u << ((insn >> 22) & 3u), bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t a = a64_vread_elem(vm->v[rn], off, esz), b = a64_vread_elem(vm->v[rm], off, esz), diff;
			if (is_uns) diff = (a >= b) ? (a - b) : (b - a);
			else {
				int64_t sa = (int64_t)a64_sext(a, esz * 8u), sb = (int64_t)a64_sext(b, esz * 8u);
				diff = (uint64_t)((sa >= sb) ? (sa - sb) : (sb - sa));
			}
			if (is_acc) diff += a64_vread_elem(vm->v[rd], off, esz);
			a64_vwrite_elem(tmp, off, esz, diff);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f3fec00u) == 0x0e218800u) { /* AdvSIMD vector FRINTN/P/M/Z/A/I/X (2S/4S/2D) */
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u;
		uint32_t b23 = (insn >> 23) & 1u, sz = (insn >> 22) & 1u, b12 = (insn >> 12) & 1u;
		int rmode = u ? ((b23 == 0u && b12 == 0u) ? 4 : 0)
		              : ((!b23 && !b12) ? 0 : (b23 && !b12) ? 1 : (!b23 && b12) ? 2 : 3);
		uint32_t esz = sz ? 8u : 4u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t d = (esz == 8u) ? a64_ld64(vm->v[rn] + off) : a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
			uint64_t r = a64_f64_rint(d, rmode);
			if (esz == 8u) a64_st64(tmp + off, r); else a64_st32(tmp + off, a64_f64_to_f32(r));
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xdfe0fc00u) == 0x5ee08400u) { /* Scalar AdvSIMD ADD / SUB (d-reg) */
		uint32_t u = (insn >> 29) & 1u;
		uint64_t a = a64_vget_u64(vm, rn, 0u), b = a64_vget_u64(vm, rm, 0u);
		a64_vset_d(vm, rd, u ? (a - b) : (a + b));
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xdfc00400u) == 0x5f400400u) { /* Scalar AdvSIMD SHL / USHR / SSHR / SSRA / USRA (d-reg) */
		uint32_t u = (insn >> 29) & 1u, immh = (insn >> 19) & 0xfu, immb = (insn >> 16) & 7u;
		uint32_t op5 = (insn >> 11) & 0x1fu;
		if (immh >= 8u && (op5 == 0x0au || op5 == 0x00u || op5 == 0x02u)) {
			uint32_t sh_raw = (immh << 3) | immb;
			uint32_t amt = (op5 == 0x0au) ? (sh_raw - 64u) : (128u - sh_raw);
			uint64_t val = a64_vget_u64(vm, rn, 0u);
			uint64_t out = (op5 == 0x0au) ? (val << (amt & 63u))
			             : (u ? (val >> (amt & 63u)) : (uint64_t)((int64_t)val >> (amt & 63u)));
			if (op5 == 0x02u) out += a64_vget_u64(vm, rd, 0u);
			a64_vset_d(vm, rd, out);
			vm->pc = next_pc; return 0;
		}
	}
	if ((insn & 0xdfbffc00u) == 0x5ea1b800u) { /* Scalar AdvSIMD FCVTZS / FCVTZU (s/d) */
		uint32_t is_u = (insn >> 29) & 1u, is_d = (insn >> 22) & 1u;
		if (is_d) {
			uint64_t dv = a64_vget_u64(vm, rn, 0u);
			a64_vset_d(vm, rd, is_u ? a64_f64_to_u64(dv) : (uint64_t)a64_f64_to_i64(dv));
		} else {
			uint64_t dv = a64_f32_to_f64(a64_vget_u32(vm, rn, 0u));
			int64_t iv = is_u ? (int64_t)a64_f64_to_u64(dv) : a64_f64_to_i64(dv);
			a64_vset_s(vm, rd, (uint32_t)(is_u ? (uint32_t)(iv < 0 ? 0u : ((uint64_t)iv > 0xffffffffull ? 0xffffffffu : (uint32_t)iv))
			                                   : (uint32_t)(iv < -2147483648ll ? -2147483648 : (iv > 2147483647ll ? 2147483647 : (int32_t)iv))));
		}
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9fbffc00u) == 0x0ea1b800u) { /* Vector AdvSIMD FCVTZS / FCVTZU (2S/4S/2D) */
		uint32_t q = (insn >> 30) & 1u, is_u = (insn >> 29) & 1u, is_d = (insn >> 22) & 1u;
		uint32_t esz = is_d ? 8u : 4u, bytes = q ? 16u : 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			if (is_d) {
				uint64_t dv = a64_ld64(vm->v[rn] + off);
				a64_st64(tmp + off, is_u ? a64_f64_to_u64(dv) : (uint64_t)a64_f64_to_i64(dv));
			} else {
				uint64_t dv = a64_f32_to_f64(a64_ld32(vm->v[rn] + off));
				int64_t iv = is_u ? (int64_t)a64_f64_to_u64(dv) : a64_f64_to_i64(dv);
				a64_st32(tmp + off, (uint32_t)(is_u ? (uint32_t)(iv < 0 ? 0u : ((uint64_t)iv > 0xffffffffull ? 0xffffffffu : (uint32_t)iv))
				                                    : (uint32_t)(iv < -2147483648ll ? -2147483648 : (iv > 2147483647ll ? 2147483647 : (int32_t)iv))));
			}
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0xdfbffc00u) == 0x5e21d800u) { /* Scalar AdvSIMD SCVTF / UCVTF (s/d) */
		uint32_t is_u = (insn >> 29) & 1u, is_d = (insn >> 22) & 1u;
		if (is_d) {
			uint64_t iv = a64_vget_u64(vm, rn, 0u);
			a64_vset_d(vm, rd, is_u ? a64_u64_to_f64(iv) : a64_i64_to_f64((int64_t)iv));
		} else {
			uint32_t iv = a64_vget_u32(vm, rn, 0u);
			uint64_t dv = is_u ? a64_u64_to_f64((uint64_t)iv) : a64_i64_to_f64((int64_t)(int32_t)iv);
			a64_vset_s(vm, rd, a64_f64_to_f32(dv));
		}
		vm->pc = next_pc; return 0;
	}
	if ((insn & 0x9f20fc00u) == 0x0e204400u || (insn & 0xdf20fc00u) == 0x5e204400u) { /* Vector & scalar SSHL / USHL */
		int is_sc = (insn & 0xdf20fc00u) == 0x5e204400u;
		uint32_t u = (insn >> 29) & 1u, sz = (insn >> 22) & 3u;
		uint32_t esz = is_sc ? 8u : (1u << sz), bytes = is_sc ? 8u : (((insn >> 30) & 1u) ? 16u : 8u);
		uint32_t bits = esz * 8u;
		uint8_t tmp[16]; a64_zero(tmp, 16u);
		for (uint32_t off = 0u; off < bytes; off += esz) {
			uint64_t val = a64_vread_elem(vm->v[rn], off, esz);
			int32_t sh = (int32_t)(signed char)(a64_vread_elem(vm->v[rm], off, esz) & 0xffu);
			uint64_t out = 0ull;
			if (sh >= 0) {
				out = ((uint32_t)sh >= bits) ? 0ull : (val << sh);
			} else {
				uint32_t rs = (uint32_t)(-sh);
				if (u) out = (rs >= bits) ? 0ull : (val >> rs);
				else {
					int64_t sv = (int64_t)a64_sext(val, bits);
					out = (rs >= bits) ? (uint64_t)(sv < 0 ? -1ll : 0ll) : (uint64_t)(sv >> rs);
				}
			}
			a64_vwrite_elem(tmp, off, esz, out);
		}
		a64_copy(vm->v[rd], tmp, 16u);
		vm->pc = next_pc; return 0;
	}
	return a64_fault(vm, -69, vm->pc, insn);
}

static inline int a64_step_insn(struct arm64_vm *vm, uint32_t insn) {
	struct arm64_shared *sh_p = a64_sh(vm);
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
			uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
			if (N != (uint32_t)is64 || opc > 2u) return a64_fault(vm, -23, vm->pc, insn);
			a64_set_x(vm, rd, a64_bfm(a64_get_x(vm, rd), a64_get_x(vm, rn), opc, immr, imms, is64), is64);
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
			int is_auth = ((insn & 0x00000800u) != 0u);
			int is_reg_mod = ((insn >> 24) & 1u) != 0u;
			uint32_t rn = (opc == 2u && is_auth) ? 30u : ((insn >> 5) & 31u);
			uint64_t raw = a64_get_x(vm, rn);
			uint64_t tgt;
			if (is_auth) {
				uint32_t key_id = ((insn >> 10) & 1u) ? A64_PAC_KEY_IB : A64_PAC_KEY_IA;
				uint64_t mod = (opc == 2u) ? vm->sp : (is_reg_mod ? a64_get_xsp(vm, insn & 31u) : 0ull);
				tgt = a64_pac_auth(&sh_p->pac_keys, raw, mod, key_id);
				if ((tgt >> 48) != 0ull) return a64_fault(vm, -21, tgt, insn);
			} else {
				if (sh_p->is_arm64e && ((raw >> 53) & 3u) != 0u) return a64_fault(vm, -21, raw, insn);
				tgt = a64_strip_pac(vm, raw);
			}
			if (opc == 1u) vm->x[30] = next_pc;
			next_pc = tgt;
		} else if ((insn & 0xffe0001fu) == 0xd4000001u) {
			uint32_t imm = (insn >> 5) & 0xffffu;
			if (imm != 0x80u) return a64_fault(vm, -26, (uint64_t)imm, insn);
#ifdef ARM64RUN_HOST_TEST
			if (!sh_p->ops || !sh_p->ops->syscall64) return a64_fault(vm, -26, (uint64_t)imm, insn);
			vm->syscall_count++; vm->pc = next_pc; sh_p->ops->syscall64(vm);
#else
			extern void host_syscall64(struct arm64_vm *vm);
			vm->syscall_count++; vm->pc = next_pc; host_syscall64(vm);
#endif
			return 0;
		} else if ((insn & 0xffe0001fu) == 0xd4200000u) {
			return a64_fault(vm, -27, (uint64_t)((insn >> 5) & 0xffffu), insn);
		} else if ((insn & 0xfffff000u) == 0xd5032000u) {
			/* NOP / HINT / BTI / real QARMA-64 PAC*SP / AUT*SP / PAC*Z / AUT*Z / *1716 */
			switch (insn) {
			case 0xd503231fu: vm->x[30] = a64_pac_sign(&sh_p->pac_keys, vm->x[30], 0ull, A64_PAC_KEY_IA); break;
			case 0xd503233fu: vm->x[30] = a64_pac_sign(&sh_p->pac_keys, vm->x[30], vm->sp, A64_PAC_KEY_IA); break;
			case 0xd503235fu: vm->x[30] = a64_pac_sign(&sh_p->pac_keys, vm->x[30], 0ull, A64_PAC_KEY_IB); break;
			case 0xd503237fu: vm->x[30] = a64_pac_sign(&sh_p->pac_keys, vm->x[30], vm->sp, A64_PAC_KEY_IB); break;
			case 0xd503239fu: vm->x[30] = a64_pac_auth(&sh_p->pac_keys, vm->x[30], 0ull, A64_PAC_KEY_IA); break;
			case 0xd50323bfu: vm->x[30] = a64_pac_auth(&sh_p->pac_keys, vm->x[30], vm->sp, A64_PAC_KEY_IA); break;
			case 0xd50323dfu: vm->x[30] = a64_pac_auth(&sh_p->pac_keys, vm->x[30], 0ull, A64_PAC_KEY_IB); break;
			case 0xd50323ffu: vm->x[30] = a64_pac_auth(&sh_p->pac_keys, vm->x[30], vm->sp, A64_PAC_KEY_IB); break;
			case 0xd503211fu: vm->x[17] = a64_pac_sign(&sh_p->pac_keys, vm->x[17], vm->x[16], A64_PAC_KEY_IA); break;
			case 0xd503215fu: vm->x[17] = a64_pac_sign(&sh_p->pac_keys, vm->x[17], vm->x[16], A64_PAC_KEY_IB); break;
			case 0xd503219fu: vm->x[17] = a64_pac_auth(&sh_p->pac_keys, vm->x[17], vm->x[16], A64_PAC_KEY_IA); break;
			case 0xd50321dfu: vm->x[17] = a64_pac_auth(&sh_p->pac_keys, vm->x[17], vm->x[16], A64_PAC_KEY_IB); break;
			default: break;
			}
		} else if ((insn & 0xfffff000u) == 0xd5033000u) {
			if ((insn & 0xffu) == 0x5fu) vm->excl_valid = 0u;
			else a64_dmb();
		} else if ((insn & 0xffffffe0u) == 0xd50b7420u) { /* DC ZVA, Xt: zero 64-byte block */
			uint64_t addr = a64_get_x(vm, insn & 31u) & ~63ull;
			uint8_t *hp = a64_g2h(vm, addr, 64u, 1);
			if (!hp) return a64_fault(vm, -34, addr, insn);
			a64_zero(hp, 64u);
		} else if ((insn & 0xffc00000u) == 0xd5000000u) {
			int l = ((insn >> 21) & 1u) != 0u;
			uint32_t sysreg = (insn >> 5) & 0xffffu, rt = insn & 31u;
			if (l) {
				uint64_t v = 0ull;
#ifdef ARM64RUN_HOST_TEST
				if (sysreg == 0xdf02u && sh_p->ops && sh_p->ops->cntvct) v = sh_p->ops->cntvct(vm);
				else if (sysreg == 0xdf00u && sh_p->ops && sh_p->ops->cntfrq) v = sh_p->ops->cntfrq(vm);
#else
				extern uint64_t host_cntvct(struct arm64_vm *vm);
				extern uint64_t host_cntfrq(struct arm64_vm *vm);
				if (sysreg == 0xdf02u) v = host_cntvct(vm);
				else if (sysreg == 0xdf00u) v = host_cntfrq(vm);
#endif
				else if (sysreg == 0xde82u || sysreg == 0xde83u) v = vm->tpidr_el0;
				else if (sysreg == 0xd801u) v = 0x84448004ull; /* CTR_EL0: 64B I/D cache lines */
				else if (sysreg == 0xd807u) v = 0x4ull;        /* DCZID_EL0: 64B DC ZVA, DZP=0 */
				else if (sysreg == 0xda10u) v = (uint64_t)vm->nzcv;
				else if (sysreg == 0xda20u) v = (uint64_t)vm->fpcr;
				else if (sysreg == 0xda21u) v = (uint64_t)vm->fpsr;
				a64_set_x(vm, rt, v, 1);
			} else {
				uint64_t v = a64_get_x(vm, rt);
				if (sysreg == 0xde82u) vm->tpidr_el0 = v;
				else if (sysreg == 0xda10u) vm->nzcv = (uint32_t)v & 0xf0000000u;
				else if (sysreg == 0xda20u) vm->fpcr = (uint32_t)v;
				else if (sysreg == 0xda21u) vm->fpsr = (uint32_t)v;
			}
		} else return a64_fault(vm, -28, vm->pc, insn);
		vm->pc = next_pc;
		return 0;
	}

	if ((op0 & 0x5u) == 0x4u) {
		uint32_t top = (insn >> 24) & 0x3fu;
		int is_vec = ((insn >> 26) & 1u) != 0u;

		/* AdvSIMD LD1R (load and replicate single structure to all lanes) */
		if (is_vec && ((insn & 0xbffff000u) == 0x0d40c000u || (insn & 0xbfe0f000u) == 0x0dc0c000u)) {
			uint32_t q = (insn >> 30) & 1u, post = (insn >> 23) & 1u;
			uint32_t size = (insn >> 10) & 3u, esz = 1u << size, bytes = q ? 16u : 8u;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
			uint64_t base = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, base, esz, 0);
			if (!hp) return a64_fault(vm, -34, base, insn);
			uint64_t val = a64_vread_elem(hp, 0u, esz);
			uint8_t tmp[16]; a64_zero(tmp, 16u);
			for (uint32_t off = 0u; off < bytes; off += esz) a64_vwrite_elem(tmp, off, esz, val);
			a64_copy(vm->v[rt], tmp, 16u);
			if (post) {
				uint64_t inc = (rm == 31u) ? (uint64_t)esz : a64_get_x(vm, rm);
				a64_set_xsp(vm, rn, base + inc, 1);
			}
			vm->pc = next_pc; return 0;
		}
		/* AdvSIMD LD1 / ST1 single-element lane {vt.b/h/s/d}[idx] (optional post-index) */
		if (is_vec && ((insn & 0xbfbf2000u) == 0x0d000000u || (insn & 0xbfa02000u) == 0x0d800000u)) {
			uint32_t q = (insn >> 30) & 1u, post = (insn >> 23) & 1u, l = (insn >> 22) & 1u;
			uint32_t opc3 = (insn >> 13) & 7u, sbit = (insn >> 12) & 1u, sz = (insn >> 10) & 3u;
			uint32_t esz = 0u, idx = 0u;
			if (opc3 == 0u) { esz = 1u; idx = (q << 3) | (sbit << 2) | sz; }
			else if (opc3 == 2u && (sz & 1u) == 0u) { esz = 2u; idx = (q << 2) | (sbit << 1) | (sz >> 1); }
			else if (opc3 == 4u && sz == 0u) { esz = 4u; idx = (q << 1) | sbit; }
			else if (opc3 == 4u && sz == 1u && sbit == 0u) { esz = 8u; idx = q; }
			if (esz != 0u && (idx + 1u) * esz <= 16u) {
				uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
				uint64_t base = a64_get_xsp(vm, rn);
				uint8_t *hp = a64_g2h(vm, base, esz, !l);
				if (!hp) return a64_fault(vm, -34, base, insn);
				if (l) a64_vwrite_elem(vm->v[rt], idx * esz, esz, a64_vread_elem(hp, 0u, esz));
				else a64_vwrite_elem(hp, 0u, esz, a64_vread_elem(vm->v[rt], idx * esz, esz));
				if (post) {
					uint64_t inc = (rm == 31u) ? (uint64_t)esz : a64_get_x(vm, rm);
					a64_set_xsp(vm, rn, base + inc, 1);
				}
				vm->pc = next_pc; return 0;
			}
		}
		/* AdvSIMD LD2R / LD3R / LD4R (load and replicate 2/3/4-element structure to all lanes) */
		if (is_vec && ((insn & 0xbffff000u) == 0x0d60c000u || (insn & 0xbfe0f000u) == 0x0de0c000u ||
		               (insn & 0xbffff000u) == 0x0d40e000u || (insn & 0xbfe0f000u) == 0x0dc0e000u ||
		               (insn & 0xbffff000u) == 0x0d60e000u || (insn & 0xbfe0f000u) == 0x0de0e000u)) {
			uint32_t q = (insn >> 30) & 1u, post = (insn >> 23) & 1u;
			uint32_t nregs = (((insn >> 13) & 1u) == 0u) ? 2u : (((insn >> 21) & 1u) ? 4u : 3u);
			uint32_t size = (insn >> 10) & 3u, esz = 1u << size, bytes = q ? 16u : 8u;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
			uint32_t total = esz * nregs;
			uint64_t base = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, base, total, 0);
			if (!hp) return a64_fault(vm, -34, base, insn);
			for (uint32_t k = 0u; k < nregs; k++) {
				uint64_t val = a64_vread_elem(hp, k * esz, esz);
				uint8_t tmp[16]; a64_zero(tmp, 16u);
				for (uint32_t off = 0u; off < bytes; off += esz) a64_vwrite_elem(tmp, off, esz, val);
				a64_copy(vm->v[(rt + k) & 31u], tmp, 16u);
			}
			if (post) {
				uint64_t inc = (rm == 31u) ? (uint64_t)total : a64_get_x(vm, rm);
				a64_set_xsp(vm, rn, base + inc, 1);
			}
			vm->pc = next_pc; return 0;
		}
		/* AdvSIMD LD2 / ST2 interleaved 2-register structures (opcode=0x8) */
		if (is_vec && ((insn & 0xbf9ff000u) == 0x0c008000u || (insn & 0xbf80f000u) == 0x0c808000u)) {
			uint32_t q = (insn >> 30) & 1u, l = (insn >> 22) & 1u, post = (insn >> 23) & 1u;
			uint32_t size = (insn >> 10) & 3u, esz = 1u << size, bytes = q ? 16u : 8u;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
			uint32_t total = bytes * 2u, n_elem = bytes / esz;
			uint64_t base = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, base, total, !l);
			if (!hp) return a64_fault(vm, -34, base, insn);
			if (l) {
				uint8_t t0[16], t1[16]; a64_zero(t0, 16u); a64_zero(t1, 16u);
				for (uint32_t i = 0u; i < n_elem; i++) {
					a64_copy(t0 + i * esz, hp + (i * 2u) * esz, esz);
					a64_copy(t1 + i * esz, hp + (i * 2u + 1u) * esz, esz);
				}
				a64_copy(vm->v[rt], t0, 16u);
				a64_copy(vm->v[(rt + 1u) & 31u], t1, 16u);
			} else {
				for (uint32_t i = 0u; i < n_elem; i++) {
					a64_copy(hp + (i * 2u) * esz, vm->v[rt] + i * esz, esz);
					a64_copy(hp + (i * 2u + 1u) * esz, vm->v[(rt + 1u) & 31u] + i * esz, esz);
				}
			}
			if (post) {
				uint64_t inc = (rm == 31u) ? (uint64_t)total : a64_get_x(vm, rm);
				a64_set_xsp(vm, rn, base + inc, 1);
			}
			vm->pc = next_pc; return 0;
		}
		/* AdvSIMD LD3 / ST3 interleaved 3-register structures (opcode=0x4) */
		if (is_vec && ((insn & 0xbf9ff000u) == 0x0c004000u || (insn & 0xbf80f000u) == 0x0c804000u)) {
			uint32_t q = (insn >> 30) & 1u, l = (insn >> 22) & 1u, post = (insn >> 23) & 1u;
			uint32_t size = (insn >> 10) & 3u, esz = 1u << size, bytes = q ? 16u : 8u;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
			uint32_t total = bytes * 3u, n_elem = bytes / esz;
			uint64_t base = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, base, total, !l);
			if (!hp) return a64_fault(vm, -34, base, insn);
			if (l) {
				uint8_t t[3][16]; a64_zero(t, sizeof(t));
				for (uint32_t i = 0u; i < n_elem; i++)
					for (uint32_t k = 0u; k < 3u; k++) a64_copy(t[k] + i * esz, hp + (i * 3u + k) * esz, esz);
				for (uint32_t k = 0u; k < 3u; k++) a64_copy(vm->v[(rt + k) & 31u], t[k], 16u);
			} else {
				for (uint32_t i = 0u; i < n_elem; i++)
					for (uint32_t k = 0u; k < 3u; k++) a64_copy(hp + (i * 3u + k) * esz, vm->v[(rt + k) & 31u] + i * esz, esz);
			}
			if (post) {
				uint64_t inc = (rm == 31u) ? (uint64_t)total : a64_get_x(vm, rm);
				a64_set_xsp(vm, rn, base + inc, 1);
			}
			vm->pc = next_pc; return 0;
		}
		/* AdvSIMD LD4 / ST4 interleaved 4-register structures (opcode=0x0) */
		if (is_vec && ((insn & 0xbf9ff000u) == 0x0c000000u || (insn & 0xbf80f000u) == 0x0c800000u)) {
			uint32_t q = (insn >> 30) & 1u, l = (insn >> 22) & 1u, post = (insn >> 23) & 1u;
			uint32_t size = (insn >> 10) & 3u, esz = 1u << size, bytes = q ? 16u : 8u;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
			uint32_t total = bytes * 4u, n_elem = bytes / esz;
			uint64_t base = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, base, total, !l);
			if (!hp) return a64_fault(vm, -34, base, insn);
			if (l) {
				uint8_t t[4][16]; a64_zero(t, sizeof(t));
				for (uint32_t i = 0u; i < n_elem; i++)
					for (uint32_t k = 0u; k < 4u; k++) a64_copy(t[k] + i * esz, hp + (i * 4u + k) * esz, esz);
				for (uint32_t k = 0u; k < 4u; k++) a64_copy(vm->v[(rt + k) & 31u], t[k], 16u);
			} else {
				for (uint32_t i = 0u; i < n_elem; i++)
					for (uint32_t k = 0u; k < 4u; k++) a64_copy(hp + (i * 4u + k) * esz, vm->v[(rt + k) & 31u] + i * esz, esz);
			}
			if (post) {
				uint64_t inc = (rm == 31u) ? (uint64_t)total : a64_get_x(vm, rm);
				a64_set_xsp(vm, rn, base + inc, 1);
			}
			vm->pc = next_pc; return 0;
		}
		/* AdvSIMD LD1/ST1 multiple structures (1..4 regs, imm or reg post-index) */
		if (is_vec && ((insn & 0xbf9f0000u) == 0x0c000000u || (insn & 0xbf800000u) == 0x0c800000u)) {
			uint32_t q = (insn >> 30) & 1u, l = (insn >> 22) & 1u, post = (insn >> 23) & 1u;
			uint32_t opc4 = (insn >> 12) & 0xfu, rn = (insn >> 5) & 31u, rt = insn & 31u, rm = (insn >> 16) & 31u;
			uint32_t nregs = (opc4 == 0x7u) ? 1u : (opc4 == 0xau) ? 2u : (opc4 == 0x6u) ? 3u : (opc4 == 0x2u) ? 4u : 0u;
			if (nregs == 0u) return a64_fault(vm, -35, vm->pc, insn);
			uint32_t rbytes = q ? 16u : 8u, total = nregs * rbytes;
			uint64_t base = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, base, total, !l);
			if (!hp) return a64_fault(vm, -34, base, insn);
			for (uint32_t r = 0u; r < nregs; r++) {
				uint32_t vr = (rt + r) & 31u;
				if (l) { a64_zero(vm->v[vr], 16u); a64_copy(vm->v[vr], hp + r * rbytes, rbytes); }
				else a64_copy(hp + r * rbytes, vm->v[vr], rbytes);
			}
			if (post) {
				uint64_t inc = (rm == 31u) ? (uint64_t)total : a64_get_x(vm, rm);
				a64_set_xsp(vm, rn, base + inc, 1);
			}
			vm->pc = next_pc; return 0;
		}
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
			else if (!is_vec && opc == 3u) { vm->pc = next_pc; return 0; } /* PRFM literal */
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
			int is_casp = ((insn >> 31) == 0u) && ((insn >> 23) & 1u) == 0u && ((insn >> 21) & 1u) == 1u && ((insn >> 10) & 0x1fu) == 0x1fu;
			int is_pair = !is_casp && ((insn >> 23) & 1u) == 0u && ((insn >> 21) & 1u) == 1u;
			uint32_t rs = (insn >> 16) & 31u, rt2 = (insn >> 10) & 31u, rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint64_t addr = a64_get_xsp(vm, rn);
			uint32_t casp_esz = ((insn >> 30) & 1u) ? 8u : 4u;
			uint32_t span = is_casp ? (casp_esz * 2u) : (is_pair ? (sz * 2u) : sz);
			uint8_t *hp = a64_g2h(vm, addr, span, !is_load || is_cas || is_casp);
			if (!hp) return a64_fault(vm, -33, addr, insn);
			a64_spin_lock(&sh_p->atomic_lock);
			if (is_casp) { /* LSE CASP / CASPA / CASPL / CASPAL (64-bit / 128-bit pair CAS) */
				uint64_t o0 = (casp_esz == 8u) ? a64_ld64(hp) : (uint64_t)a64_ld32(hp);
				uint64_t o1 = (casp_esz == 8u) ? a64_ld64(hp + 8u) : (uint64_t)a64_ld32(hp + 4u);
				uint64_t mask = (casp_esz == 8u) ? ~0ull : 0xffffffffull;
				uint64_t e0 = a64_get_x(vm, rs) & mask, e1 = a64_get_x(vm, (rs + 1u) & 31u) & mask;
				if ((o0 & mask) == e0 && (o1 & mask) == e1) {
					uint64_t n0 = a64_get_x(vm, rt), n1 = a64_get_x(vm, (rt + 1u) & 31u);
					if (casp_esz == 8u) { a64_st64(hp, n0); a64_st64(hp + 8u, n1); }
					else { a64_st32(hp, (uint32_t)n0); a64_st32(hp + 4u, (uint32_t)n1); }
					sh_p->excl_seq++;
				}
				a64_spin_unlock(&sh_p->atomic_lock);
				a64_set_x(vm, rs, o0, casp_esz == 8u);
				a64_set_x(vm, (rs + 1u) & 31u, o1, casp_esz == 8u);
				vm->pc = next_pc; return 0;
			}
			if (is_cas) {
				uint64_t oldv = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				uint64_t mask = (sz == 8u) ? ~0ull : ((1ull << (sz * 8u)) - 1ull);
				if ((oldv & mask) == (a64_get_x(vm, rs) & mask)) {
					uint64_t nv = a64_get_x(vm, rt);
					if (sz == 1u) hp[0] = (uint8_t)nv; else if (sz == 2u) a64_st16(hp, (uint16_t)nv);
					else if (sz == 4u) a64_st32(hp, (uint32_t)nv); else a64_st64(hp, nv);
					sh_p->excl_seq++;
				}
				a64_spin_unlock(&sh_p->atomic_lock);
				a64_set_x(vm, rs, oldv, size == 3u);
				vm->pc = next_pc; return 0;
			}
			if (is_pair) { /* LDXP / LDAXP / STXP / STLXP */
				if (is_load) {
					if (size == 3u) { a64_set_x(vm, rt, a64_ld64(hp), 1); a64_set_x(vm, rt2, a64_ld64(hp + 8), 1); }
					else { a64_set_x(vm, rt, a64_ld32(hp), 0); a64_set_x(vm, rt2, a64_ld32(hp + 4), 0); }
					vm->excl_valid = 1u; vm->excl_addr = addr; vm->excl_seq = sh_p->excl_seq;
				} else {
					int do_st = (vm->excl_valid && vm->excl_addr == addr && vm->excl_seq == sh_p->excl_seq);
					if (do_st) {
						if (size == 3u) { a64_st64(hp, a64_get_x(vm, rt)); a64_st64(hp + 8, a64_get_x(vm, rt2)); }
						else { a64_st32(hp, (uint32_t)a64_get_x(vm, rt)); a64_st32(hp + 4, (uint32_t)a64_get_x(vm, rt2)); }
						sh_p->excl_seq++;
					}
					a64_set_x(vm, rs, do_st ? 0ull : 1ull, 0); vm->excl_valid = 0u;
				}
				a64_spin_unlock(&sh_p->atomic_lock);
				vm->pc = next_pc; return 0;
			}
			int is_excl = ((insn >> 23) & 1u) == 0u;
			if (is_load) {
				uint64_t v = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				a64_set_x(vm, rt, v, size == 3u);
				if (is_excl) { vm->excl_valid = 1u; vm->excl_addr = addr; vm->excl_seq = sh_p->excl_seq; }
			} else {
				uint64_t v = a64_get_x(vm, rt);
				int do_st = !is_excl || (vm->excl_valid && vm->excl_addr == addr && vm->excl_seq == sh_p->excl_seq);
				if (do_st) {
					if (sz == 1u) hp[0] = (uint8_t)v; else if (sz == 2u) a64_st16(hp, (uint16_t)v);
					else if (sz == 4u) a64_st32(hp, (uint32_t)v); else a64_st64(hp, v);
					sh_p->excl_seq++;
				}
				if (is_excl) { a64_set_x(vm, rs, do_st ? 0ull : 1ull, 0); vm->excl_valid = 0u; }
			}
			a64_spin_unlock(&sh_p->atomic_lock);
			vm->pc = next_pc; return 0;
		}
		if (!is_vec && (insn & 0xff200400u) == 0xf8200400u) { /* ARMv8.3 LDRAA / LDRAB (QARMA-64 verified) */
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, w = (insn >> 11) & 1u;
			uint32_t key_id = ((insn >> 23) & 1u) ? A64_PAC_KEY_DB : A64_PAC_KEY_DA;
			uint32_t imm10 = (((insn >> 22) & 1u) << 9) | ((insn >> 12) & 0x1ffu);
			int64_t off = a64_sext((uint64_t)imm10, 10u) << 3;
			uint64_t base = a64_pac_auth(&sh_p->pac_keys, a64_get_xsp(vm, rn), 0ull, key_id);
			if ((base >> 48) != 0ull) return a64_fault(vm, -21, base, insn);
			uint64_t addr = (uint64_t)((int64_t)base + off);
			uint8_t *hp = a64_g2h(vm, addr, 8u, 0);
			if (!hp) return a64_fault(vm, -34, addr, insn);
			a64_set_x(vm, rt, a64_ld64(hp), 1);
			if (w) a64_set_xsp(vm, rn, addr, 1);
			vm->pc = next_pc; return 0;
		}
		if (!is_vec && (insn & 0x3ffffc00u) == 0x38bfc000u) { /* ARMv8.3 RCpc LDAPRB / LDAPRH / LDAPR */
			uint32_t size = (insn >> 30) & 3u, sz = 1u << size;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint64_t addr = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, addr, sz, 0);
			if (!hp) return a64_fault(vm, -33, addr, insn);
			a64_spin_lock(&sh_p->atomic_lock);
			uint64_t v = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
			a64_spin_unlock(&sh_p->atomic_lock);
			a64_set_x(vm, rt, v, size == 3u);
			vm->pc = next_pc; return 0;
		}
		if (!is_vec && (insn & 0x3f200c00u) == 0x38200000u) {
			/* LSE atomics: LDADD/LDCLR/LDEOR/LDSET/LDSMAX/LDSMIN/LDUMAX/LDUMIN/SWP */
			uint32_t size = (insn >> 30) & 3u, sz = 1u << size, opc = (insn >> 12) & 7u;
			uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint8_t *hp = a64_g2h(vm, a64_get_xsp(vm, rn), sz, 1);
			if (!hp) return a64_fault(vm, -33, a64_get_xsp(vm, rn), insn);
			a64_spin_lock(&sh_p->atomic_lock);
			uint64_t oldv = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
			uint64_t val = a64_get_x(vm, rm);
			uint64_t mask = (sz == 8u) ? ~0ull : ((1ull << (sz * 8u)) - 1ull);
			uint64_t nv;
			if ((insn >> 15) & 1u) nv = val;
			else if (opc == 0u) nv = oldv + val;
			else if (opc == 1u) nv = oldv & ~val;
			else if (opc == 2u) nv = oldv ^ val;
			else if (opc == 3u) nv = oldv | val;
			else if (opc == 4u) { int64_t a = (int64_t)a64_sext(oldv, sz * 8u), b = (int64_t)a64_sext(val, sz * 8u); nv = (uint64_t)((a > b) ? a : b); }
			else if (opc == 5u) { int64_t a = (int64_t)a64_sext(oldv, sz * 8u), b = (int64_t)a64_sext(val, sz * 8u); nv = (uint64_t)((a < b) ? a : b); }
			else if (opc == 6u) nv = ((oldv & mask) > (val & mask)) ? oldv : val;
			else nv = ((oldv & mask) < (val & mask)) ? oldv : val;
			if (sz == 1u) hp[0] = (uint8_t)nv; else if (sz == 2u) a64_st16(hp, (uint16_t)nv);
			else if (sz == 4u) a64_st32(hp, (uint32_t)nv); else a64_st64(hp, nv);
			sh_p->excl_seq++;
			a64_spin_unlock(&sh_p->atomic_lock);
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
				uint32_t op_hi = (insn >> 16) & 0x1fu;
				uint64_t v = a64_get_x(vm, rn), res = 0ull;
				if (is64 && op_hi == 1u && opcode2 <= 0x11u) {
					/* ARMv8.3-A cryptographic QARMA-64 PAC / AUT / XPAC (0xdac1____) */
					uint64_t ptr = a64_get_x(vm, rd);
					uint64_t mod = (opcode2 >= 0x08u) ? 0ull : a64_get_xsp(vm, rn);
					if (opcode2 <= 0x03u) res = a64_pac_sign(&sh_p->pac_keys, ptr, mod, opcode2);
					else if (opcode2 <= 0x07u) res = a64_pac_auth(&sh_p->pac_keys, ptr, mod, opcode2 - 4u);
					else if (opcode2 <= 0x0bu) res = a64_pac_sign(&sh_p->pac_keys, ptr, 0ull, opcode2 - 8u);
					else if (opcode2 <= 0x0fu) res = a64_pac_auth(&sh_p->pac_keys, ptr, 0ull, opcode2 - 12u);
					else res = ptr & A64_PAC_ADDR_MASK; /* XPACI / XPACD */
				}
				else if (op_hi != 0u) return a64_fault(vm, -40, vm->pc, insn);
				else if (opcode2 == 0x0u) { uint32_t bits = is64 ? 64u : 32u; for (uint32_t i = 0u; i < bits; i++) res = (res << 1) | ((v >> i) & 1ull); }
				else if (opcode2 == 0x1u) res = is64 ? (((v & 0x00ff00ff00ff00ffull) << 8) | ((v >> 8) & 0x00ff00ff00ff00ffull)) : (uint64_t)((((uint32_t)v & 0x00ff00ffu) << 8) | (((uint32_t)v >> 8) & 0x00ff00ffu));
				else if (opcode2 == 0x2u) { res = (uint64_t)(((v & 0xffu) << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | ((v >> 24) & 0xffu)); if (is64) { uint64_t hi = v >> 32; res |= (((hi & 0xffu) << 24) | ((hi & 0xff00u) << 8) | ((hi >> 8) & 0xff00u) | ((hi >> 24) & 0xffu)) << 32; } }
				else if (opcode2 == 0x3u) { for (uint32_t i = 0u; i < 8u; i++) res = (res << 8) | ((v >> (i * 8u)) & 0xffull); }
				else if (opcode2 == 0x4u) res = is64 ? a64_fp_clz64(v) : (a64_fp_clz64((uint64_t)(uint32_t)v) - 32u);
				else if (opcode2 == 0x5u) { uint64_t top = is64 ? (v >> 63) : ((v >> 31) & 1ull); uint64_t x = top ? ~v : v; res = (is64 ? a64_fp_clz64(x) : (a64_fp_clz64((uint64_t)(uint32_t)x) - 32u)) - 1u; }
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
				else if (opcode2 == 0x0cu && is64) res = a64_pac_ga(&sh_p->pac_keys, a, a64_get_xsp(vm, rm)); /* PACGA */
				else if (opcode2 >= 0x10u && opcode2 <= 0x17u) {
					uint32_t szb = 1u << (opcode2 & 3u);
					res = (uint64_t)a64_crc32_step((uint32_t)a, b, szb, (opcode2 >= 0x14u));
					a64_set_x(vm, rd, res, 0); vm->pc = next_pc; return 0;
				}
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

static inline int a64_step(struct arm64_vm *vm) {
	uint8_t *ip = a64_g2h(vm, vm->pc, 4u, 0);
	if (!ip) return a64_fault(vm, -20, vm->pc, 0u);
	return a64_step_insn(vm, a64_ld32(ip));
}

static inline int a64_run_until_halt(struct arm64_vm *vm) {
	struct arm64_shared *sh = a64_sh(vm);
	uint64_t pc_base = 0ull, pc_end = 0ull;
	uint8_t *pc_host = (uint8_t *)0;
	uint32_t pc_ep = 0u;
	uint64_t stk_base = 0ull, stk_end = 0ull;
	uint8_t *stk_host = (uint8_t *)0;
	uint32_t stk_ep = 0u;
	uint64_t d0_base = 0ull, d0_end = 0ull;
	uint8_t *d0_host = (uint8_t *)0;
	uint32_t d0_prot = 0u, d0_ep = 0u;
	uint64_t d1_base = 0ull, d1_end = 0ull;
	uint8_t *d1_host = (uint8_t *)0;
	uint32_t d1_prot = 0u, d1_ep = 0u;
	uint64_t pc = vm->pc;
	uint64_t steps = vm->steps;
	uint64_t max_steps = vm->max_steps;
	while (!vm->halted) {
		if (__builtin_expect(steps >= max_steps, 0)) { vm->pc = pc; vm->steps = steps; return a64_fault(vm, -99, pc, 0u); }
		if (__builtin_expect((pc >> 48) != 0ull, 0)) pc = a64_strip_pac(vm, pc);
		if (__builtin_expect(pc == A64_RET_SENTINEL, 0)) { vm->pc = pc; vm->steps = steps; return 0; }
		uint32_t ep = sh->vm_epoch;
		if (__builtin_expect(ep != pc_ep || ep == 0u || pc < pc_base || pc + 4ull > pc_end, 0)) {
			vm->pc = pc; vm->steps = steps;
			uint8_t *hp = a64_g2h(vm, pc, 4u, 0);
			if (!hp) return a64_fault(vm, -20, pc, 0u);
			pc_base = vm->last_vmaddr;
			pc_end = pc_base + vm->last_vmsize;
			pc_host = vm->last_host;
			pc_ep = vm->last_epoch;
			ep = pc_ep;
		}
		uint32_t insn = a64_ld32(pc_host + (size_t)(pc - pc_base));
		/* Fast-path top hot AArch64 instructions without entering giant decode cascade */
		if ((insn & 0x7c000000u) == 0x14000000u) { /* B / BL */
			steps++;
			if (insn >> 31) vm->x[30] = pc + 4ull;
			pc = (uint64_t)((int64_t)pc + ((int64_t)a64_sext(insn & 0x03ffffffu, 26u) << 2));
			continue;
		}
		if (insn == 0xd65f03c0u) { /* RET x30 */
			steps++;
			pc = vm->x[30];
			continue;
		}
		if ((insn & 0xfe000010u) == 0x54000000u) { /* B.cond */
			steps++;
			if (a64_cond(vm->nzcv, insn & 0xfu))
				pc = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
			else pc += 4ull;
			continue;
		}
		if ((insn & 0x7e000000u) == 0x34000000u) { /* CBZ / CBNZ */
			steps++;
			uint32_t rt = insn & 31u;
			uint64_t v = (rt == 31u) ? 0ull : ((insn >> 31) ? vm->x[rt] : (uint64_t)(uint32_t)vm->x[rt]);
			if ((v != 0ull) == (((insn >> 24) & 1u) != 0u))
				pc = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
			else pc += 4ull;
			continue;
		}
		if ((insn & 0x7e000000u) == 0x36000000u) { /* TBZ / TBNZ */
			steps++;
			uint32_t bit = ((insn >> 31) << 5) | ((insn >> 19) & 31u);
			uint32_t rt = insn & 31u;
			uint64_t v = (rt < 31u) ? vm->x[rt] : 0ull;
			if ((((v >> bit) & 1ull) != 0ull) == (((insn >> 24) & 1u) != 0u))
				pc = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x3fffu, 14u) << 2));
			else pc += 4ull;
			continue;
		}
		if ((insn & 0xffe0ffe0u) == 0xaa0003e0u) { /* MOV Xd, Xm */
			uint32_t rd = insn & 31u, rm = (insn >> 16) & 31u;
			steps++;
			if (rd < 31u) vm->x[rd] = (rm < 31u) ? vm->x[rm] : 0ull;
			pc += 4ull;
			continue;
		}
		if ((insn & 0xbf800000u) == 0x91000000u) { /* ADD/SUB Xd|SP, Xn|SP, #imm12{,lsl #12} */
			uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t imm = (uint64_t)((insn >> 10) & 0xfffu) << (((insn >> 22) & 1u) ? 12u : 0u);
			uint64_t a = (rn == 31u) ? vm->sp : vm->x[rn];
			uint64_t r = ((insn >> 30) & 1u) ? (a - imm) : (a + imm);
			steps++;
			if (rd == 31u) vm->sp = r; else vm->x[rd] = r;
			pc += 4ull;
			continue;
		}
		if ((insn & 0x3f800000u) == 0x31000000u) { /* ADDS/SUBS imm (incl. CMP Xn/Wn, #imm) */
			uint32_t is64 = (insn >> 31) & 1u, is_sub = (insn >> 30) & 1u;
			uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t imm = (uint64_t)((insn >> 10) & 0xfffu) << (((insn >> 22) & 1u) ? 12u : 0u);
			uint64_t a = (rn == 31u) ? vm->sp : vm->x[rn];
			uint64_t r = a64_addsub(a, imm, (int)is_sub, (int)is64, is_sub, 1, &vm->nzcv);
			steps++;
			if (rd < 31u) vm->x[rd] = is64 ? r : (uint64_t)(uint32_t)r;
			pc += 4ull;
			continue;
		}
		if ((insn & 0x3fe0fc00u) == 0x0b000000u) { /* ADD/SUB Rd, Rn, Rm (non-flag, shift=0) */
			uint32_t is64 = (insn >> 31) & 1u, is_sub = (insn >> 30) & 1u;
			uint32_t rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u;
			uint64_t a = (rn < 31u) ? vm->x[rn] : 0ull, b = (rm < 31u) ? vm->x[rm] : 0ull;
			uint64_t r = is_sub ? (a - b) : (a + b);
			steps++;
			if (rd < 31u) vm->x[rd] = is64 ? r : (uint64_t)(uint32_t)r;
			pc += 4ull;
			continue;
		}
		if ((insn & 0x9f000000u) == 0x90000000u) { /* ADRP */
			uint32_t rd = insn & 31u;
			uint64_t imm = a64_sext((((insn >> 5) & 0x7ffffu) << 2) | ((insn >> 29) & 0x3u), 21u);
			steps++;
			if (rd < 31u) vm->x[rd] = (pc & ~0xfffull) + (imm << 12);
			pc += 4ull;
			continue;
		}
		if ((insn & 0xff000000u) == 0x58000000u) { /* LDR Xt, literal */
			uint64_t addr = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
			uint8_t *hp = (uint8_t *)0;
			if (addr >= pc_base && addr + 8ull <= pc_end && ep == pc_ep) hp = pc_host + (size_t)(addr - pc_base);
			else if (d0_ep == ep && addr >= d0_base && addr + 8ull <= d0_end) hp = d0_host + (size_t)(addr - d0_base);
			else if (d1_ep == ep && addr >= d1_base && addr + 8ull <= d1_end) hp = d1_host + (size_t)(addr - d1_base);
			else {
				vm->pc = pc; vm->steps = steps;
				hp = a64_g2h(vm, addr, 8u, 0);
				if (!hp) return a64_fault(vm, -34, addr, insn);
				d1_base = d0_base; d1_end = d0_end; d1_host = d0_host; d1_prot = d0_prot; d1_ep = d0_ep;
				d0_base = vm->last_vmaddr; d0_end = d0_base + vm->last_vmsize; d0_host = vm->last_host; d0_prot = vm->last_prot; d0_ep = vm->last_epoch;
			}
			steps++;
			uint32_t rt = insn & 31u;
			if (rt < 31u) vm->x[rt] = a64_ld64(hp);
			pc += 4ull;
			continue;
		}
		if ((insn & 0xfe000000u) == 0xa8000000u && ((insn >> 23) & 3u) != 0u) { /* LDP/STP 64-bit post/off/pre */
			uint32_t mode = (insn >> 23) & 3u, is_ld = (insn >> 22) & 1u;
			int64_t imm = (int64_t)a64_sext((insn >> 15) & 0x7fu, 7u) << 3;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rt2 = (insn >> 10) & 31u;
			uint64_t base = (rn == 31u) ? vm->sp : vm->x[rn];
			uint64_t addr = (mode == 1u) ? base : (uint64_t)((int64_t)base + imm);
			uint8_t *hp = (uint8_t *)0;
			if (rn == 31u && stk_ep == ep && addr >= stk_base && addr + 16ull <= stk_end) {
				hp = stk_host + (size_t)(addr - stk_base);
			} else if (d0_ep == ep && addr >= d0_base && addr + 16ull <= d0_end && (is_ld || (d0_prot & 2u))) {
				hp = d0_host + (size_t)(addr - d0_base);
			} else if (d1_ep == ep && addr >= d1_base && addr + 16ull <= d1_end && (is_ld || (d1_prot & 2u))) {
				hp = d1_host + (size_t)(addr - d1_base);
			} else if (stk_ep == ep && addr >= stk_base && addr + 16ull <= stk_end) {
				hp = stk_host + (size_t)(addr - stk_base);
			} else {
				vm->pc = pc; vm->steps = steps;
				hp = a64_g2h(vm, addr, 16u, !is_ld);
				if (!hp) return a64_fault(vm, -34, addr, insn);
				if (rn == 31u) { stk_base = vm->last_vmaddr; stk_end = stk_base + vm->last_vmsize; stk_host = vm->last_host; stk_ep = vm->last_epoch; }
				else {
					d1_base = d0_base; d1_end = d0_end; d1_host = d0_host; d1_prot = d0_prot; d1_ep = d0_ep;
					d0_base = vm->last_vmaddr; d0_end = d0_base + vm->last_vmsize; d0_host = vm->last_host; d0_prot = vm->last_prot; d0_ep = vm->last_epoch;
				}
			}
			steps++;
			if (is_ld) {
				uint64_t v1 = a64_ld64(hp), v2 = a64_ld64(hp + 8);
				if (mode == 1u || mode == 3u) { uint64_t wb = (uint64_t)((int64_t)base + imm); if (rn == 31u) vm->sp = wb; else vm->x[rn] = wb; }
				if (rt < 31u) vm->x[rt] = v1;
				if (rt2 < 31u) vm->x[rt2] = v2;
			} else {
				a64_st64(hp, (rt < 31u) ? vm->x[rt] : 0ull);
				a64_st64(hp + 8, (rt2 < 31u) ? vm->x[rt2] : 0ull);
				if (mode == 1u || mode == 3u) { uint64_t wb = (uint64_t)((int64_t)base + imm); if (rn == 31u) vm->sp = wb; else vm->x[rn] = wb; }
			}
			pc += 4ull;
			continue;
		}
		if ((insn & 0x3f800000u) == 0x39000000u) { /* LDRB/STRB, LDRH/STRH, LDR/STR 32/64 unsigned imm */
			uint32_t sz_log = insn >> 30;
			uint32_t sz = 1u << sz_log;
			uint32_t is_ld = (insn >> 22) & 1u;
			uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
			uint64_t addr = ((rn == 31u) ? vm->sp : vm->x[rn]) + ((uint64_t)((insn >> 10) & 0xfffu) << sz_log);
			uint8_t *hp = (uint8_t *)0;
			if (rn == 31u && stk_ep == ep && addr >= stk_base && addr + sz <= stk_end) {
				hp = stk_host + (size_t)(addr - stk_base);
			} else if (d0_ep == ep && addr >= d0_base && addr + sz <= d0_end && (is_ld || (d0_prot & 2u))) {
				hp = d0_host + (size_t)(addr - d0_base);
			} else if (d1_ep == ep && addr >= d1_base && addr + sz <= d1_end && (is_ld || (d1_prot & 2u))) {
				hp = d1_host + (size_t)(addr - d1_base);
			} else if (stk_ep == ep && addr >= stk_base && addr + sz <= stk_end) {
				hp = stk_host + (size_t)(addr - stk_base);
			} else {
				vm->pc = pc; vm->steps = steps;
				hp = a64_g2h(vm, addr, sz, !is_ld);
				if (!hp) return a64_fault(vm, -34, addr, insn);
				if (rn == 31u) { stk_base = vm->last_vmaddr; stk_end = stk_base + vm->last_vmsize; stk_host = vm->last_host; stk_ep = vm->last_epoch; }
				else {
					d1_base = d0_base; d1_end = d0_end; d1_host = d0_host; d1_prot = d0_prot; d1_ep = d0_ep;
					d0_base = vm->last_vmaddr; d0_end = d0_base + vm->last_vmsize; d0_host = vm->last_host; d0_prot = vm->last_prot; d0_ep = vm->last_epoch;
				}
			}
			steps++;
			if (is_ld) {
				if (rt < 31u) {
					vm->x[rt] = (sz_log == 3u) ? a64_ld64(hp) : (sz_log == 2u) ? (uint64_t)a64_ld32(hp)
					          : (sz_log == 1u) ? (uint64_t)a64_ld16(hp) : (uint64_t)hp[0];
				}
			} else {
				uint64_t v = (rt < 31u) ? vm->x[rt] : 0ull;
				if (sz_log == 3u) a64_st64(hp, v);
				else if (sz_log == 2u) a64_st32(hp, (uint32_t)v);
				else if (sz_log == 1u) a64_st16(hp, (uint16_t)v);
				else hp[0] = (uint8_t)v;
			}
			pc += 4ull;
			continue;
		}
		if ((insn & 0xffe0fc00u) == 0x9b007c00u) { /* MUL Xd, Xn, Xm */
			uint32_t rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u;
			steps++;
			if (rd < 31u) vm->x[rd] = ((rn < 31u) ? vm->x[rn] : 0ull) * ((rm < 31u) ? vm->x[rm] : 0ull);
			pc += 4ull;
			continue;
		}
		if ((insn & 0xffe0fc00u) == 0x9bc07c00u) { /* UMULH Xd, Xn, Xm */
			uint32_t rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u;
			uint64_t hi = 0ull, lo = 0ull;
			a64_u64_mul128((rn < 31u) ? vm->x[rn] : 0ull, (rm < 31u) ? vm->x[rm] : 0ull, &hi, &lo);
			steps++;
			if (rd < 31u) vm->x[rd] = hi;
			pc += 4ull;
			continue;
		}
		if ((insn & 0xbfe0fc00u) == 0xab000000u) { /* ADDS/SUBS Xd, Xn, Xm (shift=0) */
			uint32_t is_sub = (insn >> 30) & 1u;
			uint32_t rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u;
			uint64_t r = a64_addsub((rn < 31u) ? vm->x[rn] : 0ull, (rm < 31u) ? vm->x[rm] : 0ull, (int)is_sub, 1, is_sub, 1, &vm->nzcv);
			steps++;
			if (rd < 31u) vm->x[rd] = r;
			pc += 4ull;
			continue;
		}
		if ((insn & 0xffe0fc00u) == 0x9a000000u) { /* ADC Xd, Xn, Xm */
			uint32_t rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u;
			uint64_t r = ((rn < 31u) ? vm->x[rn] : 0ull) + ((rm < 31u) ? vm->x[rm] : 0ull) + ((vm->nzcv & A64_NZCV_C) ? 1ull : 0ull);
			steps++;
			if (rd < 31u) vm->x[rd] = r;
			pc += 4ull;
			continue;
		}
		if ((insn & 0x9fe0fc00u) == 0x8a000000u && ((insn >> 29) & 3u) != 3u) { /* AND/ORR/EOR Xd, Xn, Xm (shift=0, N=0) */
			uint32_t opc = (insn >> 29) & 3u, rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u;
			uint64_t a = (rn < 31u) ? vm->x[rn] : 0ull, b = (rm < 31u) ? vm->x[rm] : 0ull;
			steps++;
			if (rd < 31u) vm->x[rd] = (opc == 0u) ? (a & b) : (opc == 1u) ? (a | b) : (a ^ b);
			pc += 4ull;
			continue;
		}
		if ((insn & 0xffe00000u) == 0x93c00000u) { /* EXTR/ROR Xd, Xn, Xm, #imms */
			uint32_t rm = (insn >> 16) & 31u, imms = (insn >> 10) & 0x3fu, rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t a = (rn < 31u) ? vm->x[rn] : 0ull, b = (rm < 31u) ? vm->x[rm] : 0ull;
			steps++;
			if (rd < 31u) vm->x[rd] = (imms == 0u) ? b : ((b >> imms) | (a << (64u - imms)));
			pc += 4ull;
			continue;
		}
		if ((insn & 0xffc00000u) == 0xd3400000u) { /* UBFM 64-bit (LSL/LSR imm) */
			uint32_t immr = (insn >> 16) & 0x3fu, imms = (insn >> 10) & 0x3fu, rn = (insn >> 5) & 31u, rd = insn & 31u;
			uint64_t s = (rn < 31u) ? vm->x[rn] : 0ull;
			steps++;
			if (rd < 31u) vm->x[rd] = (imms == 63u) ? (s >> immr) : a64_bfm(vm->x[rd], s, 2u, immr, imms, 1);
			pc += 4ull;
			continue;
		}
		if ((insn & 0xffe00800u) == 0x9a800000u) { /* CSEL/CSINC Xd, Xn, Xm, cond */
			uint32_t rn = (insn >> 5) & 31u, rm = (insn >> 16) & 31u, rd = insn & 31u, o2 = (insn >> 10) & 1u;
			uint64_t r = a64_cond(vm->nzcv, (insn >> 12) & 0xfu)
			    ? ((rn < 31u) ? vm->x[rn] : 0ull)
			    : (o2 ? (((rm < 31u) ? vm->x[rm] : 0ull) + 1ull) : ((rm < 31u) ? vm->x[rm] : 0ull));
			steps++;
			if (rd < 31u) vm->x[rd] = r;
			pc += 4ull;
			continue;
		}
		if ((insn & 0xfffffc1fu) == 0xd61f0000u) { /* BR Xn */
			uint32_t rn = (insn >> 5) & 31u;
			steps++;
			pc = (rn < 31u) ? vm->x[rn] : 0ull;
			continue;
		}
		vm->pc = pc; vm->steps = steps;
		int rc = a64_step_insn(vm, insn);
		steps = vm->steps;
		if (__builtin_expect(rc != 0, 0)) return rc;
		pc = vm->pc;
	}
	vm->pc = pc; vm->steps = steps;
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
	int rc = a64_run_until_halt(vm);
	if (rc == 0 && !vm->halted && vm->fault_code == 0 && vm->pc == A64_RET_SENTINEL) {
		vm->exit_code = (int)(vm->x[0] & 0xffull);
		vm->halted = 1;
		return vm->exit_code;
	}
	return rc;
}

#endif /* ARM64RUN_VM_H */
