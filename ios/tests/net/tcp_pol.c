/*
 * Milestone #462: userland/apps/tcp_pol.c (/tmp/tcp_pol462, armv7k MH_PIE, 0 blx, exit 0x8b)
 * 1. Mach Task QoS / Category / Policy-State Engine (MIG 3420 task_policy_set & 3421 task_policy_get
 *    across TASK_CATEGORY_POLICY, TASK_BASE_QOS_POLICY, TASK_OVERRIDE_QOS_POLICY, TASK_POLICY_STATE) &
 *    iOS Process Lifecycle + Delegated Socket Defuncting (SYS_pid_suspend=433, SYS_pid_resume=434,
 *    SYS_pid_shutdown_sockets=436, SYS_socket_delegate=450, SO_DEFUNCTOK/SO_ISDEFUNCT on fork child EXIT:00000052)
 * 2. Mach IPC Space Introspection, 64-Bit Port Context, Sequence Number + Non-Destructive Queue Peek &
 *    Atomic Guard Rotation (MIG 3235 mach_port_space_basic_info, 3229 set_context, 3228 get_context,
 *    3216 set_seqno, 3209 mach_port_peek, 3238 mach_port_swap_guard)
 * 3. Dual-Stack Loopback TCP Transport Telemetry (TCP_CONNECTION_INFO=0x106 112 B, TCP_NOTSENT_LOWAT=0x201 +
 *    kqueue EVFILT_WRITE), Non-POSIX Post-Shutdown Socket Option Unlock (SO_NP_EXTENSIONS=0x1083 SONPX_SETOPTSHUT),
 *    System Transfer QoS Classifier (SYS_net_qos_guideline=525), & PF_ROUTE NET_RT_IFLIST2 64-Bit Interface Walk
 * 4. Directory-Relative Structured Attribute Engine (SYS_setattrlistat=524 & SYS_getattrlistat=476) +
 *    UF_IMMUTABLE Enforcement on mockfs
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric Violet-Indigo Band 252..274 (0x999f) + XPC1 "TP462"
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
struct mig_hdr462 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct sockaddr_in462 {
	uint8_t  sin_len, sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t  sin_zero[8];
};

struct sockaddr_in6_462 {
	uint8_t  sin6_len, sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t  sin6_addr[16];
	uint32_t sin6_scope_id;
};
#pragma pack(pop)

struct tcp_conn_info462 {
	uint8_t  tcpi_state;
	uint8_t  tcpi_snd_wscale;
	uint8_t  tcpi_rcv_wscale;
	uint8_t  pad1;
	uint32_t tcpi_options;
	uint32_t tcpi_flags;
	uint32_t tcpi_rto;
	uint32_t tcpi_maxseg;
	uint32_t tcpi_snd_ssthresh;
	uint32_t tcpi_snd_cwnd;
	uint32_t tcpi_snd_wnd;
	uint32_t tcpi_snd_sbbytes;
	uint32_t tcpi_rcv_wnd;
	uint32_t tcpi_rttcur;
	uint32_t tcpi_srtt;
	uint32_t tcpi_rttvar;
	uint32_t tcpi_tfo_bits;
	uint64_t tcpi_txpackets __attribute__((aligned(8)));
	uint64_t tcpi_txbytes __attribute__((aligned(8)));
	uint64_t tcpi_txretransmitbytes __attribute__((aligned(8)));
	uint64_t tcpi_rxpackets __attribute__((aligned(8)));
	uint64_t tcpi_rxbytes __attribute__((aligned(8)));
	uint64_t tcpi_rxoutoforderbytes __attribute__((aligned(8)));
	uint64_t tcpi_txretransmitpackets __attribute__((aligned(8)));
};

#pragma pack(push, 4)

struct so_np_ext462 {
	uint32_t npx_flags;
	uint32_t npx_mask;
};

struct net_qos_param462 {
	uint64_t nq_transfer_size;
	uint32_t nq_bits;
	uint32_t nq_unused;
};

struct kevent64_462 {
	uint64_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t  data;
	uint64_t udata;
	uint64_t ext[2];
};

struct timespec32_462 {
	uint32_t tv_sec;
	uint32_t tv_nsec;
};

struct attrlist462 {
	uint16_t bitmapcount;
	uint16_t reserved;
	uint32_t commonattr;
	uint32_t volattr;
	uint32_t dirattr;
	uint32_t fileattr;
	uint32_t forkattr;
};

struct cf_kv462 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_reply_port441(void);
extern int xsys_task_for_pid441(uint32_t tport, int32_t pid, uint32_t *out_t);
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
extern int xsys_kqueue(void);
extern int xsys_kevent64(int kq, const void *chg, int nchg, void *ev, int nev, uint32_t flags, const void *timeout);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_minherit448(uint32_t addr, uint32_t len, int inherit);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_sysctl444(const int *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_listen451(int s, int backlog);
extern int xsys_accept451(int s, void *addr, uint32_t *alen);
extern int xsys_getsockname451(int s, void *addr, uint32_t *alen);
extern int xsys_shutdown448(int s, int how);
extern int xsys_send448(int s, const void *buf, uint32_t len, int flags);
extern int xsys_recv448(int s, void *buf, uint32_t len, int flags);

extern int xsys_fchmodat446(int dfd, const char *path, int mode, int flag);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);

extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern void xsys_exit453(int code);

extern int xsys_pid_suspend462(int pid);
extern int xsys_pid_resume462(int pid);
extern int xsys_pid_shutdown_sockets462(int pid, int level);
extern int xsys_socket_delegate462(int dom, int type, int proto, int epid);
extern int xsys_getattrlistat462(int dfd, const char *path, const void *alist, void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_setattrlistat462(int dfd, const char *path, const void *alist, const void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_net_qos_guideline462(const void *param, uint32_t param_len);

static volatile uint32_t g_ctor462 = 0u;
__attribute__((constructor, used))
static void tcppol462_ctor(void) {
	g_ctor462 = xsys_step_order(2u) + 0x46200000u;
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

static void x_zero(void *p, uint32_t n) { memset(p, 0, n); }

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a;
	const uint8_t *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a != *b) return 0; a++; b++; }
	return (*a == 0 && *b == 0);
}

static uint16_t bswap16_462(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static uint32_t bswap32_462(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static void atomic_or462(volatile uint32_t *p, uint32_t bits) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(p) : "memory");
		next = old | bits;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(p), "r"(next) : "memory");
	} while (st != 0u);
}

/* Pure ARM indirect call without blx r* */
static __attribute__((noinline)) uint32_t call_plug_u32x2_462(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile(
		"adr lr, 1f\n\t"
		"bx r12\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "lr", "memory", "cc"
	);
	return r0;
}

