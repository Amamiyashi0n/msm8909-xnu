/*
 * Freestanding arm64-apple-ios18.0 platform glue for unmodified upstream
 * mbedTLS 2.28.0 packaged as /usr/lib/libmbedtls.dylib inside
 * /extra/dyld_shared_cache_arm64e (#547).
 */
#include "mbedtls/platform.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ecdh.h"
#include "mbedtls/ecdsa.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern int   sys_getentropy(void *buf, size_t len);
extern void *calloc(size_t nmemb, size_t size);
extern void  free(void *ptr);
extern int   vsnprintf(char *buf, size_t sz, const char *fmt, va_list ap);
extern int   p256_public_key(uint8_t pub[65], const uint8_t priv[32]);
extern int   p256_ecdh(uint8_t shared[32], const uint8_t priv[32], const uint8_t peer_pub[65]);
extern int   p256_ecdsa_sign_hash(uint8_t sig[64], const uint8_t hash32[32], const uint8_t priv[32], const uint8_t k32[32]);
extern int   p256_ecdsa_verify(const uint8_t sig[64], const uint8_t hash32[32], const uint8_t pub[65]);

static void mbed_exit(int st) { (void)st; for (;;) {} }
static int mbed_snprintf(char *buf, size_t n, const char *fmt, ...) {
	va_list ap; va_start(ap, fmt);
	int r = vsnprintf(buf, n, fmt, ap);
	va_end(ap); return r;
}

__attribute__((constructor))
static void mbed_dylib_init(void) {
	mbedtls_platform_set_calloc_free(calloc, free);
	mbedtls_platform_set_snprintf(mbed_snprintf);
	mbedtls_platform_set_exit(mbed_exit);
}

unsigned __int128 __udivti3(unsigned __int128 n, unsigned __int128 d) {
	if (d == 0 || n < d) return 0;
	uint64_t nh = (uint64_t)(n >> 64), nl = (uint64_t)n;
	uint64_t dh = (uint64_t)(d >> 64), dl = (uint64_t)d;
	if (nh == 0 && dh == 0) return (unsigned __int128)(nl / dl);
	int top = nh ? (127 - __builtin_clzll(nh)) : (63 - __builtin_clzll(nl));
	unsigned __int128 q = 0, r = 0;
	for (int i = top; i >= 0; i--) {
		r = (r << 1) | ((n >> i) & 1u);
		if (r >= d) { r -= d; q |= ((unsigned __int128)1 << i); }
	}
	return q;
}

int mbedtls_hardware_poll(void *data, unsigned char *output, size_t len, size_t *olen) {
	(void)data;
	size_t done = 0;
	while (done < len) {
		size_t chunk = (len - done > 256) ? 256 : (len - done);
		if (sys_getentropy(output + done, chunk) != 0) return -1;
		done += chunk;
	}
	*olen = done;
	return 0;
}

/* Official mbedTLS *_ALT hooks backed by libSystem64 FIPS 186-4 Solinas P-256 */
int mbedtls_ecdh_gen_public(mbedtls_ecp_group *grp, mbedtls_mpi *d, mbedtls_ecp_point *Q,
                            int (*f_rng)(void *, unsigned char *, size_t), void *p_rng) {
	if (!grp || grp->id != MBEDTLS_ECP_DP_SECP256R1 || !f_rng) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	uint8_t priv[32], pub[65];
	for (int tries = 0; tries < 16; tries++) {
		if (f_rng(p_rng, priv, 32) != 0) return MBEDTLS_ERR_ECP_RANDOM_FAILED;
		if (p256_public_key(pub, priv) == 0) {
			int rc = mbedtls_mpi_read_binary(d, priv, 32);
			if (rc == 0) rc = mbedtls_mpi_read_binary(&Q->X, pub + 1, 32);
			if (rc == 0) rc = mbedtls_mpi_read_binary(&Q->Y, pub + 33, 32);
			if (rc == 0) rc = mbedtls_mpi_lset(&Q->Z, 1);
			memset(priv, 0, sizeof(priv)); return rc;
		}
	}
	return MBEDTLS_ERR_ECP_RANDOM_FAILED;
}

int mbedtls_ecdh_compute_shared(mbedtls_ecp_group *grp, mbedtls_mpi *z,
                                const mbedtls_ecp_point *Q, const mbedtls_mpi *d,
                                int (*f_rng)(void *, unsigned char *, size_t), void *p_rng) {
	(void)f_rng; (void)p_rng;
	if (!grp || grp->id != MBEDTLS_ECP_DP_SECP256R1) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	uint8_t priv[32], pub[65], sh[32];
	pub[0] = 0x04u;
	if (mbedtls_mpi_write_binary(d, priv, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	if (mbedtls_mpi_write_binary(&Q->X, pub + 1, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	if (mbedtls_mpi_write_binary(&Q->Y, pub + 33, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	int rc = p256_ecdh(sh, priv, pub);
	memset(priv, 0, sizeof(priv));
	if (rc != 0) return MBEDTLS_ERR_ECP_INVALID_KEY;
	rc = mbedtls_mpi_read_binary(z, sh, 32);
	memset(sh, 0, sizeof(sh)); return rc;
}

int mbedtls_ecdsa_sign(mbedtls_ecp_group *grp, mbedtls_mpi *r, mbedtls_mpi *s,
                       const mbedtls_mpi *d, const unsigned char *buf, size_t blen,
                       int (*f_rng)(void *, unsigned char *, size_t), void *p_rng) {
	if (!grp || grp->id != MBEDTLS_ECP_DP_SECP256R1 || !f_rng) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	uint8_t priv[32], h[32], k[32], sig[64];
	memset(h, 0, 32);
	if (blen >= 32) memcpy(h, buf, 32);
	else memcpy(h + (32 - blen), buf, blen);
	if (mbedtls_mpi_write_binary(d, priv, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	for (int tries = 0; tries < 16; tries++) {
		if (f_rng(p_rng, k, 32) != 0) { memset(priv, 0, 32); return MBEDTLS_ERR_ECP_RANDOM_FAILED; }
		if (p256_ecdsa_sign_hash(sig, h, priv, k) == 0) {
			memset(priv, 0, 32); memset(k, 0, 32);
			int rc = mbedtls_mpi_read_binary(r, sig, 32);
			if (rc == 0) rc = mbedtls_mpi_read_binary(s, sig + 32, 32);
			return rc;
		}
	}
	memset(priv, 0, sizeof(priv));
	return MBEDTLS_ERR_ECP_RANDOM_FAILED;
}

int mbedtls_ecdsa_verify(mbedtls_ecp_group *grp, const unsigned char *buf, size_t blen,
                         const mbedtls_ecp_point *Q, const mbedtls_mpi *r, const mbedtls_mpi *s) {
	if (!grp || grp->id != MBEDTLS_ECP_DP_SECP256R1) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	uint8_t h[32], pub[65], sig[64];
	memset(h, 0, 32);
	if (blen >= 32) memcpy(h, buf, 32);
	else memcpy(h + (32 - blen), buf, blen);
	pub[0] = 0x04u;
	if (mbedtls_mpi_write_binary(&Q->X, pub + 1, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	if (mbedtls_mpi_write_binary(&Q->Y, pub + 33, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	if (mbedtls_mpi_write_binary(r, sig, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	if (mbedtls_mpi_write_binary(s, sig + 32, 32) != 0) return MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
	return (p256_ecdsa_verify(sig, h, pub) == 0) ? 0 : MBEDTLS_ERR_ECP_VERIFY_FAILED;
}
