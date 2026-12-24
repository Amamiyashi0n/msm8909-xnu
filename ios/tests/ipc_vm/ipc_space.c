/*
 * Milestone #467: userland/apps/ipc_space.c (/tmp/ipc_space467, armv7k MH_PIE, 0 blx, exit 0x90)
 * 1. Mach Fast VM Alloc/Protect/Dealloc Traps (-10,-14,-12), Port Insert-Right (-21), swtch (-60),
 *    debug_control_port_for_pid (-96), Dyld Notify Fast Trap (-13) & Port Namespace MIG:
 *    mach_port_allocate_name (3203), mach_port_allocate_qos (3219), mach_port_space_info_from_user (3223 OOL),
 *    mach_port_kobject_from_user (3230), mach_port_guard_with_flags (3237),
 *    task_dyld_process_info_notify_register (3456) & task_dyld_process_info_notify_deregister (3459)
 * 2. Mach VM Page Disposition/Dirty Introspection, ARMv7 pmap Cache Sync, Scatter Read-List & Task Footprint:
 *    mach_vm_page_info (4819 VM_PAGE_INFO_BASIC=1), mach_vm_machine_attribute (4812 MATTR_CACHE vs MATTR_MIGRATE),
 *    mach_vm_read_list (4805 2-range vm_map_copyout), task_set_phys_footprint_limit (3435),
 *    & task_swap_mach_voucher (3441 -> KERN_NOT_SUPPORTED=46)
 * 3. BSD VFS Mount-Table Introspection, 64-Bit stat64/fstat64/fstatat, Scatter-Gather & 64-Bit Positional I/O:
 *    getfsstat (18), statfs (157), fstatfs (158), writev (121), readv (120), dup (41),
 *    pwrite (154 munge_wwwl), pread (153 munge_wwwl), lseek (199 munge_wlw 64-bit off_t),
 *    fchmod (124), access (33), stat64 (338), fstat64 (339), & fstatat64 (470)
 * 4. BSD 64-Bit Thread Self-ID & CPU Runtime + Non-Cancelable Child Reap:
 *    thread_selfid (372), thread_selfusage (482), & fork() + wait4_nocancel (400, child EXIT:00000059)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric-Cyan Band 292..314 (0x05ff) + XPC1 "IS467"
 */
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef signed short       int16_t;
typedef unsigned int       uint32_t;
typedef int                int32_t;
typedef unsigned long long uint64_t;
typedef long long          int64_t;
typedef unsigned long      size_t;

/* Natural ARM AAPCS 8-byte alignment for user32_stat64 (matches bsd/sys/stat.h:341) */
struct user32_stat64_467 {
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
struct mig_hdr467 {
	uint32_t bits, size, remote, local, voucher;
	int32_t  id;
};

struct port_desc467 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t  disp, type;
};

struct ool_desc467 {
	uint32_t addr, size;
	uint8_t  dealloc, copy, pad1, type;
};

struct port_status467 {
	uint32_t mps_pset, mps_seqno, mps_mscount, mps_qlimit, mps_msgcount;
	uint32_t mps_sorights, mps_srights, mps_pdrequest, mps_nsrequest, mps_flags;
};

struct ipc_info_space467 {
	uint32_t iis_genno_mask, iis_table_size, iis_table_next;
	uint32_t iis_tree_size, iis_tree_small, iis_tree_hash;
};

struct ipc_info_name467 {
	uint32_t iin_name;
	int32_t  iin_collision;
	uint32_t iin_type;
	uint32_t iin_urefs;
	uint32_t iin_object;
	uint32_t iin_next;
	uint32_t iin_hash;
};

struct vm_read_entry467 {
	uint32_t address;
	uint32_t size;
};

struct vm_page_basic467 {
	int32_t  disposition;
	int32_t  ref_count;
	uint64_t object_id;
	uint64_t offset;
	int32_t  depth;
	int32_t  pad;
};

struct iovec32_467 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct user32_statfs467 {
	int16_t  f_otype;
	int16_t  f_oflags;
	int32_t  f_bsize;
	int32_t  f_iosize;
	int32_t  f_blocks;
	int32_t  f_bfree;
	int32_t  f_bavail;
	int32_t  f_files;
	int32_t  f_ffree;
	int32_t  f_fsid[2];
	uint32_t f_owner;
	int16_t  f_reserved1;
	int16_t  f_type;
	int32_t  f_flags;
	int32_t  f_reserved2[2];
	char     f_fstypename[15];
	char     f_mntonname[90];
	char     f_mntfromname[90];
	char     f_reserved3;
	int32_t  f_reserved4[4];
};

struct user32_rusage467 {
	uint32_t words[18];
};