static int mig_rpc462(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rp, int32_t exp_id) {
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rp, 3000u) != 0) return -2;
	const struct mig_hdr462 *rh = (const struct mig_hdr462 *)rep;
	if (rh->id != exp_id) return -3;
	return 0;
}

/* MIG 3420: task_policy_set */
static int mig_task_policy_set462(uint32_t tport, uint32_t rp, uint32_t flavor, const uint32_t *words, uint32_t cnt) {
	if (cnt > 16u) return -1;
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t flavor, cnt; uint32_t w[16]; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	uint32_t ssz = 40u + 4u * cnt;
	req.h.bits = 19u | (21u << 8); req.h.size = ssz; req.h.remote = tport; req.h.local = rp; req.h.id = 3420;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = cnt;
	for (uint32_t i = 0u; i < cnt; i++) req.w[i] = words[i];
	if (mig_rpc462(&req, ssz, &rep, sizeof(rep), rp, 3520) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3421: task_policy_get */
static int mig_task_policy_get462(uint32_t tport, uint32_t rp, uint32_t flavor, uint32_t req_cnt, uint32_t in_def, uint32_t *out_w, uint32_t *out_cnt, uint32_t *out_def) {
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t flavor, cnt, get_def; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint32_t w[17]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 44u; req.h.remote = tport; req.h.local = rp; req.h.id = 3421;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = req_cnt; req.get_def = in_def;
	if (mig_rpc462(&req, 44u, &rep, sizeof(rep), rp, 3521) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	if (rep.cnt > 16u) return -2;
	for (uint32_t i = 0u; i < rep.cnt; i++) out_w[i] = rep.w[i];
	if (out_cnt) *out_cnt = rep.cnt;
	if (out_def) *out_def = rep.w[rep.cnt];
	return 0;
}

/* MIG 3235: mach_port_space_basic_info */
static int mig_port_space_basic462(uint32_t tk, uint32_t rp, uint32_t out_info[6]) {
	#pragma pack(push, 4)
	struct mig_hdr462 req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint32_t info[6]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8); req.size = 24u; req.remote = tk; req.local = rp; req.id = 3235;
	if (mig_rpc462(&req, 24u, &rep, sizeof(rep), rp, 3335) != 0 || rep.rc != 0) return -1;
	for (uint32_t i = 0u; i < 6u; i++) out_info[i] = rep.info[i];
	return 0;
}

/* MIG 3229: mach_port_set_context (32-bit armv7k mach_vm_address_t = 4B -> 40B request) */
static int mig_port_set_ctx462(uint32_t tk, uint32_t rp, uint32_t name, uint32_t ctx) {
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t name; uint32_t ctx; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 40u; req.h.remote = tk; req.h.local = rp; req.h.id = 3229;
	req.ndr[1] = 1u; req.name = name; req.ctx = ctx;
	if (mig_rpc462(&req, 40u, &rep, sizeof(rep), rp, 3329) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3228: mach_port_get_context_from_user (32-bit armv7k mach_vm_address_t = 4B) */
static int mig_port_get_ctx462(uint32_t tk, uint32_t rp, uint32_t name, uint32_t *out_ctx) {
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t name; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint32_t ctx; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 36u; req.h.remote = tk; req.h.local = rp; req.h.id = 3228;
	req.ndr[1] = 1u; req.name = name;
	if (mig_rpc462(&req, 36u, &rep, sizeof(rep), rp, 3328) != 0 || rep.rc != 0) return -1;
	*out_ctx = rep.ctx;
	return 0;
}

/* MIG 3216: mach_port_set_seqno */
static int mig_port_set_seqno462(uint32_t tk, uint32_t rp, uint32_t name, uint32_t seqno) {
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t name, seqno; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 40u; req.h.remote = tk; req.h.local = rp; req.h.id = 3216;
	req.ndr[1] = 1u; req.name = name; req.seqno = seqno;
	if (mig_rpc462(&req, 40u, &rep, sizeof(rep), rp, 3316) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3209: mach_port_peek */
static int mig_port_peek462(uint32_t tk, uint32_t rp, uint32_t name, uint32_t *inout_seq, uint32_t *out_sz, int32_t *out_id) {
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t name, tr_type, req_seq, tr_cnt; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint32_t seqno, msg_sz; int32_t msg_id; uint32_t tr_cnt; uint8_t tr_buf[68]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 48u; req.h.remote = tk; req.h.local = rp; req.h.id = 3209;
	req.ndr[1] = 1u; req.name = name; req.tr_type = 0u /* MACH_MSG_TRAILER_FORMAT_0 */;
	req.req_seq = *inout_seq; req.tr_cnt = 68u;
	if (mig_rpc462(&req, 48u, &rep, sizeof(rep), rp, 3309) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	*inout_seq = rep.seqno;
	*out_sz = rep.msg_sz;
	*out_id = rep.msg_id;
	return 0;
}

/* MIG 3238: mach_port_swap_guard */
static int mig_port_swap_guard462(uint32_t tk, uint32_t rp, uint32_t name, uint64_t old_g, uint64_t new_g) {
	#pragma pack(push, 4)
	struct { struct mig_hdr462 h; uint32_t ndr[2]; uint32_t name; uint64_t old_g, new_g; } req;
	struct { struct mig_hdr462 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 52u; req.h.remote = tk; req.h.local = rp; req.h.id = 3238;
	req.ndr[1] = 1u; req.name = name; req.old_g = old_g; req.new_g = new_g;
	if (mig_rpc462(&req, 52u, &rep, sizeof(rep), rp, 3338) != 0) return -1;
	return (int)rep.rc;
}

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static void wq_worker462(uint32_t slot) {
	if (slot >= 4u) return;
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4620u + slot;
	uint32_t b = 0xd462u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_462(fn, a, b);
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
	} while (st != 0u);
	atomic_or462(&g_done_mask, (1u << slot));
}

int main(int argc, char **argv) {
	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (g_ctor462 != 0x46200003u || self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;
	if (argc < 2 || !x_streq(argv[1], "--tcppol-462")) return 0xd0;

	/* === 1. Mach Task QoS / Category / Policy-State Engine (3420/3421) & iOS Process Lifecycle + Delegated Socket Defuncting === */
	uint32_t fg_role = 1u /* TASK_FOREGROUND_APPLICATION */;
	if (xsys_pid_suspend462(0) != -1 /* -EPERM */ ||
	    mig_task_policy_set462(tk, rp, 1u /* TASK_CATEGORY_POLICY */, &fg_role, 1u) != 4 /* KERN_INVALID_ARGUMENT */) {
		return 0xd1;
	}

	uint32_t base_qos[2] = { 0x00ff0002u /* LATENCY_TIER_1 */, 0x00fe0003u /* THROUGHPUT_TIER_2 */ };
	uint32_t ovr_qos[2]  = { 0x00ff0001u /* LATENCY_TIER_0 */, 0x00fe0001u /* THROUGHPUT_TIER_0 */ };
	uint32_t clr_qos[2]  = { 0u, 0u };
	uint32_t pol_w[16], pol_cnt = 0u, pol_def = 0u;
	x_zero(pol_w, sizeof(pol_w));
	if (mig_task_policy_set462(tk, rp, 8u /* TASK_BASE_QOS_POLICY */, base_qos, 2u) != 0 ||
	    mig_task_policy_get462(tk, rp, 8u, 2u, 0u, pol_w, &pol_cnt, &pol_def) != 0 ||
	    pol_cnt != 2u || pol_def != 0u || pol_w[0] != 0x00ff0002u || pol_w[1] != 0x00fe0003u ||
	    mig_task_policy_get462(tk, rp, 8u, 2u, 1u, pol_w, &pol_cnt, &pol_def) != 0 ||
	    pol_def != 1u || pol_w[0] != 0u || pol_w[1] != 0u ||
	    mig_task_policy_set462(tk, rp, 9u /* TASK_OVERRIDE_QOS_POLICY */, ovr_qos, 2u) != 0 ||
	    mig_task_policy_get462(tk, rp, 9u, 2u, 0u, pol_w, &pol_cnt, &pol_def) != 0 ||
	    pol_w[0] != 0x00ff0001u || pol_w[1] != 0x00fe0001u ||
	    mig_task_policy_set462(tk, rp, 9u, clr_qos, 2u) != 0) {
		return 0xd1;
	}

	int l_s = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 6 /* IPPROTO_TCP */);
	if (l_s < 0) return 0xd1;
	uint32_t one = 1u, l_alen = 16u;
	(void)xsys_setsockopt443(l_s, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
	struct sockaddr_in462 l_addr;
	x_zero(&l_addr, sizeof(l_addr));
	l_addr.sin_len = 16u; l_addr.sin_family = 2u; l_addr.sin_port = 0u;
	l_addr.sin_addr = bswap32_462(0x7f000001u);
	if (xsys_bind442(l_s, &l_addr, 16u) != 0 ||
	    xsys_listen451(l_s, 4) != 0 ||
	    xsys_getsockname451(l_s, &l_addr, &l_alen) != 0 || l_addr.sin_port == 0u) {
		xsys_close(l_s);
		return 0xd1;
	}

	uint32_t sh_va = 0u;
	if (xsys_vm_allocate(tk, &sh_va, 4096u) != 0 || sh_va == 0u) { xsys_close(l_s); return 0xd1; }
	x_zero((void *)sh_va, 4096u);
	if (xsys_minherit448(sh_va, 4096u, 0 /* VM_INHERIT_SHARE */) != 0) { xsys_close(l_s); return 0xd1; }
	volatile uint32_t *shm = (volatile uint32_t *)sh_va;

	int32_t is_child = 0;
	int fpid = xsys_fork_pair453(&is_child);
	if (fpid < 0) { xsys_close(l_s); return 0xd1; }
	if (is_child) {
		xsys_close(l_s);
		int cs = xsys_socket442(2, 1, 6);
		if (cs < 0 || xsys_connect443(cs, &l_addr, 16u) != 0) xsys_exit453(0xe1);
		shm[0] = 0x46201111u;
		__asm__ volatile("dmb ish" ::: "memory");
		while (shm[2] == 0u) {
			shm[1] = shm[1] + 1u;
			__asm__ volatile("dmb ish" ::: "memory");
			xsys_swtch_pri();
		}
		uint32_t c_def = 0u, ol = 4u;
		(void)xsys_getsockopt450(cs, 0xffff, 0x1101 /* SO_ISDEFUNCT */, &c_def, &ol);
		shm[3] = (c_def != 0u) ? 1u : 0u;
		__asm__ volatile("dmb ish" ::: "memory");
		xsys_close(cs);
		xsys_exit453(0x52);
	}

	for (uint32_t sp = 0u; sp < 500000u && shm[0] != 0x46201111u; sp++) xsys_swtch_pri();
	if (shm[0] != 0x46201111u) { xsys_close(l_s); return 0xd1; }
	struct sockaddr_in462 p_peer;
	uint32_t p_plen = 16u;
	int a_child = xsys_accept451(l_s, &p_peer, &p_plen);
	int del_s = xsys_socket_delegate462(2, 1, 6, fpid);
	int a_del = -1;
	if (del_s >= 0 && xsys_connect443(del_s, &l_addr, 16u) == 0) {
		p_plen = 16u;
		a_del = xsys_accept451(l_s, &p_peer, &p_plen);
	}
	uint32_t def_ok = 0u, def_before = 1u, opt4 = 4u;
	if (a_child < 0 || del_s < 0 || a_del < 0 ||
	    xsys_getsockopt450(del_s, 0xffff, 0x1100 /* SO_DEFUNCTOK */, &def_ok, &opt4) != 0 || def_ok != 1u ||
	    xsys_getsockopt450(del_s, 0xffff, 0x1101 /* SO_ISDEFUNCT */, &def_before, &opt4) != 0 || def_before != 0u) {
		return 0xd1;
	}

	uint32_t c_ctrl = 0u, bg_role = 2u /* TASK_BACKGROUND_APPLICATION */;
	if (xsys_task_for_pid441(tk, fpid, &c_ctrl) != 0 || c_ctrl == 0u) return 0xd1;
	if (mig_task_policy_set462(c_ctrl, rp, 1u /* TASK_CATEGORY_POLICY */, &fg_role, 1u) != 0 ||
	    mig_task_policy_set462(c_ctrl, rp, 1u, &bg_role, 1u) != 0 ||
	    mig_task_policy_get462(c_ctrl, rp, 1u, 1u, 0u, pol_w, &pol_cnt, &pol_def) != 0 ||
	    pol_cnt != 1u || pol_w[0] != 2u) {
		return 0xd1;
	}

	/* Freeze child via SYS_pid_suspend (433), inspect TASK_POLICY_STATE (4) TASK_IS_PIDSUSPENDED (0x10) */
	if (xsys_pid_suspend462(fpid) != 0) return 0xd1;
	for (uint32_t sp = 0u; sp < 16u; sp++) xsys_swtch_pri();
	uint32_t snap_cnt = shm[1];
	for (uint32_t sp = 0u; sp < 64u; sp++) xsys_swtch_pri();
	x_zero(pol_w, sizeof(pol_w));
	if (shm[1] != snap_cnt ||
	    mig_task_policy_get462(c_ctrl, rp, 4u /* TASK_POLICY_STATE */, 16u, 0u, pol_w, &pol_cnt, &pol_def) != 0 ||
	    pol_cnt != 16u || (pol_w[8] & 0x10u /* TASK_IS_PIDSUSPENDED */) == 0u) {
		(void)xsys_pid_resume462(fpid);
		return 0xd1;
	}

	/* Defunct both child-owned & parent-delegated sockets via SYS_pid_shutdown_sockets (436) */
	uint32_t def_after = 0u;
	opt4 = 4u;
	if (xsys_pid_shutdown_sockets462(fpid, 99) != -22 /* -EINVAL */ ||
	    xsys_pid_shutdown_sockets462(fpid, 2 /* SHUTDOWN_SOCKET_LEVEL_DISCONNECT_ALL */) != 0 ||
	    xsys_getsockopt450(del_s, 0xffff, 0x1101 /* SO_ISDEFUNCT */, &def_after, &opt4) != 0 || def_after == 0u) {
		(void)xsys_pid_resume462(fpid);
		return 0xd1;
	}

	/* Resume child via SYS_pid_resume (434) & confirm TASK_IS_PIDSUSPENDED cleared */
	if (xsys_pid_resume462(fpid) != 0) return 0xd1;
	x_zero(pol_w, sizeof(pol_w));
	if (mig_task_policy_get462(c_ctrl, rp, 4u, 16u, 0u, pol_w, &pol_cnt, &pol_def) != 0 ||
	    (pol_w[8] & 0x10u) != 0u) return 0xd1;
	for (uint32_t sp = 0u; sp < 500000u && shm[1] == snap_cnt; sp++) xsys_swtch_pri();
	if (shm[1] == snap_cnt) return 0xd1;

	shm[2] = 1u;
	__asm__ volatile("dmb ish" ::: "memory");
	int wst = 0;
	if (xsys_wait4_453(fpid, &wst, 0) != fpid || ((wst >> 8) & 0xff) != 0x52 || shm[3] != 1u) return 0xd1;
	uint32_t defunct_both = (def_after != 0u && shm[3] == 1u) ? 3u : 0u;

	xsys_close(a_del);
	xsys_close(del_s);
	xsys_close(a_child);
	xsys_close(l_s);
	(void)xsys_mach_port_dealloc(tk, c_ctrl);
	(void)xsys_vm_deallocate(tk, sh_va, 4096u);

	/* === 2. Mach IPC Space Introspection, 64-Bit Context, Queue Peek & Atomic Guard Rotation (3235/3229/3228/3216/3209/3238) === */
	uint32_t sp_b0[6], sp_b1[6], sp_b2[6];
	x_zero(sp_b0, sizeof(sp_b0)); x_zero(sp_b1, sizeof(sp_b1)); x_zero(sp_b2, sizeof(sp_b2));
	if (mig_port_space_basic462(tk, rp, sp_b0) != 0 || sp_b0[1] == 0u || sp_b0[3] == 0u) return 0xd2;

	uint32_t qport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* MPO_QLIMIT|MPO_INSERT_SEND_RIGHT */, 8u, 0u, 0u, &qport) != 0 || qport == 0u) return 0xd2;
	if (mig_port_space_basic462(tk, rp, sp_b1) != 0 || sp_b1[3] != sp_b0[3] + 1u) return 0xd2;

	uint32_t rd_ctx = 0u;
	if (mig_port_set_ctx462(tk, rp, qport, 0x4620cafeu) != 0 ||
	    mig_port_get_ctx462(tk, rp, qport, &rd_ctx) != 0 ||
	    rd_ctx != 0x4620cafeu ||
	    mig_port_set_seqno462(tk, rp, qport, 0x462u) != 0) {
		return 0xd2;
	}

	struct { struct mig_hdr462 h; uint32_t v0; } m1;
	struct { struct mig_hdr462 h; uint32_t v0, v1; } m2;
	x_zero(&m1, sizeof(m1)); x_zero(&m2, sizeof(m2));
	m1.h.bits = 19u; m1.h.size = 28u; m1.h.remote = qport; m1.h.id = 0x462a; m1.v0 = 0x1111462au;
	m2.h.bits = 19u; m2.h.size = 32u; m2.h.remote = qport; m2.h.id = 0x462b; m2.v0 = 0x2222462bu; m2.v1 = 0x3333462bu;
	if (xsys_mach_msg(&m1, 1u, 28u, 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&m2, 1u, 32u, 0u, 0u, 0u) != 0) return 0xd2;

	uint32_t pseq1 = 0u, psz1 = 0u, pseq2 = 0u, psz2 = 0u;
	int32_t pid1 = 0, pid2 = 0;
	if (mig_port_peek462(tk, rp, qport, &pseq1, &psz1, &pid1) != 0 || pid1 != 0x462a || psz1 != 28u) return 0xd2;
	pseq2 = pseq1 + 1u;
	if (mig_port_peek462(tk, rp, qport, &pseq2, &psz2, &pid2) != 0 || pseq2 != pseq1 + 1u || pid2 != 0x462b || psz2 != 32u) return 0xd2;

	struct { struct mig_hdr462 h; uint32_t w[4]; uint8_t tr[32]; } rxm;
	x_zero(&rxm, sizeof(rxm));
	if (xsys_mach_msg(&rxm, 0x102u, 0u, sizeof(rxm), qport, 1000u) != 0 || rxm.h.id != 0x462a || rxm.w[0] != 0x1111462au) return 0xd2;
	x_zero(&rxm, sizeof(rxm));
	if (xsys_mach_msg(&rxm, 0x102u, 0u, sizeof(rxm), qport, 1000u) != 0 || rxm.h.id != 0x462b || rxm.w[1] != 0x3333462bu) return 0xd2;
	uint32_t emp_seq = 0u, emp_sz = 0u;
	int32_t emp_id = 0;
	if (mig_port_peek462(tk, rp, qport, &emp_seq, &emp_sz, &emp_id) == 0) return 0xd2;
	if (xsys_mach_port_destruct_guarded(tk, qport, -1, 0u, 0u) != 0) return 0xd2;

	/* Non-strict guarded port (0x13 = QLIMIT|CONTEXT_AS_GUARD|INSERT_SEND) + atomic mach_port_swap_guard (3238) */
	uint32_t sgport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x46201111u, 0u, &sgport) != 0 || sgport == 0u) return 0xd2;
	if (mig_port_get_ctx462(tk, rp, sgport, &rd_ctx) != 0 || rd_ctx != 0x46201111u ||
	    mig_port_swap_guard462(tk, rp, sgport, 0x46201111ull, 0x46202222ull) != 0 ||
	    mig_port_get_ctx462(tk, rp, sgport, &rd_ctx) != 0 || rd_ctx != 0x46202222u ||
	    xsys_mach_port_destruct_guarded(tk, sgport, -1, 0x46202222u, 0u) != 0 ||
	    mig_port_space_basic462(tk, rp, sp_b2) != 0 || sp_b2[3] != sp_b0[3]) {
		return 0xd2;
	}

	/* === 3. Dual-Stack TCP_CONNECTION_INFO (0x106), TCP_NOTSENT_LOWAT (0x201) + EVFILT_WRITE, SO_NP_EXTENSIONS (0x1083), net_qos_guideline (525) & NET_RT_IFLIST2 === */
	uint32_t tcp_mask = 0u;
	int kq = xsys_kqueue();
	if (kq < 0) return 0xd3;

	/* 3A. IPv4 TCP loopback telemetry + TCP_NOTSENT_LOWAT + EVFILT_WRITE */
	{
		int ls4 = xsys_socket442(2, 1, 6);
		int cs4 = xsys_socket442(2, 1, 6);
		int as4 = -1;
		if (ls4 >= 0 && cs4 >= 0) {
			uint32_t nodelay = 1u, ka = 15u, kint = 5u, kcnt = 3u, lowat = 4096u, rd_low = 0u, l4 = 4u;
			int32_t neg_low = -1;
			(void)xsys_setsockopt443(ls4, 0xffff, 0x0004, &one, 4u);
			struct sockaddr_in462 a4;
			x_zero(&a4, sizeof(a4));
			a4.sin_len = 16u; a4.sin_family = 2u; a4.sin_port = bswap16_462(14624u);
			a4.sin_addr = bswap32_462(0x7f000001u);
			if (xsys_bind442(ls4, &a4, 16u) == 0 && xsys_listen451(ls4, 2) == 0 &&
			    xsys_setsockopt443(cs4, 6 /* IPPROTO_TCP */, 0x201 /* TCP_NOTSENT_LOWAT */, &neg_low, 4u) == -22 &&
			    xsys_setsockopt443(cs4, 6, 1 /* TCP_NODELAY */, &nodelay, 4u) == 0 &&
			    xsys_setsockopt443(cs4, 6, 0x10 /* TCP_KEEPALIVE */, &ka, 4u) == 0 &&
			    xsys_setsockopt443(cs4, 6, 0x101 /* TCP_KEEPINTVL */, &kint, 4u) == 0 &&
			    xsys_setsockopt443(cs4, 6, 0x102 /* TCP_KEEPCNT */, &kcnt, 4u) == 0 &&
			    xsys_setsockopt443(cs4, 6, 0x201 /* TCP_NOTSENT_LOWAT */, &lowat, 4u) == 0 &&
			    xsys_getsockopt450(cs4, 6, 0x201, &rd_low, &l4) == 0 && rd_low == 4096u &&
			    xsys_connect443(cs4, &a4, 16u) == 0) {
				uint32_t palen = 16u;
				struct sockaddr_in462 peer4;
				as4 = xsys_accept451(ls4, &peer4, &palen);
				if (as4 >= 0) {
					struct kevent64_462 chg, ev;
					struct timespec32_462 ts = { 1u, 0u };
					x_zero(&chg, sizeof(chg)); x_zero(&ev, sizeof(ev));
					chg.ident = (uint64_t)(uint32_t)cs4;
					chg.filter = -2 /* EVFILT_WRITE */;
					chg.flags = 0x0001u | 0x0004u /* EV_ADD|EV_ENABLE */;
					chg.udata = 0x4620deadull;
					if (xsys_kevent64(kq, &chg, 1, &ev, 1, 0u, &ts) == 1 &&
					    ev.ident == (uint64_t)(uint32_t)cs4 && ev.filter == -2 && ev.udata == 0x4620deadull) {
						char rx4[32], rx4b[32];
						x_zero(rx4, sizeof(rx4)); x_zero(rx4b, sizeof(rx4b));
						if (xsys_send448(cs4, "TCP4_INFO_462_PING!", 19u, 0) == 19 &&
						    xsys_recv448(as4, rx4, 19u, 0) == 19 &&
						    x_memeq(rx4, "TCP4_INFO_462_PING!", 19u) &&
						    xsys_send448(as4, "TCP4_PONG_462!", 14u, 0) == 14 &&
						    xsys_recv448(cs4, rx4b, 14u, 0) == 14 &&
						    x_memeq(rx4b, "TCP4_PONG_462!", 14u)) {
							struct tcp_conn_info462 tci4;
							uint32_t tlen = sizeof(tci4);
							x_zero(&tci4, sizeof(tci4));
							if (tlen == 112u &&
							    xsys_getsockopt450(cs4, 6, 0x106 /* TCP_CONNECTION_INFO */, &tci4, &tlen) == 0 &&
							    tlen == 112u && tci4.tcpi_state == 4u /* TCPS_ESTABLISHED */ &&
							    tci4.tcpi_maxseg >= 512u &&
							    tci4.tcpi_txpackets >= 1ull && tci4.tcpi_txbytes >= 19ull && tci4.tcpi_rxpackets >= 1ull && tci4.tcpi_rxbytes >= 14ull) {
								tcp_mask |= 1u;
							}
						}
					}
				}
			}
		}
		if (as4 >= 0) xsys_close(as4);
		if (cs4 >= 0) xsys_close(cs4);
		if (ls4 >= 0) xsys_close(ls4);
	}

	/* 3B. IPv6 TCP loopback telemetry + SO_NP_EXTENSIONS (SONPX_SETOPTSHUT post-shutdown setsockopt unlock) */
	{
		int ls6 = xsys_socket442(30 /* AF_INET6 */, 1, 6);
		int cs6 = xsys_socket442(30, 1, 6);
		int as6 = -1;
		if (ls6 >= 0 && cs6 >= 0) {
			uint32_t nodelay = 1u, lowat6 = 2048u;
			(void)xsys_setsockopt443(ls6, 0xffff, 0x0004, &one, 4u);
			struct sockaddr_in6_462 a6;
			x_zero(&a6, sizeof(a6));
			a6.sin6_len = 28u; a6.sin6_family = 30u; a6.sin6_port = bswap16_462(14626u);
			a6.sin6_addr[15] = 1u; /* ::1 */
			struct so_np_ext462 npx_in = { 1u /* SONPX_SETOPTSHUT */, 1u }, npx_out = { 0u, 0u };
			uint32_t npx_len = 8u;
			if (xsys_bind442(ls6, &a6, 28u) == 0 && xsys_listen451(ls6, 2) == 0 &&
			    xsys_setsockopt443(cs6, 6, 1, &nodelay, 4u) == 0 &&
			    xsys_setsockopt443(cs6, 6, 0x201, &lowat6, 4u) == 0 &&
			    xsys_setsockopt443(cs6, 0xffff, 0x1083 /* SO_NP_EXTENSIONS */, &npx_in, 8u) == 0 &&
			    xsys_getsockopt450(cs6, 0xffff, 0x1083, &npx_out, &npx_len) == 0 &&
			    npx_out.npx_flags == 1u && npx_out.npx_mask == 1u &&
			    xsys_connect443(cs6, &a6, 28u) == 0) {
				uint32_t palen6 = 28u;
				struct sockaddr_in6_462 peer6;
				as6 = xsys_accept451(ls6, &peer6, &palen6);
				if (as6 >= 0) {
					char rx6[32], rx6b[32];
					x_zero(rx6, sizeof(rx6)); x_zero(rx6b, sizeof(rx6b));
					if (xsys_send448(cs6, "TCP6_SONPX_462_MSG_OK!", 22u, 0) == 22 &&
					    xsys_recv448(as6, rx6, 22u, 0) == 22 &&
					    x_memeq(rx6, "TCP6_SONPX_462_MSG_OK!", 22u) &&
					    xsys_send448(as6, "TCP6_REPLY_OK!", 14u, 0) == 14 &&
					    xsys_recv448(cs6, rx6b, 14u, 0) == 14 &&
					    x_memeq(rx6b, "TCP6_REPLY_OK!", 14u)) {
						struct tcp_conn_info462 tci6;
						uint32_t tlen6 = sizeof(tci6);
						x_zero(&tci6, sizeof(tci6));
						if (xsys_getsockopt450(cs6, 6, 0x106, &tci6, &tlen6) == 0 &&
						    tci6.tcpi_state == 4u && tci6.tcpi_maxseg >= 512u &&
						    tci6.tcpi_txpackets >= 1ull && tci6.tcpi_txbytes >= 22ull && tci6.tcpi_rxpackets >= 1ull && tci6.tcpi_rxbytes >= 14ull) {
							tcp_mask |= 2u;
						}
						/*
						 * Shutdown cs6 (SHUT_RDWR) with SONPX_SETOPTSHUT enabled: post-shutdown SO_TRAFFIC_CLASS
						 * succeeds on cs6, clearing SONPX_SETOPTSHUT re-locks cs6 (-EINVAL), and SHUT_WR on peer
						 * as6 (which already received cs6's FIN -> SS_CANTRCVMORE) completes full shutdown and
						 * rejects setsockopt with -EINVAL without SONPX_SETOPTSHUT.
						 */
						uint32_t tc_vo = 800u, rd_tc6 = 0u, l4 = 4u;
						struct so_np_ext462 npx_clr = { 0u, 1u };
						if (xsys_shutdown448(cs6, 2 /* SHUT_RDWR */) == 0 &&
						    xsys_setsockopt443(cs6, 0xffff, 0x1086 /* SO_TRAFFIC_CLASS */, &tc_vo, 4u) == 0 &&
						    xsys_getsockopt450(cs6, 0xffff, 0x1086, &rd_tc6, &l4) == 0 && rd_tc6 == 800u &&
						    xsys_setsockopt443(cs6, 0xffff, 0x1083 /* SO_NP_EXTENSIONS */, &npx_clr, 8u) == 0 &&
						    xsys_setsockopt443(cs6, 0xffff, 0x1086, &tc_vo, 4u) == -22 /* -EINVAL */ &&
						    xsys_shutdown448(as6, 1 /* SHUT_WR: read half already closed by peer FIN */) == 0 &&
						    xsys_setsockopt443(as6, 0xffff, 0x1086, &tc_vo, 4u) == -22 /* -EINVAL */) {
							tcp_mask |= 4u;
						}
					}
				}
			}
		}
		if (as6 >= 0) xsys_close(as6);
		if (cs6 >= 0) xsys_close(cs6);
		if (ls6 >= 0) xsys_close(ls6);
	}
	xsys_close(kq);

	/* 3C. SYS_net_qos_guideline (525) transfer classification */
	struct net_qos_param462 nq_small = { 65536ull, 0x5u /* expensive|constrained */, 0u };
	struct net_qos_param462 nq_bulk  = { 8ull * 1024ull * 1024ull, 0x7u /* expensive|uplink|constrained */, 0u };
	if (xsys_net_qos_guideline462(&nq_small, 16u) == 0 /* RETURN_USE_DEFAULT */ &&
	    xsys_net_qos_guideline462(&nq_bulk, 16u) == 1 /* RETURN_USE_BK */ &&
	    xsys_net_qos_guideline462(&nq_small, 4u) == -22 /* -EINVAL */) {
		tcp_mask |= 8u;
	}
	if (tcp_mask != 0x0fu) return 0xd3;

	/* 3D. PF_ROUTE sysctl [CTL_NET=4, PF_ROUTE=17, 0, 0, NET_RT_IFLIST2=6, 0] 64-bit interface MIB walk */
	int rt_mib[6] = { 4, 17, 0, 0, 6, 0 };
	uint32_t rt_len = 0u;
	if (xsys_sysctl444(rt_mib, 6u, 0, &rt_len, 0, 0u) != 0 || rt_len < 112u) return 0xd4;
	uint32_t rt_cap = (rt_len + 4096u + 4095u) & ~4095u;
	uint32_t rt_va = 0u;
	if (xsys_vm_allocate(tk, &rt_va, rt_cap) != 0 || rt_va == 0u) return 0xd4;
	uint32_t rt_got = rt_cap;
	uint32_t lo_mtu = 0u;
	if (xsys_sysctl444(rt_mib, 6u, (void *)rt_va, &rt_got, 0, 0u) == 0 && rt_got >= 112u) {
		const uint8_t *cur = (const uint8_t *)rt_va;
		uint32_t rem = rt_got;
		while (rem >= 4u) {
			uint16_t mlen = *(const uint16_t *)(cur + 0);
			if (mlen < 4u || mlen > rem) break;
			if (cur[2] == 5u /* RTM_VERSION */ && cur[3] == 0x12u /* RTM_IFINFO2 */ && mlen >= 112u) {
				uint32_t if_flags = 0u, mtu = 0u;
				uint64_t ipkts = 0ull, opkts = 0ull;
				uint8_t ifi_type = cur[32];
				memcpy(&if_flags, cur + 8, 4u);
				memcpy(&mtu, cur + 40, 4u);
				memcpy(&ipkts, cur + 56, 8u);
				memcpy(&opkts, cur + 72, 8u);
				if ((if_flags & 0x9u /* IFF_UP|IFF_LOOPBACK */) == 0x9u &&
				    ifi_type == 0x18u /* IFT_LOOP */ && mtu == 16384u &&
				    ipkts >= 4ull && opkts >= 4ull) {
					lo_mtu = mtu;
					break;
				}
			}
			cur += mlen;
			rem -= mlen;
		}
	}
	(void)xsys_vm_deallocate(tk, rt_va, rt_cap);
	if (lo_mtu != 16384u) return 0xd4;

	/* === 4. Directory-Relative Structured Attribute Engine (SYS_setattrlistat=524 & SYS_getattrlistat=476) + UF_IMMUTABLE === */
	(void)xsys_unlinkat446(-2, "/tmp/attr462/meta462.bin", 0);
	(void)xsys_unlinkat446(-2, "/tmp/attr462", 0x80 /* AT_REMOVEDIR */);
	if (xsys_mkdirat446(-2, "/tmp/attr462", 0755) != 0) return 0xd5;
	int dfd = xsys_open("/tmp/attr462", 0u /* O_RDONLY */, 0u);
	if (dfd < 0) return 0xd5;

	int mfd = xsys_open("/tmp/attr462/meta462.bin", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0666u);
	if (mfd < 0 || xsys_write(mfd, "ATTRLISTAT_524_476_IMMUTABLE_462_OK!!", 37u) != 37) {
		if (mfd >= 0) xsys_close(mfd);
		xsys_close(dfd);
		return 0xd5;
	}
	xsys_close(mfd);

	struct attrlist462 sal, gal;
	x_zero(&sal, sizeof(sal)); x_zero(&gal, sizeof(gal));
	sal.bitmapcount = 5u;
	sal.commonattr = 0x00000400u /* MODTIME */ | 0x00020000u /* ACCESSMASK */ | 0x00040000u /* FLAGS */;
	#pragma pack(push, 4)
	struct { uint32_t tv_sec, tv_nsec, mode, flags; } sbuf = { 0x65462462u, 0u, 0640u, 0x00000002u /* UF_IMMUTABLE */ };
	struct { uint32_t len, objtype, tv_sec, tv_nsec, mode, flags; uint64_t dlen; uint32_t pad[4]; } gbuf;
	#pragma pack(pop)
	x_zero(&gbuf, sizeof(gbuf));
	gal.bitmapcount = 5u;
	gal.commonattr = 0x00000008u /* OBJTYPE */ | 0x00000400u /* MODTIME */ | 0x00020000u /* ACCESSMASK */ | 0x00040000u /* FLAGS */;
	gal.fileattr = 0x00000200u /* DATALENGTH */;

	int attr_ok = 0;
	if (xsys_setattrlistat462(dfd, "meta462.bin", &sal, &sbuf, 16u, 0u) == 0 &&
	    xsys_getattrlistat462(dfd, "meta462.bin", &gal, &gbuf, sizeof(gbuf), 0u) == 0 &&
	    gbuf.len == 32u && gbuf.objtype == 1u /* VREG */ &&
	    gbuf.tv_sec == 0x65462462u && (gbuf.mode & 07777u) == 0640u &&
	    gbuf.flags == 0x00000002u && gbuf.dlen == 37ull &&
	    xsys_fchmodat446(dfd, "meta462.bin", 0600, 0) == -1 /* -EPERM while UF_IMMUTABLE */) {
		struct attrlist462 cal;
		x_zero(&cal, sizeof(cal));
		cal.bitmapcount = 5u;
		cal.commonattr = 0x00040000u /* FLAGS */;
		uint32_t clr_fl = 0u;
		if (xsys_setattrlistat462(dfd, "meta462.bin", &cal, &clr_fl, 4u, 0u) == 0 &&
		    xsys_fchmodat446(dfd, "meta462.bin", 0600, 0) == 0) {
			attr_ok = 1;
		}
	}
	xsys_close(dfd);
	(void)xsys_unlinkat446(-2, "/tmp/attr462/meta462.bin", 0);
	(void)xsys_unlinkat446(-2, "/tmp/attr462", 0x80);
	if (!attr_ok) return 0xd5;

	/* === 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric Violet-Indigo Band 252..274 (0x999f) + XPC1 "TP462" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker462, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(252u, 274u, 0x999fu /* Electric Violet-Indigo */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4620beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4621;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4622 || (rpc_rx.bits & 0x80000000u) == 0u ||
	    rpc_rx.desc_cnt != 1u || rpc_rx.magic != 0x58504331u ||
	    rpc_rx.ool_addr == 0u || rpc_rx.ool_size != 4096u) return 0xdb;

	uint32_t q_vt = 0u, q_len = 0u;
	const void *q_ptr = 0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &q_vt, 0, &q_ptr, &q_len) != 0 ||
	    q_vt != 2u || q_len != 7u || !x_memeq(q_ptr, "tcp_pol", 7u)) {
		(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t out_va = 0u;
	if (xsys_vm_allocate(tk, &out_va, 4096u) != 0 || out_va == 0u) return 0xdc;
	struct cf_kv462 rep_kvs[5] = {
		{ "defunct_ok", 1u, (uint64_t)defunct_both, 0, 0u },
		{ "if2_lo_mtu", 1u, (uint64_t)lo_mtu, 0, 0u },
		{ "status",     2u, 0ull, "TP462", 5u },
		{ "tcp_mask",   1u, (uint64_t)tcp_mask, 0, 0u },
		{ "wq_xor",     1u, (uint64_t)g_plug_xor, 0, 0u },
	};
	int out_len = xsys_bplist_encode_dict((void *)out_va, 4096u, rep_kvs, 5u);
	if (out_len <= 24) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4623;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = out_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u;
	rpc_tx.ool_type = 1u;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)out_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4624) return 0xdc;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x8b;
}
