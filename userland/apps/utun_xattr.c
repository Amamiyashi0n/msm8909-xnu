typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;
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

struct xcf_kv443 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct sockaddr_in443 {
	uint8_t  sin_len;
	uint8_t  sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t  sin_zero[8];
};

struct sockaddr_ctl443 {
	uint8_t  sc_len;
	uint8_t  sc_family;
	uint16_t ss_sysaddr;
	uint32_t sc_id;
	uint32_t sc_unit;
	uint32_t sc_reserved[5];
};

struct kev_req443 {
	uint32_t vendor_code;
	uint32_t kev_class;
	uint32_t kev_subclass;
};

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
extern int xsys_file_unlink439(const char *path);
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
extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);

extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_getxattr(const char *path, const char *name, void *val, uint32_t sz, uint32_t pos, int opt);
extern int xsys_fgetxattr(int fd, const char *name, void *val, uint32_t sz, uint32_t pos, int opt);
extern int xsys_setxattr(const char *path, const char *name, const void *val, uint32_t sz, uint32_t pos, int opt);
extern int xsys_fsetxattr(int fd, const char *name, const void *val, uint32_t sz, uint32_t pos, int opt);
extern int xsys_removexattr(const char *path, const char *name, int opt);
extern int xsys_fremovexattr(int fd, const char *name, int opt);
extern int xsys_listxattr(const char *path, char *nbuf, uint32_t sz, int opt);
extern int xsys_flistxattr(int fd, char *nbuf, uint32_t sz, int opt);

static volatile uint32_t g_ctor443 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_kev_buf[512];
static uint8_t g_path_buf[1024];

__attribute__((constructor))
static void utunxattr443_ctor(void) {
	g_ctor443 = xsys_step_order(2u);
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

static void x_str_set(char *dst, uint32_t cap, const char *src) {
	x_zero(dst, cap);
	for (uint32_t i = 0u; i + 1u < cap && src[i] != 0; i++) dst[i] = src[i];
}

static inline uint16_t bswap16_443(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static inline uint32_t bswap32_443(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}
static inline void put_u16(uint8_t *b, uint32_t off, uint16_t v) { memcpy(b + off, &v, 2u); }
static inline void put_u32(uint8_t *b, uint32_t off, uint32_t v) { memcpy(b + off, &v, 4u); }
static inline uint16_t get_u16(const uint8_t *b, uint32_t off) { uint16_t v; memcpy(&v, b + off, 2u); return v; }
static inline uint32_t get_u32(const uint8_t *b, uint32_t off) { uint32_t v; memcpy(&v, b + off, 4u); return v; }

static uint16_t ipv4_csum(const uint8_t *hdr, uint32_t len) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i + 1u < len; i += 2u) {
		sum += ((uint32_t)hdr[i] << 8) | (uint32_t)hdr[i + 1u];
	}
	while (sum >> 16) {
		sum = (sum & 0xffffu) + (sum >> 16);
	}
	return bswap16_443((uint16_t)(~sum & 0xffffu));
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

static void wq_utun_xattr_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4430u + slot, 0xaa30u ^ (slot << 4));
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

