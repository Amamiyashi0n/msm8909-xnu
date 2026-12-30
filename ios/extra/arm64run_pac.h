#ifndef ARM64RUN_PAC_H
#define ARM64RUN_PAC_H

/*
 * Real software ARMv8.3-A QARMA-64 (r=5, SBox0, sigma0, M4,2) cryptographic
 * Pointer Authentication Code (PAC) implementation (Avanzi 2017 / Arm ARM ComputePAC).
 *
 * Freestanding, constant-layout C with zero compiler-rt or hardware key dependency.
 * Provides per-process 128-bit keys for APIA, APIB, APDA, APDB, APGA, real
 * cryptographic signing/verification, ARMv8.3-A poison error codes on bits [54:53],
 * and PACGA 32-bit generic MAC output in Rd[63:32].
 */

#define A64_PAC_KEY_IA 0u
#define A64_PAC_KEY_IB 1u
#define A64_PAC_KEY_DA 2u
#define A64_PAC_KEY_DB 3u
#define A64_PAC_KEY_GA 4u

#define A64_PAC_TAG_MASK   0xff7f000000000000ull /* bits [63:56] and [54:48]; bit 55 is VA sign */
#define A64_PAC_ADDR_MASK  0x0000007fffffffffull /* 39-bit canonical user VA */
#define A64_PAC_ERR_MASK   0x0060000000000000ull /* bits [54:53] */
#define A64_PAC_ERR_KEY_A  0x0020000000000000ull /* 0b01 */
#define A64_PAC_ERR_KEY_B  0x0040000000000000ull /* 0b10 */

struct a64_pac_keys {
	uint64_t k[5][2]; /* [key_id][0=lo, 1=hi] */
	uint32_t initialized;
};

static inline uint64_t qarma_rotr64(uint64_t v, unsigned n) {
	return (v >> n) | (v << (64u - n));
}

static inline uint64_t qarma_sbox(uint64_t s) {
	/* Avanzi QARMA-64 S0 (involutory 4-bit S-box) */
	static const uint8_t s0[16] = { 0, 14, 2, 10, 9, 15, 8, 11, 6, 4, 3, 7, 13, 12, 1, 5 };
	uint64_t out = 0ull;
	for (unsigned i = 0u; i < 16u; i++)
		out |= (uint64_t)s0[(s >> (i * 4u)) & 0xfu] << (i * 4u);
	return out;
}

static inline uint64_t qarma_shuffle_cells(uint64_t s) {
	/* tau = {0,11,6,13,10,1,12,7,5,14,3,8,15,4,9,2}, indexed big-endian cell 0=MSB */
	static const uint8_t tau[16] = { 0, 11, 6, 13, 10, 1, 12, 7, 5, 14, 3, 8, 15, 4, 9, 2 };
	uint64_t out = 0ull;
	for (unsigned i = 0u; i < 16u; i++) {
		uint64_t c = (s >> ((15u - tau[i]) * 4u)) & 0xfu;
		out |= c << ((15u - i) * 4u);
	}
	return out;
}

static inline uint64_t qarma_inv_shuffle_cells(uint64_t s) {
	static const uint8_t itau[16] = { 0, 5, 15, 10, 13, 8, 2, 7, 11, 14, 4, 1, 6, 3, 9, 12 };
	uint64_t out = 0ull;
	for (unsigned i = 0u; i < 16u; i++) {
		uint64_t c = (s >> ((15u - itau[i]) * 4u)) & 0xfu;
		out |= c << ((15u - i) * 4u);
	}
	return out;
}

static inline uint64_t qarma_tweak_shuffle(uint64_t t) {
	/* h = {6,5,14,15,0,1,2,3,7,12,13,4,8,9,10,11} */
	static const uint8_t h[16] = { 6, 5, 14, 15, 0, 1, 2, 3, 7, 12, 13, 4, 8, 9, 10, 11 };
	uint64_t out = 0ull;
	for (unsigned i = 0u; i < 16u; i++) {
		uint64_t c = (t >> ((15u - h[i]) * 4u)) & 0xfu;
		out |= c << ((15u - i) * 4u);
	}
	return out;
}

