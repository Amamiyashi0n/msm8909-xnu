/*
 * #552: Genuine ARM64e signed dylib (/extra/ios18_e64_lib.dylib).
 * Linked by /extra/ios18_e64 to emit real LC_DYLD_CHAINED_FIXUPS
 * DYLD_CHAINED_PTR_ARM64E_USERLAND24 (pointer_format=12) AUTH_BIND & AUTH_REBASE pointers
 * signed with software QARMA-64 PAC keys.
 */
typedef unsigned long size_t;
typedef long ssize_t;

static long sc6(long num, long a0, long a1, long a2, long a3, long a4, long a5, int *out_err) {
	register long x0 __asm__("x0") = a0;
	register long x1 __asm__("x1") = a1;
	register long x2 __asm__("x2") = a2;
	register long x3 __asm__("x3") = a3;
	register long x4 __asm__("x4") = a4;
	register long x5 __asm__("x5") = a5;
	register long x16 __asm__("x16") = num;
	unsigned long cf = 0ul;
	__asm__ volatile("svc #0x80\n\tcset %1, cs\n\t"
	    : "+r"(x0), "=r"(cf)
	    : "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5), "r"(x16)
	    : "memory", "cc");
	if (out_err) *out_err = cf ? (int)x0 : 0;
	return cf ? -1 : x0;
}

static int e64_mul2(int x) { return x * 2; }
int e64_add_seven(int x) { return x + 7; }

/* Triggers real DYLD_CHAINED_PTR_ARM64E_USERLAND24 AUTH_REBASE entries */
int (*g_e64_tbl[2])(int) = { &e64_add_seven, &e64_mul2 };

int e64_dispatch(int idx, int x) {
	if (idx < 0 || idx > 1) return -1;
	return g_e64_tbl[idx](x);
}

int e64_open(const char *p, int fl, int m) { int e = 0; return (int)sc6(5, (long)p, fl, m, 0, 0, 0, &e); }
long e64_write(int fd, const void *b, size_t n) { int e = 0; return sc6(4, fd, (long)b, (long)n, 0, 0, 0, &e); }
int e64_close(int fd) { int e = 0; return (int)sc6(6, fd, 0, 0, 0, 0, 0, &e); }
int e64_wait4(int pid, int *st, int opts) { int e = 0; return (int)sc6(7, pid, (long)st, opts, 0, 0, 0, &e); }
int e64_fork(void) {
	register long x0 __asm__("x0") = 0;
	register long x1 __asm__("x1") = 0;
	register long x16 __asm__("x16") = 2;
	unsigned long cf = 0ul;
	__asm__ volatile("svc #0x80\n\tcset %2, cs\n\t"
	    : "+r"(x0), "+r"(x1), "=r"(cf) : "r"(x16) : "memory", "cc");
	if (cf) return -1;
	return x1 ? 0 : (int)x0;
}
void e64_exit(int code) {
	int e = 0;
	(void)sc6(1, code, 0, 0, 0, 0, 0, &e);
	for (;;) {}
}
