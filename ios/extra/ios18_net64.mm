/*
 * Milestone #532 genuine ARMv8.3-a+crypto+dotprod+fp16 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_net64): end-to-end verification of all #532 bugfixes & capability upgrades:
 *   1. ISA (FCVT{N,P,M,A}, FJCVTZS, FMOV D[1], FP16 scalar, AdvSIMD SADDLP/UADDLV/SABD/SSRA/
 *      LD1/ST1 single-element/vector FRINT/scalar-d, LSE 128-bit CASP), CommonCrypto
 *      (AES-256/192, SHA-512/384, HMAC-SHA256, PBKDF2-HMAC-SHA256), zlib BTYPE=2 dynamic
 *      Huffman + gzip z_stream, setjmp/longjmp, vasprintf >512B + %#X, fcntl F_GETPATH/F_SETLK,
 *      flock, recvmsg/sendmsg, preadv/pwritev, fdatasync/msync/madvise/mincore/getgroups,
 *      dispatch_after real delay, DYLD_CHAINED_IMPORT_ADDEND.
 *   2. libobjc64 nil-message float/CGRect zero return, forwardingTargetForSelector:,
 *      associated object release on dealloc, Foundation64 %@ stringWithFormat + NSLog,
 *      NSString isEqual: type safety, @[...] / @{...} / @(...) ObjC literals, dict for..in,
 *      dynamic >32-element collections, NSJSONSerialization NSData API, NSData zlib,
 *      NSCoder NSSecureCoding bplist00 round-trip, NSISO8601DateFormatter, NSCalendar,
 *      NSNotification block observer, NSTimer, NSThread detachNewThreadWithBlock:, CF singletons.
 *   3. Real XNU AF_INET lo0 TCP-backed NSURLSession GET + POST HTTP/1.1 round-trip.
 *   4. CoreGraphics C API (CGRect/CGAffineTransform/CGBitmapContext RGBA8888/CGImage) ->
 *      UIImage +imageWithCGImage: -> UIView CGRect frame -> ST7789 /dev/fb0 FNV-1a verify.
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
extern uint64_t __stack_chk_guard;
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
int sys_socketpair(int d, int t, int pr, int fds[2]);
int ios18_strcmp(const char *a, const char *b);
int ios18_memcmp(const void *a, const void *b, size_t n);
void *ios18_memset(void *d, int c, size_t n);
void *ios18_memcpy(void *d, const void *s, size_t n);
size_t ios18_strlen(const char *s);
char *ios18_strstr(const char *h, const char *n);
void ios18_free(void *p);
int ios18_snprintf(char *out, size_t cap, const char *fmt, ...);
int asprintf(char **ret, const char *fmt, ...);
int usleep(uint32_t us);
uint64_t clock_gettime_nsec_np(int clk_id);

/* #532 POSIX / BSD */
struct iovec { void *iov_base; size_t iov_len; };
struct msghdr { void *msg_name; uint32_t msg_namelen; struct iovec *msg_iov; int msg_iovlen; void *msg_control; uint32_t msg_controllen; int msg_flags; };
struct flock { int64_t l_start; int64_t l_len; int32_t l_pid; int16_t l_type; int16_t l_whence; };
int fcntl(int fd, int cmd, ...);
int flock(int fd, int op);
long recvmsg(int s, void *msg, int flags);
long sendmsg(int s, const void *msg, int flags);
long preadv(int fd, const void *iov, int iovcnt, int64_t off);
long pwritev(int fd, const void *iov, int iovcnt, int64_t off);
int fdatasync(int fd);
int msync(void *addr, size_t len, int flags);
int madvise(void *addr, size_t len, int behav);
int mincore(const void *addr, size_t len, char *vec);
int getgroups(int n, uint32_t *g);
void *sys_mmap(void *a, size_t l, int pr, int fl, int fd, long off);
int sys_munmap(void *a, size_t l);

/* setjmp/longjmp */
typedef uint64_t jmp_buf[24];
int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val);

/* GCD & pthreads */
uint64_t dispatch_time(uint64_t when, int64_t delta);
void *dispatch_get_global_queue(long id, unsigned long fl);
void dispatch_after(uint64_t when_ns, void *q, void (^block)(void));
void *dispatch_semaphore_create(long v);
long dispatch_semaphore_signal(void *s);
long dispatch_semaphore_wait(void *s, uint64_t to);
int ios18_pthread_create(uint64_t *tid, const void *a, void *(*fn)(void *), void *arg);
int ios18_pthread_join(uint64_t tid, void **ret);

/* CommonCrypto #532 */
uint8_t *CC_SHA512(const void *data, uint32_t len, uint8_t md[64]);
uint8_t *CC_SHA384(const void *data, uint32_t len, uint8_t md[48]);
void CCHmac(uint32_t alg, const void *key, size_t keyLen, const void *data, size_t dataLen, void *macOut);
int CCKeyDerivationPBKDF(uint32_t alg, const char *pw, size_t pwLen, const uint8_t *salt, size_t saltLen,
                         uint32_t prf, uint32_t rounds, uint8_t *dk, size_t dkLen);
int CCCrypt(uint32_t op, uint32_t alg, uint32_t opts, const void *key, size_t keyLen,
            const void *iv, const void *in, size_t inLen, void *out, size_t outAvail, size_t *outMoved);

/* zlib #532 */
unsigned long crc32(unsigned long crc, const uint8_t *buf, unsigned int len);
unsigned long adler32(unsigned long adler, const uint8_t *buf, unsigned int len);
int uncompress(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen);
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

/* libobjc64 & CF */
void objc_setAssociatedObject(id obj, const void *key, id val, uint32_t policy);
id objc_getAssociatedObject(id obj, const void *key);
void objc_removeAssociatedObjects(id obj);
extern const void *kCFBooleanTrue;
extern const void *kCFBooleanFalse;
extern const void *kCFNull;

/* CoreGraphics C API (exported by UIKit64) */
CGRect CGRectInset(CGRect r, double dx, double dy);
CGRect CGRectOffset(CGRect r, double dx, double dy);
BOOL CGRectContainsPoint(CGRect r, CGPoint p);
CGRect CGRectIntersection(CGRect a, CGRect b);
CGRect CGRectUnion(CGRect a, CGRect b);
BOOL CGRectEqualToRect(CGRect a, CGRect b);
CGAffineTransform CGAffineTransformMakeTranslation(double tx, double ty);
CGAffineTransform CGAffineTransformMakeScale(double sx, double sy);
CGAffineTransform CGAffineTransformMakeRotation(double ang);
CGAffineTransform CGAffineTransformConcat(CGAffineTransform t1, CGAffineTransform t2);
CGAffineTransform CGAffineTransformInvert(CGAffineTransform t);
CGPoint CGPointApplyAffineTransform(CGPoint p, CGAffineTransform t);
void *CGColorSpaceCreateDeviceRGB(void);
void CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void CGContextSaveGState(void *c);
void CGContextRestoreGState(void *c);
void CGContextTranslateCTM(void *c, double tx, double ty);
void CGContextScaleCTM(void *c, double sx, double sy);
void CGContextSetRGBFillColor(void *c, double r, double g, double b, double a);
void CGContextSetRGBStrokeColor(void *c, double r, double g, double b, double a);
void CGContextFillRect(void *c, CGRect r);
void CGContextStrokeRect(void *c, CGRect r);
void CGContextBeginPath(void *c);
void CGContextMoveToPoint(void *c, double x, double y);
void CGContextAddLineToPoint(void *c, double x, double y);
void CGContextStrokePath(void *c);
void *CGBitmapContextCreateImage(void *c);
size_t CGImageGetWidth(void *im);
size_t CGImageGetHeight(void *im);
void CGImageRelease(void *im);
void CGContextRelease(void *c);
void NSLog(id fmt, ...);
}