static int list_has_name(const char *buf, uint32_t total, const char *want) {
	uint32_t pos = 0u;
	while (pos < total) {
		const char *s = buf + pos;
		if (x_streq(s, want)) return 1;
		while (pos < total && buf[pos] != 0) pos++;
		pos++;
	}
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor443 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--utunxattr-443")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. PF_SYSTEM SYSPROTO_EVENT (1) Socket & SIOCSKEVFILT / SIOCGKEVFILT */
	int kev_fd = xsys_socket442(32 /* PF_SYSTEM */, 3 /* SOCK_RAW */, 1 /* SYSPROTO_EVENT */);
	if (kev_fd < 0) return 0xd4;
	(void)xsys_fcntl442(kev_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct kev_req443 kreq, kchk;
	x_zero(&kreq, sizeof(kreq));
	x_zero(&kchk, sizeof(kchk));
	kchk.vendor_code = 99u;
	if (xsys_ioctl442(kev_fd, 0x800c6502u /* SIOCSKEVFILT */, &kreq) != 0 ||
	    xsys_ioctl442(kev_fd, 0x400c6503u /* SIOCGKEVFILT */, &kchk) != 0 ||
	    kchk.vendor_code != 0u || kchk.kev_class != 0u || kchk.kev_subclass != 0u) {
		xsys_close(kev_fd);
		return 0xd4;
	}

	/* 2. PF_SYSTEM SYSPROTO_CONTROL (2) Custom MSM8909 SoC Telemetry ("com.apple.msm8909.socctl") */
	int sctl_fd = xsys_socket442(32 /* PF_SYSTEM */, 2 /* SOCK_DGRAM */, 2 /* SYSPROTO_CONTROL */);
	if (sctl_fd < 0) { xsys_close(kev_fd); return 0xd5; }

	uint8_t cinfo[100];
	x_zero(cinfo, sizeof(cinfo));
	x_str_set((char *)(cinfo + 4u), 96u, "com.apple.msm8909.socctl");
	if (xsys_ioctl442(sctl_fd, 0xc0644e03u /* CTLIOCGINFO */, cinfo) != 0) {
		xsys_close(sctl_fd); xsys_close(kev_fd); return 0xd5;
	}
	uint32_t soc_ctl_id = get_u32(cinfo, 0u);
	if (soc_ctl_id == 0u) { xsys_close(sctl_fd); xsys_close(kev_fd); return 0xd5; }

	struct sockaddr_ctl443 saddr;
	x_zero(&saddr, sizeof(saddr));
	saddr.sc_len     = 32u;
	saddr.sc_family  = 32u; /* AF_SYSTEM */
	saddr.ss_sysaddr = 2u;  /* AF_SYS_CONTROL */
	saddr.sc_id      = soc_ctl_id;
	saddr.sc_unit    = 1u;
	if (xsys_connect443(sctl_fd, &saddr, sizeof(saddr)) != 0) {
		xsys_close(sctl_fd); xsys_close(kev_fd); return 0xd5;
	}

	uint32_t new_tag = 0x443cafe1u;
	uint32_t hwinfo[4] = { 0u, 0u, 0u, 0u };
	uint32_t hwlen = sizeof(hwinfo);
	if (xsys_setsockopt443(sctl_fd, 2 /* SYSPROTO_CONTROL */, 2, &new_tag, 4u) != 0 ||
	    xsys_getsockopt443(sctl_fd, 2 /* SYSPROTO_CONTROL */, 1, hwinfo, &hwlen) != 0 ||
	    hwlen != 16u || hwinfo[0] != 0x39303938u || hwinfo[1] != 4u ||
	    hwinfo[2] != 335u || hwinfo[3] != 0x443cafe1u) {
		xsys_close(sctl_fd); xsys_close(kev_fd); return 0xd6;
	}

	uint32_t scmd[2] = { 0x534f4333u /* "SOC3" */, 0x13572468u };
	uint32_t srep[6] = { 0u, 0u, 0u, 0u, 0u, 0u };
	if (xsys_write(sctl_fd, scmd, sizeof(scmd)) != 8 ||
	    xsys_read(sctl_fd, srep, sizeof(srep)) != 24 ||
	    srep[0] != 0x534f4321u /* "SOC!" */ || srep[1] != (0x13572468u ^ 0x44300000u) ||
	    srep[2] != 4u || srep[3] != 335u) {
		xsys_close(sctl_fd); xsys_close(kev_fd); return 0xd6;
	}
	xsys_close(sctl_fd);

	/* 3. Stock Apple utun Virtual Point-to-Point Tunnel ("com.apple.net.utun_control" -> utun0) */
	int utun_fd = xsys_socket442(32 /* PF_SYSTEM */, 2 /* SOCK_DGRAM */, 2 /* SYSPROTO_CONTROL */);
	if (utun_fd < 0) { xsys_close(kev_fd); return 0xd7; }
	(void)xsys_fcntl442(utun_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	x_zero(cinfo, sizeof(cinfo));
	x_str_set((char *)(cinfo + 4u), 96u, "com.apple.net.utun_control");
	if (xsys_ioctl442(utun_fd, 0xc0644e03u /* CTLIOCGINFO */, cinfo) != 0) {
		xsys_close(utun_fd); xsys_close(kev_fd); return 0xd7;
	}
	uint32_t utun_ctl_id = get_u32(cinfo, 0u);
	if (utun_ctl_id == 0u || utun_ctl_id == soc_ctl_id) {
		xsys_close(utun_fd); xsys_close(kev_fd); return 0xd7;
	}

	x_zero(&saddr, sizeof(saddr));
	saddr.sc_len     = 32u;
	saddr.sc_family  = 32u;
	saddr.ss_sysaddr = 2u;
	saddr.sc_id      = utun_ctl_id;
	saddr.sc_unit    = 1u; /* unit 1 -> utun0 */
	if (xsys_connect443(utun_fd, &saddr, sizeof(saddr)) != 0) {
		xsys_close(utun_fd); xsys_close(kev_fd); return 0xd7;
	}

	char ifname[16];
	x_zero(ifname, sizeof(ifname));
	uint32_t ifnlen = sizeof(ifname);
	if (xsys_getsockopt443(utun_fd, 2 /* SYSPROTO_CONTROL */, 2 /* UTUN_OPT_IFNAME */, ifname, &ifnlen) != 0 ||
	    !x_streq(ifname, "utun0")) {
		xsys_close(utun_fd); xsys_close(kev_fd); return 0xd8;
	}

	/* Configure utun0 IPv4 point-to-point 10.44.3.1 -> 10.44.3.2/32 via SIOCAIFADDR (0x8040691a) */
	int cfg_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (cfg_s < 0) { xsys_close(utun_fd); xsys_close(kev_fd); return 0xd8; }

	uint8_t ifra[64];
	x_zero(ifra, sizeof(ifra));
	x_str_set((char *)ifra, 16u, "utun0");
	/* ifra_addr (+16): 10.44.3.1 */
	ifra[16u] = 16u; ifra[17u] = 2u; put_u32(ifra, 20u, bswap32_443(0x0a2c0301u));
	/* ifra_broadaddr/dstaddr (+32): 10.44.3.2 */
	ifra[32u] = 16u; ifra[33u] = 2u; put_u32(ifra, 36u, bswap32_443(0x0a2c0302u));
	/* ifra_mask (+48): 255.255.255.255 */
	ifra[48u] = 16u; ifra[49u] = 2u; put_u32(ifra, 52u, 0xffffffffu);
	if (xsys_ioctl442(cfg_s, 0x8040691au /* SIOCAIFADDR */, ifra) != 0) {
		xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xd8;
	}

	uint8_t ifr[32];
	x_zero(ifr, sizeof(ifr));
	x_str_set((char *)ifr, 16u, "utun0");
	if (xsys_ioctl442(cfg_s, 0xc0206911u /* SIOCGIFFLAGS */, ifr) != 0 ||
	    (get_u16(ifr, 16u) & 0x51u /* IFF_UP|IFF_POINTOPOINT|IFF_RUNNING */) != 0x51u) {
		xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xd9;
	}

	/* Live outbound + inbound UDPv4 packet encapsulation across utun0 */
	int ucli = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	if (ucli < 0) { xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xd9; }
	(void)xsys_fcntl442(ucli, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct sockaddr_in443 cli_sin, peer_sin;
	x_zero(&cli_sin, sizeof(cli_sin));
	cli_sin.sin_len = 16u; cli_sin.sin_family = 2u;
	cli_sin.sin_port = bswap16_443(44310u);
	cli_sin.sin_addr = bswap32_443(0x0a2c0301u);
	if (xsys_bind442(ucli, &cli_sin, sizeof(cli_sin)) != 0) {
		xsys_close(ucli); xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xd9;
	}

	x_zero(&peer_sin, sizeof(peer_sin));
	peer_sin.sin_len = 16u; peer_sin.sin_family = 2u;
	peer_sin.sin_port = bswap16_443(44320u);
	peer_sin.sin_addr = bswap32_443(0x0a2c0302u);
	if (xsys_sendto442(ucli, "UTUN443_PING", 12u, 0, &peer_sin, sizeof(peer_sin)) != 12) {
		xsys_close(ucli); xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xda;
	}

	uint8_t tun_pkt[128];
	int tun_n = -35;
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		x_zero(tun_pkt, sizeof(tun_pkt));
		tun_n = xsys_read(utun_fd, tun_pkt, sizeof(tun_pkt));
		if (tun_n >= 44) {
			/* Skip non-UDP or stray IPv6 neighbor discovery packets if any */
			if (get_u32(tun_pkt, 0u) == bswap32_443(2u) && tun_pkt[4u + 9u] == 17u &&
			    bswap16_443(get_u16(tun_pkt, 4u + 20u + 2u)) == 44320u) {
				break;
			}
			tun_n = -35;
		}
		for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	}
	if (tun_n != 44 ||
	    get_u32(tun_pkt, 4u + 12u) != bswap32_443(0x0a2c0301u) ||
	    get_u32(tun_pkt, 4u + 16u) != bswap32_443(0x0a2c0302u) ||
	    bswap16_443(get_u16(tun_pkt, 4u + 20u)) != 44310u ||
	    !x_memeq(tun_pkt + 4u + 28u, "UTUN443_PING", 12u)) {
		xsys_close(ucli); xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xda;
	}

	/* Craft & inject 44 B RFC-1071 checksummed IPv4+UDP echo reply (10.44.3.2:44320 -> 10.44.3.1:44310) into utun_fd */
	uint8_t inj_pkt[44];
	x_zero(inj_pkt, sizeof(inj_pkt));
	put_u32(inj_pkt, 0u, bswap32_443(2u)); /* network-order AF_INET */
	uint8_t *ip = inj_pkt + 4u;
	ip[0] = 0x45u;
	put_u16(ip, 2u, bswap16_443(40u)); /* 20 IP + 8 UDP + 12 payload */
	put_u16(ip, 4u, bswap16_443(0x4431u));
	ip[8] = 64u;   /* TTL */
	ip[9] = 17u;   /* IPPROTO_UDP */
	put_u32(ip, 12u, bswap32_443(0x0a2c0302u)); /* src: 10.44.3.2 */
	put_u32(ip, 16u, bswap32_443(0x0a2c0301u)); /* dst: 10.44.3.1 */
	put_u16(ip, 10u, ipv4_csum(ip, 20u));
	uint8_t *uh = ip + 20u;
	put_u16(uh, 0u, bswap16_443(44320u));
	put_u16(uh, 2u, bswap16_443(44310u));
	put_u16(uh, 4u, bswap16_443(20u));
	put_u16(uh, 6u, 0u); /* UDP checksum optional (0) in IPv4 */
	memcpy(uh + 8u, "UTUN443_PONG", 12u);

	if (xsys_write(utun_fd, inj_pkt, sizeof(inj_pkt)) != 44) {
		xsys_close(ucli); xsys_close(cfg_s); xsys_close(utun_fd); xsys_close(kev_fd); return 0xdb;
	}

	for (uint32_t y = 0u; y < 16u; y++) xsys_swtch_pri();
	char pong_buf[32];
	x_zero(pong_buf, sizeof(pong_buf));
	int pong_n = -35;
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		pong_n = xsys_recvfrom442(ucli, pong_buf, sizeof(pong_buf), 0, 0, 0);
		if (pong_n != -35) break;
		for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	}
	xsys_close(ucli);
	xsys_close(utun_fd);
	for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();

	/* Verify utun0 detached automatically upon close(utun_fd) */
	x_zero(ifr, sizeof(ifr));
	x_str_set((char *)ifr, 16u, "utun0");
	int post_flags_rc = xsys_ioctl442(cfg_s, 0xc0206911u /* SIOCGIFFLAGS */, ifr);
	xsys_close(cfg_s);

	if (pong_n != 12 || !x_memeq(pong_buf, "UTUN443_PONG", 12u) || post_flags_rc >= 0) {
		xsys_close(kev_fd);
		return 0xdb;
	}

	/* 4. Drain PF_SYSTEM SYSPROTO_EVENT socket: assert both KEV_NETWORK_CLASS (1) & KEV_SYSTEM_CLASS (3, 0x443/0x44301) */
	uint32_t kev_cnt = 0u;
	int saw_net_kev = 0, saw_soc_kev = 0;
	for (uint32_t k = 0u; k < 32u; k++) {
		x_zero(g_kev_buf, sizeof(g_kev_buf));
		int kn = xsys_read(kev_fd, g_kev_buf, sizeof(g_kev_buf));
		if (kn < 24) break;
		kev_cnt++;
		uint32_t kvend = get_u32(g_kev_buf, 4u);
		uint32_t kcls  = get_u32(g_kev_buf, 8u);
		uint32_t ksub  = get_u32(g_kev_buf, 12u);
		uint32_t kcode = get_u32(g_kev_buf, 20u);
		if (kvend == 1u && kcls == 1u /* KEV_NETWORK_CLASS */) saw_net_kev = 1;
		if (kvend == 1u && kcls == 3u /* KEV_SYSTEM_CLASS */ && ksub == 0x443u && kcode == 0x44301u &&
		    kn >= 32 && get_u32(g_kev_buf, 24u) == 0x39303938u && get_u32(g_kev_buf, 28u) == 0x13572468u) {
			saw_soc_kev = 1;
		}
	}
	xsys_close(kev_fd);
	if (kev_cnt < 2u || !saw_net_kev || !saw_soc_kev) return 0xdc;

	/* 5. fcntl(F_GETPATH = 50) + All 8 Darwin Extended Attribute Syscalls (234..241) */
	int bp_fd = xsys_open("/system/build.prop", 0u, 0u);
	int nl_fd = xsys_open("/dev/null", 0u, 0u);
	(void)xsys_file_unlink439("/tmp/xattr_t443");
	int xt_fd = xsys_open("/tmp/xattr_t443", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	if (bp_fd < 0 || nl_fd < 0 || xt_fd < 0) return 0xdd;

	x_zero(g_path_buf, sizeof(g_path_buf));
	if (xsys_fcntl442(bp_fd, 50 /* F_GETPATH */, (uint32_t)g_path_buf) != 0 ||
	    !x_streq((const char *)g_path_buf, "/system/build.prop")) return 0xdd;
	x_zero(g_path_buf, sizeof(g_path_buf));
	if (xsys_fcntl442(nl_fd, 50 /* F_GETPATH */, (uint32_t)g_path_buf) != 0 ||
	    !x_streq((const char *)g_path_buf, "/dev/null")) return 0xdd;
	x_zero(g_path_buf, sizeof(g_path_buf));
	if (xsys_fcntl442(xt_fd, 50 /* F_GETPATH */, (uint32_t)g_path_buf) != 0 ||
	    !x_streq((const char *)g_path_buf, "/tmp/xattr_t443")) return 0xdd;
	xsys_close(bp_fd);
	xsys_close(nl_fd);

	const char *k1 = "com.apple.quarantine";
	const char *v1 = "0083;65720443;Safari;"; /* 21 B */
	const char *k2 = "com.apple.msm8909.tag";
	const char *v2 = "SOC8909_V7K_443";       /* 15 B */

	/* Read-only /system/build.prop: getxattr -> -ENOATTR (-93), setxattr -> -EROFS (-30) */
	if (xsys_getxattr("/system/build.prop", k1, 0, 0u, 0u, 0) != -93) return 0xde;
	if (xsys_setxattr("/system/build.prop", k1, v1, 21u, 0u, 0) != -30) return 0xde;

	/* XATTR_REPLACE (4) on missing -> -93; XATTR_CREATE (2) -> 0; duplicate XATTR_CREATE -> -17 (-EEXIST) */
	if (xsys_setxattr("/tmp/xattr_t443", k1, v1, 21u, 0u, 4 /* XATTR_REPLACE */) != -93) return 0xde;
	if (xsys_setxattr("/tmp/xattr_t443", k1, v1, 21u, 0u, 2 /* XATTR_CREATE */) != 0) return 0xde;
	if (xsys_setxattr("/tmp/xattr_t443", k1, v1, 21u, 0u, 2 /* XATTR_CREATE */) != -17) return 0xde;
	if (xsys_fsetxattr(xt_fd, k2, v2, 15u, 0u, 2 /* XATTR_CREATE */) != 0) return 0xde;

	/* Size-probe (NULL, 0) -> 21; short buffer -> -34 (-ERANGE); full getxattr & fgetxattr */
	char xval[64];
	if (xsys_getxattr("/tmp/xattr_t443", k1, 0, 0u, 0u, 0) != 21) return 0xdf;
	if (xsys_getxattr("/tmp/xattr_t443", k1, xval, 8u, 0u, 0) != -34) return 0xdf;
	x_zero(xval, sizeof(xval));
	if (xsys_getxattr("/tmp/xattr_t443", k1, xval, sizeof(xval), 0u, 0) != 21 ||
	    !x_memeq(xval, v1, 21u)) return 0xdf;
	x_zero(xval, sizeof(xval));
	if (xsys_fgetxattr(xt_fd, k2, xval, sizeof(xval), 0u, 0) != 15 ||
	    !x_memeq(xval, v2, 15u)) return 0xdf;

	/* listxattr (240) & flistxattr (241) */
	char lnames[128];
	x_zero(lnames, sizeof(lnames));
	int lsz0 = xsys_listxattr("/tmp/xattr_t443", 0, 0u, 0);
	int lsz1 = xsys_flistxattr(xt_fd, lnames, sizeof(lnames), 0);
	if (lsz0 != 43 || lsz1 != 43 ||
	    !list_has_name(lnames, 43u, k1) || !list_has_name(lnames, 43u, k2)) return 0xe0;

	/* removexattr (238) & fremovexattr (239) */
	if (xsys_removexattr("/tmp/xattr_t443", k1, 0) != 0 ||
	    xsys_removexattr("/tmp/xattr_t443", k1, 0) != -93 ||
	    xsys_fremovexattr(xt_fd, k2, 0) != 0 ||
	    xsys_flistxattr(xt_fd, 0, 0u, 0) != 0 ||
	    xsys_fgetxattr(xt_fd, k2, 0, 0u, 0u, 0) != -93) return 0xe1;
	xsys_close(xt_fd);
	(void)xsys_file_unlink439("/tmp/xattr_t443");

	/* 6. Guarded Mach XPC Handshake (0x31u) + 4-Core GCD Workqueue + ST7789 Electric-Cyan Band 56..80 (0x05ff) */
	uint32_t bs = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xe2;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4430beefu, 0u, &gport) != 0 || gport == 0u) return 0xe2;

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
	reg_msg.remote = bs;
	reg_msg.id = 0x4431;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe3;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xe3;
	if (req_msg.id != 0x4432 || req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u) return 0xe3;
	uint32_t reply_port = req_msg.remote;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "utun_xattr", 10u)) return 0xe4;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	    vt != 3u || tk_len != 8u || !x_memeq(tk_ptr, "UTUNX443", 8u)) return 0xe4;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t wfn = (uint32_t)&wq_utun_xattr_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xe5;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xe5;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe5;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(56u, 80u, 0x05ffu /* Electric-Cyan */, &fb_hash) != 0 || fb_hash == 0u) return 0xe5;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe6;
	struct xcf_kv443 kvs[5] = {
		{ "status",     2u, 0ull,                 "UX443", 5u },
		{ "wq_xor",     1u, (uint64_t)g_plug_xor, 0,       0u },
		{ "utun_bytes", 1u, (uint64_t)tun_n,      0,       0u },
		{ "kev_cnt",    1u, (uint64_t)kev_cnt,    0,       0u },
		{ "xattr_len",  1u, (uint64_t)lsz1,       0,       0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe6;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4433;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe6;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4434) return 0xe6;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4430beefu, 0u) != 0) return 0xe6;
	xsys_mach_port_dealloc(tk, rport);
	return 0x78;
}
