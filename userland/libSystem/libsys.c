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

void xsys_wqthread_run(uint32_t kport, uint32_t setup_flags, uint32_t upcall_flags) __asm__("_xsys_wqthread_run");
__attribute__((used, noinline))
void xsys_wqthread_run(uint32_t kport, uint32_t setup_flags, uint32_t upcall_flags) {
	(void)setup_flags;
	latomic_inc(&g_wq_upcalls);
	if ((upcall_flags & 0x20000u) != 0u) {
		latomic_inc(&g_wq_reuses);
	}
	if (kport != 0u) {
		g_wq_last_kport = kport;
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
		"mov r1, r4\n\t"
		"mov r2, r5\n\t"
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
