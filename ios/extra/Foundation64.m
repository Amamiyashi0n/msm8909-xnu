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
extern int    ios18_pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg);
extern uint64_t ios18_pthread_self(void);
extern int    usleep(uint32_t usec);
extern void  *dispatch_group_create(void);
extern void   dispatch_group_async(void *grp, void *q, void (^block)(void));
extern long   dispatch_group_wait(void *grp, uint64_t timeout);
extern void  *dispatch_get_global_queue(long id, unsigned long fl);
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
	if (class_respondsToSelector(object_getClass(self), gs)) return objc_msgSend(self, gs);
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
	char buf[256]; va_list ap; va_start(ap, fmt);
	(void)ios18_vsnprintf(buf, sizeof(buf), [fmt UTF8String], ap);
	va_end(ap);
	return [NSString stringWithUTF8String:buf];
}
id NSStringFromClass(Class cls) { return [NSString stringWithUTF8String:class_getName(cls)]; }
- (const char *)UTF8String { return _utf8 ? _utf8 : ""; }
- (NSUInteger)length { return (NSUInteger)_len; }
- (BOOL)isEqualToString:(NSString *)other {
	return (other && ios18_strcmp([self UTF8String], [other UTF8String]) == 0) ? YES : NO;
}
- (BOOL)isEqual:(id)other { return [self isEqualToString:(NSString *)other]; }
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
	char buf[256]; va_list ap; va_start(ap, fmt);
	(void)ios18_vsnprintf(buf, sizeof(buf), [fmt UTF8String], ap);
	va_end(ap);
	size_t l = ios18_strlen(buf);
	char *cp = (char *)ios18_malloc(l + 1ul);
	if (!cp) return (id)0;
	ios18_memcpy(cp, buf, l + 1ul);
	_flags = 0x7c8ull; _utf8 = cp; _len = (uint64_t)l;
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
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithLongLong:(int64_t)v;
+ (NSNumber *)numberWithUnsignedLongLong:(uint64_t)v;
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (long)longValue;
- (int64_t)longLongValue;
- (uint64_t)unsignedLongLongValue;
- (BOOL)boolValue;
- (double)doubleValue;
- (NSInteger)compare:(NSNumber *)other;
- (BOOL)isEqualToNumber:(NSNumber *)other;
- (NSString *)stringValue;
@end

@implementation NSNumber
+ (NSNumber *)numberWithInt:(int)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_ival = (int64_t)v; n->_is_dbl = 0u; n->_is_bool = 0u; n->_dval = (double)v; }
	return n;
}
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
+ (NSNumber *)numberWithDouble:(double)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_dval = v; n->_is_dbl = 1u; n->_is_bool = 0u; n->_ival = (int64_t)v; }
	return n;
}
- (int)intValue { return (int)_ival; }
- (long)longValue { return (long)_ival; }
- (int64_t)longLongValue { return _ival; }
- (uint64_t)unsignedLongLongValue { return (uint64_t)_ival; }
- (BOOL)boolValue { return _ival ? YES : NO; }
- (double)doubleValue { return _dval; }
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
	id _items[24];
	uint32_t _count;
}
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (id)objectAtIndexedSubscript:(NSUInteger)idx;
- (NSUInteger)count;
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len;
@end

struct f64_blk_enum_arr { void *isa; int32_t flags; int32_t reserved; void (*invoke)(void *, id, NSUInteger, BOOL *); };
struct f64_blk_enum_dict { void *isa; int32_t flags; int32_t reserved; void (*invoke)(void *, id, id, BOOL *); };

