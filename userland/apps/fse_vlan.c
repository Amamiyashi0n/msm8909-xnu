typedef unsigned char uint8_t;
typedef signed char int8_t;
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

struct xcf_kv451 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

#pragma pack(push, 4)
struct fsevent_clone_args32_451 {
	uint32_t event_list;
	int32_t num_events;
	int32_t event_queue_depth;
	uint32_t fd_ptr;
};

struct kevent64_s451 {
	uint64_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t data;
	uint64_t udata;
	uint64_t ext[2];
};

struct timespec32_451 {
	int32_t tv_sec;
	int32_t tv_nsec;
};

struct dirent64_hdr451 {
	uint64_t d_ino;
	uint64_t d_seekoff;
	uint16_t d_reclen;
	uint16_t d_namlen;
	uint8_t d_type;
	char d_name[1];
};

struct ifreq32_451 {
	char ifr_name[16];
	union {
		int16_t ifru_flags;
		uint32_t ifru_data;
		uint8_t ifru_pad[16];
	} ifr_ifru;
};

struct vlanreq451 {
	char vlr_parent[16];
	uint16_t vlr_tag;
};

struct ifdrv32_451 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

struct if_fake_req451 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct sockaddr_ndrv451 {
	uint8_t snd_len;
	uint8_t snd_family;
	char snd_name[16];
};

struct ndrv_demux_desc451 {
	uint16_t type;
	uint16_t length;
	union {
		uint16_t ether_type;
		uint8_t other[28];
	} data;
};

struct ndrv_protocol_desc32_451 {
	uint32_t version;
	uint32_t protocol_family;
	uint32_t demux_count;
	uint32_t demux_list;
};

struct sockaddr_in451 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct pollfd451 {
	int32_t fd;
	int16_t events;
	int16_t revents;
};

struct iovec32_451 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct user32_sf_hdtr451 {
	uint32_t headers;
	int32_t hdr_cnt;
	uint32_t trailers;
	int32_t trl_cnt;
};

struct user32_ntptimeval451 {
	int32_t tv_sec;
	int32_t tv_nsec;
	int32_t maxerror;
	int32_t esterror;
	int32_t tai;
	int32_t time_state;
};