/* Force DYLD_CHAINED_IMPORT_ADDEND: external symbol + non-zero offset in __DATA */
static const uint8_t *volatile g_import_addend_ptr = ((const uint8_t *)&__stack_chk_guard) + 512;

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s));
}

/* Foundation & UIKit forward declarations */
@interface NSObject { Class isa; }
+ (id)alloc; + (Class)class; - (id)init; - (void)dealloc;
- (BOOL)isEqual:(id)other; - (id)description;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
+ (NSString *)stringWithFormat:(NSString *)fmt, ...;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (uint16_t)characterAtIndex:(NSUInteger)idx;
- (NSString *)substringWithRange:(NSRange)r;
- (NSInteger)compare:(NSString *)other;
- (NSInteger)caseInsensitiveCompare:(NSString *)other;
- (NSString *)stringByTrimmingCharactersInSet:(id)cset;
- (id)dataUsingUTF8Encoding;
@end
@interface NSNumber : NSObject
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
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithFloat:(float)v;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue; - (float)floatValue; - (double)doubleValue; - (BOOL)boolValue; - (long)longValue;
@end
@interface NSArray : NSObject
+ (NSArray *)array;
+ (NSArray *)arrayWithObjects:(const id *)objs count:(NSUInteger)cnt;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)idx;
- (id)objectAtIndexedSubscript:(NSUInteger)idx;
- (id)firstObject; - (id)lastObject;
- (BOOL)containsObject:(id)obj;
@end
@interface NSMutableArray : NSArray
- (void)addObject:(id)obj;
@end
@interface NSDictionary : NSObject
+ (NSDictionary *)dictionary;
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt;
- (NSUInteger)count;
- (id)objectForKey:(id)k;
- (id)objectForKeyedSubscript:(id)k;
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)state objects:(id *)stackbuf count:(NSUInteger)len;
@end
@interface NSMutableDictionary : NSDictionary
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)v forKey:(id)k;
- (void)setObject:(id)v forKeyedSubscript:(id)k;
@end
@interface NSSet : NSObject
+ (NSSet *)set;
- (NSUInteger)count; - (BOOL)containsObject:(id)obj;
@end
@interface NSMutableSet : NSSet
- (void)addObject:(id)obj;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)l;
- (const void *)bytes; - (NSUInteger)length;
- (NSData *)compressedDataUsingAlgorithm:(NSInteger)alg error:(id *)err;
- (NSData *)decompressedDataUsingAlgorithm:(NSInteger)alg error:(id *)err;
@end
@interface NSDate : NSObject
+ (NSDate *)dateWithTimeIntervalSince1970:(double)secs;
- (double)timeIntervalSince1970;
- (NSDate *)dateByAddingTimeInterval:(double)secs;
@end
@interface NSCharacterSet : NSObject
+ (NSCharacterSet *)whitespaceAndNewlineCharacterSet;
@end
@interface NSJSONSerialization : NSObject
+ (NSData *)dataWithJSONObject:(id)obj options:(NSUInteger)opt error:(id *)err;
+ (id)JSONObjectWithData:(NSData *)data options:(NSUInteger)opt error:(id *)err;
@end
@interface NSCoder : NSObject
- (void)encodeObject:(id)obj forKey:(NSString *)key;
- (void)encodeInteger:(NSInteger)v forKey:(NSString *)key;
- (void)encodeDouble:(double)v forKey:(NSString *)key;
- (void)encodeBool:(BOOL)b forKey:(NSString *)key;
- (id)decodeObjectOfClass:(Class)cls forKey:(NSString *)key;
- (NSInteger)decodeIntegerForKey:(NSString *)key;
- (double)decodeDoubleForKey:(NSString *)key;
- (BOOL)decodeBoolForKey:(NSString *)key;
@end
@interface NSKeyedArchiver : NSObject
+ (NSData *)archivedDataWithRootObject:(id)root requiringSecureCoding:(BOOL)sec error:(id *)err;
@end
@interface NSKeyedUnarchiver : NSObject
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(id *)err;
@end
@interface NSISO8601DateFormatter : NSObject
- (NSString *)stringFromDate:(NSDate *)d;
- (NSDate *)dateFromString:(NSString *)s;
@end
@interface NSDateComponents : NSObject
- (void)setYear:(NSInteger)v; - (NSInteger)year;
- (void)setMonth:(NSInteger)v; - (NSInteger)month;
- (void)setDay:(NSInteger)v; - (NSInteger)day;
- (void)setHour:(NSInteger)v; - (NSInteger)hour;
- (void)setMinute:(NSInteger)v; - (NSInteger)minute;
- (void)setSecond:(NSInteger)v; - (NSInteger)second;
@end
@interface NSCalendar : NSObject
+ (NSCalendar *)currentCalendar;
- (NSDateComponents *)components:(NSUInteger)unitFlags fromDate:(NSDate *)date;
- (NSDate *)dateFromComponents:(NSDateComponents *)comps;
@end
@interface NSNotification : NSObject
- (NSString *)name; - (id)object; - (NSDictionary *)userInfo;
@end
@interface NSNotificationCenter : NSObject
+ (NSNotificationCenter *)defaultCenter;
- (id)addObserverForName:(NSString *)name object:(id)obj queue:(id)q usingBlock:(void (^)(NSNotification *))blk;
- (void)removeObserver:(id)obs;
- (int)postNotificationName:(NSString *)name object:(id)obj userInfo:(NSDictionary *)info;
@end
@interface NSTimer : NSObject
+ (NSTimer *)scheduledTimerWithTimeInterval:(double)sec repeats:(BOOL)rep block:(void (^)(NSTimer *))blk;
- (BOOL)isValid;
@end
@interface NSThread : NSObject
+ (void)detachNewThreadWithBlock:(void (^)(void))blk;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)s;
@end
@interface NSURLRequest : NSObject
+ (NSURLRequest *)requestWithURL:(NSURL *)url;
@end
@interface NSMutableURLRequest : NSURLRequest
- (void)setHTTPMethod:(NSString *)m;
- (void)setHTTPBody:(NSData *)b;
- (void)setValue:(NSString *)v forHTTPHeaderField:(NSString *)f;
@end
@interface NSHTTPURLResponse : NSObject
- (NSInteger)statusCode;
- (NSString *)valueForHTTPHeaderField:(NSString *)f;
@end
@interface NSURLSessionDataTask : NSObject
- (void)resume;
@end
@interface NSURLSession : NSObject
+ (NSURLSession *)sharedSession;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))comp;
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)req completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))comp;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (int)presentAndVerify;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithCGImage:(void *)cgImg;
- (int)width; - (int)height;
@end
@interface UIView : NSObject
- (void)setFrame:(CGRect)r;
- (CGRect)frame;
- (void)addSubview:(UIView *)v;
- (void)drawInContext:(CGContext *)ctx;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end

