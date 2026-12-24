typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

void *memcpy(void *dst, const void *src, unsigned long n) {
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	while (n--) *d++ = *s++;
	return dst;
}

void *memset(void *dst, int c, unsigned long n) {
	unsigned char *d = (unsigned char *)dst;
	while (n--) *d++ = (unsigned char)c;
	return dst;
}

struct xcf_kv445 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

struct sockaddr_in445 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct sockaddr_in6_445 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct rlimit445 {
	uint64_t rlim_cur;
	uint64_t rlim_max;
};

struct iopol_param445 {
	int32_t iop_scope;
	int32_t iop_iotype;
	int32_t iop_policy;
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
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

extern int xsys_shm_open(const char *name, uint32_t flags, uint32_t mode);
extern uint32_t xsys_mmap_shared_rw(int fd, uint32_t len);
extern int xsys_munmap(uint32_t va, uint32_t len);

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen);

extern int xsys_psynch_mutexwait445(const void *mtx, uint32_t mgen, uint32_t ugen, uint64_t tid, uint32_t flags);
extern int xsys_psynch_mutexdrop445(const void *mtx, uint32_t mgen, uint32_t ugen, uint32_t tid, uint32_t flags);
extern int xsys_psynch_cvbroad445(const void *cv);
extern int xsys_psynch_cvsignal445(const void *cv);
extern int xsys_psynch_cvwait445(const void *cv, const void *mtx, uint32_t sec_lo, uint32_t nsec);
extern int xsys_psynch_rw_rdlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_rw_wrlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_rw_unlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_setpriority445(int which, uint32_t who, int prio);
extern int xsys_getpriority445(int which, uint32_t who);
extern int xsys_getrusage445(int who, void *ru);
extern int xsys_getrlimit445(uint32_t which, void *rlp);
extern int xsys_setrlimit445(uint32_t which, const void *rlp);
extern int xsys_iopolicysys445(int cmd, void *arg);

static volatile uint32_t g_ctor445 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

/* Intra-process PSYNCH primitives (4-byte aligned words) */
static volatile uint32_t g_mtx_to445 = 0x44501001u;
static volatile uint32_t g_cv_to445 = 0x44501002u;
static volatile uint32_t g_rw445 = 0x44501003u;
static volatile uint32_t g_wq_mtx445 = 0x44501004u;
static volatile uint32_t g_cv_ready445 = 0x44501005u;
static volatile uint32_t g_cv_go445 = 0x44501006u;
static volatile uint32_t g_cv_sig445 = 0x44501007u;

static volatile uint32_t g_rw_seed = 0u;
static volatile uint32_t g_arrived_cnt = 0u;
static volatile uint32_t g_go_flag = 0u;
static volatile uint32_t g_sig_ready = 0u;
static volatile uint32_t g_sig_go = 0u;

__attribute__((constructor))
static void psynchmcast445_ctor(void) {
	g_ctor445 = xsys_step_order(2u);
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

static inline uint16_t bswap16_445(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static inline uint32_t bswap32_445(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static uint32_t call_plug2_arm(uint32_t fn, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r3 __asm__("r3") = fn;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"mov pc, r3\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r3)
		:
		: "r2", "r12", "lr", "memory", "cc"
	);
	return r0;
}

static void wq_psynch_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	/* Concurrent shared read-lock across Cortex-A7 cores */
	if (xsys_psynch_rw_rdlock445((const void *)&g_rw445, 0x100u, 0u, 0u, 0) < 0) return;
	uint32_t seed_ok = (g_rw_seed == 0x4450cafeu) ? 1u : 0u;
	uint32_t v = seed_ok ? call_plug2_arm(fn, 0x4450u + slot, 0xbb50u ^ (slot << 4)) : 0u;
	(void)xsys_psynch_rw_unlock445((const void *)&g_rw445, 0x100u, 0u, 0u, 0);
	if (!seed_ok) return;

	/* Contended kernel turnstile/waitq mutex critical section (no ldrex/strex!) */
	if (xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, (uint64_t)(slot + 1u), 0u) < 0) return;
	g_plug_xor = g_plug_xor ^ v;

	if (slot < 2u) {
		g_arrived_cnt = g_arrived_cnt + 1u;
		if (g_arrived_cnt == 2u) {
			(void)xsys_psynch_cvsignal445((const void *)&g_cv_ready445);
		}
		while (g_go_flag == 0u) {
			(void)xsys_psynch_cvwait445((const void *)&g_cv_go445, (const void *)&g_wq_mtx445, 3u, 0u);
			(void)xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, (uint64_t)(slot + 1u), 0u);
		}
	} else if (slot == 2u) {
		g_sig_ready = 1u;
		(void)xsys_psynch_cvsignal445((const void *)&g_cv_ready445);
		while (g_sig_go == 0u) {
			(void)xsys_psynch_cvwait445((const void *)&g_cv_sig445, (const void *)&g_wq_mtx445, 3u, 0u);
			(void)xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, (uint64_t)(slot + 1u), 0u);
		}
	}

	g_done_mask = g_done_mask | (1u << slot);
	(void)xsys_psynch_mutexdrop445((const void *)&g_wq_mtx445, 0x100u, 0u, (uint64_t)(slot + 1u), 0u);
}

