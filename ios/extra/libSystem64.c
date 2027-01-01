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

static void sn_emit(char *out, size_t cap, size_t *pos, char c) { if (out && *pos + 1 < cap) out[*pos] = c; (*pos)++; }
static void sn_u64_ex(char *out, size_t cap, size_t *pos, uint64_t v, unsigned base, int upper, int width, char pad, int left, const char *pfx) {
	char tmp[32]; int n = 0;
	const char *digs = upper ? "0123456789ABCDEF" : "0123456789abcdef";
	if (v == 0) tmp[n++] = '0';
	while (v > 0 && n < 32) { tmp[n++] = digs[v % base]; v /= base; }
	int plen = pfx ? (int)ios18_strlen(pfx) : 0;
	int tot = n + plen;
	if (!left && pad == ' ') { while (tot < width) { sn_emit(out, cap, pos, ' '); tot++; } }
	for (int i = 0; i < plen; i++) sn_emit(out, cap, pos, pfx[i]);
	if (!left && pad == '0') { while (tot < width) { sn_emit(out, cap, pos, '0'); tot++; } }
	while (n > 0) sn_emit(out, cap, pos, tmp[--n]);
	if (left) { while (tot < width) { sn_emit(out, cap, pos, ' '); tot++; } }
}
static void sn_f64(char *out, size_t cap, size_t *pos, double v, int prec, int width, char pad, int left, int plus_sign, int space_sign) {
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
	char signc = neg ? '-' : (plus_sign ? '+' : (space_sign ? ' ' : '\0'));
	int tot = n + (signc ? 1 : 0);
	if (!left && pad == ' ') { while (tot < width) { sn_emit(out, cap, pos, ' '); tot++; } }
	if (signc) sn_emit(out, cap, pos, signc);
	if (!left && pad == '0') { while (tot < width) { sn_emit(out, cap, pos, '0'); tot++; } }
	while (n > 0) sn_emit(out, cap, pos, tmp[--n]);
	if (left) { while (tot < width) { sn_emit(out, cap, pos, ' '); tot++; } }
}
int ios18_vsnprintf(char *out, size_t cap, const char *fmt, va_list ap) {
	size_t pos = 0;
	for (const char *p = fmt; *p; p++) {
		if (*p != '%') { sn_emit(out, cap, &pos, *p); continue; }
		p++; char pad = ' '; int left = 0, alt = 0, plus = 0, spc = 0, width = 0, prec = -1, is_long = 0;
		for (;;) {
			if (*p == '-') { left = 1; p++; }
			else if (*p == '0') { pad = '0'; p++; }
			else if (*p == '#') { alt = 1; p++; }
			else if (*p == '+') { plus = 1; p++; }
			else if (*p == ' ') { spc = 1; p++; }
			else break;
		}
		if (left) pad = ' ';
		if (*p == '*') { width = va_arg(ap, int); if (width < 0) { left = 1; width = -width; pad = ' '; } p++; }
		else while (*p >= '0' && *p <= '9') { width = width * 10 + (*p - '0'); p++; }
		if (*p == '.') {
			p++; prec = 0;
			if (*p == '*') { prec = va_arg(ap, int); if (prec < 0) prec = -1; p++; }
			else while (*p >= '0' && *p <= '9') { prec = prec * 10 + (*p - '0'); p++; }
		}
		while (*p == 'l' || *p == 'z' || *p == 't' || *p == 'j' || *p == 'h') {
			if (*p == 'l' || *p == 'z' || *p == 't' || *p == 'j') is_long++;
			p++;
		}
		if (!*p) break;
		if (*p == 's') {
			const char *s = va_arg(ap, const char *); if (!s) s = "(null)";
			size_t sl = ios18_strlen(s);
			if (prec >= 0 && (size_t)prec < sl) sl = (size_t)prec;
			if (!left) { while ((int)sl < width) { sn_emit(out, cap, &pos, ' '); width--; } }
			for (size_t i = 0; i < sl; i++) sn_emit(out, cap, &pos, s[i]);
			if (left) { while ((int)sl < width) { sn_emit(out, cap, &pos, ' '); width--; } }
		} else if (*p == 'd' || *p == 'i') {
			int64_t v = is_long ? va_arg(ap, int64_t) : (int64_t)va_arg(ap, int);
			const char *pfx = (v < 0) ? "-" : (plus ? "+" : (spc ? " " : ""));
			uint64_t uv = (v < 0) ? (0ull - (uint64_t)v) : (uint64_t)v;
			sn_u64_ex(out, cap, &pos, uv, 10u, 0, width, pad, left, pfx);
		} else if (*p == 'u') {
			sn_u64_ex(out, cap, &pos, is_long ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int), 10u, 0, width, pad, left, "");
		} else if (*p == 'o') {
			uint64_t v = is_long ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int);
			sn_u64_ex(out, cap, &pos, v, 8u, 0, width, pad, left, (alt && v != 0ull) ? "0" : "");
		} else if (*p == 'x' || *p == 'X' || *p == 'p') {
			int up = (*p == 'X');
			uint64_t v = (is_long || *p == 'p') ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int);
			const char *pfx = (*p == 'p' || (alt && v != 0ull)) ? (up ? "0X" : "0x") : "";
			sn_u64_ex(out, cap, &pos, v, 16u, up, width, pad, left, pfx);
		} else if (*p == 'f' || *p == 'F' || *p == 'g' || *p == 'G' || *p == 'e' || *p == 'E') {
			double dv = va_arg(ap, double);
			if ((*p == 'e' || *p == 'E') && dv != 0.0 && dv == dv) {
				int neg = (dv < 0.0); if (neg) dv = -dv;
				int exp10 = 0;
				while (dv >= 10.0 && exp10 < 308) { dv *= 0.1; exp10++; }
				while (dv < 1.0 && exp10 > -308) { dv *= 10.0; exp10--; }
				sn_f64(out, cap, &pos, neg ? -dv : dv, (prec < 0) ? 6 : prec, 0, ' ', 0, plus, spc);
				sn_emit(out, cap, &pos, (*p == 'E') ? 'E' : 'e');
				sn_emit(out, cap, &pos, (exp10 < 0) ? '-' : '+');
				if (exp10 < 0) exp10 = -exp10;
				sn_u64_ex(out, cap, &pos, (uint64_t)exp10, 10u, 0, 2, '0', 0, "");
			} else if (*p == 'g' || *p == 'G') {
				int gprec = (prec < 0) ? 6 : (prec == 0 ? 1 : prec);
				if (dv != dv) { const char *ns = "nan"; while (*ns) sn_emit(out, cap, &pos, *ns++); }
				else if (dv == 0.0) {
					if (plus) sn_emit(out, cap, &pos, '+'); else if (spc) sn_emit(out, cap, &pos, ' ');
					sn_emit(out, cap, &pos, '0');
				} else {
					double av = dv < 0.0 ? -dv : dv;
					if (av > 1e308) { if (dv < 0.0) sn_emit(out, cap, &pos, '-'); const char *ns = "inf"; while (*ns) sn_emit(out, cap, &pos, *ns++); }
					else {
						int exp10 = 0; double m = av;
						while (m >= 10.0 && exp10 < 308) { m *= 0.1; exp10++; }
						while (m < 1.0 && exp10 > -308) { m *= 10.0; exp10--; }
						int use_e = (exp10 < -4 || exp10 >= gprec);
						char tb[64]; size_t tp = 0;
						if (use_e) {
							int fp = gprec - 1; if (fp > 9) fp = 9;
							sn_f64(tb, sizeof(tb), &tp, dv < 0.0 ? -m : m, fp, 0, ' ', 0, plus, spc);
							if (!alt) { while (tp > 0 && tb[tp - 1] == '0') tp--; if (tp > 0 && tb[tp - 1] == '.') tp--; }
							sn_emit(tb, sizeof(tb), &tp, (*p == 'G') ? 'E' : 'e');
							sn_emit(tb, sizeof(tb), &tp, (exp10 < 0) ? '-' : '+');
							int ae = exp10 < 0 ? -exp10 : exp10;
							sn_u64_ex(tb, sizeof(tb), &tp, (uint64_t)ae, 10u, 0, 2, '0', 0, "");
						} else {
							int fp = gprec - (exp10 + 1); if (fp < 0) fp = 0; if (fp > 9) fp = 9;
							sn_f64(tb, sizeof(tb), &tp, dv, fp, 0, ' ', 0, plus, spc);
							if (!alt && fp > 0) { while (tp > 0 && tb[tp - 1] == '0') tp--; if (tp > 0 && tb[tp - 1] == '.') tp--; }
						}
						if (!left) { while ((int)tp < width) { sn_emit(out, cap, &pos, pad); width--; } }
						for (size_t gi = 0; gi < tp; gi++) sn_emit(out, cap, &pos, tb[gi]);
						if (left) { while ((int)tp < width) { sn_emit(out, cap, &pos, ' '); width--; } }
					}
				}
			} else {
				sn_f64(out, cap, &pos, dv, prec, width, pad, left, plus, spc);
			}
		} else if (*p == 'c') sn_emit(out, cap, &pos, (char)va_arg(ap, int));
		else if (*p == '%') sn_emit(out, cap, &pos, '%');
	}
	if (out && cap > 0) out[(pos < cap) ? pos : (cap - 1)] = '\0';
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
	uint8_t unget_c[4];
} FILE;
static FILE g_files[16];
static FILE g_std_in = { 0, 1, 0, 0, 0, { 0, 0, 0, 0 } };
static FILE g_std_out = { 1, 1, 0, 0, 0, { 0, 0, 0, 0 } };
static FILE g_std_err = { 2, 1, 0, 0, 0, { 0, 0, 0, 0 } };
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
	while (fp->unget_v > 0u && got < want) { dst[got++] = fp->unget_c[--fp->unget_v]; }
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
typedef void (*ios18_add_image_cb_t)(const void *mh, long slide);
static ios18_add_image_cb_t g_add_image_cbs[16];
static uint32_t g_n_add_image_cbs = 0u;
static os_unfair_lock g_dyld_cb_lk = { 0u };
void _dyld_register_func_for_add_image(ios18_add_image_cb_t func) {
	if (!func) return;
	os_unfair_lock_lock(&g_dyld_cb_lk);
	int dup = 0;
	for (uint32_t i = 0u; i < g_n_add_image_cbs; i++) if (g_add_image_cbs[i] == func) { dup = 1; break; }
	if (!dup && g_n_add_image_cbs < 16u) g_add_image_cbs[g_n_add_image_cbs++] = func;
	os_unfair_lock_unlock(&g_dyld_cb_lk);
	uint32_t n = ios18_dyld_image_count();
	for (uint32_t i = 0u; i < n; i++) {
		const void *mh = ios18_dyld_get_image_header(i);
		if (mh) func(mh, _dyld_get_image_vmaddr_slide(i));
	}
}
void *ios18_dlopen(const char *path, int mode) {
	int err = 0;
	uint32_t before = ios18_dyld_image_count();
	long h = sc6(A64_HC_DLOPEN, (long)path, (long)mode, 0, 0, 0, 0, &err);
	if (h == 0) { ios18_strlcpy(g_dl_err, "dlopen: image not found", sizeof(g_dl_err)); g_dl_err_set = 1; }
	else if (h > 0) {
		uint32_t after = ios18_dyld_image_count();
		if (g_objc_notify_fn) {
			for (uint32_t i = before; i < after; i++) g_objc_notify_fn(ios18_dyld_get_image_header(i));
		}
		ios18_add_image_cb_t cbs[16]; uint32_t ncb = 0u;
		os_unfair_lock_lock(&g_dyld_cb_lk);
		ncb = g_n_add_image_cbs;
		for (uint32_t k = 0u; k < ncb; k++) cbs[k] = g_add_image_cbs[k];
		os_unfair_lock_unlock(&g_dyld_cb_lk);
		for (uint32_t i = before; i < after; i++) {
			const void *mh = ios18_dyld_get_image_header(i);
			long sl = _dyld_get_image_vmaddr_slide(i);
			if (mh) for (uint32_t k = 0u; k < ncb; k++) cbs[k](mh, sl);
		}
	}
	return (void *)h;
}
__attribute__((noinline)) static void *ios18_dlsym_pc(void *handle, const char *sym, void *caller) {
	int e = 0;
	void *p = (void *)sc6(A64_HC_DLSYM, (long)handle, (long)sym, (long)caller, 0, 0, 0, &e);
	if (!p) { ios18_strlcpy(g_dl_err, "dlsym: symbol not found", sizeof(g_dl_err)); g_dl_err_set = 1; }
	return p;
}
__attribute__((noinline)) void *ios18_dlsym(void *handle, const char *sym) {
	return ios18_dlsym_pc(handle, sym, __builtin_return_address(0));
}
const char *ios18_dlerror(void) {
	if (!g_dl_err_set) return (const char *)0;
	g_dl_err_set = 0;
	return g_dl_err;
}
int ios18_dlclose(void *handle) { int e = 0; return (int)sc6(A64_HC_DLCLOSE, (long)handle, 0, 0, 0, 0, 0, &e); }
int ios18_dladdr(const void *addr, Dl_info *info) { int e = 0; return (int)sc6(A64_HC_DLADDR, (long)addr, (long)info, 0, 0, 0, 0, &e); }
/* Standard unprefixed Apple/POSIX dynamic-linker exports (#540) */
void *dlopen(const char *path, int mode) { return ios18_dlopen(path, mode); }
__attribute__((noinline)) void *dlsym(void *handle, const char *sym) { return ios18_dlsym_pc(handle, sym, __builtin_return_address(0)); }
int dlclose(void *handle) { return ios18_dlclose(handle); }
int dladdr(const void *addr, Dl_info *info) { return ios18_dladdr(addr, info); }
const char *dlerror(void) { return ios18_dlerror(); }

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
uint64_t clock_gettime_nsec_np(int clk_id) {
	int64_t ts[2] = { 0, 0 };
	if (sys_clock_gettime(clk_id, ts) != 0) return 0ull;
	return (uint64_t)ts[0] * 1000000000ull + (uint64_t)ts[1];
}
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
	__atomic_store_n(&tcb->tid, (uint64_t)tid, __ATOMIC_RELEASE);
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
uint64_t ios18_pthread_self(void) { return __atomic_load_n(&cur_tcb()->tid, __ATOMIC_ACQUIRE); }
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
	struct block_desc *desc = src->descriptor ? (struct block_desc *)((uint64_t)src->descriptor & 0x0000007fffffffffull) : (struct block_desc *)0;
	size_t sz = desc ? desc->size : sizeof(*src);
	struct block_layout *dst = (struct block_layout *)ios18_malloc(sz);
	if (!dst) return (void *)0;
	ios18_memcpy(dst, src, sz);
	dst->isa = _NSConcreteMallocBlock;
	dst->flags = (src->flags & ~0xffff) | (1 << 24) | 2;
#if defined(__aarch64__)
	{
		uint64_t inv = (uint64_t)src->invoke;
		if ((inv >> 48) != 0ull) {
			uint64_t sslot = (uint64_t)&src->invoke;
			uint64_t dslot = (uint64_t)&dst->invoke;
			__asm__ volatile(
				".arch armv8.3-a\n\t"
				"autia %0, %1\n\t"
				: "+r"(inv) : "r"(sslot)
			);
			if (((inv >> 53) & 3ull) == 0ull) {
				__asm__ volatile(
					".arch armv8.3-a\n\t"
					"pacia %0, %1\n\t"
					: "+r"(inv) : "r"(dslot)
				);
				dst->invoke = (void (*)(void *))inv;
			}
		}
	}
#endif
	if ((src->flags & (1 << 25)) && desc && desc->copy) {
		void (*cfn)(void *, void *) = (void (*)(void *, void *))((uint64_t)desc->copy & 0x0000007fffffffffull);
		cfn(dst, src);
	}
	return dst;
}
void _Block_release(const void *arg) {
	struct block_layout *b = (struct block_layout *)arg;
	if (!b || (b->flags & (1 << 28)) || !(b->flags & (1 << 24))) return;
	int32_t oldf = __atomic_fetch_sub(&b->flags, 2, __ATOMIC_ACQ_REL);
	if ((oldf & 0xfffe) <= 2) {
		struct block_desc *desc = b->descriptor ? (struct block_desc *)((uint64_t)b->descriptor & 0x0000007fffffffffull) : (struct block_desc *)0;
		if ((b->flags & (1 << 25)) && desc && desc->dispose) {
			void (*dfn)(void *) = (void (*)(void *))((uint64_t)desc->dispose & 0x0000007fffffffffull);
			dfn(b);
		}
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
	if (g_q_tls_key) (void)ios18_pthread_setspecific(g_q_tls_key, (void *)0);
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
static int gcd_spawn_ctx(struct gcd_ctx *c, int detached, uint64_t *tid_out) {
	struct dispatch_queue_s *dq = c->q;
	void *cur_q = g_q_tls_key ? ios18_pthread_getspecific(g_q_tls_key) : (void *)0;
	int same_serial = (c->is_serial && dq && cur_q == (void *)dq);
	uint64_t tid = 0ull;
	if (!same_serial && c->is_serial && dq) c->ticket = __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED);
	for (int tries = 0; tries < 24; tries++) {
		if (same_serial && c->is_serial && dq) {
			c->ticket = __atomic_fetch_add(&dq->next_ticket, 1u, __ATOMIC_RELAXED);
			same_serial = 0;
		}
		if (pthread_create_flags(&tid, gcd_worker, c, detached) == 0) {
			if (tid_out) *tid_out = tid;
			return 0;
		}
		(void)usleep(1000u);
	}
	if (dq && cur_q == (void *)dq && c->is_serial) c->is_serial = 0u;
	void *saved_q = cur_q;
	gcd_worker(c);
	if (g_q_tls_key) (void)ios18_pthread_setspecific(g_q_tls_key, saved_q);
	return -1;
}
uint64_t dispatch_time(uint64_t when, int64_t delta) {
	if (when == ~0ull) return ~0ull;
	uint64_t base = (when == 0ull) ? clock_gettime_nsec_np(6) : when;
	if (delta < 0) {
		uint64_t mag = 0ull - (uint64_t)delta;
		return (mag >= base) ? 0ull : (base - mag);
	}
	if ((uint64_t)delta >= (~0ull - base)) return ~0ull - 1ull;
	return base + (uint64_t)delta;
}
uint64_t dispatch_walltime(const int64_t *when, int64_t delta) {
	uint64_t base = when ? ((uint64_t)when[0] * 1000000000ull + (uint64_t)when[1]) : clock_gettime_nsec_np(0);
	return dispatch_time(base, delta);
}
void dispatch_async(void *q, void (^block)(void)) {
	if (!block) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync(q, block); return; }
	c->blk = _Block_copy((const void *)block);
	c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	(void)gcd_spawn_ctx(c, 1, (uint64_t *)0);
}
void dispatch_async_f(void *q, void *ctx, void (*fn)(void *)) {
	if (!fn) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync_f(q, ctx, fn); return; }
	c->fn = fn; c->fn_ctx = ctx; c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	(void)gcd_spawn_ctx(c, 1, (uint64_t *)0);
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
	(void)gcd_spawn_ctx(c, 1, (uint64_t *)0);
}
void dispatch_retain(void *obj) { (void)obj; }
void dispatch_release(void *obj) { (void)obj; }
void dispatch_apply(size_t iterations, void *q, void (^block)(size_t)) {
	(void)q; if (!block) return;
	for (size_t i = 0; i < iterations; i++) block(i);
}
void dispatch_after(uint64_t when_ns, void *q, void (^block)(void)) {
	if (!block) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync(q, block); return; }
	uint64_t now = clock_gettime_nsec_np(6);
	c->delay_ns = (when_ns != 0ull && when_ns != ~0ull && when_ns > now) ? (when_ns - now) : 0ull;
	c->blk = _Block_copy((const void *)block);
	c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	(void)gcd_spawn_ctx(c, 1, (uint64_t *)0);
}
void dispatch_after_f(uint64_t when_ns, void *q, void *ctx, void (*fn)(void *)) {
	if (!fn) return;
	struct dispatch_queue_s *dq = (struct dispatch_queue_s *)q;
	struct gcd_ctx *c = (struct gcd_ctx *)ios18_calloc(1, sizeof(*c));
	if (!c) { dispatch_sync_f(q, ctx, fn); return; }
	uint64_t now = clock_gettime_nsec_np(6);
	c->delay_ns = (when_ns != 0ull && when_ns != ~0ull && when_ns > now) ? (when_ns - now) : 0ull;
	c->fn = fn; c->fn_ctx = ctx; c->q = dq;
	c->is_serial = (dq && !dq->concurrent) ? 1u : 0u;
	(void)gcd_spawn_ctx(c, 1, (uint64_t *)0);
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
	os_unfair_lock_lock(&g->lk);
	int track = (g->ntids < 8u);
	uint32_t slot = track ? g->ntids++ : 0u;
	os_unfair_lock_unlock(&g->lk);
	uint64_t tid = 0ull;
	if (gcd_spawn_ctx(c, track ? 0 : 1, &tid) == 0 && track) {
		os_unfair_lock_lock(&g->lk); g->tids[slot] = tid; os_unfair_lock_unlock(&g->lk);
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
	va_list ap2;
	__builtin_va_copy(ap2, ap);
	int n = ios18_vsnprintf((char *)0, 0ul, fmt, ap2);
	va_end(ap2);
	if (n < 0) { *ret = (char *)0; return -1; }
	size_t sz = (size_t)n;
	char *buf = (char *)ios18_malloc(sz + 1ul);
	if (!buf) { *ret = (char *)0; return -1; }
	(void)ios18_vsnprintf(buf, sz + 1ul, fmt, ap);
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

/* ==== #531: Missing Darwin POSIX / Mach / libc helpers ==== */
struct ios18_rusage {
	struct { long tv_sec; int tv_usec; int _p; } ru_utime, ru_stime;
	long ru_maxrss, ru_ixrss, ru_idrss, ru_isrss, ru_minflt, ru_majflt, ru_nswap;
	long ru_inblock, ru_oublock, ru_msgsnd, ru_msgrcv, ru_nsignals, ru_nvcsw, ru_nivcsw;
};
uint64_t thread_selfid(void) { int e = 0; return (uint64_t)sc6(372, 0, 0, 0, 0, 0, 0, &e); }
int issetugid(void) { int e = 0; return (int)sc6(327, 0, 0, 0, 0, 0, 0, &e); }
int getrusage(int who, struct ios18_rusage *ru) { int e = 0; return (int)sc6(117, (long)who, (long)ru, 0, 0, 0, 0, &e); }
int setsid(void) { int e = 0; return (int)sc6(147, 0, 0, 0, 0, 0, 0, &e); }
int getpgrp(void) { int e = 0; return (int)sc6(81, 0, 0, 0, 0, 0, 0, &e); }
int setpgid(int pid, int pgid) { int e = 0; return (int)sc6(82, (long)pid, (long)pgid, 0, 0, 0, 0, &e); }
int getpgid(int pid) { int e = 0; return (int)sc6(151, (long)pid, 0, 0, 0, 0, 0, &e); }
int getsid(int pid) { int e = 0; return (int)sc6(310, (long)pid, 0, 0, 0, 0, 0, &e); }
int chflags(const char *path, unsigned int flags) { int e = 0; return (int)sc6(34, (long)path, (long)flags, 0, 0, 0, 0, &e); }
int fchflags(int fd, unsigned int flags) { int e = 0; return (int)sc6(35, (long)fd, (long)flags, 0, 0, 0, 0, &e); }
int mkfifo(const char *path, unsigned int mode) { int e = 0; return (int)sc6(132, (long)path, (long)mode, 0, 0, 0, 0, &e); }
int clonefileat(int sfd, const char *src, int dfd, const char *dst, uint32_t flags) {
	int e = 0; return (int)sc6(462, (long)sfd, (long)src, (long)dfd, (long)dst, (long)flags, 0, &e);
}
int clonefile(const char *src, const char *dst, uint32_t flags) { return clonefileat(-2, src, -2, dst, flags); }
ssize_t getxattr(const char *path, const char *name, void *val, size_t sz, uint32_t pos, int opt) {
	int e = 0; return (ssize_t)sc6(234, (long)path, (long)name, (long)val, (long)sz, (long)pos, (long)opt, &e);
}
int setxattr(const char *path, const char *name, const void *val, size_t sz, uint32_t pos, int opt) {
	int e = 0; return (int)sc6(236, (long)path, (long)name, (long)val, (long)sz, (long)pos, (long)opt, &e);
}
int removexattr(const char *path, const char *name, int opt) {
	int e = 0; return (int)sc6(238, (long)path, (long)name, (long)opt, 0, 0, 0, &e);
}
ssize_t listxattr(const char *path, char *buf, size_t sz, int opt) {
	int e = 0; return (ssize_t)sc6(240, (long)path, (long)buf, (long)sz, (long)opt, 0, 0, &e);
}
int proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint64_t arg, void *buf, int32_t bsz) {
	int e = 0; return (int)sc6(336, (long)callnum, (long)pid, (long)flavor, (long)arg, (long)buf, (long)bsz, &e);
}
int proc_listpids(uint32_t type, uint32_t typeinfo, void *buf, int bsz) {
	return proc_info(1, (int32_t)type, typeinfo, 0ull, buf, bsz);
}
uint32_t mach_reply_port(void) { int e = 0; return (uint32_t)sc6(-26, 0, 0, 0, 0, 0, 0, &e); }
uint32_t mach_task_self(void) { int e = 0; return (uint32_t)sc6(-28, 0, 0, 0, 0, 0, 0, &e); }
uint32_t mach_thread_self(void) { int e = 0; return (uint32_t)sc6(-27, 0, 0, 0, 0, 0, 0, &e); }
uint32_t mach_host_self(void) { int e = 0; return (uint32_t)sc6(-29, 0, 0, 0, 0, 0, 0, &e); }
int pid_for_task(uint32_t task, int *pid) { int e = 0; return (int)sc6(-46, (long)task, (long)pid, 0, 0, 0, 0, &e); }
int ulock_wait2_64(uint32_t op, void *addr, uint64_t val, uint64_t tmo_ns, uint64_t val2) {
	int e = 0; return (int)sc6(544, (long)op, (long)addr, (long)val, (long)tmo_ns, (long)val2, 0, &e);
}
int strerror_r(int errnum, char *buf, size_t buflen) {
	if (!buf || buflen == 0ul) return 22;
	(void)ios18_strlcpy(buf, strerror(errnum), buflen); return 0;
}
void *memccpy(void *dst, const void *src, int c, size_t n) {
	uint8_t *d = (uint8_t *)dst; const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0ul; i < n; i++) { d[i] = s[i]; if (s[i] == (uint8_t)c) return d + i + 1ul; }
	return (void *)0;
}
uint64_t mach_absolute_time(void) { return ios18_mach_absolute_time(); }
uint64_t mach_continuous_time(void) { return ios18_mach_absolute_time(); }
int mach_timebase_info(uint32_t out[2]) { return ios18_mach_timebase_info(out); }

/* ==== #531: CommonCrypto (FIPS 180-4 SHA-256/SHA-1, RFC 1321 MD5, FIPS-197 AES-128) ==== */
static inline uint32_t cc_ror32(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }
static inline uint32_t cc_rol32(uint32_t x, uint32_t n) { return (x << n) | (x >> (32u - n)); }
static inline uint32_t cc_be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }
static inline void cc_wbe32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v; }
static inline uint32_t cc_le32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }
static inline void cc_wle32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

typedef struct { uint32_t count[2]; uint32_t hash[8]; uint8_t buf[64]; } CC_SHA256_CTX;
static const uint32_t g_sha256_k[64] = {
	0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
	0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
	0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
	0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
	0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
	0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
	0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
	0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
};
static void sha256_blk(CC_SHA256_CTX *c, const uint8_t b[64]) {
	uint32_t w[64], a = c->hash[0], bv = c->hash[1], cv = c->hash[2], d = c->hash[3];
	uint32_t e = c->hash[4], f = c->hash[5], g = c->hash[6], h = c->hash[7];
	for (int i = 0; i < 16; i++) w[i] = cc_be32(b + i * 4);
	for (int i = 16; i < 64; i++) {
		uint32_t s0 = cc_ror32(w[i - 15], 7u) ^ cc_ror32(w[i - 15], 18u) ^ (w[i - 15] >> 3);
		uint32_t s1 = cc_ror32(w[i - 2], 17u) ^ cc_ror32(w[i - 2], 19u) ^ (w[i - 2] >> 10);
		w[i] = w[i - 16] + s0 + w[i - 7] + s1;
	}
	for (int i = 0; i < 64; i++) {
		uint32_t S1 = cc_ror32(e, 6u) ^ cc_ror32(e, 11u) ^ cc_ror32(e, 25u);
		uint32_t ch = (e & f) ^ ((~e) & g);
		uint32_t t1 = h + S1 + ch + g_sha256_k[i] + w[i];
		uint32_t S0 = cc_ror32(a, 2u) ^ cc_ror32(a, 13u) ^ cc_ror32(a, 22u);
		uint32_t maj = (a & bv) ^ (a & cv) ^ (bv & cv);
		uint32_t t2 = S0 + maj;
		h = g; g = f; f = e; e = d + t1; d = cv; cv = bv; bv = a; a = t1 + t2;
	}
	c->hash[0] += a; c->hash[1] += bv; c->hash[2] += cv; c->hash[3] += d;
	c->hash[4] += e; c->hash[5] += f; c->hash[6] += g; c->hash[7] += h;
}
int CC_SHA256_Init(CC_SHA256_CTX *c) {
	if (!c) return 0;
	c->count[0] = c->count[1] = 0u;
	c->hash[0] = 0x6a09e667u; c->hash[1] = 0xbb67ae85u; c->hash[2] = 0x3c6ef372u; c->hash[3] = 0xa54ff53au;
	c->hash[4] = 0x510e527fu; c->hash[5] = 0x9b05688cu; c->hash[6] = 0x1f83d9abu; c->hash[7] = 0x5be0cd19u;
	return 1;
}
int CC_SHA256_Update(CC_SHA256_CTX *c, const void *data, uint32_t len) {
	const uint8_t *p = (const uint8_t *)data; if (!c || (!p && len)) return 0;
	uint32_t idx = c->count[0] & 63u;
	uint64_t tot = (((uint64_t)c->count[1] << 32) | c->count[0]) + len;
	c->count[0] = (uint32_t)tot; c->count[1] = (uint32_t)(tot >> 32);
	while (len > 0u) {
		uint32_t take = 64u - idx; if (take > len) take = len;
		ios18_memcpy(c->buf + idx, p, take); idx += take; p += take; len -= take;
		if (idx == 64u) { sha256_blk(c, c->buf); idx = 0u; }
	}
	return 1;
}
int CC_SHA256_Final(uint8_t md[32], CC_SHA256_CTX *c) {
	if (!md || !c) return 0;
	uint64_t bits = (((uint64_t)c->count[1] << 32) | c->count[0]) << 3;
	uint32_t idx = c->count[0] & 63u;
	c->buf[idx++] = 0x80u;
	if (idx > 56u) { ios18_memset(c->buf + idx, 0, 64u - idx); sha256_blk(c, c->buf); idx = 0u; }
	ios18_memset(c->buf + idx, 0, 56u - idx);
	cc_wbe32(c->buf + 56, (uint32_t)(bits >> 32));
	cc_wbe32(c->buf + 60, (uint32_t)bits);
	sha256_blk(c, c->buf);
	for (int i = 0; i < 8; i++) cc_wbe32(md + i * 4, c->hash[i]);
	return 1;
}
uint8_t *CC_SHA256(const void *data, uint32_t len, uint8_t md[32]) {
	CC_SHA256_CTX c; CC_SHA256_Init(&c); CC_SHA256_Update(&c, data, len); CC_SHA256_Final(md, &c); return md;
}

typedef struct { uint32_t h[5]; uint64_t bytes; uint8_t buf[64]; } CC_SHA1_CTX;
static void sha1_blk(CC_SHA1_CTX *c, const uint8_t b[64]) {
	uint32_t w[80];
	for (int i = 0; i < 16; i++) w[i] = cc_be32(b + i * 4);
	for (int i = 16; i < 80; i++) w[i] = cc_rol32(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1u);
	uint32_t a = c->h[0], bv = c->h[1], cv = c->h[2], d = c->h[3], e = c->h[4];
	for (int i = 0; i < 80; i++) {
		uint32_t f, k;
		if (i < 20) { f = (bv & cv) | ((~bv) & d); k = 0x5a827999u; }
		else if (i < 40) { f = bv ^ cv ^ d; k = 0x6ed9eba1u; }
		else if (i < 60) { f = (bv & cv) | (bv & d) | (cv & d); k = 0x8f1bbcdcu; }
		else { f = bv ^ cv ^ d; k = 0xca62c1d6u; }
		uint32_t t = cc_rol32(a, 5u) + f + e + k + w[i];
		e = d; d = cv; cv = cc_rol32(bv, 30u); bv = a; a = t;
	}
	c->h[0] += a; c->h[1] += bv; c->h[2] += cv; c->h[3] += d; c->h[4] += e;
}
int CC_SHA1_Init(CC_SHA1_CTX *c) {
	if (!c) return 0;
	c->bytes = 0ull;
	c->h[0] = 0x67452301u; c->h[1] = 0xefcdab89u; c->h[2] = 0x98badcfeu; c->h[3] = 0x10325476u; c->h[4] = 0xc3d2e1f0u;
	return 1;
}
int CC_SHA1_Update(CC_SHA1_CTX *c, const void *data, uint32_t len) {
	const uint8_t *p = (const uint8_t *)data; if (!c || (!p && len)) return 0;
	uint32_t idx = (uint32_t)(c->bytes & 63ull); c->bytes += len;
	while (len > 0u) {
		uint32_t take = 64u - idx; if (take > len) take = len;
		ios18_memcpy(c->buf + idx, p, take); idx += take; p += take; len -= take;
		if (idx == 64u) { sha1_blk(c, c->buf); idx = 0u; }
	}
	return 1;
}
int CC_SHA1_Final(uint8_t md[20], CC_SHA1_CTX *c) {
	if (!md || !c) return 0;
	uint64_t bits = c->bytes << 3; uint32_t idx = (uint32_t)(c->bytes & 63ull);
	c->buf[idx++] = 0x80u;
	if (idx > 56u) { ios18_memset(c->buf + idx, 0, 64u - idx); sha1_blk(c, c->buf); idx = 0u; }
	ios18_memset(c->buf + idx, 0, 56u - idx);
	cc_wbe32(c->buf + 56, (uint32_t)(bits >> 32)); cc_wbe32(c->buf + 60, (uint32_t)bits);
	sha1_blk(c, c->buf);
	for (int i = 0; i < 5; i++) cc_wbe32(md + i * 4, c->h[i]);
	return 1;
}
uint8_t *CC_SHA1(const void *data, uint32_t len, uint8_t md[20]) {
	CC_SHA1_CTX c; CC_SHA1_Init(&c); CC_SHA1_Update(&c, data, len); CC_SHA1_Final(md, &c); return md;
}

typedef struct { uint32_t h[4]; uint64_t bytes; uint8_t buf[64]; } CC_MD5_CTX;
static const uint32_t g_md5_k[64] = {
	0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,0xa8304613u,0xfd469501u,
	0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,
	0xf61e2562u,0xc040b340u,0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
	0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,0x676f02d9u,0x8d2a4c8au,
	0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,
	0x289b7ec6u,0xeaa127fau,0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
	0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,0xffeff47du,0x85845dd1u,
	0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u
};
static const uint8_t g_md5_r[64] = {
	7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
	5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,
	4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
	6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21
};
static void md5_blk(CC_MD5_CTX *c, const uint8_t b[64]) {
	uint32_t m[16]; for (int i = 0; i < 16; i++) m[i] = cc_le32(b + i * 4);
	uint32_t a = c->h[0], bv = c->h[1], cv = c->h[2], d = c->h[3];
	for (uint32_t i = 0u; i < 64u; i++) {
		uint32_t f, g;
		if (i < 16u) { f = (bv & cv) | ((~bv) & d); g = i; }
		else if (i < 32u) { f = (d & bv) | ((~d) & cv); g = (5u * i + 1u) & 15u; }
		else if (i < 48u) { f = bv ^ cv ^ d; g = (3u * i + 5u) & 15u; }
		else { f = cv ^ (bv | (~d)); g = (7u * i) & 15u; }
		uint32_t t = d; d = cv; cv = bv;
		bv = bv + cc_rol32(a + f + g_md5_k[i] + m[g], g_md5_r[i]); a = t;
	}
	c->h[0] += a; c->h[1] += bv; c->h[2] += cv; c->h[3] += d;
}
int CC_MD5_Init(CC_MD5_CTX *c) {
	if (!c) return 0;
	c->bytes = 0ull;
	c->h[0] = 0x67452301u; c->h[1] = 0xefcdab89u; c->h[2] = 0x98badcfeu; c->h[3] = 0x10325476u;
	return 1;
}
int CC_MD5_Update(CC_MD5_CTX *c, const void *data, uint32_t len) {
	const uint8_t *p = (const uint8_t *)data; if (!c || (!p && len)) return 0;
	uint32_t idx = (uint32_t)(c->bytes & 63ull); c->bytes += len;
	while (len > 0u) {
		uint32_t take = 64u - idx; if (take > len) take = len;
		ios18_memcpy(c->buf + idx, p, take); idx += take; p += take; len -= take;
		if (idx == 64u) { md5_blk(c, c->buf); idx = 0u; }
	}
	return 1;
}
int CC_MD5_Final(uint8_t md[16], CC_MD5_CTX *c) {
	if (!md || !c) return 0;
	uint64_t bits = c->bytes << 3; uint32_t idx = (uint32_t)(c->bytes & 63ull);
	c->buf[idx++] = 0x80u;
	if (idx > 56u) { ios18_memset(c->buf + idx, 0, 64u - idx); md5_blk(c, c->buf); idx = 0u; }
	ios18_memset(c->buf + idx, 0, 56u - idx);
	cc_wle32(c->buf + 56, (uint32_t)bits); cc_wle32(c->buf + 60, (uint32_t)(bits >> 32));
	md5_blk(c, c->buf);
	for (int i = 0; i < 4; i++) cc_wle32(md + i * 4, c->h[i]);
	return 1;
}
uint8_t *CC_MD5(const void *data, uint32_t len, uint8_t md[16]) {
	CC_MD5_CTX c; CC_MD5_Init(&c); CC_MD5_Update(&c, data, len); CC_MD5_Final(md, &c); return md;
}

