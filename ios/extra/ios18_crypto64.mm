/*
 * Milestone #536 genuine ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 PIE guest
 * (/extra/ios18_crypto64): compiled with FULL -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 * -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong.
 *
 * Phases:
 *   1. IOS18_CRYPTO64_KEX_KDF_SHA3_OK!  RFC 7748 §6.1 X25519 ECDH key agreement,
 *                                       RFC 5869 §A.1 HKDF-SHA256 extract/expand,
 *                                       FIPS 202 SHA3-256("") / SHA3-256("abc") / SHA3-512("abc"),
 *                                       POSIX mmap/munmap/mprotect, stdio ungetc/getline/getdelim,
 *                                       wchar wcslen/wcscmp/wmemcpy/wmemset.
 *   2. IOS18_CRYPTO64_EXCPTR_OBJC_OK!   std::exception_ptr across real XNU pthread boundary
 *                                       (current_exception, copy, assign, dtor, rethrow_exception),
 *                                       libobjc64 method_getReturnType/method_getArgumentType,
 *                                       class_getImageName, objc_copyClassNamesForImage.
 *   3. IOS18_CRYPTO64_URLDL_PROG_OK!    NSURLSession uploadTaskWithRequest:fromData:completionHandler:,
 *                                       downloadTaskWithURL:completionHandler: -> /tmp/nsdl_*,
 *                                       NSHTTPURLResponse MIMEType / textEncodingName / expectedContentLength,
 *                                       NSProgress total/completed/fractionCompleted/isFinished/cancel.
 *   4. IOS18_CRYPTO64_CG2D_FB0_OK!      CGContextStrokeEllipseInRect, CGContextAddArc,
 *                                       CGContextAddQuadCurveToPoint, UIView sizeThatFits:/sizeToFit,
 *                                       UIScrollView scrollRectToVisible:animated: -> /dev/fb0 verify.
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
typedef struct { double x; double y; } CGPoint;
typedef struct { double width; double height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef struct ios18_file FILE;

extern "C" {
int   sys_open(const char *path, int flags, int mode);
long  sys_read(int fd, void *buf, size_t n);
long  sys_write(int fd, const void *buf, size_t n);
int   sys_close(int fd);
int   sys_unlink(const char *path);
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
void  ios18_free(void *p);
int   ios18_pthread_create(uint64_t *tid, const void *attr, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t tid, void **res);
void *dispatch_semaphore_create(long val);
long  dispatch_semaphore_signal(void *sem);
long  dispatch_semaphore_wait(void *sem, uint64_t timeout);

int   x25519(uint8_t q[32], const uint8_t n[32], const uint8_t p[32]);
int   x25519_base(uint8_t pub[32], const uint8_t priv[32]);
int   hkdf_sha256_extract(const uint8_t *salt, size_t slen, const uint8_t *ikm, size_t ilen, uint8_t prk[32]);
int   hkdf_sha256(const uint8_t *salt, size_t slen, const uint8_t *ikm, size_t ilen,
                  const uint8_t *info, size_t info_len, uint8_t *okm, size_t okm_len);
int   sha3_256(const uint8_t *data, size_t len, uint8_t out[32]);
int   sha3_512(const uint8_t *data, size_t len, uint8_t out[64]);

void *mmap(void *addr, size_t len, int prot, int flags, int fd, long off);
int   munmap(void *addr, size_t len);
int   mprotect(void *addr, size_t len, int prot);
FILE *fopen(const char *path, const char *mode);
int   fclose(FILE *fp);
int   fgetc(FILE *fp);
int   fputs(const char *s, FILE *fp);
int   ungetc(int c, FILE *fp);
long  getline(char **lineptr, size_t *n, FILE *fp);
size_t wcslen(const int *s);
int   wcscmp(const int *a, const int *b);
int  *wmemcpy(int *dst, const int *src, size_t n);
int  *wmemset(int *dst, int c, size_t n);

Class objc_getClass(const char *name);
SEL   sel_registerName(const char *name);
void *class_getInstanceMethod(Class cls, SEL sel);
void  method_getReturnType(const void *m, char *dst, size_t dst_len);
void  method_getArgumentType(const void *m, uint32_t idx, char *dst, size_t dst_len);
const char *class_getImageName(Class cls);
const char **objc_copyClassNamesForImage(const char *image, uint32_t *outCount);

void *CGColorSpaceCreateDeviceRGB(void);
void  CGColorSpaceRelease(void *cs);
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info);
void *CGBitmapContextGetData(void *c);
void *CGBitmapContextCreateImage(void *c);
void  CGImageRelease(void *img);
void  CGContextRelease(void *c);
void  CGContextSetRGBStrokeColor(void *c, double r, double g, double b, double a);
void  CGContextSetRGBFillColor(void *c, double r, double g, double b, double a);
void  CGContextBeginPath(void *c);
void  CGContextMoveToPoint(void *c, double x, double y);
void  CGContextAddLineToPoint(void *c, double x, double y);
void  CGContextStrokePath(void *c);
void  CGContextStrokeEllipseInRect(void *c, CGRect r);
void  CGContextAddArc(void *c, double cx, double cy, double rad, double a0, double a1, int cw);
void  CGContextAddQuadCurveToPoint(void *c, double cpx, double cpy, double x, double y);
}

/* Minimal std::exception & std::exception_ptr ABI declarations matching libSystem64.dylib */
namespace std {
class exception {
public:
	virtual ~exception() noexcept;
	virtual const char *what() const noexcept;
};
class runtime_error : public exception {
	const char *msg_;
public:
	explicit runtime_error(const char *m);
	~runtime_error() noexcept override;
	const char *what() const noexcept override;
};
class exception_ptr {
	void *ptr_;
public:
	exception_ptr() noexcept : ptr_(nullptr) {}
	exception_ptr(const exception_ptr &) noexcept;
	~exception_ptr();
	exception_ptr &operator=(const exception_ptr &) noexcept;
	explicit operator bool() const noexcept { return ptr_ != nullptr; }
};
exception_ptr current_exception() noexcept;
[[noreturn]] void rethrow_exception(exception_ptr);
}

