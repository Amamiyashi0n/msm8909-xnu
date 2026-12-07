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
	if (write_all(afd, (const char *)g_dyn_app431_img, (int)sizeof(g_dyn_app431_img)) < 0) {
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
	if (wfd < 0 || write_all(wfd, (const char *)g_spawn_worker432_img, (int)sizeof(g_spawn_worker432_img)) < 0) return 0xb2;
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
	if (xfd < 0 || write_all(xfd, (const char *)g_xpc_srv433_img, (int)sizeof(g_xpc_srv433_img)) < 0) return 0xb3;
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
	if (gbin < 0 || write_all(gbin, (const char *)g_gcd_xpc434_img, (int)sizeof(g_gcd_xpc434_img)) < 0) return 0xb3;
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
	if (ebin < 0 || write_all(ebin, (const char *)g_evt_xpc435_img, (int)sizeof(g_evt_xpc435_img)) < 0) return 0xb3;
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
	if (kbin < 0 || write_all(kbin, (const char *)g_kdbg_wi436_img, (int)sizeof(g_kdbg_wi436_img)) < 0) return 0xb3;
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
	if (cbin < 0 || write_all(cbin, (const char *)g_cfrun_coal437_img, (int)sizeof(g_cfrun_coal437_img)) < 0) return 0xb3;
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

	/* 7. Query rolled-up COALITION_INFO_RESOURCE_USAGE (1) & cleanly TERMINATE + REAP both coalitions! */
	struct coal_rusage437 cru;
	memset(&cru, 0, sizeof(cru));
	uint32_t crusz = sizeof(cru);
	if (sys4_errno437(459 /* SYS_coalition_info */, 1u /* RESOURCE_USAGE */, (uint32_t)&cid_res, (uint32_t)&cru, (uint32_t)&crusz) != 0) return 0xc2;
	if (cru.tasks_started != 1ull || cru.tasks_exited != 1ull || cru.cpu_time == 0ull) return 0xc2;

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
	if (jbin < 0 || write_all(jbin, (const char *)g_evlink_jet438_img, (int)sizeof(g_evlink_jet438_img)) < 0) return 0xb3;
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
		uint8_t  tr[24];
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

int sysinfo_main(int argc, char **argv) {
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
