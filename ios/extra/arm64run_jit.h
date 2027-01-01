#ifndef ARM64RUN_JIT_H
#define ARM64RUN_JIT_H

/*
 * Native ARM64 -> ARMv7k (ARM32, 0-blx) basic-block JIT / dynamic binary translator
 * for /extra/arm64run on XNU-10063.141.1 (MSM8909 Cortex-A7).
 *
 * Coherence & safety model:
 *   - Strict W^X: code buffer allocated via mach_vm_allocate(-10), filled in RW,
 *     switched to strict RX (VM_PROT_READ|VM_PROT_EXECUTE=5) via mach_vm_protect(-14),
 *     invalidated via Apple ARMv7k sys_icache_invalidate trap (r12=0x80000000).
 *   - Epoch-keyed invalidation: any sh->vm_epoch change (hook/mprotect/dlopen/icache)
 *     invalidates all cached blocks before execution resumes.
 *   - Zero blx rN: calls/chains use 'bx r12' with inner entry at (host_fn + 4) to keep
 *     constant 1-frame host stack depth across chained basic blocks.
 *   - Exact accounting: r5 holds remaining step budget; blocks check (r5 >= N) before
 *     decrementing and restore (N - k) on any mid-block bailout.
 *   - Register map inside JIT code:
 *       r0..r3, r6..r9, r12 : scratch (64-bit halves: r6/r7 = A lo/hi, r8/r9 = B lo/hi)
 *       r4                  : struct arm64_vm *vm   (x[0..30] at [r4, #0..244])
 *       r5                  : uint32_t budget       (remaining instructions in slice)
 *       r10                 : &vm->sp               (sp/pc/tpidr/nzcv within [r10, #0..60])
 *       r11                 : struct a64_jit_state *js
 */

#ifndef ARM64RUN_HOST_TEST

#define A64_JIT_CODE_CAP   (6u * 1024u * 1024u) /* 6 MB per VM code arena */
#define A64_JIT_TBL_BITS   14u
#define A64_JIT_TBL_SZ     (1u << A64_JIT_TBL_BITS) /* 16384 direct-mapped blocks */
#define A64_JIT_TBL_MASK   (A64_JIT_TBL_SZ - 1u)
#define A64_JIT_MAX_INSNS  64u
#define A64_JIT_HOT_THRESH 2u
#define A64_JIT_SLICE_MAX  65536u
#define A64_JIT_PROF_SZ    1024u

static inline uint32_t a64_jit_hash(uint64_t pc) {
	uint32_t lo = (uint32_t)pc, hi = (uint32_t)(pc >> 32);
	return ((lo >> 2) ^ (lo >> 13) ^ (lo >> 20) ^ (hi << 7) ^ (hi << 10)) & A64_JIT_TBL_MASK;
}

struct a64_jit_ent {
	uint64_t gpc;      /* +0: guest PC (aligned to 4; 0 = empty) */
	uint32_t host_fn;  /* +8: outer entry (inner = host_fn + 4) */
	uint32_t gen;      /* +12: matches js->gen when valid */
};

struct a64_jit_state {
	uint32_t stk_base_lo;  /* +0 */
	uint32_t stk_base_hi;  /* +4 */
	uint32_t stk_end_lo;   /* +8 */
	uint32_t stk_host;     /* +12 */
	uint32_t stk_ep;       /* +16 */
	uint32_t d0_base_lo;   /* +20 */
	uint32_t d0_base_hi;   /* +24 */
	uint32_t d0_end_lo;    /* +28 */
	uint32_t d0_host;      /* +32 */
	uint32_t d0_prot;      /* +36 */
	uint32_t d0_ep;        /* +40 */
	uint32_t d1_base_lo;   /* +44 */
	uint32_t d1_base_hi;   /* +48 */
	uint32_t d1_end_lo;    /* +52 */
	uint32_t d1_host;      /* +56 */
	uint32_t d1_prot;      /* +60 */
	uint32_t d1_ep;        /* +64 */
	uint32_t tbl_ptr;      /* +68: &jit->tbl[0] */
	uint32_t gen;          /* +72: active cache generation */
	uint32_t ep;           /* +76: sh->vm_epoch snapshot */
	uint32_t exit_kind;    /* +80: 0=branch/miss, 1=budget, 2=slow_op/tlb */
	uint32_t _pad;         /* +84 */
	uint64_t exit_pc;      /* +88 */
	uint32_t orig_budget;  /* +96 */
	uint32_t is_arm64e;    /* +100 */
	uint32_t rem_budget;   /* +104: written on every JIT exit */
};

struct a64_jit_prof {
	uint64_t gpc;
	uint32_t hits;
	uint32_t epoch;
};

#define A64_JIT_MAX_EDGES  16384u
#define A64_JIT_EDGE_BUCKS 4096u
#define A64_JIT_EDGE_MASK  (A64_JIT_EDGE_BUCKS - 1u)

static inline uint32_t a64_jit_edge_hash(uint64_t pc) {
	return ((uint32_t)(pc >> 2) ^ (uint32_t)(pc >> 14) ^ (uint32_t)(pc >> 32)) & A64_JIT_EDGE_MASK;
}

struct a64_jit_edge {
	uint64_t dst_gpc;
	uint32_t patch_off;  /* byte offset of B instruction from rw_va/code_va */
	uint32_t orig_word;  /* original B miss_idx word */
	int32_t  next;
};

struct a64_jit_ctx {
	uint32_t code_va;      /* RX alias (execute-only + read, NEVER marked NX!) */
	uint32_t rw_va;        /* RW alias (write-only staging sharing exact physical pages) */
	uint32_t code_cap;
	uint32_t code_used;    /* bytes emitted */
	uint32_t code_is_rx;   /* 1 when RX alias active */
	uint32_t task_port;
	uint32_t epoch;       /* matches sh->code_epoch */
	uint32_t inval_seq;   /* matches sh->inval_seq */
	uint32_t gen;
	uint32_t disabled;
	uint32_t blocks_compiled;
	uint32_t blocks_entered;
	uint32_t flushes;
	uint32_t edges_patched;
	uint32_t stub_stk_off;
	uint32_t stub_d01_r_off;
	uint32_t stub_d01_w_off;
	uint32_t stub_bytes;
	uint64_t jit_steps;
	struct a64_jit_state js;
	struct a64_jit_ent tbl[A64_JIT_TBL_SZ];
	struct a64_jit_prof prof[A64_JIT_PROF_SZ];
	uint32_t n_edges;
	int32_t edge_head[A64_JIT_EDGE_BUCKS];
	struct a64_jit_edge edges[A64_JIT_MAX_EDGES];
};

/* Verify exact offsets against struct arm64_vm (relative to r4=vm and r10=&vm->sp) */
#define A64J_O_SP_REL   0u
#define A64J_O_PC_REL   ((uint32_t)(__builtin_offsetof(struct arm64_vm, pc) - __builtin_offsetof(struct arm64_vm, sp)))
#define A64J_O_NZCV_REL ((uint32_t)(__builtin_offsetof(struct arm64_vm, nzcv) - __builtin_offsetof(struct arm64_vm, sp)))
#define A64J_VM_SP_OFF  ((uint32_t)__builtin_offsetof(struct arm64_vm, sp))
#define A64J_VM_V_OFF   ((uint32_t)__builtin_offsetof(struct arm64_vm, v))

#define A64J_JS_STK_BL  0u
#define A64J_JS_STK_BH  4u
#define A64J_JS_STK_EL  8u
#define A64J_JS_STK_H   12u
#define A64J_JS_STK_EP  16u
#define A64J_JS_D0_BL   20u
#define A64J_JS_D0_BH   24u
#define A64J_JS_D0_EL   28u
#define A64J_JS_D0_H    32u
#define A64J_JS_D0_PROT 36u
#define A64J_JS_D0_EP   40u
#define A64J_JS_D1_BL   44u
#define A64J_JS_D1_BH   48u
#define A64J_JS_D1_EL   52u
#define A64J_JS_D1_H    56u
#define A64J_JS_D1_PROT 60u
#define A64J_JS_D1_EP   64u
#define A64J_JS_TBL     68u
#define A64J_JS_GEN     72u
#define A64J_JS_EP      76u
#define A64J_JS_KIND    80u
#define A64J_JS_EXITPC  88u
#define A64J_JS_REM     104u

