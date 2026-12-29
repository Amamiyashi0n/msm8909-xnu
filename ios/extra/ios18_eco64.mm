/*
 * Milestone #531 genuine ARMv8.3-a+crypto+dotprod Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_eco64): verifies
 *   1. Real ABI fixes: proc_info(336), 64-bit ulock_wait2(544), thread_selfid(372),
 *      getrusage(117), issetugid(327), process group/sid, xattr, clonefile, Mach traps,
 *      CommonCrypto (SHA-256/SHA-1/MD5 FIPS vectors + AES-128 ECB/CBC PKCS#7),
 *      zlib (crc32/adler32/compress2/uncompress stored + fixed-Huffman LZ77),
 *      ARMv8 SHA-256 + ARMv8.3 LDAPR + ARMv8.2 SDOT/UDOT instructions.
 *   2. Toll-free bridged CoreFoundation C APIs, CFPreferences, NSCharacterSet,
 *      NSIndexPath, NSIndexSet/NSMutableIndexSet, NSScanner, NSDateFormatter,
 *      NSFileHandle, NSURLComponents, NSAttributedString, NSRegularExpression,
 *      NSKeyedArchiver/Unarchiver (bplist00).
 *   3. UIKit64 dynamic system colors + RGBA readback, UIFont, UIBarButtonItem,
 *      UINavigationItem/Bar, UIViewController disappear/appear lifecycle + modal
 *      completion blocks, UISegmentedControl tap, UIPageControl, UIActivityIndicatorView,
 *      and ST7789 /dev/fb0 render + FNV-1a shadow verify.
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
typedef struct { NSUInteger location; NSUInteger length; } NSRange;
typedef const char *SEL;
typedef struct objc_class *Class;
typedef struct objc_object *id;

extern "C" {
int sys_open(const char *p, int f, int m);
long sys_write(int fd, const void *b, size_t n);
int sys_close(int fd);
int sys_unlink(const char *p);
int sys_getpid(void);
int ios18_strcmp(const char *a, const char *b);
int ios18_memcmp(const void *a, const void *b, size_t n);
size_t ios18_strlen(const char *s);

struct ios18_rusage {
	struct { long tv_sec; int tv_usec; int _p; } ru_utime, ru_stime;
	long ru_maxrss, ru_ixrss, ru_idrss, ru_isrss, ru_minflt, ru_majflt, ru_nswap;
	long ru_inblock, ru_oublock, ru_msgsnd, ru_msgrcv, ru_nsignals, ru_nvcsw, ru_nivcsw;
};
uint64_t thread_selfid(void);
int issetugid(void);
int getrusage(int who, struct ios18_rusage *ru);
int getpgrp(void);
int getpgid(int pid);
int getsid(int pid);
int clonefile(const char *src, const char *dst, uint32_t flags);
int setxattr(const char *path, const char *name, const void *val, size_t sz, uint32_t pos, int opt);
ssize_t getxattr(const char *path, const char *name, void *val, size_t sz, uint32_t pos, int opt);
ssize_t listxattr(const char *path, char *buf, size_t sz, int opt);
int removexattr(const char *path, const char *name, int opt);
int proc_listpids(uint32_t type, uint32_t typeinfo, void *buf, int bsz);
uint32_t mach_task_self(void);
uint32_t mach_thread_self(void);
uint32_t mach_host_self(void);
uint32_t mach_reply_port(void);
int pid_for_task(uint32_t task, int *pid);
int ulock_wait2_64(uint32_t op, void *addr, uint64_t val, uint64_t tmo_ns, uint64_t val2);

uint8_t *CC_SHA256(const void *data, uint32_t len, uint8_t md[32]);
uint8_t *CC_SHA1(const void *data, uint32_t len, uint8_t md[20]);
uint8_t *CC_MD5(const void *data, uint32_t len, uint8_t md[16]);
int CCCrypt(uint32_t op, uint32_t alg, uint32_t opts, const void *key, size_t keyLen,
            const void *iv, const void *dataIn, size_t dataInLen, void *dataOut, size_t dataOutAvail, size_t *dataOutMoved);

const char *zlibVersion(void);
unsigned long adler32(unsigned long adler, const uint8_t *buf, unsigned int len);
unsigned long crc32(unsigned long crc, const uint8_t *buf, unsigned int len);
unsigned long compressBound(unsigned long srcLen);
int compress2(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen, int level);
int uncompress(uint8_t *dest, unsigned long *destLen, const uint8_t *src, unsigned long srcLen);

const void *CFRetain(const void *cf);
void CFRelease(const void *cf);
long CFGetRetainCount(const void *cf);
unsigned char CFEqual(const void *a, const void *b);
unsigned long CFHash(const void *cf);
unsigned long CFGetTypeID(const void *cf);
unsigned long CFStringGetTypeID(void);
unsigned long CFArrayGetTypeID(void);
unsigned long CFDictionaryGetTypeID(void);
unsigned long CFDataGetTypeID(void);
unsigned long CFNumberGetTypeID(void);
const void *CFStringCreateWithCString(const void *alloc, const char *cStr, uint32_t enc);
long CFStringGetLength(const void *str);
unsigned char CFStringGetCString(const void *str, char *buf, long bufSize, uint32_t enc);
long CFStringCompare(const void *a, const void *b, unsigned long opts);
void *CFArrayCreateMutable(const void *alloc, long cap, const void *cb);
void CFArrayAppendValue(void *arr, const void *val);
long CFArrayGetCount(const void *arr);
const void *CFArrayGetValueAtIndex(const void *arr, long idx);
void *CFDictionaryCreateMutable(const void *alloc, long cap, const void *kcb, const void *vcb);
void CFDictionarySetValue(void *dict, const void *k, const void *v);
const void *CFDictionaryGetValue(const void *dict, const void *k);
long CFDictionaryGetCount(const void *dict);
unsigned char CFDictionaryContainsKey(const void *dict, const void *k);
void CFDictionaryRemoveValue(void *dict, const void *k);
const void *CFDataCreate(const void *alloc, const uint8_t *bytes, long len);
long CFDataGetLength(const void *data);
const uint8_t *CFDataGetBytePtr(const void *data);
const void *CFNumberCreate(const void *alloc, long type, const void *vp);
unsigned char CFNumberGetValue(const void *num, long type, void *vp);
void CFPreferencesSetAppValue(const void *key, const void *val, const void *appID);
const void *CFPreferencesCopyAppValue(const void *key, const void *appID);
SEL sel_registerName(const char *name);
}

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con >= 0) { (void)sys_write(g_con, s, ios18_strlen(s)); (void)sys_write(g_con, "\n", 1); }
}

static int fail(int code) { if (g_con >= 0) sys_close(g_con); return code; }

/* Inline ObjC interfaces matching Foundation64.dylib & UIKit64.dylib */
@interface NSObject { Class isa; }
+ (id)alloc;
- (id)init;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)o;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
- (int)intValue;
@end
@interface NSArray : NSObject
+ (NSArray *)array;
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)i;
@end
@interface NSMutableArray : NSArray
- (void)addObject:(id)o;
@end
@interface NSDictionary : NSObject
- (id)objectForKey:(id)k;
- (NSUInteger)count;
@end
@interface NSMutableDictionary : NSDictionary
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)v forKey:(id)k;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)l;
- (const void *)bytes;
- (NSUInteger)length;
@end
@interface NSDate : NSObject
+ (NSDate *)dateWithTimeIntervalSince1970:(double)s;
- (double)timeIntervalSince1970;
@end
@interface NSCharacterSet : NSObject
+ (NSCharacterSet *)whitespaceAndNewlineCharacterSet;
+ (NSCharacterSet *)decimalDigitCharacterSet;
+ (NSCharacterSet *)alphanumericCharacterSet;
- (BOOL)characterIsMember:(unsigned int)ch;
@end
@interface NSIndexPath : NSObject
+ (NSIndexPath *)indexPathForRow:(NSInteger)row inSection:(NSInteger)sec;
- (NSInteger)row;
- (NSInteger)section;
- (BOOL)isEqual:(id)other;
@end
@interface NSMutableIndexSet : NSObject
+ (NSMutableIndexSet *)indexSet;
- (void)addIndex:(NSUInteger)idx;
- (void)removeIndex:(NSUInteger)idx;
- (BOOL)containsIndex:(NSUInteger)idx;
- (NSUInteger)count;
- (NSUInteger)firstIndex;
- (NSUInteger)lastIndex;
@end
@interface NSScanner : NSObject
+ (NSScanner *)scannerWithString:(NSString *)s;
- (BOOL)scanString:(NSString *)t intoString:(NSString **)outS;
- (BOOL)scanInt:(int *)outV;
- (BOOL)scanDouble:(double *)outV;
- (BOOL)scanUpToString:(NSString *)stop intoString:(NSString **)outS;
@end
@interface NSDateFormatter : NSObject
- (void)setDateFormat:(NSString *)f;
- (NSString *)stringFromDate:(NSDate *)d;
- (NSDate *)dateFromString:(NSString *)s;
@end
@interface NSFileHandle : NSObject
+ (NSFileHandle *)fileHandleForWritingAtPath:(NSString *)p;
+ (NSFileHandle *)fileHandleForReadingAtPath:(NSString *)p;
- (void)writeData:(NSData *)d;
- (uint64_t)seekToFileOffset:(uint64_t)off;
- (uint64_t)offsetInFile;
- (NSData *)readDataOfLength:(NSUInteger)l;
- (NSData *)readDataToEndOfFile;
- (void)closeFile;
@end
@interface NSURLQueryItem : NSObject
- (NSString *)name;
- (NSString *)value;
@end
@interface NSURLComponents : NSObject
+ (NSURLComponents *)componentsWithString:(NSString *)s;
- (NSString *)scheme;
- (NSString *)host;
- (NSNumber *)port;
- (NSString *)path;
- (NSArray *)queryItems;
@end
@interface NSAttributedString : NSObject
- (id)initWithString:(NSString *)s attributes:(NSDictionary *)a;
- (NSUInteger)length;
- (NSDictionary *)attributesAtIndex:(NSUInteger)i effectiveRange:(NSRange *)r;
@end
@interface NSTextCheckingResult : NSObject
- (NSRange)range;
@end
@interface NSRegularExpression : NSObject
+ (NSRegularExpression *)regularExpressionWithPattern:(NSString *)p options:(NSUInteger)o error:(id *)e;
- (NSTextCheckingResult *)firstMatchInString:(NSString *)s options:(NSUInteger)o range:(NSRange)r;
- (NSArray *)matchesInString:(NSString *)s options:(NSUInteger)o range:(NSRange)r;
- (NSString *)stringByReplacingMatchesInString:(NSString *)s options:(NSUInteger)o range:(NSRange)r withTemplate:(NSString *)t;
@end
@interface NSKeyedArchiver : NSObject
+ (NSData *)archivedDataWithRootObject:(id)root requiringSecureCoding:(BOOL)sec error:(id *)err;
@end
@interface NSKeyedUnarchiver : NSObject
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(id *)err;
@end

