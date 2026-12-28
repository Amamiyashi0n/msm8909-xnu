#ifndef ARM64RUN_FP_H
#define ARM64RUN_FP_H

/*
 * Pure-integer IEEE-754 binary64 / binary32 arithmetic for freestanding ARMv7k
 * (-mno-implicit-float, -neon, 0-blx). Zero compiler-rt or host FPU dependency.
 */

static inline void a64_u64_mul128(uint64_t a, uint64_t b, uint64_t *hi_out, uint64_t *lo_out) {
	uint64_t a0 = a & 0xffffffffull, a1 = a >> 32;
	uint64_t b0 = b & 0xffffffffull, b1 = b >> 32;
	uint64_t p00 = a0 * b0;
	uint64_t p01 = a0 * b1;
	uint64_t p10 = a1 * b0;
	uint64_t p11 = a1 * b1;
	uint64_t mid = (p00 >> 32) + (p01 & 0xffffffffull) + (p10 & 0xffffffffull);
	*lo_out = (p00 & 0xffffffffull) | (mid << 32);
	*hi_out = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32);
}

static inline void a64_i64_mul128(int64_t a, int64_t b, int64_t *hi_out, uint64_t *lo_out) {
	uint64_t hi = 0ull, lo = 0ull;
	a64_u64_mul128((uint64_t)a, (uint64_t)b, &hi, &lo);
	if (a < 0) hi -= (uint64_t)b;
	if (b < 0) hi -= (uint64_t)a;
	*hi_out = (int64_t)hi;
	*lo_out = lo;
}

static inline uint32_t a64_fp_clz64(uint64_t v) {
	if (v == 0ull) return 64u;
	uint32_t n = 0u;
	while ((v >> 63) == 0ull) { v <<= 1; n++; }
	return n;
}

static inline uint64_t a64_f64_pack(uint64_t sign, int32_t exp, uint64_t mant) {
	/* mant has implicit 1 at bit 52 (or 0 for zero/subnormal) */
	if (mant == 0ull) return sign << 63;
	while (mant >= (1ull << 53)) { mant >>= 1; exp++; }
	while (mant < (1ull << 52) && exp > -1022) { mant <<= 1; exp--; }
	if (exp >= 1024) return (sign << 63) | 0x7ff0000000000000ull;
	if (exp <= -1023) {
		int32_t sh = -1022 - exp;
		if (sh >= 53) return sign << 63;
		mant >>= sh;
		return (sign << 63) | (mant & 0x000fffffffffffffull);
	}
	return (sign << 63) | ((uint64_t)(exp + 1023) << 52) | (mant & 0x000fffffffffffffull);
}

static inline int a64_f64_unpack(uint64_t bits, uint64_t *sign, int32_t *exp, uint64_t *mant) {
	*sign = bits >> 63;
	uint32_t e = (uint32_t)((bits >> 52) & 0x7ffu);
	uint64_t f = bits & 0x000fffffffffffffull;
	if (e == 0x7ffu) { *exp = 1024; *mant = f; return f ? 2 /* NaN */ : 1 /* Inf */; }
	if (e == 0u) {
		if (f == 0ull) { *exp = 0; *mant = 0ull; return -1 /* Zero */; }
		*exp = -1022; *mant = f; return 0;
	}
	*exp = (int32_t)e - 1023;
	*mant = (1ull << 52) | f;
	return 0;
}

static inline uint64_t a64_f64_add_raw(uint64_t a, uint64_t b, int sub_b) {
	if (sub_b) b ^= (1ull << 63);
	uint64_t sa, sb, ma, mb;
	int32_t ea, eb;
	int ta = a64_f64_unpack(a, &sa, &ea, &ma);
	int tb = a64_f64_unpack(b, &sb, &eb, &mb);
	if (ta == 2 || tb == 2) return 0x7ff8000000000000ull;
	if (ta == 1 && tb == 1) return (sa == sb) ? a : 0x7ff8000000000000ull;
	if (ta == 1) return a;
	if (tb == 1) return b;
	if (ta == -1) return (tb == -1) ? ((sa & sb) << 63) : b;
	if (tb == -1) return a;
	if (ea < eb || (ea == eb && ma < mb)) {
		uint64_t ts = sa; sa = sb; sb = ts;
		int32_t te = ea; ea = eb; eb = te;
		uint64_t tm = ma; ma = mb; mb = tm;
	}
	int32_t diff = ea - eb;
	/* Keep 3 guard/round/sticky bits */
	ma <<= 3;
	uint64_t mbs = mb << 3;
	if (diff >= 56) {
		mb = 1ull;
	} else if (diff > 0) {
		uint64_t lost = mbs & ((1ull << diff) - 1ull);
		mb = (mbs >> diff) | (lost ? 1ull : 0ull);
	} else {
		mb = mbs;
	}
	uint64_t mr;
	if (sa == sb) {
		mr = ma + mb;
	} else {
		mr = ma - mb;
	}
	if (mr == 0ull) return 0ull;
	while (mr >= (1ull << 56)) { mr >>= 1; ea++; }
	while (mr < (1ull << 55) && ea > -1022) { mr <<= 1; ea--; }
	uint64_t round = (mr & 7ull);
	mr >>= 3;
	if (round > 4ull || (round == 4ull && (mr & 1ull))) mr++;
	return a64_f64_pack(sa, ea, mr);
}