struct cf_kv467 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

struct vm_read_list_req467 {
	struct mig_hdr467 h;
	uint32_t ndr[2];
	struct vm_read_entry467 list[256];
	uint32_t count;
};

struct vm_read_list_rep467 {
	struct mig_hdr467 h;
	uint32_t ndr[2];
	int32_t  rc;
	struct vm_read_entry467 list[256];
	uint8_t  tr[32];
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern uint32_t xsys_host_self(void);
extern uint32_t xsys_reply_port441(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_close(int fd);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_fork_pair453(int32_t *is_child);
extern void xsys_exit453(int code);
extern int xsys_voucher_create_raw464(uint32_t host, const void *recipes, uint32_t rsz, uint32_t *out_vport);
extern int xsys_port_alloc_trap466(uint32_t target, uint32_t right, uint32_t *out_name);
extern int xsys_port_mod_refs_trap466(uint32_t target, uint32_t name, uint32_t right, int32_t delta);
extern int xsys_port_get_attr_trap466(uint32_t target, uint32_t name, int flavor, void *info, uint32_t *inout_cnt);
extern int xsys_port_unguard_trap466(uint32_t target, uint32_t name, uint64_t guard);
extern int xsys_seteuid466(uint32_t euid);

extern int xsys_vm_alloc_trap467(uint32_t target, uint32_t *inout_addr, uint32_t size, int flags);
extern int xsys_vm_dealloc_trap467(uint32_t target, uint32_t addr, uint32_t size);
extern int xsys_dyld_notify_get_trap467(uint32_t *names_buf, uint32_t *inout_cnt);
extern int xsys_vm_protect_trap467(uint32_t target, uint32_t addr, uint32_t size, int set_max, int new_prot);
extern int xsys_port_insert_right_trap467(uint32_t target, uint32_t name, uint32_t poly, uint32_t poly_type);
extern int xsys_swtch_trap467(void);
extern int xsys_dbg_ctl_port_for_pid467(uint32_t target_tport, int pid, uint32_t *out_port);
extern int xsys_getfsstat467(void *buf, int bufsz, int flags);
extern int xsys_access467(const char *path, int flags);
extern int xsys_dup467(int fd);
extern int xsys_readv467(int fd, const void *iov, uint32_t iovcnt);
extern int xsys_writev467(int fd, const void *iov, uint32_t iovcnt);
extern int xsys_fchmod467(int fd, int mode);
extern int xsys_pread467(int fd, void *buf, uint32_t nbyte, uint64_t off);
extern int xsys_pwrite467(int fd, const void *buf, uint32_t nbyte, uint64_t off);
extern int xsys_statfs467(const char *path, void *buf);
extern int xsys_fstatfs467(int fd, void *buf);
extern int64_t xsys_lseek467(int fd, int64_t off, int whence);
extern int xsys_stat64_467(const char *path, void *ub);
extern int xsys_fstat64_467(int fd, void *ub);
extern uint64_t xsys_thread_selfid467(void);
extern int xsys_wait4_nocancel467(int pid, int *status, int opts, void *rusage);
extern int xsys_fstatat467(int dfd, const char *path, void *ub, int flag);
extern uint64_t xsys_thread_selfusage467(void);

static volatile uint32_t g_ctor467 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;
static struct vm_read_list_req467 g_rl_req;
static struct vm_read_list_rep467 g_rl_rep;
static struct user32_statfs467 g_mnts[8];

__attribute__((constructor, used))
static void ipcspace467_ctor(void) {
	g_ctor467 = xsys_step_order(2u) + 0x46700000u;
}

void *memset(void *dst, int c, size_t n) {
	uint8_t *p = (uint8_t *)dst;
	for (size_t i = 0; i < n; i++) p[i] = (uint8_t)c;
	return dst;
}

void *memcpy(void *dst, const void *src, size_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (size_t i = 0; i < n; i++) d[i] = s[i];
	return dst;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) {
		if (pa[i] != pb[i]) return 0;
	}
	return 1;
}

static void x_atomic_or(volatile uint32_t *p, uint32_t v) {
	uint32_t old, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"orr %0, %0, %3\n\t"
		"strex %1, %0, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(old), "=&r"(st)
		: "r"(p), "r"(v)
		: "cc", "memory"
	);
}

static void x_atomic_xor(volatile uint32_t *p, uint32_t v) {
	uint32_t old, st;
	__asm__ volatile(
		"1:\n\t"
		"ldrex %0, [%2]\n\t"
		"eor %0, %0, %3\n\t"
		"strex %1, %0, [%2]\n\t"
		"cmp %1, #0\n\t"
		"bne 1b\n\t"
		"dmb ish\n\t"
		: "=&r"(old), "=&r"(st)
		: "r"(p), "r"(v)
		: "cc", "memory"
	);
}

