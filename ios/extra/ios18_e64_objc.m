/*
 * #553: 36th signed guest (/extra/ios18_e64_objc).
 * Genuine CPU_SUBTYPE_ARM64E PAC00 dynamic Objective-C ARC + Blocks PIE executable
 * emitting real LC_DYLD_CHAINED_FIXUPS DYLD_CHAINED_PTR_ARM64E_USERLAND24 (ptr_fmt=12)
 * AUTH_BIND pointers directly targeting the 28-image dyld_shared_cache_arm64e
 * (Foundation.framework -> libobjc.A.dylib -> libSystem.B.dylib).
 */
typedef unsigned long size_t;
typedef unsigned long uint64_t;
typedef unsigned int uint32_t;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define nil ((id)0)

extern int  sys_open(const char *path, int flags, int mode);
extern long sys_write(int fd, const void *buf, size_t n);
extern int  sys_close(int fd);
extern int  strcmp(const char *a, const char *b);
extern size_t strlen(const char *s);

@interface NSObject {
	Class isa;
}
+ (instancetype)alloc;
- (instancetype)init;
@end

@interface NSString : NSObject
- (const char *)UTF8String;
- (size_t)length;
+ (instancetype)stringWithUTF8String:(const char *)cstr;
@end

@interface NSNumber : NSObject
+ (instancetype)numberWithInt:(int)v;
- (int)intValue;
@end

@interface NSArray : NSObject
+ (instancetype)arrayWithObjects:(const id *)objs count:(size_t)cnt;
- (size_t)count;
- (id)objectAtIndex:(size_t)idx;
@end

@interface E64Counter : NSObject
@property (nonatomic, assign) int base;
- (int)compute:(int)delta;
@end

@implementation E64Counter
- (int)compute:(int)delta {
	return _base + delta;
}
@end

static int (*volatile g_e64_auth_cb)(int) = (int (*)(int))0;
static int e64_local_fn(int x) { return x * 3; }

int main(void) {
	int fd = sys_open("/dev/console", 2, 0);
	@autoreleasepool {
		/* 1. Real arm64e Foundation NSString/NSNumber/NSArray via AUTH_BIND -> 28-image DSC */
		NSString *s = @"MSM8909_ARM64E_OBJC";
		if (!s || strcmp([s UTF8String], "MSM8909_ARM64E_OBJC") != 0 || [s length] != 19u) {
			if (fd >= 0) { (void)sys_write(fd, "E64O_STR_FAIL!", 14); (void)sys_close(fd); }
			return 0x71;
		}
		NSNumber *n1 = [NSNumber numberWithInt:10];
		NSNumber *n2 = [NSNumber numberWithInt:14];
		id __unsafe_unretained vals[2] = { n1, n2 };
		NSArray *arr = [NSArray arrayWithObjects:vals count:2u];
		if (!arr || [arr count] != 2u || [[arr objectAtIndex:0] intValue] + [[arr objectAtIndex:1] intValue] != 24) {
			if (fd >= 0) { (void)sys_write(fd, "E64O_ARR_FAIL!", 14); (void)sys_close(fd); }
			return 0x72;
		}

		/* 2. Custom arm64e ObjC subclass + ARC + Block closure capturing self */
		E64Counter *ctr = [[E64Counter alloc] init];
		ctr.base = 11;
		int (^blk)(int) = ^(int d) { return [ctr compute:d]; };
		if (blk(13) != 24) {
			if (fd >= 0) { (void)sys_write(fd, "E64O_BLK_FAIL!", 14); (void)sys_close(fd); }
			return 0x73;
		}

		/* 3. Verify real Clang arm64e paciza signing, blraaz call, & 1-bit tamper poison check */
		g_e64_auth_cb = &e64_local_fn;
		uint64_t raw_fn = (uint64_t)g_e64_auth_cb;
		if ((raw_fn >> 48) == 0ul) {
			if (fd >= 0) { (void)sys_write(fd, "E64O_PAC0_FAIL!", 15); (void)sys_close(fd); }
			return 0x74;
		}
		register uint64_t x_ok __asm__("x16") = raw_fn;
		__asm__ volatile("autiza %0\n\t" : "+r"(x_ok) :: "memory");
		if (((x_ok >> 53) & 3ul) != 0ul || ((int (*)(int))raw_fn)(8) != 24) {
			if (fd >= 0) { (void)sys_write(fd, "E64O_AUTOK_FAIL!", 16); (void)sys_close(fd); }
			return 0x75;
		}
		register uint64_t x_bad __asm__("x16") = raw_fn ^ 0x08ul;
		__asm__ volatile("autiza %0\n\t" : "+r"(x_bad) :: "memory");
		if (((x_bad >> 53) & 3ul) == 0ul) {
			if (fd >= 0) { (void)sys_write(fd, "E64O_AUTBAD_FAIL!", 17); (void)sys_close(fd); }
			return 0x76;
		}
	}
	if (fd >= 0) {
		static const char ok[] = "IOS18_E64_OBJC_OK!";
		(void)sys_write(fd, ok, strlen(ok));
		(void)sys_close(fd);
	}
	return 0x18;
}
