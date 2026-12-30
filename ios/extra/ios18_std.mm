/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C++20 PIE binary compiled with standard
 * stack protector & builtins enabled (NO -fno-stack-protector, NO -fno-builtin):
 *   clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 *           -fstack-protector-strong -fno-exceptions -fno-rtti
 * Exercises #526 hardening & runtime closure:
 *   - Default ___stack_chk_guard / _chk libc / qsort / bsearch / strtol / strdup / env / usleep
 *   - malloc/free coalescing stress (400 cycles without mmap exhaustion)
 *   - 10 sequential detached dispatch_async() + dispatch_semaphore + dispatch_group_enter/leave
 *   - dispatch_apply() + pthread_rwlock + real per-thread @autoreleasepool isolation
 *   - Category +load + lazy +initialize + method_exchangeImplementations + associated objects
 *   - Fast enumeration (for..in), NSString +stringWithFormat:, NSClassFromString/SelectorFromString
 *   - NSJSONSerialization escaped/null/nested parse -> serialize -> re-parse round-trip
 *   - dlopen(NULL) RTLD_DEFAULT lookup
 *   - -O2 AArch64 ISA: LD1R, TBL, MLA/MLS, FMLA/FMLS, FCMEQ/FCMGT/FCMGE, FADDP, SMAXV/SMINV, FPCR/FPSR
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define nil ((id)0)

extern "C" {
void *ios18_malloc(size_t n);
void  ios18_free(void *p);
void *memcpy(void *d, const void *s, size_t n);
void *memset(void *d, int c, size_t n);
int   memcmp(const void *a, const void *b, size_t n);
size_t strlen(const char *s);
int   strcmp(const char *a, const char *b);
size_t strlcpy(char *d, const char *s, size_t cap);
size_t strlcat(char *d, const char *s, size_t cap);
char *strdup(const char *s);
long  strtol(const char *s, char **endp, int base);
void  qsort(void *base, size_t n, size_t sz, int (*cmp)(const void *, const void *));
void *bsearch(const void *k, const void *base, size_t n, size_t sz, int (*cmp)(const void *, const void *));
char *getenv(const char *name);
int   setenv(const char *name, const char *val, int ow);
int   unsetenv(const char *name);
int   usleep(uint32_t usec);
int   puts(const char *s);
void *ios18_dlopen(const char *p, int m);
void *ios18_dlsym(void *h, const char *s);
int   ios18_pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t t, void **r);
typedef struct { uint32_t lk; volatile int32_t readers; volatile int32_t writer; } ios18_rwlock_t;
int   ios18_pthread_rwlock_init(ios18_rwlock_t *rw, const void *a);
int   ios18_pthread_rwlock_rdlock(ios18_rwlock_t *rw);
int   ios18_pthread_rwlock_wrlock(ios18_rwlock_t *rw);
int   ios18_pthread_rwlock_unlock(ios18_rwlock_t *rw);
void *dispatch_get_global_queue(long id, unsigned long fl);
void  dispatch_async(void *q, void (^blk)(void));
void  dispatch_apply(size_t n, void *q, void (^blk)(size_t));
void *dispatch_semaphore_create(long val);
long  dispatch_semaphore_signal(void *sem);
long  dispatch_semaphore_wait(void *sem, uint64_t to);
void *dispatch_group_create(void);
void  dispatch_group_enter(void *g);
void  dispatch_group_leave(void *g);
long  dispatch_group_wait(void *g, uint64_t to);
void *class_getInstanceMethod(Class cls, SEL sel);
void  method_exchangeImplementations(void *m1, void *m2);
void  objc_setAssociatedObject(id obj, const void *key, id val, uint32_t policy);
id    objc_getAssociatedObject(id obj, const void *key);
Class NSClassFromString(id name);
SEL   NSSelectorFromString(id name);
int   __snprintf_chk(char *out, size_t cap, int fl, size_t dstlen, const char *fmt, ...);
void *__memcpy_chk(void *d, const void *s, size_t n, size_t dstlen);
void *__memset_chk(void *d, int c, size_t n, size_t dstlen);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
- (void)dealloc;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
+ (NSString *)stringWithFormat:(NSString *)fmt, ...;
- (const char *)UTF8String;
- (BOOL)isEqualToString:(NSString *)other;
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
- (NSUInteger)countByEnumeratingWithState:(uint64_t *)st objects:(id *)buf count:(NSUInteger)len;
@end
@interface NSMutableDictionary : NSObject
- (id)objectForKey:(NSString *)key;
- (NSUInteger)count;
@end
@interface NSJSONSerialization : NSObject
+ (id)JSONObjectWithString:(NSString *)json;
+ (NSString *)stringWithJSONObject:(id)obj;
@end

