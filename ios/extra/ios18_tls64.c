/*
 * Milestone #546/#547: Unmodified upstream mbedTLS 2.28.0 loaded dynamically
 * from /usr/lib/libmbedtls.dylib inside /extra/dyld_shared_cache_arm64e:
 *   1. Real X.509v3 Root CA -> Leaf ECDSA P-256 chain verify + 1-bit tamper reject
 *   2. Real TLS 1.2 ECDHE-ECDSA-WITH-AES-128-GCM-SHA256 over XNU AF_INET loopback TCP
 *   3. Encrypted HTTPS/1.1 GET /ios18 -> 200 OK + zero wire-plaintext leak proof
 *   4. Live MSHookFunction interception of unmodified upstream mbedtls_ssl_read
 */
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/pk.h"
#include "mbedtls/x509_crt.h"
#include "mbedtls/ssl.h"
#include "certs_546.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern int  sys_open(const char *path, int flags, int mode);
extern long sys_write(int fd, const void *buf, size_t n);
extern int  sys_close(int fd);
extern int  MSHookFunction(void *target, void *replacement, void **orig);
extern int  ios18_unhook_function(void *target);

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
static inline void yld(void) {
	register long r0 __asm__("x0") = 0;
	register long x16 __asm__("x16") = -59;
	__asm__ volatile("svc #0x80" : "+r"(r0) : "r"(x16) : "memory", "cc");
}
static inline uint64_t rd_cntvct(void) { uint64_t v; __asm__ volatile("mrs %0, cntvct_el0" : "=r"(v)); return v; }
static inline uint64_t rd_cntfrq(void) { uint64_t v; __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(v)); return v; }
static void con_put_ms(const char *pfx, uint64_t ms) {
	char b[48]; size_t n = strlen(pfx); memcpy(b, pfx, n);
	char dig[24]; int d = 0;
	if (ms == 0) dig[d++] = '0';
	while (ms > 0 && d < 20) { dig[d++] = (char)('0' + (ms % 10ull)); ms /= 10ull; }
	while (d > 0) b[n++] = dig[--d];
	b[n++] = '!'; b[n] = '\0'; con_puts(b);
}

struct bio_ctx { int fd; int saw_plain_leak; };
static const char *k_secret_resp = "HTTP/1.1 200 OK\r\nContent-Length: 22\r\n\r\nMSM8909_IOS18_TLS12_OK";
static const char *k_hook_resp   = "HOOK_SECRET_546_VERIF!";

static int bio_send(void *ctx, const unsigned char *buf, size_t len) {
	struct bio_ctx *bc = (struct bio_ctx *)ctx;
	for (size_t i = 0; i + 22 <= len; i++) {
		if (memcmp(buf + i, "MSM8909_IOS18_TLS12_OK", 22) == 0 ||
		    memcmp(buf + i, "HOOK_SECRET_546_VERIF!", 22) == 0) bc->saw_plain_leak = 1;
	}
	int err = 0;
	long r = sc6_raw(133, bc->fd, (long)buf, (long)len, 0, 0, 0, &err);
	if (r < 0) return (err == 35) ? MBEDTLS_ERR_SSL_WANT_WRITE : -1;
	return (int)r;
}
static int bio_recv(void *ctx, unsigned char *buf, size_t len) {
	struct bio_ctx *bc = (struct bio_ctx *)ctx;
	int err = 0;
	long r = sc6_raw(29, bc->fd, (long)buf, (long)len, 0, 0, 0, &err);
	if (r < 0) return (err == 35) ? MBEDTLS_ERR_SSL_WANT_READ : -1;
	if (r == 0) return MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY;
	return (int)r;
}

static int (*g_orig_ssl_read)(mbedtls_ssl_context *, unsigned char *, size_t) = 0;
static volatile int g_hook_hits = 0;
static char g_hook_cap[64];
__attribute__((noinline))
static int hooked_ssl_read(mbedtls_ssl_context *ssl, unsigned char *buf, size_t len) {
	int r = g_orig_ssl_read(ssl, buf, len);
	if (r > 0) {
		g_hook_hits++;
		size_t c = ((size_t)r < sizeof(g_hook_cap) - 1) ? (size_t)r : (sizeof(g_hook_cap) - 1);
		memcpy(g_hook_cap, buf, c); g_hook_cap[c] = '\0';
	}
	return r;
}

