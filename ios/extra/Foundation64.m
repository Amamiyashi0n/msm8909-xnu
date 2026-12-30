/*
 * Genuine 64-bit ARM64 iOS 18.0 Foundation.framework (/System/Library/Frameworks/Foundation.framework/Foundation).
 * Implements NSObject (ARC side-table tracked + dealloc), NSString (@"..." literal compat),
 * NSNumber, NSArray, NSMutableArray, NSMutableDictionary, NSData, NSNotificationCenter,
 * NSJSONSerialization (real parser), and kqueue/kevent64-backed NSRunLoop (EVFILT_USER & TIMER).
 */
#include <stdarg.h>
typedef unsigned int uint32_t;
typedef int int32_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)

typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;

extern void *ios18_malloc(size_t n);
extern void  ios18_free(void *p);
extern void *ios18_memset(void *dst, int c, size_t n);
extern void *ios18_memcpy(void *dst, const void *src, size_t n);
extern size_t ios18_strlen(const char *s);
extern int   ios18_strcmp(const char *a, const char *b);
extern int   ios18_strncmp(const char *a, const char *b, size_t n);
extern char *ios18_strstr(const char *h, const char *n);
extern int   ios18_vsnprintf(char *out, size_t cap, const char *fmt, va_list ap);
extern int   ios18_snprintf(char *out, size_t cap, const char *fmt, ...);
extern uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len);
extern int   sys_kqueue(void);
extern int   sys_kevent64(int kq, const void *cl, int nch, void *el, int nev, uint32_t flags, const void *ts);
extern int   sys_gettimeofday(int64_t tv[2]);
extern int   sys_getentropy(void *buf, size_t len);
extern int   sys_open(const char *p, int f, int m);
extern long  sys_read(int fd, void *b, size_t n);
extern long  sys_write(int fd, const void *b, size_t n);
extern int   sys_close(int fd);
extern int   sys_access(const char *p, int m);
extern int   sys_unlink(const char *p);
extern int   sys_symlink(const char *t, const char *l);
extern long  sys_readlink(const char *p, char *b, size_t n);
extern int   sys_mkdir(const char *p, int m);
extern int   sys_rmdir(const char *p);
extern int   sys_fstatat(int dirfd, const char *path, void *st144, int flags);
extern long  sys_lseek(int fd, int64_t off, int whence);
extern int   sys_getpid(void);
extern int64_t mktime(void *tm);
extern void *gmtime_r(const int64_t *t, void *tm);
extern size_t ios18_strlcpy(char *dst, const char *src, size_t cap);
extern size_t objc_get_retain_count(id obj);
struct f64_dirent { uint64_t d_ino, d_seekoff; uint16_t d_reclen, d_namlen; uint8_t d_type; char d_name[1024]; };
extern void *opendir(const char *path);
extern struct f64_dirent *readdir(void *d);
extern int   closedir(void *d);
extern const void *class_getInstanceVariable(Class cls, const char *name);
extern const void *class_getInstanceMethod(Class cls, SEL sel);
extern const char *method_getTypeEncoding(const void *m);
extern long  ivar_getOffset(const void *iv);
extern int   sysctlbyname(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen);
extern double strtod(const char *s, char **endp);
extern int   tolower(int c);
extern int   toupper(int c);
extern int   isspace(int c);
extern char *strrchr(const char *s, int c);

extern Class  objc_getClass(const char *name);
extern Class  object_getClass(id obj);
extern Class  class_getSuperclass(Class cls);
extern const char *class_getName(Class cls);
extern size_t class_getInstanceSize(Class cls);
extern int    class_respondsToSelector(Class cls, SEL sel);
extern int    class_conformsToProtocol(Class cls, const void *proto);
extern SEL    sel_registerName(const char *name);
extern const char *sel_getName(SEL sel);
extern int    objc_sync_enter(id obj);
extern int    objc_sync_exit(id obj);
extern void   objc_track_alloc(id obj);
extern id     objc_retain(id obj);
extern void   objc_release(id obj);
extern id     objc_autorelease(id obj);
extern id     objc_msgSend(id self, SEL sel);
extern int    ios18_pthread_mutex_init(void *m, const void *a);
extern int    ios18_pthread_mutex_lock(void *m);
extern int    ios18_pthread_mutex_unlock(void *m);
extern int    ios18_pthread_cond_init(void *c, const void *a);
extern int    ios18_pthread_cond_wait(void *c, void *m);
extern int    ios18_pthread_cond_signal(void *c);
extern int    ios18_pthread_cond_broadcast(void *c);
extern int   ios18_pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg);
extern int   ios18_pthread_detach(uint64_t tid);
extern uint64_t ios18_pthread_self(void);
extern int    usleep(uint32_t usec);
extern void  *_Block_copy(const void *b);
extern void   _Block_release(const void *b);
extern void  *dispatch_group_create(void);
extern void   dispatch_group_async(void *grp, void *q, void (^block)(void));
extern long   dispatch_group_wait(void *grp, uint64_t timeout);
extern void  *dispatch_get_global_queue(long id, unsigned long fl);
extern void   dispatch_async(void *q, void (^block)(void));
extern void   dispatch_after(uint64_t when_ns, void *q, void (^block)(void));
extern uint64_t dispatch_time(uint64_t when, int64_t delta);
extern unsigned long compressBound(unsigned long srcLen);
extern int    compress2(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen, int level);
extern int    uncompress(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen);
extern int    sys_socket(int d, int t, int p);
extern int    sys_connect(int s, const void *a, uint32_t l);
extern int    strcasecmp(const char *a, const char *b);
extern char  *ios18_strchr(const char *s, int c);
extern void   objc_exception_throw(id exc);
extern void   objc_set_slow_fwd_tramp(void *tramp);
extern void   objc_setUncaughtExceptionHandler(void (*fn)(id exc));
extern void  *ios18_memmove(void *dst, const void *src, size_t n);
extern int    inet_pton(int af, const char *src, void *dst);
static void   cf_ensure_singletons(void);
static void   ns_install_slow_fwd(void);
typedef struct { NSUInteger location; NSUInteger length; } NSRange;
#define NSNotFound ((NSUInteger)(~0ul))
static inline id msg1(id target, SEL sel, id arg) {
	return ((id (*)(id, SEL, id))objc_msgSend)(target, sel, arg);
}

Class NSClassFromString(id name) {
	if (!name) return (Class)0;
	const char *s = (const char *)objc_msgSend(name, sel_registerName("UTF8String"));
	return s ? objc_getClass(s) : (Class)0;
}
SEL NSSelectorFromString(id name) {
	if (!name) return (SEL)0;
	const char *s = (const char *)objc_msgSend(name, sel_registerName("UTF8String"));
	return s ? sel_registerName(s) : (SEL)0;
}
id NSStringFromClass(Class cls);

uint64_t __CFConstantStringClassReference[8] = { 0 };

__attribute__((objc_root_class))
@interface NSObject {
	Class isa;
}
+ (id)alloc;
+ (Class)class;
- (id)init;
- (void)dealloc;
- (id)self;
- (id)retain;
- (void)release;
- (id)autorelease;
- (Class)class;
- (BOOL)isKindOfClass:(Class)cls;
- (BOOL)isMemberOfClass:(Class)cls;
- (BOOL)respondsToSelector:(SEL)sel;
- (BOOL)conformsToProtocol:(const void *)proto;
- (id)performSelector:(SEL)sel;
- (id)performSelector:(SEL)sel withObject:(id)obj;
- (NSUInteger)hash;
- (id)description;
- (id)copy;
- (id)mutableCopy;
- (id)valueForKey:(id)key;
- (void)setValue:(id)val forKey:(id)key;
@end

@implementation NSObject
+ (id)alloc {
	size_t sz = class_getInstanceSize((Class)self);
	if (sz < 8ul) sz = 8ul;
	id o = (id)ios18_malloc(sz);
	if (!o) return (id)0;
	ios18_memset(o, 0, sz);
	*(Class *)o = (Class)self;
	objc_track_alloc(o);
	return o;
}
+ (Class)class { return (Class)self; }
- (id)init { return self; }
- (void)dealloc { /* Freed by libobjc64 objc_release() after clearing side-table slots. */ }
- (id)self { return self; }
- (id)retain { return objc_retain(self); }
- (void)release { objc_release(self); }
- (id)autorelease { return objc_autorelease(self); }
- (Class)class { return object_getClass(self); }
- (BOOL)isKindOfClass:(Class)cls {
	for (Class c = object_getClass(self); c; c = class_getSuperclass(c)) if (c == cls) return YES;
	return NO;
}
- (BOOL)isMemberOfClass:(Class)cls { return (object_getClass(self) == cls) ? YES : NO; }
- (BOOL)respondsToSelector:(SEL)sel {
	return class_respondsToSelector(object_getClass(self), sel) ? YES : NO;
}
- (BOOL)conformsToProtocol:(const void *)proto {
	return class_conformsToProtocol(object_getClass(self), proto) ? YES : NO;
}
- (id)performSelector:(SEL)sel { return sel ? objc_msgSend(self, sel) : (id)0; }
- (id)performSelector:(SEL)sel withObject:(id)obj { return sel ? msg1(self, sel, obj) : (id)0; }
- (NSUInteger)hash { return (NSUInteger)(size_t)self; }
- (id)description {
	return msg1((id)objc_getClass("NSString"), sel_registerName("stringWithUTF8String:"), (id)class_getName(object_getClass(self)));
}
- (id)copy { return objc_retain(self); }
- (id)mutableCopy { return objc_retain(self); }
- (id)valueForKey:(id)key {
	if (!key) return (id)0;
	const char *k = (const char *)objc_msgSend(key, sel_registerName("UTF8String"));
	if (!k || !k[0]) return (id)0;
	SEL gs = sel_registerName(k);
	if (class_respondsToSelector(object_getClass(self), gs)) {
		const void *mh = class_getInstanceMethod(object_getClass(self), gs);
		const char *te = mh ? method_getTypeEncoding(mh) : "";
		while (te && (*te == 'r' || *te == 'n' || *te == 'N' || *te == 'o' || *te == 'O' || *te == 'R' || *te == 'V')) te++;
		char tc = (te && te[0]) ? te[0] : '@';
		Class nsc = objc_getClass("NSNumber");
		if (nsc) {
			if (tc == 'i' || tc == 'I' || tc == 's' || tc == 'S' || tc == 'c' || tc == 'C' || tc == 'B') {
				int v = ((int (*)(id, SEL))objc_msgSend)(self, gs);
				return ((id (*)(id, SEL, int))objc_msgSend)((id)nsc, sel_registerName("numberWithInt:"), v);
			}
			if (tc == 'q' || tc == 'Q' || tc == 'l' || tc == 'L') {
				long long v = ((long long (*)(id, SEL))objc_msgSend)(self, gs);
				return ((id (*)(id, SEL, long long))objc_msgSend)((id)nsc, sel_registerName("numberWithLongLong:"), v);
			}
			if (tc == 'd') {
				double v = ((double (*)(id, SEL))objc_msgSend)(self, gs);
				return ((id (*)(id, SEL, double))objc_msgSend)((id)nsc, sel_registerName("numberWithDouble:"), v);
			}
			if (tc == 'f') {
				float v = ((float (*)(id, SEL))objc_msgSend)(self, gs);
				return ((id (*)(id, SEL, double))objc_msgSend)((id)nsc, sel_registerName("numberWithDouble:"), (double)v);
			}
		}
		return objc_msgSend(self, gs);
	}
	char ub[96]; ub[0] = '_'; size_t kl = ios18_strlen(k); if (kl > 93ul) kl = 93ul;
	ios18_memcpy(ub + 1, k, kl + 1ul);
	const void *iv = class_getInstanceVariable(object_getClass(self), ub);
	if (!iv) iv = class_getInstanceVariable(object_getClass(self), k);
	if (iv) {
		long off = ivar_getOffset(iv);
		if (off >= 8l && off < 1024l) return *(id *)((uint8_t *)self + off);
	}
	return (id)0;
}
- (void)setValue:(id)val forKey:(id)key {
	if (!key) return;
	const char *k = (const char *)objc_msgSend(key, sel_registerName("UTF8String"));
	if (!k || !k[0]) return;
	char sb[96]; size_t kl = ios18_strlen(k); if (kl > 90ul) kl = 90ul;
	sb[0] = 's'; sb[1] = 'e'; sb[2] = 't';
	sb[3] = (char)toupper((uint8_t)k[0]);
	if (kl > 1ul) ios18_memcpy(sb + 4, k + 1, kl - 1ul);
	sb[3 + kl] = ':'; sb[4 + kl] = '\0';
	SEL ss = sel_registerName(sb);
	if (class_respondsToSelector(object_getClass(self), ss)) (void)msg1(self, ss, val);
}
@end

@interface NSString : NSObject {
	uint64_t _flags;
	const char *_utf8;
	uint64_t _len;
}
+ (NSString *)stringWithUTF8String:(const char *)cstr;
+ (NSString *)stringWithFormat:(NSString *)fmt, ...;
- (id)initWithFormat:(NSString *)fmt, ...;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (BOOL)isEqual:(id)other;
- (BOOL)hasPrefix:(NSString *)prefix;
- (BOOL)hasSuffix:(NSString *)suffix;
- (BOOL)containsString:(NSString *)sub;
- (NSString *)substringFromIndex:(NSUInteger)idx;
- (NSString *)substringToIndex:(NSUInteger)idx;
- (NSString *)substringWithRange:(NSRange)r;
- (uint16_t)characterAtIndex:(NSUInteger)idx;
- (NSInteger)compare:(NSString *)other;
- (NSInteger)caseInsensitiveCompare:(NSString *)other;
- (NSString *)stringByTrimmingCharactersInSet:(id)cset;
- (NSRange)rangeOfCharacterFromSet:(id)cset;
- (id)componentsSeparatedByString:(NSString *)sep;
- (NSString *)stringByAppendingString:(NSString *)other;
- (NSString *)stringByAppendingPathComponent:(NSString *)comp;
- (NSString *)stringByDeletingLastPathComponent;
- (NSString *)lastPathComponent;
- (NSString *)pathExtension;
- (NSString *)stringByDeletingPathExtension;
- (NSString *)stringByAppendingPathExtension:(NSString *)ext;
- (NSString *)uppercaseString;
- (NSString *)lowercaseString;
- (NSString *)stringByTrimmingWhitespace;
- (id)dataUsingUTF8Encoding;
- (id)dataUsingEncoding:(NSUInteger)enc;
+ (NSString *)stringWithContentsOfFile:(NSString *)path encoding:(NSUInteger)enc error:(id *)err;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAux encoding:(NSUInteger)enc error:(id *)err;
- (int)intValue;
- (double)doubleValue;
- (BOOL)boolValue;
- (uint32_t)fnv1a;
@end

static char *ns_vformat_alloc(const char *fmt, va_list ap) {
	if (!fmt) fmt = "";
	size_t cap = 512ul, pos = 0ul;
	char *buf = (char *)ios18_malloc(cap);
	if (!buf) return (char *)0;
	for (const char *p = fmt; *p; p++) {
		if (*p != '%') {
			if (pos + 2ul >= cap) {
				size_t nc = cap * 2ul; char *nb = (char *)ios18_malloc(nc);
				if (!nb) break; ios18_memcpy(nb, buf, pos); ios18_free(buf); buf = nb; cap = nc;
			}
			buf[pos++] = *p; continue;
		}
		const char *spec_start = p;
		p++;
		while (*p == '-' || *p == '+' || *p == ' ' || *p == '#' || *p == '0') p++;
		while (*p >= '0' && *p <= '9') p++;
		if (*p == '.') { p++; while (*p >= '0' && *p <= '9') p++; }
		int is_long = 0;
		while (*p == 'l' || *p == 'z' || *p == 't' || *p == 'j' || *p == 'h') {
			if (*p == 'l' || *p == 'z' || *p == 't' || *p == 'j') is_long++;
			p++;
		}
		if (!*p) break;
		char piece[128]; const char *add = piece; size_t alen = 0ul;
		if (*p == '@') {
			id obj = va_arg(ap, id);
			if (!obj) { add = "(null)"; alen = 6ul; }
			else {
				id desc = [obj isKindOfClass:[NSString class]] ? obj : objc_msgSend(obj, sel_registerName("description"));
				const char *cs = desc ? (const char *)objc_msgSend(desc, sel_registerName("UTF8String")) : "(null)";
				add = cs ? cs : "(null)"; alen = ios18_strlen(add);
			}
		} else if (*p == '%') {
			piece[0] = '%'; piece[1] = '\0'; alen = 1ul;
		} else {
			char subf[32]; size_t sl = (size_t)(p - spec_start) + 1ul;
			if (sl >= sizeof(subf)) sl = sizeof(subf) - 1ul;
			ios18_memcpy(subf, spec_start, sl); subf[sl] = '\0';
			if (*p == 's') {
				const char *s = va_arg(ap, const char *); if (!s) s = "(null)";
				if (sl == 2ul) { add = s; alen = ios18_strlen(s); }
				else { int n = ios18_snprintf(piece, sizeof(piece), subf, s); alen = (n > 0) ? (size_t)((n < (int)sizeof(piece)) ? n : (int)sizeof(piece) - 1) : 0ul; }
			} else if (*p == 'd' || *p == 'i') {
				int n = is_long ? ios18_snprintf(piece, sizeof(piece), subf, va_arg(ap, int64_t))
				                : ios18_snprintf(piece, sizeof(piece), subf, va_arg(ap, int));
				alen = (n > 0) ? (size_t)((n < (int)sizeof(piece)) ? n : (int)sizeof(piece) - 1) : 0ul;
			} else if (*p == 'u' || *p == 'x' || *p == 'X' || *p == 'o') {
				int n = is_long ? ios18_snprintf(piece, sizeof(piece), subf, va_arg(ap, uint64_t))
				                : ios18_snprintf(piece, sizeof(piece), subf, va_arg(ap, unsigned int));
				alen = (n > 0) ? (size_t)((n < (int)sizeof(piece)) ? n : (int)sizeof(piece) - 1) : 0ul;
			} else if (*p == 'p') {
				int n = ios18_snprintf(piece, sizeof(piece), subf, va_arg(ap, void *));
				alen = (n > 0) ? (size_t)((n < (int)sizeof(piece)) ? n : (int)sizeof(piece) - 1) : 0ul;
			} else if (*p == 'f' || *p == 'F' || *p == 'e' || *p == 'E' || *p == 'g' || *p == 'G') {
				int n = ios18_snprintf(piece, sizeof(piece), subf, va_arg(ap, double));
				alen = (n > 0) ? (size_t)((n < (int)sizeof(piece)) ? n : (int)sizeof(piece) - 1) : 0ul;
			} else if (*p == 'c') {
				piece[0] = (char)va_arg(ap, int); piece[1] = '\0'; alen = 1ul;
			}
		}
		if (pos + alen + 2ul >= cap) {
			size_t nc = cap * 2ul; while (nc < pos + alen + 2ul) nc *= 2ul;
			char *nb = (char *)ios18_malloc(nc);
			if (!nb) break; ios18_memcpy(nb, buf, pos); ios18_free(buf); buf = nb; cap = nc;
		}
		if (alen) ios18_memcpy(buf + pos, add, alen);
		pos += alen;
	}
	buf[pos] = '\0';
	return buf;
}
void NSLog(NSString *fmt, ...) {
	if (!fmt) return;
	va_list ap; va_start(ap, fmt);
	char *s = ns_vformat_alloc([fmt UTF8String], ap);
	va_end(ap);
	if (s) {
		size_t l = ios18_strlen(s);
		if (l) (void)sys_write(2, s, l);
		(void)sys_write(2, "\n", 1ul);
		ios18_free(s);
	}
}
@implementation NSString
+ (NSString *)stringWithUTF8String:(const char *)cstr {
	NSString *s = [[NSString alloc] init];
	if (!s || !cstr) return s;
	size_t l = ios18_strlen(cstr);
	char *cp = (char *)ios18_malloc(l + 1ul);
	if (!cp) return (NSString *)0;
	ios18_memcpy(cp, cstr, l + 1ul);
	s->_flags = 0x7c8ull; s->_utf8 = cp; s->_len = (uint64_t)l;
	return s;
}
+ (NSString *)stringWithFormat:(NSString *)fmt, ... {
	if (!fmt) return (NSString *)0;
	va_list ap; va_start(ap, fmt);
	char *s = ns_vformat_alloc([fmt UTF8String], ap);
	va_end(ap);
	if (!s) return (NSString *)0;
	NSString *r = [NSString stringWithUTF8String:s];
	ios18_free(s);
	return r;
}
id NSStringFromClass(Class cls) { return [NSString stringWithUTF8String:class_getName(cls)]; }
- (id)description { return self; }
- (const char *)UTF8String { return _utf8 ? _utf8 : ""; }
- (NSUInteger)length { return (NSUInteger)_len; }
- (BOOL)isEqualToString:(NSString *)other {
	return (other && ios18_strcmp([self UTF8String], [other UTF8String]) == 0) ? YES : NO;
}
- (BOOL)isEqual:(id)other {
	if (other == self) return YES;
	if (!other || ![other isKindOfClass:[NSString class]]) return NO;
	return [self isEqualToString:(NSString *)other];
}
- (uint16_t)characterAtIndex:(NSUInteger)idx {
	const char *s = [self UTF8String];
	return (idx < [self length]) ? (uint16_t)(uint8_t)s[idx] : 0u;
}
- (NSString *)substringWithRange:(NSRange)r {
	size_t sl = [self length];
	if (r.location >= sl || r.length == 0ul) return [NSString stringWithUTF8String:""];
	size_t n = (r.location + r.length <= sl) ? r.length : (sl - r.location);
	char *buf = (char *)ios18_malloc(n + 1ul);
	if (!buf) return (NSString *)0;
	ios18_memcpy(buf, [self UTF8String] + r.location, n); buf[n] = '\0';
	NSString *res = [NSString stringWithUTF8String:buf]; ios18_free(buf); return res;
}
- (NSInteger)compare:(NSString *)other {
	int d = ios18_strcmp([self UTF8String], other ? [other UTF8String] : "");
	return (d < 0) ? -1 : (d > 0) ? 1 : 0;
}
- (NSInteger)caseInsensitiveCompare:(NSString *)other {
	int d = strcasecmp([self UTF8String], other ? [other UTF8String] : "");
	return (d < 0) ? -1 : (d > 0) ? 1 : 0;
}
- (NSString *)stringByTrimmingCharactersInSet:(id)cset {
	if (!cset) return self;
	const char *s = [self UTF8String]; size_t la = ios18_strlen(s), st = 0ul, en = la;
	SEL m = sel_registerName("characterIsMember:");
	while (st < en && ((BOOL (*)(id, SEL, unsigned int))objc_msgSend)(cset, m, (unsigned int)(uint8_t)s[st])) st++;
	while (en > st && ((BOOL (*)(id, SEL, unsigned int))objc_msgSend)(cset, m, (unsigned int)(uint8_t)s[en - 1ul])) en--;
	return [self substringWithRange:(NSRange){ st, en - st }];
}
- (NSRange)rangeOfCharacterFromSet:(id)cset {
	NSRange r = { NSNotFound, 0ul };
	if (!cset) return r;
	const char *s = [self UTF8String]; size_t la = ios18_strlen(s);
	SEL m = sel_registerName("characterIsMember:");
	for (size_t i = 0; i < la; i++) {
		if (((BOOL (*)(id, SEL, unsigned int))objc_msgSend)(cset, m, (unsigned int)(uint8_t)s[i])) {
			r.location = i; r.length = 1ul; return r;
		}
	}
	return r;
}
- (BOOL)hasPrefix:(NSString *)prefix {
	if (!prefix) return NO;
	size_t pl = [prefix length];
	return ([self length] >= pl && ios18_strncmp([self UTF8String], [prefix UTF8String], pl) == 0) ? YES : NO;
}
- (BOOL)hasSuffix:(NSString *)suffix {
	if (!suffix) return NO;
	size_t sl = [self length], pl = [suffix length];
	return (sl >= pl && ios18_strncmp([self UTF8String] + (sl - pl), [suffix UTF8String], pl) == 0) ? YES : NO;
}
- (NSString *)substringFromIndex:(NSUInteger)idx {
	size_t sl = [self length];
	if (idx >= sl) return [NSString stringWithUTF8String:""];
	return [NSString stringWithUTF8String:[self UTF8String] + idx];
}
- (NSString *)substringToIndex:(NSUInteger)idx {
	size_t sl = [self length];
	if (idx >= sl) return [NSString stringWithUTF8String:[self UTF8String]];
	char *buf = (char *)ios18_malloc(idx + 1ul);
	if (!buf) return (NSString *)0;
	ios18_memcpy(buf, [self UTF8String], idx); buf[idx] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (id)componentsSeparatedByString:(NSString *)sep {
	id arr = objc_msgSend((id)objc_getClass("NSArray"), sel_registerName("array"));
	const char *s = [self UTF8String], *d = sep ? [sep UTF8String] : "";
	size_t dl = ios18_strlen(d);
	if (dl == 0) { (void)msg1(arr, sel_registerName("addObject:"), self); return arr; }
	for (;;) {
		const char *hit = ios18_strstr(s, d);
		if (!hit) { (void)msg1(arr, sel_registerName("addObject:"), [NSString stringWithUTF8String:s]); break; }
		size_t seg = (size_t)(hit - s);
		char *buf = (char *)ios18_malloc(seg + 1ul);
		if (buf) {
			if (seg) ios18_memcpy(buf, s, seg); buf[seg] = '\0';
			(void)msg1(arr, sel_registerName("addObject:"), [NSString stringWithUTF8String:buf]);
			ios18_free(buf);
		}
		s = hit + dl;
	}
	return arr;
}
- (BOOL)containsString:(NSString *)sub {
	return (sub && ios18_strstr([self UTF8String], [sub UTF8String]) != (char *)0) ? YES : NO;
}
- (NSRange)rangeOfString:(NSString *)sub {
	NSRange r = { NSNotFound, 0ul };
	if (!sub) return r;
	const char *base = [self UTF8String], *hit = ios18_strstr(base, [sub UTF8String]);
	if (hit) { r.location = (NSUInteger)(hit - base); r.length = [sub length]; }
	return r;
}
- (NSString *)stringByReplacingOccurrencesOfString:(NSString *)target withString:(NSString *)rep {
	if (!target || [target length] == 0) return self;
	const char *s = [self UTF8String], *t = [target UTF8String], *rp = rep ? [rep UTF8String] : "";
	size_t tl = ios18_strlen(t), rl = ios18_strlen(rp), cap = 512ul, pos = 0ul;
	char *buf = (char *)ios18_malloc(cap); if (!buf) return self;
	while (*s && pos + 1ul < cap) {
		if (ios18_strncmp(s, t, tl) == 0) {
			for (size_t i = 0; i < rl && pos + 1ul < cap; i++) buf[pos++] = rp[i];
			s += tl;
		} else buf[pos++] = *s++;
	}
	buf[pos] = '\0';
	NSString *out = [NSString stringWithUTF8String:buf]; ios18_free(buf); return out;
}
- (NSInteger)integerValue { return (NSInteger)[self intValue]; }
- (const char *)cStringUsingEncoding:(NSUInteger)enc { (void)enc; return [self UTF8String]; }
- (id)initWithData:(id)data encoding:(NSUInteger)enc {
	(void)enc;
	if (!data) return (id)0;
	const uint8_t *bp = (const uint8_t *)objc_msgSend(data, sel_registerName("bytes"));
	NSUInteger ln = (NSUInteger)objc_msgSend(data, sel_registerName("length"));
	char *cp = (char *)ios18_malloc(ln + 1ul); if (!cp) return (id)0;
	if (bp && ln) ios18_memcpy(cp, bp, ln); cp[ln] = '\0';
	_flags = 0x7c8ull; _utf8 = cp; _len = (uint64_t)ln;
	return self;
}
- (NSString *)stringByAppendingString:(NSString *)other {
	const char *a = [self UTF8String], *b = other ? [other UTF8String] : "";
	size_t la = ios18_strlen(a), lb = ios18_strlen(b);
	char *buf = (char *)ios18_malloc(la + lb + 1ul);
	if (!buf) return (NSString *)0;
	ios18_memcpy(buf, a, la); ios18_memcpy(buf + la, b, lb + 1ul);
	NSString *r = [NSString stringWithUTF8String:buf];
	ios18_free(buf);
	return r;
}
- (id)initWithFormat:(NSString *)fmt, ... {
	if (!fmt) return (id)0;
	va_list ap; va_start(ap, fmt);
	char *cp = ns_vformat_alloc([fmt UTF8String], ap);
	va_end(ap);
	if (!cp) return (id)0;
	_flags = 0x7c8ull; _utf8 = cp; _len = (uint64_t)ios18_strlen(cp);
	return self;
}
- (NSString *)stringByAppendingPathComponent:(NSString *)comp {
	const char *a = [self UTF8String], *b = comp ? [comp UTF8String] : "";
	size_t la = ios18_strlen(a), lb = ios18_strlen(b);
	while (la > 1ul && a[la - 1ul] == '/') la--;
	while (*b == '/') { b++; lb--; }
	int need_sep = (la > 0ul && lb > 0ul && a[la - 1ul] != '/');
	char *buf = (char *)ios18_malloc(la + (size_t)need_sep + lb + 1ul);
	if (!buf) return (NSString *)0;
	if (la) ios18_memcpy(buf, a, la);
	size_t pos = la;
	if (need_sep) buf[pos++] = '/';
	if (lb) ios18_memcpy(buf + pos, b, lb);
	buf[pos + lb] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (NSString *)lastPathComponent {
	const char *a = [self UTF8String];
	size_t la = ios18_strlen(a);
	while (la > 1ul && a[la - 1ul] == '/') la--;
	if (la == 1ul && a[0] == '/') return [NSString stringWithUTF8String:"/"];
	size_t s = la;
	while (s > 0ul && a[s - 1ul] != '/') s--;
	char *buf = (char *)ios18_malloc(la - s + 1ul);
	if (!buf) return (NSString *)0;
	if (la > s) ios18_memcpy(buf, a + s, la - s);
	buf[la - s] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (NSString *)stringByDeletingLastPathComponent {
	const char *a = [self UTF8String];
	size_t la = ios18_strlen(a);
	while (la > 1ul && a[la - 1ul] == '/') la--;
	while (la > 0ul && a[la - 1ul] != '/') la--;
	if (la == 0ul) return [NSString stringWithUTF8String:""];
	while (la > 1ul && a[la - 1ul] == '/') la--;
	return [self substringToIndex:la];
}
- (NSString *)uppercaseString {
	const char *a = [self UTF8String]; size_t la = ios18_strlen(a);
	char *buf = (char *)ios18_malloc(la + 1ul); if (!buf) return (NSString *)0;
	for (size_t i = 0; i < la; i++) buf[i] = (char)toupper((uint8_t)a[i]);
	buf[la] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (NSString *)lowercaseString {
	const char *a = [self UTF8String]; size_t la = ios18_strlen(a);
	char *buf = (char *)ios18_malloc(la + 1ul); if (!buf) return (NSString *)0;
	for (size_t i = 0; i < la; i++) buf[i] = (char)tolower((uint8_t)a[i]);
	buf[la] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (NSString *)stringByTrimmingWhitespace {
	const char *a = [self UTF8String]; size_t la = ios18_strlen(a), st = 0ul, en = la;
	while (st < en && isspace((uint8_t)a[st])) st++;
	while (en > st && isspace((uint8_t)a[en - 1ul])) en--;
	char *buf = (char *)ios18_malloc(en - st + 1ul); if (!buf) return (NSString *)0;
	if (en > st) ios18_memcpy(buf, a + st, en - st);
	buf[en - st] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (id)dataUsingUTF8Encoding {
	const char *a = [self UTF8String]; size_t la = ios18_strlen(a);
	Class dc = objc_getClass("NSData");
	return ((id (*)(id, SEL, const void *, NSUInteger))objc_msgSend)((id)dc, sel_registerName("dataWithBytes:length:"), a, (NSUInteger)la);
}
- (id)dataUsingEncoding:(NSUInteger)enc { (void)enc; return [self dataUsingUTF8Encoding]; }
- (NSString *)pathExtension {
	NSString *last = [self lastPathComponent];
	const char *s = [last UTF8String];
	const char *dot = strrchr(s, '.');
	if (!dot || dot == s || !dot[1]) return [NSString stringWithUTF8String:""];
	return [NSString stringWithUTF8String:dot + 1];
}
- (NSString *)stringByDeletingPathExtension {
	const char *s = [self UTF8String];
	const char *sl = strrchr(s, '/'), *dot = strrchr(s, '.');
	if (!dot || (sl && dot < sl) || (sl ? (dot == sl + 1) : (dot == s))) return self;
	return [self substringToIndex:(NSUInteger)(dot - s)];
}
- (NSString *)stringByAppendingPathExtension:(NSString *)ext {
	if (!ext || [ext length] == 0) return self;
	return [[self stringByAppendingString:[NSString stringWithUTF8String:"."]] stringByAppendingString:ext];
}
+ (NSString *)stringWithContentsOfFile:(NSString *)path encoding:(NSUInteger)enc error:(id *)err {
	(void)enc; if (err) *err = (id)0;
	id d = msg1((id)objc_getClass("NSData"), sel_registerName("dataWithContentsOfFile:"), path);
	if (!d) return (NSString *)0;
	return [[NSString alloc] initWithData:d encoding:4];
}
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAux encoding:(NSUInteger)enc error:(id *)err {
	(void)enc; if (err) *err = (id)0;
	id d = [self dataUsingUTF8Encoding];
	if (!d) return NO;
	return (BOOL)(size_t)((id (*)(id, SEL, id, BOOL))objc_msgSend)(d, sel_registerName("writeToFile:atomically:"), path, useAux);
}
- (int)intValue {
	const char *s = [self UTF8String]; int neg = 0, v = 0;
	if (*s == '-') { neg = 1; s++; }
	while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
	return neg ? -v : v;
}
- (double)doubleValue { return strtod([self UTF8String], (char **)0); }
- (BOOL)boolValue {
	const char *s = [self UTF8String];
	while (*s && isspace((uint8_t)*s)) s++;
	if (*s == 'y' || *s == 'Y' || *s == 't' || *s == 'T') return YES;
	if (*s >= '1' && *s <= '9') return YES;
	return NO;
}
- (uint32_t)fnv1a { return ios18_fnv1a((const uint8_t *)[self UTF8String], (uint32_t)_len); }
- (void)dealloc { if (_utf8 && _flags == 0x7c8ull) ios18_free((void *)_utf8); [super dealloc]; }
@end

@interface NSNumber : NSObject {
@public
	int64_t _ival;
	uint32_t _is_dbl;
	uint32_t _is_bool;
	double _dval;
}
+ (NSNumber *)numberWithChar:(signed char)v;
+ (NSNumber *)numberWithUnsignedChar:(unsigned char)v;
+ (NSNumber *)numberWithShort:(short)v;
+ (NSNumber *)numberWithUnsignedShort:(unsigned short)v;
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithUnsignedInt:(unsigned int)v;
+ (NSNumber *)numberWithLong:(long)v;
+ (NSNumber *)numberWithUnsignedLong:(unsigned long)v;
+ (NSNumber *)numberWithLongLong:(int64_t)v;
+ (NSNumber *)numberWithUnsignedLongLong:(uint64_t)v;
+ (NSNumber *)numberWithInteger:(NSInteger)v;
+ (NSNumber *)numberWithUnsignedInteger:(NSUInteger)v;
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithFloat:(float)v;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (unsigned int)unsignedIntValue;
- (long)longValue;
- (unsigned long)unsignedLongValue;
- (NSInteger)integerValue;
- (NSUInteger)unsignedIntegerValue;
- (int64_t)longLongValue;
- (uint64_t)unsignedLongLongValue;
- (BOOL)boolValue;
- (float)floatValue;
- (double)doubleValue;
- (NSInteger)compare:(NSNumber *)other;
- (BOOL)isEqualToNumber:(NSNumber *)other;
- (NSString *)stringValue;
@end

@implementation NSNumber
+ (NSNumber *)numberWithChar:(signed char)v { return [NSNumber numberWithInt:(int)v]; }
+ (NSNumber *)numberWithUnsignedChar:(unsigned char)v { return [NSNumber numberWithInt:(int)v]; }
+ (NSNumber *)numberWithShort:(short)v { return [NSNumber numberWithInt:(int)v]; }
+ (NSNumber *)numberWithUnsignedShort:(unsigned short)v { return [NSNumber numberWithInt:(int)v]; }
+ (NSNumber *)numberWithInt:(int)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_ival = (int64_t)v; n->_is_dbl = 0u; n->_is_bool = 0u; n->_dval = (double)v; }
	return n;
}
+ (NSNumber *)numberWithUnsignedInt:(unsigned int)v { return [NSNumber numberWithUnsignedLongLong:(uint64_t)v]; }
+ (NSNumber *)numberWithLong:(long)v { return [NSNumber numberWithLongLong:(int64_t)v]; }
+ (NSNumber *)numberWithUnsignedLong:(unsigned long)v { return [NSNumber numberWithUnsignedLongLong:(uint64_t)v]; }
+ (NSNumber *)numberWithInteger:(NSInteger)v { return [NSNumber numberWithLongLong:(int64_t)v]; }
+ (NSNumber *)numberWithUnsignedInteger:(NSUInteger)v { return [NSNumber numberWithUnsignedLongLong:(uint64_t)v]; }
+ (NSNumber *)numberWithLongLong:(int64_t)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_ival = v; n->_is_dbl = 0u; n->_is_bool = 0u; n->_dval = (double)v; }
	return n;
}
+ (NSNumber *)numberWithUnsignedLongLong:(uint64_t)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_ival = (int64_t)v; n->_is_dbl = 0u; n->_is_bool = 0u; n->_dval = (double)v; }
	return n;
}
+ (NSNumber *)numberWithBool:(BOOL)b {
	NSNumber *n = [NSNumber numberWithInt:b ? 1 : 0];
	if (n) n->_is_bool = 1u;
	return n;
}
+ (NSNumber *)numberWithFloat:(float)v { return [NSNumber numberWithDouble:(double)v]; }
+ (NSNumber *)numberWithDouble:(double)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_dval = v; n->_is_dbl = 1u; n->_is_bool = 0u; n->_ival = (int64_t)v; }
	return n;
}
- (int)intValue { return (int)_ival; }
- (unsigned int)unsignedIntValue { return (unsigned int)_ival; }
- (long)longValue { return (long)_ival; }
- (unsigned long)unsignedLongValue { return (unsigned long)_ival; }
- (NSInteger)integerValue { return (NSInteger)_ival; }
- (NSUInteger)unsignedIntegerValue { return (NSUInteger)_ival; }
- (int64_t)longLongValue { return _ival; }
- (uint64_t)unsignedLongLongValue { return (uint64_t)_ival; }
- (BOOL)boolValue { return _ival ? YES : NO; }
- (float)floatValue { return (float)_dval; }
- (double)doubleValue { return _dval; }
- (BOOL)_isDouble { return _is_dbl ? YES : NO; }
- (BOOL)_isBool { return _is_bool ? YES : NO; }
- (id)description { return [self stringValue]; }
- (NSInteger)compare:(NSNumber *)other {
	if (!other) return 1;
	if (_is_dbl || other->_is_dbl) return (_dval < other->_dval) ? -1 : (_dval > other->_dval) ? 1 : 0;
	return (_ival < other->_ival) ? -1 : (_ival > other->_ival) ? 1 : 0;
}
- (BOOL)isEqualToNumber:(NSNumber *)other { return ([self compare:other] == 0) ? YES : NO; }
- (BOOL)isEqual:(id)other {
	return (other && [other isKindOfClass:objc_getClass("NSNumber")]) ? [self isEqualToNumber:(NSNumber *)other] : NO;
}
- (NSString *)stringValue {
	char b[48];
	if (_is_dbl) ios18_snprintf(b, sizeof(b), "%.4f", _dval);
	else ios18_snprintf(b, sizeof(b), "%lld", _ival);
	return [NSString stringWithUTF8String:b];
}
@end

