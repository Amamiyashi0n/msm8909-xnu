/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C++20 PIE verification app for #529:
 *   clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks
 *           -fstack-protector-strong -fno-exceptions -fno-rtti
 * Covers #529 upgrades & real bug fixes:
 *   - libSystem64: strtoul high-bit, snprintf %f/%zu/%lld/%-6s, posix_memalign(4096)+free,
 *     clock_gettime(CLOCK_MONOTONIC), time/gmtime_r/mktime, arc4random_uniform,
 *     strndup/strcasestr/stpcpy/memmem, libm single-precision + inv-trig/hyperbolic,
 *     real XNU opendir/readdir/closedir on /extra, truncate on /tmp, socketpair round-trip,
 *     dispatch_barrier_sync FIFO serial ordering, __cxa_guard_* static init
 *   - libobjc64: class_copyMethodList/IvarList/PropertyList/ProtocolList,
 *     objc_setProperty_atomic_copy, objc_loadWeak, objc_msgSendSuper,
 *     NSObject isMemberOfClass/respondsToSelector/conformsToProtocol/performSelector
 *   - Foundation64: NSMutableString, NSString range/replace/integerValue, NSNumber double/ll/compare,
 *     NSArray join/subarray/enumerate, NSSet/NSMutableSet union/intersect, NSURL,
 *     NSData Base64 round-trip, NSJSONSerialization float round-trip,
 *     NSPropertyListSerialization REAL Apple "bplist00" round-trip,
 *     NSLock/NSRecursiveLock/NSCondition, NSThread, NSOperationQueue
 *   - UIKit64: UIScreen, UIDevice, UIColor RGB, CALayer, UIImage/UIImageView,
 *     UISwitch tap toggle, UISlider tap value, UIProgressView, UITapGestureRecognizer,
 *     UIViewController lifecycle, UINavigationController push/pop + ST7789 FNV-1a verify
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
typedef struct { NSUInteger location; NSUInteger length; } NSRange;
#define NSNotFound ((NSUInteger)(~0ul))
#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define nil ((id)0)

struct objc_super { id receiver; Class super_class; };
struct ios18_tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; long tm_gmtoff; char *tm_zone; };
struct ios18_dirent { uint64_t d_ino, d_seekoff; uint16_t d_reclen, d_namlen; uint8_t d_type; char d_name[1024]; };

extern "C" {
unsigned long strtoul(const char *s, char **endp, int base);
int snprintf(char *out, size_t cap, const char *fmt, ...);
int posix_memalign(void **memptr, size_t align, size_t size);
void ios18_free(void *p);
int clock_gettime(int clk_id, int64_t ts[2]);
long time(long *tloc);
struct ios18_tm *gmtime_r(const long *tp, struct ios18_tm *out);
long mktime(struct ios18_tm *tm);
uint32_t arc4random_uniform(uint32_t bound);
char *strndup(const char *s, size_t n);
char *strcasestr(const char *h, const char *n);
char *stpcpy(char *d, const char *s);
void *memmem(const void *h, size_t hl, const void *n, size_t nl);
int strcmp(const char *a, const char *b);
int sys_open(const char *p, int f, int m);
long sys_write(int fd, const void *b, size_t n);
long sys_read(int fd, void *b, size_t n);
int sys_close(int fd);
int sys_fstat(int fd, void *st144);
int truncate(const char *p, int64_t len);
int remove(const char *p);
int socketpair(int d, int t, int pr, int fds[2]);
void *opendir(const char *p);
struct ios18_dirent *readdir(void *d);
int closedir(void *d);
int puts(const char *s);
void exit(int status) __attribute__((noreturn));

double fabs(double x);
double sqrt(double x);
double atan2(double y, double x);
double asin(double x);
double acos(double x);
double sinh(double x);
double cosh(double x);
double tanh(double x);
double log2(double x);
double log10(double x);
double exp2(double x);
double cbrt(double x);
double hypot(double x, double y);
float sqrtf(float x);
float sinf(float x);
float cosf(float x);

void *dispatch_queue_create(const char *label, void *attr);
void dispatch_async(void *q, void (^blk)(void));
void dispatch_barrier_sync(void *q, void (^blk)(void));

const void *objc_getProtocol(const char *name);
void **class_copyMethodList(Class cls, uint32_t *outCount);
void **class_copyIvarList(Class cls, uint32_t *outCount);
void **class_copyPropertyList(Class cls, uint32_t *outCount);
const void **class_copyProtocolList(Class cls, uint32_t *outCount);
SEL method_getName(const void *m);
const char *ivar_getName(const void *iv);
const char *property_getName(const void *pr);
const char *protocol_getName(const void *pr);
const char *sel_getName(SEL s);
id objc_msgSendSuper(struct objc_super *sup, SEL sel);
void objc_setProperty_atomic_copy(id self, SEL cmd, id val, long offset);
id objc_loadWeak(id *loc);
}