static inline uint64_t a64_f64_mul(uint64_t a, uint64_t b) {
	uint64_t sa, sb, ma, mb;
	int32_t ea, eb;
	int ta = a64_f64_unpack(a, &sa, &ea, &ma);
	int tb = a64_f64_unpack(b, &sb, &eb, &mb);
	uint64_t sr = sa ^ sb;
	if (ta == 2 || tb == 2) return 0x7ff8000000000000ull;
	if ((ta == 1 && tb == -1) || (ta == -1 && tb == 1)) return 0x7ff8000000000000ull;
	if (ta == 1 || tb == 1) return (sr << 63) | 0x7ff0000000000000ull;
	if (ta == -1 || tb == -1) return sr << 63;
	uint64_t hi = 0ull, lo = 0ull;
	a64_u64_mul128(ma, mb, &hi, &lo);
	/* Product has binary point at bit 104: shift right by 52 */
	uint64_t mr = (hi << 12) | (lo >> 52);
	uint64_t rem = lo & 0x000fffffffffffffull;
	int32_t er = ea + eb;
	if (mr >= (1ull << 53)) {
		uint64_t rnd = mr & 1ull;
		mr >>= 1;
		er++;
		if (rnd && ((mr & 1ull) || rem)) mr++;
	} else if (rem > 0x0008000000000000ull || (rem == 0x0008000000000000ull && (mr & 1ull))) {
		mr++;
	}
	return a64_f64_pack(sr, er, mr);
}

static inline uint64_t a64_f64_div(uint64_t a, uint64_t b) {
	uint64_t sa, sb, ma, mb;
	int32_t ea, eb;
	int ta = a64_f64_unpack(a, &sa, &ea, &ma);
	int tb = a64_f64_unpack(b, &sb, &eb, &mb);
	uint64_t sr = sa ^ sb;
	if (ta == 2 || tb == 2) return 0x7ff8000000000000ull;
	if ((ta == 1 && tb == 1) || (ta == -1 && tb == -1)) return 0x7ff8000000000000ull;
	if (tb == -1 || ta == 1) return (sr << 63) | 0x7ff0000000000000ull;
	if (ta == -1 || tb == 1) return sr << 63;
	while (ma < (1ull << 52)) { ma <<= 1; ea--; }
	while (mb < (1ull << 52)) { mb <<= 1; eb--; }
	int32_t er = ea - eb;
	uint64_t q = 0ull, r = ma;
	if (r < mb) { r <<= 1; er--; }
	for (int i = 53; i >= 0; i--) {
		if (r >= mb) { r -= mb; q |= (1ull << i); }
		r <<= 1;
	}
	uint64_t rnd = q & 1ull;
	q >>= 1;
	if (rnd && ((q & 1ull) || r != 0ull)) q++;
	return a64_f64_pack(sr, er, q);
}

static inline uint32_t a64_f64_cmp_nzcv(uint64_t a, uint64_t b) {
	uint64_t sa, sb, ma, mb;
	int32_t ea, eb;
	int ta = a64_f64_unpack(a, &sa, &ea, &ma);
	int tb = a64_f64_unpack(b, &sb, &eb, &mb);
	if (ta == 2 || tb == 2) return A64_NZCV_C | A64_NZCV_V; /* Unordered */
	if (ta == -1 && tb == -1) return A64_NZCV_Z | A64_NZCV_C;
	uint64_t ka = a & 0x7fffffffffffffffull;
	uint64_t kb = b & 0x7fffffffffffffffull;
	if (sa != sb) return sa ? A64_NZCV_N : A64_NZCV_C;
	if (ka == kb) return A64_NZCV_Z | A64_NZCV_C;
	int lt = (ka < kb);
	if (sa) lt = !lt;
	return lt ? A64_NZCV_N : A64_NZCV_C;
}

static inline uint64_t a64_u64_to_f64(uint64_t v) {
	if (v == 0ull) return 0ull;
	uint32_t lz = a64_fp_clz64(v);
	int32_t exp = (int32_t)(63u - lz);
	if (exp <= 52) return a64_f64_pack(0ull, exp, v << (52 - exp));
	int32_t sh = exp - 52;
	uint64_t mant = v >> sh;
	uint64_t rem = v & ((1ull << sh) - 1ull);
	uint64_t half = 1ull << (sh - 1);
	if (rem > half || (rem == half && (mant & 1ull))) mant++;
	return a64_f64_pack(0ull, exp, mant);
}