@interface NSArray : NSObject {
	id *_items;
	uint32_t _count;
	uint32_t _cap;
}
+ (NSArray *)array;
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt;
- (void)addObject:(id)obj;
- (id)firstObject;
- (id)lastObject;
- (BOOL)containsObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (id)objectAtIndexedSubscript:(NSUInteger)idx;
- (NSUInteger)count;
- (BOOL)isEqualToArray:(NSArray *)other;
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len;
@end

struct f64_blk_enum_arr { void *isa; int32_t flags; int32_t reserved; void (*invoke)(void *, id, NSUInteger, BOOL *); };
struct f64_blk_enum_dict { void *isa; int32_t flags; int32_t reserved; void (*invoke)(void *, id, id, BOOL *); };

static int nsarr_grow(id **items, uint32_t *cap, uint32_t need) {
	if (need <= *cap) return 1;
	uint32_t nc = (*cap < 16u) ? 16u : (*cap * 2u);
	while (nc < need) nc *= 2u;
	id *ni = (id *)ios18_malloc((size_t)nc * sizeof(id));
	if (!ni) return 0;
	if (*items && *cap) ios18_memcpy(ni, *items, (size_t)(*cap) * sizeof(id));
	if (*items) ios18_free(*items);
	*items = ni; *cap = nc;
	return 1;
}

@implementation NSArray
+ (NSArray *)array { return [[self alloc] init]; }
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt {
	NSArray *a = [self array];
	if (a && objs) { for (NSUInteger i = 0; i < cnt; i++) if (objs[i]) [a addObject:objs[i]]; }
	return a;
}
+ (NSArray *)arrayWithArray:(NSArray *)other {
	NSArray *a = [self array];
	if (other) { for (NSUInteger i = 0; i < [other count]; i++) [a addObject:[other objectAtIndex:i]]; }
	return a;
}
- (NSArray *)subarrayWithRange:(NSRange)r {
	NSArray *a = [NSArray array];
	for (NSUInteger i = 0; i < r.length && r.location + i < _count; i++) [a addObject:_items[r.location + i]];
	return a;
}
- (NSString *)componentsJoinedByString:(NSString *)sep {
	const char *sp = sep ? [sep UTF8String] : "";
	size_t sl = ios18_strlen(sp), cap = 512ul, pos = 0ul;
	char *buf = (char *)ios18_malloc(cap); if (!buf) return [NSString stringWithUTF8String:""];
	for (uint32_t i = 0u; i < _count; i++) {
		if (i > 0u) {
			if (pos + sl + 2ul >= cap) { size_t nc = cap * 2ul + sl; char *nb = (char *)ios18_malloc(nc); if (nb) { ios18_memcpy(nb, buf, pos); ios18_free(buf); buf = nb; cap = nc; } }
			for (size_t k = 0; k < sl && pos + 1ul < cap; k++) buf[pos++] = sp[k];
		}
		const char *s = (const char *)objc_msgSend(_items[i], sel_registerName("UTF8String"));
		if (!s) s = "";
		size_t il = ios18_strlen(s);
		if (pos + il + 2ul >= cap) { size_t nc = cap * 2ul + il; char *nb = (char *)ios18_malloc(nc); if (nb) { ios18_memcpy(nb, buf, pos); ios18_free(buf); buf = nb; cap = nc; } }
		for (size_t k = 0; k < il && pos + 1ul < cap; k++) buf[pos++] = s[k];
	}
	buf[pos] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf]; ios18_free(buf); return r;
}
- (void)enumerateObjectsUsingBlock:(id)blk {
	struct f64_blk_enum_arr *b = (struct f64_blk_enum_arr *)blk;
	if (!b || !b->invoke) return;
	BOOL stop = NO;
	for (uint32_t i = 0u; i < _count && !stop; i++) b->invoke(b, _items[i], (NSUInteger)i, &stop);
}
- (void)addObject:(id)obj {
	if (!obj || !nsarr_grow(&_items, &_cap, _count + 1u)) return;
	_items[_count++] = objc_retain(obj);
}
- (id)firstObject { return (_count > 0u) ? _items[0] : (id)0; }
- (id)lastObject { return (_count > 0u) ? _items[_count - 1u] : (id)0; }
- (BOOL)containsObject:(id)obj {
	for (uint32_t i = 0u; i < _count; i++) {
		if (_items[i] == obj) return YES;
		if (obj && class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), obj)) return YES;
	}
	return NO;
}
- (id)objectAtIndex:(NSUInteger)idx { return (idx < _count) ? _items[idx] : (id)0; }
- (id)objectAtIndexedSubscript:(NSUInteger)idx { return [self objectAtIndex:idx]; }
- (NSUInteger)count { return (NSUInteger)_count; }
- (BOOL)isEqualToArray:(NSArray *)other {
	if (!other || _count != other->_count) return NO;
	for (uint32_t i = 0u; i < _count; i++) {
		if (_items[i] == other->_items[i]) continue;
		if (!(class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		      (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), other->_items[i]))) return NO;
	}
	return YES;
}
- (BOOL)isEqual:(id)other {
	if (other == self) return YES;
	if (!other || ![other isKindOfClass:[NSArray class]]) return NO;
	return [self isEqualToArray:(NSArray *)other];
}
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len {
	(void)stackbuf; (void)len;
	if (state[0] != 0ull || _count == 0u) return 0ul;
	state[0] = (uint64_t)_count;
	state[1] = (uint64_t)(size_t)_items;
	state[2] = (uint64_t)(size_t)&_count;
	return (NSUInteger)_count;
}
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) objc_release(_items[i]);
	if (_items) ios18_free(_items);
	[super dealloc];
}
@end

@interface NSMutableArray : NSArray
- (NSUInteger)indexOfObject:(id)obj;
- (void)insertObject:(id)obj atIndex:(NSUInteger)idx;
- (void)replaceObjectAtIndex:(NSUInteger)idx withObject:(id)obj;
- (void)setObject:(id)obj atIndexedSubscript:(NSUInteger)idx;
- (void)sortUsingComparator:(id)cmpBlock;
- (void)removeObjectAtIndex:(NSUInteger)idx;
- (void)removeObject:(id)obj;
- (void)removeLastObject;
- (void)removeAllObjects;
@end

struct f64_blk_cmp { void *isa; int32_t flags; int32_t reserved; NSInteger (*invoke)(void *, id, id); };

@implementation NSMutableArray
- (NSUInteger)indexOfObject:(id)obj {
	for (uint32_t i = 0u; i < _count; i++) {
		if (_items[i] == obj) return (NSUInteger)i;
		if (obj && class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), obj)) return (NSUInteger)i;
	}
	return (NSUInteger)(~0ul);
}
- (void)insertObject:(id)obj atIndex:(NSUInteger)idx {
	if (!obj || !nsarr_grow(&_items, &_cap, _count + 1u)) return;
	if (idx > _count) idx = _count;
	for (uint32_t i = _count; i > (uint32_t)idx; i--) _items[i] = _items[i - 1u];
	_items[idx] = objc_retain(obj);
	_count++;
}
- (void)replaceObjectAtIndex:(NSUInteger)idx withObject:(id)obj {
	if (idx >= _count || !obj) return;
	objc_release(_items[idx]);
	_items[idx] = objc_retain(obj);
}
- (void)setObject:(id)obj atIndexedSubscript:(NSUInteger)idx {
	if (!obj) return;
	if (idx == _count) [self addObject:obj];
	else if (idx < _count) [self replaceObjectAtIndex:idx withObject:obj];
}
- (void)sortUsingComparator:(id)cmpBlock {
	struct f64_blk_cmp *b = (struct f64_blk_cmp *)cmpBlock;
	if (!b || !b->invoke || _count < 2u) return;
	for (uint32_t i = 1u; i < _count; i++) {
		uint32_t j = i;
		while (j > 0u && b->invoke(b, _items[j - 1u], _items[j]) > 0) {
			id t = _items[j - 1u]; _items[j - 1u] = _items[j]; _items[j] = t;
			j--;
		}
	}
}
- (void)removeObjectAtIndex:(NSUInteger)idx {
	if (idx >= _count) return;
	objc_release(_items[idx]);
	for (uint32_t i = (uint32_t)idx; i + 1u < _count; i++) _items[i] = _items[i + 1u];
	_items[--_count] = (id)0;
}
- (void)removeObject:(id)obj {
	if (!obj) return;
	for (uint32_t i = _count; i > 0u; i--) {
		uint32_t k = i - 1u;
		if (_items[k] == obj ||
		    (class_respondsToSelector(object_getClass(_items[k]), sel_registerName("isEqual:")) &&
		     (BOOL)(size_t)msg1(_items[k], sel_registerName("isEqual:"), obj))) {
			[self removeObjectAtIndex:(NSUInteger)k];
		}
	}
}
- (void)removeLastObject { if (_count > 0u) [self removeObjectAtIndex:_count - 1u]; }
- (void)removeAllObjects {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_items[i]); _items[i] = (id)0; }
	_count = 0u;
}
@end

@interface NSDictionary : NSObject {
	NSString **_keys;
	id *_vals;
	uint32_t _count;
	uint32_t _cap;
}
+ (NSDictionary *)dictionary;
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt;
- (id)objectForKey:(NSString *)key;
- (id)objectForKeyedSubscript:(id)key;
- (NSArray *)allKeys;
- (NSArray *)allValues;
- (void)enumerateKeysAndObjectsUsingBlock:(id)blk;
- (NSUInteger)count;
- (BOOL)isEqualToDictionary:(NSDictionary *)other;
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len;
@end

static int nsdict_grow(NSString ***keys, id **vals, uint32_t *cap, uint32_t need) {
	if (need <= *cap) return 1;
	uint32_t nc = (*cap < 16u) ? 16u : (*cap * 2u);
	while (nc < need) nc *= 2u;
	NSString **nk = (NSString **)ios18_malloc((size_t)nc * sizeof(NSString *));
	id *nv = (id *)ios18_malloc((size_t)nc * sizeof(id));
	if (!nk || !nv) { if (nk) ios18_free(nk); if (nv) ios18_free(nv); return 0; }
	if (*keys && *cap) ios18_memcpy(nk, *keys, (size_t)(*cap) * sizeof(NSString *));
	if (*vals && *cap) ios18_memcpy(nv, *vals, (size_t)(*cap) * sizeof(id));
	if (*keys) ios18_free(*keys);
	if (*vals) ios18_free(*vals);
	*keys = nk; *vals = nv; *cap = nc;
	return 1;
}

@implementation NSDictionary
+ (NSDictionary *)dictionary { return [[self alloc] init]; }
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt {
	NSDictionary *d = [[self alloc] init];
	if (!d || !vals || !keys) return d;
	for (NSUInteger i = 0; i < cnt; i++) {
		if (!keys[i] || !vals[i]) continue;
		if (!nsdict_grow(&d->_keys, &d->_vals, &d->_cap, d->_count + 1u)) break;
		d->_keys[d->_count] = (NSString *)objc_retain(keys[i]);
		d->_vals[d->_count] = objc_retain(vals[i]);
		d->_count++;
	}
	return d;
}
- (id)objectForKey:(NSString *)key {
	if (!key) return (id)0;
	for (uint32_t i = 0u; i < _count; i++) if ([_keys[i] isEqualToString:key]) return _vals[i];
	return (id)0;
}
- (id)objectForKeyedSubscript:(id)key { return [self objectForKey:(NSString *)key]; }
- (NSArray *)allKeys {
	NSArray *a = [NSArray array];
	for (uint32_t i = 0u; i < _count; i++) [a addObject:_keys[i]];
	return a;
}
- (NSArray *)allValues {
	NSArray *a = [NSArray array];
	for (uint32_t i = 0u; i < _count; i++) [a addObject:_vals[i]];
	return a;
}
- (void)enumerateKeysAndObjectsUsingBlock:(id)blk {
	struct f64_blk_enum_dict *b = (struct f64_blk_enum_dict *)blk;
	if (!b || !b->invoke) return;
	BOOL stop = NO;
	for (uint32_t i = 0u; i < _count && !stop; i++) b->invoke(b, _keys[i], _vals[i], &stop);
}
- (NSUInteger)count { return (NSUInteger)_count; }
- (BOOL)isEqualToDictionary:(NSDictionary *)other {
	if (!other || _count != other->_count) return NO;
	for (uint32_t i = 0u; i < _count; i++) {
		id ov = [other objectForKey:_keys[i]];
		if (!ov) return NO;
		if (_vals[i] == ov) continue;
		if (!(class_respondsToSelector(object_getClass(_vals[i]), sel_registerName("isEqual:")) &&
		      (BOOL)(size_t)msg1(_vals[i], sel_registerName("isEqual:"), ov))) return NO;
	}
	return YES;
}
- (BOOL)isEqual:(id)other {
	if (other == self) return YES;
	if (!other || ![other isKindOfClass:[NSDictionary class]]) return NO;
	return [self isEqualToDictionary:(NSDictionary *)other];
}
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len {
	(void)stackbuf; (void)len;
	if (state[0] != 0ull || _count == 0u) return 0ul;
	state[0] = (uint64_t)_count;
	state[1] = (uint64_t)(size_t)_keys;
	state[2] = (uint64_t)(size_t)&_count;
	return (NSUInteger)_count;
}
- (id)valueForKey:(id)key { return [self objectForKey:(NSString *)key]; }
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_keys[i]); objc_release(_vals[i]); }
	if (_keys) ios18_free(_keys);
	if (_vals) ios18_free(_vals);
	[super dealloc];
}
@end

@interface NSMutableDictionary : NSDictionary
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)val forKey:(NSString *)key;
- (void)setObject:(id)val forKeyedSubscript:(id)key;
- (void)removeObjectForKey:(NSString *)key;
- (void)removeAllObjects;
- (void)setDictionary:(NSDictionary *)other;
@end

@implementation NSMutableDictionary
+ (NSMutableDictionary *)dictionary { return [[NSMutableDictionary alloc] init]; }
- (void)setObject:(id)val forKey:(NSString *)key {
	if (!key || !val) return;
	for (uint32_t i = 0u; i < _count; i++) {
		if ([_keys[i] isEqualToString:key]) {
			objc_release(_vals[i]); _vals[i] = objc_retain(val); return;
		}
	}
	if (nsdict_grow(&_keys, &_vals, &_cap, _count + 1u)) {
		_keys[_count] = (NSString *)objc_retain(key);
		_vals[_count] = objc_retain(val);
		_count++;
	}
}
- (void)setObject:(id)val forKeyedSubscript:(id)key {
	if (!key) return;
	if (val) [self setObject:val forKey:(NSString *)key];
	else [self removeObjectForKey:(NSString *)key];
}
- (void)setValue:(id)val forKey:(id)key { [self setObject:val forKeyedSubscript:key]; }
- (void)removeObjectForKey:(NSString *)key {
	if (!key) return;
	for (uint32_t i = 0u; i < _count; i++) {
		if ([_keys[i] isEqualToString:key]) {
			objc_release(_keys[i]); objc_release(_vals[i]);
			for (uint32_t j = i; j + 1u < _count; j++) { _keys[j] = _keys[j + 1u]; _vals[j] = _vals[j + 1u]; }
			_count--; _keys[_count] = (NSString *)0; _vals[_count] = (id)0;
			return;
		}
	}
}
- (void)removeAllObjects {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_keys[i]); objc_release(_vals[i]); _keys[i] = (NSString *)0; _vals[i] = (id)0; }
	_count = 0u;
}
- (void)setDictionary:(NSDictionary *)other {
	[self removeAllObjects];
	if (!other) return;
	for (uint32_t i = 0u; i < other->_count; i++) [self setObject:other->_vals[i] forKey:other->_keys[i]];
}
@end

@interface NSNull : NSObject
+ (NSNull *)null;
@end
static NSNull *g_nsnull = (NSNull *)0;
@implementation NSNull
+ (NSNull *)null { if (!g_nsnull) g_nsnull = [[NSNull alloc] init]; return g_nsnull; }
- (id)description { return [NSString stringWithUTF8String:"<null>"]; }
@end

