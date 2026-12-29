/*
 * Milestone #533 genuine ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_eh64): compiled with -fobjc-exceptions (real Apple ARM64 zero-cost EH tables:
 * __TEXT,__unwind_info + __TEXT,__gcc_except_tab + ___objc_personality_v0).
 *
 * Phases:
 *   1. IOS18_EH64_ISA_CRYPTO_STREAM_OK!  FCVTL/FCVTN, RBIT, CLZ, S/UHADD/S/URHADD, FMAX/MINV,
 *                                        FRECPE/FRSQRTE/FRECPS/FRSQRTS, SHA3 EOR3/BCAX/RAX1/XAR,
 *                                        mmap coalescing, multi-chunk streaming zlib/gzip,
 *                                        streaming CCCryptorCreate/Update/Final, dispatch_data,
 *                                        strlcat/memrchr/stpcpy/stpncpy/strndup.
 *   2. IOS18_EH64_OBJC_TRY_FWD_OK!       Zero-cost @try/@catch/@finally/@throw + rethrow across
 *                                        nested frames preserving x19..x28 & d8..d15,
 *                                        slow-path NSInvocation forwarding, ivar/protocol/class APIs.
 *   3. IOS18_EH64_FOUND_HTTP_OK!         NSPredicate/NSSortDescriptor/NSOrderedSet/NSMutableAttrStr/
 *                                        NSNumberFormatter/NSLocale/NSTimeZone/NSOperation deps/
 *                                        recursive NSFileManager/CFBoolean/CFError/CFURL/CFSet +
 *                                        real AF_INET NSURLSession (?query, Content-Length keep-alive,
 *                                        chunked, 302 redirect, HEAD, PUT, DELETE, sessionWithConfig).
 *   4. IOS18_EH64_CG_AUTOLAYOUT_FB0_OK!  CGPath/UIBezierPath/fillEllipse/gradient/drawImage/
 *                                        CALayer/CABasicAnimation/CATransaction/NSLayoutConstraint/
 *                                        UICollectionView/UITextView/UISearchBar/UIWindowScene ->
 *                                        ST7789 /dev/fb0 FNV-1a shadow verify.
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

extern "C" {
int sys_open(const char *p, int f, int m);
long sys_read(int fd, void *b, size_t n);
long sys_write(int fd, const void *b, size_t n);
int sys_close(int fd);
int sys_unlink(const char *p);
int sys_socket(int d, int t, int p);
int sys_bind(int s, const void *a, uint32_t l);
int sys_listen(int s, int b);
int sys_accept(int s, void *a, uint32_t *l);
int sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl);
void *sys_mmap(void *a, size_t l, int pr, int fl, int fd, long off);
int sys_munmap(void *a, size_t l);
int usleep(uint32_t us);

int ios18_strcmp(const char *a, const char *b);
int ios18_memcmp(const void *a, const void *b, size_t n);
void *ios18_memset(void *d, int c, size_t n);
void *ios18_memcpy(void *d, const void *s, size_t n);
size_t ios18_strlen(const char *s);
char *ios18_strstr(const char *h, const char *n);
void ios18_free(void *p);
size_t strlcat(char *dst, const char *src, size_t size);
void *memrchr(const void *s, int c, size_t n);
char *stpcpy(char *dst, const char *src);
char *stpncpy(char *dst, const char *src, size_t n);
char *strndup(const char *s, size_t n);

int ios18_pthread_create(uint64_t *tid, const void *a, void *(*fn)(void *), void *arg);
int ios18_pthread_join(uint64_t tid, void **ret);
void *dispatch_semaphore_create(long v);
long dispatch_semaphore_signal(void *s);
long dispatch_semaphore_wait(void *s, uint64_t to);
void *dispatch_data_create(const void *buffer, size_t size, void *queue, void (^destructor)(void));
size_t dispatch_data_get_size(void *data);
void *dispatch_data_create_concat(void *d1, void *d2);
int dispatch_data_apply(void *data, int (^applier)(void *region, size_t offset, const void *buffer, size_t size));

/* CommonCrypto */
int CCCrypt(uint32_t op, uint32_t alg, uint32_t opts, const void *key, size_t keyLen,
            const void *iv, const void *in, size_t inLen, void *out, size_t outAvail, size_t *outMoved);
int CCCryptorCreate(uint32_t op, uint32_t alg, uint32_t options, const void *key, size_t keyLen, const void *iv, void **outRef);
size_t CCCryptorGetOutputLength(void *ref, size_t inputLength, int final);
int CCCryptorUpdate(void *ref, const void *dataIn, size_t dataInLen, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved);
int CCCryptorFinal(void *ref, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved);
int CCCryptorRelease(void *ref);

/* zlib */
typedef struct z_stream_s {
	const uint8_t *next_in; unsigned int avail_in; unsigned long total_in;
	uint8_t *next_out; unsigned int avail_out; unsigned long total_out;
	const char *msg; void *state; void *zalloc; void *zfree; void *opaque;
	int data_type; unsigned long adler; unsigned long reserved;
} z_stream;
int inflateInit2_(z_stream *s, int wbits, const char *ver, int sz);
int inflate(z_stream *s, int flush);
int inflateEnd(z_stream *s);
int deflateInit2_(z_stream *s, int level, int method, int wbits, int memLevel, int strategy, const char *ver, int sz);
int deflate(z_stream *s, int flush);
int deflateEnd(z_stream *s);

/* libobjc64 */
const char *sel_getName(SEL sel);
void objc_setUncaughtExceptionHandler(void (*fn)(id exc));
void *class_getInstanceVariable(Class cls, const char *name);
id object_getIvar(id obj, const void *ivar);
void object_setIvar(id obj, const void *ivar, id value);
const void **objc_copyProtocolList(uint32_t *outCount);
int protocol_conformsToProtocol(const void *proto, const void *other);
int objc_getClassList(Class *buffer, int bufferCount);

/* CoreFoundation #533 */
extern const void *kCFBooleanTrue;
extern const void *kCFBooleanFalse;
unsigned long CFBooleanGetTypeID(void);
unsigned char CFBooleanGetValue(const void *b);
const void *CFErrorCreate(const void *alloc, const void *domain, long code, const void *userInfo);
long CFErrorGetCode(const void *err);
const void *CFErrorGetDomain(const void *err);
const void *CFURLCreateWithString(const void *alloc, const void *str, const void *baseURL);
const void *CFURLGetString(const void *url);
const void *CFSetCreate(const void *alloc, const void **vals, long n, const void *cb);
long CFSetGetCount(const void *set);
unsigned char CFSetContainsValue(const void *set, const void *val);

/* CoreGraphics #533 */
void *CGColorSpaceCreateDeviceRGB(void);
void CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void *CGBitmapContextCreateImage(void *c);
size_t CGImageGetWidth(void *im);
size_t CGImageGetHeight(void *im);
void CGImageRelease(void *im);
void CGContextRelease(void *c);
void CGContextSetRGBFillColor(void *c, double r, double g, double b, double a);
void CGContextSetRGBStrokeColor(void *c, double r, double g, double b, double a);
void CGContextFillRect(void *c, CGRect r);
void CGContextFillEllipseInRect(void *c, CGRect r);
void CGContextBeginPath(void *c);
void CGContextAddPath(void *c, void *path);
void CGContextFillPath(void *c);
void CGContextStrokePath(void *c);
void CGContextDrawImage(void *c, CGRect r, void *im);
void CGContextDrawLinearGradientH(void *c, CGRect r, const uint8_t c0[4], const uint8_t c1[4]);
void *CGPathCreateMutable(void);
void CGPathRelease(void *p);
void CGPathMoveToPoint(void *p, const CGAffineTransform *m, double x, double y);
void CGPathAddLineToPoint(void *p, const CGAffineTransform *m, double x, double y);
void CGPathCloseSubpath(void *p);
void CGPathAddRect(void *p, const CGAffineTransform *m, CGRect r);
void CGPathAddEllipseInRect(void *p, const CGAffineTransform *m, CGRect r);
void CGPathAddQuadCurveToPoint(void *p, const CGAffineTransform *m, double cpx, double cpy, double x, double y);
void CGPathAddArc(void *p, const CGAffineTransform *m, double cx, double cy, double rad, double a0, double a1, BOOL cw);
CGRect CGPathGetBoundingBox(void *p);
}

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s));
}

