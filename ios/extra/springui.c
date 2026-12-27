/*
 * Phase 3B: 3-page Darwin-style ST7789 240x320 RGB565 status UI compositor
 * residing in EXRD /extra/springui (outside the fixed 335-page mockfs).
 *
 * Pages:
 *   0: SoC & Hardware Telemetry (CPU/DRAM/DTB/FAM/CDEV/TSENS/KEY/PMIC/MPM)
 *   1: Darwin 24 Live Tasks (MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2 = 35, 128 B/entry)
 *   2: Storage & VFS (/extra EXRD bootargs, /system ext4 entries & build.prop model)
 *
 * Modes:
 *   --demo        Render pages 0 -> 1 -> 2 -> 0, verifying y=240..255 shadow FNV-1a on each
 *   --page <0-2>  Render a single page and verify shadow FNV-1a
 *   --watch       Poll /dev/input0 and cycle pages on hardware GPIO button edge changes
 */
#include "msh_abi.h"

static struct msm_fb0_user_row g_row;
static struct msm_fb0_draw_text g_txt;
static uint8_t g_shadow_chk[MSM_FB0_SHADOW_ROWS * 480u];
static struct memstat_prio_v2 g_procs[16];
static uint8_t g_dbuf[1024];
static char g_prop[512];
static int g_con_fd = -1;

static void con_puts(const char *s) {
	if (g_con_fd >= 0) m_write_all(g_con_fd, s, m_strlen(s));
}

static uint16_t rgb565(uint32_t r, uint32_t g, uint32_t b) {
	return (uint16_t)(((r & 0x1fu) << 11) | ((g & 0x3fu) << 5) | (b & 0x1fu));
}

static int fb_rect(int fb, uint16_t y0, uint16_t y1, uint16_t color) {
	uint16_t cmd[3] = { y0, y1, color };
	int err = 0;
	int n = sys3_cf(4, (uint32_t)fb, (uint32_t)cmd, sizeof(cmd), &err);
	return (err == 0 && n == (int)sizeof(cmd)) ? 0 : -1;
}

static int fb_text(int fb, uint32_t y0, uint16_t fg, uint16_t bg, const char *line) {
	m_zero(&g_txt, sizeof(g_txt));
	g_txt.y0 = y0;
	g_txt.fg_bg_rgb565 = ((uint32_t)fg << 16) | (uint32_t)bg;
	size_t n = m_strlen(line);
	if (n > 20u) n = 20u;
	m_copy(g_txt.text, line, n);
	int err = 0;
	int rc = sys3_cf(54, (uint32_t)fb, (uint32_t)MSM_IOC_FB0_DRAW_TEXT, (uint32_t)&g_txt, &err);
	return (rc == 0 && err == 0 && g_txt.magic == MSM_FB0_TEXT_MAGIC) ? 0 : -1;
}

static int fb_gradient_strip(int fb, uint32_t y0, uint32_t rows, uint32_t page) {
	for (uint32_t r = 0u; r < rows; r++) {
		m_zero(&g_row, sizeof(g_row));
		g_row.op = 1u;
		g_row.y = y0 + r;
		for (uint32_t x = 0u; x < 240u; x++) {
			uint32_t red, grn, blu;
			if (page == 0u) {
				red = (x * 16u) / 240u;
				grn = 48u - ((x * 28u) / 240u) - (r * 3u);
				blu = 22u + ((x * 9u) / 240u);
			} else if (page == 1u) {
				red = 22u + ((x * 9u) / 240u);
				grn = 28u - ((x * 16u) / 240u) - (r * 2u);
				blu = 12u + ((x * 19u) / 240u);
			} else {
				red = 8u + ((x * 18u) / 240u);
				grn = 54u - ((x * 14u) / 240u) - (r * 3u);
				blu = 12u + ((x * 14u) / 240u);
			}
			uint16_t px = rgb565(red, grn, blu);
			g_row.be_rgb565[x * 2u] = (uint8_t)(px >> 8);
			g_row.be_rgb565[x * 2u + 1u] = (uint8_t)(px & 0xffu);
		}
		int err = 0;
		if (sys3_cf(54, (uint32_t)fb, (uint32_t)MSM_IOC_FB0_USER_ROW, (uint32_t)&g_row, &err) != 0 ||
		    err != 0 || g_row.magic != MSM_FB0_ROW_MAGIC) {
			return -1;
		}
	}
	return 0;
}

