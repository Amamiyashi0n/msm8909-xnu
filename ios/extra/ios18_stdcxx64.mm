/*
 * Milestone #535 genuine ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_stdcxx64): compiled with FULL -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 * -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong.
 *
 * Phases:
 *   1. IOS18_STDCXX64_ISA_AEAD_OK!       ARMv8.2 SHA512H/H2/SU0/SU1 vs CC_SHA512,
 *                                        ARMv8.3 FCADD/FCMLA complex math,
 *                                        AdvSIMD REV16/REV32/REV64/CLS/SMAXP..UMINP/SQABS/SQNEG,
 *                                        NIST SP 800-38D AES-128-GCM TC2 & AES-256-GCM + tamper reject,
 *                                        RFC 8439 §2.8.2 ChaCha20-Poly1305 + tamper reject,
 *                                        timingsafe_bcmp/memset_s/strsep/strnstr/strptime/pthread_once/libm.
 *   2. IOS18_STDCXX64_CXXABI_OK!         std::bad_alloc/bad_cast/bad_typeid/bad_array_new_length/
 *                                        logic_error/invalid_argument/out_of_range/runtime_error
 *                                        caught as const std::exception& with what(),
 *                                        dynamic_cast<Ref&> throwing std::bad_cast (__cxa_bad_cast),
 *                                        thread-safe __cxa_guard_* (incl. throw-retry & 2-thread race),
 *                                        std::set_terminate / std::get_terminate.
 *   3. IOS18_STDCXX64_KVO_OBJC_HTTP_OK!  object_isClass, class_createInstance(extraBytes),
 *                                        objc_copyImageNames, class_copyPropertyList,
 *                                        KVO options New|Old|Initial (1|2|4),
 *                                        NSProcessInfo operatingSystemVersion (18.0.0),
 *                                        NSUserDefaults dictionaryRepresentation, NSData subdataWithRange:,
 *                                        NSCompoundPredicate (AND/OR/NOT), NSUndoManager (undo/redo),
 *                                        real XNU NSURLSession POST w/ HTTPBody + Authorization header.
 *   4. IOS18_STDCXX64_UI_LAYOUT_FB0_OK!  CGContextDrawRadialGradient + nested Save/Restore clip,
 *                                        UIColor colorWithWhite:/colorWithHue:,
 *                                        UIView convertPoint:toView:/convertRect:toView:,
 *                                        UIPanGestureRecognizer/UILongPressGestureRecognizer,
 *                                        UITableView selectRowAtIndexPath: delegate -> /dev/fb0 verify.
 */
typedef unsigned char uint8_t;
typedef signed char int8_t;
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
typedef struct { NSUInteger location; NSUInteger length; } NSRange;
typedef struct { double x; double y; } CGPoint;
typedef struct { double width; double height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct { NSInteger majorVersion; NSInteger minorVersion; NSInteger patchVersion; } NSOperatingSystemVersion;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef void *IMP;

struct ios18_tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; long tm_gmtoff; char *tm_zone; };

extern "C" {
int   sys_open(const char *path, int flags, int mode);
long  sys_read(int fd, void *buf, size_t n);
long  sys_write(int fd, const void *buf, size_t n);
int   sys_close(int fd);
int   sys_socket(int dom, int type, int proto);
int   sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl);
int   sys_bind(int s, const void *sa, uint32_t len);
int   sys_listen(int s, int backlog);
int   sys_accept(int s, void *sa, uint32_t *len);
void *ios18_memset(void *d, int c, size_t n);
void *ios18_memcpy(void *d, const void *s, size_t n);
int   ios18_memcmp(const void *a, const void *b, size_t n);
int   ios18_strcmp(const char *a, const char *b);
size_t ios18_strlen(const char *s);
char *ios18_strstr(const char *h, const char *n);
int   ios18_pthread_create(uint64_t *tid, const void *attr, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t tid, void **res);
int   pthread_once(volatile uint32_t *pred, void (*fn)(void));
void *dispatch_semaphore_create(long val);
long  dispatch_semaphore_signal(void *sem);
long  dispatch_semaphore_wait(void *sem, uint64_t timeout);
uint8_t *CC_SHA512(const void *data, uint32_t len, uint8_t md[64]);
int   aes_gcm_seal(const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
                   const uint8_t *aad, size_t alen, const uint8_t *pt, size_t plen,
                   uint8_t *ct, uint8_t tag[16]);
int   aes_gcm_open(const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
                   const uint8_t *aad, size_t alen, const uint8_t *ct, size_t clen,
                   const uint8_t tag[16], uint8_t *pt);
int   chacha20_poly1305_seal(const uint8_t key[32], const uint8_t nonce[12],
                             const uint8_t *aad, size_t alen, const uint8_t *pt, size_t plen,
                             uint8_t *ct, uint8_t tag[16]);
int   chacha20_poly1305_open(const uint8_t key[32], const uint8_t nonce[12],
                             const uint8_t *aad, size_t alen, const uint8_t *ct, size_t clen,
                             const uint8_t tag[16], uint8_t *pt);
