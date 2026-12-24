typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;

void *memcpy(void *dst, const void *src, unsigned long n) {
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	while (n--) *d++ = *s++;
	return dst;
}

typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

struct xcf_kv440 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct kevent_qos440 {
	uint64_t ident;
	int16_t  filter;
	uint16_t flags;
	int32_t  qos;
	uint64_t udata;
	uint32_t fflags;
	uint32_t xflags;
	int64_t  data;
	uint64_t ext[4];
};

struct proc_fdinfo440 {
	int32_t  proc_fd;
	uint32_t proc_fdtype;
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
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
extern int xsys_kevent_qos(int kq, const void *changelist, int nchanges, void *eventlist, int nevents, void *data_out, uint32_t *data_avail, uint32_t flags);
extern int xsys_necp_open(int flags);
extern int xsys_necp_client_action(int necp_fd, uint32_t action, void *client_id, uint32_t client_id_len, void *buf, uint32_t bufsz);
extern int xsys_necp_session_open(int flags);
extern int xsys_csops(int32_t pid, uint32_t ops, void *uaddr, uint32_t usize);
extern int xsys_guarded_kqueue_np(const uint64_t *guard, uint32_t gflags);
extern int xsys_change_fdguard(int fd, const uint64_t *guard, uint32_t gflags, const uint64_t *nguard, uint32_t ngflags, int *fdflagsp);
extern int xsys_guarded_close(int fd, const uint64_t *guard);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_ctor440 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;
static volatile int      g_self_pid = 0;

__attribute__((constructor))
static void secnecp440_ctor(void) {
	g_ctor440 = xsys_step_order(2u);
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

static int x_contains(const uint8_t *hay, uint32_t hlen, const char *needle, uint32_t nlen) {
	if (hlen < nlen) return 0;
	for (uint32_t i = 0u; i + nlen <= hlen; i++) {
		if (x_memeq(hay + i, needle, nlen)) return 1;
	}
	return 0;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static void x_copy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
}

static uint32_t tlv_put(uint8_t *dst, uint8_t type, const void *val, uint32_t len) {
	dst[0] = type;
	dst[1] = (uint8_t)(len & 0xffu);
	dst[2] = (uint8_t)((len >> 8) & 0xffu);
	dst[3] = (uint8_t)((len >> 16) & 0xffu);
	dst[4] = (uint8_t)((len >> 24) & 0xffu);
	x_copy(dst + 5, val, len);
	return 5u + len;
}

static int eval_necp_domain(int nfd, const char *dom_nul, uint32_t dom_len, uint32_t *out_res) {
	uint8_t pbuf[64];
	x_zero(pbuf, sizeof(pbuf));
	uint16_t ip_proto = 6u; /* IPPROTO_TCP */
	uint32_t plen = 0u;
	plen += tlv_put(pbuf + plen, 3u /* NECP_CLIENT_PARAMETER_DOMAIN */, dom_nul, dom_len);
	plen += tlv_put(pbuf + plen, 11u /* NECP_CLIENT_PARAMETER_IP_PROTOCOL */, &ip_proto, 2u);
	uint8_t cid[16];
	x_zero(cid, sizeof(cid));
	if (xsys_necp_client_action(nfd, 1u /* ADD */, cid, 16u, pbuf, plen) != 0) return -1;
	uint8_t rbuf[256];
	x_zero(rbuf, sizeof(rbuf));
	int rlen = xsys_necp_client_action(nfd, 4u /* COPY_RESULT */, cid, 16u, rbuf, sizeof(rbuf));
	if (rlen < 9) {
		(void)xsys_necp_client_action(nfd, 2u /* REMOVE */, cid, 16u, 0, 0u);
		return -2;
	}
	int found = 0;
	uint32_t off = 0u;
	while (off + 5u <= (uint32_t)rlen) {
		uint8_t t = rbuf[off];
		uint32_t l = (uint32_t)rbuf[off + 1u] | ((uint32_t)rbuf[off + 2u] << 8) | ((uint32_t)rbuf[off + 3u] << 16) | ((uint32_t)rbuf[off + 4u] << 24);
		if (off + 5u + l > (uint32_t)rlen) break;
		if (t == 2u /* NECP_CLIENT_RESULT_POLICY_RESULT */ && l == 4u) {
			const uint8_t *vp = rbuf + off + 5u;
			*out_res = (uint32_t)vp[0] | ((uint32_t)vp[1] << 8) | ((uint32_t)vp[2] << 16) | ((uint32_t)vp[3] << 24);
			found = 1;
			break;
		}
		off += 5u + l;
	}
	(void)xsys_necp_client_action(nfd, 2u /* REMOVE */, cid, 16u, 0, 0u);
	return found ? 0 : -3;
}

static uint32_t call_plug2_arm(uint32_t fn, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r3 __asm__("r3") = fn;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"mov pc, r3\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r3)
		:
		: "r2", "r12", "lr", "memory", "cc"
	);
	return r0;
}

static void wq_sec_necp_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4400u + slot, 0x7700u ^ (slot << 4));
	uint32_t old, next;
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_plug_xor) : "memory");
		next = old ^ v;
		uint32_t st = 0u;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_plug_xor), "r"(next) : "memory");
		if (st == 0u) break;
	} while (1);
	do {
		__asm__ volatile("ldrex %0, [%1]" : "=r"(old) : "r"(&g_done_mask) : "memory");
		next = old | (1u << slot);
		uint32_t st = 0u;
		__asm__ volatile("strex %0, %2, [%1]" : "=&r"(st) : "r"(&g_done_mask), "r"(next) : "memory");
		if (st == 0u) break;
	} while (1);
}

