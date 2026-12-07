typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;

extern int xsys_getpid(void);
extern int xsys_getpgrp(void);
extern int xsys_sigprocmask(int how, const uint32_t *mask, uint32_t *omask);
extern int xsys_posix_spawn_simple(int *out_pid, const char *path, char **argv, char **envp);
extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern uint32_t xsys_urandom32(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_worker_ctor = 0u;

__attribute__((constructor))
static void worker_ctor(void) {
	g_worker_ctor = xsys_step_order(2u);
}

static int w_streq(const char *a, const char *b) {
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

int main(int argc, char **argv) {
	if (g_worker_ctor != 3u) return 0xe1;
	if (xsys_step_order(3u) != 4u) return 0xe2;
	if (argc != 3 || !w_streq(argv[1], "--worker") || !w_streq(argv[2], "432")) return 0xe3;

	/* 1. Verify POSIX_SPAWN_SETPGROUP (pgid == pid) */
	int pid = xsys_getpid();
	int pgid = xsys_getpgrp();
	if (pid <= 2 || pgid != pid) return 0xe4;

	/* 2. Verify POSIX_SPAWN_SETSIGMASK (SIGUSR1 = 30 -> bit 29 is masked) */
	uint32_t smask = 0u;
	if (xsys_sigprocmask(0, (const uint32_t *)0, &smask) != 0) return 0xe5;
	if ((smask & (1u << 29)) == 0u) return 0xe6;

	/* 3. Exercise libSystem.B.dylib's xsys_posix_spawn_simple -> ENOENT (2) */
	int dummy_pid = 0;
	char *nav[2] = { "/tmp/no_such_432", (char *)0 };
	char *nev[1] = { (char *)0 };
	if (xsys_posix_spawn_simple(&dummy_pid, "/tmp/no_such_432", nav, nev) != 2) return 0xe7;

	/* 4. Read PSFA_OPEN-redirected stdin (FD 0 <- /tmp/spw_in) */
	char ibuf[20];
	for (int i = 0; i < 20; i++) ibuf[i] = 0;
	int nr = xsys_read(0, ibuf, 16u);
	if (nr != 16 || !w_streq(ibuf, "SPAWN_STDIN_432\n")) return 0xe8;

	/* 5. Write to PSFA_OPEN-redirected stderr (FD 2 -> /tmp/spw_err) */
	if (xsys_write(2, "SPW_ERR_LOG_OK\n", 15u) != 15) return 0xe9;

	/* 6. Announce readiness + ASLR &main over PSFA_DUP2 stdout pipe (FD 1) */
	static const char hx[] = "0123456789abcdef";
	char rdy[20];
	rdy[0] = 'S'; rdy[1] = 'P'; rdy[2] = 'W'; rdy[3] = '_'; rdy[4] = 'R';
	rdy[5] = 'E'; rdy[6] = 'A'; rdy[7] = 'D'; rdy[8] = 'Y'; rdy[9] = ':';
	uint32_t mva = (uint32_t)&main;
	for (int i = 0; i < 8; i++) rdy[10 + i] = hx[(mva >> (28 - i * 4)) & 0xfu];
	rdy[18] = '\n';
	if (xsys_write(1, rdy, 19u) != 19) return 0xea;

	/* 7. Wait on PSFA_DUP2 control pipe (FD 3) while parent runs task_for_pid + TASK_DYLD_INFO + mach_vm_read_overwrite! */
	char go = 0;
	if (xsys_read(3, &go, 1u) != 1 || go != 'G') return 0xeb;

	/* 8. Render #432 banner band to ST7789 /dev/fb0 via /tmp/libui431.dylib */
	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(226u, 250u, 0xffe0u, &fb_hash) != 0 || fb_hash == 0u) return 0xec;

	return 0x6c;
}