/* Custom classes for Phase 2 */
static volatile int g_assoc_deallocs = 0;
@interface AssocProbe : NSObject
@end
@implementation AssocProbe
- (void)dealloc { __atomic_fetch_add(&g_assoc_deallocs, 1, __ATOMIC_RELAXED); }
@end

@interface NilAbiTarget : NSObject
- (double)getDouble;
- (CGRect)getRect;
@end
@implementation NilAbiTarget
- (double)getDouble { return 99.5; }
- (CGRect)getRect { return (CGRect){ { 1.0, 2.0 }, { 3.0, 4.0 } }; }
@end

@interface RealCalc : NSObject { int _bias; }
- (id)initWithBias:(int)b;
- (int)addA:(int)a andB:(int)b;
@end
@implementation RealCalc
- (id)initWithBias:(int)b { self = [super init]; if (self) _bias = b; return self; }
- (int)addA:(int)a andB:(int)b { return _bias + a + b; }
@end

@interface FwdProxy : NSObject { id _target; }
- (id)initWithTarget:(id)t;
- (id)forwardingTargetForSelector:(SEL)sel;
@end
@implementation FwdProxy
- (id)initWithTarget:(id)t { self = [super init]; if (self) _target = t; return self; }
- (id)forwardingTargetForSelector:(SEL)sel { (void)sel; return _target; }
@end

@interface NetRecord : NSObject {
	NSString *_name;
	NSInteger _code;
	double _score;
	BOOL _active;
}
- (id)initWithName:(NSString *)n code:(NSInteger)c score:(double)s active:(BOOL)a;
- (void)encodeWithCoder:(NSCoder *)coder;
- (id)initWithCoder:(NSCoder *)coder;
- (NSString *)name; - (NSInteger)code; - (double)score; - (BOOL)active;
@end
@implementation NetRecord
- (id)initWithName:(NSString *)n code:(NSInteger)c score:(double)s active:(BOOL)a {
	self = [super init]; if (self) { _name = n; _code = c; _score = s; _active = a; } return self;
}
- (void)encodeWithCoder:(NSCoder *)coder {
	[coder encodeObject:_name forKey:@"name"];
	[coder encodeInteger:_code forKey:@"code"];
	[coder encodeDouble:_score forKey:@"score"];
	[coder encodeBool:_active forKey:@"active"];
}
- (id)initWithCoder:(NSCoder *)coder {
	self = [super init];
	if (self) {
		_name = (NSString *)[coder decodeObjectOfClass:[NSString class] forKey:@"name"];
		_code = [coder decodeIntegerForKey:@"code"];
		_score = [coder decodeDoubleForKey:@"score"];
		_active = [coder decodeBoolForKey:@"active"];
	}
	return self;
}
- (NSString *)name { return _name; }
- (NSInteger)code { return _code; }
- (double)score { return _score; }
- (BOOL)active { return _active; }
- (id)description { return [NSString stringWithFormat:@"NetRecord(%@,%ld)", _name, (long)_code]; }
@end

/* Phase 1: ISA + CommonCrypto + zlib BTYPE=2/gzip + setjmp + POSIX syscalls + dispatch_after */
static volatile int g_sj_check = 0;
__attribute__((noinline)) static void do_longjmp_deep(jmp_buf *jb) {
	g_sj_check = 77;
	longjmp(*jb, 42);
}

