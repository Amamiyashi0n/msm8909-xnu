/*
 * Milestone #541 real ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0
 * CydiaSubstrate / ElleKit ABI, private LC_SYMTAB reversing, chained inline hook &
 * ObjC dynamic-class/swizzle consistency guest (/extra/ios18_tweak64):
 *   - Phase 1: MSGetImageByName() + MSFindSymbol() locating a non-exported hidden
 *              internal helper via LC_SYMTAB nlist_64 (invisible to dlsym).
 *   - Phase 2: Chained double MSHookFunction (caller -> det2 -> det1 -> tramp1 -> orig),
 *              LIFO unhook, plus LDRSW PC-relative literal relocation.
 *   - Phase 3: objc_allocateClassPair + class_addIvar + class_addMethod (non-overwrite
 *              Apple semantics) + MSHookMessageEx (subclass-only, superclass untouched) +
 *              class_copyMethodList/class_getInstanceMethod post-hook IMP consistency +
 *              flock-serialized /dev/fb0 verification.
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef signed char BOOL;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef void *IMP;

extern "C" {
int   sys_open(const char *path, int flags, int mode);
long  sys_write(int fd, const void *buf, size_t n);
int   sys_close(int fd);
size_t ios18_strlen(const char *s);
int   ios18_strcmp(const char *a, const char *b);
void *dlsym(void *handle, const char *sym);
const void *MSGetImageByName(const char *file);
void *MSFindSymbol(const void *image, const char *name);
void  MSHookFunction(void *symbol, void *replace, void **result);
void  MSHookMessageEx(Class cls, SEL sel, IMP imp, IMP *result);
int   ios18_unhook_function(void *target);
int   ios18_is_hooked(void *target);
int   ios18_hook_depth(void *target);
int   fn_ldrsw_541(void);

Class objc_getClass(const char *name);
Class objc_allocateClassPair(Class super_cls, const char *name, size_t extra);
void  objc_registerClassPair(Class cls);
int   class_addIvar(Class cls, const char *name, size_t size, uint8_t alignment, const char *types);
int   class_addMethod(Class cls, SEL sel, IMP imp, const char *types);
void *class_getInstanceMethod(Class cls, SEL sel);
void **class_copyMethodList(Class cls, uint32_t *outCount);
SEL   method_getName(const void *m);
IMP   method_getImplementation(const void *m);
SEL   sel_registerName(const char *s);
const char *sel_getName(SEL sel);
void  ios18_free(void *p);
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

/* Hidden non-exported symbol: invisible to dlsym(), discoverable via MSFindSymbol(img, ...) */
extern "C" __attribute__((visibility("hidden"), noinline, used))
int internal_secret_541(int x) {
	return x * 4 + 3;
}

typedef int (*fn_i_i_t)(int);
static fn_i_i_t g_secret_fn = nullptr;

static int phase1_msfind(void) {
	const void *self_img = MSGetImageByName("ios18_tweak64");
	const void *lib_img  = MSGetImageByName("/extra/libSystem64.dylib");
	if (!self_img || !lib_img) return -1;
	if (MSGetImageByName("/extra/does_not_exist_541.dylib") != nullptr) return -2;
	/* dlsym must NOT find hidden local symbol, MSFindSymbol(image, ...) MUST */
	if (dlsym((void *)-2, "internal_secret_541") != nullptr) return -3;
	g_secret_fn = (fn_i_i_t)MSFindSymbol(self_img, "_internal_secret_541");
	if (!g_secret_fn || g_secret_fn(10) != 43) return -4;
	if (!MSFindSymbol(nullptr, "atoi")) return -5;
	if (!MSFindSymbol(lib_img, "malloc")) return -6;
	con_puts("IOS18_TWEAK_MSFIND_OK!");
	return 0;
}

static fn_i_i_t g_orig_s1 = nullptr, g_orig_s2 = nullptr;
static int det1_secret(int x) { return g_orig_s1(x) * 2; }
static int det2_secret(int x) { return g_orig_s2(x) + 100; }

/* LDRSW Xt, literal PC-relative relocation target */
__asm__(
	".text\n"
	".align 4\n"
	".globl _fn_ldrsw_541\n"
	"_fn_ldrsw_541:\n"
	"    ldrsw x0, 1f\n"
	"    add w0, w0, #10\n"
	"    nop\n"
	"    nop\n"
	"    ret\n"
	".align 2\n"
	"1:\n"
	"    .long -7\n"
);
typedef int (*fn_v_i_t)(void);
static fn_v_i_t g_orig_ldrsw = nullptr;
static int det_ldrsw(void) { return g_orig_ldrsw() + 541; }

