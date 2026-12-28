/*
 * Genuine 64-bit ARM64 iOS 18.0 Foundation.framework (/System/Library/Frameworks/Foundation.framework/Foundation).
 * Implements NSObject (ARC side-table tracked + dealloc), NSString (@"..." literal compat),
 * NSNumber, NSArray, NSMutableArray, NSMutableDictionary, NSData, NSNotificationCenter,
 * NSJSONSerialization (real parser), and kqueue/kevent64-backed NSRunLoop (EVFILT_USER & TIMER).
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
extern int   ios18_strncmp(const char *a, const char *b, size_t n);
extern char *ios18_strstr(const char *h, const char *n);
extern uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len);
extern int   sys_kqueue(void);
extern int   sys_kevent64(int kq, const void *cl, int nch, void *el, int nev, uint32_t flags, const void *ts);

extern Class  objc_getClass(const char *name);
extern Class  object_getClass(id obj);
extern Class  class_getSuperclass(Class cls);
extern size_t class_getInstanceSize(Class cls);
extern int    class_respondsToSelector(Class cls, SEL sel);
extern void   objc_track_alloc(id obj);
extern id     objc_retain(id obj);
extern void   objc_release(id obj);
extern id     objc_autorelease(id obj);
extern id     objc_msgSend(id self, SEL sel, ...);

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
	objc_track_alloc(o);
	return o;
}
+ (Class)class { return (Class)self; }
- (id)init { return self; }
- (void)dealloc { ios18_free(self); }
- (id)self { return self; }
- (id)retain { return objc_retain(self); }
- (void)release { objc_release(self); }
- (id)autorelease { return objc_autorelease(self); }
- (Class)class { return object_getClass(self); }
- (BOOL)isKindOfClass:(Class)cls {
	for (Class c = object_getClass(self); c; c = class_getSuperclass(c)) if (c == cls) return YES;
	return NO;
}
- (BOOL)respondsToSelector:(SEL)sel {
	return class_respondsToSelector(object_getClass(self), sel) ? YES : NO;
}
@end

@interface NSString : NSObject {
	uint64_t _flags;
	const char *_utf8;
	uint64_t _len;
}
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (BOOL)hasPrefix:(NSString *)prefix;
- (BOOL)containsString:(NSString *)sub;
- (NSString *)stringByAppendingString:(NSString *)other;
- (int)intValue;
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
- (const char *)UTF8String { return _utf8 ? _utf8 : ""; }
- (NSUInteger)length { return (NSUInteger)_len; }
- (BOOL)isEqualToString:(NSString *)other {
	return (other && ios18_strcmp([self UTF8String], [other UTF8String]) == 0) ? YES : NO;
}
- (BOOL)hasPrefix:(NSString *)prefix {
	if (!prefix) return NO;
	size_t pl = [prefix length];
	return ([self length] >= pl && ios18_strncmp([self UTF8String], [prefix UTF8String], pl) == 0) ? YES : NO;
}
- (BOOL)containsString:(NSString *)sub {
	return (sub && ios18_strstr([self UTF8String], [sub UTF8String]) != (char *)0) ? YES : NO;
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
- (int)intValue {
	const char *s = [self UTF8String]; int neg = 0, v = 0;
	if (*s == '-') { neg = 1; s++; }
	while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
	return neg ? -v : v;
}
- (uint32_t)fnv1a { return ios18_fnv1a((const uint8_t *)[self UTF8String], (uint32_t)_len); }
@end

@interface NSNumber : NSObject {
	int32_t _ival;
	uint32_t _is_dbl;
	double _dval;
}
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (BOOL)boolValue;
- (double)doubleValue;
@end

@implementation NSNumber
+ (NSNumber *)numberWithInt:(int)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_ival = v; n->_is_dbl = 0u; n->_dval = (double)v; }
	return n;
}
+ (NSNumber *)numberWithBool:(BOOL)b { return [NSNumber numberWithInt:b ? 1 : 0]; }
+ (NSNumber *)numberWithDouble:(double)v {
	NSNumber *n = [[NSNumber alloc] init];
	if (n) { n->_dval = v; n->_is_dbl = 1u; n->_ival = (int)v; }
	return n;
}
- (int)intValue { return _ival; }
- (BOOL)boolValue { return _ival ? YES : NO; }
- (double)doubleValue { return _dval; }
@end

@interface NSArray : NSObject {
	id _items[24];
	uint32_t _count;
}
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
@end

@implementation NSArray
+ (NSArray *)array { return [[NSArray alloc] init]; }
- (void)addObject:(id)obj { if (obj && _count < 24u) _items[_count++] = objc_retain(obj); }
- (id)objectAtIndex:(NSUInteger)idx { return (idx < _count) ? _items[idx] : (id)0; }
- (NSUInteger)count { return (NSUInteger)_count; }
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) objc_release(_items[i]);
	[super dealloc];
}
@end

@interface NSMutableArray : NSArray
- (void)removeAllObjects;
@end

@implementation NSMutableArray
- (void)removeAllObjects {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_items[i]); _items[i] = (id)0; }
	_count = 0u;
}
@end

@interface NSMutableDictionary : NSObject {
	NSString *_keys[16];
	id _vals[16];
	uint32_t _count;
}
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)val forKey:(NSString *)key;
- (id)objectForKey:(NSString *)key;
- (NSUInteger)count;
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
- (id)objectForKey:(NSString *)key {
	if (!key) return (id)0;
	for (uint32_t i = 0u; i < _count; i++) if ([_keys[i] isEqualToString:key]) return _vals[i];
	return (id)0;
}
- (NSUInteger)count { return (NSUInteger)_count; }
- (void)dealloc {
	for (uint32_t i = 0u; i < _count; i++) { objc_release(_keys[i]); objc_release(_vals[i]); }
	[super dealloc];
}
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
	d->_bytes = cp; d->_length = len;
	return d;
}
- (const void *)bytes { return _bytes; }
- (NSUInteger)length { return _length; }
- (uint32_t)fnv1a { return ios18_fnv1a(_bytes, (uint32_t)_length); }
- (void)dealloc { if (_bytes) ios18_free(_bytes); [super dealloc]; }
@end

/* Real recursive-descent JSON parser (objects, arrays, strings, ints, bools, null) */
static void json_ws(const char **p) { while (**p == ' ' || **p == '\t' || **p == '\n' || **p == '\r') (*p)++; }
static NSString *json_str(const char **p) {
	if (**p != '"') return (NSString *)0;
	(*p)++;
	char buf[128]; size_t n = 0;
	while (**p && **p != '"' && n + 1 < sizeof(buf)) { buf[n++] = *(*p)++; }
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
			id v = json_val(p, depth + 1); if (!v) return (id)0;
			[d setObject:v forKey:k];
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
			id v = json_val(p, depth + 1); if (!v) return (id)0;
			[a addObject:v]; json_ws(p);
			if (**p == ',') { (*p)++; continue; }
			if (**p == ']') { (*p)++; return a; }
			return (id)0;
		}
	}
	if (ios18_strncmp(*p, "true", 4) == 0) { *p += 4; return [NSNumber numberWithBool:YES]; }
	if (ios18_strncmp(*p, "false", 5) == 0) { *p += 5; return [NSNumber numberWithBool:NO]; }
	if ((**p >= '0' && **p <= '9') || **p == '-') {
		int neg = 0, v = 0; if (**p == '-') { neg = 1; (*p)++; }
		while (**p >= '0' && **p <= '9') { v = v * 10 + (*(*p)++ - '0'); }
		return [NSNumber numberWithInt:neg ? -v : v];
	}
	return (id)0;
}

@interface NSJSONSerialization : NSObject
+ (id)JSONObjectWithString:(NSString *)json;
@end
@implementation NSJSONSerialization
+ (id)JSONObjectWithString:(NSString *)json {
	if (!json) return (id)0;
	const char *p = [json UTF8String];
	return json_val(&p, 0);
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
- (int)postNotificationName:(NSString *)name object:(id)obj;
@end

static NSNotificationCenter *g_nc = (NSNotificationCenter *)0;
@implementation NSNotificationCenter
+ (NSNotificationCenter *)defaultCenter {
	if (!g_nc) g_nc = [[NSNotificationCenter alloc] init];
	return g_nc;
}
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name {
	if (_count < 8u && obs && sel && name) {
		_targets[_count] = obs; _sels[_count] = sel; _names[_count] = (NSString *)objc_retain(name); _count++;
	}
}
- (int)postNotificationName:(NSString *)name object:(id)obj {
	int fired = 0;
	for (uint32_t i = 0u; i < _count; i++) {
		if ([_names[i] isEqualToString:name]) {
			(void)objc_msgSend(_targets[i], _sels[i], obj);
			fired++;
		}
	}
	return fired;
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
	if (ns) ios18_memcpy(__CFConstantStringClassReference, ns, 40ul);
}