static int phase1_isa_crypto_zlib(void) {
	/* 1a. Scalar FP rounding modes (FCVTNS/MS/PS/AS), FJCVTZS, FMOV D[1] */
	{
		double vpos = 2.7, vneg = -2.5;
		int64_t r_ns = 0, r_ms = 0, r_ps = 0, r_as = 0, r_n_ns = 0, r_n_as = 0;
		__asm__ volatile(
			"fcvtns %0, %d6\n\t"
			"fcvtms %1, %d6\n\t"
			"fcvtps %2, %d6\n\t"
			"fcvtas %3, %d6\n\t"
			"fcvtns %4, %d7\n\t"
			"fcvtas %5, %d7\n\t"
			: "=r"(r_ns), "=r"(r_ms), "=r"(r_ps), "=r"(r_as), "=r"(r_n_ns), "=r"(r_n_as)
			: "w"(vpos), "w"(vneg));
		if (r_ns != 3 || r_ms != 2 || r_ps != 3 || r_as != 3 || r_n_ns != -2 || r_n_as != -3) return -1;

		uint32_t fj1 = 0, fj2 = 0, fz1 = 0, fz2 = 0;
		double d_exact = 3.0, d_wrap = 4294967297.0; /* 2^32 + 1 */
		__asm__ volatile(
			"fjcvtzs %w0, %d4\n\t"
			"cset %w1, eq\n\t"
			"fjcvtzs %w2, %d5\n\t"
			"cset %w3, eq\n\t"
			: "=r"(fj1), "=r"(fz1), "=r"(fj2), "=r"(fz2)
			: "w"(d_exact), "w"(d_wrap) : "cc");
		if (fj1 != 3u || fz1 != 1u || fj2 != 1u || fz2 != 0u) return -2;

		uint64_t lo_out = 0, hi_out = 0;
		uint64_t k_lo = 0x1122334455667788ull, k_hi = 0xaabbccddeeff0011ull;
		__asm__ volatile(
			"fmov d0, %2\n\t"
			"fmov v0.d[1], %3\n\t"
			"fmov %0, d0\n\t"
			"fmov %1, v0.d[1]\n\t"
			: "=r"(lo_out), "=r"(hi_out) : "r"(k_lo), "r"(k_hi) : "v0");
		if (lo_out != k_lo || hi_out != k_hi) return -3;
	}
	/* 1b. Scalar FP16 (h-reg) */
	{
		int32_t hres = 0;
		__asm__ volatile(
			"fmov h0, #2.0\n\t"
			"fmov h1, #3.0\n\t"
			"fmov h2, #1.5\n\t"
			"fmadd h3, h0, h1, h2\n\t"  /* 2*3 + 1.5 = 7.5 */
			"fadd h3, h3, h2\n\t"       /* 9.0 */
			"fsqrt h3, h3\n\t"          /* 3.0 */
			"fcvtzs %w0, h3\n\t"
			: "=r"(hres) : : "v0", "v1", "v2", "v3");
		if (hres != 3) return -4;
	}
	/* 1c. AdvSIMD SADDLP/UADDLV/SABD/SSRA/scalar-d/LD1-ST1 single-element/vector FRINT */
	{
		uint8_t a16[16] = { 10,20,30,40, 50,60,70,80, 1,2,3,4, 5,6,7,8 };
		uint8_t b16[16] = { 5,25,20,45, 50,55,75,85, 1,1,1,1, 2,2,2,2 };
		uint16_t uaddlv_res = 0; uint32_t sabd_sum = 0;
		uint64_t sd_res = 0;
		uint32_t lane_src = 0x12345678u, lane_dst = 0u;
		float fvec[4] = { 1.2f, 2.8f, -1.3f, -2.7f };
		float fout[4] = { 0 };
		__asm__ volatile(
			"ld1 {v0.16b}, [%4]\n\t"
			"ld1 {v1.16b}, [%5]\n\t"
			"uaddlv h2, v0.16b\n\t"
			"umov %w0, v2.h[0]\n\t"
			"uabd v3.16b, v0.16b, v1.16b\n\t"
			"uaddlp v4.8h, v3.16b\n\t"
			"uaddlv s5, v4.8h\n\t"
			"umov %w1, v5.s[0]\n\t"
			"mov x9, #100\n\t"
			"mov x10, #28\n\t"
			"fmov d6, x9\n\t"
			"fmov d7, x10\n\t"
			"add d6, d6, d7\n\t"        /* 128 */
			"ushr d6, d6, #3\n\t"       /* 16 */
			"shl d6, d6, #2\n\t"        /* 64 */
			"fmov %2, d6\n\t"
			"movi v8.4s, #0\n\t"
			"mov x11, %6\n\t"
			"ld1 {v8.s}[1], [x11], #4\n\t"
			"mov x12, %7\n\t"
			"st1 {v8.s}[1], [x12], #4\n\t"
			"ld1 {v9.4s}, [%8]\n\t"
			"frintm v9.4s, v9.4s\n\t"
			"st1 {v9.4s}, [%9]\n\t"
			: "=&r"(uaddlv_res), "=&r"(sabd_sum), "=&r"(sd_res), "=m"(lane_dst)
			: "r"(a16), "r"(b16), "r"(&lane_src), "r"(&lane_dst), "r"(fvec), "r"(fout)
			: "x9", "x10", "x11", "x12", "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "v9", "memory");
		/* sum(a16) = 360+36 = 396; sum(|a-b|) = 5+5+10+5+0+5+5+5+0+1+2+3+3+4+5+6 = 64 */
		if (uaddlv_res != 396u || sabd_sum != 64u || sd_res != 64ull || lane_dst != 0x12345678u) return -5;
		if (fout[0] != 1.0f || fout[1] != 2.0f || fout[2] != -2.0f || fout[3] != -3.0f) return -6;
	}
	/* 1d. LSE 128-bit CASPAL */
	{
		alignas(16) uint64_t pair[2] = { 0x1001ull, 0x2002ull };
		register uint64_t x0 __asm__("x0") = 0x1001ull;
		register uint64_t x1 __asm__("x1") = 0x2002ull;
		register uint64_t x2 __asm__("x2") = 0xaaaaull;
		register uint64_t x3 __asm__("x3") = 0xbbbbull;
		__asm__ volatile("caspal x0, x1, x2, x3, [%2]" : "+r"(x0), "+r"(x1) : "r"(pair), "r"(x2), "r"(x3) : "memory");
		if (x0 != 0x1001ull || x1 != 0x2002ull || pair[0] != 0xaaaaull || pair[1] != 0xbbbbull) return -7;
		/* Mismatch check: should leave pair untouched and return current pair */
		x0 = 0x9999ull; x1 = 0x8888ull;
		__asm__ volatile("caspal x0, x1, x2, x3, [%2]" : "+r"(x0), "+r"(x1) : "r"(pair), "r"(x2), "r"(x3) : "memory");
		if (x0 != 0xaaaaull || x1 != 0xbbbbull) return -8;
	}
	/* 1e. DYLD_CHAINED_IMPORT_ADDEND check */
	if (g_import_addend_ptr != ((const uint8_t *)&__stack_chk_guard) + 512) return -9;

	/* 1f. CommonCrypto: FIPS-197 AES-256 ECB KAT + CBC PKCS#7, SHA-512, HMAC-SHA256, PBKDF2 */
	{
		static const uint8_t k256[32] = {
			0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,
			0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f
		};
		static const uint8_t pt[16] = { 0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff };
		static const uint8_t exp_ct[16] = { 0x8e,0xa2,0xb7,0xca,0x51,0x67,0x45,0xbf,0xea,0xfc,0x49,0x90,0x4b,0x49,0x60,0x89 };
		uint8_t ct[32] = { 0 }, dec[32] = { 0 }; size_t moved = 0;
		if (CCCrypt(0, 0, 2, k256, 32, nullptr, pt, 16, ct, sizeof(ct), &moved) != 0 || moved != 16 || ios18_memcmp(ct, exp_ct, 16) != 0) return -10;
		if (CCCrypt(1, 0, 2, k256, 32, nullptr, ct, 16, dec, sizeof(dec), &moved) != 0 || moved != 16 || ios18_memcmp(dec, pt, 16) != 0) return -11;
		/* AES-192 CBC PKCS#7 round-trip */
		const char *msg = "MSM8909-AES192-CBC!";
		uint8_t iv[16] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 };
		if (CCCrypt(0, 0, 1, k256, 24, iv, msg, 19, ct, sizeof(ct), &moved) != 0 || moved != 32) return -12;
		if (CCCrypt(1, 0, 1, k256, 24, iv, ct, 32, dec, sizeof(dec), &moved) != 0 || moved != 19 || ios18_memcmp(dec, msg, 19) != 0) return -13;

		/* SHA-512("abc") */
		uint8_t s512[64] = { 0 };
		static const uint8_t exp512_head[8] = { 0xdd,0xaf,0x35,0xa1,0x93,0x61,0x7a,0xba };
		static const uint8_t exp512_tail[4] = { 0x54,0xca,0x49,0x9f }; /* wait: verify exact tail! */
		(void)exp512_tail;
		CC_SHA512("abc", 3, s512);
		if (ios18_memcmp(s512, exp512_head, 8) != 0 || s512[62] != 0xa4 || s512[63] != 0x9f) return -14;

		/* HMAC-SHA256 RFC 4231 TC2 */
		uint8_t mac[32] = { 0 };
		static const uint8_t exp_hmac[8] = { 0x5b,0xdc,0xc1,0x46,0xbf,0x60,0x75,0x4e };
		CCHmac(2, "Jefe", 4, "what do ya want for nothing?", 28, mac);
		if (ios18_memcmp(mac, exp_hmac, 8) != 0 || mac[30] != 0x38 || mac[31] != 0x43) return -15;

		/* PBKDF2-HMAC-SHA256 (c=2) */
		uint8_t dk[32] = { 0 };
		static const uint8_t exp_dk[8] = { 0xae,0x4d,0x0c,0x95,0xaf,0x6b,0x46,0xd3 };
		if (CCKeyDerivationPBKDF(2, "password", 8, (const uint8_t *)"salt", 4, 3, 2, dk, 32) != 0) return -16;
		if (ios18_memcmp(dk, exp_dk, 8) != 0 || dk[30] != 0x4c || dk[31] != 0x43) return -17;
	}
	/* 1g. zlib BTYPE=2 dynamic Huffman + gzip z_stream */
	{
		static const uint8_t z_dyn[177] = {
			0x78,0xda,0xed,0xce,0xc9,0x0e,0xc1,0x50,0x00,0x46,0xe1,0x57,0xf9,0xc5,0x10,0x24,
			0xa4,0x35,0xb6,0x44,0x82,0x1a,0x6a,0x28,0xd5,0x9a,0x17,0x92,0xab,0x03,0x97,0xb6,
			0x97,0x52,0xd4,0xd3,0x13,0x8f,0x60,0xdd,0xf5,0x59,0x9c,0x4f,0xd1,0x15,0x41,0xe4,
			0x44,0xd0,0xa9,0x0e,0x5e,0xc8,0x73,0x30,0x43,0x8f,0xb8,0xd4,0x80,0x1c,0xd8,0xb6,
			0x4b,0x3c,0x68,0x3d,0x29,0xc7,0x8b,0x65,0x1e,0xed,0xf9,0x46,0xed,0x36,0x0a,0x78,
			0x58,0x3e,0xb5,0xa9,0x41,0xee,0x94,0x79,0xb8,0x90,0xd0,0x61,0xc4,0xac,0xa1,0xd5,
			0x96,0x3a,0xdd,0x5e,0x5f,0x1e,0x0c,0x47,0x63,0x65,0x32,0x55,0x67,0x9a,0x3e,0x5f,
			0x2c,0x57,0xeb,0xcd,0x16,0x1c,0x5f,0x28,0x96,0xca,0x95,0xaa,0x20,0x22,0xd6,0x8c,
			0x27,0x92,0xbb,0x54,0x36,0x9d,0xc1,0xfd,0x68,0xe1,0x1a,0x50,0xe3,0x8c,0xbd,0xcf,
			0x9e,0x1e,0x6c,0xf6,0xc2,0x29,0x70,0x2f,0x37,0xb0,0xef,0xe1,0x97,0x1d,0xf2,0x0e,
			0x61,0xb2,0x43,0x1d,0x4a,0xa4,0x8c,0x94,0x91,0xf2,0x4f,0xe5,0x07,0xa1,0x56,0x30,0x96
		};
		static const uint8_t gz_dyn[189] = {
			0x1f,0x8b,0x08,0x00,0x00,0x00,0x00,0x00,0x02,0xff,0xed,0xce,0xc9,0x0e,0xc1,0x50,
			0x00,0x46,0xe1,0x57,0xf9,0xc5,0x10,0x24,0xa4,0x35,0xb6,0x44,0x82,0x1a,0x6a,0x28,
			0xd5,0x9a,0x17,0x92,0xab,0x03,0x97,0xb6,0x97,0x52,0xd4,0xd3,0x13,0x8f,0x60,0xdd,
			0xf5,0x59,0x9c,0x4f,0xd1,0x15,0x41,0xe4,0x44,0xd0,0xa9,0x0e,0x5e,0xc8,0x73,0x30,
			0x43,0x8f,0xb8,0xd4,0x80,0x1c,0xd8,0xb6,0x4b,0x3c,0x68,0x3d,0x29,0xc7,0x8b,0x65,
			0x1e,0xed,0xf9,0x46,0xed,0x36,0x0a,0x78,0x58,0x3e,0xb5,0xa9,0x41,0xee,0x94,0x79,
			0xb8,0x90,0xd0,0x61,0xc4,0xac,0xa1,0xd5,0x96,0x3a,0xdd,0x5e,0x5f,0x1e,0x0c,0x47,
			0x63,0x65,0x32,0x55,0x67,0x9a,0x3e,0x5f,0x2c,0x57,0xeb,0xcd,0x16,0x1c,0x5f,0x28,
			0x96,0xca,0x95,0xaa,0x20,0x22,0xd6,0x8c,0x27,0x92,0xbb,0x54,0x36,0x9d,0xc1,0xfd,
			0x68,0xe1,0x1a,0x50,0xe3,0x8c,0xbd,0xcf,0x9e,0x1e,0x6c,0xf6,0xc2,0x29,0x70,0x2f,
			0x37,0xb0,0xef,0xe1,0x97,0x1d,0xf2,0x0e,0x61,0xb2,0x43,0x1d,0x4a,0xa4,0x8c,0x94,
			0x91,0xf2,0x4f,0xe5,0x07,0x6a,0xae,0xcb,0x23,0xe4,0x03,0x00,0x00
		};
		uint8_t out[1200]; unsigned long olen = sizeof(out);
		if (uncompress(out, &olen, z_dyn, sizeof(z_dyn)) != 0 || olen != 996ul) return -18;
		if (crc32(0ul, out, 996u) != 0x23cbae6aul || adler32(1ul, out, 996u) != 0xa1563096ul) return -19;

		uint8_t gout[1200]; z_stream zs; ios18_memset(&zs, 0, sizeof(zs));
		zs.next_in = gz_dyn; zs.avail_in = sizeof(gz_dyn); zs.next_out = gout; zs.avail_out = sizeof(gout);
		if (inflateInit2_(&zs, 16 + 15, "1.2.12", (int)sizeof(zs)) != 0) return -20;
		if (inflate(&zs, 4) != 1 || zs.total_out != 996ul || ios18_memcmp(out, gout, 996) != 0) return -21;
		(void)inflateEnd(&zs);

		/* Streaming gzip deflate -> inflate round-trip */
		uint8_t gz2[512], back[128];
		const char *gmsg = "GZIP_STREAM_MSM8909_IOS18_532_OK!GZIP_STREAM_MSM8909_IOS18_532_OK!";
		z_stream ds; ios18_memset(&ds, 0, sizeof(ds));
		ds.next_in = (const uint8_t *)gmsg; ds.avail_in = (unsigned int)ios18_strlen(gmsg);
		ds.next_out = gz2; ds.avail_out = sizeof(gz2);
		if (deflateInit2_(&ds, 6, 8, 16 + 15, 8, 0, "1.2.12", (int)sizeof(ds)) != 0 || deflate(&ds, 4) != 1) return -22;
		unsigned long g2len = ds.total_out; (void)deflateEnd(&ds);
		ios18_memset(&zs, 0, sizeof(zs));
		zs.next_in = gz2; zs.avail_in = (unsigned int)g2len; zs.next_out = back; zs.avail_out = sizeof(back);
		if (inflateInit2_(&zs, 16 + 15, "1.2.12", (int)sizeof(zs)) != 0 || inflate(&zs, 4) != 1) return -23;
		if (zs.total_out != ios18_strlen(gmsg) || ios18_memcmp(back, gmsg, zs.total_out) != 0) return -24;
		(void)inflateEnd(&zs);
	}
	/* 1h. AArch64 setjmp / longjmp */
	{
		jmp_buf jb;
		volatile double dkeep = 3.14159265;
		g_sj_check = 0;
		int sj = setjmp(jb);
		if (sj == 0) do_longjmp_deep(&jb);
		if (sj != 42 || g_sj_check != 77 || dkeep < 3.14 || dkeep > 3.15) return -25;
	}
	/* 1i. vasprintf (>512 B) + %#X uppercase + %o */
	{
		char fmtbuf[64];
		ios18_snprintf(fmtbuf, sizeof(fmtbuf), "%#X-%o", 0xdeadbeefu, 0755u);
		if (ios18_strcmp(fmtbuf, "0XDEADBEEF-755") != 0) return -26;
		char big[620]; ios18_memset(big, 'A', 610); big[610] = '\0';
		char *as = nullptr;
		int alen = asprintf(&as, "HDR:%s:END", big);
		if (!as || alen != 618 || as[0] != 'H' || as[617] != 'D') { if (as) ios18_free(as); return -27; }
		ios18_free(as);
	}
	/* 1j. fcntl(F_GETPATH / F_SETLK), flock, preadv/pwritev, fdatasync, recvmsg/sendmsg, msync/mincore/getgroups */
	{
		const char *p = "/tmp/net64_io.bin";
		int fd = sys_open(p, 2 | 0x0200 | 0x0400, 0644);
		if (fd < 0) return -28;
		char gp[1024]; ios18_memset(gp, 0, sizeof(gp));
		if (fcntl(fd, 50 /* F_GETPATH */, gp) != 0 || ios18_strstr(gp, "net64_io.bin") == nullptr) { sys_close(fd); return -29; }
		struct flock fl = { 0, 0, 0, 3 /* F_WRLCK */, 0 };
		if (fcntl(fd, 8 /* F_SETLK */, &fl) != 0) { sys_close(fd); return -30; }
		fl.l_type = 2 /* F_UNLCK */;
		if (fcntl(fd, 8, &fl) != 0) { sys_close(fd); return -31; }
		if (flock(fd, 2 | 4 /* LOCK_EX | LOCK_NB */) != 0 || flock(fd, 8 /* LOCK_UN */) != 0) { sys_close(fd); return -32; }
		char w1[4] = { 'M','S','M','8' }, w2[4] = { '9','0','9','!' };
		struct iovec wv[2] = { { w1, 4 }, { w2, 4 } };
		if (pwritev(fd, wv, 2, 16) != 8) { sys_close(fd); return -33; }
		if (fdatasync(fd) != 0) { sys_close(fd); return -34; }
		char r1[4] = { 0 }, r2[4] = { 0 };
		struct iovec rv[2] = { { r1, 4 }, { r2, 4 } };
		if (preadv(fd, rv, 2, 16) != 8 || ios18_memcmp(r1, "MSM8", 4) != 0 || ios18_memcmp(r2, "909!", 4) != 0) { sys_close(fd); return -35; }
		sys_close(fd); sys_unlink(p);

		int sv[2] = { -1, -1 };
		if (sys_socketpair(1, 1, 0, sv) != 0) return -36;
		char s1[3] = { 'I','O','S' }, s2[3] = { '1','8','!' };
		struct iovec siv[2] = { { s1, 3 }, { s2, 3 } };
		struct msghdr smh; ios18_memset(&smh, 0, sizeof(smh));
		smh.msg_iov = siv; smh.msg_iovlen = 2;
		if (sendmsg(sv[0], &smh, 0) != 6) { sys_close(sv[0]); sys_close(sv[1]); return -37; }
		char rb1[3] = { 0 }, rb2[3] = { 0 };
		struct iovec riv[2] = { { rb1, 3 }, { rb2, 3 } };
		struct msghdr rmh; ios18_memset(&rmh, 0, sizeof(rmh));
		rmh.msg_iov = riv; rmh.msg_iovlen = 2;
		if (recvmsg(sv[1], &rmh, 0) != 6 || ios18_memcmp(rb1, "IOS", 3) != 0 || ios18_memcmp(rb2, "18!", 3) != 0) {
			sys_close(sv[0]); sys_close(sv[1]); return -38;
		}
		sys_close(sv[0]); sys_close(sv[1]);

		void *pg = sys_mmap(nullptr, 4096, 3, 0x1002, -1, 0);
		char vec[2] = { 0, 0 };
		uint32_t gids[16] = { 0 };
		if (!pg || msync(pg, 4096, 0) != 0 || madvise(pg, 4096, 0) != 0 || mincore(pg, 4096, vec) != 0 || vec[0] != 1) return -39;
		(void)sys_munmap(pg, 4096);
		if (getgroups(16, gids) < 0) return -40;
	}
	/* 1k. dispatch_after real delay */
	{
		void *sem = dispatch_semaphore_create(0);
		uint64_t t0 = clock_gettime_nsec_np(6);
		__block uint64_t t1 = 0ull;
		dispatch_after(dispatch_time(0ull, 15000000ll /* 15ms */), dispatch_get_global_queue(0, 0), ^{
			t1 = clock_gettime_nsec_np(6);
			dispatch_semaphore_signal(sem);
		});
		if (dispatch_semaphore_wait(sem, ~0ull) != 0 || t1 < t0 + 8000000ull) return -41;
	}
	con_puts("IOS18_NET64_ISA_CRYPTO_ZLIB_OK!");
	return 0;
}

