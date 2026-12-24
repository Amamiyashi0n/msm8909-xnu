/*
 * Milestone #457: userland/apps/raw6_port.c (/tmp/raw6_port457, armv7k MH_PIE, 0 blx, exit 0x86)
 * 1. IPv6 Raw Custom-Protocol Checksum Offload (SOCK_RAW Next-Header 253, IPV6_CHECKSUM=26) &
 *    4,096 B Multi-Fragment IPv6 IPPROTO_FRAGMENT (44) Split/Reassembly (IPV6_USE_MIN_MTU=42, IPV6_DONTFRAG=62)
 *    with Live iptap0 (DLT_PKTAP=149) 4-Fragment Wire & Process-Attribution Capture
 * 2. Darwin Open File Description (OFD) Byte-Range Record Locking (F_OFD_SETLK=90, F_OFD_GETLK=92) &
 *    Fileglob Cache/Direct Governance (F_NOCACHE=48, F_NODIRECT=62)
 * 3. Darwin BSD Process Dirty-Transaction Lifecycle (PROC_INFO_CALL_DIRTYCONTROL=8 TRACK/SET/GET/CLEAR),
 *    Kernel Self-Thread Naming (PROC_SELFSET_THREADNAME=2), Combined Task+BSD Telemetry (PROC_PIDTASKALLINFO=2),
 *    Thread Enumeration (PROC_PIDLISTTHREADS=6 + PROC_PIDTHREADINFO=5) & VM Region Walk (PROC_PIDREGIONINFO=7)
 * 4. Mach Port Space Introspection, Context Tagging, Queue-Limit Governance, Dual-Seqno Non-Destructive Queue Peek &
 *    Asynchronous Dead-Name Notification (MIG 3201, 3204, 3205, 3208, 3209, 3213, 3214, 3217, 3218, 3224, 3228, 3229, 3235)
 * 5. Pipe-Synchronized kqueue EVFILT_PROC (NOTE_EXIT | NOTE_EXITSTATUS, child exit 0x4e) +
 *    4-Core GCD Workqueue + dlclose + ST7789 Ice-Cyan Band 132..154 (0x07ff) + XPC1 CoW OOL bplist00 ("RP457")
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv457 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};

struct sockaddr_in6_457 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct ifreq32_457 {
	char ifr_name[16];
	union {
		int16_t ifru_flags;
		uint8_t ifru_pad[16];
	} ifr_ifru;
};

struct ifdrv32_457 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

struct if_fake_req457 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct in6_aliasreq32_457 {
	char ifra_name[16];
	struct sockaddr_in6_457 ifra_addr;
	struct sockaddr_in6_457 ifra_dstaddr;
	struct sockaddr_in6_457 ifra_prefixmask;
	int32_t ifra_flags;
	uint32_t ia6t_expire;
	uint32_t ia6t_preferred;
	uint32_t ia6t_vltime;
	uint32_t ia6t_pltime;
};

struct pktap_filter457 {
	uint32_t filter_op;
	uint32_t filter_param;
	char filter_ifname[24];
};

struct flock457 {
	int64_t l_start;
	int64_t l_len;
	int32_t l_pid;
	int16_t l_type;
	int16_t l_whence;
};

struct kevent64_457 {
	uint64_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t data;
	uint64_t udata;
	uint64_t ext[2];
};

struct timespec32_457 {
	int32_t tv_sec;
	int32_t tv_nsec;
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
extern int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz);
extern int xsys_proc_setthreadname(const char *name);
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
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_sysctl444(const int *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_pipe450(int fds[2]);
extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern int xsys_unlink453(const char *path);
extern void xsys_exit453(int code);

static volatile uint32_t g_ctor457 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_frag_tx[4096];
static uint8_t g_frag_rx[4096];
static uint8_t g_bpf_buf[32768];
static uint8_t g_pi_buf[256] __attribute__((aligned(8)));
static uint8_t g_rt_buf[8192];

__attribute__((constructor))
static void raw6port457_ctor(void) {
	g_ctor457 = xsys_step_order(2u);
}

void *memset(void *dst, int c, uint32_t n) {
	uint8_t *b = (uint8_t *)dst;
	for (uint32_t i = 0u; i < n; i++) b[i] = (uint8_t)c;
	return dst;
}

void *memcpy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
	return dst;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	if (cap == 0u) return;
	while (i + 1u < cap && src[i] != '\0') { dst[i] = src[i]; i++; }
	dst[i] = '\0';
}

static uint16_t bswap16_457(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static void if_destroy457(int ctl_s, const char *name) {
	struct ifreq32_457 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, name, 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

static int if_create457(int ctl_s, const char *name) {
	struct ifreq32_457 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, name, 16u);
	return xsys_ioctl442(ctl_s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static uint32_t get_u16_le457(const uint8_t *p) {
	return (uint32_t)p[0] | ((uint32_t)p[1] << 8);
}

static uint32_t get_u32_le457(const uint8_t *p) {
	return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint32_t x_strlen457(const char *s) {
	uint32_t n = 0u;
	while (s[n] != '\0') n++;
	return n;
}

static int if_set_up457(int ctl_s, const char *name) {
	struct ifreq32_457 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, name, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)(ifr.ifr_ifru.ifru_flags | 1 /* IFF_UP */);
	return xsys_ioctl442(ctl_s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_attach_lla6_457(int s6, const char *ifname, uint8_t host_last) {
	struct in6_aliasreq32_457 a6;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, ifname, 16u);
	int prc = xsys_ioctl442(s6, 0xc078696eu /* SIOCPROTOATTACH_IN6_32 */, &a6);
	if (prc != 0 && prc != -17 /* -EEXIST */) return prc;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, ifname, 16u);
	a6.ifra_addr.sin6_len = 28u;
	a6.ifra_addr.sin6_family = 30u;
	a6.ifra_addr.sin6_addr[0] = 0xfeu;
	a6.ifra_addr.sin6_addr[1] = 0x80u;
	a6.ifra_addr.sin6_addr[12] = 0x04u;
	a6.ifra_addr.sin6_addr[13] = 0x57u;
	a6.ifra_addr.sin6_addr[15] = host_last;
	a6.ifra_prefixmask.sin6_len = 28u;
	a6.ifra_prefixmask.sin6_family = 30u;
	for (uint32_t i = 0u; i < 8u; i++) a6.ifra_prefixmask.sin6_addr[i] = 0xffu;
	a6.ifra_flags = 0x0020; /* IN6_IFF_NODAD */
	a6.ia6t_vltime = 0xffffffffu;
	a6.ia6t_pltime = 0xffffffffu;
	return xsys_ioctl442(s6, 0x8078691au /* SIOCAIFADDR_IN6_32 */, &a6);
}

