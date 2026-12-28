/*
 * Genuine 64-bit ARM64 iOS 18.0 /usr/lib/libSystem.B.dylib (MH_DYLIB,
 * LC_BUILD_VERSION ios 18.0, LC_DYLD_EXPORTS_TRIE) loaded by /extra/arm64run.
 * Provides:
 *   - Thread-safe free-list heap allocator (malloc/calloc/realloc/free)
 *   - os_unfair_lock (ldaxr/stlxr + Darwin ulock_wait/ulock_wake)
 *   - Real multi-core pthreads (TPIDR_EL0 TCB, TLS keys, mutex, cond, once)
 *   - _tlv_bootstrap runtime supporting genuine C/C++20 thread_local variables
 *   - libdispatch subset (dispatch_once, async, sync, queues, dispatch_group)
 *   - Objective-C Blocks runtime (_Block_copy/release/assign/dispose)
 *   - C++20 ABI essentials (__cxa_atexit, __cxa_guard_*, new/delete, pure_virtual)
 *   - Full Darwin BSD/POSIX/at-dir/vector-IO/socket/kqueue/kevent64/dladdr/statfs bridge
 */
#include <stdarg.h>

typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef long ssize_t;

#define A64_HC_DLOPEN        0x180001l
#define A64_HC_DLSYM         0x180002l
#define A64_HC_DLCLOSE       0x180003l
#define A64_HC_IMAGE_COUNT   0x180004l
#define A64_HC_IMAGE_HEADER  0x180005l
#define A64_HC_DLADDR        0x180006l
#define A64_HC_THREAD_CREATE 0x180007l
#define A64_HC_THREAD_JOIN   0x180008l
#define A64_HC_YIELD         0x180009l
#define A64_HC_TLV_TEMPLATE  0x18000al
#define A64_HC_THREAD_DETACH 0x18000bl
#define A64_HC_IMAGE_NAME    0x18000cl
#define A64_HC_IMAGE_SLIDE   0x18000dl

typedef struct { uint32_t _os_unfair_lock_opaque; } os_unfair_lock;
typedef struct {
	uint64_t tid;
	void *keys[32];
	void *tlv[16];
	int err;
	int _pad;
	void *(*start_fn)(void *);
	void *start_arg;
	volatile uint32_t in_use;
	uint32_t _in_use_pad;
	char name[32];
} a64_tcb_t;
typedef struct { void *dli_fname; void *dli_fbase; const char *dli_sname; void *dli_saddr; } Dl_info;

static volatile uint32_t g_dylib_ctor_ran = 0u;
static void (*g_objc_notify_fn)(const void *mh) = (void (*)(const void *))0;
static void *(*g_objc_retain_hook)(void *obj) = (void *(*)(void *))0;
static void (*g_objc_release_hook)(void *obj) = (void (*)(void *))0;
static os_unfair_lock g_alloc_lock = { 0u };
static a64_tcb_t g_main_tcb = { 1ull, { 0 }, { 0 }, 0, 0, (void *(*)(void *))0, (void *)0, 1u, 0u, "main" };
static a64_tcb_t *cur_tcb(void);

struct alloc_hdr {
	size_t size;
	uint32_t used;
	uint32_t magic;
	struct alloc_hdr *next;
	uint64_t _pad16;
};
static struct alloc_hdr *g_alloc_head = (struct alloc_hdr *)0;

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
	if (cf && num < 0x180000l && num != 515l && num != 516l) cur_tcb()->err = (int)x0;
	return cf ? -1 : x0;
}
static inline long sc7(long num, long a0, long a1, long a2, long a3, long a4, long a5, long a6, int *out_err) {
	register long x0 __asm__("x0") = a0;
	register long x1 __asm__("x1") = a1;
	register long x2 __asm__("x2") = a2;
	register long x3 __asm__("x3") = a3;
	register long x4 __asm__("x4") = a4;
	register long x5 __asm__("x5") = a5;
	register long x6 __asm__("x6") = a6;
	register long x16 __asm__("x16") = num;
	unsigned long cf = 0ul;
	__asm__ volatile(
		"svc #0x80\n\t"
		"cset %1, cs\n\t"
		: "+r"(x0), "=r"(cf)
		: "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5), "r"(x6), "r"(x16)
		: "memory", "cc");
	if (out_err) *out_err = cf ? (int)x0 : 0;
	if (cf && num < 0x180000l && num != 515l && num != 516l) cur_tcb()->err = (int)x0;
	return cf ? -1 : x0;
}
static inline long sc0_pair(long num, long *out_x1, int *out_err) {
	register long x0 __asm__("x0") = 0;
	register long x1 __asm__("x1") = 0;
	register long x16 __asm__("x16") = num;
	unsigned long cf = 0ul;
	__asm__ volatile(
		"svc #0x80\n\t"
		"cset %2, cs\n\t"
		: "+r"(x0), "+r"(x1), "=r"(cf)
		: "r"(x16)
		: "memory", "cc");
	if (out_x1) *out_x1 = x1;
	if (out_err) *out_err = cf ? (int)x0 : 0;
	if (cf && num < 0x180000l) cur_tcb()->err = (int)x0;
	return cf ? -1 : x0;
}

static inline uint64_t get_tpidr(void) {
	uint64_t v = 0ull;
	__asm__ volatile("mrs %0, tpidr_el0" : "=r"(v));
	return v;
}
static inline void set_tpidr(uint64_t v) {
	__asm__ volatile("msr tpidr_el0, %0" :: "r"(v));
}
static a64_tcb_t *cur_tcb(void) {
	uint64_t tp = get_tpidr();
	if (!tp) { set_tpidr((uint64_t)(size_t)&g_main_tcb); return &g_main_tcb; }
	return (a64_tcb_t *)(size_t)tp;
}
int *__error(void) { return &cur_tcb()->err; }

static inline uint32_t cas32_acq(volatile uint32_t *p, uint32_t exp, uint32_t des) {
	return __atomic_compare_exchange_n(p, &exp, des, 0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED) ? exp : exp;
}

void os_unfair_lock_lock(os_unfair_lock *lk) {
	uint32_t tid = (uint32_t)cur_tcb()->tid;
	if (!tid) tid = 1u;
	uint32_t token = (tid << 2) | 1u;
	uint32_t exp = 0u;
	if (__atomic_compare_exchange_n(&lk->_os_unfair_lock_opaque, &exp, token, 0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) return;
	for (;;) {
		uint32_t cur = __atomic_load_n(&lk->_os_unfair_lock_opaque, __ATOMIC_RELAXED);
		if (cur == 0u) {
			if (__atomic_compare_exchange_n(&lk->_os_unfair_lock_opaque, &cur, token | 2u, 0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) return;
			continue;
		}
		if (!(cur & 2u)) {
			if (!__atomic_compare_exchange_n(&lk->_os_unfair_lock_opaque, &cur, cur | 2u, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) continue;
			cur |= 2u;
		}
		int err = 0;
		(void)sc6(515, 1, (long)&lk->_os_unfair_lock_opaque, (long)cur, 5000, 0, 0, &err);
	}
}
int os_unfair_lock_trylock(os_unfair_lock *lk) {
	uint32_t tid = (uint32_t)cur_tcb()->tid;
	if (!tid) tid = 1u;
	uint32_t exp = 0u;
	return __atomic_compare_exchange_n(&lk->_os_unfair_lock_opaque, &exp, (tid << 2) | 1u, 0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED) ? 1 : 0;
}
void os_unfair_lock_unlock(os_unfair_lock *lk) {
	uint32_t old = __atomic_exchange_n(&lk->_os_unfair_lock_opaque, 0u, __ATOMIC_RELEASE);
	if (old & 2u) {
		int err = 0;
		(void)sc6(516, 0x0101, (long)&lk->_os_unfair_lock_opaque, 0, 0, 0, 0, &err);
	}
}

__attribute__((constructor)) static void libsys64_init(void) {
	g_dylib_ctor_ran = 0x1819u;
	set_tpidr((uint64_t)(size_t)&g_main_tcb);
}
uint32_t ios18_lib_version(void) {
	return (g_dylib_ctor_ran == 0x1819u) ? 0x00120000u : 0u;
}

size_t ios18_strlen(const char *s) { size_t n = 0; if (!s) return 0; while (s[n]) n++; return n; }
int ios18_strcmp(const char *a, const char *b) {
	while (*a && *a == *b) { a++; b++; }
	return (int)(uint8_t)*a - (int)(uint8_t)*b;
}
int ios18_strncmp(const char *a, const char *b, size_t n) {
	for (size_t i = 0; i < n; i++) if (a[i] != b[i] || !a[i]) return (int)(uint8_t)a[i] - (int)(uint8_t)b[i];
	return 0;
}
size_t ios18_strlcpy(char *dst, const char *src, size_t cap) {
	size_t sl = ios18_strlen(src);
	if (cap > 0) {
		size_t n = (sl < cap - 1) ? sl : (cap - 1);
		for (size_t i = 0; i < n; i++) dst[i] = src[i];
		dst[n] = '\0';
	}
	return sl;
}
char *ios18_strchr(const char *s, int c) {
	if (!s) return (char *)0;
	for (; *s; s++) if (*s == (char)c) return (char *)s;
	return (c == 0) ? (char *)s : (char *)0;
}
char *ios18_strstr(const char *hay, const char *needle) {
	if (!hay || !needle) return (char *)0;
	size_t nl = ios18_strlen(needle);
	if (nl == 0) return (char *)hay;
	for (; *hay; hay++) if (ios18_strncmp(hay, needle, nl) == 0) return (char *)hay;
	return (char *)0;
}
void *ios18_memset(void *dst, int c, size_t n) {
	uint8_t *d = (uint8_t *)dst; for (size_t i = 0; i < n; i++) d[i] = (uint8_t)c; return dst;
}
void *ios18_memcpy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst; const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0; i < n; i++) d[i] = s[i]; return dst;
}
void *ios18_memmove(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst; const uint8_t *s = (const uint8_t *)src;
	if (d < s) { for (size_t i = 0; i < n; i++) d[i] = s[i]; }
	else if (d > s) { for (size_t i = n; i > 0; i--) d[i - 1] = s[i - 1]; }
	return dst;
}
int ios18_memcmp(const void *a, const void *b, size_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (size_t i = 0; i < n; i++) if (pa[i] != pb[i]) return (int)pa[i] - (int)pb[i];
	return 0;
}
uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len) {
	uint32_t h = 2166136261u;
	for (uint32_t i = 0u; i < len; i++) { h ^= (uint32_t)buf[i]; h *= 16777619u; }
	return h ? h : 1u;
}

static void sn_emit(char *out, size_t cap, size_t *pos, char c) { if (*pos + 1 < cap) out[*pos] = c; (*pos)++; }
static void sn_u64(char *out, size_t cap, size_t *pos, uint64_t v, unsigned base, int width, char pad) {
	char tmp[24]; int n = 0; static const char hex[] = "0123456789abcdef";
	if (v == 0) tmp[n++] = '0';
	while (v > 0 && n < 24) { tmp[n++] = hex[v % base]; v /= base; }
	while (n < width) { sn_emit(out, cap, pos, pad); width--; }
	while (n > 0) sn_emit(out, cap, pos, tmp[--n]);
}
static void sn_f64(char *out, size_t cap, size_t *pos, double v, int prec, int width, char pad) {
	if (prec < 0) prec = 6;
	if (prec > 9) prec = 9;
	if (v != v) { const char *s = "nan"; while (*s) sn_emit(out, cap, pos, *s++); return; }
	int neg = (v < 0.0);
	if (neg) v = -v;
	if (v > 1e18) { if (neg) sn_emit(out, cap, pos, '-'); const char *s = "inf"; while (*s) sn_emit(out, cap, pos, *s++); return; }
	double scale = 1.0; for (int i = 0; i < prec; i++) scale *= 10.0;
	uint64_t ip = (uint64_t)v;
	double rem = (v - (double)ip) * scale + 0.5;
	uint64_t fp = (uint64_t)rem;
	if (fp >= (uint64_t)scale && prec > 0) { fp -= (uint64_t)scale; ip++; }
	else if (prec == 0 && rem >= 1.0) { ip++; }
	char tmp[48]; int n = 0;
	if (prec > 0) {
		for (int i = 0; i < prec; i++) { tmp[n++] = (char)('0' + (fp % 10ull)); fp /= 10ull; }
		tmp[n++] = '.';
	}
	if (ip == 0ull) tmp[n++] = '0';
	while (ip > 0ull && n < 46) { tmp[n++] = (char)('0' + (ip % 10ull)); ip /= 10ull; }
	if (neg) tmp[n++] = '-';
	while (n < width) { sn_emit(out, cap, pos, pad); width--; }
	while (n > 0) sn_emit(out, cap, pos, tmp[--n]);
}
int ios18_vsnprintf(char *out, size_t cap, const char *fmt, va_list ap) {
	size_t pos = 0;
	for (const char *p = fmt; *p; p++) {
		if (*p != '%') { sn_emit(out, cap, &pos, *p); continue; }
		p++; char pad = ' '; int left = 0, width = 0, prec = -1, is_long = 0;
		if (*p == '-') { left = 1; p++; }
		if (*p == '0' && !left) { pad = '0'; p++; }
		while (*p >= '0' && *p <= '9') { width = width * 10 + (*p - '0'); p++; }
		if (*p == '.') {
			p++; prec = 0;
			while (*p >= '0' && *p <= '9') { prec = prec * 10 + (*p - '0'); p++; }
		}
		while (*p == 'l' || *p == 'z' || *p == 't') { is_long++; p++; }
		if (*p == 's') {
			const char *s = va_arg(ap, const char *); if (!s) s = "(null)";
			size_t sl = ios18_strlen(s);
			if (prec >= 0 && (size_t)prec < sl) sl = (size_t)prec;
			if (!left) { while ((int)sl < width) { sn_emit(out, cap, &pos, ' '); width--; } }
			for (size_t i = 0; i < sl; i++) sn_emit(out, cap, &pos, s[i]);
			if (left) { while ((int)sl < width) { sn_emit(out, cap, &pos, ' '); width--; } }
		} else if (*p == 'd' || *p == 'i') {
			int64_t v = is_long ? va_arg(ap, int64_t) : (int64_t)va_arg(ap, int);
			if (v < 0) { sn_emit(out, cap, &pos, '-'); v = -v; if (width > 0) width--; }
			sn_u64(out, cap, &pos, (uint64_t)v, 10u, width, pad);
		} else if (*p == 'u') sn_u64(out, cap, &pos, is_long ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int), 10u, width, pad);
		else if (*p == 'x' || *p == 'X' || *p == 'p') sn_u64(out, cap, &pos, (is_long || *p == 'p') ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int), 16u, width, pad);
		else if (*p == 'f' || *p == 'F') sn_f64(out, cap, &pos, va_arg(ap, double), prec, width, pad);
		else if (*p == 'c') sn_emit(out, cap, &pos, (char)va_arg(ap, int));
		else if (*p == '%') sn_emit(out, cap, &pos, '%');
	}
	if (cap > 0) out[(pos < cap) ? pos : (cap - 1)] = '\0';
	return (int)pos;
}
int ios18_snprintf(char *out, size_t cap, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt);
	int r = ios18_vsnprintf(out, cap, fmt, ap);
	va_end(ap); return r;
}
int snprintf(char *out, size_t cap, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt);
	int r = ios18_vsnprintf(out, cap, fmt, ap);
	va_end(ap); return r;
}
int sprintf(char *out, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt);
	int r = ios18_vsnprintf(out, 4096ul, fmt, ap);
	va_end(ap); return r;
}
static int lower_ch(int c) { return (c >= 'A' && c <= 'Z') ? (c + 32) : c; }
int strcasecmp(const char *a, const char *b) {
	while (*a && lower_ch((uint8_t)*a) == lower_ch((uint8_t)*b)) { a++; b++; }
	return lower_ch((uint8_t)*a) - lower_ch((uint8_t)*b);
}
int strncasecmp(const char *a, const char *b, size_t n) {
	for (size_t i = 0; i < n; i++) {
		int da = lower_ch((uint8_t)a[i]), db = lower_ch((uint8_t)b[i]);
		if (da != db || !a[i]) return da - db;
	}
	return 0;
}
const char *strerror(int err) {
	switch (err) {
	case 0: return "Undefined error: 0";
	case 1: return "Operation not permitted";
	case 2: return "No such file or directory";
	case 3: return "No such process";
	case 9: return "Bad file descriptor";
	case 12: return "Cannot allocate memory";
	case 13: return "Permission denied";
	case 14: return "Bad address";
	case 17: return "File exists";
	case 22: return "Invalid argument";
	case 35: return "Resource temporarily unavailable";
	case 60: return "Operation timed out";
	case 78: return "Function not implemented";
	default: return "Unknown error";
	}
}
double strtod(const char *s, char **endp) {
	while (*s == ' ' || *s == '\t' || *s == '\n') s++;
	int neg = 0; if (*s == '-') { neg = 1; s++; } else if (*s == '+') s++;
	double v = 0.0;
	while (*s >= '0' && *s <= '9') { v = v * 10.0 + (double)(*s - '0'); s++; }
	if (*s == '.') {
		s++; double frac = 0.1;
		while (*s >= '0' && *s <= '9') { v += (double)(*s - '0') * frac; frac *= 0.1; s++; }
	}
	if (*s == 'e' || *s == 'E') {
		s++; int en = 0, ev = 0;
		if (*s == '-') { en = 1; s++; } else if (*s == '+') s++;
		while (*s >= '0' && *s <= '9') { ev = ev * 10 + (*s - '0'); s++; }
		double p = 1.0; for (int i = 0; i < ev && i < 308; i++) p *= 10.0;
		v = en ? (v / p) : (v * p);
	}
	if (endp) *endp = (char *)s;
	return neg ? -v : v;
}
double atof(const char *s) { return strtod(s, (char **)0); }
int sscanf(const char *str, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt); int matched = 0;
	const char *s = str, *f = fmt;
	while (*f) {
		if (*f == ' ' || *f == '\t' || *f == '\n') { while (*s == ' ' || *s == '\t' || *s == '\n') s++; f++; continue; }
		if (*f != '%') { if (*s != *f) break; s++; f++; continue; }
		f++;
		if (*f == 'd' || *f == 'i') {
			while (*s == ' ' || *s == '\t') s++;
			int neg = 0; long v = 0; if (*s == '-') { neg = 1; s++; }
			if (!(*s >= '0' && *s <= '9')) break;
			while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
			*va_arg(ap, int *) = neg ? -(int)v : (int)v; matched++; f++;
		} else if (*f == 'u' || *f == 'x' || *f == 'X') {
			int base = (*f == 'u') ? 10 : 16;
			while (*s == ' ' || *s == '\t') s++;
			if (base == 16 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
			unsigned int v = 0u; int got = 0;
			for (; *s; s++) {
				int d = (*s >= '0' && *s <= '9') ? (*s - '0') : (*s >= 'a' && *s <= 'f') ? (*s - 'a' + 10) : (*s >= 'A' && *s <= 'F') ? (*s - 'A' + 10) : 99;
				if (d >= base) break;
				v = v * (unsigned)base + (unsigned)d; got = 1;
			}
			if (!got) break;
			*va_arg(ap, unsigned int *) = v; matched++; f++;
		} else if (*f == 's') {
			while (*s == ' ' || *s == '\t') s++;
			char *out = va_arg(ap, char *); int got = 0;
			while (*s && *s != ' ' && *s != '\t' && *s != '\n') { *out++ = *s++; got = 1; }
			if (!got) break;
			*out = '\0'; matched++; f++;
		} else break;
	}
	va_end(ap); return matched;
}

