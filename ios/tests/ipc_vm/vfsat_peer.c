typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef short int16_t;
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

struct xcf_kv446 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct sockaddr_un446 {
	uint8_t sun_len;
	uint8_t sun_family;
	char    sun_path[104];
};

#pragma pack(push, 4)
struct stat64_32_446 {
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

struct xucred446 {
	uint32_t cr_version;
	uint32_t cr_uid;
	int16_t  cr_ngroups;
	uint16_t _pad10;
	uint32_t cr_groups[16];
};

struct itimerval32_446 {
	uint32_t it_interval_sec;
	int32_t  it_interval_usec;
	uint32_t it_value_sec;
	int32_t  it_value_usec;
};

struct timeval32_446 {
	uint32_t tv_sec;
	int32_t  tv_usec;
};

struct kevent64_446 {
	uint64_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t  data;
	uint64_t udata;
	uint64_t ext[2];
};

struct timespec32_446 {
	uint32_t tv_sec;
	int32_t  tv_nsec;
};
#pragma pack(pop)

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
extern int xsys_kqueue(void);
extern int xsys_kevent64(int kq, const void *chg, int nchg, void *ev, int nev, uint32_t flags, const void *timeout);
extern int xsys_sigprocmask(int how, const uint32_t *mask, uint32_t *omask);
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

extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen);

extern int xsys_chdir446(const char *path);
extern int xsys_fchdir446(int fd);
extern int xsys_symlink446(const char *target, const char *linkpath);
extern int xsys_readlink446(const char *path, char *buf, int bufsz);
extern int xsys_setitimer446(uint32_t which, const void *itv, void *oitv);
extern int xsys_getitimer446(uint32_t which, void *itv);
extern int xsys_gettimeofday446(void *tp, void *tzp, uint64_t *mat);
extern int xsys_socketpair446(int dom, int type, int proto, int *rsv);
extern int xsys_openat446(int dfd, const char *path, int flags, int mode);
extern int xsys_renameat446(int fdfd, const char *from, int tdfd, const char *to);
extern int xsys_faccessat446(int dfd, const char *path, int amode, int flag);
extern int xsys_fchmodat446(int dfd, const char *path, int mode, int flag);
extern int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_readlinkat446(int dfd, const char *path, char *buf, uint32_t bufsz);
extern int xsys_symlinkat446(const char *target, int dfd, const char *linkpath);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);

static volatile uint32_t g_ctor446 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void vfsatpeer446_ctor(void) {
	g_ctor446 = xsys_step_order(2u);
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

static void wq_vfsat_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4460u + slot, 0xcc60u ^ (slot << 4));
	uint32_t old, next;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		uint32_t st = 0u;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
		if (st == 0u) break;
	} while (1);
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_done_mask) : "memory");
		next = old | (1u << slot);
		uint32_t st = 0u;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_done_mask), "r"(next) : "memory");
		if (st == 0u) break;
	} while (1);
}

