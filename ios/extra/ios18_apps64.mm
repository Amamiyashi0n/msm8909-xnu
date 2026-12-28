/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C++20 PIE verification app for #528:
 *   clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 *           -fstack-protector-strong -fno-exceptions -fno-rtti
 * Covers real-world gaps closed in #528:
 *   - Real XNU /tmp stdio (fopen/fwrite/fseek/ftell/fread/fgets/fprintf/fclose/remove)
 *   - Pure IEEE-754 libm (sqrt/fabs/floor/ceil/round/fmod/sin/cos/exp/log/pow)
 *   - ctype, string search (memchr/strchr/strrchr/strstr/strtok_r), strtoll/strtoull
 *   - Real pthread_cond_timedwait ETIMEDOUT (60) deadline behavior
 *   - dyld RTLD_NEXT, dlerror(), _dyld_get_image_name(), _dyld_get_image_vmaddr_slide()
 *   - libobjc concurrent +initialize barrier, @protocol conformance, objc_copyClassList, sel_isEqual
 *   - Foundation NSFileManager, NSUserDefaults JSON persistence, NSProcessInfo, NSBundle,
 *     NSString path/case/trim/doubleValue/boolValue/dataUsingUTF8Encoding,
 *     NSMutableArray first/last/indexOf/insert/replace/sortUsingComparator,
 *     NSMutableDictionary allValues/removeAllObjects, NSData file I/O
 *   - AArch64 -O2 ISA: MOVI/MVNI/ORR/BIC imm, XTN/XTN2/SQXTN/UQXTN, SHRN/SHRN2,
 *                      EXTR/ROR, PMULL, TBX, LD3/ST3, LD4/ST4, LDARB/STLRB/LDARH/STLRH
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef unsigned long uintptr_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define nil ((id)0)

struct ios18_file;
typedef struct ios18_file FILE;
typedef struct { uint32_t _os_unfair_lock_opaque; } os_unfair_lock;
typedef struct { os_unfair_lock lk; } ios18_mutex_t;
typedef struct { volatile uint32_t seq; } ios18_cond_t;

extern "C" {
FILE *fopen(const char *path, const char *mode);
int   fclose(FILE *fp);
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *fp);
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *fp);
char *fgets(char *buf, int size, FILE *fp);
int   fseek(FILE *fp, long off, int whence);
long  ftell(FILE *fp);
void  rewind(FILE *fp);
int   fprintf(FILE *fp, const char *fmt, ...);
int   remove(const char *p);

double fabs(double x);
double sqrt(double x);
double floor(double x);
double ceil(double x);
double round(double x);
double fmod(double x, double y);
double sin(double x);
double cos(double x);
double exp(double x);
double log(double x);
double pow(double x, double y);

int isdigit(int c);
int isxdigit(int c);
int isalpha(int c);
int isspace(int c);
int tolower(int c);
int toupper(int c);
void *memchr(const void *s, int c, size_t n);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strstr(const char *h, const char *n);
char *strtok_r(char *str, const char *delim, char **saveptr);
int   strcmp(const char *a, const char *b);
size_t strlen(const char *s);
long long strtoll(const char *s, char **endp, int base);
unsigned long long strtoull(const char *s, char **endp, int base);
void  ios18_free(void *p);
int   puts(const char *s);
void  exit(int status) __attribute__((noreturn));
int   sys_gettimeofday(int64_t tv[2]);

int ios18_pthread_mutex_init(ios18_mutex_t *m, const void *a);
int ios18_pthread_mutex_lock(ios18_mutex_t *m);
int ios18_pthread_mutex_unlock(ios18_mutex_t *m);
int ios18_pthread_cond_init(ios18_cond_t *c, const void *a);
int ios18_pthread_cond_timedwait(ios18_cond_t *c, ios18_mutex_t *m, const int64_t absts[2]);
int ios18_pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg);
int ios18_pthread_join(uint64_t t, void **r);
int ios18_sched_yield(void);

void *ios18_dlsym(void *h, const char *s);
const char *ios18_dlerror(void);
const char *_dyld_get_image_name(uint32_t idx);
long _dyld_get_image_vmaddr_slide(uint32_t idx);