static uint32_t call_plug_pure_arm(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r3 __asm__("r3") = fn;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"bx %2\n\t"
		: "+r"(r0), "+r"(r1)
		: "r"(r3)
		: "r2", "r12", "lr", "cc", "memory"
	);
	return r0;
}

static void wq_worker467(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (fn != 0u) {
		uint32_t a = 0x4670u + slot;
		uint32_t b = 0xe467u ^ (slot << 4);
		uint32_t r = call_plug_pure_arm(fn, a, b);
		x_atomic_xor(&g_plug_xor, r);
	}
	x_atomic_or(&g_done_mask, 1u << (slot & 3u));
}

static int mig_rpc467(void *req, uint32_t req_sz, void *rep, uint32_t rep_sz, uint32_t rp, int32_t want_id) {
	if (xsys_mach_msg(req, 1u, req_sz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rep_sz, rp, 4000u) != 0) return -2;
	const struct mig_hdr467 *rh = (const struct mig_hdr467 *)rep;
	if (rh->id != want_id) return -3;
	return 0;
}

/* MIG 3409: task_get_special_port */
static int mig_task_get_special467(uint32_t tk, uint32_t rp, int32_t which, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t which; } req;
	struct { struct mig_hdr467 h; uint32_t body_cnt; struct port_desc467 p; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3409;
	req.ndr[1] = 1u; req.which = which;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3509) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.p.name == 0u) return -2;
	*out_port = rep.p.name;
	return 0;
}

/* MIG 3203: mach_port_allocate_name */
static int mig_port_alloc_name467(uint32_t tk, uint32_t rp, uint32_t right, uint32_t name) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t right, name; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3203;
	req.ndr[1] = 1u; req.right = right; req.name = name;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3303) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3219: mach_port_allocate_qos */
static int mig_port_alloc_qos467(uint32_t tk, uint32_t rp, uint32_t right, uint32_t qflags, uint32_t qlen, uint32_t *out_name) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t right, qflags, qlen; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint32_t qflags, qlen, name; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3219;
	req.ndr[1] = 1u; req.right = right; req.qflags = qflags; req.qlen = qlen;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3319) != 0) return -1;
	if (rep.rc == 0 && out_name) *out_name = rep.name;
	return (int)rep.rc;
}

/* MIG 3237: mach_port_guard_with_flags */
static int mig_port_guard_flags467(uint32_t tk, uint32_t rp, uint32_t name, uint64_t guard, uint64_t flags) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t name; uint64_t guard, flags; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3237;
	req.ndr[1] = 1u; req.name = name; req.guard = guard; req.flags = flags;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3337) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3223: mach_port_space_info_from_user (via TASK_READ_PORT!) */
static int mig_port_space_info467(uint32_t target, uint32_t rp, uint32_t want_name, uint32_t *out_tbl_sz, int *out_found) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; } req;
	struct {
		struct mig_hdr467 h;
		uint32_t body_cnt;
		struct ool_desc467 tbl_ool;
		struct ool_desc467 tree_ool;
		uint32_t ndr[2];
		struct ipc_info_space467 sp;
		uint32_t tbl_cnt;
		uint32_t tree_cnt;
		uint8_t tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 3223;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3323) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 2u || rep.tbl_ool.addr == 0u ||
	    rep.sp.iis_table_size < 16u || rep.tbl_cnt != rep.sp.iis_table_size) {
		return -2;
	}
	int found = 0;
	const struct ipc_info_name467 *arr = (const struct ipc_info_name467 *)rep.tbl_ool.addr;
	for (uint32_t i = 0u; i < rep.tbl_cnt; i++) {
		if (arr[i].iin_name == want_name && (arr[i].iin_type & 0x00020000u /* MACH_PORT_TYPE_RECEIVE */) != 0u) {
			found = 1;
			break;
		}
	}
	uint32_t dealloc_sz = (rep.tbl_ool.size + 4095u) & ~4095u;
	if (dealloc_sz > 0u) (void)xsys_vm_dealloc_trap467(xsys_task_self(), rep.tbl_ool.addr, dealloc_sz);
	if (rep.tree_ool.addr != 0u && rep.tree_ool.size > 0u) {
		(void)xsys_vm_dealloc_trap467(xsys_task_self(), rep.tree_ool.addr, (rep.tree_ool.size + 4095u) & ~4095u);
	}
	*out_tbl_sz = rep.tbl_cnt;
	*out_found = found;
	return 0;
}

