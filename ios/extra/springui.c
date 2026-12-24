/*
 * Phase 3: Standalone Darwin-style ST7789 240x320 RGB565 status UI compositor
 * residing in EXRD /extra/springui (outside the fixed 335-page mockfs).
 *
 * Uses only verified kernel interfaces:
 *   - /dev/fb0 read(), write(), MSM_IOC_FB0_USER_ROW (op 0/1/2), MSM_IOC_FB0_DRAW_TEXT
 *   - /dev/input0 read() ("KINP" TLMM GPIO + PM8909 + CNTPCT)
 *   - hw.msm8909.* read-only sysctls (kern_mib.c)
 */
#include "msh_abi.h"

static struct msm_fb0_user_row g_row;
static struct msm_fb0_draw_text g_txt;
static uint8_t g_shadow_chk[MSM_FB0_SHADOW_ROWS * 480u];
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

static int fb_gradient_strip(int fb, uint32_t y0, uint32_t rows) {
	for (uint32_t r = 0u; r < rows; r++) {
		m_zero(&g_row, sizeof(g_row));
		g_row.op = 1u;
		g_row.y = y0 + r;
		for (uint32_t x = 0u; x < 240u; x++) {
			uint32_t red = (x * 16u) / 240u;
			uint32_t grn = 48u - ((x * 28u) / 240u) - (r * 3u);
			uint32_t blu = 22u + ((x * 9u) / 240u);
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

static void fmt_card_kv(char out[21], const char *label, uint32_t val, const char *suffix) {
	char *p = out;
	char *end = out + 20;
	p = m_put_str(p, end, label);
	p = m_put_u32(p, end, val);
	p = m_put_str(p, end, suffix);
	while (p < end) *p++ = ' ';
	*p = '\0';
}

static int render_dashboard(int fb, const uint32_t inp[4], int verify_shadow) {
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

	uint16_t c_bg      = rgb565(1u, 3u, 6u);
	uint16_t c_hdr     = rgb565(2u, 7u, 14u);
	uint16_t c_card    = rgb565(3u, 6u, 10u);
	uint16_t c_white   = rgb565(31u, 63u, 31u);
	uint16_t c_cyan    = rgb565(6u, 56u, 31u);
	uint16_t c_mint    = rgb565(8u, 58u, 20u);
	uint16_t c_amber   = rgb565(31u, 48u, 6u);
	uint16_t c_foot_bg = rgb565(2u, 16u, 14u);

	if (fb_rect(fb, 0u, 239u, c_bg) != 0) return -1;
	if (fb_text(fb, 0u, c_white, c_hdr, "MSM8909 XNU 375M 4C ") != 0) return -1;
	if (fb_text(fb, 16u, c_cyan, c_hdr, "DARWIN 23.5 D24 ABI ") != 0) return -1;
	if (fb_gradient_strip(fb, 32u, 4u) != 0) return -1;

	char line[21];
	char *p;
	char *end = line + 20;

	p = m_put_str(line, end, "CPU ");
	p = m_put_u32(p, end, cores);
	p = m_put_str(p, end, "C  ");
	p = m_put_u32(p, end, mhz);
	p = m_put_str(p, end, " MHZ");
	while (p < end) *p++ = ' ';
	*p = '\0';
	if (fb_text(fb, 42u, c_mint, c_card, line) != 0) return -1;

	fmt_card_kv(line, "DRAM ", dram_mb, "M  EXRD /EX");
	if (fb_text(fb, 62u, c_white, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "DTB ");
	p = m_put_u32(p, end, dtb_n);
	p = m_put_str(p, end, "  FAM ");
	p = m_put_u32(p, end, fams);
	while (p < end) *p++ = ' ';
	*p = '\0';
	if (fb_text(fb, 82u, c_cyan, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "CDEV ");
	p = m_put_u32(p, end, cdevs);
	p = m_put_str(p, end, "  TSENS ");
	p = m_put_u32(p, end, tsens);
	while (p < end) *p++ = ' ';
	*p = '\0';
	if (fb_text(fb, 102u, c_white, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "KEY ");
	p = m_put_hex32(p, end, inp[1]);
	p = m_put_str(p, end, " T");
	p = m_put_hex_tail(p, end, inp[3], 6);
	while (p < end) *p++ = ' ';
	*p = '\0';
	if (fb_text(fb, 122u, c_amber, c_card, line) != 0) return -1;

	p = m_put_str(line, end, "PMIC ");
	p = m_put_hex_tail(p, end, inp[2], 4);
	p = m_put_str(p, end, " MPM ");
	p = m_put_hex_tail(p, end, mpm, 5);
	while (p < end) *p++ = ' ';
	*p = '\0';
	if (fb_text(fb, 142u, c_white, c_card, line) != 0) return -1;

	if (fb_text(fb, 162u, c_mint, c_card, "MSH SOCK + FB0 LIVE ") != 0) return -1;
	if (fb_text(fb, 240u, c_white, c_foot_bg, "SPRINGUI 240X320 OK ") != 0) return -1;

	if (verify_shadow) {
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
		if (m_fnv1a(g_shadow_chk, MSM_FB0_SHADOW_ROWS * 480u) != expected_sfnv) return -1;
	}
	return (dram_mb == 375u && cores == 4u && dtb_n == 325u) ? 0 : -1;
}

static int sample_input(int ifd, uint32_t out[4]) {
	int err = 0;
	int n = sys3_cf(3, (uint32_t)ifd, (uint32_t)out, 16u, &err);
	return (err == 0 && n == 16 && out[0] == MSM_INPUT_MAGIC) ? 0 : -1;
}

int c_main(int argc, char **argv) {
	int err = 0;
	g_con_fd = sys3_cf(5, (uint32_t)"/dev/console", O_RDWR, 0u, &err);
	int rc = 0x78;

	int fb = sys3_cf(5, (uint32_t)"/dev/fb0", O_RDWR, 0u, &err);
	int ifd = sys3_cf(5, (uint32_t)"/dev/input0", O_RDONLY, 0u, &err);
	if (fb < 0 || ifd < 0) {
		rc = 0x79;
		goto done;
	}

	char fbinfo[48];
	m_zero(fbinfo, sizeof(fbinfo));
	int fn = sys3_cf(3, (uint32_t)fb, (uint32_t)fbinfo, sizeof(fbinfo) - 1u, &err);
	if (err != 0 || fn < 20 || !m_contains(fbinfo, (uint32_t)fn, "240x320")) {
		rc = 0x7a;
		goto done;
	}

	uint32_t p0[4] = { 0u, 0u, 0u, 0u };
	uint32_t p1[4] = { 0u, 0u, 0u, 0u };
	if (sample_input(ifd, p0) != 0 || sample_input(ifd, p1) != 0 || p0[3] == p1[3]) {
		rc = 0x7b;
		goto done;
	}

	if (argc >= 2 && m_streq(argv[1], "--watch")) {
		uint32_t last_keys = p1[1];
		if (render_dashboard(fb, p1, 0) != 0) {
			rc = 0x7c;
			goto done;
		}
		for (uint32_t iter = 0u; iter < 60u; iter++) {
			uint32_t pk[4];
			if (sample_input(ifd, pk) == 0 && pk[1] != last_keys) {
				last_keys = pk[1];
				(void)render_dashboard(fb, pk, 0);
			}
		}
		con_puts("SPRINGUI_WATCH_OK!");
	} else {
		if (render_dashboard(fb, p1, 1) != 0) {
			rc = 0x7d;
			goto done;
		}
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