static inline int32_t j_vm_alloc(uint32_t task, uint32_t *out_va, uint32_t size) {
	register uint32_t r0 __asm__("r0") = task;
	register uint32_t r1 __asm__("r1") = (uint32_t)out_va;
	register uint32_t r2 __asm__("r2") = size;
	register uint32_t r3 __asm__("r3") = 1u; /* VM_FLAGS_ANYWHERE */
	register int32_t r12 __asm__("r12") = -10;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t j_vm_protect(uint32_t task, uint32_t va, uint32_t size, uint32_t prot) {
	register uint32_t r0 __asm__("r0") = task;
	register uint32_t r1 __asm__("r1") = va;
	register uint32_t r2 __asm__("r2") = size;
	register uint32_t r3 __asm__("r3") = 0u;
	register int32_t r12 __asm__("r12") = -14;
	__asm__ volatile(
		"push {r4}\n\t"
		"mov r4, %[p]\n\t"
		"svc #0x80\n\t"
		"pop {r4}\n\t"
		: "+r"(r0)
		: "r"(r1), "r"(r2), "r"(r3), "r"(r12), [p] "r"(prot)
		: "memory", "cc"
	);
	return (int32_t)r0;
}
static inline void j_icache_inv(uint32_t va, uint32_t len) {
	register uint32_t r0 __asm__("r0") = va;
	register uint32_t r1 __asm__("r1") = len;
	register uint32_t r3 __asm__("r3") = 0u;
	register uint32_t r12 __asm__("r12") = 0x80000000u;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r3), "+r"(r12) :: "r2", "memory", "cc");
}
static inline uint32_t j_task_self(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	register int32_t r12 __asm__("r12") = -28;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return r0;
}
static inline uint32_t j_reply_port(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	register int32_t r12 __asm__("r12") = -26; /* mach_reply_port */
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return r0;
}
static inline int32_t j_minherit(uint32_t va, uint32_t len, uint32_t inherit) {
	register uint32_t r0 __asm__("r0") = va;
	register uint32_t r1 __asm__("r1") = len;
	register uint32_t r2 __asm__("r2") = inherit;
	register int32_t r12 __asm__("r12") = 250; /* SYS_minherit */
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t j_port_dealloc(uint32_t task, uint32_t port) {
	register uint32_t r0 __asm__("r0") = task;
	register uint32_t r1 __asm__("r1") = port;
	register int32_t r12 __asm__("r12") = -18;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r1), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
__attribute__((naked)) static int32_t j_mach_msg7(
	void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz,
	uint32_t rname, uint32_t to, uint32_t notify)
{
	__asm__ volatile(
		"push {r4, r5, r6}\n\t"
		"ldr r4, [sp, #12]\n\t"
		"ldr r5, [sp, #16]\n\t"
		"ldr r6, [sp, #20]\n\t"
		"mvn r12, #30\n\t"
		"svc #0x80\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
	);
}
static inline int j_vm_remap_dual(uint32_t task, uint32_t src_va, uint32_t sz, uint32_t *out_rx_va) {
	uint32_t reply = j_reply_port();
	if (!reply) return -1;
	struct __attribute__((packed)) {
		uint32_t bits, size, rport, lport, voucher, id;
		uint32_t desc_cnt;
		uint32_t st_name, st_pad1, st_pad2_disp_type;
		uint8_t ndr[8];
		uint32_t target_addr, rsize, mask;
		int32_t flags;
		uint32_t src_addr, copy, inherit;
	} req;
	struct __attribute__((packed)) {
		uint32_t bits, size, rport, lport, voucher, id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t target_addr, cur_prot, max_prot;
		uint8_t tr[8];
	} rep;
	union { typeof(req) q; typeof(rep) p; } u;
	a64_zero(&u, sizeof(u));
	u.q.bits = 0x80000000u | 19u | (21u << 8);
	u.q.size = 76u;
	u.q.rport = task;
	u.q.lport = reply;
	u.q.id = 4813u;
	u.q.desc_cnt = 1u;
	u.q.st_name = task;
	u.q.st_pad2_disp_type = (19u << 16); /* COPY_SEND=19 at byte +2, type=0 at byte +3 */
	u.q.ndr[4] = 1u;
	u.q.rsize = sz;
	u.q.flags = 1; /* VM_FLAGS_ANYWHERE */
	u.q.src_addr = src_va;
	u.q.copy = 0u;
	u.q.inherit = 2u; /* VM_INHERIT_NONE: keep fork() from COW-splitting RW/RX alias */
	int32_t mr = j_mach_msg7(&u, 0x113u, 76u, 56u, reply, 500u, 0u);
	(void)j_port_dealloc(task, reply);
	if (mr != 0 || u.p.id != 4913u || u.p.ret != 0 || u.p.target_addr < 0x4000u) return -2;
	*out_rx_va = u.p.target_addr;
	return 0;
}

static inline int a64_jit_init(struct a64_jit_ctx *jc) {
	a64_zero(jc, sizeof(*jc));
	jc->task_port = j_task_self();
	if (!jc->task_port) { jc->disabled = 1u; return -1; }
	uint32_t rw = 0u, rx = 0u;
	if (j_vm_alloc(jc->task_port, &rw, A64_JIT_CODE_CAP) != 0 || rw < 0x4000u) {
		jc->disabled = 1u; return -1;
	}
	/* Dual-mapped RW + RX alias bypasses XNU-10063 pmap_protect() never-clear-NX rule! */
	if (j_vm_remap_dual(jc->task_port, rw, A64_JIT_CODE_CAP, &rx) != 0 || rx == rw) {
		jc->disabled = 1u; return -1;
	}
	/* Exclude both aliases from fork() inheritance so parent PTEs stay untouched. */
	(void)j_minherit(rw, A64_JIT_CODE_CAP, 2u /* VM_INHERIT_NONE */);
	(void)j_minherit(rx, A64_JIT_CODE_CAP, 2u /* VM_INHERIT_NONE */);
	/* Fault in all RW backing pages first, then protect RX once & fault in RX PTEs with NX=0. */
	for (uint32_t off = 0u; off < A64_JIT_CODE_CAP; off += 4096u)
		*(volatile uint32_t *)(rw + off) = 0u;
	*(volatile uint32_t *)rw = 0x544a4954u;
	__asm__ volatile("dmb sy" ::: "memory");
	if (j_vm_protect(jc->task_port, rx, A64_JIT_CODE_CAP, 5u /* RX */) != 0) {
		jc->disabled = 1u; return -1;
	}
	volatile uint32_t sink = 0u;
	for (uint32_t off = 0u; off < A64_JIT_CODE_CAP; off += 4096u)
		sink ^= *(volatile uint32_t *)(rx + off);
	if (*(volatile uint32_t *)rx != 0x544a4954u) {
		jc->disabled = 1u; return -1;
	}
	*(volatile uint32_t *)rw = 0u;
	__asm__ volatile("dmb sy" ::: "memory");
	jc->rw_va = rw;
	jc->code_va = rx;
	jc->code_cap = A64_JIT_CODE_CAP;
	jc->code_is_rx = 1u;
	jc->gen = 1u;
	jc->js.tbl_ptr = (uint32_t)&jc->tbl[0];
	jc->js.gen = 1u;
	for (uint32_t i = 0u; i < A64_JIT_EDGE_BUCKS; i++) jc->edge_head[i] = -1;
	return 0;
}

static inline void a64_jit_flush(struct a64_jit_ctx *jc, uint32_t new_ep) {
	jc->code_used = jc->stub_bytes;
	jc->gen++;
	if (jc->gen == 0u) {
		jc->gen = 1u;
		a64_zero(jc->tbl, sizeof(jc->tbl));
	}
	jc->js.gen = jc->gen;
	jc->epoch = new_ep;
	jc->js.ep = new_ep;
	jc->js.stk_end_lo = 0u; jc->js.stk_base_lo = 1u;
	jc->js.d0_end_lo = 0u;  jc->js.d0_base_lo = 1u;
	jc->js.d1_end_lo = 0u;  jc->js.d1_base_lo = 1u;
	jc->n_edges = 0u;
	for (uint32_t i = 0u; i < A64_JIT_EDGE_BUCKS; i++) jc->edge_head[i] = -1;
	jc->flushes++;
	a64_zero(jc->prof, sizeof(jc->prof));
}

static inline void a64_jit_inval_range(struct a64_jit_ctx *jc, uint64_t va, uint32_t len) {
	if (len == 0u || len > 0x01000000u) { a64_jit_flush(jc, jc->epoch); return; }
	uint64_t pad = (uint64_t)A64_JIT_MAX_INSNS * 4ull;
	uint64_t lo = (va > pad) ? (va - pad) : 0ull;
	uint64_t hi = va + (uint64_t)len;
	if (hi < va) { a64_jit_flush(jc, jc->epoch); return; }
	for (uint32_t i = 0u; i < A64_JIT_TBL_SZ; i++) {
		uint64_t gpc = jc->tbl[i].gpc;
		if (gpc != 0ull && jc->tbl[i].gen == jc->gen && gpc >= lo && gpc < hi) {
			jc->tbl[i].gpc = 0ull;
			jc->tbl[i].gen = 0u;
		}
	}
	int unpatched = 0;
	for (uint32_t i = 0u; i < jc->n_edges; i++) {
		uint64_t dg = jc->edges[i].dst_gpc;
		uint32_t poff = jc->edges[i].patch_off;
		if (dg >= lo && dg < hi && poff + 4u <= jc->code_used) {
			*(volatile uint32_t *)(jc->rw_va + poff) = jc->edges[i].orig_word;
			unpatched = 1;
		}
	}
	if (unpatched) {
		__asm__ volatile("dmb sy" ::: "memory");
		for (uint32_t i = 0u; i < jc->n_edges; i++) {
			uint64_t dg = jc->edges[i].dst_gpc;
			uint32_t poff = jc->edges[i].patch_off;
			if (dg >= lo && dg < hi && poff + 4u <= jc->code_used) {
				j_icache_inv(jc->rw_va + poff, 4u);
				j_icache_inv(jc->code_va + poff, 4u);
			}
		}
	}
}

/* ---- ARMv7 ARM32 pure-C instruction emitter (100% 0-blx!) ---- */
struct jemit_pend_edge {
	uint64_t dst_gpc;
	uint32_t patch_off;
	uint32_t orig_word;
};
struct jemit {
	uint32_t *buf;
	uint32_t pos;
	uint32_t cap;
	uint32_t start_off;
	uint32_t stub_stk_off;
	uint32_t stub_d01_r_off;
	uint32_t stub_d01_w_off;
	struct jemit_pend_edge pend[4];
	uint32_t n_pend;
	int oom;
};
static inline void je(struct jemit *e, uint32_t w) {
	if (e->pos < e->cap) e->buf[e->pos++] = w;
	else e->oom = 1;
}
/* Condition codes (ARM32 == ARM64: EQ=0..LE=13, AL=14) */
#define JC_EQ 0u
#define JC_NE 1u
#define JC_CS 2u
#define JC_CC 3u
#define JC_MI 4u
#define JC_PL 5u
#define JC_VS 6u
#define JC_VC 7u
#define JC_HI 8u
#define JC_LS 9u
#define JC_GE 10u
#define JC_LT 11u
#define JC_GT 12u
#define JC_LE 13u
#define JC_AL 14u

/* Registers */
#define JR0 0u
#define JR1 1u
#define JR2 2u
#define JR3 3u
#define JR4 4u   /* vm* */
#define JR5 5u   /* budget */
#define JR6 6u   /* A.lo */
#define JR7 7u   /* A.hi */
#define JR8 8u   /* B.lo */
#define JR9 9u   /* B.hi */
#define JR10 10u /* &vm->sp */
#define JR11 11u /* js* */
#define JR12 12u /* tmp */
#define JLR  14u
#define JPC  15u

static inline void j_movw(struct jemit *e, uint32_t cond, uint32_t rd, uint16_t imm) {
	je(e, (cond << 28) | 0x03000000u | (((uint32_t)imm & 0xf000u) << 4) | (rd << 12) | (imm & 0x0fffu));
}
static inline void j_movt(struct jemit *e, uint32_t cond, uint32_t rd, uint16_t imm) {
	je(e, (cond << 28) | 0x03400000u | (((uint32_t)imm & 0xf000u) << 4) | (rd << 12) | (imm & 0x0fffu));
}
static inline void j_movi32(struct jemit *e, uint32_t rd, uint32_t v) {
	if (v < 256u) { je(e, 0xe3a00000u | (rd << 12) | v); return; }
	j_movw(e, JC_AL, rd, (uint16_t)(v & 0xffffu));
	if (v >> 16) j_movt(e, JC_AL, rd, (uint16_t)(v >> 16));
}
static inline void j_movi32_c(struct jemit *e, uint32_t cond, uint32_t rd, uint32_t v) {
	if (v < 256u) { je(e, (cond << 28) | 0x03a00000u | (rd << 12) | v); return; }
	j_movw(e, cond, rd, (uint16_t)(v & 0xffffu));
	if (v >> 16) j_movt(e, cond, rd, (uint16_t)(v >> 16));
}
static inline void j_mov(struct jemit *e, uint32_t cond, uint32_t rd, uint32_t rm) {
	je(e, (cond << 28) | 0x01a00000u | (rd << 12) | rm);
}
static inline void j_ldr_imm(struct jemit *e, uint32_t cond, uint32_t rt, uint32_t rn, uint32_t off) {
	je(e, (cond << 28) | 0x05900000u | (rn << 16) | (rt << 12) | (off & 0xfffu));
}
static inline void j_str_imm(struct jemit *e, uint32_t cond, uint32_t rt, uint32_t rn, uint32_t off) {
	je(e, (cond << 28) | 0x05800000u | (rn << 16) | (rt << 12) | (off & 0xfffu));
}
static inline void j_ldrb_imm(struct jemit *e, uint32_t rt, uint32_t rn, uint32_t off) {
	je(e, 0xe5d00000u | (rn << 16) | (rt << 12) | (off & 0xfffu));
}
static inline void j_strb_imm(struct jemit *e, uint32_t rt, uint32_t rn, uint32_t off) {
	je(e, 0xe5c00000u | (rn << 16) | (rt << 12) | (off & 0xfffu));
}
static inline void j_ldrh(struct jemit *e, uint32_t rt, uint32_t rn) {
	je(e, 0xe1d000b0u | (rn << 16) | (rt << 12));
}
static inline void j_strh(struct jemit *e, uint32_t rt, uint32_t rn) {
	je(e, 0xe1c000b0u | (rn << 16) | (rt << 12));
}
static inline void j_dp_reg(struct jemit *e, uint32_t cond, uint32_t op, uint32_t s, uint32_t rd, uint32_t rn, uint32_t rm) {
	je(e, (cond << 28) | (op << 21) | (s << 20) | (rn << 16) | (rd << 12) | rm);
}
static inline void j_dp_imm8(struct jemit *e, uint32_t cond, uint32_t op, uint32_t s, uint32_t rd, uint32_t rn, uint8_t imm8) {
	je(e, (cond << 28) | 0x02000000u | (op << 21) | (s << 20) | (rn << 16) | (rd << 12) | imm8);
}
/* ARM32 DP opcodes: AND=0, EOR=1, SUB=2, RSB=3, ADD=4, ADC=5, SBC=6, TST=8, CMP=10, ORR=12, BIC=14 */
#define JOP_AND 0u
#define JOP_EOR 1u
#define JOP_SUB 2u
#define JOP_RSB 3u
#define JOP_ADD 4u
#define JOP_ADC 5u
#define JOP_SBC 6u
#define JOP_TST 8u
#define JOP_CMP 10u
#define JOP_CMN 11u
#define JOP_ORR 12u
#define JOP_MVN 15u
#define JOP_BIC 14u

static inline void j_add_imm(struct jemit *e, uint32_t rd, uint32_t rn, uint32_t imm) {
	if (imm < 256u) { j_dp_imm8(e, JC_AL, JOP_ADD, 0u, rd, rn, (uint8_t)imm); return; }
	j_movi32(e, JR12, imm); j_dp_reg(e, JC_AL, JOP_ADD, 0u, rd, rn, JR12);
}
static inline void j_sub_imm(struct jemit *e, uint32_t rd, uint32_t rn, uint32_t imm) {
	if (imm < 256u) { j_dp_imm8(e, JC_AL, JOP_SUB, 0u, rd, rn, (uint8_t)imm); return; }
	j_movi32(e, JR12, imm); j_dp_reg(e, JC_AL, JOP_SUB, 0u, rd, rn, JR12);
}
static inline void j_cmp_imm(struct jemit *e, uint32_t rn, uint32_t imm) {
	if (imm < 256u) { j_dp_imm8(e, JC_AL, JOP_CMP, 1u, 0u, rn, (uint8_t)imm); return; }
	j_movi32(e, JR12, imm); j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, rn, JR12);
}
static inline void j_umull(struct jemit *e, uint32_t rdlo, uint32_t rdhi, uint32_t rn, uint32_t rm) {
	je(e, 0xe0800090u | (rdhi << 16) | (rdlo << 12) | (rm << 8) | rn);
}
static inline void j_smull(struct jemit *e, uint32_t rdlo, uint32_t rdhi, uint32_t rn, uint32_t rm) {
	je(e, 0xe0c00090u | (rdhi << 16) | (rdlo << 12) | (rm << 8) | rn);
}
static inline void j_umlal(struct jemit *e, uint32_t rdlo, uint32_t rdhi, uint32_t rn, uint32_t rm) {
	je(e, 0xe0a00090u | (rdhi << 16) | (rdlo << 12) | (rm << 8) | rn);
}
static inline void j_mla(struct jemit *e, uint32_t rd, uint32_t rn, uint32_t rm, uint32_t ra) {
	je(e, 0xe0200090u | (rd << 16) | (ra << 12) | (rm << 8) | rn);
}
static inline void j_mul(struct jemit *e, uint32_t rd, uint32_t rn, uint32_t rm) {
	je(e, 0xe0000090u | (rd << 16) | (rm << 8) | rn);
}
/* Shift immediate (type: 0=LSL, 1=LSR, 2=ASR, 3=ROR) */
static inline void j_shift_imm(struct jemit *e, uint32_t rd, uint32_t rm, uint32_t stype, uint32_t amt) {
	if (amt == 0u) { if (rd != rm) j_mov(e, JC_AL, rd, rm); return; }
	je(e, 0xe1a00000u | (rd << 12) | ((amt & 31u) << 7) | ((stype & 3u) << 5) | rm);
}
static inline void j_shift_reg(struct jemit *e, uint32_t rd, uint32_t rm, uint32_t stype, uint32_t rs) {
	je(e, 0xe1a00010u | (rd << 12) | (rs << 8) | ((stype & 3u) << 5) | rm);
}
static inline void j_mrs_apsr(struct jemit *e, uint32_t rd) {
	je(e, 0xe10f0000u | (rd << 12));
}
static inline void j_msr_apsr_f(struct jemit *e, uint32_t rn) {
	je(e, 0xe128f000u | rn);
}
static inline void j_bx(struct jemit *e, uint32_t cond, uint32_t rm) {
	je(e, (cond << 28) | 0x012fff10u | rm);
}
static inline void j_push_frame(struct jemit *e) { je(e, 0xe92d4ff0u); } /* push {r4-r11, lr} */
static inline void j_pop_ret(struct jemit *e)    { je(e, 0xe8bd8ff0u); } /* pop  {r4-r11, pc} */
static inline uint32_t j_b_placeholder(struct jemit *e, uint32_t cond) {
	uint32_t idx = e->pos; je(e, (cond << 28) | 0x0a000000u); return idx;
}
static inline void j_patch_b(struct jemit *e, uint32_t idx, uint32_t target_idx) {
	if (idx >= e->cap) { e->oom = 1; return; }
	int32_t diff = (int32_t)target_idx - (int32_t)(idx + 2u);
	e->buf[idx] = (e->buf[idx] & 0xff000000u) | ((uint32_t)diff & 0x00ffffffu);
}