/* ==== Forward ObjC Declarations ==== */
@interface NSObject { Class isa; }
+ (id)alloc; + (Class)class; - (id)init; - (void)dealloc;
- (BOOL)isEqual:(id)other; - (id)description;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (id)dataUsingUTF8Encoding;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue; - (double)doubleValue; - (BOOL)boolValue;
@end
@interface NSArray : NSObject
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)idx;
- (id)objectAtIndexedSubscript:(NSUInteger)idx;
- (BOOL)containsObject:(id)obj;
- (NSArray *)filteredArrayUsingPredicate:(id)pred;
- (NSArray *)sortedArrayUsingDescriptors:(NSArray *)descs;
@end
@interface NSMutableArray : NSArray
+ (NSMutableArray *)array;
- (void)addObject:(id)obj;
@end
@interface NSDictionary : NSObject
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt;
- (NSUInteger)count;
- (id)objectForKey:(id)k;
- (id)objectForKeyedSubscript:(id)k;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)l;
- (const void *)bytes; - (NSUInteger)length;
@end
@interface NSException : NSObject
+ (NSException *)exceptionWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)info;
+ (void)raise:(NSString *)name format:(NSString *)fmt, ...;
- (NSString *)name;
- (NSString *)reason;
- (NSDictionary *)userInfo;
- (void)raise;
@end
@interface NSMethodSignature : NSObject
+ (NSMethodSignature *)signatureWithObjCTypes:(const char *)types;
- (NSUInteger)numberOfArguments;
@end
@interface NSInvocation : NSObject
- (SEL)selector;
- (void)setReturnValue:(void *)loc;
- (void)getReturnValue:(void *)loc;
@end
@interface NSPredicate : NSObject
+ (NSPredicate *)predicateWithFormat:(NSString *)fmt;
- (BOOL)evaluateWithObject:(id)obj;
@end
@interface NSSortDescriptor : NSObject
+ (NSSortDescriptor *)sortDescriptorWithKey:(NSString *)key ascending:(BOOL)asc;
@end
@interface NSOrderedSet : NSObject
+ (id)orderedSetWithArray:(NSArray *)arr;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)idx;
- (BOOL)containsObject:(id)obj;
@end
@interface NSMutableOrderedSet : NSOrderedSet
+ (id)orderedSet;
- (void)addObject:(id)obj;
- (void)removeObject:(id)obj;
@end
@interface NSAttributedString : NSObject
- (id)initWithString:(NSString *)s;
- (NSString *)string;
- (NSUInteger)length;
@end
@interface NSMutableAttributedString : NSAttributedString
- (void)appendAttributedString:(NSAttributedString *)as;
- (void)replaceCharactersInRange:(NSRange)r withString:(NSString *)str;
@end
@interface NSNumberFormatter : NSObject
- (void)setNumberStyle:(NSUInteger)s;
- (void)setMaximumFractionDigits:(NSUInteger)n;
- (NSString *)stringFromNumber:(NSNumber *)num;
@end
@interface NSLocale : NSObject
+ (NSLocale *)currentLocale;
- (NSString *)localeIdentifier;
@end
@interface NSTimeZone : NSObject
+ (NSTimeZone *)timeZoneWithName:(NSString *)name;
+ (NSTimeZone *)timeZoneForSecondsFromGMT:(NSInteger)secs;
- (NSString *)name;
- (NSInteger)secondsFromGMT;
@end
@interface NSOperation : NSObject
- (void)addDependency:(NSOperation *)op;
- (BOOL)isFinished;
@end
@interface NSBlockOperation : NSOperation
+ (NSBlockOperation *)blockOperationWithBlock:(void (^)(void))blk;
@end
@interface NSOperationQueue : NSObject
- (void)addOperation:(NSOperation *)op;
- (void)waitUntilAllOperationsAreFinished;
@end
@interface NSFileManager : NSObject
+ (NSFileManager *)defaultManager;
- (BOOL)createDirectoryAtPath:(NSString *)path withIntermediateDirectories:(BOOL)createIntermediates attributes:(id)attrs error:(id *)err;
- (BOOL)createFileAtPath:(NSString *)path contents:(NSData *)data attributes:(id)attrs;
- (BOOL)fileExistsAtPath:(NSString *)path;
- (BOOL)copyItemAtPath:(NSString *)src toPath:(NSString *)dst error:(id *)err;
- (BOOL)moveItemAtPath:(NSString *)src toPath:(NSString *)dst error:(id *)err;
- (NSArray *)subpathsAtPath:(NSString *)path;
- (BOOL)removeItemAtPath:(NSString *)path error:(id *)err;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)s;
- (NSString *)path;
- (NSString *)query;
- (NSString *)absoluteString;
@end
@interface NSURLRequest : NSObject
+ (NSURLRequest *)requestWithURL:(NSURL *)url;
@end
@interface NSMutableURLRequest : NSURLRequest
+ (NSMutableURLRequest *)requestWithURL:(NSURL *)url;
- (void)setHTTPMethod:(NSString *)m;
@end
@interface NSHTTPURLResponse : NSObject
- (NSInteger)statusCode;
- (NSString *)valueForHTTPHeaderField:(NSString *)k;
@end
@interface NSURLSessionDataTask : NSObject
- (void)resume;
@end
@interface NSURLSessionConfiguration : NSObject
+ (NSURLSessionConfiguration *)defaultSessionConfiguration;
+ (NSURLSessionConfiguration *)ephemeralSessionConfiguration;
- (void)setTimeoutIntervalForRequest:(double)t;
- (double)timeoutIntervalForRequest;
@end
@interface NSURLSession : NSObject
+ (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)cfg;
- (NSURLSessionConfiguration *)configuration;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))h;
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)req completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))h;
@end
@interface NSJSONSerialization : NSObject
+ (id)JSONObjectWithData:(NSData *)data options:(NSUInteger)opt error:(id *)err;
@end

/* UIKit64 forward decls */
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (int)presentAndVerify;
@end
@interface CALayer : NSObject
- (void)setOpacity:(double)o;
- (double)opacity;
- (void)setMasksToBounds:(BOOL)m;
- (BOOL)masksToBounds;
- (void)setAffineTransform:(CGAffineTransform)t;
- (CGAffineTransform)affineTransform;
- (void)addSublayer:(CALayer *)sub;
- (NSArray *)sublayers;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithCGImage:(void *)cgImg;
- (int)width; - (int)height;
@end
@interface UIView : NSObject
- (void)setFrame:(CGRect)f;
- (CGRect)frame;
- (void)setBackgroundColor:(uint16_t)rgb565;
- (void)addSubview:(UIView *)sub;
- (CALayer *)layer;
- (void)drawInContext:(CGContext *)ctx;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end
@interface UIWindow : UIView
- (void)makeKeyAndVisible;
@end
@interface UIBezierPath : NSObject
+ (UIBezierPath *)bezierPathWithRoundedRect:(CGRect)r cornerRadius:(double)rad;
+ (UIBezierPath *)bezierPathWithOvalInRect:(CGRect)r;
- (CGRect)bounds;
- (void)fillInContext:(void *)bctx;
- (void)strokeInContext:(void *)bctx;
@end
@interface CABasicAnimation : NSObject
+ (CABasicAnimation *)animationWithKeyPath:(NSString *)kp;
- (void)setFromValue:(double)v;
- (void)setToValue:(double)v;
- (void)setDuration:(double)d;
- (double)valueAtProgress:(double)t;
@end
@interface CATransaction : NSObject
+ (void)begin;
+ (void)commit;
+ (void)setAnimationDuration:(double)d;
+ (void)setCompletionBlock:(void (^)(void))blk;
@end
@interface NSLayoutConstraint : NSObject
+ (NSLayoutConstraint *)constraintWithItem:(UIView *)i1 attribute:(NSInteger)a1 relatedBy:(NSInteger)rel
                                    toItem:(UIView *)i2 attribute:(NSInteger)a2 multiplier:(double)m constant:(double)c;
