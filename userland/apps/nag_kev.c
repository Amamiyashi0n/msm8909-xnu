/*
 * Milestone #463: userland/apps/nag_kev.c (/tmp/nag_kev463, armv7k MH_PIE, 0 blx, exit 0x8c)
 * 1. Darwin Network Agent Control Plane (PF_SYSTEM / SYSPROTO_CONTROL "com.apple.net.netagent"),
 *    Token Bucket (ADD_TOKEN=21, FLUSH_TOKENS=22, TOKEN_COUNT=23), Userland Bidirectional Activation
 *    (SYS_netagent_trigger=490 -> 40 B NETAGENT_MESSAGE_TYPE_TRIGGER), Interface Agent Attachment &
 *    2-Pass Data Inspection (SIOCAIFAGENTID / SIOCGIFAGENTIDS32 / SIOCGIFAGENTDATA32 / SIOCDIFAGENTID),
 *    Real-Time Kernel Event Bus (PF_SYSTEM / SYSPROTO_EVENT, SIOCSKEVFILT/SIOCGKEVFILT, KEV_NETAGENT_SUBCLASS=9),
 *    & Direct Kernel Policy Matcher (SYS_necp_match_policy=460)
 * 2. Mach Port Attributes & Asynchronous Kernel Notifications (MIG 3217 mach_port_get_attributes_from_user,
 *    3218 mach_port_set_attributes, 3213 mach_port_request_notification for MACH_NOTIFY_NO_SENDERS=70 &
 *    MACH_NOTIFY_DEAD_NAME=72 with atomic previous-right replacement)
 * 3. Mach Recursive VM Region & Bulk Per-Page Disposition Query (MIG 4815 mach_vm_region_recurse &
 *    4820 mach_vm_page_range_query across selective 4-page fault/dirty pattern 0b0101)
 * 4. Darwin 23 Anti-PID-Reuse Extended Process Introspection (SYS_proc_info_extended_id=545 with
 *    PIF_COMPARE_IDVERSION=0x1 & PIF_COMPARE_UNIQUEID=0x2 across live fork child EXIT:00000053) +
 *    Data-Protected Guarded FD & FD-Based Structured Attributes (SYS_guarded_open_dprotected_np=484,
 *    SYS_fsetattrlist=229, SYS_fgetattrlist=228)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Neon Emerald-Spring Band 276..298 (0x07f3) + XPC1 "NK463"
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
struct mig_hdr463 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct sockaddr_ctl463 {
	uint8_t  sc_len, sc_family;
	uint16_t ss_sysaddr;
	uint32_t sc_id;
	uint32_t sc_unit;
	uint32_t sc_reserved[5];
};

struct kev_request463 {
	uint32_t vendor_code;
	uint32_t kev_class;
	uint32_t kev_subclass;
};

struct kern_event_hdr463 {
	uint32_t total_size;
	uint32_t vendor_code;
	uint32_t kev_class;
	uint32_t kev_subclass;
	uint32_t id;
	uint32_t event_code;
};

struct netagent_pkt463 {
	uint8_t  netagent_uuid[16];
	char     netagent_domain[32];
	char     netagent_type[32];
	char     netagent_desc[128];
	uint32_t netagent_flags;
	uint32_t netagent_data_size;
	uint8_t  netagent_data[16];
};

struct netagent_trig_pkt463 {
	uint8_t  message_type;
	uint8_t  message_flags;
	uint16_t _pad2;
	uint32_t message_id;
	uint32_t message_error;
	uint32_t message_payload_length;
	uint32_t trigger_flags;
	int32_t  trigger_pid;
	uint8_t  trigger_proc_uuid[16];
};

struct if_agentidreq463 {
	char    ifar_name[16];
	uint8_t ifar_uuid[16];
};

struct if_agentidsreq32_463 {
	char     ifar_name[16];
	uint32_t ifar_count;
	uint32_t ifar_uuids;
};

struct netagent_req32_463 {
	uint8_t  netagent_uuid[16];
	char     netagent_domain[32];
	char     netagent_type[32];
	char     netagent_desc[128];
	uint32_t netagent_flags;
	uint32_t netagent_data_size;
	uint32_t netagent_data;
};

struct attrlist463 {
	uint16_t bitmapcount;
	uint16_t reserved;
	uint32_t commonattr;
	uint32_t volattr;
	uint32_t dirattr;
	uint32_t fileattr;
	uint32_t forkattr;
};

struct cf_kv463 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

struct proc_uniqid463 {
	uint8_t  p_uuid[16];
	uint64_t p_uniqueid;
	uint64_t p_puniqueid;
	int32_t  p_idversion;
	uint32_t p_reserve2;
	uint64_t p_reserve3;
	uint64_t p_reserve4;
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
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
extern int xsys_read(int fd, void *buf, uint32_t len);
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

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_recv448(int s, void *buf, uint32_t len, int flags);
extern int xsys_fgetattrlist(int fd, const void *alist, void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_guarded_write(int fd, const uint64_t *guard, const void *buf, uint32_t nbyte);
extern int xsys_guarded_close(int fd, const uint64_t *guard);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_pipe450(int fds[2]);
extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern void xsys_exit453(int code);

extern int xsys_fsetattrlist463(int fd, const void *alist, const void *abuf, uint32_t bsz, uint32_t opts);
extern int xsys_necp_match_policy463(const void *params, uint32_t plen, void *res);
extern int xsys_guarded_open_dprot463(const char *path, const uint64_t *guard, uint32_t gflags, int flags, int dpclass, int dpflags, int mode);
extern int xsys_netagent_trigger463(const void *uuid, uint32_t uuidlen);
extern int xsys_proc_info_extid463(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t flags, uint64_t ext_id, uint64_t arg, void *buf, int32_t bufsz);

static volatile uint32_t g_ctor463 = 0u;
__attribute__((constructor, used))
static void nagkev463_ctor(void) {
	g_ctor463 = xsys_step_order(2u) + 0x46300000u;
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

static void x_zero(void *p, uint32_t n) { memset(p, 0, n); }

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a;
	const uint8_t *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a != *b) return 0; a++; b++; }
	return (*a == 0 && *b == 0);
}

static void x_strcpy(char *dst, const char *src, uint32_t cap) {
	if (!dst || cap == 0u) return;
	uint32_t i = 0u;
	while (src[i] && i + 1u < cap) { dst[i] = src[i]; i++; }
	dst[i] = 0;
}

static uint32_t necp_put_tlv463(uint8_t *dst, uint32_t off, uint8_t type, const void *val, uint32_t len) {
	dst[off + 0u] = type;
	memcpy(dst + off + 1u, &len, 4u);
	if (len > 0u && val) memcpy(dst + off + 5u, val, len);
	return off + 5u + len;
}

static void atomic_or463(volatile uint32_t *p, uint32_t bits) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(p) : "memory");
		next = old | bits;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(p), "r"(next) : "memory");
	} while (st != 0u);
}

/* Pure ARM indirect call without blx r* */
static __attribute__((noinline)) uint32_t call_plug_u32x2_463(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile(
		"adr lr, 1f\n\t"
		"bx r12\n\t"
		"1:\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r12)
		:
		: "r2", "r3", "lr", "memory", "cc"
	);
	return r0;
}