/* Load/store 64-bit guest register (rn=31 treated as XZR unless use_sp=1) */
static inline void j_load_g64(struct jemit *e, uint32_t reg, uint32_t rlo, uint32_t rhi, int use_sp) {
	if (reg < 31u) { j_ldr_imm(e, JC_AL, rlo, JR4, reg * 8u); j_ldr_imm(e, JC_AL, rhi, JR4, reg * 8u + 4u); }
	else if (use_sp) { j_ldr_imm(e, JC_AL, rlo, JR10, A64J_O_SP_REL); j_ldr_imm(e, JC_AL, rhi, JR10, A64J_O_SP_REL + 4u); }
	else { j_movi32(e, rlo, 0u); j_movi32(e, rhi, 0u); }
}
static inline void j_store_g64(struct jemit *e, uint32_t reg, uint32_t rlo, uint32_t rhi, int use_sp) {
	if (reg < 31u) { j_str_imm(e, JC_AL, rlo, JR4, reg * 8u); j_str_imm(e, JC_AL, rhi, JR4, reg * 8u + 4u); }
	else if (use_sp) { j_str_imm(e, JC_AL, rlo, JR10, A64J_O_SP_REL); j_str_imm(e, JC_AL, rhi, JR10, A64J_O_SP_REL + 4u); }
}
static inline void j_load_g32(struct jemit *e, uint32_t reg, uint32_t rd, int use_sp) {
	if (reg < 31u) j_ldr_imm(e, JC_AL, rd, JR4, reg * 8u);
	else if (use_sp) j_ldr_imm(e, JC_AL, rd, JR10, A64J_O_SP_REL);
	else j_movi32(e, rd, 0u);
}
static inline void j_store_g32z(struct jemit *e, uint32_t reg, uint32_t rs, int use_sp) {
	if (reg < 31u) { j_str_imm(e, JC_AL, rs, JR4, reg * 8u); j_movi32(e, JR12, 0u); j_str_imm(e, JC_AL, JR12, JR4, reg * 8u + 4u); }
	else if (use_sp) { j_str_imm(e, JC_AL, rs, JR10, A64J_O_SP_REL); j_movi32(e, JR12, 0u); j_str_imm(e, JC_AL, JR12, JR10, A64J_O_SP_REL + 4u); }
}
static inline void j_load_imm64(struct jemit *e, uint32_t rlo, uint32_t rhi, uint64_t v) {
	j_movi32(e, rlo, (uint32_t)v);
	j_movi32(e, rhi, (uint32_t)(v >> 32));
}
static inline void j_store_exit(struct jemit *e, uint64_t pc, uint32_t kind) {
	j_str_imm(e, JC_AL, JR5, JR11, A64J_JS_REM);
	j_load_imm64(e, JR0, JR1, pc);
	j_str_imm(e, JC_AL, JR0, JR11, A64J_JS_EXITPC);
	j_str_imm(e, JC_AL, JR1, JR11, A64J_JS_EXITPC + 4u);
	j_movi32(e, JR2, kind);
	j_str_imm(e, JC_AL, JR2, JR11, A64J_JS_KIND);
	j_pop_ret(e);
}
/* Direct-threaded PC-relative 'B <target_inner>' chaining (1 ARM32 cycle, 0-blx, 0 hash!).
 * Self-loops branch directly; cross-block edges emit a patchable 'B miss' placeholder
 * recorded in e->pend[] and linked/back-patched against jc->tbl & jc->edges[]. */
static inline void j_emit_chain_imm(struct jemit *e, uint64_t target_pc, uint64_t head_pc, uint32_t inner_idx) {
	if (target_pc == head_pc) {
		uint32_t bp = j_b_placeholder(e, JC_AL);
		j_patch_b(e, bp, inner_idx);
		return;
	}
	uint32_t bp = j_b_placeholder(e, JC_AL);
	uint32_t miss_idx = e->pos;
	j_patch_b(e, bp, miss_idx);
	if (!e->oom && bp < e->cap && e->n_pend < 4u) {
		e->pend[e->n_pend].dst_gpc = target_pc;
		e->pend[e->n_pend].patch_off = e->start_off + bp * 4u;
		e->pend[e->n_pend].orig_word = e->buf[bp];
		e->n_pend++;
	}
	j_store_exit(e, target_pc, 0u);
}

/* Indirect dynamic chain (for RET / BR / BLR): target_pc in (JR6, JR7).
 * Never strips poisoned PAC bits so failed AUT* misses the cache and faults -21. */
static inline void j_emit_chain_reg67(struct jemit *e, uint32_t is_arm64e) {
	(void)is_arm64e;
	/* hash matches a64_jit_hash(): mixes lo>>20 (DSC 0x180000000 vs main 0x100000000) & hi32 */
	j_shift_imm(e, JR0, JR6, 1u /* LSR */, 2u);
	j_shift_imm(e, JR1, JR6, 1u /* LSR */, 13u);
	j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR0, JR0, JR1);
	j_shift_imm(e, JR1, JR6, 1u /* LSR */, 20u);
	j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR0, JR0, JR1);
	j_shift_imm(e, JR1, JR7, 0u /* LSL */, 7u);
	j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR0, JR0, JR1);
	j_shift_imm(e, JR1, JR7, 0u /* LSL */, 10u);
	j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR0, JR0, JR1);
	j_movi32(e, JR12, A64_JIT_TBL_MASK);
	j_dp_reg(e, JC_AL, JOP_AND, 0u, JR0, JR0, JR12);
	j_shift_imm(e, JR0, JR0, 0u /* LSL */, 4u); /* * 16 */
	j_ldr_imm(e, JC_AL, JR1, JR11, A64J_JS_TBL);
	j_dp_reg(e, JC_AL, JOP_ADD, 0u, JR0, JR0, JR1);
	j_ldr_imm(e, JC_AL, JR1, JR0, 0u);
	j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, JR1, JR6);
	uint32_t m0 = j_b_placeholder(e, JC_NE);
	j_ldr_imm(e, JC_AL, JR1, JR0, 4u);
	j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, JR1, JR7);
	uint32_t m1 = j_b_placeholder(e, JC_NE);
	j_ldr_imm(e, JC_AL, JR1, JR0, 12u);
	j_ldr_imm(e, JC_AL, JR2, JR11, A64J_JS_GEN);
	j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, JR1, JR2);
	uint32_t m2 = j_b_placeholder(e, JC_NE);
	j_ldr_imm(e, JC_AL, JR12, JR0, 8u);
	j_add_imm(e, JR12, JR12, 4u);
	j_bx(e, JC_AL, JR12);
	uint32_t miss = e->pos;
	j_patch_b(e, m0, miss);
	j_patch_b(e, m1, miss);
	j_patch_b(e, m2, miss);
	j_str_imm(e, JC_AL, JR5, JR11, A64J_JS_REM);
	j_str_imm(e, JC_AL, JR6, JR11, A64J_JS_EXITPC);
	j_str_imm(e, JC_AL, JR7, JR11, A64J_JS_EXITPC + 4u);
	j_movi32(e, JR2, 0u);
	j_str_imm(e, JC_AL, JR2, JR11, A64J_JS_KIND);
	j_pop_ret(e);
}

/* Compute exact 64-bit AArch64 NZCV into vm->nzcv from ARM32 APSR (after adds/adcs or subs/sbcs)
 * Clobbers JR12, JR3; expects 64-bit result in (rlo, rhi). */
static inline void j_save_nzcv64(struct jemit *e, uint32_t rlo, uint32_t rhi) {
	j_mrs_apsr(e, JR12);
	j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR3, rlo, rhi);
	/* bic r12, r12, #0x40000000 (clear Z) */
	je(e, 0xe3cc0101u | (JR12 << 16) | (JR12 << 12));
	j_cmp_imm(e, JR3, 0u);
	/* orreq r12, r12, #0x40000000 (set Z if (rlo|rhi)==0) */
	je(e, 0x038c0101u | (JR12 << 16) | (JR12 << 12));
	j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
}
static inline void j_save_nzcv32(struct jemit *e) {
	j_mrs_apsr(e, JR12);
	j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
}

/* Shared out-of-line 0-blx TLB lookup subroutines emitted once at code_va+0.
 * Called via PC-relative 'BL' (4 B, hardware RSB predicted, 0 'blx r*'!).
 * Epoch invariant maintained by a64_run_jit(): slots are cleared whenever js->ep changes,
 * so no per-access epoch comparison is needed inside the hot stub!
 * Inputs: (JR6, JR7)=guest addr, JR3=size in {1,2,4,8,16}, JR11=&jc->js, JR14=ret.
 * Output: JR0=host VA (nonzero) on hit, 0 on miss. Preserves JR4..JR11, JR14. */
static inline void j_emit_one_slot_check(struct jemit *e, uint32_t o_bl, uint32_t o_bh,
	uint32_t o_el, uint32_t o_h, uint32_t o_prot, int want_w, uint32_t *miss_out, int *n_miss)
{
	if (want_w) {
		j_ldr_imm(e, JC_AL, JR0, JR11, o_prot);
		j_dp_imm8(e, JC_AL, JOP_TST, 1u, 0u, JR0, 2u);
		miss_out[(*n_miss)++] = j_b_placeholder(e, JC_EQ);
	}
	j_ldr_imm(e, JC_AL, JR0, JR11, o_bh);
	j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, JR7, JR0);
	miss_out[(*n_miss)++] = j_b_placeholder(e, JC_NE);
	j_ldr_imm(e, JC_AL, JR0, JR11, o_bl);
	j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, JR6, JR0);
	miss_out[(*n_miss)++] = j_b_placeholder(e, JC_CC);
	j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR1, JR6, JR3);
	miss_out[(*n_miss)++] = j_b_placeholder(e, JC_CS);
	j_ldr_imm(e, JC_AL, JR2, JR11, o_el);
	j_dp_reg(e, JC_AL, JOP_CMP, 1u, 0u, JR1, JR2);
	miss_out[(*n_miss)++] = j_b_placeholder(e, JC_HI);
	j_dp_reg(e, JC_AL, JOP_SUB, 0u, JR0, JR6, JR0);
	j_ldr_imm(e, JC_AL, JR1, JR11, o_h);
	j_dp_reg(e, JC_AL, JOP_ADD, 0u, JR0, JR1, JR0);
	j_bx(e, JC_AL, JLR);
}

static inline void a64_jit_emit_stubs(struct a64_jit_ctx *jc) {
	struct jemit se;
	se.buf = (uint32_t *)jc->rw_va;
	se.pos = 0u;
	se.cap = 256u;
	se.oom = 0;

	/* stub_stk: single RW stack cache */
	jc->stub_stk_off = se.pos * 4u;
	j_cmp_imm(&se, JR3, 4u);
	uint32_t sa = j_b_placeholder(&se, JC_CC);
	j_dp_imm8(&se, JC_AL, JOP_TST, 1u, 0u, JR6, 3u);
	uint32_t s_un = j_b_placeholder(&se, JC_NE);
	j_patch_b(&se, sa, se.pos);
	uint32_t sm[8]; int nsm = 0;
	j_emit_one_slot_check(&se, A64J_JS_STK_BL, A64J_JS_STK_BH, A64J_JS_STK_EL, A64J_JS_STK_H, 0u, 0, sm, &nsm);
	uint32_t sf = se.pos;
	j_patch_b(&se, s_un, sf);
	for (int i = 0; i < nsm; i++) j_patch_b(&se, sm[i], sf);
	j_movi32(&se, JR0, 0u);
	j_bx(&se, JC_AL, JLR);

	/* stub_d01_r & stub_d01_w: 2-entry non-stack data TLB (d0 then d1) */
	for (int w = 0; w < 2; w++) {
		uint32_t soff = se.pos * 4u;
		if (w == 0) jc->stub_d01_r_off = soff; else jc->stub_d01_w_off = soff;
		j_cmp_imm(&se, JR3, 4u);
		uint32_t da = j_b_placeholder(&se, JC_CC);
		j_dp_imm8(&se, JC_AL, JOP_TST, 1u, 0u, JR6, 3u);
		uint32_t dun = j_b_placeholder(&se, JC_NE);
		j_patch_b(&se, da, se.pos);
		uint32_t m0[8], m1[8]; int nm0 = 0, nm1 = 0;
		j_emit_one_slot_check(&se, A64J_JS_D0_BL, A64J_JS_D0_BH, A64J_JS_D0_EL, A64J_JS_D0_H, A64J_JS_D0_PROT, w, m0, &nm0);
		uint32_t t1 = se.pos;
		for (int i = 0; i < nm0; i++) j_patch_b(&se, m0[i], t1);
		j_emit_one_slot_check(&se, A64J_JS_D1_BL, A64J_JS_D1_BH, A64J_JS_D1_EL, A64J_JS_D1_H, A64J_JS_D1_PROT, w, m1, &nm1);
		uint32_t df = se.pos;
		j_patch_b(&se, dun, df);
		for (int i = 0; i < nm1; i++) j_patch_b(&se, m1[i], df);
		j_movi32(&se, JR0, 0u);
		j_bx(&se, JC_AL, JLR);
	}
	uint32_t bytes = (se.pos * 4u + 3u) & ~3u;
	__asm__ volatile("dmb sy" ::: "memory");
	j_icache_inv(jc->rw_va, bytes);
	j_icache_inv(jc->code_va, bytes);
	jc->stub_bytes = bytes;
	jc->code_used = bytes;
}

/* Compact 0-blx PC-relative 'BL <stub>' call (16 B hit path, hardware RSB predicted!).
 * Guest addr in (JR6, JR7); size in {1,2,4,8,16}.
 * On miss: restores r5 += (block_len - cur_idx), stores exit_pc = cur_pc, kind = 2, pops. */
static inline void j_emit_addr_check(
	struct jemit *e, int is_stack, int want_w, uint32_t sz,
	uint64_t cur_pc, uint32_t cur_idx, uint32_t *patch_n_fixups, uint32_t *n_fixups)
{
	uint32_t soff = is_stack ? e->stub_stk_off : (want_w ? e->stub_d01_w_off : e->stub_d01_r_off);
	j_movi32(e, JR3, sz);
	int32_t cur_w = (int32_t)((e->start_off >> 2) + e->pos);
	int32_t tgt_w = (int32_t)(soff >> 2);
	int32_t diff = tgt_w - (cur_w + 2);
	je(e, 0xeb000000u | ((uint32_t)diff & 0x00ffffffu)); /* bl <stub> */
	j_cmp_imm(e, JR0, 0u);
	uint32_t ok_jmp = j_b_placeholder(e, JC_NE);
	if (*n_fixups < 64u) {
		patch_n_fixups[*n_fixups] = (e->pos << 8) | (cur_idx & 0xffu);
		(*n_fixups)++;
	}
	je(e, 0xe2855000u); /* add r5, r5, #imm (patched) */
	j_store_exit(e, cur_pc, 2u);
	j_patch_b(e, ok_jmp, e->pos);
}

