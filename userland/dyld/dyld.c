typedef unsigned char uint8_t;
typedef signed char int8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef unsigned int uintptr_t;

struct dyld_image_info32 {
	uint32_t imageLoadAddress;
	uint32_t imageFilePath;
	uint32_t imageFileModDate;
};

struct dyld_all_image_infos32 {
	uint32_t version;
	uint32_t infoArrayCount;
	uint32_t infoArray;
	uint32_t notification;
	uint8_t  processDetachedFromSharedRegion;
	uint8_t  libSystemInitialized;
	uint16_t pad_bools;
	uint32_t dyldImageLoadAddress;
	uint32_t jitInfo;
	uint32_t dyldVersion;
	uint32_t errorMessage;
	uint32_t terminationFlags;
	uint32_t coreSymbolicationShmPage;
	uint32_t systemOrderFlag;
	uint32_t uuidArrayCount;
	uint32_t uuidArray;
	uint32_t dyldAllImageInfosAddress;
	uint32_t initialImageCount;
	uint32_t errorKind;
	uint32_t errorClientOfDylibPath;
	uint32_t errorTargetDylibPath;
	uint32_t errorSymbol;
	uint32_t sharedCacheSlide;
	uint8_t  sharedCacheUUID[16];
	uint32_t sharedCacheBaseAddress;
	uint64_t timestamp;
	uint32_t dyldpath;
	uint32_t notifyMachPorts[8];
	uint32_t reserved[5];
	uint32_t compact_dyld_image_info_addr;
	uint32_t compact_dyld_image_info_size;
};

struct xdl_info32 {
	const char *dli_fname;
	uint32_t    dli_fbase;
	const char *dli_sname;
	uint32_t    dli_saddr;
};

typedef char assert_aii_sz[(sizeof(struct dyld_all_image_infos32) == 176) ? 1 : -1];

__attribute__((section("__DATA,__all_image_info"), used, aligned(8)))
struct dyld_all_image_infos32 g_dyld_all_image_infos = { 0u };

struct dyld_img {
	char name[64];
	uint32_t mh_va;
	uint32_t slide;
	uint32_t nsegs;
	uint32_t seg_va[5];
	uint32_t seg_sz[5];
	uint32_t seg_prot[5];
	uint32_t text_va;
	uint32_t le_va;
	uint32_t le_foff;
	uint32_t rebase_off, rebase_sz;
	uint32_t bind_off, bind_sz;
	uint32_t lazy_off, lazy_sz;
	uint32_t export_off, export_sz;
	uint32_t init_va, init_cnt;
	uint32_t ndep;
	uint8_t dep_idx[8];
	uint8_t is_main;
	uint8_t inited;
};

struct dyld_ctx {
	uint32_t task;
	uint32_t nimgs;
	uint32_t main_entry_va;
	struct dyld_img imgs[8];
};

static struct dyld_ctx g_dyld_ctx;
static struct dyld_image_info32 g_dyld_img_infos[8];
static char g_dyld_img_paths[8][64];
static int g_saved_argc;
static char **g_saved_argv;
static char **g_saved_envp;
static char **g_saved_apple;
static const char g_dyld_self_path[] = "/usr/lib/dyld";
static const char g_dyld_ver_str[] = "dyld-10063.434";

__attribute__((used, noinline))
void dyld_debugger_notification(uint32_t mode, uint32_t count, const struct dyld_image_info32 *info) {
	(void)mode; (void)count; (void)info;
	__asm__ volatile("" ::: "memory");
}

void _dyld_start(void);

static inline int32_t dsys0(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return r0;
}

static inline int32_t dsys1(int32_t num, uint32_t a) {
	register uint32_t r0 __asm__("r0") = a;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t dsys3(int32_t num, uint32_t a, uint32_t b, uint32_t c) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t dsys3e(int32_t num, uint32_t a, uint32_t b, uint32_t c) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12)
		:
		: "r3", "memory", "cc"
	);
	return (int32_t)r0;
}

static inline int32_t dsys4(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t dsys5(int32_t num, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r2 __asm__("r2") = c;
	register uint32_t r3 __asm__("r3") = d;
	register uint32_t r4 __asm__("r4") = e;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline void dyld_icache_inv(uint32_t va, uint32_t len) {
	register uint32_t r0 __asm__("r0") = va;
	register uint32_t r1 __asm__("r1") = len;
	register uint32_t r3 __asm__("r3") = 0u;
	register uint32_t r12 __asm__("r12") = 0x80000000u;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r3), "+r"(r12) :: "r2", "memory", "cc");
}

static __attribute__((noinline)) void dyld_call1(uint32_t fn_va, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r12 __asm__("r12") = fn_va;
	__asm__ volatile(
		"adr lr, 1f; bx r12; 1:"
		: "+r"(r0), "+r"(r12)
		:
		: "r1", "r2", "r3", "r9", "lr", "memory", "cc"
	);
}