+ (void)activateConstraints:(NSArray *)constraints;
@end
@interface UICollectionViewFlowLayout : NSObject
- (void)setItemSize:(CGSize)sz;
- (void)setMinimumLineSpacing:(double)s;
- (void)setMinimumInteritemSpacing:(double)s;
@end
@interface UICollectionView : UIView
- (id)initWithFrame:(CGRect)f collectionViewLayout:(UICollectionViewFlowLayout *)layout;
- (void)setDataSource:(id)ds;
- (void)setDelegate:(id)del;
- (NSInteger)numberOfItems;
- (CGRect)frameForItemAtIndex:(NSInteger)idx;
- (int)handleTapAtX:(int)x y:(int)y;
@end
@interface UITextView : UIView
- (void)setText:(NSString *)t;
- (NSString *)text;
@end
@interface UISearchBar : UIView
- (void)setDelegate:(id)del;
- (void)setText:(NSString *)t;
- (NSString *)text;
@end
@interface UISceneSession : NSObject
+ (UISceneSession *)sessionWithRole:(NSString *)role;
- (NSString *)role;
@end
@interface UIWindowScene : NSObject
- (id)initWithSession:(UISceneSession *)sess;
- (UISceneSession *)session;
- (void)addWindow:(UIWindow *)w;
- (NSArray *)windows;
- (void)activate;
- (NSInteger)activationState;
@end

/* ==== Phase 1: ISA + SHA3 + mmap coalescing + streaming zlib/CCCryptor + dispatch_data ==== */
static int test_zlib_stream_mode(int wbits) {
	static const char msg[] =
		"MSM8909-iOS18-streaming-zlib-chunk-test-0123456789-ABCDEFGHIJKLMNOP-"
		"MSM8909-iOS18-streaming-zlib-chunk-test-0123456789-ABCDEFGHIJKLMNOP-"
		"end-of-stream!";
	size_t mlen = sizeof(msg) - 1;
	uint8_t comp[512]; ios18_memset(comp, 0, sizeof(comp));
	z_stream ds; ios18_memset(&ds, 0, sizeof(ds));
	if (deflateInit2_(&ds, 6, 8, wbits, 8, 0, "1.2.12", (int)sizeof(ds)) != 0) return -1;
	size_t splits[3] = { 31, 67, mlen - 98 };
	size_t ipos = 0, cpos = 0;
	for (int k = 0; k < 3; k++) {
		ds.next_in = (const uint8_t *)msg + ipos;
		ds.avail_in = (unsigned int)splits[k];
		ipos += splits[k];
		int flush = (k == 2) ? 4 /* Z_FINISH */ : 0;
		for (;;) {
			uint32_t room = (uint32_t)(sizeof(comp) - cpos);
			if (room > 19u) room = 19u;
			ds.next_out = comp + cpos;
			ds.avail_out = room;
			int rc = deflate(&ds, flush);
			cpos = sizeof(comp) - (sizeof(comp) - cpos - (room - ds.avail_out));
			if (rc == 1 /* Z_STREAM_END */) break;
			if (rc != 0) { deflateEnd(&ds); return -2; }
			if (k < 2 && ds.avail_in == 0 && ds.avail_out > 0) break;
			if (cpos >= sizeof(comp)) { deflateEnd(&ds); return -3; }
		}
	}
	deflateEnd(&ds);
	if (cpos < 8) return -4;

	uint8_t out[512]; ios18_memset(out, 0, sizeof(out));
	z_stream is; ios18_memset(&is, 0, sizeof(is));
	if (inflateInit2_(&is, wbits, "1.2.12", (int)sizeof(is)) != 0) return -5;
	size_t ci = 0, op = 0;
	int finished = 0;
	while (ci < cpos || !finished) {
		uint32_t take = (uint32_t)(cpos - ci);
		if (take > 17u) take = 17u;
		is.next_in = comp + ci;
		is.avail_in = take;
		uint32_t room = (uint32_t)(sizeof(out) - op);
		if (room > 13u) room = 13u;
		is.next_out = out + op;
		is.avail_out = room;
		int rc = inflate(&is, 0);
		ci += (take - is.avail_in);
		op += (room - is.avail_out);
		if (rc == 1 /* Z_STREAM_END */) { finished = 1; break; }
		if (rc != 0 && rc != -5 /* Z_BUF_ERROR while feeding */) { inflateEnd(&is); return -6; }
		if (take == 0 && room == is.avail_out) break;
	}
	inflateEnd(&is);
	if (!finished || op != mlen || ios18_memcmp(out, msg, mlen) != 0) return -7;
	return 0;
}

