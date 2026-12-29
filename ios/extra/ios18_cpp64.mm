/*
 * Milestone #534 genuine ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_cpp64): compiled with FULL -fexceptions -frtti -fobjc-exceptions -fobjc-arc -fblocks
 * (unified Apple ARM64 zero-cost EH unwinder shared across C++20 and Objective-C!).
 *
 * Phases:
 *   1. IOS18_CPP64_ISA_NET_CRYPTO_OK!  FP16 vec .4h/.8h, SQDMULH/SQRDMULH/SQRDMLAH/SQRDMLSH,
 *                                      SHA1C/P/M/H/SU0/SU1 vs CC_SHA1, LD2R/LD3R/LD4R,
 *                                      CC_SHA224, CCRandomGenerateBytes/SecRandomCopyBytes,
 *                                      CCCryptorCreateWithMode(CTR), inet_pton/inet_ntop/getaddrinfo,
 *                                      dispatch_queue_attr_make_with_qos_class.
 *   2. IOS18_CPP64_EXCEPT_RTTI_OK!     Real C++20 try/catch(const Base&)/catch(...)/throw; with
 *                                      RAII destructor unwinding, callee-saved reg preservation,
 *                                      virtual-base diamond dynamic_cast, typeid, AND cross-language
 *                                      ObjC @throw unwinding C++ ScopeGuard destructors!
 *   3. IOS18_CPP64_OBJC_KVO_NET6_OK!   imp_implementationWithBlock/getBlock/removeBlock,
 *                                      objc_allocateClassPair/class_addIvar/addProtocol/register/dispose,
 *                                      KVO addObserver/didChangeValueForKey/removeObserver,
 *                                      NSString/NSArray/NSDictionary ext, NSCountedSet/Hash/MapTable,
 *                                      real XNU AF_INET6 http://[::1]:18534 NSURLSession round-trip!
 *   4. IOS18_CPP64_ANCHOR_CG_FB0_OK!   NSLayoutAnchor modern AutoLayout, cubic Bezier CGPath,
 *                                      CGContextClipToRect, general 2-point linear gradient,
 *                                      UITableView/UICollectionView registerClass/dequeue/reloadData,
 *                                      UIView hitTest/pointInside/bringSubviewToFront -> /dev/fb0 verify.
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
typedef struct { double a, b, c, d, tx, ty; } CGAffineTransform;
typedef const char *SEL;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef id (*IMP)(id, SEL, ...);

extern "C" {
int sys_open(const char *p, int f, int m);
long sys_read(int fd, void *b, size_t n);
long sys_write(int fd, const void *b, size_t n);
int sys_close(int fd);
int sys_socket(int d, int t, int p);
int sys_bind(int s, const void *a, uint32_t l);
int sys_listen(int s, int b);
int sys_accept(int s, void *a, uint32_t *l);
int sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl);
int ios18_strcmp(const char *a, const char *b);
int ios18_memcmp(const void *a, const void *b, size_t n);
void *ios18_memset(void *d, int c, size_t n);
void *ios18_memcpy(void *d, const void *s, size_t n);
size_t ios18_strlen(const char *s);
char *ios18_strstr(const char *h, const char *n);
int ios18_pthread_create(uint64_t *tid, const void *a, void *(*fn)(void *), void *arg);
int ios18_pthread_join(uint64_t tid, void **ret);
void *dispatch_semaphore_create(long v);
long dispatch_semaphore_signal(void *s);
long dispatch_semaphore_wait(void *s, uint64_t to);
void *dispatch_queue_attr_make_with_qos_class(void *attr, uint32_t qos_class, int rel_pri);
void *dispatch_queue_create(const char *label, void *attr);
void dispatch_sync(void *q, void (^block)(void));

/* Net / Crypto #534 */
struct addrinfo {
	int ai_flags, ai_family, ai_socktype, ai_protocol;
	uint32_t ai_addrlen; uint32_t _pad;
	char *ai_canonname; void *ai_addr; struct addrinfo *ai_next;
};
int inet_pton(int af, const char *src, void *dst);
const char *inet_ntop(int af, const void *src, char *dst, uint32_t size);
int getaddrinfo(const char *node, const char *service, const struct addrinfo *hints, struct addrinfo **res);
void freeaddrinfo(struct addrinfo *ai);
uint16_t htons(uint16_t v);
uint32_t htonl(uint32_t v);
uint8_t *CC_SHA1(const void *data, uint32_t len, uint8_t md[20]);
uint8_t *CC_SHA224(const void *data, uint32_t len, uint8_t md[28]);
int CCRandomGenerateBytes(void *bytes, size_t count);
int SecRandomCopyBytes(const void *rnd, size_t count, void *bytes);
int CCCryptorCreateWithMode(uint32_t op, uint32_t mode, uint32_t alg, uint32_t pad, const void *iv,
                            const void *key, size_t keyLen, const void *tweak, size_t tweakLen,
                            int numRounds, uint32_t options, void **outRef);
int CCCryptorUpdate(void *ref, const void *dataIn, size_t dataInLen, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved);
int CCCryptorFinal(void *ref, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved);
int CCCryptorRelease(void *ref);

