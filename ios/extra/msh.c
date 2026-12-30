/*
 * Phase 3B: Interactive /extra/msh shell living in the independent EXRD container.
 *
 * Modes:
 *   /extra/msh --smoke          Self-check + AF_UNIX & TCP6 [::1] IPC shell tests + 3-page /extra/springui
 *   /extra/msh --serve [path]   Interactive AF_UNIX stream shell server (default /tmp/msh.sock)
 *   /extra/msh --tcp6 [port]    Interactive AF_INET6 [::1] TCP shell server (default 12388)
 *   /extra/msh -c "<cmd>"       Run one built-in command to stdout
 *   /extra/msh                  Interactive line shell on stdin/stdout
 *
 * Built-in commands (0-blx pure-C dispatcher):
 *   help, uname, id, ls [dir], cat <path>, sysctl <name>, bootargs, ps, d24, input, fb0, ui [0|1|2], quit
 */
#include "msh_abi.h"

static int g_con_fd = -1;
static char g_out[1024];
static char g_line[256];
static char g_cat[512];
static uint8_t g_dbuf[2048];
static struct memstat_prio_v2 g_procs[16];

static void con_puts(const char *s) {
	if (g_con_fd >= 0) m_write_all(g_con_fd, s, m_strlen(s));
}

static int run_springui(const char *page_arg) {
	int32_t ic = 0;
	int pid = sys_fork_pair(&ic);
	if (ic) {
		if (page_arg) {
			char *av[4] = { "/extra/springui", "--page", (char *)(uint32_t)page_arg, (char *)0 };
			char *ev[1] = { (char *)0 };
			sys3(59, (uint32_t)"/extra/springui", (uint32_t)av, (uint32_t)ev);
		} else {
			char *av[3] = { "/extra/springui", "--demo", (char *)0 };
			char *ev[1] = { (char *)0 };
			sys3(59, (uint32_t)"/extra/springui", (uint32_t)av, (uint32_t)ev);
		}
		sys1(1, 0xdf);
	}
	if (pid <= 0) return -1;
	int st = 0;
	sys4(7, (uint32_t)pid, (uint32_t)&st, 0u, 0u);
	return (st >> 8) & 0xff;
}

static int cmd_ls(int out_fd, const char *dir) {
	int err = 0;
	int dfd = sys3_cf(5, (uint32_t)dir, O_RDONLY, 0u, &err);
	if (dfd < 0 || err != 0) { m_write_all(out_fd, "ERR ls\n", 7u); return -1; }
	uint32_t basep = 0u;
	int n = sys4(196, (uint32_t)dfd, (uint32_t)g_dbuf, sizeof(g_dbuf), (uint32_t)&basep);
	sys1(6, (uint32_t)dfd);
	if (n <= 0) { m_write_all(out_fd, "\n", 1u); return 0; }
	char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
	int off = 0;
	while (off + 8 <= n && p < end) {
		uint16_t reclen = *(const uint16_t *)(g_dbuf + off + 4);
		uint8_t namlen = g_dbuf[off + 7];
		if (reclen < 8u || off + (int)reclen > n || off + 8 + (int)namlen > n) break;
		if (p != g_out && p < end) *p++ = ' ';
		for (uint8_t k = 0u; k < namlen && p < end; k++) *p++ = (char)g_dbuf[off + 8 + k];
		off += (int)reclen;
	}
	*p++ = '\n';
	m_write_all(out_fd, g_out, (size_t)(p - g_out));
	return 0;
}

static int cmd_cat(int out_fd, const char *path) {
	int err = 0;
	int fd = sys3_cf(5, (uint32_t)path, O_RDONLY, 0u, &err);
	if (fd < 0 || err != 0) { m_write_all(out_fd, "ERR cat\n", 8u); return -1; }
	int rn = sys3_cf(3, (uint32_t)fd, (uint32_t)g_cat, sizeof(g_cat) - 1u, &err);
	sys1(6, (uint32_t)fd);
	if (rn > 0 && err == 0) {
		m_write_all(out_fd, g_cat, (size_t)rn);
		if (g_cat[rn - 1] != '\n') m_write_all(out_fd, "\n", 1u);
		return 0;
	}
	m_write_all(out_fd, "\n", 1u);
	return 0;
}

