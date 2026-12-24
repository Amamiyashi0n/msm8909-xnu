typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;

__attribute__((used, visibility("default"))) void dyld_stub_binder(void) __asm__("dyld_stub_binder");
void dyld_stub_binder(void) {}

static inline int32_t lsys0(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return r0;
}

static inline int32_t lsys1(int32_t num, uint32_t a) {
	register uint32_t r0 __asm__("r0") = a;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys2(int32_t num, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys3(int32_t num, uint32_t a, uint32_t b, uint32_t c) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys3e(int32_t num, uint32_t a, uint32_t b, uint32_t c) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12)
		:
		: "r3", "memory", "cc"
	);
	return (int32_t)r0;
}

static inline int32_t lsys5_trap(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register uint32_t r4 __asm__("r4") = e;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys5_errno(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register uint32_t r4 __asm__("r4") = e;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcs 1f\n\t"
		"mov r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static inline int32_t lsys6(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register uint32_t r4 __asm__("r4") = e;
	register uint32_t r5 __asm__("r5") = f;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys7e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static inline int32_t lmach_msg7(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t notify) {
	register uint32_t r0 __asm__("r0") = (uint32_t)msg;
	register uint32_t r1 __asm__("r1") = opt;
	register uint32_t r2 __asm__("r2") = ssz;
	register uint32_t r3 __asm__("r3") = rsz;
	register uint32_t r4 __asm__("r4") = rname;
	register uint32_t r5 __asm__("r5") = to;
	register uint32_t r6 __asm__("r6") = notify;
	register int32_t r12 __asm__("r12") = -31;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

/* Indirect call helpers (0 blx!) for /usr/lib/dyld runtime dispatch vector */
static __attribute__((noinline)) uint32_t lcall0(uint32_t fn) {
	register uint32_t r0 __asm__("r0") = 0;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}
static __attribute__((noinline)) uint32_t lcall1(uint32_t fn, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}
static __attribute__((noinline)) uint32_t lcall2(uint32_t fn, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

static volatile uint32_t g_ctor_seq = 0u;
static uint32_t g_dyld_ops[7];

__attribute__((used, visibility("default"), noinline))
void xsys_bind_dyld_ops(const uint32_t *ops) {
	for (int i = 0; i < 7; i++) g_dyld_ops[i] = ops[i];
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_dlopen(const char *path, int mode) {
	return g_dyld_ops[0] ? lcall2(g_dyld_ops[0], (uint32_t)path, (uint32_t)mode) : 0u;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_dlsym(uint32_t handle, const char *sym) {
	return g_dyld_ops[1] ? lcall2(g_dyld_ops[1], handle, (uint32_t)sym) : 0u;
}

__attribute__((used, visibility("default"), noinline))
int xsys_dladdr(uint32_t addr, void *info) {
	return g_dyld_ops[2] ? (int)lcall2(g_dyld_ops[2], addr, (uint32_t)info) : 0;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_dyld_image_count(void) {
	return g_dyld_ops[3] ? lcall0(g_dyld_ops[3]) : 0u;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_dyld_get_image_header(uint32_t idx) {
	return g_dyld_ops[4] ? lcall1(g_dyld_ops[4], idx) : 0u;
}

__attribute__((used, visibility("default"), noinline))
const char *xsys_dyld_get_image_name(uint32_t idx) {
	return g_dyld_ops[5] ? (const char *)lcall1(g_dyld_ops[5], idx) : (const char *)0;
}

/* #433 SYS_proc_info (336, munge_wwwlww) & Guarded Mach Ports (-24 / -25) */
__attribute__((used, visibility("default"), noinline))
int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz) {
	return lsys7e(336, (uint32_t)callnum, (uint32_t)pid, flavor, arg_lo, arg_hi, (uint32_t)buf, (uint32_t)bufsz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_proc_setthreadname(const char *name) {
	uint32_t n = 0u;
	while (name[n] && n < 62u) n++;
	return lsys7e(336, 5u /* SETCONTROL */, (uint32_t)lsys0(20), 2u /* THREADNAME */, 0u, 0u, (uint32_t)name, n + 1u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port) {
	struct {
		uint32_t flags;
		uint32_t mpl;
		uint64_t reserved[2];
	} __attribute__((aligned(8))) opts;
	opts.flags = flags;
	opts.mpl = qlimit;
	opts.reserved[0] = 0ull;
	opts.reserved[1] = 0ull;
	return lsys5_trap(-24, task, (uint32_t)&opts, guard_lo, guard_hi, (uint32_t)out_port);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi) {
	return lsys5_trap(-25, task, port, (uint32_t)srdelta, guard_lo, guard_hi);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_task_self(void) { return (uint32_t)lsys0(-28); }

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_mach_reply_port(void) { return (uint32_t)lsys0(-26); }

__attribute__((used, visibility("default"), noinline))
int xsys_mach_port_dealloc(uint32_t task, uint32_t name) { return lsys2(-18, task, name); }

__attribute__((used, visibility("default"), noinline))
int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to) {
	return lmach_msg7(msg, opt, ssz, rsz, rname, to, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_get_bootstrap_port(uint32_t *out_bs) {
	uint32_t tk = (uint32_t)lsys0(-28);
	uint32_t rp = (uint32_t)lsys0(-26);
	if (tk == 0u || rp == 0u) return -1;
	#pragma pack(push, 4)
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t ndr[8]; int32_t which; } gq;
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint32_t desc_cnt; uint32_t port_name, pad1; uint16_t pad2; uint8_t disp, type; uint8_t tr[16]; } gp;
	#pragma pack(pop)
	union { typeof(gq) q; typeof(gp) p; } u;
	for (uint32_t i = 0u; i < sizeof(u); i++) ((uint8_t *)&u)[i] = 0u;
	u.q.bits = 19u | (21u << 8);
	u.q.size = 36u;
	u.q.remote = tk;
	u.q.local = rp;
	u.q.id = 3409;
	u.q.ndr[4] = 1u;
	u.q.which = 4;
	int rc = lmach_msg7(&u, 0x113u, 36u, sizeof(gp), rp, 500u, 0u);
	lsys2(-18, tk, rp);
	if (rc != 0 || u.p.id != 3509 || (u.p.bits & 0x80000000u) == 0u || u.p.port_name == 0u) return -2;
	*out_bs = u.p.port_name;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_getpid(void) { return lsys0(20); }

__attribute__((used, visibility("default"), noinline))
int xsys_getppid(void) { return lsys0(39); }

__attribute__((used, visibility("default"), noinline))
int xsys_getpgrp(void) { return lsys0(81); }

__attribute__((used, visibility("default"), noinline))
int xsys_kill(int pid, int sig) { return lsys3e(37, (uint32_t)pid, (uint32_t)sig, 1u); }

__attribute__((used, visibility("default"), noinline))
int xsys_sigprocmask(int how, const uint32_t *mask, uint32_t *omask) {
	return lsys3e(48, (uint32_t)how, (uint32_t)mask, (uint32_t)omask);
}

__attribute__((used, visibility("default"), noinline))
int xsys_posix_spawn_simple(int *out_pid, const char *path, char **argv, char **envp) {
	return lsys5_errno(244, (uint32_t)out_pid, (uint32_t)path, 0u, (uint32_t)argv, (uint32_t)envp);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sysctl_ncpu(void) {
	int mib[2] = { 6, 3 }, ncpu = 0;
	uint32_t len = 4u;
	lsys6(202, (uint32_t)mib, 2u, (uint32_t)&ncpu, (uint32_t)&len, 0u, 0u);
	return ncpu;
}

__attribute__((used, visibility("default"), noinline))
int xsys_open(const char *path, uint32_t flags, uint32_t mode) {
	return lsys3e(5, (uint32_t)path, flags, mode);
}

__attribute__((used, visibility("default"), noinline))
int xsys_read(int fd, void *buf, uint32_t len) {
	return lsys3e(3, (uint32_t)fd, (uint32_t)buf, len);
}

__attribute__((used, visibility("default"), noinline))
int xsys_write(int fd, const void *buf, uint32_t len) {
	return lsys3e(4, (uint32_t)fd, (uint32_t)buf, len);
}

__attribute__((used, visibility("default"), noinline))
int xsys_close(int fd) {
	return lsys1(6, (uint32_t)fd);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_urandom32(void) {
	int fd = xsys_open("/dev/urandom", 0u, 0u);
	if (fd < 0) return 0u;
	uint32_t val = 0u;
	(void)xsys_read(fd, &val, 4u);
	xsys_close(fd);
	return val;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_step_order(uint32_t expected_prev) {
	if (g_ctor_seq != expected_prev) return 0xbad00000u | g_ctor_seq;
	g_ctor_seq = expected_prev + 1u;
	return g_ctor_seq;
}

__attribute__((constructor))
static void libsys_init_ctor(void) {
	if (xsys_getpid() > 1 && xsys_sysctl_ncpu() == 4) {
		g_ctor_seq = 1u;
	} else {
		g_ctor_seq = 0xe0u;
	}
}

__attribute__((used, visibility("default"), noinline))
int xsys_report_bootstrap(uint32_t magic, uint32_t main_va, uint32_t fb_hash, uint32_t seq) {
	uint32_t bs = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return -1;
	uint32_t tk = (uint32_t)lsys0(-28);
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t words[4];
	} msg;
	#pragma pack(pop)
	for (uint32_t i = 0u; i < sizeof(msg); i++) ((uint8_t *)&msg)[i] = 0u;
	msg.bits = 19u;
	msg.size = sizeof(msg);
	msg.remote = bs;
	msg.id = 0x4311;
	msg.words[0] = magic;
	msg.words[1] = main_va;
	msg.words[2] = fb_hash;
	msg.words[3] = seq;
	int rc = lmach_msg7(&msg, 1u, sizeof(msg), 0u, 0u, 0u, 0u);
	lsys2(-18, tk, bs);
	return rc;
}


static inline int32_t lsys0e(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\tbcc 1f\n\trsb r0, r0, #0\n\t1:" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return r0;
}

static inline int32_t lsys1e(int32_t num, uint32_t a) {
	register uint32_t r0 __asm__("r0") = a;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\tbcc 1f\n\trsb r0, r0, #0\n\t1:" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys2e(int32_t num, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\tbcc 1f\n\trsb r0, r0, #0\n\t1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys4e(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\tbcc 1f\n\trsb r0, r0, #0\n\t1:" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys5e(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register uint32_t r4 __asm__("r4") = e;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\tbcc 1f\n\trsb r0, r0, #0\n\t1:" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys6e(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register uint32_t r4 __asm__("r4") = e;
	register uint32_t r5 __asm__("r5") = f;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\tbcc 1f\n\trsb r0, r0, #0\n\t1:" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline void latomic_inc(volatile uint32_t *p) {
	uint32_t tmp, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"add %0, %0, #1\n\t"
		"strex %1, %0, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(tmp), "=&r"(st)
		: "r"(p)
		: "memory", "cc"
	);
}

static inline void lspin_lock(volatile uint32_t *lk) {
	uint32_t tmp, one = 1u;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%1]\n\t"
		"cmp %0, #0\n\t"
		"bne 1b\n\t"
		"strex %0, %2, [%1]\n\t"
		"cmp %0, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(tmp)
		: "r"(lk), "r"(one)
		: "memory", "cc"
	);
}

static inline void lspin_unlock(volatile uint32_t *lk) {
	__asm__ volatile("dmb ish" ::: "memory");
	*lk = 0u;
	__asm__ volatile("dmb ish" ::: "memory");
}

__attribute__((used, visibility("default"), noinline))
int xsys_dlclose(uint32_t handle) {
	return g_dyld_ops[6] ? (int)lcall1(g_dyld_ops[6], handle) : -1;
}

__attribute__((used, visibility("default"), noinline))
int xsys_fileport_makeport(int fd, uint32_t *out_port) {
	return lsys2e(430, (uint32_t)fd, (uint32_t)out_port);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fileport_makefd(uint32_t port) {
	return lsys1e(431, port);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_open(const char *path, const uint64_t *guard, uint32_t gflags, int flags, int mode) {
	return lsys5e(441, (uint32_t)path, (uint32_t)guard, gflags, (uint32_t)flags, (uint32_t)mode);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_write(int fd, const uint64_t *guard, const void *buf, uint32_t nbyte) {
	return lsys4e(485, (uint32_t)fd, (uint32_t)guard, (uint32_t)buf, nbyte);
}

__attribute__((used, visibility("default"), noinline))
int xsys_change_fdguard(int fd, const uint64_t *guard, uint32_t gflags, const uint64_t *nguard, uint32_t ngflags, int *fdflagsp) {
	return lsys6e(444, (uint32_t)fd, (uint32_t)guard, gflags, (uint32_t)nguard, ngflags, (uint32_t)fdflagsp);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_close(int fd, const uint64_t *guard) {
	return lsys2e(442, (uint32_t)fd, (uint32_t)guard);
}

/* #434 Native Grand Central Dispatch (libdispatch) Kernel Workqueue Runtime */
struct xwq_item {
	uint32_t fn;
	uint32_t ctx;
};

static volatile uint32_t g_wq_lock = 0u;
static struct xwq_item g_wq_ring[16];
static volatile uint32_t g_wq_head = 0u;
static volatile uint32_t g_wq_tail = 0u;
static volatile uint32_t g_wq_upcalls = 0u;
static volatile uint32_t g_wq_reuses = 0u;
static volatile uint32_t g_wq_done = 0u;
static volatile uint32_t g_wq_last_kport = 0u;

static volatile uint32_t g_wl_cb_fn = 0u;
static volatile uint32_t g_wl_ev_cnt = 0u;

static __attribute__((noinline)) uint32_t lcall2_wl(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

__attribute__((used, visibility("default"), noinline))
void xsys_workloop_set_handler(uint32_t cb_fn) {
	g_wl_cb_fn = cb_fn;
	__asm__ volatile("dmb ish" ::: "memory");
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_workloop_event_count(void) {
	return g_wl_ev_cnt;
}

void xsys_wqthread_run(uint32_t kport, uint32_t events_va, uint32_t nevents, uint32_t upcall_flags) __asm__("_xsys_wqthread_run");
__attribute__((used, noinline))
void xsys_wqthread_run(uint32_t kport, uint32_t events_va, uint32_t nevents, uint32_t upcall_flags) {
	latomic_inc(&g_wq_upcalls);
	if ((upcall_flags & 0x20000u) != 0u) {
		latomic_inc(&g_wq_reuses);
	}
	if (kport != 0u) {
		g_wq_last_kport = kport;
	}
	if ((upcall_flags & 0x00080000u /* WQ_FLAG_THREAD_KEVENT */) != 0u &&
	    events_va >= 0x4000u && nevents > 0u && nevents <= 16u) {
		uint32_t cb = g_wl_cb_fn;
		for (uint32_t i = 0u; i < nevents; i++) {
			uint32_t evp = events_va + (i * 72u);
			if (cb != 0u) {
				(void)lcall2_wl(cb, evp, upcall_flags);
			}
			latomic_inc(&g_wl_ev_cnt);
		}
	}
	for (;;) {
		uint32_t fn = 0u, ctx = 0u;
		lspin_lock(&g_wq_lock);
		if (g_wq_head != g_wq_tail) {
			uint32_t idx = g_wq_head & 15u;
			fn = g_wq_ring[idx].fn;
			ctx = g_wq_ring[idx].ctx;
			g_wq_head = g_wq_head + 1u;
		}
		lspin_unlock(&g_wq_lock);
		if (fn == 0u) break;
		(void)lcall1(fn, ctx);
		latomic_inc(&g_wq_done);
	}
}

void xsys_wqthread_trampoline(void) __asm__("_xsys_wqthread_trampoline");
__attribute__((naked, used))
void xsys_wqthread_trampoline(void) {
	__asm__ volatile(
		"bic sp, sp, #7\n\t"
		"tst r4, #8\n\t"
		"bne 2f\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"mov r3, r5\n\t"
		"bl _xsys_wqthread_run\n\t"
		"mov r0, #4\n\t"
		"mov r1, #0\n\t"
		"mov r2, #0\n\t"
		"mov r3, #0\n\t"
		"movw r12, #368\n\t"
		"svc #0x80\n\t"
		"2:\n\t"
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"mov r2, #0\n\t"
		"mov r3, #0\n\t"
		"movw r12, #361\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_dispatch_wq_init(void) {
	int rc = lsys7e(366, 0u, (uint32_t)&xsys_wqthread_trampoline, 64u, 0u, 0u, 0u, 0u);
	if (rc < 0) return rc;
	return lsys0e(367);
}

__attribute__((used, visibility("default"), noinline))
int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit) {
	lspin_lock(&g_wq_lock);
	uint32_t nxt = g_wq_tail + 1u;
	if ((nxt - g_wq_head) > 16u) {
		lspin_unlock(&g_wq_lock);
		return -1;
	}
	uint32_t idx = g_wq_tail & 15u;
	g_wq_ring[idx].fn = fn;
	g_wq_ring[idx].ctx = ctx;
	g_wq_tail = nxt;
	lspin_unlock(&g_wq_lock);
	uint32_t prio = overcommit ? 0x800010ffu : 0x000008ffu;
	return lsys4e(368, 0x20u /* WQOPS_QUEUE_REQTHREADS */, 0u, 1u, prio);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_wq_done_count(void) {
	__asm__ volatile("dmb ish" ::: "memory");
	return g_wq_done;
}

__attribute__((used, visibility("default"), noinline))
void xsys_wq_stats(uint32_t *out_upcalls, uint32_t *out_reuses, uint32_t *out_kport) {
	__asm__ volatile("dmb ish" ::: "memory");
	if (out_upcalls) *out_upcalls = g_wq_upcalls;
	if (out_reuses) *out_reuses = g_wq_reuses;
	if (out_kport) *out_kport = g_wq_last_kport;
}

__attribute__((used, visibility("default"), noinline))
void xsys_swtch_pri(void) {
	(void)lsys1(-59, 0u);
}

/* #435: os_unfair_lock (UL_UNFAIR_LOCK=2 Turnstile), kevent64 (369), Mach Vouchers (-70/-72), Portsets & Shared Memory */

static inline int32_t lsys3_trap(int32_t num, uint32_t a, uint32_t b, uint32_t c) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t lsys4_trap(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_thread_self(void) { return (uint32_t)lsys0(-27); }

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_host_self(void) { return (uint32_t)lsys0(-29); }

__attribute__((used, visibility("default"), noinline))
int xsys_getentropy(void *buf, uint32_t len) { return lsys2e(500, (uint32_t)buf, len); }

__attribute__((used, visibility("default"), noinline))
int xsys_kqueue(void) { return lsys0e(362); }

__attribute__((used, visibility("default"), noinline))
int xsys_kevent64(int kq, const void *chg, int nchg, void *ev, int nev, uint32_t flags, const void *timeout) {
	return lsys7e(369, (uint32_t)kq, (uint32_t)chg, (uint32_t)nchg, (uint32_t)ev, (uint32_t)nev, flags, (uint32_t)timeout);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_alloc_pset(uint32_t task, uint32_t *out_pset) {
	return lsys3_trap(-16, task, 3u, (uint32_t)out_pset);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_move_member(uint32_t task, uint32_t member, uint32_t after) {
	return lsys3_trap(-20, task, member, after);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shm_open(const char *name, uint32_t flags, uint32_t mode) {
	return lsys3e(266, (uint32_t)name, flags, mode);
}

uint32_t xsys_mmap_shared_rw(int fd, uint32_t len) __asm__("_xsys_mmap_shared_rw");
__attribute__((naked, used, visibility("default")))
uint32_t xsys_mmap_shared_rw(int fd, uint32_t len) {
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"sub sp, sp, #16\n\t"
		"mov r4, r0\n\t"
		"mov r0, #0\n\t"
		"mov r2, #3\n\t"
		"mov r3, #1\n\t"
		"mov r5, #0\n\t"
		"mov r6, #0\n\t"
		"str r5, [sp, #0]\n\t"
		"str r5, [sp, #4]\n\t"
		"movw r12, #197\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #16\n\t"
		"pop {r4, r5, r6, pc}\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_munmap(uint32_t va, uint32_t len) { return lsys2e(73, va, len); }

__attribute__((used, visibility("default"), noinline))
int xsys_voucher_create_userdata(uint32_t host, const void *data, uint32_t len, uint32_t *out_vport) {
	if (len == 0u || len > 48u || !data || !out_vport) return -1;
	uint32_t rbuf[16];
	for (int i = 0; i < 16; i++) rbuf[i] = 0u;
	rbuf[0] = 7u;   /* MACH_VOUCHER_ATTR_KEY_USER_DATA */
	rbuf[1] = 211u; /* MACH_VOUCHER_ATTR_USER_DATA_STORE */
	rbuf[2] = 0u;
	rbuf[3] = len;
	uint8_t *dst = (uint8_t *)&rbuf[4];
	const uint8_t *src = (const uint8_t *)data;
	for (uint32_t i = 0u; i < len; i++) dst[i] = src[i];
	*out_vport = 0u;
	return lsys4_trap(-70, host, (uint32_t)rbuf, 16u + len, (uint32_t)out_vport);
}

__attribute__((used, visibility("default"), noinline))
int xsys_voucher_extract_userdata(uint32_t vport, void *out_data, uint32_t *inout_len) {
	if (!out_data || !inout_len || *inout_len == 0u) return -1;
	uint32_t rbuf[20];
	for (int i = 0; i < 20; i++) rbuf[i] = 0u;
	uint32_t rsz = sizeof(rbuf);
	int rc = lsys4_trap(-72, vport, 7u, (uint32_t)rbuf, (uint32_t)&rsz);
	if (rc != 0 || rsz < 16u || rbuf[0] != 7u || rbuf[1] != 211u) return -2;
	uint32_t csz = rbuf[3];
	uint32_t cp = (csz < *inout_len) ? csz : *inout_len;
	const uint8_t *src = (const uint8_t *)&rbuf[4];
	uint8_t *dst = (uint8_t *)out_data;
	for (uint32_t i = 0u; i < cp; i++) dst[i] = src[i];
	*inout_len = csz;
	return 0;
}

static inline uint32_t lcas_u32(volatile uint32_t *ptr, uint32_t oldv, uint32_t newv) {
	uint32_t cur, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"cmp %0, %3\n\t"
		"bne 2f\n\t"
		"strex %1, %4, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"mov %1, #1\n\t"
		"b 3f\n\t"
		"2:\n\t"
		"clrex\n\t"
		"mov %1, #0\n\t"
		"3:\n\t"
		: "=&r"(cur), "=&r"(st)
		: "r"(ptr), "r"(oldv), "r"(newv)
		: "memory", "cc"
	);
	return st;
}

static inline uint32_t lxchg_u32(volatile uint32_t *ptr, uint32_t newv) {
	uint32_t oldv, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"strex %1, %3, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		: "=&r"(oldv), "=&r"(st)
		: "r"(ptr), "r"(newv)
		: "memory", "cc"
	);
	return oldv;
}

__attribute__((used, visibility("default"), noinline))
void xsys_unfair_lock_lock(volatile uint32_t *lock, uint32_t owner_port, volatile uint32_t *wait_stat) {
	uint32_t own = owner_port | 3u; /* Mach port names carry low 2 bits 0x3 (bit 0 = 1 => no waiters) */
	for (;;) {
		if (lcas_u32(lock, 0u, own)) {
			__asm__ volatile("dmb ish" ::: "memory");
			return;
		}
		uint32_t cur = *lock;
		if (cur == 0u) continue;
		uint32_t wval = cur & ~1u; /* Clear bit 0 => waiters present; kernel ipc_entry_name_mask restores | 3u! */
		if (cur != wval && !lcas_u32(lock, cur, wval)) continue;
		if (wait_stat) latomic_inc(wait_stat);
		(void)lsys5_trap(515, 0x01000002u /* UL_UNFAIR_LOCK | ULF_NO_ERRNO */, (uint32_t)lock, wval, 0u, 50000u);
	}
}

__attribute__((used, visibility("default"), noinline))
void xsys_unfair_lock_unlock(volatile uint32_t *lock, volatile uint32_t *wake_stat) {
	__asm__ volatile("dmb ish" ::: "memory");
	uint32_t old = lxchg_u32(lock, 0u);
	if (old != 0u && (old & 1u) == 0u) {
		if (wake_stat) latomic_inc(wake_stat);
		(void)lsys4_trap(516, 0x01000002u /* UL_UNFAIR_LOCK | ULF_NO_ERRNO */, (uint32_t)lock, 0u, 0u);
	}
}


/* #436: Native XNU kdebug/os_signpost (180 + sysctl 1.24), work_interval_ctl (499), Timebase Traps (-89/-90) & CoreFoundation bplist00 */

__attribute__((used, visibility("default"), noinline))
uint64_t xsys_mach_absolute_time(void) {
	uint32_t lo = 0u, hi1 = 0u, hi2 = 0u, dummy = 0u;
	__asm__ volatile(
		"isb\n\t"
		"1:\n\t"
		"mrrc p15, 0, %3, %1, c14\n\t"
		"mrrc p15, 0, %0, %3, c14\n\t"
		"mrrc p15, 0, %3, %2, c14\n\t"
		"cmp %1, %2\n\t"
		"bne 1b\n\t"
		: "=&r"(lo), "=&r"(hi1), "=&r"(hi2), "=&r"(dummy)
		:
		: "memory", "cc"
	);
	return ((uint64_t)hi1 << 32) | (uint64_t)lo;
}

__attribute__((used, visibility("default"), noinline))
int xsys_mach_timebase_info(uint32_t *out_numer, uint32_t *out_denom) {
	uint32_t info[2];
	info[0] = 0u;
	info[1] = 0u;
	int rc = lsys1(-89, (uint32_t)info);
	if (rc != 0 || info[0] == 0u || info[1] == 0u) return -1;
	if (out_numer) *out_numer = info[0];
	if (out_denom) *out_denom = info[1];
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_mach_wait_until(uint64_t deadline) {
	return lsys2(-90, (uint32_t)deadline, (uint32_t)(deadline >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_work_interval_ctl(uint32_t op, uint64_t wi_id, void *arg, uint32_t len) {
	return lsys5e(499, op, (uint32_t)wi_id, (uint32_t)(wi_id >> 32), (uint32_t)arg, len);
}

__attribute__((used, visibility("default"), noinline))
int xsys_kdebug_trace(uint32_t code, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
	return lsys5e(180, code, a1, a2, a3, a4);
}

__attribute__((used, visibility("default"), noinline))
int xsys_kdebug_ctl(int op, int val, int has_val, void *oldp, uint32_t *inout_len) {
	int mib[4];
	mib[0] = 1;  /* CTL_KERN */
	mib[1] = 24; /* KERN_KDEBUG */
	mib[2] = op;
	mib[3] = val;
	return lsys6e(202, (uint32_t)mib, has_val ? 4u : 3u, (uint32_t)oldp, (uint32_t)inout_len, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz) {
	return lsys4_trap(-10, task, (uint32_t)out_va, sz, 1u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz) {
	return lsys3_trap(-12, task, va, sz);
}

struct xcf_kv436 {
	const char *key;
	uint32_t    vtype; /* 1=CFNumber(u64), 2=CFString(ASCII), 3=CFData */
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

static uint32_t l_strlen(const char *s) {
	uint32_t n = 0u;
	if (!s) return 0u;
	while (s[n]) n++;
	return n;
}

static void l_put_be64(uint8_t *p, uint64_t v) {
	p[0] = (uint8_t)(v >> 56);
	p[1] = (uint8_t)(v >> 48);
	p[2] = (uint8_t)(v >> 40);
	p[3] = (uint8_t)(v >> 32);
	p[4] = (uint8_t)(v >> 24);
	p[5] = (uint8_t)(v >> 16);
	p[6] = (uint8_t)(v >> 8);
	p[7] = (uint8_t)v;
}

static uint64_t l_get_be64(const uint8_t *p) {
	return ((uint64_t)p[0] << 56) | ((uint64_t)p[1] << 48) |
	       ((uint64_t)p[2] << 40) | ((uint64_t)p[3] << 32) |
	       ((uint64_t)p[4] << 24) | ((uint64_t)p[5] << 16) |
	       ((uint64_t)p[6] << 8)  | (uint64_t)p[7];
}

static uint32_t l_emit_sized(uint8_t *out, uint32_t pos, uint32_t cap, uint8_t hi_nibble, const uint8_t *src, uint32_t len) {
	if (len < 15u) {
		if (pos + 1u + len > cap) return 0u;
		out[pos++] = (uint8_t)(hi_nibble | (uint8_t)len);
	} else {
		if (len > 255u || pos + 3u + len > cap) return 0u;
		out[pos++] = (uint8_t)(hi_nibble | 0x0fu);
		out[pos++] = 0x10u; /* 1-byte unsigned length integer */
		out[pos++] = (uint8_t)len;
	}
	for (uint32_t i = 0u; i < len; i++) out[pos++] = src[i];
	return pos;
}

__attribute__((used, visibility("default"), noinline))
int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count) {
	if (!dst || !items_raw || count == 0u || count > 14u || cap < 96u) return -1;
	const struct xcf_kv436 *items = (const struct xcf_kv436 *)items_raw;
	uint8_t *out = (uint8_t *)dst;
	uint16_t offs[32];
	uint32_t nobj = 1u + 2u * count;

	const char hdr[8] = { 'b', 'p', 'l', 'i', 's', 't', '0', '0' };
	for (uint32_t i = 0u; i < 8u; i++) out[i] = (uint8_t)hdr[i];
	uint32_t pos = 8u;

	/* Object 0: top-level CFDictionary (0xD0 | count) + key refs + val refs */
	offs[0] = (uint16_t)pos;
	if (pos + 1u + 2u * count > cap) return -2;
	out[pos++] = (uint8_t)(0xd0u | count);
	for (uint32_t i = 0u; i < count; i++) out[pos++] = (uint8_t)(1u + i);
	for (uint32_t i = 0u; i < count; i++) out[pos++] = (uint8_t)(1u + count + i);

	/* Objects 1..count: ASCII CFString keys */
	for (uint32_t i = 0u; i < count; i++) {
		offs[1u + i] = (uint16_t)pos;
		uint32_t klen = l_strlen(items[i].key);
		pos = l_emit_sized(out, pos, cap, 0x50u, (const uint8_t *)items[i].key, klen);
		if (pos == 0u) return -3;
	}

	/* Objects count+1..2*count: typed CF values */
	for (uint32_t i = 0u; i < count; i++) {
		offs[1u + count + i] = (uint16_t)pos;
		if (items[i].vtype == 1u) {
			if (pos + 9u > cap) return -4;
			out[pos++] = 0x13u; /* CFNumber 8-byte big-endian int */
			l_put_be64(&out[pos], items[i].u64_val);
			pos += 8u;
		} else if (items[i].vtype == 2u) {
			uint32_t slen = items[i].ptr_len ? items[i].ptr_len : l_strlen((const char *)items[i].ptr_val);
			pos = l_emit_sized(out, pos, cap, 0x50u, (const uint8_t *)items[i].ptr_val, slen);
			if (pos == 0u) return -5;
		} else if (items[i].vtype == 3u) {
			pos = l_emit_sized(out, pos, cap, 0x40u, (const uint8_t *)items[i].ptr_val, items[i].ptr_len);
			if (pos == 0u) return -6;
		} else {
			return -7;
		}
	}

	/* Offset table (2-byte big-endian offsets) + 32-byte bplist00 trailer */
	uint32_t off_tbl = pos;
	if (pos + nobj * 2u + 32u > cap) return -8;
	for (uint32_t i = 0u; i < nobj; i++) {
		out[pos++] = (uint8_t)(offs[i] >> 8);
		out[pos++] = (uint8_t)offs[i];
	}
	for (uint32_t i = 0u; i < 6u; i++) out[pos++] = 0u;
	out[pos++] = 2u; /* offset_int_size */
	out[pos++] = 1u; /* object_ref_size */
	l_put_be64(&out[pos], (uint64_t)nobj); pos += 8u;
	l_put_be64(&out[pos], 0ull);           pos += 8u;
	l_put_be64(&out[pos], (uint64_t)off_tbl); pos += 8u;
	return (int)pos;
}

static int l_parse_sized(const uint8_t *b, uint32_t blen, uint32_t off, uint8_t want_hi, const uint8_t **out_p, uint32_t *out_n) {
	if (off >= blen) return -1;
	uint8_t m = b[off];
	if ((m & 0xf0u) != want_hi) return -1;
	uint32_t n = (uint32_t)(m & 0x0fu);
	uint32_t hdr = 1u;
	if (n == 0x0fu) {
		if (off + 3u > blen || b[off + 1u] != 0x10u) return -1;
		n = (uint32_t)b[off + 2u];
		hdr = 3u;
	}
	if (off + hdr + n > blen) return -1;
	*out_p = &b[off + hdr];
	*out_n = n;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len) {
	if (!blob || !want_key || blob_len < 42u) return -1;
	const uint8_t *b = (const uint8_t *)blob;
	const char hdr[8] = { 'b', 'p', 'l', 'i', 's', 't', '0', '0' };
	for (uint32_t i = 0u; i < 8u; i++) {
		if (b[i] != (uint8_t)hdr[i]) return -2;
	}
	const uint8_t *tr = &b[blob_len - 32u];
	uint32_t oisz = tr[6];
	uint32_t orsz = tr[7];
	uint64_t nobj64 = l_get_be64(&tr[8]);
	uint64_t top64  = l_get_be64(&tr[16]);
	uint64_t otbl64 = l_get_be64(&tr[24]);
	if (oisz != 2u || orsz != 1u || nobj64 == 0ull || nobj64 > 64ull || top64 >= nobj64) return -3;
	uint32_t nobj = (uint32_t)nobj64;
	uint32_t otbl = (uint32_t)otbl64;
	if (otbl < 8u || otbl + nobj * 2u != blob_len - 32u) return -4;

	uint32_t top_idx = (uint32_t)top64;
	uint32_t top_off = ((uint32_t)b[otbl + top_idx * 2u] << 8) | (uint32_t)b[otbl + top_idx * 2u + 1u];
	if (top_off < 8u || top_off >= otbl) return -5;
	uint8_t dm = b[top_off];
	if ((dm & 0xf0u) != 0xd0u) return -6;
	uint32_t dcnt = (uint32_t)(dm & 0x0fu);
	if (dcnt == 0x0fu || top_off + 1u + 2u * dcnt > otbl) return -7;

	uint32_t wlen = l_strlen(want_key);
	for (uint32_t i = 0u; i < dcnt; i++) {
		uint32_t kref = b[top_off + 1u + i];
		uint32_t vref = b[top_off + 1u + dcnt + i];
		if (kref >= nobj || vref >= nobj) return -8;
		uint32_t koff = ((uint32_t)b[otbl + kref * 2u] << 8) | (uint32_t)b[otbl + kref * 2u + 1u];
		const uint8_t *kp = 0;
		uint32_t kn = 0u;
		if (l_parse_sized(b, otbl, koff, 0x50u, &kp, &kn) != 0) return -9;
		if (kn != wlen) continue;
		int match = 1;
		for (uint32_t j = 0u; j < kn; j++) {
			if (kp[j] != (uint8_t)want_key[j]) { match = 0; break; }
		}
		if (!match) continue;

		uint32_t voff = ((uint32_t)b[otbl + vref * 2u] << 8) | (uint32_t)b[otbl + vref * 2u + 1u];
		if (voff < 8u || voff >= otbl) return -10;
		uint8_t vm = b[voff];
		if (vm == 0x13u) {
			if (voff + 9u > otbl) return -11;
			if (out_vtype) *out_vtype = 1u;
			if (out_u64) *out_u64 = l_get_be64(&b[voff + 1u]);
			return 0;
		} else if ((vm & 0xf0u) == 0x50u) {
			const uint8_t *sp = 0;
			uint32_t sn = 0u;
			if (l_parse_sized(b, otbl, voff, 0x50u, &sp, &sn) != 0) return -12;
			if (out_vtype) *out_vtype = 2u;
			if (out_ptr) *out_ptr = sp;
			if (out_len) *out_len = sn;
			return 0;
		} else if ((vm & 0xf0u) == 0x40u) {
			const uint8_t *dp = 0;
			uint32_t dn = 0u;
			if (l_parse_sized(b, otbl, voff, 0x40u, &dp, &dn) != 0) return -13;
			if (out_vtype) *out_vtype = 3u;
			if (out_ptr) *out_ptr = dp;
			if (out_len) *out_len = dn;
			return 0;
		}
		return -14;
	}
	return -15;
}


/* #437: CoreFoundation CFRunLoop mk_timer (-91..-95), Process Coalitions (458/459), Kernel Ledger (373) & Thread QoS (478) */

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_mk_timer_create(void) {
	return (uint32_t)lsys0(-91);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mk_timer_destroy(uint32_t name) {
	return lsys1(-92, name);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mk_timer_arm(uint32_t name, uint64_t expire) {
	return lsys3_trap(-93, name, (uint32_t)expire, (uint32_t)(expire >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_mk_timer_cancel(uint32_t name, uint64_t *out_armed) {
	return lsys2(-94, name, (uint32_t)out_armed);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mk_timer_arm_leeway(uint32_t name, uint64_t flags, uint64_t expire, uint64_t leeway) {
	register uint32_t r0 __asm__("r0") = name;
	register uint32_t r1 __asm__("r1") = (uint32_t)flags;
	register uint32_t r2 __asm__("r2") = (uint32_t)(flags >> 32);
	register uint32_t r3 __asm__("r3") = (uint32_t)expire;
	register uint32_t r4 __asm__("r4") = (uint32_t)(expire >> 32);
	register uint32_t r5 __asm__("r5") = (uint32_t)leeway;
	register uint32_t r6 __asm__("r6") = (uint32_t)(leeway >> 32);
	register int32_t r12 __asm__("r12") = -95;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12) :: "memory", "cc");
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_coalition_ctl(uint32_t op, uint64_t *cid, uint32_t flags) {
	return lsys3e(458, op, (uint32_t)cid, flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_coalition_info(uint32_t flavor, const uint64_t *cid, void *buf, uint32_t *inout_sz) {
	return lsys4e(459, flavor, (uint32_t)cid, (uint32_t)buf, (uint32_t)inout_sz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ledger(int cmd, uint32_t a1, uint32_t a2, uint32_t a3) {
	return lsys4e(373, (uint32_t)cmd, a1, a2, a3);
}

__attribute__((used, visibility("default"), noinline))
int xsys_bsdthread_ctl(uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3) {
	return lsys4e(478, cmd, a1, a2, a3);
}

/* === Milestone #438: mach_eventlink (MIG 716200..716203 + SYS 496..498) & Jetsam memorystatus (440/453/534) === */
static inline int32_t lsys3_u64(int32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint64_t *out_rv) {
	register uint32_t r0 __asm__("r0") = w0;
	register uint32_t r1 __asm__("r1") = w1;
	register uint32_t r2 __asm__("r2") = w2;
	register int32_t r12 __asm__("r12") = num;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov %0, r0\n\t"
		"1:\n\t"
		: "+r"(err), "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12)
		:
		: "r3", "memory", "cc"
	);
	if (err != 0u) return -(int32_t)err;
	if (out_rv) *out_rv = ((uint64_t)r0) | (((uint64_t)r1) << 32);
	return 0;
}

static inline int32_t lsys7_u64(int32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint64_t *out_rv) {
	register uint32_t r0 __asm__("r0") = w0;
	register uint32_t r1 __asm__("r1") = w1;
	register uint32_t r2 __asm__("r2") = w2;
	register uint32_t r3 __asm__("r3") = w3;
	register uint32_t r4 __asm__("r4") = w4;
	register uint32_t r5 __asm__("r5") = w5;
	register uint32_t r6 __asm__("r6") = w6;
	register int32_t r12 __asm__("r12") = num;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov %0, r0\n\t"
		"1:\n\t"
		: "+r"(err), "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	if (err != 0u) return -(int32_t)err;
	if (out_rv) *out_rv = ((uint64_t)r0) | (((uint64_t)r1) << 32);
	return 0;
}

int lsys9_u64(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint64_t *out_u64) __asm__("_lsys9_u64");
__attribute__((naked, used, noinline))
int lsys9_u64(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint64_t *out_u64) {
	__asm__ volatile(
		"push {r4, r5, r6}\n\t"
		"mov r12, r0\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"ldr r3, [sp, #12]\n\t"
		"ldr r4, [sp, #16]\n\t"
		"ldr r5, [sp, #20]\n\t"
		"ldr r6, [sp, #24]\n\t"
		"svc #0x80\n\t"
		"ldr r2, [sp, #36]\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
		"1:\n\t"
		"cmp r2, #0\n\t"
		"beq 2f\n\t"
		"str r0, [r2, #0]\n\t"
		"str r1, [r2, #4]\n\t"
		"2:\n\t"
		"mov r0, #0\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_create(uint32_t option, uint32_t *out_p0, uint32_t *out_p1) {
	uint32_t tk = (uint32_t)lsys0(-28);
	uint32_t rp = (uint32_t)lsys0(-26);
	if (tk == 0u || rp == 0u) return -1;
	#pragma pack(push, 4)
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t ndr[8]; uint32_t opt; } q;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t p0_name, p0_pad1; uint16_t p0_pad2; uint8_t p0_disp, p0_type;
		uint32_t p1_name, p1_pad1; uint16_t p1_pad2; uint8_t p1_disp, p1_type;
		uint8_t tr[16];
	} p;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(p) rp_msg; } u;
	for (uint32_t i = 0u; i < sizeof(u); i++) ((uint8_t *)&u)[i] = 0u;
	u.rq.bits = 19u | (21u << 8);
	u.rq.size = 36u;
	u.rq.remote = tk;
	u.rq.local = rp;
	u.rq.id = 716200;
	u.rq.ndr[4] = 1u;
	u.rq.opt = option;
	int rc = lmach_msg7(&u, 0x113u, 36u, sizeof(p), rp, 500u, 0u);
	lsys2(-18, tk, rp);
	if (rc != 0 || u.rp_msg.id != 716300 || (u.rp_msg.bits & 0x80000000u) == 0u || u.rp_msg.desc_cnt != 2u) return -2;
	*out_p0 = u.rp_msg.p0_name;
	*out_p1 = u.rp_msg.p1_name;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_associate(uint32_t el_port, uint32_t th_port, uint32_t option) {
	uint32_t tk = (uint32_t)lsys0(-28);
	uint32_t rp = (uint32_t)lsys0(-26);
	if (tk == 0u || rp == 0u) return -1;
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t th_name, th_pad1; uint16_t th_pad2; uint8_t th_disp, th_type;
		uint8_t ndr[8];
		uint32_t ca_wait; uint64_t cm_wait;
		uint32_t ca_sig;  uint64_t cm_sig;
		uint32_t opt;
	} q;
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t ndr[8]; int32_t ret; uint8_t tr[16]; } p;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(p) rp_msg; } u;
	for (uint32_t i = 0u; i < sizeof(u); i++) ((uint8_t *)&u)[i] = 0u;
	u.rq.bits = 0x80000000u | 19u | (21u << 8);
	u.rq.size = 76u;
	u.rq.remote = el_port;
	u.rq.local = rp;
	u.rq.id = 716202;
	u.rq.desc_cnt = 1u;
	u.rq.th_name = th_port;
	u.rq.th_disp = 19u;
	u.rq.th_type = 0u;
	u.rq.ndr[4] = 1u;
	u.rq.opt = option;
	int rc = lmach_msg7(&u, 0x113u, 76u, sizeof(p), rp, 500u, 0u);
	lsys2(-18, tk, rp);
	if (rc != 0 || u.rp_msg.id != 716302 || u.rp_msg.ret != 0) return -2;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_disassociate(uint32_t el_port, uint32_t option) {
	uint32_t tk = (uint32_t)lsys0(-28);
	uint32_t rp = (uint32_t)lsys0(-26);
	if (tk == 0u || rp == 0u) return -1;
	#pragma pack(push, 4)
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t ndr[8]; uint32_t opt; } q;
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t ndr[8]; int32_t ret; uint8_t tr[16]; } p;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(p) rp_msg; } u;
	for (uint32_t i = 0u; i < sizeof(u); i++) ((uint8_t *)&u)[i] = 0u;
	u.rq.bits = 19u | (21u << 8);
	u.rq.size = 36u;
	u.rq.remote = el_port;
	u.rq.local = rp;
	u.rq.id = 716203;
	u.rq.ndr[4] = 1u;
	u.rq.opt = option;
	int rc = lmach_msg7(&u, 0x113u, 36u, sizeof(p), rp, 500u, 0u);
	lsys2(-18, tk, rp);
	if (rc != 0 || u.rp_msg.id != 716303 || u.rp_msg.ret != 0) return -2;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_destroy(uint32_t el_port) {
	uint32_t tk = (uint32_t)lsys0(-28);
	uint32_t rp = (uint32_t)lsys0(-26);
	if (tk == 0u || rp == 0u) return -1;
	#pragma pack(push, 4)
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; } q;
	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t ndr[8]; int32_t ret; uint8_t tr[16]; } p;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(p) rp_msg; } u;
	for (uint32_t i = 0u; i < sizeof(u); i++) ((uint8_t *)&u)[i] = 0u;
	u.rq.bits = 19u | (21u << 8);
	u.rq.size = 24u;
	u.rq.remote = el_port;
	u.rq.local = rp;
	u.rq.id = 716201;
	int rc = lmach_msg7(&u, 0x113u, 24u, sizeof(p), rp, 500u, 0u);
	lsys2(-18, tk, rp);
	if (rc != 0 || u.rp_msg.id != 716301 || u.rp_msg.ret != 0) return -2;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_signal(uint32_t el_port, uint64_t sig_cnt, uint64_t *out_rv) {
	return lsys3_u64(496, el_port, (uint32_t)sig_cnt, (uint32_t)(sig_cnt >> 32), out_rv);
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_wait_until(uint32_t el_port, uint64_t wait_cnt, uint64_t deadline, uint32_t clock_id, uint32_t option, uint64_t *out_rv) {
	return lsys7_u64(497, el_port, (uint32_t)wait_cnt, (uint32_t)(wait_cnt >> 32), (uint32_t)deadline, (uint32_t)(deadline >> 32), clock_id, option, out_rv);
}

__attribute__((used, visibility("default"), noinline))
int xsys_eventlink_signal_wait_until(uint32_t el_port, uint64_t wait_cnt, uint64_t sig_cnt, uint64_t deadline, uint32_t clock_id, uint32_t option, uint64_t *out_rv) {
	return lsys9_u64(498u, el_port, (uint32_t)wait_cnt, (uint32_t)(wait_cnt >> 32), (uint32_t)sig_cnt, (uint32_t)(sig_cnt >> 32), (uint32_t)deadline, (uint32_t)(deadline >> 32), clock_id, option, out_rv);
}

__attribute__((used, visibility("default"), noinline))
int xsys_memorystatus_control(uint32_t cmd, int32_t pid, uint32_t flags, void *buf, uint32_t bufsz) {
	register uint32_t r0 __asm__("r0") = cmd;
	register uint32_t r1 __asm__("r1") = (uint32_t)pid;
	register uint32_t r2 __asm__("r2") = flags;
	register uint32_t r3 __asm__("r3") = (uint32_t)buf;
	register uint32_t r4 __asm__("r4") = bufsz;
	register int32_t r12 __asm__("r12") = 440;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_memorystatus_get_level(int32_t *out_lvl) {
	return lsys3e(453, (uint32_t)out_lvl, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
uint64_t xsys_os_proc_available_memory(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 534;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	return ((uint64_t)r0) | (((uint64_t)r1) << 32);
}

/* === Milestone #439: kqueue_workloop_ctl (530) + kevent_qos/id (374/375) + NECP (501/502) + AIO (314..320) & preadv/pwritev (540/541) === */
static inline int lsys5_ret(int32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4) {
	register uint32_t r0 __asm__("r0") = w0;
	register uint32_t r1 __asm__("r1") = w1;
	register uint32_t r2 __asm__("r2") = w2;
	register uint32_t r3 __asm__("r3") = w3;
	register uint32_t r4 __asm__("r4") = w4;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

static inline int lsys6_ret(int32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5) {
	register uint32_t r0 __asm__("r0") = w0;
	register uint32_t r1 __asm__("r1") = w1;
	register uint32_t r2 __asm__("r2") = w2;
	register uint32_t r3 __asm__("r3") = w3;
	register uint32_t r4 __asm__("r4") = w4;
	register uint32_t r5 __asm__("r5") = w5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_kqueue_workloop_ctl(uint32_t cmd, uint64_t options, void *addr, uint32_t sz) {
	return lsys5_ret(530, cmd, (uint32_t)options, (uint32_t)(options >> 32), (uint32_t)addr, sz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_kevent_id(uint64_t id, const void *changelist, int nchanges, void *eventlist, int nevents, void *data_out, uint32_t *data_avail, uint32_t flags) {
	uint64_t raw = 0ull;
	int err = lsys9_u64(375u, (uint32_t)id, (uint32_t)(id >> 32), (uint32_t)changelist, (uint32_t)nchanges, (uint32_t)eventlist, (uint32_t)nevents, (uint32_t)data_out, (uint32_t)data_avail, flags, &raw);
	return (err < 0) ? err : (int)(uint32_t)raw;
}

__attribute__((used, visibility("default"), noinline))
int xsys_kevent_qos(int kq, const void *changelist, int nchanges, void *eventlist, int nevents, void *data_out, uint32_t *data_avail, uint32_t flags) {
	uint64_t raw = 0ull;
	int err = lsys9_u64(374u, (uint32_t)kq, (uint32_t)changelist, (uint32_t)nchanges, (uint32_t)eventlist, (uint32_t)nevents, (uint32_t)data_out, (uint32_t)data_avail, flags, 0u, &raw);
	return (err < 0) ? err : (int)(uint32_t)raw;
}

__attribute__((used, visibility("default"), noinline))
int xsys_necp_open(int flags) {
	return lsys3e(501, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_necp_client_action(int necp_fd, uint32_t action, void *client_id, uint32_t client_id_len, void *buf, uint32_t bufsz) {
	return lsys6_ret(502, (uint32_t)necp_fd, action, (uint32_t)client_id, client_id_len, (uint32_t)buf, bufsz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_preadv(int fd, const void *iov, int iovcnt, uint64_t offset) {
	return lsys5_ret(540, (uint32_t)fd, (uint32_t)iov, (uint32_t)iovcnt, (uint32_t)offset, (uint32_t)(offset >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_pwritev(int fd, const void *iov, int iovcnt, uint64_t offset) {
	return lsys5_ret(541, (uint32_t)fd, (uint32_t)iov, (uint32_t)iovcnt, (uint32_t)offset, (uint32_t)(offset >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_aio_return(void *aiocbp) { return lsys3e(314, (uint32_t)aiocbp, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_aio_suspend(void *list, int nent, const void *ts) { return lsys3e(315, (uint32_t)list, (uint32_t)nent, (uint32_t)ts); }

__attribute__((used, visibility("default"), noinline))
int xsys_aio_error(void *aiocbp) { return lsys3e(317, (uint32_t)aiocbp, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_aio_read(void *aiocbp) { return lsys3e(318, (uint32_t)aiocbp, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_aio_write(void *aiocbp) { return lsys3e(319, (uint32_t)aiocbp, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_lio_listio(int mode, void *list, int nent, void *sigp) {
	return lsys5_ret(320, (uint32_t)mode, (uint32_t)list, (uint32_t)nent, (uint32_t)sigp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_file_open439(const char *path, uint32_t flags, uint32_t mode) {
	return lsys3e(5, (uint32_t)path, flags, mode);
}

__attribute__((used, visibility("default"), noinline))
int xsys_file_unlink439(const char *path) {
	return lsys3e(10, (uint32_t)path, 0u, 0u);
}

/* #440 NECP Session Firewall (522/523) + Mach-O Code Signing csops (169/170) + Guarded Kqueue (443) + UUID Policy (452) + SFI (456/457) + KAS Info (439) */
__attribute__((used, visibility("default"), noinline))
int xsys_necp_session_open(int flags) {
	return lsys3e(522, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_necp_session_action(int necp_fd, uint32_t action, const void *in_buf, uint32_t in_len, void *out_buf, uint32_t out_len) {
	return lsys6_ret(523, (uint32_t)necp_fd, action, (uint32_t)in_buf, in_len, (uint32_t)out_buf, out_len);
}

__attribute__((used, visibility("default"), noinline))
int xsys_csops(int32_t pid, uint32_t ops, void *uaddr, uint32_t usize) {
	return lsys7e(169, (uint32_t)pid, ops, (uint32_t)uaddr, usize, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_csops_audittoken(int32_t pid, uint32_t ops, void *uaddr, uint32_t usize, const void *atoken) {
	return lsys7e(170, (uint32_t)pid, ops, (uint32_t)uaddr, usize, (uint32_t)atoken, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_kqueue_np(const uint64_t *guard, uint32_t gflags) {
	return lsys3e(443, (uint32_t)guard, gflags, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_proc_uuid_policy(uint32_t op, const void *uuid, uint32_t uuidlen, uint32_t flags) {
	return lsys7e(452, op, (uint32_t)uuid, uuidlen, flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sfi_ctl(uint32_t op, uint32_t cls, uint64_t time_us, uint64_t *out_time) {
	return lsys7e(456, op, cls, (uint32_t)time_us, (uint32_t)(time_us >> 32), (uint32_t)out_time, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sfi_pidctl(uint32_t op, int32_t pid, uint32_t flags, uint32_t *out_flags) {
	return lsys7e(457, op, (uint32_t)pid, flags, (uint32_t)out_flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_kas_info(int32_t selector, void *val, uint32_t *sz) {
	return lsys3e(439, (uint32_t)selector, (uint32_t)val, (uint32_t)sz);
}

/* #441 MACF & Apple Seatbelt Sandbox (381/386/387/390) + Multi-User Persona (494) + Task Inspect Port (538) + SIP csrctl (483) */
static inline int32_t lsys3_trap441(int32_t num, uint32_t a, uint32_t b, uint32_t c) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_getuid441(void) { return (uint32_t)lsys0(24); }

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_geteuid441(void) { return (uint32_t)lsys0(25); }

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_getgid441(void) { return (uint32_t)lsys0(47); }

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_getegid441(void) { return (uint32_t)lsys0(43); }

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_reply_port441(void) { return (uint32_t)lsys0(-26); }

__attribute__((used, visibility("default"), noinline))
int xsys_task_for_pid441(uint32_t tport, int32_t pid, uint32_t *out_t) {
	return lsys3_trap441(-45, tport, (uint32_t)pid, (uint32_t)out_t);
}

__attribute__((used, visibility("default"), noinline))
int xsys_task_inspect_for_pid(uint32_t tport, int32_t pid, uint32_t *out_t) {
	return lsys3e(538, tport, (uint32_t)pid, (uint32_t)out_t);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_syscall(const char *policy, int32_t call, const void *arg) {
	return lsys3e(381, (uint32_t)policy, (uint32_t)call, (uint32_t)arg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_get_proc(void *mac_p) {
	return lsys3e(386, (uint32_t)mac_p, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_set_proc(const void *mac_p) {
	return lsys3e(387, (uint32_t)mac_p, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_get_pid(int32_t pid, void *mac_p) {
	return lsys3e(390, (uint32_t)pid, (uint32_t)mac_p, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_csrctl(uint32_t op, void *uaddr, uint32_t usize) {
	return lsys3e(483, op, (uint32_t)uaddr, usize);
}

__attribute__((used, visibility("default"), noinline))
int xsys_persona(uint32_t op, uint32_t flags, void *info, void *id, void *idlen, const char *path) {
	return lsys7e(494, op, flags, (uint32_t)info, (uint32_t)id, (uint32_t)idlen, (uint32_t)path, 0u);
}

extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);

__attribute__((used, visibility("default"), noinline))
int xsys_mig_task_info441(uint32_t task_port, uint32_t reply_port, int32_t flavor, uint32_t req_cnt, uint32_t *out_cnt, uint32_t *out_words) {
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
		uint32_t words[24];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	uint8_t *zb = (uint8_t *)&u;
	for (uint32_t i = 0u; i < sizeof(u); i++) zb[i] = 0u;
	u.q.bits = 19u | (21u << 8);
	u.q.size = 40u;
	u.q.remote = task_port;
	u.q.local = reply_port;
	u.q.id = 3405;
	u.q.ndr[4] = 1u;
	u.q.flavor = flavor;
	u.q.cnt = req_cnt;
	if (xsys_mach_msg(&u, 0x113u, 40u, sizeof(rep), reply_port, 500u) != 0) return -1;
	if (u.p.id != 3505) return -2;
	if (u.p.ret != 0) return (int)u.p.ret;
	if (u.p.cnt == 0u || u.p.cnt > 24u) return -3;
	*out_cnt = u.p.cnt;
	for (uint32_t i = 0u; i < u.p.cnt; i++) out_words[i] = u.p.words[i];
	return 0;
}

/* #442: PF /dev/pf & BPF /dev/bpf0 ioctl + UDPv4/v6 helpers + Darwin VFS statfs64/getfsstat64/getattrlist/getattrlistbulk/fsgetpath */
__attribute__((used, visibility("default"), noinline))
int xsys_ioctl442(int fd, uint32_t cmd, void *arg) {
	return lsys3e(54, (uint32_t)fd, cmd, (uint32_t)arg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fcntl442(int fd, int cmd, uint32_t arg) {
	return lsys3e(92, (uint32_t)fd, (uint32_t)cmd, arg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_socket442(int dom, int type, int proto) {
	return lsys3e(97, (uint32_t)dom, (uint32_t)type, (uint32_t)proto);
}

__attribute__((used, visibility("default"), noinline))
int xsys_bind442(int s, const void *addr, uint32_t alen) {
	return lsys3e(104, (uint32_t)s, (uint32_t)addr, alen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen) {
	return lsys7e(133, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, (uint32_t)to, tolen, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen) {
	return lsys7e(29, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, (uint32_t)from, (uint32_t)fromlen, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_statfs64(const char *path, void *buf) {
	return lsys3e(345, (uint32_t)path, (uint32_t)buf, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstatfs64(int fd, void *buf) {
	return lsys3e(346, (uint32_t)fd, (uint32_t)buf, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getfsstat64(void *buf, int bufsize, int flags) {
	return lsys3e(347, (uint32_t)buf, (uint32_t)bufsize, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getattrlist(const char *path, const void *alist, void *abuf, uint32_t bsz, uint32_t opts) {
	return lsys7e(220, (uint32_t)path, (uint32_t)alist, (uint32_t)abuf, bsz, opts, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fgetattrlist(int fd, const void *alist, void *abuf, uint32_t bsz, uint32_t opts) {
	return lsys7e(228, (uint32_t)fd, (uint32_t)alist, (uint32_t)abuf, bsz, opts, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getattrlistbulk(int dirfd, const void *alist, void *abuf, uint32_t bsz, uint64_t opts) {
	return lsys7e(461, (uint32_t)dirfd, (uint32_t)alist, (uint32_t)abuf, bsz, (uint32_t)(opts & 0xffffffffull), (uint32_t)(opts >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fsgetpath(char *buf, uint32_t bsz, const void *fsid, uint64_t objid) {
	return lsys7e(427, (uint32_t)buf, bsz, (uint32_t)fsid, (uint32_t)(objid & 0xffffffffull), (uint32_t)(objid >> 32), 0u, 0u);
}

/* #443: PF_SYSTEM connect/setsockopt/getsockopt + Darwin Extended Attributes (234..241) */
__attribute__((used, visibility("default"), noinline))
int xsys_connect443(int s, const void *addr, uint32_t alen) {
	return lsys3e(98, (uint32_t)s, (uint32_t)addr, alen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen) {
	return lsys7e(105, (uint32_t)s, (uint32_t)lvl, (uint32_t)opt, (uint32_t)val, vlen, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getsockopt443(int s, int lvl, int opt, void *val, uint32_t *vlen) {
	return lsys7e(118, (uint32_t)s, (uint32_t)lvl, (uint32_t)opt, (uint32_t)val, (uint32_t)vlen, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getxattr(const char *path, const char *name, void *val, uint32_t sz, uint32_t pos, int opt) {
	return lsys7e(234, (uint32_t)path, (uint32_t)name, (uint32_t)val, sz, pos, (uint32_t)opt, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fgetxattr(int fd, const char *name, void *val, uint32_t sz, uint32_t pos, int opt) {
	return lsys7e(235, (uint32_t)fd, (uint32_t)name, (uint32_t)val, sz, pos, (uint32_t)opt, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setxattr(const char *path, const char *name, const void *val, uint32_t sz, uint32_t pos, int opt) {
	return lsys7e(236, (uint32_t)path, (uint32_t)name, (uint32_t)val, sz, pos, (uint32_t)opt, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fsetxattr(int fd, const char *name, const void *val, uint32_t sz, uint32_t pos, int opt) {
	return lsys7e(237, (uint32_t)fd, (uint32_t)name, (uint32_t)val, sz, pos, (uint32_t)opt, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_removexattr(const char *path, const char *name, int opt) {
	return lsys3e(238, (uint32_t)path, (uint32_t)name, (uint32_t)opt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fremovexattr(int fd, const char *name, int opt) {
	return lsys3e(239, (uint32_t)fd, (uint32_t)name, (uint32_t)opt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_listxattr(const char *path, char *nbuf, uint32_t sz, int opt) {
	return lsys7e(240, (uint32_t)path, (uint32_t)nbuf, sz, (uint32_t)opt, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_flistxattr(int fd, char *nbuf, uint32_t sz, int opt) {
	return lsys7e(241, (uint32_t)fd, (uint32_t)nbuf, sz, (uint32_t)opt, 0u, 0u, 0u);
}

/* #444: fsync (95), flock (131), truncate (200), ftruncate (201), sysctl (202) */
__attribute__((used, visibility("default"), noinline))
int xsys_fsync444(int fd) {
	return lsys3e(95, (uint32_t)fd, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_flock444(int fd, int how) {
	return lsys3e(131, (uint32_t)fd, (uint32_t)how, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_truncate444(const char *path, uint64_t len) {
	return lsys7e(200, (uint32_t)path, 0u, (uint32_t)(len & 0xffffffffull), (uint32_t)(len >> 32), 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ftruncate444(int fd, uint64_t len) {
	return lsys7e(201, (uint32_t)fd, 0u, (uint32_t)(len & 0xffffffffull), (uint32_t)(len >> 32), 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sysctl444(const int *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen) {
	return lsys7e(202, (uint32_t)name, namelen, (uint32_t)oldp, (uint32_t)oldlenp, (uint32_t)newp, newlen, 0u);
}

/* #445: PSYNCH Turnstile/Waitq Engine (301..308) + Darwin Resource Limits, Accounting & I/O Policy (96/100/117/194/195/322) */
static __attribute__((noinline)) int32_t lsys7e_44(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"sub sp, sp, #48\n\t"
		"mov r8, #0\n\t"
		"str r8, [sp, #28]\n\t"
		"str r8, [sp, #32]\n\t"
		"str r8, [sp, #36]\n\t"
		"str r8, [sp, #40]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #48\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "r8", "memory", "cc"
	);
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_mutexwait445(const void *mtx, uint32_t mgen, uint32_t ugen, uint64_t tid, uint32_t flags) {
	return lsys7e(301, (uint32_t)mtx, mgen, ugen, 0u, (uint32_t)(tid & 0xffffffffull), (uint32_t)(tid >> 32), flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_mutexdrop445(const void *mtx, uint32_t mgen, uint32_t ugen, uint64_t tid, uint32_t flags) {
	return lsys7e(302, (uint32_t)mtx, mgen, ugen, 0u, (uint32_t)(tid & 0xffffffffull), (uint32_t)(tid >> 32), flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_cvbroad445(const void *cv) {
	return lsys7e_44(303, (uint32_t)cv, 0u, 0u, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_cvsignal445(const void *cv) {
	return lsys7e_44(304, (uint32_t)cv, 0u, 0u, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_cvwait445(const void *cv, const void *mtx, uint32_t sec_lo, uint32_t nsec) {
	return lsys7e_44(305, (uint32_t)cv, 0u, 0u, (uint32_t)mtx, 0u, sec_lo, nsec);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_rdlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(306, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_wrlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(307, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_unlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(308, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setpriority445(int which, uint32_t who, int prio) {
	return lsys3e(96, (uint32_t)which, who, (uint32_t)prio);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getpriority445(int which, uint32_t who) {
	return lsys3e(100, (uint32_t)which, who, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getrusage445(int who, void *ru) {
	return lsys3e(117, (uint32_t)who, (uint32_t)ru, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getrlimit445(uint32_t which, void *rlp) {
	return lsys3e(194, which, (uint32_t)rlp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setrlimit445(uint32_t which, const void *rlp) {
	return lsys3e(195, which, (uint32_t)rlp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_iopolicysys445(int cmd, void *arg) {
	return lsys3e(322, (uint32_t)cmd, (uint32_t)arg, 0u);
}

/* #446: POSIX *at() Relative VFS & Symlinks (12/13/57/58/61/463..475) + socketpair (135) + Interval Timers & Time (83/86/116) */
__attribute__((used, visibility("default"), noinline))
int xsys_chdir446(const char *path) { return lsys3e(12, (uint32_t)path, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_fchdir446(int fd) { return lsys3e(13, (uint32_t)fd, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_symlink446(const char *target, const char *linkpath) { return lsys3e(57, (uint32_t)target, (uint32_t)linkpath, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_readlink446(const char *path, char *buf, int bufsz) { return lsys3e(58, (uint32_t)path, (uint32_t)buf, (uint32_t)bufsz); }

__attribute__((used, visibility("default"), noinline))
int xsys_chroot446(const char *path) { return lsys3e(61, (uint32_t)path, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_setitimer446(uint32_t which, const void *itv, void *oitv) { return lsys3e(83, which, (uint32_t)itv, (uint32_t)oitv); }

__attribute__((used, visibility("default"), noinline))
int xsys_getitimer446(uint32_t which, void *itv) { return lsys3e(86, which, (uint32_t)itv, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_gettimeofday446(void *tp, void *tzp, uint64_t *mat) { return lsys3e(116, (uint32_t)tp, (uint32_t)tzp, (uint32_t)mat); }

__attribute__((used, visibility("default"), noinline))
int xsys_socketpair446(int dom, int type, int proto, int *rsv) {
	return lsys7e(135, (uint32_t)dom, (uint32_t)type, (uint32_t)proto, (uint32_t)rsv, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_openat446(int dfd, const char *path, int flags, int mode) {
	return lsys7e(463, (uint32_t)dfd, (uint32_t)path, (uint32_t)flags, (uint32_t)mode, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_renameat446(int fdfd, const char *from, int tdfd, const char *to) {
	return lsys7e(465, (uint32_t)fdfd, (uint32_t)from, (uint32_t)tdfd, (uint32_t)to, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_faccessat446(int dfd, const char *path, int amode, int flag) {
	return lsys7e(466, (uint32_t)dfd, (uint32_t)path, (uint32_t)amode, (uint32_t)flag, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fchmodat446(int dfd, const char *path, int mode, int flag) {
	return lsys7e(467, (uint32_t)dfd, (uint32_t)path, (uint32_t)mode, (uint32_t)flag, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag) {
	return lsys7e(470, (uint32_t)dfd, (uint32_t)path, (uint32_t)ub, (uint32_t)flag, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_unlinkat446(int dfd, const char *path, int flag) {
	return lsys3e(472, (uint32_t)dfd, (uint32_t)path, (uint32_t)flag);
}

__attribute__((used, visibility("default"), noinline))
int xsys_readlinkat446(int dfd, const char *path, char *buf, uint32_t bufsz) {
	return lsys7e(473, (uint32_t)dfd, (uint32_t)path, (uint32_t)buf, bufsz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_symlinkat446(const char *target, int dfd, const char *linkpath) {
	return lsys3e(474, (uint32_t)target, (uint32_t)dfd, (uint32_t)linkpath);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mkdirat446(int dfd, const char *path, int mode) {
	return lsys3e(475, (uint32_t)dfd, (uint32_t)path, (uint32_t)mode);
}

/* #447: Hard Links (9/471), Clonefile (462/517), Named FIFOs (132/553), Ownership/Umask/Times/Freadlink (16/60/123/138/139/468/551),
 *       Multipath TCP connectx/disconnectx (447/448) + accept/listen/getsockname (30/106/32) + Batch sendmsg_x/recvmsg_x (481/480, 27/28),
 *       and POSIX Session & Process-Group Hierarchy (39/81/82/147/151/310/327) */
__attribute__((used, visibility("default"), noinline))
int xsys_link447(const char *path, const char *link) { return lsys3e(9, (uint32_t)path, (uint32_t)link, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_linkat447(int fd1, const char *path, int fd2, const char *link, int flag) {
	return lsys7e(471, (uint32_t)fd1, (uint32_t)path, (uint32_t)fd2, (uint32_t)link, (uint32_t)flag, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_clonefileat447(int sdfd, const char *src, int ddfd, const char *dst, uint32_t flags) {
	return lsys7e(462, (uint32_t)sdfd, (uint32_t)src, (uint32_t)ddfd, (uint32_t)dst, flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fclonefileat447(int sfd, int ddfd, const char *dst, uint32_t flags) {
	return lsys7e(517, (uint32_t)sfd, (uint32_t)ddfd, (uint32_t)dst, flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mkfifo447(const char *path, int mode) { return lsys3e(132, (uint32_t)path, (uint32_t)mode, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_mkfifoat447(int dfd, const char *path, int mode) { return lsys3e(553, (uint32_t)dfd, (uint32_t)path, (uint32_t)mode); }

__attribute__((used, visibility("default"), noinline))
int xsys_umask447(int newmask) { return lsys3e(60, (uint32_t)newmask, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_chown447(const char *path, int uid, int gid) { return lsys3e(16, (uint32_t)path, (uint32_t)uid, (uint32_t)gid); }

__attribute__((used, visibility("default"), noinline))
int xsys_fchown447(int fd, int uid, int gid) { return lsys3e(123, (uint32_t)fd, (uint32_t)uid, (uint32_t)gid); }

__attribute__((used, visibility("default"), noinline))
int xsys_fchownat447(int dfd, const char *path, int uid, int gid, int flag) {
	return lsys7e(468, (uint32_t)dfd, (uint32_t)path, (uint32_t)uid, (uint32_t)gid, (uint32_t)flag, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_utimes447(const char *path, const void *tptr) { return lsys3e(138, (uint32_t)path, (uint32_t)tptr, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_futimes447(int fd, const void *tptr) { return lsys3e(139, (uint32_t)fd, (uint32_t)tptr, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_freadlink447(int fd, char *buf, uint32_t bufsz) { return lsys3e(551, (uint32_t)fd, (uint32_t)buf, bufsz); }

__attribute__((used, visibility("default"), noinline))
int xsys_listen447(int s, int backlog) { return lsys3e(106, (uint32_t)s, (uint32_t)backlog, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_accept447(int s, void *addr, uint32_t *alen) { return lsys3e(30, (uint32_t)s, (uint32_t)addr, (uint32_t)alen); }

__attribute__((used, visibility("default"), noinline))
int xsys_getsockname447(int s, void *addr, uint32_t *alen) { return lsys3e(32, (uint32_t)s, (uint32_t)addr, (uint32_t)alen); }

__attribute__((used, visibility("default"), noinline))
int xsys_recvmsg447(int s, void *msg, int flags) { return lsys3e(27, (uint32_t)s, (uint32_t)msg, (uint32_t)flags); }

__attribute__((used, visibility("default"), noinline))
int xsys_sendmsg447(int s, const void *msg, int flags) { return lsys3e(28, (uint32_t)s, (uint32_t)msg, (uint32_t)flags); }

__attribute__((used, visibility("default"), noinline))
int xsys_connectx447(int s, const void *ep, uint32_t aid, uint32_t flags, const void *iov, uint32_t iovcnt, uint32_t *len, uint32_t *cid) {
	register uint32_t r0 __asm__("r0") = (uint32_t)s;
	register uint32_t r1 __asm__("r1") = (uint32_t)ep;
	register uint32_t r2 __asm__("r2") = aid;
	register uint32_t r3 __asm__("r3") = flags;
	register uint32_t r4 __asm__("r4") = (uint32_t)iov;
	register uint32_t r5 __asm__("r5") = iovcnt;
	register uint32_t r6 __asm__("r6") = (uint32_t)len;
	register uint32_t r8 __asm__("r8") = (uint32_t)cid;
	register int32_t r12 __asm__("r12") = 447;
	__asm__ volatile(
		"sub sp, sp, #32\n\t"
		"str r8, [sp, #0]\n\t"
		"str r8, [sp, #28]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #32\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r8), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_disconnectx447(int s, uint32_t aid, uint32_t cid) { return lsys3e(448, (uint32_t)s, aid, cid); }

__attribute__((used, visibility("default"), noinline))
int xsys_recvmsg_x447(int s, void *msgp, uint32_t cnt, int flags) {
	return lsys7e(480, (uint32_t)s, (uint32_t)msgp, cnt, (uint32_t)flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendmsg_x447(int s, const void *msgp, uint32_t cnt, int flags) {
	return lsys7e(481, (uint32_t)s, (uint32_t)msgp, cnt, (uint32_t)flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getppid447(void) { return lsys3e(39, 0u, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_getpgrp447(void) { return lsys3e(81, 0u, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_setpgid447(int pid, int pgid) { return lsys3e(82, (uint32_t)pid, (uint32_t)pgid, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_setsid447(void) { return lsys3e(147, 0u, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_getpgid447(int pid) { return lsys3e(151, (uint32_t)pid, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_getsid447(int pid) { return lsys3e(310, (uint32_t)pid, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_issetugid447(void) { return lsys3e(327, 0u, 0u, 0u); }

/* #448: UBC MAP_SHARED Writeback msync (65) + VM Residency/Advice/Lock/Protect/Inherit (74/75/78/203/204/250) +
 * Atomic File Swap/Excl renameatx_np (488) + BSD chflags/fchflags (34/35) + pathconf/fpathconf (191/192) +
 * TCP Half-Close shutdown (134), getpeername (31), MSG_OOB send/recv (133/29) & Groups/Effective IDs (25/43/79/80/126/127) */
__attribute__((used, visibility("default"), noinline))
int xsys_msync448(uint32_t addr, uint32_t len, int flags) { return lsys3e(65, addr, len, (uint32_t)flags); }

__attribute__((used, visibility("default"), noinline))
int xsys_mprotect448(uint32_t addr, uint32_t len, int prot) { return lsys3e(74, addr, len, (uint32_t)prot); }

__attribute__((used, visibility("default"), noinline))
int xsys_madvise448(uint32_t addr, uint32_t len, int behav) { return lsys3e(75, addr, len, (uint32_t)behav); }

__attribute__((used, visibility("default"), noinline))
int xsys_mincore448(uint32_t addr, uint32_t len, void *vec) { return lsys3e(78, addr, len, (uint32_t)vec); }

__attribute__((used, visibility("default"), noinline))
int xsys_mlock448(uint32_t addr, uint32_t len) { return lsys3e(203, addr, len, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_munlock448(uint32_t addr, uint32_t len) { return lsys3e(204, addr, len, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_minherit448(uint32_t addr, uint32_t len, int inherit) { return lsys3e(250, addr, len, (uint32_t)inherit); }

__attribute__((used, visibility("default"), noinline))
int xsys_chflags448(const char *path, uint32_t flags) { return lsys3e(34, (uint32_t)path, flags, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_fchflags448(int fd, uint32_t flags) { return lsys3e(35, (uint32_t)fd, flags, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_pathconf448(const char *path, int name) { return lsys3e(191, (uint32_t)path, (uint32_t)name, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_fpathconf448(int fd, int name) { return lsys3e(192, (uint32_t)fd, (uint32_t)name, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_renameatx_np448(int fdfd, const char *from, int tdfd, const char *to, uint32_t flags) {
	return lsys7e(488, (uint32_t)fdfd, (uint32_t)from, (uint32_t)tdfd, (uint32_t)to, flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getpeername448(int s, void *addr, uint32_t *alen) { return lsys3e(31, (uint32_t)s, (uint32_t)addr, (uint32_t)alen); }

__attribute__((used, visibility("default"), noinline))
int xsys_shutdown448(int s, int how) { return lsys3e(134, (uint32_t)s, (uint32_t)how, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_send448(int s, const void *buf, uint32_t len, int flags) {
	return lsys7e(133, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_recv448(int s, void *buf, uint32_t len, int flags) {
	return lsys7e(29, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_geteuid448(void) { return lsys3e(25, 0u, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_getegid448(void) { return lsys3e(43, 0u, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_getgroups448(uint32_t gidsetsize, uint32_t *gidset) { return lsys3e(79, gidsetsize, (uint32_t)gidset, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_setgroups448(uint32_t gidsetsize, const uint32_t *gidset) { return lsys3e(80, gidsetsize, (uint32_t)gidset, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_setreuid448(uint32_t ruid, uint32_t euid) { return lsys3e(126, ruid, euid, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_setregid448(uint32_t rgid, uint32_t egid) { return lsys3e(127, rgid, egid, 0u); }

/* #449: Pure-ARM 0-blx Signal Trampoline (_xsys_sigtramp449) + SA_SIGINFO/SA_ONSTACK Signal Suite (46/52/53/111/184/330) +
 * waitid (173) & ptrace (26) + System V XSI IPC Matrix (254..265) + Cross-Process ulock_wait2/ulock_wake (544/516) +
 * VFS bindfs mount/unmount/statfs64 (167/159/345) + select/pselect/poll (93/394/230) + getentropy (500) & gethostuuid (142) */
__attribute__((used, visibility("default"))) void xsys_sigtramp449(void) __asm__("_xsys_sigtramp449");
__asm__(
".text\n"
".globl _xsys_sigtramp449\n"
".p2align 2\n"
".code 32\n"
"_xsys_sigtramp449:\n"
"    ldr r4, [sp, #0]\n"
"    mov r5, r1\n"
"    ldr r6, [sp, #4]\n"
"    mov r12, r0\n"
"    mov r0, r2\n"
"    mov r1, r3\n"
"    mov r2, r4\n"
"    mov lr, pc\n"
"    mov pc, r12\n"
"    mov r0, r4\n"
"    mov r1, r5\n"
"    mov r2, r6\n"
"    mov r12, #184\n"
"    svc #0x80\n"
"1:  b 1b\n"
);

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_sigtramp_addr449(void) { return (uint32_t)&xsys_sigtramp449; }

__attribute__((used, visibility("default"), noinline))
int xsys_sigaction449(int signum, const void *nsa, void *osa) {
	return lsys3e(46, (uint32_t)signum, (uint32_t)nsa, (uint32_t)osa);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sigpending449(uint32_t *osv) { return lsys3e(52, (uint32_t)osv, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_sigaltstack449(const void *nss, void *oss) { return lsys3e(53, (uint32_t)nss, (uint32_t)oss, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_sigsuspend449(uint32_t mask) { return lsys3e(111, mask, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_sigwait449(const uint32_t *set, int *sig) { return lsys3e(330, (uint32_t)set, (uint32_t)sig, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_waitid449(int idtype, uint32_t id, void *infop, int options) {
	return lsys7e(173, (uint32_t)idtype, id, (uint32_t)infop, (uint32_t)options, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ptrace449(int req, int pid, uint32_t addr, int data) {
	return lsys7e(26, (uint32_t)req, (uint32_t)pid, addr, (uint32_t)data, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_semctl449(int semid, int semnum, int cmd, uint32_t arg) {
	return lsys7e(254, (uint32_t)semid, (uint32_t)semnum, (uint32_t)cmd, arg, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_semget449(uint32_t key, int nsems, int semflg) {
	return lsys3e(255, key, (uint32_t)nsems, (uint32_t)semflg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_semop449(int semid, void *sops, uint32_t nsops) {
	return lsys3e(256, (uint32_t)semid, (uint32_t)sops, nsops);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgctl449(int msqid, int cmd, void *buf) {
	return lsys3e(258, (uint32_t)msqid, (uint32_t)cmd, (uint32_t)buf);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgget449(uint32_t key, int msgflg) {
	return lsys3e(259, key, (uint32_t)msgflg, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgsnd449(int msqid, const void *msgp, uint32_t msgsz, int msgflg) {
	return lsys7e(260, (uint32_t)msqid, (uint32_t)msgp, msgsz, (uint32_t)msgflg, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgrcv449(int msqid, void *msgp, uint32_t msgsz, int32_t msgtyp, int msgflg) {
	return lsys7e(261, (uint32_t)msqid, (uint32_t)msgp, msgsz, (uint32_t)msgtyp, (uint32_t)msgflg, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_shmat449(int shmid, uint32_t shmaddr, int shmflg) {
	register uint32_t r0 __asm__("r0") = (uint32_t)shmid;
	register uint32_t r1 __asm__("r1") = shmaddr;
	register uint32_t r2 __asm__("r2") = (uint32_t)shmflg;
	register int32_t r12 __asm__("r12") = 262;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12)
		:
		: "r3", "memory", "cc"
	);
	return r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_shmctl449(int shmid, int cmd, void *buf) {
	return lsys3e(263, (uint32_t)shmid, (uint32_t)cmd, (uint32_t)buf);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shmdt449(uint32_t shmaddr) { return lsys3e(264, shmaddr, 0u, 0u); }

__attribute__((used, visibility("default"), noinline))
int xsys_shmget449(uint32_t key, uint32_t size, int shmflg) {
	return lsys3e(265, key, size, (uint32_t)shmflg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ulock_wait2_449(uint32_t op, void *addr, uint64_t val, uint64_t timeout_ns, uint64_t val2) {
	register uint32_t r0 __asm__("r0") = op;
	register uint32_t r1 __asm__("r1") = (uint32_t)addr;
	register uint32_t r2 __asm__("r2") = (uint32_t)val;
	register uint32_t r3 __asm__("r3") = (uint32_t)(val >> 32);
	register uint32_t r4 __asm__("r4") = (uint32_t)timeout_ns;
	register uint32_t r5 __asm__("r5") = (uint32_t)(timeout_ns >> 32);
	register uint32_t r6 __asm__("r6") = (uint32_t)val2;
	register uint32_t r8 __asm__("r8") = (uint32_t)(val2 >> 32);
	register int32_t r12 __asm__("r12") = 544;
	__asm__ volatile(
		"sub sp, sp, #32\n\t"
		"str r8, [sp, #0]\n\t"
		"str r8, [sp, #28]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #32\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r8), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_ulock_wake449(uint32_t op, void *addr, uint64_t wake_val) {
	return lsys7e(516, op, (uint32_t)addr, (uint32_t)wake_val, (uint32_t)(wake_val >> 32), 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mount449(const char *type, const char *path, int flags, const void *data) {
	return lsys7e(167, (uint32_t)type, (uint32_t)path, (uint32_t)flags, (uint32_t)data, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_unmount449(const char *path, int flags) {
	return lsys3e(159, (uint32_t)path, (uint32_t)flags, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_statfs64_449(const char *path, void *buf) {
	return lsys3e(345, (uint32_t)path, (uint32_t)buf, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_select449(int nd, void *in, void *ou, void *ex, void *tv) {
	return lsys7e(93, (uint32_t)nd, (uint32_t)in, (uint32_t)ou, (uint32_t)ex, (uint32_t)tv, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pselect449(int nd, void *in, void *ou, void *ex, const void *ts, const uint32_t *mask) {
	return lsys7e(394, (uint32_t)nd, (uint32_t)in, (uint32_t)ou, (uint32_t)ex, (uint32_t)ts, (uint32_t)mask, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_poll449(void *fds, uint32_t nfds, int timeout) {
	return lsys3e(230, (uint32_t)fds, nfds, (uint32_t)timeout);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getentropy449(void *buf, uint32_t len) {
	return lsys3e(500, (uint32_t)buf, len, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_gethostuuid449(void *uuid_buf, const void *timeoutp) {
	return lsys3e(142, (uint32_t)uuid_buf, (uint32_t)timeoutp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_bind449(int s, const void *addr, uint32_t alen) {
	return lsys3e(104, (uint32_t)s, (uint32_t)addr, alen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen) {
	return lsys7e(105, (uint32_t)s, (uint32_t)level, (uint32_t)name, (uint32_t)val, vlen, 0u, 0u);
}

/* #450: fstatfs64/getfsstat64/vfs_purge, getlogin/setlogin/getdtablesize, pipe, getsockopt, getpgid */
__attribute__((used, visibility("default"), noinline))
int xsys_fstatfs64_450(int fd, void *buf) {
	return lsys3e(346, (uint32_t)fd, (uint32_t)buf, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getfsstat64_450(void *buf, int bufsize, int flags) {
	return lsys3e(347, (uint32_t)buf, (uint32_t)bufsize, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sync450(void) {
	return lsys3e(36 /* SYS_sync */, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getlogin450(char *buf, uint32_t len) {
	return lsys3e(49, (uint32_t)buf, len, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setlogin450(const char *buf) {
	return lsys3e(50, (uint32_t)buf, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getdtablesize450(void) {
	return lsys3e(89, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getpgid450(int pid) {
	return lsys3e(151, (uint32_t)pid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getsockopt450(int s, int level, int name, void *val, uint32_t *vlen) {
	return lsys7e(118, (uint32_t)s, (uint32_t)level, (uint32_t)name, (uint32_t)val, (uint32_t)vlen, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pipe450(int fds[2]) {
	if (!fds) return -22;
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 42 /* SYS_pipe */;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"movcc %2, #0\n\t"
		"movcs %2, #1\n\t"
		: "+r"(r0), "+r"(r1), "=r"(err), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	if (err) return -(int)r0;
	fds[0] = (int)r0;
	fds[1] = (int)r1;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_host_self450(void) {
	register uint32_t r0 __asm__("r0") = 0u;
	register int32_t r12 __asm__("r12") = -29 /* mach_host_self */;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return r0;
}

/* #451: sendfile (337), ntp_adjtime/ntp_gettime (527/528), task_read_for_pid (539), fdesc/fsevents/TCP helpers */
__attribute__((used, visibility("default"), noinline))
int xsys_listen451(int s, int backlog) {
	return lsys3e(106 /* SYS_listen */, (uint32_t)s, (uint32_t)backlog, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_accept451(int s, void *addr, uint32_t *alen) {
	return lsys3e(30 /* SYS_accept */, (uint32_t)s, (uint32_t)addr, (uint32_t)alen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getsockname451(int s, void *addr, uint32_t *alen) {
	return lsys3e(32 /* SYS_getsockname */, (uint32_t)s, (uint32_t)addr, (uint32_t)alen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_chmod451(const char *path, uint32_t mode) {
	return lsys3e(15 /* SYS_chmod */, (uint32_t)path, mode, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_rename451(const char *from, const char *to) {
	return lsys3e(128 /* SYS_rename */, (uint32_t)from, (uint32_t)to, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setxattr451(const char *path, const char *name, const void *val, uint32_t sz, uint32_t pos, int opt) {
	return lsys7e(236 /* SYS_setxattr */, (uint32_t)path, (uint32_t)name, (uint32_t)val, sz, pos, (uint32_t)opt, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_removexattr451(const char *path, const char *name, int opt) {
	return lsys3e(238 /* SYS_removexattr */, (uint32_t)path, (uint32_t)name, (uint32_t)opt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getdirentries64_451(int fd, void *buf, uint32_t bufsz, void *basep) {
	return lsys7e(344 /* SYS_getdirentries64 */, (uint32_t)fd, (uint32_t)buf, bufsz, (uint32_t)basep, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_readlink451(const char *path, char *buf, uint32_t bufsz) {
	return lsys3e(58 /* SYS_readlink */, (uint32_t)path, (uint32_t)buf, bufsz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendfile451(int fd, int s, uint64_t off, uint64_t *sbytes, const void *hdtr, int flags) {
	return lsys7e(337 /* SYS_sendfile */, (uint32_t)fd, (uint32_t)s, (uint32_t)off, (uint32_t)(off >> 32), (uint32_t)sbytes, (uint32_t)hdtr, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ntp_adjtime451(void *tp) {
	return lsys3e(527 /* SYS_ntp_adjtime */, (uint32_t)tp, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ntp_gettime451(void *ntvp) {
	return lsys3e(528 /* SYS_ntp_gettime */, (uint32_t)ntvp, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_task_read_for_pid451(uint32_t tport, int pid, uint32_t *out_port) {
	return lsys3e(539 /* SYS_task_read_for_pid */, tport, (uint32_t)pid, (uint32_t)out_port);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_allocate_flags451(uint32_t task, uint32_t *out_va, uint32_t sz, int flags) {
	register uint32_t r0 __asm__("r0") = task;
	register uint32_t r1 __asm__("r1") = (uint32_t)out_va;
	register uint32_t r2 __asm__("r2") = sz;
	register uint32_t r3 __asm__("r3") = (uint32_t)flags;
	register int32_t r12 __asm__("r12") = -10 /* _kernelrpc_mach_vm_allocate_trap */;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int)r0;
}


/* === Milestone #452: proc_uuid_policy (452), Per-Thread Credentials (285/286/372),
 * sendmsg/recvmsg (28/27) CMSG, socketpair (135), mach_host_self (-29) & clock_sleep_trap (-62) === */
__attribute__((used, visibility("default"), noinline))
int xsys_proc_uuid_policy452(uint32_t op, const void *uuid, uint32_t uuidlen, uint32_t flags) {
	return lsys7e(452 /* SYS_proc_uuid_policy */, op, (uint32_t)uuid, uuidlen, flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_settid452(uint32_t uid, uint32_t gid) {
	return lsys3e(285 /* SYS_settid */, uid, gid, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_gettid452(uint32_t *uidp, uint32_t *gidp) {
	return lsys3e(286 /* SYS_gettid */, (uint32_t)uidp, (uint32_t)gidp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_thread_selfid452(uint64_t *out_tid) {
	return lsys3_u64(372 /* SYS_thread_selfid */, 0u, 0u, 0u, out_tid);
}

__attribute__((used, visibility("default"), noinline))
int xsys_recvmsg452(int s, void *msg, int flags) {
	return lsys3e(27 /* SYS_recvmsg */, (uint32_t)s, (uint32_t)msg, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendmsg452(int s, const void *msg, int flags) {
	return lsys3e(28 /* SYS_sendmsg */, (uint32_t)s, (uint32_t)msg, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_socketpair452(int dom, int type, int proto, int sv[2]) {
	return lsys7e(135 /* SYS_socketpair */, (uint32_t)dom, (uint32_t)type, (uint32_t)proto, (uint32_t)sv, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_host_self452(void) {
	return (uint32_t)lsys0(-29 /* mach_host_self */);
}

__attribute__((used, visibility("default"), noinline))
int xsys_clock_sleep_trap452(uint32_t clk_name, int sleep_type, int sec, int nsec, void *wakeup_ts) {
	register uint32_t r0 __asm__("r0") = clk_name;
	register uint32_t r1 __asm__("r1") = (uint32_t)sleep_type;
	register uint32_t r2 __asm__("r2") = (uint32_t)sec;
	register uint32_t r3 __asm__("r3") = (uint32_t)nsec;
	register uint32_t r4 __asm__("r4") = (uint32_t)wakeup_ts;
	register int32_t r12 __asm__("r12") = -62 /* clock_sleep_trap */;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int)r0;
}


/* === Milestone #453: acct (51), proc_rlimit_control (446), thread_selfusage (482),
 * guarded_pwrite_np (486), guarded_writev_np (487) & fork/wait/unlink/exit helpers === */
__attribute__((used, visibility("default"), noinline))
int xsys_acct453(const char *path) {
	return lsys3e(51 /* SYS_acct */, (uint32_t)path, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_proc_rlimit_ctl453(int pid, int flavor, uint32_t arg) {
	return lsys3e(446 /* SYS_proc_rlimit_control */, (uint32_t)pid, (uint32_t)flavor, arg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_thread_selfusage453(uint64_t *out_usage) {
	return lsys3_u64(482 /* SYS_thread_selfusage */, 0u, 0u, 0u, out_usage);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_pwrite453(int fd, const uint64_t *guard, const void *buf, uint32_t nbyte, uint64_t offset) {
	return lsys7e(486 /* SYS_guarded_pwrite_np */, (uint32_t)fd, (uint32_t)guard, (uint32_t)buf, nbyte,
	              (uint32_t)offset, (uint32_t)(offset >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_writev453(int fd, const uint64_t *guard, const void *iovp, int iovcnt) {
	return lsys7e(487 /* SYS_guarded_writev_np */, (uint32_t)fd, (uint32_t)guard, (uint32_t)iovp, (uint32_t)iovcnt, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fork_pair453(int32_t *is_child) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 2 /* SYS_fork */;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"movcc %0, #0\n\t"
		"movcs %0, #1\n\t"
		: "=r"(err), "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	if (err) {
		if (is_child) *is_child = 0;
		return -(int)r0;
	}
	if (is_child) *is_child = (int32_t)r1;
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_wait4_453(int pid, int *status, int options) {
	return lsys7e(7 /* SYS_wait4 */, (uint32_t)pid, (uint32_t)status, (uint32_t)options, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_unlink453(const char *path) {
	return lsys3e(10 /* SYS_unlink */, (uint32_t)path, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline, noreturn))
void xsys_exit453(int code) {
	register uint32_t r0 __asm__("r0") = (uint32_t)code;
	register int32_t r12 __asm__("r12") = 1 /* SYS_exit */;
	__asm__ volatile("svc #0x80\n\tb .\n\t" : "+r"(r0), "+r"(r12) :: "memory", "cc");
	__builtin_unreachable();
}

/* === Milestone #454 Syscall Wrappers (mkdir 136, rmdir 137, __pthread_chdir 348, __pthread_fchdir 349, getentropy 500) === */
__attribute__((used, visibility("default"), noinline))
int xsys_mkdir454(const char *path, int mode) {
	return lsys3e(136 /* SYS_mkdir */, (uint32_t)path, (uint32_t)mode, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_rmdir454(const char *path) {
	return lsys3e(137 /* SYS_rmdir */, (uint32_t)path, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pthread_chdir454(const char *path) {
	return lsys3e(348 /* SYS___pthread_chdir */, (uint32_t)path, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pthread_fchdir454(int fd) {
	return lsys3e(349 /* SYS___pthread_fchdir */, (uint32_t)fd, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getentropy454(void *buf, uint32_t sz) {
	return lsys3e(500 /* SYS_getentropy */, (uint32_t)buf, sz, 0u);
}

/* === Milestone #455 Syscall Wrapper (change_fdguard_np 444) === */
__attribute__((used, visibility("default"), noinline))
int xsys_change_fdguard455(int fd, const uint64_t *guard, uint32_t guardflags,
                           const uint64_t *nguard, uint32_t nguardflags, int *fdflagsp) {
	return lsys7e(444 /* SYS_change_fdguard_np */, (uint32_t)fd, (uint32_t)guard, guardflags,
	              (uint32_t)nguard, nguardflags, (uint32_t)fdflagsp, 0u);
}

/* === Milestone #458 Syscall Wrapper (openbyid_np 479) === */
__attribute__((used, visibility("default"), noinline))
int xsys_openbyid458(const void *fsid, const void *objid, int oflags) {
	return lsys3e(479 /* SYS_openbyid_np */, (uint32_t)fsid, (uint32_t)objid, (uint32_t)oflags);
}

/* === Milestone #459 Mach Semaphore Traps (-33..-38) & BSD connect (98) === */
__attribute__((used, visibility("default"), noinline))
int xsys_sem_signal459(uint32_t sem) {
	return (int)lsys1(-33 /* semaphore_signal_trap */, sem);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sem_signal_all459(uint32_t sem) {
	return (int)lsys1(-34 /* semaphore_signal_all_trap */, sem);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sem_wait459(uint32_t sem) {
	return (int)lsys1(-36 /* semaphore_wait_trap */, sem);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sem_wait_signal459(uint32_t wait_sem, uint32_t sig_sem) {
	return (int)lsys2(-37 /* semaphore_wait_signal_trap */, wait_sem, sig_sem);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sem_timedwait459(uint32_t wait_sem, uint32_t sec, uint32_t nsec) {
	return (int)lsys3(-38 /* semaphore_timedwait_trap */, wait_sem, sec, nsec);
}

__attribute__((used, visibility("default"), noinline))
int xsys_connect459(int s, const void *name, uint32_t namelen) {
	return lsys3e(98 /* SYS_connect */, (uint32_t)s, (uint32_t)name, namelen);
}


/* === Milestone #460 POSIX Named Semaphores (268..273, 420) & Mach Targeted/Timed Semaphore Traps (-35, -39) === */
__attribute__((used, visibility("default"), noinline))
int xsys_psem_open460(const char *name, int oflag, int mode, int value) {
	return lsys7e(268 /* SYS_sem_open */, (uint32_t)name, (uint32_t)oflag, (uint32_t)mode, (uint32_t)value, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psem_close460(int sem) {
	return lsys3e(269 /* SYS_sem_close */, (uint32_t)sem, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psem_unlink460(const char *name) {
	return lsys3e(270 /* SYS_sem_unlink */, (uint32_t)name, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psem_wait460(int sem) {
	return lsys3e(271 /* SYS_sem_wait */, (uint32_t)sem, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psem_trywait460(int sem) {
	return lsys3e(272 /* SYS_sem_trywait */, (uint32_t)sem, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psem_post460(int sem) {
	return lsys3e(273 /* SYS_sem_post */, (uint32_t)sem, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psem_wait_nocancel460(int sem) {
	return lsys3e(420 /* SYS_sem_wait_nocancel */, (uint32_t)sem, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sem_signal_thread460(uint32_t sem, uint32_t thr) {
	return (int)lsys2(-35 /* semaphore_signal_thread_trap */, sem, thr);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sem_timedwait_signal460(uint32_t wait_sem, uint32_t sig_sem, uint32_t sec, uint32_t nsec) {
	return (int)lsys5_trap(-39 /* semaphore_timedwait_signal_trap */, wait_sem, sig_sem, sec, nsec, 0u);
}

/* === Milestone #461: fmount (526), mknodat (554), preadv_nocancel (542), pwritev_nocancel (543) === */
__attribute__((used, visibility("default"), noinline))
int xsys_fmount461(const char *type, int fd, int flags, const void *data) {
	register uint32_t r0 __asm__("r0") = (uint32_t)type;
	register uint32_t r1 __asm__("r1") = (uint32_t)fd;
	register uint32_t r2 __asm__("r2") = (uint32_t)flags;
	register uint32_t r3 __asm__("r3") = (uint32_t)data;
	register int32_t r12 __asm__("r12") = 526 /* SYS_fmount */;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_mknodat461(int dfd, const char *path, int mode, int dev) {
	register uint32_t r0 __asm__("r0") = (uint32_t)dfd;
	register uint32_t r1 __asm__("r1") = (uint32_t)path;
	register uint32_t r2 __asm__("r2") = (uint32_t)mode;
	register uint32_t r3 __asm__("r3") = (uint32_t)dev;
	register int32_t r12 __asm__("r12") = 554 /* SYS_mknodat */;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_preadv_nc461(int fd, const void *iov, int iovcnt, uint64_t offset) {
	return lsys5_ret(542 /* SYS_preadv_nocancel */, (uint32_t)fd, (uint32_t)iov, (uint32_t)iovcnt, (uint32_t)offset, (uint32_t)(offset >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_pwritev_nc461(int fd, const void *iov, int iovcnt, uint64_t offset) {
	return lsys5_ret(543 /* SYS_pwritev_nocancel */, (uint32_t)fd, (uint32_t)iov, (uint32_t)iovcnt, (uint32_t)offset, (uint32_t)(offset >> 32));
}

/* === Milestone #462: pid_suspend (433), pid_resume (434), pid_shutdown_sockets (436), socket_delegate (450), getattrlistat (476), setattrlistat (524), net_qos_guideline (525) === */
__attribute__((used, visibility("default"), noinline))
int xsys_pid_suspend462(int pid) {
	return lsys3e(433 /* SYS_pid_suspend */, (uint32_t)pid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pid_resume462(int pid) {
	return lsys3e(434 /* SYS_pid_resume */, (uint32_t)pid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pid_shutdown_sockets462(int pid, int level) {
	return lsys3e(436 /* SYS_pid_shutdown_sockets */, (uint32_t)pid, (uint32_t)level, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_socket_delegate462(int dom, int type, int proto, int epid) {
	return lsys7e(450 /* SYS_socket_delegate */, (uint32_t)dom, (uint32_t)type, (uint32_t)proto, (uint32_t)epid, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getattrlistat462(int dfd, const char *path, const void *alist, void *abuf, uint32_t bsz, uint32_t opts) {
	return lsys7e(476 /* SYS_getattrlistat */, (uint32_t)dfd, (uint32_t)path, (uint32_t)alist, (uint32_t)abuf, bsz, opts, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setattrlistat462(int dfd, const char *path, const void *alist, const void *abuf, uint32_t bsz, uint32_t opts) {
	return lsys7e(524 /* SYS_setattrlistat */, (uint32_t)dfd, (uint32_t)path, (uint32_t)alist, (uint32_t)abuf, bsz, opts, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_net_qos_guideline462(const void *param, uint32_t param_len) {
	return lsys3e(525 /* SYS_net_qos_guideline */, (uint32_t)param, param_len, 0u);
}

/* === Milestone #463: fsetattrlist (229), necp_match_policy (460), guarded_open_dprotected_np (484), netagent_trigger (490), proc_info_extended_id (545) === */
int lsys10e(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint32_t w9) __asm__("_lsys10e");
__attribute__((naked, used, noinline))
int lsys10e(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint32_t w9) {
	__asm__ volatile(
		"push {r4, r5, r6}\n\t"
		"mov r12, r0\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"ldr r3, [sp, #12]\n\t"
		"ldr r4, [sp, #16]\n\t"
		"ldr r5, [sp, #20]\n\t"
		"ldr r6, [sp, #24]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fsetattrlist463(int fd, const void *alist, const void *abuf, uint32_t bsz, uint32_t opts) {
	return lsys7e(229 /* SYS_fsetattrlist */, (uint32_t)fd, (uint32_t)alist, (uint32_t)abuf, bsz, opts, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_necp_match_policy463(const void *params, uint32_t plen, void *res) {
	return lsys3e(460 /* SYS_necp_match_policy */, (uint32_t)params, plen, (uint32_t)res);
}

__attribute__((used, visibility("default"), noinline))
int xsys_guarded_open_dprot463(const char *path, const uint64_t *guard, uint32_t gflags, int flags, int dpclass, int dpflags, int mode) {
	return lsys7e(484 /* SYS_guarded_open_dprotected_np */, (uint32_t)path, (uint32_t)guard, gflags, (uint32_t)flags, (uint32_t)dpclass, (uint32_t)dpflags, (uint32_t)mode);
}

__attribute__((used, visibility("default"), noinline))
int xsys_netagent_trigger463(const void *uuid, uint32_t uuidlen) {
	return lsys3e(490 /* SYS_netagent_trigger */, (uint32_t)uuid, uuidlen, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_proc_info_extid463(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t flags, uint64_t ext_id, uint64_t arg, void *buf, int32_t bufsz) {
	return lsys10e(545u /* SYS_proc_info_extended_id */, (uint32_t)callnum, (uint32_t)pid, flavor, flags,
	               (uint32_t)ext_id, (uint32_t)(ext_id >> 32), (uint32_t)arg, (uint32_t)(arg >> 32),
	               (uint32_t)buf, (uint32_t)bufsz);
}

/* === Milestone #464: fsctl (242), initgroups (243), ffsctl (245), sysctlbyname (274), openat_nocancel (464), tracker_action (546), voucher traps (-70/-72) === */
__attribute__((used, visibility("default"), noinline))
int xsys_fsctl464(const char *path, uint32_t cmd, void *data, uint32_t opts) {
	return lsys7e(242u /* SYS_fsctl */, (uint32_t)path, cmd, (uint32_t)data, opts, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_initgroups464(uint32_t gidsetsize, const uint32_t *gidset, int gmuid) {
	return lsys3e(243u /* SYS_initgroups */, gidsetsize, (uint32_t)gidset, (uint32_t)gmuid);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ffsctl464(int fd, uint32_t cmd, void *data, uint32_t opts) {
	return lsys7e(245u /* SYS_ffsctl */, (uint32_t)fd, cmd, (uint32_t)data, opts, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sysctlbyname464(const char *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen) {
	return lsys7e(274u /* SYS_sysctlbyname */, (uint32_t)name, namelen, (uint32_t)oldp, (uint32_t)oldlenp, (uint32_t)newp, newlen, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_openat_nocancel464(int dfd, const char *path, int flags, int mode) {
	return lsys7e(464u /* SYS_openat_nocancel */, (uint32_t)dfd, (uint32_t)path, (uint32_t)flags, (uint32_t)mode, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_tracker_action464(int action, void *buf, uint32_t bufsz) {
	return lsys3e(546u /* SYS_tracker_action */, (uint32_t)action, (uint32_t)buf, bufsz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_voucher_create_raw464(uint32_t host, const void *recipes, uint32_t rsz, uint32_t *out_vport) {
	if (!out_vport) return -1;
	*out_vport = 0u;
	return lsys4_trap(-70 /* host_create_mach_voucher_trap */, host, (uint32_t)recipes, rsz, (uint32_t)out_vport);
}

__attribute__((used, visibility("default"), noinline))
int xsys_voucher_recipe_trap464(uint32_t vport, uint32_t key, void *rbuf, uint32_t *inout_rsz) {
	return lsys4_trap(-72 /* mach_voucher_extract_attr_recipe_trap */, vport, key, (uint32_t)rbuf, (uint32_t)inout_rsz);
}


/* === Milestone #465: Mach Fast Traps (-43,-44,-46,-50,-62,-76,-77,-95) & BSD Syscalls (187,217,296,323,534,544,516) === */
static inline int32_t lsys7_trap(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_generate_activity_id465(uint32_t target, int count, uint64_t *out_id) {
	return lsys3_trap(-43 /* mach_generate_activity_id */, target, (uint32_t)count, (uint32_t)out_id);
}

__attribute__((used, visibility("default"), noinline))
int xsys_task_name_for_pid465(uint32_t target_tport, int pid, uint32_t *out_tname) {
	return lsys3_trap(-44 /* task_name_for_pid */, target_tport, (uint32_t)pid, (uint32_t)out_tname);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pid_for_task465(uint32_t tport, int *out_pid) {
	return lsys2(-46 /* pid_for_task */, tport, (uint32_t)out_pid);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_thread_get_special_reply_port465(void) {
	return (uint32_t)lsys0(-50 /* thread_get_special_reply_port */);
}

__attribute__((used, visibility("default"), noinline))
int xsys_clock_sleep_trap465(uint32_t clk_name, int sleep_type, int sec, int nsec, void *wakeup_ts) {
	return lsys7_trap(-62 /* clock_sleep_trap */, clk_name, (uint32_t)sleep_type, (uint32_t)sec, (uint32_t)nsec, (uint32_t)wakeup_ts, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_type_trap465(uint32_t target, uint32_t name, uint32_t *out_ptype) {
	return lsys3_trap(-76 /* _kernelrpc_mach_port_type_trap */, target, name, (uint32_t)out_ptype);
}

int xsys_port_req_notif_trap465(uint32_t target, uint32_t name, int32_t msgid, uint32_t sync, uint32_t notify, uint32_t notifyPoly, uint32_t *out_prev) __asm__("_xsys_port_req_notif_trap465");
__attribute__((naked, used, visibility("default"), noinline))
int xsys_port_req_notif_trap465(uint32_t target, uint32_t name, int32_t msgid, uint32_t sync, uint32_t notify, uint32_t notifyPoly, uint32_t *out_prev) {
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"ldr r4, [sp, #16]\n\t"
		"ldr r5, [sp, #20]\n\t"
		"ldr r6, [sp, #24]\n\t"
		"mvn r12, #76\n\t"
		"svc #0x80\n\t"
		"pop {r4, r5, r6, pc}\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mk_timer_arm_leeway465(uint32_t name, uint64_t flags, uint64_t expire, uint64_t leeway) {
	return lsys7_trap(-95 /* mk_timer_arm_leeway_trap */, name,
	                  (uint32_t)flags, (uint32_t)(flags >> 32),
	                  (uint32_t)expire, (uint32_t)(expire >> 32),
	                  (uint32_t)leeway, (uint32_t)(leeway >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_fdatasync465(int fd) {
	return lsys3e(187u /* SYS_fdatasync */, (uint32_t)fd, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fsgetpath_ext465(char *buf, uint32_t bufsz, const void *fsid, uint64_t objid, uint32_t opts) {
	return lsys7e(217u /* SYS_fsgetpath_ext */, (uint32_t)buf, bufsz, (uint32_t)fsid,
	              (uint32_t)objid, (uint32_t)(objid >> 32), opts, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_pressure_monitor465(int wait_p, uint32_t nsecs, uint32_t *out_reclaimed) {
	return lsys3e(296u /* SYS_vm_pressure_monitor */, (uint32_t)wait_p, nsecs, (uint32_t)out_reclaimed);
}

__attribute__((used, visibility("default"), noinline))
int xsys_process_policy465(int scope, int action, int policy, int subtype, void *attrp, int pid, uint64_t tid) {
	return lsys10e(323u /* SYS_process_policy */, (uint32_t)scope, (uint32_t)action, (uint32_t)policy,
	               (uint32_t)subtype, (uint32_t)attrp, (uint32_t)pid,
	               (uint32_t)tid, (uint32_t)(tid >> 32), 0u, 0u);
}

uint64_t xsys_memstat_avail465(void) __asm__("_xsys_memstat_avail465");
__attribute__((naked, used, visibility("default"), noinline))
uint64_t xsys_memstat_avail465(void) {
	__asm__ volatile(
		"movw r12, #534\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"1:\n\t"
		"bx lr\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ulock_wait2_465(uint32_t op, void *addr, uint64_t val, uint64_t timeout_ns, uint64_t val2) {
	return lsys10e(544u /* SYS_ulock_wait2 */, op, (uint32_t)addr,
	               (uint32_t)val, (uint32_t)(val >> 32),
	               (uint32_t)timeout_ns, (uint32_t)(timeout_ns >> 32),
	               (uint32_t)val2, (uint32_t)(val2 >> 32), 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ulock_wake465(uint32_t op, void *addr, uint64_t wake_val) {
	return lsys7e(516u /* SYS_ulock_wake */, op, (uint32_t)addr,
	              (uint32_t)wake_val, (uint32_t)(wake_val >> 32), 0u, 0u, 0u);
}

/* === Milestone #466: Mach Fast Traps (-11,-15,-16,-19,-20,-22,-23,-40,-41,-42,-61) & BSD Syscalls (216,221,294,331,333,416,455,531) === */
__attribute__((used, visibility("default"), noinline))
int xsys_vm_purgable_ctl_trap466(uint32_t target, uint32_t address, int control, int *state) {
	return lsys7_trap(-11 /* _kernelrpc_mach_vm_purgable_control_trap */, target, address, (uint32_t)control, (uint32_t)state, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_map_trap466(uint32_t target, uint32_t *inout_addr, uint32_t size, uint32_t mask, int flags, int cur_prot) {
	return lsys7_trap(-15 /* _kernelrpc_mach_vm_map_trap */, target, (uint32_t)inout_addr, size, mask, (uint32_t)flags, (uint32_t)cur_prot, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_alloc_trap466(uint32_t target, uint32_t right, uint32_t *out_name) {
	return lsys7_trap(-16 /* _kernelrpc_mach_port_allocate_trap */, target, right, (uint32_t)out_name, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_mod_refs_trap466(uint32_t target, uint32_t name, uint32_t right, int32_t delta) {
	return lsys7_trap(-19 /* _kernelrpc_mach_port_mod_refs_trap */, target, name, right, (uint32_t)delta, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_move_member_trap466(uint32_t target, uint32_t member, uint32_t after) {
	return lsys7_trap(-20 /* _kernelrpc_mach_port_move_member_trap */, target, member, after, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_insert_member_trap466(uint32_t target, uint32_t name, uint32_t pset) {
	return lsys7_trap(-22 /* _kernelrpc_mach_port_insert_member_trap */, target, name, pset, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_extract_member_trap466(uint32_t target, uint32_t name, uint32_t pset) {
	return lsys7_trap(-23 /* _kernelrpc_mach_port_extract_member_trap */, target, name, pset, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_get_attr_trap466(uint32_t target, uint32_t name, int flavor, void *info, uint32_t *inout_cnt) {
	return lsys7_trap(-40 /* _kernelrpc_mach_port_get_attributes_trap */, target, name, (uint32_t)flavor, (uint32_t)info, (uint32_t)inout_cnt, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_guard_trap466(uint32_t target, uint32_t name, uint64_t guard, uint32_t strict) {
	return lsys7_trap(-41 /* _kernelrpc_mach_port_guard_trap */, target, name, (uint32_t)guard, (uint32_t)(guard >> 32), strict, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_unguard_trap466(uint32_t target, uint32_t name, uint64_t guard) {
	return lsys7_trap(-42 /* _kernelrpc_mach_port_unguard_trap */, target, name, (uint32_t)guard, (uint32_t)(guard >> 32), 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_thread_switch_trap466(uint32_t thread_name, int option, uint32_t option_time) {
	return lsys7_trap(-61 /* thread_switch */, thread_name, (uint32_t)option, option_time, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_open_dprotected_np466(const char *path, int flags, int dpclass, int dpflags, int mode) {
	return lsys7e(216u /* SYS_open_dprotected_np */, (uint32_t)path, (uint32_t)flags, (uint32_t)dpclass, (uint32_t)dpflags, (uint32_t)mode, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setattrlist466(const char *path, const void *alist, const void *abuf, uint32_t bsz, uint32_t opts) {
	return lsys7e(221u /* SYS_setattrlist */, (uint32_t)path, (uint32_t)alist, (uint32_t)abuf, bsz, opts, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shared_region_check466(void *start_addr) {
	return lsys3e(294u /* SYS_shared_region_check_np */, (uint32_t)start_addr, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_disable_threadsignal466(int val) {
	return lsys3e(331u /* SYS___disable_threadsignal */, (uint32_t)val, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pthread_canceled466(int action) {
	return lsys3e(333u /* SYS___pthread_canceled */, (uint32_t)action, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_waitid_nocancel466(int idtype, uint32_t id, void *infop, int options) {
	return lsys7e(416u /* SYS_waitid_nocancel */, (uint32_t)idtype, id, (uint32_t)infop, (uint32_t)options, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vfs_purge466(void) {
	return lsys3e(455u /* SYS_vfs_purge */, 0u, 0u, 0u);
}

uint64_t xsys_mach_bridge_rtime466(uint64_t local_ts) __asm__("_xsys_mach_bridge_rtime466");
__attribute__((naked, used, visibility("default"), noinline))
uint64_t xsys_mach_bridge_rtime466(uint64_t local_ts) {
	__asm__ volatile(
		"movw r12, #531\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"mvn r1, #0\n\t"
		"1:\n\t"
		"bx lr\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_seteuid466(uint32_t euid) {
	return lsys3e(183 /* SYS_seteuid */, euid, 0u, 0u);
}

/* === Milestone #467: Mach Fast Traps (-10,-12,-13,-14,-21,-60,-96) & BSD Syscalls (18,33,41,120,121,124,153,154,157,158,199,338,339,372,400,469,482) === */
__attribute__((used, visibility("default"), noinline))
int xsys_vm_alloc_trap467(uint32_t target, uint32_t *inout_addr, uint32_t size, int flags) {
	return lsys7_trap(-10 /* _kernelrpc_mach_vm_allocate_trap */, target, (uint32_t)inout_addr, size, (uint32_t)flags, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_dealloc_trap467(uint32_t target, uint32_t addr, uint32_t size) {
	return lsys7_trap(-12 /* _kernelrpc_mach_vm_deallocate_trap */, target, addr, size, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_dyld_notify_get_trap467(uint32_t *names_buf, uint32_t *inout_cnt) {
	return lsys7_trap(-13 /* task_dyld_process_info_notify_get_trap */, (uint32_t)names_buf, (uint32_t)inout_cnt, 0u, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_vm_protect_trap467(uint32_t target, uint32_t addr, uint32_t size, int set_max, int new_prot) {
	return lsys7_trap(-14 /* _kernelrpc_mach_vm_protect_trap */, target, addr, size, (uint32_t)set_max, (uint32_t)new_prot, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_insert_right_trap467(uint32_t target, uint32_t name, uint32_t poly, uint32_t poly_type) {
	return lsys7_trap(-21 /* _kernelrpc_mach_port_insert_right_trap */, target, name, poly, poly_type, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_swtch_trap467(void) {
	return lsys7_trap(-60 /* swtch */, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_dbg_ctl_port_for_pid467(uint32_t target_tport, int pid, uint32_t *out_port) {
	return lsys7_trap(-96 /* debug_control_port_for_pid */, target_tport, (uint32_t)pid, (uint32_t)out_port, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getfsstat467(void *buf, int bufsz, int flags) {
	return lsys3e(18u /* SYS_getfsstat */, (uint32_t)buf, (uint32_t)bufsz, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_access467(const char *path, int flags) {
	return lsys3e(33u /* SYS_access */, (uint32_t)path, (uint32_t)flags, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_dup467(int fd) {
	return lsys3e(41u /* SYS_dup */, (uint32_t)fd, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_readv467(int fd, const void *iov, uint32_t iovcnt) {
	return lsys3e(120u /* SYS_readv */, (uint32_t)fd, (uint32_t)iov, iovcnt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_writev467(int fd, const void *iov, uint32_t iovcnt) {
	return lsys3e(121u /* SYS_writev */, (uint32_t)fd, (uint32_t)iov, iovcnt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fchmod467(int fd, int mode) {
	return lsys3e(124u /* SYS_fchmod */, (uint32_t)fd, (uint32_t)mode, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pread467(int fd, void *buf, uint32_t nbyte, uint64_t off) {
	/* 32-bit armv7k AAPCS struct pread_args: r0=fd, r1=buf, r2=nbyte, r3=pad, r4:r5=offset */
	return lsys7e(153u /* SYS_pread */, (uint32_t)fd, (uint32_t)buf, nbyte, 0u, (uint32_t)off, (uint32_t)(off >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pwrite467(int fd, const void *buf, uint32_t nbyte, uint64_t off) {
	/* 32-bit armv7k AAPCS struct pwrite_args: r0=fd, r1=buf, r2=nbyte, r3=pad, r4:r5=offset */
	return lsys7e(154u /* SYS_pwrite */, (uint32_t)fd, (uint32_t)buf, nbyte, 0u, (uint32_t)off, (uint32_t)(off >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_statfs467(const char *path, void *buf) {
	return lsys3e(157u /* SYS_statfs */, (uint32_t)path, (uint32_t)buf, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstatfs467(int fd, void *buf) {
	return lsys3e(158u /* SYS_fstatfs */, (uint32_t)fd, (uint32_t)buf, 0u);
}

long long xsys_lseek467(int fd, long long off, int whence) __asm__("_xsys_lseek467");
__attribute__((naked, used, visibility("default"), noinline))
long long xsys_lseek467(int fd, long long off, int whence) {
	/* Caller (armv7 apcs-gnu): r0=fd, r1:r2=off, r3=whence -> Kernel AAPCS struct lseek_args: r0=fd, r1=pad, r2:r3=off, r4=whence */
	__asm__ volatile(
		"push {r4, lr}\n\t"
		"mov r4, r3\n\t"
		"mov r3, r2\n\t"
		"mov r2, r1\n\t"
		"mov r1, #0\n\t"
		"movw r12, #199\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsbs r0, r0, #0\n\t"
		"mvn r1, #0\n\t"
		"1:\n\t"
		"pop {r4, pc}\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_stat64_467(const char *path, void *ub) {
	return lsys3e(338u /* SYS_stat64 */, (uint32_t)path, (uint32_t)ub, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstat64_467(int fd, void *ub) {
	return lsys3e(339u /* SYS_fstat64 */, (uint32_t)fd, (uint32_t)ub, 0u);
}

uint64_t xsys_thread_selfid467(void) __asm__("_xsys_thread_selfid467");
__attribute__((naked, used, visibility("default"), noinline))
uint64_t xsys_thread_selfid467(void) {
	__asm__ volatile(
		"movw r12, #372\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"1:\n\t"
		"bx lr\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_wait4_nocancel467(int pid, int *status, int opts, void *rusage) {
	return lsys7e(400u /* SYS_wait4_nocancel */, (uint32_t)pid, (uint32_t)status, (uint32_t)opts, (uint32_t)rusage, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstatat467(int dfd, const char *path, void *ub, int flag) {
	return lsys7e(470u /* SYS_fstatat64 */, (uint32_t)dfd, (uint32_t)path, (uint32_t)ub, (uint32_t)flag, 0u, 0u, 0u);
}

uint64_t xsys_thread_selfusage467(void) __asm__("_xsys_thread_selfusage467");
__attribute__((naked, used, visibility("default"), noinline))
uint64_t xsys_thread_selfusage467(void) {
	__asm__ volatile(
		"movw r12, #482\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"1:\n\t"
		"bx lr\n\t"
	);
}

/* === Milestone #468: Mach Traps (-32,-58,-88) & BSD Syscalls (177..179,196,218,277,278,282,283,292,329,340..343,353,354,364,396..399,406,408,411,412,414,415,423,428,429,552) === */
int xsys_mach_msg_overwrite468(void *send_msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t pri, void *rcv_msg) __asm__("_xsys_mach_msg_overwrite468");
__attribute__((naked, used, visibility("default"), noinline))
int xsys_mach_msg_overwrite468(void *send_msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t pri, void *rcv_msg) {
	/* locore.s passes &arm_saved_state32->r[0] directly to mach_msg_overwrite_trap: r0..r6 = args 0..6, r7 = rcv_msg */
	__asm__ volatile(
		"push {r4, r5, r6, r7, lr}\n\t"
		"ldr r4, [sp, #20]\n\t"
		"ldr r5, [sp, #24]\n\t"
		"ldr r6, [sp, #28]\n\t"
		"ldr r7, [sp, #32]\n\t"
		"mvn r12, #31\n\t"
		"svc #0x80\n\t"
		"pop {r4, r5, r6, r7, pc}\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pfz_exit468(void) {
	return lsys7_trap(-58 /* pfz_exit */, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_exclaves_ctl_trap468(uint32_t port, uint32_t op_flags, uint32_t id_lo, uint32_t id_hi, uint32_t buf, uint32_t sz) {
	return lsys7_trap(-88 /* _exclaves_ctl_trap */, port, op_flags, id_lo, id_hi, buf, sz, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_kdebug_typefilter468(uint32_t *out_addr, uint32_t *out_size) {
	return lsys3e(177u /* SYS_kdebug_typefilter */, (uint32_t)out_addr, (uint32_t)out_size, 0u);
}

uint64_t xsys_kdebug_trace_string468(uint32_t debugid, uint64_t str_id, const char *str) __asm__("_xsys_kdebug_trace_string468");
__attribute__((naked, used, visibility("default"), noinline))
uint64_t xsys_kdebug_trace_string468(uint32_t debugid, uint64_t str_id, const char *str) {
	/* Caller (armv7 apcs-gnu): r0=debugid, r1:r2=str_id, r3=str -> Kernel AAPCS struct: r0=debugid, r1=pad, r2:r3=str_id, r4=str */
	__asm__ volatile(
		"push {r4, lr}\n\t"
		"mov r4, r3\n\t"
		"mov r3, r2\n\t"
		"mov r2, r1\n\t"
		"mov r1, #0\n\t"
		"movw r12, #178\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"mvn r1, #0\n\t"
		"1:\n\t"
		"pop {r4, pc}\n\t"
	);
}

int xsys_kdebug_trace64_468(uint32_t code, uint32_t a1_lo, uint32_t a1_hi, uint32_t a2_lo, uint32_t a2_hi, uint32_t a3_lo, uint32_t a4_lo) __asm__("_xsys_kdebug_trace64_468");
__attribute__((naked, used, visibility("default"), noinline))
int xsys_kdebug_trace64_468(uint32_t code, uint32_t a1_lo, uint32_t a1_hi, uint32_t a2_lo, uint32_t a2_hi, uint32_t a3_lo, uint32_t a4_lo) {
	/* sy_arg_bytes = 36: r0=code, r1=0(pad), r2:r3=a1, r4:r5=a2, r6=a3_lo, [user_sp+28]=0(a3_hi), [user_sp+32]=a4_lo */
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"sub sp, sp, #40\n\t"
		"mov r4, r3\n\t"
		"ldr r5, [sp, #56]\n\t"
		"ldr r6, [sp, #60]\n\t"
		"ldr r12, [sp, #64]\n\t"
		"mov r3, r2\n\t"
		"mov r2, r1\n\t"
		"mov r1, #0\n\t"
		"str r1, [sp, #28]\n\t"
		"str r12, [sp, #32]\n\t"
		"movw r12, #179\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #40\n\t"
		"pop {r4, r5, r6, pc}\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getdirentries468(int fd, void *buf, uint32_t cnt, int32_t *basep) {
	return lsys7e(196u /* SYS_getdirentries */, (uint32_t)fd, (uint32_t)buf, cnt, (uint32_t)basep, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_openat_dprot468(int dfd, const char *path, int flags, int dpclass, int dpflags, int mode, int authfd) {
	return lsys7e(218u /* SYS_openat_dprotected_np */, (uint32_t)dfd, (uint32_t)path, (uint32_t)flags, (uint32_t)dpclass, (uint32_t)dpflags, (uint32_t)mode, (uint32_t)authfd);
}

__attribute__((used, visibility("default"), noinline))
int xsys_open_ext468(const char *path, int flags, uint32_t uid, uint32_t gid, int mode, void *xsec) {
	return lsys7e(277u /* SYS_open_extended */, (uint32_t)path, (uint32_t)flags, uid, gid, (uint32_t)mode, (uint32_t)xsec, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_umask_ext468(int newmask, void *xsec) {
	return lsys3e(278u /* SYS_umask_extended */, (uint32_t)newmask, (uint32_t)xsec, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_chmod_ext468(const char *path, uint32_t uid, uint32_t gid, int mode, void *xsec) {
	return lsys7e(282u /* SYS_chmod_extended */, (uint32_t)path, uid, gid, (uint32_t)mode, (uint32_t)xsec, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fchmod_ext468(int fd, uint32_t uid, uint32_t gid, int mode, void *xsec) {
	return lsys7e(283u /* SYS_fchmod_extended */, (uint32_t)fd, uid, gid, (uint32_t)mode, (uint32_t)xsec, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mkdir_ext468(const char *path, uint32_t uid, uint32_t gid, int mode, void *xsec) {
	return lsys7e(292u /* SYS_mkdir_extended */, (uint32_t)path, uid, gid, (uint32_t)mode, (uint32_t)xsec, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pthread_sigmask468(int how, const uint32_t *set, uint32_t *oset) {
	return lsys3e(329u /* SYS___pthread_sigmask */, (uint32_t)how, (uint32_t)set, (uint32_t)oset);
}

__attribute__((used, visibility("default"), noinline))
int xsys_lstat64_468(const char *path, void *ub) {
	return lsys3e(340u /* SYS_lstat64 */, (uint32_t)path, (uint32_t)ub, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_stat64_ext468(const char *path, void *ub, void *xsec, uint32_t *xsec_sz) {
	return lsys7e(341u /* SYS_stat64_extended */, (uint32_t)path, (uint32_t)ub, (uint32_t)xsec, (uint32_t)xsec_sz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_lstat64_ext468(const char *path, void *ub, void *xsec, uint32_t *xsec_sz) {
	return lsys7e(342u /* SYS_lstat64_extended */, (uint32_t)path, (uint32_t)ub, (uint32_t)xsec, (uint32_t)xsec_sz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstat64_ext468(int fd, void *ub, void *xsec, uint32_t *xsec_sz) {
	return lsys7e(343u /* SYS_fstat64_extended */, (uint32_t)fd, (uint32_t)ub, (uint32_t)xsec, (uint32_t)xsec_sz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getauid468(uint32_t *out_auid) {
	return lsys3e(353u /* SYS_getauid */, (uint32_t)out_auid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setauid468(const uint32_t *in_auid) {
	return lsys3e(354u /* SYS_setauid */, (uint32_t)in_auid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_lchown468(const char *path, uint32_t uid, uint32_t gid) {
	return lsys3e(364u /* SYS_lchown */, (uint32_t)path, uid, gid);
}

__attribute__((used, visibility("default"), noinline))
int xsys_read_nc468(int fd, void *buf, uint32_t nbyte) {
	return lsys3e(396u /* SYS_read_nocancel */, (uint32_t)fd, (uint32_t)buf, nbyte);
}

__attribute__((used, visibility("default"), noinline))
int xsys_write_nc468(int fd, const void *buf, uint32_t nbyte) {
	return lsys3e(397u /* SYS_write_nocancel */, (uint32_t)fd, (uint32_t)buf, nbyte);
}

__attribute__((used, visibility("default"), noinline))
int xsys_open_nc468(const char *path, int flags, int mode) {
	return lsys3e(398u /* SYS_open_nocancel */, (uint32_t)path, (uint32_t)flags, (uint32_t)mode);
}

__attribute__((used, visibility("default"), noinline))
int xsys_close_nc468(int fd) {
	return lsys3e(399u /* SYS_close_nocancel */, (uint32_t)fd, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fcntl_nc468(int fd, int cmd, uint32_t arg) {
	return lsys3e(406u /* SYS_fcntl_nocancel */, (uint32_t)fd, (uint32_t)cmd, arg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fsync_nc468(int fd) {
	return lsys3e(408u /* SYS_fsync_nocancel */, (uint32_t)fd, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_readv_nc468(int fd, const void *iov, uint32_t iovcnt) {
	return lsys3e(411u /* SYS_readv_nocancel */, (uint32_t)fd, (uint32_t)iov, iovcnt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_writev_nc468(int fd, const void *iov, uint32_t iovcnt) {
	return lsys3e(412u /* SYS_writev_nocancel */, (uint32_t)fd, (uint32_t)iov, iovcnt);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pread_nc468(int fd, void *buf, uint32_t nbyte, uint64_t off) {
	return lsys7e(414u /* SYS_pread_nocancel */, (uint32_t)fd, (uint32_t)buf, nbyte, 0u, (uint32_t)off, (uint32_t)(off >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pwrite_nc468(int fd, const void *buf, uint32_t nbyte, uint64_t off) {
	return lsys7e(415u /* SYS_pwrite_nocancel */, (uint32_t)fd, (uint32_t)buf, nbyte, 0u, (uint32_t)off, (uint32_t)(off >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_semwait_sig_nc468(uint32_t csem, uint32_t msem, int timeout, int rel, uint64_t tv_sec, int32_t tv_nsec) {
	return lsys7e(423u /* SYS___semwait_signal_nocancel */, csem, msem, (uint32_t)timeout, (uint32_t)rel, (uint32_t)tv_sec, (uint32_t)(tv_sec >> 32), (uint32_t)tv_nsec);
}

__attribute__((used, visibility("default"), noinline))
uint32_t xsys_audit_session_self468(void) {
	return (uint32_t)lsys3e(428u /* SYS_audit_session_self */, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_audit_session_join468(uint32_t port) {
	return lsys3e(429u /* SYS_audit_session_join */, port, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_record_system_event468(uint32_t type, uint32_t subsys, const char *evt, const char *payload) {
	return lsys7e(552u /* SYS_record_system_event */, type, subsys, (uint32_t)evt, (uint32_t)payload, 0u, 0u, 0u);
}

/* === Milestone #469: Mach Port Notification Trap (-77), Classic 32-Bit stat/access_extended/pipe/mknod & SAE connectx/nocancel Suite === */
int xsys_mach_port_req_notif469(uint32_t target, uint32_t name, int32_t msgid, uint32_t sync, uint32_t notify, uint32_t poly, uint32_t *prev) __asm__("_xsys_mach_port_req_notif469");
__attribute__((naked, used, visibility("default"), noinline))
int xsys_mach_port_req_notif469(uint32_t target, uint32_t name, int32_t msgid, uint32_t sync, uint32_t notify, uint32_t poly, uint32_t *prev) {
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"ldr r4, [sp, #16]\n\t"
		"ldr r5, [sp, #20]\n\t"
		"ldr r6, [sp, #24]\n\t"
		"mvn r12, #76\n\t"
		"svc #0x80\n\t"
		"pop {r4, r5, r6, pc}\n\t"
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_timebase_info_trap469(void *out_info) {
	return (int)lsys1(-89 /* mach_timebase_info_trap */, (uint32_t)out_info);
}

__attribute__((used, visibility("default"), noinline))
int xsys_thread_switch_trap469(uint32_t thread_name, int option, uint32_t option_time) {
	return (int)lsys3(-61 /* thread_switch */, thread_name, (uint32_t)option, option_time);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pipe469(int *fds) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 42;
	int32_t err = 0;
	__asm__ volatile(
		"svc #0x80; "
		"mov %0, #0; "
		"bcc 1f; "
		"rsb %0, r0, #0; "
		"1:; "
		: "=&r"(err), "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	if (err != 0) return (int)err;
	fds[0] = (int)r0;
	fds[1] = (int)r1;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_mknod469(const char *path, int mode, int dev) {
	return lsys3e(14u /* SYS_mknod */, (uint32_t)path, (uint32_t)mode, (uint32_t)dev);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mknodat469(int fd, const char *path, int mode, int dev) {
	return lsys7e(554u /* SYS_mknodat */, (uint32_t)fd, (uint32_t)path, (uint32_t)mode, (uint32_t)dev, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mkfifo_ext469(const char *path, uint32_t uid, uint32_t gid, int mode, const void *xsec) {
	return lsys7e(291u /* SYS_mkfifo_extended */, (uint32_t)path, uid, gid, (uint32_t)mode, (uint32_t)xsec, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setegid469(uint32_t egid) {
	return lsys3e(182u /* SYS_setegid */, egid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_stat32_469(const char *path, void *ub) {
	return lsys3e(188u /* SYS_stat */, (uint32_t)path, (uint32_t)ub, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstat32_469(int fd, void *ub) {
	return lsys3e(189u /* SYS_fstat */, (uint32_t)fd, (uint32_t)ub, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_lstat32_469(const char *path, void *ub) {
	return lsys3e(190u /* SYS_lstat */, (uint32_t)path, (uint32_t)ub, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstatat32_469(int fd, const char *path, void *ub, int flag) {
	return lsys7e(469u /* SYS_fstatat */, (uint32_t)fd, (uint32_t)path, (uint32_t)ub, (uint32_t)flag, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_stat_ext469(const char *path, void *ub, void *xsec, uint32_t *xsz) {
	return lsys7e(279u /* SYS_stat_extended */, (uint32_t)path, (uint32_t)ub, (uint32_t)xsec, (uint32_t)xsz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_lstat_ext469(const char *path, void *ub, void *xsec, uint32_t *xsz) {
	return lsys7e(280u /* SYS_lstat_extended */, (uint32_t)path, (uint32_t)ub, (uint32_t)xsec, (uint32_t)xsz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fstat_ext469(int fd, void *ub, void *xsec, uint32_t *xsz) {
	return lsys7e(281u /* SYS_fstat_extended */, (uint32_t)fd, (uint32_t)ub, (uint32_t)xsec, (uint32_t)xsz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_access_ext469(const void *entries, uint32_t sz, int *results, uint32_t uid) {
	return lsys7e(284u /* SYS_access_extended */, (uint32_t)entries, sz, (uint32_t)results, uid, 0u, 0u, 0u);
}

int xsys_connectx469(int s, const void *ep, uint32_t associd, uint32_t flags, const void *iov, uint32_t iovcnt, uint32_t *len, uint32_t *connid) __asm__("_xsys_connectx469");
__attribute__((naked, used, visibility("default"), noinline))
int xsys_connectx469(int s, const void *ep, uint32_t associd, uint32_t flags, const void *iov, uint32_t iovcnt, uint32_t *len, uint32_t *connid) {
	/* sy_arg_bytes = 32: r0..r6 + [user_sp+28] = connid */
	__asm__ volatile(
		"push {r4, r5, r6, lr}; "
		"sub sp, sp, #32; "
		"ldr r4, [sp, #48]; "
		"ldr r5, [sp, #52]; "
		"ldr r6, [sp, #56]; "
		"ldr r12, [sp, #60]; "
		"str r12, [sp, #28]; "
		"movw r12, #447; "
		"svc #0x80; "
		"bcc 1f; "
		"rsb r0, r0, #0; "
		"1:; "
		"add sp, sp, #32; "
		"pop {r4, r5, r6, pc}; "
	);
}

__attribute__((used, visibility("default"), noinline))
int xsys_disconnectx469(int s, uint32_t aid, uint32_t cid) {
	return lsys3e(448u /* SYS_disconnectx */, (uint32_t)s, aid, cid);
}

__attribute__((used, visibility("default"), noinline))
int xsys_peeloff469(int s, uint32_t aid) {
	return lsys3e(449u /* SYS_peeloff */, (uint32_t)s, aid, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pselect_nc469(int nd, void *in, void *ou, void *ex, const void *ts, const void *mask) {
	return lsys7e(395u /* SYS_pselect_nocancel */, (uint32_t)nd, (uint32_t)in, (uint32_t)ou, (uint32_t)ex, (uint32_t)ts, (uint32_t)mask, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_recvmsg_nc469(int s, void *msg, int flags) {
	return lsys3e(401u /* SYS_recvmsg_nocancel */, (uint32_t)s, (uint32_t)msg, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendmsg_nc469(int s, const void *msg, int flags) {
	return lsys3e(402u /* SYS_sendmsg_nocancel */, (uint32_t)s, (uint32_t)msg, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_recvfrom_nc469(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen) {
	return lsys7e(403u /* SYS_recvfrom_nocancel */, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, (uint32_t)from, (uint32_t)fromlen, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_accept_nc469(int s, void *name, uint32_t *namelen) {
	return lsys3e(404u /* SYS_accept_nocancel */, (uint32_t)s, (uint32_t)name, (uint32_t)namelen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msync_nc469(void *addr, uint32_t len, int flags) {
	return lsys3e(405u /* SYS_msync_nocancel */, (uint32_t)addr, len, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_select_nc469(int nd, void *in, void *ou, void *ex, void *tv) {
	return lsys7e(407u /* SYS_select_nocancel */, (uint32_t)nd, (uint32_t)in, (uint32_t)ou, (uint32_t)ex, (uint32_t)tv, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_connect_nc469(int s, const void *name, uint32_t namelen) {
	return lsys3e(409u /* SYS_connect_nocancel */, (uint32_t)s, (uint32_t)name, namelen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendto_nc469(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen) {
	return lsys7e(413u /* SYS_sendto_nocancel */, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, (uint32_t)to, tolen, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_poll_nc469(void *fds, uint32_t nfds, int timeout) {
	return lsys3e(417u /* SYS_poll_nocancel */, (uint32_t)fds, nfds, (uint32_t)timeout);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgsnd_nc469(int msqid, const void *msgp, uint32_t msgsz, int msgflg) {
	return lsys7e(418u /* SYS_msgsnd_nocancel */, (uint32_t)msqid, (uint32_t)msgp, msgsz, (uint32_t)msgflg, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgrcv_nc469(int msqid, void *msgp, uint32_t msgsz, int32_t msgtyp, int msgflg) {
	return lsys7e(419u /* SYS_msgrcv_nocancel */, (uint32_t)msqid, (uint32_t)msgp, msgsz, (uint32_t)msgtyp, (uint32_t)msgflg, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sigwait_nc469(const uint32_t *set, int *sig) {
	return lsys3e(422u /* SYS___sigwait_nocancel */, (uint32_t)set, (uint32_t)sig, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pthread_kill469(uint32_t thr_port, int sig) {
	return lsys3e(328u /* SYS___pthread_kill */, thr_port, (uint32_t)sig, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_alloc469(uint32_t task, uint32_t right, uint32_t *out_name) {
	return (int)lsys3(-16, task, right, (uint32_t)out_name);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_insert_right469(uint32_t task, uint32_t name, uint32_t poly, uint32_t poly_type) {
	return (int)lsys5_trap(-21, task, name, poly, poly_type, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_mod_refs469(uint32_t task, uint32_t name, uint32_t right, int32_t delta) {
	return (int)lsys5_trap(-19, task, name, right, (uint32_t)delta, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_symlink469(const char *target, const char *linkpath) {
	return lsys3e(57u /* SYS_symlink */, (uint32_t)target, (uint32_t)linkpath, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sigmask469(int how, const uint32_t *set, uint32_t *oset) {
	return lsys3e(329u /* SYS___pthread_sigmask */, (uint32_t)how, (uint32_t)set, (uint32_t)oset);
}

/* === Milestone #470: SysV Multiplexers (251..253), shm_unlink (267), Classic kevent (363), dup2 (90), Carbon delete (226), Credentials/Clock (23/181/140), Async I/O Control (313/316/421) & sigsuspend_nocancel (410) === */
__attribute__((used, visibility("default"), noinline))
int xsys_kqueue470(void) {
	return lsys3e(362u /* SYS_kqueue */, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_kevent470(int kq, const void *changelist, int nchanges, void *eventlist, int nevents, const void *timeout) {
	return lsys7e(363u /* SYS_kevent */, (uint32_t)kq, (uint32_t)changelist, (uint32_t)nchanges, (uint32_t)eventlist, (uint32_t)nevents, (uint32_t)timeout, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shmsys470(uint32_t which, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t *out_r0) {
	register uint32_t r0 __asm__("r0") = which;
	register uint32_t r1 __asm__("r1") = a2;
	register uint32_t r2 __asm__("r2") = a3;
	register uint32_t r3 __asm__("r3") = a4;
	register int32_t r12 __asm__("r12") = 253 /* SYS_shmsys */;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov %1, r0\n\t"
		"mov r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(err), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12)
		:
		: "memory", "cc"
	);
	if (err != 0u) return -(int)err;
	if (out_r0) *out_r0 = r0;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_semsys470(uint32_t which, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	return lsys7e(251u /* SYS_semsys */, which, a2, a3, a4, a5, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_msgsys470(uint32_t which, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	return lsys7e(252u /* SYS_msgsys */, which, a2, a3, a4, a5, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shm_open470(const char *name, int oflag, int mode) {
	return lsys3e(266u /* SYS_shm_open */, (uint32_t)name, (uint32_t)oflag, (uint32_t)mode);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shm_unlink470(const char *name) {
	return lsys3e(267u /* SYS_shm_unlink */, (uint32_t)name, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_dup2_470(int from, int to) {
	return lsys3e(90u /* SYS_dup2 */, (uint32_t)from, (uint32_t)to, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_delete470(const char *path) {
	return lsys3e(226u /* SYS_delete */, (uint32_t)path, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setuid470(uint32_t uid) {
	return lsys3e(23u /* SYS_setuid */, uid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setgid470(uint32_t gid) {
	return lsys3e(181u /* SYS_setgid */, gid, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_adjtime470(const void *delta, void *olddelta) {
	return lsys3e(140u /* SYS_adjtime */, (uint32_t)delta, (uint32_t)olddelta, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_aio_fsync470(int op, void *aiocbp) {
	return lsys3e(313u /* SYS_aio_fsync */, (uint32_t)op, (uint32_t)aiocbp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_aio_cancel470(int fd, void *aiocbp) {
	return lsys3e(316u /* SYS_aio_cancel */, (uint32_t)fd, (uint32_t)aiocbp, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_aio_suspend_nc470(const void *list, int nent, const void *timeoutp) {
	return lsys3e(421u /* SYS_aio_suspend_nocancel */, (uint32_t)list, (uint32_t)nent, (uint32_t)timeoutp);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sigsuspend_nc470(uint32_t mask) {
	return lsys3e(410u /* SYS_sigsuspend_nocancel */, mask, 0u, 0u);
}

/* === Milestone #471: Apple Skywalk Nexus & Channel Suite (503..514), Full psynch R/W & CV (297..300/309/312), Pthread MarkCancel/SemWait (332/334), Coalition Ledger (532), Revoke/Usrctl/Telemetry (56/445/451) === */
__attribute__((used, visibility("default"), noinline))
int xsys_nexus_open471(void *init, uint32_t init_len) {
	return lsys3e(503u /* SYS___nexus_open */, (uint32_t)init, init_len, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_nexus_register471(int ctl, const void *reg, uint32_t reg_len, void *prov_uuid, uint32_t prov_uuid_len) {
	return lsys7e(504u /* SYS___nexus_register */, (uint32_t)ctl, (uint32_t)reg, reg_len, (uint32_t)prov_uuid, prov_uuid_len, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_nexus_deregister471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len) {
	return lsys3e(505u /* SYS___nexus_deregister */, (uint32_t)ctl, (uint32_t)prov_uuid, prov_uuid_len);
}

__attribute__((used, visibility("default"), noinline))
int xsys_nexus_create471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len, void *nx_uuid, uint32_t nx_uuid_len) {
	return lsys7e(506u /* SYS___nexus_create */, (uint32_t)ctl, (uint32_t)prov_uuid, prov_uuid_len, (uint32_t)nx_uuid, nx_uuid_len, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_nexus_destroy471(int ctl, const void *nx_uuid, uint32_t nx_uuid_len) {
	return lsys3e(507u /* SYS___nexus_destroy */, (uint32_t)ctl, (uint32_t)nx_uuid, nx_uuid_len);
}

__attribute__((used, visibility("default"), noinline))
int xsys_nexus_get_opt471(int ctl, uint32_t opt, void *aoptval, uint32_t *aoptlen) {
	return lsys7e(508u /* SYS___nexus_get_opt */, (uint32_t)ctl, opt, (uint32_t)aoptval, (uint32_t)aoptlen, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_nexus_set_opt471(int ctl, uint32_t opt, const void *aoptval, uint32_t optlen) {
	return lsys7e(509u /* SYS___nexus_set_opt */, (uint32_t)ctl, opt, (uint32_t)aoptval, optlen, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_channel_open471(void *init, uint32_t init_len) {
	return lsys3e(510u /* SYS___channel_open */, (uint32_t)init, init_len, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_channel_get_info471(int c, void *cinfo, uint32_t cinfolen) {
	return lsys3e(511u /* SYS___channel_get_info */, (uint32_t)c, (uint32_t)cinfo, cinfolen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_channel_sync471(int c, int mode, uint32_t flags) {
	return lsys3e(512u /* SYS___channel_sync */, (uint32_t)c, (uint32_t)mode, flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_channel_get_opt471(int c, uint32_t opt, void *aoptval, uint32_t *aoptlen) {
	return lsys7e(513u /* SYS___channel_get_opt */, (uint32_t)c, opt, (uint32_t)aoptval, (uint32_t)aoptlen, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_channel_set_opt471(int c, uint32_t opt, const void *aoptval, uint32_t optlen) {
	return lsys7e(514u /* SYS___channel_set_opt */, (uint32_t)c, opt, (uint32_t)aoptval, optlen, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_longrdlock471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(297u /* SYS_psynch_rw_longrdlock */, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_yieldwrlock471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(298u /* SYS_psynch_rw_yieldwrlock */, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_downgrade471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(299u /* SYS_psynch_rw_downgrade */, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_upgrade471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(300u /* SYS_psynch_rw_upgrade */, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_rw_unlock2_471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags) {
	return lsys7e(309u /* SYS_psynch_rw_unlock2 */, (uint32_t)rw, lgen, ugen, wc, (uint32_t)flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_psynch_cvclrprepost471(const void *cv, uint32_t cvgen, uint32_t cvugen, uint32_t cvsgen, uint32_t prepocnt, uint32_t preposeq, uint32_t flags) {
	return lsys7e(312u /* SYS_psynch_cvclrprepost */, (uint32_t)cv, cvgen, cvugen, cvsgen, prepocnt, preposeq, flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pthread_markcancel471(uint32_t thread_port) {
	return lsys3e(332u /* SYS___pthread_markcancel */, thread_port, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_semwait_signal471(uint32_t csem, uint32_t msem, int timeout, int rel, uint64_t tv_sec, int32_t tv_nsec) {
	return lsys7e(334u /* SYS___semwait_signal */, csem, msem, (uint32_t)timeout, (uint32_t)rel, (uint32_t)tv_sec, (uint32_t)(tv_sec >> 32), (uint32_t)tv_nsec);
}

__attribute__((used, visibility("default"), noinline))
int xsys_coalition_ledger471(uint32_t op, const uint64_t *cid, void *buf, uint32_t *bufsz) {
	return lsys7e(532u /* SYS_coalition_ledger */, op, (uint32_t)cid, (uint32_t)buf, (uint32_t)bufsz, 0u, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_revoke471(const char *path) {
	return lsys3e(56u /* SYS_revoke */, (uint32_t)path, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_usrctl471(uint32_t flags) {
	return lsys3e(445u /* SYS_usrctl */, flags, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_telemetry471(uint32_t cmd, uint32_t arg_lo) {
	register uint32_t r0 __asm__("r0") = cmd;
	register uint32_t r1 __asm__("r1") = 0u;
	register uint32_t r2 __asm__("r2") = arg_lo;
	register uint32_t r3 __asm__("r3") = 0u;
	register uint32_t r4 __asm__("r4") = 0u;
	register uint32_t r5 __asm__("r5") = 0u;
	register uint32_t r6 __asm__("r6") = 0u;
	register int32_t r12 __asm__("r12") = 451;
	__asm__ volatile(
		"sub sp, sp, #64\n\t"
		"str r1, [sp, #28]\n\t"
		"str r1, [sp, #32]\n\t"
		"str r1, [sp, #36]\n\t"
		"str r1, [sp, #40]\n\t"
		"str r1, [sp, #44]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #64\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_alloc471(uint32_t task, uint32_t right, uint32_t *out_name) {
	return (int)lsys3(-16 /* mach_port_allocate_trap */, task, right, (uint32_t)out_name);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_insert471(uint32_t task, uint32_t name, uint32_t poly, uint32_t polyPoly) {
	return (int)lsys4_trap(-21 /* mach_port_insert_right_trap */, task, name, poly, polyPoly);
}

__attribute__((used, visibility("default"), noinline))
int xsys_port_mod_refs471(uint32_t task, uint32_t name, uint32_t right, int32_t delta) {
	return (int)lsys4_trap(-19 /* mach_port_mod_refs_trap */, task, name, right, (uint32_t)delta);
}

/* #472: +20 Brand-New BSD Syscall Wrappers (38,122,152,165,186,205,222,223,225,227,288,290,311,324,325,426,454,518,536,537 -> 401 BSD syscalls) */
__attribute__((used, visibility("default"), noinline))
int xsys_crossarch_trap472(uint32_t name) { return (int)lsys1e(38, name); }

__attribute__((used, visibility("default"), noinline))
int xsys_settimeofday472(const void *tv, const void *tz) { return (int)lsys2e(122, (uint32_t)tv, (uint32_t)tz); }

__attribute__((used, visibility("default"), noinline))
int xsys_setprivexec472(int flag) { return (int)lsys1e(152, (uint32_t)flag); }

__attribute__((used, visibility("default"), noinline))
int xsys_quotactl472(const char *path, int cmd, int uid, void *arg) {
	return (int)lsys4e(165, (uint32_t)path, (uint32_t)cmd, (uint32_t)uid, (uint32_t)arg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_thread_selfcounts472(uint32_t kind, void *buf, uint32_t size) {
	return (int)lsys3e(186, kind, (uint32_t)buf, size);
}

__attribute__((used, visibility("default"), noinline))
int xsys_undelete472(const char *path) { return (int)lsys1e(205, (uint32_t)path); }

__attribute__((used, visibility("default"), noinline))
int xsys_getdirentriesattr472(int fd, void *alist, void *buf, uint32_t bufsz, uint32_t *cnt, uint32_t *basep, uint32_t *newst, uint32_t opts) {
	register uint32_t r0 __asm__("r0") = (uint32_t)fd;
	register uint32_t r1 __asm__("r1") = (uint32_t)alist;
	register uint32_t r2 __asm__("r2") = (uint32_t)buf;
	register uint32_t r3 __asm__("r3") = bufsz;
	register uint32_t r4 __asm__("r4") = (uint32_t)cnt;
	register uint32_t r5 __asm__("r5") = (uint32_t)basep;
	register uint32_t r6 __asm__("r6") = (uint32_t)newst;
	register uint32_t r8 __asm__("r8") = opts;
	register int32_t r12 __asm__("r12") = 222;
	__asm__ volatile(
		"sub sp, sp, #48\n\t"
		"str r8, [sp, #28]\n\t"
		"mov r8, #0\n\t"
		"str r8, [sp, #32]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #48\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r8), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_exchangedata472(const char *p1, const char *p2, uint32_t opts) {
	return (int)lsys3e(223, (uint32_t)p1, (uint32_t)p2, opts);
}

__attribute__((used, visibility("default"), noinline))
int xsys_searchfs472(const char *path, void *sb, uint32_t *numm, uint32_t sc, uint32_t opts, void *st) {
	return (int)lsys6e(225, (uint32_t)path, (uint32_t)sb, (uint32_t)numm, sc, opts, (uint32_t)st);
}

__attribute__((used, visibility("default"), noinline))
int xsys_copyfile472(const char *from, const char *to, int mode, int flags) {
	return (int)lsys4e(227, (uint32_t)from, (uint32_t)to, (uint32_t)mode, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getsgroups472(uint32_t *setlen, void *guidset) {
	return (int)lsys2e(288, (uint32_t)setlen, (uint32_t)guidset);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getwgroups472(uint32_t *setlen, void *guidset) {
	return (int)lsys2e(290, (uint32_t)setlen, (uint32_t)guidset);
}

__attribute__((used, visibility("default"), noinline))
int xsys_settid_with_pid472(int pid, int assume) {
	return (int)lsys2e(311, (uint32_t)pid, (uint32_t)assume);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mlockall472(int how) { return (int)lsys1e(324, (uint32_t)how); }

__attribute__((used, visibility("default"), noinline))
int xsys_munlockall472(int how) { return (int)lsys1e(325, (uint32_t)how); }

__attribute__((used, visibility("default"), noinline))
int xsys_mac_getfsstat472(void *buf, int bufsz, void *mac, int macsz, int flags) {
	return (int)lsys5e(426, (uint32_t)buf, (uint32_t)bufsz, (uint32_t)mac, (uint32_t)macsz, (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_system_override472(uint64_t timeout, uint64_t flags) {
	return (int)lsys4e(454, (uint32_t)(timeout & 0xffffffffull), (uint32_t)(timeout >> 32), (uint32_t)(flags & 0xffffffffull), (uint32_t)(flags >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_fs_snapshot472(uint32_t op, int dirfd, const char *n1, const char *n2, void *data, uint32_t flags) {
	return (int)lsys6e(518, op, (uint32_t)dirfd, (uint32_t)n1, (uint32_t)n2, (uint32_t)data, flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shared_region_map2_472(uint32_t fcnt, const void *files, uint32_t mcnt, const void *maps) {
	return (int)lsys4e(536, fcnt, (uint32_t)files, mcnt, (uint32_t)maps);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pivot_root472(const char *newp, const char *oldp) {
	return (int)lsys2e(537, (uint32_t)newp, (uint32_t)oldp);
}

__attribute__((used, visibility("default"), noinline))
int xsys_read472(int fd, void *buf, uint32_t len) { return (int)lsys3e(3, (uint32_t)fd, (uint32_t)buf, len); }

__attribute__((used, visibility("default"), noinline))
int xsys_pipe472(int fds[2]) {
	if (!fds) return -22;
	uint32_t out0 = 0u, out1 = 0u, err = 0u;
	__asm__ volatile(
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"mov r12, #42\n\t"
		"svc #0x80\n\t"
		"movcc %2, #0\n\t"
		"movcs %2, #1\n\t"
		"mov %0, r0\n\t"
		"mov %1, r1\n\t"
		: "=&r"(out0), "=&r"(out1), "=&r"(err)
		:
		: "r0", "r1", "r2", "r3", "r12", "memory", "cc"
	);
	if (err) return -(int)out0;
	fds[0] = (int)out0;
	fds[1] = (int)out1;
	return 0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_task_for_pid472(uint32_t tport, int pid, uint32_t *out_task) {
	return (int)lsys3_trap(-45, tport, (uint32_t)pid, (uint32_t)out_task);
}

/* === Milestone #473: +20 Brand-New Active BSD Syscalls (421 Total BSD Syscalls) + UDP Socket Helpers === */
__attribute__((used, visibility("default"), noinline))
int xsys_swapon473(void) { return (int)lsys0e(85u); }

__attribute__((used, visibility("default"), noinline))
int xsys_shmsys473(uint32_t which, int a2, int a3, int a4) {
	return (int)lsys4e(253u, which, (uint32_t)a2, (uint32_t)a3, (uint32_t)a4);
}

__attribute__((used, visibility("default"), noinline))
int xsys_shmat473(int shmid, const void *shmaddr, int shmflg) {
	return (int)lsys3e(262u, (uint32_t)shmid, (uint32_t)shmaddr, (uint32_t)shmflg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_audit473(const void *record, int length) {
	return (int)lsys2e(350u, (uint32_t)record, (uint32_t)length);
}

__attribute__((used, visibility("default"), noinline))
int xsys_auditon473(int cmd, void *data, int length) {
	return (int)lsys3e(351u, (uint32_t)cmd, (uint32_t)data, (uint32_t)length);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getaudit_addr473(void *ai_addr, int length) {
	return (int)lsys2e(357u, (uint32_t)ai_addr, (uint32_t)length);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setaudit_addr473(const void *ai_addr, int length) {
	return (int)lsys2e(358u, (uint32_t)ai_addr, (uint32_t)length);
}

__attribute__((used, visibility("default"), noinline))
int xsys_auditctl473(const char *path) {
	return (int)lsys1e(359u, (uint32_t)path);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_execve473(const char *fname, void *argp, void *envp, void *mac_p) {
	return (int)lsys4e(380u, (uint32_t)fname, (uint32_t)argp, (uint32_t)envp, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_get_file473(const char *path_p, void *mac_p) {
	return (int)lsys2e(382u, (uint32_t)path_p, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_get_link473(const char *path_p, void *mac_p) {
	return (int)lsys2e(384u, (uint32_t)path_p, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_get_fd473(int fd, void *mac_p) {
	return (int)lsys2e(388u, (uint32_t)fd, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_mount473(const char *type, const char *path, int flags, void *data, void *mac_p) {
	return (int)lsys5e(424u, (uint32_t)type, (uint32_t)path, (uint32_t)flags, (uint32_t)data, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_get_mount473(const char *path, void *mac_p) {
	return (int)lsys2e(425u, (uint32_t)path, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_audit_session_port473(int asid, uint32_t *portnamep) {
	return (int)lsys2e(432u, (uint32_t)asid, (uint32_t)portnamep);
}

__attribute__((used, visibility("default"), noinline))
int xsys_pid_hibernate473(int pid) {
	return (int)lsys1e(435u, (uint32_t)pid);
}

__attribute__((used, visibility("default"), noinline))
int xsys_memorystatus_control473(uint32_t command, int32_t pid, uint32_t flags, void *buffer, uint32_t buffersize) {
	return (int)lsys5e(440u, command, (uint32_t)pid, flags, (uint32_t)buffer, buffersize);
}

__attribute__((used, visibility("default"), noinline))
int xsys_proc_trace_log473(int pid, uint64_t uniqueid) {
	return (int)lsys3e(477u, (uint32_t)pid, (uint32_t)(uniqueid & 0xffffffffull), (uint32_t)(uniqueid >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_stack_snapshot_with_config473(int ver, void *cfg, uint32_t cfgsz) {
	return (int)lsys3e(491u, (uint32_t)ver, (uint32_t)cfg, cfgsz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_fmount473(const char *type, int fd, int flags, void *data) {
	return (int)lsys4e(526u, (uint32_t)type, (uint32_t)fd, (uint32_t)flags, (uint32_t)data);
}

__attribute__((used, visibility("default"), noinline))
int xsys_bind473(int s, const void *addr, uint32_t addrlen) {
	return (int)lsys3e(104u, (uint32_t)s, (uint32_t)addr, addrlen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_sendto473(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen) {
	return (int)lsys6e(133u, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, (uint32_t)to, tolen);
}

__attribute__((used, visibility("default"), noinline))
int xsys_recvfrom473(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen) {
	return (int)lsys6e(29u, (uint32_t)s, (uint32_t)buf, len, (uint32_t)flags, (uint32_t)from, (uint32_t)fromlen);
}

/* === Milestone #474: 100% Complete Active BSD Syscall Table (443/443) + 100% Complete Mach Trap Table (60/60 + -47) === */

int lmach_trap8(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) __asm__("_lmach_trap8");
__attribute__((naked, used, noinline))
int lmach_trap8(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
	__asm__ volatile(
		"push {r4, r5, r6, r7}\n\t"
		"mov r12, r0\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"ldr r3, [sp, #16]\n\t"
		"ldr r4, [sp, #20]\n\t"
		"ldr r5, [sp, #24]\n\t"
		"ldr r6, [sp, #28]\n\t"
		"ldr r7, [sp, #32]\n\t"
		"svc #0x80\n\t"
		"pop {r4, r5, r6, r7}\n\t"
		"bx lr\n\t"
	);
}

int lsys12e(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint32_t w9, uint32_t w10, uint32_t w11) __asm__("_lsys12e");
__attribute__((naked, used, noinline))
int lsys12e(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint32_t w9, uint32_t w10, uint32_t w11) {
	__asm__ volatile(
		"push {r4, r5, r6}\n\t"
		"mov r12, r0\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"ldr r3, [sp, #12]\n\t"
		"ldr r4, [sp, #16]\n\t"
		"ldr r5, [sp, #20]\n\t"
		"ldr r6, [sp, #24]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
	);
}

/* +8 Remaining Mach Traps (-32, -47, -48, -49, -51, -52, -53, -100) -> 100% Mach Trap Table */
__attribute__((used, visibility("default"), noinline))
int xsys_mach_msg_overwrite474(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t notify, void *rmsg) {
	return lmach_trap8(-32, (uint32_t)msg, opt, ssz, rsz, rname, to, notify, (uint32_t)rmsg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mach_msg2_trap474(void *data, uint32_t opt_lo, uint32_t opt_hi, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
	return lmach_trap8(-47, (uint32_t)data, opt_lo, opt_hi, a3, a4, a5, a6, a7);
}

__attribute__((used, visibility("default"), noinline))
int xsys_macx_swapon474(uint64_t fn, int flags, int size, int pri) {
	return (int)lsys5_trap(-48, (uint32_t)fn, (uint32_t)(fn >> 32), (uint32_t)flags, (uint32_t)size, (uint32_t)pri);
}

__attribute__((used, visibility("default"), noinline))
int xsys_macx_swapoff474(uint64_t fn, int flags) {
	return (int)lsys3(-49, (uint32_t)fn, (uint32_t)(fn >> 32), (uint32_t)flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_macx_triggers474(int hi, int lo, int flags, uint32_t alert_port) {
	return (int)lsys4_trap(-51, (uint32_t)hi, (uint32_t)lo, (uint32_t)flags, alert_port);
}

__attribute__((used, visibility("default"), noinline))
int xsys_macx_backing_store_suspend474(int suspend) {
	return (int)lsys1(-52, (uint32_t)suspend);
}

__attribute__((used, visibility("default"), noinline))
int xsys_macx_backing_store_recovery474(int pid) {
	return (int)lsys1(-53, (uint32_t)pid);
}

__attribute__((used, visibility("default"), noinline))
int xsys_iokit_user_client_trap474(uint32_t obj, uint32_t idx, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6) {
	return lmach_trap8(-100, obj, idx, p1, p2, p3, p4, p5, p6);
}

/* +24 Remaining Active BSD Syscalls -> 443/443 (100.0%) Full Compiled XNU-10063 BSD Syscall Table */
__attribute__((used, visibility("default"), noinline))
void xsys_exit474(int status) {
	(void)lsys1e(1u, (uint32_t)status);
	for (;;) {}
}

__attribute__((used, visibility("default"), noinline))
int xsys_fork474(int *out_is_child) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 2;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"mov r1, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	if ((int32_t)r0 < 0) {
		if (out_is_child) *out_is_child = 0;
		return (int)r0;
	}
	if (r1 != 0u) {
		if (out_is_child) *out_is_child = 1;
		return 0;
	}
	if (out_is_child) *out_is_child = 0;
	return (int)r0;
}

__attribute__((used, visibility("default"), noinline))
int xsys_reboot474(int opt, const char *msg) {
	return (int)lsys2e(55u, (uint32_t)opt, (uint32_t)msg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_execve474(const char *fname, void *argp, void *envp) {
	return (int)lsys3e(59u, (uint32_t)fname, (uint32_t)argp, (uint32_t)envp);
}

__attribute__((used, visibility("default"), noinline))
int xsys_panic_with_data474(const void *uuid, const void *addr, uint32_t len, uint32_t flags, const char *msg) {
	return (int)lsys5e(185u, (uint32_t)uuid, (uint32_t)addr, len, flags, (uint32_t)msg);
}

__attribute__((used, visibility("default"), noinline))
int xsys_getdirentriesattr474(int fd, void *alist, void *buf, uint32_t bufsz, uint32_t *cnt, uint32_t *basep, uint32_t *newstate, uint32_t opts) {
	return lsys10e(222u, (uint32_t)fd, (uint32_t)alist, (uint32_t)buf, bufsz, (uint32_t)cnt, (uint32_t)basep, (uint32_t)newstate, opts, 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setsgroups474(int setlen, const void *guidset) {
	return (int)lsys2e(287u, (uint32_t)setlen, (uint32_t)guidset);
}

__attribute__((used, visibility("default"), noinline))
int xsys_setwgroups474(int setlen, const void *guidset) {
	return (int)lsys2e(289u, (uint32_t)setlen, (uint32_t)guidset);
}

__attribute__((used, visibility("default"), noinline))
int xsys_bsdthread_create474(void *func, void *arg, void *stack, void *pth, uint32_t flags) {
	return (int)lsys5e(360u, (uint32_t)func, (uint32_t)arg, (uint32_t)stack, (uint32_t)pth, flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_set_file474(const char *path, void *mac_p) {
	return (int)lsys2e(383u, (uint32_t)path, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_set_link474(const char *path, void *mac_p) {
	return (int)lsys2e(385u, (uint32_t)path, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_mac_set_fd474(int fd, void *mac_p) {
	return (int)lsys2e(389u, (uint32_t)fd, (uint32_t)mac_p);
}

__attribute__((used, visibility("default"), noinline))
int xsys_telemetry474(uint64_t cmd, uint64_t dl, uint64_t iv, uint64_t lw, uint64_t a4, uint64_t a5) {
	return lsys12e(451u, (uint32_t)cmd, (uint32_t)(cmd >> 32), (uint32_t)dl, (uint32_t)(dl >> 32),
	               (uint32_t)iv, (uint32_t)(iv >> 32), (uint32_t)lw, (uint32_t)(lw >> 32),
	               (uint32_t)a4, (uint32_t)(a4 >> 32), (uint32_t)a5, (uint32_t)(a5 >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_mremap_encrypted474(void *addr, uint32_t len, uint32_t cid, uint32_t cpu, uint32_t sub) {
	return (int)lsys5e(489u, (uint32_t)addr, len, cid, cpu, sub);
}

__attribute__((used, visibility("default"), noinline))
int xsys_microstackshot474(void *tbuf, uint32_t tsz, uint32_t flags) {
	return (int)lsys3e(492u, (uint32_t)tbuf, tsz, flags);
}

__attribute__((used, visibility("default"), noinline))
int xsys_terminate_with_payload474(int pid, uint32_t ns, uint64_t code, const void *pay, uint32_t psz, const char *str, uint64_t flg) {
	return lsys10e(520u, (uint32_t)pid, ns, (uint32_t)code, (uint32_t)(code >> 32), (uint32_t)pay, psz, (uint32_t)str, (uint32_t)flg, (uint32_t)(flg >> 32), 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_abort_with_payload474(uint32_t ns, uint64_t code, const void *pay, uint32_t psz, const char *str, uint64_t flg) {
	return lsys10e(521u, ns, (uint32_t)code, (uint32_t)(code >> 32), (uint32_t)pay, psz, (uint32_t)str, (uint32_t)flg, (uint32_t)(flg >> 32), 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_os_fault_with_payload474(uint32_t ns, uint64_t code, const void *pay, uint32_t psz, const char *str, uint64_t flg) {
	return lsys10e(529u, ns, (uint32_t)code, (uint32_t)(code >> 32), (uint32_t)pay, psz, (uint32_t)str, (uint32_t)flg, (uint32_t)(flg >> 32), 0u, 0u);
}

__attribute__((used, visibility("default"), noinline))
int xsys_log_data474(uint32_t tag, uint32_t flags, const void *buf, uint32_t sz) {
	return (int)lsys4e(533u, tag, flags, (uint32_t)buf, sz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_debug_syscall_reject474(uint64_t sel) {
	return (int)lsys2e(547u, (uint32_t)sel, (uint32_t)(sel >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_debug_syscall_reject_config474(uint64_t s1, uint64_t s2, uint64_t flg) {
	return (int)lsys6e(548u, (uint32_t)s1, (uint32_t)(s1 >> 32), (uint32_t)s2, (uint32_t)(s2 >> 32), (uint32_t)flg, (uint32_t)(flg >> 32));
}

__attribute__((used, visibility("default"), noinline))
int xsys_graftdmg474(int fd, const char *dir, uint32_t gtype, const void *gda) {
	return (int)lsys4e(549u, (uint32_t)fd, (uint32_t)dir, gtype, (uint32_t)gda);
}

__attribute__((used, visibility("default"), noinline))
int xsys_map_with_linking_np474(const void *regs, uint32_t rcnt, const void *linfo, uint32_t lsz) {
	return (int)lsys4e(550u, (uint32_t)regs, rcnt, (uint32_t)linfo, lsz);
}

__attribute__((used, visibility("default"), noinline))
int xsys_ungraftdmg474(const char *dir, uint64_t flags) {
	return (int)lsys3e(555u, (uint32_t)dir, (uint32_t)flags, (uint32_t)(flags >> 32));
}

/* Darwin 24 / iOS 18 (xnu-11417.140.69) coalition policy syscalls (556/557) */
__attribute__((used, visibility("default"), noinline))
int coalition_policy_set(uint64_t cid, uint32_t flavor, uint32_t value) {
	return (int)lsys4e(556u, (uint32_t)cid, (uint32_t)(cid >> 32), flavor, value);
}

__attribute__((used, visibility("default"), noinline))
int coalition_policy_get(uint64_t cid, uint32_t flavor) {
	return (int)lsys3e(557u, (uint32_t)cid, (uint32_t)(cid >> 32), flavor);
}
