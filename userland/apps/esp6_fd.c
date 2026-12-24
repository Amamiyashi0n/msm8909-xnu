/*
 * Milestone #456: userland/apps/esp6_fd.c (/tmp/esp6_fd456, armv7k MH_PIE, 0 blx, exit 0x85)
 * 1. IPv6 Dual-Stack IPsec ESP6 (256-Bit FIPS-197 AES-256-CBC + HMAC-SHA1-96) & AH6 (RFC 4302 HMAC-SHA1-96)
 *    over [::1] (IPV6_IPSEC_POLICY=28) + IKEv2 Two-Phase Larval-to-Mature SA State Machine
 *    (PF_KEY v2 SADB_GETSPI=1 -> SADB_GET=5 LARVAL -> SADB_UPDATE=2 MATURE -> SADB_FLUSH=9)
 *    + iptap0 (DLT_PKTAP=149) IPv6 QoS Service-Class (SO_TRAFFIC_CLASS=SO_TC_VO=800, IPV6_TCLASS=0xb8) Capture
 * 2. Darwin BSD Deep File-Descriptor, Fileport & Resource Introspection via SYS_proc_info (336)
 *    (PROC_PIDLISTFDS, PROC_PIDFDVNODEPATHINFO, PROC_PIDFDSOCKETINFO, PROC_PIDFDPIPEINFO,
 *     PROC_PIDFDKQUEUEINFO, PROC_PIDFILEPORTVNODEPATHINFO & PROC_INFO_CALL_PIDRUSAGE RUSAGE_INFO_V2)
 * 3. Mach Task Multi-Flavor Telemetry (task_info MIG 3405->3505: MACH_TASK_BASIC_INFO=20,
 *    TASK_EVENTS_INFO=2, TASK_ABSOLUTETIME_INFO=1, TASK_KERNELMEMORY_INFO=7) &
 *    Zero-Copy 16 KB Virtual CoW Cloning (mach_vm_behavior_set MIG 4810->4910 + mach_vm_copy MIG 4807->4907)
 * 4. Darwin kqueue Socket Low-Water Mark (EVFILT_READ + NOTE_LOWAT & SO_RCVLOWAT) + Atomic F_DUPFD_CLOEXEC (67)
 * 5. 4-Core GCD Workqueue + dlclose + ST7789 Electric-Violet Band 300..318 (0x901f) + XPC1 CoW OOL bplist00
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv456 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};

struct sockaddr_in6_456 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct ifreq32_456 {
	char ifr_name[16];
	uint8_t ifr_ifru[16];
};

struct proc_fdinfo456 {
	int32_t proc_fd;
	uint32_t proc_fdtype;
};

struct kevent64_456 {
	uint64_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t data;
	uint64_t udata;
	uint64_t ext[2];
};

struct timespec32_456 {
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
extern int xsys_fileport_makeport(int fd, uint32_t *out_port);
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
extern int xsys_pipe450(int fds[2]);
extern int xsys_socketpair452(int dom, int type, int proto, int sv[2]);
extern int xsys_unlink453(const char *path);
extern int xsys_getentropy454(void *buf, uint32_t sz);

static volatile uint32_t g_ctor456 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_bpf_buf[4096];
static uint8_t g_pfk_rx[1024];
static uint8_t g_fdinfo_buf[1536];
static struct proc_fdinfo456 g_fdlist[64];

__attribute__((constructor))
static void esp6fd456_ctor(void) {
	g_ctor456 = xsys_step_order(2u);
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

static void x_memcpy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	x_zero(dst, cap);
	for (uint32_t i = 0u; i + 1u < cap && src[i] != 0; i++) dst[i] = src[i];
}

static inline uint16_t bswap16_456(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint32_t bswap32_456(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static inline void put_u16(uint8_t *b, uint32_t off, uint16_t v) { x_memcpy(b + off, &v, 2u); }
static inline void put_u32(uint8_t *b, uint32_t off, uint32_t v) { x_memcpy(b + off, &v, 4u); }
static inline uint16_t get_u16(const uint8_t *b, uint32_t off) { uint16_t v; x_memcpy(&v, b + off, 2u); return v; }
static inline uint32_t get_u32(const uint8_t *b, uint32_t off) { uint32_t v; x_memcpy(&v, b + off, 4u); return v; }
static inline uint64_t get_u64(const uint8_t *b, uint32_t off) { uint64_t v; x_memcpy(&v, b + off, 8u); return v; }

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

static void wq_esp6_fd_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4560u + slot, 0xd456u ^ (slot << 4));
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

static void put_sadb_addr6_lo(uint8_t *b, uint32_t off, uint16_t exttype) {
	x_zero(b + off, 40u);
	put_u16(b, off + 0u, 5u);       /* 40 B = 5 x 8 B units */
	put_u16(b, off + 2u, exttype);  /* SADB_EXT_ADDRESS_SRC(5) / DST(6) */
	b[off + 4u] = 255u;             /* IPSEC_ULPROTO_ANY */
	b[off + 5u] = 128u;             /* /128 prefixlen */
	b[off + 8u] = 28u;              /* sizeof(sockaddr_in6) */
	b[off + 9u] = 30u;              /* AF_INET6 */
	b[off + 8u + 8u + 15u] = 1u;    /* ::1 */
}

static void init_sin6_lo(struct sockaddr_in6_456 *s6, uint16_t port_host) {
	x_zero(s6, sizeof(*s6));
	s6->sin6_len = 28u;
	s6->sin6_family = 30u; /* AF_INET6 */
	s6->sin6_port = bswap16_456(port_host);
	s6->sin6_addr[15] = 1u; /* ::1 */
}

static int pfk_read_type456(int pfk_s, uint8_t want_type, uint32_t want_seq, int match_seq, uint8_t *dst, uint32_t cap) {
	for (uint32_t att = 0u; att < 128u; att++) {
		x_zero(dst, cap);
		int rn = xsys_read(pfk_s, dst, cap);
		if (rn >= 16 && dst[0] == 2u && dst[1] == want_type) {
			if (!match_seq || get_u32(dst, 8u) == want_seq) return rn;
		}
		xsys_swtch_pri();
	}
	return -1;
}

