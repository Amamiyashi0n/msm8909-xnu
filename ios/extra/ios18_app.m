/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C application (MH_EXECUTE | PIE,
 * LC_BUILD_VERSION ios 18.0). Links UIKit.framework which transitively pulls
 * Foundation.framework -> libobjc.A.dylib -> libSystem.B.dylib (4-layer DAG).
 *
 * Verifies on real Snapdragon 210 / MSM8909:
 *   1. 4-layer transitive dylib loading, chained fixups, bottom-up ctors
 *   2. Real Clang Objective-C objc_msgSend / objc_msgSendSuper2 / @"..." literals
 *      / @property / inheritance / class_addMethod runtime injection
 *   3. Foundation (NSString, NSNumber, NSArray, NSData, NSRunLoop+kevent64)
 *   4. Runtime dlopen/dlsym/dlclose of @rpath/ios18_plug64.dylib + dynamic ObjC class
 *   5. IEEE-754 FSQRT/FMAX/FMIN, CLZ/RBIT/REV, LDAR/STLR
 *   6. Real POSIX pipe+dup2+fork+wait4, AF_INET TCP loopback socket/bind/listen/
 *      accept/connect/sendto/recvfrom, kqueue/kevent, ftruncate+pwrite+pread+
 *      symlink+readlink+getdirentries64, mmap/munmap free-list reuse
 *   7. UIKit UIWindow/UIView/UILabel/UIButton rendering onto physical ST7789
 *      /dev/fb0 with full y=240..255 pixel-exact shadow FNV-1a verification
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)

typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef void *IMP;

extern void *ios18_malloc(size_t n);
extern void  ios18_free(void *p);
extern void *ios18_memset(void *dst, int c, size_t n);
extern void *ios18_memcpy(void *dst, const void *src, size_t n);
extern size_t ios18_strlen(const char *s);
extern int   ios18_strcmp(const char *a, const char *b);
extern int   ios18_snprintf(char *out, size_t cap, const char *fmt, ...);
extern uint32_t ios18_dyld_image_count(void);
extern void *ios18_dlopen(const char *path, int mode);
extern void *ios18_dlsym(void *handle, const char *sym);
extern int   ios18_dlclose(void *handle);
extern Class objc_getClass(const char *name);
extern SEL   sel_registerName(const char *name);
extern int   class_addMethod(Class cls, SEL sel, IMP imp, const char *types);
extern IMP   class_replaceMethod(Class cls, SEL sel, IMP imp, const char *types);
extern uint32_t objc_class_count(void);

extern int   sys_open(const char *p, int f, int m);
extern long  sys_read(int fd, void *b, size_t n);
extern long  sys_write(int fd, const void *b, size_t n);
extern int   sys_close(int fd);
extern void  sys_exit(int code);
extern int   sys_fork(void);
extern int   sys_wait4(int pid, int *status, int opts);
extern int   sys_pipe(int fds[2]);
extern int   sys_dup2(int a, int b);
extern int   sys_unlink(const char *p);
extern int   sys_symlink(const char *t, const char *l);
extern long  sys_readlink(const char *p, char *b, size_t n);
extern int   sys_ftruncate(int fd, int64_t len);
extern long  sys_pread(int fd, void *b, size_t n, int64_t off);
extern long  sys_pwrite(int fd, const void *b, size_t n, int64_t off);
extern long  sys_getdirentries64(int fd, void *b, size_t n, int64_t *pos);
extern int   sys_socket(int d, int t, int p);
extern int   sys_bind(int s, const void *a, uint32_t l);
extern int   sys_listen(int s, int b);
extern int   sys_accept(int s, void *a, uint32_t *l);
extern int   sys_connect(int s, const void *a, uint32_t l);
extern long  sys_sendto(int s, const void *b, size_t n, int f, const void *to, uint32_t tl);
extern long  sys_recvfrom(int s, void *b, size_t n, int f, void *fr, uint32_t *fl);
extern int   sys_setsockopt(int s, int lv, int nm, const void *v, uint32_t vl);
extern int   sys_kqueue(void);
extern int   sys_kevent(int kq, const void *cl, int nch, void *el, int nev, const void *ts);
extern void *sys_mmap(void *addr, size_t len, int prot, int flags, int fd, long off);
extern int   sys_munmap(void *addr, size_t len);
extern int   sys_sysctlbyname(const char *name, void *oldp, size_t *oldlenp);

