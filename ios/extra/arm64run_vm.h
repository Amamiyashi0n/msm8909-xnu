#ifndef ARM64RUN_VM_H
#define ARM64RUN_VM_H

/*
 * Freestanding, alignment-safe AArch64 (ARMv8-A) userland interpreter and
 * Mach-O-64 (MH_MAGIC_64 / CPU_TYPE_ARM64) loader for 32-bit ARMv7k hosts.
 * Zero host OS headers or inline asm required: usable both on bare-metal XNU
 * (/extra/arm64run, 0-blx) and in Linux host-side unit tests.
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

#define A64_MH_MAGIC_64       0xfeedfacfu
#define A64_CPU_TYPE_ARM64    0x0100000cu
#define A64_MH_EXECUTE        2u
#define A64_LC_SEGMENT_64     0x19u
#define A64_LC_UNIXTHREAD     0x05u
#define A64_LC_BUILD_VERSION  0x32u
#define A64_LC_MAIN           0x80000028u
#define A64_PLATFORM_IOS      2u
#define A64_ARM_THREAD_STATE64 6u

#define A64_MAX_SEGS          16u
#define A64_STACK_BASE        0x0000007000000000ull
#define A64_STACK_SIZE        0x00010000u /* 64 KB */
#define A64_MMAP_BASE         0x0000006000000000ull
#define A64_DEFAULT_MAX_STEPS 50000000ull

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
};

struct arm64_vm {
	uint64_t x[31];
	uint64_t sp;
	uint64_t pc;
	uint64_t tpidr_el0;
	uint32_t nzcv;
	uint32_t excl_valid;
	uint64_t excl_addr;
	struct arm64_seg segs[A64_MAX_SEGS];
	uint32_t nsegs;
	uint8_t *mmap_pool;
	uint32_t mmap_cap;
	uint32_t mmap_used;
	uint32_t has_build_ver;
	uint32_t bv_platform;
	uint32_t bv_minos;
	uint32_t bv_sdk;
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

static inline void a64_zero(void *p, size_t n) {
	uint8_t *b = (uint8_t *)p;
	for (size_t i = 0; i < n; i++) b[i] = 0u;
}
static inline void a64_copy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0; i < n; i++) d[i] = s[i];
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
	p[0] = (uint8_t)(v & 0xffu);
	p[1] = (uint8_t)(v >> 8);
}
static inline void a64_st32(uint8_t *p, uint32_t v) {
	p[0] = (uint8_t)(v & 0xffu);
	p[1] = (uint8_t)((v >> 8) & 0xffu);
	p[2] = (uint8_t)((v >> 16) & 0xffu);
	p[3] = (uint8_t)((v >> 24) & 0xffu);
}
static inline void a64_st64(uint8_t *p, uint64_t v) {
	a64_st32(p, (uint32_t)(v & 0xffffffffull));
	a64_st32(p + 4, (uint32_t)(v >> 32));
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
	if (!vm->mmap_pool || alen == 0ull || alen > (uint64_t)(vm->mmap_cap - vm->mmap_used)) {
		return (uint64_t)-1;
	}
	if (vm->nsegs >= A64_MAX_SEGS) return (uint64_t)-1;
	uint64_t base = A64_MMAP_BASE + (uint64_t)vm->mmap_used;
	uint8_t *host = vm->mmap_pool + vm->mmap_used;
	a64_zero(host, (size_t)alen);
	vm->mmap_used += (uint32_t)alen;
	struct arm64_seg *s = &vm->segs[vm->nsegs++];
	s->vmaddr = base;
	s->vmsize = alen;
	s->prot = 3u;
	s->host = host;
	return base;
}

static inline uint64_t a64_get_x(const struct arm64_vm *vm, uint32_t r) {
	return (r == 31u) ? 0ull : vm->x[r];
}
static inline uint64_t a64_get_xsp(const struct arm64_vm *vm, uint32_t r) {
	return (r == 31u) ? vm->sp : vm->x[r];
}
static inline void a64_set_x(struct arm64_vm *vm, uint32_t r, uint64_t v, int is64) {
	if (r == 31u) return;
	vm->x[r] = is64 ? v : (uint64_t)(uint32_t)v;
}
static inline void a64_set_xsp(struct arm64_vm *vm, uint32_t r, uint64_t v, int is64) {
	if (r == 31u) vm->sp = is64 ? v : (uint64_t)(uint32_t)v;
	else vm->x[r] = is64 ? v : (uint64_t)(uint32_t)v;
}

static inline int a64_cond(uint32_t nzcv, uint32_t cond) {
	int n = (nzcv & A64_NZCV_N) != 0u;
	int z = (nzcv & A64_NZCV_Z) != 0u;
	int c = (nzcv & A64_NZCV_C) != 0u;
	int v = (nzcv & A64_NZCV_V) != 0u;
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
	uint64_t res;
	if (!is64) {
		uint32_t ua = (uint32_t)a;
		uint32_t ub = sub ? ~(uint32_t)b : (uint32_t)b;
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
		res = (uint64_t)r32;
	} else {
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
		res = r64;
	}
	return res;
}

static inline uint64_t a64_logic_flags(uint64_t r, int is64, uint32_t *nzcv) {
	uint32_t fl = 0u;
	if (is64) {
		if (r >> 63) fl |= A64_NZCV_N;
		if (r == 0ull) fl |= A64_NZCV_Z;
	} else {
		uint32_t r32 = (uint32_t)r;
		if (r32 & 0x80000000u) fl |= A64_NZCV_N;
		if (r32 == 0u) fl |= A64_NZCV_Z;
		r = (uint64_t)r32;
	}
	*nzcv = fl;
	return r;
}