static inline uint64_t a64_i64_to_f64(int64_t v) {
	if (v < 0) return (1ull << 63) | a64_u64_to_f64(0ull - (uint64_t)v);
	return a64_u64_to_f64((uint64_t)v);
}

static inline uint64_t a64_f64_to_u64(uint64_t bits) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(bits, &s, &e, &m);
	if (t != 0 || s || e < 0) return 0ull;
	if (e >= 64) return 0xffffffffffffffffull;
	return (e >= 52) ? (m << (e - 52)) : (m >> (52 - e));
}

static inline int64_t a64_f64_to_i64(uint64_t bits) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(bits, &s, &e, &m);
	if (t != 0 || e < 0) return 0;
	if (e >= 63) return s ? (-0x7fffffffffffffffll - 1ll) : 0x7fffffffffffffffll;
	uint64_t mag = (e >= 52) ? (m << (e - 52)) : (m >> (52 - e));
	return s ? (int64_t)(0ull - mag) : (int64_t)mag;
}

static inline uint64_t a64_f32_to_f64(uint32_t bits) {
	uint64_t s = bits >> 31;
	uint32_t e = (bits >> 23) & 0xffu;
	uint32_t f = bits & 0x7fffffu;
	if (e == 0xffu) return (s << 63) | 0x7ff0000000000000ull | ((uint64_t)f << 29);
	if (e == 0u) return f ? a64_f64_pack(s, -126, (uint64_t)f << 29) : (s << 63);
	return (s << 63) | ((uint64_t)(e + 896u) << 52) | ((uint64_t)f << 29);
}

static inline uint32_t a64_f64_to_f32(uint64_t bits) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(bits, &s, &e, &m);
	if (t == 2) return (uint32_t)((s << 31) | 0x7fc00000u);
	if (t == 1) return (uint32_t)((s << 31) | 0x7f800000u);
	if (t == -1) return (uint32_t)(s << 31);
	uint32_t m32 = (uint32_t)(m >> 29);
	uint64_t rem = m & 0x1fffffffull;
	if (rem > 0x10000000ull || (rem == 0x10000000ull && (m32 & 1u))) m32++;
	if (m32 >= (1u << 24)) { m32 >>= 1; e++; }
	if (e >= 128) return (uint32_t)((s << 31) | 0x7f800000u);
	if (e <= -127) return (uint32_t)(s << 31);
	return (uint32_t)((s << 31) | ((uint32_t)(e + 127) << 23) | (m32 & 0x7fffffu));
}

static inline uint64_t a64_f16_to_f64(uint16_t h) {
	uint64_t s = (uint64_t)(h >> 15);
	uint32_t e = ((uint32_t)h >> 10) & 0x1fu;
	uint32_t f = (uint32_t)h & 0x3ffu;
	if (e == 0x1fu) return (s << 63) | 0x7ff0000000000000ull | ((uint64_t)f << 42);
	if (e == 0u) {
		if (f == 0u) return (s << 63);
		int32_t exp = -14;
		while ((f & 0x400u) == 0u) { f <<= 1; exp--; }
		f &= 0x3ffu;
		return (s << 63) | ((uint64_t)(exp + 1023) << 52) | ((uint64_t)f << 42);
	}
	return (s << 63) | ((uint64_t)(e + 1008u) << 52) | ((uint64_t)f << 42);
}

static inline uint16_t a64_f64_to_f16(uint64_t bits) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(bits, &s, &e, &m);
	if (t == 2) return (uint16_t)((s << 15) | 0x7e00u);
	if (t == 1) return (uint16_t)((s << 15) | 0x7c00u);
	if (t == -1) return (uint16_t)(s << 15);
	if (e > 15) return (uint16_t)((s << 15) | 0x7c00u);
	if (e >= -14) {
		uint32_t m16 = (uint32_t)(m >> 42);
		uint64_t rem = m & 0x3ffffffffffull;
		if (rem > 0x20000000000ull || (rem == 0x20000000000ull && (m16 & 1u))) m16++;
		if (m16 >= 2048u) { m16 >>= 1; e++; }
		if (e > 15) return (uint16_t)((s << 15) | 0x7c00u);
		return (uint16_t)((s << 15) | ((uint32_t)(e + 15) << 10) | (m16 & 0x3ffu));
	}
	int32_t sh = -14 - e;
	if (sh > 11) return (uint16_t)(s << 15);
	uint64_t full = m;
	uint32_t rsh = (uint32_t)(42 + sh);
	uint32_t sub = (uint32_t)(full >> rsh);
	uint64_t half = 1ull << (rsh - 1u);
	uint64_t rem = full & ((1ull << rsh) - 1ull);
	if (rem > half || (rem == half && (sub & 1u))) sub++;
	return (uint16_t)((s << 15) | sub);
}