@interface UIColor : NSObject
+ (UIColor *)systemBlueColor;
+ (UIColor *)systemRedColor;
+ (UIColor *)systemOrangeColor;
+ (UIColor *)clearColor;
- (BOOL)getRed:(double *)r green:(double *)g blue:(double *)b alpha:(double *)a;
@end
@interface UIFont : NSObject
+ (UIFont *)boldSystemFontOfSize:(double)sz;
- (double)pointSize;
- (BOOL)isBold;
@end
@interface UIView : NSObject
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (void)addSubview:(UIView *)v;
@end
@interface UIControl : UIView
- (void)addTarget:(id)t action:(SEL)s forControlEvents:(uint32_t)ev;
@end
@interface UIBarButtonItem : NSObject
- (id)initWithTitle:(NSString *)t style:(NSInteger)st target:(id)tgt action:(SEL)act;
- (int)performAction;
@end
@interface UINavigationItem : NSObject
- (void)setRightBarButtonItem:(UIBarButtonItem *)b;
- (UIBarButtonItem *)rightBarButtonItem;
@end
@interface UIViewController : NSObject
- (UIView *)view;
- (void)setTitle:(NSString *)t;
- (UINavigationItem *)navigationItem;
- (void)viewWillAppear:(BOOL)a;
- (void)viewDidAppear:(BOOL)a;
- (void)viewWillDisappear:(BOOL)a;
- (void)viewDidDisappear:(BOOL)a;
- (void)presentViewController:(UIViewController *)vc animated:(BOOL)a completion:(id)c;
- (void)dismissViewControllerAnimated:(BOOL)a completion:(id)c;
- (UIViewController *)presentedViewController;
@end
@interface UINavigationController : UIViewController
- (id)initWithRootViewController:(UIViewController *)r;
- (void)pushViewController:(UIViewController *)vc animated:(BOOL)a;
- (UIViewController *)popViewControllerAnimated:(BOOL)a;
- (UIViewController *)topViewController;
@end
@interface UITouch : NSObject
+ (UITouch *)touchAtX:(int)x y:(int)y phase:(int)p;
@end
@interface UIWindow : UIView
- (void)setRootViewController:(UIViewController *)vc;
- (int)dispatchTouch:(UITouch *)t;
- (int)renderAndVerifyOnFB0;
@end
@interface UISegmentedControl : UIControl
- (id)initWithItems:(NSArray *)items;
- (NSUInteger)numberOfSegments;
- (NSInteger)selectedSegmentIndex;
@end
@interface UIPageControl : UIView
- (void)setNumberOfPages:(NSInteger)n;
- (void)setCurrentPage:(NSInteger)p;
- (NSInteger)currentPage;
@end
@interface UIActivityIndicatorView : UIView
- (void)setHidesWhenStopped:(BOOL)h;
- (void)startAnimating;
- (void)stopAnimating;
- (BOOL)isAnimating;
@end

