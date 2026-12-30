/*
 * Milestone #540 real ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0
 * live Mach-O reversing, fishhook-style rebind_symbols() & branch-relocating inline hook guest
 * (/extra/ios18_rebind64):
 *   - Phase 1: Real Apple _dyld_* / dlopen / dlsym / RTLD_SELF / dladdr / getsegmentdata /
 *              LC_BUILD_VERSION (iOS 18.0) / LC_UUID runtime Mach-O inspection.
 *   - Phase 2: fishhook-style rebind_symbols() live-rebinding __DATA_CONST,__got (atoi),
 *              plus _dyld_register_func_for_add_image firing on dlopen() of ios18_plug64.dylib
 *              and ios18_hook64.dylib (verifying zero recursion and no spurious interpose).
 *   - Phase 3: Extended ARM64 inline trampoline hook engine relocating real CBZ, TBZ, and
 *              B.cond prologues (testing both taken and not-taken paths), ios18_is_hooked(),
 *              ios18_hook_count(), clean unhook, and flock-serialized /dev/fb0 band.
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

struct ios18_rebinding {
	const char *name;
	void       *replacement;
	void      **replaced;
};
struct dl_info_s {
	const char *dli_fname;
	void       *dli_fbase;
	const char *dli_sname;
	void       *dli_saddr;
};

extern "C" {
int      sys_open(const char *path, int flags, int mode);
long     sys_write(int fd, const void *buf, size_t n);
int      sys_close(int fd);
int      atoi(const char *s);
size_t   ios18_strlen(const char *s);
int      ios18_strcmp(const char *a, const char *b);
uint32_t _dyld_image_count(void);
const void *_dyld_get_image_header(uint32_t idx);
const char *_dyld_get_image_name(uint32_t idx);
long     _dyld_get_image_vmaddr_slide(uint32_t idx);
void     _dyld_register_func_for_add_image(void (*fn)(const void *mh, long slide));
void    *dlopen(const char *path, int mode);
void    *dlsym(void *handle, const char *sym);
int      dladdr(const void *addr, struct dl_info_s *info);
const uint8_t *getsegmentdata(const void *mhp, const char *segname, unsigned long *size);
int      ios18_macho_get_build_version(const void *mhp, uint32_t *plat, uint32_t *minos, uint32_t *sdk);
int      ios18_macho_get_uuid(const void *mhp, uint8_t uuid[16]);
int      rebind_symbols(struct ios18_rebinding rebindings[], size_t rebindings_nel);
int      ios18_hook_function(void *target, void *replacement, void **out_orig);
int      ios18_unhook_function(void *target);
int      ios18_is_hooked(void *target);
int      ios18_hook_count(void);
Class    objc_getClass(const char *name);
int      self_probe_540(int x);
int      fn_cbz_540(int x);
int      fn_tbz_540(int x);
int      fn_blt_540(int x);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
@end
@interface MSMPlugin64 : NSObject
+ (int)magic;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (int)presentAndVerify;
@end

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

__attribute__((noinline, visibility("default")))
extern "C" int self_probe_540(int x) { return x * 3 + 7; }

static int phase1_macho_dyld(void) {
	uint32_t cnt = _dyld_image_count();
	if (cnt < 4u) return -1;
	const void *hdr = _dyld_get_image_header(0u);
	const char *nm0 = _dyld_get_image_name(0u);
	long slide1 = _dyld_get_image_vmaddr_slide(1u);
	if (!hdr || !nm0 || nm0[0] == '\0' || slide1 == 0l) return -2;

	unsigned long txtsz = 0ul;
	const uint8_t *txt = getsegmentdata(hdr, "__TEXT", &txtsz);
	if (!txt || txtsz < 4096ul) return -3;

	uint32_t plat = 0u, minos = 0u, sdk = 0u;
	if (ios18_macho_get_build_version(hdr, &plat, &minos, &sdk) != 0) return -4;
	if (plat != 2u || (minos >> 16) != 18u) return -5;

	uint8_t uuid[16];
	int nz = 0;
	if (ios18_macho_get_uuid(hdr, uuid) != 0) return -6;
	for (int i = 0; i < 16; i++) if (uuid[i]) nz = 1;
	if (!nz) return -7;

	/* RTLD_SELF (-3) resolves exported symbol inside current image */
	typedef int (*probe_fn_t)(int);
	probe_fn_t pfn = (probe_fn_t)dlsym((void *)-3 /* RTLD_SELF */, "self_probe_540");
	if (!pfn || pfn(10) != 37) return -8;

	struct dl_info_s di;
	di.dli_fname = nullptr; di.dli_fbase = nullptr; di.dli_sname = nullptr; di.dli_saddr = nullptr;
	if (dladdr((const void *)self_probe_540, &di) == 0 || di.dli_fbase != hdr) return -9;

	con_puts("IOS18_REBIND_MACHO_DYLD_OK!");
	return 0;
}