/* MIG 3230: mach_port_kobject_from_user (via TASK_READ_PORT!) */
static int mig_port_kobject467(uint32_t target, uint32_t rp, uint32_t name, uint32_t *out_type) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t name; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint32_t otype; uint64_t oaddr; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = 3230;
	req.ndr[1] = 1u; req.name = name;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3330) != 0) return -1;
	if (rep.rc == 0 && out_type) *out_type = rep.otype;
	return (int)rep.rc;
}

/* MIG 3456: task_dyld_process_info_notify_register */
static int mig_dyld_notify_reg467(uint32_t tk, uint32_t rp, uint32_t nport) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t body_cnt; struct port_desc467 np; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3456;
	req.body_cnt = 1u; req.np.name = nport; req.np.disp = 19u /* COPY_SEND */; req.np.type = 0u;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3556) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3459: task_dyld_process_info_notify_deregister */
static int mig_dyld_notify_dereg467(uint32_t tk, uint32_t rp, uint32_t nport) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t nport; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3459;
	req.ndr[1] = 1u; req.nport = nport;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3559) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 4819: mach_vm_page_info (VM_PAGE_INFO_BASIC = 1, 8 ints = 32 B) */
static int mig_vm_page_info467(uint32_t tk, uint32_t rp, uint32_t va, struct vm_page_basic467 *out_pi) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t addr; int32_t flavor; uint32_t cnt; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; int32_t info[32]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 4819;
	req.ndr[1] = 1u; req.addr = va; req.flavor = 1 /* VM_PAGE_INFO_BASIC */; req.cnt = 8u;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 4919) != 0 || rep.rc != 0 || rep.cnt < 8u) return -1;
	memcpy(out_pi, rep.info, sizeof(*out_pi));
	return 0;
}

/* MIG 4812: mach_vm_machine_attribute */
static int mig_vm_mattr467(uint32_t tk, uint32_t rp, uint32_t va, uint32_t sz, uint32_t attr, int32_t val) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; uint32_t addr, size; uint32_t attr; int32_t val; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; int32_t val; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 4812;
	req.ndr[1] = 1u; req.addr = va; req.size = sz; req.attr = attr; req.val = val;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 4912) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3435: task_set_phys_footprint_limit */
static int mig_task_footprint_lim467(uint32_t tk, uint32_t rp, int32_t new_mb, int32_t *out_old_mb) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t new_mb; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc, old_mb; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3435;
	req.ndr[1] = 1u; req.new_mb = new_mb;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3535) != 0) return -1;
	if (rep.rc == 0 && out_old_mb) *out_old_mb = rep.old_mb;
	return (int)rep.rc;
}

