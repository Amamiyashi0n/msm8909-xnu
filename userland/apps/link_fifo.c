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

struct xcf_kv447 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct sockaddr_in447 {
	uint8_t  sin_len;
	uint8_t  sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t  sin_zero[8];
};

struct sa_endpoints32_447 {
	uint32_t sae_srcif;
	uint32_t sae_srcaddr;
	uint32_t sae_srcaddrlen;
	uint32_t sae_dstaddr;
	uint32_t sae_dstaddrlen;
};

struct iovec32_447 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct msghdr32_447 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

struct msghdr_x32_447 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
	uint32_t msg_datalen;
};

struct cmsghdr32_447 {
	uint32_t cmsg_len;
	int32_t  cmsg_level;
	int32_t  cmsg_type;
};

struct tcp_conn_info447 {
	uint8_t  tcpi_state;
	uint8_t  tcpi_snd_wscale;
	uint8_t  tcpi_rcv_wscale;
	uint8_t  _pad1;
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
struct stat64_32_447 {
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

struct timeval32_447 {
	uint32_t tv_sec;
	int32_t  tv_usec;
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

extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen);

extern int xsys_openat446(int dfd, const char *path, int flags, int mode);
extern int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_symlinkat446(const char *target, int dfd, const char *linkpath);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);

extern int xsys_link447(const char *path, const char *link);
extern int xsys_linkat447(int fd1, const char *path, int fd2, const char *link, int flag);
extern int xsys_clonefileat447(int sdfd, const char *src, int ddfd, const char *dst, uint32_t flags);
extern int xsys_fclonefileat447(int sfd, int ddfd, const char *dst, uint32_t flags);
extern int xsys_mkfifoat447(int dfd, const char *path, int mode);
extern int xsys_umask447(int newmask);
extern int xsys_chown447(const char *path, int uid, int gid);
extern int xsys_fchown447(int fd, int uid, int gid);
extern int xsys_fchownat447(int dfd, const char *path, int uid, int gid, int flag);
extern int xsys_utimes447(const char *path, const void *tptr);
extern int xsys_futimes447(int fd, const void *tptr);
extern int xsys_freadlink447(int fd, char *buf, uint32_t bufsz);
extern int xsys_getsockname447(int s, void *addr, uint32_t *alen);
extern int xsys_recvmsg447(int s, void *msg, int flags);
extern int xsys_sendmsg447(int s, const void *msg, int flags);
extern int xsys_connectx447(int s, const void *ep, uint32_t aid, uint32_t flags, const void *iov, uint32_t iovcnt, uint32_t *len, uint32_t *cid);
extern int xsys_disconnectx447(int s, uint32_t aid, uint32_t cid);
extern int xsys_recvmsg_x447(int s, void *msgp, uint32_t cnt, int flags);
extern int xsys_sendmsg_x447(int s, const void *msgp, uint32_t cnt, int flags);
extern int xsys_getppid447(void);
extern int xsys_getpgrp447(void);
extern int xsys_setpgid447(int pid, int pgid);
extern int xsys_getpgid447(int pid);
extern int xsys_getsid447(int pid);
extern int xsys_issetugid447(void);

static volatile uint32_t g_ctor447 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void linkfifo447_ctor(void) {
	g_ctor447 = xsys_step_order(2u);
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

static uint16_t x_htons(uint16_t v) {
	return (uint16_t)((v << 8) | (v >> 8));
}

static uint32_t x_htonl(uint32_t v) {
	return ((v & 0xffu) << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | ((v >> 24) & 0xffu);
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

static void wq_linkfifo_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4470u + slot, 0xdd70u ^ (slot << 4));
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
	if (g_ctor447 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--link-fifo-447")) return 0xd2;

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
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4470beefu, 0u, &gport) != 0 || gport == 0u) return 0xd4;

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
	reg_msg.id = 0x4471;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd4;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd5;
	if (req_msg.id != 0x4472 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) {
		return 0xd5;
	}
	uint32_t reply_port = req_msg.remote;
	uint32_t sup_pid = req_msg.sup_pid;
	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	uint64_t tcp_port_u64 = 0ull;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 9u || !x_memeq(op_ptr, "link_fifo", 9u) ||
	    xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	    vt != 3u || tk_len != 11u || !x_memeq(tk_ptr, "LINKFIFO447", 11u) ||
	    xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "tcp_port", &vt, &tcp_port_u64, 0, 0) != 0 ||
	    vt != 1u || tcp_port_u64 == 0ull) {
		return 0xd5;
	}
	uint16_t tcp_port = (uint16_t)tcp_port_u64;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* Verify process hierarchy & self process-group promotion in spawned dynamic PIE child (session0 s_sid == 0) */
	if ((uint32_t)xsys_getppid447() != sup_pid || xsys_issetugid447() != 0 ||
	    xsys_getpgrp447() < 0 || xsys_getpgid447(0) != xsys_getpgrp447() || xsys_getsid447(0) < 0 ||
	    xsys_setpgid447(0, 0) != 0 || xsys_getpgrp447() != self_pid || xsys_getpgid447(self_pid) != self_pid) {
		return 0xd6;
	}

	/* 2. Reference-Counted Hard Links (9/471), Atomic Clones (462/517), mkfifoat (553), Ownership/Umask/Times/Freadlink */
	(void)xsys_unlinkat446(-2, "/tmp/lf447/umask_probe", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/base.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/sym_base", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/hlink1.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/hlink2.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/clone1.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/clone2.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447/rel.fifo", 0);
	(void)xsys_unlinkat446(-2, "/tmp/lf447", 0x0080);

	if (xsys_mkdirat446(-2, "/tmp/lf447", 0755) != 0) return 0xd7;
	int dfd = xsys_open("/tmp/lf447", 0u, 0u);
	if (dfd < 0) return 0xd7;

	int old_um = xsys_umask447(0027);
	int ufd = xsys_openat446(dfd, "umask_probe", 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0666);
	int cur_um = xsys_umask447(old_um >= 0 ? old_um : 0022);
	struct stat64_32_447 st0, st1, st2, stc1, stc2;
	x_zero(&st0, sizeof(st0));
	if (ufd < 0 || cur_um != 0027 || xsys_fstatat64_446(dfd, "umask_probe", &st0, 0) != 0 ||
	    (st0.st_mode & 0777u) != 0640u) {
		if (ufd >= 0) xsys_close(ufd);
		xsys_close(dfd);
		return 0xd7;
	}
	xsys_close(ufd);
	(void)xsys_unlinkat446(dfd, "umask_probe", 0);

	int bfd = xsys_openat446(dfd, "base.dat", 0x0602, 0644);
	if (bfd < 0 || xsys_write(bfd, "HARDLINK447_ORIG_V1!", 20u) != 20) {
		if (bfd >= 0) xsys_close(bfd);
		xsys_close(dfd);
		return 0xd8;
	}
	xsys_close(bfd);

	if (xsys_symlinkat446("/tmp/lf447/base.dat", dfd, "sym_base") != 0) { xsys_close(dfd); return 0xd8; }
	int sym_fd = xsys_open("/tmp/lf447/sym_base", 0x00200000u /* O_SYMLINK */, 0u);
	char frl_buf[48];
	x_zero(frl_buf, sizeof(frl_buf));
	int frl_n = (sym_fd >= 0) ? xsys_freadlink447(sym_fd, frl_buf, sizeof(frl_buf)) : -1;
	if (sym_fd >= 0) xsys_close(sym_fd);
	if (frl_n != 19 || !x_memeq(frl_buf, "/tmp/lf447/base.dat", 19u)) { xsys_close(dfd); return 0xd8; }

	if (xsys_link447("/tmp/lf447/base.dat", "/tmp/lf447/hlink1.dat") != 0 ||
	    xsys_linkat447(dfd, "sym_base", dfd, "hlink2.dat", 0x0040 /* AT_SYMLINK_FOLLOW */) != 0) {
		xsys_close(dfd);
		return 0xd9;
	}
	x_zero(&st0, sizeof(st0)); x_zero(&st1, sizeof(st1)); x_zero(&st2, sizeof(st2));
	if (xsys_fstatat64_446(dfd, "base.dat", &st0, 0) != 0 ||
	    xsys_fstatat64_446(dfd, "hlink1.dat", &st1, 0) != 0 ||
	    xsys_fstatat64_446(dfd, "hlink2.dat", &st2, 0) != 0 ||
	    st0.st_ino == 0ull || st0.st_ino != st1.st_ino || st0.st_ino != st2.st_ino ||
	    st0.st_nlink != 3u || st1.st_nlink != 3u || st2.st_nlink != 3u) {
		xsys_close(dfd);
		return 0xd9;
	}

	/* Mutate via hlink1.dat and observe immediately via hlink2.dat */
	int h1fd = xsys_openat446(dfd, "hlink1.dat", 2 /* O_RDWR */, 0);
	if (h1fd < 0 || xsys_write(h1fd, "HARDLINK447_MUTA_V2!", 20u) != 20) {
		if (h1fd >= 0) xsys_close(h1fd);
		xsys_close(dfd);
		return 0xda;
	}
	xsys_close(h1fd);

	/* Atomic file cloning via SYS_clonefileat (462) & SYS_fclonefileat (517) */
	if (xsys_clonefileat447(dfd, "hlink1.dat", dfd, "clone1.dat", 0u) != 0) { xsys_close(dfd); return 0xda; }
	int h2fd = xsys_openat446(dfd, "hlink2.dat", 0 /* O_RDONLY */, 0);
	if (h2fd < 0 || xsys_fclonefileat447(h2fd, dfd, "clone2.dat", 0u) != 0) {
		if (h2fd >= 0) xsys_close(h2fd);
		xsys_close(dfd);
		return 0xda;
	}
	xsys_close(h2fd);

	int c1fd = xsys_openat446(dfd, "clone1.dat", 2 /* O_RDWR */, 0);
	if (c1fd < 0 || xsys_write(c1fd, "CLONE447_ISOLATED_OK", 20u) != 20) {
		if (c1fd >= 0) xsys_close(c1fd);
		xsys_close(dfd);
		return 0xdb;
	}
	xsys_close(c1fd);

	/* Unlink primary base.dat first -> alias promotion must keep hlink1/hlink2 alive at nlink=2! */
	if (xsys_unlinkat446(dfd, "base.dat", 0) != 0 ||
	    xsys_fstatat64_446(dfd, "base.dat", &st0, 0) != -2 /* -ENOENT */) {
		xsys_close(dfd);
		return 0xdb;
	}
	char rbuf_hl[24], rbuf_c1[24], rbuf_c2[24];
	x_zero(rbuf_hl, sizeof(rbuf_hl)); x_zero(rbuf_c1, sizeof(rbuf_c1)); x_zero(rbuf_c2, sizeof(rbuf_c2));
	h2fd = xsys_openat446(dfd, "hlink2.dat", 0, 0);
	c1fd = xsys_openat446(dfd, "clone1.dat", 0, 0);
	int c2fd = xsys_openat446(dfd, "clone2.dat", 2 /* O_RDWR */, 0);
	if (h2fd < 0 || c1fd < 0 || c2fd < 0 ||
	    xsys_read(h2fd, rbuf_hl, 20u) != 20 || !x_memeq(rbuf_hl, "HARDLINK447_MUTA_V2!", 20u) ||
	    xsys_read(c1fd, rbuf_c1, 20u) != 20 || !x_memeq(rbuf_c1, "CLONE447_ISOLATED_OK", 20u) ||
	    xsys_read(c2fd, rbuf_c2, 20u) != 20 || !x_memeq(rbuf_c2, "HARDLINK447_MUTA_V2!", 20u)) {
		if (h2fd >= 0) xsys_close(h2fd);
		if (c1fd >= 0) xsys_close(c1fd);
		if (c2fd >= 0) xsys_close(c2fd);
		xsys_close(dfd);
		return 0xdb;
	}
	xsys_close(h2fd);
	xsys_close(c1fd);

	/* Ownership (16/123/468) + utimes/futimes (138/139) + unlink hlink2 -> nlink drops 2 -> 1 */
	struct timeval32_447 tv_c1[2] = { { 1700000300u, 0 }, { 1700000400u, 0 } };
	struct timeval32_447 tv_c2[2] = { { 1700000100u, 0 }, { 1700000200u, 0 } };
	if (xsys_chown447("/tmp/lf447/clone1.dat", 501, 20) != 0 ||
	    xsys_utimes447("/tmp/lf447/clone1.dat", tv_c1) != 0 ||
	    xsys_fchown447(c2fd, 503, 99) != 0 ||
	    xsys_futimes447(c2fd, tv_c2) != 0 ||
	    xsys_fchownat447(dfd, "sym_base", 502, 80, 0x0020 /* AT_SYMLINK_NOFOLLOW */) != 0 ||
	    xsys_unlinkat446(dfd, "hlink2.dat", 0) != 0) {
		xsys_close(c2fd);
		xsys_close(dfd);
		return 0xdc;
	}
	xsys_close(c2fd);

	x_zero(&st1, sizeof(st1)); x_zero(&st2, sizeof(st2)); x_zero(&stc1, sizeof(stc1)); x_zero(&stc2, sizeof(stc2));
	if (xsys_fstatat64_446(dfd, "hlink1.dat", &st1, 0) != 0 || st1.st_nlink != 1u || st1.st_uid != 0u ||
	    xsys_fstatat64_446(dfd, "sym_base", &st2, 0x0020) != 0 || st2.st_uid != 502u || st2.st_gid != 80u ||
	    xsys_fstatat64_446(dfd, "clone1.dat", &stc1, 0) != 0 || stc1.st_ino == st1.st_ino || stc1.st_nlink != 1u ||
	    stc1.st_uid != 501u || stc1.st_gid != 20u || stc1.st_times[0] != 1700000300u || stc1.st_times[2] != 1700000400u ||
	    xsys_fstatat64_446(dfd, "clone2.dat", &stc2, 0) != 0 || stc2.st_ino == st1.st_ino || stc2.st_ino == stc1.st_ino ||
	    stc2.st_uid != 503u || stc2.st_gid != 99u || stc2.st_times[0] != 1700000100u || stc2.st_times[2] != 1700000200u) {
		xsys_close(dfd);
		return 0xdc;
	}

	/* Directory-relative SYS_mkfifoat (553) + VFIFO fifofs I/O + FIONREAD (0x4004667f) */
	if (xsys_mkfifoat447(dfd, "rel.fifo", 0660) != 0 ||
	    xsys_fstatat64_446(dfd, "rel.fifo", &st0, 0) != 0 ||
	    (st0.st_mode & 0170000u) != 0010000u /* S_IFIFO */) {
		xsys_close(dfd);
		return 0xdd;
	}
	int ffd_r = xsys_openat446(dfd, "rel.fifo", 0x0004 /* O_RDONLY | O_NONBLOCK */, 0);
	int ffd_w = (ffd_r >= 0) ? xsys_openat446(dfd, "rel.fifo", 0x0005 /* O_WRONLY | O_NONBLOCK */, 0) : -1;
	int32_t fbytes = 0;
	char fmsg[20];
	x_zero(fmsg, sizeof(fmsg));
	int fifo_ok = (ffd_r >= 0 && ffd_w >= 0 &&
	               xsys_write(ffd_w, "MKFIFOAT447_MSG!", 16u) == 16 &&
	               xsys_ioctl442(ffd_r, 0x4004667fu /* FIONREAD */, &fbytes) == 0 && fbytes == 16 &&
	               xsys_read(ffd_r, fmsg, 16u) == 16 && x_memeq(fmsg, "MKFIFOAT447_MSG!", 16u));
	if (ffd_w >= 0) xsys_close(ffd_w);
	if (ffd_r >= 0) xsys_close(ffd_r);
	(void)xsys_unlinkat446(dfd, "rel.fifo", 0);
	(void)xsys_unlinkat446(dfd, "sym_base", 0);
	(void)xsys_unlinkat446(dfd, "hlink1.dat", 0);
	(void)xsys_unlinkat446(dfd, "clone1.dat", 0);
	(void)xsys_unlinkat446(dfd, "clone2.dat", 0);
	xsys_close(dfd);
	(void)xsys_unlinkat446(-2, "/tmp/lf447", 0x0080);
	if (!fifo_ok) return 0xdd;

	/* 3. Multipath/Preconnect TCP SYS_connectx (447) / SYS_disconnectx (448) + Live TCP_CONNECTION_INFO (0x106) */
	int tfd = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 6 /* IPPROTO_TCP */);
	if (tfd < 0) return 0xde;
	int nodelay = 1, keepalive = 30;
	(void)xsys_setsockopt443(tfd, 6 /* IPPROTO_TCP */, 1 /* TCP_NODELAY */, &nodelay, 4u);
	(void)xsys_setsockopt443(tfd, 6 /* IPPROTO_TCP */, 0x10 /* TCP_KEEPALIVE */, &keepalive, 4u);

	struct sockaddr_in447 tsin;
	x_zero(&tsin, sizeof(tsin));
	tsin.sin_len = 16u;
	tsin.sin_family = 2u;
	tsin.sin_port = x_htons(tcp_port);
	tsin.sin_addr = x_htonl(0x7f000001u);

	struct sa_endpoints32_447 ep;
	x_zero(&ep, sizeof(ep));
	ep.sae_dstaddr = (uint32_t)&tsin;
	ep.sae_dstaddrlen = 16u;

	const char *cx_payload = "CONNECTX447_SYN_PAYLOAD!"; /* 24 B */
	struct iovec32_447 cx_iov = { (uint32_t)cx_payload, 24u };
	uint32_t cx_sent = 0u, cx_cid = 0u;
	int cx_rc = xsys_connectx447(tfd, &ep, 0u /* SAE_ASSOCID_ANY */, 0u, &cx_iov, 1u, &cx_sent, &cx_cid);
	if (cx_rc != 0 || cx_cid == 0u) { xsys_close(tfd); return 0xde; }
	if (cx_sent < 24u) {
		if (xsys_write(tfd, cx_payload + cx_sent, 24u - cx_sent) != (int)(24u - cx_sent)) {
			xsys_close(tfd);
			return 0xde;
		}
	}

	char trx[24];
	x_zero(trx, sizeof(trx));
	if (xsys_read(tfd, trx, 20u) != 20 || !x_memeq(trx, "TCPINFO447_REPLY_OK!", 20u)) {
		xsys_close(tfd);
		return 0xdf;
	}

	int32_t maxseg = 0, got_nodelay = 0;
	uint32_t mslen = 4u, ndlen = 4u;
	struct tcp_conn_info447 tcpi;
	x_zero(&tcpi, sizeof(tcpi));
	uint32_t tcpilen = sizeof(tcpi);
	if (xsys_getsockopt443(tfd, 6 /* IPPROTO_TCP */, 1 /* TCP_NODELAY */, &got_nodelay, &ndlen) != 0 ||
	    got_nodelay == 0 ||
	    xsys_getsockopt443(tfd, 6 /* IPPROTO_TCP */, 2 /* TCP_MAXSEG */, &maxseg, &mslen) != 0 ||
	    maxseg < 512 ||
	    xsys_getsockopt443(tfd, 6 /* IPPROTO_TCP */, 0x106 /* TCP_CONNECTION_INFO */, &tcpi, &tcpilen) != 0 ||
	    tcpilen != 112u || tcpi.tcpi_state != 4u /* TCPS_ESTABLISHED */ ||
	    tcpi.tcpi_maxseg < 512u || tcpi.tcpi_txbytes < 24ull || tcpi.tcpi_rxbytes < 20ull) {
		xsys_close(tfd);
		return 0xdf;
	}
	if (xsys_disconnectx447(tfd, 0u /* SAE_ASSOCID_ANY */, cx_cid) != 0) {
		xsys_close(tfd);
		return 0xdf;
	}
	xsys_close(tfd);

	/* 4. Batch Multi-Datagram SYS_sendmsg_x (481) / SYS_recvmsg_x (480) + SO_TIMESTAMP / SO_TIMESTAMP_MONOTONIC */
	int urx = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int utx = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (urx < 0 || utx < 0) return 0xe0;
	int one = 1;
	if (xsys_setsockopt443(urx, 0xffff /* SOL_SOCKET */, 0x0400 /* SO_TIMESTAMP */, &one, 4u) != 0 ||
	    xsys_setsockopt443(urx, 0xffff, 0x0800 /* SO_TIMESTAMP_MONOTONIC */, &one, 4u) != 0) {
		xsys_close(urx); xsys_close(utx); return 0xe0;
	}
	struct sockaddr_in447 usin;
	x_zero(&usin, sizeof(usin));
	usin.sin_len = 16u;
	usin.sin_family = 2u;
	usin.sin_addr = x_htonl(0x7f000001u);
	uint32_t uslen = 16u;
	if (xsys_bind442(urx, &usin, 16u) != 0 ||
	    xsys_getsockname447(urx, &usin, &uslen) != 0 ||
	    xsys_connect443(utx, &usin, 16u) != 0) {
		xsys_close(urx); xsys_close(utx); return 0xe0;
	}

	const char *bpkts[3] = { "BATCH447_PKT_A0!", "BATCH447_PKT_B1!", "BATCH447_PKT_C2!" };
	struct iovec32_447 tx_iov[3], rx_iov[3];
	struct msghdr_x32_447 tx_mx[3], rx_mx[3];
	char rx_data[3][24];
	uint8_t rx_ctl[3][64];
	x_zero(tx_mx, sizeof(tx_mx));
	x_zero(rx_mx, sizeof(rx_mx));
	x_zero(rx_data, sizeof(rx_data));
	x_zero(rx_ctl, sizeof(rx_ctl));
	for (uint32_t i = 0u; i < 3u; i++) {
		tx_iov[i].iov_base = (uint32_t)bpkts[i];
		tx_iov[i].iov_len  = 16u;
		tx_mx[i].msg_iov    = (uint32_t)&tx_iov[i];
		tx_mx[i].msg_iovlen = 1;
		tx_mx[i].msg_datalen = 16u;

		rx_iov[i].iov_base = (uint32_t)rx_data[i];
		rx_iov[i].iov_len  = 20u;
		rx_mx[i].msg_iov    = (uint32_t)&rx_iov[i];
		rx_mx[i].msg_iovlen = 1;
		rx_mx[i].msg_control = (uint32_t)rx_ctl[i];
		rx_mx[i].msg_controllen = 64u;
	}
	int nsx = xsys_sendmsg_x447(utx, tx_mx, 3u, 0);
	uint32_t tot_rx = 0u;
	if (nsx == 3) {
		xsys_swtch_pri();
		for (uint32_t sp = 0u; sp < 40000u && tot_rx < 3u; sp++) {
			int32_t unrd = 0;
			uint32_t unlen = 4u;
			if (xsys_getsockopt443(urx, 0xffff, 0x1020 /* SO_NREAD */, &unrd, &unlen) == 0 && unrd >= 16) {
				int r = xsys_recvmsg_x447(urx, &rx_mx[tot_rx], 3u - tot_rx, 0);
				if (r > 0) {
					tot_rx += (uint32_t)r;
					continue;
				}
			}
			xsys_swtch_pri();
		}
	}
	int nrx = (int)tot_rx;
	if (nsx != 3 || nrx != 3 ||
	    rx_mx[0].msg_datalen != 16u || !x_memeq(rx_data[0], bpkts[0], 16u) ||
	    rx_mx[1].msg_datalen != 16u || !x_memeq(rx_data[1], bpkts[1], 16u) ||
	    rx_mx[2].msg_datalen != 16u || !x_memeq(rx_data[2], bpkts[2], 16u)) {
		xsys_close(urx); xsys_close(utx); return 0xe1;
	}

	/* Verify SCM_TIMESTAMP (2) & SCM_TIMESTAMP_MONOTONIC (4) via sendmsg (28) / recvmsg (27) */
	const char *spkt = "STAMP447_CMSG_D3";
	char srx[24];
	uint8_t sctl[64];
	x_zero(srx, sizeof(srx));
	x_zero(sctl, sizeof(sctl));
	struct iovec32_447 siov_tx = { (uint32_t)spkt, 16u }, siov_rx = { (uint32_t)srx, 20u };
	struct msghdr32_447 sm_tx, sm_rx;
	x_zero(&sm_tx, sizeof(sm_tx));
	x_zero(&sm_rx, sizeof(sm_rx));
	sm_tx.msg_iov = (uint32_t)&siov_tx;
	sm_tx.msg_iovlen = 1;
	sm_rx.msg_iov = (uint32_t)&siov_rx;
	sm_rx.msg_iovlen = 1;
	sm_rx.msg_control = (uint32_t)sctl;
	sm_rx.msg_controllen = sizeof(sctl);
	int got_ts = 0, got_mono = 0;
	uint64_t mono_ticks = 0ull;
	if (xsys_sendmsg447(utx, &sm_tx, 0) == 16 &&
	    xsys_recvmsg447(urx, &sm_rx, 0) == 16 &&
	    x_memeq(srx, spkt, 16u) && sm_rx.msg_controllen >= 20u) {
		uint32_t off = 0u;
		while (off + 12u <= sm_rx.msg_controllen) {
			const struct cmsghdr32_447 *cm = (const struct cmsghdr32_447 *)(sctl + off);
			if (cm->cmsg_len < 12u || off + cm->cmsg_len > sm_rx.msg_controllen) break;
			if (cm->cmsg_level == 0xffff) {
				if (cm->cmsg_type == 2 /* SCM_TIMESTAMP */ && cm->cmsg_len >= 20u) {
					got_ts = 1;
				} else if (cm->cmsg_type == 4 /* SCM_TIMESTAMP_MONOTONIC */ && cm->cmsg_len >= 20u) {
					memcpy(&mono_ticks, sctl + off + 12u, 8u);
					if (mono_ticks > 0ull) got_mono = 1;
				}
			}
			off += (cm->cmsg_len + 3u) & ~3u;
		}
	}
	xsys_close(urx);
	xsys_close(utx);
	if (!got_ts || !got_mono) return 0xe2;

	/* 5. 4-Core GCD Workqueue + dlclose + ST7789 Jade-Turquoise Band 240..264 (0x07ef) + XPC1 CoW OOL bplist00 */
	uint32_t wfn = (uint32_t)&wq_linkfifo_worker;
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
	if (xui_render_and_hash(240u, 264u, 0x07efu /* Jade-Turquoise */, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe5;
	struct xcf_kv447 kvs[5] = {
		{ "status",     2u, 0ull,                    "LF447", 5u },
		{ "wq_xor",     1u, (uint64_t)g_plug_xor,    0,       0u },
		{ "tcpi_tx",    1u, tcpi.tcpi_txbytes,       0,       0u },
		{ "batch_rx",   1u, (uint64_t)(uint32_t)nrx, 0,       0u },
		{ "mono_ticks", 1u, mono_ticks,              0,       0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe5;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4473;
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
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4474) return 0xe5;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4470beefu, 0u) != 0) return 0xe5;
	xsys_mach_port_dealloc(tk, rport);
	return 0x7c;
}