static void pad20(char line[21], char *p) {
	char *end = line + 20;
	while (p < end) *p++ = ' ';
	*p = '\0';
}

static int verify_shadow_strip(int fb) {
	uint32_t expected_sfnv = g_txt.shadow_fnv1a;
	if (expected_sfnv == 0u) return -1;
	uint32_t total_nz = 0u;
	for (uint32_t r = 0u; r < MSM_FB0_SHADOW_ROWS; r++) {
		m_zero(&g_row, sizeof(g_row));
		g_row.op = 2u;
		g_row.y = MSM_FB0_SHADOW_Y0 + r;
		int err = 0;
		if (sys3_cf(54, (uint32_t)fb, (uint32_t)MSM_IOC_FB0_USER_ROW, (uint32_t)&g_row, &err) != 0 ||
		    err != 0 || g_row.magic != MSM_FB0_ROW_MAGIC) {
			return -1;
		}
		total_nz += g_row.nonzero_pixels;
		m_copy(g_shadow_chk + r * 480u, g_row.be_rgb565, 480u);
	}
	if (total_nz == 0u) return -1;
	return (m_fnv1a(g_shadow_chk, MSM_FB0_SHADOW_ROWS * 480u) == expected_sfnv) ? 0 : -1;
}

static int count_dir_entries(const char *dir) {
	int err = 0;
	int dfd = sys3_cf(5, (uint32_t)dir, O_RDONLY, 0u, &err);
	if (dfd < 0 || err != 0) return -1;
	uint32_t basep = 0u;
	int n = sys4(196, (uint32_t)dfd, (uint32_t)g_dbuf, sizeof(g_dbuf), (uint32_t)&basep);
	sys1(6, (uint32_t)dfd);
	if (n < 0) return -1;
	int cnt = 0, off = 0;
	while (off + 8 <= n) {
		uint16_t rl = *(const uint16_t *)(g_dbuf + off + 4);
		if (rl < 8u || off + (int)rl > n) break;
		cnt++;
		off += (int)rl;
	}
	return cnt;
}

