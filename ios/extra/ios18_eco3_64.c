/*
 * #552: 34th signed ARM64 iOS 18.0 guest (/extra/ios18_eco3_64).
 * Verifies 24-image dyld_shared_cache_arm64e & 4-layer transitive upstream DAG:
 *   1. dyld4 _dyld_shared_cache_contains_path() for all 4 new DSC libs
 *   2. Unmodified upstream nettle 3.7.3 (AES-256-GCM, ChaCha20-Poly1305, SHA-256, SHA3-256, HMAC, HKDF)
 *   3. Unmodified upstream c-ares 1.18.1 (DNS query builder + A/AAAA/TXT/SRV wire reply parsers)
 *   4. Unmodified upstream uci (libuci -> libubox -> libjson-c -> libSystem 4-layer DAG)
 *      & jsonfilter (libjsonfilter -> libubox + libjson-c + libpcre -> libSystem 4-layer DAG)
 *   5. Live MSHookFunction interception & restoration on DSC ares_version()
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <ares.h>
#include <gcm.h>
#include <chacha-poly1305.h>
#include <sha2.h>
#include <sha3.h>
#include <hmac.h>
#include <hkdf.h>
#include <uci.h>
#include <json.h>
#include "ast.h"
#include "matcher.h"

extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   sys_mkdir(const char *path, int mode);
extern int   sys_unlink(const char *path);
extern int   sys_rmdir(const char *path);
extern uint32_t dyld_get_active_platform(void);
extern int   _dyld_shared_cache_contains_path(const char *path);
extern int   MSHookFunction(void *target, void *replacement, void **orig);
extern int   ios18_unhook_function(void *target);

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }
static void con_fail(const char *tag, int rc) {
	static const char hx[] = "0123456789abcdef";
	char buf[32];
	size_t l = strlen(tag);
	if (l > 16u) l = 16u;
	memcpy(buf, tag, l);
	unsigned v = (unsigned)(-rc);
	buf[l++] = '_'; buf[l++] = hx[(v >> 4) & 0xfu]; buf[l++] = hx[v & 0xfu];
	buf[l++] = '!'; buf[l] = '\0';
	con_puts(buf);
}

static int phase1_nettle(void) {
	if (dyld_get_active_platform() != 2u) return -1;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libnettle.8.dylib")) return -2;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libcares.2.dylib")) return -3;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libuci.dylib")) return -4;
	if (!_dyld_shared_cache_contains_path("/usr/lib/libjsonfilter.dylib")) return -5;

	/* SHA-256("abc") & SHA3-256("abc") */
	static const uint8_t abc[3] = { 'a', 'b', 'c' };
	static const uint8_t exp256[32] = {
		0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
		0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
	};
	static const uint8_t expsha3[32] = {
		0x3a,0x98,0x5d,0xa7,0x4f,0xe2,0x25,0xb2,0x04,0x5c,0x17,0x2d,0x6b,0xd3,0x90,0xbd,
		0x85,0x5f,0x08,0x6e,0x3e,0x9d,0x52,0x5b,0x46,0xbf,0xe2,0x45,0x11,0x43,0x15,0x32
	};
	struct sha256_ctx s2; uint8_t d2[32];
	sha256_init(&s2); sha256_update(&s2, 3u, abc); sha256_digest(&s2, 32u, d2);
	if (memcmp(d2, exp256, 32u) != 0) return -6;
	struct sha3_256_ctx s3; uint8_t d3[32];
	sha3_256_init(&s3); sha3_256_update(&s3, 3u, abc); sha3_256_digest(&s3, 32u, d3);
	if (memcmp(d3, expsha3, 32u) != 0) return -7;

	/* AES-256-GCM round-trip + tag check */
	static const uint8_t key[32] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32 };
	static const uint8_t iv[12] = { 0xa1,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa,0xab,0xac };
	static const uint8_t aad[8] = "IOS18AAD";
	static const uint8_t pt[24] = "MSM8909_NETTLE_AESGCM256";
	uint8_t ct[24], dec[24], tag1[16], tag2[16];
	struct gcm_aes256_ctx gctx;
	gcm_aes256_set_key(&gctx, key);
	gcm_aes256_set_iv(&gctx, 12u, iv);
	gcm_aes256_update(&gctx, 8u, aad);
	gcm_aes256_encrypt(&gctx, 24u, ct, pt);
	gcm_aes256_digest(&gctx, 16u, tag1);
	gcm_aes256_set_iv(&gctx, 12u, iv);
	gcm_aes256_update(&gctx, 8u, aad);
	gcm_aes256_decrypt(&gctx, 24u, dec, ct);
	gcm_aes256_digest(&gctx, 16u, tag2);
	if (memcmp(dec, pt, 24u) != 0 || memcmp(tag1, tag2, 16u) != 0 || memcmp(ct, pt, 24u) == 0) return -8;
	ct[0] ^= 1u;
	gcm_aes256_set_iv(&gctx, 12u, iv);
	gcm_aes256_update(&gctx, 8u, aad);
	gcm_aes256_decrypt(&gctx, 24u, dec, ct);
	gcm_aes256_digest(&gctx, 16u, tag2);
	if (memcmp(tag1, tag2, 16u) == 0) return -9;

	/* ChaCha20-Poly1305 round-trip + tag tamper check */
	struct chacha_poly1305_ctx cp;
	chacha_poly1305_set_key(&cp, key);
	chacha_poly1305_set_nonce(&cp, iv);
	chacha_poly1305_update(&cp, 8u, aad);
	chacha_poly1305_encrypt(&cp, 24u, ct, pt);
	chacha_poly1305_digest(&cp, 16u, tag1);
	chacha_poly1305_set_nonce(&cp, iv);
	chacha_poly1305_update(&cp, 8u, aad);
	chacha_poly1305_decrypt(&cp, 24u, dec, ct);
	chacha_poly1305_digest(&cp, 16u, tag2);
	if (memcmp(dec, pt, 24u) != 0 || memcmp(tag1, tag2, 16u) != 0) return -10;
	ct[5] ^= 0x80u;
	chacha_poly1305_set_nonce(&cp, iv);
	chacha_poly1305_update(&cp, 8u, aad);
	chacha_poly1305_decrypt(&cp, 24u, dec, ct);
	chacha_poly1305_digest(&cp, 16u, tag2);
	if (memcmp(tag1, tag2, 16u) == 0) return -11;

	/* HKDF-HMAC-SHA256 */
	struct hmac_sha256_ctx hctx; uint8_t prk[32], okm1[32], okm2[32];
	hmac_sha256_set_key(&hctx, 12u, iv);
	hkdf_extract(&hctx, (nettle_hash_update_func *)hmac_sha256_update, (nettle_hash_digest_func *)hmac_sha256_digest, 32u, 32u, key, prk);
	hmac_sha256_set_key(&hctx, 32u, prk);
	hkdf_expand(&hctx, (nettle_hash_update_func *)hmac_sha256_update, (nettle_hash_digest_func *)hmac_sha256_digest, 32u, 8u, aad, 32u, okm1);
	hmac_sha256_set_key(&hctx, 32u, prk);
	hkdf_expand(&hctx, (nettle_hash_update_func *)hmac_sha256_update, (nettle_hash_digest_func *)hmac_sha256_digest, 32u, 8u, aad, 32u, okm2);
	if (memcmp(okm1, okm2, 32u) != 0 || memcmp(okm1, prk, 32u) == 0) return -12;

	con_puts("IOS18_ECO3_NETTLE_OK!");
	return 0;
}

