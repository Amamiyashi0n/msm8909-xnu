/*
 * Milestone #460: userland/apps/psem_msf.c (/tmp/psem_msf460, armv7k MH_PIE, 0 blx, exit 0x89)
 * 1. Smooth 261-Page (1,069,056 B) Built-In mockfs Validation & Cross-Process POSIX Named Semaphores
 *    (SYS_sem_open=268, SYS_sem_close=269, SYS_sem_unlink=270, SYS_sem_wait=271, SYS_sem_trywait=272,
 *     SYS_sem_post=273, SYS_sem_wait_nocancel=420; fork child EXIT:00000050 by-name open & handshake)
 * 2. Mach thread_act Live Execution Control, Safe In-Flight Trap Abort & Thread Exception-Port Swap
 *    (MIG 3605 thread_suspend, 3606 thread_resume, 3608 thread_abort_safely -> MACH_RCV_INTERRUPTED,
 *     3612 THREAD_BASIC_INFO=3, 3613..3615 thread_set/get/swap_exception_ports) +
 *    Targeted Thread Semaphore Wakeup (-35 semaphore_signal_thread_trap) & 4-Arg Timedwait-Signal (-39)
 * 3. Dual-Stack RFC 3678 Advanced Full-State Multicast Source-Filter Vector Engine
 *    (IP_MSFILTER=74 & IPV6_MSFILTER=74 148B __msfilterreq32 MCAST_EXCLUDE <-> MCAST_INCLUDE multi-source vectors)
 *    + RFC 2465 / RFC 2466 Per-Interface IPv6 & ICMPv6 Kernel Telemetry (SIOCGIFNETMASK/AFLAG/ALIFETIME/STAT_IN6/STAT_ICMP6)
 * 4. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Spring Mint-Cyan Band 204..226 (0x07f9) + XPC1 CoW OOL bplist00 ("PM460")
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv460 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};

struct sockaddr_in460 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct sockaddr_in6_460 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct in6_ifreq460 {
	char ifr_name[16];
	union {
		struct sockaddr_in6_460 ifru_addr;
		int32_t ifru_flags6;
		uint32_t ifru_lifetime[4];
		uint64_t ifru_u64[34];
		uint8_t ifru_raw[272];
	} u;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct group_req460 {
	uint32_t gr_interface;
	uint8_t  gr_group[128];
};

struct msfilterreq32_460 {
	uint32_t msfr_ifindex;
	uint32_t msfr_fmode;
	uint32_t msfr_nsrcs;
	uint32_t msfr_align;
	uint8_t  msfr_group[128];
	uint32_t msfr_srcs;
};

struct mig_hdr460 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc460 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern uint32_t xsys_reply_port441(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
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

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);

extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern int xsys_unlink453(const char *path);
extern void xsys_exit453(int code);

extern int xsys_sem_signal459(uint32_t sem);
extern int xsys_sem_wait459(uint32_t sem);
extern int xsys_sem_timedwait459(uint32_t wait_sem, uint32_t sec, uint32_t nsec);

extern int xsys_psem_open460(const char *name, int oflag, int mode, int value);
extern int xsys_psem_close460(int sem);
extern int xsys_psem_unlink460(const char *name);
extern int xsys_psem_wait460(int sem);
extern int xsys_psem_trywait460(int sem);
extern int xsys_psem_post460(int sem);
extern int xsys_psem_wait_nocancel460(int sem);
extern int xsys_sem_signal_thread460(uint32_t sem, uint32_t thr);
extern int xsys_sem_timedwait_signal460(uint32_t wait_sem, uint32_t sig_sem, uint32_t sec, uint32_t nsec);

static volatile uint32_t g_ctor460 = 0u;
__attribute__((constructor, used))
static void psem460_ctor(void) {
	g_ctor460 = xsys_step_order(2u);
}

void *memset(void *dst, int c, unsigned long n) {
	uint8_t *p = (uint8_t *)dst;
	for (unsigned long i = 0; i < n; i++) p[i] = (uint8_t)c;
	return dst;
}

void *memcpy(void *dst, const void *src, unsigned long n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (unsigned long i = 0; i < n; i++) d[i] = s[i];
	return dst;
}

static void x_zero(void *p, uint32_t n) { memset(p, 0, n); }

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a;
	const uint8_t *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) {
		if (pa[i] != pb[i]) return 0;
	}
	return 1;
}

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	if (cap == 0u) return;
	uint32_t i = 0u;
	while (src[i] && i + 1u < cap) { dst[i] = src[i]; i++; }
	dst[i] = '\0';
}

static uint16_t bswap16_460(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static uint32_t bswap32_460(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static volatile uint32_t g_sem_targ = 0u;
static volatile uint32_t g_sem_rdy = 0u;
static volatile uint32_t g_sem_go = 0u;
static volatile uint32_t g_wthr[2] = { 0u, 0u };
static volatile uint32_t g_targ_ready = 0u;
static volatile uint32_t g_targ_woke = 0u;

static volatile uint32_t g_abrt_thr = 0u;
static volatile uint32_t g_abrt_port = 0u;
static volatile uint32_t g_hold_phase = 0u;
static volatile uint32_t g_spin_ticks = 0u;
static volatile uint32_t g_in_rcv = 0u;
static volatile uint32_t g_abrt_rc = 0u;
static volatile uint32_t g_abrt_done = 0u;

static void atomic_or460(volatile uint32_t *ptr, uint32_t bits) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(ptr) : "memory");
		next = old | bits;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(ptr), "r"(next) : "memory");
	} while (st != 0u);
}

static void atomic_inc460(volatile uint32_t *ptr) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(ptr) : "memory");
		next = old + 1u;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(ptr), "r"(next) : "memory");
	} while (st != 0u);
}

__attribute__((noinline))
static uint32_t call_plug_u32x2_460(uint32_t fn_addr, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r3 __asm__("r3") = fn_addr;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"mov pc, r3\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r3)
		:
		: "r2", "r12", "lr", "memory", "cc"
	);
	return r0;
}

static int mig_rpc460(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rport, int32_t exp_id) {
	struct mig_hdr460 *rh = (struct mig_hdr460 *)rep;
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rport, 3000u) != 0) return -2;
	if (rh->id != exp_id) return -3;
	return 0;
}

static int mig_thr_simple460(uint32_t thr, uint32_t rport, int32_t msgid) {
	#pragma pack(push, 4)
	struct mig_hdr460 req;
	struct { struct mig_hdr460 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 24u;
	req.remote = thr;
	req.local = rport;
	req.id = msgid;
	if (mig_rpc460(&req, 24u, &rep, sizeof(rep), rport, msgid + 100) != 0) return -1;
	return rep.rc;
}

static int mig_thr_basic_info460(uint32_t thr, uint32_t rport, uint32_t *out_run_state, uint32_t *out_susp_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr460 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } req;
	struct { struct mig_hdr460 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint32_t w[12]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8);
	req.h.size = 40u;
	req.h.remote = thr;
	req.h.local = rport;
	req.h.id = 3612; /* thread_info */
	req.ndr[1] = 1u;
	req.flavor = 3; /* THREAD_BASIC_INFO */
	req.cnt = 10u;
	if (mig_rpc460(&req, 40u, &rep, sizeof(rep), rport, 3712) != 0 || rep.rc != 0 || rep.cnt < 10u) return -1;
	if (out_run_state) *out_run_state = rep.w[6];
	if (out_susp_cnt)  *out_susp_cnt  = rep.w[8];
	return 0;
}

