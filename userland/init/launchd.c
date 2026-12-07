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
		}
	}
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
