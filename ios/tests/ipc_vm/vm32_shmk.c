/*
 * Milestone #470: userland/apps/vm32_shmk.c (/tmp/vm32_shmk470, armv7k MH_PIE, 0 blx, exit 0x93)
 * 1. Complete Remaining 16 Classic 32-Bit vm32_map_subsystem MIG Routines (3800, 3812..3816, 3818, 3819,
 *    3821..3826, 3830, 3831 — bringing 32-bit vm32_map coverage to 28/28 = 100%!):
 *    - 3816 vm32_make_memory_entry + 3812 vm32_map + 3825 vm32_make_memory_entry_64 + 3826 vm32_map_64 +
 *      3814 vm32_remap (4-way zero-copy physical page aliasing across 4 virtual addresses)
 *    - 3813 vm32_machine_attribute (MATTR_CACHE Cortex-A7 D-cache & unified cache maintenance)
 *    - 3800 vm32_region (BASIC/EXTENDED/TOP), 3824 vm32_region_64, 3821 vm32_region_recurse (15-word),
 *      3822 vm32_region_recurse_64 (19-word)
 *    - 3830 vm32_purgable_control (VM_FLAGS_PURGABLE NONVOLATILE <-> VOLATILE state transitions),
 *      3815 vm32__task_wire (KERN_NOT_SUPPORTED), 3818/3819/3823 (!MACH_VM_DEBUG KERN_FAILURE contract),
 *      and 3831 vm32__map_exec_lockdown (verified in forked child EXIT:0000005c blocking new VM_PROT_EXECUTE)
 * 2. SysV IPC Multiplexer Trilogy (253 shmsys, 251 semsys, 252 msgsys) + POSIX shm_unlink (267) +
 *    Classic 20-Byte 32-Bit kevent (363) + dup2 (90) + Carbon delete (226) triggering EVFILT_VNODE NOTE_DELETE
 * 3. POSIX Async I/O Control (313 aio_fsync, 316 aio_cancel, 421 aio_suspend_nocancel), Root Credentials &
 *    Entitled Clock Slew (23 setuid, 181 setgid, 140 adjtime with com.apple.private.settime), & Forked Child
 *    sigsuspend_nocancel (410) + vm32__map_exec_lockdown (3831) (child EXIT:0000005c)
 * 4. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Spring-Emerald Band 276..296 (0x07f0) + XPC1 "VS470"
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct cf_kv470 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct mig_hdr470 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc470 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};

struct mig_err_rep470 {
	struct mig_hdr470 h;
	uint32_t ndr[2];
	int32_t rc;
	uint8_t tr[32];
};

struct statfs64_470 {
	uint32_t f_bsize;
	int32_t  f_iosize;
	uint64_t f_blocks, f_bfree, f_bavail, f_files, f_ffree;
	int32_t  f_fsid[2];
	uint32_t f_owner, f_type, f_flags, f_fssubtype;
	char     f_fstypename[16];
	char     f_mntonname[1024];
	char     f_mntfromname[1024];
	uint32_t f_flags_ext;
	uint32_t f_reserved[7];
};

struct user32_stat470 {
	int32_t  st_dev;
	uint32_t st_ino;
	uint16_t st_mode;
	uint16_t st_nlink;
	uint32_t st_uid;
	uint32_t st_gid;
	int32_t  st_rdev;
	int32_t  st_atimespec[2];
	int32_t  st_mtimespec[2];
	int32_t  st_ctimespec[2];
	int64_t  st_size;
	int64_t  st_blocks;
	int32_t  st_blksize;
	uint32_t st_flags;
	uint32_t st_gen;
	int32_t  st_lspare;
	int64_t  st_qspare[2];
};
_Static_assert(sizeof(struct user32_stat470) == 96, "user32_stat must be 96 bytes");

struct user32_kevent470 {
	uint32_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int32_t  data;
	uint32_t udata;
};
_Static_assert(sizeof(struct user32_kevent470) == 20, "user32_kevent must be 20 bytes");

struct sembuf470 {
	uint16_t sem_num;
	int16_t  sem_op;
	int16_t  sem_flg;
};

struct msgbuf470 {
	int32_t mtype;
	char    mtext[12];
};

struct sigevent32_470 {
	int32_t  sigev_notify;
	int32_t  sigev_signo;
	uint32_t sigev_value;
	uint32_t sigev_notify_fn;
	uint32_t sigev_notify_attr;
};

struct __user32_sigaction470 {
	uint32_t sa_handler;
	uint32_t sa_tramp;
	uint32_t sa_mask;
	int32_t  sa_flags;
};
#pragma pack(pop)

struct aiocb32_470 {
	int32_t  aio_fildes;
	int32_t  _pad_off;
	int64_t  aio_offset;
	uint32_t aio_buf;
	uint32_t aio_nbytes;
	int32_t  aio_reqprio;
	struct sigevent32_470 aio_sigevent;
	int32_t  aio_lio_opcode;
	int32_t  _pad_end;
};

extern int      xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_reply_port441(void);
extern int      xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int      xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int      xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int      xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int      xsys_get_bootstrap_port(uint32_t *out_bs);
extern int      xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int      xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int      xsys_dispatch_wq_init(void);
extern int      xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void     xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int      xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int      xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int      xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

extern int      xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int      xsys_read(int fd, void *buf, uint32_t len);
extern int      xsys_write(int fd, const void *buf, uint32_t len);
extern int      xsys_close(int fd);
extern int      xsys_kill(int pid, int sig);
extern int      xsys_statfs64(const char *path, void *buf);
extern int      xsys_aio_return(void *aiocbp);
extern int      xsys_aio_error(void *aiocbp);
extern int      xsys_aio_write(void *aiocbp);
extern uint32_t xsys_sigtramp_addr449(void);
extern int      xsys_sigaction449(int signum, const void *nsa, void *osa);
extern uint32_t xsys_shmat449(int shmid, uint32_t shmaddr, int shmflg);
extern int      xsys_fork_pair453(int32_t *is_child);
extern void     xsys_exit453(int code);
extern int      xsys_wait4_nocancel467(int pid, int *status, int opt, void *rusage);
extern int      xsys_pipe469(int *fds);
extern int      xsys_fstat32_469(int fd, void *ub);
extern int      xsys_sigmask469(int how, const uint32_t *set, uint32_t *oset);

extern int      xsys_kqueue470(void);
extern int      xsys_kevent470(int kq, const void *changelist, int nchanges, void *eventlist, int nevents, const void *timeout);
extern int      xsys_shmsys470(uint32_t which, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t *out_r0);
extern int      xsys_semsys470(uint32_t which, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
extern int      xsys_msgsys470(uint32_t which, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
extern int      xsys_shm_open470(const char *name, int oflag, int mode);
extern int      xsys_shm_unlink470(const char *name);
extern int      xsys_dup2_470(int from, int to);
extern int      xsys_delete470(const char *path);
extern int      xsys_setuid470(uint32_t uid);
extern int      xsys_setgid470(uint32_t gid);
extern int      xsys_adjtime470(const void *delta, void *olddelta);
extern int      xsys_aio_fsync470(int op, void *aiocbp);
extern int      xsys_aio_cancel470(int fd, void *aiocbp);
extern int      xsys_aio_suspend_nc470(const void *list, int nent, const void *timeoutp);
extern int      xsys_sigsuspend_nc470(uint32_t mask);

static volatile uint32_t g_ctor470 = 0u;
__attribute__((constructor, used))
static void vm32_shmk470_ctor(void) {
	g_ctor470 = xsys_step_order(2u);
}

void *memset(void *dst, int c, unsigned long n) {
	uint8_t *p = (uint8_t *)dst;
	for (unsigned long i = 0; i < n; i++) p[i] = (uint8_t)c;
	return dst;
}

void *memcpy(void *dst, const void *src, unsigned long n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (unsigned long i = 0; i < n; i++) d[i] = s[i];
	return dst;
}

static void x_zero(void *p, uint32_t n) { memset(p, 0, n); }

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a;
	const uint8_t *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) {
		if (pa[i] != pb[i]) return 0;
	}
	return 1;
}

static int x_streq(const char *a, const char *b) {
	while (*a && *b) {
		if (*a != *b) return 0;
		a++; b++;
	}
	return *a == *b;
}

static int mig_rpc470(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rport, int32_t want_id) {
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rport, 4000u) != 0) return -2;
	struct mig_hdr470 *rh = (struct mig_hdr470 *)rep;
	if (rh->id != want_id) return -3;
	return 0;
}

/* 3801 vm32_allocate */
static int mig_vm32_alloc470(uint32_t tk, uint32_t rp, uint32_t *addr, uint32_t sz, int flags) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t addr, sz; int32_t flags; } q;
	struct { struct mig_hdr470 h; uint32_t ndr[2]; int32_t rc; uint32_t addr; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3801;
	q.ndr[1] = 1u; q.addr = *addr; q.sz = sz; q.flags = flags;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3901) != 0 || p.rc != 0) return -1;
	*addr = p.addr;
	return 0;
}

