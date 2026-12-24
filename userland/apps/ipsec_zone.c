/*
 * Milestone #454: userland/apps/ipsec_zone.c (/tmp/ipsec_zone454, armv7k MH_PIE, 0 blx, exit 0x83)
 * 1. Kernel Cryptographic Entropy Syscall (SYS_getentropy = 500, 256 B cap -EINVAL & 36 B AES-128 + HMAC-SHA1 keygen)
 * 2. RFC 2367 PF_KEY v2 (PF_KEY=29, PF_KEY_V2=2) SADB_ADD/SADB_GET/SADB_DELETE + Live In-Kernel FIPS-197 AES-128-CBC &
 *    RFC-2104 HMAC-SHA1-96 IPsec ESP (IPPROTO_ESP=50) Transport Transit + /dev/bpf0 Wire Ciphertext Audit
 * 3. Apple Virtual IPsec Tunnel Interface ("com.apple.net.ipsec_control" -> ipsec0, IPSEC_OPT_IFNAME/EXT_IFDATA_STATS)
 * 4. Mach host_lockgroup_info (MIG 218 -> 318 OOL: "sadb" & "ipsec") & mach_zone_info (MIG 220 -> 320 Dual-OOL)
 * 5. Darwin Per-Thread Working Directory Isolation (SYS___pthread_chdir=348 & SYS___pthread_fchdir=349, fd=-1 reset)
 * 6. 4-Core GCD Workqueue + dlclose + ST7789 Royal-Gold Band 252..276 (0xfe60) + XPC1 CoW OOL bplist00 (status="IZ454")
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv454 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in454 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct sockaddr_ctl454 {
	uint8_t sc_len;
	uint8_t sc_family;
	uint16_t ss_sysaddr;
	uint32_t sc_id;
	uint32_t sc_unit;
	uint32_t sc_reserved[5];
};

struct ifreq32_454 {
	char ifr_name[16];
	union {
		struct sockaddr_in454 ifru_addr;
		int16_t ifru_flags[2];
		uint32_t ifru_data;
	} ifr_ifru;
};

struct ipsec_stats_param454 {
	uint64_t utsp_packets;
	uint64_t utsp_bytes;
	uint64_t utsp_errors;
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

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern uint32_t xsys_host_self452(void);
extern int xsys_unlink453(const char *path);

extern int xsys_mkdir454(const char *path, int mode);
extern int xsys_rmdir454(const char *path);
extern int xsys_pthread_chdir454(const char *path);
extern int xsys_pthread_fchdir454(int fd);
extern int xsys_getentropy454(void *buf, uint32_t sz);

static volatile uint32_t g_ctor454 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_bpf_buf[4096];
static uint8_t g_pfk_rx[512];
static uint8_t g_ent_big[260];

__attribute__((constructor))
static void ipseczone454_ctor(void) {
	g_ctor454 = xsys_step_order(2u);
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

static inline uint16_t bswap16_454(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint32_t bswap32_454(uint32_t v) {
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

static void wq_ipsec_zone_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4540u + slot, 0xd454u ^ (slot << 4));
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

static void build_sadb_gd454(uint8_t *buf, uint8_t msg_type, uint32_t seq, uint32_t pid, uint32_t spi_nbo) {
	x_zero(buf, 80u);
	buf[0] = 2u; /* PF_KEY_V2 */
	buf[1] = msg_type;
	buf[3] = 3u; /* SADB_SATYPE_ESP */
	put_u16(buf, 4u, 10u); /* 80 B = 10 x 8 B */
	put_u32(buf, 8u, seq);
	put_u32(buf, 12u, pid);
	/* SADB_EXT_SA (+16, 16 B = 2 units) */
	put_u16(buf, 16u, 2u);
	put_u16(buf, 18u, 1u);
	put_u32(buf, 20u, spi_nbo);
	/* SADB_EXT_ADDRESS_SRC (+32, 24 B = 3 units): 127.0.0.1/32 */
	put_u16(buf, 32u, 3u);
	put_u16(buf, 34u, 5u);
	buf[36] = 255u; /* IPSEC_ULPROTO_ANY */
	buf[37] = 32u;
	buf[40] = 16u;
	buf[41] = 2u; /* AF_INET */
	put_u32(buf, 44u, bswap32_454(0x7f000001u));
	/* SADB_EXT_ADDRESS_DST (+56, 24 B = 3 units): 127.0.0.1/32 */
	put_u16(buf, 56u, 3u);
	put_u16(buf, 58u, 6u);
	buf[60] = 255u;
	buf[61] = 32u;
	buf[64] = 16u;
	buf[65] = 2u;
	put_u32(buf, 68u, bswap32_454(0x7f000001u));
}