/* FIPS-197 AES-128 (ECB/CBC + optional PKCS#7 padding) */
static const uint8_t g_aes_sb[256] = {
	0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
	0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
	0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
	0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
	0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
	0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
	0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
	0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
	0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
	0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
	0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
	0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
	0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
	0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
	0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
	0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};
static const uint8_t g_aes_isb[256] = {
	0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb,
	0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb,
	0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e,
	0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25,
	0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92,
	0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84,
	0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06,
	0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b,
	0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73,
	0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e,
	0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b,
	0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4,
	0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f,
	0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef,
	0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61,
	0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d
};
static uint8_t cc_gf(uint8_t a, uint8_t b) {
	uint8_t p = 0u;
	for (int i = 0; i < 8; i++) { if (b & 1u) p ^= a; uint8_t hi = a & 0x80u; a <<= 1; if (hi) a ^= 0x1bu; b >>= 1; }
	return p;
}
/* FIPS-197 AES-128/192/256 (ECB/CBC + optional PKCS#7 padding) */
static void aes_expand(const uint8_t *key, int nk, uint8_t rk[240]) {
	static const uint8_t rcon[11] = { 0x00,0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x1b,0x36 };
	int nr = nk + 6, total = (nr + 1) * 16;
	ios18_memcpy(rk, key, (size_t)(nk * 4));
	for (int i = nk * 4; i < total; i += 4) {
		uint8_t t[4] = { rk[i - 4], rk[i - 3], rk[i - 2], rk[i - 1] };
		int wi = i >> 2;
		if ((wi % nk) == 0) {
			uint8_t x = t[0];
			t[0] = g_aes_sb[t[1]] ^ rcon[wi / nk];
			t[1] = g_aes_sb[t[2]]; t[2] = g_aes_sb[t[3]]; t[3] = g_aes_sb[x];
		} else if (nk > 6 && (wi % nk) == 4) {
			for (int k = 0; k < 4; k++) t[k] = g_aes_sb[t[k]];
		}
		for (int k = 0; k < 4; k++) rk[i + k] = rk[i - nk * 4 + k] ^ t[k];
	}
}
static void aes_enc_blk(const uint8_t *rk, int nr, const uint8_t in[16], uint8_t out[16]) {
	static const uint8_t sr[16] = { 0,5,10,15, 4,9,14,3, 8,13,2,7, 12,1,6,11 };
	uint8_t st[16], tmp[16];
	for (int i = 0; i < 16; i++) st[i] = in[i] ^ rk[i];
	for (int r = 1; r <= nr; r++) {
		for (int i = 0; i < 16; i++) tmp[i] = g_aes_sb[st[sr[i]]];
		if (r < nr) {
			for (int c = 0; c < 16; c += 4) {
				uint8_t a0 = tmp[c], a1 = tmp[c + 1], a2 = tmp[c + 2], a3 = tmp[c + 3];
				st[c + 0] = (uint8_t)(cc_gf(a0, 2) ^ cc_gf(a1, 3) ^ a2 ^ a3);
				st[c + 1] = (uint8_t)(a0 ^ cc_gf(a1, 2) ^ cc_gf(a2, 3) ^ a3);
				st[c + 2] = (uint8_t)(a0 ^ a1 ^ cc_gf(a2, 2) ^ cc_gf(a3, 3));
				st[c + 3] = (uint8_t)(cc_gf(a0, 3) ^ a1 ^ a2 ^ cc_gf(a3, 2));
			}
		} else ios18_memcpy(st, tmp, 16);
		for (int i = 0; i < 16; i++) st[i] ^= rk[r * 16 + i];
	}
	ios18_memcpy(out, st, 16);
}
static void aes_dec_blk(const uint8_t *rk, int nr, const uint8_t in[16], uint8_t out[16]) {
	static const uint8_t isr[16] = { 0,13,10,7, 4,1,14,11, 8,5,2,15, 12,9,6,3 };
	uint8_t st[16], tmp[16];
	for (int i = 0; i < 16; i++) st[i] = in[i] ^ rk[nr * 16 + i];
	for (int r = nr - 1; r >= 0; r--) {
		for (int i = 0; i < 16; i++) tmp[i] = g_aes_isb[st[isr[i]]] ^ rk[r * 16 + i];
		if (r > 0) {
			for (int c = 0; c < 16; c += 4) {
				uint8_t a0 = tmp[c], a1 = tmp[c + 1], a2 = tmp[c + 2], a3 = tmp[c + 3];
				st[c + 0] = (uint8_t)(cc_gf(a0, 14) ^ cc_gf(a1, 11) ^ cc_gf(a2, 13) ^ cc_gf(a3, 9));
				st[c + 1] = (uint8_t)(cc_gf(a0, 9)  ^ cc_gf(a1, 14) ^ cc_gf(a2, 11) ^ cc_gf(a3, 13));
				st[c + 2] = (uint8_t)(cc_gf(a0, 13) ^ cc_gf(a1, 9)  ^ cc_gf(a2, 14) ^ cc_gf(a3, 11));
				st[c + 3] = (uint8_t)(cc_gf(a0, 11) ^ cc_gf(a1, 13) ^ cc_gf(a2, 9)  ^ cc_gf(a3, 14));
			}
		} else ios18_memcpy(st, tmp, 16);
	}
	ios18_memcpy(out, st, 16);
}
int CCCrypt(uint32_t op, uint32_t alg, uint32_t opts, const void *key, size_t keyLen,
            const void *iv, const void *dataIn, size_t dataInLen, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved) {
	if (alg != 0u || (keyLen != 16ul && keyLen != 24ul && keyLen != 32ul) || !key || (!dataIn && dataInLen) || !dataOutMoved) return -4300;
	int nk = (int)(keyLen >> 2), nr = nk + 6;
	uint8_t rk[240], blk[16], prev[16], nxt[16];
	aes_expand((const uint8_t *)key, nk, rk);
	int is_ecb = (opts & 2u) != 0u, is_pkcs7 = (opts & 1u) != 0u;
	if (iv) ios18_memcpy(prev, iv, 16); else ios18_memset(prev, 0, 16);
	const uint8_t *in = (const uint8_t *)dataIn; uint8_t *out = (uint8_t *)dataOut;
	if (op == 0u /* kCCEncrypt */) {
		size_t need = is_pkcs7 ? ((dataInLen / 16ul) + 1ul) * 16ul : dataInLen;
		if (!is_pkcs7 && (dataInLen & 15ul)) return -4303;
		*dataOutMoved = need;
		if (dataOutAvail < need) return -4301;
		for (size_t off = 0ul; off < need; off += 16ul) {
			for (size_t i = 0ul; i < 16ul; i++) {
				size_t idx = off + i;
				blk[i] = (idx < dataInLen) ? in[idx] : (uint8_t)(need - dataInLen);
				if (!is_ecb) blk[i] ^= prev[i];
			}
			aes_enc_blk(rk, nr, blk, out + off);
			if (!is_ecb) ios18_memcpy(prev, out + off, 16);
		}
		return 0;
	} else if (op == 1u /* kCCDecrypt */) {
		if ((dataInLen & 15ul) != 0ul || dataInLen == 0ul) return -4303;
		*dataOutMoved = dataInLen;
		if (dataOutAvail < dataInLen) return -4301;
		for (size_t off = 0ul; off < dataInLen; off += 16ul) {
			if (!is_ecb) ios18_memcpy(nxt, in + off, 16);
			aes_dec_blk(rk, nr, in + off, out + off);
			if (!is_ecb) { for (size_t i = 0ul; i < 16ul; i++) out[off + i] ^= prev[i]; ios18_memcpy(prev, nxt, 16); }
		}
		if (is_pkcs7) {
			uint8_t pad = out[dataInLen - 1ul];
			if (pad == 0u || pad > 16u || pad > dataInLen) return -4304;
			for (size_t i = 0ul; i < pad; i++) if (out[dataInLen - 1ul - i] != pad) return -4304;
			*dataOutMoved = dataInLen - pad;
		}
		return 0;
	}
	return -4300;
}

/* Streaming CommonCrypto CCCryptor API (AES-128/192/256 ECB/CBC + optional PKCS#7) (#533) */
struct ios18_cryptor {
	uint32_t op, alg, options, klen;
	uint8_t key[32];
	uint8_t iv[16];
	uint8_t buf[16];
	size_t buf_len;
	uint8_t last_plain[16];
	int have_last;
};
int CCCryptorCreate(uint32_t op, uint32_t alg, uint32_t options, const void *key, size_t keyLen, const void *iv, void **outRef) {
	if (!outRef || alg != 0u || (keyLen != 16ul && keyLen != 24ul && keyLen != 32ul)) return -4300;
	struct ios18_cryptor *c = (struct ios18_cryptor *)ios18_calloc(1, sizeof(*c));
	if (!c) return -4301;
	c->op = op; c->alg = alg; c->options = options; c->klen = (uint32_t)keyLen;
	ios18_memcpy(c->key, key, keyLen);
	if (iv) ios18_memcpy(c->iv, iv, 16);
	*outRef = c; return 0;
}
size_t CCCryptorGetOutputLength(void *ref, size_t inputLength, int final) {
	struct ios18_cryptor *c = (struct ios18_cryptor *)ref;
	if (!c) return 0ul;
	size_t total = c->buf_len + inputLength;
	if (final && (c->options & 1u) && c->op == 0u) return ((total / 16ul) + 1ul) * 16ul;
	return ((total + 15ul) / 16ul) * 16ul;
}
int CCCryptorUpdate(void *ref, const void *dataIn, size_t dataInLen, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved) {
	struct ios18_cryptor *c = (struct ios18_cryptor *)ref;
	if (!c || !dataOutMoved) return -4300;
	if (c->op == 0x43545231u) {
		if (dataOutAvail < dataInLen) return -4301;
		int CCCryptorCTRUpdate(void *ref, const void *in, size_t len, void *out, size_t *moved);
		return CCCryptorCTRUpdate(ref, dataIn, dataInLen, dataOut, dataOutMoved);
	}
	*dataOutMoved = 0ul;
	const uint8_t *in = (const uint8_t *)dataIn;
	uint8_t *out = (uint8_t *)dataOut;
	size_t moved = 0ul, nr = (c->klen == 16u) ? 10ul : (c->klen == 24u) ? 12ul : 14ul;
	uint8_t rk[240];
	aes_expand(c->key, (int)(c->klen / 4u), rk);
	int is_ecb = (c->options & 2u) != 0u, is_pkcs7 = (c->options & 1u) != 0u;
	while (dataInLen > 0ul) {
		size_t take = 16ul - c->buf_len; if (take > dataInLen) take = dataInLen;
		ios18_memcpy(c->buf + c->buf_len, in, take);
		c->buf_len += take; in += take; dataInLen -= take;
		if (c->buf_len == 16ul) {
			uint8_t blk[16];
			if (c->op == 0u) {
				for (int i = 0; i < 16; i++) blk[i] = is_ecb ? c->buf[i] : (c->buf[i] ^ c->iv[i]);
				aes_enc_blk(rk, (int)nr, blk, blk);
				if (!is_ecb) ios18_memcpy(c->iv, blk, 16);
				if (moved + 16ul > dataOutAvail) return -4301;
				ios18_memcpy(out + moved, blk, 16); moved += 16ul;
			} else {
				uint8_t nxt[16]; if (!is_ecb) ios18_memcpy(nxt, c->buf, 16);
				aes_dec_blk(rk, (int)nr, c->buf, blk);
				if (!is_ecb) { for (int i = 0; i < 16; i++) blk[i] ^= c->iv[i]; ios18_memcpy(c->iv, nxt, 16); }
				if (is_pkcs7) {
					if (c->have_last) {
						if (moved + 16ul > dataOutAvail) return -4301;
						ios18_memcpy(out + moved, c->last_plain, 16); moved += 16ul;
					}
					ios18_memcpy(c->last_plain, blk, 16); c->have_last = 1;
				} else {
					if (moved + 16ul > dataOutAvail) return -4301;
					ios18_memcpy(out + moved, blk, 16); moved += 16ul;
				}
			}
			c->buf_len = 0ul;
		}
	}
	*dataOutMoved = moved;
	return 0;
}
int CCCryptorFinal(void *ref, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved) {
	struct ios18_cryptor *c = (struct ios18_cryptor *)ref;
	if (!c || !dataOutMoved) return -4300;
	*dataOutMoved = 0ul;
	if (c->op == 0x43545231u) return 0;
	int is_ecb = (c->options & 2u) != 0u, is_pkcs7 = (c->options & 1u) != 0u;
	uint8_t *out = (uint8_t *)dataOut;
	if (c->op == 0u) {
		if (!is_pkcs7) return (c->buf_len == 0ul) ? 0 : -4303;
		uint8_t pad = (uint8_t)(16ul - c->buf_len);
		for (size_t i = c->buf_len; i < 16ul; i++) c->buf[i] = pad;
		uint8_t rk[240]; int nr = (c->klen == 16u) ? 10 : (c->klen == 24u) ? 12 : 14;
		aes_expand(c->key, (int)(c->klen / 4u), rk);
		for (int i = 0; i < 16; i++) if (!is_ecb) c->buf[i] ^= c->iv[i];
		if (dataOutAvail < 16ul) return -4301;
		aes_enc_blk(rk, nr, c->buf, out);
		if (!is_ecb) ios18_memcpy(c->iv, out, 16);
		c->buf_len = 0ul; *dataOutMoved = 16ul; return 0;
	}
	if (c->buf_len != 0ul) return -4303;
	if (!is_pkcs7) return 0;
	if (!c->have_last) return -4304;
	uint8_t pad = c->last_plain[15];
	if (pad == 0u || pad > 16u) return -4304;
	for (uint8_t i = 0u; i < pad; i++) if (c->last_plain[15u - i] != pad) return -4304;
	size_t keep = 16ul - pad;
	if (keep > dataOutAvail) return -4301;
	if (keep) ios18_memcpy(out, c->last_plain, keep);
	c->have_last = 0; *dataOutMoved = keep; return 0;
}
int CCCryptorRelease(void *ref) { if (ref) ios18_free(ref); return 0; }

/* dispatch_data API (#533) */
struct ios18_ddata { uint8_t *buf; size_t sz; };
void *dispatch_data_create(const void *buffer, size_t size, void *queue, void (^destructor)(void)) {
	(void)queue;
	struct ios18_ddata *d = (struct ios18_ddata *)ios18_calloc(1, sizeof(*d));
	if (!d) return (void *)0;
	if (size > 0ul) {
		d->buf = (uint8_t *)ios18_malloc(size);
		if (!d->buf) { ios18_free(d); return (void *)0; }
		if (buffer) ios18_memcpy(d->buf, buffer, size);
	}
	d->sz = size;
	if (destructor) destructor();
	return d;
}
size_t dispatch_data_get_size(void *data) { return data ? ((struct ios18_ddata *)data)->sz : 0ul; }
void *dispatch_data_create_concat(void *d1, void *d2) {
	struct ios18_ddata *a = (struct ios18_ddata *)d1, *b = (struct ios18_ddata *)d2;
	size_t s1 = a ? a->sz : 0ul, s2 = b ? b->sz : 0ul;
	struct ios18_ddata *r = (struct ios18_ddata *)ios18_calloc(1, sizeof(*r));
	if (!r) return (void *)0;
	if (s1 + s2 > 0ul) {
		r->buf = (uint8_t *)ios18_malloc(s1 + s2);
		if (!r->buf) { ios18_free(r); return (void *)0; }
		if (s1 && a->buf) ios18_memcpy(r->buf, a->buf, s1);
		if (s2 && b->buf) ios18_memcpy(r->buf + s1, b->buf, s2);
	}
	r->sz = s1 + s2; return r;
}
void *dispatch_data_create_map(void *data, const void **buffer_ptr, size_t *size_ptr) {
	struct ios18_ddata *d = (struct ios18_ddata *)data;
	if (!d) { if (buffer_ptr) *buffer_ptr = (void *)0; if (size_ptr) *size_ptr = 0ul; return (void *)0; }
	if (buffer_ptr) *buffer_ptr = d->buf;
	if (size_ptr) *size_ptr = d->sz;
	return dispatch_data_create(d->buf, d->sz, (void *)0, (void (^)(void))0);
}
int dispatch_data_apply(void *data, int (^applier)(void *region, size_t offset, const void *buffer, size_t size)) {
	struct ios18_ddata *d = (struct ios18_ddata *)data;
	if (!d || !applier) return 1;
	return applier(d, 0ul, d->buf, d->sz);
}

/* Additional Darwin libc string helpers (#533) */
void *memrchr(const void *s, int c, size_t n) {
	const uint8_t *p = (const uint8_t *)s;
	while (n > 0ul) { n--; if (p[n] == (uint8_t)c) return (void *)(p + n); }
	return (void *)0;
}
char *stpncpy(char *dst, const char *src, size_t n) {
	while (n > 0ul && *src) { *dst++ = *src++; n--; }
	char *end = dst;
	while (n-- > 0ul) *dst++ = '\0';
	return end;
}

/* ==== #532: FIPS 180-4 SHA-512/SHA-384, RFC 2104 CCHmac, RFC 2898 CCKeyDerivationPBKDF ==== */
static inline uint64_t cc_ror64(uint64_t x, uint32_t n) { return (x >> n) | (x << (64u - n)); }
static inline uint64_t cc_be64(const uint8_t *p) {
	return ((uint64_t)cc_be32(p) << 32) | (uint64_t)cc_be32(p + 4);
}
static inline void cc_wbe64(uint8_t *p, uint64_t v) { cc_wbe32(p, (uint32_t)(v >> 32)); cc_wbe32(p + 4, (uint32_t)v); }
typedef struct { uint64_t count[2]; uint64_t hash[8]; uint8_t buf[128]; } CC_SHA512_CTX;
static const uint64_t g_sha512_k[80] = {
	0x428a2f98d728ae22ull,0x7137449123ef65cdull,0xb5c0fbcfec4d3b2full,0xe9b5dba58189dbbcu,
	0x3956c25bf348b538ull,0x59f111f1b605d019ull,0x923f82a4af194f9bull,0xab1c5ed5da6d8118ull,
	0xd807aa98a3030242ull,0x12835b0145706fbeull,0x243185be4ee4b28cull,0x550c7dc3d5ffb4e2ull,
	0x72be5d74f27b896full,0x80deb1fe3b1696b1ull,0x9bdc06a725c71235ull,0xc19bf174cf692694ull,
	0xe49b69c19ef14ad2ull,0xefbe4786384f25e3ull,0x0fc19dc68b8cd5b5ull,0x240ca1cc77ac9c65ull,
	0x2de92c6f592b0275ull,0x4a7484aa6ea6e483ull,0x5cb0a9dcbd41fbd4ull,0x76f988da831153b5ull,
	0x983e5152ee66dfabull,0xa831c66d2db43210ull,0xb00327c898fb213full,0xbf597fc7beef0ee4ull,
	0xc6e00bf33da88fc2ull,0xd5a79147930aa725ull,0x06ca6351e003826full,0x142929670a0e6e70ull,
	0x27b70a8546d22ffcull,0x2e1b21385c26c926ull,0x4d2c6dfc5ac42aedull,0x53380d139d95b3dfull,
	0x650a73548baf63deull,0x766a0abb3c77b2a8ull,0x81c2c92e47edaee6ull,0x92722c851482353bull,
	0xa2bfe8a14cf10364ull,0xa81a664bbc423001ull,0xc24b8b70d0f89791ull,0xc76c51a30654be30ull,
	0xd192e819d6ef5218ull,0xd69906245565a910ull,0xf40e35855771202aull,0x106aa07032bbd1b8ull,
	0x19a4c116b8d2d0c8ull,0x1e376c085141ab53ull,0x2748774cdf8eeb99ull,0x34b0bcb5e19b48a8ull,
	0x391c0cb3c5c95a63ull,0x4ed8aa4ae3418acbull,0x5b9cca4f7763e373ull,0x682e6ff3d6b2b8a3ull,
	0x748f82ee5defb2fcull,0x78a5636f43172f60ull,0x84c87814a1f0ab72ull,0x8cc702081a6439ecull,
	0x90befffa23631e28ull,0xa4506cebde82bde9ull,0xbef9a3f7b2c67915ull,0xc67178f2e372532bull,
	0xca273eceea26619cull,0xd186b8c721c0c207ull,0xeada7dd6cde0eb1eull,0xf57d4f7fee6ed178ull,
	0x06f067aa72176fbaull,0x0a637dc5a2c898a6ull,0x113f9804bef90daeull,0x1b710b35131c471bull,
	0x28db77f523047d84ull,0x32caab7b40c72493ull,0x3c9ebe0a15c9bebcull,0x431d67c49c100d4cull,
	0x4cc5d4becb3e42b6ull,0x597f299cfc657e2aull,0x5fcb6fab3ad6faecull,0x6c44198c4a475817ull
};
static void sha512_blk(CC_SHA512_CTX *c, const uint8_t b[128]) {
	uint64_t w[80];
	for (int i = 0; i < 16; i++) w[i] = cc_be64(b + i * 8);
	for (int i = 16; i < 80; i++) {
		uint64_t s0 = cc_ror64(w[i - 15], 1u) ^ cc_ror64(w[i - 15], 8u) ^ (w[i - 15] >> 7);
		uint64_t s1 = cc_ror64(w[i - 2], 19u) ^ cc_ror64(w[i - 2], 61u) ^ (w[i - 2] >> 6);
		w[i] = w[i - 16] + s0 + w[i - 7] + s1;
	}
	uint64_t a = c->hash[0], bv = c->hash[1], cv = c->hash[2], d = c->hash[3];
	uint64_t e = c->hash[4], f = c->hash[5], g = c->hash[6], h = c->hash[7];
	for (int i = 0; i < 80; i++) {
		uint64_t S1 = cc_ror64(e, 14u) ^ cc_ror64(e, 18u) ^ cc_ror64(e, 41u);
		uint64_t ch = (e & f) ^ ((~e) & g);
		uint64_t t1 = h + S1 + ch + g_sha512_k[i] + w[i];
		uint64_t S0 = cc_ror64(a, 28u) ^ cc_ror64(a, 34u) ^ cc_ror64(a, 39u);
		uint64_t maj = (a & bv) ^ (a & cv) ^ (bv & cv);
		uint64_t t2 = S0 + maj;
		h = g; g = f; f = e; e = d + t1; d = cv; cv = bv; bv = a; a = t1 + t2;
	}
	c->hash[0] += a; c->hash[1] += bv; c->hash[2] += cv; c->hash[3] += d;
	c->hash[4] += e; c->hash[5] += f; c->hash[6] += g; c->hash[7] += h;
}
int CC_SHA512_Init(CC_SHA512_CTX *c) {
	if (!c) return 0;
	c->count[0] = c->count[1] = 0ull;
	c->hash[0] = 0x6a09e667f3bcc908ull; c->hash[1] = 0xbb67ae8584caa73bull;
	c->hash[2] = 0x3c6ef372fe94f82bull; c->hash[3] = 0xa54ff53a5f1d36f1ull;
	c->hash[4] = 0x510e527fade682d1ull; c->hash[5] = 0x9b05688c2b3e6c1full;
	c->hash[6] = 0x1f83d9abfb41bd6bull; c->hash[7] = 0x5be0cd19137e2179ull;
	return 1;
}
int CC_SHA384_Init(CC_SHA512_CTX *c) {
	if (!c) return 0;
	c->count[0] = c->count[1] = 0ull;
	c->hash[0] = 0xcbbb9d5dc1059ed8ull; c->hash[1] = 0x629a292a367cd507ull;
	c->hash[2] = 0x9159015a3070dd17ull; c->hash[3] = 0x152fecd8f70e5939ull;
	c->hash[4] = 0x67332667ffc00b31ull; c->hash[5] = 0x8eb44a8768581511ull;
	c->hash[6] = 0xdb0c2e0d64f98fa7ull; c->hash[7] = 0x47b5481dbefa4fa4ull;
	return 1;
}
int CC_SHA512_Update(CC_SHA512_CTX *c, const void *data, uint32_t len) {
	const uint8_t *p = (const uint8_t *)data; if (!c || (!p && len)) return 0;
	uint32_t idx = (uint32_t)(c->count[0] & 127ull);
	uint64_t old = c->count[0]; c->count[0] += (uint64_t)len;
	if (c->count[0] < old) c->count[1]++;
	while (len > 0u) {
		uint32_t take = 128u - idx; if (take > len) take = len;
		ios18_memcpy(c->buf + idx, p, take); idx += take; p += take; len -= take;
		if (idx == 128u) { sha512_blk(c, c->buf); idx = 0u; }
	}
	return 1;
}
int CC_SHA384_Update(CC_SHA512_CTX *c, const void *data, uint32_t len) { return CC_SHA512_Update(c, data, len); }
int CC_SHA512_Final(uint8_t md[64], CC_SHA512_CTX *c) {
	if (!md || !c) return 0;
	uint64_t bits_lo = c->count[0] << 3, bits_hi = (c->count[1] << 3) | (c->count[0] >> 61);
	uint32_t idx = (uint32_t)(c->count[0] & 127ull);
	c->buf[idx++] = 0x80u;
	if (idx > 112u) { ios18_memset(c->buf + idx, 0, 128u - idx); sha512_blk(c, c->buf); idx = 0u; }
	ios18_memset(c->buf + idx, 0, 112u - idx);
	cc_wbe64(c->buf + 112, bits_hi); cc_wbe64(c->buf + 120, bits_lo);
	sha512_blk(c, c->buf);
	for (int i = 0; i < 8; i++) cc_wbe64(md + i * 8, c->hash[i]);
	return 1;
}
int CC_SHA384_Final(uint8_t md[48], CC_SHA512_CTX *c) {
	uint8_t full[64];
	if (!md || !CC_SHA512_Final(full, c)) return 0;
	ios18_memcpy(md, full, 48); return 1;
}
uint8_t *CC_SHA512(const void *data, uint32_t len, uint8_t md[64]) {
	CC_SHA512_CTX c; CC_SHA512_Init(&c); CC_SHA512_Update(&c, data, len); CC_SHA512_Final(md, &c); return md;
}
uint8_t *CC_SHA384(const void *data, uint32_t len, uint8_t md[48]) {
	CC_SHA512_CTX c; CC_SHA384_Init(&c); CC_SHA384_Update(&c, data, len); CC_SHA384_Final(md, &c); return md;
}

typedef struct {
	uint32_t alg;
	uint32_t blksz;
	uint32_t dlen;
	uint8_t opad[128];
	union { CC_SHA1_CTX s1; CC_MD5_CTX md5; CC_SHA256_CTX s256; CC_SHA512_CTX s512; } u;
} CCHmacContext;
void CCHmacInit(CCHmacContext *ctx, uint32_t alg, const void *key, size_t keyLen) {
	if (!ctx) return;
	ios18_memset(ctx, 0, sizeof(*ctx));
	ctx->alg = alg;
	ctx->blksz = (alg == 3u || alg == 4u) ? 128u : 64u;
	ctx->dlen = (alg == 0u) ? 20u : (alg == 1u) ? 16u : (alg == 2u) ? 32u : (alg == 3u) ? 48u : 64u;
	uint8_t kbuf[128]; ios18_memset(kbuf, 0, sizeof(kbuf));
	if (key && keyLen > ctx->blksz) {
		if (alg == 0u) CC_SHA1(key, (uint32_t)keyLen, kbuf);
		else if (alg == 1u) CC_MD5(key, (uint32_t)keyLen, kbuf);
		else if (alg == 2u) CC_SHA256(key, (uint32_t)keyLen, kbuf);
		else if (alg == 3u) CC_SHA384(key, (uint32_t)keyLen, kbuf);
		else CC_SHA512(key, (uint32_t)keyLen, kbuf);
	} else if (key && keyLen) ios18_memcpy(kbuf, key, keyLen);
	uint8_t ipad[128];
	for (uint32_t i = 0u; i < ctx->blksz; i++) { ipad[i] = kbuf[i] ^ 0x36u; ctx->opad[i] = kbuf[i] ^ 0x5cu; }
	if (alg == 0u) { CC_SHA1_Init(&ctx->u.s1); CC_SHA1_Update(&ctx->u.s1, ipad, ctx->blksz); }
	else if (alg == 1u) { CC_MD5_Init(&ctx->u.md5); CC_MD5_Update(&ctx->u.md5, ipad, ctx->blksz); }
	else if (alg == 2u) { CC_SHA256_Init(&ctx->u.s256); CC_SHA256_Update(&ctx->u.s256, ipad, ctx->blksz); }
	else if (alg == 3u) { CC_SHA384_Init(&ctx->u.s512); CC_SHA384_Update(&ctx->u.s512, ipad, ctx->blksz); }
	else { CC_SHA512_Init(&ctx->u.s512); CC_SHA512_Update(&ctx->u.s512, ipad, ctx->blksz); }
}
void CCHmacUpdate(CCHmacContext *ctx, const void *data, size_t dataLen) {
	if (!ctx || (!data && dataLen)) return;
	if (ctx->alg == 0u) CC_SHA1_Update(&ctx->u.s1, data, (uint32_t)dataLen);
	else if (ctx->alg == 1u) CC_MD5_Update(&ctx->u.md5, data, (uint32_t)dataLen);
	else if (ctx->alg == 2u) CC_SHA256_Update(&ctx->u.s256, data, (uint32_t)dataLen);
	else if (ctx->alg == 3u) CC_SHA384_Update(&ctx->u.s512, data, (uint32_t)dataLen);
	else CC_SHA512_Update(&ctx->u.s512, data, (uint32_t)dataLen);
}
void CCHmacFinal(CCHmacContext *ctx, void *macOut) {
	if (!ctx || !macOut) return;
	uint8_t inner[64];
	if (ctx->alg == 0u) {
		CC_SHA1_Final(inner, &ctx->u.s1);
		CC_SHA1_CTX o; CC_SHA1_Init(&o); CC_SHA1_Update(&o, ctx->opad, 64u); CC_SHA1_Update(&o, inner, 20u); CC_SHA1_Final((uint8_t *)macOut, &o);
	} else if (ctx->alg == 1u) {
		CC_MD5_Final(inner, &ctx->u.md5);
		CC_MD5_CTX o; CC_MD5_Init(&o); CC_MD5_Update(&o, ctx->opad, 64u); CC_MD5_Update(&o, inner, 16u); CC_MD5_Final((uint8_t *)macOut, &o);
	} else if (ctx->alg == 2u) {
		CC_SHA256_Final(inner, &ctx->u.s256);
		CC_SHA256_CTX o; CC_SHA256_Init(&o); CC_SHA256_Update(&o, ctx->opad, 64u); CC_SHA256_Update(&o, inner, 32u); CC_SHA256_Final((uint8_t *)macOut, &o);
	} else if (ctx->alg == 3u) {
		CC_SHA384_Final(inner, &ctx->u.s512);
		CC_SHA512_CTX o; CC_SHA384_Init(&o); CC_SHA384_Update(&o, ctx->opad, 128u); CC_SHA384_Update(&o, inner, 48u); CC_SHA384_Final((uint8_t *)macOut, &o);
	} else {
		CC_SHA512_Final(inner, &ctx->u.s512);
		CC_SHA512_CTX o; CC_SHA512_Init(&o); CC_SHA512_Update(&o, ctx->opad, 128u); CC_SHA512_Update(&o, inner, 64u); CC_SHA512_Final((uint8_t *)macOut, &o);
	}
}
void CCHmac(uint32_t alg, const void *key, size_t keyLen, const void *data, size_t dataLen, void *macOut) {
	CCHmacContext c; CCHmacInit(&c, alg, key, keyLen); CCHmacUpdate(&c, data, dataLen); CCHmacFinal(&c, macOut);
}
int CCKeyDerivationPBKDF(uint32_t alg, const char *password, size_t passLen, const uint8_t *salt, size_t saltLen,
                         uint32_t prf, uint32_t rounds, uint8_t *derivedKey, size_t dkLen) {
	if (alg != 2u /* kCCPBKDF2 */ || rounds == 0u || !derivedKey || dkLen == 0ul) return -4300;
	uint32_t halg = (prf == 1u) ? 0u : (prf == 3u) ? 2u : (prf == 4u) ? 3u : (prf == 5u) ? 4u : 99u;
	if (halg == 99u) return -4300;
	uint32_t hlen = (halg == 0u) ? 20u : (halg == 2u) ? 32u : (halg == 3u) ? 48u : 64u;
	uint32_t nblk = (uint32_t)((dkLen + hlen - 1ul) / hlen);
	size_t out_off = 0ul;
	for (uint32_t bi = 1u; bi <= nblk; bi++) {
		uint8_t u[64], t[64], be[4];
		cc_wbe32(be, bi);
		CCHmacContext hc;
		CCHmacInit(&hc, halg, password, passLen);
		if (salt && saltLen) CCHmacUpdate(&hc, salt, saltLen);
		CCHmacUpdate(&hc, be, 4ul);
		CCHmacFinal(&hc, u);
		ios18_memcpy(t, u, hlen);
		for (uint32_t r = 1u; r < rounds; r++) {
			CCHmac(halg, password, passLen, u, hlen, u);
			for (uint32_t k = 0u; k < hlen; k++) t[k] ^= u[k];
		}
		size_t take = dkLen - out_off; if (take > hlen) take = hlen;
		ios18_memcpy(derivedKey + out_off, t, take);
		out_off += take;
	}
	return 0;
}

/* ==== #532: AArch64 setjmp/longjmp + POSIX bridged syscall wrappers ==== */
__asm__(
	".text\n"
	".align 4\n"
	".globl _setjmp\n"
	".globl __setjmp\n"
	"_setjmp:\n"
	"__setjmp:\n"
	"    stp x19, x20, [x0, #0]\n"
	"    stp x21, x22, [x0, #16]\n"
	"    stp x23, x24, [x0, #32]\n"
	"    stp x25, x26, [x0, #48]\n"
	"    stp x27, x28, [x0, #64]\n"
	"    stp x29, x30, [x0, #80]\n"
	"    mov x9, sp\n"
	"    str x9, [x0, #96]\n"
	"    stp d8, d9, [x0, #104]\n"
	"    stp d10, d11, [x0, #120]\n"
	"    stp d12, d13, [x0, #136]\n"
	"    stp d14, d15, [x0, #152]\n"
	"    mov x0, #0\n"
	"    ret\n"
	".align 4\n"
	".globl _longjmp\n"
	".globl __longjmp\n"
	"_longjmp:\n"
	"__longjmp:\n"
	"    ldp x19, x20, [x0, #0]\n"
	"    ldp x21, x22, [x0, #16]\n"
	"    ldp x23, x24, [x0, #32]\n"
	"    ldp x25, x26, [x0, #48]\n"
	"    ldp x27, x28, [x0, #64]\n"
	"    ldp x29, x30, [x0, #80]\n"
	"    ldr x9, [x0, #96]\n"
	"    mov sp, x9\n"
	"    ldp d8, d9, [x0, #104]\n"
	"    ldp d10, d11, [x0, #120]\n"
	"    ldp d12, d13, [x0, #136]\n"
	"    ldp d14, d15, [x0, #152]\n"
	"    cmp w1, #0\n"
	"    cset w2, eq\n"
	"    orr w0, w1, w2\n"
	"    ret\n"
);

