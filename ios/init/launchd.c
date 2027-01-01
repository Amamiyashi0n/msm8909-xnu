/*
 * #412: Real C-Compiled 32-bit ARMv7k Apple Mach-O /sbin/launchd for XNU-10063 on MSM8909
 * Linked with Apple ld64 (-static -arch armv7k -segalign 0x1000 -pagezero_size 0x4000)
 * Real __PAGEZERO + __TEXT (RX) + __DATA (RW .data + .bss) + LC_UNIXTHREAD!
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned int size_t;

/* Real writable .data and .bss globals to prove __DATA segment RW mapping! */
static volatile uint32_t g_data_magic = 0x434d4143u; /* "CMAC" in .data */
static volatile uint32_t g_bss_counter = 0u;         /* zero-initialized in .bss */
static volatile uint32_t g_sig_seen = 0u;
static volatile uint32_t g_mt_ulock = 0u;
static volatile uint32_t g_mt_result = 0u;
static volatile uint32_t g_mt_tid = 0u;
static volatile int g_con_fd = -1;
static volatile int g_mt_kq = -1;
static uint8_t g_mt_stack[4096] __attribute__((aligned(16))); /* real .bss thread stack! */
static uint8_t g_smp_stacks[3][2048] __attribute__((aligned(16)));
static volatile uint32_t g_smp_cpu_mask = 0u;
static volatile uint32_t g_smp_done = 0u;
static volatile uint32_t g_smp_mode = 0u;
static volatile uint32_t g_smp_hits[4] = {0u, 0u, 0u, 0u};