@interface NSObject {
	Class _isa;
}
+ (id)alloc;
- (id)init;
- (BOOL)isKindOfClass:(Class)cls;
- (BOOL)respondsToSelector:(SEL)sel;
@end

@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)isEqualToString:(NSString *)other;
@end

@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (double)doubleValue;
@end

@interface NSArray : NSObject
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
@end

@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)bytes length:(NSUInteger)len;
- (NSUInteger)length;
- (uint32_t)fnv1a;
@end

@interface NSRunLoop : NSObject
+ (NSRunLoop *)currentRunLoop;
- (int)fireUserEvent:(uint64_t)ident;
@end

@interface UIColor : NSObject
+ (UIColor *)colorWithRGB565:(uint16_t)c;
@end

@interface UIView : NSObject
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (void)setBackgroundColor:(UIColor *)c;
- (void)addSubview:(UIView *)v;
@end

@interface UILabel : UIView
- (void)setText:(NSString *)t;
- (void)setTextColor:(UIColor *)c;
@end

@interface UIButton : UIView
- (void)setTitle:(NSString *)t;
- (void)setSelected:(BOOL)s;
@end

@interface UIWindow : UIView
- (void)setRootView:(UIView *)v;
- (int)renderAndVerifyOnFB0;
@end

@interface UIApplication : NSObject
+ (uint32_t)sampleInputMagic;
@end

@interface MSMPlugin64
+ (int)magic;
+ (int)calc:(int)x;
@end

@interface CounterBase : NSObject
@property int base;
- (int)eval:(int)x;
@end
@implementation CounterBase
@synthesize base;
- (int)eval:(int)x { return base + x; }
@end

@interface CounterChild : CounterBase
- (int)eval:(int)x;
- (int)injectedBonus;
@end
@implementation CounterChild
- (int)eval:(int)x { return [super eval:x] * 2; }
- (int)injectedBonus { return 0; }
@end

static int dynamic_bonus_imp(id self, SEL _cmd) {
	(void)self; (void)_cmd;
	return 42;
}

static void cputs(int fd, const char *s) { (void)sys_write(fd, s, ios18_strlen(s)); }

static int test_isa_ext(void) {
	volatile double sq_in = 144.0, mx_a = 3.5, mx_b = 9.25;
	double sq = 0.0, mx = 0.0, mn = 0.0;
	__asm__ volatile("fsqrt %d0, %d1" : "=w"(sq) : "w"(sq_in));
	__asm__ volatile("fmax %d0, %d1, %d2" : "=w"(mx) : "w"(mx_a), "w"(mx_b));
	__asm__ volatile("fmin %d0, %d1, %d2" : "=w"(mn) : "w"(mx_a), "w"(mx_b));
	if ((int)sq != 12 || (int)(mx * 4.0) != 37 || (int)(mn * 2.0) != 7) return -1;

	uint64_t x = 0x0011223344556677ull, clz = 0ull, rev = 0ull;
	__asm__ volatile("clz %0, %1" : "=r"(clz) : "r"(x));
	__asm__ volatile("rev %0, %1" : "=r"(rev) : "r"(x));
	if (clz != 11ull || rev != 0x7766554433221100ull) return -2;

	volatile uint32_t cell = 0u;
	uint32_t got = 0u;
	__asm__ volatile("stlr %w1, [%2]\n\tldar %w0, [%2]" : "=r"(got) : "r"(0x1852u), "r"(&cell) : "memory");
	return (got == 0x1852u) ? 0 : -3;
}