int fcntl(int fd, int cmd, ...) {
	va_list ap; va_start(ap, cmd);
	long arg = 0;
	if (cmd != 1 && cmd != 3) arg = va_arg(ap, long);
	va_end(ap);
	int e = 0; long r = sc6(92, fd, cmd, arg, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}
int flock(int fd, int op) {
	int e = 0; long r = sc6(131, fd, op, 0, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}
long recvmsg(int s, void *msg, int flags) {
	int e = 0; long r = sc6(27, s, (long)msg, flags, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return r;
}
long sendmsg(int s, const void *msg, int flags) {
	int e = 0; long r = sc6(28, s, (long)msg, flags, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return r;
}
long preadv(int fd, const void *iov, int iovcnt, int64_t off) {
	int e = 0; long r = sc6(540, fd, (long)iov, iovcnt, (long)off, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return r;
}
long pwritev(int fd, const void *iov, int iovcnt, int64_t off) {
	int e = 0; long r = sc6(541, fd, (long)iov, iovcnt, (long)off, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return r;
}
int fdatasync(int fd) {
	int e = 0; long r = sc6(187, fd, 0, 0, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}
int msync(void *addr, size_t len, int flags) {
	int e = 0; long r = sc6(65, (long)addr, (long)len, flags, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}
int madvise(void *addr, size_t len, int behav) {
	int e = 0; long r = sc6(75, (long)addr, (long)len, behav, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}
int mincore(const void *addr, size_t len, char *vec) {
	int e = 0; long r = sc6(78, (long)addr, (long)len, (long)vec, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}
int getgroups(int gidsetsize, uint32_t *gidset) {
	int e = 0; long r = sc6(79, gidsetsize, (long)gidset, 0, 0, 0, 0, &e);
	if (e) { *__error() = e; return -1; }
	return (int)r;
}

/* ==== #531: zlib core (adler32, crc32, compressBound, compress2/uncompress RFC-1950/1951) ==== */
const char *zlibVersion(void) { return "1.2.12-msm8909"; }
unsigned long adler32(unsigned long adler, const uint8_t *buf, unsigned int len) {
	if (!buf) return 1ul;
	uint32_t s1 = (uint32_t)(adler & 0xfffful), s2 = (uint32_t)((adler >> 16) & 0xfffful);
	for (unsigned int i = 0u; i < len; i++) {
		s1 = (s1 + buf[i]) % 65521u;
		s2 = (s2 + s1) % 65521u;
	}
	return ((unsigned long)s2 << 16) | (unsigned long)s1;
}
unsigned long crc32(unsigned long crc, const uint8_t *buf, unsigned int len) {
	if (!buf) return 0ul;
	uint32_t c = (uint32_t)(~crc);
	for (unsigned int i = 0u; i < len; i++) {
		c ^= (uint32_t)buf[i];
		for (int b = 0; b < 8; b++) c = (c & 1u) ? ((c >> 1) ^ 0xedb88320u) : (c >> 1);
	}
	return (unsigned long)(~c);
}
unsigned long compressBound(unsigned long srcLen) { return srcLen + (srcLen >> 12) + (srcLen >> 14) + 32ul; }

static void z_putb(uint8_t *out, size_t cap, size_t *pos, uint32_t *bb, int *nb, uint32_t val, int bits) {
	*bb |= val << *nb; *nb += bits;
	while (*nb >= 8) { if (*pos < cap) out[*pos] = (uint8_t)(*bb & 0xffu); (*pos)++; *bb >>= 8; *nb -= 8; }
}
static void z_put_rev(uint8_t *out, size_t cap, size_t *pos, uint32_t *bb, int *nb, uint32_t code, int bits) {
	uint32_t r = 0u; for (int i = 0; i < bits; i++) r = (r << 1) | ((code >> i) & 1u);
	z_putb(out, cap, pos, bb, nb, r, bits);
}
static void z_emit_lit(uint8_t *out, size_t cap, size_t *pos, uint32_t *bb, int *nb, uint32_t sym) {
	if (sym <= 143u) z_put_rev(out, cap, pos, bb, nb, 0x30u + sym, 8);
	else if (sym <= 255u) z_put_rev(out, cap, pos, bb, nb, 0x190u + (sym - 144u), 9);
	else if (sym <= 279u) z_put_rev(out, cap, pos, bb, nb, sym - 256u, 7);
	else z_put_rev(out, cap, pos, bb, nb, 0xc0u + (sym - 280u), 8);
}
static const uint16_t z_lbase[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
static const uint8_t  z_lext[29]  = { 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0 };
static const uint16_t z_dbase[30] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
static const uint8_t  z_dext[30]  = { 0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13 };

int compress2(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen, int level) {
	if (!dest || !destLen || (!src && srcLen)) return -2;
	size_t cap = *destLen, pos = 0ul;
	if (cap < 6ul) return -5;
	dest[pos++] = 0x78u; dest[pos++] = (level <= 0) ? 0x01u : 0x9cu;
	if (level == 0) {
		size_t off = 0ul;
		do {
			size_t blk = srcLen - off; if (blk > 65535ul) blk = 65535ul;
			int last = (off + blk == srcLen);
			if (pos + 5ul + blk > cap) return -5;
			dest[pos++] = (uint8_t)(last ? 1u : 0u);
			dest[pos++] = (uint8_t)(blk & 0xffu); dest[pos++] = (uint8_t)(blk >> 8);
			uint16_t nlen = (uint16_t)~blk;
			dest[pos++] = (uint8_t)(nlen & 0xffu); dest[pos++] = (uint8_t)(nlen >> 8);
			if (blk) ios18_memcpy(dest + pos, src + off, blk);
			pos += blk; off += blk;
		} while (off < srcLen);
	} else {
		uint32_t bb = 0u; int nb = 0;
		z_putb(dest, cap, &pos, &bb, &nb, 1u, 1); /* BFINAL=1 */
		z_putb(dest, cap, &pos, &bb, &nb, 1u, 2); /* BTYPE=01 fixed Huffman */
		for (size_t i = 0ul; i < srcLen; ) {
			size_t best_len = 0ul, best_dist = 0ul;
			size_t back = (i > 256ul) ? 256ul : i;
			for (size_t d = 1ul; d <= back; d++) {
				size_t maxl = srcLen - i; if (maxl > 258ul) maxl = 258ul;
				size_t ml = 0ul;
				while (ml < maxl && src[i - d + ml] == src[i + ml]) ml++;
				if (ml >= 3ul && ml > best_len) { best_len = ml; best_dist = d; if (ml >= 64ul) break; }
			}
			if (best_len >= 3ul) {
				int lc = 0; while (lc < 28 && best_len >= z_lbase[lc + 1]) lc++;
				z_emit_lit(dest, cap, &pos, &bb, &nb, (uint32_t)(257 + lc));
				if (z_lext[lc]) z_putb(dest, cap, &pos, &bb, &nb, (uint32_t)(best_len - z_lbase[lc]), z_lext[lc]);
				int dc = 0; while (dc < 29 && best_dist >= z_dbase[dc + 1]) dc++;
				z_put_rev(dest, cap, &pos, &bb, &nb, (uint32_t)dc, 5);
				if (z_dext[dc]) z_putb(dest, cap, &pos, &bb, &nb, (uint32_t)(best_dist - z_dbase[dc]), z_dext[dc]);
				i += best_len;
			} else { z_emit_lit(dest, cap, &pos, &bb, &nb, src[i++]); }
		}
		z_emit_lit(dest, cap, &pos, &bb, &nb, 256u);
		if (nb > 0) { if (pos < cap) dest[pos] = (uint8_t)(bb & 0xffu); pos++; }
	}
	if (pos + 4ul > cap) return -5;
	uint32_t ad = (uint32_t)adler32(1ul, src, (unsigned int)srcLen);
	cc_wbe32(dest + pos, ad); pos += 4ul;
	*destLen = (unsigned long)pos;
	return 0;
}
int compress(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen) {
	return compress2(dest, destLen, src, srcLen, 6);
}
static int z_getb(const uint8_t *src, size_t len, size_t *pos, uint32_t *bb, int *nb, int bits) {
	while (*nb < bits) { if (*pos >= len) return -1; *bb |= (uint32_t)src[(*pos)++] << *nb; *nb += 8; }
	uint32_t v = *bb & ((1u << bits) - 1u); *bb >>= bits; *nb -= bits; return (int)v;
}
static int z_dec_fixed_lit(const uint8_t *src, size_t len, size_t *pos, uint32_t *bb, int *nb) {
	uint32_t code = 0u;
	for (int b = 1; b <= 9; b++) {
		int bit = z_getb(src, len, pos, bb, nb, 1); if (bit < 0) return -1;
		code = (code << 1) | (uint32_t)bit;
		if (b == 7 && code <= 0x17u) return (int)(256u + code);
		if (b == 8 && code >= 0x30u && code <= 0xbfu) return (int)(code - 0x30u);
		if (b == 8 && code >= 0xc0u && code <= 0xc7u) return (int)(280u + (code - 0xc0u));
		if (b == 9 && code >= 0x190u && code <= 0x1ffu) return (int)(144u + (code - 0x190u));
	}
	return -1;
}
struct z_huff {
	uint16_t count[16];
	uint16_t sym[288];
};
static int z_huff_build(struct z_huff *h, const uint8_t *lens, int nsyms) {
	uint16_t offs[16];
	ios18_memset(h->count, 0, sizeof(h->count));
	for (int i = 0; i < nsyms; i++) if (lens[i] > 0 && lens[i] <= 15) h->count[lens[i]]++;
	int left = 1;
	for (int len = 1; len <= 15; len++) { left <<= 1; left -= h->count[len]; if (left < 0) return -1; }
	offs[1] = 0;
	for (int len = 1; len < 15; len++) offs[len + 1] = (uint16_t)(offs[len] + h->count[len]);
	for (int i = 0; i < nsyms; i++) if (lens[i] > 0 && lens[i] <= 15) h->sym[offs[lens[i]]++] = (uint16_t)i;
	return 0;
}
static int z_huff_dec(const struct z_huff *h, const uint8_t *src, size_t len, size_t *pos, uint32_t *bb, int *nb) {
	int code = 0, first = 0, index = 0;
	for (int l = 1; l <= 15; l++) {
		int bit = z_getb(src, len, pos, bb, nb, 1);
		if (bit < 0) return -1;
		code |= bit;
		int cnt = h->count[l];
		if (code - cnt < first) return (int)h->sym[index + (code - first)];
		index += cnt;
		first = (first + cnt) << 1;
		code <<= 1;
	}
	return -1;
}
static int z_inflate_raw(uint8_t *dest, size_t out_cap, size_t *out_len, const uint8_t *src, size_t src_len, size_t *src_used) {
	size_t pos = 0ul, out_pos = 0ul;
	uint32_t bb = 0u; int nb = 0, bfinal = 0;
	static const uint8_t cl_order[19] = { 16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15 };
	while (!bfinal) {
		bfinal = z_getb(src, src_len, &pos, &bb, &nb, 1);
		int btype = z_getb(src, src_len, &pos, &bb, &nb, 2);
		if (bfinal < 0 || btype < 0) return -3;
		if (btype == 0) {
			nb = 0; bb = 0u;
			if (pos + 4ul > src_len) return -3;
			uint32_t blen = (uint32_t)src[pos] | ((uint32_t)src[pos + 1] << 8);
			uint32_t bnlen = (uint32_t)src[pos + 2] | ((uint32_t)src[pos + 3] << 8);
			pos += 4ul;
			if ((blen ^ 0xffffu) != bnlen || pos + blen > src_len) return -3;
			if (out_pos + blen > out_cap) return -5;
			if (blen) ios18_memcpy(dest + out_pos, src + pos, blen);
			pos += blen; out_pos += blen;
		} else if (btype == 1 || btype == 2) {
			struct z_huff lit_h, dist_h;
			if (btype == 2) {
				int hlit = z_getb(src, src_len, &pos, &bb, &nb, 5);
				int hdist = z_getb(src, src_len, &pos, &bb, &nb, 5);
				int hclen = z_getb(src, src_len, &pos, &bb, &nb, 4);
				if (hlit < 0 || hdist < 0 || hclen < 0) return -3;
				int nlit = hlit + 257, ndist = hdist + 1, ncl = hclen + 4;
				if (nlit > 286 || ndist > 30) return -3;
				uint8_t cl_lens[19]; ios18_memset(cl_lens, 0, sizeof(cl_lens));
				for (int i = 0; i < ncl; i++) {
					int v = z_getb(src, src_len, &pos, &bb, &nb, 3);
					if (v < 0) return -3;
					cl_lens[cl_order[i]] = (uint8_t)v;
				}
				struct z_huff cl_h;
				if (z_huff_build(&cl_h, cl_lens, 19) != 0) return -3;
				uint8_t all_lens[320]; ios18_memset(all_lens, 0, sizeof(all_lens));
				int idx = 0, need = nlit + ndist;
				while (idx < need) {
					int sym = z_huff_dec(&cl_h, src, src_len, &pos, &bb, &nb);
					if (sym < 0) return -3;
					if (sym < 16) { all_lens[idx++] = (uint8_t)sym; }
					else if (sym == 16) {
						if (idx == 0) return -3;
						int rep = z_getb(src, src_len, &pos, &bb, &nb, 2);
						if (rep < 0) return -3;
						rep += 3; uint8_t prev = all_lens[idx - 1];
						if (idx + rep > need) return -3;
						while (rep--) all_lens[idx++] = prev;
					} else if (sym == 17) {
						int rep = z_getb(src, src_len, &pos, &bb, &nb, 3);
						if (rep < 0) return -3;
						rep += 3; if (idx + rep > need) return -3;
						while (rep--) all_lens[idx++] = 0u;
					} else if (sym == 18) {
						int rep = z_getb(src, src_len, &pos, &bb, &nb, 7);
						if (rep < 0) return -3;
						rep += 11; if (idx + rep > need) return -3;
						while (rep--) all_lens[idx++] = 0u;
					} else return -3;
				}
				if (z_huff_build(&lit_h, all_lens, nlit) != 0) return -3;
				if (z_huff_build(&dist_h, all_lens + nlit, ndist) != 0) return -3;
			}
			for (;;) {
				int sym = (btype == 1) ? z_dec_fixed_lit(src, src_len, &pos, &bb, &nb)
				                       : z_huff_dec(&lit_h, src, src_len, &pos, &bb, &nb);
				if (sym < 0) return -3;
				if (sym < 256) { if (out_pos >= out_cap) return -5; dest[out_pos++] = (uint8_t)sym; }
				else if (sym == 256) break;
				else if (sym <= 285) {
					int lc = sym - 257;
					int ex = z_lext[lc] ? z_getb(src, src_len, &pos, &bb, &nb, z_lext[lc]) : 0;
					if (ex < 0) return -3;
					uint32_t mlen = z_lbase[lc] + (uint32_t)ex;
					int dc = -1;
					if (btype == 1) {
						uint32_t d = 0u;
						for (int b = 0; b < 5; b++) { int bit = z_getb(src, src_len, &pos, &bb, &nb, 1); if (bit < 0) return -3; d = (d << 1) | (uint32_t)bit; }
						dc = (int)d;
					} else {
						dc = z_huff_dec(&dist_h, src, src_len, &pos, &bb, &nb);
					}
					if (dc < 0 || dc >= 30) return -3;
					int dex = z_dext[dc] ? z_getb(src, src_len, &pos, &bb, &nb, z_dext[dc]) : 0;
					if (dex < 0) return -3;
					uint32_t dist = z_dbase[dc] + (uint32_t)dex;
					if (dist == 0u || dist > out_pos) return -3;
					if (out_pos + mlen > out_cap) return -5;
					for (uint32_t k = 0u; k < mlen; k++) dest[out_pos + k] = dest[out_pos - dist + k];
					out_pos += mlen;
				} else return -3;
			}
		} else return -3;
	}
	if (src_used) *src_used = pos - (size_t)(nb / 8);
	*out_len = out_pos;
	return 0;
}
int uncompress(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen) {
	if (!dest || !destLen || !src || srcLen < 6ul) return -3;
	if ((src[0] & 0x0fu) != 8u || (((uint32_t)src[0] << 8) | src[1]) % 31u != 0u) return -3;
	size_t out_len = 0ul;
	int rc = z_inflate_raw(dest, *destLen, &out_len, src + 2, srcLen - 6ul, (size_t *)0);
	if (rc != 0) return rc;
	uint32_t want = cc_be32(src + srcLen - 4ul), got = (uint32_t)adler32(1ul, dest, (unsigned int)out_len);
	if (want != got) return -3;
	*destLen = (unsigned long)out_len;
	return 0;
}

/* Streaming zlib/gzip/raw-deflate z_stream API (ABI compatible with zlib 1.2) */
typedef struct z_stream_s {
	const uint8_t *next_in;
	unsigned int avail_in;
	unsigned long total_in;
	uint8_t *next_out;
	unsigned int avail_out;
	unsigned long total_out;
	const char *msg;
	void *state;
	void *zalloc;
	void *zfree;
	void *opaque;
	int data_type;
	unsigned long adler;
	unsigned long reserved;
} z_stream;
/* True multi-chunk streaming zlib/gzip/raw-deflate z_stream API (#533) */
struct z_st_priv {
	int mode; int wbits; int level; int done;
	uint8_t *in_buf; size_t in_len, in_cap;
	uint8_t *out_buf; size_t out_len, out_pos;
};
static int z_buf_append(uint8_t **buf, size_t *len, size_t *cap, const uint8_t *src, size_t n) {
	if (n == 0ul) return 0;
	if (*len + n > *cap) {
		size_t nc = (*cap == 0ul) ? 256ul : (*cap * 2ul);
		while (nc < *len + n) nc *= 2ul;
		uint8_t *nb = (uint8_t *)ios18_malloc(nc);
		if (!nb) return -4;
		if (*len && *buf) ios18_memcpy(nb, *buf, *len);
		if (*buf) ios18_free(*buf);
		*buf = nb; *cap = nc;
	}
	ios18_memcpy(*buf + *len, src, n);
	*len += n;
	return 0;
}
static void z_drain_out(z_stream *s, struct z_st_priv *p) {
	size_t rem = p->out_len - p->out_pos;
	if (rem == 0ul || s->avail_out == 0u) return;
	size_t take = (rem < s->avail_out) ? rem : s->avail_out;
	ios18_memcpy(s->next_out, p->out_buf + p->out_pos, take);
	p->out_pos += take;
	s->next_out += take; s->avail_out -= (unsigned int)take; s->total_out += (unsigned long)take;
}
int inflateInit2_(z_stream *s, int windowBits, const char *ver, int sz) {
	(void)ver; (void)sz; if (!s) return -2;
	struct z_st_priv *p = (struct z_st_priv *)ios18_calloc(1, sizeof(*p));
	if (!p) return -4;
	p->mode = 1; p->wbits = windowBits;
	s->state = p; s->total_in = 0ul; s->total_out = 0ul; s->msg = (const char *)0;
	return 0;
}
int inflateInit_(z_stream *s, const char *ver, int sz) { return inflateInit2_(s, 15, ver, sz); }
int inflate(z_stream *s, int flush) {
	if (!s || !s->state || !s->next_out) return -2;
	struct z_st_priv *p = (struct z_st_priv *)s->state;
	if (p->out_pos < p->out_len) {
		z_drain_out(s, p);
		if (p->out_pos == p->out_len && p->done) return 1;
		return 0; /* Z_OK */
	}
	if (p->done) return 1;
	if (s->avail_in > 0u && s->next_in) {
		if (z_buf_append(&p->in_buf, &p->in_len, &p->in_cap, s->next_in, s->avail_in) != 0) return -4;
		s->total_in += s->avail_in; s->next_in += s->avail_in; s->avail_in = 0u;
	}
	const uint8_t *in = p->in_buf; size_t in_len = p->in_len;
	if (!in || in_len == 0ul) return (flush == 4) ? -3 : 0;
	size_t hdr = 0ul, trl = 0ul; int is_gzip = 0, is_zlib = 0;
	if (p->wbits < 0) { hdr = 0ul; trl = 0ul; }
	else if (p->wbits > 15 && in_len >= 10ul && in[0] == 0x1fu && in[1] == 0x8bu && in[2] == 8u) {
		is_gzip = 1; uint8_t flg = in[3]; hdr = 10ul;
		if (flg & 4u) { if (hdr + 2ul > in_len) return (flush == 4) ? -3 : 0; hdr += 2ul + (size_t)in[hdr] + ((size_t)in[hdr + 1] << 8); }
		if (flg & 8u) { while (hdr < in_len && in[hdr] != 0u) hdr++; if (hdr >= in_len) return (flush == 4) ? -3 : 0; hdr++; }
		if (flg & 16u) { while (hdr < in_len && in[hdr] != 0u) hdr++; if (hdr >= in_len) return (flush == 4) ? -3 : 0; hdr++; }
		if (flg & 2u) hdr += 2ul;
		trl = 8ul;
		if (hdr + trl > in_len) return (flush == 4) ? -3 : 0;
	} else {
		is_zlib = 1; hdr = 2ul; trl = 4ul;
		if (in_len < 6ul) return (flush == 4) ? -3 : 0;
		if ((in[0] & 0x0fu) != 8u || (((uint32_t)in[0] << 8) | in[1]) % 31u != 0u) return -3;
	}
	/* Try inflating into dynamic buffer so small avail_out resumes cleanly */
	size_t cap = (in_len * 8ul > 1024ul) ? (in_len * 8ul) : 1024ul;
	if (s->avail_out > cap) cap = s->avail_out;
	uint8_t *tmp = (uint8_t *)0; size_t out_len = 0ul, used = 0ul; int rc = -5;
	for (int tries = 0; tries < 5 && rc == -5; tries++) {
		if (tmp) ios18_free(tmp);
		tmp = (uint8_t *)ios18_malloc(cap);
		if (!tmp) return -4;
		rc = z_inflate_raw(tmp, cap, &out_len, in + hdr, in_len - hdr - trl, &used);
		if (rc == -5) cap *= 2ul;
	}
	if (rc != 0) {
		if (tmp) ios18_free(tmp);
		if (flush != 4 && rc == -3) return 0; /* wait for more input chunks */
		return rc;
	}
	if (hdr + used + trl > in_len) {
		ios18_free(tmp);
		return (flush == 4) ? -3 : 0;
	}
	if (is_zlib) {
		uint32_t want = cc_be32(in + hdr + used), got = (uint32_t)adler32(1ul, tmp, (unsigned int)out_len);
		if (want != got) { ios18_free(tmp); return -3; }
		s->adler = got;
	} else if (is_gzip) {
		uint32_t want_crc = cc_le32(in + hdr + used), want_sz = cc_le32(in + hdr + used + 4ul);
		uint32_t got_crc = (uint32_t)crc32(0ul, tmp, (unsigned int)out_len);
		if (want_crc != got_crc || want_sz != (uint32_t)out_len) { ios18_free(tmp); return -3; }
		s->adler = got_crc;
	}
	p->out_buf = tmp; p->out_len = out_len; p->out_pos = 0ul; p->done = 1;
	z_drain_out(s, p);
	return (p->out_pos == p->out_len) ? 1 : 0;
}
int inflateEnd(z_stream *s) {
	if (!s) return -2;
	if (s->state) {
		struct z_st_priv *p = (struct z_st_priv *)s->state;
		if (p->in_buf) ios18_free(p->in_buf);
		if (p->out_buf) ios18_free(p->out_buf);
		ios18_free(p); s->state = (void *)0;
	}
	return 0;
}
int deflateInit2_(z_stream *s, int level, int method, int windowBits, int memLevel, int strategy, const char *ver, int sz) {
	(void)method; (void)memLevel; (void)strategy; (void)ver; (void)sz; if (!s) return -2;
	struct z_st_priv *p = (struct z_st_priv *)ios18_calloc(1, sizeof(*p));
	if (!p) return -4;
	p->mode = 2; p->wbits = windowBits; p->level = (level < 0) ? 6 : level;
	s->state = p; s->total_in = 0ul; s->total_out = 0ul; s->msg = (const char *)0;
	return 0;
}
int deflateInit_(z_stream *s, int level, const char *ver, int sz) { return deflateInit2_(s, level, 8, 15, 8, 0, ver, sz); }
unsigned long deflateBound(z_stream *s, unsigned long srcLen) { (void)s; return compressBound(srcLen) + 32ul; }
int deflate(z_stream *s, int flush) {
	if (!s || !s->state || !s->next_out) return -2;
	struct z_st_priv *p = (struct z_st_priv *)s->state;
	if (p->out_pos < p->out_len) {
		z_drain_out(s, p);
		return (p->out_pos == p->out_len && p->done) ? 1 : 0;
	}
	if (p->done) return 1;
	if (s->avail_in > 0u && s->next_in) {
		if (z_buf_append(&p->in_buf, &p->in_len, &p->in_cap, s->next_in, s->avail_in) != 0) return -4;
		s->total_in += s->avail_in; s->next_in += s->avail_in; s->avail_in = 0u;
	}
	if (flush != 4 /* Z_FINISH */) return 0; /* Z_OK: buffer until Z_FINISH */
	unsigned long zlen = compressBound(p->in_len);
	uint8_t *tmp = (uint8_t *)ios18_malloc(zlen);
	if (!tmp) return -4;
	int rc = compress2(tmp, &zlen, p->in_buf ? p->in_buf : (const uint8_t *)"", p->in_len, p->level);
	if (rc != 0) { ios18_free(tmp); return rc; }
	size_t raw_len = (zlen >= 6ul) ? (size_t)(zlen - 6ul) : 0ul;
	if (p->wbits < 0) {
		uint8_t *ob = (uint8_t *)ios18_malloc(raw_len ? raw_len : 1ul);
		if (!ob) { ios18_free(tmp); return -4; }
		if (raw_len) ios18_memcpy(ob, tmp + 2, raw_len);
		p->out_buf = ob; p->out_len = raw_len;
	} else if (p->wbits > 15) {
		uint8_t *ob = (uint8_t *)ios18_malloc(18ul + raw_len);
		if (!ob) { ios18_free(tmp); return -4; }
		uint8_t gh[10] = { 0x1f,0x8b,8,0, 0,0,0,0, 0,3 };
		ios18_memcpy(ob, gh, 10ul);
		if (raw_len) ios18_memcpy(ob + 10, tmp + 2, raw_len);
		uint32_t c = (uint32_t)crc32(0ul, p->in_buf ? p->in_buf : (const uint8_t *)"", (unsigned int)p->in_len);
		cc_wle32(ob + 10 + raw_len, c);
		cc_wle32(ob + 14 + raw_len, (uint32_t)p->in_len);
		s->adler = c;
		p->out_buf = ob; p->out_len = 18ul + raw_len;
	} else {
		p->out_buf = tmp; p->out_len = zlen; tmp = (uint8_t *)0;
		s->adler = adler32(1ul, p->in_buf ? p->in_buf : (const uint8_t *)"", (unsigned int)p->in_len);
	}
	if (tmp) ios18_free(tmp);
	p->out_pos = 0ul; p->done = 1;
	z_drain_out(s, p);
	return (p->out_pos == p->out_len) ? 1 : 0;
}
int deflateEnd(z_stream *s) {
	if (!s) return -2;
	if (s->state) {
		struct z_st_priv *p = (struct z_st_priv *)s->state;
		if (p->in_buf) ios18_free(p->in_buf);
		if (p->out_buf) ios18_free(p->out_buf);
		ios18_free(p); s->state = (void *)0;
	}
	return 0;
}

/* ==== #534: Unified Apple ARM64 zero-cost EH unwinder (C++20 + ObjC), Itanium RTTI, Net/POSIX & Crypto ==== */
#define A64_CXA_EXC_MAGIC 0x4358414558435054ull /* "CXAEXCPT" */
struct a64_eh_ctx {
	uint64_t x[10];   /* x19..x28  +0..+79   */
	uint64_t d[8];    /* d8..d15   +80..+143 */
	uint64_t fp;      /* x29       +144      */
	uint64_t lr;      /* x30       +152      */
	uint64_t sp;      /*           +160      */
	uint64_t pc;      /* lp        +168      */
	uint64_t exc;     /* x0        +176      */
	uint64_t sel;     /* x1        +184      */
};
struct cxa_exc_hdr {
	uint64_t magic;
	const void *tinfo;
	void (*dtor)(void *);
	int refcount;
	uint8_t rethrown;
	uint8_t pad[3];
	uint64_t adjusted_ptr;
	uint64_t thrown_ptr;
};
struct a64_cxa_stack {
	struct cxa_exc_hdr *hdrs[16];
	uint32_t depth;
};
static uint32_t g_cxa_key = 0u;
static struct a64_cxa_stack g_main_cxa;
static int (*g_eh_objc_match)(void *exc, const void *ehtype_ptr) = (int (*)(void *, const void *))0;
static void (*g_eh_objc_uncaught)(void *exc) = (void (*)(void *))0;
static void (*g_std_terminate)(void) = (void (*)(void))0;

void a64_eh_register_objc(int (*matcher)(void *exc, const void *ehtype_ptr), void (*uncaught)(void *exc)) {
	g_eh_objc_match = matcher;
	g_eh_objc_uncaught = uncaught;
}
static struct a64_cxa_stack *cur_cxa(void) {
	if (g_cxa_key == 0u) return &g_main_cxa;
	struct a64_cxa_stack *st = (struct a64_cxa_stack *)ios18_pthread_getspecific(g_cxa_key);
	if (!st) {
		st = (struct a64_cxa_stack *)ios18_calloc(1, sizeof(*st));
		if (!st) return &g_main_cxa;
		(void)ios18_pthread_setspecific(g_cxa_key, st);
	}
	return st;
}
static void ensure_cxa_key(void) {
	if (g_cxa_key == 0u) {
		uint32_t k = 0u;
		if (ios18_pthread_key_create(&k, ios18_free) == 0) g_cxa_key = k;
	}
}
static struct cxa_exc_hdr *cxa_hdr_of(void *exc) {
	if (!exc || ((size_t)exc & 7ul) != 0ul || (size_t)exc < 0x10000ul) return (struct cxa_exc_hdr *)0;
	struct cxa_exc_hdr *h = ((struct cxa_exc_hdr *)exc) - 1;
	return (h->magic == A64_CXA_EXC_MAGIC) ? h : (struct cxa_exc_hdr *)0;
}

/* Itanium C++ ABI RTTI vtables & fundamental type_info */
static void rtti_stub(void) {}
void *_ZTVN10__cxxabiv123__fundamental_type_infoE[6] = { (void *)0, (void *)0, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub };
void *_ZTVN10__cxxabiv117__class_type_infoE[6]       = { (void *)0, (void *)0, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub };
void *_ZTVN10__cxxabiv120__si_class_type_infoE[6]    = { (void *)0, (void *)0, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub };
void *_ZTVN10__cxxabiv121__vmi_class_type_infoE[6]   = { (void *)0, (void *)0, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub };
void *_ZTVN10__cxxabiv119__pointer_type_infoE[6]     = { (void *)0, (void *)0, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub };
void *_ZTVN10__cxxabiv116__enum_type_infoE[6]        = { (void *)0, (void *)0, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub, (void *)rtti_stub };

struct rtti_basic { const void *vtbl; const char *name; };
struct rtti_ptr   { const void *vtbl; const char *name; uint32_t flags; uint32_t pad; const void *pointee; };
struct rtti_si    { const void *vtbl; const char *name; const void *base; };
struct rtti_base  { const void *base; long off_flags; };
struct rtti_vmi   { const void *vtbl; const char *name; uint32_t flags; uint32_t nbase; struct rtti_base bases[1]; };

const struct rtti_basic _ZTIv = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "v" };
const struct rtti_basic _ZTIb = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "b" };
const struct rtti_basic _ZTIc = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "c" };
const struct rtti_basic _ZTIi = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "i" };
const struct rtti_basic _ZTIj = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "j" };
const struct rtti_basic _ZTIl = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "l" };
const struct rtti_basic _ZTIm = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "m" };
const struct rtti_basic _ZTIf = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "f" };
const struct rtti_basic _ZTId = { &_ZTVN10__cxxabiv123__fundamental_type_infoE[2], "d" };
const struct rtti_ptr  _ZTIPv  = { &_ZTVN10__cxxabiv119__pointer_type_infoE[2], "Pv", 0u, 0u, &_ZTIv };
const struct rtti_ptr  _ZTIPKc = { &_ZTVN10__cxxabiv119__pointer_type_infoE[2], "PKc", 1u, 0u, &_ZTIc };

void _ZNSt9exceptionD2Ev(void *self) { (void)self; }
void _ZNSt9exceptionD1Ev(void *self) { (void)self; }
void _ZNSt9exceptionD0Ev(void *self) { ios18_free(self); }
const char *_ZNKSt9exception4whatEv(const void *self) { (void)self; return "std::exception"; }
const struct rtti_basic _ZTISt9exception = { &_ZTVN10__cxxabiv117__class_type_infoE[2], "St9exception" };
void *_ZTVSt9exception[5] = { (void *)0, (void *)&_ZTISt9exception, (void *)_ZNSt9exceptionD1Ev, (void *)_ZNSt9exceptionD0Ev, (void *)_ZNKSt9exception4whatEv };

static int rtti_name_eq(const void *a, const void *b) {
	if (a == b) return 1;
	if (!a || !b) return 0;
	const struct rtti_basic *ra = (const struct rtti_basic *)a, *rb = (const struct rtti_basic *)b;
	/* Apple ARM64 libc++abi sets bit 63 (_LIBCPP_NONUNIQUE_RTTI_BIT) on non-unique RTTI names. */
	const char *na = (const char *)(size_t)((uint64_t)(size_t)ra->name & 0x7fffffffffffffffull);
	const char *nb = (const char *)(size_t)((uint64_t)(size_t)rb->name & 0x7fffffffffffffffull);
	return (na && nb && ios18_strcmp(na, nb) == 0);
}
static int cxa_match_type(const void *catch_ti, const void *thrown_ti, uint64_t obj, uint64_t *out_adj, int depth) {
	if (!catch_ti || !thrown_ti || depth > 16) return 0;
	if (rtti_name_eq(catch_ti, thrown_ti)) { *out_adj = obj; return 1; }
	const void *cvt = *(const void *const *)catch_ti;
	const void *tvt = *(const void *const *)thrown_ti;
	if (cvt == &_ZTVN10__cxxabiv119__pointer_type_infoE[2] && tvt == &_ZTVN10__cxxabiv119__pointer_type_infoE[2]) {
		const struct rtti_ptr *cp = (const struct rtti_ptr *)catch_ti;
		const struct rtti_ptr *tp = (const struct rtti_ptr *)thrown_ti;
		if ((tp->flags & 1u) && !(cp->flags & 1u)) return 0; /* cannot strip const */
		if (rtti_name_eq(cp->pointee, &_ZTIv)) { *out_adj = obj; return 1; }
		uint64_t tmp = 0ull;
		if (cxa_match_type(cp->pointee, tp->pointee, obj, &tmp, depth + 1)) { *out_adj = tmp; return 1; }
		return 0;
	}
	if (tvt == &_ZTVN10__cxxabiv120__si_class_type_infoE[2]) {
		const struct rtti_si *si = (const struct rtti_si *)thrown_ti;
		return cxa_match_type(catch_ti, si->base, obj, out_adj, depth + 1);
	}
	if (tvt == &_ZTVN10__cxxabiv121__vmi_class_type_infoE[2]) {
		const struct rtti_vmi *vmi = (const struct rtti_vmi *)thrown_ti;
		for (uint32_t i = 0u; i < vmi->nbase && i < 16u; i++) {
			const struct rtti_base *bi = &vmi->bases[i];
			if ((bi->off_flags & 2l) == 0l) continue; /* non-public base */
			long off = bi->off_flags >> 8;
			uint64_t sub = obj;
			if (bi->off_flags & 1l) { /* virtual base */
				const uint8_t *vtbl = *(const uint8_t *const *)(size_t)obj;
				long vboff = *(const long *)(vtbl + off);
				sub = (uint64_t)((long)obj + vboff);
			} else {
				sub = (uint64_t)((long)obj + off);
			}
			if (cxa_match_type(catch_ti, bi->base, sub, out_adj, depth + 1)) return 1;
		}
	}
	return 0;
}
void *__dynamic_cast(const void *src, const void *src_ti, const void *dst_ti, long hint) {
	(void)src_ti; (void)hint;
	if (!src || !dst_ti) return (void *)0;
	const uint8_t *vtbl = *(const uint8_t *const *)src;
	if (!vtbl) return (void *)0;
	long off_to_top = *(const long *)(vtbl - 16);
	const void *complete_ti = *(const void *const *)(vtbl - 8);
	uint64_t complete_obj = (uint64_t)((long)(size_t)src + off_to_top);
	uint64_t adj = 0ull;
	return cxa_match_type(dst_ti, complete_ti, complete_obj, &adj, 0) ? (void *)(size_t)adj : (void *)0;
}

/* Mach-O __unwind_info + __gcc_except_tab parser */
struct a64_mh64 { uint32_t magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved; };
struct a64_lc_h { uint32_t cmd, cmdsize; };
struct a64_sg64 { uint32_t cmd, cmdsize; char segname[16]; uint64_t vmaddr, vmsize, fileoff, filesize; uint32_t maxprot, initprot, nsects, flags; };
struct a64_sc64 { char sectname[16], segname[16]; uint64_t addr, size; uint32_t offset, align, reloff, nreloc, flags, r1, r2, r3; };

static uint64_t a64_eh_uleb(const uint8_t **pp) {
	uint64_t v = 0ull; uint32_t sh = 0u;
	for (;;) { uint8_t b = *(*pp)++; v |= (uint64_t)(b & 0x7fu) << sh; if (!(b & 0x80u)) break; sh += 7u; }
	return v;
}
static long a64_eh_sleb(const uint8_t **pp) {
	uint64_t v = 0ull; uint32_t sh = 0u; uint8_t b;
	do { b = *(*pp)++; v |= (uint64_t)(b & 0x7fu) << sh; sh += 7u; } while (b & 0x80u);
	if (sh < 64u && (b & 0x40u)) v |= ~((1ull << sh) - 1ull);
	return (long)v;
}
static uint64_t a64_eh_read_enc(const uint8_t **pp, uint8_t enc, uint64_t base_pc) {
	if (enc == 0xffu) return 0ull;
	const uint8_t *orig = *pp; uint64_t val = 0ull;
	switch (enc & 0x0fu) {
	case 0x00u: val = *(const uint64_t *)orig; *pp += 8; break;
	case 0x01u: val = a64_eh_uleb(pp); break;
	case 0x02u: val = (uint64_t)*(const uint16_t *)orig; *pp += 2; break;
	case 0x03u: val = (uint64_t)*(const uint32_t *)orig; *pp += 4; break;
	case 0x04u: val = *(const uint64_t *)orig; *pp += 8; break;
	case 0x09u: val = (uint64_t)a64_eh_sleb(pp); break;
	case 0x0au: val = (uint64_t)(long)*(const int16_t *)orig; *pp += 2; break;
	case 0x0bu: val = (uint64_t)(long)*(const int32_t *)orig; *pp += 4; break;
	case 0x0cu: val = *(const uint64_t *)orig; *pp += 8; break;
	default: return 0ull;
	}
	if (val == 0ull) return 0ull;
	uint8_t rel = enc & 0x70u;
	if (rel == 0x10u) val += (uint64_t)(size_t)orig;
	else if (rel == 0x30u) val += base_pc;
	if (enc & 0x80u) val = *(const uint64_t *)(size_t)val;
	return val;
}
static int a64_eh_find_unwind(uint64_t ret_pc, uint64_t *out_fstart, uint32_t *out_enc, const uint8_t **out_lsda) {
	*out_fstart = 0ull; *out_enc = 0u; *out_lsda = (const uint8_t *)0;
	uint32_t nimg = ios18_dyld_image_count();
	const struct a64_mh64 *hit_mh = (const struct a64_mh64 *)0;
	const uint8_t *ui = (const uint8_t *)0; uint32_t ui_sz = 0u;
	for (uint32_t i = 0u; i < nimg; i++) {
		const struct a64_mh64 *mh = (const struct a64_mh64 *)ios18_dyld_get_image_header(i);
		if (!mh || mh->magic != 0xfeedfacfu) continue;
		uint64_t slide = 0ull; int in_img = 0;
		const uint8_t *cand_ui = (const uint8_t *)0; uint32_t cand_sz = 0u;
		const uint8_t *p = (const uint8_t *)(mh + 1);
		for (uint32_t c = 0u; c < mh->ncmds; c++) {
			const struct a64_lc_h *lc = (const struct a64_lc_h *)p; if (lc->cmdsize < 8u) break;
			if (lc->cmd == 0x19u && lc->cmdsize >= sizeof(struct a64_sg64)) {
				const struct a64_sg64 *sg = (const struct a64_sg64 *)p;
				if (sg->fileoff == 0ull && sg->filesize > 0ull) { slide = (uint64_t)(size_t)mh - sg->vmaddr; break; }
			}
			p += lc->cmdsize;
		}
		p = (const uint8_t *)(mh + 1);
		for (uint32_t c = 0u; c < mh->ncmds; c++) {
			const struct a64_lc_h *lc = (const struct a64_lc_h *)p; if (lc->cmdsize < 8u) break;
			if (lc->cmd == 0x19u && lc->cmdsize >= sizeof(struct a64_sg64)) {
				const struct a64_sg64 *sg = (const struct a64_sg64 *)p;
				uint64_t s0 = sg->vmaddr + slide;
				if ((sg->initprot & 4u) && ret_pc >= s0 && ret_pc < s0 + sg->vmsize) in_img = 1;
				const struct a64_sc64 *sc = (const struct a64_sc64 *)(sg + 1);
				for (uint32_t s = 0u; s < sg->nsects; s++) {
					if (ios18_strncmp(sc[s].segname, "__TEXT", 6) == 0 &&
					    ios18_strncmp(sc[s].sectname, "__unwind_info", 13) == 0) {
						cand_ui = (const uint8_t *)(size_t)(sc[s].addr + slide);
						cand_sz = (uint32_t)sc[s].size;
					}
				}
			}
			p += lc->cmdsize;
		}
		if (in_img) { hit_mh = mh; ui = cand_ui; ui_sz = cand_sz; break; }
	}
	if (!hit_mh || !ui || ui_sz < 28u || *(const uint32_t *)ui != 1u) return -1;
	uint32_t common_off = *(const uint32_t *)(ui + 4), common_cnt = *(const uint32_t *)(ui + 8);
	uint32_t idx_off = *(const uint32_t *)(ui + 20), idx_cnt = *(const uint32_t *)(ui + 24);
	if (idx_cnt < 2u || idx_off + idx_cnt * 12u > ui_sz) return -1;
	uint32_t target = (uint32_t)(ret_pc - (uint64_t)(size_t)hit_mh);
	int chosen = -1;
	for (uint32_t i = 0u; i + 1u < idx_cnt; i++) {
		uint32_t f0 = *(const uint32_t *)(ui + idx_off + i * 12u);
		uint32_t f1 = *(const uint32_t *)(ui + idx_off + (i + 1u) * 12u);
		if (target >= f0 && target < f1) { chosen = (int)i; break; }
	}
	if (chosen < 0) return -1;
	uint32_t page_base = *(const uint32_t *)(ui + idx_off + (uint32_t)chosen * 12u);
	uint32_t sl_off = *(const uint32_t *)(ui + idx_off + (uint32_t)chosen * 12u + 4u);
	uint32_t lsda_begin = *(const uint32_t *)(ui + idx_off + (uint32_t)chosen * 12u + 8u);
	uint32_t lsda_end = *(const uint32_t *)(ui + idx_off + ((uint32_t)chosen + 1u) * 12u + 8u);
	if (!sl_off || sl_off + 8u > ui_sz) return -1;
	const uint8_t *sl = ui + sl_off;
	uint32_t kind = *(const uint32_t *)sl, ent_foff = 0u, enc = 0u; int found = 0;
	if (kind == 2u) {
		uint16_t eoff = *(const uint16_t *)(sl + 4), ecnt = *(const uint16_t *)(sl + 6);
		for (uint32_t i = 0u; i < ecnt; i++) {
			uint32_t fo = *(const uint32_t *)(sl + eoff + i * 8u);
			uint32_t en = *(const uint32_t *)(sl + eoff + i * 8u + 4u);
			if (fo <= target) { ent_foff = fo; enc = en; found = 1; } else break;
		}
	} else if (kind == 3u) {
		uint16_t eoff = *(const uint16_t *)(sl + 4), ecnt = *(const uint16_t *)(sl + 6), encoff = *(const uint16_t *)(sl + 8);
		for (uint32_t i = 0u; i < ecnt; i++) {
			uint32_t w = *(const uint32_t *)(sl + eoff + i * 4u);
			uint32_t fo = page_base + (w & 0x00ffffffu), ei = w >> 24;
			if (fo <= target) {
				ent_foff = fo;
				enc = (ei < common_cnt) ? *(const uint32_t *)(ui + common_off + ei * 4u)
				                        : *(const uint32_t *)(sl + encoff + (ei - common_cnt) * 4u);
				found = 1;
			} else break;
		}
	}
	if (!found) return -1;
	*out_fstart = (uint64_t)(size_t)hit_mh + ent_foff;
	*out_enc = enc;
	if ((enc & 0x40000000u) && lsda_end > lsda_begin && lsda_end <= ui_sz) {
		for (uint32_t lo = lsda_begin; lo + 8u <= lsda_end; lo += 8u) {
			if (*(const uint32_t *)(ui + lo) == ent_foff && *(const uint32_t *)(ui + lo + 4u) != 0u) {
				*out_lsda = (const uint8_t *)hit_mh + *(const uint32_t *)(ui + lo + 4u);
				break;
			}
		}
	}
	return 0;
}
static int a64_eh_match_lsda(const uint8_t *lsda, uint64_t fstart, uint64_t ret_pc, void *exc, uint64_t *out_lp, uint64_t *out_sel) {
	if (!lsda) return 0;
	struct cxa_exc_hdr *ch = cxa_hdr_of(exc);
	const uint8_t *p = lsda;
	uint8_t lp_enc = *p++;
	uint64_t lp_start = (lp_enc == 0xffu) ? fstart : a64_eh_read_enc(&p, lp_enc, fstart);
	uint8_t tt_enc = *p++;
	const uint8_t *tt_end = (const uint8_t *)0;
	if (tt_enc != 0xffu) { uint64_t tt_off = a64_eh_uleb(&p); tt_end = p + tt_off; }
	uint8_t cs_enc = *p++;
	uint64_t cs_len = a64_eh_uleb(&p);
	const uint8_t *cs_end = p + cs_len, *act_tab = cs_end;
	uint64_t match_off = (ret_pc - 1ull) - fstart;
	uint32_t esz = ((tt_enc & 0x0fu) == 0x03u || (tt_enc & 0x0fu) == 0x0bu) ? 4u
	             : ((tt_enc & 0x0fu) == 0x02u || (tt_enc & 0x0fu) == 0x0au) ? 2u : 8u;
	while (p < cs_end) {
		uint64_t cs_start = a64_eh_read_enc(&p, cs_enc, 0ull);
		uint64_t cs_size  = a64_eh_read_enc(&p, cs_enc, 0ull);
		uint64_t cs_lp    = a64_eh_read_enc(&p, cs_enc, 0ull);
		uint64_t action   = a64_eh_uleb(&p);
		if (match_off >= cs_start && match_off < cs_start + cs_size) {
			if (cs_lp == 0ull) return 0;
			uint64_t lp = lp_start + cs_lp;
			if (action == 0ull) { *out_lp = lp; *out_sel = 0ull; return 1; }
			const uint8_t *a = act_tab + (action - 1ull);
			int has_cleanup = 0;
			for (uint32_t guard = 0u; guard < 32u; guard++) {
				long tidx = a64_eh_sleb(&a);
				const uint8_t *next_pos = a;
				long next_off = a64_eh_sleb(&a);
				if (tidx == 0) { has_cleanup = 1; }
				else if (tidx > 0 && tt_end) {
					const uint8_t *tp = tt_end - (size_t)tidx * esz;
					uint64_t ptr = a64_eh_read_enc(&tp, tt_enc, 0ull);
					if (ptr == 0ull) { *out_lp = lp; *out_sel = (uint64_t)tidx; return 1; } /* catch(...) / @catch(...) */
					if (ch) {
						uint64_t adj = 0ull;
						if (cxa_match_type((const void *)(size_t)ptr, ch->tinfo, ch->thrown_ptr, &adj, 0)) {
							ch->adjusted_ptr = adj;
							*out_lp = lp; *out_sel = (uint64_t)tidx; return 1;
						}
					} else if (g_eh_objc_match && g_eh_objc_match(exc, (const void *)(size_t)ptr)) {
						*out_lp = lp; *out_sel = (uint64_t)tidx; return 1;
					}
				}
				if (next_off == 0) break;
				a = next_pos + next_off;
			}
			if (has_cleanup) { *out_lp = lp; *out_sel = 0ull; return 1; }
			return 0;
		}
	}
	return 0;
}
static void a64_eh_restore_regs(struct a64_eh_ctx *ctx, uint64_t fp, uint32_t enc) {
	uint32_t mask = enc & 0x00000fffu; uint64_t p = fp;
	if (mask & 0x001u) { p -= 16ull; ctx->x[1] = *(uint64_t *)(size_t)p; ctx->x[0] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x002u) { p -= 16ull; ctx->x[3] = *(uint64_t *)(size_t)p; ctx->x[2] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x004u) { p -= 16ull; ctx->x[5] = *(uint64_t *)(size_t)p; ctx->x[4] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x008u) { p -= 16ull; ctx->x[7] = *(uint64_t *)(size_t)p; ctx->x[6] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x010u) { p -= 16ull; ctx->x[9] = *(uint64_t *)(size_t)p; ctx->x[8] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x100u) { p -= 16ull; ctx->d[1] = *(uint64_t *)(size_t)p; ctx->d[0] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x200u) { p -= 16ull; ctx->d[3] = *(uint64_t *)(size_t)p; ctx->d[2] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x400u) { p -= 16ull; ctx->d[5] = *(uint64_t *)(size_t)p; ctx->d[4] = *(uint64_t *)(size_t)(p + 8ull); }
	if (mask & 0x800u) { p -= 16ull; ctx->d[7] = *(uint64_t *)(size_t)p; ctx->d[6] = *(uint64_t *)(size_t)(p + 8ull); }
}
int a64_eh_unwind_do(void *exc, struct a64_eh_ctx *ctx, int skip_first) {
	uint64_t cur_fp = ctx->fp, cur_lr = ctx->lr, cur_sp = ctx->sp;
	for (uint32_t depth = 0u; depth < 64u; depth++) {
		if (cur_lr == 0ull) break;
		uint64_t fstart = 0ull, lp = 0ull, sel = 0ull; uint32_t enc = 0u; const uint8_t *lsda = (const uint8_t *)0;
		if (a64_eh_find_unwind(cur_lr - 1ull, &fstart, &enc, &lsda) != 0) break;
		uint32_t mode = (enc >> 24) & 0x0fu;
		if (!(skip_first && depth == 0u) && lsda) {
			if (a64_eh_match_lsda(lsda, fstart, cur_lr, exc, &lp, &sel)) {
				ctx->fp = cur_fp; ctx->sp = cur_sp; ctx->pc = lp;
				ctx->exc = (uint64_t)(size_t)exc; ctx->sel = sel;
				return 1;
			}
		}
		if (mode == 0x04u) {
			if (cur_fp == 0ull || (cur_fp & 7ull) != 0ull) break;
			a64_eh_restore_regs(ctx, cur_fp, enc);
			uint64_t next_fp = *(const uint64_t *)(size_t)cur_fp;
			uint64_t next_lr = *(const uint64_t *)(size_t)(cur_fp + 8ull);
			cur_sp = cur_fp + 16ull; cur_fp = next_fp; cur_lr = next_lr;
		} else if (mode == 0x02u && depth == 0u) {
			cur_sp += ((enc >> 12) & 0xfffu) * 16u; break;
		} else break;
	}
	if (!cxa_hdr_of(exc) && g_eh_objc_uncaught) g_eh_objc_uncaught(exc);
	sys_exit(0xef);
	return 0;
}
void _ZSt9terminatev(void) {
	if (g_std_terminate) g_std_terminate();
	sys_exit(0xed);
}
void _ZSt10unexpectedv(void) { _ZSt9terminatev(); }
void *__cxa_allocate_exception(size_t thrown_size) {
	size_t total = sizeof(struct cxa_exc_hdr) + ((thrown_size + 15ul) & ~15ul);
	struct cxa_exc_hdr *h = (struct cxa_exc_hdr *)ios18_calloc(1, total);
	if (!h) _ZSt9terminatev();
	h->magic = A64_CXA_EXC_MAGIC;
	return (void *)(h + 1);
}
void __cxa_free_exception(void *thrown) {
	struct cxa_exc_hdr *h = cxa_hdr_of(thrown);
	if (h) ios18_free(h);
}
void cxa_prep_throw(void *thrown, const void *tinfo, void (*dtor)(void *)) {
	struct cxa_exc_hdr *h = cxa_hdr_of(thrown);
	if (h) {
		h->tinfo = tinfo; h->dtor = dtor; h->refcount = 0; h->rethrown = 0u;
		h->thrown_ptr = (uint64_t)(size_t)thrown; h->adjusted_ptr = h->thrown_ptr;
	}
}
void *cxa_pop_for_rethrow(void) {
	struct a64_cxa_stack *st = cur_cxa();
	if (st->depth > 0u) {
		struct cxa_exc_hdr *h = st->hdrs[st->depth - 1u];
		h->rethrown = 1u;
		return (void *)(size_t)h->thrown_ptr;
	}
	_ZSt9terminatev();
	return (void *)0;
}
void *__cxa_begin_catch(void *exc) {
	struct cxa_exc_hdr *h = cxa_hdr_of(exc);
	if (!h) return exc;
	ensure_cxa_key();
	struct a64_cxa_stack *st = cur_cxa();
	__atomic_add_fetch(&h->refcount, 1, __ATOMIC_ACQ_REL);
	__atomic_store_n(&h->rethrown, 0u, __ATOMIC_RELEASE);
	if (st->depth < 16u) st->hdrs[st->depth++] = h;
	return (void *)(size_t)h->adjusted_ptr;
}
void __cxa_end_catch(void) {
	struct a64_cxa_stack *st = cur_cxa();
	if (st->depth == 0u) return;
	struct cxa_exc_hdr *h = st->hdrs[--st->depth];
	st->hdrs[st->depth] = (struct cxa_exc_hdr *)0;
	if (h && __atomic_sub_fetch(&h->refcount, 1, __ATOMIC_ACQ_REL) <= 0 &&
	    __atomic_load_n(&h->rethrown, __ATOMIC_ACQUIRE) == 0u) {
		void (*dtor)(void *) = h->dtor;
		void *tp = (void *)(size_t)h->thrown_ptr;
		if (dtor) dtor(tp);
		h->magic = 0ull;
		ios18_free(h);
	}
}
void *__cxa_get_exception_ptr(void *exc) {
	struct cxa_exc_hdr *h = cxa_hdr_of(exc);
	return h ? (void *)(size_t)h->adjusted_ptr : exc;
}
const void *__cxa_current_exception_type(void) {
	struct a64_cxa_stack *st = cur_cxa();
	return (st->depth > 0u && st->hdrs[st->depth - 1u]) ? st->hdrs[st->depth - 1u]->tinfo : (const void *)0;
}
int __gxx_personality_v0(void) { return 0; }
void _Unwind_DeleteException(void *exc) { (void)exc; }

__asm__(
	".text\n"
	".align 4\n"
	".globl _a64_eh_launch\n"
	"_a64_eh_launch:\n"
	"    mov x3, sp\n"
	"    sub sp, sp, #192\n"
	"    stp x19, x20, [sp, #0]\n"
	"    stp x21, x22, [sp, #16]\n"
	"    stp x23, x24, [sp, #32]\n"
	"    stp x25, x26, [sp, #48]\n"
	"    stp x27, x28, [sp, #64]\n"
	"    stp d8,  d9,  [sp, #80]\n"
	"    stp d10, d11, [sp, #96]\n"
	"    stp d12, d13, [sp, #112]\n"
	"    stp d14, d15, [sp, #128]\n"
	"    stp x29, x30, [sp, #144]\n"
	"    str x3, [sp, #160]\n"
	"    mov x1, sp\n"
	"    bl _a64_eh_unwind_do\n"
	"    cbz w0, L_a64_eh_fail\n"
	"    ldp x19, x20, [sp, #0]\n"
	"    ldp x21, x22, [sp, #16]\n"
	"    ldp x23, x24, [sp, #32]\n"
	"    ldp x25, x26, [sp, #48]\n"
	"    ldp x27, x28, [sp, #64]\n"
	"    ldp d8,  d9,  [sp, #80]\n"
	"    ldp d10, d11, [sp, #96]\n"
	"    ldp d12, d13, [sp, #112]\n"
	"    ldp d14, d15, [sp, #128]\n"
	"    ldr x29, [sp, #144]\n"
	"    ldr x16, [sp, #168]\n"
	"    ldr x0,  [sp, #176]\n"
	"    ldr x1,  [sp, #184]\n"
	"    ldr x17, [sp, #160]\n"
	"    mov sp, x17\n"
	"    br x16\n"
	"L_a64_eh_fail:\n"
	"    bl __ZSt9terminatev\n"
	"\n"
	".align 4\n"
	".globl __Unwind_Resume\n"
	"__Unwind_Resume:\n"
	"    mov x2, #1\n"
	"    b _a64_eh_launch\n"
	"\n"
	".align 4\n"
	".globl ___cxa_throw\n"
	"___cxa_throw:\n"
	"    stp x29, x30, [sp, #-32]!\n"
	"    str x0, [sp, #16]\n"
	"    bl _cxa_prep_throw\n"
	"    ldr x0, [sp, #16]\n"
	"    ldp x29, x30, [sp], #32\n"
	"    mov x2, #0\n"
	"    b _a64_eh_launch\n"
	"\n"
	".align 4\n"
	".globl ___cxa_rethrow\n"
	"___cxa_rethrow:\n"
	"    stp x29, x30, [sp, #-16]!\n"
	"    bl _cxa_pop_for_rethrow\n"
	"    ldp x29, x30, [sp], #16\n"
	"    mov x2, #0\n"
	"    b _a64_eh_launch\n"
);

/* Network address / byte-order / DNS / poll / shutdown / sockname helpers (#534) */
uint16_t htons(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
uint16_t ntohs(uint16_t v) { return htons(v); }
uint32_t htonl(uint32_t v) { return ((v & 0xffu) << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | (v >> 24); }
uint32_t ntohl(uint32_t v) { return htonl(v); }

int poll(void *fds, uint32_t nfds, int timeout) { return sys_poll(fds, nfds, timeout); }
int shutdown(int s, int how) { int e = 0; return (int)sc6(134, s, how, 0, 0, 0, 0, &e); }
int getsockname(int s, void *addr, uint32_t *len) { int e = 0; return (int)sc6(32, s, (long)addr, (long)len, 0, 0, 0, &e); }
int getpeername(int s, void *addr, uint32_t *len) { int e = 0; return (int)sc6(31, s, (long)addr, (long)len, 0, 0, 0, &e); }
int getsockopt(int s, int lv, int nm, void *v, uint32_t *vl) { int e = 0; return (int)sc6(118, s, lv, nm, (long)v, (long)vl, 0, &e); }
int select(int nfds, void *rfds, void *wfds, void *efds, void *tv) { int e = 0; return (int)sc6(93, nfds, (long)rfds, (long)wfds, (long)efds, (long)tv, 0, &e); }

static int hex_nibble(char c) {
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
	return -1;
}
int inet_pton(int af, const char *src, void *dst) {
	if (!src || !dst) return 0;
	if (af == 2 /* AF_INET */) {
		uint8_t out[4]; const char *p = src;
		for (int i = 0; i < 4; i++) {
			if (!(*p >= '0' && *p <= '9')) return 0;
			int v = 0; while (*p >= '0' && *p <= '9') { v = v * 10 + (*p++ - '0'); if (v > 255) return 0; }
			out[i] = (uint8_t)v;
			if (i < 3) { if (*p++ != '.') return 0; }
		}
		if (*p != '\0') return 0;
		ios18_memcpy(dst, out, 4); return 1;
	}
	if (af == 30 /* AF_INET6 */) {
		uint16_t head[8] = {0}, tail[8] = {0}; int nh = 0, nt = 0, seen_dc = 0;
		const char *p = src;
		if (p[0] == ':' && p[1] == ':') { seen_dc = 1; p += 2; }
		while (*p) {
			if (!seen_dc && *p == ':') { if (p[1] == ':') { seen_dc = 1; p += 2; continue; } p++; }
			uint32_t v = 0u; int digs = 0;
			while (hex_nibble(*p) >= 0) { v = (v << 4) | (uint32_t)hex_nibble(*p++); digs++; if (digs > 4) return 0; }
			if (digs == 0) return 0;
			if (seen_dc) { if (nt >= 8) return 0; tail[nt++] = (uint16_t)v; }
			else { if (nh >= 8) return 0; head[nh++] = (uint16_t)v; }
			if (*p == ':') {
				if (p[1] == ':') { if (seen_dc) return 0; seen_dc = 1; p += 2; }
				else p++;
			} else if (*p != '\0') return 0;
		}
		if (!seen_dc && nh != 8) return 0;
		if (seen_dc && nh + nt > 7) return 0;
		uint8_t out[16]; ios18_memset(out, 0, 16);
		for (int i = 0; i < nh; i++) { out[i * 2] = (uint8_t)(head[i] >> 8); out[i * 2 + 1] = (uint8_t)head[i]; }
		for (int i = 0; i < nt; i++) { int k = 8 - nt + i; out[k * 2] = (uint8_t)(tail[i] >> 8); out[k * 2 + 1] = (uint8_t)tail[i]; }
		ios18_memcpy(dst, out, 16); return 1;
	}
	return -1;
}
const char *inet_ntop(int af, const void *src, char *dst, uint32_t size) {
	if (!src || !dst) return (const char *)0;
	const uint8_t *b = (const uint8_t *)src;
	if (af == 2) {
		int n = ios18_snprintf(dst, (size_t)size, "%u.%u.%u.%u", b[0], b[1], b[2], b[3]);
		return (n >= 0 && (uint32_t)n < size) ? dst : (const char *)0;
	}
	if (af == 30) {
		uint16_t w[8]; int all_z = 1;
		for (int i = 0; i < 8; i++) { w[i] = (uint16_t)((b[i * 2] << 8) | b[i * 2 + 1]); if (w[i]) all_z = 0; }
		if (all_z) return (size >= 3u) ? (ios18_memcpy(dst, "::", 3), dst) : (const char *)0;
		if (!w[0]&&!w[1]&&!w[2]&&!w[3]&&!w[4]&&!w[5]&&!w[6]&&w[7]==1u)
			return (size >= 4u) ? (ios18_memcpy(dst, "::1", 4), dst) : (const char *)0;
		int n = ios18_snprintf(dst, (size_t)size, "%x:%x:%x:%x:%x:%x:%x:%x", w[0],w[1],w[2],w[3],w[4],w[5],w[6],w[7]);
		return (n >= 0 && (uint32_t)n < size) ? dst : (const char *)0;
	}
	return (const char *)0;
}
uint32_t inet_addr(const char *cp) { uint32_t a = 0u; return (inet_pton(2, cp, &a) == 1) ? a : 0xffffffffu; }
int inet_aton(const char *cp, uint32_t *out) { return out ? (inet_pton(2, cp, out) == 1) : 0; }

struct ios18_addrinfo {
	int ai_flags, ai_family, ai_socktype, ai_protocol;
	uint32_t ai_addrlen; uint32_t _pad;
	char *ai_canonname;
	void *ai_addr;
	struct ios18_addrinfo *ai_next;
};
const char *gai_strerror(int ecode) {
	return (ecode == 0) ? "No error" : "Non-recoverable failure in name resolution";
}
int getaddrinfo(const char *node, const char *service, const struct ios18_addrinfo *hints, struct ios18_addrinfo **res) {
	if (!res) return -1;
	*res = (struct ios18_addrinfo *)0;
	int fam = hints ? hints->ai_family : 0;
	int stype = (hints && hints->ai_socktype) ? hints->ai_socktype : 1;
	int proto = hints ? hints->ai_protocol : 0;
	uint16_t port = 0u;
	if (service && service[0] >= '0' && service[0] <= '9') {
		int v = 0; const char *s = service; while (*s >= '0' && *s <= '9') v = v * 10 + (*s++ - '0');
		port = htons((uint16_t)v);
	}
	const char *hn = node ? node : "127.0.0.1";
	uint8_t addr4[4], addr6[16]; int is4 = 0, is6 = 0;
	if (ios18_strcmp(hn, "localhost") == 0) {
		if (fam == 0 || fam == 2) { addr4[0] = 127; addr4[1] = 0; addr4[2] = 0; addr4[3] = 1; is4 = 1; }
		if (fam == 0 || fam == 30) { ios18_memset(addr6, 0, 16); addr6[15] = 1; is6 = 1; }
	} else if ((fam == 0 || fam == 2) && inet_pton(2, hn, addr4) == 1) is4 = 1;
	else if ((fam == 0 || fam == 30) && inet_pton(30, hn, addr6) == 1) is6 = 1;
	if (!is4 && !is6) return 8; /* EAI_NONAME */
	struct ios18_addrinfo *head = (struct ios18_addrinfo *)0, **tail = &head;
	if (is4) {
		struct ios18_addrinfo *ai = (struct ios18_addrinfo *)ios18_calloc(1, sizeof(*ai) + 16ul);
		if (!ai) return -1;
		uint8_t *sa = (uint8_t *)(ai + 1);
		sa[0] = 16; sa[1] = 2; ios18_memcpy(sa + 2, &port, 2); ios18_memcpy(sa + 4, addr4, 4);
		ai->ai_family = 2; ai->ai_socktype = stype; ai->ai_protocol = proto; ai->ai_addrlen = 16u; ai->ai_addr = sa;
		*tail = ai; tail = &ai->ai_next;
	}
	if (is6) {
		struct ios18_addrinfo *ai = (struct ios18_addrinfo *)ios18_calloc(1, sizeof(*ai) + 28ul);
		if (!ai) { if (head) ios18_free(head); return -1; }
		uint8_t *sa = (uint8_t *)(ai + 1);
		sa[0] = 28; sa[1] = 30; ios18_memcpy(sa + 2, &port, 2); ios18_memcpy(sa + 8, addr6, 16);
		ai->ai_family = 30; ai->ai_socktype = stype; ai->ai_protocol = proto; ai->ai_addrlen = 28u; ai->ai_addr = sa;
		*tail = ai;
	}
	*res = head; return 0;
}
void freeaddrinfo(struct ios18_addrinfo *ai) {
	while (ai) { struct ios18_addrinfo *nx = ai->ai_next; ios18_free(ai); ai = nx; }
}

/* CC_SHA224, CCRandomGenerateBytes, SecRandomCopyBytes, AES-CTR & dispatch_queue_attr_make_with_qos_class (#534) */
int CC_SHA224_Init(CC_SHA256_CTX *c) {
	if (!c) return 0;
	c->count[0] = c->count[1] = 0u;
	c->hash[0] = 0xc1059ed8u; c->hash[1] = 0x367cd507u; c->hash[2] = 0x3070dd17u; c->hash[3] = 0xf70e5939u;
	c->hash[4] = 0xffc00b31u; c->hash[5] = 0x68581511u; c->hash[6] = 0x64f98fa7u; c->hash[7] = 0xbefa4fa4u;
	return 1;
}
int CC_SHA224_Update(CC_SHA256_CTX *c, const void *data, uint32_t len) { return CC_SHA256_Update(c, data, len); }
int CC_SHA224_Final(uint8_t md[28], CC_SHA256_CTX *c) {
	uint8_t full[32]; int r = CC_SHA256_Final(full, c);
	if (r && md) ios18_memcpy(md, full, 28);
	return r;
}
uint8_t *CC_SHA224(const void *data, uint32_t len, uint8_t md[28]) {
	CC_SHA256_CTX c; CC_SHA224_Init(&c); CC_SHA224_Update(&c, data, len); CC_SHA224_Final(md, &c); return md;
}
int CCRandomGenerateBytes(void *bytes, size_t count) {
	if (!bytes && count > 0ul) return -4300;
	int e = 0; return (sc6(500, (long)bytes, (long)count, 0, 0, 0, 0, &e) == 0 && e == 0) ? 0 : -4301;
}
int SecRandomCopyBytes(const void *rnd, size_t count, void *bytes) {
	(void)rnd; return CCRandomGenerateBytes(bytes, count);
}
struct ios18_ctr_ctx { uint32_t is_ctr; uint32_t klen; uint8_t rk[240]; uint8_t ctr[16]; uint8_t ks[16]; size_t ks_pos; };
int CCCryptorCreateWithMode(uint32_t op, uint32_t mode, uint32_t alg, uint32_t pad, const void *iv, const void *key, size_t keyLen, const void *tweak, size_t tweakLen, int numRounds, uint32_t options, void **outRef) {
	(void)tweak; (void)tweakLen; (void)numRounds; (void)options;
	if (!outRef || alg != 0u || (keyLen != 16ul && keyLen != 24ul && keyLen != 32ul)) return -4300;
	if (mode == 1u /* ECB */) return CCCryptorCreate(op, alg, (pad ? 1u : 0u) | 2u, key, keyLen, iv, outRef);
	if (mode == 2u /* CBC */) return CCCryptorCreate(op, alg, (pad ? 1u : 0u), key, keyLen, iv, outRef);
	if (mode == 4u /* CTR */) {
		struct ios18_ctr_ctx *c = (struct ios18_ctr_ctx *)ios18_calloc(1, sizeof(*c));
		if (!c) return -4301;
		c->is_ctr = 0x43545231u; c->klen = (uint32_t)keyLen;
		aes_expand((const uint8_t *)key, (int)(keyLen / 4ul), c->rk);
		if (iv) ios18_memcpy(c->ctr, iv, 16);
		c->ks_pos = 16ul;
		*outRef = c; return 0;
	}
	return -4305;
}
int CCCryptorCTRUpdate(void *ref, const void *in, size_t len, void *out, size_t *moved) {
	struct ios18_ctr_ctx *c = (struct ios18_ctr_ctx *)ref;
	if (!c || c->is_ctr != 0x43545231u || !moved) return -4300;
	const uint8_t *pi = (const uint8_t *)in; uint8_t *po = (uint8_t *)out;
	int nr = (c->klen == 16u) ? 10 : (c->klen == 24u) ? 12 : 14;
	for (size_t i = 0ul; i < len; i++) {
		if (c->ks_pos >= 16ul) {
			aes_enc_blk(c->rk, nr, c->ctr, c->ks);
			for (int k = 15; k >= 0; k--) if (++c->ctr[k] != 0u) break;
			c->ks_pos = 0ul;
		}
		po[i] = (uint8_t)(pi[i] ^ c->ks[c->ks_pos++]);
	}
	*moved = len; return 0;
}
void *dispatch_queue_attr_make_with_qos_class(void *attr, uint32_t qos_class, int rel_pri) {
	(void)qos_class; (void)rel_pri; return attr;
}

/* ==== #535: C++20 Standard Exception Hierarchy, set/get_terminate, AEAD (AES-GCM & ChaCha20-Poly1305) & libc/GCD/libm ==== */
void (*_ZSt13set_terminatePFvvE(void (*h)(void)))(void) {
	void (*prev)(void) = g_std_terminate;
	g_std_terminate = h;
	return prev;
}
void (*_ZSt13get_terminatev(void))(void) { return g_std_terminate; }
void __cxa_deleted_virtual(void) { sys_exit(0xee); }

struct cpp_std_msg_exc { const void *vtbl; const char *msg; };
static const char *cpp_dup_msg(const char *s) {
	if (!s) return "";
	size_t l = ios18_strlen(s) + 1ul;
	char *p = (char *)ios18_malloc(l);
	if (p) ios18_memcpy(p, s, l);
	return p ? p : s;
}
extern void *_ZTVSt9bad_alloc[5];
extern void *_ZTVSt20bad_array_new_length[5];
extern void *_ZTVSt8bad_cast[5];
extern void *_ZTVSt10bad_typeid[5];
extern void *_ZTVSt11logic_error[5];
extern void *_ZTVSt16invalid_argument[5];
extern void *_ZTVSt12out_of_range[5];
extern void *_ZTVSt13runtime_error[5];

void _ZNSt9bad_allocC1Ev(struct cpp_std_msg_exc *s) { s->vtbl = &_ZTVSt9bad_alloc[2]; }
void _ZNSt9bad_allocD2Ev(void *s) { (void)s; }
void _ZNSt9bad_allocD1Ev(void *s) { (void)s; }
void _ZNSt9bad_allocD0Ev(void *s) { ios18_free(s); }
const char *_ZNKSt9bad_alloc4whatEv(const void *s) { (void)s; return "std::bad_alloc"; }
const struct rtti_si _ZTISt9bad_alloc = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St9bad_alloc", &_ZTISt9exception };
void *_ZTVSt9bad_alloc[5] = { (void *)0, (void *)&_ZTISt9bad_alloc, (void *)_ZNSt9bad_allocD1Ev, (void *)_ZNSt9bad_allocD0Ev, (void *)_ZNKSt9bad_alloc4whatEv };

void _ZNSt20bad_array_new_lengthC1Ev(struct cpp_std_msg_exc *s) { s->vtbl = &_ZTVSt20bad_array_new_length[2]; }
void _ZNSt20bad_array_new_lengthD2Ev(void *s) { (void)s; }
void _ZNSt20bad_array_new_lengthD1Ev(void *s) { (void)s; }
void _ZNSt20bad_array_new_lengthD0Ev(void *s) { ios18_free(s); }
const char *_ZNKSt20bad_array_new_length4whatEv(const void *s) { (void)s; return "std::bad_array_new_length"; }
const struct rtti_si _ZTISt20bad_array_new_length = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St20bad_array_new_length", &_ZTISt9bad_alloc };
void *_ZTVSt20bad_array_new_length[5] = { (void *)0, (void *)&_ZTISt20bad_array_new_length, (void *)_ZNSt20bad_array_new_lengthD1Ev, (void *)_ZNSt20bad_array_new_lengthD0Ev, (void *)_ZNKSt20bad_array_new_length4whatEv };

void _ZNSt8bad_castC1Ev(struct cpp_std_msg_exc *s) { s->vtbl = &_ZTVSt8bad_cast[2]; }
void _ZNSt8bad_castD2Ev(void *s) { (void)s; }
void _ZNSt8bad_castD1Ev(void *s) { (void)s; }
void _ZNSt8bad_castD0Ev(void *s) { ios18_free(s); }
const char *_ZNKSt8bad_cast4whatEv(const void *s) { (void)s; return "std::bad_cast"; }
const struct rtti_si _ZTISt8bad_cast = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St8bad_cast", &_ZTISt9exception };
void *_ZTVSt8bad_cast[5] = { (void *)0, (void *)&_ZTISt8bad_cast, (void *)_ZNSt8bad_castD1Ev, (void *)_ZNSt8bad_castD0Ev, (void *)_ZNKSt8bad_cast4whatEv };

void _ZNSt10bad_typeidC1Ev(struct cpp_std_msg_exc *s) { s->vtbl = &_ZTVSt10bad_typeid[2]; }
void _ZNSt10bad_typeidD2Ev(void *s) { (void)s; }
void _ZNSt10bad_typeidD1Ev(void *s) { (void)s; }
void _ZNSt10bad_typeidD0Ev(void *s) { ios18_free(s); }
const char *_ZNKSt10bad_typeid4whatEv(const void *s) { (void)s; return "std::bad_typeid"; }
const struct rtti_si _ZTISt10bad_typeid = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St10bad_typeid", &_ZTISt9exception };
void *_ZTVSt10bad_typeid[5] = { (void *)0, (void *)&_ZTISt10bad_typeid, (void *)_ZNSt10bad_typeidD1Ev, (void *)_ZNSt10bad_typeidD0Ev, (void *)_ZNKSt10bad_typeid4whatEv };

void _ZNSt11logic_errorC1EPKc(struct cpp_std_msg_exc *s, const char *m) { s->vtbl = &_ZTVSt11logic_error[2]; s->msg = cpp_dup_msg(m); }
void _ZNSt11logic_errorC2EPKc(struct cpp_std_msg_exc *s, const char *m) { _ZNSt11logic_errorC1EPKc(s, m); }
void _ZNSt11logic_errorD2Ev(struct cpp_std_msg_exc *s) { if (s && s->msg) { ios18_free((void *)s->msg); s->msg = (const char *)0; } }
void _ZNSt11logic_errorD1Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); }
void _ZNSt11logic_errorD0Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); ios18_free(s); }
const char *_ZNKSt11logic_error4whatEv(const struct cpp_std_msg_exc *s) { return (s && s->msg) ? s->msg : "std::logic_error"; }
const struct rtti_si _ZTISt11logic_error = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St11logic_error", &_ZTISt9exception };
void *_ZTVSt11logic_error[5] = { (void *)0, (void *)&_ZTISt11logic_error, (void *)_ZNSt11logic_errorD1Ev, (void *)_ZNSt11logic_errorD0Ev, (void *)_ZNKSt11logic_error4whatEv };

void _ZNSt16invalid_argumentC1EPKc(struct cpp_std_msg_exc *s, const char *m) { _ZNSt11logic_errorC1EPKc(s, m); s->vtbl = &_ZTVSt16invalid_argument[2]; }
void _ZNSt16invalid_argumentD2Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); }
void _ZNSt16invalid_argumentD1Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); }
void _ZNSt16invalid_argumentD0Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); ios18_free(s); }
const struct rtti_si _ZTISt16invalid_argument = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St16invalid_argument", &_ZTISt11logic_error };
void *_ZTVSt16invalid_argument[5] = { (void *)0, (void *)&_ZTISt16invalid_argument, (void *)_ZNSt16invalid_argumentD1Ev, (void *)_ZNSt16invalid_argumentD0Ev, (void *)_ZNKSt11logic_error4whatEv };

