/*
 * /extra/arm64run: 32-bit ARMv7k (0-blx) host runtime executing genuine 64-bit
 * ARM64 / ARM64e / Universal (FAT_MAGIC) iOS 18.0 Mach-O executables with full
 * transitive dylib DAG loading, re-exports, @rpath resolution, dlopen/dlsym,
 * ObjC runtime image introspection, IEEE-754 FP64/FP32 + AdvSIMD + LSE +
 * PAC/BTI compat, free-list mmap/munmap, and full Darwin BSD/net/kqueue bridge.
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

/* arm64run dyld hypercalls (non-overlapping with Darwin BSD 0..600 & Mach traps <0) */
#define A64_HC_DLOPEN           0x180001u
#define A64_HC_DLSYM            0x180002u
#define A64_HC_DLCLOSE          0x180003u
#define A64_HC_IMAGE_COUNT      0x180004u
#define A64_HC_IMAGE_HEADER     0x180005u

static struct arm64_vm g_vm;
static struct a64_loaded_img g_main_img;
static struct a64_loaded_img g_dylib_imgs[A64_MAX_DYLIBS];
static uint8_t g_file_buf[262144];
static uint8_t g_dylib_bufs[A64_MAX_DYLIBS * 65536u];
static uint8_t g_img_arena[1048576];
static uint32_t g_arena_used = 0u;
static uint8_t g_stack_buf[A64_STACK_SIZE];
static uint8_t g_mmap_pool[524288];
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

static int a64_starts_with(const char *s, const char *p) {
	while (*p) { if (*s++ != *p++) return 0; }
	return 1;
}

int host_load_dylib(const char *install_name, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz) {
	if (a64_streq(install_name, "/usr/lib/libSystem.B.dylib") ||
	    a64_streq(install_name, "/usr/lib/system/libsystem_kernel.dylib")) {
		return read_path_into("/extra/libSystem64.dylib", out_buf, cap, out_sz);
	}
	if (a64_streq(install_name, "/usr/lib/libobjc.A.dylib")) {
		return read_path_into("/extra/libobjc64.dylib", out_buf, cap, out_sz);
	}
	if (a64_streq(install_name, "/System/Library/Frameworks/Foundation.framework/Foundation")) {
		return read_path_into("/extra/Foundation64.dylib", out_buf, cap, out_sz);
	}
	if (a64_streq(install_name, "/System/Library/Frameworks/UIKit.framework/UIKit")) {
		return read_path_into("/extra/UIKit64.dylib", out_buf, cap, out_sz);
	}
	if (a64_starts_with(install_name, "@rpath/") ||
	    a64_starts_with(install_name, "@executable_path/") ||
	    a64_starts_with(install_name, "@loader_path/")) {
		char path[128];
		const char *bn = a64_basename(install_name);
		char *p = path, *end = path + sizeof(path) - 1u;
		p = m_put_str(p, end, "/extra/");
		p = m_put_str(p, end, bn);
		*p = '\0';
		return read_path_into(path, out_buf, cap, out_sz);
	}
	if (read_path_into(install_name, out_buf, cap, out_sz) == 0) return 0;
	{
		char path[128];
		const char *bn = a64_basename(install_name);
		char *p = path, *end = path + sizeof(path) - 1u;
		p = m_put_str(p, end, "/extra/");
		p = m_put_str(p, end, bn);
		*p = '\0';
		return read_path_into(path, out_buf, cap, out_sz);
	}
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
	a64_st32(s64 + 0, a64_ld32(s32 + 0));
	a64_st16(s64 + 4, a64_ld16(s32 + 4));
	a64_st16(s64 + 6, a64_ld16(s32 + 6));
	a64_st64(s64 + 8, a64_ld64(s32 + 8));
	a64_st32(s64 + 16, a64_ld32(s32 + 16));
	a64_st32(s64 + 20, a64_ld32(s32 + 20));
	a64_st32(s64 + 24, a64_ld32(s32 + 24));
	a64_st64(s64 + 32, (uint64_t)a64_ld32(s32 + 28));
	a64_st64(s64 + 40, (uint64_t)a64_ld32(s32 + 32));
	a64_st64(s64 + 48, (uint64_t)a64_ld32(s32 + 36));
	a64_st64(s64 + 56, (uint64_t)a64_ld32(s32 + 40));
	a64_st64(s64 + 64, (uint64_t)a64_ld32(s32 + 44));
	a64_st64(s64 + 72, (uint64_t)a64_ld32(s32 + 48));
	a64_st64(s64 + 80, (uint64_t)a64_ld32(s32 + 52));
	a64_st64(s64 + 88, (uint64_t)a64_ld32(s32 + 56));
	a64_st64(s64 + 96, a64_ld64(s32 + 60));
	a64_st64(s64 + 104, a64_ld64(s32 + 68));
	a64_st32(s64 + 112, a64_ld32(s32 + 76));
	a64_st32(s64 + 116, a64_ld32(s32 + 80));
}

