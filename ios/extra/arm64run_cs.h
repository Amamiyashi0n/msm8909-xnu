#ifndef ARM64RUN_CS_H
#define ARM64RUN_CS_H

/*
 * Apple LC_CODE_SIGNATURE CS_SuperBlob / CodeDirectory (SHA-256) verifier
 * matching XNU osfmk/kern/cs_blobs.h verbatim. Pure C, zero compiler-rt or
 * libc dependencies (0-blx safe on armv7k).
 */
#define A64_CSMAGIC_CODEDIRECTORY          0xfade0c02u
#define A64_CSMAGIC_EMBEDDED_SIGNATURE     0xfade0cc0u
#define A64_CSMAGIC_EMBEDDED_ENTITLEMENTS  0xfade7171u

#define A64_CSSLOT_CODEDIRECTORY           0u
#define A64_CSSLOT_ENTITLEMENTS            5u

#define A64_CS_VALID                       0x00000001u
#define A64_CS_ADHOC                       0x00000002u
#define A64_CS_HARD                        0x00000100u
#define A64_CS_KILL                        0x00000200u
#define A64_CS_RESTRICT                    0x00000800u
#define A64_CS_RUNTIME                     0x00010000u
#define A64_CS_HASH_TYPE_SHA256            2u

#define A64_CS_OPS_STATUS                  0u
#define A64_CS_OPS_MARKINVALID             1u
#define A64_CS_OPS_MARKHARD                2u
#define A64_CS_OPS_MARKKILL                3u
#define A64_CS_OPS_CDHASH                  5u
#define A64_CS_OPS_PIDOFFSET               6u
#define A64_CS_OPS_ENTITLEMENTS_BLOB       7u
#define A64_CS_OPS_MARKRESTRICT            8u
#define A64_CS_OPS_IDENTITY                11u
#define A64_CS_OPS_TEAMID                  14u
#define A64_CS_OPS_VALIDATION_CATEGORY     17u

#define A64_CS_VAL_CAT_LOCAL_SIGNING       7u
#define A64_CS_VAL_CAT_NONE                10u
#define A64_CS_MAX_ENT_SZ                  2048u

struct a64_cs_info {
	uint32_t present;
	uint32_t valid;
	uint32_t flags;
	uint32_t validation_cat;
	uint64_t slice_off;
	uint8_t  cdhash[20];
	char     identity[96];
	char     teamid[64];
	uint32_t ent_len;
	uint8_t  ent_blob[A64_CS_MAX_ENT_SZ];
};