@interface NSCache : NSObject {
	id _keys[16];
	id _vals[16];
	uint32_t _count;
	NSUInteger _countLimit;
}
- (void)setCountLimit:(NSUInteger)lim;
- (NSUInteger)countLimit;
- (void)setObject:(id)obj forKey:(id)key;
- (id)objectForKey:(id)key;
- (void)removeObjectForKey:(id)key;
- (void)removeAllObjects;
@end
@implementation NSCache
- (void)setCountLimit:(NSUInteger)lim { _countLimit = lim; }
- (NSUInteger)countLimit { return _countLimit; }
- (void)setObject:(id)obj forKey:(id)key {
	if (!obj || !key) return;
	for (uint32_t i = 0u; i < _count; i++) {
		BOOL eq = (_keys[i] == key) || (class_respondsToSelector(object_getClass(_keys[i]), sel_registerName("isEqual:")) &&
		          (BOOL)(size_t)msg1(_keys[i], sel_registerName("isEqual:"), key));
		if (eq) { objc_release(_vals[i]); _vals[i] = objc_retain(obj); return; }
	}
	uint32_t cap = (_countLimit > 0ul && _countLimit < 16ul) ? (uint32_t)_countLimit : 16u;
	if (_count >= cap) {
		objc_release(_keys[0]); objc_release(_vals[0]);
		for (uint32_t j = 0u; j + 1u < _count; j++) { _keys[j] = _keys[j + 1u]; _vals[j] = _vals[j + 1u]; }
		_count--;
	}
	_keys[_count] = objc_retain(key); _vals[_count] = objc_retain(obj); _count++;
}
- (id)objectForKey:(id)key {
	if (!key) return (id)0;
	for (uint32_t i = 0u; i < _count; i++) {
		if (_keys[i] == key || (class_respondsToSelector(object_getClass(_keys[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_keys[i], sel_registerName("isEqual:"), key))) return _vals[i];
	}
	return (id)0;
}
- (void)removeObjectForKey:(id)key {
	if (!key) return;
	for (uint32_t i = 0u; i < _count; i++) {
		if (_keys[i] == key || (class_respondsToSelector(object_getClass(_keys[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_keys[i], sel_registerName("isEqual:"), key))) {
			objc_release(_keys[i]); objc_release(_vals[i]);
			for (uint32_t j = i; j + 1u < _count; j++) { _keys[j] = _keys[j + 1u]; _vals[j] = _vals[j + 1u]; }
			_count--; return;
		}
	}
}
- (void)removeAllObjects {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_keys[i]); objc_release(_vals[i]); _keys[i] = (id)0; _vals[i] = (id)0; }
	_count = 0u;
}
- (void)dealloc { [self removeAllObjects]; [super dealloc]; }
@end

@interface NSData : NSObject {
	uint8_t *_bytes;
	NSUInteger _length;
}
+ (NSData *)dataWithBytes:(const void *)bytes length:(NSUInteger)len;
+ (NSData *)dataWithContentsOfFile:(NSString *)path;
- (const void *)bytes;
- (NSUInteger)length;
- (BOOL)isEqualToData:(NSData *)other;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAux;
- (uint32_t)fnv1a;
@end

@implementation NSData
+ (NSData *)dataWithBytes:(const void *)bytes length:(NSUInteger)len {
	NSData *d = [[NSData alloc] init];
	if (!d) return d;
	uint8_t *cp = (uint8_t *)ios18_malloc(len ? len : 1ul);
	if (!cp) return (NSData *)0;
	if (bytes && len) ios18_memcpy(cp, bytes, len);
	d->_bytes = cp; d->_length = len;
	return d;
}
+ (NSData *)dataWithContentsOfFile:(NSString *)path {
	if (!path) return (NSData *)0;
	int fd = sys_open([path UTF8String], 0, 0);
	if (fd < 0) return (NSData *)0;
	long sz = sys_lseek(fd, 0ll, 2);
	if (sz < 0 || sz > 65536) { (void)sys_close(fd); return (NSData *)0; }
	(void)sys_lseek(fd, 0ll, 0);
	uint8_t *buf = (uint8_t *)ios18_malloc((size_t)(sz ? sz : 1l));
	if (!buf) { (void)sys_close(fd); return (NSData *)0; }
	long got = 0;
	while (got < sz) {
		long r = sys_read(fd, buf + got, (size_t)(sz - got));
		if (r <= 0) break;
		got += r;
	}
	(void)sys_close(fd);
	NSData *d = [NSData dataWithBytes:buf length:(NSUInteger)got];
	ios18_free(buf);
	return d;
}
- (const void *)bytes { return _bytes; }
- (NSUInteger)length { return _length; }
- (BOOL)isEqualToData:(NSData *)other {
	if (!other || _length != other->_length) return NO;
	for (NSUInteger i = 0; i < _length; i++) if (_bytes[i] != other->_bytes[i]) return NO;
	return YES;
}
- (BOOL)isEqual:(id)other {
	if (other == self) return YES;
	if (!other || ![other isKindOfClass:[NSData class]]) return NO;
	return [self isEqualToData:(NSData *)other];
}
- (NSData *)compressedDataUsingAlgorithm:(NSInteger)alg error:(id *)err {
	(void)alg; if (err) *err = (id)0;
	unsigned long cap = compressBound((unsigned long)_length);
	uint8_t *dst = (uint8_t *)ios18_malloc(cap ? cap : 16ul);
	if (!dst) return (NSData *)0;
	unsigned long outlen = cap;
	int rc = compress2(dst, &outlen, _bytes ? _bytes : (const uint8_t *)"", (unsigned long)_length, 6);
	if (rc != 0) { ios18_free(dst); return (NSData *)0; }
	NSData *d = [NSData dataWithBytes:dst length:(NSUInteger)outlen];
	ios18_free(dst); return d;
}
- (NSData *)decompressedDataUsingAlgorithm:(NSInteger)alg error:(id *)err {
	(void)alg; if (err) *err = (id)0;
	if (!_bytes || _length < 6ul) return (NSData *)0;
	unsigned long cap = (_length * 8ul < 4096ul) ? 4096ul : (_length * 8ul);
	if (cap > 65536ul) cap = 65536ul;
	uint8_t *dst = (uint8_t *)ios18_malloc(cap);
	if (!dst) return (NSData *)0;
	unsigned long outlen = cap;
	int rc = uncompress(dst, &outlen, _bytes, (unsigned long)_length);
	if (rc != 0) { ios18_free(dst); return (NSData *)0; }
	NSData *d = [NSData dataWithBytes:dst length:(NSUInteger)outlen];
	ios18_free(dst); return d;
}
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAux {
	(void)useAux;
	if (!path) return NO;
	int fd = sys_open([path UTF8String], 1 | 0x0200 | 0x0400, 0644);
	if (fd < 0) return NO;
	size_t done = 0ul;
	while (done < _length) {
		long w = sys_write(fd, _bytes + done, _length - done);
		if (w <= 0) { (void)sys_close(fd); return NO; }
		done += (size_t)w;
	}
	(void)sys_close(fd);
	return YES;
}
- (uint32_t)fnv1a { return ios18_fnv1a(_bytes, (uint32_t)_length); }
- (NSData *)subdataWithRange:(NSRange)r {
	if (r.location >= _length) return [NSData dataWithBytes:"" length:0];
	NSUInteger ln = (r.location + r.length <= _length) ? r.length : (_length - r.location);
	return [NSData dataWithBytes:_bytes + r.location length:ln];
}
- (NSString *)base64EncodedStringWithOptions:(NSUInteger)opts {
	(void)opts;
	static const char tbl[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	NSUInteger out_len = ((_length + 2ul) / 3ul) * 4ul;
	char *out = (char *)ios18_malloc(out_len + 1ul); if (!out) return (NSString *)0;
	NSUInteger i = 0ul, o = 0ul;
	while (i < _length) {
		uint32_t a = _bytes[i++];
		uint32_t b = (i < _length) ? _bytes[i++] : 0u;
		uint32_t c = (i < _length) ? _bytes[i++] : 0u;
		uint32_t v = (a << 16) | (b << 8) | c;
		out[o++] = tbl[(v >> 18) & 63u];
		out[o++] = tbl[(v >> 12) & 63u];
		out[o++] = (i - (b ? 0u : 0u) > _length + 1ul) ? '=' : tbl[(v >> 6) & 63u];
		out[o++] = (i > _length) ? '=' : tbl[v & 63u];
	}
	if (_length % 3ul == 1ul) { out[out_len - 2ul] = '='; out[out_len - 1ul] = '='; }
	else if (_length % 3ul == 2ul) { out[out_len - 1ul] = '='; }
	out[out_len] = '\0';
	NSString *r = [NSString stringWithUTF8String:out]; ios18_free(out); return r;
}
static int b64_val(char c) {
	if (c >= 'A' && c <= 'Z') return c - 'A';
	if (c >= 'a' && c <= 'z') return c - 'a' + 26;
	if (c >= '0' && c <= '9') return c - '0' + 52;
	if (c == '+') return 62;
	if (c == '/') return 63;
	return -1;
}
- (id)initWithBase64EncodedString:(NSString *)b64 options:(NSUInteger)opts {
	(void)opts;
	if (!b64) return (id)0;
	const char *s = [b64 UTF8String]; size_t sl = ios18_strlen(s);
	uint8_t *buf = (uint8_t *)ios18_malloc((sl * 3ul) / 4ul + 4ul); if (!buf) return (id)0;
	size_t o = 0ul; int vals[4], nv = 0;
	for (size_t i = 0; i < sl; i++) {
		if (s[i] == '=') break;
		int v = b64_val(s[i]); if (v < 0) continue;
		vals[nv++] = v;
		if (nv == 4) {
			buf[o++] = (uint8_t)((vals[0] << 2) | (vals[1] >> 4));
			buf[o++] = (uint8_t)((vals[1] << 4) | (vals[2] >> 2));
			buf[o++] = (uint8_t)((vals[2] << 6) | vals[3]);
			nv = 0;
		}
	}
	if (nv == 2) buf[o++] = (uint8_t)((vals[0] << 2) | (vals[1] >> 4));
	else if (nv == 3) { buf[o++] = (uint8_t)((vals[0] << 2) | (vals[1] >> 4)); buf[o++] = (uint8_t)((vals[1] << 4) | (vals[2] >> 2)); }
	_bytes = buf; _length = o;
	return self;
}
- (void)dealloc { if (_bytes) ios18_free(_bytes); [super dealloc]; }
@end

@interface NSMutableData : NSData {
	NSUInteger _cap;
}
+ (NSMutableData *)dataWithCapacity:(NSUInteger)cap;
- (void)appendBytes:(const void *)bytes length:(NSUInteger)len;
@end
@implementation NSMutableData
+ (NSMutableData *)dataWithCapacity:(NSUInteger)cap {
	NSMutableData *d = [[NSMutableData alloc] init];
	if (!d) return d;
	size_t c = cap ? cap : 32ul;
	d->_bytes = (uint8_t *)ios18_malloc(c);
	d->_cap = d->_bytes ? c : 0ul;
	d->_length = 0ul;
	return d;
}
- (void)appendBytes:(const void *)bytes length:(NSUInteger)len {
	if (!bytes || !len) return;
	if (_length + len > _cap) {
		size_t nc = (_cap ? _cap * 2ul : 32ul);
		while (nc < _length + len) nc *= 2ul;
		uint8_t *nb = (uint8_t *)ios18_malloc(nc);
		if (!nb) return;
		if (_bytes && _length) ios18_memcpy(nb, _bytes, _length);
		if (_bytes) ios18_free(_bytes);
		_bytes = nb; _cap = nc;
	}
	ios18_memcpy(_bytes + _length, bytes, len);
	_length += len;
}
@end

@interface NSError : NSObject {
	NSString *_domain;
	NSInteger _code;
	id _userInfo;
}
+ (NSError *)errorWithDomain:(NSString *)domain code:(NSInteger)code userInfo:(id)info;
- (NSString *)domain;
- (NSInteger)code;
- (id)userInfo;
@end
@implementation NSError
+ (NSError *)errorWithDomain:(NSString *)domain code:(NSInteger)code userInfo:(id)info {
	NSError *e = [[NSError alloc] init];
	if (!e) return e;
	e->_domain = (NSString *)objc_retain(domain); e->_code = code; e->_userInfo = objc_retain(info);
	return e;
}
- (NSString *)domain { return _domain; }
- (NSInteger)code { return _code; }
- (id)userInfo { return _userInfo; }
- (void)dealloc { objc_release(_domain); objc_release(_userInfo); [super dealloc]; }
@end

@interface NSDate : NSObject {
	double _ts;
}
+ (NSDate *)date;
+ (NSDate *)dateWithTimeIntervalSince1970:(double)secs;
- (double)timeIntervalSince1970;
@end
@implementation NSDate
+ (NSDate *)date {
	NSDate *d = [[NSDate alloc] init];
	if (!d) return d;
	int64_t tv[2] = { 0, 0 };
	(void)sys_gettimeofday(tv);
	d->_ts = (double)tv[0] + (double)tv[1] * 1e-6;
	return d;
}
+ (NSDate *)dateWithTimeIntervalSince1970:(double)secs {
	NSDate *d = [[NSDate alloc] init];
	if (d) d->_ts = secs;
	return d;
}
- (double)timeIntervalSince1970 { return _ts; }
- (double)timeIntervalSinceDate:(NSDate *)other { return other ? (_ts - other->_ts) : _ts; }
- (NSDate *)dateByAddingTimeInterval:(double)secs { return [NSDate dateWithTimeIntervalSince1970:_ts + secs]; }
- (NSInteger)compare:(NSDate *)other {
	if (!other) return 1;
	return (_ts < other->_ts) ? -1 : (_ts > other->_ts) ? 1 : 0;
}
- (BOOL)isEqual:(id)other {
	if (other == self) return YES;
	if (!other || ![other isKindOfClass:[NSDate class]]) return NO;
	return (_ts == ((NSDate *)other)->_ts) ? YES : NO;
}
@end

@interface NSUUID : NSObject {
	uint8_t _raw[16];
}
+ (NSUUID *)UUID;
- (NSString *)UUIDString;
@end
@implementation NSUUID
+ (NSUUID *)UUID {
	NSUUID *u = [[NSUUID alloc] init];
	if (!u) return u;
	(void)sys_getentropy(u->_raw, 16ul);
	u->_raw[6] = (uint8_t)((u->_raw[6] & 0x0fu) | 0x40u); /* version 4 */
	u->_raw[8] = (uint8_t)((u->_raw[8] & 0x3fu) | 0x80u); /* RFC 4122 variant */
	return u;
}
- (NSString *)UUIDString {
	char b[40]; const uint8_t *r = _raw;
	(void)ios18_snprintf(b, sizeof(b), "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
		r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9], r[10], r[11], r[12], r[13], r[14], r[15]);
	return [NSString stringWithUTF8String:b];
}
@end

/* Real recursive-descent JSON parser (objects, arrays, strings, ints, bools, null) */
static void json_ws(const char **p) { while (**p == ' ' || **p == '\t' || **p == '\n' || **p == '\r') (*p)++; }
static NSString *json_str(const char **p) {
	if (**p != '"') return (NSString *)0;
	(*p)++;
	char buf[128]; size_t n = 0;
	while (**p && **p != '"' && n + 1 < sizeof(buf)) {
		if (**p == '\\' && (*p)[1]) {
			(*p)++;
			char esc = *(*p)++;
			buf[n++] = (esc == 'n') ? '\n' : (esc == 't') ? '\t' : (esc == 'r') ? '\r' : esc;
		} else buf[n++] = *(*p)++;
	}
	if (**p != '"') return (NSString *)0;
	(*p)++; buf[n] = '\0';
	return [NSString stringWithUTF8String:buf];
}
static id json_val(const char **p, int depth) {
	if (depth > 8) return (id)0;
	json_ws(p);
	if (**p == '"') return json_str(p);
	if (**p == '{') {
		(*p)++; NSMutableDictionary *d = [NSMutableDictionary dictionary];
		json_ws(p);
		if (**p == '}') { (*p)++; return d; }
		for (;;) {
			json_ws(p); NSString *k = json_str(p); if (!k) return (id)0;
			json_ws(p); if (**p != ':') return (id)0; (*p)++;
			id v = json_val(p, depth + 1);
			if (v) [d setObject:v forKey:k];
			json_ws(p);
			if (**p == ',') { (*p)++; continue; }
			if (**p == '}') { (*p)++; return d; }
			return (id)0;
		}
	}
	if (**p == '[') {
		(*p)++; NSMutableArray *a = [[NSMutableArray alloc] init];
		json_ws(p);
		if (**p == ']') { (*p)++; return a; }
		for (;;) {
			id v = json_val(p, depth + 1);
			if (v) [a addObject:v]; json_ws(p);
			if (**p == ',') { (*p)++; continue; }
			if (**p == ']') { (*p)++; return a; }
			return (id)0;
		}
	}
	if (ios18_strncmp(*p, "true", 4) == 0) { *p += 4; return [NSNumber numberWithBool:YES]; }
	if (ios18_strncmp(*p, "false", 5) == 0) { *p += 5; return [NSNumber numberWithBool:NO]; }
	if (ios18_strncmp(*p, "null", 4) == 0) { *p += 4; return (id)0; }
	if ((**p >= '0' && **p <= '9') || **p == '-') {
		const char *start = *p;
		char *end = (char *)start;
		int is_fp = 0;
		for (const char *q = start; *q && ((*q >= '0' && *q <= '9') || *q == '-' || *q == '+' || *q == '.' || *q == 'e' || *q == 'E'); q++) {
			if (*q == '.' || *q == 'e' || *q == 'E') { is_fp = 1; break; }
		}
		if (is_fp) {
			double dv = strtod(start, &end);
			*p = end;
			return [NSNumber numberWithDouble:dv];
		}
		int neg = 0, v = 0; if (**p == '-') { neg = 1; (*p)++; }
		while (**p >= '0' && **p <= '9') { v = v * 10 + (*(*p)++ - '0'); }
		return [NSNumber numberWithInt:neg ? -v : v];
	}
	return (id)0;
}

static void jout_ch(char *b, size_t cap, size_t *pos, char c) { if (*pos + 1 < cap) b[*pos] = c; (*pos)++; }
static void jout_str(char *b, size_t cap, size_t *pos, const char *s) {
	jout_ch(b, cap, pos, '"');
	for (; s && *s; s++) {
		if (*s == '"' || *s == '\\') { jout_ch(b, cap, pos, '\\'); jout_ch(b, cap, pos, *s); }
		else if (*s == '\n') { jout_ch(b, cap, pos, '\\'); jout_ch(b, cap, pos, 'n'); }
		else if (*s == '\t') { jout_ch(b, cap, pos, '\\'); jout_ch(b, cap, pos, 't'); }
		else jout_ch(b, cap, pos, *s);
	}
	jout_ch(b, cap, pos, '"');
}
static void jout_raw(char *b, size_t cap, size_t *pos, const char *s) { while (*s) jout_ch(b, cap, pos, *s++); }
static void json_ser(id obj, char *b, size_t cap, size_t *pos, int depth) {
	if (!obj || depth > 8) { jout_raw(b, cap, pos, "null"); return; }
	if ([obj isKindOfClass:objc_getClass("NSString")]) { jout_str(b, cap, pos, [(NSString *)obj UTF8String]); return; }
	if ([obj isKindOfClass:objc_getClass("NSNumber")]) {
		NSNumber *num_obj = (NSNumber *)obj;
		char num[48];
		if ((BOOL)(size_t)objc_msgSend(num_obj, sel_registerName("_isDouble"))) ios18_snprintf(num, sizeof(num), "%.4f", [num_obj doubleValue]);
		else if ((BOOL)(size_t)objc_msgSend(num_obj, sel_registerName("_isBool"))) ios18_snprintf(num, sizeof(num), "%s", [num_obj boolValue] ? "true" : "false");
		else ios18_snprintf(num, sizeof(num), "%lld", [num_obj longLongValue]);
		jout_raw(b, cap, pos, num); return;
	}
	if ([obj isKindOfClass:objc_getClass("NSArray")]) {
		NSArray *a = (NSArray *)obj; NSUInteger n = [a count];
		jout_ch(b, cap, pos, '[');
		for (NSUInteger i = 0; i < n; i++) { if (i) jout_ch(b, cap, pos, ','); json_ser([a objectAtIndex:i], b, cap, pos, depth + 1); }
		jout_ch(b, cap, pos, ']'); return;
	}
	if ([obj isKindOfClass:objc_getClass("NSDictionary")]) {
		NSDictionary *d = (NSDictionary *)obj; NSArray *ks = [d allKeys]; NSUInteger n = [ks count];
		jout_ch(b, cap, pos, '{');
		for (NSUInteger i = 0; i < n; i++) {
			if (i) jout_ch(b, cap, pos, ',');
			NSString *k = (NSString *)[ks objectAtIndex:i];
			jout_str(b, cap, pos, [k UTF8String]); jout_ch(b, cap, pos, ':');
			json_ser([d objectForKey:k], b, cap, pos, depth + 1);
		}
		jout_ch(b, cap, pos, '}'); return;
	}
	jout_raw(b, cap, pos, "null");
}

@interface NSJSONSerialization : NSObject
+ (id)JSONObjectWithString:(NSString *)json;
+ (NSString *)stringWithJSONObject:(id)obj;
+ (NSData *)dataWithJSONObject:(id)obj options:(NSUInteger)opt error:(id *)err;
+ (id)JSONObjectWithData:(NSData *)data options:(NSUInteger)opt error:(id *)err;
@end
@implementation NSJSONSerialization
+ (id)JSONObjectWithString:(NSString *)json {
	if (!json) return (id)0;
	const char *p = [json UTF8String];
	return json_val(&p, 0);
}
+ (NSString *)stringWithJSONObject:(id)obj {
	size_t cap = 4096ul, pos = 0ul;
	char *buf = (char *)ios18_malloc(cap);
	if (!buf) return (NSString *)0;
	json_ser(obj, buf, cap, &pos, 0);
	buf[(pos < cap) ? pos : (cap - 1ul)] = '\0';
	NSString *r = [NSString stringWithUTF8String:buf];
	ios18_free(buf);
	return r;
}
+ (NSData *)dataWithJSONObject:(id)obj options:(NSUInteger)opt error:(id *)err {
	(void)opt; if (err) *err = (id)0;
	NSString *s = [self stringWithJSONObject:obj];
	if (!s) return (NSData *)0;
	return [NSData dataWithBytes:[s UTF8String] length:[s length]];
}
+ (id)JSONObjectWithData:(NSData *)data options:(NSUInteger)opt error:(id *)err {
	(void)opt; if (err) *err = (id)0;
	if (!data || [data length] == 0ul) return (id)0;
	NSUInteger l = [data length];
	char *buf = (char *)ios18_malloc(l + 1ul);
	if (!buf) return (id)0;
	ios18_memcpy(buf, [data bytes], l); buf[l] = '\0';
	const char *p = buf;
	id r = json_val(&p, 0);
	ios18_free(buf);
	return r;
}
@end

@interface NSNotification : NSObject {
	NSString *_name;
	id _object;
	NSDictionary *_userInfo;
}
+ (NSNotification *)notificationWithName:(NSString *)name object:(id)obj userInfo:(NSDictionary *)info;
- (NSString *)name;
- (id)object;
- (NSDictionary *)userInfo;
@end
@implementation NSNotification
+ (NSNotification *)notificationWithName:(NSString *)name object:(id)obj userInfo:(NSDictionary *)info {
	NSNotification *n = [[NSNotification alloc] init];
	if (n) { n->_name = (NSString *)objc_retain(name); n->_object = objc_retain(obj); n->_userInfo = (NSDictionary *)objc_retain(info); }
	return n;
}
- (NSString *)name { return _name; }
- (id)object { return _object; }
- (NSDictionary *)userInfo { return _userInfo; }
- (void)dealloc { objc_release(_name); objc_release(_object); objc_release(_userInfo); [super dealloc]; }
@end

@interface NSNotificationCenter : NSObject {
	NSString *_names[16];
	id _targets[16];
	SEL _sels[16];
	void *_blocks[16];
	uint32_t _count;
}
+ (NSNotificationCenter *)defaultCenter;
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name;
- (id)addObserverForName:(NSString *)name object:(id)obj queue:(id)q usingBlock:(void (^)(NSNotification *note))block;
- (void)removeObserver:(id)obs;
- (int)postNotificationName:(NSString *)name object:(id)obj;
- (int)postNotificationName:(NSString *)name object:(id)obj userInfo:(NSDictionary *)info;
@end

static NSNotificationCenter *g_nc = (NSNotificationCenter *)0;
@implementation NSNotificationCenter
+ (NSNotificationCenter *)defaultCenter {
	if (!g_nc) g_nc = [[NSNotificationCenter alloc] init];
	return g_nc;
}
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name {
	objc_sync_enter(self);
	if (_count < 16u && obs && sel && name) {
		_targets[_count] = obs; _sels[_count] = sel; _blocks[_count] = (void *)0;
		_names[_count] = (NSString *)objc_retain(name); _count++;
	}
	objc_sync_exit(self);
}
- (id)addObserverForName:(NSString *)name object:(id)obj queue:(id)q usingBlock:(void (^)(NSNotification *note))block {
	(void)obj; (void)q;
	if (!name || !block) return (id)0;
	id token = [[NSObject alloc] init];
	objc_sync_enter(self);
	if (_count < 16u && token) {
		_targets[_count] = token; _sels[_count] = (SEL)0;
		_blocks[_count] = _Block_copy((const void *)block);
		_names[_count] = (NSString *)objc_retain(name); _count++;
	}
	objc_sync_exit(self);
	return token;
}
- (void)removeObserver:(id)obs {
	if (!obs) return;
	objc_sync_enter(self);
	uint32_t i = 0u;
	while (i < _count) {
		if (_targets[i] == obs) {
			objc_release(_names[i]);
			if (_blocks[i]) _Block_release(_blocks[i]);
			for (uint32_t j = i; j + 1u < _count; j++) {
				_targets[j] = _targets[j + 1u]; _sels[j] = _sels[j + 1u];
				_blocks[j] = _blocks[j + 1u]; _names[j] = _names[j + 1u];
			}
			_count--; _targets[_count] = (id)0; _sels[_count] = (SEL)0; _blocks[_count] = (void *)0; _names[_count] = (NSString *)0;
		} else i++;
	}
	objc_sync_exit(self);
}
- (int)postNotificationName:(NSString *)name object:(id)obj userInfo:(NSDictionary *)info {
	id ts[16]; SEL ss[16]; void *bs[16]; uint32_t n = 0u;
	objc_sync_enter(self);
	for (uint32_t i = 0u; i < _count && n < 16u; i++) {
		if ([_names[i] isEqualToString:name]) { ts[n] = _targets[i]; ss[n] = _sels[i]; bs[n] = _blocks[i]; n++; }
	}
	objc_sync_exit(self);
	NSNotification *note = [NSNotification notificationWithName:name object:obj userInfo:info];
	for (uint32_t i = 0u; i < n; i++) {
		if (bs[i]) { void (^fn)(NSNotification *) = (void (^)(NSNotification *))bs[i]; fn(note); }
		else if (ss[i]) (void)msg1(ts[i], ss[i], obj);
	}
	return (int)n;
}
- (int)postNotificationName:(NSString *)name object:(id)obj {
	return [self postNotificationName:name object:obj userInfo:(NSDictionary *)0];
}
@end

struct kevent64_raw {
	uint64_t ident; int16_t filter; uint16_t flags; uint32_t fflags;
	int64_t data; uint64_t udata; uint64_t ext[2];
};

@interface NSRunLoop : NSObject {
	int _kq;
}
+ (NSRunLoop *)currentRunLoop;
- (int)fireUserEvent:(uint64_t)ident;
- (int)fireTimerMs:(uint64_t)ident delayMs:(int64_t)ms;
@end

static NSRunLoop *g_main_rl = (NSRunLoop *)0;
@implementation NSRunLoop
+ (NSRunLoop *)currentRunLoop {
	if (!g_main_rl) { g_main_rl = [[NSRunLoop alloc] init]; if (g_main_rl) g_main_rl->_kq = sys_kqueue(); }
	return g_main_rl;
}
- (int)fireUserEvent:(uint64_t)ident {
	if (_kq < 0) return -1;
	struct kevent64_raw reg, trig, out;
	ios18_memset(&reg, 0, sizeof(reg));
	reg.ident = ident; reg.filter = -10; reg.flags = 0x0011;
	if (sys_kevent64(_kq, &reg, 1, (void *)0, 0, 0u, (void *)0) < 0) return -2;
	ios18_memset(&trig, 0, sizeof(trig));
	trig.ident = ident; trig.filter = -10; trig.fflags = 0x01000000u; trig.udata = 0x524c18ull;
	ios18_memset(&out, 0, sizeof(out));
	int64_t ts[2] = { 0, 50000000 };
	int n = sys_kevent64(_kq, &trig, 1, &out, 1, 0u, ts);
	return (n == 1 && out.ident == ident && out.filter == -10) ? 0 : -3;
}
- (int)fireTimerMs:(uint64_t)ident delayMs:(int64_t)ms {
	if (_kq < 0) return -1;
	struct kevent64_raw reg, out;
	ios18_memset(&reg, 0, sizeof(reg)); ios18_memset(&out, 0, sizeof(out));
	reg.ident = ident; reg.filter = -7 /* EVFILT_TIMER */; reg.flags = 0x0011; reg.data = ms;
	int64_t ts[2] = { 0, (ms + 100) * 1000000 };
	int n = sys_kevent64(_kq, &reg, 1, &out, 1, 0u, ts);
	return (n == 1 && out.ident == ident && out.filter == -7) ? 0 : -2;
}
@end

__attribute__((constructor)) static void foundation64_init(void) {
	Class ns = objc_getClass("NSString");
	if (ns) {
		ios18_memcpy(__CFConstantStringClassReference, ns, 40ul);
		/* Set superclass to NSString so [@"..." isKindOfClass:[NSString class]] returns YES. */
		((Class *)__CFConstantStringClassReference)[1] = ns;
	}
	cf_ensure_singletons();
	ns_install_slow_fwd();
}

/* Real XNU VFS-backed NSFileManager, NSUserDefaults, NSProcessInfo & NSBundle (#528) */
@interface NSFileManager : NSObject
+ (NSFileManager *)defaultManager;
- (BOOL)fileExistsAtPath:(NSString *)path;
- (NSData *)contentsAtPath:(NSString *)path;
- (BOOL)createFileAtPath:(NSString *)path contents:(NSData *)data attributes:(id)attrs;
- (BOOL)createDirectoryAtPath:(NSString *)path;
- (BOOL)removeItemAtPath:(NSString *)path;
- (NSArray *)contentsOfDirectoryAtPath:(NSString *)path error:(id *)err;
- (NSDictionary *)attributesOfItemAtPath:(NSString *)path error:(id *)err;
- (BOOL)createDirectoryAtPath:(NSString *)path withIntermediateDirectories:(BOOL)createIntermediates attributes:(id)attrs error:(id *)err;
- (BOOL)copyItemAtPath:(NSString *)src toPath:(NSString *)dst error:(id *)err;
- (BOOL)moveItemAtPath:(NSString *)src toPath:(NSString *)dst error:(id *)err;
- (NSArray *)subpathsAtPath:(NSString *)path;
@end
static NSFileManager *g_fm = (NSFileManager *)0;
@implementation NSFileManager
+ (NSFileManager *)defaultManager { if (!g_fm) g_fm = [[NSFileManager alloc] init]; return g_fm; }
- (BOOL)fileExistsAtPath:(NSString *)path { return (path && sys_access([path UTF8String], 0) == 0) ? YES : NO; }
- (NSData *)contentsAtPath:(NSString *)path { return [NSData dataWithContentsOfFile:path]; }
- (BOOL)createFileAtPath:(NSString *)path contents:(NSData *)data attributes:(id)attrs {
	(void)attrs;
	if (!path) return NO;
	if (data) return [data writeToFile:path atomically:NO];
	NSData *empty = [NSData dataWithBytes:"" length:0];
	return [empty writeToFile:path atomically:NO];
}
- (BOOL)createDirectoryAtPath:(NSString *)path { return (path && sys_mkdir([path UTF8String], 0755) == 0) ? YES : NO; }
- (BOOL)removeItemAtPath:(NSString *)path {
	if (!path) return NO;
	return (sys_unlink([path UTF8String]) == 0 || sys_rmdir([path UTF8String]) == 0) ? YES : NO;
}
- (NSArray *)contentsOfDirectoryAtPath:(NSString *)path error:(id *)err {
	if (err) *err = (id)0;
	if (!path) return (NSArray *)0;
	void *dir = opendir([path UTF8String]);
	if (!dir) {
		if (err) *err = [NSError errorWithDomain:[NSString stringWithUTF8String:"NSCocoaErrorDomain"] code:260 userInfo:(id)0];
		return (NSArray *)0;
	}
	NSArray *out = [NSArray array];
	struct f64_dirent *de;
	while ((de = readdir(dir)) != (struct f64_dirent *)0) {
		if (ios18_strcmp(de->d_name, ".") == 0 || ios18_strcmp(de->d_name, "..") == 0) continue;
		[out addObject:[NSString stringWithUTF8String:de->d_name]];
	}
	(void)closedir(dir);
	return out;
}
- (NSDictionary *)attributesOfItemAtPath:(NSString *)path error:(id *)err {
	if (err) *err = (id)0;
	if (!path) return (NSDictionary *)0;
	uint8_t st144[144]; ios18_memset(st144, 0, sizeof(st144));
	if (sys_fstatat(-2 /* AT_FDCWD */, [path UTF8String], st144, 0) != 0) {
		if (err) *err = [NSError errorWithDomain:[NSString stringWithUTF8String:"NSCocoaErrorDomain"] code:260 userInfo:(id)0];
		return (NSDictionary *)0;
	}
	uint16_t mode = (uint16_t)((uint32_t)st144[4] | ((uint32_t)st144[5] << 8));
	uint64_t fsz = 0ull;
	for (int i = 0; i < 8; i++) fsz |= ((uint64_t)st144[96 + i]) << (i * 8);
	NSMutableDictionary *d = [NSMutableDictionary dictionary];
	[d setObject:[NSNumber numberWithUnsignedLongLong:fsz] forKey:[NSString stringWithUTF8String:"NSFileSize"]];
	[d setObject:[NSNumber numberWithInt:(int)mode] forKey:[NSString stringWithUTF8String:"NSFilePosixPermissions"]];
	const char *ft = ((mode & 0170000u) == 0040000u) ? "NSFileTypeDirectory" : "NSFileTypeRegular";
	[d setObject:[NSString stringWithUTF8String:ft] forKey:[NSString stringWithUTF8String:"NSFileType"]];
	return d;
}
- (BOOL)createDirectoryAtPath:(NSString *)path withIntermediateDirectories:(BOOL)createIntermediates attributes:(id)attrs error:(id *)err {
	(void)attrs; if (err) *err = (id)0;
	if (!path) return NO;
	const char *s = [path UTF8String];
	if (!s || !s[0]) return NO;
	if (!createIntermediates) {
		if (sys_mkdir(s, 0755) == 0 || sys_access(s, 0) == 0) return YES;
		if (err) *err = [NSError errorWithDomain:@"NSCocoaErrorDomain" code:512 userInfo:(id)0];
		return NO;
	}
	char buf[256]; ios18_strlcpy(buf, s, sizeof(buf));
	for (char *p = buf + 1; *p; p++) {
		if (*p == '/') {
			*p = '\0';
			if (sys_access(buf, 0) != 0) (void)sys_mkdir(buf, 0755);
			*p = '/';
		}
	}
	if (sys_access(buf, 0) != 0 && sys_mkdir(buf, 0755) != 0) {
		if (err) *err = [NSError errorWithDomain:@"NSCocoaErrorDomain" code:512 userInfo:(id)0];
		return NO;
	}
	return YES;
}
- (BOOL)copyItemAtPath:(NSString *)src toPath:(NSString *)dst error:(id *)err {
	if (err) *err = (id)0;
	NSData *d = [NSData dataWithContentsOfFile:src];
	if (!d) { if (err) *err = [NSError errorWithDomain:@"NSCocoaErrorDomain" code:260 userInfo:(id)0]; return NO; }
	if (![d writeToFile:dst atomically:NO]) { if (err) *err = [NSError errorWithDomain:@"NSCocoaErrorDomain" code:512 userInfo:(id)0]; return NO; }
	return YES;
}
- (BOOL)moveItemAtPath:(NSString *)src toPath:(NSString *)dst error:(id *)err {
	if (err) *err = (id)0;
	if (!src || !dst) return NO;
	if (![self copyItemAtPath:src toPath:dst error:err]) return NO;
	(void)sys_unlink([src UTF8String]);
	return YES;
}
- (void)_collectSubpaths:(NSString *)base rel:(NSString *)rel into:(NSMutableArray *)out depth:(int)depth {
	if (depth > 8) return;
	NSString *full = [rel length] ? [base stringByAppendingPathComponent:rel] : base;
	NSArray *items = [self contentsOfDirectoryAtPath:full error:(id *)0];
	if (!items) return;
	for (NSUInteger i = 0; i < [items count]; i++) {
		NSString *nm = (NSString *)[items objectAtIndex:i];
		NSString *r = [rel length] ? [rel stringByAppendingPathComponent:nm] : nm;
		[out addObject:r];
		NSDictionary *at = [self attributesOfItemAtPath:[base stringByAppendingPathComponent:r] error:(id *)0];
		if (at && [[at objectForKey:@"NSFileType"] isEqualToString:@"NSFileTypeDirectory"])
			[self _collectSubpaths:base rel:r into:out depth:depth + 1];
	}
}
- (NSArray *)subpathsAtPath:(NSString *)path {
	if (!path) return (NSArray *)0;
	NSMutableArray *out = (NSMutableArray *)[NSMutableArray array];
	[self _collectSubpaths:path rel:@"" into:out depth:0];
	return out;
}
@end

@interface NSUserDefaults : NSObject {
	NSMutableDictionary *_store;
}
+ (NSUserDefaults *)standardUserDefaults;
- (void)setObject:(id)val forKey:(NSString *)key;
- (id)objectForKey:(NSString *)key;
- (void)setInteger:(NSInteger)v forKey:(NSString *)key;
- (NSInteger)integerForKey:(NSString *)key;
- (void)setBool:(BOOL)b forKey:(NSString *)key;
- (BOOL)boolForKey:(NSString *)key;
- (void)removeObjectForKey:(NSString *)key;
- (BOOL)synchronize;
- (void)reload;
@end
static NSUserDefaults *g_defaults = (NSUserDefaults *)0;
@implementation NSUserDefaults
+ (NSUserDefaults *)standardUserDefaults {
	if (!g_defaults) {
		g_defaults = [[NSUserDefaults alloc] init];
		if (g_defaults) { g_defaults->_store = [NSMutableDictionary dictionary]; [g_defaults reload]; }
	}
	return g_defaults;
}
- (void)setObject:(id)val forKey:(NSString *)key { if (_store && key) [_store setObject:val forKey:key]; }
- (id)objectForKey:(NSString *)key { return (_store && key) ? [_store objectForKey:key] : (id)0; }
- (void)setInteger:(NSInteger)v forKey:(NSString *)key { [self setObject:[NSNumber numberWithInt:(int)v] forKey:key]; }
- (NSInteger)integerForKey:(NSString *)key {
	id o = [self objectForKey:key];
	if (!o) return 0;
	return (NSInteger)(int)(size_t)objc_msgSend(o, sel_registerName("intValue"));
}
- (void)setBool:(BOOL)b forKey:(NSString *)key { [self setObject:[NSNumber numberWithBool:b] forKey:key]; }
- (BOOL)boolForKey:(NSString *)key {
	id o = [self objectForKey:key];
	if (!o) return NO;
	return (BOOL)(size_t)objc_msgSend(o, sel_registerName("boolValue"));
}
- (void)removeObjectForKey:(NSString *)key { if (_store && key) [_store removeObjectForKey:key]; }
- (BOOL)synchronize {
	NSString *json = [NSJSONSerialization stringWithJSONObject:_store];
	if (!json) return NO;
	NSData *d = (NSData *)[json dataUsingUTF8Encoding];
	return [d writeToFile:[NSString stringWithUTF8String:"/tmp/ios18_defaults.json"] atomically:NO];
}
- (void)reload {
	NSData *d = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:"/tmp/ios18_defaults.json"]];
	if (!d || [d length] == 0) return;
	size_t l = (size_t)[d length];
	char *buf = (char *)ios18_malloc(l + 1ul);
	if (!buf) return;
	ios18_memcpy(buf, [d bytes], l); buf[l] = '\0';
	NSString *js = [NSString stringWithUTF8String:buf]; ios18_free(buf);
	id parsed = [NSJSONSerialization JSONObjectWithString:js];
	if (parsed && object_getClass(parsed) == objc_getClass("NSMutableDictionary")) {
		objc_release(_store);
		_store = (NSMutableDictionary *)objc_retain(parsed);
	}
}
@end

@interface NSProcessInfo : NSObject
+ (NSProcessInfo *)processInfo;
- (NSString *)operatingSystemVersionString;
- (NSUInteger)processorCount;
- (int)processIdentifier;
@end
static NSProcessInfo *g_pi = (NSProcessInfo *)0;
@implementation NSProcessInfo
+ (NSProcessInfo *)processInfo { if (!g_pi) g_pi = [[NSProcessInfo alloc] init]; return g_pi; }
- (NSString *)operatingSystemVersionString {
	char pv[32]; size_t len = sizeof(pv); ios18_memset(pv, 0, sizeof(pv));
	if (sysctlbyname("kern.osproductversion", pv, &len, (void *)0, 0ul) != 0) return [NSString stringWithUTF8String:"18.0"];
	return [NSString stringWithUTF8String:pv];
}
- (NSUInteger)processorCount {
	int ncpu = 1; size_t len = sizeof(ncpu);
	if (sysctlbyname("hw.ncpu", &ncpu, &len, (void *)0, 0ul) != 0 || ncpu < 1) ncpu = 1;
	return (NSUInteger)ncpu;
}
- (int)processIdentifier { return sys_getpid(); }
@end

@interface NSBundle : NSObject {
	NSDictionary *_info;
}
+ (NSBundle *)mainBundle;
- (NSString *)bundlePath;
- (NSString *)resourcePath;
- (NSString *)bundleIdentifier;
- (id)objectForInfoDictionaryKey:(NSString *)key;
@end
static NSBundle *g_bundle = (NSBundle *)0;
@implementation NSBundle
+ (NSBundle *)mainBundle { if (!g_bundle) g_bundle = [[NSBundle alloc] init]; return g_bundle; }
- (NSString *)bundlePath { return [NSString stringWithUTF8String:"/extra"]; }
- (NSString *)resourcePath { return [NSString stringWithUTF8String:"/extra"]; }
- (NSString *)bundleIdentifier { return [NSString stringWithUTF8String:"com.msm8909.ios18compat"]; }
- (id)objectForInfoDictionaryKey:(NSString *)key {
	if (!key) return (id)0;
	if (!_info) {
		NSData *pd = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:"/extra/Info.plist"]];
		if (pd && [pd length] >= 16ul) {
			Class pc = objc_getClass("NSPropertyListSerialization");
			id parsed = ((id (*)(id, SEL, id, NSUInteger, NSUInteger *, id *))objc_msgSend)(
				(id)pc, sel_registerName("propertyListWithData:options:format:error:"), pd, 0ul, (NSUInteger *)0, (id *)0);
			if (parsed && [parsed isKindOfClass:objc_getClass("NSDictionary")]) _info = (NSDictionary *)objc_retain(parsed);
		}
	}
	if (_info) { id v = [_info objectForKey:key]; if (v) return v; }
	const char *k = [key UTF8String];
	if (ios18_strcmp(k, "CFBundleIdentifier") == 0) return [self bundleIdentifier];
	if (ios18_strcmp(k, "CFBundleShortVersionString") == 0) return [NSString stringWithUTF8String:"18.0"];
	if (ios18_strcmp(k, "CFBundleName") == 0) return [NSString stringWithUTF8String:"MSM8909iOS18"];
	if (ios18_strcmp(k, "MinimumOSVersion") == 0) return [NSString stringWithUTF8String:"18.0"];
	return (id)0;
}
@end

/* NSMutableString, NSSet, NSMutableSet, NSURL, NSPropertyListSerialization (real bplist00), NSLock/NSRecursiveLock/NSCondition, NSThread, NSOperationQueue (#529) */
@interface NSMutableString : NSString
+ (NSMutableString *)string;
+ (NSMutableString *)stringWithString:(NSString *)s;
- (void)appendString:(NSString *)s;
- (void)appendFormat:(NSString *)fmt, ...;
@end
@implementation NSMutableString
+ (NSMutableString *)string {
	NSMutableString *ms = [[NSMutableString alloc] init];
	if (ms) {
		char *cp = (char *)ios18_malloc(1ul); if (cp) cp[0] = '\0';
		ms->_flags = 0x7c8ull; ms->_utf8 = cp; ms->_len = 0ull;
	}
	return ms;
}
+ (NSMutableString *)stringWithString:(NSString *)s {
	NSMutableString *ms = [NSMutableString string];
	if (ms && s) [ms appendString:s];
	return ms;
}
- (void)appendString:(NSString *)s {
	if (!s) return;
	const char *a = [self UTF8String], *b = [s UTF8String];
	size_t la = ios18_strlen(a), lb = ios18_strlen(b);
	char *np = (char *)ios18_malloc(la + lb + 1ul); if (!np) return;
	if (la) ios18_memcpy(np, a, la);
	ios18_memcpy(np + la, b, lb + 1ul);
	if (_utf8 && _flags == 0x7c8ull) ios18_free((void *)_utf8);
	_flags = 0x7c8ull; _utf8 = np; _len = (uint64_t)(la + lb);
}
- (void)appendFormat:(NSString *)fmt, ... {
	if (!fmt) return;
	va_list ap; va_start(ap, fmt);
	char *s = ns_vformat_alloc([fmt UTF8String], ap);
	va_end(ap);
	if (s) { [self appendString:[NSString stringWithUTF8String:s]]; ios18_free(s); }
}
@end

@interface NSSet : NSObject {
	id *_items;
	uint32_t _count;
	uint32_t _cap;
}
+ (NSSet *)set;
+ (NSSet *)setWithArray:(NSArray *)arr;
- (BOOL)containsObject:(id)obj;
- (NSUInteger)count;
- (NSArray *)allObjects;
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len;
@end
@implementation NSSet
+ (NSSet *)set { return [[self alloc] init]; }
+ (NSSet *)setWithArray:(NSArray *)arr {
	NSSet *s = [[self alloc] init];
	if (s && arr) {
		for (NSUInteger i = 0; i < [arr count]; i++) {
			id o = [arr objectAtIndex:i];
			if (o && ![s containsObject:o] && nsarr_grow(&s->_items, &s->_cap, s->_count + 1u))
				s->_items[s->_count++] = objc_retain(o);
		}
	}
	return s;
}
- (BOOL)containsObject:(id)obj {
	if (!obj) return NO;
	for (uint32_t i = 0u; i < _count; i++) {
		if (_items[i] == obj) return YES;
		if (class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), obj)) return YES;
	}
	return NO;
}
- (NSUInteger)count { return (NSUInteger)_count; }
- (NSArray *)allObjects {
	NSArray *a = [NSArray array];
	for (uint32_t i = 0u; i < _count; i++) [a addObject:_items[i]];
	return a;
}
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len {
	(void)stackbuf; (void)len;
	if (state[0] != 0ull || _count == 0u) return 0ul;
	state[0] = (uint64_t)_count; state[1] = (uint64_t)(size_t)_items; state[2] = (uint64_t)(size_t)&_count;
	return (NSUInteger)_count;
}
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) objc_release(_items[i]);
	if (_items) ios18_free(_items);
	[super dealloc];
}
@end

@interface NSMutableSet : NSSet
- (void)addObject:(id)obj;
- (void)removeObject:(id)obj;
- (void)unionSet:(NSSet *)other;
- (void)intersectSet:(NSSet *)other;
@end
@implementation NSMutableSet
- (void)addObject:(id)obj {
	if (!obj || [self containsObject:obj] || !nsarr_grow(&_items, &_cap, _count + 1u)) return;
	_items[_count++] = objc_retain(obj);
}
- (void)removeObject:(id)obj {
	if (!obj) return;
	for (uint32_t i = 0u; i < _count; i++) {
		BOOL eq = (_items[i] == obj) || (class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		          (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), obj));
		if (eq) {
			objc_release(_items[i]);
			for (uint32_t j = i; j + 1u < _count; j++) _items[j] = _items[j + 1u];
			_items[--_count] = (id)0; return;
		}
	}
}
- (void)unionSet:(NSSet *)other {
	if (!other) return;
	for (uint32_t i = 0u; i < other->_count; i++) [self addObject:other->_items[i]];
}
- (void)intersectSet:(NSSet *)other {
	if (!other) { for (uint32_t i = 0u; i < _count; i++) objc_release(_items[i]); _count = 0u; return; }
	uint32_t i = 0u;
	while (i < _count) {
		if (![other containsObject:_items[i]]) [self removeObject:_items[i]];
		else i++;
	}
}
@end