static __attribute__((noinline)) int dyld_call4(uint32_t fn_va, int argc, char **argv, char **envp, char **apple) {
	register uint32_t r0 __asm__("r0") = (uint32_t)argc;
	register uint32_t r1 __asm__("r1") = (uint32_t)argv;
	register uint32_t r2 __asm__("r2") = (uint32_t)envp;
	register uint32_t r3 __asm__("r3") = (uint32_t)apple;
	register uint32_t r12 __asm__("r12") = fn_va;
	__asm__ volatile(
		"adr lr, 1f; bx r12; 1:"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12)
		:
		: "r9", "lr", "memory", "cc"
	);
	return (int)r0;
}

static void d_zero(void *dst, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	for (uint32_t i = 0u; i < n; i++) d[i] = 0u;
}

static void d_copy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
}

static int d_streq(const char *a, const char *b) {
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static int d_starts_with(const char *s, const char *pfx) {
	while (*pfx) { if (*s++ != *pfx++) return 0; }
	return 1;
}

static void d_strlcpy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	while (i + 1u < cap && src[i]) { dst[i] = src[i]; i++; }
	dst[i] = 0;
}

static uint32_t d_uleb(const uint8_t **pp, const uint8_t *end) {
	uint32_t res = 0u, shift = 0u;
	const uint8_t *p = *pp;
	while (p < end) {
		uint8_t b = *p++;
		res |= ((uint32_t)(b & 0x7fu)) << shift;
		if ((b & 0x80u) == 0u) break;
		shift += 7u;
	}
	*pp = p;
	return res;
}

static int32_t d_sleb(const uint8_t **pp, const uint8_t *end) {
	uint32_t res = 0u, shift = 0u;
	uint8_t b = 0u;
	const uint8_t *p = *pp;
	while (p < end) {
		b = *p++;
		res |= ((uint32_t)(b & 0x7fu)) << shift;
		shift += 7u;
		if ((b & 0x80u) == 0u) break;
	}
	if (shift < 32u && (b & 0x40u) != 0u) res |= (~0u << shift);
	*pp = p;
	return (int32_t)res;
}

static __attribute__((noinline)) uint32_t dyld_trie_lookup(const struct dyld_img *img, const char *sym) {
	if (img->export_sz == 0u || img->le_va == 0u) return 0u;
	const uint8_t *base = (const uint8_t *)(img->le_va + (img->export_off - img->le_foff));
	const uint8_t *end = base + img->export_sz;
	const uint8_t *node = base;
	const char *s = sym;

	for (uint32_t depth = 0u; depth < 64u && node >= base && node < end; depth++) {
		const uint8_t *p = node;
		uint32_t term_sz = d_uleb(&p, end);
		const uint8_t *children = p + term_sz;
		if (*s == 0) {
			if (term_sz == 0u) return 0u;
			(void)d_uleb(&p, end);
			uint32_t sym_off = d_uleb(&p, end);
			return img->text_va + sym_off;
		}
		if (children >= end) return 0u;
		p = children;
		uint32_t nchild = d_uleb(&p, end);
		int matched = 0;
		for (uint32_t c = 0u; c < nchild && p < end; c++) {
			const char *ts = s;
			int ok = 1;
			while (p < end && *p != 0) {
				if (ok) {
					if (*ts == (char)*p) ts++;
					else ok = 0;
				}
				p++;
			}
			if (p < end) p++;
			uint32_t next_off = d_uleb(&p, end);
			if (ok) {
				s = ts;
				node = base + next_off;
				matched = 1;
				break;
			}
		}
		if (!matched) return 0u;
	}
	return 0u;
}