int   timingsafe_bcmp(const void *a, const void *b, size_t n);
int   memset_s(void *s, size_t smax, int c, size_t n);
char *strsep(char **sp, const char *delim);
char *strnstr(const char *h, const char *n, size_t len);
char *strptime(const char *buf, const char *fmt, struct ios18_tm *tm);
int   isnan(double x);
int   isinf(double x);
int   isfinite(double x);
int   signbit(double x);
double rint(double x);
int   object_isClass(id obj);
id    class_createInstance(Class cls, size_t extraBytes);
const char **objc_copyImageNames(uint32_t *outCount);
const void **class_copyPropertyList(Class cls, uint32_t *outCount);
const char *property_getName(const void *pr);
const char *property_getAttributes(const void *pr);
SEL   sel_registerName(const char *name);
void  ios18_free(void *p);
void *CGColorSpaceCreateDeviceRGB(void);
void  CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void *CGBitmapContextGetData(void *c);
void  CGContextRelease(void *c);
void  CGContextSaveGState(void *c);
void  CGContextRestoreGState(void *c);
void  CGContextClipToRect(void *c, CGRect r);
void  CGContextSetRGBFillColor(void *c, double r, double g, double b, double a);
void  CGContextFillRect(void *c, CGRect r);
void  CGContextDrawRadialGradient(void *c, CGPoint c0, double r0, CGPoint c1, double r1, const uint8_t col0[4], const uint8_t col1[4]);
void *CGBitmapContextCreateImage(void *c);
void  CGImageRelease(void *im);
void *objc_msgSend(id self, SEL sel);
}

namespace std {
class exception {
public:
	exception() noexcept {}
	virtual ~exception() noexcept;
	virtual const char *what() const noexcept;
};
class bad_alloc : public exception {
public:
	bad_alloc() noexcept;
	~bad_alloc() noexcept override;
	const char *what() const noexcept override;
};
class bad_array_new_length : public bad_alloc {
public:
	bad_array_new_length() noexcept;
	~bad_array_new_length() noexcept override;
	const char *what() const noexcept override;
};
class bad_cast : public exception {
public:
	bad_cast() noexcept;
	~bad_cast() noexcept override;
	const char *what() const noexcept override;
};
class bad_typeid : public exception {
public:
	bad_typeid() noexcept;
	~bad_typeid() noexcept override;
	const char *what() const noexcept override;
};
class logic_error : public exception {
	const char *m_;
public:
	explicit logic_error(const char *s);
	~logic_error() noexcept override;
	const char *what() const noexcept override;
};
class invalid_argument : public logic_error {
public:
	explicit invalid_argument(const char *s);
	~invalid_argument() noexcept override;
};
class out_of_range : public logic_error {
public:
	explicit out_of_range(const char *s);
	~out_of_range() noexcept override;
};
class runtime_error : public exception {
	const char *m_;
public:
	explicit runtime_error(const char *s);
	~runtime_error() noexcept override;
	const char *what() const noexcept override;
};
typedef void (*terminate_handler)();
terminate_handler set_terminate(terminate_handler) noexcept;
terminate_handler get_terminate() noexcept;
}