static inline uint64_t a64_fp_expand_imm(uint32_t imm8, int is64) {
	uint64_t s = (imm8 >> 7) & 1u;
	uint64_t b6 = (imm8 >> 6) & 1u;
	uint64_t b5_0 = imm8 & 0x3fu;
	if (is64) {
		uint64_t exp = ((b6 ? 0ull : 1ull) << 10) | ((b6 ? 0xffull : 0ull) << 2) | ((b5_0 >> 4) & 3ull);
		return (s << 63) | (exp << 52) | ((b5_0 & 0xfu) << 48);
	}
	uint32_t exp = ((b6 ? 0u : 1u) << 7) | ((b6 ? 0x1fu : 0u) << 2) | (uint32_t)((b5_0 >> 4) & 3ull);
	return (uint64_t)(((uint32_t)s << 31) | (exp << 23) | ((uint32_t)(b5_0 & 0xfu) << 19));
}

static inline uint64_t a64_f64_sqrt(uint64_t a) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(a, &s, &e, &m);
	if (t == 2) return 0x7ff8000000000000ull;
	if (t == -1) return s << 63; /* sqrt(-0.0) = -0.0 */
	if (s) return 0x7ff8000000000000ull;
	if (t == 1) return a;
	while (m < (1ull << 52)) { m <<= 1; e--; }
	if (e & 1) { m <<= 1; e--; }
	int32_t er = e / 2;
	uint64_t q = 0ull, r = 0ull;
	for (int step = 0; step < 54; step++) {
		int shift = 52 - 2 * step;
		uint64_t two = (shift >= 0) ? ((m >> shift) & 3ull) : 0ull;
		r = (r << 2) | two;
		uint64_t trial = (q << 2) | 1ull;
		if (r >= trial) {
			r -= trial;
			q = (q << 1) | 1ull;
		} else {
			q <<= 1;
		}
	}
	uint64_t rnd = q & 1ull;
	q >>= 1;
	if (rnd && ((q & 1ull) || r != 0ull)) q++;
	return a64_f64_pack(0ull, er, q);
}

static inline uint64_t a64_f64_minmax(uint64_t a, uint64_t b, int is_max, int is_nm) {
	uint64_t sa, sb, ma, mb; int32_t ea, eb;
	int ta = a64_f64_unpack(a, &sa, &ea, &ma);
	int tb = a64_f64_unpack(b, &sb, &eb, &mb);
	if (ta == 2 && tb == 2) return 0x7ff8000000000000ull;
	if (ta == 2) return is_nm ? b : 0x7ff8000000000000ull;
	if (tb == 2) return is_nm ? a : 0x7ff8000000000000ull;
	if (ta == -1 && tb == -1) return is_max ? (a & b) : (a | b);
	uint32_t nz = a64_f64_cmp_nzcv(a, b);
	int a_lt_b = (nz & A64_NZCV_N) != 0u;
	return is_max ? (a_lt_b ? b : a) : (a_lt_b ? a : b);
}

/* mode: 0=N(even), 1=P(+inf), 2=M(-inf), 3=Z(trunc), 4=A(away) */
static inline uint64_t a64_f64_rint(uint64_t a, int mode) {
	uint64_t s, m; int32_t e;
	int t = a64_f64_unpack(a, &s, &e, &m);
	if (t != 0 || e >= 52) return a;
	if (e < 0) {
		if (mode == 3) return s << 63;
		if (mode == 1) return s ? (1ull << 63) : 0x3ff0000000000000ull;
		if (mode == 2) return s ? 0xbff0000000000000ull : 0ull;
		uint64_t mag = a & 0x7fffffffffffffffull;
		if (mode == 4) return (mag >= 0x3fe0000000000000ull) ? ((s << 63) | 0x3ff0000000000000ull) : (s << 63);
		return (mag > 0x3fe0000000000000ull) ? ((s << 63) | 0x3ff0000000000000ull) : (s << 63);
	}
	int sh = 52 - e;
	uint64_t mask = (1ull << sh) - 1ull;
	uint64_t frac = m & mask;
	uint64_t whole = m & ~mask;
	if (frac != 0ull) {
		int inc = 0;
		uint64_t half = 1ull << (sh - 1);
		if (mode == 1 && !s) inc = 1;
		else if (mode == 2 && s) inc = 1;
		else if (mode == 4 && frac >= half) inc = 1;
		else if (mode == 0 && (frac > half || (frac == half && ((whole >> sh) & 1ull)))) inc = 1;
		if (inc) whole += (1ull << sh);
	}
	return a64_f64_pack(s, e, whole);
}

#endif /* ARM64RUN_FP_H */
