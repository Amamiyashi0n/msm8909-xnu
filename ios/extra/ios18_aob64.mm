/*
 * Milestone #542 real ARMv8.3-a+crypto+dotprod+fp16+sha3 Objective-C++20 iOS 18.0
 * unprefixed POSIX pthread_*, wildcard AOB byte-pattern scanning + MSHookFunction,
 * and genuine ARMv8.3-A PAC/AUT/XPAC/BRAA/BLRAA/RETAA/LDRAA guest (/extra/ios18_aob64):
 *   - Phase 1: Standard unprefixed pthread_create/self/join, mutex, cond, rwlock.
 *   - Phase 2: IDA-style wildcard AOB scan of __TEXT,__text locating an unexported
 *              signature-tagged function + MSHookFunction + clean unhook.
 *   - Phase 3: Real ARMv8.3-A PACIA/AUTIA/PACIB/AUTIB/PACDA/AUTDA/XPACI/XPACD/
 *              BRAA/BLRAA/RETAA/LDRAA verification (catching old RBIT/XZR mis-decode bugs)
 *              + flock-serialized /dev/fb0 verification.
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long size_t;
typedef struct objc_class *Class;
typedef struct objc_object *id;

typedef struct { uint32_t lock; } p_mutex_t;
typedef struct { volatile uint32_t seq; } p_cond_t;
typedef struct { uint32_t lock; volatile int32_t readers; volatile int32_t writer; } p_rwlock_t;

extern "C" {
int      sys_open(const char *path, int flags, int mode);
long     sys_write(int fd, const void *buf, size_t n);
int      sys_close(int fd);
size_t   ios18_strlen(const char *s);
const void *_dyld_get_image_header(uint32_t idx);
const uint8_t *ios18_scan_image_pattern(const void *mhp, const char *seg, const char *sect, const char *sig);
void     MSHookFunction(void *symbol, void *replace, void **result);
int      ios18_unhook_function(void *target);

/* Strictly unprefixed standard POSIX pthread_* symbols (#542) */
int      pthread_create(uint64_t *t, const void *attr, void *(*fn)(void *), void *arg);
int      pthread_join(uint64_t t, void **res);
uint64_t pthread_self(void);
int      pthread_mutex_init(p_mutex_t *m, const void *a);
int      pthread_mutex_destroy(p_mutex_t *m);
int      pthread_mutex_lock(p_mutex_t *m);
int      pthread_mutex_trylock(p_mutex_t *m);
int      pthread_mutex_unlock(p_mutex_t *m);
int      pthread_cond_init(p_cond_t *c, const void *a);
int      pthread_cond_destroy(p_cond_t *c);
int      pthread_cond_wait(p_cond_t *c, p_mutex_t *m);
int      pthread_cond_signal(p_cond_t *c);
int      pthread_cond_broadcast(p_cond_t *c);
int      pthread_rwlock_init(p_rwlock_t *rw, const void *a);
int      pthread_rwlock_destroy(p_rwlock_t *rw);
int      pthread_rwlock_rdlock(p_rwlock_t *rw);
int      pthread_rwlock_wrlock(p_rwlock_t *rw);
int      pthread_rwlock_unlock(p_rwlock_t *rw);

int      target_sig_542(int x);
uint64_t pac_helper_542(uint64_t val);
uint64_t pac_branch_542(uint64_t (*fn)(uint64_t), uint64_t arg);
uint64_t pac_ldraa_542(const uint64_t *slot);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
@end
@interface CGContext : NSObject
- (void)clear:(uint16_t)rgb565;
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (int)presentAndVerify;
@end

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

struct p1_ctx {
	p_mutex_t mu;
	p_cond_t  cv;
	p_rwlock_t rw;
	int ready;
	int accum;
	uint64_t child_tid;
};
static void *p1_worker(void *arg) {
	struct p1_ctx *c = (struct p1_ctx *)arg;
	c->child_tid = pthread_self();
	pthread_mutex_lock(&c->mu);
	c->accum += 25;
	c->ready = 1;
	pthread_cond_signal(&c->cv);
	pthread_mutex_unlock(&c->mu);
	pthread_rwlock_wrlock(&c->rw);
	c->accum += 17;
	pthread_rwlock_unlock(&c->rw);
	return (void *)0x542l;
}
static int phase1_pthread_std(void) {
	struct p1_ctx c;
	c.ready = 0; c.accum = 0; c.child_tid = 0ull;
	if (pthread_mutex_init(&c.mu, nullptr) != 0) return -1;
	if (pthread_cond_init(&c.cv, nullptr) != 0) return -2;
	if (pthread_rwlock_init(&c.rw, nullptr) != 0) return -3;
	if (pthread_mutex_trylock(&c.mu) != 0) return -4;
	pthread_mutex_unlock(&c.mu);

	uint64_t main_tid = pthread_self(), t = 0ull;
	if (pthread_create(&t, nullptr, p1_worker, &c) != 0) return -5;
	pthread_mutex_lock(&c.mu);
	while (!c.ready) pthread_cond_wait(&c.cv, &c.mu);
	pthread_cond_broadcast(&c.cv);
	pthread_mutex_unlock(&c.mu);
	void *res = nullptr;
	if (pthread_join(t, &res) != 0 || (long)res != 0x542l) return -6;
	if (c.child_tid == 0ull || c.child_tid == main_tid) return -7;
	pthread_rwlock_rdlock(&c.rw);
	int tot = c.accum;
	pthread_rwlock_unlock(&c.rw);
	pthread_rwlock_destroy(&c.rw);
	pthread_cond_destroy(&c.cv);
	pthread_mutex_destroy(&c.mu);
	if (tot != 42) return -8;
	con_puts("IOS18_AOB_PTHREAD_STD_OK!");
	return 0;
}

