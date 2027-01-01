/*
 * /extra/arm64run: 32-bit ARMv7k (0-blx) host runtime executing genuine 64-bit
 * ARM64 / ARM64e / Universal (FAT_MAGIC & FAT_MAGIC_64) iOS 18.0 Mach-O binaries.
 * Features:
 *   - Multi-core real XNU host threads (SYS_bsdthread_create 360) for guest pthreads/GCD
 *   - Zero-copy host mmap main-binary loader (removes 256 KB static file cap)
 *   - Transitive dylib DAG, classic LC_DYLD_INFO_ONLY & LC_DYLD_CHAINED_FIXUPS
 *   - Real @loader_path / @rpath resolution, dlopen/dlsym/dlclose/dladdr, TLV templates
 *   - Expanded Darwin 64->32 BSD/POSIX/at-dir/vector-IO/socket/kqueue/ulock bridge
 */
#include "msh_abi.h"
#include "arm64run_dyld.h"
#include "arm64run_dsc.h"
#include "arm64run_cs.h"
#include "arm64run_jit.h"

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

#define A64_HC_DLOPEN           0x180001u
#define A64_HC_DLSYM            0x180002u
#define A64_HC_DLCLOSE          0x180003u
#define A64_HC_IMAGE_COUNT      0x180004u
#define A64_HC_IMAGE_HEADER     0x180005u
#define A64_HC_DLADDR           0x180006u
#define A64_HC_THREAD_CREATE    0x180007u
#define A64_HC_THREAD_JOIN      0x180008u
#define A64_HC_YIELD            0x180009u
#define A64_HC_TLV_TEMPLATE     0x18000au
#define A64_HC_THREAD_DETACH    0x18000bu
#define A64_HC_IMAGE_NAME       0x18000cu
#define A64_HC_IMAGE_SLIDE      0x18000du
#define A64_HC_ICACHE_INVAL     0x18000eu

#define A64_DYLIB_BUF_STRIDE    458752u /* 448 KB per dylib (fits zstd 1.5.2) */
#define A64_MAX_THREADS         8u
#define A64_RTLD_DEFAULT        0xfffffffffffffffeull
#define A64_DLADDR_BASE         0x0000007ffe000000ull
#define A64_DLADDR_BUF_SZ       4096u

static struct arm64_vm g_vm;
static struct a64_jit_ctx g_jit;
static struct a64_dsc_ctx g_dsc;
static struct a64_cs_info g_cs;
static uint8_t g_dsc_buf[A64_DSC_MAX_SZ];
static struct a64_loaded_img g_main_img;
static struct a64_loaded_img g_dylib_imgs[A64_MAX_DYLIBS];
static uint8_t g_file_buf[262144];
static uint8_t g_dylib_bufs[A64_MAX_DYLIBS * A64_DYLIB_BUF_STRIDE];
static uint32_t g_dl_str_off = 0u;
static uint8_t g_img_arena[8388608]; /* 8.0 MB */
static uint32_t g_arena_used = 0u;
static uint8_t g_stack_buf[A64_STACK_SIZE];
static uint8_t g_mmap_pool[2097152]; /* 2.0 MB */
static uint8_t g_dladdr_page[A64_DLADDR_BUF_SZ];
static char g_log[256];
static int g_con_fd = -1;

struct a64_thr_slot {
	struct arm64_vm vm;
	volatile uint32_t active;
	volatile uint32_t detached;
	volatile uint32_t done;
	uint64_t retval;
	uint32_t seg_idx;
};
static struct a64_thr_slot g_threads[A64_MAX_THREADS];
static uint8_t g_thr_gstacks[A64_MAX_THREADS][A64_STACK_SIZE] __attribute__((aligned(16)));
static uint8_t g_thr_hstacks[A64_MAX_THREADS][16384] __attribute__((aligned(16)));
static volatile uint32_t g_thr_lock = 0u;
static volatile uint32_t g_thr_reg_done = 0u;
static volatile uint32_t g_spawn_slot = 0u;
static volatile uint32_t g_spawn_ack = 0u;
static uint32_t g_next_thr_slot = 0u;

static inline void host_swtch_pri(void) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = -59;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
}

static void a64_worker_entry(void) {
	uint32_t slot = g_spawn_slot;
	a64_dmb();
	g_spawn_ack = 1u;
	a64_dmb();
	sys4(516, 0x0101u, (uint32_t)&g_spawn_ack, 0u, 0u);
	if (slot < A64_MAX_THREADS) {
		struct a64_thr_slot *ts = &g_threads[slot];
		(void)a64_run_until_halt(&ts->vm);
		ts->retval = ts->vm.x[0];
		a64_dmb();
		ts->done = 1u;
		a64_dmb();
		sys4(516, 0x0101u, (uint32_t)&ts->done, 0u, 0u);
	}
	sys4(361, 0u, 0u, 0u, 0u); /* SYS_bsdthread_terminate */
	for (;;) {}
}

__attribute__((naked)) static void a64_pthread_tramp(void) {
	__asm__ volatile("b _a64_worker_entry\n\t");
}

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
void host_pac_seed(struct a64_pac_keys *pk) {
	uint8_t raw[80];
	int err = 0;
	if (sys2_cf(500 /* SYS_getentropy */, (uint32_t)raw, sizeof(raw), &err) == 0 && err == 0) {
		for (unsigned k = 0u; k < 5u; k++) {
			pk->k[k][0] = a64_ld64(raw + k * 16u);
			pk->k[k][1] = a64_ld64(raw + k * 16u + 8u);
		}
		pk->initialized = 1u;
		return;
	}
	a64_pac_init_fallback(pk, host_cntvct(&g_vm) ^ ((uint64_t)(uint32_t)sys0(20) << 16));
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

static int mmap_main_file(const char *path, const uint8_t **out_ptr, uint32_t *out_sz, int *out_mapped) {
	int err = 0;
	*out_mapped = 0;
	int fd = sys3_cf(5, (uint32_t)path, O_RDONLY, 0u, &err);
	if (fd < 0 || err != 0) return -1;
	uint8_t st32[128];
	a64_zero(st32, sizeof(st32));
	if (sys2_cf(339, (uint32_t)fd, (uint32_t)st32, &err) == 0 && err == 0) {
		/* ARMv7k AAPCS 4-byte pad at st32+60 precedes 8-byte aligned st_size */
		uint64_t fsz64 = a64_ld64(st32 + 64);
		if (fsz64 >= 32ull && fsz64 <= 0x00400000ull) {
			uint32_t alen = ((uint32_t)fsz64 + 4095u) & ~4095u;
			int32_t addr = sys7_cf(197, 0u, alen, 1u /* PROT_READ */, 2u /* MAP_PRIVATE */, (uint32_t)fd, 0u, 0u, &err);
			if (err == 0 && addr != -1 && addr != 0) {
				sys1(6, (uint32_t)fd);
				*out_ptr = (const uint8_t *)(uint32_t)addr;
				*out_sz = (uint32_t)fsz64;
				*out_mapped = 1;
				return 0;
			}
		}
	}
	sys1(6, (uint32_t)fd);
	uint32_t fsz = 0u;
	if (read_path_into(path, g_file_buf, sizeof(g_file_buf), &fsz) == 0) {
		*out_ptr = g_file_buf; *out_sz = fsz; return 0;
	}
	return -1;
}

static int a64_starts_with(const char *s, const char *p) {
	while (*p) { if (*s++ != *p++) return 0; }
	return 1;
}
static void dirname_of(const char *path, char out[128]) {
	int last = -1;
	for (int i = 0; path[i] && i < 126; i++) { out[i] = path[i]; if (path[i] == '/') last = i; }
	if (last > 0) out[last] = '\0';
	else if (last == 0) { out[0] = '/'; out[1] = '\0'; }
	else a64_strcpy_n(out, "/extra", 128u);
}
static int try_load_path(const char *cand, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz, char out_path[128]) {
	if (read_path_into(cand, out_buf, cap, out_sz) == 0) {
		if (out_path) a64_strcpy_n(out_path, cand, 128u);
		return 0;
	}
	return -1;
}
static int expand_token_path(const char *tmpl, const char *loader_dir, const char *exe_dir, char out[128]) {
	char *p = out, *end = out + 127;
	if (a64_starts_with(tmpl, "@loader_path/")) {
		p = m_put_str(p, end, loader_dir); p = m_put_str(p, end, tmpl + 12);
	} else if (a64_starts_with(tmpl, "@executable_path/")) {
		p = m_put_str(p, end, exe_dir); p = m_put_str(p, end, tmpl + 16);
	} else {
		p = m_put_str(p, end, tmpl);
	}
	*p = '\0';
	return 0;
}

uint64_t host_dsc_base(const char *path) {
	const struct a64_dsc_entry *e = a64_dsc_find(&g_dsc, path);
	return e ? e->cache_va : 0ull;
}

static int try_load_verified(const char *path, uint8_t *out_buf, uint32_t cap, uint32_t *out_sz, char out_path[128]) {
	if (try_load_path(path, out_buf, cap, out_sz, out_path) != 0) return 1;
	struct a64_cs_info dcs;
	if (a64_cs_verify(out_buf, *out_sz, &dcs) < 0 || !dcs.present) {
		con_puts("ARM64RUN_LV_REJECT!");
		return -1;
	}
	return 0;
}

int host_load_dylib_ex(
	const char *install_name,
	const struct a64_loaded_img *loader,
	const struct a64_loaded_img *main_img,
	uint8_t *out_buf, uint32_t cap, uint32_t *out_sz, char out_path[128])
{
	/* Resolve system frameworks directly from dyld_v1 arm64e shared cache @ 0x180000000 */
	const struct a64_dsc_entry *de = a64_dsc_find(&g_dsc, install_name);
	if (de && de->file_sz <= cap) {
		a64_copy(out_buf, g_dsc.buf + de->file_off, de->file_sz);
		*out_sz = de->file_sz;
		if (out_path) a64_strcpy_n(out_path, de->canon_path[0] ? de->canon_path : de->install_name, 128u);
		return 0;
	}
	const char *canon = a64_canon_sys_dylib(install_name);
	if (canon) {
		int rc = try_load_verified(canon, out_buf, cap, out_sz, out_path);
		return (rc == 0) ? 0 : -1;
	}

	char loader_dir[128], exe_dir[128], cand[128];
	dirname_of((loader && loader->resolved_path[0]) ? loader->resolved_path : "/extra", loader_dir);
	dirname_of((main_img && main_img->resolved_path[0]) ? main_img->resolved_path : "/extra", exe_dir);

	if (a64_starts_with(install_name, "@loader_path/") || a64_starts_with(install_name, "@executable_path/")) {
		expand_token_path(install_name, loader_dir, exe_dir, cand);
		int rc = try_load_verified(cand, out_buf, cap, out_sz, out_path);
		if (rc <= 0) return rc;
	}
	if (a64_starts_with(install_name, "@rpath/")) {
		const char *tail = install_name + 6;
		const struct a64_loaded_img *imgs[2] = { loader, main_img };
		for (int k = 0; k < 2; k++) {
			if (!imgs[k]) continue;
			for (uint32_t r = 0u; r < imgs[k]->n_rpaths; r++) {
				char base[128];
				expand_token_path(imgs[k]->rpaths[r], loader_dir, exe_dir, base);
				char *p = cand, *end = cand + 127;
				p = m_put_str(p, end, base); p = m_put_str(p, end, tail); *p = '\0';
				int rc = try_load_verified(cand, out_buf, cap, out_sz, out_path);
				if (rc <= 0) return rc;
			}
		}
	}
	{
		int rc = try_load_verified(install_name, out_buf, cap, out_sz, out_path);
		if (rc <= 0) return rc;
	}
	{
		char *p = cand, *end = cand + 127;
		p = m_put_str(p, end, "/extra/"); p = m_put_str(p, end, a64_basename(install_name)); *p = '\0';
		return (try_load_verified(cand, out_buf, cap, out_sz, out_path) == 0) ? 0 : -1;
	}
}

static void a64_ret_bsd(struct arm64_vm *vm, int32_t rc, int err) {
	if (err != 0) { vm->nzcv |= A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)err; }
	else { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(int64_t)rc; }
}