/* Exact ARMv8-A DecodeBitMasks(N, imms, immr, immediate, &wmask, &tmask) */
static inline int a64_decode_bitmasks(uint32_t N, uint32_t imms, uint32_t immr, uint32_t datasize, uint64_t *wmask_out, uint64_t *tmask_out) {
	uint32_t x = (N << 6) | ((~imms) & 0x3fu);
	int len = -1;
	for (int b = 6; b >= 1; b--) {
		if ((x >> b) & 1u) { len = b; break; }
	}
	if (len < 1) return -1;
	uint32_t levels = (1u << len) - 1u;
	uint32_t S = imms & levels;
	uint32_t R = immr & levels;
	uint32_t esize = 1u << len;
	if (esize > datasize || S == levels) return -1;
	uint32_t diff = (S - R) & levels;
	uint64_t welem = (S + 1u >= 64u) ? ~0ull : ((1ull << (S + 1u)) - 1ull);
	uint64_t telem = (diff + 1u >= 64u) ? ~0ull : ((1ull << (diff + 1u)) - 1ull);
	uint64_t emask = (esize >= 64u) ? ~0ull : ((1ull << esize) - 1ull);
	uint64_t wrot = ((welem >> R) | (welem << (esize - R))) & emask;
	uint64_t wmask = 0ull, tmask = 0ull;
	for (uint32_t off = 0u; off < datasize; off += esize) {
		wmask |= wrot << off;
		tmask |= telem << off;
	}
	if (datasize == 32u) {
		wmask &= 0xffffffffull;
		tmask &= 0xffffffffull;
	}
	*wmask_out = wmask;
	*tmask_out = tmask;
	return 0;
}

static inline uint64_t a64_extend_reg(uint64_t val, uint32_t opt, uint32_t shift) {
	switch (opt & 7u) {
	case 0: val = (uint64_t)(uint8_t)val; break;
	case 1: val = (uint64_t)(uint16_t)val; break;
	case 2: val = (uint64_t)(uint32_t)val; break;
	case 3: break;
	case 4: val = a64_sext(val & 0xffull, 8u); break;
	case 5: val = a64_sext(val & 0xffffull, 16u); break;
	case 6: val = a64_sext(val & 0xffffffffull, 32u); break;
	case 7: break;
	}
	return val << shift;
}

static inline uint64_t a64_shift_reg(uint64_t val, uint32_t st, uint32_t amt, int is64) {
	if (!is64) {
		uint32_t v = (uint32_t)val;
		amt &= 31u;
		switch (st & 3u) {
		case 0: return (uint64_t)(v << amt);
		case 1: return (uint64_t)(v >> amt);
		case 2: return (uint64_t)(uint32_t)(((int32_t)v) >> amt);
		default: return (uint64_t)a64_ror32(v, amt);
		}
	}
	amt &= 63u;
	switch (st & 3u) {
	case 0: return val << amt;
	case 1: return val >> amt;
	case 2: return (uint64_t)(((int64_t)val) >> amt);
	default: return a64_ror64(val, amt);
	}
}

static inline uint32_t a64_clz64(uint64_t v) {
	if (v == 0ull) return 64u;
	uint32_t n = 0u;
	while ((v >> 63) == 0ull) { v <<= 1; n++; }
	return n;
}
static inline uint32_t a64_clz32(uint32_t v) {
	if (v == 0u) return 32u;
	uint32_t n = 0u;
	while ((v >> 31) == 0u) { v <<= 1; n++; }
	return n;
}

/* Signed 64x64 -> upper 64 bit / unsigned 64x64 -> upper 64 bit helpers avoided unless needed */
static inline int64_t a64_sdiv64(int64_t a, int64_t b) {
	if (b == 0) return 0;
	if ((uint64_t)a == 0x8000000000000000ull && b == -1) return a;
	return a / b;
}

static inline int a64_fault(struct arm64_vm *vm, int code, uint64_t addr, uint32_t insn) {
	vm->halted = 1;
	vm->fault_code = code;
	vm->fault_pc = vm->pc;
	vm->fault_addr = addr;
	vm->fault_insn = insn;
	return code;
}

