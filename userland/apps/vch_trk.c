/*
 * Milestone #464: userland/apps/vch_trk.c (/tmp/vch_trk464, armv7k MH_PIE, 0 blx, exit 0x8d)
 * 1. Darwin 23 Entitled IP-Domain Network Tracker Hash Database (SYS_tracker_action=546: ADD=1,
 *    DUMP_BY_APP=2, DUMP_ALL=3 across dual-stack IPv4 TRACKER+OWNER & IPv6 DOMAIN_SHORT entries
 *    with hash deduplication and com.apple.private.ip-domain-table XML entitlement) + SYS_sysctlbyname (274)
 * 2. Mach IPC Voucher Subsystem: host_create_mach_voucher_trap (-70) hash-bucket deduplication,
 *    multi-step COPY+STORE morph & REDEEM recipes, mach_voucher_extract_attr_recipe_trap (-72),
 *    MIG 5400 (extract_attr_content), 5401 (extract_attr_recipe), 5402 (extract_all_attr_recipes),
 *    Thread/Task Voucher Attachment (MIG 3625/3626/3627, 3439/3440), & IPC MACH_RCV_VOUCHER delivery
 * 3. Task 3-Slot Port Registry (MIG 3403 _kernelrpc_mach_ports_register3 & 3404 lookup3) +
 *    Release-Kernel EXC_GUARD Policy (MIG 3452/3453) + Live fork() Child Inheritance (EXIT:00000054)
 * 4. VFS Volume & Single-Open Control (SYS_fsctl=242, SYS_ffsctl=245: FSIOC_FD_ONLY_OPEN_ONCE,
 *    FSIOC_SYNC_VOLUME, FSIOC_CAS_BSDFLAGS) + SYS_openat_nocancel (464) + SYS_initgroups (243)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric Violet-Magenta Band 280..302 (0xb81f) + XPC1 "VT464"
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
struct mig_hdr464 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct port_desc464 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t  disp, type;
};

struct sockaddr_in464 {
	uint8_t  sin_len, sin_family;
	uint16_t sin_port;
	uint8_t  sin_addr[4];
	uint8_t  sin_zero[8];
};

struct sockaddr_in6_464 {
	uint8_t  sin6_len, sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t  sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct cf_kv464 {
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
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_getgroups448(uint32_t gidsetsize, uint32_t *gidset);
extern int xsys_fork_pair453(int32_t *is_child);
extern int xsys_wait4_453(int pid, int *status, int options);
extern void xsys_exit453(int code);

extern int xsys_fsctl464(const char *path, uint32_t cmd, void *data, uint32_t opts);
extern int xsys_initgroups464(uint32_t gidsetsize, const uint32_t *gidset, int gmuid);
extern int xsys_ffsctl464(int fd, uint32_t cmd, void *data, uint32_t opts);
extern int xsys_sysctlbyname464(const char *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_openat_nocancel464(int dfd, const char *path, int flags, int mode);
extern int xsys_tracker_action464(int action, void *buf, uint32_t bufsz);
extern int xsys_voucher_create_raw464(uint32_t host, const void *recipes, uint32_t rsz, uint32_t *out_vport);
extern int xsys_voucher_recipe_trap464(uint32_t vport, uint32_t key, void *rbuf, uint32_t *inout_rsz);

static volatile uint32_t g_ctor464 = 0u;
__attribute__((constructor, used))
static void vchtrk464_ctor(void) {
	g_ctor464 = xsys_step_order(2u) + 0x46400000u;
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

static uint32_t x_strlen(const char *s) {
	uint32_t n = 0u;
	if (!s) return 0u;
	while (s[n]) n++;
	return n;
}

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

static uint32_t put_tlv464(uint8_t *dst, uint32_t off, uint8_t type, const void *val, uint32_t len) {
	dst[off + 0u] = type;
	memcpy(dst + off + 1u, &len, 4u);
	if (len > 0u && val) memcpy(dst + off + 5u, val, len);
	return off + 5u + len;
}

static int sysctl_by_name464(const char *name, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen) {
	return xsys_sysctlbyname464(name, x_strlen(name), oldp, oldlenp, newp, newlen);
}

static void atomic_or464(volatile uint32_t *p, uint32_t bits) {
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(p) : "memory");
		next = old | bits;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(p), "r"(next) : "memory");
	} while (st != 0u);
}

/* Pure ARM indirect call without blx r* */
static __attribute__((noinline)) uint32_t call_plug_u32x2_464(uint32_t fn, uint32_t a, uint32_t b) {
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

static int mig_rpc464(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rp, int32_t exp_id) {
	if (xsys_mach_msg(req, 1u, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rsz, rp, 3000u) != 0) return -2;
	const struct mig_hdr464 *rh = (const struct mig_hdr464 *)rep;
	if (rh->id != exp_id) return -3;
	return 0;
}

/* MIG 5400 (extract_attr_content) & 5401 (extract_attr_recipe) */
static int mig_voucher_extract_key464(uint32_t vport, uint32_t rp, int32_t msgid, uint32_t key, void *out_buf, uint32_t *inout_len) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t ndr[2]; uint32_t key, cnt; } req;
	struct { struct mig_hdr464 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint8_t data[256]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 40u; req.h.remote = vport; req.h.local = rp; req.h.id = msgid;
	req.ndr[1] = 1u; req.key = key; req.cnt = (*inout_len < 256u) ? *inout_len : 256u;
	if (mig_rpc464(&req, 40u, &rep, sizeof(rep), rp, msgid + 100) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	if (rep.cnt > *inout_len || rep.cnt > 256u) return -2;
	memcpy(out_buf, rep.data, rep.cnt);
	*inout_len = rep.cnt;
	return 0;
}

/* MIG 5402: mach_voucher_extract_all_attr_recipes */
static int mig_voucher_extract_all464(uint32_t vport, uint32_t rp, void *out_buf, uint32_t *inout_len) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t ndr[2]; uint32_t cnt; } req;
	struct { struct mig_hdr464 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; uint8_t data[256]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 36u; req.h.remote = vport; req.h.local = rp; req.h.id = 5402;
	req.ndr[1] = 1u; req.cnt = (*inout_len < 256u) ? *inout_len : 256u;
	if (mig_rpc464(&req, 36u, &rep, sizeof(rep), rp, 5502) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	if (rep.cnt > *inout_len || rep.cnt > 256u) return -2;
	memcpy(out_buf, rep.data, rep.cnt);
	*inout_len = rep.cnt;
	return 0;
}

/* MIG 3439 (task_get_mach_voucher) & 3625 (thread_get_mach_voucher) */
static int mig_get_voucher464(uint32_t target, uint32_t rp, int32_t msgid, uint32_t which, uint32_t *out_vport) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t ndr[2]; uint32_t which; } req;
	struct { struct mig_hdr464 h; uint32_t w[8]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 36u; req.h.remote = target; req.h.local = rp; req.h.id = msgid;
	req.ndr[1] = 1u; req.which = which;
	if (mig_rpc464(&req, 36u, &rep, sizeof(rep), rp, msgid + 100) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u) return (int)rep.w[2];
	if (rep.w[0] != 1u) return -2;
	*out_vport = rep.w[1];
	return 0;
}

