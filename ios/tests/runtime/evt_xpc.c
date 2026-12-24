typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

struct kevent64_u {
	uint64_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t  data;
	uint64_t udata;
	uint64_t ext[2];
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
extern int xsys_getentropy(void *buf, uint32_t len);
extern int xsys_kqueue(void);
extern int xsys_kevent64(int kq, const void *chg, int nchg, void *ev, int nev, uint32_t flags, const void *timeout);
extern int xsys_port_alloc_pset(uint32_t task, uint32_t *out_pset);
extern int xsys_port_move_member(uint32_t task, uint32_t member, uint32_t after);
extern int xsys_shm_open(const char *name, uint32_t flags, uint32_t mode);
extern uint32_t xsys_mmap_shared_rw(int fd, uint32_t len);
extern int xsys_munmap(uint32_t va, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_voucher_extract_userdata(uint32_t vport, void *out_data, uint32_t *inout_len);
extern void xsys_unfair_lock_lock(volatile uint32_t *lock, uint32_t owner_port, volatile uint32_t *wait_stat);
extern void xsys_unfair_lock_unlock(volatile uint32_t *lock, volatile uint32_t *wake_stat);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor435 = 0u;
static volatile uint32_t g_unfair_lock __attribute__((aligned(4))) = 0u;
static volatile uint32_t g_ul_waits = 0u;
static volatile uint32_t g_ul_wakes = 0u;
static volatile uint32_t g_entering = 0u;
static volatile uint32_t g_protected_acc = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile int g_kq_fd = -1;

__attribute__((constructor))
static void evt435_ctor(void) {
	g_ctor435 = xsys_step_order(2u);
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

static inline void atomic_inc32(volatile uint32_t *p) {
	uint32_t v, st;
	__asm__ volatile("1:\n\tldrex %0, [%2]\n\tadd %0, %0, #1\n\tstrex %1, %0, [%2]\n\tcmp %1, #0\n\tbne 1b\n\tdmb ish" : "=&r"(v), "=&r"(st) : "r"(p) : "memory", "cc");
}

static __attribute__((noinline)) uint32_t call_plug2(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

__attribute__((used, noinline))
static void wq_unfair_user_worker(uint32_t slot) {
	uint32_t tk = xsys_task_self();
	uint32_t thp = xsys_thread_self();
	atomic_inc32(&g_entering);
	xsys_unfair_lock_lock(&g_unfair_lock, thp, &g_ul_waits);
	uint32_t fn = g_plug_fn;
	uint32_t val = fn ? call_plug2(fn, 0x4350u + slot, 0x9900u ^ (slot << 4)) : 0u;
	g_protected_acc = g_protected_acc + 1u;
	g_plug_xor = g_plug_xor ^ val;
	xsys_unfair_lock_unlock(&g_unfair_lock, &g_ul_wakes);
	xsys_mach_port_dealloc(tk, thp);

	struct kevent64_u uev;
	x_zero(&uev, sizeof(uev));
	uev.ident = 0x4350ull;
	uev.filter = -10; /* EVFILT_USER */
	uev.flags = 0u;
	uev.fflags = 0x81000000u | (1u << slot); /* NOTE_FFOR | NOTE_TRIGGER | bit */
	(void)xsys_kevent64(g_kq_fd, &uev, 1, (void *)0, 0, 1u /* KEVENT_FLAG_IMMEDIATE */, (void *)0);
}

int main(int argc, char **argv) {
	if (g_ctor435 != 3u || xsys_step_order(3u) != 4u) return 0xd1;
	if (argc != 2 || !x_streq(argv[1], "--evt-435")) return 0xd2;
	if (xsys_proc_setthreadname("evt.xpc.435") != 0) return 0xd3;
	uint32_t ent[4] = { 0u, 0u, 0u, 0u };
	if (xsys_getentropy(ent, sizeof(ent)) != 0 || (ent[0] | ent[1] | ent[2] | ent[3]) == 0u) return 0xd3;

	if (xsys_dispatch_wq_init() != 0) return 0xd4;

	if (xsys_dyld_image_count() != 3u) return 0xd5;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd6;
	uint32_t pfn = xsys_dlsym(h, "plug_xpc_eval");
	if (pfn == 0u) return 0xd7;
	g_plug_fn = pfn;

	/* Attach to Darwin notifyd shared-memory table /noti435 */
	int shfd = xsys_shm_open("/noti435", 2u /* O_RDWR */, 0u);
	if (shfd < 0) return 0xd8;
	uint32_t shva = xsys_mmap_shared_rw(shfd, 4096u);
	xsys_close(shfd);
	if (shva < 0x4000u || shva >= 0xf0000000u) return 0xd8;
	volatile uint32_t *nshm = (volatile uint32_t *)shva;
	if (nshm[0] != 0x4e4f5435u) return 0xd8;

	/* Guarded service port + Mach portset + kevent64 dispatch_source_t registration */
	uint32_t tk = xsys_task_self();
	int self_pid = xsys_getpid();
	uint32_t gport = 0u, pset = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4350beefu, 0u, &gport) != 0 || gport == 0u) return 0xd9;
	if (xsys_port_alloc_pset(tk, &pset) != 0 || pset == 0u) return 0xd9;
	if (xsys_port_move_member(tk, gport, pset) != 0) return 0xd9;

	int kq = xsys_kqueue();
	if (kq < 0) return 0xda;
	g_kq_fd = kq;
	struct kevent64_u chg[3];
	x_zero(chg, sizeof(chg));
	chg[0].ident = 0x4350ull; chg[0].filter = -10; chg[0].flags = 0x0025u; /* EVFILT_USER: ADD|ENABLE|CLEAR */
	chg[1].ident = 0x4351ull; chg[1].filter = -7;  chg[1].flags = 0x0015u; chg[1].fflags = 0x0004u; chg[1].data = 5000000ll; /* EVFILT_TIMER: 5ms */
	chg[2].ident = (uint64_t)pset; chg[2].filter = -8; chg[2].flags = 0x0015u; /* EVFILT_MACHPORT: ADD|ENABLE|ONESHOT */
	if (xsys_kevent64(kq, chg, 3, (void *)0, 0, 1u, (void *)0) < 0) return 0xda;

	/* Register service port on TASK_BOOTSTRAP_PORT (0x4351) */
	uint32_t bs = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xdb;
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t pname, pad1; uint16_t pad2; uint8_t disp, type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t magic, sup_pid, token_slot;
		uint8_t tr_buf[64];
	} rx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t magic, ul_waits, ul_wakes, acc, plug_xor, user_ff, audit_pid, vch_ok;
	} tx;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs;
	reg_msg.id = 0x4351;
	reg_msg.desc_cnt = 1u;
	reg_msg.pname = gport;
	reg_msg.disp = 20u; /* MAKE_SEND */
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xdb;
	xsys_mach_port_dealloc(tk, bs);

