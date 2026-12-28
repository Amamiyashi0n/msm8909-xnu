/*
 * Genuine ARM64e iOS 18.0 executable (MH_MAGIC_64, CPU_TYPE_ARM64,
 * CPU_SUBTYPE_ARM64E = 2) exercising PACIASP/AUTIASP/RETAB & indirect calls
 * under /extra/arm64run's pointer-auth compatibility layer.
 */
typedef unsigned long size_t;

static inline long a64e_sys(long num, long a0, long a1, long a2) {
	register long x0 __asm__("x0") = a0;
	register long x1 __asm__("x1") = a1;
	register long x2 __asm__("x2") = a2;
	register long x16 __asm__("x16") = num;
	__asm__ volatile("svc #0x80" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x16) : "memory", "cc");
	return x0;
}

__attribute__((noinline)) static int add_fn(int a, int b) { return a + b; }
static int (*g_pac_fn)(int, int) = add_fn;

__attribute__((used)) int e_main(void) {
	int cfd = (int)a64e_sys(5, (long)"/dev/console", 2, 0);
	if (cfd < 0) return 0x61;
	int val = g_pac_fn(0x10, 0x0e); /* 0x1e */
	if (val != 0x1e) { (void)a64e_sys(6, cfd, 0, 0); return 0x62; }
	static const char msg[] = "IOS18_ARM64E_OK!";
	(void)a64e_sys(4, cfd, (long)msg, (long)(sizeof(msg) - 1u));
	(void)a64e_sys(6, cfd, 0, 0);
	return val;
}

__attribute__((naked, used)) void _start(void) {
	__asm__ volatile(
		"pacibsp\n\t"
		"bl _e_main\n\t"
		"mov x16, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