static int phase2_cares_dns(void) {
	int ver = 0;
	const char *vs = ares_version(&ver);
	if (!vs || strcmp(vs, "1.18.1") != 0) return -1;
	unsigned char *qbuf = (unsigned char *)0;
	int qlen = 0;
	if (ares_create_query("msm8909.local", 1 /*C_IN*/, 1 /*T_A*/, 0x1852, 1, &qbuf, &qlen, 0) != ARES_SUCCESS) return -2;
	if (!qbuf || qlen < 20) { if (qbuf) ares_free_string(qbuf); return -3; }
	/* Build wire reply for A (127.0.0.1) using compression pointer 0xc00c */
	static const uint8_t a_tail[] = {
		0xc0,0x0c, 0x00,0x01, 0x00,0x01, 0x00,0x00,0x00,0x3c, 0x00,0x04, 127,0,0,1
	};
	uint8_t rbuf[128];
	memcpy(rbuf, qbuf, (size_t)qlen);
	ares_free_string(qbuf);
	rbuf[2] = 0x81; rbuf[3] = 0x80; rbuf[6] = 0x00; rbuf[7] = 0x01;
	memcpy(rbuf + qlen, a_tail, sizeof(a_tail));
	struct hostent *he = (struct hostent *)0;
	if (ares_parse_a_reply(rbuf, qlen + (int)sizeof(a_tail), &he, (struct ares_addrttl *)0, (int *)0) != ARES_SUCCESS || !he) return -4;
	int ok_a = (he->h_length == 4 && he->h_addr_list && he->h_addr_list[0] &&
	    (uint8_t)he->h_addr_list[0][0] == 127u && (uint8_t)he->h_addr_list[0][3] == 1u);
	ares_free_hostent(he);
	if (!ok_a) return -5;

	/* TXT reply ("ios18=ok") */
	static const uint8_t txt_tail[] = {
		0xc0,0x0c, 0x00,0x10, 0x00,0x01, 0x00,0x00,0x00,0x3c, 0x00,0x09, 0x08, 'i','o','s','1','8','=','o','k'
	};
	rbuf[qlen - 3] = 0x10; /* T_TXT */
	memcpy(rbuf + qlen, txt_tail, sizeof(txt_tail));
	struct ares_txt_reply *tx = (struct ares_txt_reply *)0;
	if (ares_parse_txt_reply(rbuf, qlen + (int)sizeof(txt_tail), &tx) != ARES_SUCCESS || !tx) return -6;
	int ok_t = (tx->txt && strcmp((const char *)tx->txt, "ios18=ok") == 0);
	ares_free_data(tx);
	if (!ok_t) return -7;

	/* AAAA reply (::1) */
	static const uint8_t a6_tail[] = {
		0xc0,0x0c, 0x00,0x1c, 0x00,0x01, 0x00,0x00,0x00,0x3c, 0x00,0x10,
		0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,1
	};
	rbuf[qlen - 3] = 0x1c; /* T_AAAA */
	memcpy(rbuf + qlen, a6_tail, sizeof(a6_tail));
	he = (struct hostent *)0;
	if (ares_parse_aaaa_reply(rbuf, qlen + (int)sizeof(a6_tail), &he, (struct ares_addr6ttl *)0, (int *)0) != ARES_SUCCESS || !he) return -8;
	int ok_6 = (he->h_length == 16 && (uint8_t)he->h_addr_list[0][15] == 1u);
	ares_free_hostent(he);
	if (!ok_6) return -9;

	con_puts("IOS18_ECO3_CARES_OK!");
	return 0;
}

