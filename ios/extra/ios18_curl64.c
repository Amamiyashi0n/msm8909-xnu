/*
 * Milestone #547: Unmodified upstream libcurl 7.83.1 running as a signed
 * arm64-apple-ios18.0 Mach-O-64 PIE on Snapdragon 210 (MSM8909 / XNU-10063),
 * dynamically linking 3 shared-cache images from /extra/dyld_shared_cache_arm64e:
 *   /usr/lib/libmbedtls.dylib (unmodified mbedTLS 2.28.0)
 *   /usr/lib/libz.1.dylib     (unmodified zlib 1.2.12)
 *   /usr/lib/libSystem.B.dylib
 *
 * Verifies:
 *   1. Real gzip HTTP/1.1 compression via DSC libz.1.dylib (1f 8b, zero wire plaintext)
 *   2. Real libcurl curl_multi HTTPS/1.2 (ECDHE-ECDSA-AES-128-GCM-SHA256) GET /ios18.gz
 *      with CURLOPT_CAINFO_BLOB (PEM Root CA) + transparent gzip inflate
 *   3. Live MSHookFunction interception of unmodified upstream inflate() inside
 *      dyld_shared_cache_arm64e (/usr/lib/libz.1.dylib)
 */
#include <curl/curl.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/pk.h>
#include <mbedtls/x509_crt.h>
#include <mbedtls/ssl.h>
#include <zlib.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netdb.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "certs_547.h"

extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   sys_socket(int d, int t, int p);
extern int   sys_bind(int s, const void *a, uint32_t l);
extern int   sys_listen(int s, int b);
extern int   sys_accept(int s, void *a, uint32_t *l);
extern int   sys_connect(int s, const void *a, uint32_t l);
extern int   sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl);
extern int   sys_fcntl(int fd, int cmd, long arg);
extern long  sys_sendto(int s, const void *b, size_t n, int f, const void *to, uint32_t tl);
extern long  sys_recvfrom(int s, void *b, size_t n, int f, void *fr, uint32_t *fl);
extern int   sys_gettimeofday(int64_t tv[2]);
extern int   *__error(void);
extern int   snprintf(char *buf, size_t sz, const char *fmt, ...);
extern int   MSHookFunction(void *target, void *replacement, void **orig);
extern int   ios18_unhook_function(void *target);

/* POSIX wrappers expected by unmodified curl-7.83.1 / mbedTLS net BIO */
int close(int fd) { return sys_close(fd); }
int gettimeofday(struct timeval *tv, void *tz) { (void)tz; return sys_gettimeofday((int64_t *)tv); }
int socket(int d, int t, int p) { return sys_socket(d, t, p); }
int bind(int s, const struct sockaddr *a, socklen_t l) { return sys_bind(s, a, l); }
int listen(int s, int b) { return sys_listen(s, b); }
int connect(int s, const struct sockaddr *a, socklen_t l) { return sys_connect(s, a, l); }
int setsockopt(int s, int lv, int nm, const void *v, socklen_t vl) { return sys_setsockopt(s, lv, nm, v, vl); }
ssize_t send(int s, const void *b, size_t n, int f) { return sys_sendto(s, b, n, f, 0, 0); }
ssize_t recv(int s, void *b, size_t n, int f) { return sys_recvfrom(s, b, n, f, 0, 0); }
struct hostent *gethostbyname(const char *name) { (void)name; return 0; }
int mbedtls_net_send(void *ctx, const unsigned char *buf, size_t len) {
	int fd = *((int *)ctx);
	long r = sys_sendto(fd, buf, len, 0, 0, 0);
	if (r < 0) return (*__error() == 35) ? MBEDTLS_ERR_SSL_WANT_WRITE : -1;
	return (int)r;
}
int mbedtls_net_recv(void *ctx, unsigned char *buf, size_t len) {
	int fd = *((int *)ctx);
	long r = sys_recvfrom(fd, buf, len, 0, 0, 0);
	if (r < 0) return (*__error() == 35) ? MBEDTLS_ERR_SSL_WANT_READ : -1;
	if (r == 0) return MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY;
	return (int)r;
}

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }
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
static void set_nb_nodelay(int fd) {
	int one = 1;
	int fl = sys_fcntl(fd, 3 /* F_GETFL */, 0);
	if (fl >= 0) (void)sys_fcntl(fd, 4 /* F_SETFL */, fl | 0x0004);
	(void)sys_setsockopt(fd, 6 /* IPPROTO_TCP */, 1 /* TCP_NODELAY */, &one, 4);
}