static int phase1_isa_crypto_stream(void) {
	/* FCVTL / FCVTN */
	float f_in[4] = { 1.5f, -2.25f, 3.75f, -4.5f };
	double d_lo[2] = { 0, 0 }, d_hi[2] = { 0, 0 };
	float f_out[4] = { 0, 0, 0, 0 };
	__asm__ volatile(
		"ldr q0, [%0]\n\t"
		"fcvtl v1.2d, v0.2s\n\t"
		"fcvtl2 v2.2d, v0.4s\n\t"
		"str q1, [%1]\n\t"
		"str q2, [%2]\n\t"
		"fcvtn v3.2s, v1.2d\n\t"
		"fcvtn2 v3.4s, v2.2d\n\t"
		"str q3, [%3]\n\t"
		:: "r"(f_in), "r"(d_lo), "r"(d_hi), "r"(f_out) : "v0","v1","v2","v3","memory");
	if (d_lo[0] != 1.5 || d_lo[1] != -2.25 || d_hi[0] != 3.75 || d_hi[1] != -4.5) return -1;
	if (f_out[0] != 1.5f || f_out[1] != -2.25f || f_out[2] != 3.75f || f_out[3] != -4.5f) return -2;

	/* RBIT 16B & CLZ 4S */
	uint8_t rb_in[16] = { 0x80, 0x01, 0xF0, 0x55 };
	uint8_t rb_out[16] = { 0 };
	uint32_t cz_in[4] = { 0u, 1u, 0x00800000u, 0x80000000u };
	uint32_t cz_out[4] = { 0 };
	__asm__ volatile(
		"ldr q0, [%0]\n\t"
		"rbit v1.16b, v0.16b\n\t"
		"str q1, [%1]\n\t"
		"ldr q2, [%2]\n\t"
		"clz v3.4s, v2.4s\n\t"
		"str q3, [%3]\n\t"
		:: "r"(rb_in), "r"(rb_out), "r"(cz_in), "r"(cz_out) : "v0","v1","v2","v3","memory");
	if (rb_out[0] != 0x01 || rb_out[1] != 0x80 || rb_out[2] != 0x0F || rb_out[3] != 0xAA) return -3;
	if (cz_out[0] != 32u || cz_out[1] != 31u || cz_out[2] != 8u || cz_out[3] != 0u) return -4;

	/* SHADD / UHADD / SRHADD / URHADD */
	int32_t sa[4] = { -10, 10, 3, 1 }, sb[4] = { -11, 11, 4, 2 };
	int32_t r_sh[4], r_srh[4];
	uint32_t ua[4] = { 0xfffffffeu, 1u, 3u, 10u }, ub[4] = { 0xfffffffeu, 2u, 4u, 11u };
	uint32_t r_uh[4], r_urh[4];
	__asm__ volatile(
		"ldr q0, [%0]\n\tldr q1, [%1]\n\t"
		"shadd v2.4s, v0.4s, v1.4s\n\t"
		"srhadd v3.4s, v0.4s, v1.4s\n\t"
		"str q2, [%2]\n\tstr q3, [%3]\n\t"
		"ldr q4, [%4]\n\tldr q5, [%5]\n\t"
		"uhadd v6.4s, v4.4s, v5.4s\n\t"
		"urhadd v7.4s, v4.4s, v5.4s\n\t"
		"str q6, [%6]\n\tstr q7, [%7]\n\t"
		:: "r"(sa), "r"(sb), "r"(r_sh), "r"(r_srh), "r"(ua), "r"(ub), "r"(r_uh), "r"(r_urh)
		: "v0","v1","v2","v3","v4","v5","v6","v7","memory");
	if (r_sh[0] != -11 || r_sh[1] != 10 || r_srh[0] != -10 || r_srh[1] != 11) return -5;
	if (r_uh[0] != 0xfffffffeu || r_uh[1] != 1u || r_urh[1] != 2u || r_urh[3] != 11u) return -6;

	/* FMAXV / FMINV / FMAXNMV / FMINNMV */
	float fv[4] = { -3.5f, 7.25f, 1.0f, 4.5f };
	float fmx = 0, fmn = 0, fmxn = 0, fmnn = 0;
	__asm__ volatile(
		"ldr q0, [%0]\n\t"
		"fmaxv s1, v0.4s\n\tfminv s2, v0.4s\n\t"
		"fmaxnmv s3, v0.4s\n\tfminnmv s4, v0.4s\n\t"
		"str s1, [%1]\n\tstr s2, [%2]\n\tstr s3, [%3]\n\tstr s4, [%4]\n\t"
		:: "r"(fv), "r"(&fmx), "r"(&fmn), "r"(&fmxn), "r"(&fmnn) : "v0","v1","v2","v3","v4","memory");
	if (fmx != 7.25f || fmn != -3.5f || fmxn != 7.25f || fmnn != -3.5f) return -7;

	/* FRECPE / FRECPS / FRSQRTE / FRSQRTS scalar Newton step */
	float x = 4.0f, est = 0.0f, stp = 0.0f, rq = 0.0f, rqs = 0.0f;
	__asm__ volatile(
		"ldr s0, [%0]\n\t"
		"frecpe s1, s0\n\t"
		"frecps s2, s0, s1\n\t"
		"frsqrte s3, s0\n\t"
		"fmul s5, s0, s3\n\t"
		"frsqrts s4, s5, s3\n\t"
		"str s1, [%1]\n\tstr s2, [%2]\n\tstr s3, [%3]\n\tstr s4, [%4]\n\t"
		:: "r"(&x), "r"(&est), "r"(&stp), "r"(&rq), "r"(&rqs) : "v0","v1","v2","v3","v4","v5","memory");
	float recip = est * stp;
	float rsqrt = rq * rqs;
	if (recip < 0.245f || recip > 0.255f || rsqrt < 0.49f || rsqrt > 0.51f) return -8;

	/* ARMv8.2 SHA3: EOR3 / BCAX / RAX1 / XAR */
	uint64_t a[2] = { 0x0123456789abcdefull, 0xfedcba9876543210ull };
	uint64_t b[2] = { 0x1111222233334444ull, 0x5555666677778888ull };
	uint64_t c[2] = { 0xaaaa5555cccc3333ull, 0x0f0f0f0ff0f0f0f0ull };
	uint64_t oe[2], ob[2], orx[2], ox[2];
	__asm__ volatile(
		"ldr q0, [%0]\n\tldr q1, [%1]\n\tldr q2, [%2]\n\t"
		"eor3 v3.16b, v0.16b, v1.16b, v2.16b\n\t"
		"bcax v4.16b, v0.16b, v1.16b, v2.16b\n\t"
		"rax1 v5.2d, v0.2d, v1.2d\n\t"
		"xar  v6.2d, v0.2d, v1.2d, #7\n\t"
		"str q3, [%3]\n\tstr q4, [%4]\n\tstr q5, [%5]\n\tstr q6, [%6]\n\t"
		:: "r"(a), "r"(b), "r"(c), "r"(oe), "r"(ob), "r"(orx), "r"(ox)
		: "v0","v1","v2","v3","v4","v5","v6","memory");
	if (oe[0] != (a[0] ^ b[0] ^ c[0]) || ob[0] != (a[0] ^ (b[0] & ~c[0]))) return -9;
	uint64_t exp_rax = a[0] ^ ((b[0] << 1) | (b[0] >> 63));
	uint64_t t_xar = a[0] ^ b[0];
	uint64_t exp_xar = (t_xar >> 7) | (t_xar << 57);
	if (orx[0] != exp_rax || ox[0] != exp_xar) return -10;

	/* mmap free-block coalescing stress: repeated 700 KB alloc+free in 2 MB pool */
	for (int iter = 0; iter < 8; iter++) {
		void *p = sys_mmap(nullptr, 700 * 1024, 3, 0x1002, -1, 0);
		if (!p || p == (void *)-1) return -11;
		((uint8_t *)p)[0] = (uint8_t)(iter + 0x50);
		((uint8_t *)p)[700 * 1024 - 1] = (uint8_t)(iter + 0xa0);
		if (sys_munmap(p, 700 * 1024) != 0) return -12;
	}

	/* Multi-chunk streaming zlib & gzip */
	if (test_zlib_stream_mode(15) != 0) return -13;
	if (test_zlib_stream_mode(31) != 0) return -14;

	/* Streaming CCCryptorCreate / Update / Final / Release vs one-shot CCCrypt (AES-256-CBC PKCS#7) */
	uint8_t key[32], iv[16], plain[32];
	for (int i = 0; i < 32; i++) { key[i] = (uint8_t)(i * 7 + 3); plain[i] = (uint8_t)(0x41 + (i % 26)); }
	for (int i = 0; i < 16; i++) iv[i] = (uint8_t)(i * 11 + 5);
	uint8_t ct_one[64] = { 0 }, ct_st[64] = { 0 }, pt_st[64] = { 0 };
	size_t mv_one = 0;
	if (CCCrypt(0, 0, 1, key, 32, iv, plain, 32, ct_one, sizeof(ct_one), &mv_one) != 0 || mv_one != 48) return -15;
	void *cref = nullptr;
	if (CCCryptorCreate(0, 0, 1, key, 32, iv, &cref) != 0 || !cref) return -16;
	if (CCCryptorGetOutputLength(cref, 32, 1) < 48) return -17;
	size_t m1 = 0, m2 = 0, m3 = 0, mf = 0;
	if (CCCryptorUpdate(cref, plain, 7, ct_st, 64, &m1) != 0) return -18;
	if (CCCryptorUpdate(cref, plain + 7, 13, ct_st + m1, 64 - m1, &m2) != 0) return -19;
	if (CCCryptorUpdate(cref, plain + 20, 12, ct_st + m1 + m2, 64 - m1 - m2, &m3) != 0) return -20;
	if (CCCryptorFinal(cref, ct_st + m1 + m2 + m3, 64 - m1 - m2 - m3, &mf) != 0) return -21;
	CCCryptorRelease(cref);
	if (m1 + m2 + m3 + mf != 48 || ios18_memcmp(ct_st, ct_one, 48) != 0) return -22;
	cref = nullptr;
	if (CCCryptorCreate(1, 0, 1, key, 32, iv, &cref) != 0) return -23;
	size_t dm1 = 0, dm2 = 0, dmf = 0;
	if (CCCryptorUpdate(cref, ct_st, 19, pt_st, 64, &dm1) != 0) return -24;
	if (CCCryptorUpdate(cref, ct_st + 19, 29, pt_st + dm1, 64 - dm1, &dm2) != 0) return -25;
	if (CCCryptorFinal(cref, pt_st + dm1 + dm2, 64 - dm1 - dm2, &dmf) != 0) return -26;
	CCCryptorRelease(cref);
	if (dm1 + dm2 + dmf != 32 || ios18_memcmp(pt_st, plain, 32) != 0) return -27;

	/* dispatch_data concat + apply */
	void *dd1 = dispatch_data_create("MSM8909", 7, nullptr, nullptr);
	void *dd2 = dispatch_data_create("-iOS18!", 7, nullptr, nullptr);
	void *ddc = dispatch_data_create_concat(dd1, dd2);
	if (!ddc || dispatch_data_get_size(ddc) != 14) return -28;
	__block int dd_ok = 0;
	dispatch_data_apply(ddc, ^int(void *, size_t off, const void *buf, size_t sz) {
		if (off == 0 && sz == 14 && ios18_memcmp(buf, "MSM8909-iOS18!", 14) == 0) dd_ok = 1;
		return 1;
	});
	if (!dd_ok) return -29;

	/* strlcat / memrchr / stpcpy / stpncpy / strndup */
	char sbuf[16]; ios18_memset(sbuf, 0, sizeof(sbuf));
	char *endp = stpcpy(sbuf, "ab");
	if (endp != sbuf + 2 || strlcat(sbuf, "cdef", sizeof(sbuf)) != 6 || ios18_strcmp(sbuf, "abcdef") != 0) return -30;
	char pbuf[8]; ios18_memset(pbuf, 'x', sizeof(pbuf));
	char *np = stpncpy(pbuf, "hi", 6);
	if (np != pbuf + 2 || pbuf[5] != '\0') return -31;
	const char *mr = (const char *)memrchr("abacaba", 'c', 7);
	if (!mr || mr[0] != 'c' || mr[1] != 'a') return -32;
	char *dup = strndup("hello world", 5);
	int dok = (dup && ios18_strcmp(dup, "hello") == 0);
	ios18_free(dup);
	if (!dok) return -33;

	con_puts("IOS18_EH64_ISA_CRYPTO_STREAM_OK!");
	return 0;
}

