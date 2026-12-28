/*
 * Genuine 64-bit ARM64 iOS 18.0 executable (compiled with clang -target arm64-apple-ios18.0
 * and stamped with LC_BUILD_VERSION platform=IOS minos=18.0 sdk=18.0).
 * Runs on 32-bit ARMv7k MSM8909 via XNU exec_arm64_compat_imgact -> /extra/arm64run.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;

static inline long a64_sys6(long num, long a0, long a1, long a2, long a3, long a4, long a5, int *out_err) {
	register long x0 __asm__("x0") = a0;
	register long x1 __asm__("x1") = a1;
	register long x2 __asm__("x2") = a2;
	register long x3 __asm__("x3") = a3;
	register long x4 __asm__("x4") = a4;
	register long x5 __asm__("x5") = a5;
	register long x16 __asm__("x16") = num;
	unsigned long cf = 0ul;
	__asm__ volatile(
		"svc #0x80\n\t"
		"cset %1, cs\n\t"
		: "+r"(x0), "=r"(cf)
		: "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5), "r"(x16)
		: "memory", "cc");
	if (out_err) *out_err = cf ? (int)x0 : 0;
	return cf ? -1 : x0;
}

static size_t g_strlen(const char *s) {
	size_t n = 0;
	while (s[n]) n++;
	return n;
}

static void g_puts(int fd, const char *s) {
	int err = 0;
	(void)a64_sys6(4, fd, (long)s, (long)g_strlen(s), 0, 0, 0, &err);
}

static uint64_t g_fnv1a_64(const char *s) {
	uint64_t h = 14695981039346656037ull;
	while (*s) {
		h ^= (uint64_t)(uint8_t)(*s++);
		h *= 1099511628211ull;
	}
	return h;
}

static int g_sysctl_str(const char *name, char *out, uint64_t cap) {
	int nm[2] = { 0, 3 };
	int mib[8];
	uint64_t mlen = sizeof(mib);
	int err = 0;
	if (a64_sys6(202, (long)nm, 2, (long)mib, (long)&mlen, (long)name, (long)g_strlen(name), &err) != 0 || err != 0) {
		return -1;
	}
	uint64_t blen = cap - 1ull;
	if (a64_sys6(202, (long)mib, (long)(mlen / 4ull), (long)out, (long)&blen, 0, 0, &err) != 0 || err != 0) {
		return -1;
	}
	if (blen >= cap) blen = cap - 1ull;
	out[blen] = '\0';
	return 0;
}

struct g_memstat_v2 {
	int32_t  pid;
	int32_t  priority;
	uint64_t user_data;
	int32_t  limit;
	uint32_t state;
	uint64_t priority_start_mtime;
	uint8_t  reserved[96];
};

struct g_zprint_meminfo {
	uint64_t flags, site, size, free, largest, collectable_bytes, mapped, peak;
	unsigned short tag, zone, _resvA[2];
	uint64_t _resv[3];
	char     name[80];
};

__attribute__((used)) int g_main(void) {
	int err = 0;
	int cfd = (int)a64_sys6(5, (long)"/dev/console", 2 /* O_RDWR */, 0, 0, 0, 0, &err);
	if (cfd < 0 || err != 0) return 0x41;

	/* 1. Exercise real 64-bit ARMv8 arithmetic + CNTVCT_EL0 */
	uint64_t h = g_fnv1a_64("iOS18-Darwin24-ARM64");
	uint64_t t0 = 0, t1 = 0;
	__asm__ volatile("mrs %0, cntvct_el0" : "=r"(t0));
	for (volatile int i = 0; i < 16; i++) h = (h >> 3) ^ (h * 0x100000001b3ull) ^ (uint64_t)i;
	__asm__ volatile("mrs %0, cntvct_el0" : "=r"(t1));
	if (h == 0ull || t1 < t0) { a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err); return 0x42; }

	/* 2. Verify kern.osproductversion == "18.0" */
	char ver[32];
	if (g_sysctl_str("kern.osproductversion", ver, sizeof(ver)) != 0 ||
	    ver[0] != '1' || ver[1] != '8' || ver[2] != '.' || ver[3] != '0') {
		a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err);
		return 0x43;
	}
	g_puts(cfd, "IOS18_PRODUCTVER_OK!");

	/* 3. Verify Darwin 24 cmd 35 (nonzero mtime), cmd 37 (kill counts), and cmd 34 (live zprint meminfo) */
	struct g_memstat_v2 v2;
	int mypid = (int)a64_sys6(20, 0, 0, 0, 0, 0, 0, &err);
	long got35 = a64_sys6(440, 35, mypid, 0, (long)&v2, sizeof(v2), 0, &err);
	if (err != 0 || got35 != 128 || v2.pid != mypid || v2.priority_start_mtime == 0ull) {
		a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err);
		return 0x44;
	}

	uint32_t kc[18];
	long r37 = a64_sys6(440, 37, 100, 0, (long)kc, sizeof(kc), 0, &err);
	if (err != 0 || r37 != 0) {
		a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err);
		return 0x45;
	}

	struct g_zprint_meminfo zmi;
	long r34 = a64_sys6(440, 34, 0, 0, (long)&zmi, sizeof(zmi), 0, &err);
	if (err != 0 || sizeof(zmi) != 176u || r34 != (long)sizeof(zmi) ||
	    zmi.size == 0ull || zmi.zone < 10u || zmi.name[0] == '\0') {
		a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err);
		return 0x46;
	}

	/* 4. Verify Darwin 24 coalition_policy_get (557) rejects unknown cid with ESRCH (3) */
	int c557_err = 0;
	long r557 = a64_sys6(557, 0xdeadbeef00001234ll, 1, 0, 0, 0, 0, &c557_err);
	if (r557 != -1 || c557_err != 3 /* ESRCH */) {
		a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err);
		return 0x47;
	}

	/* 5. Verify guest mmap via Darwin 64-bit SYS_mmap (197) */
	uint8_t *pg = (uint8_t *)a64_sys6(197, 0, 4096, 3, 0x1002, -1, 0, &err);
	if (err != 0 || !pg) { a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err); return 0x48; }
	pg[0] = 'O'; pg[1] = 'K';
	if (pg[0] != 'O' || pg[1] != 'K') { a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err); return 0x48; }

	g_puts(cfd, "ARM64_IOS18_EXEC_OK!");
	g_puts(cfd, "ARM64_IOS18_SYSCALLS_OK!");
	a64_sys6(6, cfd, 0, 0, 0, 0, 0, &err);
	return 0x18; /* iOS 18 (0x18 = 24, Darwin 24) */
}

__attribute__((naked, used)) void _start(void) {
	__asm__ volatile(
		"mov x29, #0\n\t"
		"mov x30, #0\n\t"
		"bl _g_main\n\t"
		"mov x16, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