static __attribute__((noinline)) void dyld_run_rebase(struct dyld_img *img) {
	if (img->rebase_sz == 0u || img->slide == 0u || img->le_va == 0u) return;
	const uint8_t *p = (const uint8_t *)(img->le_va + (img->rebase_off - img->le_foff));
	const uint8_t *end = p + img->rebase_sz;
	uint32_t seg = 0u, off = 0u, rtype = 1u, done = 0u;
	while (p < end && !done) {
		uint8_t op = *p & 0xf0u;
		uint8_t imm = *p & 0x0fu;
		p++;
		if (op == 0x00u) { done = 1u; }
		else if (op == 0x10u) { rtype = imm; }
		else if (op == 0x20u) { seg = imm; off = d_uleb(&p, end); }
		else if (op == 0x30u) { off += d_uleb(&p, end); }
		else if (op == 0x40u) { off += (uint32_t)imm * 4u; }
		else if (op == 0x50u) {
			for (uint32_t k = 0u; k < (uint32_t)imm; k++) {
				if (rtype == 1u && seg < img->nsegs) *(uint32_t *)(img->seg_va[seg] + off) += img->slide;
				off += 4u;
			}
		} else if (op == 0x60u) {
			uint32_t cnt = d_uleb(&p, end);
			for (uint32_t k = 0u; k < cnt; k++) {
				if (rtype == 1u && seg < img->nsegs) *(uint32_t *)(img->seg_va[seg] + off) += img->slide;
				off += 4u;
			}
		} else if (op == 0x70u) {
			if (rtype == 1u && seg < img->nsegs) *(uint32_t *)(img->seg_va[seg] + off) += img->slide;
			off += 4u + d_uleb(&p, end);
		} else if (op == 0x80u) {
			uint32_t cnt = d_uleb(&p, end);
			uint32_t skip = d_uleb(&p, end);
			for (uint32_t k = 0u; k < cnt; k++) {
				if (rtype == 1u && seg < img->nsegs) *(uint32_t *)(img->seg_va[seg] + off) += img->slide;
				off += 4u + skip;
			}
		} else {
			done = 1u;
		}
	}
}

static uint32_t dyld_resolve_ord(const struct dyld_ctx *ctx, const struct dyld_img *img, int32_t ord, const char *sym) {
	if (!sym) return 0u;
	if (ord > 0 && (uint32_t)ord <= img->ndep) {
		return dyld_trie_lookup(&ctx->imgs[img->dep_idx[ord - 1]], sym);
	}
	if (ord == 0) return dyld_trie_lookup(img, sym);
	if (ord == -1) return dyld_trie_lookup(&ctx->imgs[0], sym);
	for (uint32_t i = 0u; i < ctx->nimgs; i++) {
		uint32_t v = dyld_trie_lookup(&ctx->imgs[i], sym);
		if (v != 0u) return v;
	}
	return 0u;
}

static __attribute__((noinline)) int dyld_run_bind(const struct dyld_ctx *ctx, struct dyld_img *img, uint32_t boff, uint32_t bsz, int is_lazy) {
	if (bsz == 0u || img->le_va == 0u) return 0;
	const uint8_t *p = (const uint8_t *)(img->le_va + (boff - img->le_foff));
	const uint8_t *end = p + bsz;
	int32_t ord = 0, addend = 0;
	uint32_t seg = 0u, off = 0u, done = 0u;
	const char *sym = (const char *)0;

	while (p < end && !done) {
		uint8_t op = *p & 0xf0u;
		uint8_t imm = *p & 0x0fu;
		p++;
		if (op == 0x00u) {
			if (!is_lazy) done = 1u;
		} else if (op == 0x10u) {
			ord = (int32_t)imm;
		} else if (op == 0x20u) {
			ord = (int32_t)d_uleb(&p, end);
		} else if (op == 0x30u) {
			ord = (imm == 0u) ? 0 : (int32_t)(int8_t)(0xf0u | imm);
		} else if (op == 0x40u) {
			sym = (const char *)p;
			while (p < end && *p != 0u) p++;
			if (p < end) p++;
		} else if (op == 0x50u) {
		} else if (op == 0x60u) {
			addend = d_sleb(&p, end);
		} else if (op == 0x70u) {
			seg = imm;
			off = d_uleb(&p, end);
		} else if (op == 0x80u) {
			off += d_uleb(&p, end);
		} else if (op == 0x90u) {
			uint32_t v = dyld_resolve_ord(ctx, img, ord, sym);
			if (v == 0u || seg >= img->nsegs) return -1;
			*(uint32_t *)(img->seg_va[seg] + off) = (uint32_t)((int32_t)v + addend);
			off += 4u;
		} else if (op == 0xa0u) {
			uint32_t v = dyld_resolve_ord(ctx, img, ord, sym);
			if (v == 0u || seg >= img->nsegs) return -1;
			*(uint32_t *)(img->seg_va[seg] + off) = (uint32_t)((int32_t)v + addend);
			off += 4u + d_uleb(&p, end);
		} else if (op == 0xb0u) {
			uint32_t v = dyld_resolve_ord(ctx, img, ord, sym);
			if (v == 0u || seg >= img->nsegs) return -1;
			*(uint32_t *)(img->seg_va[seg] + off) = (uint32_t)((int32_t)v + addend);
			off += 4u + (uint32_t)imm * 4u;
		} else if (op == 0xc0u) {
			uint32_t cnt = d_uleb(&p, end);
			uint32_t skip = d_uleb(&p, end);
			uint32_t v = dyld_resolve_ord(ctx, img, ord, sym);
			if (v == 0u || seg >= img->nsegs) return -1;
			for (uint32_t k = 0u; k < cnt; k++) {
				*(uint32_t *)(img->seg_va[seg] + off) = (uint32_t)((int32_t)v + addend);
				off += 4u + skip;
			}
		} else {
			return -2;
		}
	}
	return 0;
}

