/*
 * Milestone #471: userland/apps/sky_psynch.c (/tmp/sky_psynch471, armv7k MH_PIE, 0 blx, exit 0x94)
 * 1. All 12 Apple Skywalk Nexus & Channel Syscalls (503..514) + Zero-Copy Bidirectional NEXUS_TYPE_USER_PIPE:
 * - 503 __nexus_open, 504 __nexus_register ("msm_upipe471", NEXUS_TYPE_USER_PIPE), 506 __nexus_create
 * - 508 __nexus_get_opt (NXOPT_NEXUS_PROV_ENTRY & NXOPT_NEXUS_LIST)
 * - 509 __nexus_set_opt (NXOPT_NEXUS_BIND & NXOPT_NEXUS_UNBIND with NBR_MATCH_PID | NBR_MATCH_KEY)
 * - 510 __channel_open (SERVER port 1 & CLIENT port 0 guarded channels mapped via IOSKMapperCreate)
 * - 511 __channel_get_info (32-bit cinfo_mem_base, CSM_CURRENT_VERSION=18, CSM_ACTIVE)
 * - 514 __channel_set_opt & 513 __channel_get_opt (CHOPT_TX_LOWAT_THRESH & CHOPT_RX_LOWAT_THRESH)
 * - 512 __channel_sync (bidirectional zero-copy SD_SWAP quantum TX/RX: "SKYWALK_SRV2CLI_471!" & "SKYWALK_CLI2SRV_471!")
 * - Clean guarded teardown via 442 guarded_close_np + 507 __nexus_destroy + 505 __nexus_deregister
 * 2. Complete Remaining 6 psynch R/W & CV Syscalls (297..300, 309, 312) + Pthread MarkCancel & SemWait (332, 334)
 * (forked child EXIT:0000005d verifying __pthread_markcancel -> __semwait_signal -EINTR)
 * 3. Coalition I/O Logical-Writes Ledger (532 coalition_ledger), Device/File revoke (56), usrctl (445),
 * and 48-Byte Stack-Spill Thread Voucher Telemetry (451 telemetry TELEMETRY_CMD_VOUCHER_NAME)
 * 4. 10 Untouched mach_host & host_priv MIG Routines (200, 203, 215, 217, 221 & 400, 402, 403, 423, 424)
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Electric-Cyan Band 280..300 (0x07ff) + XPC1 "SP471"
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

/* Exact 32-bit armv7k Apple Skywalk kernel ABI structures (natural alignment + explicit aligned(8)/aligned(64)) */
struct sk_nxctl_init471 {
	uint32_t ni_version;
	uint32_t __ni_align;
	uint64_t ni_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_nxctl_init471) == 16, "nxctl_init must be 16 bytes");

struct sk_nxprov_params471 {
	uint8_t nxp_name[64];
	uint32_t nxp_namelen;
	int32_t nxp_type;
	int32_t nxp_md_type;
	int32_t nxp_md_subtype;
	uint32_t nxp_flags;
	uint32_t nxp_format;
	uint32_t nxp_tx_rings;
	uint32_t nxp_rx_rings;
	uint32_t nxp_tx_slots;
	uint32_t nxp_rx_slots;
	uint32_t nxp_buf_size;
	uint32_t nxp_meta_size;
	uint32_t nxp_stats_size;
	uint32_t nxp_pipes;
	int32_t nxp_extensions;
	uint32_t nxp_mhints;
	uint32_t nxp_ifindex;
	uint32_t nxp_flowadv_max;
	int32_t nxp_qmap;
	uint32_t nxp_capabilities;
	uint32_t nxp_nexusadv_size;
	uint32_t nxp_max_frags;
	uint32_t nxp_reject_on_close;
	uint32_t nxp_large_buf_size;
} __attribute__((aligned(64)));

struct sk_nxprov_reg471 {
	uint32_t nxpreg_version;
	uint32_t nxpreg_requested;
	struct sk_nxprov_params471 nxpreg_params;
};

struct sk_nxprov_reg_ent471 {
	uint8_t npre_prov_uuid[16];
	struct sk_nxprov_params471 npre_prov_params;
};

struct sk_nx_list_req471 {
	uint8_t nl_prov_uuid[16];
	uint32_t nl_num_nx_uuids;
	uint32_t __nl_align;
	uint32_t nl_nx_uuids;
};

struct sk_nx_bind_req471 {
	uint8_t nb_nx_uuid[16];
	uint16_t nb_port;
	uint32_t nb_flags;
	uint8_t nb_exec_uuid[16];
	uint32_t nb_key;
	uint32_t nb_key_len;
	int32_t nb_pid;
};

struct sk_nx_unbind_req471 {
	uint8_t nu_nx_uuid[16];
	uint16_t nu_port;
};

struct sk_ch_ev_thresh471 {
	int32_t cet_unit;
	uint32_t cet_value;
};

struct sk_ch_init471 {
	uint32_t ci_version;
	uint32_t ci_ch_mode;
	uint32_t ci_ch_ring_id;
	uint16_t ci_nx_port;
	uint8_t ci_nx_uuid[16];
	uint32_t ci_key;
	uint32_t ci_key_len;
	uint32_t __ci_align;
	struct sk_ch_ev_thresh471 ci_tx_lowat;
	struct sk_ch_ev_thresh471 ci_rx_lowat;
	uint64_t ci_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_ch_init471) == 72, "ch_init must be 72 bytes");

struct sk_ch_info471 {
	union {
		uint64_t cinfo_ch_id_64[2] __attribute__((aligned(8)));
		uint32_t cinfo_ch_id_32[4];
		uint8_t cinfo_ch_id[16];
	};
	uint32_t cinfo_ch_mode;
	uint32_t cinfo_ch_ring_id;
	struct sk_nxprov_params471 cinfo_nxprov_params;
	uint8_t cinfo_nx_uuid[16];
	uint16_t cinfo_nx_port;
	uint32_t cinfo_num_bufs;
	uint32_t cinfo_mem_map_size;
	uint32_t cinfo_mem_base;
	uint32_t cinfo_schema_offset;
	uint32_t cinfo_first_tx_ring;
	uint32_t cinfo_last_tx_ring;
	uint32_t cinfo_first_rx_ring;
	uint32_t cinfo_last_rx_ring;
	struct sk_ch_ev_thresh471 cinfo_tx_lowat;
	struct sk_ch_ev_thresh471 cinfo_rx_lowat;
} __attribute__((aligned(64)));
_Static_assert(sizeof(struct sk_ch_info471) == 384, "ch_info must be 384 bytes");

struct sk_csm_ofs471 {
	uint32_t ring_off;
	uint32_t sd_off;
};

struct sk_csm471 {
	uint32_t csm_ver;
	volatile uint32_t csm_flags;
	char csm_kern_name[256];
	uint8_t csm_kern_uuid[16];
	uint32_t csm_tx_rings;
	uint32_t csm_rx_rings;
	uint32_t csm_allocator_ring_pairs;
	uint32_t csm_num_event_rings;
	uint32_t csm_large_buf_alloc_rings;
	uint32_t csm_flowadv_max;
	uint32_t csm_flowadv_ofs __attribute__((aligned(8)));
	uint64_t csm_md_redzone_cookie __attribute__((aligned(8)));
	int32_t csm_md_type;
	int32_t csm_md_subtype;
	uint32_t csm_stats_ofs __attribute__((aligned(8)));
	int32_t csm_stats_type;
	uint32_t csm_nexusadv_ofs __attribute__((aligned(8)));
	struct sk_csm_ofs471 csm_ring_ofs[2] __attribute__((aligned(8)));
};