@implementation NSArray
+ (NSArray *)array { return [[self alloc] init]; }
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
		if (i > 0u) for (size_t k = 0; k < sl && pos + 1ul < cap; k++) buf[pos++] = sp[k];
		const char *s = (const char *)objc_msgSend(_items[i], sel_registerName("UTF8String"));
		if (!s) s = "";
		while (*s && pos + 1ul < cap) buf[pos++] = *s++;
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
- (void)addObject:(id)obj { if (obj && _count < 24u) _items[_count++] = objc_retain(obj); }
- (id)objectAtIndex:(NSUInteger)idx { return (idx < _count) ? _items[idx] : (id)0; }
- (id)objectAtIndexedSubscript:(NSUInteger)idx { return [self objectAtIndex:idx]; }
- (NSUInteger)count { return (NSUInteger)_count; }
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len {
	(void)stackbuf; (void)len;
	if (state[0] != 0ull) return 0ul;
	state[0] = (uint64_t)_count;
	state[1] = (uint64_t)(size_t)_items;
	state[2] = (uint64_t)(size_t)&_count;
	return (NSUInteger)_count;
}
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) objc_release(_items[i]);
	[super dealloc];
}
@end

@interface NSMutableArray : NSArray
- (id)firstObject;
- (id)lastObject;
- (NSUInteger)indexOfObject:(id)obj;
- (void)insertObject:(id)obj atIndex:(NSUInteger)idx;
- (void)replaceObjectAtIndex:(NSUInteger)idx withObject:(id)obj;
- (void)setObject:(id)obj atIndexedSubscript:(NSUInteger)idx;
- (void)sortUsingComparator:(id)cmpBlock;
- (void)removeObjectAtIndex:(NSUInteger)idx;
- (void)removeLastObject;
- (void)removeAllObjects;
- (BOOL)containsObject:(id)obj;
@end

struct f64_blk_cmp { void *isa; int32_t flags; int32_t reserved; NSInteger (*invoke)(void *, id, id); };

@implementation NSMutableArray
- (id)firstObject { return (_count > 0u) ? _items[0] : (id)0; }
- (id)lastObject { return (_count > 0u) ? _items[_count - 1u] : (id)0; }
- (NSUInteger)indexOfObject:(id)obj {
	for (uint32_t i = 0u; i < _count; i++) {
		if (_items[i] == obj) return (NSUInteger)i;
		if (obj && class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), obj)) return (NSUInteger)i;
	}
	return (NSUInteger)(~0ul);
}
- (void)insertObject:(id)obj atIndex:(NSUInteger)idx {
	if (!obj || _count >= 24u) return;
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
- (void)removeLastObject { if (_count > 0u) [self removeObjectAtIndex:_count - 1u]; }
- (void)removeAllObjects {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_items[i]); _items[i] = (id)0; }
	_count = 0u;
}
- (BOOL)containsObject:(id)obj {
	for (uint32_t i = 0u; i < _count; i++) {
		if (_items[i] == obj) return YES;
		if (obj && class_respondsToSelector(object_getClass(_items[i]), sel_registerName("isEqual:")) &&
		    (BOOL)(size_t)msg1(_items[i], sel_registerName("isEqual:"), obj)) return YES;
	}
	return NO;
}
@end

@interface NSDictionary : NSObject {
	NSString *_keys[16];
	id _vals[16];
	uint32_t _count;
}
+ (NSDictionary *)dictionary;
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt;
- (id)objectForKey:(NSString *)key;
- (id)objectForKeyedSubscript:(id)key;
- (NSArray *)allKeys;
- (NSArray *)allValues;
- (void)enumerateKeysAndObjectsUsingBlock:(id)blk;
- (NSUInteger)count;
@end

