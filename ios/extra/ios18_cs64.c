/*
 * Milestone #547: Real Apple LC_CODE_SIGNATURE + SYS_csops (169/170) + live
 * 1-bit __TEXT tamper rejection + direct /usr/lib/libz.1.dylib (unmodified
 * upstream zlib 1.2.12) resolution inside /extra/dyld_shared_cache_arm64e.
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_read(int fd, void *buf, size_t n);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   sys_unlink(const char *path);
extern void *dlopen(const char *path, int mode);
extern void *dlsym(void *handle, const char *sym);
extern int   dlclose(void *handle);
extern uint32_t _dyld_image_count(void);
extern const char *_dyld_get_image_name(uint32_t idx);
extern const void *_dyld_get_image_header(uint32_t idx);

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }

static inline long sc6_raw(long num, long a0, long a1, long a2, long a3, long a4, long a5, int *out_err) {
	register long x16 __asm__("x16") = num;
	register long x0  __asm__("x0")  = a0;
	register long x1  __asm__("x1")  = a1;
	register long x2  __asm__("x2")  = a2;
	register long x3  __asm__("x3")  = a3;
	register long x4  __asm__("x4")  = a4;
	register long x5  __asm__("x5")  = a5;
	unsigned long fl = 0ul;
	__asm__ volatile("svc #0x80\n\tcset %0, cs\n\t"
		: "=r"(fl), "+r"(x0)
		: "r"(x16), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5)
		: "memory", "cc");
	if (out_err) *out_err = fl ? (int)x0 : 0;
	return fl ? -1 : x0;
}

static int phase1_csops(void) {
	int err = 0;
	uint32_t flags = 0u, cat = 0u;
	uint64_t slice_off = 99ull;
	uint8_t cdhash[20], ent[1024], hdr8[8];
	char id[96], team[64];

	/* Wrong pid -> ESRCH (3) */
	if (sc6_raw(169, 99999, 0, (long)&flags, 4, 0, 0, &err) != -1 || err != 3) return -1;

	/* CS_OPS_STATUS: CS_VALID (1) | CS_ADHOC (2) | CS_HARD (0x100) | CS_KILL (0x200) | CS_RUNTIME (0x10000) */
	if (sc6_raw(169, 0, 0, (long)&flags, 4, 0, 0, &err) != 0 || err != 0) return -2;
	if ((flags & 0x00010303u) != 0x00010303u) return -3;

	/* CS_OPS_CDHASH: 20 non-zero bytes */
	memset(cdhash, 0, sizeof(cdhash));
	if (sc6_raw(169, 0, 5, (long)cdhash, 20, 0, 0, &err) != 0 || err != 0) return -4;
	int nz = 0; for (int i = 0; i < 20; i++) if (cdhash[i]) nz = 1;
	if (!nz) return -5;

	/* CS_OPS_PIDOFFSET: thin arm64 -> 0 */
	if (sc6_raw(169, 0, 6, (long)&slice_off, 8, 0, 0, &err) != 0 || slice_off != 0ull) return -6;

	/* CS_OPS_IDENTITY & CS_OPS_TEAMID */
	memset(id, 0, sizeof(id)); memset(team, 0, sizeof(team));
	if (sc6_raw(169, 0, 11, (long)id, sizeof(id), 0, 0, &err) != 0) return -7;
	if (strcmp(id, "com.msm8909.ios18.cs64") != 0) return -8;
	if (sc6_raw(169, 0, 14, (long)team, sizeof(team), 0, 0, &err) != 0) return -9;
	if (strcmp(team, "MSM8909DEV") != 0) return -10;

	/* CS_OPS_ENTITLEMENTS_BLOB: short probe returns ERANGE (34) + 8-byte BE header */
	memset(hdr8, 0, sizeof(hdr8));
	if (sc6_raw(169, 0, 7, (long)hdr8, 8, 0, 0, &err) != -1 || err != 34) return -11;
	uint32_t emagic = ((uint32_t)hdr8[0] << 24) | ((uint32_t)hdr8[1] << 16) | ((uint32_t)hdr8[2] << 8) | hdr8[3];
	uint32_t elen   = ((uint32_t)hdr8[4] << 24) | ((uint32_t)hdr8[5] << 16) | ((uint32_t)hdr8[6] << 8) | hdr8[7];
	if (emagic != 0xfade7171u || elen < 32u || elen >= sizeof(ent)) return -12;
	memset(ent, 0, sizeof(ent));
	if (sc6_raw(169, 0, 7, (long)ent, elen, 0, 0, &err) != 0) return -13;
	ent[elen] = '\0';
	if (!strstr((const char *)(ent + 8), "MSM8909DEV.com.msm8909.ios18.cs64")) return -14;

	/* CS_OPS_VALIDATION_CATEGORY: local signing (7) */
	if (sc6_raw(169, 0, 17, (long)&cat, 4, 0, 0, &err) != 0 || cat != 7u) return -15;

	/* CS_OPS_MARKRESTRICT sticky flag via csops_audittoken (170) */
	if (sc6_raw(170, 0, 8, 0, 0, 0, 0, &err) != 0) return -16;
	if (sc6_raw(169, 0, 0, (long)&flags, 4, 0, 0, &err) != 0 || !(flags & 0x800u)) return -17;

	con_puts("IOS18_CS64_CSOPS_OK!");
	return 0;
}

