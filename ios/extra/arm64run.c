/*
 * /extra/arm64run: 32-bit ARMv7k (0-blx) host runtime executing genuine 64-bit
 * ARM64 & ARM64e iOS 18.0 Mach-O executables (static LC_UNIXTHREAD + dynamic
 * PIE LC_MAIN / LC_DYLD_CHAINED_FIXUPS / LC_DYLD_EXPORTS_TRIE / LC_LOAD_DYLIB)
 * on MSM8909 XNU-10063, bridging Darwin 64-bit svc #0x80 calls to XNU.
 */
#include "msh_abi.h"
#include "arm64run_dyld.h"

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
static struct a64_loaded_img g_main_img;
static struct a64_loaded_img g_dylib_imgs[A64_MAX_DYLIBS];
static uint8_t g_file_buf[262144];
static uint8_t g_dylib_bufs[A64_MAX_DYLIBS * 65536u];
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

static int read_path_into(const char *path, uint8_t *dst, uint32_t cap, uint32_t *out_sz) {
	int err = 0;
	int fd = sys3_cf(5, (uint32_t)path, O_RDONLY, 0u, &err);
	if (fd < 0 || err != 0) return -1;
	uint32_t tot = 0u;
	while (tot < cap) {
		int n = sys3_cf(3, (uint32_t)fd, (uint32_t)(dst + tot), cap - tot, &err);
		if (err != 0 || n < 0) { sys1(6, (uint32_t)fd); return -1; }
		if (n == 0) break;
		tot += (uint32_t)n;
	}
	sys1(6, (uint32_t)fd);
	*out_sz = tot;
	return (tot >= 32u) ? 0 : -1;
}