static void stat32_to_64(const uint8_t s32[128], uint8_t s64[144]) {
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
	/* Natural ARM AAPCS 4-byte pad sits at s32+60 before 8-byte aligned st_size */
	a64_st64(s64 + 96, a64_ld64(s32 + 64));
	a64_st64(s64 + 104, a64_ld64(s32 + 72));
	a64_st32(s64 + 112, a64_ld32(s32 + 80));
	a64_st32(s64 + 116, a64_ld32(s32 + 84));
	a64_st32(s64 + 120, a64_ld32(s32 + 88));
}

void host_syscall64(struct arm64_vm *vm) {
	struct arm64_shared *sh = a64_sh(vm);
	int32_t snum = (int32_t)(uint32_t)vm->x[16];
	uint32_t num = (uint32_t)snum;
	int err = 0; int32_t rc = 0;

	/* Negative Darwin Mach traps (verified against osfmk/kern/syscall_sw.c) */
	if (snum < 0) {
		int32_t mtrap = snum;
		if (mtrap == -26 || mtrap == -27 || mtrap == -28 || mtrap == -29 || mtrap == -50 || mtrap == -91) {
			register int32_t r0 __asm__("r0") = 0;
			register int32_t r12 __asm__("r12") = mtrap;
			__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		if (mtrap == -59 || mtrap == -60) {
			register int32_t r0 __asm__("r0") = (int32_t)vm->x[0];
			register int32_t r12 __asm__("r12") = mtrap;
			__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		if (mtrap == -89) { /* mach_timebase_info_trap(info) */
			uint8_t *ip = a64_g2h(vm, vm->x[0], 8u, 1);
			if (!ip) { vm->x[0] = 5ull; return; }
			register int32_t r0 __asm__("r0") = (int32_t)(uint32_t)ip;
			register int32_t r12 __asm__("r12") = -89;
			__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		if (mtrap == -90) { /* mach_wait_until_trap(uint64_t deadline) */
			register int32_t r0 __asm__("r0") = (int32_t)(uint32_t)vm->x[0];
			register int32_t r1 __asm__("r1") = (int32_t)(uint32_t)(vm->x[0] >> 32);
			register int32_t r12 __asm__("r12") = -90;
			__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		if (mtrap == -92 || mtrap == -94) {
			register int32_t r0 __asm__("r0") = (int32_t)vm->x[0];
			register int32_t r1 __asm__("r1") = (int32_t)vm->x[1];
			register int32_t r12 __asm__("r12") = mtrap;
			__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		if (mtrap == -93) { /* mk_timer_arm_trap(port, uint64_t expire) */
			register int32_t r0 __asm__("r0") = (int32_t)vm->x[0];
			register int32_t r1 __asm__("r1") = (int32_t)(uint32_t)vm->x[1];
			register int32_t r2 __asm__("r2") = (int32_t)(uint32_t)(vm->x[1] >> 32);
			register int32_t r12 __asm__("r12") = -93;
			__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r12) : "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		if (mtrap == -46) { /* pid_for_task(task, int *pid) */
			uint8_t *pp = a64_g2h(vm, vm->x[1], 4u, 1);
			if (!pp) { vm->x[0] = 5ull; return; }
			register int32_t r0 __asm__("r0") = (int32_t)vm->x[0];
			register int32_t r1 __asm__("r1") = (int32_t)(uint32_t)pp;
			register int32_t r12 __asm__("r12") = -46;
			__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
			vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(uint32_t)r0; return;
		}
		vm->x[0] = 46ull; /* KERN_NOT_SUPPORTED */
		return;
	}

	switch (num) {
	case A64_HC_DLOPEN: {
		if (vm->x[0] == 0ull) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = A64_RTLD_DEFAULT; return; }
		const char *path = (const char *)a64_g2h(vm, vm->x[0], 1u, 0);
		if (!path) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return; }
		uint64_t h = a64_dlopen_runtime(vm, path, &g_main_img, g_dylib_imgs, g_img_arena, sizeof(g_img_arena), &g_arena_used, g_dylib_bufs, A64_DYLIB_BUF_STRIDE);
		if (h != 0ull) {
			a64_spin_lock(&sh->vm_lock);
			uint32_t sidx = sh->inval_seq & (A64_INVAL_RING_SZ - 1u);
			sh->inval_ring[sidx].va = g_dylib_imgs[h - 1u].text_base;
			sh->inval_ring[sidx].len = 0x00100000u;
			a64_dmb();
			sh->inval_seq++;
			sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
			a64_spin_unlock(&sh->vm_lock);
		}
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = h; return;
	}
	case A64_HC_DLSYM: {
		const char *sym = (const char *)a64_g2h(vm, vm->x[1], 1u, 0);
		if (!sym) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return; }
		uint64_t caller_pc = vm->x[2] ? vm->x[2] : vm->x[30];
		vm->nzcv &= ~A64_NZCV_C;
		uint64_t sym_va = a64_dlsym_runtime_pc(&g_main_img, g_dylib_imgs, sh->ndylibs_loaded, vm->x[0], sym, caller_pc);
		if (sym_va && vm->x[0] != 0xffffffffffffffffull) {
			uint64_t cbase = 0ull;
			for (uint32_t i = 0u; i <= sh->ndylibs_loaded; i++) {
				const struct a64_loaded_img *im = (i == 0u) ? &g_main_img : &g_dylib_imgs[i - 1u];
				for (uint32_t s = 0u; s < im->n_seg_vma; s++) {
					if (caller_pc >= im->seg_vma[s] && caller_pc - im->seg_vma[s] < im->seg_vmsz[s]) { cbase = im->text_base; i = sh->ndylibs_loaded + 1u; break; }
				}
			}
			sym_va = a64_apply_interpose(sh, cbase, sym_va);
		}
		vm->x[0] = sym_va;
		return;
	}
	case A64_HC_DLCLOSE: {
		uint64_t h = vm->x[0];
		if (h >= 1ull && h <= (uint64_t)sh->ndylibs_loaded && g_dylib_imgs[h - 1ull].refcnt > 0u) g_dylib_imgs[h - 1ull].refcnt--;
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
	}
	case A64_HC_IMAGE_COUNT:
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(1u + sh->ndylibs_loaded); return;
	case A64_HC_IMAGE_HEADER: {
		uint32_t idx = (uint32_t)vm->x[0];
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = (idx == 0u) ? g_main_img.text_base : (idx <= sh->ndylibs_loaded) ? g_dylib_imgs[idx - 1u].text_base : 0ull;
		return;
	}
	case A64_HC_IMAGE_NAME: {
		uint32_t idx = (uint32_t)vm->x[0];
		const struct a64_loaded_img *im = (idx == 0u) ? &g_main_img : (idx <= sh->ndylibs_loaded) ? &g_dylib_imgs[idx - 1u] : (const struct a64_loaded_img *)0;
		if (!im) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return; }
		a64_spin_lock(&sh->vm_lock);
		if (g_dl_str_off > A64_DLADDR_BUF_SZ - 160u) g_dl_str_off = 0u;
		uint32_t fo = g_dl_str_off;
		a64_strcpy_n((char *)(g_dladdr_page + fo), im->resolved_path[0] ? im->resolved_path : im->install_name, 128u);
		g_dl_str_off += 128u;
		a64_spin_unlock(&sh->vm_lock);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = A64_DLADDR_BASE + fo; return;
	}
	case A64_HC_IMAGE_SLIDE: {
		uint32_t idx = (uint32_t)vm->x[0];
		const struct a64_loaded_img *im = (idx == 0u) ? &g_main_img : (idx <= sh->ndylibs_loaded) ? &g_dylib_imgs[idx - 1u] : (const struct a64_loaded_img *)0;
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = im ? im->slide : 0ull; return;
	}
	case A64_HC_DLADDR: {
		uint8_t *info = a64_g2h(vm, vm->x[1], 32u, 1);
		if (!info) { vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return; }
		const struct a64_loaded_img *img = (const struct a64_loaded_img *)0;
		const char *sname = (const char *)0; uint64_t saddr = 0ull;
		a64_spin_lock(&sh->vm_lock);
		int ok = a64_dladdr_lookup(&g_main_img, g_dylib_imgs, sh->ndylibs_loaded, vm->x[0], &img, &sname, &saddr);
		if (ok == 0 && img) {
			if (g_dl_str_off > A64_DLADDR_BUF_SZ - 320u) g_dl_str_off = 0u;
			uint32_t fo = g_dl_str_off;
			a64_strcpy_n((char *)(g_dladdr_page + fo), img->resolved_path[0] ? img->resolved_path : img->install_name, 128u);
			g_dl_str_off += 128u;
			uint64_t sn_gva = 0ull;
			if (sname) {
				uint32_t so = g_dl_str_off;
				a64_strcpy_n((char *)(g_dladdr_page + so), sname, 128u);
				sn_gva = A64_DLADDR_BASE + so;
				g_dl_str_off += 128u;
			}
			a64_st64(info + 0, A64_DLADDR_BASE + fo);
			a64_st64(info + 8, img->text_base);
			a64_st64(info + 16, sn_gva);
			a64_st64(info + 24, saddr);
		}
		a64_spin_unlock(&sh->vm_lock);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (ok == 0) ? 1ull : 0ull; return;
	}
	case A64_HC_THREAD_CREATE: {
		uint64_t entry_pc = vm->x[0], arg = vm->x[1], tcb = vm->x[2], flags = vm->x[3];
		a64_spin_lock(&g_thr_lock);
		if (!g_thr_reg_done) {
			int re = 0;
			(void)sys7_cf(366, (uint32_t)&a64_pthread_tramp, 0u, 0u, 0u, 0u, 0u, 0u, &re);
			g_thr_reg_done = 1u;
		}
		int slot = -1;
		for (uint32_t k = 0u; k < A64_MAX_THREADS; k++) {
			uint32_t i = (g_next_thr_slot + k) % A64_MAX_THREADS;
			if (!g_threads[i].active || (g_threads[i].detached && g_threads[i].done)) {
				slot = (int)i;
				g_next_thr_slot = (i + 1u) % A64_MAX_THREADS;
				break;
			}
		}
		if (slot < 0) { a64_spin_unlock(&g_thr_lock); a64_ret_bsd(vm, -1, 35 /* EAGAIN */); return; }
		struct a64_thr_slot *ts = &g_threads[slot];
		a64_zero(&ts->vm, sizeof(ts->vm));
		a64_zero(g_thr_gstacks[slot], A64_STACK_SIZE);
		uint64_t sbase = A64_STACK_BASE + (uint64_t)(slot + 1u) * A64_THREAD_STACK_STRIDE;
		a64_spin_lock(&sh->vm_lock);
		if (ts->seg_idx == 0u) {
			if (sh->nsegs >= A64_MAX_SEGS) { a64_spin_unlock(&sh->vm_lock); a64_spin_unlock(&g_thr_lock); a64_ret_bsd(vm, -1, 12); return; }
			uint32_t si = sh->nsegs;
			ts->seg_idx = si + 1u;
			sh->segs[si].vmaddr = sbase; sh->segs[si].vmsize = A64_STACK_SIZE;
			sh->segs[si].prot = 3u; sh->segs[si].host = g_thr_gstacks[slot];
			a64_dmb(); sh->nsegs = si + 1u; sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
		}
		a64_spin_unlock(&sh->vm_lock);
		ts->vm.sh = sh;
		ts->vm.max_steps = A64_DEFAULT_MAX_STEPS;
		ts->vm.thread_id = (uint32_t)(slot + 2u);
		ts->vm.pc = a64_strip_pac(vm, entry_pc);
		ts->vm.x[0] = arg;
		ts->vm.x[30] = A64_RET_SENTINEL;
		ts->vm.sp = (sbase + A64_STACK_SIZE - 256ull) & ~15ull;
		ts->vm.tpidr_el0 = tcb;
		if (tcb) {
			uint8_t *tcb_hp = a64_g2h(vm, tcb, 8u, 1);
			if (tcb_hp) a64_st64(tcb_hp, (uint64_t)(slot + 2u));
		}
		ts->retval = 0ull; ts->done = 0u; ts->detached = (flags & 1ull) ? 1u : 0u; ts->active = 1u;
		g_spawn_slot = (uint32_t)slot; g_spawn_ack = 0u;
		a64_dmb();
		int se = 0;
		sys5_cf(360, (uint32_t)&a64_worker_entry, (uint32_t)slot, (uint32_t)&g_thr_hstacks[slot][16384], (uint32_t)&g_thr_hstacks[slot][256], 0u, &se);
		for (uint32_t w = 0u; w < 200u && g_spawn_ack == 0u; w++) {
			(void)sys5_cf(515, 1u, (uint32_t)&g_spawn_ack, 0u, 0u, 10000u, &se);
		}
		a64_spin_unlock(&g_thr_lock);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = (uint64_t)(slot + 2u); return;
	}
	case A64_HC_THREAD_DETACH: {
		uint32_t tid = (uint32_t)vm->x[0];
		if (tid < 2u || tid >= 2u + A64_MAX_THREADS) { a64_ret_bsd(vm, -1, 3); return; }
		a64_spin_lock(&g_thr_lock);
		g_threads[tid - 2u].detached = 1u;
		a64_spin_unlock(&g_thr_lock);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
	}
	case A64_HC_THREAD_JOIN: {
		uint32_t tid = (uint32_t)vm->x[0];
		if (tid < 2u || tid >= 2u + A64_MAX_THREADS) { a64_ret_bsd(vm, -1, 3); return; }
		struct a64_thr_slot *ts = &g_threads[tid - 2u];
		for (uint32_t w = 0u; w < 500u && !ts->done; w++) {
			int we = 0;
			(void)sys5_cf(515, 1u, (uint32_t)&ts->done, 0u, 0u, 20000u, &we);
		}
		if (!ts->done) { a64_ret_bsd(vm, -1, 60 /* ETIMEDOUT */); return; }
		if (vm->x[1]) {
			uint8_t *rp = a64_g2h(vm, vm->x[1], 8u, 1);
			if (rp) a64_st64(rp, ts->retval);
		}
		a64_spin_lock(&g_thr_lock); ts->active = 0u; a64_spin_unlock(&g_thr_lock);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
	}
	case A64_HC_ICACHE_INVAL: {
		uint64_t iva = a64_strip_pac(vm, vm->x[0]);
		uint64_t ilen = vm->x[1];
		a64_spin_lock(&sh->vm_lock);
		uint32_t sidx = sh->inval_seq & (A64_INVAL_RING_SZ - 1u);
		sh->inval_ring[sidx].va = iva;
		sh->inval_ring[sidx].len = (uint32_t)((ilen > 0x01000000ull) ? 0x01000000ull : ilen);
		a64_dmb();
		sh->inval_seq++;
		a64_spin_unlock(&sh->vm_lock);
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
	}
	case A64_HC_YIELD:
		host_swtch_pri();
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
	case A64_HC_TLV_TEMPLATE: {
		uint64_t key = vm->x[0];
		uint8_t *out = a64_g2h(vm, vm->x[1], 24u, 1);
		if (!out) { a64_ret_bsd(vm, -1, 14); return; }
		for (uint32_t i = 0u; i < sh->ntlv_tmpls; i++) {
			if (sh->tlv_tmpls[i].key == key) {
				a64_st64(out + 0, sh->tlv_tmpls[i].data_va);
				a64_st64(out + 8, sh->tlv_tmpls[i].data_size);
				a64_st64(out + 16, sh->tlv_tmpls[i].total_size);
				vm->nzcv &= ~A64_NZCV_C; vm->x[0] = 0ull; return;
			}
		}
		a64_ret_bsd(vm, -1, 2); return;
	}
	case 1u:
		vm->exit_code = (int)(vm->x[0] & 0xffull); vm->halted = 1; return;
	case 2u: {
		int32_t is_child = 0;
		rc = sys0_pair_cf(2, &is_child, &err);
		if (err != 0) { a64_ret_bsd(vm, -1, err); return; }
		if (is_child) {
			/* Child does not inherit VM_INHERIT_NONE JIT alias; run child cleanly in interpreter. */
			g_jit.code_va = 0u;
			g_jit.rw_va = 0u;
			g_jit.disabled = 1u;
		}
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = is_child ? 0ull : (uint64_t)(uint32_t)rc;
		vm->x[1] = is_child ? 1ull : 0ull;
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
	case 7u: {
		uint8_t *sp = vm->x[1] ? a64_g2h(vm, vm->x[1], 4u, 1) : (uint8_t *)0;
		if (vm->x[1] && !sp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(7, (uint32_t)vm->x[0], (uint32_t)sp, (uint32_t)vm->x[2], 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 9u: case 57u: case 128u: {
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
	case 13u: case 60u: case 95u: /* fchdir / umask / fsync */
		rc = sys1_cf((int32_t)num, (uint32_t)vm->x[0], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 15u: case 33u: case 136u: {
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf((int32_t)num, (uint32_t)p1, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 20u: a64_ret_bsd(vm, sys0(20), 0); return;
	case 24u: a64_ret_bsd(vm, sys0(24), 0); return;
	case 25u: a64_ret_bsd(vm, sys0(25), 0); return;
	case 27u: case 28u: { /* recvmsg / sendmsg: translate 48 B user64_msghdr <-> 28 B user32_msghdr */
		uint8_t *m64 = a64_g2h(vm, vm->x[1], 48u, num == 27u);
		if (!m64) { a64_ret_bsd(vm, -1, 14); return; }
		uint64_t name_va = a64_ld64(m64 + 0); uint32_t namelen = a64_ld32(m64 + 8);
		uint64_t iov_va = a64_ld64(m64 + 16); uint32_t iovlen = a64_ld32(m64 + 24);
		uint64_t ctl_va = a64_ld64(m64 + 32); uint32_t ctllen = a64_ld32(m64 + 40);
		uint32_t mflags = a64_ld32(m64 + 44);
		if (iovlen > 16u) { a64_ret_bsd(vm, -1, 22); return; }
		uint8_t *namep = (name_va && namelen) ? a64_g2h(vm, name_va, namelen, num == 27u) : (uint8_t *)0;
		uint8_t *ctlp = (ctl_va && ctllen) ? a64_g2h(vm, ctl_va, ctllen, num == 27u) : (uint8_t *)0;
		if ((name_va && namelen && !namep) || (ctl_va && ctllen && !ctlp)) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t iv32[32];
		if (iovlen > 0u) {
			uint8_t *iv64 = a64_g2h(vm, iov_va, (uint64_t)iovlen * 16u, 0);
			if (!iv64) { a64_ret_bsd(vm, -1, 14); return; }
			for (uint32_t i = 0u; i < iovlen; i++) {
				uint64_t base = a64_ld64(iv64 + i * 16u), len = a64_ld64(iv64 + i * 16u + 8u);
				uint8_t *hp = len ? a64_g2h(vm, base, len, num == 27u) : (uint8_t *)0;
				if (len && !hp) { a64_ret_bsd(vm, -1, 14); return; }
				iv32[i * 2u] = (uint32_t)hp;
				iv32[i * 2u + 1u] = (uint32_t)len;
			}
		}
		uint8_t m32[28];
		a64_st32(m32 + 0, (uint32_t)namep); a64_st32(m32 + 4, namelen);
		a64_st32(m32 + 8, iovlen ? (uint32_t)iv32 : 0u); a64_st32(m32 + 12, iovlen);
		a64_st32(m32 + 16, (uint32_t)ctlp); a64_st32(m32 + 20, ctllen);
		a64_st32(m32 + 24, mflags);
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)m32, (uint32_t)vm->x[2], &err);
		if (err == 0 && num == 27u) {
			a64_st32(m64 + 8, a64_ld32(m32 + 4));
			a64_st32(m64 + 40, a64_ld32(m32 + 20));
			a64_st32(m64 + 44, a64_ld32(m32 + 24));
		}
		a64_ret_bsd(vm, rc, err); return;
	}
	case 29u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		uint8_t *flp = vm->x[5] ? a64_g2h(vm, vm->x[5], 4u, 1) : (uint8_t *)0;
		uint32_t fl = flp ? a64_ld32(flp) : 0u;
		uint8_t *fr = (vm->x[4] && fl) ? a64_g2h(vm, vm->x[4], fl, 1) : (uint8_t *)0;
		if ((len && !bp) || (vm->x[5] && !flp) || (vm->x[4] && fl && !fr)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf(29, (uint32_t)vm->x[0], (uint32_t)bp, len, (uint32_t)vm->x[3], (uint32_t)fr, (uint32_t)flp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 30u: case 31u: case 32u: {
		uint8_t *alp = vm->x[2] ? a64_g2h(vm, vm->x[2], 4u, 1) : (uint8_t *)0;
		uint32_t al = alp ? a64_ld32(alp) : 0u;
		uint8_t *ap = (vm->x[1] && al) ? a64_g2h(vm, vm->x[1], al, 1) : (uint8_t *)0;
		if ((vm->x[2] && !alp) || (vm->x[1] && al && !ap)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)ap, (uint32_t)alp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 34u: { /* chflags(path, flags) */
		uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(34, (uint32_t)p, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 35u: /* fchflags(fd, flags) */
		rc = sys2_cf(35, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 37u: /* kill(pid, signum, posix) */
		rc = sys3_cf(37, (uint32_t)vm->x[0], (uint32_t)vm->x[1], 1u, &err);
		a64_ret_bsd(vm, rc, err); return;
	case 39u: a64_ret_bsd(vm, sys0(39), 0); return;
	case 41u: rc = sys1_cf(41, (uint32_t)vm->x[0], &err); a64_ret_bsd(vm, rc, err); return;
	case 42u: {
		int32_t wfd = -1;
		rc = sys0_pair_cf(42, &wfd, &err);
		if (err != 0) { a64_ret_bsd(vm, -1, err); return; }
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = (uint64_t)(uint32_t)rc; vm->x[1] = (uint64_t)(uint32_t)wfd;
		return;
	}
	case 43u: a64_ret_bsd(vm, sys0(43), 0); return;
	case 47u: a64_ret_bsd(vm, sys0(47), 0); return;
	case 48u: { /* sigprocmask */
		uint8_t *np = vm->x[1] ? a64_g2h(vm, vm->x[1], 4u, 0) : (uint8_t *)0;
		uint8_t *op = vm->x[2] ? a64_g2h(vm, vm->x[2], 4u, 1) : (uint8_t *)0;
		rc = sys3_cf(48, (uint32_t)vm->x[0], (uint32_t)np, (uint32_t)op, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 54u: {
		uint32_t cmd = (uint32_t)vm->x[1], sz = (cmd >> 16) & 0x1fffu;
		uint8_t *hp = (sz > 0u) ? a64_g2h(vm, vm->x[2], sz, 1) : (uint8_t *)(uint32_t)vm->x[2];
		if (sz > 0u && !hp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(54, (uint32_t)vm->x[0], cmd, (uint32_t)hp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 58u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		if (!p1 || (len && !bp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(58, (uint32_t)p1, (uint32_t)bp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 59u: {
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		char *av32[16], *ev32[16]; int ac = 0, ec = 0;
		if (vm->x[1]) {
			while (ac < 15) {
				uint8_t *slot = a64_g2h(vm, vm->x[1] + (uint64_t)ac * 8u, 8u, 0);
				if (!slot) break;
				uint64_t gp = a64_ld64(slot); if (!gp) break;
				uint8_t *sp = a64_g2h(vm, gp, 1u, 0); if (!sp) { a64_ret_bsd(vm, -1, 14); return; }
				av32[ac++] = (char *)sp;
			}
		}
		av32[ac] = (char *)0;
		if (vm->x[2]) {
			while (ec < 15) {
				uint8_t *slot = a64_g2h(vm, vm->x[2] + (uint64_t)ec * 8u, 8u, 0);
				if (!slot) break;
				uint64_t gp = a64_ld64(slot); if (!gp) break;
				uint8_t *sp = a64_g2h(vm, gp, 1u, 0); if (!sp) { a64_ret_bsd(vm, -1, 14); return; }
				ev32[ec++] = (char *)sp;
			}
		}
		ev32[ec] = (char *)0;
		rc = sys3_cf(59, (uint32_t)p1, (uint32_t)av32, (uint32_t)ev32, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 65u: case 75u: /* msync / madvise on guest anonymous/file pool */
		a64_ret_bsd(vm, 0, 0); return;
	case 67u: { /* oslog_coproc_reg(uuid, file_path, file_path_len) — Darwin 24 (#551) */
		uint64_t plen = vm->x[2];
		uint8_t *up = a64_g2h(vm, vm->x[0], 16u, 0);
		if (!up) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t *pp = (plen > 0u && plen < 4096u) ? a64_g2h(vm, vm->x[1], plen, 0) : (uint8_t *)0;
		if (plen > 0u && plen < 4096u && !pp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(67, (uint32_t)up, (uint32_t)pp, (uint32_t)plen, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 68u: { /* oslog_coproc(buff, buff_len, type, uuid, timestamp, offset, stream_log) — 9 words (#551) */
		uint64_t blen = vm->x[1];
		uint8_t *bp = (blen > 0u && blen <= 256u) ? a64_g2h(vm, vm->x[0], blen, 0) : (uint8_t *)0;
		if (blen > 0u && blen <= 256u && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t *up = a64_g2h(vm, vm->x[3], 16u, 0);
		if (!up) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys9_cf(68, (uint32_t)bp, (uint32_t)blen, (uint32_t)(blen >> 32),
		    (uint32_t)vm->x[2], (uint32_t)up,
		    (uint32_t)vm->x[4], (uint32_t)(vm->x[4] >> 32),
		    (uint32_t)vm->x[5], (uint32_t)vm->x[6], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 73u: (void)a64_guest_munmap(vm, vm->x[0], vm->x[1]); a64_ret_bsd(vm, 0, 0); return;
	case 74u: { int mrc = a64_guest_mprotect(vm, vm->x[0], vm->x[1], (uint32_t)vm->x[2]); a64_ret_bsd(vm, mrc, mrc ? 12 : 0); return; }
	case 78u: { /* mincore(addr, len, vec) */
		uint64_t addr = vm->x[0] & ~4095ull, len = vm->x[1];
		uint64_t npg = (len + 4095ull) >> 12;
		if (npg > 4096ull) { a64_ret_bsd(vm, -1, 12); return; }
		uint8_t *vp = npg ? a64_g2h(vm, vm->x[2], npg, 1) : (uint8_t *)0;
		if (npg && !vp) { a64_ret_bsd(vm, -1, 14); return; }
		for (uint64_t i = 0ull; i < npg; i++) vp[i] = a64_g2h(vm, addr + (i << 12), 1u, 0) ? 1u : 0u;
		a64_ret_bsd(vm, 0, 0); return;
	}
	case 79u: { /* getgroups(gidsetsize, gid_t *gidset) */
		uint32_t n = (uint32_t)vm->x[0];
		uint8_t *gp = (n > 0u) ? a64_g2h(vm, vm->x[1], (uint64_t)n * 4u, 1) : (uint8_t *)0;
		if (n > 0u && !gp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(79, n, (uint32_t)gp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 81u: a64_ret_bsd(vm, sys0(81), 0); return; /* getpgrp */
	case 82u: rc = sys2_cf(82, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err); a64_ret_bsd(vm, rc, err); return; /* setpgid */
	case 90u: rc = sys2_cf(90, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err); a64_ret_bsd(vm, rc, err); return;
	case 92u: { /* fcntl: translate pointer args for F_GETPATH(50)/F_GETPATH_NOFIRMLINK(102) & F_GETLK/SETLK/SETLKW(7/8/9) */
		uint32_t cmd = (uint32_t)vm->x[1];
		uint32_t arg32 = (uint32_t)vm->x[2];
		if (cmd == 50u || cmd == 102u) {
			uint8_t *hp = a64_g2h(vm, vm->x[2], 1024u, 1);
			if (!hp) { a64_ret_bsd(vm, -1, 14); return; }
			arg32 = (uint32_t)hp;
		} else if (cmd == 7u || cmd == 8u || cmd == 9u) {
			uint8_t *hp = a64_g2h(vm, vm->x[2], 24u, cmd == 7u);
			if (!hp) { a64_ret_bsd(vm, -1, 14); return; }
			arg32 = (uint32_t)hp;
		}
		rc = sys3_cf(92, (uint32_t)vm->x[0], cmd, arg32, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 93u: {
		uint8_t tv32[8];
		uint8_t *in_p = vm->x[1] ? a64_g2h(vm, vm->x[1], 128u, 1) : (uint8_t *)0;
		uint8_t *ou_p = vm->x[2] ? a64_g2h(vm, vm->x[2], 128u, 1) : (uint8_t *)0;
		uint8_t *ex_p = vm->x[3] ? a64_g2h(vm, vm->x[3], 128u, 1) : (uint8_t *)0;
		uint8_t *tv64 = vm->x[4] ? a64_g2h(vm, vm->x[4], 16u, 0) : (uint8_t *)0;
		if (tv64) { a64_st32(tv32, (uint32_t)a64_ld64(tv64)); a64_st32(tv32 + 4, (uint32_t)a64_ld64(tv64 + 8)); }
		rc = sys5_cf(93, (uint32_t)vm->x[0], (uint32_t)in_p, (uint32_t)ou_p, (uint32_t)ex_p, tv64 ? (uint32_t)tv32 : 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 97u: {
		static volatile uint32_t g_in6_lo0_done = 0u;
		if ((uint32_t)vm->x[0] == AF_INET6 && !g_in6_lo0_done && m_attach_in6_lo0() == 0)
			g_in6_lo0_done = 1u;
		rc = sys3_cf(97, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 98u: case 104u: {
		uint32_t al = (uint32_t)vm->x[2]; uint8_t *ap = al ? a64_g2h(vm, vm->x[1], al, 0) : (uint8_t *)0;
		if (al && !ap) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)ap, al, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 105u: {
		uint32_t vl = (uint32_t)vm->x[4]; uint8_t *vp = vl ? a64_g2h(vm, vm->x[3], vl, 0) : (uint8_t *)0;
		if (vl && !vp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(105, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)vp, vl, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 106u: case 124u: case 134u: rc = sys2_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err); a64_ret_bsd(vm, rc, err); return;
	case 116u: {
		uint8_t tv32[8]; uint8_t *tv64 = vm->x[0] ? a64_g2h(vm, vm->x[0], 16u, 1) : (uint8_t *)0;
		if (vm->x[0] && !tv64) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(116, tv64 ? (uint32_t)tv32 : 0u, 0u, 0u, &err);
		if (err == 0 && tv64) { a64_st64(tv64, a64_ld32(tv32)); a64_st64(tv64 + 8, a64_ld32(tv32 + 4)); }
		a64_ret_bsd(vm, rc, err); return;
	}
	case 117u: { /* getrusage(who, struct rusage *r): 72B arm32 -> 144B arm64 */
		uint8_t ru32[72]; a64_zero(ru32, sizeof(ru32));
		uint8_t *ru64 = a64_g2h(vm, vm->x[1], 144u, 1);
		if (!ru64) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(117, (uint32_t)vm->x[0], (uint32_t)ru32, &err);
		if (err == 0) {
			a64_zero(ru64, 144u);
			a64_st64(ru64 + 0, (uint64_t)(int64_t)(int32_t)a64_ld32(ru32 + 0));
			a64_st64(ru64 + 8, (uint64_t)(int64_t)(int32_t)a64_ld32(ru32 + 4));
			a64_st64(ru64 + 16, (uint64_t)(int64_t)(int32_t)a64_ld32(ru32 + 8));
			a64_st64(ru64 + 24, (uint64_t)(int64_t)(int32_t)a64_ld32(ru32 + 12));
			for (uint32_t k = 0u; k < 14u; k++)
				a64_st64(ru64 + 32u + k * 8u, (uint64_t)(int64_t)(int32_t)a64_ld32(ru32 + 16u + k * 4u));
		}
		a64_ret_bsd(vm, rc, err); return;
	}
	case 118u: {
		uint8_t *vlp = vm->x[4] ? a64_g2h(vm, vm->x[4], 4u, 1) : (uint8_t *)0;
		uint32_t vl = vlp ? a64_ld32(vlp) : 0u;
		uint8_t *vp = (vm->x[3] && vl) ? a64_g2h(vm, vm->x[3], vl, 1) : (uint8_t *)0;
		if ((vm->x[4] && !vlp) || (vm->x[3] && vl && !vp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(118, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)vp, (uint32_t)vlp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 120u: case 121u: { /* readv / writev: translate 16 B iovec64 -> 8 B iovec32 */
		uint32_t cnt = (uint32_t)vm->x[2];
		if (cnt == 0u || cnt > 16u) { a64_ret_bsd(vm, -1, 22); return; }
		uint8_t *iv64 = a64_g2h(vm, vm->x[1], (uint64_t)cnt * 16u, 0);
		if (!iv64) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t iv32[32];
		for (uint32_t i = 0u; i < cnt; i++) {
			uint64_t base = a64_ld64(iv64 + i * 16u), len = a64_ld64(iv64 + i * 16u + 8u);
			uint8_t *hp = len ? a64_g2h(vm, base, len, num == 120u) : (uint8_t *)0;
			if (len && !hp) { a64_ret_bsd(vm, -1, 14); return; }
			iv32[i * 2u] = (uint32_t)hp;
			iv32[i * 2u + 1u] = (uint32_t)len;
		}
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)iv32, cnt, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 131u: /* flock(fd, operation) */
		rc = sys2_cf(131, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 132u: { /* mkfifo(path, mode) */
		uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(132, (uint32_t)p, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 133u: {
		uint32_t len = (uint32_t)vm->x[2], tol = (uint32_t)vm->x[5];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 0) : (uint8_t *)0;
		uint8_t *tp = (vm->x[4] && tol) ? a64_g2h(vm, vm->x[4], tol, 0) : (uint8_t *)0;
		if ((len && !bp) || (vm->x[4] && tol && !tp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf(133, (uint32_t)vm->x[0], (uint32_t)bp, len, (uint32_t)vm->x[3], (uint32_t)tp, tol, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 135u: { /* socketpair(domain, type, protocol, int rsv[2]) */
		uint8_t *rp = a64_g2h(vm, vm->x[3], 8u, 1);
		if (!rp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(135, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)rp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 138u: { /* utimes */
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		uint8_t tv32[16];
		uint8_t *tv64 = vm->x[1] ? a64_g2h(vm, vm->x[1], 32u, 0) : (uint8_t *)0;
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		if (tv64) {
			a64_st32(tv32 + 0, (uint32_t)a64_ld64(tv64 + 0));
			a64_st32(tv32 + 4, (uint32_t)a64_ld64(tv64 + 8));
			a64_st32(tv32 + 8, (uint32_t)a64_ld64(tv64 + 16));
			a64_st32(tv32 + 12, (uint32_t)a64_ld64(tv64 + 24));
		}
		rc = sys2_cf(138, (uint32_t)p1, tv64 ? (uint32_t)tv32 : 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 147u: a64_ret_bsd(vm, sys0(147), 0); return; /* setsid */
	case 151u: rc = sys1_cf(151, (uint32_t)vm->x[0], &err); a64_ret_bsd(vm, rc, err); return; /* getpgid */
	case 153u: case 154u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, num == 153u) : (uint8_t *)0;
		if (len && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)bp, len, 0u, (uint32_t)vm->x[3], (uint32_t)(vm->x[3] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 169u: case 170u: { /* csops / csops_audittoken (pid, ops, useraddr, usersize[, token]) */
		uint32_t pid = (uint32_t)vm->x[0], ops = (uint32_t)vm->x[1], usz = (uint32_t)vm->x[3];
		if (pid != 0u && pid != (uint32_t)sys0(20)) { a64_ret_bsd(vm, -1, 3 /* ESRCH */); return; }
		if (ops == A64_CS_OPS_STATUS) {
			if (usz < 4u) { a64_ret_bsd(vm, -1, 34 /* ERANGE */); return; }
			uint8_t *p = a64_g2h(vm, vm->x[2], 4u, 1); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			a64_st32(p, g_cs.flags); a64_ret_bsd(vm, 0, 0); return;
		}
		if (ops == A64_CS_OPS_MARKINVALID) { g_cs.flags &= ~A64_CS_VALID; g_cs.valid = 0u; a64_ret_bsd(vm, 0, 0); return; }
		if (ops == A64_CS_OPS_MARKHARD) { g_cs.flags |= A64_CS_HARD; a64_ret_bsd(vm, 0, 0); return; }
		if (ops == A64_CS_OPS_MARKKILL) { g_cs.flags |= A64_CS_KILL; a64_ret_bsd(vm, 0, 0); return; }
		if (ops == A64_CS_OPS_MARKRESTRICT) { g_cs.flags |= A64_CS_RESTRICT; a64_ret_bsd(vm, 0, 0); return; }
		if (ops == A64_CS_OPS_CDHASH) {
			if (!g_cs.present || !g_cs.valid) { a64_ret_bsd(vm, -1, 22 /* EINVAL */); return; }
			if (usz < 20u) { a64_ret_bsd(vm, -1, 34); return; }
			uint8_t *p = a64_g2h(vm, vm->x[2], 20u, 1); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			a64_copy(p, g_cs.cdhash, 20u); a64_ret_bsd(vm, 0, 0); return;
		}
		if (ops == A64_CS_OPS_PIDOFFSET) {
			if (usz < 8u) { a64_ret_bsd(vm, -1, 34); return; }
			uint8_t *p = a64_g2h(vm, vm->x[2], 8u, 1); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			a64_st64(p, g_cs.slice_off); a64_ret_bsd(vm, 0, 0); return;
		}
		if (ops == A64_CS_OPS_ENTITLEMENTS_BLOB) {
			if (!g_cs.present || g_cs.ent_len < 8u) { a64_ret_bsd(vm, -1, 22); return; }
			if (usz < g_cs.ent_len) {
				if (usz >= 8u) {
					uint8_t *p = a64_g2h(vm, vm->x[2], 8u, 1);
					if (p) a64_copy(p, g_cs.ent_blob, 8u);
				}
				a64_ret_bsd(vm, -1, 34); return;
			}
			uint8_t *p = a64_g2h(vm, vm->x[2], g_cs.ent_len, 1); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			a64_copy(p, g_cs.ent_blob, g_cs.ent_len); a64_ret_bsd(vm, 0, 0); return;
		}
		if (ops == A64_CS_OPS_IDENTITY || ops == A64_CS_OPS_TEAMID) {
			const char *s = (ops == A64_CS_OPS_IDENTITY) ? g_cs.identity : g_cs.teamid;
			if (!g_cs.present || !s[0]) { a64_ret_bsd(vm, -1, 2 /* ENOENT */); return; }
			uint32_t slen = 0u; while (s[slen]) slen++; slen++;
			if (usz < slen) { a64_ret_bsd(vm, -1, 34); return; }
			uint8_t *p = a64_g2h(vm, vm->x[2], slen, 1); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			a64_copy(p, s, slen); a64_ret_bsd(vm, 0, 0); return;
		}
		if (ops == A64_CS_OPS_VALIDATION_CATEGORY) {
			if (usz < 4u) { a64_ret_bsd(vm, -1, 34); return; }
			uint8_t *p = a64_g2h(vm, vm->x[2], 4u, 1); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			a64_st32(p, g_cs.validation_cat); a64_ret_bsd(vm, 0, 0); return;
		}
		a64_ret_bsd(vm, -1, 22); return;
	}
	case 187u: /* fdatasync(fd) */
		rc = sys1_cf(187, (uint32_t)vm->x[0], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 191u: {
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0); if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf(191, (uint32_t)p1, (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 192u: rc = sys2_cf(192, (uint32_t)vm->x[0], (uint32_t)vm->x[1], &err); a64_ret_bsd(vm, rc, err); return;
	case 194u: case 195u: { /* getrlimit / setrlimit (identical 16 B dual-u64 on 32/64) */
		uint8_t *rp = a64_g2h(vm, vm->x[1], 16u, num == 194u);
		if (!rp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys2_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)rp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 196u: {
		uint32_t len = (uint32_t)vm->x[2]; uint8_t *bp = a64_g2h(vm, vm->x[1], len, 1);
		uint8_t *bpos = vm->x[3] ? a64_g2h(vm, vm->x[3], 4u, 1) : (uint8_t *)0;
		if (!bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t basep = bpos ? a64_ld32(bpos) : 0u;
		rc = sys4_cf(196, (uint32_t)vm->x[0], (uint32_t)bp, len, bpos ? (uint32_t)&basep : 0u, &err);
		if (bpos) a64_st32(bpos, basep);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 197u: {
		uint64_t len = vm->x[1]; uint32_t flags = (uint32_t)vm->x[3]; int32_t fd = (int32_t)(uint32_t)vm->x[4];
		uint64_t gva = a64_guest_mmap(vm, len);
		if (gva == (uint64_t)-1) { a64_ret_bsd(vm, -1, 12); return; }
		if (fd >= 0 && (flags & 0x1000u) == 0u && len > 0ull) {
			uint8_t *hp = a64_g2h(vm, gva, len, 1);
			if (hp) (void)sys6_cf(153, (uint32_t)fd, (uint32_t)hp, (uint32_t)len, 0u, (uint32_t)vm->x[5], (uint32_t)(vm->x[5] >> 32), &err);
		}
		vm->nzcv &= ~A64_NZCV_C; vm->x[0] = gva; return;
	}
	case 199u:
		rc = sys5_cf(199, (uint32_t)vm->x[0], 0u, (uint32_t)vm->x[1], (uint32_t)(vm->x[1] >> 32), (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 200u: { /* truncate(path, off_t length) — 32-bit ARM AAPCS r1=0 pad */
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!p1) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(200, (uint32_t)p1, 0u, (uint32_t)vm->x[1], (uint32_t)(vm->x[1] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 201u:
		rc = sys4_cf(201, (uint32_t)vm->x[0], 0u, (uint32_t)vm->x[1], (uint32_t)(vm->x[1] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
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
	case 230u: {
		uint32_t nfds = (uint32_t)vm->x[1];
		uint8_t *fp = (vm->x[0] && nfds && nfds <= 64u) ? a64_g2h(vm, vm->x[0], nfds * 8u, 1) : (uint8_t *)0;
		if (vm->x[0] && nfds && !fp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(230, (uint32_t)fp, nfds, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 234u: case 236u: { /* getxattr / setxattr(path, name, value, size, pos, options) */
		uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0), *n = a64_g2h(vm, vm->x[1], 1u, 0);
		uint32_t sz = (uint32_t)vm->x[3];
		uint8_t *v = (vm->x[2] && sz) ? a64_g2h(vm, vm->x[2], sz, num == 234u) : (uint8_t *)0;
		if (!p || !n || (vm->x[2] && sz && !v)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf((int32_t)num, (uint32_t)p, (uint32_t)n, (uint32_t)v, sz, (uint32_t)vm->x[4], (uint32_t)vm->x[5], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 235u: case 237u: { /* fgetxattr / fsetxattr */
		uint8_t *n = a64_g2h(vm, vm->x[1], 1u, 0);
		uint32_t sz = (uint32_t)vm->x[3];
		uint8_t *v = (vm->x[2] && sz) ? a64_g2h(vm, vm->x[2], sz, num == 235u) : (uint8_t *)0;
		if (!n || (vm->x[2] && sz && !v)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys6_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)n, (uint32_t)v, sz, (uint32_t)vm->x[4], (uint32_t)vm->x[5], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 238u: { /* removexattr */
		uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0), *n = a64_g2h(vm, vm->x[1], 1u, 0);
		if (!p || !n) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(238, (uint32_t)p, (uint32_t)n, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 239u: { /* fremovexattr */
		uint8_t *n = a64_g2h(vm, vm->x[1], 1u, 0); if (!n) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(239, (uint32_t)vm->x[0], (uint32_t)n, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 240u: { /* listxattr */
		uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0);
		uint32_t sz = (uint32_t)vm->x[2];
		uint8_t *b = (vm->x[1] && sz) ? a64_g2h(vm, vm->x[1], sz, 1) : (uint8_t *)0;
		if (!p || (vm->x[1] && sz && !b)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(240, (uint32_t)p, (uint32_t)b, sz, (uint32_t)vm->x[3], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 241u: { /* flistxattr */
		uint32_t sz = (uint32_t)vm->x[2];
		uint8_t *b = (vm->x[1] && sz) ? a64_g2h(vm, vm->x[1], sz, 1) : (uint8_t *)0;
		if (vm->x[1] && sz && !b) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(241, (uint32_t)vm->x[0], (uint32_t)b, sz, (uint32_t)vm->x[3], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 274u: { /* sysctlbyname */
		uint8_t *nm = a64_g2h(vm, vm->x[0], 1u, 0);
		if (!nm) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t *olp = vm->x[3] ? a64_g2h(vm, vm->x[3], 8u, 1) : (uint8_t *)0;
		uint32_t ol32 = olp ? a64_ld32(olp) : 0u;
		uint8_t *op = (vm->x[2] && ol32) ? a64_g2h(vm, vm->x[2], ol32, 1) : (uint8_t *)0;
		uint32_t nl32 = (uint32_t)vm->x[5];
		uint8_t *np = (vm->x[4] && nl32) ? a64_g2h(vm, vm->x[4], nl32, 0) : (uint8_t *)0;
		rc = sys6_cf(274, (uint32_t)nm, (uint32_t)vm->x[1], (uint32_t)op, olp ? (uint32_t)&ol32 : 0u, (uint32_t)np, nl32, &err);
		if (olp) a64_st64(olp, (uint64_t)ol32);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 294u: { /* shared_region_check_np(uint64_t *start_address) */
		uint8_t *op = a64_g2h(vm, vm->x[0], 8u, 1);
		if (!op) { a64_ret_bsd(vm, -1, 14); return; }
		if (!g_dsc.loaded) { a64_ret_bsd(vm, -1, 12); return; }
		a64_st64(op, g_dsc.region_start);
		a64_ret_bsd(vm, 0, 0); return;
	}
	case 310u: rc = sys1_cf(310, (uint32_t)vm->x[0], &err); a64_ret_bsd(vm, rc, err); return; /* getsid */
	case 327u: a64_ret_bsd(vm, sys0(327), 0); return; /* issetugid */
	case 336u: { /* proc_info(callnum, pid, flavor, uint64 arg, buffer, bufsz) — matches proc_info.c:285 */
		uint32_t bsz = (uint32_t)vm->x[5];
		uint8_t *bp = (vm->x[4] && bsz) ? a64_g2h(vm, vm->x[4], bsz, 1) : (uint8_t *)0;
		if (vm->x[4] && bsz && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		uint64_t arg = vm->x[3];
		rc = sys7_cf(336, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2],
		    (uint32_t)arg, (uint32_t)(arg >> 32), (uint32_t)bp, bsz, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 338u: case 339u: case 340u: {
		uint8_t s32[128]; a64_zero(s32, sizeof(s32));
		uint8_t *s64 = a64_g2h(vm, vm->x[1], 144u, 1); if (!s64) { a64_ret_bsd(vm, -1, 14); return; }
		if (num == 339u) rc = sys2_cf(339, (uint32_t)vm->x[0], (uint32_t)s32, &err);
		else { uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; } rc = sys2_cf((int32_t)num, (uint32_t)p, (uint32_t)s32, &err); }
		if (err == 0) stat32_to_64(s32, s64);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 344u: {
		uint32_t len = (uint32_t)vm->x[2];
		uint8_t *bp = len ? a64_g2h(vm, vm->x[1], len, 1) : (uint8_t *)0;
		uint8_t *pp = vm->x[3] ? a64_g2h(vm, vm->x[3], 8u, 1) : (uint8_t *)0;
		if ((len && !bp) || (vm->x[3] && !pp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(344, (uint32_t)vm->x[0], (uint32_t)bp, len, (uint32_t)pp, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 345u: case 346u: { /* statfs64 / fstatfs64 (2168 B identical on 32/64 ARM Darwin) */
		uint8_t *buf = a64_g2h(vm, vm->x[1], 2168u, 1);
		if (!buf) { a64_ret_bsd(vm, -1, 14); return; }
		if (num == 345u) {
			uint8_t *p = a64_g2h(vm, vm->x[0], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
			rc = sys2_cf(345, (uint32_t)p, (uint32_t)buf, &err);
		} else rc = sys2_cf(346, (uint32_t)vm->x[0], (uint32_t)buf, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 362u: a64_ret_bsd(vm, sys0(362), 0); return;
	case 363u: {
		uint8_t cl32[16 * 20], el32[16 * 20], ts32[8];
		int nch = (int)vm->x[2], nev = (int)vm->x[4];
		if (nch < 0 || nch > 64 || nev < 0 || nev > 256) { a64_ret_bsd(vm, -1, 22); return; }
		int k_nev = (nev > 16) ? 16 : nev;
		uint8_t *cl64 = (nch > 0) ? a64_g2h(vm, vm->x[1], (uint64_t)nch * 32u, 0) : (uint8_t *)0;
		if (nch > 0 && !cl64) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t *el64 = (k_nev > 0 && vm->x[3]) ? a64_g2h(vm, vm->x[3], (uint64_t)k_nev * 32u, 1) : (uint8_t *)0;
		if (k_nev > 0 && vm->x[3] && !el64) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t *ts64 = vm->x[5] ? a64_g2h(vm, vm->x[5], 16u, 0) : (uint8_t *)0;
		if (ts64) { a64_st32(ts32, (uint32_t)a64_ld64(ts64)); a64_st32(ts32 + 4, (uint32_t)a64_ld64(ts64 + 8)); }
		int off = 0;
		err = 0;
		while (nch - off > 16) {
			for (int i = 0; i < 16; i++) {
				const uint8_t *s = cl64 + (off + i) * 32; uint8_t *d = cl32 + i * 20;
				a64_st32(d + 0, (uint32_t)a64_ld64(s + 0)); a64_st16(d + 4, a64_ld16(s + 8));
				a64_st16(d + 6, a64_ld16(s + 10)); a64_st32(d + 8, a64_ld32(s + 12));
				a64_st32(d + 12, (uint32_t)a64_ld64(s + 16)); a64_st32(d + 16, (uint32_t)a64_ld64(s + 24));
			}
			rc = sys6_cf(363, (uint32_t)vm->x[0], (uint32_t)cl32, 16u, 0u, 0u, 0u, &err);
			if (err != 0) { a64_ret_bsd(vm, rc, err); return; }
			off += 16;
		}
		int rem = nch - off;
		for (int i = 0; i < rem; i++) {
			const uint8_t *s = cl64 + (off + i) * 32; uint8_t *d = cl32 + i * 20;
			a64_st32(d + 0, (uint32_t)a64_ld64(s + 0)); a64_st16(d + 4, a64_ld16(s + 8));
			a64_st16(d + 6, a64_ld16(s + 10)); a64_st32(d + 8, a64_ld32(s + 12));
			a64_st32(d + 12, (uint32_t)a64_ld64(s + 16)); a64_st32(d + 16, (uint32_t)a64_ld64(s + 24));
		}
		rc = sys6_cf(363, (uint32_t)vm->x[0], rem ? (uint32_t)cl32 : 0u, (uint32_t)rem, el64 ? (uint32_t)el32 : 0u, el64 ? (uint32_t)k_nev : 0u, ts64 ? (uint32_t)ts32 : 0u, &err);
		if (err == 0 && rc > 0 && el64) {
			for (int i = 0; i < rc && i < k_nev; i++) {
				const uint8_t *s = el32 + i * 20; uint8_t *d = el64 + i * 32;
				a64_st64(d + 0, (uint64_t)a64_ld32(s + 0)); a64_st16(d + 8, a64_ld16(s + 4));
				a64_st16(d + 10, a64_ld16(s + 6)); a64_st32(d + 12, a64_ld32(s + 8));
				a64_st64(d + 16, (uint64_t)(int64_t)(int32_t)a64_ld32(s + 12)); a64_st64(d + 24, (uint64_t)a64_ld32(s + 16));
			}
		}
		a64_ret_bsd(vm, rc, err); return;
	}
	case 369u: {
		int nch = (int)vm->x[2], nev = (int)vm->x[4];
		if (nch < 0 || nch > 32 || nev < 0 || nev > 32) { a64_ret_bsd(vm, -1, 22); return; }
		uint8_t *cl = (nch > 0 && vm->x[1]) ? a64_g2h(vm, vm->x[1], (uint64_t)nch * 48u, 0) : (uint8_t *)0;
		uint8_t *el = (nev > 0 && vm->x[3]) ? a64_g2h(vm, vm->x[3], (uint64_t)nev * 48u, 1) : (uint8_t *)0;
		if ((nch > 0 && !cl) || (nev > 0 && !el)) { a64_ret_bsd(vm, -1, 14); return; }
		uint8_t ts32[8]; uint8_t *ts64 = vm->x[6] ? a64_g2h(vm, vm->x[6], 16u, 0) : (uint8_t *)0;
		if (ts64) { a64_st32(ts32, (uint32_t)a64_ld64(ts64)); a64_st32(ts32 + 4, (uint32_t)a64_ld64(ts64 + 8)); }
		rc = sys7_cf(369, (uint32_t)vm->x[0], (uint32_t)cl, (uint32_t)nch, (uint32_t)el, (uint32_t)nev, (uint32_t)vm->x[5], ts64 ? (uint32_t)ts32 : 0u, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 203u: case 204u: case 250u: case 322u: case 478u: /* mlock / munlock / minherit / iopolicysys / bsdthread_ctl */
		a64_ret_bsd(vm, 0, 0); return;
	case 373u: { /* ledger(cmd, arg1, arg2, arg3) */
		uint8_t *a1 = vm->x[1] ? a64_g2h(vm, vm->x[1], 16u, 1) : (uint8_t *)0;
		uint8_t *a2 = vm->x[2] ? a64_g2h(vm, vm->x[2], 16u, 1) : (uint8_t *)0;
		uint8_t *a3 = vm->x[3] ? a64_g2h(vm, vm->x[3], 16u, 1) : (uint8_t *)0;
		rc = sys4_cf(373, (uint32_t)vm->x[0], (uint32_t)a1, (uint32_t)a2, (uint32_t)a3, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 372u: { /* thread_selfid -> 64-bit tid in (r0, r1) */
		int32_t hi = 0;
		rc = sys0_pair_cf(372, &hi, &err);
		if (err != 0) { a64_ret_bsd(vm, -1, err); return; }
		vm->nzcv &= ~A64_NZCV_C;
		vm->x[0] = ((uint64_t)(uint32_t)hi << 32) | (uint64_t)(uint32_t)rc;
		return;
	}
	case 440u: {
		uint32_t bsz = (uint32_t)vm->x[4]; uint8_t *bp = (vm->x[3] && bsz) ? a64_g2h(vm, vm->x[3], bsz, 1) : (uint8_t *)0;
		if (vm->x[3] && bsz && !bp) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(440, (uint32_t)vm->x[0], (uint32_t)vm->x[1], (uint32_t)vm->x[2], (uint32_t)bp, bsz, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 462u: { /* clonefileat(src_dfd, src, dst_dfd, dst, flags) */
		uint8_t *s = a64_g2h(vm, vm->x[1], 1u, 0), *d = a64_g2h(vm, vm->x[3], 1u, 0);
		if (!s || !d) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(462, (uint32_t)vm->x[0], (uint32_t)s, (uint32_t)vm->x[2], (uint32_t)d, (uint32_t)vm->x[4], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 463u: { /* openat */
		uint8_t *p = a64_g2h(vm, vm->x[1], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(463, (uint32_t)vm->x[0], (uint32_t)p, (uint32_t)vm->x[2], (uint32_t)vm->x[3], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 465u: { /* renameat */
		uint8_t *p1 = a64_g2h(vm, vm->x[1], 1u, 0), *p2 = a64_g2h(vm, vm->x[3], 1u, 0);
		if (!p1 || !p2) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(465, (uint32_t)vm->x[0], (uint32_t)p1, (uint32_t)vm->x[2], (uint32_t)p2, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 466u: case 467u: { /* faccessat / fchmodat */
		uint8_t *p = a64_g2h(vm, vm->x[1], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)p, (uint32_t)vm->x[2], (uint32_t)vm->x[3], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 470u: { /* fstatat64 */
		uint8_t s32[128]; a64_zero(s32, sizeof(s32));
		uint8_t *p = a64_g2h(vm, vm->x[1], 1u, 0), *s64 = a64_g2h(vm, vm->x[2], 144u, 1);
		if (!p || !s64) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(470, (uint32_t)vm->x[0], (uint32_t)p, (uint32_t)s32, (uint32_t)vm->x[3], &err);
		if (err == 0) stat32_to_64(s32, s64);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 471u: { /* linkat(fd1, path, fd2, link, flag) */
		uint8_t *s = a64_g2h(vm, vm->x[1], 1u, 0), *d = a64_g2h(vm, vm->x[3], 1u, 0);
		if (!s || !d) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(471, (uint32_t)vm->x[0], (uint32_t)s, (uint32_t)vm->x[2], (uint32_t)d, (uint32_t)vm->x[4], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 472u: case 475u: { /* unlinkat / mkdirat */
		uint8_t *p = a64_g2h(vm, vm->x[1], 1u, 0); if (!p) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)p, (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 473u: { /* readlinkat */
		uint32_t len = (uint32_t)vm->x[3];
		uint8_t *p = a64_g2h(vm, vm->x[1], 1u, 0), *bp = len ? a64_g2h(vm, vm->x[2], len, 1) : (uint8_t *)0;
		if (!p || (len && !bp)) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(473, (uint32_t)vm->x[0], (uint32_t)p, (uint32_t)bp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 474u: { /* symlinkat */
		uint8_t *p1 = a64_g2h(vm, vm->x[0], 1u, 0), *p2 = a64_g2h(vm, vm->x[2], 1u, 0);
		if (!p1 || !p2) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys3_cf(474, (uint32_t)p1, (uint32_t)vm->x[1], (uint32_t)p2, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 488u: { /* renameatx_np(fromfd, from, tofd, to, flags) */
		uint8_t *s = a64_g2h(vm, vm->x[1], 1u, 0), *d = a64_g2h(vm, vm->x[3], 1u, 0);
		if (!s || !d) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(488, (uint32_t)vm->x[0], (uint32_t)s, (uint32_t)vm->x[2], (uint32_t)d, (uint32_t)vm->x[4], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 500u: {
		uint32_t len = (uint32_t)vm->x[1]; uint8_t *bp = len ? a64_g2h(vm, vm->x[0], len, 1) : (uint8_t *)0;
		if (!bp || len > 256u) { a64_ret_bsd(vm, -1, 22); return; }
		rc = sys2_cf(500, (uint32_t)bp, len, &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 515u: { /* ulock_wait(op, addr, uint64_t val, timeout_us) */
		uint8_t *ap = a64_g2h(vm, vm->x[1], 8u, 1); if (!ap) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys5_cf(515, (uint32_t)vm->x[0], (uint32_t)ap, (uint32_t)vm->x[2], (uint32_t)(vm->x[2] >> 32), (uint32_t)vm->x[3], &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 516u: { /* ulock_wake(op, addr, uint64_t wake_val) */
		uint8_t *ap = a64_g2h(vm, vm->x[1], 4u, 1); if (!ap) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys4_cf(516, (uint32_t)vm->x[0], (uint32_t)ap, (uint32_t)vm->x[2], (uint32_t)(vm->x[2] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 535u: { /* objc_bp_assist_cfg_np(uint64_t adr, uint64_t ctl) — Darwin 24 (#551) */
		rc = sys4_cf(535, (uint32_t)vm->x[0], (uint32_t)(vm->x[0] >> 32),
		    (uint32_t)vm->x[1], (uint32_t)(vm->x[1] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 536u: { /* shared_region_map_and_slide_2_np(files_cnt, files, map_cnt, mappings) */
		if ((uint32_t)vm->x[0] > 8u || (uint32_t)vm->x[2] > 32u) { a64_ret_bsd(vm, -1, 22); return; }
		a64_ret_bsd(vm, g_dsc.loaded ? 0 : -1, g_dsc.loaded ? 0 : 22); return;
	}
	case 540u: case 541u: { /* preadv / pwritev (pv_w[0..4], no AAPCS pad per bsd/kern/sys_generic.c) */
		uint32_t cnt = (uint32_t)vm->x[2];
		if (cnt == 0u || cnt > 16u) { a64_ret_bsd(vm, -1, 22); return; }
		uint8_t *iv64 = a64_g2h(vm, vm->x[1], (uint64_t)cnt * 16u, 0);
		if (!iv64) { a64_ret_bsd(vm, -1, 14); return; }
		uint32_t iv32[32];
		for (uint32_t i = 0u; i < cnt; i++) {
			uint64_t base = a64_ld64(iv64 + i * 16u), len = a64_ld64(iv64 + i * 16u + 8u);
			uint8_t *hp = len ? a64_g2h(vm, base, len, num == 540u) : (uint8_t *)0;
			if (len && !hp) { a64_ret_bsd(vm, -1, 14); return; }
			iv32[i * 2u] = (uint32_t)hp;
			iv32[i * 2u + 1u] = (uint32_t)len;
		}
		rc = sys5_cf((int32_t)num, (uint32_t)vm->x[0], (uint32_t)iv32, cnt,
		    (uint32_t)vm->x[3], (uint32_t)(vm->x[3] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 544u: { /* ulock_wait2(op, addr, uint64_t val, uint64_t timeout_ns, uint64_t val2) */
		uint8_t *ap = a64_g2h(vm, vm->x[1], 8u, 1); if (!ap) { a64_ret_bsd(vm, -1, 14); return; }
		rc = sys8_cf(544, (uint32_t)vm->x[0], (uint32_t)ap,
		    (uint32_t)vm->x[2], (uint32_t)(vm->x[2] >> 32),
		    (uint32_t)vm->x[3], (uint32_t)(vm->x[3] >> 32),
		    (uint32_t)vm->x[4], (uint32_t)(vm->x[4] >> 32), &err);
		a64_ret_bsd(vm, rc, err); return;
	}
	case 556u:
		rc = sys4_cf(556, (uint32_t)vm->x[0], (uint32_t)(vm->x[0] >> 32), (uint32_t)vm->x[1], (uint32_t)vm->x[2], &err);
		a64_ret_bsd(vm, rc, err); return;
	case 557u:
		rc = sys3_cf(557, (uint32_t)vm->x[0], (uint32_t)(vm->x[0] >> 32), (uint32_t)vm->x[1], &err);
		a64_ret_bsd(vm, rc, err); return;
	default:
		a64_ret_bsd(vm, -1, 78); return;
	}
}

static void log_inspect(const struct arm64_vm *vm) {
	const struct arm64_shared *sh = a64_shc(vm);
	char *p = g_log, *end = g_log + sizeof(g_log) - 2u;
	p = m_put_str(p, end, sh->is_fat_univ ? "FAT_ARM64_INFO plat=" : (sh->is_arm64e ? "ARM64E_INFO plat=" : "ARM64_INFO plat="));
	p = m_put_u32(p, end, sh->bv_platform);
	p = m_put_str(p, end, " minos="); p = m_put_u32(p, end, sh->bv_minos >> 16);
	*p++ = '.'; p = m_put_u32(p, end, (sh->bv_minos >> 8) & 0xffu);
	p = m_put_str(p, end, " dylibs="); p = m_put_u32(p, end, sh->ndylibs_loaded);
	p = m_put_str(p, end, " fixups="); p = m_put_u32(p, end, sh->fixups_applied);
	p = m_put_str(p, end, " classic="); p = m_put_u32(p, end, sh->classic_fixups);
	*p++ = '\n'; *p = '\0';
	m_write_all(1, g_log, (size_t)(p - g_log));
}

static void jit_sync_seg(struct a64_jit_ctx *jc, const struct arm64_vm *vm, uint32_t ep, int is_stk) {
	uint64_t lbase = vm->last_vmaddr, lend = lbase + vm->last_vmsize;
	if (vm->last_epoch != ep || ep == 0u || lend <= lbase || (lbase >> 32) != (lend >> 32)) return;
	if (is_stk) {
		if ((vm->last_prot & 2u) == 0u) return;
		jc->js.stk_base_lo = (uint32_t)lbase;
		jc->js.stk_base_hi = (uint32_t)(lbase >> 32);
		jc->js.stk_end_lo  = (uint32_t)lend;
		jc->js.stk_host    = (uint32_t)vm->last_host;
		jc->js.stk_ep      = ep;
	} else {
		uint32_t nb_lo = (uint32_t)lbase, nb_hi = (uint32_t)(lbase >> 32);
		uint32_t ne_lo = (uint32_t)lend,  nh = (uint32_t)vm->last_host;
		if (jc->js.d0_ep == ep && jc->js.d0_base_lo == nb_lo && jc->js.d0_base_hi == nb_hi && jc->js.d0_end_lo == ne_lo) {
			jc->js.d0_host = nh; jc->js.d0_prot = vm->last_prot;
			return;
		}
		if (jc->js.d0_ep == ep && jc->js.d0_end_lo > jc->js.d0_base_lo) {
			jc->js.d1_base_lo = jc->js.d0_base_lo;
			jc->js.d1_base_hi = jc->js.d0_base_hi;
			jc->js.d1_end_lo  = jc->js.d0_end_lo;
			jc->js.d1_host    = jc->js.d0_host;
			jc->js.d1_prot    = jc->js.d0_prot;
			jc->js.d1_ep      = jc->js.d0_ep;
		}
		jc->js.d0_base_lo = nb_lo;
		jc->js.d0_base_hi = nb_hi;
		jc->js.d0_end_lo  = ne_lo;
		jc->js.d0_host    = nh;
		jc->js.d0_prot    = vm->last_prot;
		jc->js.d0_ep      = ep;
	}
}

static int a64_run_jit(struct arm64_vm *vm, struct a64_jit_ctx *jc) {
	if (!jc->code_va && !jc->disabled) (void)a64_jit_init(jc);
	if (jc->disabled) return a64_run(vm);
	struct arm64_shared *sh = a64_sh(vm);
	uint32_t ep = sh->vm_epoch ? sh->vm_epoch : 1u;
	uint32_t cep = sh->code_epoch ? sh->code_epoch : 1u;
	if (jc->epoch != cep) a64_jit_flush(jc, cep);
	if (a64_g2h(vm, vm->sp, 16u, 1)) jit_sync_seg(jc, vm, ep, 1);

	while (!vm->halted) {
		if (__builtin_expect(jc->disabled, 0))
			return a64_run(vm);
		if (__builtin_expect(vm->steps >= vm->max_steps, 0))
			return a64_fault(vm, -99, vm->pc, 0u);
		if (__builtin_expect(((vm->pc >> 53) & 3u) != 0u, 0))
			return a64_fault(vm, -21, vm->pc, 0u);
		if (sh->is_arm64e && (vm->pc >> 48) != 0ull)
			vm->pc = a64_strip_pac(vm, vm->pc);
		if (__builtin_expect(vm->pc == A64_RET_SENTINEL, 0)) {
			vm->exit_code = (int)(vm->x[0] & 0xffull);
			vm->halted = 1;
			return vm->exit_code;
		}
		ep = sh->vm_epoch ? sh->vm_epoch : 1u;
		cep = sh->code_epoch ? sh->code_epoch : 1u;
		if (__builtin_expect(cep != jc->epoch, 0)) {
			a64_jit_flush(jc, cep);
			jc->inval_seq = sh->inval_seq;
			if (a64_g2h(vm, vm->sp, 16u, 1)) jit_sync_seg(jc, vm, ep, 1);
		} else if (__builtin_expect(sh->inval_seq != jc->inval_seq, 0)) {
			uint32_t target_seq = sh->inval_seq;
			uint32_t diff = target_seq - jc->inval_seq;
			if (diff > A64_INVAL_RING_SZ) {
				a64_jit_flush(jc, cep);
			} else {
				for (uint32_t q = jc->inval_seq; q != target_seq; q++) {
					uint32_t sidx = q & (A64_INVAL_RING_SZ - 1u);
					a64_jit_inval_range(jc, sh->inval_ring[sidx].va, sh->inval_ring[sidx].len);
				}
			}
			jc->inval_seq = target_seq;
			if (a64_g2h(vm, vm->sp, 16u, 1)) jit_sync_seg(jc, vm, ep, 1);
		}
		uint64_t pc = vm->pc;
		uint32_t slot = a64_jit_hash(pc);
		struct a64_jit_ent *ent = &jc->tbl[slot];
		if (__builtin_expect(ent->gpc == pc && ent->gen == jc->gen && ent->host_fn != 0u, 1)) {
			uint64_t rem64 = vm->max_steps - vm->steps;
			uint32_t budget = (rem64 > A64_JIT_SLICE_MAX) ? A64_JIT_SLICE_MAX : (uint32_t)rem64;
			if (__builtin_expect(jc->js.ep != ep, 0)) {
				jc->js.stk_end_lo = 0u; jc->js.stk_base_lo = 1u;
				jc->js.d0_end_lo = 0u;  jc->js.d0_base_lo = 1u;
				jc->js.d1_end_lo = 0u;  jc->js.d1_base_lo = 1u;
				jc->js.ep = ep;
			}
			jc->js.gen = jc->gen;
			jc->js.is_arm64e = sh->is_arm64e;
			jc->js.exit_kind = 0u;
			jc->js.exit_pc = pc;
			uint32_t rem = a64_jit_invoke(ent->host_fn, vm, budget, &jc->js);
			uint32_t ran = (rem <= budget) ? (budget - rem) : 0u;
			vm->steps += (uint64_t)ran;
			jc->jit_steps += (uint64_t)ran;
			jc->blocks_entered++;
			vm->pc = jc->js.exit_pc;
			if (jc->js.exit_kind != 2u) continue;
		} else {
			uint32_t pslot = (uint32_t)(((pc >> 2) ^ (pc >> 10)) & (A64_JIT_PROF_SZ - 1u));
			if (jc->prof[pslot].gpc == pc && jc->prof[pslot].epoch == cep) {
				jc->prof[pslot].hits++;
				if (jc->prof[pslot].hits >= A64_JIT_HOT_THRESH) {
					jc->prof[pslot].hits = 0u;
					uint32_t cf = a64_jit_compile(vm, jc, pc);
					if (cf != 0u) continue;
				}
			} else {
				jc->prof[pslot].gpc = pc;
				jc->prof[pslot].epoch = cep;
				jc->prof[pslot].hits = 1u;
			}
		}
		int rc = a64_step(vm);
		if (__builtin_expect(rc != 0, 0)) return rc;
		ep = sh->vm_epoch ? sh->vm_epoch : 1u;
		if (__builtin_expect(jc->js.ep != ep, 0)) {
			jc->js.stk_end_lo = 0u; jc->js.stk_base_lo = 1u;
			jc->js.d0_end_lo = 0u;  jc->js.d0_base_lo = 1u;
			jc->js.d1_end_lo = 0u;  jc->js.d1_base_lo = 1u;
			jc->js.ep = ep;
		}
		if (vm->last_vmaddr >= A64_STACK_BASE && vm->last_vmaddr < A64_STACK_BASE + 0x01000000ull)
			jit_sync_seg(jc, vm, ep, 1);
		else if (jc->js.exit_kind == 2u)
			jit_sync_seg(jc, vm, ep, 0);
	}
	return vm->exit_code;
}

static int is_jit_bench_guest(const char *path) {
	if (!path) return 0;
	const char *b = a64_basename(path);
	return m_streq(b, "ios18_lua64") || m_streq(b, "ios18_p256_64") || m_streq(b, "ios18_ed25519_64") || m_streq(b, "ios18_tls64") || m_streq(b, "ios18_curl64");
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

	const uint8_t *f_ptr = (const uint8_t *)0;
	uint32_t fsz = 0u;
	int f_mapped = 0;
	if (mmap_main_file(argv[arg_i], &f_ptr, &fsz, &f_mapped) != 0) {
		con_puts("ARM64RUN_OPEN_ERR");
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x65;
	}
	/* Enforce Apple LC_CODE_SIGNATURE SHA-256 per-page hashes before linking or executing (#547) */
	{
		int csrc = a64_cs_verify(f_ptr, fsz, &g_cs);
		if (csrc < 0) {
			char *p = g_log, *end = g_log + sizeof(g_log) - 1u;
			p = m_put_str(p, end, "ARM64RUN_CS_INVALID="); p = m_put_i32(p, end, csrc);
			*p = '\0'; con_puts(g_log);
			if (f_mapped) sys2_cf(73, (uint32_t)f_ptr, (fsz + 4095u) & ~4095u, &err);
			if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
			return 0x69;
		}
	}

	int gargc = argc - arg_i;
	const char *gargv[16]; if (gargc > 16) gargc = 16;
	for (int i = 0; i < gargc; i++) gargv[i] = argv[arg_i + i];

	int genvc = 0; const char *genvp[16];
	if (envp) { while (genvc < 15 && envp[genvc]) { genvp[genvc] = envp[genvc]; genvc++; } }

	g_arena_used = 0u;
	/* Load compact Apple dyld_v1 arm64e shared cache before linking main binary */
	{
		uint32_t dsc_sz = 0u;
		if (read_path_into("/extra/dyld_shared_cache_arm64e", g_dsc_buf, sizeof(g_dsc_buf), &dsc_sz) == 0)
			(void)a64_dsc_parse(&g_dsc, g_dsc_buf, dsc_sz);
	}
	int lrc = a64_load_and_link_ex(&g_vm, f_ptr, fsz,
	    g_img_arena, sizeof(g_img_arena), &g_arena_used,
	    g_stack_buf, sizeof(g_stack_buf),
	    g_mmap_pool, sizeof(g_mmap_pool),
	    g_dylib_bufs, A64_DYLIB_BUF_STRIDE,
	    gargc, gargv, genvc, genvp,
	    (const struct arm64_host_ops *)0,
	    &g_main_img, g_dylib_imgs);
	if (lrc != 0) {
		char *p = g_log, *end = g_log + sizeof(g_log) - 1u;
		p = m_put_str(p, end, "ARM64RUN_LOAD_ERR="); p = m_put_i32(p, end, lrc);
		if (g_vm.inline_sh.last_err_sym[0]) {
			p = m_put_str(p, end, " SYM="); p = m_put_str(p, end, g_vm.inline_sh.last_err_sym);
		}
		*p = '\0'; con_puts(g_log);
		if (f_mapped) sys2_cf(73, (uint32_t)f_ptr, (fsz + 4095u) & ~4095u, &err);
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x66;
	}
	/* Map dladdr string page and dyld_v1 arm64e shared cache header @ 0x180000000 into guest VA space */
	{
		struct arm64_shared *sh = a64_sh(&g_vm);
		if (sh->nsegs < A64_MAX_SEGS) {
			uint32_t si = sh->nsegs;
			sh->segs[si].vmaddr = A64_DLADDR_BASE; sh->segs[si].vmsize = A64_DLADDR_BUF_SZ;
			sh->segs[si].prot = 1u; sh->segs[si].host = g_dladdr_page;
			a64_dmb(); sh->nsegs = si + 1u; sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
		}
		if (g_dsc.loaded && sh->nsegs < A64_MAX_SEGS) {
			uint32_t si = sh->nsegs;
			sh->segs[si].vmaddr = A64_DSC_BASE; sh->segs[si].vmsize = 0x1000u;
			sh->segs[si].prot = 1u; sh->segs[si].host = g_dsc_buf;
			a64_dmb(); sh->nsegs = si + 1u; sh->vm_epoch++; if (sh->vm_epoch == 0u) sh->vm_epoch = 1u;
		}
	}

	if (inspect) {
		log_inspect(&g_vm);
		struct arm64_shared *sh = a64_sh(&g_vm);
		if (f_mapped) sys2_cf(73, (uint32_t)f_ptr, (fsz + 4095u) & ~4095u, &err);
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return (sh->has_build_ver && sh->bv_platform == A64_PLATFORM_IOS && (sh->bv_minos >> 16) >= 13u) ? 0 : 0x67;
	}

	int crc = a64_run_ctors(&g_vm, &g_main_img, g_dylib_imgs);
	if (crc == 0 && !g_vm.halted) crc = a64_run_jit(&g_vm, &g_jit);
	if (crc != 0x68 && g_vm.fault_code == 0 && is_jit_bench_guest(argv[arg_i])) {
		char *p = g_log, *end = g_log + sizeof(g_log) - 1u;
		const char *bn = a64_basename(argv[arg_i]);
		uint32_t pct = (g_vm.steps > 0ull) ? (uint32_t)((g_jit.jit_steps * 100ull) / g_vm.steps) : 0u;
		p = m_put_str(p, end, "JIT_STAT "); p = m_put_str(p, end, bn);
		p = m_put_str(p, end, " blk="); p = m_put_u32(p, end, g_jit.blocks_compiled);
		p = m_put_str(p, end, " fl="); p = m_put_u32(p, end, g_jit.flushes);
		p = m_put_str(p, end, " pct="); p = m_put_u32(p, end, pct);
		p = m_put_str(p, end, "% dis="); p = m_put_u32(p, end, g_jit.disabled);
		p = m_put_str(p, end, "!"); *p = '\0';
		con_puts(g_log);
	}
	if (g_vm.fault_code != 0) {
		char *p = g_log, *end = g_log + sizeof(g_log) - 1u;
		p = m_put_str(p, end, "ARM64RUN_FAULT="); p = m_put_i32(p, end, g_vm.fault_code);
		p = m_put_str(p, end, " INSN="); p = m_put_hex32(p, end, g_vm.fault_insn);
		p = m_put_str(p, end, " PC="); p = m_put_hex32(p, end, (uint32_t)g_vm.fault_pc);
		p = m_put_str(p, end, " AH="); p = m_put_hex32(p, end, (uint32_t)(g_vm.fault_addr >> 32));
		p = m_put_str(p, end, " AL="); p = m_put_hex32(p, end, (uint32_t)g_vm.fault_addr);
		*p = '\0'; con_puts(g_log);
		if (f_mapped) sys2_cf(73, (uint32_t)f_ptr, (fsz + 4095u) & ~4095u, &err);
		if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
		return 0x68;
	}
	if (f_mapped) sys2_cf(73, (uint32_t)f_ptr, (fsz + 4095u) & ~4095u, &err);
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
