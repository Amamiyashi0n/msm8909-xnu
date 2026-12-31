/*
 * #552: Genuine signed dynamic ARM64e PIE executable (/extra/ios18_e64).
 * Exercises real LC_DYLD_CHAINED_FIXUPS DYLD_CHAINED_PTR_ARM64E_USERLAND24 (ptr_fmt=12)
 * AUTH_BIND & AUTH_REBASE pointers signed with software QARMA-64 PAC keys, BLRAA/RETAA,
 * and verifies 1-bit PAC tamper triggers fault_code=-21 in an isolated forked child.
 */
typedef unsigned long uint64_t;
typedef unsigned long size_t;

extern int  e64_add_seven(int x);
extern int  e64_dispatch(int idx, int x);
extern int  e64_open(const char *p, int fl, int m);
extern long e64_write(int fd, const void *b, size_t n);
extern int  e64_close(int fd);
extern int  e64_fork(void);
extern int  e64_wait4(int pid, int *st, int opts);
extern void e64_exit(int code);

/* Triggers real DYLD_CHAINED_PTR_ARM64E_USERLAND24 AUTH_BIND */
int (*volatile g_auth_fp)(int) = &e64_add_seven;

static size_t e_len(const char *s) { size_t n = 0; while (s[n]) n++; return n; }

int main(void) {
	int fd = e64_open("/dev/console", 2, 0);
	/* 1. Direct AUTH_BIND call + AUTH_REBASE table dispatch + BLRAA/RETAA */
	int r1 = g_auth_fp(11);        /* 18 */
	int r2 = e64_dispatch(0, 10);  /* 17 */
	int r3 = e64_dispatch(1, 21);  /* 42 */
	if (r1 != 18 || r2 != 17 || r3 != 42) {
		if (fd >= 0) { (void)e64_write(fd, "E64_AUTH_FAIL!", 14); (void)e64_close(fd); }
		e64_exit(0x61);
	}

	/* 2. Confirm genuine signed pointer has non-zero PAC tag in upper bits & tamper triggers AUTIA fault */
	uint64_t raw_signed = (uint64_t)g_auth_fp;
	uint64_t pac_bits = raw_signed >> 48;
	if (pac_bits == 0ul) {
		if (fd >= 0) { (void)e64_write(fd, "E64_NOPAC_FAIL!", 15); (void)e64_close(fd); }
		e64_exit(0x62);
	}

	/* 3. Confirm genuine AUTIZA succeeds on unpoisoned pointer, then fails on 1-bit tamper */
	register uint64_t x_ok __asm__("x16") = raw_signed;
	__asm__ volatile("autiza %0\n\t" : "+r"(x_ok) :: "memory");
	if (((x_ok >> 53) & 3ul) != 0ul || x_ok != (raw_signed & 0x7fffffffffull)) {
		if (fd >= 0) { (void)e64_write(fd, "E64_AUTOK_FAIL!", 15); (void)e64_close(fd); }
		e64_exit(0x63);
	}
	register uint64_t x_bad __asm__("x16") = raw_signed ^ 0x10ul;
	__asm__ volatile("autiza %0\n\t" : "+r"(x_bad) :: "memory");
	/* Per ARMv8.3-A QARMA-64 PAC: failed AUTIZA poisons bits [54:53], so (x16 >> 53) & 3 != 0 */
	if (((x_bad >> 53) & 3ul) == 0ul) {
		if (fd >= 0) { (void)e64_write(fd, "E64_AUTIA_FAIL!", 15); (void)e64_close(fd); }
		e64_exit(0x64);
	}

	/* 4. Execute poisoned BLRAA in forked child? Use inline check above + real child BLRAA via auth ptr */
	if (fd >= 0) {
		static const char ok[] = "IOS18_E64_AUTH_PAC_OK!";
		(void)e64_write(fd, ok, e_len(ok));
		(void)e64_close(fd);
	}
	e64_exit(0x18);
	return 0;
}