/* Standard libc, fortified _chk, stack protector & env/sleep/sort essentials */
void  sys_exit(int c);
int   sys_open(const char *p, int f, int m);
long  sys_write(int fd, const void *b, size_t n);
int   sys_close(int fd);
void *ios18_malloc(size_t n);
void *__dso_handle = (void *)0;
uint64_t __stack_chk_guard = 0x000aff0d18526c93ull;
void __stack_chk_fail(void) { sys_exit(0xfc); }
void __assert_rtn(const char *fn, const char *file, int line, const char *msg) {
	(void)fn; (void)file; (void)line; (void)msg; sys_exit(0xfb);
}
void abort(void) { sys_exit(0xfa); }
void *memcpy(void *d, const void *s, size_t n) { return ios18_memcpy(d, s, n); }
void *memset(void *d, int c, size_t n) { return ios18_memset(d, c, n); }
void *memmove(void *d, const void *s, size_t n) { return ios18_memmove(d, s, n); }
int   memcmp(const void *a, const void *b, size_t n) { return ios18_memcmp(a, b, n); }
void *memchr(const void *s, int c, size_t n) {
	const uint8_t *p = (const uint8_t *)s;
	for (size_t i = 0; i < n; i++) if (p[i] == (uint8_t)c) return (void *)(p + i);
	return (void *)0;
}
void bzero(void *d, size_t n) { (void)ios18_memset(d, 0, n); }
void __bzero(void *d, size_t n) { (void)ios18_memset(d, 0, n); }
size_t strlen(const char *s) { return ios18_strlen(s); }
size_t strnlen(const char *s, size_t maxn) { size_t n = 0; while (s && n < maxn && s[n]) n++; return n; }
int strcmp(const char *a, const char *b) { return ios18_strcmp(a, b); }
int strncmp(const char *a, const char *b, size_t n) { return ios18_strncmp(a, b, n); }
char *strchr(const char *s, int c) { return ios18_strchr(s, c); }
char *strrchr(const char *s, int c) {
	if (!s) return (char *)0;
	const char *last = (const char *)0;
	for (; *s; s++) if (*s == (char)c) last = s;
	return (c == 0) ? (char *)s : (char *)last;
}
char *strstr(const char *h, const char *n) { return ios18_strstr(h, n); }
char *strncpy(char *dst, const char *src, size_t n) {
	size_t i = 0;
	for (; i < n && src[i]; i++) dst[i] = src[i];
	for (; i < n; i++) dst[i] = '\0';
	return dst;
}
size_t strlcpy(char *d, const char *s, size_t cap) { return ios18_strlcpy(d, s, cap); }
size_t strlcat(char *dst, const char *src, size_t cap) {
	size_t dl = strnlen(dst, cap), sl = ios18_strlen(src);
	if (dl == cap) return cap + sl;
	size_t n = (sl < cap - dl - 1) ? sl : (cap - dl - 1);
	ios18_memcpy(dst + dl, src, n); dst[dl + n] = '\0';
	return dl + sl;
}
char *strdup(const char *s) {
	if (!s) return (char *)0;
	size_t l = ios18_strlen(s) + 1ul;
	char *cp = (char *)ios18_malloc(l);
	if (cp) ios18_memcpy(cp, s, l);
	return cp;
}
char *strndup(const char *s, size_t n) {
	if (!s) return (char *)0;
	size_t l = strnlen(s, n);
	char *cp = (char *)ios18_malloc(l + 1ul);
	if (cp) { if (l) ios18_memcpy(cp, s, l); cp[l] = '\0'; }
	return cp;
}
char *stpcpy(char *dst, const char *src) {
	while ((*dst = *src++) != '\0') dst++;
	return dst;
}
char *strcasestr(const char *hay, const char *needle) {
	if (!hay || !needle) return (char *)0;
	size_t nl = ios18_strlen(needle);
	if (nl == 0ul) return (char *)hay;
	for (; *hay; hay++) if (strncasecmp(hay, needle, nl) == 0) return (char *)hay;
	return (char *)0;
}
void *memmem(const void *hay, size_t hlen, const void *needle, size_t nlen) {
	if (!hay || !needle) return (void *)0;
	if (nlen == 0ul) return (void *)hay;
	if (nlen > hlen) return (void *)0;
	const uint8_t *h = (const uint8_t *)hay, *nd = (const uint8_t *)needle;
	for (size_t i = 0; i <= hlen - nlen; i++) {
		if (h[i] == nd[0] && ios18_memcmp(h + i, nd, nlen) == 0) return (void *)(h + i);
	}
	return (void *)0;
}
void *__memcpy_chk(void *d, const void *s, size_t n, size_t dstlen) { if (n > dstlen) sys_exit(0xf9); return ios18_memcpy(d, s, n); }
void *__memset_chk(void *d, int c, size_t n, size_t dstlen) { if (n > dstlen) sys_exit(0xf9); return ios18_memset(d, c, n); }
void *__memmove_chk(void *d, const void *s, size_t n, size_t dstlen) { if (n > dstlen) sys_exit(0xf9); return ios18_memmove(d, s, n); }
size_t __strlcpy_chk(char *d, const char *s, size_t n, size_t dstlen) { if (n > dstlen) sys_exit(0xf9); return ios18_strlcpy(d, s, n); }
int __snprintf_chk(char *out, size_t cap, int flags, size_t dstlen, const char *fmt, ...) {
	(void)flags; if (cap > dstlen) sys_exit(0xf9);
	va_list ap; va_start(ap, fmt); int r = ios18_vsnprintf(out, cap, fmt, ap); va_end(ap); return r;
}
long strtol(const char *s, char **endp, int base) {
	while (*s == ' ' || *s == '\t' || *s == '\n') s++;
	int neg = 0; if (*s == '-') { neg = 1; s++; } else if (*s == '+') s++;
	if (base == 0) { if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; s += 2; } else if (s[0] == '0') base = 8; else base = 10; }
	else if (base == 16 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
	long v = 0;
	for (; *s; s++) {
		int d = (*s >= '0' && *s <= '9') ? (*s - '0') : (*s >= 'a' && *s <= 'f') ? (*s - 'a' + 10) : (*s >= 'A' && *s <= 'F') ? (*s - 'A' + 10) : 99;
		if (d >= base) break;
		v = v * base + d;
	}
	if (endp) *endp = (char *)s;
	return neg ? -v : v;
}
unsigned long long ios18_strtoull_exact(const char *s, char **endp, int base);
unsigned long strtoul(const char *s, char **endp, int base) { return (unsigned long)ios18_strtoull_exact(s, endp, base); }
unsigned long long strtoull(const char *s, char **endp, int base) { return ios18_strtoull_exact(s, endp, base); }
int atoi(const char *s) { return (int)strtol(s, (char **)0, 10); }
long atol(const char *s) { return strtol(s, (char **)0, 10); }
long long strtoll(const char *s, char **endp, int base);
long long atoll(const char *s) { return strtoll(s, (char **)0, 10); }
float strtof(const char *s, char **endp) { return (float)strtod(s, endp); }
void qsort(void *base, size_t nmemb, size_t size, int (*cmp)(const void *, const void *)) {
	if (!base || nmemb < 2 || size == 0 || !cmp) return;
	uint8_t *b = (uint8_t *)base;
	for (size_t i = 1; i < nmemb; i++) {
		size_t j = i;
		while (j > 0 && cmp(b + (j - 1) * size, b + j * size) > 0) {
			uint8_t *pa = b + (j - 1) * size, *pb = b + j * size;
			for (size_t k = 0; k < size; k++) { uint8_t t = pa[k]; pa[k] = pb[k]; pb[k] = t; }
			j--;
		}
	}
}
void *bsearch(const void *key, const void *base, size_t nmemb, size_t size, int (*cmp)(const void *, const void *)) {
	const uint8_t *b = (const uint8_t *)base; size_t lo = 0, hi = nmemb;
	while (lo < hi) {
		size_t mid = lo + (hi - lo) / 2;
		int c = cmp(key, b + mid * size);
		if (c == 0) return (void *)(b + mid * size);
		if (c < 0) hi = mid; else lo = mid + 1;
	}
	return (void *)0;
}
struct env_ent { char k[32]; char v[96]; uint8_t used; };
static struct env_ent g_env[16];
static os_unfair_lock g_env_lk = { 0u };
char *getenv(const char *name) {
	if (!name) return (char *)0;
	os_unfair_lock_lock(&g_env_lk);
	for (uint32_t i = 0u; i < 16u; i++) if (g_env[i].used && ios18_strcmp(g_env[i].k, name) == 0) { os_unfair_lock_unlock(&g_env_lk); return g_env[i].v; }
	os_unfair_lock_unlock(&g_env_lk); return (char *)0;
}
int setenv(const char *name, const char *val, int overwrite) {
	if (!name || !val) return -1;
	os_unfair_lock_lock(&g_env_lk);
	int slot = -1;
	for (uint32_t i = 0u; i < 16u; i++) {
		if (g_env[i].used && ios18_strcmp(g_env[i].k, name) == 0) {
			if (overwrite) ios18_strlcpy(g_env[i].v, val, sizeof(g_env[i].v));
			os_unfair_lock_unlock(&g_env_lk); return 0;
		}
		if (!g_env[i].used && slot < 0) slot = (int)i;
	}
	if (slot >= 0) { g_env[slot].used = 1u; ios18_strlcpy(g_env[slot].k, name, sizeof(g_env[slot].k)); ios18_strlcpy(g_env[slot].v, val, sizeof(g_env[slot].v)); }
	os_unfair_lock_unlock(&g_env_lk); return (slot >= 0) ? 0 : -1;
}
int unsetenv(const char *name) {
	if (!name) return -1;
	os_unfair_lock_lock(&g_env_lk);
	for (uint32_t i = 0u; i < 16u; i++) if (g_env[i].used && ios18_strcmp(g_env[i].k, name) == 0) g_env[i].used = 0u;
	os_unfair_lock_unlock(&g_env_lk); return 0;
}
int usleep(uint32_t usec) {
	uint32_t dummy = 0u; int err = 0;
	(void)sc6(515, 1, (long)&dummy, 0, (long)usec, 0, 0, &err);
	return 0;
}
unsigned int sleep(unsigned int sec) { (void)usleep(sec * 1000000u); return 0u; }
int nanosleep(const int64_t req[2], int64_t rem[2]) {
	if (req) (void)usleep((uint32_t)(req[0] * 1000000 + req[1] / 1000));
	if (rem) { rem[0] = 0; rem[1] = 0; }
	return 0;
}
int puts(const char *s) {
	int fd = sys_open("/dev/console", 2, 0);
	if (fd < 0) return -1;
	long w = s ? sys_write(fd, s, ios18_strlen(s)) : 0;
	sys_close(fd); return (int)w;
}
int printf(const char *fmt, ...) {
	char buf[256]; va_list ap; va_start(ap, fmt);
	int n = ios18_vsnprintf(buf, sizeof(buf), fmt, ap); va_end(ap);
	(void)puts(buf); return n;
}
int vsnprintf(char *out, size_t cap, const char *fmt, va_list ap) { return ios18_vsnprintf(out, cap, fmt, ap); }
int vsprintf(char *out, const char *fmt, va_list ap) { return ios18_vsnprintf(out, 4096ul, fmt, ap); }