static uint8_t g_copy[65536];
static int phase2_tamper_reject(void) {
	const char *tmp = "/tmp/cs_tamper64";
	int rfd = sys_open("/extra/ios18_cs64", 0, 0);
	if (rfd < 0) return -1;
	long tot = 0, n;
	while (tot < (long)sizeof(g_copy) && (n = sys_read(rfd, g_copy + tot, sizeof(g_copy) - (size_t)tot)) > 0) tot += n;
	sys_close(rfd);
	if (tot < 0x2000) return -2;
	/* Flip 1 bit inside __TEXT page 1 (covered by CodeDirectory SHA-256) */
	g_copy[0x1200] ^= 0x01u;
	(void)sys_unlink(tmp);
	int wfd = sys_open(tmp, 0x0601 /* O_WRONLY|O_CREAT|O_TRUNC */, 0755);
	if (wfd < 0) return -3;
	long wn = sys_write(wfd, g_copy, (size_t)tot);
	sys_close(wfd);
	if (wn != tot) { (void)sys_unlink(tmp); return -4; }

	/* Fork & execve tampered binary via XNU -> arm64run must reject with exit 0x69 */
	int err = 0;
	long pid = sc6_raw(2 /* SYS_fork */, 0, 0, 0, 0, 0, 0, &err);
	if (pid < 0) { (void)sys_unlink(tmp); return -5; }
	if (pid == 0) {
		char *argv[2] = { (char *)tmp, NULL };
		char *envp[1] = { NULL };
		(void)sc6_raw(59 /* SYS_execve */, (long)tmp, (long)argv, (long)envp, 0, 0, 0, &err);
		(void)sc6_raw(1 /* SYS_exit */, 0x77, 0, 0, 0, 0, 0, &err);
		for (;;) {}
	}
	int status = 0;
	long wr = -1;
	for (int k = 0; k < 200; k++) {
		wr = sc6_raw(7 /* SYS_wait4 */, pid, (long)&status, 0, 0, 0, 0, &err);
		if (wr > 0 || (wr < 0 && err != 4)) break;
	}
	(void)sys_unlink(tmp);
	if (wr != pid) return -6;
	int exit_rc = (status >> 8) & 0xff;
	if ((status & 0x7f) != 0 || exit_rc != 0x69) return -7;

	con_puts("IOS18_CS64_TAMPER_REJECT_OK!");
	return 0;
}

static int phase3_dsc_zlib(void) {
	void *zh = dlopen("/usr/lib/libz.1.dylib", 1);
	if (!zh) return -1;
	const char *(*fn_ver)(void) = (const char *(*)(void))dlsym(zh, "zlibVersion");
	unsigned long (*fn_crc)(unsigned long, const uint8_t *, unsigned int) =
		(unsigned long (*)(unsigned long, const uint8_t *, unsigned int))dlsym(zh, "crc32");
	int (*fn_comp)(uint8_t *, unsigned long *, const uint8_t *, unsigned long, int) =
		(int (*)(uint8_t *, unsigned long *, const uint8_t *, unsigned long, int))dlsym(zh, "compress2");
	int (*fn_uncomp)(uint8_t *, unsigned long *, const uint8_t *, unsigned long) =
		(int (*)(uint8_t *, unsigned long *, const uint8_t *, unsigned long))dlsym(zh, "uncompress");
	if (!fn_ver || !fn_crc || !fn_comp || !fn_uncomp) return -2;
	if (strcmp(fn_ver(), "1.2.12") != 0) return -3;

	/* Verify libz.1.dylib actually resides inside dyld_shared_cache_arm64e VA window */
	int in_dsc = 0;
	uint32_t cnt = _dyld_image_count();
	const uint64_t reg_sz = *(const uint64_t *)((unsigned long)0x1800001c8ull);
	for (uint32_t i = 0; i < cnt; i++) {
		const char *nm = _dyld_get_image_name(i);
		if (nm && strcmp(nm, "/extra/libz.1.dylib") == 0) {
			uint64_t base = (uint64_t)(unsigned long)_dyld_get_image_header(i);
			if (base >= 0x180000000ull && base < 0x180000000ull + reg_sz) in_dsc = 1;
		}
	}
	if (!in_dsc) return -4;

	static const char msg[] =
		"MSM8909_IOS18_DYLD_SHARED_CACHE_ZLIB_1_2_12_ROUNDTRIP!"
		"MSM8909_IOS18_DYLD_SHARED_CACHE_ZLIB_1_2_12_ROUNDTRIP!"
		"MSM8909_IOS18_DYLD_SHARED_CACHE_ZLIB_1_2_12_ROUNDTRIP!";
	uint8_t cbuf[256], dbuf[256];
	unsigned long clen = sizeof(cbuf), dlen = sizeof(dbuf);
	if (fn_comp(cbuf, &clen, (const uint8_t *)msg, sizeof(msg) - 1, 6) != 0 || clen >= sizeof(msg) - 1) return -5;
	if (fn_uncomp(dbuf, &dlen, cbuf, clen) != 0 || dlen != sizeof(msg) - 1) return -6;
	if (memcmp(dbuf, msg, dlen) != 0) return -7;
	if (fn_crc(0ul, (const uint8_t *)msg, (unsigned int)(sizeof(msg) - 1)) != fn_crc(0ul, dbuf, (unsigned int)dlen)) return -8;

	/* 1-bit corruption must fail with Z_DATA_ERROR (-3) */
	cbuf[clen - 1] ^= 0x01u;
	dlen = sizeof(dbuf);
	if (fn_uncomp(dbuf, &dlen, cbuf, clen) != -3) return -9;

	(void)dlclose(zh);
	con_puts("IOS18_CS64_DSCZLIB_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_csops()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x40 - r; }
	if ((r = phase2_tamper_reject()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x50 - r; }
	if ((r = phase3_dsc_zlib()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x60 - r; }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
