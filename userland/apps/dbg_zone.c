/*
 * Milestone #466: userland/apps/dbg_zone.c (/tmp/dbg_zone466, armv7k MH_PIE, 0 blx, exit 0x8f)
 * 1. Mach Fast VM Map & Purgable Control Traps + Port Set/Guard/Attribute Fast Traps:
 *    _kernelrpc_mach_vm_map_trap (-15 64KB mask=0xffff + VM_FLAGS_PURGABLE),
 *    _kernelrpc_mach_vm_purgable_control_trap (-11 TASK_READ_PORT=6 GET_STATE vs TASK_KERNEL_PORT SET_STATE),
 *    _kernelrpc_mach_port_allocate_trap (-16 PORT_SET), _kernelrpc_mach_port_mod_refs_trap (-19),
 *    _kernelrpc_mach_port_insert_member_trap (-22), _kernelrpc_mach_port_move_member_trap (-20),
 *    _kernelrpc_mach_port_extract_member_trap (-23), _kernelrpc_mach_port_get_attributes_trap (-40 via TASK_READ_PORT),
 *    _kernelrpc_mach_port_guard_trap (-41) & _kernelrpc_mach_port_unguard_trap (-42)
 * 2. Mach Host Introspection & Live Kernel Zone Telemetry:
 *    host_kernel_version (201), host_page_size (202), host_statistics64_from_user (219 HOST_VM_INFO64=4),
 *    mach_zone_info_for_largest_zone (232) & mach_zone_info_for_zone (231)
 * 3. Port-Leak-Free Task/Thread Exception Info & Scheduler Policy/Switch:
 *    task_get_special_port (3409 TASK_READ_PORT=6), task_set_exception_ports (3413),
 *    task_get_exception_ports_info (3460 via TASK_READ_PORT), thread_get_exception_ports_info (3630),
 *    thread_policy_set (3617) & thread_policy_get (3618 EXTENDED & PRECEDENCE), & thread_switch (-61)
 * 4. Darwin 23 Data-Protected VFS, Path Attribute Engine, Shared Region, Cancelation & Non-Destructive Waitid:
 *    SYS_open_dprotected_np (216), SYS_setattrlist (221 + UF_IMMUTABLE enforcement), SYS_vfs_purge (455),
 *    SYS_shared_region_check_np (294 DYLD_VM_END_MWL), SYS___pthread_canceled (333),
 *    SYS___mach_bridge_remote_time (531), & fork() SYS___disable_threadsignal (331) +
 *    SYS_waitid_nocancel (416 WEXITED|WNOWAIT peek -> WEXITED reap -> -ECHILD, child EXIT:00000058)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Emerald-Mint Band 288..310 (0x07f0) + XPC1 "DZ466"
 */
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef signed short       int16_t;
typedef unsigned int       uint32_t;
typedef int                int32_t;
typedef unsigned long long uint64_t;
typedef long long          int64_t;
typedef unsigned long      size_t;

#pragma pack(push, 4)
struct mig_hdr466 {
	uint32_t bits, size, remote, local, voucher;
	int32_t  id;
};

struct port_desc466 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t  disp, type;
};

struct port_status466 {
	uint32_t mps_pset;
	uint32_t mps_seqno;
	uint32_t mps_mscount;
	uint32_t mps_qlimit;
	uint32_t mps_msgcount;
	uint32_t mps_sorights;
	uint32_t mps_srights;
	uint32_t mps_pdrequest;
	uint32_t mps_nsrequest;
	uint32_t mps_flags;
};

struct zone_name466 {
	char mzn_name[80];
};

struct zone_info466 {
	uint64_t mzi_count;
	uint64_t mzi_cur_size;
	uint64_t mzi_max_size;
	uint64_t mzi_elem_size;
	uint64_t mzi_alloc_size;
	uint64_t mzi_sum_size;
	uint64_t mzi_exhaustible;
	uint64_t mzi_collectable;
};

struct vm_stat64_466 {
	uint32_t free_count;
	uint32_t active_count;
	uint32_t inactive_count;
	uint32_t wire_count;
	uint64_t zero_fill_count;
	uint64_t reactivations;
	uint64_t pageins;
	uint64_t pageouts;
	uint64_t faults;
	uint64_t cow_faults;
	uint64_t lookups;
	uint64_t hits;
	uint64_t purges;
	uint32_t purgeable_count;
	uint32_t speculative_count;
	uint64_t decompressions;
	uint64_t compressions;
	uint64_t swapins;
	uint64_t swapouts;
	uint32_t compressor_page_count;
	uint32_t throttled_count;
	uint32_t external_page_count;
	uint32_t internal_page_count;
	uint64_t total_uncompressed_pages_in_compressor;
};

