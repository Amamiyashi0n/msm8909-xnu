/*
 * Milestone #538 genuine ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_p256_64): compiled with FULL -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 * -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong.
 *
 * Phases:
 *   1. IOS18_P256_HKDF_POSIX_OK!      HKDF-SHA384/SHA512, NIST P-256 ECDH + ECDSA (fixed k & RFC 6979),
 *                                     tamper reject, POSIX pthread_key_* multi-thread TSD,
 *                                     pthread_attr_*, pread/pwrite/ftruncate/fsync, qsort_r, sched_yield.
 *   2. IOS18_P256_OBJC_FOUND_OK!      libobjc64 sel_isMapped, property_copyAttributeList/Value,
 *                                     NSDateInterval, NSCachedURLResponse/NSURLCache,
 *                                     NSFileManager createSymbolicLinkAtPath/destinationOfSymbolicLinkAtPath.
 *   3. IOS18_P256_LAYER_UIKIT_FB0_OK! CGContextSetAlpha, CAShapeLayer, CAGradientLayer,
 *                                     UIPickerView delegate/dataSource -> /dev/fb0 verify.
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef short int16_t;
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
typedef struct { double x; double y; } CGPoint;
typedef struct { double width; double height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef struct { const char *name; const char *value; } objc_property_attribute_t;

extern "C" {
int   sys_open(const char *path, int flags, int mode);
long  sys_write(int fd, const void *buf, size_t n);
int   sys_close(int fd);
int   sys_unlink(const char *path);
void *ios18_malloc(size_t n);
void  ios18_free(void *p);
void *ios18_memset(void *d, int c, size_t n);
void *ios18_memcpy(void *d, const void *s, size_t n);
int   ios18_memcmp(const void *a, const void *b, size_t n);
int   ios18_strcmp(const char *a, const char *b);
size_t ios18_strlen(const char *s);
int   ios18_pthread_create(uint64_t *tid, const void *attr, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t tid, void **res);

int   hkdf_sha384(const uint8_t *salt, size_t slen, const uint8_t *ikm, size_t ilen,
                  const uint8_t *info, size_t nlen, uint8_t *okm, size_t olen);
int   hkdf_sha512(const uint8_t *salt, size_t slen, const uint8_t *ikm, size_t ilen,
                  const uint8_t *info, size_t nlen, uint8_t *okm, size_t olen);
int   p256_public_key(uint8_t pub[65], const uint8_t priv[32]);
int   p256_ecdh(uint8_t shared[32], const uint8_t priv[32], const uint8_t peer_pub[65]);
int   p256_ecdsa_sign_hash(uint8_t sig[64], const uint8_t hash32[32], const uint8_t priv[32], const uint8_t k32[32]);
int   p256_ecdsa_sign_sha256(uint8_t sig[64], const uint8_t *msg, size_t mlen, const uint8_t priv[32]);
int   p256_ecdsa_verify(const uint8_t sig[64], const uint8_t hash32[32], const uint8_t pub[65]);

int   pthread_key_create(uint32_t *k, void (*d)(void *));
int   pthread_key_delete(uint32_t k);
int   pthread_setspecific(uint32_t k, const void *v);
void *pthread_getspecific(uint32_t k);
struct p_attr { size_t stacksize; int detachstate; };
int   pthread_attr_init(struct p_attr *a);
int   pthread_attr_destroy(struct p_attr *a);
int   pthread_attr_setstacksize(struct p_attr *a, size_t sz);
int   pthread_attr_getstacksize(const struct p_attr *a, size_t *sz);
int   pthread_attr_setdetachstate(struct p_attr *a, int ds);
int   pthread_attr_getdetachstate(const struct p_attr *a, int *ds);
long  pread(int fd, void *buf, size_t n, int64_t off);
long  pwrite(int fd, const void *buf, size_t n, int64_t off);
int   fsync(int fd);
int   ftruncate(int fd, int64_t len);
int   sched_yield(void);
void  qsort_r(void *base, size_t nmemb, size_t size, void *thunk,
              int (*cmp)(void *, const void *, const void *));

SEL   sel_registerName(const char *s);
int   sel_isMapped(SEL s);
Class objc_getRequiredClass(const char *name);
const void *class_getProperty(Class cls, const char *name);
objc_property_attribute_t *property_copyAttributeList(const void *prop, uint32_t *outCount);
char *property_copyAttributeValue(const void *prop, const char *attrName);

void *CGColorSpaceCreateDeviceRGB(void);
void  CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void *CGBitmapContextGetData(void *c);
void *CGBitmapContextCreateImage(void *c);
void  CGImageRelease(void *img);
void  CGContextRelease(void *c);
void  CGContextSetAlpha(void *c, double alpha);
void  CGContextSetRGBFillColor(void *c, double r, double g, double b, double a);
void  CGContextFillRect(void *c, CGRect r);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (BOOL)isEqualToString:(NSString *)o;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)len;
- (NSUInteger)length;
@end
@interface NSArray : NSObject
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt;
@end
@interface NSDate : NSObject
+ (NSDate *)dateWithTimeIntervalSince1970:(double)secs;
- (double)timeIntervalSince1970;
@end
@interface NSDateInterval : NSObject
- (id)initWithStartDate:(NSDate *)s endDate:(NSDate *)e;
- (id)initWithStartDate:(NSDate *)s duration:(double)d;
- (double)duration;
- (BOOL)containsDate:(NSDate *)d;
- (BOOL)intersectsDateInterval:(NSDateInterval *)o;
- (NSDateInterval *)intersectionWithDateInterval:(NSDateInterval *)o;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)s;
@end
@interface NSURLRequest : NSObject
+ (NSURLRequest *)requestWithURL:(NSURL *)u;
@end
@interface NSHTTPURLResponse : NSObject
- (id)initWithURL:(NSURL *)u statusCode:(NSInteger)sc headerFields:(id)h;
@end
@interface NSCachedURLResponse : NSObject
- (id)initWithResponse:(id)r data:(NSData *)d;
- (NSData *)data;
@end
@interface NSURLCache : NSObject
+ (NSURLCache *)sharedURLCache;
- (void)storeCachedResponse:(NSCachedURLResponse *)cr forRequest:(NSURLRequest *)req;
- (NSCachedURLResponse *)cachedResponseForRequest:(NSURLRequest *)req;
- (void)removeCachedResponseForRequest:(NSURLRequest *)req;
- (NSUInteger)currentMemoryUsage;
@end
@interface NSFileManager : NSObject
+ (NSFileManager *)defaultManager;
- (BOOL)createSymbolicLinkAtPath:(NSString *)p withDestinationPath:(NSString *)d error:(id *)err;
- (NSString *)destinationOfSymbolicLinkAtPath:(NSString *)p error:(id *)err;
@end
@interface UIColor : NSObject
+ (UIColor *)redColor;
+ (UIColor *)blueColor;
+ (UIColor *)greenColor;
+ (UIColor *)systemBlueColor;
@end
@interface UIBezierPath : NSObject
+ (UIBezierPath *)bezierPathWithRect:(CGRect)r;
@end
@interface CALayer : NSObject
- (void)setOpacity:(double)o;
@end
@interface CAShapeLayer : CALayer
- (void)setPath:(UIBezierPath *)p;
- (void)setFillColor:(UIColor *)c;
- (void)setStrokeColor:(UIColor *)c;
- (void)setLineWidth:(double)w;
- (void)drawInContext:(void *)bctx;
@end
@interface CAGradientLayer : CALayer
- (void)setColors:(NSArray *)cols;
- (void)setStartPoint:(CGPoint)p;
- (void)setEndPoint:(CGPoint)p;
- (void)drawInContext:(void *)bctx inRect:(CGRect)r;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithCGImage:(void *)cg;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (int)presentAndVerify;
@end
@interface UIView : NSObject
- (void)setFrame:(CGRect)r;
- (void)drawInContext:(CGContext *)ctx;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end
@interface UIPickerView : UIView
- (void)setDataSource:(id)ds;
- (void)setDelegate:(id)del;
- (void)reloadAllComponents;
- (NSInteger)numberOfComponents;
- (void)selectRow:(NSInteger)row inComponent:(NSInteger)comp animated:(BOOL)anim;
- (NSInteger)selectedRowInComponent:(NSInteger)comp;
@end

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

struct tsd_arg { uint32_t key; uint64_t val; volatile int ok; };
static void *tsd_worker(void *arg) {
	struct tsd_arg *ta = (struct tsd_arg *)arg;
	if (pthread_setspecific(ta->key, (const void *)ta->val) != 0) return nullptr;
	(void)sched_yield();
	if ((uint64_t)pthread_getspecific(ta->key) == ta->val) ta->ok = 1;
	return nullptr;
}
static int cmp_dir(void *thunk, const void *a, const void *b) {
	int dir = *(int *)thunk;
	int va = *(const int *)a, vb = *(const int *)b;
	return (va - vb) * dir;
}

static int phase1_p256_hkdf_posix(void) {
	static const uint8_t ikm[22] = { 0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb,0xb };
	static const uint8_t salt[13] = { 0,1,2,3,4,5,6,7,8,9,10,11,12 };
	static const uint8_t info[10] = { 0xf0,0xf1,0xf2,0xf3,0xf4,0xf5,0xf6,0xf7,0xf8,0xf9 };
	static const uint8_t exp384[42] = {
		0x9b,0x50,0x97,0xa8,0x60,0x38,0xb8,0x05,0x30,0x90,0x76,0xa4,0x4b,0x3a,0x9f,0x38,
		0x06,0x3e,0x25,0xb5,0x16,0xdc,0xbf,0x36,0x9f,0x39,0x4c,0xfa,0xb4,0x36,0x85,0xf7,
		0x48,0xb6,0x45,0x77,0x63,0xe4,0xf0,0x20,0x4f,0xc5
	};
	static const uint8_t exp512[42] = {
		0x83,0x23,0x90,0x08,0x6c,0xda,0x71,0xfb,0x47,0x62,0x5b,0xb5,0xce,0xb1,0x68,0xe4,
		0xc8,0xe2,0x6a,0x1a,0x16,0xed,0x34,0xd9,0xfc,0x7f,0xe9,0x2c,0x14,0x81,0x57,0x93,
		0x38,0xda,0x36,0x2c,0xb8,0xd9,0xf9,0x25,0xd7,0xcb
	};
	uint8_t okm[42];
	if (hkdf_sha384(salt, 13, ikm, 22, info, 10, okm, 42) != 0 || ios18_memcmp(okm, exp384, 42) != 0) return -1;
	if (hkdf_sha512(salt, 13, ikm, 22, info, 10, okm, 42) != 0 || ios18_memcmp(okm, exp512, 42) != 0) return -2;

	static const uint8_t da[32] = {
		0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,0x10,
		0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f,0x20
	};
	static const uint8_t db[32] = {
		0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f,0x30,
		0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3a,0x3b,0x3c,0x3d,0x3e,0x3f,0x40
	};
	static const uint8_t pa_e[65] = {
		0x04,
		0x51,0x5c,0x3d,0x6e,0xb9,0xe3,0x96,0xb9,0x04,0xd3,0xfe,0xca,0x7f,0x54,0xfd,0xcd,
		0x0c,0xc1,0xe9,0x97,0xbf,0x37,0x5d,0xca,0x51,0x5a,0xd0,0xa6,0xc3,0xb4,0x03,0x5f,
		0x45,0x36,0xbe,0x3a,0x50,0xf3,0x18,0xfb,0xf9,0xa5,0x47,0x59,0x02,0xa2,0x21,0x50,
		0x2b,0xef,0x0d,0x57,0xe0,0x8c,0x53,0xb2,0xcc,0x0a,0x56,0xf1,0x7d,0x9f,0x93,0x54
	};
	static const uint8_t pb_e[65] = {
		0x04,
		0x1f,0x14,0x01,0x46,0xbf,0xb1,0xb2,0x51,0xf8,0x4f,0x4d,0xdb,0xe0,0xd4,0xcd,0xcf,
		0xd7,0x7a,0xfd,0x98,0x4a,0x95,0x20,0xe3,0x57,0x94,0x02,0x1f,0x83,0x12,0xbb,0x9e,
		0xec,0x99,0x5a,0x08,0xb1,0xfa,0x77,0x04,0xdf,0x3d,0xcc,0x0b,0x50,0xa9,0x66,0x52,
		0x63,0xfb,0x77,0x11,0xf9,0x5f,0x9f,0x8a,0x44,0x9c,0x50,0x96,0xe4,0x7c,0x89,0x2b
	};
	static const uint8_t sh_e[32] = {
		0x4f,0xe2,0x43,0x90,0x8f,0x37,0x8a,0xa1,0xc2,0xa6,0x95,0x38,0x82,0x2e,0x6e,0xd9,
		0x08,0xc3,0x22,0x5d,0x86,0x92,0x57,0x55,0x07,0xc6,0x49,0x90,0x12,0x45,0x15,0x0a
	};
	static const uint8_t mh[32] = {
		0xfa,0xff,0xef,0x0e,0xf7,0xd9,0x7c,0xd8,0x79,0x60,0x4e,0xc3,0xd8,0x63,0xc6,0xaa,
		0x5b,0x2b,0xa9,0x8b,0xa4,0x13,0x6a,0xbe,0x83,0xe0,0x6a,0xc2,0x77,0x72,0x90,0x6c
	};
	static const uint8_t kfix[32] = {
		0x51,0x9b,0x42,0x3d,0x71,0x5f,0x8b,0x58,0x1f,0x4f,0xa8,0xee,0x59,0xf4,0x77,0x1a,
		0x5b,0x44,0xc8,0x13,0x0b,0x4e,0x3e,0xac,0xca,0x54,0xa5,0x6d,0xda,0x72,0xb4,0x64
	};
	static const uint8_t sig_fix_e[64] = {
		0x1c,0xcb,0xe9,0x1c,0x07,0x5f,0xc7,0xf4,0xf0,0x33,0xbf,0xa2,0x48,0xdb,0x8f,0xcc,
		0xd3,0x56,0x5d,0xe9,0x4b,0xbf,0xb1,0x2f,0x3c,0x59,0xff,0x46,0xc2,0x71,0xbf,0x83,
		0x50,0xbc,0x40,0xa1,0x8c,0x5f,0xc9,0x53,0x9c,0x6f,0xcc,0x9c,0xd8,0x19,0xa2,0x10,
		0x14,0xed,0xba,0x0a,0xfe,0x40,0xf6,0xe5,0xa5,0x59,0x94,0xe8,0x6e,0x46,0xae,0x91
	};
	static const uint8_t sig_6979_e[64] = {
		0xd1,0x9f,0x82,0x41,0xbe,0x6a,0x9a,0x84,0x18,0x45,0xd5,0x0a,0xdf,0x49,0x3d,0x34,
		0x13,0x28,0x32,0x23,0xf8,0x3e,0x76,0xae,0xe6,0x9d,0xe3,0x3d,0x57,0x84,0x68,0x52,
		0x00,0x54,0xf4,0xc6,0xc8,0x37,0x4e,0x67,0x75,0xe6,0x38,0x73,0xc1,0xe3,0x30,0x14,
		0xa0,0x3f,0xb2,0xd7,0x40,0x8a,0x5f,0xee,0x2a,0xab,0x0c,0xbd,0x27,0x31,0x0c,0x27
	};
	uint8_t pa[65], pb[65], sh1[32], sig[64];
	if (p256_public_key(pa, da) != 0 || ios18_memcmp(pa, pa_e, 65) != 0) return -3;
	if (p256_public_key(pb, db) != 0 || ios18_memcmp(pb, pb_e, 65) != 0) return -4;
	if (p256_ecdh(sh1, da, pb) != 0 || ios18_memcmp(sh1, sh_e, 32) != 0) return -5;
	if (p256_ecdsa_sign_hash(sig, mh, da, kfix) != 0 || ios18_memcmp(sig, sig_fix_e, 64) != 0) return -6;
	if (p256_ecdsa_sign_sha256(sig, (const uint8_t *)"ios18-p256-538", 14, da) != 0 ||
	    ios18_memcmp(sig, sig_6979_e, 64) != 0) return -7;
	if (p256_ecdsa_verify(sig, mh, pa) != 0) return -8;
	sig[5] ^= 0x01u;
	if (p256_ecdsa_verify(sig, mh, pa) == 0) return -9;

	/* pthread_key_* multi-thread TSD + pthread_attr_* */
	uint32_t key = 0u;
	if (pthread_key_create(&key, nullptr) != 0 || key == 0u) return -10;
	if (pthread_setspecific(key, (const void *)0x5380001ull) != 0) return -11;
	struct p_attr attr;
	size_t ssz = 0ul; int ds = -1;
	if (pthread_attr_init(&attr) != 0 || pthread_attr_setstacksize(&attr, 262144ul) != 0 ||
	    pthread_attr_setdetachstate(&attr, 1) != 0 || pthread_attr_getstacksize(&attr, &ssz) != 0 ||
	    pthread_attr_getdetachstate(&attr, &ds) != 0 || ssz != 262144ul || ds != 1) return -12;
	pthread_attr_destroy(&attr);
	struct tsd_arg a1 = { key, 0x5381111ull, 0 }, a2 = { key, 0x5382222ull, 0 };
	uint64_t t1 = 0, t2 = 0;
	if (ios18_pthread_create(&t1, nullptr, tsd_worker, &a1) != 0 ||
	    ios18_pthread_create(&t2, nullptr, tsd_worker, &a2) != 0) return -13;
	ios18_pthread_join(t1, nullptr); ios18_pthread_join(t2, nullptr);
	if (!a1.ok || !a2.ok || (uint64_t)pthread_getspecific(key) != 0x5380001ull) return -14;
	pthread_key_delete(key);

	/* pread / pwrite / ftruncate / fsync + qsort_r */
	const char *tf = "/tmp/p256_io_538";
	(void)sys_unlink(tf);
	int fd = sys_open(tf, 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0644);
	if (fd < 0) return -15;
	if (pwrite(fd, "ABCDEFGH", 8, 0) != 8 || pwrite(fd, "538", 3, 2) != 3) return -16;
	if (fsync(fd) != 0 || ftruncate(fd, 6) != 0) return -17;
	char buf[16]; ios18_memset(buf, 0, sizeof(buf));
	if (pread(fd, buf, 16, 0) != 6 || ios18_memcmp(buf, "AB538F", 6) != 0) return -18;
	sys_close(fd); (void)sys_unlink(tf);

	int nums[5] = { 3, 1, 5, 2, 4 }, desc = -1;
	qsort_r(nums, 5, sizeof(int), &desc, cmp_dir);
	if (nums[0] != 5 || nums[4] != 1) return -19;

	con_puts("IOS18_P256_HKDF_POSIX_OK!");
	return 0;
}