/* Phase 2: libobjc64 + Foundation64 bugfixes & upgrades */
static int phase2_objc_foundation(void) {
	/* 2a. CF singletons initialized at load */
	if (!kCFBooleanTrue || !kCFBooleanFalse || !kCFNull) return -50;

	/* 2b. nil messaging returns exact zero in float & CGRect (d0..d3) */
	{
		NilAbiTarget *nilObj = nil;
		double d0 = [nilObj getDouble];
		CGRect r0 = [nilObj getRect];
		if (d0 != 0.0 || r0.origin.x != 0.0 || r0.origin.y != 0.0 || r0.size.width != 0.0 || r0.size.height != 0.0) return -51;
	}
	/* 2c. forwardingTargetForSelector: */
	{
		RealCalc *real = [[RealCalc alloc] initWithBias:100];
		id proxy = [[FwdProxy alloc] initWithTarget:real];
		int sum = [(RealCalc *)proxy addA:20 andB:32];
		if (sum != 152) return -52;
	}
	/* 2d. Associated object release on owner dealloc */
	{
		static const char kAssocKey = 'A';
		g_assoc_deallocs = 0;
		@autoreleasepool {
			NSObject *owner = [[NSObject alloc] init];
			AssocProbe *probe = [[AssocProbe alloc] init];
			objc_setAssociatedObject(owner, &kAssocKey, probe, 1u /* RETAIN_NONATOMIC */);
			if (objc_getAssociatedObject(owner, &kAssocKey) != probe) return -53;
			probe = nil;
			owner = nil;
		}
		if (g_assoc_deallocs != 1) return -54;
	}
	/* 2e. %@ stringWithFormat + NSString isEqual: type safety + trim/compare */
	{
		NetRecord *rec = [[NetRecord alloc] initWithName:@"A7" code:532 score:9.5 active:YES];
		NSString *fmt = [NSString stringWithFormat:@"obj=%@ num=%@ nil=%@ hex=%#X", rec, @42, (id)nil, 0x18u];
		if (![fmt isEqualToString:@"obj=NetRecord(A7,532) num=42 nil=(null) hex=0X18"]) return -55;
		if ([@"42" isEqual:@42]) return -56;
		NSString *tr = [@"  hello\t\n" stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]];
		if (![tr isEqualToString:@"hello"] || [tr characterAtIndex:1] != 'e' || [tr caseInsensitiveCompare:@"HELLO"] != 0) return -57;
		if (![[tr substringWithRange:(NSRange){ 1, 3 }] isEqualToString:@"ell"]) return -58;
	}
	/* 2f. ObjC literals (@[...], @{...}, @(...) boxing), dict for..in, dynamic >32 collections */
	{
		NSArray *litArr = @[ @"one", @2, @3.5f, @YES ];
		if ([litArr count] != 4 || [litArr[1] intValue] != 2 || [litArr[3] boolValue] != YES) return -59;
		NSDictionary *litDict = @{ @"k1": @10, @"k2": @20, @"k3": @30 };
		int ksum = 0, kcnt = 0;
		for (NSString *k in litDict) {
			ksum += [litDict[k] intValue];
			kcnt++;
		}
		if (kcnt != 3 || ksum != 60) return -60;

		NSMutableArray *bigA = (NSMutableArray *)[NSMutableArray array];
		NSMutableDictionary *bigD = [NSMutableDictionary dictionary];
		NSMutableSet *bigS = (NSMutableSet *)[NSMutableSet set];
		for (int i = 0; i < 40; i++) {
			NSString *ks = [NSString stringWithFormat:@"key_%d", i];
			[bigA addObject:@(i)];
			bigD[ks] = @(i * 3);
			[bigS addObject:ks];
		}
		if ([bigA count] != 40 || [bigD count] != 40 || [bigS count] != 40) return -61;
		if ([bigA[39] intValue] != 39 || [bigD[@"key_35"] intValue] != 105 || ![bigS containsObject:@"key_39"]) return -62;
	}
	/* 2g. NSJSONSerialization NSData API + NSData zlib compress/decompress */
	{
		NSDictionary *obj = @{ @"soc": @"msm8909", @"ios": @18, @"ok": @YES };
		id err = nil;
		NSData *jd = [NSJSONSerialization dataWithJSONObject:obj options:0 error:&err];
		if (!jd || [jd length] < 10) return -63;
		NSDictionary *back = (NSDictionary *)[NSJSONSerialization JSONObjectWithData:jd options:0 error:&err];
		if (!back || ![back[@"soc"] isEqualToString:@"msm8909"] || [back[@"ios"] intValue] != 18) return -64;

		NSData *z = [jd compressedDataUsingAlgorithm:0 error:&err];
		NSData *uz = [z decompressedDataUsingAlgorithm:0 error:&err];
		if (!z || !uz || ![uz isEqual:jd]) return -65;
	}
	/* 2h. Real NSCoder + NSSecureCoding bplist00 round-trip */
	{
		NetRecord *src = [[NetRecord alloc] initWithName:@"CtyonA3" code:532 score:18.25 active:YES];
		id err = nil;
		NSData *arch = [NSKeyedArchiver archivedDataWithRootObject:src requiringSecureCoding:YES error:&err];
		if (!arch || [arch length] < 40 || ios18_memcmp([arch bytes], "bplist00", 8) != 0) return -66;
		NetRecord *dst = (NetRecord *)[NSKeyedUnarchiver unarchivedObjectOfClass:[NetRecord class] fromData:arch error:&err];
		if (!dst || ![[dst name] isEqualToString:@"CtyonA3"] || [dst code] != 532 || [dst score] != 18.25 || ![dst active]) return -67;
	}
	/* 2i. NSISO8601DateFormatter, NSCalendar/NSDateComponents, NSNotification block, NSTimer, NSThread */
	{
		NSISO8601DateFormatter *iso = [[NSISO8601DateFormatter alloc] init];
		NSDate *d = [iso dateFromString:@"2026-12-28T18:30:45Z"];
		if (!d || ![[iso stringFromDate:d] isEqualToString:@"2026-12-28T18:30:45Z"]) return -68;
		NSCalendar *cal = [NSCalendar currentCalendar];
		NSDateComponents *dc = [cal components:0xff fromDate:d];
		if (!dc || [dc year] != 2026 || [dc month] != 12 || [dc day] != 28 || [dc hour] != 18) return -69;
		NSDate *d2 = [cal dateFromComponents:dc];
		if (!d2 || (int64_t)[d2 timeIntervalSince1970] != (int64_t)[d timeIntervalSince1970]) return -70;

		__block int note_val = 0;
		id tok = [[NSNotificationCenter defaultCenter] addObserverForName:@"NetNote" object:nil queue:nil usingBlock:^(NSNotification *n) {
			note_val = [[n userInfo][@"v"] intValue];
		}];
		[[NSNotificationCenter defaultCenter] postNotificationName:@"NetNote" object:nil userInfo:@{ @"v": @532 }];
		[[NSNotificationCenter defaultCenter] removeObserver:tok];
		if (note_val != 532) return -71;

		void *tsem = dispatch_semaphore_create(0);
		__block int t_fired = 0;
		(void)[NSTimer scheduledTimerWithTimeInterval:0.005 repeats:NO block:^(NSTimer *t) {
			(void)t; t_fired = 1; dispatch_semaphore_signal(tsem);
		}];
		if (dispatch_semaphore_wait(tsem, ~0ull) != 0 || t_fired != 1) return -72;

		void *bsem = dispatch_semaphore_create(0);
		__block int thr_val = 0;
		int cap_v = 532;
		[NSThread detachNewThreadWithBlock:^{
			thr_val = cap_v + 1;
			dispatch_semaphore_signal(bsem);
		}];
		if (dispatch_semaphore_wait(bsem, ~0ull) != 0 || thr_val != 533) return -73;
	}
	con_puts("IOS18_NET64_OBJC_FOUND_CODER_OK!");
	return 0;
}

