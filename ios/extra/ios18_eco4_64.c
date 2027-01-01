/*
 * #554: 37th signed ARM64 iOS 18.0 guest (/extra/ios18_eco4_64).
 * Verifies 32-image dyld_shared_cache_arm64e (4 new unmodified upstream libs):
 *   1. ucl 1.03 (libucl.dylib): NRV2B + NRV2E compress/decompress_safe round-trip,
 *      ucl_crc32 & 1-byte tamper reject
 *   2. lucihttp 2023.03.15 (liblucihttp.dylib): urlencode/urldecode, header attribute
 *      parsing & streaming urlencoded form parser
 *   3. e2fsprogs 1.46.4 libuuid (libuuid.1.dylib): RFC 4122 parse/unparse/copy/compare/
 *      clear/is_null + UUIDv1 type/variant/timestamp
 *   4. ustream-ssl 2022.01.16 (libustream-ssl.dylib -> libubox + libmbedtls -> libjson-c):
 *      live 4-layer dynamic TLS-stream DAG context/session init, peer_cn & teardown
 *   5. Live MSHookFunction interception & restoration on DSC ucl_crc32()
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ucl/ucl.h>
#include <lucihttp/utils.h>
#include <lucihttp/urlencoded-parser.h>
#include <uuid/uuid.h>
#include <libubox/ustream.h>
#include <libubox/ustream-ssl.h>

extern int  sys_open(const char *path, int flags, int mode);
extern long sys_write(int fd, const void *buf, size_t n);
extern int  sys_close(int fd);
extern uint32_t dyld_get_active_platform(void);
extern int  _dyld_shared_cache_contains_path(const char *path);
extern int  MSHookFunction(void *target, void *replacement, void **orig);
extern int  ios18_unhook_function(void *target);

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }
static void con_fail(const char *tag, int rc) {
	static const char hx[] = "0123456789abcdef";
	char buf[32];
	size_t l = strlen(tag);
	if (l > 16u) l = 16u;
	memcpy(buf, tag, l);
	unsigned v = (unsigned)(rc < 0 ? -rc : rc);
	buf[l++] = '_'; buf[l++] = hx[(v >> 4) & 0xfu]; buf[l++] = hx[v & 0xfu];
	buf[l++] = '!'; buf[l] = '\0';
	con_puts(buf);
}

static int phase1_ucl(void) {
	if (dyld_get_active_platform() != 2u) return -1;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libucl.dylib")) return -2;
	if (!_dyld_shared_cache_contains_path("/usr/lib/liblucihttp.dylib")) return -3;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libuuid.1.dylib")) return -4;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libustream-ssl.dylib")) return -5;

	static const unsigned char src[] =
		"MSM8909_IOS18_UCL_NRV_TEST_PATTERN_"
		"MSM8909_IOS18_UCL_NRV_TEST_PATTERN_"
		"MSM8909_IOS18_UCL_NRV_TEST_PATTERN_"
		"MSM8909_IOS18_UCL_NRV_TEST_PATTERN_END";
	ucl_uint slen = (ucl_uint)(sizeof(src) - 1u);
	unsigned char cbuf[256], dbuf[256];
	ucl_uint clen = 0u, dlen = (ucl_uint)sizeof(dbuf);

	if (ucl_init() != UCL_E_OK) return -6;
	if (ucl_nrv2b_99_compress(src, slen, cbuf, &clen, NULL, 5, NULL, NULL) != UCL_E_OK) return -7;
	if (clen == 0u || clen >= slen) return -8;
	if (ucl_nrv2b_decompress_safe_8(cbuf, clen, dbuf, &dlen, NULL) != UCL_E_OK) return -9;
	if (dlen != slen || memcmp(dbuf, src, slen) != 0) return -10;

	/* NRV2E round-trip + tamper reject */
	clen = 0u; dlen = (ucl_uint)sizeof(dbuf);
	if (ucl_nrv2e_99_compress(src, slen, cbuf, &clen, NULL, 5, NULL, NULL) != UCL_E_OK) return -11;
	if (ucl_nrv2e_decompress_safe_8(cbuf, clen, dbuf, &dlen, NULL) != UCL_E_OK) return -12;
	if (dlen != slen || memcmp(dbuf, src, slen) != 0) return -13;

	/* Flip compressed bit and verify either error or mismatch */
	cbuf[clen / 2u] ^= 0xffu;
	ucl_uint bad_len = (ucl_uint)sizeof(dbuf);
	int bad_rc = ucl_nrv2e_decompress_safe_8(cbuf, clen, dbuf, &bad_len, NULL);
	if (bad_rc == UCL_E_OK && bad_len == slen && memcmp(dbuf, src, slen) == 0) return -14;

	if (ucl_crc32(0u, (const ucl_bytep)"123456789", 9u) != 0xcbf43926u) return -15;
	con_puts("IOS18_ECO4_UCL_OK!");
	return 0;
}

