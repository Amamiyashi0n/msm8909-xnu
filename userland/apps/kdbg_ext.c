/*
 * Milestone #468: userland/apps/kdbg_ext.c (/tmp/kdbg_ext468, armv7k MH_PIE, 0 blx, exit 0x91)
 * 1. 8-Register mach_msg_overwrite_trap (-32, separate TX/RX buffers via r7), pfz_exit (-58),
 *    _exclaves_ctl_trap (-88 -> KERN_NOT_SUPPORTED=46) & 7 New MIG RPCs:
 *    mach_vm_allocate_external (4800), mach_vm_deallocate (4801), mach_port_get_refs (3207),
 *    mach_task_is_self (3455), task_register_dyld_set_dyld_state (3448 -> 46),
 *    thread_depress_abort_from_user (3609 -> KERN_NOT_DEPRESSED=36), & thread_get_special_port_from_user (3610)
 * 2. Live kdebug 8 KB Shared-Memory Typefilter Mapping (177), Dynamic Kernel String Table (178),
 *    64-Bit kdebug_trace64 (179, sy_arg_bytes=36 user_sp+28 spill), BSM Audit Session/AUID (353,354,428,429),
 *    & F_ADDSIGS XML-Entitled record_system_event (552)
 * 3. Extended KAuth Security VFS, Symlink lstat64/lchown, Data-Protected openat & Directory Entries:
 *    umask_extended (278), mkdir_extended (292), open_extended (277), openat_dprotected_np (218),
 *    chmod_extended (282), fchmod_extended (283), stat64_extended (341), fstat64_extended (343),
 *    lstat64_extended (342), lstat64 (340), lchown (364), & getdirentries (196)
 * 4. Non-Cancelable VFS I/O Pipeline (396..399,406,408,411,412,414,415) + __pthread_sigmask (329)
 *    + Mach Semaphore Timed/Atomic-Mutex __semwait_signal_nocancel (423) + fork() Child (EXIT:0000005a)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Solar-Lime Band 296..316 (0xafe0) + XPC1 "KE468"
 */
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef signed short       int16_t;
typedef unsigned int       uint32_t;
typedef int                int32_t;
typedef unsigned long long uint64_t;
typedef long long          int64_t;
typedef unsigned long      size_t;

/* Explicit 4-byte AAPCS alignment pad at offset 60 for 112-byte kernel user32_stat64 */
struct user32_stat64_468 {
	int32_t  st_dev;
	uint16_t st_mode;
	uint16_t st_nlink;
	uint64_t st_ino;
	uint32_t st_uid;
	uint32_t st_gid;
	int32_t  st_rdev;
	int32_t  st_atimespec[2];
	int32_t  st_mtimespec[2];
	int32_t  st_ctimespec[2];
	int32_t  st_birthtimespec[2];
	int32_t  _pad_aapcs64;
	int64_t  st_size;
	int64_t  st_blocks;
	int32_t  st_blksize;
	uint32_t st_flags;
	uint32_t st_gen;
	int32_t  st_lspare;
	int64_t  st_qspare[2];
};

#pragma pack(push, 4)
struct mig_hdr468 {
	uint32_t bits, size, remote, local, voucher;
	int32_t  id;
};

struct port_desc468 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t  disp, type;
};

struct iovec32_468 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct cf_kv468 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

extern int      xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern uint32_t xsys_reply_port441(void);
extern int      xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int      xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int      xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int      xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int      xsys_get_bootstrap_port(uint32_t *out_bs);
extern int      xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int      xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int      xsys_proc_setthreadname(const char *name);
extern int      xsys_dispatch_wq_init(void);
extern int      xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void     xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int      xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int      xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int      xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int      xsys_close(int fd);
extern int      xsys_symlinkat446(const char *target, int fd, const char *path);
extern int      xsys_unlinkat446(int fd, const char *path, int flag);
extern int      xsys_fork_pair453(int32_t *out_is_child);
extern void     xsys_exit453(int code);
extern int      xsys_sem_signal459(uint32_t sem);
extern int      xsys_port_alloc_trap466(uint32_t target, uint32_t right, uint32_t *out_name);
extern int      xsys_port_mod_refs_trap466(uint32_t target, uint32_t name, uint32_t right, int32_t delta);
extern int      xsys_port_insert_right_trap467(uint32_t target, uint32_t name, uint32_t poly, uint32_t poly_type);
extern int      xsys_vm_protect_trap467(uint32_t target, uint32_t addr, uint32_t size, int set_max, int new_prot);
extern long long xsys_lseek467(int fd, long long off, int whence);
extern int      xsys_wait4_nocancel467(int pid, int *status, int opts, void *rusage);

