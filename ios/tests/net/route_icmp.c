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

struct xcf_kv444 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct sockaddr_in444 {
	uint8_t  sin_len;
	uint8_t  sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t  sin_zero[8];
};

struct sockaddr_in6_444 {
	uint8_t  sin6_len;
	uint8_t  sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t  sin6_addr[16];
	uint32_t sin6_scope_id;
};

#pragma pack(push, 4)
struct flock444 {
	int64_t l_start;
	int64_t l_len;
	int32_t l_pid;
	int16_t l_type;
	int16_t l_whence;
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

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);

extern int xsys_fsync444(int fd);
extern int xsys_flock444(int fd, int how);
extern int xsys_truncate444(const char *path, uint64_t len);
extern int xsys_ftruncate444(int fd, uint64_t len);
extern int xsys_sysctl444(const int *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);

static volatile uint32_t g_ctor444 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_rt_buf[512];
static uint8_t g_sysctl_buf[4096];

__attribute__((constructor))
static void routeicmp444_ctor(void) {
	g_ctor444 = xsys_step_order(2u);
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

static inline uint16_t bswap16_444(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static inline uint32_t bswap32_444(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}
static inline void put_u16(uint8_t *b, uint32_t off, uint16_t v) { memcpy(b + off, &v, 2u); }
static inline void put_u32(uint8_t *b, uint32_t off, uint32_t v) { memcpy(b + off, &v, 4u); }
static inline uint16_t get_u16(const uint8_t *b, uint32_t off) { uint16_t v; memcpy(&v, b + off, 2u); return v; }
static inline uint32_t get_u32(const uint8_t *b, uint32_t off) { uint32_t v; memcpy(&v, b + off, 4u); return v; }

static uint16_t inet_csum444(const uint8_t *buf, uint32_t len) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i + 1u < len; i += 2u) {
		sum += ((uint32_t)buf[i] << 8) | (uint32_t)buf[i + 1u];
	}
	if (len & 1u) {
		sum += ((uint32_t)buf[len - 1u] << 8);
	}
	while (sum >> 16) {
		sum = (sum & 0xffffu) + (sum >> 16);
	}
	return bswap16_444((uint16_t)(~sum & 0xffffu));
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

static void wq_route_icmp_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4440u + slot, 0xaa40u ^ (slot << 4));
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

static int read_rt_reply(int rt_fd, uint8_t want_type, uint32_t want_seq) {
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		x_zero(g_rt_buf, sizeof(g_rt_buf));
		int rn = xsys_read(rt_fd, g_rt_buf, sizeof(g_rt_buf));
		if (rn >= 92) {
			if (g_rt_buf[2] == 5u && g_rt_buf[3] == want_type && get_u32(g_rt_buf, 20u) == want_seq) {
				return rn;
			}
		}
		for (uint32_t y = 0u; y < 4u; y++) xsys_swtch_pri();
	}
	return -1;
}

static int scan_rt_dump444(uint32_t want_be_ip, uint32_t *out_cnt) {
	int mib[6] = { 4 /* CTL_NET */, 17 /* PF_ROUTE */, 0, 2 /* AF_INET */, 1 /* NET_RT_DUMP */, 0 };
	uint32_t dsz = sizeof(g_sysctl_buf);
	x_zero(g_sysctl_buf, sizeof(g_sysctl_buf));
	if (xsys_sysctl444(mib, 6u, g_sysctl_buf, &dsz, 0, 0u) != 0 || dsz < 92u) return -1;
	uint32_t off = 0u, cnt = 0u;
	int found = 0;
	while (off + 92u <= dsz) {
		uint16_t mlen = get_u16(g_sysctl_buf, off);
		if (mlen < 92u || off + mlen > dsz) break;
		cnt++;
		if (mlen >= 108u && g_sysctl_buf[off + 92u + 1u] == 2u &&
		    get_u32(g_sysctl_buf, off + 92u + 4u) == want_be_ip) {
			found = 1;
		}
		off += mlen;
	}
	if (out_cnt) *out_cnt = cnt;
	return found;
}