struct ud_ctx { int pairs; int saw_dsc; int saw_ver; int eof; int err; };
static bool ud_cb(struct lh_urldec *p, enum lh_urldec_callback_type type,
                  const char *buf, size_t len, void *priv) {
	(void)p;
	struct ud_ctx *c = (struct ud_ctx *)priv;
	if (type == LH_UD_CB_ERROR) { c->err = 1; return false; }
	if (type == LH_UD_CB_EOF) { c->eof = 1; return true; }
	if (type == LH_UD_CB_TUPLE) {
		c->pairs++;
	} else if (type == LH_UD_CB_VALUE) {
		if (len == 2u && memcmp(buf, "32", 2u) == 0) c->saw_dsc = 1;
		if (len == 4u && memcmp(buf, "18.0", 4u) == 0) c->saw_ver = 1;
	}
	return true;
}

static int phase2_lucihttp(void) {
	static const char raw[] = "ios 18/arm64e?ok=1";
	size_t elen = 0u, dlen = 0u;
	char *enc = lh_urlencode(raw, sizeof(raw) - 1u, &elen, LH_URLENCODE_FULL);
	if (!enc || elen <= sizeof(raw) - 1u) { free(enc); return -1; }
	char *dec = lh_urldecode(enc, elen, &dlen, LH_URLDECODE_STRICT);
	int ok1 = (dec && dlen == sizeof(raw) - 1u && memcmp(dec, raw, dlen) == 0);
	free(enc); free(dec);
	if (!ok1) return -2;

	static const char hdr[] = "form-data; name=\"pkg\"; filename=\"ios18.bin\"";
	size_t alen = 0u;
	char *fn = lh_header_attribute(hdr, sizeof(hdr) - 1u, "filename", &alen);
	int ok2 = (fn && alen == 9u && memcmp(fn, "ios18.bin", 9u) == 0);
	free(fn);
	if (!ok2) return -3;

	struct lh_urldec *ud = lh_urldec_new(NULL);
	if (!ud) return -4;
	struct ud_ctx ctx;
	memset(&ctx, 0, sizeof(ctx));
	lh_urldec_set_callback(ud, ud_cb, &ctx);
	static const char form[] = "arch=arm64e&dsc=32&ver=18.0";
	/* Feed in two chunks to exercise streaming state machine */
	bool r1 = lh_urldec_parse(ud, form, 13u);
	bool r2 = lh_urldec_parse(ud, form + 13u, (sizeof(form) - 1u) - 13u);
	bool r3 = lh_urldec_parse(ud, NULL, 0u);
	lh_urldec_free(ud);
	if (!r1 || !r2 || !r3 || ctx.err || ctx.pairs != 3 || !ctx.saw_dsc || !ctx.saw_ver) return -5;

	con_puts("IOS18_ECO4_LUCIHTTP_OK!");
	return 0;
}