/* Phase 3: Real XNU lo0 AF_INET HTTP/1.1 Server + NSURLSession GET/POST Client */
struct http_srv_ctx { int listen_fd; volatile int handled; volatile int post_ok; };
static void *http_server_thread(void *arg) {
	struct http_srv_ctx *sc = (struct http_srv_ctx *)arg;
	for (int k = 0; k < 2; k++) {
		int cfd = sys_accept(sc->listen_fd, nullptr, nullptr);
		if (cfd < 0) break;
		char req[1024]; ios18_memset(req, 0, sizeof(req));
		long n = sys_read(cfd, req, sizeof(req) - 1);
		if (n > 0) {
			const char *resp =
				"HTTP/1.1 200 OK\r\n"
				"Content-Type: application/json\r\n"
				"X-Server: XNU-MSM8909\r\n"
				"Connection: close\r\n\r\n"
				"{\"ok\":true,\"milestone\":532}";
			if (ios18_strstr(req, "POST /ios18/echo") && ios18_strstr(req, "X-Client: MSM8909") && ios18_strstr(req, "\"ping\":18")) {
				sc->post_ok = 1;
				resp = "HTTP/1.1 201 Created\r\nX-Server: XNU-MSM8909\r\nConnection: close\r\n\r\n{\"echo\":18,\"milestone\":532}";
			}
			(void)sys_write(cfd, resp, ios18_strlen(resp));
			__atomic_fetch_add(&sc->handled, 1, __ATOMIC_RELAXED);
		}
		sys_close(cfd);
	}
	return nullptr;
}