static char g_s123[4] = "123";
static char g_s42[4]  = "42";
static const char *volatile g_p123 = g_s123;
static const char *volatile g_p42  = g_s42;

static int (*g_orig_atoi)(const char *) = nullptr;
static volatile int g_rebind_hits = 0;
static int my_rebind_atoi(const char *s) {
	__atomic_add_fetch(&g_rebind_hits, 1, __ATOMIC_RELAXED);
	return g_orig_atoi(s) + 540;
}

static volatile int g_add_cb_total = 0;
static volatile int g_saw_plug64 = 0;
static volatile int g_saw_hook64 = 0;
static void on_add_image(const void *mh, long slide) {
	(void)slide;
	if (!mh) return;
	__atomic_add_fetch(&g_add_cb_total, 1, __ATOMIC_RELAXED);
	uint32_t plat = 0u, minos = 0u, sdk = 0u;
	if (ios18_macho_get_build_version(mh, &plat, &minos, &sdk) == 0 && plat == 2u) {
		if (dlsym((void *)-2, "plug64_compute")) g_saw_plug64 = 1;
		if (dlsym((void *)-2, "hook64_get_hits")) g_saw_hook64 = 1;
	}
}

__attribute__((noinline))
static int phase2_fishhook_dlopen(void) {
	if (atoi(g_p123) != 123) return -10;

	struct ios18_rebinding rbs[1] = {
		{ "atoi", (void *)my_rebind_atoi, (void **)&g_orig_atoi }
	};
	if (rebind_symbols(rbs, 1ul) != 0 || !g_orig_atoi) return -11;
	if (atoi(g_p123) != 663) return -12;
	if (g_orig_atoi(g_p42) != 42) return -13;
	if (g_rebind_hits < 1) return -14;

	_dyld_register_func_for_add_image(on_add_image);
	int before = g_add_cb_total;
	if (before < 4) return -15;

	void *ph = dlopen("/extra/ios18_plug64.dylib", 2 /* RTLD_NOW */);
	if (!ph) return -16;
	typedef int (*comp_fn_t)(int);
	comp_fn_t pcomp = (comp_fn_t)dlsym(ph, "plug64_compute");
	if (!pcomp || pcomp(10) != 53) return -17;
	Class pc = objc_getClass("MSMPlugin64");
	if (!pc || [(id)pc magic] != 0x1852) return -18;

	void *hh = dlopen("/extra/ios18_hook64.dylib", 2 /* RTLD_NOW */);
	if (!hh) return -19;
	typedef int (*hits_fn_t)(void);
	hits_fn_t ghits = (hits_fn_t)dlsym(hh, "hook64_get_hits");
	if (!ghits || ghits() != 0) return -20; /* dlopen without DYLD_INSERT must NOT interpose main_img */
	if (g_add_cb_total < before + 2 || !g_saw_plug64 || !g_saw_hook64) return -21;

	con_puts("IOS18_REBIND_FISHHOOK_DLOPEN_OK!");
	return 0;
}

