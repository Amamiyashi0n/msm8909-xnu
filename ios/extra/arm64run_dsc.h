#ifndef ARM64RUN_DSC_H
#define ARM64RUN_DSC_H

/*
 * Real Apple dyld_v1  arm64e shared cache parser & zero-copy image resolver.
 * Maps the cache header page at SHARED_REGION_BASE_ARM64 (0x180000000) and
 * resolves system dylibs directly out of the contiguous cache payload.
 */
#define A64_DSC_BASE    0x0000000180000000ull
#define A64_DSC_MAX_SZ  (3072u * 1024u)
#define A64_DSC_MAX_IMG 16u

struct a64_dsc_entry {
	uint64_t cache_va;
	uint32_t file_off;
	uint32_t file_sz;
	char     install_name[96];
	char     canon_path[64];
};

struct a64_dsc_ctx {
	uint32_t loaded;
	uint32_t total_sz;
	uint32_t n_images;
	uint64_t region_start;
	uint64_t region_size;
	const uint8_t *buf;
	struct a64_dsc_entry imgs[A64_DSC_MAX_IMG];
};

static inline int a64_dsc_magic_ok(const uint8_t *p) {
	static const char m[16] = "dyld_v1  arm64e";
	for (int i = 0; i < 16; i++) if ((char)p[i] != m[i]) return 0;
	return 1;
}

static inline int a64_dsc_parse(struct a64_dsc_ctx *dsc, const uint8_t *buf, uint32_t sz) {
	a64_zero(dsc, sizeof(*dsc));
	if (!buf || sz < 0x1000u || sz > A64_DSC_MAX_SZ) return -1;
	if (!a64_dsc_magic_ok(buf)) return -2;
	uint32_t map_off = a64_ld32(buf + 0x10), map_cnt = a64_ld32(buf + 0x14);
	uint32_t img_off = a64_ld32(buf + 0x1d8), img_cnt = a64_ld32(buf + 0x1dc);
	uint64_t reg_start = a64_ld64(buf + 0x1c0), reg_sz = a64_ld64(buf + 0x1c8);
	if (map_cnt == 0u || map_cnt > 16u || map_off + map_cnt * 32u > 0x1000u) return -3;
	if (img_cnt == 0u || img_cnt > A64_DSC_MAX_IMG || img_off + img_cnt * 32u > 0x1000u) return -4;
	if (reg_start != A64_DSC_BASE || reg_sz < 0x1000u || reg_sz > 0x01000000ull) return -5;

	dsc->buf = buf;
	dsc->total_sz = sz;
	dsc->region_start = reg_start;
	dsc->region_size = reg_sz;
	dsc->n_images = img_cnt;

	for (uint32_t i = 0u; i < img_cnt; i++) {
		const uint8_t *ie = buf + img_off + i * 32u;
		uint64_t addr = a64_ld64(ie + 0);
		uint64_t isz  = a64_ld64(ie + 8);  /* modTime slot: exact file size */
		uint64_t foff = a64_ld64(ie + 16); /* inode slot: exact file offset */
		uint32_t poff = a64_ld32(ie + 24);
		if (addr < reg_start || addr - reg_start >= reg_sz) return -6;
		if (isz < 32ull || foff >= (uint64_t)sz || isz > (uint64_t)sz - foff) return -7;
		if (poff >= 0x1000u) return -8;
		dsc->imgs[i].cache_va = addr;
		dsc->imgs[i].file_off = (uint32_t)foff;
		dsc->imgs[i].file_sz  = (uint32_t)isz;
		a64_strcpy_n(dsc->imgs[i].install_name, (const char *)(buf + poff), sizeof(dsc->imgs[i].install_name));
		const char *canon = a64_canon_sys_dylib(dsc->imgs[i].install_name);
		if (canon) a64_strcpy_n(dsc->imgs[i].canon_path, canon, sizeof(dsc->imgs[i].canon_path));
	}
	dsc->loaded = 1u;
	return 0;
}

static inline const struct a64_dsc_entry *a64_dsc_find(const struct a64_dsc_ctx *dsc, const char *install_name) {
	if (!dsc || !dsc->loaded || !install_name) return (const struct a64_dsc_entry *)0;
	const char *canon = a64_canon_sys_dylib(install_name);
	for (uint32_t i = 0u; i < dsc->n_images; i++) {
		const struct a64_dsc_entry *e = &dsc->imgs[i];
		if (a64_streq(e->install_name, install_name)) return e;
		if (canon && e->canon_path[0] && a64_streq(e->canon_path, canon)) return e;
		if (e->canon_path[0] && a64_streq(e->canon_path, install_name)) return e;
	}
	return (const struct a64_dsc_entry *)0;
}

#endif /* ARM64RUN_DSC_H */