/* New #468 libSystem exports */
extern int      xsys_mach_msg_overwrite468(void *send_msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t pri, void *rcv_msg);
extern int      xsys_pfz_exit468(void);
extern int      xsys_exclaves_ctl_trap468(uint32_t port, uint32_t op_flags, uint32_t id_lo, uint32_t id_hi, uint32_t buf, uint32_t sz);
extern int      xsys_kdebug_typefilter468(uint32_t *out_addr, uint32_t *out_size);
extern uint64_t xsys_kdebug_trace_string468(uint32_t debugid, uint64_t str_id, const char *str);
extern int      xsys_kdebug_trace64_468(uint32_t code, uint32_t a1_lo, uint32_t a1_hi, uint32_t a2_lo, uint32_t a2_hi, uint32_t a3_lo, uint32_t a4_lo);
extern int      xsys_getdirentries468(int fd, void *buf, uint32_t cnt, int32_t *basep);
extern int      xsys_openat_dprot468(int dfd, const char *path, int flags, int dpclass, int dpflags, int mode, int authfd);
extern int      xsys_open_ext468(const char *path, int flags, uint32_t uid, uint32_t gid, int mode, void *xsec);
extern int      xsys_umask_ext468(int newmask, void *xsec);
extern int      xsys_chmod_ext468(const char *path, uint32_t uid, uint32_t gid, int mode, void *xsec);
extern int      xsys_fchmod_ext468(int fd, uint32_t uid, uint32_t gid, int mode, void *xsec);
extern int      xsys_mkdir_ext468(const char *path, uint32_t uid, uint32_t gid, int mode, void *xsec);
extern int      xsys_pthread_sigmask468(int how, const uint32_t *set, uint32_t *oset);
extern int      xsys_lstat64_468(const char *path, void *ub);
extern int      xsys_stat64_ext468(const char *path, void *ub, void *xsec, uint32_t *xsec_sz);
extern int      xsys_lstat64_ext468(const char *path, void *ub, void *xsec, uint32_t *xsec_sz);
extern int      xsys_fstat64_ext468(int fd, void *ub, void *xsec, uint32_t *xsec_sz);
extern int      xsys_getauid468(uint32_t *out_auid);
extern int      xsys_setauid468(const uint32_t *in_auid);
extern int      xsys_lchown468(const char *path, uint32_t uid, uint32_t gid);
extern int      xsys_read_nc468(int fd, void *buf, uint32_t nbyte);
extern int      xsys_write_nc468(int fd, const void *buf, uint32_t nbyte);
extern int      xsys_open_nc468(const char *path, int flags, int mode);
extern int      xsys_close_nc468(int fd);
extern int      xsys_fcntl_nc468(int fd, int cmd, uint32_t arg);
extern int      xsys_fsync_nc468(int fd);
extern int      xsys_readv_nc468(int fd, const void *iov, uint32_t iovcnt);
extern int      xsys_writev_nc468(int fd, const void *iov, uint32_t iovcnt);
extern int      xsys_pread_nc468(int fd, void *buf, uint32_t nbyte, uint64_t off);
extern int      xsys_pwrite_nc468(int fd, const void *buf, uint32_t nbyte, uint64_t off);
extern int      xsys_semwait_sig_nc468(uint32_t csem, uint32_t msem, int timeout, int rel, uint64_t tv_sec, int32_t tv_nsec);
extern uint32_t xsys_audit_session_self468(void);
extern int      xsys_audit_session_join468(uint32_t port);
extern int      xsys_record_system_event468(uint32_t type, uint32_t subsys, const char *evt, const char *payload);
extern int      xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor468 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void kdbg_ext468_ctor(void) {
	g_ctor468 = xsys_step_order(2u);
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static int x_buf_contains(const uint8_t *buf, uint32_t len, const char *sub, uint32_t slen) {
	if (len < slen) return 0;
	for (uint32_t i = 0u; i + slen <= len; i++) {
		if (x_memeq(buf + i, sub, slen)) return 1;
	}
	return 0;
}

static inline void atomic_xor32(volatile uint32_t *p, uint32_t v) {
	uint32_t cur, st;
	__asm__ volatile(
		"1:\n\tldrex %0, [%2]\n\teor %0, %0, %3\n\tstrex %1, %0, [%2]\n\tcmp %1, #0\n\tbne 1b\n\tdmb ish"
		: "=&r"(cur), "=&r"(st) : "r"(p), "r"(v) : "memory", "cc");
}

static inline void atomic_or32(volatile uint32_t *p, uint32_t v) {
	uint32_t cur, st;
	__asm__ volatile(
		"1:\n\tldrex %0, [%2]\n\torr %0, %0, %3\n\tstrex %1, %0, [%2]\n\tcmp %1, #0\n\tbne 1b\n\tdmb ish"
		: "=&r"(cur), "=&r"(st) : "r"(p), "r"(v) : "memory", "cc");
}

static __attribute__((noinline)) uint32_t call_plug2(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

__attribute__((used, noinline))
static void wq_worker468(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	uint32_t val = fn ? call_plug2(fn, 0x4680u + slot, 0xe468u ^ (slot << 4)) : 0u;
	atomic_xor32(&g_plug_xor, val);
	atomic_or32(&g_done_mask, (1u << slot));
}

static int mig_rpc468(void *req, uint32_t req_sz, void *rep, uint32_t rep_sz, uint32_t rp, int32_t exp_id) {
	if (xsys_mach_msg_overwrite468(req, 3u /* SEND|RCV */, req_sz, rep_sz, rp, 0u, 0u, rep) != 0) return -1;
	const struct mig_hdr468 *h = (const struct mig_hdr468 *)rep;
	return (h->id == exp_id) ? 0 : -1;
}

/* MIG 3409: task_get_special_port */
static int mig_task_get_special468(uint32_t tk, uint32_t rp, int32_t which, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t which; } req;
	struct { struct mig_hdr468 h; uint32_t desc_cnt; struct port_desc468 pd; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3409;
	req.ndr[1] = 1u; req.which = which;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3509) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.desc_cnt != 1u || rep.pd.name == 0u) return -1;
	*out_port = rep.pd.name;
	return 0;
}