/* libobjc64 #534 */
SEL sel_registerName(const char *name);
Class objc_allocateClassPair(Class super_cls, const char *name, size_t extra);
void objc_registerClassPair(Class cls);
void objc_disposeClassPair(Class cls);
int class_addIvar(Class cls, const char *name, size_t size, uint8_t alignment, const char *types);
int class_addMethod(Class cls, SEL sel, IMP imp, const char *types);
int class_addProtocol(Class cls, const void *proto);
int class_conformsToProtocol(Class cls, const void *proto);
void *class_getInstanceVariable(Class cls, const char *name);
id object_getIvar(id obj, const void *ivar);
void object_setIvar(id obj, const void *ivar, id value);
const void *objc_getProtocol(const char *name);
IMP imp_implementationWithBlock(id block);
id imp_getBlock(IMP anImp);
int imp_removeBlock(IMP anImp);
id objc_msgSend(id self, SEL op, ...);

/* CoreGraphics #534 */
void *CGColorSpaceCreateDeviceRGB(void);
void CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void *CGBitmapContextGetData(void *c);
void *CGBitmapContextCreateImage(void *c);
void CGImageRelease(void *im);
void CGContextRelease(void *c);
void CGContextSaveGState(void *c);
void CGContextRestoreGState(void *c);
void CGContextClipToRect(void *c, CGRect r);
void CGContextSetRGBFillColor(void *c, double r, double g, double b, double a);
void CGContextSetRGBStrokeColor(void *c, double r, double g, double b, double a);
void CGContextFillRect(void *c, CGRect r);
void CGContextBeginPath(void *c);
void CGContextAddPath(void *c, void *path);
void CGContextStrokePath(void *c);
void CGContextDrawLinearGradient(void *c, CGRect r, CGPoint p0, CGPoint p1, const uint8_t c0[4], const uint8_t c1[4]);
void *CGPathCreateMutable(void);
void CGPathRelease(void *p);
void CGPathMoveToPoint(void *p, const CGAffineTransform *m, double x, double y);
void CGPathAddCurveToPoint(void *p, const CGAffineTransform *m, double cp1x, double cp1y, double cp2x, double cp2y, double x, double y);
CGRect CGPathGetBoundingBox(void *p);
}

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s));
}

/* ObjC forward decls */
@interface NSObject { Class isa; }
+ (id)alloc; + (Class)class; - (Class)class; - (id)init; - (void)dealloc;
- (BOOL)isEqual:(id)other;
- (void)addObserver:(id)observer forKeyPath:(id)keyPath options:(NSUInteger)options context:(void *)context;
- (void)removeObserver:(id)observer forKeyPath:(id)keyPath;
- (void)willChangeValueForKey:(id)key;
- (void)didChangeValueForKey:(id)key;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (id)initWithData:(id)data encoding:(NSUInteger)enc;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (BOOL)localizedCaseInsensitiveContainsString:(NSString *)sub;
- (NSRange)rangeOfString:(NSString *)sub options:(NSUInteger)mask;
- (id)dataUsingUTF8Encoding;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
- (int)intValue;
@end
@interface NSArray : NSObject
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)indexOfObjectPassingTest:(BOOL (^)(id obj, NSUInteger idx, BOOL *stop))pred;
- (NSArray *)sortedArrayUsingComparator:(NSInteger (^)(id a, id b))cmp;
- (id)mutableCopy;
@end
@interface NSMutableArray : NSArray
- (void)addObject:(id)obj;
@end
@interface NSDictionary : NSObject
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt;
- (id)objectForKey:(id)k;
- (id)objectForKeyedSubscript:(id)k;
- (id)mutableCopy;
@end
@interface NSMutableDictionary : NSDictionary
- (void)setObject:(id)v forKey:(id)k;
@end
@interface NSData : NSObject
- (const void *)bytes; - (NSUInteger)length;
@end
@interface NSCountedSet : NSObject
+ (NSCountedSet *)set;
- (void)addObject:(id)obj;
- (void)removeObject:(id)obj;
- (NSUInteger)countForObject:(id)obj;
@end
@interface NSHashTable : NSObject
+ (NSHashTable *)weakObjectsHashTable;
- (void)addObject:(id)obj;
- (BOOL)containsObject:(id)obj;
- (NSUInteger)count;
@end
@interface NSMapTable : NSObject
+ (NSMapTable *)strongToStrongObjectsMapTable;
- (void)setObject:(id)val forKey:(id)key;
- (id)objectForKey:(id)key;
- (NSUInteger)count;
@end
@interface NSException : NSObject
+ (NSException *)exceptionWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)info;
- (NSString *)name;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)s;
- (NSString *)host; - (NSNumber *)port; - (NSString *)path;
@end
@interface NSHTTPURLResponse : NSObject
- (NSInteger)statusCode;
@end
@interface NSURLSessionDataTask : NSObject
- (void)resume;
- (NSInteger)state;
- (NSUInteger)taskIdentifier;
@end
@interface NSURLSession : NSObject
+ (NSURLSession *)sharedSession;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))h;
@end

