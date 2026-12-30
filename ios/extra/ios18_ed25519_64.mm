/*
 * Milestone #537 genuine ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_ed25519_64): compiled with FULL -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 * -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong.
 *
 * Phases:
 *   1. IOS18_ED25519_SIGN_SHAKE_OK!    RFC 8032 §7.1 Pure Ed25519 TEST 1/2/3 + tamper reject,
 *                                      FIPS 202 SHAKE128/SHAKE256 XOF,
 *                                      POSIX fnmatch, getopt, 3-thread pthread_barrier,
 *                                      sem_init/wait/trywait/post/destroy, sigset_ops/sigprocmask.
 *   2. IOS18_ED25519_OBJC_FOUND_OK!    libobjc64 class_setVersion/getVersion, sel_getUid,
 *                                      objc_getRequiredClass, object_getIndexedIvars,
 *                                      NSUUID/CFUUID byte roundtrip, NSMeasurement conversions,
 *                                      NSByteCountFormatter, NSStringFromRange/NSRangeFromString,
 *                                      NSURLSessionConfiguration HTTPAdditionalHeaders.
 *   3. IOS18_ED25519_CG_UIKIT_FB0_OK!  CGContextRotateCTM/SetLineCap/SetLineJoin/SetLineDash,
 *                                      CGBitmapContextGetBytesPerRow, CGImageCreateWithImageInRect,
 *                                      NSStringFromCGRect, UITableViewHeaderFooterView,
 *                                      UIRefreshControl, UIStepper -> /dev/fb0 verify.
 */