@implementation NSDictionary
+ (NSDictionary *)dictionary { return [[self alloc] init]; }
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt {
	NSDictionary *d = [[self alloc] init];
	if (!d || !vals || !keys) return d;
	for (NSUInteger i = 0; i < cnt && d->_count < 16u; i++) {
		if (!keys[i] || !vals[i]) continue;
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
- (id)valueForKey:(id)key { return [self objectForKey:(NSString *)key]; }
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_keys[i]); objc_release(_vals[i]); }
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
	if (_count < 16u) {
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
		if (num_obj->_is_dbl) ios18_snprintf(num, sizeof(num), "%.4f", [num_obj doubleValue]);
		else if (num_obj->_is_bool) ios18_snprintf(num, sizeof(num), "%s", [num_obj boolValue] ? "true" : "false");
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
@end
@implementation NSJSONSerialization
+ (id)JSONObjectWithString:(NSString *)json {
	if (!json) return (id)0;
	const char *p = [json UTF8String];
	return json_val(&p, 0);
}
+ (NSString *)stringWithJSONObject:(id)obj {
	char buf[512]; size_t pos = 0;
	json_ser(obj, buf, sizeof(buf), &pos, 0);
	buf[(pos < sizeof(buf)) ? pos : (sizeof(buf) - 1)] = '\0';
	return [NSString stringWithUTF8String:buf];
}
@end

@interface NSNotificationCenter : NSObject {
	NSString *_names[8];
	id _targets[8];
	SEL _sels[8];
	uint32_t _count;
}
+ (NSNotificationCenter *)defaultCenter;
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name;
- (void)removeObserver:(id)obs;
- (int)postNotificationName:(NSString *)name object:(id)obj;
@end

static NSNotificationCenter *g_nc = (NSNotificationCenter *)0;
@implementation NSNotificationCenter
+ (NSNotificationCenter *)defaultCenter {
	if (!g_nc) g_nc = [[NSNotificationCenter alloc] init];
	return g_nc;
}
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name {
	objc_sync_enter(self);
	if (_count < 8u && obs && sel && name) {
		_targets[_count] = obs; _sels[_count] = sel; _names[_count] = (NSString *)objc_retain(name); _count++;
	}
	objc_sync_exit(self);
}
- (void)removeObserver:(id)obs {
	if (!obs) return;
	objc_sync_enter(self);
	uint32_t i = 0u;
	while (i < _count) {
		if (_targets[i] == obs) {
			objc_release(_names[i]);
			for (uint32_t j = i; j + 1u < _count; j++) { _targets[j] = _targets[j + 1u]; _sels[j] = _sels[j + 1u]; _names[j] = _names[j + 1u]; }
			_count--; _targets[_count] = (id)0; _sels[_count] = (SEL)0; _names[_count] = (NSString *)0;
		} else i++;
	}
	objc_sync_exit(self);
}
- (int)postNotificationName:(NSString *)name object:(id)obj {
	id ts[8]; SEL ss[8]; uint32_t n = 0u;
	objc_sync_enter(self);
	for (uint32_t i = 0u; i < _count && n < 8u; i++) {
		if ([_names[i] isEqualToString:name]) { ts[n] = _targets[i]; ss[n] = _sels[i]; n++; }
	}
	objc_sync_exit(self);
	for (uint32_t i = 0u; i < n; i++) (void)msg1(ts[i], ss[i], obj);
	return (int)n;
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
	char buf[256]; va_list ap; va_start(ap, fmt);
	(void)ios18_vsnprintf(buf, sizeof(buf), [fmt UTF8String], ap);
	va_end(ap);
	[self appendString:[NSString stringWithUTF8String:buf]];
}
@end

@interface NSSet : NSObject {
	id _items[24];
	uint32_t _count;
}
+ (NSSet *)set;
- (BOOL)containsObject:(id)obj;
- (NSUInteger)count;
- (NSArray *)allObjects;
@end
@implementation NSSet
+ (NSSet *)set { return [[self alloc] init]; }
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
- (void)dealloc { for (uint32_t i = 0u; i < _count; i++) objc_release(_items[i]); [super dealloc]; }
@end

@interface NSMutableSet : NSSet
- (void)addObject:(id)obj;
- (void)removeObject:(id)obj;
- (void)unionSet:(NSSet *)other;
- (void)intersectSet:(NSSet *)other;
@end
@implementation NSMutableSet
- (void)addObject:(id)obj {
	if (!obj || _count >= 24u || [self containsObject:obj]) return;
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
	NSString *_abs;
}
+ (NSURL *)fileURLWithPath:(NSString *)path;
+ (NSURL *)URLWithString:(NSString *)str;
- (NSString *)scheme;
- (NSString *)host;
- (NSNumber *)port;
- (NSString *)path;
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
		size_t hlen = slash ? (size_t)(slash - rest) : ios18_strlen(rest);
		char hp[128]; if (hlen >= sizeof(hp)) hlen = sizeof(hp) - 1ul;
		ios18_memcpy(hp, rest, hlen); hp[hlen] = '\0';
		char *colon = strrchr(hp, ':');
		if (colon) { *colon = '\0'; int pv = 0; for (const char *q = colon + 1; *q >= '0' && *q <= '9'; q++) pv = pv * 10 + (*q - '0'); u->_port = (NSNumber *)objc_retain([NSNumber numberWithInt:pv]); }
		u->_host = (NSString *)objc_retain([NSString stringWithUTF8String:hp]);
		u->_path = (NSString *)objc_retain([NSString stringWithUTF8String:slash ? slash : ""]);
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
- (void)dealloc { objc_release(_scheme); objc_release(_host); objc_release(_port); objc_release(_path); objc_release(_abs); [super dealloc]; }
@end

/* Real Apple binary property list ("bplist00") serializer/deserializer */
struct bp_enc { NSMutableData *out; uint32_t offs[128]; uint32_t count; };
static void bp_put8(NSMutableData *d, uint8_t b) { [d appendBytes:&b length:1]; }
static void bp_put_be64(NSMutableData *d, uint64_t v) {
	uint8_t b[8]; for (int i = 7; i >= 0; i--) { b[7 - i] = (uint8_t)((v >> (i * 8)) & 0xffu); }
	[d appendBytes:b length:8];
}
static int bp_write_obj(struct bp_enc *e, id obj);
static int bp_write_int_only(struct bp_enc *e, int64_t v) {
	if (e->count >= 128u) return -1;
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
	if (!obj || e->count >= 128u) return -1;
	if ([obj isKindOfClass:objc_getClass("NSArray")]) {
		NSArray *a = (NSArray *)obj; NSUInteger n = [a count];
		uint8_t refs[24]; if (n > 24ul) n = 24ul;
		for (NSUInteger i = 0; i < n; i++) { int r = bp_write_obj(e, [a objectAtIndex:i]); if (r < 0) return -1; refs[i] = (uint8_t)r; }
		if (e->count >= 128u) return -1;
		int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
		bp_write_len(e, 0xa0u, (uint32_t)n);
		if (n) [e->out appendBytes:refs length:n];
		return idx;
	}
	if ([obj isKindOfClass:objc_getClass("NSDictionary")]) {
		NSDictionary *d = (NSDictionary *)obj; NSArray *ks = [d allKeys]; NSUInteger n = [ks count];
		uint8_t krefs[16], vrefs[16]; if (n > 16ul) n = 16ul;
		for (NSUInteger i = 0; i < n; i++) {
			NSString *k = (NSString *)[ks objectAtIndex:i];
			int kr = bp_write_obj(e, k), vr = bp_write_obj(e, [d objectForKey:k]);
			if (kr < 0 || vr < 0) return -1;
			krefs[i] = (uint8_t)kr; vrefs[i] = (uint8_t)vr;
		}
		if (e->count >= 128u) return -1;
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
		if (num->_is_bool) {
			int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
			bp_put8(e->out, num->_ival ? 0x09u : 0x08u);
			return idx;
		}
		if (num->_is_dbl) {
			uint64_t bits = 0ull; ios18_memcpy(&bits, &num->_dval, 8ul);
			int idx = (int)e->count++; e->offs[idx] = (uint32_t)[e->out length];
			bp_put8(e->out, 0x23u); bp_put_be64(e->out, bits);
			return idx;
		}
		return bp_write_int_only(e, num->_ival);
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
		if (cnt > 24u || pos + cnt * ref_sz > len) return (id)0;
		NSMutableArray *a = (NSMutableArray *)[NSMutableArray array];
		for (uint32_t i = 0u; i < cnt; i++) {
			id v = bp_read_obj(buf, len, off_sz, ref_sz, nobj, tbl_off, bp_be(buf + pos + i * ref_sz, ref_sz), depth + 1);
			if (v) [a addObject:v];
		}
		return a;
	}
	if (hi == 0xd0u) {
		if (cnt > 16u || pos + cnt * 2u * ref_sz > len) return (id)0;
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
		if (num->_is_bool) { xp_put(out, num->_ival ? "<true/>" : "<false/>"); return; }
		if (num->_is_dbl) { (void)ios18_snprintf(b, sizeof(b), "<real>%.6f</real>", num->_dval); xp_put(out, b); return; }
		(void)ios18_snprintf(b, sizeof(b), "<integer>%lld</integer>", num->_ival); xp_put(out, b); return;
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
	return (void *)0;
}
@implementation NSThread
+ (BOOL)isMainThread { return (ios18_pthread_self() == 1ull) ? YES : NO; }
+ (void)sleepForTimeInterval:(double)sec { if (sec > 0.0) (void)usleep((uint32_t)(sec * 1000000.0)); }
+ (void)detachNewThreadWithBlock:(id)blk {
	if (!blk) return;
	uint64_t tid = 0ull;
	(void)ios18_pthread_create(&tid, (void *)0, nsthr_entry, blk);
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
- (id)initWithString:(NSString *)str attributes:(NSDictionary *)attrs;
- (NSString *)string;
- (NSUInteger)length;
- (NSDictionary *)attributesAtIndex:(NSUInteger)idx effectiveRange:(NSRange *)rng;
@end
@implementation NSAttributedString
- (id)initWithString:(NSString *)str attributes:(NSDictionary *)attrs {
	self = [super init];
	if (self) { _string = str ? str : @""; _attrs = attrs; }
	return self;
}
- (NSString *)string { return _string; }
- (NSUInteger)length { return [_string length]; }
- (NSDictionary *)attributesAtIndex:(NSUInteger)idx effectiveRange:(NSRange *)rng {
	(void)idx; if (rng) { rng->location = 0ul; rng->length = [_string length]; }
	return _attrs;
}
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

/* Keyed archive facade backed by real Apple bplist00 format for plist object graphs */
@interface NSKeyedArchiver : NSObject
+ (NSData *)archivedDataWithRootObject:(id)root requiringSecureCoding:(BOOL)sec error:(id *)err;
@end
@implementation NSKeyedArchiver
+ (NSData *)archivedDataWithRootObject:(id)root requiringSecureCoding:(BOOL)sec error:(id *)err {
	(void)sec;
	return [NSPropertyListSerialization dataWithPropertyList:root format:200ul options:0ul error:err];
}
@end
@interface NSKeyedUnarchiver : NSObject
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(id *)err;
@end
@implementation NSKeyedUnarchiver
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(id *)err {
	(void)cls;
	return [NSPropertyListSerialization propertyListWithData:data options:0ul format:(NSUInteger *)0 error:err];
}
@end

/* ==== #531: Toll-Free Bridged CoreFoundation C API ==== */
const void *kCFAllocatorDefault = (const void *)0;
static NSNumber *g_cf_true = (NSNumber *)0;
static NSNumber *g_cf_false = (NSNumber *)0;
const void *kCFBooleanTrue = (const void *)0;
const void *kCFBooleanFalse = (const void *)0;
const void *kCFNull = (const void *)0;

static void cf_ensure_singletons(void) {
	if (!g_cf_true) { g_cf_true = [NSNumber numberWithBool:YES]; kCFBooleanTrue = g_cf_true; }
	if (!g_cf_false) { g_cf_false = [NSNumber numberWithBool:NO]; kCFBooleanFalse = g_cf_false; }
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
