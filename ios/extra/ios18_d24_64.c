/*
 * #551: 33rd signed ARM64 iOS 18.0 guest (/extra/ios18_d24_64).
 * Verifies:
 *   1. Real Darwin 24 syscalls 67/68/535 + sysctl readbacks + dyld4/os_log exports
 *   2. Unmodified upstream libev 4.33 EVBACKEND_KQUEUE (pipe ev_io + ev_timer)
 *   3. Unmodified upstream libmd 1.1.0, jansson 2.13.1, and libubox (linking libjson-c)
 *   4. Live MSHookFunction interception & restoration on DSC jansson_version_str()
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sha2.h>
#include <rmd160.h>
#include <jansson.h>
#include <ev.h>
#include <libubox/avl.h>
#include <libubox/avl-cmp.h>
#include <libubox/blobmsg.h>
#include <libubox/blobmsg_json.h>

extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_read(int fd, void *buf, size_t n);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   sys_pipe(int fds[2]);
extern int   sysctlbyname(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen);
extern int   sys_oslog_coproc_reg(const uint8_t uuid[16], const char *file_path, size_t file_path_len);
extern int   sys_oslog_coproc(const void *buff, uint64_t buff_len, uint32_t type, const uint8_t uuid[16], uint64_t timestamp, uint32_t offset, uint32_t stream_log);
extern int   sys_objc_bp_assist_cfg_np(uint64_t adr, uint64_t ctl);
extern uint32_t dyld_get_active_platform(void);
extern int   _dyld_shared_cache_contains_path(const char *path);
extern void *os_log_create(const char *subsystem, const char *category);
extern int   os_log_type_enabled(void *log, uint8_t type);
extern void  _os_log_impl(void *dso, void *log, uint8_t type, const char *format, const uint8_t *buf, uint32_t size);
extern int   MSHookFunction(void *target, void *replacement, void **orig);
extern int   ios18_unhook_function(void *target);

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

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }
static void con_fail(const char *tag, int rc) {
	static const char hx[] = "0123456789abcdef";
	char buf[32];
	size_t l = strlen(tag);
	if (l > 16u) l = 16u;
	memcpy(buf, tag, l);
	unsigned v = (unsigned)(-rc);
	buf[l++] = '_';
	buf[l++] = hx[(v >> 4) & 0xfu];
	buf[l++] = hx[v & 0xfu];
	buf[l++] = '!';
	buf[l] = '\0';
	con_puts(buf);
}

static int phase1_syscalls_and_dyld4(void) {
	if (dyld_get_active_platform() != 2u) return -1;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libmd.0.dylib")) return -2;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libjansson.4.dylib")) return -3;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libev.4.dylib")) return -4;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libubox.dylib")) return -5;
	if (_dyld_shared_cache_contains_path("/extra/ios18_plug64.dylib")) return -6;
	if (_dyld_shared_cache_contains_path("/usr/lib/nonexistent.dylib")) return -7;

	static const uint8_t uuid[16] = { 0x64,0x18,0x00,0x51,0x61,0x72,0x6d,0x36,0x34,0x2d,0x64,0x32,0x34,0x6c,0x6f,0x67 };
	static const char path[] = "/extra/ios18_d24_64";
	static const char msg[] = "IOS18_D24_LOG";
	if (sys_oslog_coproc_reg(uuid, path, 0u) != -22) return -8;
	if (sys_oslog_coproc_reg(uuid, path, sizeof(path) - 1u) != 0) return -9;
	if (sys_oslog_coproc(msg, 256ull, 1u, uuid, 0x2233445566ull, 4u, 2u) != -34) return -10;
	if (sys_oslog_coproc(msg, sizeof(msg) - 1ull, 1u, uuid, 0x2233445566ull, 4u, 2u) != 0) return -11;

	void *lg = os_log_create("com.msm8909.ios18", "d24");
	if (!lg || !os_log_type_enabled(lg, 0u)) return -12;
	_os_log_impl((void *)0, lg, 0u, "D24_OSLOG_API", (const uint8_t *)0, 0u);

	struct msm_oslog_coproc_stats os;
	size_t ol = sizeof(os);
	if (sysctlbyname("kern.oslog_coproc_stats", &os, &ol, (void *)0, 0u) != 0 || ol != 104u) return -13;
	if (os.total_msgs < 2u || os.dropped_msgs < 1u || os.reg_count < 1u) return -14;
	if (memcmp(os.last_msg, "D24_OSLOG_API", 13u) != 0) return -15;

	if (sys_objc_bp_assist_cfg_np(0x180012340ull, 2ull) != -22) return -16;
	if (sys_objc_bp_assist_cfg_np(0x1001ull, 1ull) != -22) return -17;
	if (sys_objc_bp_assist_cfg_np(0x180012340ull, 1ull) != 0) return -18;
	struct msm_objc_bp_assist_stat bs;
	size_t bl = sizeof(bs);
	if (sysctlbyname("kern.objc_bp_assist_stat", &bs, &bl, (void *)0, 0u) != 0 || bl != 24u) return -19;
	if (bs.last_adr != 0x180012340ull || bs.last_ctl != 1ull) return -20;
	if (sys_objc_bp_assist_cfg_np(0ull, 0ull) != 0) return -21;

	con_puts("IOS18_D24_SYSCALLS_OK!");
	return 0;
}

struct ev_test_st {
	ev_io io;
	ev_timer tm;
	ev_timer wd;
	int rfd;
	int io_hits;
	int tm_hits;
	int timed_out;
	char got[4];
};
static struct ev_test_st g_ev_st;

static void on_pipe_io(struct ev_loop *loop, ev_io *w, int revents) {
	(void)revents;
	struct ev_test_st *st = (struct ev_test_st *)w;
	long n = sys_read(st->rfd, st->got, 2u);
	if (n == 2) st->io_hits++;
	ev_io_stop(loop, w);
	if (st->io_hits && st->tm_hits) ev_break(loop, EVBREAK_ALL);
}
static void on_tm(struct ev_loop *loop, ev_timer *w, int revents) {
	(void)revents;
	g_ev_st.tm_hits++;
	ev_timer_stop(loop, w);
	if (g_ev_st.io_hits && g_ev_st.tm_hits) ev_break(loop, EVBREAK_ALL);
}
static void on_wd(struct ev_loop *loop, ev_timer *w, int revents) {
	(void)w; (void)revents;
	g_ev_st.timed_out = 1;
	ev_break(loop, EVBREAK_ALL);
}

static int phase2_libev_kqueue(void) {
	if (ev_version_major() != 4 || ev_version_minor() != 33) return -1;
	struct ev_loop *loop = ev_loop_new(EVBACKEND_KQUEUE);
	if (!loop) return -2;
	if (ev_backend(loop) != EVBACKEND_KQUEUE) { ev_loop_destroy(loop); return -3; }
	int pfds[2] = { -1, -1 };
	if (sys_pipe(pfds) != 0) { ev_loop_destroy(loop); return -4; }
	if (sys_write(pfds[1], "EV", 2u) != 2) { sys_close(pfds[0]); sys_close(pfds[1]); ev_loop_destroy(loop); return -5; }

	memset(&g_ev_st, 0, sizeof(g_ev_st));
	g_ev_st.rfd = pfds[0];
	ev_io_init(&g_ev_st.io, on_pipe_io, pfds[0], EV_READ);
	ev_timer_init(&g_ev_st.tm, on_tm, 0.02, 0.0);
	ev_timer_init(&g_ev_st.wd, on_wd, 2.0, 0.0);
	ev_io_start(loop, &g_ev_st.io);
	ev_timer_start(loop, &g_ev_st.tm);
	ev_timer_start(loop, &g_ev_st.wd);
	ev_run(loop, 0);
	ev_timer_stop(loop, &g_ev_st.wd);
	sys_close(pfds[0]);
	sys_close(pfds[1]);
	ev_loop_destroy(loop);
	if (g_ev_st.timed_out || g_ev_st.io_hits != 1 || g_ev_st.tm_hits != 1) return -6;
	if (g_ev_st.got[0] != 'E' || g_ev_st.got[1] != 'V') return -7;
	con_puts("IOS18_D24_LIBEV_OK!");
	return 0;
}

struct kv_node { struct avl_node avl; int val; };

static int phase3_libs(void) {
	/* 1. Unmodified upstream libmd 1.1.0: SHA-256, SHA-512, RIPEMD-160 on "abc" */
	static const uint8_t abc[3] = { 'a', 'b', 'c' };
	static const uint8_t exp256[32] = {
		0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
		0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
	};
	static const uint8_t exp512[64] = {
		0xdd,0xaf,0x35,0xa1,0x93,0x61,0x7a,0xba,0xcc,0x41,0x73,0x49,0xae,0x20,0x41,0x31,
		0x12,0xe6,0xfa,0x4e,0x89,0xa9,0x7e,0xa2,0x0a,0x9e,0xee,0xe6,0x4b,0x55,0xd3,0x9a,
		0x21,0x92,0x99,0x2a,0x27,0x4f,0xc1,0xa8,0x36,0xba,0x3c,0x23,0xa3,0xfe,0xeb,0xbd,
		0x45,0x4d,0x44,0x23,0x64,0x3c,0xe8,0x0e,0x2a,0x9a,0xc9,0x4f,0xa5,0x4c,0xa4,0x9f
	};
	static const uint8_t exp160[20] = {
		0x8e,0xb2,0x08,0xf7,0xe0,0x5d,0x98,0x7a,0x9b,0x04,0x4a,0x8e,0x98,0xc6,0xb0,0x87,0xf1,0x5a,0x0b,0xfc
	};
	SHA2_CTX c256, c512;
	RMD160_CTX c160;
	uint8_t d256[32], d512[64], d160[20];
	SHA256Init(&c256); SHA256Update(&c256, abc, 3u); SHA256Final(d256, &c256);
	if (memcmp(d256, exp256, 32u) != 0) return -1;
	SHA512Init(&c512); SHA512Update(&c512, abc, 3u); SHA512Final(d512, &c512);
	if (memcmp(d512, exp512, 64u) != 0) return -2;
	RMD160Init(&c160); RMD160Update(&c160, abc, 3u); RMD160Final(d160, &c160);
	if (memcmp(d160, exp160, 20u) != 0) return -3;

	/* 2. Unmodified upstream jansson 2.13.1: pack -> dumps -> loads -> unpack */
	if (strcmp(jansson_version_str(), "2.13.1") != 0) return -4;
	json_t *obj = json_pack("{s:s,s:i,s:[i,i]}", "os", "iOS18", "dsc", 20, "nums", 67, 535);
	if (!obj) return -5;
	char *jd = json_dumps(obj, JSON_COMPACT);
	json_decref(obj);
	if (!jd) return -6;
	json_error_t jerr;
	json_t *parsed = json_loads(jd, 0, &jerr);
	free(jd);
	if (!parsed) return -7;
	const char *os_s = (const char *)0;
	int dsc_n = 0, a = 0, b = 0;
	int urc = json_unpack(parsed, "{s:s,s:i,s:[i,i]}", "os", &os_s, "dsc", &dsc_n, "nums", &a, &b);
	int ok_j = (urc == 0 && os_s && strcmp(os_s, "iOS18") == 0 && dsc_n == 20 && a == 67 && b == 535);
	json_decref(parsed);
	if (!ok_j) return -8;

	/* 3. Unmodified upstream libubox (blobmsg_json linking DSC libjson-c + avl) */
	struct blob_buf bb;
	memset(&bb, 0, sizeof(bb));
	blob_buf_init(&bb, 0);
	if (!blobmsg_add_json_from_string(&bb, "{\"os\":\"ios18\",\"dsc\":20}")) { blob_buf_free(&bb); return -9; }
	char *bj = blobmsg_format_json(bb.head, true);
	blob_buf_free(&bb);
	if (!bj) return -10;
	int ok_u = (strstr(bj, "\"ios18\"") != (char *)0 && strstr(bj, "20") != (char *)0);
	free(bj);
	if (!ok_u) return -11;

	struct avl_tree tree;
	avl_init(&tree, avl_strcmp, false, (void *)0);
	struct kv_node n1 = { .avl = { .key = "gamma" }, .val = 3 };
	struct kv_node n2 = { .avl = { .key = "alpha" }, .val = 1 };
	struct kv_node n3 = { .avl = { .key = "beta" }, .val = 2 };
	if (avl_insert(&tree, &n1.avl) != 0 || avl_insert(&tree, &n2.avl) != 0 || avl_insert(&tree, &n3.avl) != 0)
		return -12;
	struct avl_node *found = avl_find(&tree, "beta");
	if (!found || ((struct kv_node *)found)->val != 2) return -13;

	con_puts("IOS18_D24_LIBS_OK!");
	return 0;
}

