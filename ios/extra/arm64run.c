/*
 * /extra/arm64run: 32-bit ARMv7k (0-blx) host runtime executing genuine 64-bit
 * ARM64 (MH_MAGIC_64 / CPU_TYPE_ARM64 / LC_BUILD_VERSION iOS 18.0) Mach-O binaries
 * on MSM8909 XNU-10063, translating Darwin ARM64 svc #0x80 calls to XNU BSD syscalls.
 */
#include "msh_abi.h"
#include "arm64run_vm.h"

/* Freestanding ARMv7k 64-bit shift/division helpers (zero compiler-rt dependency, 0-blx) */
uint64_t __ashldi3(uint64_t a, int b) {
	uint32_t lo = (uint32_t)a, hi = (uint32_t)(a >> 32);
	if (b <= 0) return a;
	if (b >= 64) return 0ull;
	if (b >= 32) return ((uint64_t)(lo << (b - 32))) << 32;
	return ((uint64_t)((hi << b) | (lo >> (32 - b))) << 32) | (uint64_t)(lo << b);
}
uint64_t __lshrdi3(uint64_t a, int b) {
	uint32_t lo = (uint32_t)a, hi = (uint32_t)(a >> 32);
	if (b <= 0) return a;
	if (b >= 64) return 0ull;
	if (b >= 32) return (uint64_t)(hi >> (b - 32));
	return ((uint64_t)(hi >> b) << 32) | (uint64_t)((lo >> b) | (hi << (32 - b)));
}
int64_t __ashrdi3(int64_t a, int b) {
	uint32_t lo = (uint32_t)(uint64_t)a, hi = (uint32_t)((uint64_t)a >> 32);
	if (b <= 0) return a;
	if (b >= 64) return (hi & 0x80000000u) ? -1ll : 0ll;
	if (b >= 32) return (int64_t)(int32_t)((int32_t)hi >> (b - 32));
	return (int64_t)(((uint64_t)(uint32_t)((int32_t)hi >> b) << 32) | (uint64_t)((lo >> b) | (hi << (32 - b))));
}
uint64_t __udivdi3(uint64_t n, uint64_t d) {
	if (d == 0ull) return 0ull;
	uint64_t q = 0ull, r = 0ull;
	for (int i = 63; i >= 0; i--) {
		r = __ashldi3(r, 1) | (__lshrdi3(n, i) & 1ull);
		if (r >= d) { r -= d; q |= __ashldi3(1ull, i); }
	}
	return q;
}
int64_t __divdi3(int64_t a, int64_t b) {
	if (b == 0ll) return 0ll;
	int neg = ((a < 0ll) ^ (b < 0ll));
	uint64_t ua = (a < 0ll) ? (0ull - (uint64_t)a) : (uint64_t)a;
	uint64_t ub = (b < 0ll) ? (0ull - (uint64_t)b) : (uint64_t)b;
	uint64_t uq = __udivdi3(ua, ub);
	return neg ? (int64_t)(0ull - uq) : (int64_t)uq;
}

static struct arm64_vm g_vm;
static uint8_t g_file_buf[262144];
static uint8_t g_img_arena[524288];
static uint8_t g_stack_buf[A64_STACK_SIZE];
static uint8_t g_mmap_pool[262144];
static char g_log[256];
static int g_con_fd = -1;

static void con_puts(const char *s) {
	if (g_con_fd >= 0) m_write_all(g_con_fd, s, m_strlen(s));
}

uint64_t host_cntvct(struct arm64_vm *vm) {
	(void)vm;
	uint32_t lo = 0u, hi = 0u;
	__asm__ volatile("mrrc p15, 0, %0, %1, c14" : "=r"(lo), "=r"(hi));
	return ((uint64_t)hi << 32) | (uint64_t)lo;
}

uint64_t host_cntfrq(struct arm64_vm *vm) {
	(void)vm;
	uint32_t f = 0u;
	__asm__ volatile("mrc p15, 0, %0, c14, c0, 0" : "=r"(f));
	return f ? (uint64_t)f : 19200000ull;
}

static void a64_ret_bsd(struct arm64_vm *vm, int32_t rc, int err) {
	if (err != 0) {
		vm->nzcv |= A64_NZCV_C;
		vm->x[0] = (uint64_t)(uint32_t)err;
	} else {
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = (uint64_t)(int64_t)rc;
	}
}