@interface NSObject
+ (id)alloc;
- (id)init;
- (Class)class;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)s;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)l;
+ (NSData *)dataWithContentsOfFile:(NSString *)path;
- (const void *)bytes;
- (NSUInteger)length;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)s;
- (NSString *)path;
@end
@interface NSURLRequest : NSObject
+ (NSURLRequest *)requestWithURL:(NSURL *)u;
@end
@interface NSMutableURLRequest : NSURLRequest
+ (NSMutableURLRequest *)requestWithURL:(NSURL *)u;
- (void)setHTTPMethod:(NSString *)m;
- (void)setValue:(NSString *)v forHTTPHeaderField:(NSString *)f;
@end
@interface NSHTTPURLResponse : NSObject
- (NSInteger)statusCode;
- (NSString *)MIMEType;
- (NSString *)textEncodingName;
- (long long)expectedContentLength;
@end
@interface NSProgress : NSObject
+ (NSProgress *)progressWithTotalUnitCount:(int64_t)unitCount;
- (int64_t)totalUnitCount;
- (int64_t)completedUnitCount;
- (void)setCompletedUnitCount:(int64_t)v;
- (double)fractionCompleted;
- (void)cancel;
- (BOOL)isCancelled;
- (BOOL)isFinished;
@end
@interface NSURLSessionDataTask : NSObject
- (void)resume;
@end
@interface NSURLSessionUploadTask : NSURLSessionDataTask
@end
@interface NSURLSessionDownloadTask : NSURLSessionDataTask
@end
@interface NSURLSession : NSObject
+ (NSURLSession *)sharedSession;
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)req fromData:(NSData *)bodyData completionHandler:(void (^)(NSData *, NSHTTPURLResponse *, id))comp;
- (NSURLSessionDownloadTask *)downloadTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSURL *, NSHTTPURLResponse *, id))comp;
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
- (CGRect)frame;
- (CGSize)sizeThatFits:(CGSize)size;
- (void)sizeToFit;
- (void)drawInContext:(CGContext *)ctx;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end
@interface UIScrollView : UIView
- (void)setContentOffsetX:(int)x y:(int)y;
- (int)contentOffsetX;
- (int)contentOffsetY;
- (void)scrollRectToVisible:(CGRect)rect animated:(BOOL)animated;
@end