static inline uint64_t qarma_tweak_lfsr(uint64_t t) {
	/* omega on cells {0,1,3,4,8,11,13} (MSB index): (b0^b1, b3, b2, b1) */
	static const uint8_t idx[7] = { 0, 1, 3, 4, 8, 11, 13 };
	for (unsigned i = 0u; i < 7u; i++) {
		unsigned sh = (15u - idx[i]) * 4u;
		uint64_t c = (t >> sh) & 0xfu;
		uint64_t nc = ((c >> 1) & 0x7u) | (((c ^ (c >> 1)) & 1u) << 3);
		t = (t & ~(0xfull << sh)) | (nc << sh);
	}
	return t;
}

static inline uint64_t qarma_mix_cols(uint64_t s) {
	/* M4,2 circulant (0, rotl1, rotl2, rotl3) over 4x4 grid of 4-bit nibbles */
	uint64_t out = 0ull;
	for (unsigned col = 0u; col < 4u; col++) {
		unsigned sh0 = (15u - col) * 4u;
		unsigned sh1 = (15u - (col + 4u)) * 4u;
		unsigned sh2 = (15u - (col + 8u)) * 4u;
		unsigned sh3 = (15u - (col + 12u)) * 4u;
		uint32_t c0 = (uint32_t)((s >> sh0) & 0xfu);
		uint32_t c1 = (uint32_t)((s >> sh1) & 0xfu);
		uint32_t c2 = (uint32_t)((s >> sh2) & 0xfu);
		uint32_t c3 = (uint32_t)((s >> sh3) & 0xfu);
		#define QROT4(x, r) ((((x) << (r)) | ((x) >> (4u - (r)))) & 0xfu)
		uint64_t o0 = QROT4(c1, 1u) ^ QROT4(c2, 2u) ^ QROT4(c3, 1u);
		uint64_t o1 = QROT4(c0, 1u) ^ QROT4(c2, 1u) ^ QROT4(c3, 2u);
		uint64_t o2 = QROT4(c0, 2u) ^ QROT4(c1, 1u) ^ QROT4(c3, 1u);
		uint64_t o3 = QROT4(c0, 1u) ^ QROT4(c1, 2u) ^ QROT4(c2, 1u);
		#undef QROT4
		out |= (o0 << sh0) | (o1 << sh1) | (o2 << sh2) | (o3 << sh3);
	}
	return out;
}

static inline uint64_t a64_qarma64_5(uint64_t data, uint64_t tweak, uint64_t w0, uint64_t k0) {
	static const uint64_t rc[5] = {
		0x0000000000000000ull,
		0x13198a2e03707344ull,
		0xa4093822299f31d0ull,
		0x082efa98ec4e6c89ull,
		0x452821e638d01377ull
	};
	static const uint64_t alpha = 0xc0ac29b7c97c50ddull;
	uint64_t w1 = qarma_rotr64(w0, 1u) ^ (w0 >> 63);
	uint64_t k1 = k0;
	uint64_t tw[6];
	tw[0] = tweak;
	for (unsigned r = 1u; r < 6u; r++)
		tw[r] = qarma_tweak_lfsr(qarma_tweak_shuffle(tw[r - 1u]));

	/* Forward rounds r = 0..4 */
	uint64_t is = data ^ w0;
	for (unsigned r = 0u; r < 5u; r++) {
		is ^= k0 ^ tw[r] ^ rc[r];
		if (r != 0u) is = qarma_mix_cols(qarma_shuffle_cells(is));
		is = qarma_sbox(is);
	}
	/* Central reflector (exact Avanzi 2017 QARMA-64-5 pseudo-reflector) */
	is = qarma_sbox(qarma_mix_cols(qarma_shuffle_cells(is ^ w1 ^ tw[5])));
	is = qarma_inv_shuffle_cells(qarma_mix_cols(qarma_shuffle_cells(is)) ^ k1);
	is = qarma_inv_shuffle_cells(qarma_mix_cols(qarma_sbox(is))) ^ w0 ^ tw[5];
	/* Backward rounds r = 4..0 */
	for (int r = 4; r >= 0; r--) {
		is = qarma_sbox(is);
		if (r != 0) is = qarma_inv_shuffle_cells(qarma_mix_cols(is));
		is ^= k0 ^ tw[r] ^ rc[r] ^ alpha;
	}
	return is ^ w1;
}