static int phase3_uuid(void) {
	static const char u4s[] = "550e8400-e29b-41d4-a716-446655440000";
	static const char u1s[] = "6ba7b810-9dad-11d1-80b4-00c04fd430c8";
	uuid_t u1, u2, u3;
	char out[40];
	if (uuid_parse(u4s, u1) != 0) return -1;
	uuid_unparse_lower(u1, out);
	if (strcmp(out, u4s) != 0) return -2;
	uuid_unparse_upper(u1, out);
	if (strncmp(out, "550E8400-E29B", 13u) != 0) return -3;
	uuid_copy(u2, u1);
	if (uuid_compare(u1, u2) != 0) return -4;
	uuid_clear(u3);
	if (!uuid_is_null(u3) || uuid_is_null(u1)) return -5;
	if (uuid_parse(u1s, u3) != 0) return -6;
	if (uuid_compare(u1, u3) == 0) return -7;
	if (uuid_type(u3) != 1 || uuid_variant(u3) != 1) return -8;
	struct timeval tv;
	memset(&tv, 0, sizeof(tv));
	if (uuid_time(u3, &tv) <= 0) return -9;

	con_puts("IOS18_ECO4_UUID_OK!");
	return 0;
}

static int dummy_write(struct ustream *s, const char *buf, int len, bool more) {
	(void)s; (void)buf; (void)more;
	return len;
}
static int phase4_ustream_ssl(void) {
	struct ustream_ssl_ctx *ctx = ustream_ssl_context_new(false);
	if (!ctx) return -1;
	if (ustream_ssl_context_set_require_validation(ctx, false) != 0) {
		ustream_ssl_context_free(ctx);
		return -2;
	}
	struct ustream conn;
	struct ustream_ssl us;
	memset(&conn, 0, sizeof(conn));
	memset(&us, 0, sizeof(us));
	ustream_init_defaults(&conn);
	conn.write = dummy_write;
	if (ustream_ssl_init(&us, &conn, ctx, false) != 0) {
		ustream_ssl_context_free(ctx);
		return -3;
	}
	int pcn = ustream_ssl_set_peer_cn(&us, "msm8909.local");
	ustream_free(&us.stream);
	ustream_ssl_context_free(ctx);
	if (pcn != 0) return -4;
	con_puts("IOS18_ECO4_USTREAM_OK!");
	return 0;
}

static ucl_uint32 (*g_orig_crc32)(ucl_uint32 c, const ucl_bytep buf, ucl_uint len) = NULL;
static ucl_uint32 hooked_crc32(ucl_uint32 c, const ucl_bytep buf, ucl_uint len) {
	return (g_orig_crc32 && g_orig_crc32(c, buf, len) == 0xcbf43926u) ? 0x18554554u : 0xbadu;
}
static int phase5_mshook(void) {
	if (MSHookFunction((void *)&ucl_crc32, (void *)&hooked_crc32, (void **)&g_orig_crc32) != 0) return -1;
	int ok1 = (ucl_crc32(0u, (const ucl_bytep)"123456789", 9u) == 0x18554554u);
	int ru = ios18_unhook_function((void *)&ucl_crc32);
	int ok2 = (ru == 0 && ucl_crc32(0u, (const ucl_bytep)"123456789", 9u) == 0xcbf43926u);
	if (!ok1 || !ok2) return -2;
	con_puts("IOS18_ECO4_MSHOOK_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_ucl()) != 0) { con_fail("E4_P1", r); goto fail; }
	if ((r = phase2_lucihttp()) != 0) { con_fail("E4_P2", r); goto fail; }
	if ((r = phase3_uuid()) != 0) { con_fail("E4_P3", r); goto fail; }
	if ((r = phase4_ustream_ssl()) != 0) { con_fail("E4_P4", r); goto fail; }
	if ((r = phase5_mshook()) != 0) { con_fail("E4_P5", r); goto fail; }
	if (g_con >= 0) (void)sys_close(g_con);
	return 0x18;
fail:
	if (g_con >= 0) (void)sys_close(g_con);
	return 0x54;
}