static int g_con = -1;
static void con_puts(const char *s) {
	if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s));
}

/* ==== Phase 1: X25519 (RFC 7748 §6.1), HKDF-SHA256 (RFC 5869 §A.1), SHA3-256/512, mmap/getline/ungetc/wchar ==== */
static int phase1_kex_kdf_sha3(void) {
	static const uint8_t s_a[32] = {
		0x77,0x07,0x6d,0x0a,0x73,0x18,0xa5,0x7d,0x3c,0x16,0xc1,0x72,0x51,0xb2,0x66,0x45,
		0xdf,0x4c,0x2f,0x87,0xeb,0xc0,0x99,0x2a,0xb1,0x77,0xfb,0xa5,0x1d,0xb9,0x2c,0x2a
	};
	static const uint8_t s_b[32] = {
		0x5d,0xab,0x08,0x7e,0x62,0x4a,0x8a,0x4b,0x79,0xe1,0x7f,0x8b,0x83,0x80,0x0e,0xe6,
		0x6f,0x3b,0xb1,0x29,0x26,0x18,0xb6,0xfd,0x1c,0x2f,0x8b,0x27,0xff,0x88,0xe0,0xeb
	};
	static const uint8_t exp_pub_a[32] = {
		0x85,0x20,0xf0,0x09,0x89,0x30,0xa7,0x54,0x74,0x8b,0x7d,0xdc,0xb4,0x3e,0xf7,0x5a,
		0x0d,0xbf,0x3a,0x0d,0x26,0x38,0x1a,0xf4,0xeb,0xa4,0xa9,0x8e,0xaa,0x9b,0x4e,0x6a
	};
	static const uint8_t exp_pub_b[32] = {
		0xde,0x9e,0xdb,0x7d,0x7b,0x7d,0xc1,0xb4,0xd3,0x5b,0x61,0xc2,0xec,0xe4,0x35,0x37,
		0x3f,0x83,0x43,0xc8,0x5b,0x78,0x67,0x4d,0xad,0xfc,0x7e,0x14,0x6f,0x88,0x2b,0x4f
	};
	static const uint8_t exp_shared[32] = {
		0x4a,0x5d,0x9d,0x5b,0xa4,0xce,0x2d,0xe1,0x72,0x8e,0x3b,0xf4,0x80,0x35,0x0f,0x25,
		0xe0,0x7e,0x21,0xc9,0x47,0xd1,0x9e,0x33,0x76,0xf0,0x9b,0x3c,0x1e,0x16,0x17,0x42
	};
	uint8_t pub_a[32], pub_b[32], sh_a[32], sh_b[32];
	if (x25519_base(pub_a, s_a) != 0 || ios18_memcmp(pub_a, exp_pub_a, 32) != 0) return -1;
	if (x25519_base(pub_b, s_b) != 0 || ios18_memcmp(pub_b, exp_pub_b, 32) != 0) return -2;
	if (x25519(sh_a, s_a, pub_b) != 0 || ios18_memcmp(sh_a, exp_shared, 32) != 0) return -3;
	if (x25519(sh_b, s_b, pub_a) != 0 || ios18_memcmp(sh_b, exp_shared, 32) != 0) return -4;

	uint8_t ikm[22]; ios18_memset(ikm, 0x0b, sizeof(ikm));
	static const uint8_t salt[13] = { 0,1,2,3,4,5,6,7,8,9,10,11,12 };
	static const uint8_t info[10] = { 0xf0,0xf1,0xf2,0xf3,0xf4,0xf5,0xf6,0xf7,0xf8,0xf9 };
	static const uint8_t exp_prk[32] = {
		0x07,0x77,0x09,0x36,0x2c,0x2e,0x32,0xdf,0x0d,0xdc,0x3f,0x0d,0xc4,0x7b,0xba,0x63,
		0x90,0xb6,0xc7,0x3b,0xb5,0x0f,0x9c,0x31,0x22,0xec,0x84,0x4a,0xd7,0xc2,0xb3,0xe5
	};
	static const uint8_t exp_okm[42] = {
		0x3c,0xb2,0x5f,0x25,0xfa,0xac,0xd5,0x7a,0x90,0x43,0x4f,0x64,0xd0,0x36,0x2f,0x2a,
		0x2d,0x2d,0x0a,0x90,0xcf,0x1a,0x5a,0x4c,0x5d,0xb0,0x2d,0x56,0xec,0xc4,0xc5,0xbf,
		0x34,0x00,0x72,0x08,0xd5,0xb8,0x87,0x18,0x58,0x65
	};
	uint8_t prk[32], okm[42];
	if (hkdf_sha256_extract(salt, sizeof(salt), ikm, sizeof(ikm), prk) != 0 ||
	    ios18_memcmp(prk, exp_prk, 32) != 0) return -5;
	if (hkdf_sha256(salt, sizeof(salt), ikm, sizeof(ikm), info, sizeof(info), okm, sizeof(okm)) != 0 ||
	    ios18_memcmp(okm, exp_okm, 42) != 0) return -6;

	static const uint8_t exp_s3_256_e[32] = {
		0xa7,0xff,0xc6,0xf8,0xbf,0x1e,0xd7,0x66,0x51,0xc1,0x47,0x56,0xa0,0x61,0xd6,0x62,
		0xf5,0x80,0xff,0x4d,0xe4,0x3b,0x49,0xfa,0x82,0xd8,0x0a,0x4b,0x80,0xf8,0x43,0x4a
	};
	static const uint8_t exp_s3_256_abc[32] = {
		0x3a,0x98,0x5d,0xa7,0x4f,0xe2,0x25,0xb2,0x04,0x5c,0x17,0x2d,0x6b,0xd3,0x90,0xbd,
		0x85,0x5f,0x08,0x6e,0x3e,0x9d,0x52,0x5b,0x46,0xbf,0xe2,0x45,0x11,0x43,0x15,0x32
	};
	static const uint8_t exp_s3_512_abc[64] = {
		0xb7,0x51,0x85,0x0b,0x1a,0x57,0x16,0x8a,0x56,0x93,0xcd,0x92,0x4b,0x6b,0x09,0x6e,
		0x08,0xf6,0x21,0x82,0x74,0x44,0xf7,0x0d,0x88,0x4f,0x5d,0x02,0x40,0xd2,0x71,0x2e,
		0x10,0xe1,0x16,0xe9,0x19,0x2a,0xf3,0xc9,0x1a,0x7e,0xc5,0x76,0x47,0xe3,0x93,0x40,
		0x57,0x34,0x0b,0x4c,0xf4,0x08,0xd5,0xa5,0x65,0x92,0xf8,0x27,0x4e,0xec,0x53,0xf0
	};
	uint8_t d256[32], d512[64];
	if (sha3_256((const uint8_t *)"", 0, d256) != 0 || ios18_memcmp(d256, exp_s3_256_e, 32) != 0) return -7;
	if (sha3_256((const uint8_t *)"abc", 3, d256) != 0 || ios18_memcmp(d256, exp_s3_256_abc, 32) != 0) return -8;
	if (sha3_512((const uint8_t *)"abc", 3, d512) != 0 || ios18_memcmp(d512, exp_s3_512_abc, 64) != 0) return -9;

	/* POSIX mmap / mprotect / munmap */
	void *pg = mmap(nullptr, 4096, 3 /* RW */, 0x1002 /* PRIVATE|ANON */, -1, 0);
	if (pg == (void *)-1 || !pg) return -10;
	((uint32_t *)pg)[0] = 0x536c0de5u;
	if (mprotect(pg, 4096, 1 /* RO */) != 0) { munmap(pg, 4096); return -11; }
	if (((uint32_t *)pg)[0] != 0x536c0de5u) { munmap(pg, 4096); return -12; }
	if (munmap(pg, 4096) != 0) return -13;

	/* stdio ungetc + getline */
	const char *tp = "/tmp/c536_lines.txt";
	FILE *wf = fopen(tp, "w");
	if (!wf) return -14;
	fputs("line1\nsecond_line_536\n", wf);
	fclose(wf);
	FILE *rf = fopen(tp, "r");
	if (!rf) { sys_unlink(tp); return -15; }
	int ch = fgetc(rf);
	if (ch != 'l' || ungetc(ch, rf) != 'l') { fclose(rf); sys_unlink(tp); return -16; }
	char *line = nullptr; size_t cap = 0;
	long l1 = getline(&line, &cap, rf);
	long l2 = getline(&line, &cap, rf);
	int ok_gl = (l1 == 6 && line && l2 == 16 && ios18_strcmp(line, "second_line_536\n") == 0);
	if (line) ios18_free(line);
	fclose(rf);
	sys_unlink(tp);
	if (!ok_gl) return -17;

	/* wchar helpers */
	int wa[4] = { 'A', 'B', 'C', 0 }, wb[4];
	wmemset(wb, 0, 4);
	wmemcpy(wb, wa, 4);
	if (wcslen(wb) != 3 || wcscmp(wa, wb) != 0) return -18;

	con_puts("IOS18_CRYPTO64_KEX_KDF_SHA3_OK!");
	return 0;
}