/* 3802 vm32_deallocate */
static int mig_vm32_dealloc470(uint32_t tk, uint32_t rp, uint32_t addr, uint32_t sz) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t addr, sz; } q;
	#pragma pack(pop)
	struct mig_err_rep470 p;
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3802;
	q.ndr[1] = 1u; q.addr = addr; q.sz = sz;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3902) != 0 || p.rc != 0) return -1;
	return 0;
}

/* 3803 vm32_protect (returns kernel RetCode) */
static int32_t mig_vm32_protect_rc470(uint32_t tk, uint32_t rp, uint32_t addr, uint32_t sz, uint32_t set_max, uint32_t prot) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t addr, sz, set_max, prot; } q;
	#pragma pack(pop)
	struct mig_err_rep470 p;
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3803;
	q.ndr[1] = 1u; q.addr = addr; q.sz = sz; q.set_max = set_max; q.prot = prot;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3903) != 0) return -999;
	return p.rc;
}

/* 3816 vm32_make_memory_entry */
static int mig_vm32_make_mem32_470(uint32_t tk, uint32_t rp, uint32_t *io_sz, uint32_t off, uint32_t perm, uint32_t parent, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 parent_desc;
		uint32_t ndr[2];
		uint32_t sz, off, perm;
	} q;
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 obj_desc;
		uint32_t ndr[2];
		uint32_t sz;
		uint8_t tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 0x80000000u | 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3816;
	q.desc_cnt = 1u; q.parent_desc.name = parent; q.parent_desc.disp = 19u; q.parent_desc.type = 0u;
	q.ndr[1] = 1u; q.sz = *io_sz; q.off = off; q.perm = perm;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3916) != 0) return -1;
	if ((p.h.bits & 0x80000000u) == 0u || p.desc_cnt != 1u || p.obj_desc.name == 0u) return -2;
	*io_sz = p.sz;
	*out_port = p.obj_desc.name;
	return 0;
}