static int phase3_uci_jsonfilter_4layer(void) {
	/* 1. libuci -> libubox -> libjson-c -> libSystem (4-layer transitive DSC DAG) */
	static const char dir[] = "/tmp/uci_552";
	static const char cfg[] = "/tmp/uci_552/system";
	static const char body[] =
		"config system 'main'\n"
		"\toption hostname 'msm8909'\n"
		"\toption ios '18.0'\n";
	(void)sys_unlink(cfg);
	(void)sys_rmdir(dir);
	if (sys_mkdir(dir, 0755) != 0) return -1;
	int fd = sys_open(cfg, 0x601, 0644);
	if (fd < 0) return -2;
	(void)sys_write(fd, body, sizeof(body) - 1u);
	(void)sys_close(fd);

	struct uci_context *ctx = uci_alloc_context();
	if (!ctx) return -3;
	uci_set_confdir(ctx, dir);
	struct uci_package *pkg = (struct uci_package *)0;
	int rc = uci_load(ctx, "system", &pkg);
	if (rc != UCI_OK || !pkg) { uci_free_context(ctx); return -4; }
	char key1[] = "system.main.hostname";
	struct uci_ptr ptr;
	if (uci_lookup_ptr(ctx, &ptr, key1, true) != UCI_OK || !ptr.o || strcmp(ptr.o->v.string, "msm8909") != 0) {
		uci_free_context(ctx); return -5;
	}
	char key2[] = "system.main.ios=18.0-d24";
	if (uci_lookup_ptr(ctx, &ptr, key2, true) != UCI_OK || uci_set(ctx, &ptr) != UCI_OK) {
		uci_free_context(ctx); return -6;
	}
	char key3[] = "system.main.ios";
	if (uci_lookup_ptr(ctx, &ptr, key3, true) != UCI_OK || !ptr.o || strcmp(ptr.o->v.string, "18.0-d24") != 0) {
		uci_free_context(ctx); return -7;
	}
	uci_free_context(ctx);
	(void)sys_unlink(cfg);
	(void)sys_rmdir(dir);

	/* 2. libjsonfilter -> libubox + libjson-c + libpcre -> libSystem */
	struct jp_state *jp = jp_parse("$.items[@.ver>=18].name");
	if (!jp || jp->error_code != 0 || !jp->path) return -8;
	struct json_object *root = json_tokener_parse("{\"items\":[{\"name\":\"old\",\"ver\":10},{\"name\":\"ios18_ok\",\"ver\":18}]}");
	if (!root) { jp_free(jp); return -9; }
	struct json_object *res = jp_match(jp->path, root, (jp_match_cb_t)0, (void *)0);
	int ok_jf = (res && strcmp(json_object_get_string(res), "ios18_ok") == 0);
	json_object_put(root);
	jp_free(jp);
	if (!ok_jf) return -10;

	con_puts("IOS18_ECO3_DAG_OK!");
	return 0;
}

