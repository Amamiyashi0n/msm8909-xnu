/*
 * Milestone #452: userland/apps/rr_gif.c (/tmp/rr_gif452, armv7k MH_PIE, 0 blx, exit 0x81)
 * 1. Mach Restartable Userspace PC Critical Sections (MIG 8000/8001 + real ARMv7 machine_thread_pc/reset_pc)
 * 2. Mach Clock Service (MIG 206 -> 1000/1001/1002 async clock_alarm_reply 3125107 + clock_sleep_trap -62)
 *    & Default Processor-Set Load Statistics (MIG 213 -> 4000 PROCESSOR_SET_LOAD_INFO)
 * 3. RFC 2893/4213 Generic IPv6-over-IPv4 (6-in-4, proto 41) Tunnel (gif0 <-> gif1 over feth0 <-> feth1)
 *    with Live /dev/bpf0 Tunnel Tap + Dual-Stack CMSG (IPV6_PKTINFO 46 / IPV6_HOPLIMIT 47)
 * 4. IPv4 Ancillary CMSG (IP_RECVPKTINFO 26 / IP_RECVTTL 24) via sendmsg/recvmsg (28/27)
 *    + AF_UNIX SOL_LOCAL Peer Identity (LOCAL_PEERCRED 1 / LOCAL_PEERPID 2 / LOCAL_PEEREPID 3)
 * 5. Syscall 452 (SYS_proc_uuid_policy ADD/REMOVE/CLEAR) + Per-Thread Credentials (settid 285 / gettid 286 / thread_selfid 372)
 * 6. 4-Core GCD Workqueue + dlclose + ST7789 Emerald-Jade Band 204..228 (0x07f0) + XPC1 CoW OOL bplist00
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv452 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in452 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct sockaddr_in6_452 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct ifreq32_452 {
	char ifr_name[16];
	union {
		struct sockaddr_in452 ifru_addr;
		int16_t ifru_flags[2];
		uint32_t ifru_data;
	} ifr_ifru;
};

struct in_aliasreq452 {
	char ifra_name[16];
	struct sockaddr_in452 ifra_addr;
	struct sockaddr_in452 ifra_dstaddr;
	struct sockaddr_in452 ifra_mask;
};

struct in6_aliasreq32_452 {
	char ifra_name[16];
	struct sockaddr_in6_452 ifra_addr;
	struct sockaddr_in6_452 ifra_dstaddr;
	struct sockaddr_in6_452 ifra_prefixmask;
	int32_t ifra_flags;
	uint32_t ia6t_expire;
	uint32_t ia6t_preferred;
	uint32_t ia6t_vltime;
	uint32_t ia6t_pltime;
};

struct if_fake_req452 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct ifdrv32_452 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

struct iovec32_452 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct user32_msghdr452 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

struct cmsghdr452 {
	uint32_t cmsg_len;
	int32_t  cmsg_level;
	int32_t  cmsg_type;
};

struct in_pktinfo452 {
	uint32_t ipi_ifindex;
	uint32_t ipi_spec_dst;
	uint32_t ipi_addr;
};

struct in6_pktinfo452 {
	uint8_t  ipi6_addr[16];
	uint32_t ipi6_ifindex;
};

struct xucred452 {
	uint32_t cr_version;
	uint32_t cr_uid;
	int16_t  cr_ngroups;
	uint16_t cr_pad;
	uint32_t cr_groups[16];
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
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_sysctl444(const int *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_bind449(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);

extern int xsys_proc_uuid_policy452(uint32_t op, const void *uuid, uint32_t uuidlen, uint32_t flags);
extern int xsys_settid452(uint32_t uid, uint32_t gid);
extern int xsys_gettid452(uint32_t *uidp, uint32_t *gidp);
extern int xsys_thread_selfid452(uint64_t *out_tid);
extern int xsys_recvmsg452(int s, void *msg, int flags);
extern int xsys_sendmsg452(int s, const void *msg, int flags);
extern int xsys_socketpair452(int dom, int type, int proto, int sv[2]);
extern uint32_t xsys_host_self452(void);
extern int xsys_clock_sleep_trap452(uint32_t clk_name, int sleep_type, int sec, int nsec, void *wakeup_ts);

static volatile uint32_t g_ctor452 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;
static volatile uint32_t g_rr_state[4] = { 0u, 0u, 0u, 0u };

static uint8_t g_rt_buf[16384];
static uint8_t g_bpf_buf[4096];

__attribute__((constructor))
static void rrgif452_ctor(void) {
	g_ctor452 = xsys_step_order(2u);
}

/* Pure ARM32 (0 blx) restartable critical section registered via MIG 8000 */
extern int rr452_crit_entry(volatile uint32_t *st) __asm__("_rr452_crit_entry");
extern const uint8_t rr452_crit_begin[] __asm__("_rr452_crit_begin");
extern const uint8_t rr452_crit_recover[] __asm__("_rr452_crit_recover");
extern const uint8_t rr452_crit_end[] __asm__("_rr452_crit_end");

__asm__(
".text\n"
".p2align 2\n"
".code 32\n"
".globl _rr452_crit_entry\n"
".globl _rr452_crit_begin\n"
".globl _rr452_crit_recover\n"
".globl _rr452_crit_end\n"
"_rr452_crit_entry:\n"
"    mov r2, #1\n"
"_rr452_crit_begin:\n"
"    str r2, [r0, #0]\n"
"    dmb sy\n"
"1:  ldr r3, [r0, #4]\n"
"    cmp r3, #0\n"
"    beq 1b\n"
"    mov r0, #0\n"
"    mov pc, lr\n"
"_rr452_crit_recover:\n"
"    movw r2, #0x0452\n"
"    str r2, [r0, #8]\n"
"    dmb sy\n"
"    mov r0, #1\n"
"_rr452_crit_end:\n"
"    mov pc, lr\n"
);