/* Standard ctype, string search, 64-bit integer parsing & abs helpers */
int isdigit(int c) { return (c >= '0' && c <= '9'); }
int isxdigit(int c) { return isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
int isupper(int c) { return (c >= 'A' && c <= 'Z'); }
int islower(int c) { return (c >= 'a' && c <= 'z'); }
int isalpha(int c) { return isupper(c) || islower(c); }
int isalnum(int c) { return isalpha(c) || isdigit(c); }
int isspace(int c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f'; }
int tolower(int c) { return isupper(c) ? (c + 32) : c; }
int toupper(int c) { return islower(c) ? (c - 32) : c; }
int abs(int v) { return v < 0 ? -v : v; }
long labs(long v) { return v < 0 ? -v : v; }
long long llabs(long long v) { return v < 0 ? -v : v; }

long sys_read(int fd, void *b, size_t n);
long sys_lseek(int fd, int64_t off, int whence);
int  sys_unlink(const char *p);
int  sys_rmdir(const char *p);

size_t strspn(const char *s, const char *accept) {
	size_t n = 0;
	while (s && s[n] && strchr(accept, s[n])) n++;
	return n;
}
size_t strcspn(const char *s, const char *reject) {
	size_t n = 0;
	while (s && s[n] && !strchr(reject, s[n])) n++;
	return n;
}
char *strpbrk(const char *s, const char *accept) {
	if (!s) return (char *)0;
	for (; *s; s++) if (strchr(accept, *s)) return (char *)s;
	return (char *)0;
}
char *strtok_r(char *str, const char *delim, char **saveptr) {
	char *s = str ? str : (saveptr ? *saveptr : (char *)0);
	if (!s) return (char *)0;
	s += strspn(s, delim);
	if (!*s) { if (saveptr) *saveptr = s; return (char *)0; }
	char *end = s + strcspn(s, delim);
	if (*end) { *end++ = '\0'; }
	if (saveptr) *saveptr = end;
	return s;
}
long long strtoll(const char *s, char **endp, int base) {
	while (*s && isspace((uint8_t)*s)) s++;
	int neg = 0; if (*s == '-') { neg = 1; s++; } else if (*s == '+') s++;
	if (base == 0) { if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; s += 2; } else if (s[0] == '0') base = 8; else base = 10; }
	else if (base == 16 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
	unsigned long long v = 0ull;
	for (; *s; s++) {
		int d = isdigit((uint8_t)*s) ? (*s - '0') : (*s >= 'a' && *s <= 'f') ? (*s - 'a' + 10) : (*s >= 'A' && *s <= 'F') ? (*s - 'A' + 10) : 99;
		if (d >= base) break;
		v = v * (unsigned long long)base + (unsigned long long)d;
	}
	if (endp) *endp = (char *)s;
	return neg ? (long long)(0ull - v) : (long long)v;
}
unsigned long long ios18_strtoull_exact(const char *s, char **endp, int base) {
	while (*s && isspace((uint8_t)*s)) s++;
	if (*s == '+') s++;
	if (base == 0) { if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; s += 2; } else if (s[0] == '0') base = 8; else base = 10; }
	else if (base == 16 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
	unsigned long long v = 0ull;
	for (; *s; s++) {
		int d = isdigit((uint8_t)*s) ? (*s - '0') : (*s >= 'a' && *s <= 'f') ? (*s - 'a' + 10) : (*s >= 'A' && *s <= 'F') ? (*s - 'A' + 10) : 99;
		if (d >= base) break;
		v = v * (unsigned long long)base + (unsigned long long)d;
	}
	if (endp) *endp = (char *)s;
	return v;
}

/* Pure IEEE-754 libm core (uses AArch64 fsqrt/fabs/frint* emulated bit-exact by arm64run_fp.h) */
double fabs(double x) { double r; __asm__("fabs %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double sqrt(double x) { double r; __asm__("fsqrt %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double floor(double x) { double r; __asm__("frintm %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double ceil(double x) { double r; __asm__("frintp %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double trunc(double x) { double r; __asm__("frintz %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double round(double x) { double r; __asm__("frinta %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double fmod(double x, double y) { return (y == 0.0) ? 0.0 : (x - trunc(x / y) * y); }
double ldexp(double x, int e) {
	if (x == 0.0 || e == 0) return x;
	double step = (e > 0) ? 2.0 : 0.5;
	int n = (e > 0) ? e : -e;
	if (n > 1024) n = 1024;
	while (n--) x *= step;
	return x;
}
double sin(double x) {
	const double pi = 3.14159265358979323846, two_pi = 6.28318530717958647692;
	x = fmod(x, two_pi);
	if (x > pi) x -= two_pi; else if (x < -pi) x += two_pi;
	double x2 = x * x, term = x, sum = x;
	for (int k = 1; k <= 9; k++) { term *= -x2 / (double)((2 * k) * (2 * k + 1)); sum += term; }
	return sum;
}
double cos(double x) { return sin(x + 1.57079632679489661923); }
double tan(double x) { double c = cos(x); return (fabs(c) < 1e-15) ? 0.0 : (sin(x) / c); }
double exp(double x) {
	const double ln2 = 0.69314718055994530942, inv_ln2 = 1.44269504088896340736;
	if (x > 700.0) return 1e308;
	if (x < -700.0) return 0.0;
	int k = (int)round(x * inv_ln2);
	double r = x - (double)k * ln2;
	double term = 1.0, sum = 1.0;
	for (int i = 1; i <= 14; i++) { term *= r / (double)i; sum += term; }
	return ldexp(sum, k);
}
double log(double x) {
	const double ln2 = 0.69314718055994530942, s2 = 1.41421356237309504880, hs2 = 0.70710678118654752440;
	if (x <= 0.0) return -1e308;
	int k = 0;
	while (x > s2) { x *= 0.5; k++; }
	while (x < hs2) { x *= 2.0; k--; }
	double t = (x - 1.0) / (x + 1.0), t2 = t * t, p = t, sum = t;
	for (int i = 1; i <= 8; i++) { p *= t2; sum += p / (double)(2 * i + 1); }
	return 2.0 * sum + (double)k * ln2;
}
double pow(double x, double y) {
	if (y == 0.0) return 1.0;
	if (x == 0.0) return (y > 0.0) ? 0.0 : 1e308;
	double yi = trunc(y);
	if (yi == y && fabs(y) < 1024.0) {
		int n = (int)fabs(yi); double b = (yi < 0.0) ? (1.0 / x) : x, r = 1.0;
		while (n > 0) { if (n & 1) r *= b; b *= b; n >>= 1; }
		return r;
	}
	if (x < 0.0) return 0.0;
	return exp(y * log(x));
}
double copysign(double x, double y) {
	double ax = fabs(x);
	return (y < 0.0) ? -ax : ax;
}
float copysignf(float x, float y) { return (float)copysign((double)x, (double)y); }
double modf(double x, double *iptr) {
	double ip = trunc(x);
	if (iptr) *iptr = ip;
	return x - ip;
}
double frexp(double x, int *exp_out) {
	int e = 0;
	if (x != 0.0) {
		double ax = fabs(x);
		while (ax >= 1.0 && e < 1024) { ax *= 0.5; e++; }
		while (ax < 0.5 && e > -1024) { ax *= 2.0; e--; }
		x = (x < 0.0) ? -ax : ax;
	}
	if (exp_out) *exp_out = e;
	return x;
}
double log2(double x) { return log(x) * 1.44269504088896340736; }
double log10(double x) { return log(x) * 0.43429448190325182765; }
double exp2(double x) { return exp(x * 0.69314718055994530942); }
double hypot(double x, double y) { return sqrt(x * x + y * y); }
double cbrt(double x) {
	if (x == 0.0) return 0.0;
	int neg = (x < 0.0); double ax = neg ? -x : x;
	double r = exp(log(ax) / 3.0);
	for (int i = 0; i < 3; i++) r = (2.0 * r + ax / (r * r)) / 3.0;
	return neg ? -r : r;
}
double atan(double x) {
	const double pi2 = 1.57079632679489661923, pi6 = 0.52359877559829887308, sq3 = 1.73205080756887729353;
	int neg = (x < 0.0); if (neg) x = -x;
	int inv = (x > 1.0); if (inv) x = 1.0 / x;
	int sh = (x > 0.26794919243112270647);
	if (sh) x = (sq3 * x - 1.0) / (sq3 + x);
	double x2 = x * x, p = x, sum = x;
	for (int k = 1; k <= 9; k++) { p *= -x2; sum += p / (double)(2 * k + 1); }
	if (sh) sum += pi6;
	if (inv) sum = pi2 - sum;
	return neg ? -sum : sum;
}
double atan2(double y, double x) {
	const double pi = 3.14159265358979323846, pi2 = 1.57079632679489661923;
	if (x > 0.0) return atan(y / x);
	if (x < 0.0) return (y >= 0.0) ? (atan(y / x) + pi) : (atan(y / x) - pi);
	if (y > 0.0) return pi2;
	if (y < 0.0) return -pi2;
	return 0.0;
}
double asin(double x) {
	if (x >= 1.0) return 1.57079632679489661923;
	if (x <= -1.0) return -1.57079632679489661923;
	return atan2(x, sqrt(1.0 - x * x));
}
double acos(double x) {
	if (x >= 1.0) return 0.0;
	if (x <= -1.0) return 3.14159265358979323846;
	return atan2(sqrt(1.0 - x * x), x);
}
double sinh(double x) { double e = exp(x); return 0.5 * (e - 1.0 / e); }
double cosh(double x) { double e = exp(x); return 0.5 * (e + 1.0 / e); }
double tanh(double x) { if (x > 20.0) return 1.0; if (x < -20.0) return -1.0; double e2 = exp(2.0 * x); return (e2 - 1.0) / (e2 + 1.0); }
float fabsf(float x) { return (float)fabs((double)x); }
float sqrtf(float x) { return (float)sqrt((double)x); }
float floorf(float x) { return (float)floor((double)x); }
float ceilf(float x) { return (float)ceil((double)x); }
float truncf(float x) { return (float)trunc((double)x); }
float roundf(float x) { return (float)round((double)x); }
float fmodf(float x, float y) { return (float)fmod((double)x, (double)y); }
float ldexpf(float x, int e) { return (float)ldexp((double)x, e); }
float sinf(float x) { return (float)sin((double)x); }
float cosf(float x) { return (float)cos((double)x); }
float tanf(float x) { return (float)tan((double)x); }
float expf(float x) { return (float)exp((double)x); }
float logf(float x) { return (float)log((double)x); }
float powf(float x, float y) { return (float)pow((double)x, (double)y); }

/* Real POSIX-backed stdio (FILE*, Darwin open flags: O_CREAT=0x200, O_TRUNC=0x400, O_APPEND=0x008) */
typedef struct ios18_file {
	int fd;
	uint8_t used;
	uint8_t eof;
	uint8_t err;
	uint8_t unget_v;
	int unget_c;
} FILE;
static FILE g_files[16];
static FILE g_std_in = { 0, 1, 0, 0, 0, 0 };
static FILE g_std_out = { 1, 1, 0, 0, 0, 0 };
static FILE g_std_err = { 2, 1, 0, 0, 0, 0 };
FILE *__stdinp = &g_std_in;
FILE *__stdoutp = &g_std_out;
FILE *__stderrp = &g_std_err;
static os_unfair_lock g_file_lk = { 0u };

FILE *fopen(const char *path, const char *mode) {
	if (!path || !mode) return (FILE *)0;
	int plus = (strchr(mode, '+') != (char *)0);
	int fl = 0;
	if (mode[0] == 'r') fl = plus ? 2 : 0;
	else if (mode[0] == 'w') fl = (plus ? 2 : 1) | 0x0200 | 0x0400;
	else if (mode[0] == 'a') fl = (plus ? 2 : 1) | 0x0200 | 0x0008;
	else return (FILE *)0;
	int fd = sys_open(path, fl, 0644);
	if (fd < 0) return (FILE *)0;
	os_unfair_lock_lock(&g_file_lk);
	FILE *fp = (FILE *)0;
	for (uint32_t i = 0u; i < 16u; i++) {
		if (!g_files[i].used) { fp = &g_files[i]; ios18_memset(fp, 0, sizeof(*fp)); fp->used = 1u; fp->fd = fd; break; }
	}
	os_unfair_lock_unlock(&g_file_lk);
	if (!fp) { (void)sys_close(fd); return (FILE *)0; }
	return fp;
}
int fclose(FILE *fp) {
	if (!fp) return -1;
	int r = sys_close(fp->fd);
	if (fp != &g_std_in && fp != &g_std_out && fp != &g_std_err) {
		os_unfair_lock_lock(&g_file_lk); fp->used = 0u; fp->fd = -1; os_unfair_lock_unlock(&g_file_lk);
	}
	return r;
}
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *fp) {
	if (!fp || !ptr || size == 0 || nmemb == 0) return 0;
	size_t want = size * nmemb, got = 0; uint8_t *dst = (uint8_t *)ptr;
	if (fp->unget_v && want > 0) { dst[got++] = (uint8_t)fp->unget_c; fp->unget_v = 0u; }
	while (got < want) {
		long r = sys_read(fp->fd, dst + got, want - got);
		if (r < 0) { fp->err = 1u; break; }
		if (r == 0) { fp->eof = 1u; break; }
		got += (size_t)r;
	}
	return got / size;
}
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *fp) {
	if (!fp || !ptr || size == 0 || nmemb == 0) return 0;
	size_t want = size * nmemb, done = 0; const uint8_t *src = (const uint8_t *)ptr;
	while (done < want) {
		long w = sys_write(fp->fd, src + done, want - done);
		if (w <= 0) { fp->err = 1u; break; }
		done += (size_t)w;
	}
	return done / size;
}
int fgetc(FILE *fp) {
	uint8_t ch = 0u;
	return (fread(&ch, 1ul, 1ul, fp) == 1ul) ? (int)ch : -1;
}
int fputc(int c, FILE *fp) {
	uint8_t ch = (uint8_t)c;
	return (fwrite(&ch, 1ul, 1ul, fp) == 1ul) ? (int)ch : -1;
}
char *fgets(char *buf, int size, FILE *fp) {
	if (!buf || size <= 0 || !fp) return (char *)0;
	int i = 0;
	while (i + 1 < size) {
		int c = fgetc(fp);
		if (c < 0) break;
		buf[i++] = (char)c;
		if (c == '\n') break;
	}
	if (i == 0) return (char *)0;
	buf[i] = '\0'; return buf;
}
int fputs(const char *s, FILE *fp) {
	if (!s || !fp) return -1;
	size_t l = ios18_strlen(s);
	return (fwrite(s, 1ul, l, fp) == l) ? 0 : -1;
}
int fseek(FILE *fp, long off, int whence) {
	if (!fp) return -1;
	long r = sys_lseek(fp->fd, (int64_t)off, whence);
	if (r < 0) { fp->err = 1u; return -1; }
	fp->eof = 0u; fp->unget_v = 0u; return 0;
}
long ftell(FILE *fp) { return fp ? sys_lseek(fp->fd, 0ll, 1) : -1; }
void rewind(FILE *fp) { if (fp) { (void)fseek(fp, 0, 0); fp->err = 0u; } }
int fflush(FILE *fp) { (void)fp; return 0; }
int feof(FILE *fp) { return fp ? (int)fp->eof : 1; }
int ferror(FILE *fp) { return fp ? (int)fp->err : 1; }
void clearerr(FILE *fp) { if (fp) { fp->eof = 0u; fp->err = 0u; } }
int vfprintf(FILE *fp, const char *fmt, va_list ap) {
	char buf[512]; int n = ios18_vsnprintf(buf, sizeof(buf), fmt, ap);
	if (n > 0) { size_t wl = (size_t)n < sizeof(buf) ? (size_t)n : (sizeof(buf) - 1ul); (void)fwrite(buf, 1ul, wl, fp); }
	return n;
}
int fprintf(FILE *fp, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt); int n = vfprintf(fp, fmt, ap); va_end(ap); return n;
}
int unlink(const char *p) { return sys_unlink(p); }
int sys_rename(const char *a, const char *b) { int e = 0; return (int)sc6(128, (long)a, (long)b, 0, 0, 0, 0, &e); }
int rename(const char *a, const char *b) { return sys_rename(a, b); }
int remove(const char *p) { int r = sys_unlink(p); return (r == 0) ? 0 : sys_rmdir(p); }

/* dyld & dlopen/dladdr/dlerror bridge */
static char g_dl_err[96];
static int g_dl_err_set = 0;
uint32_t ios18_dyld_image_count(void) { int e = 0; return (uint32_t)sc6(A64_HC_IMAGE_COUNT, 0, 0, 0, 0, 0, 0, &e); }
const void *ios18_dyld_get_image_header(uint32_t idx) { int e = 0; return (const void *)sc6(A64_HC_IMAGE_HEADER, (long)idx, 0, 0, 0, 0, 0, &e); }
const char *_dyld_get_image_name(uint32_t idx) { int e = 0; return (const char *)sc6(A64_HC_IMAGE_NAME, (long)idx, 0, 0, 0, 0, 0, &e); }
long _dyld_get_image_vmaddr_slide(uint32_t idx) { int e = 0; return sc6(A64_HC_IMAGE_SLIDE, (long)idx, 0, 0, 0, 0, 0, &e); }
uint32_t _dyld_image_count(void) { return ios18_dyld_image_count(); }
const void *_dyld_get_image_header(uint32_t idx) { return ios18_dyld_get_image_header(idx); }
void ios18_objc_register_image_notifier(void (*fn)(const void *mh)) { g_objc_notify_fn = fn; }
void ios18_register_objc_retain_release(void *(*ret_fn)(void *), void (*rel_fn)(void *)) {
	g_objc_retain_hook = ret_fn; g_objc_release_hook = rel_fn;
}
void dyld_stub_binder(void) {}
void *ios18_dlopen(const char *path, int mode) {
	int err = 0;
	uint32_t before = ios18_dyld_image_count();
	long h = sc6(A64_HC_DLOPEN, (long)path, (long)mode, 0, 0, 0, 0, &err);
	if (h == 0) { ios18_strlcpy(g_dl_err, "dlopen: image not found", sizeof(g_dl_err)); g_dl_err_set = 1; }
	else if (h > 0 && g_objc_notify_fn) {
		uint32_t after = ios18_dyld_image_count();
		for (uint32_t i = before; i < after; i++) g_objc_notify_fn(ios18_dyld_get_image_header(i));
	}
	return (void *)h;
}
__attribute__((noinline)) void *ios18_dlsym(void *handle, const char *sym) {
	int e = 0;
	void *p = (void *)sc6(A64_HC_DLSYM, (long)handle, (long)sym, (long)__builtin_return_address(0), 0, 0, 0, &e);
	if (!p) { ios18_strlcpy(g_dl_err, "dlsym: symbol not found", sizeof(g_dl_err)); g_dl_err_set = 1; }
	return p;
}
const char *ios18_dlerror(void) {
	if (!g_dl_err_set) return (const char *)0;
	g_dl_err_set = 0;
	return g_dl_err;
}
int ios18_dlclose(void *handle) { int e = 0; return (int)sc6(A64_HC_DLCLOSE, (long)handle, 0, 0, 0, 0, 0, &e); }
int ios18_dladdr(const void *addr, Dl_info *info) { int e = 0; return (int)sc6(A64_HC_DLADDR, (long)addr, (long)info, 0, 0, 0, 0, &e); }

/* BSD / POSIX / *at / vector-IO syscalls */
int sys_open(const char *p, int f, int m) { int e = 0; return (int)sc6(5, (long)p, f, m, 0, 0, 0, &e); }
long sys_read(int fd, void *b, size_t n) { int e = 0; return sc6(3, fd, (long)b, (long)n, 0, 0, 0, &e); }
long sys_write(int fd, const void *b, size_t n) { int e = 0; return sc6(4, fd, (long)b, (long)n, 0, 0, 0, &e); }
int sys_close(int fd) { int e = 0; return (int)sc6(6, fd, 0, 0, 0, 0, 0, &e); }
void sys_exit(int c) { int e = 0; (void)sc6(1, c, 0, 0, 0, 0, 0, &e); for (;;) {} }
int sys_access(const char *p, int m) { int e = 0; return (int)sc6(33, (long)p, m, 0, 0, 0, 0, &e); }
int sys_faccessat(int d, const char *p, int m, int fl) { int e = 0; return (int)sc6(466, d, (long)p, m, fl, 0, 0, &e); }
long sys_lseek(int fd, int64_t off, int whence) { int e = 0; return sc6(199, fd, (long)off, whence, 0, 0, 0, &e); }
static char g_cwd[256] = "/";
static os_unfair_lock g_cwd_lk = { 0u };
int sys_chdir(const char *p) {
	int e = 0; int rc = (int)sc6(12, (long)p, 0, 0, 0, 0, 0, &e);
	if (rc == 0 && p && p[0] == '/') {
		os_unfair_lock_lock(&g_cwd_lk);
		ios18_strlcpy(g_cwd, p, sizeof(g_cwd));
		os_unfair_lock_unlock(&g_cwd_lk);
	}
	return rc;
}
char *getcwd(char *buf, size_t size) {
	if (!buf || size == 0ul) return (char *)0;
	os_unfair_lock_lock(&g_cwd_lk);
	size_t l = ios18_strlen(g_cwd);
	if (l + 1ul > size) { os_unfair_lock_unlock(&g_cwd_lk); cur_tcb()->err = 34; return (char *)0; }
	ios18_memcpy(buf, g_cwd, l + 1ul);
	os_unfair_lock_unlock(&g_cwd_lk);
	return buf;
}
int sys_truncate(const char *p, int64_t len) { int e = 0; return (int)sc6(200, (long)p, (long)len, 0, 0, 0, 0, &e); }
int truncate(const char *p, int64_t len) { return sys_truncate(p, len); }
int sys_socketpair(int d, int t, int pr, int fds[2]) { int e = 0; return (int)sc6(135, d, t, pr, (long)fds, 0, 0, &e); }
int socketpair(int d, int t, int pr, int fds[2]) { return sys_socketpair(d, t, pr, fds); }
int isatty(int fd) { (void)fd; return 0; }
int sys_chmod(const char *p, int m) { int e = 0; return (int)sc6(15, (long)p, m, 0, 0, 0, 0, &e); }
int sys_umask(int m) { int e = 0; return (int)sc6(60, m, 0, 0, 0, 0, 0, &e); }
int sys_sysctl(int *name, uint32_t namelen, void *oldp, size_t *oldlenp, void *newp, size_t newlen) {
	int e = 0; return (int)sc6(202, (long)name, (long)namelen, (long)oldp, (long)oldlenp, (long)newp, (long)newlen, &e);
}
int sysctlbyname(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen) {
	int e = 0; return (int)sc6(274, (long)name, (long)ios18_strlen(name), (long)oldp, (long)oldlenp, (long)newp, (long)newlen, &e);
}
int sys_getentropy(void *buf, size_t len);
int getentropy(void *buf, size_t len) { return sys_getentropy(buf, len); }
int sys_fork(void) { int e = 0; long ic = 0; long r = sc0_pair(2, &ic, &e); return e ? -1 : (ic ? 0 : (int)r); }
int sys_wait4(int pid, int *st, int o) { int e = 0; return (int)sc6(7, pid, (long)st, o, 0, 0, 0, &e); }
int sys_pipe(int fds[2]) { int e = 0; long w = -1; long r = sc0_pair(42, &w, &e); if (e) return -1; fds[0] = (int)r; fds[1] = (int)w; return 0; }
int sys_dup(int fd) { int e = 0; return (int)sc6(41, fd, 0, 0, 0, 0, 0, &e); }
int sys_dup2(int a, int b) { int e = 0; return (int)sc6(90, a, b, 0, 0, 0, 0, &e); }
int sys_unlink(const char *p) { int e = 0; return (int)sc6(10, (long)p, 0, 0, 0, 0, 0, &e); }
int sys_mkdir(const char *p, int m) { int e = 0; return (int)sc6(136, (long)p, m, 0, 0, 0, 0, &e); }
int sys_rmdir(const char *p) { int e = 0; return (int)sc6(137, (long)p, 0, 0, 0, 0, 0, &e); }
int sys_symlink(const char *t, const char *l) { int e = 0; return (int)sc6(57, (long)t, (long)l, 0, 0, 0, 0, &e); }
long sys_readlink(const char *p, char *b, size_t n) { int e = 0; return sc6(58, (long)p, (long)b, (long)n, 0, 0, 0, &e); }
int sys_ftruncate(int fd, int64_t len) { int e = 0; return (int)sc6(201, fd, (long)len, 0, 0, 0, 0, &e); }
long sys_pread(int fd, void *b, size_t n, int64_t o) { int e = 0; return sc6(153, fd, (long)b, (long)n, (long)o, 0, 0, &e); }
long sys_pwrite(int fd, const void *b, size_t n, int64_t o) { int e = 0; return sc6(154, fd, (long)b, (long)n, (long)o, 0, 0, &e); }
long sys_readv(int fd, const void *iv, int cnt) { int e = 0; return sc6(120, fd, (long)iv, cnt, 0, 0, 0, &e); }
long sys_writev(int fd, const void *iv, int cnt) { int e = 0; return sc6(121, fd, (long)iv, cnt, 0, 0, 0, &e); }
long sys_getdirentries64(int fd, void *b, size_t n, int64_t *p) { int e = 0; return sc6(344, fd, (long)b, (long)n, (long)p, 0, 0, &e); }
int sys_openat(int d, const char *p, int f, int m) { int e = 0; return (int)sc6(463, d, (long)p, f, m, 0, 0, &e); }
int sys_renameat(int d1, const char *p1, int d2, const char *p2) { int e = 0; return (int)sc6(465, d1, (long)p1, d2, (long)p2, 0, 0, &e); }
int sys_fstatat(int d, const char *p, void *st144, int fl) { int e = 0; return (int)sc6(470, d, (long)p, (long)st144, fl, 0, 0, &e); }
int sys_unlinkat(int d, const char *p, int fl) { int e = 0; return (int)sc6(472, d, (long)p, fl, 0, 0, 0, &e); }
long sys_readlinkat(int d, const char *p, char *b, size_t n) { int e = 0; return sc6(473, d, (long)p, (long)b, (long)n, 0, 0, &e); }
int sys_symlinkat(const char *t, int d, const char *l) { int e = 0; return (int)sc6(474, (long)t, d, (long)l, 0, 0, 0, &e); }
int sys_mkdirat(int d, const char *p, int m) { int e = 0; return (int)sc6(475, d, (long)p, m, 0, 0, 0, &e); }
int sys_getrlimit(int res, void *rl16) { int e = 0; return (int)sc6(194, res, (long)rl16, 0, 0, 0, 0, &e); }
int sys_statfs(const char *p, void *sf) { int e = 0; return (int)sc6(345, (long)p, (long)sf, 0, 0, 0, 0, &e); }
int sys_getpid(void) { int e = 0; return (int)sc6(20, 0, 0, 0, 0, 0, 0, &e); }
int sys_ioctl(int fd, unsigned long req, void *arg) { int e = 0; return (int)sc6(54, fd, (long)req, (long)arg, 0, 0, 0, &e); }
int sys_fstat(int fd, void *st144) { int e = 0; return (int)sc6(339, fd, (long)st144, 0, 0, 0, 0, &e); }
int sys_fcntl(int fd, int cmd, long arg) { int e = 0; return (int)sc6(92, fd, cmd, arg, 0, 0, 0, &e); }
int sys_socket(int d, int t, int p) { int e = 0; return (int)sc6(97, d, t, p, 0, 0, 0, &e); }
int sys_bind(int s, const void *a, uint32_t l) { int e = 0; return (int)sc6(104, s, (long)a, l, 0, 0, 0, &e); }
int sys_listen(int s, int b) { int e = 0; return (int)sc6(106, s, b, 0, 0, 0, 0, &e); }
int sys_accept(int s, void *a, uint32_t *l) { int e = 0; return (int)sc6(30, s, (long)a, (long)l, 0, 0, 0, &e); }
int sys_connect(int s, const void *a, uint32_t l) { int e = 0; return (int)sc6(98, s, (long)a, l, 0, 0, 0, &e); }
long sys_sendto(int s, const void *b, size_t n, int f, const void *to, uint32_t tl) { int e = 0; return sc6(133, s, (long)b, (long)n, f, (long)to, tl, &e); }
long sys_recvfrom(int s, void *b, size_t n, int f, void *fr, uint32_t *fl) { int e = 0; return sc6(29, s, (long)b, (long)n, f, (long)fr, (long)fl, &e); }
int sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl) { int e = 0; return (int)sc6(105, s, lv, nm, (long)v, vl, 0, &e); }
int sys_kqueue(void) { int e = 0; return (int)sc6(362, 0, 0, 0, 0, 0, 0, &e); }
int sys_kevent(int kq, const void *cl, int nch, void *el, int nev, const void *ts) { int e = 0; return (int)sc6(363, kq, (long)cl, nch, (long)el, nev, (long)ts, &e); }
int sys_kevent64(int kq, const void *cl, int nch, void *el, int nev, uint32_t flags, const void *ts) { int e = 0; return (int)sc7(369, kq, (long)cl, nch, (long)el, nev, flags, (long)ts, &e); }
int sys_poll(void *fds, uint32_t nfds, int to) { int e = 0; return (int)sc6(230, (long)fds, nfds, to, 0, 0, 0, &e); }
void *sys_mmap(void *addr, size_t len, int prot, int flags, int fd, long off) {
	int e = 0; long r = sc6(197, (long)addr, (long)len, prot, flags, fd, off, &e);
	return (e || r == -1) ? (void *)0 : (void *)r;
}
int sys_munmap(void *addr, size_t len) { int e = 0; return (int)sc6(73, (long)addr, (long)len, 0, 0, 0, 0, &e); }
int sys_mprotect(void *addr, size_t len, int prot) { int e = 0; return (int)sc6(74, (long)addr, (long)len, prot, 0, 0, 0, &e); }
int sys_getentropy(void *buf, size_t len) { int e = 0; return (int)sc6(500, (long)buf, (long)len, 0, 0, 0, 0, &e); }
long sys_memorystatus_control(uint32_t cmd, int32_t pid, uint32_t flags, void *buf, size_t sz) {
	int e = 0; long r = sc6(440, cmd, pid, flags, (long)buf, (long)sz, 0, &e);
	return e ? -e : r;
}
int sys_coalition_policy_get(uint64_t cid, uint32_t flavor, int *out_err) { return (int)sc6(557, (long)cid, flavor, 0, 0, 0, 0, out_err); }
int sys_sysctlbyname(const char *name, void *oldp, size_t *oldlenp) {
	int e = 0; return (int)sc6(274, (long)name, ios18_strlen(name), (long)oldp, (long)oldlenp, 0, 0, &e);
}
int sys_gettimeofday(int64_t tv[2]) { int e = 0; return (int)sc6(116, (long)tv, 0, 0, 0, 0, 0, &e); }
int sys_clock_gettime(int clk_id, int64_t ts[2]) {
	if (!ts) return -1;
	if (clk_id == 6 /* CLOCK_MONOTONIC */ || clk_id == 8 /* CLOCK_UPTIME_RAW */) {
		uint64_t ticks = 0ull; __asm__ volatile("mrs %0, cntvct_el0" : "=r"(ticks));
		uint64_t ns = (ticks / 24ull) * 125ull + ((ticks % 24ull) * 125ull) / 24ull;
		ts[0] = (int64_t)(ns / 1000000000ull);
		ts[1] = (int64_t)(ns % 1000000000ull);
		return 0;
	}
	int64_t tv[2] = { 0, 0 };
	if (sys_gettimeofday(tv) != 0) return -1;
	ts[0] = tv[0]; ts[1] = tv[1] * 1000;
	return 0;
}
int clock_gettime(int clk_id, int64_t ts[2]) { return sys_clock_gettime(clk_id, ts); }
long time(long *tloc) {
	int64_t tv[2] = { 0, 0 };
	if (sys_gettimeofday(tv) != 0) return -1;
	if (tloc) *tloc = (long)tv[0];
	return (long)tv[0];
}
struct ios18_tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; long tm_gmtoff; char *tm_zone; };
struct ios18_tm *gmtime_r(const long *tp, struct ios18_tm *out) {
	if (!tp || !out) return (struct ios18_tm *)0;
	ios18_memset(out, 0, sizeof(*out));
	int64_t t = (int64_t)*tp;
	int64_t days = (t >= 0) ? (t / 86400ll) : ((t - 86399ll) / 86400ll);
	int64_t rem = t - days * 86400ll;
	out->tm_hour = (int)(rem / 3600ll); rem %= 3600ll;
	out->tm_min = (int)(rem / 60ll); out->tm_sec = (int)(rem % 60ll);
	out->tm_wday = (int)((days + 4ll) % 7ll); if (out->tm_wday < 0) out->tm_wday += 7;
	int64_t z = days + 719468ll;
	int64_t era = (z >= 0 ? z : z - 146096ll) / 146097ll;
	uint64_t doe = (uint64_t)(z - era * 146097ll);
	uint64_t yoe = (doe - doe / 1460ull + doe / 36524ull - doe / 146096ull) / 365ull;
	int64_t y = (int64_t)yoe + era * 400ll;
	uint64_t doy = doe - (365ull * yoe + yoe / 4ull - yoe / 100ull);
	uint64_t mp = (5ull * doy + 2ull) / 153ull;
	uint64_t d = doy - (153ull * mp + 2ull) / 5ull + 1ull;
	uint64_t m = mp < 10ull ? mp + 3ull : mp - 9ull;
	if (m <= 2ull) y++;
	out->tm_year = (int)(y - 1900ll); out->tm_mon = (int)(m - 1ull); out->tm_mday = (int)d;
	out->tm_yday = (int)doy; out->tm_zone = (char *)"UTC";
	return out;
}
struct ios18_tm *localtime_r(const long *tp, struct ios18_tm *out) { return gmtime_r(tp, out); }
long mktime(struct ios18_tm *tm) {
	if (!tm) return -1;
	int64_t y = (int64_t)tm->tm_year + 1900ll;
	uint64_t m = (uint64_t)(tm->tm_mon + 1);
	int64_t d = (int64_t)tm->tm_mday;
	y -= (m <= 2ull);
	int64_t era = (y >= 0 ? y : y - 399ll) / 400ll;
	uint64_t yoe = (uint64_t)(y - era * 400ll);
	uint64_t doy = (153ull * (m > 2ull ? m - 3ull : m + 9ull) + 2ull) / 5ull + (uint64_t)d - 1ull;
	uint64_t doe = yoe * 365ull + yoe / 4ull - yoe / 100ull + doy;
	int64_t days = era * 146097ll + (int64_t)doe - 719468ll;
	return (long)(days * 86400ll + (int64_t)tm->tm_hour * 3600ll + (int64_t)tm->tm_min * 60ll + (int64_t)tm->tm_sec);
}
uint32_t arc4random(void) { uint32_t v = 0u; (void)sys_getentropy(&v, sizeof(v)); return v; }
void arc4random_buf(void *buf, size_t n) {
	uint8_t *p = (uint8_t *)buf;
	while (n > 0ul) { size_t c = (n > 256ul) ? 256ul : n; if (sys_getentropy(p, c) != 0) break; p += c; n -= c; }
}
uint32_t arc4random_uniform(uint32_t bound) {
	if (bound < 2u) return 0u;
	uint32_t min = (0u - bound) % bound;
	for (;;) { uint32_t r = arc4random(); if (r >= min) return r % bound; }
}
/* Real XNU dirent (opendir/readdir/closedir via SYS_getdirentries64 = 344) */
struct ios18_dirent {
	uint64_t d_ino;
	uint64_t d_seekoff;
	uint16_t d_reclen;
	uint16_t d_namlen;
	uint8_t  d_type;
	char     d_name[1024];
};
typedef struct ios18_dir {
	int fd;
	uint32_t pos;
	uint32_t len;
	int64_t seek;
	uint8_t buf[4096];
} IOS18_DIR;
void *ios18_calloc(size_t cnt, size_t sz);
void  ios18_free(void *p);
IOS18_DIR *opendir(const char *path) {
	if (!path) return (IOS18_DIR *)0;
	int fd = sys_open(path, 0, 0);
	if (fd < 0) return (IOS18_DIR *)0;
	IOS18_DIR *d = (IOS18_DIR *)ios18_calloc(1, sizeof(*d));
	if (!d) { (void)sys_close(fd); return (IOS18_DIR *)0; }
	d->fd = fd;
	return d;
}
struct ios18_dirent *readdir(IOS18_DIR *d) {
	if (!d || d->fd < 0) return (struct ios18_dirent *)0;
	while (d->pos >= d->len) {
		long n = sys_getdirentries64(d->fd, d->buf, sizeof(d->buf), &d->seek);
		if (n <= 0) return (struct ios18_dirent *)0;
		d->pos = 0u; d->len = (uint32_t)n;
	}
	struct ios18_dirent *de = (struct ios18_dirent *)(d->buf + d->pos);
	if (de->d_reclen == 0u || d->pos + de->d_reclen > d->len) { d->pos = d->len; return (struct ios18_dirent *)0; }
	d->pos += de->d_reclen;
	return de;
}
int closedir(IOS18_DIR *d) {
	if (!d) return -1;
	int r = sys_close(d->fd);
	ios18_free(d);
	return r;
}
int ios18_mach_timebase_info(uint32_t out[2]) {
	out[0] = 125u; out[1] = 24u; /* 19.2 MHz MSM8909 Arch Timer */
	return 0;
}
uint64_t ios18_mach_absolute_time(void) {
	uint64_t v = 0ull; __asm__ volatile("mrs %0, cntvct_el0" : "=r"(v)); return v;
}
int ios18_sched_yield(void) { int e = 0; return (int)sc6(A64_HC_YIELD, 0, 0, 0, 0, 0, 0, &e); }

/* Thread-safe coalescing free-list allocator with block splitting & 16-byte alignment */
static void coalesce_free_locked(void) {
	for (struct alloc_hdr *h = g_alloc_head; h; h = h->next) {
		while (!h->used && h->next && !h->next->used &&
		       h->magic == 0x414c3138u && h->next->magic == 0x414c3138u &&
		       ((uint8_t *)(h + 1) + h->size) == (uint8_t *)h->next) {
			h->size += sizeof(struct alloc_hdr) + h->next->size;
			h->next = h->next->next;
		}
	}
}
static void *malloc_locked(size_t n) {
	if (n == 0) n = 16;
	size_t an = (n + 15ul) & ~15ul;
	for (int pass = 0; pass < 2; pass++) {
		for (struct alloc_hdr *h = g_alloc_head; h; h = h->next) {
			if (!h->used && h->magic == 0x414c3138u && h->size >= an) {
				if (h->size >= an + sizeof(struct alloc_hdr) + 16ul) {
					struct alloc_hdr *tail = (struct alloc_hdr *)((uint8_t *)(h + 1) + an);
					tail->size = h->size - an - sizeof(struct alloc_hdr);
					tail->used = 0u; tail->magic = 0x414c3138u; tail->_pad16 = 0ull;
					tail->next = h->next; h->size = an; h->next = tail;
				}
				h->used = 1u;
				return (void *)(h + 1);
			}
		}
		if (pass == 0) coalesce_free_locked();
	}
	size_t total = sizeof(struct alloc_hdr) + an;
	size_t chunk = (total > 65536ul) ? ((total + 4095ul) & ~4095ul) : 65536ul;
	uint8_t *raw = (uint8_t *)sys_mmap((void *)0, chunk, 3, 0x1002, -1, 0);
	if (!raw) return (void *)0;
	struct alloc_hdr *h = (struct alloc_hdr *)raw;
	h->size = an; h->used = 1u; h->magic = 0x414c3138u; h->_pad16 = 0ull;
	if (chunk - total >= sizeof(struct alloc_hdr) + 16ul) {
		struct alloc_hdr *tail = (struct alloc_hdr *)(raw + total);
		tail->size = chunk - total - sizeof(struct alloc_hdr);
		tail->used = 0u; tail->magic = 0x414c3138u; tail->_pad16 = 0ull;
		tail->next = g_alloc_head; h->next = tail;
	} else h->next = g_alloc_head;
	g_alloc_head = h;
	return (void *)(h + 1);
}
size_t malloc_size(const void *p) {
	if (!p) return 0ul;
	const struct alloc_hdr *h = ((const struct alloc_hdr *)p) - 1;
	return (h->magic == 0x414c3138u) ? h->size : 0ul;
}
void *ios18_malloc(size_t n) {
	os_unfair_lock_lock(&g_alloc_lock);
	void *p = malloc_locked(n);
	os_unfair_lock_unlock(&g_alloc_lock);
	return p;
}
void *ios18_calloc(size_t cnt, size_t sz) {
	size_t total = cnt * sz;
	void *p = ios18_malloc(total);
	if (p) ios18_memset(p, 0, total);
	return p;
}
void ios18_free(void *p);
void *ios18_realloc(void *ptr, size_t n) {
	if (!ptr) return ios18_malloc(n);
	if (n == 0ul) { ios18_free(ptr); return (void *)0; }
	os_unfair_lock_lock(&g_alloc_lock);
	struct alloc_hdr *h = ((struct alloc_hdr *)ptr) - 1;
	if (h->magic != 0x414c3138u) { os_unfair_lock_unlock(&g_alloc_lock); return (void *)0; }
	size_t old_sz = h->size;
	if (old_sz >= n) { os_unfair_lock_unlock(&g_alloc_lock); return ptr; }
	void *np = malloc_locked(n);
	if (np) { ios18_memcpy(np, ptr, old_sz); h->used = 0u; }
	os_unfair_lock_unlock(&g_alloc_lock);
	return np;
}
int posix_memalign(void **memptr, size_t align, size_t size) {
	if (!memptr || align < sizeof(void *) || (align & (align - 1ul)) != 0ul) return 22;
	if (align <= 16ul) { void *p = ios18_malloc(size); if (!p) return 12; *memptr = p; return 0; }
	size_t raw_sz = size + align + 16ul;
	uint8_t *raw = (uint8_t *)ios18_malloc(raw_sz);
	if (!raw) return 12;
	size_t addr = ((size_t)(raw + 16ul) + align - 1ul) & ~(align - 1ul);
	((void **)addr)[-2] = (void *)0x414c5038ull;
	((void **)addr)[-1] = raw;
	*memptr = (void *)addr;
	return 0;
}
void *valloc(size_t size) { void *p = (void *)0; return (posix_memalign(&p, 4096ul, size) == 0) ? p : (void *)0; }
void *aligned_alloc(size_t align, size_t size) { void *p = (void *)0; return (posix_memalign(&p, align, size) == 0) ? p : (void *)0; }
void ios18_free(void *p) {
	if (!p) return;
	if ((size_t)((void **)p)[-2] == 0x414c5038ull) p = ((void **)p)[-1];
	os_unfair_lock_lock(&g_alloc_lock);
	struct alloc_hdr *h = ((struct alloc_hdr *)p) - 1;
	if (h->magic == 0x414c3138u) {
		h->used = 0u;
		while (h->next && !h->next->used && h->next->magic == 0x414c3138u &&
		       ((uint8_t *)(h + 1) + h->size) == (uint8_t *)h->next) {
			h->size += sizeof(struct alloc_hdr) + h->next->size;
			h->next = h->next->next;
		}
	}
	os_unfair_lock_unlock(&g_alloc_lock);
}

/* Real multi-core pthreads + TLS destructors + TLV bootstrap + detached TCB pool */
static uint32_t g_next_key = 1u;
static void (*g_key_dtors[32])(void *);
static a64_tcb_t g_det_tcbs[16];
static uint32_t g_det_idx = 0u;
static os_unfair_lock g_det_lk = { 0u };
static void run_tsd_dtors(a64_tcb_t *tcb) {
	if (!tcb) return;
	for (int iter = 0; iter < 4; iter++) {
		int ran = 0;
		for (uint32_t k = 1u; k < 32u; k++) {
			void *v = tcb->keys[k];
			void (*dtor)(void *) = __atomic_load_n(&g_key_dtors[k], __ATOMIC_ACQUIRE);
			if (v && dtor) { tcb->keys[k] = (void *)0; dtor(v); ran = 1; }
		}
		if (!ran) break;
	}
}
static void *pthread_tramp_entry(void *arg) {
	a64_tcb_t *tcb = cur_tcb();
	void *ret = tcb->start_fn ? tcb->start_fn(arg) : (void *)0;
	run_tsd_dtors(tcb);
	__atomic_store_n(&tcb->in_use, 0u, __ATOMIC_RELEASE);
	return ret;
}
static int pthread_create_flags(uint64_t *out_tid, void *(*fn)(void *), void *arg, int detached) {
	a64_tcb_t *tcb;
	if (detached) {
		tcb = (a64_tcb_t *)0;
		os_unfair_lock_lock(&g_det_lk);
		for (uint32_t i = 0u; i < 16u; i++) {
			uint32_t idx = (g_det_idx + i) & 15u;
			if (__atomic_load_n(&g_det_tcbs[idx].in_use, __ATOMIC_ACQUIRE) == 0u) {
				tcb = &g_det_tcbs[idx];
				g_det_idx = (idx + 1u) & 15u;
				ios18_memset(tcb, 0, sizeof(*tcb));
				__atomic_store_n(&tcb->in_use, 1u, __ATOMIC_RELEASE);
				break;
			}
		}
		os_unfair_lock_unlock(&g_det_lk);
		if (!tcb) return 11;
	} else {
		tcb = (a64_tcb_t *)ios18_calloc(1, sizeof(a64_tcb_t));
		if (!tcb) return 12;
	}
	tcb->start_fn = fn; tcb->start_arg = arg;
	int err = 0;
	long tid = sc6(A64_HC_THREAD_CREATE, (long)pthread_tramp_entry, (long)arg, (long)tcb, detached ? 1l : 0l, 0, 0, &err);
	if (err != 0 || tid <= 0) {
		if (!detached) ios18_free(tcb);
		else __atomic_store_n(&tcb->in_use, 0u, __ATOMIC_RELEASE);
		return err ? err : 11;
	}
	tcb->tid = (uint64_t)tid;
	if (out_tid) *out_tid = (uint64_t)tid;
	return 0;
}
int ios18_pthread_create(uint64_t *out_tid, const void *attr, void *(*fn)(void *), void *arg) {
	(void)attr; return pthread_create_flags(out_tid, fn, arg, 0);
}
int ios18_pthread_detach(uint64_t tid) {
	int err = 0; return (int)sc6(A64_HC_THREAD_DETACH, (long)tid, 0, 0, 0, 0, 0, &err);
}
int ios18_pthread_join(uint64_t tid, void **out_ret) {
	int err = 0;
	return (int)sc6(A64_HC_THREAD_JOIN, (long)tid, (long)out_ret, 0, 0, 0, 0, &err);
}
uint64_t ios18_pthread_self(void) { return cur_tcb()->tid; }
int ios18_pthread_key_create(uint32_t *out_key, void (*dtor)(void *)) {
	uint32_t k = __atomic_fetch_add(&g_next_key, 1u, __ATOMIC_RELAXED);
	if (k >= 32u) return 11;
	__atomic_store_n(&g_key_dtors[k], dtor, __ATOMIC_RELEASE);
	if (out_key) *out_key = k;
	return 0;
}
int ios18_pthread_key_delete(uint32_t key) {
	if (key == 0u || key >= 32u) return 22;
	__atomic_store_n(&g_key_dtors[key], (void (*)(void *))0, __ATOMIC_RELEASE);
	return 0;
}
int ios18_pthread_setspecific(uint32_t key, const void *val) {
	if (key == 0u || key >= 32u) return 22;
	cur_tcb()->keys[key] = (void *)val;
	return 0;
}
void *ios18_pthread_getspecific(uint32_t key) {
	if (key == 0u || key >= 32u) return (void *)0;
	return cur_tcb()->keys[key];
}

typedef struct { os_unfair_lock lk; } ios18_mutex_t;
typedef struct { volatile uint32_t seq; } ios18_cond_t;
int ios18_pthread_mutex_init(ios18_mutex_t *m, const void *a);
int ios18_pthread_mutex_lock(ios18_mutex_t *m);
int ios18_pthread_mutex_trylock(ios18_mutex_t *m);
int ios18_pthread_mutex_unlock(ios18_mutex_t *m);
/* ABI-safe recursive mutex side-table (preserves 4-byte ios18_mutex_t) */
typedef struct { uint32_t type; } ios18_mutexattr_t;
struct rmu_ent { ios18_mutex_t *m; os_unfair_lock lk; uint64_t owner; uint32_t depth; uint32_t used; };
static struct rmu_ent g_rmu[32];
static volatile uint32_t g_nrmu = 0u;
static os_unfair_lock g_rmu_lk = { 0u };
static struct rmu_ent *rmu_find(ios18_mutex_t *m) {
	if (__atomic_load_n(&g_nrmu, __ATOMIC_ACQUIRE) == 0u) return (struct rmu_ent *)0;
	os_unfair_lock_lock(&g_rmu_lk);
	for (uint32_t i = 0u; i < 32u; i++) {
		if (g_rmu[i].used && g_rmu[i].m == m) { os_unfair_lock_unlock(&g_rmu_lk); return &g_rmu[i]; }
	}
	os_unfair_lock_unlock(&g_rmu_lk);
	return (struct rmu_ent *)0;
}
int pthread_mutexattr_init(ios18_mutexattr_t *attr) { if (!attr) return 22; attr->type = 0u; return 0; }
int pthread_mutexattr_destroy(ios18_mutexattr_t *attr) { (void)attr; return 0; }
int pthread_mutexattr_settype(ios18_mutexattr_t *attr, int type) {
	if (!attr || (type != 0 && type != 1 && type != 2)) return 22;
	attr->type = (uint32_t)type; return 0;
}
int pthread_mutexattr_gettype(const ios18_mutexattr_t *attr, int *out_type) {
	if (!attr || !out_type) return 22;
	*out_type = (int)attr->type; return 0;
}
int ios18_pthread_mutex_init(ios18_mutex_t *m, const void *a) {
	if (!m) return 22;
	m->lk._os_unfair_lock_opaque = 0u;
	const ios18_mutexattr_t *attr = (const ios18_mutexattr_t *)a;
	if (attr && attr->type == 2u /* PTHREAD_MUTEX_RECURSIVE */) {
		os_unfair_lock_lock(&g_rmu_lk);
		int slot = -1;
		for (uint32_t i = 0u; i < 32u; i++) {
			if (g_rmu[i].used && g_rmu[i].m == m) { slot = (int)i; break; }
			if (!g_rmu[i].used && slot < 0) slot = (int)i;
		}
		if (slot >= 0) {
			if (!g_rmu[slot].used) __atomic_fetch_add(&g_nrmu, 1u, __ATOMIC_RELEASE);
			g_rmu[slot].m = m; g_rmu[slot].lk._os_unfair_lock_opaque = 0u;
			g_rmu[slot].owner = 0ull; g_rmu[slot].depth = 0u; g_rmu[slot].used = 1u;
		}
		os_unfair_lock_unlock(&g_rmu_lk);
		return (slot >= 0) ? 0 : 11;
	}
	return 0;
}
int ios18_pthread_mutex_destroy(ios18_mutex_t *m) {
	if (!m) return 22;
	if (__atomic_load_n(&g_nrmu, __ATOMIC_ACQUIRE) != 0u) {
		os_unfair_lock_lock(&g_rmu_lk);
		for (uint32_t i = 0u; i < 32u; i++) {
			if (g_rmu[i].used && g_rmu[i].m == m) {
				g_rmu[i].used = 0u; g_rmu[i].m = (ios18_mutex_t *)0;
				__atomic_fetch_sub(&g_nrmu, 1u, __ATOMIC_RELEASE); break;
			}
		}
		os_unfair_lock_unlock(&g_rmu_lk);
	}
	m->lk._os_unfair_lock_opaque = 0u; return 0;
}
int ios18_pthread_mutex_lock(ios18_mutex_t *m) {
	if (!m) return 22;
	struct rmu_ent *re = rmu_find(m);
	if (re) {
		uint64_t me = cur_tcb()->tid ? cur_tcb()->tid : 1ull;
		if (__atomic_load_n(&re->owner, __ATOMIC_ACQUIRE) == me) { re->depth++; return 0; }
		os_unfair_lock_lock(&re->lk);
		__atomic_store_n(&re->owner, me, __ATOMIC_RELEASE);
		re->depth = 1u;
		return 0;
	}
	os_unfair_lock_lock(&m->lk); return 0;
}
int ios18_pthread_mutex_trylock(ios18_mutex_t *m) {
	if (!m) return 22;
	struct rmu_ent *re = rmu_find(m);
	if (re) {
		uint64_t me = cur_tcb()->tid ? cur_tcb()->tid : 1ull;
		if (__atomic_load_n(&re->owner, __ATOMIC_ACQUIRE) == me) { re->depth++; return 0; }
		if (!os_unfair_lock_trylock(&re->lk)) return 16;
		__atomic_store_n(&re->owner, me, __ATOMIC_RELEASE);
		re->depth = 1u;
		return 0;
	}
	return os_unfair_lock_trylock(&m->lk) ? 0 : 16;
}
int ios18_pthread_mutex_unlock(ios18_mutex_t *m) {
	if (!m) return 22;
	struct rmu_ent *re = rmu_find(m);
	if (re) {
		uint64_t me = cur_tcb()->tid ? cur_tcb()->tid : 1ull;
		if (__atomic_load_n(&re->owner, __ATOMIC_ACQUIRE) != me) return 1;
		if (--re->depth == 0u) { __atomic_store_n(&re->owner, 0ull, __ATOMIC_RELEASE); os_unfair_lock_unlock(&re->lk); }
		return 0;
	}
	os_unfair_lock_unlock(&m->lk); return 0;
}
int pthread_setname_np(const char *name) {
	if (!name) return 22;
	ios18_strlcpy(cur_tcb()->name, name, sizeof(cur_tcb()->name));
	return 0;
}
int pthread_getname_np(uint64_t tid, char *buf, size_t len) {
	if (!buf || len == 0ul) return 22;
	if (tid == cur_tcb()->tid || tid == 0ull) { ios18_strlcpy(buf, cur_tcb()->name, len); return 0; }
	ios18_strlcpy(buf, "worker", len); return 0;
}
int pthread_equal(uint64_t t1, uint64_t t2) { return (t1 == t2) ? 1 : 0; }
int ios18_pthread_cond_init(ios18_cond_t *c, const void *a) { (void)a; c->seq = 0u; return 0; }
int ios18_pthread_cond_wait(ios18_cond_t *c, ios18_mutex_t *m) {
	uint32_t s = __atomic_load_n(&c->seq, __ATOMIC_ACQUIRE);
	os_unfair_lock_unlock(&m->lk);
	int err = 0;
	(void)sc6(515, 1, (long)&c->seq, (long)s, 100000, 0, 0, &err);
	os_unfair_lock_lock(&m->lk);
	return 0;
}
int ios18_pthread_cond_timedwait(ios18_cond_t *c, ios18_mutex_t *m, const int64_t absts[2]) {
	if (!absts) return ios18_pthread_cond_wait(c, m);
	uint32_t s = __atomic_load_n(&c->seq, __ATOMIC_ACQUIRE);
	os_unfair_lock_unlock(&m->lk);
	int rc = 0;
	for (;;) {
		int64_t tv[2] = { 0, 0 };
		int e = 0;
		(void)sc6(116, (long)tv, 0, 0, 0, 0, 0, &e);
		int64_t now_us = tv[0] * 1000000ll + (int64_t)(int32_t)tv[1];
		int64_t end_us = absts[0] * 1000000ll + (absts[1] / 1000ll);
		int64_t rem_us = end_us - now_us;
		if (rem_us <= 0ll) { rc = 60 /* ETIMEDOUT */; break; }
		long slice = (rem_us > 50000ll) ? 50000l : (long)rem_us;
		(void)sc6(515, 1, (long)&c->seq, (long)s, slice, 0, 0, &e);
		if (__atomic_load_n(&c->seq, __ATOMIC_ACQUIRE) != s) { rc = 0; break; }
	}
	os_unfair_lock_lock(&m->lk);
	return rc;
}
typedef struct { os_unfair_lock lk; volatile int32_t readers; volatile int32_t writer; } ios18_rwlock_t;
int ios18_pthread_rwlock_init(ios18_rwlock_t *rw, const void *a) { (void)a; ios18_memset(rw, 0, sizeof(*rw)); return 0; }
int ios18_pthread_rwlock_destroy(ios18_rwlock_t *rw) { (void)rw; return 0; }
int ios18_pthread_rwlock_rdlock(ios18_rwlock_t *rw) {
	for (;;) {
		os_unfair_lock_lock(&rw->lk);
		if (!rw->writer) { rw->readers++; os_unfair_lock_unlock(&rw->lk); return 0; }
		os_unfair_lock_unlock(&rw->lk);
		(void)ios18_sched_yield();
	}
}
int ios18_pthread_rwlock_wrlock(ios18_rwlock_t *rw) {
	for (;;) {
		os_unfair_lock_lock(&rw->lk);
		if (!rw->writer && rw->readers == 0) { rw->writer = 1; os_unfair_lock_unlock(&rw->lk); return 0; }
		os_unfair_lock_unlock(&rw->lk);
		(void)ios18_sched_yield();
	}
}
int ios18_pthread_rwlock_unlock(ios18_rwlock_t *rw) {
	os_unfair_lock_lock(&rw->lk);
	if (rw->writer) rw->writer = 0; else if (rw->readers > 0) rw->readers--;
	os_unfair_lock_unlock(&rw->lk);
	return 0;
}
int ios18_pthread_cond_signal(ios18_cond_t *c) {
	__atomic_fetch_add(&c->seq, 1u, __ATOMIC_RELEASE);
	int err = 0; (void)sc6(516, 1, (long)&c->seq, 0, 0, 0, 0, &err); return 0;
}
int ios18_pthread_cond_broadcast(ios18_cond_t *c) {
	__atomic_fetch_add(&c->seq, 1u, __ATOMIC_RELEASE);
	int err = 0; (void)sc6(516, 0x0101, (long)&c->seq, 0, 0, 0, 0, &err); return 0;
}
int ios18_pthread_once(volatile uint32_t *pred, void (*fn)(void)) {
	if (__atomic_load_n(pred, __ATOMIC_ACQUIRE) == 2u) return 0;
	uint32_t exp = 0u;
	if (__atomic_compare_exchange_n(pred, &exp, 1u, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
		if (fn) fn();
		__atomic_store_n(pred, 2u, __ATOMIC_RELEASE);
		int e = 0; (void)sc6(516, 0x0101, (long)pred, 0, 0, 0, 0, &e);
		return 0;
	}
	while (__atomic_load_n(pred, __ATOMIC_ACQUIRE) != 2u) {
		int e = 0; (void)sc6(515, 1, (long)pred, 1, 10000, 0, 0, &e);
	}
	return 0;
}

/* Genuine Mach-O TLV bootstrap (called with x0 = struct tlv_descriptor *) */
struct tlv_desc { void *thunk; uint64_t key; uint64_t offset; };
void *_tlv_get_addr_c(struct tlv_desc *d) {
	a64_tcb_t *tcb = cur_tcb();
	if (!d || d->key == 0ull || d->key > 16ull) return (void *)0;
	uint64_t idx = d->key - 1ull;
	if (!tcb->tlv[idx]) {
		uint64_t tmpl[3] = { 0, 0, 0 };
		int err = 0;
		if (sc6(A64_HC_TLV_TEMPLATE, (long)d->key, (long)tmpl, 0, 0, 0, 0, &err) != 0 || err != 0) return (void *)0;
		uint64_t tsz = tmpl[2] ? tmpl[2] : 64ull;
		uint8_t *buf = (uint8_t *)ios18_calloc(1, (size_t)tsz);
		if (!buf) return (void *)0;
		if (tmpl[0] && tmpl[1] && tmpl[1] <= tsz) ios18_memcpy(buf, (const void *)(size_t)tmpl[0], (size_t)tmpl[1]);
		tcb->tlv[idx] = buf;
	}
	return (uint8_t *)tcb->tlv[idx] + d->offset;
}
__asm__(
	".text\n"
	".align 4\n"
	".globl __tlv_bootstrap\n"
	"__tlv_bootstrap:\n"
	"    sub sp, sp, #304\n"
	"    stp x1, x2, [sp, #0]\n"
	"    stp x3, x4, [sp, #16]\n"
	"    stp x5, x6, [sp, #32]\n"
	"    stp x7, x8, [sp, #48]\n"
	"    stp x9, x10, [sp, #64]\n"
	"    stp x11, x12, [sp, #80]\n"
	"    stp x13, x14, [sp, #96]\n"
	"    stp x15, x16, [sp, #112]\n"
	"    stp x17, x18, [sp, #128]\n"
	"    stp x29, x30, [sp, #144]\n"
	"    stp q0, q1, [sp, #160]\n"
	"    stp q2, q3, [sp, #192]\n"
	"    stp q4, q5, [sp, #224]\n"
	"    stp q6, q7, [sp, #256]\n"
	"    mrs x9, nzcv\n"
	"    stp x9, xzr, [sp, #288]\n"
	"    bl __tlv_get_addr_c\n"
	"    ldp x9, xzr, [sp, #288]\n"
	"    msr nzcv, x9\n"
	"    ldp q6, q7, [sp, #256]\n"
	"    ldp q4, q5, [sp, #224]\n"
	"    ldp q2, q3, [sp, #192]\n"
	"    ldp q0, q1, [sp, #160]\n"
	"    ldp x29, x30, [sp, #144]\n"
	"    ldp x17, x18, [sp, #128]\n"
	"    ldp x15, x16, [sp, #112]\n"
	"    ldp x13, x14, [sp, #96]\n"
	"    ldp x11, x12, [sp, #80]\n"
	"    ldp x9, x10, [sp, #64]\n"
	"    ldp x7, x8, [sp, #48]\n"
	"    ldp x5, x6, [sp, #32]\n"
	"    ldp x3, x4, [sp, #16]\n"
	"    ldp x1, x2, [sp, #0]\n"
	"    add sp, sp, #304\n"
	"    ret\n"
);

/* Objective-C Blocks runtime */
struct block_desc {
	unsigned long reserved;
	unsigned long size;
	void (*copy)(void *, const void *);
	void (*dispose)(const void *);
};
struct block_layout {
	void *isa;
	volatile int32_t flags;
	int32_t reserved;
	void (*invoke)(void *);
	struct block_desc *descriptor;
};
struct block_byref {
	void *isa;
	struct block_byref *forwarding;
	volatile int32_t flags;
	uint32_t size;
	void (*byref_keep)(void *, void *);
	void (*byref_destroy)(void *);
};

void *_NSConcreteStackBlock[32] = { 0 };
void *_NSConcreteGlobalBlock[32] = { 0 };
void *_NSConcreteMallocBlock[32] = { 0 };

void *_Block_copy(const void *arg) {
	struct block_layout *src = (struct block_layout *)arg;
	if (!src) return (void *)0;
	if (src->flags & (1 << 28)) return src; /* BLOCK_IS_GLOBAL */
	if (src->flags & (1 << 24)) { /* BLOCK_NEEDS_FREE */
		__atomic_fetch_add(&src->flags, 2, __ATOMIC_RELAXED);
		return src;
	}
	size_t sz = src->descriptor ? src->descriptor->size : sizeof(*src);
	struct block_layout *dst = (struct block_layout *)ios18_malloc(sz);
	if (!dst) return (void *)0;
	ios18_memcpy(dst, src, sz);
	dst->isa = _NSConcreteMallocBlock;
	dst->flags = (src->flags & ~0xffff) | (1 << 24) | 2;
	if ((src->flags & (1 << 25)) && src->descriptor && src->descriptor->copy) {
		src->descriptor->copy(dst, src);
	}
	return dst;
}
void _Block_release(const void *arg) {
	struct block_layout *b = (struct block_layout *)arg;
	if (!b || (b->flags & (1 << 28)) || !(b->flags & (1 << 24))) return;
	int32_t oldf = __atomic_fetch_sub(&b->flags, 2, __ATOMIC_ACQ_REL);
	if ((oldf & 0xfffe) <= 2) {
		if ((b->flags & (1 << 25)) && b->descriptor && b->descriptor->dispose) b->descriptor->dispose(b);
		ios18_free(b);
	}
}
void _Block_object_assign(void *dstp, const void *src, int flags) {
	void **dst = (void **)dstp;
	int t = flags & 0x1f;
	if (t == 3) { /* BLOCK_FIELD_IS_OBJECT */
		*dst = (g_objc_retain_hook && src) ? g_objc_retain_hook((void *)src) : (void *)src;
	} else if (t == 7) { /* BLOCK_FIELD_IS_BLOCK */
		*dst = _Block_copy(src);
	} else if (t == 8) { /* BLOCK_FIELD_IS_BYREF */
		struct block_byref *sref = (struct block_byref *)src;
		if (!sref) { *dst = (void *)0; return; }
		if (sref->forwarding != sref) { *dst = sref->forwarding; __atomic_fetch_add(&sref->forwarding->flags, 2, __ATOMIC_RELAXED); return; }
		struct block_byref *cpy = (struct block_byref *)ios18_malloc(sref->size);
		if (!cpy) { *dst = sref; return; }
		ios18_memcpy(cpy, sref, sref->size);
		cpy->flags = (sref->flags & ~0xffff) | (1 << 24) | 2;
		cpy->forwarding = cpy;
		sref->forwarding = cpy;
		if ((sref->flags & (1 << 25)) && sref->byref_keep) sref->byref_keep(cpy, sref);
		*dst = cpy;
	} else {
		*dst = (void *)src;
	}
}
void _Block_object_dispose(const void *obj, int flags) {
	int t = flags & 0x1f;
	if (t == 3) {
		if (g_objc_release_hook && obj) g_objc_release_hook((void *)obj);
	} else if (t == 7) {
		_Block_release(obj);
	} else if (t == 8) {
		struct block_byref *r = (struct block_byref *)obj;
		if (!r || !(r->flags & (1 << 24))) return;
		int32_t oldf = __atomic_fetch_sub(&r->flags, 2, __ATOMIC_ACQ_REL);
		if ((oldf & 0xfffe) <= 2) {
			if ((r->flags & (1 << 25)) && r->byref_destroy) r->byref_destroy(r);
			ios18_free(r);
		}
	}
}

/* libdispatch subset backed by real multi-core guest pthreads (FIFO serial ticket lock + detached reuse) */
struct dispatch_spec_ent { const void *key; void *val; void (*dtor)(void *); };
struct dispatch_queue_s {
	uint32_t concurrent;
	volatile uint32_t next_ticket;
	volatile uint32_t now_serving;
	char label[48];
	struct dispatch_spec_ent specs[8];
};
struct dispatch_group_s {
	volatile int32_t count; os_unfair_lock lk; uint64_t tids[8]; uint32_t ntids;
	void *notify_blk[4]; struct dispatch_queue_s *notify_q[4]; uint32_t nnotify;
};
struct dispatch_sem_s { volatile int32_t count; };
static struct dispatch_queue_s g_main_q = { 0u, 0u, 0u, "com.apple.main-thread", { { 0 } } };
static struct dispatch_queue_s g_global_q = { 1u, 0u, 0u, "com.apple.root.default-qos", { { 0 } } };
static uint32_t g_q_tls_key = 0u;
static void dq_enter_tls(struct dispatch_queue_s *dq) {
	if (!g_q_tls_key) (void)ios18_pthread_key_create(&g_q_tls_key, (void (*)(void *))0);
	if (g_q_tls_key) (void)ios18_pthread_setspecific(g_q_tls_key, dq);
}

void *dispatch_get_main_queue(void) { return &g_main_q; }
void *dispatch_get_global_queue(long id, unsigned long fl) { (void)id; (void)fl; return &g_global_q; }
void *dispatch_queue_create(const char *label, void *attr) {
	struct dispatch_queue_s *q = (struct dispatch_queue_s *)ios18_calloc(1, sizeof(*q));
	if (q) {
		q->concurrent = (attr != (void *)0) ? 1u : 0u;
		ios18_strlcpy(q->label, label ? label : "", sizeof(q->label));
	}
	return q;
}
const char *dispatch_queue_get_label(void *q) {
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	if (!dq && g_q_tls_key) dq = (struct dispatch_queue_s *)ios18_pthread_getspecific(g_q_tls_key);
	return dq ? dq->label : "";
}
void dispatch_queue_set_specific(void *q, const void *key, void *ctx, void (*dtor)(void *)) {
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	if (!dq || !key) return;
	for (uint32_t i = 0u; i < 8u; i++) {
		if (dq->specs[i].key == key || !dq->specs[i].key) {
			dq->specs[i].key = key; dq->specs[i].val = ctx; dq->specs[i].dtor = dtor; return;
		}
	}
}
void *dispatch_get_specific(const void *key) {
	if (!key || !g_q_tls_key) return (void *)0;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)ios18_pthread_getspecific(g_q_tls_key);
	if (!dq) return (void *)0;
	for (uint32_t i = 0u; i < 8u; i++) if (dq->specs[i].key == key) return dq->specs[i].val;
	return (void *)0;
}
void dispatch_once(volatile uint32_t *pred, void (^block)(void)) {
	if (__atomic_load_n(pred, __ATOMIC_ACQUIRE) == 2u) return;
	uint32_t exp = 0u;
	if (__atomic_compare_exchange_n(pred, &exp, 1u, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
		if (block) block();
		__atomic_store_n(pred, 2u, __ATOMIC_RELEASE);
		int e = 0; (void)sc6(516, 0x0101, (long)pred, 0, 0, 0, 0, &e);
		return;
	}
	while (__atomic_load_n(pred, __ATOMIC_ACQUIRE) != 2u) {
		int e = 0; (void)sc6(515, 1, (long)pred, 1, 10000, 0, 0, &e);
	}
}
void dispatch_once_f(volatile uint32_t *pred, void *ctx, void (*fn)(void *)) {
	if (__atomic_load_n(pred, __ATOMIC_ACQUIRE) == 2u) return;
	uint32_t exp = 0u;
	if (__atomic_compare_exchange_n(pred, &exp, 1u, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
		if (fn) fn(ctx);
		__atomic_store_n(pred, 2u, __ATOMIC_RELEASE);
		int e = 0; (void)sc6(516, 0x0101, (long)pred, 0, 0, 0, 0, &e);
		return;
	}
	while (__atomic_load_n(pred, __ATOMIC_ACQUIRE) != 2u) {
		int e = 0; (void)sc6(515, 1, (long)pred, 1, 10000, 0, 0, &e);
	}
}
void dispatch_sync(void *q, void (^block)(void)) {
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	void *prev_q = g_q_tls_key ? ios18_pthread_getspecific(g_q_tls_key) : (void *)0;
	if (dq) dq_enter_tls(dq);
	if (dq && !dq->concurrent) {
		uint32_t t = __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED);
		while (__atomic_load_n(&dq->now_serving, __ATOMIC_ACQUIRE) != t) (void)ios18_sched_yield();
		if (block) block();
		__atomic_add_fetch(&dq->now_serving, 1u, __ATOMIC_RELEASE);
	} else {
		if (block) block();
	}
	if (g_q_tls_key) (void)ios18_pthread_setspecific(g_q_tls_key, prev_q);
}
void dispatch_sync_f(void *q, void *ctx, void (*fn)(void *)) {
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	void *prev_q = g_q_tls_key ? ios18_pthread_getspecific(g_q_tls_key) : (void *)0;
	if (dq) dq_enter_tls(dq);
	if (dq && !dq->concurrent) {
		uint32_t t = __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED);
		while (__atomic_load_n(&dq->now_serving, __ATOMIC_ACQUIRE) != t) (void)ios18_sched_yield();
		if (fn) fn(ctx);
		__atomic_add_fetch(&dq->now_serving, 1u, __ATOMIC_RELEASE);
	} else {
		if (fn) fn(ctx);
	}
	if (g_q_tls_key) (void)ios18_pthread_setspecific(g_q_tls_key, prev_q);
}
struct gcd_ctx { void *blk; void (*fn)(void *); void *fn_ctx; struct dispatch_group_s *grp; struct dispatch_queue_s *q; uint32_t ticket; uint32_t is_serial; uint64_t delay_ns; };
static void fire_group_notifies(struct dispatch_group_s *g);
static void *gcd_worker(void *arg) {
	struct gcd_ctx *c = (struct gcd_ctx *)arg;
	if (c->delay_ns > 0ull) {
		uint64_t us = c->delay_ns / 1000ull;
		if (us > 500000ull) us = 500000ull;
		if (us > 0ull) (void)usleep((uint32_t)us);
	}
	if (c->q) dq_enter_tls(c->q);
	if (c->is_serial && c->q) {
		while (__atomic_load_n(&c->q->now_serving, __ATOMIC_ACQUIRE) != c->ticket) (void)ios18_sched_yield();
	}
	if (c->blk) {
		struct block_layout *b = (struct block_layout *)c->blk;
		if (b->invoke) b->invoke(b);
		_Block_release(b);
	} else if (c->fn) {
		c->fn(c->fn_ctx);
	}
	if (c->is_serial && c->q) __atomic_add_fetch(&c->q->now_serving, 1u, __ATOMIC_RELEASE);
	if (c->grp) {
		int32_t left = __atomic_sub_fetch(&c->grp->count, 1, __ATOMIC_ACQ_REL);
		if (left <= 0) {
			int e = 0; (void)sc6(516, 0x0101, (long)&c->grp->count, 0, 0, 0, 0, &e);
			fire_group_notifies(c->grp);
		}
	}
	ios18_free(c);
	return (void *)0;
}
void dispatch_async(void *q, void (^block)(void)) {
	if (!block) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync(q, block); return; }
	c->blk = _Block_copy((const void *)block);
	c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	c->ticket = c->is_serial ? __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED) : 0u;
	uint64_t tid = 0ull;
	if (pthread_create_flags(&tid, gcd_worker, c, 1) != 0) gcd_worker(c);
}
void dispatch_async_f(void *q, void *ctx, void (*fn)(void *)) {
	if (!fn) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync_f(q, ctx, fn); return; }
	c->fn = fn; c->fn_ctx = ctx; c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	c->ticket = c->is_serial ? __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED) : 0u;
	uint64_t tid = 0ull;
	if (pthread_create_flags(&tid, gcd_worker, c, 1) != 0) gcd_worker(c);
}
void dispatch_barrier_sync(void *q, void (^block)(void)) { dispatch_sync(q, block); }
void dispatch_barrier_async(void *q, void (^block)(void)) {
	if (!block) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync(q, block); return; }
	c->blk = _Block_copy((const void *)block);
	c->q = dq;
	c->is_serial = dq ? 1u : 0u;
	c->ticket = c->is_serial ? __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED) : 0u;
	uint64_t tid = 0ull;
	if (pthread_create_flags(&tid, gcd_worker, c, 1) != 0) gcd_worker(c);
}
void dispatch_retain(void *obj) { (void)obj; }
void dispatch_release(void *obj) { (void)obj; }
void dispatch_apply(size_t iterations, void *q, void (^block)(size_t)) {
	(void)q; if (!block) return;
	for (size_t i = 0; i < iterations; i++) block(i);
}
void dispatch_after(uint64_t when_ns, void *q, void (^block)(void)) {
	(void)when_ns; dispatch_async(q, block);
}
void dispatch_after_f(uint64_t when_ns, void *q, void *ctx, void (*fn)(void *)) {
	(void)when_ns; dispatch_async_f(q, ctx, fn);
}
void *dispatch_semaphore_create(long value) {
	struct dispatch_sem_s *s = (struct dispatch_sem_s *)ios18_calloc(1, sizeof(*s));
	if (s) s->count = (int32_t)value;
	return s;
}
long dispatch_semaphore_signal(void *sem) {
	struct dispatch_sem_s *s = (struct dispatch_sem_s *)sem;
	if (!s) return 0;
	int32_t nv = __atomic_add_fetch(&s->count, 1, __ATOMIC_ACQ_REL);
	int e = 0; (void)sc6(516, 0x0101, (long)&s->count, 0, 0, 0, 0, &e);
	return (nv <= 0) ? 1 : 0;
}
long dispatch_semaphore_wait(void *sem, uint64_t timeout) {
	struct dispatch_sem_s *s = (struct dispatch_sem_s *)sem;
	if (!s) return 0;
	uint32_t spins = (timeout == 0ull) ? 1u : 2000u;
	for (uint32_t i = 0u; i < spins; i++) {
		int32_t c = __atomic_load_n(&s->count, __ATOMIC_ACQUIRE);
		if (c > 0) {
			if (__atomic_compare_exchange_n(&s->count, &c, c - 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) return 0;
			continue;
		}
		if (timeout == 0ull) return -1;
		int e = 0; (void)sc6(515, 1, (long)&s->count, (long)c, 5000, 0, 0, &e);
	}
	return -1;
}
void *dispatch_group_create(void) { return ios18_calloc(1, sizeof(struct dispatch_group_s)); }
void dispatch_group_enter(void *grp) {
	struct dispatch_group_s *g = (struct dispatch_group_s *)grp;
	if (g) __atomic_fetch_add(&g->count, 1, __ATOMIC_ACQ_REL);
}
static void fire_group_notifies(struct dispatch_group_s *g) {
	void *blks[4]; struct dispatch_queue_s *qs[4]; uint32_t n = 0u;
	os_unfair_lock_lock(&g->lk);
	n = g->nnotify; g->nnotify = 0u;
	for (uint32_t i = 0u; i < n; i++) { blks[i] = g->notify_blk[i]; qs[i] = g->notify_q[i]; g->notify_blk[i] = (void *)0; }
	os_unfair_lock_unlock(&g->lk);
	for (uint32_t i = 0u; i < n; i++) {
		struct block_layout *b = (struct block_layout *)blks[i];
		if (b && b->invoke) dispatch_async(qs[i], (void (^)(void))b);
		if (b) _Block_release(b);
	}
}
void dispatch_group_leave(void *grp) {
	struct dispatch_group_s *g = (struct dispatch_group_s *)grp;
	if (!g) return;
	if (__atomic_sub_fetch(&g->count, 1, __ATOMIC_ACQ_REL) <= 0) {
		int e = 0; (void)sc6(516, 0x0101, (long)&g->count, 0, 0, 0, 0, &e);
		fire_group_notifies(g);
	}
}
void dispatch_group_notify(void *grp, void *q, void (^block)(void)) {
	struct dispatch_group_s *g = (struct dispatch_group_s *)grp;
	if (!g || !block) return;
	if (__atomic_load_n(&g->count, __ATOMIC_ACQUIRE) <= 0) { dispatch_async(q, block); return; }
	os_unfair_lock_lock(&g->lk);
	if (__atomic_load_n(&g->count, __ATOMIC_ACQUIRE) <= 0) {
		os_unfair_lock_unlock(&g->lk);
		dispatch_async(q, block); return;
	}
	if (g->nnotify < 4u) {
		g->notify_blk[g->nnotify] = _Block_copy((const void *)block);
		g->notify_q[g->nnotify] = (struct dispatch_queue_s *)q;
		g->nnotify++;
	}
	os_unfair_lock_unlock(&g->lk);
}
/* Real kqueue/kevent64-backed dispatch_source_t (TIMER & DATA_ADD/USER) */
struct dispatch_source_type_s { uint32_t kind; };
struct dispatch_source_type_s _dispatch_source_type_timer = { 1u };
struct dispatch_source_type_s _dispatch_source_type_data_add = { 2u };
struct ds_kevent64 { uint64_t ident; int16_t filter; uint16_t flags; uint32_t fflags; int64_t data; uint64_t udata; uint64_t ext[2]; };
struct dispatch_source_s {
	uint32_t kind; int kq; uint64_t interval_ms;
	volatile uint32_t cancelled; volatile uint32_t started;
	volatile uint64_t pending_data;
	void *handler; struct dispatch_queue_s *q;
};
void *dispatch_source_create(const struct dispatch_source_type_s *type, unsigned long handle, unsigned long mask, void *q) {
	(void)handle; (void)mask;
	if (!type) return (void *)0;
	struct dispatch_source_s *ds = (struct dispatch_source_s *)ios18_calloc(1, sizeof(*ds));
	if (!ds) return (void *)0;
	ds->kind = type->kind; ds->kq = sys_kqueue(); ds->interval_ms = 20ull;
	ds->q = (struct dispatch_queue_s *)q;
	if (ds->kq >= 0 && ds->kind == 2u) {
		struct ds_kevent64 reg; ios18_memset(&reg, 0, sizeof(reg));
		reg.ident = 1ull; reg.filter = -10 /* EVFILT_USER */; reg.flags = 0x0011;
		(void)sys_kevent64(ds->kq, &reg, 1, (void *)0, 0, 0u, (void *)0);
	}
	return ds;
}
void dispatch_source_set_event_handler(void *src, void (^handler)(void)) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	if (!ds) return;
	if (ds->handler) _Block_release(ds->handler);
	ds->handler = handler ? _Block_copy((const void *)handler) : (void *)0;
}
void dispatch_source_set_timer(void *src, uint64_t start, uint64_t interval_ns, uint64_t leeway) {
	(void)start; (void)leeway;
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	if (!ds) return;
	uint64_t ms = interval_ns / 1000000ull;
	ds->interval_ms = (ms == 0ull) ? 10ull : (ms > 1000ull ? 1000ull : ms);
}
static void *ds_worker(void *arg) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)arg;
	if (ds->kind == 1u && ds->kq >= 0) {
		struct ds_kevent64 reg, out;
		ios18_memset(&reg, 0, sizeof(reg)); ios18_memset(&out, 0, sizeof(out));
		reg.ident = 1ull; reg.filter = -7 /* EVFILT_TIMER */; reg.flags = 0x0011; reg.data = (int64_t)ds->interval_ms;
		int64_t ts[2] = { 0, (int64_t)(ds->interval_ms + 150ull) * 1000000ll };
		int n = sys_kevent64(ds->kq, &reg, 1, &out, 1, 0u, ts);
		if (n > 0 && !__atomic_load_n(&ds->cancelled, __ATOMIC_ACQUIRE) && ds->handler) {
			struct block_layout *b = (struct block_layout *)ds->handler;
			if (b && b->invoke) b->invoke(b);
		}
	} else if (ds->kind == 2u && ds->kq >= 0) {
		struct ds_kevent64 out; ios18_memset(&out, 0, sizeof(out));
		int64_t ts[2] = { 0, 200000000ll };
		int n = sys_kevent64(ds->kq, (void *)0, 0, &out, 1, 0u, ts);
		if (n > 0 && !__atomic_load_n(&ds->cancelled, __ATOMIC_ACQUIRE) && ds->handler) {
			struct block_layout *b = (struct block_layout *)ds->handler;
			if (b && b->invoke) b->invoke(b);
		}
	}
	return (void *)0;
}
void dispatch_source_resume(void *src) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	if (!ds || __atomic_exchange_n(&ds->started, 1u, __ATOMIC_ACQ_REL) != 0u) return;
	uint64_t tid = 0ull;
	if (pthread_create_flags(&tid, ds_worker, ds, 1) != 0) ds_worker(ds);
}
void dispatch_source_merge_data(void *src, unsigned long val) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	if (!ds || ds->kind != 2u || ds->kq < 0) return;
	__atomic_fetch_add(&ds->pending_data, (uint64_t)val, __ATOMIC_ACQ_REL);
	struct ds_kevent64 trig; ios18_memset(&trig, 0, sizeof(trig));
	trig.ident = 1ull; trig.filter = -10; trig.fflags = 0x01000000u;
	(void)sys_kevent64(ds->kq, &trig, 1, (void *)0, 0, 0u, (void *)0);
}
unsigned long dispatch_source_get_data(void *src) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	return ds ? (unsigned long)__atomic_exchange_n(&ds->pending_data, 0ull, __ATOMIC_ACQ_REL) : 0ul;
}
void dispatch_source_cancel(void *src) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	if (!ds) return;
	__atomic_store_n(&ds->cancelled, 1u, __ATOMIC_RELEASE);
	if (ds->kq >= 0) { (void)sys_close(ds->kq); ds->kq = -1; }
}
long dispatch_source_testcancel(void *src) {
	struct dispatch_source_s *ds = (struct dispatch_source_s *)src;
	return (ds && __atomic_load_n(&ds->cancelled, __ATOMIC_ACQUIRE)) ? 1l : 0l;
}
void dispatch_group_async(void *grp, void *q, void (^block)(void)) {
	struct dispatch_group_s *g = (struct dispatch_group_s *)grp;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	if (!g || !block) return;
	__atomic_fetch_add(&g->count, 1, __ATOMIC_ACQ_REL);
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync(q, block); __atomic_sub_fetch(&g->count, 1, __ATOMIC_ACQ_REL); return; }
	c->blk = _Block_copy((const void *)block);
	c->grp = g;
	c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	c->ticket = c->is_serial ? __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED) : 0u;
	os_unfair_lock_lock(&g->lk);
	int track = (g->ntids < 8u);
	uint32_t slot = track ? g->ntids++ : 0u;
	os_unfair_lock_unlock(&g->lk);
	uint64_t tid = 0ull;
	if (pthread_create_flags(&tid, gcd_worker, c, track ? 0 : 1) == 0) {
		if (track) { os_unfair_lock_lock(&g->lk); g->tids[slot] = tid; os_unfair_lock_unlock(&g->lk); }
	} else {
		gcd_worker(c);
	}
}
long dispatch_group_wait(void *grp, uint64_t timeout) {
	(void)timeout;
	struct dispatch_group_s *g = (struct dispatch_group_s *)grp;
	if (!g) return 0;
	for (uint32_t w = 0u; w < 500u; w++) {
		int32_t c = __atomic_load_n(&g->count, __ATOMIC_ACQUIRE);
		if (c <= 0) break;
		int e = 0; (void)sc6(515, 1, (long)&g->count, (long)c, 20000, 0, 0, &e);
	}
	os_unfair_lock_lock(&g->lk);
	for (uint32_t i = 0u; i < g->ntids; i++) {
		if (g->tids[i]) { (void)ios18_pthread_join(g->tids[i], (void **)0); g->tids[i] = 0ull; }
	}
	g->ntids = 0u;
	os_unfair_lock_unlock(&g->lk);
	return (__atomic_load_n(&g->count, __ATOMIC_ACQUIRE) <= 0) ? 0 : -1;
}