static __attribute__((noinline)) void dyld_parse_img_cmds(struct dyld_ctx *ctx, struct dyld_img *img) {
	const uint32_t *hdr = (const uint32_t *)img->mh_va;
	uint32_t ncmds = hdr[4];
	uint32_t off = 28u;
	for (uint32_t i = 0u; i < ncmds; i++) {
		const uint32_t *lc = (const uint32_t *)(img->mh_va + off);
		uint32_t cmd = lc[0], cmdsz = lc[1];
		if (cmdsz < 8u) break;
		if (cmd == 1u && img->nsegs < 5u) {
			const char *sn = (const char *)(lc + 2);
			uint32_t s = img->nsegs++;
			img->seg_va[s] = lc[6] + img->slide;
			img->seg_sz[s] = (lc[7] + 4095u) & ~4095u;
			img->seg_prot[s] = lc[11] & 7u;
			if (sn[0] == '_' && sn[2] == 'T') img->text_va = img->seg_va[s];
			if (sn[0] == '_' && sn[2] == 'L') { img->le_va = img->seg_va[s]; img->le_foff = lc[8]; }
			uint32_t nsects = lc[12];
			for (uint32_t k = 0u; k < nsects; k++) {
				const uint32_t *sec = (const uint32_t *)((const uint8_t *)lc + 56u + k * 68u);
				if ((sec[14] & 0xffu) == 9u) {
					img->init_va = sec[8] + img->slide;
					img->init_cnt = sec[9] >> 2;
				}
			}
		} else if (cmd == 0x22u || cmd == 0x80000022u) {
			img->rebase_off = lc[2]; img->rebase_sz = lc[3];
			img->bind_off   = lc[4]; img->bind_sz   = lc[5];
			img->lazy_off   = lc[8]; img->lazy_sz   = lc[9];
			img->export_off = lc[10]; img->export_sz = lc[11];
		} else if (cmd == 0x80000028u && img->is_main) {
			ctx->main_entry_va = img->mh_va + lc[2];
		}
		off += cmdsz;
	}
}

static __attribute__((noinline)) int dyld_load_dylib(struct dyld_ctx *ctx, const char *path) {
	for (uint32_t i = 0u; i < ctx->nimgs; i++) {
		if (d_streq(ctx->imgs[i].name, path)) return (int)i;
	}
	if (ctx->nimgs >= 8u) return -1;

	int fd = dsys3e(5, (uint32_t)path, 0u, 0u);
	if (fd < 0) return -2;
	uint32_t bva = 0u;
	if (dsys4(-10, ctx->task, (uint32_t)&bva, 98304u, 1u) != 0 || bva == 0u) {
		dsys1(6, (uint32_t)fd);
		return -3;
	}
	uint8_t *fbuf = (uint8_t *)bva;
	int flen = 0;
	while (flen < 98304) {
		int nr = dsys3e(3, (uint32_t)fd, (uint32_t)(fbuf + flen), (uint32_t)(98304 - flen));
		if (nr <= 0) break;
		flen += nr;
	}
	dsys1(6, (uint32_t)fd);

	const uint32_t *hdr = (const uint32_t *)fbuf;
	if (flen < 128 || hdr[0] != 0xfeedfaceu || hdr[1] != 12u || hdr[3] != 6u) {
		dsys3(-12, ctx->task, bva, 98304u);
		return -4;
	}
	uint32_t ncmds = hdr[4], off = 28u, min_va = 0xffffffffu, max_va = 0u;
	for (uint32_t i = 0u; i < ncmds && off + 8u <= (uint32_t)flen; i++) {
		const uint32_t *lc = (const uint32_t *)(fbuf + off);
		if (lc[1] < 8u) break;
		if (lc[0] == 1u) {
			uint32_t va = lc[6], sz = (lc[7] + 4095u) & ~4095u;
			if (va < min_va) min_va = va;
			if (va + sz > max_va) max_va = va + sz;
		}
		off += lc[1];
	}
	if (max_va <= min_va) {
		dsys3(-12, ctx->task, bva, 98304u);
		return -5;
	}
	uint32_t span = max_va - min_va, map_va = 0u;
	if (dsys4(-10, ctx->task, (uint32_t)&map_va, span, 1u) != 0 || map_va < 0x4000u) {
		dsys3(-12, ctx->task, bva, 98304u);
		return -6;
	}
	uint32_t slide = map_va - min_va;
	off = 28u;
	for (uint32_t i = 0u; i < ncmds && off + 8u <= (uint32_t)flen; i++) {
		const uint32_t *lc = (const uint32_t *)(fbuf + off);
		if (lc[0] == 1u) {
			uint32_t dst = lc[6] + slide, vmsz = (lc[7] + 4095u) & ~4095u;
			uint32_t foff = lc[8], fsz = lc[9];
			if (foff + fsz > (uint32_t)flen) fsz = (foff < (uint32_t)flen) ? ((uint32_t)flen - foff) : 0u;
			if (fsz > vmsz) fsz = vmsz;
			if (fsz > 0u) d_copy((void *)dst, fbuf + foff, fsz);
		}
		off += lc[1];
	}
	dsys3(-12, ctx->task, bva, 98304u);

	uint32_t idx = ctx->nimgs++;
	struct dyld_img *img = &ctx->imgs[idx];
	d_zero(img, sizeof(*img));
	d_strlcpy(img->name, path, sizeof(img->name));
	img->mh_va = map_va;
	img->slide = slide;
	dyld_parse_img_cmds(ctx, img);
	return (int)idx;
}