static uint32_t lookup_ifindex457(const char *ifname) {
	int mib[6] = { 4 /* CTL_NET */, 17 /* PF_ROUTE */, 0, 0, 6 /* NET_RT_IFLIST2 */, 0 };
	uint32_t sz = sizeof(g_rt_buf);
	x_zero(g_rt_buf, sizeof(g_rt_buf));
	if (xsys_sysctl444(mib, 6u, g_rt_buf, &sz, 0, 0u) != 0 || sz < 64u) return 0u;
	uint32_t nlen = x_strlen457(ifname);
	uint32_t off = 0u;
	while (off + 16u <= sz) {
		uint32_t mlen = get_u16_le457(g_rt_buf + off);
		if (mlen < 16u || off + mlen > sz) break;
		if (g_rt_buf[off + 3u] == 0x12u /* RTM_IFINFO2 */) {
			uint32_t iidx = get_u16_le457(g_rt_buf + off + 12u);
			for (uint32_t k = off + 16u; k + 8u + nlen <= off + mlen; k++) {
				if (g_rt_buf[k + 1u] == 18u /* AF_LINK */ &&
				    get_u16_le457(g_rt_buf + k + 2u) == iidx &&
				    g_rt_buf[k + 5u] == (uint8_t)nlen &&
				    x_memeq(g_rt_buf + k + 8u, ifname, nlen)) {
					return iidx;
				}
			}
		}
		off += mlen;
	}
	return 0u;
}

