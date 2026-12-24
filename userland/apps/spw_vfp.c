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

struct xcf_kv450 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

#pragma pack(push, 4)
struct statfs64_450 {
	uint32_t f_bsize;
	int32_t f_iosize;
	uint64_t f_blocks, f_bfree, f_bavail, f_files, f_ffree;
	int32_t f_fsid[2];
	uint32_t f_owner, f_type, f_flags, f_fssubtype;
	char f_fstypename[16];
	char f_mntonname[1024];
	char f_mntfromname[1024];
	uint32_t f_flags_ext;
	uint32_t f_reserved[7];
};

struct ifreq32_450 {
	char ifr_name[16];
	union {
		int16_t ifru_flags;
		uint8_t ifru_pad[16];
	} ifr_ifru;
};

struct ifdrv32_450 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

struct if_fake_req450 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct sockaddr_ndrv450 {
	uint8_t snd_len;
	uint8_t snd_family;
	char snd_name[16];
};

struct ndrv_demux_desc450 {
	uint16_t type;
	uint16_t length;
	union {
		uint16_t ether_type;
		uint8_t other[28];
	} data;
};

struct ndrv_protocol_desc32_450 {
	uint32_t version;
	uint32_t protocol_family;
	uint32_t demux_count;
	uint32_t demux_list;
};

struct bpf_insn450 {
	uint16_t code;
	uint8_t jt;
	uint8_t jf;
	uint32_t k;
};

struct bpf_prog32_450 {
	uint32_t bf_len;
	uint32_t bf_insns;
};

struct bpf_stat450 {
	uint32_t bs_recv;
	uint32_t bs_drop;
};

struct pollfd450 {
	int32_t fd;
	int16_t events;
	int16_t revents;
};

struct sockaddr_in450 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct sockaddr_in6_450 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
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

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);
extern int xsys_sigpending449(uint32_t *osv);
extern int xsys_sigwait449(const uint32_t *set, int *sig);
extern int xsys_mount449(const char *type, const char *path, int flags, const void *data);
extern int xsys_unmount449(const char *path, int flags);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_bind449(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);

extern int xsys_fstatfs64_450(int fd, void *buf);
extern int xsys_getfsstat64_450(void *buf, int bufsize, int flags);
extern int xsys_sync450(void);
extern int xsys_getpgid450(int pid);
extern int xsys_getsockopt450(int s, int level, int name, void *val, uint32_t *vlen);
extern int xsys_pipe450(int fds[2]);
extern uint32_t xsys_host_self450(void);

static volatile uint32_t g_ctor450 = 0u;
static volatile uint32_t g_boot_d14_lo = 0u;
static volatile uint32_t g_boot_d14_hi = 0u;
static volatile uint32_t g_boot_d15_lo = 0u;
static volatile uint32_t g_boot_d15_hi = 0u;
static volatile uint32_t g_boot_fma_hi = 0u;
static volatile uint32_t g_boot_fma_lo = 0u;

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_neon_bad = 0u;
static volatile uint32_t g_done_mask = 0u;

static struct statfs64_450 g_fs_list[6];
static uint8_t g_bpf_rx[4096];

__attribute__((constructor))
static void spwvfp450_ctor(void) {
	/* Capture hardware Cortex-A7 VFPv4 registers d14 & d15 injected while POSIX_SPAWN_START_SUSPENDED! */
	uint32_t d14_lo = 0u, d14_hi = 0u, d15_lo = 0u, d15_hi = 0u;
	uint32_t acc_lo = 0u, acc_hi = 0x3fd80000u; /* 0.375 in IEEE-754 double */
	__asm__ volatile(
		"vmov %0, %1, d14\n\t"
		"vmov %2, %3, d15\n\t"
		"vmov d0, %4, %5\n\t"
		"vmla.f64 d0, d14, d15\n\t"
		"vmov %4, %5, d0\n\t"
		: "=r"(d14_lo), "=r"(d14_hi), "=r"(d15_lo), "=r"(d15_hi), "+r"(acc_lo), "+r"(acc_hi)
		:
		: "d0", "memory"
	);
	g_boot_d14_lo = d14_lo;
	g_boot_d14_hi = d14_hi;
	g_boot_d15_lo = d15_lo;
	g_boot_d15_hi = d15_hi;
	g_boot_fma_lo = acc_lo;
	g_boot_fma_hi = acc_hi;
	g_ctor450 = xsys_step_order(2u);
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

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	while (i + 1u < cap && src[i]) { dst[i] = src[i]; i++; }
	while (i < cap) dst[i++] = 0;
}