/* MIG 3441: task_swap_mach_voucher (-> KERN_NOT_SUPPORTED = 46) */
static int mig_task_swap_vch467(uint32_t tk, uint32_t rp, uint32_t vport) {
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t body_cnt; struct port_desc467 nv; struct port_desc467 ov; } req;
	struct { struct mig_hdr467 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3441;
	req.body_cnt = 2u;
	req.nv.name = vport; req.nv.disp = 19u /* COPY_SEND */;
	req.ov.name = vport; req.ov.disp = 19u /* COPY_SEND */;
	if (mig_rpc467(&req, sizeof(req), &rep, sizeof(rep), rp, 3541) != 0) return -1;
	return (int)rep.rc;
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if ((g_ctor467 & 0xffff0000u) != 0x46700000u) return 0xd0;
	uint32_t tk = xsys_task_self();
	uint32_t th = xsys_thread_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	int self_pid = xsys_getpid();
	if (tk == 0u || th == 0u || hs == 0u || rp == 0u || self_pid <= 1) return 0xd0;

	uint32_t tk_read = 0u;
	if (mig_task_get_special467(tk, rp, 6 /* TASK_READ_PORT */, &tk_read) != 0 || tk_read == 0u || tk_read == tk) {
		return 0xd0;
	}

	/* === Stage 1 (0x91..0x96): Fast Traps (-10,-12,-13,-14,-21,-60,-96) & Port Namespace/Dyld Notify MIG (3203,3219,3223,3230,3237,3456,3459) === */
	uint32_t va = 0u, bad_va = 0u;
	if (xsys_vm_alloc_trap467(tk_read, &bad_va, 8192u, 1 /* VM_FLAGS_ANYWHERE */) != 0x10000003 /* MACH_SEND_INVALID_DEST */ ||
	    xsys_vm_alloc_trap467(tk, &va, 8192u, 1) != 0 || va == 0u) {
		return 0x91;
	}
	*(volatile uint32_t *)va = 0x46701111u;
	*(volatile uint32_t *)(va + 4096u) = 0x46702222u;
	if (xsys_vm_protect_trap467(tk_read, va, 4096u, 0, 1 /* VM_PROT_READ */) != 0x10000003 ||
	    xsys_vm_protect_trap467(tk, va, 4096u, 0, 1 /* VM_PROT_READ */) != 0 ||
	    *(volatile uint32_t *)va != 0x46701111u ||
	    xsys_vm_protect_trap467(tk, va, 4096u, 0, 3 /* VM_PROT_READ|WRITE */) != 0) {
		return 0x91;
	}
	*(volatile uint32_t *)va = 0x4670aaaau;

	const uint32_t exp_rcv = 0x46703u, exp_col = 0x46707u, exp_so = 0x46803u;
	#pragma pack(push, 4)
	struct { struct mig_hdr467 h; uint32_t tag; uint8_t tr[32]; } m_tx, m_so_notif, m_rx;
	#pragma pack(pop)
	x_zero(&m_tx, sizeof(m_tx)); x_zero(&m_so_notif, sizeof(m_so_notif)); x_zero(&m_rx, sizeof(m_rx));
	m_tx.h.bits = 18u /* MOVE_SEND_ONCE */; m_tx.h.size = 28u; m_tx.h.remote = exp_so; m_tx.h.id = 0x467a; m_tx.tag = 0x46708888u;
	if (mig_port_alloc_name467(tk, rp, 1u /* RECEIVE */, exp_rcv) != 0 ||
	    mig_port_alloc_name467(tk, rp, 1u /* duplicate */, exp_rcv) != 13 /* KERN_NAME_EXISTS */ ||
	    xsys_port_insert_right_trap467(tk, exp_col, exp_rcv, 21u /* MAKE_SEND_ONCE */) != 5 /* KERN_FAILURE: slot 0x467 gen collision -> unwinds MAKE_SEND_ONCE -> MACH_NOTIFY_SEND_ONCE (71) */ ||
	    xsys_mach_msg(&m_so_notif, 0x102u, 0u, sizeof(m_so_notif), exp_rcv, 1000u) != 0 ||
	    m_so_notif.h.id != 71 /* MACH_NOTIFY_SEND_ONCE */ ||
	    xsys_port_insert_right_trap467(tk, exp_so, exp_rcv, 21u /* MAKE_SEND_ONCE */) != 0 ||
	    xsys_mach_msg(&m_tx, 1u, 28u, 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&m_rx, 0x102u, 0u, sizeof(m_rx), exp_rcv, 1000u) != 0 ||
	    m_rx.h.id != 0x467a || m_rx.tag != 0x46708888u) {
		return 0x92;
	}

	uint32_t qport = 0u, st_cnt = 10u;
	struct port_status467 qst;
	x_zero(&qst, sizeof(qst));
	if (mig_port_alloc_qos467(tk, rp, 1u /* RECEIVE */, 1u /* name=1 invalid */, 0u, &qport) != 4 /* KERN_INVALID_ARGUMENT */ ||
	    mig_port_alloc_qos467(tk, rp, 1u /* RECEIVE */, 0u, 0u, &qport) != 0 || qport == 0u ||
	    mig_port_guard_flags467(tk, rp, qport, 0x4670cafeull, 0ull) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, qport, 2 /* RECEIVE_STATUS */, &qst, &st_cnt) != 0 ||
	    (qst.mps_flags & 0x02u /* GUARDED */) != 0x02u ||
	    xsys_port_unguard_trap466(tk, qport, 0x4670cafeull) != 0 ||
	    xsys_port_mod_refs_trap466(tk, qport, 1u /* RECEIVE */, -1) != 0) {
		return 0x93;
	}

	uint32_t ipc_slots = 0u;
	int found_exp = 0;
	if (mig_port_space_info467(tk_read, rp, exp_rcv, &ipc_slots, &found_exp) != 0 ||
	    ipc_slots < 16u || !found_exp) {
		return 0x94;
	}

	uint32_t kt_task = 99u, kt_thr = 99u, kt_usr = 99u;
	if (mig_port_kobject467(tk_read, rp, tk, &kt_task) != 0 || kt_task != 2u /* IKOT_TASK_CONTROL */ ||
	    mig_port_kobject467(tk_read, rp, th, &kt_thr) != 0 || kt_thr != 1u /* IKOT_THREAD_CONTROL */ ||
	    mig_port_kobject467(tk_read, rp, exp_rcv, &kt_usr) != 0 || kt_usr != 0u /* IKOT_NONE */ ||
	    xsys_port_mod_refs_trap466(tk, exp_rcv, 1u /* RECEIVE */, -1) != 0) {
		return 0x95;
	}

	uint32_t dn_port = 0u, nbuf[8], ncnt0 = 8u, ncnt1 = 8u, ncnt2 = 8u, dbg_out = 0xdeadbeefu;
	x_zero(nbuf, sizeof(nbuf));
	if (xsys_port_alloc_trap466(tk, 1u /* RECEIVE */, &dn_port) != 0 || dn_port == 0u ||
	    xsys_port_insert_right_trap467(tk, dn_port, dn_port, 20u /* MAKE_SEND */) != 0 ||
	    xsys_dyld_notify_get_trap467(nbuf, &ncnt0) != 0 || ncnt0 != 0u ||
	    mig_dyld_notify_reg467(tk, rp, dn_port) != 0 ||
	    mig_dyld_notify_reg467(tk, rp, dn_port) != 21 /* KERN_RIGHT_EXISTS */ ||
	    xsys_dyld_notify_get_trap467(nbuf, &ncnt1) != 0 || ncnt1 != 1u || nbuf[0] == 0u) {
		return 0x96;
	}
	x_zero(&m_tx, sizeof(m_tx)); x_zero(&m_rx, sizeof(m_rx));
	m_tx.h.bits = 19u /* COPY_SEND */; m_tx.h.size = 28u; m_tx.h.remote = nbuf[0]; m_tx.h.id = 0x467b; m_tx.tag = 0x46709999u;
	int dn_ok = (xsys_mach_msg(&m_tx, 1u, 28u, 0u, 0u, 0u) == 0 &&
	             xsys_mach_msg(&m_rx, 0x102u, 0u, sizeof(m_rx), dn_port, 1000u) == 0 &&
	             m_rx.h.id == 0x467b && m_rx.tag == 0x46709999u &&
	             mig_dyld_notify_dereg467(tk, rp, dn_port) == 0 &&
	             xsys_dyld_notify_get_trap467(nbuf, &ncnt2) == 0 && ncnt2 == 0u);
	(void)xsys_mach_port_dealloc(tk, nbuf[0]);
	(void)xsys_mach_port_dealloc(tk, dn_port);
	(void)xsys_port_mod_refs_trap466(tk, dn_port, 1u, -1);
	(void)xsys_swtch_trap467();
	if (!dn_ok || xsys_dbg_ctl_port_for_pid467(tk, 0, &dbg_out) != 5 /* KERN_FAILURE */ || dbg_out != 0u) {
		return 0x96;
	}

	/* === Stage 2 (0xa1..0xa4): mach_vm_page_info (4819), mach_vm_machine_attribute (4812), mach_vm_read_list (4805), & Footprint/SwapVoucher (3435,3441) === */
	uint32_t uz_va = 0u;
	struct vm_page_basic467 pi_un, pi_rw;
	x_zero(&pi_un, sizeof(pi_un)); x_zero(&pi_rw, sizeof(pi_rw));
	if (xsys_vm_alloc_trap467(tk, &uz_va, 4096u, 1) != 0 || uz_va == 0u ||
	    mig_vm_page_info467(tk, rp, uz_va, &pi_un) != 0 || (pi_un.disposition & 1 /* PRESENT */) != 0 ||
	    mig_vm_page_info467(tk, rp, va, &pi_rw) != 0 ||
	    (pi_rw.disposition & 1 /* PRESENT */) == 0 || (pi_rw.disposition & 8 /* VM_PAGE_QUERY_PAGE_DIRTY */) == 0 || pi_rw.ref_count < 1 ||
	    xsys_vm_dealloc_trap467(tk, uz_va, 4096u) != 0) {
		return 0xa1;
	}

	if (mig_vm_mattr467(tk, rp, va, 4096u, 1u /* MATTR_CACHE */, 6 /* MATTR_VAL_CACHE_FLUSH */) != 0 ||
	    mig_vm_mattr467(tk, rp, va, 4096u, 2u /* MATTR_MIGRATE */, 0) != 1 /* KERN_INVALID_ADDRESS */) {
		return 0xa2;
	}

	x_zero(&g_rl_req, sizeof(g_rl_req)); x_zero(&g_rl_rep, sizeof(g_rl_rep));
	g_rl_req.h.bits = 19u | (21u << 8); g_rl_req.h.size = sizeof(g_rl_req);
	g_rl_req.h.remote = tk; g_rl_req.h.local = rp; g_rl_req.h.id = 4805;
	g_rl_req.ndr[1] = 1u;
	g_rl_req.list[0].address = va;         g_rl_req.list[0].size = 4096u;
	g_rl_req.list[1].address = va + 4096u; g_rl_req.list[1].size = 4096u;
	g_rl_req.count = 2u;
	if (mig_rpc467(&g_rl_req, sizeof(g_rl_req), &g_rl_rep, sizeof(g_rl_rep), rp, 4905) != 0 || g_rl_rep.rc != 0) {
		return 0xa3;
	}
	uint32_t c0 = (uint32_t)g_rl_rep.list[0].address, c1 = (uint32_t)g_rl_rep.list[1].address;
	int rl_ok = (c0 != 0u && c0 != va && c1 != 0u && c1 != (va + 4096u) &&
	             *(const uint32_t *)c0 == 0x4670aaaau && *(const uint32_t *)c1 == 0x46702222u);
	if (c0 != 0u) (void)xsys_vm_dealloc_trap467(tk, c0, 4096u);
	if (c1 != 0u) (void)xsys_vm_dealloc_trap467(tk, c1, 4096u);
	(void)xsys_vm_dealloc_trap467(tk, va, 8192u);
	if (!rl_ok) return 0xa3;

	int32_t old_mb = -1, prev_mb = -1;
	uint32_t vch = 0u, vrec[6] = { 7u /* USER_DATA */, 211u /* STORE */, 0u, 8u, 0x46705643u, 0x34363721u };
	if (xsys_seteuid466(501u) != 0 ||
	    mig_task_footprint_lim467(tk, rp, 96, &old_mb) != 8 /* KERN_NO_ACCESS */ ||
	    xsys_seteuid466(0u) != 0 ||
	    mig_task_footprint_lim467(tk, rp, 96, &old_mb) != 0 ||
	    mig_task_footprint_lim467(tk, rp, old_mb, &prev_mb) != 0 || prev_mb != 96 ||
	    xsys_voucher_create_raw464(hs, vrec, sizeof(vrec), &vch) != 0 || vch == 0u ||
	    mig_task_swap_vch467(tk, rp, vch) != 46 /* KERN_NOT_SUPPORTED */) {
		if (vch != 0u) (void)xsys_mach_port_dealloc(tk, vch);
		return 0xa4;
	}
	(void)xsys_mach_port_dealloc(tk, vch);

	/* === Stage 3 (0xb1..0xb2): Mount-Table Introspection (18,157,158) & Scatter-Gather + 64-Bit Positional I/O (41,120,121,153,154,199) === */
	x_zero(g_mnts, sizeof(g_mnts));
	struct user32_statfs467 sfs_root, sfs_fd;
	x_zero(&sfs_root, sizeof(sfs_root)); x_zero(&sfs_fd, sizeof(sfs_fd));
	int nm0 = xsys_getfsstat467((void *)0, 0, 2 /* MNT_NOWAIT */);
	int nm1 = xsys_getfsstat467(g_mnts, (int)sizeof(g_mnts), 2 /* MNT_NOWAIT */);
	int mfd = xsys_open("/etc/motd", 0u, 0u);
	if (nm0 < 2 || nm1 < 2 || mfd < 0 ||
	    xsys_statfs467("/", &sfs_root) != 0 ||
	    xsys_fstatfs467(mfd, &sfs_fd) != 0 ||
	    sfs_root.f_bsize <= 0 || sfs_root.f_fsid[0] != sfs_fd.f_fsid[0] ||
	    !x_memeq(sfs_root.f_mntonname, "/", 2u)) {
		if (mfd >= 0) xsys_close(mfd);
		return 0xb1;
	}
	xsys_close(mfd);

	(void)xsys_unlinkat446(-2, "/tmp/io467.dat", 0);
	int iofd = xsys_open("/tmp/io467.dat", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	if (iofd < 0) return 0xb2;
	struct iovec32_467 iov_w[3] = {
		{ (uint32_t)"IPC_", 4u },
		{ (uint32_t)"SPACE_", 6u },
		{ (uint32_t)"467!", 4u },
	};
	int dfd = xsys_dup467(iofd);
	char pbuf[16], r1[8], r2[8];
	x_zero(pbuf, sizeof(pbuf)); x_zero(r1, sizeof(r1)); x_zero(r2, sizeof(r2));
	struct iovec32_467 iov_r[2] = { { (uint32_t)r1, 6u }, { (uint32_t)r2, 4u } };
	if (dfd <= iofd ||
	    xsys_writev467(iofd, iov_w, 3u) != 14 ||
	    xsys_pwrite467(dfd, "VMRNG", 5u, 4ull) != 5 ||
	    xsys_pread467(iofd, pbuf, 14u, 0ull) != 14 ||
	    !x_memeq(pbuf, "IPC_VMRNG_467!", 14u) ||
	    xsys_lseek467(dfd, 0ll, 2 /* SEEK_END */) != 14ll ||
	    xsys_lseek467(dfd, 4ll, 0 /* SEEK_SET */) != 4ll ||
	    xsys_readv467(dfd, iov_r, 2u) != 10 ||
	    !x_memeq(r1, "VMRNG_", 6u) || !x_memeq(r2, "467!", 4u)) {
		if (dfd >= 0) xsys_close(dfd);
		xsys_close(iofd);
		(void)xsys_unlinkat446(-2, "/tmp/io467.dat", 0);
		return 0xb2;
	}

	/* === Stage 4 (0xc1..0xc2): fchmod/access/stat64/fstat64/fstatat (124,33,338,339,469) & 64-Bit thread_selfid/selfusage + wait4_nocancel (372,482,400) === */
	struct user32_stat64_467 st_p, st_f, st_at;
	x_zero(&st_p, sizeof(st_p)); x_zero(&st_f, sizeof(st_f)); x_zero(&st_at, sizeof(st_at));
	int st_ok = (xsys_fchmod467(iofd, 0750) == 0 &&
	             xsys_access467("/tmp/io467.dat", 0 /* F_OK */) == 0 &&
	             xsys_access467("/tmp/io467.dat", 1 /* X_OK */) == 0 &&
	             xsys_access467("/tmp/no_such_467", 0) == -2 /* -ENOENT */ &&
	             xsys_stat64_467("/tmp/io467.dat", &st_p) == 0 &&
	             xsys_fstat64_467(dfd, &st_f) == 0 &&
	             xsys_fstatat467(-2 /* AT_FDCWD */, "/tmp/io467.dat", &st_at, 0x0020 /* AT_SYMLINK_NOFOLLOW */) == 0 &&
	             st_p.st_size == 14ll && st_f.st_size == 14ll && st_at.st_size == 14ll &&
	             st_p.st_ino != 0ull && st_p.st_ino == st_f.st_ino &&
	             (st_p.st_mode & 0777u) == 0750u);
	xsys_close(dfd);
	xsys_close(iofd);
	(void)xsys_unlinkat446(-2, "/tmp/io467.dat", 0);
	if (!st_ok) return 0xc1;

	uint64_t tid0 = xsys_thread_selfid467();
	uint64_t u0 = xsys_thread_selfusage467();
	volatile uint32_t burn = 0x467u;
	for (uint32_t k = 0u; k < 2048u; k++) burn = (burn * 33u) ^ k;
	uint64_t u1 = xsys_thread_selfusage467();
	if (tid0 == 0ull || xsys_thread_selfid467() != tid0 || u0 == 0ull || u1 < u0) {
		return 0xc2;
	}

	int32_t is_ch = 0;
	int wcpid = xsys_fork_pair453(&is_ch);
	if (is_ch) {
		uint64_t ctid = xsys_thread_selfid467();
		uint64_t cu = xsys_thread_selfusage467();
		xsys_exit453((ctid > 0ull && ctid != tid0 && cu > 0ull) ? 0x59 : 0x5a);
	}
	int wst = 0;
	struct user32_rusage467 ru;
	x_zero(&ru, sizeof(ru));
	if (wcpid <= 0 ||
	    xsys_wait4_nocancel467(wcpid, &wst, 0, &ru) != wcpid ||
	    ((wst >> 8) & 0xff) != 0x59 ||
	    xsys_wait4_nocancel467(wcpid, &wst, 0, (void *)0) != -10 /* -ECHILD */) {
		return 0xc2;
	}

	/* === Stage 5 (0xd8..0xdd): 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric-Cyan Band 292..314 (0x05ff) + XPC1 "IS467" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker467, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(292u, 314u, 0x05ffu /* Electric-Cyan */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4670beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4671;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4672 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0xdb;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 12u || !x_memeq(sptr, "IPCSPACE_467", 12u)) {
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xdc;
	struct cf_kv467 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "ipc_slots"; kvs[0].vtype = 1u; kvs[0].u64_val = (uint64_t)ipc_slots;
	kvs[1].key = "mounts";    kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)(uint32_t)nm1;
	kvs[2].key = "status";    kvs[2].vtype = 2u; kvs[2].ptr_val = "IS467"; kvs[2].ptr_len = 5u;
	kvs[3].key = "tid";       kvs[3].vtype = 1u; kvs[3].u64_val = tid0;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4673;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = rep_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u /* VIRTUAL_COPY */;
	rpc_tx.ool_type = 1u /* OOL_DESCRIPTOR */;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)bp_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 4000u) != 0 || ack_rx.id != 0x4674) return 0xdd;

	(void)xsys_mach_port_dealloc(tk, tk_read);
	(void)xsys_mach_port_dealloc(tk, gport);
	(void)xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4670beefu, 0u);
	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x90;
}
