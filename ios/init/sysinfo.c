/*
 * #413 + #423: Independent 32-bit armv7k Apple Mach-O Daemon & Utility (/bin/sysinfo)
 * Modes:
 *   --live : Cross-binary sysctl + PM8909 check (#413)
 *   --netd : Cross-process event-driven TCP HTTP/Telemetry Daemon + Client (#423):
 *            setsockopt/getsockopt (SO_REUSEADDR + TCP_NODELAY) + kqueue/kevent(EVFILT_READ)
 *            + fork() client/server over 127.0.0.1:12380 + getsockname/getpeername
 *            + shutdown(SHUT_WR) half-close FIN/EOF + live TSENS/PM8909 HTTP/1.0 200 RPC!
 */
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef unsigned int size_t;

static volatile uint32_t g_sysinfo_tag = 0x53595349u; /* "SYSI" in writable .data */
static volatile uint32_t g_sysinfo_runs = 0u;         /* zero-init .bss */

struct kevent32 {
	uint32_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int32_t  data;
	uint32_t udata;
};

static inline int32_t sys0(int32_t num) {
	register int32_t r0 __asm__("r0") = 0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return r0;
}
static inline int32_t sys1(int32_t num, uint32_t a0) {
	register uint32_t r0 __asm__("r0") = a0;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r12) :: "r1", "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys2(int32_t num, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys3(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys4(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys5(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys6(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t sys3e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
	return (int32_t)r0;
}

struct pollfd32 { int32_t fd; int16_t events; int16_t revents; };
struct timeval32 { int32_t tv_sec; int32_t tv_usec; };

static inline int32_t sys_fork_pair(int32_t *is_child) {
	register uint32_t r0 __asm__("r0") = 0;
	register uint32_t r1 __asm__("r1") = 0;
	register int32_t r12 __asm__("r12") = 2;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r12) : "memory", "cc");
	*is_child = (int32_t)r1;
	return (int32_t)r0;
}

void *memset(void *dst, int c, size_t n) {
	uint8_t *p = (uint8_t *)dst;
	while (n--) { *p++ = (uint8_t)c; __asm__ volatile("" ::: "memory"); }
	return dst;
}
void *memcpy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst; const uint8_t *s = (const uint8_t *)src;
	while (n--) { *d++ = *s++; __asm__ volatile("" ::: "memory"); }
	return dst;
}

static int streq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }
static uint32_t slen(const char *s) { uint32_t n = 0; while (s[n]) n++; return n; }
static void cputs(const char *s) { sys3(4, 0u, (uint32_t)s, slen(s)); }
static char *fmt_u32(char *p, uint32_t v) {
	char t[12]; int n = 0;
	if (v == 0) { *p++ = '0'; return p; }
	while (v) { t[n++] = (char)('0' + (v % 10u)); v /= 10u; }
	while (n > 0) *p++ = t[--n];
	return p;
}
static char *fmt_s(char *p, const char *s) { while (*s) *p++ = *s++; return p; }

static __attribute__((noinline)) int run_netd(void) {
	int ls = sys3(97, 2, 1, 0); /* AF_INET, SOCK_STREAM */
	if (ls < 0) return 0xe1;
	int one = 1, optv = 0; uint32_t optl = 4;
	/* Test SOL_SOCKET/SO_REUSEADDR (0xffff/0x0004) + IPPROTO_TCP/TCP_NODELAY (6/1) + getsockopt */
	if (sys5(105, (uint32_t)ls, 0xffffu, 0x0004u, (uint32_t)&one, 4u) != 0) return 0xe2;
	if (sys5(105, (uint32_t)ls, 6u, 1u, (uint32_t)&one, 4u) != 0) return 0xe3;
	if (sys5(118, (uint32_t)ls, 0xffffu, 0x0004u, (uint32_t)&optv, (uint32_t)&optl) != 0 || optv == 0) return 0xe4;

	uint8_t sa[16]; for (int i = 0; i < 16; i++) sa[i] = 0;
	sa[0] = 16; sa[1] = 2; sa[2] = 0x30; sa[3] = 0x5c; /* port 12380 */
	sa[4] = 127; sa[7] = 1;
	if (sys3(104, (uint32_t)ls, (uint32_t)sa, 16u) != 0) return 0xe5;
	if (sys2(106, (uint32_t)ls, 4u) != 0) return 0xe6;

	int kq = sys0(362); /* SYS_kqueue */
	if (kq < 0) return 0xe7;
	struct kevent32 ev_in, ev_out;
	ev_in.ident = (uint32_t)ls; ev_in.filter = -1; /* EVFILT_READ */
	ev_in.flags = 0x0005u; /* EV_ADD | EV_ENABLE */
	ev_in.fflags = 0; ev_in.data = 0; ev_in.udata = 0x1238u;
	if (sys6(363, (uint32_t)kq, (uint32_t)&ev_in, 1u, 0, 0, 0) < 0) return 0xe8;

	int32_t is_child = 0;
	int cpid = sys_fork_pair(&is_child);
	if (is_child) {
		/* Independent Client Process: connect -> getsockname/getpeername -> GET /hw -> shutdown(SHUT_WR) -> read HTTP 200 until EOF */
		sys1(6, (uint32_t)kq);
		sys1(6, (uint32_t)ls);
		int cs = sys3(97, 2, 1, 0);
		if (cs < 0) return 0xc1;
		sys5(105, (uint32_t)cs, 6u, 1u, (uint32_t)&one, 4u); /* TCP_NODELAY */
		if (sys3(98, (uint32_t)cs, (uint32_t)sa, 16u) != 0) return 0xc2;

		uint8_t lsa[16], psa[16]; for (int i = 0; i < 16; i++) { lsa[i] = 0; psa[i] = 0; }
		uint32_t llen = 16u, plen = 16u;
		if (sys3(32, (uint32_t)cs, (uint32_t)lsa, (uint32_t)&llen) != 0) return 0xc3; /* getsockname */
		if (sys3(31, (uint32_t)cs, (uint32_t)psa, (uint32_t)&plen) != 0) return 0xc4; /* getpeername */
		uint16_t cport = ((uint16_t)lsa[2] << 8) | lsa[3];
		uint16_t pport = ((uint16_t)psa[2] << 8) | psa[3];
		if (lsa[4] != 127 || psa[4] != 127 || pport != 12380u || cport == 0u || cport == 12380u) return 0xc5;

		const char req[] = "GET /telemetry\n";
		if (sys3(4, (uint32_t)cs, (uint32_t)req, 15u) != 15) return 0xc6;
		/* Half-close write end: sends TCP FIN -> server observes EOF=0 while still sending response! */
		if (sys2(134, (uint32_t)cs, 1u /* SHUT_WR */) != 0) return 0xc7;

		char rbuf[96]; int tot = 0;
		while (tot < 90) {
			int n = sys3(3, (uint32_t)cs, (uint32_t)(rbuf + tot), (uint32_t)(90 - tot));
			if (n <= 0) break;
			tot += n;
		}
		rbuf[tot] = 0;
		sys1(6, (uint32_t)cs);
		if (tot >= 20 && rbuf[0] == 'H' && rbuf[9] == '2' && rbuf[tot - 1] == '!') {
			return 0x33;
		}
		return 0xc8;
	}

	/* Server Daemon Process: wait in kevent(EVFILT_READ) on listening socket! */
	uint32_t ts[2] = { 5u, 0u };
	ev_out.ident = 0; ev_out.filter = 0;
	int nev = sys6(363, (uint32_t)kq, 0, 0, (uint32_t)&ev_out, 1u, (uint32_t)ts);
	if (nev != 1 || ev_out.ident != (uint32_t)ls || ev_out.filter != -1) return 0xe9;

	uint8_t peer[16]; for (int i = 0; i < 16; i++) peer[i] = 0;
	uint32_t peerlen = 16u;
	int as = sys3(30, (uint32_t)ls, (uint32_t)peer, (uint32_t)&peerlen);
	if (as < 0 || peer[4] != 127) return 0xea;

	/* Register accepted stream socket in kqueue(EVFILT_READ) and wait for request */
	ev_in.ident = (uint32_t)as; ev_in.filter = -1; ev_in.flags = 0x0005u;
	ev_in.fflags = 0; ev_in.data = 0; ev_in.udata = 0x5678u;
	if (sys6(363, (uint32_t)kq, (uint32_t)&ev_in, 1u, 0, 0, 0) < 0) return 0xeb;
	ev_out.ident = 0;
	nev = sys6(363, (uint32_t)kq, 0, 0, (uint32_t)&ev_out, 1u, (uint32_t)ts);
	if (nev != 1 || ev_out.ident != (uint32_t)as) return 0xec;

	char qbuf[32]; int qtot = 0, saw_eof = 0;
	for (int iter = 0; iter < 8; iter++) {
		int rn = sys3(3, (uint32_t)as, (uint32_t)(qbuf + qtot), (uint32_t)(30 - qtot));
		if (rn == 0) { saw_eof = 1; break; }
		if (rn < 0) break;
		qtot += rn;
	}
	if (qtot != 15 || !saw_eof || qbuf[0] != 'G' || qbuf[5] != 't') return 0xed;

	/* Read live MSM8909 hardware telemetry (NCPU + TSENS + PM8909) */
	int mib[2] = { 6, 3 }, ncpu = 0; uint32_t mlen = 4;
	sys6(202, (uint32_t)mib, 2u, (uint32_t)&ncpu, (uint32_t)&mlen, 0, 0);
	uint32_t therm[6] = {0,0,0,0,0,0}, pmic[4] = {0,0,0,0};
	int tfd = sys3(5, (uint32_t)"/dev/thermal0", 0, 0);
	if (tfd >= 0) { sys3(3, (uint32_t)tfd, (uint32_t)therm, 24u); sys1(6, (uint32_t)tfd); }
	int pfd = sys3(5, (uint32_t)"/dev/pmic0", 0, 0);
	if (pfd >= 0) { sys3(3, (uint32_t)pfd, (uint32_t)pmic, 16u); sys1(6, (uint32_t)pfd); }
	if (ncpu != 4 || therm[0] != 0x4d524854u || pmic[0] != 0x39384d50u) return 0xee;

	char resp[80];
	char *p = fmt_s(resp, "HTTP/1.0 200 OK\nCPU=");
	p = fmt_u32(p, (uint32_t)ncpu);
	p = fmt_s(p, " TSENS0=");
	p = fmt_u32(p, therm[1] & 0x3ffu);
	p = fmt_s(p, " OK!");
	*p = 0;
	uint32_t rlen = (uint32_t)(p - resp);
	if (sys3(4, (uint32_t)as, (uint32_t)resp, rlen) != (int32_t)rlen) return 0xef;

	sys1(6, (uint32_t)as);
	sys1(6, (uint32_t)ls);
	sys1(6, (uint32_t)kq);

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0, 0);
	if (((cst >> 8) & 0xff) != 0x33) return 0xf0;

	char logb[64];
	char *lp = fmt_s(logb, "NETD_HTTP200_TSENS=");
	lp = fmt_u32(lp, therm[1] & 0x3ffu);
	lp = fmt_s(lp, "_OK!");
	*lp = 0;
	cputs(logb);
	return 0x66;
}

static __attribute__((noinline)) int run_mux6(void) {
	/* Part A: Non-blocking O_NONBLOCK multi-client async TCP + select() + poll() + kqueue(EVFILT_WRITE) */
	int ls = sys3e(97, 2, 1, 0);
	if (ls < 0) return 0xa0;
	int one = 1;
	sys5(105, (uint32_t)ls, 0xffffu, 0x0004u, (uint32_t)&one, 4u);
	sys5(105, (uint32_t)ls, 6u, 0x01u, (uint32_t)&one, 4u);
	uint8_t sa4[16];
	for (int i = 0; i < 16; i++) sa4[i] = 0;
	sa4[0] = 16; sa4[1] = 2; sa4[2] = 0x30; sa4[3] = 0x5d; /* port 12381 */
	sa4[4] = 127; sa4[7] = 1;
	if (sys3e(104, (uint32_t)ls, (uint32_t)sa4, 16u) != 0) return 0xa1;
	if (sys3e(106, (uint32_t)ls, 4u, 0u) != 0) return 0xa2;
	int fl = sys3e(92, (uint32_t)ls, 3u, 0u);
	if (fl < 0 || sys3e(92, (uint32_t)ls, 4u, (uint32_t)(fl | 0x0004)) < 0) return 0xa3;
	/* Verify non-blocking accept on empty queue immediately returns -EAGAIN (-35) */
	if (sys3e(30, (uint32_t)ls, 0u, 0u) != -35) return 0xa4;

	int32_t is_child = 0;
	int cpid = sys_fork_pair(&is_child);
	if (cpid < 0) return 0xa5;
	if (is_child) {
		sys1(6, (uint32_t)ls);
		int kq = sys0(362);
		if (kq < 0) return 0xb0;
		int cs[2];
		struct kevent32 chg[2];
		for (int i = 0; i < 2; i++) {
			cs[i] = sys3e(97, 2, 1, 0);
			if (cs[i] < 0) return 0xb1;
			int cfl = sys3e(92, (uint32_t)cs[i], 3u, 0u);
			sys3e(92, (uint32_t)cs[i], 4u, (uint32_t)(cfl | 0x0004));
			sys5(105, (uint32_t)cs[i], 6u, 0x01u, (uint32_t)&one, 4u);
			int rc = sys3e(98, (uint32_t)cs[i], (uint32_t)sa4, 16u);
			if (rc != 0 && rc != -36) return 0xb2; /* 0 or -EINPROGRESS */
			chg[i].ident = (uint32_t)cs[i];
			chg[i].filter = -2; /* EVFILT_WRITE */
			chg[i].flags = 0x0015u; /* EV_ADD | EV_ENABLE | EV_ONESHOT */
			chg[i].fflags = 0; chg[i].data = 0; chg[i].udata = (uint32_t)i;
		}
		if (sys6(363, (uint32_t)kq, (uint32_t)chg, 2u, 0u, 0u, 0u) < 0) return 0xb3;
		int wdone = 0;
		while (wdone < 2) {
			struct kevent32 ev[2];
			uint32_t kts[2] = { 2u, 0u }; int n = sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)ev, 2u, (uint32_t)kts);
			if (n <= 0) return 0xb4;
			for (int k = 0; k < n; k++) {
				int fd = (int)ev[k].ident;
				int soerr = -1; uint32_t slen = 4u;
				if (sys5(118, (uint32_t)fd, 0xffffu, 0x1007u, (uint32_t)&soerr, (uint32_t)&slen) != 0 || soerr != 0) return 0xb5;
				wdone++;
			}
		}
		if (sys3e(4, (uint32_t)cs[0], (uint32_t)"MUX0\n", 5u) != 5) return 0xb6;
		if (sys3e(4, (uint32_t)cs[1], (uint32_t)"MUX1\n", 5u) != 5) return 0xb7;
		sys2(134, (uint32_t)cs[0], 1u);
		sys2(134, (uint32_t)cs[1], 1u);
		int got = 0;
		char rbuf[2][8] = {{0}, {0}};
		while (got < 2) {
			struct pollfd32 pfds[2];
			pfds[0].fd = rbuf[0][0] ? -1 : cs[0]; pfds[0].events = 0x0001; pfds[0].revents = 0;
			pfds[1].fd = rbuf[1][0] ? -1 : cs[1]; pfds[1].events = 0x0001; pfds[1].revents = 0;
			int pr = sys3e(230, (uint32_t)pfds, 2u, 2000u);
			if (pr <= 0) return 0xb8;
			for (int i = 0; i < 2; i++) {
				if (pfds[i].revents & 0x0001) {
					int nr = sys3e(3, (uint32_t)cs[i], (uint32_t)rbuf[i], 5u);
					if (nr == 5 && rbuf[i][0] == 'A' && rbuf[i][3] == (char)('0' + i) && rbuf[i][4] == '!') got++;
					else return 0xb9;
				}
			}
		}
		sys1(6, (uint32_t)cs[0]); sys1(6, (uint32_t)cs[1]); sys1(6, (uint32_t)kq);
		return 0x44;
	}

	/* Parent Server: use select() (SYS_select=93) to accept both concurrent non-blocking clients */
	int as[2] = { -1, -1 }, acc = 0;
	while (acc < 2) {
		uint32_t rfds[4] = { 0, 0, 0, 0 };
		rfds[ls >> 5] |= (1u << (ls & 31));
		struct timeval32 tv = { 2, 0 };
		int sr = sys5(93, (uint32_t)(ls + 1), (uint32_t)rfds, 0u, 0u, (uint32_t)&tv);
		if (sr <= 0) return 0xa6;
		while (acc < 2) {
			int fd = sys3e(30, (uint32_t)ls, 0u, 0u);
			if (fd == -35) break;
			if (fd < 0) return 0xa7;
			int afl = sys3e(92, (uint32_t)fd, 3u, 0u);
			sys3e(92, (uint32_t)fd, 4u, (uint32_t)(afl | 0x0004));
			as[acc++] = fd;
		}
	}
	/* Multiplex read+reply across both accepted sockets via poll() (SYS_poll=230) */
	int served = 0, done_mask = 0;
	while (served < 2) {
		struct pollfd32 pfds[2];
		pfds[0].fd = (done_mask & 1) ? -1 : as[0]; pfds[0].events = 0x0001; pfds[0].revents = 0;
		pfds[1].fd = (done_mask & 2) ? -1 : as[1]; pfds[1].events = 0x0001; pfds[1].revents = 0;
		int pr = sys3e(230, (uint32_t)pfds, 2u, 2000u);
		if (pr <= 0) return 0xa8;
		for (int i = 0; i < 2; i++) {
			if (pfds[i].revents & 0x0001) {
				char req[8] = {0};
				int nr = sys3e(3, (uint32_t)as[i], (uint32_t)req, 5u);
				if (nr != 5 || req[0] != 'M' || req[1] != 'U' || req[2] != 'X') return 0xa9;
				char rep[5] = { 'A', 'C', 'K', req[3], '!' };
				if (sys3e(4, (uint32_t)as[i], (uint32_t)rep, 5u) != 5) return 0xaa;
				done_mask |= (1 << i);
				served++;
			}
		}
	}
	sys1(6, (uint32_t)as[0]); sys1(6, (uint32_t)as[1]); sys1(6, (uint32_t)ls);
	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x44) return 0xab;

	/* Part B: Native Dual-Stack AF_INET6 ([::1]) lo0 IPv6 Loopback (SIOCPROTOATTACH_IN6 + UDP6 + TCP6) */
	int u6 = sys3e(97, 30u, 2u, 0u);
	if (u6 < 0) return 0xc0;
	uint8_t ifra6[120];
	for (int i = 0; i < 120; i++) ifra6[i] = 0;
	ifra6[0] = 'l'; ifra6[1] = 'o'; ifra6[2] = '0';
	int prc = sys3e(54, (uint32_t)u6, 0xc078696eu, (uint32_t)ifra6); /* SIOCPROTOATTACH_IN6_32 */
	if (prc != 0 && prc != -17) return 0xc1;

	uint8_t sa6[28], peer6[28];
	for (int i = 0; i < 28; i++) { sa6[i] = 0; peer6[i] = 0; }
	sa6[0] = 28; sa6[1] = 30; sa6[2] = 0x30; sa6[3] = 0x62; /* [::1]:12386 */
	sa6[23] = 1; /* sin6_addr = ::1 (offset 8..23) */
	if (sys3e(104, (uint32_t)u6, (uint32_t)sa6, 28u) != 0) return 0xc2;
	if (sys6(133, (uint32_t)u6, (uint32_t)"UDP6_OK!", 8u, 0u, (uint32_t)sa6, 28u) != 8) return 0xc3;
	char ub6[12] = {0}; uint32_t plen6 = 28u;
	if (sys6(29, (uint32_t)u6, (uint32_t)ub6, 8u, 0u, (uint32_t)peer6, (uint32_t)&plen6) != 8) return 0xc4;
	if (peer6[1] != 30 || peer6[23] != 1 || ub6[0] != 'U' || ub6[3] != '6' || ub6[7] != '!') return 0xc5;
	sys1(6, (uint32_t)u6);

	/* TCP6 full 3-way handshake + getsockname/getpeername + bidirectional stream over [::1]:12387 */
	sa6[3] = 0x63; /* port 12387 */
	int l6 = sys3e(97, 30u, 1u, 0u);
	if (l6 < 0) return 0xc6;
	sys5(105, (uint32_t)l6, 0xffffu, 0x0004u, (uint32_t)&one, 4u);
	sys5(105, (uint32_t)l6, 6u, 0x01u, (uint32_t)&one, 4u);
	if (sys3e(104, (uint32_t)l6, (uint32_t)sa6, 28u) != 0) return 0xc7;
	if (sys3e(106, (uint32_t)l6, 4u, 0u) != 0) return 0xc8;
	int c6 = sys3e(97, 30u, 1u, 0u);
	if (c6 < 0) return 0xc9;
	sys5(105, (uint32_t)c6, 6u, 0x01u, (uint32_t)&one, 4u);
	if (sys3e(98, (uint32_t)c6, (uint32_t)sa6, 28u) != 0) return 0xca;
	plen6 = 28u;
	int a6 = sys3e(30, (uint32_t)l6, (uint32_t)peer6, (uint32_t)&plen6);
	if (a6 < 0 || peer6[1] != 30 || peer6[23] != 1) return 0xcb;
	uint8_t sn6[28] = {0}, pn6[28] = {0}; uint32_t sl6 = 28u, pl6 = 28u;
	if (sys3e(32, (uint32_t)a6, (uint32_t)sn6, (uint32_t)&sl6) != 0 || sn6[23] != 1 || sn6[3] != 0x63) return 0xcc;
	if (sys3e(31, (uint32_t)c6, (uint32_t)pn6, (uint32_t)&pl6) != 0 || pn6[23] != 1 || pn6[3] != 0x63) return 0xcd;
	char tb6[12] = {0};
	if (sys3e(4, (uint32_t)c6, (uint32_t)"PING_IPV6!", 10u) != 10) return 0xce;
	if (sys3e(3, (uint32_t)a6, (uint32_t)tb6, 10u) != 10 || tb6[1] != 'I' || tb6[8] != '6') return 0xcf;
	if (sys3e(4, (uint32_t)a6, (uint32_t)"PONG_IPV6!", 10u) != 10) return 0xd0;
	tb6[1] = 0;
	if (sys3e(3, (uint32_t)c6, (uint32_t)tb6, 10u) != 10 || tb6[1] != 'O' || tb6[9] != '!') return 0xd1;
	sys1(6, (uint32_t)a6); sys1(6, (uint32_t)c6); sys1(6, (uint32_t)l6);
	cputs("MUX_SEL_POLL_IPV6_OK!");
	return 0x88;
}


static int has_sub(const char *hay, int hlen, const char *needle) {
	int nlen = (int)slen(needle);
	if (nlen == 0 || hlen < nlen) return 0;
	for (int i = 0; i <= hlen - nlen; i++) {
		int ok = 1;
		for (int j = 0; j < nlen; j++) {
			if (hay[i + j] != needle[j]) { ok = 0; break; }
		}
		if (ok) return 1;
	}
	return 0;
}

static int write_all(int fd, const char *buf, int len) {
	int off = 0;
	int spins = 0;
	while (off < len) {
		int nw = sys3e(4, (uint32_t)fd, (uint32_t)(buf + off), (uint32_t)(len - off));
		if (nw > 0) { off += nw; spins = 0; continue; }
		if (nw == -35 && spins++ < 50000) continue;
		return -1;
	}
	return off;
}

static __attribute__((noinline)) int run_sh(void) {
	if (write_all(1, "SH_READY\n", 9) < 0) return 0xe8;
	char line[64];
	int llen = 0;
	for (int iter = 0; iter < 32; iter++) {
		char rbuf[32];
		int nr = sys3e(3, 0u, (uint32_t)rbuf, 32u);
		if (nr <= 0) break;
		for (int i = 0; i < nr; i++) {
			char c = rbuf[i];
			if (c == '\r') continue;
			if (c == '\n') {
				line[llen] = 0;
				if (streq(line, "uname")) {
					char ost[16] = {0}, osr[16] = {0}, out[48];
					int m1[2] = { 1, 1 }, m2[2] = { 1, 2 };
					uint32_t l1 = 15u, l2 = 15u;
					sys6(202, (uint32_t)m1, 2u, (uint32_t)ost, (uint32_t)&l1, 0u, 0u);
					sys6(202, (uint32_t)m2, 2u, (uint32_t)osr, (uint32_t)&l2, 0u, 0u);
					char *p = fmt_s(out, "OS=");
					p = fmt_s(p, ost);
					*p++ = '-';
					p = fmt_s(p, osr);
					*p++ = '\n';
					write_all(1, out, (int)(p - out));
				} else if (streq(line, "cpu")) {
					int m3[2] = { 6, 3 }, ncpu = 0;
					uint32_t l3 = 4u;
					sys6(202, (uint32_t)m3, 2u, (uint32_t)&ncpu, (uint32_t)&l3, 0u, 0u);
					char out[24];
					char *p = fmt_s(out, "CPU=");
					p = fmt_u32(p, (uint32_t)ncpu);
					*p++ = '\n';
					write_all(1, out, (int)(p - out));
				} else if (streq(line, "exit")) {
					write_all(1, "BYE!\n", 5);
					return 0x55;
				}
				llen = 0;
			} else if (llen < 62) {
				line[llen++] = c;
			}
		}
	}
	return 0xe9;
}

static __attribute__((noinline)) int run_ptyd(void) {
	int mfd = sys3e(5, (uint32_t)"/dev/ptmx", 0x20002u, 0u);
	if (mfd < 0) return 0xd2;
	if (sys3e(54, (uint32_t)mfd, 0x20007454u, 0u) != 0) return 0xd3;
	if (sys3e(54, (uint32_t)mfd, 0x20007452u, 0u) != 0) return 0xd4;
	char sname[128];
	memset(sname, 0, 128);
	if (sys3e(54, (uint32_t)mfd, 0x40807453u, (uint32_t)sname) != 0) return 0xd5;
	if (!streq(sname, "/dev/ttys000")) return 0xd6;

	int l6 = sys3e(97, 30u, 1u, 0u);
	if (l6 < 0) return 0xd8;
	int one = 1;
	sys5(105, (uint32_t)l6, 0xffffu, 0x0004u, (uint32_t)&one, 4u);
	sys5(105, (uint32_t)l6, 6u, 0x01u, (uint32_t)&one, 4u);
	uint8_t sa6[28];
	memset(sa6, 0, 28);
	sa6[0] = 28; sa6[1] = 30; sa6[2] = 0x30; sa6[3] = 0x23; /* port 12323 */
	sa6[23] = 1;
	if (sys3e(104, (uint32_t)l6, (uint32_t)sa6, 28u) != 0) return 0xd9;
	if (sys3e(106, (uint32_t)l6, 4u, 0u) != 0) return 0xda;

	int32_t ic_sh = 0;
	int sh_pid = sys_fork_pair(&ic_sh);
	if (sh_pid < 0) return 0xdb;
	if (ic_sh) {
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)l6);
		int sid = sys3e(147, 0u, 0u, 0u);
		if (sid <= 0) sys1(1, 0xe0);
		int sfd = sys3e(5, (uint32_t)sname, 2u, 0u);
		if (sfd < 0) sys1(1, 0xe1);
		if (sys3e(54, (uint32_t)sfd, 0x20007461u, 0u) != 0) sys1(1, 0xe2);
		int pgid = 0;
		if (sys3e(54, (uint32_t)sfd, 0x40047477u, (uint32_t)&pgid) != 0 || pgid != sid) sys1(1, 0xe3);
		uint16_t wsz[4] = { 24u, 80u, 640u, 480u };
		if (sys3e(54, (uint32_t)sfd, 0x80087467u, (uint32_t)wsz) != 0) sys1(1, 0xd7);
		uint16_t rwsz[4] = { 0, 0, 0, 0 };
		if (sys3e(54, (uint32_t)sfd, 0x40087468u, (uint32_t)rwsz) != 0 || rwsz[0] != 24u || rwsz[1] != 80u) sys1(1, 0xe4);
		uint8_t tio[44];
		memset(tio, 0, 44);
		if (sys3e(54, (uint32_t)sfd, 0x402c7413u, (uint32_t)tio) != 0) sys1(1, 0xe5);
		tio[4] |= 0x03u;
		tio[12] |= 0x0au;
		tio[13] |= 0x01u;
		tio[19] = 0x7fu;
		if (sys3e(54, (uint32_t)sfd, 0x802c7414u, (uint32_t)tio) != 0) sys1(1, 0xe6);
		sys3e(90, (uint32_t)sfd, 0u, 0u);
		sys3e(90, (uint32_t)sfd, 1u, 0u);
		sys3e(90, (uint32_t)sfd, 2u, 0u);
		if (sfd > 2) sys1(6, (uint32_t)sfd);
		char *sh_av[3] = { "/bin/sysinfo", "--sh", (char *)0 };
		char *sh_ev[1] = { (char *)0 };
		sys3e(59, (uint32_t)"/bin/sysinfo", (uint32_t)sh_av, (uint32_t)sh_ev);
		sys1(1, 0xe7);
	}

	int32_t ic_cli = 0;
	int cli_pid = sys_fork_pair(&ic_cli);
	if (cli_pid < 0) return 0xdc;
	if (ic_cli) {
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)l6);
		int c6 = sys3e(97, 30u, 1u, 0u);
		if (c6 < 0) sys1(1, 0xf1);
		sys5(105, (uint32_t)c6, 6u, 0x01u, (uint32_t)&one, 4u);
		if (sys3e(98, (uint32_t)c6, (uint32_t)sa6, 28u) != 0) sys1(1, 0xf2);
		char rx[512];
		memset(rx, 0, 512);
		int nrx = 0, sent_cmds = 0;
		while (nrx < 500) {
			int nr = sys3e(3, (uint32_t)c6, (uint32_t)(rx + nrx), (uint32_t)(500 - nrx));
			if (nr <= 0) break;
			nrx += nr;
			if (!sent_cmds && has_sub(rx, nrx, "SH_READY\r\n")) {
				const char cmds[] = "unX\177ame\ncpu\nexit\n";
				if (write_all(c6, cmds, 17) < 0) sys1(1, 0xf3);
				sys2(134, (uint32_t)c6, 1u);
				sent_cmds = 1;
			}
		}
		sys1(6, (uint32_t)c6);
		if (sent_cmds &&
		    has_sub(rx, nrx, "SH_READY\r\n") &&
		    has_sub(rx, nrx, "OS=Darwin-23.5.0\r\n") &&
		    has_sub(rx, nrx, "CPU=4\r\n") &&
		    has_sub(rx, nrx, "BYE!\r\n")) {
			sys1(1, 0x42);
		}
		sys1(1, 0xf4);
	}

	uint8_t peer6[28];
	memset(peer6, 0, 28);
	uint32_t plen6 = 28u;
	int a6 = sys3e(30, (uint32_t)l6, (uint32_t)peer6, (uint32_t)&plen6);
	sys1(6, (uint32_t)l6);
	if (a6 < 0 || peer6[1] != 30 || peer6[23] != 1) return 0xdd;

	int mfl = sys3e(92, (uint32_t)mfd, 3u, 0u);
	sys3e(92, (uint32_t)mfd, 4u, (uint32_t)(mfl | 0x0004));
	int afl = sys3e(92, (uint32_t)a6, 3u, 0u);
	sys3e(92, (uint32_t)a6, 4u, (uint32_t)(afl | 0x0004));

	int kq = sys0(362);
	if (kq < 0) return 0xde;
	struct kevent32 chg[2];
	chg[0].ident = (uint32_t)mfd; chg[0].filter = -1; chg[0].flags = 0x0005u; chg[0].fflags = 0; chg[0].data = 0; chg[0].udata = 1u;
	chg[1].ident = (uint32_t)a6;  chg[1].filter = -1; chg[1].flags = 0x0005u; chg[1].fflags = 0; chg[1].data = 0; chg[1].udata = 2u;
	if (sys6(363, (uint32_t)kq, (uint32_t)chg, 2u, 0u, 0u, 0u) < 0) return 0xdf;

	int tcp_eof = 0;
	for (int step = 0; step < 400; step++) {
		struct kevent32 ev[2];
		uint32_t kts[2] = { 0u, 20000000u };
		(void)sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)ev, 2u, (uint32_t)kts);
		if (!tcp_eof) {
			for (;;) {
				char tbuf[128];
				int nr = sys3e(3, (uint32_t)a6, (uint32_t)tbuf, 128u);
				if (nr > 0) {
					if (write_all(mfd, tbuf, nr) < 0) { tcp_eof = 1; break; }
				} else if (nr == 0) {
					tcp_eof = 1;
					break;
				} else {
					break;
				}
			}
		}
		int pty_done = 0;
		for (;;) {
			char pbuf[128];
			int nr = sys3e(3, (uint32_t)mfd, (uint32_t)pbuf, 128u);
			if (nr > 0) {
				uint16_t mwsz[4] = { 0, 0, 0, 0 };
				if (sys3e(54, (uint32_t)mfd, 0x40087468u, (uint32_t)mwsz) != 0 || mwsz[0] != 24u || mwsz[1] != 80u) return 0xd7;
				write_all(a6, pbuf, nr);
			} else if (nr == 0 || nr != -35) {
				pty_done = 1;
				break;
			} else {
				break;
			}
		}
		if (pty_done) break;
	}

	sys2(134, (uint32_t)a6, 1u);
	sys1(6, (uint32_t)a6);
	sys1(6, (uint32_t)mfd);
	sys1(6, (uint32_t)kq);

	int st_sh = 0, st_cli = 0;
	sys4(7, (uint32_t)sh_pid, (uint32_t)&st_sh, 0u, 0u);
	sys4(7, (uint32_t)cli_pid, (uint32_t)&st_cli, 0u, 0u);
	if (((st_sh >> 8) & 0xff) != 0x55) return 0xf5;
	if (((st_cli >> 8) & 0xff) != 0x42) return 0xf6;

	cputs("PTY_SSH6_SHELL_OK!");
	return 0x99;
}


struct iovec32 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct msghdr32 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

static inline int32_t sys_pipe_pair(int fds[2]) {
	register uint32_t r0 __asm__("r0") = 0;
	register uint32_t r1 __asm__("r1") = 0;
	register int32_t r12 __asm__("r12") = 42;
	int32_t err = 0;
	__asm__ volatile(
		"svc #0x80\n\t"
		"mov %2, #0\n\t"
		"movcs %2, #1"
		: "+r"(r0), "+r"(r1), "=r"(err), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	if (err) return -(int32_t)r0;
	fds[0] = (int)r0;
	fds[1] = (int)r1;
	return 0;
}

static inline int read_eintr(int fd, void *buf, uint32_t len) {
	int nr;
	do {
		nr = sys3e(3, (uint32_t)fd, (uint32_t)buf, len);
	} while (nr == -4);
	return nr;
}

static __attribute__((noinline)) int run_jobd(void) {
	/* Part A: AF_UNIX SCM_RIGHTS cross-process FD passing with unlink + close survival */
	sys1(10, (uint32_t)"/tmp/scm426.dat");
	int tfd = sys3e(5, (uint32_t)"/tmp/scm426.dat", 0x0602u, 0600u);
	if (tfd < 0) return 0xb0;
	if (write_all(tfd, "SCM_FD_OK!\n", 11) < 0) return 0xb1;
	sys1(6, (uint32_t)tfd);

	int pfd = sys3e(5, (uint32_t)"/tmp/scm426.dat", 0u, 0u);
	if (pfd < 0) return 0xb2;
	if (sys3e(10, (uint32_t)"/tmp/scm426.dat", 0u, 0u) != 0) return 0xb3;

	int sv[2] = { -1, -1 };
	if (sys4(135, 1u, 1u, 0u, (uint32_t)sv) != 0) return 0xb4;
	int sp_sync[2] = { -1, -1 };
	if (sys_pipe_pair(sp_sync) != 0) return 0xb5;

	int32_t ic_scm = 0;
	int scm_pid = sys_fork_pair(&ic_scm);
	if (scm_pid < 0) return 0xb6;
	if (ic_scm) {
		sys1(6, (uint32_t)pfd);
		sys1(6, (uint32_t)sv[0]);
		sys1(6, (uint32_t)sp_sync[1]);
		char gch = 0;
		if (read_eintr(sp_sync[0], &gch, 1u) != 1 || gch != 'G') sys1(1, 0xc0);
		sys1(6, (uint32_t)sp_sync[0]);

		char dbuf[4] = { 0, 0, 0, 0 };
		struct iovec32 riov = { (uint32_t)dbuf, 3u };
		uint32_t rcmsg[4] = { 0, 0, 0, 0xffffffffu };
		struct msghdr32 rmh = { 0u, 0u, (uint32_t)&riov, 1, (uint32_t)rcmsg, 16u, 0 };
		int nr = sys3e(27, (uint32_t)sv[1], (uint32_t)&rmh, 0u);
		sys1(6, (uint32_t)sv[1]);
		if (nr != 3 || dbuf[0] != 'F' || dbuf[2] != '!') sys1(1, 0xc1);
		if (rcmsg[0] != 16u || rcmsg[1] != 0xffffu || rcmsg[2] != 1u) sys1(1, 0xc2);
		int got_fd = (int)rcmsg[3];
		if (got_fd < 0) sys1(1, 0xc3);
		if (sys3e(5, (uint32_t)"/tmp/scm426.dat", 0u, 0u) >= 0) sys1(1, 0xc4);
		char fbuf[16];
		memset(fbuf, 0, 16);
		int fn = read_eintr(got_fd, fbuf, 11u);
		sys1(6, (uint32_t)got_fd);
		if (fn != 11 || !has_sub(fbuf, 11, "SCM_FD_OK!\n")) sys1(1, 0xc5);
		sys1(1, 0x31);
	}

	sys1(6, (uint32_t)sv[1]);
	sys1(6, (uint32_t)sp_sync[0]);
	{
		const char tag[4] = "FD!";
		struct iovec32 siov = { (uint32_t)tag, 3u };
		uint32_t scmsg[4] = { 16u, 0xffffu, 1u, (uint32_t)pfd };
		struct msghdr32 smh = { 0u, 0u, (uint32_t)&siov, 1, (uint32_t)scmsg, 16u, 0 };
		if (sys3e(28, (uint32_t)sv[0], (uint32_t)&smh, 0u) != 3) return 0xb7;
	}
	sys1(6, (uint32_t)pfd);
	sys1(6, (uint32_t)sv[0]);
	write_all(sp_sync[1], "G", 1);
	sys1(6, (uint32_t)sp_sync[1]);

	int st_scm = 0;
	sys4(7, (uint32_t)scm_pid, (uint32_t)&st_scm, 0u, 0u);
	if (((st_scm >> 8) & 0xff) != 0x31) return 0xb8;

	/* Part B: Session + Controlling PTY + ISIG/TIOCSPGRP Job Control + 2-Stage pipe() Pipeline */
	int sid = sys3e(147, 0u, 0u, 0u);
	if (sid <= 0 || sys0(81) != sid) return 0xb9;
	uint32_t ttou_mask = (1u << 21);
	if (sys3e(48, 1u, (uint32_t)&ttou_mask, 0u) != 0) return 0xba;

	int mfd = sys3e(5, (uint32_t)"/dev/ptmx", 0x20002u, 0u);
	if (mfd < 0) return 0xbb;
	if (sys3e(54, (uint32_t)mfd, 0x20007454u, 0u) != 0) return 0xbc;
	if (sys3e(54, (uint32_t)mfd, 0x20007452u, 0u) != 0) return 0xbd;
	char sname[128];
	memset(sname, 0, 128);
	if (sys3e(54, (uint32_t)mfd, 0x40807453u, (uint32_t)sname) != 0 || sname[0] != '/') return 0xbe;

	int sfd = sys3e(5, (uint32_t)sname, 2u, 0u);
	if (sfd < 0) return 0xbf;
	if (sys3e(54, (uint32_t)sfd, 0x20007461u, 0u) != 0) return 0xc6;

	uint8_t tio[44];
	memset(tio, 0, 44);
	if (sys3e(54, (uint32_t)sfd, 0x402c7413u, (uint32_t)tio) != 0) return 0xc7;
	tio[12] |= 0x8au;
	tio[13] |= 0x01u;
	tio[24] = 0x03u;
	tio[26] = 0x1au;
	if (sys3e(54, (uint32_t)sfd, 0x802c7414u, (uint32_t)tio) != 0) return 0xc8;

	sys1(10, (uint32_t)"/tmp/pipe426.out");
	int out_fd = sys3e(5, (uint32_t)"/tmp/pipe426.out", 0x0601u, 0600u);
	if (out_fd < 0) return 0xc9;

	int p_rdy[2], p_gate[2], p_data[2];
	if (sys_pipe_pair(p_rdy) != 0 || sys_pipe_pair(p_gate) != 0 || sys_pipe_pair(p_data) != 0) return 0xca;

	int32_t ic1 = 0;
	int c1_pid = sys_fork_pair(&ic1);
	if (c1_pid < 0) return 0xcb;
	if (ic1) {
		sys3e(82, 0u, 0u, 0u);
		uint32_t zmask = 0u;
		sys3e(48, 3u, (uint32_t)&zmask, 0u);
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)out_fd);
		sys1(6, (uint32_t)p_rdy[0]);
		sys1(6, (uint32_t)p_gate[1]);
		sys1(6, (uint32_t)p_data[0]);
		sys3e(90, (uint32_t)p_data[1], 1u, 0u);
		if (p_data[1] > 1) sys1(6, (uint32_t)p_data[1]);
		write_all(p_rdy[1], "R", 1);
		sys1(6, (uint32_t)p_rdy[1]);
		char gbuf[4] = { 0, 0, 0, 0 };
		if (read_eintr(p_gate[0], gbuf, 2u) != 2 || gbuf[0] != 'G') sys1(1, 0xd0);
		sys1(6, (uint32_t)p_gate[0]);
		if (write_all(1, "pipe_job_426\n", 13) < 0) sys1(1, 0xd1);
		sys1(6, 1u);
		sys1(1, 0x41);
	}
	(void)sys3e(82, (uint32_t)c1_pid, (uint32_t)c1_pid, 0u);

	int32_t ic2 = 0;
	int c2_pid = sys_fork_pair(&ic2);
	if (c2_pid < 0) return 0xcc;
	if (ic2) {
		sys3e(82, 0u, (uint32_t)c1_pid, 0u);
		uint32_t zmask = 0u;
		sys3e(48, 3u, (uint32_t)&zmask, 0u);
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)p_rdy[0]);
		sys1(6, (uint32_t)p_gate[0]);
		sys1(6, (uint32_t)p_gate[1]);
		sys1(6, (uint32_t)p_data[1]);
		sys3e(90, (uint32_t)p_data[0], 0u, 0u);
		if (p_data[0] > 0) sys1(6, (uint32_t)p_data[0]);
		sys3e(90, (uint32_t)out_fd, 1u, 0u);
		if (out_fd > 1) sys1(6, (uint32_t)out_fd);
		write_all(p_rdy[1], "R", 1);
		sys1(6, (uint32_t)p_rdy[1]);
		char ibuf[32];
		int tot = 0;
		while (tot < 30) {
			int nr = read_eintr(0, ibuf + tot, (uint32_t)(30 - tot));
			if (nr <= 0) break;
			tot += nr;
		}
		for (int i = 0; i < tot; i++) {
			if (ibuf[i] >= 'a' && ibuf[i] <= 'z') ibuf[i] = (char)(ibuf[i] - 32);
		}
		if (tot != 13 || write_all(1, ibuf, 13) < 0) sys1(1, 0xd2);
		sys1(6, 1u);
		sys1(1, 0x42);
	}
	(void)sys3e(82, (uint32_t)c2_pid, (uint32_t)c1_pid, 0u);

	sys1(6, (uint32_t)out_fd);
	sys1(6, (uint32_t)p_rdy[1]);
	sys1(6, (uint32_t)p_gate[0]);
	sys1(6, (uint32_t)p_data[0]);
	sys1(6, (uint32_t)p_data[1]);

	if (sys3e(151, (uint32_t)c1_pid, 0u, 0u) != c1_pid) return 0xcd;
	if (sys3e(151, (uint32_t)c2_pid, 0u, 0u) != c1_pid) return 0xce;

	int fg_set = c1_pid, fg_got = 0;
	if (sys3e(54, (uint32_t)sfd, 0x80047476u, (uint32_t)&fg_set) != 0) return 0xcf;
	if (sys3e(54, (uint32_t)sfd, 0x40047477u, (uint32_t)&fg_got) != 0 || fg_got != c1_pid) return 0xd3;

	char rbuf[2] = { 0, 0 };
	if (read_eintr(p_rdy[0], &rbuf[0], 1u) != 1 || read_eintr(p_rdy[0], &rbuf[1], 1u) != 1) return 0xd4;
	sys1(6, (uint32_t)p_rdy[0]);

	if (write_all(mfd, "\x1a", 1) < 0) return 0xd5;

	int st1_stop = 0, st2_stop = 0;
	if (sys4(7, (uint32_t)c1_pid, (uint32_t)&st1_stop, 2u, 0u) != c1_pid) return 0xd6;
	if (sys4(7, (uint32_t)c2_pid, (uint32_t)&st2_stop, 2u, 0u) != c2_pid) return 0xd7;
	if ((st1_stop & 0xff) != 0x7f || ((st1_stop >> 8) & 0xff) != 18) return 0xd8;
	if ((st2_stop & 0xff) != 0x7f || ((st2_stop >> 8) & 0xff) != 18) return 0xd9;

	if (sys3e(37, (uint32_t)(-c1_pid), 19u, 1u) != 0) return 0xda;
	write_all(p_gate[1], "GO", 2);
	sys1(6, (uint32_t)p_gate[1]);

	int st1_end = 0, st2_end = 0;
	sys4(7, (uint32_t)c1_pid, (uint32_t)&st1_end, 0u, 0u);
	sys4(7, (uint32_t)c2_pid, (uint32_t)&st2_end, 0u, 0u);
	if (((st1_end >> 8) & 0xff) != 0x41 || ((st2_end >> 8) & 0xff) != 0x42) return 0xdb;

	int vfd = sys3e(5, (uint32_t)"/tmp/pipe426.out", 0u, 0u);
	if (vfd < 0) return 0xdc;
	char vbuf[16];
	memset(vbuf, 0, 16);
	int vn = read_eintr(vfd, vbuf, 13u);
	sys1(6, (uint32_t)vfd);
	if (vn != 13 || !has_sub(vbuf, 13, "PIPE_JOB_426\n")) return 0xdd;

	/* Part C: Foreground Ctrl-C (0x03, VINTR) -> SIGINT (2) termination + shell TIOCSPGRP reclaim */
	int p_int[2], p_hold[2];
	if (sys_pipe_pair(p_int) != 0 || sys_pipe_pair(p_hold) != 0) return 0xde;
	int32_t ic3 = 0;
	int c3_pid = sys_fork_pair(&ic3);
	if (c3_pid < 0) return 0xdf;
	if (ic3) {
		sys3e(82, 0u, 0u, 0u);
		uint32_t zmask = 0u;
		sys3e(48, 3u, (uint32_t)&zmask, 0u);
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)p_int[0]);
		sys1(6, (uint32_t)p_hold[1]);
		write_all(p_int[1], "I", 1);
		sys1(6, (uint32_t)p_int[1]);
		char hch = 0;
		(void)read_eintr(p_hold[0], &hch, 1u);
		sys1(1, 0x99);
	}
	(void)sys3e(82, (uint32_t)c3_pid, (uint32_t)c3_pid, 0u);
	sys1(6, (uint32_t)p_int[1]);
	sys1(6, (uint32_t)p_hold[0]);
	if (sys3e(54, (uint32_t)sfd, 0x80047476u, (uint32_t)&c3_pid) != 0) return 0xe0;
	char ich = 0;
	if (read_eintr(p_int[0], &ich, 1u) != 1) return 0xe1;
	sys1(6, (uint32_t)p_int[0]);
	write_all(mfd, "\x03", 1);
	int st3 = 0;
	sys4(7, (uint32_t)c3_pid, (uint32_t)&st3, 0u, 0u);
	sys1(6, (uint32_t)p_hold[1]);
	if ((st3 & 0x7f) != 2) return 0xe2;

	if (sys3e(54, (uint32_t)sfd, 0x80047476u, (uint32_t)&sid) != 0) return 0xe3;
	fg_got = 0;
	if (sys3e(54, (uint32_t)sfd, 0x40047477u, (uint32_t)&fg_got) != 0 || fg_got != sid) return 0xe4;

	sys1(6, (uint32_t)sfd);
	sys1(6, (uint32_t)mfd);
	cputs("SCM_PIPE_JOBCTL_OK!");
	return 0xa6;
}


static inline int32_t sys4e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80; rsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static __attribute__((noinline)) uint32_t sys_mmap_shared_rw(int fd, uint32_t len) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = len;
	register uint32_t r2 __asm__("r2") = 3u;
	register uint32_t r3 __asm__("r3") = 1u;
	register uint32_t r4 __asm__("r4") = (uint32_t)fd;
	register uint32_t r5 __asm__("r5") = 0u;
	register uint32_t r6 __asm__("r6") = 0u;
	register int32_t r12 __asm__("r12") = 197;
	int32_t err = 0;
	__asm__ volatile("sub sp, sp, #36; mov r8, #0; str r8, [sp, #0]; str r8, [sp, #28]; svc #0x80; mov %1, #0; movcs %1, #1; add sp, sp, #36" : "+r"(r0), "=r"(err), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12) :: "r8", "memory", "cc");
	return err ? 0xffffffffu : r0;
}

static __attribute__((noinline)) int run_ipcd(void) {
	/* Part A: POSIX shm_open + ftruncate + MAP_SHARED + UL_COMPARE_AND_WAIT_SHARED + Named Semaphore */
	sys1(267, (uint32_t)"/xnu427");
	sys1(270, (uint32_t)"/s427");
	int shfd = sys3e(266, (uint32_t)"/xnu427", 0x0a02u, 0600u);
	if (shfd < 0) return 0x80;
	if (sys4e(201, (uint32_t)shfd, 0u, 4096u, 0u) != 0) return 0x81;
	uint32_t pva = sys_mmap_shared_rw(shfd, 4096u);
	sys1(6, (uint32_t)shfd); /* Close FD before fork so child opens by POSIX name! */
	if (pva < 0x4000u || pva >= 0xf0000000u) return 0x82;
	volatile uint32_t *pshm = (volatile uint32_t *)pva;
	pshm[0] = 0u;
	pshm[1] = 0x49504337u;
	pshm[2] = 0u;
	__asm__ volatile("dmb sy" ::: "memory");

	int psem = sys4e(268, (uint32_t)"/s427", 0x0a00u, 0600u, 0u);
	if (psem < 0) return 0x83;

	int32_t ic_shm = 0;
	int shm_pid = sys_fork_pair(&ic_shm);
	if (shm_pid < 0) return 0x84;
	if (ic_shm) {
		sys2(73, pva, 4096u); /* Unmap inherited mapping to prove fresh shm_open+mmap! */
		sys1(269, (uint32_t)psem);
		int cshfd = sys3e(266, (uint32_t)"/xnu427", 2u, 0u);
		if (cshfd < 0) sys1(1, 0x90);
		uint32_t cva = sys_mmap_shared_rw(cshfd, 4096u);
		sys1(6, (uint32_t)cshfd);
		if (cva < 0x4000u || cva >= 0xf0000000u) sys1(1, 0x91);
		volatile uint32_t *cshm = (volatile uint32_t *)cva;
		if (cshm[1] != 0x49504337u) sys1(1, 0x92);
		for (uint32_t i = 0u; i < 64u; i++) cshm[16u + i] = 0xa5000000u + i;
		cshm[2] = 0x53484d21u;
		__asm__ volatile("dmb sy" ::: "memory");
		__atomic_store_n(&cshm[0], 1u, __ATOMIC_SEQ_CST);
		sys4(516, 0x0103u, (uint32_t)&cshm[0], 0u, 0u); /* UL_COMPARE_AND_WAIT_SHARED | ULF_WAKE_ALL */
		int csem = sys4e(268, (uint32_t)"/s427", 0u, 0u, 0u);
		if (csem < 0) sys1(1, 0x93);
		if (sys3e(273, (uint32_t)csem, 0u, 0u) != 0) sys1(1, 0x94); /* sem_post */
		sys1(269, (uint32_t)csem);
		sys2(73, cva, 4096u);
		sys1(1, 0x51);
	}

	for (int wt = 0; wt < 20 && __atomic_load_n(&pshm[0], __ATOMIC_SEQ_CST) == 0u; wt++) {
		sys5(515, 3u, (uint32_t)&pshm[0], 0u, 0u, 200000u);
	}
	if (__atomic_load_n(&pshm[0], __ATOMIC_SEQ_CST) != 1u) return 0x84;
	if (sys3e(271, (uint32_t)psem, 0u, 0u) != 0) return 0x85; /* sem_wait */
	if (pshm[2] != 0x53484d21u) return 0x86;
	for (uint32_t i = 0u; i < 64u; i++) {
		if (pshm[16u + i] != 0xa5000000u + i) return 0x87;
	}
	if (sys3e(73, pva, 4096u, 0u) != 0) return 0x88;
	if (sys3e(267, (uint32_t)"/xnu427", 0u, 0u) != 0) return 0x89;
	if (sys3e(266, (uint32_t)"/xnu427", 0u, 0u) >= 0) return 0x8a;
	sys1(269, (uint32_t)psem);
	if (sys3e(270, (uint32_t)"/s427", 0u, 0u) != 0) return 0x8b;
	int st_shm = 0;
	sys4(7, (uint32_t)shm_pid, (uint32_t)&st_shm, 0u, 0u);
	if (((st_shm >> 8) & 0xff) != 0x51) return 0x8c;

	/* Part B: Multi-User UID/GID/Supplementary-Groups Drop + VFS KAuth DAC Isolation */
	if (sys0(24) != 0 || sys0(25) != 0) return 0x8d;
	sys1(10, (uint32_t)"/tmp/root427.sec");
	sys1(10, (uint32_t)"/tmp/grp427.shr");
	int rfd = sys3e(5, (uint32_t)"/tmp/root427.sec", 0x0602u, 0600u);
	if (rfd < 0) return 0x8e;
	if (sys3e(123, (uint32_t)rfd, 0u, 0u) != 0 || sys3e(124, (uint32_t)rfd, 0600u, 0u) != 0) return 0x8f;
	write_all(rfd, "ROOT_ONLY\n", 10);
	sys1(6, (uint32_t)rfd);

	int gfd = sys3e(5, (uint32_t)"/tmp/grp427.shr", 0x0602u, 0640u);
	if (gfd < 0) return 0x95;
	if (sys3e(123, (uint32_t)gfd, 0u, 20u) != 0 || sys3e(124, (uint32_t)gfd, 0640u, 0u) != 0) return 0x96;
	write_all(gfd, "DAC_GRP20_OK!\n", 14);
	sys1(6, (uint32_t)gfd);

	int32_t ic_dac = 0;
	int dac_pid = sys_fork_pair(&ic_dac);
	if (dac_pid < 0) return 0x97;
	if (ic_dac) {
		uint32_t gset[3] = { 501u, 20u, 80u };
		if (sys3e(80, 3u, (uint32_t)gset, 0u) != 0) sys1(1, 0xa0);
		uint32_t gout[4] = { 0, 0, 0, 0 };
		if (sys3e(79, 4u, (uint32_t)gout, 0u) != 3 || gout[0] != 501u || gout[1] != 20u || gout[2] != 80u) sys1(1, 0xa1);
		if (sys3e(181, 501u, 0u, 0u) != 0) sys1(1, 0xa2); /* setgid(501) */
		if (sys3e(23, 501u, 0u, 0u) != 0) sys1(1, 0xa3);  /* setuid(501) */
		if (sys0(24) != 501 || sys0(25) != 501 || sys0(47) != 501 || sys0(43) != 501) sys1(1, 0xa4);
		/* Verify irreversible privilege drop: setuid(0) and seteuid(0) must return -EPERM (-1) */
		if (sys3e(23, 0u, 0u, 0u) != -1 || sys3e(183, 0u, 0u, 0u) != -1) sys1(1, 0xa5);
		/* Verify DAC blocks 0600 root file read and 0640 group file write with -EACCES (-13) */
		if (sys3e(5, (uint32_t)"/tmp/root427.sec", 0u, 0u) != -13) sys1(1, 0xa8);
		if (sys3e(5, (uint32_t)"/tmp/grp427.shr", 1u, 0u) != -13) sys1(1, 0xa9);
		/* Verify DAC allows 0640 group read via supplementary group gid=20! */
		int sfd = sys3e(5, (uint32_t)"/tmp/grp427.shr", 0u, 0u);
		if (sfd < 0) sys1(1, 0xaa);
		char sbuf[16];
		memset(sbuf, 0, 16);
		int sn = read_eintr(sfd, sbuf, 14u);
		sys1(6, (uint32_t)sfd);
		if (sn != 14 || !has_sub(sbuf, 14, "DAC_GRP20_OK!\n")) sys1(1, 0xab);
		sys1(1, 0x52);
	}
	int st_dac = 0;
	sys4(7, (uint32_t)dac_pid, (uint32_t)&st_dac, 0u, 0u);
	sys1(10, (uint32_t)"/tmp/root427.sec");
	sys1(10, (uint32_t)"/tmp/grp427.shr");
	if (((st_dac >> 8) & 0xff) != 0x52) return 0x98;

	/* Part C: launchd-grade kqueue EVFILT_SIGNAL (SIGUSR2=31) + EVFILT_PROC (FORK|EXEC|EXIT) Supervisor */
	struct { uint32_t handler; uint32_t tramp; uint32_t mask; int flags; } sa_ign = { 1u, 0u, 0u, 0 };
	if (sys3e(46, 31u, (uint32_t)&sa_ign, 0u) != 0) return 0x9a;
	int kq = sys0(362);
	if (kq < 0) return 0x9b;
	struct kevent32 kchg[2];
	kchg[0].ident = 31u; kchg[0].filter = -6; kchg[0].flags = 0x0025u; kchg[0].fflags = 0u; kchg[0].data = 0; kchg[0].udata = 0x11u;
	if (sys6(363, (uint32_t)kq, (uint32_t)&kchg[0], 1u, 0u, 0u, 0u) < 0) return 0x9c;
	int self_pid = sys0(20);
	sys3e(37, (uint32_t)self_pid, 31u, 1u);
	sys3e(37, (uint32_t)self_pid, 31u, 1u);

	int p_go[2];
	if (sys_pipe_pair(p_go) != 0) return 0x9d;
	int32_t ic_sup = 0;
	int sup_pid = sys_fork_pair(&ic_sup);
	if (sup_pid < 0) return 0x9e;
	if (ic_sup) {
		sys1(6, (uint32_t)kq);
		sys1(6, (uint32_t)p_go[1]);
		char gch = 0;
		if (read_eintr(p_go[0], &gch, 1u) != 1) sys1(1, 0xac);
		sys1(6, (uint32_t)p_go[0]);
		int32_t ic_gc = 0;
		int gc_pid = sys_fork_pair(&ic_gc);
		if (ic_gc) sys1(1, 0);
		if (gc_pid > 0) {
			int gst = 0;
			sys4(7, (uint32_t)gc_pid, (uint32_t)&gst, 0u, 0u);
		}
		char *sav[3] = { "/bin/sysinfo", "--live", (char *)0 };
		char *sev[1] = { (char *)0 };
		sys3e(59, (uint32_t)"/bin/sysinfo", (uint32_t)sav, (uint32_t)sev);
		sys1(1, 0xad);
	}
	sys1(6, (uint32_t)p_go[0]);
	/* Attach EVFILT_PROC (-5) with NOTE_EXIT | NOTE_FORK | NOTE_EXEC | NOTE_EXITSTATUS (0xe4000000) */
	kchg[1].ident = (uint32_t)sup_pid; kchg[1].filter = -5; kchg[1].flags = 0x0025u; kchg[1].fflags = 0xe4000000u; kchg[1].data = 0; kchg[1].udata = 0x22u;
	if (sys6(363, (uint32_t)kq, (uint32_t)&kchg[1], 1u, 0u, 0u, 0u) < 0) return 0x9f;
	write_all(p_go[1], "S", 1);
	sys1(6, (uint32_t)p_go[1]);

	int sig_cnt = 0;
	uint32_t proc_ff = 0u;
	int exit_code = -1;
	for (int round = 0; round < 30 && (sig_cnt < 2 || (proc_ff & 0x80000000u) == 0u); round++) {
		struct kevent32 kev[4];
		uint32_t kts[2] = { 0u, 100000000u };
		int nev = sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)kev, 4u, (uint32_t)kts);
		for (int i = 0; i < nev; i++) {
			if (kev[i].filter == -6 && kev[i].ident == 31u) sig_cnt += kev[i].data;
			if (kev[i].filter == -5 && kev[i].ident == (uint32_t)sup_pid) {
				proc_ff |= kev[i].fflags;
				if (kev[i].fflags & 0x80000000u) exit_code = (kev[i].data >> 8) & 0xff;
			}
		}
	}
	sys1(6, (uint32_t)kq);
	int st_sup = 0;
	sys4(7, (uint32_t)sup_pid, (uint32_t)&st_sup, 0u, 0u);
	if (sig_cnt != 2) return 0xae;
	if ((proc_ff & 0xe0000000u) != 0xe0000000u || exit_code != 0x77) return 0xaf;

	cputs("SHM_DAC_KPROC_OK!");
	return 0xa7;
}


static __attribute__((noinline)) int32_t mach_msg7(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t notify) {
	register uint32_t r0 __asm__("r0") = (uint32_t)msg;
	register uint32_t r1 __asm__("r1") = opt;
	register uint32_t r2 __asm__("r2") = ssz;
	register uint32_t r3 __asm__("r3") = rsz;
	register uint32_t r4 __asm__("r4") = rname;
	register uint32_t r5 __asm__("r5") = to;
	register uint32_t r6 __asm__("r6") = notify;
	register int32_t r12 __asm__("r12") = -31;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

#pragma pack(push, 4)
struct mach_hdr32 {
	uint32_t msgh_bits;
	uint32_t msgh_size;
	uint32_t msgh_remote_port;
	uint32_t msgh_local_port;
	uint32_t msgh_voucher_port;
	int32_t  msgh_id;
};
struct mach_port_desc32 {
	uint32_t name;
	uint32_t pad1;
	uint16_t pad2;
	uint8_t  disposition;
	uint8_t  type;
};
struct mach_ool_desc32 {
	uint32_t address;
	uint32_t size;
	uint8_t  deallocate;
	uint8_t  copy;
	uint8_t  pad1;
	uint8_t  type;
};
#pragma pack(pop)

static int mig_set_bootstrap_port(uint32_t task_self, uint32_t reply_port, uint32_t sp_port) {
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint8_t ndr[8];
		int32_t which;
		uint8_t pad_tr[8];
	} buf;
	memset(&buf, 0, sizeof(buf));
	buf.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	buf.h.msgh_size = 52u;
	buf.h.msgh_remote_port = task_self;
	buf.h.msgh_local_port = reply_port;
	buf.h.msgh_id = 3410;
	buf.desc_cnt = 1u;
	buf.sp.name = sp_port;
	buf.sp.disposition = 19u;
	buf.sp.type = 0u;
	buf.ndr[4] = 1u;
	buf.which = 4;
	if (mach_msg7(&buf, 0x113u, 52u, 44u, reply_port, 500u, 0u) != 0) return -1;
	struct { struct mach_hdr32 h; uint8_t ndr[8]; int32_t ret; } *rep = (void *)&buf;
	if (rep->h.msgh_id != 3510 || rep->ret != 0) return -2;
	return 0;
}

static int mig_get_bootstrap_port(uint32_t task_self, uint32_t reply_port, uint32_t *out_port) {
	struct {
		struct mach_hdr32 h;
		uint8_t body[24];
	} buf;
	memset(&buf, 0, sizeof(buf));
	buf.h.msgh_bits = 19u | (21u << 8);
	buf.h.msgh_size = 36u;
	buf.h.msgh_remote_port = task_self;
	buf.h.msgh_local_port = reply_port;
	buf.h.msgh_id = 3409;
	buf.body[4] = 1u;
	*(int32_t *)&buf.body[8] = 4;
	if (mach_msg7(&buf, 0x113u, 36u, 48u, reply_port, 500u, 0u) != 0) return -1;
	struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 sp; } *rep = (void *)&buf;
	if (rep->h.msgh_id != 3509 || (rep->h.msgh_bits & 0x80000000u) == 0u || rep->desc_cnt != 1u) return -2;
	*out_port = rep->sp.name;
	return 0;
}

static int mig_semaphore_create(uint32_t task_self, uint32_t reply_port, uint32_t *out_sem) {
	struct {
		struct mach_hdr32 h;
		uint8_t body[24];
	} buf;
	memset(&buf, 0, sizeof(buf));
	buf.h.msgh_bits = 19u | (21u << 8);
	buf.h.msgh_size = 40u;
	buf.h.msgh_remote_port = task_self;
	buf.h.msgh_local_port = reply_port;
	buf.h.msgh_id = 3418;
	buf.body[4] = 1u;
	*(int32_t *)&buf.body[8] = 0;
	*(int32_t *)&buf.body[12] = 0;
	if (mach_msg7(&buf, 0x113u, 40u, 48u, reply_port, 500u, 0u) != 0) return -1;
	struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 sem; } *rep = (void *)&buf;
	if (rep->h.msgh_id != 3518 || (rep->h.msgh_bits & 0x80000000u) == 0u || rep->desc_cnt != 1u || rep->sem.name == 0u) return -2;
	*out_sem = rep->sem.name;
	return 0;
}

static int mig_semaphore_destroy(uint32_t task_self, uint32_t reply_port, uint32_t sem_port) {
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sem;
		uint8_t tr[8];
	} buf;
	memset(&buf, 0, sizeof(buf));
	buf.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	buf.h.msgh_size = 40u;
	buf.h.msgh_remote_port = task_self;
	buf.h.msgh_local_port = reply_port;
	buf.h.msgh_id = 3419;
	buf.desc_cnt = 1u;
	buf.sem.name = sem_port;
	buf.sem.disposition = 19u;
	buf.sem.type = 0u;
	if (mach_msg7(&buf, 0x113u, 40u, 44u, reply_port, 500u, 0u) != 0) return -1;
	struct { struct mach_hdr32 h; uint8_t ndr[8]; int32_t ret; } *rep = (void *)&buf;
	if (rep->h.msgh_id != 3519 || rep->ret != 0) return -2;
	return 0;
}

static __attribute__((noinline)) int run_mcli(void) {
	uint32_t ctask = (uint32_t)sys0(-28);
	uint32_t creply = (uint32_t)sys0(-26);
	if (ctask == 0u || creply == 0u) return 0xc0;
	uint32_t bs_port = 0u;
	if (mig_get_bootstrap_port(ctask, creply, &bs_port) != 0 || bs_port == 0u) return 0xc1;

	uint32_t ool_va = 0u;
	if (sys4(-10, ctask, (uint32_t)&ool_va, 4096u, 1u) != 0 || ool_va < 0x4000u) return 0xc2;
	volatile uint32_t *w = (volatile uint32_t *)ool_va;
	w[0] = 0x4d414348u;
	w[1] = 0x34323821u;
	for (uint32_t i = 0u; i < 64u; i++) w[4u + i] = 0x42800000u + i;
	const char tag[] = "XPC_BOOTSTRAP_OOL_428!\n";
	char *dst = (char *)(ool_va + 512u);
	for (int i = 0; i < (int)sizeof(tag); i++) dst[i] = tag[i];

	uint32_t cb_port = 0u;
	if (sys3(-16, ctask, 1u, (uint32_t)&cb_port) != 0 || cb_port == 0u) return 0xc3;
	uint32_t rpc_reply = (uint32_t)sys0(-26);
	if (rpc_reply == 0u) return 0xc4;

	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 pdesc;
		struct mach_ool_desc32 odesc;
		uint32_t inline_magic;
		uint32_t client_pid;
	} tx;
	memset(&tx, 0, sizeof(tx));
	tx.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	tx.h.msgh_size = 60u;
	tx.h.msgh_remote_port = bs_port;
	tx.h.msgh_local_port = rpc_reply;
	tx.h.msgh_id = 0x4280;
	tx.desc_cnt = 2u;
	tx.pdesc.name = cb_port;
	tx.pdesc.disposition = 20u; /* MAKE_SEND */
	tx.pdesc.type = 0u;
	tx.odesc.address = ool_va;
	tx.odesc.size = 4096u;
	tx.odesc.deallocate = 0u;
	tx.odesc.copy = 1u; /* MACH_MSG_VIRTUAL_COPY */
	tx.odesc.type = 1u; /* MACH_MSG_OOL_DESCRIPTOR */
	tx.inline_magic = 0x12345678u;
	tx.client_pid = (uint32_t)sys0(20);
	if (mach_msg7(&tx, 1u, 60u, 0u, 0u, 0u, 0u) != 0) return 0xc5;

	/* Mutate sender page post-send to prove XNU CoW OOL snapshot isolation! */
	w[0] = 0xdeadbeefu;

	struct { struct mach_hdr32 h; uint32_t val; uint8_t tr[8]; } rx_cb, rx_rep;
	memset(&rx_cb, 0, sizeof(rx_cb));
	if (mach_msg7(&rx_cb, 0x102u, 0u, sizeof(rx_cb), cb_port, 1000u, 0u) != 0) return 0xc6;
	if (rx_cb.h.msgh_id != 0x4281 || rx_cb.val != 0xac428100u) return 0xc7;

	memset(&rx_rep, 0, sizeof(rx_rep));
	if (mach_msg7(&rx_rep, 0x102u, 0u, sizeof(rx_rep), rpc_reply, 1000u, 0u) != 0) return 0xc8;
	if (rx_rep.h.msgh_id != 0x4282 || rx_rep.val != 0xac428200u) return 0xc9;

	if (sys3(-12, ctask, ool_va, 4096u) != 0) return 0xca;
	sys2(-18, ctask, bs_port);
	return 0x61;
}

static __attribute__((noinline)) int run_machd(void) {
	/* Part A: Darwin launchd Bootstrap Server + Complex OOL/Port mach_msg + EVFILT_MACHPORT */
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	if (stask == 0u || sreply == 0u) return 0xb0;
	int tpid = -1;
	if (sys2(-46, stask, (uint32_t)&tpid) != 0 || tpid != sys0(20)) return 0xb1;
	uint32_t bs_port = 0u, pset = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb2;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb3;
	if (sys3(-16, stask, 3u, (uint32_t)&pset) != 0 || pset == 0u) return 0xb4;
	if (sys3(-20, stask, bs_port, pset) != 0) return 0xb5;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb6;

	int kq = sys0(362);
	if (kq < 0) return 0xb7;
	struct kevent32 kchg[3];
	kchg[0].ident = pset; kchg[0].filter = -8; kchg[0].flags = 0x0005u; kchg[0].fflags = 0u; kchg[0].data = 0; kchg[0].udata = 0x41u;
	if (sys6(363, (uint32_t)kq, (uint32_t)&kchg[0], 1u, 0u, 0u, 0u) < 0) return 0xb8;

	int32_t ic_cli = 0;
	int cli_pid = sys_fork_pair(&ic_cli);
	if (cli_pid < 0) return 0xb9;
	if (ic_cli) {
		sys1(6, (uint32_t)kq);
		char *cav[3] = { "/bin/sysinfo", "--mcli", (char *)0 };
		char *cev[1] = { (char *)0 };
		sys3e(59, (uint32_t)"/bin/sysinfo", (uint32_t)cav, (uint32_t)cev);
		sys1(1, 0xce);
	}

	struct kevent32 kev[4];
	uint32_t kts[2] = { 2u, 0u };
	int nev = sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)kev, 4u, (uint32_t)kts);
	if (nev < 1 || kev[0].filter != -8 || kev[0].ident != pset || (uint32_t)kev[0].data != bs_port) return 0xba;

	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 pdesc;
		struct mach_ool_desc32 odesc;
		uint32_t inline_magic;
		uint32_t client_pid;
		uint8_t tr[16];
	} rx;
	memset(&rx, 0, sizeof(rx));
	if (mach_msg7(&rx, 0x102u, 0u, sizeof(rx), bs_port, 1000u, 0u) != 0) return 0xbb;
	if (rx.h.msgh_id != 0x4280 || (rx.h.msgh_bits & 0x80000000u) == 0u || rx.desc_cnt != 2u) return 0xbc;
	if (rx.inline_magic != 0x12345678u || rx.client_pid != (uint32_t)cli_pid) return 0xbd;
	if (rx.pdesc.name == 0u || rx.odesc.address < 0x4000u || rx.odesc.size != 4096u) return 0xbe;

	volatile uint32_t *sool = (volatile uint32_t *)rx.odesc.address;
	if (sool[0] != 0x4d414348u || sool[1] != 0x34323821u) return 0xbf;
	for (uint32_t i = 0u; i < 64u; i++) {
		if (sool[4u + i] != 0x42800000u + i) return 0xd0;
	}
	if (!has_sub((const char *)(rx.odesc.address + 512u), 32, "XPC_BOOTSTRAP_OOL_428!\n")) return 0xd1;
	if (sys3(-12, stask, rx.odesc.address, 4096u) != 0) return 0xd2;

	struct { struct mach_hdr32 h; uint32_t val; } msg_out;
	memset(&msg_out, 0, sizeof(msg_out));
	msg_out.h.msgh_bits = 19u; /* COPY_SEND */
	msg_out.h.msgh_size = sizeof(msg_out);
	msg_out.h.msgh_remote_port = rx.pdesc.name;
	msg_out.h.msgh_id = 0x4281;
	msg_out.val = 0xac428100u;
	if (mach_msg7(&msg_out, 1u, sizeof(msg_out), 0u, 0u, 0u, 0u) != 0) return 0xd3;
	sys2(-18, stask, rx.pdesc.name);

	memset(&msg_out, 0, sizeof(msg_out));
	msg_out.h.msgh_bits = 18u; /* MOVE_SEND_ONCE */
	msg_out.h.msgh_size = sizeof(msg_out);
	msg_out.h.msgh_remote_port = rx.h.msgh_remote_port;
	msg_out.h.msgh_id = 0x4282;
	msg_out.val = 0xac428200u;
	if (mach_msg7(&msg_out, 1u, sizeof(msg_out), 0u, 0u, 0u, 0u) != 0) return 0xd4;

	int st_cli = 0;
	sys4(7, (uint32_t)cli_pid, (uint32_t)&st_cli, 0u, 0u);
	if (((st_cli >> 8) & 0xff) != 0x61) return 0xd5;

	/* Part B: Mach Kernel Semaphore (MIG 3418/3419 + Traps -33/-38 across processes via Bootstrap RPC) */
	uint32_t msem = 0u;
	if (mig_semaphore_create(stask, sreply, &msem) != 0 || msem == 0u) return 0xd6;
	if (sys3(-38, msem, 0u, 5000000u) != 49) return 0xd7; /* KERN_OPERATION_TIMED_OUT == 49 */
	int32_t ic_sem = 0;
	int sem_pid = sys_fork_pair(&ic_sem);
	if (sem_pid < 0) return 0xd9;
	if (ic_sem) {
		sys1(6, (uint32_t)kq);
		uint32_t tk = (uint32_t)sys0(-28);
		uint32_t rp = (uint32_t)sys0(-26);
		uint32_t cbs = 0u;
		if (mig_get_bootstrap_port(tk, rp, &cbs) != 0 || cbs == 0u) sys1(1, 0xe1);
		struct { struct mach_hdr32 h; } req_s;
		memset(&req_s, 0, sizeof(req_s));
		req_s.h.msgh_bits = 19u | (21u << 8);
		req_s.h.msgh_size = sizeof(req_s);
		req_s.h.msgh_remote_port = cbs;
		req_s.h.msgh_local_port = rp;
		req_s.h.msgh_id = 0x4283;
		if (mach_msg7(&req_s, 1u, sizeof(req_s), 0u, 0u, 0u, 0u) != 0) sys1(1, 0xe2);
		struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 sem; uint8_t tr[8]; } rep_s;
		memset(&rep_s, 0, sizeof(rep_s));
		if (mach_msg7(&rep_s, 0x102u, 0u, sizeof(rep_s), rp, 1000u, 0u) != 0) sys1(1, 0xe3);
		if (rep_s.h.msgh_id != 0x4284 || (rep_s.h.msgh_bits & 0x80000000u) == 0u || rep_s.desc_cnt != 1u || rep_s.sem.name == 0u) sys1(1, 0xe4);
		if (sys1(-33, rep_s.sem.name) != 0) sys1(1, 0xe5);
		sys2(-18, tk, rep_s.sem.name);
		sys2(-18, tk, cbs);
		sys1(1, 0x62);
	}
	struct { struct mach_hdr32 h; uint8_t tr[8]; } sreq_rx;
	memset(&sreq_rx, 0, sizeof(sreq_rx));
	if (mach_msg7(&sreq_rx, 0x102u, 0u, sizeof(sreq_rx), bs_port, 1000u, 0u) != 0 || sreq_rx.h.msgh_id != 0x4283) return 0xd8;
	struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 sem; } srep_tx;
	memset(&srep_tx, 0, sizeof(srep_tx));
	srep_tx.h.msgh_bits = 0x80000000u | 18u;
	srep_tx.h.msgh_size = sizeof(srep_tx);
	srep_tx.h.msgh_remote_port = sreq_rx.h.msgh_remote_port;
	srep_tx.h.msgh_id = 0x4284;
	srep_tx.desc_cnt = 1u;
	srep_tx.sem.name = msem;
	srep_tx.sem.disposition = 19u;
	srep_tx.sem.type = 0u;
	if (mach_msg7(&srep_tx, 1u, sizeof(srep_tx), 0u, 0u, 0u, 0u) != 0) return 0xe6;
	if (sys3(-38, msem, 2u, 0u) != 0) return 0xda;
	int st_sem = 0;
	sys4(7, (uint32_t)sem_pid, (uint32_t)&st_sem, 0u, 0u);
	if (((st_sem >> 8) & 0xff) != 0x62) return 0xdb;
	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	if (mig_semaphore_destroy(stask, sreply, msem) != 0) return 0xdc;
	sys2(-18, stask, msem);

	/* Part C: Unified kqueue EVFILT_VNODE (-4: WRITE|ATTRIB|DELETE) + EVFILT_TIMER (-7: NOTE_NSECONDS) */
	sys1(10, (uint32_t)"/tmp/watch428.log");
	int wfd = sys3e(5, (uint32_t)"/tmp/watch428.log", 0x0602u, 0600u);
	if (wfd < 0) return 0xdd;
	kchg[0].ident = pset; kchg[0].filter = -8; kchg[0].flags = 0x0002u; kchg[0].fflags = 0u; kchg[0].data = 0; kchg[0].udata = 0u;
	kchg[1].ident = (uint32_t)wfd; kchg[1].filter = -4; kchg[1].flags = 0x0025u; kchg[1].fflags = 0x003fu; kchg[1].data = 0; kchg[1].udata = 0x42u;
	kchg[2].ident = 0x428u; kchg[2].filter = -7; kchg[2].flags = 0x0015u; kchg[2].fflags = 0x0004u; kchg[2].data = 10000000; kchg[2].udata = 0x43u;
	if (sys6(363, (uint32_t)kq, (uint32_t)kchg, 3u, 0u, 0u, 0u) < 0) return 0xde;

	write_all(wfd, "VNODE_428!\n", 11);
	if (sys3e(124, (uint32_t)wfd, 0644u, 0u) != 0) return 0xdf;
	if (sys3e(10, (uint32_t)"/tmp/watch428.log", 0u, 0u) != 0) return 0xe0;

	uint32_t vn_ff = 0u;
	int got_tmr = 0;
	for (int r = 0; r < 20 && ((vn_ff & 0x0bu) != 0x0bu || !got_tmr); r++) {
		struct kevent32 evs[4];
		uint32_t ts2[2] = { 0u, 50000000u };
		int n = sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)evs, 4u, (uint32_t)ts2);
		for (int i = 0; i < n; i++) {
			if (evs[i].filter == -4 && evs[i].ident == (uint32_t)wfd) vn_ff |= evs[i].fflags;
			if (evs[i].filter == -7 && evs[i].ident == 0x428u) got_tmr = 1;
		}
	}
	sys1(6, (uint32_t)wfd);
	sys1(6, (uint32_t)kq);
	if (!got_tmr || (vn_ff & 0x0bu) != 0x0bu) return 0xe3;

	sys3(-20, stask, bs_port, 0u);
	sys2(-18, stask, pset);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);
	cputs("MACH_BS_OOL_VNODE_OK!");
	return 0xa8;
}


static int mig_make_memory_entry(uint32_t task_self, uint32_t reply_port, uint32_t src_va, uint32_t sz, uint32_t perm, uint32_t *out_entry) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 par;
		uint8_t ndr[8];
		uint32_t size_lo;
		uint32_t size_hi;
		uint32_t off_lo;
		uint32_t off_hi;
		uint32_t perm;
	} req;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 obj;
		uint8_t ndr[8];
		uint32_t size_lo;
		uint32_t size_hi;
		uint8_t tr[8];
	} rep;
	#pragma pack(pop)
	memset(&req, 0, sizeof(req));
	req.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	req.h.msgh_size = 68u;
	req.h.msgh_remote_port = task_self;
	req.h.msgh_local_port = reply_port;
	req.h.msgh_id = 4817;
	req.desc_cnt = 1u;
	req.par.name = 0u;
	req.par.disposition = 19u;
	req.par.type = 0u;
	req.ndr[4] = 1u;
	req.size_lo = sz;
	req.off_lo = src_va;
	req.perm = perm;
	memset(&rep, 0, sizeof(rep));
	/* Send req then receive rep in two steps or copy into union */
	union { typeof(req) q; typeof(rep) p; } u;
	memcpy(&u.q, &req, sizeof(req));
	if (mach_msg7(&u, 0x113u, 68u, 64u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 4917 || (u.p.h.msgh_bits & 0x80000000u) == 0u || u.p.desc_cnt != 1u || u.p.obj.name == 0u || u.p.size_lo != sz) return -2;
	*out_entry = u.p.obj.name;
	return 0;
}

static int mig_vm_map_entry(uint32_t task_self, uint32_t reply_port, uint32_t mem_port, uint32_t sz, uint32_t prot, uint32_t *out_va) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 obj;
		uint8_t ndr[8];
		uint32_t address;
		uint32_t size;
		uint32_t mask;
		int32_t  flags;
		uint32_t off_lo;
		uint32_t off_hi;
		uint32_t copy;
		uint32_t cur_prot;
		uint32_t max_prot;
		uint32_t inherit;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t address;
		uint8_t tr[8];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	u.q.h.msgh_size = 88u;
	u.q.h.msgh_remote_port = task_self;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 4811;
	u.q.desc_cnt = 1u;
	u.q.obj.name = mem_port;
	u.q.obj.disposition = 19u;
	u.q.obj.type = 0u;
	u.q.ndr[4] = 1u;
	u.q.size = sz;
	u.q.flags = 1; /* VM_FLAGS_ANYWHERE */
	u.q.copy = 0u;
	u.q.cur_prot = prot;
	u.q.max_prot = prot;
	u.q.inherit = 1u;
	if (mach_msg7(&u, 0x113u, 88u, 48u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 4911 || u.p.ret != 0 || u.p.address < 0x4000u) return -2;
	*out_va = u.p.address;
	return 0;
}

static int mig_vm_remap_shared(uint32_t task_self, uint32_t reply_port, uint32_t src_task, uint32_t src_va, uint32_t sz, uint32_t *out_va) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 st;
		uint8_t ndr[8];
		uint32_t target_addr;
		uint32_t size;
		uint32_t mask;
		int32_t  flags;
		uint32_t src_addr;
		uint32_t copy;
		uint32_t inherit;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t target_addr;
		uint32_t cur_prot;
		uint32_t max_prot;
		uint8_t tr[8];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	u.q.h.msgh_size = 76u;
	u.q.h.msgh_remote_port = task_self;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 4813;
	u.q.desc_cnt = 1u;
	u.q.st.name = src_task;
	u.q.st.disposition = 19u;
	u.q.st.type = 0u;
	u.q.ndr[4] = 1u;
	u.q.size = sz;
	u.q.flags = 1; /* VM_FLAGS_ANYWHERE */
	u.q.src_addr = src_va;
	u.q.copy = 0u; /* shared physical pages! */
	u.q.inherit = 1u;
	if (mach_msg7(&u, 0x113u, 76u, 56u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 4913 || u.p.ret != 0 || u.p.target_addr < 0x4000u) return -2;
	*out_va = u.p.target_addr;
	return 0;
}

static int mig_task_set_exc_ports(uint32_t task_self, uint32_t reply_port, uint32_t exc_port, uint32_t mask, int32_t behavior, int32_t flavor) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 ep;
		uint8_t ndr[8];
		uint32_t exc_mask;
		int32_t  behavior;
		int32_t  new_flavor;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[8];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	u.q.h.msgh_size = 60u;
	u.q.h.msgh_remote_port = task_self;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3413;
	u.q.desc_cnt = 1u;
	u.q.ep.name = exc_port;
	u.q.ep.disposition = 19u;
	u.q.ep.type = 0u;
	u.q.ndr[4] = 1u;
	u.q.exc_mask = mask;
	u.q.behavior = behavior;
	u.q.new_flavor = flavor;
	if (mach_msg7(&u, 0x113u, 60u, 44u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3513 || u.p.ret != 0) return -2;
	return 0;
}

static int mig_thread_get_arm_state(uint32_t th_port, uint32_t reply_port, uint32_t regs_out[17]) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		uint32_t regs[17];
		uint8_t tr[8];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 40u;
	u.q.h.msgh_remote_port = th_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3603;
	u.q.ndr[4] = 1u;
	u.q.flavor = 1;
	u.q.cnt = 17u;
	if (mach_msg7(&u, 0x113u, 40u, 116u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3703 || u.p.ret != 0 || u.p.cnt != 17u) return -2;
	for (int i = 0; i < 17; i++) regs_out[i] = u.p.regs[i];
	return 0;
}

static int mig_thread_set_arm_state(uint32_t th_port, uint32_t reply_port, const uint32_t regs_in[17]) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
		uint32_t regs[17];
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[8];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 108u;
	u.q.h.msgh_remote_port = th_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3604;
	u.q.ndr[4] = 1u;
	u.q.flavor = 1;
	u.q.cnt = 17u;
	for (int i = 0; i < 17; i++) u.q.regs[i] = regs_in[i];
	if (mach_msg7(&u, 0x113u, 108u, 44u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3704 || u.p.ret != 0) return -2;
	return 0;
}

static inline void sys_icache_inv(uint32_t va, uint32_t len) {
	register uint32_t r0 __asm__("r0") = va;
	register uint32_t r1 __asm__("r1") = len;
	register uint32_t r3 __asm__("r3") = 0u;
	register uint32_t r12 __asm__("r12") = 0x80000000u;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1), "+r"(r3), "+r"(r12) :: "r2", "memory", "cc");
}

static __attribute__((noinline)) uint32_t call_jit2(uint32_t fn_va, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn_va;
	__asm__ volatile(
		"adr lr, 1f; bx r12; 1:"
		: "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "r9", "lr", "memory", "cc"
	);
	return r0;
}

static __attribute__((noinline)) uint32_t trigger_rx_write_fault(uint32_t rx_va) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0xbad00000u;
	register uint32_t r2 __asm__("r2") = rx_va;
	__asm__ volatile(
		"str r1, [r2, #0]; nop"
		: "+r"(r0), "+r"(r1), "+r"(r2)
		:
		: "memory", "cc"
	);
	return r0;
}

static __attribute__((noinline)) int run_jcli(void) {
	uint32_t tk = (uint32_t)sys0(-28);
	uint32_t rp = (uint32_t)sys0(-26);
	if (tk == 0u || rp == 0u) return 0xc0;
	uint32_t bs = 0u;
	if (mig_get_bootstrap_port(tk, rp, &bs) != 0 || bs == 0u) return 0xc1;

	struct { struct mach_hdr32 h; } req;
	memset(&req, 0, sizeof(req));
	req.h.msgh_bits = 19u | (21u << 8);
	req.h.msgh_size = sizeof(req);
	req.h.msgh_remote_port = bs;
	req.h.msgh_local_port = rp;
	req.h.msgh_id = 0x4291;
	if (mach_msg7(&req, 1u, sizeof(req), 0u, 0u, 0u, 0u) != 0) return 0xc2;

	struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 mem; uint8_t tr[8]; } rep;
	memset(&rep, 0, sizeof(rep));
	if (mach_msg7(&rep, 0x102u, 0u, sizeof(rep), rp, 1000u, 0u) != 0) return 0xc3;
	if (rep.h.msgh_id != 0x4292 || (rep.h.msgh_bits & 0x80000000u) == 0u || rep.desc_cnt != 1u || rep.mem.name == 0u) return 0xc4;

	uint32_t cva = 0u;
	if (mig_vm_map_entry(tk, rp, rep.mem.name, 4096u, 3u, &cva) != 0) return 0xc5;
	volatile uint32_t *shm = (volatile uint32_t *)cva;
	if (shm[0] != 0x4d454d39u || shm[1] != 0x52454d50u) return 0xc6;
	for (uint32_t i = 0u; i < 64u; i++) {
		shm[16u + i] = (shm[16u + i] ^ 0x00429000u) + 3u;
	}
	shm[2] = 0x4a434c49u; /* "JCLI" live zero-copy write visible in parent! */
	__asm__ volatile("dmb sy" ::: "memory");

	sys3(-12, tk, cva, 4096u);
	sys2(-18, tk, rep.mem.name);
	sys2(-18, tk, bs);
	sys2(-18, tk, rp);
	return 0x69;
}

static __attribute__((noinline)) int run_jitd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	if (stask == 0u || sreply == 0u) return 0xb0;

	/* Part A: mach_vm_remap_external (4813) + _mach_make_memory_entry (4817) + cross-execve mach_vm_map_external (4811) */
	uint32_t sh_va = 0u;
	if (sys4(-10, stask, (uint32_t)&sh_va, 4096u, 1u) != 0 || sh_va < 0x4000u) return 0xb1;
	volatile uint32_t *shm = (volatile uint32_t *)sh_va;
	shm[0] = 0x4d454d39u; /* "MEM9" */
	shm[1] = 0u;
	shm[2] = 0u;
	for (uint32_t i = 0u; i < 64u; i++) shm[16u + i] = 0x10000000u + i;
	__asm__ volatile("dmb sy" ::: "memory");

	uint32_t alias_va = 0u;
	if (mig_vm_remap_shared(stask, sreply, stask, sh_va, 4096u, &alias_va) != 0 || alias_va == sh_va) return 0xb2;
	volatile uint32_t *alias = (volatile uint32_t *)alias_va;
	if (alias[0] != 0x4d454d39u) return 0xb3;
	alias[1] = 0x52454d50u; /* "REMP" written via remapped VA -> must appear immediately at sh_va! */
	__asm__ volatile("dmb sy" ::: "memory");
	if (shm[1] != 0x52454d50u) return 0xb4;
	if (sys3(-12, stask, alias_va, 4096u) != 0) return 0xb5;

	uint32_t mem_port = 0u;
	if (mig_make_memory_entry(stask, sreply, sh_va, 4096u, 0x400003u, &mem_port) != 0 || mem_port == 0u) return 0xb6;

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb7;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb8;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb9;

	int32_t ic_jc = 0;
	int jc_pid = sys_fork_pair(&ic_jc);
	if (jc_pid < 0) return 0xba;
	if (ic_jc) {
		char *jav[3] = { "/bin/sysinfo", "--jcli", (char *)0 };
		char *jev[1] = { (char *)0 };
		sys3e(59, (uint32_t)"/bin/sysinfo", (uint32_t)jav, (uint32_t)jev);
		sys1(1, 0xee);
	}

	struct { struct mach_hdr32 h; uint8_t tr[8]; } rx_q;
	memset(&rx_q, 0, sizeof(rx_q));
	if (mach_msg7(&rx_q, 0x102u, 0u, sizeof(rx_q), bs_port, 1000u, 0u) != 0 || rx_q.h.msgh_id != 0x4291) return 0xbb;
	struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 mem; } tx_p;
	memset(&tx_p, 0, sizeof(tx_p));
	tx_p.h.msgh_bits = 0x80000000u | 18u; /* COMPLEX | MOVE_SEND_ONCE */
	tx_p.h.msgh_size = sizeof(tx_p);
	tx_p.h.msgh_remote_port = rx_q.h.msgh_remote_port;
	tx_p.h.msgh_id = 0x4292;
	tx_p.desc_cnt = 1u;
	tx_p.mem.name = mem_port;
	tx_p.mem.disposition = 19u; /* COPY_SEND */
	tx_p.mem.type = 0u;
	if (mach_msg7(&tx_p, 1u, sizeof(tx_p), 0u, 0u, 0u, 0u) != 0) return 0xbc;

	int st_jc = 0;
	sys4(7, (uint32_t)jc_pid, (uint32_t)&st_jc, 0u, 0u);
	if (((st_jc >> 8) & 0xff) != 0x69) return 0xbd;
	if (shm[2] != 0x4a434c49u) return 0xbe;
	for (uint32_t i = 0u; i < 64u; i++) {
		if (shm[16u + i] != (((0x10000000u + i) ^ 0x00429000u) + 3u)) return 0xbf;
	}
	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	sys2(-18, stask, mem_port);
	sys3(-12, stask, sh_va, 4096u);
	sys2(-18, stask, bs_port);

	/* Part B: Strict W^X Dynamic ARM32 Code Synthesis (RW -> emit -> mach_vm_protect RX -> sys_icache_invalidate -> execute) */
	uint32_t jit_va = 0u;
	if (sys4(-10, stask, (uint32_t)&jit_va, 4096u, 1u) != 0 || jit_va < 0x4000u) return 0xd0;
	volatile uint32_t *jcode = (volatile uint32_t *)jit_va;
	jcode[0] = 0xe0800181u; /* add r0, r0, r1, lsl #3 */
	jcode[1] = 0xe280002au; /* add r0, r0, #42        */
	jcode[2] = 0xe2200442u; /* eor r0, r0, #0x42000000 */
	jcode[3] = 0xe12fff1eu; /* bx lr                  */
	__asm__ volatile("dmb sy" ::: "memory");

	/* Transition RW (3) -> strict RX (5 = VM_PROT_READ | VM_PROT_EXECUTE, W^X!) via _kernelrpc_mach_vm_protect_trap (-14) */
	if (sys5(-14, stask, jit_va, 4096u, 0u, 5u) != 0) return 0xd1;
	sys_icache_inv(jit_va, 64u);

	if (call_jit2(jit_va, 100u, 7u) != 0x420000c6u) return 0xd2;
	if (call_jit2(jit_va, 5u, 10u) != 0x4200007fu) return 0xd3;

	/* Part C: Native Darwin Mach Exception Server (3413 + 2401/2501 + 3603/3604) Catching & Recovering W^X EXC_BAD_ACCESS */
	uint32_t exc_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&exc_port) != 0 || exc_port == 0u) return 0xd4;
	if (sys4(-21, stask, exc_port, exc_port, 20u) != 0) return 0xd5;
	/* Register EXC_MASK_BAD_ACCESS (2), EXCEPTION_DEFAULT (1), ARM_THREAD_STATE (1) */
	if (mig_task_set_exc_ports(stask, sreply, exc_port, 2u, 1, 1) != 0) return 0xd6;

	int32_t ic_flt = 0;
	int flt_pid = sys_fork_pair(&ic_flt);
	if (flt_pid < 0) return 0xd7;
	if (ic_flt) {
		/* Child inherits both RX jit_va and EXC_BAD_ACCESS -> exc_port!
		 * Writing to RX-only jit_va triggers hardware MMU permission fault -> EXC_BAD_ACCESS! */
		uint32_t tok = trigger_rx_write_fault(jit_va);
		if (tok != 0x4290cafeu) sys1(1, 0xe1);
		/* Verify RX code page stayed uncorrupted and still executes cleanly! */
		if (*(volatile uint32_t *)jit_va != 0xe0800181u) sys1(1, 0xe2);
		if (call_jit2(jit_va, 100u, 7u) != 0x420000c6u) sys1(1, 0xe3);
		sys1(1, 0x6a);
	}

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 th_port;
		struct mach_port_desc32 tk_port;
		uint8_t ndr[8];
		int32_t exception;
		uint32_t code_cnt;
		int32_t code[2];
		uint8_t tr[16];
	} exc_req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
	} exc_rep;
	#pragma pack(pop)

	memset(&exc_req, 0, sizeof(exc_req));
	if (mach_msg7(&exc_req, 0x102u, 0u, sizeof(exc_req), exc_port, 1500u, 0u) != 0) return 0xd8;
	if (exc_req.h.msgh_id != 2401 || (exc_req.h.msgh_bits & 0x80000000u) == 0u || exc_req.desc_cnt != 2u) return 0xd9;
	/* EXC_BAD_ACCESS == 1, code[0] == KERN_PROTECTION_FAILURE (2), code[1] == jit_va */
	if (exc_req.exception != 1 || exc_req.code_cnt != 2u || exc_req.code[0] != 2 || (uint32_t)exc_req.code[1] != jit_va) return 0xda;

	uint32_t regs[17];
	memset(regs, 0, sizeof(regs));
	if (mig_thread_get_arm_state(exc_req.th_port.name, sreply, regs) != 0) return 0xdb;
	/* Verify faulting instruction at regs[15] (PC) is "str r1, [r2, #0]" (0xe5821000) and r2 == jit_va! */
	if (*(uint32_t *)regs[15] != 0xe5821000u || regs[2] != jit_va) return 0xdc;

	/* Advance faulting thread PC += 4 past str instruction and inject recovery token 0x4290cafe into r0! */
	regs[0] = 0x4290cafeu;
	regs[15] += 4u;
	if (mig_thread_set_arm_state(exc_req.th_port.name, sreply, regs) != 0) return 0xdd;

	memset(&exc_rep, 0, sizeof(exc_rep));
	exc_rep.h.msgh_bits = 18u; /* MOVE_SEND_ONCE */
	exc_rep.h.msgh_size = 36u;
	exc_rep.h.msgh_remote_port = exc_req.h.msgh_remote_port;
	exc_rep.h.msgh_id = 2501;
	exc_rep.ndr[4] = 1u;
	exc_rep.ret = 0; /* KERN_SUCCESS -> resume faulting thread! */
	if (mach_msg7(&exc_rep, 1u, 36u, 0u, 0u, 0u, 0u) != 0) return 0xde;

	sys2(-18, stask, exc_req.th_port.name);
	sys2(-18, stask, exc_req.tk_port.name);

	int st_flt = 0;
	sys4(7, (uint32_t)flt_pid, (uint32_t)&st_flt, 0u, 0u);
	if (((st_flt >> 8) & 0xff) != 0x6a) return 0xdf;

	/* Clear task exception port and clean up */
	(void)mig_task_set_exc_ports(stask, sreply, 0u, 2u, 1, 1);
	sys3(-12, stask, jit_va, 4096u);
	sys2(-18, stask, exc_port);
	sys2(-18, stask, sreply);

	cputs("MACH_EXC_REMAP_JIT_OK!");
	return 0xa9;
}


#include "libxnu430_inc.h"

static inline int32_t sys7(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80" : "+r"(r0), "+r"(r1) : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r12) : "memory", "cc");
	return (int32_t)r0;
}

static __attribute__((noinline)) uint32_t call_fn0(uint32_t fn_va) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r12 __asm__("r12") = fn_va;
	__asm__ volatile(
		"adr lr, 1f; bx r12; 1:"
		: "+r"(r0), "+r"(r12)
		:
		: "r1", "r2", "r3", "r9", "lr", "memory", "cc"
	);
	return r0;
}

/* #430 MIG 200: host_info(HOST_BASIC_INFO = 1, count = 12) */
static __attribute__((noinline)) int mig_host_basic_info(uint32_t host_port, uint32_t reply_port, int32_t out_info[12]) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		int32_t info[12];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 40u;
	u.q.h.msgh_remote_port = host_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 200;
	u.q.ndr[4] = 1u;
	u.q.flavor = 1;
	u.q.cnt = 12u;
	if (mach_msg7(&u, 0x113u, 40u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 300 || u.p.ret != 0 || u.p.cnt < 10u) return -2;
	for (uint32_t i = 0u; i < 12u; i++) out_info[i] = u.p.info[i];
	return 0;
}

/* #430 MIG 3405: task_info_from_user */
static __attribute__((noinline)) int mig_task_info_u32(uint32_t task_port, uint32_t reply_port, int32_t flavor, uint32_t req_cnt, uint32_t *out_cnt, uint32_t *out_words) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		uint32_t words[24];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 40u;
	u.q.h.msgh_remote_port = task_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3405;
	u.q.ndr[4] = 1u;
	u.q.flavor = flavor;
	u.q.cnt = req_cnt;
	if (mach_msg7(&u, 0x113u, 40u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3505 || u.p.ret != 0 || u.p.cnt == 0u || u.p.cnt > 24u) return -2;
	*out_cnt = u.p.cnt;
	for (uint32_t i = 0u; i < u.p.cnt; i++) out_words[i] = u.p.words[i];
	return 0;
}

/* #430 MIG 3402: task_threads_from_user (MACH_MSG_OOL_PORTS_DESCRIPTOR = 2) */
static __attribute__((noinline)) int mig_task_threads(uint32_t task_port, uint32_t reply_port, uint32_t *out_addr, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
	} req;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		uint32_t ool_addr;
		uint32_t ool_cnt;
		uint8_t deallocate;
		uint8_t copy;
		uint8_t disposition;
		uint8_t type;
		uint8_t ndr[8];
		uint32_t act_cnt;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 24u;
	u.q.h.msgh_remote_port = task_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3402;
	if (mach_msg7(&u, 0x113u, 24u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3502 || (u.p.h.msgh_bits & 0x80000000u) == 0u || u.p.desc_cnt != 1u || u.p.type != 2u) return -2;
	if (u.p.ool_addr == 0u || u.p.ool_cnt == 0u || u.p.ool_cnt != u.p.act_cnt) return -3;
	*out_addr = u.p.ool_addr;
	*out_cnt = u.p.act_cnt;
	return 0;
}

/* #430 MIG 4816: mach_vm_region (VM_REGION_BASIC_INFO_64 = 9, count = 10) */
static __attribute__((noinline)) int mig_vm_region_basic64(uint32_t task_port, uint32_t reply_port, uint32_t *inout_addr, uint32_t *out_size, int32_t *out_prot, int32_t *out_max_prot) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		uint32_t address;
		int32_t flavor;
		uint32_t info_cnt;
	} req;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 obj;
		uint8_t ndr[8];
		uint32_t address;
		uint32_t size;
		uint32_t info_cnt;
		int32_t info[10];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 44u;
	u.q.h.msgh_remote_port = task_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 4816;
	u.q.ndr[4] = 1u;
	u.q.address = *inout_addr;
	u.q.flavor = 9;
	u.q.info_cnt = 10u;
	if (mach_msg7(&u, 0x113u, 44u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 4916 || (u.p.h.msgh_bits & 0x80000000u) == 0u || u.p.desc_cnt != 1u || u.p.info_cnt < 9u) return -2;
	if (u.p.obj.name != 0u) sys2(-18, task_port, u.p.obj.name);
	*inout_addr = u.p.address;
	*out_size = u.p.size;
	*out_prot = u.p.info[0];
	*out_max_prot = u.p.info[1];
	return 0;
}

/* #430 Part A: dyld-grade Mach-O MH_DYLIB loader (LC_SEGMENT + LC_DYLD_INFO_ONLY Rebase VM + LC_SYMTAB + W^X) */
struct macho_dylib_handle {
	uint32_t task;
	uint32_t base_va;
	uint32_t span_size;
	uint32_t slide;
	uint32_t seg_va[4];
	uint32_t seg_sz[4];
	uint32_t nsegs;
	uint32_t sym_va;
	uint32_t nsyms;
	uint32_t str_va;
	uint32_t strsize;
};

static uint32_t read_uleb128(const uint8_t **pp, const uint8_t *end) {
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

static uint8_t g_dl_fbuf[16384] __attribute__((aligned(16)));

static __attribute__((noinline)) int dlopen_macho(uint32_t task_port, const char *path, uint32_t fixed_va, struct macho_dylib_handle *out_h) {
	memset(out_h, 0, sizeof(*out_h));
	int fd = sys3e(5, (uint32_t)path, 0u, 0u);
	if (fd < 0) return -1;
	uint8_t *fbuf = g_dl_fbuf;
	int flen = 0;
	while (flen < 16384) {
		int nr = sys3e(3, (uint32_t)fd, (uint32_t)(fbuf + flen), (uint32_t)(16384 - flen));
		if (nr <= 0) break;
		flen += nr;
	}
	sys1(6, (uint32_t)fd);
	if (flen < 128) return -3;

	const uint32_t *hdr = (const uint32_t *)fbuf;
	/* MH_MAGIC = 0xfeedface, CPU_TYPE_ARM = 12, MH_DYLIB = 6 */
	if (hdr[0] != 0xfeedfaceu || hdr[1] != 12u || hdr[3] != 6u) {
		return -4;
	}
	uint32_t ncmds = hdr[4];
	struct seg_desc { uint32_t vmaddr, vmsize, fileoff, filesize, maxprot, initprot; } segs[4];
	uint32_t nsegs = 0u, min_va = 0xffffffffu, max_va = 0u;
	uint32_t rebase_off = 0u, rebase_sz = 0u;
	uint32_t symoff = 0u, nsyms = 0u, stroff = 0u, strsize = 0u;
	int linkedit_seg = -1;

	uint32_t off = 28u;
	for (uint32_t i = 0u; i < ncmds && off + 8u <= (uint32_t)flen; i++) {
		const uint32_t *lc = (const uint32_t *)(fbuf + off);
		uint32_t cmd = lc[0], cmdsz = lc[1];
		if (cmdsz < 8u || off + cmdsz > (uint32_t)flen) break;
		if (cmd == 1u && nsegs < 4u) { /* LC_SEGMENT */
			const char *sname = (const char *)(lc + 2);
			segs[nsegs].vmaddr   = lc[6];
			segs[nsegs].vmsize   = (lc[7] + 4095u) & ~4095u;
			segs[nsegs].fileoff  = lc[8];
			segs[nsegs].filesize = lc[9];
			segs[nsegs].maxprot  = lc[10];
			segs[nsegs].initprot = lc[11];
			if (segs[nsegs].vmaddr < min_va) min_va = segs[nsegs].vmaddr;
			if (segs[nsegs].vmaddr + segs[nsegs].vmsize > max_va) max_va = segs[nsegs].vmaddr + segs[nsegs].vmsize;
			if (sname[0] == '_' && sname[2] == 'L') linkedit_seg = (int)nsegs;
			nsegs++;
		} else if (cmd == 0x22u || cmd == 0x80000022u) { /* LC_DYLD_INFO[_ONLY] */
			rebase_off = lc[2];
			rebase_sz  = lc[3];
		} else if (cmd == 2u) { /* LC_SYMTAB */
			symoff  = lc[2];
			nsyms   = lc[3];
			stroff  = lc[4];
			strsize = lc[5];
		}
		off += cmdsz;
	}
	if (nsegs < 2u || max_va <= min_va || linkedit_seg < 0 || nsyms == 0u) {
		return -5;
	}

	uint32_t span = max_va - min_va;
	uint32_t map_va = fixed_va;
	uint32_t flags = (fixed_va == 0u) ? 1u : 0u;
	if (sys4(-10, task_port, (uint32_t)&map_va, span, flags) != 0 || map_va < 0x4000u) {
		return -6;
	}
	uint32_t slide = map_va - min_va;

	for (uint32_t s = 0u; s < nsegs; s++) {
		uint32_t dst = segs[s].vmaddr + slide;
		out_h->seg_va[s] = dst;
		out_h->seg_sz[s] = segs[s].vmsize;
		uint32_t fsz = segs[s].filesize;
		if (segs[s].fileoff + fsz > (uint32_t)flen) {
			if (segs[s].fileoff < (uint32_t)flen) fsz = (uint32_t)flen - segs[s].fileoff;
			else fsz = 0u;
		}
		if (fsz > segs[s].vmsize) fsz = segs[s].vmsize;
		if (fsz > 0u) memcpy((void *)dst, fbuf + segs[s].fileoff, fsz);
	}

	/* Run Apple dyld Rebase Bytecode VM for arbitrary ASLR slide! */
	if (rebase_sz > 0u && rebase_off + rebase_sz <= (uint32_t)flen) {
		const uint8_t *p = fbuf + rebase_off;
		const uint8_t *end = p + rebase_sz;
		uint32_t cur_seg = 0u, cur_off = 0u, rtype = 1u, done = 0u;
		while (p < end && !done) {
			uint8_t op = *p & 0xf0u;
			uint8_t imm = *p & 0x0fu;
			p++;
			switch (op) {
			case 0x00u: done = 1u; break; /* REBASE_OPCODE_DONE */
			case 0x10u: rtype = imm; break; /* REBASE_OPCODE_SET_TYPE_IMM */
			case 0x20u: cur_seg = imm; cur_off = read_uleb128(&p, end); break;
			case 0x30u: cur_off += read_uleb128(&p, end); break;
			case 0x40u: cur_off += (uint32_t)imm * 4u; break;
			case 0x50u:
				for (uint32_t k = 0u; k < (uint32_t)imm; k++) {
					if (rtype == 1u && cur_seg < nsegs) *(uint32_t *)(out_h->seg_va[cur_seg] + cur_off) += slide;
					cur_off += 4u;
				}
				break;
			case 0x60u: {
				uint32_t cnt = read_uleb128(&p, end);
				for (uint32_t k = 0u; k < cnt; k++) {
					if (rtype == 1u && cur_seg < nsegs) *(uint32_t *)(out_h->seg_va[cur_seg] + cur_off) += slide;
					cur_off += 4u;
				}
				break;
			}
			case 0x70u:
				if (rtype == 1u && cur_seg < nsegs) *(uint32_t *)(out_h->seg_va[cur_seg] + cur_off) += slide;
				cur_off += 4u + read_uleb128(&p, end);
				break;
			case 0x80u: {
				uint32_t cnt = read_uleb128(&p, end);
				uint32_t skip = read_uleb128(&p, end);
				for (uint32_t k = 0u; k < cnt; k++) {
					if (rtype == 1u && cur_seg < nsegs) *(uint32_t *)(out_h->seg_va[cur_seg] + cur_off) += slide;
					cur_off += 4u + skip;
				}
				break;
			}
			default: done = 1u; break;
			}
		}
	}
	__asm__ volatile("dmb sy" ::: "memory");

	/* Apply strict W^X segment protections (__TEXT -> RX=5 + PoU icache sync, __DATA -> RW=3, __LINKEDIT -> RO=1) */
	for (uint32_t s = 0u; s < nsegs; s++) {
		uint32_t prot = segs[s].initprot & 7u;
		if (sys5(-14, task_port, out_h->seg_va[s], out_h->seg_sz[s], 0u, prot) != 0) {
			sys3(-12, task_port, map_va, span);
				return -7;
		}
		if ((prot & 4u) != 0u) sys_icache_inv(out_h->seg_va[s], out_h->seg_sz[s]);
	}

	uint32_t le_base = out_h->seg_va[linkedit_seg];
	uint32_t le_foff = segs[linkedit_seg].fileoff;
	out_h->task      = task_port;
	out_h->base_va   = map_va;
	out_h->span_size = span;
	out_h->slide     = slide;
	out_h->nsegs     = nsegs;
	out_h->sym_va    = le_base + (symoff - le_foff);
	out_h->nsyms     = nsyms;
	out_h->str_va    = le_base + (stroff - le_foff);
	out_h->strsize   = strsize;

	return 0;
}

static __attribute__((noinline)) uint32_t dlsym_macho(const struct macho_dylib_handle *h, const char *name) {
	#pragma pack(push, 1)
	struct nlist32 { uint32_t n_strx; uint8_t n_type; uint8_t n_sect; uint16_t n_desc; uint32_t n_value; };
	#pragma pack(pop)
	const struct nlist32 *syms = (const struct nlist32 *)h->sym_va;
	const char *strs = (const char *)h->str_va;
	for (uint32_t i = 0u; i < h->nsyms; i++) {
		if ((syms[i].n_type & 0x0fu) != 0x0fu) continue; /* N_SECT | N_EXT */
		if (syms[i].n_strx >= h->strsize) continue;
		const char *s = strs + syms[i].n_strx;
		if (s[0] == '_' && streq(s + 1, name)) return syms[i].n_value + h->slide;
		if (streq(s, name)) return syms[i].n_value + h->slide;
	}
	return 0u;
}

static __attribute__((noinline)) int dlclose_macho(struct macho_dylib_handle *h) {
	if (h->base_va == 0u || h->span_size == 0u) return -1;
	int rc = sys3(-12, h->task, h->base_va, h->span_size);
	memset(h, 0, sizeof(*h));
	return rc;
}

/* Worker pthread for live MIG 3402 task_threads_from_user OOL_PORTS introspection */
static volatile uint32_t g_dl_worker_ready = 0u;
static volatile uint32_t g_dl_worker_stop  = 0u;
static volatile uint32_t g_dl_worker_done  = 0u;
static uint8_t g_dl_worker_stack[4096] __attribute__((aligned(16)));

static void dl_worker_thread(void) {
	__atomic_store_n(&g_dl_worker_ready, 1u, __ATOMIC_SEQ_CST);
	sys4(516, 0x0101u, (uint32_t)&g_dl_worker_ready, 0u, 0u);
	while (__atomic_load_n(&g_dl_worker_stop, __ATOMIC_SEQ_CST) == 0u) {
		sys5(515, 1u, (uint32_t)&g_dl_worker_stop, 0u, 0u, 50000u);
	}
	__atomic_store_n(&g_dl_worker_done, 1u, __ATOMIC_SEQ_CST);
	sys4(516, 0x0101u, (uint32_t)&g_dl_worker_done, 0u, 0u);
	sys4(361, 0u, 0u, 0u, 0u);
	for (;;) {}
}

__attribute__((naked)) static void dl_pthread_tramp(void) {
	__asm__ volatile("b _dl_worker_thread\n\t");
}

/* #430 Part C: Interactive PTY/TCP6 System Introspection Shell (--dlsh) */
static __attribute__((noinline)) int run_dlsh(void) {
	uint32_t tk = (uint32_t)sys0(-28);
	uint32_t rp = (uint32_t)sys0(-26);
	uint32_t hp = (uint32_t)sys0(-29);
	if (tk == 0u || rp == 0u || hp == 0u) return 0xe0;

	struct macho_dylib_handle dlh;
	if (dlopen_macho(tk, "/tmp/libxnu430.dylib", 0u, &dlh) != 0) return 0xe1;
	uint32_t fn_add = dlsym_macho(&dlh, "xnu430_dylib_add");
	if (fn_add == 0u) return 0xe2;

	write_all(1, "DLSH_READY\n", 11);
	char line[64];
	int llen = 0;
	for (;;) {
		char ch = 0;
		int nr = sys3e(3, 0u, (uint32_t)&ch, 1u);
		if (nr <= 0) break;
		if (ch == '\n' || ch == '\r') {
			line[llen] = 0;
			if (streq(line, "hostinfo")) {
				int32_t hi[12];
				uint32_t tw[24], tcnt = 0u;
				if (mig_host_basic_info(hp, rp, hi) == 0 &&
				    mig_task_info_u32(tk, rp, 20, 20u, &tcnt, tw) == 0) {
					uint32_t rss = (tcnt == 9u) ? tw[1] : tw[2];
					char out[64];
					char *p = fmt_s(out, "HOST CPU=");
					p = fmt_u32(p, (uint32_t)hi[1]);
					*p++ = '/';
					p = fmt_u32(p, (uint32_t)hi[0]);
					p = fmt_s(p, " TYPE=");
					p = fmt_u32(p, (uint32_t)hi[3]);
					p = fmt_s(p, (rss > 0u) ? " RSS>0\n" : " RSS=0\n");
					write_all(1, out, (int)(p - out));
				}
			} else if (streq(line, "vmmap")) {
				uint32_t tva = dlh.seg_va[0], tsz = 0u;
				uint32_t dva = dlh.seg_va[1], dsz = 0u;
				int32_t tp = 0, tmp = 0, dp = 0, dmp = 0;
				if (mig_vm_region_basic64(tk, rp, &tva, &tsz, &tp, &tmp) == 0 &&
				    mig_vm_region_basic64(tk, rp, &dva, &dsz, &dp, &dmp) == 0) {
					char out[48];
					char *p = fmt_s(out, "VMMAP TEXT=");
					p = fmt_u32(p, (uint32_t)tp);
					p = fmt_s(p, " DATA=");
					p = fmt_u32(p, (uint32_t)dp);
					*p++ = '\n';
					write_all(1, out, (int)(p - out));
				}
			} else if (streq(line, "dlcall")) {
				uint32_t acc = call_jit2(fn_add, 7u, 4u);
				char out[40];
				char *p = fmt_s(out, "DYLIB ACC=");
				p = fmt_u32(p, acc);
				*p++ = '\n';
				write_all(1, out, (int)(p - out));
			} else if (streq(line, "exit")) {
				(void)dlclose_macho(&dlh);
				sys2(-18, tk, hp);
				sys2(-18, tk, rp);
				write_all(1, "DLSH_BYE!\n", 10);
				return 0x56;
			}
			llen = 0;
		} else if (llen < 62) {
			line[llen++] = ch;
		}
	}
	return 0xe3;
}

/* #430 Master Daemon (--sysd): Dual-ASLR MH_DYLIB + Host/Task/Threads/VM-Region + PTY/TCP6 [::1]:12330 */
static __attribute__((noinline)) int run_sysd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	uint32_t shost = (uint32_t)sys0(-29);
	if (stask == 0u || sreply == 0u || shost == 0u) return 0xb0;

	/* 1. Materialize real Clang+ld64 MH_DYLIB to VFS /tmp/libxnu430.dylib */
	(void)sys1(10, (uint32_t)"/tmp/libxnu430.dylib");
	int dfd = sys3e(5, (uint32_t)"/tmp/libxnu430.dylib", 0x0601u, 0755u);
	if (dfd < 0) return 0xb1;
	if (write_all(dfd, (const char *)g_libxnu430_dylib_img, (int)sizeof(g_libxnu430_dylib_img)) < 0) {
		sys1(6, (uint32_t)dfd);
		return 0xb2;
	}
	sys1(6, (uint32_t)dfd);

	/* 2. Reserve a 0x30000 window to place two concurrent slid MH_DYLIB instances at +0x0 and +0x20000! */
	uint32_t rsv_va = 0u;
	if (sys4(-10, stask, (uint32_t)&rsv_va, 0x30000u, 1u) != 0 || rsv_va < 0x4000u) return 0xb3;
	if (sys3(-12, stask, rsv_va, 0x30000u) != 0) return 0xb4;

	struct macho_dylib_handle h1, h2;
	if (dlopen_macho(stask, "/tmp/libxnu430.dylib", rsv_va, &h1) != 0) return 0xb5;
	if (dlopen_macho(stask, "/tmp/libxnu430.dylib", rsv_va + 0x20000u, &h2) != 0) return 0xb6;
	if (h2.slide - h1.slide != 0x20000u) return 0xb7;

	uint32_t add1 = dlsym_macho(&h1, "xnu430_dylib_add");
	uint32_t get1 = dlsym_macho(&h1, "xnu430_dylib_get_acc");
	uint32_t add2 = dlsym_macho(&h2, "xnu430_dylib_add");
	uint32_t get2 = dlsym_macho(&h2, "xnu430_dylib_get_acc");
	if (add1 == 0u || get1 == 0u || add2 == 0u || get2 == 0u || (add2 - add1) != 0x20000u) return 0xb8;

	/* Verify slid vtable dispatch & isolated per-instance __DATA state */
	if (call_fn0(get1) != 0x4300u || call_fn0(get2) != 0x4300u) return 0xb9;
	if (call_jit2(add1, 10u, 5u) != 0x432au) return 0xba; /* 0x4300 + (10*3 + 5 + 7) = 0x432a */
	if (call_fn0(get2) != 0x4300u) return 0xbb;           /* h2 __DATA unaffected! */
	if (call_jit2(add2, 20u, 3u) != 0x4346u) return 0xbc; /* 0x4300 + (20*3 + 3 + 7) = 0x4346 */
	if (call_fn0(get1) != 0x432au || call_fn0(get2) != 0x4346u) return 0xbd;
	if (dlclose_macho(&h2) != 0) return 0xbe;
	if (call_fn0(get1) != 0x432au) return 0xbf;

	/* 3. Part B: Host Basic Info (MIG 200), Task Basic/Events Info (MIG 3405), Live OOL_PORTS Threads (MIG 3402), mach_vm_region (MIG 4816) */
	int32_t hinfo[12];
	if (mig_host_basic_info(shost, sreply, hinfo) != 0) return 0xc0;
	/* max_cpus == 4, avail_cpus == 4, cpu_type == CPU_TYPE_ARM (12), memory_size > 0 */
	if (hinfo[0] != 4 || hinfo[1] != 4 || hinfo[3] != 12 || hinfo[2] == 0) return 0xc1;

	uint32_t tbasic[24], tbcnt = 0u;
	if (mig_task_info_u32(stask, sreply, 20, 20u, &tbcnt, tbasic) != 0) return 0xc2;
	uint32_t vsz = tbasic[0];
	uint32_t rss = (tbcnt == 9u) ? tbasic[1] : tbasic[2];
	if (vsz == 0u || rss == 0u) return 0xc3;

	uint32_t tev[24], tecnt = 0u;
	if (mig_task_info_u32(stask, sreply, 2, 8u, &tecnt, tev) != 0) return 0xc4;
	/* faults > 0, syscalls_mach > 0, syscalls_unix > 0 */
	if (tecnt < 7u || tev[0] == 0u || tev[5] == 0u || tev[6] == 0u) return 0xc5;

	/* Spawn live worker pthread and introspect task_threads_from_user (MIG 3402 OOL_PORTS) */
	g_dl_worker_ready = 0u;
	g_dl_worker_stop  = 0u;
	g_dl_worker_done  = 0u;
	__asm__ volatile("dmb sy" ::: "memory");
	sys7(366, (uint32_t)&dl_pthread_tramp, 0u, 0u, 0u, 0u, 0u, 0u);
	sys5(360, (uint32_t)&dl_worker_thread, 0u, (uint32_t)&g_dl_worker_stack[4096], (uint32_t)&g_dl_worker_stack[256], 0u);
	while (__atomic_load_n(&g_dl_worker_ready, __ATOMIC_SEQ_CST) == 0u) {
		sys5(515, 1u, (uint32_t)&g_dl_worker_ready, 0u, 0u, 200000u);
	}

	uint32_t th_arr_va = 0u, th_cnt = 0u;
	if (mig_task_threads(stask, sreply, &th_arr_va, &th_cnt) != 0 || th_cnt < 2u) return 0xc6;
	const uint32_t *th_ports = (const uint32_t *)th_arr_va;
	for (uint32_t i = 0u; i < th_cnt; i++) {
		uint32_t tregs[17];
		memset(tregs, 0, sizeof(tregs));
		if (mig_thread_get_arm_state(th_ports[i], sreply, tregs) != 0) return 0xc7;
		if (tregs[13] < 0x4000u || tregs[15] < 0x4000u) return 0xc8;
		sys2(-18, stask, th_ports[i]);
	}
	sys3(-12, stask, th_arr_va, (th_cnt * 4u + 4095u) & ~4095u);

	__atomic_store_n(&g_dl_worker_stop, 1u, __ATOMIC_SEQ_CST);
	sys4(516, 0x0101u, (uint32_t)&g_dl_worker_stop, 0u, 0u);
	while (__atomic_load_n(&g_dl_worker_done, __ATOMIC_SEQ_CST) == 0u) {
		sys5(515, 1u, (uint32_t)&g_dl_worker_done, 0u, 0u, 200000u);
	}

	/* Verify live W^X segment protections of h1 via mach_vm_region (MIG 4816) */
	uint32_t q_text = h1.seg_va[0], s_text = 0u;
	uint32_t q_data = h1.seg_va[1], s_data = 0u;
	uint32_t q_link = h1.seg_va[2], s_link = 0u;
	int32_t p_text = 0, mp_text = 0, p_data = 0, mp_data = 0, p_link = 0, mp_link = 0;
	if (mig_vm_region_basic64(stask, sreply, &q_text, &s_text, &p_text, &mp_text) != 0) return 0xc9;
	if (mig_vm_region_basic64(stask, sreply, &q_data, &s_data, &p_data, &mp_data) != 0) return 0xca;
	if (mig_vm_region_basic64(stask, sreply, &q_link, &s_link, &p_link, &mp_link) != 0) return 0xcb;
	if (q_text != h1.seg_va[0] || s_text != 4096u || p_text != 5) return 0xcc; /* RX == 5 */
	if (q_data != h1.seg_va[1] || s_data != 4096u || p_data != 3) return 0xcd; /* RW == 3 */
	if (q_link != h1.seg_va[2] || p_link != 1) return 0xce;                    /* RO == 1 */

	(void)dlclose_macho(&h1);

	/* 4. Part C: Interactive PTY/TCP6 [::1]:12330 <-> kqueue <-> /dev/ptmx + --dlsh session */
	int mfd = sys3e(5, (uint32_t)"/dev/ptmx", 0x20002u, 0u);
	if (mfd < 0) return 0xd0;
	if (sys3e(54, (uint32_t)mfd, 0x20007454u, 0u) != 0) return 0xd1;
	if (sys3e(54, (uint32_t)mfd, 0x20007452u, 0u) != 0) return 0xd2;
	char sname[128];
	memset(sname, 0, 128);
	if (sys3e(54, (uint32_t)mfd, 0x40807453u, (uint32_t)sname) != 0) return 0xd3;

	int l6 = sys3e(97, 30u, 1u, 0u);
	if (l6 < 0) return 0xd4;
	int one = 1;
	sys5(105, (uint32_t)l6, 0xffffu, 0x0004u, (uint32_t)&one, 4u);
	sys5(105, (uint32_t)l6, 6u, 0x01u, (uint32_t)&one, 4u);
	uint8_t sa6[28];
	memset(sa6, 0, 28);
	sa6[0] = 28; sa6[1] = 30; sa6[2] = 0x30; sa6[3] = 0x2a; /* [::1]:12330 */
	sa6[23] = 1;
	if (sys3e(104, (uint32_t)l6, (uint32_t)sa6, 28u) != 0) return 0xd5;
	if (sys3e(106, (uint32_t)l6, 4u, 0u) != 0) return 0xd6;

	int32_t ic_sh = 0;
	int sh_pid = sys_fork_pair(&ic_sh);
	if (sh_pid < 0) return 0xd7;
	if (ic_sh) {
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)l6);
		int sid = sys3e(147, 0u, 0u, 0u);
		if (sid <= 0) sys1(1, 0xe4);
		int sfd = sys3e(5, (uint32_t)sname, 2u, 0u);
		if (sfd < 0) sys1(1, 0xe5);
		if (sys3e(54, (uint32_t)sfd, 0x20007461u, 0u) != 0) sys1(1, 0xe6);
		uint8_t tio[44];
		memset(tio, 0, 44);
		if (sys3e(54, (uint32_t)sfd, 0x402c7413u, (uint32_t)tio) != 0) sys1(1, 0xe7);
		tio[4] |= 0x03u;
		tio[12] |= 0x0au;
		tio[13] |= 0x01u;
		tio[19] = 0x7fu; /* VERASE */
		if (sys3e(54, (uint32_t)sfd, 0x802c7414u, (uint32_t)tio) != 0) sys1(1, 0xe8);
		sys3e(90, (uint32_t)sfd, 0u, 0u);
		sys3e(90, (uint32_t)sfd, 1u, 0u);
		sys3e(90, (uint32_t)sfd, 2u, 0u);
		if (sfd > 2) sys1(6, (uint32_t)sfd);
		char *sh_av[3] = { "/bin/sysinfo", "--dlsh", (char *)0 };
		char *sh_ev[1] = { (char *)0 };
		sys3e(59, (uint32_t)"/bin/sysinfo", (uint32_t)sh_av, (uint32_t)sh_ev);
		sys1(1, 0xe9);
	}

	int32_t ic_cli = 0;
	int cli_pid = sys_fork_pair(&ic_cli);
	if (cli_pid < 0) return 0xd8;
	if (ic_cli) {
		sys1(6, (uint32_t)mfd);
		sys1(6, (uint32_t)l6);
		int c6 = sys3e(97, 30u, 1u, 0u);
		if (c6 < 0) sys1(1, 0xf1);
		sys5(105, (uint32_t)c6, 6u, 0x01u, (uint32_t)&one, 4u);
		if (sys3e(98, (uint32_t)c6, (uint32_t)sa6, 28u) != 0) sys1(1, 0xf2);
		char rx[512];
		memset(rx, 0, 512);
		int nrx = 0, sent = 0;
		while (nrx < 500) {
			int nr = sys3e(3, (uint32_t)c6, (uint32_t)(rx + nrx), (uint32_t)(500 - nrx));
			if (nr <= 0) break;
			nrx += nr;
			if (!sent && has_sub(rx, nrx, "DLSH_READY\r\n")) {
				const char cmds[] = "hostX\177info\nvmmap\ndlcall\nexit\n";
				if (write_all(c6, cmds, 29) < 0) sys1(1, 0xf3);
				sys2(134, (uint32_t)c6, 1u);
				sent = 1;
			}
		}
		sys1(6, (uint32_t)c6);
		if (sent &&
		    has_sub(rx, nrx, "HOST CPU=4/4 TYPE=12 RSS>0\r\n") &&
		    has_sub(rx, nrx, "VMMAP TEXT=5 DATA=3\r\n") &&
		    has_sub(rx, nrx, "DYLIB ACC=17184\r\n") &&
		    has_sub(rx, nrx, "DLSH_BYE!\r\n")) {
			sys1(1, 0x43);
		}
		sys1(1, 0xf4);
	}

	uint8_t peer6[28];
	memset(peer6, 0, 28);
	uint32_t plen6 = 28u;
	int a6 = sys3e(30, (uint32_t)l6, (uint32_t)peer6, (uint32_t)&plen6);
	sys1(6, (uint32_t)l6);
	if (a6 < 0 || peer6[1] != 30 || peer6[23] != 1) return 0xd9;

	int mfl = sys3e(92, (uint32_t)mfd, 3u, 0u);
	sys3e(92, (uint32_t)mfd, 4u, (uint32_t)(mfl | 0x0004));
	int afl = sys3e(92, (uint32_t)a6, 3u, 0u);
	sys3e(92, (uint32_t)a6, 4u, (uint32_t)(afl | 0x0004));

	int kq = sys0(362);
	if (kq < 0) return 0xda;
	struct kevent32 chg[2];
	chg[0].ident = (uint32_t)mfd; chg[0].filter = -1; chg[0].flags = 0x0005u; chg[0].fflags = 0; chg[0].data = 0; chg[0].udata = 1u;
	chg[1].ident = (uint32_t)a6;  chg[1].filter = -1; chg[1].flags = 0x0005u; chg[1].fflags = 0; chg[1].data = 0; chg[1].udata = 2u;
	if (sys6(363, (uint32_t)kq, (uint32_t)chg, 2u, 0u, 0u, 0u) < 0) return 0xdb;

	int tcp_eof = 0;
	for (int step = 0; step < 400; step++) {
		struct kevent32 ev[2];
		uint32_t kts[2] = { 0u, 20000000u };
		(void)sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)ev, 2u, (uint32_t)kts);
		if (!tcp_eof) {
			for (;;) {
				char tbuf[128];
				int nr = sys3e(3, (uint32_t)a6, (uint32_t)tbuf, 128u);
				if (nr > 0) {
					if (write_all(mfd, tbuf, nr) < 0) { tcp_eof = 1; break; }
				} else if (nr == 0) {
					tcp_eof = 1;
					break;
				} else {
					break;
				}
			}
		}
		int pty_done = 0;
		for (;;) {
			char pbuf[128];
			int nr = sys3e(3, (uint32_t)mfd, (uint32_t)pbuf, 128u);
			if (nr > 0) {
				write_all(a6, pbuf, nr);
			} else if (nr == 0 || nr != -35) {
				pty_done = 1;
				break;
			} else {
				break;
			}
		}
		if (pty_done) break;
	}

	sys2(134, (uint32_t)a6, 1u);
	sys1(6, (uint32_t)a6);
	sys1(6, (uint32_t)mfd);
	sys1(6, (uint32_t)kq);

	int st_sh = 0, st_cli = 0;
	sys4(7, (uint32_t)sh_pid, (uint32_t)&st_sh, 0u, 0u);
	sys4(7, (uint32_t)cli_pid, (uint32_t)&st_cli, 0u, 0u);
	(void)sys1(10, (uint32_t)"/tmp/libxnu430.dylib");
	sys2(-18, stask, shost);
	sys2(-18, stask, sreply);

	if (((st_sh >> 8) & 0xff) != 0x56) return 0xdc;
	if (((st_cli >> 8) & 0xff) != 0x43) return 0xdd;

	cputs("DYLD_HOST_VMREG_PTY_OK!");
	return 0xaa;
}


#include "dyn431_inc.h"

static uint8_t g_zrle_buf[73728];
static uint32_t unpack_zrle(const uint8_t *src, uint32_t slen) {
	uint32_t di = 0u, si = 0u;
	while (si < slen && di < sizeof(g_zrle_buf)) {
		uint8_t tok = src[si++];
		uint32_t lit = (uint32_t)(tok >> 4);
		if (lit == 15u) {
			while (si < slen) {
				uint8_t s = src[si++];
				lit += (uint32_t)s;
				if (s != 255u) break;
			}
		}
		while (lit > 0u && si < slen && di < sizeof(g_zrle_buf)) {
			g_zrle_buf[di++] = src[si++];
			lit--;
		}
		if (si + 1u >= slen) break;
		uint32_t off = (uint32_t)src[si] | ((uint32_t)src[si + 1u] << 8);
		si += 2u;
		if (off == 0u || off > di) break;
		uint32_t mlen = (uint32_t)(tok & 0x0fu) + 4u;
		if (mlen == 19u) {
			while (si < slen) {
				uint8_t s = src[si++];
				mlen += (uint32_t)s;
				if (s != 255u) break;
			}
		}
		uint32_t mp = di - off;
		while (mlen > 0u && di < sizeof(g_zrle_buf)) {
			g_zrle_buf[di++] = g_zrle_buf[mp++];
			mlen--;
		}
	}
	return di;
}

static uint32_t unpack_zrle_dict(const uint8_t *src, uint32_t slen) {
	uint32_t dlen = unpack_zrle(g_usb_tsens5_gcc16_hud_e2e501_zrle, (uint32_t)sizeof(g_usb_tsens5_gcc16_hud_e2e501_zrle));
	uint32_t di = dlen, si = 0u;
	while (si < slen && di < sizeof(g_zrle_buf)) {
		uint8_t tok = src[si++];
		uint32_t lit = (uint32_t)(tok >> 4);
		if (lit == 15u) {
			while (si < slen) {
				uint8_t s = src[si++];
				lit += (uint32_t)s;
				if (s != 255u) break;
			}
		}
		while (lit > 0u && si < slen && di < sizeof(g_zrle_buf)) {
			g_zrle_buf[di++] = src[si++];
			lit--;
		}
		if (si + 1u >= slen) break;
		uint32_t off = (uint32_t)src[si] | ((uint32_t)src[si + 1u] << 8);
		si += 2u;
		if (off == 0u || off > di) break;
		uint32_t mlen = (uint32_t)(tok & 0x0fu) + 4u;
		if (mlen == 19u) {
			while (si < slen) {
				uint8_t s = src[si++];
				mlen += (uint32_t)s;
				if (s != 255u) break;
			}
		}
		uint32_t mp = di - off;
		while (mlen > 0u && di < sizeof(g_zrle_buf)) {
			g_zrle_buf[di++] = g_zrle_buf[mp++];
			mlen--;
		}
	}
	uint32_t tlen = di - dlen;
	for (uint32_t k = 0u; k < tlen; k++) {
		g_zrle_buf[k] = g_zrle_buf[dlen + k];
	}
	return tlen;
}

/* #431 Master Supervisor (--dyldd): Native Kernel /usr/lib/dyld + /usr/lib/libSystem.B.dylib + /tmp/libui431.dylib + MH_PIE /tmp/dyn_app */
static __attribute__((noinline)) int run_dyldd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	if (stask == 0u || sreply == 0u) return 0xb0;

	/* 1. Materialize /tmp/libui431.dylib (mode 0644 -> dedicated kalloc slab) and /tmp/dyn_app (mode 0755 -> UBC exec slab) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/dyn_app");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0) return 0xb1;
	if (write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) {
		sys1(6, (uint32_t)ufd);
		return 0xb2;
	}
	sys1(6, (uint32_t)ufd);

	int afd = sys3e(5, (uint32_t)"/tmp/dyn_app", 0x0601u, 0755u);
	if (afd < 0) return 0xb3;
	if (write_all(afd, (const char *)g_zrle_buf, (int)unpack_zrle(g_dyn_app431_zrle, (uint32_t)sizeof(g_dyn_app431_zrle))) < 0) {
		sys1(6, (uint32_t)afd);
		return 0xb4;
	}
	sys1(6, (uint32_t)afd);

	/* 2. Register TASK_BOOTSTRAP_PORT so dynamically-linked PIE child reports runtime main_va, fb_hash & ctor sequence */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb5;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb6;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb7;

	/* 3. Launch TWO independent execve("/tmp/dyn_app") runs to verify native kernel load_dylinker + ASLR PIE + DAG dedup + fb0! */
	uint32_t main_vas[2] = { 0u, 0u };
	uint32_t hashes[2]   = { 0u, 0u };
	for (int run = 0; run < 2; run++) {
		int32_t ic = 0;
		int cpid = sys_fork_pair(&ic);
		if (cpid < 0) return 0xb8;
		if (ic) {
			char *cav[4] = { "/tmp/dyn_app", "--pie-ui", "431", (char *)0 };
			char *cev[2] = { "DYLD_ENV=431", (char *)0 };
			sys3e(59, (uint32_t)"/tmp/dyn_app", (uint32_t)cav, (uint32_t)cev);
			sys1(1, 0xee);
		}

		#pragma pack(push, 4)
		struct {
			struct mach_hdr32 h;
			uint32_t words[4];
			uint8_t tr[16];
		} rx;
		#pragma pack(pop)
		memset(&rx, 0, sizeof(rx));
		if (mach_msg7(&rx, 0x102u, 0u, sizeof(rx), bs_port, 2000u, 0u) != 0) return 0xb9;
		if (rx.h.msgh_id != 0x4311 || rx.words[0] != 0x4310cafeu || rx.words[1] < 0x2000u || rx.words[2] == 0u || rx.words[3] != 4u) {
			return 0xba;
		}
		main_vas[run] = rx.words[1];
		hashes[run]   = rx.words[2];

		int st = 0;
		sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
		if (((st >> 8) & 0xff) != 0x6b) return 0xbb;
	}

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/dyn_app");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("DYLD_PIE_TRIE_BIND_OK!");
	return 0xab;
}


/* #432 Helpers:SYS_posix_spawn (244), task_for_pid (-45), pid_for_task (-46), MIG 4808 mach_vm_read_overwrite */
static inline int32_t spw_pipe(int fds[2]) {
	register uint32_t r0 __asm__("r0") = 0;
	register uint32_t r1 __asm__("r1") = 0;
	register int32_t r12 __asm__("r12") = 42;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "memory", "cc"
	);
	if ((int32_t)r0 < 0) return -1;
	fds[0] = (int)r0;
	fds[1] = (int)r1;
	return 0;
}

static inline int32_t sys5_errno(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcs 1f\n\t"
		"mov r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static __attribute__((noinline)) int mig_vm_read_overwrite(uint32_t target_task, uint32_t reply_port, uint32_t remote_va, uint32_t sz, void *dst_buf) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		uint32_t address;
		uint32_t size;
		uint32_t data;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t outsize;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 44u;
	u.q.h.msgh_remote_port = target_task;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 4808;
	u.q.ndr[4] = 1u;
	u.q.address = remote_va;
	u.q.size = sz;
	u.q.data = (uint32_t)dst_buf;
	if (mach_msg7(&u, 0x113u, 44u, sizeof(rep), reply_port, 1000u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 4908 || u.p.ret != 0 || u.p.outsize != sz) return -2;
	return 0;
}

struct psfa_act432 {
	int32_t type;
	int32_t filedes;
	union {
		struct {
			int32_t oflag;
			uint16_t mode;
			char path[1024];
		} openargs;
		struct {
			int32_t newfiledes;
		} dup2args;
	};
};
typedef char assert_psfa432_sz[(sizeof(struct psfa_act432) == 1040) ? 1 : -1];

struct psfa_blk432 {
	int32_t alloc;
	int32_t count;
	struct psfa_act432 acts[8];
};

struct spw_aii32 {
	uint32_t version;
	uint32_t infoArrayCount;
	uint32_t infoArray;
	uint32_t notification;
	uint8_t  processDetachedFromSharedRegion;
	uint8_t  libSystemInitialized;
	uint16_t pad_bools;
	uint32_t dyldImageLoadAddress;
	uint32_t words_mid[8];
	uint32_t dyldAllImageInfosAddress;
	uint32_t initialImageCount;
	uint8_t  rest[112];
};
typedef char assert_spw_aii_sz[(sizeof(struct spw_aii32) == 176) ? 1 : -1];

struct spw_img32 {
	uint32_t load_addr;
	uint32_t path_addr;
	uint32_t mod_date;
};

static uint8_t g_spw_attr[256] __attribute__((aligned(8)));
static struct psfa_blk432 g_spw_fa __attribute__((aligned(8)));

static void spw_set_str(char *dst, const char *src) {
	while (*src) *dst++ = *src++;
	*dst = 0;
}

static uint32_t spw_parse_hex8(const char *s) {
	uint32_t v = 0u;
	for (int i = 0; i < 8; i++) {
		char c = s[i];
		uint32_t d = (c >= '0' && c <= '9') ? (uint32_t)(c - '0') : (uint32_t)(c - 'a' + 10);
		v = (v << 4) | (d & 0xfu);
	}
	return v;
}

static __attribute__((noinline)) int run_spawnd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	if (stask == 0u || sreply == 0u) return 0xb0;

	/* Ensure FDs 1..3 are occupied so pipe FDs land cleanly at >= 4 (no PSFA_DUP2/CLOSE self-clobber!) */
	int pad_fds[4] = { -1, -1, -1, -1 };
	int npad = 0;
	for (int k = 0; k < 4; k++) {
		int nf = sys3e(5, (uint32_t)"/dev/null", 2u, 0u);
		if (nf < 0) break;
		if (nf >= 4) { sys1(6, (uint32_t)nf); break; }
		pad_fds[npad++] = nf;
	}

	/* 1. Materialize /tmp/libui431.dylib (0644), /tmp/spawn_worker (0755), /tmp/spw_in (0644) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/spawn_worker");
	(void)sys1(10, (uint32_t)"/tmp/spw_in");
	(void)sys1(10, (uint32_t)"/tmp/spw_err");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb1;
	sys1(6, (uint32_t)ufd);

	int wfd = sys3e(5, (uint32_t)"/tmp/spawn_worker", 0x0601u, 0755u);
	if (wfd < 0 || write_all(wfd, (const char *)g_zrle_buf, (int)unpack_zrle(g_spawn_worker432_zrle, (uint32_t)sizeof(g_spawn_worker432_zrle))) < 0) return 0xb2;
	sys1(6, (uint32_t)wfd);

	int ifd = sys3e(5, (uint32_t)"/tmp/spw_in", 0x0601u, 0644u);
	if (ifd < 0 || write_all(ifd, "SPAWN_STDIN_432\n", 16) < 0) return 0xb3;
	sys1(6, (uint32_t)ifd);

	int out_p[2] = { -1, -1 }, ctl_p[2] = { -1, -1 };
	if (spw_pipe(out_p) != 0 || spw_pipe(ctl_p) != 0) return 0xb4;
	if (out_p[0] < 4 || out_p[1] < 4 || ctl_p[0] < 4 || ctl_p[1] < 4) return 0xb5;

	/* 2. Build _posix_spawnattr (START_SUSPENDED | SETPGROUP | SETSIGDEF | SETSIGMASK) & _posix_spawn_file_actions */
	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	*(int16_t *)(g_spw_attr + 0)  = (int16_t)(0x0002 | 0x0004 | 0x0008 | 0x0080);
	*(uint32_t *)(g_spw_attr + 4) = (1u << 30); /* psa_sigdefault: SIGUSR2 (31) */
	*(uint32_t *)(g_spw_attr + 8) = (1u << 29); /* psa_sigmask:    SIGUSR1 (30) */
	*(int32_t *)(g_spw_attr + 12) = 0;          /* psa_pgroup:     new pgrp == child pid */

	memset(&g_spw_fa, 0, sizeof(g_spw_fa));
	g_spw_fa.alloc = 8;
	g_spw_fa.count = 8;
	g_spw_fa.acts[0].type = 0; /* PSFA_OPEN -> FD 0 */
	g_spw_fa.acts[0].filedes = 0;
	g_spw_fa.acts[0].openargs.oflag = 0;
	g_spw_fa.acts[0].openargs.mode = 0;
	spw_set_str(g_spw_fa.acts[0].openargs.path, "/tmp/spw_in");

	g_spw_fa.acts[1].type = 2; /* PSFA_DUP2 out_p[1] -> FD 1 */
	g_spw_fa.acts[1].filedes = out_p[1];
	g_spw_fa.acts[1].dup2args.newfiledes = 1;

	g_spw_fa.acts[2].type = 0; /* PSFA_OPEN -> FD 2 */
	g_spw_fa.acts[2].filedes = 2;
	g_spw_fa.acts[2].openargs.oflag = 0x0601;
	g_spw_fa.acts[2].openargs.mode = 0644u;
	spw_set_str(g_spw_fa.acts[2].openargs.path, "/tmp/spw_err");

	g_spw_fa.acts[3].type = 2; /* PSFA_DUP2 ctl_p[0] -> FD 3 */
	g_spw_fa.acts[3].filedes = ctl_p[0];
	g_spw_fa.acts[3].dup2args.newfiledes = 3;

	g_spw_fa.acts[4].type = 1; g_spw_fa.acts[4].filedes = out_p[0]; /* PSFA_CLOSE */
	g_spw_fa.acts[5].type = 1; g_spw_fa.acts[5].filedes = out_p[1];
	g_spw_fa.acts[6].type = 1; g_spw_fa.acts[6].filedes = ctl_p[0];
	g_spw_fa.acts[7].type = 1; g_spw_fa.acts[7].filedes = ctl_p[1];

	uint32_t adesc[18];
	memset(adesc, 0, sizeof(adesc));
	adesc[0] = 188u;                    /* attr_size == offsetof(_posix_spawnattr, psa_ports) */
	adesc[1] = (uint32_t)g_spw_attr;    /* attrp */
	adesc[2] = sizeof(g_spw_fa);        /* file_actions_size == 8 + 8 * 1040 == 8328 */
	adesc[3] = (uint32_t)&g_spw_fa;     /* file_actions */

	/* 3. Invoke forkless SYS_posix_spawn (244)! Child stops at _dyld_start under POSIX_SPAWN_START_SUSPENDED */
	int cpid = 0;
	char *cav[4] = { "/tmp/spawn_worker", "--worker", "432", (char *)0 };
	char *cev[2] = { "SPAWN_MODE=432", (char *)0 };
	int sp_err = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/spawn_worker", (uint32_t)adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)out_p[1]);
	sys1(6, (uint32_t)ctl_p[0]);
	for (int k = 0; k < npad; k++) sys1(6, (uint32_t)pad_fds[k]);
	if (sp_err != 0 || cpid <= 2) return 0xb6;

	/* 4. Attach to suspended child via task_for_pid (-45) & verify pid_for_task (-46) + pre-dyld TASK_DYLD_INFO (17) */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u || ctask == stask) return 0xb7;
	int rt_pid = 0;
	if (sys2(-46, ctask, (uint32_t)&rt_pid) != 0 || rt_pid != cpid) return 0xb8;

	uint32_t tbcnt = 0u, tbasic[24];
	if (mig_task_info_u32(ctask, sreply, 20, 10u, &tbcnt, tbasic) != 0) return 0xb9;
	if (tbasic[0] < 1u) return 0xba; /* suspend_count >= 1 while POSIX_SPAWN_START_SUSPENDED! */

	uint32_t dycnt = 0u, dyinfo[8];
	if (mig_task_info_u32(ctask, sreply, 17 /* TASK_DYLD_INFO */, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbb;
	uint32_t aii_va = dyinfo[0], aii_sz = dyinfo[1], aii_fmt = dyinfo[2];
	if (aii_va < 0x4000u || aii_sz < 176u || aii_fmt != 0u) return 0xbc;

	struct spw_aii32 pre_aii;
	memset(&pre_aii, 0xff, sizeof(pre_aii));
	if (mig_vm_read_overwrite(ctask, sreply, aii_va, sizeof(pre_aii), &pre_aii) != 0) return 0xbd;
	if (pre_aii.version != 0u) return 0xbe; /* Prove child hasn't run a single instruction of /usr/lib/dyld yet! */

	/* 5. Send masked SIGUSR1 (30) + resume child via SIGCONT (19)! */
	(void)sys3e(37, (uint32_t)cpid, 30u, 1u);
	if (sys3e(37, (uint32_t)cpid, 19u /* SIGCONT */, 1u) != 0) return 0xbf;

	/* 6. Wait for child to finish /usr/lib/dyld bootstrap & report SPW_READY:<main_va> on FD 1 pipe */
	char rbuf[24];
	memset(rbuf, 0, sizeof(rbuf));
	int got = 0;
	while (got < 19) {
		int rn = sys3e(3, (uint32_t)out_p[0], (uint32_t)(rbuf + got), (uint32_t)(19 - got));
		if (rn <= 0) break;
		got += rn;
	}
	sys1(6, (uint32_t)out_p[0]);
	if (got != 19 || rbuf[0] != 'S' || rbuf[9] != ':' || rbuf[18] != '\n') return 0xc0;
	uint32_t child_main_va = spw_parse_hex8(rbuf + 10);

	/* 7. Live lldb-grade cross-process inspection via mach_vm_read_overwrite (MIG 4808)! */
	struct spw_aii32 live_aii;
	memset(&live_aii, 0, sizeof(live_aii));
	if (mig_vm_read_overwrite(ctask, sreply, aii_va, sizeof(live_aii), &live_aii) != 0) return 0xc1;
	if (live_aii.version != 17u ||
	    live_aii.infoArrayCount != 3u ||
	    live_aii.processDetachedFromSharedRegion != 1u ||
	    live_aii.libSystemInitialized != 1u ||
	    live_aii.dyldAllImageInfosAddress != aii_va ||
	    live_aii.initialImageCount != 3u ||
	    live_aii.dyldImageLoadAddress < 0x4000u) {
		return 0xc2;
	}

	uint32_t dyld_hdr[4] = { 0, 0, 0, 0 };
	if (mig_vm_read_overwrite(ctask, sreply, live_aii.dyldImageLoadAddress, 16u, dyld_hdr) != 0) return 0xc3;
	if (dyld_hdr[0] != 0xfeedfaceu || dyld_hdr[3] != 7u /* MH_DYLINKER */) return 0xc4;

	struct spw_img32 imgs[3];
	memset(imgs, 0, sizeof(imgs));
	if (mig_vm_read_overwrite(ctask, sreply, live_aii.infoArray, sizeof(imgs), imgs) != 0) return 0xc5;

	const char *exp_paths[3] = { "/tmp/spawn_worker", "/tmp/libui431.dylib", "/usr/lib/libSystem.B.dylib" };
	uint32_t exp_ftypes[3] = { 2u /* MH_EXECUTE */, 6u /* MH_DYLIB */, 6u /* MH_DYLIB */ };
	for (int i = 0; i < 3; i++) {
		uint32_t ihdr[4] = { 0, 0, 0, 0 };
		char ipath[40];
		memset(ipath, 0, sizeof(ipath));
		if (mig_vm_read_overwrite(ctask, sreply, imgs[i].load_addr, 16u, ihdr) != 0) return 0xc6;
		if (ihdr[0] != 0xfeedfaceu || ihdr[1] != 12u || ihdr[3] != exp_ftypes[i]) return 0xc7;
		if (mig_vm_read_overwrite(ctask, sreply, imgs[i].path_addr, 32u, ipath) != 0) return 0xc8;
		ipath[39] = 0;
		if (!streq(ipath, exp_paths[i])) return 0xc9;
	}
	if (child_main_va <= imgs[0].load_addr || child_main_va >= imgs[0].load_addr + 0x10000u) return 0xca;

	/* 8. Release worker via control pipe, reap 0x6c, and verify PSFA_OPEN stderr log /tmp/spw_err! */
	(void)sys3e(4, (uint32_t)ctl_p[1], (uint32_t)"G", 1u);
	sys1(6, (uint32_t)ctl_p[1]);

	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x6c) return 0xcb;

	int efd = sys3e(5, (uint32_t)"/tmp/spw_err", 0u, 0u);
	if (efd < 0) return 0xcc;
	char ebuf[20];
	memset(ebuf, 0, sizeof(ebuf));
	int en = sys3e(3, (uint32_t)efd, (uint32_t)ebuf, 16u);
	sys1(6, (uint32_t)efd);
	if (en != 15 || !streq(ebuf, "SPW_ERR_LOG_OK\n")) return 0xcd;

	(void)sys1(10, (uint32_t)"/tmp/spawn_worker");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/spw_in");
	(void)sys1(10, (uint32_t)"/tmp/spw_err");
	sys2(-18, stask, ctask);
	sys2(-18, stask, sreply);

	cputs("SPAWN_TFP_DYLDINFO_OK!");
	return 0xac;
}


struct xpc_kv433 {
	char     key[12];
	uint32_t type;
	union {
		uint32_t u32;
		char     str[16];
	};
};

struct xpc_dict433 {
	uint32_t magic;
	uint32_t count;
	struct xpc_kv433 items[4];
};

static __attribute__((noinline)) int run_procd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	if (stask == 0u || sreply == 0u) return 0xb0;

	/* 1. Materialize /tmp/libui431.dylib (0644), /tmp/libplug433.dylib (0644), and /tmp/xpc_srv433 (0755) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/xpc_srv433");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb1;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)pfd);

	int xfd = sys3e(5, (uint32_t)"/tmp/xpc_srv433", 0x0601u, 0755u);
	if (xfd < 0 || write_all(xfd, (const char *)g_zrle_buf, (int)unpack_zrle(g_xpc_srv433_zrle, (uint32_t)sizeof(g_xpc_srv433_zrle))) < 0) return 0xb3;
	sys1(6, (uint32_t)xfd);

	/* 2. Register TASK_BOOTSTRAP_PORT so posix_spawn-launched /tmp/xpc_srv433 publishes its guarded service port! */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb4;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb5;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb6;

	/* 3. Spawn /tmp/xpc_srv433 forklessly via SYS_posix_spawn (244)! */
	int cpid = 0;
	char *cav[3] = { "/tmp/xpc_srv433", "--xpc-433", (char *)0 };
	char *cev[2] = { "XPC_ENV=433", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/xpc_srv433", 0u, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) {
		return 0xb7;
	}

	/* 4. Receive guarded service port registration (0x4331) on bs_port */
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[16];
	} reg_rx;
	#pragma pack(pop)
	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 2500u, 0u) != 0) return 0xb8;
	if (reg_rx.h.msgh_id != 0x4331 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb9;
	}
	uint32_t srv_port = reg_rx.sp.name;

	/* 5. Exchange binary XPC-Lite Dictionary RPC (0x4332 -> 0x4333) with dynamically-loaded plugin inside /tmp/xpc_srv433! */
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		struct xpc_dict433 dict;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		struct xpc_dict433 dict;
		uint8_t tr[16];
	} rpc_p;
	#pragma pack(pop)
	union { typeof(rpc_q) q; typeof(rpc_p) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = sizeof(rpc_q);
	u.q.h.msgh_remote_port = srv_port;
	u.q.h.msgh_local_port = sreply;
	u.q.h.msgh_id = 0x4332;
	u.q.dict.magic = 0x58504333u;
	u.q.dict.count = 3u;
	spw_set_str(u.q.dict.items[0].key, "cmd"); u.q.dict.items[0].type = 2u; spw_set_str(u.q.dict.items[0].str, "eval_proc");
	spw_set_str(u.q.dict.items[1].key, "a");   u.q.dict.items[1].type = 1u; u.q.dict.items[1].u32 = 0x1234u;
	spw_set_str(u.q.dict.items[2].key, "b");   u.q.dict.items[2].type = 1u; u.q.dict.items[2].u32 = 0x5678u;
	if (mach_msg7(&u, 0x113u, sizeof(rpc_q), sizeof(rpc_p), sreply, 2500u, 0u) != 0) return 0xba;
	uint32_t exp_eval = ((0x1234u * 0x01000193u) ^ (0x5678u << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu);
	if (u.p.h.msgh_id != 0x4333 || u.p.dict.magic != 0x58504333u || u.p.dict.count != 4u) return 0xbb;
	if (u.p.dict.items[0].u32 != exp_eval || u.p.dict.items[1].u32 != 4u || u.p.dict.items[2].u32 < 3u || u.p.dict.items[3].str[0] != 'l') {
		return 0xbc;
	}

	/* 6. Remotely verify via task_for_pid (-45) + TASK_DYLD_INFO (17) + mach_vm_read_overwrite (4808) that dlopen() updated infoArrayCount -> 4! */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbd;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbe;
	struct spw_aii32 live_aii;
	memset(&live_aii, 0, sizeof(live_aii));
	if (mig_vm_read_overwrite(ctask, sreply, dyinfo[0], sizeof(live_aii), &live_aii) != 0) return 0xbf;
	if (live_aii.version != 17u || live_aii.infoArrayCount != 4u || *(uint32_t *)(&live_aii.rest[40]) < 3u) return 0xc0;

	struct spw_img32 imgs4[4];
	memset(imgs4, 0, sizeof(imgs4));
	if (mig_vm_read_overwrite(ctask, sreply, live_aii.infoArray, sizeof(imgs4), imgs4) != 0) return 0xc1;
	char plug_path[32];
	memset(plug_path, 0, sizeof(plug_path));
	if (mig_vm_read_overwrite(ctask, sreply, imgs4[3].path_addr, 28u, plug_path) != 0) return 0xc2;
	plug_path[31] = 0;
	if (!streq(plug_path, "/tmp/libplug433.dylib")) return 0xc3;

	/* 7. Send ack (0x4334) so /tmp/xpc_srv433 destroys its guarded port & exits 0x6d! */
	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4334;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc4;

	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x6d) return 0xc5;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/xpc_srv433");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, ctask);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("DYLD_DLOPEN_PROCINFO_OK!");
	return 0xad;
}


static inline int32_t gcd_sys2e(int32_t num, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t gcd_sys4e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t gcd_sys5e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t gcd_sys6e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}
static inline int32_t gcd_sys7e(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register uint32_t r6 __asm__("r6") = a6;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static __attribute__((noinline)) int run_gcdd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb0;

	/* 1. Materialize /tmp/libui431.dylib (0644), /tmp/libplug433.dylib (0644), /tmp/gcd_xpc434 (0755) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/gcd_xpc434");
	(void)sys1(10, (uint32_t)"/tmp/gvault434.bin");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb1;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)pfd);

	int gbin = sys3e(5, (uint32_t)"/tmp/gcd_xpc434", 0x0601u, 0755u);
	if (gbin < 0 || write_all(gbin, (const char *)g_zrle_buf, (int)unpack_zrle(g_gcd_xpc434_zrle, (uint32_t)sizeof(g_gcd_xpc434_zrle))) < 0) return 0xb3;
	sys1(6, (uint32_t)gbin);

	/* 2. Guarded FD lifecycle: guarded_open_np (441) + PIDFDVNODEINFO + guarded_write_np (485) + change_fdguard_np (444) + fileport_makeport (430) + guarded_close_np (442) */
	uint64_t guard1 = 0x4340deadbeefcafeULL;
	uint64_t guard2 = 0x4341cafebabe1234ULL;
	int gfd = gcd_sys5e(441, (uint32_t)"/tmp/gvault434.bin", (uint32_t)&guard1, 0x1bu /* CLOSE|DUP|FILEPORT|WRITE */, 0x01000602u /* O_CLOEXEC|O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (gfd < 0) return 0xb4;

	uint8_t vbuf[512] __attribute__((aligned(8)));
	memset(vbuf, 0, sizeof(vbuf));
	int vrc = gcd_sys7e(336, 3u /* PIDFDINFO */, (uint32_t)self_pid, 1u /* VNODEINFO */, (uint32_t)gfd, 0u, (uint32_t)vbuf, sizeof(vbuf));
	uint32_t fi_status = *(uint32_t *)(vbuf + 4);
	uint32_t fi_gflags = *(uint32_t *)(vbuf + 20);
	if (vrc < 24 || (fi_status & 4u) == 0u || fi_gflags != 0x0bu) return 0xb5;

	const char *vmsg = "GVAULT434:GCD_XPC_OK!\n";
	if (gcd_sys4e(485, (uint32_t)gfd, (uint32_t)&guard1, (uint32_t)vmsg, 22u) != 22) return 0xb6;

	int old_fdf = 0;
	if (gcd_sys6e(444, (uint32_t)gfd, (uint32_t)&guard1, 0x1bu, (uint32_t)&guard2, 0x13u /* drop GUARD_FILEPORT */, (uint32_t)&old_fdf) != 0) return 0xb7;

	/* Verify dropping GUARD_FILEPORT via change_fdguard_np unlocks fileport_makeport (430), then guarded_close_np (442) with rotated guard2 */
	uint32_t fp_probe = 0u;
	if (gcd_sys2e(430, (uint32_t)gfd, (uint32_t)&fp_probe) != 0 || fp_probe == 0u) return 0xb8;
	sys2(-18, stask, fp_probe);
	if (gcd_sys2e(442, (uint32_t)gfd, (uint32_t)&guard2) != 0) return 0xba;

	/* Open fresh O_RDONLY fileglob @ offset 0, convert to IKOT_FILEPORT, close local FD, & verify PROC_PIDLISTFILEPORTS (14)! */
	int rfd0 = sys3e(5, (uint32_t)"/tmp/gvault434.bin", 0u, 0u);
	uint32_t xfer_fport = 0u;
	if (rfd0 < 0 || gcd_sys2e(430, (uint32_t)rfd0, (uint32_t)&xfer_fport) != 0 || xfer_fport == 0u) return 0xbb;
	sys1(6, (uint32_t)rfd0);
	uint32_t fplist[16];
	memset(fplist, 0, sizeof(fplist));
	int fpbytes = gcd_sys7e(336, 2u /* PIDINFO */, (uint32_t)self_pid, 14u /* LISTFILEPORTS */, 0u, 0u, (uint32_t)fplist, sizeof(fplist));
	if (fpbytes < 8 || fplist[0] != xfer_fport) return 0xb9;

	/* 3. Publish TASK_BOOTSTRAP_PORT & forklessly posix_spawn /tmp/gcd_xpc434 */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xbc;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xbc;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xbc;

	int cpid = 0;
	char *cav[3] = { "/tmp/gcd_xpc434", "--gcd-434", (char *)0 };
	char *cev[2] = { "GCD_ENV=434", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/gcd_xpc434", 0u, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) return 0xbd;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[16];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 fp;
		uint32_t magic, arg_a, arg_b;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t magic, wq_xor, vnode_hash, nthreads, upcalls, nimgs_after;
		uint8_t tr[16];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 2500u, 0u) != 0) return 0xbe;
	if (reg_rx.h.msgh_id != 0x4341 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xbf;
	uint32_t srv_port = reg_rx.sp.name;

	/* 4. Ship IKOT_FILEPORT over complex Mach RPC (0x4342 -> 0x4343) & verify GCD workqueue results! */
	union { typeof(rpc_q) q; typeof(rpc_p) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	u.q.h.msgh_size = sizeof(rpc_q);
	u.q.h.msgh_remote_port = srv_port;
	u.q.h.msgh_local_port = sreply;
	u.q.h.msgh_id = 0x4342;
	u.q.desc_cnt = 1u;
	u.q.fp.name = xfer_fport;
	u.q.fp.disposition = 17u; /* MOVE_SEND */
	u.q.fp.type = 0u;
	u.q.magic = 0x58504334u;
	u.q.arg_a = 0x2468u;
	u.q.arg_b = 0x1357u;
	if (mach_msg7(&u, 0x113u, sizeof(rpc_q), sizeof(rpc_p), sreply, 2500u, 0u) != 0) return 0xc0;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 1u; s <= 3u; s++) {
		uint32_t a = 0x2468u + s, b = 0x1357u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	uint32_t exp_vh = 0x811c9dc5u;
	for (int i = 0; i < 22; i++) {
		exp_vh ^= (uint8_t)vmsg[i];
		exp_vh *= 0x01000193u;
	}
	if (u.p.h.msgh_id != 0x4343 || u.p.magic != 0x58504334u || u.p.wq_xor != exp_xor || u.p.vnode_hash != exp_vh || u.p.nthreads < 1u || u.p.upcalls < 1u || u.p.nimgs_after != 3u) {
		return 0xc1;
	}

	/* 5. Cross-process verification via task_for_pid (-45) + TASK_DYLD_INFO (17) + mach_vm_read_overwrite (4808) that dlclose() compacted infoArrayCount back to 3 & bumped timestamp >= 4! */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xc2;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xc3;
	struct spw_aii32 live_aii;
	memset(&live_aii, 0, sizeof(live_aii));
	if (mig_vm_read_overwrite(ctask, sreply, dyinfo[0], sizeof(live_aii), &live_aii) != 0) return 0xc4;
	if (live_aii.version != 17u || live_aii.infoArrayCount != 3u || *(uint32_t *)(&live_aii.rest[40]) < 4u) return 0xc5;

	/* 6. Send ack (0x4344) & reap /tmp/gcd_xpc434 (0x6e) */
	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4344;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc6;

	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x6e) return 0xc7;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/gcd_xpc434");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/gvault434.bin");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, ctask);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("GCD_WORKQ_FILEPORT_DLCLOSE_OK!");
	return 0xae;
}


static int evt_vch_create(uint32_t host, const char *s16, uint32_t *out_vp) {
	uint32_t rbuf[8];
	rbuf[0] = 7u;   /* MACH_VOUCHER_ATTR_KEY_USER_DATA */
	rbuf[1] = 211u; /* MACH_VOUCHER_ATTR_USER_DATA_STORE */
	rbuf[2] = 0u;
	rbuf[3] = 16u;
	uint8_t *d = (uint8_t *)&rbuf[4];
	for (int i = 0; i < 16; i++) d[i] = (uint8_t)s16[i];
	*out_vp = 0u;
	return sys4(-70, host, (uint32_t)rbuf, 32u, (uint32_t)out_vp);
}

static int evt_vch_extract16(uint32_t vp, char *out16) {
	uint32_t rbuf[16];
	memset(rbuf, 0, sizeof(rbuf));
	uint32_t rsz = sizeof(rbuf);
	if (sys4(-72, vp, 7u, (uint32_t)rbuf, (uint32_t)&rsz) != 0) return -1;
	if (rsz != 32u || rbuf[0] != 7u || rbuf[1] != 211u || rbuf[3] != 16u) return -2;
	const uint8_t *s = (const uint8_t *)&rbuf[4];
	for (int i = 0; i < 16; i++) out16[i] = (char)s[i];
	return 0;
}

static __attribute__((noinline)) int run_evtd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	uint32_t shost = (uint32_t)sys0(-29);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || shost == 0u || self_pid <= 1) return 0xb0;

	/* 1. Materialize /tmp/libui431.dylib (0644), /tmp/libplug433.dylib (0644), /tmp/evt_xpc435 (0755) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/evt_xpc435");
	(void)sys1(267, (uint32_t)"/noti435");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb1;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)pfd);

	int ebin = sys3e(5, (uint32_t)"/tmp/evt_xpc435", 0x0601u, 0755u);
	if (ebin < 0 || write_all(ebin, (const char *)g_zrle_buf, (int)unpack_zrle(g_evt_xpc435_zrle, (uint32_t)sizeof(g_evt_xpc435_zrle))) < 0) return 0xb3;
	sys1(6, (uint32_t)ebin);

	/* 2. Create SMR Mach Voucher (-70), verify kernel deduplication & local recipe extraction (-72) */
	const char vtag[16] = "VCH435:ACT_9901";
	uint32_t vport1 = 0u, vport2 = 0u;
	if (evt_vch_create(shost, vtag, &vport1) != 0 || vport1 == 0u) return 0xb4;
	if (evt_vch_create(shost, vtag, &vport2) != 0 || vport2 != vport1) return 0xb5;
	sys2(-18, stask, vport2);
	char vchk[20];
	memset(vchk, 0, sizeof(vchk));
	if (evt_vch_extract16(vport1, vchk) != 0 || !streq(vchk, "VCH435:ACT_9901")) return 0xb6;

	/* 3. Initialize Darwin notifyd shared-memory notification table /noti435 */
	int shfd = sys3e(266, (uint32_t)"/noti435", 0x0a02u, 0600u);
	if (shfd < 0) return 0xb7;
	if (sys4e(201, (uint32_t)shfd, 0u, 4096u, 0u) != 0) return 0xb8;
	uint32_t shva = sys_mmap_shared_rw(shfd, 4096u);
	sys1(6, (uint32_t)shfd);
	if (shva < 0x4000u || shva >= 0xf0000000u) return 0xb9;
	volatile uint32_t *nshm = (volatile uint32_t *)shva;
	nshm[0] = 0x4e4f5435u; /* "NOT5" */
	nshm[1] = 1u;
	nshm[2] = 0u;
	nshm[3] = 0u;
	nshm[4] = 0u;
	__asm__ volatile("dmb sy" ::: "memory");

	/* 4. Publish TASK_BOOTSTRAP_PORT & forklessly posix_spawn /tmp/evt_xpc435 */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xba;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xba;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xba;

	int cpid = 0;
	char *cav[3] = { "/tmp/evt_xpc435", "--evt-435", (char *)0 };
	char *cev[2] = { "EVT_ENV=435", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/evt_xpc435", 0u, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) return 0xbb;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[16];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t magic, sup_pid, token_slot;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t magic, ul_waits, ul_wakes, acc, plug_xor, user_ff, audit_pid, vch_ok;
		uint8_t tr[16];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 2500u, 0u) != 0) return 0xbc;
	if (reg_rx.h.msgh_id != 0x4351 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xbd;
	uint32_t srv_port = reg_rx.sp.name;

	/* 5. Publish notifyd generation + 64-bit state & send XPC5 RPC (0x4352) carrying msgh_voucher_port! */
	nshm[2] = 0x12345678u;
	nshm[3] = 0x4350deadu;
	__asm__ volatile("dmb sy" ::: "memory");
	nshm[1] = 7u;
	__asm__ volatile("dmb sy" ::: "memory");

	union { typeof(rpc_q) q; typeof(rpc_p) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8) | (19u << 16); /* remote=COPY_SEND, local=MAKE_SEND_ONCE, voucher=COPY_SEND */
	u.q.h.msgh_size = sizeof(rpc_q);
	u.q.h.msgh_remote_port = srv_port;
	u.q.h.msgh_local_port = sreply;
	u.q.h.msgh_voucher_port = vport1;
	u.q.h.msgh_id = 0x4352;
	u.q.magic = 0x58504335u;
	u.q.sup_pid = (uint32_t)self_pid;
	u.q.token_slot = 1u;
	if (mach_msg7(&u, 0x113u, sizeof(rpc_q), sizeof(rpc_p), sreply, 3500u, 0u) != 0) return 0xbe;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4350u + s, b = 0x9900u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	__asm__ volatile("dmb sy" ::: "memory");
	if (u.p.h.msgh_id != 0x4353 || u.p.magic != 0x58504335u || u.p.acc != 4u || u.p.ul_waits < 1u || u.p.ul_wakes < 1u ||
	    (u.p.user_ff & 0x0fu) != 0x0fu || u.p.audit_pid != (uint32_t)self_pid || u.p.vch_ok != 1u ||
	    u.p.plug_xor != exp_xor || nshm[4] != 0x4e4f544bu) {
		return 0xbf;
	}

	/* 6. Cross-process verification via task_for_pid + TASK_DYLD_INFO + mach_vm_read_overwrite that dlclose() compacted to 3 images */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xc0;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xc1;
	struct spw_aii32 live_aii;
	memset(&live_aii, 0, sizeof(live_aii));
	if (mig_vm_read_overwrite(ctask, sreply, dyinfo[0], sizeof(live_aii), &live_aii) != 0) return 0xc2;
	if (live_aii.version != 17u || live_aii.infoArrayCount != 3u || *(uint32_t *)(&live_aii.rest[40]) < 4u) return 0xc3;

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4354;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc4;

	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x6f) return 0xc5;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	sys2(73, shva, 4096u);
	(void)sys1(267, (uint32_t)"/noti435");
	(void)sys1(10, (uint32_t)"/tmp/evt_xpc435");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, vport1);
	sys2(-18, stask, srv_port);
	sys2(-18, stask, ctask);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);
	sys2(-18, stask, shost);

	cputs("UNFAIR_KEV64_VOUCHER_OK!");
	return 0xaf;
}



/* #436 Helpers & Master Supervisor (--kdbgd): Native kdebug/os_signpost + work_interval_ctl (499) + CoreFoundation bplist00 */
struct kd_buf32_436 {
	uint64_t timestamp;
	uint32_t arg1;
	uint32_t arg2;
	uint32_t arg3;
	uint32_t arg4;
	uint32_t arg5;
	uint32_t debugid;
};

struct kbufinfo_436 {
	int32_t  nkdbufs;
	int32_t  nolog;
	uint32_t flags;
	int32_t  nkdthreads;
	int32_t  bufid;
};

struct wi_cparams_436 {
	uint64_t wicp_id;
	uint32_t wicp_port;
	uint32_t wicp_create_flags;
};

struct s_cf_kv436 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

static struct kd_buf32_436 g_kdbg_recs436[512];

static inline int32_t sys6_errno436(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static __attribute__((noinline)) int kdbg_sysctl436(int op, int val, int has_val, void *oldp, uint32_t *inout_len) {
	int mib[4];
	mib[0] = 1;
	mib[1] = 24;
	mib[2] = op;
	mib[3] = val;
	return sys6_errno436(202, (uint32_t)mib, has_val ? 4u : 3u, (uint32_t)oldp, (uint32_t)inout_len, 0u, 0u);
}

static __attribute__((noinline)) int wi_ctl436(uint32_t op, uint64_t wi_id, void *arg, uint32_t len) {
	return sys5_errno(499, op, (uint32_t)wi_id, (uint32_t)(wi_id >> 32), (uint32_t)arg, len);
}

static void s_put_be64(uint8_t *p, uint64_t v) {
	p[0] = (uint8_t)(v >> 56); p[1] = (uint8_t)(v >> 48);
	p[2] = (uint8_t)(v >> 40); p[3] = (uint8_t)(v >> 32);
	p[4] = (uint8_t)(v >> 24); p[5] = (uint8_t)(v >> 16);
	p[6] = (uint8_t)(v >> 8);  p[7] = (uint8_t)v;
}

static uint64_t s_get_be64(const uint8_t *p) {
	return ((uint64_t)p[0] << 56) | ((uint64_t)p[1] << 48) |
	       ((uint64_t)p[2] << 40) | ((uint64_t)p[3] << 32) |
	       ((uint64_t)p[4] << 24) | ((uint64_t)p[5] << 16) |
	       ((uint64_t)p[6] << 8)  | (uint64_t)p[7];
}

static uint32_t s_cstrlen(const char *s) {
	uint32_t n = 0u;
	while (s && s[n]) n++;
	return n;
}

static uint32_t s_emit_sized(uint8_t *out, uint32_t pos, uint32_t cap, uint8_t hi, const uint8_t *src, uint32_t len) {
	if (len < 15u) {
		if (pos + 1u + len > cap) return 0u;
		out[pos++] = (uint8_t)(hi | (uint8_t)len);
	} else {
		if (len > 255u || pos + 3u + len > cap) return 0u;
		out[pos++] = (uint8_t)(hi | 0x0fu);
		out[pos++] = 0x10u;
		out[pos++] = (uint8_t)len;
	}
	for (uint32_t i = 0u; i < len; i++) out[pos++] = src[i];
	return pos;
}

static __attribute__((noinline)) int s_bplist_encode(void *dst, uint32_t cap, const struct s_cf_kv436 *items, uint32_t count) {
	uint8_t *out = (uint8_t *)dst;
	uint16_t offs[32];
	uint32_t nobj = 1u + 2u * count;
	const char hdr[8] = { 'b', 'p', 'l', 'i', 's', 't', '0', '0' };
	for (uint32_t i = 0u; i < 8u; i++) out[i] = (uint8_t)hdr[i];
	uint32_t pos = 8u;
	offs[0] = (uint16_t)pos;
	out[pos++] = (uint8_t)(0xd0u | count);
	for (uint32_t i = 0u; i < count; i++) out[pos++] = (uint8_t)(1u + i);
	for (uint32_t i = 0u; i < count; i++) out[pos++] = (uint8_t)(1u + count + i);
	for (uint32_t i = 0u; i < count; i++) {
		offs[1u + i] = (uint16_t)pos;
		pos = s_emit_sized(out, pos, cap, 0x50u, (const uint8_t *)items[i].key, s_cstrlen(items[i].key));
		if (!pos) return -1;
	}
	for (uint32_t i = 0u; i < count; i++) {
		offs[1u + count + i] = (uint16_t)pos;
		if (items[i].vtype == 1u) {
			out[pos++] = 0x13u;
			s_put_be64(&out[pos], items[i].u64_val);
			pos += 8u;
		} else if (items[i].vtype == 2u) {
			pos = s_emit_sized(out, pos, cap, 0x50u, (const uint8_t *)items[i].ptr_val, items[i].ptr_len);
			if (!pos) return -2;
		} else {
			pos = s_emit_sized(out, pos, cap, 0x40u, (const uint8_t *)items[i].ptr_val, items[i].ptr_len);
			if (!pos) return -3;
		}
	}
	uint32_t otbl = pos;
	for (uint32_t i = 0u; i < nobj; i++) {
		out[pos++] = (uint8_t)(offs[i] >> 8);
		out[pos++] = (uint8_t)offs[i];
	}
	for (uint32_t i = 0u; i < 6u; i++) out[pos++] = 0u;
	out[pos++] = 2u;
	out[pos++] = 1u;
	s_put_be64(&out[pos], (uint64_t)nobj); pos += 8u;
	s_put_be64(&out[pos], 0ull);           pos += 8u;
	s_put_be64(&out[pos], (uint64_t)otbl); pos += 8u;
	return (int)pos;
}

static int s_parse_sized(const uint8_t *b, uint32_t blen, uint32_t off, uint8_t hi, const uint8_t **out_p, uint32_t *out_n) {
	if (off >= blen || (b[off] & 0xf0u) != hi) return -1;
	uint32_t n = (uint32_t)(b[off] & 0x0fu), hdr = 1u;
	if (n == 0x0fu) {
		if (off + 3u > blen || b[off + 1u] != 0x10u) return -1;
		n = b[off + 2u]; hdr = 3u;
	}
	if (off + hdr + n > blen) return -1;
	*out_p = &b[off + hdr]; *out_n = n;
	return 0;
}

static __attribute__((noinline)) int s_bplist_get(const void *blob, uint32_t blen, const char *wkey, uint32_t *vt, uint64_t *u64v, const void **ptrv, uint32_t *lenv) {
	if (!blob || blen < 42u) return -1;
	const uint8_t *b = (const uint8_t *)blob;
	const char hdr[8] = { 'b', 'p', 'l', 'i', 's', 't', '0', '0' };
	for (uint32_t i = 0u; i < 8u; i++) if (b[i] != (uint8_t)hdr[i]) return -2;
	const uint8_t *tr = &b[blen - 32u];
	if (tr[6] != 2u || tr[7] != 1u) return -3;
	uint32_t nobj = (uint32_t)s_get_be64(&tr[8]);
	uint32_t top  = (uint32_t)s_get_be64(&tr[16]);
	uint32_t otbl = (uint32_t)s_get_be64(&tr[24]);
	if (nobj == 0u || nobj > 64u || top >= nobj || otbl < 8u || otbl + nobj * 2u != blen - 32u) return -4;
	uint32_t toff = ((uint32_t)b[otbl + top * 2u] << 8) | b[otbl + top * 2u + 1u];
	if (toff < 8u || toff >= otbl || (b[toff] & 0xf0u) != 0xd0u) return -5;
	uint32_t dcnt = (uint32_t)(b[toff] & 0x0fu);
	uint32_t wlen = s_cstrlen(wkey);
	for (uint32_t i = 0u; i < dcnt; i++) {
		uint32_t kr = b[toff + 1u + i], vr = b[toff + 1u + dcnt + i];
		if (kr >= nobj || vr >= nobj) return -6;
		uint32_t ko = ((uint32_t)b[otbl + kr * 2u] << 8) | b[otbl + kr * 2u + 1u];
		const uint8_t *kp = 0; uint32_t kn = 0u;
		if (s_parse_sized(b, otbl, ko, 0x50u, &kp, &kn) != 0 || kn != wlen) continue;
		int eq = 1;
		for (uint32_t j = 0u; j < kn; j++) if (kp[j] != (uint8_t)wkey[j]) { eq = 0; break; }
		if (!eq) continue;
		uint32_t vo = ((uint32_t)b[otbl + vr * 2u] << 8) | b[otbl + vr * 2u + 1u];
		if (vo < 8u || vo >= otbl) return -7;
		if (b[vo] == 0x13u) {
			if (vo + 9u > otbl) return -8;
			if (vt) *vt = 1u;
			if (u64v) *u64v = s_get_be64(&b[vo + 1u]);
			return 0;
		} else if ((b[vo] & 0xf0u) == 0x50u) {
			const uint8_t *sp = 0; uint32_t sn = 0u;
			if (s_parse_sized(b, otbl, vo, 0x50u, &sp, &sn) != 0) return -9;
			if (vt) *vt = 2u; if (ptrv) *ptrv = sp; if (lenv) *lenv = sn;
			return 0;
		} else if ((b[vo] & 0xf0u) == 0x40u) {
			const uint8_t *dp = 0; uint32_t dn = 0u;
			if (s_parse_sized(b, otbl, vo, 0x40u, &dp, &dn) != 0) return -10;
			if (vt) *vt = 3u; if (ptrv) *ptrv = dp; if (lenv) *lenv = dn;
			return 0;
		}
	}
	return -11;
}

static int s_memeq436(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static __attribute__((noinline)) int run_kdbgd(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* 1. Materialize /tmp/libui431.dylib, /tmp/libplug433.dylib & /tmp/kdbg_wi436 */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/kdbg_wi436");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)pfd);

	int kbin = sys3e(5, (uint32_t)"/tmp/kdbg_wi436", 0x0601u, 0755u);
	if (kbin < 0 || write_all(kbin, (const char *)g_zrle_buf, (int)unpack_zrle(g_kdbg_wi436_zrle, (uint32_t)sizeof(g_kdbg_wi436_zrle))) < 0) return 0xb3;
	sys1(6, (uint32_t)kbin);

	/* 2. Configure 4-core XNU kdebug kernel trace buffers (nkdbufs=2048) & verify KERN_KDGETBUF */
	(void)kdbg_sysctl436(7 /* KERN_KDREMOVE */, 0, 0, 0, 0);
	if (kdbg_sysctl436(4 /* KERN_KDSETBUF */, 8192, 1, 0, 0) != 0) return 0xb4;
	if (kdbg_sysctl436(6 /* KERN_KDSETUP */, 0, 0, 0, 0) != 0) return 0xb5;
	if (kdbg_sysctl436(3 /* KERN_KDENABLE */, 1 /* KDEBUG_ENABLE_TRACE */, 1, 0, 0) != 0) return 0xb6;

	struct kbufinfo_436 kbinfo;
	memset(&kbinfo, 0, sizeof(kbinfo));
	uint32_t kbsz = sizeof(kbinfo);
	if (kdbg_sysctl436(5 /* KERN_KDGETBUF */, 0, 0, &kbinfo, &kbsz) != 0) return 0xb7;
	if (kbinfo.nkdbufs < 4096 || kbinfo.nolog != 0 || kbinfo.nkdthreads <= 0 || kbinfo.bufid != self_pid) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb7; }

	/* 3. Encode CoreFoundation bplist00 configuration dictionary into OOL VM page */
	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb8;
	struct s_cf_kv436 qitems[5];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "service";     qitems[0].vtype = 2u; qitems[0].ptr_val = "com.xnu.kdbg436"; qitems[0].ptr_len = 15u;
	qitems[1].key = "epoch";       qitems[1].vtype = 1u; qitems[1].u64_val = 0x436020260001ull;
	qitems[2].key = "deadline_us"; qitems[2].vtype = 1u; qitems[2].u64_val = 4000ull;
	qitems[3].key = "signpost";    qitems[3].vtype = 1u; qitems[3].u64_val = 0x21044360ull;
	qitems[4].key = "cookie";      qitems[4].vtype = 3u; qitems[4].ptr_val = "BPLIST436OK!";    qitems[4].ptr_len = 12u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 5u);
	if (req_bplen < 42) return 0xb8;

	/* 4. Publish TASK_BOOTSTRAP_PORT & forklessly posix_spawn /tmp/kdbg_wi436 */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb9;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb9;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb9;

	int cpid = 0;
	char *cav[3] = { "/tmp/kdbg_wi436", "--kdbg-436", (char *)0 };
	char *cev[2] = { "KDBG_ENV=436", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/kdbg_wi436", 0u, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) return 0xb9;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		struct mach_port_desc32 wip;
		uint32_t srv_pid;
		uint32_t wi_id_lo, wi_id_hi;
		uint8_t  tr[16];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, wi_notified;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 2500u, 0u) != 0) return 0xba;
	if (reg_rx.h.msgh_id != 0x4361 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 2u ||
	    reg_rx.sp.name == 0u || reg_rx.wip.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xba;
	uint32_t srv_port = reg_rx.sp.name;
	uint32_t wi_port  = reg_rx.wip.name;

	/* 5. Inspect & join child's IKOT_WORK_INTERVAL port across tasks via SYS_work_interval_ctl (499) */
	struct wi_cparams_436 wchk;
	memset(&wchk, 0, sizeof(wchk));
	if (wi_ctl436(9u /* GET_FLAGS */, (uint64_t)wi_port, &wchk, sizeof(wchk)) != 0 || wchk.wicp_create_flags != 0x7u) return 0xbb;
	if (wi_ctl436(5u /* JOIN */, (uint64_t)wi_port, 0, 0u) != 0) return 0xbc;

	/* 6. Emit supervisor signpost (SYS_kdebug_trace=180) & send zero-copy CoW OOL bplist00 request (0x4362) */
	if (sys5_errno(180, 0x2104435cu, (uint32_t)self_pid, (uint32_t)cpid, 0x4360cafeu, 0x7777u) != 0) return 0xbd;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4362;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u; /* MACH_MSG_VIRTUAL_COPY */
	rpc_q.ool.type = 1u; /* MACH_MSG_OOL_DESCRIPTOR */
	rpc_q.magic = 0x58504336u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xbe;

	/* Mutate sender page immediately post-send to prove XNU CoW OOL snapshot isolation */
	((volatile uint32_t *)req_va)[0] = 0xdeadbeefu;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) return 0xbe;
	if (rpc_p.h.msgh_id != 0x4363 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504336u || rpc_p.wi_notified != 1u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) return 0xbf;

	/* 7. Parse & validate bplist00 telemetry reply from /tmp/kdbg_wi436 */
	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4360u + s, b = 0x7700u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0, *dg_ptr = 0;
	uint32_t st_len = 0u, dg_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_elap = 0ull, rx_tbr = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "OK436", 5u)) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "elapsed_ticks", &vt, &rx_elap, 0, 0) != 0 || vt != 1u || rx_elap < 1000ull) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "tb_ratio", &vt, &rx_tbr, 0, 0) != 0 || vt != 1u || (rx_tbr >> 32) == 0ull || (rx_tbr & 0xffffffffull) == 0ull) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "digest", &vt, 0, &dg_ptr, &dg_len) != 0 || vt != 3u || dg_len != 8u || !s_memeq436(dg_ptr, "RTWI436!", 8u)) return 0xbf;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	/* 8. Stop live kdebug & drain merged 4-core kd_buf records via KERN_KDREADTR (10) */
	if (kdbg_sysctl436(3 /* KERN_KDENABLE */, 0, 1, 0, 0) != 0) return 0xc0;
	uint32_t sup_seen = 0u, start_mask = 0u, end_mask = 0u, end_xor = 0u;
	for (int pass = 0; pass < 24; pass++) {
		uint32_t inout = sizeof(g_kdbg_recs436); /* bytes in, record count out! */
		if (kdbg_sysctl436(10 /* KERN_KDREADTR */, 0, 0, g_kdbg_recs436, &inout) != 0) return 0xc0;
		if (inout == 0u) break;
		if (inout > 512u) return 0xc0;
		for (uint32_t i = 0u; i < inout; i++) {
			const struct kd_buf32_436 *r = &g_kdbg_recs436[i];
			uint32_t cpu = (uint32_t)(r->timestamp >> 56);
			if (r->debugid == 0x2104435cu) {
				if (r->arg1 == (uint32_t)self_pid && r->arg2 == (uint32_t)cpid && r->arg3 == 0x4360cafeu && r->arg5 != 0u && cpu < 4u) {
					sup_seen = 1u;
				}
			} else if (r->debugid == 0x21044361u) {
				uint32_t sl = r->arg1;
				if (sl < 4u && r->arg2 == (0x4360u + sl) && r->arg3 == (0xaaaa0000u | sl) && r->arg5 != 0u && cpu < 4u) {
					start_mask |= (1u << sl);
				}
			} else if (r->debugid == 0x21044362u) {
				uint32_t sl = r->arg1;
				if (sl < 4u && r->arg3 == (0xbbbb0000u | sl) && r->arg5 != 0u && cpu < 4u) {
					if ((end_mask & (1u << sl)) == 0u) {
						end_mask |= (1u << sl);
						end_xor ^= r->arg2;
					}
				}
			}
		}
	}
	(void)kdbg_sysctl436(7 /* KERN_KDREMOVE */, 0, 0, 0, 0);
	if (!sup_seen || start_mask != 0x0fu || end_mask != 0x0fu || end_xor != exp_xor) return 0xc1;

	/* 9. Unjoin supervisor from work_interval, verify dlclose() image count == 3, ack & reap child */
	if (wi_ctl436(5u /* JOIN (port=0 => leave) */, 0ull, 0, 0u) != 0) return 0xc2;
	sys2(-18, stask, wi_port);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xc3;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xc3;
	struct spw_aii32 live_aii;
	memset(&live_aii, 0, sizeof(live_aii));
	if (mig_vm_read_overwrite(ctask, sreply, dyinfo[0], sizeof(live_aii), &live_aii) != 0 || live_aii.infoArrayCount != 3u) return 0xc3;

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4364;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc4;

	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x70) return 0xc5;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/kdbg_wi436");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, ctask);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("KDEBUG_WORKINT_BPLIST_OK!");
	return 0xb0;
}



/* #437 Master Supervisor (--cfcoal): CoreFoundation CFRunLoop mk_timer (-91..-95) + Process Coalitions (458/459) + Kernel Ledger (373) */
struct spw_coal_info437 {
	struct {
		uint64_t psci_id;
		uint32_t psci_role;
		uint32_t psci_rsv1;
		uint64_t psci_rsv2;
	} info[2];
};

struct spw_adesc32_437 {
	uint32_t attr_size, attrp;
	uint32_t fa_size, fa;
	uint32_t pa_size, pa;
	uint32_t mac_size, mac;
	uint32_t coal_size, coal;
	uint32_t per_size, per;
	uint32_t cred_size, cred;
	uint32_t sub_size, sub;
	uint32_t conc_size, conc;
};

struct procinfo_coal437 {
	uint64_t coalition_id;
	uint32_t coalition_type;
	uint32_t coalition_tasks;
};

struct pid_coal437 {
	uint64_t cid[2];
	uint64_t rsv[3];
};

struct coal_rusage437 {
	uint64_t tasks_started;
	uint64_t tasks_exited;
	uint64_t time_nonempty;
	uint64_t cpu_time;
	uint64_t rest[40];
};

static inline int32_t sys4_errno437(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static inline int32_t proc_info437(int32_t callnum, int32_t pid, uint32_t flavor, void *buf, uint32_t bufsz) {
	register uint32_t r0 __asm__("r0") = (uint32_t)callnum;
	register uint32_t r1 __asm__("r1") = (uint32_t)pid;
	register uint32_t r2 __asm__("r2") = flavor;
	register uint32_t r3 __asm__("r3") = 0u;
	register uint32_t r4 __asm__("r4") = 0u;
	register uint32_t r5 __asm__("r5") = (uint32_t)buf;
	register uint32_t r6 __asm__("r6") = bufsz;
	register int32_t r12 __asm__("r12") = 336;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static __attribute__((noinline)) int run_cfcoal(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* 1. Materialize /tmp/libui431.dylib, /tmp/libplug433.dylib & /tmp/cfrun_coal437 */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/cfrun_coal437");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)pfd);

	int cbin = sys3e(5, (uint32_t)"/tmp/cfrun_coal437", 0x0601u, 0755u);
	if (cbin < 0 || write_all(cbin, (const char *)g_zrle_buf, (int)unpack_zrle(g_cfrun_coal437_zrle, (uint32_t)sizeof(g_cfrun_coal437_zrle))) < 0) return 0xb3;
	sys1(6, (uint32_t)cbin);

	/* 2. Create Resource Coalition (type=0, role=INTERACTIVE=4 => 0x400) & Jetsam Coalition (type=1, role=4 => 0x410) */
	uint64_t cid_res = 0ull, cid_jet = 0ull;
	if (sys3e(458 /* SYS_coalition */, 1u /* CREATE */, (uint32_t)&cid_res, 0x400u) != 0 || cid_res <= 2ull) return 0xb4;
	if (sys3e(458 /* SYS_coalition */, 1u /* CREATE */, (uint32_t)&cid_jet, 0x410u) != 0 || cid_jet <= 2ull) return 0xb4;

	const char cname[] = "com.xnu.cf437";
	uint32_t cnsz = sizeof(cname);
	if (sys4_errno437(459 /* SYS_coalition_info */, 2u /* SET_NAME */, (uint32_t)&cid_jet, (uint32_t)cname, (uint32_t)&cnsz) != 0) return 0xb5;

	/* Verify both newly created coalitions appear in system-wide PROC_INFO_CALL_LISTCOALITIONS (11) */
	struct procinfo_coal437 clist[16];
	memset(clist, 0, sizeof(clist));
	int lbytes = proc_info437(11 /* LISTCOALITIONS */, 1 /* ALL_COALS */, 0u, clist, sizeof(clist));
	if (lbytes < 32) return 0xb6;
	int seen_res = 0, seen_jet = 0;
	for (int i = 0; i < lbytes / (int)sizeof(struct procinfo_coal437) && i < 16; i++) {
		if (clist[i].coalition_id == cid_res && clist[i].coalition_type == 0u) seen_res = 1;
		if (clist[i].coalition_id == cid_jet && clist[i].coalition_type == 1u) seen_jet = 1;
	}
	if (!seen_res || !seen_jet) return 0xb6;

	/* 3. Encode bplist00 CFRunLoop request dictionary into OOL VM page */
	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb7;
	struct s_cf_kv436 qitems[5];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "mode";       qitems[0].vtype = 2u; qitems[0].ptr_val = "kCFRunLoopDefaultMode"; qitems[0].ptr_len = 21u;
	qitems[1].key = "coal_res";   qitems[1].vtype = 1u; qitems[1].u64_val = cid_res;
	qitems[2].key = "coal_jet";   qitems[2].vtype = 1u; qitems[2].u64_val = cid_jet;
	qitems[3].key = "timer_goal"; qitems[3].vtype = 1u; qitems[3].u64_val = 3ull;
	qitems[4].key = "token";      qitems[4].vtype = 3u; qitems[4].ptr_val = "CFRUN437OK!!";          qitems[4].ptr_len = 12u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 5u);
	if (req_bplen < 42) return 0xb7;

	/* 4. Publish TASK_BOOTSTRAP_PORT & posix_spawn /tmp/cfrun_coal437 directly into [cid_res, cid_jet] */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb8;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb8;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb8;

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_coal_info437 cinfo;
	memset(&cinfo, 0, sizeof(cinfo));
	cinfo.info[0].psci_id = cid_res;
	cinfo.info[0].psci_role = 1u; /* COALITION_TASKROLE_LEADER */
	cinfo.info[1].psci_id = cid_jet;
	cinfo.info[1].psci_role = 2u; /* COALITION_TASKROLE_XPC */

	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;
	adesc.coal_size = sizeof(cinfo);
	adesc.coal = (uint32_t)&cinfo;

	int cpid = 0;
	char *cav[3] = { "/tmp/cfrun_coal437", "--cfrun-437", (char *)0 };
	char *cev[2] = { "CFRUN_ENV=437", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/cfrun_coal437", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) return 0xb9;

	/* Verify child's coalition enrollment cross-process via PROC_PIDCOALITIONINFO (20) */
	struct pid_coal437 cpci;
	memset(&cpci, 0, sizeof(cpci));
	if (proc_info437(2 /* PIDINFO */, cpid, 20u /* PROC_PIDCOALITIONINFO */, &cpci, sizeof(cpci)) != (int)sizeof(cpci)) return 0xba;
	if (cpci.cid[0] != cid_res || cpci.cid[1] != cid_jet) return 0xba;

	/* Darwin 24 / iOS 18 (xnu-11417.140.69): SYS_coalition_policy_set (556) / get (557) */
	uint32_t cj_lo = (uint32_t)cid_jet, cj_hi = (uint32_t)(cid_jet >> 32);
	uint32_t cr_lo = (uint32_t)cid_res, cr_hi = (uint32_t)(cid_res >> 32);
	if (sys3e(557 /* coalition_policy_get */, cj_lo, cj_hi, 1u /* SUPPRESS */) != 0) return 0xc5;
	if (sys3e(557, cr_lo, cr_hi, 1u) != -45 /* -ENOTSUP */) return 0xc5;
	if (sys4_errno437(556 /* coalition_policy_set */, cr_lo, cr_hi, 1u, 1u) != -45) return 0xc6;
	if (sys4_errno437(556, 0xdeadbeefu, 0u, 1u, 1u) != -3 /* -ESRCH */) return 0xc6;
	if (sys4_errno437(556, cj_lo, cj_hi, 99u, 0u) != -22 /* -EINVAL */) return 0xc6;
	if (sys4_errno437(556, cj_lo, cj_hi, 1u, 2u) != -22 /* -EINVAL */) return 0xc6;

	int32_t tinfo437[24];
	memset(tinfo437, 0, sizeof(tinfo437));
	if (proc_info437(2 /* PIDINFO */, cpid, 4u /* TASKINFO */, tinfo437, sizeof(tinfo437)) != 96) return 0xc7;
	int32_t base_pri437 = tinfo437[23]; /* pti_priority @ offset 92 */
	if (base_pri437 <= 4 /* MAXPRI_THROTTLE */) return 0xc7;

	if (sys4_errno437(556, cj_lo, cj_hi, 1u, 1u /* DARWIN_BG */) != 0) return 0xc8;
	if (sys3e(557, cj_lo, cj_hi, 1u) != 1) return 0xc8;
	memset(tinfo437, 0, sizeof(tinfo437));
	if (proc_info437(2, cpid, 4u, tinfo437, sizeof(tinfo437)) != 96) return 0xc9;
	if (tinfo437[23] != 4 /* MAXPRI_THROTTLE */) return 0xc9;

	if (sys4_errno437(556, cj_lo, cj_hi, 1u, 0u /* NONE */) != 0) return 0xca;
	if (sys3e(557, cj_lo, cj_hi, 1u) != 0) return 0xca;
	memset(tinfo437, 0, sizeof(tinfo437));
	if (proc_info437(2, cpid, 4u, tinfo437, sizeof(tinfo437)) != 96) return 0xcb;
	if (tinfo437[23] != base_pri437) return 0xcb;
	cputs("D24_COALITION_POLICY_556_557_OK!");

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint64_t cid_res, cid_jet;
		uint8_t  tr[16];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, timers_fired;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 2500u, 0u) != 0) return 0xbb;
	if (reg_rx.h.msgh_id != 0x4371 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid ||
	    reg_rx.cid_res != cid_res || reg_rx.cid_jet != cid_jet) return 0xbb;
	uint32_t srv_port = reg_rx.sp.name;

	/* 5. Send XPC7 zero-copy CoW OOL bplist00 request (0x4372) into child's CFRunLoop & receive reply (0x4373) */
	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4372;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504337u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xbc;

	((volatile uint32_t *)req_va)[0] = 0xdeadbeefu;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) return 0xbd;
	if (rpc_p.h.msgh_id != 0x4373 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504337u || rpc_p.timers_fired != 3u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) return 0xbd;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4370u + s, b = 0x6600u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0, *dg_ptr = 0;
	uint32_t st_len = 0u, dg_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_lcpu = 0ull, rx_tf = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CF437", 5u)) return 0xbe;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbe;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "ledger_cpu", &vt, &rx_lcpu, 0, 0) != 0 || vt != 1u || rx_lcpu == 0ull) return 0xbe;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "timers_fired", &vt, &rx_tf, 0, 0) != 0 || vt != 1u || rx_tf != 3ull) return 0xbe;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "digest", &vt, 0, &dg_ptr, &dg_len) != 0 || vt != 3u || dg_len != 8u || !s_memeq436(dg_ptr, "COAL437!", 8u)) return 0xbe;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	/* 6. Verify dlclose() image count == 3, send 0x4374 ack & reap child */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbf;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbf;
	struct spw_aii32 live_aii;
	memset(&live_aii, 0, sizeof(live_aii));
	if (mig_vm_read_overwrite(ctask, sreply, dyinfo[0], sizeof(live_aii), &live_aii) != 0 || live_aii.infoArrayCount != 3u) return 0xbf;

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4374;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc0;

	int st = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&st, 0u, 0u);
	if (((st >> 8) & 0xff) != 0x71) return 0xc1;

	/* Release ctask Mach port BEFORE coalition_reap so task's last reference & coalition active count drop to 0! */
	sys2(-18, stask, srv_port);
	sys2(-18, stask, ctask);

	/* 7. Query rolled-up COALITION_INFO_RESOURCE_USAGE (1) & verify Darwin 24 352B (44x u64) tail copy */
	struct coal_rusage437 cru;
	memset(&cru, 0, sizeof(cru));
	for (int ci = 34; ci <= 39; ci++) cru.rest[ci] = 0xdeadbeefdeadbeefull;
	uint32_t crusz = sizeof(cru);
	if (sys4_errno437(459 /* SYS_coalition_info */, 1u /* RESOURCE_USAGE */, (uint32_t)&cid_res, (uint32_t)&cru, (uint32_t)&crusz) != 0) return 0xc2;
	if (cru.tasks_started != 1ull || cru.tasks_exited != 1ull || cru.cpu_time == 0ull) return 0xc2;
	if (cru.rest[34] != 0ull || cru.rest[35] != 0ull || cru.rest[36] == 0xdeadbeefdeadbeefull ||
	    cru.rest[37] != 0ull || cru.rest[38] != 0ull || cru.rest[39] != 0ull) return 0xc2;

	if (sys3e(458 /* SYS_coalition */, 2u /* TERMINATE */, (uint32_t)&cid_res, 0u) != 0) return 0xc3;
	if (sys3e(458 /* SYS_coalition */, 2u /* TERMINATE */, (uint32_t)&cid_jet, 0u) != 0) return 0xc3;
	if (sys3e(458 /* SYS_coalition */, 3u /* REAP */, (uint32_t)&cid_res, 0u) != 0) return 0xc4;
	if (sys3e(458 /* SYS_coalition */, 3u /* REAP */, (uint32_t)&cid_jet, 0u) != 0) return 0xc4;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/cfrun_coal437");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("CFRUNLOOP_COALITION_LEDGER_OK!");
	return 0xb1;
}


/* === Milestone #438: Real-Time mach_eventlink (MIG 716200..716203 + SYS 496..498) + Jetsam memorystatus (440/453/534) + os_reason/kcdata (520 + proc_info 24/25) === */
int sys9_u64_438(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint64_t *out_u64) __asm__("_sys9_u64_438");
__attribute__((naked, used, noinline))
int sys9_u64_438(uint32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint32_t w7, uint32_t w8, uint64_t *out_u64) {
	__asm__ volatile(
		"push {r4, r5, r6}\n\t"
		"mov r12, r0\n\t"
		"mov r0, r1\n\t"
		"mov r1, r2\n\t"
		"mov r2, r3\n\t"
		"ldr r3, [sp, #12]\n\t"
		"ldr r4, [sp, #16]\n\t"
		"ldr r5, [sp, #20]\n\t"
		"ldr r6, [sp, #24]\n\t"
		"svc #0x80\n\t"
		"ldr r2, [sp, #36]\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
		"1:\n\t"
		"cmp r2, #0\n\t"
		"beq 2f\n\t"
		"str r0, [r2, #0]\n\t"
		"str r1, [r2, #4]\n\t"
		"2:\n\t"
		"mov r0, #0\n\t"
		"pop {r4, r5, r6}\n\t"
		"bx lr\n\t"
	);
}

static inline int sys7_u64_438(int32_t num, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6, uint64_t *out_rv) {
	register uint32_t r0 __asm__("r0") = w0;
	register uint32_t r1 __asm__("r1") = w1;
	register uint32_t r2 __asm__("r2") = w2;
	register uint32_t r3 __asm__("r3") = w3;
	register uint32_t r4 __asm__("r4") = w4;
	register uint32_t r5 __asm__("r5") = w5;
	register uint32_t r6 __asm__("r6") = w6;
	register int32_t r12 __asm__("r12") = num;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mov %0, r0\n\t"
		"1:\n\t"
		: "+r"(err), "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	if (err != 0u) return -(int)err;
	if (out_rv) *out_rv = ((uint64_t)r0) | (((uint64_t)r1) << 32);
	return 0;
}

static inline int sys_memstat_ctl438(uint32_t cmd, int32_t pid, uint32_t flags, void *buf, uint32_t bufsz) {
	register uint32_t r0 __asm__("r0") = cmd;
	register uint32_t r1 __asm__("r1") = (uint32_t)pid;
	register uint32_t r2 __asm__("r2") = flags;
	register uint32_t r3 __asm__("r3") = (uint32_t)buf;
	register uint32_t r4 __asm__("r4") = bufsz;
	register int32_t r12 __asm__("r12") = 440;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

static inline uint64_t s_abs_time438(void) {
	uint32_t lo = 0u, hi = 0u;
	__asm__ volatile("isb\n\tmrrc p15, 0, %0, %1, c14" : "=r"(lo), "=r"(hi) :: "memory");
	return (((uint64_t)hi) << 32) | ((uint64_t)lo);
}

static int mig_evlink_create438(uint32_t task_self, uint32_t reply_port, uint32_t *out_p0, uint32_t *out_p1) {
	#pragma pack(push, 4)
	struct { struct mach_hdr32 h; uint8_t ndr[8]; uint32_t opt; } q;
	struct { struct mach_hdr32 h; uint32_t desc_cnt; struct mach_port_desc32 p[2]; uint8_t tr[16]; } rep;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(rep) rp; } u;
	memset(&u, 0, sizeof(u));
	u.rq.h.msgh_bits = 19u | (21u << 8);
	u.rq.h.msgh_size = 36u;
	u.rq.h.msgh_remote_port = task_self;
	u.rq.h.msgh_local_port = reply_port;
	u.rq.h.msgh_id = 716200;
	u.rq.ndr[4] = 1u;
	u.rq.opt = 1u; /* MELC_OPTION_NO_COPYIN */
	if (mach_msg7(&u, 0x113u, 36u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.rp.h.msgh_id != 716300 || (u.rp.h.msgh_bits & 0x80000000u) == 0u || u.rp.desc_cnt != 2u) return -2;
	*out_p0 = u.rp.p[0].name;
	*out_p1 = u.rp.p[1].name;
	return 0;
}

static int mig_evlink_assoc438(uint32_t el_port, uint32_t reply_port, uint32_t th_port) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 th;
		uint8_t ndr[8];
		uint32_t ca_w; uint64_t cm_w;
		uint32_t ca_s; uint64_t cm_s;
		uint32_t opt;
	} q;
	struct { struct mach_hdr32 h; uint8_t ndr[8]; int32_t ret; uint8_t tr[16]; } rep;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(rep) rp; } u;
	memset(&u, 0, sizeof(u));
	u.rq.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	u.rq.h.msgh_size = 76u;
	u.rq.h.msgh_remote_port = el_port;
	u.rq.h.msgh_local_port = reply_port;
	u.rq.h.msgh_id = 716202;
	u.rq.desc_cnt = 1u;
	u.rq.th.name = th_port;
	u.rq.th.disposition = 19u;
	u.rq.th.type = 0u;
	u.rq.ndr[4] = 1u;
	u.rq.opt = 0u;
	if (mach_msg7(&u, 0x113u, 76u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.rp.h.msgh_id != 716302 || u.rp.ret != 0) return -2;
	return 0;
}

static int mig_evlink_disassoc438(uint32_t el_port, uint32_t reply_port) {
	#pragma pack(push, 4)
	struct { struct mach_hdr32 h; uint8_t ndr[8]; uint32_t opt; } q;
	struct { struct mach_hdr32 h; uint8_t ndr[8]; int32_t ret; uint8_t tr[16]; } rep;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(rep) rp; } u;
	memset(&u, 0, sizeof(u));
	u.rq.h.msgh_bits = 19u | (21u << 8);
	u.rq.h.msgh_size = 36u;
	u.rq.h.msgh_remote_port = el_port;
	u.rq.h.msgh_local_port = reply_port;
	u.rq.h.msgh_id = 716203;
	u.rq.ndr[4] = 1u;
	u.rq.opt = 0u;
	if (mach_msg7(&u, 0x113u, 36u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.rp.h.msgh_id != 716303 || u.rp.ret != 0) return -2;
	return 0;
}

static int mig_evlink_destroy438(uint32_t el_port, uint32_t reply_port) {
	#pragma pack(push, 4)
	struct { struct mach_hdr32 h; } q;
	struct { struct mach_hdr32 h; uint8_t ndr[8]; int32_t ret; uint8_t tr[16]; } rep;
	#pragma pack(pop)
	union { typeof(q) rq; typeof(rep) rp; } u;
	memset(&u, 0, sizeof(u));
	u.rq.h.msgh_bits = 19u | (21u << 8);
	u.rq.h.msgh_size = 24u;
	u.rq.h.msgh_remote_port = el_port;
	u.rq.h.msgh_local_port = reply_port;
	u.rq.h.msgh_id = 716201;
	if (mach_msg7(&u, 0x113u, 24u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.rp.h.msgh_id != 716301 || u.rp.ret != 0) return -2;
	return 0;
}

struct memstat_prio_props438 {
	int32_t  priority;
	uint64_t user_data;
};

struct memstat_prio_entry_s438 {
	int32_t  pid;
	int32_t  priority;
	uint64_t user_data;
	int32_t  limit;
	uint32_t state;
};

struct memstat_memlimit_s438 {
	int32_t  memlimit_active;
	uint32_t memlimit_active_attr;
	int32_t  memlimit_inactive;
	uint32_t memlimit_inactive_attr;
};

struct proc_exitreasonbasic438 {
	uint32_t beri_namespace;
	uint64_t beri_code;
	uint64_t beri_flags;
	uint32_t beri_reason_buf_size;
} __attribute__((packed));

struct proc_exitreasoninfo438 {
	uint32_t eri_namespace;
	uint64_t eri_code;
	uint64_t eri_flags;
	uint32_t eri_reason_buf_size;
	uint64_t eri_kcd_buf;
} __attribute__((packed));

struct kcd_hdr438 {
	uint32_t type;
	uint32_t size;
	uint64_t flags;
} __attribute__((packed));

static __attribute__((noinline)) int run_evjet(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* 1. Materialize /tmp/libui431.dylib, /tmp/libplug433.dylib & /tmp/evlink_jet438 */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/evlink_jet438");
	(void)sys1(267, (uint32_t)"/rtel438");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb3;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb3;
	sys1(6, (uint32_t)pfd);

	int jbin = sys3e(5, (uint32_t)"/tmp/evlink_jet438", 0x0601u, 0755u);
	if (jbin < 0 || write_all(jbin, (const char *)g_zrle_buf, (int)unpack_zrle(g_evlink_jet438_zrle, (uint32_t)sizeof(g_evlink_jet438_zrle))) < 0) return 0xb3;
	sys1(6, (uint32_t)jbin);

	/* 2. Query system memorystatus_get_level (453) & create /rtel438 shared-memory ring */
	int32_t mlvl[2] = { -1, -1 };
	if (sys3e(453, (uint32_t)&mlvl[0], 0u, 0u) != 0 || mlvl[0] < 0 || mlvl[0] > 100) return 0xb4;

	int shfd = sys3e(266, (uint32_t)"/rtel438", 0x0a02u, 0600u);
	if (shfd < 0) return 0xb4;
	if (sys4e(201, (uint32_t)shfd, 0u, 4096u, 0u) != 0) return 0xb4;
	uint32_t shva = sys_mmap_shared_rw(shfd, 4096u);
	sys1(6, (uint32_t)shfd);
	if (shva < 0x4000u || shva >= 0xf0000000u) return 0xb4;
	volatile uint32_t *shm = (volatile uint32_t *)shva;
	for (uint32_t i = 0u; i < 64u; i++) shm[i] = 0u;
	shm[0] = 0x45564c38u; /* "EVL8" */
	shm[1] = 4u;
	__asm__ volatile("dmb ish" ::: "memory");

	/* 3. Create bidirectional IKOT_EVENTLINK pair (MIG 716200) & associate supervisor thread (MIG 716202) */
	uint32_t el_sup = 0u, el_child = 0u;
	if (mig_evlink_create438(stask, sreply, &el_sup, &el_child) != 0 || el_sup == 0u || el_child == 0u || el_sup == el_child) return 0xb5;
	uint32_t sthp = (uint32_t)sys0(-27);
	if (mig_evlink_assoc438(el_sup, sreply, sthp) != 0) return 0xb5;
	sys2(-18, stask, sthp);

	/* 4. Publish TASK_BOOTSTRAP_PORT & posix_spawn /tmp/evlink_jet438 */
	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb6;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb6;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb6;

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/evlink_jet438", "--evlink-438", (char *)0 };
	char *cev[2] = { "EVLINK_ENV=438", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/evlink_jet438", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) return 0xb7;

	/* 5. Configure RunningBoard / Jetsam priority band (100) & memory limits (64/32 MB) via SYS_memorystatus_control (440) */
	if (sys_memstat_ctl438(16u /* SET_PROCESS_IS_MANAGED */, cpid, 1u, 0, 0u) != 0) return 0xb8;
	if (sys_memstat_ctl438(17u /* GET_PROCESS_IS_MANAGED */, cpid, 0u, 0, 0u) != 1) return 0xb8;

	struct memstat_prio_props438 mpp;
	memset(&mpp, 0, sizeof(mpp));
	mpp.priority = 100; /* JETSAM_PRIORITY_FOREGROUND */
	mpp.user_data = 0x4380deadbeef4380ull;
	if (sys_memstat_ctl438(2u /* SET_PRIORITY_PROPERTIES */, cpid, 1u /* ASSERTION */, &mpp, sizeof(mpp)) != 0) return 0xb8;

	struct memstat_memlimit_s438 mmp_set, mmp_get;
	memset(&mmp_set, 0, sizeof(mmp_set));
	mmp_set.memlimit_active = 64;
	mmp_set.memlimit_active_attr = 0u;
	mmp_set.memlimit_inactive = 32;
	mmp_set.memlimit_inactive_attr = 1u; /* MEMORYSTATUS_MEMLIMIT_ATTR_FATAL */
	if (sys_memstat_ctl438(7u /* SET_MEMLIMIT_PROPERTIES */, cpid, 0u, &mmp_set, sizeof(mmp_set)) != 0) return 0xb8;

	memset(&mmp_get, 0, sizeof(mmp_get));
	if (sys_memstat_ctl438(8u /* GET_MEMLIMIT_PROPERTIES */, cpid, 0u, &mmp_get, sizeof(mmp_get)) != 0) return 0xb9;
	if (mmp_get.memlimit_active != 64 || mmp_get.memlimit_inactive != 32 || (mmp_get.memlimit_inactive_attr & 1u) == 0u) return 0xb9;

	struct memstat_prio_entry_s438 mpe_one, mpe_list[16];
	memset(&mpe_one, 0, sizeof(mpe_one));
	if (sys_memstat_ctl438(1u /* GET_PRIORITY_LIST */, cpid, 0u, &mpe_one, sizeof(mpe_one)) != (int)sizeof(mpe_one)) return 0xb9;
	if (mpe_one.pid != cpid || mpe_one.priority != 100 || mpe_one.user_data != 0x4380deadbeef4380ull || mpe_one.limit != 64) return 0xb9;

	memset(mpe_list, 0, sizeof(mpe_list));
	int list_sz = sys_memstat_ctl438(1u /* GET_PRIORITY_LIST */, 0, 0u, 0, 0u);
	if (list_sz < (int)sizeof(mpe_one) || list_sz > (int)sizeof(mpe_list)) return 0xb9;
	int got_sz = sys_memstat_ctl438(1u /* GET_PRIORITY_LIST */, 0, 0u, mpe_list, (uint32_t)list_sz);
	if (got_sz < (int)sizeof(mpe_one)) return 0xb9;
	int found_in_jetsam = 0;
	for (int i = 0; i < got_sz / (int)sizeof(mpe_one) && i < 16; i++) {
		if (mpe_list[i].pid == cpid && mpe_list[i].priority == 100 && mpe_list[i].limit == 64) found_in_jetsam = 1;
	}
	if (!found_in_jetsam) return 0xb9;

	/* Darwin 24 / iOS 18 (xnu-11417.140.69): MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2 (35, 128 B/entry) */
	struct {
		int32_t pid;
		int32_t priority;
		uint64_t user_data;
		int32_t limit;
		uint32_t state;
		uint64_t priority_start_mtime;
		uint8_t reserved[96];
	} v2_one;
	static uint8_t v2_list_raw[128 * 16];
	memset(&v2_one, 0xaa, sizeof(v2_one));
	if (sys_memstat_ctl438(35u, cpid, 0u, &v2_one, 64u) != -22 /* -EINVAL */) return 0xd0;
	if (sys_memstat_ctl438(35u, cpid, 0u, &v2_one, sizeof(v2_one)) != 128) return 0xd0;
	if (v2_one.pid != cpid || v2_one.priority != 100 || v2_one.user_data != 0x4380deadbeef4380ull ||
	    v2_one.limit != 64 || v2_one.priority_start_mtime == 0ull) return 0xd0;
	int v2_sz = sys_memstat_ctl438(35u, 0, 0u, 0, 0u);
	if (v2_sz < 128 || (v2_sz % 128) != 0 || v2_sz > (int)sizeof(v2_list_raw)) return 0xd1;
	int v2_got = sys_memstat_ctl438(35u, 0, 0u, v2_list_raw, (uint32_t)v2_sz);
	if (v2_got < 128 || (v2_got % 128) != 0) return 0xd1;
	int found_v2 = 0;
	for (int i = 0; i < v2_got / 128 && i < 16; i++) {
		int32_t *w = (int32_t *)(void *)(v2_list_raw + (i * 128));
		if (w[0] == cpid && w[1] == 100 && w[4] == 64) found_v2 = 1;
	}
	if (!found_v2) return 0xd1;
	cputs("D24_MEMSTAT_PRIORITY_V2_CMD35_OK!");

	/* Darwin 24 / iOS 18 (xnu-11417.140.69): MEMORYSTATUS_CMD_GET_KILL_COUNTS (37, 18 * u32 = 72 B) */
	uint32_t kc37[18];
	memset(kc37, 0xaa, sizeof(kc37));
	if (sys_memstat_ctl438(37u, 100, 0u, kc37, 10u) != -22 /* -EINVAL */) return 0xd2;
	if (sys_memstat_ctl438(37u, -1, 0u, kc37, sizeof(kc37)) != -22 /* -EINVAL */) return 0xd2;
	if (sys_memstat_ctl438(37u, 211, 0u, kc37, sizeof(kc37)) != -22 /* -EINVAL */) return 0xd2;
	if (sys_memstat_ctl438(37u, 100, 0u, kc37, sizeof(kc37)) != 0) return 0xd2;
	if (kc37[0] != 0u || kc37[16] != 0u) return 0xd2;
	if (sys_memstat_ctl438(37u, 100, 1u /* CLEAR */, kc37, sizeof(kc37)) != 0) return 0xd2;
	cputs("D24_MEMSTAT_KILL_COUNTS_CMD37_OK!");

	/* 6. Receive child service registration (0x4381) & send el_child + CoW OOL bplist00 request (0x4382) */
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t  tr[16];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 elp;
		struct mach_ool_desc32  ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 2500u, 0u) != 0) return 0xba;
	if (reg_rx.h.msgh_id != 0x4381 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xba;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xbb;
	struct s_cf_kv436 qitems[4];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";              qitems[0].vtype = 2u; qitems[0].ptr_val = "evlink_jetsam"; qitems[0].ptr_len = 13u;
	qitems[1].key = "rounds";          qitems[1].vtype = 1u; qitems[1].u64_val = 4ull;
	qitems[2].key = "expect_limit_mb"; qitems[2].vtype = 1u; qitems[2].u64_val = 64ull;
	qitems[3].key = "token";           qitems[3].vtype = 3u; qitems[3].ptr_val = "EVJET438";      qitems[3].ptr_len = 8u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 4u);
	if (req_bplen < 40) return 0xbb;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4382;
	rpc_q.desc_cnt = 2u;
	rpc_q.elp.name = el_child;
	rpc_q.elp.disposition = 19u; /* COPY_SEND */
	rpc_q.elp.type = 0u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504338u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xbc;

	((volatile uint32_t *)req_va)[0] = 0xdead4380u;
	sys3(-12, stask, req_va, 4096u);
	sys2(-18, stask, el_child);

	/* 7. Wait for child association ready flag & execute 4 real-time mach_eventlink direct handoff rounds */
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		__asm__ volatile("dmb ish" ::: "memory");
		if (shm[2] == 1u) break;
		sys1(-59, 0u);
	}
	if (shm[2] != 1u) return 0xbd;

	uint64_t deadline = s_abs_time438() + 48000000ull; /* +2.5s @ 19.2MHz */
	for (uint32_t r = 0u; r < 4u; r++) {
		uint32_t in_v = 0x43800000u ^ (r * 0x1111u) ^ (uint32_t)cpid;
		shm[8u + r] = in_v;
		__asm__ volatile("dmb ish" ::: "memory");

		uint64_t el_rv = 0ull;
		if (sys9_u64_438(498u /* mach_eventlink_signal_wait_until */,
		    el_sup, r, 0u, 0u, 0u, (uint32_t)deadline, (uint32_t)(deadline >> 32),
		    1u /* KERN_CLOCK_MACH_ABSOLUTE_TIME */, 0u /* MELSW_OPTION_NONE */, &el_rv) != 0) return 0xbe;
		if (((el_rv >> 56) & 0xffull) != 0ull || (el_rv & 0x00ffffffffffffffull) != (uint64_t)(r + 1u)) return 0xbe;

		__asm__ volatile("dmb ish" ::: "memory");
		uint32_t a = in_v & 0xffffu, b = 0x4380u + r;
		uint32_t exp_out = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		if (shm[16u + r] != exp_out) return 0xbf;
	}

	/* Verify non-blocking MELSW_OPTION_NO_WAIT (1) on wait_until (497) returns KERN_OPERATION_TIMED_OUT (49) & count == 4 */
	uint64_t nw_rv = 0ull;
	if (sys7_u64_438(497 /* mach_eventlink_wait_until */,
	    el_sup, 4u, 0u, (uint32_t)deadline, (uint32_t)(deadline >> 32), 1u, 1u /* NO_WAIT */, &nw_rv) != 0) return 0xc0;
	if (((nw_rv >> 56) & 0xffull) != 49ull || (nw_rv & 0x00ffffffffffffffull) != 4ull) return 0xc0;

	/* 8. Receive child XPC8 bplist00 reply (0x4383), then disassociate & destroy el_sup cleanly */
	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) return 0xc1;
	if (rpc_p.h.msgh_id != 0x4383 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504338u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) return 0xc1;

	if (mig_evlink_disassoc438(el_sup, sreply) != 0) return 0xc2;
	if (mig_evlink_destroy438(el_sup, sreply) != 0) return 0xc2;
	sys2(-18, stask, el_sup);

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4380u + s, b = 0x7700u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0, *dg_ptr = 0;
	uint32_t st_len = 0u, dg_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_rnd = 0ull, rx_prio = 0ull, rx_avail = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "EV438", 5u)) return 0xc3;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xc3;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "el_rounds", &vt, &rx_rnd, 0, 0) != 0 || vt != 1u || rx_rnd != 4ull) return 0xc3;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "jet_prio", &vt, &rx_prio, 0, 0) != 0 || vt != 1u || rx_prio != 100ull) return 0xc3;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "avail_mem", &vt, &rx_avail, 0, 0) != 0 || vt != 1u || rx_avail == 0ull || rx_avail > (64ull << 20)) return 0xc3;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "digest", &vt, 0, &dg_ptr, &dg_len) != 0 || vt != 3u || dg_len != 8u || !s_memeq436(dg_ptr, "EVJET438", 8u)) return 0xc3;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	/* Verify dlclose() image compaction == 3, send 0x4384 ack & reap child (0x72) */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xc4;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xc4;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4384;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc5;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x72) return 0xc5;
	sys2(-18, stask, srv_port);

	/* 9. Part C: Structured os_reason / kcdata Exit Reason Telemetry (SYS_terminate_with_payload = 520 + proc_info 24/25) */
	int32_t is_vic = 0;
	int vpid = sys_fork_pair(&is_vic);
	if (vpid < 0) return 0xc6;
	if (is_vic) {
		/* Block quietly until supervisor terminates with structured RunningBoard os_reason payload */
		uint64_t far = s_abs_time438() + 96000000ull;
		sys2(-90 /* mach_wait_until_trap */, (uint32_t)far, (uint32_t)(far >> 32));
		sys1(1, 0x99u);
	}

	int kq = sys0(362);
	if (kq < 0) return 0xc6;
	struct kevent32 kev_in, kev_out;
	memset(&kev_in, 0, sizeof(kev_in));
	memset(&kev_out, 0, sizeof(kev_out));
	kev_in.ident = (uint32_t)vpid;
	kev_in.filter = -5; /* EVFILT_PROC */
	kev_in.flags = 0x0015u; /* EV_ADD | EV_ENABLE | EV_ONESHOT */
	kev_in.fflags = 0x80000000u; /* NOTE_EXIT */
	if (sys6(363, (uint32_t)kq, (uint32_t)&kev_in, 1u, 0u, 0u, 0u) < 0) return 0xc6;

	uint32_t rbd_payload[4] = { 0x52424438u /* "RBD8" */, (uint32_t)vpid, 64u, 32u };
	const char *rbd_desc = "rbd_jetsam_438";
	if (sys9_u64_438(520u /* SYS_terminate_with_payload */,
	    (uint32_t)vpid,
	    15u /* OS_REASON_RUNNINGBOARD */,
	    0x4380cafeu, 0x00000438u /* reason_code = 0x000004384380cafeULL */,
	    (uint32_t)rbd_payload, sizeof(rbd_payload),
	    (uint32_t)rbd_desc,
	    1u /* OS_REASON_FLAG_NO_CRASH_REPORT */, 0u,
	    0) != 0) return 0xc7;

	struct { int32_t tv_sec; int32_t tv_nsec; } kts = { 3, 0 };
	if (sys6(363, (uint32_t)kq, 0u, 0u, (uint32_t)&kev_out, 1u, (uint32_t)&kts) != 1) return 0xc7;
	sys1(6, (uint32_t)kq);

	/* Query PROC_PIDEXITREASONBASICINFO (25) & PROC_PIDEXITREASONINFO (24) on zombie BEFORE wait4 reaps it */
	struct proc_exitreasonbasic438 beri;
	memset(&beri, 0, sizeof(beri));
	int got_beri = -1;
	for (uint32_t tr = 0u; tr < 10000u; tr++) {
		got_beri = proc_info437(2 /* PIDINFO */, vpid, 25u /* PROC_PIDEXITREASONBASICINFO */, &beri, sizeof(beri));
		if (got_beri == (int)sizeof(beri)) break;
		sys1(-59, 0u);
	}
	if (got_beri != (int)sizeof(beri)) return 0xc8;
	if (beri.beri_namespace != 15u || beri.beri_code != 0x000004384380cafeull || beri.beri_reason_buf_size < 48u) return 0xc8;

	uint8_t kcd_buf[512];
	memset(kcd_buf, 0, sizeof(kcd_buf));
	struct proc_exitreasoninfo438 eri;
	memset(&eri, 0, sizeof(eri));
	eri.eri_reason_buf_size = sizeof(kcd_buf);
	eri.eri_kcd_buf = (uint64_t)(uint32_t)kcd_buf;
	if (proc_info437(2 /* PIDINFO */, vpid, 24u /* PROC_PIDEXITREASONINFO */, &eri, sizeof(eri)) != (int)sizeof(eri)) return 0xc9;
	if (eri.eri_namespace != 15u || eri.eri_code != 0x000004384380cafeull || eri.eri_reason_buf_size != beri.beri_reason_buf_size) return 0xc9;

	/* Parse kernel kcdata container (0x53A20900 KCDATA_BUFFER_BEGIN_OS_REASON .. 0xF19158ED KCDATA_TYPE_BUFFER_END) */
	const struct kcd_hdr438 *kh0 = (const struct kcd_hdr438 *)&kcd_buf[0];
	if (kh0->type != 0x53a20900u) return 0xca;
	int saw_desc = 0, saw_pay = 0, saw_end = 0;
	uint32_t koff = 0u;
	while (koff + 16u <= eri.eri_reason_buf_size) {
		const struct kcd_hdr438 *it = (const struct kcd_hdr438 *)&kcd_buf[koff];
		if (it->type == 0xf19158edu) { saw_end = 1; break; }
		if (koff + 16u + it->size > eri.eri_reason_buf_size) return 0xca;
		const uint8_t *pdata = &kcd_buf[koff + 16u];
		if (it->type == 0x1002u && it->size >= 14u && s_memeq436(pdata, "rbd_jetsam_438", 14u)) saw_desc = 1;
		if (it->type == 0x1003u && it->size >= 16u && s_memeq436(pdata, rbd_payload, 16u)) saw_pay = 1;
		koff += 16u + it->size;
	}
	if (!saw_desc || !saw_pay || !saw_end) return 0xca;

	int vst = 0;
	sys4(7, (uint32_t)vpid, (uint32_t)&vst, 0u, 0u);
	if ((vst & 0x7f) != 9 /* SIGKILL */) return 0xcb;

	/* 10. Clean teardown */
	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	sys2(73, shva, 4096u);
	(void)sys1(267, (uint32_t)"/rtel438");
	(void)sys1(10, (uint32_t)"/tmp/evlink_jet438");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("EVENTLINK_JETSAM_KCDATA_OK!");
	return 0xb2;
}


/* === Milestone #439 Supervisor: Dynamic Kernel Workloop Cross-Process Introspection + NECP + AIO/pwritev/preadv === */
static int proc_info_arg64_439(int32_t callnum, int32_t pid, uint32_t flavor, uint64_t arg, void *buf, int32_t bufsz) {
	register uint32_t r0 __asm__("r0") = (uint32_t)callnum;
	register uint32_t r1 __asm__("r1") = (uint32_t)pid;
	register uint32_t r2 __asm__("r2") = flavor;
	register uint32_t r3 __asm__("r3") = (uint32_t)arg;
	register uint32_t r4 __asm__("r4") = (uint32_t)(arg >> 32);
	register uint32_t r5 __asm__("r5") = (uint32_t)buf;
	register uint32_t r6 __asm__("r6") = (uint32_t)bufsz;
	register int32_t r12 __asm__("r12") = 336;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

static __attribute__((noinline)) int run_wlnecp(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/wl_necp439");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)pfd);

	uint32_t raw_len439 = unpack_zrle(g_wl_necp439_zrle, (uint32_t)sizeof(g_wl_necp439_zrle));
	int wbin = sys3e(5, (uint32_t)"/tmp/wl_necp439", 0x0601u, 0755u);
	if (wbin < 0 || raw_len439 < 4096u || write_all(wbin, (const char *)g_zrle_buf, (int)raw_len439) < 0) return 0xb4;
	sys1(6, (uint32_t)wbin);

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb5;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb5;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb5;

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/wl_necp439", "--wlnecp-439", (char *)0 };
	char *cev[2] = { "WLNECP_ENV=439", (char *)0 };
	if (sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/wl_necp439", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev) != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint64_t wl_id;
		uint8_t  tr[16];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4391 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid || reg_rx.wl_id != 0x43900001deadbeefull) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	/* Cross-process inspect child's live dynamic kqworkloop via PROC_PIDLISTDYNKQUEUES (27) & PIDDYNKQUEUEINFO (13) */
	uint64_t c_dqids[8];
	memset(c_dqids, 0, sizeof(c_dqids));
	int dq_cnt = proc_info_arg64_439(2 /* PIDINFO */, cpid, 27u /* LISTDYNKQUEUES */, 0ull, c_dqids, sizeof(c_dqids));
	if (dq_cnt < 1) return 0xb8;
	int saw_cwl = 0;
	for (int i = 0; i < dq_cnt && i < 8; i++) {
		if (c_dqids[i] == reg_rx.wl_id) saw_cwl = 1;
	}
	if (!saw_cwl) return 0xb8;

	uint8_t c_kqdi[208];
	memset(c_kqdi, 0, sizeof(c_kqdi));
	if (proc_info_arg64_439(13 /* PIDDYNKQUEUEINFO */, cpid, 0u, reg_rx.wl_id, c_kqdi, sizeof(c_kqdi)) != 208) return 0xb8;
	if (((*(const uint32_t *)&c_kqdi[136]) & 0x80u) == 0u || c_kqdi[169] != 47u) return 0xb8;

	/* Send XPC9 CoW OOL bplist00 request (0x4392) & verify reply (0x4393) */
	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb9;
	struct s_cf_kv436 qitems[3];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";     qitems[0].vtype = 2u; qitems[0].ptr_val = "wl_necp_aio"; qitems[0].ptr_len = 11u;
	qitems[1].key = "wl_pri"; qitems[1].vtype = 1u; qitems[1].u64_val = 47ull;
	qitems[2].key = "token";  qitems[2].vtype = 3u; qitems[2].ptr_val = "WLNECP39";    qitems[2].ptr_len = 8u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 3u);
	if (req_bplen < 36) return 0xb9;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4392;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504339u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xba;

	((volatile uint32_t *)req_va)[0] = 0xdead4390u;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0) return 0xbb;
	if (rpc_p.h.msgh_id != 0x4393 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504339u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) return 0xbb;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4390u + s, b = 0x8800u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0, *dg_ptr = 0;
	uint32_t st_len = 0u, dg_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_evc = 0ull, rx_nif = 0ull, rx_aio = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "WL439", 5u)) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wl_evcnt", &vt, &rx_evc, 0, 0) != 0 || vt != 1u || rx_evc < 2ull) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "necp_if", &vt, &rx_nif, 0, 0) != 0 || vt != 1u || rx_nif != 1ull) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "aio_bytes", &vt, &rx_aio, 0, 0) != 0 || vt != 1u || rx_aio != 96ull) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "digest", &vt, 0, &dg_ptr, &dg_len) != 0 || vt != 3u || dg_len != 8u || !s_memeq436(dg_ptr, "WLNECP39", 8u)) return 0xbc;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	/* Verify child destroyed its dynamic kqworkloop & compacted dylibs via dlclose() (4 -> 3) */
	if (proc_info_arg64_439(13 /* PIDDYNKQUEUEINFO */, cpid, 0u, reg_rx.wl_id, c_kqdi, sizeof(c_kqdi)) != -3 /* -ESRCH */) return 0xbd;

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbd;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbd;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4394;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbe;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x73) return 0xbe;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/wl_necp439");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("WORKLOOP_NECP_AIO_OK!");
	return 0xb3;
}

/* === Milestone #440 Supervisor: NECP Session Firewall (522/523) + Mach-O Code Signing (F_ADDSIGS 59 + csops 169 + csops_audittoken 170) + proc_uuid_policy (452) + SFI (456/457) + KAS Info (439) === */
static int sys6e_440(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register uint32_t r5 __asm__("r5") = a5;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int)r0;
}

static inline uint32_t sha1_rol32(uint32_t x, uint32_t n) {
	return (x << n) | (x >> (32u - n));
}

static inline void put_be32_440(uint8_t *p, uint32_t v) {
	p[0] = (uint8_t)(v >> 24);
	p[1] = (uint8_t)(v >> 16);
	p[2] = (uint8_t)(v >> 8);
	p[3] = (uint8_t)(v);
}

static void sha1_block_440(uint32_t h[5], const uint8_t blk[64]) {
	uint32_t w[80];
	for (uint32_t i = 0u; i < 16u; i++) {
		w[i] = ((uint32_t)blk[i * 4u] << 24) | ((uint32_t)blk[i * 4u + 1u] << 16) |
		       ((uint32_t)blk[i * 4u + 2u] << 8) | (uint32_t)blk[i * 4u + 3u];
	}
	for (uint32_t i = 16u; i < 80u; i++) {
		w[i] = sha1_rol32(w[i - 3u] ^ w[i - 8u] ^ w[i - 14u] ^ w[i - 16u], 1u);
	}
	uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
	for (uint32_t i = 0u; i < 80u; i++) {
		uint32_t f, k;
		if (i < 20u)      { f = (b & c) | ((~b) & d); k = 0x5A827999u; }
		else if (i < 40u) { f = b ^ c ^ d;            k = 0x6ED9EBA1u; }
		else if (i < 60u) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDCu; }
		else              { f = b ^ c ^ d;            k = 0xCA62C1D6u; }
		uint32_t tmp = sha1_rol32(a, 5u) + f + e + k + w[i];
		e = d; d = c; c = sha1_rol32(b, 30u); b = a; a = tmp;
	}
	h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
}

static void sha1_compute_440(const uint8_t *msg, uint32_t len, uint8_t out20[20]) {
	uint32_t h[5] = { 0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u };
	uint32_t off = 0u;
	while (off + 64u <= len) {
		sha1_block_440(h, msg + off);
		off += 64u;
	}
	uint8_t tail[128];
	memset(tail, 0, sizeof(tail));
	uint32_t rem = len - off;
	for (uint32_t i = 0u; i < rem; i++) tail[i] = msg[off + i];
	tail[rem] = 0x80u;
	uint32_t total_blk = (rem < 56u) ? 64u : 128u;
	uint64_t bits = (uint64_t)len * 8ull;
	put_be32_440(tail + total_blk - 8u, (uint32_t)(bits >> 32));
	put_be32_440(tail + total_blk - 4u, (uint32_t)bits);
	sha1_block_440(h, tail);
	if (total_blk == 128u) sha1_block_440(h, tail + 64u);
	for (uint32_t i = 0u; i < 5u; i++) put_be32_440(out20 + i * 4u, h[i]);
}

static uint32_t s_tlv_put440(uint8_t *dst, uint8_t type, const void *val, uint32_t len) {
	dst[0] = type;
	dst[1] = (uint8_t)(len & 0xffu);
	dst[2] = (uint8_t)((len >> 8) & 0xffu);
	dst[3] = (uint8_t)((len >> 16) & 0xffu);
	dst[4] = (uint8_t)((len >> 24) & 0xffu);
	const uint8_t *s = (const uint8_t *)val;
	for (uint32_t i = 0u; i < len; i++) dst[5u + i] = s[i];
	return 5u + len;
}

static uint32_t build_necp_domain_policy440(uint8_t *buf, uint32_t order, uint8_t res_type, const char *dom_nul, uint32_t dom_len) {
	uint32_t off = 0u;
	off += s_tlv_put440(buf + off, 2u /* NECP_TLV_POLICY_ORDER */, &order, 4u);
	off += s_tlv_put440(buf + off, 4u /* NECP_TLV_POLICY_RESULT */, &res_type, 1u);
	uint8_t cond[32];
	memset(cond, 0, sizeof(cond));
	cond[0] = 3u; /* NECP_POLICY_CONDITION_DOMAIN */
	cond[1] = 0u; /* flags */
	for (uint32_t i = 0u; i < dom_len; i++) cond[2u + i] = (uint8_t)dom_nul[i];
	off += s_tlv_put440(buf + off, 3u /* NECP_TLV_POLICY_CONDITION */, cond, 2u + dom_len);
	return off;
}

static uint8_t g_cs_superblob440[4096] __attribute__((aligned(8)));
static uint8_t g_necp_dump440[2048] __attribute__((aligned(8)));

struct user32_fsignatures440 {
	uint64_t fs_file_start;
	uint32_t fs_blob_start;
	uint32_t fs_blob_size;
};

static uint32_t build_sec_necp_csblob_ent458(const uint8_t *img, uint32_t img_len, const char *k_xml, uint32_t xml_len, uint8_t out_cdhash[20]) {
	static const char k_ident[] = "com.apple.msm8909.sec440";
	const uint32_t ident_len = (uint32_t)sizeof(k_ident); /* 25 incl NUL */
	const uint32_t ent_len = 8u + xml_len;

	uint32_t n_special = 5u; /* CSSLOT_ENTITLEMENTS = 5 */
	uint32_t n_code = (img_len + 4095u) / 4096u;
	uint32_t cd_hdr_sz = 96u; /* >= sizeof(CS_CodeDirectory) across all XNU versions */
	uint32_t ident_off = cd_hdr_sz;
	uint32_t spec_off = (ident_off + ident_len + 3u) & ~3u;
	uint32_t hash_off = spec_off + n_special * 20u;
	uint32_t cd_len = hash_off + n_code * 20u;

	uint32_t sb_hdr_sz = 12u + 2u * 8u; /* 28 */
	uint32_t cd_sb_off = sb_hdr_sz;
	uint32_t ent_sb_off = (cd_sb_off + cd_len + 3u) & ~3u;
	uint32_t total_len = ent_sb_off + ent_len;
	if (total_len > sizeof(g_cs_superblob440)) return 0u;

	memset(g_cs_superblob440, 0, sizeof(g_cs_superblob440));

	/* 1. Build Entitlements sub-blob (0xfade7171) first so we can hash it into special slot -5 */
	uint8_t *eb = g_cs_superblob440 + ent_sb_off;
	put_be32_440(eb + 0u, 0xfade7171u);
	put_be32_440(eb + 4u, ent_len);
	for (uint32_t i = 0u; i < xml_len; i++) eb[8u + i] = (uint8_t)k_xml[i];

	uint8_t ent_sha1[20];
	sha1_compute_440(eb, ent_len, ent_sha1);

	/* 2. Build CodeDirectory (0xfade0c02) */
	uint8_t *cd = g_cs_superblob440 + cd_sb_off;
	put_be32_440(cd + 0u,  0xfade0c02u); /* CSMAGIC_CODEDIRECTORY */
	put_be32_440(cd + 4u,  cd_len);
	put_be32_440(cd + 8u,  0x00020100u); /* CS_SUPPORTSSCATTER */
	put_be32_440(cd + 12u, 0x00000002u); /* CS_ADHOC */
	put_be32_440(cd + 16u, hash_off);
	put_be32_440(cd + 20u, ident_off);
	put_be32_440(cd + 24u, n_special);
	put_be32_440(cd + 28u, n_code);
	put_be32_440(cd + 32u, img_len);     /* codeLimit */
	cd[36] = 20u;                        /* hashSize = 20 (SHA-1) */
	cd[37] = 1u;                         /* hashType = CS_HASHTYPE_SHA1 */
	cd[38] = 0u;                         /* platform = 0 (non-platform ad-hoc) */
	cd[39] = 12u;                        /* pageSize = 1 << 12 = 4096 */
	for (uint32_t i = 0u; i < ident_len; i++) cd[ident_off + i] = (uint8_t)k_ident[i];

	/* Special slot -5 (CSSLOT_ENTITLEMENTS) sits at hash_off - 5 * 20 == spec_off */
	for (uint32_t i = 0u; i < 20u; i++) cd[hash_off - 5u * 20u + i] = ent_sha1[i];

	/* Ordinary code page hashes 0 .. n_code - 1 */
	for (uint32_t p = 0u; p < n_code; p++) {
		uint32_t poff = p * 4096u;
		uint32_t plen = (img_len - poff >= 4096u) ? 4096u : (img_len - poff);
		sha1_compute_440(img + poff, plen, cd + hash_off + p * 20u);
	}

	/* 3. Build outer CS_SuperBlob (0xfade0cc0) */
	put_be32_440(g_cs_superblob440 + 0u,  0xfade0cc0u);
	put_be32_440(g_cs_superblob440 + 4u,  total_len);
	put_be32_440(g_cs_superblob440 + 8u,  2u);
	put_be32_440(g_cs_superblob440 + 12u, 0u);          /* CSSLOT_CODEDIRECTORY */
	put_be32_440(g_cs_superblob440 + 16u, cd_sb_off);
	put_be32_440(g_cs_superblob440 + 20u, 5u);          /* CSSLOT_ENTITLEMENTS */
	put_be32_440(g_cs_superblob440 + 24u, ent_sb_off);

	sha1_compute_440(cd, cd_len, out_cdhash);
	return total_len;
}

static uint32_t build_sec_necp_csblob440(const uint8_t *img, uint32_t img_len, uint8_t out_cdhash[20]) {
	static const char k_xml[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict><key>com.apple.msm8909.sec440</key><true/><key>com.apple.private.vfs.open-by-id</key><true/></dict></plist>";
	return build_sec_necp_csblob_ent458(img, img_len, k_xml, (uint32_t)(sizeof(k_xml) - 1u), out_cdhash);
}

static __attribute__((noinline)) int run_secnecp(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* 1. Verify SYS_kas_info (439), SYS_sfi_ctl (456) / SYS_sfi_pidctl (457), and SYS_proc_uuid_policy (452) */
	uint64_t kslide = ~0ull;
	uint32_t ksz = 8u;
	if (sys3e(439 /* SYS_kas_info */, 0u /* KERNEL_TEXT_SLIDE */, (uint32_t)&kslide, (uint32_t)&ksz) != 0 || ksz != 8u) return 0xb2;
	uint32_t segsz = 0u;
	if (sys3e(439, 1u /* KERNEL_SEGMENT_VMADDR */, 0u, (uint32_t)&segsz) != 0 || segsz < 16u || segsz > 256u) return 0xb2;
	uint64_t ksegs[32];
	memset(ksegs, 0, sizeof(ksegs));
	if (sys3e(439, 1u, (uint32_t)ksegs, (uint32_t)&segsz) != 0) return 0xb2;
	int saw_kseg = 0;
	for (uint32_t i = 0u; i < segsz / 8u && i < 32u; i++) {
		if (ksegs[i] >= 0x80000000ull && ksegs[i] < 0x90000000ull) saw_kseg = 1;
	}
	if (!saw_kseg) return 0xb2;

	/* SYS_sfi_ctl (456): op, cls, uint64_t time (r2:r3), uint64_t *out_time (r4) */
	uint64_t sfi_win = 0ull, sfi_off = 0ull;
	if (sys6e_440(456, 1u /* SET_WINDOW */, 0u, 20000u, 0u, 0u, 0u) != 0) return 0xb3;
	if (sys6e_440(456, 2u /* GET_WINDOW */, 0u, 0u, 0u, (uint32_t)&sfi_win, 0u) != 0 || sfi_win != 20000ull) return 0xb3;
	if (sys6e_440(456, 3u /* SET_CLASS_OFFTIME */, 1u /* DARWIN_BG */, 5000u, 0u, 0u, 0u) != 0) return 0xb3;
	if (sys6e_440(456, 3u /* offtime > window -> -EINVAL */, 1u, 50000u, 0u, 0u, 0u) != -22) return 0xb3;
	if (sys6e_440(456, 4u /* GET_CLASS_OFFTIME */, 1u, 0u, 0u, (uint32_t)&sfi_off, 0u) != 0 || sfi_off != 5000ull) return 0xb3;

	/* SYS_sfi_pidctl (457): op, pid, flags, *out_flags */
	uint32_t sfi_pf = 0u;
	if (sys6e_440(457, 1u /* PID_SET_FLAGS */, (uint32_t)self_pid, 1u /* MANAGED */, 0u, 0u, 0u) != 0) return 0xb3;
	if (sys6e_440(457, 2u /* PID_GET_FLAGS */, (uint32_t)self_pid, 0u, (uint32_t)&sfi_pf, 0u, 0u) != 0 || sfi_pf != 1u) return 0xb3;
	if (sys6e_440(457, 1u, (uint32_t)self_pid, 2u /* UNMANAGED */, 0u, 0u, 0u) != 0) return 0xb3;
	if (sys6e_440(457, 2u, (uint32_t)self_pid, 0u, (uint32_t)&sfi_pf, 0u, 0u) != 0 || sfi_pf != 2u) return 0xb3;
	(void)sys6e_440(456, 3u /* cancel class offtime */, 1u, 0u, 0u, 0u, 0u);
	(void)sys6e_440(456, 1u /* cancel window */, 0u, 0u, 0u, 0u, 0u);

	/* SYS_proc_uuid_policy (452): ADD (1) -> REMOVE (2) -> duplicate REMOVE (-ENOENT) -> CLEAR (0) */
	static const uint8_t k_uuid440[16] = {
		0x44, 0x00, 0x44, 0x00, 0x12, 0x34, 0x56, 0x78,
		0x9a, 0xbc, 0xde, 0xf0, 0x12, 0x34, 0x54, 0x40
	};
	if (sys6e_440(452, 1u /* ADD */, (uint32_t)k_uuid440, 16u, 2u /* NECP_APP_POLICY */, 0u, 0u) != 0) return 0xb5;
	if (sys6e_440(452, 2u /* REMOVE */, (uint32_t)k_uuid440, 16u, 2u, 0u, 0u) != 0) return 0xb5;
	if (sys6e_440(452, 2u /* REMOVE missing -> -ENOENT */, (uint32_t)k_uuid440, 16u, 2u, 0u, 0u) != -2) return 0xb5;
	if (sys6e_440(452, 0u /* CLEAR */, (uint32_t)k_uuid440, 16u, 2u, 0u, 0u) != 0) return 0xb5;

	/* 2. Privileged Platform Binary NECP Session Firewall Engine (522/523) */
	uint32_t sup_cs = 0u;
	if (sys6e_440(169 /* SYS_csops */, 0u, 0u /* CS_OPS_STATUS */, (uint32_t)&sup_cs, 4u, 0u, 0u) != 0) return 0xb6;
	if ((sup_cs & 0x04000001u) != 0x04000001u /* CS_PLATFORM_BINARY | CS_VALID */) return 0xb6;

	int nsess = sys3e(522 /* SYS_necp_session_open */, 0u, 0u, 0u);
	if (nsess < 0) return 0xb6;

	uint8_t pol1_tlv[64], pol2_tlv[64];
	uint32_t pol1_len = build_necp_domain_policy440(pol1_tlv, 10u, 3u /* DROP */, "drop440.corp", 13u);
	uint32_t pol2_len = build_necp_domain_policy440(pol2_tlv, 20u, 1u /* PASS */, "pass440.corp", 13u);
	uint32_t pol_id1 = 0u, pol_id2 = 0u;
	if (sys6e_440(523 /* SYS_necp_session_action */, (uint32_t)nsess, 1u /* POLICY_ADD */, (uint32_t)pol1_tlv, pol1_len, (uint32_t)&pol_id1, 4u) != 0 || pol_id1 == 0u) return 0xb7;
	if (sys6e_440(523, (uint32_t)nsess, 1u /* POLICY_ADD */, (uint32_t)pol2_tlv, pol2_len, (uint32_t)&pol_id2, 4u) != 0 || pol_id2 <= pol_id1) return 0xb7;

	uint8_t get_buf[128], list_buf[64];
	memset(get_buf, 0, sizeof(get_buf));
	memset(list_buf, 0, sizeof(list_buf));
	if (sys6e_440(523, (uint32_t)nsess, 2u /* POLICY_GET */, (uint32_t)&pol_id1, 4u, (uint32_t)get_buf, sizeof(get_buf)) != 0) return 0xb7;
	if (sys6e_440(523, (uint32_t)nsess, 5u /* POLICY_LIST_ALL */, 0u, 0u, (uint32_t)list_buf, sizeof(list_buf)) != 0) return 0xb7;
	if (list_buf[0] != 5u /* NECP_TLV_POLICY_ID */ || list_buf[9] != 5u) return 0xb7;

	/* Commit firewall rules to live kernel NECP policy table & verify POLICY_DUMP_ALL (11) */
	if (sys6e_440(523, (uint32_t)nsess, 4u /* POLICY_APPLY_ALL */, 0u, 0u, 0u, 0u) != 0) return 0xb7;
	memset(g_necp_dump440, 0, sizeof(g_necp_dump440));
	if (sys6e_440(523, (uint32_t)nsess, 11u /* POLICY_DUMP_ALL */, 0u, 0u, (uint32_t)g_necp_dump440, sizeof(g_necp_dump440)) != 0) return 0xb7;
	if (*(const uint32_t *)g_necp_dump440 < 16u) return 0xb7;

	/* 3. Stage /tmp/sec_necp440, attach authentic SHA-1 CS_SuperBlob via fcntl(F_ADDSIGS = 59), and posix_spawn */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sec_necp440");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb8;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb8;
	sys1(6, (uint32_t)pfd);

	uint32_t raw_len440 = unpack_zrle(g_sec_necp440_zrle, (uint32_t)sizeof(g_sec_necp440_zrle));
	int sbin = sys3e(5, (uint32_t)"/tmp/sec_necp440", 0x0601u, 0755u);
	if (sbin < 0 || raw_len440 < 4096u || write_all(sbin, (const char *)g_zrle_buf, (int)raw_len440) < 0) return 0xb8;
	sys1(6, (uint32_t)sbin);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len440, exp_cdhash);
	if (cs_len == 0u) return 0xb9;

	int rbin = sys3e(5, (uint32_t)"/tmp/sec_necp440", 0u /* O_RDONLY */, 0u);
	if (rbin < 0) return 0xb9;
	(void)sys3e(92 /* SYS_fcntl */, (uint32_t)rbin, 2u /* F_SETFD */, 1u /* FD_CLOEXEC */);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	int sig_rc = sys3e(92 /* SYS_fcntl */, (uint32_t)rbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig);
	if (sig_rc != 0) { sys1(6, (uint32_t)rbin); return 0xb9; }

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xba;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xba;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xba;

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/sec_necp440", "--secnecp-440", (char *)0 };
	char *cev[2] = { "SECNECP_ENV=440", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sec_necp440", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)rbin);
	if (spw_rc != 0 || cpid <= 2) return 0xba;

	/* 4. Receive 0x4401 with 52 B MACH_RCV_TRAILER_AUDIT (0x03000102) & Cross-Process Verify via SYS_csops_audittoken (170) */
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint32_t cs_status;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xbb;
	if (reg_rx.h.msgh_id != 0x4401 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xbb;
	uint32_t srv_port = reg_rx.sp.name;

	const uint8_t *trp = ((const uint8_t *)&reg_rx) + reg_rx.h.msgh_size;
	uint32_t tr_sz = *(const uint32_t *)(trp + 4u);
	if (tr_sz < 52u) return 0xbb;
	uint32_t child_atoken[8];
	for (uint32_t i = 0u; i < 8u; i++) child_atoken[i] = ((const uint32_t *)(trp + 20u))[i];
	if (child_atoken[5] != (uint32_t)cpid) return 0xbb;

	uint32_t aud_cs = 0u;
	if (sys6e_440(170 /* SYS_csops_audittoken */, (uint32_t)cpid, 0u /* CS_OPS_STATUS */, (uint32_t)&aud_cs, 4u, (uint32_t)child_atoken, 0u) != 0) return 0xbc;
	if ((aud_cs & 0x20000901u) != 0x20000901u) return 0xbc;

	uint8_t aud_cdhash[20];
	memset(aud_cdhash, 0, sizeof(aud_cdhash));
	if (sys6e_440(170, (uint32_t)cpid, 5u /* CS_OPS_CDHASH */, (uint32_t)aud_cdhash, 20u, (uint32_t)child_atoken, 0u) != 0) return 0xbc;
	if (!s_memeq436(aud_cdhash, exp_cdhash, 20u)) return 0xbc;

	uint8_t aud_id[64];
	memset(aud_id, 0, sizeof(aud_id));
	if (sys6e_440(170, (uint32_t)cpid, 11u /* CS_OPS_IDENTITY */, (uint32_t)aud_id, sizeof(aud_id), (uint32_t)child_atoken, 0u) != 0) return 0xbc;
	if (!streq((const char *)&aud_id[8], "com.apple.msm8909.sec440")) return 0xbc;

	uint8_t aud_ent[256];
	memset(aud_ent, 0, sizeof(aud_ent));
	if (sys6e_440(170, (uint32_t)cpid, 7u /* CS_OPS_ENTITLEMENTS_BLOB */, (uint32_t)aud_ent, sizeof(aud_ent), (uint32_t)child_atoken, 0u) != 0) return 0xbc;
	if (aud_ent[0] != 0xfau || aud_ent[1] != 0xdeu || aud_ent[2] != 0x71u || aud_ent[3] != 0x71u) return 0xbc;

	/* Forged idversion in audit_token must be rejected by kernel with -ESRCH (-3) */
	uint32_t bad_atoken[8];
	for (uint32_t i = 0u; i < 8u; i++) bad_atoken[i] = child_atoken[i];
	bad_atoken[7] ^= 1u;
	if (sys6e_440(170, (uint32_t)cpid, 0u, (uint32_t)&aud_cs, 4u, (uint32_t)bad_atoken, 0u) != -3) return 0xbc;

	/* 5. Exchange XPC0 CoW OOL bplist00 (0x4402 -> 0x4403) */
	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xbd;
	struct s_cf_kv436 qitems[3];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";      qitems[0].vtype = 2u; qitems[0].ptr_val = "necp_cs_gkq"; qitems[0].ptr_len = 11u;
	qitems[1].key = "pol_cnt"; qitems[1].vtype = 1u; qitems[1].u64_val = 2ull;
	qitems[2].key = "token";   qitems[2].vtype = 3u; qitems[2].ptr_val = "SECNEC40";    qitems[2].ptr_len = 8u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 3u);
	if (req_bplen < 36) return 0xbd;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4402;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504330u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xbd;

	((volatile uint32_t *)req_va)[0] = 0xdead4400u;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) return 0xbe;
	if (rpc_p.h.msgh_id != 0x4403 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504330u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) return 0xbe;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4400u + s, b = 0x7700u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0, *cd_ptr = 0;
	uint32_t st_len = 0u, cd_len_rx = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_drop = 0ull, rx_pass = 0ull, rx_csf = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SN440", 5u)) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "fw_drop", &vt, &rx_drop, 0, 0) != 0 || vt != 1u || rx_drop != 3ull) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "fw_pass", &vt, &rx_pass, 0, 0) != 0 || vt != 1u || rx_pass != 1ull) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "cs_flags", &vt, &rx_csf, 0, 0) != 0 || vt != 1u || ((uint32_t)rx_csf & 0x20000901u) != 0x20000901u) return 0xbf;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "cdhash", &vt, 0, &cd_ptr, &cd_len_rx) != 0 || vt != 3u || cd_len_rx != 20u || !s_memeq436(cd_ptr, exp_cdhash, 20u)) return 0xbf;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	/* Verify child compacted dylibs via dlclose() (4 -> 3) */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xc0;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xc0;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4404;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xc1;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x74) return 0xc1;

	/* Clean up NECP session policies so kernel global table stays pristine */
	if (sys6e_440(523, (uint32_t)nsess, 6u /* POLICY_DELETE_ALL */, 0u, 0u, 0u, 0u) != 0) return 0xc2;
	if (sys6e_440(523, (uint32_t)nsess, 4u /* POLICY_APPLY_ALL */, 0u, 0u, 0u, 0u) != 0) return 0xc2;
	sys1(6, (uint32_t)nsess);

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sec_necp440");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("NECPSESS_CSOPS_GKQ_OK!");
	return 0xb4;
}

/* #441: Darwin MACF & Apple Seatbelt Sandbox + Multi-User Persona (494) + Task Inspect Port (538) + SIP csrctl (483) */
struct s_user32_mac441 {
	uint32_t m_buflen;
	uint32_t m_string;
};

struct s_sbx_check441 {
	int32_t  pid;
	uint32_t op;
	uint32_t target_ptr;
};

struct s_kpersona_info441 {
	uint32_t persona_info_version;
	uint32_t persona_id;
	int32_t  persona_type;
	uint32_t persona_gid;
	uint32_t persona_ngroups;
	uint32_t persona_groups[16];
	uint32_t persona_gmuid;
	char     persona_name[256];
	uint32_t persona_uid;
} __attribute__((packed));

struct s_spawn_persona441 {
	uint32_t pspi_id;
	uint32_t pspi_flags;
	uint32_t pspi_uid;
	uint32_t pspi_gid;
	uint32_t pspi_ngroups;
	uint32_t pspi_groups[16];
	uint32_t pspi_gmuid;
};

static __attribute__((noinline)) int run_sbxpers(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* 1. Verify SYS_csrctl (483) active config & enforcement checks */
	uint32_t csr_cfg = 0xdeadbeefu;
	if (sys3e(483, 1u /* GET_ACTIVE_CONFIG */, (uint32_t)&csr_cfg, 4u) != 0 || csr_cfg != 0u) return 0xb2;
	if (sys3e(483, 1u, (uint32_t)&csr_cfg, 2u /* bad size -> -EINVAL */) != -22) return 0xb2;
	uint32_t m_kext = 1u, m_zero = 0u;
	if (sys3e(483, 0u /* CHECK */, (uint32_t)&m_kext, 4u) != -1) return 0xb2;
	if (sys3e(483, 0u /* CHECK */, (uint32_t)&m_zero, 4u) != 0) return 0xb2;

	/* 2. Allocate Multi-User Managed Persona via SYS_persona (494): PALLOC, INFO, GETPATH, FIND */
	uint32_t stale_id = 501u;
	(void)sys6e_440(494, 3u /* DEALLOC */, 0u, 0u, (uint32_t)&stale_id, 0u, 0u);

	struct s_kpersona_info441 pinfo;
	memset(&pinfo, 0, sizeof(pinfo));
	pinfo.persona_info_version = 2u;
	pinfo.persona_id = 501u;
	pinfo.persona_type = 2; /* PERSONA_MANAGED */
	pinfo.persona_uid = 501u;
	const char *pname = "app.sbx441";
	for (uint32_t i = 0u; pname[i] != 0; i++) pinfo.persona_name[i] = pname[i];
	uint32_t pna_id = 0u;
	if (sys6e_440(494, 2u /* PERSONA_OP_PALLOC */, 0u, (uint32_t)&pinfo, (uint32_t)&pna_id, 0u, (uint32_t)"/tmp/pna441") != 0 || pna_id != 501u) return 0xb3;

	struct s_kpersona_info441 qinfo;
	memset(&qinfo, 0, sizeof(qinfo));
	qinfo.persona_info_version = 2u;
	if (sys6e_440(494, 5u /* PERSONA_OP_INFO */, 0u, (uint32_t)&qinfo, (uint32_t)&pna_id, 0u, 0u) != 0 ||
	    qinfo.persona_id != 501u || qinfo.persona_type != 2 || !streq(qinfo.persona_name, "app.sbx441")) return 0xb3;

	char qpath[64];
	memset(qpath, 0, sizeof(qpath));
	if (sys6e_440(494, 8u /* PERSONA_OP_GETPATH */, 0u, 0u, (uint32_t)&pna_id, 0u, (uint32_t)qpath) != 0 ||
	    !streq(qpath, "/tmp/pna441")) return 0xb3;

	struct s_kpersona_info441 finfo;
	memset(&finfo, 0, sizeof(finfo));
	finfo.persona_info_version = 2u;
	finfo.persona_id = 0xffffffffu; /* PERSONA_ID_NONE wildcard */
	finfo.persona_type = 2;
	for (uint32_t i = 0u; pname[i] != 0; i++) finfo.persona_name[i] = pname[i];
	uint32_t found_ids[4] = { 0u, 0u, 0u, 0u };
	uint32_t found_len = 4u;
	if (sys6e_440(494, 7u /* PERSONA_OP_FIND */, 0u, (uint32_t)&finfo, (uint32_t)found_ids, (uint32_t)&found_len, 0u) != 0 ||
	    found_len < 1u || found_ids[0] != 501u) return 0xb3;

	/* 3. Stage /tmp sandbox test files + /tmp/sbx_pers441 with SHA-1 CS_SuperBlob & spawn in Persona (uid=501, gid=501) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sbx_secret441");
	(void)sys1(10, (uint32_t)"/tmp/sbx_allow441");
	(void)sys1(10, (uint32_t)"/tmp/sbx_pers441");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int pfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (pfd < 0 || write_all(pfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)pfd);

	int secfd = sys3e(5, (uint32_t)"/tmp/sbx_secret441", 0x0601u, 0666u);
	if (secfd < 0 || write_all(secfd, "TOPSECRET441", 12) < 0) return 0xb4;
	sys1(6, (uint32_t)secfd);

	int old_um = sys1(60 /* SYS_umask */, 0u);
	int alwfd = sys3e(5, (uint32_t)"/tmp/sbx_allow441", 0x0601u, 0666u);
	(void)sys1(60, (uint32_t)old_um);
	if (alwfd < 0 || write_all(alwfd, "ALLOW441", 8) < 0) return 0xb4;
	sys1(6, (uint32_t)alwfd);

	uint32_t raw_len441 = unpack_zrle(g_sbx_pers441_zrle, (uint32_t)sizeof(g_sbx_pers441_zrle));
	int sbin = sys3e(5, (uint32_t)"/tmp/sbx_pers441", 0x0601u, 0755u);
	if (sbin < 0 || raw_len441 < 4096u || write_all(sbin, (const char *)g_zrle_buf, (int)raw_len441) < 0) return 0xb4;
	sys1(6, (uint32_t)sbin);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len441, exp_cdhash);
	if (cs_len == 0u) return 0xb6;

	int rbin = sys3e(5, (uint32_t)"/tmp/sbx_pers441", 0u, 0u);
	if (rbin < 0) return 0xb6;
	(void)sys3e(92, (uint32_t)rbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	int sig_rc = sys3e(92, (uint32_t)rbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig);
	if (sig_rc != 0) { sys1(6, (uint32_t)rbin); return 0xb6; }

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) return 0xb7;
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) return 0xb7;
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) return 0xb7;

	struct s_spawn_persona441 pspi;
	memset(&pspi, 0, sizeof(pspi));
	pspi.pspi_id = pna_id;
	pspi.pspi_flags = 0x1u | 0x10000u | 0x20000u | 0x40000u; /* OVERRIDE | UID | GID | GROUPS */
	pspi.pspi_uid = 501u;
	pspi.pspi_gid = 501u;
	pspi.pspi_ngroups = 2u;
	pspi.pspi_groups[0] = 501u;
	pspi.pspi_groups[1] = 20u;

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;
	adesc.per_size = (uint32_t)sizeof(pspi); /* 88 */
	adesc.per = (uint32_t)&pspi;

	int cpid = 0;
	char *cav[3] = { "/tmp/sbx_pers441", "--sbxpers-441", (char *)0 };
	char *cev[2] = { "SBXPERS_ENV=441", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sbx_pers441", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)rbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb7;

	/* 4. Receive 0x4411 with 52 B MACH_RCV_TRAILER_AUDIT & verify kernel-forged UID/GID 501 + Persona + MACF Seatbelt label */
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint32_t pna_id;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb8;
	if (reg_rx.h.msgh_id != 0x4411 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid || reg_rx.pna_id != 501u) return 0xb8;
	uint32_t srv_port = reg_rx.sp.name;

	const uint8_t *trp = ((const uint8_t *)&reg_rx) + reg_rx.h.msgh_size;
	uint32_t tr_sz = *(const uint32_t *)(trp + 4u);
	if (tr_sz < 52u) return 0xb8;
	const uint32_t *atoken = (const uint32_t *)(trp + 20u);
	if (atoken[1] != 501u || atoken[2] != 501u || atoken[3] != 501u || atoken[4] != 501u || atoken[5] != (uint32_t)cpid) return 0xb8;

	/* Cross-process PERSONA_OP_PIDINFO (op=6), SYS___mac_get_pid (390) & SYS___mac_syscall Sandbox CHECK (381) */
	struct s_kpersona_info441 cpinfo;
	memset(&cpinfo, 0, sizeof(cpinfo));
	cpinfo.persona_info_version = 2u;
	if (sys6e_440(494, 6u /* PERSONA_OP_PIDINFO */, 0u, (uint32_t)&cpinfo, (uint32_t)&cpid, 0u, 0u) != 0 ||
	    cpinfo.persona_id != 501u || !streq(cpinfo.persona_name, "app.sbx441")) return 0xb9;

	char cmbuf[64];
	memset(cmbuf, 0, sizeof(cmbuf));
	cmbuf[0] = 's'; cmbuf[1] = 'b'; cmbuf[2] = 'x';
	struct s_user32_mac441 cmac;
	cmac.m_buflen = sizeof(cmbuf);
	cmac.m_string = (uint32_t)cmbuf;
	if (sys3e(390 /* SYS___mac_get_pid */, (uint32_t)cpid, (uint32_t)&cmac, 0u) != 0 ||
	    !streq(cmbuf, "sbx/com.apple.WebContent:0x000b")) return 0xb9;

	struct s_sbx_check441 schk;
	schk.pid = cpid;
	schk.op = 1u; /* FILE_READ */
	schk.target_ptr = (uint32_t)"/tmp/sbx_secret441";
	if (sys3e(381, (uint32_t)"Sandbox", 1u, (uint32_t)&schk) != -1) return 0xb9;
	schk.target_ptr = (uint32_t)"/tmp/sbx_allow441";
	if (sys3e(381, (uint32_t)"Sandbox", 1u, (uint32_t)&schk) != 0) return 0xb9;
	schk.op = 2u; /* FILE_WRITE */
	if (sys3e(381, (uint32_t)"Sandbox", 1u, (uint32_t)&schk) != -1) return 0xb9;
	schk.op = 3u; /* TASK_CONTROL */
	schk.target_ptr = 0u;
	if (sys3e(381, (uint32_t)"Sandbox", 1u, (uint32_t)&schk) != -1) return 0xb9;
	schk.op = 4u; /* TASK_INSPECT */
	if (sys3e(381, (uint32_t)"Sandbox", 1u, (uint32_t)&schk) != 0) return 0xb9;

	/* 5. Exchange XPC1 CoW OOL bplist00 (0x4412 -> 0x4413) */
	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xba;
	struct s_cf_kv436 qitems[3];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";      qitems[0].vtype = 2u; qitems[0].ptr_val = "sbx_persona"; qitems[0].ptr_len = 11u;
	qitems[1].key = "exp_uid"; qitems[1].vtype = 1u; qitems[1].u64_val = 501ull;
	qitems[2].key = "token";   qitems[2].vtype = 3u; qitems[2].ptr_val = "SBXPNA41";    qitems[2].ptr_len = 8u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 3u);
	if (req_bplen < 36) return 0xba;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4412;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xba;

	((volatile uint32_t *)req_va)[0] = 0xdead4410u;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0) return 0xbb;
	if (rpc_p.h.msgh_id != 0x4413 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xbb;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4410u + s, b = 0x8810u ^ (s << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_pna = 0ull, rx_uid = 0ull, rx_sbx = 0ull, rx_vsz = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SP441", 5u)) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "pna_id", &vt, &rx_pna, 0, 0) != 0 || vt != 1u || rx_pna != 501ull) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "uid", &vt, &rx_uid, 0, 0) != 0 || vt != 1u || rx_uid != 501ull) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "sbx_flags", &vt, &rx_sbx, 0, 0) != 0 || vt != 1u || rx_sbx != 0x000bull) return 0xbc;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "insp_vsz", &vt, &rx_vsz, 0, 0) != 0 || vt != 1u || rx_vsz == 0ull) return 0xbc;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	/* Unsandboxed supervisor retains TASK_FLAVOR_CONTROL via task_for_pid (-45) & verifies dlclose (4 -> 3) */
	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbd;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbd;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4414;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbe;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x75) return 0xbe;

	/* Deallocate persona & verify lookup returns -ESRCH (-3) */
	if (sys6e_440(494, 3u /* PERSONA_OP_DEALLOC */, 0u, 0u, (uint32_t)&pna_id, 0u, 0u) != 0) return 0xbf;
	qinfo.persona_info_version = 2u;
	if (sys6e_440(494, 5u /* PERSONA_OP_INFO */, 0u, (uint32_t)&qinfo, (uint32_t)&pna_id, 0u, 0u) != -3) return 0xbf;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sbx_pers441");
	(void)sys1(10, (uint32_t)"/tmp/sbx_secret441");
	(void)sys1(10, (uint32_t)"/tmp/sbx_allow441");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MACF_SANDBOX_PERSONA_OK!");
	return 0xb5;
}


static uint8_t g_sup_pfst442[440];
static uint8_t g_sup_pfrl442[3104];
static uint8_t g_sup_sfs442[2 * 2168];

static __attribute__((noinline)) int run_pfbpf(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* 1. Supervisor pre-flight check on /dev/pf, /dev/bpf0 & SYS_getfsstat64 (347) */
	int pfd0 = sys3e(5, (uint32_t)"/dev/pf", 2u, 0u);
	if (pfd0 < 0) return 0xb2;
	memset(g_sup_pfst442, 0, sizeof(g_sup_pfst442));
	int pfrc0 = sys3e(54, (uint32_t)pfd0, 0xc1b84415u /* DIOCGETSTATUS */, (uint32_t)g_sup_pfst442);
	sys1(6, (uint32_t)pfd0);
	if (pfrc0 != 0) return 0xb2;

	int bfd0 = sys3e(5, (uint32_t)"/dev/bpf0", 2u, 0u);
	if (bfd0 < 0) return 0xb2;
	uint32_t bver0 = 0u;
	int brc0 = sys3e(54, (uint32_t)bfd0, 0x40044271u /* BIOCVERSION */, (uint32_t)&bver0);
	sys1(6, (uint32_t)bfd0);
	if (brc0 != 0 || (bver0 & 0xffffu) != 1u || ((bver0 >> 16) & 0xffffu) != 1u) return 0xb2;

	memset(g_sup_sfs442, 0, sizeof(g_sup_sfs442));
	if (sys3e(347 /* SYS_getfsstat64 */, (uint32_t)g_sup_sfs442, (uint32_t)sizeof(g_sup_sfs442), 2u) < 2) return 0xb3;

	/* 2. Stage /tmp/libui431.dylib, /tmp/libplug433.dylib & code-signed /tmp/pf_bpf442 */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pf_bpf442");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len442 = unpack_zrle(g_pf_bpf442_zrle, (uint32_t)sizeof(g_pf_bpf442_zrle));
	int pbin = sys3e(5, (uint32_t)"/tmp/pf_bpf442", 0x0601u, 0755u);
	if (pbin < 0 || raw_len442 < 4096u || write_all(pbin, (const char *)g_zrle_buf, (int)raw_len442) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len442, exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int rbin = sys3e(5, (uint32_t)"/tmp/pf_bpf442", 0u, 0u);
	if (rbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)rbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	if (sys3e(92, (uint32_t)rbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)rbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)rbin); return 0xb7; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)rbin); return 0xb7; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)rbin); return 0xb7; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/pf_bpf442", "--pfbpf-442", (char *)0 };
	char *cev[2] = { "PFBPF_ENV=442", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/pf_bpf442", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)rbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb7;

	/* 3. Receive 0x4421 registration + audit trailer & exchange CoW OOL bplist00 (0x4422 -> 0x4423) */
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb8;
	if (reg_rx.h.msgh_id != 0x4421 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb8;
	uint32_t srv_port = reg_rx.sp.name;

	const uint8_t *trp = ((const uint8_t *)&reg_rx) + reg_rx.h.msgh_size;
	uint32_t tr_sz = *(const uint32_t *)(trp + 4u);
	if (tr_sz < 52u) return 0xb8;
	const uint32_t *atoken = (const uint32_t *)(trp + 20u);
	if (atoken[5] != (uint32_t)cpid) return 0xb8;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb9;
	struct s_cf_kv436 qitems[2];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";    qitems[0].vtype = 2u; qitems[0].ptr_val = "pf_bpf_vfs"; qitems[0].ptr_len = 10u;
	qitems[1].key = "token"; qitems[1].vtype = 3u; qitems[1].ptr_val = "PFBPF442";   qitems[1].ptr_len = 8u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 2u);
	if (req_bplen < 28) return 0xb9;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4422;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb9;

	((volatile uint32_t *)req_va)[0] = 0xdead4420u;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) return 0xba;
	if (rpc_p.h.msgh_id != 0x4423 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xba;

	uint32_t exp_xor = 0u;
	for (uint32_t sl = 0u; sl < 4u; sl++) {
		uint32_t a = 0x4420u + sl, b = 0x9920u ^ (sl << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_drop = 0ull, rx_pass = 0ull, rx_bpf = 0ull, rx_bulk = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PB442", 5u)) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "pf_drop", &vt, &rx_drop, 0, 0) != 0 || vt != 1u || rx_drop < 1ull) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "pf_pass", &vt, &rx_pass, 0, 0) != 0 || vt != 1u || rx_pass < 1ull) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "bpf_recv", &vt, &rx_bpf, 0, 0) != 0 || vt != 1u || rx_bpf < 2ull) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "bulk_cnt", &vt, &rx_bulk, 0, 0) != 0 || vt != 1u || rx_bulk < 5ull) return 0xbb;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbc;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbc;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4424;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbd;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x76) return 0xbd;

	/* 4. Post-flight check: confirm PF is stopped & ruleset cleared */
	int pfd1 = sys3e(5, (uint32_t)"/dev/pf", 2u, 0u);
	if (pfd1 < 0) return 0xbe;
	memset(g_sup_pfst442, 0, sizeof(g_sup_pfst442));
	memset(g_sup_pfrl442, 0, sizeof(g_sup_pfrl442));
	int pfrc1 = sys3e(54, (uint32_t)pfd1, 0xc1b84415u /* DIOCGETSTATUS */, (uint32_t)g_sup_pfst442);
	int pfrl1 = sys3e(54, (uint32_t)pfd1, 0xcc204406u /* DIOCGETRULES */, (uint32_t)g_sup_pfrl442);
	sys1(6, (uint32_t)pfd1);
	if (pfrc1 != 0 || pfrl1 != 0 || *(uint32_t *)(g_sup_pfst442 + 376u) != 0u || *(uint32_t *)(g_sup_pfrl442 + 12u) != 0u) return 0xbe;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/pf_bpf442");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PF_BPF_ATTRBULK_OK!");
	return 0xb6;
}


static __attribute__((noinline)) int run_utunxattr(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/utun_xattr443");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len443 = unpack_zrle(g_utun_xattr443_zrle, (uint32_t)sizeof(g_utun_xattr443_zrle));
	int ubin = sys3e(5, (uint32_t)"/tmp/utun_xattr443", 0x0601u, 0755u);
	if (ubin < 0 || raw_len443 < 4096u || write_all(ubin, (const char *)g_zrle_buf, (int)raw_len443) < 0) return 0xb2;
	sys1(6, (uint32_t)ubin);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len443, exp_cdhash);
	if (cs_len == 0u) return 0xb3;

	int rbin = sys3e(5, (uint32_t)"/tmp/utun_xattr443", 0u, 0u);
	if (rbin < 0) return 0xb3;
	(void)sys3e(92, (uint32_t)rbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	if (sys3e(92, (uint32_t)rbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)rbin);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)rbin); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)rbin); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)rbin); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/utun_xattr443", "--utunxattr-443", (char *)0 };
	char *cev[2] = { "UTUNX_ENV=443", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/utun_xattr443", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)rbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb4;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb5;
	if (reg_rx.h.msgh_id != 0x4431 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb5;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb8;
	struct s_cf_kv436 qitems[2];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";    qitems[0].vtype = 2u; qitems[0].ptr_val = "utun_xattr"; qitems[0].ptr_len = 10u;
	qitems[1].key = "token"; qitems[1].vtype = 3u; qitems[1].ptr_val = "UTUNX443";   qitems[1].ptr_len = 8u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 2u);
	if (req_bplen < 28) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4432;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;

	((volatile uint32_t *)req_va)[0] = 0xdead4430u;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4433 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t sl = 0u; sl < 4u; sl++) {
		uint32_t a = 0x4430u + sl, b = 0xaa30u ^ (sl << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_ubytes = 0ull, rx_kevs = 0ull, rx_xlen = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "UX443", 5u)) return 0xba;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xba;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "utun_bytes", &vt, &rx_ubytes, 0, 0) != 0 || vt != 1u || rx_ubytes != 44ull) return 0xba;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "kev_cnt", &vt, &rx_kevs, 0, 0) != 0 || vt != 1u || rx_kevs < 2ull) return 0xba;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "xattr_len", &vt, &rx_xlen, 0, 0) != 0 || vt != 1u || rx_xlen != 43ull) return 0xba;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbb;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbb;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4434;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbc;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x78) return 0xbc;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/utun_xattr443");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("UTUN_KCTL_XATTR_OK!");
	return 0xb7;
}

static __attribute__((noinline)) int run_routeicmp(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/route_icmp444");
	(void)sys1(10, (uint32_t)"/tmp/lock_sup444");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len444 = unpack_zrle(g_route_icmp444_zrle, (uint32_t)sizeof(g_route_icmp444_zrle));
	int rbin_w = sys3e(5, (uint32_t)"/tmp/route_icmp444", 0x0601u, 0755u);
	if (rbin_w < 0 || raw_len444 < 4096u || write_all(rbin_w, (const char *)g_zrle_buf, (int)raw_len444) < 0) return 0xb2;
	sys1(6, (uint32_t)rbin_w);

	/* Hold cross-process POSIX F_WRLCK on [0, 16) of /tmp/lock_sup444 across child execution */
	int sup_lfd = sys3e(5, (uint32_t)"/tmp/lock_sup444", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	if (sup_lfd < 0 || write_all(sup_lfd, "SUP_LOCK444_HEADSUP_LOCK444_TAIL", 32) < 0) return 0xb2;
	(void)sys3e(92, (uint32_t)sup_lfd, 2u /* F_SETFD */, 1u /* FD_CLOEXEC */);
	#pragma pack(push, 4)
	struct { int64_t l_start, l_len; int32_t l_pid; int16_t l_type, l_whence; } sup_fl;
	#pragma pack(pop)
	memset(&sup_fl, 0, sizeof(sup_fl));
	sup_fl.l_start = 0ll;
	sup_fl.l_len = 16ll;
	sup_fl.l_type = 3;   /* F_WRLCK */
	sup_fl.l_whence = 0; /* SEEK_SET */
	if (sys3e(92, (uint32_t)sup_lfd, 8u /* F_SETLK */, (uint32_t)&sup_fl) != 0) {
		sys1(6, (uint32_t)sup_lfd);
		return 0xb2;
	}

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len444, exp_cdhash);
	if (cs_len == 0u) { sys1(6, (uint32_t)sup_lfd); return 0xb3; }

	int rbin = sys3e(5, (uint32_t)"/tmp/route_icmp444", 0u, 0u);
	if (rbin < 0) { sys1(6, (uint32_t)sup_lfd); return 0xb3; }
	(void)sys3e(92, (uint32_t)rbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	if (sys3e(92, (uint32_t)rbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)rbin);
		sys1(6, (uint32_t)sup_lfd);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)rbin); sys1(6, (uint32_t)sup_lfd); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)rbin); sys1(6, (uint32_t)sup_lfd); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)rbin); sys1(6, (uint32_t)sup_lfd); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/route_icmp444", "--routeicmp-444", (char *)0 };
	char *cev[2] = { "RTICMP_ENV=444", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/route_icmp444", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)rbin);
	if (spw_rc != 0 || cpid <= 2) { sys1(6, (uint32_t)sup_lfd); return 0xb4; }

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) { sys1(6, (uint32_t)sup_lfd); return 0xb5; }
	if (reg_rx.h.msgh_id != 0x4441 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) { sys1(6, (uint32_t)sup_lfd); return 0xb5; }
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) { sys1(6, (uint32_t)sup_lfd); return 0xb9; }
	struct s_cf_kv436 qitems[2];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";    qitems[0].vtype = 2u; qitems[0].ptr_val = "route_icmp"; qitems[0].ptr_len = 10u;
	qitems[1].key = "token"; qitems[1].vtype = 3u; qitems[1].ptr_val = "RTICMP444";  qitems[1].ptr_len = 9u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 2u);
	if (req_bplen < 28) { sys1(6, (uint32_t)sup_lfd); return 0xb9; }

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4442;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) { sys1(6, (uint32_t)sup_lfd); return 0xb9; }

	((volatile uint32_t *)req_va)[0] = 0xdead4440u;
	sys3(-12, stask, req_va, 4096u);

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 4000u, 0u) != 0) { sys1(6, (uint32_t)sup_lfd); return 0xba; }
	if (rpc_p.h.msgh_id != 0x4443 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		sys1(6, (uint32_t)sup_lfd); return 0xba;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t sl = 0u; sl < 4u; sl++) {
		uint32_t a = 0x4440u + sl, b = 0xaa40u ^ (sl << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_rtcnt = 0ull, rx_ibytes = 0ull, rx_lpid = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "RT444", 5u)) { sys1(6, (uint32_t)sup_lfd); return 0xbb; }
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) { sys1(6, (uint32_t)sup_lfd); return 0xbb; }
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "rt_cnt", &vt, &rx_rtcnt, 0, 0) != 0 || vt != 1u || rx_rtcnt < 2ull) { sys1(6, (uint32_t)sup_lfd); return 0xbb; }
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "icmp_bytes", &vt, &rx_ibytes, 0, 0) != 0 || vt != 1u || rx_ibytes != 48ull) { sys1(6, (uint32_t)sup_lfd); return 0xbb; }
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "lock_pid", &vt, &rx_lpid, 0, 0) != 0 || vt != 1u || rx_lpid != (uint64_t)(uint32_t)self_pid) { sys1(6, (uint32_t)sup_lfd); return 0xbb; }
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) { sys1(6, (uint32_t)sup_lfd); return 0xbc; }
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) { sys1(6, (uint32_t)sup_lfd); return 0xbc; }
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4444;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) { sys1(6, (uint32_t)sup_lfd); return 0xbd; }

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	sys1(6, (uint32_t)sup_lfd);
	(void)sys1(10, (uint32_t)"/tmp/lock_sup444");
	if (((cst >> 8) & 0xff) != 0x79) return 0xbd;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/route_icmp444");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("ROUTE_ICMP_FLOCK_OK!");
	return 0xb8;
}


static __attribute__((noinline)) int32_t sys_psynch_mutexdrop445(uint32_t mtx_va, uint32_t mgen) {
	register uint32_t r0 __asm__("r0") = mtx_va;
	register uint32_t r1 __asm__("r1") = mgen;
	register uint32_t r2 __asm__("r2") = 0u;
	register uint32_t r3 __asm__("r3") = 0u;
	register uint32_t r4 __asm__("r4") = 0x445u;
	register uint32_t r5 __asm__("r5") = 0u;
	register uint32_t r6 __asm__("r6") = 0u;
	register int32_t r12 __asm__("r12") = 302;
	__asm__ volatile(
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static __attribute__((noinline)) int run_psynchmcast(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(267, (uint32_t)"/psynch445");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/psynch_mcast445");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len445 = unpack_zrle(g_psynch_mcast445_zrle, (uint32_t)sizeof(g_psynch_mcast445_zrle));
	int pbin_w = sys3e(5, (uint32_t)"/tmp/psynch_mcast445", 0x0601u, 0755u);
	if (pbin_w < 0 || raw_len445 < 4096u || write_all(pbin_w, (const char *)g_zrle_buf, (int)raw_len445) < 0) return 0xb2;
	sys1(6, (uint32_t)pbin_w);

	/* Create cross-process MAP_SHARED page /psynch445 for PTHREAD_PROCESS_SHARED PSYNCH mutex wakeup */
	int shfd = sys3e(266, (uint32_t)"/psynch445", 0x0a02u /* O_RDWR|O_CREAT|O_EXCL */, 0600u);
	if (shfd < 0) return 0xb2;
	if (sys4e(201, (uint32_t)shfd, 0u, 4096u, 0u) != 0) { sys1(6, (uint32_t)shfd); return 0xb2; }
	uint32_t pva = sys_mmap_shared_rw(shfd, 4096u);
	sys1(6, (uint32_t)shfd);
	if (pva < 0x4000u || pva >= 0xf0000000u) return 0xb2;
	volatile uint32_t *pshm = (volatile uint32_t *)pva;
	pshm[0] = 0x50535935u; /* "PSY5" */
	pshm[1] = 0u;
	pshm[2] = 0u;
	pshm[16] = 0x44500001u;
	__asm__ volatile("dmb sy" ::: "memory");

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len445, exp_cdhash);
	if (cs_len == 0u) return 0xb3;

	int pbin = sys3e(5, (uint32_t)"/tmp/psynch_mcast445", 0u, 0u);
	if (pbin < 0) return 0xb3;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/psynch_mcast445", "--psynch-mcast-445", (char *)0 };
	char *cev[2] = { "PSYMCAST_ENV=445", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/psynch_mcast445", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb4;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb5;
	if (reg_rx.h.msgh_id != 0x4451 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	 reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb5;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb6;
	struct s_cf_kv436 qitems[2];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op"; qitems[0].vtype = 2u; qitems[0].ptr_val = "psynch_mcast"; qitems[0].ptr_len = 12u;
	qitems[1].key = "token"; qitems[1].vtype = 3u; qitems[1].ptr_val = "PSYMCAST445"; qitems[1].ptr_len = 11u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 2u);
	if (req_bplen < 28) return 0xb6;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4452;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb6;

	((volatile uint32_t *)req_va)[0] = 0xdead4450u;
	sys3(-12, stask, req_va, 4096u);

	/* Wait for child to enter cross-process psynch_mutexwait on &pshm[16], then wake via psynch_mutexdrop */
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		__asm__ volatile("dmb sy" ::: "memory");
		if (pshm[1] == 1u) break;
		sys1(-59, 0u);
	}
	if (pshm[1] != 1u) return 0xb7;
	for (uint32_t y = 0u; y < 32u; y++) sys1(-59, 0u);
	pshm[1] = 2u;
	__asm__ volatile("dmb sy" ::: "memory");
	if (sys_psynch_mutexdrop445((uint32_t)&pshm[16], 0x100u) < 0x200) return 0xb7;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 5000u, 0u) != 0) return 0xba;
	if (rpc_p.h.msgh_id != 0x4453 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	 rpc_p.magic != 0x58504331u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xba;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t sl = 0u; sl < 4u; sl++) {
		uint32_t a = 0x4450u + sl, b = 0xbb50u ^ (sl << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_mbytes = 0ull, rx_pmask = 0ull, rx_nf = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PM445", 5u)) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "mcast_bytes", &vt, &rx_mbytes, 0, 0) != 0 || vt != 1u || rx_mbytes != 64ull) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "psynch_mask", &vt, &rx_pmask, 0, 0) != 0 || vt != 1u || (uint32_t)rx_pmask != ((0x102u << 16) | 0x101u)) return 0xbb;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "nofile_cur", &vt, &rx_nf, 0, 0) != 0 || vt != 1u || rx_nf < 32ull) return 0xbb;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbc;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbc;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4454;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbd;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	__asm__ volatile("dmb sy" ::: "memory");
	uint32_t sh_state = pshm[1], sh_cpid = pshm[2];
	(void)sys3e(73 /* SYS_munmap */, pva, 4096u, 0u);
	(void)sys1(267 /* SYS_shm_unlink */, (uint32_t)"/psynch445");
	if (((cst >> 8) & 0xff) != 0x7a || sh_state != 3u || sh_cpid != (uint32_t)cpid) return 0xbd;

	/* Verify SYS_getrusage (117) RUSAGE_SELF (0) & RUSAGE_CHILDREN (-1) accounting after wait4 */
	uint32_t sru[18], cru[18];
	memset(sru, 0, sizeof(sru));
	memset(cru, 0, sizeof(cru));
	if (sys3e(117, 0u /* RUSAGE_SELF */, (uint32_t)sru, 0u) != 0 ||
	 sys3e(117, 0xffffffffu /* RUSAGE_CHILDREN = -1 */, (uint32_t)cru, 0u) != 0 ||
	 (sru[16] + cru[16]) == 0u) {
		return 0xbe;
	}

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/psynch_mcast445");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PSYNCH_MCAST_RLIM_OK!");
	return 0xb9;
}


static __attribute__((noinline)) int run_vfsatpeer(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Phase A: Verify SYS_chroot (61) VFS Root Jail Escape Prevention in isolated child */
	(void)sys1(10, (uint32_t)"/tmp/jail446/inside446");
	(void)sys1(137, (uint32_t)"/tmp/jail446");
	if (sys3e(136 /* SYS_mkdir */, (uint32_t)"/tmp/jail446", 0755u, 0u) != 0) return 0xb1;
	int jfd = sys3e(5, (uint32_t)"/tmp/jail446/inside446", 0x0601u, 0644u);
	if (jfd < 0 || write_all(jfd, "JAIL446_OK", 10) < 0) return 0xb1;
	sys1(6, (uint32_t)jfd);

	int32_t ic_jail = 0;
	int jpid = sys_fork_pair(&ic_jail);
	if (jpid < 0) return 0xb1;
	if (ic_jail) {
		if (sys3e(61 /* SYS_chroot */, (uint32_t)"/tmp/jail446", 0u, 0u) != 0 ||
		    sys3e(12 /* SYS_chdir */, (uint32_t)"/", 0u, 0u) != 0) {
			sys1(1, 0xe8);
		}
		int ifd = sys3e(5, (uint32_t)"/inside446", 0u, 0u);
		char jbuf[16];
		memset(jbuf, 0, sizeof(jbuf));
		int jrn = (ifd >= 0) ? sys3e(3, (uint32_t)ifd, (uint32_t)jbuf, 10u) : -1;
		if (ifd >= 0) sys1(6, (uint32_t)ifd);
		/* Attempt traversal out of chroot root via /../.. -> MUST clamp at /tmp/jail446 and fail -ENOENT (-2) */
		int esc1 = sys3e(5, (uint32_t)"/../../etc/motd", 0u, 0u);
		int esc2 = sys3e(5, (uint32_t)"/bin/sysinfo", 0u, 0u);
		if (jrn != 10 || !s_memeq436(jbuf, "JAIL446_OK", 10u) || esc1 != -2 || esc2 != -2) {
			sys1(1, 0xe9);
		}
		sys1(1, 0x46);
	}
	int jst = 0;
	sys4(7, (uint32_t)jpid, (uint32_t)&jst, 0u, 0u);
	(void)sys1(10, (uint32_t)"/tmp/jail446/inside446");
	(void)sys1(137, (uint32_t)"/tmp/jail446");
	if (((jst >> 8) & 0xff) != 0x46) return 0xb1;

	/* Phase B: Stage dynamic libraries & signed /tmp/vfsat_peer446 + listening AF_UNIX /tmp/peer446.sock */
	(void)sys1(10, (uint32_t)"/tmp/peer446.sock");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/vfsat_peer446");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len446 = unpack_zrle(g_vfsat_peer446_zrle, (uint32_t)sizeof(g_vfsat_peer446_zrle));
	int vbin_w = sys3e(5, (uint32_t)"/tmp/vfsat_peer446", 0x0601u, 0755u);
	if (vbin_w < 0 || raw_len446 < 4096u || write_all(vbin_w, (const char *)g_zrle_buf, (int)raw_len446) < 0) return 0xb2;
	sys1(6, (uint32_t)vbin_w);

	int lfd = sys3e(97 /* SYS_socket */, 1u /* AF_UNIX */, 1u /* SOCK_STREAM */, 0u);
	if (lfd < 0) return 0xb2;
	(void)sys3e(92 /* SYS_fcntl */, (uint32_t)lfd, 2u /* F_SETFD */, 1u /* FD_CLOEXEC */);
	(void)sys3e(92, (uint32_t)lfd, 4u /* F_SETFL */, 4u /* O_NONBLOCK */);
	struct { uint8_t sun_len, sun_family; char sun_path[104]; } lsun;
	memset(&lsun, 0, sizeof(lsun));
	lsun.sun_len = 19u;
	lsun.sun_family = 1u;
	memcpy(lsun.sun_path, "/tmp/peer446.sock", 18u);
	if (sys3e(104 /* SYS_bind */, (uint32_t)lfd, (uint32_t)&lsun, 19u) != 0 ||
	    sys3e(106 /* SYS_listen */, (uint32_t)lfd, 4u, 0u) != 0) {
		sys1(6, (uint32_t)lfd);
		return 0xb2;
	}

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len446, exp_cdhash);
	if (cs_len == 0u) { sys1(6, (uint32_t)lfd); return 0xb3; }

	int vbin = sys3e(5, (uint32_t)"/tmp/vfsat_peer446", 0u, 0u);
	if (vbin < 0) { sys1(6, (uint32_t)lfd); return 0xb3; }
	(void)sys3e(92, (uint32_t)vbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	if (sys3e(92, (uint32_t)vbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)vbin);
		sys1(6, (uint32_t)lfd);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)vbin); sys1(6, (uint32_t)lfd); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)vbin); sys1(6, (uint32_t)lfd); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)vbin); sys1(6, (uint32_t)lfd); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/vfsat_peer446", "--vfsat-peer-446", (char *)0 };
	char *cev[2] = { "VFSATPEER_ENV=446", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/vfsat_peer446", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)vbin);
	if (spw_rc != 0 || cpid <= 2) { sys1(6, (uint32_t)lfd); return 0xb4; }

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) { sys1(6, (uint32_t)lfd); return 0xb5; }
	if (reg_rx.h.msgh_id != 0x4461 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) { sys1(6, (uint32_t)lfd); return 0xb5; }
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) { sys1(6, (uint32_t)lfd); return 0xb6; }
	struct s_cf_kv436 qitems[2];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";    qitems[0].vtype = 2u; qitems[0].ptr_val = "vfsat_peer";   qitems[0].ptr_len = 10u;
	qitems[1].key = "token"; qitems[1].vtype = 3u; qitems[1].ptr_val = "VFSATPEER446"; qitems[1].ptr_len = 12u;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 2u);
	if (req_bplen < 28) { sys1(6, (uint32_t)lfd); return 0xb6; }

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4462;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) { sys1(6, (uint32_t)lfd); return 0xb6; }

	((volatile uint32_t *)req_va)[0] = 0xdead4460u;
	sys3(-12, stask, req_va, 4096u);

	/* Accept child connection on /tmp/peer446.sock, verify LOCAL_PEERPID == cpid, send 36B frame & read 12B ack */
	int acc_fd = -1;
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		acc_fd = sys3e(30 /* SYS_accept */, (uint32_t)lfd, 0u, 0u);
		if (acc_fd >= 0) break;
		sys1(-59, 0u);
	}
	sys1(6, (uint32_t)lfd);
	(void)sys1(10, (uint32_t)"/tmp/peer446.sock");
	if (acc_fd < 0) return 0xb7;

	int32_t acc_peer_pid = 0;
	uint32_t acc_plen = 4u;
	if (sys5_errno(118 /* SYS_getsockopt */, (uint32_t)acc_fd, 0u /* SOL_LOCAL */, 2u /* LOCAL_PEERPID */, (uint32_t)&acc_peer_pid, (uint32_t)&acc_plen) != 0 ||
	    acc_peer_pid != cpid) {
		sys1(6, (uint32_t)acc_fd);
		return 0xb7;
	}
	if (write_all(acc_fd, "UNIX_PEERCRED_TOKEN_FRAME_446_OK!!!", 36) < 0) {
		sys1(6, (uint32_t)acc_fd);
		return 0xb7;
	}
	char ack_buf[16];
	memset(ack_buf, 0, sizeof(ack_buf));
	int got_ack = -1;
	for (uint32_t sp = 0u; sp < 40000u; sp++) {
		int rn = sys3e(3, (uint32_t)acc_fd, (uint32_t)ack_buf, 12u);
		if (rn == 12) { got_ack = 12; break; }
		sys1(-59, 0u);
	}
	sys1(6, (uint32_t)acc_fd);
	if (got_ack != 12 || !s_memeq436(ack_buf, "PEER446_ACK", 12u)) return 0xb7;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 5000u, 0u) != 0) return 0xb8;
	if (rpc_p.h.msgh_id != 0x4463 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb8;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t sl = 0u; sl < 4u; sl++) {
		uint32_t a = 0x4460u + sl, b = 0xcc60u ^ (sl << 4);
		exp_xor ^= (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_xor = 0ull, rx_slen = 0ull, rx_ppid = 0ull, rx_ticks = 0ull;
	const void *rep_blob = (const void *)rpc_p.ool.address;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 || vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "VP446", 5u)) return 0xb9;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_xor, 0, 0) != 0 || vt != 1u || (uint32_t)rx_xor != exp_xor) return 0xb9;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "symlink_len", &vt, &rx_slen, 0, 0) != 0 || vt != 1u || rx_slen != 14ull) return 0xb9;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "peer_pid", &vt, &rx_ppid, 0, 0) != 0 || vt != 1u || rx_ppid != (uint64_t)(uint32_t)self_pid) return 0xb9;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "alrm_ticks", &vt, &rx_ticks, 0, 0) != 0 || vt != 1u || rx_ticks < 2ull) return 0xb9;
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbc;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbc;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4464;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbd;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x7b) return 0xbd;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/vfsat_peer446");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("VFSAT_PEER_ITIMER_OK!");
	return 0xba;
}


static __attribute__((noinline)) int run_linkfifo(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Phase A: Cross-Process Named FIFO (/tmp/pipe447.fifo, SYS_mkfifo 132) + POSIX Session/PGID Hierarchy (147/310/82/151/81/39/327) */
	(void)sys1(10, (uint32_t)"/tmp/pipe447.fifo");
	if (sys3e(132 /* SYS_mkfifo */, (uint32_t)"/tmp/pipe447.fifo", 0666u, 0u) != 0) return 0xb1;

	int32_t ic_sess = 0;
	int spid = sys_fork_pair(&ic_sess);
	if (spid < 0) { (void)sys1(10, (uint32_t)"/tmp/pipe447.fifo"); return 0xb1; }
	if (ic_sess) {
		int c1_pid = sys0(20);
		if (sys0(39 /* SYS_getppid */) != self_pid || sys0(327 /* SYS_issetugid */) != 0) {
			sys1(1, 0xe8);
		}
		int nsid = sys3e(147 /* SYS_setsid */, 0u, 0u, 0u);
		if (nsid != c1_pid ||
		    sys3e(310 /* SYS_getsid */, 0u, 0u, 0u) != c1_pid ||
		    sys0(81 /* SYS_getpgrp */) != c1_pid ||
		    sys3e(151 /* SYS_getpgid */, 0u, 0u, 0u) != c1_pid ||
		    sys3e(147 /* SYS_setsid again -> -EPERM */, 0u, 0u, 0u) != -1) {
			sys1(1, 0xe8);
		}
		/* Verify setpgid(0, 0) in non-session-leader sub-process */
		int32_t ic_pg = 0;
		int gcpid = sys_fork_pair(&ic_pg);
		if (gcpid < 0) sys1(1, 0xe8);
		if (ic_pg) {
			int my_gc = sys0(20);
			if (sys3e(82 /* SYS_setpgid */, 0u, 0u, 0u) != 0 ||
			    sys0(81 /* SYS_getpgrp */) != my_gc ||
			    sys3e(151 /* SYS_getpgid */, 0u, 0u, 0u) != my_gc ||
			    sys3e(310 /* SYS_getsid */, 0u, 0u, 0u) != c1_pid) {
				sys1(1, 0xe9);
			}
			sys1(1, 0x47);
		}
		int gcst = 0;
		sys4(7, (uint32_t)gcpid, (uint32_t)&gcst, 0u, 0u);
		if (((gcst >> 8) & 0xff) != 0x47) sys1(1, 0xe9);

		int fw = sys3e(5 /* SYS_open */, (uint32_t)"/tmp/pipe447.fifo", 1u /* O_WRONLY */, 0u);
		if (fw < 0 || write_all(fw, "FIFO447_XPROC_STREAM_OK!", 24) < 0) {
			if (fw >= 0) sys1(6, (uint32_t)fw);
			sys1(1, 0xea);
		}
		sys1(6, (uint32_t)fw);
		sys1(1, 0x47);
	}

	int fr = sys3e(5 /* SYS_open */, (uint32_t)"/tmp/pipe447.fifo", 0u /* O_RDONLY */, 0u);
	char fbuf[32];
	memset(fbuf, 0, sizeof(fbuf));
	int frn = (fr >= 0) ? sys3e(3 /* SYS_read */, (uint32_t)fr, (uint32_t)fbuf, 24u) : -1;
	if (fr >= 0) sys1(6, (uint32_t)fr);
	(void)sys1(10, (uint32_t)"/tmp/pipe447.fifo");
	int sst = 0;
	sys4(7, (uint32_t)spid, (uint32_t)&sst, 0u, 0u);
	if (frn != 24 || !s_memeq436(fbuf, "FIFO447_XPROC_STREAM_OK!", 24u) || ((sst >> 8) & 0xff) != 0x47) {
		return 0xb1;
	}

	/* Phase B: Stage dylibs + signed /tmp/link_fifo447 + loopback TCP listener for SYS_connectx (447) */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/link_fifo447");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len447 = unpack_zrle(g_link_fifo447_zrle, (uint32_t)sizeof(g_link_fifo447_zrle));
	int lbin_w = sys3e(5, (uint32_t)"/tmp/link_fifo447", 0x0601u, 0755u);
	if (lbin_w < 0 || raw_len447 < 4096u || write_all(lbin_w, (const char *)g_zrle_buf, (int)raw_len447) < 0) return 0xb2;
	sys1(6, (uint32_t)lbin_w);

	int tlisten = sys3e(97 /* SYS_socket */, 2u /* AF_INET */, 1u /* SOCK_STREAM */, 6u /* IPPROTO_TCP */);
	if (tlisten < 0) return 0xb2;
	(void)sys3e(92 /* SYS_fcntl */, (uint32_t)tlisten, 2u /* F_SETFD */, 1u /* FD_CLOEXEC */);
	(void)sys3e(92, (uint32_t)tlisten, 4u /* F_SETFL */, 4u /* O_NONBLOCK */);
	int reuse = 1;
	(void)sys5_errno(105 /* SYS_setsockopt */, (uint32_t)tlisten, 0xffffu, 4u /* SO_REUSEADDR */, (uint32_t)&reuse, 4u);
	struct { uint8_t len, fam; uint16_t port; uint32_t addr; uint8_t zero[8]; } lsin;
	memset(&lsin, 0, sizeof(lsin));
	lsin.len = 16u;
	lsin.fam = 2u;
	lsin.addr = 0x0100007fu; /* 127.0.0.1 in network byte order on little-endian ARM */
	uint32_t lslen = 16u;
	if (sys3e(104 /* SYS_bind */, (uint32_t)tlisten, (uint32_t)&lsin, 16u) != 0 ||
	    sys3e(106 /* SYS_listen */, (uint32_t)tlisten, 4u, 0u) != 0 ||
	    sys3e(32 /* SYS_getsockname */, (uint32_t)tlisten, (uint32_t)&lsin, (uint32_t)&lslen) != 0 ||
	    lsin.port == 0u) {
		sys1(6, (uint32_t)tlisten);
		return 0xb2;
	}
	uint16_t tcp_port_host = (uint16_t)((lsin.port << 8) | (lsin.port >> 8));

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len447, exp_cdhash);
	if (cs_len == 0u) { sys1(6, (uint32_t)tlisten); return 0xb3; }

	int lbin = sys3e(5, (uint32_t)"/tmp/link_fifo447", 0u, 0u);
	if (lbin < 0) { sys1(6, (uint32_t)tlisten); return 0xb3; }
	(void)sys3e(92, (uint32_t)lbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size  = cs_len;
	if (sys3e(92, (uint32_t)lbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)lbin);
		sys1(6, (uint32_t)tlisten);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)lbin); sys1(6, (uint32_t)tlisten); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)lbin); sys1(6, (uint32_t)tlisten); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)lbin); sys1(6, (uint32_t)tlisten); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/link_fifo447", "--link-fifo-447", (char *)0 };
	char *cev[2] = { "LINKFIFO_ENV=447", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/link_fifo447", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)lbin);
	if (spw_rc != 0 || cpid <= 2) { sys1(6, (uint32_t)tlisten); return 0xb4; }

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t  tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t  tr[24];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) { sys1(6, (uint32_t)tlisten); return 0xb5; }
	if (reg_rx.h.msgh_id != 0x4471 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) { sys1(6, (uint32_t)tlisten); return 0xb5; }
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) { sys1(6, (uint32_t)tlisten); return 0xb6; }
	struct s_cf_kv436 qitems[3];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op";       qitems[0].vtype = 2u; qitems[0].ptr_val = "link_fifo";   qitems[0].ptr_len = 9u;
	qitems[1].key = "token";    qitems[1].vtype = 3u; qitems[1].ptr_val = "LINKFIFO447"; qitems[1].ptr_len = 11u;
	qitems[2].key = "tcp_port"; qitems[2].vtype = 1u; qitems[2].u64_val = (uint64_t)tcp_port_host;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 3u);
	if (req_bplen < 32) { sys1(6, (uint32_t)tlisten); return 0xb6; }

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4472;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) { sys1(6, (uint32_t)tlisten); return 0xb6; }

	((volatile uint32_t *)req_va)[0] = 0xdead4470u;
	sys3(-12, stask, req_va, 4096u);

	/* Accept child's SYS_connectx (447) TCP connection, read 24B preconnect payload, send 20B reply */
	int acc_fd = -1;
	for (uint32_t sp = 0u; sp < 500000u; sp++) {
		acc_fd = sys3e(30 /* SYS_accept */, (uint32_t)tlisten, 0u, 0u);
		if (acc_fd >= 0) break;
		if ((sp & 0x3ffu) == 0x3ffu) {
			int est = 0;
			if (sys4(7, (uint32_t)cpid, (uint32_t)&est, 1u /* WNOHANG */, 0u) == cpid) {
				sys1(6, (uint32_t)tlisten);
				return 0xb7;
			}
		}
		sys1(-59, 0u);
	}
	sys1(6, (uint32_t)tlisten);
	if (acc_fd < 0) return 0xb7;

	char cx_rx[32];
	memset(cx_rx, 0, sizeof(cx_rx));
	int got_cx = 0;
	while (got_cx < 24) {
		int rn = sys3e(3, (uint32_t)acc_fd, (uint32_t)(cx_rx + got_cx), (uint32_t)(24 - got_cx));
		if (rn <= 0) break;
		got_cx += rn;
	}
	if (got_cx != 24 || !s_memeq436(cx_rx, "CONNECTX447_SYN_PAYLOAD!", 24u) ||
	    write_all(acc_fd, "TCPINFO447_REPLY_OK!", 20) < 0) {
		sys1(6, (uint32_t)acc_fd);
		return 0xb7;
	}

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 5000u, 0u) != 0) { sys1(6, (uint32_t)acc_fd); return 0xb8; }
	sys1(6, (uint32_t)acc_fd);
	if (rpc_p.h.msgh_id != 0x4473 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.fb_hash == 0u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) {
		return 0xb8;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_wq = 0ull, rx_tx = 0ull, rx_batch = 0ull, rx_mono = 0ull;
	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t x = 0x4470u + s, y = 0xdd70u ^ (s << 4);
		exp_xor ^= (((x * 0x01000193u) ^ (y << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "LF447", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tcpi_tx", &vt, &rx_tx, 0, 0) != 0 || vt != 1u || rx_tx < 24ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "batch_rx", &vt, &rx_batch, 0, 0) != 0 || vt != 1u || rx_batch != 3ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mono_ticks", &vt, &rx_mono, 0, 0) != 0 || vt != 1u || rx_mono == 0ull) {
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbc;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbc;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4474;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbd;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x7c) return 0xbd;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/link_fifo447");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("LINK_FIFO_CONNECTX_OK!");
	return 0xbb;
}


static __attribute__((noinline)) int run_vmswap(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Phase A: Cross-fork() VM Inheritance (SYS_minherit 250: SHARE=0, COPY=1, NONE=2 + SYS_mincore 78) & Supplementary Groups/Effective IDs (79/80/126/127/25/43) */
	uint32_t inh_va = 0u;
	if (sys4(-10, stask, (uint32_t)&inh_va, 12288u, 1u) != 0 || inh_va < 0x4000u) return 0xb1;
	((volatile uint32_t *)(inh_va + 0x0000u))[0] = 0x44800001u;
	((volatile uint32_t *)(inh_va + 0x1000u))[0] = 0x44800002u;
	((volatile uint32_t *)(inh_va + 0x2000u))[0] = 0x44800003u;
	if (sys3e(250 /* SYS_minherit */, inh_va + 0x0000u, 4096u, 0u /* VM_INHERIT_SHARE */) != 0 ||
	 sys3e(250 /* SYS_minherit */, inh_va + 0x1000u, 4096u, 1u /* VM_INHERIT_COPY */) != 0 ||
	 sys3e(250 /* SYS_minherit */, inh_va + 0x2000u, 4096u, 2u /* VM_INHERIT_NONE */) != 0) {
		sys3(-12, stask, inh_va, 12288u);
		return 0xb1;
	}

	int32_t ic_inh = 0;
	int mpid = sys_fork_pair(&ic_inh);
	if (mpid < 0) { sys3(-12, stask, inh_va, 12288u); return 0xb1; }
	if (ic_inh) {
		uint32_t c_tk = (uint32_t)sys0(-28);
		/* Fault SHARE (page 0) & COPY (page 1) into child pmap first, then verify mincore residency & NONE (page 2) absence */
		if (((volatile uint32_t *)(inh_va + 0x0000u))[0] != 0x44800001u ||
		    ((volatile uint32_t *)(inh_va + 0x1000u))[0] != 0x44800002u) {
			sys1(1, 0xe8);
		}
		uint8_t mc[3] = { 0xffu, 0xffu, 0xffu };
		uint32_t fixed_p0 = inh_va, fixed_p2 = inh_va + 0x2000u;
		if (sys3e(78 /* SYS_mincore */, inh_va, 12288u, (uint32_t)mc) != 0 ||
		    (mc[0] & 1u) == 0u || (mc[1] & 1u) == 0u || (mc[2] & 1u) != 0u /* XNU sets MINCORE_ANONYMOUS=0x80 when pqueryinfo==0, MINCORE_INCORE=0x1 is 0! */ ||
		    sys4(-10, c_tk, (uint32_t)&fixed_p0, 4096u, 0u) == 0 ||
		    sys4(-10, c_tk, (uint32_t)&fixed_p2, 4096u, 0u) != 0) {
			sys1(1, 0xe8);
		}
		sys3(-12, c_tk, fixed_p2, 4096u);
		((volatile uint32_t *)(inh_va + 0x0000u))[0] = 0x4480aa11u; /* SHARE -> mutates parent */
		((volatile uint32_t *)(inh_va + 0x1000u))[0] = 0x4480bb22u; /* COPY -> CoW isolated */

		uint32_t gset[3] = { 20u, 80u, 501u }, gout[8];
		memset(gout, 0, sizeof(gout));
		if (sys3e(80 /* SYS_setgroups */, 3u, (uint32_t)gset, 0u) != 0 ||
		 sys3e(79 /* SYS_getgroups */, 8u, (uint32_t)gout, 0u) != 3 ||
		 gout[0] != 20u || gout[1] != 80u || gout[2] != 501u ||
		 sys3e(127 /* SYS_setregid */, 501u, 501u, 0u) != 0 ||
		 sys0(43 /* SYS_getegid */) != 501 ||
		 sys3e(126 /* SYS_setreuid */, 501u, 501u, 0u) != 0 ||
		 sys0(25 /* SYS_geteuid */) != 501) {
			sys1(1, 0xe9);
		}
		sys1(1, 0x48);
	}
	int mst = 0;
	sys4(7, (uint32_t)mpid, (uint32_t)&mst, 0u, 0u);
	int inh_ok = (((mst >> 8) & 0xff) == 0x48 &&
	 ((volatile uint32_t *)(inh_va + 0x0000u))[0] == 0x4480aa11u &&
	 ((volatile uint32_t *)(inh_va + 0x1000u))[0] == 0x44800002u &&
	 ((volatile uint32_t *)(inh_va + 0x2000u))[0] == 0x44800003u);
	sys3(-12, stask, inh_va, 12288u);
	if (!inh_ok) return 0xb1;

	/* Phase B: Stage dylibs + signed /tmp/vm_swap448 + loopback TCP listener for half-close & MSG_OOB */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/vm_swap448");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len448 = unpack_zrle(g_vm_swap448_zrle, (uint32_t)sizeof(g_vm_swap448_zrle));
	int vbin_w = sys3e(5, (uint32_t)"/tmp/vm_swap448", 0x0601u, 0755u);
	if (vbin_w < 0 || raw_len448 < 4096u || write_all(vbin_w, (const char *)g_zrle_buf, (int)raw_len448) < 0) return 0xb2;
	sys1(6, (uint32_t)vbin_w);

	int tlisten = sys3e(97 /* SYS_socket */, 2u /* AF_INET */, 1u /* SOCK_STREAM */, 6u /* IPPROTO_TCP */);
	if (tlisten < 0) return 0xb2;
	(void)sys3e(92, (uint32_t)tlisten, 2u /* F_SETFD */, 1u /* FD_CLOEXEC */);
	(void)sys3e(92, (uint32_t)tlisten, 4u /* F_SETFL */, 4u /* O_NONBLOCK */);
	int reuse = 1;
	(void)sys5_errno(105, (uint32_t)tlisten, 0xffffu, 4u /* SO_REUSEADDR */, (uint32_t)&reuse, 4u);
	struct { uint8_t len, fam; uint16_t port; uint32_t addr; uint8_t zero[8]; } lsin;
	memset(&lsin, 0, sizeof(lsin));
	lsin.len = 16u;
	lsin.fam = 2u;
	lsin.addr = 0x0100007fu;
	uint32_t lslen = 16u;
	if (sys3e(104, (uint32_t)tlisten, (uint32_t)&lsin, 16u) != 0 ||
	 sys3e(106, (uint32_t)tlisten, 4u, 0u) != 0 ||
	 sys3e(32, (uint32_t)tlisten, (uint32_t)&lsin, (uint32_t)&lslen) != 0 ||
	 lsin.port == 0u) {
		sys1(6, (uint32_t)tlisten);
		return 0xb2;
	}
	uint16_t tcp_port_host = (uint16_t)((lsin.port << 8) | (lsin.port >> 8));

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len448, exp_cdhash);
	if (cs_len == 0u) { sys1(6, (uint32_t)tlisten); return 0xb3; }

	int vbin = sys3e(5, (uint32_t)"/tmp/vm_swap448", 0u, 0u);
	if (vbin < 0) { sys1(6, (uint32_t)tlisten); return 0xb3; }
	(void)sys3e(92, (uint32_t)vbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)vbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)vbin);
		sys1(6, (uint32_t)tlisten);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)vbin); sys1(6, (uint32_t)tlisten); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)vbin); sys1(6, (uint32_t)tlisten); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)vbin); sys1(6, (uint32_t)tlisten); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/vm_swap448", "--vm-swap-448", (char *)0 };
	char *cev[2] = { "VMSWAP_ENV=448", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/vm_swap448", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)vbin);
	if (spw_rc != 0 || cpid <= 2) { sys1(6, (uint32_t)tlisten); return 0xb4; }

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) { sys1(6, (uint32_t)tlisten); return 0xb5; }
	if (reg_rx.h.msgh_id != 0x4481 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	 reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) { sys1(6, (uint32_t)tlisten); return 0xb5; }
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) { sys1(6, (uint32_t)tlisten); return 0xb6; }
	struct s_cf_kv436 qitems[3];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op"; qitems[0].vtype = 2u; qitems[0].ptr_val = "vm_swap"; qitems[0].ptr_len = 7u;
	qitems[1].key = "token"; qitems[1].vtype = 3u; qitems[1].ptr_val = "VMSWAP448"; qitems[1].ptr_len = 9u;
	qitems[2].key = "tcp_port"; qitems[2].vtype = 1u; qitems[2].u64_val = (uint64_t)tcp_port_host;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 3u);
	if (req_bplen < 30) { sys1(6, (uint32_t)tlisten); return 0xb6; }

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4482;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) { sys1(6, (uint32_t)tlisten); return 0xb6; }

	((volatile uint32_t *)req_va)[0] = 0xdead4480u;
	sys3(-12, stask, req_va, 4096u);

	int acc_fd = -1;
	for (uint32_t sp = 0u; sp < 500000u; sp++) {
		acc_fd = sys3e(30 /* SYS_accept */, (uint32_t)tlisten, 0u, 0u);
		if (acc_fd >= 0) break;
		if ((sp & 0x3ffu) == 0x3ffu) {
			int est = 0;
			if (sys4(7, (uint32_t)cpid, (uint32_t)&est, 1u /* WNOHANG */, 0u) == cpid) {
				sys1(6, (uint32_t)tlisten);
				return 0xb7;
			}
		}
		sys1(-59, 0u);
	}
	sys1(6, (uint32_t)tlisten);
	if (acc_fd < 0) return 0xb7;
	/* Clear inherited O_NONBLOCK from tlisten so read() waits for child payload & SHUT_WR FIN */
	(void)sys3e(92 /* SYS_fcntl */, (uint32_t)acc_fd, 4u /* F_SETFL */, 0u);

	char hrx[24];
	memset(hrx, 0, sizeof(hrx));
	int got_h = 0;
	while (got_h < 16) {
		int rn = sys3e(3, (uint32_t)acc_fd, (uint32_t)(hrx + got_h), (uint32_t)(16 - got_h));
		if (rn <= 0) break;
		got_h += rn;
	}
	char eof_probe = 0;
	int eof_rc = sys3e(3, (uint32_t)acc_fd, (uint32_t)&eof_probe, 1u);
	if (got_h != 16 || !s_memeq436(hrx, "HALFCLOSE448_TX!", 16u) || eof_rc != 0) {
		sys1(6, (uint32_t)acc_fd);
		return 0xb7;
	}
	/* Child half-closed transmit (FIN received), now transmit urgent OOB byte 'U' + normal tail + SHUT_WR back! */
	if (sys6(133 /* SYS_sendto */, (uint32_t)acc_fd, (uint32_t)"U", 1u, 1u /* MSG_OOB */, 0u, 0u) != 1 ||
	 write_all(acc_fd, "AFTER_OOB_448_OK", 16) < 0 ||
	 sys3e(134 /* SYS_shutdown */, (uint32_t)acc_fd, 1u /* SHUT_WR */, 0u) != 0) {
		sys1(6, (uint32_t)acc_fd);
		return 0xb7;
	}

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 5000u, 0u) != 0) { sys1(6, (uint32_t)acc_fd); return 0xb8; }
	sys1(6, (uint32_t)acc_fd);
	if (rpc_p.h.msgh_id != 0x4483 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	 rpc_p.magic != 0x58504331u || rpc_p.fb_hash == 0u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) {
		return 0xb8;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_wq = 0ull, rx_mlen = 0ull, rx_swp = 0ull, rx_oob = 0ull;
	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t x = 0x4480u + s, y = 0xee80u ^ (s << 4);
		exp_xor ^= (((x * 0x01000193u) ^ (y << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	 vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "VS448", 5u) ||
	 s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	 s_bplist_get(rep_blob, rpc_p.bplist_len, "msync_len", &vt, &rx_mlen, 0, 0) != 0 || vt != 1u || rx_mlen != 28ull ||
	 s_bplist_get(rep_blob, rpc_p.bplist_len, "swap_ok", &vt, &rx_swp, 0, 0) != 0 || vt != 1u || rx_swp != 1ull ||
	 s_bplist_get(rep_blob, rpc_p.bplist_len, "oob_byte", &vt, &rx_oob, 0, 0) != 0 || vt != 1u || rx_oob != (uint64_t)'U') {
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbe;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbe;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4484;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbf;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x7d) return 0xbf;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/vm_swap448");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MSYNC_RENAMEX_MINHERIT_OK!");
	return 0xbc;
}

static inline int32_t sys4e_449(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static inline int32_t sys5e_449(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r2 __asm__("r2") = a2;
	register uint32_t r3 __asm__("r3") = a3;
	register uint32_t r4 __asm__("r4") = a4;
	register int32_t r12 __asm__("r12") = num;
	__asm__ volatile("svc #0x80\n\trsbcs %0, %0, #0" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r12) :: "memory", "cc");
	return (int32_t)r0;
}

static int sys_ulock_wait2_449s(uint32_t op, void *addr, uint64_t val, uint64_t timeout_ns) {
	register uint32_t r0 __asm__("r0") = op;
	register uint32_t r1 __asm__("r1") = (uint32_t)addr;
	register uint32_t r2 __asm__("r2") = (uint32_t)val;
	register uint32_t r3 __asm__("r3") = (uint32_t)(val >> 32);
	register uint32_t r4 __asm__("r4") = (uint32_t)timeout_ns;
	register uint32_t r5 __asm__("r5") = (uint32_t)(timeout_ns >> 32);
	register uint32_t r6 __asm__("r6") = 0u;
	register uint32_t r8 __asm__("r8") = 0u;
	register int32_t r12 __asm__("r12") = 544;
	__asm__ volatile(
		"sub sp, sp, #32\n\t"
		"str r8, [sp, #0]\n\t"
		"str r8, [sp, #28]\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"rsb r0, r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #32\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r8), "+r"(r12)
		:
		: "memory", "cc"
	);
	return (int32_t)r0;
}

static __attribute__((noinline)) int run_sysvbind(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Phase A1: Unprivileged UID 501 bindfs mount -EPERM check + non-destructive SYS_waitid (173, WEXITED|WNOWAIT) + wait4 */
	int32_t ic_wid = 0;
	int wid_pid = sys_fork_pair(&ic_wid);
	if (wid_pid < 0) return 0xb1;
	if (ic_wid) {
		if (sys3e(127 /* SYS_setregid */, 501u, 501u, 0u) != 0 ||
		    sys3e(126 /* SYS_setreuid */, 501u, 501u, 0u) != 0) {
			sys1(1, 0xe8);
		}
		int m_deny = sys4e_449(167 /* SYS_mount */, (uint32_t)"bindfs", (uint32_t)"/tmp", 1u /* MNT_RDONLY */, (uint32_t)"/tmp");
		if (m_deny != -1 /* -EPERM */) sys1(1, 0xe9);
		sys1(1, 0x49);
	}
	uint32_t winfo[16];
	memset(winfo, 0, sizeof(winfo));
	int wid_rc = sys4e_449(173 /* SYS_waitid */, 1u /* P_PID */, (uint32_t)wid_pid, (uint32_t)winfo, 0x24u /* WEXITED=4 | WNOWAIT=0x20 */);
	int wst = 0;
	int w4_rc = sys4(7 /* SYS_wait4 */, (uint32_t)wid_pid, (uint32_t)&wst, 0u, 0u);
	if (wid_rc != 0 || winfo[0] != 20u /* SIGCHLD */ || winfo[3] != (uint32_t)wid_pid ||
	    winfo[5] != 0x49u || w4_rc != wid_pid || ((wst >> 8) & 0xff) != 0x49) {
		return 0xb1;
	}

	/* Phase A2: SYS_ptrace (26: PT_TRACE_ME=0 + SIGSTOP WUNTRACED inspection + PT_CONTINUE=7) */
	int32_t ic_pt = 0;
	int pt_pid = sys_fork_pair(&ic_pt);
	if (pt_pid < 0) return 0xb1;
	if (ic_pt) {
		if (sys4e_449(26 /* SYS_ptrace */, 0u /* PT_TRACE_ME */, 0u, 0u, 0u) != 0) sys1(1, 0xea);
		(void)sys3e(37 /* SYS_kill */, (uint32_t)sys0(20), 17u /* SIGSTOP */, 1u);
		sys1(1, 0x4a);
	}
	int pst1 = 0, pst2 = 0;
	int pw1 = sys4(7 /* SYS_wait4 */, (uint32_t)pt_pid, (uint32_t)&pst1, 2u /* WUNTRACED */, 0u);
	if (pw1 != pt_pid || (pst1 & 0x7f) != 0x7f || ((pst1 >> 8) & 0xff) != 17) {
		(void)sys4e_449(26, 8u /* PT_KILL */, (uint32_t)pt_pid, 0u, 0u);
		(void)sys4(7, (uint32_t)pt_pid, (uint32_t)&pst2, 0u, 0u);
		return 0xb1;
	}
	if (sys4e_449(26 /* SYS_ptrace */, 7u /* PT_CONTINUE */, (uint32_t)pt_pid, 1u, 0u) != 0 ||
	    sys4(7 /* SYS_wait4 */, (uint32_t)pt_pid, (uint32_t)&pst2, 0u, 0u) != pt_pid ||
	    ((pst2 >> 8) & 0xff) != 0x4a) {
		return 0xb1;
	}

	/* Phase B: Stage SysV IPC (shmget/shmat + semget/semctl + msgget/msgsnd), MAP_SHARED ulock page, and signed /tmp/sysv_bind449 */
	int shmid = sys3e(265 /* SYS_shmget */, 0u /* IPC_PRIVATE */, 4096u, 01600u /* IPC_CREAT | 0600 */);
	if (shmid < 0) return 0xb2;
	uint32_t shm_va = 0u;
	{
		register uint32_t r0 __asm__("r0") = (uint32_t)shmid;
		register uint32_t r1 __asm__("r1") = 0u;
		register uint32_t r2 __asm__("r2") = 0u;
		register int32_t r12 __asm__("r12") = 262 /* SYS_shmat */;
		__asm__ volatile("svc #0x80\n\tbcc 1f\n\tmvn r0, #0\n\t1:" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r12) :: "r3", "memory", "cc");
		shm_va = r0;
	}
	if (shm_va == 0xffffffffu || shm_va < 0x4000u) {
		(void)sys3e(263, (uint32_t)shmid, 0u /* IPC_RMID */, 0u);
		return 0xb2;
	}
	volatile uint32_t *shmp = (volatile uint32_t *)shm_va;
	shmp[0] = 0x53563434u;
	shmp[1] = 0u;

	int semid = sys3e(255 /* SYS_semget */, 0u /* IPC_PRIVATE */, 2u, 01600u);
	if (semid < 0) {
		(void)sys3e(264, shm_va, 0u, 0u);
		(void)sys3e(263, (uint32_t)shmid, 0u, 0u);
		return 0xb2;
	}
	uint16_t sem_init[2] = { 2u, 0u };
	if (sys4e_449(254 /* SYS_semctl */, (uint32_t)semid, 0u, 9u /* SETALL */, (uint32_t)sem_init) != 0) {
		(void)sys4e_449(254, (uint32_t)semid, 0u, 0u /* IPC_RMID */, 0u);
		(void)sys3e(264, shm_va, 0u, 0u);
		(void)sys3e(263, (uint32_t)shmid, 0u, 0u);
		return 0xb2;
	}

	int msqid = sys3e(259 /* SYS_msgget */, 0u /* IPC_PRIVATE */, 01600u, 0u);
	if (msqid < 0) {
		(void)sys4e_449(254, (uint32_t)semid, 0u, 0u, 0u);
		(void)sys3e(264, shm_va, 0u, 0u);
		(void)sys3e(263, (uint32_t)shmid, 0u, 0u);
		return 0xb2;
	}
	struct { int32_t mtype; char mtext[16]; } m30 = { 30, "MSG449_LOW30" }, m10 = { 10, "MSG449_HI10!" }, m20 = { 20, "MSG449_MID20" };
	if (sys4e_449(260 /* SYS_msgsnd */, (uint32_t)msqid, (uint32_t)&m30, 12u, 0u) != 0 ||
	    sys4e_449(260 /* SYS_msgsnd */, (uint32_t)msqid, (uint32_t)&m10, 12u, 0u) != 0 ||
	    sys4e_449(260 /* SYS_msgsnd */, (uint32_t)msqid, (uint32_t)&m20, 12u, 0u) != 0) {
		(void)sys3e(258, (uint32_t)msqid, 0u /* IPC_RMID */, 0u);
		(void)sys4e_449(254, (uint32_t)semid, 0u, 0u, 0u);
		(void)sys3e(264, shm_va, 0u, 0u);
		(void)sys3e(263, (uint32_t)shmid, 0u, 0u);
		return 0xb2;
	}

	(void)sys1(10, (uint32_t)"/tmp/ulock449.bin");
	int ufile = sys3e(5, (uint32_t)"/tmp/ulock449.bin", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (ufile < 0) return 0xb2;
	uint8_t zbuf[256];
	memset(zbuf, 0, sizeof(zbuf));
	for (int p = 0; p < 16; p++) {
		if (write_all(ufile, (const char *)zbuf, 256) < 0) { sys1(6, (uint32_t)ufile); return 0xb2; }
	}
	uint32_t ul_va = sys_mmap_shared_rw(ufile, 4096u);
	sys1(6, (uint32_t)ufile);
	if (ul_va == 0u || ul_va >= 0xfffff000u) return 0xb2;
	volatile uint32_t *ulp = (volatile uint32_t *)ul_va;
	ulp[0] = 0x44900001u;
	ulp[1] = 0u;
	ulp[2] = 0x11223344u;
	((volatile uint64_t *)(ul_va + 16u))[0] = 0x4490646411223344ull;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sysv_bind449");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len449 = unpack_zrle(g_sysv_bind449_zrle, (uint32_t)sizeof(g_sysv_bind449_zrle));
	int sbin_w = sys3e(5, (uint32_t)"/tmp/sysv_bind449", 0x0601u, 0755u);
	if (sbin_w < 0 || raw_len449 < 4096u || write_all(sbin_w, (const char *)g_zrle_buf, (int)raw_len449) < 0) return 0xb2;
	sys1(6, (uint32_t)sbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len449, exp_cdhash);
	if (cs_len == 0u) return 0xb3;

	int sbin = sys3e(5, (uint32_t)"/tmp/sysv_bind449", 0u, 0u);
	if (sbin < 0) return 0xb3;
	(void)sys3e(92, (uint32_t)sbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)sbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)sbin);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)sbin); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)sbin); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)sbin); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	struct spw_adesc32_437 adesc;
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;

	int cpid = 0;
	char *cav[3] = { "/tmp/sysv_bind449", "--sysv-bind-449", (char *)0 };
	char *cev[2] = { "SYSVBIND_ENV=449", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sysv_bind449", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)sbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb4;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x03000102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb5;
	if (reg_rx.h.msgh_id != 0x4491 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u || reg_rx.desc_cnt != 1u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb5;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t req_va = 0u;
	if (sys4(-10, stask, (uint32_t)&req_va, 4096u, 1u) != 0 || req_va < 0x4000u) return 0xb6;
	struct s_cf_kv436 qitems[4];
	memset(qitems, 0, sizeof(qitems));
	qitems[0].key = "op"; qitems[0].vtype = 2u; qitems[0].ptr_val = "sysv_bind"; qitems[0].ptr_len = 9u;
	qitems[1].key = "shmid"; qitems[1].vtype = 1u; qitems[1].u64_val = (uint64_t)(uint32_t)shmid;
	qitems[2].key = "semid"; qitems[2].vtype = 1u; qitems[2].u64_val = (uint64_t)(uint32_t)semid;
	qitems[3].key = "msqid"; qitems[3].vtype = 1u; qitems[3].u64_val = (uint64_t)(uint32_t)msqid;
	int req_bplen = s_bplist_encode((void *)req_va, 4096u, qitems, 4u);
	if (req_bplen < 30) return 0xb6;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4492;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = req_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 0u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)req_bplen;
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb6;

	((volatile uint32_t *)req_va)[0] = 0xdead4490u;
	sys3(-12, stask, req_va, 4096u);

	/* Block in cross-process SYS_ulock_wait2 (544, UL_COMPARE_AND_WAIT_SHARED=3) until child flips ulp[0] to 0x44900002u! */
	while (ulp[0] == 0x44900001u) {
		int uw = sys_ulock_wait2_449s(3u /* UL_COMPARE_AND_WAIT_SHARED */, (void *)&ulp[0], 0x44900001ull, 3000000000ull /* 3s ns */);
		if (uw < 0 && uw != -4 /* -EINTR */) break;
	}
	int ul_shared_ok = (ulp[0] == 0x44900002u);
	ulp[1] = 0x4490ac49u;
	__asm__ volatile("dmb ish" ::: "memory");
	sys2(73 /* SYS_munmap */, ul_va, 4096u);
	(void)sys1(10, (uint32_t)"/tmp/ulock449.bin");
	if (!ul_shared_ok) return 0xb7;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_p, 0x102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb8;
	if (rpc_p.h.msgh_id != 0x4493 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u || rpc_p.desc_cnt != 1u ||
	    rpc_p.magic != 0x58504331u || rpc_p.fb_hash == 0u || rpc_p.ool.address < 0x4000u || rpc_p.ool.size != 4096u) {
		return 0xb8;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	const void *st_ptr = 0;
	uint32_t st_len = 0u, vt = 0u;
	uint64_t rx_wq = 0ull, rx_heal = 0ull, rx_mac = 0ull, rx_ent = 0ull;
	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t x = 0x4490u + s, y = 0xaa90u ^ (s << 4);
		exp_xor ^= (((x * 0x01000193u) ^ (y << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
	}
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SB449", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "healed", &vt, &rx_heal, 0, 0) != 0 || vt != 1u || rx_heal != 0x4490fa17ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mac_learned", &vt, &rx_mac, 0, 0) != 0 || vt != 1u || rx_mac < 2ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "entropy_uniq", &vt, &rx_ent, 0, 0) != 0 || vt != 1u || rx_ent < 64ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct { int32_t mtype; char mtext[16]; } mack;
	memset(&mack, 0, sizeof(mack));
	int sysv_ok = (shmp[1] == 0x394f4b21u &&
	    sys4e_449(254 /* SYS_semctl */, (uint32_t)semid, 0u, 5u /* GETVAL */, 0u) == 1 &&
	    sys4e_449(254 /* SYS_semctl */, (uint32_t)semid, 1u, 5u /* GETVAL */, 0u) == 3 &&
	    sys5e_449(261 /* SYS_msgrcv */, (uint32_t)msqid, (uint32_t)&mack, 12u, 99u, 0x0800u /* IPC_NOWAIT */) == 12 &&
	    mack.mtype == 99 && s_memeq436(mack.mtext, "MSG449_ACK99", 12u));
	(void)sys3e(258 /* SYS_msgctl */, (uint32_t)msqid, 0u /* IPC_RMID */, 0u);
	(void)sys4e_449(254 /* SYS_semctl */, (uint32_t)semid, 0u, 0u /* IPC_RMID */, 0u);
	(void)sys3e(264 /* SYS_shmdt */, shm_va, 0u, 0u);
	(void)sys3e(263 /* SYS_shmctl */, (uint32_t)shmid, 0u /* IPC_RMID */, 0u);
	if (!sysv_ok) return 0xba;

	uint32_t ctask = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u) return 0xbe;
	uint32_t dycnt = 0u, dyinfo[4];
	if (mig_task_info_u32(ctask, sreply, 17, 3u, &dycnt, dyinfo) != 0 || dycnt != 3u) return 0xbe;
	sys2(-18, stask, ctask);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4494;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xbf;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x7e) return 0xbf;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sysv_bind449");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SYSV_SIGALT_BINDFS_OK!");
	return 0xbd;
}

/* #450: MIG 3603/3604 ARM_VFP_STATE (flavor=2, 65 words) + full posix_spawn file_actions/attr + VFPv4/NEON + BPF Ethernet + getfsstat64 */
static __attribute__((noinline)) int mig_thread_get_vfp_state450(uint32_t th_port, uint32_t reply_port, uint32_t vfp_out[65]) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t cnt;
		uint32_t regs[65];
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 40u;
	u.q.h.msgh_remote_port = th_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3603;
	u.q.ndr[4] = 1u;
	u.q.flavor = 2 /* ARM_VFP_STATE */;
	u.q.cnt = 65u;
	if (mach_msg7(&u, 0x113u, 40u, sizeof(rep), reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3703 || u.p.ret != 0 || u.p.cnt != 65u) return -2;
	for (uint32_t i = 0u; i < 65u; i++) vfp_out[i] = u.p.regs[i];
	return 0;
}

static __attribute__((noinline)) int mig_thread_set_vfp_state450(uint32_t th_port, uint32_t reply_port, const uint32_t vfp_in[65]) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t flavor;
		uint32_t cnt;
		uint32_t regs[65];
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint8_t tr[16];
	} rep;
	#pragma pack(pop)
	union { typeof(req) q; typeof(rep) p; } u;
	memset(&u, 0, sizeof(u));
	u.q.h.msgh_bits = 19u | (21u << 8);
	u.q.h.msgh_size = 300u;
	u.q.h.msgh_remote_port = th_port;
	u.q.h.msgh_local_port = reply_port;
	u.q.h.msgh_id = 3604;
	u.q.ndr[4] = 1u;
	u.q.flavor = 2 /* ARM_VFP_STATE */;
	u.q.cnt = 65u;
	for (uint32_t i = 0u; i < 65u; i++) u.q.regs[i] = vfp_in[i];
	if (mach_msg7(&u, 0x113u, 300u, 44u, reply_port, 500u, 0u) != 0) return -1;
	if (u.p.h.msgh_id != 3704 || u.p.ret != 0) return -2;
	return 0;
}

struct psfa_act450 {
	int32_t psfaa_type;
	uint32_t psfaa_fd_or_port;
	union {
		struct {
			int32_t psfao_oflag;
			uint16_t psfao_mode;
			char psfao_path[1024];
		} openargs;
		struct {
			int32_t psfad_newfd;
		} dup2args;
		struct {
			char psfac_path[1024];
		} chdirargs;
	} u;
};
_Static_assert(sizeof(struct psfa_act450) == 1040, "psfa_act450 size must match kernel _psfa_action_t");

struct psfa_list450 {
	int32_t psfa_act_alloc;
	int32_t psfa_act_count;
	struct psfa_act450 acts[5];
};
_Static_assert(sizeof(struct psfa_list450) == 5208, "psfa_list450 size must match PSF_ACTIONS_SIZE(5)");

static struct psfa_list450 g_spw_fa450;

static __attribute__((noinline)) int sys_pipe_pair450(int out_fds[2]) {
	register uint32_t r0 __asm__("r0") = 0u;
	register uint32_t r1 __asm__("r1") = 0u;
	register int32_t r12 __asm__("r12") = 42 /* SYS_pipe */;
	uint32_t err = 0u;
	__asm__ volatile(
		"svc #0x80\n\t"
		"movcc %2, #0\n\t"
		"movcs %2, #1\n\t"
		: "+r"(r0), "+r"(r1), "=r"(err), "+r"(r12)
		:
		: "r2", "r3", "memory", "cc"
	);
	if (err) return -(int)r0;
	out_fds[0] = (int)r0;
	out_fds[1] = (int)r1;
	return 0;
}

static __attribute__((noinline)) int run_spawnvfp(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Phase A: Isolated Session Login Accounting (setsid 147 + setlogin 50 + getlogin 49 + getdtablesize 89) */
	int32_t ic_lg = 0;
	int lg_pid = sys_fork_pair(&ic_lg);
	if (lg_pid < 0) return 0xb1;
	if (ic_lg) {
		if (sys3e(147 /* SYS_setsid */, 0u, 0u, 0u) < 0) sys1(1, 0xe8);
		if (sys3e(50 /* SYS_setlogin */, (uint32_t)"xnu450", 0u, 0u) != 0) sys1(1, 0xe9);
		char lbuf[16];
		memset(lbuf, 0, sizeof(lbuf));
		if (sys3e(49 /* SYS_getlogin */, (uint32_t)lbuf, 16u, 0u) != 0 || !streq(lbuf, "xnu450")) sys1(1, 0xea);
		if (sys3e(89 /* SYS_getdtablesize */, 0u, 0u, 0u) < 256) sys1(1, 0xeb);
		sys1(1, 0x4b);
	}
	int lg_st = 0;
	if (sys4(7 /* SYS_wait4 */, (uint32_t)lg_pid, (uint32_t)&lg_st, 0u, 0u) != lg_pid ||
	    ((lg_st >> 8) & 0xff) != 0x4b) {
		return 0xb1;
	}

	/* Phase B: Stage /tmp/spw450_dir, pipe -> IKOT_FILEPORT (430), 5 kernel file_actions, START_SUSPENDED + VFPv4 injection */
	(void)sys1(10, (uint32_t)"/tmp/spw450_dir/sw.tmp");
	(void)sys1(10, (uint32_t)"/tmp/spw450_dir/in.dat");
	(void)sys1(137 /* SYS_rmdir */, (uint32_t)"/tmp/spw450_dir");
	if (sys3e(136 /* SYS_mkdir */, (uint32_t)"/tmp/spw450_dir", 0755u, 0u) != 0) return 0xb2;
	int infd = sys3e(5, (uint32_t)"/tmp/spw450_dir/in.dat", 0x0601u /* O_CREAT|O_TRUNC|O_WRONLY */, 0644u);
	if (infd < 0 || write_all(infd, "PSFA450_OPEN_CHDIR_OK!!\n", 24) < 0) {
		if (infd >= 0) sys1(6, (uint32_t)infd);
		return 0xb2;
	}
	sys1(6, (uint32_t)infd);

	int pfds[2] = { -1, -1 };
	if (sys_pipe_pair450(pfds) != 0) return 0xb2;
	uint32_t fp_port = 0u;
	if (sys3e(430 /* SYS_fileport_makeport */, (uint32_t)pfds[1], (uint32_t)&fp_port, 0u) != 0 || fp_port == 0u) {
		sys1(6, (uint32_t)pfds[0]);
		sys1(6, (uint32_t)pfds[1]);
		return 0xb2;
	}
	sys1(6, (uint32_t)pfds[1]); /* Only kernel IKOT_FILEPORT holds the pipe write-end now! */

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/spw_vfp450");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb2;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len450 = unpack_zrle(g_spw_vfp450_zrle, (uint32_t)sizeof(g_spw_vfp450_zrle));
	int sbin_w = sys3e(5, (uint32_t)"/tmp/spw_vfp450", 0x0601u, 0755u);
	if (sbin_w < 0 || raw_len450 < 4096u || write_all(sbin_w, (const char *)g_zrle_buf, (int)raw_len450) < 0) return 0xb2;
	sys1(6, (uint32_t)sbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, raw_len450, exp_cdhash);
	if (cs_len == 0u) return 0xb3;

	int sbin = sys3e(5, (uint32_t)"/tmp/spw_vfp450", 0u, 0u);
	if (sbin < 0) return 0xb3;
	(void)sys3e(92, (uint32_t)sbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)sbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)sbin);
		return 0xb3;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)sbin); return 0xb4; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)sbin); return 0xb4; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)sbin); return 0xb4; }

	memset(g_spw_attr, 0, sizeof(g_spw_attr));
	*(uint16_t *)&g_spw_attr[0] = 0x008eu;
	*(uint32_t *)&g_spw_attr[4] = (1u << (30 - 1));
	*(uint32_t *)&g_spw_attr[8] = (1u << (31 - 1));
	*(uint32_t *)&g_spw_attr[12] = 0u;
	*(uint32_t *)&g_spw_attr[16] = 12u;  /* psa_binprefs[0] = CPU_TYPE_ARM (12) */
	*(uint32_t *)&g_spw_attr[112] = 12u; /* psa_subcpuprefs[0] = CPU_SUBTYPE_ARM_V7K (12) */

	memset(&g_spw_fa450, 0, sizeof(g_spw_fa450));
	g_spw_fa450.psfa_act_alloc = 5;
	g_spw_fa450.psfa_act_count = 5;
	g_spw_fa450.acts[0].psfaa_type = 5;
	memcpy(g_spw_fa450.acts[0].u.chdirargs.psfac_path, "/tmp/spw450_dir", 16u);
	g_spw_fa450.acts[1].psfaa_type = 0;
	g_spw_fa450.acts[1].psfaa_fd_or_port = 5u;
	g_spw_fa450.acts[1].u.openargs.psfao_oflag = 0;
	g_spw_fa450.acts[1].u.openargs.psfao_mode = 0u;
	memcpy(g_spw_fa450.acts[1].u.openargs.psfao_path, "in.dat", 7u);
	g_spw_fa450.acts[2].psfaa_type = 4;
	g_spw_fa450.acts[2].psfaa_fd_or_port = fp_port;
	g_spw_fa450.acts[2].u.dup2args.psfad_newfd = 6;
	g_spw_fa450.acts[3].psfaa_type = 2;
	g_spw_fa450.acts[3].psfaa_fd_or_port = 6u;
	g_spw_fa450.acts[3].u.dup2args.psfad_newfd = 7;
	g_spw_fa450.acts[4].psfaa_type = 1;
	g_spw_fa450.acts[4].psfaa_fd_or_port = 6u;

	struct { uint32_t attr_size, attrp, file_actions_size, file_actions, rsv[14]; } adesc;
	_Static_assert(sizeof(adesc) == 72, "user32__posix_spawn_args_desc is 72 bytes");
	memset(&adesc, 0, sizeof(adesc));
	adesc.attr_size = 188u;
	adesc.attrp = (uint32_t)g_spw_attr;
	adesc.file_actions_size = (uint32_t)sizeof(g_spw_fa450);
	adesc.file_actions = (uint32_t)&g_spw_fa450;

	int cpid = 0;
	char *cav[3] = { "/tmp/spw_vfp450", "--spw-vfp-450", (char *)0 };
	char *cev[2] = { "SPWVFP_ENV=450", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/spw_vfp450", (uint32_t)&adesc, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)sbin);
	sys2(-18, stask, fp_port);
	if (spw_rc != 0 || cpid <= 2) {
		sys1(6, (uint32_t)pfds[0]);
		return 0xb4;
	}

	uint32_t ctask = 0u, th_arr_va = 0u, th_cnt = 0u;
	if (sys3(-45, stask, (uint32_t)cpid, (uint32_t)&ctask) != 0 || ctask == 0u ||
	    mig_task_threads(ctask, sreply, &th_arr_va, &th_cnt) != 0 || th_cnt == 0u) {
		(void)sys3e(37, (uint32_t)cpid, 9u, 1u);
		sys1(6, (uint32_t)pfds[0]);
		return 0xb5;
	}
	uint32_t cth0 = ((uint32_t *)th_arr_va)[0];
	uint32_t gprs[17], vfp_st[65], vfp_chk[65];
	memset(gprs, 0, sizeof(gprs));
	memset(vfp_st, 0, sizeof(vfp_st));
	memset(vfp_chk, 0, sizeof(vfp_chk));
	int inj_ok = 0;
	if (mig_thread_get_arm_state(cth0, sreply, gprs) == 0 &&
	    gprs[15] != 0u && gprs[13] != 0u &&
	    mig_thread_get_vfp_state450(cth0, sreply, vfp_st) == 0) {
		vfp_st[28] = 0x00000000u; vfp_st[29] = 0x407c2800u;
		vfp_st[30] = 0x00000000u; vfp_st[31] = 0x40304000u;
		if (mig_thread_set_vfp_state450(cth0, sreply, vfp_st) == 0 &&
		    mig_thread_get_vfp_state450(cth0, sreply, vfp_chk) == 0 &&
		    vfp_chk[29] == 0x407c2800u && vfp_chk[31] == 0x40304000u) {
			inj_ok = 1;
		}
	}
	for (uint32_t i = 0u; i < th_cnt; i++) sys2(-18, stask, ((uint32_t *)th_arr_va)[i]);
	sys3(-12, stask, th_arr_va, 4096u);
	sys2(-18, stask, ctask);
	if (!inj_ok) {
		(void)sys3e(37, (uint32_t)cpid, 9u, 1u);
		sys1(6, (uint32_t)pfds[0]);
		return 0xb5;
	}

	(void)sys3e(37, (uint32_t)cpid, 31u /* SIGUSR2 */, 1u);
	if (sys3e(37, (uint32_t)cpid, 19u /* SIGCONT */, 1u) != 0) {
		(void)sys3e(37, (uint32_t)cpid, 9u, 1u);
		sys1(6, (uint32_t)pfds[0]);
		return 0xb5;
	}

	char pipe_rx[16];
	memset(pipe_rx, 0, sizeof(pipe_rx));
	int prn = sys3e(3, (uint32_t)pfds[0], (uint32_t)pipe_rx, 14u);
	sys1(6, (uint32_t)pfds[0]);
	if (prn != 14 || !s_memeq436(pipe_rx, "FP450_PIPE_OK!", 14u)) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4501 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "spw_vfp", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4502;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4503 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4500u + s;
		uint32_t b = 0xbb50u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_fma = 0ull, rx_bpf = 0ull, rx_fs = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SV450", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfp_fma_hi", &vt, &rx_fma, 0, 0) != 0 || vt != 1u || rx_fma != 0x40bc9900ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bpf_recv", &vt, &rx_bpf, 0, 0) != 0 || vt != 1u || rx_bpf < 2ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fs_cnt", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs < 3ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4504;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x7f) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/spw450_dir/in.dat");
	(void)sys1(137, (uint32_t)"/tmp/spw450_dir");
	(void)sys1(10, (uint32_t)"/tmp/spw_vfp450");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SPAWNFA_VFP_NEON_OK!");
	return 0xbe;
}


/* #451: Cross-Task Mach mach_vm_remap_external (MIG 4813, 32-bit kernel 4B mach_vm_address_t -> 76B req / 48B rep) */
static __attribute__((noinline)) int mig_vm_remap451(
    uint32_t target_task, uint32_t reply_port, uint32_t src_task,
    uint32_t src_addr, uint32_t size, int copy_flag,
    uint32_t *out_addr, int32_t *out_cur_prot, int32_t *out_max_prot) {
	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 st;
		uint8_t ndr[8];
		uint32_t target_address;
		uint32_t size;
		uint32_t mask;
		int32_t flags;
		uint32_t src_address;
		int32_t copy;
		int32_t inheritance;
	} req;
	struct {
		struct mach_hdr32 h;
		uint8_t ndr[8];
		int32_t ret;
		uint32_t target_address;
		int32_t cur_prot;
		int32_t max_prot;
		uint8_t tr[24];
	} rep;
	#pragma pack(pop)
	_Static_assert(sizeof(req) == 76, "MIG 4813 32-bit kernel request size must be 76 bytes");
	memset(&req, 0, sizeof(req));
	memset(&rep, 0, sizeof(rep));
	req.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	req.h.msgh_size = 76u;
	req.h.msgh_remote_port = target_task;
	req.h.msgh_local_port = reply_port;
	req.h.msgh_id = 4813;
	req.desc_cnt = 1u;
	req.st.name = src_task;
	req.st.disposition = 19u /* MACH_MSG_TYPE_COPY_SEND */;
	req.st.type = 0u /* MACH_MSG_PORT_DESCRIPTOR */;
	req.ndr[4] = 1u;
	req.target_address = 0u;
	req.size = size;
	req.mask = 0u;
	req.flags = 1 /* VM_FLAGS_ANYWHERE */;
	req.src_address = src_addr;
	req.copy = copy_flag;
	req.inheritance = 0 /* VM_INHERIT_SHARE */;
	if (mach_msg7(&req, 1u, 76u, 0u, 0u, 0u, 0u) != 0) return -1;
	if (mach_msg7(&rep, 0x102u, 0u, sizeof(rep), reply_port, 2000u, 0u) != 0) return -2;
	if (rep.h.msgh_id != 4913 || rep.ret != 0 || rep.target_address == 0u) return -3;
	*out_addr = rep.target_address;
	*out_cur_prot = rep.cur_prot;
	*out_max_prot = rep.max_prot;
	return 0;
}

static __attribute__((noinline)) int run_excpmtu459(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/icmp6_pset458");
	(void)sys1(10, (uint32_t)"/tmp/exc_pmtu459");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/exc_pmtu459", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_exc_pmtu459_zrle, (uint32_t)sizeof(g_exc_pmtu459_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_exc_pmtu459_zrle, (uint32_t)sizeof(g_exc_pmtu459_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/exc_pmtu459", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/exc_pmtu459", "--excpmtu-459", (char *)0 };
	char *cev[2] = { "EXCPMTU_ENV=459", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/exc_pmtu459", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4591 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "exc_pmtu", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4592;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4593 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4590u + s;
		uint32_t b = 0xd459u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_ec = 0ull, rx_pm = 0ull, rx_sm = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "EP459", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "exc_cnt", &vt, &rx_ec, 0, 0) != 0 || vt != 1u || rx_ec != 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pmtu", &vt, &rx_pm, 0, 0) != 0 || vt != 1u || rx_pm != 1360ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ssm_mask", &vt, &rx_sm, 0, 0) != 0 || vt != 1u || rx_sm != 0x3full) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4594;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x88) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/exc_pmtu459");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MACH_EXC_SEMA_PMTU459_OK!");
	return 0xc7;
}

static __attribute__((noinline)) int run_icmp6pset458(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Platform-binary supervisor check: /bin/sysinfo (CS_PLATFORM_BINARY) passes permission gate (not -EPERM) */
	int32_t dummy_fsid[2] = { 0x4580458, 0x4580458 };
	uint64_t dummy_ino = 2ull;
	int plat_rc = sys3e(479 /* SYS_openbyid_np */, (uint32_t)dummy_fsid, (uint32_t)&dummy_ino, 0u);
	if (plat_rc >= 0 || plat_rc == -1 /* must NOT fail with EPERM */) {
		return 0xb2;
	}

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/raw6_port457");
	(void)sys1(10, (uint32_t)"/tmp/icmp6_pset458_unent");
	(void)sys1(10, (uint32_t)"/tmp/icmp6_pset458");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	/* Unentitled non-platform binary check: ad-hoc signed WITHOUT com.apple.private.vfs.open-by-id MUST get -EPERM (-1) -> exit 0x4f */
	{
		static const char k_xml_unent[] =
			"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
			"<plist version=\"1.0\"><dict><key>com.apple.msm8909.sec440</key><true/></dict></plist>";
		int uw = sys3e(5, (uint32_t)"/tmp/icmp6_pset458_unent", 0x0601u, 0755u);
		if (uw < 0 || write_all(uw, (const char *)g_zrle_buf, (int)unpack_zrle(g_icmp6_pset458_zrle, (uint32_t)sizeof(g_icmp6_pset458_zrle))) < 0) return 0xb3;
		sys1(6, (uint32_t)uw);
		uint8_t u_cdh[20];
		memset(u_cdh, 0, sizeof(u_cdh));
		uint32_t u_cslen = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle(g_icmp6_pset458_zrle, (uint32_t)sizeof(g_icmp6_pset458_zrle)), k_xml_unent, (uint32_t)(sizeof(k_xml_unent) - 1u), u_cdh);
		if (u_cslen == 0u) return 0xb3;
		int ur = sys3e(5, (uint32_t)"/tmp/icmp6_pset458_unent", 0u, 0u);
		if (ur < 0) return 0xb3;
		(void)sys3e(92, (uint32_t)ur, 2u, 1u);
		struct user32_fsignatures440 ufs;
		ufs.fs_file_start = 0ull;
		ufs.fs_blob_start = (uint32_t)g_cs_superblob440;
		ufs.fs_blob_size = u_cslen;
		if (sys3e(92, (uint32_t)ur, 59u, (uint32_t)&ufs) != 0) { sys1(6, (uint32_t)ur); return 0xb3; }
		int upid = 0;
		char *uav[3] = { "/tmp/icmp6_pset458_unent", "--unent458", (char *)0 };
		char *uev[2] = { "ICMP6PSET_ENV=458", (char *)0 };
		int urc = sys5_errno(244, (uint32_t)&upid, (uint32_t)"/tmp/icmp6_pset458_unent", 0u, (uint32_t)uav, (uint32_t)uev);
		sys1(6, (uint32_t)ur);
		if (urc != 0 || upid <= 2) { (void)sys1(10, (uint32_t)"/tmp/icmp6_pset458_unent"); return 0xb3; }
		int ust = -1;
		int uw_pid = sys4(7 /* SYS_wait4 */, (uint32_t)upid, (uint32_t)&ust, 0u, 0u);
		(void)sys1(10, (uint32_t)"/tmp/icmp6_pset458_unent");
		if (uw_pid != upid || (ust & 0x7f) != 0 || ((ust >> 8) & 0xff) != 0x4f) return 0xb3;
	}

	int pbin_w = sys3e(5, (uint32_t)"/tmp/icmp6_pset458", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_icmp6_pset458_zrle, (uint32_t)sizeof(g_icmp6_pset458_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_icmp6_pset458_zrle, (uint32_t)sizeof(g_icmp6_pset458_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/icmp6_pset458", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/icmp6_pset458", "--icmp6pset-458", (char *)0 };
	char *cev[2] = { "ICMP6PSET_ENV=458", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/icmp6_pset458", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4581 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "icmp6_pset", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4582;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4583 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4580u + s;
		uint32_t b = 0xd458u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_cm = 0ull, rx_idrn = 0ull, rx_ps = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "IP458", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cmsg_mask", &vt, &rx_cm, 0, 0) != 0 || vt != 1u || rx_cm != 0xfull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "openbyid_rn", &vt, &rx_idrn, 0, 0) != 0 || vt != 1u || rx_idrn != 26ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pset_cnt", &vt, &rx_ps, 0, 0) != 0 || vt != 1u || rx_ps != 2ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4584;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x87) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/icmp6_pset458");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("ICMPV6_FILTER_HOPOPTS_DSTOPTS_OK!");
	return 0xc6;
}

static __attribute__((noinline)) int run_raw6port457(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/esp6_fd456");
	(void)sys1(10, (uint32_t)"/tmp/raw6_port457");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/raw6_port457", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_raw6_port457_zrle, (uint32_t)sizeof(g_raw6_port457_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_raw6_port457_zrle, (uint32_t)sizeof(g_raw6_port457_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/raw6_port457", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/raw6_port457", "--raw6port-457", (char *)0 };
	char *cev[2] = { "RAW6PORT_ENV=457", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/raw6_port457", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 5000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4571 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "raw6_port", 9u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4572;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4573 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4570u + s;
		uint32_t b = 0xd457u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_frags = 0ull, rx_dnr = 0ull, rx_ipc = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "RP457", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "frag_cnt", &vt, &rx_frags, 0, 0) != 0 || vt != 1u || rx_frags < 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dnr_total", &vt, &rx_dnr, 0, 0) != 0 || vt != 1u || rx_dnr < 1ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ipc_inuse", &vt, &rx_ipc, 0, 0) != 0 || vt != 1u || rx_ipc < 3ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4574;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x86) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/raw6_port457");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("IPV6_RAWCSUM_FRAG4K_OFD_OK!");
	return 0xc5;
}

static __attribute__((noinline)) int run_esp6fd456(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pktap_ah455");
	(void)sys1(10, (uint32_t)"/tmp/esp6_fd456");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/esp6_fd456", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_esp6_fd456_zrle, (uint32_t)sizeof(g_esp6_fd456_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_esp6_fd456_zrle, (uint32_t)sizeof(g_esp6_fd456_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/esp6_fd456", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/esp6_fd456", "--esp6fd-456", (char *)0 };
	char *cev[2] = { "ESP6FD_ENV=456", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/esp6_fd456", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 5000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4561 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "esp6_fd", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4562;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4563 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4560u + s;
		uint32_t b = 0xd456u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_spi = 0ull, rx_wlen = 0ull, rx_fdc = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "EF456", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "esp6_spi", &vt, &rx_spi, 0, 0) != 0 || vt != 1u || rx_spi < 0x4560ull || rx_spi > 0x456full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "esp6_wire_len", &vt, &rx_wlen, 0, 0) != 0 || vt != 1u || rx_wlen < 96ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fd_cnt", &vt, &rx_fdc, 0, 0) != 0 || vt != 1u || rx_fdc < 4ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4564;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x85) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/esp6_fd456");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("IPV6_ESP256_IKEV2_SADB_OK!");
	return 0xc4;
}

static __attribute__((noinline)) int run_pktapah455(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/ipsec_zone454");
	(void)sys1(10, (uint32_t)"/tmp/pktap_ah455");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/pktap_ah455", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_pktap_ah455_zrle, (uint32_t)sizeof(g_pktap_ah455_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_pktap_ah455_zrle, (uint32_t)sizeof(g_pktap_ah455_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/pktap_ah455", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/pktap_ah455", "--pktapah-455", (char *)0 };
	char *cev[2] = { "PKTAPAH_ENV=455", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/pktap_ah455", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 5000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4551 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "pktap_ah", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4552;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4553 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4550u + s;
		uint32_t b = 0xd455u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_ah = 0ull, rx_pk = 0ull, rx_tc = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PA455", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ah_wire_len", &vt, &rx_ah, 0, 0) != 0 || vt != 1u || rx_ah < 72ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pktap_len", &vt, &rx_pk, 0, 0) != 0 || vt != 1u || rx_pk < 210ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "thr_cnt", &vt, &rx_tc, 0, 0) != 0 || vt != 1u || rx_tc < 1ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4554;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x84) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/pktap_ah455");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PKTAP_IPSEC_AH_MPTCP_OK!");
	return 0xc3;
}

static __attribute__((noinline)) int run_ipsec454(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pflog_bond453");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/ipsec_zone454", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_ipsec_zone454_zrle, (uint32_t)sizeof(g_ipsec_zone454_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_ipsec_zone454_zrle, (uint32_t)sizeof(g_ipsec_zone454_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/ipsec_zone454", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/ipsec_zone454", "--ipseczone-454", (char *)0 };
	char *cev[2] = { "IPSECZONE_ENV=454", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/ipsec_zone454", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 5000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4541 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "ipsec_zone", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4542;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4543 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4540u + s;
		uint32_t b = 0xd454u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_ewlen = 0ull, rx_lg = 0ull, rx_zc = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "IZ454", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "esp_wire_len", &vt, &rx_ewlen, 0, 0) != 0 || vt != 1u || rx_ewlen < 84ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "lockgrp_cnt", &vt, &rx_lg, 0, 0) != 0 || vt != 1u || rx_lg < 20ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "zone_cnt", &vt, &rx_zc, 0, 0) != 0 || vt != 1u || rx_zc < 30ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4544;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x83) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/ipsec_zone454");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("IPSEC_ESP_PFKEYV2_OK!");
	return 0xc2;
}

static __attribute__((noinline)) int run_pflogbond(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pflog_bond453");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/pflog_bond453", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_pflog_bond453_zrle, (uint32_t)sizeof(g_pflog_bond453_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_pflog_bond453_zrle, (uint32_t)sizeof(g_pflog_bond453_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/pflog_bond453", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/pflog_bond453", "--pflog-bond-453", (char *)0 };
	char *cev[2] = { "PFLOGBOND_ENV=453", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/pflog_bond453", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 5000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4531 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "pflog_bond", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4532;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4533 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4530u + s;
		uint32_t b = 0xd453u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_bsel = 0ull, rx_ticks = 0ull, rx_usage = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PB453", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bond_sel", &vt, &rx_bsel, 0, 0) != 0 || vt != 1u || rx_bsel != 1ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cpu_ticks", &vt, &rx_ticks, 0, 0) != 0 || vt != 1u || rx_ticks == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "self_usage", &vt, &rx_usage, 0, 0) != 0 || vt != 1u || rx_usage == 0ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4534;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x82) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/pflog_bond453");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PFLOG_BOND8023AD_OK!");
	return 0xc1;
}

static __attribute__((noinline)) int run_rrgifclk(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/rr_gif452");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int rbin_w = sys3e(5, (uint32_t)"/tmp/rr_gif452", 0x0601u, 0755u);
	if (rbin_w < 0 || write_all(rbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_rr_gif452_zrle, (uint32_t)sizeof(g_rr_gif452_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)rbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_rr_gif452_zrle, (uint32_t)sizeof(g_rr_gif452_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int rbin = sys3e(5, (uint32_t)"/tmp/rr_gif452", 0u, 0u);
	if (rbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)rbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)rbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)rbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)rbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)rbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)rbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/rr_gif452", "--rr-gif-452", (char *)0 };
	char *cev[2] = { "RRGIF_ENV=452", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/rr_gif452", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)rbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4521 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "rr_gif", 6u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4522;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4523 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4520u + s;
		uint32_t b = 0xd452u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_rr = 0ull, rx_gif = 0ull, rx_clk = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "RG452", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "rr_rec", &vt, &rx_rr, 0, 0) != 0 || vt != 1u || rx_rr != 0x0452ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gif_bpf", &vt, &rx_gif, 0, 0) != 0 || vt != 1u || rx_gif < 60ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "clk_res", &vt, &rx_clk, 0, 0) != 0 || vt != 1u || rx_clk == 0ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4524;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x81) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/rr_gif452");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("RESTARTABLE_GIF6IN4_OK!");
	return 0xc0;
}

static __attribute__((noinline)) int run_fsevmvlan(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Phase A: Cross-Task Zero-Copy Mach mach_vm_remap_external (MIG 4813) + SYS_task_read_for_pid (539) */
	int c2p[2] = { -1, -1 }, p2c[2] = { -1, -1 };
	if (sys_pipe_pair450(c2p) != 0 || sys_pipe_pair450(p2c) != 0) return 0xb1;
	int32_t ic_rm = 0;
	int rm_pid = sys_fork_pair(&ic_rm);
	if (rm_pid < 0) return 0xb1;
	if (ic_rm) {
		sys1(6, (uint32_t)c2p[0]);
		sys1(6, (uint32_t)p2c[1]);
		uint32_t ctk = (uint32_t)sys0(-28);
		uint32_t cva = 0u;
		if (sys4(-10, ctk, (uint32_t)&cva, 4096u, 1u) != 0 || cva == 0u) sys1(1, 0xe1);
		volatile uint32_t *cp = (volatile uint32_t *)cva;
		cp[0] = 0x451cafe1u;
		cp[1] = (uint32_t)sys0(20);
		cp[16] = 0x11111111u;
		if (write_all(c2p[1], (const char *)&cva, 4) < 0) sys1(1, 0xe2);
		uint8_t go = 0u;
		if (sys3(3, (uint32_t)p2c[0], (uint32_t)&go, 1u) != 1 || go != 0x5au) sys1(1, 0xe3);
		/* Observe zero-copy physical page write performed directly in parent's remapped VA! */
		if (cp[16] != 0x451beef2u) sys1(1, 0xe4);
		cp[0] = 0x451daad3u;
		sys1(6, (uint32_t)c2p[1]);
		sys1(6, (uint32_t)p2c[0]);
		sys1(1, 0x4c);
	}
	sys1(6, (uint32_t)c2p[1]);
	sys1(6, (uint32_t)p2c[0]);
	uint32_t child_va = 0u;
	if (sys3(3, (uint32_t)c2p[0], (uint32_t)&child_va, 4u) != 4 || child_va == 0u) {
		sys1(6, (uint32_t)c2p[0]); sys1(6, (uint32_t)p2c[1]); return 0xb2;
	}
	uint32_t tread_port = 0u, ctask_port = 0u;
	if (sys3e(539 /* SYS_task_read_for_pid */, stask, (uint32_t)rm_pid, (uint32_t)&tread_port) != 0 ||
	    tread_port == 0u || tread_port == stask ||
	    sys3(-45 /* task_for_pid */, stask, (uint32_t)rm_pid, (uint32_t)&ctask_port) != 0 ||
	    ctask_port == 0u) {
		sys1(6, (uint32_t)c2p[0]); sys1(6, (uint32_t)p2c[1]); return 0xb2;
	}
	uint32_t sh_va = 0u, cow_va = 0u;
	int32_t sh_cur = 0, sh_max = 0, cow_cur = 0, cow_max = 0;
	if (mig_vm_remap451(stask, sreply, ctask_port, child_va, 4096u, 0 /* copy=FALSE: live shared */, &sh_va, &sh_cur, &sh_max) != 0 ||
	    (sh_cur & 3) != 3 || (sh_max & 3) != 3 ||
	    mig_vm_remap451(stask, sreply, ctask_port, child_va, 4096u, 1 /* copy=TRUE: CoW snapshot */, &cow_va, &cow_cur, &cow_max) != 0) {
		sys1(6, (uint32_t)c2p[0]); sys1(6, (uint32_t)p2c[1]); return 0xb3;
	}
	volatile uint32_t *shp = (volatile uint32_t *)sh_va;
	volatile uint32_t *cowp = (volatile uint32_t *)cow_va;
	if (shp[0] != 0x451cafe1u || shp[1] != (uint32_t)rm_pid || cowp[0] != 0x451cafe1u) {
		sys1(6, (uint32_t)c2p[0]); sys1(6, (uint32_t)p2c[1]); return 0xb3;
	}
	shp[16] = 0x451beef2u;
	uint8_t wake_b = 0x5au;
	(void)write_all(p2c[1], (const char *)&wake_b, 1);
	sys1(6, (uint32_t)c2p[0]);
	sys1(6, (uint32_t)p2c[1]);

	int rm_st = 0;
	if (sys4(7, (uint32_t)rm_pid, (uint32_t)&rm_st, 0u, 0u) != rm_pid ||
	    ((rm_st >> 8) & 0xff) != 0x4c ||
	    shp[0] != 0x451daad3u /* zero-copy shared page reflects child's post-wake write! */ ||
	    cowp[0] != 0x451cafe1u /* CoW remapped page remained isolated! */) {
		return 0xb3;
	}
	sys3(-12, stask, sh_va, 4096u);
	sys3(-12, stask, cow_va, 4096u);
	sys2(-18, stask, tread_port);
	sys2(-18, stask, ctask_port);

	/* Phase B: Stage & Code-Sign /tmp/fse_vlan451 PIE Daemon */
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/fse_vlan451");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int fbin_w = sys3e(5, (uint32_t)"/tmp/fse_vlan451", 0x0601u, 0755u);
	if (fbin_w < 0 || write_all(fbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_fse_vlan451_zrle, (uint32_t)sizeof(g_fse_vlan451_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)fbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_fse_vlan451_zrle, (uint32_t)sizeof(g_fse_vlan451_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int fbin = sys3e(5, (uint32_t)"/tmp/fse_vlan451", 0u, 0u);
	if (fbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)fbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)fbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)fbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)fbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)fbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)fbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/fse_vlan451", "--fse-vlan-451", (char *)0 };
	char *cev[2] = { "FSEVLAN_ENV=451", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/fse_vlan451", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)fbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 4000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4511 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "fse_vlan", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4512;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4513 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4510u + s;
		uint32_t b = 0xcc51u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_fse = 0ull, rx_sf = 0ull, rx_ntp = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "FV451", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fse_cnt", &vt, &rx_fse, 0, 0) != 0 || vt != 1u || rx_fse < 3ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sf_sent", &vt, &rx_sf, 0, 0) != 0 || vt != 1u || rx_sf != 151ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ntp_tol", &vt, &rx_ntp, 0, 0) != 0 || vt != 1u || rx_ntp == 0ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4514;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x80) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/fse_vlan451");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("FSEVENTS_FDESC_OK!");
	return 0xbf;
}

static __attribute__((noinline)) int run_psemmsf460(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/exc_pmtu459");
	(void)sys1(10, (uint32_t)"/tmp/psem_msf460");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int pbin_w = sys3e(5, (uint32_t)"/tmp/psem_msf460", 0x0601u, 0755u);
	if (pbin_w < 0 || write_all(pbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_psem_msf460_zrle, (uint32_t)sizeof(g_psem_msf460_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)pbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_psem_msf460_zrle, (uint32_t)sizeof(g_psem_msf460_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int pbin = sys3e(5, (uint32_t)"/tmp/psem_msf460", 0u, 0u);
	if (pbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)pbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)pbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)pbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)pbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/psem_msf460", "--psemmsf-460", (char *)0 };
	char *cev[2] = { "PSEMMSF_ENV=460", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/psem_msf460", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)pbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4601 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "psem_msf", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4602;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4603 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4600u + s;
		uint32_t b = 0xd460u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_ab = 0ull, rx_mc = 0ull, rx_ms = 0ull, rx_ps = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PM460", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "abrt_rc", &vt, &rx_ab, 0, 0) != 0 || vt != 1u || rx_ab != 0x10004005ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mcast6_in", &vt, &rx_mc, 0, 0) != 0 || vt != 1u || rx_mc == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "msf_mask", &vt, &rx_ms, 0, 0) != 0 || vt != 1u || rx_ms != 0x1full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "psem_ok", &vt, &rx_ps, 0, 0) != 0 || vt != 1u || rx_ps != 1ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4604;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x89) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/psem_msf460");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PSEM_THRACT_MSFILTER460_OK!");
	return 0xc8;
}

static __attribute__((noinline)) int run_tknqos461(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/psem_msf460");
	(void)sys1(10, (uint32_t)"/tmp/tkn_qos461");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int tbin_w = sys3e(5, (uint32_t)"/tmp/tkn_qos461", 0x0601u, 0755u);
	if (tbin_w < 0 || write_all(tbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_tkn_qos461_zrle, (uint32_t)sizeof(g_tkn_qos461_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)tbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_tkn_qos461_zrle, (uint32_t)sizeof(g_tkn_qos461_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int tbin = sys3e(5, (uint32_t)"/tmp/tkn_qos461", 0u, 0u);
	if (tbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)tbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)tbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)tbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)tbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)tbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)tbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/tkn_qos461", "--tknqos-461", (char *)0 };
	char *cev[2] = { "TKNQOS_ENV=461", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/tkn_qos461", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)tbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4611 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "tkn_qos", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4612;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4613 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4610u + s;
		uint32_t b = 0xd461u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_pg = 0ull, rx_qm = 0ull, rx_td = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "TQ461", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "purg_sz", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg < 16384ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "qos_mask", &vt, &rx_qm, 0, 0) != 0 || vt != 1u || rx_qm != 0x0full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tok_dead", &vt, &rx_td, 0, 0) != 0 || vt != 1u || rx_td != 56ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4614;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x8a) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/tkn_qos461");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("IDTOK_SUSP2_PURGABLE461_OK!");
	return 0xc9;
}

static __attribute__((noinline)) int run_tcppol462(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/tkn_qos461");
	(void)sys1(10, (uint32_t)"/tmp/tcp_pol462");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int tbin_w = sys3e(5, (uint32_t)"/tmp/tcp_pol462", 0x0601u, 0755u);
	if (tbin_w < 0 || write_all(tbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_tcp_pol462_zrle, (uint32_t)sizeof(g_tcp_pol462_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)tbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_tcp_pol462_zrle, (uint32_t)sizeof(g_tcp_pol462_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int tbin = sys3e(5, (uint32_t)"/tmp/tcp_pol462", 0u, 0u);
	if (tbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)tbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)tbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)tbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)tbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)tbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)tbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/tcp_pol462", "--tcppol-462", (char *)0 };
	char *cev[2] = { "TCPPOL_ENV=462", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/tcp_pol462", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)tbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4621 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "tcp_pol", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4622;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4623 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4620u + s;
		uint32_t b = 0xd462u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_df = 0ull, rx_mtu = 0ull, rx_tm = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "TP462", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "defunct_ok", &vt, &rx_df, 0, 0) != 0 || vt != 1u || rx_df != 3ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "if2_lo_mtu", &vt, &rx_mtu, 0, 0) != 0 || vt != 1u || rx_mtu != 16384ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tcp_mask", &vt, &rx_tm, 0, 0) != 0 || vt != 1u || rx_tm != 0x0full) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4624;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x8b) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/tcp_pol462");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("TASKPOL_PIDSUSP_SWAPG462_OK!");
	return 0xca;
}

static __attribute__((noinline)) int run_nagkev463(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/tcp_pol462");
	(void)sys1(10, (uint32_t)"/tmp/nag_kev463");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int nbin_w = sys3e(5, (uint32_t)"/tmp/nag_kev463", 0x0601u, 0755u);
	if (nbin_w < 0 || write_all(nbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_nag_kev463_zrle, (uint32_t)sizeof(g_nag_kev463_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)nbin_w);

	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob440(g_zrle_buf, unpack_zrle(g_nag_kev463_zrle, (uint32_t)sizeof(g_nag_kev463_zrle)), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int nbin = sys3e(5, (uint32_t)"/tmp/nag_kev463", 0u, 0u);
	if (nbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)nbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)nbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)nbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)nbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)nbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)nbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/nag_kev463", "--nagkev-463", (char *)0 };
	char *cev[2] = { "NAGKEV_ENV=463", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/nag_kev463", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)nbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4631 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "nag_kev", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4632;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4633 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4630u + s;
		uint32_t b = 0xd463u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_km = 0ull, rx_nm = 0ull, rx_pm = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "NK463", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "kev_mask", &vt, &rx_km, 0, 0) != 0 || vt != 1u || rx_km != 0x0full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "notif_mask", &vt, &rx_nm, 0, 0) != 0 || vt != 1u || rx_nm != 7ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "page_mask", &vt, &rx_pm, 0, 0) != 0 || vt != 1u || rx_pm != 5ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4634;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x8c) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/nag_kev463");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("NETAGENT_KEV_NECPMATCH463_OK!");
	return 0xcb;
}

static __attribute__((noinline)) int run_vchtrk464(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Unentitled platform process must be denied SYS_tracker_action (546) with -EPERM (-1) */
	uint8_t gate_buf[64];
	memset(gate_buf, 0, sizeof(gate_buf));
	if (sys3e(546 /* SYS_tracker_action */, 3u /* DUMP_ALL */, (uint32_t)gate_buf, sizeof(gate_buf)) != -1 /* -EPERM */) {
		return 0xb2;
	}

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/nag_kev463");
	(void)sys1(10, (uint32_t)"/tmp/vch_trk464");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int vbin_w = sys3e(5, (uint32_t)"/tmp/vch_trk464", 0x0601u, 0755u);
	if (vbin_w < 0 || write_all(vbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_vch_trk464_zrle, (uint32_t)sizeof(g_vch_trk464_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)vbin_w);

	static const char k_trk_xml464[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict><key>com.apple.msm8909.vch464</key><true/><key>com.apple.private.ip-domain-table</key><true/></dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle(g_vch_trk464_zrle, (uint32_t)sizeof(g_vch_trk464_zrle)),
	                                               k_trk_xml464, (uint32_t)(sizeof(k_trk_xml464) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int vbin = sys3e(5, (uint32_t)"/tmp/vch_trk464", 0u, 0u);
	if (vbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)vbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)vbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)vbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)vbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)vbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)vbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/vch_trk464", "--vchtrk-464", (char *)0 };
	char *cev[2] = { "VCHTRK_ENV=464", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/vch_trk464", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)vbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4641 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "vch_trk", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4642;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4643 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4640u + s;
		uint32_t b = 0xd464u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_tc = 0ull, rx_vm = 0ull, rx_rm = 0ull, rx_fm = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "VT464", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "trk_cnt", &vt, &rx_tc, 0, 0) != 0 || vt != 1u || rx_tc != 2ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vch_mask", &vt, &rx_vm, 0, 0) != 0 || vt != 1u || rx_vm != 0x3full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "reg_mask", &vt, &rx_rm, 0, 0) != 0 || vt != 1u || rx_rm != 0x1full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs_mask", &vt, &rx_fm, 0, 0) != 0 || vt != 1u || rx_fm != 0x1full) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4644;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x8d) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/vch_trk464");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("VOUCHER_TRACKER_PORTS3_464_OK!");
	return 0xcc;
}

static __attribute__((noinline)) int run_clkpset465(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Supervisor gate: SYS_fdatasync (187) on invalid fd must return -EBADF (-9) */
	if (sys3e(187 /* SYS_fdatasync */, 0xffffffffu, 0u, 0u) != -9) {
		return 0xb2;
	}

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/vch_trk464");
	(void)sys1(10, (uint32_t)"/tmp/clk_pset465");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int cbin_w = sys3e(5, (uint32_t)"/tmp/clk_pset465", 0x0601u, 0755u);
	if (cbin_w < 0 || write_all(cbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_clk_pset465_zrle, (uint32_t)sizeof(g_clk_pset465_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)cbin_w);

	static const char k_cp_xml465[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cp465</key><true/>"
		"<key>com.apple.private.xpc.launchd.event-monitor</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle(g_clk_pset465_zrle, (uint32_t)sizeof(g_clk_pset465_zrle)),
	                                               k_cp_xml465, (uint32_t)(sizeof(k_cp_xml465) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int cbin = sys3e(5, (uint32_t)"/tmp/clk_pset465", 0u, 0u);
	if (cbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)cbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)cbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)cbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)cbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)cbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)cbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/clk_pset465", "--clkpset-465", (char *)0 };
	char *cev[2] = { "CLKPSET_ENV=465", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/clk_pset465", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)cbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4651 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CLKPSET_465", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4652;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4653 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4650u + s;
		uint32_t b = 0xd465u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_wq = 0ull, rx_av = 0ull, rx_cs = 0ull, rx_tb = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CP465", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "avail_mb", &vt, &rx_av, 0, 0) != 0 || vt != 1u || rx_av < 32ull || rx_av > 2048ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "clk_smp", &vt, &rx_cs, 0, 0) != 0 || vt != 1u || rx_cs != 0x1f1full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "trap_bsd", &vt, &rx_tb, 0, 0) != 0 || vt != 1u || rx_tb != 0x1f1full) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4654;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x8e) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/clk_pset465");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("CLOCK_PSET_ACTIVITY465_OK!");
	return 0xcd;
}

static __attribute__((noinline)) int run_dbgzone466(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Supervisor gates: SYS_log_data (533) -> -EPERM (-1) for non-DriverKit; SYS_debug_syscall_reject (547) -> -ENOTSUP (-45) on RELEASE */
	static const char k_log466[] = "DZ466";
	if (sys4e(533 /* SYS_log_data */, 0u, 0u, (uint32_t)k_log466, 5u) != -1 ||
	    sys3e(547 /* SYS_debug_syscall_reject */, 0u, 0u, 0u) != -45) {
		return 0xb2;
	}

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/clk_pset465");
	(void)sys1(10, (uint32_t)"/tmp/dbg_zone466");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/dbg_zone466", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle(g_dbg_zone466_zrle, (uint32_t)sizeof(g_dbg_zone466_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_dz_xml466[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.dz466</key><true/>"
		"<key>com.apple.private.xpc.launchd.event-monitor</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle(g_dbg_zone466_zrle, (uint32_t)sizeof(g_dbg_zone466_zrle)),
	                                               k_dz_xml466, (uint32_t)(sizeof(k_dz_xml466) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/dbg_zone466", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)dbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)dbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)dbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/dbg_zone466", "--dbgzone-466", (char *)0 };
	char *cev[2] = { "DBGZONE_ENV=466", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/dbg_zone466", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4661 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "DBGZONE_466", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4662;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4663 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4660u + s;
		uint32_t b = 0xd466u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pg = 0ull, rx_vmp = 0ull, rx_wq = 0ull, rx_zkb = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "DZ466", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "page_sz", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 4096ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vm_pages", &vt, &rx_vmp, 0, 0) != 0 || vt != 1u || rx_vmp < 512ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "zone_kb", &vt, &rx_zkb, 0, 0) != 0 || vt != 1u || rx_zkb < 4ull) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4664;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x8f) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/dbg_zone466");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PORTTRAP_ZONE_WAITID466_OK!");
	return 0xce;
}

static __attribute__((noinline)) int run_ipcspace467(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Supervisor gates: SYS_thread_selfcounts (186) -> -ENOTSUP (-45) on !CONFIG_MONOTONIC; SYS_exchangedata (223) -> -ENOENT (-2) */
	(void)sys1(10, (uint32_t)"/tmp/nx_a467");
	(void)sys1(10, (uint32_t)"/tmp/nx_b467");
	if (sys3e(186 /* SYS_thread_selfcounts */, 0u, 0u, 0u) != -45 ||
	    sys3e(223 /* SYS_exchangedata */, (uint32_t)"/tmp/nx_a467", (uint32_t)"/tmp/nx_b467", 0u) != -2) {
		return 0xb2;
	}

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/dbg_zone466");
	(void)sys1(10, (uint32_t)"/tmp/ipc_space467");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/ipc_space467", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_ipc_space467_zrle, (uint32_t)sizeof(g_ipc_space467_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_is_xml467[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.is467</key><true/>"
		"<key>com.apple.private.xpc.launchd.event-monitor</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_ipc_space467_zrle, (uint32_t)sizeof(g_ipc_space467_zrle)),
	                                               k_is_xml467, (uint32_t)(sizeof(k_is_xml467) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/ipc_space467", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u) { sys1(6, (uint32_t)dbin); return 0xb6; }
	if (sys4(-21, stask, bs_port, bs_port, 20u) != 0) { sys1(6, (uint32_t)dbin); return 0xb6; }
	if (mig_set_bootstrap_port(stask, sreply, bs_port) != 0) { sys1(6, (uint32_t)dbin); return 0xb6; }

	int cpid = 0;
	char *cav[3] = { "/tmp/ipc_space467", "--ipcspace-467", (char *)0 };
	char *cev[2] = { "IPCSPACE_ENV=467", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/ipc_space467", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 15000u, 0u) != 0) return 0xb7;
	if (reg_rx.h.msgh_id != 0x4671 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) return 0xb7;
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "IPCSPACE_467", 12u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4672;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0) return 0xb9;
	if (rpc_p.h.msgh_id != 0x4673 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) return 0xb9;

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4670u + s;
		uint32_t b = 0xe467u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ipc = 0ull, rx_mnt = 0ull, rx_tid = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "IS467", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ipc_slots", &vt, &rx_ipc, 0, 0) != 0 || vt != 1u || rx_ipc < 16ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mounts", &vt, &rx_mnt, 0, 0) != 0 || vt != 1u || rx_mnt < 2ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tid", &vt, &rx_tid, 0, 0) != 0 || vt != 1u || rx_tid < 1ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4674;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x90) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/ipc_space467");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PORTQOS_SPACE_DYLDN467_OK!");
	return 0xcf;
}

static __attribute__((noinline)) int run_kdbgext468(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	/* Supervisor gates: SYS_setsgroups (287) -> -ENOTSUP (-45); SYS_setwgroups (289) -> -ENOTSUP (-45) */
	if (sys3e(287 /* SYS_setsgroups */, 0u, 0u, 0u) != -45 ||
	    sys3e(289 /* SYS_setwgroups */, 0u, 0u, 0u) != -45) {
		return 0xb2;
	}

	/* Enable 4-core kdebug trace buffers so kdebug_typefilter (177), kdebug_trace_string (178), & kdebug_trace64 (179) run live */
	(void)kdbg_sysctl436(7 /* KERN_KDREMOVE */, 0, 0, 0, 0);
	if (kdbg_sysctl436(4 /* KERN_KDSETBUF */, 4096, 1, 0, 0) != 0 ||
	    kdbg_sysctl436(6 /* KERN_KDSETUP */, 0, 0, 0, 0) != 0 ||
	    kdbg_sysctl436(3 /* KERN_KDENABLE */, 1 /* KDEBUG_ENABLE_TRACE */, 1, 0, 0) != 0) {
		(void)kdbg_sysctl436(7, 0, 0, 0, 0);
		return 0xb3;
	}

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/ipc_space467");
	(void)sys1(10, (uint32_t)"/tmp/kdbg_ext468");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb4; }
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb4; }
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/kdbg_ext468", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_kdbg_ext468_zrle, (uint32_t)sizeof(g_kdbg_ext468_zrle))) < 0) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb4; }
	sys1(6, (uint32_t)dbin_w);

	static const char k_ke_xml468[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.ke468</key><true/>"
		"<key>com.apple.private.record_system_event</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_kdbg_ext468_zrle, (uint32_t)sizeof(g_kdbg_ext468_zrle)),
	                                               k_ke_xml468, (uint32_t)(sizeof(k_ke_xml468) - 1u), exp_cdhash);
	if (cs_len == 0u) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb5; }

	int dbin = sys3e(5, (uint32_t)"/tmp/kdbg_ext468", 0u, 0u);
	if (dbin < 0) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb5; }
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		(void)kdbg_sysctl436(7, 0, 0, 0, 0);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		(void)kdbg_sysctl436(7, 0, 0, 0, 0);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/kdbg_ext468", "--kdbgext-468", (char *)0 };
	char *cev[2] = { "KDBGEXT_ENV=468", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/kdbg_ext468", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb6; }

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 6000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4681 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		(void)kdbg_sysctl436(7, 0, 0, 0, 0);
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb8; }
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "KDBGEXT_468", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb8; }

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4682;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xb8; }
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4683 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		(void)kdbg_sysctl436(7, 0, 0, 0, 0);
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4680u + s;
		uint32_t b = 0xe468u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_asid = 0ull, rx_db = 0ull, rx_ks = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "KE468", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "asid", &vt, &rx_asid, 0, 0) != 0 || vt != 1u || rx_asid < 1ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dirent_b", &vt, &rx_db, 0, 0) != 0 || vt != 1u || rx_db < 16ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "kstr_id", &vt, &rx_ks, 0, 0) != 0 || vt != 1u || rx_ks < 1ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		(void)kdbg_sysctl436(7, 0, 0, 0, 0);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4684;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) { (void)kdbg_sysctl436(7, 0, 0, 0, 0); return 0xba; }

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	(void)kdbg_sysctl436(7 /* KERN_KDREMOVE */, 0, 0, 0, 0);
	if (((cst >> 8) & 0xff) != 0x91) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/kdbg_ext468");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MMO_KDBGSTR_AUDIT468_OK!");
	return 0xd0;
}


static __attribute__((noinline)) int run_vm32sae469(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/kdbg_ext468");
	(void)sys1(10, (uint32_t)"/tmp/vm32_sae469");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/vm32_sae469", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_vm32_sae469_zrle, (uint32_t)sizeof(g_vm32_sae469_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_vs_xml469[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.vs469</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_vm32_sae469_zrle, (uint32_t)sizeof(g_vm32_sae469_zrle)),
	                                               k_vs_xml469, (uint32_t)(sizeof(k_vs_xml469) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/vm32_sae469", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/vm32_sae469", "--vm32sae-469", (char *)0 };
	char *cev[2] = { "VM32SAE_ENV=469", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/vm32_sae469", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 6000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4691 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "VM32SAE_469", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4692;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4693 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4690u + s;
		uint32_t b = 0xe469u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pg = 0ull, rx_sb = 0ull, rx_vo = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "VS469", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mockfs_pg", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 335ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sae_bytes", &vt, &rx_sb, 0, 0) != 0 || vt != 1u || rx_sb != 11ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vm32_ops", &vt, &rx_vo, 0, 0) != 0 || vt != 1u || rx_vo != 12ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4694;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x92) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/vm32_sae469");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MOCKFS335_VM32_SAE469_OK!");
	return 0xd1;
}


static __attribute__((noinline)) int run_vm32shmk470(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/vm32_sae469");
	(void)sys1(10, (uint32_t)"/tmp/vm32_shmk470");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/vm32_shmk470", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_vm32_shmk470_zrle, (uint32_t)sizeof(g_vm32_shmk470_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_vs_xml470[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.vs470</key><true/>"
		"<key>com.apple.private.settime</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_vm32_shmk470_zrle, (uint32_t)sizeof(g_vm32_shmk470_zrle)),
	                                               k_vs_xml470, (uint32_t)(sizeof(k_vs_xml470) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/vm32_shmk470", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/vm32_shmk470", "--vm32shmk-470", (char *)0 };
	char *cev[2] = { "VM32SHMK_ENV=470", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/vm32_shmk470", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 6000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4701 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "VM32SHMK_470", 12u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4702;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4703 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4700u + s;
		uint32_t b = 0xe470u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_kc = 0ull, rx_pg = 0ull, rx_va = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "VS470", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "kev_cnt", &vt, &rx_kc, 0, 0) != 0 || vt != 1u || rx_kc != 3ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mockfs_pg", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 335ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vm32_all", &vt, &rx_va, 0, 0) != 0 || vt != 1u || rx_va != 28ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4704;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x93) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/vm32_shmk470");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("VM32FULL_SHMSYS_KEV470_OK!");
	return 0xd2;
}


static __attribute__((noinline)) int run_skypsynch471(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/vm32_shmk470");
	(void)sys1(10, (uint32_t)"/tmp/sky_psynch471");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/sky_psynch471", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_sky_psynch471_zrle, (uint32_t)sizeof(g_sky_psynch471_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sp_xml471[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sp471</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_sky_psynch471_zrle, (uint32_t)sizeof(g_sky_psynch471_zrle)),
	                                               k_sp_xml471, (uint32_t)(sizeof(k_sp_xml471) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/sky_psynch471", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/sky_psynch471", "--skypsynch-471", (char *)0 };
	char *cev[2] = { "SKYPSYNCH_ENV=471", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sky_psynch471", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 6000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4711 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SKYPSYNCH_471", 13u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4712;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4713 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4710u + s;
		uint32_t b = 0xe471u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pg = 0ull, rx_ns = 0ull, rx_sb = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SP471", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mockfs_pg", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 335ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "new_sys", &vt, &rx_ns, 0, 0) != 0 || vt != 1u || rx_ns != 24ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_bytes", &vt, &rx_sb, 0, 0) != 0 || vt != 1u || rx_sb != 40ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4714;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x94) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sky_psynch471");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SKYWALK_UPIPE_ZERO471_OK!");
	return 0xd3;
}


static int run_skymux472(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sky_psynch471");
	(void)sys1(10, (uint32_t)"/tmp/sky_mux472");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/sky_mux472", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_sky_mux472_zrle, (uint32_t)sizeof(g_sky_mux472_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sm_xml472[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sm472</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.settime</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_sky_mux472_zrle, (uint32_t)sizeof(g_sky_mux472_zrle)),
	                                               k_sm_xml472, (uint32_t)(sizeof(k_sm_xml472) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/sky_mux472", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/sky_mux472", "--skymux-472", (char *)0 };
	char *cev[2] = { "SKYMUX_ENV=472", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sky_mux472", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 8000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4721 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SKYMUX_472", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4722;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4723 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4720u + s;
		uint32_t b = 0xe472u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pg = 0ull, rx_ns = 0ull, rx_me = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SM472", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mockfs_pg", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 335ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "new_sys", &vt, &rx_ns, 0, 0) != 0 || vt != 1u || rx_ns != 20ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mux_ev", &vt, &rx_me, 0, 0) != 0 || vt != 1u || rx_me != 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4724;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x95) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sky_mux472");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SKYWALK_MUX_FSW_NETIF472_OK!");
	return 0xd4;
}

static int run_skyflow473(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sky_mux472");
	(void)sys1(10, (uint32_t)"/tmp/sky_flow473");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/sky_flow473", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_sky_flow473_zrle, (uint32_t)sizeof(g_sky_flow473_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sf_xml473[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sf473</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_sky_flow473_zrle, (uint32_t)sizeof(g_sky_flow473_zrle)),
	                                               k_sf_xml473, (uint32_t)(sizeof(k_sf_xml473) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/sky_flow473", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/sky_flow473", "--skyflow-473", (char *)0 };
	char *cev[2] = { "SKYFLOW_ENV=473", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sky_flow473", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 8000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4731 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SKYFLOW_473", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4732;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4733 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4730u + s;
		uint32_t b = 0xe473u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pg = 0ull, rx_ns = 0ull, rx_bp = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SF473", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mockfs_pg", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 335ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "new_sys", &vt, &rx_ns, 0, 0) != 0 || vt != 1u || rx_ns != 20ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bi_pkts", &vt, &rx_bp, 0, 0) != 0 || vt != 1u || rx_bp != 2ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4734;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x96) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sky_flow473");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SKYWALK_FLOW_BI473_OK!");
	return 0xd5;
}

static int run_skydual474(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sky_flow473");
	(void)sys1(10, (uint32_t)"/tmp/sky_dual474");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/sky_dual474", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_sky_dual474_zrle, (uint32_t)sizeof(g_sky_dual474_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sd_xml474[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sd474</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_sky_dual474_zrle, (uint32_t)sizeof(g_sky_dual474_zrle)),
	                                               k_sd_xml474, (uint32_t)(sizeof(k_sd_xml474) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/sky_dual474", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/sky_dual474", "--skydual-474", (char *)0 };
	char *cev[2] = { "SKYDUAL_ENV=474", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sky_dual474", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 8000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4741 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SKYDUAL_474", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4742;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 6000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4743 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4740u + s;
		uint32_t b = 0xe474u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pg = 0ull, rx_bf = 0ull, rx_dp = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SD474", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mockfs_pg", &vt, &rx_pg, 0, 0) != 0 || vt != 1u || rx_pg != 335ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bsd_full", &vt, &rx_bf, 0, 0) != 0 || vt != 1u || rx_bf != 443ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dual_pkts", &vt, &rx_dp, 0, 0) != 0 || vt != 1u || rx_dp != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4744;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x97) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sky_dual474");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SKYWALK_DUAL_IPV6_BI474_OK!");
	return 0xd6;
}

static int run_drve2e475(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sky_dual474");
	(void)sys1(10, (uint32_t)"/tmp/drv_e2e475");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/drv_e2e475", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_drv_e2e475_zrle, (uint32_t)sizeof(g_drv_e2e475_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_de_xml475[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.de475</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_drv_e2e475_zrle, (uint32_t)sizeof(g_drv_e2e475_zrle)),
	                                               k_de_xml475, (uint32_t)(sizeof(k_de_xml475) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/drv_e2e475", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/drv_e2e475", "--drve2e-475", (char *)0 };
	char *cev[2] = { "DRVE2E_ENV=475", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/drv_e2e475", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4751 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "DRVE2E_475", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4752;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4753 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4750u + s;
		uint32_t b = 0xe475u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_fams = 0ull, rx_nodes = 0ull, rx_stg = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "DE475", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "drv_fams", &vt, &rx_fams, 0, 0) != 0 || vt != 1u || rx_fams != 168ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dtb_nodes", &vt, &rx_nodes, 0, 0) != 0 || vt != 1u || rx_nodes != 325ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "e2e_stages", &vt, &rx_stg, 0, 0) != 0 || vt != 1u || rx_stg != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4754;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x98) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/drv_e2e475");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MSM8909_DRV168_DTB325_OK!");
	return 0xd7;
}

static int run_socfull476(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sky_dual474");
	(void)sys1(10, (uint32_t)"/tmp/soc_full476");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/soc_full476", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_soc_full476_zrle, (uint32_t)sizeof(g_soc_full476_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sf_xml476[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sf476</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_soc_full476_zrle, (uint32_t)sizeof(g_soc_full476_zrle)),
	                                               k_sf_xml476, (uint32_t)(sizeof(k_sf_xml476) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/soc_full476", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u /* F_ADDSIGS */, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/soc_full476", "--socfull-476", (char *)0 };
	char *cev[2] = { "SOCFULL_ENV=476", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/soc_full476", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4761 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SOCFULL_476", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4762;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4763 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4760u + s;
		uint32_t b = 0xe476u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_fams = 0ull, rx_nodes = 0ull, rx_stg = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SF476", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_fams, 0, 0) != 0 || vt != 1u || rx_fams < 13ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dtb_nodes", &vt, &rx_nodes, 0, 0) != 0 || vt != 1u || rx_nodes != 325ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "e2e_stages", &vt, &rx_stg, 0, 0) != 0 || vt != 1u || rx_stg != 10ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4764;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x9a) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/soc_full476");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SOC_FULL_CDEV13_NODE325_OK!");
	return 0xd8;
}

static int run_hwbench477(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/soc_full476");
	(void)sys1(10, (uint32_t)"/tmp/hw_bench477");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	int dbin_w = sys3e(5, (uint32_t)"/tmp/hw_bench477", 0x0601u, 0755u);
	if (dbin_w < 0 || write_all(dbin_w, (const char *)g_zrle_buf, (int)unpack_zrle_dict(g_hw_bench477_zrle, (uint32_t)sizeof(g_hw_bench477_zrle))) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_hb_xml477[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.hb477</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, unpack_zrle_dict(g_hw_bench477_zrle, (uint32_t)sizeof(g_hw_bench477_zrle)),
	                                               k_hb_xml477, (uint32_t)(sizeof(k_hb_xml477) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/hw_bench477", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/hw_bench477", "--hwbench-477", (char *)0 };
	char *cev[2] = { "HWBENCH_ENV=477", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/hw_bench477", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4771 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "HWBENCH_477", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4772;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4773 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4770u + s;
		uint32_t b = 0xe477u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_mhz = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "HB477", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs < 16ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0xffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cpu_mhz", &vt, &rx_mhz, 0, 0) != 0 || vt != 1u || rx_mhz < 100ull || rx_mhz > 2400ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4774;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x9b) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/hw_bench477");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("HW_BENCH_CDEV16_PMU_ADC_CLK_OK!");
	return 0xd9;
}

static int run_subsysfull478(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/hw_bench477");
	(void)sys1(10, (uint32_t)"/tmp/subsys_full478");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len478 = unpack_zrle_dict(g_subsys_full478_zrle, (uint32_t)sizeof(g_subsys_full478_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/subsys_full478", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len478 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len478) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sf_xml478[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sf478</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len478,
	                                               k_sf_xml478, (uint32_t)(sizeof(k_sf_xml478) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/subsys_full478", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/subsys_full478", "--subsys-478", (char *)0 };
	char *cev[2] = { "SUBSYS_ENV=478", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/subsys_full478", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4781 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SUBSYSF_478", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4782;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4783 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4780u + s;
		uint32_t b = 0xe478u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_sub = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SF478", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs < 20ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0x000fffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "subsys_ok", &vt, &rx_sub, 0, 0) != 0 || vt != 1u || rx_sub != 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4784;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x9c) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/subsys_full478");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SUBSYS18_CDEV20_ALL_DRIVERS_OK!");
	return 0xda;
}

static int run_socgolden479(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/subsys_full478");
	(void)sys1(10, (uint32_t)"/tmp/soc_golden479");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len479 = unpack_zrle_dict(g_soc_golden479_zrle, (uint32_t)sizeof(g_soc_golden479_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/soc_golden479", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len479 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len479) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sg_xml479[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sg479</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len479,
	                                               k_sg_xml479, (uint32_t)(sizeof(k_sg_xml479) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/soc_golden479", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/soc_golden479", "--golden-479", (char *)0 };
	char *cev[2] = { "GOLDEN_ENV=479", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/soc_golden479", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4791 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SOCGOLD_479", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4792;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4793 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4790u + s;
		uint32_t b = 0xe479u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_sub = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SG479", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 24ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0x00ffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "subsys_ok", &vt, &rx_sub, 0, 0) != 0 || vt != 1u || rx_sub != 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4794;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x9d) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/soc_golden479");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("GOLDEN50_CDEV24_SUBSYS18_OK!");
	return 0xdb;
}

static int run_cdev32e2e480(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/soc_golden479");
	(void)sys1(10, (uint32_t)"/tmp/cdev32_e2e480");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len480 = unpack_zrle_dict(g_cdev32_e2e480_zrle, (uint32_t)sizeof(g_cdev32_e2e480_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/cdev32_e2e480", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len480 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len480) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cd_xml480[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cd480</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len480,
	                                               k_cd_xml480, (uint32_t)(sizeof(k_cd_xml480) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/cdev32_e2e480", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/cdev32_e2e480", "--cdev32-480", (char *)0 };
	char *cev[2] = { "CDEV32_ENV=480", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/cdev32_e2e480", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4801 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CDEV32_480", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4802;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4803 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4800u + s;
		uint32_t b = 0xe480u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_sub = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CD480", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 32ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0xffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "subsys_ok", &vt, &rx_sub, 0, 0) != 0 || vt != 1u || rx_sub != 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4804;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x9e) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/cdev32_e2e480");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("CDEV32_FULL_DRIVERS_STRESS_OK!");
	return 0xdc;
}

static int run_drvdiag481(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/cdev32_e2e480");
	(void)sys1(10, (uint32_t)"/tmp/drv_diag481");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len481 = unpack_zrle_dict(g_drv_diag481_zrle, (uint32_t)sizeof(g_drv_diag481_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/drv_diag481", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len481 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len481) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_dd_xml481[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.dd481</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len481,
	                                               k_dd_xml481, (uint32_t)(sizeof(k_dd_xml481) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/drv_diag481", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/drv_diag481", "--drvdiag-481", (char *)0 };
	char *cev[2] = { "DRVDIAG_ENV=481", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/drv_diag481", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4811 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "DRVDIAG_481", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4812;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4813 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4810u + s;
		uint32_t b = 0xe481u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_sub = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "DD481", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 36ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0x0fffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "subsys_ok", &vt, &rx_sub, 0, 0) != 0 || vt != 1u || rx_sub != 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4814;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x9f) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/drv_diag481");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("DRV36_POLL_CATALOG_DIAG_OK!");
	return 0xdd;
}

static int run_iomape2e482(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/drv_diag481");
	(void)sys1(10, (uint32_t)"/tmp/iomap_e2e482");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len482 = unpack_zrle_dict(g_iomap_e2e482_zrle, (uint32_t)sizeof(g_iomap_e2e482_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/iomap_e2e482", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len482 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len482) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_im_xml482[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.im482</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len482,
	                                               k_im_xml482, (uint32_t)(sizeof(k_im_xml482) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/iomap_e2e482", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/iomap_e2e482", "--iomap-482", (char *)0 };
	char *cev[2] = { "IOMAP_ENV=482", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/iomap_e2e482", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4821 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "IOMAP_482", 9u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4822;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4823 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4820u + s;
		uint32_t b = 0xe482u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_mm = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "IM482", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 40ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0xffffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mmap_cnt", &vt, &rx_mm, 0, 0) != 0 || vt != 1u || rx_mm < 6ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4824;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa0) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/iomap_e2e482");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("IOMAP40_SHM_DRIVERS_E2E_OK!");
	return 0xde;
}


static int run_board48e2e483(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/iomap_e2e482");
	(void)sys1(10, (uint32_t)"/tmp/board48_e2e483");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len483 = unpack_zrle_dict(g_board48_e2e483_zrle, (uint32_t)sizeof(g_board48_e2e483_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/board48_e2e483", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len483 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len483) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_bd_xml483[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.bd483</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len483,
	                                               k_bd_xml483, (uint32_t)(sizeof(k_bd_xml483) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/board48_e2e483", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/board48_e2e483", "--board48-483", (char *)0 };
	char *cev[2] = { "BOARD48_ENV=483", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/board48_e2e483", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4831 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "BOARD48_483", 11u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4832;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4833 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4830u + s;
		uint32_t b = 0xe483u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_ev = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "BD483", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 48ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0xffffffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ev_seq", &vt, &rx_ev, 0, 0) != 0 || vt != 1u || rx_ev < 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4834;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa1) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/board48_e2e483");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("BOARD48_EVRING_DRIVERS_E2E_OK!");
	return 0xdf;
}


static int run_gptslice484(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/board48_e2e483");
	(void)sys1(10, (uint32_t)"/tmp/gpt_slice56_e2e484");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len484 = unpack_zrle_dict(g_gpt_slice56_e2e484_zrle, (uint32_t)sizeof(g_gpt_slice56_e2e484_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/gpt_slice56_e2e484", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len484 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len484) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_gs_xml484[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.gs484</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len484,
	                                               k_gs_xml484, (uint32_t)(sizeof(k_gs_xml484) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/gpt_slice56_e2e484", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/gpt_slice56_e2e484", "--gptslice-484", (char *)0 };
	char *cev[2] = { "GPTSLICE_ENV=484", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/gpt_slice56_e2e484", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4841 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "GPTSLICE_484", 12u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4842;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4843 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4840u + s;
		uint32_t b = 0xe484u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_gpt = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "GS484", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 56ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0x00ffffffffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt_parts", &vt, &rx_gpt, 0, 0) != 0 || vt != 1u || rx_gpt != 29ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4844;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa2) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/gpt_slice56_e2e484");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("GPT29_SLICE56_DRIVERS_E2E_OK!");
	return 0xe0;
}


static int run_full64vfs485(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/gpt_slice56_e2e484");
	(void)sys1(10, (uint32_t)"/tmp/full64_vfs_e2e485");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len485 = unpack_zrle_dict(g_full64_vfs_e2e485_zrle, (uint32_t)sizeof(g_full64_vfs_e2e485_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/full64_vfs_e2e485", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len485 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len485) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_fv_xml485[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.fv485</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len485,
	                                               k_fv_xml485, (uint32_t)(sizeof(k_fv_xml485) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/full64_vfs_e2e485", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/full64_vfs_e2e485", "--full64-485", (char *)0 };
	char *cev[2] = { "FULL64_ENV=485", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/full64_vfs_e2e485", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4851 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "FULL64_485", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4852;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4853 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4850u + s;
		uint32_t b = 0xe485u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_mask = 0ull, rx_vols = 0ull, rx_pkts = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "FV485", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 64ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev_mask", &vt, &rx_mask, 0, 0) != 0 || vt != 1u || rx_mask != 0xffffffffffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ext4_vols", &vt, &rx_vols, 0, 0) != 0 || vt != 1u || rx_vols != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sky_pkts", &vt, &rx_pkts, 0, 0) != 0 || vt != 1u || rx_pkts != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4854;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa3) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/full64_vfs_e2e485");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("FULL64_EXT4VFS4_DRIVERS_E2E_OK!");
	return 0xe1;
}


static int run_gptall29_486(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/full64_vfs_e2e485");
	(void)sys1(10, (uint32_t)"/tmp/gpt_all29_e2e486");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len486 = unpack_zrle_dict(g_gpt_all29_e2e486_zrle, (uint32_t)sizeof(g_gpt_all29_e2e486_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/gpt_all29_e2e486", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len486 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len486) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_ga_xml486[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.ga486</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len486,
	                                               k_ga_xml486, (uint32_t)(sizeof(k_ga_xml486) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/gpt_all29_e2e486", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/gpt_all29_e2e486", "--gpt29-486", (char *)0 };
	char *cev[2] = { "GPTALL29_ENV=486", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/gpt_all29_e2e486", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4861 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "ALL29_486", 9u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4862;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4863 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4860u + s;
		uint32_t b = 0xe486u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_ext = 0ull, rx_sl = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "GA486", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs < 77ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ext_mask", &vt, &rx_ext, 0, 0) != 0 || vt != 1u || (rx_ext & 0x1fffull) != 0x1fffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt_slices", &vt, &rx_sl, 0, 0) != 0 || vt != 1u || rx_sl < 29ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4864;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa4) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/gpt_all29_e2e486");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("ALL29_GPT77_VFS5SHM_DRIVERS_E2E_OK!");
	return 0xe2;
}

static int run_cdev88_487(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/gpt_all29_e2e486");
	(void)sys1(10, (uint32_t)"/tmp/spmi13_cdev88_e2e487");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len487 = unpack_zrle_dict(g_spmi13_cdev88_e2e487_zrle, (uint32_t)sizeof(g_spmi13_cdev88_e2e487_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/spmi13_cdev88_e2e487", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len487 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len487) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sc_xml487[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sc487</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len487,
	                                               k_sc_xml487, (uint32_t)(sizeof(k_sc_xml487) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/spmi13_cdev88_e2e487", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/spmi13_cdev88_e2e487", "--cdev88-487", (char *)0 };
	char *cev[2] = { "CDEV88_ENV=487", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/spmi13_cdev88_e2e487", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4871 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CDEV88_487", 10u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4872;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4873 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4870u + s;
		uint32_t b = 0xe487u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_sub = 0ull, rx_spmi = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SC487", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs < 88ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "subsys_mask", &vt, &rx_sub, 0, 0) != 0 || vt != 1u || rx_sub != 0x3ffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "spmi_mask", &vt, &rx_spmi, 0, 0) != 0 || vt != 1u || rx_spmi != 0x1fffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 6ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4874;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa5) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/spmi13_cdev88_e2e487");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SPMI13_SUBSYS18_CDEV88_DRIVERS_E2E_OK!");
	return 0xe3;
}

static int run_fw96_488(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/spmi13_cdev88_e2e487");
	(void)sys1(10, (uint32_t)"/tmp/fw_vfs5_cdev96_e2e488");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len488 = unpack_zrle_dict(g_fw_vfs5_cdev96_e2e488_zrle, (uint32_t)sizeof(g_fw_vfs5_cdev96_e2e488_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/fw_vfs5_cdev96_e2e488", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len488 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len488) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_fw_xml488[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.fw488</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len488,
	                                               k_fw_xml488, (uint32_t)(sizeof(k_fw_xml488) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/fw_vfs5_cdev96_e2e488", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/fw_vfs5_cdev96_e2e488", "--fw96-488", (char *)0 };
	char *cev[2] = { "FW96_ENV=488", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/fw_vfs5_cdev96_e2e488", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4881 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "FW96_488", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4882;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4883 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4880u + s;
		uint32_t b = 0xe488u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_ext = 0ull, rx_vfs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "FW488", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs < 96ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ext_mask", &vt, &rx_ext, 0, 0) != 0 || vt != 1u || rx_ext != 0xffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "phys_vfs", &vt, &rx_vfs, 0, 0) != 0 || vt != 1u || rx_vfs < 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 7ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4884;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa6) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/fw_vfs5_cdev96_e2e488");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("FULL96_FAT16FW_VFS5_SHM7_DRIVERS_E2E_OK!");
	return 0xe4;
}


static int run_full108_489(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/fw_vfs5_cdev96_e2e488");
	(void)sys1(10, (uint32_t)"/tmp/full108_fam168_e2e489");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len489 = unpack_zrle_dict(g_full108_fam168_e2e489_zrle, (uint32_t)sizeof(g_full108_fam168_e2e489_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/full108_fam168_e2e489", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len489 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len489) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_fm_xml489[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.fm489</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len489,
	                                               k_fm_xml489, (uint32_t)(sizeof(k_fm_xml489) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/full108_fam168_e2e489", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/full108_fam168_e2e489", "--full108-489", (char *)0 };
	char *cev[2] = { "FM168_ENV=489", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/full108_fam168_e2e489", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4891 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "F108_489", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4892;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4893 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4890u + s;
		uint32_t b = 0xe489u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_m3 = 0ull, rx_fam = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "FM489", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs < 108ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mask3", &vt, &rx_m3, 0, 0) != 0 || vt != 1u || (rx_m3 & 0xfffull) != 0xfffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fam_map", &vt, &rx_fam, 0, 0) != 0 || vt != 1u || rx_fam != 168ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4894;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa7) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/full108_fam168_e2e489");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("FULL108_FAM168_SPLASH_EFS_SHM8_E2E_OK!");
	return 0xe5;
}

static int run_cdev128_490(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/full108_fam168_e2e489");
	(void)sys1(10, (uint32_t)"/tmp/cdev128_splash_e2e490");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len490 = unpack_zrle_dict(g_cdev128_splash_e2e490_zrle, (uint32_t)sizeof(g_cdev128_splash_e2e490_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/cdev128_splash_e2e490", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len490 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len490) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cd_xml490[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cd490</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len490,
	                                               k_cd_xml490, (uint32_t)(sizeof(k_cd_xml490) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/cdev128_splash_e2e490", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/cdev128_splash_e2e490", "--cdev128-490", (char *)0 };
	char *cev[2] = { "CDEV128_ENV=490", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/cdev128_splash_e2e490", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4901 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "C128_490", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4902;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4903 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4900u + s;
		uint32_t b = 0xe490u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_cdevs = 0ull, rx_m3 = 0ull, rx_bc = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CD490", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hw_cdevs", &vt, &rx_cdevs, 0, 0) != 0 || vt != 1u || rx_cdevs != 128ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mask3", &vt, &rx_m3, 0, 0) != 0 || vt != 1u || rx_m3 != 0xffffffffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bchain", &vt, &rx_bc, 0, 0) != 0 || vt != 1u || rx_bc != 0xffull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 9ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4904;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa8) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/cdev128_splash_e2e490");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("FULL128_BOOTCHAIN8_SPLASHBLIT_SHM9_E2E_OK!");
	return 0xe6;
}

static int run_livehw8_491(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/cdev128_splash_e2e490");
	(void)sys1(10, (uint32_t)"/tmp/livehw8_fb0_e2e491");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len491 = unpack_zrle_dict(g_livehw8_fb0_e2e491_zrle, (uint32_t)sizeof(g_livehw8_fb0_e2e491_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/livehw8_fb0_e2e491", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len491 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len491) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_lh_xml491[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.lh491</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len491,
	                                               k_lh_xml491, (uint32_t)(sizeof(k_lh_xml491) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/livehw8_fb0_e2e491", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/livehw8_fb0_e2e491", "--livehw8-491", (char *)0 };
	char *cev[2] = { "LIVEHW8_ENV=491", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/livehw8_fb0_e2e491", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4911 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "LHW8_491", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4912;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4913 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4910u + s;
		uint32_t b = 0xe491u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pins = 0ull, rx_crc = 0ull, rx_rows = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "LH491", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tlmm_pins", &vt, &rx_pins, 0, 0) != 0 || vt != 1u || rx_pins != 113ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt_crc", &vt, &rx_crc, 0, 0) != 0 || vt != 1u || rx_crc != 0xab20caf1ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fb_rows", &vt, &rx_rows, 0, 0) != 0 || vt != 1u || rx_rows < 16ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 10ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4914;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xa9) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/livehw8_fb0_e2e491");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("LIVEHW8_TLMM113_FB0SHADOW_GPT2_SHM10_E2E_OK!");
	return 0xe7;
}

static int run_dtb325_492(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/livehw8_fb0_e2e491");
	(void)sys1(10, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len492 = unpack_zrle_dict(g_dtb325_smp4_gic_e2e492_zrle, (uint32_t)sizeof(g_dtb325_smp4_gic_e2e492_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len492 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len492) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_dt_xml492[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.dt492</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len492,
	                                               k_dt_xml492, (uint32_t)(sizeof(k_dt_xml492) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/dtb325_smp4_gic_e2e492", "--dtb325-492", (char *)0 };
	char *cev[2] = { "DTB325_ENV=492", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4921 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "DT32_492", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4922;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4923 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4920u + s;
		uint32_t b = 0xe492u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_nodes = 0ull, rx_gic = 0ull, rx_xo = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "DT492", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dtb_nodes", &vt, &rx_nodes, 0, 0) != 0 || vt != 1u || rx_nodes != 325ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gic_irqs", &vt, &rx_gic, 0, 0) != 0 || vt != 1u || rx_gic < 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "xo_ratio", &vt, &rx_xo, 0, 0) != 0 || vt != 1u || rx_xo < 200ull || rx_xo > 1200ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 11ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4924;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xaa) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("DTB325_SMP4_GIC256_FB0TEXT_SHM11_E2E_OK!");
	return 0xe8;
}

static int run_sp29_493(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492");
	(void)sys1(10, (uint32_t)"/tmp/sp29_pwr_gcc_e2e493");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len493 = unpack_zrle_dict(g_sp29_pwr_gcc_e2e493_zrle, (uint32_t)sizeof(g_sp29_pwr_gcc_e2e493_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/sp29_pwr_gcc_e2e493", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len493 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len493) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sp_xml493[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sp493</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len493,
	                                               k_sp_xml493, (uint32_t)(sizeof(k_sp_xml493) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/sp29_pwr_gcc_e2e493", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/sp29_pwr_gcc_e2e493", "--sp29-493", (char *)0 };
	char *cev[2] = { "SP29_ENV=493", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sp29_pwr_gcc_e2e493", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4931 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SP29_493", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4932;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4933 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4930u + s;
		uint32_t b = 0xe493u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_gpt = 0ull, rx_rails = 0ull, rx_gcc = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SP493", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt29_ok", &vt, &rx_gpt, 0, 0) != 0 || vt != 1u || rx_gpt != 29ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pmic_rails", &vt, &rx_rails, 0, 0) != 0 || vt != 1u || rx_rails < 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gcc_act", &vt, &rx_gcc, 0, 0) != 0 || vt != 1u || rx_gcc < 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 12ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4934;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xab) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sp29_pwr_gcc_e2e493");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SP29_PMICRAILS_GCC24_FB0GAUGE_SHM12_E2E_OK!");
	return 0xe9;
}

static int run_bvw4_494(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492");
	(void)sys1(10, (uint32_t)"/tmp/bvw4_vfs12_spark_e2e494");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len494 = unpack_zrle_dict(g_bvw4_vfs12_spark_e2e494_zrle, (uint32_t)sizeof(g_bvw4_vfs12_spark_e2e494_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/bvw4_vfs12_spark_e2e494", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len494 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len494) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sp_xml493[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sp493</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len494,
	                                               k_sp_xml493, (uint32_t)(sizeof(k_sp_xml493) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/bvw4_vfs12_spark_e2e494", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/bvw4_vfs12_spark_e2e494", "--bvw4-494", (char *)0 };
	char *cev[2] = { "SP29_ENV=493", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/bvw4_vfs12_spark_e2e494", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4941 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "BVW4_494", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4942;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4943 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4940u + s;
		uint32_t b = 0xe494u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_blsp = 0ull, rx_vfs = 0ull, rx_fuse = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "BV494", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "blsp_ok", &vt, &rx_blsp, 0, 0) != 0 || vt != 1u || rx_blsp != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs12_ok", &vt, &rx_vfs, 0, 0) != 0 || vt != 1u || rx_vfs != 12ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fuse_fnv", &vt, &rx_fuse, 0, 0) != 0 || vt != 1u || rx_fuse == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 13ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4944;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xac) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/bvw4_vfs12_spark_e2e494");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("BLSP8_VFS12_WDTFUSE_FB0SPARK_SHM13_E2E_OK!");
	return 0xea;
}

static int run_sttu_495(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/dtb325_smp4_gic_e2e492");
	(void)sys1(10, (uint32_t)"/tmp/spmi_tsens_tlmm_usb_e2e495");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len495 = unpack_zrle_dict(g_spmi_tsens_tlmm_usb_e2e495_zrle, (uint32_t)sizeof(g_spmi_tsens_tlmm_usb_e2e495_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/spmi_tsens_tlmm_usb_e2e495", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len495 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len495) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sp_xml493[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sp493</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len495,
	                                               k_sp_xml493, (uint32_t)(sizeof(k_sp_xml493) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/spmi_tsens_tlmm_usb_e2e495", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/spmi_tsens_tlmm_usb_e2e495", "--sttu-495", (char *)0 };
	char *cev[2] = { "SP29_ENV=493", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/spmi_tsens_tlmm_usb_e2e495", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4951 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "STTU_495", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4952;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4953 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4950u + s;
		uint32_t b = 0xe495u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_spmi = 0ull, rx_ts = 0ull, rx_tl = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "ST495", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "spmi_ch", &vt, &rx_spmi, 0, 0) != 0 || vt != 1u || rx_spmi < 64ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tsens_ok", &vt, &rx_ts, 0, 0) != 0 || vt != 1u || rx_ts != 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tlmm_pins", &vt, &rx_tl, 0, 0) != 0 || vt != 1u || rx_tl != 113ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 14ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4954;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xad) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/spmi_tsens_tlmm_usb_e2e495");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SPMI256_TSENS5_TLMM113_USBOTG_FB0GRID_SHM14_E2E_OK!");
	return 0xeb;
}

static int run_arvp_496(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/spmi_tsens_tlmm_usb_e2e495");
	(void)sys1(10, (uint32_t)"/tmp/apcs_rng_vfs5_pon_e2e496");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len496 = unpack_zrle_dict(g_apcs_rng_vfs5_pon_e2e496_zrle, (uint32_t)sizeof(g_apcs_rng_vfs5_pon_e2e496_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/apcs_rng_vfs5_pon_e2e496", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len496 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len496) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_ar_xml496[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.ar496</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len496,
	                                               k_ar_xml496, (uint32_t)(sizeof(k_ar_xml496) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/apcs_rng_vfs5_pon_e2e496", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/apcs_rng_vfs5_pon_e2e496", "--arvp-496", (char *)0 };
	char *cev[2] = { "ARVP_ENV=496", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/apcs_rng_vfs5_pon_e2e496", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4961 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "ARVP_496", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4962;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4963 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4960u + s;
		uint32_t b = 0xe496u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_apcs = 0ull, rx_rng = 0ull, rx_vfs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "AR496", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "apcs_cpus", &vt, &rx_apcs, 0, 0) != 0 || vt != 1u || rx_apcs != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "rng_flags", &vt, &rx_rng, 0, 0) != 0 || vt != 1u || rx_rng != 0x1full ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs5_sbs", &vt, &rx_vfs, 0, 0) != 0 || vt != 1u || rx_vfs != 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 15ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4964;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xae) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/apcs_rng_vfs5_pon_e2e496");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("APCS4_RNG2048_VFS5SB_PON113_FB0DWAVE_SHM15_E2E_OK!");
	return 0xec;
}

static int run_ggph_497(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/apcs_rng_vfs5_pon_e2e496");
	(void)sys1(10, (uint32_t)"/tmp/gic_gdt_pmic_hud_e2e497");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len497 = unpack_zrle_dict(g_gic_gdt_pmic_hud_e2e497_zrle, (uint32_t)sizeof(g_gic_gdt_pmic_hud_e2e497_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/gic_gdt_pmic_hud_e2e497", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len497 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len497) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_gg_xml497[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.gg497</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len497,
	                                               k_gg_xml497, (uint32_t)(sizeof(k_gg_xml497) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/gic_gdt_pmic_hud_e2e497", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/gic_gdt_pmic_hud_e2e497", "--ggph-497", (char *)0 };
	char *cev[2] = { "GGPH_ENV=497", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/gic_gdt_pmic_hud_e2e497", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4971 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "GGPH_497", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4972;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4973 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4970u + s;
		uint32_t b = 0xe497u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_gic = 0ull, rx_bgd = 0ull, rx_pm = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "GG497", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gic_banks", &vt, &rx_gic, 0, 0) != 0 || vt != 1u || rx_gic != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ext4_bgds", &vt, &rx_bgd, 0, 0) != 0 || vt != 1u || rx_bgd != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pmic_fns", &vt, &rx_pm, 0, 0) != 0 || vt != 1u || rx_pm != 12ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 16ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4974;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf1) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/gic_gdt_pmic_hud_e2e497");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("GIC256_EXT4BGD8_PMIC12_SDCC_FB0GLYPH_SHM16_E2E_OK!");
	return 0xed;
}

static int run_dmsh_498(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/gic_gdt_pmic_hud_e2e497");
	(void)sys1(10, (uint32_t)"/tmp/dram_blsp_vfsd_membar_e2e498");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len498 = unpack_zrle_dict(g_dram_blsp_vfsd_membar_e2e498_zrle, (uint32_t)sizeof(g_dram_blsp_vfsd_membar_e2e498_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/dram_blsp_vfsd_membar_e2e498", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len498 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len498) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_dm_xml498[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.dm498</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len498,
	                                               k_dm_xml498, (uint32_t)(sizeof(k_dm_xml498) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/dram_blsp_vfsd_membar_e2e498", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/dram_blsp_vfsd_membar_e2e498", "--dmsh-498", (char *)0 };
	char *cev[2] = { "DMSH_ENV=498", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/dram_blsp_vfsd_membar_e2e498", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4981 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "DMSH_498", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4982;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4983 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4980u + s;
		uint32_t b = 0xe498u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_dram = 0ull, rx_blsp = 0ull, rx_vfs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "DM498", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dram_mb", &vt, &rx_dram, 0, 0) != 0 || vt != 1u || rx_dram != 375ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "blsp_slots", &vt, &rx_blsp, 0, 0) != 0 || vt != 1u || rx_blsp != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs_dirs", &vt, &rx_vfs, 0, 0) != 0 || vt != 1u || rx_vfs != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 17ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4984;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf2) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/dram_blsp_vfsd_membar_e2e498");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("DRAM375_BLSP8_VFSD8_FB0MEMBAR_SHM17_E2E_OK!");
	return 0xee;
}

static int run_pems_499(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/dram_blsp_vfsd_membar_e2e498");
	(void)sys1(10, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len499 = unpack_zrle_dict(g_pinmux_elf32_mdp_grid_e2e499_zrle, (uint32_t)sizeof(g_pinmux_elf32_mdp_grid_e2e499_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len499 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len499) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_pe_xml499[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.pe499</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len499,
	                                               k_pe_xml499, (uint32_t)(sizeof(k_pe_xml499) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/pinmux_elf32_mdp_grid_e2e499", "--pems-499", (char *)0 };
	char *cev[2] = { "PEMS_ENV=499", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x4991 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "PEMS_499", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x4992;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x4993 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x4990u + s;
		uint32_t b = 0xe499u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pmx = 0ull, rx_elf = 0ull, rx_mdp = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PE499", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pmx_grps", &vt, &rx_pmx, 0, 0) != 0 || vt != 1u || rx_pmx != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "elf_files", &vt, &rx_elf, 0, 0) != 0 || vt != 1u || rx_elf != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mdp_fnv", &vt, &rx_mdp, 0, 0) != 0 || vt != 1u || rx_mdp == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x4994;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf3) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PMX8_ELF8_MDPP_FB0GRID16_SHM18_E2E_OK!");
	return 0xef;
}


static int run_cap_500(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499");
	(void)sys1(10, (uint32_t)"/tmp/soc500_capstone_all_drivers_e2e500");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len500 = unpack_zrle_dict(g_soc500_capstone_all_drivers_e2e500_zrle, (uint32_t)sizeof(g_soc500_capstone_all_drivers_e2e500_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/soc500_capstone_all_drivers_e2e500", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len500 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len500) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cp_xml500[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cp500</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len500,
	                                               k_cp_xml500, (uint32_t)(sizeof(k_cp_xml500) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/soc500_capstone_all_drivers_e2e500", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/soc500_capstone_all_drivers_e2e500", "--cap-500", (char *)0 };
	char *cev[2] = { "CAP500_ENV=500", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/soc500_capstone_all_drivers_e2e500", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5001 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CAP_500", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5002;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5003 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5000u + s;
		uint32_t b = 0xe500u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_s18 = 0ull, rx_v5m = 0ull, rx_bid = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CP500", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "subsys18", &vt, &rx_s18, 0, 0) != 0 || vt != 1u || rx_s18 != 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs5_man", &vt, &rx_v5m, 0, 0) != 0 || vt != 1u || rx_v5m != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bid_fnv", &vt, &rx_bid, 0, 0) != 0 || vt != 1u || rx_bid == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 19ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5004;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf4) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/soc500_capstone_all_drivers_e2e500");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SUBSYS18_QFID_VFS5M8_FB0CAP500_SHM19_E2E_OK!");
	return 0xf0;
}

static int run_ustc_501(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pinmux_elf32_mdp_grid_e2e499");
	(void)sys1(10, (uint32_t)"/tmp/usb_tsens5_gcc16_hud_e2e501");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len501 = unpack_zrle(g_usb_tsens5_gcc16_hud_e2e501_zrle, (uint32_t)sizeof(g_usb_tsens5_gcc16_hud_e2e501_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/usb_tsens5_gcc16_hud_e2e501", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len501 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len501) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_ut_xml501[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.ut501</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len501,
	                                               k_ut_xml501, (uint32_t)(sizeof(k_ut_xml501) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/usb_tsens5_gcc16_hud_e2e501", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/usb_tsens5_gcc16_hud_e2e501", "--ustc-501", (char *)0 };
	char *cev[2] = { "USTC501_ENV=501", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/usb_tsens5_gcc16_hud_e2e501", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5011 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "USTC_501", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5012;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5013 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5010u + s;
		uint32_t b = 0xe501u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_s18 = 0ull, rx_v5m = 0ull, rx_bid = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "UT501", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tsens5", &vt, &rx_s18, 0, 0) != 0 || vt != 1u || rx_s18 != 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gcc16", &vt, &rx_v5m, 0, 0) != 0 || vt != 1u || rx_v5m != 16ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "usb_fnv", &vt, &rx_bid, 0, 0) != 0 || vt != 1u || rx_bid == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 20ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5014;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf5) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/usb_tsens5_gcc16_hud_e2e501");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("USBOTG_TSENS5_GCC16_FB0THCLK_SHM20_E2E_OK!");
	return 0xf6;
}

static int run_sdap_502(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/usb_tsens5_gcc16_hud_e2e501");
	(void)sys1(10, (uint32_t)"/tmp/sdcc_apcs4_spmi12_hud_e2e502");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len502 = unpack_zrle_dict(g_sdcc_apcs4_spmi12_hud_e2e502_zrle, (uint32_t)sizeof(g_sdcc_apcs4_spmi12_hud_e2e502_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/sdcc_apcs4_spmi12_hud_e2e502", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len502 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len502) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sa_xml502[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sa502</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len502,
	                                               k_sa_xml502, (uint32_t)(sizeof(k_sa_xml502) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/sdcc_apcs4_spmi12_hud_e2e502", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/sdcc_apcs4_spmi12_hud_e2e502", "--sdap-502", (char *)0 };
	char *cev[2] = { "SDAP502_ENV=502", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/sdcc_apcs4_spmi12_hud_e2e502", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5021 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SDAP_502", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5022;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5023 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5020u + s;
		uint32_t b = 0xe502u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ap4 = 0ull, rx_sq12 = 0ull, rx_sd = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SD502", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "apcs4", &vt, &rx_ap4, 0, 0) != 0 || vt != 1u || rx_ap4 != 4ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "spmi12", &vt, &rx_sq12, 0, 0) != 0 || vt != 1u || rx_sq12 != 12ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sdcc_fnv", &vt, &rx_sd, 0, 0) != 0 || vt != 1u || rx_sd == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 21ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5024;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf7) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/sdcc_apcs4_spmi12_hud_e2e502");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SDCC1_APCS4_SPMI12_FB0SDAP_SHM21_E2E_OK!");
	return 0xf8;
}

static int run_qwv_503(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/sdcc_apcs4_spmi12_hud_e2e502");
	(void)sys1(10, (uint32_t)"/tmp/qgic8_wdt_vfs5_hud_e2e503");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len503 = unpack_zrle_dict(g_qgic8_wdt_vfs5_hud_e2e503_zrle, (uint32_t)sizeof(g_qgic8_wdt_vfs5_hud_e2e503_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/qgic8_wdt_vfs5_hud_e2e503", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len503 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len503) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_qw_xml503[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.qw503</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len503,
	                                               k_qw_xml503, (uint32_t)(sizeof(k_qw_xml503) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/qgic8_wdt_vfs5_hud_e2e503", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/qgic8_wdt_vfs5_hud_e2e503", "--qwv-503", (char *)0 };
	char *cev[2] = { "QWV503_ENV=503", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/qgic8_wdt_vfs5_hud_e2e503", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5031 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "QWV_503", 7u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5032;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5033 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5030u + s;
		uint32_t b = 0xe503u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_qg8 = 0ull, rx_vf5 = 0ull, rx_wx = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "QW503", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "qgic8", &vt, &rx_qg8, 0, 0) != 0 || vt != 1u || rx_qg8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs5", &vt, &rx_vf5, 0, 0) != 0 || vt != 1u || rx_vf5 != 5ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wdt_fnv", &vt, &rx_wx, 0, 0) != 0 || vt != 1u || rx_wx == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 22ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5034;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xf9) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/qgic8_wdt_vfs5_hud_e2e503");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("QGIC8_WDTXO_VFS5G_FB0QWV_SHM22_E2E_OK!");
	return 0xfa;
}

static int run_srbs_504(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/qgic8_wdt_vfs5_hud_e2e503");
	(void)sys1(10, (uint32_t)"/tmp/smem_rpm_bimc_smmu_hud_e2e504");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len504 = unpack_zrle_dict(g_smem_rpm_bimc_smmu_hud_e2e504_zrle, (uint32_t)sizeof(g_smem_rpm_bimc_smmu_hud_e2e504_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/smem_rpm_bimc_smmu_hud_e2e504", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len504 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len504) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sr_xml504[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sr504</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len504,
	                                               k_sr_xml504, (uint32_t)(sizeof(k_sr_xml504) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/smem_rpm_bimc_smmu_hud_e2e504", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/smem_rpm_bimc_smmu_hud_e2e504", "--srbs-504", (char *)0 };
	char *cev[2] = { "SRBS504_ENV=504", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/smem_rpm_bimc_smmu_hud_e2e504", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5041 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SRBS_504", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5042;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5043 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5040u + s;
		uint32_t b = 0xe504u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ip6 = 0ull, rx_dm8 = 0ull, rx_cs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SR504", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "ipc6", &vt, &rx_ip6, 0, 0) != 0 || vt != 1u || rx_ip6 != 6ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dom8", &vt, &rx_dm8, 0, 0) != 0 || vt != 1u || rx_dm8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cs23_fnv", &vt, &rx_cs, 0, 0) != 0 || vt != 1u || rx_cs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 23ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5044;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0xfb) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/smem_rpm_bimc_smmu_hud_e2e504");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SMEM6_DOM8_CS23_FB0SRBS_SHM23_E2E_OK!");
	return 0xfc;
}

static int run_hgph_505(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/smem_rpm_bimc_smmu_hud_e2e504");
	(void)sys1(10, (uint32_t)"/tmp/hmi8_gpt8_disp_hud_e2e505");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len505 = unpack_zrle_dict(g_hmi8_gpt8_disp_hud_e2e505_zrle, (uint32_t)sizeof(g_hmi8_gpt8_disp_hud_e2e505_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/hmi8_gpt8_disp_hud_e2e505", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len505 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len505) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_hg_xml505[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.hg505</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len505,
	                                               k_hg_xml505, (uint32_t)(sizeof(k_hg_xml505) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/hmi8_gpt8_disp_hud_e2e505", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/hmi8_gpt8_disp_hud_e2e505", "--hgph-505", (char *)0 };
	char *cev[2] = { "HGPH505_ENV=505", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/hmi8_gpt8_disp_hud_e2e505", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5051 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "HGPH_505", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5052;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5053 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5050u + s;
		uint32_t b = 0xe505u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_hm8 = 0ull, rx_gp8 = 0ull, rx_dp = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "HG505", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "hmi8", &vt, &rx_hm8, 0, 0) != 0 || vt != 1u || rx_hm8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt8", &vt, &rx_gp8, 0, 0) != 0 || vt != 1u || rx_gp8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "disp_fnv", &vt, &rx_dp, 0, 0) != 0 || vt != 1u || rx_dp == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 24ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5054;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x62) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/hmi8_gpt8_disp_hud_e2e505");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("HMI8_GPT8_DISP_FB0HGPH_SHM24_E2E_OK!");
	return 0x63;
}

static int run_mgnv_506(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/hmi8_gpt8_disp_hud_e2e505");
	(void)sys1(10, (uint32_t)"/tmp/mmgpu8_nvram8_bam_hud_e2e506");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len506 = unpack_zrle_dict(g_mmgpu8_nvram8_bam_hud_e2e506_zrle, (uint32_t)sizeof(g_mmgpu8_nvram8_bam_hud_e2e506_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/mmgpu8_nvram8_bam_hud_e2e506", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len506 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len506) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_mg_xml506[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.mg506</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len506,
	                                               k_mg_xml506, (uint32_t)(sizeof(k_mg_xml506) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/mmgpu8_nvram8_bam_hud_e2e506", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/mmgpu8_nvram8_bam_hud_e2e506", "--mgnv-506", (char *)0 };
	char *cev[2] = { "MGNV506_ENV=506", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/mmgpu8_nvram8_bam_hud_e2e506", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5061 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "MGNV_506", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5062;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5063 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5060u + s;
		uint32_t b = 0xe506u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_mg8 = 0ull, rx_nv8 = 0ull, rx_bm = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "MG506", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "mmgpu8", &vt, &rx_mg8, 0, 0) != 0 || vt != 1u || rx_mg8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "nvram8", &vt, &rx_nv8, 0, 0) != 0 || vt != 1u || rx_nv8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "bam_fnv", &vt, &rx_bm, 0, 0) != 0 || vt != 1u || rx_bm == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 25ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5064;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x24) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/mmgpu8_nvram8_bam_hud_e2e506");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("MMGPU8_NVRAM8_BAM_FB0MGNV_SHM25_E2E_OK!");
	return 0x25;
}

static int run_pmpn_507(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/mmgpu8_nvram8_bam_hud_e2e506");
	(void)sys1(10, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len507 = unpack_zrle_dict(g_pmic8_pin8_smp_pmu_hud_e2e507_zrle, (uint32_t)sizeof(g_pmic8_pin8_smp_pmu_hud_e2e507_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len507 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len507) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_pm_xml507[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.pm507</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len507,
	                                               k_pm_xml507, (uint32_t)(sizeof(k_pm_xml507) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/pmic8_pin8_smp_pmu_hud_e2e507", "--pmpn-507", (char *)0 };
	char *cev[2] = { "PMPN507_ENV=507", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5071 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "PMPN_507", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5072;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5073 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5070u + s;
		uint32_t b = 0xe507u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_pm8 = 0ull, rx_pn8 = 0ull, rx_sp = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "PM507", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pmic8", &vt, &rx_pm8, 0, 0) != 0 || vt != 1u || rx_pm8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pin8", &vt, &rx_pn8, 0, 0) != 0 || vt != 1u || rx_pn8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "smp_fnv", &vt, &rx_sp, 0, 0) != 0 || vt != 1u || rx_sp == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 26ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5074;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x26) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("PMIC8_PIN8_SMP4_FB0PM57_SHM26_E2E_OK!");
	return 0x27;
}

static int run_acsg_508(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507");
	(void)sys1(10, (uint32_t)"/tmp/acsu8_gpt8aux_soc_hud_e2e508");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len508 = unpack_zrle_dict(g_acsu8_gpt8aux_soc_hud_e2e508_zrle, (uint32_t)sizeof(g_acsu8_gpt8aux_soc_hud_e2e508_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/acsu8_gpt8aux_soc_hud_e2e508", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len508 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len508) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_ac_xml508[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.ac508</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len508,
	                                               k_ac_xml508, (uint32_t)(sizeof(k_ac_xml508) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/acsu8_gpt8aux_soc_hud_e2e508", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/acsu8_gpt8aux_soc_hud_e2e508", "--acsg-508", (char *)0 };
	char *cev[2] = { "ACSG508_ENV=508", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/acsu8_gpt8aux_soc_hud_e2e508", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5081 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "ACSG_508", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5082;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5083 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5080u + s;
		uint32_t b = 0xe508u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ac8 = 0ull, rx_ga8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "AC508", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "acsu8", &vt, &rx_ac8, 0, 0) != 0 || vt != 1u || rx_ac8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt8aux", &vt, &rx_ga8, 0, 0) != 0 || vt != 1u || rx_ga8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 27ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5084;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x28) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/acsu8_gpt8aux_soc_hud_e2e508");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("ACSU8_GPT8AUX_FS58_FB0AC58_SHM27_E2E_OK!");
	return 0x29;
}

static int run_crgt_509(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507");
	(void)sys1(10, (uint32_t)"/tmp/clk8_gpt29t_soc80_hud_e2e509");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len509 = unpack_zrle_dict(g_clk8_gpt29t_soc80_hud_e2e509_zrle, (uint32_t)sizeof(g_clk8_gpt29t_soc80_hud_e2e509_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/clk8_gpt29t_soc80_hud_e2e509", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len509 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len509) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cr_xml509[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cr509</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len509,
	                                               k_cr_xml509, (uint32_t)(sizeof(k_cr_xml509) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/clk8_gpt29t_soc80_hud_e2e509", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/clk8_gpt29t_soc80_hud_e2e509", "--crgt-509", (char *)0 };
	char *cev[2] = { "CRGT509_ENV=509", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/clk8_gpt29t_soc80_hud_e2e509", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5091 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CRGT_509", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5092;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5093 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5090u + s;
		uint32_t b = 0xe509u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ac8 = 0ull, rx_ga8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CR509", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "clk8", &vt, &rx_ac8, 0, 0) != 0 || vt != 1u || rx_ac8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt29t", &vt, &rx_ga8, 0, 0) != 0 || vt != 1u || rx_ga8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 28ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5094;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x2a) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/clk8_gpt29t_soc80_hud_e2e509");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("CLK8_GPT29T_CP59_FB0CR59_SHM28_E2E_OK!");
	return 0x2b;
}

static int run_cap_510(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507");
	(void)sys1(10, (uint32_t)"/tmp/soc510_all18_cdev128_cap_e2e510");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len510 = unpack_zrle_dict(g_soc510_all18_cdev128_cap_e2e510_zrle, (uint32_t)sizeof(g_soc510_all18_cdev128_cap_e2e510_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/soc510_all18_cdev128_cap_e2e510", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len510 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len510) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cp_xml510[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cp510</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len510,
	                                               k_cp_xml510, (uint32_t)(sizeof(k_cp_xml510) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/soc510_all18_cdev128_cap_e2e510", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/soc510_all18_cdev128_cap_e2e510", "--cap-510", (char *)0 };
	char *cev[2] = { "CAP510_ENV=510", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/soc510_all18_cdev128_cap_e2e510", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5101 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CAPS_510", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5102;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5103 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5100u + s;
		uint32_t b = 0xe510u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ac8 = 0ull, rx_ga8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CP510", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "sub18", &vt, &rx_ac8, 0, 0) != 0 || vt != 1u || rx_ac8 != 18ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev8", &vt, &rx_ga8, 0, 0) != 0 || vt != 1u || rx_ga8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 29ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5104;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x20) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/soc510_all18_cdev128_cap_e2e510");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SUBSYS18_CDEV128B8_CP5A_FB0510_SHM29_E2E_OK!");
	return 0x21;
}

static int run_fmvf_511(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/pmic8_pin8_smp_pmu_hud_e2e507");
	(void)sys1(10, (uint32_t)"/tmp/fam168_vfs5_shm30_hud_e2e511");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);

	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len511 = unpack_zrle_dict(g_fam168_vfs5_shm30_hud_e2e511_zrle, (uint32_t)sizeof(g_fam168_vfs5_shm30_hud_e2e511_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/fam168_vfs5_shm30_hud_e2e511", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len511 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len511) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_fm_xml511[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.fm511</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.skywalk.observe-stats</key><true/>"
		"<key>com.apple.private.skywalk.low-latency-channel</key><true/>"
		"<key>com.apple.private.memorystatus</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"<key>task_for_pid-allow</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len511,
	                                               k_fm_xml511, (uint32_t)(sizeof(k_fm_xml511) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/fam168_vfs5_shm30_hud_e2e511", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/fam168_vfs5_shm30_hud_e2e511", "--fmvf-511", (char *)0 };
	char *cev[2] = { "FMVF511_ENV=511", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/fam168_vfs5_shm30_hud_e2e511", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5111 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "FMVF_511", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5112;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5113 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5110u + s;
		uint32_t b = 0xe511u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ac8 = 0ull, rx_ga8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "FM511", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "fam8", &vt, &rx_ac8, 0, 0) != 0 || vt != 1u || rx_ac8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs8", &vt, &rx_ga8, 0, 0) != 0 || vt != 1u || rx_ga8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 30ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5114;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x22) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/fam168_vfs5_shm30_hud_e2e511");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("FAM168B8_VFS5S8_FP5B_FB0511_SHM30_E2E_OK!");
	return 0x23;
}

static int run_smrl_512(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/fam168_vfs5_shm30_hud_e2e511");
	(void)sys1(10, (uint32_t)"/tmp/smp8_rail16_shm31_hud_e2e512");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len512 = unpack_zrle_dict(g_smp8_rail16_shm31_hud_e2e512_zrle, (uint32_t)sizeof(g_smp8_rail16_shm31_hud_e2e512_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/smp8_rail16_shm31_hud_e2e512", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len512 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len512) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sr_xml512[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sr512</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len512,
	                                               k_sr_xml512, (uint32_t)(sizeof(k_sr_xml512) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/smp8_rail16_shm31_hud_e2e512", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/smp8_rail16_shm31_hud_e2e512", "--smrl-512", (char *)0 };
	char *cev[2] = { "SMRL512_ENV=512", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/smp8_rail16_shm31_hud_e2e512", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5121 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SMRL_512", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5122;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5123 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5120u + s;
		uint32_t b = 0xe512u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_sm8 = 0ull, rx_rl8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SR512", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "smp8", &vt, &rx_sm8, 0, 0) != 0 || vt != 1u || rx_sm8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "rail8", &vt, &rx_rl8, 0, 0) != 0 || vt != 1u || rx_rl8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 31ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5124;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x1e) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/smp8_rail16_shm31_hud_e2e512");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SMP8QGIC_RAIL8SPMI_FP5C_FB0512_SHM31_E2E_OK!");
	return 0x1f;
}

static int run_bltl_513(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/smp8_rail16_shm31_hud_e2e512");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len513 = unpack_zrle_dict(g_blsp8_tlmm8_shm32_hud_e2e513_zrle, (uint32_t)sizeof(g_blsp8_tlmm8_shm32_hud_e2e513_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len513 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len513) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_bt_xml513[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.bt513</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len513,
	                                               k_bt_xml513, (uint32_t)(sizeof(k_bt_xml513) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/blsp8_tlmm8_shm32_hud_e2e513", "--bltl-513", (char *)0 };
	char *cev[2] = { "BLTL513_ENV=513", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5131 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "BLTL_513", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5132;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5133 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5130u + s;
		uint32_t b = 0xe513u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_bl8 = 0ull, rx_tl8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "BT513", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "blsp8", &vt, &rx_bl8, 0, 0) != 0 || vt != 1u || rx_bl8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "tlmm8", &vt, &rx_tl8, 0, 0) != 0 || vt != 1u || rx_tl8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 32ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5134;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x1c) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("BLSP8QUP_TLMM113B8_FP5D_FB0513_SHM32_E2E_OK!");
	return 0x1d;
}

static int run_usgc_514(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/usb8_gcc16_tsens_shm33_e2e514");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len514 = unpack_zrle_dict(g_usb8_gcc16_tsens_shm33_e2e514_zrle, (uint32_t)sizeof(g_usb8_gcc16_tsens_shm33_e2e514_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/usb8_gcc16_tsens_shm33_e2e514", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len514 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len514) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_ug_xml514[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.ug514</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len514,
	                                               k_ug_xml514, (uint32_t)(sizeof(k_ug_xml514) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/usb8_gcc16_tsens_shm33_e2e514", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/usb8_gcc16_tsens_shm33_e2e514", "--usgc-514", (char *)0 };
	char *cev[2] = { "USGC514_ENV=514", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/usb8_gcc16_tsens_shm33_e2e514", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5141 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "USGC_514", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5142;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5143 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5140u + s;
		uint32_t b = 0xe514u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ut8 = 0ull, rx_gc8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "UG514", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "usb8", &vt, &rx_ut8, 0, 0) != 0 || vt != 1u || rx_ut8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gcc8", &vt, &rx_gc8, 0, 0) != 0 || vt != 1u || rx_gc8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 33ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5144;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x1a) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/usb8_gcc16_tsens_shm33_e2e514");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("USB8TSENS5_GCC16P8_FP5E_FB0514_SHM33_E2E_OK!");
	return 0x1b;
}

static int run_smdp_515(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/smem8_disp8_mdss_shm34_e2e515");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len515 = unpack_zrle_dict(g_smem8_disp8_mdss_shm34_e2e515_zrle, (uint32_t)sizeof(g_smem8_disp8_mdss_shm34_e2e515_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/smem8_disp8_mdss_shm34_e2e515", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len515 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len515) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_sd_xml515[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.sd515</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len515,
	                                               k_sd_xml515, (uint32_t)(sizeof(k_sd_xml515) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/smem8_disp8_mdss_shm34_e2e515", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/smem8_disp8_mdss_shm34_e2e515", "--smdp-515", (char *)0 };
	char *cev[2] = { "SMDP515_ENV=515", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/smem8_disp8_mdss_shm34_e2e515", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5151 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "SMDP_515", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5152;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5153 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5150u + s;
		uint32_t b = 0xe515u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ut8 = 0ull, rx_gc8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "SD515", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "smem8", &vt, &rx_ut8, 0, 0) != 0 || vt != 1u || rx_ut8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "disp8", &vt, &rx_gc8, 0, 0) != 0 || vt != 1u || rx_gc8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 34ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5154;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x18) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/smem8_disp8_mdss_shm34_e2e515");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("SMEM8BIMC_DISP8MDSS_FP5F_FB0515_SHM34_E2E_OK!");
	return 0x19;
}

static int run_gvfs_516(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/gpt8_vfs8_emmc_shm35_e2e516");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len516 = unpack_zrle_dict(g_gpt8_vfs8_emmc_shm35_e2e516_zrle, (uint32_t)sizeof(g_gpt8_vfs8_emmc_shm35_e2e516_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/gpt8_vfs8_emmc_shm35_e2e516", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len516 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len516) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_gv_xml516[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.gv516</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len516,
	                                               k_gv_xml516, (uint32_t)(sizeof(k_gv_xml516) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/gpt8_vfs8_emmc_shm35_e2e516", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/gpt8_vfs8_emmc_shm35_e2e516", "--gvfs-516", (char *)0 };
	char *cev[2] = { "GVFS516_ENV=516", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/gpt8_vfs8_emmc_shm35_e2e516", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5161 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "GVFS_516", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5162;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5163 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5160u + s;
		uint32_t b = 0xe516u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ut8 = 0ull, rx_gc8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "GV516", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "gpt8", &vt, &rx_ut8, 0, 0) != 0 || vt != 1u || rx_ut8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "vfs8", &vt, &rx_gc8, 0, 0) != 0 || vt != 1u || rx_gc8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 35ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5164;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x16) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/gpt8_vfs8_emmc_shm35_e2e516");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("GPT29B8_VFS8PHYS5_FP60_FB0516_SHM35_E2E_OK!");
	return 0x17;
}

static int run_irdm_517(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/irq8_dma8_pwr_shm36_e2e517");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len517 = unpack_zrle_dict(g_irq8_dma8_pwr_shm36_e2e517_zrle, (uint32_t)sizeof(g_irq8_dma8_pwr_shm36_e2e517_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/irq8_dma8_pwr_shm36_e2e517", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len517 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len517) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_id_xml517[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.id517</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len517,
	                                               k_id_xml517, (uint32_t)(sizeof(k_id_xml517) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/irq8_dma8_pwr_shm36_e2e517", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/irq8_dma8_pwr_shm36_e2e517", "--irdm-517", (char *)0 };
	char *cev[2] = { "IRDM517_ENV=517", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/irq8_dma8_pwr_shm36_e2e517", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5171 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "IRDM_517", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5172;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5173 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5170u + s;
		uint32_t b = 0xe517u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ut8 = 0ull, rx_gc8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "ID517", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "irq8", &vt, &rx_ut8, 0, 0) != 0 || vt != 1u || rx_ut8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dma8", &vt, &rx_gc8, 0, 0) != 0 || vt != 1u || rx_gc8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 36ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5174;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x14) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/irq8_dma8_pwr_shm36_e2e517");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("IRQ8QGIC_DMA8PWR18_FP61_FB0517_SHM36_E2E_OK!");
	return 0x15;
}

static int run_cshm_518(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/cdev8_shm8_smp_shm37_e2e518");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len518 = unpack_zrle_dict(g_cdev8_shm8_smp_shm37_e2e518_zrle, (uint32_t)sizeof(g_cdev8_shm8_smp_shm37_e2e518_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/cdev8_shm8_smp_shm37_e2e518", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len518 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len518) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cs_xml518[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.cs518</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len518,
	                                               k_cs_xml518, (uint32_t)(sizeof(k_cs_xml518) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/cdev8_shm8_smp_shm37_e2e518", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/cdev8_shm8_smp_shm37_e2e518", "--cshm-518", (char *)0 };
	char *cev[2] = { "CSHM518_ENV=518", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/cdev8_shm8_smp_shm37_e2e518", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5181 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "CSHM_518", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5182;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5183 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5180u + s;
		uint32_t b = 0xe518u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ut8 = 0ull, rx_gc8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "CS518", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "cdev8", &vt, &rx_ut8, 0, 0) != 0 || vt != 1u || rx_ut8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm8", &vt, &rx_gc8, 0, 0) != 0 || vt != 1u || rx_gc8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 37ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5184;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x12) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/cdev8_shm8_smp_shm37_e2e518");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("CDEV8SUB18_SHM8AR37_FP62_FB0518_SHM37_E2E_OK!");
	return 0x13;
}

static int run_dtpm_519(void) {
	uint32_t stask = (uint32_t)sys0(-28);
	uint32_t sreply = (uint32_t)sys0(-26);
	int self_pid = sys0(20);
	if (stask == 0u || sreply == 0u || self_pid <= 1) return 0xb1;

	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/blsp8_tlmm8_shm32_hud_e2e513");
	(void)sys1(10, (uint32_t)"/tmp/dtb8_pmic8_clk_shm38_e2e519");

	int ufd = sys3e(5, (uint32_t)"/tmp/libui431.dylib", 0x0601u, 0644u);
	if (ufd < 0 || write_all(ufd, (const char *)g_libui431_img, (int)sizeof(g_libui431_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)ufd);
	int plfd = sys3e(5, (uint32_t)"/tmp/libplug433.dylib", 0x0601u, 0644u);
	if (plfd < 0 || write_all(plfd, (const char *)g_libplug433_img, (int)sizeof(g_libplug433_img)) < 0) return 0xb4;
	sys1(6, (uint32_t)plfd);

	uint32_t raw_len519 = unpack_zrle_dict(g_dtb8_pmic8_clk_shm38_e2e519_zrle, (uint32_t)sizeof(g_dtb8_pmic8_clk_shm38_e2e519_zrle));
	int dbin_w = sys3e(5, (uint32_t)"/tmp/dtb8_pmic8_clk_shm38_e2e519", 0x0601u, 0755u);
	if (dbin_w < 0 || raw_len519 < 4096u || write_all(dbin_w, (const char *)g_zrle_buf, (int)raw_len519) < 0) return 0xb4;
	sys1(6, (uint32_t)dbin_w);

	static const char k_cs_xml519[] =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
		"<plist version=\"1.0\"><dict>"
		"<key>com.apple.msm8909.dp519</key><true/>"
		"<key>com.apple.private.skywalk.register-user-pipe</key><true/>"
		"<key>com.apple.private.skywalk.register-net-if</key><true/>"
		"<key>com.apple.private.skywalk.register-flow-switch</key><true/>"
		"<key>com.apple.private.skywalk.observe-all</key><true/>"
		"<key>com.apple.private.necp.match</key><true/>"
		"<key>com.apple.private.necp.policies</key><true/>"
		"<key>com.apple.private.network.socket-delegate</key><true/>"
		"<key>com.apple.private.vfs.openbyid</key><true/>"
		"<key>com.apple.system-task-ports</key><true/>"
		"</dict></plist>";
	uint8_t exp_cdhash[20];
	memset(exp_cdhash, 0, sizeof(exp_cdhash));
	uint32_t cs_len = build_sec_necp_csblob_ent458(g_zrle_buf, raw_len519,
	                                               k_cs_xml519, (uint32_t)(sizeof(k_cs_xml519) - 1u), exp_cdhash);
	if (cs_len == 0u) return 0xb5;

	int dbin = sys3e(5, (uint32_t)"/tmp/dtb8_pmic8_clk_shm38_e2e519", 0u, 0u);
	if (dbin < 0) return 0xb5;
	(void)sys3e(92, (uint32_t)dbin, 2u, 1u);
	struct user32_fsignatures440 fsig;
	fsig.fs_file_start = 0ull;
	fsig.fs_blob_start = (uint32_t)g_cs_superblob440;
	fsig.fs_blob_size = cs_len;
	if (sys3e(92, (uint32_t)dbin, 59u, (uint32_t)&fsig) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb5;
	}

	uint32_t bs_port = 0u;
	if (sys3(-16, stask, 1u, (uint32_t)&bs_port) != 0 || bs_port == 0u ||
	    sys4(-21, stask, bs_port, bs_port, 20u) != 0 ||
	    mig_set_bootstrap_port(stask, sreply, bs_port) != 0) {
		sys1(6, (uint32_t)dbin);
		return 0xb6;
	}

	int cpid = 0;
	char *cav[3] = { "/tmp/dtb8_pmic8_clk_shm38_e2e519", "--dtpm-519", (char *)0 };
	char *cev[2] = { "DTPM519_ENV=519", (char *)0 };
	int spw_rc = sys5_errno(244, (uint32_t)&cpid, (uint32_t)"/tmp/dtb8_pmic8_clk_shm38_e2e519", 0u, (uint32_t)cav, (uint32_t)cev);
	sys1(6, (uint32_t)dbin);
	if (spw_rc != 0 || cpid <= 2) return 0xb6;

	#pragma pack(push, 4)
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_port_desc32 sp;
		uint32_t srv_pid;
		uint8_t tr[64];
	} reg_rx;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, sup_pid, bplist_len;
	} rpc_q;
	struct {
		struct mach_hdr32 h;
		uint32_t desc_cnt;
		struct mach_ool_desc32 ool;
		uint32_t magic, bplist_len, fb_hash;
		uint8_t tr[64];
	} rpc_p;
	#pragma pack(pop)

	memset(&reg_rx, 0, sizeof(reg_rx));
	if (mach_msg7(&reg_rx, 0x102u, 0u, sizeof(reg_rx), bs_port, 10000u, 0u) != 0 ||
	    reg_rx.h.msgh_id != 0x5191 || (reg_rx.h.msgh_bits & 0x80000000u) == 0u ||
	    reg_rx.sp.name == 0u || reg_rx.srv_pid != (uint32_t)cpid) {
		return 0xb7;
	}
	uint32_t srv_port = reg_rx.sp.name;

	uint32_t q_va = 0u;
	if (sys4(-10, stask, (uint32_t)&q_va, 4096u, 1u) != 0 || q_va == 0u) return 0xb8;
	struct s_cf_kv436 req_kvs[2] = {
		{ "op", 2u, 0ull, "DTPM_519", 8u },
		{ "sup_pid", 1u, (uint64_t)(uint32_t)self_pid, 0, 0u },
	};
	int q_bplen = s_bplist_encode((void *)q_va, 4096u, req_kvs, 2u);
	if (q_bplen <= 24) return 0xb8;

	memset(&rpc_q, 0, sizeof(rpc_q));
	rpc_q.h.msgh_bits = 0x80000000u | 19u | (21u << 8);
	rpc_q.h.msgh_size = sizeof(rpc_q);
	rpc_q.h.msgh_remote_port = srv_port;
	rpc_q.h.msgh_local_port = sreply;
	rpc_q.h.msgh_id = 0x5192;
	rpc_q.desc_cnt = 1u;
	rpc_q.ool.address = q_va;
	rpc_q.ool.size = 4096u;
	rpc_q.ool.deallocate = 1u;
	rpc_q.ool.copy = 1u;
	rpc_q.ool.type = 1u;
	rpc_q.magic = 0x58504331u;
	rpc_q.sup_pid = (uint32_t)self_pid;
	rpc_q.bplist_len = (uint32_t)q_bplen;

	memset(&rpc_p, 0, sizeof(rpc_p));
	if (mach_msg7(&rpc_q, 1u, sizeof(rpc_q), 0u, 0u, 0u, 0u) != 0) return 0xb8;
	if (mach_msg7(&rpc_p, 0x03000102u, 0u, sizeof(rpc_p), sreply, 8000u, 0u) != 0 ||
	    rpc_p.h.msgh_id != 0x5193 || (rpc_p.h.msgh_bits & 0x80000000u) == 0u ||
	    rpc_p.desc_cnt != 1u || rpc_p.magic != 0x58504331u ||
	    rpc_p.ool.address == 0u || rpc_p.ool.size != 4096u || rpc_p.fb_hash == 0u) {
		return 0xb9;
	}

	uint32_t exp_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		uint32_t a = 0x5193u + s;
		uint32_t b = 0xe519u ^ (s << 4);
		uint32_t v = (((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)cpid & 0xffu));
		exp_xor ^= v;
	}

	const void *rep_blob = (const void *)rpc_p.ool.address;
	uint32_t vt = 0u, st_len = 0u;
	const void *st_ptr = 0;
	uint64_t rx_ut8 = 0ull, rx_gc8 = 0ull, rx_fs = 0ull, rx_shm = 0ull, rx_wq = 0ull;
	if (s_bplist_get(rep_blob, rpc_p.bplist_len, "status", &vt, 0, &st_ptr, &st_len) != 0 ||
	    vt != 2u || st_len != 5u || !s_memeq436(st_ptr, "DP519", 5u) ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "dtb8", &vt, &rx_ut8, 0, 0) != 0 || vt != 1u || rx_ut8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "pmic8", &vt, &rx_gc8, 0, 0) != 0 || vt != 1u || rx_gc8 != 8ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "soc_fnv", &vt, &rx_fs, 0, 0) != 0 || vt != 1u || rx_fs == 0ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "shm_pages", &vt, &rx_shm, 0, 0) != 0 || vt != 1u || rx_shm < 38ull ||
	    s_bplist_get(rep_blob, rpc_p.bplist_len, "wq_xor", &vt, &rx_wq, 0, 0) != 0 || vt != 1u || (uint32_t)rx_wq != exp_xor) {
		sys3(-12, stask, rpc_p.ool.address, 4096u);
		return 0xb9;
	}
	sys3(-12, stask, rpc_p.ool.address, 4096u);

	struct mach_hdr32 ack;
	memset(&ack, 0, sizeof(ack));
	ack.msgh_bits = 19u;
	ack.msgh_size = sizeof(ack);
	ack.msgh_remote_port = srv_port;
	ack.msgh_id = 0x5194;
	if (mach_msg7(&ack, 1u, sizeof(ack), 0u, 0u, 0u, 0u) != 0) return 0xba;

	int cst = 0;
	sys4(7, (uint32_t)cpid, (uint32_t)&cst, 0u, 0u);
	if (((cst >> 8) & 0xff) != 0x10) return 0xba;

	(void)mig_set_bootstrap_port(stask, sreply, 0u);
	(void)sys1(10, (uint32_t)"/tmp/dtb8_pmic8_clk_shm38_e2e519");
	(void)sys1(10, (uint32_t)"/tmp/libplug433.dylib");
	(void)sys1(10, (uint32_t)"/tmp/libui431.dylib");
	sys2(-18, stask, srv_port);
	sys2(-18, stask, bs_port);
	sys2(-18, stask, sreply);

	cputs("DTB325B8_PMIC8CLK_FP63_FB0519_SHM38_E2E_OK!");
	return 0x11;
}

int sysinfo_main(int argc, char **argv) {
	if (argc >= 2 && streq(argv[1], "--dtpm_519")) {
		return run_dtpm_519();
	}
	if (argc >= 2 && streq(argv[1], "--cshm_518")) {
		return run_cshm_518();
	}
	if (argc >= 2 && streq(argv[1], "--irdm_517")) {
		return run_irdm_517();
	}
	if (argc >= 2 && streq(argv[1], "--gvfs_516")) {
		return run_gvfs_516();
	}
	if (argc >= 2 && streq(argv[1], "--smdp_515")) {
		return run_smdp_515();
	}
	if (argc >= 2 && streq(argv[1], "--usgc_514")) {
		return run_usgc_514();
	}
	if (argc >= 2 && streq(argv[1], "--bltl_513")) {
		return run_bltl_513();
	}
	if (argc >= 2 && streq(argv[1], "--smrl_512")) {
		return run_smrl_512();
	}
	if (argc >= 2 && streq(argv[1], "--fmvf_511")) {
		return run_fmvf_511();
	}
	if (argc >= 2 && streq(argv[1], "--cap_510")) {
		return run_cap_510();
	}
	if (argc >= 2 && streq(argv[1], "--crgt_509")) {
		return run_crgt_509();
	}
	if (argc >= 2 && streq(argv[1], "--acsg_508")) {
		return run_acsg_508();
	}
	if (argc >= 2 && streq(argv[1], "--pmpn_507")) {
		return run_pmpn_507();
	}
	if (argc >= 2 && streq(argv[1], "--mgnv_506")) {
		return run_mgnv_506();
	}
	if (argc >= 2 && streq(argv[1], "--hgph_505")) {
		return run_hgph_505();
	}
	if (argc >= 2 && streq(argv[1], "--srbs_504")) {
		return run_srbs_504();
	}
	if (argc >= 2 && streq(argv[1], "--qwv_503")) {
		return run_qwv_503();
	}
	if (argc >= 2 && streq(argv[1], "--sdap_502")) {
		return run_sdap_502();
	}
	if (argc >= 2 && streq(argv[1], "--ustc_501")) {
		return run_ustc_501();
	}
	if (argc >= 2 && streq(argv[1], "--cap_500")) {
		return run_cap_500();
	}
	if (argc >= 2 && streq(argv[1], "--pems_499")) {
		return run_pems_499();
	}
	if (argc >= 2 && streq(argv[1], "--dmsh_498")) {
		return run_dmsh_498();
	}
	if (argc >= 2 && streq(argv[1], "--ggph_497")) {
		return run_ggph_497();
	}
	if (argc >= 2 && streq(argv[1], "--arvp_496")) {
		return run_arvp_496();
	}
	if (argc >= 2 && streq(argv[1], "--sttu_495")) {
		return run_sttu_495();
	}
	if (argc >= 2 && streq(argv[1], "--bvw4_494")) {
		return run_bvw4_494();
	}
	if (argc >= 2 && streq(argv[1], "--sp29_493")) {
		return run_sp29_493();
	}
	if (argc >= 2 && streq(argv[1], "--dtb325_492")) {
		return run_dtb325_492();
	}
	if (argc >= 2 && streq(argv[1], "--livehw8_491")) {
		return run_livehw8_491();
	}
	if (argc >= 2 && streq(argv[1], "--cdev128_490")) {
		return run_cdev128_490();
	}
	if (argc >= 2 && streq(argv[1], "--full108_489")) {
		return run_full108_489();
	}
	if (argc >= 2 && streq(argv[1], "--fw96_488")) {
		return run_fw96_488();
	}
	if (argc >= 2 && streq(argv[1], "--cdev88_487")) {
		return run_cdev88_487();
	}
	if (argc >= 2 && streq(argv[1], "--gptall29_486")) {
		return run_gptall29_486();
	}
	if (argc >= 2 && streq(argv[1], "--full64vfs485")) {
		return run_full64vfs485();
	}
	if (argc >= 2 && streq(argv[1], "--gptslice484")) {
		return run_gptslice484();
	}
	if (argc >= 2 && streq(argv[1], "--board48e2e483")) {
		return run_board48e2e483();
	}
	if (argc >= 2 && streq(argv[1], "--iomape2e482")) {
		return run_iomape2e482();
	}
	if (argc >= 2 && streq(argv[1], "--drvdiag481")) {
		return run_drvdiag481();
	}
	if (argc >= 2 && streq(argv[1], "--cdev32e2e480")) {
		return run_cdev32e2e480();
	}
	if (argc >= 2 && streq(argv[1], "--socgolden479")) {
		return run_socgolden479();
	}
	if (argc >= 2 && streq(argv[1], "--subsysfull478")) {
		return run_subsysfull478();
	}
	if (argc >= 2 && streq(argv[1], "--hwbench477")) {
		return run_hwbench477();
	}
	if (argc >= 2 && streq(argv[1], "--socfull476")) {
		return run_socfull476();
	}
	if (argc >= 2 && streq(argv[1], "--drve2e475")) {
		return run_drve2e475();
	}
	if (argc >= 2 && streq(argv[1], "--skydual474")) {
		return run_skydual474();
	}
	if (argc >= 2 && streq(argv[1], "--skymux472")) {
		return run_skymux472();
	}
	if (argc >= 2 && streq(argv[1], "--skyflow473")) {
		return run_skyflow473();
	}
	if (argc >= 2 && streq(argv[1], "--skypsynch471")) {
		return run_skypsynch471();
	}
	if (argc >= 2 && streq(argv[1], "--vm32shmk470")) {
		return run_vm32shmk470();
	}
	if (argc >= 2 && streq(argv[1], "--vm32sae469")) {
		return run_vm32sae469();
	}
	if (argc >= 2 && streq(argv[1], "--kdbgext468")) {
		return run_kdbgext468();
	}
	if (argc >= 2 && streq(argv[1], "--ipcspace467")) {
		return run_ipcspace467();
	}
	if (argc >= 2 && streq(argv[1], "--dbgzone466")) {
		return run_dbgzone466();
	}
	if (argc >= 2 && streq(argv[1], "--clkpset465")) {
		return run_clkpset465();
	}
	if (argc >= 2 && streq(argv[1], "--vchtrk464")) {
		return run_vchtrk464();
	}
	if (argc >= 2 && streq(argv[1], "--nagkev463")) {
		return run_nagkev463();
	}
	if (argc >= 2 && streq(argv[1], "--tcppol462")) {
		return run_tcppol462();
	}
	if (argc >= 2 && streq(argv[1], "--tknqos461")) {
		return run_tknqos461();
	}
	if (argc >= 2 && streq(argv[1], "--psemmsf460")) {
		return run_psemmsf460();
	}
	if (argc >= 2 && streq(argv[1], "--excpmtu459")) {
		return run_excpmtu459();
	}
	if (argc >= 2 && streq(argv[1], "--icmp6pset458")) {
		return run_icmp6pset458();
	}
	if (argc >= 2 && streq(argv[1], "--raw6port457")) {
		return run_raw6port457();
	}
	if (argc >= 2 && streq(argv[1], "--esp6fd456")) {
		return run_esp6fd456();
	}
	if (argc >= 2 && streq(argv[1], "--pktapah455")) {
		return run_pktapah455();
	}
	if (argc >= 2 && streq(argv[1], "--ipsec454")) {
		return run_ipsec454();
	}
	if (argc >= 2 && streq(argv[1], "--pflogbond")) {
		return run_pflogbond();
	}
	if (argc >= 2 && streq(argv[1], "--rrgifclk")) {
		return run_rrgifclk();
	}
	if (argc >= 2 && streq(argv[1], "--fsevmvlan")) {
		return run_fsevmvlan();
	}
	if (argc >= 2 && streq(argv[1], "--spawnvfp")) {
		return run_spawnvfp();
	}
	if (argc >= 2 && streq(argv[1], "--sysvbind")) {
		return run_sysvbind();
	}
	if (argc >= 2 && streq(argv[1], "--vmswap")) {
		return run_vmswap();
	}
	if (argc >= 2 && streq(argv[1], "--linkfifo")) {
		return run_linkfifo();
	}
	if (argc >= 2 && streq(argv[1], "--vfsatpeer")) {
		return run_vfsatpeer();
	}
	if (argc >= 2 && streq(argv[1], "--psynchmcast")) {
		return run_psynchmcast();
	}
	if (argc >= 2 && streq(argv[1], "--routeicmp")) {
		return run_routeicmp();
	}
	if (argc >= 2 && streq(argv[1], "--utunxattr")) {
		return run_utunxattr();
	}
	if (argc >= 2 && streq(argv[1], "--pfbpf")) {
		return run_pfbpf();
	}
	if (argc >= 2 && streq(argv[1], "--sbxpers")) {
		return run_sbxpers();
	}
	if (argc >= 2 && streq(argv[1], "--secnecp")) {
		return run_secnecp();
	}
	if (argc >= 2 && streq(argv[1], "--wlnecp")) {
		return run_wlnecp();
	}
	if (argc >= 2 && streq(argv[1], "--evjet")) {
		return run_evjet();
	}
	if (argc >= 2 && streq(argv[1], "--cfcoal")) {
		return run_cfcoal();
	}
	if (argc >= 2 && streq(argv[1], "--kdbgd")) {
		return run_kdbgd();
	}
	if (argc >= 2 && streq(argv[1], "--evtd")) {
		return run_evtd();
	}
	if (argc >= 2 && streq(argv[1], "--gcdd")) {
		return run_gcdd();
	}
	if (argc >= 2 && streq(argv[1], "--procd")) {
		return run_procd();
	}
	if (argc >= 2 && streq(argv[1], "--spawnd")) {
		return run_spawnd();
	}
	if (argc >= 2 && streq(argv[1], "--dyldd")) {
		return run_dyldd();
	}
	if (argc >= 2 && streq(argv[1], "--sysd")) {
		return run_sysd();
	}
	if (argc >= 2 && streq(argv[1], "--dlsh")) {
		return run_dlsh();
	}
	if (argc >= 2 && streq(argv[1], "--jitd")) {
		return run_jitd();
	}
	if (argc >= 2 && streq(argv[1], "--jcli")) {
		return run_jcli();
	}
	if (argc >= 2 && streq(argv[1], "--machd")) {
		return run_machd();
	}
	if (argc >= 2 && streq(argv[1], "--mcli")) {
		return run_mcli();
	}
	if (argc >= 2 && streq(argv[1], "--ipcd")) {
		return run_ipcd();
	}
	if (argc >= 2 && streq(argv[1], "--jobd")) {
		return run_jobd();
	}
	if (argc >= 2 && streq(argv[1], "--sh")) {
		return run_sh();
	}
	if (argc >= 2 && streq(argv[1], "--ptyd")) {
		return run_ptyd();
	}
	if (argc >= 2 && streq(argv[1], "--mux6")) {
		return run_mux6();
	}
	if (argc >= 2 && streq(argv[1], "--netd")) {
		return run_netd();
	}
	int ok = (argc >= 2 && streq(argv[1], "--live") && g_sysinfo_tag == 0x53595349u && g_sysinfo_runs == 0u);
	g_sysinfo_runs = 1u;
	int mib[2] = { 6, 3 }, ncpu = 0; uint32_t len = 4;
	sys6(202, (uint32_t)mib, 2u, (uint32_t)&ncpu, (uint32_t)&len, 0, 0);
	uint32_t pmic[4] = { 0, 0, 0, 0 };
	int pfd = sys3(5, (uint32_t)"/dev/pmic0", 0, 0);
	if (pfd >= 0) { sys3(3, (uint32_t)pfd, (uint32_t)pmic, 16u); sys1(6, (uint32_t)pfd); }
	if (ok && ncpu == 4 && pmic[0] == 0x39384d50u) {
		cputs("SYSINFO_BIN_OK!");
		return 0x77;
	}
	cputs("SYSINFO_FAIL!");
	return 0xfe;
}

__attribute__((naked, used)) void _start(void) {
	__asm__ volatile(
		"ldr r0, [sp, #0]\n\t"
		"add r1, sp, #4\n\t"
		"bic sp, sp, #7\n\t"
		"bl _sysinfo_main\n\t"
		"mov r12, #1\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