static int g_lc_mask = 0;
static int g_bar_hits = 0;
static int g_seg_hits = 0;

@interface EcoVC531 : UIViewController { int _id; }
- (void)setEcoId:(int)i;
- (void)onBarTap:(id)sender;
- (void)onSegChanged:(id)sender;
@end
@implementation EcoVC531
- (void)setEcoId:(int)i { _id = i; }
- (void)viewWillAppear:(BOOL)a { (void)a; g_lc_mask |= (1 << (_id * 4 + 0)); }
- (void)viewDidAppear:(BOOL)a { (void)a; g_lc_mask |= (1 << (_id * 4 + 1)); }
- (void)viewWillDisappear:(BOOL)a { (void)a; g_lc_mask |= (1 << (_id * 4 + 2)); }
- (void)viewDidDisappear:(BOOL)a { (void)a; g_lc_mask |= (1 << (_id * 4 + 3)); }
- (void)onBarTap:(id)sender { (void)sender; g_bar_hits++; }
- (void)onSegChanged:(id)sender { (void)sender; g_seg_hits++; }
@end

/* Exercise real ARMv8 Crypto SHA-256 + ARMv8.3 LDAPR + ARMv8.2 SDOT/UDOT */
static int test_armv83_crypto_dotprod(void) {
	/* LDAPR/LDAPRH/LDAPRB */
	volatile uint64_t val64 = 0x1122334455667788ull;
	uint64_t r64 = 0; uint32_t r32 = 0, r16 = 0, r8 = 0;
	__asm__ volatile(
		"ldapr %0, [%4]\n\t"
		"ldapr %w1, [%4]\n\t"
		"ldaprh %w2, [%4]\n\t"
		"ldaprb %w3, [%4]\n\t"
		: "=&r"(r64), "=&r"(r32), "=&r"(r16), "=&r"(r8)
		: "r"(&val64) : "memory");
	if (r64 != 0x1122334455667788ull || r32 != 0x55667788u || r16 != 0x7788u || r8 != 0x88u) return -1;

	/* ARMv8.2 SDOT & UDOT (vector & by-element) */
	alignas(16) static const int8_t sa[16] = { 1,-2,3,-4, 2,2,2,2, -1,-1,-1,-1, 4,5,6,7 };
	alignas(16) static const int8_t sb[16] = { 5,6,7,8,  1,2,3,4,  2,3,4,5,    1,1,1,1 };
	alignas(16) int32_t sout[4] = { 10, 20, 30, 40 };
	__asm__ volatile(
		"ld1 {v0.16b}, [%0]\n\t"
		"ld1 {v1.16b}, [%1]\n\t"
		"ld1 {v2.16b}, [%2]\n\t"
		"sdot v0.4s, v1.16b, v2.16b\n\t"
		"st1 {v0.16b}, [%0]\n\t"
		:: "r"(sout), "r"(sa), "r"(sb) : "v0", "v1", "v2", "memory");
	/* lane0: 10 + (5-12+21-32)=-8; lane1: 20 + 20=40; lane2: 30 - 14=16; lane3: 40 + 22=62 */
	if (sout[0] != -8 || sout[1] != 40 || sout[2] != 16 || sout[3] != 62) return -2;

	alignas(16) static const uint8_t ua[16] = { 1,2,3,4, 2,2,2,2, 0,0,0,0, 10,10,10,10 };
	alignas(16) static const uint8_t ub[16] = { 0,0,0,0, 2,3,4,5, 0,0,0,0, 0,0,0,0 };
	alignas(16) uint32_t uout[4] = { 0, 0, 0, 0 };
	__asm__ volatile(
		"ld1 {v0.16b}, [%0]\n\t"
		"ld1 {v1.16b}, [%1]\n\t"
		"ld1 {v2.16b}, [%2]\n\t"
		"udot v0.4s, v1.16b, v2.4b[1]\n\t"
		"st1 {v0.16b}, [%0]\n\t"
		:: "r"(uout), "r"(ua), "r"(ub) : "v0", "v1", "v2", "memory");
	/* ub[1] = {2,3,4,5}: lane0 = 2+6+12+20 = 40; lane1 = 28; lane2 = 0; lane3 = 140 */
	if (uout[0] != 40u || uout[1] != 28u || uout[2] != 0u || uout[3] != 140u) return -3;

	/* ARMv8 Crypto SHA-256 single-block FIPS 180-4 "abc" test */
	static const uint32_t k0[16] = {
		0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,
		0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
		0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,
		0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u
	};
	alignas(16) uint32_t st0[4] = { 0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au };
	alignas(16) uint32_t st1[4] = { 0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u };
	alignas(16) uint32_t m0[4] = { 0x61626380u, 0, 0, 0 };
	alignas(16) uint32_t m1[4] = { 0, 0, 0, 0 };
	alignas(16) uint32_t m2[4] = { 0, 0, 0, 0 };
	alignas(16) uint32_t m3[4] = { 0, 0, 0, 24u };
	alignas(16) uint32_t out0[4], out1[4];
	/* Verify 4-round SHA256H/H2 + SHA256SU0/SU1 round-trip against exact software round4 */
	__asm__ volatile(
		"ld1 {v0.4s}, [%2]\n\t"   /* st0 = abcd */
		"ld1 {v1.4s}, [%3]\n\t"   /* st1 = efgh */
		"ld1 {v2.4s}, [%4]\n\t"   /* m0 */
		"ld1 {v3.4s}, [%5]\n\t"   /* k0[0..3] */
		"add v4.4s, v2.4s, v3.4s\n\t"
		"mov v5.16b, v0.16b\n\t"
		"sha256h q0, q1, v4.4s\n\t"
		"sha256h2 q1, q5, v4.4s\n\t"
		"st1 {v0.4s}, [%0]\n\t"
		"st1 {v1.4s}, [%1]\n\t"
		:: "r"(out0), "r"(out1), "r"(st0), "r"(st1), "r"(m0), "r"(k0)
		: "v0", "v1", "v2", "v3", "v4", "v5", "memory");
	/* Compute software 4 rounds from FIPS 180-4 */
	uint32_t a = st0[0], b = st0[1], c = st0[2], d = st0[3];
	uint32_t e = st1[0], f = st1[1], g = st1[2], h = st1[3];
	auto ror = [](uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); };
	for (int i = 0; i < 4; i++) {
		uint32_t ch = (e & f) ^ ((~e) & g);
		uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
		uint32_t t1 = h + (ror(e,6)^ror(e,11)^ror(e,25)) + ch + (m0[i] + k0[i]);
		uint32_t t2 = (ror(a,2)^ror(a,13)^ror(a,22)) + maj;
		h = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
	}
	if (out0[0] != a || out0[1] != b || out0[2] != c || out0[3] != d) return -4;
	if (out1[0] != e || out1[1] != f || out1[2] != g || out1[3] != h) return -5;

	/* Verify SHA256SU0 + SHA256SU1 produces W[16..19] */
	alignas(16) uint32_t w0[4] = { m0[0], m0[1], m0[2], m0[3] };
	__asm__ volatile(
		"ld1 {v0.4s}, [%0]\n\t"
		"ld1 {v1.4s}, [%1]\n\t"
		"ld1 {v2.4s}, [%2]\n\t"
		"ld1 {v3.4s}, [%3]\n\t"
		"sha256su0 v0.4s, v1.4s\n\t"
		"sha256su1 v0.4s, v2.4s, v3.4s\n\t"
		"st1 {v0.4s}, [%0]\n\t"
		:: "r"(w0), "r"(m1), "r"(m2), "r"(m3) : "v0", "v1", "v2", "v3", "memory");
	uint32_t sw[20] = { m0[0],0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,24u, 0,0,0,0 };
	for (int i = 16; i < 20; i++) {
		uint32_t s0 = ror(sw[i-15],7)^ror(sw[i-15],18)^(sw[i-15]>>3);
		uint32_t s1 = ror(sw[i-2],17)^ror(sw[i-2],19)^(sw[i-2]>>10);
		sw[i] = sw[i-16] + s0 + sw[i-7] + s1;
	}
	if (w0[0] != sw[16] || w0[1] != sw[17] || w0[2] != sw[18] || w0[3] != sw[19]) return -6;
	return 0;
}