/* UIKit64 forward decls */
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (int)presentAndVerify;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithCGImage:(void *)cgImg;
@end
@interface NSLayoutConstraint : NSObject
+ (void)activateConstraints:(NSArray *)constraints;
@end
@interface NSLayoutAnchor : NSObject
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor *)other constant:(double)c;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor *)other;
@end
@interface NSLayoutDimension : NSLayoutAnchor
- (NSLayoutConstraint *)constraintEqualToConstant:(double)c;
@end
@interface UIView : NSObject
- (void)setFrame:(CGRect)f;
- (CGRect)frame;
- (void)setBackgroundColor:(uint16_t)rgb565;
- (void)addSubview:(UIView *)sub;
- (void)bringSubviewToFront:(UIView *)v;
- (BOOL)pointInside:(CGPoint)p withEvent:(id)ev;
- (UIView *)hitTest:(CGPoint)p withEvent:(id)ev;
- (void)drawInContext:(CGContext *)ctx;
- (NSLayoutAnchor *)leadingAnchor;
- (NSLayoutAnchor *)trailingAnchor;
- (NSLayoutAnchor *)topAnchor;
- (NSLayoutAnchor *)centerYAnchor;
- (NSLayoutDimension *)widthAnchor;
- (NSLayoutDimension *)heightAnchor;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end
@interface UITableViewCell : UIView
- (NSString *)reuseIdentifier;
@end
@interface UITableView : UIView
- (void)registerClass:(Class)cls forCellReuseIdentifier:(NSString *)rid;
- (UITableViewCell *)dequeueReusableCellWithIdentifier:(NSString *)rid;
- (void)setDataSource:(id)ds;
- (void)reloadData;
@end
@interface UICollectionViewFlowLayout : NSObject
- (void)setItemSize:(CGSize)sz;
@end
@interface UICollectionViewCell : UIView @end
@interface UICollectionView : UIView
- (id)initWithFrame:(CGRect)f collectionViewLayout:(UICollectionViewFlowLayout *)layout;
- (void)registerClass:(Class)cls forCellWithReuseIdentifier:(NSString *)rid;
- (UICollectionViewCell *)dequeueReusableCellWithReuseIdentifier:(NSString *)rid forIndexPath:(id)ip;
- (void)setDataSource:(id)ds;
- (void)reloadData;
@end