struct attrlist466 {
	uint16_t bitmapcount;
	uint16_t reserved;
	uint32_t commonattr;
	uint32_t volattr;
	uint32_t dirattr;
	uint32_t fileattr;
	uint32_t forkattr;
};

struct user32_siginfo466 {
	int32_t  si_signo;
	int32_t  si_errno;
	int32_t  si_code;
	int32_t  si_pid;
	uint32_t si_uid;
	int32_t  si_status;
	uint32_t si_addr;
	uint32_t si_val;
	int32_t  si_band;
	uint32_t _pad[7];
};

struct cf_kv466 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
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
extern int xsys_write(int fd, const void *buf, uint32_t len);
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
extern uint64_t xsys_mach_absolute_time(void);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_fork_pair453(int32_t *is_child);
extern void xsys_exit453(int code);
extern int xsys_getattrlistat462(int dfd, const char *path, const void *alist, void *abuf, uint32_t bsz, uint32_t opts);

extern int xsys_vm_purgable_ctl_trap466(uint32_t target, uint32_t address, int control, int *state);
extern int xsys_vm_map_trap466(uint32_t target, uint32_t *inout_addr, uint32_t size, uint32_t mask, int flags, int cur_prot);
extern int xsys_port_alloc_trap466(uint32_t target, uint32_t right, uint32_t *out_name);
extern int xsys_port_mod_refs_trap466(uint32_t target, uint32_t name, uint32_t right, int32_t delta);
extern int xsys_port_move_member_trap466(uint32_t target, uint32_t member, uint32_t after);
extern int xsys_port_insert_member_trap466(uint32_t target, uint32_t name, uint32_t pset);
extern int xsys_port_extract_member_trap466(uint32_t target, uint32_t name, uint32_t pset);
extern int xsys_port_get_attr_trap466(uint32_t target, uint32_t name, int flavor, void *info, uint32_t *inout_cnt);
extern int xsys_port_guard_trap466(uint32_t target, uint32_t name, uint64_t guard, uint32_t strict);
extern int xsys_port_unguard_trap466(uint32_t target, uint32_t name, uint64_t guard);
extern int xsys_thread_switch_trap466(uint32_t thread_name, int option, uint32_t option_time);
extern int xsys_open_dprotected_np466(const char *path, int flags, int dpclass, int dpflags, int mode);
extern int xsys_setattrlist466(const char *path, const void *alist, const void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_shared_region_check466(void *start_addr);
extern int xsys_disable_threadsignal466(int val);
extern int xsys_pthread_canceled466(int action);
extern int xsys_waitid_nocancel466(int idtype, uint32_t id, void *infop, int options);
extern int xsys_vfs_purge466(void);
extern int xsys_seteuid466(uint32_t euid);
extern uint64_t xsys_mach_bridge_rtime466(uint64_t local_ts);

static volatile uint32_t g_ctor466 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor, used))
static void dbgzone466_ctor(void) {
	g_ctor466 = xsys_step_order(2u) + 0x46600000u;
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

static int x_has_sub(const char *hay, uint32_t hlen, const char *ndl, uint32_t nlen) {
	if (nlen == 0u || hlen < nlen) return 0;
	for (uint32_t i = 0u; i + nlen <= hlen; i++) {
		if (x_memeq(hay + i, ndl, nlen)) return 1;
	}
	return 0;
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

static void wq_worker466(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (fn != 0u) {
		uint32_t a = 0x4660u + slot;
		uint32_t b = 0xd466u ^ (slot << 4);
		uint32_t r = call_plug_pure_arm(fn, a, b);
		x_atomic_xor(&g_plug_xor, r);
	}
	x_atomic_or(&g_done_mask, 1u << (slot & 3u));
}

static int mig_rpc466(void *req, uint32_t req_sz, void *rep, uint32_t rep_sz, uint32_t rp, int32_t want_id) {
	if (xsys_mach_msg(req, 1u /* MACH_SEND_MSG */, req_sz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u /* MACH_RCV_MSG | MACH_RCV_TIMEOUT */, 0u, rep_sz, rp, 4000u) != 0) return -2;
	const struct mig_hdr466 *rh = (const struct mig_hdr466 *)rep;
	if (rh->id != want_id) return -3;
	return 0;
}

/* MIG 3409: task_get_special_port */
static int mig_task_get_special466(uint32_t tk, uint32_t rp, int32_t which, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t which; } req;
	struct { struct mig_hdr466 h; uint32_t body_cnt; struct port_desc466 p; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3409;
	req.ndr[1] = 1u; req.which = which;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 3509) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.body_cnt != 1u || rep.p.name == 0u) return -2;
	*out_port = rep.p.name;
	return 0;
}