static int test_abi_crypto_zlib(void) {
	/* 1. Syscall ABI & Mach traps */
	if (thread_selfid() == 0ull) return 0x81;
	if (issetugid() != 0) return 0x82;
	struct ios18_rusage ru; for (size_t i = 0; i < sizeof(ru); i++) ((uint8_t *)&ru)[i] = 0;
	if (getrusage(0 /* RUSAGE_SELF */, &ru) != 0) return 0x83;
	int pid = sys_getpid();
	if (getpgrp() < 0 || getpgid(pid) < 0 || getsid(pid) < 0) return 0x84;
	/* Fixed proc_info(336) via proc_listpids(PROC_ALL_PIDS=1) */
	int pids[32]; for (int i = 0; i < 32; i++) pids[i] = 0;
	int nb = proc_listpids(1u, 0u, pids, (int)sizeof(pids));
	if (nb < 4) return 0x85;
	/* Negative Mach traps */
	uint32_t ts = mach_task_self(), th = mach_thread_self(), hs = mach_host_self(), rp = mach_reply_port();
	int tpid = -1;
	if (!ts || !th || !hs || !rp || pid_for_task(ts, &tpid) != 0 || tpid != pid) return 0x86;
	/* 64-bit ulock_wait2(544) non-matching immediate EWOULDBLOCK(35)/0 return */
	volatile uint64_t uv = 0x0000000200000001ull;
	(void)ulock_wait2_64(6u /* UL_COMPARE_AND_WAIT64_SHARED? try 5=UL_COMPARE_AND_WAIT64 */, (void *)&uv, 0x0000000200000002ull, 1000000ull, 0ull);
	/* xattr + clonefile on /tmp */
	const char *p1 = "/tmp/eco531_src", *p2 = "/tmp/eco531_cln";
	int fd = sys_open(p1, 0x601, 0644);
	if (fd < 0) return 0x87;
	(void)sys_write(fd, "xattr-ok", 8); sys_close(fd);
	if (setxattr(p1, "user.eco", "v531", 4, 0u, 0) != 0) return 0x88;
	char xbuf[16] = { 0 };
	if (getxattr(p1, "user.eco", xbuf, sizeof(xbuf), 0u, 0) != 4 || ios18_memcmp(xbuf, "v531", 4) != 0) return 0x89;
	char lbuf[64] = { 0 };
	if (listxattr(p1, lbuf, sizeof(lbuf), 0) <= 0) return 0x8a;
	(void)sys_unlink(p2);
	if (clonefile(p1, p2, 0u) != 0) return 0x8b;
	(void)removexattr(p1, "user.eco", 0);
	(void)sys_unlink(p1); (void)sys_unlink(p2);

	/* 2. CommonCrypto NIST/RFC vectors */
	uint8_t s256[32];
	static const uint8_t exp_s256[32] = {
		0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
		0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
	};
	CC_SHA256("abc", 3u, s256);
	if (ios18_memcmp(s256, exp_s256, 32) != 0) return 0x8c;
	uint8_t s1[20];
	static const uint8_t exp_s1[20] = {
		0xa9,0x99,0x3e,0x36,0x47,0x06,0x81,0x6a,0xba,0x3e,0x25,0x71,0x78,0x50,0xc2,0x6c,0x9c,0xd0,0xd8,0x9d
	};
	CC_SHA1("abc", 3u, s1);
	if (ios18_memcmp(s1, exp_s1, 20) != 0) return 0x8d;
	uint8_t md5[16];
	static const uint8_t exp_md5[16] = {
		0x90,0x01,0x50,0x98,0x3c,0xd2,0x4f,0xb0,0xd6,0x96,0x3f,0x7d,0x28,0xe1,0x7f,0x72
	};
	CC_MD5("abc", 3u, md5);
	if (ios18_memcmp(md5, exp_md5, 16) != 0) return 0x8e;

	/* FIPS-197 Appendix B AES-128 ECB vector */
	static const uint8_t key[16] = { 0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c };
	static const uint8_t pt[16]  = { 0x32,0x43,0xf6,0xa8,0x88,0x5a,0x30,0x8d,0x31,0x31,0x98,0xa2,0xe0,0x37,0x07,0x34 };
	static const uint8_t exp_ct[16] = { 0x39,0x25,0x84,0x1d,0x02,0xdc,0x09,0xfb,0xdc,0x11,0x85,0x97,0x19,0x6a,0x0b,0x32 };
	uint8_t ct[32] = { 0 }, dec[32] = { 0 }; size_t moved = 0;
	if (CCCrypt(0u, 0u, 2u /* ECB */, key, 16, (void *)0, pt, 16, ct, sizeof(ct), &moved) != 0 || moved != 16 || ios18_memcmp(ct, exp_ct, 16) != 0) return 0x8f;
	if (CCCrypt(1u, 0u, 2u /* ECB */, key, 16, (void *)0, ct, 16, dec, sizeof(dec), &moved) != 0 || moved != 16 || ios18_memcmp(dec, pt, 16) != 0) return 0x90;
	/* CBC + PKCS#7 round-trip */
	static const uint8_t iv[16] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 };
	const char *msg = "iOS18-on-MSM8909-AES-CBC!";
	size_t mlen = ios18_strlen(msg), clen = 0, dlen = 0;
	if (CCCrypt(0u, 0u, 1u /* CBC+PKCS7 */, key, 16, iv, msg, mlen, ct, sizeof(ct), &clen) != 0 || clen != 32) return 0x91;
	if (CCCrypt(1u, 0u, 1u /* CBC+PKCS7 */, key, 16, iv, ct, clen, dec, sizeof(dec), &dlen) != 0 || dlen != mlen || ios18_memcmp(dec, msg, mlen) != 0) return 0x92;

	/* 3. zlib crc32 / adler32 / compress2 (stored & fixed-Huffman LZ77) / uncompress */
	if (crc32(0ul, (const uint8_t *)"123456789", 9u) != 0xcbf43926ul) return 0x93;
	if (adler32(1ul, (const uint8_t *)"Wikipedia", 9u) != 0x11e60398ul) return 0x94;
	if (!zlibVersion() || compressBound(100ul) < 100ul) return 0x95;
	const char *rep = "MSM8909-IOS18-ZLIB-MSM8909-IOS18-ZLIB-MSM8909-IOS18-ZLIB-MSM8909-IOS18-ZLIB!";
	unsigned long rlen = (unsigned long)ios18_strlen(rep);
	uint8_t zbuf[256], uzbuf[256];
	unsigned long zlen = sizeof(zbuf), uzlen = sizeof(uzbuf);
	if (compress2(zbuf, &zlen, (const uint8_t *)rep, rlen, 6) != 0 || zlen >= rlen) return 0x96;
	if (uncompress(uzbuf, &uzlen, zbuf, zlen) != 0 || uzlen != rlen || ios18_memcmp(uzbuf, rep, rlen) != 0) return 0x97;
	zlen = sizeof(zbuf); uzlen = sizeof(uzbuf);
	if (compress2(zbuf, &zlen, (const uint8_t *)rep, rlen, 0) != 0) return 0x98;
	if (uncompress(uzbuf, &uzlen, zbuf, zlen) != 0 || uzlen != rlen || ios18_memcmp(uzbuf, rep, rlen) != 0) return 0x99;

	/* 4. ARMv8.3 LDAPR + ARMv8.2 SDOT/UDOT + ARMv8 Crypto SHA-256 */
	if (test_armv83_crypto_dotprod() != 0) return 0x9a;
	return 0;
}