static uint16_t bswap16_450(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static uint32_t bswap32_450(uint32_t v) {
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

/* 4-Core preemptive VFPv4 FMA + 128-bit NEON SIMD context-switch stress worker */
__attribute__((target("neon")))
static void wq_spwvfp_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t seed = 0x45010000u + (slot * 0x1111u);
	uint32_t bad = 0u;
	for (uint32_t it = 0u; it < 64u; it++) {
		uint32_t a[4] __attribute__((aligned(8))) = {
			seed + it, seed ^ (it * 3u), (seed + 0x77u) ^ it, 0x13579bdfu + slot + it
		};
		uint32_t b[4] __attribute__((aligned(8))) = {
			0x01020304u + slot, 0x10203040u + it, 0x55aa55aau ^ slot, 0x00ff00ffu + it
		};
		uint32_t out[4] __attribute__((aligned(8))) = { 0u, 0u, 0u, 0u };
		uint32_t f_lo = 0u, f_hi = 0x3fd80000u; /* 0.375 */
		uint32_t x_lo = 0u, x_hi = 0x407c2800u; /* 450.5 */
		uint32_t y_lo = 0u, y_hi = 0x40304000u; /* 16.25 */
		__asm__ volatile(
			"vld1.32 {d2, d3}, [%2]\n\t"
			"vld1.32 {d4, d5}, [%3]\n\t"
			"vmov d16, %0, %1\n\t"
			"vmov d18, %5, %6\n\t"
			"vmov d29, %7, %8\n\t"
			"vadd.i32 q3, q1, q2\n\t"
			"veor q12, q3, q1\n\t"
			"vmla.f64 d16, d18, d29\n\t"
			"vst1.32 {d24, d25}, [%4]\n\t"
			"vmov %0, %1, d16\n\t"
			: "+r"(f_lo), "+r"(f_hi)
			: "r"(a), "r"(b), "r"(out), "r"(x_lo), "r"(x_hi), "r"(y_lo), "r"(y_hi)
			: "q1", "q2", "q3", "q8", "q9", "q12", "d29", "memory"
		);
		if ((it & 7u) == 0u) xsys_swtch_pri();
		for (uint32_t k = 0u; k < 4u; k++) {
			if (out[k] != ((a[k] + b[k]) ^ a[k])) bad = 1u;
		}
		if (f_lo != 0u || f_hi != 0x40bc9900u) bad = 1u;
	}
	if (bad) {
		__atomic_store_n(&g_neon_bad, 1u, __ATOMIC_SEQ_CST);
	}
	uint32_t v = call_plug2_arm(fn, 0x4500u + slot, 0xbb50u ^ (slot << 4));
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

static int if_set_up450(int s, const char *ifname) {
	struct ifreq32_450 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)(ifr.ifr_ifru.ifru_flags | 0x1 /* IFF_UP */);
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_create450(int s, const char *ifname) {
	struct ifreq32_450 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy450(int s, const char *ifname) {
	struct ifreq32_450 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

/* MIG 216: host_statistics_from_user (HOST_VM_INFO = 2, HOST_CPU_LOAD_INFO = 3) */
static int mig_host_stats450(uint32_t hport, uint32_t rport, int32_t flavor, uint32_t req_cnt, uint32_t *out_words, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		uint32_t words[24];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 40u;
	req.remote = hport;
	req.local = rport;
	req.id = 216;
	req.ndr[4] = 1u;
	req.flavor = flavor;
	req.cnt = req_cnt;
	if (xsys_mach_msg(&req, 1u, 40u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 316 || rep.ret != 0 || rep.cnt == 0u || rep.cnt > 24u) return -3;
	for (uint32_t i = 0u; i < rep.cnt; i++) out_words[i] = rep.words[i];
	*out_cnt = rep.cnt;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor450 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--spw-vfp-450")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	/* 1. Verify POSIX_SPAWN_START_SUSPENDED hardware VFPv4/NEON injection + SETPGROUP + SETSIGMASK + 5 File Actions! */
	if (g_boot_d14_lo != 0u || g_boot_d14_hi != 0x407c2800u ||
	    g_boot_d15_lo != 0u || g_boot_d15_hi != 0x40304000u ||
	    g_boot_fma_lo != 0u || g_boot_fma_hi != 0x40bc9900u) {
		return 0xd4;
	}
	if (xsys_getpgid450(0) != self_pid) return 0xd5;

	uint32_t usr2_bit = (1u << (31 - 1)); /* SIGUSR2 = 31 */
	uint32_t cur_mask = 0u, pend = 0u;
	if (xsys_sigprocmask(1 /* SIG_BLOCK */, 0, &cur_mask) != 0 || (cur_mask & usr2_bit) == 0u) return 0xd5;
	if (xsys_sigpending449(&pend) != 0 || (pend & usr2_bit) == 0u) return 0xd5;
	int wsig = 0;
	if (xsys_sigwait449(&usr2_bit, &wsig) != 0 || wsig != 31) return 0xd5;

	/* Verify PSFA_CHDIR("/tmp/spw450_dir"), PSFA_OPEN("in.dat" -> fd 5), PSFA_CLOSE(fd 6), PSFA_FILEPORT_DUP2+PSFA_DUP2(fd 7) */
	int dot_fd = xsys_open(".", 0u, 0u);
	if (dot_fd < 0) return 0xd6;
	char cwd_buf[128];
	x_zero(cwd_buf, sizeof(cwd_buf));
	int gp_rc = xsys_fcntl442(dot_fd, 50 /* F_GETPATH */, (uint32_t)cwd_buf);
	xsys_close(dot_fd);
	if (gp_rc != 0 || !x_streq(cwd_buf, "/tmp/spw450_dir")) return 0xd6;

	char in_buf[32];
	x_zero(in_buf, sizeof(in_buf));
	if (xsys_read(5, in_buf, 24u) != 24 || !x_memeq(in_buf, "PSFA450_OPEN_CHDIR_OK!!", 23u)) return 0xd6;
	xsys_close(5);
	char dummy_b = 0;
	if (xsys_read(6, &dummy_b, 1u) != -9 /* -EBADF */) return 0xd6;
	if (xsys_write(7, "FP450_PIPE_OK!", 14u) != 14) return 0xd6;
	xsys_close(7);

	uint32_t bs_port = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd7;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (!h || xsys_dyld_image_count() != 4u) return 0xd7;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (!g_plug_fn || xsys_dispatch_wq_init() != 0) return 0xd7;

	uint32_t gport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4500beefu, 0u, &gport) != 0 || gport == 0u) return 0xd8;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt, p_name, p_pad1;
		uint16_t p_pad2;
		uint8_t p_disp, p_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt, ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad1, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt, ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad1, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4501;
	reg_msg.desc_cnt = 1u;
	reg_msg.p_name = gport;
	reg_msg.p_disp = 20u;
	reg_msg.p_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd8;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd9;
	if (req_msg.id != 0x4502 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xd9;

	uint32_t reply_port = req_msg.remote;
	uint32_t vt = 0u, slen = 0u; uint64_t u64_tok = 0ull; const void *sptr = 0;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, &u64_tok, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 7u || !x_memeq(sptr, "spw_vfp", 7u)) return 0xd9;
	xsys_vm_deallocate(tk, req_msg.ool_addr, req_msg.ool_size);

	/* 2. F_DUPFD_CLOEXEC (67), F_SINGLE_WRITER (76), F_SETNOSIGPIPE (73) / F_GETNOSIGPIPE (74) EPIPE guard */
	int pfds[2] = { -1, -1 };
	if (xsys_pipe450(pfds) != 0 || pfds[0] < 0 || pfds[1] < 0) return 0xda;
	int dup_ce = xsys_fcntl442(pfds[1], 67 /* F_DUPFD_CLOEXEC */, 20u);
	if (dup_ce < 20 || (xsys_fcntl442(dup_ce, 1 /* F_GETFD */, 0u) & 1 /* FD_CLOEXEC */) == 0) {
		if (dup_ce >= 0) xsys_close(dup_ce);
		xsys_close(pfds[0]); xsys_close(pfds[1]);
		return 0xda;
	}
	xsys_close(pfds[1]);
	xsys_close(pfds[0]); /* Broken pipe: read-end closed! */
	if (xsys_fcntl442(dup_ce, 73 /* F_SETNOSIGPIPE */, 1u) != 0 ||
	    xsys_fcntl442(dup_ce, 74 /* F_GETNOSIGPIPE */, 0u) != 1 ||
	    xsys_write(dup_ce, "NOPIPE", 6u) != -32 /* -EPIPE, zero SIGPIPE! */) {
		xsys_close(dup_ce);
		return 0xda;
	}
	xsys_close(dup_ce);

	int sw_fd = xsys_open("/tmp/spw450_dir/sw.tmp", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (sw_fd < 0 || xsys_fcntl442(sw_fd, 76 /* F_SINGLE_WRITER */, 1u) != 0) {
		if (sw_fd >= 0) xsys_close(sw_fd);
		return 0xda;
	}
	xsys_close(sw_fd);
	(void)xsys_unlinkat446(-2, "/tmp/spw450_dir/sw.tmp", 0);

	/* 3. Live VFS Mount Table Enumeration (getfsstat64 347 + fstatfs64 346 + vfs_purge 455 across mockfs/devfs/bindfs) */
	(void)xsys_unmount449("/tmp/bmnt450", 0x00080000 /* MNT_FORCE */);
	(void)xsys_unlinkat446(-2, "/tmp/bmnt450", 0x80 /* AT_REMOVEDIR */);
	if (xsys_mkdirat446(-2, "/tmp/bmnt450", 0755) != 0) return 0xdb;
	if (xsys_mount449("bindfs", "/tmp/bmnt450", 1 /* MNT_RDONLY */, "/tmp/spw450_dir") != 0) return 0xdb;

	int fs_total = xsys_getfsstat64_450(0, 0, 2 /* MNT_NOWAIT */);
	x_zero(g_fs_list, sizeof(g_fs_list));
	int fs_got = xsys_getfsstat64_450(g_fs_list, (int)sizeof(g_fs_list), 2 /* MNT_NOWAIT */);
	int saw_mock = 0, saw_dev = 0, saw_bind = 0, fstat_ok = 0;
	for (int i = 0; i < fs_got && i < 6; i++) {
		if (x_streq(g_fs_list[i].f_fstypename, "mockfs")) saw_mock = 1;
		if (x_streq(g_fs_list[i].f_fstypename, "devfs")) saw_dev = 1;
		if (x_streq(g_fs_list[i].f_fstypename, "bindfs")) saw_bind = 1;
	}
	int mfd = xsys_open("/tmp/bmnt450/in.dat", 0u, 0u);
	if (mfd >= 0) {
		struct statfs64_450 f_one;
		x_zero(&f_one, sizeof(f_one));
		if (xsys_fstatfs64_450(mfd, &f_one) == 0 &&
		    x_streq(f_one.f_fstypename, "bindfs") &&
		    (f_one.f_flags & 1u) != 0u) {
			fstat_ok = 1;
		}
		xsys_close(mfd);
	}
	int purge_rc = xsys_sync450();
	int unm_rc = xsys_unmount449("/tmp/bmnt450", 0);
	(void)xsys_unlinkat446(-2, "/tmp/bmnt450", 0x80);
	if (fs_total < 3 || fs_got < 3 || !saw_mock || !saw_dev || !saw_bind || !fstat_ok || purge_rc != 0 || unm_rc != 0) {
		return 0xdb;
	}

	/* 4. Layer-2 BPF (/dev/bpf0) Raw Ethernet Injection & Bytecode-Filtered Capture on Paired feth0 <-> feth1 + IP/IPV6_BOUND_IF */
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xdc;
	if_destroy450(ctl_s, "feth0");
	if_destroy450(ctl_s, "feth1");
	if (if_create450(ctl_s, "feth0") != 0 || if_create450(ctl_s, "feth1") != 0) {
		xsys_close(ctl_s);
		return 0xdc;
	}
	struct if_fake_req450 freq;
	struct ifdrv32_450 ifd;
	x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
	x_strcopy(ifd.ifd_name, "feth0", 16u);
	ifd.ifd_cmd = 1u /* IF_FAKE_S_CMD_SET_PEER */;
	ifd.ifd_len = sizeof(freq);
	ifd.ifd_data = (uint32_t)&freq;
	int bpf_eth_ok = 0;
	uint32_t bpf_recv_cnt = 0u;

	if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) == 0 &&
	    if_set_up450(ctl_s, "feth0") == 0 &&
	    if_set_up450(ctl_s, "feth1") == 0) {
		int nd0 = xsys_socket442(27 /* PF_NDRV */, 3 /* SOCK_RAW */, 0);
		int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
		if (nd0 >= 0 && bpf_fd >= 0) {
			(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
			struct sockaddr_ndrv450 sa0;
			x_zero(&sa0, sizeof(sa0));
			sa0.snd_len = sizeof(sa0); sa0.snd_family = 27u; x_strcopy(sa0.snd_name, "feth0", 16u);
			struct ndrv_demux_desc450 dmx;
			x_zero(&dmx, sizeof(dmx));
			dmx.type = 4u; dmx.length = 2u; dmx.data.other[0] = 0x88u; dmx.data.other[1] = 0xb6u;
			struct ndrv_protocol_desc32_450 pdesc = { 1u, 0x88b6u, 1u, (uint32_t)&dmx };

			uint32_t blen = 4096u, dlt = 0u, one = 1u, hcmplt = 0u;
			struct ifreq32_450 bifr;
			x_zero(&bifr, sizeof(bifr));
			x_strcopy(bifr.ifr_name, "feth1", 16u);
			struct bpf_insn450 insns[4] = {
				{ 0x28u /* LD|H|ABS */,  0u, 0u, 12u     }, /* EtherType at offset 12 */
				{ 0x15u /* JMP|JEQ|K */, 0u, 1u, 0x88b6u },
				{ 0x06u /* RET|K */,     0u, 0u, 256u    },
				{ 0x06u /* RET|K */,     0u, 0u, 0u      },
			};
			struct bpf_prog32_450 bprog = { 4u, (uint32_t)insns };

			if (xsys_bind449(nd0, &sa0, sizeof(sa0)) == 0 &&
			    xsys_connect443(nd0, &sa0, sizeof(sa0)) == 0 &&
			    xsys_setsockopt449(nd0, 0, 4, &pdesc, sizeof(pdesc)) == 0 &&
			    xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &blen) == 0 &&
			    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &bifr) == 0 &&
			    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &dlt) == 0 && dlt == 1u /* DLT_EN10MB */ &&
			    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) == 0 &&
			    xsys_ioctl442(bpf_fd, 0x20004269u /* BIOCPROMISC */, 0) == 0 &&
			    xsys_ioctl442(bpf_fd, 0x80044275u /* BIOCSHDRCMPLT */, &one) == 0 &&
			    xsys_ioctl442(bpf_fd, 0x40044274u /* BIOCGHDRCMPLT */, &hcmplt) == 0 && hcmplt == 1u &&
			    xsys_ioctl442(bpf_fd, 0x80084267u /* BIOCSETF32 */, &bprog) == 0 &&
			    xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0) == 0) {
				uint8_t tx_bpf[64], rx_nd[64], tx_noise[64], tx_nd[64];
				x_zero(tx_bpf, 64u); x_zero(rx_nd, 64u); x_zero(tx_noise, 64u); x_zero(tx_nd, 64u);
				memcpy(tx_bpf + 0, "feth\x00\x00", 6u);
				memcpy(tx_bpf + 6, "feth\x00\x01", 6u);
				tx_bpf[12] = 0x88u; tx_bpf[13] = 0xb6u;
				memcpy(tx_bpf + 14, "BPF450_INJECT_F1_F0!", 20u);

				struct pollfd450 p_nd = { nd0, 0x0001 /* POLLIN */, 0 };
				if (xsys_write(bpf_fd, tx_bpf, 64u) == 64 &&
				    xsys_poll449(&p_nd, 1u, 1000) == 1 && (p_nd.revents & 0x0001) != 0 &&
				    xsys_read(nd0, rx_nd, 64u) == 64 &&
				    x_memeq(rx_nd + 14, "BPF450_INJECT_F1_F0!", 20u)) {
					/* Flush outgoing echo if BIOCSSEESENT was off, then transmit 0x88b5 noise + 0x88b6 frame from feth0 -> feth1 */
					(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
					memcpy(tx_noise + 0, "feth\x00\x01", 6u);
					memcpy(tx_noise + 6, "feth\x00\x00", 6u);
					tx_noise[12] = 0x88u; tx_noise[13] = 0xb5u;
					memcpy(tx_noise + 14, "BPF450_NOISE_DROP", 17u);

					memcpy(tx_nd + 0, "feth\x00\x01", 6u);
					memcpy(tx_nd + 6, "feth\x00\x00", 6u);
					tx_nd[12] = 0x88u; tx_nd[13] = 0xb6u;
					memcpy(tx_nd + 14, "BPF450_CAPTURE_F0_F1", 20u);

					(void)xsys_write(nd0, tx_noise, 64u);
					if (xsys_write(nd0, tx_nd, 64u) == 64) {
						struct pollfd450 p_bpf = { bpf_fd, 0x0001 /* POLLIN */, 0 };
						x_zero(g_bpf_rx, sizeof(g_bpf_rx));
						if (xsys_poll449(&p_bpf, 1u, 1000) == 1 && (p_bpf.revents & 0x0001) != 0) {
							int bn = xsys_read(bpf_fd, g_bpf_rx, blen);
							if (bn >= 82) {
								uint32_t caplen = *(uint32_t *)(g_bpf_rx + 8);
								uint16_t hdrlen = *(uint16_t *)(g_bpf_rx + 16);
								struct bpf_stat450 bstat = { 0u, 0u };
								if (caplen == 64u && hdrlen >= 18u && (uint32_t)hdrlen + 64u <= (uint32_t)bn &&
								    x_memeq(g_bpf_rx + hdrlen + 14u, "BPF450_CAPTURE_F0_F1", 20u) &&
								    xsys_ioctl442(bpf_fd, 0x4008426fu /* BIOCGSTATS */, &bstat) == 0 &&
								    bstat.bs_recv >= 2u) {
									bpf_eth_ok = 1;
									bpf_recv_cnt = bstat.bs_recv;
								}
							}
						}
					}
				}
			}
		}
		if (bpf_fd >= 0) xsys_close(bpf_fd);
		if (nd0 >= 0) xsys_close(nd0);
	}
	if_destroy450(ctl_s, "feth0");
	if_destroy450(ctl_s, "feth1");
	xsys_close(ctl_s);
	if (!bpf_eth_ok) return 0xdc;

	/* Dual-stack IP_BOUND_IF (25) & IPV6_BOUND_IF (125) on lo0 (if_index == 1) + SO_NOSIGPIPE (0x1022) */
	int u4 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int u6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	if (u4 < 0 || u6 < 0) {
		if (u4 >= 0) xsys_close(u4);
		if (u6 >= 0) xsys_close(u6);
		return 0xdd;
	}
	uint32_t lo_idx = 1u, rd_idx4 = 0u, rd_idx6 = 0u, olen4 = 4u, olen6 = 4u, nosig = 1u;
	struct sockaddr_in450 a4;
	struct sockaddr_in6_450 a6;
	x_zero(&a4, sizeof(a4)); x_zero(&a6, sizeof(a6));
	a4.sin_len = 16u; a4.sin_family = 2u; a4.sin_port = bswap16_450(45014u); a4.sin_addr = bswap32_450(0x7f000001u);
	a6.sin6_len = 28u; a6.sin6_family = 30u; a6.sin6_port = bswap16_450(45016u); a6.sin6_addr[15] = 1u;
	char ubuf4[16], ubuf6[16];
	x_zero(ubuf4, 16u); x_zero(ubuf6, 16u);
	int bound_ok = 0;
	if (xsys_setsockopt449(u4, 0 /* IPPROTO_IP */, 25 /* IP_BOUND_IF */, &lo_idx, 4u) == 0 &&
	    xsys_getsockopt450(u4, 0, 25, &rd_idx4, &olen4) == 0 && rd_idx4 == 1u &&
	    xsys_setsockopt449(u4, 0xffff /* SOL_SOCKET */, 0x1022 /* SO_NOSIGPIPE */, &nosig, 4u) == 0 &&
	    xsys_setsockopt449(u6, 41 /* IPPROTO_IPV6 */, 125 /* IPV6_BOUND_IF */, &lo_idx, 4u) == 0 &&
	    xsys_getsockopt450(u6, 41, 125, &rd_idx6, &olen6) == 0 && rd_idx6 == 1u &&
	    xsys_bind449(u4, &a4, sizeof(a4)) == 0 &&
	    xsys_bind449(u6, &a6, sizeof(a6)) == 0 &&
	    xsys_sendto442(u4, "BND4_450_OK", 11u, 0, &a4, sizeof(a4)) == 11 &&
	    xsys_sendto442(u6, "BND6_450_OK", 11u, 0, &a6, sizeof(a6)) == 11) {
		for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
		if (xsys_recvfrom442(u4, ubuf4, 11u, 0, 0, 0) == 11 && x_memeq(ubuf4, "BND4_450_OK", 11u) &&
		    xsys_recvfrom442(u6, ubuf6, 11u, 0, 0, 0) == 11 && x_memeq(ubuf6, "BND6_450_OK", 11u)) {
			bound_ok = 1;
		}
	}
	xsys_close(u4);
	xsys_close(u6);
	if (!bound_ok) return 0xdd;

	/* 5. 4-Core Concurrent VFPv4/NEON SIMD GCD Workqueue + Mach Host CPU Load / VM Info (MIG 216) */
	uint32_t wfn = (uint32_t)&wq_spwvfp_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xde;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu || g_neon_bad != 0u) return 0xde;

	uint32_t hport = xsys_host_self450();
	uint32_t cpu_ticks[8] = { 0u }, vm_words[24] = { 0u }, cpu_cnt = 0u, vm_cnt = 0u;
	int hs_ok = (hport != 0u &&
	    mig_host_stats450(hport, rport, 3 /* HOST_CPU_LOAD_INFO */, 4u, cpu_ticks, &cpu_cnt) == 0 &&
	    cpu_cnt == 4u && (cpu_ticks[0] + cpu_ticks[1] + cpu_ticks[2]) > 0u &&
	    mig_host_stats450(hport, rport, 2 /* HOST_VM_INFO */, 15u, vm_words, &vm_cnt) == 0 &&
	    vm_cnt >= 12u && (vm_words[0] + vm_words[1] + vm_words[3]) > 0u);
	if (hport != 0u) xsys_mach_port_dealloc(tk, hport);
	if (!hs_ok) return 0xdf;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe0;

	/* 6. ST7789 Royal-Amethyst Band 156..180 (0x981f) + XPC1 CoW OOL bplist00 */
	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(156u, 180u, 0x981fu /* Royal-Amethyst */, &fb_hash) != 0 || fb_hash == 0u) return 0xe1;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe2;
	struct xcf_kv450 kvs[5] = {
		{ "status", 2u, 0ull, "SV450", 5u },
		{ "wq_xor", 1u, (uint64_t)g_plug_xor, 0, 0u },
		{ "vfp_fma_hi", 1u, (uint64_t)g_boot_fma_hi, 0, 0u },
		{ "bpf_recv", 1u, (uint64_t)bpf_recv_cnt, 0, 0u },
		{ "fs_cnt", 1u, (uint64_t)fs_got, 0, 0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe2;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4503;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe2;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4504) return 0xe2;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4500beefu, 0u) != 0) return 0xe2;
	xsys_mach_port_dealloc(tk, rport);
	return 0x7f;
}