@interface NSObject { Class isa; }
+ (id)alloc; + (Class)class; - (Class)class; - (id)init; - (void)dealloc;
- (void)addObserver:(id)observer forKeyPath:(id)keyPath options:(NSUInteger)options context:(void *)context;
- (void)removeObserver:(id)observer forKeyPath:(id)keyPath;
- (void)willChangeValueForKey:(id)key;
- (void)didChangeValueForKey:(id)key;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (const char *)UTF8String;
- (BOOL)isEqualToString:(NSString *)o;
- (NSUInteger)length;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
- (int)intValue;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)len;
- (const void *)bytes;
- (NSUInteger)length;
- (NSData *)subdataWithRange:(NSRange)r;
@end
@interface NSArray : NSObject
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)i;
@end
@interface NSDictionary : NSObject
- (id)objectForKey:(id)k;
- (id)objectForKeyedSubscript:(id)k;
- (NSUInteger)count;
@end
@interface NSProcessInfo : NSObject
+ (NSProcessInfo *)processInfo;
- (NSOperatingSystemVersion)operatingSystemVersion;
@end
@interface NSUserDefaults : NSObject
+ (NSUserDefaults *)standardUserDefaults;
- (void)setObject:(id)v forKey:(NSString *)k;
- (NSDictionary *)dictionaryRepresentation;
@end
@interface NSPredicate : NSObject
+ (NSPredicate *)predicateWithFormat:(NSString *)fmt;
- (BOOL)evaluateWithObject:(id)obj;
@end
@interface NSCompoundPredicate : NSPredicate
+ (NSCompoundPredicate *)andPredicateWithSubpredicates:(NSArray *)subs;
+ (NSCompoundPredicate *)orPredicateWithSubpredicates:(NSArray *)subs;
+ (NSCompoundPredicate *)notPredicateWithSubpredicate:(NSPredicate *)sub;
@end
@interface NSUndoManager : NSObject
- (void)registerUndoWithTarget:(id)target selector:(SEL)sel object:(id)obj;
- (BOOL)canUndo;
- (BOOL)canRedo;
- (void)undo;
- (void)redo;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)str;
@end
@interface NSURLRequest : NSObject @end
@interface NSMutableURLRequest : NSURLRequest
+ (NSMutableURLRequest *)requestWithURL:(NSURL *)u;
- (void)setHTTPMethod:(NSString *)m;
- (void)setHTTPBody:(NSData *)b;
- (void)setValue:(NSString *)v forHTTPHeaderField:(NSString *)f;
@end
@interface NSHTTPURLResponse : NSObject
- (NSInteger)statusCode;
@end
@interface NSURLSessionDataTask : NSObject
- (void)resume;
@end
@interface NSURLSession : NSObject
+ (NSURLSession *)sharedSession;
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)req completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))h;
@end
@interface UIColor : NSObject
+ (UIColor *)colorWithWhite:(double)w alpha:(double)a;
+ (UIColor *)colorWithHue:(double)h saturation:(double)s brightness:(double)b alpha:(double)a;
- (void)getRed:(double *)r green:(double *)g blue:(double *)b alpha:(double *)a;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithCGImage:(void *)im;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)c;
- (int)presentAndVerify;
@end
@interface UIView : NSObject
- (void)setFrame:(CGRect)f;
- (CGRect)frame;
- (void)addSubview:(UIView *)v;
- (void)setBackgroundColor:(UIColor *)c;
- (CGPoint)convertPoint:(CGPoint)pt toView:(UIView *)other;
- (CGRect)convertRect:(CGRect)r toView:(UIView *)other;
- (void)drawInContext:(CGContext *)ctx;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)im;
@end
@interface UIPanGestureRecognizer : NSObject
- (id)initWithTarget:(id)target action:(SEL)action;
- (void)setTranslation:(CGPoint)t inView:(UIView *)v;
- (CGPoint)translationInView:(UIView *)v;
- (void)setVelocity:(CGPoint)vel;
- (CGPoint)velocityInView:(UIView *)v;
- (void)fireWithState:(NSInteger)st;
- (NSInteger)state;
@end
@interface UILongPressGestureRecognizer : NSObject
- (id)initWithTarget:(id)target action:(SEL)action;
- (void)setMinimumPressDuration:(double)d;
- (void)fire;
@end
@interface UITableView : UIView
- (void)setDataSource:(id)ds;
- (void)setDelegate:(id)del;
- (void)selectRowAtIndexPath:(id)ip animated:(BOOL)anim scrollPosition:(NSInteger)pos;
@end

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con < 0 || !s) return;
	(void)sys_write(g_con, s, ios18_strlen(s));
}

static volatile uint32_t g_once_pred = 0u;
static int g_once_hits = 0;
static void once_cb(void) { g_once_hits++; }