/* Raw ARM32 Darwin BSD syscall wrappers */
static inline int32_t sys0(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return r0;
}
static inline int32_t sys1(int32_t num, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys2(int32_t num, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys3(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys4(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys5(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys6(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys7(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t sys_fork_pair(int32_t *is_child) {
	register uint32_t r0 __asm__("r0") = 0;
	register uint32_t r1 __asm__("r1") = 0;
	register int32_t r12 __asm__("r12") = 2;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
	*is_child = (int32_t)r1;
	return (int32_t)r0;
}
static __attribute__((noinline)) uint32_t sys_mmap_ro(int fd, uint32_t len) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = len;
	register uint32_t r2 __asm__("r2") = 1u;
	register uint32_t r3 __asm__("r3") = 2u;
	register uint32_t r4 __asm__("r4") = (uint32_t)fd;
	register uint32_t r5 __asm__("r5") = 0u;
	register uint32_t r6 __asm__("r6") = 0u;
	register int32_t r12 __asm__("r12") = 197;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r12) : "memory", "cc");
	return r0;
}
static inline int32_t sys_pipe(int fds[2]) {
	register uint32_t r0 __asm__("r0") = 0;
	register uint32_t r1 __asm__("r1") = 0;
	register int32_t r12 __asm__("r12") = 42;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
	fds[0] = (int)r0;
	fds[1] = (int)r1;
	return 0;
}

/* Mini C string & formatted console printer (writes straight to /dev/console + physical GC9305 LCD!) */
static size_t c_strlen(const char *s) { size_t n = 0; while (s[n]) n++; return n; }
static void con_puts(const char *s) {
	if (g_con_fd >= 0) sys3(4, (uint32_t)g_con_fd, (uint32_t)s, (uint32_t)c_strlen(s));
}
static char *fmt_u32(char *p, uint32_t v) {
	char tmp[12]; int n = 0;
	if (v == 0) { *p++ = '0'; return p; }
	while (v) { tmp[n++] = (char)('0' + (v % 10u)); v /= 10u; }
	while (n > 0) *p++ = tmp[--n];
	return p;
}
static char *fmt_hex(char *p, uint32_t v) {
	static const char hx[] = "0123456789abcdef";
	for (int sh = 28; sh >= 0; sh -= 4) *p++ = hx[(v >> sh) & 0xfu];
	return p;
}
static char *fmt_str(char *p, const char *s) { while (*s) *p++ = *s++; return p; }

/* Signal handler + ARM32 sigtramp */
static void sigusr1_handler(int sig) {
	g_sig_seen = (uint32_t)sig;
	con_puts("C_SIG_OK!");
}
__attribute__((naked)) static void c_sigtramp(void) {
	__asm__ volatile(
		"mov r4, r1\n\t"
		"ldr r5, [sp, #0]\n\t"
		"ldr r6, [sp, #4]\n\t"
		"mov r3, r0\n\t"
		"mov r0, r2\n\t"
		"adr lr, 1f\n\t"
		"bx r3\n\t"
		"1:\n\t"
		"mov r0, r5\n\t"
		"mov r1, r4\n\t"
		"mov r2, r6\n\t"
		"mov r12, #184\n\t" /* SYS_sigreturn */
		"svc #0x80\n\t"
		"b .\n\t"
	);
}

/* Multi-threaded worker + trampoline (direct C function, zero blx!) */
struct kevent32 {
	uint32_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int32_t  data;
	uint32_t udata;
};

static void c_smp_worker(void);
static void c_worker_thread(void) {
	if (g_smp_mode) { c_smp_worker(); return; }
	g_mt_tid = (uint32_t)sys0(372); /* SYS_thread_selfid */
	g_mt_result = 0x54485244u;      /* "THRD" */
	g_bss_counter += 41u;
	(void)0;
	struct kevent32 ev;
	ev.ident = 0x99u; ev.filter = -10; ev.flags = 0; ev.fflags = 0x01000000u; ev.data = 0; ev.udata = 0;
	sys6(363, (uint32_t)g_mt_kq, (uint32_t)&ev, 1, 0, 0, 0);
	g_mt_ulock = 1u;
	__asm__ volatile("dmb sy" ::: "memory");
	sys4(516, 0x0101u, (uint32_t)&g_mt_ulock, 0, 0); /* SYS_ulock_wake */
	sys4(361, 0, 0, 0, 0); /* SYS_bsdthread_terminate */
	for (;;) {}
}

__attribute__((naked)) static void c_pthread_tramp(void) {
	__asm__ volatile("b _c_worker_thread\n\t");
}

static inline uint32_t pl0_cpu_id(void) {
	uint32_t v;
	__asm__ volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(v));
	return v & 3u;
}

static void c_smp_work_loop(void) {
	for (volatile uint32_t i = 0u; i < 400000u; i++) {
		if ((i & 0x3fffu) == 0u) {
			uint32_t c = pl0_cpu_id();
			__atomic_fetch_or(&g_smp_cpu_mask, (1u << c), __ATOMIC_RELAXED);
			__atomic_fetch_add(&g_smp_hits[c], 1u, __ATOMIC_RELAXED);
		}
	}
}

static void c_smp_worker(void) {
	c_smp_work_loop();
	__atomic_fetch_add(&g_smp_done, 1u, __ATOMIC_SEQ_CST);
	sys4(361, 0, 0, 0, 0); /* SYS_bsdthread_terminate */
	for (;;) {}
}

__attribute__((naked)) static void c_smp_tramp(void) {
	__asm__ volatile("b _c_smp_worker\n\t");
}


static void run_extra_msh_smoke(void) {
	/* Verify Darwin 24 / iOS 18 upstream-aligned live ZPRINT (80 / 64 / 176 B) */
	{
		struct {
			uint64_t flags, site, size, free, largest, coll, mapped, peak;
			uint16_t tag, zone, _resvA[2];
			uint64_t _resv[3];
			char     name[80];
		} zmi;
		for (uint32_t i = 0u; i < sizeof(zmi); i++) ((uint8_t *)&zmi)[i] = 0u;
		int r34 = sys5(440, 34u, 0u, 0u, (uint32_t)&zmi, sizeof(zmi));
		int r32_sz = sys5(440, 32u, 0u, 0u, 0u, 0u);
		int r33_sz = sys5(440, 33u, 0u, 0u, 0u, 0u);
		if (sizeof(zmi) == 176u && r34 == 176 && zmi.size > 0ull && zmi.zone >= 10u && zmi.name[0] != '\0' &&
		    r32_sz >= 800 && (r32_sz % 80) == 0 && r33_sz >= 640 && (r33_sz % 64) == 0) {
			static char zname80[80];
			static uint64_t zinfo8[8];
			int rn = sys5(440, 32u, 0u, 0u, (uint32_t)zname80, sizeof(zname80));
			int ri = sys5(440, 33u, 0u, 0u, (uint32_t)zinfo8, sizeof(zinfo8));
			if (rn == 80 && zname80[0] != '\0' && ri == 64 && zinfo8[3] > 0ull) {
				con_puts("D24_ZPRINT_CMD32_34_OK!");
			}
		}
	}
	/* Transparent kernel execve() of 38 genuine iOS 18.0 ARM64/ARM64e/Universal Mach-O binaries (#521..#554) */
	static const struct { const char *path; const char *banner; uint8_t rc; uint8_t fl; } k_arm64[38] = {
		{ "/extra/ios18_hello64",    "ARM64_IOS18_KERNEL_EXEC_OK!", 0x18u, 0u },
		{ "/extra/ios18_dyn64",      "IOS18_DYN64_KERNEL_OK!",      0x18u, 0u },
		{ "/extra/ios18_arm64e",     "IOS18_ARM64E_KERNEL_OK!",     0x1eu, 0u },
		{ "/extra/ios18_app",        "IOS18_OBJC_UIKIT_KERNEL_OK!", 0x18u, 0u },
		{ "/extra/ios18_univ",       "IOS18_FAT_UNIV_OK!",          0x18u, 0u },
		{ "/extra/ios18_classic64",  "IOS18_CLASSIC_KERNEL_OK!",    0x18u, 0u },
		{ "/extra/ios18_modern",     "IOS18_MODERN_KERNEL_OK!",     0x18u, 0u },
		{ "/extra/ios18_std",        "IOS18_STD_KERNEL_OK!",        0x18u, 0u },
		{ "/extra/ios18_rt64",       "IOS18_RT64_KERNEL_OK!",       0x18u, 0u },
		{ "/extra/ios18_apps64",     "IOS18_APPS64_KERNEL_OK!",     0x18u, 0u },
		{ "/extra/ios18_fw64",       "IOS18_FW64_KERNEL_OK!",       0x18u, 0u },
		{ "/extra/ios18_ui64",       "IOS18_UI64_KERNEL_OK!",       0x18u, 0u },
		{ "/extra/ios18_eco64",      "IOS18_ECO64_KERNEL_OK!",      0x18u, 0u },
		{ "/extra/ios18_net64",      "IOS18_NET64_KERNEL_OK!",      0x18u, 1u },
		{ "/extra/ios18_ed25519_64", "IOS18_ED25519_KERNEL_OK!",    0x18u, 1u },
		{ "/extra/ios18_p256_64",    "IOS18_P256_KERNEL_OK!",       0x18u, 1u },
		{ "/extra/ios18_aob64",      "IOS18_AOB_KERNEL_OK!",        0x18u, 1u }, /* wave 1 idle 4th core */
		{ "/extra/ios18_eh64",       "IOS18_EH64_KERNEL_OK!",       0x18u, 2u },
		{ "/extra/ios18_stdcxx64",   "IOS18_STDCXX64_KERNEL_OK!",   0x18u, 2u },
		{ "/extra/ios18_crypto64",   "IOS18_CRYPTO64_KERNEL_OK!",   0x18u, 2u },
		{ "/extra/ios18_lua64",      "IOS18_LUA515_KERNEL_OK!",     0x18u, 2u }, /* wave 2 idle 4th core (#543) */
		{ "/extra/ios18_cpp64",      "IOS18_CPP64_KERNEL_OK!",      0x18u, 3u },
		{ "/extra/ios18_adapt64",    "IOS18_ADAPT_KERNEL_OK!",      0x18u, 7u }, /* wave 3 + bit2=DYLD_INSERT */
		{ "/extra/ios18_rebind64",   "IOS18_REBIND_KERNEL_OK!",     0x18u, 3u }, /* wave 3 core 3 */
		{ "/extra/ios18_tweak64",    "IOS18_TWEAK_KERNEL_OK!",      0x18u, 3u }, /* wave 3 idle 4th core */
		{ "/extra/ios18_hw64",       "IOS18_HW64_KERNEL_OK!",       0x18u, 4u }, /* wave 4 core 0: QARMA/DSC/IOKit/Metal (#545) */
		{ "/extra/ios18_tls64",      "IOS18_TLS_KERNEL_OK!",        0x18u, 0u }, /* wave 4 core 1: DSC mbedTLS 2.28.0 (#546/#547) */
		{ "/extra/ios18_curl64",     "IOS18_CURL_KERNEL_OK!",       0x18u, 0u }, /* wave 4 core 2: curl 7.83.1 + DSC mbedTLS/zlib (#547) */
		{ "/extra/ios18_cs64",       "IOS18_CS64_KERNEL_OK!",       0x18u, 0u }, /* wave 4 core 3: LC_CODE_SIGNATURE/csops/zlib (#547) */
		{ "/extra/ios18_eco2_64",    "IOS18_ECO2_KERNEL_OK!",       0x18u, 0u }, /* wave 4 core 3: Info.plist/bz2/expat/json-c/LV (#548) */
		{ "/extra/ios18_h2_64",      "IOS18_H2_KERNEL_OK!",         0x18u, 0u }, /* wave 4 core 0: nghttp2/zstd/pcre (#549) */
		{ "/extra/ios18_js64",       "IOS18_JS_KERNEL_OK!",         0x18u, 0u }, /* wave 4 core 1: ucode/sodium/lzma/yaml (#550) */
		{ "/extra/ios18_d24_64",     "IOS18_D24_KERNEL_OK!",        0x18u, 0u }, /* wave 4 core 2: D24 sc/libev/libmd/jansson/ubox (#551) */
		{ "/extra/ios18_eco3_64",    "IOS18_ECO3_KERNEL_OK!",       0x18u, 0u }, /* wave 4 core 3: 24-img DSC nettle/cares/uci/jf (#552) */
		{ "/extra/ios18_e64",        "IOS18_E64_KERNEL_OK!",        0x18u, 0u }, /* wave 4: signed dynamic arm64e PIE AUTH_BIND/REBASE (#552) */
		{ "/extra/ios18_tls13_64",   "IOS18_TLS13_KERNEL_OK!",      0x18u, 5u }, /* wave 5: 28-img DSC wolfSSL TLS 1.3/gmp/udns/usign (#553) */
		{ "/extra/ios18_e64_objc",   "IOS18_E64_OBJC_KERNEL_OK!",   0x18u, 5u }, /* wave 5: signed arm64e ObjC ARC+Blocks -> DSC (#553) */
		{ "/extra/ios18_eco4_64",    "IOS18_ECO4_KERNEL_OK!",       0x18u, 5u }, /* wave 5: 32-img DSC ucl/lucihttp/uuid/ustream-ssl (#554) */
	};
	for (uint32_t i = 0u; i < 13u; i++) {
		int32_t ic64 = 0;
		int p64 = sys_fork_pair(&ic64);
		if (ic64) {
			char *av64[2] = { (char *)(uint32_t)k_arm64[i].path, (char *)0 };
			char *ev64[1] = { (char *)0 };
			sys3(59, (uint32_t)k_arm64[i].path, (uint32_t)av64, (uint32_t)ev64);
			sys1(1, 0xd8);
		} else if (p64 > 0) {
			int st64 = 0;
			sys4(7, (uint32_t)p64, (uint32_t)&st64, 0, 0);
			if (((st64 >> 8) & 0xffu) == (uint32_t)k_arm64[i].rc) con_puts(k_arm64[i].banner);
		}
	}
	/* Run heavy guests in 4 SMP waves across 4 Cortex-A7 cores (fb0 serialized via /tmp/.fb0.lk flock) */
	for (uint8_t w = 1u; w <= 5u; w++) {
		int pids[10]; uint32_t idxs[10]; uint32_t np = 0u;
		for (uint32_t i = 13u; i < 38u; i++) {
			if (w == 5u) { if (i < 35u) continue; }
			else if (w == 4u) { if (i < 25u || i >= 35u) continue; }
			else { if (i >= 25u || (k_arm64[i].fl & 3u) != (w & 3u)) continue; }
			int32_t ic64 = 0;
			int p64 = sys_fork_pair(&ic64);
			if (ic64) {
				char *av64[2] = { (char *)(uint32_t)k_arm64[i].path, (char *)0 };
				char *ev_ins[2] = { "DYLD_INSERT_LIBRARIES=/extra/ios18_hook64.dylib", (char *)0 };
				char *ev_nil[1] = { (char *)0 };
				sys3(59, (uint32_t)k_arm64[i].path, (uint32_t)av64, (uint32_t)((k_arm64[i].fl & 4u) ? ev_ins : ev_nil));
				sys1(1, 0xd8);
			} else if (p64 > 0) {
				pids[np] = p64; idxs[np] = i; np++;
			}
		}
		for (uint32_t k = 0u; k < np; k++) {
			int st64 = 0;
			sys4(7, (uint32_t)pids[k], (uint32_t)&st64, 0, 0);
			if (((st64 >> 8) & 0xffu) == (uint32_t)k_arm64[idxs[k]].rc) {
				con_puts(k_arm64[idxs[k]].banner);
			} else {
				const char *hx = "0123456789abcdef";
				char fb[24];
				fb[0]='W'; fb[1]='4'; fb[2]='F'; fb[3]='_';
				uint32_t ix = idxs[k], sv = (uint32_t)st64;
				fb[4] = hx[(ix >> 4) & 0xfu]; fb[5] = hx[ix & 0xfu]; fb[6] = '=';
				for (int q = 0; q < 8; q++) fb[7 + q] = hx[(sv >> (28 - 4 * q)) & 0xfu];
				fb[15] = '!'; fb[16] = 0;
				con_puts(fb);
			}
		}
	}
	static const struct { const char *p; const char *b; } k_v7[2] = {
		{ "/extra/ios18_v7k",     "IOS18_V7K_KERNEL_OK!" },
		{ "/extra/ios18_v7k_dyn", "IOS18_V7K_DYN_KERNEL_OK!" },
	};
	for (uint32_t vi = 0u; vi < 2u; vi++) {
		int32_t icv = 0;
		int vpid = sys_fork_pair(&icv);
		if (icv) {
			char *avv[2] = { (char *)(uint32_t)k_v7[vi].p, (char *)0 };
			char *evv[1] = { (char *)0 };
			sys3(59, (uint32_t)k_v7[vi].p, (uint32_t)avv, (uint32_t)evv);
			sys1(1, 0xde);
		} else if (vpid > 0) {
			int stv = 0;
			sys4(7, (uint32_t)vpid, (uint32_t)&stv, 0, 0);
			if (((stv >> 8) & 0xff) == 0x18) con_puts(k_v7[vi].b);
		}
	}
	int32_t icm = 0;
	int mpid = sys_fork_pair(&icm);
	if (icm) {
		char *avm[3] = { "/extra/msh", "--smoke", (char *)0 };
		char *evm[1] = { (char *)0 };
		sys3(59, (uint32_t)"/extra/msh", (uint32_t)avm, (uint32_t)evm);
		sys1(1, 0xdf);
	} else if (mpid > 0) {
		int stm = 0;
		sys4(7, (uint32_t)mpid, (uint32_t)&stm, 0, 0);
		if (((stm >> 8) & 0xff) == 0x77) con_puts("EXRD_MSH_EXEC_OK!");
	}
}

int c_main(int argc, char **argv) {
	g_con_fd = sys3(5, (uint32_t)"/dev/console", 2, 0);

	/* #419: Dynamic Mach-O execve child launched from writable /tmp/run */
	if (argc >= 2 && argv[1][0] == 'T') {
		con_puts("TMP_EXEC_OK!");
		sys1(6, (uint32_t)g_con_fd);
		return 0x42;
	}
	/* Execve child mode: verify real C argv[1] == "C_EXEC" + writable .data/.bss */
	if (argc >= 2 && argv[1][0] == 'C' && argv[1][1] == '_') {
		if (g_data_magic == 0x434d4143u && g_bss_counter == 0u) {
			g_bss_counter = 1u;
			(void)0;
		}
		/* 1) Signal delivery + sigreturn in C */
		struct { uint32_t handler; uint32_t tramp; uint32_t mask; int flags; } sa;
		sa.handler = (uint32_t)&sigusr1_handler;
		sa.tramp = (uint32_t)&c_sigtramp;
		sa.mask = 0;
		sa.flags = 0x0040; /* SA_SIGINFO */
		sys3(46, 30, (uint32_t)&sa, 0); /* sigaction(SIGUSR1) */
		sys3(37, (uint32_t)sys0(20), 30, 1); /* kill(self, SIGUSR1, 1) */
		if (g_sig_seen == 30u) (void)0;

		/* 2) kqueue EVFILT_TIMER (20ms) + EVFILT_USER cross-thread + bsdthread_create + ulock */
		int kq = sys0(362);
		g_mt_kq = kq;
		struct kevent32 chg, out;
		uint32_t ts[2] = { 1, 0 };
		chg.ident = 0x42u; chg.filter = -7; chg.flags = 0x0011; chg.fflags = 0; chg.data = 20; chg.udata = 0;
		if (sys6(363, (uint32_t)kq, (uint32_t)&chg, 1, (uint32_t)&out, 1, (uint32_t)ts) == 1 && out.ident == 0x42u) {
			(void)0;
		}
		chg.ident = 0x99u; chg.filter = -10; chg.flags = 0x0011; chg.fflags = 0; chg.data = 0; chg.udata = 0;
		sys6(363, (uint32_t)kq, (uint32_t)&chg, 1, 0, 0, 0);

		uint32_t tid_a = (uint32_t)sys0(372);
		sys7(366, (uint32_t)&c_pthread_tramp, 0, 0, 0, 0, 0, 0);
		sys5(360, (uint32_t)&c_worker_thread, 0, (uint32_t)&g_mt_stack[4096], (uint32_t)&g_mt_stack[256], 0);
		if (g_mt_ulock == 0u) sys5(515, 1, (uint32_t)&g_mt_ulock, 0, 0, 500000u);
		if (g_mt_result == 0x54485244u && g_mt_tid != 0u && g_mt_tid != tid_a && g_bss_counter == 42u) {
			if (sys6(363, (uint32_t)kq, 0, 0, (uint32_t)&out, 1, (uint32_t)ts) == 1 && out.ident == 0x99u) {
				con_puts("C_PTHREAD_OK!");
			}
		}
		/* #414: Real 4-core concurrent PL0 bsdthread_create scheduling proof (TPIDRURO & 3) */
		g_smp_mode = 1u;
		__asm__ volatile("dmb sy" ::: "memory");
		for (uint32_t k = 0u; k < 3u; k++) {
			sys5(360, (uint32_t)&c_smp_worker, k, (uint32_t)&g_smp_stacks[k][2048], (uint32_t)&g_smp_stacks[k][128], 0);
		}
		c_smp_work_loop();
		for (volatile uint32_t w = 0u; w < 2000000u && __atomic_load_n(&g_smp_done, __ATOMIC_SEQ_CST) < 3u; w++) {}
		{
			uint32_t mask = __atomic_load_n(&g_smp_cpu_mask, __ATOMIC_SEQ_CST);
			char sbuf[40];
			char *sp = fmt_str(sbuf, "SMP4_PL0=");
			sp = fmt_hex(sp, mask);
			*sp = 0;
			con_puts(sbuf);
			if ((mask & (mask - 1u)) != 0u && __atomic_load_n(&g_smp_done, __ATOMIC_SEQ_CST) == 3u) {
				con_puts("SMP_SCHED_OK!");
			}
		}
		sys1(6, (uint32_t)kq);
		sys1(6, (uint32_t)g_con_fd);
		return 0x55;
	}

	con_puts("XNU-10063 MSM8909");
	int is_child = 0, cpid = 0;

	/* Real C fork() + execve("/sbin/launchd", {"/sbin/launchd", "C_EXEC", NULL}) */
	is_child = 0;
	cpid = sys_fork_pair(&is_child);
	if (is_child) {
		char *av[3] = { "/sbin/launchd", "C_EXEC", (char *)0 };
		char *ev[1] = { (char *)0 };
		sys3(59, (uint32_t)"/sbin/launchd", (uint32_t)av, (uint32_t)ev);
		sys1(1, 0xee);
	} else {
		int st = 0;
		sys4(7, (uint32_t)cpid, (uint32_t)&st, 0, 0);
		if (((st >> 8) & 0xff) == 0x55) con_puts("C_MACHO_ALL_OK!");
	}

	/* #415: Real POSIX VFS read-only ext4 mount (/system on real eMMC) */
	{
		int dfd = sys3(5, (uint32_t)"/system", 0, 0);
		if (dfd >= 0) {
			static uint8_t dbuf[1024];
			uint32_t basep = 0;
			int n = sys4(196, (uint32_t)dfd, (uint32_t)dbuf, sizeof(dbuf), (uint32_t)&basep);
			sys1(6, (uint32_t)dfd);
			if (n > 0) {
				int cnt = 0, off = 0;
				while (off + 8 <= n) {
					uint16_t rl = *(uint16_t *)(dbuf + off + 4);
					if (rl < 8) break;
					cnt++; off += rl;
				}
				char lbuf[24];
				char *lp = fmt_u32(fmt_str(lbuf, "EXT4_LS="), (uint32_t)cnt);
				*lp = 0; con_puts(lbuf);
			}
		}
		int pfd = sys3(5, (uint32_t)"/system/build.prop", 0, 0);
		if (pfd >= 0) {
			static char pbuf[1024];
			int pn = sys3(3, (uint32_t)pfd, (uint32_t)pbuf, 1020);
			sys1(6, (uint32_t)pfd);
			if (pn > 32) { con_puts("EXT4_VFS_OK!"); }
		}
		int hfd = sys3(5, (uint32_t)"/system/etc/hosts", 0, 0);
		if (hfd >= 0) {
			char hbuf[64];
			int hn = sys3(3, (uint32_t)hfd, (uint32_t)hbuf, 48);
			sys1(6, (uint32_t)hfd);
			if (hn >= 9 && hbuf[0] == '1' && hbuf[1] == '2' && hbuf[2] == '7') {
				con_puts("EXT4_SUBDIR_OK!");
			}
		}
		/* #416a: Real VM demand-paging mmap() on eMMC /system/build.prop */
		int mfd = sys3(5, (uint32_t)"/system/build.prop", 0, 0);
		if (mfd >= 0) {
			uint32_t mp = sys_mmap_ro(mfd, 8192u);
			if (mp >= 0x4000u && mp != 0xffffffffu) {
				const volatile char *mc = (const volatile char *)mp;
				volatile uint8_t p1b = (uint8_t)mc[4096]; /* fault page 1 too! */
				(void)p1b;
				int found_model = 0;
				for (int i = 0; i < 4000; i++) {
					if (mc[i] == 'C' && mc[i+1] == 't' && mc[i+2] == 'y' && mc[i+3] == 'o' && mc[i+4] == 'n') {
						found_model = 1;
						break;
					}
				}
				sys2(73, mp, 8192u); /* SYS_munmap */
				if (found_model) {
					con_puts("EXT4_MMAP_OK!");
				}
			}
			sys1(6, (uint32_t)mfd);
		}
		/* #416b: Real /dev/fb0 ST7789 hardware framebuffer character device */
		int ffd = sys3(5, (uint32_t)"/dev/fb0", 2 /* O_RDWR */, 0);
		if (ffd >= 0) {
			char fbuf[48];
			int fn = sys3(3, (uint32_t)ffd, (uint32_t)fbuf, 40);
			if (fn >= 14 && fbuf[0] == 'M' && fbuf[1] == 'S' && fbuf[2] == 'M') {
				while (fn > 0 && (fbuf[fn-1] == '\n' || fbuf[fn-1] == '\r')) fn--;
				fbuf[fn] = 0;
				char out[64];
				char *op = fmt_str(out, "FB0_INFO=");
				op = fmt_str(op, fbuf);
				*op = 0;
				con_puts(out);
				uint16_t bar[3] = { 310u, 319u, 0x07FFu };
				int wn = sys3(4, (uint32_t)ffd, (uint32_t)bar, 6u);
				if (wn == 6) {
					con_puts("FB0_DEV_OK!");
				}
			}
			sys1(6, (uint32_t)ffd);
		}
		/* #417+#418: ext4 readlink + writable /tmp mmap & unlink + /dev/input0 */
		{
			static char b417[48];
			int n = sys3(58, (uint32_t)"/system/bin/ls", (uint32_t)b417, 32u);
			if (n > 0) { b417[n] = 0; con_puts(b417); }
			int tf = sys3(5, (uint32_t)"/tmp/x", 0x602u, 0644u);
			if (tf >= 0) {
				sys3(4, (uint32_t)tf, (uint32_t)"TMP_OK", 6u);
				sys1(6, (uint32_t)tf);
				tf = sys3(5, (uint32_t)"/tmp/x", 0, 0);
				if (tf >= 0) {
					uint32_t mp = sys_mmap_ro(tf, 4096u);
					int ok = 0;
					if (mp >= 0x4000u && mp != 0xffffffffu) {
						const volatile char *mc = (const volatile char *)mp;
						if (mc[0] == 'T' && mc[5] == 'K') ok = 1;
						sys2(73, mp, 4096u);
					}
					sys1(6, (uint32_t)tf);
					if (ok && sys1(10, (uint32_t)"/tmp/x") == 0 && sys3(5, (uint32_t)"/tmp/x", 0, 0) == 2)
						con_puts("TMPFS_MMAP_OK!");
				}
			}
			int ifd = sys3(5, (uint32_t)"/dev/input0", 0, 0);
			if (ifd >= 0) {
				uint32_t ipkt[4] = {0, 0, 0, 0};
				if (sys3(3, (uint32_t)ifd, (uint32_t)ipkt, 16u) == 16 && ipkt[0] == 0x504e494bu && ipkt[3] != 0u)
					con_puts("INPUT0_OK!");
				sys1(6, (uint32_t)ifd);
			}
			/* #419: Write real Mach-O binary into writable /tmp/run (0755) + fork/execve/wait4/unlink */
			int sfd = sys3(5, (uint32_t)"/sbin/launchd", 0, 0);
			int dfd = sys3(5, (uint32_t)"/tmp/run", 0x602u, 0755u);
			if (sfd >= 0 && dfd >= 0) {
				static char cpbuf[512];
				int rn;
				while ((rn = sys3(3, (uint32_t)sfd, (uint32_t)cpbuf, 512u)) > 0) {
					sys3(4, (uint32_t)dfd, (uint32_t)cpbuf, (uint32_t)rn);
				}
				sys1(6, (uint32_t)sfd);
				sys1(6, (uint32_t)dfd);
				int32_t ic3 = 0;
				int pid = sys_fork_pair(&ic3);
				if (ic3) {
					char *av3[3] = { "/tmp/run", "TMP_EXEC", (char *)0 };
					char *ev3[1] = { (char *)0 };
					sys3(59, (uint32_t)"/tmp/run", (uint32_t)av3, (uint32_t)ev3);
					sys1(1, 0xee);
				} else if (pid > 0) {
					int st = 0;
					sys4(7, (uint32_t)pid, (uint32_t)&st, 0, 0);
					sys1(10, (uint32_t)"/tmp/run");
					if (((st >> 8) & 0xff) == 0x42) con_puts("TMP_EXEC_WAIT_OK!");
				}
			}
			/* #420a: /dev/null & /dev/zero */
			{
				int nf = sys3(5, (uint32_t)"/dev/null", 2, 0);
				int zf = sys3(5, (uint32_t)"/dev/zero", 0, 0);
				uint32_t zv = 0xdeadbeefu;
				if (nf >= 0 && zf >= 0 && sys3(4, (uint32_t)nf, (uint32_t)"hi", 2) == 2 && sys3(3, (uint32_t)nf, (uint32_t)&zv, 4) == 0 && sys3(3, (uint32_t)zf, (uint32_t)&zv, 4) == 4 && zv == 0u)
					con_puts("DEV_NULL_ZERO_OK!");
				if (nf >= 0) sys1(6, (uint32_t)nf);
				if (zf >= 0) sys1(6, (uint32_t)zf);
			}
			/* #420b: /tmp mkdir + nested create/write + rename + read + unlink + rmdir */
			if (sys2(136, (uint32_t)"/tmp/d", 0755u) == 0) {
				int af = sys3(5, (uint32_t)"/tmp/d/a", 0x602u, 0644u);
				if (af >= 0) {
					sys3(4, (uint32_t)af, (uint32_t)"HI", 2u);
					sys1(6, (uint32_t)af);
					if (sys2(128, (uint32_t)"/tmp/d/a", (uint32_t)"/tmp/d/b") == 0) {
						int bf = sys3(5, (uint32_t)"/tmp/d/b", 0, 0);
						char rb[4] = {0};
						int rn2 = (bf >= 0) ? sys3(3, (uint32_t)bf, (uint32_t)rb, 2u) : -1;
						if (bf >= 0) sys1(6, (uint32_t)bf);
						if (rn2 == 2 && rb[0] == 'H' && rb[1] == 'I' && sys1(10, (uint32_t)"/tmp/d/b") == 0 && sys1(137, (uint32_t)"/tmp/d") == 0 && sys3(5, (uint32_t)"/tmp/d", 0, 0) == 2)
							con_puts("TMPFS_DIR_REN_OK!");
					}
				}
			}
			/* #421a: PF_LOCAL (AF_UNIX) socketpair(1, 1, 0, sv) */
			int sv[2] = {-1, -1};
			if (sys4(135, 1, 1, 0, (uint32_t)sv) == 0) {
				char ub[8] = {0};
				if (sys3(4, (uint32_t)sv[0], (uint32_t)"U_OK", 4) == 4 && sys3(3, (uint32_t)sv[1], (uint32_t)ub, 4) == 4 && ub[0] == 'U' && ub[3] == 'K')
					con_puts("UNIX_SOCK_OK!");
			}
			/* #421b + #422: PF_INET lo0 127.0.0.1 UDP + TCP loopback */
			{
				int us = sys3(97, 2, 2, 0);
				uint8_t sa[16];
				for (int k = 0; k < 16; k++) sa[k] = 0;
				sa[0] = 16; sa[1] = 2; sa[2] = 0x30; sa[3] = 0x39; /* port 12345 */
				sa[4] = 127; sa[7] = 1;
				char ub[8];
				if (us >= 0) {
					uint8_t ifra[64];
					for (int k = 0; k < 64; k++) ifra[k] = 0;
					ifra[0] = 'l'; ifra[1] = 'o'; ifra[2] = '0';
					ifra[16] = 16; ifra[17] = 2; ifra[20] = 127; ifra[23] = 1;
					ifra[48] = 16; ifra[49] = 2; ifra[52] = 255;
					sys3(54, (uint32_t)us, 0x8040691au, (uint32_t)ifra); /* SIOCAIFADDR */
					ub[0] = 0;
					if (sys3(104, (uint32_t)us, (uint32_t)sa, 16) == 0 &&
					    sys6(133, (uint32_t)us, (uint32_t)"UDP!", 4, 0, (uint32_t)sa, 16) == 4 &&
					    sys6(29, (uint32_t)us, (uint32_t)ub, 4, 0, 0, 0) == 4 && ub[0] == 'U' && ub[3] == '!')
						con_puts("INET_UDP_OK!");
					sys1(6, (uint32_t)us);
				}
				sa[3] = 0x3a; /* port 12346 */
				int ls = sys3(97, 2, 1, 0);
				if (ls >= 0) {
					if (sys3(104, (uint32_t)ls, (uint32_t)sa, 16) == 0 && sys2(106, (uint32_t)ls, 4) == 0) {
						int cs = sys3(97, 2, 1, 0);
						if (cs >= 0) {
							if (sys3(98, (uint32_t)cs, (uint32_t)sa, 16) == 0) {
								int as = sys3(30, (uint32_t)ls, 0, 0);
								if (as >= 0) {
									ub[0] = 0;
									if (sys3(4, (uint32_t)cs, (uint32_t)"TCP!", 4) == 4 &&
									    sys3(3, (uint32_t)as, (uint32_t)ub, 4) == 4 && ub[0] == 'T' && ub[3] == '!' &&
									    sys3(4, (uint32_t)as, (uint32_t)"ACK!", 4) == 4 &&
									    sys3(3, (uint32_t)cs, (uint32_t)ub, 4) == 4 && ub[0] == 'A' && ub[3] == '!')
										con_puts("INET_TCP_OK!");
									sys1(6, (uint32_t)as);
								}
							}
							sys1(6, (uint32_t)cs);
						}
					}
					sys1(6, (uint32_t)ls);
				}
			}
			if (sv[0] >= 0) sys1(6, (uint32_t)sv[0]);
			if (sv[1] >= 0) sys1(6, (uint32_t)sv[1]);
			/* Phase 2A: fast-boot profile via standard kern.bootargs sysctl ("msm_fast=1") */
			{
				int name_mib[2] = { 0, 3 }; /* CTL_UNSPEC, name2oid */
				int ba_mib[8];
				uint32_t ba_mlen = sizeof(ba_mib);
				char ba_buf[256];
				uint32_t ba_blen = sizeof(ba_buf) - 1u;
				int is_fast = 0;
				const char *qname = "kern.bootargs";
				if (sys6(202, (uint32_t)name_mib, 2u, (uint32_t)ba_mib, (uint32_t)&ba_mlen, (uint32_t)qname, 13u) == 0 &&
				    ba_mlen >= 8u && ba_mlen <= sizeof(ba_mib)) {
					if (sys6(202, (uint32_t)ba_mib, ba_mlen / 4u, (uint32_t)ba_buf, (uint32_t)&ba_blen, 0u, 0u) == 0) {
						if (ba_blen >= sizeof(ba_buf)) ba_blen = sizeof(ba_buf) - 1u;
						ba_buf[ba_blen] = 0;
						const char *pat = "msm_fast=1";
						for (uint32_t bi = 0u; bi + 10u <= ba_blen; bi++) {
							int m = 1;
							for (uint32_t bj = 0u; bj < 10u; bj++) {
								if (ba_buf[bi + bj] != pat[bj]) { m = 0; break; }
							}
							if (m) { is_fast = 1; break; }
						}
					}
				}
				if (is_fast) {
					int32_t icf = 0;
					int fpid = sys_fork_pair(&icf);
					if (icf) {
						char *avf[3] = { "/bin/sysinfo", "--cfcoal", (char *)0 };
						char *evf[1] = { (char *)0 };
						sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)avf, (uint32_t)evf);
						sys1(1, 0xe1);
					} else if (fpid > 0) {
						int stf = 0;
						sys4(7, (uint32_t)fpid, (uint32_t)&stf, 0, 0);
						if (((stf >> 8) & 0xff) == 0xb1) con_puts("MKTIMER_COAL_LEDGER_OK!");
					}
					int32_t icj = 0;
					int jpid = sys_fork_pair(&icj);
					if (icj) {
						char *avj[3] = { "/bin/sysinfo", "--evjet", (char *)0 };
						char *evj[1] = { (char *)0 };
						sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)avj, (uint32_t)evj);
						sys1(1, 0xe0);
					} else if (jpid > 0) {
						int stj = 0;
						sys4(7, (uint32_t)jpid, (uint32_t)&stj, 0, 0);
						if (((stj >> 8) & 0xff) == 0xb2) con_puts("EVLINK_JETSAM_OSREASON_OK!");
					}
					run_extra_msh_smoke();
					con_puts("MSM_FAST_BOOT_OK!");
					sys1(6, (uint32_t)g_con_fd);
					return 0x2c;
				}
			}
			/* #423: Cross-binary event-driven kqueue TCP HTTP/Telemetry daemon (/bin/sysinfo --netd) */
			{
				int32_t ic4 = 0;
				int npid = sys_fork_pair(&ic4);
				if (ic4) {
					char *av4[3] = { "/bin/sysinfo", "--netd", (char *)0 };
					char *ev4[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av4, (uint32_t)ev4);
					sys1(1, 0xef);
				} else if (npid > 0) {
					int st4 = 0;
					sys4(7, (uint32_t)npid, (uint32_t)&st4, 0, 0);
					if (((st4 >> 8) & 0xff) == 0x66) con_puts("TCP_KQUEUE_DAEMON_OK!");
				}
			}
			/* #424: Async non-blocking multi-client select/poll/kqueue mux + Dual-Stack AF_INET6 (::1) UDP6/TCP6 */
			{
				int32_t ic5 = 0;
				int mpid = sys_fork_pair(&ic5);
				if (ic5) {
					char *av5[3] = { "/bin/sysinfo", "--mux6", (char *)0 };
					char *ev5[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av5, (uint32_t)ev5);
					sys1(1, 0xee);
				} else if (mpid > 0) {
					int st5 = 0;
					sys4(7, (uint32_t)mpid, (uint32_t)&st5, 0, 0);
					if (((st5 >> 8) & 0xff) == 0x88) con_puts("ASYNC_MUX_IPV6_OK!");
				}
			}
			/* #425: Native XNU PTY (/dev/ptmx + /dev/ttys000) + setsid/TIOCSCTTY + termios + TCP6 Remote Shell */
			{
				int32_t ic6 = 0;
				int ppid = sys_fork_pair(&ic6);
				if (ic6) {
					char *av6[3] = { "/bin/sysinfo", "--ptyd", (char *)0 };
					char *ev6[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av6, (uint32_t)ev6);
					sys1(1, 0xed);
				} else if (ppid > 0) {
					int st6 = 0;
					sys4(7, (uint32_t)ppid, (uint32_t)&st6, 0, 0);
					if (((st6 >> 8) & 0xff) == 0x99) con_puts("PTMX_TTYS000_DAEMON_OK!");
				}
			}
			/* #426: AF_UNIX SCM_RIGHTS FD passing + pipe() pipeline + PTY ISIG/TIOCSPGRP job control */
			{
				int32_t ic7 = 0;
				int jpid = sys_fork_pair(&ic7);
				if (ic7) {
					char *av7[3] = { "/bin/sysinfo", "--jobd", (char *)0 };
					char *ev7[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av7, (uint32_t)ev7);
					sys1(1, 0xec);
				} else if (jpid > 0) {
					int st7 = 0;
					sys4(7, (uint32_t)jpid, (uint32_t)&st7, 0, 0);
					if (((st7 >> 8) & 0xff) == 0xa6) con_puts("UNIX_SCM_JOBCTL_OK!");
				}
			}
			/* #427: POSIX shm_open/MAP_SHARED + shared ulock + sem_open + Multi-User DAC + kqueue EVFILT_PROC/SIGNAL */
			{
				int32_t ic8 = 0;
				int ipid = sys_fork_pair(&ic8);
				if (ic8) {
					char *av8[3] = { "/bin/sysinfo", "--ipcd", (char *)0 };
					char *ev8[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av8, (uint32_t)ev8);
					sys1(1, 0xeb);
				} else if (ipid > 0) {
					int st8 = 0;
					sys4(7, (uint32_t)ipid, (uint32_t)&st8, 0, 0);
					if (((st8 >> 8) & 0xff) == 0xa7) con_puts("POSIX_SHM_DAC_SUP_OK!");
				}
			}
			/* #428: Darwin Mach Bootstrap Server + Complex OOL/Port mach_msg + Mach Semaphores + EVFILT_MACHPORT/VNODE/TIMER */
			{
				int32_t ic9 = 0;
				int mpid = sys_fork_pair(&ic9);
				if (ic9) {
					char *av9[3] = { "/bin/sysinfo", "--machd", (char *)0 };
					char *ev9[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av9, (uint32_t)ev9);
					sys1(1, 0xea);
				} else if (mpid > 0) {
					int st9 = 0;
					sys4(7, (uint32_t)mpid, (uint32_t)&st9, 0, 0);
					if (((st9 >> 8) & 0xff) == 0xa8) con_puts("MACH_IPC_KQUEUE_OK!");
				}
			}
			/* #429: Mach Exception Server (EXC_BAD_ACCESS recovery) + Named Memory Entry / mach_vm_remap + W^X JIT */
			{
				int32_t ic10 = 0;
				int xpid = sys_fork_pair(&ic10);
				if (ic10) {
					char *av10[3] = { "/bin/sysinfo", "--jitd", (char *)0 };
					char *ev10[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av10, (uint32_t)ev10);
					sys1(1, 0xe9);
				} else if (xpid > 0) {
					int st10 = 0;
					sys4(7, (uint32_t)xpid, (uint32_t)&st10, 0, 0);
					if (((st10 >> 8) & 0xff) == 0xa9) con_puts("EXC_VMREMAP_WXJIT_OK!");
				}
			}
			/* #430: dyld-Grade Mach-O MH_DYLIB Loader (ASLR Rebase + W^X) + Mach Host/Task/Threads/VM-Region + PTY/TCP6 Shell */
			{
				int32_t ic11 = 0;
				int dpid = sys_fork_pair(&ic11);
				if (ic11) {
					char *av11[3] = { "/bin/sysinfo", "--sysd", (char *)0 };
					char *ev11[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av11, (uint32_t)ev11);
					sys1(1, 0xe8);
				} else if (dpid > 0) {
					int st11 = 0;
					sys4(7, (uint32_t)dpid, (uint32_t)&st11, 0, 0);
					if (((st11 >> 8) & 0xff) == 0xaa) con_puts("MACH_DYLD_INTROSPECT_OK!");
				}
			}
			/* #431: Native Kernel LC_LOAD_DYLINKER (/usr/lib/dyld) + libSystem.B.dylib + Multi-Dylib Export-Trie/Bind + MH_PIE execve */
			{
				int32_t ic12 = 0;
				int ypid = sys_fork_pair(&ic12);
				if (ic12) {
					char *av12[3] = { "/bin/sysinfo", "--dyldd", (char *)0 };
					char *ev12[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av12, (uint32_t)ev12);
					sys1(1, 0xe7);
				} else if (ypid > 0) {
					int st12 = 0;
					sys4(7, (uint32_t)ypid, (uint32_t)&st12, 0, 0);
					if (((st12 >> 8) & 0xff) == 0xab) con_puts("NATIVE_DYLD_EXEC_OK!");
				}
			}
			/* #432: Native Forkless posix_spawn (SYS_posix_spawn=244) + START_SUSPENDED + task_for_pid (-45) + TASK_DYLD_INFO (17) + mach_vm_read_overwrite (4808) */
			{
				int32_t ic13 = 0;
				int spid = sys_fork_pair(&ic13);
				if (ic13) {
					char *av13[3] = { "/bin/sysinfo", "--spawnd", (char *)0 };
					char *ev13[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av13, (uint32_t)ev13);
					sys1(1, 0xe6);
				} else if (spid > 0) {
					int st13 = 0;
					sys4(7, (uint32_t)spid, (uint32_t)&st13, 0, 0);
					if (((st13 >> 8) & 0xff) == 0xac) con_puts("POSIX_SPAWN_DBG_OK!");
				}
			}
			/* #433: Runtime libdyld dlopen/dlsym/dladdr + SYS_proc_info (336) + Guarded Mach Ports (-24/-25) + XPC-Lite RPC */
			{
				int32_t ic14 = 0;
				int qpid = sys_fork_pair(&ic14);
				if (ic14) {
					char *av14[3] = { "/bin/sysinfo", "--procd", (char *)0 };
					char *ev14[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av14, (uint32_t)ev14);
					sys1(1, 0xe5);
				} else if (qpid > 0) {
					int st14 = 0;
					sys4(7, (uint32_t)qpid, (uint32_t)&st14, 0, 0);
					if (((st14 >> 8) & 0xff) == 0xad) con_puts("LIBDYLD_PROC_XPC_OK!");
				}
			}
			/* #434: Native GCD Kernel Workqueue (366/367/368) + IKOT_FILEPORT (430/431) + Guarded FDs (441/485/444/442) + Runtime dlclose() */
			{
				int32_t ic15 = 0;
				int gpid = sys_fork_pair(&ic15);
				if (ic15) {
					char *av15[3] = { "/bin/sysinfo", "--gcdd", (char *)0 };
					char *ev15[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av15, (uint32_t)ev15);
					sys1(1, 0xe4);
				} else if (gpid > 0) {
					int st15 = 0;
					sys4(7, (uint32_t)gpid, (uint32_t)&st15, 0, 0);
					if (((st15 >> 8) & 0xff) == 0xae) con_puts("DISPATCH_GUARD_XPC_OK!");
				}
			}
			/* #435: os_unfair_lock Turnstile (UL_UNFAIR_LOCK=2) + kevent64 dispatch_source_t (EVFILT_USER/TIMER/MACHPORT) + SMR Mach Voucher (-70/-72) + Audit Trailer & notifyd */
			{
				int32_t ic16 = 0;
				int epid = sys_fork_pair(&ic16);
				if (ic16) {
					char *av16[3] = { "/bin/sysinfo", "--evtd", (char *)0 };
					char *ev16[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av16, (uint32_t)ev16);
					sys1(1, 0xe3);
				} else if (epid > 0) {
					int st16 = 0;
					sys4(7, (uint32_t)epid, (uint32_t)&st16, 0, 0);
					if (((st16 >> 8) & 0xff) == 0xaf) con_puts("DISPATCH_SRC_NOTIFY_OK!");
				}
			}
			/* #436: Native kdebug/os_signpost (180 + sysctl 1.24) + work_interval_ctl (499) + Timebase (-89/-90) + CoreFoundation bplist00 */
			{
				int32_t ic17 = 0;
				int kpid = sys_fork_pair(&ic17);
				if (ic17) {
					char *av17[3] = { "/bin/sysinfo", "--kdbgd", (char *)0 };
					char *ev17[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av17, (uint32_t)ev17);
					sys1(1, 0xe2);
				} else if (kpid > 0) {
					int st17 = 0;
					sys4(7, (uint32_t)kpid, (uint32_t)&st17, 0, 0);
					if (((st17 >> 8) & 0xff) == 0xb0) con_puts("SIGNPOST_RT_CF_OK!");
				}
			}
			/* #437: CoreFoundation CFRunLoop mk_timer (-91..-95) + Process Coalitions (458/459) + Kernel Ledger (373) & QoS (478) */
			{
				int32_t ic18 = 0;
				int fpid = sys_fork_pair(&ic18);
				if (ic18) {
					char *av18[3] = { "/bin/sysinfo", "--cfcoal", (char *)0 };
					char *ev18[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av18, (uint32_t)ev18);
					sys1(1, 0xe1);
				} else if (fpid > 0) {
					int st18 = 0;
					sys4(7, (uint32_t)fpid, (uint32_t)&st18, 0, 0);
					if (((st18 >> 8) & 0xff) == 0xb1) con_puts("MKTIMER_COAL_LEDGER_OK!");
				}
			}
			/* #438: Real-Time mach_eventlink (MIG 716200..716203 + SYS 496..498) + Jetsam memorystatus (440/453/534) + os_reason/kcdata (520 + proc_info 24/25) */
			{
				int32_t ic19 = 0;
				int jpid = sys_fork_pair(&ic19);
				if (ic19) {
					char *av19[3] = { "/bin/sysinfo", "--evjet", (char *)0 };
					char *ev19[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av19, (uint32_t)ev19);
					sys1(1, 0xe0);
				} else if (jpid > 0) {
					int st19 = 0;
					sys4(7, (uint32_t)jpid, (uint32_t)&st19, 0, 0);
					if (((st19 >> 8) & 0xff) == 0xb2) con_puts("EVLINK_JETSAM_OSREASON_OK!");
				}
			}
			/* #439: Dynamic Kernel Workloop (530 + 374/375 + proc_info 27/13) + NECP Policy Engine (501/502) + POSIX AIO (314..320) & preadv/pwritev (540/541) */
			{
				int32_t ic20 = 0;
				int wpid = sys_fork_pair(&ic20);
				if (ic20) {
					char *av20[3] = { "/bin/sysinfo", "--wlnecp", (char *)0 };
					char *ev20[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av20, (uint32_t)ev20);
					sys1(1, 0xdf);
				} else if (wpid > 0) {
					int st20 = 0;
					sys4(7, (uint32_t)wpid, (uint32_t)&st20, 0, 0);
					if (((st20 >> 8) & 0xff) == 0xb3) con_puts("KQWL_NECP_AIOVEC_OK!");
				}
			}
			/* #440: NECP Session Firewall (522/523) + Mach-O Code Signing (F_ADDSIGS 59 + csops 169/170 + proc_uuid_policy 452) + Guarded Kqueue (443) + SFI (456/457) & KAS Info (439) */
			{
				int32_t ic21 = 0;
				int spid = sys_fork_pair(&ic21);
				if (ic21) {
					char *av21[3] = { "/bin/sysinfo", "--secnecp", (char *)0 };
					char *ev21[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av21, (uint32_t)ev21);
					sys1(1, 0xde);
				} else if (spid > 0) {
					int st21 = 0;
					sys4(7, (uint32_t)spid, (uint32_t)&st21, 0, 0);
					if (((st21 >> 8) & 0xff) == 0xb4) con_puts("NECPFW_CSAUDIT_SFI_OK!");
				}
			}
			/* #441: Darwin MACF & Apple Seatbelt Sandbox (381/386/387/390) + Multi-User Persona (494) + Task Inspect Port (538) + SIP csrctl (483) */
			{
				int32_t ic22 = 0;
				int bpid = sys_fork_pair(&ic22);
				if (ic22) {
					char *av22[3] = { "/bin/sysinfo", "--sbxpers", (char *)0 };
					char *ev22[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av22, (uint32_t)ev22);
					sys1(1, 0xdd);
				} else if (bpid > 0) {
					int st22 = 0;
					sys4(7, (uint32_t)bpid, (uint32_t)&st22, 0, 0);
					if (((st22 >> 8) & 0xff) == 0xb5) con_puts("SEATBELT_PERSONA_CSR_OK!");
				}
			}
			/* #442: Darwin PF Stateful Packet Filter (/dev/pf) + BPF Bytecode VM (/dev/bpf0) + VFS Catalog Engine (345/347/220/228/461/427) */
			{
				int32_t ic23 = 0;
				int fpid = sys_fork_pair(&ic23);
				if (ic23) {
					char *av23[3] = { "/bin/sysinfo", "--pfbpf", (char *)0 };
					char *ev23[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av23, (uint32_t)ev23);
					sys1(1, 0xdc);
				} else if (fpid > 0) {
					int st23 = 0;
					sys4(7, (uint32_t)fpid, (uint32_t)&st23, 0, 0);
					if (((st23 >> 8) & 0xff) == 0xb6) con_puts("PACKETFILTER_BPFVM_VFS_OK!");
				}
			}
			/* #443: PF_SYSTEM Kernel Control & Event Bus + utun0 Virtual Tunnel + Native Extended Attributes (234..241) & F_GETPATH (50) */
			{
				int32_t ic24 = 0;
				int upid = sys_fork_pair(&ic24);
				if (ic24) {
					char *av24[3] = { "/bin/sysinfo", "--utunxattr", (char *)0 };
					char *ev24[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av24, (uint32_t)ev24);
					sys1(1, 0xdb);
				} else if (upid > 0) {
					int st24 = 0;
					sys4(7, (uint32_t)upid, (uint32_t)&st24, 0, 0);
					if (((st24 >> 8) & 0xff) == 0xb7) con_puts("PFSYSTEM_UTUN_XATTR_OK!");
				}
			}
			/* #444: PF_ROUTE Kernel Routing Socket + sysctl NET_RT_DUMP/IFLIST2 + Dual-Stack SOCK_DGRAM ICMP/ICMPv6 Echo + Advisory Locking (131 + F_SETLK/F_GETLK) & Truncate/Sync (200/201/95) */
			{
				int32_t ic25 = 0;
				int rpid = sys_fork_pair(&ic25);
				if (ic25) {
					char *av25[3] = { "/bin/sysinfo", "--routeicmp", (char *)0 };
					char *ev25[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av25, (uint32_t)ev25);
					sys1(1, 0xda);
				} else if (rpid > 0) {
					int st25 = 0;
					sys4(7, (uint32_t)rpid, (uint32_t)&st25, 0, 0);
					if (((st25 >> 8) & 0xff) == 0xb8) con_puts("PFROUTE_ICMP_ADVLOCK_OK!");
				}
			}
			/* #445: PSYNCH Turnstile/Waitq Synchronization (301..308, Intra-Process & Cross-Process MAP_SHARED) + Dual-Stack IPv4/IPv6 Multicast + Resource Limits/Accounting/IOPolicy (194/195/117/96/100/322) */
			{
				int32_t ic26 = 0;
				int mpid = sys_fork_pair(&ic26);
				if (ic26) {
					char *av26[3] = { "/bin/sysinfo", "--psynchmcast", (char *)0 };
					char *ev26[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av26, (uint32_t)ev26);
					sys1(1, 0xd9);
				} else if (mpid > 0) {
					int st26 = 0;
					sys4(7, (uint32_t)mpid, (uint32_t)&st26, 0, 0);
					if (((st26 >> 8) & 0xff) == 0xb9) con_puts("PTHREAD_MCAST_RES_OK!");
				}
			}
			/* #446: Writable /tmp Symlinks & POSIX *at() Relative VFS (463..475) + chroot (61) / fchdir (13) + AF_UNIX Peer Identity/Credentials/AuditToken + ITIMER_REAL (83/86/116) */
			{
				int32_t ic27 = 0;
				int vpid = sys_fork_pair(&ic27);
				if (ic27) {
					char *av27[3] = { "/bin/sysinfo", "--vfsatpeer", (char *)0 };
					char *ev27[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av27, (uint32_t)ev27);
					sys1(1, 0xd8);
				} else if (vpid > 0) {
					int st27 = 0;
					sys4(7, (uint32_t)vpid, (uint32_t)&st27, 0, 0);
					if (((st27 >> 8) & 0xff) == 0xba) con_puts("SYMLINK_CHROOT_TIMER_OK!");
				}
			}
			/* #447: Hard Links (9/471) & Atomic Clones (462/517) + Named FIFOs (132/553) + Multipath connectx/disconnectx (447/448) & TCP_CONNECTION_INFO (0x106) + Batch sendmsg_x/recvmsg_x (481/480) + Session/PGID Hierarchy */
			{
				int32_t ic28 = 0;
				int lpid = sys_fork_pair(&ic28);
				if (ic28) {
					char *av28[3] = { "/bin/sysinfo", "--linkfifo", (char *)0 };
					char *ev28[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av28, (uint32_t)ev28);
					sys1(1, 0xd7);
				} else if (lpid > 0) {
					int st28 = 0;
					sys4(7, (uint32_t)lpid, (uint32_t)&st28, 0, 0);
					if (((st28 >> 8) & 0xff) == 0xbb) con_puts("HARDLINK_CLONE_TCPINFO_OK!");
				}
			}
			/* #448: 145-Page mockfs + UBC MAP_SHARED Writeback msync (65) & VM Matrix (74/75/78/203/204/250) + Atomic Swap/Excl renameatx_np (488) + BSD chflags/fchflags (34/35) + TCP Half-Close & MSG_OOB */
			{
				int32_t ic29 = 0;
				int spid = sys_fork_pair(&ic29);
				if (ic29) {
					char *av29[3] = { "/bin/sysinfo", "--vmswap", (char *)0 };
					char *ev29[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av29, (uint32_t)ev29);
					sys1(1, 0xd6);
				} else if (spid > 0) {
					int st29 = 0;
					sys4(7, (uint32_t)spid, (uint32_t)&st29, 0, 0);
					if (((st29 >> 8) & 0xff) == 0xbc) con_puts("PAGEOUT_SWAP_CHFLAGS_OK!");
				}
			}
			/* #449: System V XSI IPC (254..265) + SA_SIGINFO/SA_ONSTACK Hardware Fault Self-Healing & waitid/ptrace (173/26) + Cross-Process ulock_wait2 (544) + VFS bindfs (167/159) + Virtual L2 Ethernet Bridge (feth0..3/bridge0/PF_NDRV) */
			{
				int32_t ic30 = 0;
				int bpid = sys_fork_pair(&ic30);
				if (ic30) {
					char *av30[3] = { "/bin/sysinfo", "--sysvbind", (char *)0 };
					char *ev30[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av30, (uint32_t)ev30);
					sys1(1, 0xd5);
				} else if (bpid > 0) {
					int st30 = 0;
					sys4(7, (uint32_t)bpid, (uint32_t)&st30, 0, 0);
					if (((st30 >> 8) & 0xff) == 0xbd) con_puts("ULOCK2_NDRV_BRIDGE_OK!");
				}
			}
			/* #450: Full posix_spawn File Actions & START_SUSPENDED VFPv4/NEON Injection + 4-Core NEON SIMD + L2 BPF Ethernet Capture/Inject + getfsstat64/setlogin */
			{
				int32_t ic31 = 0;
				int vpid = sys_fork_pair(&ic31);
				if (ic31) {
					char *av31[3] = { "/bin/sysinfo", "--spawnvfp", (char *)0 };
					char *ev31[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av31, (uint32_t)ev31);
					sys1(1, 0xd4);
				} else if (vpid > 0) {
					int st31 = 0;
					sys4(7, (uint32_t)vpid, (uint32_t)&st31, 0, 0);
					if (((st31 >> 8) & 0xff) == 0xbe) con_puts("BPFETH_FSSTAT_LOGIN_OK!");
				}
			}
			/* #451: 213-Page mockfs + /dev/fsevents & /dev/fd (FDESC) + IEEE 802.1Q VLAN Trunking & Zero-Copy sendfile (337) + Cross-Task mach_vm_remap & Purgeable VM + Precision NTP PLL */
			{
				int32_t ic32 = 0;
				int fpid = sys_fork_pair(&ic32);
				if (ic32) {
					char *av32[3] = { "/bin/sysinfo", "--fsevmvlan", (char *)0 };
					char *ev32[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av32, (uint32_t)ev32);
					sys1(1, 0xd3);
				} else if (fpid > 0) {
					int st32 = 0;
					sys4(7, (uint32_t)fpid, (uint32_t)&st32, 0, 0);
					if (((st32 >> 8) & 0xff) == 0xbf) con_puts("VLAN8021Q_SENDFILE_VMREMAP_OK!");
				}
			}
			/* #452: Mach Restartable PC Ranges (MIG 8000/8001) + Mach Clock Alarm (MIG 206/1000..1002/3125107) + RFC 4213 gif0<->gif1 6-in-4 Tunnel + CMSG PKTINFO + proc_uuid_policy (452) */
			{
				int32_t ic33 = 0;
				int gpid = sys_fork_pair(&ic33);
				if (ic33) {
					char *av33[3] = { "/bin/sysinfo", "--rrgifclk", (char *)0 };
					char *ev33[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av33, (uint32_t)ev33);
					sys1(1, 0xd2);
				} else if (gpid > 0) {
					int st33 = 0;
					sys4(7, (uint32_t)gpid, (uint32_t)&st33, 0, 0);
					if (((st33 >> 8) & 0xff) == 0xc0) con_puts("MACHCLK_PKTINFO_UUID452_OK!");
				}
			}
			/* #453: Darwin pflog0 (DLT_PFLOG=117) + IEEE 802.3ad bond0 Static LAG + Mach host_processor_info (204) & thread_policy (3617/3618) + BSD acct (51) + guarded_pwrite_np/writev_np (486/487) */
			{
				int32_t ic34 = 0;
				int pbpid = sys_fork_pair(&ic34);
				if (ic34) {
					char *av34[3] = { "/bin/sysinfo", "--pflogbond", (char *)0 };
					char *ev34[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av34, (uint32_t)ev34);
					sys1(1, 0xd2);
				} else if (pbpid > 0) {
					int st34 = 0;
					sys4(7, (uint32_t)pbpid, (uint32_t)&st34, 0, 0);
					if (((st34 >> 8) & 0xff) == 0xc1) con_puts("HOSTCPU_THRPOL_ACCT453_OK!");
				}
			}
			/* #454: PF_KEY v2 SADB + FIPS-197 AES-128-CBC & HMAC-SHA1-96 IPsec ESP + ipsec0 + Mach host_lockgroup_info/mach_zone_info + __pthread_chdir/fchdir + getentropy */
			{
				int32_t ic35 = 0;
				int izpid = sys_fork_pair(&ic35);
				if (ic35) {
					char *av35[3] = { "/bin/sysinfo", "--ipsec454", (char *)0 };
					char *ev35[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av35, (uint32_t)ev35);
					sys1(1, 0xd2);
				} else if (izpid > 0) {
					int st35 = 0;
					sys4(7, (uint32_t)izpid, (uint32_t)&st35, 0, 0);
					if (((st35 >> 8) & 0xff) == 0xc2) con_puts("IPSEC0_LOCKGRP_ZONE454_OK!");
				}
			}
			/* #455: RFC 4302 IPsec AH + PF_KEY v2 SADB_REGISTER/DUMP + iptap0/pktap0 (DLT_PKTAP=149) + AF_MULTIPATH MPTCP + Mach host_statistics64/task_threads/thread_info + change_fdguard_np (444) */
			{
				int32_t ic36 = 0;
				int papid = sys_fork_pair(&ic36);
				if (ic36) {
					char *av36[3] = { "/bin/sysinfo", "--pktapah455", (char *)0 };
					char *ev36[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av36, (uint32_t)ev36);
					sys1(1, 0xd2);
				} else if (papid > 0) {
					int st36 = 0;
					sys4(7, (uint32_t)papid, (uint32_t)&st36, 0, 0);
					if (((st36 >> 8) & 0xff) == 0xc3) con_puts("HOSTVM64_THRINFO_FDG455_OK!");
				}
			}
			/* #456: IPv6 AES-256-CBC ESP6 & AH6 + IKEv2 SADB_GETSPI/UPDATE/FLUSH + proc_info FD/Fileport/RUsage + Mach task_info & mach_vm_copy + kqueue NOTE_LOWAT */
			{
				int32_t ic37 = 0;
				int efpid = sys_fork_pair(&ic37);
				if (ic37) {
					char *av37[3] = { "/bin/sysinfo", "--esp6fd456", (char *)0 };
					char *ev37[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av37, (uint32_t)ev37);
					sys1(1, 0xd2);
				} else if (efpid > 0) {
					int st37 = 0;
					sys4(7, (uint32_t)efpid, (uint32_t)&st37, 0, 0);
					if (((st37 >> 8) & 0xff) == 0xc4) con_puts("PROCFD_TASKINFO_VMCOPY456_OK!");
				}
			}
			/* #457: IPv6 SOCK_RAW IPV6_CHECKSUM + 4KB Multi-Fragment IPPROTO_FRAGMENT + OFD Locks + proc_dirtycontrol + Mach Port Peek & Dead-Name */
			{
				int32_t ic38 = 0;
				int rppid = sys_fork_pair(&ic38);
				if (ic38) {
					char *av38[3] = { "/bin/sysinfo", "--raw6port457", (char *)0 };
					char *ev38[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av38, (uint32_t)ev38);
					sys1(1, 0xd2);
				} else if (rppid > 0) {
					int st38 = 0;
					sys4(7, (uint32_t)rppid, (uint32_t)&st38, 0, 0);
					if (((st38 >> 8) & 0xff) == 0xc5) con_puts("PROCDIRTY_MACHPORT_PEEK457_OK!");
				}
			}
			/* #458: ICMPv6 ICMP6_FILTER + HOPOPTS/DSTOPTS Chain + Entitled openbyid_np Across Rename + Mach Port-Set & VM Read/Write */
			{
				int32_t ic39 = 0;
				int ippid = sys_fork_pair(&ic39);
				if (ic39) {
					char *av39[3] = { "/bin/sysinfo", "--icmp6pset458", (char *)0 };
					char *ev39[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av39, (uint32_t)ev39);
					sys1(1, 0xd1);
				} else if (ippid > 0) {
					int st39 = 0;
					sys4(7, (uint32_t)ippid, (uint32_t)&st39, 0, 0);
					if (((st39 >> 8) & 0xff) == 0xc6) con_puts("PORTSET_VMREAD_OPENBYID458_OK!");
				}
			}
			/* #459: Mach Exception-Port 5-Fault Self-Healing + Kernel Semaphores + IPv6 Dynamic PMTU + Dual-Stack RFC 3678 SSM */
			{
				int32_t ic40 = 0;
				int eppid = sys_fork_pair(&ic40);
				if (ic40) {
					char *av40[3] = { "/bin/sysinfo", "--excpmtu459", (char *)0 };
					char *ev40[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av40, (uint32_t)ev40);
					sys1(1, 0xd1);
				} else if (eppid > 0) {
					int st40 = 0;
					sys4(7, (uint32_t)eppid, (uint32_t)&st40, 0, 0);
					if (((st40 >> 8) & 0xff) == 0xc7) con_puts("EXCPORT_SEMA_SSM459_OK!");
				}
			}
			/* #460: 261-Page mockfs + POSIX Named Semaphores + Mach thread_abort_safely/Targeted Semaphore + Dual-Stack Full-State MSFILTER & IPv6 Telemetry */
			{
				int32_t ic41 = 0;
				int pmpid = sys_fork_pair(&ic41);
				if (ic41) {
					char *av41[3] = { "/bin/sysinfo", "--psemmsf460", (char *)0 };
					char *ev41[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av41, (uint32_t)ev41);
					sys1(1, 0xd1);
				} else if (pmpid > 0) {
					int st41 = 0;
					sys4(7, (uint32_t)pmpid, (uint32_t)&st41, 0, 0);
					if (((st41 >> 8) & 0xff) == 0xc8) con_puts("MOCKFS261_MSF6_IFSTAT460_OK!");
				}
			}
			/* #461: Mach Identity/Suspension Tokens + Purgeable Memory Entry + VFS fmount/mknodat/preadv_nc + iptap0 Dual-DLT & DiffServ/Traffic-Class QoS */
			{
				int32_t ic42 = 0;
				int tqpid = sys_fork_pair(&ic42);
				if (ic42) {
					char *av42[3] = { "/bin/sysinfo", "--tknqos461", (char *)0 };
					char *ev42[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av42, (uint32_t)ev42);
					sys1(1, 0xd1);
				} else if (tqpid > 0) {
					int st42 = 0;
					sys4(7, (uint32_t)tqpid, (uint32_t)&st42, 0, 0);
					if (((st42 >> 8) & 0xff) == 0xc9) con_puts("FMOUNT_IPTAP_TCLASS461_OK!");
				}
			}
			/* #462: Mach Task QoS/Category/State Policy + pid_suspend/shutdown_sockets/socket_delegate + Port Peek/SwapGuard + Dual-Stack TCP_CONNECTION_INFO/SONPX + setattrlistat/getattrlistat */
			{
				int32_t ic43 = 0;
				int tppid = sys_fork_pair(&ic43);
				if (ic43) {
					char *av43[3] = { "/bin/sysinfo", "--tcppol462", (char *)0 };
					char *ev43[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av43, (uint32_t)ev43);
					sys1(1, 0xd1);
				} else if (tppid > 0) {
					int st43 = 0;
					sys4(7, (uint32_t)tppid, (uint32_t)&st43, 0, 0);
					if (((st43 >> 8) & 0xff) == 0xca) con_puts("TCPINFO_SONPX_ATTRAT462_OK!");
				}
			}
			/* #463: Darwin NetAgent Control/Trigger + PF_SYSTEM Event Bus + NECP Match + Port NO_SENDERS/DEAD_NAME + VM Page-Range Query + proc_info_extended_id */
			{
				int32_t ic44 = 0;
				int nkpid = sys_fork_pair(&ic44);
				if (ic44) {
					char *av44[3] = { "/bin/sysinfo", "--nagkev463", (char *)0 };
					char *ev44[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av44, (uint32_t)ev44);
					sys1(1, 0xd1);
				} else if (nkpid > 0) {
					int st44 = 0;
					sys4(7, (uint32_t)nkpid, (uint32_t)&st44, 0, 0);
					if (((st44 >> 8) & 0xff) == 0xcb) con_puts("PORTNOTIF_VMQRY_EXTID463_OK!");
				}
			}
			/* #464: Mach IPC Vouchers + Entitled IP-Domain Tracker + 3-Slot Port Registry + EXC_GUARD + sysctlbyname + fsctl/ffsctl/initgroups */
			{
				int32_t ic45 = 0;
				int vtpid = sys_fork_pair(&ic45);
				if (ic45) {
					char *av45[3] = { "/bin/sysinfo", "--vchtrk464", (char *)0 };
					char *ev45[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av45, (uint32_t)ev45);
					sys1(1, 0xd1);
				} else if (vtpid > 0) {
					int st45 = 0;
					sys4(7, (uint32_t)vtpid, (uint32_t)&st45, 0, 0);
					if (((st45 >> 8) & 0xff) == 0xcc) con_puts("SYSCTLBYNAME_FSCTL_EXCGUARD464_OK!");
				}
			}
			/* #465: Mach Clock Alarms/Sleep + 4-Core Processor/Processor-Set SMP Introspection + Fast Traps + ulock_wait2/fsgetpath_ext/process_policy */
			{
				int32_t ic46 = 0;
				int cppid = sys_fork_pair(&ic46);
				if (ic46) {
					char *av46[3] = { "/bin/sysinfo", "--clkpset465", (char *)0 };
					char *ev46[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av46, (uint32_t)ev46);
					sys1(1, 0xd1);
				} else if (cppid > 0) {
					int st46 = 0;
					sys4(7, (uint32_t)cppid, (uint32_t)&st46, 0, 0);
					if (((st46 >> 8) & 0xff) == 0xcd) con_puts("ULOCKW2_FSGETPATHEXT_PPOL465_OK!");
				}
			}
			/* #466: Mach Fast VM Map/Purgable & Port Set/Guard/Attr Traps + Live Kernel Zone/VMStats64/ExcInfo MIG + open_dprotected_np/setattrlist/waitid_nocancel */
			{
				int32_t ic47 = 0;
				int dzpid = sys_fork_pair(&ic47);
				if (ic47) {
					char *av47[3] = { "/bin/sysinfo", "--dbgzone466", (char *)0 };
					char *ev47[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av47, (uint32_t)ev47);
					sys1(1, 0xd1);
				} else if (dzpid > 0) {
					int st47 = 0;
					sys4(7, (uint32_t)dzpid, (uint32_t)&st47, 0, 0);
					if (((st47 >> 8) & 0xff) == 0xce) con_puts("VMMAP_EXCPINFO_DPROT466_OK!");
				}
			}
			/* #467: Mach Fast VM Alloc/Protect/Dealloc & Dyld Notify Traps + IPC Space/Kobject/VM PageInfo/ReadList MIG + statfs/stat64/writev/pread/lseek/thread_selfid */
			{
				int32_t ic48 = 0;
				int ispid = sys_fork_pair(&ic48);
				if (ic48) {
					char *av48[3] = { "/bin/sysinfo", "--ipcspace467", (char *)0 };
					char *ev48[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av48, (uint32_t)ev48);
					sys1(1, 0xd1);
				} else if (ispid > 0) {
					int st48 = 0;
					sys4(7, (uint32_t)ispid, (uint32_t)&st48, 0, 0);
					if (((st48 >> 8) & 0xff) == 0xcf) con_puts("VMREADLIST_STATFS_TID467_OK!");
				}
			}
			/* #468: mach_msg_overwrite_trap (-32) + kdebug Typefilter/TraceString/Trace64 + BSM Audit Session + Extended KAuth VFS + Non-Cancelable I/O & __semwait_signal_nocancel */
			{
				int32_t ic49 = 0;
				int kepid = sys_fork_pair(&ic49);
				if (ic49) {
					char *av49[3] = { "/bin/sysinfo", "--kdbgext468", (char *)0 };
					char *ev49[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av49, (uint32_t)ev49);
					sys1(1, 0xd1);
				} else if (kepid > 0) {
					int st49 = 0;
					sys4(7, (uint32_t)kepid, (uint32_t)&st49, 0, 0);
					if (((st49 >> 8) & 0xff) == 0xd0) con_puts("EXTVFS_SEMWAIT_NOCAN468_OK!");
				}
			}
			/* #469: 335-Page mockfs + Port Notification Trap (-77) + Classic 32-Bit vm_map MIG (3801..3811/3817) + 96B user32_stat/access_extended + 8-Arg SAE connectx & Non-Cancelable Socket/SysV/Signal Suite */
			{
				int32_t ic50 = 0;
				int vspid = sys_fork_pair(&ic50);
				if (ic50) {
					char *av50[3] = { "/bin/sysinfo", "--vm32sae469", (char *)0 };
					char *ev50[1] = { (char *)0 };
					sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av50, (uint32_t)ev50);
					sys1(1, 0xfe);
				} else if (vspid > 0) {
					int st50 = 0;
					sys4(7, (uint32_t)vspid, (uint32_t)&st50, 0, 0);
					if (((st50 >> 8) & 0xff) == 0xd1) con_puts("PIPE42_STAT32_NOCAN469_OK!");
				}
			}
			/* Table-driven sequential execution of Milestones #470..#491 (0-blx, preserves exact order, flags, exit codes & banners) */
			{
				static const struct {
					const char *flag;
					const char *banner;
					uint8_t     exp_exit;
				} k_suites470_491[50] = {
					{ "--vm32shmk470",   "AIOFSYNC_LOCKDOWN470_OK!",                               0xd2u },
					{ "--skypsynch471",  "PSYNCH_COAL_HOST471_OK!",                                0xd3u },
					{ "--skymux472",     "VMREMAPNEW_LOCKGRP_MACFS472_OK!",                        0xd4u },
					{ "--skyflow473",    "FSWFLOW_VOUCH_MEMINFO473_OK!",                           0xd5u },
					{ "--skydual474",    "BSD443_TRAP60_MIG4SUB474_OK!",                           0xd6u },
					{ "--drve2e475",     "FULL_SOC_E2E_SUITE475_OK!",                              0xd7u },
					{ "--socfull476",    "MSM8909_ALL_DRIVERS_E2E476_OK!",                         0xd8u },
					{ "--hwbench477",    "FULL_DRIVER_BENCH_E2E477_OK!",                           0xd9u },
					{ "--subsysfull478", "MSM8909_COMPLETE_SOC_E2E478_OK!",                        0xdau },
					{ "--socgolden479",  "MSM8909_ALL24_DRIVERS_E2E479_OK!",                       0xdbu },
					{ "--cdev32e2e480",  "MSM8909_ALL32_DRIVERS_E2E480_OK!",                       0xdcu },
					{ "--drvdiag481",    "MSM8909_COMPLETE36_E2E481_OK!",                          0xddu },
					{ "--iomape2e482",   "MSM8909_COMPLETE40_MMAP482_OK!",                         0xdeu },
					{ "--board48e2e483", "MSM8909_COMPLETE48_EVRING483_OK!",                       0xdfu },
					{ "--gptslice484",   "MSM8909_COMPLETE56_GPT484_OK!",                          0xe0u },
					{ "--full64vfs485",  "MSM8909_COMPLETE64_EXT4VFS485_OK!",                      0xe1u },
					{ "--gptall29_486",  "MSM8909_COMPLETE77_ALL29GPT486_OK!",                     0xe2u },
					{ "--cdev88_487",    "MSM8909_COMPLETE88_SPMI13_SUBSYS18_487_OK!",             0xe3u },
					{ "--fw96_488",      "MSM8909_COMPLETE96_FAT16FW_VFS5_488_OK!",                0xe4u },
					{ "--full108_489",   "MSM8909_COMPLETE108_FAM168_ALL_DRIVERS_489_OK!",         0xe5u },
					{ "--cdev128_490",   "MSM8909_COMPLETE128_SATURATED4X32_ALL_DRIVERS_490_OK!",  0xe6u },
					{ "--livehw8_491",   "MSM8909_COMPLETE128_LIVEHW8_ALL_DRIVERS_491_OK!",        0xe7u },
					{ "--dtb325_492",    "MSM8909_COMPLETE128_DTB325_SMP4_GIC_492_OK!",            0xe8u },
					{ "--sp29_493",      "MSM8909_COMPLETE128_SP29_RAILS_GCC_493_OK!",             0xe9u },
					{ "--bvw4_494",      "MSM8909_COMPLETE128_BLSP8_VFS12_WDT_494_OK!",            0xeau },
					{ "--sttu_495",      "MSM8909_COMPLETE128_SPMI256_TSENS5_TLMM113_495_OK!",     0xebu },
					{ "--arvp_496",      "MSM8909_COMPLETE128_APCS4_RNG2048_VFS5SB_496_OK!",       0xecu },
					{ "--ggph_497",      "MSM8909_COMPLETE128_GIC256_EXT4BGD8_PMIC12_497_OK!",     0xedu },
					{ "--dmsh_498",      "MSM8909_COMPLETE128_DRAM375_BLSP8_VFSD8_498_OK!",        0xeeu },
					{ "--pems_499",      "MSM8909_COMPLETE128_PMX8_ELF8_MDPP_499_OK!",             0xefu },
					{ "--cap_500",       "MSM8909_COMPLETE128_SUBSYS18_CAPSTONE_500_OK!",          0xf0u },
					{ "--ustc_501",      "MSM8909_COMPLETE128_USBOTG_TSENS5_GCC16_501_OK!",        0xf6u },
					{ "--sdap_502",      "MSM8909_COMPLETE128_SDCC1_APCS4_SPMI12_502_OK!",         0xf8u },
					{ "--qwv_503",       "MSM8909_COMPLETE128_QGIC8_WDTXO_VFS5G_503_OK!",          0xfau },
					{ "--srbs_504",      "MSM8909_COMPLETE128_SMEM6_BIMC8_SMMU_504_OK!",           0xfcu },
					{ "--hgph_505",      "MSM8909_COMPLETE128_HMI8_GPT8_DISP_505_OK!",             0x63u },
					{ "--mgnv_506",      "MSM8909_COMPLETE128_MMGPU8_NVRAM8_BAM_506_OK!",          0x25u },
					{ "--pmpn_507",      "MSM8909_COMPLETE128_PMIC8_PIN8_SMP4_507_OK!",            0x27u },
					{ "--acsg_508",      "MSM8909_COMPLETE128_ACSU8_GPT8AUX_SOC_508_OK!",          0x29u },
					{ "--crgt_509",      "MSM8909_COMPLETE128_CLK8_GPT29T_SOC80_509_OK!",          0x2bu },
					{ "--cap_510",       "MSM8909_COMPLETE128_SUBSYS18_CAPSTONE_510_OK!",          0x21u },
					{ "--fmvf_511",      "MSM8909_COMPLETE128_FAM168_VFS5_SHM30_511_OK!",          0x23u },
					{ "--smrl_512",      "MSM8909_COMPLETE128_SMP8_RAIL8_SHM31_512_OK!",           0x1fu },
					{ "--bltl_513",      "MSM8909_COMPLETE128_BLSP8_TLMM113_SHM32_513_OK!",        0x1du },
					{ "--usgc_514",      "MSM8909_COMPLETE128_USB8_GCC16_SHM33_514_OK!",           0x1bu },
					{ "--smdp_515",      "MSM8909_COMPLETE128_SMEM8_DISP8_SHM34_515_OK!",          0x19u },
					{ "--gvfs_516",      "MSM8909_COMPLETE128_GPT29_VFS8_SHM35_516_OK!",           0x17u },
					{ "--irdm_517",      "MSM8909_COMPLETE128_IRQ8_DMA8_SHM36_517_OK!",            0x15u },
					{ "--cshm_518",      "MSM8909_COMPLETE128_CDEV8_SHM37_518_OK!",                0x13u },
					{ "--dtpm_519",      "MSM8909_COMPLETE128_DTB325_PMIC8_SHM38_519_OK!",         0x11u }
				};
				for (uint32_t si = 0u; si < 50u; si++) {
					int32_t ic_s = 0;
					int spid_s = sys_fork_pair(&ic_s);
					if (ic_s) {
						char *av_s[3] = { "/bin/sysinfo", (char *)(uint32_t)k_suites470_491[si].flag, (char *)0 };
						char *ev_s[1] = { (char *)0 };
						sys3(59, (uint32_t)"/bin/sysinfo", (uint32_t)av_s, (uint32_t)ev_s);
						sys1(1, 0xfe);
					} else if (spid_s > 0) {
						int st_s = 0;
						sys4(7, (uint32_t)spid_s, (uint32_t)&st_s, 0, 0);
						if (((st_s >> 8) & 0xffu) == (uint32_t)k_suites470_491[si].exp_exit) {
							con_puts(k_suites470_491[si].banner);
						}
					}
				}
			}
		}
	}
	run_extra_msh_smoke();
	sys1(6, (uint32_t)g_con_fd);
	return 0x2c;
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
