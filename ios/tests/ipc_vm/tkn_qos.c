/*
 * Milestone #461: userland/apps/tkn_qos.c (/tmp/tkn_qos461, armv7k MH_PIE, 0 blx, exit 0x8a)
 * 1. Mach Task Identity Tokens (IKOT_TASK_ID_TOKEN: MIG 3455 mach_task_is_self,
 *    3457 task_create_identity_token, 3458 task_identity_token_get_task_port across READ/INSPECT/NAME
 *    + post-exit KERN_NOT_FOUND=56 immunity) & Mach Task Suspension Tokens (IKOT_TASK_RESUME:
 *    MIG 3436 task_suspend2_mig, 3437 task_resume2_mig MOVE_SEND_ONCE + fail-safe send-once
 *    abandonment auto-resume on fork child EXIT:00000051)
 * 2. Mach Named Memory Entry Purgeable Object Lifecycle, Task Purgeable Group Accounting &
 *    Ledger Ownership (MIG 4817 _mach_make_memory_entry + 4900 mach_memory_entry_purgable_control
 *    NONVOLATILE -> VOLATILE LIFO Group 2 -> EMPTY + 3438 task_purgable_info + 4902 ownership)
 * 3. File-Descriptor VFS Mount (SYS_fmount=526 bindfs), Directory-Relative Special Nodes
 *    (SYS_mknodat=554 S_IFIFO & S_IFSOCK), & Non-Canceling Positioned Vector I/O (542/543)
 * 4. Virtual iptap0 Dual-DLT (DLT_PKTAP=149 -> BIOCSDLT DLT_RAW=12) IP-Layer Packet Tap &
 *    Dual-Stack DiffServ DSCP/ECN + Darwin SO_TRAFFIC_CLASS QoS Ancillary Control Engine
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Amber-Gold Coral Band 228..250 (0xfd60) + XPC1 "TQ461"
 */
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef int                int32_t;
typedef unsigned long long uint64_t;
typedef unsigned long      size_t;

#pragma pack(push, 4)
struct mig_hdr461 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc461 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};

struct iovec32_461 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct msghdr32_461 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

struct cmsghdr32_461 {
	uint32_t cmsg_len;
	int32_t  cmsg_level;
	int32_t  cmsg_type;
};

struct sockaddr_in461 {
	uint8_t  sin_len, sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t  sin_zero[8];
};

struct sockaddr_in6_461 {
	uint8_t  sin6_len, sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t  sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct ifreq461 {
	char     ifr_name[16];
	uint8_t  ifr_data[16];
};

struct bpf_hdr461 {
	uint32_t tv_sec, tv_usec;
	uint32_t bh_caplen, bh_datalen;
	uint16_t bh_hdrlen, bh_pad;
};

struct pktap_hdr461 {
	uint32_t pth_length;
	uint32_t pth_type_next;
	uint32_t pth_dlt;
	char     pth_ifname[24];
	uint32_t pth_flags;
	uint32_t pth_protocol_family;
	uint32_t pth_frame_pre_length;
	uint32_t pth_frame_post_length;
	int32_t  pth_pid;
	char     pth_comm[17];
	uint8_t  pth_pad1;
	uint16_t pth_trace_tag;
	uint32_t pth_svc;
};

struct cf_kv461 {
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
extern int xsys_vm_allocate_flags451(uint32_t task, uint32_t *out_va, uint32_t sz, int flags);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_minherit448(uint32_t addr, uint32_t len, int inherit);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_sendmsg452(int s, const void *msg, int flags);
extern int xsys_recvmsg452(int s, void *msg, int flags);

extern int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);
extern int xsys_unmount449(const char *path, int flags);
extern int xsys_statfs64_449(const char *path, void *buf);

extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern void xsys_exit453(int code);

extern int xsys_fmount461(const char *type, int fd, int flags, const void *data);
extern int xsys_mknodat461(int dfd, const char *path, int mode, int dev);
extern int xsys_preadv_nc461(int fd, const void *iov, int iovcnt, uint64_t offset);
extern int xsys_pwritev_nc461(int fd, const void *iov, int iovcnt, uint64_t offset);

static volatile uint32_t g_ctor461 = 0u;
__attribute__((constructor, used))
static void tkn461_ctor(void) {
	g_ctor461 = xsys_step_order(2u) + 0x46100000u;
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

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	if (!cap) return;
	uint32_t i = 0u;
	while (src[i] && i + 1u < cap) { dst[i] = src[i]; i++; }
	dst[i] = 0;
}

static int x_has_sub(const void *hay, uint32_t hlen, const void *ndl, uint32_t nlen) {
	if (nlen == 0u || hlen < nlen) return 0;
	const uint8_t *h = (const uint8_t *)hay;
	for (uint32_t i = 0u; i <= hlen - nlen; i++) {
		if (x_memeq(h + i, ndl, nlen)) return 1;
	}
	return 0;
}

static uint16_t bswap16_461(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static uint32_t bswap32_461(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static void atomic_or461(volatile uint32_t *p, uint32_t bits) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(p) : "memory");
		next = old | bits;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(p), "r"(next) : "memory");
	} while (st != 0u);
}

/* Pure ARM indirect call without blx r* */
static __attribute__((noinline)) uint32_t call_plug_u32x2_461(uint32_t fn, uint32_t a, uint32_t b) {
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

static int mig_rpc461(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rp, int32_t exp_id) {
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rp, 3000u) != 0) return -2;
	const struct mig_hdr461 *rh = (const struct mig_hdr461 *)rep;
	if (rh->id != exp_id) return -3;
	return 0;
}