/* ==== Phase 2: Real Apple ARM64 zero-cost @try/@catch/@finally/@throw + NSInvocation ==== */
static volatile int g_uncaught_hits = 0;
static void test_uncaught(id exc) { (void)exc; g_uncaught_hits = g_uncaught_hits + 1; }

static volatile int g_eh_log = 0;

__attribute__((noinline))
static void eh_inner_throw(int mode) {
	if (mode == 1) {
		[[NSException exceptionWithName:@"MSMTestErr" reason:@"boom533" userInfo:nil] raise];
	} else {
		@throw [NSException exceptionWithName:@"MSMRethrow" reason:@"again533" userInfo:nil];
	}
}

__attribute__((noinline))
static int eh_mid_finally(int mode) {
	int caught_inner = 0;
	@try {
		eh_inner_throw(mode);
	} @catch (NSException *e) {
		if (mode == 2) {
			g_eh_log = g_eh_log * 10 + 1;
			@throw;
		}
		caught_inner = (e && [[e name] isEqualToString:@"MSMTestErr"]) ? 1 : 0;
	} @finally {
		g_eh_log = g_eh_log * 10 + 2;
	}
	return caught_inner;
}

__attribute__((noinline))
static int eh_verify_unwind_regs(void) {
	register uint64_t r19 __asm__("x19") = 0x1919191919191919ull;
	register uint64_t r20 __asm__("x20") = 0x2020202020202020ull;
	register uint64_t r21 __asm__("x21") = 0x2121212121212121ull;
	register uint64_t r22 __asm__("x22") = 0x2222222222222222ull;
	register double d8 __asm__("d8") = 8.25;
	register double d9 __asm__("d9") = 9.5;
	int outer_caught = 0;
	@try {
		eh_mid_finally(2);
	} @catch (NSException *e) {
		if (e && [[e name] isEqualToString:@"MSMRethrow"] && [[e reason] isEqualToString:@"again533"]) {
			outer_caught = 1;
			g_eh_log = g_eh_log * 10 + 3;
		}
	} @finally {
		g_eh_log = g_eh_log * 10 + 4;
	}
	if (!outer_caught) return -1;
	if (r19 != 0x1919191919191919ull || r20 != 0x2020202020202020ull ||
	    r21 != 0x2121212121212121ull || r22 != 0x2222222222222222ull) return -2;
	if (d8 != 8.25 || d9 != 9.5) return -3;
	return 0;
}

@protocol EHBaseProto
- (int)baseTag;
@end
@protocol EHSubProto <EHBaseProto>
- (int)subTag;
@end

@interface EHFwdTarget : NSObject <EHSubProto> {
	id _iv;
}
- (int)baseTag;
- (int)subTag;
@end
@interface EHFwdTarget (DynFwd)
- (int)dynCompute:(int)v;
@end
@implementation EHFwdTarget
- (int)baseTag { return 18; }
- (int)subTag { return 533; }
- (NSMethodSignature *)methodSignatureForSelector:(SEL)sel {
	(void)sel;
	return [NSMethodSignature signatureWithObjCTypes:"i@:i"];
}
- (void)forwardInvocation:(NSInvocation *)inv {
	int ret = 0x5330;
	if (ios18_strcmp(sel_getName([inv selector]), "dynCompute:") == 0) {
		[inv setReturnValue:&ret];
	}
}
@end

static int phase2_objc_try_fwd(void) {
	objc_setUncaughtExceptionHandler(test_uncaught);
	g_uncaught_hits = 0;
	g_eh_log = 0;

	/* 2a. Catch inside mid + @finally */
	if (eh_mid_finally(1) != 1 || g_eh_log != 2) return -40;

	/* 2b. Rethrow through @finally into outer @catch + @finally + callee-saved reg check */
	g_eh_log = 0;
	if (eh_verify_unwind_regs() != 0) return -41;
	if (g_eh_log != 1234) return -42;
	if (g_uncaught_hits != 0) return -43;

	/* 2c. Slow-path forwardInvocation: via NSInvocation */
	EHFwdTarget *ft = [[EHFwdTarget alloc] init];
	int r = [ft dynCompute:7];
	if (r != 0x5330) return -44;

	/* 2d. object_getIvar / object_setIvar / protocol / class list */
	const void *iv = class_getInstanceVariable([EHFwdTarget class], "_iv");
	if (iv) {
		NSString *s = @"ivar533";
		object_setIvar(ft, iv, s);
		id got = object_getIvar(ft, iv);
		if (!got || ![(NSString *)got isEqualToString:@"ivar533"]) return -45;
	}
	uint32_t pc = 0;
	const void **pl = objc_copyProtocolList(&pc);
	if (!pl || pc == 0) return -46;
	int ncls = objc_getClassList(nullptr, 0);
	if (ncls < 20) return -47;
	(void)protocol_conformsToProtocol(pl[0], pl[0]);
	ios18_free(pl);

	con_puts("IOS18_EH64_OBJC_TRY_FWD_OK!");
	return 0;
}

