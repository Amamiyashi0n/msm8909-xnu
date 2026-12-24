/*
 * Milestone #455: userland/apps/pktap_ah.c (/tmp/pktap_ah455, armv7k MH_PIE, 0 blx, exit 0x84)
 * 1. RFC 4302 IPsec AH (IPPROTO_AH=51, SADB_SATYPE_AH=2, HMAC-SHA1-96 Outer-IP + Payload Auth)
 *    + PF_KEY v2 SADB_REGISTER (7) & SADB_DUMP (10) + iptap0 (DLT_PKTAP=149) Process-Attributed Capture
 * 2. Apple Multipath TCP (AF_MULTIPATH=39, SOCK_STREAM, RFC 8684 TCPOPT_MULTIPATH=30 MP_CAPABLE
 *    + Seamless TCP Fallback) & pktap0 (DLT_PKTAP=149, PKTP_CMD_FILTER_SET/GET/TAP_COUNT) over feth0<->feth1
 * 3. Mach 64-Bit Host VM Telemetry (host_statistics64 MIG 219->319 HOST_VM_INFO64=4),
 *    Task Thread Port Array (task_threads MIG 3402->3502 OOL_PORTS) & Per-Thread Info (thread_info MIG 3612->3712)
 * 4. Darwin Dynamic File-Descriptor Guard Promotion & Atomic Guard Rotation (SYS_change_fdguard_np 444)
 * 5. Darwin Dynamic sysctl Name-to-OID MIB Resolver ([0, 3] CTL_SYSCTL_NAME2OID)
 * 6. 4-Core GCD Workqueue + dlclose + ST7789 Emerald-Mint Band 276..300 (0x07f0) + XPC1 CoW OOL bplist00
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv455 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};

struct sockaddr_in455 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct ifreq32_455 {
	char ifr_name[16];
	union {
		struct sockaddr_in455 ifru_addr;
		int16_t ifru_flags[2];
		uint32_t ifru_data;
	} ifr_ifru;
};

struct in_aliasreq455 {
	char ifra_name[16];
	struct sockaddr_in455 ifra_addr;
	struct sockaddr_in455 ifra_dstaddr;
	struct sockaddr_in455 ifra_mask;
};

struct if_fake_req455 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct ifdrv32_455 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

struct pktap_filter455 {
	uint32_t filter_op;
	uint32_t filter_param;
	char filter_ifname[24];
};

struct sa_endpoints32_455 {
	uint32_t sae_srcif;
	uint32_t sae_srcaddr;
	uint32_t sae_srcaddrlen;
	uint32_t sae_dstaddr;
	uint32_t sae_dstaddrlen;
};

struct iovec32_455 {
	uint32_t iov_base;
	uint32_t iov_len;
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
extern int xsys_guarded_close(int fd, const uint64_t *guard);
extern int xsys_preadv(int fd, const void *iov, int iovcnt, uint64_t offset);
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
extern int xsys_sysctl444(const int *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_connectx447(int s, const void *ep, uint32_t aid, uint32_t flags, const void *iov, uint32_t iovcnt, uint32_t *len, uint32_t *cid);
extern int xsys_listen451(int s, int backlog);
extern int xsys_accept451(int s, void *addr, uint32_t *alen);
extern uint32_t xsys_host_self452(void);
extern int xsys_guarded_pwrite453(int fd, const uint64_t *guard, const void *buf, uint32_t nbyte, uint64_t offset);
extern int xsys_unlink453(const char *path);
extern int xsys_getentropy454(void *buf, uint32_t sz);
extern int xsys_change_fdguard455(int fd, const uint64_t *guard, uint32_t guardflags,
                                 const uint64_t *nguard, uint32_t nguardflags, int *fdflagsp);

static volatile uint32_t g_ctor455 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_bpf_buf[4096];
static uint8_t g_pfk_rx[1024];

__attribute__((constructor))
static void pktapah455_ctor(void) {
	g_ctor455 = xsys_step_order(2u);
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

static uint32_t x_strlen(const char *s) {
	uint32_t n = 0u;
	if (!s) return 0u;
	while (s[n]) n++;
	return n;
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

static inline uint16_t bswap16_455(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint32_t bswap32_455(uint32_t v) {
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

static void wq_pktap_ah_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4550u + slot, 0xd455u ^ (slot << 4));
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

static int if_create455(int s, const char *ifname) {
	struct ifreq32_455 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy455(int s, const char *ifname) {
	struct ifreq32_455 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

static int if_set_up455(int s, const char *ifname) {
	struct ifreq32_455 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags[0] |= 0x1; /* IFF_UP */
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_set_ipv4_455(int s, const char *ifname, uint32_t ip_host, uint32_t bcast_host, uint32_t mask_host) {
	struct in_aliasreq455 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u; ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = bswap32_455(ip_host);
	ifra.ifra_dstaddr.sin_len = 16u; ifra.ifra_dstaddr.sin_family = 2u;
	ifra.ifra_dstaddr.sin_addr = bswap32_455(bcast_host);
	ifra.ifra_mask.sin_len = 16u; ifra.ifra_mask.sin_family = 2u;
	ifra.ifra_mask.sin_addr = bswap32_455(mask_host);
	return xsys_ioctl442(s, 0x8040691au /* SIOCAIFADDR */, &ifra);
}

static void build_sadb_del_ah455(uint8_t *buf, uint32_t seq, uint32_t pid, uint32_t spi_nbo) {
	x_zero(buf, 80u);
	buf[0] = 2u; /* PF_KEY_V2 */
	buf[1] = 4u; /* SADB_DELETE */
	buf[3] = 2u; /* SADB_SATYPE_AH */
	put_u16(buf, 4u, 10u); /* 80 B = 10 x 8 B */
	put_u32(buf, 8u, seq);
	put_u32(buf, 12u, pid);
	put_u16(buf, 16u, 2u);
	put_u16(buf, 18u, 1u); /* SADB_EXT_SA */
	put_u32(buf, 20u, spi_nbo);
	put_u16(buf, 32u, 3u);
	put_u16(buf, 34u, 5u); /* SADB_EXT_ADDRESS_SRC */
	buf[36] = 255u; buf[37] = 32u; buf[40] = 16u; buf[41] = 2u;
	put_u32(buf, 44u, bswap32_455(0x7f000001u));
	put_u16(buf, 56u, 3u);
	put_u16(buf, 58u, 6u); /* SADB_EXT_ADDRESS_DST */
	buf[60] = 255u; buf[61] = 32u; buf[64] = 16u; buf[65] = 2u;
	put_u32(buf, 68u, bswap32_455(0x7f000001u));
}

