/*
 * Milestone #459: userland/apps/exc_pmtu.c (/tmp/exc_pmtu459, armv7k MH_PIE, 0 blx, exit 0x88)
 * 1. Mach Exception-Port Introspection & Atomic Swap (MIG 3413, 3414, 3415, 3613) +
 *    Mach Kernel Semaphores (MIG 3418, 3419; traps -33 signal, -34 signal_all, -36 wait, -37 wait_signal, -38 timedwait)
 * 2. Live 5-Exception Hardware & Trap Self-Healing Suite via mach_exception_raise_state_identity (MIG 2407 -> 2507):
 *    (a) Cortex-A7 MMU Read EXC_BAD_ACCESS (1) on VM_PROT_NONE -> Live Page Repair & Transparent PC Re-Execution
 *    (b) Cortex-A7 MMU Write EXC_BAD_ACCESS (1) on VM_PROT_READ -> r0 & PC+=4 Register Mutation Resume
 *    (c) Apple 32-Bit ARM GDB_TRAP_INSTR1 (0xe7ffdefe) -> sleh_undef EXC_BREAKPOINT (6) Catch & Resume
 *    (d) Architectural ARMv7 bkpt #0x459 (0xe1204579) -> sleh_abort Prefetch Debug EXC_BREAKPOINT (6) Catch & Resume
 *    (e) ARMv7 Undefined Instruction udf (0xe7f459f9) -> sleh_undef EXC_BAD_INSTRUCTION (2) Catch & Resume
 * 3. RFC 1981 / RFC 3542 IPv6 Dynamic Path-MTU Discovery (ICMP6_PACKET_TOO_BIG=2 -> IPV6_RECVPATHMTU=43 32B ip6_mtuinfo CMSG
 *    & getsockopt IPV6_PATHMTU=44 16384 -> 1360 B on ephemeral feth0)
 * 4. Dual-Stack RFC 3678 Protocol-Independent Any-Source & Source-Specific Multicast Filter State Machine
 *    (MCAST_JOIN_GROUP=80, MCAST_BLOCK_SOURCE=84, MCAST_UNBLOCK_SOURCE=85, MCAST_LEAVE_GROUP=81,
 *     MCAST_JOIN_SOURCE_GROUP=82, MCAST_LEAVE_SOURCE_GROUP=83 over IPv4 & IPv6)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric Violet Band 180..202 (0x881f) + XPC1 CoW OOL bplist00 ("EP459")
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv459 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};

struct sockaddr_in459 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

struct sockaddr_in6_459 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct ip6_mtuinfo459 {
	struct sockaddr_in6_459 ip6m_addr;
	uint32_t ip6m_mtu;
};

struct ifreq32_459 {
	char ifr_name[16];
	union {
		int16_t ifru_flags[2];
		uint8_t ifru_raw[16];
	} ifr_ifru;
};

struct in6_aliasreq32_459 {
	char ifra_name[16];
	struct sockaddr_in6_459 ifra_addr;
	struct sockaddr_in6_459 ifra_dstaddr;
	struct sockaddr_in6_459 ifra_prefixmask;
	int32_t ifra_flags;
	uint32_t ia6t_expire;
	uint32_t ia6t_preferred;
	uint32_t ia6t_vltime;
	uint32_t ia6t_pltime;
};

struct iovec32_459 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct user32_msghdr459 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

struct cmsghdr459 {
	uint32_t cmsg_len;
	int32_t  cmsg_level;
	int32_t  cmsg_type;
};
#pragma pack(pop)

/* RFC 3678 structures use #pragma pack(4) in XNU bsd/netinet/in.h:536 (132 B & 260 B) */
#pragma pack(push, 4)
struct group_req459 {
	uint32_t gr_interface;
	uint8_t  gr_group[128];
};

struct group_source_req459 {
	uint32_t gsr_interface;
	uint8_t  gsr_group[128];
	uint8_t  gsr_source[128];
};

struct mig_hdr459 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc459 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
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
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_recvmsg452(int s, void *msg, int flags);

extern int xsys_sem_signal459(uint32_t sem);
extern int xsys_sem_signal_all459(uint32_t sem);
extern int xsys_sem_wait459(uint32_t sem);
extern int xsys_sem_wait_signal459(uint32_t wait_sem, uint32_t sig_sem);
extern int xsys_sem_timedwait459(uint32_t wait_sem, uint32_t sec, uint32_t nsec);
extern int xsys_connect459(int s, const void *name, uint32_t namelen);

static volatile uint32_t g_ctor459 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static volatile uint32_t g_exc_port = 0u;
static volatile uint32_t g_fault_va = 0u;
static volatile uint32_t g_sem_a = 0u;
static volatile uint32_t g_sem_b = 0u;
static volatile uint32_t g_sem_bcast = 0u;
static volatile uint32_t g_bcast_ready = 0u;
static volatile uint32_t g_bcast_woke = 0u;
static volatile uint32_t g_exc_worker_ok = 0u;

__attribute__((constructor))
static void excpmtu459_ctor(void) {
	g_ctor459 = xsys_step_order(2u);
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

static uint16_t bswap16_459(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static uint32_t bswap32_459(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static void atomic_or459(volatile uint32_t *ptr, uint32_t bits) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(ptr) : "memory");
		next = old | bits;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(ptr), "r"(next) : "memory");
	} while (st != 0u);
}

static void atomic_inc459(volatile uint32_t *ptr) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(ptr) : "memory");
		next = old + 1u;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(ptr), "r"(next) : "memory");
	} while (st != 0u);
}

__attribute__((noinline))
static uint32_t call_plug_u32x2_459(uint32_t fn_addr, uint32_t a, uint32_t b) {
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

static int mig_rpc459(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rport, int32_t exp_id) {
	struct mig_hdr459 *rh = (struct mig_hdr459 *)rep;
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rport, 3000u) != 0) return -2;
	if (rh->id != exp_id) return -3;
	return 0;
}