void _ZNSt12out_of_rangeC1EPKc(struct cpp_std_msg_exc *s, const char *m) { _ZNSt11logic_errorC1EPKc(s, m); s->vtbl = &_ZTVSt12out_of_range[2]; }
void _ZNSt12out_of_rangeD2Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); }
void _ZNSt12out_of_rangeD1Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); }
void _ZNSt12out_of_rangeD0Ev(struct cpp_std_msg_exc *s) { _ZNSt11logic_errorD2Ev(s); ios18_free(s); }
const struct rtti_si _ZTISt12out_of_range = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St12out_of_range", &_ZTISt11logic_error };
void *_ZTVSt12out_of_range[5] = { (void *)0, (void *)&_ZTISt12out_of_range, (void *)_ZNSt12out_of_rangeD1Ev, (void *)_ZNSt12out_of_rangeD0Ev, (void *)_ZNKSt11logic_error4whatEv };

void _ZNSt13runtime_errorC1EPKc(struct cpp_std_msg_exc *s, const char *m) { s->vtbl = &_ZTVSt13runtime_error[2]; s->msg = cpp_dup_msg(m); }
void _ZNSt13runtime_errorC2EPKc(struct cpp_std_msg_exc *s, const char *m) { _ZNSt13runtime_errorC1EPKc(s, m); }
void _ZNSt13runtime_errorD2Ev(struct cpp_std_msg_exc *s) { if (s && s->msg) { ios18_free((void *)s->msg); s->msg = (const char *)0; } }
void _ZNSt13runtime_errorD1Ev(struct cpp_std_msg_exc *s) { _ZNSt13runtime_errorD2Ev(s); }
void _ZNSt13runtime_errorD0Ev(struct cpp_std_msg_exc *s) { _ZNSt13runtime_errorD2Ev(s); ios18_free(s); }
const char *_ZNKSt13runtime_error4whatEv(const struct cpp_std_msg_exc *s) { return (s && s->msg) ? s->msg : "std::runtime_error"; }
const struct rtti_si _ZTISt13runtime_error = { &_ZTVN10__cxxabiv120__si_class_type_infoE[2], "St13runtime_error", &_ZTISt9exception };
void *_ZTVSt13runtime_error[5] = { (void *)0, (void *)&_ZTISt13runtime_error, (void *)_ZNSt13runtime_errorD1Ev, (void *)_ZNSt13runtime_errorD0Ev, (void *)_ZNKSt13runtime_error4whatEv };