/* MIG 4800: mach_vm_allocate_external & MIG 4801: mach_vm_deallocate */
static int mig_vm_alloc_ext468(uint32_t target, uint32_t rp, uint32_t *inout_va, uint32_t sz, int32_t flags) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; uint32_t addr, size; int32_t flags; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint32_t addr; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 4800;
	req.ndr[1] = 1u; req.addr = *inout_va; req.size = sz; req.flags = flags;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 4900) != 0) return -1;
	if (rep.rc == 0) *inout_va = rep.addr;
	return (int)rep.rc;
}

static int mig_vm_dealloc468(uint32_t target, uint32_t rp, uint32_t va, uint32_t sz) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; uint32_t addr, size; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 4801;
	req.ndr[1] = 1u; req.addr = va; req.size = sz;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 4901) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3207: mach_port_get_refs */
static int mig_port_get_refs468(uint32_t target, uint32_t rp, uint32_t name, uint32_t right, uint32_t *out_refs) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; uint32_t name, right; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint32_t refs; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 3207;
	req.ndr[1] = 1u; req.name = name; req.right = right;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3307) != 0) return -1;
	if (rep.rc == 0) *out_refs = rep.refs;
	return (int)rep.rc;
}

/* MIG 3455: mach_task_is_self & MIG 3448: task_register_dyld_set_dyld_state */
static int mig_task_is_self468(uint32_t target, uint32_t rp, uint32_t *out_self) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint32_t is_self; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 3455;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3555) != 0) return -1;
	if (rep.rc == 0) *out_self = rep.is_self;
	return (int)rep.rc;
}

static int mig_task_set_dyld_state468(uint32_t target, uint32_t rp, uint8_t st) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; uint8_t st, pad[3]; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 3448;
	req.ndr[1] = 1u; req.st = st;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3548) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3609: thread_depress_abort_from_user & MIG 3610: thread_get_special_port_from_user */
