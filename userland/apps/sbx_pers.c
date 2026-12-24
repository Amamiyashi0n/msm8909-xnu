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

struct xcf_kv441 {
	const char *key;
	uint32_t    vtype;
	uint64_t    u64_val;
	const void *ptr_val;
	uint32_t    ptr_len;
};

struct user32_mac441 {
	uint32_t m_buflen;
	uint32_t m_string;
};

struct sbx_init441 {
	uint32_t prof_ptr;
	uint32_t flags;
};

struct kpersona_info441 {
	uint32_t persona_info_version;
	uint32_t persona_id;
	int32_t  persona_type;
	uint32_t persona_gid;
	uint32_t persona_ngroups;
	uint32_t persona_groups[16];
	uint32_t persona_gmuid;
	char     persona_name[256];
	uint32_t persona_uid;
} __attribute__((packed));

_Static_assert(sizeof(struct kpersona_info441) == 348, "kpersona_info441 size");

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
extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_file_unlink439(const char *path);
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

extern uint32_t xsys_getuid441(void);
extern uint32_t xsys_geteuid441(void);
extern uint32_t xsys_getgid441(void);
extern uint32_t xsys_getegid441(void);
extern int xsys_task_for_pid441(uint32_t tport, int32_t pid, uint32_t *out_t);
extern int xsys_task_inspect_for_pid(uint32_t tport, int32_t pid, uint32_t *out_t);
extern int xsys_mac_syscall(const char *policy, int32_t call, const void *arg);
extern int xsys_mac_get_proc(void *mac_p);
extern int xsys_mac_set_proc(const void *mac_p);
extern int xsys_csrctl(uint32_t op, void *uaddr, uint32_t usize);
extern int xsys_persona(uint32_t op, uint32_t flags, void *info, void *id, void *idlen, const char *path);
extern int xsys_mig_task_info441(uint32_t task_port, uint32_t reply_port, int32_t flavor, uint32_t req_cnt, uint32_t *out_cnt, uint32_t *out_words);