/* 3825 vm32_make_memory_entry_64 */
static int mig_vm32_make_mem64_470(uint32_t tk, uint32_t rp, uint64_t *io_sz, uint64_t off, uint32_t perm, uint32_t parent, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 parent_desc;
		uint32_t ndr[2];
		uint64_t sz, off;
		uint32_t perm;
	} q;
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 obj_desc;
		uint32_t ndr[2];
		uint64_t sz;
		uint8_t tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 0x80000000u | 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3825;
	q.desc_cnt = 1u; q.parent_desc.name = parent; q.parent_desc.disp = 19u; q.parent_desc.type = 0u;
	q.ndr[1] = 1u; q.sz = *io_sz; q.off = off; q.perm = perm;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3925) != 0) return -1;
	if ((p.h.bits & 0x80000000u) == 0u || p.desc_cnt != 1u || p.obj_desc.name == 0u) return -2;
	*io_sz = p.sz;
	*out_port = p.obj_desc.name;
	return 0;
}

/* 3812 vm32_map */
static int mig_vm32_map32_470(uint32_t tk, uint32_t rp, uint32_t *io_addr, uint32_t sz, int32_t flags, uint32_t obj, uint32_t off, uint32_t cur_p, uint32_t max_p) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 obj_desc;
		uint32_t ndr[2];
		uint32_t addr, sz, mask;
		int32_t  flags;
		uint32_t off, copy, cur_p, max_p, inh;
	} q;
	struct {
		struct mig_hdr470 h;
		uint32_t ndr[2];
		int32_t  rc;
		uint32_t addr;
		uint8_t  tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 0x80000000u | 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3812;
	q.desc_cnt = 1u; q.obj_desc.name = obj; q.obj_desc.disp = 19u; q.obj_desc.type = 0u;
	q.ndr[1] = 1u; q.addr = *io_addr; q.sz = sz; q.mask = 0u; q.flags = flags;
	q.off = off; q.copy = 0u; q.cur_p = cur_p; q.max_p = max_p; q.inh = 1u;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3912) != 0 || p.rc != 0) return -1;
	*io_addr = p.addr;
	return 0;
}

/* 3826 vm32_map_64 */
static int mig_vm32_map64_470(uint32_t tk, uint32_t rp, uint32_t *io_addr, uint32_t sz, int32_t flags, uint32_t obj, uint64_t off, uint32_t cur_p, uint32_t max_p) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 obj_desc;
		uint32_t ndr[2];
		uint32_t addr, sz, mask;
		int32_t  flags;
		uint64_t off;
		uint32_t copy, cur_p, max_p, inh;
	} q;
	struct {
		struct mig_hdr470 h;
		uint32_t ndr[2];
		int32_t  rc;
		uint32_t addr;
		uint8_t  tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 0x80000000u | 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3826;
	q.desc_cnt = 1u; q.obj_desc.name = obj; q.obj_desc.disp = 19u; q.obj_desc.type = 0u;
	q.ndr[1] = 1u; q.addr = *io_addr; q.sz = sz; q.mask = 0u; q.flags = flags;
	q.off = off; q.copy = 0u; q.cur_p = cur_p; q.max_p = max_p; q.inh = 1u;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3926) != 0 || p.rc != 0) return -1;
	*io_addr = p.addr;
	return 0;
}

/* 3814 vm32_remap */
static int mig_vm32_remap470(uint32_t tk, uint32_t rp, uint32_t *io_dst, uint32_t sz, uint32_t src_tk, uint32_t src_va, uint32_t *out_cur, uint32_t *out_max) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 src_desc;
		uint32_t ndr[2];
		uint32_t dst_va, sz, mask, anywhere, src_va, copy, inh;
	} q;
	struct {
		struct mig_hdr470 h;
		uint32_t ndr[2];
		int32_t  rc;
		uint32_t dst_va, cur_p, max_p;
		uint8_t  tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 0x80000000u | 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3814;
	q.desc_cnt = 1u; q.src_desc.name = src_tk; q.src_desc.disp = 19u; q.src_desc.type = 0u;
	q.ndr[1] = 1u; q.dst_va = *io_dst; q.sz = sz; q.mask = 0u; q.anywhere = 1u; q.src_va = src_va; q.copy = 0u; q.inh = 1u;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3914) != 0 || p.rc != 0) return -1;
	*io_dst = p.dst_va;
	*out_cur = p.cur_p;
	*out_max = p.max_p;
	return 0;
}

/* 3813 vm32_machine_attribute */
static int mig_vm32_mattr470(uint32_t tk, uint32_t rp, uint32_t va, uint32_t sz, uint32_t attr, int32_t *io_val) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t va, sz, attr; int32_t val; } q;
	struct { struct mig_hdr470 h; uint32_t ndr[2]; int32_t rc, val; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3813;
	q.ndr[1] = 1u; q.va = va; q.sz = sz; q.attr = attr; q.val = *io_val;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3913) != 0 || p.rc != 0) return -1;
	*io_val = p.val;
	return 0;
}