static void pfk_drain456(int pfk_s) {
	while (xsys_read(pfk_s, g_pfk_rx, sizeof(g_pfk_rx)) > 0) {}
}

static int pfk_flush456(int pfk_s, uint8_t satype, uint32_t seq, uint32_t pid) {
	uint8_t msg[16];
	x_zero(msg, sizeof(msg));
	msg[0] = 2u; /* PF_KEY_V2 */
	msg[1] = 9u; /* SADB_FLUSH */
	msg[3] = satype;
	put_u16(msg, 4u, 2u);
	put_u32(msg, 8u, seq);
	put_u32(msg, 12u, pid);
	if (xsys_write(pfk_s, msg, 16u) != 16) return -1;
	int rn = pfk_read_type456(pfk_s, 9u, seq, 1, g_pfk_rx, sizeof(g_pfk_rx));
	pfk_drain456(pfk_s);
	return (rn >= 16 && g_pfk_rx[2] == 0u) ? 0 : -1;
}

static int pfk_get_sa6_state456(int pfk_s, uint8_t satype, uint32_t seq, uint32_t pid, uint32_t spi_nbo,
                                uint8_t *out_state, uint8_t *out_auth, uint8_t *out_enc) {
	uint8_t req[112];
	x_zero(req, sizeof(req));
	req[0] = 2u;
	req[1] = 5u; /* SADB_GET */
	req[3] = satype;
	put_u16(req, 4u, 14u); /* 112 B = 14 units */
	put_u32(req, 8u, seq);
	put_u32(req, 12u, pid);
	put_u16(req, 16u, 2u);
	put_u16(req, 18u, 1u); /* SADB_EXT_SA */
	put_u32(req, 20u, spi_nbo);
	put_sadb_addr6_lo(req, 32u, 5u);
	put_sadb_addr6_lo(req, 72u, 6u);
	if (xsys_write(pfk_s, req, 112u) != 112) return -1;
	int rn = pfk_read_type456(pfk_s, 5u, seq, 1, g_pfk_rx, sizeof(g_pfk_rx));
	if (rn < 32 || g_pfk_rx[2] != 0u) return -1;
	uint32_t off = 16u;
	while (off + 8u <= (uint32_t)rn) {
		uint32_t elen = (uint32_t)get_u16(g_pfk_rx, off) * 8u;
		uint16_t etype = get_u16(g_pfk_rx, off + 2u);
		if (elen < 8u || off + elen > (uint32_t)rn) break;
		if (etype == 1u && elen >= 16u && get_u32(g_pfk_rx, off + 4u) == spi_nbo) {
			*out_state = g_pfk_rx[off + 9u];
			*out_auth = g_pfk_rx[off + 10u];
			*out_enc = g_pfk_rx[off + 11u];
			return 0;
		}
		off += elen;
	}
	return -1;
}

