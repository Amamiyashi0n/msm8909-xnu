/*
 * Milestone #465: userland/apps/clk_pset.c (/tmp/clk_pset465, armv7k MH_PIE, 0 blx, exit 0x8e)
 * 1. Mach Clock Subsystem: host_get_clock_service (206 SYSTEM_CLOCK & CALENDAR_CLOCK),
 *    clock_get_time (1000), clock_get_attributes (1001 CLOCK_GET_TIME_RES), asynchronous
 *    clock_alarm (1002 -> clock_alarm_reply 3125107), clock_sleep_trap (-62), &
 *    mk_timer_arm_leeway_trap (-95 MK_TIMER_CRITICAL)
 * 2. 4-Core Cortex-A7 Mach Processor & Processor-Set SMP Introspection:
 *    processor_set_default (213), host_processors (407), host_processor_sets (419),
 *    host_processor_set_priv (420), processor_info (3002 BASIC & CPU_LOAD across 4 cores),
 *    processor_get_assignment (3005), processor_set_statistics (4000 BASIC & LOAD),
 *    processor_set_stack_usage (4008), & processor_set_tasks_with_flavor (4010 TASK_FLAVOR_NAME)
 * 3. Mach Kernel Fast Traps & Special Host Ports: mach_generate_activity_id (-43),
 *    task_name_for_pid (-44), pid_for_task (-46), thread_get_special_reply_port (-50),
 *    _kernelrpc_mach_port_type_trap (-76), _kernelrpc_mach_port_request_notification_trap (-77),
 *    host_get/set_special_port_from_user (412/413 slot 10 KERN_NO_ACCESS & HOST_TELEMETRY_PORT=20), &
 *    mach_memory_entry_access_tracking (4901)
 * 4. Darwin 23 Extended VFS, Memory & 64-Bit Nanosecond Ulock: SYS_fdatasync (187),
 *    SYS_fsgetpath_ext (217 across rename), SYS_memorystatus_available_memory (534 64-bit r0:r1),
 *    SYS_vm_pressure_monitor (296), SYS_process_policy (323 NO_SMT & TECS), &
 *    Cross-Process MAP_SHARED SYS_ulock_wait2 (544) + fork() Child Wake (EXIT:00000057)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Solar Amber-Gold Band 284..306 (0xfd20) + XPC1 "CP465"
 */
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef signed short       int16_t;
typedef unsigned int       uint32_t;
typedef int                int32_t;
typedef unsigned long long uint64_t;
typedef long long          int64_t;
typedef unsigned long      size_t;

#pragma pack(push, 4)
struct mig_hdr465 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct port_desc465 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t  disp, type;
};

struct ool_ports_desc465 {
	uint32_t addr, count;
	uint8_t  dealloc, copy, disp, type;
};

struct mach_ts465 {
	uint32_t tv_sec;
	int32_t  tv_nsec;
};

struct stat64_32_465 {
	int32_t  st_dev;
	uint16_t st_mode;
	uint16_t st_nlink;
	uint64_t st_ino;
	uint32_t st_uid;
	uint32_t st_gid;
	int32_t  st_rdev;
	uint32_t st_times[8];
	uint32_t _aapcs_pad60;
	int64_t  st_size;
	int64_t  st_blocks;
	int32_t  st_blksize;
	uint32_t st_flags;
	uint32_t st_gen;
	int32_t  st_lspare;
	int64_t  st_qspare[2];
	uint32_t _tail_guard[4];
};

struct statfs64_465 {
	uint32_t f_bsize;
	int32_t  f_iosize;
	uint64_t f_blocks, f_bfree, f_bavail, f_files, f_ffree;
	int32_t  f_fsid[2];
	uint32_t f_owner, f_type, f_flags, f_fssubtype;
	char     f_fstypename[16];
	char     f_mntonname[1024];
	char     f_mntfromname[1024];
	uint32_t f_flags_ext;
	uint32_t f_reserved[7];
};

struct cf_kv465 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern uint32_t xsys_host_self(void);
extern uint32_t xsys_reply_port441(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern uint32_t xsys_mmap_shared_rw(int fd, uint32_t len);
extern int xsys_munmap(uint32_t addr, uint32_t len);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);
extern uint64_t xsys_mach_absolute_time(void);
extern uint32_t xsys_mk_timer_create(void);
extern int xsys_mk_timer_destroy(uint32_t name);
extern int xsys_mk_timer_cancel(uint32_t name, uint64_t *out_armed);
extern int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_statfs64_449(const char *path, void *buf);
extern int xsys_rename451(const char *from, const char *to);
extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern void xsys_exit453(int code);

extern int xsys_generate_activity_id465(uint32_t target, int count, uint64_t *out_id);
extern int xsys_task_name_for_pid465(uint32_t target_tport, int pid, uint32_t *out_tname);
extern int xsys_pid_for_task465(uint32_t tport, int *out_pid);
extern uint32_t xsys_thread_get_special_reply_port465(void);
extern int xsys_clock_sleep_trap465(uint32_t clk_name, int sleep_type, int sec, int nsec, void *wakeup_ts);
extern int xsys_port_type_trap465(uint32_t target, uint32_t name, uint32_t *out_ptype);
extern int xsys_port_req_notif_trap465(uint32_t target, uint32_t name, int32_t msgid, uint32_t sync, uint32_t notify, uint32_t notifyPoly, uint32_t *out_prev);
extern int xsys_mk_timer_arm_leeway465(uint32_t name, uint64_t flags, uint64_t expire, uint64_t leeway);
extern int xsys_fdatasync465(int fd);
extern int xsys_fsgetpath_ext465(char *buf, uint32_t bufsz, const void *fsid, uint64_t objid, uint32_t opts);
extern int xsys_vm_pressure_monitor465(int wait_p, uint32_t nsecs, uint32_t *out_reclaimed);
extern int xsys_process_policy465(int scope, int action, int policy, int subtype, void *attrp, int pid, uint64_t tid);
extern uint64_t xsys_memstat_avail465(void);
extern int xsys_ulock_wait2_465(uint32_t op, void *addr, uint64_t val, uint64_t timeout_ns, uint64_t val2);
extern int xsys_ulock_wake465(uint32_t op, void *addr, uint64_t wake_val);

