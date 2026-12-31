/*
 * Milestone #549:
 *   12-image dyld_shared_cache_arm64e serving 3 more unmodified upstream C libs:
 *     - /usr/lib/libnghttp2.14.dylib  (nghttp2 1.44.0 — HTTP/2 RFC 7540 + HPACK RFC 7541)
 *     - /usr/lib/libzstd.1.dylib      (zstd 1.5.2 — Zstandard frame compression)
 *     - /usr/lib/libpcre.1.dylib      (pcre 8.45 — Perl-compatible regex engine)
 *   Verifies real multiplexed client<->server HTTP/2 streams (SETTINGS/HEADERS/DATA/HPACK),
 *   ZSTD roundtrip + 1-bit tamper rejection, PCRE capture groups + non-match, and live
 *   MSHookFunction(nghttp2_version) inside shared cache.
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <nghttp2/nghttp2.h>
#include <zstd.h>
#include <pcre.h>

extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   MSHookFunction(void *target, void *replacement, void **orig);
extern int   ios18_unhook_function(void *target);
extern uint32_t _dyld_image_count(void);
extern const char *_dyld_get_image_name(uint32_t idx);
extern const void *_dyld_get_image_header(uint32_t idx);

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }

static int check_in_dsc(const char *canon_name) {
	uint32_t cnt = _dyld_image_count();
	uint64_t reg_sz = *(const uint64_t *)((unsigned long)0x1800001c8ull);
	for (uint32_t i = 0u; i < cnt; i++) {
		const char *nm = _dyld_get_image_name(i);
		if (nm && strcmp(nm, canon_name) == 0) {
			uint64_t base = (uint64_t)(unsigned long)_dyld_get_image_header(i);
			return (base >= 0x180000000ull && base < 0x180000000ull + reg_sz);
		}
	}
	return 0;
}

#define MAKE_NV(NAME, VALUE) \
	{ (uint8_t *)(NAME), (uint8_t *)(VALUE), sizeof(NAME) - 1u, sizeof(VALUE) - 1u, NGHTTP2_NV_FLAG_NONE }

struct h2_cli_st {
	int hdr_ok;
	int seen_status;
	int seen_soc;
	int seen_ios;
	char body[2][64];
	size_t blen[2];
	int done;
};

struct h2_srv_st {
	nghttp2_session *srv;
	int req_count;
	int sent_ok;
	const char *resp_payload[2];
	size_t resp_off[2];
};

static int stream_slot(int32_t sid) {
	if (sid == 1) return 0;
	if (sid == 3) return 1;
	return -1;
}

static ssize_t srv_read_cb(nghttp2_session *s, int32_t sid, uint8_t *buf, size_t len,
                           uint32_t *dflags, nghttp2_data_source *src, void *ud) {
	(void)s; (void)src;
	struct h2_srv_st *st = (struct h2_srv_st *)ud;
	int idx = stream_slot(sid);
	if (idx < 0) { *dflags |= NGHTTP2_DATA_FLAG_EOF; return 0; }
	const char *p = st->resp_payload[idx];
	size_t plen = strlen(p);
	size_t rem = plen - st->resp_off[idx];
	size_t n = (rem < len) ? rem : len;
	if (n > 0u) { memcpy(buf, p + st->resp_off[idx], n); st->resp_off[idx] += n; }
	if (st->resp_off[idx] >= plen) *dflags |= NGHTTP2_DATA_FLAG_EOF;
	return (ssize_t)n;
}

static int srv_on_frame_recv(nghttp2_session *s, const nghttp2_frame *fr, void *ud) {
	struct h2_srv_st *st = (struct h2_srv_st *)ud;
	if (fr->hd.type == NGHTTP2_HEADERS && fr->headers.cat == NGHTTP2_HCAT_REQUEST &&
	    (fr->hd.flags & NGHTTP2_FLAG_END_STREAM)) {
		int idx = stream_slot(fr->hd.stream_id);
		if (idx < 0) return 0;
		st->req_count++;
		static const nghttp2_nv resp_nva[] = {
			MAKE_NV(":status", "200"),
			MAKE_NV("x-soc", "msm8909"),
			MAKE_NV("x-ios", "18.0"),
		};
		nghttp2_data_provider dp;
		dp.source.ptr = NULL;
		dp.read_callback = srv_read_cb;
		if (nghttp2_submit_response(s, fr->hd.stream_id, resp_nva, 3u, &dp) == 0)
			st->sent_ok++;
	}
	return 0;
}

static int cli_on_header(nghttp2_session *s, const nghttp2_frame *fr,
                         const uint8_t *name, size_t nlen,
                         const uint8_t *val, size_t vlen, uint8_t flags, void *ud) {
	(void)s; (void)flags;
	struct h2_cli_st *st = (struct h2_cli_st *)ud;
	if (fr->hd.type != NGHTTP2_HEADERS || fr->headers.cat != NGHTTP2_HCAT_RESPONSE) return 0;
	if (nlen == 7u && memcmp(name, ":status", 7u) == 0 && vlen == 3u && memcmp(val, "200", 3u) == 0)
		st->seen_status++;
	else if (nlen == 5u && memcmp(name, "x-soc", 5u) == 0 && vlen == 7u && memcmp(val, "msm8909", 7u) == 0)
		st->seen_soc++;
	else if (nlen == 5u && memcmp(name, "x-ios", 5u) == 0 && vlen == 4u && memcmp(val, "18.0", 4u) == 0)
		st->seen_ios++;
	return 0;
}

static int cli_on_data(nghttp2_session *s, uint8_t flags, int32_t sid,
                       const uint8_t *data, size_t len, void *ud) {
	(void)s; (void)flags;
	struct h2_cli_st *st = (struct h2_cli_st *)ud;
	int idx = stream_slot(sid);
	if (idx >= 0 && st->blen[idx] + len < sizeof(st->body[idx])) {
		memcpy(st->body[idx] + st->blen[idx], data, len);
		st->blen[idx] += len;
		st->body[idx][st->blen[idx]] = '\0';
	}
	return 0;
}

static int cli_on_stream_close(nghttp2_session *s, int32_t sid, uint32_t err, void *ud) {
	(void)s; (void)sid;
	struct h2_cli_st *st = (struct h2_cli_st *)ud;
	if (err == 0u) st->done++;
	return 0;
}

static int phase1_nghttp2(void) {
	if (!check_in_dsc("/extra/libnghttp2.14.dylib")) return -1;
	if (!check_in_dsc("/extra/libzstd.1.dylib")) return -2;
	if (!check_in_dsc("/extra/libpcre.1.dylib")) return -3;

	const nghttp2_info *vi = nghttp2_version(0);
	if (!vi || !vi->version_str || strcmp(vi->version_str, "1.44.0") != 0) return -4;

	struct h2_cli_st cli_st; memset(&cli_st, 0, sizeof(cli_st));
	struct h2_srv_st srv_st; memset(&srv_st, 0, sizeof(srv_st));
	srv_st.resp_payload[0] = "H2_STREAM1_MSM8909_IOS18_OK";
	srv_st.resp_payload[1] = "H2_STREAM3_MULTIPLEX_HPACK_OK";

	nghttp2_session_callbacks *ccb = NULL, *scb = NULL;
	if (nghttp2_session_callbacks_new(&ccb) != 0 || nghttp2_session_callbacks_new(&scb) != 0) return -5;
	nghttp2_session_callbacks_set_on_header_callback(ccb, cli_on_header);
	nghttp2_session_callbacks_set_on_data_chunk_recv_callback(ccb, cli_on_data);
	nghttp2_session_callbacks_set_on_stream_close_callback(ccb, cli_on_stream_close);
	nghttp2_session_callbacks_set_on_frame_recv_callback(scb, srv_on_frame_recv);

	nghttp2_session *cli = NULL, *srv = NULL;
	if (nghttp2_session_client_new(&cli, ccb, &cli_st) != 0) return -6;
	if (nghttp2_session_server_new(&srv, scb, &srv_st) != 0) return -7;
	srv_st.srv = srv;

	nghttp2_settings_entry iv[1] = { { NGHTTP2_SETTINGS_MAX_CONCURRENT_STREAMS, 8u } };
	if (nghttp2_submit_settings(cli, NGHTTP2_FLAG_NONE, iv, 1u) != 0) return -8;
	if (nghttp2_submit_settings(srv, NGHTTP2_FLAG_NONE, iv, 1u) != 0) return -9;

	static const nghttp2_nv req1[] = {
		MAKE_NV(":method", "GET"),
		MAKE_NV(":path", "/ios18/a"),
		MAKE_NV(":scheme", "https"),
		MAKE_NV(":authority", "msm8909.local"),
	};
	static const nghttp2_nv req2[] = {
		MAKE_NV(":method", "GET"),
		MAKE_NV(":path", "/ios18/b"),
		MAKE_NV(":scheme", "https"),
		MAKE_NV(":authority", "msm8909.local"),
	};
	int32_t s1 = nghttp2_submit_request(cli, NULL, req1, 4u, NULL, NULL);
	int32_t s2 = nghttp2_submit_request(cli, NULL, req2, 4u, NULL, NULL);
	if (s1 != 1 || s2 != 3) return -10;

	/* Pump bidirectional HTTP/2 frames in memory until both multiplexed streams close */
	for (int round = 0; round < 32; round++) {
		const uint8_t *out = NULL;
		ssize_t n;
		int moved = 0;
		while ((n = nghttp2_session_mem_send(cli, &out)) > 0) {
			ssize_t r = nghttp2_session_mem_recv(srv, out, (size_t)n);
			if (r < 0) return -11;
			moved = 1;
		}
		while ((n = nghttp2_session_mem_send(srv, &out)) > 0) {
			ssize_t r = nghttp2_session_mem_recv(cli, out, (size_t)n);
			if (r < 0) return -12;
			moved = 1;
		}
		if (!moved) break;
	}

	nghttp2_session_del(cli);
	nghttp2_session_del(srv);
	nghttp2_session_callbacks_del(ccb);
	nghttp2_session_callbacks_del(scb);

	if (srv_st.req_count != 2 || srv_st.sent_ok != 2) return -13;
	if (cli_st.seen_status != 2 || cli_st.seen_soc != 2 || cli_st.seen_ios != 2 || cli_st.done != 2) return -14;
	if (strcmp(cli_st.body[0], "H2_STREAM1_MSM8909_IOS18_OK") != 0) return -15;
	if (strcmp(cli_st.body[1], "H2_STREAM3_MULTIPLEX_HPACK_OK") != 0) return -16;

	con_puts("IOS18_H2_NGHTTP2_OK!");
	return 0;
}