/* ==== Phase 3: Foundation64 + real AF_INET NSURLSession HTTP/1.1 bugfix matrix ==== */
struct eh_http_ctx {
	int ls;
	int handled;
	int seen_query, seen_head, seen_put, seen_del, seen_final;
};

static int send_all(int fd, const char *s, size_t n) {
	size_t off = 0;
	while (off < n) {
		long w = sys_write(fd, s + off, n - off);
		if (w <= 0) return -1;
		off += (size_t)w;
	}
	return 0;
}

static void *eh_http_srv(void *arg) {
	struct eh_http_ctx *sc = (struct eh_http_ctx *)arg;
	for (int i = 0; i < 7; i++) {
		int cs = sys_accept(sc->ls, nullptr, nullptr);
		if (cs < 0) break;
		char req[1024]; ios18_memset(req, 0, sizeof(req));
		long rn = sys_read(cs, req, sizeof(req) - 1);
		if (rn > 0) {
			sc->handled++;
			if (ios18_strstr(req, "GET /q?a=1&b=two ")) {
				sc->seen_query = 1;
				static const char r1[] =
					"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nConnection: keep-alive\r\n"
					"Content-Length: 14\r\n\r\n{\"query\":true}";
				send_all(cs, r1, sizeof(r1) - 1);
				/* Hold socket open to verify Content-Length prevents hanging on EOF */
				usleep(120000);
			} else if (ios18_strstr(req, "GET /chunked ")) {
				static const char r2[] =
					"HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n"
					"6\r\nhello \r\n8\r\nchunked \r\n6\r\nios18!\r\n0\r\n\r\n";
				send_all(cs, r2, sizeof(r2) - 1);
			} else if (ios18_strstr(req, "GET /redir ")) {
				static const char r3[] =
					"HTTP/1.1 302 Found\r\nLocation: http://127.0.0.1:18533/final\r\nContent-Length: 0\r\n\r\n";
				send_all(cs, r3, sizeof(r3) - 1);
			} else if (ios18_strstr(req, "GET /final ")) {
				sc->seen_final = 1;
				static const char r4b[] =
					"HTTP/1.1 200 OK\r\nContent-Length: 8\r\n\r\nREDIRECT";
				send_all(cs, r4b, sizeof(r4b) - 1);
			} else if (ios18_strstr(req, "HEAD /headcheck ")) {
				sc->seen_head = 1;
				static const char r5[] =
					"HTTP/1.1 200 OK\r\nContent-Length: 1234\r\nX-Head: ok\r\n\r\n";
				send_all(cs, r5, sizeof(r5) - 1);
			} else if (ios18_strstr(req, "PUT /item ")) {
				sc->seen_put = 1;
				static const char r6[] = "HTTP/1.1 200 OK\r\nContent-Length: 3\r\n\r\nPUT";
				send_all(cs, r6, sizeof(r6) - 1);
			} else if (ios18_strstr(req, "DELETE /item ")) {
				sc->seen_del = 1;
				static const char r7[] = "HTTP/1.1 200 OK\r\nContent-Length: 3\r\n\r\nDEL";
				send_all(cs, r7, sizeof(r7) - 1);
			}
		}
		sys_close(cs);
	}
	return nullptr;
}

