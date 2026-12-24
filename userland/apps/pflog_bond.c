/*
 * Milestone #453: userland/apps/pflog_bond.c (/tmp/pflog_bond453, armv7k MH_PIE, 0 blx, exit 0x82)
 * 1. Darwin pflog0 (PFLOG=1, DLT_PFLOG=117) Live Stateful Firewall Audit Capture via /dev/pf + /dev/bpf0
 * 2. IEEE 802.3ad Ethernet Link Aggregation (BOND=1, bond0 Static LAG over feth0 <-> feth1) + Live UDPv4 Transit
 * 3. Mach 4x Cortex-A7 host_processor_info (MIG 204 -> 304 OOL) & Real-Time/Precedence thread_policy_set/get (MIG 3617/3618)
 * 4. BSD Kernel Process Execution Accounting (SYS_acct 51 -> exit1 -> acct_process IO_APPEND struct acct)
 * 5. Guard-Authenticated Positional/Vectored Writes (guarded_pwrite_np 486 / guarded_writev_np 487),
 *    Monotonic Thread CPU Runtime (thread_selfusage 482) & Footprint Interval Reset (proc_rlimit_control 446)
 * 6. 4-Core GCD Workqueue + dlclose + ST7789 Sapphire-Azure Band 228..252 (0x03ff) + XPC1 CoW OOL bplist00
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv453 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in453 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct ifreq32_453 {
	char ifr_name[16];
	union {
		struct sockaddr_in453 ifru_addr;
		int16_t ifru_flags[2];
		uint32_t ifru_data;
	} ifr_ifru;
};

struct in_aliasreq453 {
	char ifra_name[16];
	struct sockaddr_in453 ifra_addr;
	struct sockaddr_in453 ifra_dstaddr;
	struct sockaddr_in453 ifra_mask;
};

struct if_fake_req453 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct ifdrv32_453 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

/* bsd/net/if_bond_var.h (#pragma pack(4)): sizeof(if_bond_req) == 40, sizeof(if_bond_status) == 68 */
struct if_bond_status_req453 {
	int32_t  ibsr_version;
	int32_t  ibsr_total;
	int32_t  ibsr_count;
	uint32_t ibsru_buffer;
	uint32_t ibsru_buffer_hi;
	uint16_t ibsr_key;
	uint8_t  ibsr_mode;
	uint8_t  ibsr_reserved0;
	uint32_t ibsr_reserved[3];
};

struct if_bond_req453 {
	uint32_t ibr_op;
	union {
		char                         ibru_if_name[16];
		struct if_bond_status_req453 ibru_status;
		int32_t                      ibru_int_val;
	} ibr_ibru;
};

struct if_bond_partner_state453 {
	uint8_t  ibps_system[6];
	uint16_t ibps_system_priority;
	uint16_t ibps_key;
	uint16_t ibps_port;
	uint16_t ibps_port_priority;
	uint8_t  ibps_state;
	uint8_t  ibps_reserved1;
};

struct if_bond_status453 {
	char                            ibs_if_name[16];
	uint16_t                        ibs_port_priority;
	uint8_t                         ibs_state;
	uint8_t                         ibs_selected_state;
	struct if_bond_partner_state453 ibs_partner_state;
	uint32_t                        ibs_reserved[8];
};

