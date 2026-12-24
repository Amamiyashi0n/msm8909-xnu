typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;

void *memcpy(void *dst, const void *src, unsigned long n) {
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	while (n--) *d++ = *s++;
	return dst;
}

typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

struct xcf_kv439 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct kq_wl_params439 {
	int32_t  kqwlp_version;
	int32_t  kqwlp_flags;
	uint64_t kqwlp_id;
	int32_t  kqwlp_sched_pri;
	int32_t  kqwlp_sched_pol;
	int32_t  kqwlp_cpu_percent;
	int32_t  kqwlp_cpu_refillms;
	uint32_t kqwl_wi_port;
} __attribute__((packed));

struct kevent_qos439 {
	uint64_t ident;
	int16_t  filter;
	uint16_t flags;
	int32_t  qos;
	uint64_t udata;
	uint32_t fflags;
	uint32_t xflags;
	int64_t  data;
	uint64_t ext[4];
};

struct iovec32_439 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct sigevent32_439 {
	int32_t  sigev_notify;
	int32_t  sigev_signo;
	uint32_t sigev_value;
	uint32_t sigev_notify_fn;
	uint32_t sigev_notify_attr;
};

struct aiocb32_439 {
	int32_t  aio_fildes;
	int32_t  _pad_off;
	int64_t  aio_offset;
	uint32_t aio_buf;
	uint32_t aio_nbytes;
	int32_t  aio_reqprio;
	struct sigevent32_439 aio_sigevent;
	int32_t  aio_lio_opcode;
	int32_t  _pad_end;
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
extern int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz);
extern int xsys_proc_setthreadname(const char *name);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_kqueue(void);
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
extern void xsys_workloop_set_handler(uint32_t cb_fn);
extern uint32_t xsys_workloop_event_count(void);
extern int xsys_kqueue_workloop_ctl(uint32_t cmd, uint64_t options, void *addr, uint32_t sz);
extern int xsys_kevent_id(uint64_t id, const void *changelist, int nchanges, void *eventlist, int nevents, void *data_out, uint32_t *data_avail, uint32_t flags);
extern int xsys_kevent_qos(int kq, const void *changelist, int nchanges, void *eventlist, int nevents, void *data_out, uint32_t *data_avail, uint32_t flags);
extern int xsys_necp_open(int flags);
extern int xsys_necp_client_action(int necp_fd, uint32_t action, void *client_id, uint32_t client_id_len, void *buf, uint32_t bufsz);
extern int xsys_preadv(int fd, const void *iov, int iovcnt, uint64_t offset);
extern int xsys_pwritev(int fd, const void *iov, int iovcnt, uint64_t offset);
extern int xsys_aio_return(void *aiocbp);
extern int xsys_aio_suspend(void *list, int nent, const void *ts);
extern int xsys_aio_error(void *aiocbp);
extern int xsys_aio_read(void *aiocbp);
extern int xsys_aio_write(void *aiocbp);
extern int xsys_lio_listio(int mode, void *list, int nent, void *sigp);
extern int xsys_file_open439(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_file_unlink439(const char *path);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor439 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;
static volatile uint32_t g_wl_seen_mask = 0u;
static volatile uint32_t g_wl_upflag_ok = 0u;

__attribute__((constructor))
static void wlnecp439_ctor(void) {
	g_ctor439 = xsys_step_order(2u);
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

static void x_copy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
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
static void wl_kevent_upcall(const struct kevent_qos439 *ev, uint32_t upflags) {
	if ((upflags & 0x00480000u /* WQ_FLAG_THREAD_WORKLOOP | WQ_FLAG_THREAD_KEVENT */) == 0x00480000u) {
		atomic_or32(&g_wl_upflag_ok, 1u);
	}
	if (ev->filter == -10 && ev->ident == 0x4391ull && ev->udata == 0x4390cafe11112222ull) {
		atomic_or32(&g_wl_seen_mask, 1u);
	}
	if (ev->filter == -7 && ev->ident == 0x4392ull && ev->udata == 0x4390cafe33334444ull) {
		atomic_or32(&g_wl_seen_mask, 2u);
	}
}

__attribute__((used, noinline))
static void wq_wl_necp_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	uint32_t val = fn ? call_plug2(fn, 0x4390u + slot, 0x8800u ^ (slot << 4)) : 0u;
	atomic_xor32(&g_plug_xor, val);
	atomic_or32(&g_done_mask, (1u << slot));
}

static uint32_t necp_put_tlv(uint8_t *buf, uint32_t off, uint8_t type, const void *val, uint32_t len) {
	buf[off + 0u] = type;
	buf[off + 1u] = (uint8_t)(len & 0xffu);
	buf[off + 2u] = (uint8_t)((len >> 8) & 0xffu);
	buf[off + 3u] = (uint8_t)((len >> 16) & 0xffu);
	buf[off + 4u] = (uint8_t)((len >> 24) & 0xffu);
	x_copy(&buf[off + 5u], val, len);
	return off + 5u + len;
}

int main(int argc, char **argv) {
	if (g_ctor439 != 3u || xsys_step_order(3u) != 4u) return 0xd1;
	if (argc != 2 || !x_streq(argv[1], "--wlnecp-439")) return 0xd1;
	if (xsys_proc_setthreadname("wl.necp.aio.439") != 0) return 0xd1;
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

	/* 2. Part A: Dynamic Kernel Workloop (SYS_kqueue_workloop_ctl = 530 + kevent_id = 375 + kevent_qos = 374) */
	xsys_workloop_set_handler((uint32_t)&wl_kevent_upcall);
	uint64_t wl_id = 0x43900001deadbeefull;
	struct kq_wl_params439 wlp;
	x_zero(&wlp, sizeof(wlp));
	wlp.kqwlp_version = (int32_t)sizeof(wlp);
	wlp.kqwlp_flags = 1; /* KQ_WORKLOOP_CREATE_SCHED_PRI */
	wlp.kqwlp_id = wl_id;
	wlp.kqwlp_sched_pri = 47;
	if (xsys_kqueue_workloop_ctl(1u /* CREATE */, 0ull, &wlp, sizeof(wlp)) != 0) return 0xd3;

	/* Verify PROC_PIDLISTDYNKQUEUES (call=2, flavor=27) & PROC_INFO_CALL_PIDDYNKQUEUEINFO (call=13, flavor=0) */
	uint64_t dq_ids[8];
	x_zero(dq_ids, sizeof(dq_ids));
	int dq_cnt = xsys_proc_info(2, self_pid, 27u /* PROC_PIDLISTDYNKQUEUES */, 0u, 0u, dq_ids, sizeof(dq_ids));
	if (dq_cnt < 1) return 0xd4;
	int saw_wl = 0;
	for (int i = 0; i < dq_cnt && i < 8; i++) {
		if (dq_ids[i] == wl_id) saw_wl = 1;
	}
	if (!saw_wl) return 0xd4;

	uint8_t kqdi[208];
	x_zero(kqdi, sizeof(kqdi));
	if (xsys_proc_info(13 /* PIDDYNKQUEUEINFO */, self_pid, 0u /* INFO */, (uint32_t)wl_id, (uint32_t)(wl_id >> 32), kqdi, sizeof(kqdi)) != 208) return 0xd4;
	uint32_t kq_state = *(const uint32_t *)&kqdi[136];
	uint8_t  kq_pri   = kqdi[169];
	if ((kq_state & 0x80u /* KQ_WORKLOOP */) == 0u || kq_pri != 47u) return 0xd4;

	/* Arm EVFILT_USER (-10) & EVFILT_TIMER (-7) on wl_id via 9-word SYS_kevent_id (375) */
	struct kevent_qos439 kev_reg[2];
	x_zero(kev_reg, sizeof(kev_reg));
	kev_reg[0].ident  = 0x4391ull;
	kev_reg[0].filter = -10; /* EVFILT_USER */
	kev_reg[0].flags  = 0x0025u; /* EV_ADD | EV_ENABLE | EV_CLEAR */
	kev_reg[0].qos    = 0x000010ff; /* USER_INITIATED */
	kev_reg[0].udata  = 0x4390cafe11112222ull;

	kev_reg[1].ident  = 0x4392ull;
	kev_reg[1].filter = -7; /* EVFILT_TIMER */
	kev_reg[1].flags  = 0x0015u; /* EV_ADD | EV_ENABLE | EV_ONESHOT */
	kev_reg[1].qos    = 0x000010ff;
	kev_reg[1].udata  = 0x4390cafe33334444ull;
	kev_reg[1].data   = 2ll; /* 2 ms */

	if (xsys_kevent_id(wl_id, kev_reg, 2, 0, 0, 0, 0, 0x20400u /* WORKLOOP | MUST_EXIST */) != 0) return 0xd5;

	/* Trigger EVFILT_USER -> kernel automatically wakes KQWORKLOOP servicer thread & delivers stack kevents! */
	struct kevent_qos439 kev_trig;
	x_zero(&kev_trig, sizeof(kev_trig));
	kev_trig.ident  = 0x4391ull;
	kev_trig.filter = -10;
	kev_trig.qos    = 0x000010ff;
	kev_trig.udata  = 0x4390cafe11112222ull;
	kev_trig.fflags = 0x01000000u; /* NOTE_TRIGGER */
	if (xsys_kevent_id(wl_id, &kev_trig, 1, 0, 0, 0, 0, 0x20400u) != 0) return 0xd5;

	for (uint32_t sp = 0u; sp < 500000u; sp++) {
		if (g_wl_seen_mask == 0x3u && g_wl_upflag_ok == 1u) break;
		xsys_swtch_pri();
	}
	if (g_wl_seen_mask != 0x3u || g_wl_upflag_ok != 1u || xsys_workloop_event_count() < 2u) return 0xd6;

	/* Also verify SYS_kevent_qos (374) on a regular kqueue fd */
	int kq_fd = xsys_kqueue();
	if (kq_fd < 0) return 0xd6;
	struct kevent_qos439 kfq_in, kfq_out;
	x_zero(&kfq_in, sizeof(kfq_in));
	x_zero(&kfq_out, sizeof(kfq_out));
	kfq_in.ident = 0x4399ull;
	kfq_in.filter = -10;
	kfq_in.flags = 0x0025u;
	kfq_in.qos = 0x000008ff;
	kfq_in.udata = 0x4399abcdull;
	if (xsys_kevent_qos(kq_fd, &kfq_in, 1, 0, 0, 0, 0, 0u) != 0) return 0xd6;
	kfq_in.flags = 0u;
	kfq_in.fflags = 0x01000000u;
	if (xsys_kevent_qos(kq_fd, &kfq_in, 1, &kfq_out, 1, 0, 0, 1u /* KEVENT_FLAG_IMMEDIATE */) != 1) return 0xd6;
	if (kfq_out.ident != 0x4399ull || kfq_out.udata != 0x4399abcdull) return 0xd6;
	xsys_close(kq_fd);

	/* 3. Part B: Darwin NECP Kernel Network Policy & Routing Engine (SYS_necp_open = 501, SYS_necp_client_action = 502) */
	int nfd = xsys_necp_open(0);
	int obs_fd = xsys_necp_open(1 /* NECP_OPEN_FLAG_OBSERVER */);
	if (nfd < 0 || obs_fd < 0) return 0xd7;

	uint8_t nparams[128];
	x_zero(nparams, sizeof(nparams));
	uint32_t noff = 0u;
	const char dom[] = "xnu439.local";
	const char ifn[] = "lo0";
	uint16_t ip_proto = 6u; /* IPPROTO_TCP */
 uint8_t raddr[29];
 x_zero(raddr, sizeof(raddr));
 raddr[0] = 32u; /* prefix */
 raddr[1] = 16u; /* sin_len */
 raddr[2] = 2u; /* AF_INET */
 raddr[3] = 0x30u; raddr[4] = 0x97u; /* port 12439 */
 raddr[5] = 127u; raddr[8] = 1u; /* 127.0.0.1 */
	noff = necp_put_tlv(nparams, noff, 3u  /* DOMAIN */, dom, 13u);
	noff = necp_put_tlv(nparams, noff, 9u  /* BOUND_INTERFACE */, ifn, 4u);
	noff = necp_put_tlv(nparams, noff, 11u /* IP_PROTOCOL */, &ip_proto, 2u);
	noff = necp_put_tlv(nparams, noff, 13u /* REMOTE_ADDR */, raddr, sizeof(raddr));

	uint8_t client_uuid[16];
	x_zero(client_uuid, sizeof(client_uuid));
	if (xsys_necp_client_action(nfd, 1u /* ADD */, client_uuid, 16u, nparams, noff) != 0) return 0xd8;
	int uuid_nonzero = 0;
	for (uint32_t i = 0u; i < 16u; i++) if (client_uuid[i] != 0u) uuid_nonzero = 1;
	if (!uuid_nonzero) return 0xd8;

	uint8_t cp_buf[128];
	x_zero(cp_buf, sizeof(cp_buf));
	int cp_len = xsys_necp_client_action(nfd, 3u /* COPY_PARAMETERS */, client_uuid, 16u, cp_buf, sizeof(cp_buf));
	if (cp_len != (int)noff || !x_memeq(cp_buf, nparams, noff)) return 0xd8;

	struct { uint32_t count; uint8_t uuids[8][16]; } clist;
	x_zero(&clist, sizeof(clist));
	clist.count = 8u;
	if (xsys_necp_client_action(obs_fd, 5u /* COPY_LIST */, 0, 0u, &clist, sizeof(clist)) != 0 || clist.count < 1u) return 0xd9;
	int found_uuid = 0;
	for (uint32_t i = 0u; i < clist.count && i < 8u; i++) {
		if (x_memeq(clist.uuids[i], client_uuid, 16u)) found_uuid = 1;
	}
	if (!found_uuid) return 0xd9;

	uint8_t res_buf[256];
	x_zero(res_buf, sizeof(res_buf));
	int res_len = xsys_necp_client_action(nfd, 4u /* COPY_RESULT */, client_uuid, 16u, res_buf, sizeof(res_buf));
	if (res_len < 10) return 0xda;
	uint32_t necp_pol_res = 0xffffffffu, necp_if_idx = 0u, necp_rflags = 0u;
	uint32_t roff = 0u;
	while (roff + 5u <= (uint32_t)res_len) {
		uint8_t rt = res_buf[roff];
		uint32_t rl = (uint32_t)res_buf[roff + 1u] | ((uint32_t)res_buf[roff + 2u] << 8) |
		              ((uint32_t)res_buf[roff + 3u] << 16) | ((uint32_t)res_buf[roff + 4u] << 24);
		if (roff + 5u + rl > (uint32_t)res_len) break;
		if (rt == 2u /* POLICY_RESULT */ && rl == 4u) {
			x_copy(&necp_pol_res, &res_buf[roff + 5u], 4u);
		}
		if (rt == 5u /* INTERFACE_INDEX */ && rl == 4u) {
			x_copy(&necp_if_idx, &res_buf[roff + 5u], 4u);
		}
		if (rt == 7u /* FLAGS */ && rl == 4u) {
			x_copy(&necp_rflags, &res_buf[roff + 5u], 4u);
		}
		roff += 5u + rl;
	}
	if (necp_pol_res == 0xffffffffu || necp_pol_res == 3u /* DROP */ ||
	    necp_if_idx != 1u /* lo0 */ || (necp_rflags & 0x20u /* SATISFIED */) == 0u) return 0xda;

	uint32_t query_ifidx = 1u;
	uint8_t if_det[128];
	x_zero(if_det, sizeof(if_det));
	if (xsys_necp_client_action(nfd, 9u /* COPY_INTERFACE */, &query_ifidx, 4u, if_det, 116u) != 0) return 0xdb;
	uint32_t det_idx = *(const uint32_t *)&if_det[24];
	uint32_t det_mtu = *(const uint32_t *)&if_det[44];
	if (!x_memeq(if_det, "lo0", 3u) || det_idx != 1u || det_mtu != 16384u) return 0xdb;

	if (xsys_necp_client_action(nfd, 2u /* REMOVE */, client_uuid, 16u, 0, 0u) != 0) return 0xdb;
	xsys_close(obs_fd);
	xsys_close(nfd);

	/* 4. Part C: Vectored Positional I/O (pwritev 541 / preadv 540) + POSIX Kernel-Worker AIO (314..320) */
	const char *aio_path = "/tmp/aio_vec439.bin";
	(void)xsys_file_unlink439(aio_path);
	int afd = xsys_file_open439(aio_path, 0x0602u /* O_RDWR | O_CREAT | O_TRUNC */, 0644u);
	if (afd < 0) return 0xdc;

	const char seg0[16] = "VEC439_ALPHA_00!";
	const char seg1[16] = "VEC439_BRAVO_11!";
	const char seg2[16] = "VEC439_DELTA_22!";
	struct iovec32_439 wiov[3] = {
		{ (uint32_t)seg0, 16u },
		{ (uint32_t)seg1, 16u },
		{ (uint32_t)seg2, 16u },
	};
	if (xsys_pwritev(afd, wiov, 3, 64ull) != 48) return 0xdc;

	char rbuf_a[24], rbuf_b[24];
	x_zero(rbuf_a, sizeof(rbuf_a));
	x_zero(rbuf_b, sizeof(rbuf_b));
	struct iovec32_439 riov[2] = {
		{ (uint32_t)rbuf_a, 24u },
		{ (uint32_t)rbuf_b, 24u },
	};
	if (xsys_preadv(afd, riov, 2, 64ull) != 48) return 0xdc;
	if (!x_memeq(rbuf_a, "VEC439_ALPHA_00!VEC439_B", 24u) || !x_memeq(rbuf_b, "RAVO_11!VEC439_DELTA_22!", 24u)) return 0xdc;

	const char aio_wpayload[32] = "AIO439_KERNEL_ASYNC_WORKER_OK!!";
	char aio_rbuf[32];
	x_zero(aio_rbuf, sizeof(aio_rbuf));
	struct aiocb32_439 cb_w, cb_r;
	x_zero(&cb_w, sizeof(cb_w));
	cb_w.aio_fildes = afd;
	cb_w.aio_offset = 128ll;
	cb_w.aio_buf    = (uint32_t)aio_wpayload;
	cb_w.aio_nbytes = 32u;
	if (xsys_aio_write(&cb_w) != 0) return 0xdd;
	uint32_t wlist[1] = { (uint32_t)&cb_w };
	struct { int32_t tv_sec; int32_t tv_nsec; } ats = { 2, 0 };
	if (xsys_aio_suspend(wlist, 1, &ats) != 0) return 0xdd;
	if (xsys_aio_error(&cb_w) != 0 || xsys_aio_return(&cb_w) != 32) return 0xdd;

	x_zero(&cb_r, sizeof(cb_r));
	cb_r.aio_fildes = afd;
	cb_r.aio_offset = 128ll;
	cb_r.aio_buf    = (uint32_t)aio_rbuf;
	cb_r.aio_nbytes = 32u;
	if (xsys_aio_read(&cb_r) != 0) return 0xdd;
	uint32_t rlist[1] = { (uint32_t)&cb_r };
	if (xsys_aio_suspend(rlist, 1, &ats) != 0) return 0xdd;
	if (xsys_aio_error(&cb_r) != 0 || xsys_aio_return(&cb_r) != 32 || !x_memeq(aio_rbuf, aio_wpayload, 32u)) return 0xdd;

	/* Batched lio_listio (320, LIO_NOWAIT = 1) with concurrent write + read */
	const char lio_wdata[16] = "LIO439_BATCH_OK!";
	char lio_rdata[16];
	x_zero(lio_rdata, sizeof(lio_rdata));
	struct aiocb32_439 lcb[2];
	x_zero(lcb, sizeof(lcb));
	lcb[0].aio_fildes = afd;
	lcb[0].aio_offset = 192ll;
	lcb[0].aio_buf    = (uint32_t)lio_wdata;
	lcb[0].aio_nbytes = 16u;
	lcb[0].aio_lio_opcode = 2; /* LIO_WRITE */

	lcb[1].aio_fildes = afd;
	lcb[1].aio_offset = 64ll;
	lcb[1].aio_buf    = (uint32_t)lio_rdata;
	lcb[1].aio_nbytes = 16u;
	lcb[1].aio_lio_opcode = 1; /* LIO_READ */

	uint32_t lptrs[2] = { (uint32_t)&lcb[0], (uint32_t)&lcb[1] };
	if (xsys_lio_listio(1 /* LIO_NOWAIT */, lptrs, 2, 0) != 0) return 0xde;
	struct { int32_t tv_sec; int32_t tv_nsec; } ats_poll = { 0, 20000000 };
	for (int k = 0; k < 2; k++) {
		uint32_t one_p[1] = { lptrs[k] };
		for (uint32_t sp = 0u; sp < 20000u; sp++) {
			int ae = xsys_aio_error((void *)lptrs[k]);
			if (ae == 0) break;
			(void)xsys_aio_suspend(one_p, 1, &ats_poll);
		}
		if (xsys_aio_error((void *)lptrs[k]) != 0 || xsys_aio_return((void *)lptrs[k]) != 16) return 0xde;
	}
	if (!x_memeq(lio_rdata, seg0, 16u)) return 0xde;
	xsys_close(afd);
	(void)xsys_file_unlink439(aio_path);

	/* 5. Publish guarded service port (0x4390beef) & live wl_id to supervisor so supervisor cross-process inspects kqworkloop */
	uint32_t gport = 0u, bs = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4390beefu, 0u, &gport) != 0 || gport == 0u) return 0xdf;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xdf;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1; uint16_t sp_pad2; uint8_t sp_disp, sp_type;
		uint32_t srv_pid;
		uint64_t wl_id;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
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
	reg_msg.id = 0x4391;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 19u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	reg_msg.wl_id = wl_id;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xdf;
	xsys_mach_port_dealloc(tk, bs);

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xe0;
	if (req_msg.id != 0x4392 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504339u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) return 0xe0;
	uint32_t reply_port = req_msg.remote;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	uint64_t exp_pri = 0ull;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 || vt != 2u || op_len != 11u || !x_memeq(op_ptr, "wl_necp_aio", 11u)) return 0xe0;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "wl_pri", &vt, &exp_pri, 0, 0) != 0 || vt != 1u || exp_pri != 47ull) return 0xe0;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 || vt != 3u || tk_len != 8u || !x_memeq(tk_ptr, "WLNECP39", 8u)) return 0xe0;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* Delete remaining EVFILT_USER knote & destroy dynamic workloop cleanly via KQ_WORKLOOP_DESTROY (2) */
	xsys_workloop_set_handler(0u);
	struct kevent_qos439 kev_del;
	x_zero(&kev_del, sizeof(kev_del));
	kev_del.ident  = 0x4391ull;
	kev_del.filter = -10;
	kev_del.flags  = 0x0002u; /* EV_DELETE */
	if (xsys_kevent_id(wl_id, &kev_del, 1, 0, 0, 0, 0, 0x20400u) != 0) return 0xe1;
	if (xsys_kqueue_workloop_ctl(2u /* DESTROY */, 0ull, &wlp, sizeof(wlp)) != 0) return 0xe1;

	/* 6. Run 4-core GCD burst, compact libplug433.dylib via dlclose() (4 -> 3), render ST7789 band 168..192 */
	uint32_t wfn = (uint32_t)&wq_wl_necp_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xe1;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xe1;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe1;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(168u, 192u, 0x07f3u /* Emerald Teal */, &fb_hash) != 0) return 0xe1;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe2;
	struct xcf_kv439 kvs[6] = {
		{ "status",   2u, 0ull,                 "WL439",    5u },
		{ "wq_xor",   1u, (uint64_t)g_plug_xor, 0,          0u },
		{ "wl_evcnt", 1u, (uint64_t)xsys_workloop_event_count(), 0, 0u },
		{ "necp_if",  1u, (uint64_t)necp_if_idx, 0,         0u },
		{ "aio_bytes",1u, 96ull,                0,          0u },
		{ "digest",   3u, 0ull,                 "WLNECP39", 8u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 6u);
	if (bp_len <= 40) return 0xe2;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4393;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504339u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe2;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4394) return 0xe2;

	if (xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4390beefu, 0u) != 0) return 0xe2;
	return 0x73;
}