struct sk_ring471 {
	volatile uint32_t ring_head;
	volatile uint32_t ring_tail;
	volatile uint32_t ring_khead;
	uint32_t ring_num_slots;
	uint32_t ring_def_buf_size;
	uint32_t ring_large_buf_size;
	uint16_t ring_md_size;
	uint16_t ring_bft_size;
	uint16_t ring_id;
	uint16_t ring_kind;
	uint32_t ring_def_buf_base __attribute__((aligned(8)));
	uint32_t ring_large_buf_base __attribute__((aligned(8)));
	uint32_t ring_md_base __attribute__((aligned(8)));
	uint32_t ring_sd_base __attribute__((aligned(8)));
	uint32_t ring_bft_base __attribute__((aligned(8)));
	volatile uint64_t ring_sync_time __attribute__((aligned(8)));
	volatile uint64_t ring_notify_time __attribute__((aligned(8)));
	volatile uint32_t ring_alloc_ws;
	volatile uint32_t ring_alloc_buf_ws;
};

struct sk_slot_desc471 {
	union {
		struct {
			uint32_t sd_md_idx;
			uint16_t sd_flags;
			uint16_t sd_len;
		};
		uint64_t _sd_private[1];
	};
};
_Static_assert(sizeof(struct sk_slot_desc471) == 8, "slot_desc must be 8 bytes");

struct sk_buflet471 {
	union {
		uint64_t __buflet_next;
		uint32_t __nbft_addr;
	};
	uint32_t __baddr;
	uint32_t __bft_idx;
	uint32_t __bidx;
	uint32_t __nbft_idx;
	uint32_t __dlim;
	uint32_t __doff;
	uint32_t __dlen;
	uint16_t __flag;
} __attribute__((packed));
_Static_assert(sizeof(struct sk_buflet471) == 38, "buflet must be 38 bytes");

struct sk_quantum471 {
	uint8_t __q_flow_id[16];
	uint32_t __q_len;
	uint32_t __q_svc_class;
	volatile uint16_t __q_flags;
	uint16_t __q_pad[3];
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_quantum471) == 32, "__quantum must be 32 bytes");

struct sk_uquantum471 {
	struct sk_quantum471 qum_com;
	struct sk_buflet471 qum_buf[1];
	uint16_t qum_usecnt;
} __attribute__((aligned(8)));

#pragma pack(push, 1)
struct cf_kv471 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct mig_hdr471 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc471 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};

struct statfs64_471 {
	uint32_t f_bsize;
	int32_t f_iosize;
	uint64_t f_blocks, f_bfree, f_bavail, f_files, f_ffree;
	int32_t f_fsid[2];
	uint32_t f_owner, f_type, f_flags, f_fssubtype;
	char f_fstypename[16];
	char f_mntonname[1024];
	char f_mntfromname[1024];
	uint32_t f_flags_ext;
	uint32_t f_reserved[7];
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_thread_self(void);
extern uint32_t xsys_host_self(void);
extern uint32_t xsys_reply_port441(void);
extern int xsys_port_alloc471(uint32_t task, uint32_t right, uint32_t *out_name);
extern int xsys_port_insert471(uint32_t task, uint32_t name, uint32_t poly, uint32_t polyPoly);
extern int xsys_port_mod_refs471(uint32_t task, uint32_t name, uint32_t right, int32_t delta);
extern int xsys_mach_port_dealloc(uint32_t task, uint32_t name);
extern int xsys_mach_msg(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to);
extern int xsys_vm_allocate(uint32_t task, uint32_t *out_va, uint32_t sz);
extern int xsys_vm_deallocate(uint32_t task, uint32_t va, uint32_t sz);
extern int xsys_get_bootstrap_port(uint32_t *out_bs);
extern int xsys_mach_port_construct_guarded(uint32_t task, uint32_t flags, uint32_t qlimit, uint32_t guard_lo, uint32_t guard_hi, uint32_t *out_port);
extern int xsys_guarded_close(int fd, const uint64_t *guard);
extern int xsys_voucher_create_userdata(uint32_t host, const void *data, uint32_t len, uint32_t *out_vport);
extern int xsys_coalition_ctl(uint32_t op, uint64_t *cid, uint32_t flags);
extern int xsys_psynch_rw_unlock445(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_sem_signal459(uint32_t sem);
extern uint32_t xsys_dlopen(const char *path, int mode);
extern uint32_t xsys_dlsym(uint32_t handle, const char *sym);
extern int xsys_dlclose(uint32_t handle);
extern uint32_t xsys_dyld_image_count(void);
extern int xsys_dispatch_wq_init(void);
extern int xsys_dispatch_async_f(uint32_t fn, uint32_t ctx, uint32_t overcommit);
extern uint32_t xsys_wq_done_count(void);
extern void xsys_swtch_pri(void);
extern uint32_t xsys_step_order(uint32_t expected_prev);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

extern int xsys_open(const char *path, uint32_t flags, uint32_t mode);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_unlink453(const char *path);
extern int xsys_statfs64(const char *path, void *buf);
extern int xsys_fork_pair453(int32_t *is_child);
extern void xsys_exit453(int code);
extern int xsys_wait4_nocancel467(int pid, int *status, int opt, void *rusage);

extern int xsys_nexus_open471(void *init, uint32_t init_len);
extern int xsys_nexus_register471(int ctl, const void *reg, uint32_t reg_len, void *prov_uuid, uint32_t prov_uuid_len);
extern int xsys_nexus_deregister471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len);
extern int xsys_nexus_create471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len, void *nx_uuid, uint32_t nx_uuid_len);
extern int xsys_nexus_destroy471(int ctl, const void *nx_uuid, uint32_t nx_uuid_len);
extern int xsys_nexus_get_opt471(int ctl, uint32_t opt, void *aoptval, uint32_t *aoptlen);
extern int xsys_nexus_set_opt471(int ctl, uint32_t opt, const void *aoptval, uint32_t optlen);
extern int xsys_channel_open471(void *init, uint32_t init_len);
extern int xsys_channel_get_info471(int c, void *cinfo, uint32_t cinfolen);
extern int xsys_channel_sync471(int c, int mode, uint32_t flags);
extern int xsys_channel_get_opt471(int c, uint32_t opt, void *aoptval, uint32_t *aoptlen);
extern int xsys_channel_set_opt471(int c, uint32_t opt, const void *aoptval, uint32_t optlen);
extern int xsys_psynch_rw_longrdlock471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_rw_yieldwrlock471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_rw_downgrade471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_rw_upgrade471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_rw_unlock2_471(const void *rw, uint32_t lgen, uint32_t ugen, uint32_t wc, int flags);
extern int xsys_psynch_cvclrprepost471(const void *cv, uint32_t cvgen, uint32_t cvugen, uint32_t cvsgen, uint32_t prepocnt, uint32_t preposeq, uint32_t flags);
extern int xsys_pthread_canceled466(int action);
extern int xsys_pthread_markcancel471(uint32_t thread_port);
extern int xsys_semwait_signal471(uint32_t csem, uint32_t msem, int timeout, int rel, uint64_t tv_sec, int32_t tv_nsec);
extern int xsys_coalition_ledger471(uint32_t op, const uint64_t *cid, void *buf, uint32_t *bufsz);
extern int xsys_revoke471(const char *path);
extern int xsys_usrctl471(uint32_t flags);
extern int xsys_telemetry471(uint32_t cmd, uint32_t arg_lo);