void host_syscall64(struct arm64_vm *vm) {
	uint32_t num = (uint32_t)vm->x[16];
	int err = 0;
	int32_t rc = 0;

	switch (num) {
	case 1u: /* exit(status) */
		vm->exit_code = (int)(vm->x[0] & 0xffull);
		vm->halted = 1;
		return;
	case 3u: { /* read(fd, buf, nbyte) */
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *hp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		if (len && !hp) { a64_ret_bsd(vm, -1, 14 /* EFAULT */); return; }
		rc = sys3_cf(3, (uint32_t)vm->x[0], (uint32_t)hp, len, &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 4u: { /* write(fd, buf, nbyte) */
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *hp = len ? a64_g2h(vm, vm->x[1], len, 0) : (uint8_t *)0;
		if (len && !hp) { a64_ret_bsd(vm, -1, 14 /* EFAULT */); return; }
		rc = sys3_cf(4, (uint32_t)vm->x[0], (uint32_t)hp, len, &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 5u: { /* open(path, flags, mode) */
		uint8_t *hp = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(5, (uint32_t)hp, (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 6u: /* close(fd) */
		rc = sys1_cf(6, (uint32_t)vm->x[0], &err);
		a64_ret_bsd(vm, rc, err);
		return;
	case 20u: /* getpid */
		a64_ret_bsd(vm, sys0(20), 0);
		return;
	case 24u: /* getuid */
		a64_ret_bsd(vm, sys0(24), 0);
		return;
	case 25u: /* geteuid */
		a64_ret_bsd(vm, sys0(25), 0);
		return;
	case 39u: /* getppid */
		a64_ret_bsd(vm, sys0(39), 0);
		return;
	case 43u: /* getegid */
		a64_ret_bsd(vm, sys0(43), 0);
		return;
	case 54u: { /* ioctl(fd, cmd, arg) */
		uint32_t cmd = (uint32_t)vm->x[1];
		uint32_t sz = (cmd >> 16) & 0x1fffu;
		uint8_t *hp = (sz > 0u) ? a64_g2h(vm, vm->x[2], sz, 1) : (uint8_t *)vm->x[2];
		if (sz > 0u && !hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(54, (uint32_t)vm->x[0], cmd, (uint32_t)hp, &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 73u: /* munmap (no-op reclaim inside linear guest pool) */
		a64_ret_bsd(vm, 0, 0);
		return;
	case 197u: { /* mmap(addr, len, prot, flags, fd, off) */
		uint64_t gva = a64_guest_mmap(vm, vm->x[1]);
		if (gva == (uint64_t)-1) { a64_ret_bsd(vm, -1, 12 /* ENOMEM */); return; }
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = gva;
		return;
	}
	case 202u: { /* sysctl(name, namelen, oldp, oldlenp, newp, newlen) */
		uint32_t namelen = (uint32_t)vm->x[1];
		uint8_t *nm = (namelen > 0u && namelen <= 16u) ? a64_g2h(vm, vm->x[0], namelen * 4u, 0) : (uint8_t *)0;
		if (!nm) { a64_ret_bsd(vm, -1, 22); return; }
		uint8_t *olp = vm->x[3] ? a64_g2h(vm, vm->x[3], 8u, 1) : (uint8_t *)0;
		if (vm->x[3] && !olp) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t ol32 = olp ? a64_ld32(olp) : 0u;
		uint8_t *op = (vm->x[2] && ol32) ? a64_g2h(vm, vm->x[2], ol32, 1) : (uint8_t *)0;
		if (vm->x[2] && ol32 && !op) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t nl32 = (uint32_t)vm->x[5];
		uint8_t *np = (vm->x[4] && nl32) ? a64_g2h(vm, vm->x[4], nl32, 0) : (uint8_t *)0;
		if (vm->x[4] && nl32 && !np) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf(202, (uint32_t)nm, namelen, (uint32_t)op, olp ? (uint32_t)&ol32 : 0u, (uint32_t)np, nl32, &err);
		if (olp) a64_st64(olp, (uint64_t)ol32);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 440u: { /* memorystatus_control(command, pid, flags, buffer, buffersize) */
		uint32_t bsz = (uint32_t)vm->x[4];
		uint8_t *bp = (vm->x[3] && bsz) ? a64_g2h(vm, vm->x[3], bsz, 1) : (uint8_t *)0;
		if (vm->x[3] && bsz && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(440, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)bp, bsz, &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 500u: { /* getentropy(buf, len) */
		uint32_t len = (uint32_t)vm->x[1];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[0], len, 1) : (uint8_t *)0;
		if (!bp || len > 256u) { a64_ret_bsd(vm, -1, 22); return; }
		rc = sys2_cf(500, (uint32_t)bp, len, &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 556u: { /* coalition_policy_set(uint64_t cid, uint32_t flavor, uint32_t value) */
		uint32_t clo = (uint32_t)(vm->x[0] & 0xffffffffull);
		uint32_t chi = (uint32_t)(vm->x[0] >> 32);
		rc = sys4_cf(556, clo, chi, (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	case 557u: { /* coalition_policy_get(uint64_t cid, uint32_t flavor) */
		uint32_t clo = (uint32_t)(vm->x[0] & 0xffffffffull);
		uint32_t chi = (uint32_t)(vm->x[0] >> 32);
		rc = sys3_cf(557, clo, chi, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err);
		return;
	}
	default:
		a64_ret_bsd(vm, -1, 78 /* ENOSYS */);
		return;
	}
}

static const struct arm64_host_ops g_host_ops = {
	host_syscall64,
	host_cntvct,
	host_cntfrq,
};

static int read_entire_file(const char *path, uint32_t *out_sz) {
	int err = 0;
	int fd = sys3_cf(5, (uint32_t)path, O_RDONLY, 0u, &err);
	if (fd < 0 || err != 0) return -1;
	uint32_t tot = 0u;
	while (tot < sizeof(g_file_buf)) {
		int n = sys3_cf(3, (uint32_t)fd, (uint32_t)(g_file_buf + tot), (uint32_t)(sizeof(g_file_buf) - tot), &err);
		if (err != 0 || n < 0) { sys1(6, (uint32_t)fd); return -1; }
		if (n == 0) break;
		tot += (uint32_t)n;
	}
	sys1(6, (uint32_t)fd);
	*out_sz = tot;
	return (tot >= 32u) ? 0 : -1;
}

static void log_inspect(const struct arm64_vm *vm) {
	char *p = g_log, *end = g_log + sizeof(g_log) - 2u;
	p = m_put_str(p, end, "ARM64_INFO plat="); p = m_put_u32(p, end, vm->bv_platform);
	p = m_put_str(p, end, " minos="); p = m_put_u32(p, end, vm->bv_minos >> 16);
	*p++ = '.'; p = m_put_u32(p, end, (vm->bv_minos >> 8) & 0xffu);
	p = m_put_str(p, end, " sdk="); p = m_put_u32(p, end, vm->bv_sdk >> 16);
	*p++ = '.'; p = m_put_u32(p, end, (vm->bv_sdk >> 8) & 0xffu);
	p = m_put_str(p, end, " segs="); p = m_put_u32(p, end, vm->nsegs);
	*p++ = '\n'; *p = '\0';
	m_write_all(1, g_log, (size_t)(p - g_log));
}

int c_main(int argc, char **argv) {
	int err = 0;
	g_con_fd = sys3_cf(5, (uint32_t)"/dev/console", O_RDWR, 0u, &err);

	int inspect = 0;
	int arg_i = 1;
	if (argc >= 3 && m_streq(argv[1], "--inspect")) {
		inspect = 1;
		arg_i = 2;
	}
	if (arg_i >= argc) {
		con_puts("ARM64RUN_USAGE");
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x64;
	}

	uint32_t fsz = 0u;
	if (read_entire_file(argv[arg_i], &fsz) != 0) {
		con_puts("ARM64RUN_OPEN_ERR");
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x65;
	}

	int gargc = argc - arg_i;
	const char *gargv[16];
	if (gargc > 16) gargc = 16;
	for (int i = 0; i < gargc; i++) gargv[i] = argv[arg_i + i];

	int lrc = a64_load_macho(&g_vm, g_file_buf, fsz,
	    g_img_arena, sizeof(g_img_arena),
	    g_stack_buf, sizeof(g_stack_buf),
	    g_mmap_pool, sizeof(g_mmap_pool),
	    gargc, gargv, &g_host_ops);
	if (lrc != 0) {
		char *p = g_log, *end = g_log + sizeof(g_log) - 1u;
		p = m_put_str(p, end, "ARM64RUN_LOAD_ERR="); p = m_put_i32(p, end, lrc);
		*p = '\0'; con_puts(g_log);
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x66;
	}

	if (inspect) {
		log_inspect(&g_vm);
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return (g_vm.has_build_ver && g_vm.bv_platform == A64_PLATFORM_IOS && (g_vm.bv_minos >> 16) == 18u) ? 0 : 0x67;
	}

	int rc = a64_run(&g_vm);
	if (g_vm.fault_code != 0) {
		char *p = g_log, *end = g_log + sizeof(g_log) - 1u;
		p = m_put_str(p, end, "ARM64RUN_FAULT="); p = m_put_i32(p, end, g_vm.fault_code);
		p = m_put_str(p, end, " INSN="); p = m_put_hex32(p, end, g_vm.fault_insn);
		p = m_put_str(p, end, " PC="); p = m_put_hex32(p, end, (uint32_t)g_vm.fault_pc);
		*p = '\0'; con_puts(g_log);
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x68;
	}
	if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
	return rc;
}

__attribute__((naked, used)) void _start(void) {
	__asm__ volatile(
		"ldr r0, [sp, #0]\n\t"
		"add r1, sp, #4\n\t"
		"bic sp, sp, #7\n\t"
		"bl _c_main\n\t"
		"mov r12, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