/* Stripped-style target located purely via IDA wildcard AOB bytes (no symbol lookup) */
__asm__(
	".text\n"
	".align 4\n"
	".globl _target_sig_542\n"
	"_target_sig_542:\n"
	"    movz w9, #0x5a42\n"
	"    movk w9, #0x1854, lsl #16\n"
	"    add w0, w0, #11\n"
	"    add w0, w0, w9, lsr #28\n"
	"    ret\n"
);
typedef int (*sig_fn_t)(int);
static sig_fn_t g_orig_sig = nullptr;
static int det_sig_542(int x) { return g_orig_sig(x) * 2 + 5; }

static int phase2_aob_hook(void) {
	const void *hdr = _dyld_get_image_header(0u);
	/* movz w9,#0x5a42 (49 48 8B 52); movk w9,#0x1854,lsl#16 (89 0A A3 72); wildcard x2; ret */
	const uint8_t *hit = ios18_scan_image_pattern(
	    hdr, "__TEXT", "__text", "49 48 8B 52 89 0A A3 72 ?? ?? ?? ?? ?? ?? ?? ?? C0 03 5F D6");
	if (!hit) return -10;
	if (ios18_scan_image_pattern(hdr, "__TEXT", "__text", "DE AD BE EF 00 11 22 33 44 55") != nullptr) return -11;
	sig_fn_t fn = (sig_fn_t)(void *)hit;
	if (fn(30) != 42) return -12; /* 30 + 11 + 1 */
	MSHookFunction((void *)fn, (void *)det_sig_542, (void **)&g_orig_sig);
	if (!g_orig_sig || fn(30) != 89) return -13; /* 42 * 2 + 5 */
	if (ios18_unhook_function((void *)fn) != 0 || fn(30) != 42) return -14;
	con_puts("IOS18_AOB_SIG_HOOK_OK!");
	return 0;
}

/* Genuine ARMv8.3-A PAC / AUT / XPAC / BRAA / BLRAA / RETAA / LDRAA sequence */
__asm__(
	".text\n"
	".align 4\n"
	".globl _pac_helper_542\n"
	"_pac_helper_542:\n"
	"    paciasp\n"
	"    mov x9, #0x1234\n"
	"    pacia x0, x9\n"
	"    autia x0, x9\n"
	"    pacib x0, x9\n"
	"    autib x0, x9\n"
	"    pacda x0, x9\n"
	"    autda x0, x9\n"
	"    xpaci x0\n"
	"    xpacd x0\n"
	"    add x0, x0, #5\n"
	"    retaa\n"
	".align 4\n"
	".globl _pac_branch_542\n"
	"_pac_branch_542:\n"
	"    paciasp\n"
	"    stp x29, x30, [sp, #-16]!\n"
	"    mov x29, sp\n"
	"    mov x16, x0\n"
	"    mov x0, x1\n"
	"    mov x17, #0x42\n"
	"    pacia x16, x17\n"
	"    blraa x16, x17\n"
	"    ldp x29, x30, [sp], #16\n"
	"    retaa\n"
	".align 4\n"
	".globl _pac_ldraa_542\n"
	"_pac_ldraa_542:\n"
	"    ldraa x0, [x0, #8]\n"
	"    ret\n"
);

static int phase3_arm64e_pac_fb0(void) {
	/* Non-zero pointer-like value tests PACIA/AUTIA/XPACI don't mis-decode as RBIT or zero X0 */
	uint64_t inp = 0x0000000100001230ull;
	if (pac_helper_542(inp) != (inp + 5ull)) return -20;
	if (pac_branch_542(pac_helper_542, inp) != (inp + 5ull)) return -21;

	/* LDRAA with real QARMA-64 PACDA signature + tamper-detection check */
	uint64_t arr[2] = { 0x1111ull, 0x00542a0bull };
	uint64_t signed_ptr = (uint64_t)(unsigned long)arr;
	__asm__ volatile("pacdza %0" : "+r"(signed_ptr));
	if (pac_ldraa_542((const uint64_t *)(unsigned long)signed_ptr) != 0x00542a0bull) return -22;
	uint64_t tampered = signed_ptr ^ (1ull << 50);
	__asm__ volatile("autdza %0" : "+r"(tampered));
	if (((tampered >> 53) & 3ull) != 1ull) return -24;

	CGContext *fb = [[CGContext alloc] init];
	[fb clear:0x0841u];
	[fb fillRectX:16 y:2 w:208 h:12 color:0x07e0u];
	if ([fb presentAndVerify] != 0) return -23;

	con_puts("IOS18_AOB_ARM64E_PAC_FB0_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int rc;
	if ((rc = phase1_pthread_std()) != 0)    { sys_close(g_con); return 0x40 + (-rc & 0x1f); }
	if ((rc = phase2_aob_hook()) != 0)       { sys_close(g_con); return 0x60 + (-rc & 0x1f); }
	if ((rc = phase3_arm64e_pac_fb0()) != 0) { sys_close(g_con); return 0xa0 + (-rc & 0x1f); }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
