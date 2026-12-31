#ifndef MSH_ABI_H
#define MSH_ABI_H

/*
 * Shared freestanding ARMv7k Darwin syscall, string, formatting, and verified
 * MSM8909 kernel ABI definitions for /extra interactive userspace (Phase 3B).
 *
 * Verified against kernel/xnu-10063-port/xnu-10063:
 *   - osfmk/arm/msm8909_drivers.h (MSM_IOC_FB0_USER_ROW, MSM_IOC_FB0_DRAW_TEXT)
 *   - osfmk/arm/msm8909_gic.c (msm8909_input_sample "KINP" 16-byte packet)
 *   - bsd/sys/kern_memorystatus.h (MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2 = 35, 128 B)
 *   - bsd/kern/kern_mib.c (hw.msm8909.* read-only sysctls)
 */

typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned int size_t;

#define MSH_SOCK_DEFAULT   "/tmp/msh.sock"
#define MSH_TCP6_PORT_DEF  12388u

#define O_RDONLY 0x0000u
#define O_RDWR   0x0002u
#define O_CREAT  0x0200u
#define O_TRUNC  0x0400u

#define AF_UNIX      1
#define AF_INET6     30
#define SOCK_STREAM  1
#define SOCK_DGRAM   2
#define SOL_SOCKET   0xffffu
#define SO_REUSEADDR 0x0004u

#define SIOCPROTOATTACH_IN6_32 0xc078696eul

#define SYS_memorystatus_control              440
#define MEMORYSTATUS_CMD_GET_JETSAM_ZPRINT_NAMES   32u
#define MEMORYSTATUS_CMD_GET_JETSAM_ZPRINT_INFO    33u
#define MEMORYSTATUS_CMD_GET_JETSAM_ZPRINT_MEMINFO 34u
#define MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2      35u
#define MEMORYSTATUS_CMD_GET_KILL_COUNTS           37u
#define MEMORYSTATUS_GET_KILL_COUNTS_CLEAR         0x1u
#define JETSAM_REASON_MEMORYSTATUS_MAX             17u

struct jetsam_zprint_meminfo {
	uint64_t flags;
	uint64_t site;
	uint64_t size;
	uint64_t free;
	uint64_t largest;
	uint64_t collectable_bytes;
	uint64_t mapped;
	uint64_t peak;
	uint16_t tag;
	uint16_t zone;
	uint16_t _resvA[2];
	uint64_t _resv[3];
	char     name[80];
};

#define MSM_INPUT_LIVE_MAGIC   0x4c504e49u /* "INPL" */
#define MSM_IOC_INPUT_LIVE     0x40304d72ul

#define MSM_FB0_ROW_MAGIC      0x57524246u /* "FBRW" */
#define MSM_FB0_TEXT_MAGIC     0x58544246u /* "FBTX" */
#define MSM_IOC_FB0_USER_ROW   0xc2004d75ul
#define MSM_IOC_FB0_DRAW_TEXT  0xc0404d7bul
#define MSM_FB0_SHADOW_Y0      240u
#define MSM_FB0_SHADOW_ROWS    16u

#define MSM_INPUT_MAGIC        0x504e494bu /* "KINP" */

struct msm_fb0_user_row {
	uint32_t magic;
	uint32_t op;            /* 0=INFO, 1=BLIT_ROW, 2=READ_SHADOW */
	uint32_t y;             /* 0..319 for BLIT, 240..255 for READ_SHADOW */
	uint32_t geom_wh;       /* (240 << 16) | 320 */
	uint32_t nonzero_pixels;
	uint32_t row_fnv1a;
	uint32_t fb0_writes_after;
	uint32_t shadow_fnv1a;
	uint8_t  be_rgb565[480];
};

struct msm_fb0_draw_text {
	uint32_t magic;
	uint32_t y0;
	uint32_t fg_bg_rgb565;  /* (fg << 16) | bg */
	uint32_t fg_pixels;
	uint32_t bg_pixels;
	uint32_t text_fnv1a;
	uint32_t fb0_writes_after;
	uint32_t shadow_fnv1a;
	char     text[32];
};

struct memstat_prio_v2 {
	int32_t  pid;
	int32_t  priority;
	uint64_t user_data;
	int32_t  limit;
	uint32_t state;
	uint64_t priority_start_mtime;
	uint8_t  reserved[96];
};

struct sockaddr_un32 {
	uint8_t sun_len;
	uint8_t sun_family;
	char    sun_path[104];
};