static int phase3_found_http(void) {
	/* NSPredicate + NSSortDescriptor */
	NSDictionary *d1 = @{ @"name": @"Alpha", @"score": @10 };
	NSDictionary *d2 = @{ @"name": @"Beta",  @"score": @30 };
	NSDictionary *d3 = @{ @"name": @"Gamma", @"score": @20 };
	NSArray *items = @[ d1, d2, d3 ];
	NSPredicate *pr = [NSPredicate predicateWithFormat:@"score >= 20 AND name CONTAINS[cd] 'a'"];
	NSArray *flt = [items filteredArrayUsingPredicate:pr];
	if (!flt || [flt count] != 2) return -60;
	NSSortDescriptor *sd = [NSSortDescriptor sortDescriptorWithKey:@"score" ascending:NO];
	NSArray *srt = [flt sortedArrayUsingDescriptors:@[ sd ]];
	if (!srt || [srt count] != 2 || [srt[0][@"score"] intValue] != 30) return -61;

	/* NSOrderedSet / NSMutableOrderedSet */
	NSMutableOrderedSet *os = [NSMutableOrderedSet orderedSet];
	[os addObject:@"x"]; [os addObject:@"y"]; [os addObject:@"x"]; [os addObject:@"z"];
	if ([os count] != 3 || ![(NSString *)[os objectAtIndex:1] isEqualToString:@"y"]) return -62;
	[os removeObject:@"y"];
	if ([os count] != 2 || [os containsObject:@"y"]) return -63;

	/* NSMutableAttributedString */
	NSMutableAttributedString *mas = [[NSMutableAttributedString alloc] initWithString:@"Hello"];
	[mas appendAttributedString:[[NSAttributedString alloc] initWithString:@" World"]];
	[mas replaceCharactersInRange:(NSRange){ 6, 5 } withString:@"iOS18"];
	if (![[mas string] isEqualToString:@"Hello iOS18"]) return -64;

	/* NSNumberFormatter / NSLocale / NSTimeZone */
	NSNumberFormatter *nf = [[NSNumberFormatter alloc] init];
	[nf setNumberStyle:1]; [nf setMaximumFractionDigits:2];
	if (![[nf stringFromNumber:@3.14159] isEqualToString:@"3.14"]) return -65;
	if (![[[NSLocale currentLocale] localeIdentifier] isEqualToString:@"en_US"]) return -66;
	NSTimeZone *tz = [NSTimeZone timeZoneForSecondsFromGMT:28800];
	if (!tz || [tz secondsFromGMT] != 28800) return -67;

	/* NSOperation / NSBlockOperation dependency ordering */
	__block int order = 0;
	NSOperation *op1 = [NSBlockOperation blockOperationWithBlock:^{ order = order * 10 + 1; }];
	NSOperation *op2 = [NSBlockOperation blockOperationWithBlock:^{ order = order * 10 + 2; }];
	[op2 addDependency:op1];
	NSOperationQueue *oq = [[NSOperationQueue alloc] init];
	[oq addOperation:op2];
	[oq addOperation:op1];
	[oq waitUntilAllOperationsAreFinished];
	if (order != 12 || ![op1 isFinished] || ![op2 isFinished]) return -68;

	/* Recursive NSFileManager */
	NSFileManager *fm = [NSFileManager defaultManager];
	(void)[fm removeItemAtPath:@"/tmp/eh64_t" error:nullptr];
	if (![fm createDirectoryAtPath:@"/tmp/eh64_t/a/b" withIntermediateDirectories:YES attributes:nil error:nullptr]) return -69;
	NSData *payload = (NSData *)[@"EH64_FILE" dataUsingUTF8Encoding];
	if (![fm createFileAtPath:@"/tmp/eh64_t/a/b/f.txt" contents:payload attributes:nil]) return -70;
	if (![fm copyItemAtPath:@"/tmp/eh64_t/a/b/f.txt" toPath:@"/tmp/eh64_t/a/c.txt" error:nullptr]) return -71;
	if (![fm moveItemAtPath:@"/tmp/eh64_t/a/c.txt" toPath:@"/tmp/eh64_t/a/m.txt" error:nullptr]) return -72;
	NSArray *subs = [fm subpathsAtPath:@"/tmp/eh64_t"];
	if (!subs || [subs count] < 3) return -73;
	(void)[fm removeItemAtPath:@"/tmp/eh64_t/a/b/f.txt" error:nullptr];
	(void)[fm removeItemAtPath:@"/tmp/eh64_t/a/m.txt" error:nullptr];
	(void)[fm removeItemAtPath:@"/tmp/eh64_t/a/b" error:nullptr];
	(void)[fm removeItemAtPath:@"/tmp/eh64_t/a" error:nullptr];
	(void)[fm removeItemAtPath:@"/tmp/eh64_t" error:nullptr];

	/* CFBoolean / CFError / CFURL / CFSet */
	if (CFBooleanGetTypeID() != 21ul || !CFBooleanGetValue(kCFBooleanTrue) || CFBooleanGetValue(kCFBooleanFalse)) return -74;
	const void *cferr = CFErrorCreate(nullptr, (__bridge const void *)@"MSMDom", -533, nullptr);
	if (!cferr || CFErrorGetCode(cferr) != -533 || ![(__bridge NSString *)CFErrorGetDomain(cferr) isEqualToString:@"MSMDom"]) return -75;
	const void *cfurl = CFURLCreateWithString(nullptr, (__bridge const void *)@"http://127.0.0.1:18533/q?a=1&b=two", nullptr);
	if (!cfurl || ![(__bridge NSString *)CFURLGetString(cfurl) isEqualToString:@"http://127.0.0.1:18533/q?a=1&b=two"]) return -76;
	const void *svals[2] = { (__bridge const void *)@"k1", (__bridge const void *)@"k2" };
	const void *cfset = CFSetCreate(nullptr, svals, 2, nullptr);
	if (!cfset || CFSetGetCount(cfset) != 2 || !CFSetContainsValue(cfset, (__bridge const void *)@"k2")) return -77;

	/* URL query parsing + NSURLSessionConfiguration */
	NSURL *qu = [NSURL URLWithString:@"http://127.0.0.1:18533/q?a=1&b=two#frag"];
	if (!qu || ![[qu path] isEqualToString:@"/q"] || ![[qu query] isEqualToString:@"a=1&b=two"]) return -78;
	NSURLSessionConfiguration *cfg = [NSURLSessionConfiguration ephemeralSessionConfiguration];
	[cfg setTimeoutIntervalForRequest:5.0];
	NSURLSession *sess = [NSURLSession sessionWithConfiguration:cfg];
	if (!sess || [sess configuration] != cfg) return -79;

	/* Real AF_INET lo0 TCP HTTP/1.1 test server */
	int ls = sys_socket(2, 1, 0);
	if (ls < 0) return -80;
	int one = 1;
	(void)sys_setsockopt(ls, 0xffff, 0x0004, &one, sizeof(one));
	uint8_t sa[16]; ios18_memset(sa, 0, sizeof(sa));
	uint16_t port = 18533u;
	sa[0] = 16; sa[1] = 2; sa[2] = (uint8_t)(port >> 8); sa[3] = (uint8_t)(port & 0xffu);
	sa[4] = 127; sa[7] = 1;
	if (sys_bind(ls, sa, 16u) != 0 || sys_listen(ls, 8) != 0) { sys_close(ls); return -81; }

	struct eh_http_ctx sc; ios18_memset(&sc, 0, sizeof(sc)); sc.ls = ls;
	uint64_t tid = 0;
	if (ios18_pthread_create(&tid, nullptr, eh_http_srv, &sc) != 0) { sys_close(ls); return -82; }

	auto run_req = [&](NSString *method, NSString *u, int *out_st, id *out_body, NSHTTPURLResponse **out_resp) {
		void *sem = dispatch_semaphore_create(0);
		__block int st = -1;
		__block id bd = nil;
		__block NSHTTPURLResponse *rp = nil;
		NSMutableURLRequest *rq = [NSMutableURLRequest requestWithURL:[NSURL URLWithString:u]];
		[rq setHTTPMethod:method];
		[[sess dataTaskWithRequest:rq completionHandler:^(NSData *d, NSHTTPURLResponse *r, id e) {
			if (!e && r) { st = (int)[r statusCode]; rp = r; bd = d; }
			dispatch_semaphore_signal(sem);
		}] resume];
		dispatch_semaphore_wait(sem, ~0ull);
		if (out_st) *out_st = st;
		if (out_body) *out_body = bd;
		if (out_resp) *out_resp = rp;
	};

	int st = 0; id bd = nil; NSHTTPURLResponse *rp = nil;
	run_req(@"GET", @"http://127.0.0.1:18533/q?a=1&b=two", &st, &bd, &rp);
	if (st != 200 || !bd) { sys_close(ls); ios18_pthread_join(tid, nullptr); return -83; }
	NSDictionary *j = (NSDictionary *)[NSJSONSerialization JSONObjectWithData:(NSData *)bd options:0 error:nullptr];
	if (!j || ![j[@"query"] boolValue]) { sys_close(ls); ios18_pthread_join(tid, nullptr); return -84; }

	run_req(@"GET", @"http://127.0.0.1:18533/chunked", &st, &bd, &rp);
	if (st != 200 || !bd || [(NSData *)bd length] != 20 ||
	    ios18_memcmp([(NSData *)bd bytes], "hello chunked ios18!", 20) != 0) {
		sys_close(ls); ios18_pthread_join(tid, nullptr); return -85;
	}

	run_req(@"GET", @"http://127.0.0.1:18533/redir", &st, &bd, &rp);
	if (st != 200 || !bd || [(NSData *)bd length] != 8 ||
	    ios18_memcmp([(NSData *)bd bytes], "REDIRECT", 8) != 0) {
		sys_close(ls); ios18_pthread_join(tid, nullptr); return -86;
	}

	run_req(@"HEAD", @"http://127.0.0.1:18533/headcheck", &st, &bd, &rp);
	if (st != 200 || !rp || ![[rp valueForHTTPHeaderField:@"x-head"] isEqualToString:@"ok"]) {
		sys_close(ls); ios18_pthread_join(tid, nullptr); return -87;
	}

	run_req(@"PUT", @"http://127.0.0.1:18533/item", &st, &bd, &rp);
	if (st != 200 || !bd || ios18_memcmp([(NSData *)bd bytes], "PUT", 3) != 0) {
		sys_close(ls); ios18_pthread_join(tid, nullptr); return -88;
	}

	run_req(@"DELETE", @"http://127.0.0.1:18533/item", &st, &bd, &rp);
	if (st != 200 || !bd || ios18_memcmp([(NSData *)bd bytes], "DEL", 3) != 0) {
		sys_close(ls); ios18_pthread_join(tid, nullptr); return -89;
	}

	ios18_pthread_join(tid, nullptr);
	sys_close(ls);
	if (sc.handled != 7 || !sc.seen_query || !sc.seen_final || !sc.seen_head || !sc.seen_put || !sc.seen_del) return -90;

	con_puts("IOS18_EH64_FOUND_HTTP_OK!");
	return 0;
}

/* ==== Phase 4: CGPath/UIBezierPath/CALayer/NSLayoutConstraint/UICollectionView/UITextView/UISearchBar/UIWindowScene ==== */
@interface EHGridDelegate : NSObject {
	@public int tapped;
	@public int search_hits;
	@public NSString *last_query;
}
@end
@implementation EHGridDelegate
- (NSInteger)collectionView:(UICollectionView *)cv numberOfItemsInSection:(NSInteger)sec {
	(void)cv; (void)sec; return 4;
}
- (void)collectionView:(UICollectionView *)cv didSelectItemAtIndexPath:(id)ip {
	(void)cv; tapped = ip ? [(NSNumber *)ip intValue] : -1;
}
- (void)searchBar:(UISearchBar *)sb textDidChange:(NSString *)txt {
	(void)sb; search_hits++; last_query = txt;
}
@end