extern void __cxa_throw(void *thrown, const void *tinfo, void (*dtor)(void *));
void __cxa_bad_cast(void) {
	struct cpp_std_msg_exc *e = (struct cpp_std_msg_exc *)__cxa_allocate_exception(sizeof(*e));
	_ZNSt8bad_castC1Ev(e);
	__cxa_throw(e, &_ZTISt8bad_cast, _ZNSt8bad_castD1Ev);
}
void __cxa_bad_typeid(void) {
	struct cpp_std_msg_exc *e = (struct cpp_std_msg_exc *)__cxa_allocate_exception(sizeof(*e));
	_ZNSt10bad_typeidC1Ev(e);
	__cxa_throw(e, &_ZTISt10bad_typeid, _ZNSt10bad_typeidD1Ev);
}
void __cxa_throw_bad_array_new_length(void) {
	struct cpp_std_msg_exc *e = (struct cpp_std_msg_exc *)__cxa_allocate_exception(sizeof(*e));
	_ZNSt20bad_array_new_lengthC1Ev(e);
	__cxa_throw(e, &_ZTISt20bad_array_new_length, _ZNSt20bad_array_new_lengthD1Ev);
}

/* Constant-time memory compare & safe scrub + C/POSIX/libm/GCD helpers */
int timingsafe_bcmp(const void *b1, const void *b2, size_t n) {
	const volatile uint8_t *p1 = (const volatile uint8_t *)b1;
	const volatile uint8_t *p2 = (const volatile uint8_t *)b2;
	uint8_t d = 0u;
	for (size_t i = 0ul; i < n; i++) d |= (uint8_t)(p1[i] ^ p2[i]);
	return (d != 0u) ? 1 : 0;
}
int memset_s(void *s, size_t smax, int c, size_t n) {
	if (!s) return 22;
	if (n > smax) { n = smax; volatile uint8_t *p = (volatile uint8_t *)s; for (size_t i = 0ul; i < n; i++) p[i] = (uint8_t)c; return 22; }
	volatile uint8_t *p = (volatile uint8_t *)s;
	for (size_t i = 0ul; i < n; i++) p[i] = (uint8_t)c;
	return 0;
}
void explicit_bzero(void *s, size_t n) { (void)memset_s(s, n, 0, n); }
char *strsep(char **stringp, const char *delim) {
	if (!stringp || !*stringp || !delim) return (char *)0;
	char *s = *stringp, *tok = s;
	while (*s) {
		for (const char *d = delim; *d; d++) {
			if (*s == *d) { *s++ = '\0'; *stringp = s; return tok; }
		}
		s++;
	}
	*stringp = (char *)0;
	return tok;
}
char *strnstr(const char *hay, const char *needle, size_t len) {
	if (!hay || !needle) return (char *)0;
	size_t nl = ios18_strlen(needle);
	if (nl == 0ul) return (char *)hay;
	if (nl > len) return (char *)0;
	for (size_t i = 0ul; i + nl <= len && hay[i]; i++) {
		if (ios18_strncmp(hay + i, needle, nl) == 0) return (char *)(hay + i);
	}
	return (char *)0;
}
static int parse_ndig(const char **pp, int min_d, int max_d, int *out) {
	int v = 0, n = 0;
	while (n < max_d && **pp >= '0' && **pp <= '9') { v = v * 10 + (*(*pp)++ - '0'); n++; }
	if (n < min_d) return -1;
	*out = v; return 0;
}
char *strptime(const char *buf, const char *fmt, struct ios18_tm *tm) {
	if (!buf || !fmt || !tm) return (char *)0;
	const char *s = buf, *f = fmt;
	while (*f) {
		if (*f != '%') {
			if (*f == ' ' || *f == '\t') { while (*s == ' ' || *s == '\t') s++; f++; continue; }
			if (*s != *f) return (char *)0;
			s++; f++; continue;
		}
		char c = *++f; if (!c) break; f++;
		int v = 0;
		if (c == 'Y') { if (parse_ndig(&s, 4, 4, &v) != 0) return (char *)0; tm->tm_year = v - 1900; }
		else if (c == 'm') { if (parse_ndig(&s, 1, 2, &v) != 0 || v < 1 || v > 12) return (char *)0; tm->tm_mon = v - 1; }
		else if (c == 'd') { if (parse_ndig(&s, 1, 2, &v) != 0 || v < 1 || v > 31) return (char *)0; tm->tm_mday = v; }
		else if (c == 'H') { if (parse_ndig(&s, 1, 2, &v) != 0 || v > 23) return (char *)0; tm->tm_hour = v; }
		else if (c == 'M') { if (parse_ndig(&s, 1, 2, &v) != 0 || v > 59) return (char *)0; tm->tm_min = v; }
		else if (c == 'S') { if (parse_ndig(&s, 1, 2, &v) != 0 || v > 60) return (char *)0; tm->tm_sec = v; }
		else if (c == '%') { if (*s++ != '%') return (char *)0; }
		else return (char *)0;
	}
	return (char *)s;
}
int pthread_once(volatile uint32_t *pred, void (*fn)(void)) { return ios18_pthread_once(pred, fn); }
int pthread_rwlock_tryrdlock(ios18_rwlock_t *rw) {
	if (!rw) return 22;
	os_unfair_lock_lock(&rw->lk);
	if (rw->writer) { os_unfair_lock_unlock(&rw->lk); return 16; }
	rw->readers++; os_unfair_lock_unlock(&rw->lk); return 0;
}
int pthread_rwlock_trywrlock(ios18_rwlock_t *rw) {
	if (!rw) return 22;
	os_unfair_lock_lock(&rw->lk);
	if (rw->writer || rw->readers > 0) { os_unfair_lock_unlock(&rw->lk); return 16; }
	rw->writer = 1; os_unfair_lock_unlock(&rw->lk); return 0;
}
void dispatch_barrier_async_f(void *q, void *ctx, void (*fn)(void *)) {
	dispatch_sync_f(q, ctx, fn);
}
int isnan(double x) { uint64_t b = 0; ios18_memcpy(&b, &x, 8); return ((b & 0x7ff0000000000000ull) == 0x7ff0000000000000ull) && ((b & 0x000fffffffffffffull) != 0ull); }
int isinf(double x) { uint64_t b = 0; ios18_memcpy(&b, &x, 8); return ((b & 0x7fffffffffffffffull) == 0x7ff0000000000000ull); }
int isfinite(double x) { uint64_t b = 0; ios18_memcpy(&b, &x, 8); return (b & 0x7ff0000000000000ull) != 0x7ff0000000000000ull; }
int signbit(double x) { uint64_t b = 0; ios18_memcpy(&b, &x, 8); return (int)(b >> 63); }
double rint(double x) { double r; __asm__("frintn %d0, %d1" : "=w"(r) : "w"(x)); return r; }
double nearbyint(double x) { return rint(x); }

/* FIPS SP 800-38D AES-128/192/256-GCM (pure C GF(2^128) GHASH + GCTR + constant-time tag verify) */
static void gcm_mul_gf128(const uint8_t x[16], const uint8_t y[16], uint8_t out[16]) {
	uint8_t z[16], v[16];
	ios18_memset(z, 0, 16);
	ios18_memcpy(v, y, 16);
	for (int i = 0; i < 128; i++) {
		if ((x[i >> 3] >> (7 - (i & 7))) & 1u) {
			for (int k = 0; k < 16; k++) z[k] ^= v[k];
		}
		int lsb = v[15] & 1u;
		for (int k = 15; k > 0; k--) v[k] = (uint8_t)((v[k] >> 1) | ((v[k - 1] & 1u) << 7));
		v[0] >>= 1;
		if (lsb) v[0] ^= 0xe1u;
	}
	ios18_memcpy(out, z, 16);
}
static void gcm_ghash_update(const uint8_t h[16], uint8_t y[16], const uint8_t *data, size_t len) {
	size_t off = 0ul;
	while (off < len) {
		uint8_t blk[16]; ios18_memset(blk, 0, 16);
		size_t take = len - off; if (take > 16ul) take = 16ul;
		for (size_t i = 0ul; i < take; i++) y[i] ^= data[off + i];
		gcm_mul_gf128(y, h, blk);
		ios18_memcpy(y, blk, 16);
		off += take;
	}
}
static void gcm_inc32(uint8_t cb[16]) {
	for (int k = 15; k >= 12; k--) if (++cb[k] != 0u) break;
}
static void gcm_j0(const uint8_t h[16], const uint8_t *iv, size_t ivlen, uint8_t j0[16]) {
	if (ivlen == 12ul) {
		ios18_memcpy(j0, iv, 12); j0[12] = 0; j0[13] = 0; j0[14] = 0; j0[15] = 1;
		return;
	}
	ios18_memset(j0, 0, 16);
	gcm_ghash_update(h, j0, iv, ivlen);
	uint8_t lenblk[16]; ios18_memset(lenblk, 0, 16);
	uint64_t bits = (uint64_t)ivlen * 8ull;
	for (int i = 0; i < 8; i++) lenblk[15 - i] = (uint8_t)(bits >> (i * 8));
	gcm_ghash_update(h, j0, lenblk, 16);
}
static void gcm_tag(const uint8_t rk[240], int nr, const uint8_t h[16], const uint8_t j0[16],
                    const uint8_t *aad, size_t alen, const uint8_t *ct, size_t clen, uint8_t tag[16]) {
	uint8_t y[16]; ios18_memset(y, 0, 16);
	if (alen) gcm_ghash_update(h, y, aad, alen);
	if (clen) gcm_ghash_update(h, y, ct, clen);
	uint8_t lb[16];
	uint64_t ab = (uint64_t)alen * 8ull, cb = (uint64_t)clen * 8ull;
	for (int i = 0; i < 8; i++) { lb[7 - i] = (uint8_t)(ab >> (i * 8)); lb[15 - i] = (uint8_t)(cb >> (i * 8)); }
	gcm_ghash_update(h, y, lb, 16);
	uint8_t ej0[16]; aes_enc_blk(rk, nr, j0, ej0);
	for (int i = 0; i < 16; i++) tag[i] = (uint8_t)(y[i] ^ ej0[i]);
}
int aes_gcm_seal(const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
                 const uint8_t *aad, size_t alen, const uint8_t *pt, size_t plen,
                 uint8_t *ct, uint8_t tag[16]) {
	if (!key || !iv || !tag || (klen != 16ul && klen != 24ul && klen != 32ul)) return -1;
	uint8_t rk[240], h[16], zero[16], j0[16], ctr[16], ks[16];
	int nr = (int)(klen >> 2) + 6;
	aes_expand(key, (int)(klen >> 2), rk);
	ios18_memset(zero, 0, 16); aes_enc_blk(rk, nr, zero, h);
	gcm_j0(h, iv, ivlen, j0);
	ios18_memcpy(ctr, j0, 16);
	for (size_t off = 0ul; off < plen; off += 16ul) {
		gcm_inc32(ctr); aes_enc_blk(rk, nr, ctr, ks);
		size_t take = plen - off; if (take > 16ul) take = 16ul;
		for (size_t i = 0ul; i < take; i++) ct[off + i] = (uint8_t)(pt[off + i] ^ ks[i]);
	}
	gcm_tag(rk, nr, h, j0, aad, alen, ct, plen, tag);
	return 0;
}
int aes_gcm_open(const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
                 const uint8_t *aad, size_t alen, const uint8_t *ct, size_t clen,
                 const uint8_t tag[16], uint8_t *pt) {
	if (!key || !iv || !tag || (klen != 16ul && klen != 24ul && klen != 32ul)) return -1;
	uint8_t rk[240], h[16], zero[16], j0[16], exp[16], ctr[16], ks[16];
	int nr = (int)(klen >> 2) + 6;
	aes_expand(key, (int)(klen >> 2), rk);
	ios18_memset(zero, 0, 16); aes_enc_blk(rk, nr, zero, h);
	gcm_j0(h, iv, ivlen, j0);
	gcm_tag(rk, nr, h, j0, aad, alen, ct, clen, exp);
	if (timingsafe_bcmp(tag, exp, 16ul) != 0) {
		if (pt && clen) explicit_bzero(pt, clen);
		return -1;
	}
	ios18_memcpy(ctr, j0, 16);
	for (size_t off = 0ul; off < clen; off += 16ul) {
		gcm_inc32(ctr); aes_enc_blk(rk, nr, ctr, ks);
		size_t take = clen - off; if (take > 16ul) take = 16ul;
		for (size_t i = 0ul; i < take; i++) pt[off + i] = (uint8_t)(ct[off + i] ^ ks[i]);
	}
	return 0;
}

/* RFC 8439 ChaCha20-Poly1305 AEAD (radix 2^26 Poly1305, zero compiler-rt __int128) */
#define CC_QR(a,b,c,d) do { \
	a += b; d ^= a; d = cc_rol32(d, 16u); \
	c += d; b ^= c; b = cc_rol32(b, 12u); \
	a += b; d ^= a; d = cc_rol32(d,  8u); \
	c += d; b ^= c; b = cc_rol32(b,  7u); } while (0)
static void chacha20_blk(const uint8_t key[32], uint32_t ctr, const uint8_t nonce[12], uint8_t out[64]) {
	uint32_t st[16], x[16];
	st[0] = 0x61707865u; st[1] = 0x3320646eu; st[2] = 0x79622d32u; st[3] = 0x6b206574u;
	for (int i = 0; i < 8; i++) st[4 + i] = cc_le32(key + i * 4);
	st[12] = ctr;
	for (int i = 0; i < 3; i++) st[13 + i] = cc_le32(nonce + i * 4);
	ios18_memcpy(x, st, 64);
	for (int r = 0; r < 10; r++) {
		CC_QR(x[0], x[4], x[ 8], x[12]); CC_QR(x[1], x[5], x[ 9], x[13]);
		CC_QR(x[2], x[6], x[10], x[14]); CC_QR(x[3], x[7], x[11], x[15]);
		CC_QR(x[0], x[5], x[10], x[15]); CC_QR(x[1], x[6], x[11], x[12]);
		CC_QR(x[2], x[7], x[ 8], x[13]); CC_QR(x[3], x[4], x[ 9], x[14]);
	}
	for (int i = 0; i < 16; i++) cc_wle32(out + i * 4, x[i] + st[i]);
}
struct p1305_st { uint32_t r[5], h[5], pad[4]; uint8_t buf[16]; size_t leftover; };
static void p1305_blocks(struct p1305_st *st, const uint8_t *m, size_t bytes, uint32_t hibit) {
	uint32_t r0 = st->r[0], r1 = st->r[1], r2 = st->r[2], r3 = st->r[3], r4 = st->r[4];
	uint32_t s1 = r1 * 5u, s2 = r2 * 5u, s3 = r3 * 5u, s4 = r4 * 5u;
	uint32_t h0 = st->h[0], h1 = st->h[1], h2 = st->h[2], h3 = st->h[3], h4 = st->h[4];
	while (bytes >= 16ul) {
		h0 += cc_le32(m + 0) & 0x3ffffffu;
		h1 += (cc_le32(m + 3) >> 2) & 0x3ffffffu;
		h2 += (cc_le32(m + 6) >> 4) & 0x3ffffffu;
		h3 += (cc_le32(m + 9) >> 6) & 0x3ffffffu;
		h4 += (cc_le32(m + 12) >> 8) | hibit;
		uint64_t d0 = (uint64_t)h0*r0 + (uint64_t)h1*s4 + (uint64_t)h2*s3 + (uint64_t)h3*s2 + (uint64_t)h4*s1;
		uint64_t d1 = (uint64_t)h0*r1 + (uint64_t)h1*r0 + (uint64_t)h2*s4 + (uint64_t)h3*s3 + (uint64_t)h4*s2;
		uint64_t d2 = (uint64_t)h0*r2 + (uint64_t)h1*r1 + (uint64_t)h2*r0 + (uint64_t)h3*s4 + (uint64_t)h4*s3;
		uint64_t d3 = (uint64_t)h0*r3 + (uint64_t)h1*r2 + (uint64_t)h2*r1 + (uint64_t)h3*r0 + (uint64_t)h4*s4;
		uint64_t d4 = (uint64_t)h0*r4 + (uint64_t)h1*r3 + (uint64_t)h2*r2 + (uint64_t)h3*r1 + (uint64_t)h4*r0;
		uint32_t c;
		c = (uint32_t)(d0 >> 26); h0 = (uint32_t)d0 & 0x3ffffffu; d1 += c;
		c = (uint32_t)(d1 >> 26); h1 = (uint32_t)d1 & 0x3ffffffu; d2 += c;
		c = (uint32_t)(d2 >> 26); h2 = (uint32_t)d2 & 0x3ffffffu; d3 += c;
		c = (uint32_t)(d3 >> 26); h3 = (uint32_t)d3 & 0x3ffffffu; d4 += c;
		c = (uint32_t)(d4 >> 26); h4 = (uint32_t)d4 & 0x3ffffffu; h0 += c * 5u;
		c = h0 >> 26; h0 &= 0x3ffffffu; h1 += c;
		m += 16; bytes -= 16ul;
	}
	st->h[0] = h0; st->h[1] = h1; st->h[2] = h2; st->h[3] = h3; st->h[4] = h4;
}
static void p1305_init(struct p1305_st *st, const uint8_t key[32]) {
	ios18_memset(st, 0, sizeof(*st));
	st->r[0] = cc_le32(key + 0) & 0x3ffffffu;
	st->r[1] = (cc_le32(key + 3) >> 2) & 0x3ffff03u;
	st->r[2] = (cc_le32(key + 6) >> 4) & 0x3ffc0ffu;
	st->r[3] = (cc_le32(key + 9) >> 6) & 0x3f03fffu;
	st->r[4] = (cc_le32(key + 12) >> 8) & 0x00fffffu;
	for (int i = 0; i < 4; i++) st->pad[i] = cc_le32(key + 16 + i * 4);
}
static void p1305_update(struct p1305_st *st, const uint8_t *m, size_t len) {
	if (st->leftover) {
		size_t want = 16ul - st->leftover; if (want > len) want = len;
		ios18_memcpy(st->buf + st->leftover, m, want);
		len -= want; m += want; st->leftover += want;
		if (st->leftover < 16ul) return;
		p1305_blocks(st, st->buf, 16ul, 1u << 24);
		st->leftover = 0ul;
	}
	if (len >= 16ul) {
		size_t full = len & ~15ul;
		p1305_blocks(st, m, full, 1u << 24);
		m += full; len -= full;
	}
	if (len) { ios18_memcpy(st->buf, m, len); st->leftover = len; }
}
static void p1305_finish(struct p1305_st *st, uint8_t mac[16]) {
	if (st->leftover) {
		st->buf[st->leftover++] = 1u;
		while (st->leftover < 16ul) st->buf[st->leftover++] = 0u;
		p1305_blocks(st, st->buf, 16ul, 0u);
	}
	uint32_t h0 = st->h[0], h1 = st->h[1], h2 = st->h[2], h3 = st->h[3], h4 = st->h[4], c;
	c = h1 >> 26; h1 &= 0x3ffffffu; h2 += c;
	c = h2 >> 26; h2 &= 0x3ffffffu; h3 += c;
	c = h3 >> 26; h3 &= 0x3ffffffu; h4 += c;
	c = h4 >> 26; h4 &= 0x3ffffffu; h0 += c * 5u;
	c = h0 >> 26; h0 &= 0x3ffffffu; h1 += c;
	uint32_t g0 = h0 + 5u; c = g0 >> 26; g0 &= 0x3ffffffu;
	uint32_t g1 = h1 + c; c = g1 >> 26; g1 &= 0x3ffffffu;
	uint32_t g2 = h2 + c; c = g2 >> 26; g2 &= 0x3ffffffu;
	uint32_t g3 = h3 + c; c = g3 >> 26; g3 &= 0x3ffffffu;
	uint32_t g4 = h4 + c - (1u << 26);
	uint32_t mask = (g4 >> 31) - 1u;
	h0 = (h0 & ~mask) | (g0 & mask); h1 = (h1 & ~mask) | (g1 & mask);
	h2 = (h2 & ~mask) | (g2 & mask); h3 = (h3 & ~mask) | (g3 & mask);
	h4 = (h4 & ~mask) | (g4 & mask);
	h0 = ((h0) | (h1 << 26)) & 0xffffffffu;
	h1 = ((h1 >> 6) | (h2 << 20)) & 0xffffffffu;
	h2 = ((h2 >> 12) | (h3 << 14)) & 0xffffffffu;
	h3 = ((h3 >> 18) | (h4 << 8)) & 0xffffffffu;
	uint64_t f;
	f = (uint64_t)h0 + st->pad[0]; h0 = (uint32_t)f;
	f = (uint64_t)h1 + st->pad[1] + (f >> 32); h1 = (uint32_t)f;
	f = (uint64_t)h2 + st->pad[2] + (f >> 32); h2 = (uint32_t)f;
	f = (uint64_t)h3 + st->pad[3] + (f >> 32); h3 = (uint32_t)f;
	cc_wle32(mac + 0, h0); cc_wle32(mac + 4, h1); cc_wle32(mac + 8, h2); cc_wle32(mac + 12, h3);
}
static void cp_tag(const uint8_t key[32], const uint8_t nonce[12],
                   const uint8_t *aad, size_t alen, const uint8_t *ct, size_t clen, uint8_t tag[16]) {
	uint8_t otk[64], zpad[16], lens[16];
	ios18_memset(zpad, 0, 16);
	chacha20_blk(key, 0u, nonce, otk);
	struct p1305_st st; p1305_init(&st, otk);
	if (alen) { p1305_update(&st, aad, alen); if (alen & 15ul) p1305_update(&st, zpad, 16ul - (alen & 15ul)); }
	if (clen) { p1305_update(&st, ct, clen); if (clen & 15ul) p1305_update(&st, zpad, 16ul - (clen & 15ul)); }
	cc_wle32(lens + 0, (uint32_t)alen); cc_wle32(lens + 4, (uint32_t)((uint64_t)alen >> 32));
	cc_wle32(lens + 8, (uint32_t)clen); cc_wle32(lens + 12, (uint32_t)((uint64_t)clen >> 32));
	p1305_update(&st, lens, 16ul);
	p1305_finish(&st, tag);
	explicit_bzero(otk, sizeof(otk));
}
int chacha20_poly1305_seal(const uint8_t key[32], const uint8_t nonce[12],
                           const uint8_t *aad, size_t alen, const uint8_t *pt, size_t plen,
                           uint8_t *ct, uint8_t tag[16]) {
	if (!key || !nonce || !tag) return -1;
	uint8_t ks[64];
	for (size_t off = 0ul; off < plen; off += 64ul) {
		chacha20_blk(key, (uint32_t)(off / 64ul) + 1u, nonce, ks);
		size_t take = plen - off; if (take > 64ul) take = 64ul;
		for (size_t i = 0ul; i < take; i++) ct[off + i] = (uint8_t)(pt[off + i] ^ ks[i]);
	}
	cp_tag(key, nonce, aad, alen, ct, plen, tag);
	return 0;
}
int chacha20_poly1305_open(const uint8_t key[32], const uint8_t nonce[12],
                           const uint8_t *aad, size_t alen, const uint8_t *ct, size_t clen,
                           const uint8_t tag[16], uint8_t *pt) {
	if (!key || !nonce || !tag) return -1;
	uint8_t exp[16], ks[64];
	cp_tag(key, nonce, aad, alen, ct, clen, exp);
	if (timingsafe_bcmp(tag, exp, 16ul) != 0) {
		if (pt && clen) explicit_bzero(pt, clen);
		return -1;
	}
	for (size_t off = 0ul; off < clen; off += 64ul) {
		chacha20_blk(key, (uint32_t)(off / 64ul) + 1u, nonce, ks);
		size_t take = clen - off; if (take > 64ul) take = 64ul;
		for (size_t i = 0ul; i < take; i++) pt[off + i] = (uint8_t)(ct[off + i] ^ ks[i]);
	}
	return 0;
}

/* ==== #536: std::exception_ptr (cross-pthread atomic refcount), SHA3-256/512, HKDF-SHA256, X25519, POSIX/wchar ==== */
static void exc_ptr_release(void *p) {
	struct cxa_exc_hdr *h = cxa_hdr_of(p);
	if (!h) return;
	if (__atomic_sub_fetch(&h->refcount, 1, __ATOMIC_ACQ_REL) <= 0 &&
	    __atomic_load_n(&h->rethrown, __ATOMIC_ACQUIRE) == 0u) {
		void (*dtor)(void *) = h->dtor;
		void *tp = (void *)(size_t)h->thrown_ptr;
		if (dtor) dtor(tp);
		h->magic = 0ull;
		ios18_free(h);
	}
}
void *cxa_cur_exc_ptr_raw(void) {
	struct a64_cxa_stack *st = cur_cxa();
	if (st->depth == 0u || !st->hdrs[st->depth - 1u]) return (void *)0;
	struct cxa_exc_hdr *h = st->hdrs[st->depth - 1u];
	__atomic_add_fetch(&h->refcount, 1, __ATOMIC_ACQ_REL);
	return (void *)(size_t)h->thrown_ptr;
}
void *cxa_rethrow_ptr_prep(void *const *ep_ref) {
	void *p = ep_ref ? *ep_ref : (void *)0;
	struct cxa_exc_hdr *h = cxa_hdr_of(p);
	if (!h) _ZSt9terminatev();
	__atomic_store_n(&h->rethrown, 0u, __ATOMIC_RELEASE);
	return (void *)(size_t)h->thrown_ptr;
}
void _ZNSt13exception_ptrC1ERKS_(void **self, void *const *other) {
	void *p = other ? *other : (void *)0;
	if (p) {
		struct cxa_exc_hdr *h = cxa_hdr_of(p);
		if (h) __atomic_add_fetch(&h->refcount, 1, __ATOMIC_ACQ_REL);
	}
	*self = p;
}
void _ZNSt13exception_ptrD1Ev(void **self) {
	if (!self || !*self) return;
	void *old = *self;
	*self = (void *)0;
	exc_ptr_release(old);
}
void **_ZNSt13exception_ptraSERKS_(void **self, void *const *other) {
	void *nv = other ? *other : (void *)0;
	void *old = *self;
	if (old == nv) return self;
	if (nv) {
		struct cxa_exc_hdr *h = cxa_hdr_of(nv);
		if (h) __atomic_add_fetch(&h->refcount, 1, __ATOMIC_ACQ_REL);
	}
	*self = nv;
	if (old) exc_ptr_release(old);
	return self;
}
__asm__(
	".text\n"
	".align 4\n"
	".globl __ZSt17current_exceptionv\n"
	"__ZSt17current_exceptionv:\n"
	"    stp x8, x30, [sp, #-16]!\n"
	"    bl _cxa_cur_exc_ptr_raw\n"
	"    ldp x8, x30, [sp], #16\n"
	"    str x0, [x8]\n"
	"    ret\n"
	".align 4\n"
	".globl __ZSt17rethrow_exceptionSt13exception_ptr\n"
	"__ZSt17rethrow_exceptionSt13exception_ptr:\n"
	"    stp x29, x30, [sp, #-16]!\n"
	"    bl _cxa_rethrow_ptr_prep\n"
	"    ldp x29, x30, [sp], #16\n"
	"    mov x2, #0\n"
	"    b _a64_eh_launch\n"
);

/* FIPS 202 Keccak-f[1600] SHA3-256 & SHA3-512 */
static inline uint64_t cc_rol64(uint64_t x, uint32_t n) { return (x << n) | (x >> (64u - n)); }
static void keccak_f1600(uint64_t st[25]) {
	static const uint64_t rc[24] = {
		0x0000000000000001ull,0x0000000000008082ull,0x800000000000808aull,0x8000000080008000ull,
		0x000000000000808bull,0x0000000080000001ull,0x8000000080008081ull,0x8000000000008009ull,
		0x000000000000008aull,0x0000000000000088ull,0x0000000080008009ull,0x000000008000000aull,
		0x000000008000808bull,0x800000000000008bull,0x8000000000008089ull,0x8000000000008003ull,
		0x8000000000008002ull,0x8000000000000080ull,0x000000000000800aull,0x800000008000000aull,
		0x8000000080008081ull,0x8000000000008080ull,0x0000000080000001ull,0x8000000080008008ull
	};
	static const uint8_t rotc[24] = { 1,3,6,10,15,21,28,36,45,55,2,14,27,41,56,8,25,43,62,18,39,61,20,44 };
	static const uint8_t piln[24] = { 10,7,11,17,18,3,5,16,8,21,24,4,15,23,19,13,12,2,20,14,22,9,6,1 };
	uint64_t bc[5];
	for (int r = 0; r < 24; r++) {
		for (int i = 0; i < 5; i++) bc[i] = st[i] ^ st[i + 5] ^ st[i + 10] ^ st[i + 15] ^ st[i + 20];
		for (int i = 0; i < 5; i++) {
			uint64_t t = bc[(i + 4) % 5] ^ cc_rol64(bc[(i + 1) % 5], 1u);
			for (int j = 0; j < 25; j += 5) st[j + i] ^= t;
		}
		uint64_t t = st[1];
		for (int i = 0; i < 24; i++) {
			int j = piln[i]; bc[0] = st[j]; st[j] = cc_rol64(t, rotc[i]); t = bc[0];
		}
		for (int j = 0; j < 25; j += 5) {
			for (int i = 0; i < 5; i++) bc[i] = st[j + i];
			for (int i = 0; i < 5; i++) st[j + i] ^= (~bc[(i + 1) % 5]) & bc[(i + 2) % 5];
		}
		st[0] ^= rc[r];
	}
}
static void sha3_core(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen, size_t rate) {
	uint64_t st[25]; ios18_memset(st, 0, sizeof(st));
	uint8_t blk[144];
	while (inlen >= rate) {
		for (size_t i = 0ul; i < rate / 8ul; i++) {
			uint64_t w = 0ull;
			for (int b = 0; b < 8; b++) w |= ((uint64_t)in[i * 8ul + (size_t)b]) << (b * 8);
			st[i] ^= w;
		}
		keccak_f1600(st);
		in += rate; inlen -= rate;
	}
	ios18_memset(blk, 0, rate);
	if (inlen) ios18_memcpy(blk, in, inlen);
	blk[inlen] ^= 0x06u;
	blk[rate - 1ul] ^= 0x80u;
	for (size_t i = 0ul; i < rate / 8ul; i++) {
		uint64_t w = 0ull;
		for (int b = 0; b < 8; b++) w |= ((uint64_t)blk[i * 8ul + (size_t)b]) << (b * 8);
		st[i] ^= w;
	}
	keccak_f1600(st);
	for (size_t i = 0ul; i < outlen; i++) out[i] = (uint8_t)(st[i >> 3] >> ((i & 7ul) * 8ul));
}
int sha3_256(const uint8_t *data, size_t len, uint8_t out[32]) {
	if (!out || (!data && len)) return -1;
	sha3_core(data, len, out, 32ul, 136ul);
	return 0;
}
int sha3_512(const uint8_t *data, size_t len, uint8_t out[64]) {
	if (!out || (!data && len)) return -1;
	sha3_core(data, len, out, 64ul, 72ul);
	return 0;
}

/* RFC 5869 HKDF-SHA256 */
int hkdf_sha256_extract(const uint8_t *salt, size_t salt_len, const uint8_t *ikm, size_t ikm_len, uint8_t prk[32]) {
	if (!prk || (!ikm && ikm_len)) return -1;
	uint8_t zsalt[32];
	if (!salt || salt_len == 0ul) { ios18_memset(zsalt, 0, 32); salt = zsalt; salt_len = 32ul; }
	CCHmac(2u /* SHA256 */, salt, salt_len, ikm, ikm_len, prk);
	return 0;
}
int hkdf_sha256_expand(const uint8_t prk[32], const uint8_t *info, size_t info_len, uint8_t *okm, size_t okm_len) {
	if (!prk || !okm || okm_len > 255ul * 32ul) return -1;
	uint8_t t[32]; size_t tlen = 0ul, done = 0ul; uint8_t ctr = 1u;
	while (done < okm_len) {
		CCHmacContext hc;
		CCHmacInit(&hc, 2u, prk, 32ul);
		if (tlen) CCHmacUpdate(&hc, t, tlen);
		if (info && info_len) CCHmacUpdate(&hc, info, info_len);
		CCHmacUpdate(&hc, &ctr, 1ul);
		CCHmacFinal(&hc, t);
		tlen = 32ul;
		size_t take = okm_len - done; if (take > 32ul) take = 32ul;
		ios18_memcpy(okm + done, t, take);
		done += take; ctr++;
	}
	explicit_bzero(t, sizeof(t));
	return 0;
}
int hkdf_sha256(const uint8_t *salt, size_t salt_len, const uint8_t *ikm, size_t ikm_len,
                const uint8_t *info, size_t info_len, uint8_t *okm, size_t okm_len) {
	uint8_t prk[32];
	if (hkdf_sha256_extract(salt, salt_len, ikm, ikm_len, prk) != 0) return -1;
	int r = hkdf_sha256_expand(prk, info, info_len, okm, okm_len);
	explicit_bzero(prk, sizeof(prk));
	return r;
}

