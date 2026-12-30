/*
 * Milestone #530 end-to-end iOS 18.0 Objective-C++20 verification guest (/extra/ios18_ui64).
 * Compiled with -std=c++20 -O2 -fPIC -fobjc-arc -fblocks -fstack-protector-strong -fno-exceptions -fno-rtti.
 * Verifies:
 *   1. C++20 aligned/nothrow new/delete, GCD barrier/group_notify/dispatch_source(kqueue TIMER)/specific,
 *      recursive pthread mutex, pthread naming, POSIX formatting/fs/time/uname/signal, and #530 ARM64 ISA (AES/FP16/SLI/SADDL/FMAX).
 *   2. libobjc64 OBJC_ASSOCIATION_COPY, +resolveInstanceMethod:, introspection APIs,
 *      Foundation64 subscripting, NSDictionary/NSNull/NSCache/KVC, NSFileManager dir+attrs(NSFileSize),
 *      NSString path/file helpers, XML plist (100) + bplist00 double (0x23) & UTF-16BE (0x60), NSBundle Info key.
 *   3. UIKit64 UIResponder, UIView superview/remove/alpha/cornerRadius/animate, UIStackView, UITextField,
 *      UITableView/Cell tap+delegate, UITabBarController tab switch, UIAlertController/Action block, UIApplication/FB0.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)

typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef void *IMP;

extern "C" {
int   sys_open(const char *p, int f, int m);
long  sys_write(int fd, const void *b, size_t n);
int   sys_close(int fd);
int   sys_unlink(const char *p);
int   usleep(uint32_t usec);
size_t strlen(const char *s);
int   strcmp(const char *a, const char *b);
int   strncmp(const char *a, const char *b, size_t n);
void *memset(void *d, int c, size_t n);
void *memcpy(void *d, const void *s, size_t n);
void  free(void *p) __asm__("_ios18_free");
void  ios18_free(void *p);
int   asprintf(char **ret, const char *fmt, ...);
char *basename(char *path);
char *dirname(char *path);
char *realpath(const char *path, char *resolved);
int   mkstemp(char *tmpl);
struct ios18_tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; long tm_gmtoff; char *tm_zone; };
struct ios18_tm *gmtime_r(const long *tp, struct ios18_tm *out);
size_t strftime(char *s, size_t max, const char *fmt, const struct ios18_tm *tm);
double difftime(long t1, long t0);
struct ios18_utsname { char sysname[256], nodename[256], release[256], version[256], machine[256]; };
int   uname(struct ios18_utsname *u);
int   gethostname(char *name, size_t len);
long  sysconf(int name);
typedef void (*sig_fn_t)(int);
sig_fn_t signal(int sig, sig_fn_t fn);
int   raise(int sig);

typedef struct { uint32_t type; } ios18_mutexattr_t;
typedef struct { uint32_t opaque; } ios18_mutex_t;
int   pthread_mutexattr_init(ios18_mutexattr_t *a);
int   pthread_mutexattr_settype(ios18_mutexattr_t *a, int t);
int   pthread_mutexattr_gettype(const ios18_mutexattr_t *a, int *t);
int   pthread_mutexattr_destroy(ios18_mutexattr_t *a);
int   ios18_pthread_mutex_init(ios18_mutex_t *m, const void *a);
int   ios18_pthread_mutex_lock(ios18_mutex_t *m);
int   ios18_pthread_mutex_unlock(ios18_mutex_t *m);
int   ios18_pthread_mutex_destroy(ios18_mutex_t *m);
int   pthread_setname_np(const char *name);
int   pthread_getname_np(uint64_t tid, char *buf, size_t len);
int   pthread_equal(uint64_t t1, uint64_t t2);
uint64_t ios18_pthread_self(void);

void *dispatch_queue_create(const char *label, void *attr);
const char *dispatch_queue_get_label(void *q);
void  dispatch_queue_set_specific(void *q, const void *key, void *ctx, void (*dtor)(void *));
void *dispatch_get_specific(const void *key);
void  dispatch_get_global_queue_dummy(void);
void *dispatch_get_global_queue(long id, unsigned long fl);
void  dispatch_once_f(volatile uint32_t *pred, void *ctx, void (*fn)(void *));
void  dispatch_sync(void *q, void (^blk)(void));
void  dispatch_sync_f(void *q, void *ctx, void (*fn)(void *));
void  dispatch_barrier_async(void *q, void (^blk)(void));
void *dispatch_group_create(void);
void  dispatch_group_enter(void *g);
void  dispatch_group_leave(void *g);
void  dispatch_group_notify(void *g, void *q, void (^blk)(void));
long  dispatch_group_wait(void *g, uint64_t to);
extern const uint32_t _dispatch_source_type_timer;
extern const uint32_t _dispatch_source_type_data_add;
void *dispatch_source_create(const void *type, unsigned long handle, unsigned long mask, void *q);
void  dispatch_source_set_event_handler(void *src, void (^handler)(void));
void  dispatch_source_set_timer(void *src, uint64_t start, uint64_t interval_ns, uint64_t leeway);
void  dispatch_source_resume(void *src);
void  dispatch_source_cancel(void *src);
long  dispatch_source_testcancel(void *src);
void  dispatch_source_merge_data(void *src, unsigned long val);
unsigned long dispatch_source_get_data(void *src);

Class objc_getClass(const char *n);
Class objc_lookUpClass(const char *n);
const char *object_getClassName(id o);
int   class_isMetaClass(Class c);
void *class_getInstanceMethod(Class c, SEL s);
void *class_getClassMethod(Class c, SEL s);
const void *class_getInstanceVariable(Class c, const char *n);
const void *class_getProperty(Class c, const char *n);
const char *property_getAttributes(const void *p);
uint32_t method_getNumberOfArguments(const void *m);
int   class_addMethod(Class c, SEL s, IMP imp, const char *types);
void  objc_setAssociatedObject(id obj, const void *key, id val, uint32_t policy);
id    objc_getAssociatedObject(id obj, const void *key);
SEL   sel_registerName(const char *n);
const char *sel_getName(SEL s);
id    objc_msgSend(id self, SEL sel);

void *_ZnwmSt11align_val_t(size_t n, size_t al);
void  _ZdlPvSt11align_val_t(void *p, size_t al);
void  _ZdlPvmSt11align_val_t(void *p, size_t sz, size_t al);
void *_ZnwmRKSt9nothrow_t(size_t n, const void *nt);
void  _ZdlPvRKSt9nothrow_t(void *p, const void *nt);
}

static void con_puts(const char *s) {
	int fd = sys_open("/dev/console", 2, 0);
	if (fd >= 0) { (void)sys_write(fd, s, strlen(s)); (void)sys_close(fd); }
}

@interface NSObject {
	Class isa;
}
+ (id)alloc;
+ (Class)class;
- (id)init;
- (BOOL)isKindOfClass:(Class)cls;
- (id)valueForKey:(id)key;
- (void)setValue:(id)val forKey:(id)key;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (BOOL)isEqualToString:(NSString *)other;
- (NSString *)pathExtension;
- (NSString *)stringByDeletingPathExtension;
- (NSString *)stringByAppendingPathExtension:(NSString *)ext;
+ (NSString *)stringWithContentsOfFile:(NSString *)path encoding:(NSUInteger)enc error:(id *)err;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAux encoding:(NSUInteger)enc error:(id *)err;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithDouble:(double)v;
- (int)intValue;
- (unsigned long long)unsignedLongLongValue;
- (BOOL)boolValue;
- (double)doubleValue;
@end
@interface NSData : NSObject
+ (NSData *)dataWithBytes:(const void *)b length:(NSUInteger)len;
- (const void *)bytes;
- (NSUInteger)length;
@end
@interface NSArray : NSObject
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (id)objectAtIndexedSubscript:(NSUInteger)idx;
- (NSUInteger)count;
@end
@interface NSMutableArray : NSArray
- (void)setObject:(id)obj atIndexedSubscript:(NSUInteger)idx;
@end
@interface NSDictionary : NSObject
+ (NSDictionary *)dictionaryWithObjects:(const id *)vals forKeys:(const id *)keys count:(NSUInteger)cnt;
- (id)objectForKey:(NSString *)key;
- (id)objectForKeyedSubscript:(id)key;
- (NSUInteger)count;
@end
@interface NSMutableDictionary : NSDictionary
+ (NSMutableDictionary *)dictionary;
- (void)setObject:(id)val forKey:(NSString *)key;
- (void)setObject:(id)val forKeyedSubscript:(id)key;
@end
@interface NSNull : NSObject
+ (NSNull *)null;
@end
@interface NSCache : NSObject
- (void)setCountLimit:(NSUInteger)lim;
- (void)setObject:(id)obj forKey:(id)key;
- (id)objectForKey:(id)key;
@end
@interface NSNotificationCenter : NSObject
+ (NSNotificationCenter *)defaultCenter;
- (void)addObserver:(id)obs selector:(SEL)sel name:(NSString *)name;
- (void)removeObserver:(id)obs;
- (int)postNotificationName:(NSString *)name object:(id)obj;
@end
@interface NSFileManager : NSObject
+ (NSFileManager *)defaultManager;
- (NSArray *)contentsOfDirectoryAtPath:(NSString *)path error:(id *)err;
- (NSDictionary *)attributesOfItemAtPath:(NSString *)path error:(id *)err;
- (BOOL)removeItemAtPath:(NSString *)path;
@end
@interface NSPropertyListSerialization : NSObject
+ (NSData *)dataWithPropertyList:(id)plist format:(NSUInteger)fmt options:(NSUInteger)opt error:(id *)err;
+ (id)propertyListWithData:(NSData *)data options:(NSUInteger)opt format:(NSUInteger *)fmt error:(id *)err;
@end
@interface NSBundle : NSObject
+ (NSBundle *)mainBundle;
- (id)objectForInfoDictionaryKey:(NSString *)key;
@end

@interface UIResponder : NSObject
- (BOOL)becomeFirstResponder;
- (BOOL)isFirstResponder;
@end
@interface UIColor : NSObject
+ (UIColor *)systemBlueColor;
+ (UIColor *)systemGreenColor;
+ (UIColor *)whiteColor;
@end
@interface CALayer : NSObject
- (void)setCornerRadius:(int)r;
- (int)cornerRadius;
@end
@interface UIView : UIResponder
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (int)frameX;
- (int)frameW;
- (void)setAlpha:(double)a;
- (double)alpha;
- (CALayer *)layer;
- (void)setBackgroundColor:(UIColor *)c;
- (UIView *)superview;
- (NSArray *)subviews;
- (void)addSubview:(UIView *)v;
- (void)removeFromSuperview;
+ (void)animateWithDuration:(double)dur animations:(void (^)(void))anim completion:(void (^)(BOOL finished))comp;
@end
@interface UIStackView : UIView
- (void)setAxis:(NSInteger)a;
- (void)setSpacing:(int)sp;
- (void)addArrangedSubview:(UIView *)v;
@end
@interface UILabel : UIView
- (void)setText:(NSString *)t;
- (NSString *)text;
@end
@interface UITextField : UIView
- (void)setText:(NSString *)t;
- (NSString *)text;
- (void)setPlaceholder:(NSString *)p;
@end
@interface UITableViewCell : UIView
- (id)initWithReuseIdentifier:(NSString *)rid;
- (UILabel *)textLabel;
@end
@interface UITableView : UIView
- (void)setDataSource:(id)ds;
- (void)setDelegate:(id)del;
- (void)setRowHeight:(int)rh;
- (void)reloadData;
- (NSInteger)numberOfRows;
- (int)handleTapAtX:(int)x y:(int)y;
@end
@interface UIViewController : UIResponder
- (UIView *)view;
- (void)setTitle:(NSString *)t;
- (NSString *)title;
@end
@interface UITabBarController : UIViewController
- (void)setViewControllers:(NSArray *)vcs;
- (NSUInteger)selectedIndex;
- (UIViewController *)selectedViewController;
@end
@interface UITouch : NSObject
+ (UITouch *)touchAtX:(int)x y:(int)y phase:(int)p;
@end
@interface UIWindow : UIView
- (void)setRootViewController:(UIViewController *)vc;
- (int)dispatchTouch:(UITouch *)touch;
- (int)renderAndVerifyOnFB0;
@end
@interface UIAlertAction : NSObject
+ (UIAlertAction *)actionWithTitle:(NSString *)title style:(NSInteger)style handler:(void (^)(id action))handler;
@end
@interface UIAlertController : UIViewController
+ (UIAlertController *)alertControllerWithTitle:(NSString *)title message:(NSString *)msg preferredStyle:(NSInteger)style;
- (void)addAction:(UIAlertAction *)action;
- (int)triggerActionAtIndex:(NSUInteger)idx;
@end
@interface UIApplication : NSObject
+ (UIApplication *)sharedApplication;
- (void)setKeyWindow:(UIWindow *)w;
- (UIWindow *)keyWindow;
@end

/* --- Helper ObjC classes --- */
static int g_dyn_resolved = 0;
static int dyn_answer_imp(id, SEL) { return 530; }