/* MIG 201: host_kernel_version */
static int mig_host_kernel_ver466(uint32_t hs, uint32_t rp, char *out_buf, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint32_t off, cnt; char ver[512]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = hs; req.h.local = rp; req.h.id = 201;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 301) != 0 || rep.rc != 0) return -1;
	if (rep.cnt == 0u || rep.cnt > 512u) return -2;
	memcpy(out_buf, rep.ver, rep.cnt);
	*out_cnt = rep.cnt;
	return 0;
}

/* MIG 202: host_page_size */
static int mig_host_page_size466(uint32_t hs, uint32_t rp, uint32_t *out_pgsz) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint32_t pgsz; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = hs; req.h.local = rp; req.h.id = 202;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 302) != 0 || rep.rc != 0) return -1;
	*out_pgsz = rep.pgsz;
	return 0;
}

/* MIG 219: host_statistics64_from_user (HOST_VM_INFO64 = 4, 38 ints = 152 B) */
static int mig_host_stat64_vm466(uint32_t hs, uint32_t rp, struct vm_stat64_466 *out_vm) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; int32_t data[256]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = hs; req.h.local = rp; req.h.id = 219;
	req.ndr[1] = 1u; req.flavor = 4 /* HOST_VM_INFO64 */; req.cnt = 38u;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 319) != 0 || rep.rc != 0 || rep.cnt < 38u) return -1;
	memcpy(out_vm, rep.data, sizeof(*out_vm));
	return 0;
}

/* MIG 232: mach_zone_info_for_largest_zone */
static int mig_zone_largest466(uint32_t hs, uint32_t rp, struct zone_name466 *out_name, struct zone_info466 *out_info) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; struct zone_name466 name; struct zone_info466 info; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = hs; req.h.local = rp; req.h.id = 232;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 332) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	*out_name = rep.name;
	*out_info = rep.info;
	return 0;
}

/* MIG 231: mach_zone_info_for_zone */
static int mig_zone_by_name466(uint32_t hs, uint32_t rp, const struct zone_name466 *in_name, struct zone_info466 *out_info) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t ndr[2]; struct zone_name466 name; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; struct zone_info466 info; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = hs; req.h.local = rp; req.h.id = 231;
	req.ndr[1] = 1u; req.name = *in_name;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 331) != 0) return -1;
	if (rep.rc == 0 && out_info) *out_info = rep.info;
	return (int)rep.rc;
}

/* MIG 3413: task_set_exception_ports */
static int mig_task_set_exc466(uint32_t tk, uint32_t rp, uint32_t mask, uint32_t eport, int32_t behav, int32_t flavor) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr466 h;
		uint32_t body_cnt;
		struct port_desc466 ep;
		uint32_t ndr[2];
		uint32_t mask;
		int32_t behav, flavor;
	} req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = tk; req.h.local = rp; req.h.id = 3413;
	req.body_cnt = 1u; req.ep.name = eport; req.ep.disp = 19u /* COPY_SEND */; req.ep.type = 0u;
	req.ndr[1] = 1u; req.mask = mask; req.behav = behav; req.flavor = flavor;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 3513) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3460 (task_get_exception_ports_info) & 3630 (thread_get_exception_ports_info) */
static int mig_get_exc_info466(uint32_t target, uint32_t rp, int32_t req_id, uint32_t mask,
                               uint32_t *out_cnt, uint32_t *out_port_obj, uint32_t *out_rcv_obj, int32_t *out_behav) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t ndr[2]; uint32_t mask; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint32_t words[160]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = target; req.h.local = rp; req.h.id = req_id;
	req.ndr[1] = 1u; req.mask = mask;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, req_id + 100) != 0) return -1;
	if (rep.rc != 0 || rep.cnt > 32u) return -2;
	*out_cnt = rep.cnt;
	if (rep.cnt >= 1u) {
		uint32_t n = rep.cnt;
		*out_port_obj = rep.words[n + 0u];
		*out_rcv_obj  = rep.words[n + 1u];
		*out_behav    = (int32_t)rep.words[3u * n];
	} else {
		*out_port_obj = 0u;
		*out_rcv_obj  = 0u;
		*out_behav    = 0;
	}
	return 0;
}