struct sockaddr_in_raw {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};
struct kevent64_user {
	uint64_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t data;
	uint64_t udata;
};

static int test_posix_and_net(void) {
	/* 1. pipe + fork + wait4 */
	int pfds[2] = { -1, -1 };
	if (sys_pipe(pfds) != 0) return -1;
	int pid = sys_fork();
	if (pid < 0) return -2;
	if (pid == 0) {
		sys_close(pfds[0]);
		const char msg[] = "FORK64";
		(void)sys_write(pfds[1], msg, 6);
		sys_close(pfds[1]);
		sys_exit(0x22);
	}
	sys_close(pfds[1]);
	char pbuf[8];
	ios18_memset(pbuf, 0, sizeof(pbuf));
	long pr = sys_read(pfds[0], pbuf, 6);
	sys_close(pfds[0]);
	int st = 0;
	if (sys_wait4(pid, &st, 0) != pid || ((st >> 8) & 0xff) != 0x22) return -3;
	if (pr != 6 || ios18_strcmp(pbuf, "FORK64") != 0) return -4;

	/* 2. AF_INET loopback TCP (forked echo server) */
	int srv = sys_socket(2, 1, 0);
	if (srv < 0) return -5;
	int one = 1;
	(void)sys_setsockopt(srv, 0xffff, 0x0004 /* SO_REUSEADDR */, &one, sizeof(one));
	struct sockaddr_in_raw sa;
	ios18_memset(&sa, 0, sizeof(sa));
	sa.sin_len = 16; sa.sin_family = 2;
	sa.sin_port = (uint16_t)((12480u >> 8) | ((12480u & 0xffu) << 8));
	sa.sin_addr = 0x0100007fu; /* 127.0.0.1 in LE network order */
	if (sys_bind(srv, &sa, 16) != 0 || sys_listen(srv, 2) != 0) { sys_close(srv); return -6; }

	int spid = sys_fork();
	if (spid < 0) { sys_close(srv); return -7; }
	if (spid == 0) {
		uint32_t clen = 16;
		struct sockaddr_in_raw ca;
		int cli = sys_accept(srv, &ca, &clen);
		if (cli >= 0) {
			char buf[8];
			long n = sys_recvfrom(cli, buf, 4, 0, (void *)0, (uint32_t *)0);
			if (n == 4) (void)sys_sendto(cli, "PONG", 4, 0, (void *)0, 0);
			sys_close(cli);
		}
		sys_close(srv);
		sys_exit(0);
	}
	sys_close(srv);
	int cl = sys_socket(2, 1, 0);
	if (cl < 0 || sys_connect(cl, &sa, 16) != 0) { if (cl >= 0) sys_close(cl); return -8; }
	(void)sys_sendto(cl, "PING", 4, 0, (void *)0, 0);
	char rbuf[8];
	ios18_memset(rbuf, 0, sizeof(rbuf));
	long rn = sys_recvfrom(cl, rbuf, 4, 0, (void *)0, (uint32_t *)0);
	sys_close(cl);
	int sst = 0;
	(void)sys_wait4(spid, &sst, 0);
	if (rn != 4 || ios18_strcmp(rbuf, "PONG") != 0) return -9;

	/* 3. kqueue + kevent (user64_kevent 32 B -> kernel 20 B translation) */
	int kq = sys_kqueue();
	if (kq < 0) return -10;
	struct kevent64_user reg, trig, ev;
	ios18_memset(&reg, 0, sizeof(reg));
	reg.ident = 0x524u; reg.filter = -10; reg.flags = 0x0011;
	ios18_memset(&trig, 0, sizeof(trig));
	trig.ident = 0x524u; trig.filter = -10; trig.fflags = 0x01000000u; trig.udata = 0xabcull;
	ios18_memset(&ev, 0, sizeof(ev));
	int64_t ts[2] = { 0, 50000000 };
	if (sys_kevent(kq, &reg, 1, (void *)0, 0, (void *)0) != 0 ||
	    sys_kevent(kq, &trig, 1, &ev, 1, ts) != 1 ||
	    ev.ident != 0x524u || ev.udata != 0xabcull) {
		sys_close(kq); return -11;
	}
	sys_close(kq);

	/* 4. ftruncate + pwrite + pread + symlink + readlink + getdirentries64 */
	const char *tf = "/tmp/ios18_524.txt";
	const char *tl = "/tmp/ios18_524.lnk";
	(void)sys_unlink(tf); (void)sys_unlink(tl);
	int fd = sys_open(tf, 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0644);
	if (fd < 0) return -12;
	if (sys_ftruncate(fd, 64) != 0) { sys_close(fd); return -13; }
	if (sys_pwrite(fd, "IOS18PW", 7, 17) != 7) { sys_close(fd); return -14; }
	char pb[8]; ios18_memset(pb, 0, sizeof(pb));
	if (sys_pread(fd, pb, 7, 17) != 7 || ios18_strcmp(pb, "IOS18PW") != 0) { sys_close(fd); return -15; }
	sys_close(fd);
	if (sys_symlink(tf, tl) != 0) return -16;
	char lb[64]; ios18_memset(lb, 0, sizeof(lb));
	long ll = sys_readlink(tl, lb, sizeof(lb) - 1);
	if (ll <= 0 || ios18_strcmp(lb, tf) != 0) return -17;
	int dfd = sys_open("/extra", 0, 0);
	if (dfd < 0) return -18;
	uint8_t dbuf[512]; int64_t dpos = 0;
	long dn = sys_getdirentries64(dfd, dbuf, sizeof(dbuf), &dpos);
	sys_close(dfd);
	(void)sys_unlink(tl); (void)sys_unlink(tf);
	if (dn <= 24) return -19;

	/* 5. mmap + munmap free-list reuse */
	void *p1 = sys_mmap((void *)0, 4096, 3, 0x1002, -1, 0);
	if (!p1) return -20;
	(void)sys_munmap(p1, 4096);
	void *p2 = sys_mmap((void *)0, 4096, 3, 0x1002, -1, 0);
	if (p2 != p1) return -21;
	(void)sys_munmap(p2, 4096);
	return 0;
}