static volatile uint32_t g_ctor471 = 0u;
__attribute__((constructor, used))
static void sky_psynch471_ctor(void) {
	g_ctor471 = xsys_step_order(2u);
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
	if (!a || !b) return 0;
	while (*a && *b) {
		if (*a != *b) return 0;
		a++; b++;
	}
	return *a == *b;
}

static uint32_t x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	while (i + 1u < cap && src[i]) {
		dst[i] = src[i];
		i++;
	}
	if (cap > 0u) dst[i] = 0;
	return i;
}

static int x_uuid_nonzero(const uint8_t u[16]) {
	uint8_t acc = 0u;
	for (uint32_t i = 0u; i < 16u; i++) acc |= u[i];
	return acc != 0u;
}

/* Indirect 0-blx call helper for dlopen/dlsym plugin */
static __attribute__((noinline)) uint32_t call_plug2_471(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

static uint32_t g_plug_fn471 = 0u;
static volatile uint32_t g_plug_res471[4];

static void wq_item471(uint32_t slot) {
	if (slot < 4u && g_plug_fn471 != 0u) {
		uint32_t a = 0x4710u + slot;
		uint32_t b = 0xe471u ^ (slot << 4);
		g_plug_res471[slot] = call_plug2_471(g_plug_fn471, a, b);
	}
}

static struct statfs64_471 g_sfs471;
static struct sk_nxprov_reg471 g_nxreg471;
static struct sk_nxprov_reg_ent471 g_nxent471;
static struct sk_ch_info471 g_srv_info471;
static struct sk_ch_info471 g_cli_info471;
static uint32_t g_psynch_words471[16] __attribute__((aligned(16)));

static int mig_get_host_priv471(uint32_t tk, uint32_t rp, uint32_t *out_hp) {
	#pragma pack(push, 4)
	struct { struct mig_hdr471 h; uint32_t ndr[2]; int32_t which; } q;
	struct { struct mig_hdr471 h; uint32_t body; struct mig_port_desc471 p; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q));
	x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8);
	q.h.size = sizeof(q);
	q.h.remote = tk;
	q.h.local = rp;
	q.h.id = 3409; /* task_get_special_port */
	q.ndr[1] = 1u;
	q.which = 2; /* TASK_HOST_PORT */
	if (xsys_mach_msg(&q, 1u, sizeof(q), 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&p, 0x102u, 0u, sizeof(p), rp, 2000u) != 0) return -2;
	if (p.h.id != 3509 || (p.h.bits & 0x80000000u) == 0u || p.p.name == 0u) return -3;
	*out_hp = p.p.name;
	return 0;
}

static int mig_sem_create471(uint32_t tk, uint32_t rp, int val, uint32_t *out_sem) {
	#pragma pack(push, 4)
	struct { struct mig_hdr471 h; uint32_t ndr[2]; int32_t policy; int32_t value; } q;
	struct { struct mig_hdr471 h; uint32_t body; struct mig_port_desc471 p; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q));
	x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8);
	q.h.size = sizeof(q);
	q.h.remote = tk;
	q.h.local = rp;
	q.h.id = 3418; /* semaphore_create */
	q.ndr[1] = 1u;
	q.policy = 0; /* SYNC_POLICY_FIFO */
	q.value = val;
	if (xsys_mach_msg(&q, 1u, sizeof(q), 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&p, 0x102u, 0u, sizeof(p), rp, 2000u) != 0) return -2;
	if (p.h.id != (3418 + 100) || (p.h.bits & 0x80000000u) == 0u || p.p.name == 0u) return -3;
	*out_sem = p.p.name;
	return 0;
}

static int mig_sem_destroy471(uint32_t tk, uint32_t rp, uint32_t sem) {
	#pragma pack(push, 4)
	struct { struct mig_hdr471 h; uint32_t body; struct mig_port_desc471 p; } q;
	struct { struct mig_hdr471 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q));
	x_zero(&p, sizeof(p));
	q.h.bits = 0x80000000u | 19u | (21u << 8);
	q.h.size = sizeof(q);
	q.h.remote = tk;
	q.h.local = rp;
	q.h.id = 3419; /* semaphore_destroy */
	q.body = 1u;
	q.p.name = sem;
	q.p.disp = 19u;
	if (xsys_mach_msg(&q, 1u, sizeof(q), 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&p, 0x102u, 0u, sizeof(p), rp, 2000u) != 0) return -2;
	return (p.h.id == (3419 + 100) && p.rc == 0) ? 0 : -3;
}