@interface Prop538 : NSObject
@property (nonatomic, copy) NSString *title;
@end
@implementation Prop538
@end

@interface PickerDS538 : NSObject { @public NSInteger lastRow; }
- (NSInteger)numberOfComponentsInPickerView:(UIPickerView *)pv;
- (void)pickerView:(UIPickerView *)pv didSelectRow:(NSInteger)r inComponent:(NSInteger)c;
@end
@implementation PickerDS538
- (NSInteger)numberOfComponentsInPickerView:(UIPickerView *)pv { (void)pv; return 2; }
- (void)pickerView:(UIPickerView *)pv didSelectRow:(NSInteger)r inComponent:(NSInteger)c { (void)pv; (void)c; lastRow = r; }
@end

static int phase2_objc_found(void) {
	SEL s = sel_registerName("title");
	if (!sel_isMapped(s) || sel_isMapped((SEL)"definitely_not_mapped_538")) return -30;
	Class pc = objc_getRequiredClass("Prop538");
	const void *pr = class_getProperty(pc, "title");
	if (!pr) return -31;
	uint32_t cnt = 0u;
	objc_property_attribute_t *al = property_copyAttributeList(pr, &cnt);
	char *tv = property_copyAttributeValue(pr, "T");
	char *vv = property_copyAttributeValue(pr, "V");
	int okp = (al && cnt >= 3u && tv && ios18_strcmp(tv, "@\"NSString\"") == 0 && vv && ios18_strcmp(vv, "_title") == 0);
	if (al) ios18_free(al);
	if (tv) ios18_free(tv);
	if (vv) ios18_free(vv);
	if (!okp) return -32;

	NSDate *d0 = [NSDate dateWithTimeIntervalSince1970:100.0];
	NSDate *d1 = [NSDate dateWithTimeIntervalSince1970:200.0];
	NSDate *d2 = [NSDate dateWithTimeIntervalSince1970:150.0];
	NSDateInterval *i1 = [[NSDateInterval alloc] initWithStartDate:d0 endDate:d1];
	NSDateInterval *i2 = [[NSDateInterval alloc] initWithStartDate:d2 duration:100.0];
	NSDateInterval *inter = [i1 intersectionWithDateInterval:i2];
	if (![i1 containsDate:d2] || ![i1 intersectsDateInterval:i2] || !inter || [inter duration] != 50.0) return -33;

	NSURL *u = [NSURL URLWithString:@"http://127.0.0.1/cache538"];
	NSURLRequest *req = [NSURLRequest requestWithURL:u];
	NSHTTPURLResponse *resp = [[NSHTTPURLResponse alloc] initWithURL:u statusCode:200 headerFields:nil];
	NSData *body = [NSData dataWithBytes:"hello538" length:8];
	NSCachedURLResponse *cr = [[NSCachedURLResponse alloc] initWithResponse:resp data:body];
	NSURLCache *cache = [NSURLCache sharedURLCache];
	[cache storeCachedResponse:cr forRequest:req];
	NSCachedURLResponse *hit = [cache cachedResponseForRequest:req];
	if (!hit || [[hit data] length] != 8ul || [cache currentMemoryUsage] != 8ul) return -34;
	[cache removeCachedResponseForRequest:req];
	if ([cache cachedResponseForRequest:req] != nil || [cache currentMemoryUsage] != 0ul) return -35;

	NSFileManager *fm = [NSFileManager defaultManager];
	const char *lp = "/tmp/sym_538";
	(void)sys_unlink(lp);
	if (![fm createSymbolicLinkAtPath:@"/tmp/sym_538" withDestinationPath:@"/tmp/tgt_538" error:nullptr]) return -36;
	NSString *dst = [fm destinationOfSymbolicLinkAtPath:@"/tmp/sym_538" error:nullptr];
	(void)sys_unlink(lp);
	if (!dst || ![dst isEqualToString:@"/tmp/tgt_538"]) return -37;

	con_puts("IOS18_P256_OBJC_FOUND_OK!");
	return 0;
}

