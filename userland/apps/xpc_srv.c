typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;

struct xdl_info32 {
	const char *dli_fname;
	uint32_t    dli_fbase;
	const char *dli_sname;
	uint32_t    dli_saddr;
};

struct proc_bsdshortinfo32 {
	uint32_t pbsi_pid, pbsi_ppid, pbsi_pgid, pbsi_status;
	char     pbsi_comm[16];
	uint32_t pbsi_flags, pbsi_uid, pbsi_gid, pbsi_ruid, pbsi_rgid, pbsi_svuid, pbsi_svgid, pbsi_rfu;
};

struct proc_taskinfo32 {
	uint64_t pti_virtual_size, pti_resident_size, pti_total_user, pti_total_system, pti_threads_user, pti_threads_system;
	int32_t  pti_policy, pti_faults, pti_pageins, pti_cow_faults, pti_messages_sent, pti_messages_received;
	int32_t  pti_syscalls_mach, pti_syscalls_unix, pti_csw, pti_threadnum, pti_numrunning, pti_priority;
};

struct proc_fdinfo32 {
	int32_t  proc_fd;
	uint32_t proc_fdtype;
};

struct xpc_kv32 {
	char     key[12];
	uint32_t type; /* 1=u32, 2=str16 */
	union {
		uint32_t u32;
		char     str[16];
	};
};

struct xpc_dict32 {
	uint32_t magic; /* 0x58504333 "XPC3" */
	uint32_t count;
	struct xpc_kv32 items[4];
};

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dladdr(uint32_t addr, void *info);
extern uint32_t xsys_dyld_image_count(void);
extern uint32_t xsys_dyld_get_image_header(uint32_t idx);
extern const char *xsys_dyld_get_image_name(uint32_t idx);
extern int xsys_proc_info(int32_t callnum, int32_t pid, uint32_t flavor, uint32_t arg_lo, uint32_t arg_hi, void *buf, int32_t bufsz);
extern int xsys_proc_setthreadname(const char *name);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_mach_port_destruct_guarded(uint32_t task, uint32_t port, int32_t srdelta, uint32_t guard_lo, uint32_t guard_hi);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

static volatile uint32_t g_srv_ctor = 0u;