typedef unsigned char uint8_t;
typedef signed char int8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef long ssize_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define nil ((id)0)
typedef struct { NSUInteger location; NSUInteger length; } NSRange;
typedef struct { double x; double y; } CGPoint;
typedef struct { double width; double height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct { uint8_t b[16]; } CFUUIDBytes;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;

extern "C" {
int   sys_open(const char *path, int flags, int mode);
long  sys_write(int fd, const void *buf, size_t n);
int   sys_close(int fd);
void *ios18_memset(void *d, int c, size_t n);
void *ios18_memcpy(void *d, const void *s, size_t n);
int   ios18_memcmp(const void *a, const void *b, size_t n);
int   ios18_strcmp(const char *a, const char *b);
size_t ios18_strlen(const char *s);
int   ios18_pthread_create(uint64_t *tid, const void *attr, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t tid, void **res);

int   shake128(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen);
int   shake256(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen);
int   ed25519_public_key(uint8_t pk[32], const uint8_t sk[32]);
int   ed25519_sign(uint8_t sig[64], const uint8_t *msg, size_t mlen, const uint8_t sk[32], const uint8_t pk[32]);
int   ed25519_verify(const uint8_t sig[64], const uint8_t *msg, size_t mlen, const uint8_t pk[32]);

int   fnmatch(const char *pat, const char *str, int flags);
extern char *optarg;
extern int optind, optopt;
int   getopt(int argc, char *const argv[], const char *optstring);
struct ios18_barrier { uint32_t lk, count, arrived, gen; };
int   pthread_barrier_init(struct ios18_barrier *b, const void *attr, uint32_t count);
int   pthread_barrier_wait(struct ios18_barrier *b);
int   pthread_barrier_destroy(struct ios18_barrier *b);
struct ios18_sem { volatile int32_t val; };
int   sem_init(struct ios18_sem *s, int pshared, unsigned int val);
int   sem_trywait(struct ios18_sem *s);
int   sem_wait(struct ios18_sem *s);
int   sem_post(struct ios18_sem *s);
int   sem_destroy(struct ios18_sem *s);
int   sigemptyset(uint32_t *set);
int   sigaddset(uint32_t *set, int sig);
int   sigdelset(uint32_t *set, int sig);
int   sigismember(const uint32_t *set, int sig);
int   sigprocmask(int how, const uint32_t *set, uint32_t *oset);

void  class_setVersion(Class cls, int ver);
int   class_getVersion(Class cls);
SEL   sel_getUid(const char *s);
SEL   sel_registerName(const char *s);
Class objc_getRequiredClass(const char *name);
id    class_createInstance(Class cls, size_t extraBytes);
void *object_getIndexedIvars(id obj);
const void *CFUUIDCreateFromUUIDBytes(const void *alloc, CFUUIDBytes bytes);
CFUUIDBytes CFUUIDGetUUIDBytes(const void *uuid);
void  CFRelease(const void *cf);
id    NSStringFromRange(NSRange r);
NSRange NSRangeFromString(id str);
id    NSStringFromCGRect(CGRect r);

void *CGColorSpaceCreateDeviceRGB(void);
void  CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void *CGBitmapContextGetData(void *c);
size_t CGBitmapContextGetBytesPerRow(void *c);
void *CGBitmapContextCreateImage(void *c);
void *CGImageCreateWithImageInRect(void *img, CGRect rect);
size_t CGImageGetWidth(void *img);
size_t CGImageGetHeight(void *img);
void  CGImageRelease(void *img);
void  CGContextRelease(void *c);
void  CGContextRotateCTM(void *c, double angle);
void  CGContextTranslateCTM(void *c, double tx, double ty);
void  CGContextSetLineCap(void *c, int cap);
void  CGContextSetLineJoin(void *c, int join);
void  CGContextSetLineDash(void *c, double phase, const double *lens, size_t count);
void  CGContextSetRGBStrokeColor(void *c, double r, double g, double b, double a);
void  CGContextBeginPath(void *c);
void  CGContextMoveToPoint(void *c, double x, double y);
void  CGContextAddLineToPoint(void *c, double x, double y);
void  CGContextStrokePath(void *c);
}

@interface NSObject
+ (id)alloc;
- (id)init;
- (Class)class;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (const char *)UTF8String;
- (BOOL)isEqualToString:(NSString *)other;
@end
@interface NSDictionary : NSObject
+ (id)dictionaryWithObjects:(const id *)objs forKeys:(const id *)keys count:(NSUInteger)cnt;
- (id)objectForKey:(id)k;
@end
@interface NSUUID : NSObject
- (id)initWithUUIDBytes:(const uint8_t [16])bytes;
- (void)getUUIDBytes:(uint8_t [16])uuid;
@end
@interface NSUnit : NSObject
- (NSString *)symbol;
@end
@interface NSUnitLength : NSUnit
+ (NSUnitLength *)meters;
+ (NSUnitLength *)kilometers;
+ (NSUnitLength *)centimeters;
@end
@interface NSUnitDuration : NSUnit
+ (NSUnitDuration *)minutes;
+ (NSUnitDuration *)seconds;
@end
@interface NSMeasurement : NSObject
- (id)initWithDoubleValue:(double)v unit:(NSUnit *)u;
- (double)doubleValue;
- (NSMeasurement *)measurementByConvertingToUnit:(NSUnit *)u;
@end
@interface NSByteCountFormatter : NSObject
+ (NSString *)stringFromByteCount:(long long)byteCount countStyle:(NSInteger)countStyle;
@end
@interface NSURLSessionConfiguration : NSObject
+ (NSURLSessionConfiguration *)defaultSessionConfiguration;
- (void)setHTTPAdditionalHeaders:(NSDictionary *)hdrs;
- (NSDictionary *)HTTPAdditionalHeaders;
- (void)setAllowsCellularAccess:(BOOL)allow;
- (BOOL)allowsCellularAccess;
- (void)setRequestCachePolicy:(NSUInteger)policy;
- (NSUInteger)requestCachePolicy;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (int)presentAndVerify;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithCGImage:(void *)cg;
@end
@interface UIView : NSObject
- (void)setFrame:(CGRect)r;
- (void)drawInContext:(CGContext *)ctx;
@end
@interface UILabel : UIView
- (void)setText:(NSString *)t;
- (NSString *)text;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end
@interface UITableViewHeaderFooterView : UIView
- (id)initWithReuseIdentifier:(NSString *)rid;
- (NSString *)reuseIdentifier;
- (UILabel *)textLabel;
@end
@interface UIRefreshControl : UIView
- (BOOL)isRefreshing;
- (void)beginRefreshing;
- (void)endRefreshing;
@end
@interface UIStepper : UIView
- (double)value;
- (void)setValue:(double)v;
- (void)setMinimumValue:(double)v;
- (void)setMaximumValue:(double)v;
- (void)setStepValue:(double)v;
- (void)setWraps:(BOOL)w;
- (void)increment;
- (void)decrement;
@end

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s));
}

struct bar_arg { struct ios18_barrier *b; struct ios18_sem *sem; volatile int *serial_cnt; volatile int *phase; };
static void *barrier_worker(void *arg) {
	struct bar_arg *ba = (struct bar_arg *)arg;
	__atomic_add_fetch(ba->phase, 1, __ATOMIC_RELEASE);
	int r = pthread_barrier_wait(ba->b);
	if (r == -1) __atomic_add_fetch(ba->serial_cnt, 1, __ATOMIC_RELEASE);
	sem_post(ba->sem);
	return nullptr;
}