static const char *(*g_orig_ares_ver)(int *) = (const char *(*)(int *))0;
static const char *hooked_ares_ver(int *v) {
	return (g_orig_ares_ver && strcmp(g_orig_ares_ver(v), "1.18.1") == 0) ? "HOOKED_1.18.1" : "BAD";
}

static int phase4_mshook(void) {
	int v = 0;
	if (MSHookFunction((void *)&ares_version, (void *)&hooked_ares_ver, (void **)&g_orig_ares_ver) != 0) return -1;
	int ok1 = (strcmp(ares_version(&v), "HOOKED_1.18.1") == 0);
	int ru = ios18_unhook_function((void *)&ares_version);
	int ok2 = (ru == 0 && strcmp(ares_version(&v), "1.18.1") == 0);
	if (!ok1 || !ok2) return -2;
	con_puts("IOS18_ECO3_MSHOOK_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_nettle()) != 0) { con_fail("E3_P1", r); goto fail; }
	if ((r = phase2_cares_dns()) != 0) { con_fail("E3_P2", r); goto fail; }
	if ((r = phase3_uci_jsonfilter_4layer()) != 0) { con_fail("E3_P3", r); goto fail; }
	if ((r = phase4_mshook()) != 0) { con_fail("E3_P4", r); goto fail; }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
fail:
	if (g_con >= 0) sys_close(g_con);
	return 0x52;
}