static int mig_set_exc_ports459(uint32_t target, uint32_t rport, int32_t msgid, uint32_t mask, uint32_t new_port, uint32_t behavior, uint32_t flavor) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr459 h;
		uint32_t body_cnt;
		struct mig_port_desc459 p;
		uint32_t ndr[2];
		uint32_t mask, behavior, flavor;
	} req;
	struct {
		struct mig_hdr459 h;
		uint32_t ndr[2];
		int32_t rc;
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8);
	req.h.size = 60u;
	req.h.remote = target;
	req.h.local = rport;
	req.h.id = msgid;
	req.body_cnt = 1u;
	req.p.name = new_port;
	req.p.disp = (new_port != 0u) ? 20u /* MAKE_SEND */ : 19u /* COPY_SEND */;
	req.p.type = 0u;
	req.ndr[1] = 1u;
	req.mask = mask;
	req.behavior = behavior;
	req.flavor = flavor;
	if (mig_rpc459(&req, 60u, &rep, sizeof(rep), rport, msgid + 100) != 0) return -1;
	return rep.rc;
}

static int mig_vm_protect459(uint32_t tk, uint32_t rport, uint32_t va, uint32_t sz, uint32_t prot) {
	#pragma pack(push, 4)
	struct { struct mig_hdr459 h; uint32_t ndr[2]; uint32_t addr, size, set_max, prot; } req;
	struct { struct mig_hdr459 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req));
	x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8);
	req.h.size = 48u;
	req.h.remote = tk;
	req.h.local = rport;
	req.h.id = 4802;
	req.ndr[1] = 1u;
	req.addr = va;
	req.size = sz;
	req.set_max = 0u;
	req.prot = prot;
	if (mig_rpc459(&req, 48u, &rep, sizeof(rep), rport, 4902) != 0) return -1;
	return rep.rc;
}

__attribute__((noinline))
static uint32_t trigger_ro_write_fault459(uint32_t va, uint32_t val) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = val;
	register uint32_t r2 __asm__("r2") = va;
	__asm__ volatile(
		"str r1, [r2]\n\t"
		: "+r"(r0)
		: "r"(r1), "r"(r2)
		: "memory"
	);
	return r0;
}

__attribute__((noinline))
static uint32_t trigger_apple_bkpt459(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	__asm__ volatile(
		".word 0xe7ffdefe\n\t"
		: "+r"(r0)
		:
		: "memory"
	);
	return r0;
}

__attribute__((noinline))
static uint32_t trigger_arch_bkpt459(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	__asm__ volatile(
		".word 0xe1204579\n\t"
		: "+r"(r0)
		:
		: "memory"
	);
	return r0;
}

__attribute__((noinline))
static uint32_t trigger_udf_fault459(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	__asm__ volatile(
		".word 0xe7f459f9\n\t"
		: "+r"(r0)
		:
		: "memory"
	);
	return r0;
}

