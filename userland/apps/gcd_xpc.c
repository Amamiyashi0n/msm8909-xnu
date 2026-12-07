typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;

struct xdl_info32 {
	const char *dli_fname;
	uint32_t    dli_fbase;
	const char *dli_sname;
	uint32_t    dli_saddr;
};

struct proc_workqueueinfo32 {
	uint32_t pwq_nthreads;
	uint32_t pwq_runthreads;
	uint32_t pwq_blockedthreads;
	uint32_t pwq_state;
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dladdr(uint32_t addr, void *info);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz);
extern int xsys_proc_setthreadname(const char *name);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_fileport_makefd(uint32_t port);
extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_wq_stats(uint32_t *out_upcalls, uint32_t *out_reuses, uint32_t *out_kport);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_srv_ctor = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_arg_a = 0u;
static volatile uint32_t g_arg_b = 0u;
static volatile uint32_t g_wq_xor = 0u;
static volatile uint32_t g_vnode_hash = 0u;
static volatile uint32_t g_wq_lock_app = 0u;

__attribute__((constructor))
static void srv434_ctor(void) {
	g_srv_ctor = xsys_step_order(2u);
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static inline void app_xor_u32(volatile uint32_t *dst, uint32_t v) {
	uint32_t cur, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"eor %0, %0, %3\n\t"
		"strex %1, %0, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(cur), "=&r"(st)
		: "r"(dst), "r"(v)
		: "memory", "cc"
	);
}

static __attribute__((noinline)) uint32_t call_plug2(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

__attribute__((used, noinline))
static void wq_vnode_reader(uint32_t fd_u32) {
	char buf[32];
	x_zero(buf, sizeof(buf));
	int nr = xsys_read((int)fd_u32, buf, 22u);
	xsys_close((int)fd_u32);
	if (nr == 22 && buf[0] == 'G' && buf[6] == '4' && buf[10] == 'G' && buf[18] == 'O') {
		uint32_t h = 0x811c9dc5u;
		for (int i = 0; i < 22; i++) {
			h ^= (uint8_t)buf[i];
			h *= 0x01000193u;
		}
		g_vnode_hash = h;
		__asm__ volatile("dmb ish" ::: "memory");
	}
}

__attribute__((used, noinline))
static void wq_plug_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (fn != 0u) {
		uint32_t r = call_plug2(fn, g_arg_a + slot, g_arg_b ^ (slot << 4));
		app_xor_u32(&g_wq_xor, r);
	}
}