@interface NSObject { Class isa; }
+ (id)alloc;
+ (Class)class;
- (id)init;
- (BOOL)isMemberOfClass:(Class)cls;
- (BOOL)respondsToSelector:(SEL)sel;
- (BOOL)conformsToProtocol:(const void *)proto;
- (id)performSelector:(SEL)sel withObject:(id)obj;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (BOOL)isEqualToString:(NSString *)other;
- (BOOL)hasPrefix:(NSString *)p;
- (BOOL)containsString:(NSString *)s;
- (NSRange)rangeOfString:(NSString *)s;
- (NSString *)stringByReplacingOccurrencesOfString:(NSString *)t withString:(NSString *)r;
- (NSInteger)integerValue;
@end
@interface NSMutableString : NSString
+ (NSMutableString *)stringWithString:(NSString *)s;
- (void)appendString:(NSString *)s;
- (void)appendFormat:(NSString *)fmt, ...;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithLongLong:(int64_t)v;
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (int64_t)longLongValue;
- (BOOL)boolValue;
- (double)doubleValue;
- (NSInteger)compare:(NSNumber *)other;
- (NSString *)stringValue;
@end
@interface NSArray : NSObject
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
- (NSArray *)subarrayWithRange:(NSRange)r;
- (NSString *)componentsJoinedByString:(NSString *)sep;
- (void)enumerateObjectsUsingBlock:(void (^)(id obj, NSUInteger idx, BOOL *stop))blk;
@end
@interface NSMutableDictionary : NSObject
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)val forKey:(NSString *)key;
- (id)objectForKey:(NSString *)key;
@end
@interface NSSet : NSObject
- (BOOL)containsObject:(id)obj;
- (NSUInteger)count;
@end
@interface NSMutableSet : NSSet
+ (NSMutableSet *)set;
- (void)addObject:(id)obj;
- (void)unionSet:(NSSet *)other;
- (void)intersectSet:(NSSet *)other;
@end
@interface NSURL : NSObject
+ (NSURL *)URLWithString:(NSString *)s;
- (NSString *)scheme;
- (NSString *)host;
- (NSNumber *)port;
- (NSString *)path;
- (NSURL *)URLByAppendingPathComponent:(NSString *)c;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)l;
- (const void *)bytes;
- (NSUInteger)length;
- (BOOL)isEqualToData:(NSData *)other;
- (NSString *)base64EncodedStringWithOptions:(NSUInteger)o;
- (id)initWithBase64EncodedString:(NSString *)s options:(NSUInteger)o;
@end
@interface NSJSONSerialization : NSObject
+ (id)JSONObjectWithString:(NSString *)js;
+ (NSString *)stringWithJSONObject:(id)o;
@end
@interface NSPropertyListSerialization : NSObject
+ (NSData *)dataWithPropertyList:(id)pl format:(NSUInteger)fmt options:(NSUInteger)opt error:(id *)err;
+ (id)propertyListWithData:(NSData *)d options:(NSUInteger)opt format:(NSUInteger *)fmt error:(id *)err;
@end
@interface NSRecursiveLock : NSObject
- (void)lock;
- (void)unlock;
@end
@interface NSThread : NSObject
+ (BOOL)isMainThread;
@end
@interface NSOperationQueue : NSObject
- (void)addOperationWithBlock:(void (^)(void))blk;
- (void)waitUntilAllOperationsAreFinished;
@end

