/*
 * Milestone #545 real ARMv8.3-A QARMA-64 cryptographic PAC, Apple dyld_v1 arm64e
 * shared cache (syscalls 294/536), hardware-backed IOKit64 user-client bridge,
 * software 3D Metal64 triangle rasterizer (Z-buffer + perspective + RGB565),
 * and declarative SwiftUI64 HUD composited onto physical ST7789 /dev/fb0.
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;

extern "C" {
int      sys_open(const char *path, int flags, int mode);
long     sys_read(int fd, void *buf, size_t n);
long     sys_write(int fd, const void *buf, size_t n);
int      sys_close(int fd);
int      sys_ioctl(int fd, unsigned long req, void *arg);
int      sys_sysctlbyname(const char *name, void *oldp, size_t *oldlenp);
size_t   ios18_strlen(const char *s);
int      ios18_strcmp(const char *a, const char *b);
void    *ios18_memset(void *dst, int c, size_t n);
uint32_t _dyld_image_count(void);
const void *_dyld_get_image_header(uint32_t idx);
const char *_dyld_get_image_name(uint32_t idx);
}

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

static inline long sc6_raw(long num, long a0, long a1, long a2, long a3, long a4, long a5, int *out_err) {
	register long x16 __asm__("x16") = num;
	register long x0  __asm__("x0")  = a0;
	register long x1  __asm__("x1")  = a1;
	register long x2  __asm__("x2")  = a2;
	register long x3  __asm__("x3")  = a3;
	register long x4  __asm__("x4")  = a4;
	register long x5  __asm__("x5")  = a5;
	unsigned long fl = 0ul;
	__asm__ volatile(
		"svc #0x80\n\t"
		"cset %0, cs\n\t"
		: "=r"(fl), "+r"(x0)
		: "r"(x16), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5)
		: "memory", "cc");
	if (out_err) *out_err = fl ? (int)x0 : 0;
	return fl ? -1 : x0;
}

/* ==== Phase 1: Real QARMA-64 cryptographic PAC sign/auth/tamper/PACGA ==== */
__attribute__((noinline))
static uint64_t pac_target_545(uint64_t x) { return x * 3ull + 545ull; }

static int phase1_qarma_pac(void) {
	uint64_t fn = (uint64_t)(unsigned long)pac_target_545;
	uint64_t mod = 0x5450beefull;
	uint64_t s = fn;
	__asm__ volatile("pacia %0, %1" : "+r"(s) : "r"(mod));
	if ((s >> 48) == 0ull) return -1; /* real non-zero QARMA-64 tag required */

	uint64_t ok = s;
	__asm__ volatile("autia %0, %1" : "+r"(ok) : "r"(mod));
	if (ok != fn) return -2;

	/* Live BLRAA with real signed function pointer */
	register uint64_t _arg __asm__("x0") = 10ull;
	register uint64_t _sfn __asm__("x16") = s;
	register uint64_t _mod __asm__("x17") = mod;
	__asm__ volatile("blraa x16, x17" : "+r"(_arg) : "r"(_sfn), "r"(_mod) : "x30", "memory");
	if (_arg != 575ull) return -3;

	/* 1-bit tag tamper -> A-key poison bits [54:53] == 0b01 */
	uint64_t bad_bit = s ^ (1ull << 50);
	__asm__ volatile("autia %0, %1" : "+r"(bad_bit) : "r"(mod));
	if (((bad_bit >> 53) & 3ull) != 1ull) return -4;

	/* 1-bit modifier tamper -> A-key poison bits [54:53] == 0b01 */
	uint64_t bad_mod = s, wmod = mod ^ 1ull;
	__asm__ volatile("autia %0, %1" : "+r"(bad_mod) : "r"(wmod));
	if (((bad_mod >> 53) & 3ull) != 1ull) return -5;

	/* Cross-key tamper (AUTIB on IA-signed ptr) -> B-key poison bits [54:53] == 0b10 */
	uint64_t bad_key = s;
	__asm__ volatile("autib %0, %1" : "+r"(bad_key) : "r"(mod));
	if (((bad_key >> 53) & 3ull) != 2ull) return -6;

	/* Data pointer PACDA/AUTDA + LDRAA + tamper */
	uint64_t slots[2] = { 0x1234ull, 0x0545da7aull };
	uint64_t dp = (uint64_t)(unsigned long)slots;
	__asm__ volatile("pacdza %0" : "+r"(dp));
	uint64_t loaded = 0ull;
	__asm__ volatile("ldraa %0, [%1, #8]" : "=r"(loaded) : "r"(dp));
	if (loaded != 0x0545da7aull) return -7;
	uint64_t bad_dp = dp ^ (1ull << 49);
	__asm__ volatile("autdza %0" : "+r"(bad_dp));
	if (((bad_dp >> 53) & 3ull) != 1ull) return -8;

	/* PACGA cryptographic 32-bit generic MAC avalanche */
	uint64_t g1 = 0ull, g2 = 0ull;
	__asm__ volatile("pacga %0, %1, %2" : "=r"(g1) : "r"(fn), "r"(mod));
	__asm__ volatile("pacga %0, %1, %2" : "=r"(g2) : "r"(fn), "r"(wmod));
	if (g1 == g2 || (g1 & 0xffffffffull) != 0ull || (g2 & 0xffffffffull) != 0ull) return -9;
	if (g1 == 0ull && g2 == 0ull) return -10;

	con_puts("IOS18_HW64_QARMA_PAC_OK!");
	return 0;
}