/* 3800 vm32_region & 3824 vm32_region_64 */
static int mig_vm32_region_common470(uint32_t tk, uint32_t rp, int32_t msgid, uint32_t *io_va, uint32_t *out_sz, int32_t flavor, uint32_t *io_cnt, int32_t *out_info) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t va; int32_t flavor; uint32_t cnt; } q;
	struct {
		struct mig_hdr470 h;
		uint32_t desc_cnt;
		struct mig_port_desc470 obj_desc;
		uint32_t ndr[2];
		uint32_t va, sz, cnt;
		int32_t  info[10];
		uint8_t  tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = msgid;
	q.ndr[1] = 1u; q.va = *io_va; q.flavor = flavor; q.cnt = *io_cnt;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, msgid + 100) != 0) return -1;
	if ((p.h.bits & 0x80000000u) == 0u || p.desc_cnt != 1u) return -2;
	if (p.obj_desc.name != 0u) (void)xsys_mach_port_dealloc(tk, p.obj_desc.name);
	*io_va = p.va;
	*out_sz = p.sz;
	*io_cnt = p.cnt;
	for (uint32_t i = 0u; i < 10u && i < p.cnt; i++) out_info[i] = p.info[i];
	return 0;
}

/* 3821 vm32_region_recurse & 3822 vm32_region_recurse_64 */
static int mig_vm32_recurse_common470(uint32_t tk, uint32_t rp, int32_t msgid, uint32_t *io_va, uint32_t *out_sz, uint32_t *io_depth, uint32_t *io_cnt, int32_t *out_info) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t va, depth, cnt; } q;
	struct {
		struct mig_hdr470 h;
		uint32_t ndr[2];
		int32_t  rc;
		uint32_t va, sz, depth, cnt;
		int32_t  info[19];
		uint8_t  tr[32];
	} p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = msgid;
	q.ndr[1] = 1u; q.va = *io_va; q.depth = *io_depth; q.cnt = *io_cnt;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, msgid + 100) != 0 || p.rc != 0) return -1;
	*io_va = p.va;
	*out_sz = p.sz;
	*io_depth = p.depth;
	*io_cnt = p.cnt;
	for (uint32_t i = 0u; i < 19u && i < p.cnt; i++) out_info[i] = p.info[i];
	return 0;
}

/* 3830 vm32_purgable_control */
static int mig_vm32_purgable470(uint32_t tk, uint32_t rp, uint32_t va, int32_t ctl, int32_t *io_state) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t va; int32_t ctl, st; } q;
	struct { struct mig_hdr470 h; uint32_t ndr[2]; int32_t rc, st; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q)); x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8); q.h.size = sizeof(q); q.h.remote = tk; q.h.local = rp; q.h.id = 3830;
	q.ndr[1] = 1u; q.va = va; q.ctl = ctl; q.st = *io_state;
	if (mig_rpc470(&q, sizeof(q), &p, sizeof(p), rp, 3930) != 0 || p.rc != 0) return -1;
	*io_state = p.st;
	return 0;
}

/* 3815 vm32__task_wire, 3818 vm32_region_info, 3819 vm32_mapped_pages_info, 3823 vm32_region_info_64, 3831 vm32__map_exec_lockdown */
static int32_t mig_vm32_1arg_rc470(uint32_t tk, uint32_t rp, int32_t msgid, int has_u32, uint32_t u32_arg) {
	#pragma pack(push, 4)
	struct { struct mig_hdr470 h; uint32_t ndr[2]; uint32_t arg; } q1;
	struct { struct mig_hdr470 h; } q0;
	#pragma pack(pop)
	struct mig_err_rep470 p;
	x_zero(&p, sizeof(p));
	if (has_u32) {
		x_zero(&q1, sizeof(q1));
		q1.h.bits = 19u | (21u << 8); q1.h.size = sizeof(q1); q1.h.remote = tk; q1.h.local = rp; q1.h.id = msgid;
		q1.ndr[1] = 1u; q1.arg = u32_arg;
		if (mig_rpc470(&q1, sizeof(q1), &p, sizeof(p), rp, msgid + 100) != 0) return -999;
	} else {
		x_zero(&q0, sizeof(q0));
		q0.h.bits = 19u | (21u << 8); q0.h.size = sizeof(q0); q0.h.remote = tk; q0.h.local = rp; q0.h.id = msgid;
		if (mig_rpc470(&q0, sizeof(q0), &p, sizeof(p), rp, msgid + 100) != 0) return -999;
	}
	return p.rc;
}

static volatile uint32_t g_usr1_hits470 = 0u;
static void usr1_handler470(int sig, void *info, void *uctx) {
	(void)info; (void)uctx;
	if (sig == 30) g_usr1_hits470 = g_usr1_hits470 + 1u;
}

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static __attribute__((noinline)) uint32_t call_plug2_arm470(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile(
		"adr lr, 1f\n\t"
		"bx r12\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "r9", "lr", "memory", "cc"
	);
	return r0;
}

static void wq_worker470(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (fn == 0u || slot >= 4u) return;
	uint32_t v = call_plug2_arm470(fn, 0x4700u + slot, 0xe470u ^ (slot << 4));
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
	} while (st != 0u);
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_done_mask) : "memory");
		next = old | (1u << slot);
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_done_mask), "r"(next) : "memory");
	} while (st != 0u);
}

static struct statfs64_470 g_sfs470;