	/* Hold os_unfair_lock on main thread while spawning 4 GCD workers across 4 Cortex-A7 cores to force TURNSTILE_ULOCK contention! */
	uint32_t main_thp = xsys_thread_self();
	xsys_unfair_lock_lock(&g_unfair_lock, main_thp, &g_ul_waits);
	if (xsys_dispatch_async_f((uint32_t)&wq_unfair_user_worker, 0u, 0u) != 0) return 0xdc;
	if (xsys_dispatch_async_f((uint32_t)&wq_unfair_user_worker, 1u, 0u) != 0) return 0xdc;
	if (xsys_dispatch_async_f((uint32_t)&wq_unfair_user_worker, 2u, 1u) != 0) return 0xdc;
	if (xsys_dispatch_async_f((uint32_t)&wq_unfair_user_worker, 3u, 1u) != 0) return 0xdc;
	for (uint32_t sp = 0u; sp < 4000u && g_ul_waits == 0u; sp++) {
		for (volatile uint32_t y = 0u; y < 400u; y++) __asm__ volatile("nop");
		xsys_swtch_pri();
	}
	xsys_unfair_lock_unlock(&g_unfair_lock, &g_ul_wakes);
	xsys_mach_port_dealloc(tk, main_thp);

	for (uint32_t sp = 0u; sp < 8000u && xsys_wq_done_count() < 4u; sp++) {
		for (volatile uint32_t y = 0u; y < 400u; y++) __asm__ volatile("nop");
		xsys_swtch_pri();
	}
	if (xsys_wq_done_count() != 4u || g_protected_acc != 4u || g_ul_waits < 1u || g_ul_wakes < 1u) return 0xdf;