/* ==== Phase 2: cross-pthread std::exception_ptr & libobjc64 method/image reflection ==== */
static void *exc_producer(void *arg) {
	std::exception_ptr *slot = (std::exception_ptr *)arg;
	try {
		throw std::runtime_error("cross_thread_536");
	} catch (const std::exception &) {
		*slot = std::current_exception();
	}
	return nullptr;
}
@interface Refl536 : NSObject
- (int)addA:(int)a b:(double)b;
@end
@implementation Refl536
- (int)addA:(int)a b:(double)b { return a + (int)b; }
@end

static int phase2_excptr_objc(void) {
	std::exception_ptr saved;
	uint64_t tid = 0;
	if (ios18_pthread_create(&tid, nullptr, exc_producer, &saved) != 0) return -20;
	ios18_pthread_join(tid, nullptr);
	if (!saved) return -21;

	std::exception_ptr copy = saved;
	int caught = 0;
	try {
		std::rethrow_exception(copy);
	} catch (const std::runtime_error &e) {
		if (ios18_strcmp(e.what(), "cross_thread_536") == 0) caught = 1;
	}
	if (!caught) return -22;

	/* Verify saved is still valid for a second rethrow after copy went through catch */
	caught = 0;
	try {
		std::rethrow_exception(saved);
	} catch (const std::exception &e) {
		if (ios18_strcmp(e.what(), "cross_thread_536") == 0) caught = 2;
	}
	if (caught != 2) return -23;

	void *m = class_getInstanceMethod([Refl536 class], sel_registerName("addA:b:"));
	if (!m) return -24;
	char rt[16], a0[16], a1[16], a2[16], a3[16];
	method_getReturnType(m, rt, sizeof(rt));
	method_getArgumentType(m, 0, a0, sizeof(a0));
	method_getArgumentType(m, 1, a1, sizeof(a1));
	method_getArgumentType(m, 2, a2, sizeof(a2));
	method_getArgumentType(m, 3, a3, sizeof(a3));
	if (rt[0] != 'i' || a0[0] != '@' || a1[0] != ':' || a2[0] != 'i' || a3[0] != 'd') return -25;

	const char *img = class_getImageName(objc_getClass("NSString"));
	if (!img || !ios18_strstr(img, "Foundation")) return -26;
	uint32_t nc = 0;
	const char **clsNames = objc_copyClassNamesForImage(img, &nc);
	int sawNS = 0;
	if (clsNames) {
		for (uint32_t i = 0; i < nc; i++) {
			if (clsNames[i] && ios18_strcmp(clsNames[i], "NSString") == 0) sawNS = 1;
		}
		ios18_free(clsNames);
	}
	if (nc == 0 || !sawNS) return -27;

	con_puts("IOS18_CRYPTO64_EXCPTR_OBJC_OK!");
	return 0;
}