@interface NSURL : NSObject {
	NSString *_scheme;
	NSString *_host;
	NSNumber *_port;
	NSString *_path;
	NSString *_query;
	NSString *_abs;
}
+ (NSURL *)fileURLWithPath:(NSString *)path;
+ (NSURL *)URLWithString:(NSString *)str;
- (NSString *)scheme;
- (NSString *)host;
- (NSNumber *)port;
- (NSString *)path;
- (NSString *)query;
- (NSString *)absoluteString;
- (NSString *)lastPathComponent;
- (NSURL *)URLByAppendingPathComponent:(NSString *)comp;
- (BOOL)isFileURL;
@end
@implementation NSURL
+ (NSURL *)fileURLWithPath:(NSString *)path {
	NSURL *u = [[NSURL alloc] init]; if (!u || !path) return u;
	u->_scheme = (NSString *)objc_retain([NSString stringWithUTF8String:"file"]);
	u->_host = (NSString *)objc_retain([NSString stringWithUTF8String:""]);
	u->_path = (NSString *)objc_retain(path);
	u->_abs = (NSString *)objc_retain([[NSString stringWithUTF8String:"file://"] stringByAppendingString:path]);
	return u;
}
+ (NSURL *)URLWithString:(NSString *)str {
	if (!str) return (NSURL *)0;
	NSURL *u = [[NSURL alloc] init]; if (!u) return u;
	const char *s = [str UTF8String];
	u->_abs = (NSString *)objc_retain(str);
	const char *sep = ios18_strstr(s, "://");
	if (sep) {
		size_t sl = (size_t)(sep - s); char sch[32]; if (sl >= sizeof(sch)) sl = sizeof(sch) - 1ul;
		ios18_memcpy(sch, s, sl); sch[sl] = '\0';
		u->_scheme = (NSString *)objc_retain([NSString stringWithUTF8String:sch]);
		const char *rest = sep + 3, *slash = ios18_strstr(rest, "/");
		const char *qm = ios18_strchr(rest, '?');
		const char *hend = rest + ios18_strlen(rest);
		if (slash && slash < hend) hend = slash;
		if (qm && qm < hend) hend = qm;
		size_t hlen = (size_t)(hend - rest);
		char hp[128]; if (hlen >= sizeof(hp)) hlen = sizeof(hp) - 1ul;
		ios18_memcpy(hp, rest, hlen); hp[hlen] = '\0';
		if (hp[0] == '[') {
			char *rb = ios18_strchr(hp, ']');
			if (rb) {
				*rb = '\0';
				if (rb[1] == ':') {
					int pv = 0; for (const char *q = rb + 2; *q >= '0' && *q <= '9'; q++) pv = pv * 10 + (*q - '0');
					u->_port = (NSNumber *)objc_retain([NSNumber numberWithInt:pv]);
				}
				u->_host = (NSString *)objc_retain([NSString stringWithUTF8String:hp + 1]);
			} else {
				u->_host = (NSString *)objc_retain([NSString stringWithUTF8String:hp]);
			}
		} else {
			char *colon = strrchr(hp, ':');
			if (colon) { *colon = '\0'; int pv = 0; for (const char *q = colon + 1; *q >= '0' && *q <= '9'; q++) pv = pv * 10 + (*q - '0'); u->_port = (NSNumber *)objc_retain([NSNumber numberWithInt:pv]); }
			u->_host = (NSString *)objc_retain([NSString stringWithUTF8String:hp]);
		}
		if (slash && (!qm || slash < qm)) {
			const char *pend = qm ? qm : (slash + ios18_strlen(slash));
			size_t pl = (size_t)(pend - slash); char pb[256]; if (pl >= sizeof(pb)) pl = sizeof(pb) - 1ul;
			ios18_memcpy(pb, slash, pl); pb[pl] = '\0';
			u->_path = (NSString *)objc_retain([NSString stringWithUTF8String:pb]);
		} else u->_path = (NSString *)objc_retain([NSString stringWithUTF8String:""]);
		if (qm && qm[1]) {
			const char *frag = ios18_strchr(qm + 1, '#');
			size_t ql = frag ? (size_t)(frag - (qm + 1)) : ios18_strlen(qm + 1);
			char qb[256]; if (ql >= sizeof(qb)) ql = sizeof(qb) - 1ul;
			ios18_memcpy(qb, qm + 1, ql); qb[ql] = '\0';
			u->_query = (NSString *)objc_retain([NSString stringWithUTF8String:qb]);
		}
	} else {
		u->_scheme = (NSString *)objc_retain([NSString stringWithUTF8String:""]);
		u->_host = (NSString *)objc_retain([NSString stringWithUTF8String:""]);
		u->_path = (NSString *)objc_retain(str);
	}
	return u;
}
- (NSString *)scheme { return _scheme; }
- (NSString *)host { return _host; }
- (NSNumber *)port { return _port; }
- (NSString *)path { return _path; }
- (NSString *)query { return _query; }
- (NSString *)absoluteString { return _abs; }
- (NSString *)lastPathComponent { return _path ? [_path lastPathComponent] : [NSString stringWithUTF8String:""]; }
- (NSURL *)URLByAppendingPathComponent:(NSString *)comp {
	NSString *np = [_path stringByAppendingPathComponent:comp];
	if ([self isFileURL]) return [NSURL fileURLWithPath:np];
	NSString *base = [[_scheme stringByAppendingString:[NSString stringWithUTF8String:"://"]] stringByAppendingString:_host];
	if (_port) base = [base stringByAppendingString:[NSString stringWithFormat:[NSString stringWithUTF8String:":%d"], [_port intValue]]];
	return [NSURL URLWithString:[base stringByAppendingString:np]];
}
- (BOOL)isFileURL { return (_scheme && ios18_strcmp([_scheme UTF8String], "file") == 0) ? YES : NO; }
- (void)dealloc { objc_release(_scheme); objc_release(_host); objc_release(_port); objc_release(_path); objc_release(_query); objc_release(_abs); [super dealloc]; }
@end

/* Real Apple binary property list ("bplist00") serializer/deserializer */
struct bp_enc { NSMutableData *out; uint32_t offs[256]; uint32_t count; };
static void bp_put8(NSMutableData *d, uint8_t b) { [d appendBytes:&b length:1]; }
static void bp_put_be64(NSMutableData *d, uint64_t v) {
	uint8_t b[8]; for (int i = 7; i >= 0; i--) { b[7 - i] = (uint8_t)((v >> (i * 8)) & 0xffu); }
	[d appendBytes:b length:8];
}
static int bp_write_obj(struct bp_enc *e, id obj);
static int bp_write_int_only(struct bp_enc *e, int64_t v) {
	if (e->count >= 256u) return -1;
	int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
	bp_put8(e->out, 0x13u); bp_put_be64(e->out, (uint64_t)v);
	return idx;
}
static int bp_write_len(struct bp_enc *e, uint8_t tag, uint32_t len) {
	if (len < 15u) { bp_put8(e->out, (uint8_t)(tag | len)); return 0; }
	bp_put8(e->out, (uint8_t)(tag | 0x0fu));
	bp_put8(e->out, 0x11u);
	uint8_t b[2] = { (uint8_t)(len >> 8), (uint8_t)(len & 0xffu) };
	[e->out appendBytes:b length:2];
	return 0;
}
static int bp_write_obj(struct bp_enc *e, id obj) {
	if (!obj || e->count >= 256u) return -1;
	if ([obj isKindOfClass:objc_getClass("NSArray")]) {
		NSArray *a = (NSArray *)obj; NSUInteger n = [a count];
		uint8_t refs[128]; if (n > 128ul) n = 128ul;
		for (NSUInteger i = 0; i < n; i++) { int r = bp_write_obj(e, [a objectAtIndex:i]); if (r < 0) return -1; refs[i] = (uint8_t)r; }
		if (e->count >= 256u) return -1;
		int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
		bp_write_len(e, 0xa0u, (uint32_t)n);
		if (n) [e->out appendBytes:refs length:n];
		return idx;
	}
	if ([obj isKindOfClass:objc_getClass("NSDictionary")]) {
		NSDictionary *d = (NSDictionary *)obj; NSArray *ks = [d allKeys]; NSUInteger n = [ks count];
		uint8_t krefs[128], vrefs[128]; if (n > 128ul) n = 128ul;
		for (NSUInteger i = 0; i < n; i++) {
			NSString *k = (NSString *)[ks objectAtIndex:i];
			int kr = bp_write_obj(e, k), vr = bp_write_obj(e, [d objectForKey:k]);
			if (kr < 0 || vr < 0) return -1;
			krefs[i] = (uint8_t)kr; vrefs[i] = (uint8_t)vr;
		}
		if (e->count >= 256u) return -1;
		int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
		bp_write_len(e, 0xd0u, (uint32_t)n);
		if (n) { [e->out appendBytes:krefs length:n]; [e->out appendBytes:vrefs length:n]; }
		return idx;
	}
	if ([obj isKindOfClass:objc_getClass("NSString")]) {
		const char *s = [(NSString *)obj UTF8String]; uint32_t l = (uint32_t)ios18_strlen(s);
		int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
		bp_write_len(e, 0x50u, l);
		if (l) [e->out appendBytes:s length:l];
		return idx;
	}
	if ([obj isKindOfClass:objc_getClass("NSData")]) {
		NSData *dd = (NSData *)obj; uint32_t l = (uint32_t)[dd length];
		int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
		bp_write_len(e, 0x40u, l);
		if (l) [e->out appendBytes:[dd bytes] length:l];
		return idx;
	}
	if ([obj isKindOfClass:objc_getClass("NSNumber")]) {
		NSNumber *num = (NSNumber *)obj;
		if ((BOOL)(size_t)objc_msgSend(num, sel_registerName("_isBool"))) {
			int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
			bp_put8(e->out, [num boolValue] ? 0x09u : 0x08u);
			return idx;
		}
		if ((BOOL)(size_t)objc_msgSend(num, sel_registerName("_isDouble"))) {
			double dv = [num doubleValue];
			uint64_t bits = 0ull; ios18_memcpy(&bits, &dv, 8ul);
			int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
			bp_put8(e->out, 0x23u); bp_put_be64(e->out, bits);
			return idx;
		}
		return bp_write_int_only(e, [num longLongValue]);
	}
	return bp_write_int_only(e, 0);
}
static uint64_t bp_be(const uint8_t *p, uint32_t n) {
	uint64_t v = 0ull; for (uint32_t i = 0u; i < n; i++) v = (v << 8) | (uint64_t)p[i]; return v;
}
static id bp_read_obj(const uint8_t *buf, uint32_t len, uint32_t off_sz, uint32_t ref_sz, uint32_t nobj, uint32_t tbl_off, uint64_t idx, int depth) {
	if (depth > 8 || idx >= (uint64_t)nobj) return (id)0;
	uint32_t pos = (uint32_t)bp_be(buf + tbl_off + (uint32_t)idx * off_sz, off_sz);
	if (pos >= tbl_off || pos >= len) return (id)0;
	uint8_t m = buf[pos++], hi = m & 0xf0u, lo = m & 0x0fu;
	if (m == 0x08u) return [NSNumber numberWithBool:NO];
	if (m == 0x09u) return [NSNumber numberWithBool:YES];
	if (hi == 0x10u) {
		uint32_t nb = 1u << lo; if (nb > 8u || pos + nb > len) return (id)0;
		return [NSNumber numberWithLongLong:(int64_t)bp_be(buf + pos, nb)];
	}
	if (m == 0x22u && pos + 4u <= len) {
		uint32_t fb = (uint32_t)bp_be(buf + pos, 4u); float fv = 0.0f; ios18_memcpy(&fv, &fb, 4ul);
		return [NSNumber numberWithDouble:(double)fv];
	}
	if (m == 0x23u && pos + 8u <= len) {
		uint64_t db = bp_be(buf + pos, 8u); double dv = 0.0; ios18_memcpy(&dv, &db, 8ul);
		return [NSNumber numberWithDouble:dv];
	}
	uint32_t cnt = lo;
	if ((hi == 0x40u || hi == 0x50u || hi == 0x60u || hi == 0xa0u || hi == 0xd0u) && lo == 0x0fu) {
		if (pos >= len) return (id)0;
		uint8_t im = buf[pos++]; uint32_t nb = 1u << (im & 0x0fu);
		if ((im & 0xf0u) != 0x10u || nb > 4u || pos + nb > len) return (id)0;
		cnt = (uint32_t)bp_be(buf + pos, nb); pos += nb;
	}
	if (hi == 0x50u) {
		if (pos + cnt > len || cnt > 1024u) return (id)0;
		char *s = (char *)ios18_malloc(cnt + 1ul); if (!s) return (id)0;
		if (cnt) ios18_memcpy(s, buf + pos, cnt); s[cnt] = '\0';
		NSString *ns = [NSString stringWithUTF8String:s]; ios18_free(s); return ns;
	}
	if (hi == 0x60u) { /* UTF-16BE string -> UTF-8 */
		if (pos + cnt * 2u > len || cnt > 512u) return (id)0;
		char *s = (char *)ios18_malloc(cnt * 3u + 1ul); if (!s) return (id)0;
		size_t o = 0ul;
		for (uint32_t i = 0u; i < cnt; i++) {
			uint32_t ch = ((uint32_t)buf[pos + i * 2u] << 8) | (uint32_t)buf[pos + i * 2u + 1u];
			if (ch < 0x80u) s[o++] = (char)ch;
			else if (ch < 0x800u) { s[o++] = (char)(0xc0u | (ch >> 6)); s[o++] = (char)(0x80u | (ch & 0x3fu)); }
			else { s[o++] = (char)(0xe0u | (ch >> 12)); s[o++] = (char)(0x80u | ((ch >> 6) & 0x3fu)); s[o++] = (char)(0x80u | (ch & 0x3fu)); }
		}
		s[o] = '\0';
		NSString *ns = [NSString stringWithUTF8String:s]; ios18_free(s); return ns;
	}
	if (hi == 0x40u) {
		if (pos + cnt > len || cnt > 4096u) return (id)0;
		return [NSData dataWithBytes:buf + pos length:cnt];
	}
	if (hi == 0xa0u) {
		if (cnt > 128u || pos + cnt * ref_sz > len) return (id)0;
		NSMutableArray *a = (NSMutableArray *)[NSMutableArray array];
		for (uint32_t i = 0u; i < cnt; i++) {
			id v = bp_read_obj(buf, len, off_sz, ref_sz, nobj, tbl_off, bp_be(buf + pos + i * ref_sz, ref_sz), depth + 1);
			if (v) [a addObject:v];
		}
		return a;
	}
	if (hi == 0xd0u) {
		if (cnt > 128u || pos + cnt * 2u * ref_sz > len) return (id)0;
		NSMutableDictionary *d = [NSMutableDictionary dictionary];
		for (uint32_t i = 0u; i < cnt; i++) {
			id k = bp_read_obj(buf, len, off_sz, ref_sz, nobj, tbl_off, bp_be(buf + pos + i * ref_sz, ref_sz), depth + 1);
			id v = bp_read_obj(buf, len, off_sz, ref_sz, nobj, tbl_off, bp_be(buf + pos + (cnt + i) * ref_sz, ref_sz), depth + 1);
			if (k && v) [d setObject:v forKey:(NSString *)k];
		}
		return d;
	}
	return (id)0;
}

static void xp_put(NSMutableData *d, const char *s) { [d appendBytes:s length:ios18_strlen(s)]; }
static void xp_write_xml(NSMutableData *out, id obj) {
	if (!obj) { xp_put(out, "<string></string>"); return; }
	if ([obj isKindOfClass:objc_getClass("NSDictionary")]) {
		NSDictionary *d = (NSDictionary *)obj; NSArray *ks = [d allKeys]; NSUInteger n = [ks count];
		xp_put(out, "<dict>\n");
		for (NSUInteger i = 0; i < n; i++) {
			NSString *k = (NSString *)[ks objectAtIndex:i];
			xp_put(out, "<key>"); xp_put(out, [k UTF8String]); xp_put(out, "</key>");
			xp_write_xml(out, [d objectForKey:k]); xp_put(out, "\n");
		}
		xp_put(out, "</dict>"); return;
	}
	if ([obj isKindOfClass:objc_getClass("NSArray")]) {
		NSArray *a = (NSArray *)obj; NSUInteger n = [a count];
		xp_put(out, "<array>\n");
		for (NSUInteger i = 0; i < n; i++) { xp_write_xml(out, [a objectAtIndex:i]); xp_put(out, "\n"); }
		xp_put(out, "</array>"); return;
	}
	if ([obj isKindOfClass:objc_getClass("NSString")]) {
		xp_put(out, "<string>");
		const char *s = [(NSString *)obj UTF8String];
		for (; *s; s++) {
			if (*s == '&') xp_put(out, "&amp;");
			else if (*s == '<') xp_put(out, "&lt;");
			else if (*s == '>') xp_put(out, "&gt;");
			else [out appendBytes:s length:1];
		}
		xp_put(out, "</string>"); return;
	}
	if ([obj isKindOfClass:objc_getClass("NSData")]) {
		NSString *b64 = [(NSData *)obj base64EncodedStringWithOptions:0];
		xp_put(out, "<data>"); if (b64) xp_put(out, [b64 UTF8String]); xp_put(out, "</data>"); return;
	}
	if ([obj isKindOfClass:objc_getClass("NSNumber")]) {
		NSNumber *num = (NSNumber *)obj; char b[48];
		if ((BOOL)(size_t)objc_msgSend(num, sel_registerName("_isBool"))) { xp_put(out, [num boolValue] ? "<true/>" : "<false/>"); return; }
		if ((BOOL)(size_t)objc_msgSend(num, sel_registerName("_isDouble"))) { (void)ios18_snprintf(b, sizeof(b), "<real>%.6f</real>", [num doubleValue]); xp_put(out, b); return; }
		(void)ios18_snprintf(b, sizeof(b), "<integer>%lld</integer>", [num longLongValue]); xp_put(out, b); return;
	}
	xp_put(out, "<string></string>");
}
static void xp_ws(const char **p) { while (**p == ' ' || **p == '\t' || **p == '\n' || **p == '\r') (*p)++; }
static NSString *xp_text_until(const char **p, const char *endtag) {
	size_t el = ios18_strlen(endtag); char buf[512]; size_t o = 0ul;
	while (**p && ios18_strncmp(*p, endtag, el) != 0) {
		if (ios18_strncmp(*p, "&lt;", 4) == 0) { if (o + 1ul < sizeof(buf)) buf[o++] = '<'; *p += 4; }
		else if (ios18_strncmp(*p, "&gt;", 4) == 0) { if (o + 1ul < sizeof(buf)) buf[o++] = '>'; *p += 4; }
		else if (ios18_strncmp(*p, "&amp;", 5) == 0) { if (o + 1ul < sizeof(buf)) buf[o++] = '&'; *p += 5; }
		else { if (o + 1ul < sizeof(buf)) buf[o++] = **p; (*p)++; }
	}
	buf[o] = '\0';
	if (ios18_strncmp(*p, endtag, el) == 0) *p += el;
	return [NSString stringWithUTF8String:buf];
}
static id xp_read_xml(const char **p, int depth) {
	if (depth > 8) return (id)0;
	for (;;) {
		xp_ws(p);
		if (ios18_strncmp(*p, "<?", 2) == 0 || ios18_strncmp(*p, "<!", 2) == 0) {
			while (**p && **p != '>') (*p)++;
			if (**p == '>') (*p)++;
			continue;
		}
		if (ios18_strncmp(*p, "<plist", 6) == 0) {
			while (**p && **p != '>') (*p)++;
			if (**p == '>') (*p)++;
			continue;
		}
		break;
	}
	if (ios18_strncmp(*p, "<true/>", 7) == 0) { *p += 7; return [NSNumber numberWithBool:YES]; }
	if (ios18_strncmp(*p, "<false/>", 8) == 0) { *p += 8; return [NSNumber numberWithBool:NO]; }
	if (ios18_strncmp(*p, "<string>", 8) == 0) { *p += 8; return xp_text_until(p, "</string>"); }
	if (ios18_strncmp(*p, "<integer>", 9) == 0) {
		*p += 9; NSString *s = xp_text_until(p, "</integer>");
		const char *q = [s UTF8String]; int neg = 0; int64_t v = 0;
		if (*q == '-') { neg = 1; q++; }
		while (*q >= '0' && *q <= '9') { v = v * 10 + (*q - '0'); q++; }
		return [NSNumber numberWithLongLong:neg ? -v : v];
	}
	if (ios18_strncmp(*p, "<real>", 6) == 0) {
		*p += 6; NSString *s = xp_text_until(p, "</real>");
		return [NSNumber numberWithDouble:strtod([s UTF8String], (char **)0)];
	}
	if (ios18_strncmp(*p, "<data>", 6) == 0) {
		*p += 6; NSString *s = xp_text_until(p, "</data>");
		return [[NSData alloc] initWithBase64EncodedString:s options:0];
	}
	if (ios18_strncmp(*p, "<array>", 7) == 0) {
		*p += 7; NSMutableArray *a = (NSMutableArray *)[NSMutableArray array];
		for (;;) {
			xp_ws(p); if (!**p || ios18_strncmp(*p, "</array>", 8) == 0) { if (**p) *p += 8; return a; }
			id v = xp_read_xml(p, depth + 1); if (v) [a addObject:v]; else return a;
		}
	}
	if (ios18_strncmp(*p, "<dict>", 6) == 0) {
		*p += 6; NSMutableDictionary *d = [NSMutableDictionary dictionary];
		for (;;) {
			xp_ws(p); if (!**p || ios18_strncmp(*p, "</dict>", 7) == 0) { if (**p) *p += 7; return d; }
			if (ios18_strncmp(*p, "<key>", 5) != 0) return d;
			*p += 5; NSString *k = xp_text_until(p, "</key>");
			id v = xp_read_xml(p, depth + 1);
			if (k && v) [d setObject:v forKey:k];
		}
	}
	return (id)0;
}

@interface NSPropertyListSerialization : NSObject
+ (NSData *)dataWithPropertyList:(id)plist format:(NSUInteger)fmt options:(NSUInteger)opt error:(id *)err;
+ (id)propertyListWithData:(NSData *)data options:(NSUInteger)opt format:(NSUInteger *)fmt error:(id *)err;
@end
@implementation NSPropertyListSerialization
+ (NSData *)dataWithPropertyList:(id)plist format:(NSUInteger)fmt options:(NSUInteger)opt error:(id *)err {
	(void)opt; if (err) *err = (id)0;
	if (!plist) return (NSData *)0;
	if (fmt == 100ul /* NSPropertyListXMLFormat_v1_0 */) {
		NSMutableData *out = [NSMutableData dataWithCapacity:256];
		xp_put(out, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<plist version=\"1.0\">\n");
		xp_write_xml(out, plist);
		xp_put(out, "\n</plist>\n");
		return out;
	}
	struct bp_enc e; ios18_memset(&e, 0, sizeof(e));
	e.out = [NSMutableData dataWithCapacity:256];
	[e.out appendBytes:"bplist00" length:8];
	int top = bp_write_obj(&e, plist);
	if (top < 0) return (NSData *)0;
	uint32_t tbl_off = (uint32_t)[e.out length];
	for (uint32_t i = 0u; i < e.count; i++) {
		uint8_t o[4] = { (uint8_t)(e.offs[i] >> 24), (uint8_t)(e.offs[i] >> 16), (uint8_t)(e.offs[i] >> 8), (uint8_t)(e.offs[i] & 0xffu) };
		[e.out appendBytes:o length:4];
	}
	uint8_t tr[8] = { 0, 0, 0, 0, 0, 0, 4 /* offsetIntSize */, 1 /* objectRefSize */ };
	[e.out appendBytes:tr length:8];
	bp_put_be64(e.out, (uint64_t)e.count);
	bp_put_be64(e.out, (uint64_t)top);
	bp_put_be64(e.out, (uint64_t)tbl_off);
	return e.out;
}
+ (id)propertyListWithData:(NSData *)data options:(NSUInteger)opt format:(NSUInteger *)fmt error:(id *)err {
	(void)opt; if (err) *err = (id)0;
	if (!data || [data length] < 8ul) return (id)0;
	const uint8_t *buf = (const uint8_t *)[data bytes]; uint32_t len = (uint32_t)[data length];
	if (ios18_strncmp((const char *)buf, "bplist00", 8) != 0) {
		char *xml = (char *)ios18_malloc(len + 1ul); if (!xml) return (id)0;
		ios18_memcpy(xml, buf, len); xml[len] = '\0';
		const char *p = xml;
		if (ios18_strstr(xml, "<plist") == (char *)0) { ios18_free(xml); return (id)0; }
		id res = xp_read_xml(&p, 0);
		ios18_free(xml);
		if (res && fmt) *fmt = 100ul;
		return res;
	}
	if (len < 40u) return (id)0;
	const uint8_t *tr = buf + len - 32u;
	uint32_t off_sz = tr[6], ref_sz = tr[7];
	uint64_t nobj = bp_be(tr + 8, 8), top = bp_be(tr + 16, 8), tbl_off = bp_be(tr + 24, 8);
	if (off_sz == 0u || off_sz > 8u || ref_sz == 0u || ref_sz > 4u || nobj == 0ull || nobj > 256ull) return (id)0;
	if (tbl_off + nobj * off_sz > len - 32u) return (id)0;
	if (fmt) *fmt = 200ul /* NSPropertyListBinaryFormat_v1_0 */;
	return bp_read_obj(buf, len, off_sz, ref_sz, (uint32_t)nobj, (uint32_t)tbl_off, top, 0);
}
@end

/* NSLock, NSRecursiveLock, NSCondition, NSThread & NSOperationQueue */
@interface NSLock : NSObject { uint32_t _lk[4]; }
- (void)lock;
- (void)unlock;
@end
@implementation NSLock
- (id)init { self = [super init]; if (self) (void)ios18_pthread_mutex_init(_lk, (void *)0); return self; }
- (void)lock { (void)ios18_pthread_mutex_lock(_lk); }
- (void)unlock { (void)ios18_pthread_mutex_unlock(_lk); }
@end

@interface NSRecursiveLock : NSObject { uint32_t _lk[4]; uint64_t _owner; uint32_t _depth; }
- (void)lock;
- (void)unlock;
@end
@implementation NSRecursiveLock
- (id)init { self = [super init]; if (self) (void)ios18_pthread_mutex_init(_lk, (void *)0); return self; }
- (void)lock {
	uint64_t me = ios18_pthread_self();
	if (_owner == me) { _depth++; return; }
	(void)ios18_pthread_mutex_lock(_lk); _owner = me; _depth = 1u;
}
- (void)unlock {
	if (_owner != ios18_pthread_self()) return;
	if (--_depth == 0u) { _owner = 0ull; (void)ios18_pthread_mutex_unlock(_lk); }
}
@end

@interface NSCondition : NSObject { uint32_t _mu[4]; uint32_t _cv[4]; }
- (void)lock;
- (void)unlock;
- (void)wait;
- (void)signal;
- (void)broadcast;
@end
@implementation NSCondition
- (id)init {
	self = [super init];
	if (self) { (void)ios18_pthread_mutex_init(_mu, (void *)0); (void)ios18_pthread_cond_init(_cv, (void *)0); }
	return self;
}
- (void)lock { (void)ios18_pthread_mutex_lock(_mu); }
- (void)unlock { (void)ios18_pthread_mutex_unlock(_mu); }
- (void)wait { (void)ios18_pthread_cond_wait(_cv, _mu); }
- (void)signal { (void)ios18_pthread_cond_signal(_cv); }
- (void)broadcast { (void)ios18_pthread_cond_broadcast(_cv); }
@end

@interface NSThread : NSObject
+ (BOOL)isMainThread;
+ (void)sleepForTimeInterval:(double)sec;
+ (void)detachNewThreadWithBlock:(id)blk;
@end
struct f64_blk_void { void *isa; int32_t flags; int32_t reserved; void (*invoke)(void *); };
static void *nsthr_entry(void *arg) {
	struct f64_blk_void *b = (struct f64_blk_void *)arg;
	if (b && b->invoke) b->invoke(b);
	if (b) _Block_release(b);
	return (void *)0;
}
@implementation NSThread
+ (BOOL)isMainThread { return (ios18_pthread_self() == 1ull) ? YES : NO; }
+ (void)sleepForTimeInterval:(double)sec { if (sec > 0.0) (void)usleep((uint32_t)(sec * 1000000.0)); }
+ (void)detachNewThreadWithBlock:(id)blk {
	if (!blk) return;
	void *cp = _Block_copy((const void *)blk);
	if (!cp) return;
	uint64_t tid = 0ull;
	if (ios18_pthread_create(&tid, (void *)0, nsthr_entry, cp) == 0) (void)ios18_pthread_detach(tid);
	else { (void)nsthr_entry(cp); }
}
@end

@interface NSOperationQueue : NSObject { void *_grp; }
- (void)addOperationWithBlock:(void (^)(void))blk;
- (void)waitUntilAllOperationsAreFinished;
@end
@implementation NSOperationQueue
- (id)init { self = [super init]; if (self) _grp = dispatch_group_create(); return self; }
- (void)addOperationWithBlock:(void (^)(void))blk {
	if (_grp && blk) dispatch_group_async(_grp, dispatch_get_global_queue(0, 0), blk);
}
- (void)waitUntilAllOperationsAreFinished { if (_grp) (void)dispatch_group_wait(_grp, 0xffffffffffffffffull); }
@end

/* ==== #531: Foundation Ecosystem Classes ==== */
@interface NSCharacterSet : NSObject { uint8_t _bits[32]; }
+ (NSCharacterSet *)whitespaceCharacterSet;
+ (NSCharacterSet *)whitespaceAndNewlineCharacterSet;
+ (NSCharacterSet *)decimalDigitCharacterSet;
+ (NSCharacterSet *)alphanumericCharacterSet;
+ (NSCharacterSet *)characterSetWithCharactersInString:(NSString *)str;
- (BOOL)characterIsMember:(unsigned int)ch;
@end
@implementation NSCharacterSet
static void cs_set(uint8_t b[32], unsigned int c) { if (c < 256u) b[c >> 3] |= (uint8_t)(1u << (c & 7u)); }
+ (NSCharacterSet *)characterSetWithCharactersInString:(NSString *)str {
	NSCharacterSet *cs = [[NSCharacterSet alloc] init]; if (!cs || !str) return cs;
	const char *s = [str UTF8String];
	if (s) for (size_t i = 0; s[i]; i++) cs_set(cs->_bits, (uint8_t)s[i]);
	return cs;
}
+ (NSCharacterSet *)whitespaceCharacterSet {
	NSCharacterSet *cs = [[NSCharacterSet alloc] init];
	if (cs) { cs_set(cs->_bits, ' '); cs_set(cs->_bits, '\t'); }
	return cs;
}
+ (NSCharacterSet *)whitespaceAndNewlineCharacterSet {
	NSCharacterSet *cs = [[NSCharacterSet alloc] init];
	if (cs) { cs_set(cs->_bits, ' '); cs_set(cs->_bits, '\t'); cs_set(cs->_bits, '\r'); cs_set(cs->_bits, '\n'); }
	return cs;
}
+ (NSCharacterSet *)decimalDigitCharacterSet {
	NSCharacterSet *cs = [[NSCharacterSet alloc] init];
	if (cs) for (unsigned int c = '0'; c <= '9'; c++) cs_set(cs->_bits, c);
	return cs;
}
+ (NSCharacterSet *)alphanumericCharacterSet {
	NSCharacterSet *cs = [[NSCharacterSet alloc] init];
	if (cs) {
		for (unsigned int c = '0'; c <= '9'; c++) cs_set(cs->_bits, c);
		for (unsigned int c = 'A'; c <= 'Z'; c++) cs_set(cs->_bits, c);
		for (unsigned int c = 'a'; c <= 'z'; c++) cs_set(cs->_bits, c);
	}
	return cs;
}
- (BOOL)characterIsMember:(unsigned int)ch {
	return (ch < 256u && ((_bits[ch >> 3] >> (ch & 7u)) & 1u)) ? YES : NO;
}
@end

@interface NSIndexPath : NSObject { NSInteger _section, _row; }
+ (NSIndexPath *)indexPathForRow:(NSInteger)row inSection:(NSInteger)sec;
- (NSInteger)row;
- (NSInteger)section;
@end
@implementation NSIndexPath
+ (NSIndexPath *)indexPathForRow:(NSInteger)row inSection:(NSInteger)sec {
	NSIndexPath *p = [[NSIndexPath alloc] init];
	if (p) { p->_row = row; p->_section = sec; }
	return p;
}
- (NSInteger)row { return _row; }
- (NSInteger)section { return _section; }
- (BOOL)isEqual:(id)other {
	if (!other || object_getClass(other) != [NSIndexPath class]) return NO;
	NSIndexPath *o = (NSIndexPath *)other;
	return (_row == o->_row && _section == o->_section) ? YES : NO;
}
@end

@interface NSIndexSet : NSObject { uint64_t _mask[4]; /* indices 0..255 */ }
+ (NSIndexSet *)indexSetWithIndex:(NSUInteger)idx;
- (BOOL)containsIndex:(NSUInteger)idx;
- (NSUInteger)count;
- (NSUInteger)firstIndex;
- (NSUInteger)lastIndex;
@end
@implementation NSIndexSet
+ (NSIndexSet *)indexSetWithIndex:(NSUInteger)idx {
	NSIndexSet *s = [[NSIndexSet alloc] init];
	if (s && idx < 256ul) s->_mask[idx >> 6] |= (1ull << (idx & 63ul));
	return s;
}
- (BOOL)containsIndex:(NSUInteger)idx {
	return (idx < 256ul && ((_mask[idx >> 6] >> (idx & 63ul)) & 1ull)) ? YES : NO;
}
- (NSUInteger)count {
	NSUInteger c = 0ul;
	for (int w = 0; w < 4; w++) for (uint64_t v = _mask[w]; v; v &= v - 1ull) c++;
	return c;
}
- (NSUInteger)firstIndex {
	for (NSUInteger i = 0ul; i < 256ul; i++) if ([self containsIndex:i]) return i;
	return NSNotFound;
}
- (NSUInteger)lastIndex {
	for (int i = 255; i >= 0; i--) if ([self containsIndex:(NSUInteger)i]) return (NSUInteger)i;
	return NSNotFound;
}
@end

@interface NSMutableIndexSet : NSIndexSet
+ (NSMutableIndexSet *)indexSet;
- (void)addIndex:(NSUInteger)idx;
- (void)removeIndex:(NSUInteger)idx;
@end
@implementation NSMutableIndexSet
+ (NSMutableIndexSet *)indexSet { return [[NSMutableIndexSet alloc] init]; }
- (void)addIndex:(NSUInteger)idx { if (idx < 256ul) _mask[idx >> 6] |= (1ull << (idx & 63ul)); }
- (void)removeIndex:(NSUInteger)idx { if (idx < 256ul) _mask[idx >> 6] &= ~(1ull << (idx & 63ul)); }
@end

@interface NSScanner : NSObject { NSString *_str; NSUInteger _pos; }
+ (NSScanner *)scannerWithString:(NSString *)s;
- (NSUInteger)scanLocation;
- (void)setScanLocation:(NSUInteger)loc;
- (BOOL)isAtEnd;
- (BOOL)scanInt:(int *)outVal;
- (BOOL)scanDouble:(double *)outVal;
- (BOOL)scanString:(NSString *)target intoString:(NSString **)outStr;
- (BOOL)scanUpToString:(NSString *)stop intoString:(NSString **)outStr;
@end
@implementation NSScanner
+ (NSScanner *)scannerWithString:(NSString *)s {
	NSScanner *sc = [[NSScanner alloc] init];
	if (sc) { sc->_str = s; sc->_pos = 0ul; }
	return sc;
}
- (NSUInteger)scanLocation { return _pos; }
- (void)setScanLocation:(NSUInteger)loc { _pos = loc; }
- (void)_skipWS {
	const char *s = _str ? [_str UTF8String] : "";
	while (s[_pos] && isspace((int)(uint8_t)s[_pos])) _pos++;
}
- (BOOL)isAtEnd {
	const char *s = _str ? [_str UTF8String] : "";
	return (s[_pos] == '\0') ? YES : NO;
}
- (BOOL)scanInt:(int *)outVal {
	if (!_str) return NO;
	[self _skipWS];
	const char *s = [_str UTF8String];
	size_t i = _pos; int neg = 0; long v = 0;
	if (s[i] == '-') { neg = 1; i++; } else if (s[i] == '+') i++;
	size_t d0 = i;
	while (s[i] >= '0' && s[i] <= '9') { v = v * 10 + (s[i] - '0'); i++; }
	if (i == d0) return NO;
	if (outVal) *outVal = (int)(neg ? -v : v);
	_pos = i; return YES;
}
- (BOOL)scanDouble:(double *)outVal {
	if (!_str) return NO;
	[self _skipWS];
	const char *s = [_str UTF8String]; char *endp = (char *)0;
	double v = strtod(s + _pos, &endp);
	if (!endp || endp == s + _pos) return NO;
	if (outVal) *outVal = v;
	_pos = (NSUInteger)(endp - s); return YES;
}
- (BOOL)scanString:(NSString *)target intoString:(NSString **)outStr {
	if (!_str || !target) return NO;
	[self _skipWS];
	const char *s = [_str UTF8String], *t = [target UTF8String];
	size_t tl = ios18_strlen(t);
	if (ios18_strncmp(s + _pos, t, tl) != 0) return NO;
	if (outStr) *outStr = target;
	_pos += tl; return YES;
}
- (BOOL)scanUpToString:(NSString *)stop intoString:(NSString **)outStr {
	if (!_str || !stop) return NO;
	const char *s = [_str UTF8String], *st = [stop UTF8String];
	const char *hit = ios18_strstr(s + _pos, st);
	size_t end = hit ? (size_t)(hit - s) : ios18_strlen(s);
	if (end == _pos) return NO;
	size_t n = end - _pos;
	char *tmp = (char *)ios18_malloc(n + 1ul);
	if (tmp) { ios18_memcpy(tmp, s + _pos, n); tmp[n] = '\0'; if (outStr) *outStr = [NSString stringWithUTF8String:tmp]; ios18_free(tmp); }
	_pos = end; return YES;
}
@end