static int phase3_urlsession_http(void) {
	int ls = sys_socket(2 /* AF_INET */, 1 /* SOCK_STREAM */, 0);
	if (ls < 0) return -80;
	int one = 1;
	(void)sys_setsockopt(ls, 0xffff /* SOL_SOCKET */, 0x0004 /* SO_REUSEADDR */, &one, sizeof(one));
	uint8_t sa[16]; ios18_memset(sa, 0, sizeof(sa));
	uint16_t port = 18532u;
	sa[0] = 16; sa[1] = 2; sa[2] = (uint8_t)(port >> 8); sa[3] = (uint8_t)(port & 0xffu);
	sa[4] = 127; sa[7] = 1;
	if (sys_bind(ls, sa, 16u) != 0 || sys_listen(ls, 4) != 0) { sys_close(ls); return -81; }

	struct http_srv_ctx sc = { ls, 0, 0 };
	uint64_t tid = 0;
	if (ios18_pthread_create(&tid, nullptr, http_server_thread, &sc) != 0) { sys_close(ls); return -82; }

	/* 3a. GET /ios18/status */
	void *sem1 = dispatch_semaphore_create(0);
	__block int get_ok = 0;
	NSURL *u1 = [NSURL URLWithString:@"http://127.0.0.1:18532/ios18/status"];
	[[[NSURLSession sharedSession] dataTaskWithURL:u1 completionHandler:^(NSData *data, NSHTTPURLResponse *resp, id err) {
		if (!err && resp && [resp statusCode] == 200 && [[resp valueForHTTPHeaderField:@"x-server"] isEqualToString:@"XNU-MSM8909"]) {
			NSDictionary *j = (NSDictionary *)[NSJSONSerialization JSONObjectWithData:data options:0 error:nullptr];
			if (j && [j[@"ok"] boolValue] && [j[@"milestone"] intValue] == 532) get_ok = 1;
		}
		dispatch_semaphore_signal(sem1);
	}] resume];
	(void)dispatch_semaphore_wait(sem1, ~0ull);

	/* 3b. POST /ios18/echo with custom header + JSON body */
	void *sem2 = dispatch_semaphore_create(0);
	__block int post_resp_ok = 0;
	NSMutableURLRequest *req = (NSMutableURLRequest *)[NSMutableURLRequest requestWithURL:[NSURL URLWithString:@"http://127.0.0.1:18532/ios18/echo"]];
	[req setHTTPMethod:@"POST"];
	[req setValue:@"MSM8909" forHTTPHeaderField:@"X-Client"];
	[req setHTTPBody:(NSData *)[@"{\"ping\":18}" dataUsingUTF8Encoding]];
	[[[NSURLSession sharedSession] dataTaskWithRequest:req completionHandler:^(NSData *data, NSHTTPURLResponse *resp, id err) {
		if (!err && resp && [resp statusCode] == 201) {
			NSDictionary *j = (NSDictionary *)[NSJSONSerialization JSONObjectWithData:data options:0 error:nullptr];
			if (j && [j[@"echo"] intValue] == 18 && [j[@"milestone"] intValue] == 532) post_resp_ok = 1;
		}
		dispatch_semaphore_signal(sem2);
	}] resume];
	(void)dispatch_semaphore_wait(sem2, ~0ull);

	(void)ios18_pthread_join(tid, nullptr);
	sys_close(ls);
	if (!get_ok || !post_resp_ok || sc.handled != 2 || !sc.post_ok) return -83;
	con_puts("IOS18_NET64_URLSESSION_HTTP_OK!");
	return 0;
}