/* RFC 7748 X25519 ECDH (5-limb radix 2^51 GF(2^255-19) using native AArch64 mul/umulh) */
typedef uint64_t fe255[5];
#define FE_M51 0x0007ffffffffffffull
static inline void fe_car(fe255 o) {
	uint64_t c;
	c = o[0] >> 51; o[0] &= FE_M51; o[1] += c;
	c = o[1] >> 51; o[1] &= FE_M51; o[2] += c;
	c = o[2] >> 51; o[2] &= FE_M51; o[3] += c;
	c = o[3] >> 51; o[3] &= FE_M51; o[4] += c;
	c = o[4] >> 51; o[4] &= FE_M51; o[0] += c * 19ull;
	c = o[0] >> 51; o[0] &= FE_M51; o[1] += c;
}
static inline void fe_cswap(fe255 p, fe255 q, int b) {
	uint64_t m = 0ull - (uint64_t)(b & 1);
	for (int i = 0; i < 5; i++) { uint64_t t = m & (p[i] ^ q[i]); p[i] ^= t; q[i] ^= t; }
}
static inline void fe_add(fe255 o, const fe255 a, const fe255 b) {
	for (int i = 0; i < 5; i++) o[i] = a[i] + b[i];
}
static inline void fe_sub(fe255 o, const fe255 a, const fe255 b) {
	const uint64_t p0 = 4ull * ((1ull << 51) - 19ull);
	const uint64_t p1 = 4ull * ((1ull << 51) - 1ull);
	o[0] = (a[0] + p0) - b[0];
	o[1] = (a[1] + p1) - b[1];
	o[2] = (a[2] + p1) - b[2];
	o[3] = (a[3] + p1) - b[3];
	o[4] = (a[4] + p1) - b[4];
}
static void fe_mul(fe255 o, const fe255 a, const fe255 b) {
	typedef unsigned __int128 u128;
	uint64_t a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4];
	uint64_t b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3], b4 = b[4];
	uint64_t s1 = b1 * 19ull, s2 = b2 * 19ull, s3 = b3 * 19ull, s4 = b4 * 19ull;
	u128 t0 = (u128)a0*b0 + (u128)a1*s4 + (u128)a2*s3 + (u128)a3*s2 + (u128)a4*s1;
	u128 t1 = (u128)a0*b1 + (u128)a1*b0 + (u128)a2*s4 + (u128)a3*s3 + (u128)a4*s2;
	u128 t2 = (u128)a0*b2 + (u128)a1*b1 + (u128)a2*b0 + (u128)a3*s4 + (u128)a4*s3;
	u128 t3 = (u128)a0*b3 + (u128)a1*b2 + (u128)a2*b1 + (u128)a3*b0 + (u128)a4*s4;
	u128 t4 = (u128)a0*b4 + (u128)a1*b3 + (u128)a2*b2 + (u128)a3*b1 + (u128)a4*b0;
	u128 c;
	c = t0 >> 51; o[0] = (uint64_t)t0 & FE_M51; t1 += c;
	c = t1 >> 51; o[1] = (uint64_t)t1 & FE_M51; t2 += c;
	c = t2 >> 51; o[2] = (uint64_t)t2 & FE_M51; t3 += c;
	c = t3 >> 51; o[3] = (uint64_t)t3 & FE_M51; t4 += c;
	c = t4 >> 51; o[4] = (uint64_t)t4 & FE_M51;
	u128 w = (u128)o[0] + c * 19u;
	o[0] = (uint64_t)w & FE_M51;
	o[1] += (uint64_t)(w >> 51);
}
static void fe_sqr(fe255 o, const fe255 a) {
	typedef unsigned __int128 u128;
	uint64_t a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4];
	uint64_t a0_2 = a0 * 2ull, a1_2 = a1 * 2ull;
	uint64_t a3_19 = a3 * 19ull, a3_38 = a3 * 38ull, a4_19 = a4 * 19ull, a4_38 = a4 * 38ull;
	u128 t0 = (u128)a0*a0 + (u128)a1*a4_38 + (u128)a2*a3_38;
	u128 t1 = (u128)a0_2*a1 + (u128)a2*a4_38 + (u128)a3*a3_19;
	u128 t2 = (u128)a0_2*a2 + (u128)a1*a1 + (u128)a3*a4_38;
	u128 t3 = (u128)a0_2*a3 + (u128)a1_2*a2 + (u128)a4*a4_19;
	u128 t4 = (u128)a0_2*a4 + (u128)a1_2*a3 + (u128)a2*a2;
	u128 c;
	c = t0 >> 51; o[0] = (uint64_t)t0 & FE_M51; t1 += c;
	c = t1 >> 51; o[1] = (uint64_t)t1 & FE_M51; t2 += c;
	c = t2 >> 51; o[2] = (uint64_t)t2 & FE_M51; t3 += c;
	c = t3 >> 51; o[3] = (uint64_t)t3 & FE_M51; t4 += c;
	c = t4 >> 51; o[4] = (uint64_t)t4 & FE_M51;
	u128 w = (u128)o[0] + c * 19u;
	o[0] = (uint64_t)w & FE_M51;
	o[1] += (uint64_t)(w >> 51);
}
static inline uint64_t rd_le64(const uint8_t *p) {
	return (uint64_t)p[0] | ((uint64_t)p[1] << 8) | ((uint64_t)p[2] << 16) | ((uint64_t)p[3] << 24) |
	       ((uint64_t)p[4] << 32) | ((uint64_t)p[5] << 40) | ((uint64_t)p[6] << 48) | ((uint64_t)p[7] << 56);
}
static void fe_unpack(fe255 o, const uint8_t s[32]) {
	uint64_t w0 = rd_le64(s), w1 = rd_le64(s + 8), w2 = rd_le64(s + 16), w3 = rd_le64(s + 24);
	o[0] = w0 & FE_M51;
	o[1] = ((w0 >> 51) | (w1 << 13)) & FE_M51;
	o[2] = ((w1 >> 38) | (w2 << 26)) & FE_M51;
	o[3] = ((w2 >> 25) | (w3 << 39)) & FE_M51;
	o[4] = (w3 >> 12) & FE_M51;
}
static void fe_pack(uint8_t out[32], const fe255 h) {
	fe255 t; for (int i = 0; i < 5; i++) t[i] = h[i];
	fe_car(t); fe_car(t);
	uint64_t q = (t[0] + 19ull) >> 51;
	q = (t[1] + q) >> 51;
	q = (t[2] + q) >> 51;
	q = (t[3] + q) >> 51;
	q = (t[4] + q) >> 51;
	t[0] += 19ull * q;
	uint64_t c;
	c = t[0] >> 51; t[0] &= FE_M51; t[1] += c;
	c = t[1] >> 51; t[1] &= FE_M51; t[2] += c;
	c = t[2] >> 51; t[2] &= FE_M51; t[3] += c;
	c = t[3] >> 51; t[3] &= FE_M51; t[4] = (t[4] + c) & FE_M51;
	uint64_t w0 = t[0] | (t[1] << 51);
	uint64_t w1 = (t[1] >> 13) | (t[2] << 38);
	uint64_t w2 = (t[2] >> 26) | (t[3] << 25);
	uint64_t w3 = (t[3] >> 39) | (t[4] << 12);
	uint64_t ws[4] = { w0, w1, w2, w3 };
	for (int i = 0; i < 4; i++) for (int b = 0; b < 8; b++) out[i * 8 + b] = (uint8_t)(ws[i] >> (b * 8));
}
static void fe_inv(fe255 o, const fe255 x) {
	fe255 c; for (int i = 0; i < 5; i++) c[i] = x[i];
	for (int i = 253; i >= 0; i--) {
		fe_sqr(c, c);
		if (i != 2 && i != 4) fe_mul(c, c, x);
	}
	for (int i = 0; i < 5; i++) o[i] = c[i];
}
int x25519(uint8_t q[32], const uint8_t n[32], const uint8_t p[32]) {
	if (!q || !n || !p) return -1;
	static const fe255 a24 = { 121665ull, 0ull, 0ull, 0ull, 0ull };
	uint8_t z[32]; for (int i = 0; i < 32; i++) z[i] = n[i];
	z[31] = (uint8_t)((n[31] & 127u) | 64u);
	z[0] &= 248u;
	fe255 x, a, b, c, d, e, f;
	fe_unpack(x, p);
	for (int i = 0; i < 5; i++) { a[i] = 0; b[i] = x[i]; c[i] = 0; d[i] = 0; }
	a[0] = d[0] = 1ull;
	for (int i = 254; i >= 0; i--) {
		int r = (z[i >> 3] >> (i & 7)) & 1;
		fe_cswap(a, b, r); fe_cswap(c, d, r);
		fe_add(e, a, c); fe_sub(a, a, c);
		fe_add(c, b, d); fe_sub(b, b, d);
		fe_mul(d, e, e); fe_mul(f, a, a);
		fe_mul(a, c, a); fe_mul(c, b, e);
		fe_add(e, a, c); fe_sub(a, a, c);
		fe_mul(b, a, a); fe_sub(c, d, f);
		fe_mul(a, c, a24); fe_add(a, a, d);
		fe_mul(c, c, a); fe_mul(a, d, f);
		fe_mul(d, b, x); fe_mul(b, e, e);
		fe_cswap(a, b, r); fe_cswap(c, d, r);
	}
	fe_inv(c, c); fe_mul(a, a, c);
	fe_pack(q, a);
	return 0;
}
int x25519_base(uint8_t pub[32], const uint8_t priv[32]) {
	static const uint8_t base9[32] = { 9 };
	return x25519(pub, priv, base9);
}

/* POSIX mmap/munmap/mprotect, stdio ungetc/getline/getdelim, wchar helpers (#536) */
void *mmap(void *addr, size_t len, int prot, int flags, int fd, long off) {
	int e = 0; long r = sc6(197, (long)addr, (long)len, prot, flags, fd, off, &e);
	if (e || r == -1) return (void *)-1;
	return (void *)r;
}
int munmap(void *addr, size_t len) { return sys_munmap(addr, len); }
int mprotect(void *addr, size_t len, int prot) { return sys_mprotect(addr, len, prot); }
int ungetc(int c, FILE *fp) {
	if (!fp || c == -1 || fp->unget_v >= 4u) return -1;
	fp->unget_c[fp->unget_v++] = (uint8_t)c;
	fp->eof = 0u;
	return (int)(uint8_t)c;
}
long getdelim(char **lineptr, size_t *n, int delim, FILE *fp) {
	if (!lineptr || !n || !fp) return -1;
	if (!*lineptr || *n == 0ul) {
		size_t cap = 64ul;
		char *buf = (char *)ios18_malloc(cap);
		if (!buf) return -1;
		*lineptr = buf; *n = cap;
	}
	size_t len = 0ul;
	for (;;) {
		int c = fgetc(fp);
		if (c < 0) { if (len == 0ul) return -1; break; }
		if (len + 2ul > *n) {
			size_t ncap = (*n) * 2ul;
			char *nb = (char *)ios18_realloc(*lineptr, ncap);
			if (!nb) return -1;
			*lineptr = nb; *n = ncap;
		}
		(*lineptr)[len++] = (char)c;
		if (c == delim) break;
	}
	(*lineptr)[len] = '\0';
	return (long)len;
}
long getline(char **lineptr, size_t *n, FILE *fp) { return getdelim(lineptr, n, '\n', fp); }
size_t wcslen(const int *s) { size_t n = 0ul; if (s) while (s[n]) n++; return n; }
int wcscmp(const int *a, const int *b) {
	if (!a || !b) return (a == b) ? 0 : (a ? 1 : -1);
	while (*a && *a == *b) { a++; b++; }
	return (*a < *b) ? -1 : (*a > *b) ? 1 : 0;
}
int *wmemcpy(int *dst, const int *src, size_t n) {
	if (dst && src && n) ios18_memcpy(dst, src, n * sizeof(int));
	return dst;
}
int *wmemset(int *dst, int c, size_t n) {
	if (dst) for (size_t i = 0ul; i < n; i++) dst[i] = c;
	return dst;
}

/* ==== #537: FIPS 202 SHAKE128/256, RFC 8032 Pure Ed25519, fnmatch, getopt, pthread_barrier, sem_*, sigset ==== */
static void shake_xof(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen, size_t rate) {
	uint64_t st[25]; ios18_memset(st, 0, sizeof(st));
	uint8_t blk[168];
	while (inlen >= rate) {
		for (size_t i = 0ul; i < rate / 8ul; i++) {
			uint64_t w = 0ull;
			for (int b = 0; b < 8; b++) w |= ((uint64_t)in[i * 8ul + (size_t)b]) << (b * 8);
			st[i] ^= w;
		}
		keccak_f1600(st);
		in += rate; inlen -= rate;
	}
	ios18_memset(blk, 0, rate);
	if (inlen) ios18_memcpy(blk, in, inlen);
	blk[inlen] ^= 0x1fu;
	blk[rate - 1ul] ^= 0x80u;
	for (size_t i = 0ul; i < rate / 8ul; i++) {
		uint64_t w = 0ull;
		for (int b = 0; b < 8; b++) w |= ((uint64_t)blk[i * 8ul + (size_t)b]) << (b * 8);
		st[i] ^= w;
	}
	keccak_f1600(st);
	size_t off = 0ul;
	while (off < outlen) {
		size_t take = outlen - off; if (take > rate) take = rate;
		for (size_t i = 0ul; i < take; i++) out[off + i] = (uint8_t)(st[i >> 3] >> ((i & 7ul) * 8ul));
		off += take;
		if (off < outlen) keccak_f1600(st);
	}
}
int shake128(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen) {
	if ((!in && inlen) || (!out && outlen)) return -1;
	shake_xof(in, inlen, out, outlen, 168ul); return 0;
}
int shake256(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen) {
	if ((!in && inlen) || (!out && outlen)) return -1;
	shake_xof(in, inlen, out, outlen, 136ul); return 0;
}

/* RFC 8032 Pure Ed25519 (reusing 5-limb radix 2^51 fe255 & CC_SHA512) */
struct ed_pt { fe255 x, y, z, t; };
static const fe255 ED_D      = { 0x34dca135978a3ull, 0x1a8283b156ebdull, 0x5e7a26001c029ull, 0x739c663a03cbbull, 0x52036cee2b6ffull };
static const fe255 ED_D2     = { 0x69b9426b2f159ull, 0x35050762add7aull, 0x3cf44c0038052ull, 0x6738cc7407977ull, 0x2406d9dc56dffull };
static const fe255 ED_SQRT_M1= { 0x61b274a0ea0b0ull, 0x0d5a5fc8f189dull, 0x7ef5e9cbd0c60ull, 0x78595a6804c9eull, 0x2b8324804fc1dull };
static const fe255 ED_BX     = { 0x62d608f25d51aull, 0x412a4b4f6592aull, 0x75b7171a4b31dull, 0x1ff60527118feull, 0x216936d3cd6e5ull };
static const fe255 ED_BY     = { 0x6666666666658ull, 0x4ccccccccccccull, 0x1999999999999ull, 0x3333333333333ull, 0x6666666666666ull };
static const fe255 ED_BT     = { 0x68ab3a5b7dda3ull, 0x00eea2a5eadbbull, 0x2af8df483c27eull, 0x332b375274732ull, 0x67875f0fd78b7ull };
static const uint8_t ED_L[32] = {
	0xed,0xd3,0xf5,0x5c,0x1a,0x63,0x12,0x58,0xd6,0x9c,0xf7,0xa2,0xde,0xf9,0xde,0x14,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10
};
static void fe_copy(fe255 o, const fe255 a) { for (int i = 0; i < 5; i++) o[i] = a[i]; }
static void fe_neg(fe255 o, const fe255 a) {
	static const fe255 z = {0};
	fe255 t; fe_copy(t, a); fe_car(t);
	fe_sub(o, z, t); fe_car(o);
}
static int fe_eq(const fe255 a, const fe255 b) {
	uint8_t pa[32], pb[32]; fe_pack(pa, a); fe_pack(pb, b);
	return (timingsafe_bcmp(pa, pb, 32ul) == 0);
}
static void ed_pow22523(fe255 o, const fe255 x) {
	/* x^((p-5)/8) = x^(2^252 - 3): binary exponentiation, bit 251..0 (all 1 except bit 1 = 0) */
	fe255 c; fe_copy(c, x);
	for (int i = 250; i >= 0; i--) {
		fe_sqr(c, c);
		if (i != 1) fe_mul(c, c, x);
	}
	fe_copy(o, c);
}
static void ed_base_pt(struct ed_pt *p) {
	fe_copy(p->x, ED_BX); fe_copy(p->y, ED_BY);
	p->z[0] = 1ull; p->z[1] = p->z[2] = p->z[3] = p->z[4] = 0ull;
	fe_copy(p->t, ED_BT);
}
static void ed_id_pt(struct ed_pt *p) {
	for (int i = 0; i < 5; i++) { p->x[i] = p->y[i] = p->z[i] = p->t[i] = 0ull; }
	p->y[0] = 1ull; p->z[0] = 1ull;
}
static void ed_add(struct ed_pt *r, const struct ed_pt *p, const struct ed_pt *q) {
	fe255 a, b, c, d, e, f, g, h, t0, t1;
	fe_sub(t0, p->y, p->x); fe_sub(t1, q->y, q->x); fe_mul(a, t0, t1);
	fe_add(t0, p->y, p->x); fe_add(t1, q->y, q->x); fe_mul(b, t0, t1);
	fe_mul(c, p->t, ED_D2); fe_mul(c, c, q->t);
	fe_mul(d, p->z, q->z); fe_add(d, d, d);
	fe_sub(e, b, a); fe_sub(f, d, c); fe_add(g, d, c); fe_add(h, b, a);
	fe_mul(r->x, e, f); fe_mul(r->y, g, h); fe_mul(r->t, e, h); fe_mul(r->z, f, g);
}
static void ed_dbl(struct ed_pt *r, const struct ed_pt *p) {
	fe255 a, b, c, s, e, f, g, h;
	fe_sqr(a, p->x);
	fe_sqr(b, p->y);
	fe_sqr(c, p->z); fe_add(c, c, c);
	fe_add(s, p->x, p->y); fe_sqr(s, s);
	fe_add(h, a, b);
	fe_sub(e, h, s);
	fe_sub(g, a, b);
	fe_add(f, c, g);
	fe_mul(r->x, e, f); fe_mul(r->y, g, h); fe_mul(r->t, e, h); fe_mul(r->z, f, g);
}
static void ed_select(struct ed_pt *out, const struct ed_pt tbl[16], uint32_t idx) {
	uint64_t *dst = (uint64_t *)out;
	ed_id_pt(out);
	for (uint32_t k = 1u; k < 16u; k++) {
		uint64_t m = 0ull - (uint64_t)(k == idx);
		const uint64_t *src = (const uint64_t *)&tbl[k];
		dst[0] ^= m & (dst[0] ^ src[0]);   dst[1] ^= m & (dst[1] ^ src[1]);
		dst[2] ^= m & (dst[2] ^ src[2]);   dst[3] ^= m & (dst[3] ^ src[3]);
		dst[4] ^= m & (dst[4] ^ src[4]);   dst[5] ^= m & (dst[5] ^ src[5]);
		dst[6] ^= m & (dst[6] ^ src[6]);   dst[7] ^= m & (dst[7] ^ src[7]);
		dst[8] ^= m & (dst[8] ^ src[8]);   dst[9] ^= m & (dst[9] ^ src[9]);
		dst[10] ^= m & (dst[10] ^ src[10]); dst[11] ^= m & (dst[11] ^ src[11]);
		dst[12] ^= m & (dst[12] ^ src[12]); dst[13] ^= m & (dst[13] ^ src[13]);
		dst[14] ^= m & (dst[14] ^ src[14]); dst[15] ^= m & (dst[15] ^ src[15]);
		dst[16] ^= m & (dst[16] ^ src[16]); dst[17] ^= m & (dst[17] ^ src[17]);
		dst[18] ^= m & (dst[18] ^ src[18]); dst[19] ^= m & (dst[19] ^ src[19]);
	}
}
static void ed_double_scalarmult(struct ed_pt *out, const struct ed_pt *p1, const uint8_t s1[32],
                                 const struct ed_pt *p2, const uint8_t s2[32]) {
	struct ed_pt p12, r;
	ed_add(&p12, p1, p2);
	ed_id_pt(&r);
	for (int i = 255; i >= 0; i--) {
		if (i < 255) ed_dbl(&r, &r);
		int b1 = (s1[i >> 3] >> (i & 7)) & 1;
		int b2 = (s2[i >> 3] >> (i & 7)) & 1;
		int idx = b1 | (b2 << 1);
		if (idx == 1) ed_add(&r, &r, p1);
		else if (idx == 2) ed_add(&r, &r, p2);
		else if (idx == 3) ed_add(&r, &r, &p12);
	}
	*out = r;
}
static void ed_scalarmult(struct ed_pt *out, const struct ed_pt *base, const uint8_t s[32]) {
	struct ed_pt tbl[16], r, sel;
	ed_id_pt(&tbl[0]);
	tbl[1] = *base;
	for (int k = 2; k < 16; k++) ed_add(&tbl[k], &tbl[k - 1], base);
	ed_id_pt(&r);
	for (int i = 63; i >= 0; i--) {
		if (i < 63) { ed_dbl(&r, &r); ed_dbl(&r, &r); ed_dbl(&r, &r); ed_dbl(&r, &r); }
		uint32_t nib = (uint32_t)((s[i >> 1] >> ((i & 1) * 4)) & 0xfu);
		ed_select(&sel, tbl, nib);
		ed_add(&r, &r, &sel);
	}
	*out = r;
}
static void ed_pack(uint8_t out[32], const struct ed_pt *p) {
	fe255 zi, x, y; uint8_t xb[32];
	fe_inv(zi, p->z); fe_mul(x, p->x, zi); fe_mul(y, p->y, zi);
	fe_pack(out, y); fe_pack(xb, x);
	out[31] = (uint8_t)((out[31] & 0x7fu) | ((xb[0] & 1u) << 7));
}
static int ed_unpack(struct ed_pt *p, const uint8_t s[32]) {
	uint8_t xsign = (uint8_t)(s[31] >> 7);
	fe255 y, y2, u, v, v3, v7, x, chk, nu;
	static const fe255 one = { 1ull, 0ull, 0ull, 0ull, 0ull };
	static const fe255 zero = { 0ull };
	uint8_t s_clean[32], y_canon[32];
	ios18_memcpy(s_clean, s, 32); s_clean[31] &= 0x7fu;
	fe_unpack(y, s_clean);
	fe_pack(y_canon, y);
	if (timingsafe_bcmp(s_clean, y_canon, 32ul) != 0) return -1;
	fe_mul(y2, y, y);
	fe_sub(u, y2, one); fe_car(u); fe_car(u);
	fe_mul(v, ED_D, y2); fe_add(v, v, one);
	fe_mul(v3, v, v); fe_mul(v3, v3, v);
	fe_mul(v7, v3, v3); fe_mul(v7, v7, v);
	fe_mul(x, u, v7); ed_pow22523(x, x);
	fe_mul(x, x, u); fe_mul(x, x, v3);
	fe_mul(chk, x, x); fe_mul(chk, chk, v);
	if (!fe_eq(chk, u)) {
		fe_sub(nu, zero, u);
		if (!fe_eq(chk, nu)) return -1;
		fe_mul(x, x, ED_SQRT_M1);
	}
	uint8_t xb[32]; fe_pack(xb, x);
	uint8_t is_zero = 1u;
	for (int i = 0; i < 32; i++) if (xb[i] != 0u) is_zero = 0u;
	if (is_zero && xsign) return -1;
	if ((xb[0] & 1u) != xsign) fe_neg(x, x);
	fe_copy(p->x, x); fe_copy(p->y, y); fe_copy(p->z, one); fe_mul(p->t, x, y);
	return 0;
}
static int ed_lt_L(const uint8_t s[32]) {
	for (int i = 31; i >= 0; i--) {
		if (s[i] < ED_L[i]) return 1;
		if (s[i] > ED_L[i]) return 0;
	}
	return 0;
}
static inline int64_t ed_shr8(int64_t v) {
	return (v >= 0) ? (v >> 8) : -(((-v) + 255ll) >> 8);
}
static void ed_modL(uint8_t r[32], int64_t x[64]) {
	int64_t c = 0;
	for (int i = 0; i < 64; i++) {
		x[i] += c; c = ed_shr8(x[i]); x[i] -= c * 256ll;
	}
	for (int i = 63; i >= 32; i--) {
		int64_t carry = 0;
		for (int j = i - 32; j < i - 12; j++) {
			x[j] += carry - 16ll * x[i] * (int64_t)ED_L[j - (i - 32)];
			carry = ed_shr8(x[j] + 128ll);
			x[j] -= carry * 256ll;
		}
		x[i - 12] += carry;
		x[i] = 0;
	}
	c = 0;
	for (int j = 0; j < 32; j++) {
		x[j] += c; c = ed_shr8(x[j]); x[j] -= c * 256ll;
	}
	while (c > 0) {
		int64_t d = c; c = 0;
		for (int j = 0; j < 16; j++) {
			x[j] += c - 16ll * d * (int64_t)ED_L[j];
			c = ed_shr8(x[j]); x[j] -= c * 256ll;
		}
		for (int j = 16; j < 32; j++) {
			x[j] += c; c = ed_shr8(x[j]); x[j] -= c * 256ll;
		}
	}
	while (c < 0) {
		int64_t c2 = 0;
		for (int j = 0; j < 32; j++) {
			x[j] += c2 + (int64_t)ED_L[j];
			c2 = ed_shr8(x[j]); x[j] -= c2 * 256ll;
		}
		c += c2;
	}
	int64_t q = x[31] >> 4;
	c = 0;
	for (int j = 0; j < 32; j++) {
		x[j] += c - q * (int64_t)ED_L[j];
		c = ed_shr8(x[j]); x[j] -= c * 256ll;
	}
	while (c < 0) {
		int64_t c2 = 0;
		for (int j = 0; j < 32; j++) {
			x[j] += c2 + (int64_t)ED_L[j];
			c2 = ed_shr8(x[j]); x[j] -= c2 * 256ll;
		}
		c += c2;
	}
	for (int i = 0; i < 32; i++) r[i] = (uint8_t)(x[i] & 255ll);
	while (!ed_lt_L(r)) {
		int borrow = 0;
		for (int i = 0; i < 32; i++) {
			int d = (int)r[i] - (int)ED_L[i] - borrow;
			if (d < 0) { d += 256; borrow = 1; } else borrow = 0;
			r[i] = (uint8_t)d;
		}
	}
}
static void ed_reduce64(uint8_t out[32], const uint8_t in[64]) {
	int64_t x[64];
	for (int i = 0; i < 64; i++) x[i] = (int64_t)in[i];
	ed_modL(out, x);
}
int ed25519_public_key(uint8_t pk[32], const uint8_t sk[32]) {
	if (!pk || !sk) return -1;
	uint8_t h[64]; CC_SHA512(sk, 32u, h);
	h[0] &= 248u; h[31] = (uint8_t)((h[31] & 127u) | 64u);
	struct ed_pt b, a; ed_base_pt(&b); ed_scalarmult(&a, &b, h);
	ed_pack(pk, &a);
	explicit_bzero(h, sizeof(h));
	return 0;
}
int ed25519_sign(uint8_t sig[64], const uint8_t *msg, size_t mlen, const uint8_t sk[32], const uint8_t pk[32]) {
	if (!sig || !sk || !pk || (!msg && mlen)) return -1;
	uint8_t h[64], r64[64], r[32], k64[64], k[32];
	CC_SHA512(sk, 32u, h);
	h[0] &= 248u; h[31] = (uint8_t)((h[31] & 127u) | 64u);
	CC_SHA512_CTX hc;
	CC_SHA512_Init(&hc); CC_SHA512_Update(&hc, h + 32, 32u);
	if (mlen) CC_SHA512_Update(&hc, msg, (uint32_t)mlen);
	CC_SHA512_Final(r64, &hc);
	ed_reduce64(r, r64);
	struct ed_pt b, R; ed_base_pt(&b); ed_scalarmult(&R, &b, r);
	ed_pack(sig, &R);
	CC_SHA512_Init(&hc); CC_SHA512_Update(&hc, sig, 32u); CC_SHA512_Update(&hc, pk, 32u);
	if (mlen) CC_SHA512_Update(&hc, msg, (uint32_t)mlen);
	CC_SHA512_Final(k64, &hc);
	ed_reduce64(k, k64);
	int64_t x[64]; ios18_memset(x, 0, sizeof(x));
	for (int i = 0; i < 32; i++) x[i] = (int64_t)r[i];
	for (int i = 0; i < 32; i++) for (int j = 0; j < 32; j++) x[i + j] += (int64_t)k[i] * (int64_t)h[j];
	ed_modL(sig + 32, x);
	explicit_bzero(h, sizeof(h)); explicit_bzero(r, sizeof(r));
	return 0;
}
int ed25519_verify(const uint8_t sig[64], const uint8_t *msg, size_t mlen, const uint8_t pk[32]) {
	if (!sig || !pk || (!msg && mlen)) return -1;
	if (!ed_lt_L(sig + 32)) return -1;
	struct ed_pt A, b, R, nA, lhs;
	if (ed_unpack(&A, pk) != 0) return -1;
	if (ed_unpack(&R, sig) != 0) return -1;
	uint8_t k64[64], k[32], p_lhs[32];
	CC_SHA512_CTX hc;
	CC_SHA512_Init(&hc); CC_SHA512_Update(&hc, sig, 32u); CC_SHA512_Update(&hc, pk, 32u);
	if (mlen) CC_SHA512_Update(&hc, msg, (uint32_t)mlen);
	CC_SHA512_Final(k64, &hc);
	ed_reduce64(k, k64);
	ed_base_pt(&b);
	fe_neg(nA.x, A.x); fe_copy(nA.y, A.y); fe_copy(nA.z, A.z); fe_neg(nA.t, A.t);
	ed_double_scalarmult(&lhs, &b, sig + 32, &nA, k);
	ed_pack(p_lhs, &lhs);
	return (timingsafe_bcmp(p_lhs, sig, 32ul) == 0) ? 0 : -1;
}