@interface CopyBox530 : NSObject {
@public
	int _tag;
}
- (id)copy;
@property (nonatomic, strong) NSString *label;
@end
@implementation CopyBox530
- (id)copy {
	CopyBox530 *c = [[CopyBox530 alloc] init];
	c->_tag = _tag;
	return c;
}
+ (BOOL)resolveInstanceMethod:(SEL)sel {
	if (sel && strcmp(sel_getName(sel), "dynamicAnswer530") == 0) {
		g_dyn_resolved = 1;
		return class_addMethod((Class)self, sel, (IMP)dyn_answer_imp, "i@:") ? YES : NO;
	}
	return NO;
}
@end

@interface Obs530 : NSObject {
@public
	int _hits;
}
- (void)onPing:(id)obj;
@end
@implementation Obs530
- (void)onPing:(id)obj { (void)obj; _hits++; }
@end

@interface ListVC530 : UIViewController {
@public
	int _selectedRow;
	UITableView *_tbl;
}
- (NSInteger)tableView:(id)tv numberOfRowsInSection:(NSInteger)sec;
- (UITableViewCell *)tableView:(id)tv cellForRowAtIndexPath:(id)ip;
- (void)tableView:(id)tv didSelectRowAtIndexPath:(id)ip;
@end
@implementation ListVC530
- (id)init { self = [super init]; if (self) _selectedRow = -1; return self; }
- (NSInteger)tableView:(id)tv numberOfRowsInSection:(NSInteger)sec { (void)tv; (void)sec; return 2; }
- (UITableViewCell *)tableView:(id)tv cellForRowAtIndexPath:(id)ip {
	(void)tv;
	UITableViewCell *cell = [[UITableViewCell alloc] initWithReuseIdentifier:@"R"];
	int r = [(NSNumber *)ip intValue];
	[[cell textLabel] setText:(r == 0) ? @"ROW0" : @"ROW1"];
	return cell;
}
- (void)tableView:(id)tv didSelectRowAtIndexPath:(id)ip {
	(void)tv; _selectedRow = [(NSNumber *)ip intValue];
}
@end