static volatile uint32_t g_ctor465 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;
static struct statfs64_465 g_sfs465;

__attribute__((constructor, used))
static void clkpset465_ctor(void) {
	g_ctor465 = xsys_step_order(2u) + 0x46500000u;
}

void *memset(void *dst, int c, size_t n) {
	uint8_t *p = (uint8_t *)dst;
	for (size_t i = 0; i < n; i++) p[i] = (uint8_t)c;
	return dst;
}

void *memcpy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0; i < n; i++) d[i] = s[i];
	return dst;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) {
		if (pa[i] != pb[i]) return 0;
	}
	return 1;
}

static uint32_t x_strlen(const char *s) {
	uint32_t n = 0u;
	while (s[n]) n++;
	return n;
}

static void x_atomic_or(volatile uint32_t *p, uint32_t v) {
	uint32_t old, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"orr %0, %0, %3\n\t"
		"strex %1, %0, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(old), "=&r"(st)
		: "r"(p), "r"(v)
		: "cc", "memory"
	);
}

static void x_atomic_xor(volatile uint32_t *p, uint32_t v) {
	uint32_t old, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"eor %0, %0, %3\n\t"
		"strex %1, %0, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(old), "=&r"(st)
		: "r"(p), "r"(v)
		: "cc", "memory"
	);
}

static uint32_t call_plug_pure_arm(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r3 __asm__("r3") = fn;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"bx %2\n\t"
		: "+r"(r0), "+r"(r1)
		: "r"(r3)
		: "r2", "r12", "lr", "cc", "memory"
	);
	return r0;
}

static void wq_worker465(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (fn != 0u) {
		uint32_t a = 0x4650u + slot;
		uint32_t b = 0xd465u ^ (slot << 4);
		uint32_t r = call_plug_pure_arm(fn, a, b);
		x_atomic_xor(&g_plug_xor, r);
	}
	x_atomic_or(&g_done_mask, 1u << (slot & 3u));
}

static int mig_rpc465(void *req, uint32_t req_sz, void *rep, uint32_t rep_sz, uint32_t rp, int32_t want_id) {
	if (xsys_mach_msg(req, 1u /* MACH_SEND_MSG */, req_sz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u /* MACH_RCV_MSG | MACH_RCV_TIMEOUT */, 0u, rep_sz, rp, 4000u) != 0) return -2;
	const struct mig_hdr465 *rh = (const struct mig_hdr465 *)rep;
	if (rh->id != want_id) return -3;
	return 0;
}

/* MIG 206: host_get_clock_service */
static int mig_host_get_clock465(uint32_t host, uint32_t rp, int32_t clk_id, uint32_t *out_clk) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t clk_id; } req;
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 clk; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = host; req.h.local = rp; req.h.id = 206;
	req.ndr[1] = 1u; req.clk_id = clk_id;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 306) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.clk.name == 0u) return -2;
	*out_clk = rep.clk.name;
	return 0;
}

/* MIG 1000: clock_get_time */
static int mig_clock_get_time465(uint32_t clk, uint32_t rp, struct mach_ts465 *out_ts) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; } req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc; struct mach_ts465 ts; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = clk; req.h.local = rp; req.h.id = 1000;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 1100) != 0 || rep.rc != 0) return -1;
	*out_ts = rep.ts;
	return 0;
}

/* MIG 1001: clock_get_attributes */
static int mig_clock_get_attr465(uint32_t clk, uint32_t rp, int32_t flavor, int32_t *out_attr) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; int32_t attr; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = clk; req.h.local = rp; req.h.id = 1001;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = 1u;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 1101) != 0 || rep.rc != 0 || rep.cnt != 1u) return -1;
	*out_attr = rep.attr;
	return 0;
}

/* MIG 1002: clock_alarm */
static int mig_clock_alarm465(uint32_t clk, uint32_t rp, int32_t atype, uint32_t sec, int32_t nsec, uint32_t aport) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct port_desc465 aport;
		uint32_t ndr[2];
		int32_t atype;
		struct mach_ts465 ts;
	} req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = clk; req.h.local = rp; req.h.id = 1002;
	req.body_cnt = 1u; req.aport.name = aport; req.aport.disp = 21u /* MAKE_SEND_ONCE */; req.aport.type = 0u;
	req.ndr[1] = 1u; req.atype = atype; req.ts.tv_sec = sec; req.ts.tv_nsec = nsec;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 1102) != 0 || rep.rc != 0) return -1;
	return 0;
}

/* MIG 213: processor_set_default */
static int mig_pset_default465(uint32_t host, uint32_t rp, uint32_t *out_pset) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; } req;
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 pset; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = host; req.h.local = rp; req.h.id = 213;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 313) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.pset.name == 0u) return -2;
	*out_pset = rep.pset.name;
	return 0;
}

/* MIG 407 (host_processors) / 419 (host_processor_sets) */
static int mig_host_ool_ports465(uint32_t host, uint32_t rp, int32_t id, uint32_t *out_va, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; } req;
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct ool_ports_desc465 ool;
		uint32_t ndr[2];
		uint32_t cnt;
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = host; req.h.local = rp; req.h.id = id;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, id + 100) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.ool.addr == 0u || rep.cnt == 0u) return -2;
	*out_va = rep.ool.addr;
	*out_cnt = rep.cnt;
	return 0;
}