static __attribute__((noinline)) void dyld_run_inits(struct dyld_ctx *ctx, uint32_t idx, int argc, char **argv, char **envp, char **apple) {
	struct dyld_img *img = &ctx->imgs[idx];
	if (img->inited != 0u) return;
	img->inited = 1u;
	for (uint32_t k = 0u; k < img->ndep; k++) {
		dyld_run_inits(ctx, img->dep_idx[k], argc, argv, envp, apple);
	}
	img->inited = 2u;
	if (img->init_va != 0u && img->init_cnt > 0u) {
		const uint32_t *fns = (const uint32_t *)img->init_va;
		for (uint32_t m = 0u; m < img->init_cnt; m++) {
			if (fns[m] != 0u) (void)dyld_call4(fns[m], argc, argv, envp, apple);
		}
	}
}

/* #433 Runtime libdyld SPI functions registered into libSystem.B.dylib */
__attribute__((used, noinline))
uint32_t dyld_api_image_count(void) {
	return g_dyld_ctx.nimgs;
}

__attribute__((used, noinline))
uint32_t dyld_api_image_header(uint32_t idx) {
	return (idx < g_dyld_ctx.nimgs) ? g_dyld_ctx.imgs[idx].mh_va : 0u;
}

__attribute__((used, noinline))
const char *dyld_api_image_name(uint32_t idx) {
	return (idx < g_dyld_ctx.nimgs) ? &g_dyld_img_paths[idx][0] : (const char *)0;
}

__attribute__((used, noinline))
uint32_t dyld_api_dlopen(const char *path, int mode) {
	(void)mode;
	if (!path || !path[0]) return 0xfffffffeu;
	for (uint32_t i = 0u; i < g_dyld_ctx.nimgs; i++) {
		if (d_streq(g_dyld_ctx.imgs[i].name, path)) return 0x43300000u | i;
	}
	uint32_t start_idx = g_dyld_ctx.nimgs;
	int root_idx = dyld_load_dylib(&g_dyld_ctx, path);
	if (root_idx < 0) return 0u;

	for (uint32_t idx = start_idx; idx < g_dyld_ctx.nimgs; idx++) {
		const uint32_t *ihdr = (const uint32_t *)g_dyld_ctx.imgs[idx].mh_va;
		uint32_t loff = 28u;
		for (uint32_t k = 0u; k < ihdr[4]; k++) {
			const uint32_t *lc = (const uint32_t *)(g_dyld_ctx.imgs[idx].mh_va + loff);
			if (lc[0] == 0x0cu && g_dyld_ctx.imgs[idx].ndep < 8u) {
				const char *dpath = (const char *)lc + lc[2];
				int didx = dyld_load_dylib(&g_dyld_ctx, dpath);
				if (didx < 0) return 0u;
				g_dyld_ctx.imgs[idx].dep_idx[g_dyld_ctx.imgs[idx].ndep++] = (uint8_t)didx;
			}
			loff += lc[1];
		}
	}

	for (uint32_t i = start_idx; i < g_dyld_ctx.nimgs; i++) {
		dyld_run_rebase(&g_dyld_ctx.imgs[i]);
	}
	for (uint32_t i = start_idx; i < g_dyld_ctx.nimgs; i++) {
		if (dyld_run_bind(&g_dyld_ctx, &g_dyld_ctx.imgs[i], g_dyld_ctx.imgs[i].bind_off, g_dyld_ctx.imgs[i].bind_sz, 0) != 0) return 0u;
		if (dyld_run_bind(&g_dyld_ctx, &g_dyld_ctx.imgs[i], g_dyld_ctx.imgs[i].lazy_off, g_dyld_ctx.imgs[i].lazy_sz, 1) != 0) return 0u;
	}
	__asm__ volatile("dmb sy" ::: "memory");

	for (uint32_t i = start_idx; i < g_dyld_ctx.nimgs; i++) {
		for (uint32_t s = 0u; s < g_dyld_ctx.imgs[i].nsegs; s++) {
			uint32_t prot = g_dyld_ctx.imgs[i].seg_prot[s];
			if (dsys5(-14, g_dyld_ctx.task, g_dyld_ctx.imgs[i].seg_va[s], g_dyld_ctx.imgs[i].seg_sz[s], 0u, prot) != 0) return 0u;
			if ((prot & 4u) != 0u) dyld_icache_inv(g_dyld_ctx.imgs[i].seg_va[s], g_dyld_ctx.imgs[i].seg_sz[s]);
		}
		d_strlcpy(g_dyld_img_paths[i], g_dyld_ctx.imgs[i].name, sizeof(g_dyld_img_paths[i]));
		g_dyld_img_infos[i].imageLoadAddress = g_dyld_ctx.imgs[i].mh_va;
		g_dyld_img_infos[i].imageFilePath = (uint32_t)&g_dyld_img_paths[i][0];
		g_dyld_img_infos[i].imageFileModDate = 0u;
	}

	g_dyld_all_image_infos.infoArrayCount = g_dyld_ctx.nimgs;
	g_dyld_all_image_infos.timestamp++;
	__asm__ volatile("dmb sy" ::: "memory");
	dyld_debugger_notification(0u, g_dyld_ctx.nimgs - start_idx, &g_dyld_img_infos[start_idx]);

	dyld_run_inits(&g_dyld_ctx, (uint32_t)root_idx, g_saved_argc, g_saved_argv, g_saved_envp, g_saved_apple);
	return 0x43300000u | (uint32_t)root_idx;
}