@interface UIColor : NSObject
+ (UIColor *)colorWithRed:(double)r green:(double)g blue:(double)b alpha:(double)a;
+ (UIColor *)systemBlueColor;
@end
@interface UIScreen : NSObject
+ (UIScreen *)mainScreen;
- (int)width;
- (int)height;
@end
@interface UIDevice : NSObject
+ (UIDevice *)currentDevice;
- (NSString *)systemName;
- (NSString *)systemVersion;
@end
@interface CALayer : NSObject
- (void)setBackgroundColor:(UIColor *)c;
- (void)setBorderWidth:(int)w;
@end
@interface UITouch : NSObject
+ (UITouch *)touchAtX:(int)x y:(int)y phase:(int)p;
@end
@interface UIGestureRecognizer : NSObject
- (id)initWithTarget:(id)target action:(SEL)action;
@end
@interface UITapGestureRecognizer : UIGestureRecognizer
@end
@interface UIView : NSObject
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (void)setBackgroundColor:(UIColor *)c;
- (CALayer *)layer;
- (void)addSubview:(UIView *)v;
- (void)addGestureRecognizer:(UIGestureRecognizer *)gr;
@end
@interface UIControl : UIView
- (void)addTarget:(id)target action:(SEL)action forControlEvents:(uint32_t)ev;
@end
@interface UIImage : NSObject
+ (UIImage *)imageWithRGB565Pixels:(const uint16_t *)px width:(int)w height:(int)h;
@end
@interface UIImageView : UIView
- (void)setImage:(UIImage *)img;
@end
@interface UISwitch : UIControl
- (void)setOn:(BOOL)on;
- (BOOL)isOn;
@end
@interface UISlider : UIControl
- (void)setValue:(double)v;
- (double)value;
@end
@interface UIProgressView : UIView
- (void)setProgress:(double)p;
@end
@interface UIViewController : NSObject
- (UIView *)view;
- (void)setTitle:(NSString *)t;
- (void)viewDidLoad;
- (void)viewWillAppear:(BOOL)a;
- (void)viewDidAppear:(BOOL)a;
@end
@interface UINavigationController : UIViewController
- (id)initWithRootViewController:(UIViewController *)root;
- (void)pushViewController:(UIViewController *)vc animated:(BOOL)a;
- (UIViewController *)popViewControllerAnimated:(BOOL)a;
- (UIViewController *)topViewController;
- (NSArray *)viewControllers;
@end
@interface UIWindow : UIView
- (void)setRootViewController:(UIViewController *)vc;
- (int)dispatchTouch:(UITouch *)t;
- (int)renderAndVerifyOnFB0;
@end

@protocol Fw529Proto
- (int)fwVersion;
@end
@interface Base529 : NSObject { @public int _baseTag; }
- (int)tagVal;
@end
@implementation Base529
- (int)tagVal { return 100; }
@end

@interface Sub529 : Base529 <Fw529Proto>
@property (atomic, copy) NSString *label;
- (int)fwVersion;
- (id)echo:(id)x;
- (int)superTag;
@end
@implementation Sub529
- (int)fwVersion { return 529; }
- (int)tagVal { return 529; }
- (id)echo:(id)x { return x; }
- (int)superTag {
	struct objc_super sup = { self, [Base529 class] };
	return (int)(size_t)objc_msgSendSuper(&sup, @selector(tagVal));
}
@end

static int g_vc_loaded = 0, g_vc_appeared = 0;
static int g_sw_events = 0, g_sl_events = 0, g_tap_events = 0;
static volatile int g_order_529 = 0, g_op_done_529 = 0;