static int pfk_read_seq454(int pfk_s, uint32_t want_seq, uint8_t *dst, uint32_t cap) {
	for (uint32_t att = 0u; att < 64u; att++) {
		x_zero(dst, cap);
		int rn = xsys_read(pfk_s, dst, cap);
		if (rn >= 16 && dst[0] == 2u && get_u32(dst, 8u) == want_seq) {
			return rn;
		}
		xsys_swtch_pri();
	}
	return -1;
}

int main(int argc, char **argv) {
	if (g_ctor454 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--ipseczone-454")) return 0xd2;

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
		if (xsys_dispatch_async_f((uint32_t)&wq_ipsec_zone_worker, s, 1u) != 0) return 0xd3;
	}

	/* === 1. SYS_getentropy (500): 256-Byte Cap Enforcement (-EINVAL) & Live 36-Byte Key Material === */
	x_zero(g_ent_big, sizeof(g_ent_big));
	if (xsys_getentropy454(g_ent_big, 257u) != -22 /* -EINVAL */) return 0xd4;

	uint8_t key_mat[36], key_mat2[36];
	x_zero(key_mat, sizeof(key_mat));
	x_zero(key_mat2, sizeof(key_mat2));
	if (xsys_getentropy454(key_mat, 36u) != 0 || xsys_getentropy454(key_mat2, 36u) != 0) return 0xd4;
	uint32_t nz_or = 0u;
	for (uint32_t i = 0u; i < 36u; i++) nz_or |= (uint32_t)key_mat[i];
	if (nz_or == 0u || x_memeq(key_mat, key_mat2, 36u)) return 0xd4;

	/* === 2. RFC 2367 PF_KEY v2 (PF_KEY=29) SADB Lifecycle + FIPS-197 AES-128-CBC / HMAC-SHA1-96 ESP === */
	int pfk_s = xsys_socket442(29 /* PF_KEY */, 3 /* SOCK_RAW */, 2 /* PF_KEY_V2 */);
	if (pfk_s < 0) return 0xd5;
	(void)xsys_fcntl442(pfk_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	uint32_t spi_nbo = bswap32_454(0x00004541u);
	uint8_t gd_buf[80];
	build_sadb_gd454(gd_buf, 4u /* SADB_DELETE */, 0x4540u, (uint32_t)self_pid, spi_nbo);
	(void)xsys_write(pfk_s, gd_buf, 80u);
	(void)xsys_read(pfk_s, g_pfk_rx, sizeof(g_pfk_rx));

	uint8_t add_buf[152];
	x_zero(add_buf, sizeof(add_buf));
	/* sadb_msg (+0, 16 B = 2 units) */
	add_buf[0] = 2u; /* PF_KEY_V2 */
	add_buf[1] = 3u; /* SADB_ADD */
	add_buf[3] = 3u; /* SADB_SATYPE_ESP */
	put_u16(add_buf, 4u, 19u); /* 152 B = 19 units */
	put_u32(add_buf, 8u, 0x4541u);
	put_u32(add_buf, 12u, (uint32_t)self_pid);
	/* sadb_sa (+16, 16 B = 2 units) */
	put_u16(add_buf, 16u, 2u);
	put_u16(add_buf, 18u, 1u); /* SADB_EXT_SA */
	put_u32(add_buf, 20u, spi_nbo);
	add_buf[24] = 0u;  /* wsize=0 for shared loopback TX/RX SA */
	add_buf[25] = 1u;  /* SADB_SASTATE_MATURE */
	add_buf[26] = 2u;  /* SADB_AALG_SHA1HMAC */
	add_buf[27] = 12u; /* SADB_X_EALG_AESCBC */
	/* sadb_x_sa2 (+32, 16 B = 2 units) */
	put_u16(add_buf, 32u, 2u);
	put_u16(add_buf, 34u, 19u); /* SADB_X_EXT_SA2 */
	add_buf[36] = 1u; /* IPSEC_MODE_TRANSPORT */
	/* SADB_EXT_ADDRESS_SRC (+48, 24 B = 3 units): 127.0.0.1/32 */
	put_u16(add_buf, 48u, 3u);
	put_u16(add_buf, 50u, 5u);
	add_buf[52] = 255u;
	add_buf[53] = 32u;
	add_buf[56] = 16u;
	add_buf[57] = 2u;
	put_u32(add_buf, 60u, bswap32_454(0x7f000001u));
	/* SADB_EXT_ADDRESS_DST (+72, 24 B = 3 units): 127.0.0.1/32 */
	put_u16(add_buf, 72u, 3u);
	put_u16(add_buf, 74u, 6u);
	add_buf[76] = 255u;
	add_buf[77] = 32u;
	add_buf[80] = 16u;
	add_buf[81] = 2u;
	put_u32(add_buf, 84u, bswap32_454(0x7f000001u));
	/* SADB_EXT_KEY_ENCRYPT (+96, 24 B = 3 units): 128-bit AES-128 key */
	put_u16(add_buf, 96u, 3u);
	put_u16(add_buf, 98u, 9u);
	put_u16(add_buf, 100u, 128u);
	x_memcpy(add_buf + 104u, key_mat, 16u);
	/* SADB_EXT_KEY_AUTH (+120, 32 B = 4 units): 160-bit HMAC-SHA1 key */
	put_u16(add_buf, 120u, 4u);
	put_u16(add_buf, 122u, 8u);
	put_u16(add_buf, 124u, 160u);
	x_memcpy(add_buf + 128u, key_mat + 16u, 20u);

	if (xsys_write(pfk_s, add_buf, 152u) != 152 ||
	    pfk_read_seq454(pfk_s, 0x4541u, g_pfk_rx, sizeof(g_pfk_rx)) < 16 ||
	    g_pfk_rx[1] != 3u /* SADB_ADD */ || g_pfk_rx[2] != 0u /* errno == 0 */) {
		xsys_close(pfk_s);
		return 0xd5;
	}

	build_sadb_gd454(gd_buf, 5u /* SADB_GET */, 0x4542u, (uint32_t)self_pid, spi_nbo);
	int get_rn = (xsys_write(pfk_s, gd_buf, 80u) == 80) ?
	             pfk_read_seq454(pfk_s, 0x4542u, g_pfk_rx, sizeof(g_pfk_rx)) : -1;
	int sa_ext_ok = 0;
	if (get_rn >= 80 && g_pfk_rx[1] == 5u && g_pfk_rx[2] == 0u) {
		uint32_t off = 16u;
		while (off + 8u <= (uint32_t)get_rn) {
			uint32_t elen = (uint32_t)get_u16(g_pfk_rx, off) * 8u;
			uint16_t etype = get_u16(g_pfk_rx, off + 2u);
			if (elen < 8u || off + elen > (uint32_t)get_rn) break;
			if (etype == 1u /* SADB_EXT_SA */ && elen >= 16u) {
				if (get_u32(g_pfk_rx, off + 4u) == spi_nbo &&
				    g_pfk_rx[off + 9u] == 1u /* MATURE */ &&
				    g_pfk_rx[off + 10u] == 2u /* SHA1HMAC */ &&
				    g_pfk_rx[off + 11u] == 12u /* AESCBC */) {
					sa_ext_ok = 1;
				}
			}
			off += elen;
		}
	}
	if (!sa_ext_ok) {
		build_sadb_gd454(gd_buf, 4u, 0x4549u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, gd_buf, 80u);
		xsys_close(pfk_s);
		return 0xd6;
	}

	int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf_fd < 0) {
		build_sadb_gd454(gd_buf, 4u, 0x4549u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, gd_buf, 80u);
		xsys_close(pfk_s);
		return 0xd7;
	}
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint32_t req_blen = 4096u, bpf_dlt = 99u, one = 1u;
	struct ifreq32_454 lo_ifr;
	x_zero(&lo_ifr, sizeof(lo_ifr));
	x_strcopy(lo_ifr.ifr_name, "lo0", 16u);
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &lo_ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 ||
	    bpf_dlt != 0u /* DLT_NULL */ ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0) {
		xsys_close(bpf_fd);
		build_sadb_gd454(gd_buf, 4u, 0x4549u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, gd_buf, 80u);
		xsys_close(pfk_s);
		return 0xd7;
	}

	int rx_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int tx_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (rx_s < 0 || tx_s < 0) {
		if (rx_s >= 0) xsys_close(rx_s);
		if (tx_s >= 0) xsys_close(tx_s);
		xsys_close(bpf_fd);
		build_sadb_gd454(gd_buf, 4u, 0x4549u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, gd_buf, 80u);
		xsys_close(pfk_s);
		return 0xd8;
	}
	(void)xsys_fcntl442(rx_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_setsockopt443(rx_s, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);

	struct sockaddr_in454 lo_ep;
	x_zero(&lo_ep, sizeof(lo_ep));
	lo_ep.sin_len = 16u;
	lo_ep.sin_family = 2u;
	lo_ep.sin_port = bswap16_454(14541u);
	lo_ep.sin_addr = bswap32_454(0x7f000001u);

	/* 24-byte sadb_x_policy (16 B) + sadb_x_ipsecrequest (8 B): ESP/transport/require */
	uint8_t pol_in[24], pol_out[24], pol_rd[32];
	x_zero(pol_in, sizeof(pol_in));
	put_u16(pol_in, 0u, 3u);   /* 24 B = 3 x 8 B */
	put_u16(pol_in, 2u, 18u);  /* SADB_X_EXT_POLICY */
	put_u16(pol_in, 4u, 2u);   /* IPSEC_POLICY_IPSEC */
	pol_in[6] = 1u;            /* IPSEC_DIR_INBOUND */
	put_u16(pol_in, 16u, 8u);  /* sadb_x_ipsecrequest_len = 8 bytes */
	put_u16(pol_in, 18u, 50u); /* IPPROTO_ESP */
	pol_in[20] = 1u;           /* IPSEC_MODE_TRANSPORT */
	pol_in[21] = 2u;           /* IPSEC_LEVEL_REQUIRE */

	x_memcpy(pol_out, pol_in, 24u);
	pol_out[6] = 2u;           /* IPSEC_DIR_OUTBOUND */

	x_zero(pol_rd, sizeof(pol_rd));
	uint32_t pol_rdlen = sizeof(pol_rd);
	if (xsys_bind442(rx_s, &lo_ep, 16u) != 0 ||
	    xsys_setsockopt443(rx_s, 0 /* IPPROTO_IP */, 21 /* IP_IPSEC_POLICY */, pol_in, 24u) != 0 ||
	    xsys_setsockopt443(tx_s, 0 /* IPPROTO_IP */, 21 /* IP_IPSEC_POLICY */, pol_out, 24u) != 0 ||
	    xsys_getsockopt443(tx_s, 0 /* IPPROTO_IP */, 21 /* IP_IPSEC_POLICY */, pol_rd, &pol_rdlen) != 0) {
		xsys_close(tx_s);
		xsys_close(rx_s);
		xsys_close(bpf_fd);
		build_sadb_gd454(gd_buf, 4u, 0x4549u, (uint32_t)self_pid, spi_nbo);
		(void)xsys_write(pfk_s, gd_buf, 80u);
		xsys_close(pfk_s);
		return 0xd8;
	}

	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	const char *esp_msg = "IPSEC454_AES128_ESP_OK!";
	int esp_got = -1;
	if (xsys_sendto442(tx_s, esp_msg, 23u, 0, &lo_ep, 16u) == 23) {
		for (uint32_t y = 0u; y < 16u; y++) xsys_swtch_pri();
		uint8_t esp_rx[64];
		struct sockaddr_in454 from_ep;
		for (uint32_t att = 0u; att < 256u; att++) {
			x_zero(esp_rx, sizeof(esp_rx));
			x_zero(&from_ep, sizeof(from_ep));
			uint32_t flen = sizeof(from_ep);
			int rn = xsys_recvfrom442(rx_s, esp_rx, sizeof(esp_rx), 0, &from_ep, &flen);
			if (rn == 23 && x_memeq(esp_rx, esp_msg, 23u)) {
				esp_got = rn;
				break;
			}
			for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
		}
	}

	x_zero(g_bpf_buf, sizeof(g_bpf_buf));
	int bpf_n = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
	xsys_close(bpf_fd);
	xsys_close(tx_s);
	xsys_close(rx_s);

	uint32_t esp_wire_len = 0u;
	int cleartext_leaked = 0;
	if (bpf_n > 40) {
		for (uint32_t i = 0u; i + 15u <= (uint32_t)bpf_n; i++) {
			if (x_memeq(g_bpf_buf + i, "IPSEC454_AES128", 15u)) {
				cleartext_leaked = 1;
				break;
			}
		}
		uint32_t boff = 0u;
		while (boff + 18u <= (uint32_t)bpf_n) {
			uint32_t caplen = get_u32(g_bpf_buf, boff + 8u);
			uint16_t hdrlen = get_u16(g_bpf_buf, boff + 16u);
			if (hdrlen < 18u || caplen < 32u || boff + hdrlen + caplen > (uint32_t)bpf_n) break;
			const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
			uint32_t af = get_u32(pkt, 0u);
			if (af == 2u || af == bswap32_454(2u)) {
				const uint8_t *ip = pkt + 4u;
				uint32_t ihl = (uint32_t)(ip[0] & 0x0fu) * 4u;
				uint16_t iplen = bswap16_454(get_u16(ip, 2u));
				if ((ip[0] >> 4) == 4u && ihl >= 20u && ihl + 8u <= caplen - 4u &&
				    ip[9] == 50u /* IPPROTO_ESP */ && get_u32(ip, ihl) == spi_nbo && iplen >= 84u) {
					esp_wire_len = (uint32_t)iplen;
				}
			}
			boff += ((hdrlen + caplen + 3u) & ~3u);
		}
	}

	build_sadb_gd454(gd_buf, 4u /* SADB_DELETE */, 0x4543u, (uint32_t)self_pid, spi_nbo);
	int del_ok = (xsys_write(pfk_s, gd_buf, 80u) == 80 &&
	              pfk_read_seq454(pfk_s, 0x4543u, g_pfk_rx, sizeof(g_pfk_rx)) >= 16 &&
	              g_pfk_rx[1] == 4u && g_pfk_rx[2] == 0u);
	build_sadb_gd454(gd_buf, 5u /* SADB_GET */, 0x4544u, (uint32_t)self_pid, spi_nbo);
	int gone_ok = (xsys_write(pfk_s, gd_buf, 80u) == 80 &&
	               pfk_read_seq454(pfk_s, 0x4544u, g_pfk_rx, sizeof(g_pfk_rx)) >= 16 &&
	               g_pfk_rx[2] == 2u /* ENOENT */);
	xsys_close(pfk_s);

	if (esp_got != 23 || esp_wire_len < 84u || cleartext_leaked) return 0xd9;
	if (!del_ok || !gone_ok) return 0xda;

	/* === 3. Apple Virtual IPsec Tunnel Interface ("com.apple.net.ipsec_control" -> ipsec0) === */
	int ic_fd = xsys_socket442(32 /* PF_SYSTEM */, 2 /* SOCK_DGRAM */, 2 /* SYSPROTO_CONTROL */);
	if (ic_fd < 0) return 0xdb;
	uint8_t cinfo[100];
	x_zero(cinfo, sizeof(cinfo));
	x_strcopy((char *)(cinfo + 4u), "com.apple.net.ipsec_control", 96u);
	if (xsys_ioctl442(ic_fd, 0xc0644e03u /* CTLIOCGINFO */, cinfo) != 0) {
		xsys_close(ic_fd);
		return 0xdb;
	}
	uint32_t ic_id = get_u32(cinfo, 0u);
	struct sockaddr_ctl454 sctl;
	x_zero(&sctl, sizeof(sctl));
	sctl.sc_len = 32u;
	sctl.sc_family = 32u;
	sctl.ss_sysaddr = 2u;
	sctl.sc_id = ic_id;
	sctl.sc_unit = 1u; /* unit 1 -> ipsec0 */
	char ipsec_ifn[16];
	x_zero(ipsec_ifn, sizeof(ipsec_ifn));
	uint32_t ifn_len = sizeof(ipsec_ifn);
	if (ic_id == 0u ||
	    xsys_connect443(ic_fd, &sctl, sizeof(sctl)) != 0 ||
	    xsys_getsockopt443(ic_fd, 2 /* SYSPROTO_CONTROL */, 2 /* IPSEC_OPT_IFNAME */, ipsec_ifn, &ifn_len) != 0 ||
	    !x_streq(ipsec_ifn, "ipsec0")) {
		xsys_close(ic_fd);
		return 0xdb;
	}

	int cfg_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (cfg_s < 0) { xsys_close(ic_fd); return 0xdc; }
	uint8_t ifra[64];
	x_zero(ifra, sizeof(ifra));
	x_strcopy((char *)ifra, "ipsec0", 16u);
	ifra[16u] = 16u; ifra[17u] = 2u; put_u32(ifra, 20u, bswap32_454(0x0a360001u)); /* 10.54.0.1 */
	ifra[32u] = 16u; ifra[33u] = 2u; put_u32(ifra, 36u, bswap32_454(0x0a360002u)); /* 10.54.0.2 */
	ifra[48u] = 16u; ifra[49u] = 2u; put_u32(ifra, 52u, 0xffffffffu);              /* /32 PtP */

	struct ifreq32_454 ipsec_ifr;
	x_zero(&ipsec_ifr, sizeof(ipsec_ifr));
	x_strcopy(ipsec_ifr.ifr_name, "ipsec0", 16u);
	int ext_stats = 1;
	struct ipsec_stats_param454 sp = { 1ull, (uint64_t)esp_wire_len, 0ull };
	int ipsec_cfg_ok = (xsys_ioctl442(cfg_s, 0x8040691au /* SIOCAIFADDR */, ifra) == 0 &&
	                    xsys_ioctl442(cfg_s, 0xc0206911u /* SIOCGIFFLAGS */, &ipsec_ifr) == 0 &&
	                    ((uint16_t)ipsec_ifr.ifr_ifru.ifru_flags[0] & 0x11u /* IFF_UP|IFF_POINTOPOINT */) == 0x11u &&
	                    xsys_setsockopt443(ic_fd, 2, 3 /* IPSEC_OPT_EXT_IFDATA_STATS */, &ext_stats, 4u) == 0 &&
	                    xsys_setsockopt443(ic_fd, 2, 5 /* IPSEC_OPT_INC_IFDATA_STATS_OUT */, &sp, sizeof(sp)) == 0);
	xsys_close(ic_fd);
	int ipsec_gone = (xsys_ioctl442(cfg_s, 0xc0206911u /* SIOCGIFFLAGS */, &ipsec_ifr) != 0);
	xsys_close(cfg_s);
	if (!ipsec_cfg_ok || !ipsec_gone) return 0xdc;

	/* === 4. Mach host_lockgroup_info (MIG 218 -> 318 OOL) & mach_zone_info (MIG 220 -> 320 Dual-OOL) === */
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
	} mig_req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t dealloc, copy, pad1, type;
		uint8_t ndr[8];
		uint32_t lg_cnt;
		uint8_t tr[64];
	} lg_rep;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t names_addr, names_size;
		uint8_t n_dealloc, n_copy, n_pad1, n_type;
		uint32_t info_addr, info_size;
		uint8_t i_dealloc, i_copy, i_pad1, i_type;
		uint8_t ndr[8];
		uint32_t names_cnt;
		uint32_t info_cnt;
		uint8_t tr[64];
	} zi_rep;
	#pragma pack(pop)

	x_zero(&mig_req, sizeof(mig_req));
	x_zero(&lg_rep, sizeof(lg_rep));
	mig_req.bits = 19u | (21u << 8);
	mig_req.size = sizeof(mig_req);
	mig_req.remote = hport;
	mig_req.local = rport;
	mig_req.id = 218; /* host_lockgroup_info */
	if (xsys_mach_msg(&mig_req, 1u, sizeof(mig_req), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&lg_rep, 0x102u, 0u, sizeof(lg_rep), rport, 3000u) != 0 ||
	    lg_rep.id != 318 || (lg_rep.bits & 0x80000000u) == 0u ||
	    lg_rep.desc_cnt != 1u || lg_rep.ool_addr == 0u || lg_rep.lg_cnt < 20u ||
	    lg_rep.ool_size < lg_rep.lg_cnt * 264u) {
		if (lg_rep.ool_addr != 0u && lg_rep.ool_size != 0u) (void)xsys_vm_deallocate(tk, lg_rep.ool_addr, lg_rep.ool_size);
		return 0xdd;
	}
	uint32_t lockgrp_cnt = lg_rep.lg_cnt;
	int found_sadb = 0, found_ipsec = 0;
	const uint8_t *lg_base = (const uint8_t *)lg_rep.ool_addr;
	for (uint32_t i = 0u; i < lockgrp_cnt; i++) {
		const char *nm = (const char *)(lg_base + (i * 264u));
		if (x_streq(nm, "sadb")) found_sadb = 1;
		if (x_streq(nm, "ipsec")) found_ipsec = 1;
	}
	(void)xsys_vm_deallocate(tk, lg_rep.ool_addr, lg_rep.ool_size);
	if (!found_sadb || !found_ipsec) return 0xdd;

	x_zero(&mig_req, sizeof(mig_req));
	x_zero(&zi_rep, sizeof(zi_rep));
	mig_req.bits = 19u | (21u << 8);
	mig_req.size = sizeof(mig_req);
	mig_req.remote = hport;
	mig_req.local = rport;
	mig_req.id = 220; /* mach_zone_info */
	if (xsys_mach_msg(&mig_req, 1u, sizeof(mig_req), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&zi_rep, 0x102u, 0u, sizeof(zi_rep), rport, 3000u) != 0 ||
	    zi_rep.id != 320 || (zi_rep.bits & 0x80000000u) == 0u ||
	    zi_rep.desc_cnt != 2u || zi_rep.names_addr == 0u || zi_rep.info_addr == 0u ||
	    zi_rep.names_cnt < 30u || zi_rep.info_cnt != zi_rep.names_cnt ||
	    zi_rep.names_size < zi_rep.names_cnt * 80u ||
	    zi_rep.info_size < zi_rep.info_cnt * 64u) {
		if (zi_rep.names_addr != 0u && zi_rep.names_size != 0u) (void)xsys_vm_deallocate(tk, zi_rep.names_addr, zi_rep.names_size);
		if (zi_rep.info_addr != 0u && zi_rep.info_size != 0u) (void)xsys_vm_deallocate(tk, zi_rep.info_addr, zi_rep.info_size);
		return 0xde;
	}
	uint32_t zone_cnt = zi_rep.names_cnt;
	uint32_t active_zones = 0u;
	uint64_t total_elems = 0ull;
	const uint8_t *zn_base = (const uint8_t *)zi_rep.names_addr;
	const uint8_t *zi_base = (const uint8_t *)zi_rep.info_addr;
	for (uint32_t i = 0u; i < zone_cnt; i++) {
		const char *znm = (const char *)(zn_base + (i * 80u));
		uint64_t zcnt = get_u64(zi_base, (i * 64u) + 0u);
		uint64_t zesz = get_u64(zi_base, (i * 64u) + 24u);
		if (znm[0] != 0 && zesz > 0ull) {
			active_zones++;
			total_elems += zcnt;
		}
	}
	(void)xsys_vm_deallocate(tk, zi_rep.names_addr, zi_rep.names_size);
	(void)xsys_vm_deallocate(tk, zi_rep.info_addr, zi_rep.info_size);
	xsys_mach_port_dealloc(tk, hport);
	xsys_mach_port_dealloc(tk, rport);
	if (active_zones < 25u || total_elems < 100ull) return 0xde;

	/* === 5. Darwin Per-Thread Working Directory Isolation (__pthread_chdir 348 & __pthread_fchdir 349) === */
	if (xsys_pthread_fchdir454(-1) != -9 /* -EBADF when uu_cdir == NULLVP */) return 0xdf;
	(void)xsys_unlink453("/tmp/ptcwd454/marker.txt");
	(void)xsys_rmdir454("/tmp/ptcwd454");
	if (xsys_mkdir454("/tmp/ptcwd454", 0700) != 0) return 0xdf;
	if (xsys_pthread_chdir454("/tmp/ptcwd454") != 0) {
		(void)xsys_rmdir454("/tmp/ptcwd454");
		return 0xdf;
	}
	int mfd_w = xsys_open("marker.txt", 0x0601u /* O_WRONLY|O_CREAT|O_TRUNC */, 0600u);
	int mw_n = (mfd_w >= 0) ? xsys_write(mfd_w, "PTCWD454_OK!", 12u) : -1;
	if (mfd_w >= 0) xsys_close(mfd_w);

	int tdfd = xsys_open("/tmp", 0u /* O_RDONLY */, 0u);
	int tfch_rc = (tdfd >= 0) ? xsys_pthread_fchdir454(tdfd) : -1;
	if (tdfd >= 0) xsys_close(tdfd);

	uint8_t m_rd1[16], m_rd2[16];
	x_zero(m_rd1, sizeof(m_rd1));
	x_zero(m_rd2, sizeof(m_rd2));
	int mfd_r1 = (tfch_rc == 0) ? xsys_open("ptcwd454/marker.txt", 0u, 0u) : -1;
	int mr1_n = (mfd_r1 >= 0) ? xsys_read(mfd_r1, m_rd1, 12u) : -1;
	if (mfd_r1 >= 0) xsys_close(mfd_r1);

	int rst1_rc = xsys_pthread_fchdir454(-1);
	int rst2_rc = xsys_pthread_fchdir454(-1);
	int mfd_r2 = (rst1_rc == 0) ? xsys_open("tmp/ptcwd454/marker.txt", 0u, 0u) : -1;
	int mr2_n = (mfd_r2 >= 0) ? xsys_read(mfd_r2, m_rd2, 12u) : -1;
	if (mfd_r2 >= 0) xsys_close(mfd_r2);

	int ul_rc = xsys_unlink453("/tmp/ptcwd454/marker.txt");
	int rm_rc = xsys_rmdir454("/tmp/ptcwd454");
	if (mw_n != 12 || tfch_rc != 0 || mr1_n != 12 || !x_memeq(m_rd1, "PTCWD454_OK!", 12u) ||
	    rst1_rc != 0 || rst2_rc != -9 || mr2_n != 12 || !x_memeq(m_rd2, "PTCWD454_OK!", 12u) ||
	    ul_rc != 0 || rm_rc != 0) {
		return 0xdf;
	}

	/* === 6. Join 4-Core GCD Workqueue + dlclose + ST7789 Royal-Gold Band 252..276 (0xfe60) + XPC1 bplist00 === */
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xe6;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe6;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(252u, 276u, 0xfe60u /* Royal-Gold */, &fb_hash) != 0 || fb_hash == 0u) return 0xe7;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xe8;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4540beefu, 0u, &gport) != 0 || gport == 0u) return 0xe8;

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
	reg_msg.id = 0x4541;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe8;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe8;
	if (req_msg.id != 0x4542 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe8;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "ipsec_zone", 10u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe8;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe9;
	struct xcf_kv454 rep_kvs[5] = {
		{ "esp_wire_len", 1u, (uint64_t)esp_wire_len, 0,       0u },
		{ "lockgrp_cnt",  1u, (uint64_t)lockgrp_cnt,  0,       0u },
		{ "status",       2u, 0ull,                   "IZ454", 5u },
		{ "wq_xor",       1u, (uint64_t)g_plug_xor,   0,       0u },
		{ "zone_cnt",     1u, (uint64_t)zone_cnt,     0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe9;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4543;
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
	if (xsys_mach_msg(&ack_msg, 0x102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 || ack_msg.id != 0x4544) return 0xe9;

	(void)xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4540beefu, 0u);
	xsys_mach_port_dealloc(tk, bs_port);
	return 0x83;
}