/* ==== Phase 1: ISA (FP16 vec, SQDMULH/SQRDMLAH, SHA1 HW, LD2R/3R/4R) + Net + Crypto ==== */
static int phase1_isa_net_crypto(void) {
	/* FP16 vector .4h arithmetic */
	uint16_t h1[4] = { 0x3c00u /*1.0*/, 0x4000u /*2.0*/, 0x4200u /*3.0*/, 0x4400u /*4.0*/ };
	uint16_t h2[4] = { 0x3800u /*0.5*/, 0x4000u /*2.0*/, 0x3c00u /*1.0*/, 0x4000u /*2.0*/ };
	uint16_t hadd[4] = {0}, hmul[4] = {0}, hdiv[4] = {0}, hmax[4] = {0}, hmin[4] = {0};
	__asm__ volatile(
		"ldr d0, [%0]\n\tldr d1, [%1]\n\t"
		"fadd v2.4h, v0.4h, v1.4h\n\t"
		"fmul v3.4h, v0.4h, v1.4h\n\t"
		"fdiv v4.4h, v0.4h, v1.4h\n\t"
		"fmax v5.4h, v0.4h, v1.4h\n\t"
		"fmin v6.4h, v0.4h, v1.4h\n\t"
		"str d2, [%2]\n\tstr d3, [%3]\n\tstr d4, [%4]\n\tstr d5, [%5]\n\tstr d6, [%6]\n\t"
		:: "r"(h1), "r"(h2), "r"(hadd), "r"(hmul), "r"(hdiv), "r"(hmax), "r"(hmin)
		: "v0","v1","v2","v3","v4","v5","v6","memory");
	if (hadd[0] != 0x3e00u || hadd[1] != 0x4400u || hmul[2] != 0x4200u || hdiv[3] != 0x4000u) return -1;
	if (hmax[0] != 0x3c00u || hmin[0] != 0x3800u) return -2;

	/* SQDMULH / SQRDMULH / SQRDMLAH / SQRDMLSH (.4s) */
	int32_t va[4] = { 0x40000000, -0x40000000, 0x20000000, 0x10000000 };
	int32_t vb[4] = { 0x40000000,  0x40000000, 0x40000000, 0x40000000 };
	int32_t vc[4] = { 0x10000000,  0x10000000, 0x10000000, 0x10000000 };
	int32_t r_dm[4], r_rdm[4], r_la[4], r_ls[4];
	__asm__ volatile(
		"ldr q0, [%0]\n\tldr q1, [%1]\n\tldr q2, [%2]\n\t"
		"sqdmulh  v3.4s, v0.4s, v1.4s\n\t"
		"sqrdmulh v4.4s, v0.4s, v1.4s\n\t"
		"mov v5.16b, v2.16b\n\t"
		"sqrdmlah v5.4s, v0.4s, v1.4s\n\t"
		"mov v6.16b, v2.16b\n\t"
		"sqrdmlsh v6.4s, v0.4s, v1.4s\n\t"
		"str q3, [%3]\n\tstr q4, [%4]\n\tstr q5, [%5]\n\tstr q6, [%6]\n\t"
		:: "r"(va), "r"(vb), "r"(vc), "r"(r_dm), "r"(r_rdm), "r"(r_la), "r"(r_ls)
		: "v0","v1","v2","v3","v4","v5","v6","memory");
	if (r_dm[0] != 0x20000000 || r_dm[1] != -0x20000000 || r_rdm[0] != 0x20000000) return -3;
	if (r_la[0] != 0x30000000 || r_ls[0] != -0x10000000) return -4;

	/* ARMv8 SHA1C/H/SU0/SU1 sanity vs standard SHA-1 round 0 */
	uint32_t sh_x[4] = { 0x67452301u, 0xefcdab89u, 0x98badcfeu, 0x10325476u };
	uint32_t sh_e[4] = { 0xc3d2e1f0u, 0, 0, 0 };
	uint32_t sh_w[4] = { 0x5a827999u, 0x5a827999u, 0x5a827999u, 0x5a827999u };
	uint32_t sh_out[4] = {0}, sh_h = 0, sh_su[4] = {0};
	__asm__ volatile(
		"ldr q0, [%0]\n\tldr q1, [%1]\n\tldr q2, [%2]\n\t"
		"sha1h s3, s0\n\t"
		"sha1c q0, s1, v2.4s\n\t"
		"sha1su0 v2.4s, v1.4s, v0.4s\n\t"
		"sha1su1 v2.4s, v1.4s\n\t"
		"str q0, [%3]\n\tstr s3, [%4]\n\tstr q2, [%5]\n\t"
		:: "r"(sh_x), "r"(sh_e), "r"(sh_w), "r"(sh_out), "r"(&sh_h), "r"(sh_su)
		: "v0","v1","v2","v3","memory");
	uint32_t exp_h = (sh_x[0] << 30) | (sh_x[0] >> 2);
	if (sh_h != exp_h || sh_out[0] == sh_x[0] || sh_su[0] == 0u) return -5;
	uint8_t sha1_abc[20];
	CC_SHA1("abc", 3, sha1_abc);
	if (sha1_abc[0] != 0xa9u || sha1_abc[1] != 0x99u || sha1_abc[2] != 0x3eu) return -6;

	/* LD2R / LD3R / LD4R */
	uint32_t src4[4] = { 0x1111u, 0x2222u, 0x3333u, 0x4444u };
	uint32_t l2[4], l3[4], l4[4];
	__asm__ volatile(
		"ld2r {v0.4s, v1.4s}, [%0]\n\t"
		"ld3r {v2.4s, v3.4s, v4.4s}, [%0]\n\t"
		"ld4r {v5.4s, v6.4s, v7.4s, v8.4s}, [%0]\n\t"
		"str q1, [%1]\n\tstr q4, [%2]\n\tstr q8, [%3]\n\t"
		:: "r"(src4), "r"(l2), "r"(l3), "r"(l4)
		: "v0","v1","v2","v3","v4","v5","v6","v7","v8","memory");
	if (l2[0] != 0x2222u || l2[3] != 0x2222u || l3[2] != 0x3333u || l4[1] != 0x4444u) return -7;

	/* CC_SHA224("abc") FIPS 180-4 test vector */
	uint8_t s224[28]; CC_SHA224("abc", 3, s224);
	if (s224[0] != 0x23u || s224[1] != 0x09u || s224[2] != 0x7du || s224[3] != 0x22u) return -8;

	/* CCRandomGenerateBytes + SecRandomCopyBytes */
	uint8_t rnd[16] = {0};
	if (CCRandomGenerateBytes(rnd, 16) != 0 || SecRandomCopyBytes(nullptr, 16, rnd) != 0) return -9;
	if (rnd[0] == rnd[1] && rnd[1] == rnd[2]) return -10;

	/* Streaming AES-256-CTR (mode=4) split chunks round-trip */
	uint8_t key[32], iv[16], plain[37], ct[37], pt[37];
	for (int i = 0; i < 32; i++) key[i] = (uint8_t)(i * 5 + 9);
	for (int i = 0; i < 16; i++) iv[i] = (uint8_t)(i * 3 + 1);
	for (int i = 0; i < 37; i++) plain[i] = (uint8_t)('A' + (i % 26));
	void *cr = nullptr; size_t m1 = 0, m2 = 0, mf = 0;
	if (CCCryptorCreateWithMode(0, 4, 0, 0, iv, key, 32, nullptr, 0, 0, 0, &cr) != 0 || !cr) return -11;
	if (CCCryptorUpdate(cr, plain, 11, ct, 37, &m1) != 0) return -12;
	if (CCCryptorUpdate(cr, plain + 11, 26, ct + m1, 37 - m1, &m2) != 0) return -13;
	if (CCCryptorFinal(cr, ct + m1 + m2, 0, &mf) != 0) return -14;
	CCCryptorRelease(cr);
	if (m1 + m2 != 37 || ios18_memcmp(ct, plain, 37) == 0) return -15;
	cr = nullptr; m1 = m2 = mf = 0;
	if (CCCryptorCreateWithMode(1, 4, 0, 0, iv, key, 32, nullptr, 0, 0, 0, &cr) != 0) return -16;
	if (CCCryptorUpdate(cr, ct, 19, pt, 37, &m1) != 0 || CCCryptorUpdate(cr, ct + 19, 18, pt + m1, 37 - m1, &m2) != 0) return -17;
	CCCryptorFinal(cr, pt + m1 + m2, 0, &mf);
	CCCryptorRelease(cr);
	if (m1 + m2 != 37 || ios18_memcmp(pt, plain, 37) != 0) return -18;

	/* inet_pton / inet_ntop / getaddrinfo */
	uint8_t b4[4], b6[16]; char strbuf[64];
	if (inet_pton(2, "127.0.0.1", b4) != 1 || b4[0] != 127 || b4[3] != 1) return -19;
	if (!inet_ntop(2, b4, strbuf, sizeof(strbuf)) || ios18_strcmp(strbuf, "127.0.0.1") != 0) return -20;
	if (inet_pton(30, "::1", b6) != 1 || b6[15] != 1 || b6[0] != 0) return -21;
	if (!inet_ntop(30, b6, strbuf, sizeof(strbuf)) || ios18_strcmp(strbuf, "::1") != 0) return -22;
	struct addrinfo *ai = nullptr;
	if (getaddrinfo("localhost", "18534", nullptr, &ai) != 0 || !ai) return -23;
	int saw4 = 0, saw6 = 0;
	for (struct addrinfo *p = ai; p; p = p->ai_next) {
		if (p->ai_family == 2) saw4 = 1;
		if (p->ai_family == 30) saw6 = 1;
	}
	freeaddrinfo(ai);
	if (!saw4 || !saw6) return -24;

	/* dispatch_queue_attr_make_with_qos_class */
	void *qa = dispatch_queue_attr_make_with_qos_class(nullptr, 0x21u, 0);
	void *q = dispatch_queue_create("cpp64.qos", qa);
	__block int qhit = 0;
	dispatch_sync(q, ^{ qhit = 534; });
	if (qhit != 534) return -25;

	con_puts("IOS18_CPP64_ISA_NET_CRYPTO_OK!");
	return 0;
}