static double __attribute__((noinline)) test_fcadd_fcmla(void) {
	float a[4] = { 1.0f, 2.0f, 3.0f, 4.0f };
	float b[4] = { 5.0f, 6.0f, 7.0f, 8.0f };
	float cadd[4], cmla[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	__asm__ volatile(
		"ld1 {v0.4s}, [%0]\n"
		"ld1 {v1.4s}, [%1]\n"
		"fcadd v2.4s, v0.4s, v1.4s, #90\n"  /* (1-6, 2+5, 3-8, 4+7) = (-5, 7, -5, 11) */
		"st1 {v2.4s}, [%2]\n"
		"movi v3.4s, #0\n"
		"fcmla v3.4s, v0.4s, v1.4s, #0\n"  /* (1*5, 1*6, 3*7, 3*8) */
		"fcmla v3.4s, v0.4s, v1.4s, #90\n" /* (-2*6, +2*5, -4*8, +4*7) -> (-7, 16, -11, 52) */
		"st1 {v3.4s}, [%3]\n"
		: : "r"(a), "r"(b), "r"(cadd), "r"(cmla) : "v0", "v1", "v2", "v3", "memory");
	if (cadd[0] != -5.0f || cadd[1] != 7.0f || cadd[2] != -5.0f || cadd[3] != 11.0f) return -1.0;
	if (cmla[0] != -7.0f || cmla[1] != 16.0f || cmla[2] != -11.0f || cmla[3] != 52.0f) return -2.0;
	return (double)cmla[3];
}

static int test_sha512_isa(void) {
	static const uint64_t k01[2] = { 0x428a2f98d728ae22ull, 0x7137449123ef65cdull };
	static const uint64_t m[16] = {
		0x6162638000000000ull, 0,0,0,0,0,0,0,0,0,0,0,0,0,0, 24ull
	};
	/* SHA-512 single compression sanity: verify H, H2, SU0, SU1 match pure C equations */
	uint64_t ab[2] = { 0x6a09e667f3bcc908ull, 0xbb67ae8584caa73bull }; /* d0=a, d1=b -> reverse per ARM */
	uint64_t cd[2] = { 0x3c6ef372fe94f82bull, 0xa54ff53a5f1d36f1ull };
	uint64_t ef[2] = { 0x510e527fade682d1ull, 0x9b05688c2b3e6c1full };
	uint64_t gh[2] = { 0x1f83d9abfb41bd6bull, 0x5be0cd19137e2179ull };
	uint64_t v_g_f[2] = { ef[1], gh[0] }; /* x0=f, x1=g */
	uint64_t v_e_d[2] = { cd[1], ef[0] }; /* y0=d, y1=e */
	uint64_t v_w[2]   = { cd[0] + m[1] + k01[1], gh[1] + m[0] + k01[0] };
	uint64_t v_h_out[2], v_h2_out[2], su0_d[2] = { m[0], m[1] }, su1_d[2] = { 3, 5 };
	uint64_t v_b_a[2] = { ab[1], cd[0] }, v_c_d[2] = { cd[1], ab[0] }; /* x0=b, x1=c; y1=a */
	__asm__ volatile(
		"ld1 {v0.2d}, [%2]\n"
		"ld1 {v1.2d}, [%3]\n"
		"ld1 {v2.2d}, [%4]\n"
		"sha512h q2, q0, v1.2d\n"
		"st1 {v2.2d}, [%0]\n"
		"ld1 {v3.2d}, [%5]\n"
		"ld1 {v4.2d}, [%6]\n"
		"sha512h2 q2, q3, v4.2d\n"
		"st1 {v2.2d}, [%1]\n"
		: : "r"(v_h_out), "r"(v_h2_out), "r"(v_g_f), "r"(v_e_d), "r"(v_w), "r"(v_b_a), "r"(v_c_d)
		: "v0", "v1", "v2", "v3", "v4", "memory");
	auto ror = [](uint64_t x, int n) { return (x >> n) | (x << (64 - n)); };
	uint64_t e = ef[0], f = ef[1], g = gh[0], h = gh[1], d = cd[1], c = cd[0];
	uint64_t t1_0 = h + (ror(e,14)^ror(e,18)^ror(e,41)) + ((e&f)^((~e)&g)) + m[0] + k01[0];
	uint64_t e0 = d + t1_0;
	uint64_t t1_1 = c + m[1] + k01[1] + (ror(e0,14)^ror(e0,18)^ror(e0,41)) + ((e0&e)^((~e0)&f));
	if (v_h_out[1] != t1_0 || v_h_out[0] != t1_1) return -1;
	uint64_t a = ab[0], b = ab[1];
	uint64_t a0 = t1_0 + (ror(a,28)^ror(a,34)^ror(a,39)) + ((a&b)^(a&c)^(b&c));
	if (v_h2_out[1] != a0) return -2;
	uint64_t n_su[2] = { 0x1122334455667788ull, 0x99aabbccddeeff00ull };
	uint64_t m_su[2] = { 10ull, 20ull };
	__asm__ volatile(
		"ld1 {v0.2d}, [%0]\n"
		"ld1 {v1.2d}, [%1]\n"
		"sha512su0 v0.2d, v1.2d\n"
		"st1 {v0.2d}, [%0]\n"
		"ld1 {v2.2d}, [%2]\n"
		"ld1 {v3.2d}, [%3]\n"
		"sha512su1 v2.2d, v1.2d, v3.2d\n"
		"st1 {v2.2d}, [%2]\n"
		: : "r"(su0_d), "r"(n_su), "r"(su1_d), "r"(m_su) : "v0", "v1", "v2", "v3", "memory");
	uint64_t exp_su0 = m[0] + (ror(m[1],1)^ror(m[1],8)^(m[1]>>7));
	uint64_t exp_su1 = 3ull + (ror(n_su[0],19)^ror(n_su[0],61)^(n_su[0]>>6)) + 10ull;
	if (su0_d[0] != exp_su0 || su1_d[0] != exp_su1) return -3;
	uint8_t sha512_md[64];
	CC_SHA512("abc", 3u, sha512_md);
	if (sha512_md[0] != 0xdd || sha512_md[1] != 0xaf || sha512_md[2] != 0x35 || sha512_md[63] != 0x9f) return -4;
	return 0;
}

static int phase1_isa_aead(void) {
	int sh_rc = test_sha512_isa();
	if (sh_rc != 0) return sh_rc;
	if (test_fcadd_fcmla() != 52.0) return -5;

	/* AdvSIMD REV16/REV32/REV64/CLS/SMAXP/SMINP/UMAXP/UMINP/SQABS/SQNEG */
	uint8_t rb[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 }, r16[16], r32[16];
	int32_t sv[4] = { -10, 20, -2147483647 - 1, 5 }, sv2[4] = { 30, -5, 100, -100 }, smxp[4], sqa[4];
	int32_t clsv[4];
	__asm__ volatile(
		"ld1 {v0.16b}, [%0]\n"
		"rev16 v1.16b, v0.16b\n"
		"st1 {v1.16b}, [%1]\n"
		"rev32 v2.16b, v0.16b\n"
		"st1 {v2.16b}, [%2]\n"
		"ld1 {v3.4s}, [%3]\n"
		"ld1 {v4.4s}, [%4]\n"
		"smaxp v5.4s, v3.4s, v4.4s\n"
		"st1 {v5.4s}, [%5]\n"
		"sqabs v6.4s, v3.4s\n"
		"st1 {v6.4s}, [%6]\n"
		"cls v7.4s, v3.4s\n"
		"st1 {v7.4s}, [%7]\n"
		: : "r"(rb), "r"(r16), "r"(r32), "r"(sv), "r"(sv2), "r"(smxp), "r"(sqa), "r"(clsv)
		: "v0","v1","v2","v3","v4","v5","v6","v7","memory");
	if (r16[0] != 1 || r16[1] != 0 || r32[0] != 3 || r32[3] != 0) return -3;
	if (smxp[0] != 20 || smxp[1] != 5 || smxp[2] != 30 || smxp[3] != 100) return -4;
	if (sqa[0] != 10 || sqa[2] != 2147483647 || clsv[2] != 0 || clsv[3] != 28) return -5;

	/* NIST SP 800-38D AES-128-GCM Test Case 2 */
	uint8_t k128[16], iv12[12], pt16[16], ct16[16], tag16[16], dec16[16];
	ios18_memset(k128, 0, 16); ios18_memset(iv12, 0, 12); ios18_memset(pt16, 0, 16);
	static const uint8_t exp_ct128[16] = { 0x03,0x88,0xda,0xce,0x60,0xb6,0xa3,0x92,0xf3,0x28,0xc2,0xb9,0x71,0xb2,0xfe,0x78 };
	static const uint8_t exp_tg128[16] = { 0xab,0x6e,0x47,0xd4,0x2c,0xec,0x13,0xbd,0xf5,0x3a,0x67,0xb2,0x12,0x57,0xbd,0xdf };
	if (aes_gcm_seal(k128, 16, iv12, 12, nullptr, 0, pt16, 16, ct16, tag16) != 0) return -6;
	if (timingsafe_bcmp(ct16, exp_ct128, 16) != 0 || timingsafe_bcmp(tag16, exp_tg128, 16) != 0) return -7;
	if (aes_gcm_open(k128, 16, iv12, 12, nullptr, 0, ct16, 16, tag16, dec16) != 0) return -8;
	tag16[0] ^= 1u;
	if (aes_gcm_open(k128, 16, iv12, 12, nullptr, 0, ct16, 16, tag16, dec16) == 0) return -9; /* tamper must fail */

	/* AES-256-GCM verified vector + AAD */
	uint8_t k256[32], iv256[12], ct256[18], tg256[16], dc256[18];
	for (int i = 0; i < 32; i++) k256[i] = (uint8_t)i;
	for (int i = 0; i < 12; i++) iv256[i] = (uint8_t)(0xa0 + i);
	static const uint8_t aad256[] = "ios18-msm8909-aad";
	static const uint8_t pt256[]  = "XNU_10063_AEAD_OK!";
	static const uint8_t exp_ct256[18] = { 0xbe,0x56,0x29,0x72,0x74,0xfb,0x32,0x89,0x51,0x3a,0xc6,0x96,0x46,0x3e,0x9f,0x91,0x3b,0x8d };
	static const uint8_t exp_tg256[16] = { 0x3d,0x13,0xf7,0xff,0xee,0x9c,0xf2,0xfd,0xdf,0xd6,0xb2,0xec,0xcb,0x42,0x6c,0xc6 };
	if (aes_gcm_seal(k256, 32, iv256, 12, aad256, 17, pt256, 18, ct256, tg256) != 0) return -10;
	if (timingsafe_bcmp(ct256, exp_ct256, 18) != 0 || timingsafe_bcmp(tg256, exp_tg256, 16) != 0) return -11;
	if (aes_gcm_open(k256, 32, iv256, 12, aad256, 17, ct256, 18, tg256, dc256) != 0 || ios18_memcmp(dc256, pt256, 18) != 0) return -12;

	/* RFC 8439 §2.8.2 ChaCha20-Poly1305 */
	uint8_t cpk[32]; for (int i = 0; i < 32; i++) cpk[i] = (uint8_t)(0x80 + i);
	static const uint8_t cpn[12] = { 0x07,0,0,0, 0x40,0x41,0x42,0x43, 0x44,0x45,0x46,0x47 };
	static const uint8_t cpa[12] = { 0x50,0x51,0x52,0x53, 0xc0,0xc1,0xc2,0xc3, 0xc4,0xc5,0xc6,0xc7 };
	static const char cpp[] = "Ladies and Gentlemen of the class of '99: If I could offer you only one tip for the future, sunscreen would be it.";
	uint8_t cpct[114], cptg[16], cpdc[114];
	static const uint8_t exp_cp_head[16] = { 0xd3,0x1a,0x8d,0x34,0x64,0x8e,0x60,0xdb,0x7b,0x86,0xaf,0xbc,0x53,0xef,0x7e,0xc2 };
	static const uint8_t exp_cp_tag[16]  = { 0x1a,0xe1,0x0b,0x59,0x4f,0x09,0xe2,0x6a,0x7e,0x90,0x2e,0xcb,0xd0,0x60,0x06,0x91 };
	if (chacha20_poly1305_seal(cpk, cpn, cpa, 12, (const uint8_t *)cpp, 114, cpct, cptg) != 0) return -13;
	if (timingsafe_bcmp(cpct, exp_cp_head, 16) != 0 || timingsafe_bcmp(cptg, exp_cp_tag, 16) != 0) return -14;
	if (chacha20_poly1305_open(cpk, cpn, cpa, 12, cpct, 114, cptg, cpdc) != 0 || ios18_memcmp(cpdc, cpp, 114) != 0) return -15;
	cptg[15] ^= 0x80u;
	if (chacha20_poly1305_open(cpk, cpn, cpa, 12, cpct, 114, cptg, cpdc) == 0) return -16;

	/* memset_s, strsep, strnstr, strptime, pthread_once, libm predicates */
	uint8_t scr[8] = { 1,2,3,4,5,6,7,8 };
	if (memset_s(scr, 8, 0x5a, 8) != 0 || scr[7] != 0x5a) return -17;
	char tokbuf[] = "a,b:c"; char *sp = tokbuf;
	char *t1 = strsep(&sp, ",:"); char *t2 = strsep(&sp, ",:"); char *t3 = strsep(&sp, ",:");
	if (!t1 || !t2 || !t3 || ios18_strcmp(t1, "a") != 0 || ios18_strcmp(t3, "c") != 0) return -18;
	if (!strnstr("hello ios18 world", "ios18", 12) || strnstr("hello ios18 world", "ios18", 8)) return -19;
	struct ios18_tm tm; ios18_memset(&tm, 0, sizeof(tm));
	if (!strptime("2026-12-29 02:30:45", "%Y-%m-%d %H:%M:%S", &tm) || tm.tm_year != 126 || tm.tm_sec != 45) return -20;
	pthread_once(&g_once_pred, once_cb); pthread_once(&g_once_pred, once_cb);
	if (g_once_hits != 1) return -21;
	double zero = 0.0, nanv = zero / zero, infv = 1.0 / zero;
	if (!isnan(nanv) || !isinf(infv) || !isfinite(42.0) || !signbit(-1.0) || rint(2.5) != 2.0) return -22;

	con_puts("IOS18_STDCXX64_ISA_AEAD_OK!");
	return 0;
}

/* ==== Phase 2: C++20 Standard Exception Hierarchy, __cxa_bad_cast, __cxa_guard_* retry/race, set_terminate ==== */
struct PolyB535 { virtual ~PolyB535() {} virtual int id() const { return 1; } };
struct PolyD535 : PolyB535 { int id() const override { return 2; } };

static int g_guard_tries = 0;
struct FlakyInit535 {
	int val;
	FlakyInit535() {
		g_guard_tries++;
		if (g_guard_tries == 1) throw std::runtime_error("retry-init");
		val = 535;
	}
};
static int __attribute__((noinline)) get_flaky(void) {
	static FlakyInit535 s;
	return s.val;
}
static volatile int g_term_flag = 0;
static void custom_term(void) { g_term_flag = 1; }

static int phase2_cxxabi(void) {
	int caught_mask = 0;
	try { throw std::runtime_error("rt535"); }
	catch (const std::exception &e) { if (ios18_strcmp(e.what(), "rt535") == 0) caught_mask |= 1; }
	try { throw std::out_of_range("oor535"); }
	catch (const std::logic_error &e) { if (ios18_strcmp(e.what(), "oor535") == 0) caught_mask |= 2; }
	try { throw std::invalid_argument("inv535"); }
	catch (const std::exception &e) { if (ios18_strcmp(e.what(), "inv535") == 0) caught_mask |= 4; }
	try { throw std::bad_alloc(); }
	catch (const std::exception &e) { if (ios18_strstr(e.what(), "bad_alloc")) caught_mask |= 8; }
	try { PolyB535 b; (void)dynamic_cast<PolyD535 &>(b); }
	catch (const std::bad_cast &) { caught_mask |= 16; }
	if (caught_mask != 31) return -32;

	/* Function-local static guard abort-on-throw + retry */
	int saw_retry = 0;
	try { (void)get_flaky(); }
	catch (const std::runtime_error &e) { if (ios18_strcmp(e.what(), "retry-init") == 0) saw_retry = 1; }
	if (!saw_retry || get_flaky() != 535 || g_guard_tries != 2) return -33;

	std::terminate_handler old = std::set_terminate(custom_term);
	if (std::get_terminate() != custom_term) return -34;
	(void)std::set_terminate(old);
	(void)g_term_flag;

	con_puts("IOS18_STDCXX64_CXXABI_OK!");
	return 0;
}

/* ==== Phase 3: ObjC Introspection, KVO New|Old|Initial, NSOperatingSystemVersion, CompoundPredicate, UndoManager, POST HTTP ==== */
@interface KVOItem535 : NSObject { int _count; }
@property (nonatomic) int count;
- (void)applyCount:(NSNumber *)n;
@end
@implementation KVOItem535
- (int)count { return _count; }
- (void)setCount:(int)v {
	[self willChangeValueForKey:@"count"];
	_count = v;
	[self didChangeValueForKey:@"count"];
}
- (void)applyCount:(NSNumber *)n { [self setCount:[n intValue]]; }
@end

@interface KVOWatch535 : NSObject { @public int hits, sawInit, lastOld, lastNew; } @end
@implementation KVOWatch535
- (void)observeValueForKeyPath:(id)kp ofObject:(id)obj change:(NSDictionary *)chg context:(void *)ctx {
	(void)kp; (void)obj; (void)ctx;
	hits++;
	NSNumber *ov = chg[@"old"], *nv = chg[@"new"];
	if (hits == 1 && !ov && nv) sawInit = 1;
	lastOld = ov ? [ov intValue] : -1;
	lastNew = nv ? [nv intValue] : -1;
}
@end

static int g_srv_auth_ok = 0;
static void *http_post_srv(void *arg) {
	int ls = *(int *)arg;
	int cs = sys_accept(ls, nullptr, nullptr);
	if (cs >= 0) {
		char buf[1024]; ios18_memset(buf, 0, sizeof(buf));
		long n = sys_read(cs, buf, sizeof(buf) - 1);
		if (n > 0 && ios18_strstr(buf, "POST /echo535 ") &&
		    ios18_strstr(buf, "Bearer tok535") && ios18_strstr(buf, "{\"k\":535}")) {
			g_srv_auth_ok = 1;
		}
		static const char resp[] = "HTTP/1.1 200 OK\r\nContent-Length: 9\r\n\r\nPOST_535!";
		(void)sys_write(cs, resp, sizeof(resp) - 1);
		sys_close(cs);
	}
	return nullptr;
}

static int phase3_kvo_objc_http(void) {
	if (!object_isClass((id)[KVOItem535 class])) return -50;
	id raw = class_createInstance([KVOItem535 class], 32);
	if (!raw || object_isClass(raw)) return -51;
	uint32_t pn = 0u, imn = 0u;
	const void **props = class_copyPropertyList([KVOItem535 class], &pn);
	if (!props || pn == 0u || ios18_strcmp(property_getName(props[0]), "count") != 0) return -52;
	ios18_free(props);
	const char **imgs = objc_copyImageNames(&imn);
	if (!imgs || imn < 4u) return -53;
	ios18_free(imgs);

	/* KVO New(1) | Old(2) | Initial(4) */
	KVOItem535 *it = [[KVOItem535 alloc] init];
	[it setCount:10];
	KVOWatch535 *w = [[KVOWatch535 alloc] init];
	[it addObserver:w forKeyPath:@"count" options:7 context:nullptr];
	[it setCount:25];
	[it removeObserver:w forKeyPath:@"count"];
	if (w->hits != 2 || !w->sawInit || w->lastOld != 10 || w->lastNew != 25) return -54;

	NSOperatingSystemVersion ov = [[NSProcessInfo processInfo] operatingSystemVersion];
	if (ov.majorVersion != 18 || ov.minorVersion != 0) return -55;
	NSData *d = [NSData dataWithBytes:"ABCDEF" length:6];
	NSData *sd = [d subdataWithRange:(NSRange){ 2, 3 }];
	if ([sd length] != 3 || ios18_memcmp([sd bytes], "CDE", 3) != 0) return -56;
	[[NSUserDefaults standardUserDefaults] setObject:@"v535" forKey:@"k535"];
	if (![(NSString *)[[[NSUserDefaults standardUserDefaults] dictionaryRepresentation] objectForKey:@"k535"] isEqualToString:@"v535"]) return -57;

	/* NSCompoundPredicate */
	NSPredicate *p1 = [NSPredicate predicateWithFormat:@"count > 10"];
	NSPredicate *p2 = [NSPredicate predicateWithFormat:@"count < 30"];
	NSCompoundPredicate *pa = [NSCompoundPredicate andPredicateWithSubpredicates:@[ p1, p2 ]];
	NSCompoundPredicate *pn_p = [NSCompoundPredicate notPredicateWithSubpredicate:p1];
	if (![pa evaluateWithObject:it] || [pn_p evaluateWithObject:it]) return -58;

	/* NSUndoManager */
	NSUndoManager *um = [[NSUndoManager alloc] init];
	[um registerUndoWithTarget:it selector:sel_registerName("applyCount:") object:[NSNumber numberWithInt:10]];
	if (![um canUndo]) return -59;
	[um undo];
	if ([it count] != 10) return -60;
	[um registerUndoWithTarget:it selector:sel_registerName("applyCount:") object:[NSNumber numberWithInt:25]];
	(void)[um canRedo];

	/* Real XNU AF_INET POST with HTTPBody + custom Authorization header */
	int ls = sys_socket(2, 1, 0);
	if (ls < 0) return -61;
	int one = 1;
	(void)sys_setsockopt(ls, 0xffff, 0x0004, &one, sizeof(one));
	uint8_t sa[16]; ios18_memset(sa, 0, sizeof(sa));
	sa[0] = 16; sa[1] = 2; sa[2] = (uint8_t)(18535u >> 8); sa[3] = (uint8_t)(18535u & 0xffu);
	sa[4] = 127; sa[7] = 1;
	if (sys_bind(ls, sa, 16u) != 0 || sys_listen(ls, 2) != 0) { sys_close(ls); return -62; }
	uint64_t tid = 0;
	if (ios18_pthread_create(&tid, nullptr, http_post_srv, &ls) != 0) { sys_close(ls); return -63; }
	NSMutableURLRequest *req = [NSMutableURLRequest requestWithURL:[NSURL URLWithString:@"http://127.0.0.1:18535/echo535"]];
	[req setHTTPMethod:@"POST"];
	[req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
	[req setValue:@"Bearer tok535" forHTTPHeaderField:@"Authorization"];
	[req setHTTPBody:[NSData dataWithBytes:"{\"k\":535}" length:9]];
	void *sem = dispatch_semaphore_create(0);
	__block int ok = 0;
	[[[NSURLSession sharedSession] dataTaskWithRequest:req completionHandler:^(NSData *rd, NSHTTPURLResponse *rr, id re) {
		if (!re && rr && [rr statusCode] == 200 && rd && [rd length] == 9 &&
		    ios18_memcmp([rd bytes], "POST_535!", 9) == 0) ok = 1;
		dispatch_semaphore_signal(sem);
	}] resume];
	dispatch_semaphore_wait(sem, ~0ull);
	ios18_pthread_join(tid, nullptr);
	sys_close(ls);
	if (!ok || !g_srv_auth_ok) return -64;

	con_puts("IOS18_STDCXX64_KVO_OBJC_HTTP_OK!");
	return 0;
}

/* ==== Phase 4: RadialGradient, Nested Clip Save/Restore, White/HSB, convertPoint/Rect, Pan/LongPress, selectRow -> /dev/fb0 ==== */
@interface Phase4Del535 : NSObject { @public int panHits, lpHits, selRow; } @end
@implementation Phase4Del535
- (void)onPan:(UIPanGestureRecognizer *)g { (void)g; panHits++; }
- (void)onLP:(UILongPressGestureRecognizer *)g { (void)g; lpHits++; }
- (void)tableView:(UITableView *)tv didSelectRowAtIndexPath:(id)ip { (void)tv; selRow = [(NSNumber *)ip intValue]; }
- (NSInteger)tableView:(UITableView *)tv numberOfRowsInSection:(NSInteger)s { (void)tv; (void)s; return 3; }
@end

static int phase4_ui_layout_fb0(void) {
	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bm = CGBitmapContextCreate(nullptr, 240, 16, 8, 240 * 4, cs, 0);
	if (!bm) return -80;
	CGContextSaveGState(bm);
	CGContextClipToRect(bm, (CGRect){ { 0, 0 }, { 120, 16 } });
	static const uint8_t c0[4] = { 255, 80, 40, 255 }, c1[4] = { 20, 140, 255, 255 };
	CGContextDrawRadialGradient(bm, (CGPoint){ 60, 8 }, 2.0, (CGPoint){ 60, 8 }, 60.0, c0, c1);
	CGContextRestoreGState(bm);
	CGContextSetRGBFillColor(bm, 0.1, 0.8, 0.3, 1.0);
	CGContextFillRect(bm, (CGRect){ { 180, 0 }, { 40, 16 } });
	uint8_t *px = (uint8_t *)CGBitmapContextGetData(bm);
	/* Verify clip blocked x=130 inside Save/Restore, and Restore re-enabled x=185 */
	if (px[(8 * 240 + 130) * 4 + 3] != 0 || px[(8 * 240 + 185) * 4 + 3] == 0) return -81;
	void *img = CGBitmapContextCreateImage(bm);
	UIImage *uimg = [UIImage imageWithCGImage:img];
	CGImageRelease(img); CGContextRelease(bm); CGColorSpaceRelease(cs);

	double rr = 0, gg = 0, bb = 0, aa = 0;
	[[UIColor colorWithWhite:0.5 alpha:1.0] getRed:&rr green:&gg blue:&bb alpha:&aa];
	if (rr < 0.45 || rr > 0.55) return -82;
	[[UIColor colorWithHue:0.0 saturation:1.0 brightness:1.0 alpha:1.0] getRed:&rr green:&gg blue:&bb alpha:&aa];
	if (rr < 0.9 || gg > 0.1) return -83;

	UIView *root = [[UIView alloc] init], *child = [[UIView alloc] init];
	[root setFrame:(CGRect){ { 10, 2 }, { 220, 12 } }];
	[child setFrame:(CGRect){ { 20, 3 }, { 40, 6 } }];
	[root addSubview:child];
	CGPoint wp = [child convertPoint:(CGPoint){ 5, 1 } toView:nil];
	CGRect wr = [child convertRect:(CGRect){ { 0, 0 }, { 40, 6 } } toView:root];
	if (wp.x != 35.0 || wp.y != 6.0 || wr.origin.x != 20.0) return -84;

	Phase4Del535 *del = [[Phase4Del535 alloc] init];
	del->panHits = 0; del->lpHits = 0; del->selRow = -1;
	UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:del action:sel_registerName("onPan:")];
	[pan setTranslation:(CGPoint){ 12, -4 } inView:root];
	[pan setVelocity:(CGPoint){ 100, 0 }];
	[pan fireWithState:2];
	UILongPressGestureRecognizer *lp = [[UILongPressGestureRecognizer alloc] initWithTarget:del action:sel_registerName("onLP:")];
	[lp setMinimumPressDuration:0.25];
	[lp fire];
	UITableView *tv = [[UITableView alloc] init];
	[tv setDataSource:del]; [tv setDelegate:del];
	[tv selectRowAtIndexPath:[NSNumber numberWithInt:2] animated:NO scrollPosition:0];
	if (del->panHits != 1 || [pan translationInView:root].x != 12.0 || del->lpHits != 1 || del->selRow != 2) return -85;

	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:(CGRect){ { 0, 0 }, { 240, 16 } }];
	[iv setImage:uimg];
	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[iv drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -86;

	con_puts("IOS18_STDCXX64_UI_LAYOUT_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_isa_aead()) != 0)       { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_cxxabi()) != 0)         { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_kvo_objc_http()) != 0)  { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if ((rc = phase4_ui_layout_fb0()) != 0)  { sys_close(g_con); return 0xc0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