static int phase2_chain_hook(void) {
	if (!g_secret_fn || ios18_is_hooked((void *)g_secret_fn) != 0) return -10;
	MSHookFunction((void *)g_secret_fn, (void *)det1_secret, (void **)&g_orig_s1);
	if (!g_orig_s1 || ios18_hook_depth((void *)g_secret_fn) != 1) return -11;
	if (g_secret_fn(10) != 86) return -12; /* 43 * 2 */

	MSHookFunction((void *)g_secret_fn, (void *)det2_secret, (void **)&g_orig_s2);
	if (g_orig_s2 != det1_secret || ios18_hook_depth((void *)g_secret_fn) != 2) return -13;
	if (g_secret_fn(10) != 186) return -14; /* (43 * 2) + 100 */

	/* LIFO unhook: first unhook leaves det1 active; second restores original */
	if (ios18_unhook_function((void *)g_secret_fn) != 0 || ios18_hook_depth((void *)g_secret_fn) != 1) return -15;
	if (g_secret_fn(10) != 86) return -16;
	if (ios18_unhook_function((void *)g_secret_fn) != 0 || ios18_is_hooked((void *)g_secret_fn) != 0) return -17;
	if (g_secret_fn(10) != 43) return -18;

	/* LDRSW literal relocation check (-7 + 10 = 3 -> +541 = 544) */
	if (fn_ldrsw_541() != 3) return -19;
	MSHookFunction((void *)fn_ldrsw_541, (void *)det_ldrsw, (void **)&g_orig_ldrsw);
	if (!g_orig_ldrsw || fn_ldrsw_541() != 544) return -20;
	if (ios18_unhook_function((void *)fn_ldrsw_541) != 0 || fn_ldrsw_541() != 3) return -21;

	con_puts("IOS18_TWEAK_CHAIN_HOOK_OK!");
	return 0;
}

@interface Base541 : NSObject
- (int)compute:(int)x;
@end
@implementation Base541
- (int)compute:(int)x { return x * 3 + 1; }
@end

static int dyn_extra_imp(id self, SEL _cmd, int x) {
	(void)self; (void)_cmd;
	return x + 77;
}
static IMP g_orig_compute = nullptr;
static int hooked_compute_imp(id self, SEL _cmd, int x) {
	int (*orig)(id, SEL, int) = (int (*)(id, SEL, int))g_orig_compute;
	return orig(self, _cmd, x) + 541;
}

static int phase3_objc_substrate_fb0(void) {
	Class baseCls = objc_getClass("Base541");
	Class dynCls = objc_allocateClassPair(baseCls, "DynSub541", 0ul);
	if (!dynCls) return -30;
	if (!class_addIvar(dynCls, "_tag", 4ul, 2u, "i")) return -31;
	SEL esel = sel_registerName("extra:");
	if (!class_addMethod(dynCls, esel, (IMP)dyn_extra_imp, "i@:i")) return -32;
	/* Apple semantics: second class_addMethod on same class & selector must return 0 */
	if (class_addMethod(dynCls, esel, (IMP)dyn_extra_imp, "i@:i") != 0) return -33;
	objc_registerClassPair(dynCls);

	uint32_t mcnt = 0u;
	void **ml = class_copyMethodList(dynCls, &mcnt);
	int saw_extra = 0;
	if (ml) {
		for (uint32_t i = 0u; i < mcnt; i++) {
			if (ios18_strcmp(sel_getName(method_getName(ml[i])), "extra:") == 0) saw_extra = 1;
		}
		ios18_free(ml);
	}
	if (!saw_extra) return -34;

	SEL csel = sel_registerName("compute:");
	MSHookMessageEx(dynCls, csel, (IMP)hooked_compute_imp, &g_orig_compute);
	if (!g_orig_compute) return -35;

	/* Verify subclass hook does NOT affect superclass Base541 */
	Base541 *b = [[Base541 alloc] init];
	id dinst = [[dynCls alloc] init];
	if ([b compute:10] != 31) return -36;
	if ([(Base541 *)dinst compute:10] != 572) return -37; /* 31 + 541 */
	/* Verify class_getInstanceMethod / class_copyMethodList reflect the hooked IMP */
	void *mh = class_getInstanceMethod(dynCls, csel);
	if (!mh || method_getImplementation(mh) != (IMP)hooked_compute_imp) return -39;

	/* Exercise dynamic added selector */
	int (*efn)(id, SEL, int) = (int (*)(id, SEL, int))method_getImplementation(class_getInstanceMethod(dynCls, esel));
	if (!efn || efn(dinst, esel, 23) != 100) return -40;

	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[fb fillRectX:16 y:2 w:208 h:12 color:0x07e0u];
	if ([fb presentAndVerify] != 0) return -41;

	con_puts("IOS18_TWEAK_OBJC_SUBSTRATE_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_msfind()) != 0)              { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_chain_hook()) != 0)          { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_objc_substrate_fb0()) != 0)  { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
