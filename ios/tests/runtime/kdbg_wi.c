typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;

struct xcf_kv436 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct wi_create_params436 {
	uint64_t wicp_id;
	uint32_t wicp_port;
	uint32_t wicp_create_flags;
};

struct wi_notify436 {
	uint64_t start;
	uint64_t finish;
	uint64_t deadline;
	uint64_t next_start;
	uint32_t notify_flags;
	uint32_t create_flags;
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_proc_setthreadname(const char *name);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern uint64_t xsys_mach_absolute_time(void);
extern int xsys_mach_timebase_info(uint32_t *out_numer, uint32_t *out_denom);
extern int xsys_mach_wait_until(uint64_t deadline);
extern int xsys_work_interval_ctl(uint32_t op, uint64_t wi_id, void *arg, uint32_t len);
extern int xsys_kdebug_trace(uint32_t code, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
extern int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor436 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_signpost_base = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void kdbg436_ctor(void) {
	g_ctor436 = xsys_step_order(2u);
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a;
	const uint8_t *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) {
		if (pa[i] != pb[i]) return 0;
	}
	return 1;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static uint32_t u32_divmod(uint32_t num, uint32_t den, uint32_t *out_rem) {
	uint32_t q = 0u, r = 0u;
	for (int i = 31; i >= 0; i--) {
		r = (r << 1) | ((num >> i) & 1u);
		if (r >= den) {
			r -= den;
			q |= (1u << i);
		}
	}
	if (out_rem) *out_rem = r;
	return q;
}

static inline void atomic_xor32(volatile uint32_t *p, uint32_t val) {
	uint32_t cur, st;
	__asm__ volatile("1:\n\tldrex %0, [%2]\n\teor %0, %0, %3\n\tstrex %1, %0, [%2]\n\tcmp %1, #0\n\tbne 1b\n\tdmb ish" : "=&r"(cur), "=&r"(st) : "r"(p), "r"(val) : "memory", "cc");
}

static inline void atomic_or32(volatile uint32_t *p, uint32_t val) {
	uint32_t cur, st;
	__asm__ volatile("1:\n\tldrex %0, [%2]\n\torr %0, %0, %3\n\tstrex %1, %0, [%2]\n\tcmp %1, #0\n\tbne 1b\n\tdmb ish" : "=&r"(cur), "=&r"(st) : "r"(p), "r"(val) : "memory", "cc");
}

static __attribute__((noinline)) uint32_t call_plug2(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

__attribute__((used, noinline))
static void wq_signpost_worker(uint32_t slot) {
	uint32_t sp = g_signpost_base;
	(void)xsys_kdebug_trace(sp | 1u /* DBG_FUNC_START */, slot, 0x4360u + slot, 0xaaaa0000u | slot, 0x1111u);
	uint32_t fn = g_plug_fn;
	uint32_t val = fn ? call_plug2(fn, 0x4360u + slot, 0x7700u ^ (slot << 4)) : 0u;
	atomic_xor32(&g_plug_xor, val);
	atomic_or32(&g_done_mask, (1u << slot));
	(void)xsys_kdebug_trace(sp | 2u /* DBG_FUNC_END */, slot, val, 0xbbbb0000u | slot, 0x2222u);
}

int main(int argc, char **argv) {
	if (g_ctor436 != 3u || xsys_step_order(3u) != 4u) return 0xd1;
	if (argc != 2 || !x_streq(argv[1], "--kdbg-436")) return 0xd1;
	if (xsys_proc_setthreadname("kdbg.wi.436") != 0) return 0xd2;
	if (xsys_dispatch_wq_init() != 0) return 0xd2;

	if (xsys_dyld_image_count() != 3u) return 0xd3;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	uint32_t pfn = xsys_dlsym(h, "plug_xpc_eval");
	if (pfn == 0u) return 0xd3;
	g_plug_fn = pfn;

	/* 1. Create joinable XNU real-time work_interval_t (IKOT_WORK_INTERVAL) via SYS_work_interval_ctl (499) */
	struct wi_create_params436 cparams, gparams;
	x_zero(&cparams, sizeof(cparams));
	cparams.wicp_create_flags = 0x7u; /* JOINABLE | GROUP | UNRESTRICTED */
	if (xsys_work_interval_ctl(4u /* CREATE2 */, 0ull, &cparams, sizeof(cparams)) != 0) return 0xd4;
	if (cparams.wicp_id == 0ull || cparams.wicp_port == 0u) return 0xd4;

	x_zero(&gparams, sizeof(gparams));
	if (xsys_work_interval_ctl(9u /* GET_FLAGS */, (uint64_t)cparams.wicp_port, &gparams, sizeof(gparams)) != 0) return 0xd5;
	if (gparams.wicp_create_flags != 0x7u) return 0xd5;

	char wi_name[32];
	x_zero(wi_name, sizeof(wi_name));
	wi_name[0] = 'r'; wi_name[1] = 't'; wi_name[2] = '4'; wi_name[3] = '3'; wi_name[4] = '6';
	if (xsys_work_interval_ctl(10u /* SET_NAME */, (uint64_t)cparams.wicp_port, wi_name, sizeof(wi_name)) != 0) return 0xd5;

	/* 2. Construct guarded Mach port & publish service port + IKOT_WORK_INTERVAL send right on TASK_BOOTSTRAP_PORT */
	uint32_t tk = xsys_task_self();
	int self_pid = xsys_getpid();
	uint32_t gport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4360beefu, 0u, &gport) != 0 || gport == 0u) return 0xd6;

	uint32_t bs = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xd6;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1; uint16_t sp_pad2; uint8_t sp_disp, sp_type;
		uint32_t wi_name_p, wi_pad1; uint16_t wi_pad2; uint8_t wi_disp, wi_type;
		uint32_t srv_pid;
		uint32_t wi_id_lo, wi_id_hi;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr;
		uint32_t ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t  tr_buf[64];
	} rx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr;
		uint32_t ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, wi_notified;
	} tx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint8_t  tr_buf[24];
	} ack_rx;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs;
	reg_msg.id = 0x4361;
	reg_msg.desc_cnt = 2u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u; /* MAKE_SEND */
	reg_msg.wi_name_p = cparams.wicp_port;
	reg_msg.wi_disp = 19u; /* COPY_SEND */
	reg_msg.srv_pid = (uint32_t)self_pid;
	reg_msg.wi_id_lo = (uint32_t)cparams.wicp_id;
	reg_msg.wi_id_hi = (uint32_t)(cparams.wicp_id >> 32);
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd6;
	xsys_mach_port_dealloc(tk, bs);

	/* 3. Receive XPC6 OOL bplist00 request (0x4362) with MACH_RCV_TRAILER_AUDIT */
	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x03000102u, 0u, sizeof(rx), gport, 2500u) != 0) return 0xd7;
	if (rx.id != 0x4362 || (rx.bits & 0x80000000u) == 0u || rx.desc_cnt != 1u || rx.magic != 0x58504336u) return 0xd7;
	if (rx.ool_addr < 0x4000u || rx.ool_size != 4096u || rx.bplist_len < 42u || rx.bplist_len > 1024u) return 0xd7;
	const uint32_t *tr = (const uint32_t *)((const uint8_t *)&rx + rx.size);
	if (tr[0] != 0u || tr[1] < 52u || tr[10] != rx.sup_pid) return 0xd7;

	/* 4. Parse & verify authentic Apple bplist00 dictionary from zero-copy CoW OOL page */
	const void *sptr = 0, *cptr = 0;
	uint32_t slen = 0u, clen = 0u, vt = 0u;
	uint64_t epoch = 0ull, dl_us = 0ull, sp_code = 0ull;
	const void *ool_blob = (const void *)rx.ool_addr;
	if (xsys_bplist_get(ool_blob, rx.bplist_len, "service", &vt, 0, &sptr, &slen) != 0 || vt != 2u || slen != 15u || !x_memeq(sptr, "com.xnu.kdbg436", 15u)) return 0xd8;
	if (xsys_bplist_get(ool_blob, rx.bplist_len, "epoch", &vt, &epoch, 0, 0) != 0 || vt != 1u || epoch != 0x436020260001ull) return 0xd8;
	if (xsys_bplist_get(ool_blob, rx.bplist_len, "deadline_us", &vt, &dl_us, 0, 0) != 0 || vt != 1u || dl_us != 4000ull) return 0xd8;
	if (xsys_bplist_get(ool_blob, rx.bplist_len, "signpost", &vt, &sp_code, 0, 0) != 0 || vt != 1u || sp_code != 0x21044360ull) return 0xd8;
	if (xsys_bplist_get(ool_blob, rx.bplist_len, "cookie", &vt, 0, &cptr, &clen) != 0 || vt != 3u || clen != 12u || !x_memeq(cptr, "BPLIST436OK!", 12u)) return 0xd8;
	xsys_vm_deallocate(tk, rx.ool_addr, 4096u);

	/* 5. Dispatch 4 concurrent GCD workqueue workers emitting matched os_signpost START/END events across 4 cores */
	g_signpost_base = (uint32_t)sp_code;
	__asm__ volatile("dmb ish" ::: "memory");
	if (xsys_dispatch_async_f((uint32_t)&wq_signpost_worker, 0u, 0u) != 0) return 0xd9;
	if (xsys_dispatch_async_f((uint32_t)&wq_signpost_worker, 1u, 0u) != 0) return 0xd9;
	if (xsys_dispatch_async_f((uint32_t)&wq_signpost_worker, 2u, 1u) != 0) return 0xd9;
	if (xsys_dispatch_async_f((uint32_t)&wq_signpost_worker, 3u, 1u) != 0) return 0xd9;
	for (uint32_t sp = 0u; sp < 8000u && (xsys_wq_done_count() < 4u || g_done_mask != 0x0fu); sp++) {
		for (volatile uint32_t y = 0u; y < 400u; y++) __asm__ volatile("nop");
		xsys_swtch_pri();
	}
	if (xsys_wq_done_count() != 4u || g_done_mask != 0x0fu) return 0xd9;

	/* 6. Join work_interval, pace deadline window via CNTPCT + mach_timebase_info (-89) + mach_wait_until (-90), NOTIFY & DESTROY */
	if (xsys_work_interval_ctl(5u /* JOIN */, (uint64_t)cparams.wicp_port, 0, 0u) != 0) return 0xda;
	uint32_t tb_num = 0u, tb_den = 0u;
	if (xsys_mach_timebase_info(&tb_num, &tb_den) != 0) return 0xda;
	uint32_t ns_budget = (uint32_t)dl_us * 1000u; /* 4,000,000 ns */
	uint32_t rem = 0u;
	uint32_t q1 = u32_divmod(ns_budget, tb_num, &rem);
	uint32_t q2 = u32_divmod(rem * tb_den, tb_num, 0);
	uint32_t budget_ticks = q1 * tb_den + q2;
	if (budget_ticks < 1000u) return 0xda;

	uint64_t t_start = xsys_mach_absolute_time();
	uint64_t t_mid = t_start + (uint64_t)(budget_ticks >> 1);
	uint64_t t_deadline = t_start + (uint64_t)budget_ticks;
	if (xsys_mach_wait_until(t_mid) != 0) return 0xda;
	uint64_t t_finish = xsys_mach_absolute_time();
	if (t_finish < t_mid || t_finish <= t_start) return 0xda;

	struct wi_notify436 wnot;
	x_zero(&wnot, sizeof(wnot));
	wnot.start = t_start;
	wnot.finish = t_finish;
	wnot.deadline = t_deadline;
	wnot.next_start = t_deadline;
	wnot.notify_flags = 0u;
	wnot.create_flags = 0x7u;
	if (xsys_work_interval_ctl(3u /* NOTIFY */, cparams.wicp_id, &wnot, sizeof(wnot)) != 0) return 0xda;
	if (xsys_work_interval_ctl(2u /* DESTROY */, cparams.wicp_id, 0, 0u) != 0) return 0xda;
	xsys_mach_port_dealloc(tk, cparams.wicp_port);

	/* 7. Compact dynamic image table via dlclose() (4 -> 3) */
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xdb;

	/* 8. Encode bplist00 telemetry reply & send zero-copy via MACH_MSG_OOL_DESCRIPTOR (deallocate=1) */
	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va < 0x4000u) return 0xdc;
	struct xcf_kv436 ritems[5];
	x_zero(ritems, sizeof(ritems));
	ritems[0].key = "status";        ritems[0].vtype = 2u; ritems[0].ptr_val = "OK436";    ritems[0].ptr_len = 5u;
	ritems[1].key = "wq_xor";        ritems[1].vtype = 1u; ritems[1].u64_val = (uint64_t)g_plug_xor;
	ritems[2].key = "elapsed_ticks"; ritems[2].vtype = 1u; ritems[2].u64_val = t_finish - t_start;
	ritems[3].key = "tb_ratio";      ritems[3].vtype = 1u; ritems[3].u64_val = ((uint64_t)tb_num << 32) | (uint64_t)tb_den;
	ritems[4].key = "digest";        ritems[4].vtype = 3u; ritems[4].ptr_val = "RTWI436!"; ritems[4].ptr_len = 8u;
	int rep_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, ritems, 5u);
	if (rep_len < 42) return 0xdc;

	x_zero(&tx, sizeof(tx));
	tx.bits = 0x80000000u | 18u; /* COMPLEX | MOVE_SEND_ONCE */
	tx.size = sizeof(tx);
	tx.remote = rx.remote;
	tx.id = 0x4363;
	tx.desc_cnt = 1u;
	tx.ool_addr = rep_va;
	tx.ool_dealloc = 1u;
	tx.ool_copy = 1u; /* MACH_MSG_VIRTUAL_COPY */
	tx.ool_type = 1u; /* MACH_MSG_OOL_DESCRIPTOR */
	tx.ool_size = 4096u;
	tx.magic = 0x58504336u;
	tx.bplist_len = (uint32_t)rep_len;
	tx.wi_notified = 1u;
	if (xsys_mach_msg(&tx, 1u, sizeof(tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 2500u) != 0 || ack_rx.id != 0x4364) return 0xdd;
	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4360beefu, 0u) != 0) return 0xdd;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(300u, 320u, 0x07efu, &fb_hash) != 0 || fb_hash == 0u) return 0xde;
	return 0x70;
}