int host_load_dylib(const char *install_name, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz) {
	if (a64_streq(install_name, "/usr/lib/libSystem.B.dylib") ||
	    a64_streq(install_name, "/usr/lib/system/libsystem_kernel.dylib")) {
		return read_path_into("/extra/libSystem64.dylib", out_buf, cap, out_sz);
	}
	return read_path_into(install_name, out_buf, cap, out_sz);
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

/* Translate XNU 32-bit Darwin struct stat64 (96 B) -> 64-bit Darwin struct stat (144 B) */
static void stat32_to_64(const uint8_t s32[96], uint8_t s64[144]) {
	a64_zero(s64, 144u);
	a64_st32(s64 + 0, a64_ld32(s32 + 0));   /* st_dev */
	a64_st16(s64 + 4, a64_ld16(s32 + 4));   /* st_mode */
	a64_st16(s64 + 6, a64_ld16(s32 + 6));   /* st_nlink */
	a64_st64(s64 + 8, a64_ld64(s32 + 8));   /* st_ino */
	a64_st32(s64 + 16, a64_ld32(s32 + 16)); /* st_uid */
	a64_st32(s64 + 20, a64_ld32(s32 + 20)); /* st_gid */
	a64_st32(s64 + 24, a64_ld32(s32 + 24)); /* st_rdev */
	a64_st64(s64 + 32, (uint64_t)a64_ld32(s32 + 28)); /* st_atimespec */
	a64_st64(s64 + 48, (uint64_t)a64_ld32(s32 + 36)); /* st_mtimespec */
	a64_st64(s64 + 64, (uint64_t)a64_ld32(s32 + 44)); /* st_ctimespec */
	a64_st64(s64 + 96, a64_ld64(s32 + 60)); /* st_size */
	a64_st64(s64 + 104, a64_ld64(s32 + 68));/* st_blocks */
	a64_st32(s64 + 112, a64_ld32(s32 + 76));/* st_blksize */
	a64_st32(s64 + 116, a64_ld32(s32 + 80));/* st_flags */
}

void host_syscall64(struct arm64_vm *vm) {
	uint32_t num = (uint32_t)vm->x[16];
	int err = 0;
	int32_t rc = 0;

	switch (num) {
	case 1u:
		vm->exit_code = (int)(vm->x[0] & 0xffull);
		vm->halted = 1;
		return;
	case 3u: case 396u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *hp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		if (len && !hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)hp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 4u: case 397u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *hp = len ? a64_g2h(vm, vm->x[1], len, 0) : (uint8_t *)0;
		if (len && !hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)hp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 5u: case 398u: {
		uint8_t *hp = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)hp, (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 6u: case 399u:
		rc = sys1_cf((int32_t)num, (uint32_t)vm->x[0], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 10u: case 12u: case 137u: {
		uint8_t *hp = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys1_cf((int32_t)num, (uint32_t)hp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 20u: a64_ret_bsd(vm, sys0(20), 0); return;
	case 24u: a64_ret_bsd(vm, sys0(24), 0); return;
	case 25u: a64_ret_bsd(vm, sys0(25), 0); return;
	case 39u: a64_ret_bsd(vm, sys0(39), 0); return;
	case 41u: rc = sys1_cf(41, (uint32_t)vm->x[0], &err); a64_ret_bsd(vm, rc, err); return;
	case 43u: a64_ret_bsd(vm, sys0(43), 0); return;
	case 47u: a64_ret_bsd(vm, sys0(47), 0); return;
	case 54u: {
		uint32_t cmd = (uint32_t)vm->x[1];
		uint32_t sz = (cmd >> 16) & 0x1fffu;
		uint8_t *hp = (sz > 0u) ? a64_g2h(vm, vm->x[2], sz, 1) : (uint8_t *)(uint32_t)vm->x[2];
		if (sz > 0u && !hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(54, (uint32_t)vm->x[0], cmd, (uint32_t)hp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 73u: a64_ret_bsd(vm, 0, 0); return;
	case 90u: rc = sys2_cf(90, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err); a64_ret_bsd(vm, rc, err); return;
	case 92u: rc = sys3_cf(92, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err); a64_ret_bsd(vm, rc, err); return;
	case 116u: { /* gettimeofday */
		uint8_t tv32[8];
		uint8_t *tv64 = vm->x[0] ? a64_g2h(vm, vm->x[0], 16u, 1) : (uint8_t *)0;
		if (vm->x[0] && !tv64) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(116, tv64 ? (uint32_t)tv32 : 0u, 0u, &err);
		if (err == 0 && tv64) { a64_st64(tv64, a64_ld32(tv32)); a64_st64(tv64 + 8, a64_ld32(tv32 + 4)); }
		a64_ret_bsd(vm, rc, err); return;
	}
	case 128u: case 9u: {
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0), *p2 = a64_g2h(vm, vm->x[1], 1u, 0);
		if (!p1 || !p2) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf((int32_t)num, (uint32_t)p1, (uint32_t)p2, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 136u: {
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(136, (uint32_t)p1, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 196u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = a64_g2h(vm, vm->x[1], len, 1);
		uint8_t *bpos = vm->x[3] ? a64_g2h(vm, vm->x[3], 4u, 1) : (uint8_t *)0;
		if (!bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t basep = bpos ? a64_ld32(bpos) : 0u;
		rc = sys4_cf(196, (uint32_t)vm->x[0], (uint32_t)bp, len, bpos ? (uint32_t)&basep : 0u, &err);
		if (bpos) a64_st32(bpos, basep);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 197u: {
		uint64_t gva = a64_guest_mmap(vm, vm->x[1]);
		if (gva == (uint64_t)-1) { a64_ret_bsd(vm, -1, 12); return; }
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = gva; return;
	}
	case 199u: { /* lseek(fd, off64, whence) */
		uint32_t olo = (uint32_t)(vm->x[1] & 0xffffffffull), ohi = (uint32_t)(vm->x[1] >> 32);
		rc = sys4_cf(199, (uint32_t)vm->x[0], olo, ohi, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 202u: {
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
		a64_ret_bsd(vm, rc, err); return;
	}
	case 336u: { /* proc_info */
		uint32_t bsz = (uint32_t)vm->x[4];
		uint8_t *bp = (vm->x[3] && bsz) ? a64_g2h(vm, vm->x[3], bsz, 1) : (uint8_t *)0;
		if (vm->x[3] && bsz && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint64_t arg = vm->x[2];
		rc = sys6_cf(336, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)arg, (uint32_t)(arg >> 32), (uint32_t)bp, bsz, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 338u: case 339u: case 340u: { /* stat64(338) / fstat64(339) / lstat64(340) */
		uint8_t s32[128];
		a64_zero(s32, sizeof(s32));
		uint8_t *s64 = a64_g2h(vm, vm->x[1], 144u, 1);
		if (!s64) { a64_ret_bsd(vm, -1, 14); return; }
		if (num == 339u) rc = sys2_cf(339, (uint32_t)vm->x[0], (uint32_t)s32, &err);
		else {
			uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0);
			if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			rc = sys2_cf((int32_t)num, (uint32_t)p, (uint32_t)s32, &err);
		}
		if (err == 0) stat32_to_64(s32, s64);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 362u: a64_ret_bsd(vm, sys0(362), 0); return;
	case 440u: {
		uint32_t bsz = (uint32_t)vm->x[4];
		uint8_t *bp = (vm->x[3] && bsz) ? a64_g2h(vm, vm->x[3], bsz, 1) : (uint8_t *)0;
		if (vm->x[3] && bsz && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(440, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)bp, bsz, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 500u: {
		uint32_t len = (uint32_t)vm->x[1];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[0], len, 1) : (uint8_t *)0;
		if (!bp || len > 256u) { a64_ret_bsd(vm, -1, 22); return; }
		rc = sys2_cf(500, (uint32_t)bp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 556u: {
		rc = sys4_cf(556, (uint32_t)vm->x[0], (uint32_t)(vm->x[0] >> 32), (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 557u: {
		rc = sys3_cf(557, (uint32_t)vm->x[0], (uint32_t)(vm->x[0] >> 32), (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	default:
		a64_ret_bsd(vm, -1, 78 /* ENOSYS */);
		return;
	}
}

static void log_inspect(const struct arm64_vm *vm) {
	char *p = g_log, *end = g_log + sizeof(g_log) - 2u;
	p = m_put_str(p, end, vm->is_arm64e ? "ARM64E_INFO plat=" : "ARM64_INFO plat=");
	p = m_put_u32(p, end, vm->bv_platform);
	p = m_put_str(p, end, " minos="); p = m_put_u32(p, end, vm->bv_minos >> 16);
	*p++ = '.'; p = m_put_u32(p, end, (vm->bv_minos >> 8) & 0xffu);
	p = m_put_str(p, end, " dylibs="); p = m_put_u32(p, end, vm->ndylibs_loaded);
	p = m_put_str(p, end, " fixups="); p = m_put_u32(p, end, vm->fixups_applied);
	*p++ = '\n'; *p = '\0';
	m_write_all(1, g_log, (size_t)(p - g_log));
}

int c_main(int argc, char **argv) {
	int err = 0;
	g_con_fd = sys3_cf(5, (uint32_t)"/dev/console", O_RDWR, 0u, &err);

	int inspect = 0, arg_i = 1;
	if (argc >= 3 && m_streq(argv[1], "--inspect")) { inspect = 1; arg_i = 2; }
	if (arg_i >= argc) {
		con_puts("ARM64RUN_USAGE");
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x64;
	}

	uint32_t fsz = 0u;
	if (read_path_into(argv[arg_i], g_file_buf, sizeof(g_file_buf), &fsz) != 0) {
		con_puts("ARM64RUN_OPEN_ERR");
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x65;
	}

	int gargc = argc - arg_i;
	const char *gargv[16];
	if (gargc > 16) gargc = 16;
	for (int i = 0; i < gargc; i++) gargv[i] = argv[arg_i + i];

	int lrc = a64_load_and_link(&g_vm, g_file_buf, fsz,
	    g_img_arena, sizeof(g_img_arena),
	    g_stack_buf, sizeof(g_stack_buf),
	    g_mmap_pool, sizeof(g_mmap_pool),
	    g_dylib_bufs, 65536u,
	    gargc, gargv, (const struct arm64_host_ops *)0,
	    &g_main_img, g_dylib_imgs);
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

	int crc = a64_run_ctors(&g_vm, &g_main_img, g_dylib_imgs);
	if (crc == 0 && !g_vm.halted) {
		crc = a64_run(&g_vm);
	}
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
	return crc;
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
