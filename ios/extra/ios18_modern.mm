/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C++20 PIE binary compiled with:
 *   clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 * Exercises every #525 subsystem on 32-bit MSM8909 (4x Cortex-A7):
 *   - -O2 AArch64 codegen & fixes (LSR/BFI/DC ZVA/CRC32/LDSMAX/LDXP-STXP/FCCMP/LD1/ST1/AdvSIMD)
 *   - Real multi-core pthreads, os_unfair_lock, mutex/cond, dispatch_once, dispatch_group
 *   - Real Mach-O TLV thread_local variables across distinct guest threads (TPIDR_EL0)
 *   - Real ARC refcounting, dealloc, zeroing __weak, @autoreleasepool, Categories, +load
 *   - Heap-copied capturing __block Blocks (_Block_copy/_Block_release)
 *   - C++20 classes, virtual dispatch, lambdas, operator new/delete, __cxa_guard_*
 *   - dlopen + dladdr() symbol introspection on @rpath/ios18_plug64.dylib
 *   - NSJSONSerialization, NSMutableDictionary, NSNotificationCenter, NSRunLoop timer
 *   - UIControl/UITouch/UIButton hit-testing & action firing + ST7789 shadow FNV-1a
 *   - *at() VFS, readv/writev, getrlimit, statfs, clock_gettime, mach_timebase_info
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define nil ((id)0)

struct Dl_info { void *dli_fname; void *dli_fbase; const char *dli_sname; void *dli_saddr; };
struct os_unfair_lock { uint32_t _os_unfair_lock_opaque; };
struct iovec64 { void *iov_base; size_t iov_len; };