const char *protocol_getName(const void *proto);
const void *objc_getProtocol(const char *name);
int class_conformsToProtocol(Class cls, const void *proto);
const char *class_getName(Class cls);
Class *objc_copyClassList(uint32_t *outCount);
int sel_isEqual(SEL lhs, SEL rhs);
SEL sel_registerName(const char *name);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
+ (Class)class;
- (id)init;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
+ (NSString *)stringWithFormat:(NSString *)fmt, ...;
- (id)initWithFormat:(NSString *)fmt, ...;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (NSString *)stringByAppendingPathComponent:(NSString *)comp;
- (NSString *)stringByDeletingLastPathComponent;
- (NSString *)lastPathComponent;
- (NSString *)uppercaseString;
- (NSString *)lowercaseString;
- (NSString *)stringByTrimmingWhitespace;
- (id)dataUsingUTF8Encoding;
- (double)doubleValue;
- (BOOL)boolValue;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
- (int)intValue;
@end
@interface NSArray : NSObject
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
@end
@interface NSMutableArray : NSArray
+ (NSMutableArray *)array;
- (id)firstObject;
- (id)lastObject;
- (NSUInteger)indexOfObject:(id)obj;
- (void)insertObject:(id)obj atIndex:(NSUInteger)idx;
- (void)replaceObjectAtIndex:(NSUInteger)idx withObject:(id)obj;
- (void)sortUsingComparator:(id)cmpBlock;
@end
@interface NSMutableDictionary : NSObject
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)val forKey:(NSString *)key;
- (id)objectForKey:(NSString *)key;
- (NSArray *)allValues;
- (void)removeAllObjects;
- (NSUInteger)count;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)bytes length:(NSUInteger)len;
+ (NSData *)dataWithContentsOfFile:(NSString *)path;
- (const void *)bytes;
- (NSUInteger)length;
- (BOOL)isEqualToData:(NSData *)other;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAux;
@end
@interface NSFileManager : NSObject
+ (NSFileManager *)defaultManager;
- (BOOL)fileExistsAtPath:(NSString *)path;
- (NSData *)contentsAtPath:(NSString *)path;
- (BOOL)createFileAtPath:(NSString *)path contents:(NSData *)data attributes:(id)attrs;
- (BOOL)createDirectoryAtPath:(NSString *)path;
- (BOOL)removeItemAtPath:(NSString *)path;
@end
@interface NSUserDefaults : NSObject
+ (NSUserDefaults *)standardUserDefaults;
- (void)setObject:(id)val forKey:(NSString *)key;
- (id)objectForKey:(NSString *)key;
- (void)setInteger:(NSInteger)v forKey:(NSString *)key;
- (NSInteger)integerForKey:(NSString *)key;
- (void)setBool:(BOOL)b forKey:(NSString *)key;
- (BOOL)boolForKey:(NSString *)key;
- (void)removeObjectForKey:(NSString *)key;
- (BOOL)synchronize;
- (void)reload;
@end
@interface NSProcessInfo : NSObject
+ (NSProcessInfo *)processInfo;
- (NSString *)operatingSystemVersionString;
- (NSUInteger)processorCount;
- (int)processIdentifier;
@end
@interface NSBundle : NSObject
+ (NSBundle *)mainBundle;
- (NSString *)bundlePath;
- (NSString *)resourcePath;
- (NSString *)bundleIdentifier;
@end

static volatile int g_init_done_flag = 0;
static volatile int g_init_calls = 0;
static volatile int g_saw_uninit = 0;

@protocol Msm528Proto
- (int)codecId;
@end

@interface BarrierInit528 : NSObject <Msm528Proto>
+ (int)readFlag;
- (int)codecId;
@end
@implementation BarrierInit528
+ (void)initialize {
	__atomic_fetch_add(&g_init_calls, 1, __ATOMIC_RELAXED);
	for (int i = 0; i < 4; i++) (void)ios18_sched_yield();
	__atomic_store_n(&g_init_done_flag, 528, __ATOMIC_RELEASE);
}
+ (int)readFlag { return __atomic_load_n(&g_init_done_flag, __ATOMIC_ACQUIRE); }
- (int)codecId { return 528; }
@end