static int cmd_ps(int out_fd) {
	int cnt = m_memstat_list_v2(g_procs, 16u);
	if (cnt < 1) { m_write_all(out_fd, "ERR ps\n", 7u); return -1; }
	char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
	p = m_put_str(p, end, "n="); p = m_put_u32(p, end, (uint32_t)cnt);
	for (int i = 0; i < cnt && p + 24 < end; i++) {
		p = m_put_str(p, end, " pid="); p = m_put_i32(p, end, g_procs[i].pid);
		p = m_put_str(p, end, ":pr="); p = m_put_i32(p, end, g_procs[i].priority);
		p = m_put_str(p, end, ":lim="); p = m_put_i32(p, end, g_procs[i].limit);
	}
	*p++ = '\n';
	m_write_all(out_fd, g_out, (size_t)(p - g_out));
	return 0;
}

static int cmd_d24(int out_fd) {
	int cnt = m_memstat_list_v2(g_procs, 16u);
	int mt_ok = 0;
	for (int i = 0; i < cnt; i++) {
		if (g_procs[i].priority_start_mtime != 0ull) { mt_ok = 1; break; }
	}
	uint32_t kc[18];
	int k37_ok = (m_memstat_kill_counts(0, kc, 0u) == 0 && m_memstat_kill_counts(100, kc, 0u) == 0);
	uint32_t dram_mb = 0u, cores = 0u;
	(void)m_sysctl_u32("hw.msm8909.dram_hlos_mb", &dram_mb);
	(void)m_sysctl_u32("hw.msm8909.apcs4_cores_healthy", &cores);
	char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
	p = m_put_str(p, end, (cnt >= 1) ? "CMD35=OK" : "CMD35=ERR");
	p = m_put_str(p, end, mt_ok ? " MTIME=OK" : " MTIME=ZERO");
	p = m_put_str(p, end, k37_ok ? " CMD37=OK" : " CMD37=ERR");
	p = m_put_str(p, end, " procs="); p = m_put_i32(p, end, cnt);
	p = m_put_str(p, end, " dram="); p = m_put_u32(p, end, dram_mb);
	p = m_put_str(p, end, "M cpus="); p = m_put_u32(p, end, cores);
	*p++ = '\n';
	m_write_all(out_fd, g_out, (size_t)(p - g_out));
	return (cnt >= 1 && mt_ok && k37_ok) ? 0 : -1;
}

static int cmd_kills(int out_fd) {
	uint32_t kc0[18], kc100[18];
	if (m_memstat_kill_counts(0, kc0, 0u) != 0 || m_memstat_kill_counts(100, kc100, 0u) != 0) {
		m_write_all(out_fd, "ERR kills\n", 10u);
		return -1;
	}
	uint32_t sum0 = 0u, sum100 = 0u;
	for (uint32_t i = 0u; i < 18u; i++) { sum0 += kc0[i]; sum100 += kc100[i]; }
	char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
	p = m_put_str(p, end, "CMD37=OK p0="); p = m_put_u32(p, end, sum0);
	p = m_put_str(p, end, " p100="); p = m_put_u32(p, end, sum100);
	p = m_put_str(p, end, " idle="); p = m_put_u32(p, end, kc0[9]);
	*p++ = '\n';
	m_write_all(out_fd, g_out, (size_t)(p - g_out));
	return 0;
}