static int if_create456(int s, const char *ifname) {
	struct ifreq32_456 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy456(int s, const char *ifname) {
	struct ifreq32_456 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

static int mig_task_info456(uint32_t tk, uint32_t rport, int32_t flavor, uint32_t want_cnt, uint32_t *out_words, uint32_t *out_cnt) {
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
		uint32_t data[90];
		uint8_t tr[64];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = sizeof(req);
	req.remote = tk;
	req.local = rport;
	req.id = 3405; /* task_info_from_user */
	req.ndr[4] = 1u;
	req.flavor = flavor;
	req.cnt = want_cnt;
	if (xsys_mach_msg(&req, 1u, sizeof(req), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 5000u) != 0 ||
	    rep.id != 3505 || rep.ret != 0 || rep.cnt < want_cnt || rep.cnt > 90u) {
		return -1;
	}
	for (uint32_t i = 0u; i < rep.cnt; i++) out_words[i] = rep.data[i];
	*out_cnt = rep.cnt;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor456 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--esp6fd-456")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_esp6_fd_worker, s, 1u) != 0) return 0xd3;
	}

	/* === 1. IPv6 Dual-Stack IPsec ESP6 (256-Bit AES-256-CBC + HMAC-SHA1-96) & AH6 (HMAC-SHA1-96)
	 *        + IKEv2 Two-Phase Larval-to-Mature SA (SADB_GETSPI=1 -> SADB_UPDATE=2 -> SADB_FLUSH=9)
	 *        + iptap0 (DLT_PKTAP=149) IPv6 Service-Class (SO_TC_VO=800, IPV6_TCLASS=0xb8) Capture === */
	int pfk_s = xsys_socket442(29 /* PF_KEY */, 3 /* SOCK_RAW */, 2 /* PF_KEY_V2 */);
	if (pfk_s < 0) return 0xd4;
	(void)xsys_fcntl442(pfk_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)pfk_flush456(pfk_s, 3u /* ESP */, 0x45600u, (uint32_t)self_pid);
	(void)pfk_flush456(pfk_s, 2u /* AH */,  0x45600u, (uint32_t)self_pid);

	uint8_t getspi_req[128];
	x_zero(getspi_req, sizeof(getspi_req));
	getspi_req[0] = 2u; /* PF_KEY_V2 */
	getspi_req[1] = 1u; /* SADB_GETSPI */
	getspi_req[3] = 3u; /* SADB_SATYPE_ESP */
	put_u16(getspi_req, 4u, 16u); /* 128 B = 16 units */
	put_u32(getspi_req, 8u, 0x45601u);
	put_u32(getspi_req, 12u, (uint32_t)self_pid);
	/* SADB_X_EXT_SA2 (+16, 16 B) */
	put_u16(getspi_req, 16u, 2u);
	put_u16(getspi_req, 18u, 19u);
	getspi_req[20] = 1u; /* IPSEC_MODE_TRANSPORT */
	/* SADB_EXT_ADDRESS_SRC/DST (+32, +72, 40 B each): [::1]/128 */
	put_sadb_addr6_lo(getspi_req, 32u, 5u);
	put_sadb_addr6_lo(getspi_req, 72u, 6u);
	/* SADB_EXT_SPIRANGE (+112, 16 B): host-order [0x4560..0x456f] */
	put_u16(getspi_req, 112u, 2u);
	put_u16(getspi_req, 114u, 16u); /* SADB_EXT_SPIRANGE */
	put_u32(getspi_req, 116u, 0x00004560u);
	put_u32(getspi_req, 120u, 0x0000456fu);

	uint32_t esp6_spi_nbo = 0u;
	if (xsys_write(pfk_s, getspi_req, 128u) == 128) {
		int grn = pfk_read_type456(pfk_s, 1u, 0x45601u, 1, g_pfk_rx, sizeof(g_pfk_rx));
		if (grn >= 32 && g_pfk_rx[2] == 0u) {
			uint32_t off = 16u;
			while (off + 8u <= (uint32_t)grn) {
				uint32_t elen = (uint32_t)get_u16(g_pfk_rx, off) * 8u;
				uint16_t etype = get_u16(g_pfk_rx, off + 2u);
				if (elen < 8u || off + elen > (uint32_t)grn) break;
				if (etype == 1u /* SADB_EXT_SA */ && elen >= 16u) {
					esp6_spi_nbo = get_u32(g_pfk_rx, off + 4u);
					break;
				}
				off += elen;
			}
		}
	}
	uint32_t esp6_spi_host = bswap32_456(esp6_spi_nbo);
	if (esp6_spi_host < 0x00004560u || esp6_spi_host > 0x0000456fu) {
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd4;
	}

	uint8_t sa_st = 99u, sa_au = 99u, sa_en = 99u;
	if (pfk_get_sa6_state456(pfk_s, 3u, 0x45602u, (uint32_t)self_pid, esp6_spi_nbo, &sa_st, &sa_au, &sa_en) != 0 ||
	    sa_st != 0u /* SADB_SASTATE_LARVAL */) {
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd5;
	}

	uint8_t key_mat[52]; /* 32 B AES-256 + 20 B HMAC-SHA1 */
	x_zero(key_mat, sizeof(key_mat));
	if (xsys_getentropy454(key_mat, sizeof(key_mat)) != 0) {
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd5;
	}
	key_mat[0] |= 0x5au;
	key_mat[32] |= 0xa5u;

	uint8_t upd_esp6[200];
	x_zero(upd_esp6, sizeof(upd_esp6));
	upd_esp6[0] = 2u; /* PF_KEY_V2 */
	upd_esp6[1] = 2u; /* SADB_UPDATE (matures LARVAL SA!) */
	upd_esp6[3] = 3u; /* SADB_SATYPE_ESP */
	put_u16(upd_esp6, 4u, 25u); /* 200 B = 25 units */
	put_u32(upd_esp6, 8u, 0x45601u);
	put_u32(upd_esp6, 12u, (uint32_t)self_pid);
	/* SADB_EXT_SA (+16, 16 B) */
	put_u16(upd_esp6, 16u, 2u);
	put_u16(upd_esp6, 18u, 1u);
	put_u32(upd_esp6, 20u, esp6_spi_nbo);
	upd_esp6[24] = 0u;  /* wsize=0 for single-host loopback */
	upd_esp6[25] = 1u;  /* SADB_SASTATE_MATURE */
	upd_esp6[26] = 2u;  /* SADB_AALG_SHA1HMAC */
	upd_esp6[27] = 12u; /* SADB_X_EALG_AESCBC (with 256-bit key!) */
	/* SADB_X_EXT_SA2 (+32, 16 B) */
	put_u16(upd_esp6, 32u, 2u);
	put_u16(upd_esp6, 34u, 19u);
	upd_esp6[36] = 1u; /* IPSEC_MODE_TRANSPORT */
	/* SADB_EXT_ADDRESS_SRC/DST (+48, +88, 40 B each) */
	put_sadb_addr6_lo(upd_esp6, 48u, 5u);
	put_sadb_addr6_lo(upd_esp6, 88u, 6u);
	/* SADB_EXT_KEY_ENCRYPT (+128, 40 B = 5 units): 256-bit AES-256-CBC key */
	put_u16(upd_esp6, 128u, 5u);
	put_u16(upd_esp6, 130u, 9u);
	put_u16(upd_esp6, 132u, 256u);
	x_memcpy(upd_esp6 + 136u, key_mat, 32u);
	/* SADB_EXT_KEY_AUTH (+168, 32 B = 4 units): 160-bit HMAC-SHA1 key */
	put_u16(upd_esp6, 168u, 4u);
	put_u16(upd_esp6, 170u, 8u);
	put_u16(upd_esp6, 172u, 160u);
	x_memcpy(upd_esp6 + 176u, key_mat + 32u, 20u);

	sa_st = 99u; sa_au = 0u; sa_en = 0u;
	if (xsys_write(pfk_s, upd_esp6, 200u) != 200 ||
	    pfk_read_type456(pfk_s, 2u, 0x45601u, 1, g_pfk_rx, sizeof(g_pfk_rx)) < 16 ||
	    g_pfk_rx[2] != 0u ||
	    pfk_get_sa6_state456(pfk_s, 3u, 0x45603u, (uint32_t)self_pid, esp6_spi_nbo, &sa_st, &sa_au, &sa_en) != 0 ||
	    sa_st != 1u /* SADB_SASTATE_MATURE */ || sa_au != 2u || sa_en != 12u) {
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd6;
	}

	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) {
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd6;
	}
	if_destroy456(ctl_s, "iptap0");
	int bpf_fd = (if_create456(ctl_s, "iptap0") == 0) ? xsys_open("/dev/bpf0", 2u, 0u) : -1;
	if (bpf_fd < 0) {
		if_destroy456(ctl_s, "iptap0");
		xsys_close(ctl_s);
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd6;
	}
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint32_t req_blen = 4096u, bpf_dlt = 0u, one = 1u;
	struct ifreq32_456 tap_ifr;
	x_zero(&tap_ifr, sizeof(tap_ifr));
	x_strcopy(tap_ifr.ifr_name, "iptap0", 16u);
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &tap_ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 ||
	    bpf_dlt != 149u /* DLT_PKTAP */ ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0) {
		xsys_close(bpf_fd);
		if_destroy456(ctl_s, "iptap0");
		xsys_close(ctl_s);
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd6;
	}

	int rx6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	int tx6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	if (rx6 < 0 || tx6 < 0) {
		if (rx6 >= 0) xsys_close(rx6);
		if (tx6 >= 0) xsys_close(tx6);
		xsys_close(bpf_fd);
		if_destroy456(ctl_s, "iptap0");
		xsys_close(ctl_s);
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd7;
	}
	(void)xsys_fcntl442(rx6, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_setsockopt443(rx6, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);

	struct sockaddr_in6_456 ep6;
	init_sin6_lo(&ep6, 14561u);

	uint8_t pol6_in[24], pol6_out[24];
	x_zero(pol6_in, sizeof(pol6_in));
	put_u16(pol6_in, 0u, 3u);
	put_u16(pol6_in, 2u, 18u);  /* SADB_X_EXT_POLICY */
	put_u16(pol6_in, 4u, 2u);   /* IPSEC_POLICY_IPSEC */
	pol6_in[6] = 1u;            /* IPSEC_DIR_INBOUND */
	put_u16(pol6_in, 16u, 8u);
	put_u16(pol6_in, 18u, 50u); /* IPPROTO_ESP */
	pol6_in[20] = 1u;           /* IPSEC_MODE_TRANSPORT */
	pol6_in[21] = 2u;           /* IPSEC_LEVEL_REQUIRE */
	x_memcpy(pol6_out, pol6_in, 24u);
	pol6_out[6] = 2u;           /* IPSEC_DIR_OUTBOUND */

	int tc_vo = 800;   /* SO_TC_VO */
	int tclass = 0xb8; /* DSCP EF */
	if (xsys_bind442(rx6, &ep6, sizeof(ep6)) != 0 ||
	    xsys_setsockopt443(rx6, 41 /* IPPROTO_IPV6 */, 28 /* IPV6_IPSEC_POLICY */, pol6_in, 24u) != 0 ||
	    xsys_setsockopt443(tx6, 41 /* IPPROTO_IPV6 */, 28 /* IPV6_IPSEC_POLICY */, pol6_out, 24u) != 0 ||
	    xsys_setsockopt443(tx6, 0xffff /* SOL_SOCKET */, 0x1086 /* SO_TRAFFIC_CLASS */, &tc_vo, 4u) != 0 ||
	    xsys_setsockopt443(tx6, 41 /* IPPROTO_IPV6 */, 36 /* IPV6_TCLASS */, &tclass, 4u) != 0) {
		xsys_close(tx6);
		xsys_close(rx6);
		xsys_close(bpf_fd);
		if_destroy456(ctl_s, "iptap0");
		xsys_close(ctl_s);
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd7;
	}

	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	const char *esp6_msg = "IPV6_ESP256_IKEV2_456_OK!"; /* 25 B */
	int esp6_rx_ok = 0;
	if (xsys_sendto442(tx6, esp6_msg, 25u, 0, &ep6, sizeof(ep6)) == 25) {
		uint8_t rx_buf[64];
		struct sockaddr_in6_456 from6;
		for (uint32_t att = 0u; att < 256u; att++) {
			x_zero(rx_buf, sizeof(rx_buf));
			x_zero(&from6, sizeof(from6));
			uint32_t flen = sizeof(from6);
			int rn = xsys_recvfrom442(rx6, rx_buf, sizeof(rx_buf), 0, &from6, &flen);
			if (rn == 25 && x_memeq(rx_buf, esp6_msg, 25u)) { esp6_rx_ok = 1; break; }
			xsys_swtch_pri();
		}
	}
	xsys_close(tx6);
	xsys_close(rx6);

	uint32_t esp6_wire_len = 0u;
	int esp6_out_attr_ok = 0;
	int esp6_in_cipher_ok = 0;
	if (esp6_rx_ok) {
		/*
		 * In XNU ip6_output.c, ipv6_filters (iptap_ipf_output, outgoing=1) runs at line 891
		 * BEFORE ipsec6_output_trans (line 935), while lo0 loops the encrypted IPPROTO_ESP (50)
		 * packet into ip6_input -> iptap_ipf_input (outgoing=0, pth_pid=-1).
		 * Verify BOTH records on iptap0:
		 *  1) Outbound record: pth_pid == self_pid, pth_comm == "esp6_fd456", pth_svc == 800 (SO_TC_VO)
		 *  2) Wire ESP6 record: ip6_nxt == 50 (IPPROTO_ESP), SPI == esp6_spi_nbo, zero cleartext leak
		 */
		for (uint32_t rd = 0u; rd < 2u && !(esp6_out_attr_ok && esp6_in_cipher_ok); rd++) {
			x_zero(g_bpf_buf, sizeof(g_bpf_buf));
			int brn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
			if (brn <= 200) continue;
			uint32_t boff = 0u;
			while (boff + 18u <= (uint32_t)brn) {
				uint32_t caplen = get_u32(g_bpf_buf, boff + 8u);
				uint16_t hdrlen = get_u16(g_bpf_buf, boff + 16u);
				if (hdrlen < 18u || boff + (uint32_t)hdrlen + caplen > (uint32_t)brn) break;
				const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
				if (caplen >= 224u && get_u32(pkt, 0u) == 156u && get_u32(pkt, 156u) == 30u /* AF_INET6 */) {
					const uint8_t *ip6 = pkt + 160u;
					if ((ip6[0] >> 4) == 6u &&
					    get_u32(pkt, 52u) == (uint32_t)self_pid &&
					    x_memeq(pkt + 56u, "esp6_fd456", 10u) &&
					    get_u32(pkt, 76u) == 800u /* pth_svc == SO_TC_VO */) {
						esp6_out_attr_ok = 1;
					}
					if (caplen >= 256u && (ip6[0] >> 4) == 6u && ip6[6] == 50u /* IPPROTO_ESP */ &&
					    get_u32(ip6 + 40u, 0u) == esp6_spi_nbo) {
						int leaked = 0;
						for (uint32_t s = 160u; s + 11u <= caplen; s++) {
							if (x_memeq(pkt + s, "IPV6_ESP256", 11u)) { leaked = 1; break; }
						}
						if (!leaked) {
							esp6_in_cipher_ok = 1;
							esp6_wire_len = caplen - 160u;
						}
					}
				}
				uint32_t adv = ((uint32_t)hdrlen + caplen + 3u) & ~3u;
				if (adv == 0u) break;
				boff += adv;
			}
		}
	}
	int esp6_tap_ok = (esp6_out_attr_ok && esp6_in_cipher_ok);
	if (!esp6_rx_ok || !esp6_tap_ok || esp6_wire_len < 96u) {
		xsys_close(bpf_fd);
		if_destroy456(ctl_s, "iptap0");
		xsys_close(ctl_s);
		(void)pfk_flush456(pfk_s, 3u, 0x4560fu, (uint32_t)self_pid);
		xsys_close(pfk_s);
		return 0xd8;
	}

	/* IPv6 AH6 (IPPROTO_AH=51, SADB_SATYPE_AH=2) over [::1]:14562 + SADB_FLUSH (9) */
	uint32_t ah6_spi_nbo = bswap32_456(0x0000456au);
	uint8_t add_ah6[160];
	x_zero(add_ah6, sizeof(add_ah6));
	add_ah6[0] = 2u;
	add_ah6[1] = 3u; /* SADB_ADD */
	add_ah6[3] = 2u; /* SADB_SATYPE_AH */
	put_u16(add_ah6, 4u, 20u); /* 160 B = 20 units */
	put_u32(add_ah6, 8u, 0x45604u);
	put_u32(add_ah6, 12u, (uint32_t)self_pid);
	put_u16(add_ah6, 16u, 2u);
	put_u16(add_ah6, 18u, 1u);
	put_u32(add_ah6, 20u, ah6_spi_nbo);
	add_ah6[24] = 0u; /* wsize=0 */
	add_ah6[25] = 1u; /* MATURE */
	add_ah6[26] = 2u; /* SHA1HMAC */
	put_u16(add_ah6, 32u, 2u);
	put_u16(add_ah6, 34u, 19u);
	add_ah6[36] = 1u; /* TRANSPORT */
	put_sadb_addr6_lo(add_ah6, 48u, 5u);
	put_sadb_addr6_lo(add_ah6, 88u, 6u);
	put_u16(add_ah6, 128u, 4u);
	put_u16(add_ah6, 130u, 8u); /* SADB_EXT_KEY_AUTH */
	put_u16(add_ah6, 132u, 160u);
	x_memcpy(add_ah6 + 136u, key_mat + 32u, 20u);

	int ah6_ok = 0;
	if (xsys_write(pfk_s, add_ah6, 160u) == 160 &&
	    pfk_read_type456(pfk_s, 3u, 0x45604u, 1, g_pfk_rx, sizeof(g_pfk_rx)) >= 16 &&
	    g_pfk_rx[2] == 0u) {
		int arx6 = xsys_socket442(30, 2, 0);
		int atx6 = xsys_socket442(30, 2, 0);
		if (arx6 >= 0 && atx6 >= 0) {
			(void)xsys_fcntl442(arx6, 4, 4u);
			struct sockaddr_in6_456 aep6;
			init_sin6_lo(&aep6, 14562u);
			put_u16(pol6_in, 18u, 51u);  /* IPPROTO_AH */
			put_u16(pol6_out, 18u, 51u); /* IPPROTO_AH */
			(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
			const char *ah6_msg = "IPV6_AH6_RFC4302_456_OK!"; /* 24 B */
			if (xsys_bind442(arx6, &aep6, sizeof(aep6)) == 0 &&
			    xsys_setsockopt443(arx6, 41, 28, pol6_in, 24u) == 0 &&
			    xsys_setsockopt443(atx6, 41, 28, pol6_out, 24u) == 0 &&
			    xsys_sendto442(atx6, ah6_msg, 24u, 0, &aep6, sizeof(aep6)) == 24) {
				uint8_t arbuf[64];
				int ar_got = 0;
				for (uint32_t att = 0u; att < 256u; att++) {
					x_zero(arbuf, sizeof(arbuf));
					int rn = xsys_recvfrom442(arx6, arbuf, sizeof(arbuf), 0, 0, 0);
					if (rn == 24 && x_memeq(arbuf, ah6_msg, 24u)) { ar_got = 1; break; }
					xsys_swtch_pri();
				}
				for (uint32_t rd = 0u; ar_got && rd < 2u && !ah6_ok; rd++) {
					x_zero(g_bpf_buf, sizeof(g_bpf_buf));
					int brn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
					uint32_t boff = 0u;
					while (brn > 240 && boff + 18u <= (uint32_t)brn) {
						uint32_t caplen = get_u32(g_bpf_buf, boff + 8u);
						uint16_t hdrlen = get_u16(g_bpf_buf, boff + 16u);
						if (hdrlen < 18u || boff + (uint32_t)hdrlen + caplen > (uint32_t)brn) break;
						const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
						if (caplen >= 256u && get_u32(pkt, 0u) == 156u && get_u32(pkt, 156u) == 30u) {
							const uint8_t *ip6 = pkt + 160u;
							if ((ip6[0] >> 4) == 6u && ip6[6] == 51u /* IPPROTO_AH */) {
								const uint8_t *ah = ip6 + 40u;
								uint32_t ah_bytes = ((uint32_t)ah[1] + 2u) * 4u;
								uint32_t icv_or = 0u;
								for (uint32_t k = 12u; k < 24u; k++) icv_or |= (uint32_t)ah[k];
								if (ah[0] == 17u /* IPPROTO_UDP */ &&
								    (ah_bytes == 24u || ah_bytes == 32u) &&
								    200u + ah_bytes + 32u <= caplen &&
								    get_u32(ah, 4u) == ah6_spi_nbo && icv_or != 0u &&
								    x_memeq(ah + ah_bytes + 8u, ah6_msg, 24u)) {
									ah6_ok = 1;
									break;
								}
							}
						}
						uint32_t adv = ((uint32_t)hdrlen + caplen + 3u) & ~3u;
						if (adv == 0u) break;
						boff += adv;
					}
				}
			}
		}
		if (arx6 >= 0) xsys_close(arx6);
		if (atx6 >= 0) xsys_close(atx6);
	}

	xsys_close(bpf_fd);
	if_destroy456(ctl_s, "iptap0");
	xsys_close(ctl_s);

	int fl_esp = pfk_flush456(pfk_s, 3u /* ESP */, 0x45608u, (uint32_t)self_pid);
	int fl_ah  = pfk_flush456(pfk_s, 2u /* AH */,  0x45609u, (uint32_t)self_pid);
	uint8_t dump_chk[16];
	x_zero(dump_chk, sizeof(dump_chk));
	dump_chk[0] = 2u; dump_chk[1] = 10u /* SADB_DUMP */; dump_chk[3] = 3u;
	put_u16(dump_chk, 4u, 2u);
	put_u32(dump_chk, 8u, 0x4560au);
	put_u32(dump_chk, 12u, (uint32_t)self_pid);
	int dump_empty = (xsys_write(pfk_s, dump_chk, 16u) == 16 &&
	                  pfk_read_type456(pfk_s, 10u, 0x4560au, 1, g_pfk_rx, sizeof(g_pfk_rx)) >= 16 &&
	                  g_pfk_rx[2] == 2u /* ENOENT after SADB_FLUSH */);
	xsys_close(pfk_s);
	if (!ah6_ok || fl_esp != 0 || fl_ah != 0 || !dump_empty) return 0xd9;

	/* === 2. Darwin BSD Deep FD, Fileport & Resource Introspection (SYS_proc_info 336) === */
	const char *vpath = "/tmp/fd_inspect456.dat";
	(void)xsys_unlink453(vpath);
	int vfd = xsys_open(vpath, 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0600u);
	if (vfd < 0 || xsys_write(vfd, "PROCFD456_VNODE_FILEPORT_PAYLOAD!", 33u) != 33) {
		if (vfd >= 0) xsys_close(vfd);
		(void)xsys_unlink453(vpath);
		return 0xda;
	}
	int isock6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	struct sockaddr_in6_456 isp6;
	init_sin6_lo(&isp6, 14563u);
	int pfd[2] = { -1, -1 };
	int ikq = xsys_kqueue();
	uint32_t fport = 0u;
	if (isock6 < 0 || xsys_bind442(isock6, &isp6, sizeof(isp6)) != 0 ||
	    xsys_pipe450(pfd) != 0 || xsys_write(pfd[1], "PIPE456_IN_KERNEL!!", 19u) != 19 ||
	    ikq < 0 || xsys_fileport_makeport(vfd, &fport) != 0 || fport == 0u) {
		if (fport != 0u) xsys_mach_port_dealloc(tk, fport);
		if (ikq >= 0) xsys_close(ikq);
		if (pfd[0] >= 0) xsys_close(pfd[0]);
		if (pfd[1] >= 0) xsys_close(pfd[1]);
		if (isock6 >= 0) xsys_close(isock6);
		xsys_close(vfd);
		(void)xsys_unlink453(vpath);
		return 0xda;
	}

	x_zero(g_fdlist, sizeof(g_fdlist));
	int fdl_bytes = xsys_proc_info(2 /* PROC_INFO_CALL_PIDINFO */, self_pid, 1u /* PROC_PIDLISTFDS */,
	                               0u, 0u, g_fdlist, (int32_t)sizeof(g_fdlist));
	uint32_t type_mask = 0u, fd_cnt = 0u;
	if (fdl_bytes >= 32 && (fdl_bytes & 7) == 0) {
		fd_cnt = (uint32_t)fdl_bytes >> 3;
		for (uint32_t i = 0u; i < fd_cnt; i++) {
			if (g_fdlist[i].proc_fdtype < 16u) type_mask |= (1u << g_fdlist[i].proc_fdtype);
		}
	}
	/* Must observe VNODE(1), SOCKET(2), KQUEUE(5), PIPE(6) */
	uint32_t want_types = (1u << 1) | (1u << 2) | (1u << 5) | (1u << 6);
	x_zero(g_fdinfo_buf, sizeof(g_fdinfo_buf));
	int vp_rc = xsys_proc_info(3 /* PROC_INFO_CALL_PIDFDINFO */, self_pid, 2u /* PROC_PIDFDVNODEPATHINFO */,
	                           (uint32_t)vfd, 0u, g_fdinfo_buf, 1200);
	int vp_ok = (vp_rc == 1200 && get_u64(g_fdinfo_buf, 112u) == 33ull &&
	             x_streq((const char *)(g_fdinfo_buf + 176u), vpath));

	x_zero(g_fdinfo_buf, sizeof(g_fdinfo_buf));
	int sk_rc = xsys_proc_info(3, self_pid, 3u /* PROC_PIDFDSOCKETINFO */,
	                           (uint32_t)isock6, 0u, g_fdinfo_buf, 792);
	int sk_ok = (sk_rc == 792 &&
	             get_u32(g_fdinfo_buf, 176u) == 2u /* SOCK_DGRAM */ &&
	             get_u32(g_fdinfo_buf, 180u) == 17u /* IPPROTO_UDP */ &&
	             get_u32(g_fdinfo_buf, 184u) == 30u /* AF_INET6 */);

	x_zero(g_fdinfo_buf, sizeof(g_fdinfo_buf));
	int pp_rc = xsys_proc_info(3, self_pid, 6u /* PROC_PIDFDPIPEINFO */,
	                           (uint32_t)pfd[0], 0u, g_fdinfo_buf, 184);
	int pp_ok = (pp_rc == 184 && get_u64(g_fdinfo_buf, 112u) == 19ull);

	x_zero(g_fdinfo_buf, sizeof(g_fdinfo_buf));
	int kq_rc = xsys_proc_info(3, self_pid, 7u /* PROC_PIDFDKQUEUEINFO */,
	                           (uint32_t)ikq, 0u, g_fdinfo_buf, 168);

	x_zero(g_fdinfo_buf, sizeof(g_fdinfo_buf));
	int fp_rc = xsys_proc_info(6 /* PROC_INFO_CALL_PIDFILEPORTINFO */, self_pid, 2u /* PROC_PIDFILEPORTVNODEPATHINFO */,
	                           fport, 0u, g_fdinfo_buf, 1200);
	int fp_ok = (fp_rc == 1200 && get_u64(g_fdinfo_buf, 112u) == 33ull &&
	             x_streq((const char *)(g_fdinfo_buf + 176u), vpath));

	x_zero(g_fdinfo_buf, sizeof(g_fdinfo_buf));
	int ru_rc = xsys_proc_info(9 /* PROC_INFO_CALL_PIDRUSAGE */, self_pid, 2u /* RUSAGE_INFO_V2 */,
	                           0u, 0u, g_fdinfo_buf, (int32_t)sizeof(g_fdinfo_buf));
	int ru_ok = (ru_rc == 0 &&
	             (get_u64(g_fdinfo_buf, 16u) + get_u64(g_fdinfo_buf, 24u)) > 0ull /* user+sys time */ &&
	             get_u64(g_fdinfo_buf, 64u) >= 16384ull /* ri_resident_size */ &&
	             get_u64(g_fdinfo_buf, 80u) != 0ull /* ri_proc_start_abstime */);

	xsys_mach_port_dealloc(tk, fport);
	xsys_close(ikq);
	xsys_close(pfd[0]);
	xsys_close(pfd[1]);
	xsys_close(isock6);
	xsys_close(vfd);
	int ul_v = xsys_unlink453(vpath);
	if ((type_mask & want_types) != want_types || !vp_ok || !sk_ok || !pp_ok ||
	    kq_rc != 168 || !fp_ok || !ru_ok || ul_v != 0) {
		return 0xdb;
	}

	/* === 3. Mach task_info (MIG 3405->3505: BASIC=20, EVENTS=2, ABSTIME=1, KMEM=7)
	 *        & 16 KB Virtual CoW Cloning (mach_vm_behavior_set 4810 + mach_vm_copy 4807) === */
	uint32_t ti_w[90], ti_cnt = 0u;
	uint32_t ev1[90], ev2[90];
	/* On 32-bit armv7k kernel, mach_vm_size_t is 4 B -> MACH_TASK_BASIC_INFO_COUNT = 9 (36 B) */
	x_zero(ti_w, sizeof(ti_w));
	if (mig_task_info456(tk, rport, 20 /* MACH_TASK_BASIC_INFO */, 9u, ti_w, &ti_cnt) != 0 ||
	    ti_w[0] < 65536u /* virtual_size (32-bit mach_vm_size_t) */ ||
	    ti_w[1] < 16384u /* resident_size (32-bit mach_vm_size_t) */ ||
	    mig_task_info456(tk, rport, 2 /* TASK_EVENTS_INFO */, 8u, ev1, &ti_cnt) != 0 ||
	    mig_task_info456(tk, rport, 1 /* TASK_ABSOLUTETIME_INFO */, 8u, ti_w, &ti_cnt) != 0 ||
	    (get_u64((const uint8_t *)ti_w, 0u) + get_u64((const uint8_t *)ti_w, 8u) +
	     get_u64((const uint8_t *)ti_w, 16u) + get_u64((const uint8_t *)ti_w, 24u)) == 0ull ||
	    mig_task_info456(tk, rport, 7 /* TASK_KERNELMEMORY_INFO */, 8u, ti_w, &ti_cnt) != 0 ||
	    ti_cnt != 8u ||
	    mig_task_info456(tk, rport, 15 /* TASK_AUDIT_TOKEN */, 8u, ti_w, &ti_cnt) != 0 ||
	    ti_w[5] != (uint32_t)self_pid ||
	    mig_task_info456(tk, rport, 2 /* TASK_EVENTS_INFO */, 8u, ev2, &ti_cnt) != 0 ||
	    ev2[5] < ev1[5] + 6u || ev2[6] < 16u) {
		xsys_mach_port_dealloc(tk, rport);
		return 0xdd;
	}

	uint32_t src_va = 0u, dst_va = 0u;
	if (xsys_vm_allocate(tk, &src_va, 16384u) != 0 || src_va == 0u ||
	    xsys_vm_allocate(tk, &dst_va, 16384u) != 0 || dst_va == 0u) {
		if (src_va != 0u) (void)xsys_vm_deallocate(tk, src_va, 16384u);
		xsys_mach_port_dealloc(tk, rport);
		return 0xde;
	}
	volatile uint32_t *sp = (volatile uint32_t *)src_va;
	volatile uint32_t *dp = (volatile uint32_t *)dst_va;
	for (uint32_t i = 0u; i < 4096u; i++) {
		sp[i] = 0x45600000u ^ (i * 0x01000193u);
		dp[i] = 0u;
	}

	/* On 32-bit armv7k kernel, mach_vm_address_t & mach_vm_size_t are 4 B -> 44 B requests */
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t address;
		uint32_t vmsz;
		int32_t behavior;
	} bh_req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t src_addr;
		uint32_t vmsz;
		uint32_t dst_addr;
	} cp_req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[64];
	} vm_rep;
	#pragma pack(pop)

	x_zero(&bh_req, sizeof(bh_req));
	bh_req.bits = 19u | (21u << 8);
	bh_req.size = 44u;
	bh_req.remote = tk;
	bh_req.local = rport;
	bh_req.id = 4810; /* mach_vm_behavior_set */
	bh_req.ndr[4] = 1u;
	bh_req.address = src_va;
	bh_req.vmsz = 16384u;
	bh_req.behavior = 2; /* VM_BEHAVIOR_SEQUENTIAL */
	x_zero(&vm_rep, sizeof(vm_rep));
	int bh_ok = (xsys_mach_msg(&bh_req, 1u, 44u, 0u, 0u, 0u) == 0 &&
	             xsys_mach_msg(&vm_rep, 0x102u, 0u, sizeof(vm_rep), rport, 5000u) == 0 &&
	             vm_rep.id == 4910 && vm_rep.ret == 0);

	x_zero(&cp_req, sizeof(cp_req));
	cp_req.bits = 19u | (21u << 8);
	cp_req.size = 44u;
	cp_req.remote = tk;
	cp_req.local = rport;
	cp_req.id = 4807; /* mach_vm_copy */
	cp_req.ndr[4] = 1u;
	cp_req.src_addr = src_va;
	cp_req.vmsz = 16384u;
	cp_req.dst_addr = dst_va;
	x_zero(&vm_rep, sizeof(vm_rep));
	int cp_ok = (bh_ok &&
	             xsys_mach_msg(&cp_req, 1u, sizeof(cp_req), 0u, 0u, 0u) == 0 &&
	             xsys_mach_msg(&vm_rep, 0x102u, 0u, sizeof(vm_rep), rport, 5000u) == 0 &&
	             vm_rep.id == 4907 && vm_rep.ret == 0);
	if (cp_ok) {
		for (uint32_t i = 0u; i < 4096u; i++) {
			if (dp[i] != (0x45600000u ^ (i * 0x01000193u))) { cp_ok = 0; break; }
		}
	}
	if (cp_ok) {
		uint32_t s0 = sp[0], s_last = sp[4095];
		dp[0] = 0xdead4560u;
		dp[4095] = 0xbeef456fu;
		if (sp[0] != s0 || sp[4095] != s_last || dp[0] != 0xdead4560u || dp[4095] != 0xbeef456fu) {
			cp_ok = 0;
		}
	}
	(void)xsys_vm_deallocate(tk, dst_va, 16384u);
	(void)xsys_vm_deallocate(tk, src_va, 16384u);
	xsys_mach_port_dealloc(tk, rport);
	if (!cp_ok) return 0xde;

	/* === 4. Darwin kqueue Socket Low-Water Mark (EVFILT_READ + NOTE_LOWAT & SO_RCVLOWAT)
	 *        + Atomic F_DUPFD_CLOEXEC (67) === */
	int sv[2] = { -1, -1 };
	int lkq = xsys_kqueue();
	if (lkq < 0 || xsys_socketpair452(1 /* AF_UNIX */, 1 /* SOCK_STREAM */, 0, sv) != 0) {
		if (lkq >= 0) xsys_close(lkq);
		return 0xdf;
	}
	(void)xsys_fcntl442(sv[0], 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_fcntl442(sv[1], 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	int lowat = 24;
	struct kevent64_456 kev_in, kev_out;
	x_zero(&kev_in, sizeof(kev_in));
	x_zero(&kev_out, sizeof(kev_out));
	kev_in.ident = (uint64_t)(uint32_t)sv[0];
	kev_in.filter = -1; /* EVFILT_READ */
	kev_in.flags = 0x0005u; /* EV_ADD (0x1) | EV_ENABLE (0x4) */
	kev_in.fflags = 0x0001u; /* NOTE_LOWAT */
	kev_in.data = 24ll;

	int lw_ok = 0;
	if (xsys_setsockopt443(sv[0], 0xffff, 0x1004 /* SO_RCVLOWAT */, &lowat, 4u) == 0 &&
	    xsys_kevent64(lkq, &kev_in, 1, 0, 0, 1u /* KEVENT_FLAG_IMMEDIATE */, 0) == 0 &&
	    xsys_write(sv[1], "LOWAT456_A", 10u) == 10 &&
	    xsys_kevent64(lkq, 0, 0, &kev_out, 1, 1u /* KEVENT_FLAG_IMMEDIATE */, 0) == 0 /* < 24 B: must stay quiet! */ &&
	    xsys_write(sv[1], "_THRESHOLD_OK!", 14u) == 14 &&
	    xsys_kevent64(lkq, 0, 0, &kev_out, 1, 1u /* KEVENT_FLAG_IMMEDIATE */, 0) == 1 &&
	    kev_out.filter == -1 && kev_out.data >= 24ll) {
		int dup_fd = xsys_fcntl442(sv[0], 67 /* F_DUPFD_CLOEXEC */, 20u);
		if (dup_fd >= 20) {
			int fdfl = xsys_fcntl442(dup_fd, 1 /* F_GETFD */, 0u);
			char lbuf[32];
			x_zero(lbuf, sizeof(lbuf));
			if ((fdfl & 1) == 1 && xsys_read(dup_fd, lbuf, 24u) == 24 &&
			    x_memeq(lbuf, "LOWAT456_A_THRESHOLD_OK!", 24u)) {
				lw_ok = 1;
			}
			xsys_close(dup_fd);
		}
	}
	xsys_close(sv[0]);
	xsys_close(sv[1]);
	xsys_close(lkq);
	if (!lw_ok) return 0xdf;

	/* === 5. Join 4-Core GCD Workqueue + dlclose + ST7789 Electric-Violet Band 300..318 (0x901f) + XPC1 bplist00 === */
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xe6;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe6;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(300u, 318u, 0x901fu /* Electric-Violet */, &fb_hash) != 0 || fb_hash == 0u) return 0xe7;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xe8;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4560beefu, 0u, &gport) != 0 || gport == 0u) return 0xe8;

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
	reg_msg.id = 0x4561;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe8;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe8;
	if (req_msg.id != 0x4562 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe8;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 7u || !x_memeq(op_ptr, "esp6_fd", 7u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe8;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe9;
	struct xcf_kv456 rep_kvs[5] = {
		{ "esp6_spi",      1u, (uint64_t)esp6_spi_host, 0,       0u },
		{ "esp6_wire_len", 1u, (uint64_t)esp6_wire_len, 0,       0u },
		{ "fd_cnt",        1u, (uint64_t)fd_cnt,        0,       0u },
		{ "status",        2u, 0ull,                    "EF456", 5u },
		{ "wq_xor",        1u, (uint64_t)g_plug_xor,    0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe9;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4563;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = rep_va;
	rep_msg.ool_size = 4096u;
	rep_msg.dealloc = 1u;
	rep_msg.copy = 1u;
	rep_msg.type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)rep_bplen;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe9;

	x_zero(&ack_msg, sizeof(ack_msg));
	if (xsys_mach_msg(&ack_msg, 0x102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 || ack_msg.id != 0x4564) return 0xe9;

	(void)xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4560beefu, 0u);
	xsys_mach_port_dealloc(tk, bs_port);
	return 0x85;
}