int main(int argc, char **argv) {
	if (g_ctor440 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--secnecp-440")) return 0xd2;

	int self_pid = xsys_getpid();
	g_self_pid = self_pid;
	uint32_t tk = xsys_task_self();
	if (self_pid <= 2 || tk == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u) return 0xd3;
	if (xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. Verify non-platform ad-hoc signed binary is rejected by SYS_necp_session_open (522) with -EACCES (-13) */
	if (xsys_necp_session_open(0) != -13) return 0xd4;

	/* 2. Authentic Mach-O Code-Signing Introspection & Hardening via SYS_csops (169) */
	uint32_t cs_st0 = 0xdeadbeefu;
	int cs_rc0 = xsys_csops(0, 0u /* CS_OPS_STATUS */, &cs_st0, 4u);
	if (cs_rc0 != 0 || (cs_st0 & 0x20000001u) != 0x20000001u || (cs_st0 & 0x04000000u) != 0u) return 0xd5;

	uint8_t cdhash[20];
	x_zero(cdhash, sizeof(cdhash));
	if (xsys_csops(0, 5u /* CS_OPS_CDHASH */, cdhash, 20u) != 0) return 0xd6;
	uint32_t cd_or = 0u;
	for (uint32_t i = 0u; i < 20u; i++) cd_or |= cdhash[i];
	if (cd_or == 0u) return 0xd6;

	uint8_t idbuf[64];
	x_zero(idbuf, sizeof(idbuf));
	if (xsys_csops(0, 11u /* CS_OPS_IDENTITY */, idbuf, sizeof(idbuf)) != 0) return 0xd7;
	if (!x_streq((const char *)&idbuf[8], "com.apple.msm8909.sec440")) return 0xd7;

	uint8_t entbuf[256];
	x_zero(entbuf, sizeof(entbuf));
	if (xsys_csops(0, 7u /* CS_OPS_ENTITLEMENTS_BLOB */, entbuf, sizeof(entbuf)) != 0) return 0xd8;
	if (entbuf[0] != 0xfau || entbuf[1] != 0xdeu || entbuf[2] != 0x71u || entbuf[3] != 0x71u) return 0xd8;
	uint32_t ent_len = ((uint32_t)entbuf[4] << 24) | ((uint32_t)entbuf[5] << 16) | ((uint32_t)entbuf[6] << 8) | (uint32_t)entbuf[7];
	if (ent_len < 40u || ent_len > sizeof(entbuf) || !x_contains(entbuf + 8, ent_len - 8u, "com.apple.msm8909.sec440", 24u)) return 0xd8;

	/* Apply CS_RESTRICT (CS_OPS_MARKRESTRICT = 8) & CS_HARD (CS_OPS_SET_STATUS = 9, 0x100) */
	if (xsys_csops(0, 8u /* CS_OPS_MARKRESTRICT */, 0, 0u) != 0) return 0xd9;
	uint32_t set_hard = 0x00000100u; /* CS_HARD */
	if (xsys_csops(0, 9u /* CS_OPS_SET_STATUS */, &set_hard, 4u) != 0) return 0xd9;
	uint32_t cs_st1 = 0u;
	if (xsys_csops(0, 0u /* CS_OPS_STATUS */, &cs_st1, 4u) != 0) return 0xd9;
	if ((cs_st1 & 0x20000901u) != 0x20000901u /* CS_SIGNED | CS_RESTRICT | CS_HARD | CS_VALID */) return 0xd9;

	/* 3. Evaluate Supervisor-Installed Live NECP Firewall Policies (DROP vs PASS) */
	int nfd = xsys_necp_open(0);
	if (nfd < 0) return 0xda;
	uint32_t fw_drop = 0u, fw_pass = 0u;
	if (eval_necp_domain(nfd, "drop440.corp", 13u, &fw_drop) != 0 || fw_drop != 3u /* NECP_POLICY_RESULT_DROP */) return 0xdb;
	if (eval_necp_domain(nfd, "pass440.corp", 13u, &fw_pass) != 0 || fw_pass != 1u /* NECP_POLICY_RESULT_PASS */) return 0xdc;
	xsys_close(nfd);

	/* 4. 64-Bit Guarded Event Queue: SYS_guarded_kqueue_np (443) + change_fdguard_np (444) + kevent_qos (374) + guarded_close_np (442) */
	uint64_t gkey1 = 0x4400deadbeef0001ull;
	uint64_t gkey2 = 0x4400cafebabe0002ull;
	uint64_t zguard = 0ull;
	if (xsys_guarded_kqueue_np(&gkey1, 0u) != -22 /* -EINVAL */) return 0xdd;
	if (xsys_guarded_kqueue_np(&zguard, 3u) != -22 /* -EINVAL */) return 0xdd;

	int gkq = xsys_guarded_kqueue_np(&gkey1, 3u /* GUARD_CLOSE | GUARD_DUP */);
	if (gkq < 0) return 0xdd;

	struct proc_fdinfo440 fds[16];
	x_zero(fds, sizeof(fds));
	int fbytes = xsys_proc_info(2 /* PIDINFO */, self_pid, 1u /* PROC_PIDLISTFDS */, 0u, 0u, fds, (int32_t)sizeof(fds));
	int saw_gkq = 0;
	for (int i = 0; i < fbytes / (int)sizeof(struct proc_fdinfo440) && i < 16; i++) {
		if (fds[i].proc_fd == gkq && fds[i].proc_fdtype == 5u /* PROX_FDTYPE_KQUEUE */) saw_gkq = 1;
	}
	if (!saw_gkq) return 0xdd;

	struct kevent_qos440 kev_in, kev_out;
	x_zero(&kev_in, sizeof(kev_in));
	kev_in.ident = 0x4400ull;
	kev_in.filter = -10; /* EVFILT_USER */
	kev_in.flags = 0x0025u; /* EV_ADD | EV_ENABLE | EV_CLEAR */
	kev_in.qos = 0x000008ff;
	kev_in.udata = 0x4400cafe12345678ull;
	if (xsys_kevent_qos(gkq, &kev_in, 1, 0, 0, 0, 0, 0u) != 0) return 0xde;

	/* Rotate 64-bit guard key live while EVFILT_USER knote is active */
	if (xsys_change_fdguard(gkq, &gkey1, 3u, &gkey2, 3u, 0) != 0) return 0xde;

	x_zero(&kev_in, sizeof(kev_in));
	x_zero(&kev_out, sizeof(kev_out));
	kev_in.ident = 0x4400ull;
	kev_in.filter = -10;
	kev_in.qos = 0x000008ff;
	kev_in.fflags = 0x01000000u; /* NOTE_TRIGGER */
	kev_in.udata = 0x4400cafe12345678ull;
	if (xsys_kevent_qos(gkq, &kev_in, 1, &kev_out, 1, 0, 0, 1u /* KEVENT_FLAG_IMMEDIATE */) != 1) return 0xde;
	if (kev_out.ident != 0x4400ull || kev_out.filter != -10 || kev_out.udata != 0x4400cafe12345678ull) return 0xde;

	if (xsys_guarded_close(gkq, &gkey2) != 0) return 0xde;

	/* 5. Mach Registration (0x4401) + XPC0 CoW OOL bplist00 RPC (0x4402..0x4404) */
	uint32_t bs = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xdf;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4400beefu, 0u, &gport) != 0 || gport == 0u) return 0xdf;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1;
		uint16_t sp_pad2;
		uint8_t  sp_disp, sp_type;
		uint32_t srv_pid;
		uint32_t cs_status;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t  tr[24];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t  ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs;
	reg_msg.id = 0x4401;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 19u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	reg_msg.cs_status = cs_st1;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xdf;
	xsys_mach_port_dealloc(tk, bs);

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xe0;
	if (req_msg.id != 0x4402 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504330u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) return 0xe0;
	uint32_t reply_port = req_msg.remote;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	uint64_t pol_cnt = 0ull;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 || vt != 2u || op_len != 11u || !x_memeq(op_ptr, "necp_cs_gkq", 11u)) return 0xe0;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "pol_cnt", &vt, &pol_cnt, 0, 0) != 0 || vt != 1u || pol_cnt != 2ull) return 0xe0;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 || vt != 3u || tk_len != 8u || !x_memeq(tk_ptr, "SECNEC40", 8u)) return 0xe0;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* 6. 4-Core GCD Workqueue Burst + dlclose (4 -> 3) + ST7789 Amber-Gold Band 140..164 (0xfd20) */
	uint32_t wfn = (uint32_t)&wq_sec_necp_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xe1;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xe1;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe1;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(140u, 164u, 0xfd20u /* Amber-Gold */, &fb_hash) != 0) return 0xe1;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe2;
	struct xcf_kv440 kvs[6] = {
		{ "status",   2u, 0ull,                 "SN440",  5u },
		{ "wq_xor",   1u, (uint64_t)g_plug_xor, 0,        0u },
		{ "fw_drop",  1u, (uint64_t)fw_drop,    0,        0u },
		{ "fw_pass",  1u, (uint64_t)fw_pass,    0,        0u },
		{ "cs_flags", 1u, (uint64_t)cs_st1,     0,        0u },
		{ "cdhash",   3u, 0ull,                 cdhash,   20u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 6u);
	if (bp_len <= 48) return 0xe2;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4403;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504330u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe2;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4404) return 0xe2;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4400beefu, 0u) != 0) return 0xe2;
	return 0x74;
}