/* MIG 3617: thread_policy_set (1-word policy_info -> 44 B request) */
static int mig_thread_policy_set1_466(uint32_t th, uint32_t rp, uint32_t flavor, int32_t val) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t ndr[2]; uint32_t flavor, cnt; int32_t info; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = th; req.h.local = rp; req.h.id = 3617;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = 1u; req.info = val;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 3717) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3618: thread_policy_get (1-word policy_info -> dynamic get_default at words[cnt]) */
static int mig_thread_policy_get1_466(uint32_t th, uint32_t rp, uint32_t flavor, uint32_t get_def_in, int32_t *out_val, uint32_t *out_def) {
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t ndr[2]; uint32_t flavor, cnt, get_def; } req;
	struct { struct mig_hdr466 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint32_t words[20]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req); req.h.remote = th; req.h.local = rp; req.h.id = 3618;
	req.ndr[1] = 1u; req.flavor = flavor; req.cnt = 1u; req.get_def = get_def_in;
	if (mig_rpc466(&req, sizeof(req), &rep, sizeof(rep), rp, 3718) != 0 || rep.rc != 0 || rep.cnt != 1u) return -1;
	*out_val = (int32_t)rep.words[0];
	*out_def = rep.words[1];
	return 0;
}

int main(int argc, char **argv) {
	(void)argc; (void)argv;
	if ((g_ctor466 & 0xffff0000u) != 0x46600000u) return 0xd0;
	uint32_t tk = xsys_task_self();
	uint32_t th = xsys_thread_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	int self_pid = xsys_getpid();
	if (tk == 0u || th == 0u || hs == 0u || rp == 0u || self_pid <= 1) return 0xd0;

	uint32_t tk_read = 0u;
	if (mig_task_get_special466(tk, rp, 6 /* TASK_READ_PORT */, &tk_read) != 0 || tk_read == 0u || tk_read == tk) {
		return 0xd0;
	}

	/* === Stage 1 (0x91..0x96): Mach VM Map/Purgable Fast Traps (-15, -11) & Port Set/Guard/Attr Fast Traps (-16, -19, -20, -22, -23, -40, -41, -42) === */
	uint32_t pva = 0u;
	if (xsys_vm_map_trap466(tk_read, &pva, 8192u, 0xffffu, 0x0003 /* VM_FLAGS_ANYWHERE|VM_FLAGS_PURGABLE */, 3) != 0x10000003 /* MACH_SEND_INVALID_DEST */) {
		return 0x91;
	}
	pva = 0u;
	if (xsys_vm_map_trap466(tk, &pva, 8192u, 0xffffu /* 64 KB alignment */, 0x0003 /* VM_FLAGS_ANYWHERE|VM_FLAGS_PURGABLE */, 3 /* RW */) != 0 ||
	    pva == 0u || (pva & 0xffffu) != 0u) {
		return 0x91;
	}
	*(volatile uint32_t *)pva = 0x4660cafeu;
	*(volatile uint32_t *)(pva + 4096u) = 0x4660beefu;

	int pst = -1, pst_set = 1 /* VM_PURGABLE_VOLATILE */, pst_rd = -1, pst_nv = 0 /* VM_PURGABLE_NONVOLATILE */;
	if (xsys_vm_purgable_ctl_trap466(tk_read, pva, 1 /* GET_STATE */, &pst) != 0 || (pst & 3) != 0 ||
	    xsys_vm_purgable_ctl_trap466(tk_read, pva, 0 /* SET_STATE rejected on TASK_READ_PORT */, &pst_set) != 0x10000003 ||
	    xsys_vm_purgable_ctl_trap466(tk, pva, 0 /* SET_STATE */, &pst_set) != 0 ||
	    xsys_vm_purgable_ctl_trap466(tk_read, pva, 1 /* GET_STATE allowed on TASK_READ_PORT */, &pst_rd) != 0 || (pst_rd & 3) != 1 ||
	    xsys_vm_purgable_ctl_trap466(tk, pva, 0 /* restore NONVOLATILE */, &pst_nv) != 0 ||
	    *(volatile uint32_t *)pva != 0x4660cafeu ||
	    xsys_vm_deallocate(tk, pva, 8192u) != 0) {
		return 0x92;
	}

	uint32_t mport = 0u, pset_a = 0u, pset_b = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 6u, 0u, 0u, &mport) != 0 || mport == 0u ||
	    xsys_port_alloc_trap466(tk, 3u /* MACH_PORT_RIGHT_PORT_SET */, &pset_a) != 0 || pset_a == 0u ||
	    xsys_port_alloc_trap466(tk, 3u /* MACH_PORT_RIGHT_PORT_SET */, &pset_b) != 0 || pset_b == 0u) {
		return 0x93;
	}

	uint32_t lim_info = 0u, lim_cnt = 1u, st_cnt = 10u;
	struct port_status466 pst0;
	x_zero(&pst0, sizeof(pst0));
	if (xsys_port_mod_refs_trap466(tk, mport, 0u /* SEND */, 3) != 0 ||
	    xsys_port_mod_refs_trap466(tk, mport, 0u /* SEND */, -3) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, mport, 1 /* LIMITS_INFO */, &lim_info, &lim_cnt) != 0 || lim_info != 6u ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2 /* RECEIVE_STATUS */, &pst0, &st_cnt) != 0 ||
	    pst0.mps_qlimit != 6u || pst0.mps_pset != 0u || pst0.mps_srights != 1u || (pst0.mps_flags & 0x02u) != 0u) {
		return 0x94;
	}

	struct port_status466 pst_in2, pst_mv1, pst_q1, pst_ex0;
	x_zero(&pst_in2, sizeof(pst_in2)); x_zero(&pst_mv1, sizeof(pst_mv1));
	x_zero(&pst_q1, sizeof(pst_q1)); x_zero(&pst_ex0, sizeof(pst_ex0));
	uint32_t c_in2 = 10u, c_mv1 = 10u, c_q1 = 10u, c_ex0 = 10u;
	#pragma pack(push, 4)
	struct { struct mig_hdr466 h; uint32_t tag; uint8_t tr[32]; } ps_tx, ps_rx;
	#pragma pack(pop)
	x_zero(&ps_tx, sizeof(ps_tx)); x_zero(&ps_rx, sizeof(ps_rx));
	ps_tx.h.bits = 19u; ps_tx.h.size = 28u; ps_tx.h.remote = mport; ps_tx.h.id = 0x466a; ps_tx.tag = 0x46607777u;

	if (xsys_port_insert_member_trap466(tk, mport, pset_a) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2, &pst_in2, &c_in2) != 0 || pst_in2.mps_pset != 1u ||
	    xsys_port_move_member_trap466(tk, mport, pset_b) != 0 ||
	    xsys_port_extract_member_trap466(tk, mport, pset_a) != 12 /* KERN_NOT_IN_SET */ ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2, &pst_mv1, &c_mv1) != 0 || pst_mv1.mps_pset != 1u ||
	    xsys_mach_msg(&ps_tx, 1u, 28u, 0u, 0u, 0u) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2, &pst_q1, &c_q1) != 0 || pst_q1.mps_msgcount != 1u ||
	    xsys_mach_msg(&ps_rx, 0x102u, 0u, sizeof(ps_rx), pset_b, 1000u) != 0 ||
	    ps_rx.h.local != mport || ps_rx.h.id != 0x466a || ps_rx.tag != 0x46607777u ||
	    xsys_port_extract_member_trap466(tk, mport, pset_b) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2, &pst_ex0, &c_ex0) != 0 || pst_ex0.mps_pset != 0u ||
	    xsys_port_mod_refs_trap466(tk, pset_a, 3u /* PORT_SET */, -1) != 0 ||
	    xsys_port_mod_refs_trap466(tk, pset_b, 3u /* PORT_SET */, -1) != 0) {
		return 0x95;
	}

	struct port_status466 pst_g1, pst_g0;
	x_zero(&pst_g1, sizeof(pst_g1)); x_zero(&pst_g0, sizeof(pst_g0));
	uint32_t c_g1 = 10u, c_g0 = 10u;
	if (xsys_port_guard_trap466(tk, mport, 0x4660cafeull, 0u /* non-strict */) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2, &pst_g1, &c_g1) != 0 || (pst_g1.mps_flags & 0x02u /* GUARDED */) != 0x02u ||
	    xsys_port_unguard_trap466(tk, mport, 0x4660cafeull) != 0 ||
	    xsys_port_get_attr_trap466(tk_read, mport, 2, &pst_g0, &c_g0) != 0 || (pst_g0.mps_flags & 0x02u) != 0u ||
	    xsys_mach_port_dealloc(tk, mport) != 0 ||
	    xsys_port_mod_refs_trap466(tk, mport, 1u /* RECEIVE */, -1) != 0) {
		return 0x96;
	}

	/* === Stage 2 (0xa1..0xa5): Host Version/PageSize/VMStats64 & Live Kernel Zone Telemetry (MIG 201, 202, 219, 232, 231) === */
	char kver[516];
	uint32_t kver_cnt = 0u, host_pgsz = 0u;
	x_zero(kver, sizeof(kver));
	if (mig_host_kernel_ver466(hs, rp, kver, &kver_cnt) != 0 ||
	    !x_has_sub(kver, kver_cnt, "Darwin Kernel Version 23.5.0", 28u)) {
		return 0xa1;
	}
	if (mig_host_page_size466(hs, rp, &host_pgsz) != 0 || host_pgsz != 4096u) {
		return 0xa2;
	}

	struct vm_stat64_466 vms64;
	x_zero(&vms64, sizeof(vms64));
	if (mig_host_stat64_vm466(hs, rp, &vms64) != 0 ||
	    vms64.free_count < 10000u || vms64.wire_count < 4000u ||
	    (vms64.active_count + vms64.inactive_count) == 0u ||
	    (vms64.external_page_count + vms64.internal_page_count) == 0u) {
		return 0xa3;
	}

	struct zone_name466 l_zname, bad_zname;
	struct zone_info466 l_zinfo, q_zinfo;
	x_zero(&l_zname, sizeof(l_zname)); x_zero(&bad_zname, sizeof(bad_zname));
	x_zero(&l_zinfo, sizeof(l_zinfo)); x_zero(&q_zinfo, sizeof(q_zinfo));
	if (mig_zone_largest466(hs, rp, &l_zname, &l_zinfo) != 0 ||
	    l_zname.mzn_name[0] == 0 || l_zinfo.mzi_cur_size < 4096ull || l_zinfo.mzi_elem_size == 0ull) {
		return 0xa4;
	}
	memcpy(bad_zname.mzn_name, "msm8909.no_such_zone_466", 24u);
	if (mig_zone_by_name466(hs, rp, &l_zname, &q_zinfo) != 0 ||
	    q_zinfo.mzi_elem_size != l_zinfo.mzi_elem_size || q_zinfo.mzi_cur_size == 0ull ||
	    mig_zone_by_name466(hs, rp, &bad_zname, 0) != 4 /* KERN_INVALID_ARGUMENT */) {
		return 0xa5;
	}

	/* === Stage 3 (0xb1..0xb4): Task/Thread Exception Info (3413, 3460, 3630), Thread Policy (3617, 3618), & thread_switch (-61) === */
	uint32_t exc_p = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 4u, 0u, 0u, &exc_p) != 0 || exc_p == 0u) {
		return 0xb1;
	}
	uint32_t t_ecnt = 0u, t_pobj = 0u, t_robj = 0u, th_ecnt = 0u, th_pobj = 0u, th_robj = 0u;
	int32_t t_beh = 0, th_beh = 0;
	int exc_ok = (mig_task_set_exc466(tk, rp, 0x04u /* EXC_MASK_BAD_INSTRUCTION */, exc_p, 1 /* EXCEPTION_DEFAULT */, 0 /* THREAD_STATE_NONE */) == 0 &&
	              mig_get_exc_info466(tk_read /* TASK_READ_PORT! */, rp, 3460, 0x04u, &t_ecnt, &t_pobj, &t_robj, &t_beh) == 0 &&
	              t_ecnt == 1u && t_pobj != 0u && t_robj != 0u && t_beh == 1 &&
	              mig_get_exc_info466(th, rp, 3630, 0x04u, &th_ecnt, &th_pobj, &th_robj, &th_beh) == 0 &&
	              th_ecnt <= 1u);
	int clr_exc = mig_task_set_exc466(tk, rp, 0x04u, 0u /* MACH_PORT_NULL */, 1, 0);
	(void)xsys_mach_port_destruct_guarded(tk, exc_p, -1, 0u, 0u);
	if (!exc_ok || clr_exc != 0) {
		return 0xb2;
	}

	int32_t ext_ts = -1, prec_rd = -1;
	uint32_t ext_def = 0u, prec_def = 1u;
	if (mig_thread_policy_get1_466(th, rp, 1u /* THREAD_EXTENDED_POLICY */, 1u, &ext_ts, &ext_def) != 0 || ext_ts != 1 ||
	    mig_thread_policy_set1_466(th, rp, 3u /* THREAD_PRECEDENCE_POLICY */, 5) != 0 ||
	    mig_thread_policy_get1_466(th, rp, 3u /* THREAD_PRECEDENCE_POLICY */, 0u, &prec_rd, &prec_def) != 0 || prec_rd != 5 || prec_def != 0u ||
	    mig_thread_policy_set1_466(th, rp, 3u, 0) != 0) {
		return 0xb3;
	}

	uint64_t sw_t0 = xsys_mach_absolute_time();
	if (xsys_thread_switch_trap466(0u, 0 /* SWITCH_OPTION_NONE */, 0u) != 0 ||
	    xsys_thread_switch_trap466(0u, 1 /* SWITCH_OPTION_DEPRESS */, 1u) != 0 ||
	    xsys_thread_switch_trap466(0u, 2 /* SWITCH_OPTION_WAIT */, 1u) != 0 ||
	    xsys_mach_absolute_time() <= sw_t0) {
		return 0xb4;
	}

	/* === Stage 4 (0xc1..0xc5): open_dprotected_np (216), setattrlist (221), vfs_purge (455), shared_region_check_np (294), __pthread_canceled (333), __mach_bridge_remote_time (531), & fork __disable_threadsignal (331) + waitid_nocancel (416) === */
	(void)xsys_unlinkat446(-2, "/tmp/dp466.dat", 0);
	if (xsys_open_dprotected_np466("/tmp/dp466.dat", 0x0602 /* O_RDWR|O_CREAT|O_TRUNC */, 4 /* CLASS_D */, 0x0004 /* O_DP_AUTHENTICATE */, 0644) != -22 /* -EINVAL */) {
		return 0xc1;
	}
	int dpfd = xsys_open_dprotected_np466("/tmp/dp466.dat", 0x0602, 4 /* PROTECTION_CLASS_D */, 0, 0644);
	if (dpfd < 0 || xsys_write(dpfd, "OPEN_DPROTECTED_SETATTRLIST_466_OK!!", 36u) != 36) {
		if (dpfd >= 0) xsys_close(dpfd);
		return 0xc1;
	}
	xsys_close(dpfd);

	struct attrlist466 sal, gal, cal;
	x_zero(&sal, sizeof(sal)); x_zero(&gal, sizeof(gal)); x_zero(&cal, sizeof(cal));
	sal.bitmapcount = 5u;
	sal.commonattr = 0x00000400u /* MODTIME */ | 0x00020000u /* ACCESSMASK */ | 0x00040000u /* FLAGS */;
	#pragma pack(push, 4)
	struct { uint32_t tv_sec, tv_nsec, mode, flags; } sbuf = { 0x66466466u, 0u, 0640u, 0x00000002u /* UF_IMMUTABLE */ };
	struct { uint32_t len, objtype, tv_sec, tv_nsec, mode, flags; uint64_t dlen; uint32_t pad[4]; } gbuf;
	#pragma pack(pop)
	x_zero(&gbuf, sizeof(gbuf));
	gal.bitmapcount = 5u;
	gal.commonattr = 0x00000008u /* OBJTYPE */ | 0x00000400u /* MODTIME */ | 0x00020000u /* ACCESSMASK */ | 0x00040000u /* FLAGS */;
	gal.fileattr = 0x00000200u /* DATALENGTH */;
	cal.bitmapcount = 5u;
	cal.commonattr = 0x00040000u /* FLAGS */;
	uint32_t clr_fl = 0u;

	int attr_ok = (xsys_setattrlist466("/tmp/dp466.dat", &sal, &sbuf, 16u, 0u) == 0 &&
	               xsys_seteuid466(501u) == 0 &&
	               xsys_vfs_purge466() == -1 /* -EPERM when non-superuser */ &&
	               xsys_seteuid466(0u) == 0 &&
	               xsys_getattrlistat462(-2 /* AT_FDCWD */, "/tmp/dp466.dat", &gal, &gbuf, sizeof(gbuf), 0u) == 0 &&
	               gbuf.len == 32u && gbuf.objtype == 1u /* VREG */ &&
	               gbuf.tv_sec == 0x66466466u && (gbuf.mode & 07777u) == 0640u &&
	               gbuf.flags == 0x00000002u && gbuf.dlen == 36ull &&
	               xsys_open_dprotected_np466("/tmp/dp466.dat", 0x0002 /* O_RDWR */, 4, 0, 0) == -1 /* -EPERM while UF_IMMUTABLE */ &&
	               xsys_setattrlist466("/tmp/dp466.dat", &cal, &clr_fl, 4u, 0u) == 0);
	(void)xsys_unlinkat446(-2, "/tmp/dp466.dat", 0);
	if (!attr_ok) {
		return 0xc2;
	}

	uint64_t sr_base = 0ull;
	if (xsys_shared_region_check466(&sr_base) != -22 /* -EINVAL: no shared region mapped */ ||
	    xsys_shared_region_check466((void *)0xffffffffu /* DYLD_VM_END_MWL */) != 0) {
		return 0xc3;
	}

	if (xsys_pthread_canceled466(0 /* check canceled */) != -22 /* -EINVAL */ ||
	    xsys_pthread_canceled466(2 /* disable cancelpt */) != 0 ||
	    xsys_pthread_canceled466(1 /* enable cancelpt */) != 0 ||
	    xsys_mach_bridge_rtime466(sw_t0) != sw_t0 ||
	    xsys_mach_bridge_rtime466(0x4660dead1234beefull) != 0x4660dead1234beefull) {
		return 0xc4;
	}

	int32_t is_ch = 0;
	int wcpid = xsys_fork_pair453(&is_ch);
	if (is_ch) {
		int drc = xsys_disable_threadsignal466(1);
		xsys_exit453(drc == 0 ? 0x58 : 0x59);
	}
	if (wcpid <= 0) return 0xc5;
	struct user32_siginfo466 si_peek, si_reap, si_empty;
	x_zero(&si_peek, sizeof(si_peek)); x_zero(&si_reap, sizeof(si_reap)); x_zero(&si_empty, sizeof(si_empty));
	if (xsys_waitid_nocancel466(1 /* P_PID */, (uint32_t)wcpid, &si_peek, 0x24 /* WEXITED | WNOWAIT */) != 0 ||
	    si_peek.si_signo != 20 /* SIGCHLD */ || si_peek.si_code != 1 /* CLD_EXITED */ ||
	    si_peek.si_pid != wcpid || si_peek.si_status != 0x58 ||
	    xsys_waitid_nocancel466(1 /* P_PID */, (uint32_t)wcpid, &si_reap, 0x04 /* WEXITED */) != 0 ||
	    si_reap.si_pid != wcpid || si_reap.si_status != 0x58 ||
	    xsys_waitid_nocancel466(1 /* P_PID */, (uint32_t)wcpid, &si_empty, 0x04 /* WEXITED */) != -10 /* -ECHILD */) {
		return 0xc5;
	}

	/* === Stage 5 (0xd8..0xdd): 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Emerald-Mint Band 288..310 (0x07f0) + XPC1 "DZ466" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker466, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(288u, 310u, 0x07f0u /* Emerald-Mint */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4660beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4661;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4662 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0xdb;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "DBGZONE_466", 11u)) {
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xdc;
	struct cf_kv466 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "page_sz";  kvs[0].vtype = 1u; kvs[0].u64_val = (uint64_t)host_pgsz;
	kvs[1].key = "status";   kvs[1].vtype = 2u; kvs[1].ptr_val = "DZ466"; kvs[1].ptr_len = 5u;
	kvs[2].key = "vm_pages"; kvs[2].vtype = 1u; kvs[2].u64_val = (uint64_t)(vms64.free_count + vms64.active_count + vms64.wire_count);
	kvs[3].key = "wq_xor";   kvs[3].vtype = 1u; kvs[3].u64_val = (uint64_t)g_plug_xor;
	kvs[4].key = "zone_kb";  kvs[4].vtype = 1u; kvs[4].u64_val = (l_zinfo.mzi_cur_size >> 10);
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4663;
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
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 4000u) != 0 || ack_rx.id != 0x4664) return 0xdd;

	(void)xsys_mach_port_dealloc(tk, tk_read);
	(void)xsys_mach_port_dealloc(tk, gport);
	(void)xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4660beefu, 0u);
	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x8f;
}
