/*
 * Freestanding arm64-apple-ios18.0 platform glue for unmodified upstream
 * json-c 0.15 packaged as /usr/lib/libjson-c.dylib inside
 * /extra/dyld_shared_cache_arm64e (#548).
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

extern int   vsnprintf(char *buf, size_t sz, const char *fmt, va_list ap);
extern int   sys_getentropy(void *buf, size_t len);
extern int   sys_open(const char *p, int f, int m);
extern long  sys_read(int fd, void *b, size_t n);
extern long  sys_write(int fd, const void *b, size_t n);
extern int   sys_close(int fd);
extern char *strerror(int e);

int vasprintf(char **ret, const char *fmt, va_list ap) {
	va_list cp; va_copy(cp, ap);
	int n = vsnprintf(NULL, 0, fmt, cp);
	va_end(cp);
	if (n < 0) return -1;
	char *b = (char *)malloc((size_t)n + 1u);
	if (!b) return -1;
	vsnprintf(b, (size_t)n + 1u, fmt, ap);
	*ret = b;
	return n;
}
int vprintf(const char *fmt, va_list ap) {
	char b[256];
	int n = vsnprintf(b, sizeof(b), fmt, ap);
	if (n > 0) (void)sys_write(1, b, (size_t)(n < 255 ? n : 255));
	return n;
}
int json_c_get_random_seed(void) {
	int s = 0; (void)sys_getentropy(&s, sizeof(s)); return s;
}
char *_json_c_strerror(int e) { return strerror(e); }
int open(const char *p, int f, ...) {
	int m = 0;
	if (f & 0x0200) { va_list ap; va_start(ap, f); m = va_arg(ap, int); va_end(ap); }
	return sys_open(p, f, m);
}
long read(int fd, void *b, size_t n) { return sys_read(fd, b, n); }
long write(int fd, const void *b, size_t n) { return sys_write(fd, b, n); }
int close(int fd) { return sys_close(fd); }