static int mig_set_exc_ports460(uint32_t target, uint32_t rport, int32_t msgid, uint32_t mask, uint32_t new_port, uint32_t behavior, uint32_t flavor) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr460 h;
		uint32_t body_cnt;
		struct mig_port_desc460 p;
		uint32_t ndr[2];
		uint32_t mask, behavior, flavor;
	} req;
	struct { struct mig_hdr460 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8);
	req.h.size = 60u;
	req.h.remote = target;
	req.h.local = rport;
	req.h.id = msgid;
	req.body_cnt = 1u;
	req.p.name = new_port;
	req.p.disp = (new_port != 0u) ? 20u : 19u;
	req.p.type = 0u;
	req.ndr[1] = 1u;
	req.mask = mask;
	req.behavior = behavior;
	req.flavor = flavor;
	if (mig_rpc460(&req, 60u, &rep, sizeof(rep), rport, msgid + 100) != 0) return -1;
	return rep.rc;
}

static int write_tok460(uint32_t val) {
	int fd = xsys_open("/tmp/psem460.tok", 0x0601u /* O_WRONLY|O_CREAT|O_TRUNC */, 0644u);
	if (fd < 0) return -1;
	int n = xsys_write(fd, &val, 4u);
	xsys_close(fd);
	return (n == 4) ? 0 : -1;
}

static int read_tok460(uint32_t *out_val) {
	int fd = xsys_open("/tmp/psem460.tok", 0u /* O_RDONLY */, 0u);
	if (fd < 0) return -1;
	uint32_t v = 0u;
	int n = xsys_read(fd, &v, 4u);
	xsys_close(fd);
	if (n != 4) return -1;
	*out_val = v;
	return 0;
}