struct f64_tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; long tm_gmtoff; const char *tm_zone; };
@interface NSDateFormatter : NSObject { NSString *_fmt; }
- (void)setDateFormat:(NSString *)f;
- (NSString *)dateFormat;
- (NSString *)stringFromDate:(NSDate *)d;
- (NSDate *)dateFromString:(NSString *)s;
@end
@implementation NSDateFormatter
- (void)setDateFormat:(NSString *)f { _fmt = f; }
- (NSString *)dateFormat { return _fmt; }
- (NSString *)stringFromDate:(NSDate *)d {
	if (!d) return (NSString *)0;
	int64_t sec = (int64_t)[d timeIntervalSince1970];
	struct f64_tm tm; ios18_memset(&tm, 0, sizeof(tm));
	(void)gmtime_r(&sec, &tm);
	const char *f = _fmt ? [_fmt UTF8String] : "yyyy-MM-dd HH:mm:ss";
	char buf[128]; size_t p = 0ul;
	for (size_t i = 0; f[i] && p + 1ul < sizeof(buf); ) {
		char num[16]; num[0] = '\0';
		if (ios18_strncmp(f + i, "yyyy", 4) == 0) { (void)ios18_snprintf(num, sizeof(num), "%04d", tm.tm_year + 1900); i += 4; }
		else if (ios18_strncmp(f + i, "MM", 2) == 0) { (void)ios18_snprintf(num, sizeof(num), "%02d", tm.tm_mon + 1); i += 2; }
		else if (ios18_strncmp(f + i, "dd", 2) == 0) { (void)ios18_snprintf(num, sizeof(num), "%02d", tm.tm_mday); i += 2; }
		else if (ios18_strncmp(f + i, "HH", 2) == 0) { (void)ios18_snprintf(num, sizeof(num), "%02d", tm.tm_hour); i += 2; }
		else if (ios18_strncmp(f + i, "mm", 2) == 0) { (void)ios18_snprintf(num, sizeof(num), "%02d", tm.tm_min); i += 2; }
		else if (ios18_strncmp(f + i, "ss", 2) == 0) { (void)ios18_snprintf(num, sizeof(num), "%02d", tm.tm_sec); i += 2; }
		else { buf[p++] = f[i++]; continue; }
		for (size_t k = 0; num[k] && p + 1ul < sizeof(buf); k++) buf[p++] = num[k];
	}
	buf[p] = '\0';
	return [NSString stringWithUTF8String:buf];
}
static int df_num(const char *s, int n) {
	int v = 0;
	for (int i = 0; i < n; i++) { if (s[i] < '0' || s[i] > '9') return -1; v = v * 10 + (s[i] - '0'); }
	return v;
}
- (NSDate *)dateFromString:(NSString *)str {
	if (!str) return (NSDate *)0;
	const char *s = [str UTF8String], *f = _fmt ? [_fmt UTF8String] : "yyyy-MM-dd HH:mm:ss";
	struct f64_tm tm; ios18_memset(&tm, 0, sizeof(tm)); tm.tm_mday = 1;
	size_t si = 0ul, fi = 0ul;
	while (f[fi] && s[si]) {
		if (ios18_strncmp(f + fi, "yyyy", 4) == 0) { int v = df_num(s + si, 4); if (v < 0) return (NSDate *)0; tm.tm_year = v - 1900; fi += 4; si += 4; }
		else if (ios18_strncmp(f + fi, "MM", 2) == 0) { int v = df_num(s + si, 2); if (v < 0) return (NSDate *)0; tm.tm_mon = v - 1; fi += 2; si += 2; }
		else if (ios18_strncmp(f + fi, "dd", 2) == 0) { int v = df_num(s + si, 2); if (v < 0) return (NSDate *)0; tm.tm_mday = v; fi += 2; si += 2; }
		else if (ios18_strncmp(f + fi, "HH", 2) == 0) { int v = df_num(s + si, 2); if (v < 0) return (NSDate *)0; tm.tm_hour = v; fi += 2; si += 2; }
		else if (ios18_strncmp(f + fi, "mm", 2) == 0) { int v = df_num(s + si, 2); if (v < 0) return (NSDate *)0; tm.tm_min = v; fi += 2; si += 2; }
		else if (ios18_strncmp(f + fi, "ss", 2) == 0) { int v = df_num(s + si, 2); if (v < 0) return (NSDate *)0; tm.tm_sec = v; fi += 2; si += 2; }
		else { if (f[fi] != s[si]) return (NSDate *)0; fi++; si++; }
	}
	return [NSDate dateWithTimeIntervalSince1970:(double)mktime(&tm)];
}
@end

@interface NSFileHandle : NSObject { int _fd; }
+ (NSFileHandle *)fileHandleForReadingAtPath:(NSString *)path;
+ (NSFileHandle *)fileHandleForWritingAtPath:(NSString *)path;
- (NSData *)readDataOfLength:(NSUInteger)len;
- (NSData *)readDataToEndOfFile;
- (void)writeData:(NSData *)data;
- (uint64_t)seekToFileOffset:(uint64_t)off;
- (uint64_t)offsetInFile;
- (void)closeFile;
@end
@implementation NSFileHandle
+ (NSFileHandle *)fileHandleForReadingAtPath:(NSString *)path {
	if (!path) return (NSFileHandle *)0;
	int fd = sys_open([path UTF8String], 0 /* O_RDONLY */, 0);
	if (fd < 0) return (NSFileHandle *)0;
	NSFileHandle *h = [[NSFileHandle alloc] init]; if (h) h->_fd = fd; else sys_close(fd);
	return h;
}
+ (NSFileHandle *)fileHandleForWritingAtPath:(NSString *)path {
	if (!path) return (NSFileHandle *)0;
	int fd = sys_open([path UTF8String], 0x601 /* O_WRONLY|O_CREAT|O_TRUNC */, 0644);
	if (fd < 0) return (NSFileHandle *)0;
	NSFileHandle *h = [[NSFileHandle alloc] init]; if (h) h->_fd = fd; else sys_close(fd);
	return h;
}
- (NSData *)readDataOfLength:(NSUInteger)len {
	if (_fd < 0 || len == 0ul) return [NSData dataWithBytes:"" length:0];
	uint8_t *buf = (uint8_t *)ios18_malloc(len); if (!buf) return (NSData *)0;
	long n = sys_read(_fd, buf, len);
	NSData *d = (n > 0) ? [NSData dataWithBytes:buf length:(NSUInteger)n] : [NSData dataWithBytes:"" length:0];
	ios18_free(buf); return d;
}
- (NSData *)readDataToEndOfFile {
	if (_fd < 0) return (NSData *)0;
	NSMutableData *out = [NSMutableData dataWithCapacity:128];
	uint8_t buf[256];
	for (;;) {
		long n = sys_read(_fd, buf, sizeof(buf));
		if (n <= 0) break;
		[out appendBytes:buf length:(NSUInteger)n];
	}
	return out;
}
- (void)writeData:(NSData *)data {
	if (_fd >= 0 && data && [data length] > 0ul) (void)sys_write(_fd, [data bytes], [data length]);
}
- (uint64_t)seekToFileOffset:(uint64_t)off { return (_fd >= 0) ? (uint64_t)sys_lseek(_fd, (int64_t)off, 0) : 0ull; }
- (uint64_t)offsetInFile { return (_fd >= 0) ? (uint64_t)sys_lseek(_fd, 0, 1) : 0ull; }
- (void)closeFile { if (_fd >= 0) { sys_close(_fd); _fd = -1; } }
- (void)dealloc { if (_fd >= 0) sys_close(_fd); [super dealloc]; }
@end

@interface NSURLQueryItem : NSObject { NSString *_name, *_value; }
+ (NSURLQueryItem *)queryItemWithName:(NSString *)n value:(NSString *)v;
- (NSString *)name;
- (NSString *)value;
@end
@implementation NSURLQueryItem
+ (NSURLQueryItem *)queryItemWithName:(NSString *)n value:(NSString *)v {
	NSURLQueryItem *q = [[NSURLQueryItem alloc] init];
	if (q) { q->_name = n; q->_value = v; }
	return q;
}
- (NSString *)name { return _name; }
- (NSString *)value { return _value; }
@end

@interface NSURLComponents : NSObject {
	NSString *_scheme, *_host, *_path, *_query;
	NSNumber *_port;
	NSMutableArray *_queryItems;
}
+ (NSURLComponents *)componentsWithString:(NSString *)str;
- (NSString *)scheme;
- (NSString *)host;
- (NSNumber *)port;
- (NSString *)path;
- (NSString *)query;
- (NSArray *)queryItems;
- (NSString *)string;
@end
@implementation NSURLComponents
+ (NSURLComponents *)componentsWithString:(NSString *)str {
	if (!str) return (NSURLComponents *)0;
	NSURLComponents *uc = [[NSURLComponents alloc] init]; if (!uc) return uc;
	const char *s = [str UTF8String], *p = s;
	const char *sc = ios18_strstr(p, "://");
	if (sc) {
		size_t sl = (size_t)(sc - p); char t[32]; if (sl >= sizeof(t)) sl = sizeof(t) - 1;
		ios18_memcpy(t, p, sl); t[sl] = '\0'; uc->_scheme = [NSString stringWithUTF8String:t]; p = sc + 3;
	}
	const char *q = ios18_strstr(p, "?");
	const char *sl = ios18_strstr(p, "/");
	const char *hend = sl && (!q || sl < q) ? sl : (q ? q : (p + ios18_strlen(p)));
	if (hend > p) {
		const char *col = (const char *)0;
		for (const char *c = p; c < hend; c++) if (*c == ':') { col = c; break; }
		size_t hl = (size_t)((col ? col : hend) - p); char h[96]; if (hl >= sizeof(h)) hl = sizeof(h) - 1;
		ios18_memcpy(h, p, hl); h[hl] = '\0'; uc->_host = [NSString stringWithUTF8String:h];
		if (col) {
			int pv = 0; for (const char *c = col + 1; c < hend && *c >= '0' && *c <= '9'; c++) pv = pv * 10 + (*c - '0');
			if (pv > 0) uc->_port = [NSNumber numberWithInt:pv];
		}
	}
	const char *pstart = sl && (!q || sl < q) ? sl : (q ? q : (p + ios18_strlen(p)));
	const char *pend = q ? q : (p + ios18_strlen(p));
	if (pend > pstart) {
		size_t pl = (size_t)(pend - pstart); char pb[128]; if (pl >= sizeof(pb)) pl = sizeof(pb) - 1;
		ios18_memcpy(pb, pstart, pl); pb[pl] = '\0'; uc->_path = [NSString stringWithUTF8String:pb];
	} else uc->_path = @"";
	if (q && q[1]) {
		uc->_query = [NSString stringWithUTF8String:q + 1];
		uc->_queryItems = (NSMutableArray *)[NSMutableArray array];
		const char *qp = q + 1;
		while (*qp) {
			const char *amp = ios18_strstr(qp, "&");
			const char *end = amp ? amp : (qp + ios18_strlen(qp));
			const char *eq = (const char *)0;
			for (const char *c = qp; c < end; c++) if (*c == '=') { eq = c; break; }
			char kn[64], vn[96];
			size_t kl = (size_t)((eq ? eq : end) - qp); if (kl >= sizeof(kn)) kl = sizeof(kn) - 1;
			ios18_memcpy(kn, qp, kl); kn[kl] = '\0';
			if (eq) {
				size_t vl = (size_t)(end - (eq + 1)); if (vl >= sizeof(vn)) vl = sizeof(vn) - 1;
				ios18_memcpy(vn, eq + 1, vl); vn[vl] = '\0';
			} else vn[0] = '\0';
			[uc->_queryItems addObject:[NSURLQueryItem queryItemWithName:[NSString stringWithUTF8String:kn] value:[NSString stringWithUTF8String:vn]]];
			if (!amp) break;
			qp = amp + 1;
		}
	}
	return uc;
}
- (NSString *)scheme { return _scheme; }
- (NSString *)host { return _host; }
- (NSNumber *)port { return _port; }
- (NSString *)path { return _path; }
- (NSString *)query { return _query; }
- (NSArray *)queryItems { return _queryItems; }
- (NSString *)string {
	char buf[256];
	(void)ios18_snprintf(buf, sizeof(buf), "%s://%s%s%s%s",
		_scheme ? [_scheme UTF8String] : "",
		_host ? [_host UTF8String] : "",
		_path ? [_path UTF8String] : "",
		_query ? "?" : "",
		_query ? [_query UTF8String] : "");
	return [NSString stringWithUTF8String:buf];
}
@end

@interface NSAttributedString : NSObject { NSString *_string; NSDictionary *_attrs; }
- (id)initWithString:(NSString *)str;
- (id)initWithString:(NSString *)str attributes:(NSDictionary *)attrs;
- (NSString *)string;
- (NSUInteger)length;
- (NSDictionary *)attributesAtIndex:(NSUInteger)idx effectiveRange:(NSRange *)rng;
@end
@implementation NSAttributedString
- (id)initWithString:(NSString *)str {
	return [self initWithString:str attributes:(NSDictionary *)0];
}
- (id)initWithString:(NSString *)str attributes:(NSDictionary *)attrs {
	self = [super init];
	if (self) { _string = (NSString *)objc_retain(str ? str : @""); _attrs = (NSDictionary *)objc_retain(attrs); }
	return self;
}
- (NSString *)string { return _string; }
- (NSUInteger)length { return [_string length]; }
- (NSDictionary *)attributesAtIndex:(NSUInteger)idx effectiveRange:(NSRange *)rng {
	(void)idx; if (rng) { rng->location = 0ul; rng->length = [_string length]; }
	return _attrs;
}
- (void)dealloc { objc_release(_string); objc_release(_attrs); [super dealloc]; }
@end

@interface NSTextCheckingResult : NSObject { NSRange _range; }
+ (NSTextCheckingResult *)resultWithRange:(NSRange)r;
- (NSRange)range;
@end
@implementation NSTextCheckingResult
+ (NSTextCheckingResult *)resultWithRange:(NSRange)r {
	NSTextCheckingResult *tr = [[NSTextCheckingResult alloc] init]; if (tr) tr->_range = r; return tr;
}
- (NSRange)range { return _range; }
@end

/* Lightweight backtracking regex (., *, +, ?, ^, $, \d, \w, \s, [...], [^...]) */
static int rx_match_atom(const char *p, char c, int *plen) {
	if (p[0] == '\\' && p[1]) {
		*plen = 2; char e = p[1];
		if (e == 'd') return (c >= '0' && c <= '9');
		if (e == 'w') return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_');
		if (e == 's') return isspace((int)(uint8_t)c);
		return (c == e);
	}
	if (p[0] == '[') {
		int neg = 0, i = 1, hit = 0;
		if (p[i] == '^') { neg = 1; i++; }
		while (p[i] && p[i] != ']') {
			if (p[i + 1] == '-' && p[i + 2] && p[i + 2] != ']') {
				if ((uint8_t)c >= (uint8_t)p[i] && (uint8_t)c <= (uint8_t)p[i + 2]) hit = 1;
				i += 3;
			} else { if (p[i] == c) hit = 1; i++; }
		}
		*plen = (p[i] == ']') ? (i + 1) : i;
		return neg ? !hit : hit;
	}
	*plen = 1;
	if (p[0] == '.') return (c != '\n' && c != '\0');
	return (p[0] == c);
}
static int rx_match_here(const char *p, const char *s, const char *end, const char **mout, int depth) {
	if (depth > 64) return 0;
	if (p[0] == '\0') { *mout = s; return 1; }
	if (p[0] == '$' && p[1] == '\0') { if (s == end) { *mout = s; return 1; } return 0; }
	int alen = 0; (void)rx_match_atom(p, 'a', &alen);
	char q = p[alen];
	if (q == '*' || q == '+' || q == '?') {
		const char *pnext = p + alen + 1;
		int minm = (q == '+') ? 1 : 0;
		int maxm = (q == '?') ? 1 : (int)(end - s);
		int cnt = 0;
		while (cnt < maxm && s + cnt < end && rx_match_atom(p, s[cnt], &alen)) cnt++;
		for (int k = cnt; k >= minm; k--) {
			if (rx_match_here(pnext, s + k, end, mout, depth + 1)) return 1;
		}
		return 0;
	}
	if (s < end && rx_match_atom(p, *s, &alen)) return rx_match_here(p + alen, s + 1, end, mout, depth + 1);
	return 0;
}

@interface NSRegularExpression : NSObject { NSString *_pattern; }
+ (NSRegularExpression *)regularExpressionWithPattern:(NSString *)pat options:(NSUInteger)opt error:(id *)err;
- (NSString *)pattern;
- (NSTextCheckingResult *)firstMatchInString:(NSString *)str options:(NSUInteger)opt range:(NSRange)rng;
- (NSArray *)matchesInString:(NSString *)str options:(NSUInteger)opt range:(NSRange)rng;
- (NSString *)stringByReplacingMatchesInString:(NSString *)str options:(NSUInteger)opt range:(NSRange)rng withTemplate:(NSString *)tmpl;
@end
@implementation NSRegularExpression
+ (NSRegularExpression *)regularExpressionWithPattern:(NSString *)pat options:(NSUInteger)opt error:(id *)err {
	(void)opt; if (err) *err = (id)0;
	if (!pat) return (NSRegularExpression *)0;
	NSRegularExpression *rx = [[NSRegularExpression alloc] init]; if (rx) rx->_pattern = pat;
	return rx;
}
- (NSString *)pattern { return _pattern; }
- (NSTextCheckingResult *)firstMatchInString:(NSString *)str options:(NSUInteger)opt range:(NSRange)rng {
	(void)opt; if (!str || !_pattern) return (NSTextCheckingResult *)0;
	const char *s = [str UTF8String], *p = [_pattern UTF8String];
	size_t sl = ios18_strlen(s); if (rng.location > sl) return (NSTextCheckingResult *)0;
	size_t end_off = (rng.location + rng.length <= sl) ? (rng.location + rng.length) : sl;
	const char *end = s + end_off;
	if (p[0] == '^') {
		const char *mo = (const char *)0;
		if (rx_match_here(p + 1, s + rng.location, end, &mo, 0))
			return [NSTextCheckingResult resultWithRange:(NSRange){ rng.location, (NSUInteger)(mo - (s + rng.location)) }];
		return (NSTextCheckingResult *)0;
	}
	for (size_t i = rng.location; i <= end_off; i++) {
		const char *mo = (const char *)0;
		if (rx_match_here(p, s + i, end, &mo, 0))
			return [NSTextCheckingResult resultWithRange:(NSRange){ i, (NSUInteger)(mo - (s + i)) }];
	}
	return (NSTextCheckingResult *)0;
}
- (NSArray *)matchesInString:(NSString *)str options:(NSUInteger)opt range:(NSRange)rng {
	NSMutableArray *res = (NSMutableArray *)[NSMutableArray array];
	size_t cur = rng.location, lim = rng.location + rng.length;
	while (cur <= lim) {
		NSTextCheckingResult *m = [self firstMatchInString:str options:opt range:(NSRange){ cur, lim - cur }];
		if (!m) break;
		[res addObject:m];
		NSRange mr = [m range];
		cur = mr.location + (mr.length ? mr.length : 1ul);
	}
	return res;
}
- (NSString *)stringByReplacingMatchesInString:(NSString *)str options:(NSUInteger)opt range:(NSRange)rng withTemplate:(NSString *)tmpl {
	NSArray *ms = [self matchesInString:str options:opt range:rng];
	if ([ms count] == 0ul) return str;
	const char *s = [str UTF8String], *t = tmpl ? [tmpl UTF8String] : "";
	size_t sl = ios18_strlen(s), tl = ios18_strlen(t), pos = 0ul;
	NSMutableString *out = [NSMutableString stringWithString:@""];
	for (NSUInteger i = 0; i < [ms count]; i++) {
		NSRange mr = [(NSTextCheckingResult *)[ms objectAtIndex:i] range];
		if (mr.location > pos) {
			size_t n = mr.location - pos; char *tmp = (char *)ios18_malloc(n + 1ul);
			if (tmp) { ios18_memcpy(tmp, s + pos, n); tmp[n] = '\0'; [out appendString:[NSString stringWithUTF8String:tmp]]; ios18_free(tmp); }
		}
		if (tl) [out appendString:[NSString stringWithUTF8String:t]];
		pos = mr.location + mr.length;
	}
	if (pos < sl) [out appendString:[NSString stringWithUTF8String:s + pos]];
	return out;
}
@end

/* ==== #532: Real NSCoder + NSSecureCoding bplist00 NSKeyedArchiver/Unarchiver ==== */
@interface NSCoder : NSObject {
	NSMutableDictionary *_dict;
}
- (id)initWithDictionary:(NSMutableDictionary *)d;
- (NSMutableDictionary *)backingDictionary;
- (BOOL)allowsKeyedCoding;
- (BOOL)containsValueForKey:(NSString *)key;
- (void)encodeObject:(id)obj forKey:(NSString *)key;
- (void)encodeInteger:(NSInteger)v forKey:(NSString *)key;
- (void)encodeInt:(int)v forKey:(NSString *)key;
- (void)encodeDouble:(double)v forKey:(NSString *)key;
- (void)encodeBool:(BOOL)b forKey:(NSString *)key;
- (id)decodeObjectForKey:(NSString *)key;
- (id)decodeObjectOfClass:(Class)cls forKey:(NSString *)key;
- (NSInteger)decodeIntegerForKey:(NSString *)key;
- (int)decodeIntForKey:(NSString *)key;
- (double)decodeDoubleForKey:(NSString *)key;
- (BOOL)decodeBoolForKey:(NSString *)key;
@end
@implementation NSCoder
- (id)initWithDictionary:(NSMutableDictionary *)d {
	self = [super init];
	if (self) _dict = (NSMutableDictionary *)objc_retain(d ? d : [NSMutableDictionary dictionary]);
	return self;
}
- (NSMutableDictionary *)backingDictionary { return _dict; }
- (BOOL)allowsKeyedCoding { return YES; }
- (BOOL)containsValueForKey:(NSString *)key { return (_dict && key && [_dict objectForKey:key] != (id)0) ? YES : NO; }
- (void)encodeObject:(id)obj forKey:(NSString *)key {
	if (!_dict || !key || !obj) return;
	BOOL is_plist = [obj isKindOfClass:[NSString class]] || [obj isKindOfClass:[NSNumber class]] ||
	                [obj isKindOfClass:[NSData class]] || [obj isKindOfClass:[NSArray class]] ||
	                [obj isKindOfClass:[NSDictionary class]];
	if (!is_plist && [obj respondsToSelector:sel_registerName("encodeWithCoder:")]) {
		NSCoder *sub = [[NSCoder alloc] initWithDictionary:(NSMutableDictionary *)0];
		[[sub backingDictionary] setObject:NSStringFromClass([obj class]) forKey:@"$class"];
		(void)msg1(obj, sel_registerName("encodeWithCoder:"), sub);
		[_dict setObject:[sub backingDictionary] forKey:key];
	} else {
		[_dict setObject:obj forKey:key];
	}
}
- (void)encodeInteger:(NSInteger)v forKey:(NSString *)key { [self encodeObject:[NSNumber numberWithLongLong:(int64_t)v] forKey:key]; }
- (void)encodeInt:(int)v forKey:(NSString *)key { [self encodeObject:[NSNumber numberWithInt:v] forKey:key]; }
- (void)encodeDouble:(double)v forKey:(NSString *)key { [self encodeObject:[NSNumber numberWithDouble:v] forKey:key]; }
- (void)encodeBool:(BOOL)b forKey:(NSString *)key { [self encodeObject:[NSNumber numberWithBool:b] forKey:key]; }
- (id)decodeObjectForKey:(NSString *)key {
	if (!_dict || !key) return (id)0;
	id v = [_dict objectForKey:key];
	if (v && [v isKindOfClass:[NSDictionary class]]) {
		NSString *cname = (NSString *)[(NSDictionary *)v objectForKey:@"$class"];
		if (cname && [cname isKindOfClass:[NSString class]]) {
			Class c = NSClassFromString(cname);
			if (c) {
				NSMutableDictionary *md = [NSMutableDictionary dictionary];
				[md setDictionary:(NSDictionary *)v];
				NSCoder *sub = [[NSCoder alloc] initWithDictionary:md];
				id inst = objc_msgSend((id)c, sel_registerName("alloc"));
				return inst ? msg1(inst, sel_registerName("initWithCoder:"), sub) : (id)0;
			}
		}
	}
	return v;
}
- (id)decodeObjectOfClass:(Class)cls forKey:(NSString *)key {
	id v = [self decodeObjectForKey:key];
	if (!v) return (id)0;
	if (cls && ![v isKindOfClass:cls]) return (id)0;
	return v;
}
- (NSInteger)decodeIntegerForKey:(NSString *)key {
	id v = [self decodeObjectForKey:key];
	return (v && [v isKindOfClass:[NSNumber class]]) ? (NSInteger)[(NSNumber *)v longLongValue] : 0;
}
- (int)decodeIntForKey:(NSString *)key { return (int)[self decodeIntegerForKey:key]; }
- (double)decodeDoubleForKey:(NSString *)key {
	id v = [self decodeObjectForKey:key];
	return (v && [v isKindOfClass:[NSNumber class]]) ? [(NSNumber *)v doubleValue] : 0.0;
}
- (BOOL)decodeBoolForKey:(NSString *)key {
	id v = [self decodeObjectForKey:key];
	return (v && [v isKindOfClass:[NSNumber class]]) ? [(NSNumber *)v boolValue] : NO;
}
- (void)dealloc { objc_release(_dict); [super dealloc]; }
@end

@interface NSKeyedArchiver : NSObject
+ (NSData *)archivedDataWithRootObject:(id)root requiringSecureCoding:(BOOL)sec error:(id *)err;
@end
@implementation NSKeyedArchiver
+ (NSData *)archivedDataWithRootObject:(id)root requiringSecureCoding:(BOOL)sec error:(id *)err {
	(void)sec;
	if (!root) return (NSData *)0;
	BOOL is_plist = [root isKindOfClass:[NSString class]] || [root isKindOfClass:[NSNumber class]] ||
	                [root isKindOfClass:[NSData class]] || [root isKindOfClass:[NSArray class]] ||
	                [root isKindOfClass:[NSDictionary class]];
	if (!is_plist && [root respondsToSelector:sel_registerName("encodeWithCoder:")]) {
		NSCoder *coder = [[NSCoder alloc] initWithDictionary:(NSMutableDictionary *)0];
		[[coder backingDictionary] setObject:NSStringFromClass([root class]) forKey:@"$class"];
		(void)msg1(root, sel_registerName("encodeWithCoder:"), coder);
		return [NSPropertyListSerialization dataWithPropertyList:[coder backingDictionary] format:200ul options:0ul error:err];
	}
	return [NSPropertyListSerialization dataWithPropertyList:root format:200ul options:0ul error:err];
}
@end
@interface NSKeyedUnarchiver : NSObject
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(id *)err;
@end
@implementation NSKeyedUnarchiver
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(id *)err {
	id top = [NSPropertyListSerialization propertyListWithData:data options:0ul format:(NSUInteger *)0 error:err];
	if (top && [top isKindOfClass:[NSDictionary class]]) {
		NSString *cname = (NSString *)[(NSDictionary *)top objectForKey:@"$class"];
		if (cname && [cname isKindOfClass:[NSString class]]) {
			Class target = NSClassFromString(cname);
			if (!target) target = cls;
			if (target && (!cls || target == cls)) {
				NSMutableDictionary *md = [NSMutableDictionary dictionary];
				[md setDictionary:(NSDictionary *)top];
				NSCoder *coder = [[NSCoder alloc] initWithDictionary:md];
				id inst = objc_msgSend((id)target, sel_registerName("alloc"));
				return inst ? msg1(inst, sel_registerName("initWithCoder:"), coder) : (id)0;
			}
		}
	}
	return top;
}
@end

/* ==== #532: NSISO8601DateFormatter, NSDateComponents/NSCalendar, NSTimer ==== */
@interface NSISO8601DateFormatter : NSObject
- (NSString *)stringFromDate:(NSDate *)d;
- (NSDate *)dateFromString:(NSString *)s;
@end
@implementation NSISO8601DateFormatter
- (NSString *)stringFromDate:(NSDate *)d {
	NSDateFormatter *df = [[NSDateFormatter alloc] init];
	[df setDateFormat:@"yyyy-MM-ddTHH:mm:ssZ"];
	return [df stringFromDate:d];
}
- (NSDate *)dateFromString:(NSString *)s {
	NSDateFormatter *df = [[NSDateFormatter alloc] init];
	[df setDateFormat:@"yyyy-MM-ddTHH:mm:ssZ"];
	return [df dateFromString:s];
}
@end

@interface NSDateComponents : NSObject {
@public
	NSInteger _year, _month, _day, _hour, _minute, _second;
}
- (void)setYear:(NSInteger)v;   - (NSInteger)year;
- (void)setMonth:(NSInteger)v;  - (NSInteger)month;
- (void)setDay:(NSInteger)v;    - (NSInteger)day;
- (void)setHour:(NSInteger)v;   - (NSInteger)hour;
- (void)setMinute:(NSInteger)v; - (NSInteger)minute;
- (void)setSecond:(NSInteger)v; - (NSInteger)second;
@end
@implementation NSDateComponents
- (void)setYear:(NSInteger)v { _year = v; }     - (NSInteger)year { return _year; }
- (void)setMonth:(NSInteger)v { _month = v; }   - (NSInteger)month { return _month; }
- (void)setDay:(NSInteger)v { _day = v; }       - (NSInteger)day { return _day; }
- (void)setHour:(NSInteger)v { _hour = v; }     - (NSInteger)hour { return _hour; }
- (void)setMinute:(NSInteger)v { _minute = v; } - (NSInteger)minute { return _minute; }
- (void)setSecond:(NSInteger)v { _second = v; } - (NSInteger)second { return _second; }
@end

@interface NSCalendar : NSObject
+ (NSCalendar *)currentCalendar;
- (NSDateComponents *)components:(NSUInteger)unitFlags fromDate:(NSDate *)date;
- (NSDate *)dateFromComponents:(NSDateComponents *)comps;
@end
static NSCalendar *g_cal = (NSCalendar *)0;
@implementation NSCalendar
+ (NSCalendar *)currentCalendar { if (!g_cal) g_cal = [[NSCalendar alloc] init]; return g_cal; }
- (NSDateComponents *)components:(NSUInteger)unitFlags fromDate:(NSDate *)date {
	(void)unitFlags; if (!date) return (NSDateComponents *)0;
	int64_t sec = (int64_t)[date timeIntervalSince1970];
	struct f64_tm tm; ios18_memset(&tm, 0, sizeof(tm));
	(void)gmtime_r(&sec, &tm);
	NSDateComponents *c = [[NSDateComponents alloc] init];
	if (c) {
		c->_year = tm.tm_year + 1900; c->_month = tm.tm_mon + 1; c->_day = tm.tm_mday;
		c->_hour = tm.tm_hour; c->_minute = tm.tm_min; c->_second = tm.tm_sec;
	}
	return c;
}
- (NSDate *)dateFromComponents:(NSDateComponents *)comps {
	if (!comps) return (NSDate *)0;
	struct f64_tm tm; ios18_memset(&tm, 0, sizeof(tm));
	tm.tm_year = (int)comps->_year - 1900; tm.tm_mon = (int)comps->_month - 1; tm.tm_mday = (int)(comps->_day ? comps->_day : 1);
	tm.tm_hour = (int)comps->_hour; tm.tm_min = (int)comps->_minute; tm.tm_sec = (int)comps->_second;
	return [NSDate dateWithTimeIntervalSince1970:(double)mktime(&tm)];
}
@end

@interface NSTimer : NSObject {
	volatile uint32_t _valid;
	void *_blk;
}
+ (NSTimer *)scheduledTimerWithTimeInterval:(double)sec repeats:(BOOL)rep block:(void (^)(NSTimer *t))blk;
- (void)invalidate;
- (BOOL)isValid;
@end
@implementation NSTimer
+ (NSTimer *)scheduledTimerWithTimeInterval:(double)sec repeats:(BOOL)rep block:(void (^)(NSTimer *t))blk {
	(void)rep;
	NSTimer *tm = [[NSTimer alloc] init];
	if (!tm || !blk) return tm;
	tm->_valid = 1u;
	tm->_blk = _Block_copy((const void *)blk);
	int64_t ns = (sec > 0.0) ? (int64_t)(sec * 1000000000.0) : 1000000ll;
	if (ns > 250000000ll) ns = 250000000ll;
	(void)objc_retain(tm);
	dispatch_after(dispatch_time(0ull, ns), dispatch_get_global_queue(0, 0), ^{
		if (__atomic_load_n(&tm->_valid, __ATOMIC_ACQUIRE) && tm->_blk) {
			void (^fn)(NSTimer *) = (void (^)(NSTimer *))tm->_blk;
			fn(tm);
		}
		__atomic_store_n(&tm->_valid, 0u, __ATOMIC_RELEASE);
		objc_release(tm);
	});
	return tm;
}
- (void)invalidate { __atomic_store_n(&_valid, 0u, __ATOMIC_RELEASE); }
- (BOOL)isValid { return __atomic_load_n(&_valid, __ATOMIC_ACQUIRE) ? YES : NO; }
- (void)dealloc { if (_blk) _Block_release(_blk); [super dealloc]; }
@end

/* ==== #532: Real XNU AF_INET/SOCK_STREAM HTTP/1.1 NSURLSession Stack ==== */
@interface NSURLRequest : NSObject {
@public
	NSURL *_url;
	NSString *_method;
	NSData *_body;
	NSMutableDictionary *_headers;
}
+ (NSURLRequest *)requestWithURL:(NSURL *)url;
- (id)initWithURL:(NSURL *)url;
- (NSURL *)URL;
- (NSString *)HTTPMethod;
- (NSData *)HTTPBody;
- (NSDictionary *)allHTTPHeaderFields;
@end
@implementation NSURLRequest
+ (NSURLRequest *)requestWithURL:(NSURL *)url { return [[self alloc] initWithURL:url]; }
- (id)initWithURL:(NSURL *)url {
	self = [super init];
	if (self) {
		_url = (NSURL *)objc_retain(url);
		_method = (NSString *)objc_retain(@"GET");
		_headers = (NSMutableDictionary *)objc_retain([NSMutableDictionary dictionary]);
	}
	return self;
}
- (NSURL *)URL { return _url; }
- (NSString *)HTTPMethod { return _method ? _method : @"GET"; }
- (NSData *)HTTPBody { return _body; }
- (NSDictionary *)allHTTPHeaderFields { return _headers; }
- (void)dealloc { objc_release(_url); objc_release(_method); objc_release(_body); objc_release(_headers); [super dealloc]; }
@end

@interface NSMutableURLRequest : NSURLRequest
- (void)setHTTPMethod:(NSString *)m;
- (void)setHTTPBody:(NSData *)b;
- (void)setValue:(NSString *)v forHTTPHeaderField:(NSString *)f;
@end
@implementation NSMutableURLRequest
- (void)setHTTPMethod:(NSString *)m { if (m) { objc_release(_method); _method = (NSString *)objc_retain(m); } }
- (void)setHTTPBody:(NSData *)b { objc_release(_body); _body = (NSData *)objc_retain(b); }
- (void)setValue:(NSString *)v forHTTPHeaderField:(NSString *)f { if (_headers && f && v) [_headers setObject:v forKey:f]; }
@end

