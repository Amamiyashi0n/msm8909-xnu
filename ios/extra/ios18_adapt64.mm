/*
 * Milestone #539 real ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0 adaptation & hook guest
 * (/extra/ios18_adapt64):
 *   - Rewritten in pack-image.sh to link against Apple split-library install names
 *     (/usr/lib/libSystem.dylib & /System/Library/Frameworks/CFNetwork.framework/CFNetwork)
 *     verifying real install-name redirect shims in arm64run.c.
 *   - Launched with DYLD_INSERT_LIBRARIES=/extra/ios18_hook64.dylib verifying real
 *     __DATA,__interpose hooking of atoi() without recursion.
 *   - Exercises ARM64 inline trampoline hook engine (ADRP+ADD PC-relative relocation,
 *     multi-thread RWX->RX + sys_icache_invalidate, original trampoline call, clean unhook).
 *   - Exercises ObjC runtime hooking (method_exchangeImplementations + imp_implementationWithBlock)
 *     and flock-serialized /dev/fb0 verification.
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef long NSInteger;
typedef unsigned long NSUInteger;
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
typedef void *IMP;

extern "C" {
int   sys_open(const char *path, int flags, int mode);
long  sys_write(int fd, const void *buf, size_t n);
int   sys_close(int fd);
int   atoi(const char *s);
size_t ios18_strlen(const char *s);
int   ios18_strcmp(const char *a, const char *b);
const uint32_t *ios18_dyld_get_image_header(uint32_t idx);
const uint8_t  *getsectiondata(const void *mhp, const char *segname, const char *sectname, unsigned long *size);
int   ios18_hook_function(void *target, void *replacement, void **out_orig);
int   ios18_unhook_function(void *target);
void *ios18_dlsym(void *handle, const char *sym);
int   ios18_pthread_create(uint64_t *tid, const void *attr, void *(*fn)(void *), void *arg);
int   ios18_pthread_join(uint64_t tid, void **res);

Class objc_getRequiredClass(const char *name);
SEL   sel_registerName(const char *s);
void *class_getInstanceMethod(Class cls, SEL sel);
void  method_exchangeImplementations(void *m1, void *m2);
IMP   method_setImplementation(void *m, IMP imp);
IMP   imp_implementationWithBlock(id block);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (int)presentAndVerify;
@end

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

static char g_s100[4] = "100";
static char g_s42[4]  = "42";
static const char *volatile g_p100 = g_s100;
static const char *volatile g_p42  = g_s42;
__attribute__((noinline))
static int phase1_interpose(void) {
	/* atoi("100") must be transparently interposed by /extra/ios18_hook64.dylib -> 639; atoi("42") -> 42 */
	int a = atoi(g_p100);
	int b = atoi(g_p42);
	typedef int (*hits_fn_t)(void);
	hits_fn_t get_hits = (hits_fn_t)ios18_dlsym((void *)-2 /* RTLD_DEFAULT */, "hook64_get_hits");
	if (a != 639) return -1;
	if (b != 42) return -2;
	if (!get_hits || get_hits() < 2) return -3;
	con_puts("IOS18_ADAPT_INTERPOSE_OK!");
	return 0;
}

/* Target with PC-relative ADRP+ADD lookup table reference in __TEXT/__const */
static const int k_lut539[4] = { 10, 20, 30, 40 };
__attribute__((noinline, optnone))
static int target_calc(int idx) {
	const volatile int *p = k_lut539;
	int base = p[idx & 3];
	return base + 7;
}
typedef int (*calc_fn_t)(int);
static calc_fn_t g_orig_calc = nullptr;
static int detour_calc(int idx) {
	return g_orig_calc(idx) * 2 + 1;
}
static void *hook_thr(void *arg) {
	*(volatile int *)arg = target_calc(2); /* expects (30 + 7) * 2 + 1 = 75 */
	return nullptr;
}

static int phase2_inline_hook(void) {
	const void *hdr = ios18_dyld_get_image_header(0u);
	unsigned long csz = 0ul;
	const uint8_t *cs = getsectiondata(hdr, "__TEXT", "__cstring", &csz);
	if (!cs || csz == 0ul) return -10;

	if (target_calc(2) != 37) return -11;
	void *orig = nullptr;
	if (ios18_hook_function((void *)target_calc, (void *)detour_calc, &orig) != 0 || !orig) return -12;
	g_orig_calc = (calc_fn_t)orig;
	if (target_calc(2) != 75) return -13;
	if (target_calc(0) != 35) return -14;

	volatile int tres = 0;
	uint64_t tid = 0ull;
	if (ios18_pthread_create(&tid, nullptr, hook_thr, (void *)&tres) != 0) return -15;
	ios18_pthread_join(tid, nullptr);
	if (tres != 75) return -16;

	if (ios18_unhook_function((void *)target_calc) != 0) return -17;
	if (target_calc(2) != 37) return -18;

	con_puts("IOS18_ADAPT_INLINE_HOOK_OK!");
	return 0;
}

@interface Svc539 : NSObject
- (int)alpha;
- (int)beta;
@end
@implementation Svc539
- (int)alpha { return 11; }
- (int)beta  { return 99; }
@end

static int phase3_objc_hook_fb0(void) {
	Svc539 *s = [[Svc539 alloc] init];
	if ([s alpha] != 11 || [s beta] != 99) return -30;
	Class cls = objc_getRequiredClass("Svc539");
	void *m1 = class_getInstanceMethod(cls, sel_registerName("alpha"));
	void *m2 = class_getInstanceMethod(cls, sel_registerName("beta"));
	method_exchangeImplementations(m1, m2);
	if ([s alpha] != 99 || [s beta] != 11) return -31;

	IMP orig_b = method_setImplementation(m2, imp_implementationWithBlock(^int(id self_obj) {
		(void)self_obj;
		return 539;
	}));
	if (!orig_b || [s beta] != 539) return -32;

	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[fb fillRectX:16 y:2 w:208 h:12 color:0x07e0u];
	if ([fb presentAndVerify] != 0) return -33;

	con_puts("IOS18_ADAPT_OBJC_HOOK_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_interpose()) != 0)     { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_inline_hook()) != 0)   { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_objc_hook_fb0()) != 0) { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