static int phase2_zstd_pcre(void) {
	/* 1. Unmodified upstream zstd 1.5.2 */
	const char *zv = ZSTD_versionString();
	if (!zv || strcmp(zv, "1.5.2") != 0) return -1;
	static const char msg[] =
		"MSM8909_IOS18_ZSTD_1_5_2_SHARED_CACHE_FRAME_ROUNDTRIP!"
		"MSM8909_IOS18_ZSTD_1_5_2_SHARED_CACHE_FRAME_ROUNDTRIP!"
		"MSM8909_IOS18_ZSTD_1_5_2_SHARED_CACHE_FRAME_ROUNDTRIP!";
	uint8_t cbuf[512], dbuf[512];
	size_t clen = ZSTD_compress(cbuf, sizeof(cbuf), msg, sizeof(msg) - 1u, 1);
	if (ZSTD_isError(clen) || clen < 12u || clen >= sizeof(msg) - 1u) return -2;
	/* Verify Zstandard magic 0xFD2FB528 little-endian */
	if (cbuf[0] != 0x28u || cbuf[1] != 0xb5u || cbuf[2] != 0x2fu || cbuf[3] != 0xfdu) return -3;
	size_t dlen = ZSTD_decompress(dbuf, sizeof(dbuf), cbuf, clen);
	if (ZSTD_isError(dlen) || dlen != sizeof(msg) - 1u || memcmp(dbuf, msg, dlen) != 0) return -4;
	/* 1-bit corruption must fail */
	cbuf[clen - 1u] ^= 0x01u;
	if (!ZSTD_isError(ZSTD_decompress(dbuf, sizeof(dbuf), cbuf, clen))) return -5;

	/* 2. Unmodified upstream pcre 8.45 */
	const char *pv = pcre_version();
	if (!pv || strncmp(pv, "8.45", 4u) != 0) return -6;
	const char *err = NULL; int eoff = 0;
	pcre *re = pcre_compile("^(iOS) ([0-9]+) ([a-z0-9]+)$", 0, &err, &eoff, NULL);
	if (!re) return -7;
	int ovec[18];
	static const char subj[] = "iOS 18 msm8909";
	int rc = pcre_exec(re, NULL, subj, (int)(sizeof(subj) - 1u), 0, 0, ovec, 18);
	int nomatch = pcre_exec(re, NULL, "Android 5", 9, 0, 0, ovec + 12, 6);
	pcre_free(re);
	if (rc != 4 || nomatch != PCRE_ERROR_NOMATCH) return -8;
	if (ovec[2] != 0 || ovec[3] != 3 || ovec[4] != 4 || ovec[5] != 6 || ovec[6] != 7 || ovec[7] != 14) return -9;

	con_puts("IOS18_H2_ZSTD_PCRE_OK!");
	return 0;
}