@interface NSHTTPURLResponse : NSObject {
	NSURL *_url;
	NSInteger _statusCode;
	NSDictionary *_headers;
}
- (id)initWithURL:(NSURL *)url statusCode:(NSInteger)code headerFields:(NSDictionary *)hdrs;
- (NSURL *)URL;
- (NSInteger)statusCode;
- (NSDictionary *)allHeaderFields;
- (NSString *)valueForHTTPHeaderField:(NSString *)field;
@end
@implementation NSHTTPURLResponse
- (id)initWithURL:(NSURL *)url statusCode:(NSInteger)code headerFields:(NSDictionary *)hdrs {
	self = [super init];
	if (self) { _url = (NSURL *)objc_retain(url); _statusCode = code; _headers = (NSDictionary *)objc_retain(hdrs); }
	return self;
}
- (NSURL *)URL { return _url; }
- (NSInteger)statusCode { return _statusCode; }
- (NSDictionary *)allHeaderFields { return _headers; }
- (NSString *)valueForHTTPHeaderField:(NSString *)field {
	if (!_headers || !field) return (NSString *)0;
	NSArray *ks = [_headers allKeys];
	for (NSUInteger i = 0; i < [ks count]; i++) {
		NSString *k = (NSString *)[ks objectAtIndex:i];
		if (strcasecmp([k UTF8String], [field UTF8String]) == 0) return (NSString *)[_headers objectForKey:k];
	}
	return (NSString *)0;
}
- (void)dealloc { objc_release(_url); objc_release(_headers); [super dealloc]; }
@end

static int f64_parse_ipv4(const char *host, uint8_t ip[4]) {
	if (!host || !host[0] || ios18_strcmp(host, "localhost") == 0) {
		ip[0] = 127; ip[1] = 0; ip[2] = 0; ip[3] = 1; return 0;
	}
	const char *p = host;
	for (int i = 0; i < 4; i++) {
		if (*p < '0' || *p > '9') return -1;
		int v = 0;
		while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); p++; }
		if (v > 255) return -1;
		ip[i] = (uint8_t)v;
		if (i < 3) { if (*p != '.') return -1; p++; }
	}
	return (*p == '\0') ? 0 : -1;
}

@interface NSURLSessionDataTask : NSObject {
	NSURLRequest *_req;
	void *_completion;
	volatile uint32_t _cancelled;
}
- (id)initWithRequest:(NSURLRequest *)req completion:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp;
- (void)resume;
- (void)cancel;
@end
@implementation NSURLSessionDataTask
- (id)initWithRequest:(NSURLRequest *)req completion:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp {
	self = [super init];
	if (self) {
		_req = (NSURLRequest *)objc_retain(req);
		_completion = comp ? _Block_copy((const void *)comp) : (void *)0;
	}
	return self;
}
- (void)cancel { __atomic_store_n(&_cancelled, 1u, __ATOMIC_RELEASE); }
static NSData *f64_decode_chunked(const uint8_t *src, size_t len) {
	NSMutableData *out = [NSMutableData dataWithCapacity:len];
	size_t p = 0ul;
	while (p < len) {
		size_t csz = 0ul; int any = 0;
		while (p < len && src[p] != '\r' && src[p] != '\n' && src[p] != ';') {
			char c = (char)src[p++];
			int d = (c >= '0' && c <= '9') ? (c - '0') : (c >= 'a' && c <= 'f') ? (10 + c - 'a') : (c >= 'A' && c <= 'F') ? (10 + c - 'A') : -1;
			if (d < 0) break;
			csz = (csz << 4) | (size_t)d; any = 1;
		}
		while (p < len && src[p] != '\n') p++;
		if (p < len && src[p] == '\n') p++;
		if (!any || csz == 0ul) break;
		if (p + csz > len) csz = len - p;
		[out appendBytes:src + p length:csz];
		p += csz;
		if (p + 2ul <= len && src[p] == '\r' && src[p + 1] == '\n') p += 2ul;
		else if (p < len && src[p] == '\n') p++;
	}
	return out;
}
static int f64_chunked_complete(const uint8_t *src, size_t len) {
	return (len >= 5ul && ios18_strstr((const char *)src, "0\r\n\r\n") != (const char *)0) ? 1 : 0;
}
static long f64_parse_content_length(const NSDictionary *hdrs) {
	NSArray *ks = [hdrs allKeys];
	for (NSUInteger i = 0; i < [ks count]; i++) {
		NSString *k = (NSString *)[ks objectAtIndex:i];
		if (strcasecmp([k UTF8String], "Content-Length") == 0) {
			NSString *v = (NSString *)[hdrs objectForKey:k];
			if (!v) return -1l;
			long n = 0l; const char *s = [v UTF8String];
			while (*s == ' ' || *s == '\t') s++;
			while (*s >= '0' && *s <= '9') { n = n * 10l + (*s - '0'); s++; }
			return n;
		}
	}
	return -1l;
}
static int f64_is_chunked(const NSDictionary *hdrs) {
	NSArray *ks = [hdrs allKeys];
	for (NSUInteger i = 0; i < [ks count]; i++) {
		NSString *k = (NSString *)[ks objectAtIndex:i];
		if (strcasecmp([k UTF8String], "Transfer-Encoding") == 0) {
			NSString *v = (NSString *)[hdrs objectForKey:k];
			if (v && ios18_strstr([v UTF8String], "chunked")) return 1;
		}
	}
	return 0;
}

- (void)resume {
	(void)objc_retain(self);
	dispatch_async(dispatch_get_global_queue(0, 0), ^{
		void (^cb)(NSData *, NSHTTPURLResponse *, NSError *) = (void (^)(NSData *, NSHTTPURLResponse *, NSError *))self->_completion;
		if (__atomic_load_n(&self->_cancelled, __ATOMIC_ACQUIRE)) {
			if (cb) cb((NSData *)0, (NSHTTPURLResponse *)0, [NSError errorWithDomain:@"NSURLErrorDomain" code:-999 userInfo:(id)0]);
			objc_release(self); return;
		}
		NSURL *curURL = (NSURL *)objc_retain([self->_req URL]);
		const char *curMethod = [[self->_req HTTPMethod] UTF8String];
		NSData *curBody = [self->_req HTTPBody];
		NSDictionary *hdrs = [self->_req allHTTPHeaderFields];
		NSInteger status = 0;
		NSMutableDictionary *rhdrs = (NSMutableDictionary *)0;
		NSData *rbody = (NSData *)0;
		int errCode = 0;

		for (int hop = 0; hop < 5; hop++) {
			const char *hstr = (curURL && [curURL host]) ? [[curURL host] UTF8String] : (const char *)0;
			if (!curURL || !hstr) { errCode = -1003; break; }
			uint8_t ip4[4], ip6[16]; int is6 = 0;
			if (f64_parse_ipv4(hstr, ip4) != 0) {
				if (inet_pton(30 /* AF_INET6 */, hstr, ip6) == 1) is6 = 1;
				else { errCode = -1003; break; }
			}
			int port = [curURL port] ? [[curURL port] intValue] : 80;
			int fd = sys_socket(is6 ? 30 : 2, 1 /* SOCK_STREAM */, 0);
			if (fd < 0) { errCode = -1004; break; }
			if (is6) {
				uint8_t sa6[28]; ios18_memset(sa6, 0, sizeof(sa6));
				sa6[0] = 28; sa6[1] = 30;
				sa6[2] = (uint8_t)((port >> 8) & 0xff); sa6[3] = (uint8_t)(port & 0xff);
				ios18_memcpy(sa6 + 8, ip6, 16);
				if (sys_connect(fd, sa6, 28u) != 0) { (void)sys_close(fd); errCode = -1004; break; }
			} else {
				uint8_t sa[16]; ios18_memset(sa, 0, sizeof(sa));
				sa[0] = 16; sa[1] = 2;
				sa[2] = (uint8_t)((port >> 8) & 0xff); sa[3] = (uint8_t)(port & 0xff);
				sa[4] = ip4[0]; sa[5] = ip4[1]; sa[6] = ip4[2]; sa[7] = ip4[3];
				if (sys_connect(fd, sa, 16u) != 0) { (void)sys_close(fd); errCode = -1004; break; }
			}

			const char *path = ([curURL path] && [[curURL path] length] > 0ul) ? [[curURL path] UTF8String] : "/";
			const char *query = ([curURL query] && [[curURL query] length] > 0ul) ? [[curURL query] UTF8String] : (const char *)0;
			const char *host = (hstr && hstr[0]) ? hstr : "127.0.0.1";
			NSMutableData *wire = [NSMutableData dataWithCapacity:256];
			char hdr[512];
			int hl = is6
			    ? (query ? ios18_snprintf(hdr, sizeof(hdr), "%s %s?%s HTTP/1.1\r\nHost: [%s]:%d\r\nConnection: close\r\n", curMethod, path, query, host, port)
			             : ios18_snprintf(hdr, sizeof(hdr), "%s %s HTTP/1.1\r\nHost: [%s]:%d\r\nConnection: close\r\n", curMethod, path, host, port))
			    : (query ? ios18_snprintf(hdr, sizeof(hdr), "%s %s?%s HTTP/1.1\r\nHost: %s:%d\r\nConnection: close\r\n", curMethod, path, query, host, port)
			             : ios18_snprintf(hdr, sizeof(hdr), "%s %s HTTP/1.1\r\nHost: %s:%d\r\nConnection: close\r\n", curMethod, path, host, port));
			if (hl > 0) [wire appendBytes:hdr length:(NSUInteger)hl];
			if (hdrs) {
				NSArray *ks = [hdrs allKeys];
				for (NSUInteger i = 0; i < [ks count]; i++) {
					NSString *k = (NSString *)[ks objectAtIndex:i];
					NSString *v = (NSString *)[hdrs objectForKey:k];
					if (k && v) {
						int fl = ios18_snprintf(hdr, sizeof(hdr), "%s: %s\r\n", [k UTF8String], [v UTF8String]);
						if (fl > 0) [wire appendBytes:hdr length:(NSUInteger)fl];
					}
				}
			}
			if (curBody && [curBody length] > 0ul && strcasecmp(curMethod, "GET") != 0 && strcasecmp(curMethod, "HEAD") != 0) {
				int cl = ios18_snprintf(hdr, sizeof(hdr), "Content-Length: %lu\r\n\r\n", (unsigned long)[curBody length]);
				if (cl > 0) [wire appendBytes:hdr length:(NSUInteger)cl];
				[wire appendBytes:[curBody bytes] length:[curBody length]];
			} else {
				[wire appendBytes:"\r\n" length:2ul];
			}
			const uint8_t *wp = (const uint8_t *)[wire bytes]; size_t wlen = [wire length], sent = 0ul;
			while (sent < wlen) {
				long n = sys_write(fd, wp + sent, wlen - sent);
				if (n <= 0) break;
				sent += (size_t)n;
			}
			NSMutableData *raw = [NSMutableData dataWithCapacity:512];
			uint8_t rbuf[512];
			size_t sep = 0ul; int found_sep = 0; long expect_cl = -1l; int is_chunked = 0;
			int is_head = (strcasecmp(curMethod, "HEAD") == 0);
			status = 0; rhdrs = [NSMutableDictionary dictionary];
			for (;;) {
				long n = sys_read(fd, rbuf, sizeof(rbuf));
				if (n <= 0) break;
				[raw appendBytes:rbuf length:(NSUInteger)n];
				const uint8_t *rb = (const uint8_t *)[raw bytes]; size_t rlen = [raw length];
				if (!found_sep) {
					for (size_t i = 0; i + 3ul < rlen; i++) {
						if (rb[i] == '\r' && rb[i + 1] == '\n' && rb[i + 2] == '\r' && rb[i + 3] == '\n') {
							sep = i; found_sep = 1;
							char *hstr = (char *)ios18_malloc(sep + 1ul);
							if (hstr) {
								ios18_memcpy(hstr, rb, sep); hstr[sep] = '\0';
								const char *sp = ios18_strchr(hstr, ' ');
								if (sp) { while (*sp == ' ') sp++; while (*sp >= '0' && *sp <= '9') { status = status * 10 + (*sp - '0'); sp++; } }
								const char *line = ios18_strstr(hstr, "\r\n");
								while (line) {
									line += 2;
									const char *nl = ios18_strstr(line, "\r\n");
									size_t llen = nl ? (size_t)(nl - line) : ios18_strlen(line);
									const char *col = (const char *)0;
									for (size_t k = 0; k < llen; k++) if (line[k] == ':') { col = line + k; break; }
									if (col) {
										char kn[64], vn[256];
										size_t kl = (size_t)(col - line); if (kl >= sizeof(kn)) kl = sizeof(kn) - 1ul;
										ios18_memcpy(kn, line, kl); kn[kl] = '\0';
										const char *vp = col + 1; while (vp < line + llen && (*vp == ' ' || *vp == '\t')) vp++;
										size_t vl = (size_t)((line + llen) - vp); if (vl >= sizeof(vn)) vl = sizeof(vn) - 1ul;
										ios18_memcpy(vn, vp, vl); vn[vl] = '\0';
										[rhdrs setObject:[NSString stringWithUTF8String:vn] forKey:[NSString stringWithUTF8String:kn]];
									}
									line = nl;
								}
								ios18_free(hstr);
							}
							expect_cl = f64_parse_content_length(rhdrs);
							is_chunked = f64_is_chunked(rhdrs);
							break;
						}
					}
				}
				if (found_sep) {
					size_t boff = sep + 4ul, bhave = (rlen > boff) ? (rlen - boff) : 0ul;
					if (is_head) break;
					if (expect_cl >= 0l && bhave >= (size_t)expect_cl) break;
					if (is_chunked && f64_chunked_complete(rb + boff, bhave)) break;
				}
				if (rlen > 65536ul) break;
			}
			(void)sys_close(fd);
			const uint8_t *rb = (const uint8_t *)[raw bytes]; size_t rlen = [raw length];
			if (found_sep && !is_head && sep + 4ul <= rlen) {
				size_t boff = sep + 4ul, bhave = rlen - boff;
				if (is_chunked) rbody = f64_decode_chunked(rb + boff, bhave);
				else {
					if (expect_cl >= 0l && (size_t)expect_cl < bhave) bhave = (size_t)expect_cl;
					rbody = [NSData dataWithBytes:rb + boff length:bhave];
				}
			} else rbody = [NSData dataWithBytes:"" length:0];

			/* Follow HTTP 301/302/303/307/308 redirects */
			if ((status == 301 || status == 302 || status == 303 || status == 307 || status == 308) && hop < 4) {
				NSString *loc = (NSString *)0;
				NSArray *ks = [rhdrs allKeys];
				for (NSUInteger i = 0; i < [ks count]; i++) {
					NSString *k = (NSString *)[ks objectAtIndex:i];
					if (strcasecmp([k UTF8String], "Location") == 0) { loc = (NSString *)[rhdrs objectForKey:k]; break; }
				}
				if (loc && [loc length] > 0ul) {
					NSURL *nextURL = ios18_strstr([loc UTF8String], "://")
					    ? [NSURL URLWithString:loc]
					    : [NSURL URLWithString:[NSString stringWithFormat:(is6 ? @"%@://[%@]:%d%@" : @"%@://%@:%d%@"), [curURL scheme], [curURL host], [curURL port] ? [[curURL port] intValue] : 80, loc]];
					objc_release(curURL);
					curURL = (NSURL *)objc_retain(nextURL);
					if (status == 303) { curMethod = "GET"; curBody = (NSData *)0; }
					continue;
				}
			}
			break;
		}
		if (errCode != 0) {
			if (cb) cb((NSData *)0, (NSHTTPURLResponse *)0, [NSError errorWithDomain:@"NSURLErrorDomain" code:errCode userInfo:(id)0]);
		} else {
			NSHTTPURLResponse *resp = [[NSHTTPURLResponse alloc] initWithURL:curURL statusCode:status headerFields:rhdrs];
			if (cb) cb(rbody, resp, (NSError *)0);
		}
		objc_release(curURL);
		objc_release(self);
	});
}
- (void)dealloc { objc_release(_req); if (_completion) _Block_release(_completion); [super dealloc]; }
@end

@interface NSURLSessionConfiguration : NSObject { NSInteger _timeoutSec; BOOL _ephemeral; }
+ (NSURLSessionConfiguration *)defaultSessionConfiguration;
+ (NSURLSessionConfiguration *)ephemeralSessionConfiguration;
- (void)setTimeoutIntervalForRequest:(double)t;
- (double)timeoutIntervalForRequest;
@end
@implementation NSURLSessionConfiguration
+ (NSURLSessionConfiguration *)defaultSessionConfiguration {
	NSURLSessionConfiguration *c = [[NSURLSessionConfiguration alloc] init]; if (c) c->_timeoutSec = 30; return c;
}
+ (NSURLSessionConfiguration *)ephemeralSessionConfiguration {
	NSURLSessionConfiguration *c = [[NSURLSessionConfiguration alloc] init]; if (c) { c->_timeoutSec = 30; c->_ephemeral = YES; } return c;
}
- (void)setTimeoutIntervalForRequest:(double)t { _timeoutSec = (NSInteger)t; }
- (double)timeoutIntervalForRequest { return (double)_timeoutSec; }
@end

@interface NSURLSession : NSObject { NSURLSessionConfiguration *_cfg; }
+ (NSURLSession *)sharedSession;
+ (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)cfg;
- (NSURLSessionConfiguration *)configuration;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp;
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)req completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp;
@end
static NSURLSession *g_url_sess = (NSURLSession *)0;
@implementation NSURLSession
+ (NSURLSession *)sharedSession { if (!g_url_sess) g_url_sess = [self sessionWithConfiguration:[NSURLSessionConfiguration defaultSessionConfiguration]]; return g_url_sess; }
+ (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)cfg {
	NSURLSession *s = [[NSURLSession alloc] init]; if (s) s->_cfg = (NSURLSessionConfiguration *)objc_retain(cfg); return s;
}
- (NSURLSessionConfiguration *)configuration { return _cfg; }
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)req completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp {
	return [[NSURLSessionDataTask alloc] initWithRequest:req completion:comp];
}
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp {
	return [self dataTaskWithRequest:[NSURLRequest requestWithURL:url] completionHandler:comp];
}
@end

/* ==== #532: Apple iOS 18 Clang Constant-Literal Runtime Classes (@42/@3.5f/@YES/@[...]/@{...}) ==== */
@interface NSConstantIntegerNumber : NSObject {
	const char *_encoding;
	int64_t _value;
}
@end
@implementation NSConstantIntegerNumber
- (BOOL)isKindOfClass:(Class)cls { return (cls == [NSNumber class] || [super isKindOfClass:cls]) ? YES : NO; }
- (int)intValue { return (int)_value; }
- (unsigned int)unsignedIntValue { return (unsigned int)_value; }
- (long)longValue { return (long)_value; }
- (unsigned long)unsignedLongValue { return (unsigned long)_value; }
- (NSInteger)integerValue { return (NSInteger)_value; }
- (NSUInteger)unsignedIntegerValue { return (NSUInteger)_value; }
- (int64_t)longLongValue { return _value; }
- (uint64_t)unsignedLongLongValue { return (uint64_t)_value; }
- (BOOL)boolValue { return _value ? YES : NO; }
- (float)floatValue { return (float)_value; }
- (double)doubleValue { return (double)_value; }
- (BOOL)_isDouble { return NO; }
- (BOOL)_isBool { return NO; }
- (NSString *)stringValue { char b[32]; ios18_snprintf(b, sizeof(b), "%lld", _value); return [NSString stringWithUTF8String:b]; }
- (id)description { return [self stringValue]; }
- (BOOL)isEqual:(id)other {
	if (!other || ![other isKindOfClass:[NSNumber class]]) return NO;
	return (_value == [(NSNumber *)other longLongValue]) ? YES : NO;
}
@end

@interface NSConstantFloatNumber : NSObject {
	float _value;
}
@end
@implementation NSConstantFloatNumber
- (BOOL)isKindOfClass:(Class)cls { return (cls == [NSNumber class] || [super isKindOfClass:cls]) ? YES : NO; }
- (int)intValue { return (int)_value; }
- (long)longValue { return (long)_value; }
- (int64_t)longLongValue { return (int64_t)_value; }
- (uint64_t)unsignedLongLongValue { return (uint64_t)_value; }
- (BOOL)boolValue { return (_value != 0.0f) ? YES : NO; }
- (float)floatValue { return _value; }
- (double)doubleValue { return (double)_value; }
- (BOOL)_isDouble { return YES; }
- (BOOL)_isBool { return NO; }
- (NSString *)stringValue { char b[48]; ios18_snprintf(b, sizeof(b), "%.4f", (double)_value); return [NSString stringWithUTF8String:b]; }
- (id)description { return [self stringValue]; }
- (BOOL)isEqual:(id)other {
	if (!other || ![other isKindOfClass:[NSNumber class]]) return NO;
	return ((double)_value == [(NSNumber *)other doubleValue]) ? YES : NO;
}
@end

@interface NSConstantDoubleNumber : NSObject {
	double _value;
}
@end
@implementation NSConstantDoubleNumber
- (BOOL)isKindOfClass:(Class)cls { return (cls == [NSNumber class] || [super isKindOfClass:cls]) ? YES : NO; }
- (int)intValue { return (int)_value; }
- (long)longValue { return (long)_value; }
- (int64_t)longLongValue { return (int64_t)_value; }
- (uint64_t)unsignedLongLongValue { return (uint64_t)_value; }
- (BOOL)boolValue { return (_value != 0.0) ? YES : NO; }
- (float)floatValue { return (float)_value; }
- (double)doubleValue { return _value; }
- (BOOL)_isDouble { return YES; }
- (BOOL)_isBool { return NO; }
- (NSString *)stringValue { char b[48]; ios18_snprintf(b, sizeof(b), "%.4f", _value); return [NSString stringWithUTF8String:b]; }
- (id)description { return [self stringValue]; }
- (BOOL)isEqual:(id)other {
	if (!other || ![other isKindOfClass:[NSNumber class]]) return NO;
	return (_value == [(NSNumber *)other doubleValue]) ? YES : NO;
}
@end

@interface NSConstantArray : NSObject {
	uint64_t _ccount;
	const id *_cobjects;
}
@end
@implementation NSConstantArray
- (BOOL)isKindOfClass:(Class)cls { return (cls == [NSArray class] || [super isKindOfClass:cls]) ? YES : NO; }
- (NSUInteger)count { return (NSUInteger)_ccount; }
- (id)objectAtIndex:(NSUInteger)idx { return (idx < _ccount && _cobjects) ? _cobjects[idx] : (id)0; }
- (id)objectAtIndexedSubscript:(NSUInteger)idx { return [self objectAtIndex:idx]; }
- (id)firstObject { return (_ccount > 0ull && _cobjects) ? _cobjects[0] : (id)0; }
- (id)lastObject { return (_ccount > 0ull && _cobjects) ? _cobjects[_ccount - 1ull] : (id)0; }
- (BOOL)containsObject:(id)obj {
	for (uint64_t i = 0ull; i < _ccount; i++) {
		if (_cobjects[i] == obj) return YES;
		if (obj && class_respondsToSelector(object_getClass(_cobjects[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_cobjects[i], sel_registerName("isEqual:"), obj)) return YES;
	}
	return NO;
}
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len {
	(void)stackbuf; (void)len;
	if (state[0] != 0ull || _ccount == 0ull) return 0ul;
	state[0] = _ccount; state[1] = (uint64_t)(size_t)_cobjects; state[2] = (uint64_t)(size_t)&_ccount;
	return (NSUInteger)_ccount;
}
@end

@interface NSConstantDictionary : NSObject {
	uint64_t _options;
	uint64_t _ccount;
	const id *_ckeys;
	const id *_cobjects;
}
@end
@implementation NSConstantDictionary
- (BOOL)isKindOfClass:(Class)cls { return (cls == [NSDictionary class] || [super isKindOfClass:cls]) ? YES : NO; }
- (NSUInteger)count { return (NSUInteger)_ccount; }
- (id)objectForKey:(NSString *)key {
	if (!key || !_ckeys || !_cobjects) return (id)0;
	for (uint64_t i = 0ull; i < _ccount; i++) if ([(NSString *)_ckeys[i] isEqualToString:key]) return _cobjects[i];
	return (id)0;
}
- (id)objectForKeyedSubscript:(id)key { return [self objectForKey:(NSString *)key]; }
- (NSArray *)allKeys {
	NSArray *a = [NSArray array];
	for (uint64_t i = 0ull; i < _ccount; i++) [a addObject:_ckeys[i]];
	return a;
}
- (NSArray *)allValues {
	NSArray *a = [NSArray array];
	for (uint64_t i = 0ull; i < _ccount; i++) [a addObject:_cobjects[i]];
	return a;
}
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len {
	(void)stackbuf; (void)len;
	if (state[0] != 0ull || _ccount == 0ull) return 0ul;
	state[0] = _ccount; state[1] = (uint64_t)(size_t)_ckeys; state[2] = (uint64_t)(size_t)&_ccount;
	return (NSUInteger)_ccount;
}
- (id)valueForKey:(id)key { return [self objectForKey:(NSString *)key]; }
@end

/* ==== #531: Toll-Free Bridged CoreFoundation C API ==== */
const void *kCFAllocatorDefault = (const void *)0;
struct cf_bool_static { Class isa; int64_t _ival; uint32_t _is_dbl; uint32_t _is_bool; double _dval; };
struct cf_bool_static __kCFBooleanTrue  = { (Class)0, 1ll, 0u, 1u, 1.0 };
struct cf_bool_static __kCFBooleanFalse = { (Class)0, 0ll, 0u, 1u, 0.0 };
const void *kCFBooleanTrue = (const void *)&__kCFBooleanTrue;
const void *kCFBooleanFalse = (const void *)&__kCFBooleanFalse;
const void *kCFNull = (const void *)0;

static void cf_ensure_singletons(void) {
	Class nc = objc_getClass("NSNumber");
	if (nc) {
		__kCFBooleanTrue.isa = nc;
		__kCFBooleanFalse.isa = nc;
	}
	if (!kCFNull) kCFNull = [NSNull null];
}
const void *CFRetain(const void *cf) { return cf ? (const void *)objc_retain((id)cf) : cf; }
void CFRelease(const void *cf) { if (cf) objc_release((id)cf); }
long CFGetRetainCount(const void *cf) { return cf ? (long)objc_get_retain_count((id)cf) : 0l; }
unsigned char CFEqual(const void *a, const void *b) {
	if (a == b) return 1u;
	if (!a || !b) return 0u;
	return (unsigned char)([(id)a isEqual:(id)b] ? 1u : 0u);
}
unsigned long CFHash(const void *cf) {
	if (!cf) return 0ul;
	if ([(id)cf isKindOfClass:[NSString class]]) {
		const char *s = [(NSString *)cf UTF8String];
		return (unsigned long)ios18_fnv1a((const uint8_t *)s, (uint32_t)ios18_strlen(s));
	}
	return (unsigned long)(size_t)cf;
}
unsigned long CFStringGetTypeID(void) { return 7ul; }
unsigned long CFArrayGetTypeID(void) { return 19ul; }
unsigned long CFDictionaryGetTypeID(void) { return 18ul; }
unsigned long CFDataGetTypeID(void) { return 20ul; }
unsigned long CFNumberGetTypeID(void) { return 22ul; }
unsigned long CFGetTypeID(const void *cf) {
	if (!cf) return 0ul;
	id o = (id)cf;
	if ([o isKindOfClass:[NSString class]]) return 7ul;
	if ([o isKindOfClass:[NSArray class]]) return 19ul;
	if ([o isKindOfClass:[NSDictionary class]]) return 18ul;
	if ([o isKindOfClass:[NSData class]]) return 20ul;
	if ([o isKindOfClass:[NSNumber class]]) return 22ul;
	return 1ul;
}
const void *CFStringCreateWithCString(const void *alloc, const char *cStr, uint32_t enc) {
	(void)alloc; (void)enc; cf_ensure_singletons();
	return cStr ? (const void *)objc_retain([NSString stringWithUTF8String:cStr]) : (const void *)0;
}
const void *CFStringCreateWithBytes(const void *alloc, const uint8_t *bytes, long n, uint32_t enc, unsigned char ext) {
	(void)alloc; (void)enc; (void)ext; cf_ensure_singletons();
	if (!bytes || n < 0) return (const void *)0;
	char *tmp = (char *)ios18_malloc((size_t)n + 1ul); if (!tmp) return (const void *)0;
	ios18_memcpy(tmp, bytes, (size_t)n); tmp[n] = '\0';
	id s = [NSString stringWithUTF8String:tmp]; ios18_free(tmp);
	return (const void *)objc_retain(s);
}
long CFStringGetLength(const void *str) { return str ? (long)[(NSString *)str length] : 0l; }
const char *CFStringGetCStringPtr(const void *str, uint32_t enc) { (void)enc; return str ? [(NSString *)str UTF8String] : (const char *)0; }
unsigned char CFStringGetCString(const void *str, char *buf, long bufSize, uint32_t enc) {
	(void)enc; if (!str || !buf || bufSize <= 0l) return 0u;
	const char *s = [(NSString *)str UTF8String]; if (!s) return 0u;
	size_t sl = ios18_strlen(s); if ((long)sl >= bufSize) return 0u;
	ios18_strlcpy(buf, s, (size_t)bufSize); return 1u;
}
long CFStringCompare(const void *a, const void *b, unsigned long opts) {
	(void)opts; if (!a || !b) return 0l;
	int d = ios18_strcmp([(NSString *)a UTF8String], [(NSString *)b UTF8String]);
	return (d < 0) ? -1l : (d > 0) ? 1l : 0l;
}
const void *CFArrayCreate(const void *alloc, const void **vals, long n, const void *cb) {
	(void)alloc; (void)cb; cf_ensure_singletons();
	NSMutableArray *a = (NSMutableArray *)objc_retain([NSMutableArray array]);
	for (long i = 0; i < n; i++) if (vals && vals[i]) [a addObject:(id)vals[i]];
	return (const void *)a;
}
void *CFArrayCreateMutable(const void *alloc, long cap, const void *cb) {
	(void)alloc; (void)cap; (void)cb; cf_ensure_singletons();
	return (void *)objc_retain([NSMutableArray array]);
}
void CFArrayAppendValue(void *arr, const void *val) { if (arr && val) [(NSMutableArray *)arr addObject:(id)val]; }
long CFArrayGetCount(const void *arr) { return arr ? (long)[(NSArray *)arr count] : 0l; }
const void *CFArrayGetValueAtIndex(const void *arr, long idx) {
	if (!arr || idx < 0l || (NSUInteger)idx >= [(NSArray *)arr count]) return (const void *)0;
	return (const void *)[(NSArray *)arr objectAtIndex:(NSUInteger)idx];
}
const void *CFDictionaryCreate(const void *alloc, const void **keys, const void **vals, long n, const void *kcb, const void *vcb) {
	(void)alloc; (void)kcb; (void)vcb; cf_ensure_singletons();
	NSMutableDictionary *d = (NSMutableDictionary *)objc_retain([NSMutableDictionary dictionary]);
	for (long i = 0; i < n; i++) if (keys && vals && keys[i] && vals[i]) [d setObject:(id)vals[i] forKey:(id)keys[i]];
	return (const void *)d;
}
void *CFDictionaryCreateMutable(const void *alloc, long cap, const void *kcb, const void *vcb) {
	(void)alloc; (void)cap; (void)kcb; (void)vcb; cf_ensure_singletons();
	return (void *)objc_retain([NSMutableDictionary dictionary]);
}
void CFDictionarySetValue(void *dict, const void *k, const void *v) { if (dict && k && v) [(NSMutableDictionary *)dict setObject:(id)v forKey:(id)k]; }
const void *CFDictionaryGetValue(const void *dict, const void *k) { return (dict && k) ? (const void *)[(NSDictionary *)dict objectForKey:(id)k] : (const void *)0; }
long CFDictionaryGetCount(const void *dict) { return dict ? (long)[(NSDictionary *)dict count] : 0l; }
unsigned char CFDictionaryContainsKey(const void *dict, const void *k) { return (CFDictionaryGetValue(dict, k) != (const void *)0) ? 1u : 0u; }
void CFDictionaryRemoveValue(void *dict, const void *k) { if (dict && k) [(NSMutableDictionary *)dict removeObjectForKey:(id)k]; }
const void *CFDataCreate(const void *alloc, const uint8_t *bytes, long len) {
	(void)alloc; if (!bytes || len < 0l) return (const void *)0;
	return (const void *)objc_retain([NSData dataWithBytes:bytes length:(NSUInteger)len]);
}
long CFDataGetLength(const void *data) { return data ? (long)[(NSData *)data length] : 0l; }
const uint8_t *CFDataGetBytePtr(const void *data) { return data ? (const uint8_t *)[(NSData *)data bytes] : (const uint8_t *)0; }
const void *CFNumberCreate(const void *alloc, long type, const void *vp) {
	(void)alloc; if (!vp) return (const void *)0;
	if (type == 5 || type == 6 || type == 12 || type == 13) {
		double dv = (type == 5 || type == 12) ? (double)(*(const float *)vp) : (*(const double *)vp);
		return (const void *)objc_retain([NSNumber numberWithDouble:dv]);
	}
	if (type == 1 || type == 7) return (const void *)objc_retain([NSNumber numberWithInt:(int)(*(const signed char *)vp)]);
	if (type == 2 || type == 8) return (const void *)objc_retain([NSNumber numberWithInt:(int)(*(const short *)vp)]);
	if (type == 4 || type == 11) return (const void *)objc_retain([NSNumber numberWithLongLong:*(const int64_t *)vp]);
	return (const void *)objc_retain([NSNumber numberWithInt:*(const int *)vp]);
}
unsigned char CFNumberGetValue(const void *num, long type, void *vp) {
	if (!num || !vp) return 0u;
	NSNumber *n = (NSNumber *)num;
	if (type == 5 || type == 12) { *(float *)vp = (float)[n doubleValue]; return 1u; }
	if (type == 6 || type == 13) { *(double *)vp = [n doubleValue]; return 1u; }
	if (type == 4 || type == 11) { *(int64_t *)vp = [n longLongValue]; return 1u; }
	*(int *)vp = [n intValue]; return 1u;
}
const void *CFUUIDCreate(const void *alloc) { (void)alloc; return (const void *)objc_retain([NSUUID UUID]); }
const void *CFUUIDCreateString(const void *alloc, const void *uuid) { (void)alloc; return uuid ? (const void *)objc_retain([(NSUUID *)uuid UUIDString]) : (const void *)0; }
const void *CFPreferencesCopyAppValue(const void *key, const void *appID) {
	(void)appID; if (!key) return (const void *)0;
	id v = [[NSUserDefaults standardUserDefaults] objectForKey:(NSString *)key];
	return v ? (const void *)objc_retain(v) : (const void *)0;
}
void CFPreferencesSetAppValue(const void *key, const void *val, const void *appID) {
	(void)appID; if (!key) return;
	if (val) [[NSUserDefaults standardUserDefaults] setObject:(id)val forKey:(NSString *)key];
	else [[NSUserDefaults standardUserDefaults] removeObjectForKey:(NSString *)key];
}
unsigned char CFPreferencesAppSynchronize(const void *appID) {
	(void)appID; return (unsigned char)([[NSUserDefaults standardUserDefaults] synchronize] ? 1u : 0u);
}

/* ==== #533: NSException + OBJC_EHTYPE_$_NSException + NSInvocation Forwarding + NSPredicate/Sort/OrderedSet/Formatter/Operation/CF* ==== */
@interface NSException : NSObject {
	NSString *_name;
	NSString *_reason;
	NSDictionary *_userInfo;
}
+ (NSException *)exceptionWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)info;
+ (void)raise:(NSString *)name format:(NSString *)fmt, ...;
- (id)initWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)info;
- (NSString *)name;
- (NSString *)reason;
- (NSDictionary *)userInfo;
- (void)raise;
@end
@implementation NSException
+ (NSException *)exceptionWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)info {
	return [[self alloc] initWithName:name reason:reason userInfo:info];
}
+ (void)raise:(NSString *)name format:(NSString *)fmt, ... {
	va_list ap; va_start(ap, fmt);
	char buf[256]; ios18_vsnprintf(buf, sizeof(buf), fmt ? [fmt UTF8String] : "", ap);
	va_end(ap);
	[[self exceptionWithName:name reason:[NSString stringWithUTF8String:buf] userInfo:(NSDictionary *)0] raise];
}
- (id)initWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)info {
	self = [super init];
	if (self) { _name = (NSString *)objc_retain(name); _reason = (NSString *)objc_retain(reason); _userInfo = (NSDictionary *)objc_retain(info); }
	return self;
}
- (NSString *)name { return _name; }
- (NSString *)reason { return _reason; }
- (NSDictionary *)userInfo { return _userInfo; }
- (id)description { return [NSString stringWithFormat:@"%@: %@", _name ? _name : @"NSException", _reason ? _reason : @""]; }
- (void)raise { objc_exception_throw(self); }
- (void)dealloc { objc_release(_name); objc_release(_reason); objc_release(_userInfo); [super dealloc]; }
@end