/* POSIX fnmatch, getopt, pthread_barrier, sem_*, sigset* (#537) */
int fnmatch(const char *pat, const char *str, int flags) {
	if (!pat || !str) return 1;
	const char *p = pat, *s = str, *star_p = (const char *)0, *star_s = (const char *)0;
	int noesc = (flags & 2) != 0, pathname = (flags & 1) != 0;
	while (*s) {
		if (*p == '*') {
			while (*p == '*') p++;
			if (!*p) return (pathname && ios18_strchr(s, '/')) ? 1 : 0;
			star_p = p; star_s = s; continue;
		}
		if (*p == '?' && !(pathname && *s == '/')) { p++; s++; continue; }
		if (*p == '[') {
			const char *q = p + 1; int neg = 0, ok = 0;
			if (*q == '!' || *q == '^') { neg = 1; q++; }
			while (*q && *q != ']') {
				char lo = *q++;
				if (*q == '-' && q[1] && q[1] != ']') { q++; char hi = *q++; if (*s >= lo && *s <= hi) ok = 1; }
				else if (*s == lo) ok = 1;
			}
			if (*q == ']' && ok != neg && !(pathname && *s == '/')) { p = q + 1; s++; continue; }
		} else {
			char pc = *p;
			if (pc == '\\' && !noesc && p[1]) pc = *++p;
			if (pc && pc == *s) { p++; s++; continue; }
		}
		if (star_p && !(pathname && *star_s == '/')) { s = ++star_s; p = star_p; continue; }
		return 1;
	}
	while (*p == '*') p++;
	return (*p == '\0') ? 0 : 1;
}
char *optarg = (char *)0;
int optind = 1, opterr = 1, optopt = 0;
static int g_optpos = 1;
int getopt(int argc, char *const argv[], const char *optstring) {
	if (!argv || !optstring || optind >= argc) return -1;
	const char *arg = argv[optind];
	if (!arg || arg[0] != '-' || arg[1] == '\0') return -1;
	if (arg[1] == '-' && arg[2] == '\0') { optind++; g_optpos = 1; return -1; }
	char c = arg[g_optpos++];
	if (!arg[g_optpos]) { optind++; g_optpos = 1; }
	const char *sp = ios18_strchr(optstring, c);
	if (!sp || c == ':') { optopt = (int)(uint8_t)c; return '?'; }
	if (sp[1] == ':') {
		if (g_optpos > 1) { optarg = (char *)(arg + g_optpos); optind++; g_optpos = 1; }
		else if (optind < argc) { optarg = argv[optind++]; }
		else { optopt = (int)(uint8_t)c; return (optstring[0] == ':') ? ':' : '?'; }
	} else optarg = (char *)0;
	return (int)(uint8_t)c;
}
struct ios18_barrier { os_unfair_lock lk; uint32_t count; uint32_t arrived; uint32_t gen; };
int pthread_barrier_init(struct ios18_barrier *b, const void *attr, uint32_t count) {
	(void)attr; if (!b || count == 0u) return 22;
	b->lk._os_unfair_lock_opaque = 0u; b->count = count; b->arrived = 0u; b->gen = 0u; return 0;
}
int pthread_barrier_destroy(struct ios18_barrier *b) { (void)b; return 0; }
int pthread_barrier_wait(struct ios18_barrier *b) {
	if (!b || b->count == 0u) return 22;
	os_unfair_lock_lock(&b->lk);
	uint32_t my_gen = b->gen;
	if (++b->arrived >= b->count) {
		b->arrived = 0u;
		b->gen = my_gen + 1u;
		os_unfair_lock_unlock(&b->lk);
		int e = 0; (void)sc6(516, 0x0101, (long)&b->gen, 0, 0, 0, 0, &e);
		return -1; /* PTHREAD_BARRIER_SERIAL_THREAD */
	}
	os_unfair_lock_unlock(&b->lk);
	while (__atomic_load_n(&b->gen, __ATOMIC_ACQUIRE) == my_gen) {
		int e = 0; (void)sc6(515, 1, (long)&b->gen, (long)my_gen, 10000, 0, 0, &e);
	}
	return 0;
}
struct ios18_sem { volatile int32_t val; };
int sem_init(struct ios18_sem *s, int pshared, unsigned int val) {
	(void)pshared; if (!s) return -1;
	__atomic_store_n(&s->val, (int32_t)val, __ATOMIC_RELEASE); return 0;
}
int sem_destroy(struct ios18_sem *s) { (void)s; return 0; }
int sem_trywait(struct ios18_sem *s) {
	if (!s) return -1;
	int32_t c = __atomic_load_n(&s->val, __ATOMIC_ACQUIRE);
	while (c > 0) {
		if (__atomic_compare_exchange_n(&s->val, &c, c - 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) return 0;
	}
	*__error() = 35; return -1; /* EAGAIN */
}
int sem_wait(struct ios18_sem *s) {
	if (!s) return -1;
	for (uint32_t i = 0u; i < 4000u; i++) {
		int32_t c = __atomic_load_n(&s->val, __ATOMIC_ACQUIRE);
		if (c > 0) {
			if (__atomic_compare_exchange_n(&s->val, &c, c - 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) return 0;
			continue;
		}
		int e = 0; (void)sc6(515, 1, (long)&s->val, (long)c, 5000, 0, 0, &e);
	}
	return -1;
}
int sem_post(struct ios18_sem *s) {
	if (!s) return -1;
	__atomic_add_fetch(&s->val, 1, __ATOMIC_ACQ_REL);
	int e = 0; (void)sc6(516, 0x0101, (long)&s->val, 0, 0, 0, 0, &e);
	return 0;
}
static uint32_t g_sigmask = 0u;
int sigemptyset(uint32_t *set) { if (!set) return -1; *set = 0u; return 0; }
int sigfillset(uint32_t *set) { if (!set) return -1; *set = ~0u; return 0; }
int sigaddset(uint32_t *set, int sig) { if (!set || sig < 1 || sig > 31) return -1; *set |= (1u << (sig - 1)); return 0; }
int sigdelset(uint32_t *set, int sig) { if (!set || sig < 1 || sig > 31) return -1; *set &= ~(1u << (sig - 1)); return 0; }
int sigismember(const uint32_t *set, int sig) { if (!set || sig < 1 || sig > 31) return -1; return (*set & (1u << (sig - 1))) ? 1 : 0; }
int sigprocmask(int how, const uint32_t *set, uint32_t *oset) {
	if (oset) *oset = g_sigmask;
	if (!set) return 0;
	if (how == 1 /* SIG_BLOCK */) g_sigmask |= *set;
	else if (how == 2 /* SIG_UNBLOCK */) g_sigmask &= ~*set;
	else if (how == 3 /* SIG_SETMASK */) g_sigmask = *set;
	else return -1;
	return 0;
}

/* ==== #538: HKDF-SHA384/512, NIST P-256 (secp256r1) ECDH/ECDSA (RFC 6979), POSIX TSD/attr/IO/qsort_r/yield ==== */
static int hkdf_alg_extract(uint32_t alg, size_t hlen, const uint8_t *salt, size_t salt_len,
                            const uint8_t *ikm, size_t ikm_len, uint8_t *prk) {
	if (!prk || (!ikm && ikm_len)) return -1;
	uint8_t zsalt[64];
	if (!salt || salt_len == 0ul) { ios18_memset(zsalt, 0, hlen); salt = zsalt; salt_len = hlen; }
	CCHmac(alg, salt, salt_len, ikm, ikm_len, prk);
	return 0;
}
static int hkdf_alg_expand(uint32_t alg, size_t hlen, const uint8_t *prk,
                           const uint8_t *info, size_t info_len, uint8_t *okm, size_t okm_len) {
	if (!prk || !okm || okm_len > 255ul * hlen) return -1;
	uint8_t t[64]; size_t tlen = 0ul, done = 0ul; uint8_t ctr = 1u;
	while (done < okm_len) {
		CCHmacContext hc;
		CCHmacInit(&hc, alg, prk, hlen);
		if (tlen) CCHmacUpdate(&hc, t, tlen);
		if (info && info_len) CCHmacUpdate(&hc, info, info_len);
		CCHmacUpdate(&hc, &ctr, 1ul);
		CCHmacFinal(&hc, t);
		tlen = hlen;
		size_t take = okm_len - done; if (take > hlen) take = hlen;
		ios18_memcpy(okm + done, t, take);
		done += take; ctr++;
	}
	explicit_bzero(t, sizeof(t));
	return 0;
}
int hkdf_sha384(const uint8_t *salt, size_t salt_len, const uint8_t *ikm, size_t ikm_len,
                const uint8_t *info, size_t info_len, uint8_t *okm, size_t okm_len) {
	uint8_t prk[48];
	if (hkdf_alg_extract(3u, 48ul, salt, salt_len, ikm, ikm_len, prk) != 0) return -1;
	int r = hkdf_alg_expand(3u, 48ul, prk, info, info_len, okm, okm_len);
	explicit_bzero(prk, sizeof(prk));
	return r;
}
int hkdf_sha512(const uint8_t *salt, size_t salt_len, const uint8_t *ikm, size_t ikm_len,
                const uint8_t *info, size_t info_len, uint8_t *okm, size_t okm_len) {
	uint8_t prk[64];
	if (hkdf_alg_extract(4u, 64ul, salt, salt_len, ikm, ikm_len, prk) != 0) return -1;
	int r = hkdf_alg_expand(4u, 64ul, prk, info, info_len, okm, okm_len);
	explicit_bzero(prk, sizeof(prk));
	return r;
}

typedef uint64_t p256_fe[4];
typedef struct { p256_fe x, y, z; } p256_jac;
static const p256_fe P256_P  = { 0xffffffffffffffffull, 0x00000000ffffffffull, 0x0000000000000000ull, 0xffffffff00000001ull };
static const p256_fe P256_N  = { 0xf3b9cac2fc632551ull, 0xbce6faada7179e84ull, 0xffffffffffffffffull, 0xffffffff00000000ull };
static const p256_fe P256_GX = { 0xf4a13945d898c296ull, 0x77037d812deb33a0ull, 0xf8bce6e563a440f2ull, 0x6b17d1f2e12c4247ull };
static const p256_fe P256_GY = { 0xcbb6406837bf51f5ull, 0x2bce33576b315eceull, 0x8ee7eb4a7c0f9e16ull, 0x4fe342e2fe1a7f9bull };
static const p256_fe P256_B  = { 0x3bce3c3e27d2604bull, 0x651d06b0cc53b0f6ull, 0xb3ebbd55769886bcull, 0x5ac635d8aa3a93e7ull };

static inline void p256_copy(p256_fe o, const p256_fe a) { o[0]=a[0]; o[1]=a[1]; o[2]=a[2]; o[3]=a[3]; }
static inline int p256_is_zero(const p256_fe a) { return (a[0]|a[1]|a[2]|a[3]) == 0ull; }
static int p256_cmp(const p256_fe a, const p256_fe b) {
	for (int i = 3; i >= 0; i--) { if (a[i] < b[i]) return -1; if (a[i] > b[i]) return 1; }
	return 0;
}
static void p256_from_be(p256_fe o, const uint8_t b[32]) {
	for (int i = 0; i < 4; i++) {
		const uint8_t *p = b + (3 - i) * 8;
		o[i] = ((uint64_t)p[0]<<56)|((uint64_t)p[1]<<48)|((uint64_t)p[2]<<40)|((uint64_t)p[3]<<32)|
		       ((uint64_t)p[4]<<24)|((uint64_t)p[5]<<16)|((uint64_t)p[6]<<8)|(uint64_t)p[7];
	}
}
static void p256_to_be(uint8_t b[32], const p256_fe a) {
	for (int i = 0; i < 4; i++) {
		uint8_t *p = b + (3 - i) * 8; uint64_t w = a[i];
		for (int j = 0; j < 8; j++) p[j] = (uint8_t)(w >> ((7 - j) * 8));
	}
}
static uint64_t p256_raw_add(p256_fe o, const p256_fe a, const p256_fe b) {
	typedef unsigned __int128 u128;
	u128 s = (u128)a[0] + b[0]; o[0] = (uint64_t)s;
	s = (u128)a[1] + b[1] + (s >> 64); o[1] = (uint64_t)s;
	s = (u128)a[2] + b[2] + (s >> 64); o[2] = (uint64_t)s;
	s = (u128)a[3] + b[3] + (s >> 64); o[3] = (uint64_t)s;
	return (uint64_t)(s >> 64);
}
static uint64_t p256_raw_sub(p256_fe o, const p256_fe a, const p256_fe b) {
	typedef unsigned __int128 u128;
	u128 d = (u128)a[0] - b[0]; o[0] = (uint64_t)d; uint64_t br = (uint64_t)((d >> 127) & 1u);
	d = (u128)a[1] - b[1] - br; o[1] = (uint64_t)d; br = (uint64_t)((d >> 127) & 1u);
	d = (u128)a[2] - b[2] - br; o[2] = (uint64_t)d; br = (uint64_t)((d >> 127) & 1u);
	d = (u128)a[3] - b[3] - br; o[3] = (uint64_t)d; br = (uint64_t)((d >> 127) & 1u);
	return br;
}
static void p256_add_mod(p256_fe o, const p256_fe a, const p256_fe b, const p256_fe m) {
	uint64_t c = p256_raw_add(o, a, b);
	if (c || p256_cmp(o, m) >= 0) (void)p256_raw_sub(o, o, m);
}
static void p256_sub_mod(p256_fe o, const p256_fe a, const p256_fe b, const p256_fe m) {
	if (p256_raw_sub(o, a, b)) (void)p256_raw_add(o, o, m);
}
static void p256_mul4x4(uint64_t t[8], const p256_fe a, const p256_fe b) {
	typedef unsigned __int128 u128;
	uint64_t a0=a[0], a1=a[1], a2=a[2], a3=a[3];
	uint64_t b0=b[0], b1=b[1], b2=b[2], b3=b[3];
	u128 p, c;
	p = (u128)a0*b0; t[0] = (uint64_t)p; c = p >> 64;
	p = (u128)a0*b1 + c; uint64_t r1 = (uint64_t)p; c = p >> 64;
	p = (u128)a0*b2 + c; uint64_t r2 = (uint64_t)p; c = p >> 64;
	p = (u128)a0*b3 + c; uint64_t r3 = (uint64_t)p; uint64_t r4 = (uint64_t)(p >> 64);

	p = (u128)a1*b0 + r1; t[1] = (uint64_t)p; c = p >> 64;
	p = (u128)a1*b1 + r2 + c; r2 = (uint64_t)p; c = p >> 64;
	p = (u128)a1*b2 + r3 + c; r3 = (uint64_t)p; c = p >> 64;
	p = (u128)a1*b3 + r4 + c; r4 = (uint64_t)p; uint64_t r5 = (uint64_t)(p >> 64);

	p = (u128)a2*b0 + r2; t[2] = (uint64_t)p; c = p >> 64;
	p = (u128)a2*b1 + r3 + c; r3 = (uint64_t)p; c = p >> 64;
	p = (u128)a2*b2 + r4 + c; r4 = (uint64_t)p; c = p >> 64;
	p = (u128)a2*b3 + r5 + c; r5 = (uint64_t)p; uint64_t r6 = (uint64_t)(p >> 64);

	p = (u128)a3*b0 + r3; t[3] = (uint64_t)p; c = p >> 64;
	p = (u128)a3*b1 + r4 + c; t[4] = (uint64_t)p; c = p >> 64;
	p = (u128)a3*b2 + r5 + c; t[5] = (uint64_t)p; c = p >> 64;
	p = (u128)a3*b3 + r6 + c; t[6] = (uint64_t)p; t[7] = (uint64_t)(p >> 64);
}
static void p256_sqr4(uint64_t t[8], const p256_fe a) {
	typedef unsigned __int128 u128;
	uint64_t a0=a[0], a1=a[1], a2=a[2], a3=a[3];
	u128 p, c;
	p = (u128)a0*a1; uint64_t r1=(uint64_t)p; c=p>>64;
	p = (u128)a0*a2 + c; uint64_t r2=(uint64_t)p; c=p>>64;
	p = (u128)a0*a3 + c; uint64_t r3=(uint64_t)p; uint64_t r4=(uint64_t)(p>>64);
	p = (u128)a1*a2 + r3; r3=(uint64_t)p; c=p>>64;
	p = (u128)a1*a3 + r4 + c; r4=(uint64_t)p; uint64_t r5=(uint64_t)(p>>64);
	p = (u128)a2*a3 + r5; r5=(uint64_t)p; uint64_t r6=(uint64_t)(p>>64);
	uint64_t r7 = r6 >> 63;
	r6 = (r6 << 1) | (r5 >> 63); r5 = (r5 << 1) | (r4 >> 63); r4 = (r4 << 1) | (r3 >> 63);
	r3 = (r3 << 1) | (r2 >> 63); r2 = (r2 << 1) | (r1 >> 63); r1 = (r1 << 1);
	p = (u128)a0*a0; t[0]=(uint64_t)p; c=p>>64;
	p = (u128)r1 + c; t[1]=(uint64_t)p; c=p>>64;
	p = (u128)a1*a1 + r2 + c; t[2]=(uint64_t)p; c=p>>64;
	p = (u128)r3 + c; t[3]=(uint64_t)p; c=p>>64;
	p = (u128)a2*a2 + r4 + c; t[4]=(uint64_t)p; c=p>>64;
	p = (u128)r5 + c; t[5]=(uint64_t)p; c=p>>64;
	p = (u128)a3*a3 + r6 + c; t[6]=(uint64_t)p; t[7]=r7 + (uint64_t)(p>>64);
}
static void p256_f_reduce(p256_fe o, const uint64_t t[8]) {
	uint32_t c0=(uint32_t)t[0], c1=(uint32_t)(t[0]>>32), c2=(uint32_t)t[1], c3=(uint32_t)(t[1]>>32);
	uint32_t c4=(uint32_t)t[2], c5=(uint32_t)(t[2]>>32), c6=(uint32_t)t[3], c7=(uint32_t)(t[3]>>32);
	uint32_t c8=(uint32_t)t[4], c9=(uint32_t)(t[4]>>32), c10=(uint32_t)t[5], c11=(uint32_t)(t[5]>>32);
	uint32_t c12=(uint32_t)t[6], c13=(uint32_t)(t[6]>>32), c14=(uint32_t)t[7], c15=(uint32_t)(t[7]>>32);
	/* Add 4*p bias? No, fast single signed carry propagation in registers */
	int64_t w0 = (int64_t)c0 + c8 + c9 - c11 - c12 - c13 - c14;
	int64_t w1 = (int64_t)c1 + c9 + c10 - c12 - c13 - c14 - c15 + (w0 >> 32); w0 = (int64_t)(uint32_t)w0;
	int64_t w2 = (int64_t)c2 + c10 + c11 - c13 - c14 - c15 + (w1 >> 32); w1 = (int64_t)(uint32_t)w1;
	int64_t w3 = (int64_t)c3 + 2ll*c11 + 2ll*c12 + c13 - c15 - c8 - c9 + (w2 >> 32); w2 = (int64_t)(uint32_t)w2;
	int64_t w4 = (int64_t)c4 + 2ll*c12 + 2ll*c13 + c14 - c9 - c10 + (w3 >> 32); w3 = (int64_t)(uint32_t)w3;
	int64_t w5 = (int64_t)c5 + 2ll*c13 + 2ll*c14 + c15 - c10 - c11 + (w4 >> 32); w4 = (int64_t)(uint32_t)w4;
	int64_t w6 = (int64_t)c6 + 3ll*c14 + 2ll*c15 + c13 - c8 - c9 + (w5 >> 32); w5 = (int64_t)(uint32_t)w5;
	int64_t w7 = (int64_t)c7 + 3ll*c15 + c8 - c10 - c11 - c12 - c13 + (w6 >> 32); w6 = (int64_t)(uint32_t)w6;
	int64_t car = w7 >> 32; w7 = (int64_t)(uint32_t)w7;
	o[0] = (uint64_t)(uint32_t)w0 | ((uint64_t)(uint32_t)w1 << 32);
	o[1] = (uint64_t)(uint32_t)w2 | ((uint64_t)(uint32_t)w3 << 32);
	o[2] = (uint64_t)(uint32_t)w4 | ((uint64_t)(uint32_t)w5 << 32);
	o[3] = (uint64_t)(uint32_t)w6 | ((uint64_t)(uint32_t)w7 << 32);
	while (car > 0) car -= (int64_t)p256_raw_sub(o, o, P256_P);
	while (car < 0) car += (int64_t)p256_raw_add(o, o, P256_P);
	while (p256_cmp(o, P256_P) >= 0) (void)p256_raw_sub(o, o, P256_P);
}
static void p256_f_mul(p256_fe o, const p256_fe a, const p256_fe b) {
	uint64_t t[8]; p256_mul4x4(t, a, b); p256_f_reduce(o, t);
}
static void p256_f_sqr(p256_fe o, const p256_fe a) {
	uint64_t t[8]; p256_sqr4(t, a); p256_f_reduce(o, t);
}
static void p256_f_sqrn(p256_fe o, const p256_fe a, int n) {
	p256_copy(o, a);
	for (int i = 0; i < n; i++) p256_f_sqr(o, o);
}
static void p256_f_inv(p256_fe o, const p256_fe a) {
	p256_fe t2, t3, t6, t12, t15, t30, t32, r;
	p256_f_sqr(t2, a);  p256_f_mul(t2, t2, a);
	p256_f_sqr(t3, t2); p256_f_mul(t3, t3, a);
	p256_f_sqrn(t6, t3, 3);   p256_f_mul(t6, t6, t3);
	p256_f_sqrn(t12, t6, 6);  p256_f_mul(t12, t12, t6);
	p256_f_sqrn(t15, t12, 3); p256_f_mul(t15, t15, t3);
	p256_f_sqrn(t30, t15, 15); p256_f_mul(t30, t30, t15);
	p256_f_sqrn(t32, t30, 2); p256_f_mul(t32, t32, t2);
	p256_f_sqrn(r, t32, 32);  p256_f_mul(r, r, a);
	p256_f_sqrn(r, r, 128);   p256_f_mul(r, r, t32);
	p256_f_sqrn(r, r, 32);    p256_f_mul(r, r, t32);
	p256_f_sqrn(r, r, 30);    p256_f_mul(r, r, t30);
	p256_f_sqrn(r, r, 2);     p256_f_mul(o, r, a);
}
static const p256_fe P256_NC = { 0x0c46353d039cdaafull, 0x4319055258e8617bull, 0x0000000000000000ull, 0x00000000ffffffffull };
static void p256_n_mod512(p256_fe o, const uint64_t t[8]) {
	typedef unsigned __int128 u128;
	uint64_t a[8];
	for (int i = 0; i < 8; i++) a[i] = t[i];
	while ((a[4] | a[5] | a[6] | a[7]) != 0ull) {
		uint64_t hi[4] = { a[4], a[5], a[6], a[7] };
		a[4] = a[5] = a[6] = a[7] = 0ull;
		for (int i = 0; i < 4; i++) {
			if (!hi[i]) continue;
			uint64_t car = 0ull;
			for (int j = 0; j < 4; j++) {
				u128 p = (u128)hi[i] * P256_NC[j] + a[i + j] + car;
				a[i + j] = (uint64_t)p;
				car = (uint64_t)(p >> 64);
			}
			for (int k = i + 4; car && k < 8; k++) {
				u128 s = (u128)a[k] + car;
				a[k] = (uint64_t)s;
				car = (uint64_t)(s >> 64);
			}
		}
	}
	p256_copy(o, a);
	while (p256_cmp(o, P256_N) >= 0) (void)p256_raw_sub(o, o, P256_N);
}
static void p256_n_mul(p256_fe o, const p256_fe a, const p256_fe b) {
	uint64_t t[8]; p256_mul4x4(t, a, b); p256_n_mod512(o, t);
}
static void p256_n_inv(p256_fe o, const p256_fe a) {
	p256_fe r = { 1ull, 0ull, 0ull, 0ull }, base; p256_copy(base, a);
	p256_fe exp = { P256_N[0] - 2ull, P256_N[1], P256_N[2], P256_N[3] };
	for (int i = 0; i < 256; i++) {
		if ((exp[i >> 6] >> (i & 63)) & 1ull) p256_n_mul(r, r, base);
		if (i < 255) p256_n_mul(base, base, base);
	}
	p256_copy(o, r);
}
static void p256_j_inf(p256_jac *p) { ios18_memset(p, 0, sizeof(*p)); }
static void p256_j_dbl(p256_jac *r, const p256_jac *p) {
	if (p256_is_zero(p->z) || p256_is_zero(p->y)) { p256_j_inf(r); return; }
	p256_fe delta, gamma, beta, alpha, t0, t1, x3, y3, z3;
	p256_f_sqr(delta, p->z);
	p256_f_sqr(gamma, p->y);
	p256_f_mul(beta, p->x, gamma);
	p256_sub_mod(t0, p->x, delta, P256_P);
	p256_add_mod(t1, p->x, delta, P256_P);
	p256_f_mul(alpha, t0, t1);
	p256_add_mod(t0, alpha, alpha, P256_P);
	p256_add_mod(alpha, t0, alpha, P256_P); /* 3*(X-Z^2)*(X+Z^2) for a=-3 */
	p256_f_sqr(x3, alpha);
	p256_add_mod(t0, beta, beta, P256_P);
	p256_add_mod(t0, t0, t0, P256_P); /* 4*beta */
	p256_add_mod(t1, t0, t0, P256_P); /* 8*beta */
	p256_sub_mod(x3, x3, t1, P256_P);
	p256_add_mod(z3, p->y, p->z, P256_P);
	p256_f_sqr(z3, z3);
	p256_sub_mod(z3, z3, gamma, P256_P);
	p256_sub_mod(z3, z3, delta, P256_P);
	p256_sub_mod(t0, t0, x3, P256_P);
	p256_f_mul(y3, alpha, t0);
	p256_f_sqr(t1, gamma);
	p256_add_mod(t1, t1, t1, P256_P);
	p256_add_mod(t1, t1, t1, P256_P);
	p256_add_mod(t1, t1, t1, P256_P); /* 8*gamma^2 */
	p256_sub_mod(y3, y3, t1, P256_P);
	p256_copy(r->x, x3); p256_copy(r->y, y3); p256_copy(r->z, z3);
}
static void p256_j_add(p256_jac *r, const p256_jac *p, const p256_jac *q) {
	if (p256_is_zero(p->z)) { *r = *q; return; }
	if (p256_is_zero(q->z)) { *r = *p; return; }
	p256_fe z1z1, z2z2, u1, u2, s1, s2, h, hh, i, j, rr, v, t0, x3, y3, z3;
	p256_f_sqr(z1z1, p->z); p256_f_sqr(z2z2, q->z);
	p256_f_mul(u1, p->x, z2z2); p256_f_mul(u2, q->x, z1z1);
	p256_f_mul(s1, p->y, q->z); p256_f_mul(s1, s1, z2z2);
	p256_f_mul(s2, q->y, p->z); p256_f_mul(s2, s2, z1z1);
	if (p256_cmp(u1, u2) == 0) {
		if (p256_cmp(s1, s2) == 0) p256_j_dbl(r, p);
		else p256_j_inf(r);
		return;
	}
	p256_sub_mod(h, u2, u1, P256_P);
	p256_add_mod(t0, h, h, P256_P); p256_f_sqr(i, t0);
	p256_f_mul(j, h, i);
	p256_sub_mod(rr, s2, s1, P256_P); p256_add_mod(rr, rr, rr, P256_P);
	p256_f_mul(v, u1, i);
	p256_f_sqr(x3, rr); p256_sub_mod(x3, x3, j, P256_P);
	p256_add_mod(t0, v, v, P256_P); p256_sub_mod(x3, x3, t0, P256_P);
	p256_sub_mod(t0, v, x3, P256_P); p256_f_mul(y3, rr, t0);
	p256_f_mul(t0, s1, j); p256_add_mod(t0, t0, t0, P256_P);
	p256_sub_mod(y3, y3, t0, P256_P);
	p256_add_mod(z3, p->z, q->z, P256_P); p256_f_sqr(z3, z3);
	p256_sub_mod(z3, z3, z1z1, P256_P); p256_sub_mod(z3, z3, z2z2, P256_P);
	p256_f_mul(z3, z3, h);
	(void)hh;
	p256_copy(r->x, x3); p256_copy(r->y, y3); p256_copy(r->z, z3);
}
static void p256_j_to_affine(p256_fe x, p256_fe y, const p256_jac *p) {
	p256_fe zi, zi2, zi3;
	p256_f_inv(zi, p->z); p256_f_sqr(zi2, zi); p256_f_mul(zi3, zi2, zi);
	p256_f_mul(x, p->x, zi2); p256_f_mul(y, p->y, zi3);
}
static int p256_on_curve(const p256_fe x, const p256_fe y) {
	if (p256_cmp(x, P256_P) >= 0 || p256_cmp(y, P256_P) >= 0) return 0;
	p256_fe lhs, rhs, t;
	p256_f_sqr(lhs, y);
	p256_f_sqr(rhs, x); p256_f_mul(rhs, rhs, x);
	p256_add_mod(t, x, x, P256_P); p256_add_mod(t, t, x, P256_P);
	p256_sub_mod(rhs, rhs, t, P256_P);
	p256_add_mod(rhs, rhs, P256_B, P256_P);
	return p256_cmp(lhs, rhs) == 0;
}
static void p256_scalarmult(p256_jac *out, const p256_jac *base, const p256_fe k) {
	p256_jac r; p256_j_inf(&r);
	for (int i = 255; i >= 0; i--) {
		if (!p256_is_zero(r.z)) p256_j_dbl(&r, &r);
		if ((k[i >> 6] >> (i & 63)) & 1ull) p256_j_add(&r, &r, base);
	}
	*out = r;
}
static void p256_double_scalarmult(p256_jac *out, const p256_jac *p1, const p256_fe s1,
                                   const p256_jac *p2, const p256_fe s2) {
	p256_jac p12, r; p256_j_add(&p12, p1, p2); p256_j_inf(&r);
	for (int i = 255; i >= 0; i--) {
		if (!p256_is_zero(r.z)) p256_j_dbl(&r, &r);
		int b1 = (int)((s1[i >> 6] >> (i & 63)) & 1ull);
		int b2 = (int)((s2[i >> 6] >> (i & 63)) & 1ull);
		int idx = b1 | (b2 << 1);
		if (idx == 1) p256_j_add(&r, &r, p1);
		else if (idx == 2) p256_j_add(&r, &r, p2);
		else if (idx == 3) p256_j_add(&r, &r, &p12);
	}
	*out = r;
}
int p256_public_key(uint8_t pub[65], const uint8_t priv[32]) {
	if (!pub || !priv) return -1;
	p256_fe d; p256_from_be(d, priv);
	if (p256_is_zero(d) || p256_cmp(d, P256_N) >= 0) return -1;
	p256_jac g, q;
	p256_copy(g.x, P256_GX); p256_copy(g.y, P256_GY);
	g.z[0] = 1ull; g.z[1] = g.z[2] = g.z[3] = 0ull;
	p256_scalarmult(&q, &g, d);
	if (p256_is_zero(q.z)) return -1;
	p256_fe x, y; p256_j_to_affine(x, y, &q);
	pub[0] = 0x04u; p256_to_be(pub + 1, x); p256_to_be(pub + 33, y);
	explicit_bzero(d, sizeof(d));
	return 0;
}
int p256_ecdh(uint8_t shared[32], const uint8_t priv[32], const uint8_t peer_pub[65]) {
	if (!shared || !priv || !peer_pub || peer_pub[0] != 0x04u) return -1;
	p256_fe d, px, py; p256_from_be(d, priv);
	if (p256_is_zero(d) || p256_cmp(d, P256_N) >= 0) return -1;
	p256_from_be(px, peer_pub + 1); p256_from_be(py, peer_pub + 33);
	if (!p256_on_curve(px, py)) return -1;
	p256_jac peer, s;
	p256_copy(peer.x, px); p256_copy(peer.y, py);
	peer.z[0] = 1ull; peer.z[1] = peer.z[2] = peer.z[3] = 0ull;
	p256_scalarmult(&s, &peer, d);
	explicit_bzero(d, sizeof(d));
	if (p256_is_zero(s.z)) return -1;
	p256_fe sx, sy; p256_j_to_affine(sx, sy, &s);
	p256_to_be(shared, sx);
	return 0;
}
int p256_ecdsa_sign_hash(uint8_t sig[64], const uint8_t hash32[32], const uint8_t priv[32], const uint8_t k32[32]) {
	if (!sig || !hash32 || !priv || !k32) return -1;
	p256_fe d, k, z, r, s, kinv, t;
	p256_from_be(d, priv); p256_from_be(k, k32); p256_from_be(z, hash32);
	if (p256_is_zero(d) || p256_cmp(d, P256_N) >= 0) return -1;
	if (p256_is_zero(k) || p256_cmp(k, P256_N) >= 0) return -1;
	while (p256_cmp(z, P256_N) >= 0) (void)p256_raw_sub(z, z, P256_N);
	p256_jac g, R;
	p256_copy(g.x, P256_GX); p256_copy(g.y, P256_GY);
	g.z[0] = 1ull; g.z[1] = g.z[2] = g.z[3] = 0ull;
	p256_scalarmult(&R, &g, k);
	if (p256_is_zero(R.z)) return -1;
	p256_fe rx, ry; p256_j_to_affine(rx, ry, &R);
	p256_copy(r, rx); while (p256_cmp(r, P256_N) >= 0) (void)p256_raw_sub(r, r, P256_N);
	if (p256_is_zero(r)) return -1;
	p256_n_mul(t, r, d);
	p256_add_mod(t, t, z, P256_N);
	p256_n_inv(kinv, k);
	p256_n_mul(s, kinv, t);
	explicit_bzero(d, sizeof(d)); explicit_bzero(k, sizeof(k)); explicit_bzero(kinv, sizeof(kinv));
	if (p256_is_zero(s)) return -1;
	p256_to_be(sig, r); p256_to_be(sig + 32, s);
	return 0;
}
int p256_ecdsa_sign_sha256(uint8_t sig[64], const uint8_t *msg, size_t mlen, const uint8_t priv[32]) {
	if (!sig || !priv || (!msg && mlen)) return -1;
	uint8_t h[32], h1[32], V[32], K[32], buf[97];
	CC_SHA256(msg, (uint32_t)mlen, h);
	p256_fe z; p256_from_be(z, h);
	while (p256_cmp(z, P256_N) >= 0) (void)p256_raw_sub(z, z, P256_N);
	p256_to_be(h1, z);
	ios18_memset(V, 0x01, 32); ios18_memset(K, 0x00, 32);
	ios18_memcpy(buf, V, 32); buf[32] = 0x00u; ios18_memcpy(buf + 33, priv, 32); ios18_memcpy(buf + 65, h1, 32);
	CCHmac(2u, K, 32ul, buf, 97ul, K);
	CCHmac(2u, K, 32ul, V, 32ul, V);
	ios18_memcpy(buf, V, 32); buf[32] = 0x01u;
	CCHmac(2u, K, 32ul, buf, 97ul, K);
	CCHmac(2u, K, 32ul, V, 32ul, V);
	for (int tries = 0; tries < 16; tries++) {
		CCHmac(2u, K, 32ul, V, 32ul, V);
		p256_fe k; p256_from_be(k, V);
		if (!p256_is_zero(k) && p256_cmp(k, P256_N) < 0) {
			if (p256_ecdsa_sign_hash(sig, h, priv, V) == 0) {
				explicit_bzero(K, 32); explicit_bzero(V, 32); explicit_bzero(buf, sizeof(buf));
				return 0;
			}
		}
		ios18_memcpy(buf, V, 32); buf[32] = 0x00u;
		CCHmac(2u, K, 32ul, buf, 33ul, K);
		CCHmac(2u, K, 32ul, V, 32ul, V);
	}
	return -1;
}
int p256_ecdsa_verify(const uint8_t sig[64], const uint8_t hash32[32], const uint8_t pub[65]) {
	if (!sig || !hash32 || !pub || pub[0] != 0x04u) return -1;
	p256_fe r, s, z, qx, qy, w, u1, u2;
	p256_from_be(r, sig); p256_from_be(s, sig + 32); p256_from_be(z, hash32);
	if (p256_is_zero(r) || p256_cmp(r, P256_N) >= 0) return -1;
	if (p256_is_zero(s) || p256_cmp(s, P256_N) >= 0) return -1;
	p256_from_be(qx, pub + 1); p256_from_be(qy, pub + 33);
	if (!p256_on_curve(qx, qy)) return -1;
	while (p256_cmp(z, P256_N) >= 0) (void)p256_raw_sub(z, z, P256_N);
	p256_n_inv(w, s);
	p256_n_mul(u1, z, w); p256_n_mul(u2, r, w);
	p256_jac g, q, pt;
	p256_copy(g.x, P256_GX); p256_copy(g.y, P256_GY); g.z[0]=1ull; g.z[1]=g.z[2]=g.z[3]=0ull;
	p256_copy(q.x, qx); p256_copy(q.y, qy); q.z[0]=1ull; q.z[1]=q.z[2]=q.z[3]=0ull;
	p256_double_scalarmult(&pt, &g, u1, &q, u2);
	if (p256_is_zero(pt.z)) return -1;
	p256_fe vx, vy; p256_j_to_affine(vx, vy, &pt);
	while (p256_cmp(vx, P256_N) >= 0) (void)p256_raw_sub(vx, vx, P256_N);
	return (p256_cmp(vx, r) == 0) ? 0 : -1;
}

/* POSIX TSD aliases, pthread_attr_*, pread/pwrite/fsync/ftruncate, qsort_r, sched_yield (#538) */
int pthread_key_create(uint32_t *k, void (*d)(void *)) { return ios18_pthread_key_create(k, d); }
int pthread_key_delete(uint32_t k) { return ios18_pthread_key_delete(k); }
int pthread_setspecific(uint32_t k, const void *v) { return ios18_pthread_setspecific(k, v); }
void *pthread_getspecific(uint32_t k) { return ios18_pthread_getspecific(k); }
typedef struct { size_t stacksize; int detachstate; } ios18_pthread_attr_t;
int pthread_attr_init(ios18_pthread_attr_t *a) { if (!a) return 22; a->stacksize = 131072ul; a->detachstate = 0; return 0; }
int pthread_attr_destroy(ios18_pthread_attr_t *a) { (void)a; return 0; }
int pthread_attr_setstacksize(ios18_pthread_attr_t *a, size_t sz) { if (!a || sz < 16384ul) return 22; a->stacksize = sz; return 0; }
int pthread_attr_getstacksize(const ios18_pthread_attr_t *a, size_t *sz) { if (!a || !sz) return 22; *sz = a->stacksize; return 0; }
int pthread_attr_setdetachstate(ios18_pthread_attr_t *a, int ds) { if (!a || (ds != 0 && ds != 1)) return 22; a->detachstate = ds; return 0; }
int pthread_attr_getdetachstate(const ios18_pthread_attr_t *a, int *ds) { if (!a || !ds) return 22; *ds = a->detachstate; return 0; }
long pread(int fd, void *buf, size_t n, int64_t off) { return sys_pread(fd, buf, n, off); }
long pwrite(int fd, const void *buf, size_t n, int64_t off) { return sys_pwrite(fd, buf, n, off); }
int fsync(int fd) { int e = 0; return (int)sc6(95, fd, 0, 0, 0, 0, 0, &e); }
int ftruncate(int fd, int64_t len) { return sys_ftruncate(fd, len); }
int sched_yield(void) { return ios18_sched_yield(); }
void qsort_r(void *base, size_t nmemb, size_t size, void *thunk,
             int (*cmp)(void *, const void *, const void *)) {
	if (!base || nmemb < 2ul || size == 0ul || !cmp) return;
	uint8_t *b = (uint8_t *)base;
	for (size_t i = 1ul; i < nmemb; i++) {
		size_t j = i;
		while (j > 0ul && cmp(thunk, b + (j - 1ul) * size, b + j * size) > 0) {
			uint8_t *pa = b + (j - 1ul) * size, *pb = b + j * size;
			for (size_t k = 0ul; k < size; k++) { uint8_t t = pa[k]; pa[k] = pb[k]; pb[k] = t; }
			j--;
		}
	}
}

/* ==== #539: sys_icache_invalidate, getsectiondata, ARM64 Inline Trampoline Hook Engine ==== */
#define A64_HC_ICACHE_INVAL 0x18000eu
void sys_icache_invalidate(void *start, size_t len) {
	int e = 0; (void)sc6(A64_HC_ICACHE_INVAL, (long)start, (long)len, 0, 0, 0, 0, &e);
}
const uint8_t *getsectiondata(const void *mhp, const char *segname, const char *sectname, unsigned long *size) {
	if (size) *size = 0ul;
	if (!mhp || !segname || !sectname) return (const uint8_t *)0;
	const uint8_t *hdr = (const uint8_t *)mhp;
	uint32_t magic = *(const uint32_t *)(hdr + 0);
	if (magic != 0xfeedfacfu) return (const uint8_t *)0;
	uint32_t ncmds = *(const uint32_t *)(hdr + 16);
	uint32_t off = 32u;
	uint64_t text_vmaddr = 0ull;
	int have_slide = 0;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off);
		uint32_t cmdsize = *(const uint32_t *)(hdr + off + 4);
		if (cmdsize < 8u) break;
		if (cmd == 0x19u /* LC_SEGMENT_64 */ && cmdsize >= 72u) {
			const char *sn = (const char *)(hdr + off + 8);
			uint64_t vmaddr = *(const uint64_t *)(hdr + off + 24);
			uint64_t fileoff = *(const uint64_t *)(hdr + off + 40);
			uint32_t nsects = *(const uint32_t *)(hdr + off + 64);
			if (!have_slide && fileoff == 0ull && ios18_strncmp(sn, "__TEXT", 6ul) == 0) {
				text_vmaddr = vmaddr; have_slide = 1;
			}
			uint64_t slide = have_slide ? ((uint64_t)(unsigned long)hdr - text_vmaddr) : 0ull;
			if (ios18_strncmp(sn, segname, 16ul) == 0) {
				for (uint32_t si = 0u; si < nsects && 72u + (si + 1u) * 80u <= cmdsize; si++) {
					const uint8_t *sc = hdr + off + 72u + si * 80u;
					if (ios18_strncmp((const char *)sc, sectname, 16ul) == 0) {
						uint64_t saddr = *(const uint64_t *)(sc + 32);
						uint64_t ssz = *(const uint64_t *)(sc + 40);
						if (size) *size = (unsigned long)ssz;
						return (const uint8_t *)(unsigned long)(saddr + slide);
					}
				}
			}
		}
		off += cmdsize;
	}
	return (const uint8_t *)0;
}