static const char k_plain[] =
	"MSM8909_IOS18_CURL_HTTPS_GZ_OK!"
	"MSM8909_IOS18_CURL_HTTPS_GZ_OK!"
	"MSM8909_IOS18_CURL_HTTPS_GZ_OK!"
	"MSM8909_IOS18_CURL_HTTPS_GZ_OK!";

static uint8_t g_gz_resp[512];
static size_t  g_gz_resp_len = 0;
static int     g_wire_plain_leak = 0;

static int srv_bio_send(void *ctx, const unsigned char *buf, size_t len) {
	for (size_t i = 0; i + 31 <= len; i++) {
		if (memcmp(buf + i, "MSM8909_IOS18_CURL_HTTPS_GZ_OK!", 31) == 0) g_wire_plain_leak = 1;
	}
	return mbedtls_net_send(ctx, buf, len);
}

static char   g_rx_buf[512];
static size_t g_rx_len = 0;
static size_t write_cb(char *ptr, size_t sz, size_t nm, void *ud) {
	(void)ud;
	size_t n = sz * nm;
	size_t room = (sizeof(g_rx_buf) - 1u > g_rx_len) ? (sizeof(g_rx_buf) - 1u - g_rx_len) : 0u;
	size_t c = (n < room) ? n : room;
	if (c) { memcpy(g_rx_buf + g_rx_len, ptr, c); g_rx_len += c; g_rx_buf[g_rx_len] = '\0'; }
	return n;
}

static int (*g_orig_inflate)(z_streamp, int) = 0;
static volatile int g_inflate_hits = 0;
__attribute__((noinline))
static int hooked_inflate(z_streamp strm, int flush) {
	g_inflate_hits++;
	return g_orig_inflate(strm, flush);
}

