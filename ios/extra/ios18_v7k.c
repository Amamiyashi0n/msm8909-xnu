/*
 * #551: Native 32-bit armv7k Mach-O (MH_MAGIC) stamped with
 * LC_BUILD_VERSION(PLATFORM_IOS=2, minos=18.0, sdk=18.0).
 * Exercises Darwin 24 syscalls 67/68/535 and telemetry sysctls directly on XNU-10063.
 * Must stay 0-blx.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned int size_t;

static inline int32_t sys1(int32_t num, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys3_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r2), "r"(r12)
		: "memory", "cc");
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
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r2), "r"(r3), "r"(r12)
		: "memory", "cc");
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
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r12)
		: "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
__attribute__((naked)) static int32_t sys9_cf(
	int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
	uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, int *out_err)
{
	__asm__ volatile(
		"push {r4, r5, r6, r8, lr}\n\t"
		"sub sp, sp, #44\n\t"
		"mov r12, r0\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"ldr r3, [sp, #64]\n\t"
		"ldr r4, [sp, #68]\n\t"
		"ldr r5, [sp, #72]\n\t"
		"ldr r6, [sp, #76]\n\t"
		"ldr r8, [sp, #80]\n\t"
		"str r8, [sp, #28]\n\t"
		"ldr r8, [sp, #84]\n\t"
		"str r8, [sp, #32]\n\t"
		"svc #0x80\n\t"
		"ldr r8, [sp, #88]\n\t"
		"mov r2, #0\n\t"
		"movcs r2, #1\n\t"
		"cmp r8, #0\n\t"
		"beq 1f\n\t"
		"cmp r2, #0\n\t"
		"moveq r3, #0\n\t"
		"streq r3, [r8]\n\t"
		"strne r0, [r8]\n\t"
		"1:\n\t"
		"cmp r2, #0\n\t"
		"mvnne r0, #0\n\t"
		"add sp, sp, #44\n\t"
		"pop {r4, r5, r6, r8, pc}\n\t"
	);
}

struct msm_oslog_coproc_stats {
	uint32_t total_msgs, dropped_msgs, reg_count, last_type;
	uint32_t last_offset, last_stream, last_len, last_registered;
	uint64_t last_timestamp;
	uint8_t  last_uuid[16];
	char     last_msg[48];
};

struct msm_objc_bp_assist_stat {
	uint32_t count, last_pid;
	uint64_t last_adr, last_ctl;
};

static size_t v_len(const char *s) { size_t n = 0; while (s[n]) n++; return n; }
static int v_memeq(const void *a, const void *b, size_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (size_t i = 0; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}
static void v_puts(int fd, const char *s) {
	int e = 0;
	if (fd >= 0) (void)sys3_cf(4, (uint32_t)fd, (uint32_t)s, (uint32_t)v_len(s), &e);
}
static void fail(int fd, uint32_t code) {
	char buf[16];
	const char *hx = "0123456789abcdef";
	buf[0] = 'V'; buf[1] = '7'; buf[2] = 'K'; buf[3] = '_';
	buf[4] = 'F'; buf[5] = hx[(code >> 4) & 0xfu]; buf[6] = hx[code & 0xfu]; buf[7] = '!'; buf[8] = 0;
	v_puts(fd, buf);
	if (fd >= 0) (void)sys1(6, (uint32_t)fd);
	(void)sys1(1, 0x70u + (code & 0x0fu));
	for (;;) {}
}

void _start(void) {
	int e = 0;
	int fd = sys3_cf(5, (uint32_t)"/dev/console", 2u, 0u, &e);
	static const uint8_t uuid[16] = { 0x32,0x18,0x00,0x51,0x76,0x37,0x6b,0x2d,0x69,0x6f,0x73,0x31,0x38,0x64,0x32,0x34 };
	static const char path[] = "/extra/ios18_v7k";
	static const char msg[] = "IOS18_V7K_LOG";

	/* 1. Syscall 67: oslog_coproc_reg (EINVAL on len=0, then valid reg) */
	(void)sys3_cf(67, (uint32_t)uuid, (uint32_t)path, 0u, &e);
	if (e != 22) fail(fd, 0x01u);
	if (sys3_cf(67, (uint32_t)uuid, (uint32_t)path, sizeof(path) - 1u, &e) != 0 || e != 0) fail(fd, 0x02u);

	/* 2. Syscall 68: oslog_coproc (ERANGE on 256, then valid 9-word registered log) */
	(void)sys9_cf(68, (uint32_t)msg, 256u, 0u, 1u, (uint32_t)uuid, 0x11223344u, 0x00000001u, 3u, 5u, &e);
	if (e != 34) fail(fd, 0x03u);
	if (sys9_cf(68, (uint32_t)msg, sizeof(msg) - 1u, 0u, 1u, (uint32_t)uuid, 0x11223344u, 0x00000001u, 3u, 5u, &e) != 0 || e != 0)
		fail(fd, 0x04u);

	/* 3. Syscall 535: objc_bp_assist_cfg_np (EINVAL on ctl=2 & unaligned, valid set/readback/clear) */
	(void)sys4_cf(535, 0x12340u, 0u, 2u, 0u, &e);
	if (e != 22) fail(fd, 0x05u);
	(void)sys4_cf(535, 0x1001u, 0u, 1u, 0u, &e);
	if (e != 22) fail(fd, 0x06u);
	if (sys4_cf(535, 0x12340u, 0u, 1u, 0u, &e) != 0 || e != 0) fail(fd, 0x07u);

	struct msm_objc_bp_assist_stat bs;
	size_t bl = sizeof(bs);
	static const char n_bp[] = "kern.objc_bp_assist_stat";
	if (sys6_cf(274, (uint32_t)n_bp, sizeof(n_bp) - 1u, (uint32_t)&bs, (uint32_t)&bl, 0u, 0u, &e) != 0 || bl != 24u)
		fail(fd, 0x08u);
	if (bs.last_adr != 0x12340ull || bs.last_ctl != 1ull) fail(fd, 0x09u);
	if (sys4_cf(535, 0u, 0u, 0u, 0u, &e) != 0 || e != 0) fail(fd, 0x0au);

	/* 4. Telemetry readback for kern.oslog_coproc_stats */
	struct msm_oslog_coproc_stats os;
	size_t ol = sizeof(os);
	static const char n_os[] = "kern.oslog_coproc_stats";
	if (sys6_cf(274, (uint32_t)n_os, sizeof(n_os) - 1u, (uint32_t)&os, (uint32_t)&ol, 0u, 0u, &e) != 0 || ol != 104u)
		fail(fd, 0x0bu);
	if (os.last_registered != 1u || os.last_len != sizeof(msg) - 1u || os.last_offset != 3u || os.last_stream != 5u)
		fail(fd, 0x0cu);
	if (os.last_timestamp != 0x0000000111223344ull || !v_memeq(os.last_msg, msg, sizeof(msg) - 1u))
		fail(fd, 0x0du);

	v_puts(fd, "IOS18_V7K_OK!");
	if (fd >= 0) (void)sys1(6, (uint32_t)fd);
	(void)sys1(1, 0x18u);
	for (;;) {}
}