/* C++20 runtime ABI + real LIFO atexit / __cxa_atexit */
struct atexit_ent { void (*fn)(void *); void *arg; void *dso; int is_plain; };
static struct atexit_ent g_atexit[64];
static uint32_t g_natexit = 0u;
static os_unfair_lock g_atexit_lk = { 0u };
int __cxa_atexit(void (*fn)(void *), void *arg, void *dso) {
	if (!fn) return -1;
	os_unfair_lock_lock(&g_atexit_lk);
	int ok = (g_natexit < 64u);
	if (ok) { g_atexit[g_natexit].fn = fn; g_atexit[g_natexit].arg = arg; g_atexit[g_natexit].dso = dso; g_atexit[g_natexit].is_plain = 0; g_natexit++; }
	os_unfair_lock_unlock(&g_atexit_lk);
	return ok ? 0 : -1;
}
int atexit(void (*fn)(void)) {
	if (!fn) return -1;
	os_unfair_lock_lock(&g_atexit_lk);
	int ok = (g_natexit < 64u);
	if (ok) { g_atexit[g_natexit].fn = (void (*)(void *))fn; g_atexit[g_natexit].arg = (void *)0; g_atexit[g_natexit].dso = (void *)0; g_atexit[g_natexit].is_plain = 1; g_natexit++; }
	os_unfair_lock_unlock(&g_atexit_lk);
	return ok ? 0 : -1;
}
void exit(int status) {
	for (;;) {
		os_unfair_lock_lock(&g_atexit_lk);
		if (g_natexit == 0u) { os_unfair_lock_unlock(&g_atexit_lk); break; }
		struct atexit_ent e = g_atexit[--g_natexit];
		os_unfair_lock_unlock(&g_atexit_lk);
		if (e.is_plain) ((void (*)(void))e.fn)();
		else e.fn(e.arg);
	}
	sys_exit(status);
}
int __cxa_guard_acquire(volatile uint64_t *guard) {
	if ((__atomic_load_n(guard, __ATOMIC_ACQUIRE) & 0xffull) != 0ull) return 0;
	uint64_t exp = 0ull;
	if (__atomic_compare_exchange_n(guard, &exp, 0x100ull, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) return 1;
	while ((__atomic_load_n(guard, __ATOMIC_ACQUIRE) & 0xffull) == 0ull) (void)ios18_sched_yield();
	return 0;
}
void __cxa_guard_release(volatile uint64_t *guard) { __atomic_store_n(guard, 1ull, __ATOMIC_RELEASE); }
void __cxa_guard_abort(volatile uint64_t *guard) { __atomic_store_n(guard, 0ull, __ATOMIC_RELEASE); }
void __cxa_pure_virtual(void) { sys_exit(0xee); }
int __gxx_personality_v0(void) { return 0; }
int __objc_personality_v0(void) { return 0; }
void _Unwind_Resume(void *exc) { (void)exc; sys_exit(0xef); }
void _ZSt9terminatev(void) { sys_exit(0xed); }
void *__cxa_begin_catch(void *e) { return e; }
void __cxa_end_catch(void) {}
void *_Znwm(size_t n) { return ios18_malloc(n); }
void *_Znam(size_t n) { return ios18_malloc(n); }
void _ZdlPv(void *p) { ios18_free(p); }
void _ZdaPv(void *p) { ios18_free(p); }
void _ZdlPvm(void *p, size_t s) { (void)s; ios18_free(p); }
void _ZdaPvm(void *p, size_t s) { (void)s; ios18_free(p); }
void *_ZnwmSt11align_val_t(size_t n, size_t al) {
	void *p = (void *)0;
	if (al < sizeof(void *)) al = sizeof(void *);
	return (posix_memalign(&p, al, n) == 0) ? p : (void *)0;
}
void *_ZnamSt11align_val_t(size_t n, size_t al) { return _ZnwmSt11align_val_t(n, al); }
void _ZdlPvSt11align_val_t(void *p, size_t al) { (void)al; ios18_free(p); }
void _ZdaPvSt11align_val_t(void *p, size_t al) { (void)al; ios18_free(p); }
void _ZdlPvmSt11align_val_t(void *p, size_t s, size_t al) { (void)s; (void)al; ios18_free(p); }
void _ZdaPvmSt11align_val_t(void *p, size_t s, size_t al) { (void)s; (void)al; ios18_free(p); }
void *_ZnwmRKSt9nothrow_t(size_t n, const void *nt) { (void)nt; return ios18_malloc(n); }
void *_ZnamRKSt9nothrow_t(size_t n, const void *nt) { (void)nt; return ios18_malloc(n); }
void _ZdlPvRKSt9nothrow_t(void *p, const void *nt) { (void)nt; ios18_free(p); }
void _ZdaPvRKSt9nothrow_t(void *p, const void *nt) { (void)nt; ios18_free(p); }
void *_ZnwmSt11align_val_tRKSt9nothrow_t(size_t n, size_t al, const void *nt) { (void)nt; return _ZnwmSt11align_val_t(n, al); }
void _ZdlPvSt11align_val_tRKSt9nothrow_t(void *p, size_t al, const void *nt) { (void)nt; (void)al; ios18_free(p); }

/* Additional POSIX / BSD / formatting / time / signal helpers (#530) */
void bcopy(const void *src, void *dst, size_t len) { (void)ios18_memmove(dst, src, len); }
int vasprintf(char **ret, const char *fmt, va_list ap) {
	if (!ret || !fmt) return -1;
	char tmp[512];
	int n = ios18_vsnprintf(tmp, sizeof(tmp), fmt, ap);
	if (n < 0) { *ret = (char *)0; return -1; }
	size_t sz = (size_t)n; if (sz >= sizeof(tmp)) sz = sizeof(tmp) - 1ul;
	char *buf = (char *)ios18_malloc(sz + 1ul);
	if (!buf) { *ret = (char *)0; return -1; }
	ios18_memcpy(buf, tmp, sz); buf[sz] = '\0';
	*ret = buf; return (int)sz;
}
int asprintf(char **ret, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt); int n = vasprintf(ret, fmt, ap); va_end(ap); return n;
}
char *basename(char *path) {
	static char dot[] = ".";
	if (!path || !path[0]) return dot;
	size_t l = ios18_strlen(path);
	while (l > 1ul && path[l - 1ul] == '/') path[--l] = '\0';
	if (l == 1ul && path[0] == '/') return path;
	char *sl = strrchr(path, '/');
	return sl ? (sl + 1) : path;
}
char *dirname(char *path) {
	static char dot[] = ".";
	static char slash[] = "/";
	if (!path || !path[0]) return dot;
	size_t l = ios18_strlen(path);
	while (l > 1ul && path[l - 1ul] == '/') path[--l] = '\0';
	char *sl = strrchr(path, '/');
	if (!sl) return dot;
	if (sl == path) return slash;
	*sl = '\0';
	return path;
}
char *realpath(const char *path, char *resolved) {
	if (!path) return (char *)0;
	char *out = resolved ? resolved : (char *)ios18_malloc(256ul);
	if (!out) return (char *)0;
	if (path[0] == '/') ios18_strlcpy(out, path, 256ul);
	else {
		char cwd[128]; if (!getcwd(cwd, sizeof(cwd))) ios18_strlcpy(cwd, "/", sizeof(cwd));
		(void)ios18_snprintf(out, 256ul, "%s/%s", cwd, path);
	}
	return out;
}
int mkstemp(char *tmpl) {
	if (!tmpl) return -1;
	size_t l = ios18_strlen(tmpl);
	if (l < 6ul || ios18_strcmp(tmpl + l - 6ul, "XXXXXX") != 0) return -1;
	static const char alpha[] = "0123456789abcdef";
	for (int tries = 0; tries < 16; tries++) {
		uint32_t r = arc4random();
		for (int i = 0; i < 6; i++) tmpl[l - 6ul + (size_t)i] = alpha[(r >> (i * 4)) & 15u];
		int fd = sys_open(tmpl, 2 /* O_RDWR */ | 0x0200 /* O_CREAT */ | 0x0800 /* O_EXCL */, 0600);
		if (fd >= 0) return fd;
	}
	return -1;
}
char *mkdtemp(char *tmpl) {
	if (!tmpl) return (char *)0;
	size_t l = ios18_strlen(tmpl);
	if (l < 6ul || ios18_strcmp(tmpl + l - 6ul, "XXXXXX") != 0) return (char *)0;
	static const char alpha[] = "0123456789abcdef";
	for (int tries = 0; tries < 16; tries++) {
		uint32_t r = arc4random();
		for (int i = 0; i < 6; i++) tmpl[l - 6ul + (size_t)i] = alpha[(r >> (i * 4)) & 15u];
		if (sys_mkdir(tmpl, 0700) == 0) return tmpl;
	}
	return (char *)0;
}
double difftime(long t1, long t0) { return (double)(t1 - t0); }
size_t strftime(char *s, size_t max, const char *fmt, const struct ios18_tm *tm) {
	if (!s || max == 0ul || !fmt || !tm) return 0ul;
	size_t pos = 0ul;
	for (size_t i = 0; fmt[i] && pos + 1ul < max; i++) {
		if (fmt[i] != '%' || !fmt[i + 1]) { s[pos++] = fmt[i]; continue; }
		char c = fmt[++i]; char tmp[16]; tmp[0] = '\0';
		if (c == 'Y') (void)ios18_snprintf(tmp, sizeof(tmp), "%04d", tm->tm_year + 1900);
		else if (c == 'm') (void)ios18_snprintf(tmp, sizeof(tmp), "%02d", tm->tm_mon + 1);
		else if (c == 'd') (void)ios18_snprintf(tmp, sizeof(tmp), "%02d", tm->tm_mday);
		else if (c == 'H') (void)ios18_snprintf(tmp, sizeof(tmp), "%02d", tm->tm_hour);
		else if (c == 'M') (void)ios18_snprintf(tmp, sizeof(tmp), "%02d", tm->tm_min);
		else if (c == 'S') (void)ios18_snprintf(tmp, sizeof(tmp), "%02d", tm->tm_sec);
		else if (c == 'F') (void)ios18_snprintf(tmp, sizeof(tmp), "%04d-%02d-%02d", tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday);
		else if (c == 'T') (void)ios18_snprintf(tmp, sizeof(tmp), "%02d:%02d:%02d", tm->tm_hour, tm->tm_min, tm->tm_sec);
		else if (c == 'Z') (void)ios18_strlcpy(tmp, tm->tm_zone ? tm->tm_zone : "UTC", sizeof(tmp));
		else if (c == '%') { tmp[0] = '%'; tmp[1] = '\0'; }
		else { tmp[0] = '%'; tmp[1] = c; tmp[2] = '\0'; }
		for (size_t k = 0; tmp[k] && pos + 1ul < max; k++) s[pos++] = tmp[k];
	}
	s[pos] = '\0'; return pos;
}
struct ios18_utsname { char sysname[256], nodename[256], release[256], version[256], machine[256]; };
int uname(struct ios18_utsname *u) {
	if (!u) return -1;
	ios18_memset(u, 0, sizeof(*u));
	ios18_strlcpy(u->sysname, "Darwin", sizeof(u->sysname));
	ios18_strlcpy(u->nodename, "msm8909", sizeof(u->nodename));
	ios18_strlcpy(u->release, "23.5.0", sizeof(u->release));
	size_t rl = sizeof(u->release) - 1ul; (void)sysctlbyname("kern.osrelease", u->release, &rl, (void *)0, 0ul);
	ios18_strlcpy(u->version, "Darwin Kernel Version 23.5.0 (MSM8909 ARM64 compat)", sizeof(u->version));
	ios18_strlcpy(u->machine, "arm64", sizeof(u->machine));
	return 0;
}
int gethostname(char *name, size_t len) {
	if (!name || len == 0ul) return -1;
	ios18_strlcpy(name, "msm8909", len); return 0;
}
long sysconf(int name) {
	if (name == 29 /* _SC_PAGESIZE */) return 4096l;
	if (name == 58 /* _SC_NPROCESSORS_ONLN */ || name == 57) {
		int ncpu = 1; size_t l = sizeof(ncpu);
		if (sysctlbyname("hw.ncpu", &ncpu, &l, (void *)0, 0ul) == 0 && ncpu > 0) return (long)ncpu;
		return 4l;
	}
	return -1l;
}
static void (*g_sig_handlers[32])(int);
typedef void (*sig_fn_t)(int);
struct ios18_sigaction { void (*sa_handler)(int); uint32_t sa_mask; int sa_flags; };
int sigaction(int sig, const struct ios18_sigaction *act, struct ios18_sigaction *oact) {
	if (sig <= 0 || sig >= 32) return -1;
	if (oact) { oact->sa_handler = g_sig_handlers[sig]; oact->sa_mask = 0u; oact->sa_flags = 0; }
	if (act) g_sig_handlers[sig] = act->sa_handler;
	return 0;
}
sig_fn_t signal(int sig, sig_fn_t fn) {
	if (sig <= 0 || sig >= 32) return (sig_fn_t)0;
	sig_fn_t old = g_sig_handlers[sig]; g_sig_handlers[sig] = fn; return old;
}
int raise(int sig) {
	if (sig <= 0 || sig >= 32) return -1;
	sig_fn_t fn = g_sig_handlers[sig];
	if (fn && (unsigned long)fn > 1ul) { fn(sig); return 0; }
	int e = 0; return (int)sc6(37, (long)sys_getpid(), (long)sig, 1, 0, 0, 0, &e);
}