	/* Multiplex EVFILT_USER (DATA_OR == 0x0f), EVFILT_TIMER, and EVFILT_MACHPORT via kevent64 (369) */
	uint32_t user_ff = 0u, got_tmr = 0u, got_mach = 0u;
	uint32_t ts[2] = { 0u, 100000000u }; /* 100ms */
	for (uint32_t r = 0u; r < 30u && ((user_ff & 0x0fu) != 0x0fu || !got_tmr || !got_mach); r++) {
		struct kevent64_u evs[4];
		x_zero(evs, sizeof(evs));
		int n = xsys_kevent64(kq, (void *)0, 0, evs, 4, 0u, ts);
		for (int i = 0; i < n; i++) {
			if (evs[i].filter == -10 && evs[i].ident == 0x4350ull) user_ff |= (evs[i].fflags & 0xffu);
			if (evs[i].filter == -7  && evs[i].ident == 0x4351ull) got_tmr = 1u;
			if (evs[i].filter == -8  && evs[i].ident == (uint64_t)pset) got_mach = 1u;
		}
	}
	if ((user_ff & 0x0fu) != 0x0fu || !got_tmr || !got_mach) return 0xe1;

	/* Receive XPC5 notification (0x4352) with MACH_RCV_TRAILER_AUDIT (0x03000102u) & attached IKOT_VOUCHER! */
	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x03000902u /* RCV_MSG|RCV_TIMEOUT|RCV_VOUCHER(0x800)|TRAILER_AUDIT */, 0u, sizeof(rx), gport, 2500u) != 0) return 0xe2;
	if (rx.id != 0x4352 || rx.magic != 0x58504335u || rx.voucher == 0u) return 0xe3;

	const uint32_t *tr = (const uint32_t *)((const uint8_t *)&rx + rx.size);
	/* mach_msg_audit_trailer_t: tr[0]=type(0), tr[1]=size(52), tr[2]=seqno, tr[3..4]=sec_token, tr[5..12]=audit_token (tr[6]=euid, tr[10]=pid, tr[12]=pidver) */
	if (tr[0] != 0u || tr[1] < 52u || tr[6] != 0u || tr[10] != rx.sup_pid || tr[12] == 0u) return 0xe4;

	char vbuf[24];
	x_zero(vbuf, sizeof(vbuf));
	uint32_t vlen = 20u;
	if (xsys_voucher_extract_userdata(rx.voucher, vbuf, &vlen) != 0 || vlen != 16u || !x_streq(vbuf, "VCH435:ACT_9901")) return 0xe5;
	xsys_mach_port_dealloc(tk, rx.voucher);

	/* Verify Darwin notifyd shared-memory generation & 64-bit state published by supervisor */
	__asm__ volatile("dmb ish" ::: "memory");
	if (nshm[1] != 7u || nshm[2] != 0x12345678u || nshm[3] != 0x4350deadu) return 0xe6;
	nshm[4] = 0x4e4f544bu; /* "NOTK" ack */
	__asm__ volatile("dmb ish" ::: "memory");
	xsys_munmap(shva, 4096u);
	xsys_close(kq);

	/* Unload /tmp/libplug433.dylib via dlclose() (4 -> 3) */
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe7;

	x_zero(&tx, sizeof(tx));
	tx.bits = 18u; /* MOVE_SEND_ONCE */
	tx.size = sizeof(tx);
	tx.remote = rx.remote;
	tx.id = 0x4353;
	tx.magic = 0x58504335u;
	tx.ul_waits = g_ul_waits;
	tx.ul_wakes = g_ul_wakes;
	tx.acc = g_protected_acc;
	tx.plug_xor = g_plug_xor;
	tx.user_ff = user_ff;
	tx.audit_pid = tr[10];
	tx.vch_ok = 1u;
	if (xsys_mach_msg(&tx, 1u, sizeof(tx), 0u, 0u, 0u) != 0) return 0xe8;

	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x102u, 0u, sizeof(rx), gport, 2500u) != 0 || rx.id != 0x4354) return 0xe9;

	(void)xsys_port_move_member(tk, gport, 0u);
	xsys_mach_port_dealloc(tk, pset);
	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4350beefu, 0u) != 0) return 0xea;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(250u, 274u, 0xffe0u, &fb_hash) != 0 || fb_hash == 0u) return 0xeb;
	return 0x6f;
}