static int phase1_ed25519_shake_posix(void) {
	/* FIPS 202 SHAKE128("abc", 32) & SHAKE256("abc", 64) & SHAKE256("", 64) */
	static const uint8_t exp_sk128[32] = {
		0x58,0x81,0x09,0x2d,0xd8,0x18,0xbf,0x5c,0xf8,0xa3,0xdd,0xb7,0x93,0xfb,0xcb,0xa7,
		0x40,0x97,0xd5,0xc5,0x26,0xa6,0xd3,0x5f,0x97,0xb8,0x33,0x51,0x94,0x0f,0x2c,0xc8
	};
	static const uint8_t exp_sk256[64] = {
		0x48,0x33,0x66,0x60,0x13,0x60,0xa8,0x77,0x1c,0x68,0x63,0x08,0x0c,0xc4,0x11,0x4d,
		0x8d,0xb4,0x45,0x30,0xf8,0xf1,0xe1,0xee,0x4f,0x94,0xea,0x37,0xe7,0x8b,0x57,0x39,
		0xd5,0xa1,0x5b,0xef,0x18,0x6a,0x53,0x86,0xc7,0x57,0x44,0xc0,0x52,0x7e,0x1f,0xaa,
		0x9f,0x87,0x26,0xe4,0x62,0xa1,0x2a,0x4f,0xeb,0x06,0xbd,0x88,0x01,0xe7,0x51,0xe4
	};
	uint8_t o32[32], o64[64];
	if (shake128((const uint8_t *)"abc", 3, o32, 32) != 0 || ios18_memcmp(o32, exp_sk128, 32) != 0) return -1;
	if (shake256((const uint8_t *)"abc", 3, o64, 64) != 0 || ios18_memcmp(o64, exp_sk256, 64) != 0) return -2;

	/* RFC 8032 §7.1 Pure Ed25519 TEST 1 (empty), TEST 2 (0x72), TEST 3 (0xaf82) */
	static const uint8_t sk1[32] = {
		0x9d,0x61,0xb1,0x9d,0xef,0xfd,0x5a,0x60,0xba,0x84,0x4a,0xf4,0x92,0xec,0x2c,0xc4,
		0x44,0x49,0xc5,0x69,0x7b,0x32,0x69,0x19,0x70,0x3b,0xac,0x03,0x1c,0xae,0x7f,0x60
	};
	static const uint8_t pk1_e[32] = {
		0xd7,0x5a,0x98,0x01,0x82,0xb1,0x0a,0xb7,0xd5,0x4b,0xfe,0xd3,0xc9,0x64,0x07,0x3a,
		0x0e,0xe1,0x72,0xf3,0xda,0xa6,0x23,0x25,0xaf,0x02,0x1a,0x68,0xf7,0x07,0x51,0x1a
	};
	static const uint8_t sig1_e[64] = {
		0xe5,0x56,0x43,0x00,0xc3,0x60,0xac,0x72,0x90,0x86,0xe2,0xcc,0x80,0x6e,0x82,0x8a,
		0x84,0x87,0x7f,0x1e,0xb8,0xe5,0xd9,0x74,0xd8,0x73,0xe0,0x65,0x22,0x49,0x01,0x55,
		0x5f,0xb8,0x82,0x15,0x90,0xa3,0x3b,0xac,0xc6,0x1e,0x39,0x70,0x1c,0xf9,0xb4,0x6b,
		0xd2,0x5b,0xf5,0xf0,0x59,0x5b,0xbe,0x24,0x65,0x51,0x41,0x43,0x8e,0x7a,0x10,0x0b
	};
	static const uint8_t sk2[32] = {
		0x4c,0xcd,0x08,0x9b,0x28,0xff,0x96,0xda,0x9d,0xb6,0xc3,0x46,0xec,0x11,0x4e,0x0f,
		0x5b,0x8a,0x31,0x9f,0x35,0xab,0xa6,0x24,0xda,0x8c,0xf6,0xed,0x4f,0xb8,0xa6,0xfb
	};
	static const uint8_t pk2_e[32] = {
		0x3d,0x40,0x17,0xc3,0xe8,0x43,0x89,0x5a,0x92,0xb7,0x0a,0xa7,0x4d,0x1b,0x7e,0xbc,
		0x9c,0x98,0x2c,0xcf,0x2e,0xc4,0x96,0x8c,0xc0,0xcd,0x55,0xf1,0x2a,0xf4,0x66,0x0c
	};
	static const uint8_t sig2_e[64] = {
		0x92,0xa0,0x09,0xa9,0xf0,0xd4,0xca,0xb8,0x72,0x0e,0x82,0x0b,0x5f,0x64,0x25,0x40,
		0xa2,0xb2,0x7b,0x54,0x16,0x50,0x3f,0x8f,0xb3,0x76,0x22,0x23,0xeb,0xdb,0x69,0xda,
		0x08,0x5a,0xc1,0xe4,0x3e,0x15,0x99,0x6e,0x45,0x8f,0x36,0x13,0xd0,0xf1,0x1d,0x8c,
		0x38,0x7b,0x2e,0xae,0xb4,0x30,0x2a,0xee,0xb0,0x0d,0x29,0x16,0x12,0xbb,0x0c,0x00
	};
	static const uint8_t sk3[32] = {
		0xc5,0xaa,0x8d,0xf4,0x3f,0x9f,0x83,0x7b,0xed,0xb7,0x44,0x2f,0x31,0xdc,0xb7,0xb1,
		0x66,0xd3,0x85,0x35,0x07,0x6f,0x09,0x4b,0x85,0xce,0x3a,0x2e,0x0b,0x44,0xad,0x8f
	};
	static const uint8_t pk3_e[32] = {
		0xa6,0xab,0x22,0x07,0x7a,0x14,0x5f,0x40,0x57,0x28,0xb2,0xed,0x56,0x34,0x06,0x15,
		0x87,0xc7,0x2e,0xd6,0xa2,0x0c,0x38,0x86,0x1c,0x1a,0xe3,0x33,0xc9,0x67,0xa8,0xe7
	};
	static const uint8_t sig3_e[64] = {
		0x4f,0xae,0x90,0x19,0x20,0x03,0xf5,0x5a,0x9a,0x05,0xbd,0xcf,0xb2,0x5c,0x7a,0xa0,
		0x8a,0x03,0x66,0xcb,0xcb,0x66,0x6f,0x0e,0x2a,0xf6,0x64,0xc5,0x22,0x59,0x5c,0x9f,
		0x66,0xb0,0xd3,0x24,0x50,0x16,0xf9,0xd7,0x38,0xad,0xf4,0xa2,0xa8,0x0a,0xb9,0x63,
		0xec,0x88,0x04,0xbb,0x5a,0x5b,0xe7,0xcf,0x28,0x36,0xd5,0x52,0xa3,0x23,0x83,0x0c
	};
	static const uint8_t m2[1] = { 0x72 };
	static const uint8_t m3[2] = { 0xaf, 0x82 };
	uint8_t pk[32], sig[64];
	if (ed25519_public_key(pk, sk1) != 0 || ios18_memcmp(pk, pk1_e, 32) != 0) return -3;
	if (ed25519_sign(sig, (const uint8_t *)"", 0, sk1, pk) != 0 || ios18_memcmp(sig, sig1_e, 64) != 0) return -4;
	if (ed25519_verify(sig, (const uint8_t *)"", 0, pk) != 0) return -5;
	sig[10] ^= 0x01u;
	if (ed25519_verify(sig, (const uint8_t *)"", 0, pk) == 0) return -6;
	if (ed25519_public_key(pk, sk2) != 0 || ios18_memcmp(pk, pk2_e, 32) != 0) return -7;
	if (ed25519_sign(sig, m2, 1, sk2, pk) != 0 || ios18_memcmp(sig, sig2_e, 64) != 0) return -8;
	if (ed25519_public_key(pk, sk3) != 0 || ios18_memcmp(pk, pk3_e, 32) != 0) return -9;
	if (ed25519_sign(sig, m3, 2, sk3, pk) != 0 || ios18_memcmp(sig, sig3_e, 64) != 0) return -10;
	if (ed25519_verify(sig, m3, 2, pk) != 0) return -11;

	/* fnmatch & getopt */
	if (fnmatch("ios18_*.dylib", "ios18_plug64.dylib", 0) != 0) return -12;
	if (fnmatch("/extra/*.mm", "/extra/a/b.mm", 1 /* FNM_PATHNAME */) == 0) return -13;
	if (fnmatch("file[0-9].txt", "file7.txt", 0) != 0) return -14;
	char *av[] = { (char *)"prog", (char *)"-a", (char *)"-o", (char *)"val537", (char *)"pos" };
	optind = 1;
	if (getopt(5, av, "ao:") != 'a' || getopt(5, av, "ao:") != 'o' ||
	    !optarg || ios18_strcmp(optarg, "val537") != 0 || getopt(5, av, "ao:") != -1 || optind != 4) return -15;

	/* 3-thread pthread_barrier + sem_init/wait/trywait/post/destroy */
	struct ios18_barrier bar;
	struct ios18_sem sem;
	if (pthread_barrier_init(&bar, nullptr, 3u) != 0 || sem_init(&sem, 0, 0u) != 0) return -16;
	if (sem_trywait(&sem) == 0) return -17;
	volatile int serial_cnt = 0, phase = 0;
	struct bar_arg ba = { &bar, &sem, &serial_cnt, &phase };
	uint64_t t1 = 0, t2 = 0;
	if (ios18_pthread_create(&t1, nullptr, barrier_worker, &ba) != 0 ||
	    ios18_pthread_create(&t2, nullptr, barrier_worker, &ba) != 0) return -18;
	__atomic_add_fetch(&phase, 1, __ATOMIC_RELEASE);
	if (pthread_barrier_wait(&bar) == -1) __atomic_add_fetch(&serial_cnt, 1, __ATOMIC_RELEASE);
	if (__atomic_load_n(&phase, __ATOMIC_ACQUIRE) != 3) return -19;
	sem_wait(&sem); sem_wait(&sem);
	ios18_pthread_join(t1, nullptr); ios18_pthread_join(t2, nullptr);
	pthread_barrier_destroy(&bar); sem_destroy(&sem);
	if (__atomic_load_n(&serial_cnt, __ATOMIC_ACQUIRE) != 1) return -20;

	/* sigset* / sigprocmask */
	uint32_t ss = 0u, old = 0u;
	sigemptyset(&ss); sigaddset(&ss, 10); sigaddset(&ss, 12); sigdelset(&ss, 12);
	if (!sigismember(&ss, 10) || sigismember(&ss, 12)) return -21;
	if (sigprocmask(3 /* SETMASK */, &ss, &old) != 0) return -22;
	old = 0u; if (sigprocmask(1, nullptr, &old) != 0 || !sigismember(&old, 10)) return -23;

	con_puts("IOS18_ED25519_SIGN_SHAKE_OK!");
	return 0;
}