static const char *(*g_orig_jansson_ver)(void) = (const char *(*)(void))0;
static const char *hooked_jansson_ver(void) {
	return (g_orig_jansson_ver && strcmp(g_orig_jansson_ver(), "2.13.1") == 0) ? "HOOKED_2.13.1" : "BAD";
}

static int phase4_mshook(void) {
	if (MSHookFunction((void *)&jansson_version_str, (void *)&hooked_jansson_ver, (void **)&g_orig_jansson_ver) != 0)
		return -1;
	int ok1 = (strcmp(jansson_version_str(), "HOOKED_2.13.1") == 0);
	int rc_u = ios18_unhook_function((void *)&jansson_version_str);
	int ok2 = (rc_u == 0 && strcmp(jansson_version_str(), "2.13.1") == 0);
	if (!ok1 || !ok2) return -2;
	con_puts("IOS18_D24_MSHOOK_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_syscalls_and_dyld4()) != 0) { con_fail("D24_P1", r); goto fail; }
	if ((r = phase2_libev_kqueue()) != 0) { con_fail("D24_P2", r); goto fail; }
	if ((r = phase3_libs()) != 0) { con_fail("D24_P3", r); goto fail; }
	if ((r = phase4_mshook()) != 0) { con_fail("D24_P4", r); goto fail; }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
fail:
	if (g_con >= 0) sys_close(g_con);
	return 0x51;
}