/* MIG 3440 (task_set_mach_voucher) & 3626 (thread_set_mach_voucher) */
static int mig_set_voucher464(uint32_t target, uint32_t rp, int32_t msgid, uint32_t vport) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t desc_cnt; struct port_desc464 vp; } req;
	struct { struct mig_hdr464 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = 40u; req.h.remote = target; req.h.local = rp; req.h.id = msgid;
	req.desc_cnt = 1u; req.vp.name = vport; req.vp.disp = 19u /* COPY_SEND */; req.vp.type = 0u;
	if (mig_rpc464(&req, 40u, &rep, sizeof(rep), rp, msgid + 100) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3627 (thread_swap_mach_voucher) */
static int mig_swap_voucher464(uint32_t target, uint32_t rp, int32_t msgid, uint32_t new_v, uint32_t old_v, uint32_t *out_old) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t desc_cnt; struct port_desc464 nv, ov; } req;
	struct { struct mig_hdr464 h; uint32_t w[8]; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = 52u; req.h.remote = target; req.h.local = rp; req.h.id = msgid;
	req.desc_cnt = 2u;
	req.nv.name = new_v; req.nv.disp = 19u; req.nv.type = 0u;
	req.ov.name = old_v; req.ov.disp = 19u; req.ov.type = 0u;
	if (mig_rpc464(&req, 52u, &rep, sizeof(rep), rp, msgid + 100) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u) return (int)rep.w[2];
	if (out_old) *out_old = rep.w[1];
	return 0;
}

/* MIG 3403: _kernelrpc_mach_ports_register3 */
static int mig_ports_register3_464(uint32_t tk, uint32_t rp, uint32_t p1, uint32_t p2, uint32_t p3) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t desc_cnt; struct port_desc464 d1, d2, d3; } req;
	struct { struct mig_hdr464 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 0x80000000u | 19u | (21u << 8); req.h.size = 64u; req.h.remote = tk; req.h.local = rp; req.h.id = 3403;
	req.desc_cnt = 3u;
	req.d1.name = p1; req.d1.disp = 19u; req.d1.type = 0u;
	req.d2.name = p2; req.d2.disp = 19u; req.d2.type = 0u;
	req.d3.name = p3; req.d3.disp = 19u; req.d3.type = 0u;
	if (mig_rpc464(&req, 64u, &rep, sizeof(rep), rp, 3503) != 0) return -1;
	return (int)rep.rc;
}

/* MIG 3404: _kernelrpc_mach_ports_lookup3 */
static int mig_ports_lookup3_464(uint32_t tk, uint32_t rp, uint32_t *p1, uint32_t *p2, uint32_t *p3) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; } req;
	struct { struct mig_hdr464 h; uint32_t desc_cnt; struct port_desc464 d1, d2, d3; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 24u; req.h.remote = tk; req.h.local = rp; req.h.id = 3404;
	if (mig_rpc464(&req, 24u, &rep, sizeof(rep), rp, 3504) != 0) return -1;
	if ((rep.h.bits & 0x80000000u) == 0u || rep.desc_cnt != 3u) return -2;
	*p1 = rep.d1.name; *p2 = rep.d2.name; *p3 = rep.d3.name;
	return 0;
}