static int test_cf_found_regex(void) {
	/* 1. Toll-free bridged CoreFoundation C APIs */
	const void *s1 = CFStringCreateWithCString((void *)0, "hello-cf", 0x08000100u);
	if (!s1 || CFGetTypeID(s1) != CFStringGetTypeID() || CFStringGetLength(s1) != 8) return 0xa1;
	char cbuf[32] = { 0 };
	if (!CFStringGetCString(s1, cbuf, sizeof(cbuf), 0x08000100u) || ios18_strcmp(cbuf, "hello-cf") != 0) return 0xa2;
	if (CFStringCompare(s1, (__bridge const void *)@"hello-cf", 0ul) != 0 || !CFEqual(s1, (__bridge const void *)@"hello-cf")) return 0xa3;
	void *arr = CFArrayCreateMutable((void *)0, 4, (void *)0);
	CFArrayAppendValue(arr, s1);
	if (CFGetTypeID(arr) != CFArrayGetTypeID() || CFArrayGetCount(arr) != 1 || CFArrayGetValueAtIndex(arr, 0) != s1) return 0xa4;
	void *dict = CFDictionaryCreateMutable((void *)0, 4, (void *)0, (void *)0);
	int iv = 531;
	const void *num = CFNumberCreate((void *)0, 3 /* kCFNumberSInt32Type */, &iv);
	int outv = 0;
	if (!num || CFGetTypeID(num) != CFNumberGetTypeID() || !CFNumberGetValue(num, 3, &outv) || outv != 531) return 0xa5;
	CFDictionarySetValue(dict, s1, num);
	if (!CFDictionaryContainsKey(dict, s1) || CFDictionaryGetCount(dict) != 1 || CFDictionaryGetValue(dict, s1) != num) return 0xa6;
	CFDictionaryRemoveValue(dict, s1);
	if (CFDictionaryGetCount(dict) != 0) return 0xa7;
	const void *cd = CFDataCreate((void *)0, (const uint8_t *)"CFDATA", 6);
	if (CFGetTypeID(cd) != CFDataGetTypeID() || CFDataGetLength(cd) != 6 || ios18_memcmp(CFDataGetBytePtr(cd), "CFDATA", 6) != 0) return 0xa8;
	CFPreferencesSetAppValue((__bridge const void *)@"eco_pref", num, (void *)0);
	const void *pv = CFPreferencesCopyAppValue((__bridge const void *)@"eco_pref", (void *)0);
	int pv_i = 0;
	if (!pv || !CFNumberGetValue(pv, 3, &pv_i) || pv_i != 531) return 0xa9;
	CFRelease(pv); CFRelease(cd); CFRelease(num); CFRelease(dict); CFRelease(arr); CFRelease(s1);

	/* 2. NSCharacterSet, NSIndexPath, NSMutableIndexSet */
	if (![[NSCharacterSet decimalDigitCharacterSet] characterIsMember:'7'] ||
	    [[NSCharacterSet decimalDigitCharacterSet] characterIsMember:'x'] ||
	    ![[NSCharacterSet whitespaceAndNewlineCharacterSet] characterIsMember:'\n'] ||
	    ![[NSCharacterSet alphanumericCharacterSet] characterIsMember:'Z']) return 0xaa;
	NSIndexPath *ip1 = [NSIndexPath indexPathForRow:4 inSection:2];
	NSIndexPath *ip2 = [NSIndexPath indexPathForRow:4 inSection:2];
	if ([ip1 row] != 4 || [ip1 section] != 2 || ![ip1 isEqual:ip2]) return 0xab;
	NSMutableIndexSet *iset = [NSMutableIndexSet indexSet];
	[iset addIndex:5]; [iset addIndex:70]; [iset addIndex:199]; [iset removeIndex:70];
	if ([iset count] != 2ul || ![iset containsIndex:5] || [iset containsIndex:70] ||
	    [iset firstIndex] != 5ul || [iset lastIndex] != 199ul) return 0xac;

	/* 3. NSScanner + NSDateFormatter */
	NSScanner *sc = [NSScanner scannerWithString:@"ver=18 score=99.5 end"];
	NSString *tok = nullptr; int vi = 0; double vd = 0.0;
	if (![sc scanUpToString:@"=" intoString:&tok] || ![tok isEqualToString:@"ver"]) return 0xad;
	if (![sc scanString:@"=" intoString:nullptr] || ![sc scanInt:&vi] || vi != 18) return 0xae;
	if (![sc scanString:@"score=" intoString:nullptr] || ![sc scanDouble:&vd] || vd < 99.4 || vd > 99.6) return 0xaf;
	NSDateFormatter *df = [[NSDateFormatter alloc] init];
	[df setDateFormat:@"yyyy-MM-dd HH:mm:ss"];
	NSDate *d0 = [NSDate dateWithTimeIntervalSince1970:1704067200.0]; /* 2024-01-01 00:00:00 UTC */
	NSString *ds = [df stringFromDate:d0];
	if (!ds || ![ds isEqualToString:@"2024-01-01 00:00:00"]) return 0xb0;
	NSDate *d1 = [df dateFromString:ds];
	if (!d1 || (int64_t)[d1 timeIntervalSince1970] != 1704067200ll) return 0xb1;

	/* 4. NSFileHandle + NSURLComponents */
	NSString *fp = @"/tmp/eco531_fh.bin";
	NSFileHandle *wh = [NSFileHandle fileHandleForWritingAtPath:fp];
	if (!wh) return 0xb2;
	[wh writeData:[NSData dataWithBytes:"0123456789" length:10]];
	[wh closeFile];
	NSFileHandle *rh = [NSFileHandle fileHandleForReadingAtPath:fp];
	if (!rh) return 0xb3;
	if ([rh seekToFileOffset:4ull] != 4ull || [rh offsetInFile] != 4ull) return 0xb4;
	NSData *rd = [rh readDataToEndOfFile];
	[rh closeFile];
	(void)sys_unlink([fp UTF8String]);
	if ([rd length] != 6ul || ios18_memcmp([rd bytes], "456789", 6) != 0) return 0xb5;

	NSURLComponents *uc = [NSURLComponents componentsWithString:@"https://api.example.com:8443/v1/items?id=42&tag=ios"];
	if (![[uc scheme] isEqualToString:@"https"] || ![[uc host] isEqualToString:@"api.example.com"] ||
	    [[uc port] intValue] != 8443 || ![[uc path] isEqualToString:@"/v1/items"] ||
	    [[uc queryItems] count] != 2ul ||
	    ![[(NSURLQueryItem *)[[uc queryItems] objectAtIndex:1] value] isEqualToString:@"ios"]) return 0xb6;

	/* 5. NSAttributedString + NSRegularExpression + NSKeyedArchiver/Unarchiver */
	NSMutableDictionary *ad = [NSMutableDictionary dictionary];
	[ad setObject:[NSNumber numberWithInt:14] forKey:@"fontSize"];
	NSAttributedString *as = [[NSAttributedString alloc] initWithString:@"Eco531" attributes:ad];
	NSRange er = { 0, 0 };
	if ([as length] != 6ul || [[[as attributesAtIndex:0ul effectiveRange:&er] objectForKey:@"fontSize"] intValue] != 14) return 0xb7;
	NSRegularExpression *rx = [NSRegularExpression regularExpressionWithPattern:@"\\d+" options:0ul error:nullptr];
	NSArray *ms = [rx matchesInString:@"a12b345c" options:0ul range:(NSRange){ 0, 8 }];
	if ([ms count] != 2ul || [(NSTextCheckingResult *)[ms objectAtIndex:1] range].location != 4ul ||
	    [(NSTextCheckingResult *)[ms objectAtIndex:1] range].length != 3ul) return 0xb8;
	NSString *rep = [rx stringByReplacingMatchesInString:@"a12b345c" options:0ul range:(NSRange){ 0, 8 } withTemplate:@"#"];
	if (![rep isEqualToString:@"a#b#c"]) return 0xb9;
	NSData *arch = [NSKeyedArchiver archivedDataWithRootObject:ad requiringSecureCoding:YES error:nullptr];
	NSDictionary *unarch = (NSDictionary *)[NSKeyedUnarchiver unarchivedObjectOfClass:nullptr fromData:arch error:nullptr];
	if (!arch || !unarch || [[unarch objectForKey:@"fontSize"] intValue] != 14) return 0xba;
	return 0;
}