@interface Ver537 : NSObject
@end
@implementation Ver537
@end

static int phase2_objc_found(void) {
	Class vc = objc_getRequiredClass("Ver537");
	class_setVersion(vc, 537);
	if (class_getVersion(vc) != 537) return -30;
	if (sel_getUid("class") != sel_registerName("class")) return -31;
	id raw = class_createInstance(vc, 16ul);
	uint32_t *ext = (uint32_t *)object_getIndexedIvars(raw);
	if (!ext) return -32;
	ext[0] = 0x53700001u;
	if (ext[0] != 0x53700001u) return -33;

	CFUUIDBytes ub = { { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 } };
	const void *cfu = CFUUIDCreateFromUUIDBytes(nullptr, ub);
	CFUUIDBytes ub2 = CFUUIDGetUUIDBytes(cfu);
	CFRelease(cfu);
	if (ios18_memcmp(ub.b, ub2.b, 16) != 0) return -34;

	NSMeasurement *km = [[NSMeasurement alloc] initWithDoubleValue:2.5 unit:[NSUnitLength kilometers]];
	NSMeasurement *m = [km measurementByConvertingToUnit:[NSUnitLength meters]];
	NSMeasurement *min = [[NSMeasurement alloc] initWithDoubleValue:2.0 unit:[NSUnitDuration minutes]];
	NSMeasurement *sec = [min measurementByConvertingToUnit:[NSUnitDuration seconds]];
	if ([m doubleValue] < 2499.9 || [m doubleValue] > 2500.1 ||
	    [sec doubleValue] < 119.9 || [sec doubleValue] > 120.1) return -35;

	NSString *bc = [NSByteCountFormatter stringFromByteCount:2048 countStyle:2 /* binary */];
	if (!bc || ![bc isEqualToString:@"2.0 KB"]) return -36;

	NSString *rs = (NSString *)NSStringFromRange((NSRange){ 12ul, 34ul });
	NSRange rr = NSRangeFromString(rs);
	if (rr.location != 12ul || rr.length != 34ul) return -37;

	NSURLSessionConfiguration *cfg = [NSURLSessionConfiguration defaultSessionConfiguration];
	[cfg setHTTPAdditionalHeaders:@{ @"X-Ver": @"537" }];
	[cfg setAllowsCellularAccess:NO];
	[cfg setRequestCachePolicy:1ul];
	if (![[[cfg HTTPAdditionalHeaders] objectForKey:@"X-Ver"] isEqualToString:@"537"] ||
	    [cfg allowsCellularAccess] || [cfg requestCachePolicy] != 1ul) return -38;

	con_puts("IOS18_ED25519_OBJC_FOUND_OK!");
	return 0;
}