/* Real ARM64 branch-prologue targets relocated by extended inline hook engine */
__asm__(
	".text\n"
	".align 4\n"
	".globl _fn_cbz_540\n"
	"_fn_cbz_540:\n"
	"    cbz w0, 1f\n"
	"    add w0, w0, #10\n"
	"    mov w1, #2\n"
	"    mul w0, w0, w1\n"
	"    ret\n"
	"1:\n"
	"    mov w0, #99\n"
	"    ret\n"
	".align 4\n"
	".globl _fn_tbz_540\n"
	"_fn_tbz_540:\n"
	"    tbz w0, #0, 1f\n"
	"    add w0, w0, #100\n"
	"    nop\n"
	"    nop\n"
	"    ret\n"
	"1:\n"
	"    add w0, w0, #5\n"
	"    ret\n"
	".align 4\n"
	".globl _fn_blt_540\n"
	"_fn_blt_540:\n"
	"    cmp w0, #0\n"
	"    b.lt 1f\n"
	"    add w0, w0, #7\n"
	"    nop\n"
	"    ret\n"
	"1:\n"
	"    neg w0, w0\n"
	"    ret\n"
);

typedef int (*i_fn_t)(int);
static i_fn_t g_orig_cbz = nullptr, g_orig_tbz = nullptr, g_orig_blt = nullptr;
static int det_cbz(int x) { return g_orig_cbz(x) * 3 + 2; }
static int det_tbz(int x) { return g_orig_tbz(x) + 1000; }
static int det_blt(int x) { return g_orig_blt(x) * 2 + 1; }

static int phase3_branch_hook_fb0(void) {
	if (fn_cbz_540(0) != 99 || fn_cbz_540(5) != 30) return -30;
	if (fn_tbz_540(4) != 9  || fn_tbz_540(5) != 105) return -31;
	if (fn_blt_540(-6) != 6 || fn_blt_540(3) != 10) return -32;

	if (ios18_is_hooked((void *)fn_cbz_540) != 0 || ios18_hook_count() != 0) return -33;
	if (ios18_hook_function((void *)fn_cbz_540, (void *)det_cbz, (void **)&g_orig_cbz) != 0) return -34;
	if (ios18_hook_function((void *)fn_tbz_540, (void *)det_tbz, (void **)&g_orig_tbz) != 0) return -35;
	if (ios18_hook_function((void *)fn_blt_540, (void *)det_blt, (void **)&g_orig_blt) != 0) return -36;
	if (ios18_is_hooked((void *)fn_cbz_540) != 1 || ios18_hook_count() != 3) return -37;

	/* Both taken and not-taken paths must execute accurately through RX trampolines */
	if (fn_cbz_540(0) != 299 || fn_cbz_540(5) != 92) return -38;
	if (fn_tbz_540(4) != 1009 || fn_tbz_540(5) != 1105) return -39;
	if (fn_blt_540(-6) != 13 || fn_blt_540(3) != 21) return -40;

	if (ios18_unhook_function((void *)fn_cbz_540) != 0 ||
	    ios18_unhook_function((void *)fn_tbz_540) != 0 ||
	    ios18_unhook_function((void *)fn_blt_540) != 0) return -41;
	if (ios18_is_hooked((void *)fn_cbz_540) != 0 || ios18_hook_count() != 0) return -42;
	if (fn_cbz_540(0) != 99 || fn_cbz_540(5) != 30) return -43;
	if (fn_tbz_540(4) != 9  || fn_tbz_540(5) != 105) return -44;
	if (fn_blt_540(-6) != 6 || fn_blt_540(3) != 10) return -45;

	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[fb fillRectX:16 y:2 w:208 h:12 color:0x07e0u];
	if ([fb presentAndVerify] != 0) return -46;

	con_puts("IOS18_REBIND_BRANCH_HOOK_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_macho_dyld()) != 0)      { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_fishhook_dlopen()) != 0) { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_branch_hook_fb0()) != 0) { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
