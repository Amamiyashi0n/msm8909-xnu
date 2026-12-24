/*
 * Milestone #469: userland/apps/vm32_sae.c (/tmp/vm32_sae469, armv7k MH_PIE, 0 blx, exit 0x92)
 * 1. Smooth 335-Page (1,372,160 B) Built-In mockfs Live Verification +
 *    _kernelrpc_mach_port_request_notification_trap (-77, 7-arg NO_SENDERS=70/SEND_ONCE=71/DEAD_NAME=72 + swap) +
 *    mach_timebase_info_trap (-89) & thread_switch (-61)
 * 2. Classic 32-Bit vm_map MIG Subsystem (3801..3811, 3817 — 12 MIG Routines including 3806 vm_read_list
 *    validating the 2,048 B array[512] of uint32_t vm_read_entry_t cross-host MIG kernel heap fix)
 * 3. Classic 96-Byte user32_stat & Extended Security VFS (188/189/190/469/279/280/281, access_extended=284
 *    with chained ad_name_offset=0, dual-register SYS_pipe=42, mknod=14, mknodat=554, mkfifo_extended=291,
 *    setegid=182, msync_nocancel=405)
 * 4. Apple Multipath/SAE 8-Argument connectx (447) / disconnectx (448) / peeloff (449) & Non-Cancelable
 *    Socket/Multiplexing/SysV/Signal Pipeline (pselect_nocancel=395, recvmsg_nocancel=401, sendmsg_nocancel=402,
 *    recvfrom_nocancel=403, accept_nocancel=404, select_nocancel=407, connect_nocancel=409, sendto_nocancel=413,
 *    poll_nocancel=417, msgsnd_nocancel=418, msgrcv_nocancel=419, __pthread_kill=328, __sigwait_nocancel=422;
 *    fork child EXIT:0000005b)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric-Coral Band 298..318 (0xfd40) + XPC1 "VS469"
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct cf_kv469 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

struct sockaddr_in469 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};
#pragma pack(pop)

#pragma pack(push, 4)
struct mig_hdr469 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_ool_desc469 {
	uint32_t addr, size;
	uint8_t dealloc, copy, pad, type;
};

struct statfs64_469 {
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

struct user32_stat469 {
	int32_t  st_dev;
	uint32_t st_ino;
	uint16_t st_mode;
	uint16_t st_nlink;
	uint32_t st_uid;
	uint32_t st_gid;
	int32_t  st_rdev;
	int32_t  st_atimespec[2];
	int32_t  st_mtimespec[2];
	int32_t  st_ctimespec[2];
	int64_t  st_size;
	int64_t  st_blocks;
	int32_t  st_blksize;
	uint32_t st_flags;
	uint32_t st_gen;
	int32_t  st_lspare;
	int64_t  st_qspare[2];
};
_Static_assert(sizeof(struct user32_stat469) == 96, "user32_stat must be 96 bytes");

struct accessx_desc469 {
	uint32_t ad_name_offset;
	int32_t  ad_flags;
	int32_t  ad_pad[2];
};
_Static_assert(sizeof(struct accessx_desc469) == 16, "accessx_descriptor must be 16 bytes");

struct sa_endpoints32_469 {
	uint32_t sae_srcif;
	uint32_t sae_srcaddr;
	uint32_t sae_srcaddrlen;
	uint32_t sae_dstaddr;
	uint32_t sae_dstaddrlen;
};
_Static_assert(sizeof(struct sa_endpoints32_469) == 20, "user32_sa_endpoints must be 20 bytes");

struct iovec32_469 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct msghdr32_469 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

struct pollfd469 {
	int32_t fd;
	int16_t events;
	int16_t revents;
};

struct msgbuf469 {
	int32_t mtype;
	char    mtext[12];
};

struct vm_read_entry32_469 {
	uint32_t address;
	uint32_t size;
};

struct vm_read_list_req469 {
	struct mig_hdr469 h;
	uint32_t ndr[2];
	struct vm_read_entry32_469 list[256];
	uint32_t count;
};
_Static_assert(sizeof(struct vm_read_list_req469) == 2084, "vm_read_list req must be 2084 bytes");

struct vm_read_list_rep469 {
	struct mig_hdr469 h;
	uint32_t ndr[2];
	int32_t  rc;
	struct vm_read_entry32_469 list[256];
	uint8_t  tr[32];
};
#pragma pack(pop)

extern int      xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern uint32_t xsys_reply_port441(void);
extern int      xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int      xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int      xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int      xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int      xsys_get_bootstrap_port(uint32_t *out_bs);
extern int      xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int      xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int      xsys_dispatch_wq_init(void);
extern int      xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void     xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int      xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int      xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int      xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

extern int      xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int      xsys_read(int fd, void *buf, uint32_t len);
extern int      xsys_write(int fd, const void *buf, uint32_t len);
extern int      xsys_close(int fd);
extern int      xsys_kill(int pid, int sig);
extern int      xsys_statfs64(const char *path, void *buf);
extern int      xsys_socket442(int dom, int type, int proto);
extern int      xsys_bind442(int s, const void *addr, uint32_t alen);
extern int      xsys_listen447(int s, int backlog);
extern int      xsys_getsockname447(int s, void *addr, uint32_t *alen);
extern int      xsys_unlinkat446(int dfd, const char *path, int flag);
extern int      xsys_msgget449(uint32_t key, int msgflg);
extern int      xsys_msgctl449(int msqid, int cmd, void *buf);
extern int      xsys_fork_pair453(int32_t *is_child);
extern int      xsys_unlink453(const char *path);
extern void     xsys_exit453(int code);
extern int      xsys_wait4_nocancel467(int pid, int *status, int opt, void *rusage);
extern int      xsys_fcntl_nc468(int fd, int cmd, uint32_t arg);

extern int      xsys_mach_port_req_notif469(uint32_t target, uint32_t name, int32_t msgid, uint32_t sync, uint32_t notify, uint32_t poly, uint32_t *prev);
extern int      xsys_timebase_info_trap469(void *out_info);
extern int      xsys_thread_switch_trap469(uint32_t thread_name, int option, uint32_t option_time);
extern int      xsys_pipe469(int *fds);
extern int      xsys_mknod469(const char *path, int mode, int dev);
extern int      xsys_mknodat469(int fd, const char *path, int mode, int dev);
extern int      xsys_mkfifo_ext469(const char *path, uint32_t uid, uint32_t gid, int mode, const void *xsec);
extern int      xsys_setegid469(uint32_t egid);
extern int      xsys_stat32_469(const char *path, void *ub);
extern int      xsys_fstat32_469(int fd, void *ub);
extern int      xsys_lstat32_469(const char *path, void *ub);
extern int      xsys_fstatat32_469(int fd, const char *path, void *ub, int flag);
extern int      xsys_stat_ext469(const char *path, void *ub, void *xsec, uint32_t *xsz);
extern int      xsys_lstat_ext469(const char *path, void *ub, void *xsec, uint32_t *xsz);
extern int      xsys_fstat_ext469(int fd, void *ub, void *xsec, uint32_t *xsz);
extern int      xsys_access_ext469(const void *entries, uint32_t sz, int *results, uint32_t uid);
extern int      xsys_connectx469(int s, const void *ep, uint32_t associd, uint32_t flags, const void *iov, uint32_t iovcnt, uint32_t *len, uint32_t *connid);
extern int      xsys_disconnectx469(int s, uint32_t aid, uint32_t cid);
extern int      xsys_peeloff469(int s, uint32_t aid);
extern int      xsys_pselect_nc469(int nd, void *in, void *ou, void *ex, const void *ts, const void *mask);
extern int      xsys_recvmsg_nc469(int s, void *msg, int flags);
extern int      xsys_sendmsg_nc469(int s, const void *msg, int flags);
extern int      xsys_recvfrom_nc469(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int      xsys_accept_nc469(int s, void *name, uint32_t *namelen);
extern int      xsys_msync_nc469(void *addr, uint32_t len, int flags);
extern int      xsys_select_nc469(int nd, void *in, void *ou, void *ex, void *tv);
extern int      xsys_connect_nc469(int s, const void *name, uint32_t namelen);
extern int      xsys_sendto_nc469(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int      xsys_poll_nc469(void *fds, uint32_t nfds, int timeout);
extern int      xsys_msgsnd_nc469(int msqid, const void *msgp, uint32_t msgsz, int msgflg);
extern int      xsys_msgrcv_nc469(int msqid, void *msgp, uint32_t msgsz, int32_t msgtyp, int msgflg);
extern int      xsys_sigwait_nc469(const uint32_t *set, int *sig);
extern int      xsys_pthread_kill469(uint32_t thr_port, int sig);
extern int      xsys_port_alloc469(uint32_t task, uint32_t right, uint32_t *out_name);
extern int      xsys_port_insert_right469(uint32_t task, uint32_t name, uint32_t poly, uint32_t poly_type);
extern int      xsys_port_mod_refs469(uint32_t task, uint32_t name, uint32_t right, int32_t delta);
extern int      xsys_symlink469(const char *target, const char *linkpath);
extern int      xsys_sigmask469(int how, const uint32_t *set, uint32_t *oset);

static volatile uint32_t g_ctor469 = 0u;
__attribute__((constructor, used))
static void vm32_sae469_ctor(void) {
	g_ctor469 = xsys_step_order(2u);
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

static uint32_t bswap32_469(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static struct statfs64_469 g_sfs469 __attribute__((aligned(8)));
static struct vm_read_list_req469 g_vrl_req469;
static struct vm_read_list_rep469 g_vrl_rep469;

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((noinline))
static uint32_t call_plug_u32x2_469(uint32_t fn_addr, uint32_t a, uint32_t b) {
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

static void wq_worker469(uint32_t slot) {
	if (slot >= 4u) return;
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4690u + slot;
	uint32_t b = 0xe469u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_469(fn, a, b);
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
	} while (st != 0u);
	uint32_t bit = (1u << slot);
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_done_mask) : "memory");
		next = old | bit;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_done_mask), "r"(next) : "memory");
	} while (st != 0u);
}

static int mig_rpc469(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rp, int32_t exp_id) {
	struct mig_hdr469 *rh = (struct mig_hdr469 *)rep;
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rp, 3000u) != 0) return -2;
	if (rh->id != exp_id) return -3;
	return 0;
}

static int mig_vm32_alloc469(uint32_t tk, uint32_t rp, uint32_t *io_va, uint32_t sz, int flags) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t addr, size; int32_t flags; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc; uint32_t addr; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3801;
	req.ndr[1] = 1u; req.addr = *io_va; req.size = sz; req.flags = flags;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, 3901) != 0 || rep.rc != 0) return -1;
	*io_va = rep.addr;
	return 0;
}

static int mig_vm32_2u32_469(uint32_t tk, uint32_t rp, int32_t msgid, uint32_t a0, uint32_t a1) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t a0, a1; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = msgid;
	req.ndr[1] = 1u; req.a0 = a0; req.a1 = a1;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, msgid + 100) != 0) return -1;
	return rep.rc;
}

static int mig_vm32_3u32_469(uint32_t tk, uint32_t rp, int32_t msgid, uint32_t a0, uint32_t a1, uint32_t a2) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t a0, a1, a2; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = msgid;
	req.ndr[1] = 1u; req.a0 = a0; req.a1 = a1; req.a2 = a2;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, msgid + 100) != 0) return -1;
	return rep.rc;
}

static int mig_vm32_protect469(uint32_t tk, uint32_t rp, uint32_t va, uint32_t sz, uint32_t set_max, uint32_t prot) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t va, sz, set_max, prot; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3803;
	req.ndr[1] = 1u; req.va = va; req.sz = sz; req.set_max = set_max; req.prot = prot;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, 3903) != 0) return -1;
	return rep.rc;
}

static int mig_vm32_write469(uint32_t tk, uint32_t rp, uint32_t dst_va, uint32_t src_va, uint32_t len) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t body_cnt; struct mig_ool_desc469 ool; uint32_t ndr[2]; uint32_t addr, cnt; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3807;
	req.body_cnt = 1u; req.ool.addr = src_va; req.ool.size = len; req.ool.dealloc = 0u; req.ool.copy = 1u; req.ool.type = 1u;
	req.ndr[1] = 1u; req.addr = dst_va; req.cnt = len;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, 3907) != 0) return -1;
	return rep.rc;
}

static int mig_vm32_read469(uint32_t tk, uint32_t rp, uint32_t src_va, uint32_t len, uint32_t *out_va, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t addr, sz; } req;
	struct { struct mig_hdr469 h; uint32_t body_cnt; struct mig_ool_desc469 ool; uint32_t ndr[2]; uint32_t cnt; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3805;
	req.ndr[1] = 1u; req.addr = src_va; req.sz = len;
	if (xsys_mach_msg(&req, 1u, sizeof(req), 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rp, 3000u) != 0) return -2;
	if (rep.h.id != 3905 || (rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.ool.addr == 0u) return -3;
	*out_va = rep.ool.addr;
	*out_cnt = rep.cnt;
	return 0;
}

static int mig_vm32_read_ovr469(uint32_t tk, uint32_t rp, uint32_t src_va, uint32_t sz, uint32_t dst_va, uint32_t *out_sz) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t addr, sz, data; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc; uint32_t outsz; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3809;
	req.ndr[1] = 1u; req.addr = src_va; req.sz = sz; req.data = dst_va;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, 3909) != 0 || rep.rc != 0) return -1;
	*out_sz = rep.outsz;
	return 0;
}

static int mig_vm32_page_query469(uint32_t tk, uint32_t rp, uint32_t va, int32_t *out_disp, int32_t *out_ref) {
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t off; } req;
	struct { struct mig_hdr469 h; uint32_t ndr[2]; int32_t rc, disp, refc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3817;
	req.ndr[1] = 1u; req.off = va;
	if (mig_rpc469(&req, sizeof(req), &rep, sizeof(rep), rp, 3917) != 0 || rep.rc != 0) return -1;
	*out_disp = rep.disp;
	*out_ref = rep.refc;
	return 0;
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if (g_ctor469 != 3u) return 0x93;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	uint32_t th = xsys_thread_self();
	if (self_pid <= 2 || tk == 0u || rp == 0u || th == 0u) return 0x93;

	/* === Stage 1 (0x93..0x94): 335-Page mockfs + Trap -77 Port Notification (NO_SENDERS & DEAD_NAME + swap) + Trap -47 Gate === */
	x_zero(&g_sfs469, sizeof(g_sfs469));
	if (xsys_statfs64("/", &g_sfs469) != 0 ||
	    g_sfs469.f_bsize != 4096u ||
	    g_sfs469.f_bfree != 256ull ||
	    g_sfs469.f_blocks != 591ull /* 335 + 256 */ ||
	    (g_sfs469.f_blocks - g_sfs469.f_bfree) != 335ull) {
		return 0x93;
	}
	uint32_t tbi[2] = { 0u, 0u };
	if (xsys_timebase_info_trap469(tbi) != 0 || tbi[0] == 0u || tbi[1] == 0u ||
	    xsys_thread_switch_trap469(0u, 0 /* SWITCH_OPTION_NONE */, 0u) != 0) {
		return 0x93;
	}

	uint32_t np_watch = 0u, np_sink1 = 0u, np_sink2 = 0u, np_victim = 0u, prev_port = 0xdeadbeefu;
	if (xsys_port_alloc469(tk, 1u /* RECEIVE */, &np_watch) != 0 ||
	    xsys_port_alloc469(tk, 1u, &np_sink1) != 0 ||
	    xsys_port_alloc469(tk, 1u, &np_sink2) != 0 ||
	    xsys_port_alloc469(tk, 1u, &np_victim) != 0) {
		return 0x94;
	}
	if (xsys_port_insert_right469(tk, np_watch, np_watch, 20u /* MAKE_SEND */) != 0 ||
	    xsys_mach_port_req_notif469(tk, np_watch, 70 /* MACH_NOTIFY_NO_SENDERS */, 1u, np_sink1, 21u /* MAKE_SEND_ONCE */, &prev_port) != 0 ||
	    prev_port != 0u) {
		return 0x94;
	}
	/* Swap notification port to np_sink2 via trap -77 and verify previous send-once right returned */
	if (xsys_mach_port_req_notif469(tk, np_watch, 70, 1u, np_sink2, 21u, &prev_port) != 0 || prev_port == 0u) {
		return 0x94;
	}
	(void)xsys_mach_port_dealloc(tk, prev_port); /* drops replaced send-once right -> queues MACH_NOTIFY_SEND_ONCE (71) on np_sink1 */
	(void)xsys_mach_port_dealloc(tk, np_watch); /* drops last send right -> triggers NO_SENDERS (70) on np_sink2 */
	#pragma pack(push, 4)
	struct { struct mig_hdr469 h; uint32_t ndr[2]; uint32_t val; uint8_t tr[32]; } notif_rx;
	#pragma pack(pop)
	x_zero(&notif_rx, sizeof(notif_rx));
	if (xsys_mach_msg(&notif_rx, 0x102u, 0u, sizeof(notif_rx), np_sink1, 2000u) != 0 ||
	    notif_rx.h.id != 71 /* MACH_NOTIFY_SEND_ONCE */) {
		return 0x94;
	}
	x_zero(&notif_rx, sizeof(notif_rx));
	if (xsys_mach_msg(&notif_rx, 0x102u, 0u, sizeof(notif_rx), np_sink2, 2000u) != 0 ||
	    notif_rx.h.id != 70 /* MACH_NOTIFY_NO_SENDERS */ || notif_rx.val < 1u) {
		return 0x94;
	}
	/* Arm MACH_NOTIFY_DEAD_NAME (72) on np_victim via trap -77, destroy receive right -> triggers DEAD_NAME on np_sink1 */
	prev_port = 0xdeadbeefu;
	if (xsys_port_insert_right469(tk, np_victim, np_victim, 20u /* MAKE_SEND */) != 0 ||
	    xsys_mach_port_req_notif469(tk, np_victim, 72 /* MACH_NOTIFY_DEAD_NAME */, 0u, np_sink1, 21u, &prev_port) != 0 ||
	    prev_port != 0u ||
	    xsys_port_mod_refs469(tk, np_victim, 1u /* RECEIVE */, -1) != 0) {
		return 0x94;
	}
	x_zero(&notif_rx, sizeof(notif_rx));
	if (xsys_mach_msg(&notif_rx, 0x102u, 0u, sizeof(notif_rx), np_sink1, 2000u) != 0 ||
	    notif_rx.h.id != 72 /* MACH_NOTIFY_DEAD_NAME */ || notif_rx.val != np_victim) {
		return 0x94;
	}
	(void)xsys_port_mod_refs469(tk, np_victim, 4u /* DEAD_NAME */, -2);
	(void)xsys_port_mod_refs469(tk, np_watch, 1u, -1);
	(void)xsys_port_mod_refs469(tk, np_sink1, 1u, -1);
	(void)xsys_port_mod_refs469(tk, np_sink2, 1u, -1);

	/* === Stage 2 (0xa1..0xa4): Classic 32-Bit vm_map MIG (3801..3811, 3817 — 12 MIG Routines incl. 3806 vm_read_list) === */
	uint32_t va_src = 0u, va_dst = 0u, va_ovr = 0u, va_stg = 0u;
	if (mig_vm32_alloc469(tk, rp, &va_src, 8192u, 1 /* VM_FLAGS_ANYWHERE */) != 0 ||
	    mig_vm32_alloc469(tk, rp, &va_dst, 8192u, 1) != 0 ||
	    mig_vm32_alloc469(tk, rp, &va_ovr, 4096u, 1) != 0 ||
	    mig_vm32_alloc469(tk, rp, &va_stg, 4096u, 1) != 0) {
		return 0xa1;
	}
	uint32_t *p_stg = (uint32_t *)va_stg;
	uint32_t *p_src1 = (uint32_t *)(va_src + 4096u);
	for (uint32_t i = 0u; i < 1024u; i++) {
		p_stg[i] = 0x46900000u ^ i;
		p_src1[i] = 0x3806cafeu ^ i;
	}
	int32_t disp = 0, refc = 0;
	if (mig_vm32_write469(tk, rp, va_src, va_stg, 4096u) != 0 || /* 3807 vm_write */
	    ((uint32_t *)va_src)[0] != 0x46900000u || ((uint32_t *)va_src)[511] != (0x46900000u ^ 511u) ||
	    mig_vm32_3u32_469(tk, rp, 3811 /* vm_behavior_set */, va_src, 8192u, 2u /* SEQUENTIAL */) != 0 ||
	    mig_vm32_3u32_469(tk, rp, 3804 /* vm_inherit */, va_src, 8192u, 1u /* VM_INHERIT_COPY */) != 0 ||
	    mig_vm32_3u32_469(tk, rp, 3810 /* vm_msync */, va_src, 8192u, 0x10u /* VM_SYNC_DEACTIVATE */) != 0 ||
	    mig_vm32_page_query469(tk, rp, va_src, &disp, &refc) != 0 || /* 3817 vm_map_page_query */
	    (disp & 1) == 0 || refc < 1) {
		return 0xa2;
	}
	uint32_t rd_va = 0u, rd_cnt = 0u, ovr_sz = 0u;
	if (mig_vm32_read469(tk, rp, va_src, 4096u, &rd_va, &rd_cnt) != 0 || /* 3805 vm_read */
	    rd_cnt != 4096u || ((uint32_t *)rd_va)[0] != 0x46900000u || ((uint32_t *)rd_va)[1023] != (0x46900000u ^ 1023u)) {
		return 0xa2;
	}
	(void)mig_vm32_2u32_469(tk, rp, 3802 /* vm_deallocate */, rd_va, 4096u);

	if (mig_vm32_3u32_469(tk, rp, 3808 /* vm_copy */, va_src, 8192u, va_dst) != 0 ||
	    ((uint32_t *)va_dst)[0] != 0x46900000u ||
	    ((uint32_t *)(va_dst + 4096u))[0] != 0x3806cafeu ||
	    mig_vm32_read_ovr469(tk, rp, va_src + 4096u, 256u, va_ovr, &ovr_sz) != 0 || /* 3809 vm_read_overwrite */
	    ovr_sz != 256u || ((uint32_t *)va_ovr)[0] != 0x3806cafeu || ((uint32_t *)va_ovr)[63] != (0x3806cafeu ^ 63u)) {
		return 0xa3;
	}
	/* 3806 vm_read_list (2,084 B request / 2,048 B vm_read_entry_t — live test of #468 mach_types.defs fix!) */
	x_zero(&g_vrl_req469, sizeof(g_vrl_req469));
	x_zero(&g_vrl_rep469, sizeof(g_vrl_rep469));
	g_vrl_req469.h.bits = 19u | (21u << 8);
	g_vrl_req469.h.size = sizeof(g_vrl_req469);
	g_vrl_req469.h.remote = tk;
	g_vrl_req469.h.local = rp;
	g_vrl_req469.h.id = 3806;
	g_vrl_req469.ndr[1] = 1u;
	g_vrl_req469.list[0].address = va_src;
	g_vrl_req469.list[0].size = 4096u;
	g_vrl_req469.list[1].address = va_src + 4096u;
	g_vrl_req469.list[1].size = 4096u;
	g_vrl_req469.count = 2u;
	if (mig_rpc469(&g_vrl_req469, sizeof(g_vrl_req469), &g_vrl_rep469, sizeof(g_vrl_rep469), rp, 3906) != 0 ||
	    g_vrl_rep469.rc != 0 ||
	    g_vrl_rep469.list[0].address == 0u || g_vrl_rep469.list[1].address == 0u ||
	    ((uint32_t *)g_vrl_rep469.list[0].address)[0] != 0x46900000u ||
	    ((uint32_t *)g_vrl_rep469.list[1].address)[0] != 0x3806cafeu) {
		return 0xa4;
	}
	(void)mig_vm32_2u32_469(tk, rp, 3802, g_vrl_rep469.list[0].address, 4096u);
	(void)mig_vm32_2u32_469(tk, rp, 3802, g_vrl_rep469.list[1].address, 4096u);
	if (mig_vm32_protect469(tk, rp, va_dst, 8192u, 0u, 1u /* VM_PROT_READ */) != 0 ||
	    mig_vm32_2u32_469(tk, rp, 3802, va_src, 8192u) != 0 ||
	    mig_vm32_2u32_469(tk, rp, 3802, va_dst, 8192u) != 0 ||
	    mig_vm32_2u32_469(tk, rp, 3802, va_ovr, 4096u) != 0 ||
	    mig_vm32_2u32_469(tk, rp, 3802, va_stg, 4096u) != 0) {
		return 0xa4;
	}

	/* === Stage 3 (0xb1..0xb2): pipe(42), mknod(14)/mknodat(554)/mkfifo_extended(291), setegid(182), 96B user32_stat & access_extended(284) === */
	int pfd[2] = { -1, -1 };
	char pbuf[16];
	x_zero(pbuf, sizeof(pbuf));
	if (xsys_pipe469(pfd) != 0 || pfd[0] < 0 || pfd[1] < 0 || pfd[0] == pfd[1] ||
	    xsys_write(pfd[1], "PIPE42_469!", 11u) != 11 ||
	    xsys_read(pfd[0], pbuf, 11u) != 11 || !x_memeq(pbuf, "PIPE42_469!", 11u)) {
		return 0xb1;
	}
	xsys_close(pfd[0]); xsys_close(pfd[1]);
	if (xsys_setegid469(0u) != 0) return 0xb1;

	(void)xsys_unlink453("/tmp/fifo_mn469");
	(void)xsys_unlink453("/tmp/fifo_mna469");
	(void)xsys_unlink453("/tmp/fifo_ext469");
	(void)xsys_unlink453("/tmp/st469.lnk");
	(void)xsys_unlink453("/tmp/st469.dat");
	if (xsys_mknod469("/tmp/fifo_mn469", 0010644 /* S_IFIFO|0644 */, 0) != 0 ||
	    xsys_mknodat469(-2 /* AT_FDCWD */, "/tmp/fifo_mna469", 0010600, 0) != 0 ||
	    xsys_mkfifo_ext469("/tmp/fifo_ext469", 0u, 0u, 0640, (const void *)0) != 0) {
		return 0xb1;
	}
	int sfd = xsys_open("/tmp/st469.dat", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	if (sfd < 0 || xsys_write(sfd, "CLASSIC_STAT32_EXTENDED_PAYLOAD_469!!", 37u) != 37 ||
	    xsys_symlink469("/tmp/st469.dat", "/tmp/st469.lnk") != 0) {
		if (sfd >= 0) xsys_close(sfd);
		return 0xb1;
	}
	struct user32_stat469 st_a, st_b, st_c, st_d, st_e, st_f, st_g, st_fifo;
	uint32_t xsz1 = 0u, xsz2 = 0u, xsz3 = 0u;
	x_zero(&st_a, sizeof(st_a)); x_zero(&st_b, sizeof(st_b)); x_zero(&st_c, sizeof(st_c));
	x_zero(&st_d, sizeof(st_d)); x_zero(&st_e, sizeof(st_e)); x_zero(&st_f, sizeof(st_f));
	x_zero(&st_g, sizeof(st_g)); x_zero(&st_fifo, sizeof(st_fifo));
	int st_ok = (xsys_stat32_469("/tmp/st469.dat", &st_a) == 0 && st_a.st_size == 37ll && (st_a.st_mode & 0170000u) == 0100000u &&
	             xsys_fstat32_469(sfd, &st_b) == 0 && st_b.st_size == 37ll &&
	             xsys_lstat32_469("/tmp/st469.lnk", &st_c) == 0 && (st_c.st_mode & 0170000u) == 0120000u &&
	             xsys_fstatat32_469(-2, "/tmp/st469.lnk", &st_d, 0x0020 /* AT_SYMLINK_NOFOLLOW */) == 0 && (st_d.st_mode & 0170000u) == 0120000u &&
	             xsys_fstatat32_469(-2, "/tmp/fifo_ext469", &st_fifo, 0) == 0 && (st_fifo.st_mode & 0170000u) == 0010000u &&
	             xsys_stat_ext469("/tmp/st469.dat", &st_e, (void *)0, &xsz1) == 0 && st_e.st_size == 37ll &&
	             xsys_lstat_ext469("/tmp/st469.lnk", &st_f, (void *)0, &xsz2) == 0 && (st_f.st_mode & 0170000u) == 0120000u &&
	             xsys_fstat_ext469(sfd, &st_g, (void *)0, &xsz3) == 0 && st_g.st_size == 37ll);
	xsys_close(sfd);
	if (!st_ok) return 0xb2;

	/* Batch SYS_access_extended (284): 3 descriptors (48 B) + string table (entry 1 chains ad_name_offset=0, entry 2 missing -> ENOENT=2) */
	uint8_t ax_buf[96];
	int ax_res[3] = { -1, -1, -1 };
	x_zero(ax_buf, sizeof(ax_buf));
	struct accessx_desc469 *axd = (struct accessx_desc469 *)ax_buf;
	static const char k_ax_p0[] = "/tmp/st469.dat"; /* 15 B incl NUL -> 48..62 */
	static const char k_ax_p2[] = "/tmp/nope469";   /* 13 B incl NUL -> 63..75 */
	axd[0].ad_name_offset = 48u; axd[0].ad_flags = 0x200 /* _READ_OK */ | 0x400 /* _WRITE_OK */;
	axd[1].ad_name_offset = 0u;  axd[1].ad_flags = 0x8000 /* _RATTR_OK (chained to entry 0) */;
	axd[2].ad_name_offset = 63u; axd[2].ad_flags = 0 /* F_OK */;
	memcpy(ax_buf + 48u, k_ax_p0, sizeof(k_ax_p0));
	memcpy(ax_buf + 63u, k_ax_p2, sizeof(k_ax_p2));
	int ax_rc = xsys_access_ext469(ax_buf, 76u, ax_res, 0u);
	uint32_t ms_va = 0u;
	int ms_ok = (xsys_vm_allocate(tk, &ms_va, 4096u) == 0 && ms_va != 0u &&
	             xsys_msync_nc469((void *)ms_va, 4096u, 0x0010 /* MS_SYNC */) == 0);
	if (ms_va != 0u) (void)xsys_vm_deallocate(tk, ms_va, 4096u);
	(void)xsys_unlink453("/tmp/fifo_mn469");
	(void)xsys_unlink453("/tmp/fifo_mna469");
	(void)xsys_unlink453("/tmp/fifo_ext469");
	(void)xsys_unlink453("/tmp/st469.lnk");
	(void)xsys_unlink453("/tmp/st469.dat");
	if (ax_rc != 0 || ax_res[0] != 0 || ax_res[1] != 0 || ax_res[2] != 2 /* ENOENT */ || !ms_ok) return 0xb2;

	/* === Stage 4 (0xc1..0xc3): 8-Arg SAE connectx(447)/disconnectx(448)/peeloff(449) & Non-Cancelable Socket/SysV/Signal Pipeline === */
	int ls = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 0);
	if (ls < 0) return 0xc1;
	struct sockaddr_in469 laddr, paddr;
	x_zero(&laddr, sizeof(laddr));
	laddr.sin_len = 16u; laddr.sin_family = 2u; laddr.sin_port = 0u; laddr.sin_addr = bswap32_469(0x7f000001u);
	uint32_t alen = 16u;
	if (xsys_bind442(ls, &laddr, 16u) != 0 || xsys_getsockname447(ls, &laddr, &alen) != 0 ||
	    laddr.sin_port == 0u || xsys_listen447(ls, 4) != 0) {
		xsys_close(ls); return 0xc1;
	}
	int cx_cli = xsys_socket442(2, 1, 0);
	if (cx_cli < 0) { xsys_close(ls); return 0xc1; }
	struct sa_endpoints32_469 ep;
	x_zero(&ep, sizeof(ep));
	ep.sae_dstaddr = (uint32_t)&laddr;
	ep.sae_dstaddrlen = 16u;
	struct iovec32_469 cx_iov[2] = {
		{ (uint32_t)"CX447_", 6u },
		{ (uint32_t)"FAST!", 5u },
	};
	if (xsys_fcntl_nc468(cx_cli, 4 /* F_SETFL */, 4u /* O_NONBLOCK */) != 0) {
		xsys_close(cx_cli); xsys_close(ls); return 0xc1;
	}
	uint32_t cx_sent = 0u, cx_cid = 0u;
	int cx_rc = xsys_connectx469(cx_cli, &ep, 0u /* SAE_ASSOCID_ANY */, 0u, cx_iov, 2u, &cx_sent, &cx_cid);
	if ((cx_rc != 0 && cx_rc != -36 /* -EINPROGRESS */) || cx_sent != 11u) {
		xsys_close(cx_cli); xsys_close(ls); return 0xc1;
	}
	uint32_t ps_ls[2] = { 0u, 0u };
	ps_ls[(uint32_t)ls >> 5] |= (1u << ((uint32_t)ls & 31u));
	int32_t ps_ts[2] = { 1, 0 };
	if (xsys_pselect_nc469(ls + 1, ps_ls, (void *)0, (void *)0, ps_ts, (const void *)0) != 1) {
		xsys_close(cx_cli); xsys_close(ls); return 0xc1;
	}
	x_zero(&paddr, sizeof(paddr)); alen = 16u;
	int cx_srv = xsys_accept_nc469(ls, &paddr, &alen);
	if (cx_srv < 0) { xsys_close(cx_cli); xsys_close(ls); return 0xc1; }
	(void)xsys_fcntl_nc468(cx_cli, 4 /* F_SETFL */, 0u);
	uint32_t ps_in[2] = { 0u, 0u };
	ps_in[(uint32_t)cx_srv >> 5] |= (1u << ((uint32_t)cx_srv & 31u));
	char cx_rx[16]; x_zero(cx_rx, sizeof(cx_rx));
	uint32_t fromlen = 16u;
	int cx_ok = (xsys_pselect_nc469(cx_srv + 1, ps_in, (void *)0, (void *)0, ps_ts, (const void *)0) == 1 &&
	             xsys_recvfrom_nc469(cx_srv, cx_rx, 11u, 0, &paddr, &fromlen) == 11 &&
	             x_memeq(cx_rx, "CX447_FAST!", 11u) &&
	             xsys_peeloff469(cx_cli, 0u) == 0 &&
	             xsys_disconnectx469(cx_cli, 123u /* bad aid -> -EINVAL */, 0u) == -22 &&
	             xsys_disconnectx469(cx_cli, 0u /* SAE_ASSOCID_ANY */, cx_cid) == 0);
	xsys_close(cx_srv); xsys_close(cx_cli);
	if (!cx_ok) { xsys_close(ls); return 0xc1; }

	/* connect_nocancel(409) + accept_nocancel(404) + select_nocancel(407) + sendmsg_nocancel(402) + recvmsg_nocancel(401) + UDP sendto_nocancel(413)/poll_nocancel(417)/recvfrom_nocancel(403) */
	int nc_cli = xsys_socket442(2, 1, 0);
	if (nc_cli < 0 || xsys_connect_nc469(nc_cli, &laddr, 16u) != 0) {
		if (nc_cli >= 0) xsys_close(nc_cli);
		xsys_close(ls); return 0xc2;
	}
	alen = 16u;
	int nc_srv = xsys_accept_nc469(ls, &paddr, &alen);
	xsys_close(ls);
	if (nc_srv < 0) { xsys_close(nc_cli); return 0xc2; }
	struct iovec32_469 tx_iov[2] = { { (uint32_t)"MSG402_", 7u }, { (uint32_t)"469!", 4u } };
	struct msghdr32_469 mhdr;
	x_zero(&mhdr, sizeof(mhdr));
	mhdr.msg_iov = (uint32_t)tx_iov; mhdr.msg_iovlen = 2;
	uint32_t sel_ou[2] = { 0u, 0u }, sel_in[2] = { 0u, 0u };
	sel_ou[(uint32_t)nc_cli >> 5] |= (1u << ((uint32_t)nc_cli & 31u));
	sel_in[(uint32_t)nc_srv >> 5] |= (1u << ((uint32_t)nc_srv & 31u));
	int32_t tv[2] = { 1, 0 };
	char rbuf1[8], rbuf2[8]; x_zero(rbuf1, sizeof(rbuf1)); x_zero(rbuf2, sizeof(rbuf2));
	struct iovec32_469 rx_iov[2] = { { (uint32_t)rbuf1, 7u }, { (uint32_t)rbuf2, 4u } };
	struct msghdr32_469 rmhdr; x_zero(&rmhdr, sizeof(rmhdr));
	rmhdr.msg_iov = (uint32_t)rx_iov; rmhdr.msg_iovlen = 2;
	int sm_ok = (xsys_select_nc469(nc_cli + 1, (void *)0, sel_ou, (void *)0, tv) == 1 &&
	             xsys_sendmsg_nc469(nc_cli, &mhdr, 0) == 11 &&
	             xsys_select_nc469(nc_srv + 1, sel_in, (void *)0, (void *)0, tv) == 1 &&
	             xsys_recvmsg_nc469(nc_srv, &rmhdr, 0) == 11 &&
	             x_memeq(rbuf1, "MSG402_", 7u) && x_memeq(rbuf2, "469!", 4u));
	xsys_close(nc_srv); xsys_close(nc_cli);
	if (!sm_ok) return 0xc2;

	int us = xsys_socket442(2, 2 /* SOCK_DGRAM */, 0);
	if (us < 0) return 0xc2;
	x_zero(&laddr, sizeof(laddr));
	laddr.sin_len = 16u; laddr.sin_family = 2u; laddr.sin_addr = bswap32_469(0x7f000001u);
	alen = 16u;
	struct pollfd469 pfd_u = { us, 0x0001 /* POLLIN */, 0 };
	char urx[16]; x_zero(urx, sizeof(urx));
	fromlen = 16u;
	int u_ok = (xsys_bind442(us, &laddr, 16u) == 0 &&
	            xsys_getsockname447(us, &laddr, &alen) == 0 &&
	            xsys_sendto_nc469(us, "UDP413_OK!", 10u, 0, &laddr, 16u) == 10 &&
	            xsys_poll_nc469(&pfd_u, 1u, 1000) == 1 && (pfd_u.revents & 0x0001) != 0 &&
	            xsys_recvfrom_nc469(us, urx, 10u, 0, &paddr, &fromlen) == 10 &&
	            x_memeq(urx, "UDP413_OK!", 10u));
	xsys_close(us);
	if (!u_ok) return 0xc2;

	/* SysV msgsnd_nocancel(418)/msgrcv_nocancel(419) + __pthread_kill(328) + __sigwait_nocancel(422) + fork child 0x5b */
	int mq = xsys_msgget449(0u /* IPC_PRIVATE */, 01600 /* IPC_CREAT|0600 */);
	if (mq < 0) return 0xc3;
	struct msgbuf469 mtx = { 0x469, "SYSV_NC469!" }, mrx;
	x_zero(&mrx, sizeof(mrx));
	int mq_ok = (xsys_msgsnd_nc469(mq, &mtx, 11u, 0) == 0 &&
	             xsys_msgrcv_nc469(mq, &mrx, 12u, 0x469, 0x0800 /* IPC_NOWAIT */) == 11 &&
	             mrx.mtype == 0x469 && x_memeq(mrx.mtext, "SYSV_NC469!", 11u));
	(void)xsys_msgctl449(mq, 0 /* IPC_RMID */, (void *)0);
	if (!mq_ok) return 0xc3;

	if (xsys_pthread_kill469(0u, 30) != -3 /* -ESRCH */) return 0xc3;
	uint32_t sig_usr1 = (1u << (30 - 1)) /* SIGUSR1 = 30 */, old_sig = 0u;
	int waited_sig = 0;
	if (xsys_sigmask469(1 /* SIG_BLOCK */, &sig_usr1, &old_sig) != 0 ||
	    xsys_kill(self_pid, 30) != 0 ||
	    xsys_sigwait_nc469(&sig_usr1, &waited_sig) != 0 ||
	    waited_sig != 30 ||
	    xsys_sigmask469(3 /* SIG_SETMASK */, &old_sig, (uint32_t *)0) != 0) {
		return 0xc3;
	}

	int32_t is_ch = 0;
	int cpid = xsys_fork_pair453(&is_ch);
	if (is_ch) {
		struct user32_stat469 cst;
		x_zero(&cst, sizeof(cst));
		int cp[2] = { -1, -1 };
		int cok = (xsys_stat32_469("/etc/motd", &cst) == 0 && cst.st_size == 4096ll && xsys_pipe469(cp) == 0);
		if (cp[0] >= 0) xsys_close(cp[0]);
		if (cp[1] >= 0) xsys_close(cp[1]);
		xsys_exit453(cok ? 0x5b : 0x5c);
	}
	int wst = 0;
	if (cpid <= 0 || xsys_wait4_nocancel467(cpid, &wst, 0, (void *)0) != cpid || ((wst >> 8) & 0xff) != 0x5b) {
		return 0xc3;
	}

	/* === Stage 5 (0xd8..0xdd): 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric-Coral Band 298..318 (0xfd40) + XPC1 "VS469" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker469, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(298u, 318u, 0xfd40u /* Electric-Coral */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4690beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4691;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4692 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0xdb;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "VM32SAE_469", 11u)) {
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xdc;
	struct cf_kv469 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "mockfs_pg"; kvs[0].vtype = 1u; kvs[0].u64_val = (g_sfs469.f_blocks - g_sfs469.f_bfree);
	kvs[1].key = "sae_bytes"; kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)cx_sent;
	kvs[2].key = "status";    kvs[2].vtype = 2u; kvs[2].ptr_val = "VS469"; kvs[2].ptr_len = 5u;
	kvs[3].key = "vm32_ops";  kvs[3].vtype = 1u; kvs[3].u64_val = 12ull;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4693;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = rep_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u;
	rpc_tx.ool_type = 1u;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)bp_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4694) return 0xdd;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	return 0x92;
}