__attribute__((used, noinline))
uint32_t dyld_api_dlsym(uint32_t handle, const char *sym) {
	if (!sym || !sym[0]) return 0u;
	char usym[64];
	if (sym[0] == '_') {
		d_strlcpy(usym, sym, sizeof(usym));
	} else {
		usym[0] = '_';
		d_strlcpy(usym + 1, sym, sizeof(usym) - 1u);
	}
	if ((handle & 0xffff0000u) == 0x43300000u) {
		uint32_t idx = handle & 0xffffu;
		if (idx >= g_dyld_ctx.nimgs) return 0u;
		uint32_t v = dyld_trie_lookup(&g_dyld_ctx.imgs[idx], usym);
		if (v != 0u) return v;
		for (uint32_t k = 0u; k < g_dyld_ctx.imgs[idx].ndep; k++) {
			v = dyld_trie_lookup(&g_dyld_ctx.imgs[g_dyld_ctx.imgs[idx].dep_idx[k]], usym);
			if (v != 0u) return v;
		}
		return 0u;
	}
	for (uint32_t i = 0u; i < g_dyld_ctx.nimgs; i++) {
		uint32_t v = dyld_trie_lookup(&g_dyld_ctx.imgs[i], usym);
		if (v != 0u) return v;
	}
	return 0u;
}

__attribute__((used, noinline))
int dyld_api_dladdr(uint32_t addr, struct xdl_info32 *info) {
	if (!info || addr == 0u) return 0;
	for (uint32_t i = 0u; i < g_dyld_ctx.nimgs; i++) {
		const struct dyld_img *im = &g_dyld_ctx.imgs[i];
		for (uint32_t s = 0u; s < im->nsegs; s++) {
			if (addr >= im->seg_va[s] && addr < im->seg_va[s] + im->seg_sz[s]) {
				info->dli_fname = &g_dyld_img_paths[i][0];
				info->dli_fbase = im->mh_va;
				info->dli_sname = (const char *)0;
				info->dli_saddr = 0u;
				return 1;
			}
		}
	}
	return 0;
}

__attribute__((used, noinline))