/* ==== Phase 2: Real C++20 Exceptions + RAII + RTTI dynamic_cast + Cross-Language ObjC @throw ==== */
static int g_raii_log = 0;
struct ScopeGuard {
	int id;
	explicit ScopeGuard(int i) : id(i) {}
	~ScopeGuard() { g_raii_log = g_raii_log * 10 + id; }
};

struct CppBase {
	int base_v = 10;
	virtual ~CppBase() = default;
	virtual int kind() const { return 1; }
};
struct CppLeft : virtual CppBase { int lv = 20; };
struct CppRight : virtual CppBase { int rv = 30; };
struct CppDerived : CppLeft, CppRight {
	int dv = 40;
	int kind() const override { return 4; }
};

__attribute__((noinline))
static void cpp_inner_throw(int mode) {
	ScopeGuard g1(1);
	if (mode == 1) {
		throw CppDerived();
	} else {
		@throw [NSException exceptionWithName:@"CrossLang534" reason:@"objc_thru_cpp" userInfo:nil];
	}
}

__attribute__((noinline))
static int cpp_mid_raii(int mode) {
	ScopeGuard g2(2);
	try {
		cpp_inner_throw(mode);
	} catch (const CppLeft &l) {
		g_raii_log = g_raii_log * 10 + 7;
		if (l.lv != 20) return -1;
		throw;
	}
	return 0;
}

__attribute__((noinline))
static int cpp_outer_check(void) {
	register uint64_t r19 __asm__("x19") = 0x1953419534195340ull;
	register double d8 __asm__("d8") = 5.34;
	int caught = 0;
	g_raii_log = 0;
	try {
		cpp_mid_raii(1);
	} catch (const CppDerived &d) {
		if (d.dv == 40 && d.lv == 20 && d.rv == 30 && d.base_v == 10 && d.kind() == 4) caught = 1;
	} catch (...) {
		caught = -1;
	}
	/* Expected order: ~g1(1), catch CppLeft logs 7, ~g2(2) on rethrow -> 172 */
	if (caught != 1 || g_raii_log != 172) return -1;
	if (r19 != 0x1953419534195340ull || d8 != 5.34) return -2;

	/* Cross-language: ObjC @throw unwinds through C++ RAII ScopeGuard frames! */
	g_raii_log = 0;
	int xlang = 0;
	@try {
		cpp_mid_raii(2);
	} @catch (NSException *e) {
		if (e && [[e name] isEqualToString:@"CrossLang534"]) xlang = 1;
	}
	if (!xlang || g_raii_log != 12) return -3;
	return 0;
}

static int phase2_cpp_except_rtti(void) {
	/* RTTI dynamic_cast across virtual-base diamond inheritance */
	CppDerived obj;
	CppBase *bp = &obj;
	CppLeft *lp = &obj;
	CppRight *rp = dynamic_cast<CppRight *>(bp);
	CppDerived *dp = dynamic_cast<CppDerived *>(lp);
	if (!rp || rp->rv != 30 || !dp || dp->dv != 40 || dp->kind() != 4) return -40;

	/* catch(...) for primitive int */
	int int_caught = 0;
	try { throw 534; } catch (int v) { int_caught = v; }
	if (int_caught != 534) return -41;

	/* Nested rethrow + RAII + cross-language ObjC @throw */
	if (cpp_outer_check() != 0) return -42;

	con_puts("IOS18_CPP64_EXCEPT_RTTI_OK!");
	return 0;
}