int main(int argc, char **argv, char **envp) {
	if (g_ctor470 != 3u) return 0x80;
	if (argc < 2 || !x_streq(argv[1], "--vm32shmk-470")) return 0x81;
	if (!envp || !envp[0] || !x_streq(envp[0], "VM32SHMK_ENV=470")) return 0x82;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rp == 0u) return 0x83;

	x_zero(&g_sfs470, sizeof(g_sfs470));
	if (xsys_statfs64("/", &g_sfs470) != 0 || (g_sfs470.f_blocks - g_sfs470.f_bfree) != 335ull) return 0x84;

	/* === Stage 1 & 2 (0x85..0x89): All 16 Remaining Classic 32-Bit vm32_map_subsystem MIG Routines === */
	uint32_t va_base = 0u, va_map32 = 0u, va_map64 = 0u, va_remap = 0u, va_purg = 0u;
	if (mig_vm32_alloc470(tk, rp, &va_base, 4096u, 1 /* VM_FLAGS_ANYWHERE */) != 0 || va_base == 0u) return 0x85;
	*(volatile uint32_t *)va_base = 0x47001111u;

	uint32_t mem32 = 0u, msz32 = 4096u;
	if (mig_vm32_make_mem32_470(tk, rp, &msz32, va_base, 3u | 0x400000u /* RW | MAP_MEM_VM_SHARE */, 0u, &mem32) != 0 ||
	    mem32 == 0u || msz32 != 4096u) return 0x85;
	if (mig_vm32_map32_470(tk, rp, &va_map32, 4096u, 1 /* VM_FLAGS_ANYWHERE */, mem32, 0u, 3u, 3u) != 0 ||
	    va_map32 == 0u || va_map32 == va_base || *(volatile uint32_t *)va_map32 != 0x47001111u) return 0x85;
	*(volatile uint32_t *)va_map32 = 0x47002222u;
	if (*(volatile uint32_t *)va_base != 0x47002222u) return 0x85;

	uint32_t mem64 = 0u;
	uint64_t msz64 = 4096ull;
	if (mig_vm32_make_mem64_470(tk, rp, &msz64, (uint64_t)va_base, 3u | 0x400000u, 0u, &mem64) != 0 ||
	    mem64 == 0u || msz64 != 4096ull) return 0x86;
	if (mig_vm32_map64_470(tk, rp, &va_map64, 4096u, 1, mem64, 0ull, 3u, 3u) != 0 ||
	    va_map64 == 0u || va_map64 == va_base || *(volatile uint32_t *)va_map64 != 0x47002222u) return 0x86;
	*(volatile uint32_t *)va_map64 = 0x47003333u;

	uint32_t r_cur = 0u, r_max = 0u;
	if (mig_vm32_remap470(tk, rp, &va_remap, 4096u, tk, va_base, &r_cur, &r_max) != 0 ||
	    va_remap == 0u || (r_cur & 3u) != 3u || (r_max & 3u) != 3u ||
	    *(volatile uint32_t *)va_remap != 0x47003333u) return 0x86;
	*(volatile uint32_t *)va_remap = 0x47004444u;
	if (*(volatile uint32_t *)va_base != 0x47004444u ||
	    *(volatile uint32_t *)va_map32 != 0x47004444u ||
	    *(volatile uint32_t *)va_map64 != 0x47004444u) return 0x86;

	int32_t mval1 = 7 /* MATTR_VAL_DCACHE_FLUSH */, mval2 = 6 /* MATTR_VAL_CACHE_FLUSH */;
	if (mig_vm32_mattr470(tk, rp, va_base, 4096u, 1u /* MATTR_CACHE */, &mval1) != 0 ||
	    mig_vm32_mattr470(tk, rp, va_base, 4096u, 1u /* MATTR_CACHE */, &mval2) != 0) return 0x87;

	int32_t rinfo[19];
	uint32_t qva = va_remap, qsz = 0u, qcnt = 8u;
	x_zero(rinfo, sizeof(rinfo));
	if (mig_vm32_region_common470(tk, rp, 3800, &qva, &qsz, 10 /* VM_REGION_BASIC_INFO */, &qcnt, rinfo) != 0 ||
	    qva > va_remap || qsz < 4096u || qcnt != 8u || (rinfo[0] & 3) != 3) return 0x87;
	qva = va_remap; qsz = 0u; qcnt = 9u;
	if (mig_vm32_region_common470(tk, rp, 3800, &qva, &qsz, 13 /* VM_REGION_EXTENDED_INFO */, &qcnt, rinfo) != 0 ||
	    qcnt != 9u || (rinfo[0] & 3) != 3 || rinfo[2] < 1) return 0x87;
	qva = va_remap; qsz = 0u; qcnt = 5u;
	if (mig_vm32_region_common470(tk, rp, 3800, &qva, &qsz, 12 /* VM_REGION_TOP_INFO */, &qcnt, rinfo) != 0 ||
	    qcnt != 5u) return 0x87;
	qva = va_map64; qsz = 0u; qcnt = 9u;
	if (mig_vm32_region_common470(tk, rp, 3824, &qva, &qsz, 9 /* VM_REGION_BASIC_INFO_64 */, &qcnt, rinfo) != 0 ||
	    qva > va_map64 || qsz < 4096u || qcnt != 9u || (rinfo[0] & 3) != 3) return 0x87;

	uint32_t rdepth = 1u;
	qva = va_map32; qsz = 0u; qcnt = 15u;
	if (mig_vm32_recurse_common470(tk, rp, 3821, &qva, &qsz, &rdepth, &qcnt, rinfo) != 0 ||
	    qsz < 4096u || qcnt != 15u || (rinfo[0] & 3) != 3) return 0x88;
	rdepth = 1u; qva = va_base; qsz = 0u; qcnt = 19u;
	if (mig_vm32_recurse_common470(tk, rp, 3822, &qva, &qsz, &rdepth, &qcnt, rinfo) != 0 ||
	    qsz < 4096u || qcnt != 19u || (rinfo[0] & 3) != 3) return 0x88;

	if (mig_vm32_alloc470(tk, rp, &va_purg, 4096u, 1 /* ANYWHERE */ | 2 /* VM_FLAGS_PURGABLE */) != 0 || va_purg == 0u) return 0x89;
	*(volatile uint32_t *)va_purg = 0x47007777u;
	int32_t pst = 0;
	if (mig_vm32_purgable470(tk, rp, va_purg, 1 /* GET_STATE */, &pst) != 0 || (pst & 3) != 0) return 0x89;
	pst = 1 /* VOLATILE */;
	if (mig_vm32_purgable470(tk, rp, va_purg, 0 /* SET_STATE */, &pst) != 0 || (pst & 3) != 0) return 0x89;
	pst = 0;
	if (mig_vm32_purgable470(tk, rp, va_purg, 1 /* GET_STATE */, &pst) != 0 || (pst & 3) != 1) return 0x89;
	pst = 0 /* NONVOLATILE */;
	if (mig_vm32_purgable470(tk, rp, va_purg, 0 /* SET_STATE */, &pst) != 0 || (pst & 3) != 1 ||
	    *(volatile uint32_t *)va_purg != 0x47007777u) return 0x89;

	if (mig_vm32_1arg_rc470(tk, rp, 3815 /* _task_wire */, 1, 1u) != 46 /* KERN_NOT_SUPPORTED */ ||
	    mig_vm32_1arg_rc470(tk, rp, 3818 /* region_info */, 1, va_base) != 5 /* KERN_FAILURE */ ||
	    mig_vm32_1arg_rc470(tk, rp, 3819 /* mapped_pages_info */, 0, 0u) != 5 /* KERN_FAILURE */ ||
	    mig_vm32_1arg_rc470(tk, rp, 3823 /* region_info_64 */, 1, va_base) != 5 /* KERN_FAILURE */) return 0x89;

	(void)xsys_mach_port_dealloc(tk, mem32);
	(void)xsys_mach_port_dealloc(tk, mem64);
	(void)mig_vm32_dealloc470(tk, rp, va_remap, 4096u);
	(void)mig_vm32_dealloc470(tk, rp, va_map64, 4096u);
	(void)mig_vm32_dealloc470(tk, rp, va_map32, 4096u);
	(void)mig_vm32_dealloc470(tk, rp, va_base, 4096u);
	(void)mig_vm32_dealloc470(tk, rp, va_purg, 4096u);

	/* === Stage 3 (0x8a..0x8c): SysV Multiplexers (251..253) + shm_unlink (267) + Classic 20B kevent (363) + dup2 (90) + delete (226) === */
	uint32_t shmid_u = 0u, va_s1 = 0u, va_s2 = 0u, dummy_r = 0u;
	if (xsys_shmsys470(3u /* shmget */, 0u /* IPC_PRIVATE */, 4096u, 01600u, &shmid_u) != 0) return 0x8a;
	va_s1 = xsys_shmat449((int)shmid_u, 0u, 0);
	if (va_s1 == 0u || va_s1 >= 0x80000000u) return 0x8a;
	*(volatile uint32_t *)va_s1 = 0x53484d37u;
	if (xsys_shmsys470(0u /* shmat */, shmid_u, 0u, 010000u /* SHM_RDONLY */, &va_s2) != 0 ||
	    va_s2 == 0u || va_s2 == va_s1 || *(volatile uint32_t *)va_s2 != 0x53484d37u) return 0x8a;
	if (xsys_shmsys470(2u /* shmdt */, va_s2, 0u, 0u, &dummy_r) != 0 ||
	    xsys_shmsys470(2u /* shmdt */, va_s1, 0u, 0u, &dummy_r) != 0 ||
	    xsys_shmsys470(4u /* shmctl */, shmid_u, 0u /* IPC_RMID */, 0u, &dummy_r) != 0) return 0x8a;

	int semid = xsys_semsys470(1u /* semget */, 0u, 1u, 01600u, 0u);
	if (semid < 0) return 0x8b;
	struct sembuf470 sb_op = { 0u, -3, 0 };
	if (xsys_semsys470(0u /* semctl */, (uint32_t)semid, 0u, 8u /* SETVAL */, 5u) != 0 ||
	    xsys_semsys470(0u /* semctl */, (uint32_t)semid, 0u, 5u /* GETVAL */, 0u) != 5 ||
	    xsys_semsys470(2u /* semop */, (uint32_t)semid, (uint32_t)&sb_op, 1u, 0u) != 0 ||
	    xsys_semsys470(0u /* semctl */, (uint32_t)semid, 0u, 5u /* GETVAL */, 0u) != 2 ||
	    xsys_semsys470(0u /* semctl */, (uint32_t)semid, 0u, 0u /* IPC_RMID */, 0u) != 0) return 0x8b;

	int msqid = xsys_msgsys470(1u /* msgget */, 0u, 01600u, 0u, 0u);
	if (msqid < 0) return 0x8b;
	struct msgbuf470 txm, rxm;
	x_zero(&txm, sizeof(txm)); x_zero(&rxm, sizeof(rxm));
	txm.mtype = 9;
	memcpy(txm.mtext, "MSGSYS470OK!", 12u);
	if (xsys_msgsys470(2u /* msgsnd */, (uint32_t)msqid, (uint32_t)&txm, 12u, 04000u /* IPC_NOWAIT */) != 0 ||
	    xsys_msgsys470(3u /* msgrcv */, (uint32_t)msqid, (uint32_t)&rxm, 12u, 9u) != 12 ||
	    rxm.mtype != 9 || !x_memeq(rxm.mtext, "MSGSYS470OK!", 12u) ||
	    xsys_msgsys470(0u /* msgctl */, (uint32_t)msqid, 0u /* IPC_RMID */, 0u, 0u) != 0) return 0x8b;

	(void)xsys_shm_unlink470("/shmk470");
	int pshm = xsys_shm_open470("/shmk470", 0x0202 /* O_CREAT | O_RDWR */, 0600);
	if (pshm < 0) return 0x8b;
	xsys_close(pshm);
	if (xsys_shm_unlink470("/shmk470") != 0 || xsys_shm_unlink470("/shmk470") != -2 /* -ENOENT */) return 0x8b;

	int kq = xsys_kqueue470();
	if (kq < 0) return 0x8c;
	struct user32_stat470 kst;
	x_zero(&kst, sizeof(kst));
	if (xsys_fstat32_469(kq, &kst) != 0 || kst.st_blksize != 20 || (kst.st_mode & 0170000u) != 0010000u) return 0x8c;

	int pfds[2] = { -1, -1 };
	if (xsys_pipe469(pfds) != 0 || pfds[0] < 0 || pfds[1] < 0) return 0x8c;
	if (xsys_dup2_470(pfds[0], 47) != 47) return 0x8c;
	if (xsys_write(pfds[1], "KEV32DUP", 8u) != 8) return 0x8c;

	(void)xsys_delete470("/tmp/kev_del470");
	int vfd = xsys_open("/tmp/kev_del470", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (vfd < 0) return 0x8c;

	struct user32_kevent470 chg[4], evs[4];
	struct { int32_t tv_sec; int32_t tv_nsec; } zts = { 0, 0 };
	x_zero(chg, sizeof(chg)); x_zero(evs, sizeof(evs));
	chg[0].ident = 47u;          chg[0].filter = -1 /* EVFILT_READ */;  chg[0].flags = 0x0001u /* EV_ADD */; chg[0].udata = 0x1111u;
	chg[1].ident = 0x470u;       chg[1].filter = -10 /* EVFILT_USER */; chg[1].flags = 0x0021u /* EV_ADD|EV_CLEAR */; chg[1].udata = 0x2222u;
	chg[2].ident = (uint32_t)vfd; chg[2].filter = -4 /* EVFILT_VNODE */; chg[2].flags = 0x0021u /* EV_ADD|EV_CLEAR */; chg[2].fflags = 1u /* NOTE_DELETE */; chg[2].udata = 0x3333u;
	if (xsys_kevent470(kq, chg, 3, 0, 0, &zts) != 0) return 0x8c;

	x_zero(&chg[3], sizeof(chg[3]));
	chg[3].ident = 0x470u; chg[3].filter = -10 /* EVFILT_USER */; chg[3].fflags = 0x01000000u /* NOTE_TRIGGER */;
	if (xsys_kevent470(kq, &chg[3], 1, 0, 0, &zts) != 0) return 0x8c;
	if (xsys_delete470("/tmp/kev_del470") != 0) return 0x8c;

	int got_kev = xsys_kevent470(kq, 0, 0, evs, 4, &zts);
	char prbuf[8];
	x_zero(prbuf, sizeof(prbuf));
	(void)xsys_read(47, prbuf, 8u);
	xsys_close(47);
	xsys_close(pfds[0]);
	xsys_close(pfds[1]);
	xsys_close(vfd);
	xsys_close(kq);
	if (got_kev != 3 || !x_memeq(prbuf, "KEV32DUP", 8u)) return 0x8c;

	/* === Stage 4 (0x8d..0x8e): Credentials/Clock (23/181/140), AIO Fsync/Cancel/SuspendNC (313/316/421) & Child Lockdown/SigsuspendNC === */
	struct { int32_t tv_sec; int32_t tv_usec; } z_adj = { 0, 0 }, old_adj = { -1, -1 };
	if (xsys_setuid470(0u) != 0 || xsys_setgid470(0u) != 0 || xsys_adjtime470(&z_adj, &old_adj) != 0) return 0x8d;

	(void)xsys_delete470("/tmp/aio_shmk470");
	int afd = xsys_open("/tmp/aio_shmk470", 0x0602u, 0644u);
	if (afd < 0) return 0x8d;
	const char aio_msg[32] = "AIO470_FSYNC_SUSPEND_NOCANCEL!!";
	struct aiocb32_470 acb_w, acb_fs;
	x_zero(&acb_w, sizeof(acb_w));
	acb_w.aio_fildes = afd;
	acb_w.aio_offset = 0ll;
	acb_w.aio_buf = (uint32_t)aio_msg;
	acb_w.aio_nbytes = 32u;
	if (xsys_aio_write(&acb_w) != 0) return 0x8d;
	uint32_t alist1[1] = { (uint32_t)&acb_w };
	struct { int32_t tv_sec; int32_t tv_nsec; } ats = { 2, 0 };
	if (xsys_aio_suspend_nc470(alist1, 1, &ats) != 0 ||
	    xsys_aio_error(&acb_w) != 0 || xsys_aio_return(&acb_w) != 32) return 0x8d;

	x_zero(&acb_fs, sizeof(acb_fs));
	acb_fs.aio_fildes = afd;
	if (xsys_aio_fsync470(0 /* O_SYNC */, &acb_fs) != 0) return 0x8d;
	uint32_t alist2[1] = { (uint32_t)&acb_fs };
	if (xsys_aio_suspend_nc470(alist2, 1, &ats) != 0 ||
	    xsys_aio_error(&acb_fs) != 0 || xsys_aio_return(&acb_fs) != 0) return 0x8d;
	int can_rc = xsys_aio_cancel470(afd, 0);
	xsys_close(afd);
	(void)xsys_delete470("/tmp/aio_shmk470");
	if (can_rc != 1 /* AIO_ALLDONE */ && can_rc != 2 /* AIO_CANCELED */) return 0x8d;

	int32_t is_child = 0;
	int fpid = xsys_fork_pair453(&is_child);
	if (fpid < 0) return 0x8e;
	if (is_child) {
		uint32_t ctk = xsys_task_self();
		uint32_t crp = xsys_reply_port441();
		int cpid_self = xsys_getpid();
		uint32_t c_va = 0u;
		if (mig_vm32_alloc470(ctk, crp, &c_va, 4096u, 1) != 0 || c_va == 0u) xsys_exit453(0xe1);
		/* 3831 vm32__map_exec_lockdown: disallow any new VM_PROT_EXECUTE mapping in child map */
		if (mig_vm32_1arg_rc470(ctk, crp, 3831, 0, 0u) != 0) xsys_exit453(0xe2);
		if (mig_vm32_protect_rc470(ctk, crp, c_va, 4096u, 0u, 5u /* VM_PROT_READ | VM_PROT_EXECUTE */) == 0) xsys_exit453(0xe3);

		/* 410 sigsuspend_nocancel awakened by queued SIGUSR1 */
		struct __user32_sigaction470 sa;
		x_zero(&sa, sizeof(sa));
		sa.sa_handler = (uint32_t)&usr1_handler470;
		sa.sa_tramp = xsys_sigtramp_addr449();
		sa.sa_flags = 0x0040 /* SA_SIGINFO */;
		g_usr1_hits470 = 0u;
		if (xsys_sigaction449(30 /* SIGUSR1 */, &sa, 0) != 0) xsys_exit453(0xe4);
		uint32_t bmask = (1u << 29) /* SIGUSR1 */, omask = 0u;
		if (xsys_sigmask469(1 /* SIG_BLOCK */, &bmask, &omask) != 0) xsys_exit453(0xe5);
		if (xsys_kill(cpid_self, 30 /* SIGUSR1 */) != 0) xsys_exit453(0xe6);
		int s_rc = xsys_sigsuspend_nc470(omask);
		if (s_rc != -4 /* -EINTR */ || g_usr1_hits470 != 1u) xsys_exit453(0xe7);
		xsys_exit453(0x5c);
	}
	int cst = 0;
	if (xsys_wait4_nocancel467(fpid, &cst, 0, 0) != fpid || ((cst >> 8) & 0xff) != 0x5c) return 0x8e;

	/* === Stage 5 (0x8f..0x92): 4-Core GCD Workqueue + dlclose + ST7789 Band 276..296 (0x07f0) + XPC1 "VS470" === */
	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0x8f;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0x8f;
	g_plug_fn = pfn;
	g_plug_xor = 0u;
	g_done_mask = 0u;

	if (xsys_dispatch_wq_init() != 0) return 0x8f;
	uint32_t prev_wq = xsys_wq_done_count();
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker470, s, 1u) != 0) return 0x8f;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0x8f;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0x8f;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(276u, 296u, 0x07f0u /* Spring-Emerald */, &fb_hash) != 0 || fb_hash == 0u) return 0x90;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4700beefu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4701;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x90;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x91;
	if (rpc_rx.id != 0x4702 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x91;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 12u || !x_memeq(sptr, "VM32SHMK_470", 12u)) {
		return 0x91;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x92;
	struct cf_kv470 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "kev_cnt";   kvs[0].vtype = 1u; kvs[0].u64_val = (uint64_t)got_kev;
	kvs[1].key = "mockfs_pg"; kvs[1].vtype = 1u; kvs[1].u64_val = (g_sfs470.f_blocks - g_sfs470.f_bfree);
	kvs[2].key = "status";    kvs[2].vtype = 2u; kvs[2].ptr_val = "VS470"; kvs[2].ptr_len = 5u;
	kvs[3].key = "vm32_all";  kvs[3].vtype = 1u; kvs[3].u64_val = 28ull;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0x92;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4703;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = rep_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u;
	rpc_tx.ool_type = 1u;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)bp_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0x92;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4704) return 0x92;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x93;
}