static inline uint32_t a64_cs_be32(const uint8_t *p) {
	return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static inline uint32_t a64_sha_rr(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }

static inline void a64_sha256_block(uint32_t st[8], const uint8_t b[64]) {
	static const uint32_t k[64] = {
		0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
		0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
		0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
		0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
		0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
		0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
		0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
		0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
	};
	uint32_t w[64];
	for (uint32_t i = 0u; i < 16u; i++) w[i] = a64_cs_be32(b + i * 4u);
	for (uint32_t i = 16u; i < 64u; i++) {
		uint32_t s0 = a64_sha_rr(w[i - 15u], 7u) ^ a64_sha_rr(w[i - 15u], 18u) ^ (w[i - 15u] >> 3);
		uint32_t s1 = a64_sha_rr(w[i - 2u], 17u) ^ a64_sha_rr(w[i - 2u], 19u) ^ (w[i - 2u] >> 10);
		w[i] = w[i - 16u] + s0 + w[i - 7u] + s1;
	}
	uint32_t a = st[0], bb = st[1], c = st[2], d = st[3], e = st[4], f = st[5], g = st[6], h = st[7];
	for (uint32_t i = 0u; i < 64u; i++) {
		uint32_t S1 = a64_sha_rr(e, 6u) ^ a64_sha_rr(e, 11u) ^ a64_sha_rr(e, 25u);
		uint32_t ch = (e & f) ^ ((~e) & g);
		uint32_t t1 = h + S1 + ch + k[i] + w[i];
		uint32_t S0 = a64_sha_rr(a, 2u) ^ a64_sha_rr(a, 13u) ^ a64_sha_rr(a, 22u);
		uint32_t maj = (a & bb) ^ (a & c) ^ (bb & c);
		uint32_t t2 = S0 + maj;
		h = g; g = f; f = e; e = d + t1; d = c; c = bb; bb = a; a = t1 + t2;
	}
	st[0] += a; st[1] += bb; st[2] += c; st[3] += d; st[4] += e; st[5] += f; st[6] += g; st[7] += h;
}

static inline void a64_cs_copy(uint8_t *d, const uint8_t *s, uint32_t n) {
	volatile uint8_t *vd = d;
	for (uint32_t i = 0u; i < n; i++) vd[i] = s[i];
}
static inline void a64_cs_zero(uint8_t *d, uint32_t n) {
	volatile uint8_t *vd = d;
	for (uint32_t i = 0u; i < n; i++) vd[i] = 0u;
}

static inline void a64_sha256_bytes(const uint8_t *data, uint32_t len, uint8_t out[32]) {
	uint32_t st[8];
	st[0] = 0x6a09e667u; st[1] = 0xbb67ae85u; st[2] = 0x3c6ef372u; st[3] = 0xa54ff53au;
	st[4] = 0x510e527fu; st[5] = 0x9b05688cu; st[6] = 0x1f83d9abu; st[7] = 0x5be0cd19u;
	uint32_t off = 0u;
	while (len - off >= 64u) { a64_sha256_block(st, data + off); off += 64u; }
	uint8_t tail[128];
	a64_cs_zero(tail, sizeof(tail));
	uint32_t rem = len - off;
	if (rem) a64_cs_copy(tail, data + off, rem);
	tail[rem] = 0x80u;
	uint32_t tot_blk = (rem + 9u <= 64u) ? 64u : 128u;
	uint64_t bits = (uint64_t)len * 8ull;
	for (uint32_t i = 0u; i < 8u; i++) tail[tot_blk - 1u - i] = (uint8_t)(bits >> (i * 8u));
	a64_sha256_block(st, tail);
	if (tot_blk == 128u) a64_sha256_block(st, tail + 64u);
	for (uint32_t i = 0u; i < 8u; i++) {
		out[i * 4u + 0u] = (uint8_t)(st[i] >> 24);
		out[i * 4u + 1u] = (uint8_t)(st[i] >> 16);
		out[i * 4u + 2u] = (uint8_t)(st[i] >> 8);
		out[i * 4u + 3u] = (uint8_t)(st[i]);
	}
}

static inline int a64_cs_memeq(const uint8_t *a, const uint8_t *b, uint32_t n) {
	uint8_t d = 0u;
	for (uint32_t i = 0u; i < n; i++) d |= (uint8_t)(a[i] ^ b[i]);
	return d == 0u;
}

static inline void a64_cs_copy_str(char *dst, uint32_t cap, const uint8_t *src, uint32_t max_len) {
	uint32_t i = 0u;
	while (i + 1u < cap && i < max_len && src[i] != 0u) { dst[i] = (char)src[i]; i++; }
	dst[i] = '\0';
}

/* Returns: 0 = valid (signed or unsigned; check cs->present), <0 = malformed/tampered signature */
static inline int a64_cs_verify(const uint8_t *file, uint32_t file_sz, struct a64_cs_info *cs) {
	a64_zero(cs, sizeof(*cs));
	cs->validation_cat = A64_CS_VAL_CAT_NONE;
	if (!file || file_sz < 32u) return 0;

	/* Select active ARM64 slice for FAT_MAGIC / FAT_MAGIC_64 */
	const uint8_t *slice = file;
	uint32_t slice_sz = file_sz;
	uint32_t m0 = a64_cs_be32(file);
	if (m0 == 0xcafebabeu || m0 == 0xcafebabfu) {
		uint32_t nfat = a64_cs_be32(file + 4u);
		uint32_t est = (m0 == 0xcafebabfu) ? 32u : 20u;
		if (nfat == 0u || nfat > 16u || 8u + nfat * est > file_sz) return 0;
		for (uint32_t i = 0u; i < nfat; i++) {
			const uint8_t *fe = file + 8u + i * est;
			uint32_t ct = a64_cs_be32(fe);
			if (ct == 0x0100000cu) {
				uint64_t foff = (m0 == 0xcafebabfu) ? (((uint64_t)a64_cs_be32(fe + 8u) << 32) | a64_cs_be32(fe + 12u)) : a64_cs_be32(fe + 8u);
				uint64_t fsz  = (m0 == 0xcafebabfu) ? (((uint64_t)a64_cs_be32(fe + 16u) << 32) | a64_cs_be32(fe + 20u)) : a64_cs_be32(fe + 12u);
				if (foff >= file_sz || fsz > (uint64_t)(file_sz - (uint32_t)foff)) return 0;
				slice = file + (uint32_t)foff;
				slice_sz = (uint32_t)fsz;
				cs->slice_off = foff;
				break;
			}
		}
	}
	if (slice_sz < 32u || a64_ld32(slice) != 0xfeedfacfu) return 0;
	uint32_t ncmds = a64_ld32(slice + 16u);
	uint32_t sizeofcmds = a64_ld32(slice + 20u);
	if (32u + sizeofcmds > slice_sz) return 0;

	uint32_t cs_off = 0u, cs_sz = 0u;
	uint32_t off = 32u;
	for (uint32_t i = 0u; i < ncmds && off + 8u <= 32u + sizeofcmds; i++) {
		uint32_t cmd = a64_ld32(slice + off);
		uint32_t csz = a64_ld32(slice + off + 4u);
		if (csz < 8u || off + csz > 32u + sizeofcmds) return 0;
		if (cmd == 0x1du && csz >= 16u) {
			cs_off = a64_ld32(slice + off + 8u);
			cs_sz  = a64_ld32(slice + off + 12u);
			cs->present = 1u;
			break;
		}
		off += csz;
	}
	if (!cs->present) return 0;
	if (cs_sz < 12u || cs_off >= slice_sz || cs_sz > slice_sz - cs_off) return -1;

	const uint8_t *sb = slice + cs_off;
	if (a64_cs_be32(sb) != A64_CSMAGIC_EMBEDDED_SIGNATURE) return -2;
	uint32_t sb_len = a64_cs_be32(sb + 4u);
	uint32_t sb_cnt = a64_cs_be32(sb + 8u);
	if (sb_len < 12u || sb_len > cs_sz || sb_cnt == 0u || sb_cnt > 16u) return -3;
	if (12u + sb_cnt * 8u > sb_len) return -4;

	uint32_t cd_off = 0u, ent_off = 0u;
	int have_cd = 0, have_ent = 0;
	for (uint32_t i = 0u; i < sb_cnt; i++) {
		uint32_t btype = a64_cs_be32(sb + 12u + i * 8u);
		uint32_t boff  = a64_cs_be32(sb + 16u + i * 8u);
		if (boff + 8u > sb_len) return -5;
		if (btype == A64_CSSLOT_CODEDIRECTORY) { cd_off = boff; have_cd = 1; }
		else if (btype == A64_CSSLOT_ENTITLEMENTS) { ent_off = boff; have_ent = 1; }
	}
	if (!have_cd) return -6;

	const uint8_t *cd = sb + cd_off;
	if (a64_cs_be32(cd) != A64_CSMAGIC_CODEDIRECTORY) return -7;
	uint32_t cd_len = a64_cs_be32(cd + 4u);
	uint32_t cd_ver = a64_cs_be32(cd + 8u);
	uint32_t cd_fl  = a64_cs_be32(cd + 12u);
	uint32_t h_off  = a64_cs_be32(cd + 16u);
	uint32_t id_off = a64_cs_be32(cd + 20u);
	uint32_t n_spec = a64_cs_be32(cd + 24u);
	uint32_t n_code = a64_cs_be32(cd + 28u);
	uint32_t c_lim  = a64_cs_be32(cd + 32u);
	uint8_t  h_sz   = cd[36];
	uint8_t  h_typ  = cd[37];
	uint8_t  pg_l2  = cd[39];
	if (cd_len < 44u || cd_off + cd_len > sb_len) return -8;
	if (cd_ver < 0x20100u || h_typ != A64_CS_HASH_TYPE_SHA256 || h_sz != 32u) return -9;
	if (c_lim == 0u || c_lim > cs_off) return -10;
	if (n_spec > 32u || n_code == 0u || n_code > 1024u) return -11;
	if (h_off < n_spec * 32u || h_off + n_code * 32u > cd_len) return -12;
	uint32_t pg_sz = (pg_l2 == 0u) ? c_lim : (1u << pg_l2);
	if (pg_l2 != 0u && (pg_l2 < 10u || pg_l2 > 16u)) return -13;
	uint32_t expect_slots = (c_lim + pg_sz - 1u) / pg_sz;
	if (expect_slots != n_code) return -14;

	/* Verify every 4 KB code page hash over [0, codeLimit) */
	uint8_t digest[32];
	for (uint32_t p = 0u; p < n_code; p++) {
		uint32_t s = p * pg_sz;
		uint32_t l = (c_lim - s > pg_sz) ? pg_sz : (c_lim - s);
		a64_sha256_bytes(slice + s, l, digest);
		if (!a64_cs_memeq(digest, cd + h_off + p * 32u, 32u)) return -15;
	}

	/* Verify embedded entitlements blob against special slot -5 */
	if (have_ent) {
		const uint8_t *eb = sb + ent_off;
		uint32_t emagic = a64_cs_be32(eb);
		uint32_t elen = a64_cs_be32(eb + 4u);
		if (emagic != A64_CSMAGIC_EMBEDDED_ENTITLEMENTS || elen < 8u || ent_off + elen > sb_len) return -16;
		if (n_spec < A64_CSSLOT_ENTITLEMENTS) return -17;
		a64_sha256_bytes(eb, elen, digest);
		if (!a64_cs_memeq(digest, cd + h_off - A64_CSSLOT_ENTITLEMENTS * 32u, 32u)) return -18;
		uint32_t cpy = (elen > A64_CS_MAX_ENT_SZ) ? A64_CS_MAX_ENT_SZ : elen;
		a64_copy(cs->ent_blob, eb, cpy);
		cs->ent_len = cpy;
	}

	/* Extract identity, teamID, flags and real 20-byte CDHash */
	if (id_off > 0u && id_off < cd_len)
		a64_cs_copy_str(cs->identity, sizeof(cs->identity), cd + id_off, cd_len - id_off);
	if (cd_ver >= 0x20200u && cd_len >= 52u) {
		uint32_t tm_off = a64_cs_be32(cd + 48u);
		if (tm_off > 0u && tm_off < cd_len)
			a64_cs_copy_str(cs->teamid, sizeof(cs->teamid), cd + tm_off, cd_len - tm_off);
	}
	a64_sha256_bytes(cd, cd_len, digest);
	a64_copy(cs->cdhash, digest, 20u);
	cs->flags = cd_fl | A64_CS_VALID;
	cs->valid = 1u;
	cs->validation_cat = A64_CS_VAL_CAT_LOCAL_SIGNING;
	return 0;
}

#endif /* ARM64RUN_CS_H */
