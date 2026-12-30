/*
 * Milestone #539 real arm64-apple-ios18.0 interposition/hook dylib (/extra/ios18_hook64.dylib).
 * Injected via DYLD_INSERT_LIBRARIES=/extra/ios18_hook64.dylib.
 * Uses Mach-O __DATA,__interpose to transparently intercept libSystem64 atoi() in main_img
 * while calling the original unmodified atoi() directly without recursion.
 */
extern int atoi(const char *s);
static volatile int g_hook_hits = 0;

static int hook_atoi(const char *s) {
	__atomic_add_fetch(&g_hook_hits, 1, __ATOMIC_RELAXED);
	int v = atoi(s);
	return (v == 100) ? (v + 539) : v;
}

int hook64_get_hits(void) {
	return __atomic_load_n(&g_hook_hits, __ATOMIC_RELAXED);
}

struct interpose_pair {
	const void *replacement;
	const void *replacee;
};
__attribute__((used, section("__DATA,__interpose")))
static const struct interpose_pair k_interpose_atoi = {
	(const void *)hook_atoi,
	(const void *)atoi
};