struct msm_input_live_sample {
	uint32_t magic;
	uint32_t gpio_keys_bitmap;
	uint32_t pon_rt_sts;
	uint32_t pon_reason1;
	uint32_t pmic_rtc_sec;
	uint32_t cntpct_lo;
	uint32_t cntpct_hi;
	uint32_t cntfrq_hz;
	uint32_t sample_seq;
	uint32_t evring_seq;
	uint32_t keypad_dtb_nodes;
	uint32_t mpm_32k_ticks;
};

struct sockaddr_in6_32 {
	uint8_t  sin6_len;
	uint8_t  sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t  sin6_addr[16];
	uint32_t sin6_scope_id;
};

_Static_assert(sizeof(struct msm_fb0_user_row) == 512, "msm_fb0_user_row layout");
_Static_assert(sizeof(struct msm_fb0_draw_text) == 64, "msm_fb0_draw_text layout");
_Static_assert(sizeof(struct memstat_prio_v2) == 128, "memstat_prio_v2 layout");
_Static_assert(sizeof(struct msm_input_live_sample) == 48, "msm_input_live_sample layout");
_Static_assert(sizeof(struct sockaddr_in6_32) == 28, "sockaddr_in6_32 layout");
_Static_assert(sizeof(struct jetsam_zprint_meminfo) == 176, "jetsam_zprint_meminfo layout");

static inline int32_t sys0(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return r0;
}
static inline int32_t sys0_pair_cf(int32_t num, int32_t *out_r1, int *out_err) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %2, #0\n\t"
		"movcs %2, #1\n\t"
		: "+r"(r0), "+r"(r1), "=r"(cf)
		: "r"(r12)
		: "memory", "cc");
	if (out_r1) *out_r1 = (int32_t)r1;
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
static inline int32_t sys1(int32_t num, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(r12) : "r1", "memory", "cc");
	return (int32_t)r0;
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
static inline int32_t sys2_cf(int32_t num, uint32_t a0, uint32_t a1, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r12)
		: "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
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
static inline int32_t sys4(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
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
static inline int32_t sys5_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r2), "r"(r3), "r"(r4), "r"(r12)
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
static inline int32_t sys8_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register uint32_t r8 __asm__("r8") = a7;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r8), "r"(r12)
		: "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
/* 9-word Darwin BSD syscall (0-blx): r0..r6 hold words 0..6, [sp+28..32] hold words 7..8 per systemcalls.c:449 */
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
static inline int32_t sys7_cf(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, int *out_err) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	uint32_t cf = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %1, #0\n\t"
		"movcs %1, #1\n\t"
		: "+r"(r0), "=r"(cf), "+r"(r1)
		: "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r12)
		: "memory", "cc");
	if (out_err) *out_err = cf ? (int)r0 : 0;
	return cf ? -1 : (int32_t)r0;
}
static inline int32_t sys_fork_pair(int32_t *is_child) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 2;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
	*is_child = (int32_t)r1;
	return (int32_t)r0;
}