struct iovec32_453 {
	uint32_t iov_base;
	uint32_t iov_len;
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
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
extern int xsys_close(int fd);
extern int xsys_guarded_open(const char *path, const uint64_t *guard, uint32_t gflags, int flags, int mode);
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
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern uint32_t xsys_host_self452(void);

extern int xsys_acct453(const char *path);
extern int xsys_proc_rlimit_ctl453(int pid, int flavor, uint32_t arg);
extern int xsys_thread_selfusage453(uint64_t *out_usage);
extern int xsys_guarded_pwrite453(int fd, const uint64_t *guard, const void *buf, uint32_t nbyte, uint64_t offset);
extern int xsys_guarded_writev453(int fd, const uint64_t *guard, const void *iovp, int iovcnt);
extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern int xsys_unlink453(const char *path);
extern void xsys_exit453(int code);

static volatile uint32_t g_ctor453 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_pf_trans[16];
static uint8_t g_pf_transe[1032];
static uint8_t g_pf_pool[1136];
static uint8_t g_pf_rule_ioc[3104];
static uint8_t g_bpf_buf[4096];

__attribute__((constructor))
static void pflogbond453_ctor(void) {
	g_ctor453 = xsys_step_order(2u);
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

static inline uint16_t bswap16_453(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint32_t bswap32_453(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static inline void put_u16(uint8_t *b, uint32_t off, uint16_t v) { x_memcpy(b + off, &v, 2u); }
static inline void put_u32(uint8_t *b, uint32_t off, uint32_t v) { x_memcpy(b + off, &v, 4u); }
static inline uint16_t get_u16(const uint8_t *b, uint32_t off) { uint16_t v; x_memcpy(&v, b + off, 2u); return v; }
static inline uint32_t get_u32(const uint8_t *b, uint32_t off) { uint32_t v; x_memcpy(&v, b + off, 4u); return v; }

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

static void wq_pflog_bond_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4530u + slot, 0xd453u ^ (slot << 4));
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

static int if_create453(int s, const char *ifname) {
	struct ifreq32_453 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy453(int s, const char *ifname) {
	struct ifreq32_453 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

static int if_set_up453(int s, const char *ifname) {
	struct ifreq32_453 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags[0] |= 0x1; /* IFF_UP */
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_set_ipv4_453(int s, const char *ifname, uint32_t ip_host, uint32_t bcast_host, uint32_t mask_host) {
	struct in_aliasreq453 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u; ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = bswap32_453(ip_host);
	ifra.ifra_dstaddr.sin_len = 16u; ifra.ifra_dstaddr.sin_family = 2u;
	ifra.ifra_dstaddr.sin_addr = bswap32_453(bcast_host);
	ifra.ifra_mask.sin_len = 16u; ifra.ifra_mask.sin_family = 2u;
	ifra.ifra_mask.sin_addr = bswap32_453(mask_host);
	return xsys_ioctl442(s, 0x8040691au /* SIOCAIFADDR */, &ifra);
}

static void pf_clear_and_stop453(int pf_fd) {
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
}

/* MIG 204: host_processor_info (36B req -> 56B complex OOL rep) */
static int mig_host_proc_info453(uint32_t hport, uint32_t rport, int32_t flavor,
                                 uint32_t *out_ncpu, uint32_t *out_va, uint32_t *out_bytes, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t flavor;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr;
		uint32_t ool_size;
		uint8_t  dealloc, copy, pad1, type;
		uint8_t  ndr[8];
		uint32_t proc_cnt;
		uint32_t info_cnt;
		uint8_t  tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 36u;
	req.remote = hport;
	req.local = rport;
	req.id = 204;
	req.ndr[4] = 1u;
	req.flavor = flavor;
	if (xsys_mach_msg(&req, 1u, 36u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 2000u) != 0) return -2;
	if (rep.id != 304 || (rep.bits & 0x80000000u) == 0u || rep.desc_cnt != 1u || rep.ool_addr == 0u) return -3;
	*out_ncpu  = rep.proc_cnt;
	*out_va    = rep.ool_addr;
	*out_bytes = rep.ool_size;
	*out_cnt   = rep.info_cnt;
	return 0;
}

/* MIG 3617: thread_policy_set (40 + 4*cnt B req -> 36 B rep) */
static int mig_thr_policy_set453(uint32_t tport, uint32_t rport, uint32_t flavor, const int32_t *vals, uint32_t cnt) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t flavor;
		uint32_t cnt;
		int32_t info[16];
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	if (cnt > 16u) return -1;
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	uint32_t msz = 40u + 4u * cnt;
	req.bits = 19u | (21u << 8);
	req.size = msz;
	req.remote = tport;
	req.local = rport;
	req.id = 3617;
	req.ndr[4] = 1u;
	req.flavor = flavor;
	req.cnt = cnt;
	for (uint32_t i = 0u; i < cnt; i++) req.info[i] = vals[i];
	if (xsys_mach_msg(&req, 1u, msz, 0u, 0u, 0u) != 0) return -2;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 2000u) != 0) return -3;
	if (rep.id != 3717 || rep.ret != 0) return -4;
	return 0;
}

/* MIG 3618: thread_policy_get (44 B req -> 44 + 4*cnt B rep) */
static int mig_thr_policy_get453(uint32_t tport, uint32_t rport, uint32_t flavor, uint32_t req_cnt,
                                 int32_t *inout_default, int32_t *out_vals) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t flavor;
		uint32_t cnt;
		int32_t get_default;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		int32_t raw[18];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	if (req_cnt > 16u) return -1;
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 44u;
	req.remote = tport;
	req.local = rport;
	req.id = 3618;
	req.ndr[4] = 1u;
	req.flavor = flavor;
	req.cnt = req_cnt;
	req.get_default = *inout_default;
	if (xsys_mach_msg(&req, 1u, 44u, 0u, 0u, 0u) != 0) return -2;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 2000u) != 0) return -3;
	if (rep.id != 3718 || rep.ret != 0 || rep.cnt < req_cnt || rep.cnt > 16u) return -4;
	for (uint32_t i = 0u; i < req_cnt; i++) out_vals[i] = rep.raw[i];
	*inout_default = rep.raw[rep.cnt];
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor453 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--pflog-bond-453")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t hport = xsys_host_self452();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || hport == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_pflog_bond_worker, s, 1u) != 0) return 0xd3;
	}

	/* === 1. Darwin pflog0 (PFLOG=1, DLT_PFLOG=117) Live Stateful Firewall Audit Capture === */
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xd4;
	if_destroy453(ctl_s, "pflog0");
	if (if_create453(ctl_s, "pflog0") != 0 || if_set_up453(ctl_s, "pflog0") != 0) {
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd4;
	}

	int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf_fd < 0) { if_destroy453(ctl_s, "pflog0"); xsys_close(ctl_s); return 0xd5; }
	(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	uint32_t req_blen = 4096u, bpf_dlt = 0u, one = 1u;
	struct ifreq32_453 bifr;
	x_zero(&bifr, sizeof(bifr));
	x_strcopy(bifr.ifr_name, "pflog0", 16u);
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &bifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 ||
	    bpf_dlt != 117u /* DLT_PFLOG */) {
		xsys_close(bpf_fd);
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd5;
	}

	int pf_fd = xsys_open("/dev/pf", 2u /* O_RDWR */, 0u);
	if (pf_fd < 0) {
		xsys_close(bpf_fd);
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd6;
	}
	pf_clear_and_stop453(pf_fd);
	x_zero(g_pf_transe, sizeof(g_pf_transe));
	x_zero(g_pf_trans, sizeof(g_pf_trans));
	put_u32(g_pf_transe, 0u, 1u);
	put_u32(g_pf_trans, 0u, 1u);
	put_u32(g_pf_trans, 4u, 1032u);
	put_u32(g_pf_trans, 8u, (uint32_t)g_pf_transe);
	x_zero(g_pf_pool, sizeof(g_pf_pool));
	if (xsys_ioctl442(pf_fd, 0xc0104451u /* DIOCXBEGIN */, g_pf_trans) != 0 ||
	    xsys_ioctl442(pf_fd, 0xc4704433u /* DIOCBEGINADDRS */, g_pf_pool) != 0) {
		pf_clear_and_stop453(pf_fd);
		xsys_close(pf_fd);
		xsys_close(bpf_fd);
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd6;
	}
	uint32_t pf_ticket = get_u32(g_pf_transe, 1028u);
	uint32_t pool_ticket = get_u32(g_pf_pool, 4u);

	x_zero(g_pf_rule_ioc, sizeof(g_pf_rule_ioc));
	put_u32(g_pf_rule_ioc, 4u, pf_ticket);
	put_u32(g_pf_rule_ioc, 8u, pool_ticket);
	uint8_t *pr = g_pf_rule_ioc + 2064u;
	put_u16(pr, 64u + 48u, bswap16_453(14539u));
	pr[64u + 52u] = 2u;    /* PF_OP_EQ */
	x_strcopy((char *)(pr + 256u), "lo0", 16u);
	pr[1004u] = 1u;        /* PF_DROP */
	pr[1005u] = 0u;        /* PF_INOUT */
	pr[1006u] = 1u;        /* PF_LOG */
	pr[1007u] = 0u;        /* logif = 0 -> pflog0 */
	pr[1008u] = 1u;        /* quick = 1 */
	pr[1013u] = 2u;        /* AF_INET */
	pr[1014u] = 17u;       /* IPPROTO_UDP */
	if (xsys_ioctl442(pf_fd, 0xcc204404u /* DIOCADDRULE */, g_pf_rule_ioc) != 0 ||
	    xsys_ioctl442(pf_fd, 0xc0104452u /* DIOCXCOMMIT */, g_pf_trans) != 0 ||
	    xsys_ioctl442(pf_fd, 0x20004401u /* DIOCSTART */, 0) != 0) {
		pf_clear_and_stop453(pf_fd);
		xsys_close(pf_fd);
		xsys_close(bpf_fd);
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd6;
	}

	int pfrx_s = xsys_socket442(2, 2, 17);
	int pftx_s = xsys_socket442(2, 2, 17);
	struct sockaddr_in453 lo_dst;
	x_zero(&lo_dst, sizeof(lo_dst));
	lo_dst.sin_len = 16u;
	lo_dst.sin_family = 2u;
	lo_dst.sin_port = bswap16_453(14539u);
	lo_dst.sin_addr = bswap32_453(0x7f000001u);
	if (pfrx_s < 0 || pftx_s < 0 ||
	    xsys_fcntl442(pfrx_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */) < 0 ||
	    xsys_bind442(pfrx_s, &lo_dst, sizeof(lo_dst)) != 0) {
		if (pfrx_s >= 0) xsys_close(pfrx_s);
		if (pftx_s >= 0) xsys_close(pftx_s);
		pf_clear_and_stop453(pf_fd);
		xsys_close(pf_fd);
		xsys_close(bpf_fd);
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd7;
	}
	const char *pf_msg = "PFLOG453_DROP_AUDIT!";
	(void)xsys_sendto442(pftx_s, pf_msg, 20u, 0, &lo_dst, sizeof(lo_dst));
	uint8_t drop_rx[64];
	int drop_rc = xsys_recvfrom442(pfrx_s, drop_rx, sizeof(drop_rx), 0, 0, 0);
	xsys_close(pftx_s);
	xsys_close(pfrx_s);
	if (drop_rc != -35 /* -EAGAIN */) {
		pf_clear_and_stop453(pf_fd);
		xsys_close(pf_fd);
		xsys_close(bpf_fd);
		if_destroy453(ctl_s, "pflog0");
		xsys_close(ctl_s);
		return 0xd7;
	}

	x_zero(g_bpf_buf, sizeof(g_bpf_buf));
	int bpf_rn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
	xsys_close(bpf_fd);
	pf_clear_and_stop453(pf_fd);
	xsys_close(pf_fd);
	if_destroy453(ctl_s, "pflog0");
	if (bpf_rn < 90) { xsys_close(ctl_s); return 0xd8; }
	uint16_t bh_hdrlen = get_u16(g_bpf_buf, 16u);
	uint32_t bh_caplen = get_u32(g_bpf_buf, 8u);
	if (bh_hdrlen < 18u || bh_hdrlen > 32u || (uint32_t)bh_hdrlen + bh_caplen > (uint32_t)bpf_rn || bh_caplen < 92u) {
		xsys_close(ctl_s);
		return 0xd8;
	}
	const uint8_t *pfl = g_bpf_buf + bh_hdrlen;
	int found_pf_payload = 0;
	for (uint32_t off = 60u; off + 20u <= bh_caplen; off++) {
		if (x_memeq(pfl + off, pf_msg, 20u)) { found_pf_payload = 1; break; }
	}
	if (pfl[0] != 61u /* PFLOG_REAL_HDRLEN */ || pfl[1] != 2u /* AF_INET */ ||
	    pfl[2] != 1u /* PF_DROP */ || !x_streq((const char *)(pfl + 4u), "lo0") ||
	    !found_pf_payload) {
		xsys_close(ctl_s);
		return 0xd8;
	}

	/* === 2. IEEE 802.3ad Ethernet Link Aggregation (BOND=1, bond0 Static LAG over feth0 <-> feth1) === */
	if_destroy453(ctl_s, "bond0");
	if_destroy453(ctl_s, "feth0");
	if_destroy453(ctl_s, "feth1");
	if (if_create453(ctl_s, "feth0") != 0 || if_create453(ctl_s, "feth1") != 0) {
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xd9;
	}
	struct if_fake_req453 freq;
	struct ifdrv32_453 ifd;
	x_zero(&freq, sizeof(freq));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
	x_zero(&ifd, sizeof(ifd));
	x_strcopy(ifd.ifd_name, "feth0", 16u);
	ifd.ifd_cmd = 1u; /* IF_FAKE_S_CMD_SET_PEER */
	ifd.ifd_len = sizeof(freq); /* 160 B */
	ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) != 0 ||
	    if_set_up453(ctl_s, "feth0") != 0 || if_set_up453(ctl_s, "feth1") != 0) {
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xd9;
	}

	if (if_create453(ctl_s, "bond0") != 0) {
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xda;
	}
	struct if_bond_req453 ibr;
	struct ifreq32_453 bond_ifr;
	x_zero(&ibr, sizeof(ibr));
	ibr.ibr_op = 5u; /* IF_BOND_OP_SET_MODE */
	ibr.ibr_ibru.ibru_int_val = 1; /* IF_BOND_MODE_STATIC */
	x_zero(&bond_ifr, sizeof(bond_ifr));
	x_strcopy(bond_ifr.ifr_name, "bond0", 16u);
	bond_ifr.ifr_ifru.ifru_data = (uint32_t)&ibr;
	if (xsys_ioctl442(ctl_s, 0x80206946u /* SIOCSIFBOND */, &bond_ifr) != 0) {
		if_destroy453(ctl_s, "bond0");
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xda;
	}
	x_zero(&ibr, sizeof(ibr));
	ibr.ibr_op = 1u; /* IF_BOND_OP_ADD_INTERFACE */
	x_strcopy(ibr.ibr_ibru.ibru_if_name, "feth0", 16u);
	if (xsys_ioctl442(ctl_s, 0x80206946u /* SIOCSIFBOND */, &bond_ifr) != 0 ||
	    if_set_up453(ctl_s, "bond0") != 0) {
		if_destroy453(ctl_s, "bond0");
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xda;
	}

	struct if_bond_status453 ibs;
	x_zero(&ibs, sizeof(ibs));
	x_zero(&ibr, sizeof(ibr));
	ibr.ibr_op = 3u; /* IF_BOND_OP_GET_STATUS */
	ibr.ibr_ibru.ibru_status.ibsr_version = 1;
	ibr.ibr_ibru.ibru_status.ibsr_count = 1;
	ibr.ibr_ibru.ibru_status.ibsru_buffer = (uint32_t)&ibs;
	bond_ifr.ifr_ifru.ifru_data = (uint32_t)&ibr;
	if (xsys_ioctl442(ctl_s, 0xc0206947u /* SIOCGIFBOND */, &bond_ifr) != 0 ||
	    ibr.ibr_ibru.ibru_status.ibsr_mode != 1u ||
	    ibr.ibr_ibru.ibru_status.ibsr_total != 1 ||
	    !x_streq(ibs.ibs_if_name, "feth0") ||
	    ibs.ibs_selected_state != 1u /* SelectedState_SELECTED */) {
		if_destroy453(ctl_s, "bond0");
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdb;
	}
	uint32_t bond_sel = (uint32_t)ibs.ibs_selected_state;

	if (if_set_ipv4_453(ctl_s, "bond0", 0x0a350001u, 0x0a3500ffu, 0xffffff00u) != 0 ||
	    if_set_ipv4_453(ctl_s, "feth1", 0x0a350002u, 0x0a3500ffu, 0xffffff00u) != 0) {
		if_destroy453(ctl_s, "bond0");
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdc;
	}

	int brx_s = xsys_socket442(2, 2, 17);
	int btx_s = xsys_socket442(2, 2, 17);
	int bbpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	struct sockaddr_in453 b_any, b_dst, b_from;
	x_zero(&b_any, sizeof(b_any));
	b_any.sin_len = 16u; b_any.sin_family = 2u; b_any.sin_port = bswap16_453(14540u); b_any.sin_addr = 0u;
	x_zero(&b_dst, sizeof(b_dst));
	b_dst.sin_len = 16u; b_dst.sin_family = 2u; b_dst.sin_port = bswap16_453(14540u); b_dst.sin_addr = bswap32_453(0xeffc0453u /* 239.252.4.83 */);
	struct { uint32_t imr_multiaddr; uint32_t imr_interface; } b_mr;
	b_mr.imr_multiaddr = bswap32_453(0xeffc0453u);
	b_mr.imr_interface = bswap32_453(0x0a350002u /* feth1 10.53.0.2 */);
	uint32_t b_mif = bswap32_453(0x0a350001u /* bond0 10.53.0.1 */);
	uint8_t b_mttl = 1u, b_mloop = 0u; /* IP_MULTICAST_LOOP=0 forces physical bond0->feth0->feth1 L2 transit! */
	int reuse_one = 1;
	if (brx_s < 0 || btx_s < 0 || bbpf_fd < 0) {
		if (brx_s >= 0) xsys_close(brx_s);
		if (btx_s >= 0) xsys_close(btx_s);
		if (bbpf_fd >= 0) xsys_close(bbpf_fd);
		if_destroy453(ctl_s, "bond0");
		if_destroy453(ctl_s, "feth0");
		if_destroy453(ctl_s, "feth1");
		xsys_close(ctl_s);
		return 0xdd;
	}
	(void)xsys_fcntl442(brx_s, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_fcntl442(bbpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
	(void)xsys_setsockopt449(brx_s, 0xffff, 0x0200 /* SO_REUSEPORT */, &reuse_one, 4u);
	x_zero(&bifr, sizeof(bifr));
	x_strcopy(bifr.ifr_name, "feth1", 16u);
	(void)xsys_ioctl442(bbpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen);
	(void)xsys_ioctl442(bbpf_fd, 0x8020426cu /* BIOCSETIF */, &bifr);
	(void)xsys_ioctl442(bbpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one);
	(void)xsys_ioctl442(bbpf_fd, 0x20004269u /* BIOCPROMISC */, 0);
	(void)xsys_ioctl442(bbpf_fd, 0x20004268u /* BIOCFLUSH */, 0);

	const char *bond_msg = "BOND453_LAG_STATIC_OK!";
	int bond_got = -1, bbpf_n = -1;
	if (xsys_bind442(brx_s, &b_any, 16u) == 0 &&
	    xsys_setsockopt449(brx_s, 0, 12 /* IP_ADD_MEMBERSHIP */, &b_mr, 8u) == 0 &&
	    xsys_setsockopt449(btx_s, 0, 9  /* IP_MULTICAST_IF */, &b_mif, 4u) == 0 &&
	    xsys_setsockopt449(btx_s, 0, 10 /* IP_MULTICAST_TTL */, &b_mttl, 1u) == 0 &&
	    xsys_setsockopt449(btx_s, 0, 11 /* IP_MULTICAST_LOOP */, &b_mloop, 1u) == 0 &&
	    xsys_sendto442(btx_s, bond_msg, 22u, 0, &b_dst, 16u) == 22) {
		uint8_t bond_rx[64];
		for (uint32_t att = 0u; att < 128u; att++) {
			x_zero(bond_rx, sizeof(bond_rx));
			x_zero(&b_from, sizeof(b_from));
			uint32_t flen = sizeof(b_from);
			int rn = xsys_recvfrom442(brx_s, bond_rx, sizeof(bond_rx), 0, &b_from, &flen);
			if (rn == 22 && x_memeq(bond_rx, bond_msg, 22u) && b_from.sin_addr == bswap32_453(0x0a350001u)) {
				bond_got = rn;
				break;
			}
			xsys_swtch_pri();
		}
		x_zero(g_bpf_buf, sizeof(g_bpf_buf));
		bbpf_n = xsys_read(bbpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
	}
	xsys_close(bbpf_fd);
	xsys_close(btx_s);
	xsys_close(brx_s);
	if_destroy453(ctl_s, "bond0");
	if_destroy453(ctl_s, "feth0");
	if_destroy453(ctl_s, "feth1");
	xsys_close(ctl_s);
	if (bond_got != 22 || bbpf_n <= 40) return 0xdd;

	/* === 3. Mach 4x Cortex-A7 host_processor_info (MIG 204) & Real-Time/Precedence thread_policy (MIG 3617/3618) === */
	uint32_t ncpu = 0u, pva = 0u, psz = 0u, pcnt = 0u;
	if (mig_host_proc_info453(hport, rport, 1 /* PROCESSOR_BASIC_INFO */, &ncpu, &pva, &psz, &pcnt) != 0 ||
	    ncpu != 4u || pcnt != 20u || psz < 80u) {
		if (pva != 0u && psz != 0u) (void)xsys_vm_deallocate(tk, pva, psz);
		return 0xde;
	}
	const int32_t *bi = (const int32_t *)pva;
	int basic_ok = 1;
	for (uint32_t c = 0u; c < 4u; c++) {
		const int32_t *ci = bi + (c * 5u);
		if (ci[0] != 12 /* CPU_TYPE_ARM */ || ci[2] != 1 /* running */ || ci[3] != (int32_t)c) basic_ok = 0;
		if (c == 0u && ci[4] != 1 /* is_master */) basic_ok = 0;
	}
	(void)xsys_vm_deallocate(tk, pva, psz);
	if (!basic_ok) return 0xde;

	ncpu = 0u; pva = 0u; psz = 0u; pcnt = 0u;
	if (mig_host_proc_info453(hport, rport, 2 /* PROCESSOR_CPU_LOAD_INFO */, &ncpu, &pva, &psz, &pcnt) != 0 ||
	    ncpu != 4u || pcnt != 16u || psz < 64u) {
		if (pva != 0u && psz != 0u) (void)xsys_vm_deallocate(tk, pva, psz);
		return 0xdf;
	}
	const uint32_t *li = (const uint32_t *)pva;
	uint64_t cpu_ticks = 0ull;
	for (uint32_t i = 0u; i < 16u; i++) cpu_ticks += (uint64_t)li[i];
	(void)xsys_vm_deallocate(tk, pva, psz);
	if (cpu_ticks == 0ull) return 0xdf;

	uint32_t tport = xsys_thread_self();
	if (tport == 0u) return 0xe0;
	int32_t prec_set = 6, prec_get = 0, gdef = 0;
	if (mig_thr_policy_set453(tport, rport, 3u /* THREAD_PRECEDENCE_POLICY */, &prec_set, 1u) != 0 ||
	    mig_thr_policy_get453(tport, rport, 3u /* THREAD_PRECEDENCE_POLICY */, 1u, &gdef, &prec_get) != 0 ||
	    prec_get != 6) {
		xsys_mach_port_dealloc(tk, tport);
		return 0xe0;
	}
	int32_t tc_def[4] = { 0, 0, 0, 0 };
	gdef = 1;
	if (mig_thr_policy_get453(tport, rport, 2u /* THREAD_TIME_CONSTRAINT_POLICY */, 4u, &gdef, tc_def) != 0 ||
	    tc_def[1] <= 0 || tc_def[2] < tc_def[1]) {
		xsys_mach_port_dealloc(tk, tport);
		return 0xe0;
	}
	int32_t tc_set[4] = { tc_def[2] * 2, tc_def[1], tc_def[2], 1 };
	int32_t tc_rd[4] = { 0, 0, 0, 0 };
	gdef = 0;
	if (mig_thr_policy_set453(tport, rport, 2u /* THREAD_TIME_CONSTRAINT_POLICY */, tc_set, 4u) != 0 ||
	    mig_thr_policy_get453(tport, rport, 2u /* THREAD_TIME_CONSTRAINT_POLICY */, 4u, &gdef, tc_rd) != 0 ||
	    gdef != 0 || tc_rd[0] != tc_set[0] || tc_rd[2] != tc_set[2]) {
		xsys_mach_port_dealloc(tk, tport);
		return 0xe0;
	}
	int32_t ext_ts = 1, prec_zero = 0;
	(void)mig_thr_policy_set453(tport, rport, 1u /* THREAD_EXTENDED_POLICY */, &ext_ts, 1u);
	(void)mig_thr_policy_set453(tport, rport, 3u /* THREAD_PRECEDENCE_POLICY */, &prec_zero, 1u);
	xsys_mach_port_dealloc(tk, tport);

	/* === 4. BSD Kernel Process Execution Accounting (SYS_acct = 51) === */
	(void)xsys_unlink453("/tmp/acct453.dat");
	int afd_c = xsys_open("/tmp/acct453.dat", 0x0601u /* O_WRONLY|O_CREAT|O_TRUNC */, 0600u);
	if (afd_c < 0) return 0xe1;
	xsys_close(afd_c);
	if (xsys_acct453("/tmp/acct453.dat") != 0) {
		(void)xsys_unlink453("/tmp/acct453.dat");
		return 0xe1;
	}
	int32_t ac_child = 0;
	int ac_pid = xsys_fork_pair453(&ac_child);
	if (ac_pid < 0) {
		(void)xsys_acct453((const char *)0);
		(void)xsys_unlink453("/tmp/acct453.dat");
		return 0xe2;
	}
	if (ac_child) {
		xsys_exit453(0x4d);
	}
	int ac_st = 0;
	if (xsys_wait4_453(ac_pid, &ac_st, 0) != ac_pid || ((ac_st >> 8) & 0xff) != 0x4d ||
	    xsys_acct453((const char *)0) != 0) {
		(void)xsys_acct453((const char *)0);
		(void)xsys_unlink453("/tmp/acct453.dat");
		return 0xe2;
	}
	int afd_r = xsys_open("/tmp/acct453.dat", 0u /* O_RDONLY */, 0u);
	uint8_t acct_rec[64];
	x_zero(acct_rec, sizeof(acct_rec));
	int acct_rn = (afd_r >= 0) ? xsys_read(afd_r, acct_rec, sizeof(acct_rec)) : -1;
	if (afd_r >= 0) xsys_close(afd_r);
	(void)xsys_unlink453("/tmp/acct453.dat");
	if (acct_rn < 36 || acct_rn > 40 || !x_memeq(acct_rec, "pflog_bon", 9u) ||
	    get_u32(acct_rec, 20u) != 0u /* ac_uid == 0 */ ||
	    get_u32(acct_rec, 24u) != 0u /* ac_gid == 0 */) {
		return 0xe3;
	}

	/* === 5. SYS_thread_selfusage (482), SYS_proc_rlimit_control (446) & Guarded Positional/Vectored Writes (486/487) === */
	uint64_t usage0 = 0ull, usage1 = 0ull;
	if (xsys_thread_selfusage453(&usage0) != 0 || usage0 == 0ull) return 0xe4;
	volatile uint32_t spin_acc = 0x453u;
	for (uint32_t i = 0u; i < 4096u; i++) spin_acc = (spin_acc * 33u) ^ i;
	if (xsys_thread_selfusage453(&usage1) != 0 || usage1 < usage0) return 0xe4;
	if (xsys_proc_rlimit_ctl453(-1, 4 /* RLIMIT_FOOTPRINT_INTERVAL */, 1u /* FOOTPRINT_INTERVAL_RESET */) != 0) return 0xe4;

	(void)xsys_unlink453("/tmp/gpwrite453.dat");
	uint64_t fguard = 0x4530cafe12345678ull;
	int gfd = xsys_guarded_open("/tmp/gpwrite453.dat", &fguard, 0x13u /* GUARD_CLOSE|GUARD_DUP|GUARD_WRITE */, 0x01000602 /* O_CLOEXEC|O_RDWR|O_CREAT|O_TRUNC */, 0600);
	if (gfd < 0) return 0xe5;
	struct iovec32_453 wiov[2];
	wiov[0].iov_base = (uint32_t)"HEAD____";
	wiov[0].iov_len  = 8u;
	wiov[1].iov_base = (uint32_t)"TAIL";
	wiov[1].iov_len  = 4u;
	uint8_t grd_buf[16];
	x_zero(grd_buf, sizeof(grd_buf));
	struct iovec32_453 riov;
	riov.iov_base = (uint32_t)grd_buf;
	riov.iov_len  = 12u;
	int gwv_rc = xsys_guarded_writev453(gfd, &fguard, wiov, 2);
	int gpw_rc = xsys_guarded_pwrite453(gfd, &fguard, "453!", 4u, 4ull);
	int grd_rc = xsys_preadv(gfd, &riov, 1, 0ull);
	int gcl_rc = xsys_guarded_close(gfd, &fguard);
	(void)xsys_unlink453("/tmp/gpwrite453.dat");
	if (gwv_rc != 12 || gpw_rc != 4 || grd_rc != 12 || gcl_rc != 0 || !x_memeq(grd_buf, "HEAD453!TAIL", 12u)) {
		return 0xe5;
	}

	/* === 6. Join 4-Core GCD Workqueue + dlclose + ST7789 Sapphire-Azure Band 228..252 (0x03ff) + XPC1 bplist00 === */
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xe6;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe6;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(228u, 252u, 0x03ffu /* Sapphire-Azure */, &fb_hash) != 0 || fb_hash == 0u) return 0xe7;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xe8;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4530beefu, 0u, &gport) != 0 || gport == 0u) return 0xe8;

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
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4531;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe8;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe8;
	if (req_msg.id != 0x4532 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe8;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "pflog_bond", 10u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe8;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe9;
	struct xcf_kv453 rep_kvs[5] = {
		{ "bond_sel",   1u, (uint64_t)bond_sel,     0,       0u },
		{ "cpu_ticks",  1u, cpu_ticks,              0,       0u },
		{ "self_usage", 1u, usage1,                 0,       0u },
		{ "status",     2u, 0ull,                   "PB453", 5u },
		{ "wq_xor",     1u, (uint64_t)g_plug_xor,   0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe9;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4533;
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

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4534) return 0xe9;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4530beefu, 0u) != 0) return 0xe9;
	xsys_mach_port_dealloc(tk, rport);
	return 0x82;
}