__attribute__((constructor))
static void srv_ctor(void) {
	g_srv_ctor = xsys_step_order(2u);
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static void x_strcpy(char *d, const char *s) {
	while (*s) *d++ = *s++;
	*d = 0;
}

static __attribute__((noinline)) uint32_t call_plug2(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

int main(int argc, char **argv) {
	if (g_srv_ctor != 3u || xsys_step_order(3u) != 4u) return 0xe1;
	if (argc != 2 || !x_streq(argv[1], "--xpc-433")) return 0xe2;

	/* 1. Set kernel thread name via SYS_proc_info (PROC_SELFSET_THREADNAME) */
	if (xsys_proc_setthreadname("xpc.srv.433") != 0) return 0xe3;

	/* 2. Verify initial 3 images, then hot-load /tmp/libplug433.dylib via libSystem dlopen()! */
	if (xsys_dyld_image_count() != 3u) return 0xe4;
	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xe5;
	if (!x_streq(xsys_dyld_get_image_name(3u), "/tmp/libplug433.dylib")) return 0xe6;

	uint32_t plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (plug_fn == 0u) return 0xe7;
	struct xdl_info32 dli;
	x_zero(&dli, sizeof(dli));
	if (xsys_dladdr(plug_fn, &dli) != 1 || !x_streq(dli.dli_fname, "/tmp/libplug433.dylib") || dli.dli_fbase != xsys_dyld_get_image_header(3u)) {
		return 0xe8;
	}

	/* 3. Native SYS_proc_info (336): LISTPIDS + PID 1 SHORTBSDINFO + self TASKINFO + self LISTFDS */
	int pids[32];
	x_zero(pids, sizeof(pids));
	int pbytes = xsys_proc_info(1 /* LISTPIDS */, 1 /* PROC_ALL_PIDS */, 0u, 0u, 0u, pids, sizeof(pids));
	if (pbytes < 12) return 0xe9;
	int npids = pbytes / 4, saw_p1 = 0, self_pid = xsys_getpid(), saw_self = 0;
	for (int i = 0; i < npids; i++) {
		if (pids[i] == 1) saw_p1 = 1;
		if (pids[i] == self_pid) saw_self = 1;
	}
	if (!saw_p1 || !saw_self) return 0xea;

	struct proc_bsdshortinfo32 p1_bsd;
	x_zero(&p1_bsd, sizeof(p1_bsd));
	if (xsys_proc_info(2 /* PIDINFO */, 1, 13u /* SHORTBSDINFO */, 0u, 0u, &p1_bsd, sizeof(p1_bsd)) != (int)sizeof(p1_bsd)) return 0xeb;
	if (p1_bsd.pbsi_pid != 1u || p1_bsd.pbsi_comm[0] != 'l' || p1_bsd.pbsi_comm[1] != 'a') return 0xec;

	struct proc_taskinfo32 stinfo;
	x_zero(&stinfo, sizeof(stinfo));
	if (xsys_proc_info(2 /* PIDINFO */, self_pid, 4u /* TASKINFO */, 0u, 0u, &stinfo, sizeof(stinfo)) != (int)sizeof(stinfo)) return 0xed;
	if (stinfo.pti_resident_size == 0ull || stinfo.pti_syscalls_unix <= 0 || stinfo.pti_threadnum < 1) return 0xee;

	struct proc_fdinfo32 fds[16];
	x_zero(fds, sizeof(fds));
	int fdbytes = xsys_proc_info(2 /* PIDINFO */, self_pid, 1u /* LISTFDS */, 0u, 0u, fds, sizeof(fds));
	if (fdbytes < 8) return 0xef;
	int nfds = fdbytes / 8;

	/* 4. Construct strict 64-bit Guarded Mach Service Port (-24) & publish over TASK_BOOTSTRAP_PORT! */
	uint32_t tk = xsys_task_self();
	uint32_t gport = 0u;
	/* On 32-bit XNU (!__LP64__), ipc_port->ip_context (mach_port_context_t) is 32-bit vm_offset_t */
	if (xsys_mach_port_construct_guarded(tk, 0x31u /* GUARD|SEND|STRICT */, 8u, 0xbeefcafeu, 0u, &gport) != 0 || gport == 0u) {
		return 0xf0;
	}

	uint32_t bs = 0u;
	if (xsys_get_bootstrap_port(&bs) != 0 || bs == 0u) return 0xf1;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t pname, pad1; uint16_t pad2; uint8_t disp, type;
		uint32_t srv_pid;
	} reg_msg;
	#pragma pack(pop)
	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs;
	reg_msg.id = 0x4331;
	reg_msg.desc_cnt = 1u;
	reg_msg.pname = gport;
	reg_msg.disp = 20u; /* MAKE_SEND */
	reg_msg.type = 0u;  /* PORT_DESCRIPTOR */
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xf2;
	xsys_mach_port_dealloc(tk, bs);

	/* 5. Receive XPC-Lite Dictionary RPC request on guarded gport! */
	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		struct xpc_dict32 dict;
		uint8_t tr[16];
	} rx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		struct xpc_dict32 dict;
	} tx;
	#pragma pack(pop)
	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x102u, 0u, sizeof(rx), gport, 2000u) != 0) return 0xf3;
	if (rx.id != 0x4332 || rx.dict.magic != 0x58504333u || rx.dict.count != 3u) return 0xf4;
	if (!x_streq(rx.dict.items[0].key, "cmd") || !x_streq(rx.dict.items[0].str, "eval_proc")) return 0xf5;
	uint32_t arg_a = rx.dict.items[1].u32;
	uint32_t arg_b = rx.dict.items[2].u32;
	uint32_t eval_res = call_plug2(plug_fn, arg_a, arg_b);
	if (eval_res == 0u) return 0xf6;

	x_zero(&tx, sizeof(tx));
	tx.bits = 18u; /* MOVE_SEND_ONCE */
	tx.size = sizeof(tx);
	tx.remote = rx.remote;
	tx.id = 0x4333;
	tx.dict.magic = 0x58504333u;
	tx.dict.count = 4u;
	x_strcpy(tx.dict.items[0].key, "eval");  tx.dict.items[0].type = 1u; tx.dict.items[0].u32 = eval_res;
	x_strcpy(tx.dict.items[1].key, "nimgs"); tx.dict.items[1].type = 1u; tx.dict.items[1].u32 = xsys_dyld_image_count();
	x_strcpy(tx.dict.items[2].key, "npids"); tx.dict.items[2].type = 1u; tx.dict.items[2].u32 = (uint32_t)npids;
	x_strcpy(tx.dict.items[3].key, "p1");    tx.dict.items[3].type = 2u; x_strcpy(tx.dict.items[3].str, p1_bsd.pbsi_comm);
	if (xsys_mach_msg(&tx, 1u, sizeof(tx), 0u, 0u, 0u) != 0) return 0xf7;

	/* Wait for supervisor ack (0x4334) after supervisor inspects 4-image dyld_all_image_infos! */
	x_zero(&rx, sizeof(rx));
	if (xsys_mach_msg(&rx, 0x102u, 0u, sizeof(rx), gport, 2000u) != 0 || rx.id != 0x4334 || nfds < 1) return 0xf8;

	/* 6. Tear down strict guarded port with exact 64-bit guard (-25)! */
	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0xbeefcafeu, 0u) != 0) return 0xf9;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(252u, 276u, 0x07ffu, &fb_hash) != 0 || fb_hash == 0u) return 0xfa;

	return 0x6d;
}