static int run_skywalk_upipe471(int self_pid, uint32_t *out_bytes) {
	struct sk_nxctl_init471 ninit;
	x_zero(&ninit, sizeof(ninit));
	ninit.ni_version = 1u; /* NEXUSCTL_INIT_CURRENT_VERSION */
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -1;

	x_zero(&g_nxreg471, sizeof(g_nxreg471));
	g_nxreg471.nxpreg_version = 1u; /* NXPROV_REG_CURRENT_VERSION */
	g_nxreg471.nxpreg_requested = (1u << 2) | (1u << 3) | (1u << 4); /* TX_SLOTS | RX_SLOTS | BUF_SIZE */
	g_nxreg471.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg471.nxpreg_params.nxp_name, "msm_upipe471", 64u);
	g_nxreg471.nxpreg_params.nxp_type = 0; /* NEXUS_TYPE_USER_PIPE */
	g_nxreg471.nxpreg_params.nxp_tx_slots = 16u;
	g_nxreg471.nxpreg_params.nxp_rx_slots = 16u;
	g_nxreg471.nxpreg_params.nxp_buf_size = 2048u;

	uint8_t prov_uuid[16];
	x_zero(prov_uuid, 16u);
	if (xsys_nexus_register471(ctl_fd, &g_nxreg471, sizeof(g_nxreg471), prov_uuid, 16u) != 0 ||
	 !x_uuid_nonzero(prov_uuid)) {
		(void)xsys_guarded_close(ctl_fd, &ninit.ni_guard);
		return -2;
	}

	uint8_t nx_uuid[16];
	x_zero(nx_uuid, 16u);
	if (xsys_nexus_create471(ctl_fd, prov_uuid, 16u, nx_uuid, 16u) != 0 ||
	 !x_uuid_nonzero(nx_uuid)) {
		(void)xsys_nexus_deregister471(ctl_fd, prov_uuid, 16u);
		(void)xsys_guarded_close(ctl_fd, &ninit.ni_guard);
		return -3;
	}

	/* 508 __nexus_get_opt: NXOPT_NEXUS_PROV_ENTRY (2) & NXOPT_NEXUS_LIST (20) */
	x_zero(&g_nxent471, sizeof(g_nxent471));
	memcpy(g_nxent471.npre_prov_uuid, prov_uuid, 16u);
	uint32_t ent_len = sizeof(g_nxent471);
	if (xsys_nexus_get_opt471(ctl_fd, 2u /* NXOPT_NEXUS_PROV_ENTRY */, &g_nxent471, &ent_len) != 0 ||
	 g_nxent471.npre_prov_params.nxp_buf_size != 2048u ||
	 g_nxent471.npre_prov_params.nxp_tx_slots != 16u ||
	 g_nxent471.npre_prov_params.nxp_md_type != 1 /* NEXUS_META_TYPE_QUANTUM */) {
		return -4;
	}

	uint8_t listed_uuid[32];
	x_zero(listed_uuid, sizeof(listed_uuid));
	struct sk_nx_list_req471 nlr;
	x_zero(&nlr, sizeof(nlr));
	memcpy(nlr.nl_prov_uuid, prov_uuid, 16u);
	nlr.nl_num_nx_uuids = 2u;
	nlr.nl_nx_uuids = (uint32_t)listed_uuid;
	uint32_t nlr_len = sizeof(nlr);
	if (xsys_nexus_get_opt471(ctl_fd, 20u /* NXOPT_NEXUS_LIST */, &nlr, &nlr_len) != 0 ||
	 nlr.nl_num_nx_uuids != 1u || !x_memeq(listed_uuid, nx_uuid, 16u)) {
		return -4;
	}

	/* 509 __nexus_set_opt: bind -> unbind -> re-bind both SERVER (1) & CLIENT (0) ports */
	static const char k_srv_key[10] = "SKYKEY471S";
	static const char k_cli_key[10] = "SKYKEY471C";
	struct sk_nx_bind_req471 nbr;
	struct sk_nx_unbind_req471 nbu;

	x_zero(&nbr, sizeof(nbr));
	memcpy(nbr.nb_nx_uuid, nx_uuid, 16u);
	nbr.nb_port = 1u; /* NEXUS_PORT_USER_PIPE_SERVER */
	nbr.nb_flags = 1u; /* NBR_MATCH_PID */
	nbr.nb_pid = self_pid;
	if (xsys_nexus_set_opt471(ctl_fd, 21u /* NXOPT_NEXUS_BIND */, &nbr, sizeof(nbr)) != 0) return -5;

	x_zero(&nbu, sizeof(nbu));
	memcpy(nbu.nu_nx_uuid, nx_uuid, 16u);
	nbu.nu_port = 1u;
	if (xsys_nexus_set_opt471(ctl_fd, 22u /* NXOPT_NEXUS_UNBIND */, &nbu, sizeof(nbu)) != 0) return -5;

	x_zero(&nbr, sizeof(nbr));
	memcpy(nbr.nb_nx_uuid, nx_uuid, 16u);
	nbr.nb_port = 1u;
	nbr.nb_flags = 1u | 4u; /* NBR_MATCH_PID | NBR_MATCH_KEY */
	nbr.nb_pid = self_pid;
	nbr.nb_key = (uint32_t)k_srv_key;
	nbr.nb_key_len = 10u;
	if (xsys_nexus_set_opt471(ctl_fd, 21u, &nbr, sizeof(nbr)) != 0) return -5;

	x_zero(&nbr, sizeof(nbr));
	memcpy(nbr.nb_nx_uuid, nx_uuid, 16u);
	nbr.nb_port = 0u; /* NEXUS_PORT_USER_PIPE_CLIENT */
	nbr.nb_flags = 1u | 4u;
	nbr.nb_pid = self_pid;
	nbr.nb_key = (uint32_t)k_cli_key;
	nbr.nb_key_len = 10u;
	if (xsys_nexus_set_opt471(ctl_fd, 21u, &nbr, sizeof(nbr)) != 0) return -5;

	/* 510 __channel_open: open SERVER & CLIENT endpoints */
	struct sk_ch_init471 ci_srv, ci_cli;
	x_zero(&ci_srv, sizeof(ci_srv));
	ci_srv.ci_version = 1u;
	ci_srv.ci_ch_ring_id = 0xffffffffu; /* CHANNEL_RING_ID_ANY */
	ci_srv.ci_nx_port = 1u;
	memcpy(ci_srv.ci_nx_uuid, nx_uuid, 16u);
	ci_srv.ci_key = (uint32_t)k_srv_key;
	ci_srv.ci_key_len = 10u;
	int srv_fd = xsys_channel_open471(&ci_srv, sizeof(ci_srv));
	if (srv_fd < 0 || ci_srv.ci_guard == 0ull) return -6;

	x_zero(&ci_cli, sizeof(ci_cli));
	ci_cli.ci_version = 1u;
	ci_cli.ci_ch_ring_id = 0xffffffffu;
	ci_cli.ci_nx_port = 0u;
	memcpy(ci_cli.ci_nx_uuid, nx_uuid, 16u);
	ci_cli.ci_key = (uint32_t)k_cli_key;
	ci_cli.ci_key_len = 10u;
	int cli_fd = xsys_channel_open471(&ci_cli, sizeof(ci_cli));
	if (cli_fd < 0 || ci_cli.ci_guard == 0ull) return -6;

	/* 511 __channel_get_info */
	x_zero(&g_srv_info471, sizeof(g_srv_info471));
	x_zero(&g_cli_info471, sizeof(g_cli_info471));
	if (xsys_channel_get_info471(srv_fd, &g_srv_info471, sizeof(g_srv_info471)) != 0 ||
	 xsys_channel_get_info471(cli_fd, &g_cli_info471, sizeof(g_cli_info471)) != 0 ||
	 g_srv_info471.cinfo_mem_base == 0u || g_cli_info471.cinfo_mem_base == 0u ||
	 g_srv_info471.cinfo_mem_map_size < 16384u || g_cli_info471.cinfo_mem_map_size < 16384u) {
		return -7;
	}

	/* 514 __channel_set_opt & 513 __channel_get_opt */
	struct sk_ch_ev_thresh471 th_set, th_get;
	uint32_t th_len = sizeof(th_get);
	th_set.cet_unit = 0; /* CHANNEL_THRESHOLD_UNIT_SLOTS */
	th_set.cet_value = 2u;
	x_zero(&th_get, sizeof(th_get));
	if (xsys_channel_set_opt471(srv_fd, 1u /* CHOPT_TX_LOWAT_THRESH */, &th_set, sizeof(th_set)) != 0 ||
	 xsys_channel_get_opt471(srv_fd, 1u, &th_get, &th_len) != 0 ||
	 th_get.cet_unit != 0 || th_get.cet_value != 2u) {
		return -8;
	}
	th_set.cet_unit = 1; /* CHANNEL_THRESHOLD_UNIT_BYTES */
	th_set.cet_value = 64u;
	th_len = sizeof(th_get);
	x_zero(&th_get, sizeof(th_get));
	if (xsys_channel_set_opt471(cli_fd, 2u /* CHOPT_RX_LOWAT_THRESH */, &th_set, sizeof(th_set)) != 0 ||
	 xsys_channel_get_opt471(cli_fd, 2u, &th_get, &th_len) != 0 ||
	 th_get.cet_unit != 1 || th_get.cet_value != 64u) {
		return -8;
	}

	/* Verify mapped 32-bit Skywalk schemas & rings */
	struct sk_csm471 *srv_csm = (struct sk_csm471 *)((uint32_t)g_srv_info471.cinfo_mem_base + (uint32_t)g_srv_info471.cinfo_schema_offset);
	struct sk_csm471 *cli_csm = (struct sk_csm471 *)((uint32_t)g_cli_info471.cinfo_mem_base + (uint32_t)g_cli_info471.cinfo_schema_offset);
	if (srv_csm->csm_ver != 18u || cli_csm->csm_ver != 18u ||
	 (srv_csm->csm_flags & 0x80000000u) == 0u || (cli_csm->csm_flags & 0x80000000u) == 0u ||
	 srv_csm->csm_tx_rings != 1u || srv_csm->csm_rx_rings != 1u) {
		return -9;
	}

	struct sk_ring471 *srv_tx = (struct sk_ring471 *)((uint32_t)srv_csm + (uint32_t)srv_csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc471 *srv_tx_sd = (struct sk_slot_desc471 *)((uint32_t)srv_csm + (uint32_t)srv_csm->csm_ring_ofs[0].sd_off);
	struct sk_ring471 *srv_rx = (struct sk_ring471 *)((uint32_t)srv_csm + (uint32_t)srv_csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc471 *srv_rx_sd = (struct sk_slot_desc471 *)((uint32_t)srv_csm + (uint32_t)srv_csm->csm_ring_ofs[1].sd_off);

	struct sk_ring471 *cli_tx = (struct sk_ring471 *)((uint32_t)cli_csm + (uint32_t)cli_csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc471 *cli_tx_sd = (struct sk_slot_desc471 *)((uint32_t)cli_csm + (uint32_t)cli_csm->csm_ring_ofs[0].sd_off);
	struct sk_ring471 *cli_rx = (struct sk_ring471 *)((uint32_t)cli_csm + (uint32_t)cli_csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc471 *cli_rx_sd = (struct sk_slot_desc471 *)((uint32_t)cli_csm + (uint32_t)cli_csm->csm_ring_ofs[1].sd_off);

	if (srv_tx->ring_num_slots != 16u || cli_rx->ring_num_slots != 16u ||
	 srv_tx->ring_def_buf_size != 2048u || srv_tx->ring_md_size < 64u ||
	 srv_tx->ring_head == srv_tx->ring_tail) {
		return -9;
	}

	/* 512 __channel_sync Direction 1: SERVER TX -> CLIENT RX ("SKYWALK_SRV2CLI_471!", 20 B) */
	uint32_t s_idx = srv_tx->ring_head;
	if ((srv_tx_sd[s_idx].sd_flags & 1u) == 0u) return -10;
	uint32_t s_md_base = (uint32_t)srv_tx + (uint32_t)srv_tx->ring_md_base;
	uint32_t s_buf_base = (uint32_t)srv_tx + (uint32_t)srv_tx->ring_def_buf_base;
	struct sk_uquantum471 *sq = (struct sk_uquantum471 *)(s_md_base + srv_tx_sd[s_idx].sd_md_idx * (uint32_t)srv_tx->ring_md_size + 16u);
	uint8_t *sbuf = (uint8_t *)(s_buf_base + sq->qum_buf[0].__bidx * srv_tx->ring_def_buf_size);
	memcpy(sbuf, "SKYWALK_SRV2CLI_471!", 20u);
	sq->qum_com.__q_len = 20u;
	sq->qum_buf[0].__dlen = 20u;
	sq->qum_buf[0].__doff = 0u;
	srv_tx->ring_head = (s_idx + 1u == srv_tx->ring_num_slots) ? 0u : (s_idx + 1u);

	if (xsys_channel_sync471(srv_fd, 0 /* CHANNEL_SYNC_TX */, 0u) != 0 ||
	 xsys_channel_sync471(cli_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0 ||
	 cli_rx->ring_head == cli_rx->ring_tail) {
		return -10;
	}
	uint32_t cr_idx = cli_rx->ring_head;
	uint32_t cr_md_base = (uint32_t)cli_rx + (uint32_t)cli_rx->ring_md_base;
	uint32_t cr_buf_base = (uint32_t)cli_rx + (uint32_t)cli_rx->ring_def_buf_base;
	struct sk_uquantum471 *crq = (struct sk_uquantum471 *)(cr_md_base + cli_rx_sd[cr_idx].sd_md_idx * (uint32_t)cli_rx->ring_md_size + 16u);
	const uint8_t *crbuf = (const uint8_t *)(cr_buf_base + crq->qum_buf[0].__bidx * cli_rx->ring_def_buf_size + crq->qum_buf[0].__doff);
	if (crq->qum_com.__q_len != 20u || !x_memeq(crbuf, "SKYWALK_SRV2CLI_471!", 20u)) return -10;
	cli_rx->ring_head = (cr_idx + 1u == cli_rx->ring_num_slots) ? 0u : (cr_idx + 1u);
	if (xsys_channel_sync471(cli_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0) return -10;

	/* 512 __channel_sync Direction 2: CLIENT TX -> SERVER RX ("SKYWALK_CLI2SRV_471!", 20 B) */
	uint32_t ct_idx = cli_tx->ring_head;
	if ((cli_tx_sd[ct_idx].sd_flags & 1u) == 0u) return -11;
	uint32_t ct_md_base = (uint32_t)cli_tx + (uint32_t)cli_tx->ring_md_base;
	uint32_t ct_buf_base = (uint32_t)cli_tx + (uint32_t)cli_tx->ring_def_buf_base;
	struct sk_uquantum471 *ctq = (struct sk_uquantum471 *)(ct_md_base + cli_tx_sd[ct_idx].sd_md_idx * (uint32_t)cli_tx->ring_md_size + 16u);
	uint8_t *ctbuf = (uint8_t *)(ct_buf_base + ctq->qum_buf[0].__bidx * cli_tx->ring_def_buf_size);
	memcpy(ctbuf, "SKYWALK_CLI2SRV_471!", 20u);
	ctq->qum_com.__q_len = 20u;
	ctq->qum_buf[0].__dlen = 20u;
	ctq->qum_buf[0].__doff = 0u;
	cli_tx->ring_head = (ct_idx + 1u == cli_tx->ring_num_slots) ? 0u : (ct_idx + 1u);

	if (xsys_channel_sync471(cli_fd, 0 /* CHANNEL_SYNC_TX */, 0u) != 0 ||
	 xsys_channel_sync471(srv_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0 ||
	 srv_rx->ring_head == srv_rx->ring_tail) {
		return -11;
	}
	uint32_t sr_idx = srv_rx->ring_head;
	uint32_t sr_md_base = (uint32_t)srv_rx + (uint32_t)srv_rx->ring_md_base;
	uint32_t sr_buf_base = (uint32_t)srv_rx + (uint32_t)srv_rx->ring_def_buf_base;
	struct sk_uquantum471 *srq = (struct sk_uquantum471 *)(sr_md_base + srv_rx_sd[sr_idx].sd_md_idx * (uint32_t)srv_rx->ring_md_size + 16u);
	const uint8_t *srbuf = (const uint8_t *)(sr_buf_base + srq->qum_buf[0].__bidx * srv_rx->ring_def_buf_size + srq->qum_buf[0].__doff);
	if (srq->qum_com.__q_len != 20u || !x_memeq(srbuf, "SKYWALK_CLI2SRV_471!", 20u)) return -11;
	srv_rx->ring_head = (sr_idx + 1u == srv_rx->ring_num_slots) ? 0u : (sr_idx + 1u);
	if (xsys_channel_sync471(srv_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0) return -11;

	/* Guarded teardown + unbind + 507 __nexus_destroy + 505 __nexus_deregister */
	if (xsys_guarded_close(cli_fd, &ci_cli.ci_guard) != 0) return -12;
	if (xsys_guarded_close(srv_fd, &ci_srv.ci_guard) != 0) return -12;
	x_zero(&nbu, sizeof(nbu));
	memcpy(nbu.nu_nx_uuid, nx_uuid, 16u);
	nbu.nu_port = 0u;
	if (xsys_nexus_set_opt471(ctl_fd, 22u, &nbu, sizeof(nbu)) != 0) return -12;
	nbu.nu_port = 1u;
	if (xsys_nexus_set_opt471(ctl_fd, 22u, &nbu, sizeof(nbu)) != 0) return -12;
	if (xsys_nexus_destroy471(ctl_fd, nx_uuid, 16u) != 0) return -12;
	if (xsys_nexus_deregister471(ctl_fd, prov_uuid, 16u) != 0) return -12;
	if (xsys_guarded_close(ctl_fd, &ninit.ni_guard) != 0) return -12;

	*out_bytes = 40u;
	return 0;
}

static int run_host_mig_suite471(uint32_t tk, uint32_t rp) {
	uint32_t hself = xsys_host_self();
	uint32_t hpriv = 0u;
	if (hself == 0u || mig_get_host_priv471(tk, rp, &hpriv) != 0 || hpriv == 0u) return -1;

	/* 1. 200 host_info (HOST_BASIC_INFO = 1) */
	#pragma pack(push, 4)
	struct { struct mig_hdr471 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } hi_q;
	struct { struct mig_hdr471 h; uint32_t ndr[2]; int32_t rc; uint32_t cnt; int32_t info[68]; uint8_t tr[32]; } hi_p;
	#pragma pack(pop)
	x_zero(&hi_q, sizeof(hi_q));
	x_zero(&hi_p, sizeof(hi_p));
	hi_q.h.bits = 19u | (21u << 8);
	hi_q.h.size = sizeof(hi_q);
	hi_q.h.remote = hself;
	hi_q.h.local = rp;
	hi_q.h.id = 200;
	hi_q.ndr[1] = 1u;
	hi_q.flavor = 1; /* HOST_BASIC_INFO */
	hi_q.cnt = 12u;
	if (xsys_mach_msg(&hi_q, 1u, sizeof(hi_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&hi_p, 0x102u, 0u, sizeof(hi_p), rp, 2000u) != 0 ||
	 hi_p.h.id != 300 || hi_p.rc != 0 || hi_p.info[0] != 4 /* 4x Cortex-A7 */) {
		return -2;
	}

	/* 2. 203 mach_memory_object_memory_entry (4096B anonymous named entry) */
	#pragma pack(push, 4)
	struct {
		struct mig_hdr471 h;
		uint32_t body;
		struct mig_port_desc471 pager;
		uint32_t ndr[2];
		uint32_t internal;
		uint32_t size;
		int32_t perm;
	} me32_q;
	struct {
		struct mig_hdr471 h;
		uint32_t body;
		struct mig_port_desc471 entry;
		uint8_t tr[32];
	} me_p;
	#pragma pack(pop)
	x_zero(&me32_q, sizeof(me32_q));
	x_zero(&me_p, sizeof(me_p));
	me32_q.h.bits = 0x80000000u | 19u | (21u << 8);
	me32_q.h.size = sizeof(me32_q);
	me32_q.h.remote = hpriv;
	me32_q.h.local = rp;
	me32_q.h.id = 203;
	me32_q.body = 1u;
	me32_q.pager.name = 0u;
	me32_q.pager.disp = 19u;
	me32_q.ndr[1] = 1u;
	me32_q.internal = 1u;
	me32_q.size = 4096u;
	me32_q.perm = 3; /* VM_PROT_READ | VM_PROT_WRITE */
	if (xsys_mach_msg(&me32_q, 1u, sizeof(me32_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&me_p, 0x102u, 0u, sizeof(me_p), rp, 2000u) != 0 ||
	 me_p.h.id != 303 || (me_p.h.bits & 0x80000000u) == 0u || me_p.entry.name == 0u) {
		return -3;
	}
	(void)xsys_mach_port_dealloc(tk, me_p.entry.name);

	/* 3. 215 mach_memory_object_memory_entry_64 (8192B anonymous named entry) */
	#pragma pack(push, 4)
	struct {
		struct mig_hdr471 h;
		uint32_t body;
		struct mig_port_desc471 pager;
		uint32_t ndr[2];
		uint32_t internal;
		uint64_t size;
		int32_t perm;
	} me64_q;
	#pragma pack(pop)
	x_zero(&me64_q, sizeof(me64_q));
	x_zero(&me_p, sizeof(me_p));
	me64_q.h.bits = 0x80000000u | 19u | (21u << 8);
	me64_q.h.size = sizeof(me64_q);
	me64_q.h.remote = hpriv;
	me64_q.h.local = rp;
	me64_q.h.id = 215;
	me64_q.body = 1u;
	me64_q.pager.name = 0u;
	me64_q.pager.disp = 19u;
	me64_q.ndr[1] = 1u;
	me64_q.internal = 1u;
	me64_q.size = 8192ull;
	me64_q.perm = 3;
	if (xsys_mach_msg(&me64_q, 1u, sizeof(me64_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&me_p, 0x102u, 0u, sizeof(me_p), rp, 2000u) != 0 ||
	 me_p.h.id != 315 || (me_p.h.bits & 0x80000000u) == 0u || me_p.entry.name == 0u) {
		return -4;
	}
	(void)xsys_mach_port_dealloc(tk, me_p.entry.name);

	/* 4. 217 host_request_notification (HOST_NOTIFY_CALENDAR_CHANGE = 0) */
	uint32_t nport = 0u;
	if (xsys_port_alloc471(tk, 1u /* RECEIVE */, &nport) != 0 || nport == 0u) return -5;
	#pragma pack(push, 4)
	struct {
		struct mig_hdr471 h;
		uint32_t body;
		struct mig_port_desc471 nport;
		uint32_t ndr[2];
		int32_t ntype;
	} hn_q;
	struct { struct mig_hdr471 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rc_p;
	#pragma pack(pop)
	x_zero(&hn_q, sizeof(hn_q));
	x_zero(&rc_p, sizeof(rc_p));
	hn_q.h.bits = 0x80000000u | 19u | (21u << 8);
	hn_q.h.size = sizeof(hn_q);
	hn_q.h.remote = hself;
	hn_q.h.local = rp;
	hn_q.h.id = 217;
	hn_q.body = 1u;
	hn_q.nport.name = nport;
	hn_q.nport.disp = 21u; /* MAKE_SEND_ONCE */
	hn_q.ndr[1] = 1u;
	hn_q.ntype = 0; /* HOST_NOTIFY_CALENDAR_CHANGE */
	if (xsys_mach_msg(&hn_q, 1u, sizeof(hn_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	 rc_p.h.id != 317 || rc_p.rc != 0) {
		return -5;
	}
	(void)xsys_port_mod_refs471(tk, nport, 1u, -1);

	/* 5. 221 mach_zone_force_gc */
	struct mig_hdr471 zg_q;
	x_zero(&zg_q, sizeof(zg_q));
	x_zero(&rc_p, sizeof(rc_p));
	zg_q.bits = 19u | (21u << 8);
	zg_q.size = sizeof(zg_q);
	zg_q.remote = hpriv;
	zg_q.local = rp;
	zg_q.id = 221;
	if (xsys_mach_msg(&zg_q, 1u, sizeof(zg_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	 rc_p.h.id != 321 || rc_p.rc != 0) {
		return -6;
	}

	/* 6. 400 host_get_boot_info */
	static struct {
		struct mig_hdr471 h;
		uint32_t ndr[2];
		int32_t rc;
		uint32_t off;
		uint32_t cnt;
		char binfo[4096];
		uint8_t tr[32];
	} bi_p;
	x_zero(&zg_q, sizeof(zg_q));
	x_zero(&bi_p, sizeof(bi_p));
	zg_q.bits = 19u | (21u << 8);
	zg_q.size = sizeof(zg_q);
	zg_q.remote = hpriv;
	zg_q.local = rp;
	zg_q.id = 400;
	if (xsys_mach_msg(&zg_q, 1u, sizeof(zg_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&bi_p, 0x102u, 0u, sizeof(bi_p), rp, 2000u) != 0 ||
	 bi_p.h.id != 500 || bi_p.rc != 0) {
		return -7;
	}

	/* 7. 402 host_priv_statistics (HOST_VM_INFO = 2, count = 15) */
	x_zero(&hi_q, sizeof(hi_q));
	x_zero(&hi_p, sizeof(hi_p));
	hi_q.h.bits = 19u | (21u << 8);
	hi_q.h.size = sizeof(hi_q);
	hi_q.h.remote = hpriv;
	hi_q.h.local = rp;
	hi_q.h.id = 402;
	hi_q.ndr[1] = 1u;
	hi_q.flavor = 2; /* HOST_VM_INFO */
	hi_q.cnt = 15u;
	if (xsys_mach_msg(&hi_q, 1u, sizeof(hi_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&hi_p, 0x102u, 0u, sizeof(hi_p), rp, 2000u) != 0 ||
	 hi_p.h.id != 502 || hi_p.rc != 0 || (hi_p.info[0] + hi_p.info[1]) <= 0) {
		return -8;
	}

	/* 8. 403 host_default_memory_manager (query current default_manager with MACH_PORT_NULL) */
	#pragma pack(push, 4)
	struct {
		struct mig_hdr471 h;
		uint32_t body;
		struct mig_port_desc471 dmgr;
		uint32_t ndr[2];
		uint32_t cluster_sz;
	} dmm_q;
	#pragma pack(pop)
	x_zero(&dmm_q, sizeof(dmm_q));
	x_zero(&me_p, sizeof(me_p));
	dmm_q.h.bits = 0x80000000u | 19u | (21u << 8);
	dmm_q.h.size = sizeof(dmm_q);
	dmm_q.h.remote = hpriv;
	dmm_q.h.local = rp;
	dmm_q.h.id = 403;
	dmm_q.body = 1u;
	dmm_q.dmgr.name = 0u;
	dmm_q.dmgr.disp = 19u;
	dmm_q.ndr[1] = 1u;
	dmm_q.cluster_sz = 4096u;
	if (xsys_mach_msg(&dmm_q, 1u, sizeof(dmm_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&me_p, 0x102u, 0u, sizeof(me_p), rp, 2000u) != 0 ||
	 me_p.h.id != 503 || (me_p.h.bits & 0x80000000u) == 0u) {
		return -9;
	}
	if (me_p.entry.name != 0u) (void)xsys_mach_port_dealloc(tk, me_p.entry.name);

	/* 9 & 10. 423 host_set_UNDServer + 424 host_get_UNDServer (KERN_NOT_SUPPORTED=46 when !CONFIG_USER_NOTIFICATION) */
	uint32_t und = 0u;
	if (xsys_port_alloc471(tk, 1u, &und) != 0 || und == 0u ||
	 xsys_port_insert471(tk, und, und, 20u /* MAKE_SEND */) != 0) {
		return -10;
	}
	#pragma pack(push, 4)
	struct { struct mig_hdr471 h; uint32_t body; struct mig_port_desc471 srv; } und_q;
	#pragma pack(pop)
	x_zero(&und_q, sizeof(und_q));
	x_zero(&rc_p, sizeof(rc_p));
	und_q.h.bits = 0x80000000u | 19u | (21u << 8);
	und_q.h.size = sizeof(und_q);
	und_q.h.remote = hpriv;
	und_q.h.local = rp;
	und_q.h.id = 423;
	und_q.body = 1u;
	und_q.srv.name = und;
	und_q.srv.disp = 19u;
	if (xsys_mach_msg(&und_q, 1u, sizeof(und_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	 rc_p.h.id != 523 || (rc_p.rc != 0 && rc_p.rc != 46 /* KERN_NOT_SUPPORTED */)) {
		return -10;
	}

	x_zero(&zg_q, sizeof(zg_q));
	x_zero(&rc_p, sizeof(rc_p));
	zg_q.bits = 19u | (21u << 8);
	zg_q.size = sizeof(zg_q);
	zg_q.remote = hpriv;
	zg_q.local = rp;
	zg_q.id = 424;
	if (xsys_mach_msg(&zg_q, 1u, sizeof(zg_q), 0u, 0u, 0u) != 0 ||
	 xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	 rc_p.h.id != 524 || rc_p.rc != 46 /* KERN_NOT_SUPPORTED */) {
		return -10;
	}
	(void)xsys_mach_port_dealloc(tk, und);
	(void)xsys_port_mod_refs471(tk, und, 1u, -1);

	(void)xsys_mach_port_dealloc(tk, hpriv);
	(void)xsys_mach_port_dealloc(tk, hself);
	return 0;
}

int main(int argc, char **argv, char **envp) {
	uint32_t ord = xsys_step_order(3u);
	if (g_ctor471 != 3u || ord != 4u) return 0x81;
	if (argc < 2 || !x_streq(argv[1], "--skypsynch-471")) return 0x82;
	int env_ok = 0;
	for (int i = 0; envp && envp[i]; i++) {
		if (x_streq(envp[i], "SKYPSYNCH_ENV=471")) env_ok = 1;
	}
	if (!env_ok) return 0x82;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rp == 0u || xsys_dyld_image_count() < 3u) return 0x83;

	x_zero(&g_sfs471, sizeof(g_sfs471));
	if (xsys_statfs64("/", &g_sfs471) != 0 || (g_sfs471.f_blocks - g_sfs471.f_bfree) != 335ull) return 0x83;

	/* 1. Apple Skywalk 12-Syscall Zero-Copy User-Pipe Suite (503..514) */
	uint32_t sky_bytes = 0u;
	if (run_skywalk_upipe471(self_pid, &sky_bytes) != 0 || sky_bytes != 40u) return 0x84;

	/* 2. Complete Remaining 6 psynch R/W & CV Syscalls (297..300, 309, 312) */
	x_zero(g_psynch_words471, sizeof(g_psynch_words471));
	int rwl = xsys_psynch_rw_longrdlock471(&g_psynch_words471[0], 0x100u, 0u, 0u, 0);
	if (rwl != 0x201 || xsys_psynch_rw_unlock445(&g_psynch_words471[0], 0x100u, 0u, 0u, 0) != 0x200) return 0x85;
	int rwy = xsys_psynch_rw_yieldwrlock471(&g_psynch_words471[0], 0x200u, 0u, 0u, 0);
	if (rwy != 0x302 ||
	 xsys_psynch_rw_downgrade471(&g_psynch_words471[0], 0x200u, 0u, 0u, 0) != 0 ||
	 xsys_psynch_rw_upgrade471(&g_psynch_words471[0], 0x200u, 0u, 0u, 0) != 0 ||
	 xsys_psynch_rw_unlock2_471(&g_psynch_words471[0], 0x200u, 0u, 0u, 0) != -45 /* -ENOTSUP */ ||
	 xsys_psynch_rw_unlock445(&g_psynch_words471[0], 0x200u, 0u, 0u, 0) != 0x300 ||
	 xsys_psynch_cvclrprepost471(&g_psynch_words471[8], 0x100u, 0u, 0u, 0u, 0u, 0u) != 0) {
		return 0x85;
	}

	/* 3. Parent __semwait_signal (334) + Forked Child __pthread_markcancel (332) -> __semwait_signal -EINTR */
	uint32_t csem = 0u;
	if (mig_sem_create471(tk, rp, 0, &csem) != 0 || csem == 0u) return 0x86;
	if (xsys_sem_signal459(csem) != 0 ||
	 xsys_semwait_signal471(csem, 0u, 1, 1, 0ull, 5000000) != 0 ||
	 xsys_semwait_signal471(csem, 0u, 1, 1, 0ull, 1000) != -60 /* -ETIMEDOUT */ ||
	 mig_sem_destroy471(tk, rp, csem) != 0) {
		return 0x86;
	}

	int32_t is_child = 0;
	int fpid = xsys_fork_pair453(&is_child);
	if (fpid < 0) return 0x87;
	if (is_child) {
		uint32_t ctk = xsys_task_self();
		uint32_t crp = xsys_reply_port441();
		uint32_t cthr = xsys_thread_self();
		uint32_t ch_sem = 0u;
		if (ctk == 0u || crp == 0u || cthr == 0u ||
		 mig_sem_create471(ctk, crp, 0, &ch_sem) != 0 || ch_sem == 0u ||
		 xsys_pthread_canceled466(1) != 0 ||
		 xsys_pthread_markcancel471(cthr) != 0) {
			xsys_exit453(0xe1);
		}
		int sw_rc = xsys_semwait_signal471(ch_sem, 0u, 1, 1, 0ull, 2000000);
		if (sw_rc != -4 /* -EINTR from KERN_ABORTED via UT_CANCEL */) xsys_exit453(0xe2);
		(void)mig_sem_destroy471(ctk, crp, ch_sem);
		xsys_exit453(0x5d);
	}
	int fst = 0;
	if (xsys_wait4_nocancel467(fpid, &fst, 0, (void *)0) != fpid || ((fst >> 8) & 0xff) != 0x5d) return 0x87;

	/* 4. Coalition Ledger (532), revoke (56), usrctl (445), & 48-Byte Stack-Spill Telemetry (451) */
	uint64_t cid = 0ull;
	int64_t lim_on = 64ll, lim_off = -1ll;
	uint32_t lsz = sizeof(int64_t);
	if (xsys_coalition_ctl(1u /* CREATE */, &cid, 0u /* COALITION_TYPE_RESOURCE */) != 0 || cid == 0ull ||
	 xsys_coalition_ledger471(1u /* SET_LOGICAL_WRITES_LIMIT */, &cid, &lim_on, &lsz) != 0 ||
	 xsys_coalition_ledger471(1u, &cid, &lim_off, &lsz) != 0 ||
	 xsys_coalition_ctl(2u /* TERMINATE */, &cid, 0u) != 0 ||
	 xsys_coalition_ctl(3u /* REAP */, &cid, 0u) != 0) {
		return 0x88;
	}

	(void)xsys_unlink453("/tmp/rev_reg471");
	int rfd = xsys_open("/tmp/rev_reg471", 0x0601u, 0644u);
	if (rfd < 0 || xsys_write(rfd, "R471", 4u) != 4) return 0x89;
	xsys_close(rfd);
	int rev_reg = xsys_revoke471("/tmp/rev_reg471");
	(void)xsys_unlink453("/tmp/rev_reg471");
	int rev_dev = xsys_revoke471("/dev/null");
	if (rev_reg != -45 /* -ENOTSUP on regular file */ || rev_dev != 0 /* VNOP_REVOKE on chrdev */) return 0x89;

	if (xsys_usrctl471(0u) != -1 /* -EPERM for non-initproc */) return 0x8a;

	uint32_t hself = xsys_host_self();
	uint32_t vport = 0u;
	static const uint8_t k_vtag[8] = "TELEM471";
	if (hself == 0u || xsys_voucher_create_userdata(hself, k_vtag, 8u, &vport) != 0 || vport == 0u ||
	 xsys_telemetry471(2u /* TELEMETRY_CMD_VOUCHER_NAME */, vport) != 0 ||
	 xsys_telemetry471(2u, 0u) != 0) {
		return 0x8b;
	}
	(void)xsys_mach_port_dealloc(tk, vport);
	(void)xsys_mach_port_dealloc(tk, hself);

	/* 5. 10 Untouched mach_host & host_priv MIG Routines (200/203/215/217/221 & 400/402/403/423/424) */
	if (run_host_mig_suite471(tk, rp) != 0) return 0x8c;

	/* 6. 4-Core Pure-ARM GCD Workqueue + dlopen/dlsym/dlclose + ST7789 Electric-Cyan Band 280..300 (0x07ff) */
	uint32_t plh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (plh == 0u) return 0x8d;
	g_plug_fn471 = xsys_dlsym(plh, "plug_xpc_eval");
	if (g_plug_fn471 == 0u || xsys_dispatch_wq_init() != 0) return 0x8d;
	for (uint32_t s = 0u; s < 4u; s++) {
		g_plug_res471[s] = 0u;
		if (xsys_dispatch_async_f((uint32_t)&wq_item471, s, 1u) != 0) return 0x8d;
	}
	for (uint32_t spin = 0u; spin < 400000u && xsys_wq_done_count() < 4u; spin++) {
		xsys_swtch_pri();
	}
	if (xsys_wq_done_count() < 4u) return 0x8e;
	uint32_t g_plug_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (g_plug_res471[s] == 0u) return 0x8e;
		g_plug_xor ^= g_plug_res471[s];
	}
	if (xsys_dlclose(plh) != 0) return 0x8e;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(280u, 300u, 0x07ffu, &fb_hash) != 0 || fb_hash == 0u) return 0x8f;

	/* 7. XPC1 bplist00 Handshake with /bin/sysinfo Supervisor */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 0x13u, 8u, 0x4710beefu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4711;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4712 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	 vt != 2u || slen != 13u || !x_memeq(sptr, "SKYPSYNCH_471", 13u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv471 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "mockfs_pg"; kvs[0].vtype = 1u; kvs[0].u64_val = (g_sfs471.f_blocks - g_sfs471.f_bfree);
	kvs[1].key = "new_sys"; kvs[1].vtype = 1u; kvs[1].u64_val = 24ull;
	kvs[2].key = "sky_bytes"; kvs[2].vtype = 1u; kvs[2].u64_val = (uint64_t)sky_bytes;
	kvs[3].key = "status"; kvs[3].vtype = 2u; kvs[3].ptr_val = "SP471"; kvs[3].ptr_len = 5u;
	kvs[4].key = "wq_xor"; kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4713;
	rpc_tx.desc_cnt = 1u;
	rpc_tx.ool_addr = rep_va;
	rpc_tx.ool_size = 4096u;
	rpc_tx.ool_dealloc = 1u;
	rpc_tx.ool_copy = 1u;
	rpc_tx.ool_type = 1u;
	rpc_tx.magic = 0x58504331u;
	rpc_tx.bplist_len = (uint32_t)bp_len;
	rpc_tx.fb_hash = fb_hash;
	if (xsys_mach_msg(&rpc_tx, 1u, sizeof(rpc_tx), 0u, 0u, 0u) != 0) return 0x93;

	x_zero(&ack_rx, sizeof(ack_rx));
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4714) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x94;
}