static inline void j_emit_load_from_r0(struct jemit *e, uint32_t sz_log, uint32_t rt) {
	if (rt >= 31u) return;
	if (sz_log == 3u) {
		j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
		j_ldr_imm(e, JC_AL, JR3, JR0, 4u);
		j_store_g64(e, rt, JR2, JR3, 0);
	} else if (sz_log == 2u) {
		j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
		j_store_g32z(e, rt, JR2, 0);
	} else if (sz_log == 1u) {
		j_ldrh(e, JR2, JR0);
		j_store_g32z(e, rt, JR2, 0);
	} else {
		j_ldrb_imm(e, JR2, JR0, 0u);
		j_store_g32z(e, rt, JR2, 0);
	}
}
static inline void j_emit_store_to_r0(struct jemit *e, uint32_t sz_log, uint32_t rt) {
	j_load_g64(e, rt, JR2, JR3, 0);
	if (sz_log == 3u) {
		j_str_imm(e, JC_AL, JR2, JR0, 0u);
		j_str_imm(e, JC_AL, JR3, JR0, 4u);
	} else if (sz_log == 2u) {
		j_str_imm(e, JC_AL, JR2, JR0, 0u);
	} else if (sz_log == 1u) {
		j_strh(e, JR2, JR0);
	} else {
		j_strb_imm(e, JR2, JR0, 0u);
	}
}

/* Emit a shifted 64-bit value from (rlo, rhi) into (olo, ohi); clobbers JR12 */
static inline void j_shift64_imm(struct jemit *e, uint32_t rlo, uint32_t rhi, uint32_t stype, uint32_t amt, uint32_t olo, uint32_t ohi) {
	if (amt == 0u) {
		if (olo != rlo) j_mov(e, JC_AL, olo, rlo);
		if (ohi != rhi) j_mov(e, JC_AL, ohi, rhi);
		return;
	}
	if (stype == 0u) { /* LSL */
		if (amt >= 32u) {
			j_shift_imm(e, ohi, rlo, 0u, amt - 32u);
			j_movi32(e, olo, 0u);
		} else {
			j_shift_imm(e, ohi, rhi, 0u, amt);
			j_shift_imm(e, JR12, rlo, 1u, 32u - amt);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, ohi, ohi, JR12);
			j_shift_imm(e, olo, rlo, 0u, amt);
		}
	} else if (stype == 1u) { /* LSR */
		if (amt >= 32u) {
			j_shift_imm(e, olo, rhi, 1u, amt - 32u);
			j_movi32(e, ohi, 0u);
		} else {
			j_shift_imm(e, olo, rlo, 1u, amt);
			j_shift_imm(e, JR12, rhi, 0u, 32u - amt);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, olo, olo, JR12);
			j_shift_imm(e, ohi, rhi, 1u, amt);
		}
	} else { /* ASR */
		if (amt >= 32u) {
			j_shift_imm(e, olo, rhi, 2u, (amt == 32u) ? 0u : (amt - 32u));
			if (amt == 32u) j_mov(e, JC_AL, olo, rhi);
			j_shift_imm(e, ohi, rhi, 2u, 31u);
		} else {
			j_shift_imm(e, olo, rlo, 1u, amt);
			j_shift_imm(e, JR12, rhi, 0u, 32u - amt);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, olo, olo, JR12);
			j_shift_imm(e, ohi, rhi, 2u, amt);
		}
	}
}

/* Emit 64-bit ROR from (rlo, rhi) into (olo, ohi); clobbers JR2, JR3, JR12 */
static inline void j_shift64_ror(struct jemit *e, uint32_t rlo, uint32_t rhi, uint32_t amt, uint32_t olo, uint32_t ohi) {
	amt &= 63u;
	if (amt == 0u) {
		if (olo != rlo) j_mov(e, JC_AL, olo, rlo);
		if (ohi != rhi) j_mov(e, JC_AL, ohi, rhi);
		return;
	}
	if (amt == 32u) {
		j_mov(e, JC_AL, JR2, rlo);
		j_mov(e, JC_AL, JR3, rhi);
		j_mov(e, JC_AL, olo, JR3);
		j_mov(e, JC_AL, ohi, JR2);
		return;
	}
	if (amt > 32u) {
		j_mov(e, JC_AL, JR2, rhi);
		j_mov(e, JC_AL, JR3, rlo);
		amt -= 32u;
	} else {
		j_mov(e, JC_AL, JR2, rlo);
		j_mov(e, JC_AL, JR3, rhi);
	}
	j_shift_imm(e, olo, JR2, 1u, amt);
	j_shift_imm(e, JR12, JR3, 0u, 32u - amt);
	j_dp_reg(e, JC_AL, JOP_ORR, 0u, olo, olo, JR12);
	j_shift_imm(e, ohi, JR3, 1u, amt);
	j_shift_imm(e, JR12, JR2, 0u, 32u - amt);
	j_dp_reg(e, JC_AL, JOP_ORR, 0u, ohi, ohi, JR12);
}