/* MIG 420: host_processor_set_priv */
static int mig_host_pset_priv465(uint32_t host, uint32_t rp, uint32_t pset_name, uint32_t *out_priv) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 pset; } req;
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 priv; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = host; req.h.local = rp; req.h.id = 420;
	req.body_cnt = 1u; req.pset.name = pset_name; req.pset.disp = 19u /* COPY_SEND */; req.pset.type = 0u;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 520) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.priv.name == 0u) return -2;
	*out_priv = rep.priv.name;
	return 0;
}

/* MIG 3002: processor_info */
static int mig_processor_info465(uint32_t tk, uint32_t proc_port, uint32_t rp, int32_t flavor, uint32_t want_cnt, int32_t *out_vals, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } req;
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct port_desc465 host;
		uint32_t ndr[2];
		uint32_t cnt;
		int32_t info[20];
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = proc_port; req.h.local = rp; req.h.id = 3002;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = want_cnt;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 3102) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u) return -2;
	if (rep.host.name != 0u) (void)xsys_mach_port_dealloc(tk, rep.host.name);
	for (uint32_t i = 0u; i < rep.cnt && i < want_cnt; i++) out_vals[i] = rep.info[i];
	*out_cnt = rep.cnt;
	return 0;
}

/* MIG 3005: processor_get_assignment */
static int mig_processor_get_assign465(uint32_t proc_port, uint32_t rp, uint32_t *out_pset) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; } req;
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 pset; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = proc_port; req.h.local = rp; req.h.id = 3005;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 3105) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.pset.name == 0u) return -2;
	*out_pset = rep.pset.name;
	return 0;
}

/* MIG 4000: processor_set_statistics (LOAD_INFO=4; BASIC_INFO=5 returns KERN_INVALID_ARGUMENT=4) */
static int mig_pset_stats465(uint32_t pset, uint32_t rp, int32_t flavor, uint32_t want_cnt, int32_t *out_vals, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; int32_t info[8]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = pset; req.h.local = rp; req.h.id = 4000;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = want_cnt;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 4100) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	for (uint32_t i = 0u; i < rep.cnt && i < want_cnt; i++) out_vals[i] = rep.info[i];
	*out_cnt = rep.cnt;
	return 0;
}

/* MIG 4009: processor_set_info (complex reply with host port + BASIC_INFO=5) */
static int mig_pset_info465(uint32_t tk, uint32_t pset, uint32_t rp, int32_t flavor, uint32_t want_cnt, int32_t *out_vals, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } req;
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct port_desc465 host;
		uint32_t ndr[2];
		uint32_t cnt;
		int32_t info[16];
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = pset; req.h.local = rp; req.h.id = 4009;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = want_cnt;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 4109) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u) return -2;
	if (rep.host.name != 0u) (void)xsys_mach_port_dealloc(tk, rep.host.name);
	for (uint32_t i = 0u; i < rep.cnt && i < want_cnt; i++) out_vals[i] = rep.info[i];
	*out_cnt = rep.cnt;
	return 0;
}

/* MIG 4008: processor_set_stack_usage (returns KERN_NOT_SUPPORTED=46 on RELEASE, 0 on DEV/DEBUG) */
static int mig_pset_stack_usage465(uint32_t pset_priv, uint32_t rp, uint32_t *out_total, uint32_t *out_space, uint32_t *out_res) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; } req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc; uint32_t ltotal, space, resident, maxu, maxs; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = pset_priv; req.h.local = rp; req.h.id = 4008;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 4108) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	*out_total = rep.ltotal;
	*out_space = rep.space;
	*out_res = rep.resident;
	return 0;
}

/* MIG 4010: processor_set_tasks_with_flavor */
static int mig_pset_tasks_flavor465(uint32_t pset_priv, uint32_t rp, uint32_t flavor, uint32_t *out_va, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; uint32_t flavor; } req;
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct ool_ports_desc465 ool;
		uint32_t ndr[2];
		uint32_t cnt;
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = pset_priv; req.h.local = rp; req.h.id = 4010;
	req.ndr[1] = 1u; req.flavor = flavor;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 4110) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.ool.addr == 0u || rep.cnt == 0u) return -2;
	*out_va = rep.ool.addr;
	*out_cnt = rep.cnt;
	return 0;
}

/* MIG 412: host_get_special_port_from_user */
static int mig_host_get_special465(uint32_t host, uint32_t rp, int32_t which, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t node, which; } req;
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 port; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = host; req.h.local = rp; req.h.id = 412;
	req.ndr[1] = 1u; req.node = -1; req.which = which;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 512) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u) return -2;
	*out_port = rep.port.name;
	return 0;
}

/* MIG 413: host_set_special_port_from_user */
static int mig_host_set_special465(uint32_t host, uint32_t rp, int32_t which, uint32_t port, uint8_t disp) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t body_cnt; struct port_desc465 port; uint32_t ndr[2]; int32_t which; } req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = host; req.h.local = rp; req.h.id = 413;
	req.body_cnt = 1u; req.port.name = port; req.port.disp = disp; req.port.type = 0u;
	req.ndr[1] = 1u; req.which = which;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 513) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 4817 (_mach_make_memory_entry) & 4901 (mach_memory_entry_access_tracking) */
