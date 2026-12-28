/*
 * Genuine 64-bit ARM64 Mach-O PIE binary linked with -no_fixup_chains
 * (emits classic LC_DYLD_INFO_ONLY rebase/bind/lazy_bind opcodes instead of
 * LC_DYLD_CHAINED_FIXUPS) to verify full classic + modern dyld compatibility.
 */
typedef unsigned int uint32_t;
typedef unsigned long size_t;

struct Dl_info { void *dli_fname; void *dli_fbase; const char *dli_sname; void *dli_saddr; };

extern uint32_t ios18_lib_version(void);
extern size_t ios18_strlen(const char *s);
extern int ios18_dladdr(const void *addr, struct Dl_info *info);
extern int sys_open(const char *p, int f, int m);
extern long sys_write(int fd, const void *b, size_t n);
extern int sys_close(int fd);

static uint32_t (*volatile g_ver_fp)(void) = ios18_lib_version;

int main(void) {
	if (g_ver_fp() != 0x00120000u) return 0x51;
	struct Dl_info info;
	info.dli_fname = (void *)0;
	info.dli_fbase = (void *)0;
	info.dli_sname = (const char *)0;
	info.dli_saddr = (void *)0;
	if (ios18_dladdr((const void *)ios18_lib_version, &info) == 0 || !info.dli_fbase) return 0x52;
	int fd = sys_open("/dev/console", 2, 0);
	if (fd >= 0) {
		const char *msg = "IOS18_CLASSIC_DYLD_OK!";
		sys_write(fd, msg, ios18_strlen(msg));
		sys_close(fd);
	}
	return 0x18;
}