/* Translate a single non-terminating ARM64 instruction. Returns 1 if translated, 0 to end block. */
static inline int a64_jit_emit_op(
	struct jemit *e, uint32_t insn, uint64_t pc, uint32_t idx,
	uint32_t *patch_n_fixups, uint32_t *n_fixups)
{
	/* NOP */
	if (insn == 0xd503201fu) return 1;

	/* MOVZ / MOVN / MOVK (32/64) */
	if ((insn & 0x1f800000u) == 0x12800000u) {
		uint32_t is64 = insn >> 31, opc = (insn >> 29) & 3u, hw = (insn >> 21) & 3u;
		uint32_t rd = insn & 31u;
		uint64_t imm16 = (uint64_t)((insn >> 5) & 0xffffu);
		if (opc == 1u || (!is64 && hw >= 2u)) return 0;
		if (rd >= 31u) return 1;
		if (opc == 2u) { /* MOVZ */
			uint64_t v = imm16 << (hw * 16u);
			j_load_imm64(e, JR6, JR7, v);
			j_store_g64(e, rd, JR6, JR7, 0);
			return 1;
		}
		if (opc == 0u) { /* MOVN */
			uint64_t v = ~(imm16 << (hw * 16u));
			if (!is64) v &= 0xffffffffull;
			j_load_imm64(e, JR6, JR7, v);
			j_store_g64(e, rd, JR6, JR7, 0);
			return 1;
		}
		if (opc == 3u) { /* MOVK */
			j_load_g64(e, rd, JR6, JR7, 0);
			uint32_t word_sel = (hw >= 2u) ? JR7 : JR6;
			uint32_t sh = (hw & 1u) * 16u;
			uint32_t mask = ~(0xffffu << sh);
			j_movi32(e, JR12, mask);
			j_dp_reg(e, JC_AL, JOP_AND, 0u, word_sel, word_sel, JR12);
			if (imm16) {
				j_movi32(e, JR12, (uint32_t)imm16 << sh);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, word_sel, word_sel, JR12);
			}
			if (!is64) j_movi32(e, JR7, 0u);
			j_store_g64(e, rd, JR6, JR7, 0);
			return 1;
		}
		return 0;
	}

	/* ADD / ADDS / SUB / SUBS immediate (32/64, SP when setflags==0) */
	if ((insn & 0x1f000000u) == 0x11000000u) {
		uint32_t is64 = insn >> 31, is_sub = (insn >> 30) & 1u, setf = (insn >> 29) & 1u;
		uint32_t sh = (insn >> 22) & 1u;
		uint32_t imm = ((insn >> 10) & 0xfffu) << (sh ? 12u : 0u);
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		j_movi32(e, JR8, imm);
		if (is64) {
			j_movi32(e, JR9, 0u);
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, setf, JR7, JR7, JR9);
			if (setf) j_save_nzcv64(e, JR6, JR7);
			if (!setf || rd < 31u) j_store_g64(e, rd, JR6, JR7, !setf);
		} else {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, setf, JR6, JR6, JR8);
			if (setf) j_save_nzcv32(e);
			if (!setf || rd < 31u) j_store_g32z(e, rd, JR6, !setf);
		}
		return 1;
	}

	/* ADD / ADDS / SUB / SUBS extended register (32/64) */
	if ((insn & 0x1f200000u) == 0x0b200000u) {
		uint32_t is64 = insn >> 31, is_sub = (insn >> 30) & 1u, setf = (insn >> 29) & 1u;
		uint32_t rm = (insn >> 16) & 31u, opt = (insn >> 13) & 7u, imm3 = (insn >> 10) & 7u;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (imm3 > 4u) return 0;
		j_load_g64(e, rn, JR6, JR7, 1);
		j_load_g64(e, rm, JR8, JR9, 0);
		if (opt == 0u) { /* UXTB */
			j_dp_imm8(e, JC_AL, JOP_AND, 0u, JR8, JR8, 0xffu);
			j_movi32(e, JR9, 0u);
		} else if (opt == 1u) { /* UXTH */
			je(e, 0xe6ff8078u); /* uxth r8, r8 */
			j_movi32(e, JR9, 0u);
		} else if (opt == 2u) { /* UXTW */
			j_movi32(e, JR9, 0u);
		} else if (opt == 4u) { /* SXTB */
			je(e, 0xe6af8078u); /* sxtb r8, r8 */
			if (is64) j_shift_imm(e, JR9, JR8, 2u, 31u);
		} else if (opt == 5u) { /* SXTH */
			je(e, 0xe6bf8078u); /* sxth r8, r8 */
			if (is64) j_shift_imm(e, JR9, JR8, 2u, 31u);
		} else if (opt == 6u) { /* SXTW */
			if (is64) j_shift_imm(e, JR9, JR8, 2u, 31u);
		}
		if (imm3 > 0u) {
			if (is64) j_shift64_imm(e, JR8, JR9, 0u, imm3, JR8, JR9);
			else j_shift_imm(e, JR8, JR8, 0u, imm3);
		}
		if (is64) {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, setf, JR7, JR7, JR9);
			if (setf) j_save_nzcv64(e, JR6, JR7);
			if (!setf || rd < 31u) j_store_g64(e, rd, JR6, JR7, !setf);
		} else {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, setf, JR6, JR6, JR8);
			if (setf) j_save_nzcv32(e);
			if (!setf || rd < 31u) j_store_g32z(e, rd, JR6, !setf);
		}
		return 1;
	}

	/* ADD / ADDS / SUB / SUBS shifted register (32/64, shift in {LSL, LSR, ASR}) */
	if ((insn & 0x1f200000u) == 0x0b000000u) {
		uint32_t is64 = insn >> 31, is_sub = (insn >> 30) & 1u, setf = (insn >> 29) & 1u;
		uint32_t stype = (insn >> 22) & 3u, rm = (insn >> 16) & 31u, amt = (insn >> 10) & 63u;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (stype == 3u) return 0;
		if (!is64 && amt >= 32u) return 0;
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_g64(e, rm, JR8, JR9, 0);
		if (amt) {
			if (is64) j_shift64_imm(e, JR8, JR9, stype, amt, JR8, JR9);
			else j_shift_imm(e, JR8, JR8, stype, amt);
		}
		if (is64) {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, setf, JR7, JR7, JR9);
			if (setf) j_save_nzcv64(e, JR6, JR7);
			if (rd < 31u) j_store_g64(e, rd, JR6, JR7, 0);
		} else {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, setf, JR6, JR6, JR8);
			if (setf) j_save_nzcv32(e);
			if (rd < 31u) j_store_g32z(e, rd, JR6, 0);
		}
		return 1;
	}

		/* Logical shifted register: AND/ORR/EOR/ANDS/BIC/ORN/EON (32/64) */
	if ((insn & 0x1f000000u) == 0x0a000000u) {
		uint32_t is64 = insn >> 31, opc = (insn >> 29) & 3u, stype = (insn >> 22) & 3u, nbit = (insn >> 21) & 1u;
		uint32_t rm = (insn >> 16) & 31u, amt = (insn >> 10) & 63u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (!is64 && amt >= 32u) return 0;
		if (nbit && opc == 3u) return 0; /* BICS rare */
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_g64(e, rm, JR8, JR9, 0);
		if (amt) {
			if (is64 && stype == 3u) j_shift64_ror(e, JR8, JR9, amt, JR8, JR9);
			else if (is64) j_shift64_imm(e, JR8, JR9, stype, amt, JR8, JR9);
			else j_shift_imm(e, JR8, JR8, stype, amt);
		}
		if (nbit) {
			j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR8, 0u, JR8);
			if (is64) j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR9, 0u, JR9);
		}
		uint32_t op = (opc == 0u || opc == 3u) ? JOP_AND : (opc == 1u ? JOP_ORR : JOP_EOR);
		j_dp_reg(e, JC_AL, op, (opc == 3u) ? 1u : 0u, JR6, JR6, JR8);
		if (is64) {
			j_dp_reg(e, JC_AL, op, 0u, JR7, JR7, JR9);
			if (opc == 3u) {
				/* N = r7[31], Z = ((r6|r7)==0), C=0, V=0 */
				j_dp_reg(e, JC_AL, JOP_TST, 1u, 0u, JR7, JR7);
				j_movi32(e, JR12, 0u);
				j_movi32_c(e, JC_MI, JR12, A64_NZCV_N);
				j_dp_reg(e, JC_AL, JOP_ORR, 1u, JR3, JR6, JR7);
				je(e, 0x038c0101u | (JR12 << 16) | (JR12 << 12));
				j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
			}
			if (rd < 31u) j_store_g64(e, rd, JR6, JR7, 0);
		} else {
			if (opc == 3u) {
				j_mrs_apsr(e, JR12);
				/* Clear C/V (0x30000000 = ROR(3, 4) -> rotate=2, imm8=3) for logical ANDS/TST */
				je(e, 0xe3cc0203u | (JR12 << 16) | (JR12 << 12));
				j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
			}
			if (rd < 31u) j_store_g32z(e, rd, JR6, 0);
		}
		return 1;
	}

	/* Logical immediate: AND/ORR/EOR/ANDS (32/64) */
	if ((insn & 0x1f800000u) == 0x12000000u) {
		uint32_t is64 = insn >> 31, opc = (insn >> 29) & 3u, nbit = (insn >> 22) & 1u;
		uint32_t immr = (insn >> 16) & 63u, imms = (insn >> 10) & 63u;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		uint64_t imm = 0ull, tmask = 0ull;
		if (a64_decode_bitmasks(nbit, imms, immr, is64 ? 64u : 32u, &imm, &tmask) != 0) return 0;
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_imm64(e, JR8, JR9, imm);
		uint32_t op = (opc == 0u || opc == 3u) ? JOP_AND : (opc == 1u ? JOP_ORR : JOP_EOR);
		j_dp_reg(e, JC_AL, op, (opc == 3u && !is64) ? 1u : 0u, JR6, JR6, JR8);
		if (is64) {
			j_dp_reg(e, JC_AL, op, 0u, JR7, JR7, JR9);
			if (opc == 3u) {
				j_dp_reg(e, JC_AL, JOP_TST, 1u, 0u, JR7, JR7);
				j_movi32(e, JR12, 0u);
				j_movi32_c(e, JC_MI, JR12, A64_NZCV_N);
				j_dp_reg(e, JC_AL, JOP_ORR, 1u, JR3, JR6, JR7);
				je(e, 0x038c0101u | (JR12 << 16) | (JR12 << 12));
				j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
			}
			if (opc != 3u) j_store_g64(e, rd, JR6, JR7, 1);
			else if (rd < 31u) j_store_g64(e, rd, JR6, JR7, 0);
		} else {
			if (opc == 3u) {
				j_mrs_apsr(e, JR12);
				je(e, 0xe3cc0203u | (JR12 << 16) | (JR12 << 12)); /* bic r12, r12, #0x30000000 */
				j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
			}
			if (opc != 3u) j_store_g32z(e, rd, JR6, 1);
			else if (rd < 31u) j_store_g32z(e, rd, JR6, 0);
		}
		return 1;
	}

	/* EXTR (32/64, incl. ROR imm when Rn == Rm) — hot in SHA-256 & AES! */
	if ((insn & 0x1f800000u) == 0x13800000u) {
		uint32_t is64 = insn >> 31, nbit = (insn >> 22) & 1u, o0 = (insn >> 21) & 1u;
		uint32_t rm = (insn >> 16) & 31u, lsb = (insn >> 10) & 63u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (nbit != is64 || o0 != 0u || (!is64 && lsb >= 32u)) return 0;
		if (rd >= 31u) return 1;
		if (lsb == 0u) {
			j_load_g64(e, rm, JR6, JR7, 0);
			if (is64) j_store_g64(e, rd, JR6, JR7, 0);
			else j_store_g32z(e, rd, JR6, 0);
			return 1;
		}
		if (!is64) {
			j_load_g64(e, rm, JR6, JR7, 0);
			if (rn == rm) {
				j_shift_imm(e, JR6, JR6, 3u /* ROR */, lsb);
			} else {
				j_shift_imm(e, JR6, JR6, 1u /* LSR */, lsb);
				j_load_g64(e, rn, JR8, JR9, 0);
				j_shift_imm(e, JR8, JR8, 0u /* LSL */, 32u - lsb);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
			}
			j_store_g32z(e, rd, JR6, 0);
		} else {
			j_load_g64(e, rm, JR6, JR7, 0);
			j_shift64_imm(e, JR6, JR7, 1u /* LSR */, lsb, JR6, JR7);
			j_load_g64(e, rn, JR8, JR9, 0);
			j_shift64_imm(e, JR8, JR9, 0u /* LSL */, 64u - lsb, JR8, JR9);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR7, JR7, JR9);
			j_store_g64(e, rd, JR6, JR7, 0);
		}
		return 1;
	}

	/* BFM: 32-bit & 64-bit BFI/BFXIL (#554 JIT v6) */
	if ((insn & 0x1f800000u) == 0x13000000u && ((insn >> 29) & 3u) == 1u) {
		uint32_t is64 = insn >> 31, nbit = (insn >> 22) & 1u;
		uint32_t immr = (insn >> 16) & 63u, imms = (insn >> 10) & 63u;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (nbit != is64) return 0;
		if (rd >= 31u) return 1;
		if (is64 && immr == 32u && imms == 31u) {
			j_load_g64(e, rd, JR6, JR7, 0);
			j_load_g64(e, rn, JR8, JR9, 0);
			j_store_g64(e, rd, JR6, JR8, 0);
			return 1;
		}
		if (is64 && immr < 64u && imms < 64u) {
			if (imms < immr) { /* BFI 64 */
				uint32_t lsb = (64u - immr) & 63u, w = imms + 1u;
				if (lsb + w > 64u) return 0;
				uint64_t wmask = (w == 64u) ? ~0ull : ((1ull << w) - 1ull);
				uint64_t clr = ~(wmask << lsb);
				j_load_g64(e, rd, JR6, JR7, 0);
				j_load_imm64(e, JR2, JR3, clr);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR6, JR6, JR2);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR7, JR7, JR3);
				j_load_g64(e, rn, JR8, JR9, 0);
				j_load_imm64(e, JR2, JR3, wmask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR8, JR8, JR2);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR9, JR9, JR3);
				if (lsb) j_shift64_imm(e, JR8, JR9, 0u, lsb, JR8, JR9);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR7, JR7, JR9);
				j_store_g64(e, rd, JR6, JR7, 0);
				return 1;
			} else { /* BFXIL 64 */
				uint32_t w = imms - immr + 1u;
				uint64_t wmask = (w == 64u) ? ~0ull : ((1ull << w) - 1ull);
				j_load_g64(e, rd, JR6, JR7, 0);
				j_load_imm64(e, JR2, JR3, ~wmask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR6, JR6, JR2);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR7, JR7, JR3);
				j_load_g64(e, rn, JR8, JR9, 0);
				if (immr) j_shift64_imm(e, JR8, JR9, 1u, immr, JR8, JR9);
				j_load_imm64(e, JR2, JR3, wmask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR8, JR8, JR2);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR9, JR9, JR3);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR7, JR7, JR9);
				j_store_g64(e, rd, JR6, JR7, 0);
				return 1;
			}
		}
		if (!is64 && immr < 32u && imms < 32u) {
			if (imms < immr) { /* BFI */
				uint32_t lsb = (32u - immr) & 31u, w = imms + 1u;
				if (lsb + w > 32u) return 0;
				uint32_t wmask = (w == 32u) ? 0xffffffffu : ((1u << w) - 1u);
				uint32_t clr = ~(wmask << lsb);
				j_load_g64(e, rd, JR6, JR7, 0);
				j_movi32(e, JR12, clr);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR6, JR6, JR12);
				j_load_g64(e, rn, JR8, JR9, 0);
				j_movi32(e, JR12, wmask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR8, JR8, JR12);
				if (lsb) j_shift_imm(e, JR8, JR8, 0u, lsb);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
				j_store_g32z(e, rd, JR6, 0);
				return 1;
			} else { /* BFXIL */
				uint32_t w = imms - immr + 1u;
				uint32_t wmask = (w == 32u) ? 0xffffffffu : ((1u << w) - 1u);
				j_load_g64(e, rd, JR6, JR7, 0);
				j_movi32(e, JR12, ~wmask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR6, JR6, JR12);
				j_load_g64(e, rn, JR8, JR9, 0);
				if (immr) j_shift_imm(e, JR8, JR8, 1u, immr);
				j_movi32(e, JR12, wmask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR8, JR8, JR12);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
				j_store_g32z(e, rd, JR6, 0);
				return 1;
			}
		}
		return 0;
	}

	/* UBFM (LSL/LSR/UBFX/UXTB/UXTH) 32/64 */
	if ((insn & 0x7f800000u) == 0x53000000u) {
		uint32_t is64 = insn >> 31, immr = (insn >> 16) & 63u, imms = (insn >> 10) & 63u;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		uint32_t width = is64 ? 64u : 32u;
		if (imms >= immr) {
			/* UBFX: (src >> immr) & ((1<<(imms-immr+1))-1) */
			uint32_t len = imms - immr + 1u;
			j_load_g64(e, rn, JR6, JR7, 0);
			if (is64) j_shift64_imm(e, JR6, JR7, 1u, immr, JR6, JR7);
			else j_shift_imm(e, JR6, JR6, 1u, immr);
			if (len < width) {
				uint64_t mask = (len >= 64u) ? ~0ull : ((1ull << len) - 1ull);
				j_load_imm64(e, JR8, JR9, mask);
				j_dp_reg(e, JC_AL, JOP_AND, 0u, JR6, JR6, JR8);
				if (is64) j_dp_reg(e, JC_AL, JOP_AND, 0u, JR7, JR7, JR9);
			}
			if (is64) j_store_g64(e, rd, JR6, JR7, 0);
			else j_store_g32z(e, rd, JR6, 0);
			return 1;
		}
		/* LSL imm: imms == width - 1 - sh (i.e. imms + 1 == immr) */
		if (imms + 1u == immr) {
			uint32_t sh = width - immr;
			j_load_g64(e, rn, JR6, JR7, 0);
			if (is64) { j_shift64_imm(e, JR6, JR7, 0u, sh, JR6, JR7); j_store_g64(e, rd, JR6, JR7, 0); }
			else { j_shift_imm(e, JR6, JR6, 0u, sh); j_store_g32z(e, rd, JR6, 0); }
			return 1;
		}
		return 0;
	}

	/* SBFM (ASR imm / SXTB / SXTH / SXTW) 32/64 */
	if ((insn & 0x7f800000u) == 0x13000000u) {
		uint32_t is64 = insn >> 31, immr = (insn >> 16) & 63u, imms = (insn >> 10) & 63u;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		uint32_t width = is64 ? 64u : 32u;
		if (imms == width - 1u) { /* ASR imm */
			j_load_g64(e, rn, JR6, JR7, 0);
			if (is64) { j_shift64_imm(e, JR6, JR7, 2u, immr, JR6, JR7); j_store_g64(e, rd, JR6, JR7, 0); }
			else { j_shift_imm(e, JR6, JR6, 2u, immr); j_store_g32z(e, rd, JR6, 0); }
			return 1;
		}
		if (immr == 0u && (imms == 7u || imms == 15u || (is64 && imms == 31u))) {
			j_load_g32(e, rn, JR6, 0);
			if (imms == 7u) je(e, 0xe6af6076u);       /* sxtb r6, r6 */
			else if (imms == 15u) je(e, 0xe6bf6076u); /* sxth r6, r6 */
			if (is64) {
				j_shift_imm(e, JR7, JR6, 2u, 31u);
				j_store_g64(e, rd, JR6, JR7, 0);
			} else {
				j_store_g32z(e, rd, JR6, 0);
			}
			return 1;
		}
		return 0;
	}

	/* LDRSB / LDRSH unsigned imm (32/64) */
	if ((insn & 0x3f800000u) == 0x39800000u) {
		uint32_t sz_log = insn >> 30, sz = 1u << sz_log, opc = (insn >> 22) & 3u;
		if (sz_log > 1u || opc < 2u) return 0;
		uint32_t imm = ((insn >> 10) & 0xfffu) << sz_log;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (imm) {
			j_movi32(e, JR12, imm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR12);
			j_dp_imm8(e, JC_AL, JOP_ADC, 0u, JR7, JR7, 0u);
		}
		j_emit_addr_check(e, (rn == 31u), 0, sz, pc, idx, patch_n_fixups, n_fixups);
		if (rt < 31u) {
			if (sz_log == 0u) { j_ldrb_imm(e, JR2, JR0, 0u); je(e, 0xe6af2072u); /* sxtb r2, r2 */ }
			else              { j_ldrh(e, JR2, JR0);         je(e, 0xe6bf2072u); /* sxth r2, r2 */ }
			if (opc == 2u) { j_shift_imm(e, JR3, JR2, 2u, 31u); j_store_g64(e, rt, JR2, JR3, 0); }
			else           { j_store_g32z(e, rt, JR2, 0); }
		}
		return 1;
	}

	/* LDRSW unsigned imm */
	if ((insn & 0xffc00000u) == 0xb9800000u) {
		uint32_t imm = ((insn >> 10) & 0xfffu) << 2;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (imm) {
			j_movi32(e, JR12, imm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR12);
			j_dp_imm8(e, JC_AL, JOP_ADC, 0u, JR7, JR7, 0u);
		}
		j_emit_addr_check(e, (rn == 31u), 0, 4u, pc, idx, patch_n_fixups, n_fixups);
		if (rt < 31u) {
			j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
			j_shift_imm(e, JR3, JR2, 2u, 31u);
			j_store_g64(e, rt, JR2, JR3, 0);
		}
		return 1;
	}

	/* LDRSW pre-index / post-index imm9 */
	if ((insn & 0xffe00400u) == 0xb8800400u) {
		uint32_t is_pre = (insn >> 11) & 1u;
		int32_t simm = (int32_t)a64_sext((insn >> 12) & 0x1ffu, 9u);
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		if (rn == rt && rn != 31u) return 0;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (is_pre && simm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)(int64_t)simm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_emit_addr_check(e, (rn == 31u), 0, 4u, pc, idx, patch_n_fixups, n_fixups);
		if (rt < 31u) {
			j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
			j_shift_imm(e, JR3, JR2, 2u, 31u);
			j_store_g64(e, rt, JR2, JR3, 0);
		}
		if (!is_pre && simm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)(int64_t)simm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_store_g64(e, rn, JR6, JR7, 1);
		return 1;
	}

	/* LDRSW register offset (UXTW=2, LSL=3, SXTW=6) */
	if ((insn & 0xffe00c00u) == 0xb8a00800u) {
		uint32_t rm = (insn >> 16) & 31u, opt = (insn >> 13) & 7u, sbit = (insn >> 12) & 1u;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		if (opt != 2u && opt != 3u && opt != 6u) return 0;
		j_load_g64(e, rn, JR6, JR7, 1);
		j_load_g64(e, rm, JR8, JR9, 0);
		if (opt == 2u) j_movi32(e, JR9, 0u);
		else if (opt == 6u) j_shift_imm(e, JR9, JR8, 2u, 31u);
		if (sbit) j_shift64_imm(e, JR8, JR9, 0u, 2u, JR8, JR9);
		j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
		j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		j_emit_addr_check(e, (rn == 31u), 0, 4u, pc, idx, patch_n_fixups, n_fixups);
		if (rt < 31u) {
			j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
			j_shift_imm(e, JR3, JR2, 2u, 31u);
			j_store_g64(e, rt, JR2, JR3, 0);
		}
		return 1;
	}

	/* Data-processing (1-source): RBIT, REV16, REV32/REV, CLZ, CLS (32/64) — native Cortex-A7! */
	if ((insn & 0x5fe00000u) == 0x5ac00000u && ((insn >> 16) & 0x1fu) == 0u) {
		uint32_t is64 = insn >> 31, opc2 = (insn >> 10) & 0x3fu;
		uint32_t rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (opc2 > 5u) return 0;
		if (rd >= 31u) return 1;
		j_load_g64(e, rn, JR6, JR7, 0);
		if (opc2 == 0u) { /* RBIT */
			if (!is64) {
				je(e, 0xe6ff6f36u); /* rbit r6, r6 */
				j_store_g32z(e, rd, JR6, 0);
			} else {
				je(e, 0xe6ff8f37u); /* rbit r8, r7 */
				je(e, 0xe6ff7f36u); /* rbit r7, r6 */
				j_store_g64(e, rd, JR8, JR7, 0);
			}
		} else if (opc2 == 1u) { /* REV16 */
			je(e, 0xe6bf6fb6u); /* rev16 r6, r6 */
			if (is64) { je(e, 0xe6bf7fb7u); j_store_g64(e, rd, JR6, JR7, 0); }
			else j_store_g32z(e, rd, JR6, 0);
		} else if (opc2 == 2u) { /* REV (32) / REV32 (64) */
			je(e, 0xe6bf6f36u); /* rev r6, r6 */
			if (is64) { je(e, 0xe6bf7f37u); j_store_g64(e, rd, JR6, JR7, 0); }
			else j_store_g32z(e, rd, JR6, 0);
		} else if (opc2 == 3u) { /* REV (64) */
			if (!is64) return 0;
			je(e, 0xe6bf8f37u); /* rev r8, r7 */
			je(e, 0xe6bf7f36u); /* rev r7, r6 */
			j_store_g64(e, rd, JR8, JR7, 0);
		} else if (opc2 == 4u) { /* CLZ */
			if (!is64) {
				je(e, 0xe16f6f16u); /* clz r6, r6 */
				j_store_g32z(e, rd, JR6, 0);
			} else {
				j_cmp_imm(e, JR7, 0u);
				je(e, 0x116f6f17u); /* clzne r6, r7 */
				je(e, 0x016f6f16u); /* clzeq r6, r6 */
				je(e, 0x02866020u); /* addeq r6, r6, #32 */
				j_movi32(e, JR7, 0u);
				j_store_g64(e, rd, JR6, JR7, 0);
			}
		} else { /* CLS: (top ? ~v : v) -> clz - 1 */
			if (!is64) {
				j_shift_imm(e, JR8, JR6, 2u, 31u);
				j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR6, JR6, JR8);
				je(e, 0xe16f6f16u); /* clz r6, r6 */
				j_dp_imm8(e, JC_AL, JOP_SUB, 0u, JR6, JR6, 1u);
				j_store_g32z(e, rd, JR6, 0);
			} else {
				j_shift_imm(e, JR8, JR7, 2u, 31u);
				j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR6, JR6, JR8);
				j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR7, JR7, JR8);
				j_cmp_imm(e, JR7, 0u);
				je(e, 0x116f6f17u); /* clzne r6, r7 */
				je(e, 0x016f6f16u); /* clzeq r6, r6 */
				je(e, 0x02866020u); /* addeq r6, r6, #32 */
				j_dp_imm8(e, JC_AL, JOP_SUB, 0u, JR6, JR6, 1u);
				j_movi32(e, JR7, 0u);
				j_store_g64(e, rd, JR6, JR7, 0);
			}
		}
		return 1;
	}

	/* LSLV / LSRV / ASRV / RORV (32/64, #554 JIT v6) */
	if ((insn & 0x7fe0f000u) == 0x1ac02000u) {
		uint32_t is64 = insn >> 31, op2 = (insn >> 10) & 3u;
		uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		if (!is64) {
			j_load_g32(e, rn, JR6, 0);
			j_load_g32(e, rm, JR8, 0);
			j_dp_imm8(e, JC_AL, JOP_AND, 0u, JR8, JR8, 31u);
			j_shift_reg(e, JR0, JR6, op2, JR8);
			j_store_g32z(e, rd, JR0, 0);
			return 1;
		}
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_g32(e, rm, JR8, 0);
		j_dp_imm8(e, JC_AL, JOP_AND, 0u, JR8, JR8, 63u);
		j_cmp_imm(e, JR8, 0u);
		uint32_t b_done0 = j_b_placeholder(e, JC_EQ);
		if (op2 == 3u) { /* RORV 64 */
			j_cmp_imm(e, JR8, 32u);
			uint32_t b_lt32 = j_b_placeholder(e, JC_CC);
			j_mov(e, JC_AL, JR2, JR6);
			j_mov(e, JC_AL, JR6, JR7);
			j_mov(e, JC_AL, JR7, JR2);
			j_dp_imm8(e, JC_AL, JOP_SUB, 1u, JR8, JR8, 32u);
			uint32_t b_done32 = j_b_placeholder(e, JC_EQ);
			j_patch_b(e, b_lt32, e->pos);
			j_dp_imm8(e, JC_AL, JOP_RSB, 0u, JR9, JR8, 32u);
			j_shift_reg(e, JR2, JR6, 1u, JR8);
			j_shift_reg(e, JR12, JR7, 0u, JR9);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR2, JR2, JR12);
			j_shift_reg(e, JR3, JR7, 1u, JR8);
			j_shift_reg(e, JR12, JR6, 0u, JR9);
			j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR3, JR3, JR12);
			j_mov(e, JC_AL, JR6, JR2);
			j_mov(e, JC_AL, JR7, JR3);
			j_patch_b(e, b_done32, e->pos);
		} else {
			j_cmp_imm(e, JR8, 32u);
			uint32_t b_ge32 = j_b_placeholder(e, JC_CS);
			j_dp_imm8(e, JC_AL, JOP_RSB, 0u, JR9, JR8, 32u);
			if (op2 == 0u) { /* LSLV 64 < 32 */
				j_shift_reg(e, JR7, JR7, 0u, JR8);
				j_shift_reg(e, JR12, JR6, 1u, JR9);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR7, JR7, JR12);
				j_shift_reg(e, JR6, JR6, 0u, JR8);
			} else { /* LSRV/ASRV 64 < 32 */
				j_shift_reg(e, JR6, JR6, 1u, JR8);
				j_shift_reg(e, JR12, JR7, 0u, JR9);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR12);
				j_shift_reg(e, JR7, JR7, op2, JR8);
			}
			uint32_t b_end = j_b_placeholder(e, JC_AL);
			j_patch_b(e, b_ge32, e->pos);
			j_dp_imm8(e, JC_AL, JOP_SUB, 0u, JR8, JR8, 32u);
			if (op2 == 0u) {
				j_shift_reg(e, JR7, JR6, 0u, JR8);
				j_movi32(e, JR6, 0u);
			} else if (op2 == 1u) {
				j_shift_reg(e, JR6, JR7, 1u, JR8);
				j_movi32(e, JR7, 0u);
			} else {
				j_shift_reg(e, JR6, JR7, 2u, JR8);
				j_shift_imm(e, JR7, JR7, 2u, 31u);
			}
			j_patch_b(e, b_end, e->pos);
		}
		j_patch_b(e, b_done0, e->pos);
		j_store_g64(e, rd, JR6, JR7, 0);
		return 1;
	}

	/* UDIV / SDIV 32-bit (native ARMv7VE Cortex-A7; /0 returns 0, INT_MIN/-1 returns INT_MIN) */
	if ((insn & 0xffe0f800u) == 0x1ac00800u) {
		uint32_t is_s = (insn >> 10) & 1u;
		uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		j_load_g32(e, rn, JR6, 0);
		j_load_g32(e, rm, JR8, 0);
		je(e, (is_s ? 0xe710f010u : 0xe730f010u) | (JR0 << 16) | (JR8 << 8) | JR6);
		j_store_g32z(e, rd, JR0, 0);
		return 1;
	}

	/* LDR Wt/Xt/LDRSW literal & PRFM literal (opc: 0=W, 1=X, 2=SW, 3=PRFM) */
	if ((insn & 0x3f000000u) == 0x18000000u) {
		uint32_t opc = (insn >> 30) & 3u, rt = insn & 31u;
		if (opc == 3u) return 1; /* PRFM literal -> NOP */
		uint32_t sz = (opc == 1u) ? 8u : 4u;
		uint64_t addr = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
		j_load_imm64(e, JR6, JR7, addr);
		j_emit_addr_check(e, 0, 0, sz, pc, idx, patch_n_fixups, n_fixups);
		if (opc == 2u) {
			if (rt < 31u) {
				j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
				j_shift_imm(e, JR3, JR2, 2u, 31u);
				j_store_g64(e, rt, JR2, JR3, 0);
			}
		} else {
			j_emit_load_from_r0(e, (opc == 1u) ? 3u : 2u, rt);
		}
		return 1;
	}

	/* MUL / MADD / MSUB / UMULH (32/64) — hardware Cortex-A7 UMULL/UMLAL/MLA! */
	if ((insn & 0x7fe08000u) == 0x1b000000u) {
		uint32_t is64 = insn >> 31, o0 = (insn >> 15) & 1u;
		uint32_t rm = (insn >> 16) & 31u, ra = (insn >> 10) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_g64(e, rm, JR8, JR9, 0);
		if (!is64) {
			j_mul(e, JR0, JR6, JR8);
			if (ra < 31u) {
				j_load_g32(e, ra, JR1, 0);
				j_dp_reg(e, JC_AL, o0 ? JOP_SUB : JOP_ADD, 0u, JR0, JR1, JR0);
			} else if (o0) {
				j_dp_imm8(e, JC_AL, JOP_RSB, 0u, JR0, JR0, 0u);
			}
			j_store_g32z(e, rd, JR0, 0);
			return 1;
		}
		j_umull(e, JR0, JR1, JR6, JR8);  /* (r0, r1) = alo * blo */
		j_mla(e, JR1, JR6, JR9, JR1);    /* r1 += alo * bhi */
		j_mla(e, JR1, JR7, JR8, JR1);    /* r1 += ahi * blo */
		if (ra < 31u) {
			j_load_g64(e, ra, JR2, JR3, 0);
			j_dp_reg(e, JC_AL, o0 ? JOP_SUB : JOP_ADD, 1u, JR0, JR2, JR0);
			j_dp_reg(e, JC_AL, o0 ? JOP_SBC : JOP_ADC, 0u, JR1, JR3, JR1);
		} else if (o0) {
			j_movi32(e, JR2, 0u);
			j_dp_reg(e, JC_AL, JOP_SUB, 1u, JR0, JR2, JR0);
			j_dp_reg(e, JC_AL, JOP_SBC, 0u, JR1, JR2, JR1);
		}
		j_store_g64(e, rd, JR0, JR1, 0);
		return 1;
	}
	/* SMADDL / SMSUBL / SMULL & UMADDL / UMSUBL / UMULL (32x32->64, #554 JIT v6) */
	if ((insn & 0xff600000u) == 0x9b200000u) {
		uint32_t is_u = (insn >> 23) & 1u, o0 = (insn >> 15) & 1u;
		uint32_t rm = (insn >> 16) & 31u, ra = (insn >> 10) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		j_load_g32(e, rn, JR6, 0);
		j_load_g32(e, rm, JR8, 0);
		if (is_u) j_umull(e, JR0, JR1, JR6, JR8);
		else      j_smull(e, JR0, JR1, JR6, JR8);
		if (ra < 31u) {
			j_load_g64(e, ra, JR2, JR3, 0);
			j_dp_reg(e, JC_AL, o0 ? JOP_SUB : JOP_ADD, 1u, JR0, JR2, JR0);
			j_dp_reg(e, JC_AL, o0 ? JOP_SBC : JOP_ADC, 0u, JR1, JR3, JR1);
		} else if (o0) {
			j_movi32(e, JR2, 0u);
			j_dp_reg(e, JC_AL, JOP_SUB, 1u, JR0, JR2, JR0);
			j_dp_reg(e, JC_AL, JOP_SBC, 0u, JR1, JR2, JR1);
		}
		j_store_g64(e, rd, JR0, JR1, 0);
		return 1;
	}

	if ((insn & 0xffe0fc00u) == 0x9bc07c00u) { /* UMULH Xd, Xn, Xm (full 64x64->hi64 via Cortex-A7 UMULL/UMLAL!) */
		uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_g64(e, rm, JR8, JR9, 0);
		/* Schoolbook 32x32->128 in 8 ARM32 instructions (exact carry propagation!) */
		j_umull(e, JR0, JR1, JR6, JR8);   /* t0 = alo*blo -> (r0, r1=mid0) */
		j_movi32(e, JR2, 0u);
		j_umull(e, JR0, JR3, JR6, JR9);   /* alo*bhi -> (r0, r3) */
		j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR1, JR1, JR0);
		j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR3, JR3, JR2); /* (r1, r3) = mid0 + alo*bhi; carry=0 */
		j_umull(e, JR0, JR12, JR7, JR8);  /* ahi*blo -> (r0, r12) */
		j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR1, JR1, JR0); /* carry1 into col 64 */
		j_dp_reg(e, JC_AL, JOP_ADC, 1u, JR3, JR3, JR12);/* carry2 into col 96 */
		j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR2, JR2, JR2); /* r2 = carry2 */
		j_umlal(e, JR3, JR2, JR7, JR9);   /* (r3, r2) += ahi*bhi */
		j_store_g64(e, rd, JR3, JR2, 0);
		return 1;
	}

	/* ADC / ADCS / SBC / SBCS 32-bit & 64-bit (#552 JIT v5) */
	if ((insn & 0x9fe0fc00u) == 0x9a000000u || (insn & 0x9fe0fc00u) == 0x1a000000u) {
		uint32_t is64 = insn >> 31, is_sub = (insn >> 30) & 1u, setf = (insn >> 29) & 1u;
		uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		j_load_g64(e, rn, JR6, JR7, 0);
		j_load_g64(e, rm, JR8, JR9, 0);
		j_ldr_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
		j_msr_apsr_f(e, JR12);
		if (is64) {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, setf, JR7, JR7, JR9);
			if (setf) j_save_nzcv64(e, JR6, JR7);
			if (rd < 31u) j_store_g64(e, rd, JR6, JR7, 0);
		} else {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, setf, JR6, JR6, JR8);
			if (setf) j_save_nzcv32(e);
			if (rd < 31u) j_store_g32z(e, rd, JR6, 0);
		}
		return 1;
	}

	/* AdvSIMD AND / BIC / ORR / ORN / EOR / BSL / BIT / BIF 8B/16B (#552 JIT v5 + #554 JIT v6) */
	if ((insn & 0x9f20fc00u) == 0x0e201c00u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u;
		uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		uint32_t nw = q ? 4u : 2u;
		for (uint32_t k = 0u; k < nw; k++) {
			j_ldr_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rn * 16u + k * 4u);
			j_ldr_imm(e, JC_AL, JR8, JR4, A64J_VM_V_OFF + rm * 16u + k * 4u);
			if (!u && size == 0u) j_dp_reg(e, JC_AL, JOP_AND, 0u, JR6, JR6, JR8);
			else if (!u && size == 1u) j_dp_reg(e, JC_AL, JOP_BIC, 0u, JR6, JR6, JR8);
			else if (!u && size == 2u) j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
			else if (!u && size == 3u) {
				j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR8, 0u, JR8);
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR6, JR8);
			} else if (u && size == 0u) {
				j_dp_reg(e, JC_AL, JOP_EOR, 0u, JR6, JR6, JR8);
			} else {
				j_ldr_imm(e, JC_AL, JR3, JR4, A64J_VM_V_OFF + rd * 16u + k * 4u);
				if (size == 1u) { /* BSL: (d & n) | (~d & m) */
					j_dp_reg(e, JC_AL, JOP_AND, 0u, JR2, JR3, JR6);
					j_dp_reg(e, JC_AL, JOP_BIC, 0u, JR3, JR8, JR3);
				} else if (size == 2u) { /* BIT: (n & m) | (d & ~m) */
					j_dp_reg(e, JC_AL, JOP_AND, 0u, JR2, JR6, JR8);
					j_dp_reg(e, JC_AL, JOP_BIC, 0u, JR3, JR3, JR8);
				} else { /* BIF: (n & ~m) | (d & m) */
					j_dp_reg(e, JC_AL, JOP_BIC, 0u, JR2, JR6, JR8);
					j_dp_reg(e, JC_AL, JOP_AND, 0u, JR3, JR3, JR8);
				}
				j_dp_reg(e, JC_AL, JOP_ORR, 0u, JR6, JR2, JR3);
			}
			j_str_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rd * 16u + k * 4u);
		}
		if (!q) {
			j_movi32(e, JR12, 0u);
			j_str_imm(e, JC_AL, JR12, JR4, A64J_VM_V_OFF + rd * 16u + 8u);
			j_str_imm(e, JC_AL, JR12, JR4, A64J_VM_V_OFF + rd * 16u + 12u);
		}
		return 1;
	}

	/* AdvSIMD NOT / MVN 8B/16B (#552 JIT v5) */
	if ((insn & 0xbffffc00u) == 0x2e205800u) {
		uint32_t q = (insn >> 30) & 1u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		uint32_t nw = q ? 4u : 2u;
		for (uint32_t k = 0u; k < nw; k++) {
			j_ldr_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rn * 16u + k * 4u);
			j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR6, 0u, JR6);
			j_str_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rd * 16u + k * 4u);
		}
		if (!q) {
			j_movi32(e, JR12, 0u);
			j_str_imm(e, JC_AL, JR12, JR4, A64J_VM_V_OFF + rd * 16u + 8u);
			j_str_imm(e, JC_AL, JR12, JR4, A64J_VM_V_OFF + rd * 16u + 12u);
		}
		return 1;
	}

	/* AdvSIMD ADD / SUB 2S/4S/2D (#552 JIT v5) */
	if ((insn & 0x9f20fc00u) == 0x0e208400u) {
		uint32_t q = (insn >> 30) & 1u, u = (insn >> 29) & 1u, size = (insn >> 22) & 3u;
		uint32_t rm = (insn >> 16) & 31u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (size == 2u) {
			uint32_t nw = q ? 4u : 2u;
			for (uint32_t k = 0u; k < nw; k++) {
				j_ldr_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rn * 16u + k * 4u);
				j_ldr_imm(e, JC_AL, JR8, JR4, A64J_VM_V_OFF + rm * 16u + k * 4u);
				j_dp_reg(e, JC_AL, u ? JOP_SUB : JOP_ADD, 0u, JR6, JR6, JR8);
				j_str_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rd * 16u + k * 4u);
			}
			if (!q) {
				j_movi32(e, JR12, 0u);
				j_str_imm(e, JC_AL, JR12, JR4, A64J_VM_V_OFF + rd * 16u + 8u);
				j_str_imm(e, JC_AL, JR12, JR4, A64J_VM_V_OFF + rd * 16u + 12u);
			}
			return 1;
		} else if (size == 3u && q == 1u) {
			for (uint32_t l = 0u; l < 2u; l++) {
				j_ldr_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rn * 16u + l * 8u);
				j_ldr_imm(e, JC_AL, JR7, JR4, A64J_VM_V_OFF + rn * 16u + l * 8u + 4u);
				j_ldr_imm(e, JC_AL, JR8, JR4, A64J_VM_V_OFF + rm * 16u + l * 8u);
				j_ldr_imm(e, JC_AL, JR9, JR4, A64J_VM_V_OFF + rm * 16u + l * 8u + 4u);
				j_dp_reg(e, JC_AL, u ? JOP_SUB : JOP_ADD, 1u, JR6, JR6, JR8);
				j_dp_reg(e, JC_AL, u ? JOP_SBC : JOP_ADC, 0u, JR7, JR7, JR9);
				j_str_imm(e, JC_AL, JR6, JR4, A64J_VM_V_OFF + rd * 16u + l * 8u);
				j_str_imm(e, JC_AL, JR7, JR4, A64J_VM_V_OFF + rd * 16u + l * 8u + 4u);
			}
			return 1;
		}
	}

	/* CSEL / CSINC / CSINV / CSNEG (32/64) */
	if ((insn & 0x1fe00800u) == 0x1a800000u) {
		uint32_t is64 = insn >> 31, op = (insn >> 30) & 1u, o2 = (insn >> 10) & 1u;
		uint32_t rm = (insn >> 16) & 31u, cond = (insn >> 12) & 15u, rn = (insn >> 5) & 31u, rd = insn & 31u;
		if (rd >= 31u) return 1;
		if (cond >= 14u) cond = JC_AL;
		j_ldr_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
		j_msr_apsr_f(e, JR12);
		uint32_t b_taken = j_b_placeholder(e, cond);
		/* false path: Rm modified by (op, o2) */
		j_load_g64(e, rm, JR6, JR7, 0);
		if (op && !o2) { /* CSINV */
			j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR6, 0u, JR6);
			if (is64) j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR7, 0u, JR7);
		} else if (!op && o2) { /* CSINC */
			j_dp_imm8(e, JC_AL, JOP_ADD, 1u, JR6, JR6, 1u);
			if (is64) j_dp_imm8(e, JC_AL, JOP_ADC, 0u, JR7, JR7, 0u);
		} else if (op && o2) { /* CSNEG */
			j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR6, 0u, JR6);
			if (is64) j_dp_reg(e, JC_AL, JOP_MVN, 0u, JR7, 0u, JR7);
			j_dp_imm8(e, JC_AL, JOP_ADD, 1u, JR6, JR6, 1u);
			if (is64) j_dp_imm8(e, JC_AL, JOP_ADC, 0u, JR7, JR7, 0u);
		}
		uint32_t b_end = j_b_placeholder(e, JC_AL);
		j_patch_b(e, b_taken, e->pos);
		j_load_g64(e, rn, JR6, JR7, 0);
		j_patch_b(e, b_end, e->pos);
		if (is64) j_store_g64(e, rd, JR6, JR7, 0);
		else j_store_g32z(e, rd, JR6, 0);
		return 1;
	}

	/* ADRP / ADR */
	if ((insn & 0x1f000000u) == 0x10000000u) {
		uint32_t is_adrp = insn >> 31, rd = insn & 31u;
		uint64_t imm = a64_sext((((insn >> 5) & 0x7ffffu) << 2) | ((insn >> 29) & 3u), 21u);
		uint64_t val = is_adrp ? ((pc & ~0xfffull) + (imm << 12)) : (uint64_t)((int64_t)pc + (int64_t)imm);
		if (rd < 31u) { j_load_imm64(e, JR6, JR7, val); j_store_g64(e, rd, JR6, JR7, 0); }
		return 1;
	}

	/* LDR/STR unsigned imm (8/16/32/64) */
	if ((insn & 0x3f800000u) == 0x39000000u) {
		uint32_t sz_log = insn >> 30, sz = 1u << sz_log, is_ld = (insn >> 22) & 1u;
		uint32_t imm = ((insn >> 10) & 0xfffu) << sz_log;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (imm) {
			j_movi32(e, JR12, imm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR12);
			j_dp_imm8(e, JC_AL, JOP_ADC, 0u, JR7, JR7, 0u);
		}
		j_emit_addr_check(e, (rn == 31u), !is_ld, sz, pc, idx, patch_n_fixups, n_fixups);
		if (is_ld) j_emit_load_from_r0(e, sz_log, rt);
		else j_emit_store_to_r0(e, sz_log, rt);
		return 1;
	}

	/* LDUR/STUR unscaled signed imm9 (8/16/32/64) */
	if ((insn & 0x3f200c00u) == 0x38000000u && (((insn >> 22) & 3u) <= 1u)) {
		uint32_t sz_log = insn >> 30, sz = 1u << sz_log, is_ld = (insn >> 22) & 1u;
		int32_t simm = (int32_t)a64_sext((insn >> 12) & 0x1ffu, 9u);
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (simm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)(int64_t)simm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_emit_addr_check(e, (rn == 31u), !is_ld, sz, pc, idx, patch_n_fixups, n_fixups);
		if (is_ld) j_emit_load_from_r0(e, sz_log, rt);
		else j_emit_store_to_r0(e, sz_log, rt);
		return 1;
	}

	/* LDR/STR pre-index / post-index imm9 (8/16/32/64) */
	if ((insn & 0x3f200400u) == 0x38000400u && (((insn >> 22) & 3u) <= 1u)) {
		uint32_t sz_log = insn >> 30, sz = 1u << sz_log, is_ld = (insn >> 22) & 1u;
		uint32_t is_pre = (insn >> 11) & 1u;
		int32_t simm = (int32_t)a64_sext((insn >> 12) & 0x1ffu, 9u);
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		if (is_ld && rn == rt && rn != 31u) return 0;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (is_pre && simm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)(int64_t)simm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_emit_addr_check(e, (rn == 31u), !is_ld, sz, pc, idx, patch_n_fixups, n_fixups);
		if (is_ld) j_emit_load_from_r0(e, sz_log, rt);
		else j_emit_store_to_r0(e, sz_log, rt);
		if (!is_pre && simm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)(int64_t)simm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_store_g64(e, rn, JR6, JR7, 1);
		return 1;
	}

	/* LDR/STR register offset (8/16/32/64, option in {UXTW=2, LSL=3, SXTW=6}) */
	if ((insn & 0x3f200c00u) == 0x38200800u && (((insn >> 22) & 3u) <= 1u)) {
		uint32_t sz_log = insn >> 30, sz = 1u << sz_log, is_ld = (insn >> 22) & 1u;
		uint32_t rm = (insn >> 16) & 31u, opt = (insn >> 13) & 7u, sbit = (insn >> 12) & 1u;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u;
		if (opt != 2u && opt != 3u && opt != 6u) return 0;
		j_load_g64(e, rn, JR6, JR7, 1);
		j_load_g64(e, rm, JR8, JR9, 0);
		if (opt == 2u) j_movi32(e, JR9, 0u);                      /* UXTW */
		else if (opt == 6u) j_shift_imm(e, JR9, JR8, 2u, 31u);    /* SXTW */
		if (sbit && sz_log > 0u) j_shift64_imm(e, JR8, JR9, 0u, sz_log, JR8, JR9);
		j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
		j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		j_emit_addr_check(e, (rn == 31u), !is_ld, sz, pc, idx, patch_n_fixups, n_fixups);
		if (is_ld) j_emit_load_from_r0(e, sz_log, rt);
		else j_emit_store_to_r0(e, sz_log, rt);
		return 1;
	}

	/* LDP / STP 32-bit (signed offset, pre-index, post-index) */
	if ((insn & 0xfe000000u) == 0x28000000u && ((insn >> 23) & 3u) != 0u) {
		uint32_t mode = (insn >> 23) & 3u, is_ld = (insn >> 22) & 1u;
		int64_t imm = (int64_t)a64_sext((insn >> 15) & 0x7fu, 7u) << 2;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rt2 = (insn >> 10) & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (mode != 1u && imm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)imm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_emit_addr_check(e, (rn == 31u), !is_ld, 8u, pc, idx, patch_n_fixups, n_fixups);
		if (is_ld) {
			j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
			j_ldr_imm(e, JC_AL, JR3, JR0, 4u);
			if (mode == 1u || mode == 3u) {
				if (mode == 1u && imm != 0) {
					j_load_imm64(e, JR0, JR1, (uint64_t)imm);
					j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR0);
					j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR1);
				}
				j_store_g64(e, rn, JR6, JR7, 1);
			}
			j_store_g32z(e, rt, JR2, 0);
			j_store_g32z(e, rt2, JR3, 0);
		} else {
			j_load_g32(e, rt, JR2, 0);
			j_load_g32(e, rt2, JR3, 0);
			j_str_imm(e, JC_AL, JR2, JR0, 0u);
			j_str_imm(e, JC_AL, JR3, JR0, 4u);
			if (mode == 1u || mode == 3u) {
				if (mode == 1u && imm != 0) {
					j_load_imm64(e, JR0, JR1, (uint64_t)imm);
					j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR0);
					j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR1);
				}
				j_store_g64(e, rn, JR6, JR7, 1);
			}
		}
		return 1;
	}

	/* CCMP / CCMN (imm/reg, 32/64) */
	if ((insn & 0x1fe00410u) == 0x1a400000u) {
		uint32_t is64 = insn >> 31, is_sub = (insn >> 30) & 1u, is_imm = (insn >> 11) & 1u;
		uint32_t cond = (insn >> 12) & 15u, rn = (insn >> 5) & 31u, rm_imm = (insn >> 16) & 31u;
		uint32_t nzcv_imm = (insn & 15u) << 28;
		if (cond >= 14u) cond = JC_AL;
		j_ldr_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
		j_msr_apsr_f(e, JR12);
		uint32_t b_true = j_b_placeholder(e, cond);
		/* false: nzcv = imm4 << 28 */
		j_movi32(e, JR12, nzcv_imm);
		j_str_imm(e, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
		uint32_t b_end = j_b_placeholder(e, JC_AL);
		/* true: compare Rn against Rm/imm5 */
		j_patch_b(e, b_true, e->pos);
		j_load_g64(e, rn, JR6, JR7, 0);
		if (is_imm) { j_movi32(e, JR8, rm_imm); j_movi32(e, JR9, 0u); }
		else j_load_g64(e, rm_imm, JR8, JR9, 0);
		if (is64) {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, is_sub ? JOP_SBC : JOP_ADC, 1u, JR7, JR7, JR9);
			j_save_nzcv64(e, JR6, JR7);
		} else {
			j_dp_reg(e, JC_AL, is_sub ? JOP_SUB : JOP_ADD, 1u, JR6, JR6, JR8);
			j_save_nzcv32(e);
		}
		j_patch_b(e, b_end, e->pos);
		return 1;
	}

	/* LDP / STP 64-bit (signed offset, pre-index, post-index) */
	if ((insn & 0xfe000000u) == 0xa8000000u && ((insn >> 23) & 3u) != 0u) {
		uint32_t mode = (insn >> 23) & 3u, is_ld = (insn >> 22) & 1u;
		int64_t imm = (int64_t)a64_sext((insn >> 15) & 0x7fu, 7u) << 3;
		uint32_t rn = (insn >> 5) & 31u, rt = insn & 31u, rt2 = (insn >> 10) & 31u;
		j_load_g64(e, rn, JR6, JR7, 1);
		if (mode != 1u && imm != 0) {
			j_load_imm64(e, JR8, JR9, (uint64_t)imm);
			j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR8);
			j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR9);
		}
		j_emit_addr_check(e, (rn == 31u), !is_ld, 16u, pc, idx, patch_n_fixups, n_fixups);
		if (is_ld) {
			j_ldr_imm(e, JC_AL, JR2, JR0, 0u);
			j_ldr_imm(e, JC_AL, JR3, JR0, 4u);
			j_ldr_imm(e, JC_AL, JR8, JR0, 8u);
			j_ldr_imm(e, JC_AL, JR9, JR0, 12u);
			if (mode == 1u || mode == 3u) {
				if (mode == 1u && imm != 0) {
					j_load_imm64(e, JR0, JR1, (uint64_t)imm);
					j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR0);
					j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR1);
				}
				j_store_g64(e, rn, JR6, JR7, 1);
			}
			j_store_g64(e, rt, JR2, JR3, 0);
			j_store_g64(e, rt2, JR8, JR9, 0);
		} else {
			j_load_g64(e, rt, JR2, JR3, 0);
			j_str_imm(e, JC_AL, JR2, JR0, 0u);
			j_str_imm(e, JC_AL, JR3, JR0, 4u);
			j_load_g64(e, rt2, JR2, JR3, 0);
			j_str_imm(e, JC_AL, JR2, JR0, 8u);
			j_str_imm(e, JC_AL, JR3, JR0, 12u);
			if (mode == 1u || mode == 3u) {
				if (mode == 1u && imm != 0) {
					j_load_imm64(e, JR0, JR1, (uint64_t)imm);
					j_dp_reg(e, JC_AL, JOP_ADD, 1u, JR6, JR6, JR0);
					j_dp_reg(e, JC_AL, JOP_ADC, 0u, JR7, JR7, JR1);
				}
				j_store_g64(e, rn, JR6, JR7, 1);
			}
		}
		return 1;
	}

	return 0;
}

