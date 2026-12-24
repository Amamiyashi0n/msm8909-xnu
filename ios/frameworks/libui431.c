typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

extern int xsys_sysctl_ncpu(void);
extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern uint32_t xsys_urandom32(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);

static volatile uint32_t g_ui_ready = 0u;

__attribute__((constructor))
static void libui_init_ctor(void) {
	if (xsys_sysctl_ncpu() == 4 && xsys_step_order(1u) == 2u) {
		g_ui_ready = 0x4310u;
	}
}

__attribute__((used, visibility("default"), noinline))
int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash) {
	if (g_ui_ready != 0x4310u) return -1;
	int fd = xsys_open("/dev/fb0", 2u, 0u);
	if (fd < 0) return -2;
	char info[40];
	for (int i = 0; i < 40; i++) info[i] = 0;
	int nr = xsys_read(fd, info, 36u);
	if (nr < 24 || info[0] != 'M' || info[8] != 'S') {
		xsys_close(fd);
		return -3;
	}
	uint16_t cmd[3] = { y0, y1, rgb565 };
	if (xsys_write(fd, cmd, 6u) < 0) {
		xsys_close(fd);
		return -4;
	}
	xsys_close(fd);

	uint32_t rng = xsys_urandom32() | xsys_urandom32();
	if (rng == 0u) return -5;
	uint32_t h = 0x811c9dc5u;
	for (int i = 0; i < nr; i++) {
		h ^= (uint8_t)info[i];
		h *= 0x01000193u;
	}
	h ^= rng ^ ((uint32_t)y0 << 16) ^ rgb565;
	if (h == 0u) h = 1u;
	*out_hash = h;
	return 0;
}