static int phase3_layers_uikit_fb0(void) {
	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bm = CGBitmapContextCreate(nullptr, 240, 16, 8, 240 * 4, cs, 0);
	if (!bm) return -50;
	CGContextSetAlpha(bm, 0.5);
	CGContextSetRGBFillColor(bm, 1.0, 0.0, 0.0, 1.0);
	CGContextFillRect(bm, (CGRect){ { 0, 0 }, { 20, 16 } });
	uint8_t *px = (uint8_t *)CGBitmapContextGetData(bm);
	if (px[3] < 120u || px[3] > 136u) return -51;

	CGContextSetAlpha(bm, 1.0);
	CAGradientLayer *gl = [[CAGradientLayer alloc] init];
	id cols[2] = { [UIColor redColor], [UIColor blueColor] };
	[gl setColors:[NSArray arrayWithObjects:cols count:2]];
	[gl setStartPoint:(CGPoint){ 0.0, 0.5 }];
	[gl setEndPoint:(CGPoint){ 1.0, 0.5 }];
	[gl drawInContext:bm inRect:(CGRect){ { 24, 0 }, { 100, 16 } }];
	if (px[(8 * 240 + 24) * 4 + 0] < 240u || px[(8 * 240 + 123) * 4 + 2] < 240u) return -52;

	CAShapeLayer *sl = [[CAShapeLayer alloc] init];
	[sl setPath:[UIBezierPath bezierPathWithRect:(CGRect){ { 130, 2 }, { 60, 12 } }]];
	[sl setFillColor:[UIColor greenColor]];
	[sl setStrokeColor:[UIColor systemBlueColor]];
	[sl setLineWidth:1.0];
	[sl drawInContext:bm];
	if (px[(8 * 240 + 150) * 4 + 1] < 240u) return -53;

	void *img = CGBitmapContextCreateImage(bm);
	UIImage *uimg = [UIImage imageWithCGImage:img];
	CGImageRelease(img); CGContextRelease(bm); CGColorSpaceRelease(cs);

	PickerDS538 *ds = [[PickerDS538 alloc] init];
	ds->lastRow = -1;
	UIPickerView *pv = [[UIPickerView alloc] init];
	[pv setDataSource:ds]; [pv setDelegate:ds]; [pv reloadAllComponents];
	[pv selectRow:3 inComponent:1 animated:NO];
	if ([pv numberOfComponents] != 2 || [pv selectedRowInComponent:1] != 3 || ds->lastRow != 3) return -54;

	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:(CGRect){ { 0, 0 }, { 240, 16 } }];
	[iv setImage:uimg];
	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[iv drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -55;

	con_puts("IOS18_P256_LAYER_UIKIT_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_p256_hkdf_posix()) != 0)  { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_objc_found()) != 0)       { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_layers_uikit_fb0()) != 0) { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