static int dispatch_line(int out_fd, char *line, int *want_quit) {
	while (*line == ' ' || *line == '\t') line++;
	size_t len = m_strlen(line);
	while (len > 0u && (line[len - 1u] == '\n' || line[len - 1u] == '\r' || line[len - 1u] == ' ')) {
		line[--len] = '\0';
	}
	if (len == 0u) return 0;

	char *arg = (char *)0;
	for (size_t i = 0u; i < len; i++) {
		if (line[i] == ' ' || line[i] == '\t') {
			line[i] = '\0';
			arg = line + i + 1u;
			while (*arg == ' ' || *arg == '\t') arg++;
			if (*arg == '\0') arg = (char *)0;
			break;
		}
	}

	if (m_streq(line, "help")) {
		static const char msg[] = "help uname id ls cat sysctl bootargs ps d24 kills zprint run64 input fb0 ui quit\n";
		m_write_all(out_fd, msg, sizeof(msg) - 1u);
		return 0;
	}
	if (m_streq(line, "uname")) {
		char rel[64]; rel[0] = '\0';
		(void)m_sysctl_str("kern.osrelease", rel, sizeof(rel), (uint32_t *)0);
		char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
		p = m_put_str(p, end, "Darwin MSM8909 armv7k ");
		p = m_put_str(p, end, rel[0] ? rel : "unknown");
		*p++ = '\n';
		m_write_all(out_fd, g_out, (size_t)(p - g_out));
		return 0;
	}
	if (m_streq(line, "id")) {
		char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
		p = m_put_str(p, end, "pid="); p = m_put_u32(p, end, (uint32_t)sys0(20));
		p = m_put_str(p, end, " uid="); p = m_put_u32(p, end, (uint32_t)sys0(24));
		p = m_put_str(p, end, " gid="); p = m_put_u32(p, end, (uint32_t)sys0(47));
		*p++ = '\n';
		m_write_all(out_fd, g_out, (size_t)(p - g_out));
		return 0;
	}
	if (m_streq(line, "ls")) return cmd_ls(out_fd, arg ? arg : "/extra");
	if (m_streq(line, "cat")) {
		if (!arg) { m_write_all(out_fd, "ERR usage\n", 10u); return -1; }
		return cmd_cat(out_fd, arg);
	}
	if (m_streq(line, "bootargs")) {
		char ba[256];
		if (m_sysctl_str("kern.bootargs", ba, sizeof(ba), (uint32_t *)0) != 0) {
			m_write_all(out_fd, "ERR sysctl\n", 11u); return -1;
		}
		m_write_all(out_fd, ba, m_strlen(ba));
		m_write_all(out_fd, "\n", 1u);
		return 0;
	}
	if (m_streq(line, "sysctl")) {
		if (!arg) { m_write_all(out_fd, "ERR usage\n", 10u); return -1; }
		uint32_t v = 0u;
		if (m_sysctl_u32(arg, &v) == 0) {
			char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
			p = m_put_str(p, end, arg); p = m_put_str(p, end, "="); p = m_put_u32(p, end, v); *p++ = '\n';
			m_write_all(out_fd, g_out, (size_t)(p - g_out));
			return 0;
		}
		if (m_sysctl_str(arg, g_cat, sizeof(g_cat), (uint32_t *)0) == 0) {
			m_write_all(out_fd, g_cat, m_strlen(g_cat));
			m_write_all(out_fd, "\n", 1u);
			return 0;
		}
		m_write_all(out_fd, "ERR sysctl\n", 11u);
		return -1;
	}
	if (m_streq(line, "ps")) return cmd_ps(out_fd);
	if (m_streq(line, "d24")) return cmd_d24(out_fd);
	if (m_streq(line, "kills")) return cmd_kills(out_fd);
	if (m_streq(line, "zprint")) {
		struct jetsam_zprint_meminfo zmi;
		if (m_memstat_zprint_meminfo(&zmi) != 0) {
			m_write_all(out_fd, "ERR zprint\n", 11u);
			return -1;
		}
		char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
		p = m_put_str(p, end, "ZPRINT zones="); p = m_put_u32(p, end, (uint32_t)zmi.zone);
		p = m_put_str(p, end, " wired="); p = m_put_u32(p, end, (uint32_t)(zmi.size / 1024ull));
		p = m_put_str(p, end, "K top="); p = m_put_str(p, end, zmi.name);
		*p++ = '\n';
		m_write_all(out_fd, g_out, (size_t)(p - g_out));
		return 0;
	}
	if (m_streq(line, "run64")) {
		const char *target = arg ? arg : "/extra/ios18_hello64";
		int32_t ic64 = 0;
		int p64 = sys_fork_pair(&ic64);
		if (ic64) {
			char *av64[2] = { (char *)(uint32_t)target, (char *)0 };
			char *ev64[1] = { (char *)0 };
			sys3(59, (uint32_t)target, (uint32_t)av64, (uint32_t)ev64);
			sys1(1, 0xfe);
		}
		int st64 = 0;
		if (p64 > 0) sys4(7, (uint32_t)p64, (uint32_t)&st64, 0u, 0u);
		uint32_t code = (uint32_t)((st64 >> 8) & 0xff);
		char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
		p = m_put_str(p, end, "RUN64_RC="); p = m_put_hex_tail(p, end, code, 2); *p++ = '\n';
		m_write_all(out_fd, g_out, (size_t)(p - g_out));
		return (code == 0x18u) ? 0 : -1;
	}
	if (m_streq(line, "input")) {
		int err = 0;
		int ifd = sys3_cf(5, (uint32_t)"/dev/input0", O_RDONLY, 0u, &err);
		struct msm_input_live_sample il;
		if (ifd < 0 || m_input_live_sample(ifd, &il) != 0) {
			if (ifd >= 0) sys1(6, (uint32_t)ifd);
			m_write_all(out_fd, "ERR input0\n", 11u); return -1;
		}
		sys1(6, (uint32_t)ifd);
		char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
		p = m_put_str(p, end, "KINP keys=0x"); p = m_put_hex32(p, end, il.gpio_keys_bitmap);
		p = m_put_str(p, end, " pon=0x"); p = m_put_hex_tail(p, end, il.pon_rt_sts, 2);
		p = m_put_str(p, end, " ["); p = m_fmt_active_keys(p, end, il.gpio_keys_bitmap, il.pon_rt_sts);
		p = m_put_str(p, end, "] cnt=0x"); p = m_put_hex32(p, end, il.cntpct_lo);
		*p++ = '\n';
		m_write_all(out_fd, g_out, (size_t)(p - g_out));
		return 0;
	}
	if (m_streq(line, "fb0")) {
		int err = 0;
		int ffd = sys3_cf(5, (uint32_t)"/dev/fb0", O_RDONLY, 0u, &err);
		if (ffd < 0) { m_write_all(out_fd, "ERR fb0\n", 8u); return -1; }
		int rn = sys3_cf(3, (uint32_t)ffd, (uint32_t)g_cat, 64u, &err);
		sys1(6, (uint32_t)ffd);
		if (rn > 0 && err == 0) {
			m_write_all(out_fd, g_cat, (size_t)rn);
			if (g_cat[rn - 1] != '\n') m_write_all(out_fd, "\n", 1u);
			return 0;
		}
		m_write_all(out_fd, "ERR fb0\n", 8u);
		return -1;
	}
	if (m_streq(line, "ui")) {
		int uirc = run_springui(arg);
		char *p = g_out, *end = g_out + sizeof(g_out) - 2u;
		p = m_put_str(p, end, "UI_OK="); p = m_put_hex_tail(p, end, (uint32_t)(uirc & 0xff), 2); *p++ = '\n';
		m_write_all(out_fd, g_out, (size_t)(p - g_out));
		return (uirc == 0x78) ? 0 : -1;
	}
	if (m_streq(line, "quit") || m_streq(line, "exit")) {
		m_write_all(out_fd, "BYE\n", 4u);
		if (want_quit) *want_quit = 1;
		return 0;
	}
	m_write_all(out_fd, "ERR unknown\n", 12u);
	return -1;
}