int main(int argc, char **argv) {
	if (g_ctor444 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--routeicmp-444")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. PF_ROUTE (AF_ROUTE = 17, SOCK_RAW = 3) Kernel Routing Socket & sysctl MIB Introspection */
	int rt_fd = xsys_socket442(17 /* PF_ROUTE */, 3 /* SOCK_RAW */, 0);
	if (rt_fd < 0) return 0xd4;
	(void)xsys_fcntl442(rt_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	uint8_t rmsg[128];
	/* 1a. RTM_GET (4) on 127.0.0.1 (lo0 host route) */
	x_zero(rmsg, sizeof(rmsg));
	put_u16(rmsg, 0u, 108u);           /* 92 rt_msghdr + 16 sockaddr_in */
	rmsg[2] = 5u;                      /* RTM_VERSION */
	rmsg[3] = 4u;                      /* RTM_GET */
	put_u32(rmsg, 8u, 0x5u);           /* RTF_UP | RTF_HOST */
	put_u32(rmsg, 12u, 0x1u);          /* RTA_DST */
	put_u32(rmsg, 16u, (uint32_t)self_pid);
	put_u32(rmsg, 20u, 0x4440u);
	rmsg[92u] = 16u; rmsg[93u] = 2u;   /* AF_INET */
	put_u32(rmsg, 96u, bswap32_444(0x7f000001u));
	if (xsys_write(rt_fd, rmsg, 108u) != 108) { xsys_close(rt_fd); return 0xd4; }
	int rn0 = read_rt_reply(rt_fd, 4u, 0x4440u);
	if (rn0 < 108 || get_u32(g_rt_buf, 24u) != 0u || get_u16(g_rt_buf, 4u) == 0u) {
		xsys_close(rt_fd); return 0xd4;
	}

	/* 1b. RTM_ADD (1) dynamic host route 127.44.4.4 -> 127.0.0.1 */
	x_zero(rmsg, sizeof(rmsg));
	put_u16(rmsg, 0u, 124u);           /* 92 rt_msghdr + 16 dst + 16 gw */
	rmsg[2] = 5u;                      /* RTM_VERSION */
	rmsg[3] = 1u;                      /* RTM_ADD */
	put_u32(rmsg, 8u, 0x807u);         /* RTF_UP | RTF_GATEWAY | RTF_HOST | RTF_STATIC */
	put_u32(rmsg, 12u, 0x3u);          /* RTA_DST | RTA_GATEWAY */
	put_u32(rmsg, 16u, (uint32_t)self_pid);
	put_u32(rmsg, 20u, 0x4441u);
	rmsg[92u] = 16u; rmsg[93u] = 2u;
	put_u32(rmsg, 96u, bswap32_444(0x7f2c0404u));  /* 127.44.4.4 */
	rmsg[108u] = 16u; rmsg[109u] = 2u;
	put_u32(rmsg, 112u, bswap32_444(0x7f000001u)); /* 127.0.0.1 */
	if (xsys_write(rt_fd, rmsg, 124u) != 124) { xsys_close(rt_fd); return 0xd5; }
	int rn1 = read_rt_reply(rt_fd, 1u, 0x4441u);
	if (rn1 < 124 || get_u32(g_rt_buf, 24u) != 0u) { xsys_close(rt_fd); return 0xd5; }

	/* 1c. RTM_GET (4) on newly installed 127.44.4.4 */
	x_zero(rmsg, sizeof(rmsg));
	put_u16(rmsg, 0u, 108u);
	rmsg[2] = 5u;
	rmsg[3] = 4u;
	put_u32(rmsg, 8u, 0x5u);
	put_u32(rmsg, 12u, 0x1u);
	put_u32(rmsg, 16u, (uint32_t)self_pid);
	put_u32(rmsg, 20u, 0x4442u);
	rmsg[92u] = 16u; rmsg[93u] = 2u;
	put_u32(rmsg, 96u, bswap32_444(0x7f2c0404u));
	if (xsys_write(rt_fd, rmsg, 108u) != 108) { xsys_close(rt_fd); return 0xd5; }
	int rn2 = read_rt_reply(rt_fd, 4u, 0x4442u);
	if (rn2 < 124 || get_u32(g_rt_buf, 24u) != 0u ||
	    (get_u32(g_rt_buf, 8u) & 0x807u) != 0x807u ||
	    get_u32(g_rt_buf, 96u) != bswap32_444(0x7f2c0404u) ||
	    get_u32(g_rt_buf, 112u) != bswap32_444(0x7f000001u)) {
		xsys_close(rt_fd); return 0xd5;
	}

	/* 1d. sysctl NET_RT_DUMP (1) & NET_RT_IFLIST2 (6) introspection */
	uint32_t rt_cnt = 0u;
	if (scan_rt_dump444(bswap32_444(0x7f2c0404u), &rt_cnt) != 1 || rt_cnt < 2u) {
		xsys_close(rt_fd); return 0xd6;
	}

	int mib_if2[6] = { 4 /* CTL_NET */, 17 /* PF_ROUTE */, 0, 0, 6 /* NET_RT_IFLIST2 */, 0 };
	uint32_t if2_sz = sizeof(g_sysctl_buf);
	x_zero(g_sysctl_buf, sizeof(g_sysctl_buf));
	if (xsys_sysctl444(mib_if2, 6u, g_sysctl_buf, &if2_sz, 0, 0u) != 0 || if2_sz < 160u) {
		xsys_close(rt_fd); return 0xd6;
	}
	int saw_lo0_if2 = 0;
	uint32_t ioff = 0u;
	while (ioff + 16u <= if2_sz) {
		uint16_t mlen = get_u16(g_sysctl_buf, ioff);
		if (mlen < 16u || ioff + mlen > if2_sz) break;
		if (g_sysctl_buf[ioff + 3u] == 0x12u /* RTM_IFINFO2 */ && mlen >= 160u) {
			uint32_t iflags = get_u32(g_sysctl_buf, ioff + 8u);
			uint16_t iidx   = get_u16(g_sysctl_buf, ioff + 12u);
			if ((iflags & 0x9u /* IFF_UP|IFF_LOOPBACK */) == 0x9u && iidx >= 1u) {
				saw_lo0_if2 = 1;
			}
		}
		ioff += mlen;
	}
	if (!saw_lo0_if2) { xsys_close(rt_fd); return 0xd6; }

	/* 1e. RTM_DELETE (2) 127.44.4.4 -> 127.0.0.1 and assert zero-residue radix cleanup */
	x_zero(rmsg, sizeof(rmsg));
	put_u16(rmsg, 0u, 124u);
	rmsg[2] = 5u;
	rmsg[3] = 2u;                      /* RTM_DELETE */
	put_u32(rmsg, 8u, 0x806u);         /* RTF_GATEWAY | RTF_HOST | RTF_STATIC */
	put_u32(rmsg, 12u, 0x3u);          /* RTA_DST | RTA_GATEWAY */
	put_u32(rmsg, 16u, (uint32_t)self_pid);
	put_u32(rmsg, 20u, 0x4443u);
	rmsg[92u] = 16u; rmsg[93u] = 2u;
	put_u32(rmsg, 96u, bswap32_444(0x7f2c0404u));
	rmsg[108u] = 16u; rmsg[109u] = 2u;
	put_u32(rmsg, 112u, bswap32_444(0x7f000001u));
	if (xsys_write(rt_fd, rmsg, 124u) != 124) { xsys_close(rt_fd); return 0xd7; }
	int rn3 = read_rt_reply(rt_fd, 2u, 0x4443u);
	xsys_close(rt_fd);
	if (rn3 < 92 || get_u32(g_rt_buf, 24u) != 0u) return 0xd7;
	uint32_t rt_cnt_post = 0u;
	if (scan_rt_dump444(bswap32_444(0x7f2c0404u), &rt_cnt_post) != 0) return 0xd7;

	/* 2. Dual-Stack SOCK_DGRAM IPPROTO_ICMP (1) & IPPROTO_ICMPV6 (58) Echo Reflection */
	int ic4 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 1 /* IPPROTO_ICMP */);
	if (ic4 < 0) return 0xd8;
	(void)xsys_fcntl442(ic4, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct sockaddr_in444 lo4;
	x_zero(&lo4, sizeof(lo4));
	lo4.sin_len = 16u;
	lo4.sin_family = 2u;
	lo4.sin_addr = bswap32_444(0x7f000001u);

	uint8_t pkt4[24];
	x_zero(pkt4, sizeof(pkt4));
	pkt4[0] = 8u; /* ICMP_ECHO */
	pkt4[1] = 0u;
	put_u16(pkt4, 4u, bswap16_444(0x4440u));
	put_u16(pkt4, 6u, bswap16_444(1u));
	memcpy(pkt4 + 8u, "ICMP4_MSM8909_44", 16u);
	put_u16(pkt4, 2u, inet_csum444(pkt4, 24u));

	if (xsys_sendto442(ic4, pkt4, 24u, 0, &lo4, sizeof(lo4)) != 24) {
		xsys_close(ic4); return 0xd8;
	}

	uint8_t rx4[96];
	int got_ic4 = 0;
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		x_zero(rx4, sizeof(rx4));
		int n4 = xsys_recvfrom442(ic4, rx4, sizeof(rx4), 0, 0, 0);
		if (n4 >= 24) {
			uint32_t off4 = ((rx4[0] & 0xf0u) == 0x40u) ? ((uint32_t)(rx4[0] & 0x0fu) * 4u) : 0u;
			if ((uint32_t)n4 >= off4 + 24u && rx4[off4] == 0u /* ICMP_ECHOREPLY */ &&
			    rx4[off4 + 1u] == 0u && get_u16(rx4, off4 + 6u) == bswap16_444(1u) &&
			    x_memeq(rx4 + off4 + 8u, "ICMP4_MSM8909_44", 16u)) {
				got_ic4 = 24;
				break;
			}
		}
		for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	}
	xsys_close(ic4);
	if (got_ic4 != 24) return 0xd8;

	int ic6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 58 /* IPPROTO_ICMPV6 */);
	if (ic6 < 0) return 0xd9;
	(void)xsys_fcntl442(ic6, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct sockaddr_in6_444 lo6;
	x_zero(&lo6, sizeof(lo6));
	lo6.sin6_len = 28u;
	lo6.sin6_family = 30u;
	lo6.sin6_addr[15] = 1u; /* [::1] */

	uint8_t pkt6[24];
	x_zero(pkt6, sizeof(pkt6));
	pkt6[0] = 128u; /* ICMP6_ECHO_REQUEST */
	pkt6[1] = 0u;
	put_u16(pkt6, 4u, bswap16_444(0x4446u));
	put_u16(pkt6, 6u, bswap16_444(2u));
	memcpy(pkt6 + 8u, "ICMP6_MSM8909_44", 16u);

	if (xsys_sendto442(ic6, pkt6, 24u, 0, &lo6, sizeof(lo6)) != 24) {
		xsys_close(ic6); return 0xd9;
	}

	uint8_t rx6[96];
	int got_ic6 = 0;
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		x_zero(rx6, sizeof(rx6));
		int n6 = xsys_recvfrom442(ic6, rx6, sizeof(rx6), 0, 0, 0);
		if (n6 >= 24 && rx6[0] == 129u /* ICMP6_ECHO_REPLY */ && rx6[1] == 0u &&
		    get_u16(rx6, 6u) == bswap16_444(2u) &&
		    x_memeq(rx6 + 8u, "ICMP6_MSM8909_44", 16u)) {
			got_ic6 = 24;
			break;
		}
		for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	}
	xsys_close(ic6);
	if (got_ic6 != 24) return 0xd9;

	/* 3. Cross-Process POSIX Byte-Range Record Lock Contention (F_SETLK = 8 / F_GETLK = 7) */
	int sfd = xsys_open("/tmp/lock_sup444", 2u /* O_RDWR */, 0u);
	if (sfd < 0) return 0xda;
	struct flock444 fl;
	x_zero(&fl, sizeof(fl));
	fl.l_start = 0ll;
	fl.l_len = 16ll;
	fl.l_type = 3;   /* F_WRLCK */
	fl.l_whence = 0; /* SEEK_SET */
	if (xsys_fcntl442(sfd, 8 /* F_SETLK */, (uint32_t)&fl) != -35 /* -EAGAIN */) {
		xsys_close(sfd); return 0xda;
	}

	struct flock444 qfl;
	x_zero(&qfl, sizeof(qfl));
	qfl.l_start = 4ll;
	qfl.l_len = 8ll;
	qfl.l_type = 3;   /* F_WRLCK */
	qfl.l_whence = 0; /* SEEK_SET */
	if (xsys_fcntl442(sfd, 7 /* F_GETLK */, (uint32_t)&qfl) != 0 ||
	    qfl.l_type != 3 || qfl.l_start != 0ll || qfl.l_len != 16ll ||
	    qfl.l_pid <= 1 || qfl.l_pid == self_pid) {
		xsys_close(sfd); return 0xda;
	}
	int32_t conflict_pid = qfl.l_pid;

	/* Disjoint byte range [16, 32) on same file MUST succeed concurrently */
	x_zero(&fl, sizeof(fl));
	fl.l_start = 16ll;
	fl.l_len = 16ll;
	fl.l_type = 3;
	fl.l_whence = 0;
	if (xsys_fcntl442(sfd, 8 /* F_SETLK */, (uint32_t)&fl) != 0) {
		xsys_close(sfd); return 0xdb;
	}
	fl.l_type = 2; /* F_UNLCK */
	if (xsys_fcntl442(sfd, 8 /* F_SETLK */, (uint32_t)&fl) != 0) {
		xsys_close(sfd); return 0xdb;
	}
	xsys_close(sfd);

	/* 4. SYS_flock (131) Multi-FD Advisory Locking + ftruncate (201) + truncate (200) + fsync (95) */
	int bp_fd = xsys_open("/system/build.prop", 0u, 0u);
	if (bp_fd < 0) return 0xdc;
	if (xsys_flock444(bp_fd, 1 | 4 /* LOCK_SH|LOCK_NB */) != 0 ||
	    xsys_flock444(bp_fd, 8 /* LOCK_UN */) != 0) {
		xsys_close(bp_fd); return 0xdc;
	}
	xsys_close(bp_fd);

	(void)xsys_file_unlink439("/tmp/flock_t444");
	int fda = xsys_open("/tmp/flock_t444", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	int fdb = xsys_open("/tmp/flock_t444", 2u /* O_RDWR */, 0u);
	if (fda < 0 || fdb < 0) return 0xdc;

	/* Shared coexist -> conflicting EX fails -35 -> unlock B -> upgrade A to EX -> B SH fails -35 -> close(A) auto-unlocks! */
	if (xsys_flock444(fda, 1 | 4 /* LOCK_SH|LOCK_NB */) != 0 ||
	    xsys_flock444(fdb, 1 | 4 /* LOCK_SH|LOCK_NB */) != 0 ||
	    xsys_flock444(fdb, 2 | 4 /* LOCK_EX|LOCK_NB */) != -35 ||
	    xsys_flock444(fdb, 8 /* LOCK_UN */) != 0 ||
	    xsys_flock444(fda, 2 | 4 /* LOCK_EX|LOCK_NB */) != 0 ||
	    xsys_flock444(fdb, 1 | 4 /* LOCK_SH|LOCK_NB */) != -35) {
		xsys_close(fda); xsys_close(fdb); return 0xdd;
	}
	xsys_close(fda);
	if (xsys_flock444(fdb, 2 | 4 /* LOCK_EX|LOCK_NB */) != 0) {
		xsys_close(fdb); return 0xdd;
	}

	const char *seed32 = "TRUNC444_ABCDEFG_TAIL_GARBAGE!!!";
	if (xsys_write(fdb, seed32, 32u) != 32) { xsys_close(fdb); return 0xde; }
	if (xsys_ftruncate444(fdb, 16ull) != 0) { xsys_close(fdb); return 0xde; }

	int fdr1 = xsys_open("/tmp/flock_t444", 0u, 0u);
	char tbuf[64];
	x_zero(tbuf, sizeof(tbuf));
	int trn1 = (fdr1 >= 0) ? xsys_read(fdr1, tbuf, sizeof(tbuf)) : -1;
	if (fdr1 >= 0) xsys_close(fdr1);
	if (trn1 != 16 || !x_memeq(tbuf, "TRUNC444_ABCDEFG", 16u)) {
		xsys_close(fdb); return 0xde;
	}

	if (xsys_truncate444("/tmp/flock_t444", 40ull) != 0 ||
	    xsys_fsync444(fdb) != 0) {
		xsys_close(fdb); return 0xdf;
	}
	int fdr2 = xsys_open("/tmp/flock_t444", 0u, 0u);
	for (uint32_t i = 0u; i < sizeof(tbuf); i++) tbuf[i] = (char)0x5au;
	int trn2 = (fdr2 >= 0) ? xsys_read(fdr2, tbuf, sizeof(tbuf)) : -1;
	if (fdr2 >= 0) xsys_close(fdr2);
	xsys_close(fdb);
	(void)xsys_file_unlink439("/tmp/flock_t444");
	if (trn2 != 40 || !x_memeq(tbuf, "TRUNC444_ABCDEFG", 16u)) return 0xdf;
	for (uint32_t z = 16u; z < 40u; z++) {
		if (tbuf[z] != 0) return 0xdf;
	}

	/* 5. Guarded Mach XPC Handshake (0x4441..0x4444) + 4-Core GCD Workqueue + ST7789 Solar-Gold Band 28..52 (0xffe0) */
	uint32_t bs = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xe0;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4440beefu, 0u, &gport) != 0 || gport == 0u) return 0xe0;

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
	reg_msg.id = 0x4441;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe1;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xe1;
	if (req_msg.id != 0x4442 || req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u ||
	    req_msg.sup_pid != (uint32_t)conflict_pid) return 0xe1;
	uint32_t reply_port = req_msg.remote;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "route_icmp", 10u)) return 0xe2;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	    vt != 3u || tk_len != 9u || !x_memeq(tk_ptr, "RTICMP444", 9u)) return 0xe2;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t wfn = (uint32_t)&wq_route_icmp_worker;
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
	if (xui_render_and_hash(28u, 52u, 0xffe0u /* Solar-Gold */, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe5;
	struct xcf_kv444 kvs[5] = {
		{ "status",     2u, 0ull,                                "RT444", 5u },
		{ "wq_xor",     1u, (uint64_t)g_plug_xor,                0,       0u },
		{ "rt_cnt",     1u, (uint64_t)rt_cnt,                    0,       0u },
		{ "icmp_bytes", 1u, (uint64_t)(got_ic4 + got_ic6),       0,       0u },
		{ "lock_pid",   1u, (uint64_t)(uint32_t)conflict_pid,    0,       0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe5;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4443;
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
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4444) return 0xe5;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4440beefu, 0u) != 0) return 0xe5;
	xsys_mach_port_dealloc(tk, rport);
	return 0x79;
}
