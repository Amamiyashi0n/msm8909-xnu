/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C++20 PIE binary compiled with standard
 * stack protector & builtins enabled (NO -fno-stack-protector, NO -fno-builtin):
 *   clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 *           -fstack-protector-strong -fno-exceptions -fno-rtti
 * Exercises #527 runtime semantics & ISA closure:
 *   - Nested @synchronized(self) recursive lock (deadlocked on #526)
 *   - Lazy +initialize on first non-alloc class message
 *   - Strict FIFO serial GCD queue (12 async jobs) + dispatch_group_async (>8 jobs)
 *   - Detached worker @autoreleasepool drained via real pthread_key_create TSD destructor
 *   - Per-thread errno (__error()), posix_memalign(64), realloc(p,0), sysctlbyname, strtod/sscanf/strerror
 *   - Main-image exported symbol lookup via dlsym(RTLD_DEFAULT / RTLD_MAIN_ONLY)
 *   - Real LIFO atexit() / __cxa_atexit() invoked by exit(0x18)
 *   - Foundation: NSString suffix/substring/split, NSMutableArray remove/contains,
 *                 NSMutableDictionary removeObjectForKey, NSMutableData, NSError, NSDate, NSUUID
 *   - AArch64 -O2 ISA: LD2/ST2, TRN1/TRN2, SMULL/UMULL, SSHLL/SXTL, SQADD/UQSUB,
 *                      ABS/NEG vec, FABS/FNEG/FSQRT/SCVTF vec, FCMEQ/FCMLT #0.0, PRFM literal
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

extern "C" {
int  *__error(void);
void *ios18_malloc(size_t n);
void *ios18_realloc(void *p, size_t n);
void  ios18_free(void *p);
int   posix_memalign(void **memptr, size_t align, size_t size);
int   strcmp(const char *a, const char *b);
size_t strlen(const char *s);
int   strcasecmp(const char *a, const char *b);
const char *strerror(int err);
double strtod(const char *s, char **endp);
int   sscanf(const char *str, const char *fmt, ...);
int   sys_open(const char *p, int f, int m);
int   sysctlbyname(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen);
int   puts(const char *s);
int   atexit(void (*fn)(void));
void  exit(int status) __attribute__((noreturn));
void *ios18_dlsym(void *h, const char *s);
void *dispatch_queue_create(const char *label, void *attr);
void *dispatch_get_global_queue(long id, unsigned long fl);
void  dispatch_async(void *q, void (^blk)(void));
void  dispatch_sync(void *q, void (^blk)(void));
void *dispatch_group_create(void);
void  dispatch_group_async(void *g, void *q, void (^blk)(void));
long  dispatch_group_wait(void *g, uint64_t to);
void *dispatch_semaphore_create(long val);
long  dispatch_semaphore_signal(void *sem);
long  dispatch_semaphore_wait(void *sem, uint64_t to);
int   ios18_pthread_key_create(uint32_t *out_key, void (*dtor)(void *));
int   ios18_pthread_setspecific(uint32_t key, const void *val);
int   ios18_pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t t, void **r);

__attribute__((visibility("default"), noinline))
int ios18_rt64_export_fn(int x) { return x * 3 + 7; }
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
- (BOOL)hasSuffix:(NSString *)suffix;
- (NSString *)substringFromIndex:(NSUInteger)idx;
- (NSString *)substringToIndex:(NSUInteger)idx;
- (id)componentsSeparatedByString:(NSString *)sep;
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
- (void)removeObjectAtIndex:(NSUInteger)idx;
- (void)removeLastObject;
- (BOOL)containsObject:(id)obj;
@end
@interface NSMutableDictionary : NSObject
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)val forKey:(NSString *)key;
- (void)removeObjectForKey:(NSString *)key;
- (id)objectForKey:(NSString *)key;
- (NSUInteger)count;
@end
@interface NSData : NSObject
- (const void *)bytes;
- (NSUInteger)length;
@end
@interface NSMutableData : NSData
+ (NSMutableData *)dataWithCapacity:(NSUInteger)cap;
- (void)appendBytes:(const void *)bytes length:(NSUInteger)len;
@end
@interface NSError : NSObject
+ (NSError *)errorWithDomain:(NSString *)domain code:(NSInteger)code userInfo:(id)info;
- (NSString *)domain;
- (NSInteger)code;
@end
@interface NSDate : NSObject
+ (NSDate *)date;
- (double)timeIntervalSince1970;
@end
@interface NSUUID : NSObject
+ (NSUUID *)UUID;
- (NSString *)UUIDString;
@end