static void set_nb_nodelay(int fd) {
	int err = 0, one = 1;
	long fl = sc6_raw(92, fd, 3, 0, 0, 0, 0, &err);
	if (fl >= 0) (void)sc6_raw(92, fd, 4, fl | 0x0004, 0, 0, 0, &err);
	(void)sc6_raw(105, fd, 6, 1, (long)&one, 4, 0, &err);
}

static unsigned char g_tamper[sizeof(k_srv_der)];

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	uint64_t t0 = rd_cntvct();
	int ret = 0x40;
	mbedtls_entropy_context ent;
	mbedtls_ctr_drbg_context drbg;
	mbedtls_pk_context srv_key;
	mbedtls_x509_crt ca_crt, srv_crt, bad_crt;
	mbedtls_ssl_context srv, cli;
	mbedtls_ssl_config srv_cfg, cli_cfg;
	int lfd = -1, cfd = -1, afd = -1;
	struct bio_ctx sbio = { -1, 0 }, cbio = { -1, 0 };

	mbedtls_entropy_init(&ent); mbedtls_ctr_drbg_init(&drbg);
	mbedtls_pk_init(&srv_key);
	mbedtls_x509_crt_init(&ca_crt); mbedtls_x509_crt_init(&srv_crt); mbedtls_x509_crt_init(&bad_crt);
	mbedtls_ssl_init(&srv); mbedtls_ssl_init(&cli);
	mbedtls_ssl_config_init(&srv_cfg); mbedtls_ssl_config_init(&cli_cfg);

	const char *pers = "msm8909_ios18_tls547";
	if (mbedtls_ctr_drbg_seed(&drbg, mbedtls_entropy_func, &ent, (const unsigned char *)pers, strlen(pers)) != 0) { ret = 0x42; goto done; }

	/* 1. X.509v3 Root CA -> Leaf chain verification + 1-bit tamper rejection */
	if (mbedtls_x509_crt_parse_der(&ca_crt, k_ca_der, sizeof(k_ca_der)) != 0) { ret = 0x43; goto done; }
	if (mbedtls_x509_crt_parse_der(&srv_crt, k_srv_der, sizeof(k_srv_der)) != 0) { ret = 0x44; goto done; }
	if (mbedtls_pk_parse_key(&srv_key, k_srv_key_der, sizeof(k_srv_key_der), NULL, 0) != 0) { ret = 0x45; goto done; }
	uint32_t vflags = 0;
	if (mbedtls_x509_crt_verify(&srv_crt, &ca_crt, NULL, "msm8909.local", &vflags, NULL, NULL) != 0 || vflags != 0) { ret = 0x46; goto done; }
	memcpy(g_tamper, k_srv_der, sizeof(k_srv_der));
	g_tamper[sizeof(k_srv_der) - 2] ^= 0x01u;
	if (mbedtls_x509_crt_parse_der(&bad_crt, g_tamper, sizeof(k_srv_der)) == 0) {
		uint32_t bflags = 0;
		if (mbedtls_x509_crt_verify(&bad_crt, &ca_crt, NULL, "msm8909.local", &bflags, NULL, NULL) == 0 && bflags == 0) { ret = 0x47; goto done; }
	}
	con_puts("IOS18_TLS_X509_OK!");

	/* 2. Real XNU AF_INET loopback TCP sockets */
	int err = 0;
	lfd = (int)sc6_raw(97, 2, 1, 0, 0, 0, 0, &err);
	if (lfd < 0) { ret = 0x50; goto done; }
	uint8_t sa[16]; memset(sa, 0, sizeof(sa));
	sa[0] = 16; sa[1] = 2; sa[4] = 127; sa[7] = 1;
	if (sc6_raw(104, lfd, (long)sa, 16, 0, 0, 0, &err) != 0) { ret = 0x51; goto done; }
	uint32_t sal = 16;
	if (sc6_raw(32, lfd, (long)sa, (long)&sal, 0, 0, 0, &err) != 0) { ret = 0x52; goto done; }
	if (sc6_raw(106, lfd, 2, 0, 0, 0, 0, &err) != 0) { ret = 0x53; goto done; }
	set_nb_nodelay(lfd);
	cfd = (int)sc6_raw(97, 2, 1, 0, 0, 0, 0, &err);
	if (cfd < 0) { ret = 0x54; goto done; }
	set_nb_nodelay(cfd);
	long crc = sc6_raw(98, cfd, (long)sa, 16, 0, 0, 0, &err);
	if (crc != 0 && err != 36) { ret = 0x55; goto done; }
	for (int k = 0; k < 2000 && afd < 0; k++) {
		uint8_t peer[16]; uint32_t pl = 16;
		afd = (int)sc6_raw(30, lfd, (long)peer, (long)&pl, 0, 0, 0, &err);
		if (afd < 0) yld();
	}
	if (afd < 0) { ret = 0x56; goto done; }
	set_nb_nodelay(afd);

	/* 3. Real TLS 1.2 ECDHE-ECDSA-WITH-AES-128-GCM-SHA256 handshake */
	if (mbedtls_ssl_config_defaults(&srv_cfg, MBEDTLS_SSL_IS_SERVER, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT) != 0) { ret = 0x57; goto done; }
	if (mbedtls_ssl_config_defaults(&cli_cfg, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT) != 0) { ret = 0x58; goto done; }
	mbedtls_ssl_conf_rng(&srv_cfg, mbedtls_ctr_drbg_random, &drbg);
	mbedtls_ssl_conf_rng(&cli_cfg, mbedtls_ctr_drbg_random, &drbg);
	if (mbedtls_ssl_conf_own_cert(&srv_cfg, &srv_crt, &srv_key) != 0) { ret = 0x59; goto done; }
	mbedtls_ssl_conf_ca_chain(&cli_cfg, &ca_crt, NULL);
	mbedtls_ssl_conf_authmode(&cli_cfg, MBEDTLS_SSL_VERIFY_REQUIRED);
	if (mbedtls_ssl_setup(&srv, &srv_cfg) != 0 || mbedtls_ssl_setup(&cli, &cli_cfg) != 0) { ret = 0x5a; goto done; }
	if (mbedtls_ssl_set_hostname(&cli, "msm8909.local") != 0) { ret = 0x5b; goto done; }
	sbio.fd = afd; cbio.fd = cfd;
	mbedtls_ssl_set_bio(&srv, &sbio, bio_send, bio_recv, NULL);
	mbedtls_ssl_set_bio(&cli, &cbio, bio_send, bio_recv, NULL);

	int sret = MBEDTLS_ERR_SSL_WANT_READ, cret = MBEDTLS_ERR_SSL_WANT_READ, iters = 0;
	while ((sret != 0 || cret != 0) && iters++ < 4000) {
		if (cret != 0) cret = mbedtls_ssl_handshake(&cli);
		if (sret != 0) sret = mbedtls_ssl_handshake(&srv);
		if (cret != 0 && cret != MBEDTLS_ERR_SSL_WANT_READ && cret != MBEDTLS_ERR_SSL_WANT_WRITE) { ret = 0x5c; goto done; }
		if (sret != 0 && sret != MBEDTLS_ERR_SSL_WANT_READ && sret != MBEDTLS_ERR_SSL_WANT_WRITE) { ret = 0x5d; goto done; }
		if (cret == MBEDTLS_ERR_SSL_WANT_READ && sret == MBEDTLS_ERR_SSL_WANT_READ) yld();
	}
	if (sret != 0 || cret != 0) { ret = 0x5e; goto done; }
	if (mbedtls_ssl_get_verify_result(&cli) != 0) { ret = 0x5f; goto done; }
	if (strcmp(mbedtls_ssl_get_version(&cli), "TLSv1.2") != 0) { ret = 0x60; goto done; }
	if (strcmp(mbedtls_ssl_get_ciphersuite(&cli), "TLS-ECDHE-ECDSA-WITH-AES-128-GCM-SHA256") != 0) { ret = 0x61; goto done; }

	/* 4. Encrypted HTTPS/1.1 GET -> 200 OK over loopback TCP + wire non-plaintext proof */
	const char *req = "GET /ios18 HTTP/1.1\r\nHost: msm8909.local\r\n\r\n";
	unsigned char rb[128];
	int wn = 0, rn = 0;
	while ((wn = mbedtls_ssl_write(&cli, (const unsigned char *)req, strlen(req))) == MBEDTLS_ERR_SSL_WANT_WRITE) yld();
	if (wn != (int)strlen(req)) { ret = 0x62; goto done; }
	for (int k = 0; k < 2000; k++) { rn = mbedtls_ssl_read(&srv, rb, sizeof(rb) - 1); if (rn != MBEDTLS_ERR_SSL_WANT_READ) break; yld(); }
	if (rn <= 0) { ret = 0x63; goto done; }
	rb[rn] = '\0';
	if (strncmp((const char *)rb, "GET /ios18 ", 11) != 0) { ret = 0x64; goto done; }
	while ((wn = mbedtls_ssl_write(&srv, (const unsigned char *)k_secret_resp, strlen(k_secret_resp))) == MBEDTLS_ERR_SSL_WANT_WRITE) yld();
	if (wn != (int)strlen(k_secret_resp)) { ret = 0x65; goto done; }
	for (int k = 0; k < 2000; k++) { rn = mbedtls_ssl_read(&cli, rb, sizeof(rb) - 1); if (rn != MBEDTLS_ERR_SSL_WANT_READ) break; yld(); }
	if (rn <= 0) { ret = 0x66; goto done; }
	rb[rn] = '\0';
	if (sbio.saw_plain_leak || cbio.saw_plain_leak || !strstr((const char *)rb, "MSM8909_IOS18_TLS12_OK")) { ret = 0x67; goto done; }
	con_puts("IOS18_TLS12_HTTPS_OK!");

	/* 5. Live MSHookFunction interception of shared-cache mbedtls_ssl_read */
	if (MSHookFunction((void *)mbedtls_ssl_read, (void *)hooked_ssl_read, (void **)&g_orig_ssl_read) != 0 || !g_orig_ssl_read) { ret = 0x68; goto done; }
	while ((wn = mbedtls_ssl_write(&srv, (const unsigned char *)k_hook_resp, strlen(k_hook_resp))) == MBEDTLS_ERR_SSL_WANT_WRITE) yld();
	if (wn != (int)strlen(k_hook_resp)) { ret = 0x69; goto done; }
	for (int k = 0; k < 2000; k++) { rn = mbedtls_ssl_read(&cli, rb, sizeof(rb) - 1); if (rn != MBEDTLS_ERR_SSL_WANT_READ) break; yld(); }
	(void)ios18_unhook_function((void *)mbedtls_ssl_read);
	if (rn <= 0 || g_hook_hits < 1 || strcmp(g_hook_cap, k_hook_resp) != 0 || sbio.saw_plain_leak) { ret = 0x6a; goto done; }
	con_puts("IOS18_TLS_MSHOOK_OK!");

	uint64_t frq = rd_cntfrq();
	con_put_ms("TLS_MS=", frq ? ((rd_cntvct() - t0) * 1000ull) / frq : 0ull);
	ret = 0x18;
done:
	if (afd >= 0) sys_close(afd);
	if (cfd >= 0) sys_close(cfd);
	if (lfd >= 0) sys_close(lfd);
	mbedtls_ssl_free(&srv); mbedtls_ssl_free(&cli);
	mbedtls_ssl_config_free(&srv_cfg); mbedtls_ssl_config_free(&cli_cfg);
	mbedtls_x509_crt_free(&ca_crt); mbedtls_x509_crt_free(&srv_crt); mbedtls_x509_crt_free(&bad_crt);
	mbedtls_pk_free(&srv_key);
	mbedtls_ctr_drbg_free(&drbg); mbedtls_entropy_free(&ent);
	if (g_con >= 0) sys_close(g_con);
	return ret;
}