static int mig_rpc463(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rp, int32_t exp_id) {
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rp, 3000u) != 0) return -2;
	const struct mig_hdr463 *rh = (const struct mig_hdr463 *)rep;
	if (rh->id != exp_id) return -3;
	return 0;
}

/* MIG 3217: mach_port_get_attributes_from_user */
static int mig_port_get_attr463(uint32_t tk, uint32_t rp, uint32_t name, int32_t flavor, uint32_t req_cnt, uint32_t *out_w, uint32_t *out_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr463 h; uint32_t ndr[2]; uint32_t name; int32_t flavor; uint32_t cnt; } req;
	struct { struct mig_hdr463 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint32_t w[17]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 44u; req.h.remote = tk; req.h.local = rp; req.h.id = 3217;
	req.ndr[1] = 1u; req.name = name; req.flavor = flavor; req.cnt = req_cnt;
	if (mig_rpc463(&req, 44u, &rep, sizeof(rep), rp, 3317) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	if (rep.cnt > 17u) return -2;
	for (uint32_t i = 0u; i < rep.cnt; i++) out_w[i] = rep.w[i];
	if (out_cnt) *out_cnt = rep.cnt;
	return 0;
}

/* MIG 3218: mach_port_set_attributes */
static int mig_port_set_attr463(uint32_t tk, uint32_t rp, uint32_t name, int32_t flavor, const uint32_t *words, uint32_t cnt) {
	if (cnt > 17u) return -1;
	#pragma pack(push, 4)
	struct { struct mig_hdr463 h; uint32_t ndr[2]; uint32_t name; int32_t flavor; uint32_t cnt; uint32_t w[17]; } req;
	struct { struct mig_hdr463 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	uint32_t ssz = 44u + 4u * cnt;
	req.h.bits = 19u | (21u << 8); req.h.size = ssz; req.h.remote = tk; req.h.local = rp; req.h.id = 3218;
	req.ndr[1] = 1u; req.name = name; req.flavor = flavor; req.cnt = cnt;
	for (uint32_t i = 0u; i < cnt; i++) req.w[i] = words[i];
	if (mig_rpc463(&req, ssz, &rep, sizeof(rep), rp, 3318) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3213: mach_port_request_notification */
static int mig_port_req_notif463(uint32_t tk, uint32_t rp, uint32_t target, int32_t msgid, uint32_t sync, uint32_t notify_port, uint32_t *out_prev) {
	#pragma pack(push, 4)
	struct {
		struct mig_hdr463 h;
		uint32_t desc_cnt;
		uint32_t np_name, np_pad1;
		uint16_t np_pad2;
		uint8_t  np_disp, np_type;
		uint32_t ndr[2];
		uint32_t target;
		int32_t  msgid;
		uint32_t sync;
	} req;
	struct {
		struct mig_hdr463 h;
		uint32_t w[8];
		uint8_t  tr[32];
	} rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8);
	req.h.size = 60u;
	req.h.remote = tk;
	req.h.local = rp;
	req.h.id = 3213;
	req.desc_cnt = 1u;
	req.np_name = notify_port;
	req.np_disp = 21u /* MAKE_SEND_ONCE */;
	req.np_type = 0u /* MACH_MSG_PORT_DESCRIPTOR */;
	req.ndr[1] = 1u;
	req.target = target;
	req.msgid = msgid;
	req.sync = sync;
	if (mig_rpc463(&req, 60u, &rep, sizeof(rep), rp, 3313) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u) {
		return (int)rep.w[2];
	}
	if (rep.w[0] != 1u) return -2;
	if (out_prev) *out_prev = rep.w[1];
	return 0;
}

/* MIG 4815: mach_vm_region_recurse (32-bit armv7k kernel mach_vm_*_t = uint32_t -> 44 B req) */
static int mig_vm_region_recurse463(uint32_t tk, uint32_t rp, uint32_t *inout_addr, uint32_t *out_sz, uint32_t *inout_depth, uint32_t out_info[19]) {
	#pragma pack(push, 4)
	struct { struct mig_hdr463 h; uint32_t ndr[2]; uint32_t addr, depth, cnt; } req;
	struct { struct mig_hdr463 h; uint32_t ndr[2]; int32_t rc; uint32_t addr, sz, depth, cnt; uint32_t info[19]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 44u; req.h.remote = tk; req.h.local = rp; req.h.id = 4815;
	req.ndr[1] = 1u; req.addr = *inout_addr; req.depth = *inout_depth; req.cnt = 19u;
	if (mig_rpc463(&req, 44u, &rep, sizeof(rep), rp, 4915) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	if (rep.cnt < 19u) return -2;
	*inout_addr = rep.addr;
	*out_sz = rep.sz;
	*inout_depth = rep.depth;
	for (uint32_t i = 0u; i < 19u; i++) out_info[i] = rep.info[i];
	return 0;
}

/* MIG 4820: mach_vm_page_range_query (32-bit armv7k kernel mach_vm_*_t = uint32_t -> 48 B req) */
static int mig_vm_page_range_query463(uint32_t tk, uint32_t rp, uint32_t addr, uint32_t sz, int32_t *disp_buf, uint32_t *inout_cnt) {
	#pragma pack(push, 4)
	struct { struct mig_hdr463 h; uint32_t ndr[2]; uint32_t addr, sz, disp_ptr, disp_cnt; } req;
	struct { struct mig_hdr463 h; uint32_t ndr[2]; int32_t rc; uint32_t disp_cnt; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 48u; req.h.remote = tk; req.h.local = rp; req.h.id = 4820;
	req.ndr[1] = 1u; req.addr = addr; req.sz = sz;
	req.disp_ptr = (uint32_t)disp_buf;
	req.disp_cnt = *inout_cnt;
	if (mig_rpc463(&req, 48u, &rep, sizeof(rep), rp, 4920) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	*inout_cnt = rep.disp_cnt;
	return 0;
}

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static void wq_worker463(uint32_t slot) {
	if (slot >= 4u) return;
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4630u + slot;
	uint32_t b = 0xd463u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_463(fn, a, b);
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
	} while (st != 0u);
	atomic_or463(&g_done_mask, (1u << slot));
}

int main(int argc, char **argv) {
	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (g_ctor463 != 0x46300003u || self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;
	if (argc < 2 || !x_streq(argv[1], "--nagkev-463")) return 0xd0;

	/* === 1. Darwin Network Agent Control Plane, netagent_trigger (490), lo0 Attachment, PF_SYSTEM Event Bus & necp_match_policy (460) === */
	int kev_fd = xsys_socket442(32 /* PF_SYSTEM */, 3 /* SOCK_RAW */, 1 /* SYSPROTO_EVENT */);
	int ctl_fd = xsys_socket442(32 /* PF_SYSTEM */, 2 /* SOCK_DGRAM */, 2 /* SYSPROTO_CONTROL */);
	int udp_fd = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (kev_fd < 0 || ctl_fd < 0 || udp_fd < 0) {
		if (kev_fd >= 0) xsys_close(kev_fd);
		if (ctl_fd >= 0) xsys_close(ctl_fd);
		if (udp_fd >= 0) xsys_close(udp_fd);
		return 0xd1;
	}
	(void)xsys_fcntl442(kev_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct kev_request463 kfilt_in = { 1u /* KEV_VENDOR_APPLE */, 1u /* KEV_NETWORK_CLASS */, 9u /* KEV_NETAGENT_SUBCLASS */ };
	struct kev_request463 kfilt_out = { 0u, 0u, 0u };
	if (xsys_ioctl442(kev_fd, 0x800c6502u /* SIOCSKEVFILT */, &kfilt_in) != 0 ||
	    xsys_ioctl442(kev_fd, 0x400c6503u /* SIOCGKEVFILT */, &kfilt_out) != 0 ||
	    kfilt_out.vendor_code != 1u || kfilt_out.kev_class != 1u || kfilt_out.kev_subclass != 9u) {
		xsys_close(udp_fd); xsys_close(ctl_fd); xsys_close(kev_fd);
		return 0xd1;
	}

	uint8_t cinfo[100];
	x_zero(cinfo, sizeof(cinfo));
	x_strcpy((char *)(cinfo + 4), "com.apple.net.netagent", 96u);
	uint32_t na_ctl_id = 0u;
	if (xsys_ioctl442(ctl_fd, 0xc0644e03u /* CTLIOCGINFO */, cinfo) != 0) {
		xsys_close(udp_fd); xsys_close(ctl_fd); xsys_close(kev_fd);
		return 0xd1;
	}
	memcpy(&na_ctl_id, cinfo, 4u);
	if (na_ctl_id == 0u) {
		xsys_close(udp_fd); xsys_close(ctl_fd); xsys_close(kev_fd);
		return 0xd1;
	}

	struct sockaddr_ctl463 sc;
	x_zero(&sc, sizeof(sc));
	sc.sc_len = 32u;
	sc.sc_family = 32u /* AF_SYSTEM */;
	sc.ss_sysaddr = 2u /* AF_SYS_CONTROL */;
	sc.sc_id = na_ctl_id;
	sc.sc_unit = 0u;
	if (xsys_connect443(ctl_fd, &sc, sizeof(sc)) != 0) {
		xsys_close(udp_fd); xsys_close(ctl_fd); xsys_close(kev_fd);
		return 0xd1;
	}
	(void)xsys_fcntl442(ctl_fd, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	const uint8_t ag_uuid[16] = {
		0x46u, 0x30u, 0xa1u, 0xb2u, 0xc3u, 0xd4u, 0x4eu, 0xa7u,
		0x91u, 0x23u, 0x45u, 0x67u, 0x89u, 0xabu, 0x04u, 0x63u
	};
	struct netagent_pkt463 ag;
	x_zero(&ag, sizeof(ag));
	memcpy(ag.netagent_uuid, ag_uuid, 16u);
	x_strcpy(ag.netagent_domain, "AppleNet463", sizeof(ag.netagent_domain));
	x_strcpy(ag.netagent_type, "PacketTunnel", sizeof(ag.netagent_type));
	x_strcpy(ag.netagent_desc, "MSM8909 XNU NetAgent 463", sizeof(ag.netagent_desc));
	ag.netagent_flags = 0x0001u | 0x0008u | 0x0010u; /* REGISTERED | USER_ACTIVATED | VOLUNTARY (inactive so trigger fires) */
	ag.netagent_data_size = 16u;
	memcpy(ag.netagent_data, "NAG463_TUN_CFG!", 16u);

	uint32_t tcnt = 0u, l4 = 4u, dummy0 = 0u;
	struct netagent_trig_pkt463 trig_rx;
	x_zero(&trig_rx, sizeof(trig_rx));
	int nag_ok = 0;
	if (sizeof(ag) == 232u &&
	    xsys_setsockopt443(ctl_fd, 2 /* SYSPROTO_CONTROL */, 1 /* REGISTER */, &ag, sizeof(ag)) == 0 &&
	    xsys_setsockopt443(ctl_fd, 2, 21 /* ADD_TOKEN */, "TKN463_ALPHA", 12u) == 0 &&
	    xsys_setsockopt443(ctl_fd, 2, 21 /* ADD_TOKEN */, "TKN463_BETA!", 12u) == 0 &&
	    xsys_getsockopt450(ctl_fd, 2, 23 /* TOKEN_COUNT */, &tcnt, &l4) == 0 && tcnt == 2u &&
	    xsys_setsockopt443(ctl_fd, 2, 22 /* FLUSH_TOKENS */, &dummy0, 4u) == 0 &&
	    xsys_getsockopt450(ctl_fd, 2, 23 /* TOKEN_COUNT */, &tcnt, &l4) == 0 && tcnt == 0u &&
	    xsys_setsockopt443(ctl_fd, 2, 21 /* ADD_TOKEN */, "TKN463_LIVE!", 12u) == 0 &&
	    xsys_getsockopt450(ctl_fd, 2, 23 /* TOKEN_COUNT */, &tcnt, &l4) == 0 && tcnt == 1u &&
	    xsys_netagent_trigger463(ag_uuid, 4u) == -34 /* -ERANGE */ &&
	    xsys_netagent_trigger463(ag_uuid, 16u) == 0 &&
	    xsys_recv448(ctl_fd, &trig_rx, sizeof(trig_rx), 0) == 40 &&
	    trig_rx.message_type == 5u /* NETAGENT_MESSAGE_TYPE_TRIGGER */ &&
	    trig_rx.message_payload_length == 24u &&
	    trig_rx.trigger_flags == 1u /* NETAGENT_TRIGGER_FLAG_USER */ &&
	    trig_rx.trigger_pid == self_pid) {
		ag.netagent_flags |= 0x0002u /* NETAGENT_FLAG_ACTIVE */;
		struct if_agentidreq463 ifar;
		x_zero(&ifar, sizeof(ifar));
		x_strcpy(ifar.ifar_name, "lo0", sizeof(ifar.ifar_name));
		memcpy(ifar.ifar_uuid, ag_uuid, 16u);

		uint8_t id_list[8][16];
		x_zero(id_list, sizeof(id_list));
		struct if_agentidsreq32_463 ids_req;
		x_zero(&ids_req, sizeof(ids_req));
		x_strcpy(ids_req.ifar_name, "lo0", sizeof(ids_req.ifar_name));
		ids_req.ifar_count = 8u;
		ids_req.ifar_uuids = (uint32_t)id_list;

		struct netagent_req32_463 dreq;
		uint8_t out_adata[16];
		x_zero(&dreq, sizeof(dreq));
		x_zero(out_adata, sizeof(out_adata));
		memcpy(dreq.netagent_uuid, ag_uuid, 16u);

		if (xsys_setsockopt443(ctl_fd, 2, 3 /* UPDATE */, &ag, sizeof(ag)) == 0 &&
		    xsys_ioctl442(udp_fd, 0xc02069a5u /* SIOCAIFAGENTID */, &ifar) == 0 &&
		    xsys_ioctl442(udp_fd, 0xc01869a7u /* SIOCGIFAGENTIDS32 */, &ids_req) == 0 &&
		    ids_req.ifar_count >= 1u &&
		    xsys_ioctl442(udp_fd, 0xc0dc69a8u /* SIOCGIFAGENTDATA32 (pass 1: size) */, &dreq) == 0 &&
		    dreq.netagent_data_size == 16u &&
		    (dreq.netagent_flags & 0x000bu) == 0x000bu) {
			int saw_on_lo0 = 0;
			for (uint32_t i = 0u; i < ids_req.ifar_count && i < 8u; i++) {
				if (x_memeq(id_list[i], ag_uuid, 16u)) saw_on_lo0 = 1;
			}
			dreq.netagent_data = (uint32_t)out_adata;
			if (saw_on_lo0 &&
			    xsys_ioctl442(udp_fd, 0xc0dc69a8u /* SIOCGIFAGENTDATA32 (pass 2: data) */, &dreq) == 0 &&
			    x_streq(dreq.netagent_domain, "AppleNet463") &&
			    x_streq(dreq.netagent_type, "PacketTunnel") &&
			    x_memeq(out_adata, "NAG463_TUN_CFG!", 16u) &&
			    xsys_ioctl442(udp_fd, 0xc02069a6u /* SIOCDIFAGENTID */, &ifar) == 0) {
				nag_ok = 1;
			}
		} else {
			(void)xsys_ioctl442(udp_fd, 0xc02069a6u /* SIOCDIFAGENTID */, &ifar);
		}
	}
	xsys_close(ctl_fd); /* triggers KEV_NETAGENT_UNREGISTERED */
	xsys_close(udp_fd);

	uint32_t kev_mask = 0u;
	for (uint32_t k = 0u; k < 32u; k++) {
		uint8_t kbuf[128];
		x_zero(kbuf, sizeof(kbuf));
		int kn = xsys_recv448(kev_fd, kbuf, sizeof(kbuf), 0);
		if (kn < 40) break;
		const struct kern_event_hdr463 *kh = (const struct kern_event_hdr463 *)kbuf;
		if (kh->vendor_code == 1u && kh->kev_class == 1u && kh->kev_subclass == 9u &&
		    kh->event_code >= 1u && kh->event_code <= 4u &&
		    x_memeq(kbuf + 24u, ag_uuid, 16u)) {
			kev_mask |= (1u << (kh->event_code - 1u));
		}
	}
	xsys_close(kev_fd);
	if (!nag_ok || kev_mask != 0x0fu) return 0xd1;

	/* Direct SYS_necp_match_policy (460) TLV evaluation */
	uint8_t nparams[128], nres[512];
	x_zero(nparams, sizeof(nparams)); x_zero(nres, sizeof(nres));
	uint32_t noff = 0u;
	uint16_t ip_proto = 6u /* IPPROTO_TCP */;
	uint8_t raddr[29];
	x_zero(raddr, sizeof(raddr));
	raddr[0] = 32u; raddr[1] = 16u; raddr[2] = 2u; raddr[3] = 0x39u; raddr[4] = 0x26u; /* 14630 */
	raddr[5] = 127u; raddr[8] = 1u;
	noff = necp_put_tlv463(nparams, noff, 3u /* DOMAIN */, "xnu463.local", 13u);
	noff = necp_put_tlv463(nparams, noff, 9u /* BOUND_INTERFACE */, "lo0", 4u);
	noff = necp_put_tlv463(nparams, noff, 11u /* IP_PROTOCOL */, &ip_proto, 2u);
	noff = necp_put_tlv463(nparams, noff, 13u /* REMOTE_ADDR */, raddr, sizeof(raddr));
	uint32_t routed_if = 0u;
	if (xsys_necp_match_policy463(0, 0u, nres) != -22 /* -EINVAL */ ||
	    xsys_necp_match_policy463(nparams, noff, nres) != 0) {
		return 0xe4;
	}
	memcpy(&routed_if, nres + 44u /* routed_interface_index */, 4u);
	if (routed_if == 0u) return 0xe5;

	/* === 2. Mach Port Attributes (3217/3218) & Asynchronous Notifications (3213: NO_SENDERS=70 & DEAD_NAME=72) === */
	uint32_t tport = 0u, nport = 0u, dport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 5u, 0u, 0u, &tport) != 0 || tport == 0u ||
	    xsys_mach_port_construct_guarded(tk, 0x02u /* QLIMIT */, 8u, 0u, 0u, &nport) != 0 || nport == 0u) {
		return 0xd2;
	}
	uint32_t pattr[17], pcnt = 0u, new_qlim = 13u, prev1 = 0xffffffffu, prev2 = 0u;
	x_zero(pattr, sizeof(pattr));
	if (mig_port_get_attr463(tk, rp, tport, 1 /* LIMITS_INFO */, 1u, pattr, &pcnt) != 0 || pcnt != 1u || pattr[0] != 5u ||
	    mig_port_set_attr463(tk, rp, tport, 1 /* LIMITS_INFO */, &new_qlim, 1u) != 0 ||
	    mig_port_get_attr463(tk, rp, tport, 2 /* RECEIVE_STATUS */, 10u, pattr, &pcnt) != 0 ||
	    pcnt != 10u || pattr[3] /* mps_qlimit */ != 13u || pattr[6] /* mps_srights */ != 1u || pattr[8] /* mps_nsrequest */ != 0u) {
		return 0xd2;
	}
	if (mig_port_req_notif463(tk, rp, tport, 70 /* MACH_NOTIFY_NO_SENDERS */, 1u, nport, &prev1) != 0 || prev1 != 0u ||
	    mig_port_get_attr463(tk, rp, tport, 2 /* RECEIVE_STATUS */, 10u, pattr, &pcnt) != 0 || pattr[8] != 1u ||
	    mig_port_req_notif463(tk, rp, tport, 70 /* replace active request */, 1u, nport, &prev2) != 0 || prev2 == 0u) {
		return 0xd2;
	}
	/* Deallocating replaced send-once right prev2 fires authentic MACH_NOTIFY_SEND_ONCE (id=71) */
	if (xsys_mach_port_dealloc(tk, prev2) != 0) return 0xd2;
	struct { struct mig_hdr463 h; uint32_t ndr[2]; uint32_t val; uint8_t tr[32]; } nmsg;
	x_zero(&nmsg, sizeof(nmsg));
	uint32_t notif_mask = 0u;
	if (xsys_mach_msg(&nmsg, 0x102u, 0u, sizeof(nmsg), nport, 1000u) == 0 &&
	    nmsg.h.id == 71 /* MACH_NOTIFY_SEND_ONCE */) {
		notif_mask |= 4u;
	}

	/* Drop sole send right on tport -> fires authentic kernel MACH_NOTIFY_NO_SENDERS (id=70) */
	if (xsys_mach_port_dealloc(tk, tport) != 0) return 0xd2;
	x_zero(&nmsg, sizeof(nmsg));
	if (xsys_mach_msg(&nmsg, 0x102u, 0u, sizeof(nmsg), nport, 1000u) == 0 &&
	    nmsg.h.id == 70 /* MACH_NOTIFY_NO_SENDERS */ && nmsg.val >= 1u) {
		notif_mask |= 1u;
	}
	(void)xsys_mach_port_destruct_guarded(tk, tport, 0, 0u, 0u);

	/* Register MACH_NOTIFY_DEAD_NAME (id=72) on dport, destroy receive right -> fires DEAD_NAME notification */
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 4u, 0u, 0u, &dport) != 0 || dport == 0u) return 0xd2;
	uint32_t prev_dn = 0xffffffffu, dn_sz = 0u;
	if (mig_port_req_notif463(tk, rp, dport, 72 /* MACH_NOTIFY_DEAD_NAME */, 1u, nport, &prev_dn) != 0 || prev_dn != 0u ||
	    mig_port_get_attr463(tk, rp, dport, 3 /* DNREQUESTS_SIZE */, 1u, &dn_sz, &pcnt) != 0 || dn_sz == 0u) {
		return 0xd2;
	}
	if (xsys_mach_port_destruct_guarded(tk, dport, 0 /* keep user send right -> turns into DEAD_NAME */, 0u, 0u) != 0) return 0xd2;
	x_zero(&nmsg, sizeof(nmsg));
	if (xsys_mach_msg(&nmsg, 0x102u, 0u, sizeof(nmsg), nport, 1000u) == 0 &&
	    nmsg.h.id == 72 /* MACH_NOTIFY_DEAD_NAME */ && nmsg.val == dport) {
		notif_mask |= 2u;
	}
	/* MACH_NOTIFY_DEAD_NAME adds an extra dead-name uref; deallocate remaining dead-name urefs cleanly */
	(void)xsys_mach_port_dealloc(tk, dport);
	(void)xsys_mach_port_dealloc(tk, dport);
	(void)xsys_mach_port_destruct_guarded(tk, nport, 0, 0u, 0u);
	if (notif_mask != 7u) return 0xd2;

	/* === 3. Mach Recursive VM Region (4815) & Bulk Per-Page Disposition Query (4820) === */
	uint32_t q_va = 0u;
	if (xsys_vm_allocate(tk, &q_va, 16384u /* 4 pages */) != 0 || q_va == 0u) return 0xd3;
	*(volatile uint32_t *)(q_va + 0u)    = 0x4630aa00u; /* fault + dirty page 0 */
	*(volatile uint32_t *)(q_va + 8192u) = 0x4630cc02u; /* fault + dirty page 2; leave pages 1 & 3 unfaulted */

	uint32_t r_addr = q_va, r_sz = 0u, d_cnt = 4u;
	uint32_t r_depth = 16u, r_info[19];
	int32_t disp[4] = { -1, -1, -1, -1 };
	x_zero(r_info, sizeof(r_info));
	uint32_t page_mask = 0u;
	if (mig_vm_region_recurse463(tk, rp, &r_addr, &r_sz, &r_depth, r_info) == 0 &&
	    r_addr <= q_va && r_addr + r_sz >= q_va + 16384u &&
	    (r_info[0] & 3u) == 3u /* VM_PROT_READ|WRITE */ && r_info[12] /* is_submap */ == 0u &&
	    r_info[6] /* pages_resident */ >= 2u && r_info[9] /* pages_dirtied */ >= 2u &&
	    mig_vm_page_range_query463(tk, rp, q_va, 16384u, disp, &d_cnt) == 0 &&
	    d_cnt == 4u) {
		for (uint32_t p = 0u; p < 4u; p++) {
			if ((disp[p] & 0x9) == 0x9 /* VM_PAGE_QUERY_PAGE_PRESENT(1) | DIRTY(8) */) {
				page_mask |= (1u << p);
			} else if (disp[p] != 0) {
				page_mask |= 0x100u;
			}
		}
	}
	(void)xsys_vm_deallocate(tk, q_va, 16384u);
	if (page_mask != 0x5u /* pages 0 and 2 resident+dirty, pages 1 and 3 clean/absent */) return 0xd3;

	/* === 4A. Darwin 23 Anti-PID-Reuse SYS_proc_info_extended_id (545) Across Live Fork Child (EXIT:00000053) === */
	struct proc_uniqid463 self_ui, child_ui, chk_ui;
	x_zero(&self_ui, sizeof(self_ui));
	if (sizeof(self_ui) != 56u ||
	    xsys_proc_info_extid463(2 /* CALL_PIDINFO */, self_pid, 17u /* PROC_PIDUNIQIDENTIFIERINFO */, 0u, 0ull, 0ull, &self_ui, 56) != 56 ||
	    self_ui.p_uniqueid == 0ull || self_ui.p_idversion <= 0) {
		return 0xd4;
	}
	int p_c2p[2] = { -1, -1 }, p_p2c[2] = { -1, -1 };
	if (xsys_pipe450(p_c2p) != 0 || xsys_pipe450(p_p2c) != 0) return 0xd4;
	int32_t is_child = 0;
	int cpid = xsys_fork_pair453(&is_child);
	if (cpid < 0) return 0xd4;
	if (is_child) {
		xsys_close(p_c2p[0]);
		xsys_close(p_p2c[1]);
		uint8_t rdy = 0x63u, go = 0u;
		(void)xsys_write(p_c2p[1], &rdy, 1u);
		(void)xsys_read(p_p2c[0], &go, 1u);
		xsys_close(p_c2p[1]);
		xsys_close(p_p2c[0]);
		xsys_exit453((go == 0x4bu) ? 0x53 : 0xee);
	}
	xsys_close(p_c2p[1]);
	xsys_close(p_p2c[0]);
	uint8_t crdy = 0u, cgo = 0x4bu;
	int extid_ok = 0;
	if (xsys_read(p_c2p[0], &crdy, 1u) == 1 && crdy == 0x63u) {
		x_zero(&child_ui, sizeof(child_ui));
		x_zero(&chk_ui, sizeof(chk_ui));
		if (xsys_proc_info_extid463(2, cpid, 17u, 0u, 0ull, 0ull, &child_ui, 56) == 56 &&
		    child_ui.p_puniqueid == self_ui.p_uniqueid &&
		    child_ui.p_uniqueid != self_ui.p_uniqueid &&
		    xsys_proc_info_extid463(2, cpid, 17u, 0x01u /* PIF_COMPARE_IDVERSION */, (uint64_t)(uint32_t)child_ui.p_idversion, 0ull, &chk_ui, 56) == 56 &&
		    chk_ui.p_uniqueid == child_ui.p_uniqueid &&
		    xsys_proc_info_extid463(2, cpid, 17u, 0x01u /* mismatched idversion */, (uint64_t)(uint32_t)(child_ui.p_idversion + 1), 0ull, &chk_ui, 56) == -3 /* -ESRCH */ &&
		    xsys_proc_info_extid463(2, cpid, 17u, 0x02u /* PIF_COMPARE_UNIQUEID */, child_ui.p_uniqueid, 0ull, &chk_ui, 56) == 56 &&
		    xsys_proc_info_extid463(2, cpid, 17u, 0x02u /* mismatched uniqueid */, child_ui.p_uniqueid ^ 1ull, 0ull, &chk_ui, 56) == -3 /* -ESRCH */ &&
		    xsys_proc_info_extid463(2, cpid, 17u, 0x03u /* mutually exclusive flags */, child_ui.p_uniqueid, 0ull, &chk_ui, 56) == -22 /* -EINVAL */) {
			extid_ok = 1;
		}
	}
	(void)xsys_write(p_p2c[1], &cgo, 1u);
	xsys_close(p_c2p[0]);
	xsys_close(p_p2c[1]);
	int wst = 0;
	(void)xsys_wait4_453(cpid, &wst, 0);
	if (!extid_ok || (((uint32_t)wst >> 8) & 0xffu) != 0x53u) return 0xd4;

	/* === 4B. Data-Protected Guarded FD (SYS_guarded_open_dprotected_np=484) + SYS_fsetattrlist (229) / SYS_fgetattrlist (228) === */
	(void)xsys_unlinkat446(-2, "/tmp/dprot463.bin", 0);
	uint64_t zguard = 0ull, fguard = 0x4630d00ddeadbeefull;
	if (xsys_guarded_open_dprot463("/tmp/dprot463.bin", &zguard, 0x3u, 0x01000602, 4, 0, 0644) != -22 /* zero guard -> -EINVAL */ ||
	    xsys_guarded_open_dprot463("/tmp/dprot463.bin", &fguard, 0x3u, 0x00000602 /* missing O_CLOEXEC */, 4, 0, 0644) != -22) {
		return 0xd5;
	}
	int gfd = xsys_guarded_open_dprot463("/tmp/dprot463.bin", &fguard, 0x3u /* GUARD_CLOSE|GUARD_DUP */,
	                                     0x01000602 /* O_CLOEXEC|O_CREAT|O_TRUNC|O_RDWR */, 4 /* PROTECTION_CLASS_D */, 0, 0644);
	if (gfd < 0) return 0xd5;
	int fattr_ok = 0;
	if (xsys_guarded_write(gfd, &fguard, "DPROT484_FSETATTRLIST229_NAG463_OK!!!!", 38u) == 38) {
		struct attrlist463 sal, gal;
		x_zero(&sal, sizeof(sal)); x_zero(&gal, sizeof(gal));
		sal.bitmapcount = 5u;
		sal.commonattr = 0x00000400u /* MODTIME */ | 0x00020000u /* ACCESSMASK */ | 0x00040000u /* FLAGS */;
		#pragma pack(push, 4)
		struct { uint32_t tv_sec, tv_nsec, mode, flags; } sbuf = { 0x66463463u, 0u, 0600u, 0x00000001u /* UF_NODUMP */ };
		struct { uint32_t len, objtype, tv_sec, tv_nsec, mode, flags; uint64_t dlen; uint32_t pad[4]; } gbuf;
		#pragma pack(pop)
		x_zero(&gbuf, sizeof(gbuf));
		gal.bitmapcount = 5u;
		gal.commonattr = 0x00000008u /* OBJTYPE */ | 0x00000400u /* MODTIME */ | 0x00020000u /* ACCESSMASK */ | 0x00040000u /* FLAGS */;
		gal.fileattr = 0x00000200u /* DATALENGTH */;
		if (xsys_fsetattrlist463(gfd, &sal, &sbuf, 16u, 0u) == 0 &&
		    xsys_fgetattrlist(gfd, &gal, &gbuf, sizeof(gbuf), 0u) == 0 &&
		    gbuf.len == 32u && gbuf.objtype == 1u /* VREG */ &&
		    gbuf.tv_sec == 0x66463463u && (gbuf.mode & 07777u) == 0600u &&
		    gbuf.flags == 0x00000001u && gbuf.dlen == 38ull) {
			fattr_ok = 1;
		}
	}
	if (xsys_guarded_close(gfd, &fguard) != 0) fattr_ok = 0;
	(void)xsys_unlinkat446(-2, "/tmp/dprot463.bin", 0);
	if (!fattr_ok) return 0xd5;

	/* === 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Neon Emerald-Spring Band 276..298 (0x07f3) + XPC1 "NK463" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker463, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(276u, 298u, 0x07f3u /* Neon Emerald-Spring */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4630beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4631;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4632 || (rpc_rx.bits & 0x80000000u) == 0u ||
	    rpc_rx.desc_cnt != 1u || rpc_rx.magic != 0x58504331u ||
	    rpc_rx.ool_addr == 0u || rpc_rx.ool_size != 4096u) return 0xdb;

	uint32_t q_vt = 0u, q_len = 0u;
	const void *q_ptr = 0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &q_vt, 0, &q_ptr, &q_len) != 0 ||
	    q_vt != 2u || q_len != 7u || !x_memeq(q_ptr, "nag_kev", 7u)) {
		(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t out_va = 0u;
	if (xsys_vm_allocate(tk, &out_va, 4096u) != 0 || out_va == 0u) return 0xdc;
	struct cf_kv463 rep_kvs[5] = {
		{ "kev_mask",   1u, (uint64_t)kev_mask, 0, 0u },
		{ "notif_mask", 1u, (uint64_t)notif_mask, 0, 0u },
		{ "page_mask",  1u, (uint64_t)page_mask, 0, 0u },
		{ "status",     2u, 0ull, "NK463", 5u },
		{ "wq_xor",     1u, (uint64_t)g_plug_xor, 0, 0u },
	};
	int out_len = xsys_bplist_encode_dict((void *)out_va, 4096u, rep_kvs, 5u);
	if (out_len <= 24) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4633;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = out_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u;
	rpc_tx.ool_type = 1u;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)out_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0xdc;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4634) return 0xdc;

	(void)xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4630beefu, 0u);
	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x8c;
}
