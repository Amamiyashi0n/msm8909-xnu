typedef unsigned int uintptr_t;

static const char g_xnu430_banner[] = "XNU430_DYLIB_V1";
__attribute__((used, visibility("default"))) int g_xnu430_acc = 0x4300;

static __attribute__((noinline)) int xnu430_inner_mix(int a, int b) {
 return (a * 3) + b + 7;
}

struct xnu430_vtable {
 const char *banner;
 int (*mix_fn)(int, int);
 int *acc_ptr;
};

__attribute__((used, visibility("default")))
struct xnu430_vtable g_xnu430_vt = {
 g_xnu430_banner,
 xnu430_inner_mix,
 &g_xnu430_acc,
};

__attribute__((used, visibility("default"), noinline))
int xnu430_dylib_add(int a, int b) {
 if (g_xnu430_vt.banner[0] != 'X' || g_xnu430_vt.banner[6] != '_') return -1;
 register int r0 __asm__("r0") = a;
 register int r1 __asm__("r1") = b;
 register uintptr_t fn __asm__("r12") = (uintptr_t)g_xnu430_vt.mix_fn;
 __asm__ volatile(
 "adr lr, 1f; bx r12; 1:"
 : "+r"(r0), "+r"(r1), "+r"(fn)
 :
 : "r2", "r3", "lr", "memory", "cc"
 );
 *g_xnu430_vt.acc_ptr += r0;
 return *g_xnu430_vt.acc_ptr;
}

__attribute__((used, visibility("default"), noinline))
int xnu430_dylib_get_acc(void) {
 return *g_xnu430_vt.acc_ptr;
}