__attribute__((used, noinline))
int dyld_api_dlclose(uint32_t handle) {
	if ((handle & 0xffff0000u) != 0x43300000u) return -1;
	uint32_t idx = handle & 0xffffu;
	if (idx < g_dyld_all_image_infos.initialImageCount || idx >= g_dyld_ctx.nimgs) return -2;
	struct dyld_img *im = &g_dyld_ctx.imgs[idx];
	uint32_t min_va = 0xffffffffu, max_va = 0u;
	for (uint32_t s = 0u; s < im->nsegs; s++) {
		if (im->seg_va[s] < min_va) min_va = im->seg_va[s];
		if (im->seg_va[s] + im->seg_sz[s] > max_va) max_va = im->seg_va[s] + im->seg_sz[s];
	}
	dyld_debugger_notification(1u, 1u, &g_dyld_img_infos[idx]);
	if (max_va > min_va) {
		(void)dsys3(-12, g_dyld_ctx.task, min_va, max_va - min_va);
	}
	for (uint32_t j = idx; j + 1u < g_dyld_ctx.nimgs; j++) {
		d_copy(&g_dyld_ctx.imgs[j], &g_dyld_ctx.imgs[j + 1u], sizeof(struct dyld_img));
		d_copy(g_dyld_img_paths[j], g_dyld_img_paths[j + 1u], sizeof(g_dyld_img_paths[0]));
		g_dyld_img_infos[j].imageLoadAddress = g_dyld_ctx.imgs[j].mh_va;
		g_dyld_img_infos[j].imageFilePath = (uint32_t)&g_dyld_img_paths[j][0];
		g_dyld_img_infos[j].imageFileModDate = 0u;
	}
	g_dyld_ctx.nimgs--;
	d_zero(&g_dyld_ctx.imgs[g_dyld_ctx.nimgs], sizeof(struct dyld_img));
	g_dyld_all_image_infos.infoArrayCount = g_dyld_ctx.nimgs;
	g_dyld_all_image_infos.timestamp++;
	__asm__ volatile("dmb sy" ::: "memory");
	return 0;
}

