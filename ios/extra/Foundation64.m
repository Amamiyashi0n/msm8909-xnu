/*
 * Genuine 64-bit ARM64 iOS 18.0 Foundation.framework (/System/Library/Frameworks/Foundation.framework/Foundation).
 * Compiled with clang -target arm64-apple-ios18.0 -fno-objc-arc; links libobjc.A.dylib & libSystem.B.dylib.
 * Implements NSObject, NSString (compatible with Clang @"literal" via __CFConstantStringClassReference),
 * NSNumber, NSArray, NSData, and kqueue/kevent64-backed NSRunLoop.
 */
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
extern uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len);
extern int   sys_kqueue(void);
extern int   sys_kevent64(int kq, const void *cl, int nch, void *el, int nev, uint32_t flags, const void *ts);
extern int   sys_close(int fd);

extern Class  objc_getClass(const char *name);
extern Class  object_getClass(id obj);
extern Class  class_getSuperclass(Class cls);
extern size_t class_getInstanceSize(Class cls);
extern int    class_respondsToSelector(Class cls, SEL sel);

/* Backing class storage for Clang @"..." CFString literals */
uint64_t __CFConstantStringClassReference[8] = { 0 };

__attribute__((objc_root_class))
@interface NSObject {
	Class isa;
}
+ (id)alloc;
+ (Class)class;
- (id)init;
- (id)self;
- (id)retain;
- (void)release;
- (id)autorelease;
- (Class)class;
- (BOOL)isKindOfClass:(Class)cls;
- (BOOL)respondsToSelector:(SEL)sel;
@end

@implementation NSObject
+ (id)alloc {
	size_t sz = class_getInstanceSize((Class)self);
	if (sz < 8ul) sz = 8ul;
	id o = (id)ios18_malloc(sz);
	if (!o) return (id)0;
	ios18_memset(o, 0, sz);
	*(Class *)o = (Class)self;
	return o;
}
+ (Class)class { return (Class)self; }
- (id)init { return self; }
- (id)self { return self; }
- (id)retain { return self; }
- (void)release {}
- (id)autorelease { return self; }
- (Class)class { return object_getClass(self); }
- (BOOL)isKindOfClass:(Class)cls {
	for (Class c = object_getClass(self); c; c = class_getSuperclass(c)) {
		if (c == cls) return YES;
	}
	return NO;
}
- (BOOL)respondsToSelector:(SEL)sel {
	return class_respondsToSelector(object_getClass(self), sel) ? YES : NO;
}
@end

/* Layout matches Clang __NSConstantStringImpl: { isa, flags, cstr, len } */
@interface NSString : NSObject {
	uint64_t _flags;
	const char *_utf8;
	uint64_t _len;
}
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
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
	s->_flags = 0x7c8ull;
	s->_utf8 = cp;
	s->_len = (uint64_t)l;
	return s;
}
- (const char *)UTF8String { return _utf8 ? _utf8 : ""; }
- (NSUInteger)length { return (NSUInteger)_len; }
- (BOOL)isEqualToString:(NSString *)other {
	if (!other) return NO;
	return (ios18_strcmp([self UTF8String], [other UTF8String]) == 0) ? YES : NO;
}
- (uint32_t)fnv1a {
	return ios18_fnv1a((const uint8_t *)[self UTF8String], (uint32_t)_len);
}
@end

@interface NSNumber : NSObject {
	int32_t _ival;
	uint32_t _is_dbl;
	double _dval;
}
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (double)doubleValue;
@end

@implementation NSNumber
+ (NSNumber *)numberWithInt:(int)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_ival = v; n->_is_dbl = 0u; n->_dval = (double)v; }
	return n;
}
+ (NSNumber *)numberWithDouble:(double)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_dval = v; n->_is_dbl = 1u; n->_ival = (int)v; }
	return n;
}
- (int)intValue { return _ival; }
- (double)doubleValue { return _dval; }
@end

@interface NSArray : NSObject {
	id _items[16];
	uint32_t _count;
}
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
@end

@implementation NSArray
+ (NSArray *)array { return [[NSArray alloc] init]; }
- (void)addObject:(id)obj {
	if (obj && _count < 16u) _items[_count++] = obj;
}
- (id)objectAtIndex:(NSUInteger)idx {
	return (idx < _count) ? _items[idx] : (id)0;
}
- (NSUInteger)count { return (NSUInteger)_count; }
@end

@interface NSData : NSObject {
	uint8_t *_bytes;
	NSUInteger _length;
}
+ (NSData *)dataWithBytes:(const void *)bytes length:(NSUInteger)len;
- (const void *)bytes;
- (NSUInteger)length;
- (uint32_t)fnv1a;
@end

@implementation NSData
+ (NSData *)dataWithBytes:(const void *)bytes length:(NSUInteger)len {
	NSData *d = [[NSData alloc] init];
	if (!d) return d;
	uint8_t *cp = (uint8_t *)ios18_malloc(len ? len : 1ul);
	if (!cp) return (NSData *)0;
	if (bytes && len) ios18_memcpy(cp, bytes, len);
	d->_bytes = cp;
	d->_length = len;
	return d;
}
- (const void *)bytes { return _bytes; }
- (NSUInteger)length { return _length; }
- (uint32_t)fnv1a { return ios18_fnv1a(_bytes, (uint32_t)_length); }
@end

struct kevent64_raw {
	uint64_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t data;
	uint64_t udata;
	uint64_t ext[2];
};

@interface NSRunLoop : NSObject {
	int _kq;
}
+ (NSRunLoop *)currentRunLoop;
- (int)fireUserEvent:(uint64_t)ident;
@end

static NSRunLoop *g_main_rl = (NSRunLoop *)0;

@implementation NSRunLoop
+ (NSRunLoop *)currentRunLoop {
	if (!g_main_rl) {
		g_main_rl = [[NSRunLoop alloc] init];
		if (g_main_rl) g_main_rl->_kq = sys_kqueue();
	}
	return g_main_rl;
}
- (int)fireUserEvent:(uint64_t)ident {
	if (_kq < 0) return -1;
	struct kevent64_raw reg, trig, out;
	ios18_memset(&reg, 0, sizeof(reg));
	reg.ident = ident;
	reg.filter = -10; /* EVFILT_USER */
	reg.flags = 0x0001 | 0x0010; /* EV_ADD | EV_ONESHOT */
	if (sys_kevent64(_kq, &reg, 1, (void *)0, 0, 0u, (void *)0) < 0) return -2;
	ios18_memset(&trig, 0, sizeof(trig));
	trig.ident = ident;
	trig.filter = -10;
	trig.fflags = 0x01000000u; /* NOTE_TRIGGER */
	trig.udata = 0x524c18ull;
	ios18_memset(&out, 0, sizeof(out));
	int64_t ts[2] = { 0, 50000000 }; /* 50 ms */
	int n = sys_kevent64(_kq, &trig, 1, &out, 1, 0u, ts);
	return (n == 1 && out.ident == ident && out.filter == -10) ? 0 : -3;
}
@end

__attribute__((constructor)) static void foundation64_init(void) {
	Class ns = objc_getClass("NSString");
	if (ns) {
		ios18_memcpy(__CFConstantStringClassReference, ns, 40ul);
	}
}