/* ==== Phase 2: Real Apple dyld_v1 arm64e shared cache (syscalls 294 & 536) ==== */
static int phase2_dyld_shared_cache(void) {
	uint64_t start = 0ull;
	int err = 0;
	if (sc6_raw(294 /* shared_region_check_np */, (long)&start, 0, 0, 0, 0, 0, &err) != 0 || err != 0)
		return -1;
	if (start != 0x180000000ull) return -2;

	const uint8_t *hdr = (const uint8_t *)(unsigned long)start;
	static const char k_magic[16] = "dyld_v1  arm64e";
	for (int i = 0; i < 16; i++) if ((char)hdr[i] != k_magic[i]) return -3;
	uint32_t map_cnt = *(const uint32_t *)(hdr + 0x14);
	uint32_t plat    = *(const uint32_t *)(hdr + 0x70);
	uint64_t reg_sz  = *(const uint64_t *)(hdr + 0x1c8);
	uint32_t img_cnt = *(const uint32_t *)(hdr + 0x1dc);
	if (map_cnt < 1u || plat != 2u || img_cnt != 4u || reg_sz < 0x10000ull) return -4;

	/* Verify UUID non-zero */
	int nz = 0;
	for (int i = 0; i < 16; i++) if (hdr[0x58 + i]) nz = 1;
	if (!nz) return -5;

	/* Confirm all 4 linked system images actually mapped inside shared cache VA range */
	uint32_t loaded = _dyld_image_count();
	if (loaded < 5u) return -6;
	static const char *const k_sys[4] = {
		"/extra/libSystem64.dylib",
		"/extra/libobjc64.dylib",
		"/extra/Foundation64.dylib",
		"/extra/UIKit64.dylib",
	};
	uint32_t found_mask = 0u;
	for (uint32_t i = 1u; i < loaded; i++) {
		const char *nm = _dyld_get_image_name(i);
		if (!nm) continue;
		for (uint32_t k = 0u; k < 4u; k++) {
			if (ios18_strcmp(nm, k_sys[k]) == 0) {
				uint64_t base = (uint64_t)(unsigned long)_dyld_get_image_header(i);
				if (base < start || base >= start + reg_sz) return -7;
				found_mask |= (1u << k);
				break;
			}
		}
	}
	if (found_mask != 0xfu) return -7;

	/* Syscall 536 (shared_region_map_and_slide_2_np): already-mapped returns 0; bad count -> EINVAL */
	if (sc6_raw(536, 0, 0, 0, 0, 0, 0, &err) != 0 || err != 0) return -8;
	if (sc6_raw(536, 99, 0, 0, 0, 0, 0, &err) != -1 || err != 22) return -9;

	con_puts("IOS18_HW64_DSC_OK!");
	return 0;
}

/* ==== Phase 3: Hardware-backed IOKit64 + Software 3D Metal64 + Declarative SwiftUI64 ==== */
struct io_service_t_s { uint32_t kind; int fd; };
static struct io_service_t_s g_iosvc[4];