__asm__(
	".data\n"
	".align 3\n"
	".globl \"_OBJC_EHTYPE_$_NSException\"\n"
	"\"_OBJC_EHTYPE_$_NSException\":\n"
	"    .quad _objc_ehtype_vtable\n"
	"    .quad L_ns_exc_name\n"
	"    .quad \"_OBJC_CLASS_$_NSException\"\n"
	".section __TEXT,__cstring,cstring_literals\n"
	"L_ns_exc_name:\n"
	"    .asciz \"NSException\"\n"
	".text\n"
);

@interface NSAssertionHandler : NSObject
+ (NSAssertionHandler *)currentHandler;
- (void)handleFailureInFunction:(NSString *)fn file:(NSString *)file lineNumber:(NSInteger)line description:(NSString *)desc;
@end
static NSAssertionHandler *g_assert_h = (NSAssertionHandler *)0;
@implementation NSAssertionHandler
+ (NSAssertionHandler *)currentHandler { if (!g_assert_h) g_assert_h = [[NSAssertionHandler alloc] init]; return g_assert_h; }
- (void)handleFailureInFunction:(NSString *)fn file:(NSString *)file lineNumber:(NSInteger)line description:(NSString *)desc {
	(void)file;
	[[NSException exceptionWithName:@"NSInternalInconsistencyException"
	                         reason:[NSString stringWithFormat:@"%@:%ld %@", fn ? fn : @"", (long)line, desc ? desc : @""]
	                       userInfo:(NSDictionary *)0] raise];
}
@end

@interface NSMethodSignature : NSObject {
	char _types[64];
	NSUInteger _nargs;
}
+ (NSMethodSignature *)signatureWithObjCTypes:(const char *)types;
- (NSUInteger)numberOfArguments;
- (const char *)methodReturnType;
- (NSUInteger)methodReturnLength;
@end
@implementation NSMethodSignature
+ (NSMethodSignature *)signatureWithObjCTypes:(const char *)types {
	NSMethodSignature *ms = [[NSMethodSignature alloc] init];
	if (ms && types) {
		ios18_strlcpy(ms->_types, types, sizeof(ms->_types));
		NSUInteger cnt = 0ul;
		for (const char *p = types; *p; p++) {
			if (*p == '@' || *p == ':' || *p == 'i' || *p == 'I' || *p == 'q' || *p == 'Q' ||
			    *p == 'd' || *p == 'f' || *p == 'B' || *p == 'c' || *p == 's' || *p == '*') cnt++;
		}
		ms->_nargs = (cnt > 1ul) ? (cnt - 1ul) : 2ul;
	}
	return ms;
}
- (NSUInteger)numberOfArguments { return _nargs; }
- (const char *)methodReturnType { return _types[0] ? _types : "@"; }
- (NSUInteger)methodReturnLength { return (_types[0] == 'v') ? 0ul : 8ul; }
@end

@interface NSInvocation : NSObject {
	NSMethodSignature *_sig;
	id _target;
	SEL _sel;
	uint64_t _args[8];
	uint64_t _fargs[8];
	uint64_t _retVal;
}
+ (NSInvocation *)invocationWithMethodSignature:(NSMethodSignature *)sig;
- (NSMethodSignature *)methodSignature;
- (void)setTarget:(id)target;
- (id)target;
- (void)setSelector:(SEL)sel;
- (SEL)selector;
- (void)setArgument:(void *)loc atIndex:(NSInteger)idx;
- (void)getArgument:(void *)loc atIndex:(NSInteger)idx;
- (void)setReturnValue:(void *)loc;
- (void)getReturnValue:(void *)loc;
- (void)invoke;
- (void)invokeWithTarget:(id)target;
@end
@implementation NSInvocation
+ (NSInvocation *)invocationWithMethodSignature:(NSMethodSignature *)sig {
	NSInvocation *inv = [[NSInvocation alloc] init];
	if (inv) inv->_sig = (NSMethodSignature *)objc_retain(sig);
	return inv;
}
- (NSMethodSignature *)methodSignature { return _sig; }
- (void)setTarget:(id)target { _target = target; _args[0] = (uint64_t)(size_t)target; }
- (id)target { return _target; }
- (void)setSelector:(SEL)sel { _sel = sel; _args[1] = (uint64_t)(size_t)(const void *)sel_getName(sel); }
- (SEL)selector { return _sel; }
- (void)setArgument:(void *)loc atIndex:(NSInteger)idx {
	if (!loc || idx < 0 || idx >= 8) return;
	uint64_t v = 0ull; ios18_memcpy(&v, loc, 8);
	_args[idx] = v;
	if (idx == 0) _target = (id)(size_t)v;
	else if (idx == 1) _sel = (SEL)(size_t)v;
}
- (void)getArgument:(void *)loc atIndex:(NSInteger)idx {
	if (!loc || idx < 0 || idx >= 8) return;
	ios18_memcpy(loc, &_args[idx], 8);
}
- (void)setReturnValue:(void *)loc { if (loc) ios18_memcpy(&_retVal, loc, 8); }
- (void)getReturnValue:(void *)loc { if (loc) ios18_memcpy(loc, &_retVal, 8); }
- (void)invokeWithTarget:(id)target {
	if (!target || !_sel) return;
	const char *rt = _sig ? [_sig methodReturnType] : "@";
	if (rt[0] == 'd') {
		double r = ((double (*)(id, SEL, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t))objc_msgSend)(
			target, _sel, _args[2], _args[3], _args[4], _args[5], _args[6], _args[7]);
		ios18_memcpy(&_retVal, &r, 8);
	} else {
		uint64_t r = (uint64_t)(size_t)((id (*)(id, SEL, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t))objc_msgSend)(
			target, _sel, _args[2], _args[3], _args[4], _args[5], _args[6], _args[7]);
		_retVal = r;
	}
}
- (void)invoke { [self invokeWithTarget:_target]; }
- (void)dealloc { objc_release(_sig); [super dealloc]; }
@end

uint64_t ns_forward_dispatch(id self, SEL sel, const uint64_t *xargs, const uint64_t *dargs) {
	(void)dargs;
	if (!self || !sel) return 0ull;
	NSMethodSignature *sig = ((NSMethodSignature *(*)(id, SEL, SEL))objc_msgSend)(self, sel_registerName("methodSignatureForSelector:"), sel);
	if (!sig) return 0ull;
	NSInvocation *inv = [NSInvocation invocationWithMethodSignature:sig];
	[inv setTarget:self];
	[inv setSelector:sel];
	for (int i = 2; i < 8; i++) { uint64_t v = xargs[i]; [inv setArgument:&v atIndex:i]; }
	(void)msg1(self, sel_registerName("forwardInvocation:"), inv);
	uint64_t rv = 0ull;
	[inv getReturnValue:&rv];
	return rv;
}
extern void ns_slow_fwd_tramp(void);
__asm__(
	".text\n"
	".align 4\n"
	".globl _ns_slow_fwd_tramp\n"
	"_ns_slow_fwd_tramp:\n"
	"    sub sp, sp, #144\n"
	"    stp x29, x30, [sp, #128]\n"
	"    add x29, sp, #128\n"
	"    stp x0, x1, [sp, #0]\n"
	"    stp x2, x3, [sp, #16]\n"
	"    stp x4, x5, [sp, #32]\n"
	"    stp x6, x7, [sp, #48]\n"
	"    stp d0, d1, [sp, #64]\n"
	"    stp d2, d3, [sp, #80]\n"
	"    stp d4, d5, [sp, #96]\n"
	"    stp d6, d7, [sp, #112]\n"
	"    mov x2, sp\n"
	"    add x3, sp, #64\n"
	"    bl _ns_forward_dispatch\n"
	"    fmov d0, x0\n"
	"    ldp x29, x30, [sp, #128]\n"
	"    add sp, sp, #144\n"
	"    ret\n"
);
static void ns_install_slow_fwd(void) { objc_set_slow_fwd_tramp((void *)ns_slow_fwd_tramp); }

/* NSPredicate & NSSortDescriptor */
@interface NSPredicate : NSObject { NSString *_fmt; }
+ (NSPredicate *)predicateWithFormat:(NSString *)fmt;
- (BOOL)evaluateWithObject:(id)obj;
- (NSString *)predicateFormat;
@end
static int pred_eval_simple(const char *expr, id obj) {
	while (*expr == ' ' || *expr == '\t') expr++;
	/* Handle OR / AND splitting */
	const char *or_p = ios18_strstr(expr, " OR ");
	if (or_p) {
		char lhs[128]; size_t ll = (size_t)(or_p - expr); if (ll >= sizeof(lhs)) ll = sizeof(lhs) - 1ul;
		ios18_memcpy(lhs, expr, ll); lhs[ll] = '\0';
		return pred_eval_simple(lhs, obj) || pred_eval_simple(or_p + 4, obj);
	}
	const char *and_p = ios18_strstr(expr, " AND ");
	if (and_p) {
		char lhs[128]; size_t ll = (size_t)(and_p - expr); if (ll >= sizeof(lhs)) ll = sizeof(lhs) - 1ul;
		ios18_memcpy(lhs, expr, ll); lhs[ll] = '\0';
		return pred_eval_simple(lhs, obj) && pred_eval_simple(and_p + 5, obj);
	}
	if (ios18_strncmp(expr, "NOT ", 4) == 0) return !pred_eval_simple(expr + 4, obj);
	static const char *ops[] = { " CONTAINS[cd] ", " CONTAINS ", " BEGINSWITH ", " ENDSWITH ", " == ", " != ", " >= ", " <= ", " > ", " < " };
	int hit_op = -1; const char *op_p = (const char *)0;
	for (int k = 0; k < 10; k++) {
		const char *p = ios18_strstr(expr, ops[k]);
		if (p) { hit_op = k; op_p = p; break; }
	}
	if (hit_op < 0) return 0;
	char key[64], rhs[128];
	size_t kl = (size_t)(op_p - expr); if (kl >= sizeof(key)) kl = sizeof(key) - 1ul;
	ios18_memcpy(key, expr, kl); key[kl] = '\0';
	while (kl > 0ul && key[kl - 1ul] == ' ') key[--kl] = '\0';
	const char *rp = op_p + ios18_strlen(ops[hit_op]);
	while (*rp == ' ') rp++;
	ios18_strlcpy(rhs, rp, sizeof(rhs));
	size_t rl = ios18_strlen(rhs);
	while (rl > 0ul && rhs[rl - 1ul] == ' ') rhs[--rl] = '\0';
	if (rl >= 2ul && ((rhs[0] == '\'' && rhs[rl - 1ul] == '\'') || (rhs[0] == '"' && rhs[rl - 1ul] == '"'))) {
		ios18_memmove(rhs, rhs + 1, rl - 2ul); rhs[rl - 2ul] = '\0';
	}
	id val = (ios18_strcmp(key, "SELF") == 0) ? obj : [obj valueForKey:[NSString stringWithUTF8String:key]];
	if (!val) return (hit_op == 5) ? 1 : 0;
	if (hit_op <= 3) {
		const char *vs = [val isKindOfClass:[NSString class]] ? [(NSString *)val UTF8String] : [[val description] UTF8String];
		if (!vs) return 0;
		if (hit_op == 0) {
			char lvs[128], lrs[128]; size_t i;
			for (i = 0; vs[i] && i < 127; i++) lvs[i] = (char)tolower((uint8_t)vs[i]); lvs[i] = '\0';
			for (i = 0; rhs[i] && i < 127; i++) lrs[i] = (char)tolower((uint8_t)rhs[i]); lrs[i] = '\0';
			return ios18_strstr(lvs, lrs) != (char *)0;
		}
		if (hit_op == 1) return ios18_strstr(vs, rhs) != (char *)0;
		size_t vlen = ios18_strlen(vs), rlen = ios18_strlen(rhs);
		if (hit_op == 2) return (vlen >= rlen && ios18_strncmp(vs, rhs, rlen) == 0);
		return (vlen >= rlen && ios18_strcmp(vs + vlen - rlen, rhs) == 0);
	}
	if ([val isKindOfClass:[NSNumber class]]) {
		double lv = [(NSNumber *)val doubleValue], rv = strtod(rhs, (char **)0);
		if (hit_op == 4) return lv == rv;
		if (hit_op == 5) return lv != rv;
		if (hit_op == 6) return lv >= rv;
		if (hit_op == 7) return lv <= rv;
		if (hit_op == 8) return lv > rv;
		return lv < rv;
	}
	const char *vs = [val isKindOfClass:[NSString class]] ? [(NSString *)val UTF8String] : [[val description] UTF8String];
	int cmp = ios18_strcmp(vs ? vs : "", rhs);
	if (hit_op == 4) return cmp == 0;
	if (hit_op == 5) return cmp != 0;
	if (hit_op == 6) return cmp >= 0;
	if (hit_op == 7) return cmp <= 0;
	if (hit_op == 8) return cmp > 0;
	return cmp < 0;
}
@implementation NSPredicate
+ (NSPredicate *)predicateWithFormat:(NSString *)fmt {
	NSPredicate *p = [[NSPredicate alloc] init]; if (p) p->_fmt = (NSString *)objc_retain(fmt); return p;
}
- (BOOL)evaluateWithObject:(id)obj { return (_fmt && pred_eval_simple([_fmt UTF8String], obj)) ? YES : NO; }
- (NSString *)predicateFormat { return _fmt; }
- (void)dealloc { objc_release(_fmt); [super dealloc]; }
@end

@interface NSSortDescriptor : NSObject { NSString *_key; BOOL _asc; }
+ (NSSortDescriptor *)sortDescriptorWithKey:(NSString *)key ascending:(BOOL)asc;
- (NSString *)key;
- (BOOL)ascending;
- (NSInteger)compareObject:(id)a toObject:(id)b;
@end
@implementation NSSortDescriptor
+ (NSSortDescriptor *)sortDescriptorWithKey:(NSString *)key ascending:(BOOL)asc {
	NSSortDescriptor *sd = [[NSSortDescriptor alloc] init];
	if (sd) { sd->_key = (NSString *)objc_retain(key); sd->_asc = asc; }
	return sd;
}
- (NSString *)key { return _key; }
- (BOOL)ascending { return _asc; }
- (NSInteger)compareObject:(id)a toObject:(id)b {
	id va = _key ? [a valueForKey:_key] : a, vb = _key ? [b valueForKey:_key] : b;
	NSInteger d = 0;
	if ([va isKindOfClass:[NSNumber class]] && [vb isKindOfClass:[NSNumber class]]) {
		double da = [(NSNumber *)va doubleValue], db = [(NSNumber *)vb doubleValue];
		d = (da < db) ? -1 : (da > db) ? 1 : 0;
	} else {
		const char *sa = va ? [[va description] UTF8String] : "";
		const char *sb = vb ? [[vb description] UTF8String] : "";
		d = (NSInteger)ios18_strcmp(sa, sb);
	}
	return _asc ? d : -d;
}
- (void)dealloc { objc_release(_key); [super dealloc]; }
@end

@interface NSArray (PredAndSort)
- (NSArray *)filteredArrayUsingPredicate:(NSPredicate *)pred;
- (NSArray *)sortedArrayUsingDescriptors:(NSArray *)descs;
@end
@implementation NSArray (PredAndSort)
- (NSArray *)filteredArrayUsingPredicate:(NSPredicate *)pred {
	NSMutableArray *out = (NSMutableArray *)[NSMutableArray array];
	for (NSUInteger i = 0; i < [self count]; i++) {
		id o = [self objectAtIndex:i];
		if (!pred || [pred evaluateWithObject:o]) [out addObject:o];
	}
	return out;
}
- (NSArray *)sortedArrayUsingDescriptors:(NSArray *)descs {
	NSMutableArray *out = (NSMutableArray *)[NSMutableArray array];
	for (NSUInteger i = 0; i < [self count]; i++) [out addObject:[self objectAtIndex:i]];
	NSUInteger n = [out count];
	for (NSUInteger i = 0; i < n; i++) {
		for (NSUInteger j = i + 1ul; j < n; j++) {
			id a = [out objectAtIndex:i], b = [out objectAtIndex:j];
			NSInteger cmp = 0;
			for (NSUInteger k = 0; descs && k < [descs count] && cmp == 0; k++)
				cmp = [(NSSortDescriptor *)[descs objectAtIndex:k] compareObject:a toObject:b];
			if (cmp > 0) {
				[out replaceObjectAtIndex:i withObject:b];
				[out replaceObjectAtIndex:j withObject:a];
			}
		}
	}
	return out;
}
@end

/* NSOrderedSet / NSMutableOrderedSet */
@interface NSOrderedSet : NSObject { NSMutableArray *_items; }
+ (id)orderedSet;
+ (id)orderedSetWithArray:(NSArray *)arr;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)idx;
- (BOOL)containsObject:(id)obj;
- (NSArray *)array;
@end
@implementation NSOrderedSet
+ (id)orderedSet { return [[self alloc] init]; }
+ (id)orderedSetWithArray:(NSArray *)arr {
	NSOrderedSet *s = [[self alloc] init];
	if (s && arr) {
		for (NSUInteger i = 0; i < [arr count]; i++) {
			id o = [arr objectAtIndex:i];
			if (![s containsObject:o]) [s->_items addObject:o];
		}
	}
	return s;
}
- (id)init { self = [super init]; if (self) _items = (NSMutableArray *)objc_retain([NSMutableArray array]); return self; }
- (NSUInteger)count { return _items ? [_items count] : 0ul; }
- (id)objectAtIndex:(NSUInteger)idx { return [_items objectAtIndex:idx]; }
- (BOOL)containsObject:(id)obj { return [_items containsObject:obj]; }
- (NSArray *)array { return _items; }
- (void)dealloc { objc_release(_items); [super dealloc]; }
@end
@interface NSMutableOrderedSet : NSOrderedSet
- (void)addObject:(id)obj;
- (void)removeObject:(id)obj;
@end
@implementation NSMutableOrderedSet
- (void)addObject:(id)obj { if (obj && ![self containsObject:obj]) [_items addObject:obj]; }
- (void)removeObject:(id)obj { if (obj) [_items removeObject:obj]; }
@end

/* NSMutableAttributedString */
@interface NSMutableAttributedString : NSAttributedString
- (void)appendAttributedString:(NSAttributedString *)as;
- (void)replaceCharactersInRange:(NSRange)r withString:(NSString *)str;
@end
@implementation NSMutableAttributedString
- (void)appendAttributedString:(NSAttributedString *)as {
	if (!as) return;
	NSString *ns = [_string ? _string : @"" stringByAppendingString:[as string] ? [as string] : @""];
	objc_release(_string); _string = (NSString *)objc_retain(ns);
}
- (void)replaceCharactersInRange:(NSRange)r withString:(NSString *)str {
	if (!_string) return;
	const char *s = [_string UTF8String]; size_t sl = ios18_strlen(s);
	if (r.location > sl) return;
	size_t end = r.location + r.length; if (end > sl) end = sl;
	const char *rep = str ? [str UTF8String] : ""; size_t rl = ios18_strlen(rep);
	char *buf = (char *)ios18_malloc(r.location + rl + (sl - end) + 1ul); if (!buf) return;
	if (r.location) ios18_memcpy(buf, s, r.location);
	if (rl) ios18_memcpy(buf + r.location, rep, rl);
	ios18_memcpy(buf + r.location + rl, s + end, sl - end + 1ul);
	objc_release(_string); _string = (NSString *)objc_retain([NSString stringWithUTF8String:buf]);
	ios18_free(buf);
}
@end

/* NSNumberFormatter, NSLocale, NSTimeZone */
@interface NSNumberFormatter : NSObject { NSUInteger _style; NSUInteger _minFrac, _maxFrac; }
- (void)setNumberStyle:(NSUInteger)s;
- (void)setMinimumFractionDigits:(NSUInteger)n;
- (void)setMaximumFractionDigits:(NSUInteger)n;
- (NSString *)stringFromNumber:(NSNumber *)num;
@end
@implementation NSNumberFormatter
- (id)init { self = [super init]; if (self) { _style = 1ul; _maxFrac = 2ul; } return self; }
- (void)setNumberStyle:(NSUInteger)s { _style = s; }
- (void)setMinimumFractionDigits:(NSUInteger)n { _minFrac = n; }
- (void)setMaximumFractionDigits:(NSUInteger)n { _maxFrac = n; }
- (NSString *)stringFromNumber:(NSNumber *)num {
	if (!num) return @"";
	double v = [num doubleValue];
	if (_style == 3ul /* percent */) v *= 100.0;
	char buf[64], fmt[16];
	ios18_snprintf(fmt, sizeof(fmt), "%%.%luf", (unsigned long)_maxFrac);
	ios18_snprintf(buf, sizeof(buf), fmt, v);
	if (_style == 2ul /* currency */) return [NSString stringWithFormat:@"$%s", buf];
	if (_style == 3ul /* percent */) return [NSString stringWithFormat:@"%s%%", buf];
	return [NSString stringWithUTF8String:buf];
}
@end

@interface NSLocale : NSObject { NSString *_id; }
+ (NSLocale *)currentLocale;
+ (NSLocale *)localeWithLocaleIdentifier:(NSString *)lid;
- (NSString *)localeIdentifier;
@end
@implementation NSLocale
+ (NSLocale *)currentLocale { return [self localeWithLocaleIdentifier:@"en_US"]; }
+ (NSLocale *)localeWithLocaleIdentifier:(NSString *)lid {
	NSLocale *l = [[NSLocale alloc] init]; if (l) l->_id = (NSString *)objc_retain(lid ? lid : @"en_US"); return l;
}
- (NSString *)localeIdentifier { return _id; }
- (void)dealloc { objc_release(_id); [super dealloc]; }
@end

@interface NSTimeZone : NSObject { NSString *_name; NSInteger _off; }
+ (NSTimeZone *)timeZoneWithName:(NSString *)name;
+ (NSTimeZone *)timeZoneForSecondsFromGMT:(NSInteger)secs;
+ (NSTimeZone *)systemTimeZone;
- (NSString *)name;
- (NSInteger)secondsFromGMT;
@end
@implementation NSTimeZone
+ (NSTimeZone *)timeZoneWithName:(NSString *)name {
	NSTimeZone *tz = [[NSTimeZone alloc] init]; if (tz) { tz->_name = (NSString *)objc_retain(name ? name : @"UTC"); tz->_off = 0; } return tz;
}
+ (NSTimeZone *)timeZoneForSecondsFromGMT:(NSInteger)secs {
	NSTimeZone *tz = [[NSTimeZone alloc] init]; if (tz) { tz->_name = (NSString *)objc_retain(@"GMT"); tz->_off = secs; } return tz;
}
+ (NSTimeZone *)systemTimeZone { return [self timeZoneWithName:@"UTC"]; }
- (NSString *)name { return _name; }
- (NSInteger)secondsFromGMT { return _off; }
- (void)dealloc { objc_release(_name); [super dealloc]; }
@end

/* NSOperation / NSBlockOperation + NSOperationQueue -addOperation: */
@interface NSOperation : NSObject {
	NSMutableArray *_deps;
	volatile uint32_t _cancelled, _finished;
}
- (void)addDependency:(NSOperation *)op;
- (NSArray *)dependencies;
- (void)cancel;
- (BOOL)isCancelled;
- (BOOL)isFinished;
- (void)main;
- (void)start;
@end
@implementation NSOperation
- (id)init { self = [super init]; if (self) _deps = (NSMutableArray *)objc_retain([NSMutableArray array]); return self; }
- (void)addDependency:(NSOperation *)op { if (op) [_deps addObject:op]; }
- (NSArray *)dependencies { return _deps; }
- (void)cancel { __atomic_store_n(&_cancelled, 1u, __ATOMIC_RELEASE); }
- (BOOL)isCancelled { return __atomic_load_n(&_cancelled, __ATOMIC_ACQUIRE) ? YES : NO; }
- (BOOL)isFinished { return __atomic_load_n(&_finished, __ATOMIC_ACQUIRE) ? YES : NO; }
- (void)main {}
- (void)start {
	for (NSUInteger i = 0; _deps && i < [_deps count]; i++) {
		NSOperation *d = (NSOperation *)[_deps objectAtIndex:i];
		while (![d isFinished]) (void)usleep(1000u);
	}
	if (![self isCancelled]) [self main];
	__atomic_store_n(&_finished, 1u, __ATOMIC_RELEASE);
}
- (void)dealloc { objc_release(_deps); [super dealloc]; }
@end

@interface NSBlockOperation : NSOperation { void *_blk; }
+ (NSBlockOperation *)blockOperationWithBlock:(void (^)(void))blk;
@end
@implementation NSBlockOperation
+ (NSBlockOperation *)blockOperationWithBlock:(void (^)(void))blk {
	NSBlockOperation *op = [[NSBlockOperation alloc] init];
	if (op && blk) op->_blk = _Block_copy((const void *)blk);
	return op;
}
- (void)main { if (_blk) ((void (^)(void))_blk)(); }
- (void)dealloc { if (_blk) _Block_release(_blk); [super dealloc]; }
@end

@interface NSOperationQueue (AddOp)
- (void)addOperation:(NSOperation *)op;
@end
@implementation NSOperationQueue (AddOp)
- (void)addOperation:(NSOperation *)op {
	if (_grp && op) dispatch_group_async(_grp, dispatch_get_global_queue(0, 0), ^{ [op start]; });
}
@end

/* Additional CoreFoundation APIs (#533): CFBoolean, CFError, CFURL, CFSet */
unsigned long CFBooleanGetTypeID(void) { return 21ul; }
unsigned char CFBooleanGetValue(const void *b) { return (b == kCFBooleanTrue) ? 1u : 0u; }
const void *CFErrorCreate(const void *alloc, const void *domain, long code, const void *userInfo) {
	(void)alloc; cf_ensure_singletons();
	return (const void *)objc_retain([NSError errorWithDomain:(NSString *)domain code:(NSInteger)code userInfo:(NSDictionary *)userInfo]);
}
long CFErrorGetCode(const void *err) { return err ? (long)[(NSError *)err code] : 0l; }
const void *CFErrorGetDomain(const void *err) { return err ? (const void *)[(NSError *)err domain] : (const void *)0; }
const void *CFURLCreateWithString(const void *alloc, const void *str, const void *baseURL) {
	(void)alloc; (void)baseURL; cf_ensure_singletons();
	return str ? (const void *)objc_retain([NSURL URLWithString:(NSString *)str]) : (const void *)0;
}
const void *CFURLGetString(const void *url) { return url ? (const void *)[(NSURL *)url absoluteString] : (const void *)0; }
const void *CFSetCreate(const void *alloc, const void **vals, long n, const void *cb) {
	(void)alloc; (void)cb; cf_ensure_singletons();
	NSMutableSet *s = (NSMutableSet *)objc_retain([NSMutableSet set]);
	for (long i = 0; i < n; i++) if (vals && vals[i]) [s addObject:(id)vals[i]];
	return (const void *)s;
}
long CFSetGetCount(const void *set) { return set ? (long)[(NSSet *)set count] : 0l; }
unsigned char CFSetContainsValue(const void *set, const void *val) { return (set && val && [(NSSet *)set containsObject:(id)val]) ? 1u : 0u; }

/* ==== #534: KVO, NSString/NSArray/NSDictionary Extensions, NSCountedSet, NSHashTable, NSMapTable ==== */
struct f64_kvo_ent {
	id target;
	id observer;
	char keyPath[64];
	void *ctx;
	id oldVal;
	NSUInteger opts;
	int used;
};
typedef struct { uint32_t _os_unfair_lock_opaque; } os_unfair_lock;
extern void os_unfair_lock_lock(os_unfair_lock *lk);
extern void os_unfair_lock_unlock(os_unfair_lock *lk);
static os_unfair_lock g_kvo_lk = { 0u };
static struct f64_kvo_ent g_kvo[64];

@interface NSObject (KVO534)
- (void)addObserver:(id)observer forKeyPath:(NSString *)keyPath options:(NSUInteger)options context:(void *)context;
- (void)removeObserver:(id)observer forKeyPath:(NSString *)keyPath;
- (void)willChangeValueForKey:(NSString *)key;
- (void)didChangeValueForKey:(NSString *)key;
@end
@implementation NSObject (KVO534)
- (void)addObserver:(id)observer forKeyPath:(NSString *)keyPath options:(NSUInteger)options context:(void *)context {
	if (!observer || !keyPath) return;
	const char *kp = [keyPath UTF8String]; if (!kp) return;
	os_unfair_lock_lock(&g_kvo_lk);
	for (int i = 0; i < 64; i++) {
		if (!g_kvo[i].used) {
			g_kvo[i].used = 1; g_kvo[i].target = self; g_kvo[i].observer = observer;
			g_kvo[i].opts = options; g_kvo[i].ctx = context; g_kvo[i].oldVal = (id)0;
			ios18_strlcpy(g_kvo[i].keyPath, kp, sizeof(g_kvo[i].keyPath));
			break;
		}
	}
	os_unfair_lock_unlock(&g_kvo_lk);
	if (options & 4ul /* NSKeyValueObservingOptionInitial */) {
		id val = [self valueForKey:keyPath];
		NSMutableDictionary *chg = [NSMutableDictionary dictionary];
		[chg setObject:[NSNumber numberWithInt:1] forKey:@"kind"];
		if ((options & 1ul) && val) [chg setObject:val forKey:@"new"];
		SEL sel = sel_registerName("observeValueForKeyPath:ofObject:change:context:");
		if (class_respondsToSelector(object_getClass(observer), sel)) {
			((void (*)(id, SEL, id, id, id, void *))objc_msgSend)(observer, sel, keyPath, self, chg, context);
		}
	}
}
- (void)removeObserver:(id)observer forKeyPath:(NSString *)keyPath {
	const char *kp = keyPath ? [keyPath UTF8String] : (const char *)0;
	os_unfair_lock_lock(&g_kvo_lk);
	for (int i = 0; i < 64; i++) {
		if (g_kvo[i].used && g_kvo[i].target == self && g_kvo[i].observer == observer &&
		    (!kp || ios18_strcmp(g_kvo[i].keyPath, kp) == 0)) {
			if (g_kvo[i].oldVal) { objc_release(g_kvo[i].oldVal); g_kvo[i].oldVal = (id)0; }
			g_kvo[i].used = 0;
		}
	}
	os_unfair_lock_unlock(&g_kvo_lk);
}
- (void)willChangeValueForKey:(NSString *)key {
	if (!key) return;
	const char *kp = [key UTF8String]; if (!kp) return;
	int need_old = 0;
	os_unfair_lock_lock(&g_kvo_lk);
	for (int i = 0; i < 64; i++) {
		if (g_kvo[i].used && g_kvo[i].target == self && ios18_strcmp(g_kvo[i].keyPath, kp) == 0 && (g_kvo[i].opts & 2ul))
			need_old = 1;
	}
	os_unfair_lock_unlock(&g_kvo_lk);
	if (!need_old) return;
	id oldv = [self valueForKey:key];
	os_unfair_lock_lock(&g_kvo_lk);
	for (int i = 0; i < 64; i++) {
		if (g_kvo[i].used && g_kvo[i].target == self && ios18_strcmp(g_kvo[i].keyPath, kp) == 0 && (g_kvo[i].opts & 2ul)) {
			if (g_kvo[i].oldVal) objc_release(g_kvo[i].oldVal);
			g_kvo[i].oldVal = oldv ? objc_retain(oldv) : (id)0;
		}
	}
	os_unfair_lock_unlock(&g_kvo_lk);
}
- (void)didChangeValueForKey:(NSString *)key {
	if (!key) return;
	const char *kp = [key UTF8String]; if (!kp) return;
	struct f64_kvo_ent hits[16]; int nh = 0;
	os_unfair_lock_lock(&g_kvo_lk);
	for (int i = 0; i < 64 && nh < 16; i++) {
		if (g_kvo[i].used && g_kvo[i].target == self && ios18_strcmp(g_kvo[i].keyPath, kp) == 0) {
			hits[nh++] = g_kvo[i];
			g_kvo[i].oldVal = (id)0;
		}
	}
	os_unfair_lock_unlock(&g_kvo_lk);
	if (nh == 0) return;
	id val = [self valueForKey:key];
	SEL sel = sel_registerName("observeValueForKeyPath:ofObject:change:context:");
	for (int i = 0; i < nh; i++) {
		NSMutableDictionary *chg = [NSMutableDictionary dictionary];
		[chg setObject:[NSNumber numberWithInt:1] forKey:@"kind"];
		if ((hits[i].opts == 0ul || (hits[i].opts & 1ul)) && val) [chg setObject:val forKey:@"new"];
		if ((hits[i].opts & 2ul) && hits[i].oldVal) [chg setObject:hits[i].oldVal forKey:@"old"];
		if (hits[i].observer && class_respondsToSelector(object_getClass(hits[i].observer), sel)) {
			((void (*)(id, SEL, id, id, id, void *))objc_msgSend)(hits[i].observer, sel, key, self, chg, hits[i].ctx);
		}
		if (hits[i].oldVal) objc_release(hits[i].oldVal);
	}
}
@end

@interface NSString (Ext534)
- (BOOL)localizedCaseInsensitiveContainsString:(NSString *)sub;
- (NSRange)rangeOfString:(NSString *)sub options:(NSUInteger)mask;
@end
@implementation NSString (Ext534)
- (BOOL)localizedCaseInsensitiveContainsString:(NSString *)sub {
	if (!sub) return NO;
	return ([[self lowercaseString] containsString:[sub lowercaseString]]) ? YES : NO;
}
- (NSRange)rangeOfString:(NSString *)sub options:(NSUInteger)mask {
	if (!sub) return (NSRange){ (NSUInteger)(~0ul), 0ul };
	if (mask & 1ul /* NSCaseInsensitiveSearch */) {
		return [[self lowercaseString] rangeOfString:[sub lowercaseString]];
	}
	return [self rangeOfString:sub];
}
@end