static volatile uint32_t g_ctor441 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void sbxpers441_ctor(void) {
	g_ctor441 = xsys_step_order(2u);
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

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static void x_str_set(char *dst, uint32_t cap, const char *src) {
	x_zero(dst, cap);
	for (uint32_t i = 0u; i + 1u < cap && src[i] != 0; i++) dst[i] = src[i];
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

static void wq_sbx_pers_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4410u + slot, 0x8810u ^ (slot << 4));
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
	if (g_ctor441 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--sbxpers-441")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. Multi-User Persona & Alternate UID/GID 501 Container Introspection */
	if (xsys_getuid441() != 501u || xsys_geteuid441() != 501u ||
	    xsys_getgid441() != 501u || xsys_getegid441() != 501u) return 0xd4;

	uint32_t my_pna = 0u;
	if (xsys_persona(4u /* PERSONA_OP_GET */, 0u, 0, &my_pna, 0, 0) != 0 ||
	    my_pna == 0u || my_pna == 0xffffffffu) return 0xd5;

	struct kpersona_info441 kinfo;
	x_zero(&kinfo, sizeof(kinfo));
	kinfo.persona_info_version = 2u;
	if (xsys_persona(5u /* PERSONA_OP_INFO */, 0u, &kinfo, &my_pna, 0, 0) != 0) return 0xd5;
	if (kinfo.persona_id != my_pna || kinfo.persona_type != 2 /* PERSONA_MANAGED */ ||
	    kinfo.persona_uid != 501u || !x_streq(kinfo.persona_name, "app.sbx441")) return 0xd5;

	char pna_path[64];
	x_zero(pna_path, sizeof(pna_path));
	if (xsys_persona(8u /* PERSONA_OP_GETPATH */, 0u, 0, &my_pna, 0, pna_path) != 0 ||
	    !x_streq(pna_path, "/tmp/pna441")) return 0xd5;

	/* Unentitled non-platform uid=501 child cannot destroy persona (-EPERM = -1) */
	if (xsys_persona(3u /* PERSONA_OP_DEALLOC */, 0u, 0, &my_pna, 0, 0) != -1) return 0xd5;

	/* 2. SIP Introspection via SYS_csrctl (483) from uid=501 container */
	uint32_t csr_cfg = 0xdeadbeefu;
	if (xsys_csrctl(1u /* GET_ACTIVE_CONFIG */, &csr_cfg, 4u) != 0 || csr_cfg != 0u) return 0xd6;
	uint32_t csr_tfp = 4u; /* CSR_ALLOW_TASK_FOR_PID */
	if (xsys_csrctl(0u /* CHECK */, &csr_tfp, 4u) != -1 /* -EPERM */) return 0xd6;

	/* 3. Initial MACF Label (sbx/none) & Pre-Sandbox Access to /tmp/sbx_secret441 */
	char mbuf[64];
	struct user32_mac441 umac;
	x_str_set(mbuf, sizeof(mbuf), "sbx");
	umac.m_buflen = sizeof(mbuf);
	umac.m_string = (uint32_t)mbuf;
	if (xsys_mac_get_proc(&umac) != 0 || !x_streq(mbuf, "sbx/none")) return 0xd7;

	int sfd0 = xsys_open("/tmp/sbx_secret441", 0u /* O_RDONLY */, 0u);
	if (sfd0 < 0) return 0xd7;
	char sdata[16];
	x_zero(sdata, sizeof(sdata));
	int snr = xsys_read(sfd0, sdata, 12u);
	xsys_close(sfd0);
	if (snr != 12 || !x_memeq(sdata, "TOPSECRET441", 12u)) return 0xd7;

	/* 4. Attach Seatbelt WebContent Sandbox via SYS___mac_syscall (381) */
	const char *prof_wc = "com.apple.WebContent";
	struct sbx_init441 sinit;
	sinit.prof_ptr = (uint32_t)prof_wc;
	sinit.flags = 0x0003u; /* DENY_SECRET_VFS (0x1) | DENY_TASK_CONTROL (0x2) */
	if (xsys_mac_syscall("Sandbox", 0, &sinit) != 0) return 0xd8;
	/* Re-init after confinement must fail with -EPERM (-1) */
	if (xsys_mac_syscall("Sandbox", 0, &sinit) != -1) return 0xd8;

	x_str_set(mbuf, sizeof(mbuf), "sbx");
	if (xsys_mac_get_proc(&umac) != 0 || !x_streq(mbuf, "sbx/com.apple.WebContent:0x0003")) return 0xd8;

	/* MACF VFS blocks /tmp/sbx_secret441 open & unlink while /tmp/sbx_allow441 R/W still works */
	if (xsys_open("/tmp/sbx_secret441", 0u, 0u) != -1) return 0xd9;
	if (xsys_file_unlink439("/tmp/sbx_secret441") != -1) return 0xd9;

	int afd_rw = xsys_open("/tmp/sbx_allow441", 0x0402u /* O_RDWR | O_TRUNC */, 0u);
	if (afd_rw < 0) return 0xd9;
	if (xsys_write(afd_rw, "SANDBOX_RW441", 13u) != 13) { xsys_close(afd_rw); return 0xd9; }
	xsys_close(afd_rw);

	/* 5. MACF Task Port Flavor Gate: task_for_pid (-45) blocked vs task_inspect_for_pid (538) allowed */
	uint32_t bad_ctrl = 0u;
	if (xsys_task_for_pid441(tk, self_pid, &bad_ctrl) == 0 || bad_ctrl != 0u) return 0xda;

	uint32_t insp_port = 0u;
	if (xsys_task_inspect_for_pid(tk, self_pid, &insp_port) != 0 || insp_port == 0u) return 0xda;

	uint32_t ti_cnt = 0u, ti_words[24];
	x_zero(ti_words, sizeof(ti_words));
	if (xsys_mig_task_info441(insp_port, rport, 20 /* TASK_BASIC_INFO_32 */, 20u, &ti_cnt, ti_words) != 0) return 0xdb;
	uint32_t insp_vsz = ti_words[1];
	if (insp_vsz == 0u) return 0xdb;
	/* ASLR dyld info (flavor 17 -> task_read_t) & VM mutation (-10 -> task_t) MUST fail on IKOT_TASK_INSPECT */
	if (xsys_mig_task_info441(insp_port, rport, 17 /* TASK_DYLD_INFO */, 3u, &ti_cnt, ti_words) == 0) return 0xdb;
	uint32_t bad_va = 0u;
	if (xsys_vm_allocate(insp_port, &bad_va, 4096u) == 0) return 0xdb;
	xsys_mach_port_dealloc(tk, insp_port);

	/* 6. Monotonic Sandbox Tightening via SYS___mac_set_proc (387) */
	x_str_set(mbuf, sizeof(mbuf), "sbx/none");
	umac.m_buflen = 9u;
	if (xsys_mac_set_proc(&umac) != -1) return 0xdc;
	x_str_set(mbuf, sizeof(mbuf), "sbx/com.apple.WebContent:0x0001");
	umac.m_buflen = 32u;
	if (xsys_mac_set_proc(&umac) != -1) return 0xdc;
	x_str_set(mbuf, sizeof(mbuf), "sbx/container:0x000f");
	umac.m_buflen = 21u;
	if (xsys_mac_set_proc(&umac) != -1) return 0xdc;

	x_str_set(mbuf, sizeof(mbuf), "sbx/com.apple.WebContent:0x000b");
	umac.m_buflen = 32u;
	if (xsys_mac_set_proc(&umac) != 0) return 0xdc;

	x_str_set(mbuf, sizeof(mbuf), "sbx");
	umac.m_buflen = sizeof(mbuf);
	if (xsys_mac_get_proc(&umac) != 0 || !x_streq(mbuf, "sbx/com.apple.WebContent:0x000b")) return 0xdc;

	/* Writes to /tmp/sbx_allow441 are now denied by MACF VFS while O_RDONLY still succeeds! */
	if (xsys_open("/tmp/sbx_allow441", 1u /* O_WRONLY */, 0u) != -1) return 0xdd;
	if (xsys_open("/tmp/sbx_allow441", 2u /* O_RDWR */, 0u) != -1) return 0xdd;
	int afd_ro = xsys_open("/tmp/sbx_allow441", 0u /* O_RDONLY */, 0u);
	if (afd_ro < 0) return 0xdd;
	char rback[16];
	x_zero(rback, sizeof(rback));
	int anr = xsys_read(afd_ro, rback, 13u);
	xsys_close(afd_ro);
	if (anr != 13 || !x_memeq(rback, "SANDBOX_RW441", 13u)) return 0xdd;

	/* 7. Mach Registration (0x4411) + XPC1 CoW OOL bplist00 RPC (0x4412..0x4414) */
	uint32_t bs = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xdf;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4410beefu, 0u, &gport) != 0 || gport == 0u) return 0xdf;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t  id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1;
		uint16_t sp_pad2;
		uint8_t  sp_disp, sp_type;
		uint32_t srv_pid;
		uint32_t pna_id;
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
	reg_msg.id = 0x4411;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 19u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	reg_msg.pna_id = my_pna;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xdf;
	xsys_mach_port_dealloc(tk, bs);

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xe0;
	if (req_msg.id != 0x4412 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) return 0xe0;
	uint32_t reply_port = req_msg.remote;

	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	uint64_t exp_uid = 0ull;
	const void *req_blob = (const void *)req_msg.ool_addr;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 || vt != 2u || op_len != 11u || !x_memeq(op_ptr, "sbx_persona", 11u)) return 0xe0;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "exp_uid", &vt, &exp_uid, 0, 0) != 0 || vt != 1u || exp_uid != 501ull) return 0xe0;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 || vt != 3u || tk_len != 8u || !x_memeq(tk_ptr, "SBXPNA41", 8u)) return 0xe0;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	/* 8. 4-Core GCD Workqueue Burst + dlclose (4 -> 3) + ST7789 Royal-Violet Band 112..136 (0x781f) */
	uint32_t wfn = (uint32_t)&wq_sbx_pers_worker;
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
	if (xui_render_and_hash(112u, 136u, 0x781fu /* Royal-Violet */, &fb_hash) != 0) return 0xe1;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe2;
	struct xcf_kv441 kvs[6] = {
		{ "status",    2u, 0ull,                 "SP441",  5u },
		{ "wq_xor",    1u, (uint64_t)g_plug_xor, 0,        0u },
		{ "pna_id",    1u, (uint64_t)my_pna,     0,        0u },
		{ "uid",       1u, 501ull,               0,        0u },
		{ "sbx_flags", 1u, 0x000bull,            0,        0u },
		{ "insp_vsz",  1u, (uint64_t)insp_vsz,   0,        0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 6u);
	if (bp_len <= 48) return 0xe2;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4413;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe2;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4414) return 0xe2;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4410beefu, 0u) != 0) return 0xe2;
	xsys_mach_port_dealloc(tk, rport);
	return 0x75;
}