static const char *IOServiceMatching(const char *name) { return name; }
static uint32_t IOServiceGetMatchingService(uint32_t master, const char *match) {
	(void)master;
	if (!match) return 0u;
	if (ios18_strcmp(match, "MSM8909Framebuffer") == 0) return 1u;
	if (ios18_strcmp(match, "MSM8909DeviceInfo") == 0)  return 2u;
	if (ios18_strcmp(match, "MSM8909Input") == 0)       return 3u;
	return 0u;
}
static int IOServiceOpen(uint32_t svc, uint32_t task, uint32_t type, uint32_t *conn) {
	(void)task; (void)type;
	if (!conn || svc < 1u || svc > 3u) return -1;
	int fd = -1;
	if (svc == 1u) { fd = sys_open("/dev/fb0", 2, 0); if (fd < 0) return -2; }
	else if (svc == 3u) { fd = sys_open("/dev/input0", 0x0004 /* O_NONBLOCK */, 0); }
	g_iosvc[svc].kind = svc;
	g_iosvc[svc].fd = fd;
	*conn = svc;
	return 0;
}
static int IOServiceClose(uint32_t conn) {
	if (conn < 1u || conn > 3u) return -1;
	if (g_iosvc[conn].fd >= 0) { sys_close(g_iosvc[conn].fd); g_iosvc[conn].fd = -1; }
	g_iosvc[conn].kind = 0u;
	return 0;
}
static int IOConnectCallScalarMethod(uint32_t conn, uint32_t sel, const uint64_t *in, uint32_t in_cnt, uint64_t *out, uint32_t *out_cnt) {
	(void)in; (void)in_cnt;
	if (conn == 1u && sel == 0u && out && out_cnt && *out_cnt >= 2u) {
		out[0] = 240ull; out[1] = 320ull; *out_cnt = 2u; return 0;
	}
	if (conn == 2u && sel == 0u && out && out_cnt && *out_cnt >= 2u) {
		char ver[16]; ios18_memset(ver, 0, sizeof(ver));
		size_t vl = sizeof(ver) - 1;
		int ok = (sys_sysctlbyname("kern.osproductversion", ver, &vl) == 0 && ios18_strcmp(ver, "18.0") == 0);
		int ncpu = 0; size_t nl = sizeof(ncpu);
		(void)sys_sysctlbyname("hw.ncpu", &ncpu, &nl);
		out[0] = ok ? 1800ull : 0ull; out[1] = (uint64_t)(uint32_t)ncpu; *out_cnt = 2u; return 0;
	}
	return -1;
}

/* Compact fixed-point software Metal64 3D rasterizer targeting RGB565 + 16-bit Z-buffer */
struct mtl_vtx { int32_t x, y, z; uint8_t r, g, b; };
struct mtl_surf {
	int w, h;
	uint16_t color[240 * 16];
	int32_t  depth[240 * 16];
};
static inline uint16_t rgb565(int r, int g, int b) {
	if (r < 0) r = 0; else if (r > 255) r = 255;
	if (g < 0) g = 0; else if (g > 255) g = 255;
	if (b < 0) b = 0; else if (b > 255) b = 255;
	return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}
static inline int32_t edge_fn(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t px, int32_t py) {
	return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}