static int phase4_cg_autolayout_fb0(void) {
	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bctx = CGBitmapContextCreate(nullptr, 80, 16, 8, 80 * 4, cs, 1);
	if (!bctx) return -100;
	uint8_t c0[4] = { 16, 48, 128, 255 }, c1[4] = { 240, 120, 32, 255 };
	CGContextDrawLinearGradientH(bctx, (CGRect){ { 0, 0 }, { 80, 16 } }, c0, c1);
	CGContextSetRGBFillColor(bctx, 0.2, 0.9, 0.4, 0.8);
	CGContextFillEllipseInRect(bctx, (CGRect){ { 4, 2 }, { 20, 12 } });

	UIBezierPath *bp = [UIBezierPath bezierPathWithRoundedRect:(CGRect){ { 28, 2 }, { 40, 12 } } cornerRadius:3.0];
	CGRect bb = [bp bounds];
	if (bb.origin.x < 27.9 || bb.size.width < 39.9) return -101;
	CGContextSetRGBFillColor(bctx, 1.0, 0.9, 0.2, 0.7);
	[bp fillInContext:bctx];
	CGContextSetRGBStrokeColor(bctx, 1.0, 1.0, 1.0, 1.0);
	[bp strokeInContext:bctx];

	void *spr = CGBitmapContextCreate(nullptr, 8, 8, 8, 32, cs, 1);
	CGContextSetRGBFillColor(spr, 1.0, 0.1, 0.3, 0.6);
	CGContextFillRect(spr, (CGRect){ { 0, 0 }, { 8, 8 } });
	void *simg = CGBitmapContextCreateImage(spr);
	CGContextDrawImage(bctx, (CGRect){ { 68, 4 }, { 8, 8 } }, simg);
	CGImageRelease(simg);
	CGContextRelease(spr);

	void *cgImg = CGBitmapContextCreateImage(bctx);
	UIImage *uimg = [UIImage imageWithCGImage:cgImg];
	CGImageRelease(cgImg);
	CGContextRelease(bctx);
	CGColorSpaceRelease(cs);
	if (!uimg || [uimg width] != 80 || [uimg height] != 16) return -102;

	/* CALayer / CABasicAnimation / CATransaction */
	UIView *root = [[UIView alloc] init];
	[root setFrame:(CGRect){ { 0, 0 }, { 240, 16 } }];
	CALayer *rl = [root layer];
	CALayer *subl = [[CALayer alloc] init];
	[subl setOpacity:0.75]; [subl setMasksToBounds:YES];
	[rl addSublayer:subl];
	if ([[rl sublayers] count] != 1 || [subl opacity] != 0.75 || ![subl masksToBounds]) return -103;
	CABasicAnimation *anim = [CABasicAnimation animationWithKeyPath:@"opacity"];
	[anim setFromValue:0.0]; [anim setToValue:1.0]; [anim setDuration:0.5];
	double mid = [anim valueAtProgress:0.5];
	if (mid < 0.49 || mid > 0.51) return -104;
	__block int tx_done = 0;
	[CATransaction begin];
	[CATransaction setAnimationDuration:0.25];
	[CATransaction setCompletionBlock:^{ tx_done = 1; }];
	[CATransaction commit];
	if (!tx_done) return -105;

	/* NSLayoutConstraint 2-pass linear solver */
	UIView *left = [[UIView alloc] init];
	UIView *right = [[UIView alloc] init];
	[NSLayoutConstraint activateConstraints:@[
		[NSLayoutConstraint constraintWithItem:left  attribute:1 relatedBy:0 toItem:root attribute:1 multiplier:1.0 constant:4.0],
		[NSLayoutConstraint constraintWithItem:left  attribute:3 relatedBy:0 toItem:root attribute:3 multiplier:1.0 constant:2.0],
		[NSLayoutConstraint constraintWithItem:left  attribute:7 relatedBy:0 toItem:nil  attribute:0 multiplier:1.0 constant:60.0],
		[NSLayoutConstraint constraintWithItem:left  attribute:8 relatedBy:0 toItem:nil  attribute:0 multiplier:1.0 constant:12.0],
		[NSLayoutConstraint constraintWithItem:right attribute:1 relatedBy:0 toItem:left attribute:2 multiplier:1.0 constant:8.0],
		[NSLayoutConstraint constraintWithItem:right attribute:3 relatedBy:0 toItem:root attribute:3 multiplier:1.0 constant:0.0],
		[NSLayoutConstraint constraintWithItem:right attribute:7 relatedBy:0 toItem:nil  attribute:0 multiplier:1.0 constant:80.0],
		[NSLayoutConstraint constraintWithItem:right attribute:8 relatedBy:0 toItem:nil  attribute:0 multiplier:1.0 constant:16.0],
	]];
	CGRect rf = [right frame];
	if (rf.origin.x != 72.0 || rf.size.width != 80.0 || rf.size.height != 16.0) return -106;

	/* UICollectionView + FlowLayout */
	EHGridDelegate *del = [[EHGridDelegate alloc] init];
	del->tapped = -1; del->search_hits = 0;
	UICollectionViewFlowLayout *fl = [[UICollectionViewFlowLayout alloc] init];
	[fl setItemSize:(CGSize){ 13.0, 12.0 }]; [fl setMinimumInteritemSpacing:2.0]; [fl setMinimumLineSpacing:2.0];
	UICollectionView *cv = [[UICollectionView alloc] initWithFrame:(CGRect){ { 4, 2 }, { 60, 12 } } collectionViewLayout:fl];
	[cv setDataSource:del]; [cv setDelegate:del];
	if ([cv numberOfItems] != 4) return -107;
	if (![cv handleTapAtX:22 y:6] || del->tapped != 1) return -108;

	/* UITextView + UISearchBar + UIWindowScene */
	UITextView *tv = [[UITextView alloc] init];
	[tv setFrame:(CGRect){ { 156, 0 }, { 80, 16 } }];
	[tv setText:@"iOS18"];
	if (![[tv text] isEqualToString:@"iOS18"]) return -109;
	UISearchBar *sb = [[UISearchBar alloc] init];
	[sb setDelegate:del]; [sb setText:@"msm"];
	if (del->search_hits != 1 || ![[sb text] isEqualToString:@"msm"]) return -110;
	UISceneSession *ss = [UISceneSession sessionWithRole:@"UIWindowSceneSessionRoleApplication"];
	UIWindowScene *ws = [[UIWindowScene alloc] initWithSession:ss];
	UIWindow *win = [[UIWindow alloc] init];
	[ws addWindow:win]; [ws activate];
	if ([ws activationState] != 0 || [[ws windows] count] != 1) return -111;

	/* Composite render onto ST7789 /dev/fb0 shadow y=240..255 */
	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:rf]; [iv setImage:uimg];
	[root addSubview:cv]; [root addSubview:iv]; [root addSubview:tv];

	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[root drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -112;

	con_puts("IOS18_EH64_CG_AUTOLAYOUT_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_isa_crypto_stream()) != 0) { sys_close(g_con); return 0x40 + (-rc & 0x3f); }
	if ((rc = phase2_objc_try_fwd()) != 0)      { sys_close(g_con); return 0x80 + (-rc & 0x3f); }
	if ((rc = phase3_found_http()) != 0)        { sys_close(g_con); return 0xc0 + (-rc & 0x1f); }
	if ((rc = phase4_cg_autolayout_fb0()) != 0) { sys_close(g_con); return 0xe0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
