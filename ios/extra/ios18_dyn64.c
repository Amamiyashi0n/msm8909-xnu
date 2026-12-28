/*
 * Genuine dynamically-linked 64-bit ARM64 iOS 18.0 executable (MH_EXECUTE | PIE,
 * LC_BUILD_VERSION IOS 18.0, LC_MAIN, LC_DYLD_CHAINED_FIXUPS, LC_LOAD_DYLIB
 * /usr/lib/libSystem.B.dylib). Proves dynamic linking, constructors, FP64/NEON,
 * Darwin 24 ZPRINT (80/64/176 B), fstat64, getentropy, ST7789 LCD /dev/fb0
 * shadow readback, and /dev/input0 directly from ARM64 iOS 18.0 code.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef uint32_t u32x4 __attribute__((vector_size(16)));

extern uint32_t ios18_lib_version(void);
extern size_t   ios18_strlen(const char *s);
extern int      ios18_strcmp(const char *a, const char *b);
extern void    *ios18_memset(void *dst, int c, size_t n);
extern void    *ios18_memcpy(void *dst, const void *src, size_t n);
extern uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len);
extern void    *ios18_malloc(size_t n);
extern void     ios18_free(void *p);
extern int      sys_open(const char *path, int flags, int mode);
extern long     sys_read(int fd, void *buf, size_t len);
extern long     sys_write(int fd, const void *buf, size_t len);
extern int      sys_close(int fd);
extern void     sys_exit(int code);
extern int      sys_getpid(void);
extern int      sys_ioctl(int fd, unsigned long req, void *arg);
extern int      sys_fstat(int fd, void *st144);
extern int      sys_getentropy(void *buf, size_t len);
extern long     sys_memorystatus_control(uint32_t cmd, int32_t pid, uint32_t flags, void *buf, size_t sz);
extern int      sys_coalition_policy_get(uint64_t cid, uint32_t flavor, int *out_err);
extern int      sys_sysctlbyname(const char *name, void *oldp, size_t *oldlenp);

static volatile uint32_t g_main_ctor = 0u;
__attribute__((constructor)) static void dyn64_ctor(void) { g_main_ctor = 0x5230u; }

static int mul_add_cb(int x) { return x * 3 + 6; }
static int (*g_fn_ptr)(int) = mul_add_cb; /* Tests DYLD_CHAINED_PTR_64_OFFSET rebase */

static void cputs(int fd, const char *s) { (void)sys_write(fd, s, ios18_strlen(s)); }

typedef unsigned short uint16_t;
struct zprint_meminfo_d24 {
	uint64_t flags, site, size, free, largest, collectable_bytes, mapped, peak;
	uint16_t tag, zone, _resvA[2];
	uint64_t _resv[3];
	char     name[80];
};

struct fb0_draw_text {
	uint32_t magic, y0, fg_bg_rgb565, fg_pixels, bg_pixels, text_fnv1a, fb0_writes_after, shadow_fnv1a;
	char     text[32];
};
struct fb0_user_row {
	uint32_t magic, op, y, geom_wh, nonzero_pixels, row_fnv1a, fb0_writes_after, shadow_fnv1a;
	uint8_t  be_rgb565[480];
};
struct input_live_pkt {
	uint32_t magic, gpio, pon_rt, pon_rsn, rtc, clo, chi, cfrq, seq, evseq, dtb, mpm;
};

__attribute__((noinline)) static int check_fp_and_neon(void) {
	volatile double a = 12.5, b = 3.2, c = 1.5;
	double d = (a * b - c) / 0.5; /* (40.0 - 1.5) / 0.5 = 77.0 */
	int di = (int)d;
	volatile float f1 = 2.5f, f2 = 4.0f;
	if (di != 77 || (int)(f1 * f2) != 10) return -1;

	/* 128-bit AdvSIMD vector arithmetic */
	volatile u32x4 va = { 10u, 20u, 30u, 40u };
	volatile u32x4 vb = { 1u, 2u, 3u, 4u };
	u32x4 vc = va + vb;
	if (vc[0] != 11u || vc[1] != 22u || vc[2] != 33u || vc[3] != 44u) return -2;

	/* 64x64 -> upper 64-bit UMULH check */
	uint64_t x = 0x100000000ull, y = 0x1234567800000000ull, hi = 0ull;
	__asm__ volatile("umulh %0, %1, %2" : "=r"(hi) : "r"(x), "r"(y));
	return (hi == 0x12345678ull) ? 0 : -3;
}