static int build_gzip_response(void) {
	z_stream zs;
	memset(&zs, 0, sizeof(zs));
	if (deflateInit2(&zs, 6, Z_DEFLATED, 15 + 16 /* gzip */, 8, Z_DEFAULT_STRATEGY) != Z_OK) return -1;
	uint8_t gz[256];
	zs.next_in = (Bytef *)k_plain;
	zs.avail_in = (uInt)(sizeof(k_plain) - 1u);
	zs.next_out = gz;
	zs.avail_out = sizeof(gz);
	int rc = deflate(&zs, Z_FINISH);
	size_t gz_len = zs.total_out;
	deflateEnd(&zs);
	if (rc != Z_STREAM_END || gz_len < 20u || gz_len >= sizeof(k_plain) - 1u) return -2;
	if (gz[0] != 0x1fu || gz[1] != 0x8bu) return -3;
	for (size_t i = 0; i + 16 <= gz_len; i++) {
		if (memcmp(gz + i, "MSM8909_IOS18_CU", 16) == 0) return -4;
	}
	int hlen = snprintf((char *)g_gz_resp, sizeof(g_gz_resp),
		"HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Encoding: gzip\r\nContent-Length: %u\r\nConnection: close\r\n\r\n",
		(unsigned)gz_len);
	if (hlen <= 0 || (size_t)hlen + gz_len > sizeof(g_gz_resp)) return -5;
	memcpy(g_gz_resp + hlen, gz, gz_len);
	g_gz_resp_len = (size_t)hlen + gz_len;
	con_puts("IOS18_CURL_ZLIB_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	uint64_t t0 = rd_cntvct();
	int ret = 0x40;
	int lfd = -1, afd = -1;
	CURLM *cm = NULL;
	CURL *ce = NULL;
	struct curl_slist *resolve = NULL;
	mbedtls_entropy_context ent;
	mbedtls_ctr_drbg_context drbg;
	mbedtls_pk_context srv_key;
	mbedtls_x509_crt srv_crt;
	mbedtls_ssl_context srv;
	mbedtls_ssl_config srv_cfg;

	mbedtls_entropy_init(&ent); mbedtls_ctr_drbg_init(&drbg);
	mbedtls_pk_init(&srv_key); mbedtls_x509_crt_init(&srv_crt);
	mbedtls_ssl_init(&srv); mbedtls_ssl_config_init(&srv_cfg);

	if (build_gzip_response() != 0) { ret = 0x41; goto done; }

	/* Setup local TLS 1.2 server using shared-cache /usr/lib/libmbedtls.dylib */
	const char *pers = "msm8909_curl_srv547";
	if (mbedtls_ctr_drbg_seed(&drbg, mbedtls_entropy_func, &ent, (const unsigned char *)pers, strlen(pers)) != 0) { ret = 0x42; goto done; }
	if (mbedtls_x509_crt_parse_der(&srv_crt, k_srv_der, sizeof(k_srv_der)) != 0) { ret = 0x43; goto done; }
	if (mbedtls_pk_parse_key(&srv_key, k_srv_key_der, sizeof(k_srv_key_der), NULL, 0) != 0) { ret = 0x44; goto done; }
	if (mbedtls_ssl_config_defaults(&srv_cfg, MBEDTLS_SSL_IS_SERVER, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT) != 0) { ret = 0x45; goto done; }
	mbedtls_ssl_conf_rng(&srv_cfg, mbedtls_ctr_drbg_random, &drbg);
	if (mbedtls_ssl_conf_own_cert(&srv_cfg, &srv_crt, &srv_key) != 0) { ret = 0x46; goto done; }
	if (mbedtls_ssl_setup(&srv, &srv_cfg) != 0) { ret = 0x47; goto done; }

	lfd = sys_socket(2, 1, 0);
	if (lfd < 0) { ret = 0x48; goto done; }
	uint8_t sa[16]; memset(sa, 0, sizeof(sa));
	sa[0] = 16; sa[1] = 2; sa[4] = 127; sa[7] = 1;
	if (sys_bind(lfd, sa, 16) != 0) { ret = 0x49; goto done; }
	uint32_t sal = 16;
	if (getsockname(lfd, (struct sockaddr *)sa, &sal) != 0) { ret = 0x4a; goto done; }
	unsigned port = ((unsigned)sa[2] << 8) | sa[3];
	if (sys_listen(lfd, 2) != 0) { ret = 0x4b; goto done; }
	set_nb_nodelay(lfd);

	/* Live MSHookFunction on unmodified upstream inflate() inside /usr/lib/libz.1.dylib */
	if (MSHookFunction((void *)inflate, (void *)hooked_inflate, (void **)&g_orig_inflate) != 0 || !g_orig_inflate) { ret = 0x4c; goto done; }

	/* Drive unmodified libcurl 7.83.1 curl_multi HTTPS/1.2 + gzip GET /ios18.gz */
	if (curl_global_init(CURL_GLOBAL_ALL) != CURLE_OK) { ret = 0x4d; goto done; }
	cm = curl_multi_init();
	ce = curl_easy_init();
	if (!cm || !ce) { ret = 0x4e; goto done; }

	char url[80], rhost[80];
	snprintf(url, sizeof(url), "https://msm8909.local:%u/ios18.gz", port);
	snprintf(rhost, sizeof(rhost), "msm8909.local:%u:127.0.0.1", port);
	resolve = curl_slist_append(NULL, rhost);
	struct curl_blob ca_blob;
	ca_blob.data = (void *)k_ca_pem;
	ca_blob.len = sizeof(k_ca_pem) - 1u;
	ca_blob.flags = CURL_BLOB_COPY;

	curl_easy_setopt(ce, CURLOPT_URL, url);
	curl_easy_setopt(ce, CURLOPT_RESOLVE, resolve);
	curl_easy_setopt(ce, CURLOPT_CAINFO_BLOB, &ca_blob);
	curl_easy_setopt(ce, CURLOPT_SSL_VERIFYPEER, 1L);
	curl_easy_setopt(ce, CURLOPT_SSL_VERIFYHOST, 2L);
	curl_easy_setopt(ce, CURLOPT_ACCEPT_ENCODING, "gzip");
	curl_easy_setopt(ce, CURLOPT_WRITEFUNCTION, write_cb);
	curl_easy_setopt(ce, CURLOPT_HTTP_VERSION, (long)CURL_HTTP_VERSION_1_1);
	if (curl_multi_add_handle(cm, ce) != CURLM_OK) { ret = 0x4f; goto done; }

	int still = 1, hs_done = 0, req_seen = 0;
	size_t sent_off = 0;
	uint8_t srb[256];
	for (int it = 0; it < 4000 && still > 0; it++) {
		int rc_m = curl_multi_perform(cm, &still);
		if (rc_m != CURLM_OK) { ret = 0x50; goto done; }
		if (afd < 0) {
			uint8_t peer[16]; uint32_t pl = 16;
			afd = sys_accept(lfd, peer, &pl);
			if (afd >= 0) {
				set_nb_nodelay(afd);
				mbedtls_ssl_set_bio(&srv, &afd, srv_bio_send, mbedtls_net_recv, NULL);
			}
		} else if (!hs_done) {
			int hr = mbedtls_ssl_handshake(&srv);
			if (hr == 0) hs_done = 1;
			else if (hr != MBEDTLS_ERR_SSL_WANT_READ && hr != MBEDTLS_ERR_SSL_WANT_WRITE) { ret = 0x51; goto done; }
		} else if (!req_seen) {
			int rn = mbedtls_ssl_read(&srv, srb, sizeof(srb) - 1);
			if (rn > 0) {
				srb[rn] = '\0';
				if (strstr((const char *)srb, "GET /ios18.gz")) req_seen = 1;
			}
		} else if (sent_off < g_gz_resp_len) {
			int wn = mbedtls_ssl_write(&srv, g_gz_resp + sent_off, g_gz_resp_len - sent_off);
			if (wn > 0) sent_off += (size_t)wn;
			else if (wn != MBEDTLS_ERR_SSL_WANT_WRITE && wn != MBEDTLS_ERR_SSL_WANT_READ) { ret = 0x52; goto done; }
			if (sent_off == g_gz_resp_len) (void)mbedtls_ssl_close_notify(&srv);
		}
		if (still > 0) yld();
	}

	int msgs_left = 0;
	CURLMsg *msg = curl_multi_info_read(cm, &msgs_left);
	if (!msg || msg->msg != CURLMSG_DONE || msg->data.result != CURLE_OK) { ret = 0x53; goto done; }
	long code = 0, vres = -1;
	curl_easy_getinfo(ce, CURLINFO_RESPONSE_CODE, &code);
	curl_easy_getinfo(ce, CURLINFO_SSL_VERIFYRESULT, &vres);
	(void)ios18_unhook_function((void *)inflate);

	if (code != 200 || vres != 0 || g_wire_plain_leak || strcmp(g_rx_buf, k_plain) != 0) { ret = 0x54; goto done; }
	con_puts("IOS18_CURL_HTTPS_GZIP_OK!");
	if (g_inflate_hits < 1) { ret = 0x55; goto done; }
	con_puts("IOS18_CURL_MSHOOK_OK!");

	uint64_t frq = rd_cntfrq();
	con_put_ms("CURL_MS=", frq ? ((rd_cntvct() - t0) * 1000ull) / frq : 0ull);
	ret = 0x18;
done:
	if (g_orig_inflate) (void)ios18_unhook_function((void *)inflate);
	if (ce && cm) curl_multi_remove_handle(cm, ce);
	if (resolve) curl_slist_free_all(resolve);
	if (ce) curl_easy_cleanup(ce);
	if (cm) curl_multi_cleanup(cm);
	curl_global_cleanup();
	if (afd >= 0) sys_close(afd);
	if (lfd >= 0) sys_close(lfd);
	mbedtls_ssl_free(&srv); mbedtls_ssl_config_free(&srv_cfg);
	mbedtls_x509_crt_free(&srv_crt); mbedtls_pk_free(&srv_key);
	mbedtls_ctr_drbg_free(&drbg); mbedtls_entropy_free(&ent);
	if (g_con >= 0) sys_close(g_con);
	return ret;
}