/* ==== Phase 3: NSURLSession Upload/Download Tasks, NSHTTPURLResponse meta, NSProgress ==== */
static volatile int g_srv_up_ok = 0;
static void *http_536_srv(void *arg) {
	int ls = *(int *)arg;
	for (int iter = 0; iter < 2; iter++) {
		int c = sys_accept(ls, nullptr, nullptr);
		if (c < 0) break;
		char buf[512]; ios18_memset(buf, 0, sizeof(buf));
		long n = sys_read(c, buf, sizeof(buf) - 1);
		if (n > 0) {
			if (ios18_strstr(buf, "/upload536")) {
				if (ios18_strstr(buf, "UP536_PAYLOAD")) g_srv_up_ok = 1;
				static const char resp[] =
				    "HTTP/1.1 200 OK\r\nContent-Type: application/json; charset=utf-8\r\nContent-Length: 10\r\n\r\n{\"ok\":536}";
				(void)sys_write(c, resp, sizeof(resp) - 1);
			} else if (ios18_strstr(buf, "/dl536")) {
				static const char resp[] =
				    "HTTP/1.1 200 OK\r\nContent-Type: text/plain; charset=utf-8\r\nContent-Length: 13\r\n\r\nDOWNLOAD_536!";
				(void)sys_write(c, resp, sizeof(resp) - 1);
			}
		}
		sys_close(c);
	}
	return nullptr;
}