/* MIG 3452 (task_get_exc_guard_behavior) & 3453 (task_set_exc_guard_behavior) */
static int mig_task_get_exc_guard464(uint32_t tk, uint32_t rp, uint32_t *out_beh) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; } req;
	struct { struct mig_hdr464 h; uint32_t ndr[2]; int32_t rc; uint32_t beh; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 24u; req.h.remote = tk; req.h.local = rp; req.h.id = 3452;
	if (mig_rpc464(&req, 24u, &rep, sizeof(rep), rp, 3552) != 0) return -1;
	if (rep.rc != 0) return (int)rep.rc;
	*out_beh = rep.beh;
	return 0;
}

static int mig_task_set_exc_guard464(uint32_t tk, uint32_t rp, uint32_t beh) {
	#pragma pack(push, 4)
	struct { struct mig_hdr464 h; uint32_t ndr[2]; uint32_t beh; } req;
	struct { struct mig_hdr464 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = 36u; req.h.remote = tk; req.h.local = rp; req.h.id = 3453;
	req.ndr[1] = 1u; req.beh = beh;
	if (mig_rpc464(&req, 36u, &rep, sizeof(rep), rp, 3553) != 0) return -1;
	return (int)rep.rc;
}

static int parse_tracker_dump464(const uint8_t *buf, uint32_t cap, const uint8_t uuid_a[16], const uint8_t uuid_b[16],
                                 uint32_t *out_entries, uint32_t *out_mask, uint32_t *out_mem) {
	uint32_t total_sz = 0u;
	memcpy(&total_sz, buf, 4u);
	if (total_sz < 16u || 4u + total_sz > cap) return -1;
	uint32_t off = 4u, end = 4u + total_sz;
	uint32_t entries = 0u, mask = 0u, mem_used = 0u;
	static const uint8_t k_v4[4] = { 198u, 51u, 100u, 64u };
	static const uint8_t k_v6[16] = { 0x20u,0x01u,0x0du,0xb8u, 0x04u,0x64u,0u,0u, 0u,0u,0u,0u, 0u,0u,0u,0x64u };

	while (off + 5u <= end) {
		uint8_t t = buf[off];
		uint32_t l = 0u;
		memcpy(&l, buf + off + 1u, 4u);
		if (off + 5u + l > end) return -2;
		const uint8_t *v = buf + off + 5u;
		if (t == 7u /* SO_TRACKER_ATTRIBUTE_DUMP_ENTRY */) {
			entries++;
			uint8_t euuid[16], eaf = 0u, eaddr[16];
			uint32_t eflags = 0u, ealen = 0u;
			const char *edom = 0, *eown = 0;
			x_zero(euuid, 16u); x_zero(eaddr, 16u);
			uint32_t ioff = 0u;
			while (ioff + 5u <= l) {
				uint8_t it = v[ioff];
				uint32_t il = 0u;
				memcpy(&il, v + ioff + 1u, 4u);
				if (ioff + 5u + il > l) return -3;
				const uint8_t *iv = v + ioff + 5u;
				if (it == 3u && il == 16u) memcpy(euuid, iv, 16u);
				else if (it == 1u && il == 1u) eaf = iv[0];
				else if (it == 2u && (il == 4u || il == 16u)) { memcpy(eaddr, iv, il); ealen = il; }
				else if (it == 6u && il == 4u) memcpy(&eflags, iv, 4u);
				else if (it == 4u && il > 1u && iv[il - 1u] == 0u) edom = (const char *)iv;
				else if (it == 5u && il > 1u && iv[il - 1u] == 0u) eown = (const char *)iv;
				ioff += 5u + il;
			}
			if (x_memeq(euuid, uuid_a, 16u) && eaf == 2u && ealen == 4u && x_memeq(eaddr, k_v4, 4u) &&
			    eflags == 0x3u && x_streq(edom, "trk4.xnu464.darwin") && x_streq(eown, "ApplePort464")) {
				mask |= 1u;
			} else if (x_memeq(euuid, uuid_b, 16u) && eaf == 30u && ealen == 16u && x_memeq(eaddr, k_v6, 16u) &&
			           eflags == 0x5u && x_streq(edom, "v6.xnu464.io") && eown == 0) {
				mask |= 2u;
			}
		} else if (t == 8u /* SO_TRACKER_ATTRIBUTE_MEMORY_USED */ && l == 4u) {
			memcpy(&mem_used, v, 4u);
		}
		off += 5u + l;
	}
	*out_entries = entries;
	*out_mask = mask;
	*out_mem = mem_used;
	return 0;
}

static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static void wq_worker464(uint32_t slot) {
	if (slot >= 4u) return;
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4640u + slot;
	uint32_t b = 0xd464u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_464(fn, a, b);
	uint32_t old, next, st;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
	} while (st != 0u);
	atomic_or464(&g_done_mask, (1u << slot));
}