static volatile int g_sig_got = 0;
static void sig_cb(int s) { g_sig_got = s; }
static int g_once_val = 0;
static void once_cb(void *ctx) { *(int *)ctx += 11; }
static int g_syncf_val = 0;
static void syncf_cb(void *ctx) { *(int *)ctx = 77; }

static int test_isa_530() {
	uint64_t ctr = 0, dcz = 0;
	__asm__ volatile("mrs %0, ctr_el0" : "=r"(ctr));
	__asm__ volatile("mrs %0, dczid_el0" : "=r"(dcz));
	if ((ctr & 0xfu) != 4u || (dcz & 0x1fu) != 4u) return -1;

	/* SADDL / USUBL / SMLAL */
	int8_t sb[8] = { -1, 2, -3, 4, 5, -6, 7, -8 };
	int8_t sc[8] = { 10, -2, 3, 4, -5, 6, 7, 8 };
	int16_t sres[8] = { 0 };
	__asm__ volatile(
		"ldr d0, [%1]\n\tldr d1, [%2]\n\tsaddl v2.8h, v0.8b, v1.8b\n\tstr q2, [%0]\n\t"
		:: "r"(sres), "r"(sb), "r"(sc) : "v0", "v1", "v2", "memory");
	if (sres[0] != 9 || sres[1] != 0 || sres[7] != 0) return -2;

	/* SLI / SRI */
	uint32_t va[4] = { 0x0000000fu, 0x00000001u, 0, 0 };
	uint32_t vb[4] = { 0x000000a0u, 0x000000b0u, 0, 0 };
	__asm__ volatile(
		"ld1 {v0.4s}, [%0]\n\tld1 {v1.4s}, [%1]\n\tsli v0.4s, v1.4s, #4\n\tst1 {v0.4s}, [%0]\n\t"
		:: "r"(va), "r"(vb) : "v0", "v1", "memory");
	if (va[0] != 0x00000a0fu || va[1] != 0x00000b01u) return -3;

	/* FMAX / FMIN / FMAXP */
	float fa[4] = { 1.0f, 5.0f, -2.0f, 3.0f }, fb[4] = { 2.0f, 4.0f, -1.0f, 9.0f }, fr[4] = { 0 };
	__asm__ volatile(
		"ld1 {v0.4s}, [%1]\n\tld1 {v1.4s}, [%2]\n\tfmax v2.4s, v0.4s, v1.4s\n\tfmaxp v3.4s, v2.4s, v2.4s\n\tst1 {v3.4s}, [%0]\n\t"
		:: "r"(fr), "r"(fa), "r"(fb) : "v0", "v1", "v2", "v3", "memory");
	if (fr[0] < 4.9f || fr[1] < 8.9f) return -4;

	/* FCVT h <-> s */
	float in_f = 3.5f, out_f = 0.0f;
	uint16_t mid_h = 0;
	__asm__ volatile(
		"ldr s0, [%2]\n\tfcvt h1, s0\n\tstr h1, [%1]\n\tfcvt s2, h1\n\tstr s2, [%0]\n\t"
		:: "r"(&out_f), "r"(&mid_h), "r"(&in_f) : "s0", "s1", "s2", "memory");
	if (mid_h != 0x4300u || out_f != 3.5f) return -5;

	/* ARMv8 Crypto AES: AESE(0,0)[0] == 0x63, and AESE+AESMC -> AESIMC+AESD round-trip */
	uint8_t pt[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
	uint8_t rk[16] = { 0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c };
	uint8_t zblk[16] = { 0 }, rt[16] = { 0 };
	__asm__ volatile(
		"ld1 {v0.16b}, [%0]\n\tmovi v1.16b, #0\n\t.inst 0x4e284820\n\tst1 {v0.16b}, [%0]\n\t"
		:: "r"(zblk) : "v0", "v1", "memory");
	if (zblk[0] != 0x63u) return -6;
	memcpy(rt, pt, 16);
	__asm__ volatile(
		"ld1 {v0.16b}, [%0]\n\tld1 {v1.16b}, [%1]\n\t"
		".inst 0x4e284820\n\t" /* aese v0.16b, v1.16b */
		".inst 0x4e286800\n\t" /* aesmc v0.16b, v0.16b */
		".inst 0x4e287800\n\t" /* aesimc v0.16b, v0.16b */
		"movi v2.16b, #0\n\t"
		".inst 0x4e285840\n\t" /* aesd v0.16b, v2.16b */
		"eor v0.16b, v0.16b, v1.16b\n\t"
		"st1 {v0.16b}, [%0]\n\t"
		:: "r"(rt), "r"(rk) : "v0", "v1", "v2", "memory");
	for (int i = 0; i < 16; i++) if (rt[i] != pt[i]) return -7;
	return 0;
}

static int test_sys_cxx_gcd() {
	if (test_isa_530() != 0) return -1;

	/* C++20 aligned & nothrow operator new/delete */
	uint8_t dummy_nt = 0;
	void *ap = _ZnwmSt11align_val_t(128, 64);
	if (!ap || (((size_t)ap) & 63ul) != 0ul) return -2;
	*(uint32_t *)ap = 0x530a64u;
	_ZdlPvmSt11align_val_t(ap, 128, 64);
	void *np = _ZnwmRKSt9nothrow_t(32, &dummy_nt);
	if (!np) return -3;
	_ZdlPvRKSt9nothrow_t(np, &dummy_nt);

	/* Recursive pthread mutex + naming */
	ios18_mutexattr_t attr; ios18_mutex_t rm; int ty = 0;
	if (pthread_mutexattr_init(&attr) != 0 || pthread_mutexattr_settype(&attr, 2) != 0) return -4;
	if (pthread_mutexattr_gettype(&attr, &ty) != 0 || ty != 2) return -4;
	if (ios18_pthread_mutex_init(&rm, &attr) != 0) return -4;
	(void)pthread_mutexattr_destroy(&attr);
	if (ios18_pthread_mutex_lock(&rm) != 0 || ios18_pthread_mutex_lock(&rm) != 0) return -5;
	if (ios18_pthread_mutex_unlock(&rm) != 0 || ios18_pthread_mutex_unlock(&rm) != 0) return -5;
	(void)ios18_pthread_mutex_destroy(&rm);
	(void)pthread_setname_np("ui64-main");
	char tname[32] = { 0 };
	if (pthread_getname_np(ios18_pthread_self(), tname, sizeof(tname)) != 0 || strcmp(tname, "ui64-main") != 0) return -6;
	if (!pthread_equal(ios18_pthread_self(), ios18_pthread_self())) return -6;

	/* GCD label/specific/once_f/sync_f/barrier_async/group_notify/dispatch_source(TIMER+DATA_ADD) */
	void *q = dispatch_queue_create("com.m530.serial", nullptr);
	if (!q || strcmp(dispatch_queue_get_label(q), "com.m530.serial") != 0) return -7;
	static const int sk = 1; int sv = 9001;
	dispatch_queue_set_specific(q, &sk, &sv, nullptr);
	__block int got_spec = 0;
	dispatch_sync(q, ^{ int *p = (int *)dispatch_get_specific(&sk); if (p) got_spec = *p; });
	if (got_spec != 9001) return -8;
	static volatile uint32_t once_pred = 0;
	dispatch_once_f(&once_pred, &g_once_val, once_cb);
	dispatch_once_f(&once_pred, &g_once_val, once_cb);
	dispatch_sync_f(q, &g_syncf_val, syncf_cb);
	if (g_once_val != 11 || g_syncf_val != 77) return -9;

	void *grp = dispatch_group_create();
	__block volatile int32_t notified = 0;
	__block volatile int32_t barrier_ran = 0;
	dispatch_group_enter(grp);
	dispatch_group_notify(grp, q, ^{ __atomic_store_n(&notified, 1, __ATOMIC_RELEASE); });
	dispatch_barrier_async(q, ^{ __atomic_store_n(&barrier_ran, 1, __ATOMIC_RELEASE); dispatch_group_leave(grp); });
	if (dispatch_group_wait(grp, ~0ull) != 0) return -10;
	for (int i = 0; i < 40 && !__atomic_load_n(&notified, __ATOMIC_ACQUIRE); i++) usleep(5000);
	if (!__atomic_load_n(&barrier_ran, __ATOMIC_ACQUIRE) || !__atomic_load_n(&notified, __ATOMIC_ACQUIRE)) return -11;

	/* kqueue-backed dispatch_source timer */
	void *tmr = dispatch_source_create(&_dispatch_source_type_timer, 0, 0, q);
	if (!tmr) return -12;
	__block volatile int32_t tmr_fired = 0;
	dispatch_source_set_timer(tmr, 0, 15000000ull, 0);
	dispatch_source_set_event_handler(tmr, ^{ __atomic_store_n(&tmr_fired, 1, __ATOMIC_RELEASE); });
	dispatch_source_resume(tmr);
	for (int i = 0; i < 80 && !__atomic_load_n(&tmr_fired, __ATOMIC_ACQUIRE); i++) usleep(5000);
	dispatch_source_cancel(tmr);
	if (!__atomic_load_n(&tmr_fired, __ATOMIC_ACQUIRE) || !dispatch_source_testcancel(tmr)) return -13;

	/* kqueue-backed dispatch_source data_add */
	void *dsrc = dispatch_source_create(&_dispatch_source_type_data_add, 0, 0, q);
	__block volatile unsigned long dval = 0;
	dispatch_source_set_event_handler(dsrc, ^{ __atomic_store_n(&dval, dispatch_source_get_data(dsrc), __ATOMIC_RELEASE); });
	dispatch_source_resume(dsrc);
	dispatch_source_merge_data(dsrc, 42ul);
	for (int i = 0; i < 80 && !__atomic_load_n(&dval, __ATOMIC_ACQUIRE); i++) usleep(5000);
	dispatch_source_cancel(dsrc);
	if (__atomic_load_n(&dval, __ATOMIC_ACQUIRE) != 42ul) return -14;

	/* POSIX helpers: asprintf, mkstemp, basename/dirname/realpath, strftime/difftime, uname/gethostname/sysconf, signal/raise */
	char *msg = nullptr;
	if (asprintf(&msg, "M%d-%s", 530, "OK") != 7 || !msg || strcmp(msg, "M530-OK") != 0) return -15;
	ios18_free(msg);
	char tmpl[] = "/tmp/m530_XXXXXX";
	int tfd = mkstemp(tmpl);
	if (tfd < 0) return -16;
	(void)sys_write(tfd, "1234567890123", 13); (void)sys_close(tfd);
	(void)sys_unlink(tmpl);
	char pbuf1[] = "/extra/ios18_ui64", pbuf2[] = "/extra/ios18_ui64";
	if (strcmp(basename(pbuf1), "ios18_ui64") != 0 || strcmp(dirname(pbuf2), "/extra") != 0) return -17;
	char rp[256] = { 0 };
	if (!realpath("/extra/ios18_ui64", rp) || strcmp(rp, "/extra/ios18_ui64") != 0) return -17;
	long t0 = 1735689600l; /* 2025-01-01 00:00:00 UTC */
	struct ios18_tm tm; char tstr[32] = { 0 };
	(void)gmtime_r(&t0, &tm);
	if (strftime(tstr, sizeof(tstr), "%F", &tm) != 10 || strcmp(tstr, "2025-01-01") != 0) return -18;
	if (difftime(t0 + 90l, t0) != 90.0) return -18;
	struct ios18_utsname un; char hn[64] = { 0 };
	if (uname(&un) != 0 || strcmp(un.sysname, "Darwin") != 0 || gethostname(hn, sizeof(hn)) != 0 || sysconf(29) != 4096l) return -19;
	(void)signal(30, sig_cb); (void)raise(30);
	if (g_sig_got != 30) return -20;
	return 0;
}

static int test_objc_found_xml() {
	@autoreleasepool {
		/* OBJC_ASSOCIATION_COPY (771) calls -copy and creates distinct instance */
		CopyBox530 *orig = [[CopyBox530 alloc] init]; orig->_tag = 77;
		CopyBox530 *host = [[CopyBox530 alloc] init];
		static const char kAssoc = 0;
		objc_setAssociatedObject(host, &kAssoc, orig, 771u);
		orig->_tag = 999;
		CopyBox530 *got = (CopyBox530 *)objc_getAssociatedObject(host, &kAssoc);
		if (!got || got == orig || got->_tag != 77) return -1;

		/* +resolveInstanceMethod: */
		SEL dsel = sel_registerName("dynamicAnswer530");
		int dans = ((int (*)(id, SEL))objc_msgSend)(host, dsel);
		if (!g_dyn_resolved || dans != 530) return -2;

		/* Introspection APIs */
		Class cc = objc_lookUpClass("CopyBox530");
		if (!cc || class_isMetaClass(cc) || strcmp(object_getClassName(host), "CopyBox530") != 0) return -3;
		void *im = class_getInstanceMethod(cc, sel_registerName("copy"));
		void *cm = class_getClassMethod(cc, sel_registerName("resolveInstanceMethod:"));
		const void *iv = class_getInstanceVariable(cc, "_tag");
		const void *pr = class_getProperty(cc, "label");
		if (!im || !cm || !iv || !pr || method_getNumberOfArguments(cm) != 3u || !property_getAttributes(pr)[0]) return -4;

		/* Objective-C literal subscripting + NSDictionary + NSNull + NSCache + KVC */
		NSMutableArray *ma = (NSMutableArray *)[NSMutableArray array];
		[ma addObject:@"A"]; [ma addObject:@"B"];
		ma[1] = @"B2";
		if (![ma[0] isEqualToString:@"A"] || ![ma[1] isEqualToString:@"B2"]) return -5;
		NSMutableDictionary *md = [NSMutableDictionary dictionary];
		md[@"k1"] = @"v1";
		md[@"k2"] = [NSNull null];
		if (![md[@"k1"] isEqualToString:@"v1"] || md[@"k2"] != [NSNull null]) return -6;
		id ks[2] = { @"x", @"y" }, vs[2] = { @"vx", [NSNumber numberWithInt:42] };
		NSDictionary *imm = [NSDictionary dictionaryWithObjects:vs forKeys:ks count:2];
		if ([imm count] != 2 || ![imm[@"x"] isEqualToString:@"vx"] || [(NSNumber *)imm[@"y"] intValue] != 42) return -7;
		NSCache *cache = [[NSCache alloc] init];
		[cache setCountLimit:2];
		[cache setObject:@"1" forKey:@"a"]; [cache setObject:@"2" forKey:@"b"]; [cache setObject:@"3" forKey:@"c"];
		if ([cache objectForKey:@"a"] != nullptr || ![[cache objectForKey:@"c"] isEqualToString:@"3"]) return -8;
		[host setValue:@"KVC530" forKey:@"label"];
		if (![[host valueForKey:@"label"] isEqualToString:@"KVC530"]) return -9;

		/* NSString path/file helpers + NSFileManager contentsOfDirectory & attributesOfItem (NSFileSize==13) */
		NSString *p = @"/tmp/m530_doc.txt";
		if (![[p pathExtension] isEqualToString:@"txt"] ||
		    ![[p stringByDeletingPathExtension] isEqualToString:@"/tmp/m530_doc"] ||
		    ![[[p stringByDeletingPathExtension] stringByAppendingPathExtension:@"xml"] isEqualToString:@"/tmp/m530_doc.xml"]) return -10;
		id err = nullptr;
		if (![@"1234567890123" writeToFile:p atomically:NO encoding:4 error:&err]) return -11;
		NSString *rb = [NSString stringWithContentsOfFile:p encoding:4 error:&err];
		if (!rb || ![rb isEqualToString:@"1234567890123"]) return -11;
		NSFileManager *fm = [NSFileManager defaultManager];
		NSDictionary *attrs = [fm attributesOfItemAtPath:p error:&err];
		if (!attrs || [(NSNumber *)attrs[@"NSFileSize"] unsignedLongLongValue] != 13ull) return -12;
		(void)[fm removeItemAtPath:p];
		NSArray *extraList = [fm contentsOfDirectoryAtPath:@"/extra" error:&err];
		int saw_uikit = 0;
		for (NSUInteger i = 0; i < [extraList count]; i++) {
			if ([extraList[i] isEqualToString:@"UIKit64.dylib"] ||
			    [extraList[i] isEqualToString:@"dyld_shared_cache_arm64e"]) saw_uikit = 1;
		}
		if (!extraList || [extraList count] < 5 || !saw_uikit) return -13;

		/* NSNotificationCenter removeObserver: */
		Obs530 *obs = [[Obs530 alloc] init];
		NSNotificationCenter *nc = [NSNotificationCenter defaultCenter];
		[nc addObserver:obs selector:sel_registerName("onPing:") name:@"M530Ping"];
		(void)[nc postNotificationName:@"M530Ping" object:nullptr];
		[nc removeObserver:obs];
		(void)[nc postNotificationName:@"M530Ping" object:nullptr];
		if (obs->_hits != 1) return -14;

		/* XML plist (format=100) round-trip + bplist00 double (0x23) round-trip */
		NSMutableDictionary *pl = [NSMutableDictionary dictionary];
		pl[@"name"] = @"iOS18";
		pl[@"ver"] = [NSNumber numberWithInt:530];
		pl[@"pi"] = [NSNumber numberWithDouble:3.14159];
		pl[@"ok"] = [NSNumber numberWithBool:YES];
		NSData *xml = [NSPropertyListSerialization dataWithPropertyList:pl format:100 options:0 error:&err];
		NSUInteger fmt = 0;
		NSDictionary *xback = (NSDictionary *)[NSPropertyListSerialization propertyListWithData:xml options:0 format:&fmt error:&err];
		if (!xml || fmt != 100 || !xback || ![xback[@"name"] isEqualToString:@"iOS18"] ||
		    [(NSNumber *)xback[@"ver"] intValue] != 530 || ![(NSNumber *)xback[@"ok"] boolValue]) return -15;
		double xpi = [(NSNumber *)xback[@"pi"] doubleValue];
		if (xpi < 3.14 || xpi > 3.15) return -15;

		NSData *bp = [NSPropertyListSerialization dataWithPropertyList:pl format:200 options:0 error:&err];
		fmt = 0;
		NSDictionary *bback = (NSDictionary *)[NSPropertyListSerialization propertyListWithData:bp options:0 format:&fmt error:&err];
		if (!bp || fmt != 200 || !bback || [(NSNumber *)bback[@"pi"] doubleValue] < 3.141 ||
		    [(NSNumber *)bback[@"pi"] doubleValue] > 3.142) return -16;

		/* Hand-crafted UTF-16BE bplist00 ("Hi") */
		static const uint8_t u16bp[] = {
			'b','p','l','i','s','t','0','0',
			0x62, 0x00,'H', 0x00,'i',
			0x08,
			0,0,0,0,0,0, 1,1,
			0,0,0,0,0,0,0,1,
			0,0,0,0,0,0,0,0,
			0,0,0,0,0,0,0,13
		};
		NSString *u16s = (NSString *)[NSPropertyListSerialization propertyListWithData:[NSData dataWithBytes:u16bp length:sizeof(u16bp)] options:0 format:&fmt error:&err];
		if (!u16s || ![u16s isEqualToString:@"Hi"]) return -17;

		/* NSBundle info key fallback */
		NSString *mv = (NSString *)[[NSBundle mainBundle] objectForInfoDictionaryKey:@"MinimumOSVersion"];
		if (!mv || ![mv isEqualToString:@"18.0"]) return -18;
	}
	return 0;
}

static int test_uikit_530() {
	@autoreleasepool {
		/* UIResponder + UIView hierarchy/alpha/cornerRadius/animate + UIStackView */
		UIView *parent = [[UIView alloc] init];
		[parent setFrameX:0 y:0 w:240 h:16];
		UIStackView *stack = [[UIStackView alloc] init];
		[stack setFrameX:0 y:0 w:200 h:10];
		[stack setAxis:0]; [stack setSpacing:4];
		UILabel *la = [[UILabel alloc] init]; [la setText:@"L"];
		UITextField *tf = [[UITextField alloc] init]; [tf setPlaceholder:@"ID"]; [tf setText:@"U530"];
		(void)[tf becomeFirstResponder];
		if (![tf isFirstResponder] || ![stack isKindOfClass:[UIResponder class]]) return -1;
		[stack addArrangedSubview:la]; [stack addArrangedSubview:tf];
		[parent addSubview:stack];
		if ([stack superview] != parent || [[parent subviews] count] != 1) return -2;
		if ([la frameW] != 98 || [tf frameX] != 102) return -3;
		[[parent layer] setCornerRadius:2];
		__block int anim_done = 0;
		[UIView animateWithDuration:0.1 animations:^{ [parent setAlpha:0.9]; } completion:^(BOOL fin){ anim_done = fin ? 1 : 0; }];
		if (!anim_done || [parent alpha] < 0.89) return -4;
		[tf removeFromSuperview];
		if ([tf superview] != nullptr) return -5;

		/* UITableView + UITabBarController + UIAlertController + UIApplication + FB0 verify */
		ListVC530 *tab0 = [[ListVC530 alloc] init]; [tab0 setTitle:@"LIST"];
		UITableView *tbl = [[UITableView alloc] init];
		[tbl setFrameX:0 y:0 w:240 h:10]; [tbl setRowHeight:5];
		[tbl setDataSource:tab0]; [tbl setDelegate:tab0];
		[tbl reloadData];
		if ([tbl numberOfRows] != 2) return -6;
		[[tab0 view] addSubview:tbl];
		tab0->_tbl = tbl;

		UIViewController *tab1 = [[UIViewController alloc] init]; [tab1 setTitle:@"INFO"];
		UILabel *l1 = [[UILabel alloc] init]; [l1 setFrameX:2 y:1 w:200 h:8]; [l1 setText:@"IOS18_530"];
		[[tab1 view] setBackgroundColor:[UIColor systemBlueColor]];
		[[tab1 view] addSubview:l1];

		UITabBarController *tbc = [[UITabBarController alloc] init];
		NSArray *vcs = [NSArray array]; [vcs addObject:tab0]; [vcs addObject:tab1];
		[tbc setViewControllers:vcs];

		UIWindow *win = [[UIWindow alloc] init];
		[win setRootViewController:tbc];
		[[UIApplication sharedApplication] setKeyWindow:win];
		if ([[UIApplication sharedApplication] keyWindow] != win) return -7;

		/* Tap table row 1 at (20, 6) */
		if ([win dispatchTouch:[UITouch touchAtX:20 y:6 phase:0]] < 1 || tab0->_selectedRow != 1) return -8;
		/* Tap tab bar right half (180, 12) to switch to tab1 */
		if ([win dispatchTouch:[UITouch touchAtX:180 y:12 phase:0]] < 1 || [tbc selectedIndex] != 1) return -9;
		if ([tbc selectedViewController] != tab1) return -9;

		/* UIAlertController + capturing block UIAlertAction */
		__block int alert_val = 0;
		UIAlertController *ac = [UIAlertController alertControllerWithTitle:@"OK" message:@"M530" preferredStyle:1];
		[ac addAction:[UIAlertAction actionWithTitle:@"YES" style:0 handler:^(id){ alert_val = 530; }]];
		if ([ac triggerActionAtIndex:0] != 1 || alert_val != 530) return -10;

		if ([win renderAndVerifyOnFB0] != 0) return -11;
	}
	return 0;
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	int r1 = test_sys_cxx_gcd();
	if (r1 != 0) return 0x40 + (-r1);
	con_puts("IOS18_UI64_SYS_CXX_GCD_OK!");

	int r2 = test_objc_found_xml();
	if (r2 != 0) return 0x70 + (-r2);
	con_puts("IOS18_UI64_OBJC_FOUND_XML_OK!");

	int r3 = test_uikit_530();
	if (r3 != 0) return 0xa0 + (-r3);
	con_puts("IOS18_UI64_UIKIT_TABS_TBL_OK!");
	return 0x18;
}
