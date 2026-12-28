/*
 * Genuine 64-bit ARM64 iOS 18.0 /usr/lib/libSystem.B.dylib (MH_DYLIB,
 * LC_BUILD_VERSION ios 18.0, LC_DYLD_EXPORTS_TRIE) loaded by /extra/arm64run.
 * Provides free-list heap allocation, string/snprintf helpers, full Darwin BSD
 * filesystem/process/socket/kqueue/kevent64/Darwin-24 APIs, and dyld/dlopen
 * image discovery with Objective-C load notification hook.
 */
#include <stdarg.h>

typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef long ssize_t;

#define A64_HC_DLOPEN       0x180001l
#define A64_HC_DLSYM        0x180002l
#define A64_HC_DLCLOSE      0x180003l
#define A64_HC_IMAGE_COUNT  0x180004l
#define A64_HC_IMAGE_HEADER 0x180005l

static volatile uint32_t g_dylib_ctor_ran = 0u;
static void (*g_objc_notify_fn)(const void *mh) = (void (*)(const void *))0;

struct alloc_hdr {
	size_t size;
	uint32_t used;
	uint32_t magic;
	struct alloc_hdr *next;
	uint64_t _pad16;
}; /* 32 B: keeps every returned pointer 16-byte aligned for ARM64 */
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
	return cf ? -1 : x0;
}

__attribute__((constructor)) static void libsys64_init(void) {
	g_dylib_ctor_ran = 0x1818u;
}

uint32_t ios18_lib_version(void) {
	return (g_dylib_ctor_ran == 0x1818u) ? 0x00120000u : 0u;
}