static int serve_fd(int in_fd, int out_fd, int show_prompt) {
	int want_quit = 0;
	while (!want_quit) {
		if (show_prompt) m_write_all(out_fd, "msh> ", 5u);
		size_t pos = 0u;
		while (pos + 1u < sizeof(g_line)) {
			char ch = 0; int err = 0;
			int rn = sys3_cf(3, (uint32_t)in_fd, (uint32_t)&ch, 1u, &err);
			if (rn <= 0 || err != 0) { if (pos == 0u) return 0; break; }
			g_line[pos++] = ch;
			if (ch == '\n') break;
		}
		g_line[pos] = '\0';
		(void)dispatch_line(out_fd, g_line, &want_quit);
	}
	return 0;
}

static int run_unix_server(const char *sock_path, int single_client) {
	struct sockaddr_un32 sa;
	m_fill_sun(&sa, sock_path);
	(void)sys1(10, (uint32_t)sock_path);
	int err = 0;
	int lfd = sys3_cf(97, AF_UNIX, SOCK_STREAM, 0u, &err);
	if (lfd < 0 || err != 0) return -1;
	if (sys3_cf(104, (uint32_t)lfd, (uint32_t)&sa, sa.sun_len, &err) != 0 || err != 0 ||
	    sys2_cf(106, (uint32_t)lfd, 2u, &err) != 0 || err != 0) {
		sys1(6, (uint32_t)lfd); (void)sys1(10, (uint32_t)sock_path); return -1;
	}
	do {
		int cfd = sys3_cf(30, (uint32_t)lfd, 0u, 0u, &err);
		if (cfd < 0 || err != 0) break;
		(void)serve_fd(cfd, cfd, 0);
		sys1(6, (uint32_t)cfd);
	} while (!single_client);
	sys1(6, (uint32_t)lfd);
	(void)sys1(10, (uint32_t)sock_path);
	return 0;
}