static int mig_task_is_self461(uint32_t tport, uint32_t rp) {
	#pragma pack(push, 4)
	struct mig_hdr461 req;
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc; uint32_t is_self; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8); req.size = 24u; req.remote = tport; req.local = rp; req.id = 3455;
	if (mig_rpc461(&req, 24u, &rep, sizeof(rep), rp, 3555) != 0 || rep.rc != 0) return -1;
	return (int)rep.is_self;
}

static int mig_create_id_tok461(uint32_t tport, uint32_t rp, uint32_t *out_tok) {
	#pragma pack(push, 4)
	struct mig_hdr461 req;
	struct { struct mig_hdr461 h; uint32_t body_cnt; struct mig_port_desc461 tok; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8); req.size = 24u; req.remote = tport; req.local = rp; req.id = 3457;
	if (mig_rpc461(&req, 24u, &rep, sizeof(rep), rp, 3557) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.tok.name == 0u) return -2;
	*out_tok = rep.tok.name;
	return 0;
}

static int mig_id_tok_get_port461(uint32_t id_tok, uint32_t rp, int32_t flavor, uint32_t *out_port, int32_t *out_rc) {
	#pragma pack(push, 4)
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t flavor; } req;
	union {
		struct { struct mig_hdr461 h; uint32_t body_cnt; struct mig_port_desc461 p; uint8_t tr[32]; } ok;
		struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } err;
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 36u; req.h.remote = id_tok; req.h.local = rp; req.h.id = 3458;
	req.ndr[1] = 1u; req.flavor = flavor;
	if (mig_rpc461(&req, 36u, &rep, sizeof(rep), rp, 3558) != 0) return -1;
	if ((rep.ok.h.bits & 0x80000000u) != 0u) {
		if (rep.ok.body_cnt != 1u || rep.ok.p.name == 0u) return -2;
		if (out_port) *out_port = rep.ok.p.name;
		if (out_rc) *out_rc = 0;
		return 0;
	}
	if (out_port) *out_port = 0u;
	if (out_rc) *out_rc = rep.err.rc;
	return (int)rep.err.rc;
}

static int mig_task_suspend2_461(uint32_t tport, uint32_t rp, uint32_t *out_stok) {
	#pragma pack(push, 4)
	struct mig_hdr461 req;
	struct { struct mig_hdr461 h; uint32_t body_cnt; struct mig_port_desc461 stok; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8); req.size = 24u; req.remote = tport; req.local = rp; req.id = 3436;
	if (mig_rpc461(&req, 24u, &rep, sizeof(rep), rp, 3536) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.stok.name == 0u) return -2;
	*out_stok = rep.stok.name;
	return 0;
}

static int mig_task_resume2_461(uint32_t stok, uint32_t rp) {
	#pragma pack(push, 4)
	struct mig_hdr461 req;
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	/* stok is a SEND_ONCE right (IKOT_TASK_RESUME), so remote disposition MUST be 18 (MOVE_SEND_ONCE) */
	req.bits = 18u | (21u << 8); req.size = 24u; req.remote = stok; req.local = rp; req.id = 3437;
	if (mig_rpc461(&req, 24u, &rep, sizeof(rep), rp, 3537) != 0) return -1;
	return (int)rep.rc;
}

static int mig_task_susp_cnt461(uint32_t tport, uint32_t rp, uint32_t *out_scnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr461 h; uint32_t ndr[2]; uint32_t flavor, cnt; } req;
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint32_t w[16]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 40u; req.h.remote = tport; req.h.local = rp; req.h.id = 3405;
	req.ndr[1] = 1u; req.flavor = 4u /* TASK_BASIC_INFO_32 */; req.cnt = 10u;
	if (mig_rpc461(&req, 40u, &rep, sizeof(rep), rp, 3505) != 0 || rep.rc != 0 || rep.cnt < 8u) return -1;
	*out_scnt = rep.w[0];
	return 0;
}

static int mig_make_mem_entry461(uint32_t tk, uint32_t rp, uint32_t va, uint32_t sz, uint32_t perm, uint32_t *out_ent) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr461 h;
		uint32_t body_cnt;
		struct mig_port_desc461 par;
		uint32_t ndr[2];
		uint32_t size_lo, size_hi;
		uint32_t off_lo, off_hi;
		uint32_t perm;
	} req;
	struct {
		struct mig_hdr461 h;
		uint32_t body_cnt;
		struct mig_port_desc461 obj;
		uint32_t ndr[2];
		uint32_t size_lo, size_hi;
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = 68u; req.h.remote = tk; req.h.local = rp; req.h.id = 4817;
	req.body_cnt = 1u; req.par.name = 0u; req.par.disp = 19u; req.par.type = 0u;
	req.ndr[1] = 1u; req.size_lo = sz; req.off_lo = va; req.perm = perm;
	if (mig_rpc461(&req, 68u, &rep, sizeof(rep), rp, 4917) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.obj.name == 0u || rep.size_lo != sz) return -2;
	*out_ent = rep.obj.name;
	return 0;
}

static int mig_mem_purgable461(uint32_t ment, uint32_t rp, int32_t ctl, int32_t in_st, int32_t *out_st) {
	#pragma pack(push, 4)
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t ctl, st; } req;
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc, st; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 40u; req.h.remote = ment; req.h.local = rp; req.h.id = 4900;
	req.ndr[1] = 1u; req.ctl = ctl; req.st = in_st;
	if (mig_rpc461(&req, 40u, &rep, sizeof(rep), rp, 5000) != 0 || rep.rc != 0) return -1;
	if (out_st) *out_st = rep.st;
	return 0;
}