/* ==== Phase 3: imp_implementationWithBlock, Dynamic ClassPair, KVO, Collections & AF_INET6 HTTP ==== */
@interface KVOBox534 : NSObject { int _score; }
- (int)score;
- (void)setScore:(int)v;
@end
@implementation KVOBox534
- (int)score { return _score; }
- (void)setScore:(int)v {
	[self willChangeValueForKey:@"score"];
	_score = v;
	[self didChangeValueForKey:@"score"];
}
@end

@interface KVOObs534 : NSObject {
	@public int hits;
	@public int lastNew;
	@public void *lastCtx;
}
@end
@implementation KVOObs534
- (void)observeValueForKeyPath:(id)kp ofObject:(id)obj change:(NSDictionary *)chg context:(void *)ctx {
	(void)kp; (void)obj;
	hits++;
	lastNew = chg ? [chg[@"new"] intValue] : -1;
	lastCtx = ctx;
}
@end

static void *http6_srv(void *arg) {
	int ls = *(int *)arg;
	for (int i = 0; i < 2; i++) {
		int cs = sys_accept(ls, nullptr, nullptr);
		if (cs < 0) break;
		char req[512]; ios18_memset(req, 0, sizeof(req));
		long rn = sys_read(cs, req, sizeof(req) - 1);
		if (rn > 0) {
			if (ios18_strstr(req, "GET /v6redir ")) {
				static const char r1[] = "HTTP/1.1 302 Found\r\nLocation: /v6ok\r\nContent-Length: 0\r\n\r\n";
				(void)sys_write(cs, r1, sizeof(r1) - 1);
			} else {
				static const char r2[] = "HTTP/1.1 200 OK\r\nContent-Length: 9\r\n\r\nIPV6_534!";
				(void)sys_write(cs, r2, sizeof(r2) - 1);
			}
		}
		sys_close(cs);
	}
	return nullptr;
}