int main(void) {
	int cfd = sys_open("/dev/console", 2 /* O_RDWR */, 0);
	if (cfd < 0) sys_exit(0x50);

	/* 1. Verify constructors, libSystem64 bind, and chained rebase */
	if (g_main_ctor != 0x5230u || ios18_lib_version() != 0x00120000u || g_fn_ptr(6) != 24) {
		sys_close(cfd); sys_exit(0x51);
	}

	/* 2. Verify malloc/memcpy/memset + sysctlbyname("kern.osproductversion") */
	char *ver = (char *)ios18_malloc(32);
	if (!ver) { sys_close(cfd); sys_exit(0x52); }
	ios18_memset(ver, 0, 32);
	size_t vlen = 31;
	if (sys_sysctlbyname("kern.osproductversion", ver, &vlen) != 0 || ios18_strcmp(ver, "18.0") != 0) {
		sys_close(cfd); sys_exit(0x52);
	}
	ios18_free(ver);

	/* 3. Verify FP64/FP32 + 128-bit NEON + UMULH */
	if (check_fp_and_neon() != 0) { sys_close(cfd); sys_exit(0x53); }
	cputs(cfd, "IOS18_FP_NEON_OK!");

	/* 4. Verify Darwin 24 upstream-sized ZPRINT (80 / 64 / 176 B) + fstat64 + getentropy + 557 */
	struct zprint_meminfo_d24 zmi;
	ios18_memset(&zmi, 0, sizeof(zmi));
	if (sizeof(zmi) != 176u ||
	    sys_memorystatus_control(34u, 0, 0u, &zmi, sizeof(zmi)) != 176 ||
	    zmi.size == 0ull || zmi.zone < 10u || zmi.name[0] == '\0') {
		sys_close(cfd); sys_exit(0x54);
	}
	long nsz = sys_memorystatus_control(32u, 0, 0u, (void *)0, 0u);
	long isz = sys_memorystatus_control(33u, 0, 0u, (void *)0, 0u);
	if (nsz < 800 || (nsz % 80) != 0 || isz < 640 || (isz % 64) != 0) {
		sys_close(cfd); sys_exit(0x54);
	}
	uint8_t st144[144];
	if (sys_fstat(cfd, st144) != 0) { sys_close(cfd); sys_exit(0x55); }
	uint8_t rnd[16];
	ios18_memset(rnd, 0, sizeof(rnd));
	if (sys_getentropy(rnd, sizeof(rnd)) != 0) { sys_close(cfd); sys_exit(0x56); }
	int cerr = 0;
	if (sys_coalition_policy_get(0xdeadbeef00001234ull, 1u, &cerr) != -1 || cerr != 3) {
		sys_close(cfd); sys_exit(0x57);
	}
	cputs(cfd, "IOS18_DYN64_OK!");

	/* 5. Drive physical ST7789 /dev/fb0 LCD & sample /dev/input0 directly from ARM64 iOS 18.0 */
	int fb = sys_open("/dev/fb0", 2, 0);
	int ifd = sys_open("/dev/input0", 0, 0);
	if (fb < 0 || ifd < 0) { sys_close(cfd); sys_exit(0x58); }
	struct input_live_pkt il;
	ios18_memset(&il, 0, sizeof(il));
	if (sys_ioctl(ifd, 0x40304d72ul, &il) != 0 || il.magic != 0x4c504e49u) {
		sys_close(ifd); sys_close(fb); sys_close(cfd); sys_exit(0x58);
	}
	struct fb0_draw_text txt;
	ios18_memset(&txt, 0, sizeof(txt));
	txt.y0 = 240u;
	txt.fg_bg_rgb565 = (0xffffu << 16) | 0x03efu;
	ios18_memcpy(txt.text, "IOS18 ARM64 DYN OK  ", 20);
	if (sys_ioctl(fb, 0xc0404d7bul, &txt) != 0 || txt.magic != 0x58544246u || txt.shadow_fnv1a == 0u) {
		sys_close(ifd); sys_close(fb); sys_close(cfd); sys_exit(0x59);
	}
	uint8_t *sh = (uint8_t *)ios18_malloc(16u * 480u);
	struct fb0_user_row row;
	if (!sh) { sys_close(ifd); sys_close(fb); sys_close(cfd); sys_exit(0x59); }
	for (uint32_t r = 0u; r < 16u; r++) {
		ios18_memset(&row, 0, sizeof(row));
		row.op = 2u; row.y = 240u + r;
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) {
			sys_close(ifd); sys_close(fb); sys_close(cfd); sys_exit(0x59);
		}
		ios18_memcpy(sh + r * 480u, row.be_rgb565, 480u);
	}
	if (ios18_fnv1a(sh, 16u * 480u) != txt.shadow_fnv1a) {
		sys_close(ifd); sys_close(fb); sys_close(cfd); sys_exit(0x5a);
	}
	sys_close(ifd);
	sys_close(fb);
	cputs(cfd, "IOS18_LCD64_OK!");
	sys_close(cfd);
	sys_exit(0x18);
	return 0;
}
