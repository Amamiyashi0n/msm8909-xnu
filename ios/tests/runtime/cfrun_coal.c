typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

struct xcf_kv437 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct pid_coalinfo437 {
	uint64_t cid[2];
	uint64_t rsv[3];
};

struct ledger_info437 {
	char    li_name[32];
	int64_t li_id;
	int64_t li_entries;
};

struct ledger_tmpl437 {
	char lti_name[32];
	char lti_group[32];
	char lti_units[32];
};

struct ledger_entry437 {
	int64_t  lei_balance;
	int64_t  lei_credit;
	int64_t  lei_debit;
	uint64_t lei_limit;
	uint64_t lei_refill_period;
	uint64_t lei_last_refill;
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz);
extern int xsys_proc_setthreadname(const char *name);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_port_alloc_pset(uint32_t task, uint32_t *out_pset);
extern int xsys_port_move_member(uint32_t task, uint32_t member, uint32_t after);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern uint64_t xsys_mach_absolute_time(void);
extern int xsys_mach_timebase_info(uint32_t *out_numer, uint32_t *out_denom);
extern int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern uint32_t xsys_mk_timer_create(void);
extern int xsys_mk_timer_destroy(uint32_t name);
extern int xsys_mk_timer_arm(uint32_t name, uint64_t expire);
extern int xsys_mk_timer_cancel(uint32_t name, uint64_t *out_armed);
extern int xsys_mk_timer_arm_leeway(uint32_t name, uint64_t flags, uint64_t expire, uint64_t leeway);
extern int xsys_ledger(int cmd, uint32_t a1, uint32_t a2, uint32_t a3);
extern int xsys_bsdthread_ctl(uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor437 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;
static struct ledger_tmpl437  g_ltmpl[160];
static struct ledger_entry437 g_lentries[160];

__attribute__((constructor))
static void cfrun437_ctor(void) {
	g_ctor437 = xsys_step_order(2u);
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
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
static void wq_coal_ledger_worker(uint32_t slot) {
	/* Burn measurable CPU cycles so task & coalition cpu_time ledgers accumulate real ticks across all 4 cores */
	volatile uint32_t acc = 0x43700000u | slot;
	for (uint32_t k = 0u; k < 25000u; k++) {
		acc = (acc * 1664525u) + 1013904223u;
	}
	(void)acc;
	uint32_t fn = g_plug_fn;
	uint32_t val = fn ? call_plug2(fn, 0x4370u + slot, 0x6600u ^ (slot << 4)) : 0u;
	atomic_xor32(&g_plug_xor, val);
	atomic_or32(&g_done_mask, (1u << slot));
}

int main(int argc, char **argv) {
	if (g_ctor437 != 3u || xsys_step_order(3u) != 4u) return 0xd1;
	if (argc != 2 || !x_streq(argv[1], "--cfrun-437")) return 0xd1;
	if (xsys_proc_setthreadname("cfrun.coal.437") != 0) return 0xd1;
	if (xsys_dispatch_wq_init() != 0) return 0xd1;

	uint32_t tk = xsys_task_self();
	int self_pid = xsys_getpid();

	/* 1. Verify 4-core QoS parallelism & explicit pthread QoS override via SYS_bsdthread_ctl (478) */
	int max_par = xsys_bsdthread_ctl(0x800u /* QOS_MAX_PARALLELISM */, 5u /* USER_INITIATED */, 0u, 0u);
	if (max_par != 4) return 0xd2;
	uint32_t thp = xsys_thread_self();
	if (xsys_bsdthread_ctl(0x40u /* QOS_OVERRIDE_START */, thp, 0x000010ffu, 0x43700000u) != 0) return 0xd2;
	if (xsys_bsdthread_ctl(0x80u /* QOS_OVERRIDE_END */, thp, 0x43700000u, 0u) != 0) return 0xd2;
	xsys_mach_port_dealloc(tk, thp);

	/* 2. Verify spawned Resource & Jetsam Coalition IDs via PROC_PIDCOALITIONINFO (20) */
	struct pid_coalinfo437 pci;
	x_zero(&pci, sizeof(pci));
	if (xsys_proc_info(2 /* PIDINFO */, self_pid, 20u /* PROC_PIDCOALITIONINFO */, 0u, 0u, &pci, sizeof(pci)) != (int)sizeof(pci)) return 0xd3;
	if (pci.cid[0] <= 2ull || pci.cid[1] <= 2ull || pci.cid[0] == pci.cid[1]) return 0xd3;

	/* 3. Hot-load /tmp/libplug433.dylib via dlopen() */
	if (xsys_dyld_image_count() != 3u) return 0xd4;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd4;
	uint32_t pfn = xsys_dlsym(h, "plug_xpc_eval");
	if (pfn == 0u) return 0xd4;
	g_plug_fn = pfn;

	/* 4. Construct CoreFoundation CFRunLoop portset multiplexing CFMachPort + two IKOT_TIMER mk_timers (-91..-95) */
	uint32_t pset = 0u, gport = 0u;
	if (xsys_port_alloc_pset(tk, &pset) != 0 || pset == 0u) return 0xd5;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4370beefu, 0u, &gport) != 0 || gport == 0u) return 0xd5;
	uint32_t tmr_norm = xsys_mk_timer_create();
	uint32_t tmr_crit = xsys_mk_timer_create();
	if (tmr_norm == 0u || tmr_crit == 0u || tmr_norm == tmr_crit) return 0xd5;

	if (xsys_port_move_member(tk, gport, pset) != 0) return 0xd5;
	if (xsys_port_move_member(tk, tmr_norm, pset) != 0) return 0xd5;
	if (xsys_port_move_member(tk, tmr_crit, pset) != 0) return 0xd5;

	uint32_t tb_num = 0u, tb_den = 0u, rem = 0u;
	if (xsys_mach_timebase_info(&tb_num, &tb_den) != 0) return 0xd5;
	uint32_t q1 = u32_divmod(1000000u /* 1ms */, tb_num, &rem);
	uint32_t q2 = u32_divmod(rem * tb_den, tb_num, 0);
	uint32_t ticks_1ms = q1 * tb_den + q2;
	if (ticks_1ms < 500u) return 0xd5;

	/* Verify mk_timer_arm (-93) + mk_timer_cancel (-94) returns exact armed deadline */
	uint64_t t_far = xsys_mach_absolute_time() + (uint64_t)(ticks_1ms * 80u);
	uint64_t t_cancelled = 0ull;
	if (xsys_mk_timer_arm(tmr_norm, t_far) != 0) return 0xd5;
	if (xsys_mk_timer_cancel(tmr_norm, &t_cancelled) != 0 || t_cancelled != t_far) return 0xd5;

	/* Arm one-shot normal CFRunLoopTimer (+2ms) and repeating MK_TIMER_CRITICAL leeway timer (+1ms, 250us leeway) */
	uint64_t t_now = xsys_mach_absolute_time();
	if (xsys_mk_timer_arm(tmr_norm, t_now + (uint64_t)(ticks_1ms * 2u)) != 0) return 0xd5;
	if (xsys_mk_timer_arm_leeway(tmr_crit, 1ull /* MK_TIMER_CRITICAL */, t_now + (uint64_t)ticks_1ms, (uint64_t)(ticks_1ms >> 2)) != 0) return 0xd5;

	/* 5. Publish CFMachPort service & verified coalition IDs on TASK_BOOTSTRAP_PORT (0x4371) */
	uint32_t bs = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xd6;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1; uint16_t sp_pad2; uint8_t sp_disp, sp_type;
		uint32_t srv_pid;
		uint64_t cid_res, cid_jet;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr;
		uint32_t ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t  tr_buf[96];
	} rl_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr;
		uint32_t ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, timers_fired;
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
	reg_msg.id = 0x4371;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u; /* MAKE_SEND */
	reg_msg.srv_pid = (uint32_t)self_pid;
	reg_msg.cid_res = pci.cid[0];
	reg_msg.cid_jet = pci.cid[1];
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd6;
	xsys_mach_port_dealloc(tk, bs);

	/* 6. Execute CFRunLoopRunInMode multiplexing IKOT_TIMER expirations & XPC7 bplist00 OOL source */
	uint32_t norm_fires = 0u, crit_fires = 0u, got_xpc = 0u, reply_port = 0u;
	for (uint32_t step = 0u; step < 16u && (norm_fires < 1u || crit_fires < 2u || !got_xpc); step++) {
		x_zero(&rl_msg, sizeof(rl_msg));
		if (xsys_mach_msg(&rl_msg, 0x03000102u, 0u, sizeof(rl_msg), pset, 2500u) != 0) return 0xd7;
		if (rl_msg.local == tmr_norm) {
			norm_fires++;
		} else if (rl_msg.local == tmr_crit) {
			crit_fires++;
			if (crit_fires == 1u) {
				uint64_t t2 = xsys_mach_absolute_time() + (uint64_t)ticks_1ms;
				if (xsys_mk_timer_arm_leeway(tmr_crit, 1ull, t2, (uint64_t)(ticks_1ms >> 2)) != 0) return 0xd7;
			}
		} else if (rl_msg.local == gport && rl_msg.id == 0x4372) {
			if ((rl_msg.bits & 0x80000000u) == 0u || rl_msg.desc_cnt != 1u || rl_msg.magic != 0x58504337u) return 0xd7;
			if (rl_msg.ool_addr < 0x4000u || rl_msg.ool_size != 4096u) return 0xd7;
			const uint32_t *tr = (const uint32_t *)((const uint8_t *)&rl_msg + rl_msg.size);
			if (tr[0] != 0u || tr[1] < 52u || tr[10] != rl_msg.sup_pid) return 0xd7;

			const void *mptr = 0, *tptr = 0;
			uint32_t mlen = 0u, tlen = 0u, vt = 0u;
			uint64_t q_res = 0ull, q_jet = 0ull, q_goal = 0ull;
			const void *blob = (const void *)rl_msg.ool_addr;
			if (xsys_bplist_get(blob, rl_msg.bplist_len, "mode", &vt, 0, &mptr, &mlen) != 0 || vt != 2u || mlen != 21u || !x_memeq(mptr, "kCFRunLoopDefaultMode", 21u)) return 0xd7;
			if (xsys_bplist_get(blob, rl_msg.bplist_len, "coal_res", &vt, &q_res, 0, 0) != 0 || vt != 1u || q_res != pci.cid[0]) return 0xd7;
			if (xsys_bplist_get(blob, rl_msg.bplist_len, "coal_jet", &vt, &q_jet, 0, 0) != 0 || vt != 1u || q_jet != pci.cid[1]) return 0xd7;
			if (xsys_bplist_get(blob, rl_msg.bplist_len, "timer_goal", &vt, &q_goal, 0, 0) != 0 || vt != 1u || q_goal != 3ull) return 0xd7;
			if (xsys_bplist_get(blob, rl_msg.bplist_len, "token", &vt, 0, &tptr, &tlen) != 0 || vt != 3u || tlen != 12u || !x_memeq(tptr, "CFRUN437OK!!", 12u)) return 0xd7;
			xsys_vm_deallocate(tk, rl_msg.ool_addr, 4096u);
			reply_port = rl_msg.remote;
			got_xpc = 1u;
		} else {
			return 0xd7;
		}
	}
	if (!got_xpc || norm_fires != 1u || crit_fires != 2u) return 0xd7;

	/* 7. Tear down IKOT_TIMER ports (-92) & run 4-core GCD burst to credit task & coalition cpu_time ledgers */
	(void)xsys_port_move_member(tk, tmr_norm, 0u);
	(void)xsys_port_move_member(tk, tmr_crit, 0u);
	if (xsys_mk_timer_destroy(tmr_norm) != 0) return 0xd8;
	if (xsys_mk_timer_destroy(tmr_crit) != 0) return 0xd8;

	if (xsys_dispatch_async_f((uint32_t)&wq_coal_ledger_worker, 0u, 0u) != 0) return 0xd8;
	if (xsys_dispatch_async_f((uint32_t)&wq_coal_ledger_worker, 1u, 0u) != 0) return 0xd8;
	if (xsys_dispatch_async_f((uint32_t)&wq_coal_ledger_worker, 2u, 1u) != 0) return 0xd8;
	if (xsys_dispatch_async_f((uint32_t)&wq_coal_ledger_worker, 3u, 1u) != 0) return 0xd8;
	for (uint32_t sp = 0u; sp < 8000u && (xsys_wq_done_count() < 4u || g_done_mask != 0x0fu); sp++) {
		for (volatile uint32_t y = 0u; y < 400u; y++) __asm__ volatile("nop");
		xsys_swtch_pri();
	}
	if (xsys_wq_done_count() != 4u || g_done_mask != 0x0fu) return 0xd8;

	/* 8. Query XNU Kernel SYS_ledger (373): LEDGER_INFO (0), LEDGER_TEMPLATE_INFO (2) & LEDGER_ENTRY_INFO (1) */
	struct ledger_info437 linfo;
	x_zero(&linfo, sizeof(linfo));
	if (xsys_ledger(0 /* LEDGER_INFO */, (uint32_t)self_pid, (uint32_t)&linfo, 0u) != 0) return 0xd9;
	if (linfo.li_entries <= 0 || linfo.li_entries > 160) return 0xd9;

	int tcnt = (int)linfo.li_entries;
	x_zero(g_ltmpl, sizeof(g_ltmpl));
	if (xsys_ledger(2 /* LEDGER_TEMPLATE_INFO */, (uint32_t)g_ltmpl, (uint32_t)&tcnt, 0u) != 0) return 0xd9;
	if (tcnt <= 0 || tcnt > 160) return 0xd9;
	int cpu_idx = -1;
	for (int i = 0; i < tcnt; i++) {
		if (x_streq(g_ltmpl[i].lti_name, "cpu_time")) { cpu_idx = i; break; }
	}
	if (cpu_idx < 0) return 0xd9;

	int ecnt = (int)linfo.li_entries;
	x_zero(g_lentries, sizeof(g_lentries));
	if (xsys_ledger(1 /* LEDGER_ENTRY_INFO */, (uint32_t)self_pid, (uint32_t)g_lentries, (uint32_t)&ecnt) != 0) return 0xd9;
	if (ecnt <= cpu_idx || g_lentries[cpu_idx].lei_credit <= 0) return 0xd9;

	/* 9. Compact dynamic image table via dlclose() (4 -> 3) */
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xda;

	/* 10. Encode bplist00 telemetry reply & send zero-copy via MACH_MSG_OOL_DESCRIPTOR */
	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va < 0x4000u) return 0xdb;
	struct xcf_kv437 ritems[5];
	x_zero(ritems, sizeof(ritems));
	ritems[0].key = "status";       ritems[0].vtype = 2u; ritems[0].ptr_val = "CF437";    ritems[0].ptr_len = 5u;
	ritems[1].key = "wq_xor";       ritems[1].vtype = 1u; ritems[1].u64_val = (uint64_t)g_plug_xor;
	ritems[2].key = "ledger_cpu";   ritems[2].vtype = 1u; ritems[2].u64_val = (uint64_t)g_lentries[cpu_idx].lei_credit;
	ritems[3].key = "timers_fired"; ritems[3].vtype = 1u; ritems[3].u64_val = (uint64_t)(norm_fires + crit_fires);
	ritems[4].key = "digest";       ritems[4].vtype = 3u; ritems[4].ptr_val = "COAL437!"; ritems[4].ptr_len = 8u;
	int rep_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, ritems, 5u);
	if (rep_len < 42) return 0xdb;

	x_zero(&tx, sizeof(tx));
	tx.bits = 0x80000000u | 18u;
	tx.size = sizeof(tx);
	tx.remote = reply_port;
	tx.id = 0x4373;
	tx.desc_cnt = 1u;
	tx.ool_addr = rep_va;
	tx.ool_size = 4096u;
	tx.ool_dealloc = 1u;
	tx.ool_copy = 1u;
	tx.ool_type = 1u;
	tx.magic = 0x58504337u;
	tx.bplist_len = (uint32_t)rep_len;
	tx.timers_fired = norm_fires + crit_fires;
	if (xsys_mach_msg(&tx, 1u, sizeof(tx), 0u, 0u, 0u) != 0) return 0xdb;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 2500u) != 0 || ack_rx.id != 0x4374) return 0xdc;

	(void)xsys_port_move_member(tk, gport, 0u);
	xsys_mach_port_dealloc(tk, pset);
	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4370beefu, 0u) != 0) return 0xdc;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(224u, 248u, 0xfbe0u, &fb_hash) != 0 || fb_hash == 0u) return 0xdd;
	return 0x71;
}