void host_syscall64(struct arm64_vm *vm) {
	uint32_t num = (uint32_t)vm->x[16];
	int err = 0;
	int32_t rc = 0;

	switch (num) {
	case A64_HC_DLOPEN: {
		const char *path = (const char *)a64_g2h(vm, vm->x[0], 1u, 0);
		if (!path) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return; }
		uint64_t h = a64_dlopen_runtime(vm, path, g_dylib_imgs, g_img_arena, sizeof(g_img_arena), &g_arena_used, g_dylib_bufs, 65536u);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = h; return;
	}
	case A64_HC_DLSYM: {
		const char *sym = (const char *)a64_g2h(vm, vm->x[1], 1u, 0);
		if (!sym) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return; }
		uint64_t addr = a64_dlsym_runtime(g_dylib_imgs, vm->ndylibs_loaded, vm->x[0], sym);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = addr; return;
	}
	case A64_HC_DLCLOSE: {
		uint64_t h = vm->x[0];
		if (h >= 1ull && h <= (uint64_t)vm->ndylibs_loaded) {
			if (g_dylib_imgs[h - 1ull].refcnt > 0u) g_dylib_imgs[h - 1ull].refcnt--;
		}
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
	}
	case A64_HC_IMAGE_COUNT:
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(1u + vm->ndylibs_loaded); return;
	case A64_HC_IMAGE_HEADER: {
		uint32_t idx = (uint32_t)vm->x[0];
		vm->nzcv &= ~A64_NZCV_C;
		if (idx == 0u) vm->x[0] = g_main_img.text_base;
		else if (idx <= vm->ndylibs_loaded) vm->x[0] = g_dylib_imgs[idx - 1u].text_base;
		else vm->x[0] = 0ull;
		return;
	}
	case 1u:
		vm->exit_code = (int)(vm->x[0] & 0xffull);
		vm->halted = 1;
		return;
	case 2u: { /* fork() */
		int32_t is_child = 0;
		rc = sys0_pair_cf(2, &is_child, &err);
		if (err != 0) { a64_ret_bsd(vm, -1, err); return; }
		vm->nzcv &= ~A64_NZCV_C;
		if (is_child) { vm->x[0] = 0ull; vm->x[1] = 1ull; }
		else { vm->x[0] = (uint64_t)(uint32_t)rc; vm->x[1] = 0ull; }
		return;
	}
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
	case 7u: { /* wait4(pid, status, options, rusage) */
		uint8_t *sp = vm->x[1] ? a64_g2h(vm, vm->x[1], 4u, 1) : (uint8_t *)0;
		if (vm->x[1] && !sp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(7, (uint32_t)vm->x[0], (uint32_t)sp, (uint32_t)vm->x[2], 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 9u: case 57u: case 128u: { /* link / symlink / rename */
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0), *p2 = a64_g2h(vm, vm->x[1], 1u, 0);
		if (!p1 || !p2) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf((int32_t)num, (uint32_t)p1, (uint32_t)p2, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 10u: case 12u: case 137u: {
		uint8_t *hp = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys1_cf((int32_t)num, (uint32_t)hp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 15u: case 33u: case 136u: { /* chmod / access / mkdir */
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf((int32_t)num, (uint32_t)p1, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 20u: a64_ret_bsd(vm, sys0(20), 0); return;
	case 24u: a64_ret_bsd(vm, sys0(24), 0); return;
	case 25u: a64_ret_bsd(vm, sys0(25), 0); return;
	case 29u: { /* recvfrom(s, buf, len, flags, from, fromlenptr) */
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		uint8_t *flp = vm->x[5] ? a64_g2h(vm, vm->x[5], 4u, 1) : (uint8_t *)0;
		uint32_t fl = flp ? a64_ld32(flp) : 0u;
		uint8_t *fr = (vm->x[4] && fl) ? a64_g2h(vm, vm->x[4], fl, 1) : (uint8_t *)0;
		if ((len && !bp) || (vm->x[5] && !flp) || (vm->x[4] && fl && !fr)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf(29, (uint32_t)vm->x[0], (uint32_t)bp, len, (uint32_t)vm->x[3], (uint32_t)fr, (uint32_t)flp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 30u: case 31u: case 32u: { /* accept / getpeername / getsockname */
		uint8_t *alp = vm->x[2] ? a64_g2h(vm, vm->x[2], 4u, 1) : (uint8_t *)0;
		uint32_t al = alp ? a64_ld32(alp) : 0u;
		uint8_t *ap = (vm->x[1] && al) ? a64_g2h(vm, vm->x[1], al, 1) : (uint8_t *)0;
		if ((vm->x[2] && !alp) || (vm->x[1] && al && !ap)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)ap, (uint32_t)alp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 39u: a64_ret_bsd(vm, sys0(39), 0); return;
	case 41u: rc = sys1_cf(41, (uint32_t)vm->x[0], &err); a64_ret_bsd(vm, rc, err); return;
	case 42u: { /* pipe(): returns rfd in x0, wfd in x1 */
		int32_t wfd = -1;
		rc = sys0_pair_cf(42, &wfd, &err);
		if (err != 0) { a64_ret_bsd(vm, -1, err); return; }
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = (uint64_t)(uint32_t)rc;
		vm->x[1] = (uint64_t)(uint32_t)wfd;
		return;
	}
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
	case 58u: { /* readlink(path, buf, len) */
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		if (!p1 || (len && !bp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(58, (uint32_t)p1, (uint32_t)bp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 59u: { /* execve(path, argv64, envp64) */
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		char *av32[16], *ev32[16];
		int ac = 0, ec = 0;
		if (vm->x[1]) {
			while (ac < 15) {
				uint8_t *slot = a64_g2h(vm, vm->x[1] + (uint64_t)ac * 8u, 8u, 0);
				if (!slot) break;
				uint64_t gp = a64_ld64(slot);
				if (!gp) break;
				uint8_t *sp = a64_g2h(vm, gp, 1u, 0);
				if (!sp) { a64_ret_bsd(vm, -1, 14); return; }
				av32[ac++] = (char *)sp;
			}
		}
		av32[ac] = (char *)0;
		if (vm->x[2]) {
			while (ec < 15) {
				uint8_t *slot = a64_g2h(vm, vm->x[2] + (uint64_t)ec * 8u, 8u, 0);
				if (!slot) break;
				uint64_t gp = a64_ld64(slot);
				if (!gp) break;
				uint8_t *sp = a64_g2h(vm, gp, 1u, 0);
				if (!sp) { a64_ret_bsd(vm, -1, 14); return; }
				ev32[ec++] = (char *)sp;
			}
		}
		ev32[ec] = (char *)0;
		rc = sys3_cf(59, (uint32_t)p1, (uint32_t)av32, (uint32_t)ev32, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 73u: { /* munmap */
		(void)a64_guest_munmap(vm, vm->x[0], vm->x[1]);
		a64_ret_bsd(vm, 0, 0); return;
	}
	case 74u: { /* mprotect */
		int mrc = a64_guest_mprotect(vm, vm->x[0], vm->x[1], (uint32_t)vm->x[2]);
		a64_ret_bsd(vm, mrc, mrc ? 12 : 0); return;
	}
	case 90u: rc = sys2_cf(90, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err); a64_ret_bsd(vm, rc, err); return;
	case 92u: rc = sys3_cf(92, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err); a64_ret_bsd(vm, rc, err); return;
	case 93u: { /* select(nd, in, out, ex, tv) */
		uint8_t tv32[8];
		uint8_t *in_p = vm->x[1] ? a64_g2h(vm, vm->x[1], 128u, 1) : (uint8_t *)0;
		uint8_t *ou_p = vm->x[2] ? a64_g2h(vm, vm->x[2], 128u, 1) : (uint8_t *)0;
		uint8_t *ex_p = vm->x[3] ? a64_g2h(vm, vm->x[3], 128u, 1) : (uint8_t *)0;
		uint8_t *tv64 = vm->x[4] ? a64_g2h(vm, vm->x[4], 16u, 0) : (uint8_t *)0;
		if (tv64) { a64_st32(tv32, (uint32_t)a64_ld64(tv64)); a64_st32(tv32 + 4, (uint32_t)a64_ld64(tv64 + 8)); }
		rc = sys5_cf(93, (uint32_t)vm->x[0], (uint32_t)in_p, (uint32_t)ou_p, (uint32_t)ex_p, tv64 ? (uint32_t)tv32 : 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 97u: /* socket */
		rc = sys3_cf(97, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 98u: case 104u: { /* connect / bind */
		uint32_t al = (uint32_t)vm->x[2];
		uint8_t *ap = al ? a64_g2h(vm, vm->x[1], al, 0) : (uint8_t *)0;
		if (al && !ap) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)ap, al, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 105u: { /* setsockopt */
		uint32_t vl = (uint32_t)vm->x[4];
		uint8_t *vp = vl ? a64_g2h(vm, vm->x[3], vl, 0) : (uint8_t *)0;
		if (vl && !vp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(105, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)vp, vl, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 106u: case 124u: case 134u: /* listen / fchmod / shutdown */
		rc = sys2_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 116u: {
		uint8_t tv32[8];
		uint8_t *tv64 = vm->x[0] ? a64_g2h(vm, vm->x[0], 16u, 1) : (uint8_t *)0;
		if (vm->x[0] && !tv64) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(116, tv64 ? (uint32_t)tv32 : 0u, 0u, &err);
		if (err == 0 && tv64) { a64_st64(tv64, a64_ld32(tv32)); a64_st64(tv64 + 8, a64_ld32(tv32 + 4)); }
		a64_ret_bsd(vm, rc, err); return;
	}
	case 118u: { /* getsockopt */
		uint8_t *vlp = vm->x[4] ? a64_g2h(vm, vm->x[4], 4u, 1) : (uint8_t *)0;
		uint32_t vl = vlp ? a64_ld32(vlp) : 0u;
		uint8_t *vp = (vm->x[3] && vl) ? a64_g2h(vm, vm->x[3], vl, 1) : (uint8_t *)0;
		if ((vm->x[4] && !vlp) || (vm->x[3] && vl && !vp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(118, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)vp, (uint32_t)vlp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 133u: { /* sendto */
		uint32_t len = (uint32_t)vm->x[2], tol = (uint32_t)vm->x[5];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 0) : (uint8_t *)0;
		uint8_t *tp = (vm->x[4] && tol) ? a64_g2h(vm, vm->x[4], tol, 0) : (uint8_t *)0;
		if ((len && !bp) || (vm->x[4] && tol && !tp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf(133, (uint32_t)vm->x[0], (uint32_t)bp, len, (uint32_t)vm->x[3], (uint32_t)tp, tol, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 153u: case 154u: { /* pread / pwrite (32-bit armv7k AAPCS: r3=pad, r4:r5=off64) */
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, num == 153u) : (uint8_t *)0;
		if (len && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t olo = (uint32_t)(vm->x[3] & 0xffffffffull), ohi = (uint32_t)(vm->x[3] >> 32);
		rc = sys6_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)bp, len, 0u, olo, ohi, &err);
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
		uint64_t len = vm->x[1];
		uint32_t flags = (uint32_t)vm->x[3];
		int32_t fd = (int32_t)(uint32_t)vm->x[4];
		uint64_t gva = a64_guest_mmap(vm, len);
		if (gva == (uint64_t)-1) { a64_ret_bsd(vm, -1, 12); return; }
		if (fd >= 0 && (flags & 0x1000u /* MAP_ANON */) == 0u && len > 0ull) {
			uint8_t *hp = a64_g2h(vm, gva, len, 1);
			if (hp) {
				uint32_t olo = (uint32_t)(vm->x[5] & 0xffffffffull), ohi = (uint32_t)(vm->x[5] >> 32);
				(void)sys6_cf(153, (uint32_t)fd, (uint32_t)hp, (uint32_t)len, 0u, olo, ohi, &err);
			}
		}
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = gva; return;
	}
	case 199u: {
		uint32_t olo = (uint32_t)(vm->x[1] & 0xffffffffull), ohi = (uint32_t)(vm->x[1] >> 32);
		rc = sys4_cf(199, (uint32_t)vm->x[0], olo, ohi, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 201u: { /* ftruncate(fd, len64) with armv7k AAPCS r1=0 pad */
		uint32_t llo = (uint32_t)(vm->x[1] & 0xffffffffull), lhi = (uint32_t)(vm->x[1] >> 32);
		rc = sys4_cf(201, (uint32_t)vm->x[0], 0u, llo, lhi, &err);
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
	case 230u: { /* poll(fds, nfds, timeout) */
		uint32_t nfds = (uint32_t)vm->x[1];
		uint8_t *fp = (vm->x[0] && nfds && nfds <= 64u) ? a64_g2h(vm, vm->x[0], nfds * 8u, 1) : (uint8_t *)0;
		if (vm->x[0] && nfds && !fp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(230, (uint32_t)fp, nfds, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 336u: {
		uint32_t bsz = (uint32_t)vm->x[4];
		uint8_t *bp = (vm->x[3] && bsz) ? a64_g2h(vm, vm->x[3], bsz, 1) : (uint8_t *)0;
		if (vm->x[3] && bsz && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint64_t arg = vm->x[2];
		rc = sys6_cf(336, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)arg, (uint32_t)(arg >> 32), (uint32_t)bp, bsz, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 338u: case 339u: case 340u: {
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
	case 344u: { /* getdirentries64(fd, buf, bufsize, pos64_ptr) */
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		uint8_t *pp = vm->x[3] ? a64_g2h(vm, vm->x[3], 8u, 1) : (uint8_t *)0;
		if ((len && !bp) || (vm->x[3] && !pp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(344, (uint32_t)vm->x[0], (uint32_t)bp, len, (uint32_t)pp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 362u: a64_ret_bsd(vm, sys0(362), 0); return;
	case 363u: { /* kevent: translate 32 B user64_kevent <-> 20 B user32_kevent */
		uint8_t cl32[16 * 20], el32[16 * 20], ts32[8];
		int nch = (int)vm->x[2], nev = (int)vm->x[4];
		if (nch < 0 || nch > 16 || nev < 0 || nev > 16) { a64_ret_bsd(vm, -1, 22); return; }
		if (nch > 0) {
			uint8_t *cl64 = a64_g2h(vm, vm->x[1], (uint64_t)nch * 32u, 0);
			if (!cl64) { a64_ret_bsd(vm, -1, 14); return; }
			for (int i = 0; i < nch; i++) {
				const uint8_t *s = cl64 + i * 32;
				uint8_t *d = cl32 + i * 20;
				a64_st32(d + 0, (uint32_t)a64_ld64(s + 0));
				a64_st16(d + 4, a64_ld16(s + 8));
				a64_st16(d + 6, a64_ld16(s + 10));
				a64_st32(d + 8, a64_ld32(s + 12));
				a64_st32(d + 12, (uint32_t)a64_ld64(s + 16));
				a64_st32(d + 16, (uint32_t)a64_ld64(s + 24));
			}
		}
		uint8_t *el64 = (nev > 0 && vm->x[3]) ? a64_g2h(vm, vm->x[3], (uint64_t)nev * 32u, 1) : (uint8_t *)0;
		if (nev > 0 && vm->x[3] && !el64) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t *ts64 = vm->x[5] ? a64_g2h(vm, vm->x[5], 16u, 0) : (uint8_t *)0;
		if (ts64) { a64_st32(ts32, (uint32_t)a64_ld64(ts64)); a64_st32(ts32 + 4, (uint32_t)a64_ld64(ts64 + 8)); }
		rc = sys6_cf(363, (uint32_t)vm->x[0], nch ? (uint32_t)cl32 : 0u, (uint32_t)nch, el64 ? (uint32_t)el32 : 0u, (uint32_t)nev, ts64 ? (uint32_t)ts32 : 0u, &err);
		if (err == 0 && rc > 0 && el64) {
			for (int i = 0; i < rc && i < nev; i++) {
				const uint8_t *s = el32 + i * 20;
				uint8_t *d = el64 + i * 32;
				a64_st64(d + 0, (uint64_t)a64_ld32(s + 0));
				a64_st16(d + 8, a64_ld16(s + 4));
				a64_st16(d + 10, a64_ld16(s + 6));
				a64_st32(d + 12, a64_ld32(s + 8));
				a64_st64(d + 16, (uint64_t)(int64_t)(int32_t)a64_ld32(s + 12));
				a64_st64(d + 24, (uint64_t)a64_ld32(s + 16));
			}
		}
		a64_ret_bsd(vm, rc, err); return;
	}
	case 369u: { /* kevent64 (48 B identical layout on 32-bit & 64-bit ARM) */
		int nch = (int)vm->x[2], nev = (int)vm->x[4];
		if (nch < 0 || nch > 32 || nev < 0 || nev > 32) { a64_ret_bsd(vm, -1, 22); return; }
		uint8_t *cl = (nch > 0 && vm->x[1]) ? a64_g2h(vm, vm->x[1], (uint64_t)nch * 48u, 0) : (uint8_t *)0;
		uint8_t *el = (nev > 0 && vm->x[3]) ? a64_g2h(vm, vm->x[3], (uint64_t)nev * 48u, 1) : (uint8_t *)0;
		if ((nch > 0 && !cl) || (nev > 0 && !el)) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t ts32[8];
		uint8_t *ts64 = vm->x[6] ? a64_g2h(vm, vm->x[6], 16u, 0) : (uint8_t *)0;
		if (ts64) { a64_st32(ts32, (uint32_t)a64_ld64(ts64)); a64_st32(ts32 + 4, (uint32_t)a64_ld64(ts64 + 8)); }
		rc = sys7_cf(369, (uint32_t)vm->x[0], (uint32_t)cl, (uint32_t)nch, (uint32_t)el, (uint32_t)nev, (uint32_t)vm->x[5], ts64 ? (uint32_t)ts32 : 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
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
	p = m_put_str(p, end, vm->is_fat_univ ? "FAT_ARM64_INFO plat=" : (vm->is_arm64e ? "ARM64E_INFO plat=" : "ARM64_INFO plat="));
	p = m_put_u32(p, end, vm->bv_platform);
	p = m_put_str(p, end, " minos="); p = m_put_u32(p, end, vm->bv_minos >> 16);
	*p++ = '.'; p = m_put_u32(p, end, (vm->bv_minos >> 8) & 0xffu);
	p = m_put_str(p, end, " dylibs="); p = m_put_u32(p, end, vm->ndylibs_loaded);
	p = m_put_str(p, end, " fixups="); p = m_put_u32(p, end, vm->fixups_applied);
	*p++ = '\n'; *p = '\0';
	m_write_all(1, g_log, (size_t)(p - g_log));
}

int c_main(int argc, char **argv, char **envp) {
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

	int genvc = 0;
	const char *genvp[16];
	if (envp) {
		while (genvc < 15 && envp[genvc]) { genvp[genvc] = envp[genvc]; genvc++; }
	}

	g_arena_used = 0u;
	int lrc = a64_load_and_link_ex(&g_vm, g_file_buf, fsz,
	    g_img_arena, sizeof(g_img_arena), &g_arena_used,
	    g_stack_buf, sizeof(g_stack_buf),
	    g_mmap_pool, sizeof(g_mmap_pool),
	    g_dylib_bufs, 65536u,
	    gargc, gargv, genvc, genvp,
	    (const struct arm64_host_ops *)0,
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
		"add r2, r1, r0, lsl #2\n\t"
		"add r2, r2, #4\n\t"
		"bic sp, sp, #7\n\t"
		"bl _c_main\n\t"
		"mov r12, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