struct ios18_hook_slot {
	uint8_t  used;
	uint8_t  depth;
	void    *target;
	uint8_t  orig[16];
	void    *tramp;
	void    *chain[4]; /* [0]=det1, [1]=det2, ... LIFO unhook (#541) */
};
static struct ios18_hook_slot g_hooks[16];
static os_unfair_lock g_hook_lk = { 0u };
static inline int64_t hk_sext(uint64_t v, uint32_t bits) {
	uint64_t s = 1ull << (bits - 1u);
	return (int64_t)((v ^ s) - s);
}
static inline void hk_emit_ldr_lit64(uint32_t *code, uint32_t *ci, uint64_t *pool, uint32_t *pi, uint32_t rt, uint64_t val) {
	uint32_t pslot = (*pi)++;
	pool[pslot] = val;
	int64_t byte_off = (int64_t)(0x100u + pslot * 8u) - (int64_t)(*ci * 4u);
	code[(*ci)++] = 0x58000000u | (((uint32_t)(byte_off >> 2) & 0x7ffffu) << 5) | (rt & 31u);
}
int ios18_is_hooked(void *target) {
	if (!target) return 0;
	os_unfair_lock_lock(&g_hook_lk);
	int hit = 0;
	for (int i = 0; i < 16; i++) if (g_hooks[i].used && g_hooks[i].target == target) { hit = 1; break; }
	os_unfair_lock_unlock(&g_hook_lk);
	return hit;
}
int ios18_hook_count(void) {
	os_unfair_lock_lock(&g_hook_lk);
	int cnt = 0;
	for (int i = 0; i < 16; i++) if (g_hooks[i].used) cnt++;
	os_unfair_lock_unlock(&g_hook_lk);
	return cnt;
}
int ios18_hook_function(void *target, void *replacement, void **out_orig) {
	if (!target || !replacement) return -1;
	os_unfair_lock_lock(&g_hook_lk);
	int slot = -1;
	for (int i = 0; i < 16; i++) {
		if (g_hooks[i].used && g_hooks[i].target == target) {
			/* Chained re-hook on already-hooked target: swap 8-byte literal target atomically (#541) */
			if (g_hooks[i].depth >= 4u) { os_unfair_lock_unlock(&g_hook_lk); return -2; }
			uint64_t tva = (uint64_t)(unsigned long)target;
			void *tpage = (void *)(unsigned long)(tva & ~0xfffull);
			if (mprotect(tpage, 4096ul, 7 /* RWX */) != 0) { os_unfair_lock_unlock(&g_hook_lk); return -5; }
			void *prev = g_hooks[i].chain[g_hooks[i].depth - 1u];
			uint64_t rval = (uint64_t)(unsigned long)replacement;
			ios18_memcpy((uint8_t *)target + 8, &rval, 8ul);
			(void)mprotect(tpage, 4096ul, 5 /* RX */);
			sys_icache_invalidate(target, 16ul);
			g_hooks[i].chain[g_hooks[i].depth++] = replacement;
			if (out_orig) *out_orig = prev;
			os_unfair_lock_unlock(&g_hook_lk);
			return 0;
		}
		if (!g_hooks[i].used && slot < 0) slot = i;
	}
	if (slot < 0) { os_unfair_lock_unlock(&g_hook_lk); return -3; }
	void *tramp = mmap((void *)0, 4096ul, 3 /* RW */, 0x1002 /* ANON|PRIV */, -1, 0);
	if (tramp == (void *)-1 || !tramp) { os_unfair_lock_unlock(&g_hook_lk); return -4; }
	uint32_t *code = (uint32_t *)tramp;
	uint64_t *pool = (uint64_t *)((uint8_t *)tramp + 0x100);
	uint32_t ci = 0u, pi = 0u;
	uint64_t tva = (uint64_t)(unsigned long)target;
	ios18_memcpy(g_hooks[slot].orig, target, 16ul);
	/* Relocate first 4 ARM64 instructions (ADRP/ADR/LDR-lit32+64/B/BL/B.cond/CBZ/CBNZ/TBZ/TBNZ) */
	for (uint32_t i = 0u; i < 4u; i++) {
		uint32_t insn = *(const uint32_t *)((const uint8_t *)target + i * 4u);
		uint64_t pc = tva + (uint64_t)i * 4ull;
		if ((insn & 0x9f000000u) == 0x90000000u) { /* ADRP Xd, #imm */
			uint32_t rd = insn & 31u;
			int64_t imm = hk_sext((((uint64_t)(insn >> 5) & 0x7ffffull) << 2) | ((insn >> 29) & 3ull), 21u);
			hk_emit_ldr_lit64(code, &ci, pool, &pi, rd, (pc & ~0xfffull) + (uint64_t)(imm << 12));
		} else if ((insn & 0x9f000000u) == 0x10000000u) { /* ADR Xd, #imm */
			uint32_t rd = insn & 31u;
			int64_t imm = hk_sext((((uint64_t)(insn >> 5) & 0x7ffffull) << 2) | ((insn >> 29) & 3ull), 21u);
			hk_emit_ldr_lit64(code, &ci, pool, &pi, rd, (uint64_t)((int64_t)pc + imm));
		} else if ((insn & 0xff000000u) == 0x58000000u) { /* LDR Xt, literal */
			uint32_t rt = insn & 31u;
			int64_t off = hk_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
			code[ci++] = 0xf9400200u | rt; /* ldr Xt, [x16] */
		} else if ((insn & 0xff000000u) == 0x18000000u) { /* LDR Wt, literal */
			uint32_t rt = insn & 31u;
			int64_t off = hk_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
			code[ci++] = 0xb9400200u | rt; /* ldr Wt, [x16] */
		} else if ((insn & 0xff000000u) == 0x98000000u) { /* LDRSW Xt, literal */
			uint32_t rt = insn & 31u;
			int64_t off = hk_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
			code[ci++] = 0xb9800200u | rt; /* ldrsw Xt, [x16] */
		} else if ((insn & 0x7c000000u) == 0x14000000u) { /* B / BL #imm26 */
			int64_t off = hk_sext(insn & 0x03ffffffu, 26u) << 2;
			hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
			code[ci++] = (insn >> 31) ? 0xd63f0200u : 0xd61f0200u; /* blr/br x16 */
		} else if ((insn & 0xff000010u) == 0x54000000u) { /* B.cond #imm19 */
			uint32_t cond = insn & 0x0fu;
			int64_t off = hk_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			if (cond == 14u) {
				hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
				code[ci++] = 0xd61f0200u;
			} else if (cond != 15u) {
				code[ci++] = 0x54000000u | (3u << 5) | (cond ^ 1u); /* b.!cond +12 */
				hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
				code[ci++] = 0xd61f0200u;
			}
		} else if ((insn & 0x7e000000u) == 0x34000000u) { /* CBZ / CBNZ Wt/Xt, #imm19 */
			int64_t off = hk_sext((insn >> 5) & 0x7ffffu, 19u) << 2;
			uint32_t inv = (insn & 0xff00001fu) ^ (1u << 24);
			code[ci++] = inv | (3u << 5); /* cb!z +12 */
			hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
			code[ci++] = 0xd61f0200u;
		} else if ((insn & 0x7e000000u) == 0x36000000u) { /* TBZ / TBNZ Rt, #bit, #imm14 */
			int64_t off = hk_sext((insn >> 5) & 0x3fffu, 14u) << 2;
			uint32_t inv = (insn & 0xfff8001fu) ^ (1u << 24);
			code[ci++] = inv | (3u << 5); /* tb!z +12 */
			hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, (uint64_t)((int64_t)pc + off));
			code[ci++] = 0xd61f0200u;
		} else {
			code[ci++] = insn;
		}
	}
	/* Append jump-back trampoline to target + 16 */
	hk_emit_ldr_lit64(code, &ci, pool, &pi, 16u, tva + 16ull);
	code[ci++] = 0xd61f0200u; /* br x16 */
	(void)mprotect(tramp, 4096ul, 5 /* RX */);
	sys_icache_invalidate(tramp, 4096ul);

	/* Patch target under temporary RWX (7) so concurrent threads never hit non-exec fault */
	void *tpage = (void *)(unsigned long)(tva & ~0xfffull);
	if (mprotect(tpage, 4096ul, 7 /* RWX */) != 0) {
		(void)munmap(tramp, 4096ul); os_unfair_lock_unlock(&g_hook_lk); return -5;
	}
	uint32_t *tp = (uint32_t *)target;
	tp[0] = 0x58000050u; /* ldr x16, #8 */
	tp[1] = 0xd61f0200u; /* br  x16 */
	*(uint64_t *)(tp + 2) = (uint64_t)(unsigned long)replacement;
	(void)mprotect(tpage, 4096ul, 5 /* RX */);
	sys_icache_invalidate(target, 16ul);

	g_hooks[slot].used = 1u;
	g_hooks[slot].depth = 1u;
	g_hooks[slot].target = target;
	g_hooks[slot].tramp = tramp;
	g_hooks[slot].chain[0] = replacement;
	if (out_orig) *out_orig = tramp;
	os_unfair_lock_unlock(&g_hook_lk);
	return 0;
}
int ios18_unhook_function(void *target) {
	if (!target) return -1;
	os_unfair_lock_lock(&g_hook_lk);
	for (int i = 0; i < 16; i++) {
		if (g_hooks[i].used && g_hooks[i].target == target) {
			uint64_t tva = (uint64_t)(unsigned long)target;
			void *tpage = (void *)(unsigned long)(tva & ~0xfffull);
			if (mprotect(tpage, 4096ul, 7 /* RWX */) != 0) { os_unfair_lock_unlock(&g_hook_lk); return -2; }
			if (g_hooks[i].depth > 1u) {
				g_hooks[i].depth--;
				uint64_t prev = (uint64_t)(unsigned long)g_hooks[i].chain[g_hooks[i].depth - 1u];
				ios18_memcpy((uint8_t *)target + 8, &prev, 8ul);
				(void)mprotect(tpage, 4096ul, 5 /* RX */);
				sys_icache_invalidate(target, 16ul);
				os_unfair_lock_unlock(&g_hook_lk);
				return 0;
			}
			ios18_memcpy(target, g_hooks[i].orig, 16ul);
			(void)mprotect(tpage, 4096ul, 5 /* RX */);
			sys_icache_invalidate(target, 16ul);
			(void)munmap(g_hooks[i].tramp, 4096ul);
			g_hooks[i].used = 0u; g_hooks[i].depth = 0u; g_hooks[i].target = (void *)0; g_hooks[i].tramp = (void *)0;
			os_unfair_lock_unlock(&g_hook_lk);
			return 0;
		}
	}
	os_unfair_lock_unlock(&g_hook_lk);
	return -3;
}
int ios18_hook_depth(void *target) {
	if (!target) return 0;
	os_unfair_lock_lock(&g_hook_lk);
	int d = 0;
	for (int i = 0; i < 16; i++) if (g_hooks[i].used && g_hooks[i].target == target) { d = (int)g_hooks[i].depth; break; }
	os_unfair_lock_unlock(&g_hook_lk);
	return d;
}

/* ==== #540: getsegmentdata, Mach-O build/UUID inspector & fishhook-style rebind_symbols() ==== */
const uint8_t *getsegmentdata(const void *mhp, const char *segname, unsigned long *size) {
	if (size) *size = 0ul;
	if (!mhp || !segname) return (const uint8_t *)0;
	const uint8_t *hdr = (const uint8_t *)mhp;
	if (*(const uint32_t *)hdr != 0xfeedfacfu) return (const uint8_t *)0;
	uint32_t ncmds = *(const uint32_t *)(hdr + 16), off = 32u;
	uint64_t text_vm = 0ull; int have_slide = 0;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off), csz = *(const uint32_t *)(hdr + off + 4);
		if (csz < 8u) break;
		if (cmd == 0x19u && csz >= 72u) {
			const char *sn = (const char *)(hdr + off + 8);
			uint64_t vmaddr = *(const uint64_t *)(hdr + off + 24);
			uint64_t vmsize = *(const uint64_t *)(hdr + off + 32);
			uint64_t fileoff = *(const uint64_t *)(hdr + off + 40);
			if (!have_slide && fileoff == 0ull && ios18_strncmp(sn, "__TEXT", 6ul) == 0) {
				text_vm = vmaddr; have_slide = 1;
			}
			if (ios18_strncmp(sn, segname, 16ul) == 0) {
				if (size) *size = (unsigned long)vmsize;
				uint64_t slide = have_slide ? ((uint64_t)(unsigned long)hdr - text_vm) : 0ull;
				return (const uint8_t *)(unsigned long)(vmaddr + slide);
			}
		}
		off += csz;
	}
	return (const uint8_t *)0;
}
int ios18_macho_get_build_version(const void *mhp, uint32_t *plat, uint32_t *minos, uint32_t *sdk) {
	if (!mhp) return -1;
	const uint8_t *hdr = (const uint8_t *)mhp;
	if (*(const uint32_t *)hdr != 0xfeedfacfu) return -1;
	uint32_t ncmds = *(const uint32_t *)(hdr + 16), off = 32u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off), csz = *(const uint32_t *)(hdr + off + 4);
		if (csz < 8u) break;
		if (cmd == 0x32u /* LC_BUILD_VERSION */ && csz >= 24u) {
			if (plat) *plat = *(const uint32_t *)(hdr + off + 8);
			if (minos) *minos = *(const uint32_t *)(hdr + off + 12);
			if (sdk) *sdk = *(const uint32_t *)(hdr + off + 16);
			return 0;
		}
		if (cmd == 0x25u /* LC_VERSION_MIN_IPHONEOS */ && csz >= 16u) {
			if (plat) *plat = 2u;
			if (minos) *minos = *(const uint32_t *)(hdr + off + 8);
			if (sdk) *sdk = *(const uint32_t *)(hdr + off + 12);
			return 0;
		}
		off += csz;
	}
	return -2;
}
int ios18_macho_get_uuid(const void *mhp, uint8_t uuid[16]) {
	if (!mhp || !uuid) return -1;
	const uint8_t *hdr = (const uint8_t *)mhp;
	if (*(const uint32_t *)hdr != 0xfeedfacfu) return -1;
	uint32_t ncmds = *(const uint32_t *)(hdr + 16), off = 32u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off), csz = *(const uint32_t *)(hdr + off + 4);
		if (csz < 8u) break;
		if (cmd == 0x1bu /* LC_UUID */ && csz >= 24u) {
			ios18_memcpy(uuid, hdr + off + 8, 16ul);
			return 0;
		}
		off += csz;
	}
	return -2;
}

struct ios18_rebinding {
	const char *name;
	void       *replacement;
	void      **replaced;
};
struct fh_nlist64 { uint32_t n_strx; uint8_t n_type, n_sect; uint16_t n_desc; uint64_t n_value; };
static struct ios18_rebinding g_fh_list[32];
static uint32_t g_fh_cnt = 0u;
static int g_fh_cb_registered = 0;
static os_unfair_lock g_fh_lk = { 0u };

static void fh_rebind_sect(
	const uint8_t *sect_addr, uint64_t sect_sz, uint32_t reserved1, uint32_t seg_is_text,
	const struct fh_nlist64 *symtab, uint32_t nsyms,
	const char *strtab, uint32_t strsz,
	const uint32_t *ind_syms, uint32_t n_ind_syms,
	struct ios18_rebinding *rbs, size_t nrb)
{
	if (!sect_addr || sect_sz < 8ull || seg_is_text) return;
	uint32_t nptrs = (uint32_t)(sect_sz / 8ull);
	if (reserved1 >= n_ind_syms) return;
	uint32_t max_i = n_ind_syms - reserved1;
	if (nptrs > max_i) nptrs = max_i;
	void **slots = (void **)(unsigned long)sect_addr;
	for (uint32_t i = 0u; i < nptrs; i++) {
		uint32_t sidx = ind_syms[reserved1 + i];
		if (sidx == 0x80000000u /* INDIRECT_SYMBOL_LOCAL */ ||
		    sidx == 0x40000000u /* INDIRECT_SYMBOL_ABS */ ||
		    sidx >= nsyms) continue;
		uint32_t sx = symtab[sidx].n_strx;
		if (sx >= strsz) continue;
		const char *nm = strtab + sx;
		const char *bare = (nm[0] == '_') ? (nm + 1) : nm;
		for (size_t j = 0ul; j < nrb; j++) {
			if (!rbs[j].name || !rbs[j].replacement) continue;
			if (ios18_strcmp(bare, rbs[j].name) == 0 || ios18_strcmp(nm, rbs[j].name) == 0) {
				if (rbs[j].replaced && *rbs[j].replaced == (void *)0 && slots[i] != rbs[j].replacement)
					*rbs[j].replaced = slots[i];
				void *pg = (void *)((unsigned long)&slots[i] & ~0xffful);
				(void)mprotect(pg, 4096ul, 3 /* RW */);
				slots[i] = rbs[j].replacement;
				break;
			}
		}
	}
}
int rebind_symbols_image(void *header, long slide, struct ios18_rebinding rebindings[], size_t rebindings_nel) {
	if (!header || !rebindings || rebindings_nel == 0ul) return -1;
	const uint8_t *hdr = (const uint8_t *)header;
	if (*(const uint32_t *)hdr != 0xfeedfacfu) return -1;
	uint32_t ncmds = *(const uint32_t *)(hdr + 16), off = 32u;
	uint64_t le_vm = 0ull, le_foff = 0ull; int have_le = 0;
	uint32_t symoff = 0u, nsyms = 0u, stroff = 0u, strsz = 0u;
	uint32_t indoff = 0u, nind = 0u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off), csz = *(const uint32_t *)(hdr + off + 4);
		if (csz < 8u) break;
		if (cmd == 0x19u && csz >= 72u && ios18_strncmp((const char *)(hdr + off + 8), "__LINKEDIT", 10ul) == 0) {
			le_vm = *(const uint64_t *)(hdr + off + 24);
			le_foff = *(const uint64_t *)(hdr + off + 40);
			have_le = 1;
		} else if (cmd == 0x02u /* LC_SYMTAB */ && csz >= 24u) {
			symoff = *(const uint32_t *)(hdr + off + 8);
			nsyms = *(const uint32_t *)(hdr + off + 12);
			stroff = *(const uint32_t *)(hdr + off + 16);
			strsz = *(const uint32_t *)(hdr + off + 20);
		} else if (cmd == 0x0bu /* LC_DYSYMTAB */ && csz >= 80u) {
			indoff = *(const uint32_t *)(hdr + off + 56);
			nind = *(const uint32_t *)(hdr + off + 60);
		}
		off += csz;
	}
	if (!have_le || nsyms == 0u || nind == 0u || strsz == 0u) return 0;
	uint64_t le_base = (uint64_t)slide + le_vm - le_foff;
	const struct fh_nlist64 *symtab = (const struct fh_nlist64 *)(unsigned long)(le_base + symoff);
	const char *strtab = (const char *)(unsigned long)(le_base + stroff);
	const uint32_t *ind_syms = (const uint32_t *)(unsigned long)(le_base + indoff);

	off = 32u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off), csz = *(const uint32_t *)(hdr + off + 4);
		if (csz < 8u) break;
		if (cmd == 0x19u && csz >= 72u) {
			const char *sn = (const char *)(hdr + off + 8);
			uint32_t is_txt = (ios18_strncmp(sn, "__TEXT", 6ul) == 0) ? 1u : 0u;
			uint32_t nsects = *(const uint32_t *)(hdr + off + 64);
			for (uint32_t si = 0u; si < nsects && 72u + (si + 1u) * 80u <= csz; si++) {
				const uint8_t *sc = hdr + off + 72u + si * 80u;
				uint32_t stype = *(const uint32_t *)(sc + 64) & 0xffu;
				if (stype == 0x06u /* S_NON_LAZY_SYMBOL_POINTERS */ ||
				    stype == 0x07u /* S_LAZY_SYMBOL_POINTERS */ ||
				    ios18_strncmp((const char *)sc, "__got", 5ul) == 0 ||
				    ios18_strncmp((const char *)sc, "__auth_got", 10ul) == 0) {
					uint64_t saddr = *(const uint64_t *)(sc + 32) + (uint64_t)slide;
					uint64_t ssz = *(const uint64_t *)(sc + 40);
					uint32_t res1 = *(const uint32_t *)(sc + 68);
					fh_rebind_sect((const uint8_t *)(unsigned long)saddr, ssz, res1, is_txt,
					               symtab, nsyms, strtab, strsz, ind_syms, nind,
					               rebindings, rebindings_nel);
				}
			}
		}
		off += csz;
	}
	return 0;
}
static void fh_on_add_image(const void *mh, long slide) {
	if (!mh) return;
	struct ios18_rebinding snap[32]; uint32_t n = 0u;
	os_unfair_lock_lock(&g_fh_lk);
	n = g_fh_cnt;
	for (uint32_t i = 0u; i < n; i++) snap[i] = g_fh_list[i];
	os_unfair_lock_unlock(&g_fh_lk);
	if (n > 0u) (void)rebind_symbols_image((void *)mh, slide, snap, (size_t)n);
}
int rebind_symbols(struct ios18_rebinding rebindings[], size_t rebindings_nel) {
	if (!rebindings || rebindings_nel == 0ul) return -1;
	int need_reg = 0;
	os_unfair_lock_lock(&g_fh_lk);
	for (size_t i = 0ul; i < rebindings_nel && g_fh_cnt < 32u; i++) {
		g_fh_list[g_fh_cnt++] = rebindings[i];
	}
	if (!g_fh_cb_registered) { g_fh_cb_registered = 1; need_reg = 1; }
	os_unfair_lock_unlock(&g_fh_lk);
	if (need_reg) {
		_dyld_register_func_for_add_image(fh_on_add_image);
	} else {
		uint32_t nimg = ios18_dyld_image_count();
		for (uint32_t i = 0u; i < nimg; i++) {
			const void *mh = ios18_dyld_get_image_header(i);
			if (mh) (void)rebind_symbols_image((void *)mh, _dyld_get_image_vmaddr_slide(i), rebindings, rebindings_nel);
		}
	}
	/* Sync back captured orig pointers from g_fh_list into caller's array */
	os_unfair_lock_lock(&g_fh_lk);
	for (size_t i = 0ul; i < rebindings_nel; i++) {
		if (!rebindings[i].replaced) continue;
		for (uint32_t k = 0u; k < g_fh_cnt; k++) {
			if (g_fh_list[k].replaced == rebindings[i].replaced && *g_fh_list[k].replaced) break;
		}
	}
	os_unfair_lock_unlock(&g_fh_lk);
	return 0;
}

/* ==== #541: CydiaSubstrate / ElleKit compatibility ABI (MSHookFunction, MSGetImageByName, MSFindSymbol) ==== */
void MSHookFunction(void *symbol, void *replace, void **result) {
	if (ios18_hook_function(symbol, replace, result) != 0 && result) *result = (void *)0;
}
const void *MSGetImageByName(const char *file) {
	if (!file || !file[0]) return (const void *)0;
	const char *fb = file;
	for (size_t k = 0ul; file[k]; k++) if (file[k] == '/') fb = file + k + 1ul;
	uint32_t n = ios18_dyld_image_count();
	for (uint32_t i = 0u; i < n; i++) {
		const char *nm = _dyld_get_image_name(i);
		if (!nm) continue;
		const char *nb = nm;
		for (size_t k = 0ul; nm[k]; k++) if (nm[k] == '/') nb = nm + k + 1ul;
		if (ios18_strcmp(nm, file) == 0 || ios18_strcmp(nb, fb) == 0)
			return ios18_dyld_get_image_header(i);
	}
	return (const void *)0;
}
void *MSFindSymbol(const void *image, const char *name) {
	if (!name || !name[0]) return (void *)0;
	if (!image) return ios18_dlsym((void *)-2 /* RTLD_DEFAULT */, name);
	const uint8_t *hdr = (const uint8_t *)image;
	if (*(const uint32_t *)hdr != 0xfeedfacfu) return (void *)0;
	uint32_t ncmds = *(const uint32_t *)(hdr + 16), off = 32u;
	uint64_t text_vm = 0ull, le_vm = 0ull, le_foff = 0ull; int have_tx = 0, have_le = 0;
	uint32_t symoff = 0u, nsyms = 0u, stroff = 0u, strsz = 0u;
	for (uint32_t c = 0u; c < ncmds; c++) {
		uint32_t cmd = *(const uint32_t *)(hdr + off), csz = *(const uint32_t *)(hdr + off + 4);
		if (csz < 8u) break;
		if (cmd == 0x19u && csz >= 72u) {
			const char *sn = (const char *)(hdr + off + 8);
			uint64_t vmaddr = *(const uint64_t *)(hdr + off + 24);
			uint64_t fileoff = *(const uint64_t *)(hdr + off + 40);
			if (!have_tx && fileoff == 0ull && ios18_strncmp(sn, "__TEXT", 6ul) == 0) { text_vm = vmaddr; have_tx = 1; }
			if (ios18_strncmp(sn, "__LINKEDIT", 10ul) == 0) { le_vm = vmaddr; le_foff = fileoff; have_le = 1; }
		} else if (cmd == 0x02u /* LC_SYMTAB */ && csz >= 24u) {
			symoff = *(const uint32_t *)(hdr + off + 8);
			nsyms = *(const uint32_t *)(hdr + off + 12);
			stroff = *(const uint32_t *)(hdr + off + 16);
			strsz = *(const uint32_t *)(hdr + off + 20);
		}
		off += csz;
	}
	if (!have_le || nsyms == 0u || strsz == 0u) return (void *)0;
	uint64_t slide = have_tx ? ((uint64_t)(unsigned long)hdr - text_vm) : 0ull;
	uint64_t le_base = slide + le_vm - le_foff;
	const struct fh_nlist64 *symtab = (const struct fh_nlist64 *)(unsigned long)(le_base + symoff);
	const char *strtab = (const char *)(unsigned long)(le_base + stroff);
	const char *bare = (name[0] == '_') ? (name + 1) : name;
	for (uint32_t i = 0u; i < nsyms && i < 16384u; i++) {
		uint8_t ntype = symtab[i].n_type;
		if ((ntype & 0xe0u) != 0u || (ntype & 0x0eu) != 0x0eu) continue;
		uint32_t sx = symtab[i].n_strx;
		if (sx >= strsz) continue;
		const char *nm = strtab + sx;
		const char *nb = (nm[0] == '_') ? (nm + 1) : nm;
		if (ios18_strcmp(nm, name) == 0 || ios18_strcmp(nb, bare) == 0)
			return (void *)(unsigned long)(slide + symtab[i].n_value);
	}
	return (void *)0;
}
/* Standard unprefixed C heap exports for real iOS 18.0 binaries (#541) */
void *malloc(size_t n) { return ios18_malloc(n); }
void *calloc(size_t nmemb, size_t sz) { return ios18_calloc(nmemb, sz); }
void *realloc(void *p, size_t n) { return ios18_realloc(p, n); }
void  free(void *p) { ios18_free(p); }

/* ==== #542: All 20+1 missing standard unprefixed POSIX pthread_* exports ==== */
int pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg) { return ios18_pthread_create(t, a, fn, arg); }
int pthread_detach(uint64_t t) { return ios18_pthread_detach(t); }
int pthread_join(uint64_t t, void **r) { return ios18_pthread_join(t, r); }
uint64_t pthread_self(void) { return ios18_pthread_self(); }
int pthread_mutex_init(ios18_mutex_t *m, const void *a) { return ios18_pthread_mutex_init(m, a); }
int pthread_mutex_destroy(ios18_mutex_t *m) { return ios18_pthread_mutex_destroy(m); }
int pthread_mutex_lock(ios18_mutex_t *m) { return ios18_pthread_mutex_lock(m); }
int pthread_mutex_trylock(ios18_mutex_t *m) { return ios18_pthread_mutex_trylock(m); }
int pthread_mutex_unlock(ios18_mutex_t *m) { return ios18_pthread_mutex_unlock(m); }
int pthread_cond_init(ios18_cond_t *c, const void *a) { return ios18_pthread_cond_init(c, a); }
int pthread_cond_destroy(ios18_cond_t *c) { (void)c; return 0; }
int pthread_cond_wait(ios18_cond_t *c, ios18_mutex_t *m) { return ios18_pthread_cond_wait(c, m); }
int pthread_cond_timedwait(ios18_cond_t *c, ios18_mutex_t *m, const int64_t absts[2]) { return ios18_pthread_cond_timedwait(c, m, absts); }
int pthread_cond_signal(ios18_cond_t *c) { return ios18_pthread_cond_signal(c); }
int pthread_cond_broadcast(ios18_cond_t *c) { return ios18_pthread_cond_broadcast(c); }
int pthread_rwlock_init(ios18_rwlock_t *rw, const void *a) { return ios18_pthread_rwlock_init(rw, a); }
int pthread_rwlock_destroy(ios18_rwlock_t *rw) { return ios18_pthread_rwlock_destroy(rw); }
int pthread_rwlock_rdlock(ios18_rwlock_t *rw) { return ios18_pthread_rwlock_rdlock(rw); }
int pthread_rwlock_wrlock(ios18_rwlock_t *rw) { return ios18_pthread_rwlock_wrlock(rw); }
int pthread_rwlock_unlock(ios18_rwlock_t *rw) { return ios18_pthread_rwlock_unlock(rw); }

/* ==== #542: IDA-style wildcard AOB byte-pattern scanner for stripped iOS 18.0 Mach-O binaries ==== */
static int aob_hex_nib(char c) {
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
	return -1;
}
const uint8_t *ios18_scan_pattern(
	const uint8_t *buf, size_t buf_len,
	const uint8_t *pat, const char *mask, size_t pat_len)
{
	if (!buf || !pat || pat_len == 0ul || pat_len > buf_len) return (const uint8_t *)0;
	size_t lim = buf_len - pat_len;
	for (size_t i = 0ul; i <= lim; i++) {
		size_t j = 0ul;
		for (; j < pat_len; j++) {
			if (mask && mask[j] == '?') continue;
			if (buf[i + j] != pat[j]) break;
		}
		if (j == pat_len) return buf + i;
	}
	return (const uint8_t *)0;
}
const uint8_t *ios18_scan_image_pattern(
	const void *mhp, const char *segname, const char *sectname, const char *ida_sig)
{
	if (!mhp || !segname || !sectname || !ida_sig) return (const uint8_t *)0;
	uint8_t pat[64]; char mask[65]; size_t plen = 0ul;
	const char *p = ida_sig;
	while (*p && plen < 64ul) {
		while (*p == ' ' || *p == '\t') p++;
		if (!*p) break;
		if (*p == '?') {
			pat[plen] = 0u; mask[plen] = '?'; plen++;
			p++; if (*p == '?') p++;
		} else {
			int hi = aob_hex_nib(p[0]), lo = p[1] ? aob_hex_nib(p[1]) : -1;
			if (hi < 0 || lo < 0) return (const uint8_t *)0;
			pat[plen] = (uint8_t)((hi << 4) | lo); mask[plen] = 'x'; plen++;
			p += 2;
		}
	}
	mask[plen] = '\0';
	if (plen == 0ul) return (const uint8_t *)0;
	unsigned long ssz = 0ul;
	const uint8_t *base = getsegmentdata(mhp, segname, &ssz);
	if (!sectname[0]) return ios18_scan_pattern(base, (size_t)ssz, pat, mask, plen);
	base = getsectiondata(mhp, segname, sectname, &ssz);
	return ios18_scan_pattern(base, (size_t)ssz, pat, mask, plen);
}

/* ==== #543: ANSI C89 closure (20 functions) for unmodified upstream Lua 5.1.5 ==== */
int iscntrl(int c) { return (c >= 0 && c < 32) || c == 127; }
int isgraph(int c) { return c > 32 && c < 127; }
int isprint(int c) { return c >= 32 && c < 127; }
int ispunct(int c) { return isgraph(c) && !isalnum(c); }
char *strcpy(char *dst, const char *src) {
	char *d = dst;
	while ((*d++ = *src++) != '\0') {}
	return dst;
}
char *strcat(char *dst, const char *src) {
	char *d = dst;
	while (*d) d++;
	while ((*d++ = *src++) != '\0') {}
	return dst;
}
char *strncat(char *dst, const char *src, size_t n) {
	char *d = dst;
	while (*d) d++;
	while (n-- > 0ul && (*src != '\0')) *d++ = *src++;
	*d = '\0';
	return dst;
}
int strcoll(const char *a, const char *b) { return ios18_strcmp(a, b); }
struct ios18_lconv { char *decimal_point; char *thousands_sep; char *grouping; };
static struct ios18_lconv g_c_lconv = { (char *)".", (char *)"", (char *)"" };
struct ios18_lconv *localeconv(void) { return &g_c_lconv; }
char *setlocale(int cat, const char *loc) { (void)cat; (void)loc; return (char *)"C"; }
static uint32_t g_rand_state = 1u;
void srand(unsigned int seed) { g_rand_state = seed ? seed : 1u; }
int rand(void) {
	g_rand_state = g_rand_state * 1103515245u + 12345u;
	return (int)((g_rand_state >> 1) & 0x7fffffffu);
}
static uint64_t g_clock_t0 = 0ull;
long clock(void) {
	uint64_t c = 0ull, f = 0ull;
	__asm__ volatile("mrs %0, cntvct_el0" : "=r"(c));
	__asm__ volatile("mrs %0, cntfrq_el0" : "=r"(f));
	if (!f) f = 19200000ull;
	if (!g_clock_t0) g_clock_t0 = c;
	return (long)(((c - g_clock_t0) * 1000000ull) / f);
}
static struct ios18_tm g_gm_tm;
struct ios18_tm *gmtime(const long *tp) { return gmtime_r(tp, &g_gm_tm); }
struct ios18_tm *localtime(const long *tp) { return localtime_r(tp, &g_gm_tm); }
int getc(FILE *fp) { return fgetc(fp); }
int putc(int c, FILE *fp) { return fputc(c, fp); }
int getchar(void) { return fgetc(__stdinp); }
int putchar(int c) { return fputc(c, __stdoutp); }
int setvbuf(FILE *fp, char *buf, int mode, size_t sz) { (void)fp; (void)buf; (void)mode; (void)sz; return 0; }
FILE *freopen(const char *path, const char *mode, FILE *fp) {
	if (!path || !mode) return (FILE *)0;
	if (fp) { (void)sys_close(fp->fd); }
	FILE *nf = fopen(path, mode);
	if (!nf) return (FILE *)0;
	if (!fp) return nf;
	fp->fd = nf->fd; fp->eof = 0u; fp->err = 0u; fp->unget_v = 0u;
	if (nf != &g_std_in && nf != &g_std_out && nf != &g_std_err) {
		os_unfair_lock_lock(&g_file_lk); nf->used = 0u; nf->fd = -1; os_unfair_lock_unlock(&g_file_lk);
	}
	return fp;
}
static uint32_t g_tmpnam_seq = 0u;
char *tmpnam(char *s) {
	static char buf[64];
	char *out = s ? s : buf;
	uint32_t id = __atomic_fetch_add(&g_tmpnam_seq, 1u, __ATOMIC_RELAXED);
	ios18_snprintf(out, 64ul, "/tmp/lua_tmp_%u", id);
	return out;
}
FILE *tmpfile(void) {
	char p[64];
	(void)tmpnam(p);
	FILE *fp = fopen(p, "w+");
	if (fp) (void)unlink(p);
	return fp;
}
int fscanf(FILE *fp, const char *fmt, ...) {
	if (!fp || !fmt) return -1;
	char buf[128]; size_t n = 0ul;
	int c;
	while ((c = fgetc(fp)) >= 0 && isspace(c)) {}
	if (c < 0) return -1;
	while (c >= 0 && !isspace(c) && n + 1ul < sizeof(buf)) { buf[n++] = (char)c; c = fgetc(fp); }
	if (c >= 0) (void)ungetc(c, fp);
	buf[n] = '\0';
	va_list ap; va_start(ap, fmt);
	int r = 0;
	if (ios18_strcmp(fmt, "%lf") == 0 || ios18_strcmp(fmt, "%lg") == 0 || ios18_strcmp(fmt, "%le") == 0 || ios18_strcmp(fmt, "%g") == 0 || ios18_strcmp(fmt, "%f") == 0) {
		char *ep = (char *)0; double v = strtod(buf, &ep);
		if (ep && ep != buf) { *va_arg(ap, double *) = v; r = 1; }
	} else if (ios18_strcmp(fmt, "%d") == 0 || ios18_strcmp(fmt, "%i") == 0) {
		char *ep = (char *)0; long v = strtol(buf, &ep, 0);
		if (ep && ep != buf) { *va_arg(ap, int *) = (int)v; r = 1; }
	}
	va_end(ap);
	return r;
}
int system(const char *cmd) {
	if (!cmd) return 0;
	return -1;
}

/* ==== #551: Darwin 24 dyld4 & os_log exports backed by real syscalls 67/68/535 ==== */
uint32_t dyld_get_active_platform(void) { return 2u; /* PLATFORM_IOS */ }

int _dyld_shared_cache_contains_path(const char *path) {
	if (!path || !path[0]) return 0;
	const uint8_t *dsc = (const uint8_t *)((size_t)0x180000000ull);
	static const char dsc_magic[16] = "dyld_v1  arm64e";
	if (ios18_memcmp(dsc, dsc_magic, 15ul) != 0) return 0;
	uint64_t reg_sz = *(const uint64_t *)(dsc + 0x1c8);
	uint32_t img_off = *(const uint32_t *)(dsc + 0x1d8);
	uint32_t img_cnt = *(const uint32_t *)(dsc + 0x1dc);
	if (reg_sz < 0x1000ull || reg_sz > 0x01000000ull || img_cnt > 64u || img_off + img_cnt * 32u > 0x1000u) return 0;
	for (uint32_t i = 0u; i < img_cnt; i++) {
		uint32_t poff = *(const uint32_t *)(dsc + img_off + i * 32u + 24u);
		if (poff < 0x1000u && ios18_strcmp((const char *)(dsc + poff), path) == 0) return 1;
	}
	uint32_t lcnt = ios18_dyld_image_count();
	for (uint32_t i = 0u; i < lcnt; i++) {
		uint64_t base = (uint64_t)(size_t)ios18_dyld_get_image_header(i);
		if (base >= 0x180000000ull && base < 0x180000000ull + reg_sz) {
			const char *nm = _dyld_get_image_name(i);
			if (nm && ios18_strcmp(nm, path) == 0) return 1;
		}
	}
	return 0;
}

struct ios18_os_log_obj {
	uint8_t used;
	uint8_t uuid[16];
	char subsystem[32];
	char category[32];
};
static os_unfair_lock g_oslog_lk = { 0u };
static struct ios18_os_log_obj g_oslog_default = { 1u, { 0x18,0x24,0x00,0x01,0x4d,0x53,0x4d,0x38,0x39,0x30,0x39,0x44,0x45,0x46,0x4c,0x54 }, "default", "default" };
static struct ios18_os_log_obj g_oslog_slots[16];

int sys_oslog_coproc_reg(const uint8_t uuid[16], const char *file_path, size_t file_path_len) {
	int e = 0;
	long r = sc6(67, (long)uuid, (long)file_path, (long)file_path_len, 0, 0, 0, &e);
	return e ? -e : (int)r;
}
int sys_oslog_coproc(const void *buff, uint64_t buff_len, uint32_t type, const uint8_t uuid[16], uint64_t timestamp, uint32_t offset, uint32_t stream_log) {
	int e = 0;
	long r = sc7(68, (long)buff, (long)buff_len, (long)type, (long)uuid, (long)timestamp, (long)offset, (long)stream_log, &e);
	return e ? -e : (int)r;
}
int sys_objc_bp_assist_cfg_np(uint64_t adr, uint64_t ctl) {
	int e = 0;
	long r = sc6(535, (long)adr, (long)ctl, 0, 0, 0, 0, &e);
	return e ? -e : (int)r;
}

void *os_log_create(const char *subsystem, const char *category) {
	const char *sub = subsystem ? subsystem : "default";
	const char *cat = category ? category : "default";
	os_unfair_lock_lock(&g_oslog_lk);
	int free_idx = -1;
	for (uint32_t i = 0u; i < 16u; i++) {
		if (g_oslog_slots[i].used && ios18_strcmp(g_oslog_slots[i].subsystem, sub) == 0 && ios18_strcmp(g_oslog_slots[i].category, cat) == 0) {
			os_unfair_lock_unlock(&g_oslog_lk);
			return &g_oslog_slots[i];
		}
		if (!g_oslog_slots[i].used && free_idx < 0) free_idx = (int)i;
	}
	if (free_idx < 0) {
		os_unfair_lock_unlock(&g_oslog_lk);
		return &g_oslog_default;
	}
	struct ios18_os_log_obj *obj = &g_oslog_slots[free_idx];
	ios18_memset(obj, 0, sizeof(*obj));
	obj->used = 1u;
	ios18_strlcpy(obj->subsystem, sub, sizeof(obj->subsystem));
	ios18_strlcpy(obj->category, cat, sizeof(obj->category));
	uint32_t h1 = ios18_fnv1a((const uint8_t *)sub, (uint32_t)ios18_strlen(sub));
	uint32_t h2 = ios18_fnv1a((const uint8_t *)cat, (uint32_t)ios18_strlen(cat));
	uint32_t h3 = h1 ^ (h2 * 0x9e3779b1u);
	uint32_t h4 = h2 ^ (h1 * 0x85ebca6bu) ^ (uint32_t)free_idx;
	ios18_memcpy(obj->uuid + 0, &h1, 4ul);
	ios18_memcpy(obj->uuid + 4, &h2, 4ul);
	ios18_memcpy(obj->uuid + 8, &h3, 4ul);
	ios18_memcpy(obj->uuid + 12, &h4, 4ul);
	os_unfair_lock_unlock(&g_oslog_lk);
	return obj;
}

int os_log_type_enabled(void *log, uint8_t type) {
	return (log != (void *)0 && type <= 0x11u) ? 1 : 0;
}

void _os_log_impl(void *dso, void *log, uint8_t type, const char *format, const uint8_t *buf, uint32_t size) {
	(void)dso; (void)buf; (void)size;
	struct ios18_os_log_obj *obj = log ? (struct ios18_os_log_obj *)log : &g_oslog_default;
	const char *msg = format ? format : "";
	size_t mlen = ios18_strlen(msg);
	if (mlen > 200ul) mlen = 200ul;
	uint64_t ts = clock_gettime_nsec_np(6);
	(void)sys_oslog_coproc(msg, (uint64_t)mlen, (uint32_t)type, obj->uuid, ts, 0u, 0u);
}