static int run_tcp6_server(uint16_t port, int single_client) {
	if (m_attach_in6_lo0() != 0) return -1;
	int err = 0, one = 1;
	int lfd = sys3_cf(97, AF_INET6, SOCK_STREAM, 0u, &err);
	if (lfd < 0 || err != 0) return -1;
	(void)sys5_cf(105, (uint32_t)lfd, SOL_SOCKET, SO_REUSEADDR, (uint32_t)&one, 4u, &err);
	struct sockaddr_in6_32 sa6;
	m_fill_sin6_loopback(&sa6, port);
	if (sys3_cf(104, (uint32_t)lfd, (uint32_t)&sa6, sizeof(sa6), &err) != 0 || err != 0 ||
	    sys2_cf(106, (uint32_t)lfd, 2u, &err) != 0 || err != 0) {
		sys1(6, (uint32_t)lfd); return -1;
	}
	do {
		int cfd = sys3_cf(30, (uint32_t)lfd, 0u, 0u, &err);
		if (cfd < 0 || err != 0) break;
		(void)serve_fd(cfd, cfd, 0);
		sys1(6, (uint32_t)cfd);
	} while (!single_client);
	sys1(6, (uint32_t)lfd);
	return 0;
}

static int ipc_expect_cmd(int cfd, const char *cmd, const char *want) {
	m_write_all(cfd, cmd, m_strlen(cmd));
	size_t total = 0u;
	char buf[1024];
	int done = 0;
	while (total + 1u < sizeof(buf)) {
		int err = 0;
		int rn = sys3_cf(3, (uint32_t)cfd, (uint32_t)(buf + total), (uint32_t)(sizeof(buf) - 1u - total), &err);
		if (rn <= 0 || err != 0) { done = 1; break; }
		total += (size_t)rn;
		if (buf[total - 1u] == '\n') { done = 1; break; }
	}
	while (!done) {
		char ch = 0; int err = 0;
		int rn = sys3_cf(3, (uint32_t)cfd, (uint32_t)&ch, 1u, &err);
		if (rn <= 0 || err != 0 || ch == '\n') break;
	}
	buf[total] = '\0';
	return m_contains(buf, (uint32_t)total, want);
}

static int check_extra_dir(void) {
	int err = 0;
	int dfd = sys3_cf(5, (uint32_t)"/extra", O_RDONLY, 0u, &err);
	if (dfd < 0 || err != 0) return 0;
	uint32_t basep = 0u;
	int saw_msh = 0, saw_ui = 0, n;
	while ((n = sys4(196, (uint32_t)dfd, (uint32_t)g_dbuf, sizeof(g_dbuf), (uint32_t)&basep)) > 0) {
		int off = 0;
		while (off + 8 <= n) {
			uint16_t reclen = *(const uint16_t *)(g_dbuf + off + 4);
			uint8_t namlen = g_dbuf[off + 7];
			if (reclen < 8u || off + (int)reclen > n) break;
			if (namlen == 3u && g_dbuf[off + 8] == 'm' && g_dbuf[off + 9] == 's' && g_dbuf[off + 10] == 'h') saw_msh = 1;
			else if (namlen == 8u && m_contains((const char *)(g_dbuf + off + 8), 8u, "springui")) saw_ui = 1;
			off += (int)reclen;
		}
	}
	sys1(6, (uint32_t)dfd);
	return saw_msh && saw_ui;
}

static int check_extra_read(void) {
	int err = 0;
	int fd = sys3_cf(5, (uint32_t)"/extra/msh", O_RDONLY, 0u, &err);
	if (fd < 0 || err != 0) return 0;
	uint32_t hdr[2] = { 0u, 0u };
	int rn = sys3(3, (uint32_t)fd, (uint32_t)hdr, sizeof(hdr));
	sys1(6, (uint32_t)fd);
	return (rn == (int)sizeof(hdr) && hdr[0] == 0xfeedfaceu);
}