static int pfk_read_type455(int pfk_s, uint8_t want_type, uint32_t want_seq, int match_seq, uint8_t *dst, uint32_t cap) {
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

static void pfk_drain455(int pfk_s) {
	while (xsys_read(pfk_s, g_pfk_rx, sizeof(g_pfk_rx)) > 0) {}
}

static int sysctl_name2oid455(const char *name, int *oid_out, uint32_t *out_cnt) {
	int qmib[2] = { 0, 3 };
	uint32_t bytes = 12u * 4u;
	if (xsys_sysctl444(qmib, 2u, oid_out, &bytes, name, x_strlen(name)) != 0) return -1;
	if (bytes < 8u || (bytes & 3u) != 0u || bytes > 48u) return -1;
	*out_cnt = bytes >> 2;
	return 0;
}

static int sysctl_byname_i32_455(const char *name, int32_t *out_val) {
	int oid[12];
	uint32_t cnt = 0u, vlen = 4u;
	x_zero(oid, sizeof(oid));
	if (sysctl_name2oid455(name, oid, &cnt) != 0) return -1;
	*out_val = -9999;
	if (xsys_sysctl444(oid, cnt, out_val, &vlen, 0, 0u) != 0 || vlen != 4u) return -1;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor455 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--pktapah-455")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	uint32_t hport = xsys_host_self452();
	if (self_pid <= 2 || tk == 0u || rport == 0u || hport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_pktap_ah_worker, s, 1u) != 0) return 0xd3;
	}

	/* === 1. PF_KEY v2 SADB_REGISTER (7) + RFC 4302 IPsec AH (IPPROTO_AH=51, SADB_SATYPE_AH=2)
	 *        + SADB_DUMP (10) + iptap0 (DLT_PKTAP=149) Process-Attributed Capture === */
	int pfk_s = xsys_socket442(29 /* PF_KEY */, 3 /* SOCK_RAW */, 2 /* PF_KEY_V2 */);
	if (pfk_s < 0) return 0xd4;
	(void)xsys_fcntl442(pfk_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	uint8_t reg_req[16];
	x_zero(reg_req, sizeof(reg_req));
	reg_req[0] = 2u; /* PF_KEY_V2 */
	reg_req[1] = 7u; /* SADB_REGISTER */
	reg_req[3] = 3u; /* SADB_SATYPE_ESP (returns both AUTH & ENCRYPT capability tables) */
	put_u16(reg_req, 4u, 2u); /* 16 B */
	put_u32(reg_req, 8u, 0x45501u);
	put_u32(reg_req, 12u, (uint32_t)self_pid);
	int reg_rn = (xsys_write(pfk_s, reg_req, 16u) == 16) ?
	             pfk_read_type455(pfk_s, 7u, 0x45501u, 1, g_pfk_rx, sizeof(g_pfk_rx)) : -1;
	int seen_sup_auth = 0, seen_sup_enc = 0;
	if (reg_rn >= 32 && g_pfk_rx[2] == 0u) {
		uint32_t off = 16u;
		while (off + 8u <= (uint32_t)reg_rn) {
			uint32_t elen = (uint32_t)get_u16(g_pfk_rx, off) * 8u;
			uint16_t etype = get_u16(g_pfk_rx, off + 2u);
			if (elen < 8u || off + elen > (uint32_t)reg_rn) break;
			if (etype == 14u /* SADB_EXT_SUPPORTED_AUTH */ && elen >= 16u) seen_sup_auth = 1;
			if (etype == 15u /* SADB_EXT_SUPPORTED_ENCRYPT */ && elen >= 16u) seen_sup_enc = 1;
			off += elen;
		}
	}
	if (!seen_sup_auth || !seen_sup_enc) {
		xsys_close(pfk_s);
		return 0xd4;
	}

	uint8_t ah_key[20];
	x_zero(ah_key, sizeof(ah_key));
	if (xsys_getentropy454(ah_key, 20u) != 0) { xsys_close(pfk_s); return 0xd4; }
	uint32_t key_or = 0u;
	for (uint32_t i = 0u; i < 20u; i++) key_or |= (uint32_t)ah_key[i];
	if (key_or == 0u) ah_key[0] = 0xa5u;

	uint32_t spi_nbo = bswap32_455(0x00004551u);
	uint8_t del_buf[80];
	build_sadb_del_ah455(del_buf, 0x45500u, (uint32_t)self_pid, spi_nbo);
	(void)xsys_write(pfk_s, del_buf, 80u);
	pfk_drain455(pfk_s);

	uint8_t add_ah[128];
	x_zero(add_ah, sizeof(add_ah));
	add_ah[0] = 2u; /* PF_KEY_V2 */
	add_ah[1] = 3u; /* SADB_ADD */
	add_ah[3] = 2u; /* SADB_SATYPE_AH */
	put_u16(add_ah, 4u, 16u); /* 128 B = 16 units */
	put_u32(add_ah, 8u, 0x45502u);
	put_u32(add_ah, 12u, (uint32_t)self_pid);
	/* SADB_EXT_SA (+16, 16 B) */
	put_u16(add_ah, 16u, 2u);
	put_u16(add_ah, 18u, 1u);
	put_u32(add_ah, 20u, spi_nbo);
	add_ah[24] = 0u; /* wsize=0 for shared single-host loopback SA */
	add_ah[25] = 1u; /* SADB_SASTATE_MATURE */
	add_ah[26] = 2u; /* SADB_AALG_SHA1HMAC */
	add_ah[27] = 0u; /* SADB_EALG_NONE */
	/* SADB_X_EXT_SA2 (+32, 16 B) */
	put_u16(add_ah, 32u, 2u);
	put_u16(add_ah, 34u, 19u);
	add_ah[36] = 1u; /* IPSEC_MODE_TRANSPORT */
	/* SADB_EXT_ADDRESS_SRC (+48, 24 B): 127.0.0.1/32 */
	put_u16(add_ah, 48u, 3u);
	put_u16(add_ah, 50u, 5u);
	add_ah[52] = 255u; add_ah[53] = 32u; add_ah[56] = 16u; add_ah[57] = 2u;
	put_u32(add_ah, 60u, bswap32_455(0x7f000001u));
	/* SADB_EXT_ADDRESS_DST (+72, 24 B): 127.0.0.1/32 */
	put_u16(add_ah, 72u, 3u);
	put_u16(add_ah, 74u, 6u);
	add_ah[76] = 255u; add_ah[77] = 32u; add_ah[80] = 16u; add_ah[81] = 2u;
	put_u32(add_ah, 84u, bswap32_455(0x7f000001u));
	/* SADB_EXT_KEY_AUTH (+96, 32 B = 4 units): 160-bit HMAC-SHA1 key */
	put_u16(add_ah, 96u, 4u);
	put_u16(add_ah, 98u, 8u);
	put_u16(add_ah, 100u, 160u);
	x_memcpy(add_ah + 104u, ah_key, 20u);

	if (xsys_write(pfk_s, add_ah, 128u) != 128 ||
	    pfk_read_type455(pfk_s, 3u, 0x45502u, 1, g_pfk_rx, sizeof(g_pfk_rx)) < 16 ||
	    g_pfk_rx[2] != 0u) {
		xsys_close(pfk_s);
		return 0xd5;
	}

	/* SADB_DUMP (10) on SADB_SATYPE_AH (2): note RFC 2367 sets sadb_msg_seq=0 on final SA */
	uint8_t dump_req[16];
	x_zero(dump_req, sizeof(dump_req));
	dump_req[0] = 2u;
	dump_req[1] = 10u; /* SADB_DUMP */
	dump_req[3] = 2u;  /* SADB_SATYPE_AH */
	put_u16(dump_req, 4u, 2u);
	put_u32(dump_req, 8u, 0x45503u);
	put_u32(dump_req, 12u, (uint32_t)self_pid);
	int dump_ok = 0;
	if (xsys_write(pfk_s, dump_req, 16u) == 16) {
		for (uint32_t m = 0u; m < 8u; m++) {
			int drn = pfk_read_type455(pfk_s, 10u, 0u, 0, g_pfk_rx, sizeof(g_pfk_rx));
			if (drn < 16 || g_pfk_rx[2] != 0u) break;
			uint32_t off = 16u;
			while (off + 8u <= (uint32_t)drn) {
				uint32_t elen = (uint32_t)get_u16(g_pfk_rx, off) * 8u;
				uint16_t etype = get_u16(g_pfk_rx, off + 2u);
				if (elen < 8u || off + elen > (uint32_t)drn) break;
				if (etype == 1u && elen >= 16u &&
				    get_u32(g_pfk_rx, off + 4u) == spi_nbo &&
				    g_pfk_rx[off + 10u] == 2u /* SHA1HMAC */) {
					dump_ok = 1;
				}
				off += elen;
			}
			if (get_u32(g_pfk_rx, 8u) == 0u) break;
		}
	}
	pfk_drain455(pfk_s);
	if (!dump_ok) {
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd5;
	}

	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) {
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd6;
	}
	if_destroy455(ctl_s, "iptap0");
	if (if_create455(ctl_s, "iptap0") != 0) {
		xsys_close(ctl_s);
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd6;
	}

	int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf_fd < 0) {
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd6;
	}
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint32_t req_blen = 4096u, bpf_dlt = 0u, one = 1u, tap_cnt = 0u;
	struct ifreq32_455 tap_ifr;
	x_zero(&tap_ifr, sizeof(tap_ifr));
	x_strcopy(tap_ifr.ifr_name, "iptap0", 16u);
	struct ifdrv32_455 ifd;
	x_zero(&ifd, sizeof(ifd));
	x_strcopy(ifd.ifd_name, "iptap0", 16u);
	ifd.ifd_cmd = 4u; /* PKTP_CMD_TAP_COUNT */
	ifd.ifd_len = 4u;
	ifd.ifd_data = (uint32_t)&tap_cnt;
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &tap_ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 ||
	    bpf_dlt != 149u /* DLT_PKTAP */ ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0 ||
	    xsys_ioctl442(ctl_s, 0xc01c697bu /* SIOCGDRVSPEC32 */, &ifd) != 0 ||
	    tap_cnt != 1u) {
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd6;
	}

	int rx_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int tx_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (rx_s < 0 || tx_s < 0) {
		if (rx_s >= 0) xsys_close(rx_s);
		if (tx_s >= 0) xsys_close(tx_s);
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd7;
	}
	(void)xsys_fcntl442(rx_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_setsockopt443(rx_s, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);

	struct sockaddr_in455 ah_ep;
	x_zero(&ah_ep, sizeof(ah_ep));
	ah_ep.sin_len = 16u;
	ah_ep.sin_family = 2u;
	ah_ep.sin_port = bswap16_455(14551u);
	ah_ep.sin_addr = bswap32_455(0x7f000001u);

	uint8_t pol_in[24], pol_out[24];
	x_zero(pol_in, sizeof(pol_in));
	put_u16(pol_in, 0u, 3u);   /* 24 B = 3 x 8 B */
	put_u16(pol_in, 2u, 18u);  /* SADB_X_EXT_POLICY */
	put_u16(pol_in, 4u, 2u);   /* IPSEC_POLICY_IPSEC */
	pol_in[6] = 1u;            /* IPSEC_DIR_INBOUND */
	put_u16(pol_in, 16u, 8u);  /* sadb_x_ipsecrequest_len = 8 B */
	put_u16(pol_in, 18u, 51u); /* IPPROTO_AH */
	pol_in[20] = 1u;           /* IPSEC_MODE_TRANSPORT */
	pol_in[21] = 2u;           /* IPSEC_LEVEL_REQUIRE */
	x_memcpy(pol_out, pol_in, 24u);
	pol_out[6] = 2u;           /* IPSEC_DIR_OUTBOUND */

	if (xsys_bind442(rx_s, &ah_ep, 16u) != 0 ||
	    xsys_setsockopt443(rx_s, 0 /* IPPROTO_IP */, 21 /* IP_IPSEC_POLICY */, pol_in, 24u) != 0 ||
	    xsys_setsockopt443(tx_s, 0 /* IPPROTO_IP */, 21 /* IP_IPSEC_POLICY */, pol_out, 24u) != 0) {
		xsys_close(tx_s);
		xsys_close(rx_s);
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, del_buf, 80u);
		xsys_close(pfk_s);
		return 0xd7;
	}

	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	const char *ah_msg = "AH455_RFC4302_HMAC_OK!"; /* 22 B */
	int ah_rx_ok = 0;
	if (xsys_sendto442(tx_s, ah_msg, 22u, 0, &ah_ep, 16u) == 22) {
		uint8_t rx_buf[64];
		struct sockaddr_in455 from_ep;
		for (uint32_t att = 0u; att < 256u; att++) {
			x_zero(rx_buf, sizeof(rx_buf));
			x_zero(&from_ep, sizeof(from_ep));
			uint32_t flen = sizeof(from_ep);
			int rn = xsys_recvfrom442(rx_s, rx_buf, sizeof(rx_buf), 0, &from_ep, &flen);
			if (rn == 22 && x_memeq(rx_buf, ah_msg, 22u)) { ah_rx_ok = 1; break; }
			xsys_swtch_pri();
		}
	}
	xsys_close(tx_s);
	xsys_close(rx_s);

	uint32_t ah_wire_len = 0u;
	int ah_tap_ok = 0;
	if (ah_rx_ok) {
		x_zero(g_bpf_buf, sizeof(g_bpf_buf));
		int brn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
		if (brn > 220) {
			uint32_t boff = 0u;
			while (boff + 18u <= (uint32_t)brn) {
				uint32_t caplen = get_u32(g_bpf_buf, boff + 8u);
				uint16_t hdrlen = get_u16(g_bpf_buf, boff + 16u);
				if (hdrlen < 18u || boff + (uint32_t)hdrlen + caplen > (uint32_t)brn) break;
				const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
				if (caplen >= 230u && get_u32(pkt, 0u) == 156u /* sizeof(pktap_header) */ &&
				    get_u32(pkt, 4u) == 1u /* PTH_TYPE_PACKET */) {
					const uint8_t *ip = pkt + 160u; /* 156 B pktap_header + 4 B AF_INET */
					uint32_t ihl = (uint32_t)(ip[0] & 0x0fu) * 4u;
					if ((ip[0] >> 4) == 4u && ihl == 20u && ip[9] == 51u /* IPPROTO_AH */) {
						const uint8_t *ah = ip + 20u;
						uint32_t ah_bytes = ((uint32_t)ah[1] + 2u) * 4u;
						uint32_t icv_or = 0u;
						for (uint32_t k = 12u; k < 24u; k++) icv_or |= (uint32_t)ah[k];
						if (get_u32(pkt, 52u) == (uint32_t)self_pid &&
						    x_memeq(pkt + 56u, "pktap_ah455", 11u) &&
						    ah[0] == 17u /* IPPROTO_UDP */ && ah_bytes == 24u &&
						    get_u32(ah, 4u) == spi_nbo &&
						    bswap32_455(get_u32(ah, 8u)) >= 1u &&
						    icv_or != 0u &&
						    x_memeq(ah + 24u + 8u, ah_msg, 22u)) {
							ah_tap_ok = 1;
							ah_wire_len = caplen - 160u;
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

	build_sadb_del_ah455(del_buf, 0x45509u, (uint32_t)self_pid, spi_nbo);
	(void)xsys_write(pfk_s, del_buf, 80u);
	pfk_drain455(pfk_s);
	xsys_close(pfk_s);
	if (!ah_rx_ok || !ah_tap_ok || ah_wire_len < 72u) {
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		return 0xd8;
	}

	/* === 2A. Apple Multipath TCP (AF_MULTIPATH=39, SOCK_STREAM=1, RFC 8684 TCPOPT_MULTIPATH=30
	 *         MP_CAPABLE SYN on iptap0 + Bidirectional Stream Fallback Exchange) === */
	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	int srv_s = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 0);
	int mp_s = xsys_socket442(39 /* AF_MULTIPATH */, 1 /* SOCK_STREAM */, 0);
	if (srv_s < 0 || mp_s < 0) {
		if (srv_s >= 0) xsys_close(srv_s);
		if (mp_s >= 0) xsys_close(mp_s);
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		return 0xd9;
	}
	(void)xsys_setsockopt443(srv_s, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
	(void)xsys_fcntl442(srv_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_fcntl442(mp_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct sockaddr_in455 mp_sin;
	x_zero(&mp_sin, sizeof(mp_sin));
	mp_sin.sin_len = 16u;
	mp_sin.sin_family = 2u;
	mp_sin.sin_port = bswap16_455(14552u);
	mp_sin.sin_addr = bswap32_455(0x7f000001u);

	if (xsys_bind442(srv_s, &mp_sin, 16u) != 0 || xsys_listen451(srv_s, 4) != 0) {
		xsys_close(mp_s);
		xsys_close(srv_s);
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		return 0xd9;
	}

	struct sa_endpoints32_455 mp_ep;
	x_zero(&mp_ep, sizeof(mp_ep));
	mp_ep.sae_dstaddr = (uint32_t)&mp_sin;
	mp_ep.sae_dstaddrlen = 16u;
	uint32_t mp_cid = 0u;
	int cx_rc = xsys_connectx447(mp_s, &mp_ep, 0u /* SAE_ASSOCID_ANY */, 0u, 0, 0u, 0, &mp_cid);
	if (cx_rc != 0 && cx_rc != -36 /* -EINPROGRESS */) {
		xsys_close(mp_s);
		xsys_close(srv_s);
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		return 0xd9;
	}

	int acc_s = -1;
	for (uint32_t att = 0u; att < 2048u; att++) {
		acc_s = xsys_accept451(srv_s, 0, 0);
		if (acc_s >= 0) break;
		xsys_swtch_pri();
	}
	if (acc_s < 0) {
		xsys_close(mp_s);
		xsys_close(srv_s);
		xsys_close(bpf_fd);
		if_destroy455(ctl_s, "iptap0");
		xsys_close(ctl_s);
		return 0xd9;
	}
	(void)xsys_fcntl442(acc_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	const char *mp_c2s = "MPTCP455_SUBFLOW_OK!"; /* 20 B */
	const char *mp_s2c = "MPTCP455_ACK_SERVER!"; /* 20 B */
	int c_written = 0;
	for (uint32_t att = 0u; att < 2048u && c_written < 20; att++) {
		int wn = xsys_write(mp_s, mp_c2s + c_written, (uint32_t)(20 - c_written));
		if (wn > 0) c_written += wn;
		xsys_swtch_pri();
	}
	uint8_t s_rx[24], c_rx[24];
	x_zero(s_rx, sizeof(s_rx));
	x_zero(c_rx, sizeof(c_rx));
	int s_read = 0;
	for (uint32_t att = 0u; att < 2048u && s_read < 20; att++) {
		int rn = xsys_read(acc_s, s_rx + s_read, (uint32_t)(20 - s_read));
		if (rn > 0) s_read += rn;
		xsys_swtch_pri();
	}
	int s_written = (s_read == 20) ? xsys_write(acc_s, mp_s2c, 20u) : -1;
	int c_read = 0;
	for (uint32_t att = 0u; att < 2048u && s_written == 20 && c_read < 20; att++) {
		int rn = xsys_read(mp_s, c_rx + c_read, (uint32_t)(20 - c_read));
		if (rn > 0) c_read += rn;
		xsys_swtch_pri();
	}

	int seen_mptcp_opt30 = 0;
	for (uint32_t rd_round = 0u; rd_round < 8u && !seen_mptcp_opt30; rd_round++) {
		x_zero(g_bpf_buf, sizeof(g_bpf_buf));
		int brn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
		if (brn <= 0) break;
		uint32_t boff = 0u;
		while (boff + 18u <= (uint32_t)brn) {
			uint32_t caplen = get_u32(g_bpf_buf, boff + 8u);
			uint16_t hdrlen = get_u16(g_bpf_buf, boff + 16u);
			if (hdrlen < 18u || boff + (uint32_t)hdrlen + caplen > (uint32_t)brn) break;
			const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
			if (caplen >= 204u && get_u32(pkt, 0u) == 156u) {
				const uint8_t *ip = pkt + 160u;
				uint32_t ihl = (uint32_t)(ip[0] & 0x0fu) * 4u;
				if ((ip[0] >> 4) == 4u && ihl == 20u && ip[9] == 6u /* IPPROTO_TCP */) {
					const uint8_t *tcp = ip + 20u;
					uint32_t thl = ((uint32_t)(tcp[12] >> 4) & 0x0fu) * 4u;
					if (bswap16_455(get_u16(tcp, 2u)) == 14552u && thl > 20u && 180u + thl <= caplen) {
						uint32_t o = 20u;
						while (o < thl) {
							uint8_t kind = tcp[o];
							if (kind == 0u) break;
							if (kind == 1u) { o++; continue; }
							if (o + 2u > thl) break;
							uint8_t olen = tcp[o + 1u];
							if (olen < 2u || o + olen > thl) break;
							if (kind == 30u /* TCPOPT_MULTIPATH */ && olen >= 4u) {
								seen_mptcp_opt30 = 1;
								break;
							}
							o += olen;
						}
					}
				}
			}
			uint32_t adv = ((uint32_t)hdrlen + caplen + 3u) & ~3u;
			if (adv == 0u) break;
			boff += adv;
		}
	}

	xsys_close(acc_s);
	xsys_close(mp_s);
	xsys_close(srv_s);
	xsys_close(bpf_fd);
	if_destroy455(ctl_s, "iptap0");

	if (c_written != 20 || s_read != 20 || !x_memeq(s_rx, mp_c2s, 20u) ||
	    s_written != 20 || c_read != 20 || !x_memeq(c_rx, mp_s2c, 20u) ||
	    !seen_mptcp_opt30) {
		xsys_close(ctl_s);
		return 0xda;
	}

	/* === 2B. pktap0 (DLT_PKTAP=149, PKTP_CMD_FILTER_SET/GET/TAP_COUNT) over feth0 <-> feth1 === */
	if_destroy455(ctl_s, "pktap0");
	if_destroy455(ctl_s, "feth0");
	if_destroy455(ctl_s, "feth1");
	if (if_create455(ctl_s, "feth0") != 0 || if_create455(ctl_s, "feth1") != 0) {
		if_destroy455(ctl_s, "feth0");
		if_destroy455(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdb;
	}
	struct if_fake_req455 freq;
	x_zero(&freq, sizeof(freq));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
	x_zero(&ifd, sizeof(ifd));
	x_strcopy(ifd.ifd_name, "feth0", 16u);
	ifd.ifd_cmd = 1u; /* IF_FAKE_S_CMD_SET_PEER */
	ifd.ifd_len = sizeof(freq);
	ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) != 0 ||
	    if_set_up455(ctl_s, "feth0") != 0 || if_set_up455(ctl_s, "feth1") != 0 ||
	    if_set_ipv4_455(ctl_s, "feth0", 0x0a370001u, 0x0a3700ffu, 0xffffff00u) != 0 ||
	    if_set_ipv4_455(ctl_s, "feth1", 0x0a370002u, 0x0a3700ffu, 0xffffff00u) != 0 ||
	    if_create455(ctl_s, "pktap0") != 0) {
		if_destroy455(ctl_s, "pktap0");
		if_destroy455(ctl_s, "feth0");
		if_destroy455(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdb;
	}

	struct pktap_filter455 flt_set[8], flt_get[8];
	x_zero(flt_set, sizeof(flt_set));
	x_zero(flt_get, sizeof(flt_get));
	flt_set[0].filter_op = 1u;    /* PKTAP_FILTER_OP_PASS */
	flt_set[0].filter_param = 2u; /* PKTAP_FILTER_PARAM_IF_NAME */
	x_strcopy(flt_set[0].filter_ifname, "feth0", 24u);

	x_zero(&ifd, sizeof(ifd));
	x_strcopy(ifd.ifd_name, "pktap0", 16u);
	ifd.ifd_cmd = 3u; /* PKTP_CMD_FILTER_SET */
	ifd.ifd_len = sizeof(flt_set); /* 256 B */
	ifd.ifd_data = (uint32_t)flt_set;
	int fs_rc = xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd);

	ifd.ifd_cmd = 1u; /* PKTP_CMD_FILTER_GET */
	ifd.ifd_len = sizeof(flt_get);
	ifd.ifd_data = (uint32_t)flt_get;
	int fg_rc = (fs_rc == 0) ? xsys_ioctl442(ctl_s, 0xc01c697bu /* SIOCGDRVSPEC32 */, &ifd) : -1;
	if (fg_rc != 0 || flt_get[0].filter_op != 1u || flt_get[0].filter_param != 2u ||
	    !x_streq(flt_get[0].filter_ifname, "feth0") || flt_get[1].filter_op != 0u) {
		if_destroy455(ctl_s, "pktap0");
		if_destroy455(ctl_s, "feth0");
		if_destroy455(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdb;
	}

	int bpf2 = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf2 < 0) {
		if_destroy455(ctl_s, "pktap0");
		if_destroy455(ctl_s, "feth0");
		if_destroy455(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdb;
	}
	(void)xsys_fcntl442(bpf2, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	req_blen = 4096u; bpf_dlt = 0u; tap_cnt = 0u;
	x_zero(&tap_ifr, sizeof(tap_ifr));
	x_strcopy(tap_ifr.ifr_name, "pktap0", 16u);
	ifd.ifd_cmd = 4u; /* PKTP_CMD_TAP_COUNT */
	ifd.ifd_len = 4u;
	ifd.ifd_data = (uint32_t)&tap_cnt;
	if (xsys_ioctl442(bpf2, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf2, 0x8020426cu /* BIOCSETIF */, &tap_ifr) != 0 ||
	    xsys_ioctl442(bpf2, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 ||
	    bpf_dlt != 149u /* DLT_PKTAP */ ||
	    xsys_ioctl442(bpf2, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf2, 0x80044277u /* BIOCSSEESENT */, &one) != 0 ||
	    xsys_ioctl442(ctl_s, 0xc01c697bu /* SIOCGDRVSPEC32 */, &ifd) != 0 ||
	    tap_cnt != 1u) {
		xsys_close(bpf2);
		if_destroy455(ctl_s, "pktap0");
		if_destroy455(ctl_s, "feth0");
		if_destroy455(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdb;
	}

	(void)xsys_ioctl442(bpf2, 0x20004268u /* BIOCFLUSH */, 0);
	int mc_tx = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	uint32_t mc_if = bswap32_455(0x0a370001u); /* 10.55.0.1 on feth0 */
	uint8_t ttl1 = 1u, loop0 = 0u;
	struct sockaddr_in455 mc_dst;
	x_zero(&mc_dst, sizeof(mc_dst));
	mc_dst.sin_len = 16u;
	mc_dst.sin_family = 2u;
	mc_dst.sin_port = bswap16_455(14553u);
	mc_dst.sin_addr = bswap32_455(0xeffc0455u); /* 239.252.4.85 */

	const char *pk_msg = "PKTAP455_FETH0_DLIL_OK!"; /* 23 B */
	int mc_sent = -1;
	if (mc_tx >= 0 &&
	    xsys_setsockopt443(mc_tx, 0 /* IPPROTO_IP */, 9 /* IP_MULTICAST_IF */, &mc_if, 4u) == 0 &&
	    xsys_setsockopt443(mc_tx, 0, 10 /* IP_MULTICAST_TTL */, &ttl1, 1u) == 0 &&
	    xsys_setsockopt443(mc_tx, 0, 11 /* IP_MULTICAST_LOOP */, &loop0, 1u) == 0) {
		mc_sent = xsys_sendto442(mc_tx, pk_msg, 23u, 0, &mc_dst, 16u);
	}
	if (mc_tx >= 0) xsys_close(mc_tx);
	for (uint32_t y = 0u; y < 16u; y++) xsys_swtch_pri();

	uint32_t pktap_len = 0u;
	int pktap_ok = 0, seen_feth1 = 0;
	if (mc_sent == 23) {
		x_zero(g_bpf_buf, sizeof(g_bpf_buf));
		int brn = xsys_read(bpf2, g_bpf_buf, sizeof(g_bpf_buf));
		if (brn > 200) {
			uint32_t boff = 0u;
			while (boff + 18u <= (uint32_t)brn) {
				uint32_t caplen = get_u32(g_bpf_buf, boff + 8u);
				uint16_t hdrlen = get_u16(g_bpf_buf, boff + 16u);
				if (hdrlen < 18u || boff + (uint32_t)hdrlen + caplen > (uint32_t)brn) break;
				const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
				if (caplen >= 210u && get_u32(pkt, 0u) == 156u) {
					if (x_streq((const char *)(pkt + 12u), "feth1")) seen_feth1 = 1;
					if (get_u32(pkt, 8u) == 1u /* DLT_EN10MB */ &&
					    x_streq((const char *)(pkt + 12u), "feth0") &&
					    get_u32(pkt, 52u) == (uint32_t)self_pid &&
					    x_memeq(pkt + 56u, "pktap_ah455", 11u) &&
					    x_memeq(pkt + 156u + 14u + 20u + 8u, pk_msg, 23u)) {
						pktap_ok = 1;
						pktap_len = caplen;
					}
				}
				uint32_t adv = ((uint32_t)hdrlen + caplen + 3u) & ~3u;
				if (adv == 0u) break;
				boff += adv;
			}
		}
	}
	xsys_close(bpf2);
	if_destroy455(ctl_s, "pktap0");
	if_destroy455(ctl_s, "feth0");
	if_destroy455(ctl_s, "feth1");
	xsys_close(ctl_s);
	if (!pktap_ok || seen_feth1 || pktap_len < 210u) return 0xdc;

	/* === 3. Mach host_statistics64 (MIG 219->319 HOST_VM_INFO64=4),
	 *        task_threads (MIG 3402->3502 OOL_PORTS) & thread_info (MIG 3612->3712) === */
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} hs_req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		uint32_t data[256];
		uint8_t tr[64];
	} hs_rep;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
	} tt_req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ports_addr;
		uint32_t ports_cnt;
		uint8_t dealloc, copy, disp, type;
		uint8_t ndr[8];
		uint32_t act_cnt;
		uint8_t tr[64];
	} tt_rep;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} ti_req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		uint32_t out[32];
		uint8_t tr[64];
	} ti_rep;
	#pragma pack(pop)

	x_zero(&hs_req, sizeof(hs_req));
	hs_req.bits = 19u | (21u << 8);
	hs_req.size = sizeof(hs_req);
	hs_req.remote = hport;
	hs_req.local = rport;
	hs_req.id = 219; /* host_statistics64 */
	hs_req.ndr[4] = 1u;
	hs_req.flavor = 4; /* HOST_VM_INFO64 */
	hs_req.cnt = 38u;  /* HOST_VM_INFO64_COUNT */
	x_zero(&hs_rep, sizeof(hs_rep));
	if (xsys_mach_msg(&hs_req, 1u, sizeof(hs_req), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&hs_rep, 0x102u, 0u, sizeof(hs_rep), rport, 5000u) != 0 ||
	    hs_rep.id != 319 || hs_rep.ret != 0 || hs_rep.cnt < 38u) {
		xsys_mach_port_dealloc(tk, hport);
		xsys_mach_port_dealloc(tk, rport);
		return 0xdd;
	}
	uint32_t vm_free = hs_rep.data[0];
	uint32_t vm_active = hs_rep.data[1];
	uint32_t vm_inactive = hs_rep.data[2];
	uint32_t vm_wire = hs_rep.data[3];
	uint32_t vm_ext_pg = hs_rep.data[34];
	uint32_t vm_int_pg = hs_rep.data[35];
	if (vm_free < 10000u || vm_wire < 4000u || (vm_active + vm_inactive) == 0u || (vm_ext_pg + vm_int_pg) == 0u) {
		xsys_mach_port_dealloc(tk, hport);
		xsys_mach_port_dealloc(tk, rport);
		return 0xdd;
	}

	/* Also query HOST_EXTMOD_INFO64 (5, 12 ints = 6 x int64_t) via host_statistics64 (MIG 219->319) */
	hs_req.flavor = 5; /* HOST_EXTMOD_INFO64 */
	hs_req.cnt = 12u;  /* HOST_EXTMOD_INFO64_COUNT */
	x_zero(&hs_rep, sizeof(hs_rep));
	if (xsys_mach_msg(&hs_req, 1u, sizeof(hs_req), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&hs_rep, 0x102u, 0u, sizeof(hs_rep), rport, 5000u) != 0 ||
	    hs_rep.id != 319 || hs_rep.ret != 0 || hs_rep.cnt != 12u ||
	    get_u64((const uint8_t *)hs_rep.data, 0u) < 1ull /* task_for_pid_count */ ||
	    get_u64((const uint8_t *)hs_rep.data, 32u) < 1ull /* thread_set_state_count */) {
		xsys_mach_port_dealloc(tk, hport);
		xsys_mach_port_dealloc(tk, rport);
		return 0xdd;
	}

	x_zero(&tt_req, sizeof(tt_req));
	tt_req.bits = 19u | (21u << 8);
	tt_req.size = sizeof(tt_req);
	tt_req.remote = tk;
	tt_req.local = rport;
	tt_req.id = 3402; /* task_threads */
	x_zero(&tt_rep, sizeof(tt_rep));
	if (xsys_mach_msg(&tt_req, 1u, sizeof(tt_req), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&tt_rep, 0x102u, 0u, sizeof(tt_rep), rport, 5000u) != 0 ||
	    tt_rep.id != 3502 || (tt_rep.bits & 0x80000000u) == 0u ||
	    tt_rep.desc_cnt != 1u || tt_rep.type != 2u /* MACH_MSG_OOL_PORTS_DESCRIPTOR */ ||
	    tt_rep.ports_addr == 0u || tt_rep.act_cnt < 1u || tt_rep.ports_cnt != tt_rep.act_cnt) {
		xsys_mach_port_dealloc(tk, hport);
		xsys_mach_port_dealloc(tk, rport);
		return 0xde;
	}

	uint32_t thr_cnt = tt_rep.act_cnt;
	const uint32_t *tports = (const uint32_t *)tt_rep.ports_addr;
	uint32_t t0 = tports[0];
	int thr_info_ok = 0;
	if (t0 != 0u) {
		x_zero(&ti_req, sizeof(ti_req));
		ti_req.bits = 19u | (21u << 8);
		ti_req.size = sizeof(ti_req);
		ti_req.remote = t0;
		ti_req.local = rport;
		ti_req.id = 3612; /* thread_info */
		ti_req.ndr[4] = 1u;
		ti_req.flavor = 3; /* THREAD_BASIC_INFO */
		ti_req.cnt = 10u;
		x_zero(&ti_rep, sizeof(ti_rep));
		int b_ok = (xsys_mach_msg(&ti_req, 1u, sizeof(ti_req), 0u, 0u, 0u) == 0 &&
		            xsys_mach_msg(&ti_rep, 0x102u, 0u, sizeof(ti_rep), rport, 5000u) == 0 &&
		            ti_rep.id == 3712 && ti_rep.ret == 0 && ti_rep.cnt >= 10u &&
		            ti_rep.out[6] >= 1u && ti_rep.out[6] <= 5u);

		ti_req.flavor = 4; /* THREAD_IDENTIFIER_INFO */
		ti_req.cnt = 6u;
		x_zero(&ti_rep, sizeof(ti_rep));
		int id_ok = (b_ok &&
		             xsys_mach_msg(&ti_req, 1u, sizeof(ti_req), 0u, 0u, 0u) == 0 &&
		             xsys_mach_msg(&ti_rep, 0x102u, 0u, sizeof(ti_rep), rport, 5000u) == 0 &&
		             ti_rep.id == 3712 && ti_rep.ret == 0 && ti_rep.cnt >= 4u &&
		             get_u64((const uint8_t *)ti_rep.out, 0u) != 0ull);
		thr_info_ok = id_ok;
	}
	for (uint32_t i = 0u; i < thr_cnt; i++) {
		if (tports[i] != 0u) xsys_mach_port_dealloc(tk, tports[i]);
	}
	(void)xsys_vm_deallocate(tk, tt_rep.ports_addr, thr_cnt * 4u);
	xsys_mach_port_dealloc(tk, hport);
	xsys_mach_port_dealloc(tk, rport);
	if (!thr_info_ok) return 0xdf;

	/* === 4. Darwin Dynamic FD Guard Promotion & Atomic Guard Rotation (SYS_change_fdguard_np 444) === */
	(void)xsys_unlink453("/tmp/fdg455.dat");
	int gfd = xsys_open("/tmp/fdg455.dat", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0600u);
	if (gfd < 0) return 0xe0;
	if (xsys_write(gfd, "UNGUARDED_HDR:", 14u) != 14) {
		xsys_close(gfd);
		(void)xsys_unlink453("/tmp/fdg455.dat");
		return 0xe0;
	}
	uint64_t g1 = 0x4550111122223333ull;
	uint64_t g2 = 0x4550aaaabbbbccccull;
	uint64_t g_bad = 0x4550deadbeef0001ull;
	int fl_before = 0, fl_rot = 0;
	if (xsys_change_fdguard455(gfd, 0, 0u, &g1, 0x3u /* GUARD_CLOSE|GUARD_DUP */, &fl_before) != 0) {
		xsys_close(gfd);
		(void)xsys_unlink453("/tmp/fdg455.dat");
		return 0xe0;
	}
	/* Mismatched old guard must fail with -EPERM (-1) without raising EXC_GUARD */
	int bad_rot = xsys_change_fdguard455(gfd, &g_bad, 0x3u, &g2, 0x13u, 0);
	int ok_rot = xsys_change_fdguard455(gfd, &g1, 0x3u, &g2, 0x13u /* GUARD_CLOSE|GUARD_DUP|GUARD_WRITE */, &fl_rot);
	if (bad_rot != -1 /* -EPERM */ || ok_rot != 0 || (fl_rot & 1 /* FD_CLOEXEC */) == 0) {
		(void)xsys_guarded_close(gfd, (ok_rot == 0) ? &g2 : &g1);
		(void)xsys_unlink453("/tmp/fdg455.dat");
		return 0xe0;
	}
	int gpw_n = xsys_guarded_pwrite453(gfd, &g2, "ROTATED455_OK!", 14u, 14ull);
	uint8_t grd[32];
	x_zero(grd, sizeof(grd));
	struct iovec32_455 riov = { (uint32_t)grd, 28u };
	int grd_n = (gpw_n == 14) ? xsys_preadv(gfd, &riov, 1, 0ull) : -1;
	int gcl_rc = xsys_guarded_close(gfd, &g2);
	int gul_rc = xsys_unlink453("/tmp/fdg455.dat");
	if (gpw_n != 14 || grd_n != 28 || !x_memeq(grd, "UNGUARDED_HDR:ROTATED455_OK!", 28u) ||
	    gcl_rc != 0 || gul_rc != 0) {
		return 0xe0;
	}

	/* === 5. Darwin Dynamic sysctl Name-to-OID MIB Resolver ([0, 3] CTL_SYSCTL_NAME2OID) === */
	int ost_oid[12];
	uint32_t ost_cnt = 0u, ost_len = 16u;
	char ost_str[16];
	x_zero(ost_oid, sizeof(ost_oid));
	x_zero(ost_str, sizeof(ost_str));
	int32_t sc_ncpu = 0, sc_mptcp = 0, sc_pktap_taps = -1;
	if (sysctl_name2oid455("kern.ostype", ost_oid, &ost_cnt) != 0 ||
	    ost_cnt != 2u || ost_oid[0] != 1 || ost_oid[1] != 1 ||
	    xsys_sysctl444(ost_oid, ost_cnt, ost_str, &ost_len, 0, 0u) != 0 ||
	    !x_streq(ost_str, "Darwin") ||
	    sysctl_byname_i32_455("hw.ncpu", &sc_ncpu) != 0 || sc_ncpu != 4 ||
	    sysctl_byname_i32_455("net.inet.mptcp.enable", &sc_mptcp) != 0 || sc_mptcp != 1 ||
	    sysctl_byname_i32_455("net.link.pktap.total_tap_count", &sc_pktap_taps) != 0 || sc_pktap_taps != 0) {
		return 0xe1;
	}

	/* === 6. Join 4-Core GCD Workqueue + dlclose + ST7789 Emerald-Mint Band 276..300 (0x07f0) + XPC1 bplist00 === */
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xe6;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe6;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(276u, 300u, 0x07f0u /* Emerald-Mint */, &fb_hash) != 0 || fb_hash == 0u) return 0xe7;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xe8;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4550beefu, 0u, &gport) != 0 || gport == 0u) return 0xe8;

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
	reg_msg.id = 0x4551;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe8;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe8;
	if (req_msg.id != 0x4552 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe8;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 8u || !x_memeq(op_ptr, "pktap_ah", 8u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe8;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe9;
	struct xcf_kv455 rep_kvs[5] = {
		{ "ah_wire_len", 1u, (uint64_t)ah_wire_len, 0,       0u },
		{ "pktap_len",   1u, (uint64_t)pktap_len,   0,       0u },
		{ "status",      2u, 0ull,                  "PA455", 5u },
		{ "thr_cnt",     1u, (uint64_t)thr_cnt,     0,       0u },
		{ "wq_xor",      1u, (uint64_t)g_plug_xor,  0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe9;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4553;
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
	if (xsys_mach_msg(&ack_msg, 0x102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 || ack_msg.id != 0x4554) return 0xe9;

	(void)xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4550beefu, 0u);
	xsys_mach_port_dealloc(tk, bs_port);
	return 0x84;
}