static nghttp2_info g_fake_info = { 1, 0x012c00, "HOOKED_NGHTTP2_549", NULL };
static nghttp2_info *(*g_orig_ng_ver)(int) = NULL;
__attribute__((noinline))
static nghttp2_info *hooked_ng_ver(int least) {
	(void)least;
	return &g_fake_info;
}

static int phase3_mshook(void) {
	if (MSHookFunction((void *)nghttp2_version, (void *)hooked_ng_ver, (void **)&g_orig_ng_ver) != 0 || !g_orig_ng_ver)
		return -1;
	const nghttp2_info *hv = nghttp2_version(0);
	const nghttp2_info *ov = g_orig_ng_ver(0);
	(void)ios18_unhook_function((void *)nghttp2_version);
	const nghttp2_info *rv = nghttp2_version(0);
	if (!hv || strcmp(hv->version_str, "HOOKED_NGHTTP2_549") != 0) return -2;
	if (!ov || strcmp(ov->version_str, "1.44.0") != 0) return -3;
	if (!rv || strcmp(rv->version_str, "1.44.0") != 0) return -4;
	con_puts("IOS18_H2_MSHOOK_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_nghttp2()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x40 - r; }
	if ((r = phase2_zstd_pcre()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x60 - r; }
	if ((r = phase3_mshook()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x70 - r; }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