__attribute__((noinline))
static uint32_t call_plug_u32x2_457(uint32_t fn_addr, uint32_t a, uint32_t b) {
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

static void wq_worker457(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4570u + slot;
	uint32_t b = 0xd457u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_457(fn, a, b);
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

#pragma pack(push, 4)
struct mig_hdr457 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};
#pragma pack(pop)

static int mig_rpc457(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rport, int32_t exp_id) {
	struct mig_hdr457 *rh = (struct mig_hdr457 *)rep;
	if (xsys_mach_msg(req, 1u /* MACH_SEND_MSG */, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u /* MACH_RCV_MSG | MACH_RCV_TIMEOUT */, 0u, rsz, rport, 3000u) != 0) return -2;
	if (rh->id != exp_id) return -3;
	return 0;
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if (g_ctor457 != 3u) return 0xd0;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;

	/* === 1A. IPv6 Raw Socket (Next-Header 253) + IPV6_CHECKSUM (26) Kernel Offload & Verification === */
	int raw_rx = xsys_socket442(30 /* AF_INET6 */, 3 /* SOCK_RAW */, 253);
	int raw_tx = xsys_socket442(30 /* AF_INET6 */, 3 /* SOCK_RAW */, 253);
	int raw_bad = xsys_socket442(30 /* AF_INET6 */, 3 /* SOCK_RAW */, 253);
	if (raw_rx < 0 || raw_tx < 0 || raw_bad < 0) return 0xd1;
	(void)xsys_fcntl442(raw_rx, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct sockaddr_in6_457 lo6;
	x_zero(&lo6, sizeof(lo6));
	lo6.sin6_len = 28u;
	lo6.sin6_family = 30u;
	lo6.sin6_addr[15] = 1u;
	if (xsys_bind442(raw_rx, &lo6, 28u) != 0) return 0xd1;

	int csum_off6 = 6, csum_dis = -1, csum_odd = 5, csum_neg3 = -3, got_off = -99, init_off = 0;
	uint32_t opt_len = 4u;
	if (xsys_getsockopt450(raw_bad, 41, 26, &init_off, &opt_len) != 0 || init_off != -1 ||
	    xsys_setsockopt443(raw_bad, 41, 26, &csum_odd, 4u) != -22 /* -EINVAL */ ||
	    xsys_setsockopt443(raw_bad, 41, 26, &csum_neg3, 4u) != -22 /* -EINVAL */ ||
	    xsys_setsockopt443(raw_rx, 41 /* IPPROTO_IPV6 */, 26 /* IPV6_CHECKSUM */, &csum_off6, 4u) != 0 ||
	    xsys_setsockopt443(raw_tx, 41 /* IPPROTO_IPV6 */, 26 /* IPV6_CHECKSUM */, &csum_off6, 4u) != 0 ||
	    xsys_setsockopt443(raw_bad, 41 /* IPPROTO_IPV6 */, 26 /* IPV6_CHECKSUM */, &csum_off6, 4u) != 0 ||
	    xsys_setsockopt443(raw_bad, 41 /* IPPROTO_IPV6 */, 26 /* IPV6_CHECKSUM */, &csum_dis, 4u) != 0 ||
	    xsys_getsockopt450(raw_tx, 41, 26, &got_off, &opt_len) != 0 || got_off != 6 ||
	    xsys_getsockopt450(raw_bad, 41, 26, &init_off, &opt_len) != 0 || init_off != -1) {
		return 0xd2;
	}

	uint8_t raw_pkt[24], raw_buf[32];
	memcpy(raw_pkt, "RAW657", 6u);
	raw_pkt[6] = 0u;
	raw_pkt[7] = 0u;
	memcpy(raw_pkt + 8u, "_CSUM253_KERN_OK", 16u);
	x_zero(raw_buf, sizeof(raw_buf));
	if (xsys_sendto442(raw_tx, raw_pkt, 24u, 0, &lo6, 28u) != 24) return 0xd2;

	int rlen = -35;
	for (int t = 0; t < 500; t++) {
		rlen = xsys_recvfrom442(raw_rx, raw_buf, sizeof(raw_buf), 0, 0, 0);
		if (rlen >= 0) break;
		xsys_swtch_pri();
	}
	uint16_t wire_csum = (uint16_t)((uint16_t)raw_buf[6] | ((uint16_t)raw_buf[7] << 8));
	if (rlen != 24 || !x_memeq(raw_buf, "RAW657", 6u) ||
	    !x_memeq(raw_buf + 8, "_CSUM253_KERN_OK", 16u) || wire_csum == 0u) {
		return 0xd3;
	}

	/* Corrupt 1 payload bit with IPV6_CHECKSUM=-1 disabled on sender -> rip6_input must drop */
	raw_buf[8] ^= 0xffu;
	if (xsys_sendto442(raw_bad, raw_buf, 24u, 0, &lo6, 28u) != 24) return 0xd3;
	for (int t = 0; t < 32; t++) xsys_swtch_pri();
	uint8_t bad_rx[32];
	if (xsys_recvfrom442(raw_rx, bad_rx, sizeof(bad_rx), 0, 0, 0) != -35 /* -EAGAIN */) {
		return 0xd3;
	}
	xsys_close(raw_rx);
	xsys_close(raw_tx);
	xsys_close(raw_bad);

	/* === 1B. 4,096 B Multi-Fragment IPv6 IPPROTO_FRAGMENT (44) + iptap0 (DLT_PKTAP=149) Capture === */
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xd4;
	if_destroy457(ctl_s, "iptap0");
	if (if_create457(ctl_s, "iptap0") != 0) { xsys_close(ctl_s); return 0xd4; }

	int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf_fd < 0) { if_destroy457(ctl_s, "iptap0"); xsys_close(ctl_s); return 0xd4; }
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint32_t req_blen = 32768u, bpf_dlt = 0u, one = 1u;
	struct ifreq32_457 tap_ifr;
	x_zero(&tap_ifr, sizeof(tap_ifr));
	x_strcopy(tap_ifr.ifr_name, "iptap0", 16u);
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &tap_ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 || bpf_dlt != 149u ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0) {
		xsys_close(bpf_fd);
		if_destroy457(ctl_s, "iptap0");
		xsys_close(ctl_s);
		return 0xd4;
	}

	int u6_rx = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int u6_tx = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	if (u6_rx < 0 || u6_tx < 0) {
		xsys_close(bpf_fd); if_destroy457(ctl_s, "iptap0"); xsys_close(ctl_s);
		return 0xd5;
	}
	(void)xsys_fcntl442(u6_rx, 4, 4u);
	int sock_buf64k = 65536;
	(void)xsys_setsockopt443(u6_rx, 0xffff /* SOL_SOCKET */, 0x1002 /* SO_RCVBUF */, &sock_buf64k, 4u);
	(void)xsys_setsockopt443(u6_tx, 0xffff /* SOL_SOCKET */, 0x1001 /* SO_SNDBUF */, &sock_buf64k, 4u);

	struct sockaddr_in6_457 u6_addr;
	x_zero(&u6_addr, sizeof(u6_addr));
	u6_addr.sin6_len = 28u;
	u6_addr.sin6_family = 30u;
	u6_addr.sin6_port = bswap16_457(14571u);
	u6_addr.sin6_addr[15] = 1u;
	if (xsys_bind442(u6_rx, &u6_addr, 28u) != 0) {
		xsys_close(u6_rx); xsys_close(u6_tx); xsys_close(bpf_fd);
		if_destroy457(ctl_s, "iptap0"); xsys_close(ctl_s);
		return 0xd5;
	}

	int minmtu_all = 1, df_on = 1, df_off = 0, got_mm = 0, got_df = 0;
	uint32_t l4 = 4u;
	if (xsys_setsockopt443(u6_tx, 41, 42 /* IPV6_USE_MIN_MTU */, &minmtu_all, 4u) != 0 ||
	    xsys_setsockopt443(u6_tx, 41, 62 /* IPV6_DONTFRAG */, &df_on, 4u) != 0 ||
	    xsys_getsockopt450(u6_tx, 41, 42, &got_mm, &l4) != 0 || got_mm != 1 ||
	    xsys_getsockopt450(u6_tx, 41, 62, &got_df, &l4) != 0 || got_df != 1) {
		xsys_close(u6_rx); xsys_close(u6_tx); xsys_close(bpf_fd);
		if_destroy457(ctl_s, "iptap0"); xsys_close(ctl_s);
		return 0xd5;
	}

	for (uint32_t i = 0u; i < 4096u; i++) {
		g_frag_tx[i] = (uint8_t)(((i * 73u) + 0x57u) ^ (i >> 4));
	}
	/* Case 2-b (ip6_output.c:1728): IPV6_DONTFRAG=1 rejects > IN6_LINKMTU(lo0)=16384 B with -EMSGSIZE (-40) */
	if (xsys_sendto442(u6_tx, g_bpf_buf, 17000u, 0, &u6_addr, 28u) != -40) {
		xsys_close(u6_rx); xsys_close(u6_tx); xsys_close(bpf_fd);
		if_destroy457(ctl_s, "iptap0"); xsys_close(ctl_s);
		return 0xd6;
	}
	/* Case 2-a (ip6_output.c:1739): IPV6_DONTFRAG=1 overrides IPV6_USE_MIN_MTU=1 when tlen <= 16384 B */
	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	if (xsys_sendto442(u6_tx, g_frag_tx, 4096u, 0, &u6_addr, 28u) != 4096) {
		xsys_close(u6_rx); xsys_close(u6_tx); xsys_close(bpf_fd);
		if_destroy457(ctl_s, "iptap0"); xsys_close(ctl_s);
		return 0xd6;
	}
	int rx_unfrag = -35;
	for (int t = 0; t < 500; t++) {
		rx_unfrag = xsys_recvfrom442(u6_rx, g_frag_rx, 4096u, 0, 0, 0);
		if (rx_unfrag >= 0) break;
		xsys_swtch_pri();
	}
	uint32_t seen_proc = 0u;
	{
		int bn0 = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
		uint32_t b0 = 0u;
		while (bn0 > 0 && b0 + 18u <= (uint32_t)bn0) {
			uint32_t caplen = *(uint32_t *)(g_bpf_buf + b0 + 8u);
			uint16_t hdrlen = *(uint16_t *)(g_bpf_buf + b0 + 16u);
			if (hdrlen < 18u || b0 + (uint32_t)hdrlen + caplen > (uint32_t)bn0) break;
			const uint8_t *pkt = g_bpf_buf + b0 + (uint32_t)hdrlen;
			if (caplen >= 200u && *(const uint32_t *)(pkt + 0u) == 156u &&
			    *(const uint32_t *)(pkt + 156u) == 30u &&
			    *(const int32_t *)(pkt + 52u) == self_pid &&
			    x_memeq(pkt + 56u, "raw6_port457", 12u)) {
				seen_proc = 1u;
			}
			uint32_t adv = ((uint32_t)hdrlen + caplen + 3u) & ~3u;
			if (adv == 0u) break;
			b0 += adv;
		}
	}
	xsys_close(bpf_fd);
	if_destroy457(ctl_s, "iptap0");
	xsys_close(ctl_s);
	if (rx_unfrag != 4096 || !x_memeq(g_frag_rx, g_frag_tx, 4096u) || seen_proc == 0u) {
		xsys_close(u6_rx); xsys_close(u6_tx);
		return 0xd6;
	}

	/* Case 1-b: 4,096 B IPv6 Multicast ([ff02::457]:14572, IPV6_MMTU=1280 B) over Paired feth0 <-> feth1
	 * (no IFNET_IPV6_FRAGMENT offload!) -> ip6_do_fragmentation emits 4 wire IPPROTO_FRAGMENT (44) Ethernet frames
	 * captured with process attribution on pktap0 (DLT_PKTAP=149) and reassembled bit-for-bit by frag6_input! */
	xsys_close(u6_rx);
	xsys_close(u6_tx);

	ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int ctl6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0 || ctl6 < 0) return 0xd7;
	if_destroy457(ctl_s, "pktap0");
	if_destroy457(ctl_s, "feth0");
	if_destroy457(ctl_s, "feth1");
	if (if_create457(ctl_s, "feth0") != 0 || if_create457(ctl_s, "feth1") != 0 || if_create457(ctl_s, "pktap0") != 0) {
		if_destroy457(ctl_s, "pktap0"); if_destroy457(ctl_s, "feth0"); if_destroy457(ctl_s, "feth1");
		xsys_close(ctl6); xsys_close(ctl_s); return 0xd7;
	}
	struct if_fake_req457 freq;
	struct ifdrv32_457 ifd;
	x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
	x_strcopy(ifd.ifd_name, "feth0", 16u);
	ifd.ifd_cmd = 1u /* IF_FAKE_S_CMD_SET_PEER */;
	ifd.ifd_len = sizeof(freq);
	ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) != 0 ||
	    if_set_up457(ctl_s, "feth0") != 0 || if_set_up457(ctl_s, "feth1") != 0 ||
	    if_attach_lla6_457(ctl6, "feth0", 1u) != 0 || if_attach_lla6_457(ctl6, "feth1", 2u) != 0) {
		if_destroy457(ctl_s, "pktap0"); if_destroy457(ctl_s, "feth0"); if_destroy457(ctl_s, "feth1");
		xsys_close(ctl6); xsys_close(ctl_s); return 0xd7;
	}
	uint32_t feth0_idx = lookup_ifindex457("feth0");
	uint32_t feth1_idx = lookup_ifindex457("feth1");
	struct pktap_filter457 flt[8];
	x_zero(flt, sizeof(flt));
	flt[0].filter_op = 1u /* PKTAP_FILTER_OP_PASS */;
	flt[0].filter_param = 2u /* PKTAP_FILTER_PARAM_IF_NAME */;
	x_strcopy(flt[0].filter_ifname, "feth0", 24u);
	x_zero(&ifd, sizeof(ifd));
	x_strcopy(ifd.ifd_name, "pktap0", 16u);
	ifd.ifd_cmd = 3u /* PKTP_CMD_FILTER_SET */;
	ifd.ifd_len = sizeof(flt);
	ifd.ifd_data = (uint32_t)flt;
	bpf_fd = (feth0_idx != 0u && feth1_idx != 0u && xsys_ioctl442(ctl_s, 0x801c697bu, &ifd) == 0)
	    ? xsys_open("/dev/bpf0", 2u, 0u) : -1;
	if (bpf_fd < 0) {
		if_destroy457(ctl_s, "pktap0"); if_destroy457(ctl_s, "feth0"); if_destroy457(ctl_s, "feth1");
		xsys_close(ctl6); xsys_close(ctl_s); return 0xd7;
	}
	(void)xsys_fcntl442(bpf_fd, 4, 4u);
	req_blen = 32768u; bpf_dlt = 0u;
	x_zero(&tap_ifr, sizeof(tap_ifr));
	x_strcopy(tap_ifr.ifr_name, "pktap0", 16u);
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &tap_ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 || bpf_dlt != 149u ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0) {
		xsys_close(bpf_fd); if_destroy457(ctl_s, "pktap0"); if_destroy457(ctl_s, "feth0"); if_destroy457(ctl_s, "feth1");
		xsys_close(ctl6); xsys_close(ctl_s); return 0xd7;
	}

	int mc_rx = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int mc_tx = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	(void)xsys_fcntl442(mc_rx, 4, 4u);
	(void)xsys_setsockopt443(mc_rx, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
	(void)xsys_setsockopt443(mc_rx, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);
	(void)xsys_setsockopt443(mc_rx, 0xffff, 0x1002 /* SO_RCVBUF */, &sock_buf64k, 4u);
	(void)xsys_setsockopt443(mc_tx, 0xffff, 0x1001 /* SO_SNDBUF */, &sock_buf64k, 4u);

	struct sockaddr_in6_457 mc_bind, mc_dst;
	x_zero(&mc_bind, sizeof(mc_bind));
	mc_bind.sin6_len = 28u; mc_bind.sin6_family = 30u; mc_bind.sin6_port = bswap16_457(14572u);
	struct { uint8_t ipv6mr_multiaddr[16]; uint32_t ipv6mr_interface; } mreq6;
	x_zero(&mreq6, sizeof(mreq6));
	mreq6.ipv6mr_multiaddr[0] = 0xffu; mreq6.ipv6mr_multiaddr[1] = 0x02u;
	mreq6.ipv6mr_multiaddr[14] = 0x04u; mreq6.ipv6mr_multiaddr[15] = 0x57u;
	mreq6.ipv6mr_interface = feth1_idx;
	uint32_t mloop0 = 0u;
	int mhops1 = 1;
	x_zero(&mc_dst, sizeof(mc_dst));
	mc_dst.sin6_len = 28u; mc_dst.sin6_family = 30u; mc_dst.sin6_port = bswap16_457(14572u);
	memcpy(mc_dst.sin6_addr, mreq6.ipv6mr_multiaddr, 16u);
	mc_dst.sin6_scope_id = feth0_idx;

	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	x_zero(g_frag_rx, sizeof(g_frag_rx));
	int tx_ok = (mc_rx >= 0 && mc_tx >= 0 &&
	    xsys_bind442(mc_rx, &mc_bind, 28u) == 0 &&
	    xsys_setsockopt443(mc_rx, 41, 12 /* IPV6_JOIN_GROUP */, &mreq6, 20u) == 0 &&
	    xsys_setsockopt443(mc_tx, 41, 9 /* IPV6_MULTICAST_IF */, &feth0_idx, 4u) == 0 &&
	    xsys_setsockopt443(mc_tx, 41, 10 /* IPV6_MULTICAST_HOPS */, &mhops1, 4u) == 0 &&
	    xsys_setsockopt443(mc_tx, 41, 11 /* IPV6_MULTICAST_LOOP */, &mloop0, 4u) == 0 &&
	    xsys_setsockopt443(mc_tx, 41, 42 /* IPV6_USE_MIN_MTU */, &minmtu_all, 4u) == 0 &&
	    xsys_sendto442(mc_tx, g_frag_tx, 4096u, 0, &mc_dst, 28u) == 4096);

	int rx4k = -35;
	for (int t = 0; tx_ok && t < 800; t++) {
		rx4k = xsys_recvfrom442(mc_rx, g_frag_rx, 4096u, 0, 0, 0);
		if (rx4k >= 0) break;
		xsys_swtch_pri();
	}

	uint32_t frag44_cnt = 0u, seen_more = 0u, seen_last = 0u, frag_ident = 0u, seen_eth_proc = 0u;
	for (int rd_try = 0; tx_ok && rd_try < 4; rd_try++) {
		int bn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
		if (bn <= 0) break;
		uint32_t boff = 0u;
		while (boff + 18u <= (uint32_t)bn) {
			uint32_t caplen = get_u32_le457(g_bpf_buf + boff + 8u);
			uint32_t hdrlen = get_u16_le457(g_bpf_buf + boff + 16u);
			if (hdrlen < 18u || boff + hdrlen + caplen > (uint32_t)bn) break;
			const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
			/* pktap_header (156 B, pth_dlt=1=DLT_EN10MB) + 14 B Ethernet (0x86dd) + 40 B ip6_hdr + 8 B ip6_frag */
			if (caplen >= 218u && get_u32_le457(pkt) == 156u && get_u32_le457(pkt + 4u) == 1u &&
			    pkt[168u] == 0x86u && pkt[169u] == 0xddu) {
				const uint8_t *ip6 = pkt + 170u;
				if ((ip6[0] >> 4) == 6u && ip6[6] == 44u /* IPPROTO_FRAGMENT */) {
					if ((int32_t)get_u32_le457(pkt + 52u) == self_pid &&
					    x_memeq(pkt + 56u, "raw6_port457", 12u)) {
						seen_eth_proc = 1u;
					}
					const uint8_t *fh = ip6 + 40u;
					uint8_t inner_nxt = fh[0u];
					uint16_t offlg = (uint16_t)(((uint16_t)fh[2u] << 8) | (uint16_t)fh[3u]);
					uint32_t id32 = get_u32_le457(fh + 4u);
					if (inner_nxt == 17u && id32 != 0u) {
						if (frag_ident == 0u) frag_ident = id32;
						if (id32 == frag_ident) {
							frag44_cnt++;
							if ((offlg & 1u) != 0u) seen_more++;
							else if ((offlg & 0xfff8u) != 0u) seen_last++;
						}
					}
				}
			}
			uint32_t adv = (hdrlen + caplen + 3u) & ~3u;
			if (adv == 0u) break;
			boff += adv;
		}
	}

	if (mc_rx >= 0) xsys_close(mc_rx);
	if (mc_tx >= 0) xsys_close(mc_tx);
	xsys_close(bpf_fd);
	if_destroy457(ctl_s, "pktap0");
	if_destroy457(ctl_s, "feth0");
	if_destroy457(ctl_s, "feth1");
	xsys_close(ctl6);
	xsys_close(ctl_s);

	if (!tx_ok || rx4k != 4096 || !x_memeq(g_frag_rx, g_frag_tx, 4096u) ||
	    seen_eth_proc == 0u || frag44_cnt < 4u || seen_more < 3u || seen_last < 1u || frag_ident == 0u) {
		return 0xd7;
	}

	/* === 2. Darwin Open File Description (OFD) Byte-Range Locks (90/92) & F_NOCACHE (48) / F_NODIRECT (62) === */
	(void)xsys_unlink453("/tmp/ofd_lock457.dat");
	int ofd_a = xsys_open("/tmp/ofd_lock457.dat", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (ofd_a < 0 || xsys_write(ofd_a, g_frag_tx, 128u) != 128) return 0xd8;
	int ofd_b = xsys_open("/tmp/ofd_lock457.dat", 2u /* O_RDWR */, 0u);
	int ofd_a_dup = xsys_fcntl442(ofd_a, 67 /* F_DUPFD_CLOEXEC */, 20u);
	if (ofd_b < 0 || ofd_a_dup < 20) return 0xd8;

	if (xsys_fcntl442(ofd_a, 48 /* F_NOCACHE */, 1u) != 0 ||
	    xsys_fcntl442(ofd_a, 62 /* F_NODIRECT */, 1u) != 0 ||
	    xsys_fcntl442(ofd_a, 62 /* F_NODIRECT */, 0u) != 0 ||
	    xsys_fcntl442(ofd_a, 48 /* F_NOCACHE */, 0u) != 0) {
		return 0xd8;
	}

	struct flock457 fl;
	x_zero(&fl, sizeof(fl));
	fl.l_start = 0ll; fl.l_len = 64ll; fl.l_type = 3 /* F_WRLCK */; fl.l_whence = 0 /* SEEK_SET */;
	if (xsys_fcntl442(ofd_a, 90 /* F_OFD_SETLK */, (uint32_t)&fl) != 0) return 0xd9;

	/* Close dup FD in same PID: OFD lock MUST survive (unlike legacy POSIX F_SETLK) */
	xsys_close(ofd_a_dup);

	struct flock457 fl_ov;
	x_zero(&fl_ov, sizeof(fl_ov));
	fl_ov.l_start = 32ll; fl_ov.l_len = 64ll; fl_ov.l_type = 3 /* F_WRLCK */; fl_ov.l_whence = 0;
	if (xsys_fcntl442(ofd_b, 90 /* F_OFD_SETLK */, (uint32_t)&fl_ov) != -35 /* -EAGAIN */) return 0xd9;

	x_zero(&fl_ov, sizeof(fl_ov));
	fl_ov.l_start = 32ll; fl_ov.l_len = 64ll; fl_ov.l_type = 3 /* F_WRLCK */; fl_ov.l_whence = 0;
	if (xsys_fcntl442(ofd_b, 92 /* F_OFD_GETLK */, (uint32_t)&fl_ov) != 0 ||
	    fl_ov.l_type != 3 || fl_ov.l_start != 0ll || fl_ov.l_len != 64ll) {
		return 0xd9;
	}

	/* Non-overlapping [64..128) on ofd_b succeeds concurrently */
	struct flock457 fl_hi;
	x_zero(&fl_hi, sizeof(fl_hi));
	fl_hi.l_start = 64ll; fl_hi.l_len = 64ll; fl_hi.l_type = 3 /* F_WRLCK */; fl_hi.l_whence = 0;
	if (xsys_fcntl442(ofd_b, 90 /* F_OFD_SETLK */, (uint32_t)&fl_hi) != 0) return 0xda;

	/* Unlock [0..64) on ofd_a -> overlapping [32..96) on ofd_b now succeeds */
	fl.l_type = 2 /* F_UNLCK */;
	if (xsys_fcntl442(ofd_a, 90 /* F_OFD_SETLK */, (uint32_t)&fl) != 0) return 0xda;
	x_zero(&fl_ov, sizeof(fl_ov));
	fl_ov.l_start = 32ll; fl_ov.l_len = 64ll; fl_ov.l_type = 3; fl_ov.l_whence = 0;
	if (xsys_fcntl442(ofd_b, 90 /* F_OFD_SETLK */, (uint32_t)&fl_ov) != 0) return 0xda;

	xsys_close(ofd_a);
	xsys_close(ofd_b);
	(void)xsys_unlink453("/tmp/ofd_lock457.dat");

	/* === 3. SYS_proc_info: DIRTYCONTROL (8), THREADNAME (5/2), TASKALLINFO (2), THREADS (6/5), REGIONINFO (7) === */
	if (xsys_proc_info(8 /* DIRTYCONTROL */, self_pid, 1u /* TRACK */, 0xbu /* TRACK|ALLOW_IDLE_EXIT|LAUNCH_IN_PROGRESS */, 0u, 0, 0) != 0) return 0xdb;
	int dst0 = xsys_proc_info(8, self_pid, 3u /* GET */, 0u, 0u, 0, 0);
	if (dst0 < 0 || ((uint32_t)dst0 & 0xfu) != 0xbu) return 0xdb;
	if (xsys_proc_info(8, self_pid, 2u /* SET */, 1u, 0u, 0, 0) != 0) return 0xdb;
	int dst1 = xsys_proc_info(8, self_pid, 3u /* GET */, 0u, 0u, 0, 0);
	if (dst1 < 0 || ((uint32_t)dst1 & 0xfu) != 0xfu /* PROC_DIRTY_IS_DIRTY */) return 0xdb;
	if (xsys_proc_info(8, self_pid, 2u /* SET */, 0u, 0u, 0, 0) != 0) return 0xdb;
	int dst2 = xsys_proc_info(8, self_pid, 3u /* GET */, 0u, 0u, 0, 0);
	if (dst2 < 0 || ((uint32_t)dst2 & 0xfu) != 0xbu) return 0xdb;
	if (xsys_proc_info(8, self_pid, 4u /* CLEAR */, 0x8u /* PROC_DIRTY_LAUNCH_IN_PROGRESS */, 0u, 0, 0) != 0) return 0xdb;
	int dst3 = xsys_proc_info(8, self_pid, 3u /* GET */, 0u, 0u, 0, 0);
	if (dst3 < 0 || ((uint32_t)dst3 & 0xfu) != 0x3u) return 0xdb;

	if (xsys_proc_setthreadname("raw6_main457") != 0) return 0xdc;

	x_zero(g_pi_buf, sizeof(g_pi_buf));
	if (xsys_proc_info(2 /* PIDINFO */, self_pid, 2u /* PROC_PIDTASKALLINFO */, 0u, 0u, g_pi_buf, 232) != 232) return 0xdc;
	uint32_t pbi_pid = *(uint32_t *)(g_pi_buf + 12u);
	uint64_t pti_vsz = *(uint64_t *)(g_pi_buf + 136u);
	uint64_t pti_rsz = *(uint64_t *)(g_pi_buf + 144u);
	int32_t pti_thnum = *(int32_t *)(g_pi_buf + 220u);
	if (pbi_pid != (uint32_t)self_pid || !x_memeq(g_pi_buf + 48u, "raw6_port457", 12u) ||
	    pti_vsz == 0ull || pti_rsz == 0ull || pti_thnum < 1) {
		return 0xdc;
	}

	uint64_t th_list[16];
	x_zero(th_list, sizeof(th_list));
	int th_bytes = xsys_proc_info(2, self_pid, 6u /* PROC_PIDLISTTHREADS */, 0u, 0u, th_list, (int32_t)sizeof(th_list));
	if (th_bytes < 8 || (th_bytes & 7) != 0) return 0xdd;
	uint32_t th_cnt = (uint32_t)th_bytes / 8u, matched_tname = 0u;
	for (uint32_t i = 0u; i < th_cnt; i++) {
		x_zero(g_pi_buf, 128u);
		if (xsys_proc_info(2, self_pid, 5u /* PROC_PIDTHREADINFO */,
		    (uint32_t)th_list[i], (uint32_t)(th_list[i] >> 32), g_pi_buf, 112) == 112) {
			if (x_memeq(g_pi_buf + 48u, "raw6_main457", 12u)) matched_tname = 1u;
		}
	}
	if (matched_tname == 0u) return 0xdd;

	x_zero(g_pi_buf, 128u);
	if (xsys_proc_info(2, self_pid, 7u /* PROC_PIDREGIONINFO */, (uint32_t)&g_ctor457, 0u, g_pi_buf, 96) != 96) return 0xdd;
	uint32_t pri_prot = *(uint32_t *)(g_pi_buf + 0u);
	uint64_t pri_size = *(uint64_t *)(g_pi_buf + 88u);
	if (pri_prot == 0u || pri_size < 4096ull) return 0xdd;

	/* === 4. Mach Port Space, Context, QLimit, Dual-Seqno mach_port_peek & MACH_NOTIFY_DEAD_NAME (72) === */
	#pragma pack(push, 4)
	struct { struct mig_hdr457 h; } sp_q;
	struct { struct mig_hdr457 h; uint32_t ndr[2]; int32_t rc; uint32_t info[6]; uint8_t tr[32]; } sp_p;
	struct { struct mig_hdr457 h; uint32_t ndr[2]; uint32_t arg1, arg2, arg3, arg4; } mp_q;
	struct { struct mig_hdr457 h; uint32_t ndr[2]; int32_t rc; uint32_t v1, v2, v3, v4; uint8_t tr[100]; } mp_p;
	struct {
		struct mig_hdr457 h;
		uint32_t body_cnt;
		uint32_t p_name, p_pad1;
		uint16_t p_pad2;
		uint8_t p_disp, p_type;
		uint32_t ndr[2];
		uint32_t name, msgid, sync;
	} cpx_q;
	struct {
		struct mig_hdr457 h;
		uint32_t body_cnt;
		uint32_t p_name, p_pad1;
		uint16_t p_pad2;
		uint8_t p_disp, p_type;
		uint8_t tr[32];
	} cpx_p;
	#pragma pack(pop)

	/* 4A: mach_port_space_basic_info (MIG 3235 -> 3335) */
	x_zero(&sp_q, sizeof(sp_q)); x_zero(&sp_p, sizeof(sp_p));
	sp_q.h.bits = 19u | (21u << 8); sp_q.h.size = 24u; sp_q.h.remote = tk; sp_q.h.local = rp; sp_q.h.id = 3235;
	if (mig_rpc457(&sp_q, 24u, &sp_p, sizeof(sp_p), rp, 3335) != 0 || sp_p.rc != 0 ||
	    sp_p.info[1] < sp_p.info[3] || sp_p.info[3] < 3u) {
		return 0xde;
	}
	uint32_t ipc_table_inuse = sp_p.info[3];

	/* 4B: Allocate tgt_port & not_port (MIG 3204) + insert send right on tgt_port (MIG 3214) */
	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 36u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3204;
	mp_q.ndr[1] = 1u; mp_q.arg1 = 1u; /* MACH_PORT_RIGHT_RECEIVE */
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3304) != 0 || mp_p.rc != 0 || mp_p.v1 == 0u) return 0xde;
	uint32_t tgt_port = mp_p.v1;

	x_zero(&mp_p, sizeof(mp_p));
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3304) != 0 || mp_p.rc != 0 || mp_p.v1 == 0u) return 0xde;
	uint32_t not_port = mp_p.v1;

	x_zero(&cpx_q, sizeof(cpx_q)); x_zero(&mp_p, sizeof(mp_p));
	cpx_q.h.bits = 0x80000000u | 19u | (21u << 8); cpx_q.h.size = 52u;
	cpx_q.h.remote = tk; cpx_q.h.local = rp; cpx_q.h.id = 3214; /* mach_port_insert_right */
	cpx_q.body_cnt = 1u; cpx_q.p_name = tgt_port; cpx_q.p_disp = 20u /* MAKE_SEND */; cpx_q.p_type = 0u;
	cpx_q.ndr[1] = 1u; cpx_q.name = tgt_port;
	if (mig_rpc457(&cpx_q, 52u, &mp_p, sizeof(mp_p), rp, 3314) != 0 || mp_p.rc != 0) return 0xde;

	/* Verify SEND_RECEIVE (0x00030000) via mach_port_type (MIG 3201) */
	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 36u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3201;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port;
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3301) != 0 || mp_p.rc != 0 ||
	    (mp_p.v1 & 0x00030000u) != 0x00030000u) {
		return 0xde;
	}

	/* 4C: Set/Get context (MIG 3229/3228) & Set/Get qlimit=11 (MIG 3218/3217) */
	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 40u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3229;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port; mp_q.arg2 = 0x4570c0deu;
	if (mig_rpc457(&mp_q, 40u, &mp_p, sizeof(mp_p), rp, 3329) != 0 || mp_p.rc != 0) return 0xdf;

	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 36u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3228;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port;
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3328) != 0 || mp_p.rc != 0 || mp_p.v1 != 0x4570c0deu) return 0xdf;

	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 48u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3218;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port; mp_q.arg2 = 1u /* MACH_PORT_LIMITS_INFO */; mp_q.arg3 = 1u; mp_q.arg4 = 11u;
	if (mig_rpc457(&mp_q, 48u, &mp_p, sizeof(mp_p), rp, 3318) != 0 || mp_p.rc != 0) return 0xdf;

	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 44u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3217;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port; mp_q.arg2 = 1u; mp_q.arg3 = 1u;
	if (mig_rpc457(&mp_q, 44u, &mp_p, sizeof(mp_p), rp, 3317) != 0 || mp_p.rc != 0 || mp_p.v1 != 1u || mp_p.v2 != 11u) return 0xdf;

	/* 4D: Non-destructive dual-seqno mach_port_peek (MIG 3209) */
	struct { struct mig_hdr457 h; uint32_t w0, w1; uint8_t tr[32]; } tmsg1, tmsg2, trx;
	x_zero(&tmsg1, sizeof(tmsg1)); x_zero(&tmsg2, sizeof(tmsg2));
	tmsg1.h.bits = 19u; tmsg1.h.size = 32u; tmsg1.h.remote = tgt_port; tmsg1.h.id = 0x457a; tmsg1.w0 = 0x11223344u; tmsg1.w1 = 0x55667788u;
	tmsg2.h.bits = 19u; tmsg2.h.size = 28u; tmsg2.h.remote = tgt_port; tmsg2.h.id = 0x457b; tmsg2.w0 = 0x99aabbccu;
	if (xsys_mach_msg(&tmsg1, 1u, 32u, 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&tmsg2, 1u, 28u, 0u, 0u, 0u) != 0) {
		return 0xdf;
	}

	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 48u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3209;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port; mp_q.arg2 = 0u /* TRAILER_FORMAT_0 */; mp_q.arg3 = 0u /* first seqno */; mp_q.arg4 = 68u;
	if (mig_rpc457(&mp_q, 48u, &mp_p, sizeof(mp_p), rp, 3309) != 0 || mp_p.rc != 0 ||
	    mp_p.v2 != 32u || mp_p.v3 != 0x457au) {
		return 0xdf;
	}
	uint32_t seq0 = mp_p.v1;

	mp_q.arg3 = seq0 + 1u;
	x_zero(&mp_p, sizeof(mp_p));
	if (mig_rpc457(&mp_q, 48u, &mp_p, sizeof(mp_p), rp, 3309) != 0 || mp_p.rc != 0 ||
	    mp_p.v2 != 28u || mp_p.v3 != 0x457bu) {
		return 0xdf;
	}

	x_zero(&trx, sizeof(trx));
	if (xsys_mach_msg(&trx, 0x102u, 0u, sizeof(trx), tgt_port, 1000u) != 0 || trx.h.id != 0x457a) return 0xdf;
	x_zero(&trx, sizeof(trx));
	if (xsys_mach_msg(&trx, 0x102u, 0u, sizeof(trx), tgt_port, 1000u) != 0 || trx.h.id != 0x457b) return 0xdf;

	/* 4E: Register MACH_NOTIFY_DEAD_NAME (72) via MIG 3213, inspect table via MIG 3224, drop RECEIVE via MIG 3208 */
	x_zero(&cpx_q, sizeof(cpx_q)); x_zero(&cpx_p, sizeof(cpx_p));
	cpx_q.h.bits = 0x80000000u | 19u | (21u << 8); cpx_q.h.size = 60u;
	cpx_q.h.remote = tk; cpx_q.h.local = rp; cpx_q.h.id = 3213;
	cpx_q.body_cnt = 1u; cpx_q.p_name = not_port; cpx_q.p_disp = 21u /* MAKE_SEND_ONCE */; cpx_q.p_type = 0u;
	cpx_q.ndr[1] = 1u; cpx_q.name = tgt_port; cpx_q.msgid = 72u /* MACH_NOTIFY_DEAD_NAME */; cpx_q.sync = 1u;
	if (mig_rpc457(&cpx_q, 60u, &cpx_p, sizeof(cpx_p), rp, 3313) != 0 || (cpx_p.h.bits & 0x80000000u) == 0u) return 0xe0;

	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 36u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3224;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port;
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3324) != 0 || mp_p.rc != 0 ||
	    mp_p.v1 < 1u || mp_p.v2 < 1u) {
		return 0xe0;
	}
	uint32_t dnr_total = mp_p.v1;

	/* Drop RECEIVE right (right=1, delta=-1) via MIG 3208 -> triggers MACH_NOTIFY_DEAD_NAME (72) on not_port */
	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 44u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3208;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port; mp_q.arg2 = 1u /* RECEIVE */; mp_q.arg3 = (uint32_t)(-1);
	if (mig_rpc457(&mp_q, 44u, &mp_p, sizeof(mp_p), rp, 3308) != 0 || mp_p.rc != 0) return 0xe0;

	struct { struct mig_hdr457 h; uint32_t ndr[2]; uint32_t dead_name; uint8_t tr[32]; } dn_rx;
	x_zero(&dn_rx, sizeof(dn_rx));
	if (xsys_mach_msg(&dn_rx, 0x102u, 0u, sizeof(dn_rx), not_port, 2000u) != 0 ||
	    dn_rx.h.id != 72 || dn_rx.dead_name != tgt_port) {
		return 0xe0;
	}

	/* Confirm tgt_port transitioned to MACH_PORT_TYPE_DEAD_NAME (0x00100000), then destroy both via MIG 3205 */
	x_zero(&mp_q, sizeof(mp_q)); x_zero(&mp_p, sizeof(mp_p));
	mp_q.h.bits = 19u | (21u << 8); mp_q.h.size = 36u; mp_q.h.remote = tk; mp_q.h.local = rp; mp_q.h.id = 3201;
	mp_q.ndr[1] = 1u; mp_q.arg1 = tgt_port;
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3301) != 0 || mp_p.rc != 0 ||
	    (mp_p.v1 & 0x00100000u) == 0u) {
		return 0xe0;
	}

	mp_q.h.id = 3205; /* mach_port_destroy */
	mp_q.arg1 = tgt_port;
	x_zero(&mp_p, sizeof(mp_p));
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3305) != 0 || mp_p.rc != 0) return 0xe0;
	mp_q.arg1 = not_port;
	x_zero(&mp_p, sizeof(mp_p));
	if (mig_rpc457(&mp_q, 36u, &mp_p, sizeof(mp_p), rp, 3305) != 0 || mp_p.rc != 0) return 0xe0;

	/* === 5. Pipe-Synchronized kqueue EVFILT_PROC (-5) NOTE_EXIT|NOTE_EXITSTATUS (child exit 0x4e) === */
	int sync_p[2] = { -1, -1 };
	if (xsys_pipe450(sync_p) != 0) return 0xe1;
	int32_t is_child = 0;
	int cpid = xsys_fork_pair453(&is_child);
	if (cpid < 0) return 0xe1;
	if (is_child != 0) {
		xsys_close(sync_p[1]);
		uint8_t go = 0u;
		(void)xsys_read(sync_p[0], &go, 1u);
		xsys_close(sync_p[0]);
		xsys_exit453(0x4e);
	}
	xsys_close(sync_p[0]);
	int kq = xsys_kqueue();
	if (kq < 0) { xsys_close(sync_p[1]); return 0xe1; }
	struct kevent64_457 kev_in, kev_out;
	x_zero(&kev_in, sizeof(kev_in)); x_zero(&kev_out, sizeof(kev_out));
	kev_in.ident = (uint64_t)(uint32_t)cpid;
	kev_in.filter = -5; /* EVFILT_PROC */
	kev_in.flags = 0x0015u; /* EV_ADD | EV_ENABLE | EV_ONESHOT */
	kev_in.fflags = 0x84000000u; /* NOTE_EXIT | NOTE_EXITSTATUS */
	if (xsys_kevent64(kq, &kev_in, 1, 0, 0, 1u /* KEVENT_FLAG_IMMEDIATE */, 0) != 0) {
		xsys_close(kq); xsys_close(sync_p[1]); return 0xe1;
	}
	uint8_t go_ch = 0x47u;
	(void)xsys_write(sync_p[1], &go_ch, 1u);
	xsys_close(sync_p[1]);

	struct timespec32_457 kto = { 3, 0 };
	int kn = xsys_kevent64(kq, 0, 0, &kev_out, 1, 0u, &kto);
	int wst = 0;
	(void)xsys_wait4_453(cpid, &wst, 0);
	xsys_close(kq);
	if (kn != 1 || kev_out.ident != (uint64_t)(uint32_t)cpid ||
	    (kev_out.fflags & 0x80000000u) == 0u ||
	    (((uint32_t)kev_out.data >> 8) & 0xffu) != 0x4eu ||
	    (((uint32_t)wst >> 8) & 0xffu) != 0x4eu) {
		return 0xe2;
	}

	/* === 6. 4-Core GCD Workqueue + dlopen/dlclose + ST7789 Ice-Cyan Band 132..154 (0x07ff) + XPC1 "RP457" === */
	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0xe3;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0xe3;
	g_plug_fn = pfn;
	g_plug_xor = 0u;
	g_done_mask = 0u;

	if (xsys_dispatch_wq_init() != 0) return 0xe3;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker457, s, 1u) != 0) return 0xe3;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xe3;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xe3;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(132u, 154u, 0x07ffu, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xe5;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4570beefu, 0u, &gport) != 0 || gport == 0u) return 0xe5;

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
	reg_msg.id = 0x4571;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe6;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe6;
	if (req_msg.id != 0x4572 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe6;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 9u || !x_memeq(op_ptr, "raw6_port", 9u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe6;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe7;
	/* Note: keys sorted lexicographically for bplist dict */
	struct xcf_kv457 rep_kvs[5] = {
		{ "dnr_total", 1u, (uint64_t)dnr_total,       0,       0u },
		{ "frag_cnt",  1u, (uint64_t)frag44_cnt,      0,       0u },
		{ "ipc_inuse", 1u, (uint64_t)ipc_table_inuse, 0,       0u },
		{ "status",    2u, 0ull,                      "RP457", 5u },
		{ "wq_xor",    1u, (uint64_t)g_plug_xor,      0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe7;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4573;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = rep_va;
	rep_msg.ool_size = 4096u;
	rep_msg.dealloc = 1u;
	rep_msg.copy = 1u;
	rep_msg.type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)rep_bplen;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe7;

	x_zero(&ack_msg, sizeof(ack_msg));
	if (xsys_mach_msg(&ack_msg, 0x102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 || ack_msg.id != 0x4574) return 0xe7;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4570beefu, 0u) != 0) return 0xe7;
	xsys_mach_port_dealloc(tk, bs_port);
	xsys_mach_port_dealloc(tk, rp);
	return 0x86;
}