static inline int a64_load_macho(
	struct arm64_vm *vm,
	const uint8_t *file, uint32_t file_sz,
	uint8_t *img_arena, uint32_t img_arena_sz,
	uint8_t *stack_buf, uint32_t stack_sz,
	uint8_t *mmap_pool, uint32_t mmap_cap,
	int argc, const char *const *argv,
	const struct arm64_host_ops *ops)
{
	a64_zero(vm, sizeof(*vm));
	vm->ops = ops;
	vm->mmap_pool = mmap_pool;
	vm->mmap_cap = mmap_cap;
	vm->max_steps = A64_DEFAULT_MAX_STEPS;

	if (file_sz < 32u) return -1;
	if (a64_ld32(file) != A64_MH_MAGIC_64) return -2;
	if (a64_ld32(file + 4) != A64_CPU_TYPE_ARM64) return -3;
	if (a64_ld32(file + 12) != A64_MH_EXECUTE) return -4;
	uint32_t ncmds = a64_ld32(file + 16);
	uint32_t sizeofcmds = a64_ld32(file + 20);
	if (32u + sizeofcmds > file_sz || ncmds > 256u) return -5;

	uint32_t off = 32u;
	uint32_t arena_used = 0u;
	uint64_t text_base = 0ull;
	uint64_t entry_off = 0ull;
	int have_entry_off = 0, have_pc = 0;

	for (uint32_t c = 0u; c < ncmds; c++) {
		if (off + 8u > 32u + sizeofcmds) return -6;
		uint32_t cmd = a64_ld32(file + off);
		uint32_t cmdsize = a64_ld32(file + off + 4);
		if (cmdsize < 8u || off + cmdsize > 32u + sizeofcmds) return -6;

		if (cmd == A64_LC_SEGMENT_64 && cmdsize >= 72u) {
			uint64_t vmaddr = a64_ld64(file + off + 24);
			uint64_t vmsize = a64_ld64(file + off + 32);
			uint64_t fileoff = a64_ld64(file + off + 40);
			uint64_t filesize = a64_ld64(file + off + 48);
			uint32_t initprot = a64_ld32(file + off + 60);
			/* Skip __PAGEZERO (prot == 0) */
			if (initprot != 0u && vmsize > 0ull) {
				if (fileoff + filesize > (uint64_t)file_sz || filesize > vmsize) return -7;
				uint64_t avm = (vmsize + 15ull) & ~15ull;
				if (avm > (uint64_t)(img_arena_sz - arena_used) || vm->nsegs >= A64_MAX_SEGS) return -8;
				uint8_t *dst = img_arena + arena_used;
				a64_zero(dst, (size_t)avm);
				if (filesize > 0ull) a64_copy(dst, file + (size_t)fileoff, (size_t)filesize);
				struct arm64_seg *s = &vm->segs[vm->nsegs++];
				s->vmaddr = vmaddr;
				s->vmsize = avm;
				s->prot = initprot;
				s->host = dst;
				arena_used += (uint32_t)avm;
				if (fileoff == 0ull && filesize > 0ull && text_base == 0ull) {
					text_base = vmaddr;
				}
			}
		} else if (cmd == A64_LC_BUILD_VERSION && cmdsize >= 24u) {
			vm->has_build_ver = 1u;
			vm->bv_platform = a64_ld32(file + off + 8);
			vm->bv_minos = a64_ld32(file + off + 12);
			vm->bv_sdk = a64_ld32(file + off + 16);
		} else if (cmd == A64_LC_MAIN && cmdsize >= 24u) {
			entry_off = a64_ld64(file + off + 8);
			have_entry_off = 1;
		} else if (cmd == A64_LC_UNIXTHREAD && cmdsize >= 16u + 34u * 8u) {
			uint32_t flavor = a64_ld32(file + off + 8);
			uint32_t count = a64_ld32(file + off + 12);
			if (flavor == A64_ARM_THREAD_STATE64 && count >= 66u) {
				const uint8_t *st = file + off + 16;
				for (uint32_t r = 0u; r < 29u; r++) vm->x[r] = a64_ld64(st + r * 8u);
				vm->x[29] = a64_ld64(st + 29u * 8u);
				vm->x[30] = a64_ld64(st + 30u * 8u);
				vm->sp = a64_ld64(st + 31u * 8u);
				vm->pc = a64_ld64(st + 32u * 8u);
				have_pc = 1;
			}
		}
		off += cmdsize;
	}

	if (!have_pc && have_entry_off && text_base != 0ull) {
		vm->pc = text_base + entry_off;
		have_pc = 1;
	}
	if (!have_pc) return -9;
	vm->entry_pc = vm->pc;

	/* Map guest 64-bit stack */
	if (vm->nsegs >= A64_MAX_SEGS || stack_sz < 4096u) return -10;
	a64_zero(stack_buf, stack_sz);
	struct arm64_seg *ss = &vm->segs[vm->nsegs++];
	ss->vmaddr = A64_STACK_BASE;
	ss->vmsize = stack_sz;
	ss->prot = 3u;
	ss->host = stack_buf;

	/* Populate Darwin ARM64 initial stack: [argc, argv[0..], NULL, envp=NULL] */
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
		a64_copy(hp, s, sl);
		hp[sl] = 0u;
		gargv[i] = str_cursor;
	}
	uint64_t sp = (str_cursor - 256ull) & ~15ull;
	uint64_t slot = sp;
	uint8_t *hp;
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, (uint64_t)ac); slot += 8u;
	for (int i = 0; i < ac; i++) {
		hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
		a64_st64(hp, gargv[i]); slot += 8u;
	}
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, 0ull); slot += 8u; /* argv NULL */
	hp = a64_g2h(vm, slot, 8u, 1); if (!hp) return -11;
	a64_st64(hp, 0ull); /* envp NULL */
	vm->sp = sp;
	vm->x[0] = (uint64_t)ac;
	vm->x[1] = sp + 8u;
	vm->x[2] = sp + 8u + (uint64_t)(ac + 1) * 8u;
	return 0;
}

