/*
 * Genuine runtime-dlopen()'d arm64-apple-ios18.0 Objective-C plugin dylib
 * (@rpath/ios18_plug64.dylib). Tests dynamic plugin constructor, dlsym(),
 * and dynamic Objective-C class registration via libobjc image notifier hook.
 */
typedef unsigned int uint32_t;
typedef void *id;

static volatile uint32_t g_plug_ctor = 0u;

__attribute__((constructor)) static void plug64_init(void) {
	g_plug_ctor = 0x5240u;
}

int plug64_compute(int x) {
	return (g_plug_ctor == 0x5240u) ? (x * 5 + 3) : -1;
}

__attribute__((objc_root_class))
@interface MSMPlugin64
+ (int)magic;
+ (int)calc:(int)x;
@end

@implementation MSMPlugin64
+ (int)magic { return (g_plug_ctor == 0x5240u) ? 0x1852 : 0; }
+ (int)calc:(int)x { return x * 7 + 1; }
@end