static int mig_make_mementry465(uint32_t tk, uint32_t rp, uint32_t va, uint32_t sz, uint32_t perm, uint32_t *out_ent) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct port_desc465 par;
		uint32_t ndr[2];
		uint32_t sz_lo, sz_hi, off_lo, off_hi, perm;
	} req;
	struct {
		struct mig_hdr465 h;
		uint32_t body_cnt;
		struct port_desc465 obj;
		uint32_t ndr[2];
		uint32_t sz_lo, sz_hi;
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = 68u; req.h.remote = tk; req.h.local = rp; req.h.id = 4817;
	req.body_cnt = 1u; req.par.name = 0u; req.par.disp = 19u; req.par.type = 0u;
	req.ndr[1] = 1u; req.sz_lo = sz; req.off_lo = va; req.perm = perm;
	if (mig_rpc465(&req, 68u, &rep, sizeof(rep), rp, 4917) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.obj.name == 0u || rep.sz_lo != sz) return -2;
	*out_ent = rep.obj.name;
	return 0;
}

static int mig_mementry_access_track465(uint32_t ment, uint32_t rp, int32_t track_in) {
	#pragma pack(push, 4)
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t track; } req;
	struct { struct mig_hdr465 h; uint32_t ndr[2]; int32_t rc, track; uint32_t rds, wrs; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = ment; req.h.local = rp; req.h.id = 4901;
	req.ndr[1] = 1u; req.track = track_in;
	if (mig_rpc465(&req, sizeof(req), &rep, sizeof(rep), rp, 5001) != 0) return -1;
	return (int)rep.rc;
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if ((g_ctor465 & 0xffff0000u) != 0x46500000u) return 0xd0;
	uint32_t tk = xsys_task_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	int self_pid = xsys_getpid();
	if (tk == 0u || hs == 0u || rp == 0u || self_pid <= 1) return 0xd0;

	/* === 1. Mach Clock Services (206, 1000..1002 -> 3125107), clock_sleep_trap (-62), & mk_timer_arm_leeway_trap (-95) === */
	uint32_t clk_mask = 0u;
	uint32_t clk_sys = 0u, clk_cal = 0u;
	if (mig_host_get_clock465(hs, rp, 0 /* SYSTEM_CLOCK */, &clk_sys) == 0 &&
	    mig_host_get_clock465(hs, rp, 1 /* CALENDAR_CLOCK */, &clk_cal) == 0 &&
	    clk_sys != 0u && clk_cal != 0u) {
		clk_mask |= 0x01u;
	}
	struct mach_ts465 ts0, ts_cal, ts_wake;
	x_zero(&ts0, sizeof(ts0)); x_zero(&ts_cal, sizeof(ts_cal)); x_zero(&ts_wake, sizeof(ts_wake));
	int32_t sys_res = 0, cal_res = 0;
	if ((clk_mask & 0x01u) &&
	    mig_clock_get_time465(clk_sys, rp, &ts0) == 0 &&
	    mig_clock_get_time465(clk_cal, rp, &ts_cal) == 0 &&
	    mig_clock_get_attr465(clk_sys, rp, 1 /* CLOCK_GET_TIME_RES */, &sys_res) == 0 &&
	    mig_clock_get_attr465(clk_cal, rp, 1 /* CLOCK_GET_TIME_RES */, &cal_res) == 0 &&
	    sys_res > 0 && sys_res <= 1000000000 && cal_res > 0 && ts0.tv_nsec >= 0 && ts0.tv_nsec < 1000000000) {
		clk_mask |= 0x02u;
	}
	uint32_t alarm_port = 0u;
	if ((clk_mask & 0x02u) &&
	    xsys_mach_port_construct_guarded(tk, 0x02u /* QLIMIT */, 4u, 0u, 0u, &alarm_port) == 0 && alarm_port != 0u) {
		#pragma pack(push, 4)
		struct {
			struct mig_hdr465 h;
			uint32_t ndr[2];
			int32_t alarm_code, alarm_type;
			struct mach_ts465 alarm_ts;
			uint8_t tr[32];
		} arep;
		#pragma pack(pop)
		x_zero(&arep, sizeof(arep));
		if (mig_clock_alarm465(clk_sys, rp, 1 /* TIME_RELATIVE */, 0u, 2000000 /* 2 ms */, alarm_port) == 0 &&
		    xsys_mach_msg(&arep, 0x102u /* RCV_MSG|RCV_TIMEOUT */, 0u, sizeof(arep), alarm_port, 2000u) == 0 &&
		    arep.h.id == 3125107 /* clock_alarm_reply */ && arep.alarm_code == 0 &&
		    (arep.alarm_ts.tv_sec > ts0.tv_sec || (arep.alarm_ts.tv_sec == ts0.tv_sec && arep.alarm_ts.tv_nsec >= ts0.tv_nsec))) {
			clk_mask |= 0x04u;
		}
		(void)xsys_mach_port_destruct_guarded(tk, alarm_port, 0, 0u, 0u);
	}
	if ((clk_mask & 0x02u) &&
	    xsys_clock_sleep_trap465(clk_sys, 1 /* TIME_RELATIVE */, 0, 1500000 /* 1.5 ms */, &ts_wake) == 0 &&
	    (ts_wake.tv_sec > ts0.tv_sec || (ts_wake.tv_sec == ts0.tv_sec && ts_wake.tv_nsec >= ts0.tv_nsec))) {
		clk_mask |= 0x08u;
	}
	uint32_t mkt = xsys_mk_timer_create();
	if (mkt != 0u) {
		#pragma pack(push, 4)
		struct { struct mig_hdr465 h; uint64_t armed, fired, pillar; uint8_t tr[32]; } mmsg;
		#pragma pack(pop)
		x_zero(&mmsg, sizeof(mmsg));
		uint64_t now_abs = xsys_mach_absolute_time();
		uint64_t canceled_at = 0ull;
		if (xsys_mk_timer_arm_leeway465(mkt, 1ull /* MK_TIMER_CRITICAL */, now_abs + 40000ull, 10000ull) == 0 &&
		    xsys_mach_msg(&mmsg, 0x102u, 0u, sizeof(mmsg), mkt, 2000u) == 0 &&
		    xsys_mk_timer_cancel(mkt, &canceled_at) == 0) {
			clk_mask |= 0x10u;
		}
		(void)xsys_mk_timer_destroy(mkt);
	}
	if (clk_sys != 0u) (void)xsys_mach_port_dealloc(tk, clk_sys);
	if (clk_cal != 0u) (void)xsys_mach_port_dealloc(tk, clk_cal);
	if (clk_mask != 0x1fu) return (int)(0x90u | clk_mask);

	/* === 2. 4-Core Cortex-A7 Processor & Processor-Set SMP Introspection (213, 407, 419, 420, 3002, 3005, 4000, 4008, 4010) === */
	uint32_t smp_mask = 0u;
	uint32_t def_pset = 0u, proc_va = 0u, proc_cnt = 0u;
	if (mig_pset_default465(hs, rp, &def_pset) == 0 && def_pset != 0u &&
	    mig_host_ool_ports465(hs, rp, 407 /* host_processors */, &proc_va, &proc_cnt) == 0 &&
	    proc_cnt == 4u && proc_va != 0u) {
		smp_mask |= 0x01u;
		const uint32_t *pports = (const uint32_t *)proc_va;
		uint32_t slot_mask = 0u, main_cnt = 0u, assign_ok = 0u;
		uint64_t total_ticks = 0ull;
		for (uint32_t i = 0u; i < 4u; i++) {
			int32_t binfo[8], linfo[8];
			uint32_t bcnt = 0u, lcnt = 0u, apset = 0u;
			x_zero(binfo, sizeof(binfo)); x_zero(linfo, sizeof(linfo));
			if (mig_processor_info465(tk, pports[i], rp, 1 /* PROCESSOR_BASIC_INFO */, 5u, binfo, &bcnt) == 0 &&
			    bcnt >= 5u && binfo[2] /* running */ == 1 && binfo[3] >= 0 && binfo[3] < 4) {
				slot_mask |= (1u << (uint32_t)binfo[3]);
				if (binfo[4] /* is_main */ != 0) main_cnt++;
			}
			if (mig_processor_info465(tk, pports[i], rp, 2 /* PROCESSOR_CPU_LOAD_INFO */, 4u, linfo, &lcnt) == 0 && lcnt >= 4u) {
				total_ticks += (uint32_t)linfo[0] + (uint32_t)linfo[1] + (uint32_t)linfo[2] + (uint32_t)linfo[3];
			}
			if (mig_processor_get_assign465(pports[i], rp, &apset) == 0) {
				if (apset == def_pset) assign_ok++;
				(void)xsys_mach_port_dealloc(tk, apset);
			}
			(void)xsys_mach_port_dealloc(tk, pports[i]);
		}
		(void)xsys_vm_deallocate(tk, proc_va, proc_cnt * 4u);
		if (slot_mask == 0x0fu && main_cnt == 1u && assign_ok == 4u && total_ticks > 0ull) {
			smp_mask |= 0x02u;
		}
	}
	uint32_t psets_va = 0u, psets_cnt = 0u, pset_priv = 0u;
	if ((smp_mask & 0x01u) &&
	    mig_host_ool_ports465(hs, rp, 419 /* host_processor_sets */, &psets_va, &psets_cnt) == 0 &&
	    psets_cnt >= 1u && psets_va != 0u) {
		const uint32_t *psarr = (const uint32_t *)psets_va;
		uint32_t first_ps = psarr[0];
		for (uint32_t i = 0u; i < psets_cnt; i++) (void)xsys_mach_port_dealloc(tk, psarr[i]);
		(void)xsys_vm_deallocate(tk, psets_va, psets_cnt * 4u);
		if (first_ps == def_pset && mig_host_pset_priv465(hs, rp, def_pset, &pset_priv) == 0 && pset_priv != 0u) {
			smp_mask |= 0x04u;
		}
	}
	if (smp_mask & 0x04u) {
		int32_t psb[4], psl[4];
		uint32_t psb_cnt = 0u, psl_cnt = 0u, st_tot = 0u, st_sp = 0u, st_res = 0u;
		x_zero(psb, sizeof(psb)); x_zero(psl, sizeof(psl));
		int st_rc = mig_pset_stack_usage465(pset_priv, rp, &st_tot, &st_sp, &st_res);
		if (mig_pset_info465(tk, def_pset, rp, 5 /* PROCESSOR_SET_BASIC_INFO */, 2u, psb, &psb_cnt) == 0 &&
		    psb_cnt >= 2u && psb[0] == 4 && psb[1] > 0 &&
		    mig_pset_stats465(def_pset, rp, 5 /* BASIC rejected on 4000 */, 2u, psb, &psb_cnt) == 4 &&
		    mig_pset_stats465(def_pset, rp, 4 /* PROCESSOR_SET_LOAD_INFO */, 4u, psl, &psl_cnt) == 0 &&
		    psl_cnt >= 4u && psl[0] /* task_count */ >= 2 && psl[1] /* thread_count */ >= 4 &&
		    (st_rc == 46 /* KERN_NOT_SUPPORTED on RELEASE */ ||
		     (st_rc == 0 && st_tot >= 4u && st_res > 0u && st_sp >= st_res))) {
			smp_mask |= 0x08u;
		}
		uint32_t tlist_va = 0u, tlist_cnt = 0u;
		if (mig_pset_tasks_flavor465(pset_priv, rp, 3u /* TASK_FLAVOR_NAME */, &tlist_va, &tlist_cnt) == 0 &&
		    tlist_cnt >= 2u && tlist_va != 0u) {
			const uint32_t *tnames = (const uint32_t *)tlist_va;
			uint32_t saw_pid1 = 0u, saw_self = 0u;
			for (uint32_t i = 0u; i < tlist_cnt; i++) {
				int qpid = -1;
				if (xsys_pid_for_task465(tnames[i], &qpid) == 0) {
					if (qpid == 1) saw_pid1 = 1u;
					if (qpid == self_pid) saw_self = 1u;
				}
				(void)xsys_mach_port_dealloc(tk, tnames[i]);
			}
			(void)xsys_vm_deallocate(tk, tlist_va, tlist_cnt * 4u);
			if (saw_pid1 && saw_self) smp_mask |= 0x10u;
		}
	}
	if (pset_priv != 0u) (void)xsys_mach_port_dealloc(tk, pset_priv);
	if (def_pset != 0u) (void)xsys_mach_port_dealloc(tk, def_pset);
	if (smp_mask != 0x1fu) return (int)(0xa0u | smp_mask);

	/* === 3. Mach Fast Traps (-43, -44, -46, -50, -76, -77), Special Host Port (412/413), & Memory Entry Track (4901) === */
	uint32_t trap_mask = 0u;
	uint64_t aid1 = 0ull, aid2 = 0ull;
	if (xsys_generate_activity_id465(tk, 0, &aid1) == 4 /* KERN_INVALID_ARGUMENT */ &&
	    xsys_generate_activity_id465(tk, 4, &aid1) == 0 && aid1 != 0ull &&
	    xsys_generate_activity_id465(tk, 2, &aid2) == 0 && aid2 == aid1 + 4ull) {
		trap_mask |= 0x01u;
	}
	uint32_t tn_self = 0u, tn_pid1 = 0u;
	int p_self = 0, p_one = 0;
	if (xsys_task_name_for_pid465(tk, self_pid, &tn_self) == 0 && tn_self != 0u &&
	    xsys_task_name_for_pid465(tk, 1, &tn_pid1) == 0 && tn_pid1 != 0u &&
	    xsys_pid_for_task465(tn_self, &p_self) == 0 && p_self == self_pid &&
	    xsys_pid_for_task465(tn_pid1, &p_one) == 0 && p_one == 1) {
		trap_mask |= 0x02u;
	}
	if (tn_self != 0u) (void)xsys_mach_port_dealloc(tk, tn_self);
	if (tn_pid1 != 0u) (void)xsys_mach_port_dealloc(tk, tn_pid1);

	uint32_t srp = xsys_thread_get_special_reply_port465();
	uint32_t srp_type = 0u;
	if (srp != 0u &&
	    xsys_port_type_trap465(tk, srp, &srp_type) == 0 &&
	    (srp_type & 0x00030000u /* MACH_PORT_TYPE_SEND_RECEIVE */) == 0x00030000u) {
		trap_mask |= 0x04u;
	}

	uint32_t tport = 0u, nport = 0u;
	int rc_tp = xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 5u, 0u, 0u, &tport);
	if (rc_tp != 0 || tport == 0u) return (int)(0x10u | ((uint32_t)rc_tp & 0x0fu));
	int rc_np = xsys_mach_port_construct_guarded(tk, 0x02u /* QLIMIT */, 8u, 0u, 0u, &nport);
	if (rc_np != 0 || nport == 0u) return (int)(0x20u | ((uint32_t)rc_np & 0x0fu));
	if (tport != 0u && nport != 0u) {
		uint32_t prev0 = 0xffffffffu, prev1 = 0u, prev2 = 0xffffffffu;
		#pragma pack(push, 4)
		struct { struct mig_hdr465 h; uint32_t ndr[2]; uint32_t mscount; uint8_t tr[32]; } nmsg;
		#pragma pack(pop)
		if (xsys_port_req_notif_trap465(tk, tport, 70 /* MACH_NOTIFY_NO_SENDERS */, 1u, nport, 21u /* MAKE_SEND_ONCE */, &prev0) != 0 || prev0 != 0u) return 0xc1;
		if (xsys_port_req_notif_trap465(tk, tport, 70, 1u, nport, 21u, &prev1) != 0 || prev1 == 0u || prev1 == nport) return 0xc2;
		if (xsys_mach_port_dealloc(tk, prev1) != 0) return 0xc3;
		x_zero(&nmsg, sizeof(nmsg));
		if (xsys_mach_msg(&nmsg, 0x102u, 0u, sizeof(nmsg), nport, 1000u) != 0 || nmsg.h.id != 71 /* MACH_NOTIFY_SEND_ONCE */) return 0xc3;
		if (xsys_mach_port_dealloc(tk, tport) != 0) return 0xc4;
		x_zero(&nmsg, sizeof(nmsg));
		if (xsys_mach_msg(&nmsg, 0x102u, 0u, sizeof(nmsg), nport, 1000u) != 0 || nmsg.h.id != 70 /* MACH_NOTIFY_NO_SENDERS */ || nmsg.mscount < 1u) return 0xc4;
		if (xsys_port_req_notif_trap465(tk, tport, 70, 1u, nport, 21u, &prev2) != 0 || prev2 != 0u) return 0xc5;
		x_zero(&nmsg, sizeof(nmsg));
		if (xsys_mach_msg(&nmsg, 0x102u, 0u, sizeof(nmsg), nport, 1000u) != 0 || nmsg.h.id != 70 || nmsg.mscount < 1u) return 0xc5;
		trap_mask |= 0x08u;
		(void)xsys_mach_port_destruct_guarded(tk, tport, 0, 0u, 0u);
		(void)xsys_mach_port_destruct_guarded(tk, nport, 0, 0u, 0u);
	}

	uint32_t old_sp = 0u, my_sp = 0u, got_sp = 0u, mva = 0u, ment_copy = 0u, ment_obj = 0u;
	int rc_sp = xsys_mach_port_construct_guarded(tk, 0x02u, 4u, 0u, 0u, &my_sp);
	if (rc_sp != 0 || my_sp == 0u) return (int)(0x30u | ((uint32_t)rc_sp & 0x0fu));
	if (my_sp != 0u) {
		int deny_rc = mig_host_set_special465(hs, rp, 10 /* HOST_USER_NOTIFICATION_PORT */, my_sp, 20u /* MAKE_SEND */);
		if (deny_rc != 8 /* KERN_NO_ACCESS */) return 0xc6;
		if (mig_host_get_special465(hs, rp, 20 /* HOST_TELEMETRY_PORT */, &old_sp) != 0) return 0xc7;
		if (mig_host_set_special465(hs, rp, 20 /* HOST_TELEMETRY_PORT */, my_sp, 20u /* MAKE_SEND */) != 0) return 0xc8;
		if (mig_host_get_special465(hs, rp, 20, &got_sp) != 0 || got_sp == 0u) return 0xc9;
		#pragma pack(push, 4)
		struct { struct mig_hdr465 h; uint32_t tag; uint8_t tr[32]; } sp_tx, sp_rx;
		#pragma pack(pop)
		x_zero(&sp_tx, sizeof(sp_tx)); x_zero(&sp_rx, sizeof(sp_rx));
		sp_tx.h.bits = 19u; sp_tx.h.size = 28u; sp_tx.h.remote = got_sp; sp_tx.h.id = 0x465a; sp_tx.tag = 0x4650c0deu;
		int sp_ok = (xsys_mach_msg(&sp_tx, 1u, 28u, 0u, 0u, 0u) == 0 &&
		             xsys_mach_msg(&sp_rx, 0x102u, 0u, sizeof(sp_rx), my_sp, 1000u) == 0 &&
		             sp_rx.h.id == 0x465a && sp_rx.tag == 0x4650c0deu);
		int rst_rc = mig_host_set_special465(hs, rp, 20, old_sp, 19u /* COPY_SEND (NULL clears) */);
		(void)xsys_mach_port_dealloc(tk, got_sp);
		if (old_sp != 0u) (void)xsys_mach_port_dealloc(tk, old_sp);
		(void)xsys_mach_port_destruct_guarded(tk, my_sp, 0, 0u, 0u);
		if (!sp_ok || rst_rc != 0) return 0xca;

		if (xsys_vm_allocate(tk, &mva, 4096u) != 0 || mva == 0u) return 0xcb;
		*(volatile uint32_t *)mva = 0x4650beefu;
		if (mig_make_mementry465(tk, rp, mva, 4096u, 0x200003u /* MAP_MEM_VM_COPY | RW */, &ment_copy) != 0 || ment_copy == 0u) return 0xcb;
		int trk_copy = mig_mementry_access_track465(ment_copy, rp, 1);
		(void)xsys_mach_port_dealloc(tk, ment_copy);
		(void)xsys_vm_deallocate(tk, mva, 4096u);
		if (trk_copy != 4 /* KERN_INVALID_ARGUMENT for is_copy */) return 0xcb;

		if (mig_make_mementry465(tk, rp, 0u, 4096u, 0x020003u /* MAP_MEM_NAMED_CREATE | RW */, &ment_obj) != 0 || ment_obj == 0u) return 0xce;
		int trk_obj = mig_mementry_access_track465(ment_obj, rp, 1);
		(void)xsys_mach_port_dealloc(tk, ment_obj);
		if (trk_obj != 46 /* KERN_NOT_SUPPORTED (!VM_OBJECT_ACCESS_TRACKING) */) return 0xce;
		trap_mask |= 0x10u;
	}
	if (trap_mask != 0x1fu) return (int)(0xb0u | trap_mask);

	/* === 4. BSD fdatasync (187), fsgetpath_ext (217), memstat_avail (534), vm_pressure (296), process_policy (323), & ulock_wait2 (544) === */
	uint32_t bsd_mask = 0u;
	(void)xsys_unlinkat446(-2, "/tmp/cp465_a.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/cp465_b.dat", 0);
	int dfd = xsys_open("/tmp/cp465_a.dat", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	if (dfd >= 0) {
		int sync_ok = (xsys_write(dfd, "FSGETPATHEXT_FDATASYNC465_OK!!!!", 32u) == 32 &&
		               xsys_fdatasync465(dfd) == 0 &&
		               xsys_fdatasync465(-1) == -9 /* -EBADF */);
		xsys_close(dfd);
		struct stat64_32_465 st;
		x_zero(&g_sfs465, sizeof(g_sfs465)); x_zero(&st, sizeof(st));
		if (sync_ok &&
		    xsys_statfs64_449("/tmp", &g_sfs465) == 0 &&
		    xsys_fstatat64_446(-2, "/tmp/cp465_a.dat", &st, 0) == 0 && st.st_ino != 0ull &&
		    xsys_rename451("/tmp/cp465_a.dat", "/tmp/cp465_b.dat") == 0) {
			char rpath[128];
			x_zero(rpath, sizeof(rpath));
			int plen = xsys_fsgetpath_ext465(rpath, sizeof(rpath), g_sfs465.f_fsid, st.st_ino, 0u);
			int bad_rc = xsys_fsgetpath_ext465(rpath, sizeof(rpath), g_sfs465.f_fsid, 0x7fffffffdeadbeefull, 0u);
			if (plen > 0 && x_memeq(rpath, "/tmp/cp465_b.dat", 16u) && rpath[16] == 0 && bad_rc < 0) {
				bsd_mask |= 0x01u;
			}
		}
	}
	(void)xsys_unlinkat446(-2, "/tmp/cp465_a.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/cp465_b.dat", 0);

	uint64_t avail_mem = xsys_memstat_avail465();
	if (avail_mem > (32ull * 1024ull * 1024ull) && avail_mem <= (2048ull * 1024ull * 1024ull)) {
		bsd_mask |= 0x02u;
	}

	uint32_t reclaimed = 0xffffffffu;
	if (xsys_vm_pressure_monitor465(0 /* non-blocking poll */, 1u, &reclaimed) >= 0 && reclaimed != 0xffffffffu) {
		bsd_mask |= 0x04u;
	}

	if (xsys_process_policy465(99 /* invalid scope */, 1, 8, 0, (void *)0, self_pid, 0ull) == -22 /* -EINVAL */ &&
	    xsys_process_policy465(1 /* SCOPE_PROCESS */, 1 /* ACTION_APPLY */, 8 /* PROC_POLICY_NO_SMT */, 0, (void *)0, self_pid, 0ull) == 0 &&
	    xsys_process_policy465(1 /* SCOPE_PROCESS */, 1 /* ACTION_APPLY */, 9 /* PROC_POLICY_TECS */, 0, (void *)0, self_pid, 0ull) == 0) {
		bsd_mask |= 0x08u;
	}

	(void)xsys_unlinkat446(-2, "/tmp/ulw2_465.shm", 0);
	int ufd = xsys_open("/tmp/ulw2_465.shm", 0x0602u, 0644u);
	if (ufd >= 0) {
		uint8_t zpg[256];
		x_zero(zpg, sizeof(zpg));
		int wok = 1;
		for (uint32_t k = 0u; k < 16u; k++) {
			if (xsys_write(ufd, zpg, 256u) != 256) wok = 0;
		}
		uint32_t uva = wok ? xsys_mmap_shared_rw(ufd, 4096u) : 0xffffffffu;
		xsys_close(ufd);
		if (uva != 0xffffffffu && uva >= 0x4000u) {
			volatile uint32_t *ulw = (volatile uint32_t *)uva;
			ulw[0] = 0x46501111u;
			ulw[1] = 0u;
			/* 1) Mismatched expected value returns 0 immediately; 2) 2ms 64-bit ns timeout returns -60 (-ETIMEDOUT) */
			int rc_mis = xsys_ulock_wait2_465(3u /* UL_COMPARE_AND_WAIT_SHARED */, (void *)&ulw[0], 0x46509999ull, 50000000ull, 0ull);
			int rc_to  = xsys_ulock_wait2_465(3u /* UL_COMPARE_AND_WAIT_SHARED */, (void *)&ulw[0], 0x46501111ull, 2000000ull /* 2 ms */, 0ull);
			if (rc_mis == 0 && rc_to == -60 /* -ETIMEDOUT */) {
				int32_t is_ch = 0;
				int cpid = xsys_fork_pair453(&is_ch);
				if (is_ch) {
					for (uint32_t sp = 0u; sp < 40000u; sp++) {
						xsys_swtch_pri();
						if (ulw[1] == 1u && sp > 64u) {
							ulw[0] = 0x46502222u;
							__asm__ volatile("dmb ish" ::: "memory");
							(void)xsys_ulock_wake465(0x00000103u /* SHARED | ULF_WAKE_ALL */, (void *)&ulw[0], 0ull);
							if (ulw[1] == 2u) break;
						}
					}
					xsys_exit453(0x57);
				} else if (cpid > 0) {
					ulw[1] = 1u;
					__asm__ volatile("dmb ish" ::: "memory");
					int rc_wk = -1;
					while (ulw[0] == 0x46501111u) {
						rc_wk = xsys_ulock_wait2_465(3u, (void *)&ulw[0], 0x46501111ull, 1500000000ull /* 1.5s */, 0ull);
						if (rc_wk != 0 && ulw[0] == 0x46501111u) break;
					}
					ulw[1] = 2u;
					__asm__ volatile("dmb ish" ::: "memory");
					int cst = 0;
					(void)xsys_wait4_453(cpid, &cst, 0);
					if (rc_wk == 0 && ulw[0] == 0x46502222u && ((cst >> 8) & 0xff) == 0x57) {
						bsd_mask |= 0x10u;
					}
				}
			}
			(void)xsys_munmap(uva, 4096u);
		}
	}
	(void)xsys_unlinkat446(-2, "/tmp/ulw2_465.shm", 0);
	if (bsd_mask != 0x1fu) return (int)(0xe0u | bsd_mask);

	/* === 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Solar Amber-Gold Band 284..306 (0xfd20) + XPC1 "CP465" === */
	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0xd8;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0xd8;
	g_plug_fn = pfn;
	g_plug_xor = 0u;
	g_done_mask = 0u;

	if (xsys_dispatch_wq_init() != 0) return 0xd8;
	uint32_t prev_wq = xsys_wq_done_count();
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker465, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(284u, 306u, 0xfd20u /* Solar Amber-Gold */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4650beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1;
		uint16_t sp_pad2;
		uint8_t sp_disp, sp_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} rpc_rx;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rpc_tx;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t tr[64];
	} ack_rx;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4651;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4652 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0xdb;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "CLKPSET_465", 11u)) {
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xdc;
	struct cf_kv465 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "avail_mb";  kvs[0].vtype = 1u; kvs[0].u64_val = (avail_mem >> 20);
	kvs[1].key = "clk_smp";   kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)((clk_mask << 8) | smp_mask);
	kvs[2].key = "status";    kvs[2].vtype = 2u; kvs[2].ptr_val = "CP465"; kvs[2].ptr_len = 5u;
	kvs[3].key = "trap_bsd";  kvs[3].vtype = 1u; kvs[3].u64_val = (uint64_t)((trap_mask << 8) | bsd_mask);
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4653;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = rep_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u /* VIRTUAL_COPY */;
	rpc_tx.ool_type = 1u /* OOL_DESCRIPTOR */;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)bp_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 4000u) != 0 || ack_rx.id != 0x4654) return 0xdd;

	(void)xsys_mach_port_dealloc(tk, gport);
	(void)xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4650beefu, 0u);
	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x8e;
}
