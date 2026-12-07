typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

struct xcf_kv438 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct memstat_prio_entry438 {
	int32_t  pid;
	int32_t  priority;
	uint64_t user_data;
	int32_t  limit;
	uint32_t state;
};

struct memstat_memlimit_props438 {
	int32_t  memlimit_active;
	uint32_t memlimit_active_attr;
	int32_t  memlimit_inactive;
	uint32_t memlimit_inactive_attr;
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
extern int xsys_proc_setthreadname(const char *name);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_shm_open(const char *name, uint32_t flags, uint32_t mode);
extern uint32_t xsys_mmap_shared_rw(int fd, uint32_t len);
extern int xsys_munmap(uint32_t va, uint32_t len);
extern int xsys_close(int fd);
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
extern int xsys_eventlink_associate(uint32_t el_port, uint32_t th_port, uint32_t option);
extern int xsys_eventlink_disassociate(uint32_t el_port, uint32_t option);
extern int xsys_eventlink_signal(uint32_t el_port, uint64_t sig_cnt, uint64_t *out_rv);
extern int xsys_eventlink_wait_until(uint32_t el_port, uint64_t wait_cnt, uint64_t deadline, uint32_t clock_id, uint32_t option, uint64_t *out_rv);
extern int xsys_eventlink_signal_wait_until(uint32_t el_port, uint64_t wait_cnt, uint64_t sig_cnt, uint64_t deadline, uint32_t clock_id, uint32_t option, uint64_t *out_rv);
extern int xsys_memorystatus_control(uint32_t cmd, int32_t pid, uint32_t flags, void *buf, uint32_t bufsz);
extern int xsys_memorystatus_get_level(int32_t *out_lvl);
extern uint64_t xsys_os_proc_available_memory(void);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor438 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void evlink438_ctor(void) {
	g_ctor438 = xsys_step_order(2u);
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
static void wq_evlink_jetsam_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	uint32_t val = fn ? call_plug2(fn, 0x4380u + slot, 0x7700u ^ (slot << 4)) : 0u;
	atomic_xor32(&g_plug_xor, val);
	atomic_or32(&g_done_mask, (1u << slot));
}

int main(int argc, char **argv) {
	if (g_ctor438 != 3u || xsys_step_order(3u) != 4u) return 0xd1;
	if (argc != 2 || !x_streq(argv[1], "--evlink-438")) return 0xd1;
	if (xsys_proc_setthreadname("evlink.jet.438") != 0) return 0xd1;
	if (xsys_dispatch_wq_init() != 0) return 0xd1;

	uint32_t tk = xsys_task_self();
	int self_pid = xsys_getpid();

	/* 1. Hot-load /tmp/libplug433.dylib via dlopen() */
	if (xsys_dyld_image_count() != 3u) return 0xd2;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd2;
	uint32_t pfn = xsys_dlsym(h, "plug_xpc_eval");
	if (pfn == 0u) return 0xd2;
	g_plug_fn = pfn;

	/* 2. Attach to zero-copy POSIX shared-memory real-time ring /rtel438 */
	int shfd = xsys_shm_open("/rtel438", 2u /* O_RDWR */, 0u);
	if (shfd < 0) return 0xd3;
	uint32_t shva = xsys_mmap_shared_rw(shfd, 4096u);
	xsys_close(shfd);
	if (shva < 0x4000u || shva >= 0xf0000000u) return 0xd3;
	volatile uint32_t *shm = (volatile uint32_t *)shva;
	if (shm[0] != 0x45564c38u || shm[1] != 4u) return 0xd3;

	/* 3. Construct guarded service port (0x4380beef) & register on TASK_BOOTSTRAP_PORT (0x4381) */
	uint32_t gport = 0u, bs = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4380beefu, 0u, &gport) != 0 || gport == 0u) return 0xd4;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xd4;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1; uint16_t sp_pad2; uint8_t sp_disp, sp_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t el_name, el_pad1; uint16_t el_pad2; uint8_t el_disp, el_type;
		uint32_t ool_addr, ool_size; uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t  tr[64];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size; uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs;
	reg_msg.id = 0x4381;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 19u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd5;
	xsys_mach_port_dealloc(tk, bs);

	/* 4. Receive XPC8 request (0x4382) carrying remote IKOT_EVENTLINK port + CoW OOL bplist00 */
	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd6;
	if (req_msg.id != 0x4382 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 2u ||
	    req_msg.magic != 0x58504338u || req_msg.el_name == 0u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) return 0xd6;
	uint32_t reply_port = req_msg.remote;
	uint32_t el_port = req_msg.el_name;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	uint64_t rounds_u64 = 0ull, lim_u64 = 0ull;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 || vt != 2u || op_len != 13u || !x_memeq(op_ptr, "evlink_jetsam", 13u)) return 0xd7;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "rounds", &vt, &rounds_u64, 0, 0) != 0 || vt != 1u || rounds_u64 != 4ull) return 0xd7;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "expect_limit_mb", &vt, &lim_u64, 0, 0) != 0 || vt != 1u || lim_u64 != 64ull) return 0xd7;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 || vt != 3u || tk_len != 8u || !x_memeq(tk_ptr, "EVJET438", 8u)) return 0xd7;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* 5. Verify RunningBoard / Jetsam memorystatus properties applied by supervisor (440/453/534) */
	int32_t mem_lvl[2] = { -1, -1 };
	if (xsys_memorystatus_get_level(&mem_lvl[0]) != 0 || mem_lvl[0] < 0 || mem_lvl[0] > 100) return 0xd8;
	if (xsys_memorystatus_control(17u /* GET_PROCESS_IS_MANAGED */, self_pid, 0u, 0, 0u) != 1) return 0xd8;

	struct memstat_memlimit_props438 mmp;
	x_zero(&mmp, sizeof(mmp));
	if (xsys_memorystatus_control(8u /* GET_MEMLIMIT_PROPERTIES */, self_pid, 0u, &mmp, sizeof(mmp)) != 0) return 0xd8;
	if (mmp.memlimit_active != 64 || mmp.memlimit_inactive != 32 || (mmp.memlimit_inactive_attr & 1u) == 0u) return 0xd8;

	struct memstat_prio_entry438 mpe;
	x_zero(&mpe, sizeof(mpe));
	if (xsys_memorystatus_control(1u /* GET_PRIORITY_LIST */, self_pid, 0u, &mpe, sizeof(mpe)) != (int)sizeof(mpe)) return 0xd8;
	if (mpe.pid != self_pid || mpe.priority != 100 || mpe.user_data != 0x4380deadbeef4380ull || mpe.limit != 64 || (mpe.state & 0x40u) == 0u /* kMemorystatusAssertion = 0x40 */) return 0xd8;

	uint64_t avail_mem = xsys_os_proc_available_memory();
	if (avail_mem == 0ull || avail_mem > (64ull << 20)) return 0xd8;

	/* 6. Associate real-time worker thread to IKOT_EVENTLINK & run 4 direct thread-handoff ping-pong rounds */
	uint32_t thp = xsys_thread_self();
	if (xsys_eventlink_associate(el_port, thp, 0u /* MELA_OPTION_NONE */) != 0) return 0xd9;
	xsys_mach_port_dealloc(tk, thp);

	uint32_t tb_num = 0u, tb_den = 0u, rem = 0u;
	if (xsys_mach_timebase_info(&tb_num, &tb_den) != 0) return 0xd9;
	uint32_t q1 = u32_divmod(1000000u, tb_num, &rem);
	uint32_t q2 = u32_divmod(rem * tb_den, tb_num, 0);
	uint32_t ticks_1ms = q1 * tb_den + q2;
	uint64_t deadline = xsys_mach_absolute_time() + ((uint64_t)ticks_1ms * 2500ull);

	/* Signal supervisor via shm[2] == 1 that child is associated & ready, then enter wait_until(0) */
	shm[2] = 1u;
	__asm__ volatile("dmb ish" ::: "memory");

	uint64_t el_rv = 0ull;
	if (xsys_eventlink_wait_until(el_port, 0ull, deadline, 1u /* KERN_CLOCK_MACH_ABSOLUTE_TIME */, 0u, &el_rv) != 0) return 0xda;
	if (((el_rv >> 56) & 0xffull) != 0ull || (el_rv & 0x00ffffffffffffffull) != 1ull) return 0xda;

	for (uint32_t r = 0u; r < 4u; r++) {
		__asm__ volatile("dmb ish" ::: "memory");
		uint32_t in_v = shm[8u + r];
		uint32_t exp_in = 0x43800000u ^ (r * 0x1111u) ^ (uint32_t)self_pid;
		if (in_v != exp_in) return 0xdb;
		uint32_t out_v = call_plug2(pfn, in_v & 0xffffu, 0x4380u + r);
		shm[16u + r] = out_v;
		__asm__ volatile("dmb ish" ::: "memory");

		if (r < 3u) {
			el_rv = 0ull;
			if (xsys_eventlink_signal_wait_until(el_port, (uint64_t)(r + 1u), 0ull, deadline, 1u, 0u, &el_rv) != 0) return 0xdc;
			if (((el_rv >> 56) & 0xffull) != 0ull || (el_rv & 0x00ffffffffffffffull) != (uint64_t)(r + 2u)) return 0xdc;
		} else {
			el_rv = 0ull;
			if (xsys_eventlink_signal(el_port, 0ull, &el_rv) != 0) return 0xdc;
			if (((el_rv >> 56) & 0xffull) != 0ull) return 0xdc;
		}
	}

	/* Disassociate child side BEFORE sending 0x4383 reply, keeping el_port send-right alive until 0x4384 ack so no-senders does not prematurely terminate el_sup! */
	if (xsys_eventlink_disassociate(el_port, 0u) != 0) return 0xdd;

	/* 7. Dispatch 4-core GCD workqueue burst, compact libplug433.dylib via dlclose() (4 -> 3), render ST7789 band */
	uint32_t wfn = (uint32_t)&wq_evlink_jetsam_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xde;
	}
	for (uint32_t spin = 0u; spin < 400000u; spin++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xde;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xdf;
	xsys_munmap(shva, 4096u);

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(196u, 220u, 0x781fu /* Royal Violet */, &fb_hash) != 0) return 0xe0;

	/* 8. Reply with bplist00 CoW OOL XPC8 dictionary (0x4383) & wait for 0x4384 ack */
	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe1;
	struct xcf_kv438 kvs[6] = {
		{ "status",    2u, 0ull,                 "EV438",    5u },
		{ "wq_xor",    1u, (uint64_t)g_plug_xor, 0,          0u },
		{ "el_rounds", 1u, 4ull,                 0,          0u },
		{ "jet_prio",  1u, 100ull,               0,          0u },
		{ "avail_mem", 1u, avail_mem,            0,          0u },
		{ "digest",    3u, 0ull,                 "EVJET438", 8u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 6u);
	if (bp_len <= 40) return 0xe1;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4383;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504338u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe1;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4384) return 0xe2;

	xsys_mach_port_dealloc(tk, el_port);
	if (xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4380beefu, 0u) != 0) return 0xe2;
	return 0x72;
}