static void wq_rr_spin_worker(void *ctx) {
	volatile uint32_t *st = (volatile uint32_t *)ctx;
	(void)rr452_crit_entry(st);
	__asm__ volatile("dmb sy" ::: "memory");
	st[3] = 1u;
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static uint32_t x_strlen(const char *s) {
	uint32_t n = 0u;
	while (s && s[n]) n++;
	return n;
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

static void x_memcpy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
}

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	while (i + 1u < cap && src[i]) { dst[i] = src[i]; i++; }
	while (i < cap) dst[i++] = 0;
}

static uint16_t bswap16_452(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static uint32_t bswap32_452(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}
static uint16_t get_u16_452(const uint8_t *b, uint32_t o) {
	return (uint16_t)b[o] | ((uint16_t)b[o + 1u] << 8);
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

static void wq_rrgif_worker(void *ctx) {
	uint32_t slot = (uint32_t)ctx & 3u;
	uint32_t fn = g_plug_fn;
	for (uint32_t i = 0u; i < 16u; i++) {
		if ((i & 3u) == 0u) xsys_swtch_pri();
	}
	uint32_t v = call_plug2_arm(fn, 0x4520u + slot, 0xd452u ^ (slot << 4));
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

/* MIG 8000: task_restartable_ranges_register (52B req -> 36B rep) */
static int mig_rr_register452(uint32_t tport, uint32_t rport, uint64_t loc, uint16_t len, uint16_t rec_off) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		uint32_t cnt;
		uint64_t location;
		uint16_t length;
		uint16_t recovery_offs;
		uint32_t flags;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 52u;
	req.remote = tport;
	req.local = rport;
	req.id = 8000;
	req.ndr[4] = 1u;
	req.cnt = 1u;
	req.location = loc;
	req.length = len;
	req.recovery_offs = rec_off;
	req.flags = 0u;
	if (xsys_mach_msg(&req, 1u, 52u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 8100) return -3;
	return rep.ret;
}

/* MIG 8001: task_restartable_ranges_synchronize (24B req -> 36B rep) */
static int mig_rr_sync452(uint32_t tport, uint32_t rport) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 24u;
	req.remote = tport;
	req.local = rport;
	req.id = 8001;
	if (xsys_mach_msg(&req, 1u, 24u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 8101 || rep.ret != 0) return -3;
	return 0;
}

/* MIG 206: host_get_clock_service (36B req -> 40B complex rep) */
static int mig_host_get_clock452(uint32_t hport, uint32_t rport, int32_t clk_id, uint32_t *out_clk) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t clock_id;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t port_name;
		uint32_t pad1;
		uint16_t pad2;
		uint8_t disp, type;
		uint8_t tr[24];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 36u;
	req.remote = hport;
	req.local = rport;
	req.id = 206;
	req.ndr[4] = 1u;
	req.clock_id = clk_id;
	if (xsys_mach_msg(&req, 1u, 36u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 306 || (rep.bits & 0x80000000u) == 0u || rep.desc_cnt != 1u || rep.port_name == 0u) return -3;
	*out_clk = rep.port_name;
	return 0;
}

/* MIG 1000: clock_get_time (24B req -> 44B rep) */
static int mig_clock_get_time452(uint32_t cport, uint32_t rport, uint32_t *out_sec, int32_t *out_nsec) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t tv_sec;
		int32_t tv_nsec;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 24u;
	req.remote = cport;
	req.local = rport;
	req.id = 1000;
	if (xsys_mach_msg(&req, 1u, 24u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 1100 || rep.ret != 0) return -3;
	*out_sec = rep.tv_sec;
	*out_nsec = rep.tv_nsec;
	return 0;
}

/* MIG 1001: clock_get_attributes (40B req -> 44B rep) */
static int mig_clock_get_attr452(uint32_t cport, uint32_t rport, int32_t flavor, int32_t *out_val) {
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
		int32_t attr;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 19u | (21u << 8);
	req.size = 40u;
	req.remote = cport;
	req.local = rport;
	req.id = 1001;
	req.ndr[4] = 1u;
	req.flavor = flavor;
	req.cnt = 1u;
	if (xsys_mach_msg(&req, 1u, 40u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 1101 || rep.ret != 0 || rep.cnt != 1u) return -3;
	*out_val = rep.attr;
	return 0;
}

/* MIG 1002: clock_alarm (60B complex req -> 36B rep + async 3125107 clock_alarm_reply) */
static int mig_clock_alarm452(uint32_t cport, uint32_t rport, uint32_t aport, int32_t atype, uint32_t sec, int32_t nsec) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t port_name;
		uint32_t pad1;
		uint16_t pad2;
		uint8_t disp, type;
		uint8_t ndr[8];
		int32_t alarm_type;
		uint32_t tv_sec;
		int32_t tv_nsec;
	} req;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.bits = 0x80000000u | 19u | (21u << 8);
	req.size = 60u;
	req.remote = cport;
	req.local = rport;
	req.id = 1002;
	req.desc_cnt = 1u;
	req.port_name = aport;
	req.disp = 21u; /* MACH_MSG_TYPE_MAKE_SEND_ONCE */
	req.type = 0u;  /* MACH_MSG_PORT_DESCRIPTOR */
	req.ndr[4] = 1u;
	req.alarm_type = atype;
	req.tv_sec = sec;
	req.tv_nsec = nsec;
	if (xsys_mach_msg(&req, 1u, 60u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&rep, 0x102u, 0u, sizeof(rep), rport, 1000u) != 0) return -2;
	if (rep.id != 1102 || rep.ret != 0) return -3;
	return 0;
}

/* MIG 213: processor_set_default (24B req -> 40B complex rep) & MIG 4000: processor_set_statistics */
static int mig_pset_load452(uint32_t hport, uint32_t rport, uint32_t tk, int32_t *out_tasks, int32_t *out_thrs) {
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
	} dreq;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t port_name;
		uint32_t pad1;
		uint16_t pad2;
		uint8_t disp, type;
		uint8_t tr[24];
	} drep;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} sreq;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		int32_t info[5];
		uint8_t tr[16];
	} srep;
	#pragma pack(pop)
	x_zero(&dreq, sizeof(dreq));
	x_zero(&drep, sizeof(drep));
	dreq.bits = 19u | (21u << 8);
	dreq.size = 24u;
	dreq.remote = hport;
	dreq.local = rport;
	dreq.id = 213;
	if (xsys_mach_msg(&dreq, 1u, 24u, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&drep, 0x102u, 0u, sizeof(drep), rport, 1000u) != 0) return -2;
	if (drep.id != 313 || (drep.bits & 0x80000000u) == 0u || drep.desc_cnt != 1u || drep.port_name == 0u) return -3;
	uint32_t pset = drep.port_name;

	x_zero(&sreq, sizeof(sreq));
	x_zero(&srep, sizeof(srep));
	sreq.bits = 19u | (21u << 8);
	sreq.size = 40u;
	sreq.remote = pset;
	sreq.local = rport;
	sreq.id = 4000;
	sreq.ndr[4] = 1u;
	sreq.flavor = 4;
	sreq.cnt = 4u;
	int rc = 0;
	if (xsys_mach_msg(&sreq, 1u, 40u, 0u, 0u, 0u) != 0) rc = -4;
	else if (xsys_mach_msg(&srep, 0x102u, 0u, sizeof(srep), rport, 1000u) != 0) rc = -5;
	else if (srep.id != 4100 || srep.ret != 0 || srep.cnt < 4u) rc = -6;
	else {
		*out_tasks = srep.info[0];
		*out_thrs  = srep.info[1];
	}
	xsys_mach_port_dealloc(tk, pset);
	return rc;
}