static inline uint32_t a64_jit_compile(struct arm64_vm *vm, struct a64_jit_ctx *jc, uint64_t head_pc) {
	if (jc->disabled) return 0u;
	if (jc->stub_bytes == 0u) a64_jit_emit_stubs(jc);
	struct arm64_shared *sh = a64_sh(vm);
	if (jc->code_used + 8192u > jc->code_cap) {
		uint32_t cep = sh->code_epoch ? sh->code_epoch : 1u;
		a64_jit_flush(jc, cep);
	}

	uint32_t start_off = (jc->code_used + 3u) & ~3u;
	struct jemit em;
	em.buf = (uint32_t *)(jc->rw_va + start_off);
	em.pos = 0u;
	em.cap = (jc->code_cap - start_off) / 4u;
	if (em.cap > 2048u) em.cap = 2048u;
	em.start_off = start_off;
	em.stub_stk_off = jc->stub_stk_off;
	em.stub_d01_r_off = jc->stub_d01_r_off;
	em.stub_d01_w_off = jc->stub_d01_w_off;
	em.n_pend = 0u;
	em.oom = 0;

	/* Outer entry (called from C): push {r4-r11, lr} */
	j_push_frame(&em);
	/* Inner entry (host_fn + 4, target of direct chaining!) */
	uint32_t inner_idx = em.pos;
	/* Placeholder for: cmp r5, #N; bge ok; exit_budget(head_pc) */
	uint32_t cmp_idx = em.pos;
	je(&em, 0xe3550000u); /* cmp r5, #N (patched) */
	uint32_t b_ok_budget = j_b_placeholder(&em, JC_GE);
	j_store_exit(&em, head_pc, 1u);
	j_patch_b(&em, b_ok_budget, em.pos);
	uint32_t sub_idx = em.pos;
	je(&em, 0xe2455000u); /* sub r5, r5, #N (patched) */

	uint32_t patch_n_fixups[64];
	uint32_t n_fixups = 0u;
	uint64_t pc = head_pc;
	uint32_t count = 0u;
	int terminated = 0;

	while (count < A64_JIT_MAX_INSNS && !em.oom) {
		uint8_t *ip = a64_g2h(vm, pc, 4u, 0);
		if (!ip) break;
		uint32_t insn = a64_ld32(ip);

		/* Terminators (count includes the terminator!) */
		if ((insn & 0x7c000000u) == 0x14000000u) { /* B / BL */
			count++;
			uint64_t tgt = (uint64_t)((int64_t)pc + ((int64_t)a64_sext(insn & 0x03ffffffu, 26u) << 2));
			if (insn >> 31) {
				j_load_imm64(&em, JR6, JR7, pc + 4ull);
				j_store_g64(&em, 30u, JR6, JR7, 0);
			}
			j_emit_chain_imm(&em, tgt, head_pc, inner_idx);
			terminated = 1; break;
		}
		if (insn == 0xd65f03c0u) { /* RET x30 */
			count++;
			j_load_g64(&em, 30u, JR6, JR7, 0);
			j_emit_chain_reg67(&em, (int)sh->is_arm64e);
			terminated = 1; break;
		}
		if ((insn & 0xfffffc1fu) == 0xd61f0000u || (insn & 0xfffffc1fu) == 0xd63f0000u) { /* BR / BLR Xn */
			count++;
			uint32_t rn = (insn >> 5) & 31u;
			int is_link = ((insn & 0x00200000u) != 0u);
			j_load_g64(&em, rn, JR6, JR7, 0);
			if (is_link) {
				j_load_imm64(&em, JR0, JR1, pc + 4ull);
				j_store_g64(&em, 30u, JR0, JR1, 0);
			}
			j_emit_chain_reg67(&em, (int)sh->is_arm64e);
			terminated = 1; break;
		}
		if ((insn & 0xfe000010u) == 0x54000000u) { /* B.cond */
			count++;
			uint32_t cond = insn & 15u;
			if (cond >= 14u) cond = JC_AL;
			uint64_t tgt = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
			j_ldr_imm(&em, JC_AL, JR12, JR10, A64J_O_NZCV_REL);
			j_msr_apsr_f(&em, JR12);
			uint32_t b_t = j_b_placeholder(&em, cond);
			j_emit_chain_imm(&em, pc + 4ull, head_pc, inner_idx);
			j_patch_b(&em, b_t, em.pos);
			j_emit_chain_imm(&em, tgt, head_pc, inner_idx);
			terminated = 1; break;
		}
		if ((insn & 0x7e000000u) == 0x34000000u) { /* CBZ / CBNZ */
			count++;
			uint32_t is64 = insn >> 31, is_nz = (insn >> 24) & 1u, rt = insn & 31u;
			uint64_t tgt = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x7ffffu, 19u) << 2));
			j_load_g64(&em, rt, JR6, JR7, 0);
			if (is64) j_dp_reg(&em, JC_AL, JOP_ORR, 1u, JR0, JR6, JR7);
			else j_cmp_imm(&em, JR6, 0u);
			uint32_t b_t = j_b_placeholder(&em, is_nz ? JC_NE : JC_EQ);
			j_emit_chain_imm(&em, pc + 4ull, head_pc, inner_idx);
			j_patch_b(&em, b_t, em.pos);
			j_emit_chain_imm(&em, tgt, head_pc, inner_idx);
			terminated = 1; break;
		}
		if ((insn & 0x7e000000u) == 0x36000000u) { /* TBZ / TBNZ */
			count++;
			uint32_t bit = ((insn >> 31) << 5) | ((insn >> 19) & 31u);
			uint32_t is_nz = (insn >> 24) & 1u, rt = insn & 31u;
			uint64_t tgt = (uint64_t)((int64_t)pc + ((int64_t)a64_sext((insn >> 5) & 0x3fffu, 14u) << 2));
			j_load_g64(&em, rt, JR6, JR7, 0);
			uint32_t w = (bit >= 32u) ? JR7 : JR6;
			j_shift_imm(&em, JR0, w, 1u, bit & 31u);
			j_dp_imm8(&em, JC_AL, JOP_TST, 1u, 0u, JR0, 1u);
			uint32_t b_t = j_b_placeholder(&em, is_nz ? JC_NE : JC_EQ);
			j_emit_chain_imm(&em, pc + 4ull, head_pc, inner_idx);
			j_patch_b(&em, b_t, em.pos);
			j_emit_chain_imm(&em, tgt, head_pc, inner_idx);
			terminated = 1; break;
		}

		if (!a64_jit_emit_op(&em, insn, pc, count, patch_n_fixups, &n_fixups)) {
			break;
		}
		count++;
		pc += 4ull;
	}

	if (count == 0u || em.oom) return 0u;
	if (!terminated) j_store_exit(&em, pc, 0u);
	if (em.oom || cmp_idx >= em.cap || sub_idx >= em.cap) return 0u;

	/* Patch block length N into budget check and mid-block bailout restores */
	em.buf[cmp_idx] |= (count & 0xffu);
	em.buf[sub_idx] |= (count & 0xffu);
	for (uint32_t i = 0u; i < n_fixups; i++) {
		uint32_t pi = patch_n_fixups[i] >> 8;
		uint32_t ci = patch_n_fixups[i] & 0xffu;
		if (pi >= em.cap) return 0u;
		em.buf[pi] |= ((count - ci) & 0xffu);
	}

	uint32_t bytes = em.pos * 4u;
	jc->code_used = start_off + bytes;
	uint32_t host_fn = jc->code_va + start_off;
	uint32_t slot = a64_jit_hash(head_pc);
	jc->tbl[slot].gpc = head_pc;
	jc->tbl[slot].host_fn = host_fn;
	jc->tbl[slot].gen = jc->gen;
	jc->blocks_compiled++;

	/* Link outgoing pending edges (direct B if target already compiled, else register in edge table) */
	for (uint32_t i = 0u; i < em.n_pend; i++) {
		uint64_t dg = em.pend[i].dst_gpc;
		uint32_t poff = em.pend[i].patch_off;
		uint32_t ow = em.pend[i].orig_word;
		if (jc->n_edges < A64_JIT_MAX_EDGES) {
			uint32_t ei = jc->n_edges++;
			uint32_t b = a64_jit_edge_hash(dg);
			jc->edges[ei].dst_gpc = dg;
			jc->edges[ei].patch_off = poff;
			jc->edges[ei].orig_word = ow;
			jc->edges[ei].next = jc->edge_head[b];
			jc->edge_head[b] = (int32_t)ei;
		}
		uint32_t tslot = a64_jit_hash(dg);
		if (jc->tbl[tslot].gpc == dg && jc->tbl[tslot].gen == jc->gen && jc->tbl[tslot].host_fn != 0u) {
			int32_t cur_w = (int32_t)(poff >> 2);
			int32_t tgt_w = (int32_t)((jc->tbl[tslot].host_fn - jc->code_va + 4u) >> 2);
			*(volatile uint32_t *)(jc->rw_va + poff) = 0xea000000u | ((uint32_t)(tgt_w - (cur_w + 2)) & 0x00ffffffu);
			jc->edges_patched++;
		}
	}

	__asm__ volatile("dmb sy" ::: "memory");
	j_icache_inv(jc->rw_va + start_off, bytes);
	j_icache_inv(jc->code_va + start_off, bytes);

	/* Back-patch any already-emitted waiting edges targeting head_pc */
	{
		uint32_t b = a64_jit_edge_hash(head_pc);
		int32_t tgt_w = (int32_t)((start_off + 4u) >> 2);
		int32_t idx = jc->edge_head[b];
		int patched_any = 0;
		while (idx >= 0) {
			struct a64_jit_edge *ed = &jc->edges[idx];
			if (ed->dst_gpc == head_pc && ed->patch_off + 4u <= jc->code_used) {
				int32_t cur_w = (int32_t)(ed->patch_off >> 2);
				uint32_t bw = 0xea000000u | ((uint32_t)(tgt_w - (cur_w + 2)) & 0x00ffffffu);
				if (*(volatile uint32_t *)(jc->rw_va + ed->patch_off) != bw) {
					*(volatile uint32_t *)(jc->rw_va + ed->patch_off) = bw;
					jc->edges_patched++;
					patched_any = 1;
				}
			}
			idx = ed->next;
		}
		if (patched_any) {
			__asm__ volatile("dmb sy" ::: "memory");
			idx = jc->edge_head[b];
			while (idx >= 0) {
				struct a64_jit_edge *ed = &jc->edges[idx];
				if (ed->dst_gpc == head_pc && ed->patch_off + 4u <= jc->code_used) {
					j_icache_inv(jc->rw_va + ed->patch_off, 4u);
					j_icache_inv(jc->code_va + ed->patch_off, 4u);
				}
				idx = ed->next;
			}
		}
	}
	return host_fn;
}

/* 0-blx pure ARM32 call trampoline (uses 'mov lr, pc; bx r12'; returns remaining budget via js->rem_budget) */
static __attribute__((noinline)) uint32_t a64_jit_invoke(
	uint32_t host_fn, struct arm64_vm *vm, uint32_t budget, struct a64_jit_state *js)
{
	js->rem_budget = budget;
	register uint32_t r0 __asm__("r0") = (uint32_t)vm;
	register uint32_t r1 __asm__("r1") = budget;
	register uint32_t r2 __asm__("r2") = (uint32_t)js;
	register uint32_t r12 __asm__("r12") = host_fn;
	__asm__ volatile(
		"push {r4-r5, r10-r11, lr}\n\t"
		"mov r4, r0\n\t"
		"mov r5, r1\n\t"
		"add r10, r4, %[sp_off]\n\t"
		"mov r11, r2\n\t"
		"mov lr, pc\n\t"
		"bx r12\n\t"
		"pop {r4-r5, r10-r11, lr}\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12)
		: [sp_off] "I" (A64J_VM_SP_OFF)
		: "r3", "memory", "cc"
	);
	return js->rem_budget;
}

#endif /* !ARM64RUN_HOST_TEST */
#endif /* ARM64RUN_JIT_H */