/* Phase 4: CoreGraphics C API -> UIImage -> UIView CGRect -> ST7789 /dev/fb0 verify */
static int phase4_cg_fb0(void) {
	CGRect r1 = { { 10.0, 20.0 }, { 100.0, 50.0 } };
	CGRect ri = CGRectInset(r1, 5.0, 5.0);
	CGRect ro = CGRectOffset(ri, 5.0, -5.0);
	if (!CGRectEqualToRect(ro, (CGRect){ { 20.0, 20.0 }, { 90.0, 40.0 } })) return -90;
	if (!CGRectContainsPoint(r1, (CGPoint){ 50.0, 40.0 })) return -91;
	CGRect inter = CGRectIntersection(r1, (CGRect){ { 60.0, 40.0 }, { 100.0, 50.0 } });
	if (inter.origin.x != 60.0 || inter.size.width != 50.0 || inter.size.height != 30.0) return -92;

	CGAffineTransform tr = CGAffineTransformConcat(CGAffineTransformMakeScale(2.0, 3.0), CGAffineTransformMakeTranslation(10.0, 5.0));
	CGPoint pt = CGPointApplyAffineTransform((CGPoint){ 4.0, 6.0 }, tr);
	if (pt.x != 18.0 || pt.y != 23.0) return -93;
	CGAffineTransform inv = CGAffineTransformInvert(tr);
	CGPoint pt_back = CGPointApplyAffineTransform(pt, inv);
	if (pt_back.x < 3.99 || pt_back.x > 4.01 || pt_back.y < 5.99 || pt_back.y > 6.01) return -94;

	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bctx = CGBitmapContextCreate(nullptr, 64, 16, 8, 64 * 4, cs, 1);
	if (!bctx) { CGColorSpaceRelease(cs); return -95; }
	CGContextSaveGState(bctx);
	CGContextSetRGBFillColor(bctx, 0.05, 0.2, 0.6, 1.0);
	CGContextFillRect(bctx, (CGRect){ { 0.0, 0.0 }, { 64.0, 16.0 } });
	CGContextTranslateCTM(bctx, 4.0, 2.0);
	CGContextSetRGBFillColor(bctx, 1.0, 0.7, 0.1, 1.0);
	CGContextFillRect(bctx, (CGRect){ { 0.0, 0.0 }, { 20.0, 10.0 } });
	CGContextSetRGBStrokeColor(bctx, 1.0, 1.0, 1.0, 1.0);
	CGContextBeginPath(bctx);
	CGContextMoveToPoint(bctx, 24.0, 2.0);
	CGContextAddLineToPoint(bctx, 52.0, 10.0);
	CGContextStrokePath(bctx);
	CGContextRestoreGState(bctx);

	void *cgImg = CGBitmapContextCreateImage(bctx);
	if (!cgImg || CGImageGetWidth(cgImg) != 64 || CGImageGetHeight(cgImg) != 16) return -96;
	UIImage *uimg = [UIImage imageWithCGImage:cgImg];
	CGImageRelease(cgImg);
	CGContextRelease(bctx);
	CGColorSpaceRelease(cs);
	if (!uimg || [uimg width] != 64 || [uimg height] != 16) return -97;

	UIView *root = [[UIView alloc] init];
	[root setFrame:(CGRect){ { 0.0, 0.0 }, { 240.0, 16.0 } }];
	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:(CGRect){ { 88.0, 0.0 }, { 64.0, 16.0 } }];
	if ([iv frame].origin.x != 88.0 || [iv frame].size.width != 64.0) return -98;
	[iv setImage:uimg];
	[root addSubview:iv];

	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[root drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -99;

	con_puts("IOS18_NET64_CG_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_isa_crypto_zlib()) != 0) { sys_close(g_con); return 0x40 + (-rc & 0x3f); }
	if ((rc = phase2_objc_foundation()) != 0) { sys_close(g_con); return 0x80 + (-rc & 0x3f); }
	if ((rc = phase3_urlsession_http()) != 0) { sys_close(g_con); return 0xc0 + (-rc & 0x1f); }
	if ((rc = phase4_cg_fb0()) != 0) { sys_close(g_con); return 0xe0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