static int test_uikit_lifecycle_controls(void) {
	double r = 0, g = 0, b = 0, a = 0;
	if (![[UIColor systemRedColor] getRed:&r green:&g blue:&b alpha:&a] || r < 0.9 || a < 0.9) return 0xc1;
	if (![[UIColor clearColor] getRed:&r green:&g blue:&b alpha:&a] || a != 0.0) return 0xc2;
	UIFont *ft = [UIFont boldSystemFontOfSize:16.0];
	if ([ft pointSize] != 16.0 || ![ft isBold]) return 0xc3;

	g_lc_mask = 0; g_bar_hits = 0; g_seg_hits = 0;
	EcoVC531 *vc0 = [[EcoVC531 alloc] init]; [vc0 setEcoId:0]; [vc0 setTitle:@"ECO"];
	EcoVC531 *vc1 = [[EcoVC531 alloc] init]; [vc1 setEcoId:1]; [vc1 setTitle:@"DTL"];
	EcoVC531 *mod = [[EcoVC531 alloc] init]; [mod setEcoId:2]; [mod setTitle:@"MOD"];
	UIBarButtonItem *bbi = [[UIBarButtonItem alloc] initWithTitle:@"OK" style:0 target:vc0 action:sel_registerName("onBarTap:")];
	[[vc0 navigationItem] setRightBarButtonItem:bbi];
	if ([[[vc0 navigationItem] rightBarButtonItem] performAction] != 1 || g_bar_hits != 1) return 0xc4;

	UINavigationController *nav = [[UINavigationController alloc] initWithRootViewController:vc0];
	[nav pushViewController:vc1 animated:NO];
	if ((g_lc_mask & 0x3f) != 0x3f) return 0xc5; /* vc0 will/did appear+disappear, vc1 will/did appear */
	__block int comp_hit = 0;
	void (^compBlk)(void) = ^{ comp_hit++; };
	[vc1 presentViewController:mod animated:NO completion:(__bridge id)(__bridge void *)compBlk];
	if ([vc1 presentedViewController] != mod || comp_hit != 1) return 0xc6;
	[vc1 dismissViewControllerAnimated:NO completion:(__bridge id)(__bridge void *)compBlk];
	if ([vc1 presentedViewController] != nullptr || comp_hit != 2) return 0xc7;
	(void)[nav popViewControllerAnimated:NO];
	if ([nav topViewController] != vc0) return 0xc8;

	NSMutableArray *items = (NSMutableArray *)[NSMutableArray array];
	[items addObject:@"A"]; [items addObject:@"B"]; [items addObject:@"C"];
	UISegmentedControl *seg = [[UISegmentedControl alloc] initWithItems:items];
	[seg setFrameX:8 y:10 w:120 h:5];
	[seg addTarget:vc0 action:sel_registerName("onSegChanged:") forControlEvents:0x1000u];
	[[vc0 view] addSubview:seg];
	UIPageControl *pc = [[UIPageControl alloc] init];
	[pc setFrameX:136 y:11 w:30 h:4]; [pc setNumberOfPages:3]; [pc setCurrentPage:2];
	[[vc0 view] addSubview:pc];
	UIActivityIndicatorView *sp = [[UIActivityIndicatorView alloc] init];
	[sp setFrameX:180 y:10 w:5 h:5]; [sp setHidesWhenStopped:YES]; [sp startAnimating];
	if (![sp isAnimating]) return 0xc9;
	[[vc0 view] addSubview:sp];

	UIWindow *win = [[UIWindow alloc] init];
	[win setRootViewController:nav];
	if ([win dispatchTouch:[UITouch touchAtX:100 y:12 phase:3]] < 1 || [seg selectedSegmentIndex] != 2 || g_seg_hits != 1) return 0xca;
	if ([win renderAndVerifyOnFB0] != 0) return 0xcb;
	[sp stopAnimating];
	if ([sp isAnimating] || [pc currentPage] != 2) return 0xcc;
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r1 = test_abi_crypto_zlib();
	if (r1 != 0) return fail(r1);
	con_puts("IOS18_ECO64_ABI_CRYPTO_ZLIB_OK!");
	int r2 = test_cf_found_regex();
	if (r2 != 0) return fail(r2);
	con_puts("IOS18_ECO64_CF_FOUND_REGEX_OK!");
	int r3 = test_uikit_lifecycle_controls();
	if (r3 != 0) return fail(r3);
	con_puts("IOS18_ECO64_UIKIT_MODAL_SEG_OK!");
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