@interface DemoVC529 : UIViewController
- (void)onSwitch:(id)s;
- (void)onSlider:(id)s;
- (void)onTap:(id)g;
@end
@implementation DemoVC529
- (void)viewDidLoad { g_vc_loaded++; }
- (void)viewWillAppear:(BOOL)a { (void)a; }
- (void)viewDidAppear:(BOOL)a { (void)a; g_vc_appeared++; }
- (void)onSwitch:(id)s { (void)s; g_sw_events++; }
- (void)onSlider:(id)s { (void)s; g_sl_events++; }
- (void)onTap:(id)g { (void)g; g_tap_events++; }
@end

struct GuardInit529 { int v; GuardInit529() : v(529) {} };
static int get_guarded(void) { static GuardInit529 g; return g.v; }

int main(void) {
	/* 1. libSystem64 bug fixes + libm + time + random + dirent + truncate + socketpair + barrier */
	if (strtoul("0xf000000000000018", nullptr, 16) != 0xf000000000000018ul) return 0x71;
	char fb[96];
	snprintf(fb, sizeof(fb), "%.2f|%zu|%lld|%-5s", 3.14159, (size_t)42, -9876543210ll, "hi");
	if (strcmp(fb, "3.14|42|-9876543210|hi   ") != 0) return 0x72;

	void *ap = nullptr;
	if (posix_memalign(&ap, 4096, 128) != 0 || ((size_t)ap & 4095ul) != 0ul) return 0x73;
	ios18_free(ap); /* Must free cleanly via 0x414c5038 tag */

	int64_t ts1[2] = { 0, 0 }, ts2[2] = { 0, 0 };
	if (clock_gettime(6, ts1) != 0 || clock_gettime(6, ts2) != 0) return 0x74;
	if (ts2[0] < ts1[0] || (ts2[0] == ts1[0] && ts2[1] < ts1[1])) return 0x75;
	long now = time(nullptr);
	struct ios18_tm tm;
	if (!gmtime_r(&now, &tm)) return 0x76;
	long rt = mktime(&tm);
	if (rt != now) return 0x77;
	if (arc4random_uniform(100u) >= 100u) return 0x78;

	char *nd = strndup("abcdef", 3);
	char cpbuf[16]; stpcpy(cpbuf, "ios");
	if (!nd || strcmp(nd, "abc") != 0 || !strcasestr("Darwin24", "win") || !memmem("xy18z", 5, "18", 2)) return 0x79;
	ios18_free(nd);

	if (fabs(atan2(1.0, 1.0) - 0.785398163397) > 1e-6 || fabs(asin(0.5) - 0.523598775598) > 1e-6 || fabs(acos(0.5) - 1.047197551196) > 1e-6) return 0x7a;
	if (fabs(cosh(0.0) - 1.0) > 1e-9 || fabs(sinh(0.0)) > 1e-9 || fabs(tanh(0.0)) > 1e-9) return 0x7b;
	if (fabs(log2(8.0) - 3.0) > 1e-6 || fabs(log10(1000.0) - 3.0) > 1e-6 || fabs(exp2(5.0) - 32.0) > 1e-6) return 0x7c;
	if (fabs(cbrt(27.0) - 3.0) > 1e-6 || fabs(hypot(3.0, 4.0) - 5.0) > 1e-6) return 0x7d;
	if (fabs((double)sqrtf(9.0f) - 3.0) > 1e-5 || fabs((double)cosf(0.0f) - 1.0) > 1e-5 || fabs((double)sinf(0.0f)) > 1e-5) return 0x7e;

	void *dir = opendir("/extra");
	if (!dir) return 0x7f;
	int saw_self = 0;
	for (struct ios18_dirent *de = readdir(dir); de; de = readdir(dir)) {
		if (de->d_name[0] && strcmp(de->d_name, "ios18_fw64") == 0) { saw_self = 1; break; }
	}
	(void)closedir(dir);
	if (!saw_self) return 0x80;

	const char *tp = "/tmp/ios18_trunc529";
	int tfd = sys_open(tp, 1 | 0x0200 | 0x0400, 0644);
	if (tfd < 0) return 0x81;
	(void)sys_write(tfd, "0123456789abcdef", 16);
	(void)sys_close(tfd);
	if (truncate(tp, 5) != 0) { (void)remove(tp); return 0x82; }
	uint8_t st[144]; int rfd = sys_open(tp, 0, 0);
	int fsz_ok = (rfd >= 0 && sys_fstat(rfd, st) == 0 && *(uint64_t *)(st + 96) == 5ull);
	if (rfd >= 0) (void)sys_close(rfd);
	(void)remove(tp);
	if (!fsz_ok) return 0x83;

	int spv[2] = { -1, -1 };
	if (socketpair(1 /* AF_UNIX */, 1 /* SOCK_STREAM */, 0, spv) != 0) return 0x84;
	char msg = 'K', got = 0;
	int sp_ok = (sys_write(spv[0], &msg, 1) == 1 && sys_read(spv[1], &got, 1) == 1 && got == 'K');
	(void)sys_close(spv[0]); (void)sys_close(spv[1]);
	if (!sp_ok) return 0x85;

	void *sq = dispatch_queue_create("fw529.ser", nullptr);
	g_order_529 = 0;
	dispatch_async(sq, ^{ g_order_529 = 1; });
	dispatch_barrier_sync(sq, ^{ if (g_order_529 == 1) g_order_529 = 2; });
	if (g_order_529 != 2 || get_guarded() != 529) return 0x86;
	puts("IOS18_FW64_LIBC_MATH_DIR_OK!");

	/* 2. libobjc64 reflection + atomic copy + loadWeak + msgSendSuper + Foundation64 + real bplist00 */
	Sub529 *sub = [[Sub529 alloc] init];
	if (![sub isMemberOfClass:[Sub529 class]] || [sub isMemberOfClass:[Base529 class]]) return 0x87;
	if (![sub respondsToSelector:@selector(fwVersion)] || ![sub conformsToProtocol:objc_getProtocol("Fw529Proto")]) return 0x88;
	if ([sub superTag] != 100 || ![(NSString *)[sub performSelector:@selector(echo:) withObject:@"ok"] isEqualToString:@"ok"]) return 0x89;
	sub.label = @"atomic";
	if (![sub.label isEqualToString:@"atomic"]) return 0x8a;
	__weak Sub529 *wsub = sub;
	if (!objc_loadWeak((id *)&wsub)) return 0x8b;
	uint32_t mc = 0, ic = 0, pc = 0, prc = 0;
	void **ml = class_copyMethodList([Sub529 class], &mc);
	void **il = class_copyIvarList([Sub529 class], &ic);
	void **pl = class_copyPropertyList([Sub529 class], &pc);
	const void **prl = class_copyProtocolList([Sub529 class], &prc);
	if (!ml || !mc || !il || !ic || !pl || !pc || !prl || !prc ||
	    !ivar_getName(il[0]) || !property_getName(pl[0]) || !protocol_getName(prl[0]) || !sel_getName(method_getName(ml[0]))) return 0x8c;
	ios18_free(ml); ios18_free(il); ios18_free(pl); ios18_free(prl);

	NSMutableString *ms = [NSMutableString stringWithString:@"iOS"];
	[ms appendString:@"-"]; [ms appendFormat:@"%d", 18];
	if (![ms hasPrefix:@"iOS"] || ![ms containsString:@"18"] || [ms rangeOfString:@"18"].location != 4) return 0x8d;
	if (![[ms stringByReplacingOccurrencesOfString:@"18" withString:@"18.0"] isEqualToString:@"iOS-18.0"]) return 0x8e;
	if ([@"42" integerValue] != 42 || [[NSNumber numberWithInt:1] compare:[NSNumber numberWithInt:2]] >= 0) return 0x8f;
	if ([[NSNumber numberWithLongLong:-5000000000ll] longLongValue] != -5000000000ll) return 0x90;

	NSArray *arr = [NSArray array];
	[arr addObject:@"a"]; [arr addObject:@"b"]; [arr addObject:@"c"];
	__block int enum_sum = 0;
	[arr enumerateObjectsUsingBlock:^(id obj, NSUInteger idx, BOOL *stop) { (void)obj; enum_sum += (int)idx + 1; if (idx == 1) *stop = YES; }];
	if (enum_sum != 3 || ![[[arr subarrayWithRange:(NSRange){ 1, 2 }] componentsJoinedByString:@","] isEqualToString:@"b,c"]) return 0x91;

	NSMutableSet *s1 = [NSMutableSet set], *s2 = [NSMutableSet set];
	[s1 addObject:@"x"]; [s1 addObject:@"y"]; [s1 addObject:@"x"];
	[s2 addObject:@"y"]; [s2 addObject:@"z"];
	[s1 unionSet:s2]; if ([s1 count] != 3) return 0x92;
	[s1 intersectSet:s2]; if ([s1 count] != 2 || ![s1 containsObject:@"z"]) return 0x93;

	NSURL *u = [[NSURL URLWithString:@"https://example.com:8443/api"] URLByAppendingPathComponent:@"v1"];
	if (![[u scheme] isEqualToString:@"https"] || ![[u host] isEqualToString:@"example.com"] ||
	    [[u port] intValue] != 8443 || ![[u path] isEqualToString:@"/api/v1"]) return 0x94;

	NSData *raw = [NSData dataWithBytes:"MSM8909!" length:8];
	NSString *b64 = [raw base64EncodedStringWithOptions:0];
	NSData *dec = [[NSData alloc] initWithBase64EncodedString:b64 options:0];
	if (![b64 isEqualToString:@"TVNNODkwOSE="] || ![dec isEqualToData:raw]) return 0x95;

	id jp = [NSJSONSerialization JSONObjectWithString:@"{\"pi\":3.14,\"n\":-7,\"ok\":true}"];
	NSMutableDictionary *jd = (NSMutableDictionary *)jp;
	if (!jd || fabs([(NSNumber *)[jd objectForKey:@"pi"] doubleValue] - 3.14) > 1e-6) return 0x96;

	NSMutableDictionary *pld = [NSMutableDictionary dictionary];
	[pld setObject:@"iOS18" forKey:@"os"];
	[pld setObject:[NSNumber numberWithInt:529] forKey:@"ms"];
	[pld setObject:[NSNumber numberWithBool:YES] forKey:@"ok"];
	[pld setObject:raw forKey:@"bin"];
	NSData *bp = [NSPropertyListSerialization dataWithPropertyList:pld format:200 options:0 error:nullptr];
	if (!bp || [bp length] < 48 || memmem([bp bytes], 8, "bplist00", 8) != [bp bytes]) return 0x97;
	NSUInteger pfmt = 0;
	NSMutableDictionary *plr = (NSMutableDictionary *)[NSPropertyListSerialization propertyListWithData:bp options:0 format:&pfmt error:nullptr];
	if (!plr || pfmt != 200 || ![(NSString *)[plr objectForKey:@"os"] isEqualToString:@"iOS18"] ||
	    [(NSNumber *)[plr objectForKey:@"ms"] intValue] != 529 || ![(NSNumber *)[plr objectForKey:@"ok"] boolValue] ||
	    ![(NSData *)[plr objectForKey:@"bin"] isEqualToData:raw]) return 0x98;

	NSRecursiveLock *rl = [[NSRecursiveLock alloc] init];
	[rl lock]; [rl lock]; [rl unlock]; [rl unlock];
	if (![NSThread isMainThread]) return 0x99;
	NSOperationQueue *oq = [[NSOperationQueue alloc] init];
	g_op_done_529 = 0;
	[oq addOperationWithBlock:^{ __atomic_fetch_add(&g_op_done_529, 1, __ATOMIC_RELAXED); }];
	[oq addOperationWithBlock:^{ __atomic_fetch_add(&g_op_done_529, 1, __ATOMIC_RELAXED); }];
	[oq waitUntilAllOperationsAreFinished];
	if (g_op_done_529 != 2) return 0x9a;
	puts("IOS18_FW64_OBJC_FOUND_PLIST_OK!");

	/* 3. UIKit64 UIScreen/UIDevice/CALayer/UIImage/UISwitch/UISlider/Gesture/VC/NavController -> ST7789 */
	UIScreen *scr = [UIScreen mainScreen];
	UIDevice *dev = [UIDevice currentDevice];
	if ([scr width] != 240 || [scr height] != 320 ||
	    ![[dev systemName] isEqualToString:@"iOS"] || ![[dev systemVersion] isEqualToString:@"18.0"]) return 0x9b;

	DemoVC529 *rootVC = [[DemoVC529 alloc] init];
	[rootVC setTitle:@"IOS18-529"];
	UIView *rv = [rootVC view];
	[[rv layer] setBackgroundColor:[UIColor colorWithRed:0.05 green:0.1 blue:0.25 alpha:1.0]];
	[[rv layer] setBorderWidth:1];

	uint16_t px4[4] = { 0xf800u, 0x07e0u, 0x001fu, 0xffffu };
	UIImageView *iv = [[UIImageView alloc] init];
	[iv setFrameX:4 y:10 w:2 h:2];
	[iv setImage:[UIImage imageWithRGB565Pixels:px4 width:2 height:2]];
	[rv addSubview:iv];

	UISwitch *sw = [[UISwitch alloc] init];
	[sw setFrameX:20 y:9 w:20 h:7];
	[sw setOn:NO];
	[sw addTarget:rootVC action:@selector(onSwitch:) forControlEvents:0x1000u];
	[rv addSubview:sw];

	UISlider *sl = [[UISlider alloc] init];
	[sl setFrameX:50 y:9 w:80 h:7];
	[sl setValue:0.2];
	[sl addTarget:rootVC action:@selector(onSlider:) forControlEvents:0x1000u];
	[rv addSubview:sl];

	UIProgressView *pv = [[UIProgressView alloc] init];
	[pv setFrameX:140 y:11 w:60 h:3];
	[pv setProgress:0.75];
	[rv addSubview:pv];

	UIView *tapArea = [[UIView alloc] init];
	[tapArea setFrameX:205 y:9 w:30 h:7];
	[tapArea setBackgroundColor:[UIColor systemBlueColor]];
	UITapGestureRecognizer *tgr = [[UITapGestureRecognizer alloc] initWithTarget:rootVC action:@selector(onTap:)];
	[tapArea addGestureRecognizer:tgr];
	[rv addSubview:tapArea];

	UINavigationController *nav = [[UINavigationController alloc] initWithRootViewController:rootVC];
	UIWindow *win = [[UIWindow alloc] init];
	[win setRootViewController:nav];

	DemoVC529 *vc2 = [[DemoVC529 alloc] init];
	[vc2 setTitle:@"DETAIL"];
	[nav pushViewController:vc2 animated:YES];
	if ([[nav viewControllers] count] != 2 || [nav topViewController] != vc2) return 0x9c;
	[nav popViewControllerAnimated:YES];
	if ([nav topViewController] != rootVC || g_vc_loaded < 2 || g_vc_appeared < 2) return 0x9d;

	(void)[win dispatchTouch:[UITouch touchAtX:25 y:12 phase:3]];
	(void)[win dispatchTouch:[UITouch touchAtX:110 y:12 phase:3]];
	(void)[win dispatchTouch:[UITouch touchAtX:215 y:12 phase:3]];
	if (![sw isOn] || [sl value] < 0.7 || g_sw_events != 1 || g_sl_events != 1 || g_tap_events != 1) return 0x9e;
	if ([win renderAndVerifyOnFB0] != 0) return 0x9f;
	puts("IOS18_FW64_UIKIT_VC_OK!");

	exit(0x18);
}