static int mig_thread_depress_abort468(uint32_t th, uint32_t rp) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = th; req.h.local = rp; req.h.id = 3609;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3709) != 0) return -1;
	return (int)rep.rc;
}

static int mig_thread_get_special468(uint32_t th, uint32_t rp, int32_t which, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t which; } req;
	struct { struct mig_hdr468 h; uint32_t desc_cnt; struct port_desc468 pd; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = th; req.h.local = rp; req.h.id = 3610;
	req.ndr[1] = 1u; req.which = which;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3710) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.desc_cnt != 1u || rep.pd.name == 0u) return -1;
	*out_port = rep.pd.name;
	return 0;
}

/* MIG 3418: semaphore_create & MIG 3419: semaphore_destroy */
static int mig_sema_create468(uint32_t tk, uint32_t rp, int32_t policy, int32_t val, uint32_t *out_sem) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t policy, val; } req;
	struct { struct mig_hdr468 h; uint32_t desc_cnt; struct port_desc468 pd; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3418;
	req.ndr[1] = 1u; req.policy = policy; req.val = val;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3518) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.desc_cnt != 1u || rep.pd.name == 0u) return -1;
	*out_sem = rep.pd.name;
	return 0;
}

static int mig_sema_destroy468(uint32_t tk, uint32_t rp, uint32_t sem) {
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t desc_cnt; struct port_desc468 pd; } req;
	struct { struct mig_hdr468 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3419;
	req.desc_cnt = 1u; req.pd.name = sem; req.pd.disp = 19u /* COPY_SEND */;
	if (mig_rpc468(&req, sizeof(req), &rep, sizeof(rep), rp, 3519) != 0) return -1;
	return (int)rep.rc;
}