int main(int argc, char **argv) {
	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (g_ctor464 != 0x46400003u || self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;
	if (argc < 2 || !x_streq(argv[1], "--vchtrk-464")) return 0xd0;

	/* === 1. SYS_sysctlbyname (274) & Entitled Dual-Stack IP-Domain Tracker (SYS_tracker_action = 546) === */
	char ostype[32];
	x_zero(ostype, sizeof(ostype));
	uint32_t oslen = sizeof(ostype), ncpu = 0u, nlen = 4u;
	uint32_t orig_to = 0u, new_to = 25u, chk_to = 0u, tolen = 4u, dummylen = 4u;
	if (sysctl_by_name464("kern.ostype", ostype, &oslen, 0, 0u) != 0 || oslen < 7u || !x_memeq(ostype, "Darwin", 6u) ||
	    sysctl_by_name464("hw.ncpu", &ncpu, &nlen, 0, 0u) != 0 || nlen != 4u || ncpu != 4u ||
	    sysctl_by_name464("net.tracker.idle_timeout", &orig_to, &tolen, 0, 0u) != 0 || orig_to == 0u ||
	    sysctl_by_name464("net.tracker.idle_timeout", 0, 0, &new_to, 4u) != 0 ||
	    sysctl_by_name464("net.tracker.idle_timeout", &chk_to, &tolen, 0, 0u) != 0 || chk_to != 25u ||
	    sysctl_by_name464("net.tracker.idle_timeout", 0, 0, &orig_to, 4u) != 0 ||
	    sysctl_by_name464("kern.no_such_oid_464", &ncpu, &dummylen, 0, 0u) != -2 /* -ENOENT */) {
		return 0xd1;
	}

	uint8_t tbuf[256], dbuf[512];
	x_zero(tbuf, sizeof(tbuf)); x_zero(dbuf, sizeof(dbuf));
	if (xsys_tracker_action464(1 /* ADD */, 0, 0u) != -22 /* -EINVAL */ ||
	    xsys_tracker_action464(3 /* DUMP_ALL on empty DB */, dbuf, sizeof(dbuf)) != -2 /* -ENOENT */) {
		return 0xd1;
	}

	static const uint8_t uuid_a[16] = {
		0x46u,0x40u,0xaau,0x01u, 0x11u,0x22u,0x33u,0x44u,
		0x55u,0x66u,0x77u,0x88u, 0x99u,0xaau,0xbbu,0x01u
	};
	static const uint8_t uuid_b[16] = {
		0x46u,0x40u,0xbbu,0x02u, 0xaau,0xbbu,0xccu,0xddu,
		0xeeu,0xffu,0x10u,0x20u, 0x30u,0x40u,0x50u,0x02u
	};
	uint8_t af4 = 2u /* AF_INET */, af6 = 30u /* AF_INET6 */;
	uint32_t fl_trk = 0x3u /* APP_APPROVED | TRACKER */, fl_short = 0x5u /* APP_APPROVED | DOMAIN_SHORT */;
	struct sockaddr_in464 sin4;
	x_zero(&sin4, sizeof(sin4));
	sin4.sin_len = 16u; sin4.sin_family = 2u; sin4.sin_port = 0xbb01u;
	sin4.sin_addr[0] = 198u; sin4.sin_addr[1] = 51u; sin4.sin_addr[2] = 100u; sin4.sin_addr[3] = 64u;

	/* Missing DOMAIN_OWNER when FLAGS has TRACKER (0x2) must fail with -EINVAL */
	uint32_t off = 0u;
	off = put_tlv464(tbuf, off, 1u, &af4, 1u);
	off = put_tlv464(tbuf, off, 2u, &sin4, 16u);
	off = put_tlv464(tbuf, off, 6u, &fl_trk, 4u);
	off = put_tlv464(tbuf, off, 3u, uuid_a, 16u);
	off = put_tlv464(tbuf, off, 4u, "trk4.xnu464.darwin", 19u);
	if (xsys_tracker_action464(1 /* ADD without owner */, tbuf, off) != -22) return 0xd1;

	/* Append DOMAIN_OWNER (5) -> valid IPv4 tracker entry + deduplicated re-insert */
	off = put_tlv464(tbuf, off, 5u, "ApplePort464", 13u);
	if (xsys_tracker_action464(1 /* ADD IPv4 */, tbuf, off) != 0 ||
	    xsys_tracker_action464(1 /* duplicate ADD deduplicates in hash */, tbuf, off) != 0) {
		return 0xd1;
	}

	/* Add IPv6 short-domain entry */
	struct sockaddr_in6_464 sin6;
	x_zero(&sin6, sizeof(sin6));
	sin6.sin6_len = 28u; sin6.sin6_family = 30u; sin6.sin6_port = 0xbb01u;
	sin6.sin6_addr[0] = 0x20u; sin6.sin6_addr[1] = 0x01u; sin6.sin6_addr[2] = 0x0du; sin6.sin6_addr[3] = 0xb8u;
	sin6.sin6_addr[4] = 0x04u; sin6.sin6_addr[5] = 0x64u; sin6.sin6_addr[15] = 0x64u;
	x_zero(tbuf, sizeof(tbuf));
	off = 0u;
	off = put_tlv464(tbuf, off, 1u, &af6, 1u);
	off = put_tlv464(tbuf, off, 2u, &sin6, 28u);
	off = put_tlv464(tbuf, off, 6u, &fl_short, 4u);
	off = put_tlv464(tbuf, off, 3u, uuid_b, 16u);
	off = put_tlv464(tbuf, off, 4u, "v6.xnu464.io", 13u);
	if (xsys_tracker_action464(1 /* ADD IPv6 */, tbuf, off) != 0) return 0xd1;

	/* DUMP_BY_APP (2) filtered by uuid_a */
	x_zero(dbuf, sizeof(dbuf));
	(void)put_tlv464(dbuf, 0u, 3u /* APP_UUID */, uuid_a, 16u);
	uint32_t d_cnt = 0u, d_mask = 0u, d_mem = 0u;
	if (xsys_tracker_action464(2 /* DUMP_BY_APP */, dbuf, sizeof(dbuf)) != 0 ||
	    parse_tracker_dump464(dbuf, sizeof(dbuf), uuid_a, uuid_b, &d_cnt, &d_mask, &d_mem) != 0 ||
	    d_cnt != 1u || d_mask != 1u || d_mem < 64u) {
		return 0xd1;
	}

	/* DUMP_ALL (3) returns both IPv4 & IPv6 entries */
	x_zero(dbuf, sizeof(dbuf));
	uint32_t trk_cnt = 0u, all_mask = 0u, all_mem = 0u;
	if (xsys_tracker_action464(3 /* DUMP_ALL */, dbuf, sizeof(dbuf)) != 0 ||
	    parse_tracker_dump464(dbuf, sizeof(dbuf), uuid_a, uuid_b, &trk_cnt, &all_mask, &all_mem) != 0 ||
	    trk_cnt != 2u || all_mask != 3u || all_mem < 128u) {
		return 0xd1;
	}

	/* === 2. Mach IPC Vouchers (-70/-72 Traps, MIG 5400..5402, Thread/Task 3625..3627/3439..3440, & IPC MACH_RCV_VOUCHER) === */
	uint32_t hs = xsys_host_self();
	uint32_t th = xsys_thread_self();
	if (hs == 0u || th == 0u) return 0xd2;

	uint32_t vch_mask = 0u, v1 = 0u, v1_dup = 0u, v2 = 0u, v2_red = 0u;
	static const char k_pay1[24] = "VCH464_ALPHA_USER_DATA!!";
	static const char k_pay2[24] = "VCH464_BETA_MORPH_RECIPE";
	uint32_t rec1[10];
	rec1[0] = 7u /* USER_DATA */; rec1[1] = 211u /* STORE */; rec1[2] = 0u; rec1[3] = 24u;
	memcpy(&rec1[4], k_pay1, 24u);

	if (xsys_voucher_create_raw464(hs, rec1, 40u, &v1) == 0 && v1 != 0u &&
	    xsys_voucher_create_raw464(hs, rec1, 40u, &v1_dup) == 0 && v1_dup == v1) {
		(void)xsys_mach_port_dealloc(tk, v1_dup);
		vch_mask |= 0x01u;
	}

	/* Multi-step recipe: COPY from v1 + USER_DATA_STORE new 24B payload -> distinct voucher v2, plus REDEEM(10) */
	uint32_t rec_multi[14], rec_red[4];
	rec_multi[0] = 7u; rec_multi[1] = 1u /* COPY */; rec_multi[2] = v1; rec_multi[3] = 0u;
	rec_multi[4] = 7u; rec_multi[5] = 211u /* STORE */; rec_multi[6] = 0u; rec_multi[7] = 24u;
	memcpy(&rec_multi[8], k_pay2, 24u);
	if (xsys_voucher_create_raw464(hs, rec_multi, 56u, &v2) == 0 && v2 != 0u && v2 != v1) {
		rec_red[0] = 7u; rec_red[1] = 10u /* REDEEM */; rec_red[2] = v2; rec_red[3] = 0u;
		if (xsys_voucher_create_raw464(hs, rec_red, 16u, &v2_red) == 0 && v2_red == v2) {
			(void)xsys_mach_port_dealloc(tk, v2_red);
			vch_mask |= 0x02u;
		}
	}

	/* Extract content (MIG 5400), single recipe (Trap -72 & MIG 5401), and all recipes (MIG 5402) */
	uint8_t cbuf1[64], cbuf2[64], rtrap[64], rmig[64], rall[128];
	x_zero(cbuf1, sizeof(cbuf1)); x_zero(cbuf2, sizeof(cbuf2));
	x_zero(rtrap, sizeof(rtrap)); x_zero(rmig, sizeof(rmig)); x_zero(rall, sizeof(rall));
	uint32_t cl1 = sizeof(cbuf1), cl2 = sizeof(cbuf2), rtl = sizeof(rtrap), rml = sizeof(rmig), ral = sizeof(rall);
	if (mig_voucher_extract_key464(v1, rp, 5400, 7u, cbuf1, &cl1) == 0 && cl1 == 24u && x_memeq(cbuf1, k_pay1, 24u) &&
	    mig_voucher_extract_key464(v2, rp, 5400, 7u, cbuf2, &cl2) == 0 && cl2 == 24u && x_memeq(cbuf2, k_pay2, 24u) &&
	    xsys_voucher_recipe_trap464(v2, 7u, rtrap, &rtl) == 0 && rtl == 40u && x_memeq(rtrap + 16u, k_pay2, 24u) &&
	    mig_voucher_extract_key464(v2, rp, 5401, 7u, rmig, &rml) == 0 && rml == 40u && x_memeq(rmig, rtrap, 40u) &&
	    mig_voucher_extract_all464(v2, rp, rall, &ral) == 0 && ral >= 40u && x_memeq(rall, rtrap, 40u)) {
		vch_mask |= 0x04u;
	}

	/* Thread & Task voucher attachment/switching (MIG 3625/3626/3627 & 3439/3440) */
	uint32_t tv_cur = 0u, tv_eff = 0u, tv_swp = 0u, tk_v = 0xffffffffu;
	if (mig_set_voucher464(th, rp, 3626, v1) == 0 &&
	    mig_get_voucher464(th, rp, 3625, 0u /* CURRENT */, &tv_cur) == 0 && tv_cur == v1 &&
	    mig_get_voucher464(th, rp, 3625, 1u /* EFFECTIVE */, &tv_eff) == 0 && tv_eff == v1) {
		(void)xsys_mach_port_dealloc(tk, tv_cur);
		(void)xsys_mach_port_dealloc(tk, tv_eff);
		tv_cur = 0u;
		if (mig_set_voucher464(th, rp, 3626, v2) == 0 &&
		    mig_get_voucher464(th, rp, 3625, 0u, &tv_cur) == 0 && tv_cur == v2 &&
		    mig_swap_voucher464(th, rp, 3627, v1, v2, &tv_swp) == 46 /* KERN_NOT_SUPPORTED */ &&
		    mig_set_voucher464(th, rp, 3626, 0u) == 0) {
			(void)xsys_mach_port_dealloc(tk, tv_cur);
			tv_cur = 0xffffffffu;
			if (mig_get_voucher464(th, rp, 3625, 0u, &tv_cur) == 0 && tv_cur == 0u) {
				vch_mask |= 0x08u;
			}
		}
	}
	if (mig_set_voucher464(tk, rp, 3440, v1) == 0 &&
	    mig_get_voucher464(tk, rp, 3439, 0u, &tk_v) == 0 && tk_v == 0u) {
		vch_mask |= 0x10u;
	}

	/* Mach IPC voucher transport via msgh_voucher_port + MACH_RCV_VOUCHER (0x0800) */
	uint32_t vpipe = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 4u, 0u, 0u, &vpipe) == 0 && vpipe != 0u) {
		struct { struct mig_hdr464 h; uint32_t tag; } vtx;
		struct { struct mig_hdr464 h; uint32_t tag; uint8_t tr[32]; } vrx;
		x_zero(&vtx, sizeof(vtx)); x_zero(&vrx, sizeof(vrx));
		vtx.h.bits = 19u | (19u << 16) /* COPY_SEND remote + COPY_SEND voucher */;
		vtx.h.size = sizeof(vtx);
		vtx.h.remote = vpipe;
		vtx.h.voucher = v1;
		vtx.h.id = 0x464a;
		vtx.tag = 0x56434831u;
		if (xsys_mach_msg(&vtx, 1u, sizeof(vtx), 0u, 0u, 0u) == 0 &&
		    xsys_mach_msg(&vrx, 0x0902u /* RCV_MSG|RCV_TIMEOUT|RCV_VOUCHER */, 0u, sizeof(vrx), vpipe, 1000u) == 0 &&
		    vrx.h.id == 0x464a && vrx.tag == 0x56434831u && vrx.h.voucher == v1) {
			(void)xsys_mach_port_dealloc(tk, vrx.h.voucher);
			vch_mask |= 0x20u;
		}
		(void)xsys_mach_port_dealloc(tk, vpipe);
		(void)xsys_mach_port_destruct_guarded(tk, vpipe, 0, 0u, 0u);
	}
	if (v1 != 0u) (void)xsys_mach_port_dealloc(tk, v1);
	if (v2 != 0u) (void)xsys_mach_port_dealloc(tk, v2);
	(void)xsys_mach_port_dealloc(tk, th);
	(void)xsys_mach_port_dealloc(tk, hs);
	if (vch_mask != 0x3fu) return 0xd2;

	/* === 3. Task 3-Slot Port Registry (3403/3404), Release EXC_GUARD (3452/3453), & fork() Inheritance (EXIT:00000054) === */
	uint32_t reg_mask = 0u, p1 = 0u, p2 = 0u, p3 = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u /* QLIMIT|INSERT_SEND */, 4u, 0u, 0u, &p1) != 0 ||
	    xsys_mach_port_construct_guarded(tk, 0x12u, 4u, 0u, 0u, &p2) != 0 ||
	    xsys_mach_port_construct_guarded(tk, 0x12u, 4u, 0u, 0u, &p3) != 0) {
		return 0xd3;
	}
	uint32_t l1 = 0u, l2 = 0u, l3 = 0u;
	if (mig_ports_register3_464(tk, rp, p1, p2, p3) == 0 &&
	    mig_ports_lookup3_464(tk, rp, &l1, &l2, &l3) == 0 &&
	    l1 == p1 && l2 == p2 && l3 == p3) {
		(void)xsys_mach_port_dealloc(tk, l1);
		(void)xsys_mach_port_dealloc(tk, l2);
		(void)xsys_mach_port_dealloc(tk, l3);
		reg_mask |= 0x03u;
	}

	uint32_t cur_eg = 0u, chk_eg = 0u;
	if (mig_task_get_exc_guard464(tk, rp, &cur_eg) != 0) return 0xd3;
	uint32_t want_eg = (cur_eg | 0x55u) /* VM_DELIVER|VM_CORPSE|MP_DELIVER|MP_CORPSE */;
	if (mig_task_set_exc_guard464(tk, rp, 0x100u /* > TASK_EXC_GUARD_ALL */) == 18 /* KERN_INVALID_VALUE */ &&
	    ((cur_eg & 0x02u) != 0u || mig_task_set_exc_guard464(tk, rp, cur_eg | 0x02u /* ONCE forbidden */) == 53 /* KERN_DENIED */) &&
	    mig_task_set_exc_guard464(tk, rp, want_eg) == 0 &&
	    mig_task_get_exc_guard464(tk, rp, &chk_eg) == 0 && chk_eg == want_eg &&
	    mig_task_set_exc_guard464(tk, rp, 0x00u /* unsetting DELIVER forbidden on RELEASE */) == 53 /* KERN_DENIED */) {
		reg_mask |= 0x0cu;
	}

	int32_t is_child = 0;
	int cpid = xsys_fork_pair453(&is_child);
	if (cpid < 0) return 0xd3;
	if (is_child) {
		uint32_t ctk = xsys_task_self();
		uint32_t crp = xsys_reply_port441();
		uint32_t cp1 = 0u, cp2 = 0u, cp3 = 0u, ceg = 0u;
		int child_ok = 0;
		if (ctk != 0u && crp != 0u &&
		    mig_ports_lookup3_464(ctk, crp, &cp1, &cp2, &cp3) == 0 &&
		    cp1 != 0u && cp2 != 0u && cp3 != 0u &&
		    mig_task_get_exc_guard464(ctk, crp, &ceg) == 0 && ceg == want_eg) {
			struct { struct mig_hdr464 h; uint32_t pid, eg, nports; } cm;
			x_zero(&cm, sizeof(cm));
			cm.h.bits = 19u /* COPY_SEND */;
			cm.h.size = sizeof(cm);
			cm.h.remote = cp1;
			cm.h.id = 0x464b;
			cm.pid = (uint32_t)xsys_getpid();
			cm.eg = ceg;
			cm.nports = 3u;
			if (xsys_mach_msg(&cm, 1u, sizeof(cm), 0u, 0u, 0u) == 0) child_ok = 1;
		}
		xsys_exit453(child_ok ? 0x54 : 0xee);
	}

	struct { struct mig_hdr464 h; uint32_t pid, eg, nports; uint8_t tr[32]; } crx;
	x_zero(&crx, sizeof(crx));
	int child_msg_ok = 0;
	if (xsys_mach_msg(&crx, 0x102u, 0u, sizeof(crx), p1, 3000u) == 0 &&
	    crx.h.id == 0x464b && crx.pid == (uint32_t)cpid && crx.eg == want_eg && crx.nports == 3u) {
		child_msg_ok = 1;
	}
	int wst = 0;
	(void)xsys_wait4_453(cpid, &wst, 0);
	l1 = 1u; l2 = 1u; l3 = 1u;
	if (child_msg_ok && (((uint32_t)wst >> 8) & 0xffu) == 0x54u &&
	    mig_ports_register3_464(tk, rp, 0u, 0u, 0u) == 0 &&
	    mig_ports_lookup3_464(tk, rp, &l1, &l2, &l3) == 0 &&
	    l1 == 0u && l2 == 0u && l3 == 0u) {
		reg_mask |= 0x10u;
	}
	(void)xsys_mach_port_dealloc(tk, p1);
	(void)xsys_mach_port_destruct_guarded(tk, p1, 0, 0u, 0u);
	(void)xsys_mach_port_dealloc(tk, p2);
	(void)xsys_mach_port_destruct_guarded(tk, p2, 0, 0u, 0u);
	(void)xsys_mach_port_dealloc(tk, p3);
	(void)xsys_mach_port_destruct_guarded(tk, p3, 0, 0u, 0u);
	if (reg_mask != 0x1fu) return 0xd3;

	/* === 4. SYS_openat_nocancel (464), SYS_fsctl (242), SYS_ffsctl (245), & SYS_initgroups (243) === */
	uint32_t vfs_mask = 0u;
	(void)xsys_unlinkat446(-2, "/tmp/fsctl464.dat", 0);
	int dfd = xsys_openat_nocancel464(-2 /* AT_FDCWD */, "/tmp", 0 /* O_RDONLY */, 0);
	if (dfd >= 0) {
		vfs_mask |= 0x01u;
		int fd1 = xsys_openat_nocancel464(dfd, "fsctl464.dat", 0x0602 /* O_CREAT|O_TRUNC|O_RDWR */, 0644);
		if (fd1 >= 0) {
			uint32_t zarg = 0u, swait = 2u /* FSCTL_SYNC_WAIT */;
			uint8_t dc_buf[56];
			x_zero(dc_buf, sizeof(dc_buf));
			if (xsys_write(fd1, "FSCTL242_FFSCTL245_OPENAT464_OK!", 32u) == 32 &&
			    xsys_fsctl464("/tmp", 0xc0044115u /* FSIOC_FD_ONLY_OPEN_ONCE rejected on path */, &zarg, 0u) == -22 &&
			    xsys_ffsctl464(fd1, 0xc0044115u /* FSIOC_FD_ONLY_OPEN_ONCE */, &zarg, 0u) == 0) {
				vfs_mask |= 0x02u;
			}
			int fd2 = xsys_openat_nocancel464(dfd, "fsctl464.dat", 0 /* O_RDONLY */, 0);
			if (fd2 >= 0) {
				int busy_rc = xsys_ffsctl464(fd1, 0xc0044115u, &zarg, 0u);
				xsys_close(fd2);
				if (busy_rc == -16 /* -EBUSY */ &&
				    xsys_ffsctl464(fd1, 0xc0044115u, &zarg, 0u) == 0) {
					vfs_mask |= 0x04u;
				}
			}
			if (xsys_fsctl464("/tmp", 0x80044101u /* FSIOC_SYNC_VOLUME MNT_NOWAIT */, &zarg, 0u) == 0 &&
			    xsys_ffsctl464(fd1, 0x80044101u /* FSIOC_SYNC_VOLUME MNT_NOWAIT */, &zarg, 0u) == 0 &&
			    xsys_ffsctl464(fd1, 0x80044101u /* MNT_WAIT=1 triggers F_FULLFSYNC -> -ENOTTY */, &swait, 0u) == -25 &&
			    xsys_ffsctl464(fd1, 0x40384112u /* DISK_CONDITIONER_IOC_GET */, dc_buf, 0u) == 0 &&
			    xsys_fsctl464("/tmp", 0x80384113u /* DISK_CONDITIONER_IOC_SET -> -EPERM */, dc_buf, 0u) == -1) {
				vfs_mask |= 0x08u;
			}
			xsys_close(fd1);
		}
		xsys_close(dfd);
	}
	(void)xsys_unlinkat446(-2, "/tmp/fsctl464.dat", 0);

	uint32_t orig_gids[16], got_gids[16];
	static const uint32_t want_gids[4] = { 0u, 20u, 80u, 464u };
	x_zero(orig_gids, sizeof(orig_gids)); x_zero(got_gids, sizeof(got_gids));
	int orig_ng = xsys_getgroups448(16u, orig_gids);
	uint32_t rest_ng = (orig_ng > 0) ? (uint32_t)orig_ng : 1u;
	if (orig_ng >= 0 &&
	    xsys_initgroups464(33u /* > NGROUPS_MAX */, want_gids, 0) == -22 /* -EINVAL */ &&
	    xsys_initgroups464(4u, want_gids, 0) == 0 &&
	    xsys_getgroups448(16u, got_gids) == 4 &&
	    got_gids[0] == 0u && got_gids[1] == 20u && got_gids[2] == 80u && got_gids[3] == 464u &&
	    xsys_initgroups464(rest_ng, orig_gids, -1) == 0) {
		vfs_mask |= 0x10u;
	}
	if (vfs_mask != 0x1fu) return (int)(0xe0u | vfs_mask);

	/* === 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric Violet-Magenta Band 280..302 (0xb81f) + XPC1 "VT464" === */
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
		if (xsys_dispatch_async_f((uint32_t)&wq_worker464, s, 1u) != 0) return 0xd8;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= prev_wq + 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xd8;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xd8;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(280u, 302u, 0xb81fu /* Electric Violet-Magenta */, &fb_hash) != 0 || fb_hash == 0u) return 0xd9;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xda;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4640beefu, 0u, &gport) != 0 || gport == 0u) return 0xda;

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
	reg_msg.id = 0x4641;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u /* MAKE_SEND */;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xda;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0xdb;
	if (rpc_rx.id != 0x4642 || (rpc_rx.bits & 0x80000000u) == 0u ||
	    rpc_rx.desc_cnt != 1u || rpc_rx.magic != 0x58504331u ||
	    rpc_rx.ool_addr == 0u || rpc_rx.ool_size != 4096u) return 0xdb;

	uint32_t q_vt = 0u, q_len = 0u;
	const void *q_ptr = 0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &q_vt, 0, &q_ptr, &q_len) != 0 ||
	    q_vt != 2u || q_len != 7u || !x_memeq(q_ptr, "vch_trk", 7u)) {
		(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);
		return 0xdb;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t out_va = 0u;
	if (xsys_vm_allocate(tk, &out_va, 4096u) != 0 || out_va == 0u) return 0xdc;
	struct cf_kv464 rep_kvs[6] = {
		{ "reg_mask", 1u, (uint64_t)reg_mask, 0, 0u },
		{ "status",   2u, 0ull, "VT464", 5u },
		{ "trk_cnt",  1u, (uint64_t)trk_cnt, 0, 0u },
		{ "vch_mask", 1u, (uint64_t)vch_mask, 0, 0u },
		{ "vfs_mask", 1u, (uint64_t)vfs_mask, 0, 0u },
		{ "wq_xor",   1u, (uint64_t)g_plug_xor, 0, 0u },
	};
	int out_len = xsys_bplist_encode_dict((void *)out_va, 4096u, rep_kvs, 6u);
	if (out_len <= 24) return 0xdc;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u /* MOVE_SEND_ONCE */;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4643;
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
	if (xsys_mach_msg(&ack_rx, 0x03000102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4644) return 0xdc;

	(void)xsys_mach_port_destruct_guarded(tk, gport, 0, 0x4640beefu, 0u);
	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x8d;
}