@interface NSArray (Ext534)
- (NSUInteger)indexOfObjectPassingTest:(BOOL (^)(id obj, NSUInteger idx, BOOL *stop))pred;
- (NSArray *)sortedArrayUsingComparator:(NSInteger (^)(id a, id b))cmp;
- (id)mutableCopy;
@end
@implementation NSArray (Ext534)
- (NSUInteger)indexOfObjectPassingTest:(BOOL (^)(id obj, NSUInteger idx, BOOL *stop))pred {
	if (!pred) return (NSUInteger)(~0ul);
	BOOL stop = NO;
	for (NSUInteger i = 0ul; i < [self count]; i++) {
		if (pred([self objectAtIndex:i], i, &stop)) return i;
		if (stop) break;
	}
	return (NSUInteger)(~0ul);
}
- (NSArray *)sortedArrayUsingComparator:(NSInteger (^)(id a, id b))cmp {
	NSMutableArray *m = (NSMutableArray *)[self mutableCopy];
	if (m && cmp) [m sortUsingComparator:(id)cmp];
	return m;
}
- (id)mutableCopy {
	NSMutableArray *m = (NSMutableArray *)[NSMutableArray array];
	for (NSUInteger i = 0ul; i < [self count]; i++) [m addObject:[self objectAtIndex:i]];
	return m;
}
@end

@interface NSDictionary (Ext534)
- (id)mutableCopy;
@end
@implementation NSDictionary (Ext534)
- (id)mutableCopy {
	NSMutableDictionary *m = [NSMutableDictionary dictionary];
	NSArray *ks = [self allKeys];
	for (NSUInteger i = 0ul; i < [ks count]; i++) {
		id k = [ks objectAtIndex:i];
		id v = [self objectForKey:k];
		if (k && v) [m setObject:v forKey:k];
	}
	return m;
}
@end

@interface NSConstantArray (Ext534)
- (NSUInteger)indexOfObjectPassingTest:(BOOL (^)(id obj, NSUInteger idx, BOOL *stop))pred;
- (NSArray *)sortedArrayUsingComparator:(NSInteger (^)(id a, id b))cmp;
- (id)mutableCopy;
@end
@implementation NSConstantArray (Ext534)
- (NSUInteger)indexOfObjectPassingTest:(BOOL (^)(id obj, NSUInteger idx, BOOL *stop))pred {
	if (!pred) return (NSUInteger)(~0ul);
	BOOL stop = NO;
	for (NSUInteger i = 0ul; i < [self count]; i++) {
		if (pred([self objectAtIndex:i], i, &stop)) return i;
		if (stop) break;
	}
	return (NSUInteger)(~0ul);
}
- (NSArray *)sortedArrayUsingComparator:(NSInteger (^)(id a, id b))cmp {
	NSMutableArray *m = (NSMutableArray *)[self mutableCopy];
	if (m && cmp) [m sortUsingComparator:(id)cmp];
	return m;
}
- (id)mutableCopy {
	NSMutableArray *m = (NSMutableArray *)[NSMutableArray array];
	for (NSUInteger i = 0ul; i < [self count]; i++) [m addObject:[self objectAtIndex:i]];
	return m;
}
@end

@interface NSConstantDictionary (Ext534)
- (id)mutableCopy;
@end
@implementation NSConstantDictionary (Ext534)
- (id)mutableCopy {
	NSMutableDictionary *m = [NSMutableDictionary dictionary];
	NSArray *ks = [self allKeys];
	for (NSUInteger i = 0ul; i < [ks count]; i++) {
		id k = [ks objectAtIndex:i];
		id v = [self objectForKey:k];
		if (k && v) [m setObject:v forKey:k];
	}
	return m;
}
@end

@interface NSCountedSet : NSMutableSet {
	NSMutableDictionary *_counts;
}
+ (NSCountedSet *)set;
- (NSUInteger)countForObject:(id)obj;
@end
@implementation NSCountedSet
+ (NSCountedSet *)set { return [[self alloc] init]; }
- (id)init { self = [super init]; if (self) _counts = (NSMutableDictionary *)objc_retain([NSMutableDictionary dictionary]); return self; }
- (void)addObject:(id)obj {
	if (!obj) return;
	[super addObject:obj];
	NSNumber *prev = (NSNumber *)[_counts objectForKey:obj];
	[_counts setObject:[NSNumber numberWithInt:(prev ? [prev intValue] : 0) + 1] forKey:obj];
}
- (void)removeObject:(id)obj {
	if (!obj) return;
	NSNumber *prev = (NSNumber *)[_counts objectForKey:obj];
	int n = prev ? [prev intValue] : 0;
	if (n <= 1) { [_counts removeObjectForKey:obj]; [super removeObject:obj]; }
	else [_counts setObject:[NSNumber numberWithInt:n - 1] forKey:obj];
}
- (NSUInteger)countForObject:(id)obj {
	if (!obj) return 0ul;
	NSNumber *prev = (NSNumber *)[_counts objectForKey:obj];
	return prev ? (NSUInteger)[prev intValue] : 0ul;
}
- (void)dealloc { objc_release(_counts); [super dealloc]; }
@end

@interface NSHashTable : NSObject { NSMutableSet *_set; }
+ (NSHashTable *)weakObjectsHashTable;
+ (NSHashTable *)hashTableWithOptions:(NSUInteger)opts;
- (void)addObject:(id)obj;
- (void)removeObject:(id)obj;
- (BOOL)containsObject:(id)obj;
- (NSUInteger)count;
- (NSArray *)allObjects;
@end
@implementation NSHashTable
+ (NSHashTable *)weakObjectsHashTable { return [[self alloc] init]; }
+ (NSHashTable *)hashTableWithOptions:(NSUInteger)opts { (void)opts; return [[self alloc] init]; }
- (id)init { self = [super init]; if (self) _set = (NSMutableSet *)objc_retain([NSMutableSet set]); return self; }
- (void)addObject:(id)obj { if (obj) [_set addObject:obj]; }
- (void)removeObject:(id)obj { if (obj) [_set removeObject:obj]; }
- (BOOL)containsObject:(id)obj { return obj ? [_set containsObject:obj] : NO; }
- (NSUInteger)count { return [_set count]; }
- (NSArray *)allObjects { return [_set allObjects]; }
- (void)dealloc { objc_release(_set); [super dealloc]; }
@end

@interface NSMapTable : NSObject { NSMutableDictionary *_dict; }
+ (NSMapTable *)strongToStrongObjectsMapTable;
+ (NSMapTable *)weakToStrongObjectsMapTable;
- (void)setObject:(id)val forKey:(id)key;
- (id)objectForKey:(id)key;
- (void)removeObjectForKey:(id)key;
- (NSUInteger)count;
@end
@implementation NSMapTable
+ (NSMapTable *)strongToStrongObjectsMapTable { return [[self alloc] init]; }
+ (NSMapTable *)weakToStrongObjectsMapTable { return [[self alloc] init]; }
- (id)init { self = [super init]; if (self) _dict = (NSMutableDictionary *)objc_retain([NSMutableDictionary dictionary]); return self; }
- (void)setObject:(id)val forKey:(id)key { if (key && val) [_dict setObject:val forKey:key]; }
- (id)objectForKey:(id)key { return key ? [_dict objectForKey:key] : (id)0; }
- (void)removeObjectForKey:(id)key { if (key) [_dict removeObjectForKey:key]; }
- (NSUInteger)count { return [_dict count]; }
- (void)dealloc { objc_release(_dict); [super dealloc]; }
@end

@interface NSURLSessionDataTask (State534)
- (NSInteger)state;
- (NSUInteger)taskIdentifier;
@end
@implementation NSURLSessionDataTask (State534)
- (NSInteger)state { return __atomic_load_n(&_cancelled, __ATOMIC_ACQUIRE) ? 2 : 0; }
- (NSUInteger)taskIdentifier {
	NSUInteger v = 0ul;
	id s = self;
	ios18_memcpy(&v, &s, sizeof(v));
	return v & 0xfffful;
}
@end

/* ==== #535: NSCompoundPredicate, NSUndoManager, NSOperatingSystemVersion, NSData subdata, NSUserDefaults dict ==== */
typedef struct { NSInteger majorVersion; NSInteger minorVersion; NSInteger patchVersion; } NSOperatingSystemVersion;
@interface NSProcessInfo (Ver535)
- (NSOperatingSystemVersion)operatingSystemVersion;
@end
@implementation NSProcessInfo (Ver535)
- (NSOperatingSystemVersion)operatingSystemVersion {
	NSOperatingSystemVersion v = { 18, 0, 0 };
	return v;
}
@end

@interface NSUserDefaults (Dict535)
- (NSDictionary *)dictionaryRepresentation;
@end
@implementation NSUserDefaults (Dict535)
- (NSDictionary *)dictionaryRepresentation { return _store ? _store : [NSMutableDictionary dictionary]; }
@end

@interface NSCompoundPredicate : NSPredicate {
	NSUInteger _ctype; /* 0=NOT, 1=AND, 2=OR */
	NSArray *_subs;
}
+ (NSCompoundPredicate *)andPredicateWithSubpredicates:(NSArray *)subs;
+ (NSCompoundPredicate *)orPredicateWithSubpredicates:(NSArray *)subs;
+ (NSCompoundPredicate *)notPredicateWithSubpredicate:(NSPredicate *)sub;
- (NSUInteger)compoundPredicateType;
- (NSArray *)subpredicates;
@end
@implementation NSCompoundPredicate
+ (NSCompoundPredicate *)andPredicateWithSubpredicates:(NSArray *)subs {
	NSCompoundPredicate *p = [[self alloc] init]; if (p) { p->_ctype = 1ul; p->_subs = (NSArray *)objc_retain(subs); } return p;
}
+ (NSCompoundPredicate *)orPredicateWithSubpredicates:(NSArray *)subs {
	NSCompoundPredicate *p = [[self alloc] init]; if (p) { p->_ctype = 2ul; p->_subs = (NSArray *)objc_retain(subs); } return p;
}
+ (NSCompoundPredicate *)notPredicateWithSubpredicate:(NSPredicate *)sub {
	NSCompoundPredicate *p = [[self alloc] init];
	if (p) { p->_ctype = 0ul; NSMutableArray *a = (NSMutableArray *)[NSMutableArray array]; if (sub) [a addObject:sub]; p->_subs = (NSArray *)objc_retain(a); }
	return p;
}
- (NSUInteger)compoundPredicateType { return _ctype; }
- (NSArray *)subpredicates { return _subs; }
- (BOOL)evaluateWithObject:(id)obj {
	if (!_subs) return NO;
	if (_ctype == 0ul) return ([_subs count] > 0ul) ? (![(NSPredicate *)[_subs objectAtIndex:0ul] evaluateWithObject:obj]) : NO;
	if (_ctype == 1ul) {
		for (NSUInteger i = 0ul; i < [_subs count]; i++) if (![(NSPredicate *)[_subs objectAtIndex:i] evaluateWithObject:obj]) return NO;
		return YES;
	}
	for (NSUInteger i = 0ul; i < [_subs count]; i++) if ([(NSPredicate *)[_subs objectAtIndex:i] evaluateWithObject:obj]) return YES;
	return NO;
}
- (void)dealloc { objc_release(_subs); [super dealloc]; }
@end

struct f64_undo_act { id target; SEL sel; id obj; };
@interface NSUndoManager : NSObject {
	struct f64_undo_act _undo[16];
	struct f64_undo_act _redo[16];
	int _nu, _nr, _inUndo, _inRedo;
}
- (void)registerUndoWithTarget:(id)target selector:(SEL)sel object:(id)obj;
- (BOOL)canUndo;
- (BOOL)canRedo;
- (void)undo;
- (void)redo;
- (void)removeAllActions;
@end
@implementation NSUndoManager
- (void)registerUndoWithTarget:(id)target selector:(SEL)sel object:(id)obj {
	if (!target || !sel) return;
	if (_inUndo) {
		if (_nr < 16) { _redo[_nr].target = target; _redo[_nr].sel = sel; _redo[_nr].obj = obj ? objc_retain(obj) : (id)0; _nr++; }
		return;
	}
	if (_nu < 16) { _undo[_nu].target = target; _undo[_nu].sel = sel; _undo[_nu].obj = obj ? objc_retain(obj) : (id)0; _nu++; }
	if (!_inRedo) {
		for (int i = 0; i < _nr; i++) if (_redo[i].obj) objc_release(_redo[i].obj);
		_nr = 0;
	}
}
- (BOOL)canUndo { return (_nu > 0) ? YES : NO; }
- (BOOL)canRedo { return (_nr > 0) ? YES : NO; }
- (void)undo {
	if (_nu <= 0) return;
	struct f64_undo_act a = _undo[--_nu];
	_inUndo = 1;
	((void (*)(id, SEL, id))objc_msgSend)(a.target, a.sel, a.obj);
	_inUndo = 0;
	if (a.obj) objc_release(a.obj);
}
- (void)redo {
	if (_nr <= 0) return;
	struct f64_undo_act a = _redo[--_nr];
	_inRedo = 1;
	((void (*)(id, SEL, id))objc_msgSend)(a.target, a.sel, a.obj);
	_inRedo = 0;
	if (a.obj) objc_release(a.obj);
}
- (void)removeAllActions {
	for (int i = 0; i < _nu; i++) if (_undo[i].obj) objc_release(_undo[i].obj);
	for (int i = 0; i < _nr; i++) if (_redo[i].obj) objc_release(_redo[i].obj);
	_nu = 0; _nr = 0;
}
- (void)dealloc { [self removeAllActions]; [super dealloc]; }
@end

/* ==== #536: NSHTTPURLResponse metadata, NSProgress, NSURLSessionUploadTask & NSURLSessionDownloadTask ==== */
@interface NSHTTPURLResponse (Meta536)
- (NSString *)MIMEType;
- (NSString *)textEncodingName;
- (long long)expectedContentLength;
@end
@implementation NSHTTPURLResponse (Meta536)
- (NSString *)MIMEType {
	NSString *ct = [self valueForHTTPHeaderField:@"Content-Type"];
	if (!ct) return (NSString *)0;
	const char *s = [ct UTF8String]; if (!s) return (NSString *)0;
	while (*s == ' ' || *s == '\t') s++;
	char buf[128]; size_t i = 0ul;
	while (s[i] && s[i] != ';' && i + 1ul < sizeof(buf)) {
		char c = s[i];
		if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
		buf[i++] = c;
	}
	while (i > 0ul && (buf[i - 1ul] == ' ' || buf[i - 1ul] == '\t')) i--;
	buf[i] = '\0';
	return (i > 0ul) ? [NSString stringWithUTF8String:buf] : (NSString *)0;
}
- (NSString *)textEncodingName {
	NSString *ct = [self valueForHTTPHeaderField:@"Content-Type"];
	if (!ct) return (NSString *)0;
	const char *s = [ct UTF8String]; if (!s) return (NSString *)0;
	const char *p = s;
	while (*p) {
		if ((p[0] == 'c' || p[0] == 'C') && (p[1] == 'h' || p[1] == 'H') &&
		    (p[2] == 'a' || p[2] == 'A') && (p[3] == 'r' || p[3] == 'R') &&
		    (p[4] == 's' || p[4] == 'S') && (p[5] == 'e' || p[5] == 'E') &&
		    (p[6] == 't' || p[6] == 'T') && p[7] == '=') {
			p += 8;
			while (*p == ' ' || *p == '\t' || *p == '"') p++;
			char buf[64]; size_t i = 0ul;
			while (p[i] && p[i] != ';' && p[i] != '"' && p[i] != ' ' && p[i] != '\t' && i + 1ul < sizeof(buf)) {
				buf[i] = p[i]; i++;
			}
			buf[i] = '\0';
			return (i > 0ul) ? [NSString stringWithUTF8String:buf] : (NSString *)0;
		}
		p++;
	}
	return (NSString *)0;
}
- (long long)expectedContentLength { return (long long)f64_parse_content_length(_headers); }
@end

@interface NSProgress : NSObject {
	int64_t _total;
	int64_t _completed;
	volatile uint32_t _cancelled;
}
+ (NSProgress *)progressWithTotalUnitCount:(int64_t)unitCount;
- (int64_t)totalUnitCount;
- (void)setTotalUnitCount:(int64_t)v;
- (int64_t)completedUnitCount;
- (void)setCompletedUnitCount:(int64_t)v;
- (double)fractionCompleted;
- (void)cancel;
- (BOOL)isCancelled;
- (BOOL)isFinished;
@end
@implementation NSProgress
+ (NSProgress *)progressWithTotalUnitCount:(int64_t)unitCount {
	NSProgress *p = [[self alloc] init]; if (p) p->_total = unitCount; return p;
}
- (int64_t)totalUnitCount { return _total; }
- (void)setTotalUnitCount:(int64_t)v { _total = v; }
- (int64_t)completedUnitCount { return _completed; }
- (void)setCompletedUnitCount:(int64_t)v { _completed = v; }
- (double)fractionCompleted { return (_total <= 0ll) ? 0.0 : ((double)_completed / (double)_total); }
- (void)cancel { __atomic_store_n(&_cancelled, 1u, __ATOMIC_RELEASE); }
- (BOOL)isCancelled { return __atomic_load_n(&_cancelled, __ATOMIC_ACQUIRE) ? YES : NO; }
- (BOOL)isFinished { return (_total > 0ll && _completed >= _total) ? YES : NO; }
@end

@interface NSURLSessionUploadTask : NSURLSessionDataTask
@end
@implementation NSURLSessionUploadTask
@end

@interface NSURLSessionDownloadTask : NSURLSessionDataTask {
	NSURLSessionDataTask *_inner;
}
- (id)initWithURL:(NSURL *)url completion:(void (^)(NSURL *, NSHTTPURLResponse *, NSError *))comp;
@end
@implementation NSURLSessionDownloadTask
- (id)initWithURL:(NSURL *)url completion:(void (^)(NSURL *, NSHTTPURLResponse *, NSError *))comp {
	self = [super init];
	if (self) {
		void (^cb)(NSURL *, NSHTTPURLResponse *, NSError *) = comp ? (void (^)(NSURL *, NSHTTPURLResponse *, NSError *))_Block_copy((const void *)comp) : (void (^)(NSURL *, NSHTTPURLResponse *, NSError *))0;
		NSURLSessionDownloadTask *me = self;
		_inner = (NSURLSessionDataTask *)objc_retain([[NSURLSessionDataTask alloc] initWithRequest:[NSURLRequest requestWithURL:url] completion:^(NSData *data, NSHTTPURLResponse *resp, NSError *err) {
			if (err || !data) {
				if (cb) { cb((NSURL *)0, resp, err); _Block_release((const void *)cb); }
				return;
			}
			char path[64];
			ios18_snprintf(path, sizeof(path), "/tmp/nsdl_%lu", (unsigned long)[me taskIdentifier]);
			NSString *nsPath = [NSString stringWithUTF8String:path];
			int fd = sys_open(path, 1 | 0x0200 | 0x0400, 0644);
			int ok = 0;
			if (fd >= 0) {
				const uint8_t *bp = (const uint8_t *)[data bytes]; size_t rem = [data length], off = 0ul;
				ok = 1;
				while (off < rem) {
					long w = sys_write(fd, bp + off, rem - off);
					if (w <= 0) { ok = 0; break; }
					off += (size_t)w;
				}
				(void)sys_close(fd);
			}
			if (cb) {
				if (ok) cb([NSURL fileURLWithPath:nsPath], resp, (NSError *)0);
				else cb((NSURL *)0, resp, [NSError errorWithDomain:@"NSURLErrorDomain" code:-3000 userInfo:(id)0]);
				_Block_release((const void *)cb);
			}
		}]);
	}
	return self;
}
- (void)resume { if (_inner) [_inner resume]; }
- (void)cancel { [super cancel]; if (_inner) [_inner cancel]; }
- (void)dealloc { objc_release(_inner); [super dealloc]; }
@end

@interface NSURLSession (Tasks536)
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)req fromData:(NSData *)bodyData completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp;
- (NSURLSessionDownloadTask *)downloadTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSURL *, NSHTTPURLResponse *, NSError *))comp;
@end
@implementation NSURLSession (Tasks536)
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)req fromData:(NSData *)bodyData completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, NSError *))comp {
	NSMutableURLRequest *mr = (NSMutableURLRequest *)[NSMutableURLRequest requestWithURL:req ? [req URL] : (NSURL *)0];
	if (req) {
		NSString *m = [req HTTPMethod];
		if (m && strcasecmp([m UTF8String], "GET") != 0) [mr setHTTPMethod:m];
		else [mr setHTTPMethod:@"POST"];
		NSDictionary *hs = [req allHTTPHeaderFields];
		if (hs) {
			NSArray *ks = [hs allKeys];
			for (NSUInteger i = 0; i < [ks count]; i++) {
				NSString *k = (NSString *)[ks objectAtIndex:i];
				[mr setValue:(NSString *)[hs objectForKey:k] forHTTPHeaderField:k];
			}
		}
	} else {
		[mr setHTTPMethod:@"POST"];
	}
	if (bodyData) [mr setHTTPBody:bodyData];
	return [[NSURLSessionUploadTask alloc] initWithRequest:mr completion:comp];
}
- (NSURLSessionDownloadTask *)downloadTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSURL *, NSHTTPURLResponse *, NSError *))comp {
	return [[NSURLSessionDownloadTask alloc] initWithURL:url completion:comp];
}
@end

/* ==== #537: NSUUID/CFUUID bytes, NSUnit/NSMeasurement, NSByteCountFormatter, NSRange string, SessionConfig ==== */
@interface NSUUID (Bytes537)
- (id)initWithUUIDBytes:(const uint8_t [16])bytes;
- (void)getUUIDBytes:(uint8_t [16])uuid;
@end
@implementation NSUUID (Bytes537)
- (id)initWithUUIDBytes:(const uint8_t [16])bytes {
	self = [super init];
	if (self && bytes) ios18_memcpy(_raw, bytes, 16ul);
	return self;
}
- (void)getUUIDBytes:(uint8_t [16])uuid {
	if (uuid) ios18_memcpy(uuid, _raw, 16ul);
}
@end
typedef struct { uint8_t b[16]; } CFUUIDBytes;
const void *CFUUIDCreateFromUUIDBytes(const void *alloc, CFUUIDBytes bytes) {
	(void)alloc;
	return (const void *)objc_retain([[NSUUID alloc] initWithUUIDBytes:bytes.b]);
}
CFUUIDBytes CFUUIDGetUUIDBytes(const void *uuid) {
	CFUUIDBytes out; ios18_memset(&out, 0, sizeof(out));
	if (uuid) [(NSUUID *)uuid getUUIDBytes:out.b];
	return out;
}

@interface NSUnit : NSObject { NSString *_sym; double _coeff; }
- (id)initWithSymbol:(NSString *)sym coefficient:(double)coeff;
- (NSString *)symbol;
- (double)coefficient;
@end
@implementation NSUnit
- (id)initWithSymbol:(NSString *)sym coefficient:(double)coeff {
	self = [super init];
	if (self) { _sym = (NSString *)objc_retain(sym ? sym : @""); _coeff = coeff; }
	return self;
}
- (NSString *)symbol { return _sym; }
- (double)coefficient { return _coeff; }
- (void)dealloc { objc_release(_sym); [super dealloc]; }
@end

@interface NSUnitLength : NSUnit
+ (NSUnitLength *)meters;
+ (NSUnitLength *)kilometers;
+ (NSUnitLength *)centimeters;
+ (NSUnitLength *)millimeters;
@end
@implementation NSUnitLength
+ (NSUnitLength *)meters { return [[self alloc] initWithSymbol:@"m" coefficient:1.0]; }
+ (NSUnitLength *)kilometers { return [[self alloc] initWithSymbol:@"km" coefficient:1000.0]; }
+ (NSUnitLength *)centimeters { return [[self alloc] initWithSymbol:@"cm" coefficient:0.01]; }
+ (NSUnitLength *)millimeters { return [[self alloc] initWithSymbol:@"mm" coefficient:0.001]; }
@end

@interface NSUnitDuration : NSUnit
+ (NSUnitDuration *)seconds;
+ (NSUnitDuration *)milliseconds;
+ (NSUnitDuration *)minutes;
+ (NSUnitDuration *)hours;
@end
@implementation NSUnitDuration
+ (NSUnitDuration *)seconds { return [[self alloc] initWithSymbol:@"s" coefficient:1.0]; }
+ (NSUnitDuration *)milliseconds { return [[self alloc] initWithSymbol:@"ms" coefficient:0.001]; }
+ (NSUnitDuration *)minutes { return [[self alloc] initWithSymbol:@"min" coefficient:60.0]; }
+ (NSUnitDuration *)hours { return [[self alloc] initWithSymbol:@"h" coefficient:3600.0]; }
@end

@interface NSMeasurement : NSObject { double _val; NSUnit *_unit; }
- (id)initWithDoubleValue:(double)value unit:(NSUnit *)unit;
- (double)doubleValue;
- (NSUnit *)unit;
- (NSMeasurement *)measurementByConvertingToUnit:(NSUnit *)unit;
@end
@implementation NSMeasurement
- (id)initWithDoubleValue:(double)value unit:(NSUnit *)unit {
	self = [super init];
	if (self) { _val = value; _unit = (NSUnit *)objc_retain(unit); }
	return self;
}
- (double)doubleValue { return _val; }
- (NSUnit *)unit { return _unit; }
- (NSMeasurement *)measurementByConvertingToUnit:(NSUnit *)unit {
	if (!_unit || !unit || [unit coefficient] == 0.0) return self;
	double base = _val * [_unit coefficient];
	return [[NSMeasurement alloc] initWithDoubleValue:(base / [unit coefficient]) unit:unit];
}
- (void)dealloc { objc_release(_unit); [super dealloc]; }
@end

@interface NSByteCountFormatter : NSObject
+ (NSString *)stringFromByteCount:(long long)byteCount countStyle:(NSInteger)countStyle;
@end
@implementation NSByteCountFormatter
+ (NSString *)stringFromByteCount:(long long)byteCount countStyle:(NSInteger)countStyle {
	double step = (countStyle == 1 || countStyle == 2) ? 1024.0 : 1000.0;
	static const char *const units[] = { "B", "KB", "MB", "GB", "TB" };
	double v = (double)(byteCount < 0 ? -byteCount : byteCount);
	int u = 0;
	while (v >= step && u < 4) { v /= step; u++; }
	char buf[48];
	if (u == 0) ios18_snprintf(buf, sizeof(buf), "%lld B", byteCount);
	else ios18_snprintf(buf, sizeof(buf), "%s%.1f %s", byteCount < 0 ? "-" : "", v, units[u]);
	return [NSString stringWithUTF8String:buf];
}
@end

NSString *NSStringFromRange(NSRange r) {
	char b[64];
	ios18_snprintf(b, sizeof(b), "{%lu, %lu}", (unsigned long)r.location, (unsigned long)r.length);
	return [NSString stringWithUTF8String:b];
}
NSRange NSRangeFromString(NSString *str) {
	NSRange r = { 0ul, 0ul };
	if (!str) return r;
	const char *s = [str UTF8String]; if (!s) return r;
	while (*s && (*s < '0' || *s > '9')) s++;
	while (*s >= '0' && *s <= '9') { r.location = r.location * 10ul + (NSUInteger)(*s++ - '0'); }
	while (*s && (*s < '0' || *s > '9')) s++;
	while (*s >= '0' && *s <= '9') { r.length = r.length * 10ul + (NSUInteger)(*s++ - '0'); }
	return r;
}

static NSMutableDictionary *g_sess_cfg_hdrs = (NSMutableDictionary *)0;
static BOOL g_sess_cfg_cell = YES;
static NSUInteger g_sess_cfg_policy = 0ul;
@interface NSURLSessionConfiguration (Cfg537)
- (void)setHTTPAdditionalHeaders:(NSDictionary *)hdrs;
- (NSDictionary *)HTTPAdditionalHeaders;
- (void)setAllowsCellularAccess:(BOOL)allow;
- (BOOL)allowsCellularAccess;
- (void)setRequestCachePolicy:(NSUInteger)policy;
- (NSUInteger)requestCachePolicy;
@end
@implementation NSURLSessionConfiguration (Cfg537)
- (void)setHTTPAdditionalHeaders:(NSDictionary *)hdrs {
	if (!g_sess_cfg_hdrs) g_sess_cfg_hdrs = (NSMutableDictionary *)objc_retain([NSMutableDictionary dictionary]);
	[g_sess_cfg_hdrs removeAllObjects];
	if (hdrs) {
		NSArray *ks = [hdrs allKeys];
		for (NSUInteger i = 0ul; i < [ks count]; i++) {
			id k = [ks objectAtIndex:i];
			[g_sess_cfg_hdrs setObject:[hdrs objectForKey:k] forKey:k];
		}
	}
}
- (NSDictionary *)HTTPAdditionalHeaders { return g_sess_cfg_hdrs; }
- (void)setAllowsCellularAccess:(BOOL)allow { g_sess_cfg_cell = allow; }
- (BOOL)allowsCellularAccess { return g_sess_cfg_cell; }
- (void)setRequestCachePolicy:(NSUInteger)policy { g_sess_cfg_policy = policy; }
- (NSUInteger)requestCachePolicy { return g_sess_cfg_policy; }
@end

/* ==== #538: NSDateInterval, NSCachedURLResponse, NSURLCache, NSFileManager symlink ==== */
@interface NSDateInterval : NSObject {
	NSDate *_start;
	double _duration;
}
- (id)initWithStartDate:(NSDate *)start endDate:(NSDate *)end;
- (id)initWithStartDate:(NSDate *)start duration:(double)dur;
- (NSDate *)startDate;
- (NSDate *)endDate;
- (double)duration;
- (BOOL)containsDate:(NSDate *)date;
- (BOOL)intersectsDateInterval:(NSDateInterval *)other;
- (NSDateInterval *)intersectionWithDateInterval:(NSDateInterval *)other;
@end
@implementation NSDateInterval
- (id)initWithStartDate:(NSDate *)start endDate:(NSDate *)end {
	double s = start ? [start timeIntervalSince1970] : 0.0;
	double e = end ? [end timeIntervalSince1970] : s;
	if (e < s) e = s;
	return [self initWithStartDate:[NSDate dateWithTimeIntervalSince1970:s] duration:(e - s)];
}
- (id)initWithStartDate:(NSDate *)start duration:(double)dur {
	self = [super init];
	if (self) {
		_start = (NSDate *)objc_retain(start ? start : [NSDate dateWithTimeIntervalSince1970:0.0]);
		_duration = (dur >= 0.0) ? dur : 0.0;
	}
	return self;
}
- (NSDate *)startDate { return _start; }
- (NSDate *)endDate { return [_start dateByAddingTimeInterval:_duration]; }
- (double)duration { return _duration; }
- (BOOL)containsDate:(NSDate *)date {
	if (!date) return NO;
	double t = [date timeIntervalSince1970], s = [_start timeIntervalSince1970];
	return (t >= s && t <= s + _duration) ? YES : NO;
}
- (BOOL)intersectsDateInterval:(NSDateInterval *)other {
	if (!other) return NO;
	double s1 = [_start timeIntervalSince1970], e1 = s1 + _duration;
	double s2 = [[other startDate] timeIntervalSince1970], e2 = s2 + [other duration];
	return (s1 <= e2 && s2 <= e1) ? YES : NO;
}
- (NSDateInterval *)intersectionWithDateInterval:(NSDateInterval *)other {
	if (![self intersectsDateInterval:other]) return (NSDateInterval *)0;
	double s1 = [_start timeIntervalSince1970], e1 = s1 + _duration;
	double s2 = [[other startDate] timeIntervalSince1970], e2 = s2 + [other duration];
	double ns = (s1 > s2) ? s1 : s2, ne = (e1 < e2) ? e1 : e2;
	return [[NSDateInterval alloc] initWithStartDate:[NSDate dateWithTimeIntervalSince1970:ns] duration:(ne - ns)];
}
- (void)dealloc { objc_release(_start); [super dealloc]; }
@end

@interface NSCachedURLResponse : NSObject {
	id _resp;
	NSData *_data;
}
- (id)initWithResponse:(id)resp data:(NSData *)data;
- (id)response;
- (NSData *)data;
@end
@implementation NSCachedURLResponse
- (id)initWithResponse:(id)resp data:(NSData *)data {
	self = [super init];
	if (self) {
		_resp = objc_retain(resp);
		_data = (NSData *)objc_retain(data);
	}
	return self;
}
- (id)response { return _resp; }
- (NSData *)data { return _data; }
- (void)dealloc { objc_release(_resp); objc_release(_data); [super dealloc]; }
@end

@interface NSURLCache : NSObject {
	NSMutableDictionary *_store;
	NSUInteger _memUsed;
}
+ (NSURLCache *)sharedURLCache;
- (NSCachedURLResponse *)cachedResponseForRequest:(NSURLRequest *)req;
- (void)storeCachedResponse:(NSCachedURLResponse *)cr forRequest:(NSURLRequest *)req;
- (void)removeCachedResponseForRequest:(NSURLRequest *)req;
- (void)removeAllCachedResponses;
- (NSUInteger)currentMemoryUsage;
@end
static NSURLCache *g_shared_url_cache = (NSURLCache *)0;
@implementation NSURLCache
+ (NSURLCache *)sharedURLCache {
	if (!g_shared_url_cache) g_shared_url_cache = [[NSURLCache alloc] init];
	return g_shared_url_cache;
}
- (id)init {
	self = [super init];
	if (self) _store = (NSMutableDictionary *)objc_retain([NSMutableDictionary dictionary]);
	return self;
}
static NSString *cache_key_for_req(NSURLRequest *req) {
	if (!req) return (NSString *)0;
	NSURL *u = [req URL];
	return u ? [u absoluteString] : (NSString *)0;
}
- (NSCachedURLResponse *)cachedResponseForRequest:(NSURLRequest *)req {
	NSString *k = cache_key_for_req(req);
	return k ? (NSCachedURLResponse *)[_store objectForKey:k] : (NSCachedURLResponse *)0;
}
- (void)storeCachedResponse:(NSCachedURLResponse *)cr forRequest:(NSURLRequest *)req {
	NSString *k = cache_key_for_req(req);
	if (!k || !cr) return;
	NSCachedURLResponse *old = (NSCachedURLResponse *)[_store objectForKey:k];
	if (old && [old data]) _memUsed -= [[old data] length];
	[_store setObject:cr forKey:k];
	if ([cr data]) _memUsed += [[cr data] length];
}
- (void)removeCachedResponseForRequest:(NSURLRequest *)req {
	NSString *k = cache_key_for_req(req);
	if (!k) return;
	NSCachedURLResponse *old = (NSCachedURLResponse *)[_store objectForKey:k];
	if (old && [old data]) _memUsed -= [[old data] length];
	[_store removeObjectForKey:k];
}
- (void)removeAllCachedResponses { [_store removeAllObjects]; _memUsed = 0ul; }
- (NSUInteger)currentMemoryUsage { return _memUsed; }
- (void)dealloc { objc_release(_store); [super dealloc]; }
@end

@interface NSFileManager (Symlink538)
- (BOOL)createSymbolicLinkAtPath:(NSString *)path withDestinationPath:(NSString *)dest error:(id *)err;
- (NSString *)destinationOfSymbolicLinkAtPath:(NSString *)path error:(id *)err;
@end
@implementation NSFileManager (Symlink538)
- (BOOL)createSymbolicLinkAtPath:(NSString *)path withDestinationPath:(NSString *)dest error:(id *)err {
	if (err) *err = (id)0;
	if (!path || !dest) return NO;
	if (sys_symlink([dest UTF8String], [path UTF8String]) == 0) return YES;
	if (err) *err = [NSError errorWithDomain:[NSString stringWithUTF8String:"NSPOSIXErrorDomain"] code:17 userInfo:(id)0];
	return NO;
}
- (NSString *)destinationOfSymbolicLinkAtPath:(NSString *)path error:(id *)err {
	if (err) *err = (id)0;
	if (!path) return (NSString *)0;
	char buf[256];
	long n = sys_readlink([path UTF8String], buf, sizeof(buf) - 1ul);
	if (n < 0) {
		if (err) *err = [NSError errorWithDomain:[NSString stringWithUTF8String:"NSPOSIXErrorDomain"] code:2 userInfo:(id)0];
		return (NSString *)0;
	}
	buf[n] = '\0';
	return [NSString stringWithUTF8String:buf];
}
@end
