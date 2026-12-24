/*
 * Phase 2B: Standalone read-only executable /extra/msh smoke binary (EXRD container).
 * Lives outside the fixed 335-page mockfs payload; verifies Mach-O __DATA COW,
 * /extra readdir, /extra/msh read, kern.bootargs exrd_pa visibility, and RO guards.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned int size_t;

static volatile uint32_t g_msh_magic = 0x4d534831u; /* "MSH1" in __DATA */
static volatile uint32_t g_msh_counter = 0u;        /* zero-init in __bss */
static int g_con_fd = -1;

static inline int32_t sys0(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return r0;
}
static inline int32_t sys1(int32_t num, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys3(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r12) : "memory", "cc");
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
static inline int32_t sys1_cf(int32_t num, uint32_t a0, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf)
		: "r"(r12)
		: "r1", "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
static inline int32_t sys4(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys6(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}

static size_t c_strlen(const char *s) { size_t n = 0u; while (s[n]) n++; return n; }
static int c_streq(const char *a, const char *b) {
	while (*a && *a == *b) { a++; b++; }
	return (*a == '\0' && *b == '\0');
}
static int c_contains(const char *hay, uint32_t hlen, const char *needle) {
	uint32_t nlen = (uint32_t)c_strlen(needle);
	if (nlen == 0u || nlen > hlen) return 0;
	for (uint32_t i = 0u; i + nlen <= hlen; i++) {
		int match = 1;
		for (uint32_t j = 0u; j < nlen; j++) {
			if (hay[i + j] != needle[j]) { match = 0; break; }
		}
		if (match) return 1;
	}
	return 0;
}
static void con_puts(const char *s) {
	if (g_con_fd >= 0) {
		sys3(4, (uint32_t)g_con_fd, (uint32_t)s, (uint32_t)c_strlen(s));
	}
}

static int check_extra_dir(void) {
	int err = 0;
	int dfd = sys3_cf(5, (uint32_t)"/extra", 0u, 0u, &err);
	if (dfd < 0 || err != 0) return 0;
	uint8_t dbuf[512];
	uint32_t basep = 0u;
	int n = sys4(196, (uint32_t)dfd, (uint32_t)dbuf, sizeof(dbuf), (uint32_t)&basep);
	sys1(6, (uint32_t)dfd);
	if (n <= 0) return 0;
	int saw_msh = 0;
	int off = 0;
	while (off + 8 <= n) {
		uint16_t reclen = *(const uint16_t *)(dbuf + off + 4);
		uint8_t namlen = dbuf[off + 7];
		if (reclen < 8u || off + (int)reclen > n) break;
		if (namlen == 3u && dbuf[off + 8] == 'm' && dbuf[off + 9] == 's' && dbuf[off + 10] == 'h') {
			saw_msh = 1;
			break;
		}
		off += (int)reclen;
	}
	return saw_msh;
}

static int check_extra_read(void) {
	int err = 0;
	int fd = sys3_cf(5, (uint32_t)"/extra/msh", 0u, 0u, &err);
	if (fd < 0 || err != 0) return 0;
	uint32_t hdr[2] = { 0u, 0u };
	int rn = sys3(3, (uint32_t)fd, (uint32_t)hdr, sizeof(hdr));
	sys1(6, (uint32_t)fd);
	return (rn == (int)sizeof(hdr) && hdr[0] == 0xfeedfaceu);
}

static int check_bootargs_exrd(void) {
	int name_mib[2] = { 0, 3 }; /* CTL_UNSPEC, name2oid */
	int ba_mib[8];
	uint32_t ba_mlen = sizeof(ba_mib);
	char ba_buf[256];
	uint32_t ba_blen = sizeof(ba_buf) - 1u;
	const char *qname = "kern.bootargs";
	if (sys6(202, (uint32_t)name_mib, 2u, (uint32_t)ba_mib, (uint32_t)&ba_mlen, (uint32_t)qname, 13u) != 0) {
		return 0;
	}
	if (ba_mlen < 8u || ba_mlen > sizeof(ba_mib)) return 0;
	if (sys6(202, (uint32_t)ba_mib, ba_mlen / 4u, (uint32_t)ba_buf, (uint32_t)&ba_blen, 0u, 0u) != 0) {
		return 0;
	}
	if (ba_blen >= sizeof(ba_buf)) ba_blen = sizeof(ba_buf) - 1u;
	ba_buf[ba_blen] = '\0';
	return c_contains(ba_buf, ba_blen, "exrd_pa=") && c_contains(ba_buf, ba_blen, "exrd_sz=");
}

int c_main(int argc, char **argv) {
	g_con_fd = sys3(5, (uint32_t)"/dev/console", 2u, 0u);
	int rc = 0x77;

	if (g_msh_magic != 0x4d534831u || g_msh_counter != 0u) {
		rc = 0x70;
		goto done;
	}
	g_msh_counter = 1u;

	if (argc >= 2 && c_streq(argv[1], "--smoke")) {
		int ok_dir = check_extra_dir();
		int ok_rd = check_extra_read();
		int ok_ba = check_bootargs_exrd();
		/* Verify /extra is read-only: create and unlink must both fail via CF=1 errno. */
		int ro_err = 0, ul_err = 0;
		int ro_fd = sys3_cf(5, (uint32_t)"/extra/ro_probe", 0x602u, 0644u, &ro_err);
		if (ro_fd >= 0) sys1(6, (uint32_t)ro_fd);
		int ul_rc = sys1_cf(10, (uint32_t)"/extra/msh", &ul_err);
		int ok_ro = (ro_fd < 0 && (ro_err == 2 || ro_err == 30) && ul_rc < 0 && ul_err == 30) ? 1 : 0;
		if (ok_dir && ok_rd && ok_ba && ok_ro && sys0(20) > 0 && g_msh_counter == 1u) {
			con_puts("EXRD_EXTRA_MSH_OK!");
		} else {
			rc = (0x71 + (ok_dir ? 0 : 1) + (ok_rd ? 0 : 2) + (ok_ba ? 0 : 4) + (ok_ro ? 0 : 8));
		}
	} else {
		con_puts("EXRD_MSH_READY!");
	}

done:
	if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
	return rc;
}

__attribute__((naked, used)) void _start(void) {
	__asm__ volatile(
		"ldr r0, [sp, #0]\n\t"
		"add r1, sp, #4\n\t"
		"bic sp, sp, #7\n\t"
		"bl _c_main\n\t"
		"mov r12, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