int dyld_bootstrap_c(uint32_t *orig_sp) {
	uint32_t mh_va = orig_sp[0];
	int argc = (int)orig_sp[1];
	char **argv = (char **)&orig_sp[2];
	char **envp = argv + argc + 1;
	char **apple = envp;
	while (*apple) apple++;
	apple++;

	g_saved_argc = argc;
	g_saved_argv = argv;
	g_saved_envp = envp;
	g_saved_apple = apple;

	d_zero(&g_dyld_ctx, sizeof(g_dyld_ctx));
	g_dyld_ctx.task = (uint32_t)dsys0(-28);
	if (g_dyld_ctx.task == 0u || mh_va < 0x1000u) return 0xf0;

	const uint32_t *mhdr = (const uint32_t *)mh_va;
	if (mhdr[0] != 0xfeedfaceu) return 0xf1;
	uint32_t text_vmaddr = 0u, moff = 28u;
	for (uint32_t i = 0u; i < mhdr[4]; i++) {
		const uint32_t *lc = (const uint32_t *)(mh_va + moff);
		if (lc[0] == 1u) {
			const char *sn = (const char *)(lc + 2);
			if (sn[0] == '_' && sn[2] == 'T') { text_vmaddr = lc[6]; break; }
		}
		moff += lc[1];
	}

	const char *main_path = "@main";
	if (apple && apple[0] && d_starts_with(apple[0], "executable_path=")) {
		main_path = apple[0] + 16;
	} else if (argc > 0 && argv[0] && argv[0][0]) {
		main_path = argv[0];
	}

	g_dyld_ctx.nimgs = 1u;
	g_dyld_ctx.imgs[0].mh_va = mh_va;
	g_dyld_ctx.imgs[0].slide = mh_va - text_vmaddr;
	g_dyld_ctx.imgs[0].is_main = 1u;
	d_strlcpy(g_dyld_ctx.imgs[0].name, main_path, sizeof(g_dyld_ctx.imgs[0].name));
	dyld_parse_img_cmds(&g_dyld_ctx, &g_dyld_ctx.imgs[0]);
	if (g_dyld_ctx.main_entry_va == 0u) return 0xf2;

	for (uint32_t idx = 0u; idx < g_dyld_ctx.nimgs; idx++) {
		const uint32_t *ihdr = (const uint32_t *)g_dyld_ctx.imgs[idx].mh_va;
		uint32_t loff = 28u;
		for (uint32_t k = 0u; k < ihdr[4]; k++) {
			const uint32_t *lc = (const uint32_t *)(g_dyld_ctx.imgs[idx].mh_va + loff);
			if (lc[0] == 0x0cu && g_dyld_ctx.imgs[idx].ndep < 8u) {
				const char *dpath = (const char *)lc + lc[2];
				int didx = dyld_load_dylib(&g_dyld_ctx, dpath);
				if (didx < 0) return 0xf3;
				g_dyld_ctx.imgs[idx].dep_idx[g_dyld_ctx.imgs[idx].ndep++] = (uint8_t)didx;
			}
			loff += lc[1];
		}
	}

	for (uint32_t i = 0u; i < g_dyld_ctx.nimgs; i++) {
		dyld_run_rebase(&g_dyld_ctx.imgs[i]);
	}

	for (uint32_t i = 0u; i < g_dyld_ctx.nimgs; i++) {
		if (dyld_run_bind(&g_dyld_ctx, &g_dyld_ctx.imgs[i], g_dyld_ctx.imgs[i].bind_off, g_dyld_ctx.imgs[i].bind_sz, 0) != 0) return 0xf4;
		if (dyld_run_bind(&g_dyld_ctx, &g_dyld_ctx.imgs[i], g_dyld_ctx.imgs[i].lazy_off, g_dyld_ctx.imgs[i].lazy_sz, 1) != 0) return 0xf5;
	}
	__asm__ volatile("dmb sy" ::: "memory");

	for (uint32_t i = 1u; i < g_dyld_ctx.nimgs; i++) {
		for (uint32_t s = 0u; s < g_dyld_ctx.imgs[i].nsegs; s++) {
			uint32_t prot = g_dyld_ctx.imgs[i].seg_prot[s];
			if (dsys5(-14, g_dyld_ctx.task, g_dyld_ctx.imgs[i].seg_va[s], g_dyld_ctx.imgs[i].seg_sz[s], 0u, prot) != 0) return 0xf6;
			if ((prot & 4u) != 0u) dyld_icache_inv(g_dyld_ctx.imgs[i].seg_va[s], g_dyld_ctx.imgs[i].seg_sz[s]);
		}
	}

	uint32_t dyld_mh_va = ((uint32_t)&_dyld_start) & ~4095u;
	for (uint32_t k = 0u; k < 8u && dyld_mh_va >= 0x4000u; k++) {
		const uint32_t *dh = (const uint32_t *)dyld_mh_va;
		if (dh[0] == 0xfeedfaceu && dh[3] == 7u) break;
		dyld_mh_va -= 4096u;
	}
	d_zero(&g_dyld_all_image_infos, sizeof(g_dyld_all_image_infos));
	for (uint32_t i = 0u; i < g_dyld_ctx.nimgs; i++) {
		d_strlcpy(g_dyld_img_paths[i], g_dyld_ctx.imgs[i].name, sizeof(g_dyld_img_paths[i]));
		g_dyld_img_infos[i].imageLoadAddress = g_dyld_ctx.imgs[i].mh_va;
		g_dyld_img_infos[i].imageFilePath = (uint32_t)&g_dyld_img_paths[i][0];
		g_dyld_img_infos[i].imageFileModDate = 0u;
	}
	g_dyld_all_image_infos.version = 17u;
	g_dyld_all_image_infos.infoArrayCount = g_dyld_ctx.nimgs;
	g_dyld_all_image_infos.infoArray = (uint32_t)&g_dyld_img_infos[0];
	g_dyld_all_image_infos.notification = (uint32_t)&dyld_debugger_notification;
	g_dyld_all_image_infos.processDetachedFromSharedRegion = 1u;
	g_dyld_all_image_infos.libSystemInitialized = 0u;
	g_dyld_all_image_infos.dyldImageLoadAddress = dyld_mh_va;
	g_dyld_all_image_infos.dyldVersion = (uint32_t)&g_dyld_ver_str[0];
	g_dyld_all_image_infos.dyldAllImageInfosAddress = (uint32_t)&g_dyld_all_image_infos;
	g_dyld_all_image_infos.initialImageCount = g_dyld_ctx.nimgs;
	g_dyld_all_image_infos.timestamp = 1ull;
	g_dyld_all_image_infos.dyldpath = (uint32_t)&g_dyld_self_path[0];
	__asm__ volatile("dmb sy" ::: "memory");

	/* Register runtime libdyld dispatch vector into libSystem.B.dylib before running constructors! */
	for (uint32_t i = 1u; i < g_dyld_ctx.nimgs; i++) {
		uint32_t bind_fn = dyld_trie_lookup(&g_dyld_ctx.imgs[i], "_xsys_bind_dyld_ops");
		if (bind_fn != 0u) {
			uint32_t ops[7];
			ops[0] = (uint32_t)&dyld_api_dlopen;
			ops[1] = (uint32_t)&dyld_api_dlsym;
			ops[2] = (uint32_t)&dyld_api_dladdr;
			ops[3] = (uint32_t)&dyld_api_image_count;
			ops[4] = (uint32_t)&dyld_api_image_header;
			ops[5] = (uint32_t)&dyld_api_image_name;
			ops[6] = (uint32_t)&dyld_api_dlclose;
			dyld_call1(bind_fn, (uint32_t)ops);
			break;
		}
	}

	dyld_run_inits(&g_dyld_ctx, 0u, argc, argv, envp, apple);

	g_dyld_all_image_infos.libSystemInitialized = 1u;
	g_dyld_all_image_infos.timestamp = 2ull;
	__asm__ volatile("dmb sy" ::: "memory");

	return dyld_call4(g_dyld_ctx.main_entry_va, argc, argv, envp, apple);
}

__attribute__((naked, used)) void _dyld_start(void) {
	__asm__ volatile(
		"mov r0, sp\n\t"
		"bic sp, sp, #7\n\t"
		"bl _dyld_bootstrap_c\n\t"
		"mov r12, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