static int mig_mem_ownership461(uint32_t ment, uint32_t rp, uint32_t owner_tk, int32_t ltag, int32_t lflags) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr461 h;
		uint32_t body_cnt;
		struct mig_port_desc461 owner;
		uint32_t ndr[2];
		int32_t ltag, lflags;
	} req;
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = 56u; req.h.remote = ment; req.h.local = rp; req.h.id = 4902;
	req.body_cnt = 1u; req.owner.name = owner_tk; req.owner.disp = 19u; req.owner.type = 0u;
	req.ndr[1] = 1u; req.ltag = ltag; req.lflags = lflags;
	if (mig_rpc461(&req, 56u, &rep, sizeof(rep), rp, 5002) != 0) return -1;
	return (int)rep.rc;
}

static int mig_task_purgable_info461(uint32_t tinsp, uint32_t rp, uint64_t *out_lifo2_cnt, uint64_t *out_lifo2_sz) {
	#pragma pack(push, 4)
	struct mig_hdr461 req;
	struct { struct mig_hdr461 h; uint32_t ndr[2]; int32_t rc; uint32_t w[68]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8); req.size = 24u; req.remote = tinsp; req.local = rp; req.id = 3438;
	if (mig_rpc461(&req, 24u, &rep, sizeof(rep), rp, 3538) != 0 || rep.rc != 0) return -1;
	/* fifo_data[0..7]=32 words, obsolete_data=4 words, lifo_data[0]=4 words, lifo_data[1]=4 words -> lifo_data[2] at word 44 */
	*out_lifo2_cnt = ((uint64_t)rep.w[45] << 32) | (uint64_t)rep.w[44];
	*out_lifo2_sz  = ((uint64_t)rep.w[47] << 32) | (uint64_t)rep.w[46];
	return 0;
}

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static void wq_worker461(uint32_t slot) {
	if (slot >= 4u) return;
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4610u + slot;
	uint32_t b = 0xd461u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_461(fn, a, b);
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"( &g_plug_xor ) : "memory");
		next = old ^ v;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"( &g_plug_xor ), "r"(next) : "memory");
	} while (st != 0u);
	atomic_or461(&g_done_mask, (1u << slot));
}