struct user32_timex451 {
	uint32_t modes;
	int32_t offset;
	int32_t freq;
	int32_t maxerror;
	int32_t esterror;
	int32_t status;
	int32_t constant;
	int32_t precision;
	int32_t tolerance;
	int32_t ppsfreq;
	int32_t jitter;
	int32_t shift;
	int32_t stabil;
	int32_t jitcnt;
	int32_t calcnt;
	int32_t errcnt;
	int32_t stbcnt;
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
extern int xsys_send448(int s, const void *buf, uint32_t len, int flags);
extern int xsys_recv448(int s, void *buf, uint32_t len, int flags);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_bind449(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);
extern int xsys_pipe450(int fds[2]);

extern int xsys_listen451(int s, int backlog);
extern int xsys_accept451(int s, void *addr, uint32_t *alen);
extern int xsys_getsockname451(int s, void *addr, uint32_t *alen);
extern int xsys_chmod451(const char *path, uint32_t mode);
extern int xsys_rename451(const char *from, const char *to);
extern int xsys_setxattr451(const char *path, const char *name, const void *val, uint32_t sz, uint32_t pos, int opt);
extern int xsys_removexattr451(const char *path, const char *name, int opt);
extern int xsys_getdirentries64_451(int fd, void *buf, uint32_t bufsz, void *basep);
extern int xsys_readlink451(const char *path, char *buf, uint32_t bufsz);
extern int xsys_sendfile451(int fd, int s, uint64_t off, uint64_t *sbytes, const void *hdtr, int flags);
extern int xsys_ntp_adjtime451(void *tp);
extern int xsys_ntp_gettime451(void *ntvp);
extern int xsys_vm_allocate_flags451(uint32_t task, uint32_t *out_va, uint32_t sz, int flags);

static volatile uint32_t g_ctor451 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_fse_buf[4096];
static uint8_t g_dir_buf[1024];

__attribute__((constructor))
static void fsevlan451_ctor(void) {
	g_ctor451 = xsys_step_order(2u);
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

static int x_memcontains(const uint8_t *hay, uint32_t hlen, const char *needle, uint32_t nlen) {
	if (nlen == 0u || hlen < nlen) return 0;
	for (uint32_t i = 0u; i + nlen <= hlen; i++) {
		if (x_memeq(hay + i, needle, nlen)) return 1;
	}
	return 0;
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

static uint16_t bswap16_451(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static uint32_t bswap32_451(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static void fmt_devfd_path(char *out, int fd) {
	const char *pfx = "/dev/fd/";
	uint32_t k = 0u;
	while (pfx[k]) { out[k] = pfx[k]; k++; }
	char tmp[12];
	uint32_t n = 0u, v = (uint32_t)fd;
	if (v == 0u) {
		out[k++] = '0';
	} else {
		while (v > 0u) {
			uint32_t q = 0u;
			while (v >= 10u) { __asm__ volatile("" : "+r"(v)); v -= 10u; q++; }
			tmp[n++] = (char)('0' + v);
			v = q;
		}
		while (n > 0u) out[k++] = tmp[--n];
	}
	out[k] = 0;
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

static void wq_fsevlan_worker(void *ctx) {
	uint32_t slot = (uint32_t)ctx & 3u;
	uint32_t fn = g_plug_fn;
	for (uint32_t i = 0u; i < 16u; i++) {
		if ((i & 3u) == 0u) xsys_swtch_pri();
	}
	uint32_t v = call_plug2_arm(fn, 0x4510u + slot, 0xcc51u ^ (slot << 4));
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

static int if_set_up451(int s, const char *ifname) {
	struct ifreq32_451 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)(ifr.ifr_ifru.ifru_flags | 0x1 /* IFF_UP */);
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_create451(int s, const char *ifname) {
	struct ifreq32_451 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy451(int s, const char *ifname) {
	struct ifreq32_451 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

static int if_set_ipv4_451(int s, const char *ifname, uint32_t ip_host, uint32_t bcast_host, uint32_t mask_host) {
	uint8_t ifra[64];
	x_zero(ifra, sizeof(ifra));
	x_strcopy((char *)ifra, ifname, 16u);
	ifra[16] = 16u; ifra[17] = 2u;
	uint32_t ip_be = bswap32_451(ip_host);
	memcpy(ifra + 20, &ip_be, 4u);
	ifra[32] = 16u; ifra[33] = 2u;
	uint32_t bc_be = bswap32_451(bcast_host);
	memcpy(ifra + 36, &bc_be, 4u);
	ifra[48] = 16u; ifra[49] = 2u;
	uint32_t mk_be = bswap32_451(mask_host);
	memcpy(ifra + 52, &mk_be, 4u);
	return xsys_ioctl442(s, 0x8040691au /* SIOCAIFADDR */, ifra);
}

static int bind_ndrv451(const char *ifname, uint16_t ethertype) {
	int nd = xsys_socket442(27 /* PF_NDRV */, 3 /* SOCK_RAW */, 0);
	if (nd < 0) return -1;
	(void)xsys_fcntl442(nd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	struct sockaddr_ndrv451 sa;
	x_zero(&sa, sizeof(sa));
	sa.snd_len = sizeof(sa);
	sa.snd_family = 27u;
	x_strcopy(sa.snd_name, ifname, 16u);
	struct ndrv_demux_desc451 dmx;
	x_zero(&dmx, sizeof(dmx));
	dmx.type = 4u /* NDRV_DEMUXTYPE_ETHERTYPE */;
	dmx.length = 2u;
	dmx.data.other[0] = (uint8_t)(ethertype >> 8);
	dmx.data.other[1] = (uint8_t)(ethertype & 0xffu);
	struct ndrv_protocol_desc32_451 pdesc = { 1u, (uint32_t)ethertype, 1u, (uint32_t)&dmx };
	if (xsys_bind449(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_connect443(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_setsockopt449(nd, 0, 4 /* NDRV_SETDMXSPEC */, &pdesc, sizeof(pdesc)) != 0) {
		xsys_close(nd);
		return -1;
	}
	return nd;
}

/* MIG 4814: mach_vm_page_query (32-bit kernel mach_vm_offset_t = 4 bytes -> req 36B, rep 44B) */
static int mig_vm_page_query451(uint32_t tport, uint32_t rport, uint32_t addr, int32_t *out_disp, int32_t *out_ref) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t offset;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		int32_t disp;
		int32_t refcnt;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 36u;
	req.remote = tport;
	req.local = rport;
	req.id = 4814;
	req.ndr[4] = 1u;
	req.offset = addr;
	if (xsys_mach_msg(&req, 1u, 36u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 4914 || rep.ret != 0) return -3;
	*out_disp = rep.disp;
	*out_ref = rep.refcnt;
	return 0;
}

/* MIG 4818: mach_vm_purgable_control_external (32-bit kernel mach_vm_address_t = 4 bytes -> req 44B, rep 40B) */
static int mig_vm_purgable451(uint32_t tport, uint32_t rport, uint32_t addr, int32_t control, int32_t *inout_state) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t address;
		int32_t control;
		int32_t state;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		int32_t state;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 44u;
	req.remote = tport;
	req.local = rport;
	req.id = 4818;
	req.ndr[4] = 1u;
	req.address = addr;
	req.control = control;
	req.state = *inout_state;
	if (xsys_mach_msg(&req, 1u, 44u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 4918 || rep.ret != 0) return -3;
	*inout_state = rep.state;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor451 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--fse-vlan-451")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t bs_port = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd4;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (!h || xsys_dyld_image_count() != 4u) return 0xd4;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (!g_plug_fn || xsys_dispatch_wq_init() != 0) return 0xd4;

	uint32_t gport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4510beefu, 0u, &gport) != 0 || gport == 0u) return 0xd5;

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
	reg_msg.id = 0x4511;
	reg_msg.desc_cnt = 1u;
	reg_msg.p_name = gport;
	reg_msg.p_disp = 20u;
	reg_msg.p_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd5;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd6;
	if (req_msg.id != 0x4512 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xd6;

	uint32_t reply_port = req_msg.remote;
	uint32_t vt = 0u, slen = 0u; uint64_t u64_tok = 0ull; const void *sptr = 0;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, &u64_tok, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 8u || !x_memeq(sptr, "fse_vlan", 8u)) return 0xd6;
	xsys_vm_deallocate(tk, req_msg.ool_addr, req_msg.ool_size);

	/* 1. Dynamic /dev/fd (FDESC) Directory Introspection, /dev/stdin Symlink & Live Pipe FD Re-Open */
	char rl_buf[32];
	x_zero(rl_buf, sizeof(rl_buf));
	int rl_n = xsys_readlink451("/dev/stdin", rl_buf, sizeof(rl_buf) - 1u);
	if (rl_n <= 0 || !x_streq(rl_buf, "fd/0")) return 0xd7;

	int pfds[2] = { -1, -1 };
	if (xsys_pipe450(pfds) != 0 || pfds[0] < 0 || pfds[1] < 0) return 0xd7;

	int dfd = xsys_open("/dev/fd", 0u /* O_RDONLY */, 0u);
	if (dfd < 0) { xsys_close(pfds[0]); xsys_close(pfds[1]); return 0xd7; }
	int64_t dbase = 0;
	x_zero(g_dir_buf, sizeof(g_dir_buf));
	int dbytes = xsys_getdirentries64_451(dfd, g_dir_buf, sizeof(g_dir_buf), &dbase);
	xsys_close(dfd);
	int fd_entries = 0;
	for (int off = 0; off + 21 <= dbytes; ) {
		const struct dirent64_hdr451 *de = (const struct dirent64_hdr451 *)(g_dir_buf + off);
		if (de->d_reclen == 0u) break;
		fd_entries++;
		off += (int)de->d_reclen;
	}
	if (dbytes <= 0 || fd_entries < 4) { xsys_close(pfds[0]); xsys_close(pfds[1]); return 0xd7; }

	char devfd_w[32];
	fmt_devfd_path(devfd_w, pfds[1]);
	int dup_w = xsys_open(devfd_w, 1u /* O_WRONLY */, 0u);
	if (dup_w < 0 || dup_w == pfds[1]) {
		if (dup_w >= 0) xsys_close(dup_w);
		xsys_close(pfds[0]); xsys_close(pfds[1]);
		return 0xd7;
	}
	xsys_close(pfds[1]);
	if (xsys_write(dup_w, "FDESC451_OK!", 12u) != 12) {
		xsys_close(dup_w); xsys_close(pfds[0]); return 0xd7;
	}
	xsys_close(dup_w);
	char p_rx[16];
	x_zero(p_rx, sizeof(p_rx));
	int p_rn = xsys_read(pfds[0], p_rx, 12u);
	xsys_close(pfds[0]);
	if (p_rn != 12 || !x_memeq(p_rx, "FDESC451_OK!", 12u)) return 0xd7;

	/* 2. Real-Time /dev/fsevents Kernel VFS Mutation Stream (FSEVENTS_CLONE_32 + kqueue EVFILT_READ + TLV Parser) */
	(void)xsys_unlinkat446(-2, "/tmp/fse451_a.txt", 0);
	(void)xsys_unlinkat446(-2, "/tmp/fse451_b.txt", 0);
	int raw_fse = xsys_open("/dev/fsevents", 2u /* O_RDWR */, 0u);
	if (raw_fse < 0) return 0xd8;

	int8_t ev_actions[16];
	for (int i = 0; i < 16; i++) ev_actions[i] = 1 /* FSE_REPORT */;
	int32_t fse_fd = -1;
	struct fsevent_clone_args32_451 cargs;
	cargs.event_list = (uint32_t)ev_actions;
	cargs.num_events = 16;
	cargs.event_queue_depth = 128;
	cargs.fd_ptr = (uint32_t)&fse_fd;
	int clone_rc = xsys_ioctl442(raw_fse, 0x80107301u /* FSEVENTS_CLONE_32 */, &cargs);
	xsys_close(raw_fse);
	if (clone_rc != 0 || fse_fd < 0) return 0xd8;

	(void)xsys_fcntl442(fse_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint64_t fse_id0 = 0ull, fse_id1 = 0ull;
	if (xsys_ioctl442(fse_fd, 0x20007366u /* FSEVENTS_WANT_EXTENDED_INFO */, 0) != 0 ||
	    xsys_ioctl442(fse_fd, 0x40087367u /* FSEVENTS_GET_CURRENT_ID */, &fse_id0) != 0) {
		xsys_close(fse_fd);
		return 0xd8;
	}

	int kq = xsys_kqueue();
	if (kq < 0) { xsys_close(fse_fd); return 0xd8; }
	struct kevent64_s451 kev_reg, kev_out;
	x_zero(&kev_reg, sizeof(kev_reg));
	kev_reg.ident = (uint64_t)(uint32_t)fse_fd;
	kev_reg.filter = -1 /* EVFILT_READ */;
	kev_reg.flags = 0x0005u /* EV_ADD | EV_ENABLE */;
	if (xsys_kevent64(kq, &kev_reg, 1, 0, 0, 0u, 0) != 0) {
		xsys_close(kq); xsys_close(fse_fd); return 0xd8;
	}

	int tf = xsys_open("/tmp/fse451_a.txt", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (tf < 0 || xsys_write(tf, "FSE451_PAYLOAD!", 15u) != 15) {
		if (tf >= 0) xsys_close(tf);
		xsys_close(kq); xsys_close(fse_fd); return 0xd9;
	}
	xsys_close(tf);
	(void)xsys_chmod451("/tmp/fse451_a.txt", 0600u);
	(void)xsys_setxattr451("/tmp/fse451_a.txt", "user.fse451", "X451", 4u, 0u, 0);
	(void)xsys_removexattr451("/tmp/fse451_a.txt", "user.fse451", 0);
	(void)xsys_rename451("/tmp/fse451_a.txt", "/tmp/fse451_b.txt");
	(void)xsys_unlinkat446(-2, "/tmp/fse451_b.txt", 0);

	(void)xsys_ioctl442(fse_fd, 0x40087367u /* FSEVENTS_GET_CURRENT_ID */, &fse_id1);

	struct timespec32_451 kto = { 1, 0 };
	x_zero(&kev_out, sizeof(kev_out));
	int kev_n = xsys_kevent64(kq, 0, 0, &kev_out, 1, 0u, &kto);
	x_zero(g_fse_buf, sizeof(g_fse_buf));
	int fse_n = xsys_read(fse_fd, g_fse_buf, sizeof(g_fse_buf));
	xsys_close(kq);
	xsys_close(fse_fd);
	if (kev_n < 1 || fse_n < 24 || fse_id1 <= fse_id0) return 0xd9;

	uint32_t fse_ev_cnt = 0u, fse_type_mask = 0u, saw_our_path = 0u, saw_our_pid = 0u;
	uint32_t pos = 0u, lim = (uint32_t)fse_n;
	while (pos + 10u <= lim) {
		int32_t ev_type = 0, ev_pid = 0;
		memcpy(&ev_type, g_fse_buf + pos, 4u);
		memcpy(&ev_pid, g_fse_buf + pos + 4u, 4u);
		pos += 8u;
		uint32_t base_t = (uint32_t)ev_type & 0x0fffu;
		if (base_t < 32u) fse_type_mask |= (1u << base_t);
		if (ev_pid == self_pid) saw_our_pid = 1u;
		int done_ok = 0;
		while (pos + 2u <= lim) {
			uint16_t atype = 0u;
			memcpy(&atype, g_fse_buf + pos, 2u);
			pos += 2u;
			if (atype == 0xb33fu /* FSE_ARG_DONE */) {
				done_ok = 1;
				break;
			}
			if (pos + 2u > lim) break;
			uint16_t alen = 0u;
			memcpy(&alen, g_fse_buf + pos, 2u);
			pos += 2u;
			if (pos + (uint32_t)alen > lim) { pos = lim; break; }
			if (atype == 0x0002u /* FSE_ARG_STRING */ &&
			    x_memcontains(g_fse_buf + pos, (uint32_t)alen, "fse451_", 7u)) {
				saw_our_path = 1u;
			}
			pos += (uint32_t)alen;
		}
		if (!done_ok) break;
		fse_ev_cnt++;
	}
	if (fse_ev_cnt < 3u || !saw_our_path || !saw_our_pid || (fse_type_mask & 0x3u /* CREATE|DELETE */) == 0u) {
		return 0xda;
	}

	/* 3. IEEE 802.1Q Tagged VLAN Trunking (vlan0<->vlan1 VID 451 vs Isolated vlan2 VID 452) */
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xdb;
	if_destroy451(ctl_s, "vlan0");
	if_destroy451(ctl_s, "vlan1");
	if_destroy451(ctl_s, "vlan2");
	if_destroy451(ctl_s, "feth0");
	if_destroy451(ctl_s, "feth1");

	int vlan_ok = 0;
	if (if_create451(ctl_s, "feth0") == 0 && if_create451(ctl_s, "feth1") == 0 &&
	    if_create451(ctl_s, "vlan0") == 0 && if_create451(ctl_s, "vlan1") == 0 &&
	    if_create451(ctl_s, "vlan2") == 0) {
		struct if_fake_req451 freq;
		struct ifdrv32_451 ifd;
		x_zero(&freq, sizeof(freq));
		x_zero(&ifd, sizeof(ifd));
		x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
		x_strcopy(ifd.ifd_name, "feth0", 16u);
		ifd.ifd_cmd = 1u /* IF_FAKE_S_CMD_SET_PEER */;
		ifd.ifd_len = sizeof(freq);
		ifd.ifd_data = (uint32_t)&freq;

		struct vlanreq451 vr0, vr1, vr2, vrg;
		x_zero(&vr0, sizeof(vr0)); x_strcopy(vr0.vlr_parent, "feth0", 16u); vr0.vlr_tag = 451u;
		x_zero(&vr1, sizeof(vr1)); x_strcopy(vr1.vlr_parent, "feth1", 16u); vr1.vlr_tag = 451u;
		x_zero(&vr2, sizeof(vr2)); x_strcopy(vr2.vlr_parent, "feth1", 16u); vr2.vlr_tag = 452u;
		x_zero(&vrg, sizeof(vrg));

		struct ifreq32_451 vifr0, vifr1, vifr2, vifrg;
		x_zero(&vifr0, sizeof(vifr0)); x_strcopy(vifr0.ifr_name, "vlan0", 16u); vifr0.ifr_ifru.ifru_data = (uint32_t)&vr0;
		x_zero(&vifr1, sizeof(vifr1)); x_strcopy(vifr1.ifr_name, "vlan1", 16u); vifr1.ifr_ifru.ifru_data = (uint32_t)&vr1;
		x_zero(&vifr2, sizeof(vifr2)); x_strcopy(vifr2.ifr_name, "vlan2", 16u); vifr2.ifr_ifru.ifru_data = (uint32_t)&vr2;
		x_zero(&vifrg, sizeof(vifrg)); x_strcopy(vifrg.ifr_name, "vlan0", 16u); vifrg.ifr_ifru.ifru_data = (uint32_t)&vrg;

		if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) == 0 &&
		    if_set_up451(ctl_s, "feth0") == 0 && if_set_up451(ctl_s, "feth1") == 0 &&
		    xsys_ioctl442(ctl_s, 0x8020697eu /* SIOCSIFVLAN */, &vifr0) == 0 &&
		    xsys_ioctl442(ctl_s, 0x8020697eu /* SIOCSIFVLAN */, &vifr1) == 0 &&
		    xsys_ioctl442(ctl_s, 0x8020697eu /* SIOCSIFVLAN */, &vifr2) == 0 &&
		    xsys_ioctl442(ctl_s, 0xc020697fu /* SIOCGIFVLAN */, &vifrg) == 0 &&
		    x_streq(vrg.vlr_parent, "feth0") && vrg.vlr_tag == 451u &&
		    if_set_ipv4_451(ctl_s, "vlan0", 0x0a2d0101u, 0x0a2d01ffu, 0xffffff00u) == 0 &&
		    if_set_ipv4_451(ctl_s, "vlan1", 0x0a2d0102u, 0x0a2d01ffu, 0xffffff00u) == 0 &&
		    if_set_ipv4_451(ctl_s, "vlan2", 0x0a2d0202u, 0x0a2d02ffu, 0xffffff00u) == 0 &&
		    if_set_up451(ctl_s, "vlan0") == 0 &&
		    if_set_up451(ctl_s, "vlan1") == 0 &&
		    if_set_up451(ctl_s, "vlan2") == 0) {
			int rx_v1 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
			int rx_v2 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
			int tx_v0 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
			int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
			if (rx_v1 >= 0 && rx_v2 >= 0 && tx_v0 >= 0 && bpf_fd >= 0) {
				(void)xsys_fcntl442(rx_v1, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				(void)xsys_fcntl442(rx_v2, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				(void)xsys_fcntl442(tx_v0, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				int one = 1;
				(void)xsys_setsockopt449(rx_v1, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
				(void)xsys_setsockopt449(rx_v1, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);
				(void)xsys_setsockopt449(rx_v2, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
				(void)xsys_setsockopt449(rx_v2, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);

				uint32_t blen = 4096u, u_one = 1u;
				struct ifreq32_451 bifr;
				x_zero(&bifr, sizeof(bifr));
				x_strcopy(bifr.ifr_name, "feth1", 16u);
				(void)xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &blen);
				(void)xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &bifr);
				(void)xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &u_one);
				(void)xsys_ioctl442(bpf_fd, 0x20004269u /* BIOCPROMISC */, 0);
				(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);

				struct sockaddr_in451 b4, d4, src4;
				x_zero(&b4, sizeof(b4));
				b4.sin_len = 16u; b4.sin_family = 2u; b4.sin_port = bswap16_451(14512u); b4.sin_addr = 0u;
				struct { uint32_t imr_multiaddr; uint32_t imr_interface; } mr1, mr2;
				mr1.imr_multiaddr = bswap32_451(0xeffc0451u); /* 239.252.4.81 */
				mr1.imr_interface = bswap32_451(0x0a2d0102u); /* 10.45.1.2 (vlan1, VID 451) */
				mr2.imr_multiaddr = bswap32_451(0xeffc0451u); /* 239.252.4.81 */
				mr2.imr_interface = bswap32_451(0x0a2d0202u); /* 10.45.2.2 (vlan2, VID 452) */

				uint32_t mif_v0 = bswap32_451(0x0a2d0101u); /* 10.45.1.1 (vlan0, VID 451) */
				uint8_t mttl = 1u, mloop_off = 0u; /* IP_MULTICAST_LOOP=0 forces physical feth0->feth1 802.1Q transit! */
				x_zero(&d4, sizeof(d4));
				d4.sin_len = 16u; d4.sin_family = 2u; d4.sin_port = bswap16_451(14512u); d4.sin_addr = bswap32_451(0xeffc0451u);

				if (xsys_bind449(rx_v1, &b4, 16u) == 0 &&
				    xsys_bind449(rx_v2, &b4, 16u) == 0 &&
				    xsys_setsockopt449(rx_v1, 0, 12 /* IP_ADD_MEMBERSHIP */, &mr1, 8u) == 0 &&
				    xsys_setsockopt449(rx_v2, 0, 12 /* IP_ADD_MEMBERSHIP */, &mr2, 8u) == 0 &&
				    xsys_setsockopt449(tx_v0, 0, 9  /* IP_MULTICAST_IF */, &mif_v0, 4u) == 0 &&
				    xsys_setsockopt449(tx_v0, 0, 10 /* IP_MULTICAST_TTL */, &mttl, 1u) == 0 &&
				    xsys_setsockopt449(tx_v0, 0, 11 /* IP_MULTICAST_LOOP */, &mloop_off, 1u) == 0 &&
				    xsys_sendto442(tx_v0, "VLAN451_8021Q_TAGGED_OK!", 24u, 0, &d4, 16u) == 24) {
					char vrx1[48], vrx2[48];
					int got_v1 = -1;
					for (uint32_t tr = 0u; tr < 128u; tr++) {
						x_zero(vrx1, sizeof(vrx1));
						uint32_t sl = sizeof(src4);
						int rn = xsys_recvfrom442(rx_v1, vrx1, sizeof(vrx1), 0, &src4, &sl);
						if (rn == 24 && x_memeq(vrx1, "VLAN451_8021Q_TAGGED_OK!", 24u) &&
						    src4.sin_addr == bswap32_451(0x0a2d0101u)) {
							got_v1 = rn;
							break;
						}
						xsys_swtch_pri();
					}
					uint32_t sl2 = sizeof(src4);
					int rn_v2 = xsys_recvfrom442(rx_v2, vrx2, sizeof(vrx2), 0, &src4, &sl2);
					x_zero(g_fse_buf, sizeof(g_fse_buf));
					int bpf_n = xsys_read(bpf_fd, g_fse_buf, sizeof(g_fse_buf));
					if (got_v1 == 24 && rn_v2 == -35 /* -EAGAIN: VID 452 strictly isolated! */ && bpf_n > 40) {
						vlan_ok = 1;
					}
				}
			}
			if (bpf_fd >= 0) xsys_close(bpf_fd);
			if (tx_v0 >= 0) xsys_close(tx_v0);
			if (rx_v2 >= 0) xsys_close(rx_v2);
			if (rx_v1 >= 0) xsys_close(rx_v1);
		}
	}
	if_destroy451(ctl_s, "vlan0");
	if_destroy451(ctl_s, "vlan1");
	if_destroy451(ctl_s, "vlan2");
	if_destroy451(ctl_s, "feth0");
	if_destroy451(ctl_s, "feth1");
	xsys_close(ctl_s);
	if (!vlan_ok) return 0xdb;

	/* 4. Kernel Zero-Copy SYS_sendfile (337) with user32_sf_hdtr (2 Headers + 128B File Slice + 1 Trailer = 151B) */
	(void)xsys_unlinkat446(-2, "/tmp/sf451.bin", 0);
	int sff = xsys_open("/tmp/sf451.bin", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (sff < 0) return 0xdc;
	uint8_t sf_src[256];
	for (uint32_t i = 0u; i < 256u; i++) sf_src[i] = (uint8_t)('A' + (i & 15u));
	if (xsys_write(sff, sf_src, 256u) != 256) { xsys_close(sff); return 0xdc; }

	int ls = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 6 /* IPPROTO_TCP */);
	int cs = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 6 /* IPPROTO_TCP */);
	int sf_ok = 0;
	uint64_t sf_sent = 0ull;
	if (ls >= 0 && cs >= 0) {
		int one = 1;
		(void)xsys_setsockopt449(ls, 0xffff /* SOL_SOCKET */, 0x0004 /* SO_REUSEADDR */, &one, 4u);
		struct sockaddr_in451 lsa;
		x_zero(&lsa, sizeof(lsa));
		lsa.sin_len = 16u;
		lsa.sin_family = 2u;
		lsa.sin_port = 0u; /* ephemeral port */
		lsa.sin_addr = bswap32_451(0x7f000001u);
		uint32_t lslen = 16u;
		if (xsys_bind449(ls, &lsa, 16u) == 0 &&
		    xsys_listen451(ls, 2) == 0 &&
		    xsys_getsockname451(ls, &lsa, &lslen) == 0 && lsa.sin_port != 0u &&
		    xsys_connect443(cs, &lsa, 16u) == 0) {
			struct sockaddr_in451 psa;
			uint32_t pslen = 16u;
			int as = xsys_accept451(ls, &psa, &pslen);
			if (as >= 0) {
				struct iovec32_451 hdrs[2] = {
					{ (uint32_t)"SF451_H1:", 9u },
					{ (uint32_t)"H2|",       3u },
				};
				struct iovec32_451 trls[1] = {
					{ (uint32_t)"|TRL451_END", 11u },
				};
				struct user32_sf_hdtr451 hdtr = {
					(uint32_t)hdrs, 2,
					(uint32_t)trls, 1
				};
				sf_sent = 140ull; /* XNU sendfile nbytes includes 12B headers + 128B file slice (+ 11B trailer = 151B out) */
				int sfrc = xsys_sendfile451(sff, cs, 32ull, &sf_sent, &hdtr, 0);
				xsys_close(cs);
				cs = -1;
				uint8_t rx_sf[192];
				x_zero(rx_sf, sizeof(rx_sf));
				uint32_t got = 0u;
				while (got < sizeof(rx_sf)) {
					int rn = xsys_recv448(as, rx_sf + got, sizeof(rx_sf) - got, 0);
					if (rn <= 0) break;
					got += (uint32_t)rn;
				}
				xsys_close(as);
				if (sfrc == 0 && sf_sent == 151ull && got == 151u &&
				    x_memeq(rx_sf, "SF451_H1:H2|", 12u) &&
				    x_memeq(rx_sf + 12, sf_src + 32, 128u) &&
				    x_memeq(rx_sf + 140, "|TRL451_END", 11u)) {
					sf_ok = 1;
				}
			}
		}
	}
	if (cs >= 0) xsys_close(cs);
	if (ls >= 0) xsys_close(ls);
	xsys_close(sff);
	(void)xsys_unlinkat446(-2, "/tmp/sf451.bin", 0);
	if (!sf_ok) return 0xdc;

	/* 5. Mach Purgeable VM (MIG 4818) & Page Query (MIG 4814) + Kernel Precision NTP PLL (527/528) */
	uint32_t pva = 0u;
	if (xsys_vm_allocate_flags451(tk, &pva, 4096u, 0x0003 /* VM_FLAGS_ANYWHERE | VM_FLAGS_PURGABLE */) != 0 || pva == 0u) {
		return 0xdd;
	}
	*(volatile uint32_t *)pva = 0x451aa55u;
	int32_t pdisp = 0, pref = 0;
	int32_t pstate_g0 = 0, pstate_s1 = 1 /* VM_PURGABLE_VOLATILE */, pstate_g1 = 0, pstate_s0 = 0 /* VM_PURGABLE_NONVOLATILE */;
	int purg_ok = (
	    mig_vm_page_query451(tk, rport, pva, &pdisp, &pref) == 0 &&
	    (pdisp & 0x9 /* PRESENT(1) | DIRTY(8) */) == 0x9 && pref >= 1 &&
	    mig_vm_purgable451(tk, rport, pva, 1 /* GET_STATE */, &pstate_g0) == 0 &&
	    (pstate_g0 & 3) == 0 /* NONVOLATILE */ &&
	    mig_vm_purgable451(tk, rport, pva, 0 /* SET_STATE */, &pstate_s1) == 0 &&
	    (pstate_s1 & 3) == 0 /* returns previous state NONVOLATILE */ &&
	    mig_vm_purgable451(tk, rport, pva, 1 /* GET_STATE */, &pstate_g1) == 0 &&
	    (pstate_g1 & 3) == 1 /* VOLATILE */ &&
	    mig_vm_purgable451(tk, rport, pva, 0 /* SET_STATE */, &pstate_s0) == 0 &&
	    (pstate_s0 & 3) == 1 /* returns previous state VOLATILE */ &&
	    *(volatile uint32_t *)pva == 0x451aa55u
	);
	xsys_vm_deallocate(tk, pva, 4096u);
	if (!purg_ok) return 0xdd;

	struct user32_ntptimeval451 ntv;
	struct user32_timex451 tx;
	x_zero(&ntv, sizeof(ntv));
	x_zero(&tx, sizeof(tx));
	tx.modes = 0u; /* pure readback of kernel NTP PLL parameters */
	int ntp_g = xsys_ntp_gettime451(&ntv);
	int ntp_a = xsys_ntp_adjtime451(&tx);
	if ((ntp_g != 0 && ntp_g != -5) || (ntv.time_state != 0 && ntv.time_state != 5) || ntv.esterror <= 0 ||
	    ntp_a < 0 || tx.tolerance != 32500000) return 0xde;

	/* 6. 4-Core GCD Workqueue + ST7789 Coral-Gold Band 180..204 (0xfd20) + XPC1 CoW OOL bplist00 */
	uint32_t wfn = (uint32_t)&wq_fsevlan_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xdf;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xdf;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe0;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(180u, 204u, 0xfd20u /* Coral-Gold */, &fb_hash) != 0 || fb_hash == 0u) return 0xe1;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe2;
	struct xcf_kv451 kvs[5] = {
		{ "status",  2u, 0ull, "FV451", 5u },
		{ "wq_xor",  1u, (uint64_t)g_plug_xor, 0, 0u },
		{ "fse_cnt", 1u, (uint64_t)fse_ev_cnt, 0, 0u },
		{ "sf_sent", 1u, sf_sent, 0, 0u },
		{ "ntp_tol", 1u, (uint64_t)(uint32_t)tx.tolerance, 0, 0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe2;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4513;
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
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4514) return 0xe2;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4510beefu, 0u) != 0) return 0xe2;
	xsys_mach_port_dealloc(tk, rport);
	return 0x80;
}