static inline size_t m_strlen(const char *s) { size_t n = 0u; while (s[n]) n++; return n; }
static inline int m_streq(const char *a, const char *b) {
	while (*a && *a == *b) { a++; b++; }
	return (*a == '\0' && *b == '\0');
}
static inline int m_contains(const char *hay, uint32_t hlen, const char *needle) {
	uint32_t nlen = (uint32_t)m_strlen(needle);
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
static inline void m_zero(void *p, size_t n) {
	uint8_t *b = (uint8_t *)p;
	for (size_t i = 0u; i < n; i++) b[i] = 0u;
}
static inline void m_copy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0u; i < n; i++) d[i] = s[i];
}
static inline char *m_put_str(char *p, char *end, const char *s) {
	while (*s && p < end) *p++ = *s++;
	return p;
}
static inline char *m_put_u32(char *p, char *end, uint32_t v) {
	char tmp[12];
	int n = 0;
	if (v == 0u) {
		if (p < end) *p++ = '0';
		return p;
	}
	while (v != 0u && n < 12) {
		tmp[n++] = (char)('0' + (v % 10u));
		v /= 10u;
	}
	while (n > 0 && p < end) *p++ = tmp[--n];
	return p;
}
static inline char *m_put_i32(char *p, char *end, int32_t v) {
	if (v < 0) {
		if (p < end) *p++ = '-';
		return m_put_u32(p, end, (uint32_t)(0u - (uint32_t)v));
	}
	return m_put_u32(p, end, (uint32_t)v);
}
static inline char *m_put_hex32(char *p, char *end, uint32_t v) {
	static const char hx[] = "0123456789ABCDEF";
	for (int sh = 28; sh >= 0 && p < end; sh -= 4) {
		*p++ = hx[(v >> sh) & 0xfu];
	}
	return p;
}
static inline char *m_put_hex_tail(char *p, char *end, uint32_t v, int nibs) {
	static const char hx[] = "0123456789ABCDEF";
	for (int sh = (nibs - 1) * 4; sh >= 0 && p < end; sh -= 4) {
		*p++ = hx[(v >> sh) & 0xfu];
	}
	return p;
}
static inline uint32_t m_parse_u32(const char *s, uint32_t fallback) {
	if (!s || *s < '0' || *s > '9') return fallback;
	uint32_t v = 0u;
	while (*s >= '0' && *s <= '9') {
		v = v * 10u + (uint32_t)(*s - '0');
		s++;
	}
	return v;
}
static inline uint32_t m_fnv1a(const uint8_t *buf, uint32_t len) {
	uint32_t h = 2166136261u;
	for (uint32_t i = 0u; i < len; i++) {
		h ^= (uint32_t)buf[i];
		h *= 16777619u;
	}
	return h ? h : 1u;
}
static inline void m_write_all(int fd, const char *s, size_t n) {
	size_t off = 0u;
	while (off < n) {
		int err = 0;
		int w = sys3_cf(4, (uint32_t)fd, (uint32_t)(s + off), (uint32_t)(n - off), &err);
		if (w <= 0 || err != 0) break;
		off += (size_t)w;
	}
}
static inline int m_sysctl_str(const char *name, char *out, uint32_t cap, uint32_t *out_len) {
	int name_mib[2] = { 0, 3 };
	int mib[8];
	uint32_t mlen = sizeof(mib);
	uint32_t blen = (cap > 0u) ? (cap - 1u) : 0u;
	int err = 0;
	if (sys6_cf(202, (uint32_t)name_mib, 2u, (uint32_t)mib, (uint32_t)&mlen, (uint32_t)name, (uint32_t)m_strlen(name), &err) != 0 || err != 0) {
		return -1;
	}
	if (mlen < 8u || mlen > sizeof(mib)) return -1;
	if (sys6_cf(202, (uint32_t)mib, mlen / 4u, (uint32_t)out, (uint32_t)&blen, 0u, 0u, &err) != 0 || err != 0) {
		return -1;
	}
	if (blen >= cap) blen = cap - 1u;
	out[blen] = '\0';
	if (out_len) *out_len = blen;
	return 0;
}
static inline int m_sysctl_u32(const char *name, uint32_t *out) {
	int name_mib[2] = { 0, 3 };
	int mib[8];
	uint32_t mlen = sizeof(mib);
	uint32_t val = 0u;
	uint32_t vlen = sizeof(val);
	int err = 0;
	if (sys6_cf(202, (uint32_t)name_mib, 2u, (uint32_t)mib, (uint32_t)&mlen, (uint32_t)name, (uint32_t)m_strlen(name), &err) != 0 || err != 0) {
		return -1;
	}
	if (mlen < 8u || mlen > sizeof(mib)) return -1;
	if (sys6_cf(202, (uint32_t)mib, mlen / 4u, (uint32_t)&val, (uint32_t)&vlen, 0u, 0u, &err) != 0 || err != 0) {
		return -1;
	}
	if (vlen < 4u) return -1;
	*out = val;
	return 0;
}
static inline int m_memstat_list_v2(struct memstat_prio_v2 *out, uint32_t max_entries) {
	int err = 0;
	int need = sys5_cf(SYS_memorystatus_control, MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2, 0u, 0u, 0u, 0u, &err);
	if (err != 0 || need < (int)sizeof(struct memstat_prio_v2)) return -1;
	uint32_t cap_bytes = max_entries * (uint32_t)sizeof(struct memstat_prio_v2);
	uint32_t req_bytes = ((uint32_t)need <= cap_bytes) ? (uint32_t)need : cap_bytes;
	int got = sys5_cf(SYS_memorystatus_control, MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2, 0u, 0u, (uint32_t)out, req_bytes, &err);
	if (err != 0 || got < (int)sizeof(struct memstat_prio_v2) || (got % (int)sizeof(struct memstat_prio_v2)) != 0) {
		return -1;
	}
	return got / (int)sizeof(struct memstat_prio_v2);
}
static inline int m_memstat_kill_counts(int32_t priority, uint32_t out18[18], uint32_t flags) {
	int err = 0;
	int rc = sys5_cf(SYS_memorystatus_control, MEMORYSTATUS_CMD_GET_KILL_COUNTS,
	    (uint32_t)priority, flags, (uint32_t)out18, 18u * 4u, &err);
	return (rc == 0 && err == 0) ? 0 : -1;
}
static inline int m_memstat_zprint_meminfo(struct jetsam_zprint_meminfo *out) {
	int err = 0;
	m_zero(out, sizeof(*out));
	int rc = sys5_cf(SYS_memorystatus_control, MEMORYSTATUS_CMD_GET_JETSAM_ZPRINT_MEMINFO,
	    0u, 0u, (uint32_t)out, (uint32_t)sizeof(*out), &err);
	return (rc == (int)sizeof(*out) && err == 0) ? 0 : -1;
}
static inline int m_input_live_sample(int ifd, struct msm_input_live_sample *out) {
	int err = 0;
	m_zero(out, sizeof(*out));
	int rc = sys3_cf(54, (uint32_t)ifd, (uint32_t)MSM_IOC_INPUT_LIVE, (uint32_t)out, &err);
	return (rc == 0 && err == 0 && out->magic == MSM_INPUT_LIVE_MAGIC) ? 0 : -1;
}
/* Decode active-low DTB-verified MSM8909 buttons into compact label string */
static inline char *m_fmt_active_keys(char *p, char *end, uint32_t gpio_bmp, uint32_t pon_rt) {
	int any = 0;
	if (pon_rt & 0x1u) { p = m_put_str(p, end, "PWR "); any = 1; }
	if (pon_rt & 0x2u) { p = m_put_str(p, end, "RES "); any = 1; }
	if ((gpio_bmp & (1u << 0)) == 0u)  { p = m_put_str(p, end, "VU ");  any = 1; }
	if ((gpio_bmp & (1u << 6)) == 0u)  { p = m_put_str(p, end, "VD ");  any = 1; }
	if ((gpio_bmp & (1u << 7)) == 0u)  { p = m_put_str(p, end, "CM ");  any = 1; }
	if ((gpio_bmp & (1u << 8)) == 0u)  { p = m_put_str(p, end, "HS ");  any = 1; }
	if ((gpio_bmp & (1u << 29)) == 0u) { p = m_put_str(p, end, "TCH");  any = 1; }
	if (!any) p = m_put_str(p, end, "IDLE");
	return p;
}
static inline int m_attach_in6_lo0(void) {
	int err = 0;
	int fd = sys3_cf(97, AF_INET6, SOCK_DGRAM, 0u, &err);
	if (fd < 0 || err != 0) return -1;
	uint8_t ifra6[120];
	m_zero(ifra6, sizeof(ifra6));
	ifra6[0] = 'l'; ifra6[1] = 'o'; ifra6[2] = '0';
	(void)sys3_cf(54, (uint32_t)fd, (uint32_t)SIOCPROTOATTACH_IN6_32, (uint32_t)ifra6, &err);
	sys1(6, (uint32_t)fd);
	return (err == 0 || err == 17 /* EEXIST */) ? 0 : -1;
}
static inline void m_fill_sun(struct sockaddr_un32 *sa, const char *path) {
	m_zero(sa, sizeof(*sa));
	size_t n = m_strlen(path);
	if (n >= sizeof(sa->sun_path)) n = sizeof(sa->sun_path) - 1u;
	sa->sun_family = AF_UNIX;
	m_copy(sa->sun_path, path, n);
	sa->sun_path[n] = '\0';
	sa->sun_len = (uint8_t)(2u + n + 1u);
}
static inline void m_fill_sin6_loopback(struct sockaddr_in6_32 *sa, uint16_t port) {
	m_zero(sa, sizeof(*sa));
	sa->sin6_len = (uint8_t)sizeof(*sa);
	sa->sin6_family = AF_INET6;
	sa->sin6_port = (uint16_t)(((port & 0xffu) << 8) | ((port >> 8) & 0xffu));
	sa->sin6_addr[15] = 1u; /* ::1 */
}
static inline int m_extract_kv_token(const char *hay, const char *key, char *out, uint32_t cap) {
	uint32_t hlen = (uint32_t)m_strlen(hay);
	uint32_t klen = (uint32_t)m_strlen(key);
	if (klen == 0u || klen >= hlen || cap < 2u) return -1;
	for (uint32_t i = 0u; i + klen < hlen; i++) {
		int match = 1;
		for (uint32_t j = 0u; j < klen; j++) {
			if (hay[i + j] != key[j]) { match = 0; break; }
		}
		if (match) {
			uint32_t pos = i + klen;
			uint32_t w = 0u;
			while (pos < hlen && hay[pos] != ' ' && hay[pos] != '\n' && hay[pos] != '\r' && w + 1u < cap) {
				out[w++] = hay[pos++];
			}
			out[w] = '\0';
			return (w > 0u) ? 0 : -1;
		}
	}
	return -1;
}

#endif /* MSH_ABI_H */