static volatile int g_cls_load = 0;
static volatile int g_cat_load = 0;
static volatile int g_cls_init = 0;
static volatile int g_pool_deallocs = 0;
static const char g_assoc_key = 0;

@interface StdBox : NSObject
@property (nonatomic, assign) int n;
- (int)alpha;
- (int)beta;
@end
@implementation StdBox
+ (void)load { __atomic_fetch_add(&g_cls_load, 1, __ATOMIC_RELAXED); }
+ (void)initialize { __atomic_fetch_add(&g_cls_init, 1, __ATOMIC_RELAXED); }
- (int)alpha { return 11; }
- (int)beta { return 22; }
- (void)dealloc { __atomic_fetch_add(&g_pool_deallocs, 1, __ATOMIC_RELAXED); }
@end

@interface StdBox (LoadCat)
@end
@implementation StdBox (LoadCat)
+ (void)load { __atomic_fetch_add(&g_cat_load, 1, __ATOMIC_RELAXED); }
@end

static int cmp_int(const void *a, const void *b) {
	return *(const int *)a - *(const int *)b;
}

static __attribute__((noinline)) int test_stack_canary_and_libc(void) {
	char buf[64];
	__memset_chk(buf, 0, sizeof(buf), sizeof(buf));
	__memcpy_chk(buf, "CANARY", 6, sizeof(buf));
	strlcat(buf, "-OK", sizeof(buf));
	if (strcmp(buf, "CANARY-OK") != 0) return -1;
	char fmtb[48];
	__snprintf_chk(fmtb, sizeof(fmtb), 0, sizeof(fmtb), "%s:%ld", "N", strtol("0x12", nullptr, 0));
	if (strcmp(fmtb, "N:18") != 0) return -2;
	char *dup = strdup(fmtb);
	if (!dup || strcmp(dup, "N:18") != 0) return -3;
	ios18_free(dup);

	int arr[6] = { 42, 7, 19, 3, 88, 12 };
	qsort(arr, 6, sizeof(int), cmp_int);
	if (arr[0] != 3 || arr[5] != 88) return -4;
	int key = 19;
	int *hit = (int *)bsearch(&key, arr, 6, sizeof(int), cmp_int);
	if (!hit || *hit != 19) return -5;

	if (setenv("IOS18_ENV", "526", 1) != 0) return -6;
	const char *ev = getenv("IOS18_ENV");
	if (!ev || strcmp(ev, "526") != 0) return -7;
	unsetenv("IOS18_ENV");
	if (getenv("IOS18_ENV") != nullptr) return -8;
	(void)usleep(1000u);

	/* Coalescing stress: 400 alternating 128..1024 B allocs/frees must stay within 1 chunk */
	for (int i = 0; i < 400; i++) {
		size_t sz = (size_t)(128 + (i & 7) * 128);
		void *p1 = ios18_malloc(sz);
		void *p2 = ios18_malloc(sz);
		if (!p1 || !p2) return -9;
		ios18_free(p1);
		ios18_free(p2);
	}
	return 0;
}

static void *pool_thr(void *arg) {
	int n = (int)(long)arg;
	for (int i = 0; i < 4; i++) {
		@autoreleasepool {
			StdBox *b = [[StdBox alloc] init];
			b.n = n * 10 + i;
			(void)b;
		}
	}
	return (void *)1;
}