int main(int argc, char **argv) {
	if (g_ctor446 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--vfsat-peer-446")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. Guarded Mach Bootstrap Registration & XPC1 Request Handshake */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd4;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4460beefu, 0u, &gport) != 0 || gport == 0u) return 0xd4;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1;
		uint16_t sp_pad2;
		uint8_t  sp_disp, sp_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t  tr[64];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4461;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd4;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd5;
	if (req_msg.id != 0x4462 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) {
		return 0xd5;
	}
	uint32_t reply_port = req_msg.remote;
	uint32_t sup_pid = req_msg.sup_pid;
	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "vfsat_peer", 10u) ||
	    xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	    vt != 3u || tk_len != 12u || !x_memeq(tk_ptr, "VFSATPEER446", 12u)) {
		return 0xd5;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* 2. Full POSIX.1-2008 / Darwin *at() Directory-FD Relative VFS & Writable Symbolic Link Suite */
	(void)xsys_unlinkat446(-2 /* AT_FDCWD */, "/tmp/atdir446/rel_link", 0);
	(void)xsys_unlinkat446(-2, "/tmp/atdir446/moved_link", 0);
	(void)xsys_unlinkat446(-2, "/tmp/atdir446/sub/target.txt", 0);
	(void)xsys_unlinkat446(-2, "/tmp/atdir446/sub", 0x0080 /* AT_REMOVEDIR */);
	(void)xsys_unlinkat446(-2, "/tmp/atdir446", 0x0080);

	if (xsys_mkdirat446(-2 /* AT_FDCWD */, "/tmp/atdir446", 0755) != 0) return 0xd6;
	int dfd = xsys_open("/tmp/atdir446", 0u, 0u);
	if (dfd < 0) return 0xd6;

	if (xsys_mkdirat446(dfd, "sub", 0755) != 0) { xsys_close(dfd); return 0xd6; }
	int tfd = xsys_openat446(dfd, "sub/target.txt", 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0644);
	if (tfd < 0) { xsys_close(dfd); return 0xd6; }
	const char *sym_payload = "VFSAT446_SYMLINK_PAYLOAD"; /* 24 B */
	if (xsys_write(tfd, sym_payload, 24u) != 24) { xsys_close(tfd); xsys_close(dfd); return 0xd6; }
	xsys_close(tfd);

	if (xsys_symlinkat446("sub/target.txt", dfd, "rel_link") != 0) { xsys_close(dfd); return 0xd7; }
	char lbuf[64];
	x_zero(lbuf, sizeof(lbuf));
	int rllen = xsys_readlinkat446(dfd, "rel_link", lbuf, sizeof(lbuf));
	if (rllen != 14 || !x_memeq(lbuf, "sub/target.txt", 14u)) { xsys_close(dfd); return 0xd7; }

	/* O_NOFOLLOW (0x0100) on symlink must fail with -ELOOP (-62), while normal openat traverses symlink */
	if (xsys_openat446(dfd, "rel_link", 0x0100 /* O_NOFOLLOW */, 0) != -62 /* -ELOOP */) {
		xsys_close(dfd); return 0xd8;
	}
	int ffd = xsys_openat446(dfd, "rel_link", 0, 0);
	if (ffd < 0) { xsys_close(dfd); return 0xd8; }
	char pbuf[32];
	x_zero(pbuf, sizeof(pbuf));
	int prn = xsys_read(ffd, pbuf, sizeof(pbuf));
	xsys_close(ffd);
	if (prn != 24 || !x_memeq(pbuf, sym_payload, 24u)) { xsys_close(dfd); return 0xd8; }

	/* fstatat64 (470): AT_SYMLINK_NOFOLLOW (0x0020) vs follow (0) */
	struct stat64_32_446 st_lnk, st_reg;
	x_zero(&st_lnk, sizeof(st_lnk));
	x_zero(&st_reg, sizeof(st_reg));
	if (xsys_fstatat64_446(dfd, "rel_link", &st_lnk, 0x0020 /* AT_SYMLINK_NOFOLLOW */) != 0 ||
	    (st_lnk.st_mode & 0170000u) != 0120000u /* S_IFLNK */ || st_lnk.st_size != 14ll ||
	    xsys_fstatat64_446(dfd, "rel_link", &st_reg, 0) != 0 ||
	    (st_reg.st_mode & 0170000u) != 0100000u /* S_IFREG */ || st_reg.st_size != 24ll) {
		xsys_close(dfd); return 0xd9;
	}

	/* fchmodat (467) + faccessat (466) + renameat (465) + fchdir (13) + readlink (58) */
	if (xsys_fchmodat446(dfd, "sub/target.txt", 0640, 0) != 0 ||
	    xsys_fstatat64_446(dfd, "sub/target.txt", &st_reg, 0) != 0 ||
	    (st_reg.st_mode & 0777u) != 0640u ||
	    xsys_faccessat446(dfd, "sub/target.txt", 6 /* R_OK|W_OK */, 0) != 0 ||
	    xsys_faccessat446(dfd, "sub/no_such_file", 4 /* R_OK */, 0) != -2 /* -ENOENT */) {
		xsys_close(dfd); return 0xda;
	}

	if (xsys_renameat446(dfd, "rel_link", dfd, "moved_link") != 0) { xsys_close(dfd); return 0xdb; }
	int root_fd = xsys_open("/", 0u, 0u);
	if (root_fd < 0) { xsys_close(dfd); return 0xdb; }
	char lbuf2[64];
	x_zero(lbuf2, sizeof(lbuf2));
	int fch_ok = (xsys_fchdir446(dfd) == 0 && xsys_readlink446("moved_link", lbuf2, sizeof(lbuf2)) == 14 &&
	              x_memeq(lbuf2, "sub/target.txt", 14u));
	(void)xsys_fchdir446(root_fd);
	xsys_close(root_fd);
	if (!fch_ok) { xsys_close(dfd); return 0xdb; }

	/* Zero-residue *at() cleanup */
	if (xsys_unlinkat446(dfd, "moved_link", 0) != 0 ||
	    xsys_unlinkat446(dfd, "sub/target.txt", 0) != 0 ||
	    xsys_unlinkat446(dfd, "sub", 0x0080 /* AT_REMOVEDIR */) != 0) {
		xsys_close(dfd); return 0xdc;
	}
	xsys_close(dfd);
	if (xsys_unlinkat446(-2 /* AT_FDCWD */, "/tmp/atdir446", 0x0080 /* AT_REMOVEDIR */) != 0) return 0xdc;

	/* 3. Cross-Process AF_UNIX Peer Identity, Credentials & Audit Token (LOCAL_PEERCRED/PID/EPID/UUID/TOKEN + SO_NREAD + socketpair 135) */
	int ufd = xsys_socket442(1 /* AF_UNIX */, 1 /* SOCK_STREAM */, 0);
	if (ufd < 0) return 0xdd;
	struct sockaddr_un446 sun;
	x_zero(&sun, sizeof(sun));
	const char *spath = "/tmp/peer446.sock"; /* 17 chars */
	sun.sun_len = 19u;
	sun.sun_family = 1u;
	memcpy(sun.sun_path, spath, 18u);
	if (xsys_connect443(ufd, &sun, 19u) != 0) { xsys_close(ufd); return 0xdd; }

	struct xucred446 xcr;
	x_zero(&xcr, sizeof(xcr));
	uint32_t crlen = sizeof(xcr);
	int32_t peer_pid = 0, peer_epid = 0;
	uint32_t pidlen = 4u, epidlen = 4u;
	uint8_t peer_uuid[16];
	uint32_t uuidlen = 16u;
	uint32_t peer_tok[8];
	uint32_t toklen = 32u;
	x_zero(peer_uuid, sizeof(peer_uuid));
	x_zero(peer_tok, sizeof(peer_tok));
	if (xsys_getsockopt443(ufd, 0 /* SOL_LOCAL */, 1 /* LOCAL_PEERCRED */, &xcr, &crlen) != 0 ||
	    crlen != sizeof(xcr) || xcr.cr_version != 0u || xcr.cr_uid != 0u || xcr.cr_ngroups < 1 ||
	    xsys_getsockopt443(ufd, 0, 2 /* LOCAL_PEERPID */, &peer_pid, &pidlen) != 0 ||
	    (uint32_t)peer_pid != sup_pid ||
	    xsys_getsockopt443(ufd, 0, 3 /* LOCAL_PEEREPID */, &peer_epid, &epidlen) != 0 ||
	    (uint32_t)peer_epid != sup_pid ||
	    xsys_getsockopt443(ufd, 0, 4 /* LOCAL_PEERUUID */, peer_uuid, &uuidlen) != 0 ||
	    uuidlen != 16u ||
	    xsys_getsockopt443(ufd, 0, 6 /* LOCAL_PEERTOKEN */, peer_tok, &toklen) != 0 ||
	    toklen != 32u || peer_tok[5] != sup_pid) {
		xsys_close(ufd); return 0xde;
	}

	int32_t nread = 0;
	for (uint32_t tr = 0u; tr < 40000u; tr++) {
		uint32_t nrlen = 4u;
		if (xsys_getsockopt443(ufd, 0xffff /* SOL_SOCKET */, 0x1020 /* SO_NREAD */, &nread, &nrlen) == 0 && nread == 36) {
			break;
		}
		xsys_swtch_pri();
	}
	char uframe[40];
	x_zero(uframe, sizeof(uframe));
	if (nread != 36 || xsys_read(ufd, uframe, 36u) != 36 ||
	    !x_memeq(uframe, "UNIX_PEERCRED_TOKEN_FRAME_446_OK!!!", 36u) ||
	    xsys_write(ufd, "PEER446_ACK", 12u) != 12) {
		xsys_close(ufd); return 0xdf;
	}
	xsys_close(ufd);

	int sv[2] = { -1, -1 };
	if (xsys_socketpair446(1 /* AF_UNIX */, 1 /* SOCK_STREAM */, 0, sv) != 0 || sv[0] < 0 || sv[1] < 0) return 0xe0;
	int32_t sv_pid = 0;
	uint32_t sv_plen = 4u;
	char sv_rx[16];
	x_zero(sv_rx, sizeof(sv_rx));
	int sv_ok = (xsys_getsockopt443(sv[0], 0, 2 /* LOCAL_PEERPID */, &sv_pid, &sv_plen) == 0 &&
	             sv_pid == self_pid &&
	             xsys_write(sv[0], "SVPAIR446", 9u) == 9 &&
	             xsys_read(sv[1], sv_rx, 9u) == 9 &&
	             x_memeq(sv_rx, "SVPAIR446", 9u));
	xsys_close(sv[0]);
	xsys_close(sv[1]);
	if (!sv_ok) return 0xe0;

	/* 4. POSIX Real-Time Interval Timer (SYS_setitimer 83 / getitimer 86 ITIMER_REAL) + kqueue EVFILT_SIGNAL (-6) SIGALRM (14) + gettimeofday (116) */
	uint32_t alrm_mask = (1u << 13); /* sigmask(SIGALRM = 14) */
	if (xsys_sigprocmask(1 /* SIG_BLOCK */, &alrm_mask, 0) != 0) return 0xe1;
	int kq = xsys_kqueue();
	if (kq < 0) return 0xe1;
	struct kevent64_446 kev_chg, kev_out;
	x_zero(&kev_chg, sizeof(kev_chg));
	kev_chg.ident = 14ull; /* SIGALRM */
	kev_chg.filter = -6;   /* EVFILT_SIGNAL */
	kev_chg.flags = 0x0005u; /* EV_ADD | EV_ENABLE */
	if (xsys_kevent64(kq, &kev_chg, 1, 0, 0, 0u, 0) < 0) { xsys_close(kq); return 0xe1; }

	struct timeval32_446 tv0, tv1;
	uint64_t mat0 = 0ull, mat1 = 0ull;
	x_zero(&tv0, sizeof(tv0));
	x_zero(&tv1, sizeof(tv1));
	if (xsys_gettimeofday446(&tv0, 0, &mat0) != 0 || mat0 == 0ull) { xsys_close(kq); return 0xe1; }

	struct itimerval32_446 itv_arm, itv_old, itv_cur, itv_zero, itv_prev;
	x_zero(&itv_arm, sizeof(itv_arm));
	x_zero(&itv_old, sizeof(itv_old));
	x_zero(&itv_cur, sizeof(itv_cur));
	x_zero(&itv_zero, sizeof(itv_zero));
	x_zero(&itv_prev, sizeof(itv_prev));
	itv_arm.it_interval_usec = 10000; /* 10 ms periodic */
	itv_arm.it_value_usec    = 10000;
	if (xsys_setitimer446(0u /* ITIMER_REAL */, &itv_arm, &itv_old) != 0 ||
	    xsys_getitimer446(0u, &itv_cur) != 0 || itv_cur.it_interval_usec != 10000) {
		xsys_close(kq); return 0xe2;
	}

	uint32_t alrm_ticks = 0u;
	struct timespec32_446 kto = { 2u, 0 };
	for (uint32_t round = 0u; round < 8u && alrm_ticks < 2u; round++) {
		x_zero(&kev_out, sizeof(kev_out));
		int nkev = xsys_kevent64(kq, 0, 0, &kev_out, 1, 0u, &kto);
		if (nkev == 1 && kev_out.filter == -6 && kev_out.ident == 14ull && kev_out.data > 0ll) {
			alrm_ticks += (uint32_t)kev_out.data;
		}
	}
	if (xsys_setitimer446(0u, &itv_zero, &itv_prev) != 0 || itv_prev.it_interval_usec != 10000) {
		xsys_close(kq); return 0xe2;
	}
	xsys_close(kq);
	if (alrm_ticks < 2u || xsys_gettimeofday446(&tv1, 0, &mat1) != 0 || mat1 <= mat0) return 0xe2;

	/* 5. 4-Core GCD Workqueue + dlclose + ST7789 Amethyst-Violet Band 268..292 (0x981f) + XPC1 CoW OOL bplist00 */
	uint32_t wfn = (uint32_t)&wq_vfsat_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xe3;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xe3;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe3;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(268u, 292u, 0x981fu /* Amethyst-Violet */, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe5;
	struct xcf_kv446 kvs[5] = {
		{ "status",      2u, 0ull,                       "VP446", 5u },
		{ "wq_xor",      1u, (uint64_t)g_plug_xor,       0,       0u },
		{ "symlink_len", 1u, (uint64_t)(uint32_t)rllen,  0,       0u },
		{ "peer_pid",    1u, (uint64_t)(uint32_t)peer_pid, 0,     0u },
		{ "alrm_ticks",  1u, (uint64_t)alrm_ticks,       0,       0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe5;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4463;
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
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4464) return 0xe5;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4460beefu, 0u) != 0) return 0xe5;
	xsys_mach_port_dealloc(tk, rport);
	return 0x7b;
}