static int phase3_urldl_prog(void) {
	NSProgress *prog = [NSProgress progressWithTotalUnitCount:100];
	[prog setCompletedUnitCount:25];
	if ([prog totalUnitCount] != 100 || [prog completedUnitCount] != 25 ||
	    [prog fractionCompleted] < 0.24 || [prog fractionCompleted] > 0.26 || [prog isFinished]) return -40;
	[prog setCompletedUnitCount:100];
	if (![prog isFinished] || [prog isCancelled]) return -41;
	[prog cancel];
	if (![prog isCancelled]) return -42;

	int ls = sys_socket(2, 1, 0);
	if (ls < 0) return -43;
	int one = 1;
	(void)sys_setsockopt(ls, 0xffff, 0x0004, &one, sizeof(one));
	uint8_t sa[16]; ios18_memset(sa, 0, sizeof(sa));
	sa[0] = 16; sa[1] = 2; sa[2] = (uint8_t)(18536u >> 8); sa[3] = (uint8_t)(18536u & 0xffu);
	sa[4] = 127; sa[7] = 1;
	if (sys_bind(ls, sa, 16u) != 0 || sys_listen(ls, 4) != 0) { sys_close(ls); return -44; }
	uint64_t tid = 0;
	if (ios18_pthread_create(&tid, nullptr, http_536_srv, &ls) != 0) { sys_close(ls); return -45; }

	NSMutableURLRequest *ureq = [NSMutableURLRequest requestWithURL:[NSURL URLWithString:@"http://127.0.0.1:18536/upload536"]];
	[ureq setValue:@"text/plain" forHTTPHeaderField:@"Content-Type"];
	NSData *ubody = [NSData dataWithBytes:"UP536_PAYLOAD" length:13];
	void *sem1 = dispatch_semaphore_create(0);
	__block int up_ok = 0;
	[[[NSURLSession sharedSession] uploadTaskWithRequest:ureq fromData:ubody completionHandler:^(NSData *rd, NSHTTPURLResponse *rr, id re) {
		if (!re && rr && [rr statusCode] == 200 && [rr expectedContentLength] == 10 &&
		    [[rr MIMEType] isEqualToString:@"application/json"] &&
		    [[rr textEncodingName] isEqualToString:@"utf-8"] &&
		    rd && [rd length] == 10 && ios18_memcmp([rd bytes], "{\"ok\":536}", 10) == 0) up_ok = 1;
		dispatch_semaphore_signal(sem1);
	}] resume];
	dispatch_semaphore_wait(sem1, ~0ull);

	void *sem2 = dispatch_semaphore_create(0);
	__block int dl_ok = 0;
	[[[NSURLSession sharedSession] downloadTaskWithURL:[NSURL URLWithString:@"http://127.0.0.1:18536/dl536"] completionHandler:^(NSURL *loc, NSHTTPURLResponse *rr, id re) {
		if (!re && rr && [rr statusCode] == 200 && loc &&
		    [[rr MIMEType] isEqualToString:@"text/plain"]) {
			NSData *fd = [NSData dataWithContentsOfFile:[loc path]];
			if (fd && [fd length] == 13 && ios18_memcmp([fd bytes], "DOWNLOAD_536!", 13) == 0) dl_ok = 1;
			sys_unlink([[loc path] UTF8String]);
		}
		dispatch_semaphore_signal(sem2);
	}] resume];
	dispatch_semaphore_wait(sem2, ~0ull);

	ios18_pthread_join(tid, nullptr);
	sys_close(ls);
	if (!up_ok || !g_srv_up_ok || !dl_ok) return -46;

	con_puts("IOS18_CRYPTO64_URLDL_PROG_OK!");
	return 0;
}