int main(int argc, char **argv) {
	if (g_ctor468 != 3u || xsys_step_order(3u) != 4u) return 0xd0;
	if (argc < 2 || !x_streq(argv[1], "--kdbgext-468")) return 0xd0;
	(void)xsys_proc_setthreadname("kdbg.ext.468");

	uint32_t tk = xsys_task_self();
	uint32_t th = xsys_thread_self();
	uint32_t rp = xsys_reply_port441();
	int self_pid = xsys_getpid();
	if (tk == 0u || th == 0u || rp == 0u || self_pid <= 1) return 0xd0;

	uint32_t tk_read = 0u;
	if (mig_task_get_special468(tk, rp, 6 /* TASK_READ_PORT */, &tk_read) != 0 || tk_read == 0u || tk_read == tk) {
		return 0xd0;
	}

	/* === Stage 1 (0x91..0x94): mach_msg_overwrite_trap (-32), pfz_exit (-58), _exclaves_ctl_trap (-88) & MIG 4800,4801,3207,3455,3448,3609,3610 === */
	uint32_t lb_port = 0u;
	#pragma pack(push, 4)
	struct { struct mig_hdr468 h; uint32_t magic, cookie; uint8_t tr[32]; } m_tx, m_rx;
	#pragma pack(pop)
	x_zero(&m_tx, sizeof(m_tx)); x_zero(&m_rx, sizeof(m_rx));
	if (xsys_port_alloc_trap466(tk, 1u /* RECEIVE */, &lb_port) != 0 || lb_port == 0u ||
	    xsys_port_insert_right_trap467(tk, lb_port, lb_port, 20u /* MAKE_SEND */) != 0) {
		return 0x91;
	}
	m_tx.h.bits = 19u /* COPY_SEND */; m_tx.h.size = 32u; m_tx.h.remote = lb_port; m_tx.h.id = 0x468a;
	m_tx.magic = 0x46801111u; m_tx.cookie = 0x46802222u;
	if (xsys_mach_msg_overwrite468(&m_tx, 3u /* SEND|RCV */, 32u, sizeof(m_rx), lb_port, 1000u, 0u, &m_rx) != 0 ||
	    m_tx.h.remote != lb_port || m_tx.magic != 0x46801111u /* send buffer untouched! */ ||
	    m_rx.h.id != 0x468a || m_rx.magic != 0x46801111u || m_rx.cookie != 0x46802222u ||
	    xsys_pfz_exit468() != 0 ||
	    xsys_exclaves_ctl_trap468(0u, 0u, 0u, 0u, 0u, 0u) != 46 /* KERN_NOT_SUPPORTED */) {
		return 0x91;
	}

	uint32_t rcv_refs = 0u, snd_refs1 = 0u, snd_refs3 = 0u;
	if (mig_port_get_refs468(tk, rp, lb_port, 1u /* RECEIVE */, &rcv_refs) != 0 || rcv_refs != 1u ||
	    mig_port_get_refs468(tk, rp, lb_port, 0u /* SEND */, &snd_refs1) != 0 || snd_refs1 != 1u ||
	    xsys_port_mod_refs_trap466(tk, lb_port, 0u /* SEND */, 2) != 0 ||
	    mig_port_get_refs468(tk, rp, lb_port, 0u /* SEND */, &snd_refs3) != 0 || snd_refs3 != 3u ||
	    xsys_port_mod_refs_trap466(tk, lb_port, 0u /* SEND */, -3) != 0 ||
	    xsys_port_mod_refs_trap466(tk, lb_port, 1u /* RECEIVE */, -1) != 0) {
		return 0x92;
	}

	uint32_t ext_va = 0u, bad_va = 0u;
	if (mig_vm_alloc_ext468(tk_read, rp, &bad_va, 8192u, 1 /* VM_FLAGS_ANYWHERE */) != 4 /* KERN_INVALID_ARGUMENT: IKOT_TASK_READ -> VM_MAP_NULL */ ||
	    mig_vm_alloc_ext468(tk, rp, &ext_va, 8192u, 1) != 0 || ext_va == 0u) {
		return 0x93;
	}
	*(volatile uint32_t *)ext_va = 0x4680aaaau;
	*(volatile uint32_t *)(ext_va + 4096u) = 0x4680bbbbu;
	if (*(volatile uint32_t *)ext_va != 0x4680aaaau ||
	    mig_vm_dealloc468(tk, rp, ext_va, 8192u) != 0) {
		return 0x93;
	}

	uint32_t is_self = 0u, th_insp = 0u, th_read = 0u;
	if (mig_task_is_self468(th, rp, &is_self) != 4 /* KERN_INVALID_ARGUMENT on non-task port */ ||
	    mig_task_is_self468(tk_read, rp, &is_self) != 0 || is_self != 1u ||
	    mig_task_is_self468(tk, rp, &is_self) != 0 || is_self != 1u ||
	    mig_task_set_dyld_state468(tk, rp, 1u) != 46 /* KERN_NOT_SUPPORTED */ ||
	    mig_thread_depress_abort468(th, rp) != 36 /* KERN_NOT_DEPRESSED */ ||
	    mig_thread_get_special468(th, rp, 2 /* THREAD_INSPECT_PORT */, &th_insp) != 0 || th_insp == 0u ||
	    mig_thread_get_special468(th, rp, 3 /* THREAD_READ_PORT */, &th_read) != 0 || th_read == 0u ||
	    th_insp == th || th_read == th) {
		return 0x94;
	}
	(void)xsys_mach_port_dealloc(tk, th_insp);
	(void)xsys_mach_port_dealloc(tk, th_read);
	(void)xsys_mach_port_dealloc(tk, tk_read);

	/* === Stage 2 (0xa1..0xa3): kdebug_typefilter (177), kdebug_trace_string (178), kdebug_trace64 (179), Audit Session (353,354,428,429) & record_system_event (552) === */
	uint32_t tf_va = 0u, tf_sz = 8192u;
	if (xsys_kdebug_typefilter468((uint32_t *)0, &tf_sz) != -22 /* -EINVAL */ ||
	    xsys_kdebug_typefilter468(&tf_va, (uint32_t *)0) != -22 /* -EINVAL */ ||
	    xsys_kdebug_typefilter468(&tf_va, &tf_sz) != 0 || tf_va == 0u) {
		return 0xa1;
	}
	volatile uint32_t tf_word0 = *(const volatile uint32_t *)tf_va + *(const volatile uint32_t *)(tf_va + 4096u);
	(void)tf_word0;
	int tf_ro_ok = (xsys_vm_protect_trap467(tk, tf_va, 4096u, 0, 3 /* READ|WRITE denied on RO entry */) != 0);
	(void)xsys_vm_deallocate(tk, tf_va, tf_sz);
	if (!tf_ro_ok) return 0xa1;

	uint64_t bad_sid = xsys_kdebug_trace_string468(0x07044680u /* KDBG_CLASS_KERNEL -> EPERM */, 0ull, "DENIED");
	uint64_t sid = xsys_kdebug_trace_string468(0x21044680u /* DBG_APPS | DBG_FUNC_NONE */, 0ull, "MSM8909_KDBG_STR468");
	if (bad_sid != ~0ull || sid == 0ull || sid == ~0ull ||
	    xsys_kdebug_trace64_468(0x07044680u, 1u, 0u, 2u, 0u, 3u, 4u) != -1 /* -EPERM */ ||
	    xsys_kdebug_trace64_468(0x21044681u /* START */, (uint32_t)sid, 0x468u, 0x11112222u, 0x3333u, 0x4444u, 0x5555u) != 0 ||
	    xsys_kdebug_trace64_468(0x21044682u /* END */, (uint32_t)sid, 0x468u, 0x66667777u, 0x8888u, 0x9999u, 0xaaaau) != 0 ||
	    xsys_kdebug_trace_string468(0x21044680u, sid, (const char *)0) != sid) {
		return 0xa2;
	}

	uint32_t auid_val = 468u;
	if (xsys_getauid468(&auid_val) != -78 /* -ENOSYS (!CONFIG_AUDIT on iOS embedded) */ ||
	    xsys_setauid468(&auid_val) != -78 ||
	    (int32_t)xsys_audit_session_self468() != -78 ||
	    xsys_audit_session_join468(tk) != -78 ||
	    xsys_record_system_event468(1u /* INFO */, 2u /* TEST */, "M468_KDBG_EXT", "entitled_cs_ok") != 0) {
		return 0xa3;
	}
	int asid = 468;

	/* === Stage 3 (0xb1..0xb2): Extended Security VFS (278,292,277,218,282,283,341,343,342,340,364) & getdirentries (196) === */
	(void)xsys_unlinkat446(-2, "/tmp/d468/sym.lnk", 0);
	(void)xsys_unlinkat446(-2, "/tmp/d468/dp468.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/d468/ext.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/d468", 0x0080 /* AT_REMOVEDIR */);

	int old_mask = xsys_umask_ext468(0022, (void *)0);
	if (old_mask < 0 ||
	    xsys_mkdir_ext468("/tmp/d468", 0xffffffffu /* KAUTH_UID_NONE */, 0xffffffffu /* KAUTH_GID_NONE */, 0755, (void *)0) != 0) {
		return 0xb1;
	}
	(void)xsys_umask_ext468(old_mask, (void *)0);

	int efd = xsys_open_ext468("/tmp/d468/ext.dat", 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0xffffffffu, 0xffffffffu, 0640, (void *)0);
	int dfd = xsys_open("/tmp/d468", 0u, 0u);
	if (efd < 0 || dfd < 0 ||
	    xsys_write_nc468(efd, "EXT468_OK!", 10u) != 10 ||
	    xsys_fchmod_ext468(efd, 0xffffffffu, 0xffffffffu, 0750, (void *)0) != 0 ||
	    xsys_openat_dprot468(dfd, "bad.dat", 0x0602, 4, 0x0004 /* O_DP_AUTHENTICATE */, 0644, -1) != -22 /* -EINVAL */) {
		if (efd >= 0) xsys_close(efd);
		if (dfd >= 0) xsys_close(dfd);
		return 0xb1;
	}
	int dpfd = xsys_openat_dprot468(dfd, "dp468.dat", 0x0602, 0 /* PROTECTION_CLASS_DEFAULT */, 0, 0644, -1);
	if (dpfd < 0 ||
	    xsys_write_nc468(dpfd, "DP468_HELLO!", 12u) != 12 ||
	    xsys_chmod_ext468("/tmp/d468/dp468.dat", 0xffffffffu, 0xffffffffu, 0754, (void *)0) != 0 ||
	    xsys_symlinkat446("dp468.dat", dfd, "sym.lnk") != 0 ||
	    xsys_lchown468("/tmp/d468/sym.lnk", 501u, 501u) != 0) {
		if (dpfd >= 0) xsys_close(dpfd);
		xsys_close(efd);
		xsys_close(dfd);
		return 0xb1;
	}

	struct user32_stat64_468 st_f, st_lnk1, st_lnk2, st_follow;
	x_zero(&st_f, sizeof(st_f)); x_zero(&st_lnk1, sizeof(st_lnk1));
	x_zero(&st_lnk2, sizeof(st_lnk2)); x_zero(&st_follow, sizeof(st_follow));
	uint32_t xsz0 = 0u, xsz1 = 0u, xsz2 = 0u;
	uint8_t dbuf[512];
	x_zero(dbuf, sizeof(dbuf));
	int32_t dbase = 0;
	int dbytes = xsys_getdirentries468(dfd, dbuf, sizeof(dbuf), &dbase);
	int vfs_ok = (xsys_fstat64_ext468(efd, &st_f, (void *)0, &xsz0) == 0 &&
	              st_f.st_size == 10ll && (st_f.st_mode & 0777u) == 0750u &&
	              xsys_lstat64_468("/tmp/d468/sym.lnk", &st_lnk1) == 0 &&
	              xsys_lstat64_ext468("/tmp/d468/sym.lnk", &st_lnk2, (void *)0, &xsz1) == 0 &&
	              (st_lnk1.st_mode & 0170000u) == 0120000u /* S_IFLNK */ &&
	              st_lnk1.st_uid == 501u && st_lnk2.st_uid == 501u &&
	              xsys_stat64_ext468("/tmp/d468/sym.lnk", &st_follow, (void *)0, &xsz2) == 0 &&
	              (st_follow.st_mode & 0170000u) == 0100000u /* S_IFREG */ &&
	              st_follow.st_size == 12ll && (st_follow.st_mode & 0777u) == 0754u &&
	              dbytes > 16 &&
	              x_buf_contains(dbuf, (uint32_t)dbytes, "ext.dat", 7u) &&
	              x_buf_contains(dbuf, (uint32_t)dbytes, "dp468.dat", 9u));
	xsys_close(dpfd);
	xsys_close(efd);
	xsys_close(dfd);
	(void)xsys_unlinkat446(-2, "/tmp/d468/sym.lnk", 0);
	(void)xsys_unlinkat446(-2, "/tmp/d468/dp468.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/d468/ext.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/d468", 0x0080 /* AT_REMOVEDIR */);
	if (!vfs_ok) return 0xb2;

	/* === Stage 4 (0xc1..0xc2): Non-Cancelable I/O (396..399,406,408,411,412,414,415) + __pthread_sigmask (329) + __semwait_signal_nocancel (423) === */
	(void)xsys_unlinkat446(-2, "/tmp/nc468.dat", 0);
	int nfd = xsys_open_nc468("/tmp/nc468.dat", 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 0644);
	if (nfd < 0) return 0xc1;
	struct iovec32_468 wv[2] = { { (uint32_t)"NOCAN_", 6u }, { (uint32_t)"IO468!", 6u } };
	char ncbuf[16], rv1[8], rv2[8], tail2[4];
	x_zero(ncbuf, sizeof(ncbuf)); x_zero(rv1, sizeof(rv1)); x_zero(rv2, sizeof(rv2)); x_zero(tail2, sizeof(tail2));
	struct iovec32_468 rv[2] = { { (uint32_t)rv1, 6u }, { (uint32_t)rv2, 4u } };
	int fl = xsys_fcntl_nc468(nfd, 3 /* F_GETFL */, 0u);
	int nc_ok = (fl >= 0 && (fl & 3) == 2 /* O_RDWR */ &&
	             xsys_writev_nc468(nfd, wv, 2u) == 12 &&
	             xsys_pwrite_nc468(nfd, "468OK!", 6u, 6ull) == 6 &&
	             xsys_fsync_nc468(nfd) == 0 &&
	             xsys_pread_nc468(nfd, ncbuf, 12u, 0ull) == 12 &&
	             x_memeq(ncbuf, "NOCAN_468OK!", 12u) &&
	             xsys_lseek467(nfd, 0ll, 0 /* SEEK_SET */) == 0ll &&
	             xsys_readv_nc468(nfd, rv, 2u) == 10 &&
	             x_memeq(rv1, "NOCAN_", 6u) && x_memeq(rv2, "468O", 4u) &&
	             xsys_read_nc468(nfd, tail2, 2u) == 2 &&
	             x_memeq(tail2, "K!", 2u));
	(void)xsys_close_nc468(nfd);
	(void)xsys_unlinkat446(-2, "/tmp/nc468.dat", 0);
	if (!nc_ok) return 0xc1;

	uint32_t sig_usr1 = (1u << (30 - 1)) /* SIGUSR1 = 30 */, old_sig = 0u, cur_sig = 0u;
	if (xsys_pthread_sigmask468(1 /* SIG_BLOCK */, &sig_usr1, &old_sig) != 0 ||
	    xsys_pthread_sigmask468(0, (const uint32_t *)0, &cur_sig) != 0 ||
	    (cur_sig & sig_usr1) == 0u ||
	    xsys_pthread_sigmask468(3 /* SIG_SETMASK */, &old_sig, (uint32_t *)0) != 0) {
		return 0xc2;
	}

	uint32_t sem_c = 0u, sem_m = 0u;
	if (mig_sema_create468(tk, rp, 0 /* SYNC_POLICY_FIFO */, 0, &sem_c) != 0 ||
	    mig_sema_create468(tk, rp, 0, 0, &sem_m) != 0) {
		return 0xc2;
	}
	int sw_to = xsys_semwait_sig_nc468(sem_c, 0u, 1 /* timeout */, 1 /* relative */, 0ull, 2000000 /* 2 ms */);
	(void)xsys_sem_signal459(sem_c);
	int sw_ok1 = xsys_semwait_sig_nc468(sem_c, sem_m, 1, 1, 1ull, 0);
	int sw_ok2 = xsys_semwait_sig_nc468(sem_m, 0u, 1, 1, 1ull, 0);
	(void)mig_sema_destroy468(tk, rp, sem_c);
	(void)mig_sema_destroy468(tk, rp, sem_m);
	(void)xsys_mach_port_dealloc(tk, sem_c);
	(void)xsys_mach_port_dealloc(tk, sem_m);
	if (sw_to != -60 /* -ETIMEDOUT */ || sw_ok1 != 0 || sw_ok2 != 0) return 0xc2;

	int32_t is_ch = 0;
	int cpid = xsys_fork_pair453(&is_ch);
	if (is_ch) {
		uint32_t cauid = 0u;
		int ok = (xsys_getauid468(&cauid) == -78 && xsys_pfz_exit468() == 0);
		xsys_exit453(ok ? 0x5a : 0x5b);
	}
	int wst = 0;
	if (cpid <= 0 || xsys_wait4_nocancel467(cpid, &wst, 0, (void *)0) != cpid || ((wst >> 8) & 0xff) != 0x5a) {
		return 0xc2;
	}

	/* === Stage 5 (0xd8..0xdd): 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Solar-Lime Band 296..316 (0xafe0) + XPC1 "KE468" === */
	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0xd8;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0xd8;
	g_plug_fn = pfn;
	g_plug_xor = 0u;
	g_done_mask = 0u;

	if (xsys_dispatch_wq_init() != 0) return 0xd8;
	uint32_t prev_wq = xsys_wq_done_count();
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker468, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(296u, 316u, 0xafe0u /* Solar-Lime */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4680beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1;
		uint16_t sp_pad2;
		uint8_t sp_disp, sp_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} rpc_rx;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rpc_tx;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t tr[64];
	} ack_rx;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4681;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4682 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0xdb;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "KDBGEXT_468", 11u)) {
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xdc;
	struct cf_kv468 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "asid";      kvs[0].vtype = 1u; kvs[0].u64_val = (uint64_t)(uint32_t)asid;
	kvs[1].key = "dirent_b";  kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)(uint32_t)dbytes;
	kvs[2].key = "kstr_id";   kvs[2].vtype = 1u; kvs[2].u64_val = sid;
	kvs[3].key = "status";    kvs[3].vtype = 2u; kvs[3].ptr_val = "KE468"; kvs[3].ptr_len = 5u;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4683;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = rep_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u;
	rpc_tx.ool_type = 1u;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)bp_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4684) return 0xdd;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	return 0x91;
}
