typedef unsigned int uint32_t;

extern int xsys_getpid(void);
extern int xsys_sysctl_ncpu(void);

static volatile uint32_t g_plug_ready = 0u;

__attribute__((constructor))
static void plug_init_ctor(void) {
	if (xsys_sysctl_ncpu() == 4 && xsys_getpid() > 2) {
		g_plug_ready = 0x4330c0deu;
	}
}

__attribute__((used, visibility("default"), noinline))
uint32_t plug_xpc_eval(uint32_t a, uint32_t b) {
	if (g_plug_ready != 0x4330c0deu) return 0u;
	return ((a * 0x01000193u) ^ (b << 7) ^ 0x43300000u) | ((uint32_t)xsys_getpid() & 0xffu);
}