static int run_tcp6_smoke(void) {
	if (m_attach_in6_lo0() != 0) return -1;
	int err = 0, one = 1;
	int lfd = sys3_cf(97, AF_INET6, SOCK_STREAM, 0u, &err);
	if (lfd < 0 || err != 0) return -1;
	(void)sys5_cf(105, (uint32_t)lfd, SOL_SOCKET, SO_REUSEADDR, (uint32_t)&one, 4u, &err);
	struct sockaddr_in6_32 sa6;
	m_fill_sin6_loopback(&sa6, (uint16_t)MSH_TCP6_PORT_DEF);
	if (sys3_cf(104, (uint32_t)lfd, (uint32_t)&sa6, sizeof(sa6), &err) != 0 || err != 0 ||
	    sys2_cf(106, (uint32_t)lfd, 2u, &err) != 0 || err != 0) {
		sys1(6, (uint32_t)lfd); return -1;
	}
	int32_t ic = 0;
	int cpid = sys_fork_pair(&ic);
	if (ic) {
		sys1(6, (uint32_t)lfd);
		int cfd = sys3_cf(97, AF_INET6, SOCK_STREAM, 0u, &err);
		if (cfd < 0 || sys3_cf(98, (uint32_t)cfd, (uint32_t)&sa6, sizeof(sa6), &err) != 0 || err != 0) {
			sys1(1, 0x92);
		}
		int ok = 1;
		ok &= ipc_expect_cmd(cfd, "d24\n", "CMD35=OK");
		ok &= ipc_expect_cmd(cfd, "ps\n", "pid=");
		ok &= ipc_expect_cmd(cfd, "quit\n", "BYE");
		sys1(6, (uint32_t)cfd);
		sys1(1, ok ? 0x5b : 0x93);
	}
	if (cpid <= 0) { sys1(6, (uint32_t)lfd); return -1; }
	int afd = sys3_cf(30, (uint32_t)lfd, 0u, 0u, &err);
	if (afd >= 0 && err == 0) { (void)serve_fd(afd, afd, 0); sys1(6, (uint32_t)afd); }
	sys1(6, (uint32_t)lfd);
	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	return (((st >> 8) & 0xff) == 0x5b) ? 0 : -1;
}

static volatile uint32_t g_msh_magic = 0x4d534833u; /* "MSH3" in __DATA */
static volatile uint32_t g_msh_counter = 0u;        /* zero-init in __bss */