int main(int argc, char **argv) {
	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (g_ctor461 != 0x46100003u || self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;
	if (argc < 2 || !x_streq(argv[1], "--tknqos-461")) return 0xd0;

	/* === 1. Mach Task Identity Tokens (3455/3457/3458) & Task Suspension Tokens (3436/3437 + Abandonment Auto-Resume) === */
	uint32_t sh_va = 0u;
	if (xsys_vm_allocate(tk, &sh_va, 4096u) != 0 || sh_va == 0u) return 0xd1;
	x_zero((void *)sh_va, 4096u);
	if (xsys_minherit448(sh_va, 4096u, 0 /* VM_INHERIT_SHARE */) != 0) return 0xd1;
	volatile uint32_t *shm = (volatile uint32_t *)sh_va;

	int32_t is_child = 0;
	int fpid = xsys_fork_pair453(&is_child);
	if (fpid < 0) return 0xd1;
	if (is_child) {
		shm[0] = 0x46101111u;
		__asm__ volatile("dmb ish" ::: "memory");
		while (shm[2] == 0u) {
			shm[1] = shm[1] + 1u;
			__asm__ volatile("dmb ish" ::: "memory");
			xsys_swtch_pri();
		}
		xsys_exit453(0x51);
	}

	for (uint32_t sp = 0u; sp < 500000u && shm[0] != 0x46101111u; sp++) xsys_swtch_pri();
	if (shm[0] != 0x46101111u) return 0xd1;

	uint32_t c_ctrl = 0u, id_tok = 0u, c_read = 0u, c_insp = 0u, c_name = 0u;
	int32_t tok_rc = -1;
	if (xsys_task_for_pid441(tk, fpid, &c_ctrl) != 0 || c_ctrl == 0u) return 0xd1;
	if (mig_task_is_self461(tk, rp) != 1 || mig_task_is_self461(c_ctrl, rp) != 0) return 0xd1;
	if (mig_create_id_tok461(c_ctrl, rp, &id_tok) != 0 || id_tok == 0u) return 0xd1;
	if (mig_id_tok_get_port461(id_tok, rp, 1 /* READ */, &c_read, &tok_rc) != 0 || c_read == 0u ||
	    mig_id_tok_get_port461(id_tok, rp, 2 /* INSPECT */, &c_insp, &tok_rc) != 0 || c_insp == 0u ||
	    mig_id_tok_get_port461(id_tok, rp, 3 /* NAME */, &c_name, &tok_rc) != 0 || c_name == 0u ||
	    mig_task_is_self461(c_name, rp) != 0) {
		return 0xd1;
	}

	/* Cycle 1: task_suspend2_mig (3436) via c_read -> freeze verified -> task_resume2_mig (3437) MOVE_SEND_ONCE */
	uint32_t stok1 = 0u, scnt = 0u;
	if (mig_task_suspend2_461(c_read, rp, &stok1) != 0 || stok1 == 0u) return 0xd1;
	if (mig_task_susp_cnt461(c_ctrl, rp, &scnt) != 0 || scnt != 1u) return 0xd1;
	for (uint32_t sp = 0u; sp < 16u; sp++) xsys_swtch_pri();
	uint32_t snap1 = shm[1];
	for (uint32_t sp = 0u; sp < 64u; sp++) xsys_swtch_pri();
	if (shm[1] != snap1) return 0xd1;
	if (mig_task_resume2_461(stok1, rp) != 0) return 0xd1;
	if (mig_task_susp_cnt461(c_ctrl, rp, &scnt) != 0 || scnt != 0u) return 0xd1;
	for (uint32_t sp = 0u; sp < 500000u && shm[1] == snap1; sp++) xsys_swtch_pri();
	if (shm[1] == snap1) return 0xd1;

	/* Cycle 2: task_suspend2_mig (3436) -> deallocate send-once token -> fail-safe kernel auto-resume! */
	uint32_t stok2 = 0u;
	if (mig_task_suspend2_461(c_read, rp, &stok2) != 0 || stok2 == 0u) return 0xd1;
	if (mig_task_susp_cnt461(c_ctrl, rp, &scnt) != 0 || scnt != 1u) return 0xd1;
	for (uint32_t sp = 0u; sp < 16u; sp++) xsys_swtch_pri();
	uint32_t snap2 = shm[1];
	for (uint32_t sp = 0u; sp < 64u; sp++) xsys_swtch_pri();
	if (shm[1] != snap2) return 0xd1;
	if (xsys_mach_port_dealloc(tk, stok2) != 0) return 0xd1;
	for (uint32_t sp = 0u; sp < 500000u; sp++) {
		if (mig_task_susp_cnt461(c_ctrl, rp, &scnt) == 0 && scnt == 0u && shm[1] != snap2) break;
		xsys_swtch_pri();
	}
	if (scnt != 0u || shm[1] == snap2) return 0xd1;

	shm[2] = 1u;
	__asm__ volatile("dmb ish" ::: "memory");
	int wst = 0;
	if (xsys_wait4_453(fpid, &wst, 0) != fpid || ((wst >> 8) & 0xff) != 0x51) return 0xd1;
	(void)xsys_mach_port_dealloc(tk, c_ctrl);
	(void)xsys_mach_port_dealloc(tk, c_read);
	(void)xsys_mach_port_dealloc(tk, c_insp);
	(void)xsys_mach_port_dealloc(tk, c_name);

	uint32_t dead_port = 0u;
	tok_rc = 0;
	(void)mig_id_tok_get_port461(id_tok, rp, 3 /* NAME */, &dead_port, &tok_rc);
	(void)xsys_mach_port_dealloc(tk, id_tok);
	(void)xsys_vm_deallocate(tk, sh_va, 4096u);
	if (tok_rc != 56 /* KERN_NOT_FOUND */) return 0xd1;
	int32_t dead_tok_rc = tok_rc;

	/* === 2. Mach Named Memory Entry Purgeable Lifecycle, Task Purgeable Accounting & Ownership (4817/4900/3438/4902) === */
	uint32_t self_tok = 0u, self_insp = 0u;
	if (mig_create_id_tok461(tk, rp, &self_tok) != 0 ||
	    mig_id_tok_get_port461(self_tok, rp, 2 /* INSPECT */, &self_insp, &tok_rc) != 0 || self_insp == 0u) {
		return 0xd2;
	}
	uint64_t base_l2_cnt = 0ull, base_l2_sz = 0ull;
	if (mig_task_purgable_info461(self_insp, rp, &base_l2_cnt, &base_l2_sz) != 0) return 0xd2;

	uint32_t p_va = 0u, ment = 0u;
	if (xsys_vm_allocate_flags451(tk, &p_va, 16384u, 0x0001 | 0x0002 /* ANYWHERE | PURGABLE */) != 0 || p_va == 0u) return 0xd2;
	for (uint32_t pg = 0u; pg < 4u; pg++) {
		*(volatile uint32_t *)(p_va + pg * 4096u) = 0x4610cafeu + pg;
	}
	if (mig_make_mem_entry461(tk, rp, p_va, 16384u, 3u /* RW */, &ment) != 0 || ment == 0u) return 0xd2;

	int32_t pst = -1;
	if (mig_mem_purgable461(ment, rp, 1 /* GET_STATE */, 0, &pst) != 0 || (pst & 3) != 0 /* NONVOLATILE */) return 0xd2;
	if (mig_mem_ownership461(ment, rp, tk, 4 /* VM_LEDGER_TAG_GRAPHICS */, 0) != 0) return 0xd2;

	int32_t vol_req = 1 /* VOLATILE */ | (2 << 8) /* GROUP_2 */ | (1 << 6) /* LIFO */;
	if (mig_mem_purgable461(ment, rp, 0 /* SET_STATE */, vol_req, &pst) != 0 || (pst & 3) != 0) return 0xd2;

	uint64_t vol_l2_cnt = 0ull, vol_l2_sz = 0ull;
	if (mig_task_purgable_info461(self_insp, rp, &vol_l2_cnt, &vol_l2_sz) != 0 ||
	    vol_l2_cnt != base_l2_cnt + 1ull || vol_l2_sz < base_l2_sz + 16384ull) {
		return 0xd2;
	}

	if (mig_mem_purgable461(ment, rp, 0 /* SET_STATE */, 2 /* EMPTY */, &pst) != 0 || (pst & 3) != 1) return 0xd2;
	if (mig_mem_purgable461(ment, rp, 1 /* GET_STATE */, 0, &pst) != 0 || (pst & 3) != 2 /* EMPTY */) return 0xd2;

	uint64_t emp_l2_cnt = 0ull, emp_l2_sz = 0ull;
	if (mig_task_purgable_info461(self_insp, rp, &emp_l2_cnt, &emp_l2_sz) != 0 || emp_l2_cnt != base_l2_cnt) return 0xd2;

	(void)xsys_mach_port_dealloc(tk, ment);
	(void)xsys_vm_deallocate(tk, p_va, 16384u);
	(void)xsys_mach_port_dealloc(tk, self_insp);
	(void)xsys_mach_port_dealloc(tk, self_tok);

	/* === 3. VFS fmount (526 bindfs), mknodat (554 S_IFIFO & S_IFSOCK), & preadv/pwritev_nocancel (542/543) === */
	(void)xsys_unmount449("/tmp/fmnt461", 0x00080000 /* MNT_FORCE */);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461/vec461.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461/pipe461.fifo", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461/dom461.sock", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461", 0x80 /* AT_REMOVEDIR */);
	(void)xsys_unlinkat446(-2, "/tmp/fmnt461", 0x80 /* AT_REMOVEDIR */);

	if (xsys_mkdirat446(-2, "/tmp/fsrc461", 0755) != 0 ||
	    xsys_mkdirat446(-2, "/tmp/fmnt461", 0755) != 0) return 0xd3;

	int dfd = xsys_open("/tmp/fsrc461", 0u /* O_RDONLY */, 0u);
	if (dfd < 0) return 0xd3;

	int vfd = xsys_open("/tmp/fsrc461/vec461.dat", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (vfd < 0) { xsys_close(dfd); return 0xd3; }
	struct iovec32_461 wiov[3] = {
		{ (uint32_t)"FMOUNT461_", 10u },
		{ (uint32_t)"PREADV_", 7u },
		{ (uint32_t)"NOCANCEL_OK!", 12u },
	};
	char rpart1[16], rpart2[16];
	x_zero(rpart1, sizeof(rpart1)); x_zero(rpart2, sizeof(rpart2));
	struct iovec32_461 riov[2] = {
		{ (uint32_t)rpart1, 16u },
		{ (uint32_t)rpart2, 13u },
	};
	if (xsys_pwritev_nc461(vfd, wiov, 3, 64ull) != 29 ||
	    xsys_preadv_nc461(vfd, riov, 2, 64ull) != 29 ||
	    !x_memeq(rpart1, "FMOUNT461_PREADV", 16u) ||
	    !x_memeq(rpart2, "_NOCANCEL_OK!", 13u)) {
		xsys_close(vfd); xsys_close(dfd); return 0xd3;
	}
	xsys_close(vfd);

	/* Directory-relative mknodat (554) S_IFIFO (0010000) & S_IFSOCK (0140000) */
	if (xsys_mknodat461(dfd, "pipe461.fifo", 0010600, 0) != 0) { xsys_close(dfd); return 0xd3; }
	int frd = xsys_open("/tmp/fsrc461/pipe461.fifo", 0x0004u /* O_RDONLY|O_NONBLOCK */, 0u);
	int fwr = xsys_open("/tmp/fsrc461/pipe461.fifo", 0x0005u /* O_WRONLY|O_NONBLOCK */, 0u);
	char fbuf[20];
	x_zero(fbuf, sizeof(fbuf));
	int fifo_ok = (frd >= 0 && fwr >= 0 &&
	    xsys_write(fwr, "MKNODAT_FIFO461", 15u) == 15 &&
	    xsys_read(frd, fbuf, 15u) == 15 &&
	    x_memeq(fbuf, "MKNODAT_FIFO461", 15u));
	if (fwr >= 0) xsys_close(fwr);
	if (frd >= 0) xsys_close(frd);
	if (!fifo_ok) { xsys_close(dfd); return 0xd3; }

	uint8_t st64_raw[144];
	x_zero(st64_raw, sizeof(st64_raw));
	if (xsys_mknodat461(dfd, "pipe461.fifo", 0010600, 0) != -17 /* -EEXIST */ ||
	    xsys_mknodat461(dfd, "dom461.sock", 0140600 /* S_IFSOCK */, 0) != -22 /* -EINVAL */ ||
	    xsys_fstatat64_446(dfd, "pipe461.fifo", st64_raw, 0) != 0 ||
	    ((*(const uint16_t *)(st64_raw + 4)) & 0170000u) != 0010000u /* S_IFIFO */) {
		xsys_close(dfd); return 0xd3;
	}
	xsys_close(dfd);

	/* File-descriptor mount fmount (526) of read-only bindfs onto open mountpoint FD */
	int mfd = xsys_open("/tmp/fmnt461", 0u /* O_RDONLY */, 0u);
	if (mfd < 0) return 0xd4;
	int fm_rc = xsys_fmount461("bindfs", mfd, 1 /* MNT_RDONLY */, "/tmp/fsrc461");
	xsys_close(mfd);
	if (fm_rc != 0) return 0xd4;

	uint8_t sfs_raw[2168];
	x_zero(sfs_raw, sizeof(sfs_raw));
	int m_ok = 0;
	if (xsys_statfs64_449("/tmp/fmnt461", sfs_raw) == 0 &&
	    x_has_sub(sfs_raw, sizeof(sfs_raw), "bindfs", 6u) &&
	    xsys_open("/tmp/fmnt461/vec461.dat", 1u /* O_WRONLY */, 0u) == -30 /* -EROFS */) {
		int mrfd = xsys_open("/tmp/fmnt461/vec461.dat", 0u /* O_RDONLY */, 0u);
		if (mrfd >= 0) {
			x_zero(rpart1, sizeof(rpart1)); x_zero(rpart2, sizeof(rpart2));
			if (xsys_preadv_nc461(mrfd, riov, 2, 64ull) == 29 &&
			    x_memeq(rpart1, "FMOUNT461_PREADV", 16u) &&
			    x_memeq(rpart2, "_NOCANCEL_OK!", 13u)) {
				m_ok = 1;
			}
			xsys_close(mrfd);
		}
	}
	int unm_rc = xsys_unmount449("/tmp/fmnt461", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461/vec461.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461/pipe461.fifo", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461/dom461.sock", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fsrc461", 0x80);
	(void)xsys_unlinkat446(-2, "/tmp/fmnt461", 0x80);
	if (!m_ok || unm_rc != 0) return 0xd4;

	/* === 4. Virtual iptap0 Dual-DLT (DLT_PKTAP=149 -> DLT_RAW=12) & Dual-Stack DiffServ DSCP/ECN + SO_TRAFFIC_CLASS QoS === */
	uint32_t qos_mask = 0u;
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xd5;
	struct ifreq461 ifr_tap;
	x_zero(&ifr_tap, sizeof(ifr_tap));
	x_strcopy(ifr_tap.ifr_name, "iptap0", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr_tap);
	x_zero(&ifr_tap, sizeof(ifr_tap));
	x_strcopy(ifr_tap.ifr_name, "iptap0", 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206978u /* SIOCIFCREATE */, &ifr_tap) != 0) {
		xsys_close(ctl_s);
		return 0xd5;
	}

	int bpf_fd = -1;
	const char *bdevs[4] = { "/dev/bpf0", "/dev/bpf1", "/dev/bpf2", "/dev/bpf3" };
	for (uint32_t bi = 0u; bi < 4u; bi++) {
		bpf_fd = xsys_open(bdevs[bi], 2u /* O_RDWR */, 0u);
		if (bpf_fd >= 0) break;
	}
	if (bpf_fd < 0) {
		(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr_tap);
		xsys_close(ctl_s);
		return 0xd5;
	}
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint32_t blen = 0u, imm = 1u, cur_dlt = 0u;
	if (xsys_ioctl442(bpf_fd, 0x40044266u /* BIOCGBLEN */, &blen) != 0 || blen == 0u ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &imm) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &ifr_tap) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &cur_dlt) != 0 || cur_dlt != 149u /* DLT_PKTAP */) {
		xsys_close(bpf_fd);
		(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr_tap);
		xsys_close(ctl_s);
		return 0xd5;
	}

	uint32_t bbuf_va = 0u, bbuf_cap = (blen < 8192u) ? 8192u : ((blen + 4095u) & ~4095u);
	if (xsys_vm_allocate(tk, &bbuf_va, bbuf_cap) != 0 || bbuf_va == 0u) {
		xsys_close(bpf_fd);
		(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr_tap);
		xsys_close(ctl_s);
		return 0xd5;
	}
	uint8_t *bbuf = (uint8_t *)bbuf_va;

	/* 4A. IPv4 SO_TRAFFIC_CLASS=SO_TC_VO (800) + IP_TOS=0xba (EF DSCP 46 | ECT0) + iptap0 DLT_PKTAP (149) */
	{
		int u4_rx = xsys_socket442(2, 2, 17);
		int u4_tx = xsys_socket442(2, 2, 17);
		if (u4_rx >= 0 && u4_tx >= 0) {
			(void)xsys_fcntl442(u4_rx, 4, 4u);
			uint32_t one = 1u, tc_vo = 800u, tos_ef = 0xbau, rd_tc = 0u, rd_tos = 0u, optl = 4u;
			(void)xsys_setsockopt443(u4_rx, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
			struct sockaddr_in461 lo4;
			x_zero(&lo4, sizeof(lo4));
			lo4.sin_len = 16u; lo4.sin_family = 2u; lo4.sin_port = bswap16_461(14614u);
			lo4.sin_addr = bswap32_461(0x7f000001u);

			if (xsys_bind442(u4_rx, &lo4, 16u) == 0 &&
			    xsys_setsockopt443(u4_rx, 0xffff, 0x1087 /* SO_RECV_TRAFFIC_CLASS */, &one, 4u) == 0 &&
			    xsys_setsockopt443(u4_rx, 0 /* IPPROTO_IP */, 27 /* IP_RECVTOS */, &one, 4u) == 0 &&
			    xsys_setsockopt443(u4_tx, 0xffff, 0x1086 /* SO_TRAFFIC_CLASS */, &tc_vo, 4u) == 0 &&
			    xsys_setsockopt443(u4_tx, 0 /* IPPROTO_IP */, 3 /* IP_TOS */, &tos_ef, 4u) == 0 &&
			    xsys_getsockopt450(u4_tx, 0xffff, 0x1086, &rd_tc, &optl) == 0 && rd_tc == 800u &&
			    xsys_getsockopt450(u4_tx, 0, 3, &rd_tos, &optl) == 0 && rd_tos == 0xbau &&
			    xsys_sendto442(u4_tx, "QOS4_EF_VO!", 11u, 0, &lo4, 16u) == 11) {
				uint8_t rx_pay[16], rx_ctl[128];
				struct iovec32_461 iov = { (uint32_t)rx_pay, 16u };
				struct msghdr32_461 mh;
				for (uint32_t t = 0u; t < 200u; t++) {
					x_zero(rx_pay, sizeof(rx_pay)); x_zero(rx_ctl, sizeof(rx_ctl)); x_zero(&mh, sizeof(mh));
					mh.msg_iov = (uint32_t)&iov; mh.msg_iovlen = 1;
					mh.msg_control = (uint32_t)rx_ctl; mh.msg_controllen = sizeof(rx_ctl);
					if (xsys_recvmsg452(u4_rx, &mh, 0) == 11 && x_memeq(rx_pay, "QOS4_EF_VO!", 11u)) {
						int got_tc = 0, got_tos = 0;
						uint32_t off = 0u;
						while (off + 12u <= mh.msg_controllen) {
							const struct cmsghdr32_461 *cm = (const struct cmsghdr32_461 *)(rx_ctl + off);
							if (cm->cmsg_len < 13u || off + cm->cmsg_len > mh.msg_controllen) break;
							if (cm->cmsg_level == 0xffff && cm->cmsg_type == 0x1086 && cm->cmsg_len >= 16u) {
								if (*(const uint32_t *)(rx_ctl + off + 12u) == 3u /* MBUF_TC_VO */) got_tc = 1;
							} else if (cm->cmsg_level == 0 && cm->cmsg_type == 27 /* IP_RECVTOS */) {
								if (rx_ctl[off + 12u] == 0xbau) got_tos = 1;
							}
							off += (cm->cmsg_len + 3u) & ~3u;
						}
						if (got_tc && got_tos) qos_mask |= 1u;
						break;
					}
					xsys_swtch_pri();
				}

				for (uint32_t t = 0u; t < 32u && (qos_mask & 2u) == 0u; t++) {
					int bn = xsys_read(bpf_fd, bbuf, blen);
					if (bn > 0) {
						uint32_t boff = 0u;
						while (boff + sizeof(struct bpf_hdr461) <= (uint32_t)bn) {
							const struct bpf_hdr461 *bh = (const struct bpf_hdr461 *)(bbuf + boff);
							if (bh->bh_hdrlen == 0u || boff + bh->bh_hdrlen + bh->bh_caplen > (uint32_t)bn) break;
							const uint8_t *frame = bbuf + boff + bh->bh_hdrlen;
							if (bh->bh_caplen >= sizeof(struct pktap_hdr461) + 20u) {
								const struct pktap_hdr461 *ph = (const struct pktap_hdr461 *)frame;
								uint32_t l2_off = (ph->pth_dlt == 0u /* DLT_NULL */) ? 4u : 0u;
								if (ph->pth_protocol_family == 2u && ph->pth_svc == 800u &&
								    ph->pth_length + l2_off + 20u <= bh->bh_caplen) {
									const uint8_t *ip4 = frame + ph->pth_length + l2_off;
									if ((ip4[0] >> 4) == 4u && ip4[1] == 0xbau &&
									    x_has_sub(frame, bh->bh_caplen, "QOS4_EF_VO!", 11u)) {
										qos_mask |= 2u;
										break;
									}
								}
							}
							boff += (bh->bh_hdrlen + bh->bh_caplen + 3u) & ~3u;
						}
					}
					xsys_swtch_pri();
				}
			}
		}
		if (u4_tx >= 0) xsys_close(u4_tx);
		if (u4_rx >= 0) xsys_close(u4_rx);
	}

	/* 4B. Switch iptap0 live to DLT_RAW (12) + IPv6 SO_TC_VI (700) & per-packet IPV6_TCLASS CMSG (0x8a) */
	uint32_t raw_dlt = 12u /* DLT_RAW */, chk_dlt = 0u;
	if (xsys_ioctl442(bpf_fd, 0x80044278u /* BIOCSDLT */, &raw_dlt) == 0 &&
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &chk_dlt) == 0 && chk_dlt == 12u) {
		/* Drain any buffered PKTAP frames prior to DLT_RAW switch */
		while (xsys_read(bpf_fd, bbuf, blen) > 0) {}

		int u6_rx = xsys_socket442(30, 2, 17);
		int u6_tx = xsys_socket442(30, 2, 17);
		if (u6_rx >= 0 && u6_tx >= 0) {
			(void)xsys_fcntl442(u6_rx, 4, 4u);
			uint32_t one = 1u, tc_vi = 700u;
			(void)xsys_setsockopt443(u6_rx, 0xffff, 0x0004, &one, 4u);
			struct sockaddr_in6_461 lo6;
			x_zero(&lo6, sizeof(lo6));
			lo6.sin6_len = 28u; lo6.sin6_family = 30u; lo6.sin6_port = bswap16_461(14616u);
			lo6.sin6_addr[15] = 1u; /* ::1 */

			if (xsys_bind442(u6_rx, &lo6, 28u) == 0 &&
			    xsys_setsockopt443(u6_rx, 0xffff, 0x1087 /* SO_RECV_TRAFFIC_CLASS */, &one, 4u) == 0 &&
			    xsys_setsockopt443(u6_rx, 41 /* IPPROTO_IPV6 */, 35 /* IPV6_RECVTCLASS */, &one, 4u) == 0 &&
			    xsys_setsockopt443(u6_tx, 0xffff, 0x1086 /* SO_TRAFFIC_CLASS */, &tc_vi, 4u) == 0) {
				struct { struct cmsghdr32_461 h; uint32_t tclass; } tx_cm;
				x_zero(&tx_cm, sizeof(tx_cm));
				tx_cm.h.cmsg_len = 16u;
				tx_cm.h.cmsg_level = 41; /* IPPROTO_IPV6 */
				tx_cm.h.cmsg_type = 36;  /* IPV6_TCLASS */
				tx_cm.tclass = 0x8au;    /* AF41 DSCP 34 << 2 | ECT0 */
				struct iovec32_461 tiov = { (uint32_t)"QOS6_AF_VI!", 11u };
				struct msghdr32_461 tmh;
				x_zero(&tmh, sizeof(tmh));
				tmh.msg_name = (uint32_t)&lo6; tmh.msg_namelen = 28u;
				tmh.msg_iov = (uint32_t)&tiov; tmh.msg_iovlen = 1;
				tmh.msg_control = (uint32_t)&tx_cm; tmh.msg_controllen = 16u;

				if (xsys_sendmsg452(u6_tx, &tmh, 0) == 11) {
					uint8_t rx_pay[16], rx_ctl[128];
					struct iovec32_461 riov6 = { (uint32_t)rx_pay, 16u };
					struct msghdr32_461 rmh;
					for (uint32_t t = 0u; t < 200u; t++) {
						x_zero(rx_pay, sizeof(rx_pay)); x_zero(rx_ctl, sizeof(rx_ctl)); x_zero(&rmh, sizeof(rmh));
						rmh.msg_iov = (uint32_t)&riov6; rmh.msg_iovlen = 1;
						rmh.msg_control = (uint32_t)rx_ctl; rmh.msg_controllen = sizeof(rx_ctl);
						if (xsys_recvmsg452(u6_rx, &rmh, 0) == 11 && x_memeq(rx_pay, "QOS6_AF_VI!", 11u)) {
							int got_tc6 = 0, got_tcls6 = 0;
							uint32_t off = 0u;
							while (off + 16u <= rmh.msg_controllen) {
								const struct cmsghdr32_461 *cm = (const struct cmsghdr32_461 *)(rx_ctl + off);
								if (cm->cmsg_len < 16u || off + cm->cmsg_len > rmh.msg_controllen) break;
								uint32_t val = *(const uint32_t *)(rx_ctl + off + 12u);
								if (cm->cmsg_level == 0xffff && cm->cmsg_type == 0x1086 && val == 2u /* MBUF_TC_VI */) got_tc6 = 1;
								else if (cm->cmsg_level == 41 && cm->cmsg_type == 36 && val == 0x8au) got_tcls6 = 1;
								off += (cm->cmsg_len + 3u) & ~3u;
							}
							if (got_tc6 && got_tcls6) qos_mask |= 4u;
							break;
						}
						xsys_swtch_pri();
					}

					for (uint32_t t = 0u; t < 32u && (qos_mask & 8u) == 0u; t++) {
						int bn = xsys_read(bpf_fd, bbuf, blen);
						if (bn > 0) {
							uint32_t boff = 0u;
							while (boff + sizeof(struct bpf_hdr461) <= (uint32_t)bn) {
								const struct bpf_hdr461 *bh = (const struct bpf_hdr461 *)(bbuf + boff);
								if (bh->bh_hdrlen == 0u || boff + bh->bh_hdrlen + bh->bh_caplen > (uint32_t)bn) break;
								const uint8_t *ip6 = bbuf + boff + bh->bh_hdrlen;
								if (bh->bh_caplen >= 48u && (ip6[0] >> 4) == 6u) {
									uint32_t wire_tc = (((uint32_t)ip6[0] & 0x0fu) << 4) | ((uint32_t)ip6[1] >> 4);
									if (wire_tc == 0x8au && x_has_sub(ip6, bh->bh_caplen, "QOS6_AF_VI!", 11u)) {
										qos_mask |= 8u;
										break;
									}
								}
								boff += (bh->bh_hdrlen + bh->bh_caplen + 3u) & ~3u;
							}
						}
						xsys_swtch_pri();
					}
				}
			}
		}
		if (u6_tx >= 0) xsys_close(u6_tx);
		if (u6_rx >= 0) xsys_close(u6_rx);
	}

	(void)xsys_vm_deallocate(tk, bbuf_va, bbuf_cap);
	xsys_close(bpf_fd);
	x_zero(&ifr_tap, sizeof(ifr_tap));
	x_strcopy(ifr_tap.ifr_name, "iptap0", 16u);
	int dst_rc = xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr_tap);
	xsys_close(ctl_s);
	if (qos_mask != 0x0fu || dst_rc != 0) return 0xd6;

	/* === 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Amber-Gold Coral Band 228..250 (0xfd60) + XPC1 "TQ461" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker461, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(228u, 250u, 0xfd60u /* Amber-Gold Coral */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4610beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4611;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4612 || (rpc_rx.bits & 0x80000000u) == 0u ||
	    rpc_rx.desc_cnt != 1u || rpc_rx.magic != 0x58504331u ||
	    rpc_rx.ool_addr == 0u || rpc_rx.ool_size != 4096u) return 0xdb;

	uint32_t q_vt = 0u, q_len = 0u;
	const void *q_ptr = 0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &q_vt, 0, &q_ptr, &q_len) != 0 ||
	    q_vt != 2u || q_len != 7u || !x_memeq(q_ptr, "tkn_qos", 7u)) {
		(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t out_va = 0u;
	if (xsys_vm_allocate(tk, &out_va, 4096u) != 0 || out_va == 0u) return 0xdc;
	struct cf_kv461 rep_kvs[5] = {
		{ "purg_sz",  1u, (uint64_t)(vol_l2_sz - base_l2_sz), 0, 0u },
		{ "qos_mask", 1u, (uint64_t)qos_mask, 0, 0u },
		{ "status",   2u, 0ull, "TQ461", 5u },
		{ "tok_dead", 1u, (uint64_t)(uint32_t)dead_tok_rc, 0, 0u },
		{ "wq_xor",   1u, (uint64_t)g_plug_xor, 0, 0u },
	};
	int out_len = xsys_bplist_encode_dict((void *)out_va, 4096u, rep_kvs, 5u);
	if (out_len <= 24) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4613;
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
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4614) return 0xdc;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x8a;
}