static inline int a64_step(struct arm64_vm *vm) {
	uint8_t *ip = a64_g2h(vm, vm->pc, 4u, 0);
	if (!ip) return a64_fault(vm, -20, vm->pc, 0u);
	uint32_t insn = a64_ld32(ip);
	uint64_t next_pc = vm->pc + 4ull;
	vm->steps++;

	/* --- 1. Data Processing - Immediate: bits[28:26] == 100 --- */
	uint32_t op0 = (insn >> 25) & 0xfu;
	if ((op0 & 0xeu) == 0x8u) {
		uint32_t op1 = (insn >> 23) & 0x7u;
		if ((op1 & 0x6u) == 0x0u) {
			/* PC-rel addressing: ADR / ADRP */
			int is_adrp = (insn >> 31) != 0u;
			uint32_t rd = insn & 31u;
			uint64_t immhi = (insn >> 5) & 0x7ffffu;
			uint64_t immlo = (insn >> 29) & 0x3u;
			uint64_t imm = a64_sext((immhi << 2) | immlo, 21u);
			uint64_t base = is_adrp ? (vm->pc & ~0xfffull) : vm->pc;
			uint64_t res = is_adrp ? (base + (imm << 12)) : (base + imm);
			a64_set_x(vm, rd, res, 1);
		} else if ((op1 & 0x6u) == 0x2u) {
			/* Add/Sub immediate */
			int is64 = (insn >> 31) != 0u;
			int sub = ((insn >> 30) & 1u) != 0u;
			int setf = ((insn >> 29) & 1u) != 0u;
			uint32_t sh = ((insn >> 22) & 1u) ? 12u : 0u;
			uint64_t imm = (uint64_t)((insn >> 10) & 0xfffu) << sh;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rd = insn & 31u;
			uint64_t res = a64_addsub(a64_get_xsp(vm, rn), imm, sub, is64, sub ? 1u : 0u, setf, &vm->nzcv);
			if (setf) a64_set_x(vm, rd, res, is64);
			else a64_set_xsp(vm, rd, res, is64);
		} else if (op1 == 0x4u) {
			/* Logical immediate */
			int is64 = (insn >> 31) != 0u;
			uint32_t opc = (insn >> 29) & 3u;
			uint32_t N = (insn >> 22) & 1u;
			uint32_t immr = (insn >> 16) & 0x3fu;
			uint32_t imms = (insn >> 10) & 0x3fu;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rd = insn & 31u;
			uint64_t imm = 0ull, tmask = 0ull;
			if (a64_decode_bitmasks(N, imms, immr, is64 ? 64u : 32u, &imm, &tmask) != 0) {
				return a64_fault(vm, -21, vm->pc, insn);
			}
			uint64_t a = a64_get_x(vm, rn);
			uint64_t res = (opc == 0u) ? (a & imm) : (opc == 1u) ? (a | imm) : (opc == 2u) ? (a ^ imm) : (a & imm);
			if (opc == 3u) res = a64_logic_flags(res, is64, &vm->nzcv);
			if (opc == 3u) a64_set_x(vm, rd, res, is64);
			else a64_set_xsp(vm, rd, res, is64);
		} else if (op1 == 0x5u) {
			/* Move wide: MOVN / MOVZ / MOVK */
			int is64 = (insn >> 31) != 0u;
			uint32_t opc = (insn >> 29) & 3u;
			uint32_t hw = (insn >> 21) & 3u;
			uint64_t imm = (uint64_t)((insn >> 5) & 0xffffu);
			uint32_t rd = insn & 31u;
			uint32_t sh = hw * 16u;
			if (!is64 && sh >= 32u) return a64_fault(vm, -22, vm->pc, insn);
			uint64_t res;
			if (opc == 0u) res = ~(imm << sh);
			else if (opc == 2u) res = imm << sh;
			else if (opc == 3u) res = (a64_get_x(vm, rd) & ~(0xffffull << sh)) | (imm << sh);
			else return a64_fault(vm, -22, vm->pc, insn);
			a64_set_x(vm, rd, res, is64);
		} else if (op1 == 0x6u) {
			/* Bitfield: SBFM / BFM / UBFM */
			int is64 = (insn >> 31) != 0u;
			uint32_t opc = (insn >> 29) & 3u;
			uint32_t N = (insn >> 22) & 1u;
			uint32_t immr = (insn >> 16) & 0x3fu;
			uint32_t imms = (insn >> 10) & 0x3fu;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rd = insn & 31u;
			uint32_t ds = is64 ? 64u : 32u;
			if (N != (uint32_t)is64) return a64_fault(vm, -23, vm->pc, insn);
			uint64_t wmask = 0ull, tmask = 0ull;
			if (a64_decode_bitmasks(N, imms, immr, ds, &wmask, &tmask) != 0) {
				/* Note: S==levels is legal in bitfield (e.g. LSL/ASR/SXTB in edge case) */
				uint64_t src = a64_get_x(vm, rn);
				uint64_t dst = a64_get_x(vm, rd);
				uint64_t mask = is64 ? ~0ull : 0xffffffffull;
				uint64_t bot = (is64 ? a64_ror64(src, immr) : (uint64_t)a64_ror32((uint32_t)src, immr)) & mask;
				if (opc == 0u) {
					uint64_t sign = (src >> imms) & 1ull;
					uint64_t top = sign ? mask : 0ull;
					uint64_t w = (imms >= immr) ? ((1ull << (imms - immr + 1u)) - 1ull) : 0ull;
					if (imms == ds - 1u && immr == 0u) a64_set_x(vm, rd, src, is64);
					else a64_set_x(vm, rd, (top & ~w) | (bot & w), is64);
				} else if (opc == 1u) {
					a64_set_x(vm, rd, dst, is64);
				} else if (opc == 2u) {
					a64_set_x(vm, rd, bot, is64);
				} else {
					return a64_fault(vm, -23, vm->pc, insn);
				}
			} else {
				uint64_t src = a64_get_x(vm, rn);
				uint64_t dst = (opc == 1u) ? a64_get_x(vm, rd) : 0ull;
				uint64_t bot = (dst & ~wmask) | ((is64 ? a64_ror64(src, immr) : (uint64_t)a64_ror32((uint32_t)src, immr)) & wmask);
				uint64_t top = 0ull;
				if (opc == 0u && ((src >> imms) & 1ull)) top = is64 ? ~0ull : 0xffffffffull;
				a64_set_x(vm, rd, (top & ~tmask) | (bot & tmask), is64);
			}
		} else if (op1 == 0x7u) {
			/* Extract: EXTR */
			int is64 = (insn >> 31) != 0u;
			uint32_t rm = (insn >> 16) & 31u;
			uint32_t imms = (insn >> 10) & 0x3fu;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rd = insn & 31u;
			uint64_t a = a64_get_x(vm, rn);
			uint64_t b = a64_get_x(vm, rm);
			uint64_t res;
			if (!is64) {
				uint64_t comb = ((a & 0xffffffffull) << 32) | (b & 0xffffffffull);
				res = (comb >> (imms & 31u)) & 0xffffffffull;
			} else {
				res = (imms == 0u) ? b : ((b >> imms) | (a << (64u - imms)));
			}
			a64_set_x(vm, rd, res, is64);
		} else {
			return a64_fault(vm, -24, vm->pc, insn);
		}
		vm->pc = next_pc;
		return 0;
	}

	/* --- 2. Branches, Exception Generation, System: bits[28:26] == 101 --- */
	if ((op0 & 0xeu) == 0xau) {
		if ((insn & 0x7c000000u) == 0x14000000u) {
			/* B / BL */
			int link = (insn >> 31) != 0u;
			int64_t off = (int64_t)a64_sext(insn & 0x03ffffffu, 26u) << 2;
			if (link) vm->x[30] = next_pc;
			next_pc = (uint64_t)((int64_t)vm->pc + off);
		} else if ((insn & 0xfe000010u) == 0x54000000u) {
			/* B.cond */
			uint32_t cond = insn & 0xfu;
			int64_t off = (int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			if (a64_cond(vm->nzcv, cond)) next_pc = (uint64_t)((int64_t)vm->pc + off);
		} else if ((insn & 0x7e000000u) == 0x34000000u) {
			/* CBZ / CBNZ */
			int is64 = (insn >> 31) != 0u;
			int nz = ((insn >> 24) & 1u) != 0u;
			uint32_t rt = insn & 31u;
			uint64_t v = is64 ? a64_get_x(vm, rt) : (uint64_t)(uint32_t)a64_get_x(vm, rt);
			int64_t off = (int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			if ((v != 0ull) == nz) next_pc = (uint64_t)((int64_t)vm->pc + off);
		} else if ((insn & 0x7e000000u) == 0x36000000u) {
			/* TBZ / TBNZ */
			uint32_t bit = ((insn >> 31) << 5) | ((insn >> 19) & 31u);
			int nz = ((insn >> 24) & 1u) != 0u;
			uint32_t rt = insn & 31u;
			int64_t off = (int64_t)a64_sext((insn >> 5) & 0x3fffu, 14u) << 2;
			int bval = (int)((a64_get_x(vm, rt) >> bit) & 1ull);
			if (bval == nz) next_pc = (uint64_t)((int64_t)vm->pc + off);
		} else if ((insn & 0xfe1ffc1fu) == 0xd61f0000u) {
			/* BR / BLR / RET */
			uint32_t opc = (insn >> 21) & 3u;
			uint32_t rn = (insn >> 5) & 31u;
			uint64_t tgt = a64_get_x(vm, rn);
			if (opc == 1u) vm->x[30] = next_pc;
			else if (opc > 2u) return a64_fault(vm, -25, vm->pc, insn);
			next_pc = tgt;
		} else if ((insn & 0xffe0001fu) == 0xd4000001u) {
			/* SVC #imm16 */
			uint32_t imm = (insn >> 5) & 0xffffu;
			if (imm != 0x80u) {
				return a64_fault(vm, -26, (uint64_t)imm, insn);
			}
#ifdef ARM64RUN_HOST_TEST
			if (!vm->ops || !vm->ops->syscall64) return a64_fault(vm, -26, (uint64_t)imm, insn);
			vm->syscall_count++;
			vm->pc = next_pc;
			vm->ops->syscall64(vm);
#else
			extern void host_syscall64(struct arm64_vm *vm);
			vm->syscall_count++;
			vm->pc = next_pc;
			host_syscall64(vm);
#endif
			return 0;
		} else if ((insn & 0xffe0001fu) == 0xd4200000u) {
			/* BRK #imm16 */
			return a64_fault(vm, -27, (uint64_t)((insn >> 5) & 0xffffu), insn);
		} else if ((insn & 0xfffff01fu) == 0xd503201fu || (insn & 0xfffff01fu) == 0xd503301fu) {
			/* HINT / NOP / DMB / DSB / ISB / CLREX */
		} else if ((insn & 0xffc00000u) == 0xd5000000u) {
			/* MRS / MSR system register subset */
			int l = ((insn >> 21) & 1u) != 0u;
			uint32_t sysreg = (insn >> 5) & 0xffffu;
			uint32_t rt = insn & 31u;
			if (l) {
				uint64_t v = 0ull;
#ifdef ARM64RUN_HOST_TEST
				if (sysreg == 0xdf02u && vm->ops && vm->ops->cntvct) v = vm->ops->cntvct(vm); /* CNTVCT_EL0 */
				else if (sysreg == 0xdf00u && vm->ops && vm->ops->cntfrq) v = vm->ops->cntfrq(vm); /* CNTFRQ_EL0 */
#else
				extern uint64_t host_cntvct(struct arm64_vm *vm);
				extern uint64_t host_cntfrq(struct arm64_vm *vm);
				if (sysreg == 0xdf02u) v = host_cntvct(vm); /* CNTVCT_EL0 */
				else if (sysreg == 0xdf00u) v = host_cntfrq(vm); /* CNTFRQ_EL0 */
#endif
				else if (sysreg == 0xde82u) v = vm->tpidr_el0; /* TPIDR_EL0 */
				else if (sysreg == 0xda10u) v = (uint64_t)vm->nzcv; /* NZCV */
				else if (sysreg == 0xde83u) v = vm->tpidr_el0; /* TPIDRRO_EL0 */
				a64_set_x(vm, rt, v, 1);
			} else {
				uint64_t v = a64_get_x(vm, rt);
				if (sysreg == 0xde82u) vm->tpidr_el0 = v;
				else if (sysreg == 0xda10u) vm->nzcv = (uint32_t)v & 0xf0000000u;
			}
		} else if ((insn & 0xfffff000u) == 0xd5033000u) {
			/* DMB / DSB / ISB / CLREX barriers (single-guest ordered) */
			if ((insn & 0x000000ffu) == 0x5fu) vm->excl_valid = 0u;
		} else {
			return a64_fault(vm, -28, vm->pc, insn);
		}
		vm->pc = next_pc;
		return 0;
	}

	/* --- 3. Loads and Stores: (op0 & 0x5) == 0x4 --- */
	if ((op0 & 0x5u) == 0x4u) {
		uint32_t top = (insn >> 24) & 0x3fu;
		/* PC-relative literal LDR (32/64/SW) */
		if ((top & 0x3bu) == 0x18u && ((insn >> 26) & 1u) == 0u) {
			uint32_t opc = (insn >> 30) & 3u;
			uint32_t rt = insn & 31u;
			int64_t off = (int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			uint64_t addr = (uint64_t)((int64_t)vm->pc + off);
			uint32_t sz = (opc == 1u) ? 8u : 4u;
			uint8_t *hp = a64_g2h(vm, addr, sz, 0);
			if (!hp) return a64_fault(vm, -30, addr, insn);
			if (opc == 0u) a64_set_x(vm, rt, a64_ld32(hp), 0);
			else if (opc == 1u) a64_set_x(vm, rt, a64_ld64(hp), 1);
			else if (opc == 2u) a64_set_x(vm, rt, a64_sext(a64_ld32(hp), 32u), 1);
			else return a64_fault(vm, -30, addr, insn);
			vm->pc = next_pc;
			return 0;
		}
		/* Load/Store Pair: LDP / STP / LDPSW */
		if ((top & 0x3au) == 0x28u || (top & 0x3au) == 0x2au) {
			if ((insn >> 26) & 1u) return a64_fault(vm, -31, vm->pc, insn); /* SIMD pair unsupported */
			uint32_t opc = (insn >> 30) & 3u;
			uint32_t mode = (insn >> 23) & 3u; /* 1=post, 2=signed off, 3=pre */
			int is_load = ((insn >> 22) & 1u) != 0u;
			uint32_t rt2 = (insn >> 10) & 31u;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rt = insn & 31u;
			uint32_t scale = (opc == 2u) ? 3u : 2u;
			uint32_t sz = 1u << scale;
			int64_t off = (int64_t)a64_sext((insn >> 15) & 0x7fu, 7u) << scale;
			uint64_t base = a64_get_xsp(vm, rn);
			uint64_t addr = (mode == 1u) ? base : (uint64_t)((int64_t)base + off);
			uint8_t *hp = a64_g2h(vm, addr, sz * 2u, !is_load);
			if (!hp) return a64_fault(vm, -32, addr, insn);
			if (is_load) {
				if (opc == 0u) {
					a64_set_x(vm, rt, a64_ld32(hp), 0);
					a64_set_x(vm, rt2, a64_ld32(hp + 4), 0);
				} else if (opc == 1u) {
					a64_set_x(vm, rt, a64_sext(a64_ld32(hp), 32u), 1);
					a64_set_x(vm, rt2, a64_sext(a64_ld32(hp + 4), 32u), 1);
				} else {
					a64_set_x(vm, rt, a64_ld64(hp), 1);
					a64_set_x(vm, rt2, a64_ld64(hp + 8), 1);
				}
			} else {
				if (opc == 2u) {
					a64_st64(hp, a64_get_x(vm, rt));
					a64_st64(hp + 8, a64_get_x(vm, rt2));
				} else {
					a64_st32(hp, (uint32_t)a64_get_x(vm, rt));
					a64_st32(hp + 4, (uint32_t)a64_get_x(vm, rt2));
				}
			}
			if (mode == 1u || mode == 3u) vm->sp = (rn == 31u) ? (uint64_t)((int64_t)base + off) : vm->sp;
			if ((mode == 1u || mode == 3u) && rn != 31u) vm->x[rn] = (uint64_t)((int64_t)base + off);
			vm->pc = next_pc;
			return 0;
		}
		/* Load/Store Exclusive & Load-Acquire/Store-Release */
		if ((insn & 0x3f000000u) == 0x08000000u) {
			uint32_t size = (insn >> 30) & 3u;
			uint32_t sz = 1u << size;
			int is_load = ((insn >> 22) & 1u) != 0u;
			int is_excl = ((insn >> 23) & 1u) == 0u;
			uint32_t rs = (insn >> 16) & 31u;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rt = insn & 31u;
			uint64_t addr = a64_get_xsp(vm, rn);
			uint8_t *hp = a64_g2h(vm, addr, sz, !is_load);
			if (!hp) return a64_fault(vm, -33, addr, insn);
			if (is_load) {
				uint64_t v = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				a64_set_x(vm, rt, v, size == 3u);
				if (is_excl) { vm->excl_valid = 1u; vm->excl_addr = addr; }
			} else {
				uint64_t v = a64_get_x(vm, rt);
				int do_st = !is_excl || (vm->excl_valid && vm->excl_addr == addr);
				if (do_st) {
					if (sz == 1u) hp[0] = (uint8_t)v;
					else if (sz == 2u) a64_st16(hp, (uint16_t)v);
					else if (sz == 4u) a64_st32(hp, (uint32_t)v);
					else a64_st64(hp, v);
				}
				if (is_excl) { a64_set_x(vm, rs, do_st ? 0ull : 1ull, 0); vm->excl_valid = 0u; }
			}
			vm->pc = next_pc;
			return 0;
		}
		/* Load/Store single register (imm unsigned, unscaled, pre/post, reg offset) */
		if ((insn & 0x3b000000u) == 0x38000000u || (insn & 0x3b000000u) == 0x39000000u) {
			uint32_t size = (insn >> 30) & 3u;
			uint32_t sz = 1u << size;
			uint32_t opc = (insn >> 22) & 3u;
			uint32_t rn = (insn >> 5) & 31u;
			uint32_t rt = insn & 31u;
			uint64_t base = a64_get_xsp(vm, rn);
			uint64_t addr;
			int wb = 0;
			int64_t wb_off = 0;
			if ((insn >> 24) & 1u) {
				/* Unsigned scaled immediate */
				uint64_t uimm = (uint64_t)((insn >> 10) & 0xfffu) << size;
				addr = base + uimm;
			} else if (((insn >> 21) & 1u) && ((insn >> 10) & 3u) == 2u) {
				/* Register offset */
				uint32_t rm = (insn >> 16) & 31u;
				uint32_t opt = (insn >> 13) & 7u;
				uint32_t sbit = (insn >> 12) & 1u;
				uint64_t roff = a64_extend_reg(a64_get_x(vm, rm), opt, sbit ? size : 0u);
				addr = base + roff;
			} else {
				uint32_t mode = (insn >> 10) & 3u;
				wb_off = (int64_t)a64_sext((insn >> 12) & 0x1ffu, 9u);
				if (mode == 1u) { addr = base; wb = 1; } /* post-index */
				else if (mode == 3u) { addr = (uint64_t)((int64_t)base + wb_off); wb = 1; } /* pre-index */
				else addr = (uint64_t)((int64_t)base + wb_off); /* unscaled */
			}
			int is_store = (opc == 0u);
			uint8_t *hp = a64_g2h(vm, addr, sz, is_store);
			if (!hp) return a64_fault(vm, -34, addr, insn);
			if (is_store) {
				uint64_t v = a64_get_x(vm, rt);
				if (sz == 1u) hp[0] = (uint8_t)v;
				else if (sz == 2u) a64_st16(hp, (uint16_t)v);
				else if (sz == 4u) a64_st32(hp, (uint32_t)v);
				else a64_st64(hp, v);
			} else if (opc == 1u) {
				uint64_t v = (sz == 1u) ? hp[0] : (sz == 2u) ? a64_ld16(hp) : (sz == 4u) ? a64_ld32(hp) : a64_ld64(hp);
				a64_set_x(vm, rt, v, size == 3u);
			} else {
				int dst64 = (opc == 2u);
				uint64_t v = (sz == 1u) ? a64_sext(hp[0], 8u) : (sz == 2u) ? a64_sext(a64_ld16(hp), 16u) : a64_sext(a64_ld32(hp), 32u);
				a64_set_x(vm, rt, v, dst64);
			}
			if (wb) a64_set_xsp(vm, rn, (uint64_t)((int64_t)base + wb_off), 1);
			vm->pc = next_pc;
			return 0;
		}
		return a64_fault(vm, -35, vm->pc, insn);
	}

	/* --- 4. Data Processing - Register: (op0 & 0x7) == 0x5 --- */
	if ((op0 & 0x7u) == 0x5u) {
		int is64 = (insn >> 31) != 0u;
		uint32_t rd = insn & 31u;
		uint32_t rn = (insn >> 5) & 31u;
		uint32_t rm = (insn >> 16) & 31u;
		uint32_t op1_bit = (insn >> 28) & 1u;
		uint32_t op2 = (insn >> 21) & 0xfu;

		if (op1_bit == 0u && ((op2 & 0x8u) == 0u)) {
			/* Logical shifted register */
			uint32_t opc = (insn >> 29) & 3u;
			uint32_t shift = (insn >> 22) & 3u;
			int inv = ((insn >> 21) & 1u) != 0u;
			uint32_t amt = (insn >> 10) & 0x3fu;
			uint64_t a = a64_get_x(vm, rn);
			uint64_t b = a64_shift_reg(a64_get_x(vm, rm), shift, amt, is64);
			if (inv) b = ~b;
			uint64_t res = (opc == 0u) ? (a & b) : (opc == 1u) ? (a | b) : (opc == 2u) ? (a ^ b) : (a & b);
			if (opc == 3u) res = a64_logic_flags(res, is64, &vm->nzcv);
			a64_set_x(vm, rd, res, is64);
		} else if (op1_bit == 0u && ((op2 & 0x8u) != 0u)) {
			/* Add/Sub shifted or extended register */
			int sub = ((insn >> 30) & 1u) != 0u;
			int setf = ((insn >> 29) & 1u) != 0u;
			uint64_t a, b;
			if ((insn >> 21) & 1u) {
				uint32_t opt = (insn >> 13) & 7u;
				uint32_t sh = (insn >> 10) & 7u;
				a = a64_get_xsp(vm, rn);
				b = a64_extend_reg(a64_get_x(vm, rm), opt, sh);
			} else {
				uint32_t st = (insn >> 22) & 3u;
				uint32_t amt = (insn >> 10) & 0x3fu;
				a = a64_get_x(vm, rn);
				b = a64_shift_reg(a64_get_x(vm, rm), st, amt, is64);
			}
			uint64_t res = a64_addsub(a, b, sub, is64, sub ? 1u : 0u, setf, &vm->nzcv);
			if (setf) a64_set_x(vm, rd, res, is64);
			else a64_set_xsp(vm, rd, res, is64);
		} else if (op1_bit == 1u && op2 == 0x0u) {
			/* Add/Sub with carry: ADC/ADCS/SBC/SBCS */
			int sub = ((insn >> 30) & 1u) != 0u;
			int setf = ((insn >> 29) & 1u) != 0u;
			uint32_t cin = (vm->nzcv & A64_NZCV_C) ? 1u : 0u;
			uint64_t res = a64_addsub(a64_get_x(vm, rn), a64_get_x(vm, rm), sub, is64, cin, setf, &vm->nzcv);
			a64_set_x(vm, rd, res, is64);
		} else if (op1_bit == 1u && op2 == 0x2u) {
			/* Conditional compare: CCMN / CCMP */
			int sub = ((insn >> 30) & 1u) != 0u;
			uint32_t cond = (insn >> 12) & 0xfu;
			uint32_t nzcv_imm = insn & 0xfu;
			if (a64_cond(vm->nzcv, cond)) {
				uint64_t b = ((insn >> 11) & 1u) ? (uint64_t)((insn >> 16) & 31u) : a64_get_x(vm, rm);
				(void)a64_addsub(a64_get_x(vm, rn), b, sub, is64, sub ? 1u : 0u, 1, &vm->nzcv);
			} else {
				vm->nzcv = nzcv_imm << 28;
			}
		} else if (op1_bit == 1u && op2 == 0x4u) {
			/* Conditional select: CSEL / CSINC / CSINV / CSNEG */
			uint32_t op = (insn >> 30) & 1u;
			uint32_t o2 = (insn >> 10) & 1u;
			uint32_t cond = (insn >> 12) & 0xfu;
			uint64_t res;
			if (a64_cond(vm->nzcv, cond)) {
				res = a64_get_x(vm, rn);
			} else {
				res = a64_get_x(vm, rm);
				if (op && o2) res = (uint64_t)(0ull - res);
				else if (op) res = ~res;
				else if (o2) res = res + 1ull;
			}
			a64_set_x(vm, rd, res, is64);
		} else if (op1_bit == 1u && op2 == 0x6u) {
			/* Data-processing 1/2 source: UDIV/SDIV/LSLV/LSRV/ASRV/RORV/CLZ/CLS/RBIT/REV */
			uint32_t opcode2 = (insn >> 10) & 0x3fu;
			if (((insn >> 30) & 1u) == 1u) {
				uint64_t v = a64_get_x(vm, rn);
				uint64_t res = 0ull;
				switch (opcode2) {
				case 0x0u: { /* RBIT */
					uint32_t bits = is64 ? 64u : 32u;
					for (uint32_t i = 0u; i < bits; i++) res = (res << 1) | ((v >> i) & 1ull);
					break;
				}
				case 0x1u: /* REV16 */
					if (is64) res = ((v & 0x00ff00ff00ff00ffull) << 8) | ((v >> 8) & 0x00ff00ff00ff00ffull);
					else res = (uint64_t)(((uint32_t)v & 0x00ff00ffu) << 8) | (((uint32_t)v >> 8) & 0x00ff00ffu);
					break;
				case 0x2u: /* REV32 (64) / REV (32) */
					res = (uint64_t)(((v & 0xffu) << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | ((v >> 24) & 0xffu));
					if (is64) {
						uint64_t hi = v >> 32;
						res |= (((hi & 0xffu) << 24) | ((hi & 0xff00u) << 8) | ((hi >> 8) & 0xff00u) | ((hi >> 24) & 0xffu)) << 32;
					}
					break;
				case 0x3u: /* REV (64) */
					for (uint32_t i = 0u; i < 8u; i++) res = (res << 8) | ((v >> (i * 8u)) & 0xffull);
					break;
				case 0x4u: res = is64 ? a64_clz64(v) : a64_clz32((uint32_t)v); break;
				case 0x5u: {
					uint64_t top = is64 ? (v >> 63) : ((v >> 31) & 1ull);
					uint64_t x = top ? ~v : v;
					res = (is64 ? a64_clz64(x) : a64_clz32((uint32_t)x)) - 1u;
					break;
				}
				default: return a64_fault(vm, -40, vm->pc, insn);
				}
				a64_set_x(vm, rd, res, is64);
			} else {
				uint64_t a = a64_get_x(vm, rn);
				uint64_t b = a64_get_x(vm, rm);
				uint64_t res;
				switch (opcode2) {
				case 0x2u: /* UDIV */
					if (is64) res = b ? (a / b) : 0ull;
					else res = ((uint32_t)b) ? ((uint32_t)a / (uint32_t)b) : 0u;
					break;
				case 0x3u: /* SDIV */
					if (is64) res = (uint64_t)a64_sdiv64((int64_t)a, (int64_t)b);
					else {
						int32_t ia = (int32_t)(uint32_t)a, ib = (int32_t)(uint32_t)b;
						res = (ib == 0) ? 0u : ((ia == (int32_t)0x80000000 && ib == -1) ? (uint32_t)ia : (uint32_t)(ia / ib));
					}
					break;
				case 0x8u: res = a64_shift_reg(a, 0u, (uint32_t)b, is64); break;
				case 0x9u: res = a64_shift_reg(a, 1u, (uint32_t)b, is64); break;
				case 0xau: res = a64_shift_reg(a, 2u, (uint32_t)b, is64); break;
				case 0xbu: res = a64_shift_reg(a, 3u, (uint32_t)b, is64); break;
				default: return a64_fault(vm, -41, vm->pc, insn);
				}
				a64_set_x(vm, rd, res, is64);
			}
		} else if (op1_bit == 1u && (op2 & 0x8u) != 0u) {
			/* Data-processing 3 source: MADD/MSUB/SMADDL/SMSUBL/UMADDL/UMSUBL */
			uint32_t op31 = (insn >> 21) & 7u;
			int o0 = ((insn >> 15) & 1u) != 0u;
			uint32_t ra = (insn >> 10) & 31u;
			uint64_t a = a64_get_x(vm, rn);
			uint64_t b = a64_get_x(vm, rm);
			uint64_t c = a64_get_x(vm, ra);
			uint64_t prod, res;
			if (op31 == 0u) {
				prod = a * b;
				res = o0 ? (c - prod) : (c + prod);
				a64_set_x(vm, rd, res, is64);
			} else if (op31 == 1u && is64) {
				prod = (uint64_t)((int64_t)(int32_t)(uint32_t)a * (int64_t)(int32_t)(uint32_t)b);
				res = o0 ? (c - prod) : (c + prod);
				a64_set_x(vm, rd, res, 1);
			} else if (op31 == 5u && is64) {
				prod = (uint64_t)(uint32_t)a * (uint64_t)(uint32_t)b;
				res = o0 ? (c - prod) : (c + prod);
				a64_set_x(vm, rd, res, 1);
			} else {
				return a64_fault(vm, -42, vm->pc, insn);
			}
		} else {
			return a64_fault(vm, -43, vm->pc, insn);
		}
		vm->pc = next_pc;
		return 0;
	}

	return a64_fault(vm, -49, vm->pc, insn);
}

static inline int a64_run(struct arm64_vm *vm) {
	while (!vm->halted) {
		if (vm->steps >= vm->max_steps) return a64_fault(vm, -99, vm->pc, 0u);
		int rc = a64_step(vm);
		if (rc != 0) return rc;
	}
	return vm->exit_code;
}

#endif /* ARM64RUN_VM_H */