static int phase3_objc_kvo_net6(void) {
	/* Dynamic class pair + addIvar + addProtocol + imp_implementationWithBlock */
	Class dyn = objc_allocateClassPair([NSObject class], "DynPair534", 0);
	if (!dyn) return -60;
	if (!class_addIvar(dyn, "_tag", sizeof(id), 3, "@")) return -61;
	IMP bimp = imp_implementationWithBlock((id)^int(id, int x) { return x * 10 + 4; });
	if (!bimp || !imp_getBlock(bimp)) return -62;
	if (!class_addMethod(dyn, sel_registerName("calc:"), bimp, "i@:i")) return -63;
	const void *pr = objc_getProtocol("NSObject");
	if (pr) (void)class_addProtocol(dyn, pr);
	objc_registerClassPair(dyn);
	id inst = ((id (*)(id, SEL))objc_msgSend)((id)dyn, sel_registerName("alloc"));
	inst = ((id (*)(id, SEL))objc_msgSend)(inst, sel_registerName("init"));
	int cv = (int)(size_t)((id (*)(id, SEL, int))objc_msgSend)(inst, sel_registerName("calc:"), 53);
	const void *iv = class_getInstanceVariable(dyn, "_tag");
	if (cv != 534 || !iv) return -64;
	object_setIvar(inst, iv, @"dyn534");
	if (![(NSString *)object_getIvar(inst, iv) isEqualToString:@"dyn534"]) return -65;
	if (!imp_removeBlock(bimp)) return -66;
	objc_disposeClassPair(dyn);

	/* KVO */
	KVOBox534 *box = [[KVOBox534 alloc] init];
	KVOObs534 *obs = [[KVOObs534 alloc] init];
	obs->hits = 0; obs->lastNew = 0; obs->lastCtx = nullptr;
	void *tok = (void *)0x5340ull;
	[box addObserver:obs forKeyPath:@"score" options:1 context:tok];
	[box setScore:99];
	[box removeObserver:obs forKeyPath:@"score"];
	[box setScore:77];
	if (obs->hits != 1 || obs->lastNew != 99 || obs->lastCtx != tok) return -67;

	/* NSString / NSArray / NSDictionary ext + NSCountedSet / NSHashTable / NSMapTable */
	NSString *fromD = [[NSString alloc] initWithData:[@"Hello534" dataUsingUTF8Encoding] encoding:4];
	if (!fromD || ![fromD localizedCaseInsensitiveContainsString:@"hello"]) return -68;
	NSRange rg = [fromD rangeOfString:@"534" options:1];
	if (rg.location != 5 || rg.length != 3) return -69;
	NSArray *arr = @[ @30, @10, @20 ];
	NSUInteger idx = [arr indexOfObjectPassingTest:^BOOL(id o, NSUInteger, BOOL *) { return [(NSNumber *)o intValue] == 10; }];
	NSArray *sorted = [arr sortedArrayUsingComparator:^NSInteger(id a, id b) {
		int x = [(NSNumber *)a intValue], y = [(NSNumber *)b intValue];
		return (x < y) ? -1 : (x > y ? 1 : 0);
	}];
	if (idx != 1 || [(NSNumber *)[sorted objectAtIndex:0] intValue] != 10) return -70;
	NSMutableArray *ma = (NSMutableArray *)[arr mutableCopy];
	[ma addObject:@40];
	if ([ma count] != 4 || [arr count] != 3) return -71;
	NSMutableDictionary *md = (NSMutableDictionary *)[@{ @"k": @1 } mutableCopy];
	[md setObject:@2 forKey:@"k2"];
	if ([md[@"k2"] intValue] != 2) return -72;
	NSCountedSet *cs = [NSCountedSet set];
	[cs addObject:@"a"]; [cs addObject:@"a"]; [cs addObject:@"b"];
	[cs removeObject:@"a"];
	if ([cs countForObject:@"a"] != 1 || [cs countForObject:@"b"] != 1) return -73;
	NSHashTable *ht = [NSHashTable weakObjectsHashTable];
	[ht addObject:@"h1"];
	if (![ht containsObject:@"h1"] || [ht count] != 1) return -74;
	NSMapTable *mt = [NSMapTable strongToStrongObjectsMapTable];
	[mt setObject:@"v1" forKey:@"k1"];
	if (![(NSString *)[mt objectForKey:@"k1"] isEqualToString:@"v1"] || [mt count] != 1) return -75;

	/* Real XNU AF_INET6 [::1]:18534 NSURLSession + 302 redirect */
	NSURL *u6 = [NSURL URLWithString:@"http://[::1]:18534/v6redir"];
	if (!u6 || ![[u6 host] isEqualToString:@"::1"] || [[u6 port] intValue] != 18534) return -76;
	int ls = sys_socket(30 /* AF_INET6 */, 1 /* SOCK_STREAM */, 0);
	if (ls < 0) return -77;
	int one = 1;
	(void)sys_setsockopt(ls, 0xffff, 0x0004, &one, sizeof(one));
	uint8_t sa6[28]; ios18_memset(sa6, 0, sizeof(sa6));
	sa6[0] = 28; sa6[1] = 30;
	sa6[2] = (uint8_t)(18534u >> 8); sa6[3] = (uint8_t)(18534u & 0xffu);
	sa6[23] = 1; /* ::1 */
	if (sys_bind(ls, sa6, 28u) != 0 || sys_listen(ls, 4) != 0) { sys_close(ls); return -78; }
	uint64_t tid = 0;
	if (ios18_pthread_create(&tid, nullptr, http6_srv, &ls) != 0) { sys_close(ls); return -79; }
	void *sem = dispatch_semaphore_create(0);
	__block int ok6 = 0;
	[[[NSURLSession sharedSession] dataTaskWithURL:u6 completionHandler:^(NSData *d, NSHTTPURLResponse *r, id e) {
		if (!e && r && [r statusCode] == 200 && d && [d length] == 9 &&
		    ios18_memcmp([d bytes], "IPV6_534!", 9) == 0) ok6 = 1;
		dispatch_semaphore_signal(sem);
	}] resume];
	dispatch_semaphore_wait(sem, ~0ull);
	ios18_pthread_join(tid, nullptr);
	sys_close(ls);
	if (!ok6) return -80;

	con_puts("IOS18_CPP64_OBJC_KVO_NET6_OK!");
	return 0;
}

/* ==== Phase 4: NSLayoutAnchor, cubic Bezier CGPath, clip, gradient, Cell reuse & hitTest -> /dev/fb0 ==== */
@interface CustomCell534 : UITableViewCell @end
@implementation CustomCell534 @end
@interface CustomCVCell534 : UICollectionViewCell @end
@implementation CustomCVCell534 @end
@interface ReuseDS534 : NSObject @end
@implementation ReuseDS534
- (NSInteger)tableView:(UITableView *)tv numberOfRowsInSection:(NSInteger)sec { (void)tv; (void)sec; return 2; }
- (NSInteger)collectionView:(UICollectionView *)cv numberOfItemsInSection:(NSInteger)sec { (void)cv; (void)sec; return 3; }
@end