/* ==== Phase 4: CGContextStrokeEllipseInRect / AddArc / AddQuadCurveToPoint, sizeToFit, scrollRectToVisible ==== */
static int phase4_cg2d_fb0(void) {
	void *cs = CGColorSpaceCreateDeviceRGB();
	void *bm = CGBitmapContextCreate(nullptr, 240, 16, 8, 240 * 4, cs, 0);
	if (!bm) return -60;
	CGContextSetRGBStrokeColor(bm, 0.2, 0.9, 1.0, 1.0);
	CGContextStrokeEllipseInRect(bm, (CGRect){ { 8, 1 }, { 40, 14 } });
	CGContextSetRGBStrokeColor(bm, 1.0, 0.5, 0.1, 1.0);
	CGContextBeginPath(bm);
	CGContextAddArc(bm, 90, 8, 6.0, 0.0, 3.14159265, 0);
	CGContextStrokePath(bm);
	CGContextSetRGBStrokeColor(bm, 0.9, 1.0, 0.2, 1.0);
	CGContextBeginPath(bm);
	CGContextMoveToPoint(bm, 130, 12);
	CGContextAddQuadCurveToPoint(bm, 170, 1, 210, 12);
	CGContextStrokePath(bm);
	uint8_t *px = (uint8_t *)CGBitmapContextGetData(bm);
	int lit = 0;
	for (int i = 0; i < 240 * 16; i++) if (px[i * 4 + 3] > 0) lit++;
	void *img = CGBitmapContextCreateImage(bm);
	UIImage *uimg = [UIImage imageWithCGImage:img];
	CGImageRelease(img); CGContextRelease(bm); CGColorSpaceRelease(cs);
	if (lit < 20) return -61;

	UIView *v = [[UIView alloc] init];
	[v setFrame:(CGRect){ { 5, 2 }, { 100, 12 } }];
	[v sizeToFit];
	CGSize sf = [v sizeThatFits:(CGSize){ 50, 50 }];
	if (sf.width != 100.0 || sf.height != 12.0 || [v frame].size.width != 100.0) return -62;

	UIScrollView *sv = [[UIScrollView alloc] init];
	[sv setFrame:(CGRect){ { 0, 0 }, { 100, 16 } }];
	[sv setContentOffsetX:0 y:0];
	[sv scrollRectToVisible:(CGRect){ { 120, 0 }, { 40, 16 } } animated:NO];
	if ([sv contentOffsetX] != 60) return -63;
	[sv scrollRectToVisible:(CGRect){ { 10, 0 }, { 20, 16 } } animated:NO];
	if ([sv contentOffsetX] != 10) return -64;

	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrame:(CGRect){ { 0, 0 }, { 240, 16 } }];
	[iv setImage:uimg];
	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[iv drawInContext:fb];
	if ([fb presentAndVerify] != 0) return -65;

	con_puts("IOS18_CRYPTO64_CG2D_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_kex_kdf_sha3()) != 0) { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_excptr_objc()) != 0)  { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_urldl_prog()) != 0)   { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if ((rc = phase4_cg2d_fb0()) != 0)     { sys_close(g_con); return 0xc0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