extern "C" {
void *ios18_malloc(size_t n);
void  ios18_free(void *p);
void *ios18_memset(void *dst, int c, size_t n);
size_t ios18_strlen(const char *s);
int   ios18_strcmp(const char *a, const char *b);
int   ios18_snprintf(char *out, size_t cap, const char *fmt, ...);
void *ios18_dlopen(const char *p, int m);
void *ios18_dlsym(void *h, const char *s);
int   ios18_dlclose(void *h);
int   ios18_dladdr(const void *addr, struct Dl_info *info);
void  os_unfair_lock_lock(struct os_unfair_lock *lk);
void  os_unfair_lock_unlock(struct os_unfair_lock *lk);
int   ios18_pthread_create(uint64_t *t, const void *a, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t t, void **r);
uint64_t ios18_pthread_self(void);
void *dispatch_get_global_queue(long id, unsigned long fl);
void  dispatch_once(volatile uint32_t *pred, void (^block)(void));
void *dispatch_group_create(void);
void  dispatch_group_async(void *grp, void *q, void (^block)(void));
long  dispatch_group_wait(void *grp, uint64_t timeout);
void *_Block_copy(const void *b);
int   ios18_mach_timebase_info(uint32_t out[2]);
int   sys_clock_gettime(int clk, int64_t ts[2]);
int   sys_open(const char *p, int f, int m);
int   sys_close(int fd);
long  sys_write(int fd, const void *b, size_t n);
long  sys_readv(int fd, const void *iv, int cnt);
long  sys_writev(int fd, const void *iv, int cnt);
int   sys_openat(int d, const char *p, int f, int m);
int   sys_mkdirat(int d, const char *p, int m);
int   sys_renameat(int d1, const char *p1, int d2, const char *p2);
int   sys_fstatat(int d, const char *p, void *st144, int fl);
int   sys_symlinkat(const char *t, int d, const char *l);
long  sys_readlinkat(int d, const char *p, char *b, size_t n);
int   sys_unlinkat(int d, const char *p, int fl);
int   sys_getrlimit(int r, void *rl16);
int   sys_statfs(const char *p, void *sf);
int   sys_rmdir(const char *p);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
- (void)dealloc;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (BOOL)isEqualToString:(NSString *)other;
- (BOOL)hasPrefix:(NSString *)prefix;
- (NSString *)stringByAppendingString:(NSString *)other;
@end
@interface NSNumber : NSObject
- (int)intValue;
- (BOOL)boolValue;
@end
@interface NSArray : NSObject
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
@end
@interface NSMutableDictionary : NSObject
- (id)objectForKey:(NSString *)key;
- (NSUInteger)count;
@end
@interface NSJSONSerialization : NSObject
+ (id)JSONObjectWithString:(NSString *)json;
@end
@interface NSNotificationCenter : NSObject
+ (NSNotificationCenter *)defaultCenter;
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name;
- (int)postNotificationName:(NSString *)name object:(id)obj;
@end
@interface NSRunLoop : NSObject
+ (NSRunLoop *)currentRunLoop;
- (int)fireTimerMs:(uint64_t)ident delayMs:(int64_t)ms;
@end
@interface UIColor : NSObject
+ (UIColor *)colorWithRGB565:(uint16_t)c;
@end
@interface UITouch : NSObject
+ (UITouch *)touchAtX:(int)x y:(int)y phase:(int)p;
@end
@interface UIView : NSObject
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (void)setBackgroundColor:(UIColor *)c;
- (void)setTag:(NSInteger)t;
- (void)addSubview:(UIView *)v;
- (UIView *)viewWithTag:(NSInteger)t;
@end
@interface UIControl : UIView
- (void)addTarget:(id)target action:(SEL)action forControlEvents:(uint32_t)events;
@end
@interface UILabel : UIView
- (void)setText:(NSString *)t;
- (void)setTextColor:(UIColor *)c;
@end
@interface UIButton : UIControl
- (void)setTitle:(NSString *)t;
- (void)setSelected:(BOOL)s;
@end
@interface UIWindow : UIView
- (void)setRootView:(UIView *)v;
- (int)dispatchTouch:(UITouch *)touch;
- (int)renderAndVerifyOnFB0;
@end

static void con_puts(const char *s) {
	int fd = sys_open("/dev/console", 2, 0);
	if (fd >= 0) { sys_write(fd, s, ios18_strlen(s)); sys_close(fd); }
}

/* +load + Category + ARC dealloc tracking */
static volatile int g_load_ran = 0;
static volatile int g_dealloc_ran = 0;

@interface ModernBox : NSObject
@property (nonatomic, assign) int value;
@end
@implementation ModernBox
+ (void)load { g_load_ran = g_load_ran + 1; }
- (void)dealloc { g_dealloc_ran = g_dealloc_ran + 1; }
@end

@interface ModernBox (MathCat)
- (int)catMul:(int)k;
@end
@implementation ModernBox (MathCat)
- (int)catMul:(int)k { return self.value * k; }
@end

@interface TapTarget : NSObject
@property (nonatomic, assign) int taps;
@property (nonatomic, assign) int notifies;
- (void)onTap:(id)sender;
- (void)onNote:(id)obj;
@end
@implementation TapTarget
- (void)onTap:(id)sender { (void)sender; self.taps++; }
- (void)onNote:(id)obj { (void)obj; self.notifies++; }
@end

/* C++20 virtual hierarchy, static guard, lambda, TLV */
struct BaseOp {
	virtual ~BaseOp() = default;
	virtual int eval(int x) const = 0;
};
struct MulAddOp : BaseOp {
	int m;
	explicit MulAddOp(int mm) : m(mm) {}
	int eval(int x) const override { return x * m + 7; }
};
static int get_guarded_magic() {
	static int g_val = []() { return 20 + 25; }();
	return g_val;
}

thread_local int g_tlv_val = 100;
static struct os_unfair_lock g_sum_lk = { 0u };
static volatile int g_sum = 0;
static volatile uint32_t g_once_pred = 0u;
static volatile int g_once_cnt = 0;
static volatile int g_tlv_seen[3] = { 0, 0, 0 };

static volatile int g_grp_acc = 0;

static void *thr_worker(void *arg) {
	int idx = (int)(long)arg;
	g_tlv_val += (idx + 1) * 10;
	g_tlv_seen[idx] = g_tlv_val;
	dispatch_once(&g_once_pred, ^{ __atomic_fetch_add(&g_once_cnt, 1, __ATOMIC_RELAXED); });
	for (int i = 1; i <= 50; i++) {
		os_unfair_lock_lock(&g_sum_lk);
		g_sum += i;
		os_unfair_lock_unlock(&g_sum_lk);
	}
	return (void *)(long)(g_tlv_val + 1);
}

static int test_o2_isa_fixes(void) {
	/* 64-bit LSR immediate (catches #524 UBFM rotation bug!) */
	volatile uint64_t x = 0x1122334455667788ull;
	uint64_t lsr8 = x >> 8;
	if (lsr8 != 0x0011223344556677ull) return -1;
	/* DC ZVA 64-byte aligned zeroing */
	alignas(64) uint8_t zbuf[64];
	ios18_memset(zbuf, 0xaa, 64);
	__asm__ volatile("dc zva, %0" :: "r"(zbuf) : "memory");
	for (int i = 0; i < 64; i++) if (zbuf[i] != 0) return -2;
	/* LSE LDSMAX/LDUMIN + LDXP/STXP + CRC32B/W/X via inline asm */
	volatile uint32_t slot = 10u, crc = 0xffffffffu, bval = 0x31u;
	uint32_t oldv = 0u, dummy = 0u;
	__asm__ volatile(".arch_extension lse\n\tldsmax %w1, %w0, [%2]" : "=r"(oldv) : "r"(25u), "r"(&slot) : "memory");
	if (oldv != 10u || slot != 25u) return -3;
	__asm__ volatile(".arch_extension lse\n\tldumin %w1, %w0, [%2]" : "=r"(oldv) : "r"(7u), "r"(&slot) : "memory");
	if (oldv != 25u || slot != 7u) return -4;
	alignas(16) volatile uint64_t pair[2] = { 11ull, 22ull };
	uint64_t p0 = 0, p1 = 0;
	__asm__ volatile(
		"1: ldxp %0, %1, [%3]\n\t"
		"   add %0, %0, #5\n\t"
		"   add %1, %1, #6\n\t"
		"   stxp %w2, %0, %1, [%3]\n\t"
		"   cbnz %w2, 1b\n\t"
		: "=&r"(p0), "=&r"(p1), "=&r"(dummy) : "r"(pair) : "memory");
	if (pair[0] != 16ull || pair[1] != 28ull) return -5;
	__asm__ volatile(".arch_extension crc\n\tcrc32b %w0, %w0, %w1" : "+r"(crc) : "r"(bval));
	if (crc == 0xffffffffu) return -6;
	/* AdvSIMD CNT / ADDV / LD1 / ST1 / FADD.4S */
	alignas(16) float fa[4] = { 1.0f, 2.0f, 3.0f, 4.0f }, fb[4] = { 10.0f, 20.0f, 30.0f, 40.0f }, fc[4] = { 0 };
	__asm__ volatile(
		"ld1.4s {v0}, [%0]\n\t"
		"ld1.4s {v1}, [%1]\n\t"
		"fadd.4s v2, v0, v1\n\t"
		"st1.4s {v2}, [%2]\n\t"
		:: "r"(fa), "r"(fb), "r"(fc) : "v0", "v1", "v2", "memory");
	if (fc[0] != 11.0f || fc[3] != 44.0f) return -7;
	alignas(16) uint8_t bytes16[16];
	ios18_memset(bytes16, 0x0f, 16); /* 4 set bits per byte * 16 = 64 */
	uint32_t pop = 0u;
	__asm__ volatile(
		"ld1.16b {v0}, [%1]\n\t"
		"cnt.16b v0, v0\n\t"
		"addv.16b b0, v0\n\t"
		"umov %w0, v0.b[0]\n\t"
		: "=r"(pop) : "r"(bytes16) : "v0");
	if (pop != 64u) return -8;
	return 0;
}

static int test_at_and_sys(void) {
	uint32_t tb[2] = { 0, 0 };
	if (ios18_mach_timebase_info(tb) != 0 || tb[0] != 125u || tb[1] != 24u) return -1;
	int64_t ts[2] = { 0, 0 };
	if (sys_clock_gettime(0, ts) != 0) return -2;
	uint64_t rl[2] = { 0, 0 };
	if (sys_getrlimit(8 /* RLIMIT_NOFILE */, rl) != 0 || rl[0] == 0) return -3;
	static uint8_t sfs[2168];
	if (sys_statfs("/tmp", sfs) != 0) return -4;

	(void)sys_unlinkat(-2, "/tmp/m525d/b", 0);
	(void)sys_unlinkat(-2, "/tmp/m525d/lnk", 0);
	(void)sys_rmdir("/tmp/m525d");
	if (sys_mkdirat(-2, "/tmp/m525d", 0755) != 0) return -5;
	int dfd = sys_open("/tmp/m525d", 0, 0);
	if (dfd < 0) return -6;
	int fd = sys_openat(dfd, "a", 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0644);
	if (fd < 0) { sys_close(dfd); return -7; }
	char p1[] = "IOS18-", p2[] = "VECIO";
	struct iovec64 wv[2] = { { p1, 6 }, { p2, 5 } };
	if (sys_writev(fd, wv, 2) != 11) { sys_close(fd); sys_close(dfd); return -8; }
	sys_close(fd);
	if (sys_renameat(dfd, "a", dfd, "b") != 0) { sys_close(dfd); return -9; }
	if (sys_symlinkat("b", dfd, "lnk") != 0) { sys_close(dfd); return -10; }
	char lbuf[32]; long ll = sys_readlinkat(dfd, "lnk", lbuf, sizeof(lbuf) - 1);
	if (ll != 1 || lbuf[0] != 'b') { sys_close(dfd); return -11; }
	uint8_t st[144];
	if (sys_fstatat(dfd, "b", st, 0) != 0) { sys_close(dfd); return -12; }
	fd = sys_openat(dfd, "b", 0, 0);
	char r1[7] = {0}, r2[6] = {0};
	struct iovec64 rv[2] = { { r1, 6 }, { r2, 5 } };
	if (fd < 0 || sys_readv(fd, rv, 2) != 11 || ios18_strcmp(r1, "IOS18-") != 0 || ios18_strcmp(r2, "VECIO") != 0) {
		if (fd >= 0) sys_close(fd); sys_close(dfd); return -13;
	}
	sys_close(fd);
	(void)sys_unlinkat(dfd, "lnk", 0);
	(void)sys_unlinkat(dfd, "b", 0);
	sys_close(dfd);
	(void)sys_rmdir("/tmp/m525d");
	return 0;
}

extern "C" int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if (test_o2_isa_fixes() != 0) return 0x31;

	/* Multi-core pthread + TLV + os_unfair_lock + dispatch_once + dispatch_group */
	uint64_t tids[3] = { 0, 0, 0 };
	for (long i = 0; i < 3; i++) {
		if (ios18_pthread_create(&tids[i], nullptr, thr_worker, (void *)i) != 0) return 0x32;
	}
	int grp_ok = 0;
	for (long i = 0; i < 3; i++) {
		void *ret = nullptr;
		if (ios18_pthread_join(tids[i], &ret) != 0) return 0x33;
		if ((long)ret != 100 + ((int)i + 1) * 10 + 1) return 0x34;
	}
	if (g_tlv_val != 100 || g_tlv_seen[0] != 110 || g_tlv_seen[1] != 120 || g_tlv_seen[2] != 130) return 0x35;
	if (g_once_cnt != 1 || g_sum != 3 * 1275) return 0x36;

	void *grp = dispatch_group_create();
	g_grp_acc = 0;
	for (int k = 1; k <= 3; k++) {
		dispatch_group_async(grp, dispatch_get_global_queue(0, 0), ^{
			__atomic_fetch_add(&g_grp_acc, k * 10, __ATOMIC_RELAXED);
		});
	}
	if (dispatch_group_wait(grp, ~0ull) == 0 && g_grp_acc == 60) grp_ok = 1;
	if (!grp_ok) return 0x37;
	con_puts("IOS18_MT_GCD_OK!");

	/* ARC + dealloc + zeroing __weak + @autoreleasepool + Category + +load + __block + C++20 */
	if (g_load_ran < 1) return 0x38;
	__weak ModernBox *wbox = nil;
	int cat_res = 0;
	@autoreleasepool {
		ModernBox *b = [[ModernBox alloc] init];
		b.value = 14;
		cat_res = [b catMul:3];
		wbox = b;
		if (wbox == nil) return 0x39;
	}
	if (cat_res != 42 || wbox != nil || g_dealloc_ran < 1) return 0x3a;

	__block int acc = 5;
	int (^blk)(int) = ^int(int d) { acc += d; return acc; };
	int (^heap_blk)(int) = (__bridge int (^)(int))_Block_copy((__bridge const void *)blk);
	if (heap_blk(7) != 12 || acc != 12) return 0x3b;

	BaseOp *op = new MulAddOp(6);
	int cpp_ok = (op->eval(5) == 37 && get_guarded_magic() == 45);
	delete op;
	if (!cpp_ok) return 0x3c;
	con_puts("IOS18_ARC_BLOCKS_CPP_OK!");

	/* dlopen + dladdr() symbol introspection */
	void *ph = ios18_dlopen("@rpath/ios18_plug64.dylib", 1);
	void *ps = ph ? ios18_dlsym(ph, "plug64_compute") : nullptr;
	if (!ps) return 0x3d;
	struct Dl_info dli;
	ios18_memset(&dli, 0, sizeof(dli));
	if (ios18_dladdr(ps, &dli) == 0 || !dli.dli_fname || !dli.dli_fbase) return 0x3e;
	ios18_dlclose(ph);

	/* *at() VFS, readv/writev, statfs, getrlimit, clock_gettime, mach_timebase_info */
	int at_rc = test_at_and_sys();
	if (at_rc != 0) {
		char eb[48];
		ios18_snprintf(eb, sizeof(eb), "IOS18_AT_ERR=%d", at_rc);
		con_puts(eb);
		return 0x3f;
	}

	/* Foundation JSON + NSMutableDictionary + NSNotificationCenter + NSRunLoop timer */
	id parsed = [NSJSONSerialization JSONObjectWithString:@"{\"os\":\"iOS18\",\"ver\":18,\"ok\":true}"];
	NSMutableDictionary *dict = (NSMutableDictionary *)parsed;
	if (!dict || [dict count] != 3) return 0x40;
	if (![(NSString *)[dict objectForKey:@"os"] isEqualToString:@"iOS18"]) return 0x41;
	if ([(NSNumber *)[dict objectForKey:@"ver"] intValue] != 18) return 0x42;
	if (![(NSNumber *)[dict objectForKey:@"ok"] boolValue]) return 0x43;

	TapTarget *tt = [[TapTarget alloc] init];
	[[NSNotificationCenter defaultCenter] addObserver:tt selector:@selector(onNote:) name:@"M525"];
	if ([[NSNotificationCenter defaultCenter] postNotificationName:@"M525" object:dict] != 1 || tt.notifies != 1) return 0x44;
	if ([[NSRunLoop currentRunLoop] fireTimerMs:0x525ull delayMs:10] != 0) return 0x45;

	/* UIControl/UITouch/UIButton hit-test + action + ST7789 shadow FNV-1a */
	UIWindow *win = [[UIWindow alloc] init];
	UIView *root = [[UIView alloc] init];
	[root setFrameX:0 y:0 w:240 h:16];
	[root setBackgroundColor:[UIColor colorWithRGB565:0x0010u]];
	UILabel *lbl = [[UILabel alloc] init];
	[lbl setFrameX:4 y:1 w:156 h:14];
	[lbl setText:@"IOS18-ARC-MT-OK"];
	[lbl setTextColor:[UIColor colorWithRGB565:0x07e0u]];
	UIButton *btn = [[UIButton alloc] init];
	[btn setFrameX:166 y:2 w:68 h:12];
	[btn setTag:525];
	[btn setTitle:@"TAP"];
	[btn setSelected:YES];
	[btn addTarget:tt action:@selector(onTap:) forControlEvents:0x40u];
	[root addSubview:lbl];
	[root addSubview:btn];
	[win setRootView:root];
	if ([root viewWithTag:525] != btn) return 0x46;
	if ([win dispatchTouch:[UITouch touchAtX:180 y:6 phase:0]] != 1 || tt.taps != 1) return 0x47;
	if ([win renderAndVerifyOnFB0] != 0) return 0x48;
	con_puts("IOS18_MODERN_UIKIT_OK!");
	return 0x18;
}