int main(int argc, char **argv) {
	(void)g_wq_lock_app;
	if (g_srv_ctor != 3u || xsys_step_order(3u) != 4u) return 0xd1;
	if (argc != 2 || !x_streq(argv[1], "--gcd-434")) return 0xd2;
	if (xsys_proc_setthreadname("gcd.xpc.434") != 0) return 0xd3;

	/* 1. Initialize Grand Central Dispatch (libdispatch) kernel workqueue! */
	if (xsys_dispatch_wq_init() != 0) return 0xd4;

	/* 2. Hot-load /tmp/libplug433.dylib (3 -> 4 images) */
	if (xsys_dyld_image_count() != 3u) return 0xd5;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd6;
	uint32_t plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (plug_fn == 0u) return 0xd7;
	g_plug_fn = plug_fn;

	/* 3. Construct strict guarded service port (0x31) & register 0x4341 on bootstrap */
	uint32_t tk = xsys_task_self();
	int self_pid = xsys_getpid();
	uint32_t gport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4340cafeu, 0u, &gport) != 0 || gport == 0u) return 0xd8;

	uint32_t bs = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xd9;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t pname, pad1; uint16_t pad2; uint8_t disp, type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t fport, pad1; uint16_t pad2; uint8_t disp, type;
		uint32_t magic, arg_a, arg_b;
		uint8_t tr[16];
	} rx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t magic, wq_xor, vnode_hash, nthreads, upcalls, nimgs_after;
	} tx;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs;
	reg_msg.id = 0x4341;
	reg_msg.desc_cnt = 1u;
	reg_msg.pname = gport;
	reg_msg.disp = 20u; /* MAKE_SEND */
	reg_msg.type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;
	xsys_mach_port_dealloc(tk, bs);

	/* 4. Receive XPC4 RPC (0x4342) carrying transferred IKOT_FILEPORT! */
	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x102u, 0u, sizeof(rx), gport, 2500u) != 0) return 0xdb;
	if (rx.id != 0x4342 || (rx.bits & 0x80000000u) == 0u || rx.magic != 0x58504334u || rx.fport == 0u) return 0xdc;

	int vfd = xsys_fileport_makefd(rx.fport);
	xsys_mach_port_dealloc(tk, rx.fport);
	if (vfd < 0) return 0xdd;

	g_arg_a = rx.arg_a;
	g_arg_b = rx.arg_b;
	__asm__ volatile("dmb ish" ::: "memory");

	/* 5. Dispatch 4 asynchronous work items onto the XNU kernel workqueue! */
	if (xsys_dispatch_async_f((uint32_t)&wq_vnode_reader, (uint32_t)vfd, 0u) != 0) return 0xde;
	if (xsys_dispatch_async_f((uint32_t)&wq_plug_worker, 1u, 0u) != 0) return 0xdf;
	if (xsys_dispatch_async_f((uint32_t)&wq_plug_worker, 2u, 1u) != 0) return 0xe0;
	if (xsys_dispatch_async_f((uint32_t)&wq_plug_worker, 3u, 1u) != 0) return 0xe1;

	for (uint32_t spin = 0u; spin < 400000u && xsys_wq_done_count() < 4u; spin++) {
		xsys_swtch_pri();
	}
	if (xsys_wq_done_count() != 4u || g_vnode_hash == 0u || g_wq_xor == 0u) return 0xe2;

	struct proc_workqueueinfo32 pwq;
	int pwq_rc = -1;
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		x_zero(&pwq, sizeof(pwq));
		pwq_rc = xsys_proc_info(2 /* PIDINFO */, self_pid, 12u /* WORKQUEUEINFO */, 0u, 0u, &pwq, sizeof(pwq));
		if (pwq_rc == (int)sizeof(pwq)) break;
		xsys_swtch_pri();
	}
	if (pwq_rc != (int)sizeof(pwq)) return 0xe3;
	uint32_t upcalls = 0u, reuses = 0u, kport = 0u;
	xsys_wq_stats(&upcalls, &reuses, &kport);
	if (pwq.pwq_nthreads < 1u || upcalls < 1u || kport == 0u) return 0xe4;

	/* 6. Unload /tmp/libplug433.dylib at runtime via dlclose() (4 -> 3 images)! */
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe5;
	struct xdl_info32 dli;
	x_zero(&dli, sizeof(dli));
	if (xsys_dladdr(plug_fn, &dli) != 0) return 0xe6;

	/* 7. Reply XPC4 result (0x4343), wait for supervisor 3-image verification ack (0x4344), destroy guarded port & render band! */
	x_zero(&tx, sizeof(tx));
	tx.bits = 18u; /* MOVE_SEND_ONCE */
	tx.size = sizeof(tx);
	tx.remote = rx.remote;
	tx.id = 0x4343;
	tx.magic = 0x58504334u;
	tx.wq_xor = g_wq_xor;
	tx.vnode_hash = g_vnode_hash;
	tx.nthreads = pwq.pwq_nthreads;
	tx.upcalls = upcalls;
	tx.nimgs_after = xsys_dyld_image_count();
	if (xsys_mach_msg(&tx, 1u, sizeof(tx), 0u, 0u, 0u) != 0) return 0xe7;

	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x102u, 0u, sizeof(rx), gport, 2500u) != 0 || rx.id != 0x4344) return 0xe8;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4340cafeu, 0u) != 0) return 0xe9;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(276u, 300u, 0xf81fu, &fb_hash) != 0 || fb_hash == 0u) return 0xea;

	return 0x6e;
}