static void *race_init_worker(void *arg) {
	(void)arg;
	if ([BarrierInit528 readFlag] != 528) __atomic_fetch_add(&g_saw_uninit, 1, __ATOMIC_RELAXED);
	return (void *)0;
}

static int test_isa528(void) {
	/* MOVI / MVNI / ORR imm / BIC imm */
	alignas(16) uint32_t m_out[4] = { 0 }, n_out[4] = { 0 };
	__asm__ volatile(
		"movi v0.4s, #0x12, lsl #16\n\t"
		"orr v0.4s, #0x34, lsl #8\n\t"
		"orr v0.4s, #0x3f\n\t"
		"bic v0.4s, #0x0f\n\t"
		"mvni v1.4s, #0x55\n\t"
		"st1.4s {v0}, [%0]\n\t"
		"st1.4s {v1}, [%1]\n\t"
		:: "r"(m_out), "r"(n_out) : "v0", "v1", "memory");
	if (m_out[0] != 0x00123430u || m_out[3] != 0x00123430u || n_out[0] != 0xffffffaau) return -1;

	/* XTN / XTN2 / SQXTN / UQXTN / SHRN / SHRN2 */
	alignas(16) int32_t src_s[4] = { 0x00010203, -40000, 50000, 0x00001234 };
	alignas(16) uint16_t xtn_o[8] = { 0 }, shrn_o[8] = { 0 };
	alignas(16) int16_t sq_o[4] = { 0 };
	alignas(16) uint16_t uq_o[4] = { 0 };
	__asm__ volatile(
		"ld1.4s {v0}, [%0]\n\t"
		"xtn v1.4h, v0.4s\n\t"
		"xtn2 v1.8h, v0.4s\n\t"
		"sqxtn v2.4h, v0.4s\n\t"
		"uqxtn v3.4h, v0.4s\n\t"
		"shrn v4.4h, v0.4s, #8\n\t"
		"shrn2 v4.8h, v0.4s, #8\n\t"
		"st1.8h {v1}, [%1]\n\t"
		"st1.4h {v2}, [%2]\n\t"
		"st1.4h {v3}, [%3]\n\t"
		"st1.8h {v4}, [%4]\n\t"
		:: "r"(src_s), "r"(xtn_o), "r"(sq_o), "r"(uq_o), "r"(shrn_o)
		: "v0", "v1", "v2", "v3", "v4", "memory");
	if (xtn_o[0] != 0x0203u || xtn_o[4] != 0x0203u || xtn_o[7] != 0x1234u) return -2;
	if (sq_o[1] != -32768 || sq_o[2] != 32767 || uq_o[2] != 50000u) return -3;
	if (shrn_o[0] != 0x0102u || shrn_o[4] != 0x0102u || shrn_o[7] != 0x0012u) return -4;

	/* EXTR / ROR */
	uint32_t w_a = 0x11223344u, w_b = 0x55667788u, w_r = 0u;
	uint64_t x_a = 0x0123456789abcdefull, x_r = 0ull;
	__asm__ volatile(
		"extr %w0, %w2, %w3, #8\n\t"
		"extr %1, %4, %4, #16\n\t"
		: "=r"(w_r), "=r"(x_r) : "r"(w_a), "r"(w_b), "r"(x_a));
	if (w_r != 0x44556677u || x_r != 0xcdef0123456789abull) return -5;

	/* PMULL (carry-less polynomial multiply 8b -> 8h) */
	alignas(16) uint8_t pa[8] = { 0x03, 0x05, 0, 0, 0, 0, 0, 0 };
	alignas(16) uint8_t pb[8] = { 0x05, 0x07, 0, 0, 0, 0, 0, 0 };
	alignas(16) uint16_t po[8] = { 0 };
	__asm__ volatile(
		"ld1.8b {v0}, [%0]\n\t"
		"ld1.8b {v1}, [%1]\n\t"
		"pmull v2.8h, v0.8b, v1.8b\n\t"
		"st1.8h {v2}, [%2]\n\t"
		:: "r"(pa), "r"(pb), "r"(po) : "v0", "v1", "v2", "memory");
	/* (x+1)*(x^2+1) = x^3+x^2+x+1 = 0x0f; (x^2+1)*(x^2+x+1) = x^4+x^3+x+1 = 0x1b */
	if (po[0] != 0x000fu || po[1] != 0x001bu) return -6;

	/* TBX (preserves dst bytes where idx >= 16) */
	alignas(16) uint8_t tbl[16] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25 };
	alignas(16) uint8_t idx[16] = { 1, 20, 3, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	alignas(16) uint8_t dst[16] = { 99, 88, 77, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	__asm__ volatile(
		"ld1.16b {v0}, [%0]\n\t"
		"ld1.16b {v1}, [%1]\n\t"
		"ld1.16b {v2}, [%2]\n\t"
		"tbx v2.16b, {v0.16b}, v1.16b\n\t"
		"st1.16b {v2}, [%2]\n\t"
		:: "r"(tbl), "r"(idx), "r"(dst) : "v0", "v1", "v2", "memory");
	if (dst[0] != 11u || dst[1] != 88u || dst[2] != 13u || dst[3] != 66u) return -7;

	/* LD3 / ST3 and LD4 / ST4 */
	alignas(16) uint32_t in3[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 }, out3[12] = { 0 };
	alignas(16) uint32_t in4[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 }, out4[16] = { 0 };
	__asm__ volatile(
		"ld3 {v0.4s, v1.4s, v2.4s}, [%0]\n\t"
		"st3 {v0.4s, v1.4s, v2.4s}, [%1]\n\t"
		"ld4 {v4.4s, v5.4s, v6.4s, v7.4s}, [%2]\n\t"
		"st4 {v4.4s, v5.4s, v6.4s, v7.4s}, [%3]\n\t"
		:: "r"(in3), "r"(out3), "r"(in4), "r"(out4)
		: "v0", "v1", "v2", "v4", "v5", "v6", "v7", "memory");
	if (out3[0] != 1u || out3[1] != 2u || out3[11] != 12u || out4[0] != 1u || out4[15] != 16u) return -8;

	/* LDARB / STLRB / LDARH / STLRH */
	volatile uint8_t bvar = 0u; uint32_t bv = 0x5au, br = 0u;
	volatile uint16_t hvar = 0u; uint32_t hv = 0x1234u, hr = 0u;
	__asm__ volatile(
		"stlrb %w2, [%1]\n\t"
		"ldarb %w0, [%1]\n\t"
		: "=r"(br) : "r"(&bvar), "r"(bv) : "memory");
	__asm__ volatile(
		"stlrh %w2, [%1]\n\t"
		"ldarh %w0, [%1]\n\t"
		: "=r"(hr) : "r"(&hvar), "r"(hv) : "memory");
	if (br != 0x5au || hr != 0x1234u) return -9;
	return 0;
}

int main(void) {
	/* 1. Real XNU /tmp stdio + libm + ctype/string + timed condvar */
	const char *sp = "/tmp/ios18_stdio528.txt";
	FILE *fp = fopen(sp, "w");
	if (!fp) return 0x91;
	fprintf(fp, "line=%d\nhex=0x%x\n", 528, 0x18u);
	(void)fclose(fp);
	fp = fopen(sp, "r");
	if (!fp) return 0x92;
	if (fseek(fp, 0, 2) != 0 || ftell(fp) <= 10) { (void)fclose(fp); return 0x93; }
	rewind(fp);
	char l1[64] = { 0 }, l2[64] = { 0 };
	if (!fgets(l1, sizeof(l1), fp) || !fgets(l2, sizeof(l2), fp)) { (void)fclose(fp); return 0x94; }
	(void)fclose(fp);
	(void)remove(sp);
	if (strcmp(l1, "line=528\n") != 0 || strcmp(l2, "hex=0x18\n") != 0) return 0x95;

	if (fabs(sqrt(25.0) - 5.0) > 1e-12 || floor(2.9) != 2.0 || ceil(2.1) != 3.0 || round(2.6) != 3.0) return 0x96;
	if (fabs(fmod(7.5, 2.0) - 1.5) > 1e-12 || fabs(sin(0.0)) > 1e-12 || fabs(cos(0.0) - 1.0) > 1e-12) return 0x97;
	if (fabs(exp(1.0) - 2.718281828459) > 1e-9 || fabs(log(exp(2.5)) - 2.5) > 1e-9 || fabs(pow(2.0, 10.0) - 1024.0) > 1e-9) return 0x98;

	if (!isdigit('7') || !isxdigit('F') || !isalpha('z') || !isspace('\t') || tolower('A') != 'a' || toupper('q') != 'Q') return 0x99;
	char tokbuf[32] = "a,b:c"; char *save = nullptr;
	char *t1 = strtok_r(tokbuf, ",:", &save), *t2 = strtok_r(nullptr, ",:", &save), *t3 = strtok_r(nullptr, ",:", &save);
	if (!t1 || !t2 || !t3 || strcmp(t2, "b") != 0 || !strrchr("x/y/z", '/') || !memchr("abcd", 'c', 4)) return 0x9a;
	if (strtoll("-9876543210", nullptr, 10) != -9876543210ll || strtoull("0xffffffff00000018", nullptr, 16) != 0xffffffff00000018ull) return 0x9b;

	ios18_mutex_t mu; ios18_cond_t cv;
	ios18_pthread_mutex_init(&mu, nullptr);
	ios18_pthread_cond_init(&cv, nullptr);
	int64_t tv[2] = { 0, 0 }; (void)sys_gettimeofday(tv);
	int64_t deadline[2] = { tv[0], ((int64_t)(int32_t)tv[1] + 20000ll) * 1000ll };
	if (deadline[1] >= 1000000000ll) { deadline[0] += deadline[1] / 1000000000ll; deadline[1] %= 1000000000ll; }
	ios18_pthread_mutex_lock(&mu);
	int tw = ios18_pthread_cond_timedwait(&cv, &mu, deadline);
	ios18_pthread_mutex_unlock(&mu);
	if (tw != 60 /* ETIMEDOUT */) return 0x9c;
	puts("IOS18_APPS64_STDIO_MATH_OK!");

	/* 2. dyld RTLD_NEXT/dlerror/_dyld_get_image_name/slide + concurrent +initialize barrier + protocols */
	void *missing = ios18_dlsym((void *)0xfffffffffffffffeull, "__no_such_sym_528__");
	if (missing || !ios18_dlerror() || ios18_dlerror()) return 0x9d;
	if (!ios18_dlsym((void *)0xffffffffffffffffull /* RTLD_NEXT */, "ios18_lib_version")) return 0x9e;
	const char *im0 = _dyld_get_image_name(0);
	if (!im0 || !strstr(im0, "ios18_apps64") || _dyld_get_image_vmaddr_slide(1) == 0) return 0x9f;

	uint64_t rt1 = 0, rt2 = 0;
	if (ios18_pthread_create(&rt1, nullptr, race_init_worker, nullptr) != 0 ||
	    ios18_pthread_create(&rt2, nullptr, race_init_worker, nullptr) != 0) return 0xa0;
	(void)ios18_pthread_join(rt1, nullptr);
	(void)ios18_pthread_join(rt2, nullptr);
	if (g_init_calls != 1 || g_saw_uninit != 0) return 0xa1;

	const void *pr = objc_getProtocol("Msm528Proto");
	if (!pr || strcmp(protocol_getName(pr), "Msm528Proto") != 0 || !class_conformsToProtocol([BarrierInit528 class], pr)) return 0xa2;
	uint32_t cls_cnt = 0; Class *cls_list = objc_copyClassList(&cls_cnt);
	if (!cls_list || cls_cnt < 5u || !sel_isEqual(sel_registerName("codecId"), sel_registerName("codecId"))) return 0xa3;
	ios18_free(cls_list);
	puts("IOS18_APPS64_OBJC_DYLD_OK!");

	/* 3. Foundation NSFileManager, NSUserDefaults, NSProcessInfo, NSBundle & everyday collections/strings */
	NSProcessInfo *pi = [NSProcessInfo processInfo];
	if (![[pi operatingSystemVersionString] isEqualToString:@"18.0"] || [pi processorCount] < 1 || [pi processIdentifier] <= 0) return 0xa4;
	NSBundle *mb = [NSBundle mainBundle];
	if (![[mb bundlePath] isEqualToString:@"/extra"] || ![[mb bundleIdentifier] isEqualToString:@"com.msm8909.ios18compat"]) return 0xa5;

	NSString *p = [@"/tmp" stringByAppendingPathComponent:@"ios18_fm528"];
	if (![[p lastPathComponent] isEqualToString:@"ios18_fm528"] ||
	    ![[p stringByDeletingLastPathComponent] isEqualToString:@"/tmp"]) return 0xa6;
	NSString *fmt = [[NSString alloc] initWithFormat:@" %s-%d ", "Ok", 528];
	NSString *tr = [fmt stringByTrimmingWhitespace];
	if (![[tr uppercaseString] isEqualToString:@"OK-528"] || ![[tr lowercaseString] isEqualToString:@"ok-528"]) return 0xa7;
	if (fabs([@"18.5" doubleValue] - 18.5) > 1e-6 || ![@"YES" boolValue] || [@"no" boolValue]) return 0xa8;

	NSMutableArray *ma = [NSMutableArray array];
	[ma addObject:[NSNumber numberWithInt:30]];
	[ma addObject:[NSNumber numberWithInt:10]];
	[ma insertObject:[NSNumber numberWithInt:20] atIndex:1];
	[ma sortUsingComparator:^NSInteger(id a, id b) {
		int va = [(NSNumber *)a intValue], vb = [(NSNumber *)b intValue];
		return (va < vb) ? -1 : (va > vb) ? 1 : 0;
	}];
	if ([(NSNumber *)[ma firstObject] intValue] != 10 || [(NSNumber *)[ma lastObject] intValue] != 30) return 0xa9;
	[ma replaceObjectAtIndex:1 withObject:[NSNumber numberWithInt:25]];
	if ([ma indexOfObject:[ma objectAtIndex:1]] != 1) return 0xaa;

	NSMutableDictionary *md = [NSMutableDictionary dictionary];
	[md setObject:@"v1" forKey:@"k1"]; [md setObject:@"v2" forKey:@"k2"];
	if ([[md allValues] count] != 2) return 0xab;
	[md removeAllObjects];
	if ([md count] != 0) return 0xac;

	NSFileManager *fm = [NSFileManager defaultManager];
	NSData *payload = (NSData *)[@"MSM8909-IOS18-FM" dataUsingUTF8Encoding];
	if (![fm createDirectoryAtPath:p]) return 0xad;
	NSString *fp528 = [p stringByAppendingPathComponent:@"data.bin"];
	if (![fm createFileAtPath:fp528 contents:payload attributes:nil] || ![fm fileExistsAtPath:fp528]) return 0xae;
	NSData *readback = [fm contentsAtPath:fp528];
	if (!readback || ![readback isEqualToData:payload]) return 0xaf;
	(void)[fm removeItemAtPath:fp528]; (void)[fm removeItemAtPath:p];

	NSUserDefaults *ud = [NSUserDefaults standardUserDefaults];
	[ud setObject:@"iOS18" forKey:@"os"];
	[ud setInteger:528 forKey:@"ms"];
	[ud setBool:YES forKey:@"ok"];
	if (![ud synchronize]) return 0xb0;
	[ud removeObjectForKey:@"os"];
	[ud reload];
	if (![(NSString *)[ud objectForKey:@"os"] isEqualToString:@"iOS18"] || [ud integerForKey:@"ms"] != 528 || ![ud boolForKey:@"ok"]) return 0xb1;
	(void)[fm removeItemAtPath:@"/tmp/ios18_defaults.json"];
	puts("IOS18_APPS64_FOUND_FS_OK!");

	/* 4. New #528 AArch64 -O2 ISA */
	if (test_isa528() != 0) return 0xb2;
	puts("IOS18_APPS64_ISA_OK!");

	exit(0x18);
}