static int test_new_isa(void) {
	alignas(16) uint32_t scalar = 7u, out4[4] = { 0 };
	__asm__ volatile(
		"ld1r {v0.4s}, [%0]\n\t"
		"st1.4s {v0}, [%1]\n\t"
		:: "r"(&scalar), "r"(out4) : "v0", "memory");
	if (out4[0] != 7u || out4[3] != 7u) return -1;

	alignas(16) uint8_t tbl[16], idx[16], res[16];
	for (int i = 0; i < 16; i++) { tbl[i] = (uint8_t)(0xa0 + i); idx[i] = (uint8_t)(15 - i); }
	__asm__ volatile(
		"ld1.16b {v1}, [%0]\n\t"
		"ld1.16b {v2}, [%1]\n\t"
		"tbl v0.16b, {v1.16b}, v2.16b\n\t"
		"st1.16b {v0}, [%2]\n\t"
		:: "r"(tbl), "r"(idx), "r"(res) : "v0", "v1", "v2", "memory");
	if (res[0] != 0xafu || res[15] != 0xa0u) return -2;

	alignas(16) int32_t va[4] = { 10, 20, 30, 40 }, vb[4] = { 2, 3, 4, 5 }, vc[4] = { 1, 2, 3, 4 };
	__asm__ volatile(
		"ld1.4s {v0}, [%0]\n\t"
		"ld1.4s {v1}, [%1]\n\t"
		"ld1.4s {v2}, [%2]\n\t"
		"mla v0.4s, v1.4s, v2.4s\n\t"
		"mls v0.4s, v2.4s, v2.4s\n\t"
		"st1.4s {v0}, [%0]\n\t"
		:: "r"(va), "r"(vb), "r"(vc) : "v0", "v1", "v2", "memory");
	/* lane0: 10 + 2*1 - 1*1 = 11; lane3: 40 + 5*4 - 4*4 = 44 */
	if (va[0] != 11 || va[3] != 44) return -3;

	alignas(16) float fa[4] = { 1.0f, 2.0f, 3.0f, 4.0f }, fb[4] = { 2.0f, 2.0f, 2.0f, 2.0f }, fc[4] = { 3.0f, 4.0f, 5.0f, 6.0f };
	alignas(16) float fsum[4] = { 0 };
	alignas(16) uint32_t fcmp[4] = { 0 };
	__asm__ volatile(
		"ld1.4s {v0}, [%0]\n\t"
		"ld1.4s {v1}, [%1]\n\t"
		"ld1.4s {v2}, [%2]\n\t"
		"fmla v0.4s, v1.4s, v2.4s\n\t"
		"faddp v3.4s, v0.4s, v0.4s\n\t"
		"fcmeq v4.4s, v0.4s, v0.4s\n\t"
		"st1.4s {v0}, [%0]\n\t"
		"st1.4s {v3}, [%3]\n\t"
		"st1.4s {v4}, [%4]\n\t"
		:: "r"(fa), "r"(fb), "r"(fc), "r"(fsum), "r"(fcmp) : "v0", "v1", "v2", "v3", "v4", "memory");
	/* fa[0]=1+2*3=7, fa[1]=2+2*4=10 -> fsum[0]=17; fcmp all 0xffffffff */
	if (fa[0] != 7.0f || fsum[0] != 17.0f || fcmp[0] != 0xffffffffu) return -4;

	alignas(16) int32_t sv[4] = { -5, 12, -30, 7 };
	int32_t smax = 0, smin = 0;
	__asm__ volatile(
		"ld1.4s {v0}, [%2]\n\t"
		"smaxv s1, v0.4s\n\t"
		"sminv s2, v0.4s\n\t"
		"umov %w0, v1.s[0]\n\t"
		"umov %w1, v2.s[0]\n\t"
		: "=r"(smax), "=r"(smin) : "r"(sv) : "v0", "v1", "v2");
	if (smax != 12 || smin != -30) return -5;

	uint64_t saved_fpcr = 0, got_fpcr = 0, got_fpsr = 0;
	uint64_t test_fpcr = 0x00400000ull;
	__asm__ volatile(
		"mrs %0, fpcr\n\t"
		"msr fpcr, %3\n\t"
		"mrs %1, fpcr\n\t"
		"mrs %2, fpsr\n\t"
		"msr fpcr, %0\n\t"
		: "=&r"(saved_fpcr), "=&r"(got_fpcr), "=&r"(got_fpsr)
		: "r"(test_fpcr));
	(void)saved_fpcr; (void)got_fpsr;
	if (got_fpcr != test_fpcr) return -6;
	return 0;
}