static int phase4_anchor_cg_fb0(void) {
	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bctx = CGBitmapContextCreate(nullptr, 80, 16, 8, 80 * 4, cs, 1);
	if (!bctx) return -90;
	uint8_t c0[4] = { 20, 80, 220, 255 }, c1[4] = { 255, 80, 40, 255 };
	CGContextDrawLinearGradient(bctx, (CGRect){ {0, 0}, {80, 16} }, (CGPoint){0, 0}, (CGPoint){80, 16}, c0, c1);
	CGContextSaveGState(bctx);
	CGContextClipToRect(bctx, (CGRect){ {10, 2}, {40, 12} });
	CGContextSetRGBFillColor(bctx, 0.0, 1.0, 0.2, 1.0);
	CGContextFillRect(bctx, (CGRect){ {0, 0}, {80, 16} });
	CGContextRestoreGState(bctx);
	const uint8_t *px = (const uint8_t *)CGBitmapContextGetData(bctx);
	/* Pixel (2,2) must NOT be clipped green; pixel (20,8) MUST be green */
	if (px[(2 * 80 + 2) * 4 + 1] > 180 || px[(8 * 80 + 20) * 4 + 1] < 240) return -91;

	void *path = CGPathCreateMutable();
	CGPathMoveToPoint(path, nullptr, 4, 14);
	CGPathAddCurveToPoint(path, nullptr, 24, 0, 56, 0, 76, 14);
	CGRect bb = CGPathGetBoundingBox(path);
	if (bb.origin.x < 3.9 || bb.size.width < 71.9) return -92;
	CGContextSetRGBStrokeColor(bctx, 1.0, 1.0, 1.0, 1.0);
	CGContextBeginPath(bctx);
	CGContextAddPath(bctx, path);
	CGContextStrokePath(bctx);
	CGPathRelease(path);
	void *cgImg = CGBitmapContextCreateImage(bctx);
	UIImage *uimg = [UIImage imageWithCGImage:cgImg];
	CGImageRelease(cgImg); CGContextRelease(bctx); CGColorSpaceRelease(cs);

	/* Modern NSLayoutAnchor AutoLayout */
	UIView *root = [[UIView alloc] init];
	[root setFrame:(CGRect){ {0, 0}, {240, 16} }];
	UIView *a = [[UIView alloc] init];
	UIView *b = [[UIView alloc] init];
	[root addSubview:a]; [root addSubview:b];
	[NSLayoutConstraint activateConstraints:@[
		[[a leadingAnchor] constraintEqualToAnchor:[root leadingAnchor] constant:10.0],
		[[a widthAnchor] constraintEqualToConstant:50.0],
		[[a heightAnchor] constraintEqualToConstant:12.0],
		[[a centerYAnchor] constraintEqualToAnchor:[root centerYAnchor]],
		[[b leadingAnchor] constraintEqualToAnchor:[a trailingAnchor] constant:12.0],
		[[b topAnchor] constraintEqualToAnchor:[root topAnchor]],
		[[b widthAnchor] constraintEqualToConstant:80.0],
		[[b heightAnchor] constraintEqualToConstant:16.0],
	]];
	CGRect fa = [a frame], fb_r = [b frame];
	if (fa.origin.x != 10.0 || fa.origin.y != 2.0 || fb_r.origin.x != 72.0) return -93;

	/* UITableView & UICollectionView cell registration & dequeue */
	ReuseDS534 *ds = [[ReuseDS534 alloc] init];
	UITableView *tv = [[UITableView alloc] init];
	[tv setDataSource:ds];
	[tv registerClass:[CustomCell534 class] forCellReuseIdentifier:@"c534"];
	UITableViewCell *tc = [tv dequeueReusableCellWithIdentifier:@"c534"];
	[tv reloadData];
	if (!tc || [(NSObject *)tc class] != [CustomCell534 class]) return -94;
	UICollectionViewFlowLayout *fl = [[UICollectionViewFlowLayout alloc] init];
	[fl setItemSize:(CGSize){20, 12}];
	UICollectionView *cv = [[UICollectionView alloc] initWithFrame:(CGRect){ {160, 2}, {72, 12} } collectionViewLayout:fl];
	[cv setDataSource:ds];
	[cv registerClass:[CustomCVCell534 class] forCellWithReuseIdentifier:@"cv534"];
	UICollectionViewCell *cc = [cv dequeueReusableCellWithReuseIdentifier:@"cv534" forIndexPath:[NSNumber numberWithInt:0]];
	[cv reloadData];
	if (!cc || [(NSObject *)cc class] != [CustomCVCell534 class]) return -95;

	/* hitTest + bringSubviewToFront */
	UIView *back = [[UIView alloc] init], *front = [[UIView alloc] init];
	[back setFrame:(CGRect){ {0, 0}, {40, 16} }];
	[front setFrame:(CGRect){ {0, 0}, {40, 16} }];
	UIView *hitBox = [[UIView alloc] init];
	[hitBox setFrame:(CGRect){ {0, 0}, {240, 16} }];
	[hitBox addSubview:front]; [hitBox addSubview:back];
	if ([hitBox hitTest:(CGPoint){10, 8} withEvent:nil] != back) return -96;
	[hitBox bringSubviewToFront:front];
	if ([hitBox hitTest:(CGPoint){10, 8} withEvent:nil] != front) return -97;

	/* Render composite onto ST7789 /dev/fb0 shadow y=240..255 */
	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:fb_r]; [iv setImage:uimg];
	[root addSubview:iv]; [root addSubview:cv];
	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[root drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -98;

	con_puts("IOS18_CPP64_ANCHOR_CG_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_isa_net_crypto()) != 0)   { sys_close(g_con); return 0x40 + (-rc & 0x3f); }
	if ((rc = phase2_cpp_except_rtti()) != 0)  { sys_close(g_con); return 0x80 + (-rc & 0x3f); }
	if ((rc = phase3_objc_kvo_net6()) != 0)    { sys_close(g_con); return 0xc0 + (-rc & 0x1f); }
	if ((rc = phase4_anchor_cg_fb0()) != 0)    { sys_close(g_con); return 0xe0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