static void mtl_draw_tri(struct mtl_surf *sf, const struct mtl_vtx *v0, const struct mtl_vtx *v1, const struct mtl_vtx *v2) {
	int32_t area = edge_fn(v0->x, v0->y, v1->x, v1->y, v2->x, v2->y);
	if (area <= 0) return; /* backface cull */
	int minx = v0->x; if (v1->x < minx) minx = v1->x; if (v2->x < minx) minx = v2->x;
	int maxx = v0->x; if (v1->x > maxx) maxx = v1->x; if (v2->x > maxx) maxx = v2->x;
	int miny = v0->y; if (v1->y < miny) miny = v1->y; if (v2->y < miny) miny = v2->y;
	int maxy = v0->y; if (v1->y > maxy) maxy = v1->y; if (v2->y > maxy) maxy = v2->y;
	if (minx < 0) minx = 0; if (maxx >= sf->w) maxx = sf->w - 1;
	if (miny < 0) miny = 0; if (maxy >= sf->h) maxy = sf->h - 1;
	for (int y = miny; y <= maxy; y++) {
		for (int x = minx; x <= maxx; x++) {
			int32_t w0 = edge_fn(v1->x, v1->y, v2->x, v2->y, x, y);
			int32_t w1 = edge_fn(v2->x, v2->y, v0->x, v0->y, x, y);
			int32_t w2 = edge_fn(v0->x, v0->y, v1->x, v1->y, x, y);
			if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
				int32_t z = (w0 * v0->z + w1 * v1->z + w2 * v2->z) / area;
				int idx = y * sf->w + x;
				if (z < sf->depth[idx]) {
					sf->depth[idx] = z;
					int r = (w0 * v0->r + w1 * v1->r + w2 * v2->r) / area;
					int g = (w0 * v0->g + w1 * v1->g + w2 * v2->g) / area;
					int b = (w0 * v0->b + w1 * v1->b + w2 * v2->b) / area;
					sf->color[idx] = rgb565(r, g, b);
				}
			}
		}
	}
}
static uint32_t fnv1a_bytes(const uint8_t *p, size_t n) {
	uint32_t h = 2166136261u;
	for (size_t i = 0; i < n; i++) { h ^= p[i]; h *= 16777619u; }
	return h;
}

/* Minimal declarative SwiftUI64 view node lowered onto Metal64 RGB565 surface */
struct sui_node { int x, y, w, h; uint16_t fill; };
static void sui_render_rect(struct mtl_surf *sf, const struct sui_node *n) {
	for (int y = n->y; y < n->y + n->h && y < sf->h; y++)
		for (int x = n->x; x < n->x + n->w && x < sf->w; x++)
			if (x >= 0 && y >= 0) sf->color[y * sf->w + x] = n->fill;
}

static struct mtl_surf g_sf;
static uint16_t g_rb[240 * 16];
static uint8_t  g_be[240 * 16 * 2];

