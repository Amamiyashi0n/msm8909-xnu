typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned int uintptr_t;

extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xsys_report_bootstrap(uint32_t magic, uint32_t main_va, uint32_t fb_hash, uint32_t seq);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_app_ctor_argc = 0u;

__attribute__((constructor))
static void app_init_ctor(int argc, const char **argv, const char **envp, const char **apple) {
	(void)argv; (void)envp; (void)apple;
	if (xsys_step_order(2u) == 3u) {
		g_app_ctor_argc = (uint32_t)argc;
	}
}

static int s_eq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

int main(int argc, char **argv, char **envp, char **apple) {
	if (argc != 3 || g_app_ctor_argc != 3u) return 0xe1;
	if (!s_eq(argv[1], "--pie-ui") || !s_eq(argv[2], "431")) return 0xe2;
	if (!envp || !envp[0] || !s_eq(envp[0], "DYLD_ENV=431")) return 0xe3;
	if (!apple || !apple[0]) return 0xe4;

	uint32_t seq = xsys_step_order(3u);
	if (seq != 4u) return 0xe5;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(200u, 224u, 0x07e0u, &fb_hash) != 0 || fb_hash == 0u) return 0xe6;

	uint32_t mva = (uint32_t)(uintptr_t)&main;
	if (xsys_report_bootstrap(0x4310cafeu, mva, fb_hash, seq) != 0) return 0xe7;
	return 0x6b;
}