static void wq_multirole459(uint32_t slot) {
	if (slot < 4u) {
		uint32_t fn = g_plug_fn;
		if (!fn) return;
		uint32_t a = 0x4590u + slot;
		uint32_t b = 0xd459u ^ (slot << 4);
		uint32_t v = call_plug_u32x2_459(fn, a, b);
		uint32_t old, next, st;
		do {
			__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
			next = old ^ v;
			__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
		} while (st != 0u);
		atomic_or459(&g_done_mask, (1u << slot));
		return;
	}
	if (slot == 200u || slot == 201u) {
		atomic_inc459(&g_bcast_ready);
		if (xsys_sem_wait459(g_sem_bcast) == 0) {
			atomic_or459(&g_bcast_woke, (slot == 200u) ? 1u : 2u);
		}
		return;
	}
	if (slot == 100u) {
		uint32_t th = xsys_thread_self();
		uint32_t wrp = xsys_reply_port441();
		if (th == 0u || wrp == 0u) return;
		/* EXC_MASK_BAD_ACCESS (2) | EXC_MASK_BAD_INSTRUCTION (4) | EXC_MASK_BREAKPOINT (64) = 0x46 */
		if (mig_set_exc_ports459(th, wrp, 3613, 0x46u, g_exc_port, 0x80000003u, 1u) != 0) {
			(void)xsys_sem_signal459(g_sem_a);
			return;
		}
		(void)xsys_sem_signal459(g_sem_a);

		/* 1. Cortex-A7 MMU Read Fault on VM_PROT_NONE -> page healed to VM_PROT_READ & instruction re-executed */
		uint32_t v1 = *(volatile uint32_t *)g_fault_va;
		/* 2. Cortex-A7 MMU Write Fault on VM_PROT_READ -> handler sets r0 = 0x4590b007 & advances PC += 4 */
		uint32_t v2 = trigger_ro_write_fault459(g_fault_va, 0xdead4590u);
		/* 3. Apple 32-Bit ARM GDB_TRAP_INSTR1 (0xe7ffdefe) -> sleh_undef EXC_BREAKPOINT (6) */
		uint32_t v3 = trigger_apple_bkpt459();
		/* 4. Architectural ARMv7 bkpt #0x459 (0xe1204579) -> sleh_abort Prefetch Debug EXC_BREAKPOINT (6) */
		uint32_t v4 = trigger_arch_bkpt459();
		/* 5. ARMv7 Undefined Instruction udf (0xe7f459f9) -> sleh_undef EXC_BAD_INSTRUCTION (2) */
		uint32_t v5 = trigger_udf_fault459();

		(void)mig_set_exc_ports459(th, wrp, 3613, 0x46u, 0u, 0x80000003u, 1u);
		(void)xsys_mach_port_dealloc(xsys_task_self(), wrp);
		(void)xsys_mach_port_dealloc(xsys_task_self(), th);

		if (v1 == 0x4590cafeu && *(volatile uint32_t *)g_fault_va == 0x4590cafeu &&
		    v2 == 0x4590b007u && v3 == 0x4590db66u && v4 == 0x4590b459u && v5 == 0x4590bad1u) {
			g_exc_worker_ok = 1u;
		}
		/* Atomic wait-signal handoff: wake main on sem_a and block on sem_b until main signals sem_b */
		if (xsys_sem_wait_signal459(g_sem_b, g_sem_a) == 0 && g_exc_worker_ok == 1u) {
			g_exc_worker_ok = 2u;
		}
	}
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if (g_ctor459 != 3u) return 0xd0;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;

	/* === 1. Mach Exception-Port Management (3413, 3414, 3415) & Kernel Semaphores (3418, 3419, -33..-38) === */
	#pragma pack(push, 4)
	struct { struct mig_hdr459 h; uint32_t ndr[2]; uint32_t a1, a2; } mq;
	struct { struct mig_hdr459 h; uint32_t ndr[2]; int32_t rc; uint32_t v1; uint8_t tr[32]; } mp;
	struct {
		struct mig_hdr459 h;
		uint32_t body_cnt;
		struct mig_port_desc459 ports[32];
		uint32_t ndr[2];
		uint32_t cnt;
		uint32_t words[96];
		uint8_t tr[32];
	} exc_get_rep;
	struct {
		struct mig_hdr459 h;
		uint32_t body_cnt;
		struct mig_port_desc459 p;
		uint32_t ndr[2];
		uint32_t mask, behavior, flavor;
	} exc_swap_req;
	struct {
		struct mig_hdr459 h;
		uint32_t body_cnt;
		struct mig_port_desc459 sem;
		uint8_t tr[32];
	} sem_rep;
	struct {
		struct mig_hdr459 h;
		uint32_t body_cnt;
		struct mig_port_desc459 sem;
	} sem_dreq;
	#pragma pack(pop)

	uint32_t ep1 = 0u, ep2 = 0u, exc_p = 0u;
	for (uint32_t k = 0u; k < 3u; k++) {
		x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3204;
		mq.ndr[1] = 1u; mq.a1 = 1u; /* MACH_PORT_RIGHT_RECEIVE */
		if (mig_rpc459(&mq, 36u, &mp, sizeof(mp), rp, 3304) != 0 || mp.rc != 0 || mp.v1 == 0u) return 0xd1;
		if (k == 0u) ep1 = mp.v1;
		else if (k == 1u) ep2 = mp.v1;
		else exc_p = mp.v1;
	}

	/* MIG 3413 task_set_exception_ports(EXC_MASK_SOFTWARE = 0x20 -> ep1, STATE_IDENTITY|MACH_CODES = 0x80000003, ARM_THREAD_STATE = 1) */
	if (mig_set_exc_ports459(tk, rp, 3413, 0x20u, ep1, 0x80000003u, 1u) != 0) return 0xd1;

	/* MIG 3414 task_get_exception_ports_from_user(0x20) -> 32 port descriptors + masks/behaviors/flavors */
	x_zero(&mq, sizeof(mq)); x_zero(&exc_get_rep, sizeof(exc_get_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3414;
	mq.ndr[1] = 1u; mq.a1 = 0x20u;
	if (mig_rpc459(&mq, 36u, &exc_get_rep, sizeof(exc_get_rep), rp, 3514) != 0 ||
	    (exc_get_rep.h.bits & 0x80000000u) == 0u || exc_get_rep.body_cnt != 32u ||
	    exc_get_rep.cnt != 1u || exc_get_rep.ports[0].name != ep1 ||
	    exc_get_rep.words[0] != 0x20u || exc_get_rep.words[1] != 0x80000003u || exc_get_rep.words[2] != 1u) {
		return 0xd2;
	}
	for (uint32_t i = 0u; i < 32u; i++) {
		if (exc_get_rep.ports[i].name != 0u) (void)xsys_mach_port_dealloc(tk, exc_get_rep.ports[i].name);
	}

	/* MIG 3415 task_swap_exception_ports(0x20: ep1 -> ep2), verify old == ep1, then clear to MACH_PORT_NULL */
	x_zero(&exc_swap_req, sizeof(exc_swap_req)); x_zero(&exc_get_rep, sizeof(exc_get_rep));
	exc_swap_req.h.bits = 0x80000000u | 19u | (21u << 8); exc_swap_req.h.size = 60u;
	exc_swap_req.h.remote = tk; exc_swap_req.h.local = rp; exc_swap_req.h.id = 3415;
	exc_swap_req.body_cnt = 1u; exc_swap_req.p.name = ep2; exc_swap_req.p.disp = 20u; exc_swap_req.p.type = 0u;
	exc_swap_req.ndr[1] = 1u; exc_swap_req.mask = 0x20u; exc_swap_req.behavior = 0x80000003u; exc_swap_req.flavor = 1u;
	if (mig_rpc459(&exc_swap_req, 60u, &exc_get_rep, sizeof(exc_get_rep), rp, 3515) != 0 ||
	    exc_get_rep.body_cnt != 32u || exc_get_rep.cnt != 1u || exc_get_rep.ports[0].name != ep1) {
		return 0xd2;
	}
	for (uint32_t i = 0u; i < 32u; i++) {
		if (exc_get_rep.ports[i].name != 0u) (void)xsys_mach_port_dealloc(tk, exc_get_rep.ports[i].name);
	}
	if (mig_set_exc_ports459(tk, rp, 3413, 0x20u, 0u, 0x80000003u, 1u) != 0) return 0xd2;

	/* MIG 3418 semaphore_create x3 + timedwait (-38) timeout (49) + signal (-33) / wait (-36) */
	uint32_t sems[3] = { 0u, 0u, 0u };
	for (uint32_t i = 0u; i < 3u; i++) {
		x_zero(&mq, sizeof(mq)); x_zero(&sem_rep, sizeof(sem_rep));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3418;
		mq.ndr[1] = 1u; mq.a1 = 0u /* SYNC_POLICY_FIFO */; mq.a2 = 0u;
		if (mig_rpc459(&mq, 40u, &sem_rep, sizeof(sem_rep), rp, 3518) != 0 ||
		    (sem_rep.h.bits & 0x80000000u) == 0u || sem_rep.body_cnt != 1u || sem_rep.sem.name == 0u) {
			return 0xd3;
		}
		sems[i] = sem_rep.sem.name;
	}
	if (xsys_sem_timedwait459(sems[0], 0u, 0u) != 49 /* KERN_OPERATION_TIMED_OUT */ ||
	    xsys_sem_timedwait459(sems[0], 0u, 1500000u /* 1.5ms */) != 49 ||
	    xsys_sem_signal459(sems[0]) != 0 ||
	    xsys_sem_wait459(sems[0]) != 0) {
		return 0xd3;
	}

	/* === 2. Live 5-Exception Hardware & Trap Self-Healing Suite (MIG 2407 -> 2507) & Semaphore Broadcast === */
	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0xd4;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0xd4;
	g_plug_fn = pfn;

	uint32_t fva = 0u;
	if (xsys_vm_allocate(tk, &fva, 4096u) != 0 || fva == 0u) return 0xd4;
	*(volatile uint32_t *)fva = 0x4590cafeu;
	if (mig_vm_protect459(tk, rp, fva, 4096u, 0u /* VM_PROT_NONE */) != 0) return 0xd4;

	g_exc_port = exc_p;
	g_fault_va = fva;
	g_sem_a = sems[0];
	g_sem_b = sems[1];
	g_sem_bcast = sems[2];
	g_bcast_ready = 0u;
	g_bcast_woke = 0u;
	g_exc_worker_ok = 0u;

	if (xsys_dispatch_wq_init() != 0) return 0xd4;
	if (xsys_dispatch_async_f((uint32_t)&wq_multirole459, 200u, 1u) != 0 ||
	    xsys_dispatch_async_f((uint32_t)&wq_multirole459, 201u, 1u) != 0) {
		return 0xd4;
	}
	for (uint32_t sp = 0u; sp < 500000u && g_bcast_ready < 2u; sp++) xsys_swtch_pri();
	if (g_bcast_ready != 2u) return 0xd4;
	for (uint32_t sp = 0u; sp < 64u; sp++) xsys_swtch_pri();
	if (xsys_sem_signal_all459(g_sem_bcast) != 0) return 0xd4;
	for (uint32_t sp = 0u; sp < 500000u && g_bcast_woke != 3u; sp++) xsys_swtch_pri();
	if (g_bcast_woke != 3u) return 0xd4;

	if (xsys_dispatch_async_f((uint32_t)&wq_multirole459, 100u, 1u) != 0) return 0xd5;
	if (xsys_sem_timedwait459(g_sem_a, 3u, 0u) != 0) return 0xd5;

	#pragma pack(push, 4)
	struct {
		struct mig_hdr459 h;
		uint32_t body_cnt;
		struct mig_port_desc459 thr_p;
		struct mig_port_desc459 tsk_p;
		uint32_t ndr[2];
		int32_t  exception;
		uint32_t code_cnt;
		int64_t  code[2];
		int32_t  flavor;
		uint32_t old_cnt;
		uint32_t old_state[17];
		uint8_t  tr[64];
	} exc_rx;
	struct {
		struct mig_hdr459 h;
		uint32_t ndr[2];
		int32_t  rc;
		int32_t  flavor;
		uint32_t new_cnt;
		uint32_t new_state[17];
	} exc_tx;
	#pragma pack(pop)

	uint32_t exc_handled = 0u;
	for (uint32_t step = 0u; step < 5u; step++) {
		x_zero(&exc_rx, sizeof(exc_rx));
		if (xsys_mach_msg(&exc_rx, 0x102u, 0u, sizeof(exc_rx), exc_p, 3000u) != 0) return 0xd5;
		if (exc_rx.h.id != 2407 /* mach_exception_raise_state_identity */ ||
		    (exc_rx.h.bits & 0x80000000u) == 0u || exc_rx.body_cnt != 2u ||
		    exc_rx.code_cnt != 2u || exc_rx.flavor != 1 || exc_rx.old_cnt != 17u) {
			return 0xd5;
		}
		x_zero(&exc_tx, sizeof(exc_tx));
		exc_tx.h.bits = 18u /* MACH_MSG_TYPE_MOVE_SEND_ONCE */;
		exc_tx.h.size = 112u;
		exc_tx.h.remote = exc_rx.h.remote;
		exc_tx.h.id = 2507;
		exc_tx.ndr[1] = 1u;
		exc_tx.rc = 0;
		exc_tx.flavor = 1;
		exc_tx.new_cnt = 17u;
		for (uint32_t r = 0u; r < 17u; r++) exc_tx.new_state[r] = exc_rx.old_state[r];

		if (step == 0u) {
			/* MMU Read Fault on VM_PROT_NONE: heal page protection, keep exact PC for re-execution */
			if (exc_rx.exception != 1 /* EXC_BAD_ACCESS */ ||
			    exc_rx.code[0] != 2ll /* KERN_PROTECTION_FAILURE */ ||
			    (uint32_t)exc_rx.code[1] != fva) return 0xd5;
			if (mig_vm_protect459(tk, rp, fva, 4096u, 1u /* VM_PROT_READ */) != 0) return 0xd5;
		} else if (step == 1u) {
			/* MMU Write Fault on VM_PROT_READ: inject r0 = 0x4590b007 & skip str (PC += 4) */
			if (exc_rx.exception != 1 || exc_rx.code[0] != 2ll ||
			    (uint32_t)exc_rx.code[1] != fva || exc_rx.old_state[1] != 0xdead4590u) return 0xd5;
			exc_tx.new_state[0] = 0x4590b007u;
			exc_tx.new_state[15] = exc_rx.old_state[15] + 4u;
		} else if (step == 2u) {
			/* Apple 32-Bit ARM Breakpoint 0xe7ffdefe via sleh_undef -> EXC_BREAKPOINT (6) */
			if (exc_rx.exception != 6 /* EXC_BREAKPOINT */ ||
			    exc_rx.code[0] != 1ll || (uint32_t)exc_rx.code[1] != 0xe7ffdefeu) return 0xd6;
			exc_tx.new_state[0] = 0x4590db66u;
			exc_tx.new_state[15] = exc_rx.old_state[15] + 4u;
		} else if (step == 3u) {
			/* Architectural ARMv7 bkpt #0x459 via sleh_abort -> EXC_BREAKPOINT (6) */
			if (exc_rx.exception != 6 /* EXC_BREAKPOINT */ ||
			    exc_rx.code[0] != 1ll || (uint32_t)exc_rx.code[1] != exc_rx.old_state[15]) return 0xd6;
			exc_tx.new_state[0] = 0x4590b459u;
			exc_tx.new_state[15] = exc_rx.old_state[15] + 4u;
		} else {
			/* ARMv7 Undefined Instruction udf 0xe7f459f9 via sleh_undef -> EXC_BAD_INSTRUCTION (2) */
			if (exc_rx.exception != 2 /* EXC_BAD_INSTRUCTION */ ||
			    exc_rx.code[0] != 1ll || (uint32_t)exc_rx.code[1] != 0xe7f459f9u) return 0xd6;
			exc_tx.new_state[0] = 0x4590bad1u;
			exc_tx.new_state[15] = exc_rx.old_state[15] + 4u;
		}

		if (xsys_mach_msg(&exc_tx, 1u, 112u, 0u, 0u, 0u) != 0) return 0xd6;
		if (exc_rx.thr_p.name != 0u) (void)xsys_mach_port_dealloc(tk, exc_rx.thr_p.name);
		if (exc_rx.tsk_p.name != 0u) (void)xsys_mach_port_dealloc(tk, exc_rx.tsk_p.name);
		exc_handled++;
	}

	if (xsys_sem_timedwait459(g_sem_a, 3u, 0u) != 0 || g_exc_worker_ok != 1u) return 0xd6;
	if (xsys_sem_signal459(g_sem_b) != 0) return 0xd6;
	for (uint32_t sp = 0u; sp < 500000u && g_exc_worker_ok != 2u; sp++) xsys_swtch_pri();
	if (g_exc_worker_ok != 2u) return 0xd6;

	for (uint32_t i = 0u; i < 3u; i++) {
		x_zero(&sem_dreq, sizeof(sem_dreq)); x_zero(&mp, sizeof(mp));
		sem_dreq.h.bits = 0x80000000u | 19u | (21u << 8); sem_dreq.h.size = 40u;
		sem_dreq.h.remote = tk; sem_dreq.h.local = rp; sem_dreq.h.id = 3419; /* semaphore_destroy */
		sem_dreq.body_cnt = 1u; sem_dreq.sem.name = sems[i]; sem_dreq.sem.disp = 19u /* COPY_SEND */; sem_dreq.sem.type = 0u;
		if (mig_rpc459(&sem_dreq, 40u, &mp, sizeof(mp), rp, 3519) != 0 || mp.rc != 0) return 0xd6;
		(void)xsys_mach_port_dealloc(tk, sems[i]);
	}
	uint32_t ep_list[3] = { ep1, ep2, exc_p };
	for (uint32_t i = 0u; i < 3u; i++) {
		x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3205;
		mq.ndr[1] = 1u; mq.a1 = ep_list[i];
		if (mig_rpc459(&mq, 36u, &mp, sizeof(mp), rp, 3305) != 0 || mp.rc != 0) return 0xd6;
	}
	(void)xsys_vm_deallocate(tk, fva, 4096u);

	/* === 3. RFC 1981 / RFC 3542 IPv6 Dynamic Path-MTU Discovery (ICMP6_PACKET_TOO_BIG=2 -> 1360 B) === */
	int ctl6 = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	if (ctl6 < 0) return 0xd7;

	#pragma pack(push, 1)
	struct { char ifr_name[16]; struct sockaddr_in6_459 ifr_addr; uint8_t pad[244]; } dif6;
	#pragma pack(pop)
	x_zero(&dif6, sizeof(dif6));
	x_strcopy(dif6.ifr_name, "lo0", 16u);
	dif6.ifr_addr.sin6_len = 28u;
	dif6.ifr_addr.sin6_family = 30u;
	dif6.ifr_addr.sin6_addr[0] = 0xfdu; dif6.ifr_addr.sin6_addr[2] = 0x04u; dif6.ifr_addr.sin6_addr[3] = 0x59u;
	dif6.ifr_addr.sin6_addr[15] = 0x01u;
	(void)xsys_ioctl442(ctl6, 0x81206919u /* SIOCDIFADDR_IN6 (288 B) */, &dif6);

	struct in6_aliasreq32_459 a6;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, "lo0", 16u);
	a6.ifra_addr = dif6.ifr_addr; /* fd00:459::1 on lo0 (carrier always UP, LOMTU = 16384) */
	a6.ifra_prefixmask.sin6_len = 28u;
	a6.ifra_prefixmask.sin6_family = 30u;
	for (uint32_t i = 0u; i < 16u; i++) a6.ifra_prefixmask.sin6_addr[i] = 0xffu; /* /128 host route */
	a6.ifra_flags = 0x0020 /* IN6_IFF_NODAD */;
	a6.ia6t_vltime = 0xffffffffu;
	a6.ia6t_pltime = 0xffffffffu;
	if (xsys_ioctl442(ctl6, 0x8078691au /* SIOCAIFADDR_IN6_32 */, &a6) != 0) {
		xsys_close(ctl6); return 0xd7;
	}

	int u6_pmtu = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int u6_peer = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int ic6_s   = xsys_socket442(30, 3 /* SOCK_RAW */, 58 /* IPPROTO_ICMPV6 */);
	struct sockaddr_in6_459 sa_loc, sa_rem, sa_dst;
	x_zero(&sa_loc, sizeof(sa_loc)); x_zero(&sa_rem, sizeof(sa_rem)); x_zero(&sa_dst, sizeof(sa_dst));
	sa_loc = a6.ifra_addr; sa_loc.sin6_port = bswap16_459(14591u);
	sa_rem = a6.ifra_addr; sa_rem.sin6_port = bswap16_459(14592u);
	sa_dst = a6.ifra_addr;

	uint32_t one = 1u, milen = sizeof(struct ip6_mtuinfo459), discovered_pmtu = 0u;
	struct ip6_mtuinfo459 mi_before, mi_after;
	x_zero(&mi_before, sizeof(mi_before)); x_zero(&mi_after, sizeof(mi_after));
	int pmtu_setup_ok = (u6_pmtu >= 0 && u6_peer >= 0 && ic6_s >= 0 &&
	    xsys_bind442(u6_pmtu, &sa_loc, 28u) == 0 &&
	    xsys_bind442(u6_peer, &sa_rem, 28u) == 0 &&
	    xsys_connect459(u6_pmtu, &sa_rem, 28u) == 0 &&
	    xsys_setsockopt443(u6_pmtu, 41, 43 /* IPV6_RECVPATHMTU */, &one, 4u) == 0 &&
	    xsys_getsockopt450(u6_pmtu, 41, 44 /* IPV6_PATHMTU */, &mi_before, &milen) == 0 &&
	    milen == 32u && mi_before.ip6m_mtu == 16384u);
	if (u6_pmtu >= 0) (void)xsys_fcntl442(u6_pmtu, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	int saw_pmtu_cmsg = 0;
	if (pmtu_setup_ok) {
		uint8_t ptb[56];
		x_zero(ptb, sizeof(ptb));
		ptb[0] = 2u; /* ICMP6_PACKET_TOO_BIG */
		ptb[1] = 0u;
		/* icmp6_mtu = 1360 (0x00000550) in network byte order */
		ptb[4] = 0x00u; ptb[5] = 0x00u; ptb[6] = 0x05u; ptb[7] = 0x50u;
		/* Embedded inner IPv6 header (40 B) + UDP header (8 B) matching u6_pmtu */
		uint8_t *eip6 = ptb + 8u;
		eip6[0] = 0x60u;
		eip6[4] = 0x00u; eip6[5] = 32u; /* ip6_plen = 32 */
		eip6[6] = 17u;                  /* IPPROTO_UDP */
		eip6[7] = 64u;
		memcpy(eip6 + 8u,  sa_loc.sin6_addr, 16u);
		memcpy(eip6 + 24u, sa_rem.sin6_addr, 16u);
		uint8_t *euh = ptb + 48u;
		*(uint16_t *)(euh + 0u) = sa_loc.sin6_port;
		*(uint16_t *)(euh + 2u) = sa_rem.sin6_port;
		*(uint16_t *)(euh + 4u) = bswap16_459(32u);
		*(uint16_t *)(euh + 6u) = bswap16_459(0x4590u);

		if (xsys_sendto442(ic6_s, ptb, 56u, 0, &sa_dst, 28u) == 56) {
			uint8_t rpay[16], rctl[128] __attribute__((aligned(4)));
			struct iovec32_459 riov = { (uint32_t)rpay, sizeof(rpay) };
			struct user32_msghdr459 rmh;
			for (uint32_t t = 0u; t < 400u && !saw_pmtu_cmsg; t++) {
				x_zero(rpay, sizeof(rpay));
				x_zero(rctl, sizeof(rctl));
				x_zero(&rmh, sizeof(rmh));
				rmh.msg_iov = (uint32_t)&riov;
				rmh.msg_iovlen = 1;
				rmh.msg_control = (uint32_t)rctl;
				rmh.msg_controllen = sizeof(rctl);
				int mrn = xsys_recvmsg452(u6_pmtu, &rmh, 0);
				if (mrn == -40 /* -EMSGSIZE clears transient so_error */) continue;
				if (mrn >= 0) {
					uint32_t co = 0u;
					while (co + 12u <= rmh.msg_controllen) {
						const struct cmsghdr459 *cm = (const struct cmsghdr459 *)(rctl + co);
						if (cm->cmsg_len < 12u || co + cm->cmsg_len > rmh.msg_controllen) break;
						if (cm->cmsg_level == 41 && cm->cmsg_type == 44 /* IPV6_PATHMTU */ && cm->cmsg_len >= 44u) {
							const struct ip6_mtuinfo459 *mi = (const struct ip6_mtuinfo459 *)(rctl + co + 12u);
							if (mi->ip6m_mtu == 1360u) saw_pmtu_cmsg = 1;
						}
						uint32_t adv = (cm->cmsg_len + 3u) & ~3u;
						if (adv == 0u) break;
						co += adv;
					}
					break;
				}
				xsys_swtch_pri();
			}
			milen = sizeof(mi_after);
			if (xsys_getsockopt450(u6_pmtu, 41, 44 /* IPV6_PATHMTU */, &mi_after, &milen) == 0 && milen == 32u) {
				discovered_pmtu = mi_after.ip6m_mtu;
			}
		}
	}
	if (ic6_s >= 0) xsys_close(ic6_s);
	if (u6_peer >= 0) xsys_close(u6_peer);
	if (u6_pmtu >= 0) xsys_close(u6_pmtu);
	(void)xsys_ioctl442(ctl6, 0x81206919u /* SIOCDIFADDR_IN6 (288 B) */, &dif6);
	xsys_close(ctl6);
	if (!pmtu_setup_ok) return 0xd8;
	if (!saw_pmtu_cmsg || discovered_pmtu != 1360u) return 0xd9;

	/* === 4. Dual-Stack RFC 3678 Any-Source & Source-Specific Multicast Filter State Machine (80..85) === */
	uint32_t ssm_mask = 0u;
	/* 4A. IPv4 239.252.4.59:14594 on lo0 (ifindex = 1) */
	{
		int m4_rx = xsys_socket442(2, 2, 17);
		int m4_tx = xsys_socket442(2, 2, 17);
		if (m4_rx < 0 || m4_tx < 0) return 0xda;
		(void)xsys_fcntl442(m4_rx, 4, 4u);
		uint32_t reuse = 1u;
		(void)xsys_setsockopt443(m4_rx, 0xffff, 0x0004 /* SO_REUSEADDR */, &reuse, 4u);

		struct sockaddr_in459 any4, grp4, lo4_a, lo4_b;
		x_zero(&any4, sizeof(any4)); any4.sin_len = 16u; any4.sin_family = 2u; any4.sin_port = bswap16_459(14594u);
		x_zero(&grp4, sizeof(grp4)); grp4.sin_len = 16u; grp4.sin_family = 2u; grp4.sin_port = bswap16_459(14594u);
		grp4.sin_addr = bswap32_459(0xeffc043bu /* 239.252.4.59 */);
		x_zero(&lo4_a, sizeof(lo4_a)); lo4_a.sin_len = 16u; lo4_a.sin_family = 2u; lo4_a.sin_addr = bswap32_459(0x7f000001u);
		x_zero(&lo4_b, sizeof(lo4_b)); lo4_b.sin_len = 16u; lo4_b.sin_family = 2u; lo4_b.sin_addr = bswap32_459(0x7f000002u);

		struct group_req459 gr4;
		struct group_source_req459 gsr4_a, gsr4_b;
		x_zero(&gr4, sizeof(gr4)); gr4.gr_interface = 1u; memcpy(gr4.gr_group, &grp4, 16u);
		x_zero(&gsr4_a, sizeof(gsr4_a)); gsr4_a.gsr_interface = 1u; memcpy(gsr4_a.gsr_group, &grp4, 16u); memcpy(gsr4_a.gsr_source, &lo4_a, 16u);
		x_zero(&gsr4_b, sizeof(gsr4_b)); gsr4_b.gsr_interface = 1u; memcpy(gsr4_b.gsr_group, &grp4, 16u); memcpy(gsr4_b.gsr_source, &lo4_b, 16u);

		uint8_t mbuf[32];
		uint32_t mcast_if4 = lo4_a.sin_addr;
		uint8_t mloop4 = 1u;
		if (xsys_bind442(m4_rx, &any4, 16u) == 0 &&
		    xsys_bind442(m4_tx, &lo4_a, 16u) == 0 &&
		    xsys_setsockopt443(m4_tx, 0, 9 /* IP_MULTICAST_IF */, &mcast_if4, 4u) == 0 &&
		    xsys_setsockopt443(m4_tx, 0, 11 /* IP_MULTICAST_LOOP */, &mloop4, 1u) == 0 &&
		    xsys_setsockopt443(m4_rx, 0, 80 /* MCAST_JOIN_GROUP */, &gr4, 132u) == 0) {
			if (xsys_sendto442(m4_tx, "M4_ANY_PASS", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 200u; t++) {
					if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == 11 && x_memeq(mbuf, "M4_ANY_PASS", 11u)) {
						ssm_mask |= 1u; break;
					}
					xsys_swtch_pri();
				}
			}
			/* Block 127.0.0.1 -> packet must be filtered (-35 -EAGAIN) */
			if (xsys_setsockopt443(m4_rx, 0, 84 /* MCAST_BLOCK_SOURCE */, &gsr4_a, 260u) == 0 &&
			    xsys_sendto442(m4_tx, "M4_BLK_DROP", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
				if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == -35) ssm_mask |= 2u;
			}
			/* Unblock 127.0.0.1 -> packet must pass again */
			if (xsys_setsockopt443(m4_rx, 0, 85 /* MCAST_UNBLOCK_SOURCE */, &gsr4_a, 260u) == 0 &&
			    xsys_sendto442(m4_tx, "M4_UNBLK_OK", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 200u; t++) {
					if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == 11 && x_memeq(mbuf, "M4_UNBLK_OK", 11u)) {
						ssm_mask |= 4u; break;
					}
					xsys_swtch_pri();
				}
			}
			/* Leave any-source, join SSM (group, 127.0.0.2) -> 127.0.0.1 rejected; add (group, 127.0.0.1) -> passes */
			if (xsys_setsockopt443(m4_rx, 0, 81 /* MCAST_LEAVE_GROUP */, &gr4, 132u) == 0 &&
			    xsys_setsockopt443(m4_rx, 0, 82 /* MCAST_JOIN_SOURCE_GROUP */, &gsr4_b, 260u) == 0 &&
			    xsys_sendto442(m4_tx, "M4_SSM_REJ!", 11u, 0, &grp4, 16u) == 11) {
				for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
				if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == -35 &&
				    xsys_setsockopt443(m4_rx, 0, 82 /* MCAST_JOIN_SOURCE_GROUP */, &gsr4_a, 260u) == 0 &&
				    xsys_sendto442(m4_tx, "M4_SSM_PASS", 11u, 0, &grp4, 16u) == 11) {
					for (uint32_t t = 0u; t < 200u; t++) {
						if (xsys_recvfrom442(m4_rx, mbuf, sizeof(mbuf), 0, 0, 0) == 11 && x_memeq(mbuf, "M4_SSM_PASS", 11u)) {
							ssm_mask |= 8u; break;
						}
						xsys_swtch_pri();
					}
					if (xsys_setsockopt443(m4_rx, 0, 83 /* MCAST_LEAVE_SOURCE_GROUP */, &gsr4_a, 260u) != 0 ||
					    xsys_setsockopt443(m4_rx, 0, 83 /* MCAST_LEAVE_SOURCE_GROUP */, &gsr4_b, 260u) != 0) {
						ssm_mask = 0u;
					}
				}
			}
		}
		xsys_close(m4_tx);
		xsys_close(m4_rx);
		if ((ssm_mask & 0xfu) != 0xfu) return 0xdb;
	}

	/* 4B. IPv6 [ff02::459]:14596 on lo0 (ifindex = 1) */
	{
		int m6_rx = xsys_socket442(30, 2, 17);
		int m6_tx = xsys_socket442(30, 2, 17);
		if (m6_rx < 0 || m6_tx < 0) return 0xdc;
		(void)xsys_fcntl442(m6_rx, 4, 4u);
		uint32_t reuse = 1u, lo_idx = 1u, mloop6 = 1u;
		(void)xsys_setsockopt443(m6_rx, 0xffff, 0x0004, &reuse, 4u);

		struct sockaddr_in6_459 any6, grp6, src6;
		x_zero(&any6, sizeof(any6)); any6.sin6_len = 28u; any6.sin6_family = 30u; any6.sin6_port = bswap16_459(14596u);
		x_zero(&grp6, sizeof(grp6)); grp6.sin6_len = 28u; grp6.sin6_family = 30u; grp6.sin6_port = bswap16_459(14596u);
		grp6.sin6_addr[0] = 0xffu; grp6.sin6_addr[1] = 0x02u; grp6.sin6_addr[14] = 0x04u; grp6.sin6_addr[15] = 0x59u;
		grp6.sin6_scope_id = 1u;
		x_zero(&src6, sizeof(src6)); src6.sin6_len = 28u; src6.sin6_family = 30u; src6.sin6_addr[15] = 1u;

		struct group_req459 gr6;
		struct group_source_req459 gsr6;
		x_zero(&gr6, sizeof(gr6)); gr6.gr_interface = 1u; memcpy(gr6.gr_group, &grp6, 28u);
		x_zero(&gsr6, sizeof(gsr6)); gsr6.gsr_interface = 1u; memcpy(gsr6.gsr_group, &grp6, 28u); memcpy(gsr6.gsr_source, &src6, 28u);

		uint8_t mbuf6[32];
		if (xsys_bind442(m6_rx, &any6, 28u) == 0 &&
		    xsys_bind442(m6_tx, &src6, 28u) == 0 &&
		    xsys_setsockopt443(m6_tx, 41, 9 /* IPV6_MULTICAST_IF */, &lo_idx, 4u) == 0 &&
		    xsys_setsockopt443(m6_tx, 41, 11 /* IPV6_MULTICAST_LOOP */, &mloop6, 4u) == 0 &&
		    xsys_setsockopt443(m6_rx, 41, 80 /* MCAST_JOIN_GROUP */, &gr6, 132u) == 0) {
			if (xsys_sendto442(m6_tx, "M6_ANY_PASS", 11u, 0, &grp6, 28u) == 11) {
				for (uint32_t t = 0u; t < 200u; t++) {
					if (xsys_recvfrom442(m6_rx, mbuf6, sizeof(mbuf6), 0, 0, 0) == 11 && x_memeq(mbuf6, "M6_ANY_PASS", 11u)) {
						ssm_mask |= 0x10u; break;
					}
					xsys_swtch_pri();
				}
			}
			if (xsys_setsockopt443(m6_rx, 41, 84 /* MCAST_BLOCK_SOURCE */, &gsr6, 260u) == 0 &&
			    xsys_sendto442(m6_tx, "M6_BLK_DROP", 11u, 0, &grp6, 28u) == 11) {
				for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
				if (xsys_recvfrom442(m6_rx, mbuf6, sizeof(mbuf6), 0, 0, 0) == -35 &&
				    xsys_setsockopt443(m6_rx, 41, 85 /* MCAST_UNBLOCK_SOURCE */, &gsr6, 260u) == 0 &&
				    xsys_setsockopt443(m6_rx, 41, 81 /* MCAST_LEAVE_GROUP */, &gr6, 132u) == 0 &&
				    xsys_setsockopt443(m6_rx, 41, 82 /* MCAST_JOIN_SOURCE_GROUP */, &gsr6, 260u) == 0 &&
				    xsys_sendto442(m6_tx, "M6_SSM_PASS", 11u, 0, &grp6, 28u) == 11) {
					for (uint32_t t = 0u; t < 200u; t++) {
						if (xsys_recvfrom442(m6_rx, mbuf6, sizeof(mbuf6), 0, 0, 0) == 11 && x_memeq(mbuf6, "M6_SSM_PASS", 11u)) {
							ssm_mask |= 0x20u; break;
						}
						xsys_swtch_pri();
					}
					if (xsys_setsockopt443(m6_rx, 41, 83 /* MCAST_LEAVE_SOURCE_GROUP */, &gsr6, 260u) != 0) {
						ssm_mask = 0u;
					}
				}
			}
		}
		xsys_close(m6_tx);
		xsys_close(m6_rx);
		if (ssm_mask != 0x3fu) return 0xdc;
	}

	/* === 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric Violet Band 180..202 (0x881f) + XPC1 "EP459" === */
	g_plug_xor = 0u;
	g_done_mask = 0u;
	uint32_t prev_wq = xsys_wq_done_count();
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_multirole459, s, 1u) != 0) return 0xdd;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xdd;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xdd;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(180u, 202u, 0x881fu /* Electric Violet */, &fb_hash) != 0 || fb_hash == 0u) return 0xde;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xdf;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4590beefu, 0u, &gport) != 0 || gport == 0u) return 0xdf;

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
	reg_msg.id = 0x4591;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe0;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe0;
	if (req_msg.id != 0x4592 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe0;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 8u || !x_memeq(op_ptr, "exc_pmtu", 8u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe0;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe1;
	/* Note: keys MUST be sorted lexicographically for bplist_get binary/linear consistency */
	struct xcf_kv459 rep_kvs[5] = {
		{ "exc_cnt",  1u, (uint64_t)exc_handled,     0,       0u },
		{ "pmtu",     1u, (uint64_t)discovered_pmtu, 0,       0u },
		{ "ssm_mask", 1u, (uint64_t)ssm_mask,        0,       0u },
		{ "status",   2u, 0ull,                      "EP459", 5u },
		{ "wq_xor",   1u, (uint64_t)g_plug_xor,      0,       0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe1;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4593;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = rep_va;
	rep_msg.ool_size = 4096u;
	rep_msg.dealloc = 1u;
	rep_msg.copy = 1u;
	rep_msg.type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)rep_bplen;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe1;

	x_zero(&ack_msg, sizeof(ack_msg));
	if (xsys_mach_msg(&ack_msg, 0x03000102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 ||
	    ack_msg.id != 0x4594) {
		return 0xe1;
	}

	return 0x88;
}