static int run_smoke(void) {
	if (g_msh_magic != 0x4d534833u || g_msh_counter != 0u) return 0x70;
	g_msh_counter = 1u;

	int ok_dir = check_extra_dir();
	int ok_rd = check_extra_read();
	char ba[256];
	int ok_ba = (m_sysctl_str("kern.bootargs", ba, sizeof(ba), (uint32_t *)0) == 0 &&
	             m_contains(ba, (uint32_t)m_strlen(ba), "exrd_pa=") &&
	             m_contains(ba, (uint32_t)m_strlen(ba), "exrd_sz="));
	int ro_err = 0, ul_err = 0;
	int ro_fd = sys3_cf(5, (uint32_t)"/extra/ro_probe", O_CREAT | O_RDWR | O_TRUNC, 0644u, &ro_err);
	if (ro_fd >= 0) sys1(6, (uint32_t)ro_fd);
	int ul_rc = sys1_cf(10, (uint32_t)"/extra/msh", &ul_err);
	int ok_ro = (ro_fd < 0 && (ro_err == 2 || ro_err == 30) && ul_rc < 0 && ul_err == 30);
	if (!(ok_dir && ok_rd && ok_ba && ok_ro && sys0(20) > 0 && g_msh_counter == 1u)) {
		return 0x71 + (ok_dir ? 0 : 1) + (ok_rd ? 0 : 2) + (ok_ba ? 0 : 4) + (ok_ro ? 0 : 8);
	}
	con_puts("EXRD_EXTRA_MSH_OK!");

	/* AF_UNIX interactive shell IPC test driving 3-page /extra/springui --demo */
	struct sockaddr_un32 sa;
	m_fill_sun(&sa, MSH_SOCK_DEFAULT);
	(void)sys1(10, (uint32_t)MSH_SOCK_DEFAULT);
	int err = 0;
	int lfd = sys3_cf(97, AF_UNIX, SOCK_STREAM, 0u, &err);
	if (lfd < 0 || err != 0) return 0x81;
	if (sys3_cf(104, (uint32_t)lfd, (uint32_t)&sa, sa.sun_len, &err) != 0 || err != 0 ||
	    sys2_cf(106, (uint32_t)lfd, 2u, &err) != 0 || err != 0) {
		sys1(6, (uint32_t)lfd); (void)sys1(10, (uint32_t)MSH_SOCK_DEFAULT); return 0x82;
	}
	int32_t is_child = 0;
	int cpid = sys_fork_pair(&is_child);
	if (is_child) {
		sys1(6, (uint32_t)lfd);
		int cfd = sys3_cf(97, AF_UNIX, SOCK_STREAM, 0u, &err);
		if (cfd < 0 || sys3_cf(98, (uint32_t)cfd, (uint32_t)&sa, sa.sun_len, &err) != 0 || err != 0) sys1(1, 0x90);
		int ok = 1;
		ok &= ipc_expect_cmd(cfd, "uname\n", "Darwin");
		ok &= ipc_expect_cmd(cfd, "ls /extra\n", "springui");
		ok &= ipc_expect_cmd(cfd, "sysctl hw.msm8909.dram_hlos_mb\n", "375");
		ok &= ipc_expect_cmd(cfd, "ps\n", "pid=");
		ok &= ipc_expect_cmd(cfd, "d24\n", "MTIME=OK");
		ok &= ipc_expect_cmd(cfd, "kills\n", "CMD37=OK");
		ok &= ipc_expect_cmd(cfd, "zprint\n", "ZPRINT zones=");
		ok &= ipc_expect_cmd(cfd, "run64 /extra/ios18_hello64\n", "RUN64_RC=18");
		ok &= ipc_expect_cmd(cfd, "run64 /extra/ios18_dyn64\n", "RUN64_RC=18");
		ok &= ipc_expect_cmd(cfd, "input\n", "pon=");
		ok &= ipc_expect_cmd(cfd, "fb0\n", "240x320");
		ok &= ipc_expect_cmd(cfd, "ui\n", "UI_OK=78");
		ok &= ipc_expect_cmd(cfd, "quit\n", "BYE");
		sys1(6, (uint32_t)cfd);
		sys1(1, ok ? 0x5a : 0x91);
	}
	if (cpid <= 0) { sys1(6, (uint32_t)lfd); (void)sys1(10, (uint32_t)MSH_SOCK_DEFAULT); return 0x83; }
	int afd = sys3_cf(30, (uint32_t)lfd, 0u, 0u, &err);
	if (afd >= 0 && err == 0) { (void)serve_fd(afd, afd, 0); sys1(6, (uint32_t)afd); }
	sys1(6, (uint32_t)lfd);
	(void)sys1(10, (uint32_t)MSH_SOCK_DEFAULT);
	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x5a) return 0x84;
	con_puts("MSH_IPC_SHELL_OK!");

	/* Dual-stack AF_INET6 [::1]:12388 TCP6 interactive shell loopback proof */
	if (run_tcp6_smoke() != 0) return 0x85;
	con_puts("MSH_TCP6_SHELL_OK!");
	return 0x77;
}

int c_main(int argc, char **argv) {
	int err = 0;
	g_con_fd = sys3_cf(5, (uint32_t)"/dev/console", O_RDWR, 0u, &err);
	int rc = 0;

	if (argc >= 2 && m_streq(argv[1], "--smoke")) {
		rc = run_smoke();
	} else if (argc >= 2 && m_streq(argv[1], "--serve")) {
		rc = (run_unix_server((argc >= 3) ? argv[2] : MSH_SOCK_DEFAULT, 0) == 0) ? 0 : 1;
	} else if (argc >= 2 && m_streq(argv[1], "--tcp6")) {
		uint16_t port = (uint16_t)((argc >= 3) ? m_parse_u32(argv[2], MSH_TCP6_PORT_DEF) : MSH_TCP6_PORT_DEF);
		rc = (run_tcp6_server(port, 0) == 0) ? 0 : 1;
	} else if (argc >= 3 && m_streq(argv[1], "-c")) {
		m_zero(g_line, sizeof(g_line));
		size_t n = m_strlen(argv[2]);
		if (n >= sizeof(g_line)) n = sizeof(g_line) - 1u;
		m_copy(g_line, argv[2], n);
		rc = (dispatch_line(1, g_line, (int *)0) == 0) ? 0 : 1;
	} else {
		rc = serve_fd(0, 1, 1);
	}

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
