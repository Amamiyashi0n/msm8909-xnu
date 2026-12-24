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

struct xcf_kv442 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct bpf_insn442 {
	uint16_t code;
	uint8_t  jt;
	uint8_t  jf;
	uint32_t k;
};

struct bpf_prog32_442 {
	uint32_t bf_len;
	uint32_t bf_insns;
};

struct bpf_stat442 {
	uint32_t bs_recv;
	uint32_t bs_drop;
};

struct attrlist442 {
	uint16_t bitmapcount;
	uint16_t reserved;
	uint32_t commonattr;
	uint32_t volattr;
	uint32_t dirattr;
	uint32_t fileattr;
	uint32_t forkattr;
};

struct sockaddr_in442 {
	uint8_t  sin_len;
	uint8_t  sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t  sin_zero[8];
};

struct sockaddr_in6_442 {
	uint8_t  sin6_len;
	uint8_t  sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t  sin6_addr[16];
	uint32_t sin6_scope_id;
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
extern int xsys_statfs64(const char *path, void *buf);
extern int xsys_fstatfs64(int fd, void *buf);
extern int xsys_getfsstat64(void *buf, int bufsize, int flags);
extern int xsys_getattrlist(const char *path, const void *alist, void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_fgetattrlist(int fd, const void *alist, void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_getattrlistbulk(int dirfd, const void *alist, void *abuf, uint32_t bsz, uint64_t opts);
extern int xsys_fsgetpath(char *buf, uint32_t bsz, const void *fsid, uint64_t objid);

static volatile uint32_t g_ctor442 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_pf_status[440];
static uint8_t g_pf_trans[16];
static uint8_t g_pf_transe[1032];
static uint8_t g_pf_pool[1136];
static uint8_t g_pf_rule_ioc[3104];
static uint8_t g_bpf_cap[8192];
static uint8_t g_sfs_arr[3 * 2168];
static uint8_t g_sfs_one[2168];
static uint8_t g_bulk_buf[2048];

__attribute__((constructor))
static void pfbpf442_ctor(void) {
	g_ctor442 = xsys_step_order(2u);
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

static inline uint16_t bswap16_442(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint32_t bswap32_442(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static inline void put_u16(uint8_t *b, uint32_t off, uint16_t v) { memcpy(b + off, &v, 2u); }
static inline void put_u32(uint8_t *b, uint32_t off, uint32_t v) { memcpy(b + off, &v, 4u); }
static inline uint16_t get_u16(const uint8_t *b, uint32_t off) { uint16_t v; memcpy(&v, b + off, 2u); return v; }
static inline uint32_t get_u32(const uint8_t *b, uint32_t off) { uint32_t v; memcpy(&v, b + off, 4u); return v; }
static inline uint64_t get_u64(const uint8_t *b, uint32_t off) { uint64_t v; memcpy(&v, b + off, 8u); return v; }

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

static void wq_pf_bpf_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4420u + slot, 0x9920u ^ (slot << 4));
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

static int pf_clear_and_stop(int pf_fd) {
	x_zero(g_pf_transe, sizeof(g_pf_transe));
	x_zero(g_pf_trans, sizeof(g_pf_trans));
	put_u32(g_pf_transe, 0u, 1u); /* PF_RULESET_FILTER */
	put_u32(g_pf_trans, 0u, 1u);
	put_u32(g_pf_trans, 4u, 1032u);
	put_u32(g_pf_trans, 8u, (uint32_t)g_pf_transe);
	if (xsys_ioctl442(pf_fd, 0xc0104451u /* DIOCXBEGIN */, g_pf_trans) == 0) {
		(void)xsys_ioctl442(pf_fd, 0xc0104452u /* DIOCXCOMMIT */, g_pf_trans);
	}
	(void)xsys_ioctl442(pf_fd, 0x20004402u /* DIOCSTOP */, 0);
	return 0;
}

static int pf_add_udp_rule(int pf_fd, uint32_t ticket, uint32_t pool_ticket, uint8_t af, uint16_t dport_host, uint8_t action, uint8_t keep_state) {
	x_zero(g_pf_rule_ioc, sizeof(g_pf_rule_ioc));
	put_u32(g_pf_rule_ioc, 4u, ticket);
	put_u32(g_pf_rule_ioc, 8u, pool_ticket);
	uint8_t *r = g_pf_rule_ioc + 2064u;
	/* dst is at r + 64; dst.xport.range.port[0] at +48, range.op at +52 */
	put_u16(r, 64u + 48u, bswap16_442(dport_host));
	r[64u + 52u] = 2u; /* PF_OP_EQ */
	x_str_set((char *)(r + 256u), 16u, "lo0");
	r[1004u] = action;     /* PF_PASS=0, PF_DROP=1 */
	r[1005u] = 0u;         /* PF_INOUT */
	r[1008u] = 1u;         /* quick = 1 */
	r[1012u] = keep_state; /* PF_STATE_NORMAL = 1 */
	r[1013u] = af;         /* AF_INET=2, AF_INET6=30 */
	r[1014u] = 17u;        /* IPPROTO_UDP */
	return xsys_ioctl442(pf_fd, 0xcc204404u /* DIOCADDRULE */, g_pf_rule_ioc);
}

static int make_udp4_nb(uint16_t port_host) {
	int s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	if (s < 0) return -1;
	if (xsys_fcntl442(s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */) < 0) { xsys_close(s); return -1; }
	struct sockaddr_in442 sin;
	x_zero(&sin, sizeof(sin));
	sin.sin_len = 16u;
	sin.sin_family = 2u;
	sin.sin_port = bswap16_442(port_host);
	sin.sin_addr = bswap32_442(0x7f000001u);
	if (xsys_bind442(s, &sin, sizeof(sin)) != 0) { xsys_close(s); return -1; }
	return s;
}

static int make_udp6_nb(uint16_t port_host) {
	int s = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	if (s < 0) return -1;
	if (xsys_fcntl442(s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */) < 0) { xsys_close(s); return -1; }
	struct sockaddr_in6_442 sin6;
	x_zero(&sin6, sizeof(sin6));
	sin6.sin6_len = 28u;
	sin6.sin6_family = 30u;
	sin6.sin6_port = bswap16_442(port_host);
	sin6.sin6_addr[15] = 1u; /* ::1 */
	if (xsys_bind442(s, &sin6, sizeof(sin6)) != 0) { xsys_close(s); return -1; }
	return s;
}

int main(int argc, char **argv) {
	if (g_ctor442 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--pfbpf-442")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. Darwin PF Stateful Packet Filter Firewall (/dev/pf) */
	int pf_fd = xsys_open("/dev/pf", 2u /* O_RDWR */, 0u);
	if (pf_fd < 0) return 0xd4;
	pf_clear_and_stop(pf_fd);

	x_zero(g_pf_status, sizeof(g_pf_status));
	if (xsys_ioctl442(pf_fd, 0xc1b84415u /* DIOCGETSTATUS */, g_pf_status) != 0 ||
	    get_u32(g_pf_status, 376u) != 0u) { xsys_close(pf_fd); return 0xd4; }

	x_zero(g_pf_transe, sizeof(g_pf_transe));
	x_zero(g_pf_trans, sizeof(g_pf_trans));
	put_u32(g_pf_transe, 0u, 1u); /* PF_RULESET_FILTER */
	put_u32(g_pf_trans, 0u, 1u);
	put_u32(g_pf_trans, 4u, 1032u);
	put_u32(g_pf_trans, 8u, (uint32_t)g_pf_transe);
	if (xsys_ioctl442(pf_fd, 0xc0104451u /* DIOCXBEGIN */, g_pf_trans) != 0) {
		xsys_close(pf_fd);
		return 0xd5;
	}
	uint32_t pf_ticket = get_u32(g_pf_transe, 1028u);

	x_zero(g_pf_pool, sizeof(g_pf_pool));
	if (xsys_ioctl442(pf_fd, 0xc4704433u /* DIOCBEGINADDRS */, g_pf_pool) != 0) {
		pf_clear_and_stop(pf_fd);
		xsys_close(pf_fd);
		return 0xd5;
	}
	uint32_t pool_ticket = get_u32(g_pf_pool, 4u);

	/* Rule 0: PF_DROP UDPv4 dport 44210; Rule 1: PF_PASS+keep_state UDPv4 dport 44211; Rule 2: PF_PASS+keep_state UDPv6 dport 44212 */
	if (pf_add_udp_rule(pf_fd, pf_ticket, pool_ticket, 2u, 44210u, 1u /* PF_DROP */, 0u) != 0 ||
	    pf_add_udp_rule(pf_fd, pf_ticket, pool_ticket, 2u, 44211u, 0u /* PF_PASS */, 1u) != 0 ||
	    pf_add_udp_rule(pf_fd, pf_ticket, pool_ticket, 30u, 44212u, 0u /* PF_PASS */, 1u) != 0) {
		pf_clear_and_stop(pf_fd);
		xsys_close(pf_fd);
		return 0xd6;
	}
	if (xsys_ioctl442(pf_fd, 0xc0104452u /* DIOCXCOMMIT */, g_pf_trans) != 0 ||
	    xsys_ioctl442(pf_fd, 0x20004401u /* DIOCSTART */, 0) != 0) {
		pf_clear_and_stop(pf_fd);
		xsys_close(pf_fd);
		return 0xd6;
	}
	x_zero(g_pf_status, sizeof(g_pf_status));
	if (xsys_ioctl442(pf_fd, 0xc1b84415u /* DIOCGETSTATUS */, g_pf_status) != 0 ||
	    get_u32(g_pf_status, 376u) != 1u) {
		pf_clear_and_stop(pf_fd);
		xsys_close(pf_fd);
		return 0xd6;
	}

	x_zero(g_pf_rule_ioc, sizeof(g_pf_rule_ioc));
	g_pf_rule_ioc[2064u + 1004u] = 0u; /* PF_PASS -> PF_RULESET_FILTER */
	if (xsys_ioctl442(pf_fd, 0xcc204406u /* DIOCGETRULES */, g_pf_rule_ioc) != 0 ||
	    get_u32(g_pf_rule_ioc, 12u) != 3u) {
		pf_clear_and_stop(pf_fd);
		xsys_close(pf_fd);
		return 0xd7;
	}
	uint32_t active_ticket = get_u32(g_pf_rule_ioc, 4u);

	/* 2. Darwin BPF Berkeley Packet Filter (/dev/bpf0) + In-Kernel Classic BPF Bytecode VM */
	int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf_fd < 0) { pf_clear_and_stop(pf_fd); xsys_close(pf_fd); return 0xd8; }
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	uint32_t bpf_ver = 0u, req_blen = 4096u, bpf_blen = 0u, bpf_dlt = 99u, one = 1u;
	if (xsys_ioctl442(bpf_fd, 0x40044271u /* BIOCVERSION */, &bpf_ver) != 0 ||
	    (bpf_ver & 0xffffu) != 1u || ((bpf_ver >> 16) & 0xffffu) != 1u ||
	    xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x40044266u /* BIOCGBLEN */, &bpf_blen) != 0 ||
	    bpf_blen < 1024u || bpf_blen > sizeof(g_bpf_cap)) {
		xsys_close(bpf_fd); pf_clear_and_stop(pf_fd); xsys_close(pf_fd); return 0xd8;
	}

	uint8_t ifr[32];
	x_zero(ifr, sizeof(ifr));
	x_str_set((char *)ifr, 16u, "lo0");
	if (xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 ||
	    bpf_dlt != 0u /* DLT_NULL */ ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0) {
		xsys_close(bpf_fd); pf_clear_and_stop(pf_fd); xsys_close(pf_fd); return 0xd9;
	}

	/* Classic BPF VM bytecode: accept ONLY DLT_NULL AF_INET (2) IPPROTO_UDP (17) dst port 44211 */
	struct bpf_insn442 insns[8] = {
		{ 0x30u /* LD|B|ABS */,  0u, 0u, 0u     }, /* p[0] == AF_INET (2) */
		{ 0x15u /* JMP|JEQ|K */, 0u, 5u, 2u     },
		{ 0x30u /* LD|B|ABS */,  0u, 0u, 13u    }, /* p[4+9] == IPPROTO_UDP (17) */
		{ 0x15u /* JMP|JEQ|K */, 0u, 3u, 17u    },
		{ 0x28u /* LD|H|ABS */,  0u, 0u, 26u    }, /* ntohs(p[4+20+2]) == 44211 */
		{ 0x15u /* JMP|JEQ|K */, 0u, 1u, 44211u },
		{ 0x06u /* RET|K */,     0u, 0u, 256u   },
		{ 0x06u /* RET|K */,     0u, 0u, 0u     },
	};
	struct bpf_prog32_442 bprog;
	bprog.bf_len = 8u;
	bprog.bf_insns = (uint32_t)insns;
	if (xsys_ioctl442(bpf_fd, 0x80084267u /* BIOCSETF32 */, &bprog) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0) != 0) {
		xsys_close(bpf_fd); pf_clear_and_stop(pf_fd); xsys_close(pf_fd); return 0xd9;
	}

	/* 3. Live Dual-Stack Loopback Traffic Under Active PF Firewall + BPF Bytecode VM */
	int s_drop = make_udp4_nb(44210u);
	int s_pass = make_udp4_nb(44211u);
	int s_nois = make_udp4_nb(44213u);
	int s_tx4  = make_udp4_nb(44219u);
	int s_rx6  = make_udp6_nb(44212u);
	int s_tx6  = make_udp6_nb(44220u);
	if (s_drop < 0 || s_pass < 0 || s_nois < 0 || s_tx4 < 0 || s_rx6 < 0 || s_tx6 < 0) {
		if (s_drop >= 0) xsys_close(s_drop);
		if (s_pass >= 0) xsys_close(s_pass);
		if (s_nois >= 0) xsys_close(s_nois);
		if (s_tx4 >= 0) xsys_close(s_tx4);
		if (s_rx6 >= 0) xsys_close(s_rx6);
		if (s_tx6 >= 0) xsys_close(s_tx6);
		xsys_close(bpf_fd); pf_clear_and_stop(pf_fd); xsys_close(pf_fd);
		return 0xda;
	}

	struct sockaddr_in442 dst4;
	x_zero(&dst4, sizeof(dst4));
	dst4.sin_len = 16u;
	dst4.sin_family = 2u;
	dst4.sin_addr = bswap32_442(0x7f000001u);

	/* Transmit all 4 loopback datagrams, then yield to dlil_input_lo0 thread before polling receivers */
	dst4.sin_port = bswap16_442(44210u);
	(void)xsys_sendto442(s_tx4, "PF_BLOCK_442", 12u, 0, &dst4, sizeof(dst4));
	dst4.sin_port = bswap16_442(44213u);
	int nois_tx = xsys_sendto442(s_tx4, "BPF_NOISE_442", 13u, 0, &dst4, sizeof(dst4));
	dst4.sin_port = bswap16_442(44211u);
	int pass_tx = xsys_sendto442(s_tx4, "PFBPF442_LIVE", 13u, 0, &dst4, sizeof(dst4));

	struct sockaddr_in6_442 dst6;
	x_zero(&dst6, sizeof(dst6));
	dst6.sin6_len = 28u;
	dst6.sin6_family = 30u;
	dst6.sin6_port = bswap16_442(44212u);
	dst6.sin6_addr[15] = 1u;
	int v6_tx = xsys_sendto442(s_tx6, "PFV6_442_OK", 11u, 0, &dst6, sizeof(dst6));

	for (uint32_t y = 0u; y < 16u; y++) xsys_swtch_pri();

	char nbuf[32], rxbuf[64], v6buf[32], dbuf[32];
	x_zero(nbuf, sizeof(nbuf));
	x_zero(rxbuf, sizeof(rxbuf));
	x_zero(v6buf, sizeof(v6buf));
	x_zero(dbuf, sizeof(dbuf));

	int nois_rx = -35, pass_rx = -35, v6_rx = -35;
	for (uint32_t tr = 0u; tr < 256u; tr++) {
		if (nois_rx == -35) nois_rx = xsys_recvfrom442(s_nois, nbuf, sizeof(nbuf), 0, 0, 0);
		if (pass_rx == -35) pass_rx = xsys_recvfrom442(s_pass, rxbuf, sizeof(rxbuf), 0, 0, 0);
		if (v6_rx == -35)   v6_rx   = xsys_recvfrom442(s_rx6, v6buf, sizeof(v6buf), 0, 0, 0);
		if (nois_rx != -35 && pass_rx != -35 && v6_rx != -35) break;
		for (uint32_t y = 0u; y < 8u; y++) xsys_swtch_pri();
	}
	/* After FIFO packets 44213, 44211, and 44212 have arrived, 44210 MUST still be -EAGAIN (-35) because PF dropped it */
	int drop_rx = xsys_recvfrom442(s_drop, dbuf, sizeof(dbuf), 0, 0, 0);

	xsys_close(s_drop);
	xsys_close(s_pass);
	xsys_close(s_nois);
	xsys_close(s_tx4);
	xsys_close(s_rx6);
	xsys_close(s_tx6);

	if (drop_rx >= 0 || nois_tx != 13 || nois_rx != 13 || !x_memeq(nbuf, "BPF_NOISE_442", 13u) ||
	    pass_tx != 13 || pass_rx != 13 || !x_memeq(rxbuf, "PFBPF442_LIVE", 13u) ||
	    v6_tx != 11 || v6_rx != 11 || !x_memeq(v6buf, "PFV6_442_OK", 11u)) {
		xsys_close(bpf_fd); pf_clear_and_stop(pf_fd); xsys_close(pf_fd);
		return 0xdb;
	}

	/* Verify BPF capture buffer & BIOCGSTATS */
	x_zero(g_bpf_cap, sizeof(g_bpf_cap));
	int cap_n = xsys_read(bpf_fd, g_bpf_cap, bpf_blen);
	struct bpf_stat442 bstat;
	x_zero(&bstat, sizeof(bstat));
	int bst_rc = xsys_ioctl442(bpf_fd, 0x4008426fu /* BIOCGSTATS */, &bstat);
	xsys_close(bpf_fd);

	if (cap_n < 60 || bst_rc != 0 || bstat.bs_recv < 2u || bstat.bs_drop != 0u) {
		pf_clear_and_stop(pf_fd); xsys_close(pf_fd);
		return 0xdc;
	}
	uint32_t bh_caplen = get_u32(g_bpf_cap, 8u);
	uint16_t bh_hdrlen = get_u16(g_bpf_cap, 16u);
	if (bh_hdrlen < 18u || bh_caplen != 45u || (uint32_t)bh_hdrlen + bh_caplen > (uint32_t)cap_n) {
		pf_clear_and_stop(pf_fd); xsys_close(pf_fd);
		return 0xdc;
	}
	const uint8_t *pkt = g_bpf_cap + bh_hdrlen;
	if (get_u32(pkt, 0u) != 2u /* AF_INET */ || pkt[4u + 9u] != 17u /* UDP */ ||
	    bswap16_442(get_u16(pkt, 4u + 20u + 2u)) != 44211u ||
	    !x_memeq(pkt + 4u + 20u + 8u, "PFBPF442_LIVE", 13u)) {
		pf_clear_and_stop(pf_fd); xsys_close(pf_fd);
		return 0xdc;
	}

	/* Verify PF rule evaluations/packet counters & stateful table entries, then restore clean PF state */
	x_zero(g_pf_rule_ioc, sizeof(g_pf_rule_ioc));
	put_u32(g_pf_rule_ioc, 4u, active_ticket);
	put_u32(g_pf_rule_ioc, 12u, 0u); /* Rule 0: PF_DROP 44210 */
	int gr0 = xsys_ioctl442(pf_fd, 0xcc204407u /* DIOCGETRULE */, g_pf_rule_ioc);
	uint64_t r0_evals = get_u64(g_pf_rule_ioc, 2064u + 648u);
	uint64_t r0_pkts  = get_u64(g_pf_rule_ioc, 2064u + 656u) + get_u64(g_pf_rule_ioc, 2064u + 664u);

	x_zero(g_pf_rule_ioc, sizeof(g_pf_rule_ioc));
	put_u32(g_pf_rule_ioc, 4u, active_ticket);
	put_u32(g_pf_rule_ioc, 12u, 1u); /* Rule 1: PF_PASS 44211 */
	int gr1 = xsys_ioctl442(pf_fd, 0xcc204407u /* DIOCGETRULE */, g_pf_rule_ioc);
	uint64_t r1_pkts  = get_u64(g_pf_rule_ioc, 2064u + 656u) + get_u64(g_pf_rule_ioc, 2064u + 664u);

	x_zero(g_pf_status, sizeof(g_pf_status));
	int gst = xsys_ioctl442(pf_fd, 0xc1b84415u /* DIOCGETSTATUS */, g_pf_status);
	uint32_t pf_states = get_u32(g_pf_status, 380u);

	pf_clear_and_stop(pf_fd);
	x_zero(g_pf_status, sizeof(g_pf_status));
	int gst_after = xsys_ioctl442(pf_fd, 0xc1b84415u /* DIOCGETSTATUS */, g_pf_status);
	uint32_t running_after = get_u32(g_pf_status, 376u);
	xsys_close(pf_fd);

	if (gr0 != 0 || gr1 != 0 || gst != 0 || gst_after != 0 || running_after != 0u ||
	    r0_evals < 1ull || r0_pkts < 1ull || r1_pkts < 1ull || pf_states < 1u) {
		return 0xdd;
	}

	/* 4. Darwin VFS Metadata & Catalog Engine: getfsstat64 (347), statfs64 (345), getattrlist (220), fgetattrlist (228), getattrlistbulk (461), fsgetpath (427) */
	x_zero(g_sfs_arr, sizeof(g_sfs_arr));
	int mnt_cnt = xsys_getfsstat64(g_sfs_arr, (int)sizeof(g_sfs_arr), 2 /* MNT_NOWAIT */);
	if (mnt_cnt < 2) return 0xde;

	uint32_t root_fsid[2] = { 0u, 0u }, dev_fsid[2] = { 0u, 0u };
	int saw_root = 0, saw_dev = 0;
	for (int i = 0; i < mnt_cnt && i < 3; i++) {
		const uint8_t *sfs = g_sfs_arr + (uint32_t)i * 2168u;
		const char *fstype = (const char *)(sfs + 72u);
		const char *mnton  = (const char *)(sfs + 88u);
		if (x_streq(mnton, "/") && x_streq(fstype, "mockfs")) {
			root_fsid[0] = get_u32(sfs, 48u);
			root_fsid[1] = get_u32(sfs, 52u);
			saw_root = 1;
		} else if (x_streq(mnton, "/dev") && x_streq(fstype, "devfs")) {
			dev_fsid[0] = get_u32(sfs, 48u);
			dev_fsid[1] = get_u32(sfs, 52u);
			saw_dev = 1;
		}
	}
	if (!saw_root || !saw_dev || root_fsid[0] == 0u || dev_fsid[0] == 0u) return 0xde;

	x_zero(g_sfs_one, sizeof(g_sfs_one));
	if (xsys_statfs64("/system/build.prop", g_sfs_one) != 0 ||
	    get_u32(g_sfs_one, 48u) != root_fsid[0]) return 0xde;
	x_zero(g_sfs_one, sizeof(g_sfs_one));
	if (xsys_statfs64("/dev/pf", g_sfs_one) != 0 ||
	    get_u32(g_sfs_one, 48u) != dev_fsid[0]) return 0xde;

	struct attrlist442 al;
	x_zero(&al, sizeof(al));
	al.bitmapcount = 5u;
	al.commonattr  = 0x80000000u /* RETURNED_ATTRS */ | 0x4u /* FSID */ | 0x8u /* OBJTYPE */ | 0x2000000u /* FILEID */;
	al.fileattr    = 0x200u /* DATALENGTH */;

	uint8_t abuf[128];
	x_zero(abuf, sizeof(abuf));
	if (xsys_getattrlist("/system/build.prop", &al, abuf, sizeof(abuf), 0u) != 0) return 0xdf;
	if (get_u32(abuf, 24u) != root_fsid[0] || get_u32(abuf, 32u) != 1u /* VREG */ ||
	    get_u64(abuf, 36u) == 0ull || get_u64(abuf, 44u) < 500ull) return 0xdf;

	int self_fd = xsys_open("/tmp/pf_bpf442", 0u /* O_RDONLY */, 0u);
	if (self_fd < 0) return 0xdf;
	x_zero(abuf, sizeof(abuf));
	if (xsys_fgetattrlist(self_fd, &al, abuf, sizeof(abuf), 0u) != 0) { xsys_close(self_fd); return 0xdf; }
	uint64_t self_fileid = get_u64(abuf, 36u);
	uint64_t self_dlen   = get_u64(abuf, 44u);
	if (get_u32(abuf, 32u) != 1u /* VREG */ || self_fileid < 0x2000ull || self_dlen < 4096ull) {
		xsys_close(self_fd);
		return 0xdf;
	}

	/* SYS_fsgetpath (427) across mockfs root (/), devfs root (/dev), and live /tmp/pf_bpf442 fileid */
	char pbuf[128];
	x_zero(pbuf, sizeof(pbuf));
	int fp_root = xsys_fsgetpath(pbuf, sizeof(pbuf), root_fsid, 2ull);
	if (fp_root < 2 || !x_streq(pbuf, "/")) { xsys_close(self_fd); return 0xe0; }

	x_zero(pbuf, sizeof(pbuf));
	int fp_dev = xsys_fsgetpath(pbuf, sizeof(pbuf), dev_fsid, 2ull);
	if (fp_dev < 5 || !x_streq(pbuf, "/dev")) { xsys_close(self_fd); return 0xe0; }

	x_zero(pbuf, sizeof(pbuf));
	int fp_self = xsys_fsgetpath(pbuf, sizeof(pbuf), root_fsid, self_fileid);
	xsys_close(self_fd);
	if (fp_self < 15 || !x_streq(pbuf, "/tmp/pf_bpf442")) return 0xe0;

	/* SYS_getattrlistbulk (461) on /system (eMMC ext4) and /tmp (mockfs RAM dir) */
	struct attrlist442 bal;
	x_zero(&bal, sizeof(bal));
	bal.bitmapcount = 5u;
	bal.commonattr  = 0x80000000u /* RETURNED_ATTRS */ | 0x1u /* NAME */ | 0x8u /* OBJTYPE */ | 0x2000000u /* FILEID */;
	bal.fileattr    = 0x200u /* DATALENGTH */;

	int sys_dfd = xsys_open("/system", 0u, 0u);
	if (sys_dfd < 0) return 0xe1;
	x_zero(g_bulk_buf, sizeof(g_bulk_buf));
	int sys_bcnt = xsys_getattrlistbulk(sys_dfd, &bal, g_bulk_buf, sizeof(g_bulk_buf), 0ull);
	xsys_close(sys_dfd);
	if (sys_bcnt < 3) return 0xe1;

	int saw_bprop = 0, saw_sbin = 0;
	uint32_t boff = 0u;
	for (int bi = 0; bi < sys_bcnt; bi++) {
		if (boff + 24u > sizeof(g_bulk_buf)) break;
		uint32_t rlen = get_u32(g_bulk_buf, boff);
		if (rlen < 24u || boff + rlen > sizeof(g_bulk_buf)) break;
		uint32_t rcmn  = get_u32(g_bulk_buf, boff + 4u);
		uint32_t rfile = get_u32(g_bulk_buf, boff + 16u);
		uint32_t cur = boff + 24u;
		const char *ename = 0;
		uint32_t etype = 0u;
		uint64_t edlen = 0ull;
		if (rcmn & 0x1u) {
			int32_t noff = (int32_t)get_u32(g_bulk_buf, cur);
			ename = (const char *)(g_bulk_buf + cur) + noff;
			cur += 8u;
		}
		if (rcmn & 0x8u) { etype = get_u32(g_bulk_buf, cur); cur += 4u; }
		if (rcmn & 0x2000000u) { cur += 8u; }
		if (rfile & 0x200u) { edlen = get_u64(g_bulk_buf, cur); cur += 8u; }
		if (ename && x_streq(ename, "build.prop") && etype == 1u && edlen > 500ull) saw_bprop = 1;
		if (ename && x_streq(ename, "bin") && etype == 2u) saw_sbin = 1;
		boff += rlen;
	}
	if (!saw_bprop || !saw_sbin) return 0xe1;

	int tmp_dfd = xsys_open("/tmp", 0u, 0u);
	if (tmp_dfd < 0) return 0xe1;
	x_zero(g_bulk_buf, sizeof(g_bulk_buf));
	int tmp_bcnt = xsys_getattrlistbulk(tmp_dfd, &bal, g_bulk_buf, sizeof(g_bulk_buf), 0ull);
	xsys_close(tmp_dfd);
	if (tmp_bcnt < 2) return 0xe1;

	int saw_self_bulk = 0;
	boff = 0u;
	for (int bi = 0; bi < tmp_bcnt; bi++) {
		if (boff + 24u > sizeof(g_bulk_buf)) break;
		uint32_t rlen = get_u32(g_bulk_buf, boff);
		if (rlen < 24u || boff + rlen > sizeof(g_bulk_buf)) break;
		uint32_t rcmn  = get_u32(g_bulk_buf, boff + 4u);
		uint32_t cur = boff + 24u;
		const char *ename = 0;
		uint32_t etype = 0u;
		uint64_t efid = 0ull;
		if (rcmn & 0x1u) {
			int32_t noff = (int32_t)get_u32(g_bulk_buf, cur);
			ename = (const char *)(g_bulk_buf + cur) + noff;
			cur += 8u;
		}
		if (rcmn & 0x8u) { etype = get_u32(g_bulk_buf, cur); cur += 4u; }
		if (rcmn & 0x2000000u) { efid = get_u64(g_bulk_buf, cur); cur += 8u; }
		if (ename && x_streq(ename, "pf_bpf442") && etype == 1u && efid == self_fileid) saw_self_bulk = 1;
		boff += rlen;
	}
	if (!saw_self_bulk) return 0xe1;

	/* 5. Guarded Mach XPC Handshake + 4-Core GCD Workqueue + ST7789 Emerald-Spring Band 84..108 (0x07f0) */
	uint32_t bs = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xe2;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4420beefu, 0u, &gport) != 0 || gport == 0u) return 0xe2;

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
	reg_msg.id = 0x4421;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe3;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xe3;
	if (req_msg.id != 0x4422 || req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u) return 0xe3;
	uint32_t reply_port = req_msg.remote;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "pf_bpf_vfs", 10u)) return 0xe4;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	    vt != 3u || tk_len != 8u || !x_memeq(tk_ptr, "PFBPF442", 8u)) return 0xe4;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t wfn = (uint32_t)&wq_pf_bpf_worker;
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
	if (xui_render_and_hash(84u, 108u, 0x07f0u /* Emerald-Spring */, &fb_hash) != 0 || fb_hash == 0u) return 0xe5;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe6;
	uint64_t total_bulk = (uint64_t)(uint32_t)(sys_bcnt + tmp_bcnt);
	struct xcf_kv442 kvs[6] = {
		{ "status",   2u, 0ull,                    "PB442", 5u },
		{ "wq_xor",   1u, (uint64_t)g_plug_xor,    0,       0u },
		{ "pf_drop",  1u, r0_pkts,                 0,       0u },
		{ "pf_pass",  1u, r1_pkts,                 0,       0u },
		{ "bpf_recv", 1u, (uint64_t)bstat.bs_recv, 0,       0u },
		{ "bulk_cnt", 1u, total_bulk,              0,       0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 6u);
	if (bp_len <= 48) return 0xe6;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4423;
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
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4424) return 0xe6;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4420beefu, 0u) != 0) return 0xe6;
	xsys_mach_port_dealloc(tk, rport);
	return 0x76;
}