int main(int argc, char **argv) {
	if (g_ctor445 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--psynch-mcast-445")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. Mach Bootstrap Guarded Service Registration & XPC1 Request Handshake */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd4;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4450beefu, 0u, &gport) != 0 || gport == 0u) return 0xd4;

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
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4451;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u; /* MACH_MSG_TYPE_MAKE_SEND */
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd4;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd5;
	if (req_msg.id != 0x4452 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	 req_msg.magic != 0x58504331u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) {
		return 0xd5;
	}
	uint32_t reply_port = req_msg.remote;
	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	 vt != 2u || op_len != 12u || !x_memeq(op_ptr, "psynch_mcast", 12u) ||
	 xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	 vt != 3u || tk_len != 11u || !x_memeq(tk_ptr, "PSYMCAST445", 11u)) {
		return 0xd5;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* 2. Cross-Process PTHREAD_PROCESS_SHARED PSYNCH Mutex Wait/Drop via MAP_SHARED /psynch445 */
	int shfd = xsys_shm_open("/psynch445", 2u /* O_RDWR */, 0u);
	if (shfd < 0) return 0xd6;
	uint32_t shva = xsys_mmap_shared_rw(shfd, 4096u);
	xsys_close(shfd);
	if (shva < 0x4000u || shva >= 0xf0000000u) return 0xd6;
	volatile uint32_t *pshm = (volatile uint32_t *)shva;
	if (pshm[0] != 0x50535935u || pshm[16] != 0x44500001u) return 0xd6;
	pshm[1] = 1u;
	__asm__ volatile("dmb sy" ::: "memory");
	int xrc = xsys_psynch_mutexwait445((const void *)&pshm[16], 0x100u, 0u, 0x445ull, 0u);
	__asm__ volatile("dmb sy" ::: "memory");
	if (xrc < 0x200 || pshm[1] != 2u) {
		(void)xsys_munmap(shva, 4096u);
		return 0xd7;
	}
	pshm[2] = (uint32_t)self_pid;
	__asm__ volatile("dmb sy" ::: "memory");
	pshm[1] = 3u;
	__asm__ volatile("dmb sy" ::: "memory");
	if (xsys_munmap(shva, 4096u) != 0) return 0xd7;

	/* 3. Intra-Process PSYNCH Suite (301..308): Timed ETIMEDOUT (-60), RWLock, Multi-Thread CVBroad & CVSignal */
	int to_rc = xsys_psynch_cvwait445((const void *)&g_cv_to445, (const void *)&g_mtx_to445, 0u, 15000000u /* 15 ms */);
	if (to_rc != -60 /* -ETIMEDOUT */) return 0xd8;
	/* psynch_cvwait atomically dropped g_mtx_to445 -> immediate mutexwait must succeed with 0x200 */
	if (xsys_psynch_mutexwait445((const void *)&g_mtx_to445, 0x100u, 0u, 1ull, 0u) != 0x200) return 0xd8;

	if (xsys_psynch_rw_wrlock445((const void *)&g_rw445, 0x100u, 0u, 0u, 0) != 0x202) return 0xd9;
	g_rw_seed = 0x4450cafeu;
	if (xsys_psynch_rw_unlock445((const void *)&g_rw445, 0x100u, 0u, 0u, 0) != 0x200) return 0xd9;

	/* Prime binary mutex g_wq_mtx445 with 1 token */
	if (xsys_psynch_mutexdrop445((const void *)&g_wq_mtx445, 0u, 0u, 0ull, 0u) != 0x100) return 0xd9;

	uint32_t wfn = (uint32_t)&wq_psynch_worker;
	/* Phase 3a: Dispatch 2 overcommit workers onto barrier -> wake both simultaneously via psynch_cvbroad (0x102) */
	if (xsys_dispatch_async_f(wfn, 0u, 1u) != 0 || xsys_dispatch_async_f(wfn, 1u, 1u) != 0) return 0xda;
	if (xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, 0x99ull, 0u) < 0) return 0xda;
	while (g_arrived_cnt < 2u) {
		if (xsys_psynch_cvwait445((const void *)&g_cv_ready445, (const void *)&g_wq_mtx445, 3u, 0u) < 0) return 0xda;
		if (xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, 0x99ull, 0u) < 0) return 0xda;
	}
	g_go_flag = 1u;
	int bcast_rc = xsys_psynch_cvbroad445((const void *)&g_cv_go445);
	(void)xsys_psynch_mutexdrop445((const void *)&g_wq_mtx445, 0x100u, 0u, 0x99ull, 0u);
	if (bcast_rc != 0x102) return 0xda;

	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if ((g_done_mask & 0x03u) == 0x03u) break;
		xsys_swtch_pri();
	}
	if ((g_done_mask & 0x03u) != 0x03u) return 0xda;

	/* Phase 3b: Dispatch worker 2 (woken by psynch_cvsignal -> 0x101) & worker 3 (rw_rdlock + mutexwait/drop) */
	if (xsys_dispatch_async_f(wfn, 2u, 1u) != 0 || xsys_dispatch_async_f(wfn, 3u, 0u) != 0) return 0xdb;
	if (xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, 0x99ull, 0u) < 0) return 0xdb;
	while (g_sig_ready == 0u) {
		if (xsys_psynch_cvwait445((const void *)&g_cv_ready445, (const void *)&g_wq_mtx445, 3u, 0u) < 0) return 0xdb;
		if (xsys_psynch_mutexwait445((const void *)&g_wq_mtx445, 0x100u, 0u, 0x99ull, 0u) < 0) return 0xdb;
	}
	g_sig_go = 1u;
	int sig_rc = xsys_psynch_cvsignal445((const void *)&g_cv_sig445);
	(void)xsys_psynch_mutexdrop445((const void *)&g_wq_mtx445, 0x100u, 0u, 0x99ull, 0u);
	if (sig_rc != 0x101) return 0xdb;

	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xdb;

	/* 4. Dual-Stack IPv4 (239.252.4.69:44510) & IPv6 ([ff02::445]:44520) Multicast Group Engine */
	int rx4 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int tx4 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	if (rx4 < 0 || tx4 < 0) return 0xdc;
	(void)xsys_fcntl442(rx4, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_fcntl442(tx4, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	int one = 1;
	(void)xsys_setsockopt443(rx4, 0xffff /* SOL_SOCKET */, 0x0004 /* SO_REUSEADDR */, &one, 4u);
	(void)xsys_setsockopt443(rx4, 0xffff /* SOL_SOCKET */, 0x0200 /* SO_REUSEPORT */, &one, 4u);

	struct sockaddr_in445 b4, d4, src4;
	x_zero(&b4, sizeof(b4));
	b4.sin_len = 16u; b4.sin_family = 2u; b4.sin_port = bswap16_445(44510u); b4.sin_addr = 0u;
	if (xsys_bind442(rx4, &b4, 16u) != 0) { xsys_close(rx4); xsys_close(tx4); return 0xdc; }

	struct { uint32_t imr_multiaddr; uint32_t imr_interface; } mreq4;
	mreq4.imr_multiaddr = bswap32_445(0xeffc0445u); /* 239.252.4.69 */
	mreq4.imr_interface = bswap32_445(0x7f000001u); /* 127.0.0.1 (lo0) */
	if (xsys_setsockopt443(rx4, 0 /* IPPROTO_IP */, 12 /* IP_ADD_MEMBERSHIP */, &mreq4, 8u) != 0) {
		xsys_close(rx4); xsys_close(tx4); return 0xdd;
	}
	uint32_t mif4 = bswap32_445(0x7f000001u);
	uint8_t mttl4 = 1u, mloop4 = 1u, rloop4 = 0u;
	uint32_t rlen4 = 1u;
	if (xsys_setsockopt443(tx4, 0, 9 /* IP_MULTICAST_IF */, &mif4, 4u) != 0 ||
	 xsys_setsockopt443(tx4, 0, 10 /* IP_MULTICAST_TTL */, &mttl4, 1u) != 0 ||
	 xsys_setsockopt443(tx4, 0, 11 /* IP_MULTICAST_LOOP */, &mloop4, 1u) != 0 ||
	 xsys_getsockopt443(tx4, 0, 11 /* IP_MULTICAST_LOOP */, &rloop4, &rlen4) != 0 || rloop4 != 1u) {
		xsys_close(rx4); xsys_close(tx4); return 0xdd;
	}

	x_zero(&d4, sizeof(d4));
	d4.sin_len = 16u; d4.sin_family = 2u; d4.sin_port = bswap16_445(44510u); d4.sin_addr = bswap32_445(0xeffc0445u);
	const char *msg4 = "MCAST4_445_CORAL_GROUP_PAYLOAD!"; /* 32 B incl NUL */
	if (xsys_sendto442(tx4, msg4, 32u, 0, &d4, 16u) != 32) { xsys_close(rx4); xsys_close(tx4); return 0xde; }

	char rbuf4[64];
	int got_mc4 = -1;
	for (uint32_t tr = 0u; tr < 128u; tr++) {
		x_zero(rbuf4, sizeof(rbuf4));
		uint32_t sl4 = sizeof(src4);
		int rn = xsys_recvfrom442(rx4, rbuf4, sizeof(rbuf4), 0, &src4, &sl4);
		if (rn == 32 && x_memeq(rbuf4, msg4, 32u)) { got_mc4 = rn; break; }
		xsys_swtch_pri();
	}
	if (got_mc4 != 32) { xsys_close(rx4); xsys_close(tx4); return 0xde; }

	/* IP_MULTICAST_LOOP = 0 suppression check + IP_DROP_MEMBERSHIP (13) filter check */
	mloop4 = 0u;
	if (xsys_setsockopt443(tx4, 0, 11, &mloop4, 1u) != 0 ||
	 xsys_sendto442(tx4, msg4, 32u, 0, &d4, 16u) != 32) {
		xsys_close(rx4); xsys_close(tx4); return 0xdf;
	}
	for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	uint32_t sl4_chk = sizeof(src4);
	if (xsys_recvfrom442(rx4, rbuf4, sizeof(rbuf4), 0, &src4, &sl4_chk) != -35 /* -EAGAIN */) {
		xsys_close(rx4); xsys_close(tx4); return 0xdf;
	}
	mloop4 = 1u;
	if (xsys_setsockopt443(tx4, 0, 11, &mloop4, 1u) != 0 ||
	 xsys_setsockopt443(rx4, 0, 13 /* IP_DROP_MEMBERSHIP */, &mreq4, 8u) != 0 ||
	 xsys_sendto442(tx4, msg4, 32u, 0, &d4, 16u) != 32) {
		xsys_close(rx4); xsys_close(tx4); return 0xdf;
	}
	for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	sl4_chk = sizeof(src4);
	if (xsys_recvfrom442(rx4, rbuf4, sizeof(rbuf4), 0, &src4, &sl4_chk) != -35 /* -EAGAIN */) {
		xsys_close(rx4); xsys_close(tx4); return 0xdf;
	}
	xsys_close(rx4);
	xsys_close(tx4);

	/* IPv6 Multicast ([ff02::445]:44520 on lo0 if_index = 1) */
	int rx6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int tx6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	if (rx6 < 0 || tx6 < 0) return 0xe0;
	(void)xsys_fcntl442(rx6, 4, 4u);
	(void)xsys_fcntl442(tx6, 4, 4u);
	(void)xsys_setsockopt443(rx6, 0xffff, 0x0004, &one, 4u);
	(void)xsys_setsockopt443(rx6, 0xffff, 0x0200, &one, 4u);

	struct sockaddr_in6_445 b6, d6, src6;
	x_zero(&b6, sizeof(b6));
	b6.sin6_len = 28u; b6.sin6_family = 30u; b6.sin6_port = bswap16_445(44520u);
	if (xsys_bind442(rx6, &b6, 28u) != 0) { xsys_close(rx6); xsys_close(tx6); return 0xe0; }

	struct { uint8_t ipv6mr_multiaddr[16]; uint32_t ipv6mr_interface; } mreq6;
	x_zero(&mreq6, sizeof(mreq6));
	mreq6.ipv6mr_multiaddr[0] = 0xffu;
	mreq6.ipv6mr_multiaddr[1] = 0x02u;
	mreq6.ipv6mr_multiaddr[14] = 0x04u;
	mreq6.ipv6mr_multiaddr[15] = 0x45u;
	mreq6.ipv6mr_interface = 1u; /* lo0 */
	if (xsys_setsockopt443(rx6, 41 /* IPPROTO_IPV6 */, 12 /* IPV6_JOIN_GROUP */, &mreq6, 20u) != 0) {
		xsys_close(rx6); xsys_close(tx6); return 0xe0;
	}
	uint32_t mif6 = 1u, mloop6 = 1u;
	int mhops6 = 1;
	if (xsys_setsockopt443(tx6, 41, 9 /* IPV6_MULTICAST_IF */, &mif6, 4u) != 0 ||
	 xsys_setsockopt443(tx6, 41, 10 /* IPV6_MULTICAST_HOPS */, &mhops6, 4u) != 0 ||
	 xsys_setsockopt443(tx6, 41, 11 /* IPV6_MULTICAST_LOOP */, &mloop6, 4u) != 0) {
		xsys_close(rx6); xsys_close(tx6); return 0xe0;
	}
	x_zero(&d6, sizeof(d6));
	d6.sin6_len = 28u; d6.sin6_family = 30u; d6.sin6_port = bswap16_445(44520u);
	memcpy(d6.sin6_addr, mreq6.ipv6mr_multiaddr, 16u);
	d6.sin6_scope_id = 1u;
	const char *msg6 = "MCAST6_445_IPV6_MLD_LINKLOCAL!!"; /* 32 B incl NUL */
	if (xsys_sendto442(tx6, msg6, 32u, 0, &d6, 28u) != 32) { xsys_close(rx6); xsys_close(tx6); return 0xe1; }

	char rbuf6[64];
	int got_mc6 = -1;
	for (uint32_t tr = 0u; tr < 128u; tr++) {
		x_zero(rbuf6, sizeof(rbuf6));
		uint32_t sl6 = sizeof(src6);
		int rn = xsys_recvfrom442(rx6, rbuf6, sizeof(rbuf6), 0, &src6, &sl6);
		if (rn == 32 && x_memeq(rbuf6, msg6, 32u)) { got_mc6 = rn; break; }
		xsys_swtch_pri();
	}
	if (got_mc6 != 32) { xsys_close(rx6); xsys_close(tx6); return 0xe1; }

	if (xsys_setsockopt443(rx6, 41, 13 /* IPV6_LEAVE_GROUP */, &mreq6, 20u) != 0 ||
	 xsys_sendto442(tx6, msg6, 32u, 0, &d6, 28u) != 32) {
		xsys_close(rx6); xsys_close(tx6); return 0xe1;
	}
	for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	uint32_t sl6_chk = sizeof(src6);
	if (xsys_recvfrom442(rx6, rbuf6, sizeof(rbuf6), 0, &src6, &sl6_chk) != -35 /* -EAGAIN */) {
		xsys_close(rx6); xsys_close(tx6); return 0xe1;
	}
	xsys_close(rx6);
	xsys_close(tx6);

	/* 5. Darwin Resource Limits (194/195 RLIMIT_NOFILE -EMFILE), Priority (96/100), I/O QoS (322) & Rusage (117) */
	struct rlimit445 rl_orig, rl_tight, rl_chk;
	x_zero(&rl_orig, sizeof(rl_orig));
	if (xsys_getrlimit445(8u /* RLIMIT_NOFILE */, &rl_orig) != 0 || rl_orig.rlim_cur < 32ull) return 0xe2;

	int pfds[4] = { -1, -1, -1, -1 };
	int max_pfd = -1;
	for (int k = 0; k < 4; k++) {
		pfds[k] = xsys_open("/etc/motd", 0u, 0u);
		if (pfds[k] < 0) {
			for (int j = 0; j < k; j++) xsys_close(pfds[j]);
			return 0xe2;
		}
		if (pfds[k] > max_pfd) max_pfd = pfds[k];
	}

	rl_tight.rlim_cur = (uint64_t)(uint32_t)(max_pfd + 1);
	rl_tight.rlim_max = rl_orig.rlim_max;
	int set_rc = xsys_setrlimit445(8u, &rl_tight);
	int over_fd = (set_rc == 0) ? xsys_open("/etc/motd", 0u, 0u) : 0;
	if (over_fd >= 0 && set_rc == 0) xsys_close(over_fd);
	for (int k = 0; k < 4; k++) xsys_close(pfds[k]);
	(void)xsys_setrlimit445(8u, &rl_orig);
	x_zero(&rl_chk, sizeof(rl_chk));
	if (set_rc != 0 || over_fd != -24 ||
	    xsys_getrlimit445(8u, &rl_chk) != 0 || rl_chk.rlim_cur != rl_orig.rlim_cur) {
		return 0xe2;
	}

	/* PRIO_DARWIN_PROCESS (4): PRIO_DARWIN_BG (0x1000) -> 1 -> restore 0 + PRIO_PROCESS (0): nice = 4 */
	if (xsys_setpriority445(4, 0u, 0x1000) != 0 ||
	    xsys_getpriority445(4, 0u) != 1 ||
	    xsys_setpriority445(4, 0u, 0) != 0 ||
	    xsys_getpriority445(4, 0u) != 0 ||
	    xsys_setpriority445(0, 0u, 4) != 0 ||
	    xsys_getpriority445(0, 0u) != 4) {
		return 0xe3;
	}

	/* SYS_iopolicysys (322): IOPOL_TYPE_DISK (0) = IOPOL_UTILITY (4) + IOPOL_TYPE_VFS_ATIME_UPDATES (2) = OFF (1) */
	struct iopol_param445 iop_set, iop_get;
	iop_set.iop_scope = 0; /* IOPOL_SCOPE_PROCESS */
	iop_set.iop_iotype = 0; /* IOPOL_TYPE_DISK */
	iop_set.iop_policy = 4; /* IOPOL_UTILITY */
	iop_get.iop_scope = 0; iop_get.iop_iotype = 0; iop_get.iop_policy = 0;
	if (xsys_iopolicysys445(2 /* IOPOL_CMD_SET */, &iop_set) != 0 ||
	 xsys_iopolicysys445(1 /* IOPOL_CMD_GET */, &iop_get) != 0 ||
	 iop_get.iop_policy != 4) {
		return 0xe3;
	}
	iop_set.iop_policy = 0; /* restore IOPOL_DEFAULT */
	(void)xsys_iopolicysys445(2, &iop_set);

	iop_set.iop_scope = 0;
	iop_set.iop_iotype = 2; /* IOPOL_TYPE_VFS_ATIME_UPDATES */
	iop_set.iop_policy = 1; /* IOPOL_ATIME_UPDATES_OFF */
	iop_get.iop_scope = 0; iop_get.iop_iotype = 2; iop_get.iop_policy = 0;
	if (xsys_iopolicysys445(2, &iop_set) != 0 ||
	 xsys_iopolicysys445(1, &iop_get) != 0 ||
	 iop_get.iop_policy != 1) {
		return 0xe3;
	}

	uint32_t ru32[18];
	x_zero(ru32, sizeof(ru32));
	if (xsys_getrusage445(0 /* RUSAGE_SELF */, ru32) != 0 || (ru32[16] + ru32[17]) == 0u) {
		return 0xe3;
	}

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe4;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(4u, 24u, 0xfb20u /* Coral-Flame */, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe5;
	struct xcf_kv445 kvs[5] = {
		{ "status", 2u, 0ull, "PM445", 5u },
		{ "wq_xor", 1u, (uint64_t)g_plug_xor, 0, 0u },
		{ "mcast_bytes", 1u, (uint64_t)(uint32_t)(got_mc4+got_mc6), 0, 0u },
		{ "psynch_mask", 1u, (uint64_t)(uint32_t)((bcast_rc << 16) | (sig_rc & 0xffffu)), 0, 0u },
		{ "nofile_cur", 1u, rl_orig.rlim_cur, 0, 0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe5;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4453;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe5;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4454) return 0xe5;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4450beefu, 0u) != 0) return 0xe5;
	xsys_mach_port_dealloc(tk, rport);
	return 0x7a;
}