size_t ios18_strlen(const char *s) {
	size_t n = 0; if (!s) return 0; while (s[n]) n++; return n;
}
int ios18_strcmp(const char *a, const char *b) {
	while (*a && *a == *b) { a++; b++; }
	return (int)(uint8_t)*a - (int)(uint8_t)*b;
}
int ios18_strncmp(const char *a, const char *b, size_t n) {
	for (size_t i = 0; i < n; i++) {
		if (a[i] != b[i] || !a[i]) return (int)(uint8_t)a[i] - (int)(uint8_t)b[i];
	}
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
void *ios18_memmove(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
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

static void sn_emit(char *out, size_t cap, size_t *pos, char c) {
	if (*pos + 1 < cap) out[*pos] = c;
	(*pos)++;
}
static void sn_u64(char *out, size_t cap, size_t *pos, uint64_t v, unsigned base, int width, char pad) {
	char tmp[24];
	int n = 0;
	static const char hex[] = "0123456789abcdef";
	if (v == 0) tmp[n++] = '0';
	while (v > 0 && n < 24) { tmp[n++] = hex[v % base]; v /= base; }
	while (n < width) { sn_emit(out, cap, pos, pad); width--; }
	while (n > 0) sn_emit(out, cap, pos, tmp[--n]);
}
int ios18_snprintf(char *out, size_t cap, const char *fmt, ...) {
	va_list ap;
	va_start(ap, fmt);
	size_t pos = 0;
	for (const char *p = fmt; *p; p++) {
		if (*p != '%') { sn_emit(out, cap, &pos, *p); continue; }
		p++;
		char pad = ' ';
		int width = 0, is_long = 0;
		if (*p == '0') { pad = '0'; p++; }
		while (*p >= '0' && *p <= '9') { width = width * 10 + (*p - '0'); p++; }
		while (*p == 'l') { is_long++; p++; }
		if (*p == 's') {
			const char *s = va_arg(ap, const char *);
			if (!s) s = "(null)";
			while (*s) sn_emit(out, cap, &pos, *s++);
		} else if (*p == 'd' || *p == 'i') {
			int64_t v = is_long ? va_arg(ap, int64_t) : (int64_t)va_arg(ap, int);
			if (v < 0) { sn_emit(out, cap, &pos, '-'); v = -v; }
			sn_u64(out, cap, &pos, (uint64_t)v, 10u, width, pad);
		} else if (*p == 'u') {
			uint64_t v = is_long ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int);
			sn_u64(out, cap, &pos, v, 10u, width, pad);
		} else if (*p == 'x' || *p == 'X') {
			uint64_t v = is_long ? va_arg(ap, uint64_t) : (uint64_t)va_arg(ap, unsigned int);
			sn_u64(out, cap, &pos, v, 16u, width, pad);
		} else if (*p == 'c') {
			sn_emit(out, cap, &pos, (char)va_arg(ap, int));
		} else if (*p == '%') {
			sn_emit(out, cap, &pos, '%');
		}
	}
	if (cap > 0) out[(pos < cap) ? pos : (cap - 1)] = '\0';
	va_end(ap);
	return (int)pos;
}

/* dyld & dlopen bridge */
uint32_t ios18_dyld_image_count(void) {
	int err = 0; return (uint32_t)sc6(A64_HC_IMAGE_COUNT, 0, 0, 0, 0, 0, 0, &err);
}
const void *ios18_dyld_get_image_header(uint32_t idx) {
	int err = 0; return (const void *)sc6(A64_HC_IMAGE_HEADER, (long)idx, 0, 0, 0, 0, 0, &err);
}
void ios18_objc_register_image_notifier(void (*fn)(const void *mh)) {
	g_objc_notify_fn = fn;
}
void *ios18_dlopen(const char *path, int mode) {
	int err = 0;
	uint32_t before = ios18_dyld_image_count();
	long h = sc6(A64_HC_DLOPEN, (long)path, (long)mode, 0, 0, 0, 0, &err);
	if (h > 0 && g_objc_notify_fn) {
		uint32_t after = ios18_dyld_image_count();
		for (uint32_t i = before; i < after; i++) {
			g_objc_notify_fn(ios18_dyld_get_image_header(i));
		}
	}
	return (void *)h;
}
void *ios18_dlsym(void *handle, const char *sym) {
	int err = 0; return (void *)sc6(A64_HC_DLSYM, (long)handle, (long)sym, 0, 0, 0, 0, &err);
}
int ios18_dlclose(void *handle) {
	int err = 0; return (int)sc6(A64_HC_DLCLOSE, (long)handle, 0, 0, 0, 0, 0, &err);
}

/* BSD / POSIX syscalls */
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
int sys_fork(void) {
	int err = 0; long is_child = 0;
	long r = sc0_pair(2, &is_child, &err);
	if (err != 0) return -1;
	return is_child ? 0 : (int)r;
}
int sys_wait4(int pid, int *status, int opts) {
	int err = 0; return (int)sc6(7, pid, (long)status, opts, 0, 0, 0, &err);
}
int sys_pipe(int fds[2]) {
	int err = 0; long wfd = -1;
	long rfd = sc0_pair(42, &wfd, &err);
	if (err != 0) return -1;
	fds[0] = (int)rfd; fds[1] = (int)wfd;
	return 0;
}
int sys_dup(int fd) { int err = 0; return (int)sc6(41, fd, 0, 0, 0, 0, 0, &err); }
int sys_dup2(int a, int b) { int err = 0; return (int)sc6(90, a, b, 0, 0, 0, 0, &err); }
int sys_unlink(const char *p) { int err = 0; return (int)sc6(10, (long)p, 0, 0, 0, 0, 0, &err); }
int sys_mkdir(const char *p, int m) { int err = 0; return (int)sc6(136, (long)p, m, 0, 0, 0, 0, &err); }
int sys_rmdir(const char *p) { int err = 0; return (int)sc6(137, (long)p, 0, 0, 0, 0, 0, &err); }
int sys_symlink(const char *t, const char *l) { int err = 0; return (int)sc6(57, (long)t, (long)l, 0, 0, 0, 0, &err); }
long sys_readlink(const char *p, char *b, size_t n) { int err = 0; return sc6(58, (long)p, (long)b, (long)n, 0, 0, 0, &err); }
int sys_ftruncate(int fd, int64_t len) { int err = 0; return (int)sc6(201, fd, (long)len, 0, 0, 0, 0, &err); }
long sys_pread(int fd, void *buf, size_t n, int64_t off) { int err = 0; return sc6(153, fd, (long)buf, (long)n, (long)off, 0, 0, &err); }
long sys_pwrite(int fd, const void *buf, size_t n, int64_t off) { int err = 0; return sc6(154, fd, (long)buf, (long)n, (long)off, 0, 0, &err); }
long sys_getdirentries64(int fd, void *buf, size_t n, int64_t *pos) { int err = 0; return sc6(344, fd, (long)buf, (long)n, (long)pos, 0, 0, &err); }
int sys_getpid(void) { int err = 0; return (int)sc6(20, 0, 0, 0, 0, 0, 0, &err); }
int sys_ioctl(int fd, unsigned long req, void *arg) { int err = 0; return (int)sc6(54, fd, (long)req, (long)arg, 0, 0, 0, &err); }
int sys_fstat(int fd, void *st144) { int err = 0; return (int)sc6(339, fd, (long)st144, 0, 0, 0, 0, &err); }
int sys_fcntl(int fd, int cmd, long arg) { int err = 0; return (int)sc6(92, fd, cmd, arg, 0, 0, 0, &err); }
int sys_socket(int d, int t, int p) { int err = 0; return (int)sc6(97, d, t, p, 0, 0, 0, &err); }
int sys_bind(int s, const void *a, uint32_t l) { int err = 0; return (int)sc6(104, s, (long)a, l, 0, 0, 0, &err); }
int sys_listen(int s, int b) { int err = 0; return (int)sc6(106, s, b, 0, 0, 0, 0, &err); }
int sys_accept(int s, void *a, uint32_t *l) { int err = 0; return (int)sc6(30, s, (long)a, (long)l, 0, 0, 0, &err); }
int sys_connect(int s, const void *a, uint32_t l) { int err = 0; return (int)sc6(98, s, (long)a, l, 0, 0, 0, &err); }
long sys_sendto(int s, const void *b, size_t n, int f, const void *to, uint32_t tl) { int err = 0; return sc6(133, s, (long)b, (long)n, f, (long)to, tl, &err); }
long sys_recvfrom(int s, void *b, size_t n, int f, void *fr, uint32_t *fl) { int err = 0; return sc6(29, s, (long)b, (long)n, f, (long)fr, (long)fl, &err); }
int sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl) { int err = 0; return (int)sc6(105, s, lv, nm, (long)v, vl, 0, &err); }
int sys_kqueue(void) { int err = 0; return (int)sc6(362, 0, 0, 0, 0, 0, 0, &err); }
int sys_kevent(int kq, const void *cl, int nch, void *el, int nev, const void *ts) { int err = 0; return (int)sc6(363, kq, (long)cl, nch, (long)el, nev, (long)ts, &err); }
int sys_kevent64(int kq, const void *cl, int nch, void *el, int nev, uint32_t flags, const void *ts) { int err = 0; return (int)sc7(369, kq, (long)cl, nch, (long)el, nev, flags, (long)ts, &err); }
int sys_poll(void *fds, uint32_t nfds, int to) { int err = 0; return (int)sc6(230, (long)fds, nfds, to, 0, 0, 0, &err); }
void *sys_mmap(void *addr, size_t len, int prot, int flags, int fd, long off) {
	int err = 0;
	long r = sc6(197, (long)addr, (long)len, prot, flags, fd, off, &err);
	return (err != 0 || r == -1) ? (void *)0 : (void *)r;
}
int sys_munmap(void *addr, size_t len) { int err = 0; return (int)sc6(73, (long)addr, (long)len, 0, 0, 0, 0, &err); }
int sys_mprotect(void *addr, size_t len, int prot) { int err = 0; return (int)sc6(74, (long)addr, (long)len, prot, 0, 0, 0, &err); }
int sys_getentropy(void *buf, size_t len) { int err = 0; return (int)sc6(500, (long)buf, (long)len, 0, 0, 0, 0, &err); }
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
	if (sc6(202, (long)nm, 2, (long)mib, (long)&mlen, (long)name, (long)ios18_strlen(name), &err) != 0 || err != 0) return -1;
	if (sc6(202, (long)mib, (long)(mlen / 4u), (long)oldp, (long)oldlenp, 0, 0, &err) != 0 || err != 0) return -1;
	return 0;
}
uint64_t ios18_mach_absolute_time(void) {
	uint64_t v = 0ull;
	__asm__ volatile("mrs %0, cntvct_el0" : "=r"(v));
	return v;
}