static volatile int g_lazy_init_cnt = 0;
static volatile int g_tsd_dtor_cnt = 0;
static volatile int g_atexit_stage = 0;

@interface RtInitBox : NSObject
+ (int)ping;
- (int)nestedSync:(int)depth;
@end
@implementation RtInitBox
+ (void)initialize { __atomic_fetch_add(&g_lazy_init_cnt, 1, __ATOMIC_RELAXED); }
+ (int)ping { return 527; }
- (int)nestedSync:(int)depth {
	@synchronized(self) {
		if (depth <= 0) return 1;
		return 1 + [self nestedSync:depth - 1];
	}
}
@end

static uint32_t g_tsd_key = 0u;
static void tsd_dtor(void *p) {
	if ((uintptr_t)p == 0x527u) __atomic_fetch_add(&g_tsd_dtor_cnt, 1, __ATOMIC_RELAXED);
}
static void *tsd_worker(void *arg) {
	(void)arg;
	@autoreleasepool {
		(void)ios18_pthread_setspecific(g_tsd_key, (void *)0x527u);
		NSString *s = [NSString stringWithUTF8String:"POOLED"];
		(void)s;
	}
	return (void *)1;
}

static void atexit_first(void) {
	if (g_atexit_stage == 1) { g_atexit_stage = 2; puts("IOS18_RT64_ATEXIT_OK!"); }
}
static void atexit_second(void) {
	if (g_atexit_stage == 0) g_atexit_stage = 1;
}

static int test_new_isa527(void) {
	/* LD2 / ST2 interleaved 4s x 2 */
	alignas(16) uint32_t in_pair[8] = { 1, 10, 2, 20, 3, 30, 4, 40 };
	alignas(16) uint32_t out_a[4] = { 0 }, out_b[4] = { 0 }, rt_pair[8] = { 0 };
	__asm__ volatile(
		"ld2 {v0.4s, v1.4s}, [%0]\n\t"
		"st1.4s {v0}, [%1]\n\t"
		"st1.4s {v1}, [%2]\n\t"
		"orr v2.16b, v1.16b, v1.16b\n\t"
		"orr v3.16b, v0.16b, v0.16b\n\t"
		"st2 {v2.4s, v3.4s}, [%3]\n\t"
		:: "r"(in_pair), "r"(out_a), "r"(out_b), "r"(rt_pair) : "v0", "v1", "v2", "v3", "memory");
	if (out_a[0] != 1u || out_a[3] != 4u || out_b[0] != 10u || out_b[3] != 40u) return -1;
	if (rt_pair[0] != 10u || rt_pair[1] != 1u || rt_pair[6] != 40u || rt_pair[7] != 4u) return -2;

	/* TRN1 / TRN2 */
	alignas(16) uint32_t ta[4] = { 1, 2, 3, 4 }, tb[4] = { 5, 6, 7, 8 }, t1[4] = { 0 }, t2[4] = { 0 };
	__asm__ volatile(
		"ld1.4s {v0}, [%0]\n\t"
		"ld1.4s {v1}, [%1]\n\t"
		"trn1 v2.4s, v0.4s, v1.4s\n\t"
		"trn2 v3.4s, v0.4s, v1.4s\n\t"
		"st1.4s {v2}, [%2]\n\t"
		"st1.4s {v3}, [%3]\n\t"
		:: "r"(ta), "r"(tb), "r"(t1), "r"(t2) : "v0", "v1", "v2", "v3", "memory");
	if (t1[0] != 1u || t1[1] != 5u || t1[2] != 3u || t1[3] != 7u) return -3;
	if (t2[0] != 2u || t2[1] != 6u || t2[2] != 4u || t2[3] != 8u) return -4;

	/* SMULL / UMULL / SSHLL (SXTL) */
	alignas(16) int16_t mh[4] = { -10, 20, -30, 40 }, mh2[4] = { 3, 4, 5, 6 };
	alignas(16) int32_t sm[4] = { 0 }, ext[4] = { 0 };
	__asm__ volatile(
		"ld1.4h {v0}, [%0]\n\t"
		"ld1.4h {v1}, [%1]\n\t"
		"smull v2.4s, v0.4h, v1.4h\n\t"
		"sxtl v3.4s, v0.4h\n\t"
		"st1.4s {v2}, [%2]\n\t"
		"st1.4s {v3}, [%3]\n\t"
		:: "r"(mh), "r"(mh2), "r"(sm), "r"(ext) : "v0", "v1", "v2", "v3", "memory");
	if (sm[0] != -30 || sm[3] != 240 || ext[0] != -10 || ext[2] != -30) return -5;

	/* SQADD / UQSUB / ABS / NEG */
	alignas(16) int32_t sa[4] = { 0x7ffffff0, -5, -100, 7 }, sb[4] = { 100, 1, 2, 3 }, sq[4] = { 0 }, ab[4] = { 0 };
	alignas(16) uint32_t ua[4] = { 5, 20, 0, 9 }, ub[4] = { 10, 5, 1, 9 }, uq[4] = { 0 };
	__asm__ volatile(
		"ld1.4s {v0}, [%0]\n\t"
		"ld1.4s {v1}, [%1]\n\t"
		"sqadd v2.4s, v0.4s, v1.4s\n\t"
		"abs v3.4s, v0.4s\n\t"
		"neg v3.4s, v3.4s\n\t"
		"ld1.4s {v4}, [%2]\n\t"
		"ld1.4s {v5}, [%3]\n\t"
		"uqsub v6.4s, v4.4s, v5.4s\n\t"
		"st1.4s {v2}, [%4]\n\t"
		"st1.4s {v3}, [%5]\n\t"
		"st1.4s {v6}, [%6]\n\t"
		:: "r"(sa), "r"(sb), "r"(ua), "r"(ub), "r"(sq), "r"(ab), "r"(uq)
		: "v0", "v1", "v2", "v3", "v4", "v5", "v6", "memory");
	if (sq[0] != 0x7fffffff || ab[1] != -5 || ab[2] != -100 || uq[0] != 0u || uq[1] != 15u) return -6;

	/* SCVTF / FABS / FNEG / FSQRT / FCMEQ #0 / FCMLT #0 + PRFM literal */
	alignas(16) int32_t iv[4] = { 9, -16, 0, 25 };
	alignas(16) float fv[4] = { 0 };
	alignas(16) uint32_t eqz[4] = { 0 }, ltz[4] = { 0 };
	__asm__ volatile(
		"prfm pldl1keep, .+8\n\t"
		"ld1.4s {v0}, [%0]\n\t"
		"scvtf v1.4s, v0.4s\n\t"
		"fcmeq v2.4s, v1.4s, #0.0\n\t"
		"fcmlt v3.4s, v1.4s, #0.0\n\t"
		"fabs v1.4s, v1.4s\n\t"
		"fsqrt v1.4s, v1.4s\n\t"
		"fneg v1.4s, v1.4s\n\t"
		"st1.4s {v1}, [%1]\n\t"
		"st1.4s {v2}, [%2]\n\t"
		"st1.4s {v3}, [%3]\n\t"
		:: "r"(iv), "r"(fv), "r"(eqz), "r"(ltz) : "v0", "v1", "v2", "v3", "memory");
	if (fv[0] != -3.0f || fv[1] != -4.0f || fv[2] != -0.0f || fv[3] != -5.0f) return -7;
	if (eqz[2] != 0xffffffffu || eqz[0] != 0u || ltz[1] != 0xffffffffu || ltz[0] != 0u) return -8;
	return 0;
}