static inline uint64_t a64_pac_compute(uint64_t ptr, uint64_t mod, uint64_t k0, uint64_t k1) {
	/* Canonical extension of 39-bit user VA (sign bit 55 == 0) */
	uint64_t ext_ptr = ptr & A64_PAC_ADDR_MASK;
	return a64_qarma64_5(ext_ptr, mod, k0, k1);
}

static inline uint64_t a64_pac_sign(const struct a64_pac_keys *pk, uint64_t ptr, uint64_t mod, uint32_t key_id) {
	if (!pk->initialized || key_id >= 4u) return ptr & A64_PAC_ADDR_MASK;
	uint64_t pac = a64_pac_compute(ptr, mod, pk->k[key_id][0], pk->k[key_id][1]);
	uint64_t tag = pac & A64_PAC_TAG_MASK;
	uint64_t base = ptr & A64_PAC_ADDR_MASK;
	/* Preserve ARMv8.3-A double-sign semantics: corrupt tag if non-canonical bits already present */
	if ((ptr & ~A64_PAC_ADDR_MASK) != 0ull)
		tag ^= (1ull << 54);
	return base | tag;
}

static inline uint64_t a64_pac_auth(const struct a64_pac_keys *pk, uint64_t ptr, uint64_t mod, uint32_t key_id) {
	if (!pk->initialized || key_id >= 4u) return ptr & A64_PAC_ADDR_MASK;
	uint64_t err_bits = (key_id & 1u) ? A64_PAC_ERR_KEY_B : A64_PAC_ERR_KEY_A;
	uint64_t pac = a64_pac_compute(ptr, mod, pk->k[key_id][0], pk->k[key_id][1]);
	uint64_t expected_tag = pac & A64_PAC_TAG_MASK;
	uint64_t actual_tag = ptr & A64_PAC_TAG_MASK;
	uint64_t base = ptr & A64_PAC_ADDR_MASK;
	/* Also require bits [55:39] outside tag (bits [47:39] and bit 55) to be 0 */
	uint64_t extra = ptr & ~(A64_PAC_ADDR_MASK | A64_PAC_TAG_MASK);
	if (actual_tag != expected_tag || extra != 0ull)
		return (base & ~A64_PAC_ERR_MASK) | err_bits;
	return base;
}

static inline uint64_t a64_pac_ga(const struct a64_pac_keys *pk, uint64_t val, uint64_t mod) {
	if (!pk->initialized) return 0ull;
	uint64_t mac = a64_qarma64_5(val, mod, pk->k[A64_PAC_KEY_GA][0], pk->k[A64_PAC_KEY_GA][1]);
	return mac & 0xffffffff00000000ull;
}

static inline void a64_pac_init_fallback(struct a64_pac_keys *pk, uint64_t seed) {
	/* Deterministic SplitMix64 expansion when caller supplies entropy seed */
	uint64_t z = seed ^ 0x9e3779b97f4a7c15ull;
	for (unsigned k = 0u; k < 5u; k++) {
		for (unsigned j = 0u; j < 2u; j++) {
			z += 0x9e3779b97f4a7c15ull;
			uint64_t x = z;
			x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ull;
			x = (x ^ (x >> 27)) * 0x94d049bb133111ebull;
			pk->k[k][j] = x ^ (x >> 31);
		}
	}
	pk->initialized = 1u;
}

#endif /* ARM64RUN_PAC_H */
