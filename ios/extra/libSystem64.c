/*
 * Genuine 64-bit ARM64 iOS 18.0 /usr/lib/libSystem.B.dylib (MH_DYLIB,
 * LC_BUILD_VERSION ios 18.0, LC_DYLD_EXPORTS_TRIE) loaded by /extra/arm64run.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;

static volatile uint32_t g_dylib_ctor_ran = 0u;
static uint8_t *g_heap_cur = (uint8_t *)0;
static uint8_t *g_heap_end = (uint8_t *)0;

static inline long sc6(long num, long a0, long a1, long a2, long a3, long a4, long a5, int *out_err) {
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

__attribute__((constructor)) static void libsys64_init(void) {
	g_dylib_ctor_ran = 0x1818u;
}

uint32_t ios18_lib_version(void) {
	return (g_dylib_ctor_ran == 0x1818u) ? 0x00120000u : 0u; /* 18.0.0 */
}

size_t ios18_strlen(const char *s) {
	size_t n = 0; while (s[n]) n++; return n;
}
int ios18_strcmp(const char *a, const char *b) {
	while (*a && *a == *b) { a++; b++; }
	return (int)(uint8_t)*a - (int)(uint8_t)*b;
}
void *ios18_memset(void *dst, int c, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	for (size_t i = 0; i < n; i++) d[i] = (uint8_t)c;
	return dst;
}
void *ios18_memcpy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0; i < n; i++) d[i] = s[i];
	return dst;
}
uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len) {
	uint32_t h = 2166136261u;
	for (uint32_t i = 0u; i < len; i++) { h ^= (uint32_t)buf[i]; h *= 16777619u; }
	return h ? h : 1u;
}

int sys_open(const char *path, int flags, int mode) {
	int err = 0; return (int)sc6(5, (long)path, flags, mode, 0, 0, 0, &err);
}
long sys_read(int fd, void *buf, size_t len) {
	int err = 0; return sc6(3, fd, (long)buf, (long)len, 0, 0, 0, &err);
}
long sys_write(int fd, const void *buf, size_t len) {
	int err = 0; return sc6(4, fd, (long)buf, (long)len, 0, 0, 0, &err);
}
int sys_close(int fd) {
	int err = 0; return (int)sc6(6, fd, 0, 0, 0, 0, 0, &err);
}
void sys_exit(int code) {
	int err = 0; (void)sc6(1, code, 0, 0, 0, 0, 0, &err); for (;;) {}
}
int sys_getpid(void) {
	int err = 0; return (int)sc6(20, 0, 0, 0, 0, 0, 0, &err);
}
int sys_ioctl(int fd, unsigned long req, void *arg) {
	int err = 0; return (int)sc6(54, fd, (long)req, (long)arg, 0, 0, 0, &err);
}
int sys_fstat(int fd, void *st144) {
	int err = 0; return (int)sc6(339, fd, (long)st144, 0, 0, 0, 0, &err);
}
void *sys_mmap(void *addr, size_t len, int prot, int flags, int fd, long off) {
	int err = 0;
	long r = sc6(197, (long)addr, (long)len, prot, flags, fd, off, &err);
	return (err != 0 || r == -1) ? (void *)0 : (void *)r;
}
int sys_getentropy(void *buf, size_t len) {
	int err = 0; return (int)sc6(500, (long)buf, (long)len, 0, 0, 0, 0, &err);
}
long sys_memorystatus_control(uint32_t cmd, int32_t pid, uint32_t flags, void *buf, size_t sz) {
	int err = 0;
	long r = sc6(440, cmd, pid, flags, (long)buf, (long)sz, 0, &err);
	return err ? -err : r;
}
int sys_coalition_policy_get(uint64_t cid, uint32_t flavor, int *out_err) {
	return (int)sc6(557, (long)cid, flavor, 0, 0, 0, 0, out_err);
}
int sys_sysctlbyname(const char *name, void *oldp, size_t *oldlenp) {
	int nm[2] = { 0, 3 };
	int mib[8];
	size_t mlen = sizeof(mib);
	int err = 0;
	if (sc6(202, (long)nm, 2, (long)mib, (long)&mlen, (long)name, (long)ios18_strlen(name), &err) != 0 || err != 0) {
		return -1;
	}
	if (sc6(202, (long)mib, (long)(mlen / 4u), (long)oldp, (long)oldlenp, 0, 0, &err) != 0 || err != 0) {
		return -1;
	}
	return 0;
}

void *ios18_malloc(size_t n) {
	size_t an = (n + 15ul) & ~15ul;
	if (!g_heap_cur || (size_t)(g_heap_end - g_heap_cur) < an) {
		size_t chunk = (an > 65536ul) ? ((an + 4095ul) & ~4095ul) : 65536ul;
		uint8_t *p = (uint8_t *)sys_mmap((void *)0, chunk, 3, 0x1002, -1, 0);
		if (!p) return (void *)0;
		g_heap_cur = p;
		g_heap_end = p + chunk;
	}
	void *res = g_heap_cur;
	g_heap_cur += an;
	return res;
}
void ios18_free(void *p) { (void)p; }