static void wq_multirole460(uint32_t slot) {
	if (slot < 4u) {
		uint32_t fn = g_plug_fn;
		if (!fn) return;
		uint32_t a = 0x4600u + slot;
		uint32_t b = 0xd460u ^ (slot << 4);
		uint32_t v = call_plug_u32x2_460(fn, a, b);
		uint32_t old, next, st;
		do {
			__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
			next = old ^ v;
			__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
		} while (st != 0u);
		atomic_or460(&g_done_mask, (1u << slot));
		return;
	}
	if (slot == 210u || slot == 211u) {
		uint32_t idx = slot - 210u;
		g_wthr[idx] = xsys_thread_self();
		__asm__ volatile("dmb ish" ::: "memory");
		atomic_inc460(&g_targ_ready);
		if (xsys_sem_wait459(g_sem_targ) == 0) {
			atomic_or460(&g_targ_woke, (1u << idx));
		}
		return;
	}
	if (slot == 220u) {
		g_abrt_thr = xsys_thread_self();
		__asm__ volatile("dmb ish" ::: "memory");
		(void)xsys_sem_signal459(g_sem_rdy);
		while (g_hold_phase == 0u) {
			atomic_inc460(&g_spin_ticks);
			xsys_swtch_pri();
		}
		struct { struct mig_hdr460 h; uint8_t pad[64]; } dummy_rx;
		x_zero(&dummy_rx, sizeof(dummy_rx));
		g_in_rcv = 1u;
		__asm__ volatile("dmb ish" ::: "memory");
		int rc = xsys_mach_msg(&dummy_rx, 0x102u /* RCV|TIMEOUT */, 0u, sizeof(dummy_rx), g_abrt_port, 30000u);
		g_abrt_rc = (uint32_t)rc;
		__asm__ volatile("dmb ish" ::: "memory");
		if (xsys_sem_timedwait_signal460(g_sem_go, g_sem_rdy, 3u, 0u) == 0) {
			g_abrt_done = 1u;
		}
		return;
	}
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if (g_ctor460 != 3u) return 0xd0;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	uint32_t self_th = xsys_thread_self();
	if (self_pid <= 2 || tk == 0u || rp == 0u || self_th == 0u) return 0xd0;

	/* === 1. Cross-Process POSIX Named Semaphores (SYS 268..273, 420; fork child EXIT:00000050) === */
	(void)xsys_psem_unlink460("/p460a");
	(void)xsys_psem_unlink460("/p460b");
	(void)xsys_unlink453("/tmp/psem460.tok");

	int psa = xsys_psem_open460("/p460a", 0x0a00 /* O_CREAT|O_EXCL */, 0600, 0);
	int psb = xsys_psem_open460("/p460b", 0x0a00 /* O_CREAT|O_EXCL */, 0600, 0);
	if (psa < 0 || psb < 0) return 0xd1;

	/* Duplicate O_CREAT|O_EXCL -> -EEXIST (-17), empty trywait -> -EAGAIN (-35), post+trywait+post+wait_nocancel */
	if (xsys_psem_open460("/p460a", 0x0a00, 0600, 0) != -17 ||
	    xsys_psem_trywait460(psa) != -35 ||
	    xsys_psem_post460(psa) != 0 ||
	    xsys_psem_trywait460(psa) != 0 ||
	    xsys_psem_trywait460(psa) != -35 ||
	    xsys_psem_post460(psa) != 0 ||
	    xsys_psem_wait_nocancel460(psa) != 0 ||
	    write_tok460(0x46001111u) != 0) {
		xsys_psem_close460(psa); xsys_psem_close460(psb);
		xsys_psem_unlink460("/p460a"); xsys_psem_unlink460("/p460b");
		return 0xd1;
	}

	int32_t is_child = 0;
	int fpid = xsys_fork_pair453(&is_child);
	if (fpid < 0) {
		xsys_psem_close460(psa); xsys_psem_close460(psb);
		xsys_psem_unlink460("/p460a"); xsys_psem_unlink460("/p460b");
		return 0xd1;
	}
	if (is_child) {
		/* Close inherited handles and open named semaphores purely by name (oflag = 0) */
		(void)xsys_psem_close460(psa);
		(void)xsys_psem_close460(psb);
		int csa = xsys_psem_open460("/p460a", 0, 0, 0);
		int csb = xsys_psem_open460("/p460b", 0, 0, 0);
		if (csa < 0 || csb < 0) xsys_exit453(0xe1);
		if (xsys_psem_wait460(csa) != 0) xsys_exit453(0xe2);
		uint32_t tv = 0u;
		if (read_tok460(&tv) != 0 || tv != 0x46002222u) xsys_exit453(0xe3);
		if (write_tok460(0x46003333u) != 0) xsys_exit453(0xe4);
		if (xsys_psem_post460(csb) != 0) xsys_exit453(0xe5);
		(void)xsys_psem_close460(csa);
		(void)xsys_psem_close460(csb);
		xsys_exit453(0x50);
	}

	uint32_t ptok = 0u;
	int fst = 0;
	int psem_ok = (write_tok460(0x46002222u) == 0 &&
	    xsys_psem_post460(psa) == 0 &&
	    xsys_psem_wait460(psb) == 0 &&
	    read_tok460(&ptok) == 0 && ptok == 0x46003333u &&
	    xsys_wait4_453(fpid, &fst, 0) == fpid && ((fst >> 8) & 0xff) == 0x50 &&
	    xsys_psem_close460(psa) == 0 && xsys_psem_close460(psb) == 0 &&
	    xsys_psem_unlink460("/p460a") == 0 && xsys_psem_unlink460("/p460b") == 0 &&
	    xsys_psem_open460("/p460a", 0, 0, 0) == -2 /* -ENOENT */);
	(void)xsys_unlink453("/tmp/psem460.tok");
	if (!psem_ok) return 0xd1;

	/* === 2. Thread Exception-Port Swap (3613..3615), Targeted Semaphore (-35/-39) & thread_abort_safely (3605/3606/3608) === */
	#pragma pack(push, 4)
	struct { struct mig_hdr460 h; uint32_t ndr[2]; uint32_t a1, a2; } mq;
	struct { struct mig_hdr460 h; uint32_t ndr[2]; int32_t rc; uint32_t v1; uint8_t tr[32]; } mp;
	struct {
		struct mig_hdr460 h;
		uint32_t body_cnt;
		struct mig_port_desc460 ports[32];
		uint32_t ndr[2];
		uint32_t cnt;
		uint32_t words[96];
		uint8_t tr[32];
	} exc_get_rep;
	struct {
		struct mig_hdr460 h;
		uint32_t body_cnt;
		struct mig_port_desc460 p;
		uint32_t ndr[2];
		uint32_t mask, behavior, flavor;
	} exc_swap_req;
	struct {
		struct mig_hdr460 h;
		uint32_t body_cnt;
		struct mig_port_desc460 sem;
		uint8_t tr[32];
	} sem_rep;
	struct {
		struct mig_hdr460 h;
		uint32_t body_cnt;
		struct mig_port_desc460 sem;
	} sem_dreq;
	#pragma pack(pop)

	uint32_t tep1 = 0u, tep2 = 0u, abrt_p = 0u;
	for (uint32_t k = 0u; k < 3u; k++) {
		x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3204;
		mq.ndr[1] = 1u; mq.a1 = 1u; /* MACH_PORT_RIGHT_RECEIVE */
		if (mig_rpc460(&mq, 36u, &mp, sizeof(mp), rp, 3304) != 0 || mp.rc != 0 || mp.v1 == 0u) return 0xd2;
		if (k == 0u) tep1 = mp.v1;
		else if (k == 1u) tep2 = mp.v1;
		else abrt_p = mp.v1;
	}

	if (mig_set_exc_ports460(self_th, rp, 3613, 0x20u, tep1, 0x80000003u, 1u) != 0) return 0xd2;
	x_zero(&mq, sizeof(mq)); x_zero(&exc_get_rep, sizeof(exc_get_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = self_th; mq.h.local = rp; mq.h.id = 3614;
	mq.ndr[1] = 1u; mq.a1 = 0x20u;
	if (mig_rpc460(&mq, 36u, &exc_get_rep, sizeof(exc_get_rep), rp, 3714) != 0 ||
	    exc_get_rep.body_cnt != 32u || exc_get_rep.cnt != 1u || exc_get_rep.ports[0].name != tep1 ||
	    exc_get_rep.words[0] != 0x20u || exc_get_rep.words[1] != 0x80000003u || exc_get_rep.words[2] != 1u) {
		return 0xd2;
	}
	for (uint32_t i = 0u; i < 32u; i++) {
		if (exc_get_rep.ports[i].name != 0u) (void)xsys_mach_port_dealloc(tk, exc_get_rep.ports[i].name);
	}

	x_zero(&exc_swap_req, sizeof(exc_swap_req)); x_zero(&exc_get_rep, sizeof(exc_get_rep));
	exc_swap_req.h.bits = 0x80000000u | 19u | (21u << 8); exc_swap_req.h.size = 60u;
	exc_swap_req.h.remote = self_th; exc_swap_req.h.local = rp; exc_swap_req.h.id = 3615;
	exc_swap_req.body_cnt = 1u; exc_swap_req.p.name = tep2; exc_swap_req.p.disp = 20u; exc_swap_req.p.type = 0u;
	exc_swap_req.ndr[1] = 1u; exc_swap_req.mask = 0x20u; exc_swap_req.behavior = 0x80000003u; exc_swap_req.flavor = 1u;
	if (mig_rpc460(&exc_swap_req, 60u, &exc_get_rep, sizeof(exc_get_rep), rp, 3715) != 0 ||
	    exc_get_rep.body_cnt != 32u || exc_get_rep.cnt != 1u || exc_get_rep.ports[0].name != tep1) {
		return 0xd2;
	}
	for (uint32_t i = 0u; i < 32u; i++) {
		if (exc_get_rep.ports[i].name != 0u) (void)xsys_mach_port_dealloc(tk, exc_get_rep.ports[i].name);
	}
	x_zero(&mq, sizeof(mq)); x_zero(&exc_get_rep, sizeof(exc_get_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = self_th; mq.h.local = rp; mq.h.id = 3614;
	mq.ndr[1] = 1u; mq.a1 = 0x20u;
	if (mig_rpc460(&mq, 36u, &exc_get_rep, sizeof(exc_get_rep), rp, 3714) != 0 ||
	    exc_get_rep.cnt != 1u || exc_get_rep.ports[0].name != tep2) {
		return 0xd2;
	}
	for (uint32_t i = 0u; i < 32u; i++) {
		if (exc_get_rep.ports[i].name != 0u) (void)xsys_mach_port_dealloc(tk, exc_get_rep.ports[i].name);
	}
	if (mig_set_exc_ports460(self_th, rp, 3613, 0x20u, 0u, 0x80000003u, 1u) != 0) return 0xd2;

	uint32_t sems[3] = { 0u, 0u, 0u };
	for (uint32_t i = 0u; i < 3u; i++) {
		x_zero(&mq, sizeof(mq)); x_zero(&sem_rep, sizeof(sem_rep));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3418;
		mq.ndr[1] = 1u; mq.a1 = 0u; mq.a2 = 0u;
		if (mig_rpc460(&mq, 40u, &sem_rep, sizeof(sem_rep), rp, 3518) != 0 || sem_rep.sem.name == 0u) return 0xd3;
		sems[i] = sem_rep.sem.name;
	}
	g_sem_targ = sems[0];
	g_sem_rdy  = sems[1];
	g_sem_go   = sems[2];
	g_abrt_port = abrt_p;

	/* 4-arg semaphore_timedwait_signal_trap (-39): times out (49) on sem_targ while atomically signaling sem_rdy */
	if (xsys_sem_timedwait_signal460(g_sem_targ, g_sem_rdy, 0u, 1000000u /* 1ms */) != 49 ||
	    xsys_sem_timedwait459(g_sem_rdy, 0u, 0u) != 0) {
		return 0xd3;
	}

	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0xd3;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0xd3;
	g_plug_fn = pfn;

	if (xsys_dispatch_wq_init() != 0) return 0xd3;
	if (xsys_dispatch_async_f((uint32_t)&wq_multirole460, 210u, 1u) != 0 ||
	    xsys_dispatch_async_f((uint32_t)&wq_multirole460, 211u, 1u) != 0) {
		return 0xd3;
	}
	for (uint32_t sp = 0u; sp < 500000u && g_targ_ready < 2u; sp++) xsys_swtch_pri();
	if (g_targ_ready != 2u || g_wthr[0] == 0u || g_wthr[1] == 0u) return 0xd3;

	/* Wait until both workers are genuinely in TH_STATE_WAITING (3) inside semaphore_wait_trap */
	for (uint32_t sp = 0u; sp < 200000u; sp++) {
		uint32_t rs0 = 0u, rs1 = 0u;
		if (mig_thr_basic_info460(g_wthr[0], rp, &rs0, 0) == 0 &&
		    mig_thr_basic_info460(g_wthr[1], rp, &rs1, 0) == 0 &&
		    rs0 == 3u && rs1 == 3u) break;
		xsys_swtch_pri();
	}

	/* Targeted wakeup (-35) of worker 1 ONLY -> worker 0 must remain asleep */
	if (xsys_sem_signal_thread460(g_sem_targ, g_wthr[1]) != 0) return 0xd3;
	for (uint32_t sp = 0u; sp < 500000u && (g_targ_woke & 2u) == 0u; sp++) xsys_swtch_pri();
	if (g_targ_woke != 2u) return 0xd3;
	if (xsys_sem_signal_thread460(g_sem_targ, g_wthr[1]) != 48 /* KERN_NOT_WAITING */) return 0xd3;

	if (xsys_sem_signal_thread460(g_sem_targ, g_wthr[0]) != 0) return 0xd3;
	for (uint32_t sp = 0u; sp < 500000u && g_targ_woke != 3u; sp++) xsys_swtch_pri();
	if (g_targ_woke != 3u) return 0xd3;
	(void)xsys_mach_port_dealloc(tk, g_wthr[0]);
	(void)xsys_mach_port_dealloc(tk, g_wthr[1]);

	/* Live thread_suspend (3605) / thread_resume (3606) & thread_abort_safely (3608) */
	if (xsys_dispatch_async_f((uint32_t)&wq_multirole460, 220u, 1u) != 0) return 0xd4;
	if (xsys_sem_timedwait459(g_sem_rdy, 3u, 0u) != 0 || g_abrt_thr == 0u) return 0xd4;
	if (mig_thr_simple460(g_abrt_thr, rp, 3605 /* thread_suspend */) != 0) return 0xd4;
	uint32_t scnt = 0u;
	if (mig_thr_basic_info460(g_abrt_thr, rp, 0, &scnt) != 0 || scnt != 1u) return 0xd4;
	uint32_t snap1 = g_spin_ticks;
	for (uint32_t sp = 0u; sp < 64u; sp++) xsys_swtch_pri();
	if (g_spin_ticks != snap1) return 0xd4;

	g_hold_phase = 1u;
	__asm__ volatile("dmb ish" ::: "memory");
	if (mig_thr_simple460(g_abrt_thr, rp, 3606 /* thread_resume */) != 0) return 0xd4;
	if (mig_thr_basic_info460(g_abrt_thr, rp, 0, &scnt) != 0 || scnt != 0u) return 0xd4;

	uint32_t rstate = 0u;
	for (uint32_t sp = 0u; sp < 500000u; sp++) {
		if (g_in_rcv == 1u && mig_thr_basic_info460(g_abrt_thr, rp, &rstate, 0) == 0 && rstate == 3u) break;
		xsys_swtch_pri();
	}
	if (g_in_rcv != 1u || rstate != 3u) return 0xd4;
	if (mig_thr_simple460(g_abrt_thr, rp, 3608 /* thread_abort_safely */) != 0) return 0xd4;

	for (uint32_t sp = 0u; sp < 500000u && g_abrt_rc == 0u; sp++) xsys_swtch_pri();
	if (g_abrt_rc != 0x10004005u /* MACH_RCV_INTERRUPTED */) return 0xd4;
	if (xsys_sem_signal459(g_sem_go) != 0) return 0xd4;
	if (xsys_sem_timedwait459(g_sem_rdy, 3u, 0u) != 0) return 0xd4;
	for (uint32_t sp = 0u; sp < 200000u && g_abrt_done != 1u; sp++) xsys_swtch_pri();
	if (g_abrt_done != 1u) return 0xd4;
	(void)xsys_mach_port_dealloc(tk, g_abrt_thr);

	for (uint32_t i = 0u; i < 3u; i++) {
		x_zero(&sem_dreq, sizeof(sem_dreq)); x_zero(&mp, sizeof(mp));
		sem_dreq.h.bits = 0x80000000u | 19u | (21u << 8); sem_dreq.h.size = 40u;
		sem_dreq.h.remote = tk; sem_dreq.h.local = rp; sem_dreq.h.id = 3419;
		sem_dreq.body_cnt = 1u; sem_dreq.sem.name = sems[i]; sem_dreq.sem.disp = 19u; sem_dreq.sem.type = 0u;
		if (mig_rpc460(&sem_dreq, 40u, &mp, sizeof(mp), rp, 3519) != 0 || mp.rc != 0) return 0xd4;
		(void)xsys_mach_port_dealloc(tk, sems[i]);
	}
	uint32_t plist[3] = { tep1, tep2, abrt_p };
	for (uint32_t i = 0u; i < 3u; i++) {
		x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3205;
		mq.ndr[1] = 1u; mq.a1 = plist[i];
		if (mig_rpc460(&mq, 36u, &mp, sizeof(mp), rp, 3305) != 0 || mp.rc != 0) return 0xd4;
	}
	(void)xsys_mach_port_dealloc(tk, self_th);

	/* === 3. Dual-Stack RFC 3678 Full-State IP_MSFILTER/IPV6_MSFILTER (74) & RFC 2465/2466 IPv6/ICMPv6 Telemetry === */
	uint32_t msf_mask = 0u;
	/* 3A. IPv4 239.252.4.60:14604 on lo0 (ifindex = 1) */
	{
		int m4_rx = xsys_socket442(2, 2, 17);
		int m4_tx = xsys_socket442(2, 2, 17);
		if (m4_rx < 0 || m4_tx < 0) return 0xd5;
		(void)xsys_fcntl442(m4_rx, 4, 4u);
		uint32_t reuse = 1u;
		(void)xsys_setsockopt443(m4_rx, 0xffff, 0x0004, &reuse, 4u);

		struct sockaddr_in460 any4, grp4, s4_1, s4_2, s4_3;
		x_zero(&any4, sizeof(any4)); any4.sin_len = 16u; any4.sin_family = 2u; any4.sin_port = bswap16_460(14604u);
		x_zero(&grp4, sizeof(grp4)); grp4.sin_len = 16u; grp4.sin_family = 2u; grp4.sin_port = bswap16_460(14604u);
		grp4.sin_addr = bswap32_460(0xeffc043cu /* 239.252.4.60 */);
		x_zero(&s4_1, sizeof(s4_1)); s4_1.sin_len = 16u; s4_1.sin_family = 2u; s4_1.sin_addr = bswap32_460(0x7f000001u);
		x_zero(&s4_2, sizeof(s4_2)); s4_2.sin_len = 16u; s4_2.sin_family = 2u; s4_2.sin_addr = bswap32_460(0x7f000002u);
		x_zero(&s4_3, sizeof(s4_3)); s4_3.sin_len = 16u; s4_3.sin_family = 2u; s4_3.sin_addr = bswap32_460(0x7f000003u);

		struct group_req460 gr4;
		x_zero(&gr4, sizeof(gr4)); gr4.gr_interface = 1u; memcpy(gr4.gr_group, &grp4, 16u);

		uint8_t ss_in[3][128], ss_out[4][128], mbuf[32];
		struct msfilterreq32_460 mreq, greq;
		uint32_t mcast_if4 = s4_1.sin_addr;
		uint8_t mloop4 = 1u;

		if (xsys_bind442(m4_rx, &any4, 16u) == 0 &&
		    xsys_bind442(m4_tx, &s4_1, 16u) == 0 &&
		    xsys_setsockopt443(m4_tx, 0, 9, &mcast_if4, 4u) == 0 &&
		    xsys_setsockopt443(m4_tx, 0, 11, &mloop4, 1u) == 0 &&
		    xsys_setsockopt443(m4_rx, 0, 80 /* MCAST_JOIN_GROUP */, &gr4, 132u) == 0) {
			/* Full-state MCAST_EXCLUDE (2) blocking [127.0.0.1, 127.0.0.3] */
			x_zero(ss_in, sizeof(ss_in));
			memcpy(ss_in[0], &s4_1, 16u);
			memcpy(ss_in[1], &s4_3, 16u);
			x_zero(&mreq, sizeof(mreq));
			mreq.msfr_ifindex = 1u; mreq.msfr_fmode = 2u; mreq.msfr_nsrcs = 2u;
			memcpy(mreq.msfr_group, &grp4, 16u);
			mreq.msfr_srcs = (uint32_t)ss_in;
			if (xsys_setsockopt443(m4_rx, 0, 74 /* IP_MSFILTER */, &mreq, 148u) == 0 &&
			    xsys_sendto442(m4_tx, "MSF4_EX_BLK", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
				x_zero(ss_out, sizeof(ss_out));
				x_zero(&greq, sizeof(greq));
				greq.msfr_ifindex = 1u; greq.msfr_nsrcs = 4u;
				memcpy(greq.msfr_group, &grp4, 16u);
				greq.msfr_srcs = (uint32_t)ss_out;
				uint32_t glen = 148u;
				if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == -35 &&
				    xsys_getsockopt450(m4_rx, 0, 74 /* IP_MSFILTER */, &greq, &glen) == 0 &&
				    glen == 148u && greq.msfr_fmode == 2u && greq.msfr_nsrcs == 2u &&
				    ((const struct sockaddr_in460 *)ss_out[0])->sin_addr == s4_1.sin_addr &&
				    ((const struct sockaddr_in460 *)ss_out[1])->sin_addr == s4_3.sin_addr) {
					msf_mask |= 1u;
				}
			}

			/* Atomic full-state switch to MCAST_INCLUDE (1) [127.0.0.2, 127.0.0.3] -> 127.0.0.1 rejected */
			x_zero(ss_in, sizeof(ss_in));
			memcpy(ss_in[0], &s4_2, 16u);
			memcpy(ss_in[1], &s4_3, 16u);
			mreq.msfr_fmode = 1u; mreq.msfr_nsrcs = 2u; mreq.msfr_srcs = (uint32_t)ss_in;
			if (xsys_setsockopt443(m4_rx, 0, 74, &mreq, 148u) == 0 &&
			    xsys_sendto442(m4_tx, "MSF4_IN_REJ", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
				if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == -35) msf_mask |= 2u;
			}

			/* Atomic full-state replace MCAST_INCLUDE (1) [127.0.0.1, 127.0.0.2] -> 127.0.0.1 passes */
			x_zero(ss_in, sizeof(ss_in));
			memcpy(ss_in[0], &s4_1, 16u);
			memcpy(ss_in[1], &s4_2, 16u);
			mreq.msfr_fmode = 1u; mreq.msfr_nsrcs = 2u; mreq.msfr_srcs = (uint32_t)ss_in;
			if (xsys_setsockopt443(m4_rx, 0, 74, &mreq, 148u) == 0 &&
			    xsys_sendto442(m4_tx, "MSF4_IN_OK!", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 200u; t++) {
					if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == 11 && x_memeq(mbuf, "MSF4_IN_OK!", 11u)) {
						x_zero(ss_out, sizeof(ss_out));
						x_zero(&greq, sizeof(greq));
						greq.msfr_ifindex = 1u; greq.msfr_nsrcs = 4u;
						memcpy(greq.msfr_group, &grp4, 16u);
						greq.msfr_srcs = (uint32_t)ss_out;
						uint32_t glen = 148u;
						if (xsys_getsockopt450(m4_rx, 0, 74, &greq, &glen) == 0 &&
						    greq.msfr_fmode == 1u && greq.msfr_nsrcs == 2u) {
							msf_mask |= 4u;
						}
						break;
					}
					xsys_swtch_pri();
				}
			}
			(void)xsys_setsockopt443(m4_rx, 0, 81 /* MCAST_LEAVE_GROUP */, &gr4, 132u);
		}
		xsys_close(m4_tx);
		xsys_close(m4_rx);
		if ((msf_mask & 7u) != 7u) return 0xd5;
	}

	/* 3B. IPv6 [ff02::460]:14606 on lo0 (ifindex = 1) */
	{
		int m6_rx = xsys_socket442(30, 2, 17);
		int m6_tx = xsys_socket442(30, 2, 17);
		if (m6_rx < 0 || m6_tx < 0) return 0xd6;
		(void)xsys_fcntl442(m6_rx, 4, 4u);
		uint32_t reuse = 1u, lo_idx = 1u, mloop6 = 1u;
		(void)xsys_setsockopt443(m6_rx, 0xffff, 0x0004, &reuse, 4u);

		struct sockaddr_in6_460 any6, grp6, s6_1, s6_2, s6_9;
		x_zero(&any6, sizeof(any6)); any6.sin6_len = 28u; any6.sin6_family = 30u; any6.sin6_port = bswap16_460(14606u);
		x_zero(&grp6, sizeof(grp6)); grp6.sin6_len = 28u; grp6.sin6_family = 30u; grp6.sin6_port = bswap16_460(14606u);
		grp6.sin6_addr[0] = 0xffu; grp6.sin6_addr[1] = 0x02u; grp6.sin6_addr[14] = 0x04u; grp6.sin6_addr[15] = 0x60u;
		grp6.sin6_scope_id = 1u;
		x_zero(&s6_1, sizeof(s6_1)); s6_1.sin6_len = 28u; s6_1.sin6_family = 30u; s6_1.sin6_addr[15] = 1u; /* ::1 */
		x_zero(&s6_2, sizeof(s6_2)); s6_2.sin6_len = 28u; s6_2.sin6_family = 30u; s6_2.sin6_addr[0] = 0xfdu; s6_2.sin6_addr[2] = 0x04u; s6_2.sin6_addr[3] = 0x60u; s6_2.sin6_addr[15] = 2u;
		x_zero(&s6_9, sizeof(s6_9)); s6_9.sin6_len = 28u; s6_9.sin6_family = 30u; s6_9.sin6_addr[0] = 0xfdu; s6_9.sin6_addr[2] = 0x04u; s6_9.sin6_addr[3] = 0x60u; s6_9.sin6_addr[15] = 9u;

		struct group_req460 gr6;
		x_zero(&gr6, sizeof(gr6)); gr6.gr_interface = 1u; memcpy(gr6.gr_group, &grp6, 28u);

		uint8_t ss6_in[2][128], ss6_out[4][128], mbuf6[32];
		struct msfilterreq32_460 mreq6, greq6;

		if (xsys_bind442(m6_rx, &any6, 28u) == 0 &&
		    xsys_bind442(m6_tx, &s6_1, 28u) == 0 &&
		    xsys_setsockopt443(m6_tx, 41, 9, &lo_idx, 4u) == 0 &&
		    xsys_setsockopt443(m6_tx, 41, 11, &mloop6, 4u) == 0 &&
		    xsys_setsockopt443(m6_rx, 41, 80 /* MCAST_JOIN_GROUP */, &gr6, 132u) == 0) {
			/* Full-state IPV6_MSFILTER (74) MCAST_EXCLUDE (2) [::1, fd00:460::9] */
			x_zero(ss6_in, sizeof(ss6_in));
			memcpy(ss6_in[0], &s6_1, 28u);
			memcpy(ss6_in[1], &s6_9, 28u);
			x_zero(&mreq6, sizeof(mreq6));
			mreq6.msfr_ifindex = 1u; mreq6.msfr_fmode = 2u; mreq6.msfr_nsrcs = 2u;
			memcpy(mreq6.msfr_group, &grp6, 28u);
			mreq6.msfr_srcs = (uint32_t)ss6_in;
			if (xsys_setsockopt443(m6_rx, 41, 74 /* IPV6_MSFILTER */, &mreq6, 148u) == 0 &&
			    xsys_sendto442(m6_tx, "MSF6_EX_BLK", 11u, 0, &grp6, 28u) == 11) {
				for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
				x_zero(ss6_out, sizeof(ss6_out));
				x_zero(&greq6, sizeof(greq6));
				greq6.msfr_ifindex = 1u; greq6.msfr_nsrcs = 4u;
				memcpy(greq6.msfr_group, &grp6, 28u);
				greq6.msfr_srcs = (uint32_t)ss6_out;
				uint32_t glen6 = 148u;
				if (xsys_recvfrom442(m6_rx, mbuf6, sizeof(mbuf6), 0, 0, 0) == -35 &&
				    xsys_getsockopt450(m6_rx, 41, 74, &greq6, &glen6) == 0 &&
				    glen6 == 148u && greq6.msfr_fmode == 2u && greq6.msfr_nsrcs == 2u) {
					msf_mask |= 8u;
				}
			}

			/* Atomic full-state switch to MCAST_INCLUDE (1) [::1, fd00:460::2] -> ::1 passes */
			x_zero(ss6_in, sizeof(ss6_in));
			memcpy(ss6_in[0], &s6_1, 28u);
			memcpy(ss6_in[1], &s6_2, 28u);
			mreq6.msfr_fmode = 1u; mreq6.msfr_nsrcs = 2u; mreq6.msfr_srcs = (uint32_t)ss6_in;
			if (xsys_setsockopt443(m6_rx, 41, 74, &mreq6, 148u) == 0 &&
			    xsys_sendto442(m6_tx, "MSF6_IN_OK!", 11u, 0, &grp6, 28u) == 11) {
				for (uint32_t t = 0u; t < 200u; t++) {
					if (xsys_recvfrom442(m6_rx, mbuf6, sizeof(mbuf6), 0, 0, 0) == 11 && x_memeq(mbuf6, "MSF6_IN_OK!", 11u)) {
						x_zero(ss6_out, sizeof(ss6_out));
						x_zero(&greq6, sizeof(greq6));
						greq6.msfr_ifindex = 1u; greq6.msfr_nsrcs = 4u;
						memcpy(greq6.msfr_group, &grp6, 28u);
						greq6.msfr_srcs = (uint32_t)ss6_out;
						uint32_t glen6 = 148u;
						if (xsys_getsockopt450(m6_rx, 41, 74, &greq6, &glen6) == 0 &&
						    greq6.msfr_fmode == 1u && greq6.msfr_nsrcs == 2u) {
							msf_mask |= 0x10u;
						}
						break;
					}
					xsys_swtch_pri();
				}
			}
			(void)xsys_setsockopt443(m6_rx, 41, 81 /* MCAST_LEAVE_GROUP */, &gr6, 132u);
		}
		xsys_close(m6_tx);
		xsys_close(m6_rx);
		if (msf_mask != 0x1fu) return 0xd6;
	}

	/* 3C. RFC 2465 / RFC 2466 Per-Interface IPv6 & ICMPv6 Kernel Telemetry on lo0 (::1) */
	uint64_t mcast6_in = 0ull;
	{
		int ic6 = xsys_socket442(30, 3 /* SOCK_RAW */, 58 /* IPPROTO_ICMPV6 */);
		if (ic6 >= 0) {
			struct sockaddr_in6_460 lo6;
			x_zero(&lo6, sizeof(lo6)); lo6.sin6_len = 28u; lo6.sin6_family = 30u; lo6.sin6_addr[15] = 1u;
			uint8_t echo6[8] = { 128u, 0u, 0x7bu, 0x9eu, 0x04u, 0x60u, 0x00u, 0x01u };
			(void)xsys_sendto442(ic6, echo6, 8u, 0, &lo6, 28u);
			for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
			xsys_close(ic6);
		}
		int ctl6 = xsys_socket442(30, 2, 0);
		if (ctl6 < 0) return 0xd7;
		struct in6_ifreq460 ifr_mask, ifr_flg, ifr_life, ifr_st6, ifr_stic6;
		x_zero(&ifr_mask, sizeof(ifr_mask)); x_strcopy(ifr_mask.ifr_name, "lo0", 16u);
		ifr_mask.u.ifru_addr.sin6_len = 28u; ifr_mask.u.ifru_addr.sin6_family = 30u; ifr_mask.u.ifru_addr.sin6_addr[15] = 1u;
		ifr_flg = ifr_mask;
		ifr_life = ifr_mask;
		x_zero(&ifr_st6, sizeof(ifr_st6)); x_strcopy(ifr_st6.ifr_name, "lo0", 16u);
		x_zero(&ifr_stic6, sizeof(ifr_stic6)); x_strcopy(ifr_stic6.ifr_name, "lo0", 16u);

		int tel_ok = (xsys_ioctl442(ctl6, 0xc1206925u /* SIOCGIFNETMASK_IN6 */, &ifr_mask) == 0 &&
		    ifr_mask.u.ifru_addr.sin6_addr[0] == 0xffu && ifr_mask.u.ifru_addr.sin6_addr[15] == 0xffu &&
		    xsys_ioctl442(ctl6, 0xc1206949u /* SIOCGIFAFLAG_IN6 */, &ifr_flg) == 0 &&
		    (ifr_flg.u.ifru_flags6 & 0x000e /* TENTATIVE|DUPLICATED|DETACHED */) == 0 &&
		    xsys_ioctl442(ctl6, 0xc1206951u /* SIOCGIFALIFETIME_IN6 */, &ifr_life) == 0 &&
		    ifr_life.u.ifru_lifetime[2] == 0xffffffffu /* ia6t_vltime == ND6_INFINITE_LIFETIME */ &&
		    xsys_ioctl442(ctl6, 0xc1206953u /* SIOCGIFSTAT_IN6 */, &ifr_st6) == 0 &&
		    ifr_st6.u.ifru_u64[0] > 0ull /* ifs6_in_receive */ &&
		    ifr_st6.u.ifru_u64[19] > 0ull /* ifs6_in_mcast */ &&
		    ifr_st6.u.ifru_u64[20] > 0ull /* ifs6_out_mcast */ &&
		    xsys_ioctl442(ctl6, 0xc1206954u /* SIOCGIFSTAT_ICMP6 */, &ifr_stic6) == 0 &&
		    ifr_stic6.u.ifru_u64[0] >= 2ull /* ifs6_in_msg */ &&
		    ifr_stic6.u.ifru_u64[7] > 0ull /* ifs6_in_echo */ &&
		    ifr_stic6.u.ifru_u64[8] > 0ull /* ifs6_in_echoreply */);
		mcast6_in = ifr_st6.u.ifru_u64[19];
		xsys_close(ctl6);
		if (!tel_ok) return 0xd7;
	}

	/* === 4. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Spring Mint-Cyan Band 204..226 (0x07f9) + XPC1 "PM460" === */
	g_plug_xor = 0u;
	g_done_mask = 0u;
	uint32_t prev_wq = xsys_wq_done_count();
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_multirole460, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(204u, 226u, 0x07f9u /* Spring Mint-Cyan */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4600beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
		uint8_t dealloc, copy, pad1, type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t dealloc, copy, pad1, type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t tr[64];
	} ack_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4601;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xdb;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xdb;
	if (req_msg.id != 0x4602 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xdb;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 8u || !x_memeq(op_ptr, "psem_msf", 8u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xdb;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xdc;
	/* Keys strictly sorted lexicographically for bplist_get binary/linear consistency */
	struct xcf_kv460 rep_kvs[6] = {
		{ "abrt_rc",   1u, (uint64_t)g_abrt_rc, 0,       0u },
		{ "mcast6_in", 1u, mcast6_in,           0,       0u },
		{ "msf_mask",  1u, (uint64_t)msf_mask,  0,       0u },
		{ "psem_ok",   1u, 1ull,                0,       0u },
		{ "status",    2u, 0ull,                "PM460", 5u },
		{ "wq_xor",    1u, (uint64_t)g_plug_xor,0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 6u);
	if (rep_bplen <= 32) return 0xdc;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4603;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = rep_va;
	rep_msg.ool_size = 4096u;
	rep_msg.dealloc = 1u;
	rep_msg.copy = 1u;
	rep_msg.type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)rep_bplen;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_msg, sizeof(ack_msg));
	if (xsys_mach_msg(&ack_msg, 0x03000102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 ||
	    ack_msg.id != 0x4604) {
		return 0xdc;
	}

	return 0x89;
}