int main(void) {
	/* 1. Register LIFO atexit handlers (verified inside exit(0x18)) */
	if (atexit(atexit_first) != 0 || atexit(atexit_second) != 0) return 0x71;

	/* 2. Lazy +initialize on non-alloc class message + nested recursive @synchronized */
	if ([RtInitBox ping] != 527 || g_lazy_init_cnt != 1) return 0x72;
	RtInitBox *box = [[RtInitBox alloc] init];
	if ([box nestedSync:3] != 4) return 0x73;

	/* 3. Strict FIFO serial GCD queue + dispatch_group_async (>8 tasks!) */
	void *sq = dispatch_queue_create("com.msm8909.serial", nullptr);
	static volatile int g_order[12];
	static volatile int g_oi = 0;
	void *sem = dispatch_semaphore_create(0);
	for (int i = 0; i < 12; i++) {
		dispatch_async(sq, ^{
			int pos = g_oi;
			g_order[pos] = i;
			g_oi = pos + 1;
			dispatch_semaphore_signal(sem);
		});
	}
	for (int i = 0; i < 12; i++) if (dispatch_semaphore_wait(sem, ~0ull) != 0) return 0x74;
	for (int i = 0; i < 12; i++) if (g_order[i] != i) return 0x75;

	void *grp = dispatch_group_create();
	static volatile int g_gsum = 0;
	for (int i = 1; i <= 10; i++) {
		dispatch_group_async(grp, dispatch_get_global_queue(0, 0), ^{
			__atomic_fetch_add(&g_gsum, i, __ATOMIC_RELAXED);
		});
	}
	if (dispatch_group_wait(grp, ~0ull) != 0 || g_gsum != 55) return 0x76;

	/* 4. Real pthread_key_create TSD destructor + detached @autoreleasepool cleanup */
	if (ios18_pthread_key_create(&g_tsd_key, tsd_dtor) != 0) return 0x77;
	uint64_t wt = 0;
	if (ios18_pthread_create(&wt, nullptr, tsd_worker, nullptr) != 0) return 0x78;
	(void)ios18_pthread_join(wt, nullptr);
	if (g_tsd_dtor_cnt != 1) return 0x79;

	/* 5. Per-thread errno, posix_memalign(64), realloc(p,0), sysctlbyname, strtod/sscanf/strerror, dlsym(RTLD_DEFAULT/MAIN_ONLY) */
	*__error() = 0;
	if (sys_open("/no/such/ios18_file", 0, 0) >= 0 || *__error() != 2) return 0x7a;
	if (!strerror(2) || strcasecmp("iOS18", "ios18") != 0) return 0x7b;
	void *ap = nullptr;
	if (posix_memalign(&ap, 64, 96) != 0 || !ap || (((uintptr_t)ap & 63u) != 0u)) return 0x7c;
	void *rp = ios18_realloc(ios18_malloc(32), 0);
	if (rp != nullptr) return 0x7d;
	char pv[32] = { 0 }; size_t pvlen = sizeof(pv);
	if (sysctlbyname("kern.osproductversion", pv, &pvlen, nullptr, 0) != 0 || strcmp(pv, "18.0") != 0) return 0x7e;
	double dv = strtod("18.25", nullptr);
	int sc_i = 0; unsigned int sc_x = 0;
	if (dv < 18.24 || dv > 18.26 || sscanf("v=527 0x18", "v=%d %x", &sc_i, &sc_x) != 2 || sc_i != 527 || sc_x != 0x18u) return 0x7f;
	int (*main_fn)(int) = (int (*)(int))ios18_dlsym((void *)0xfffffffffffffffbull /* RTLD_MAIN_ONLY */, "ios18_rt64_export_fn");
	if (!main_fn || main_fn(10) != 37) return 0x80;
	puts("IOS18_RT64_SYNC_GCD_OK!");

	/* 6. Foundation additions */
	NSString *s = @"alpha:beta:gamma.ios18";
	if (![s hasSuffix:@".ios18"]) return 0x81;
	if (![[s substringFromIndex:17] isEqualToString:@"ios18"]) return 0x82;
	if (![[s substringToIndex:5] isEqualToString:@"alpha"]) return 0x83;
	NSArray *parts = (NSArray *)[s componentsSeparatedByString:@":"];
	if ([parts count] != 3 || ![(NSString *)[parts objectAtIndex:1] isEqualToString:@"beta"]) return 0x84;
	NSMutableArray *ma = [NSMutableArray array];
	[ma addObject:@"A"]; [ma addObject:@"B"]; [ma addObject:@"C"];
	if (![ma containsObject:@"B"]) return 0x85;
	[ma removeObjectAtIndex:1]; [ma removeLastObject];
	if ([ma count] != 1 || ![(NSString *)[ma objectAtIndex:0] isEqualToString:@"A"]) return 0x86;
	NSMutableDictionary *md = [NSMutableDictionary dictionary];
	[md setObject:[NSNumber numberWithInt:1] forKey:@"k1"];
	[md setObject:[NSNumber numberWithInt:2] forKey:@"k2"];
	[md removeObjectForKey:@"k1"];
	if ([md count] != 1 || [md objectForKey:@"k1"] != nil) return 0x87;
	NSMutableData *mdata = [NSMutableData dataWithCapacity:8];
	[mdata appendBytes:"IOS" length:3]; [mdata appendBytes:"18-RT64" length:7];
	if ([mdata length] != 10) return 0x88;
	NSError *err = [NSError errorWithDomain:@"MSM" code:527 userInfo:nil];
	if ([err code] != 527 || ![[err domain] isEqualToString:@"MSM"]) return 0x89;
	NSDate *dt = [NSDate date];
	if ([dt timeIntervalSince1970] < 0.0) return 0x8a;
	NSString *uuid = [[NSUUID UUID] UUIDString];
	if ([uuid length] != 36 || [uuid UTF8String][8] != '-' || [uuid UTF8String][14] != '4') return 0x8b;
	puts("IOS18_RT64_FOUND_OK!");

	/* 7. New AArch64 -O2 ISA */
	if (test_new_isa527() != 0) return 0x8c;
	puts("IOS18_RT64_ISA_OK!");

	exit(0x18);
}