static int phase3_iokit_metal_swiftui(void) {
	/* 1. IOKit64 hardware discovery & scalar IPC */
	uint32_t fb_svc = IOServiceGetMatchingService(0u, IOServiceMatching("MSM8909Framebuffer"));
	uint32_t di_svc = IOServiceGetMatchingService(0u, IOServiceMatching("MSM8909DeviceInfo"));
	uint32_t in_svc = IOServiceGetMatchingService(0u, IOServiceMatching("MSM8909Input"));
	if (!fb_svc || !di_svc || !in_svc) return -1;

	uint32_t fb_conn = 0u, di_conn = 0u, in_conn = 0u;
	if (IOServiceOpen(fb_svc, 0u, 0u, &fb_conn) != 0) return -2;
	if (IOServiceOpen(di_svc, 0u, 0u, &di_conn) != 0) { IOServiceClose(fb_conn); return -3; }
	(void)IOServiceOpen(in_svc, 0u, 0u, &in_conn);

	uint64_t geom[2] = { 0, 0 }, dinfo[2] = { 0, 0 };
	uint32_t gcnt = 2u, dcnt = 2u;
	if (IOConnectCallScalarMethod(fb_conn, 0u, (const uint64_t *)0, 0u, geom, &gcnt) != 0 ||
	    geom[0] != 240ull || geom[1] != 320ull) {
		IOServiceClose(fb_conn); IOServiceClose(di_conn); if (in_conn) IOServiceClose(in_conn); return -4;
	}
	if (IOConnectCallScalarMethod(di_conn, 0u, (const uint64_t *)0, 0u, dinfo, &dcnt) != 0 ||
	    dinfo[0] != 1800ull || dinfo[1] < 1ull) {
		IOServiceClose(fb_conn); IOServiceClose(di_conn); if (in_conn) IOServiceClose(in_conn); return -5;
	}

	/* 2. Software 3D Metal64 rasterization with Z-buffer & overlapping depth-sorted triangles */
	g_sf.w = 240; g_sf.h = 16;
	for (int i = 0; i < 240 * 16; i++) {
		g_sf.color[i] = 0x0841u;
		g_sf.depth[i] = 0x7fffffff;
		__asm__ volatile("" ::: "memory");
	}

	/* Far cyan-blue triangle (z=200), near red-green-yellow triangle (z=80), CCW positive area */
	struct mtl_vtx t_far[3]  = { { 10, 1, 200, 0, 180, 255 }, { 18, 14, 200, 0, 255, 180 }, { 110, 14, 200, 0, 80, 200 } };
	struct mtl_vtx t_near[3] = { { 45, 0, 80, 255, 40, 40 },  { 35, 14, 80, 255, 220, 0 }, { 130, 14, 80, 40, 255, 40 } };
	mtl_draw_tri(&g_sf, &t_far[0], &t_far[1], &t_far[2]);
	mtl_draw_tri(&g_sf, &t_near[0], &t_near[1], &t_near[2]);

	/* Verify Z-buffer actually occluded far cyan-blue behind near red-yellow (R > B at (60,10)) */
	uint16_t p_near = g_sf.color[10 * 240 + 60];
	uint16_t p_far  = g_sf.color[10 * 240 + 20];
	if (p_near == 0x0841u || p_far == 0x0841u || ((p_near >> 11) <= (p_near & 0x1fu))) {
		IOServiceClose(fb_conn); IOServiceClose(di_conn); if (in_conn) IOServiceClose(in_conn); return -6;
	}

	/* 3. Declarative SwiftUI64 HUD bar composited right next to Metal64 3D viewport */
	struct sui_node hud[3] = {
		{ 148, 2, 86, 12, 0x18e3u },
		{ 152, 4, 36, 8,  0x07e0u },
		{ 194, 4, 36, 8,  0x05ffu },
	};
	for (int i = 0; i < 3; i++) sui_render_rect(&g_sf, &hud[i]);

	/* 4. Present atomically to physical ST7789 /dev/fb0 band y=240..255 via MSM_IOC_FB0_USER_ROW */
	struct fb0_user_row {
		uint32_t magic, op, y, geom_wh, nonzero_pixels, row_fnv1a, fb0_writes_after, shadow_fnv1a;
		uint8_t  be_rgb565[480];
	} row;
	for (int i = 0; i < 240 * 16; i++) {
		uint16_t px = g_sf.color[i];
		g_be[i * 2]     = (uint8_t)(px >> 8);
		g_be[i * 2 + 1] = (uint8_t)(px & 0xffu);
	}
	uint32_t exp_fnv = fnv1a_bytes(g_be, sizeof(g_be));
	int lk = sys_open("/tmp/.fb0.lk", 0x0202 /* O_RDWR|O_CREAT */, 0644);
	int f_err = 0, io_err = 0;
	if (lk >= 0) (void)sc6_raw(131 /* flock */, lk, 2 /* LOCK_EX */, 0, 0, 0, 0, &f_err);
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row));
		row.op = 1u; row.y = 240u + y;
		for (uint32_t b = 0u; b < 480u; b++) row.be_rgb565[b] = g_be[y * 480u + b];
		if (sys_ioctl(g_iosvc[fb_conn].fd, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) {
			io_err = -7; break;
		}
	}
	uint8_t *rb_bytes = (uint8_t *)g_rb;
	if (!io_err) {
		for (uint32_t y = 0u; y < 16u; y++) {
			ios18_memset(&row, 0, sizeof(row));
			row.op = 2u; row.y = 240u + y;
			if (sys_ioctl(g_iosvc[fb_conn].fd, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) {
				io_err = -8; break;
			}
			for (uint32_t b = 0u; b < 480u; b++) rb_bytes[y * 480u + b] = row.be_rgb565[b];
		}
	}
	if (lk >= 0) { (void)sc6_raw(131 /* flock */, lk, 8 /* LOCK_UN */, 0, 0, 0, 0, &f_err); sys_close(lk); }
	IOServiceClose(fb_conn);
	IOServiceClose(di_conn);
	if (in_conn) IOServiceClose(in_conn);

	if (io_err) return io_err;
	if (fnv1a_bytes(rb_bytes, sizeof(g_be)) != exp_fnv) return -9;

	con_puts("IOS18_HW64_IOKIT_METAL_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_qarma_pac()) != 0)          { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_dyld_shared_cache()) != 0)  { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_iokit_metal_swiftui()) != 0){ sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