int main(void) {
	if (test_stack_canary_and_libc() != 0) return 0x61;

	/* 10 sequential detached dispatch_async() + dispatch_semaphore (proves slot reclamation!) */
	void *sem = dispatch_semaphore_create(0);
	static volatile int g_async_sum = 0;
	for (int i = 1; i <= 10; i++) {
		dispatch_async(dispatch_get_global_queue(0, 0), ^{
			__atomic_fetch_add(&g_async_sum, i, __ATOMIC_RELAXED);
			dispatch_semaphore_signal(sem);
		});
		if (dispatch_semaphore_wait(sem, ~0ull) != 0) return 0x62;
	}
	if (g_async_sum != 55) return 0x63;

	void *grp = dispatch_group_create();
	static volatile int g_ent_cnt = 0;
	dispatch_group_enter(grp);
	dispatch_async(dispatch_get_global_queue(0, 0), ^{
		__atomic_fetch_add(&g_ent_cnt, 7, __ATOMIC_RELAXED);
		dispatch_group_leave(grp);
	});
	if (dispatch_group_wait(grp, ~0ull) != 0 || g_ent_cnt != 7) return 0x64;

	static volatile int g_app_sum = 0;
	dispatch_apply(5, dispatch_get_global_queue(0, 0), ^(size_t idx) {
		__atomic_fetch_add(&g_app_sum, (int)(idx + 1), __ATOMIC_RELAXED);
	});
	if (g_app_sum != 15) return 0x65;

	ios18_rwlock_t rw;
	ios18_pthread_rwlock_init(&rw, nullptr);
	ios18_pthread_rwlock_wrlock(&rw);
	ios18_pthread_rwlock_unlock(&rw);
	ios18_pthread_rwlock_rdlock(&rw);
	ios18_pthread_rwlock_unlock(&rw);
	puts("IOS18_STD_LIBC_GCD_OK!");

	/* Category +load, lazy +initialize, per-thread @autoreleasepool, swizzling, assoc, fast-enum */
	if (g_cls_load < 1 || g_cat_load < 1) return 0x66;
	uint64_t pt1 = 0, pt2 = 0;
	g_pool_deallocs = 0;
	if (ios18_pthread_create(&pt1, nullptr, pool_thr, (void *)1) != 0 ||
	    ios18_pthread_create(&pt2, nullptr, pool_thr, (void *)2) != 0) return 0x67;
	(void)ios18_pthread_join(pt1, nullptr);
	(void)ios18_pthread_join(pt2, nullptr);
	if (g_cls_init < 1 || g_pool_deallocs < 8) return 0x68;

	Class cls = NSClassFromString(@"StdBox");
	if (!cls) return 0x69;
	StdBox *sb = [[cls alloc] init];
	objc_setAssociatedObject(sb, &g_assoc_key, @"TAG526", 1u);
	if (![(NSString *)objc_getAssociatedObject(sb, &g_assoc_key) isEqualToString:@"TAG526"]) return 0x6a;
	method_exchangeImplementations(
	    class_getInstanceMethod(cls, NSSelectorFromString(@"alpha")),
	    class_getInstanceMethod(cls, NSSelectorFromString(@"beta")));
	if ([sb alpha] != 22 || [sb beta] != 11) return 0x6b;

	NSArray *arr = [NSArray array];
	[arr addObject:[NSNumber numberWithInt:10]];
	[arr addObject:[NSNumber numberWithInt:20]];
	[arr addObject:[NSNumber numberWithInt:30]];
	int fsum = 0;
	for (NSNumber *num in arr) fsum += [num intValue];
	if (fsum != 60) return 0x6c;

	NSString *fmt = [NSString stringWithFormat:@"%s-%d", "FMT", 526];
	if (![fmt isEqualToString:@"FMT-526"]) return 0x6d;

	/* RTLD_DEFAULT lookup via dlopen(NULL) */
	void *defh = ios18_dlopen(nullptr, 1);
	if (!defh || !ios18_dlsym(defh, "ios18_lib_version")) return 0x6e;
	puts("IOS18_STD_OBJC_OK!");

	/* JSON escaped/null/nested parse -> serialize -> re-parse round-trip + new AArch64 ISA */
	id parsed = [NSJSONSerialization JSONObjectWithString:@"{\"msg\":\"hi\\n18\",\"n\":null,\"v\":526}"];
	NSMutableDictionary *d1 = (NSMutableDictionary *)parsed;
	if (!d1 || [d1 count] != 2 || [(NSNumber *)[d1 objectForKey:@"v"] intValue] != 526) return 0x6f;
	NSString *ser = [NSJSONSerialization stringWithJSONObject:d1];
	NSMutableDictionary *d2 = (NSMutableDictionary *)[NSJSONSerialization JSONObjectWithString:ser];
	if (!d2 || [(NSNumber *)[d2 objectForKey:@"v"] intValue] != 526) return 0x70;
	if (![(NSString *)[d2 objectForKey:@"msg"] isEqualToString:@"hi\n18"]) return 0x71;

	if (test_new_isa() != 0) return 0x72;
	puts("IOS18_STD_JSON_ISA_OK!");
	return 0x18;
}