static int if_create452(int s, const char *ifname) {
	struct ifreq32_452 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy452(int s, const char *ifname) {
	struct ifreq32_452 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

static int if_set_up452(int s, const char *ifname) {
	struct ifreq32_452 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags[0] |= 0x1; /* IFF_UP */
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int gif_set_up_link2_452(int s, const char *ifname) {
	struct ifreq32_452 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	/* IFF_UP (0x1) | IFF_LINK2 (0x4000: disable outer RPF filter for same-host tunnel transit) */
	ifr.ifr_ifru.ifru_flags[0] |= (int16_t)0x4001;
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_set_ipv4_452(int s, const char *ifname, uint32_t ip_host, uint32_t bcast_host, uint32_t mask_host) {
	struct in_aliasreq452 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u; ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = bswap32_452(ip_host);
	ifra.ifra_dstaddr.sin_len = 16u; ifra.ifra_dstaddr.sin_family = 2u;
	ifra.ifra_dstaddr.sin_addr = bswap32_452(bcast_host);
	ifra.ifra_mask.sin_len = 16u; ifra.ifra_mask.sin_family = 2u;
	ifra.ifra_mask.sin_addr = bswap32_452(mask_host);
	return xsys_ioctl442(s, 0x8040691au /* SIOCAIFADDR */, &ifra);
}

static int gif_set_phy4_452(int s, const char *ifname, uint32_t src_host, uint32_t dst_host) {
	struct in_aliasreq452 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u; ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = bswap32_452(src_host);
	ifra.ifra_dstaddr.sin_len = 16u; ifra.ifra_dstaddr.sin_family = 2u;
	ifra.ifra_dstaddr.sin_addr = bswap32_452(dst_host);
	return xsys_ioctl442(s, 0x8040693eu /* SIOCSIFPHYADDR */, &ifra);
}

static int gif_proto_attach6_452(int s6, const char *ifname) {
	struct in6_aliasreq32_452 a6;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, ifname, 16u);
	int rc = xsys_ioctl442(s6, 0xc078696eu /* SIOCPROTOATTACH_IN6_32 */, &a6);
	return (rc == 0 || rc == -17 /* -EEXIST */) ? 0 : rc;
}

static int gif_set_in6_lla452(int s6, const char *ifname, uint8_t host_last) {
	struct in6_aliasreq32_452 a6;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, ifname, 16u);
	a6.ifra_addr.sin6_len = 28u; a6.ifra_addr.sin6_family = 30u;
	a6.ifra_addr.sin6_addr[0] = 0xfeu; a6.ifra_addr.sin6_addr[1] = 0x80u;
	a6.ifra_addr.sin6_addr[12] = 0x04u; a6.ifra_addr.sin6_addr[13] = 0x52u;
	a6.ifra_addr.sin6_addr[15] = host_last;
	/* ifra_dstaddr left AF_UNSPEC (0) so /64 prefixmask is valid on IFF_POINTOPOINT (in6.c:2529) */
	a6.ifra_prefixmask.sin6_len = 28u; a6.ifra_prefixmask.sin6_family = 30u;
	for (uint32_t i = 0u; i < 8u; i++) a6.ifra_prefixmask.sin6_addr[i] = 0xffu;
	a6.ifra_flags = 0x0020; /* IN6_IFF_NODAD: immediately ready without 1s DAD tentative window */
	a6.ia6t_vltime = 0xffffffffu;
	a6.ia6t_pltime = 0xffffffffu;
	return xsys_ioctl442(s6, 0x8078691au /* SIOCAIFADDR_IN6_32 */, &a6);
}

static int gif_set_in6_ptp452(int s6, const char *ifname, uint8_t src_last, uint8_t dst_last) {
	struct in6_aliasreq32_452 a6;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, ifname, 16u);
	a6.ifra_addr.sin6_len = 28u; a6.ifra_addr.sin6_family = 30u;
	a6.ifra_addr.sin6_addr[0] = 0xfdu; a6.ifra_addr.sin6_addr[1] = 0x52u;
	a6.ifra_addr.sin6_addr[2] = 0x04u; a6.ifra_addr.sin6_addr[3] = 0x52u;
	a6.ifra_addr.sin6_addr[15] = src_last;
	a6.ifra_dstaddr.sin6_len = 28u; a6.ifra_dstaddr.sin6_family = 30u;
	a6.ifra_dstaddr.sin6_addr[0] = 0xfdu; a6.ifra_dstaddr.sin6_addr[1] = 0x52u;
	a6.ifra_dstaddr.sin6_addr[2] = 0x04u; a6.ifra_dstaddr.sin6_addr[3] = 0x52u;
	a6.ifra_dstaddr.sin6_addr[15] = dst_last;
	a6.ifra_prefixmask.sin6_len = 28u; a6.ifra_prefixmask.sin6_family = 30u;
	for (uint32_t i = 0u; i < 16u; i++) a6.ifra_prefixmask.sin6_addr[i] = 0xffu;
	a6.ifra_flags = 0x0020; /* IN6_IFF_NODAD */
	a6.ia6t_vltime = 0xffffffffu;
	a6.ia6t_pltime = 0xffffffffu;
	return xsys_ioctl442(s6, 0x8078691au /* SIOCAIFADDR_IN6_32 */, &a6);
}

static uint32_t lookup_ifindex452(const char *ifname) {
	int mib[6] = { 4 /* CTL_NET */, 17 /* PF_ROUTE */, 0, 0, 6 /* NET_RT_IFLIST2 */, 0 };
	uint32_t sz = sizeof(g_rt_buf);
	x_zero(g_rt_buf, sizeof(g_rt_buf));
	if (xsys_sysctl444(mib, 6u, g_rt_buf, &sz, 0, 0u) != 0 || sz < 64u) return 0u;
	uint32_t nlen = x_strlen(ifname);
	uint32_t off = 0u;
	while (off + 16u <= sz) {
		uint16_t mlen = get_u16_452(g_rt_buf, off);
		if (mlen < 16u || off + mlen > sz) break;
		if (g_rt_buf[off + 3u] == 0x12u /* RTM_IFINFO2 */) {
			uint16_t iidx = get_u16_452(g_rt_buf, off + 12u);
			for (uint32_t k = off + 16u; k + 8u + nlen <= off + mlen; k++) {
				if (g_rt_buf[k + 1u] == 18u /* AF_LINK */ &&
				    get_u16_452(g_rt_buf, k + 2u) == iidx &&
				    g_rt_buf[k + 5u] == (uint8_t)nlen &&
				    x_memeq(g_rt_buf + k + 8u, ifname, nlen)) {
					return (uint32_t)iidx;
				}
			}
		}
		off += mlen;
	}
	return 0u;
}

int main(int argc, char **argv) {
	if (g_ctor452 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--rr-gif-452")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	uint32_t hport = xsys_host_self452();
	if (self_pid <= 2 || tk == 0u || rport == 0u || hport == 0u) return 0xd3;

	/* 1a. Register Mach Restartable PC Range BEFORE task goes multi-threaded (MIG 8000) */
	uint32_t rr_beg = (uint32_t)&rr452_crit_begin[0] & ~1u;
	uint32_t rr_rec = (uint32_t)&rr452_crit_recover[0] & ~1u;
	uint32_t rr_end = (uint32_t)&rr452_crit_end[0] & ~1u;
	if (rr_rec <= rr_beg || rr_end <= rr_rec || (rr_end - rr_beg) > 256u) return 0xd4;
	int rr_rc1 = mig_rr_register452(tk, rport, (uint64_t)rr_beg, (uint16_t)(rr_end - rr_beg), (uint16_t)(rr_rec - rr_beg));
	/* Second registration on RELEASE kernel must return KERN_NOT_SUPPORTED (46) */
	int rr_rc2 = mig_rr_register452(tk, rport, (uint64_t)rr_beg, (uint16_t)(rr_end - rr_beg), (uint16_t)(rr_rec - rr_beg));
	if (rr_rc1 != 0 || rr_rc2 != 46) return 0xd4;

	uint32_t bs_port = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd5;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (!h || xsys_dyld_image_count() != 4u) return 0xd5;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (!g_plug_fn || xsys_dispatch_wq_init() != 0) return 0xd5;

	uint32_t gport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4520beefu, 0u, &gport) != 0 || gport == 0u) return 0xd5;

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
	reg_msg.id = 0x4521;
	reg_msg.desc_cnt = 1u;
	reg_msg.p_name = gport;
	reg_msg.p_disp = 20u;
	reg_msg.p_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd6;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd6;
	if (req_msg.id != 0x4522 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xd6;

	uint32_t reply_port = req_msg.remote;
	uint32_t vt = 0u, slen = 0u; uint64_t u64_tok = 0ull; const void *sptr = 0;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, &u64_tok, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 6u || !x_memeq(sptr, "rr_gif", 6u)) return 0xd6;
	xsys_vm_deallocate(tk, req_msg.ool_addr, req_msg.ool_size);

	/* 1b. Live 4-Core SMP task_restartable_ranges_synchronize (MIG 8001) Hardware PC Rollback */
	for (uint32_t i = 0u; i < 4u; i++) g_rr_state[i] = 0u;
	if (xsys_dispatch_async_f((uint32_t)&wq_rr_spin_worker, (uint32_t)g_rr_state, 1u) != 0) return 0xd7;
	for (uint32_t sp = 0u; sp < 300000u; sp++) {
		if (g_rr_state[0] == 1u) break;
		xsys_swtch_pri();
	}
	int rr_synced = 0;
	if (g_rr_state[0] == 1u) {
		for (uint32_t att = 0u; att < 64u; att++) {
			if (mig_rr_sync452(tk, rport) == 0) {
				for (uint32_t w = 0u; w < 2048u; w++) {
					if (g_rr_state[2] == 0x0452u && g_rr_state[3] == 1u) {
						rr_synced = 1;
						break;
					}
					xsys_swtch_pri();
				}
				if (rr_synced) break;
			}
		}
	}
	if (!rr_synced) {
		g_rr_state[1] = 1u; /* safety release so worker never hangs */
		__asm__ volatile("dmb sy" ::: "memory");
		for (uint32_t w = 0u; w < 100000u && g_rr_state[3] == 0u; w++) xsys_swtch_pri();
		return 0xd7;
	}

	/* 2. Mach Clock Service (MIG 206 -> 1000/1001/1002 -> async 3125107 + trap -62) & Processor-Set Load (MIG 213 -> 4000) */
	uint32_t sys_clk = 0u;
	if (mig_host_get_clock452(hport, rport, 0 /* SYSTEM_CLOCK */, &sys_clk) != 0 || sys_clk == 0u) return 0xd8;
	uint32_t c_sec = 0u; int32_t c_nsec = -1, clk_res = 0;
	uint32_t aport = xsys_reply_port441();
	int clk_ok = 0;
	if (aport != 0u &&
	    mig_clock_get_time452(sys_clk, rport, &c_sec, &c_nsec) == 0 && c_nsec >= 0 &&
	    mig_clock_get_attr452(sys_clk, rport, 1 /* CLOCK_GET_TIME_RES */, &clk_res) == 0 && clk_res > 0 &&
	    mig_clock_alarm452(sys_clk, rport, aport, 1 /* TIME_RELATIVE */, 0u, 2000000 /* 2 ms */) == 0) {
		#pragma pack(push, 4)
		struct {
			uint32_t bits, size, remote, local, voucher;
			int32_t id;
			uint8_t ndr[8];
			int32_t alarm_code;
			int32_t alarm_type;
			uint32_t tv_sec;
			int32_t tv_nsec;
			uint8_t tr[24];
		} alrm_rep;
		#pragma pack(pop)
		x_zero(&alrm_rep, sizeof(alrm_rep));
		uint32_t wake_ts[2] = { 0u, 0u };
		if (xsys_mach_msg(&alrm_rep, 0x102u, 0u, sizeof(alrm_rep), aport, 2000u) == 0 &&
		    alrm_rep.id == 3125107 && alrm_rep.alarm_code == 0 && (alrm_rep.alarm_type & 0xff) == 1 &&
		    xsys_clock_sleep_trap452(sys_clk, 1 /* TIME_RELATIVE */, 0, 1000000 /* 1 ms */, wake_ts) == 0) {
			int32_t ps_tasks = 0, ps_thrs = 0;
			if (mig_pset_load452(hport, rport, tk, &ps_tasks, &ps_thrs) == 0 &&
			    ps_tasks >= 2 && ps_thrs >= 6) {
				clk_ok = 1;
			}
		}
	}
	if (aport != 0u) xsys_mach_port_dealloc(tk, aport);
	xsys_mach_port_dealloc(tk, sys_clk);
	xsys_mach_port_dealloc(tk, hport);
	if (!clk_ok) return 0xd8;

	/* 3. RFC 2893/4213 Generic IPv6-over-IPv4 (6-in-4, proto 41) Tunnel (gif0 <-> gif1 over feth0 <-> feth1) + BPF & CMSG */
	int ctl4 = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int ctl6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	if (ctl4 < 0 || ctl6 < 0) {
		if (ctl4 >= 0) xsys_close(ctl4);
		if (ctl6 >= 0) xsys_close(ctl6);
		return 0xd9;
	}
	if_destroy452(ctl4, "gif1");
	if_destroy452(ctl4, "feth0");
	if_destroy452(ctl4, "feth1");
	(void)if_create452(ctl4, "gif0"); /* gif0 may already exist from gif_init() */

	int gif_ok = 0, gif_stage = 0xe1;
	uint32_t gif_bpf_bytes = 0u;
	if (if_create452(ctl4, "feth0") == 0 && if_create452(ctl4, "feth1") == 0 &&
	    if_create452(ctl4, "gif1") == 0) {
		struct if_fake_req452 freq;
		struct ifdrv32_452 ifd;
		x_zero(&freq, sizeof(freq));
		x_zero(&ifd, sizeof(ifd));
		x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
		x_strcopy(ifd.ifd_name, "feth0", 16u);
		ifd.ifd_cmd = 1u;
		ifd.ifd_len = sizeof(freq);
		ifd.ifd_data = (uint32_t)&freq;

		if (xsys_ioctl442(ctl4, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) == 0 &&
		    if_set_ipv4_452(ctl4, "feth0", 0x0a340001u /* 10.52.0.1 */, 0x0a3400ffu, 0xffffff00u) == 0 &&
		    if_set_ipv4_452(ctl4, "feth1", 0x0a340002u /* 10.52.0.2 */, 0x0a3400ffu, 0xffffff00u) == 0 &&
		    if_set_up452(ctl4, "feth0") == 0 && if_set_up452(ctl4, "feth1") == 0 &&
		    gif_set_phy4_452(ctl4, "gif0", 0x0a340001u, 0x0a340002u) == 0 &&
		    gif_set_phy4_452(ctl4, "gif1", 0x0a340002u, 0x0a340001u) == 0 &&
		    gif_proto_attach6_452(ctl6, "gif0") == 0 &&
		    gif_proto_attach6_452(ctl6, "gif1") == 0 &&
		    gif_set_in6_lla452(ctl6, "gif0", 1u) == 0 &&
		    gif_set_in6_lla452(ctl6, "gif1", 2u) == 0 &&
		    gif_set_in6_ptp452(ctl6, "gif0", 1u, 2u) == 0 &&
		    gif_set_in6_ptp452(ctl6, "gif1", 2u, 1u) == 0 &&
		    gif_set_up_link2_452(ctl4, "gif0") == 0 && gif_set_up_link2_452(ctl4, "gif1") == 0) {
			gif_stage = 0xe2;
			uint32_t gif0_idx = lookup_ifindex452("gif0");
			uint32_t gif1_idx = lookup_ifindex452("gif1");
			int rx6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
			int tx6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
			int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
			if (gif0_idx > 0u && gif1_idx > 0u && gif0_idx != gif1_idx &&
			    rx6 >= 0 && tx6 >= 0 && bpf_fd >= 0) {
				gif_stage = 0xe3;
				(void)xsys_fcntl442(rx6, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				(void)xsys_fcntl442(tx6, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				(void)xsys_fcntl442(bpf_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);
				int one = 1;
				(void)xsys_setsockopt449(rx6, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, 4u);
				(void)xsys_setsockopt449(rx6, 0xffff, 0x0200 /* SO_REUSEPORT */, &one, 4u);
				(void)xsys_setsockopt449(rx6, 41 /* IPPROTO_IPV6 */, 61 /* IPV6_RECVPKTINFO */, &one, 4u);
				(void)xsys_setsockopt449(rx6, 41 /* IPPROTO_IPV6 */, 37 /* IPV6_RECVHOPLIMIT */, &one, 4u);

				/* Attach BPF directly to gif1 (DLT_NULL AF_INET6=30 tap in gif_input!) */
				uint32_t blen = 4096u, u_one = 1u;
				struct ifreq32_452 bifr;
				x_zero(&bifr, sizeof(bifr));
				x_strcopy(bifr.ifr_name, "gif1", 16u);
				(void)xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &blen);
				(void)xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &bifr);
				(void)xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &u_one);
				(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);

				struct sockaddr_in6_452 b6, d6, src6;
				x_zero(&b6, sizeof(b6));
				b6.sin6_len = 28u; b6.sin6_family = 30u; b6.sin6_port = bswap16_452(14526u);
				struct { uint8_t ipv6mr_multiaddr[16]; uint32_t ipv6mr_interface; } mr6;
				x_zero(&mr6, sizeof(mr6));
				mr6.ipv6mr_multiaddr[0] = 0xffu; mr6.ipv6mr_multiaddr[1] = 0x02u; /* link-local multicast (auto-routed on gif0/gif1) */
				mr6.ipv6mr_multiaddr[14] = 0x04u; mr6.ipv6mr_multiaddr[15] = 0x52u;
				mr6.ipv6mr_interface = gif1_idx;

				uint32_t mloop6_off = 0u;
				int mhops6 = 52;
				x_zero(&d6, sizeof(d6));
				d6.sin6_len = 28u; d6.sin6_family = 30u; d6.sin6_port = bswap16_452(14526u);
				x_memcpy(d6.sin6_addr, mr6.ipv6mr_multiaddr, 16u);
				d6.sin6_scope_id = gif0_idx;

				if (xsys_bind449(rx6, &b6, 28u) == 0 &&
				    xsys_setsockopt449(rx6, 41, 12 /* IPV6_JOIN_GROUP */, &mr6, 20u) == 0 &&
				    xsys_setsockopt449(tx6, 41, 9  /* IPV6_MULTICAST_IF */, &gif0_idx, 4u) == 0 &&
				    xsys_setsockopt449(tx6, 41, 10 /* IPV6_MULTICAST_HOPS */, &mhops6, 4u) == 0 &&
				    xsys_setsockopt449(tx6, 41, 11 /* IPV6_MULTICAST_LOOP */, &mloop6_off, 4u) == 0 &&
				    xsys_sendto442(tx6, "GIF452_6IN4_PROTO41_OK!", 23u, 0, &d6, 28u) == 23) {
					gif_stage = 0xe4;
					char rx_pay6[48];
					uint8_t cbuf6[128];
					int got6 = -1, saw_pi6 = 0, saw_hl6 = 0;
					for (uint32_t tr = 0u; tr < 128u; tr++) {
						x_zero(rx_pay6, sizeof(rx_pay6));
						x_zero(cbuf6, sizeof(cbuf6));
						x_zero(&src6, sizeof(src6));
						struct iovec32_452 iov6 = { (uint32_t)rx_pay6, sizeof(rx_pay6) };
						struct user32_msghdr452 mh6;
						x_zero(&mh6, sizeof(mh6));
						mh6.msg_name = (uint32_t)&src6;
						mh6.msg_namelen = sizeof(src6);
						mh6.msg_iov = (uint32_t)&iov6;
						mh6.msg_iovlen = 1;
						mh6.msg_control = (uint32_t)cbuf6;
						mh6.msg_controllen = sizeof(cbuf6);
						int rn = xsys_recvmsg452(rx6, &mh6, 0);
						if (rn == 23 && x_memeq(rx_pay6, "GIF452_6IN4_PROTO41_OK!", 23u)) {
							got6 = rn;
							uint32_t co = 0u;
							while (co + 12u <= mh6.msg_controllen) {
								const struct cmsghdr452 *cm = (const struct cmsghdr452 *)(cbuf6 + co);
								if (cm->cmsg_len < 12u || co + cm->cmsg_len > mh6.msg_controllen) break;
								if (cm->cmsg_level == 41 && cm->cmsg_type == 46 /* IPV6_PKTINFO */ && cm->cmsg_len >= 32u) {
									const struct in6_pktinfo452 *pi6 = (const struct in6_pktinfo452 *)(cbuf6 + co + 12u);
									if (pi6->ipi6_ifindex == gif1_idx && pi6->ipi6_addr[15] == 0x52u) saw_pi6 = 1;
								}
								if (cm->cmsg_level == 41 && cm->cmsg_type == 47 /* IPV6_HOPLIMIT */ && cm->cmsg_len >= 16u) {
									int hl = *(const int32_t *)(cbuf6 + co + 12u);
									if (hl == 52) saw_hl6 = 1;
								}
								co += (cm->cmsg_len + 3u) & ~3u;
							}
							break;
						}
						xsys_swtch_pri();
					}
					x_zero(g_bpf_buf, sizeof(g_bpf_buf));
					int bn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
					if (got6 != 23) gif_stage = 0xe5;
					else if (!saw_pi6 || !saw_hl6) gif_stage = 0xe6;
					else if (bn <= 32) gif_stage = 0xe7;
					if (got6 == 23 && saw_pi6 && saw_hl6 && bn > 32) {
						gif_ok = 1;
						gif_bpf_bytes = (uint32_t)bn;
					}
				}
			}
			if (bpf_fd >= 0) xsys_close(bpf_fd);
			if (tx6 >= 0) xsys_close(tx6);
			if (rx6 >= 0) xsys_close(rx6);
		}
	}
	struct ifreq32_452 difr;
	x_zero(&difr, sizeof(difr));
	x_strcopy(difr.ifr_name, "gif0", 16u);
	(void)xsys_ioctl442(ctl4, 0x80206941u /* SIOCDIFPHYADDR */, &difr);
	if_destroy452(ctl4, "gif1");
	if_destroy452(ctl4, "feth0");
	if_destroy452(ctl4, "feth1");
	xsys_close(ctl6);
	xsys_close(ctl4);
	if (!gif_ok) return gif_stage;

	/* 4. IPv4 CMSG (IP_RECVPKTINFO 26 / IP_RECVTTL 24) via sendmsg/recvmsg + AF_UNIX LOCAL_PEERCRED/PID/EPID */
	int u4_rx = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17);
	int u4_tx = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17);
	int cmsg4_ok = 0;
	if (u4_rx >= 0 && u4_tx >= 0) {
		int one = 1, ttl45 = 45;
		(void)xsys_setsockopt449(u4_rx, 0xffff, 0x0004, &one, 4u);
		(void)xsys_setsockopt449(u4_rx, 0 /* IPPROTO_IP */, 26 /* IP_RECVPKTINFO */, &one, 4u);
		(void)xsys_setsockopt449(u4_rx, 0 /* IPPROTO_IP */, 24 /* IP_RECVTTL */, &one, 4u);
		(void)xsys_setsockopt449(u4_tx, 0 /* IPPROTO_IP */, 4  /* IP_TTL */, &ttl45, 4u);
		struct sockaddr_in452 sa4;
		x_zero(&sa4, sizeof(sa4));
		sa4.sin_len = 16u; sa4.sin_family = 2u; sa4.sin_port = bswap16_452(14524u);
		sa4.sin_addr = bswap32_452(0x7f000001u);
		if (xsys_bind449(u4_rx, &sa4, 16u) == 0) {
			struct iovec32_452 tiov = { (uint32_t)"PKT452_V4_CMSG!", 15u };
			struct user32_msghdr452 tmh;
			x_zero(&tmh, sizeof(tmh));
			tmh.msg_name = (uint32_t)&sa4;
			tmh.msg_namelen = 16u;
			tmh.msg_iov = (uint32_t)&tiov;
			tmh.msg_iovlen = 1;
			if (xsys_sendmsg452(u4_tx, &tmh, 0) == 15) {
				char rbuf4[32];
				uint8_t cbuf4[96];
				x_zero(rbuf4, sizeof(rbuf4));
				x_zero(cbuf4, sizeof(cbuf4));
				struct iovec32_452 riov = { (uint32_t)rbuf4, sizeof(rbuf4) };
				struct user32_msghdr452 rmh;
				x_zero(&rmh, sizeof(rmh));
				rmh.msg_iov = (uint32_t)&riov;
				rmh.msg_iovlen = 1;
				rmh.msg_control = (uint32_t)cbuf4;
				rmh.msg_controllen = sizeof(cbuf4);
				int rn4 = xsys_recvmsg452(u4_rx, &rmh, 0);
				int saw_pi4 = 0, saw_ttl4 = 0;
				uint32_t co = 0u;
				while (rn4 == 15 && co + 12u <= rmh.msg_controllen) {
					const struct cmsghdr452 *cm = (const struct cmsghdr452 *)(cbuf4 + co);
					if (cm->cmsg_len < 12u || co + cm->cmsg_len > rmh.msg_controllen) break;
					if (cm->cmsg_level == 0 && cm->cmsg_type == 26 /* IP_RECVPKTINFO */ && cm->cmsg_len >= 24u) {
						const struct in_pktinfo452 *pi = (const struct in_pktinfo452 *)(cbuf4 + co + 12u);
						if (pi->ipi_ifindex >= 1u && pi->ipi_addr == bswap32_452(0x7f000001u)) saw_pi4 = 1;
					}
					if (cm->cmsg_level == 0 && cm->cmsg_type == 24 /* IP_RECVTTL */ && cm->cmsg_len >= 13u) {
						if (cbuf4[co + 12u] == 45u) saw_ttl4 = 1;
					}
					co += (cm->cmsg_len + 3u) & ~3u;
				}
				if (rn4 == 15 && x_memeq(rbuf4, "PKT452_V4_CMSG!", 15u) && saw_pi4 && saw_ttl4) {
					cmsg4_ok = 1;
				}
			}
		}
	}
	if (u4_tx >= 0) xsys_close(u4_tx);
	if (u4_rx >= 0) xsys_close(u4_rx);
	if (!cmsg4_ok) return 0xda;

	int usv[2] = { -1, -1 };
	if (xsys_socketpair452(1 /* AF_UNIX */, 1 /* SOCK_STREAM */, 0, usv) != 0) return 0xda;
	struct xucred452 xuc;
	x_zero(&xuc, sizeof(xuc));
	uint32_t xuclen = sizeof(xuc), pl1 = 4u, pl2 = 4u;
	int32_t peer_pid = 0, peer_epid = 0;
	int peer_ok = (
	    xsys_getsockopt443(usv[0], 0 /* SOL_LOCAL */, 1 /* LOCAL_PEERCRED */, &xuc, &xuclen) == 0 &&
	    xuclen == sizeof(xuc) && xuc.cr_version == 0u && xuc.cr_uid == 0u &&
	    xsys_getsockopt443(usv[0], 0 /* SOL_LOCAL */, 2 /* LOCAL_PEERPID */, &peer_pid, &pl1) == 0 &&
	    peer_pid == self_pid &&
	    xsys_getsockopt443(usv[0], 0 /* SOL_LOCAL */, 3 /* LOCAL_PEEREPID */, &peer_epid, &pl2) == 0 &&
	    peer_epid == self_pid
	);
	xsys_close(usv[0]);
	xsys_close(usv[1]);
	if (!peer_ok) return 0xda;

	/* 5. Syscall 452 (SYS_proc_uuid_policy) & Per-Thread KAuth Credentials (settid 285 / gettid 286 / thread_selfid 372) */
	uint64_t tid64 = 0ull;
	uint32_t tuid = 0u, tgid = 0u;
	uint8_t uuid452[16] = {
		0x04u, 0x52u, 0xcau, 0xfeu, 0x89u, 0x09u, 0x45u, 0x20u,
		0xaau, 0x55u, 0x10u, 0x06u, 0x31u, 0x41u, 0x04u, 0x52u
	};
	int pol_ok = (
	    xsys_thread_selfid452(&tid64) == 0 && tid64 > 0ull &&
	    xsys_gettid452(&tuid, &tgid) == -3 /* -ESRCH before settid */ &&
	    xsys_settid452(502u, 503u) == 0 &&
	    xsys_gettid452(&tuid, &tgid) == 0 && tuid == 502u && tgid == 503u &&
	    xsys_settid452(0xffffff9bu /* KAUTH_UID_NONE */, 0xffffff9bu /* KAUTH_GID_NONE */) == 0 &&
	    xsys_gettid452(&tuid, &tgid) == -3 /* -ESRCH after revert */ &&
	    xsys_proc_uuid_policy452(1u /* ADD */, uuid452, 16u, 0x3u /* NO_CELLULAR|NECP_APP */) == 0 &&
	    xsys_proc_uuid_policy452(2u /* REMOVE */, uuid452, 16u, 0x3u) == 0 &&
	    xsys_proc_uuid_policy452(2u /* REMOVE missing */, uuid452, 16u, 0x3u) == -2 /* -ENOENT */ &&
	    xsys_proc_uuid_policy452(0u /* CLEAR */, 0, 0u, 0x3u) == 0
	);
	if (!pol_ok) return 0xdb;

	/* 6. 4-Core GCD Workqueue + ST7789 Emerald-Jade Band 204..228 (0x07f0) + XPC1 CoW OOL bplist00 */
	uint32_t wfn = (uint32_t)&wq_rrgif_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xdc;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 5u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xdc;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xdd;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(204u, 228u, 0x07f0u /* Emerald-Jade */, &fb_hash) != 0 || fb_hash == 0u) return 0xde;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xdf;
	struct xcf_kv452 kvs[5] = {
		{ "status",  2u, 0ull, "RG452", 5u },
		{ "wq_xor",  1u, (uint64_t)g_plug_xor, 0, 0u },
		{ "rr_rec",  1u, (uint64_t)g_rr_state[2], 0, 0u },
		{ "gif_bpf", 1u, (uint64_t)gif_bpf_bytes, 0, 0u },
		{ "clk_res", 1u, (uint64_t)(uint32_t)clk_res, 0, 0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xdf;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4523;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xdf;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4524) return 0xdf;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4520beefu, 0u) != 0) return 0xdf;
	xsys_mach_port_dealloc(tk, rport);
	return 0x81;
}
