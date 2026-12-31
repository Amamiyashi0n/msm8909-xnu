/*
 * #552: Genuine native 32-bit armv7 dynamic PIE executable (/extra/ios18_v7k_dyn)
 * with LC_BUILD_VERSION(PLATFORM_IOS=2, minos=18.0, sdk=18.0) emitted natively by ld64
 * (zero header patching). Loaded by xnu-10063 mach_loader.c -> /usr/lib/dyld ->
 * /usr/lib/libSystem.B.dylib -> /extra/ios18_v7k_dyn. Must stay 0-blx.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned int size_t;

extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_getpid(void);
extern uint32_t xsys_dyld_image_count(void);
extern uint32_t xsys_dyld_get_image_header(uint32_t idx);

static inline int32_t sys3_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile("svc #0x80\n\tmov %1, #0\n\tmovcs %1, #1\n\t"
	    : "+r"(r0), "=r"(cf), "+r"(r1) : "r"(r2), "r"(r12) : "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
static inline int32_t sys4_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile("svc #0x80\n\tmov %1, #0\n\tmovcs %1, #1\n\t"
	    : "+r"(r0), "=r"(cf), "+r"(r1) : "r"(r2), "r"(r3), "r"(r12) : "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
static inline int32_t sys6_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile("svc #0x80\n\tmov %1, #0\n\tmovcs %1, #1\n\t"
	    : "+r"(r0), "=r"(cf), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r12) : "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}

static size_t d_len(const char *s) { size_t n = 0; while (s[n]) n++; return n; }

int main(void) {
	int fd = xsys_open("/dev/console", 2u, 0u);
	if (xsys_getpid() <= 0 || xsys_dyld_image_count() < 2u) return 0x71;
	const uint32_t *mh = (const uint32_t *)xsys_dyld_get_image_header(0u);
	if (!mh || mh[0] != 0xfeedfaceu) return 0x72;

	/* Verify LC_BUILD_VERSION(PLATFORM_IOS=2, minos=18.0, sdk=18.0) on our own mapped PIE header! */
	uint32_t ncmds = mh[4];
	const uint8_t *p = (const uint8_t *)(mh + 7);
	int saw_ios18 = 0;
	for (uint32_t i = 0u; i < ncmds; i++) {
		uint32_t cmd = *(const uint32_t *)(p + 0);
		uint32_t csz = *(const uint32_t *)(p + 4);
		if (cmd == 0x32u && csz >= 24u) {
			uint32_t plat = *(const uint32_t *)(p + 8);
			uint32_t minos = *(const uint32_t *)(p + 12);
			uint32_t sdk = *(const uint32_t *)(p + 16);
			if (plat == 2u && minos == 0x00120000u && sdk == 0x00120000u) saw_ios18 = 1;
		}
		if (csz < 8u) break;
		p += csz;
	}
	if (!saw_ios18) return 0x73;

	/* Verify kern.osproductversion == "18.0" & Darwin 24 syscall 535 + 67 through dynamic libSystem! */
	int e = 0;
	char ver[16];
	size_t vl = sizeof(ver);
	static const char pv[] = "kern.osproductversion";
	if (sys6_cf(274, (uint32_t)pv, sizeof(pv) - 1u, (uint32_t)ver, (uint32_t)&vl, 0u, 0u, &e) != 0) return 0x74;
	if (ver[0] != '1' || ver[1] != '8' || ver[2] != '.' || ver[3] != '0') return 0x75;
	if (sys4_cf(535, 0x24680u, 0u, 1u, 0u, &e) != 0 || e != 0) return 0x76;
	if (sys4_cf(535, 0u, 0u, 0u, 0u, &e) != 0 || e != 0) return 0x77;
	static const uint8_t uuid[16] = { 0x32,0x18,0x00,0x52,0x64,0x79,0x6e,0x2d,0x70,0x69,0x65,0x2d,0x31,0x38,0x2e,0x30 };
	static const char spath[] = "/extra/ios18_v7k_dyn";
	if (sys3_cf(67, (uint32_t)uuid, (uint32_t)spath, sizeof(spath) - 1u, &e) != 0 || e != 0) return 0x78;

	if (fd >= 0) {
		static const char msg[] = "IOS18_V7K_DYN_OK!";
		(void)xsys_write(fd, msg, (uint32_t)d_len(msg));
		(void)xsys_close(fd);
	}
	return 0x18;
}