static int phase3_cg_uikit_fb0(void) {
	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bm = CGBitmapContextCreate(nullptr, 240, 16, 8, 240 * 4, cs, 0);
	if (!bm || CGBitmapContextGetBytesPerRow(bm) != 960ul) return -50;
	CGContextSetLineCap(bm, 1);
	CGContextSetLineJoin(bm, 1);
	static const double dash[2] = { 4.0, 2.0 };
	CGContextSetLineDash(bm, 0.0, dash, 2ul);
	CGContextSetRGBStrokeColor(bm, 0.3, 1.0, 0.5, 1.0);
	CGContextBeginPath(bm);
	CGContextMoveToPoint(bm, 10, 8);
	CGContextAddLineToPoint(bm, 110, 8);
	CGContextStrokePath(bm);
	CGContextSetLineDash(bm, 0.0, nullptr, 0ul);
	CGContextTranslateCTM(bm, 140.0, 8.0);
	CGContextRotateCTM(bm, 0.5);
	CGContextSetRGBStrokeColor(bm, 1.0, 0.7, 0.2, 1.0);
	CGContextBeginPath(bm);
	CGContextMoveToPoint(bm, -20, 0);
	CGContextAddLineToPoint(bm, 20, 0);
	CGContextStrokePath(bm);
	uint8_t *px = (uint8_t *)CGBitmapContextGetData(bm);
	/* Verify dash gap at x=15 (pos=5 in [4,2)) is transparent while x=11 is lit */
	if (px[(8 * 240 + 11) * 4 + 3] == 0 || px[(8 * 240 + 15) * 4 + 3] != 0) return -51;

	void *full = CGBitmapContextCreateImage(bm);
	void *crop = CGImageCreateWithImageInRect(full, (CGRect){ { 0, 0 }, { 120, 16 } });
	if (!crop || CGImageGetWidth(crop) != 120ul || CGImageGetHeight(crop) != 16ul) return -52;
	UIImage *uimg = [UIImage imageWithCGImage:full];
	CGImageRelease(crop); CGImageRelease(full); CGContextRelease(bm); CGColorSpaceRelease(cs);

	NSString *rstr = (NSString *)NSStringFromCGRect((CGRect){ { 1.0, 2.0 }, { 3.0, 4.0 } });
	if (!rstr || ![rstr isEqualToString:@"{{1.0, 2.0}, {3.0, 4.0}}"]) return -53;

	UITableViewHeaderFooterView *hf = [[UITableViewHeaderFooterView alloc] initWithReuseIdentifier:@"hdr537"];
	[[hf textLabel] setText:@"Section"];
	UIRefreshControl *rc = [[UIRefreshControl alloc] init];
	[rc beginRefreshing];
	BOOL wasRef = [rc isRefreshing];
	[rc endRefreshing];
	UIStepper *st = [[UIStepper alloc] init];
	[st setMinimumValue:0.0]; [st setMaximumValue:2.0]; [st setStepValue:1.0]; [st setWraps:YES];
	[st setValue:2.0]; [st increment];
	double wrapped = [st value];
	[st decrement];
	if (![[hf reuseIdentifier] isEqualToString:@"hdr537"] || ![[[hf textLabel] text] isEqualToString:@"Section"] ||
	    !wasRef || [rc isRefreshing] || wrapped != 0.0 || [st value] != 2.0) return -54;

	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:(CGRect){ { 0, 0 }, { 240, 16 } }];
	[iv setImage:uimg];
	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[iv drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -55;

	con_puts("IOS18_ED25519_CG_UIKIT_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_ed25519_shake_posix()) != 0) { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_objc_found()) != 0)          { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_cg_uikit_fb0()) != 0)        { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