static int render_page_soc(int fb, const struct msm_input_live_sample *il) {
	uint32_t dram_mb = 0u, cores = 0u, mhz = 0u, mpm = 0u;
	uint32_t dtb_n = 0u, cdevs = 0u, fams = 0u, tsens = 0u;
	(void)m_sysctl_u32("hw.msm8909.dram_hlos_mb", &dram_mb);
	(void)m_sysctl_u32("hw.msm8909.apcs4_cores_healthy", &cores);
	(void)m_sysctl_u32("hw.msm8909.est_cpu_mhz", &mhz);
	(void)m_sysctl_u32("hw.msm8909.mpm_sleep_ticks", &mpm);
	(void)m_sysctl_u32("hw.msm8909.dtb_nodes_bound", &dtb_n);
	(void)m_sysctl_u32("hw.msm8909.hw_cdevs_count", &cdevs);
	(void)m_sysctl_u32("hw.msm8909.drv_families_bound", &fams);
	(void)m_sysctl_u32("hw.msm8909.tsens5_zones_ready", &tsens);

	uint16_t c_bg = rgb565(1u, 3u, 6u), c_hdr = rgb565(2u, 7u, 14u), c_card = rgb565(3u, 6u, 10u);
	uint16_t c_white = rgb565(31u, 63u, 31u), c_cyan = rgb565(6u, 56u, 31u);
	uint16_t c_mint = rgb565(8u, 58u, 20u), c_amber = rgb565(31u, 48u, 6u);
	uint16_t c_foot = rgb565(2u, 16u, 14u);

	if (fb_rect(fb, 0u, 239u, c_bg) != 0) return -1;
	if (fb_text(fb, 0u, c_white, c_hdr, "MSM8909 XNU 375M 4C ") != 0) return -1;
	if (fb_text(fb, 16u, c_cyan, c_hdr, "PAGE 0/3 SOC HW LIVE") != 0) return -1;
	if (fb_gradient_strip(fb, 32u, 4u, 0u) != 0) return -1;

	char line[21]; char *end = line + 20; char *p;
	p = m_put_str(line, end, "CPU "); p = m_put_u32(p, end, cores);
	p = m_put_str(p, end, "C  "); p = m_put_u32(p, end, mhz); p = m_put_str(p, end, " MHZ");
	pad20(line, p); if (fb_text(fb, 42u, c_mint, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "DRAM "); p = m_put_u32(p, end, dram_mb); p = m_put_str(p, end, "M  EXRD /EX");
	pad20(line, p); if (fb_text(fb, 62u, c_white, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "DTB "); p = m_put_u32(p, end, dtb_n);
	p = m_put_str(p, end, "  FAM "); p = m_put_u32(p, end, fams);
	pad20(line, p); if (fb_text(fb, 82u, c_cyan, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "CDEV "); p = m_put_u32(p, end, cdevs);
	p = m_put_str(p, end, "  TSENS "); p = m_put_u32(p, end, tsens);
	pad20(line, p); if (fb_text(fb, 102u, c_white, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "K:"); p = m_fmt_active_keys(p, end, il->gpio_keys_bitmap, il->pon_rt_sts);
	p = m_put_str(line, end, " "); p = m_put_hex_tail(p, end, il->gpio_keys_bitmap, 8);
	pad20(line, p); if (fb_text(fb, 122u, c_amber, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "PON "); p = m_put_hex_tail(p, end, il->pon_rt_sts, 2);
	p = m_put_str(line, end, " MPM "); p = m_put_hex_tail(p, end, il->mpm_32k_ticks ? il->mpm_32k_ticks : mpm, 5);
	pad20(line, p); if (fb_text(fb, 142u, c_white, c_card, line) != 0) return -1;

	if (fb_text(fb, 162u, c_mint, c_card, "MSH UNIX+TCP6 LIVE  ") != 0) return -1;
	if (fb_text(fb, 240u, c_white, c_foot, "SPRINGUI P0 SOC OK  ") != 0) return -1;
	return (dram_mb == 375u && cores == 4u && dtb_n == 325u) ? 0 : -1;
}

static int render_page_d24(int fb) {
	int cnt = m_memstat_list_v2(g_procs, 16u);
	if (cnt < 1) return -1;

	uint16_t c_bg = rgb565(3u, 2u, 6u), c_hdr = rgb565(8u, 4u, 14u), c_card = rgb565(5u, 4u, 9u);
	uint16_t c_white = rgb565(31u, 63u, 31u), c_mag = rgb565(28u, 36u, 31u);
	uint16_t c_mint = rgb565(8u, 58u, 20u), c_foot = rgb565(12u, 6u, 16u);

	if (fb_rect(fb, 0u, 239u, c_bg) != 0) return -1;
	if (fb_text(fb, 0u, c_white, c_hdr, "DARWIN 24 JETSAM V2 ") != 0) return -1;
	if (fb_text(fb, 16u, c_mag, c_hdr, "PAGE 1/3 CMD35 128B ") != 0) return -1;
	if (fb_gradient_strip(fb, 32u, 4u, 1u) != 0) return -1;

	char line[21]; char *end = line + 20; char *p;
	p = m_put_str(line, end, "LIVE PROCS "); p = m_put_u32(p, end, (uint32_t)cnt);
	p = m_put_str(p, end, "  SZ 128");
	pad20(line, p); if (fb_text(fb, 42u, c_mint, c_card, line) != 0) return -1;

	int show = (cnt < 6) ? cnt : 6;
	for (int i = 0; i < show; i++) {
		p = m_put_str(line, end, "P"); p = m_put_i32(p, end, g_procs[i].pid);
		p = m_put_str(p, end, " PR"); p = m_put_i32(p, end, g_procs[i].priority);
		p = m_put_str(p, end, " L"); p = m_put_i32(p, end, g_procs[i].limit);
		p = m_put_str(p, end, " S"); p = m_put_hex_tail(p, end, g_procs[i].state, 2);
		pad20(line, p);
		if (fb_text(fb, 62u + (uint32_t)(i * 20), (i == 0) ? c_mag : c_white, c_card, line) != 0) return -1;
	}
	int mt_ok = 0;
	for (int i = 0; i < cnt; i++) {
		if (g_procs[i].priority_start_mtime != 0ull) mt_ok = 1;
	}
	uint32_t kc[18];
	m_zero(kc, sizeof(kc));
	int k37_ok = (m_memstat_kill_counts(100, kc, 0u) == 0);
	p = m_put_str(line, end, "D24 MT="); p = m_put_str(p, end, mt_ok ? "OK" : "NO");
	p = m_put_str(line, end, " K37="); p = m_put_str(p, end, k37_ok ? "OK" : "NO");
	pad20(line, p); if (fb_text(fb, 182u, (mt_ok && k37_ok) ? c_mint : c_mag, c_card, line) != 0) return -1;
	if (fb_text(fb, 240u, c_white, c_foot, "SPRINGUI P1 D24 OK  ") != 0) return -1;
	return (mt_ok && k37_ok) ? 0 : -1;
}

static int render_page_vfs(int fb) {
	int ex_cnt = count_dir_entries("/extra");
	int sys_cnt = count_dir_entries("/system");
	if (ex_cnt < 2 || sys_cnt < 1) return -1;

	char ba[256], ex_pa[24], ex_sz[24], model[24];
	ba[0] = '\0'; ex_pa[0] = '\0'; ex_sz[0] = '\0'; model[0] = '\0';
	if (m_sysctl_str("kern.bootargs", ba, sizeof(ba), (uint32_t *)0) != 0) return -1;
	(void)m_extract_kv_token(ba, "exrd_pa=", ex_pa, sizeof(ex_pa));
	(void)m_extract_kv_token(ba, "exrd_sz=", ex_sz, sizeof(ex_sz));

	int err = 0;
	int pfd = sys3_cf(5, (uint32_t)"/system/build.prop", O_RDONLY, 0u, &err);
	if (pfd >= 0 && err == 0) {
		int pn = sys3_cf(3, (uint32_t)pfd, (uint32_t)g_prop, sizeof(g_prop) - 1u, &err);
		sys1(6, (uint32_t)pfd);
		if (pn > 0 && err == 0) {
			g_prop[pn] = '\0';
			(void)m_extract_kv_token(g_prop, "ro.product.model=", model, sizeof(model));
		}
	}

	uint16_t c_bg = rgb565(1u, 5u, 3u), c_hdr = rgb565(2u, 11u, 7u), c_card = rgb565(2u, 8u, 5u);
	uint16_t c_white = rgb565(31u, 63u, 31u), c_lime = rgb565(14u, 62u, 16u);
	uint16_t c_cyan = rgb565(6u, 56u, 31u), c_foot = rgb565(2u, 16u, 10u);

	if (fb_rect(fb, 0u, 239u, c_bg) != 0) return -1;
	if (fb_text(fb, 0u, c_white, c_hdr, "STORAGE EXRD + EXT4 ") != 0) return -1;
	if (fb_text(fb, 16u, c_lime, c_hdr, "PAGE 2/3 VFS MOUNTS ") != 0) return -1;
	if (fb_gradient_strip(fb, 32u, 4u, 2u) != 0) return -1;

	char line[21]; char *end = line + 20; char *p;
	p = m_put_str(line, end, "EXPA "); p = m_put_str(p, end, ex_pa[0] ? ex_pa : "NONE");
	pad20(line, p); if (fb_text(fb, 42u, c_cyan, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "EXSZ "); p = m_put_str(p, end, ex_sz[0] ? ex_sz : "0");
	pad20(line, p); if (fb_text(fb, 62u, c_white, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "/EXTRA ITEMS "); p = m_put_u32(p, end, (uint32_t)ex_cnt);
	pad20(line, p); if (fb_text(fb, 82u, c_lime, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "/SYSTEM ITEMS "); p = m_put_u32(p, end, (uint32_t)sys_cnt);
	pad20(line, p); if (fb_text(fb, 102u, c_white, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "MD0 335PG FIXED RO  ");
	pad20(line, p); if (fb_text(fb, 122u, c_cyan, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "MOD "); p = m_put_str(p, end, model[0] ? model : "MSM8909");
	pad20(line, p); if (fb_text(fb, 142u, c_lime, c_card, line) != 0) return -1;

	if (fb_text(fb, 240u, c_white, c_foot, "SPRINGUI P2 VFS OK  ") != 0) return -1;
	return 0;
}

static int render_page(int fb, uint32_t page, const struct msm_input_live_sample *il, int verify_shadow) {
	int rc;
	if (page == 0u) rc = render_page_soc(fb, il);
	else if (page == 1u) rc = render_page_d24(fb);
	else rc = render_page_vfs(fb);
	if (rc != 0) return -1;
	return verify_shadow ? verify_shadow_strip(fb) : 0;
}

int c_main(int argc, char **argv) {
	int err = 0;
	g_con_fd = sys3_cf(5, (uint32_t)"/dev/console", O_RDWR, 0u, &err);
	int rc = 0x78;

	int fb = sys3_cf(5, (uint32_t)"/dev/fb0", O_RDWR, 0u, &err);
	int ifd = sys3_cf(5, (uint32_t)"/dev/input0", O_RDONLY, 0u, &err);
	if (fb < 0 || ifd < 0) { rc = 0x79; goto done; }

	char fbinfo[48];
	m_zero(fbinfo, sizeof(fbinfo));
	int fn = sys3_cf(3, (uint32_t)fb, (uint32_t)fbinfo, sizeof(fbinfo) - 1u, &err);
	if (err != 0 || fn < 20 || !m_contains(fbinfo, (uint32_t)fn, "240x320")) { rc = 0x7a; goto done; }

	struct msm_input_live_sample s0, s1;
	if (m_input_live_sample(ifd, &s0) != 0 || m_input_live_sample(ifd, &s1) != 0 ||
	    (s0.cntpct_lo == s1.cntpct_lo && s0.sample_seq == s1.sample_seq)) {
		rc = 0x7b;
		goto done;
	}

	if (argc >= 2 && m_streq(argv[1], "--watch")) {
		uint32_t page = 0u;
		uint32_t last_sig = s1.gpio_keys_bitmap ^ (s1.pon_rt_sts << 10);
		if (render_page(fb, page, &s1, 0) != 0) { rc = 0x7c; goto done; }
		for (uint32_t iter = 0u; iter < 60u; iter++) {
			struct msm_input_live_sample sk;
			if (m_input_live_sample(ifd, &sk) == 0) {
				uint32_t sig = sk.gpio_keys_bitmap ^ (sk.pon_rt_sts << 10);
				if (sig != last_sig) {
					last_sig = sig;
					page = (page + 1u) % 3u;
					(void)render_page(fb, page, &sk, 0);
				}
			}
		}
		con_puts("SPRINGUI_WATCH_OK!");
	} else if (argc >= 3 && m_streq(argv[1], "--page")) {
		uint32_t page = m_parse_u32(argv[2], 0u) % 3u;
		if (render_page(fb, page, &s1, 1) != 0) { rc = 0x7d; goto done; }
		con_puts("SPRINGUI_FB0_OK!");
	} else {
		/* --demo: render & shadow-verify all 3 pages (0 -> 1 -> 2 -> 0) */
		if (render_page(fb, 0u, &s1, 1) != 0 ||
		    render_page(fb, 1u, &s1, 1) != 0 ||
		    render_page(fb, 2u, &s1, 1) != 0 ||
		    render_page(fb, 0u, &s1, 1) != 0) {
			rc = 0x7d;
			goto done;
		}
		con_puts("SPRINGUI_3PAGE_OK!");
		con_puts("SPRINGUI_FB0_OK!");
	}

done:
	if (ifd >= 0) sys1(6, (uint32_t)ifd);
	if (fb >= 0) sys1(6, (uint32_t)fb);
	if (g_con_fd >= 0) sys1(6, (uint32_t)g_con_fd);
	return rc;
}

__attribute__((naked, used)) void _start(void) {
	__asm__ volatile(
		"ldr r0, [sp, #0]\n\t"
		"add r1, sp, #4\n\t"
		"bic sp, sp, #7\n\t"
		"bl _c_main\n\t"
		"mov r12, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