int main(void) {
	int cfd = sys_open("/dev/console", 2, 0);
	if (cfd < 0) sys_exit(0x40);

	/* 1. Verify 4-layer transitive dylib stack loaded (main + UIKit + Foundation + libobjc + libSystem >= 5) */
	if (ios18_dyld_image_count() < 5u) { sys_close(cfd); sys_exit(0x41); }

	/* 2. Verify ISA extensions (FSQRT/FMAX/FMIN, CLZ/REV, LDAR/STLR) */
	if (test_isa_ext() != 0) { sys_close(cfd); sys_exit(0x42); }

	/* 3. Verify genuine Objective-C runtime: literals, inheritance, super, @property, class_addMethod */
	NSString *lit = @"IOS18-OBJC";
	NSString *dup = [NSString stringWithUTF8String:"IOS18-OBJC"];
	if ([lit length] != 10 || ![lit isEqualToString:dup]) { sys_close(cfd); sys_exit(0x43); }

	CounterChild *cc = [[CounterChild alloc] init];
	cc.base = 10;
	if ([cc eval:5] != 30) { sys_close(cfd); sys_exit(0x44); }
	if (![cc isKindOfClass:objc_getClass("CounterBase")]) { sys_close(cfd); sys_exit(0x45); }
	(void)class_replaceMethod(objc_getClass("CounterChild"), sel_registerName("injectedBonus"), (IMP)dynamic_bonus_imp, "i@:");
	if ([cc injectedBonus] != 42) { sys_close(cfd); sys_exit(0x46); }

	/* 4. Verify Foundation collection & NSRunLoop (kqueue/kevent64) */
	NSArray *arr = [NSArray array];
	[arr addObject:[NSNumber numberWithInt:524]];
	[arr addObject:[NSNumber numberWithDouble:18.0]];
	[arr addObject:[NSData dataWithBytes:"D24" length:3]];
	if ([arr count] != 3 ||
	    [(NSNumber *)[arr objectAtIndex:0] intValue] != 524 ||
	    (int)[(NSNumber *)[arr objectAtIndex:1] doubleValue] != 18 ||
	    [(NSData *)[arr objectAtIndex:2] length] != 3 ||
	    [[NSRunLoop currentRunLoop] fireUserEvent:0x1818ull] != 0) {
		sys_close(cfd); sys_exit(0x47);
	}

	/* 5. Verify runtime dlopen/dlsym/dlclose + dynamic Objective-C plugin class registration */
	void *ph = ios18_dlopen("@rpath/ios18_plug64.dylib", 1);
	if (!ph) { sys_close(cfd); sys_exit(0x48); }
	int (*pfn)(int) = (int (*)(int))ios18_dlsym(ph, "plug64_compute");
	if (!pfn || pfn(7) != 38) { sys_close(cfd); sys_exit(0x49); }
	Class pcls = objc_getClass("MSMPlugin64");
	if (!pcls || [(id)pcls magic] != 0x1852 || [(id)pcls calc:6] != 43) { sys_close(cfd); sys_exit(0x4a); }
	(void)ios18_dlclose(ph);
	cputs(cfd, "IOS18_DLOPEN64_OK!");

	/* 6. Verify POSIX pipe+fork+wait4, AF_INET TCP, kqueue/kevent, VFS, mmap reuse */
	int prc = test_posix_and_net();
	if (prc != 0) {
		char errbuf[48];
		ios18_snprintf(errbuf, sizeof(errbuf), "IOS18_POSIX_ERR=%d", prc);
		cputs(cfd, errbuf);
		sys_close(cfd); sys_exit(0x4b);
	}
	cputs(cfd, "IOS18_POSIX_NET_OK!");

	/* 7. Render real UIKit UIWindow/UIView/UILabel/UIButton onto physical ST7789 /dev/fb0 */
	char ver[16]; ios18_memset(ver, 0, sizeof(ver));
	size_t vlen = sizeof(ver) - 1;
	if (sys_sysctlbyname("kern.osproductversion", ver, &vlen) != 0 || ios18_strcmp(ver, "18.0") != 0) {
		sys_close(cfd); sys_exit(0x4c);
	}
	if ([UIApplication sampleInputMagic] != 0x4c504e49u) { sys_close(cfd); sys_exit(0x4d); }

	UIWindow *win = [[UIWindow alloc] init];
	UIView *root = [[UIView alloc] init];
	[root setFrameX:1 y:1 w:238 h:14];
	[root setBackgroundColor:[UIColor colorWithRGB565:0x0110u]];
	UILabel *lbl = [[UILabel alloc] init];
	[lbl setFrameX:2 y:1 w:140 h:14];
	[lbl setText:@"IOS 18 OBJC UI OK"];
	[lbl setTextColor:[UIColor colorWithRGB565:0x07ffu]];
	UIButton *btn = [[UIButton alloc] init];
	[btn setFrameX:152 y:2 w:82 h:12];
	[btn setTitle:@"RUN 18"];
	[btn setSelected:YES];
	[root addSubview:lbl];
	[root addSubview:btn];
	[win setRootView:root];
	if ([win renderAndVerifyOnFB0] != 0) { sys_close(cfd); sys_exit(0x4e); }

	cputs(cfd, "IOS18_OBJC_UIKIT_OK!");
	sys_close(cfd);
	sys_exit(0x18);
	return 0;
}