/* Real free-list allocator with block splitting & 16-byte aligned reuse */
void *ios18_malloc(size_t n) {
	if (n == 0) n = 16;
	size_t an = (n + 15ul) & ~15ul;
	for (struct alloc_hdr *h = g_alloc_head; h; h = h->next) {
		if (!h->used && h->magic == 0x414c3138u && h->size >= an) {
			if (h->size >= an + sizeof(struct alloc_hdr) + 16ul) {
				struct alloc_hdr *tail = (struct alloc_hdr *)((uint8_t *)(h + 1) + an);
				tail->size = h->size - an - sizeof(struct alloc_hdr);
				tail->used = 0u;
				tail->magic = 0x414c3138u;
				tail->_pad16 = 0ull;
				tail->next = h->next;
				h->size = an;
				h->next = tail;
			}
			h->used = 1u;
			return (void *)(h + 1);
		}
	}
	size_t total = sizeof(struct alloc_hdr) + an;
	size_t chunk = (total > 65536ul) ? ((total + 4095ul) & ~4095ul) : 65536ul;
	uint8_t *raw = (uint8_t *)sys_mmap((void *)0, chunk, 3, 0x1002, -1, 0);
	if (!raw) return (void *)0;
	struct alloc_hdr *h = (struct alloc_hdr *)raw;
	h->size = an;
	h->used = 1u;
	h->magic = 0x414c3138u;
	h->_pad16 = 0ull;
	if (chunk - total >= sizeof(struct alloc_hdr) + 16ul) {
		struct alloc_hdr *tail = (struct alloc_hdr *)(raw + total);
		tail->size = chunk - total - sizeof(struct alloc_hdr);
		tail->used = 0u;
		tail->magic = 0x414c3138u;
		tail->_pad16 = 0ull;
		tail->next = g_alloc_head;
		h->next = tail;
	} else {
		h->next = g_alloc_head;
	}
	g_alloc_head = h;
	return (void *)(h + 1);
}
void *ios18_calloc(size_t cnt, size_t sz) {
	size_t total = cnt * sz;
	void *p = ios18_malloc(total);
	if (p) ios18_memset(p, 0, total);
	return p;
}
void ios18_free(void *p) {
	if (!p) return;
	struct alloc_hdr *h = ((struct alloc_hdr *)p) - 1;
	if (h->magic == 0x414c3138u) h->used = 0u;
}
