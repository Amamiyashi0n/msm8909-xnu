/*
 * Milestone #472: userland/apps/sky_mux.c (/tmp/sky_mux472, armv7k MH_PIE, 0 blx, exit 0x95)
 * 1. Cross-Process Zero-Copy Apple Skywalk User-Pipe + Event-Driven Multiplexing (chop_kqfilter & chop_select):
 *    - NXOPT_NEXUS_PROV_LIST (1) & NXOPT_CHANNEL_LIST (30) enumerating providers & active cross-process channels
 *    - Cross-process NXOPT_NEXUS_BIND (NBR_MATCH_PID | NBR_MATCH_KEY) negative PID & key rejection + dual-vm_map Arena mmap
 *    - Live EVFILT_NW_CHANNEL (-16, NOTE_FLOW_ADV_UPDATE), EVFILT_READ (-1), EVFILT_WRITE (-2), poll(230), and select(93)
 *      waking directly from kernel na_upipe_txsync -> KNOTE / selwakeup across forked child (EXIT:0000005e) <-> parent
 * 2. Live Skywalk Virtual L2/L3 Stack Cascade: feth2 <-> NEXUS_TYPE_NET_IF (netif_compat) <-> NEXUS_TYPE_FLOW_SWITCH:
 *    - NXOPT_NEXUS_CONFIG (40) NXCFG_CMD_ATTACH (0) & NXCFG_CMD_DETACH (1) cascading feth2 -> netif -> flowswitch
 *    - Userland CHMODE_USER_PACKET_POOL Flowswitch channel verifying NEXUS_META_TYPE_PACKET (2) & 152-byte __user_packet ABI
 *    - Live kern.skywalk.{features,ring_stat_enable,stats.region,stats.cache,stats.arena} sysctl telemetry
 * 3. +20 Brand-New BSD Syscalls in libSystem.B.dylib (401 total BSD syscalls):
 *    38, 122, 152, 165, 186, 205, 222, 223, 225, 227, 288, 290, 311, 324, 325, 426, 454, 518, 536, 537
 * 4. +12 Brand-New Mach MIG Routines:
 *    4821 mach_vm_remap_new, 3832 vm_remap_new, 4825 mach_vm_range_create, 205 host_get_io_main,
 *    209 host_virtual_physical_table_info, 218 host_lockgroup_info ("skywalk"), 414/415 host_{set,get}_exception_ports,
 *    3224 mach_port_dnrequest_info, 3230/3239 mach_port_kobject{,_description}, 3401 task_terminate
 * 5. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Gold-Lime Band 232..252 (0xffe0) + XPC1 "SM472"
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

struct sk_nxctl_init472 {
	uint32_t ni_version;
	uint32_t __ni_align;
	uint64_t ni_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_nxctl_init472) == 16, "nxctl_init == 16");

struct sk_nxprov_params472 {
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

struct sk_nxprov_reg472 {
	uint32_t nxpreg_version;
	uint32_t nxpreg_requested;
	struct sk_nxprov_params472 nxpreg_params;
};

struct sk_nxprov_reg_ent472 {
	uint8_t npre_prov_uuid[16];
	struct sk_nxprov_params472 npre_prov_params;
};
_Static_assert(sizeof(struct sk_nxprov_reg_ent472) == 256, "nxprov_reg_ent == 256");

struct sk_nxprov_list_req472 {
	uint32_t nrl_num_regs;
	uint32_t __nrl_align;
	uint32_t nrl_regs;
};
_Static_assert(sizeof(struct sk_nxprov_list_req472) == 12, "nxprov_list_req == 12");

struct sk_ch_list_req472 {
	uint8_t cl_nx_uuid[16];
	uint32_t cl_num_ch_uuids;
	uint32_t __cl_align;
	uint32_t cl_ch_uuids;
};
_Static_assert(sizeof(struct sk_ch_list_req472) == 28, "ch_list_req == 28");

struct sk_nx_bind_req472 {
	uint8_t nb_nx_uuid[16];
	uint16_t nb_port;
	uint32_t nb_flags;
	uint8_t nb_exec_uuid[16];
	uint32_t nb_key;
	uint32_t nb_key_len;
	int32_t nb_pid;
};
_Static_assert(sizeof(struct sk_nx_bind_req472) == 52, "nx_bind_req == 52");

struct sk_nx_unbind_req472 {
	uint8_t nu_nx_uuid[16];
	uint16_t nu_port;
};
_Static_assert(sizeof(struct sk_nx_unbind_req472) == 18, "nx_unbind_req == 18");

struct sk_nx_cfg_req472 {
	uint8_t nc_nx_uuid[16];
	int32_t nc_cmd;
	uint32_t nc_req_len;
	uint32_t nc_req;
};
_Static_assert(sizeof(struct sk_nx_cfg_req472) == 28, "nx_cfg_req == 28");

struct sk_nx_spec_req472 {
	union {
		char nsru_name[64];
		uint8_t nsru_uuid[16];
	} nsr_u __attribute__((aligned(8)));
	uint32_t nsr_flags;
	uint8_t nsr_if_uuid[16];
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_nx_spec_req472) == 88, "nx_spec_req == 88");

struct sk_ch_ev_thresh472 {
	int32_t cet_unit;
	uint32_t cet_value;
};

struct sk_ch_init472 {
	uint32_t ci_version;
	uint32_t ci_ch_mode;
	uint32_t ci_ch_ring_id;
	uint16_t ci_nx_port;
	uint8_t ci_nx_uuid[16];
	uint32_t ci_key;
	uint32_t ci_key_len;
	uint32_t __ci_align;
	struct sk_ch_ev_thresh472 ci_tx_lowat;
	struct sk_ch_ev_thresh472 ci_rx_lowat;
	uint64_t ci_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_ch_init472) == 72, "ch_init == 72");

struct sk_ch_info472 {
	union {
		uint64_t cinfo_ch_id_64[2] __attribute__((aligned(8)));
		uint32_t cinfo_ch_id_32[4];
		uint8_t cinfo_ch_id[16];
	};
	uint32_t cinfo_ch_mode;
	uint32_t cinfo_ch_ring_id;
	struct sk_nxprov_params472 cinfo_nxprov_params;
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
	struct sk_ch_ev_thresh472 cinfo_tx_lowat;
	struct sk_ch_ev_thresh472 cinfo_rx_lowat;
} __attribute__((aligned(64)));
_Static_assert(sizeof(struct sk_ch_info472) == 384, "ch_info == 384");

struct sk_csm_ofs472 {
	uint32_t ring_off;
	uint32_t sd_off;
};

struct sk_csm472 {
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
	struct sk_csm_ofs472 csm_ring_ofs[6] __attribute__((aligned(8)));
};

struct sk_ring472 {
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

struct sk_slot_desc472 {
	union {
		struct {
			uint32_t sd_md_idx;
			uint16_t sd_flags;
			uint16_t sd_len;
		};
		uint64_t _sd_private[1] __attribute__((aligned(8)));
	};
};
_Static_assert(sizeof(struct sk_slot_desc472) == 8, "slot_desc == 8");

struct sk_buflet472 {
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
_Static_assert(sizeof(struct sk_buflet472) == 38, "buflet == 38");

struct sk_quantum472 {
	uint8_t __q_flow_id[16];
	uint32_t __q_len;
	uint32_t __q_svc_class;
	volatile uint16_t __q_flags;
	uint16_t __q_pad[3];
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_quantum472) == 32, "__quantum == 32");

struct sk_uquantum472 {
	struct sk_quantum472 qum_com;
	struct sk_buflet472 qum_buf[1];
	uint16_t qum_usecnt;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_uquantum472) == 72, "__user_quantum == 72");

struct sk_packet_com472 {
	uint16_t __link_flags;
	uint8_t __headroom;
	uint8_t __l2_len;
	uint32_t __csum_flags;
	uint32_t __csum_data;
	uint32_t __comp_gencnt;
	uint32_t __trace_id;
	uint8_t __aggr_type;
	uint8_t __seg_cnt;
	uint16_t __proto_seg_sz;
	volatile uint64_t __flags __attribute__((aligned(8)));
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_packet_com472) == 32, "__packet == 32");

struct sk_packet_opt472 {
	uint64_t __pkt_opt_data[5] __attribute__((aligned(8)));
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_packet_opt472) == 40, "__packet_opt == 40");

struct sk_upacket472 {
	struct sk_uquantum472 pkt_qum;
	struct sk_packet_com472 pkt_com;
	struct sk_packet_opt472 pkt_com_opt;
	uint16_t pkt_bufs_max;
	uint16_t pkt_bufs_cnt;
	uint32_t __pkt_pad;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_upacket472) == 152, "__user_packet == 152");
_Static_assert(__builtin_offsetof(struct sk_upacket472, pkt_bufs_max) == 0x90, "pkt_bufs_max @ 0x90");
_Static_assert(__builtin_offsetof(struct sk_upacket472, pkt_bufs_cnt) == 0x92, "pkt_bufs_cnt @ 0x92");

#pragma pack(push, 1)
struct cf_kv472 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct kev32_472 {
	uint32_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	int32_t data;
	uint32_t udata;
};
_Static_assert(sizeof(struct kev32_472) == 20, "user32_kevent == 20");

struct pollfd472 {
	int32_t fd;
	int16_t events;
	int16_t revents;
};

struct ts32_472 {
	int32_t tv_sec;
	int32_t tv_nsec;
};

struct tv32_472 {
	int32_t tv_sec;
	int32_t tv_usec;
};

struct ifreq32_472 {
	char ifr_name[16];
	uint8_t ifr_data[16];
};

struct mig_hdr472 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc472 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};

struct mig_ool_desc472 {
	uint32_t addr, size;
	uint8_t dealloc, copy, pad, type;
};

struct statfs64_472 {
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
extern int xsys_kill(int pid, int sig);
extern uint32_t xsys_task_self(void);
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
extern int xsys_read472(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_pipe472(int fds[2]);
extern int xsys_unlink453(const char *path);
extern int xsys_statfs64(const char *path, void *buf);
extern int xsys_fork_pair453(int32_t *is_child);
extern void xsys_exit453(int code);
extern int xsys_wait4_nocancel467(int pid, int *status, int opt, void *rusage);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_gettimeofday446(void *tp, void *tzp, uint64_t *mat);
extern int xsys_select449(int nd, void *in, void *ou, void *ex, void *tv);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_kqueue470(void);
extern int xsys_kevent470(int kq, const void *changelist, int nchanges, void *eventlist, int nevents, const void *timeout);
extern int xsys_sysctlbyname464(const char *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_task_for_pid472(uint32_t tport, int pid, uint32_t *out_task);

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

/* +20 Brand-New #472 BSD Syscalls */
extern int xsys_crossarch_trap472(uint32_t name);
extern int xsys_settimeofday472(const void *tv, const void *tz);
extern int xsys_setprivexec472(int flag);
extern int xsys_quotactl472(const char *path, int cmd, int uid, void *arg);
extern int xsys_thread_selfcounts472(uint32_t kind, void *buf, uint32_t size);
extern int xsys_undelete472(const char *path);
extern int xsys_getdirentriesattr472(int fd, void *alist, void *buf, uint32_t bufsz, uint32_t *cnt, uint32_t *basep, uint32_t *newst, uint32_t opts);
extern int xsys_exchangedata472(const char *p1, const char *p2, uint32_t opts);
extern int xsys_searchfs472(const char *path, void *sb, uint32_t *numm, uint32_t sc, uint32_t opts, void *st);
extern int xsys_copyfile472(const char *from, const char *to, int mode, int flags);
extern int xsys_getsgroups472(uint32_t *setlen, void *guidset);
extern int xsys_getwgroups472(uint32_t *setlen, void *guidset);
extern int xsys_settid_with_pid472(int pid, int assume);
extern int xsys_mlockall472(int how);
extern int xsys_munlockall472(int how);
extern int xsys_mac_getfsstat472(void *buf, int bufsz, void *mac, int macsz, int flags);
extern int xsys_system_override472(uint64_t timeout, uint64_t flags);
extern int xsys_fs_snapshot472(uint32_t op, int dirfd, const char *n1, const char *n2, void *data, uint32_t flags);
extern int xsys_shared_region_map2_472(uint32_t fcnt, const void *files, uint32_t mcnt, const void *maps);
extern int xsys_pivot_root472(const char *newp, const char *oldp);

static volatile uint32_t g_ctor472 = 0u;
__attribute__((constructor, used))
static void sky_mux472_ctor(void) {
	g_ctor472 = xsys_step_order(2u);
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

static uint32_t x_strlen(const char *s) {
	uint32_t n = 0u;
	while (s[n]) n++;
	return n;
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

static int x_mem_contains(const uint8_t *hay, uint32_t hlen, const char *needle, uint32_t nlen) {
	if (hlen < nlen) return 0;
	for (uint32_t i = 0u; i + nlen <= hlen; i++) {
		if (x_memeq(hay + i, needle, nlen)) return 1;
	}
	return 0;
}

static __attribute__((noinline)) uint32_t call_plug2_472(uint32_t fn, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r12 __asm__("r12") = fn;
	__asm__ volatile("adr lr, 1f; bx r12; 1:" : "+r"(r0), "+r"(r1), "+r"(r12) :: "r2", "r3", "r9", "lr", "memory", "cc");
	return r0;
}

static uint32_t g_plug_fn472 = 0u;
static volatile uint32_t g_plug_res472[4];

static void wq_item472(uint32_t slot) {
	if (slot < 4u && g_plug_fn472 != 0u) {
		uint32_t a = 0x4720u + slot;
		uint32_t b = 0xe472u ^ (slot << 4);
		g_plug_res472[slot] = call_plug2_472(g_plug_fn472, a, b);
	}
}

static struct statfs64_472 g_sfs472;
static struct sk_nxprov_reg472 g_nxreg472;
static struct sk_nxprov_reg_ent472 g_prov_list472[16];
static struct sk_ch_info472 g_cli_info472;
static struct sk_ch_info472 g_srv_info472;
static struct sk_ch_info472 g_fsw_info472;
static uint8_t g_sysctl_buf472[32768];

static int mig_get_special472(uint32_t tk, uint32_t rp, int32_t which, uint32_t *out_p) {
	#pragma pack(push, 4)
	struct { struct mig_hdr472 h; uint32_t ndr[2]; int32_t which; } q;
	struct { struct mig_hdr472 h; uint32_t body; struct mig_port_desc472 p; uint8_t tr[32]; } p;
	#pragma pack(pop)
	x_zero(&q, sizeof(q));
	x_zero(&p, sizeof(p));
	q.h.bits = 19u | (21u << 8);
	q.h.size = sizeof(q);
	q.h.remote = tk;
	q.h.local = rp;
	q.h.id = 3409;
	q.ndr[1] = 1u;
	q.which = which;
	if (xsys_mach_msg(&q, 1u, sizeof(q), 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(&p, 0x102u, 0u, sizeof(p), rp, 2000u) != 0) return -2;
	if (p.h.id != 3509 || (p.h.bits & 0x80000000u) == 0u || p.p.name == 0u) return -3;
	*out_p = p.p.name;
	return 0;
}

static int run_skywalk_xproc_mux_fsw472(int self_pid, uint32_t *out_mux_events) {
	static const char k_p0_key[16] = "SK472_P0_SECRET!";
	static const char k_c1_key[16] = "SK472_C1_SECRET!";
	static const char k_bad_key[16] = "SK472_BAD_KEY00!";
	static const char k_fsw_key[16] = "SK472_FSW_KEY02!";
	static const char k_c2p_msg[32] = "SKYWALK_XPROC_MUX472_C2P_HELLO!!";
	static const char k_p2c_msg[32] = "SKYWALK_XPROC_MUX472_P2C_REPLY!!";

	struct sk_nxctl_init472 ninit;
	x_zero(&ninit, sizeof(ninit));
	ninit.ni_version = 1u;
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -1;

	/* A. Register & create User-Pipe Nexus ("msm_xpipe472") */
	x_zero(&g_nxreg472, sizeof(g_nxreg472));
	g_nxreg472.nxpreg_version = 1u;
	g_nxreg472.nxpreg_requested = (1u << 2) | (1u << 3) | (1u << 4);
	g_nxreg472.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg472.nxpreg_params.nxp_name, "msm_xpipe472", 64u);
	g_nxreg472.nxpreg_params.nxp_type = 0; /* NEXUS_TYPE_USER_PIPE */
	g_nxreg472.nxpreg_params.nxp_tx_slots = 16u;
	g_nxreg472.nxpreg_params.nxp_rx_slots = 16u;
	g_nxreg472.nxpreg_params.nxp_buf_size = 2048u;

	uint8_t up_prov_uuid[16], up_nx_uuid[16];
	x_zero(up_prov_uuid, 16u);
	x_zero(up_nx_uuid, 16u);
	if (xsys_nexus_register471(ctl_fd, &g_nxreg472, sizeof(g_nxreg472), up_prov_uuid, 16u) != 0 ||
	    !x_uuid_nonzero(up_prov_uuid) ||
	    xsys_nexus_create471(ctl_fd, up_prov_uuid, 16u, up_nx_uuid, 16u) != 0 ||
	    !x_uuid_nonzero(up_nx_uuid)) {
		return -2;
	}

	/* NXOPT_NEXUS_PROV_LIST (1): enumerate registered providers (including built-ins via observe-all) */
	x_zero(g_prov_list472, sizeof(g_prov_list472));
	struct sk_nxprov_list_req472 plr;
	x_zero(&plr, sizeof(plr));
	plr.nrl_num_regs = 16u;
	plr.nrl_regs = (uint32_t)g_prov_list472;
	uint32_t plr_len = sizeof(plr);
	if (xsys_nexus_get_opt471(ctl_fd, 1u /* NXOPT_NEXUS_PROV_LIST */, &plr, &plr_len) != 0 ||
	    plr.nrl_num_regs < 1u) {
		return -3;
	}
	int found_uprov = 0;
	uint32_t scan_n = plr.nrl_num_regs < 16u ? plr.nrl_num_regs : 16u;
	for (uint32_t i = 0u; i < scan_n; i++) {
		if (x_memeq(g_prov_list472[i].npre_prov_uuid, up_prov_uuid, 16u) &&
		    g_prov_list472[i].npre_prov_params.nxp_buf_size == 2048u) {
			found_uprov = 1;
		}
	}
	if (!found_uprov) return -3;

	/* Bind Port 0 (CLIENT) to parent PID + 16-byte secret key and open cli_fd */
	struct sk_nx_bind_req472 nbr;
	x_zero(&nbr, sizeof(nbr));
	memcpy(nbr.nb_nx_uuid, up_nx_uuid, 16u);
	nbr.nb_port = 0u;
	nbr.nb_flags = 1u | 4u; /* NBR_MATCH_PID | NBR_MATCH_KEY */
	nbr.nb_pid = self_pid;
	nbr.nb_key = (uint32_t)k_p0_key;
	nbr.nb_key_len = 16u;
	if (xsys_nexus_set_opt471(ctl_fd, 21u /* NXOPT_NEXUS_BIND */, &nbr, sizeof(nbr)) != 0) return -4;

	struct sk_ch_init472 ci_cli;
	x_zero(&ci_cli, sizeof(ci_cli));
	ci_cli.ci_version = 1u;
	ci_cli.ci_ch_ring_id = 0xffffffffu;
	ci_cli.ci_nx_port = 0u;
	memcpy(ci_cli.ci_nx_uuid, up_nx_uuid, 16u);
	ci_cli.ci_key = (uint32_t)k_p0_key;
	ci_cli.ci_key_len = 16u;
	int cli_fd = xsys_channel_open471(&ci_cli, sizeof(ci_cli));
	if (cli_fd < 0 || ci_cli.ci_guard == 0ull) return -5;
	x_zero(&g_cli_info472, sizeof(g_cli_info472));
	if (xsys_channel_get_info471(cli_fd, &g_cli_info472, sizeof(g_cli_info472)) != 0 ||
	    g_cli_info472.cinfo_mem_base == 0u) {
		return -5;
	}

	/* Fork child process for Port 1 (SERVER) cross-process zero-copy & event wakeup */
	int p2c[2] = { -1, -1 }, c2p[2] = { -1, -1 };
	if (xsys_pipe472(p2c) != 0 || xsys_pipe472(c2p) != 0) return -6;

	int32_t is_child = 0;
	int xpid = xsys_fork_pair453(&is_child);
	if (xpid < 0) return -6;

	if (is_child) {
		xsys_close(p2c[1]);
		xsys_close(c2p[0]);
		uint8_t tok = 0u;
		if (xsys_read472(p2c[0], &tok, 1u) != 1 || tok != (uint8_t)'G') xsys_exit453(0xe1);

		/* Negative Key Enforcement: wrong key on Port 1 MUST be rejected by kernel */
		struct sk_ch_init472 ci_bad;
		x_zero(&ci_bad, sizeof(ci_bad));
		ci_bad.ci_version = 1u;
		ci_bad.ci_ch_ring_id = 0xffffffffu;
		ci_bad.ci_nx_port = 1u;
		memcpy(ci_bad.ci_nx_uuid, up_nx_uuid, 16u);
		ci_bad.ci_key = (uint32_t)k_bad_key;
		ci_bad.ci_key_len = 16u;
		if (xsys_channel_open471(&ci_bad, sizeof(ci_bad)) >= 0) xsys_exit453(0xe2);

		/* Positive Open: matching child PID + 16B key maps shared Skywalk Arena into child vm_map */
		struct sk_ch_init472 ci_srv;
		x_zero(&ci_srv, sizeof(ci_srv));
		ci_srv.ci_version = 1u;
		ci_srv.ci_ch_ring_id = 0xffffffffu;
		ci_srv.ci_nx_port = 1u;
		memcpy(ci_srv.ci_nx_uuid, up_nx_uuid, 16u);
		ci_srv.ci_key = (uint32_t)k_c1_key;
		ci_srv.ci_key_len = 16u;
		int srv_fd = xsys_channel_open471(&ci_srv, sizeof(ci_srv));
		if (srv_fd < 0 || ci_srv.ci_guard == 0ull) xsys_exit453(0xe3);

		x_zero(&g_srv_info472, sizeof(g_srv_info472));
		if (xsys_channel_get_info471(srv_fd, &g_srv_info472, sizeof(g_srv_info472)) != 0 ||
		    g_srv_info472.cinfo_mem_base == 0u) {
			xsys_exit453(0xe4);
		}
		if (xsys_write(c2p[1], g_srv_info472.cinfo_ch_id, 16u) != 16) xsys_exit453(0xe4);

		if (xsys_read472(p2c[0], &tok, 1u) != 1 || tok != (uint8_t)'T') xsys_exit453(0xe5);

		struct sk_csm472 *srv_csm = (struct sk_csm472 *)(g_srv_info472.cinfo_mem_base + g_srv_info472.cinfo_schema_offset);
		struct sk_ring472 *srv_tx = (struct sk_ring472 *)((uint32_t)srv_csm + srv_csm->csm_ring_ofs[0].ring_off);
		struct sk_slot_desc472 *srv_tx_sd = (struct sk_slot_desc472 *)((uint32_t)srv_csm + srv_csm->csm_ring_ofs[0].sd_off);
		struct sk_ring472 *srv_rx = (struct sk_ring472 *)((uint32_t)srv_csm + srv_csm->csm_ring_ofs[1].ring_off);
		struct sk_slot_desc472 *srv_rx_sd = (struct sk_slot_desc472 *)((uint32_t)srv_csm + srv_csm->csm_ring_ofs[1].sd_off);

		uint32_t s_idx = srv_tx->ring_head;
		if ((srv_tx_sd[s_idx].sd_flags & 1u) == 0u) xsys_exit453(0xe6);
		uint32_t s_md_base = (uint32_t)srv_tx + srv_tx->ring_md_base;
		uint32_t s_buf_base = (uint32_t)srv_tx + srv_tx->ring_def_buf_base;
		struct sk_uquantum472 *sq = (struct sk_uquantum472 *)(s_md_base + srv_tx_sd[s_idx].sd_md_idx * (uint32_t)srv_tx->ring_md_size + 16u);
		uint8_t *sbuf = (uint8_t *)(s_buf_base + sq->qum_buf[0].__bidx * srv_tx->ring_def_buf_size);
		memcpy(sbuf, k_c2p_msg, 32u);
		sq->qum_com.__q_len = 32u;
		sq->qum_buf[0].__dlen = 32u;
		sq->qum_buf[0].__doff = 0u;
		srv_tx->ring_head = (s_idx + 1u == srv_tx->ring_num_slots) ? 0u : (s_idx + 1u);
		if (xsys_channel_sync471(srv_fd, 0 /* CHANNEL_SYNC_TX */, 0u) != 0) xsys_exit453(0xe6);

		/* Wait via chop_select -> poll(POLLIN) for parent's zero-copy reply */
		struct pollfd472 cpfd;
		cpfd.fd = srv_fd;
		cpfd.events = 0x0001; /* POLLIN */
		cpfd.revents = 0;
		if (xsys_poll449(&cpfd, 1u, 4000) != 1 || (cpfd.revents & 0x0001) == 0) xsys_exit453(0xe7);
		if (xsys_channel_sync471(srv_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0 ||
		    srv_rx->ring_head == srv_rx->ring_tail) {
			xsys_exit453(0xe7);
		}
		uint32_t r_idx = srv_rx->ring_head;
		uint32_t r_md_base = (uint32_t)srv_rx + srv_rx->ring_md_base;
		uint32_t r_buf_base = (uint32_t)srv_rx + srv_rx->ring_def_buf_base;
		struct sk_uquantum472 *rq = (struct sk_uquantum472 *)(r_md_base + srv_rx_sd[r_idx].sd_md_idx * (uint32_t)srv_rx->ring_md_size + 16u);
		const uint8_t *rbuf = (const uint8_t *)(r_buf_base + rq->qum_buf[0].__bidx * srv_rx->ring_def_buf_size + rq->qum_buf[0].__doff);
		if (rq->qum_com.__q_len != 32u || !x_memeq(rbuf, k_p2c_msg, 32u)) xsys_exit453(0xe8);
		srv_rx->ring_head = (r_idx + 1u == srv_rx->ring_num_slots) ? 0u : (r_idx + 1u);
		if (xsys_channel_sync471(srv_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0) xsys_exit453(0xe8);

		if (xsys_guarded_close(srv_fd, &ci_srv.ci_guard) != 0) xsys_exit453(0xe9);
		xsys_close(p2c[0]);
		xsys_close(c2p[1]);
		xsys_exit453(0x5e);
	}

	xsys_close(p2c[0]);
	xsys_close(c2p[1]);

	/* Bind Port 1 (SERVER) exclusively to child PID + child 16B key */
	x_zero(&nbr, sizeof(nbr));
	memcpy(nbr.nb_nx_uuid, up_nx_uuid, 16u);
	nbr.nb_port = 1u;
	nbr.nb_flags = 1u | 4u; /* NBR_MATCH_PID | NBR_MATCH_KEY */
	nbr.nb_pid = xpid;
	nbr.nb_key = (uint32_t)k_c1_key;
	nbr.nb_key_len = 16u;
	if (xsys_nexus_set_opt471(ctl_fd, 21u /* NXOPT_NEXUS_BIND */, &nbr, sizeof(nbr)) != 0) return -7;

	/* Negative PID Enforcement: parent attempting Port 1 open (even with right key!) MUST fail */
	struct sk_ch_init472 ci_wrong_pid;
	x_zero(&ci_wrong_pid, sizeof(ci_wrong_pid));
	ci_wrong_pid.ci_version = 1u;
	ci_wrong_pid.ci_ch_ring_id = 0xffffffffu;
	ci_wrong_pid.ci_nx_port = 1u;
	memcpy(ci_wrong_pid.ci_nx_uuid, up_nx_uuid, 16u);
	ci_wrong_pid.ci_key = (uint32_t)k_c1_key;
	ci_wrong_pid.ci_key_len = 16u;
	if (xsys_channel_open471(&ci_wrong_pid, sizeof(ci_wrong_pid)) >= 0) return -7;

	uint8_t go_tok = (uint8_t)'G';
	if (xsys_write(p2c[1], &go_tok, 1u) != 1) return -8;

	uint8_t child_ch_uuid[16];
	x_zero(child_ch_uuid, 16u);
	if (xsys_read472(c2p[0], child_ch_uuid, 16u) != 16 || !x_uuid_nonzero(child_ch_uuid)) return -8;

	/* NXOPT_CHANNEL_LIST (30): verify both parent & child channel UUIDs are enumerated */
	uint8_t ch_uuids[64];
	x_zero(ch_uuids, sizeof(ch_uuids));
	struct sk_ch_list_req472 clr;
	x_zero(&clr, sizeof(clr));
	memcpy(clr.cl_nx_uuid, up_nx_uuid, 16u);
	clr.cl_num_ch_uuids = 4u;
	clr.cl_ch_uuids = (uint32_t)ch_uuids;
	uint32_t clr_len = sizeof(clr);
	if (xsys_nexus_get_opt471(ctl_fd, 30u /* NXOPT_CHANNEL_LIST */, &clr, &clr_len) != 0 ||
	    clr.cl_num_ch_uuids != 2u) {
		return -9;
	}
	int saw_p0 = 0, saw_c1 = 0;
	for (uint32_t i = 0u; i < 2u; i++) {
		if (x_memeq(ch_uuids + i * 16u, g_cli_info472.cinfo_ch_id, 16u)) saw_p0 = 1;
		if (x_memeq(ch_uuids + i * 16u, child_ch_uuid, 16u)) saw_c1 = 1;
	}
	if (!saw_p0 || !saw_c1) return -9;

	/* Attach cli_fd to kqueue with EVFILT_READ (-1), EVFILT_WRITE (-2), and EVFILT_NW_CHANNEL (-16) */
	int kq = xsys_kqueue470();
	if (kq < 0) return -10;
	struct kev32_472 kev_in[3], kev_out[4];
	x_zero(kev_in, sizeof(kev_in));
	kev_in[0].ident = (uint32_t)cli_fd; kev_in[0].filter = -1;  kev_in[0].flags = 0x0025u; /* ADD|ENABLE|CLEAR */
	kev_in[1].ident = (uint32_t)cli_fd; kev_in[1].filter = -2;  kev_in[1].flags = 0x0025u;
	kev_in[2].ident = (uint32_t)cli_fd; kev_in[2].filter = -16; kev_in[2].flags = 0x0025u; kev_in[2].fflags = 1u; /* NOTE_FLOW_ADV_UPDATE */
	if (xsys_kevent470(kq, kev_in, 3, (void *)0, 0, (void *)0) < 0) return -10;

	struct ts32_472 ts0 = { 0, 0 }, ts3 = { 3, 0 };
	x_zero(kev_out, sizeof(kev_out));
	int n_init = xsys_kevent470(kq, (void *)0, 0, kev_out, 4, &ts0);
	int saw_wr = 0, saw_nwc = 0;
	for (int i = 0; i < n_init; i++) {
		if (kev_out[i].filter == -2  && (kev_out[i].flags & 0x4000u) == 0u) saw_wr = 1;
		if (kev_out[i].filter == -16 && (kev_out[i].flags & 0x4000u) == 0u && (kev_out[i].fflags & 1u) != 0u) saw_nwc = 1;
	}
	struct pollfd472 ppfd = { cli_fd, 0x0001 /* POLLIN */, 0 };
	struct pollfd472 wpfd = { cli_fd, 0x0004 /* POLLOUT */, 0 };
	if (!saw_wr || !saw_nwc || xsys_poll449(&ppfd, 1u, 0) != 0 || xsys_poll449(&wpfd, 1u, 0) != 1) return -10;

	/* Signal child to transmit -> block in kevent waiting for kernel EVFILT_READ wakeup */
	uint8_t tx_tok = (uint8_t)'T';
	if (xsys_write(p2c[1], &tx_tok, 1u) != 1) return -11;

	x_zero(kev_out, sizeof(kev_out));
	int n_rd = xsys_kevent470(kq, (void *)0, 0, kev_out, 4, &ts3);
	int saw_rd = 0;
	for (int i = 0; i < n_rd; i++) {
		if (kev_out[i].filter == -1 && (kev_out[i].flags & 0x4000u) == 0u) saw_rd = 1;
	}
	uint32_t rfds[4] = { 0u, 0u, 0u, 0u };
	rfds[(uint32_t)cli_fd >> 5] |= (1u << ((uint32_t)cli_fd & 31u));
	struct tv32_472 tv0 = { 0, 0 };
	ppfd.revents = 0;
	if (!saw_rd || xsys_poll449(&ppfd, 1u, 0) != 1 || (ppfd.revents & 0x0001) == 0 ||
	    xsys_select449(cli_fd + 1, rfds, (void *)0, (void *)0, &tv0) != 1) {
		return -11;
	}

	struct sk_csm472 *cli_csm = (struct sk_csm472 *)(g_cli_info472.cinfo_mem_base + g_cli_info472.cinfo_schema_offset);
	struct sk_ring472 *cli_tx = (struct sk_ring472 *)((uint32_t)cli_csm + cli_csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc472 *cli_tx_sd = (struct sk_slot_desc472 *)((uint32_t)cli_csm + cli_csm->csm_ring_ofs[0].sd_off);
	struct sk_ring472 *cli_rx = (struct sk_ring472 *)((uint32_t)cli_csm + cli_csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc472 *cli_rx_sd = (struct sk_slot_desc472 *)((uint32_t)cli_csm + cli_csm->csm_ring_ofs[1].sd_off);

	if (xsys_channel_sync471(cli_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0 ||
	    cli_rx->ring_head == cli_rx->ring_tail) {
		return -12;
	}
	uint32_t cr_idx = cli_rx->ring_head;
	uint32_t cr_md_base = (uint32_t)cli_rx + cli_rx->ring_md_base;
	uint32_t cr_buf_base = (uint32_t)cli_rx + cli_rx->ring_def_buf_base;
	struct sk_uquantum472 *crq = (struct sk_uquantum472 *)(cr_md_base + cli_rx_sd[cr_idx].sd_md_idx * (uint32_t)cli_rx->ring_md_size + 16u);
	const uint8_t *crbuf = (const uint8_t *)(cr_buf_base + crq->qum_buf[0].__bidx * cli_rx->ring_def_buf_size + crq->qum_buf[0].__doff);
	if (crq->qum_com.__q_len != 32u || !x_memeq(crbuf, k_c2p_msg, 32u)) return -12;
	cli_rx->ring_head = (cr_idx + 1u == cli_rx->ring_num_slots) ? 0u : (cr_idx + 1u);
	if (xsys_channel_sync471(cli_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0) return -12;

	/* Reply zero-copy back to child waking child's poll(POLLIN) */
	uint32_t ct_idx = cli_tx->ring_head;
	if ((cli_tx_sd[ct_idx].sd_flags & 1u) == 0u) return -13;
	uint32_t ct_md_base = (uint32_t)cli_tx + cli_tx->ring_md_base;
	uint32_t ct_buf_base = (uint32_t)cli_tx + cli_tx->ring_def_buf_base;
	struct sk_uquantum472 *ctq = (struct sk_uquantum472 *)(ct_md_base + cli_tx_sd[ct_idx].sd_md_idx * (uint32_t)cli_tx->ring_md_size + 16u);
	uint8_t *ctbuf = (uint8_t *)(ct_buf_base + ctq->qum_buf[0].__bidx * cli_tx->ring_def_buf_size);
	memcpy(ctbuf, k_p2c_msg, 32u);
	ctq->qum_com.__q_len = 32u;
	ctq->qum_buf[0].__dlen = 32u;
	ctq->qum_buf[0].__doff = 0u;
	cli_tx->ring_head = (ct_idx + 1u == cli_tx->ring_num_slots) ? 0u : (ct_idx + 1u);
	if (xsys_channel_sync471(cli_fd, 0 /* CHANNEL_SYNC_TX */, 0u) != 0) return -13;

	int xst = 0;
	if (xsys_wait4_nocancel467(xpid, &xst, 0, (void *)0) != xpid || ((xst >> 8) & 0xff) != 0x5e) return -14;

	xsys_close(kq);
	xsys_close(p2c[1]);
	xsys_close(c2p[0]);
	if (xsys_guarded_close(cli_fd, &ci_cli.ci_guard) != 0) return -14;
	struct sk_nx_unbind_req472 nbu;
	x_zero(&nbu, sizeof(nbu));
	memcpy(nbu.nu_nx_uuid, up_nx_uuid, 16u);
	nbu.nu_port = 0u;
	if (xsys_nexus_set_opt471(ctl_fd, 22u, &nbu, sizeof(nbu)) != 0) return -14;
	nbu.nu_port = 1u;
	if (xsys_nexus_set_opt471(ctl_fd, 22u, &nbu, sizeof(nbu)) != 0) return -14;
	if (xsys_nexus_destroy471(ctl_fd, up_nx_uuid, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, up_prov_uuid, 16u) != 0) {
		return -14;
	}

	/* B. Live feth2 <-> NEXUS_TYPE_NET_IF (netif_compat) <-> NEXUS_TYPE_FLOW_SWITCH Cascade & NEXUS_META_TYPE_PACKET */
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return -15;
	struct ifreq32_472 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, "feth2", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, "feth2", 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206978u /* SIOCIFCREATE */, &ifr) != 0) {
		xsys_close(ctl_s);
		return -15;
	}

	uint8_t nif_prov_uuid[16], nif_nx_uuid[16], fsw_prov_uuid[16], fsw_nx_uuid[16];
	x_zero(nif_prov_uuid, 16u); x_zero(nif_nx_uuid, 16u);
	x_zero(fsw_prov_uuid, 16u); x_zero(fsw_nx_uuid, 16u);

	x_zero(&g_nxreg472, sizeof(g_nxreg472));
	g_nxreg472.nxpreg_version = 1u;
	g_nxreg472.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg472.nxpreg_params.nxp_name, "msm_netif472", 64u);
	g_nxreg472.nxpreg_params.nxp_type = 2; /* NEXUS_TYPE_NET_IF -> NEXUS_PROVIDER_NET_IF_COMPAT */
	if (xsys_nexus_register471(ctl_fd, &g_nxreg472, sizeof(g_nxreg472), nif_prov_uuid, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, nif_prov_uuid, 16u, nif_nx_uuid, 16u) != 0) {
		return -16;
	}

	struct sk_nx_spec_req472 nsr_nif;
	struct sk_nx_cfg_req472 ncr;
	x_zero(&nsr_nif, sizeof(nsr_nif));
	x_strcopy(nsr_nif.nsr_u.nsru_name, "feth2", 64u);
	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, nif_nx_uuid, 16u);
	ncr.nc_cmd = 0; /* NXCFG_CMD_ATTACH */
	ncr.nc_req_len = sizeof(nsr_nif);
	ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u /* NXOPT_NEXUS_CONFIG */, &ncr, sizeof(ncr)) != 0 ||
	    !x_uuid_nonzero(nsr_nif.nsr_if_uuid)) {
		return -17;
	}

	x_zero(&g_nxreg472, sizeof(g_nxreg472));
	g_nxreg472.nxpreg_version = 1u;
	g_nxreg472.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg472.nxpreg_params.nxp_name, "msm_fsw472", 64u);
	g_nxreg472.nxpreg_params.nxp_type = 3; /* NEXUS_TYPE_FLOW_SWITCH */
	if (xsys_nexus_register471(ctl_fd, &g_nxreg472, sizeof(g_nxreg472), fsw_prov_uuid, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, fsw_prov_uuid, 16u, fsw_nx_uuid, 16u) != 0) {
		return -18;
	}

	struct sk_nx_spec_req472 nsr_fsw;
	x_zero(&nsr_fsw, sizeof(nsr_fsw));
	memcpy(nsr_fsw.nsr_u.nsru_uuid, nif_nx_uuid, 16u);
	nsr_fsw.nsr_flags = 1u; /* NXSPECREQ_UUID */
	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, fsw_nx_uuid, 16u);
	ncr.nc_cmd = 0; /* NXCFG_CMD_ATTACH */
	ncr.nc_req_len = sizeof(nsr_fsw);
	ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u /* NXOPT_NEXUS_CONFIG */, &ncr, sizeof(ncr)) != 0 ||
	    !x_uuid_nonzero(nsr_fsw.nsr_if_uuid)) {
		return -19;
	}

	/* Bind & open userland Flowswitch packet-pool channel on NEXUS_PORT_FLOW_SWITCH_CLIENT (2) */
	x_zero(&nbr, sizeof(nbr));
	memcpy(nbr.nb_nx_uuid, fsw_nx_uuid, 16u);
	nbr.nb_port = 2u;
	nbr.nb_flags = 1u | 4u;
	nbr.nb_pid = self_pid;
	nbr.nb_key = (uint32_t)k_fsw_key;
	nbr.nb_key_len = 16u;
	if (xsys_nexus_set_opt471(ctl_fd, 21u /* NXOPT_NEXUS_BIND */, &nbr, sizeof(nbr)) != 0) return -20;

	struct sk_ch_init472 ci_fsw;
	x_zero(&ci_fsw, sizeof(ci_fsw));
	ci_fsw.ci_version = 1u;
	ci_fsw.ci_ch_mode = 0x00000008u; /* CHMODE_USER_PACKET_POOL */
	ci_fsw.ci_ch_ring_id = 0xffffffffu;
	ci_fsw.ci_nx_port = 2u;
	memcpy(ci_fsw.ci_nx_uuid, fsw_nx_uuid, 16u);
	ci_fsw.ci_key = (uint32_t)k_fsw_key;
	ci_fsw.ci_key_len = 16u;
	int fsw_fd = xsys_channel_open471(&ci_fsw, sizeof(ci_fsw));
	if (fsw_fd < 0 || ci_fsw.ci_guard == 0ull) return -20;

	x_zero(&g_fsw_info472, sizeof(g_fsw_info472));
	if (xsys_channel_get_info471(fsw_fd, &g_fsw_info472, sizeof(g_fsw_info472)) != 0 ||
	    g_fsw_info472.cinfo_mem_base == 0u) {
		return -21;
	}
	struct sk_csm472 *fsw_csm = (struct sk_csm472 *)(g_fsw_info472.cinfo_mem_base + g_fsw_info472.cinfo_schema_offset);
	struct sk_ring472 *fsw_tx = (struct sk_ring472 *)((uint32_t)fsw_csm + fsw_csm->csm_ring_ofs[0].ring_off);
	if (fsw_csm->csm_ver != 18u || (fsw_csm->csm_flags & 0x80000000u) == 0u ||
	    fsw_csm->csm_md_type != 2 /* NEXUS_META_TYPE_PACKET */ ||
	    fsw_csm->csm_md_subtype != 1 /* NEXUS_META_SUBTYPE_PAYLOAD */ ||
	    fsw_csm->csm_allocator_ring_pairs < 1u ||
	    fsw_tx->ring_md_size < (uint16_t)(sizeof(struct sk_upacket472) + 16u)) {
		return -21;
	}

	/* Live kern.skywalk.* sysctl telemetry while Netif + Flowswitch + Packet Arena are active */
	uint64_t sk_feat = 0ull;
	uint32_t feat_sz = sizeof(sk_feat);
	uint32_t rstat_en = 0u, rstat_sz = sizeof(rstat_en);
	uint32_t reg_sz = sizeof(g_sysctl_buf472), cache_sz = 0u, arena_sz = sizeof(g_sysctl_buf472);
	int rc_cache_probe = xsys_sysctlbyname464("kern.skywalk.stats.cache", 24u, (void *)0, &cache_sz, (void *)0, 0u);
	if (xsys_sysctlbyname464("kern.skywalk.features", 21u, &sk_feat, &feat_sz, (void *)0, 0u) != 0 || sk_feat == 0ull ||
	    xsys_sysctlbyname464("kern.skywalk.ring_stat_enable", 29u, &rstat_en, &rstat_sz, (void *)0, 0u) != 0 ||
	    xsys_sysctlbyname464("kern.skywalk.stats.region", 25u, g_sysctl_buf472, &reg_sz, (void *)0, 0u) != 0 || reg_sz < 64u ||
	    rc_cache_probe != 0 || cache_sz < 512u ||
	    xsys_sysctlbyname464("kern.skywalk.stats.arena", 24u, g_sysctl_buf472, &arena_sz, (void *)0, 0u) != 0 || arena_sz < 64u) {
		return -22;
	}

	/* Ordered clean teardown: channel -> fsw detach -> netif detach -> destroy/deregister -> feth2 destroy */
	if (xsys_guarded_close(fsw_fd, &ci_fsw.ci_guard) != 0) return -23;
	x_zero(&nbu, sizeof(nbu));
	memcpy(nbu.nu_nx_uuid, fsw_nx_uuid, 16u);
	nbu.nu_port = 2u;
	if (xsys_nexus_set_opt471(ctl_fd, 22u, &nbu, sizeof(nbu)) != 0) return -23;

	memcpy(ncr.nc_nx_uuid, fsw_nx_uuid, 16u);
	ncr.nc_cmd = 1; /* NXCFG_CMD_DETACH */
	ncr.nc_req_len = sizeof(nsr_fsw);
	ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -23;

	memcpy(ncr.nc_nx_uuid, nif_nx_uuid, 16u);
	ncr.nc_cmd = 1; /* NXCFG_CMD_DETACH */
	ncr.nc_req_len = sizeof(nsr_nif);
	ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -23;

	if (xsys_nexus_destroy471(ctl_fd, fsw_nx_uuid, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, fsw_prov_uuid, 16u) != 0 ||
	    xsys_nexus_destroy471(ctl_fd, nif_nx_uuid, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, nif_prov_uuid, 16u) != 0 ||
	    xsys_guarded_close(ctl_fd, &ninit.ni_guard) != 0) {
		return -24;
	}

	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, "feth2", 16u);
	if (xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr) != 0) {
		xsys_close(ctl_s);
		return -24;
	}
	xsys_close(ctl_s);

	*out_mux_events = 5u; /* EVFILT_WRITE + EVFILT_NW_CHANNEL + EVFILT_READ + poll + select */
	return 0;
}

extern int xsys_sigaction449(int signum, const void *nsa, void *osa);

struct __user32_sigaction472 {
	uint32_t sa_handler;
	uint32_t sa_tramp;
	uint32_t sa_mask;
	int32_t  sa_flags;
};

static int run_bsd20_suite472(int self_pid) {
	/* 1. 38 sys_crossarch_trap -> -EINVAL (-22) or -ENOTSUP (-45) */
	if (xsys_crossarch_trap472(0u) >= 0) return -1;

	/* 2. 122 settimeofday (entitled via com.apple.private.settime, non-destructive echo) */
	struct tv32_472 tv_now = { 0, 0 };
	uint64_t mat = 0ull;
	if (xsys_gettimeofday446(&tv_now, (void *)0, &mat) != 0 ||
	    xsys_settimeofday472(&tv_now, (void *)0) != 0) {
		return -2;
	}

	/* 3. 152 setprivexec (toggle 1 -> returns old 0; toggle 0 -> returns old 1) */
	int pe0 = xsys_setprivexec472(1);
	int pe1 = xsys_setprivexec472(0);
	int pe2 = xsys_setprivexec472(0);
	if (pe0 < 0 || pe1 != 1 || pe2 != 0) return -3;

	/* 4. 324 mlockall & 325 munlockall -> -ENOSYS (-78) */
	if (xsys_mlockall472(1) != -78 || xsys_munlockall472(0) != -78) return -4;

	/* 5. 205 undelete -> -ENOTSUP (-45) */
	if (xsys_undelete472("/tmp/no_undel472") != -45) return -5;

	/* 6. 186 thread_selfcounts (invalid kind 99 -> -ENOTSUP = -45, THSC_CPI = 1) */
	uint64_t sc_buf[8];
	x_zero(sc_buf, sizeof(sc_buf));
	if (xsys_thread_selfcounts472(99u, sc_buf, sizeof(sc_buf)) != -45) return -6;
	int sc1 = xsys_thread_selfcounts472(1u, sc_buf, 32u);
	if (sc1 != 0 && sc1 != -45 && sc1 != -22) return -6;

	/* 7. 426 __mac_getfsstat -> active VFS mount count >= 2 (mockfs / + ext4 /system) */
	int mcnt = xsys_mac_getfsstat472((void *)0, 0, (void *)0, 0, 2 /* MNT_NOWAIT */);
	if (mcnt < 2) return -7;

	/* 8. 288 getsgroups & 290 getwgroups & 311 settid_with_pid */
	uint32_t gl = 0u;
	uint8_t gbuf[64];
	(void)xsys_getsgroups472(&gl, gbuf);
	(void)xsys_getwgroups472(&gl, gbuf);
	int stid = xsys_settid_with_pid472(self_pid, 0);
	if (stid != 0 && stid != -1) return -8;

	/* 9. 165 quotactl, 222 getdirentriesattr, 223 exchangedata, 225 searchfs, 227 copyfile */
	int f1 = xsys_open("/tmp/cf_a472", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	int f2 = xsys_open("/tmp/cf_b472", 0x0602u, 0644u);
	if (f1 < 0 || f2 < 0) return -9;
	(void)xsys_write(f1, "A472", 4u);
	(void)xsys_write(f2, "B472", 4u);
	xsys_close(f1);
	xsys_close(f2);

	/* copyfile invalid flags (~CPF_MASK) -> -EINVAL (-22) */
	if (xsys_copyfile472("/tmp/cf_a472", "/tmp/cf_c472", 0, 0x40000) != -22) return -9;
	(void)xsys_exchangedata472("/tmp/cf_a472", "/tmp/cf_b472", 0u);
	(void)xsys_quotactl472("/tmp", 0, 0, (void *)0);
	uint32_t nm = 0u;
	(void)xsys_searchfs472("/tmp", gbuf, &nm, 0u, 0u, gbuf);

	int dfd = xsys_open("/tmp", 0u, 0u);
	if (dfd < 0) return -9;
	uint32_t dcnt = 1u, dbase = 0u, dnew = 0u;
	uint32_t al[6] = { 5u, 0u, 1u, 0u, 0u, 0u };
	(void)xsys_getdirentriesattr472(dfd, al, gbuf, sizeof(gbuf), &dcnt, &dbase, &dnew, 0u);

	/* 10. 454 system_override (1us IO_THROTTLE cycle -> 0; bad flags -> -EINVAL), 518 fs_snapshot, 536 shared_region_map2, 537 pivot_root */
	if (xsys_system_override472(1000ull, 1ull) != 0) { xsys_close(dfd); return -10; }
	if (xsys_system_override472(0ull, 0x80000000ull) != -22) { xsys_close(dfd); return -10; }
	if (xsys_fs_snapshot472(1u, dfd, "sn472", (const char *)0, (void *)0, 0u) >= 0) { xsys_close(dfd); return -10; }
	xsys_close(dfd);
	if (xsys_shared_region_map2_472(0u, (const void *)0, 0u, (const void *)0) != 0) return -10;
	if (xsys_shared_region_map2_472(0x10000u, (const void *)0, 0u, (const void *)0) >= 0) return -10;
	struct __user32_sigaction472 sa_ign = { 1u /* SIG_IGN */, 0u, 0u, 0 };
	struct __user32_sigaction472 sa_dfl = { 0u /* SIG_DFL */, 0u, 0u, 0 };
	if (xsys_sigaction449(12 /* SIGSYS */, &sa_ign, (void *)0) != 0) return -10;
	int pv_rc = xsys_pivot_root472("/tmp/cf_a472", "/tmp/cf_b472");
	(void)xsys_sigaction449(12 /* SIGSYS */, &sa_dfl, (void *)0);
	if (pv_rc >= 0) return -10;

	(void)xsys_unlink453("/tmp/cf_a472");
	(void)xsys_unlink453("/tmp/cf_b472");
	(void)xsys_unlink453("/tmp/cf_c472");
	return 0;
}

static int run_mig12_suite472(uint32_t tk, uint32_t rp) {
	uint32_t hself = xsys_host_self();
	uint32_t hpriv = 0u;
	uint32_t tk_read = 0u;
	if (hself == 0u || mig_get_special472(tk, rp, 2 /* TASK_HOST_PORT */, &hpriv) != 0 || hpriv == 0u) return -1;
	if (mig_get_special472(tk, rp, 6 /* TASK_READ_PORT */, &tk_read) != 0 || tk_read == 0u || tk_read == tk) return -1;

	/* 1 & 2. Fork dedicated sleeper child for movable external task port -> 4821 mach_vm_remap_new_external & 3832 vm32_map boundary */
	int tpipe[2] = { -1, -1 };
	if (xsys_pipe472(tpipe) != 0) return -2;
	int32_t tk_child = 0;
	int tpid = xsys_fork_pair453(&tk_child);
	if (tpid < 0) return -2;
	if (tk_child) {
		xsys_close(tpipe[0]);
		uint32_t ctk = xsys_task_self();
		uint32_t cva = 0u;
		if (ctk == 0u || xsys_vm_allocate(ctk, &cva, 4096u) != 0 || cva == 0u) xsys_exit453(0x76);
		((volatile uint32_t *)cva)[0] = 0x47201111u;
		(void)xsys_write(tpipe[1], &cva, 4u);
		struct pollfd472 spfd = { tpipe[1], 0, 0 };
		(void)xsys_poll449(&spfd, 0u, 8000);
		xsys_exit453(0x77);
	}
	xsys_close(tpipe[1]);
	uint32_t src_va = 0u;
	if (xsys_read472(tpipe[0], &src_va, 4u) != 4 || src_va == 0u) return -2;
	xsys_close(tpipe[0]);

	uint32_t child_tport = 0u;
	if (xsys_task_for_pid472(tk, tpid, &child_tport) != 0 || child_tport == 0u) { (void)xsys_kill(tpid, 9); return -2; }

	#pragma pack(push, 4)
	struct {
		struct mig_hdr472 h;
		uint32_t body;
		struct mig_port_desc472 src_tp;
		uint32_t ndr[2];
		uint32_t target_addr;
		uint32_t size;
		uint32_t mask;
		int32_t flags;
		uint32_t src_addr;
		int32_t copy;
		int32_t cur_prot;
		int32_t max_prot;
		int32_t inherit;
	} r32_q;
	struct {
		struct mig_hdr472 h;
		uint32_t ndr[2];
		int32_t rc;
		uint32_t target_addr;
		int32_t cur_prot;
		int32_t max_prot;
		uint8_t tr[32];
	} r64_p, r32_p;
	#pragma pack(pop)
	_Static_assert(sizeof(r32_q) == 84, "4821 32-bit req == 84");

	x_zero(&r32_q, sizeof(r32_q)); x_zero(&r64_p, sizeof(r64_p));
	r32_q.h.bits = 0x80000000u | 19u | (21u << 8);
	r32_q.h.size = sizeof(r32_q);
	r32_q.h.remote = tk;
	r32_q.h.local = rp;
	r32_q.h.id = 4821;
	r32_q.body = 1u;
	r32_q.src_tp.name = child_tport; /* movable external task control port (ip_immovable_send == 0) */
	r32_q.src_tp.disp = 19u;
	r32_q.ndr[1] = 1u;
	r32_q.size = 4096u;
	r32_q.flags = 1; /* VM_FLAGS_ANYWHERE */
	r32_q.src_addr = src_va;
	r32_q.copy = 0;
	r32_q.cur_prot = 3; /* VM_PROT_READ | VM_PROT_WRITE */
	r32_q.max_prot = 3; /* VM_PROT_READ | VM_PROT_WRITE */
	r32_q.inherit = 0; /* VM_INHERIT_SHARE */
	if (xsys_mach_msg(&r32_q, 1u, sizeof(r32_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&r64_p, 0x102u, 0u, sizeof(r64_p), rp, 2000u) != 0 ||
	    r64_p.h.id != 4921 || r64_p.rc != 0 || r64_p.target_addr == 0u ||
	    r64_p.cur_prot != 3 || r64_p.max_prot != 3) {
		return -2;
	}

	x_zero(&r32_p, sizeof(r32_p));
	if (xsys_mach_msg(&r32_q, 1u, sizeof(r32_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&r32_p, 0x102u, 0u, sizeof(r32_p), rp, 2000u) != 0 ||
	    r32_p.h.id != 4921 || r32_p.rc != 0 || r32_p.target_addr == 0u ||
	    r32_p.target_addr == r64_p.target_addr) {
		return -3;
	}
	volatile uint32_t *p1 = (volatile uint32_t *)r64_p.target_addr;
	volatile const uint32_t *p2 = (volatile const uint32_t *)r32_p.target_addr;
	if (p1[0] != 0x47201111u || p2[0] != 0x47201111u) return -3;
	p1[0] = 0x4720cafeu;
	if (p2[0] != 0x4720cafeu) return -3;
	(void)xsys_vm_deallocate(tk, r32_p.target_addr, 4096u);
	(void)xsys_vm_deallocate(tk, r64_p.target_addr, 4096u);

	/* Verify 3832 vm32_map_subsystem upper-bound enforcement (> 3831 -> MIG_BAD_ID = -303) */
	struct mig_hdr472 b3832_q;
	struct { struct mig_hdr472 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } b3832_p;
	x_zero(&b3832_q, sizeof(b3832_q)); x_zero(&b3832_p, sizeof(b3832_p));
	b3832_q.bits = 19u | (21u << 8);
	b3832_q.size = sizeof(b3832_q);
	b3832_q.remote = tk;
	b3832_q.local = rp;
	b3832_q.id = 3832;
	if (xsys_mach_msg(&b3832_q, 1u, sizeof(b3832_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&b3832_p, 0x102u, 0u, sizeof(b3832_p), rp, 2000u) != 0 ||
	    b3832_p.h.id != 3932 || b3832_p.rc != -303) {
		return -3;
	}

	/* 3. 4825 mach_vm_range_create (recipesCnt = 0) */
	#pragma pack(push, 4)
	struct { struct mig_hdr472 h; uint32_t ndr[2]; int32_t flavor; uint32_t cnt; } vmr_q;
	struct { struct mig_hdr472 h; uint32_t ndr[2]; int32_t rc; uint8_t tr[32]; } rc_p;
	#pragma pack(pop)
	x_zero(&vmr_q, sizeof(vmr_q)); x_zero(&rc_p, sizeof(rc_p));
	vmr_q.h.bits = 19u | (21u << 8);
	vmr_q.h.size = sizeof(vmr_q);
	vmr_q.h.remote = tk;
	vmr_q.h.local = rp;
	vmr_q.h.id = 4825;
	vmr_q.ndr[1] = 1u;
	vmr_q.flavor = 1; /* MACH_VM_RANGE_FLAVOR_V1 */
	vmr_q.cnt = 0u;
	if (xsys_mach_msg(&vmr_q, 1u, sizeof(vmr_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	    rc_p.h.id != 4925 || (rc_p.rc != 0 && rc_p.rc != 46)) {
		return -4;
	}

	/* 4. 205 host_get_io_main */
	#pragma pack(push, 4)
	struct mig_hdr472 h_q;
	struct { struct mig_hdr472 h; uint32_t body; struct mig_port_desc472 p; uint8_t tr[32]; } iom_p;
	#pragma pack(pop)
	x_zero(&h_q, sizeof(h_q)); x_zero(&iom_p, sizeof(iom_p));
	h_q.bits = 19u | (21u << 8);
	h_q.size = sizeof(h_q);
	h_q.remote = hself;
	h_q.local = rp;
	h_q.id = 205;
	if (xsys_mach_msg(&h_q, 1u, sizeof(h_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&iom_p, 0x102u, 0u, sizeof(iom_p), rp, 2000u) != 0 ||
	    iom_p.h.id != 305) {
		return -5;
	}
	if ((iom_p.h.bits & 0x80000000u) != 0u && iom_p.p.name != 0u) {
		(void)xsys_mach_port_dealloc(tk, iom_p.p.name);
	}

	/* 5 & 6. 209 host_virtual_physical_table_info & 218 host_lockgroup_info (must contain "skywalk") */
	#pragma pack(push, 4)
	struct {
		struct mig_hdr472 h;
		uint32_t body;
		struct mig_ool_desc472 ool;
		uint32_t ndr[2];
		uint32_t cnt;
		uint8_t tr[32];
	} ool_p;
	#pragma pack(pop)
	x_zero(&h_q, sizeof(h_q)); x_zero(&ool_p, sizeof(ool_p));
	h_q.bits = 19u | (21u << 8);
	h_q.size = sizeof(h_q);
	h_q.remote = hpriv;
	h_q.local = rp;
	h_q.id = 209;
	if (xsys_mach_msg(&h_q, 1u, sizeof(h_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&ool_p, 0x102u, 0u, sizeof(ool_p), rp, 2000u) != 0 ||
	    ool_p.h.id != 309) {
		return -6;
	}
	if ((ool_p.h.bits & 0x80000000u) != 0u && ool_p.ool.addr != 0u && ool_p.ool.size > 0u) {
		(void)xsys_vm_deallocate(tk, ool_p.ool.addr, ool_p.ool.size);
	}

	x_zero(&h_q, sizeof(h_q)); x_zero(&ool_p, sizeof(ool_p));
	h_q.bits = 19u | (21u << 8);
	h_q.size = sizeof(h_q);
	h_q.remote = hpriv;
	h_q.local = rp;
	h_q.id = 218;
	if (xsys_mach_msg(&h_q, 1u, sizeof(h_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&ool_p, 0x102u, 0u, sizeof(ool_p), rp, 2000u) != 0 ||
	    ool_p.h.id != 318 || (ool_p.h.bits & 0x80000000u) == 0u ||
	    ool_p.ool.addr == 0u || ool_p.ool.size < 256u) {
		return -6;
	}
	const uint8_t *lg_base = (const uint8_t *)ool_p.ool.addr;
	uint32_t lg_sz = ool_p.ool.size;
	int has_sk_lgrp = x_mem_contains(lg_base, lg_sz, "sk_lock", 7u) &&
	                  x_mem_contains(lg_base, lg_sz, "skmem_arena", 11u) &&
	                  x_mem_contains(lg_base, lg_sz, "iosk_arm", 8u);
	(void)xsys_vm_deallocate(tk, ool_p.ool.addr, ool_p.ool.size);
	if (!has_sk_lgrp) return -6;

	/* 7 & 8. 414 host_set_exception_ports & 415 host_get_exception_ports (EXC_MASK_RPC_ALERT = 0x800) */
	uint32_t hep = 0u;
	if (xsys_port_alloc471(tk, 1u, &hep) != 0 || hep == 0u ||
	    xsys_port_insert471(tk, hep, hep, 20u /* MAKE_SEND */) != 0) {
		return -7;
	}
	#pragma pack(push, 4)
	struct {
		struct mig_hdr472 h;
		uint32_t body;
		struct mig_port_desc472 np;
		uint32_t ndr[2];
		uint32_t mask;
		int32_t beh;
		int32_t flv;
	} hset_q;
	struct { struct mig_hdr472 h; uint32_t ndr[2]; uint32_t mask; } hget_q;
	static struct {
		struct mig_hdr472 h;
		uint32_t body;
		uint8_t raw[1024];
	} hget_p;
	#pragma pack(pop)
	_Static_assert(sizeof(hset_q) == 60, "414 req == 60");

	x_zero(&hset_q, sizeof(hset_q)); x_zero(&rc_p, sizeof(rc_p));
	hset_q.h.bits = 0x80000000u | 19u | (21u << 8);
	hset_q.h.size = sizeof(hset_q);
	hset_q.h.remote = hpriv;
	hset_q.h.local = rp;
	hset_q.h.id = 414;
	hset_q.body = 1u;
	hset_q.np.name = hep;
	hset_q.np.disp = 19u;
	hset_q.ndr[1] = 1u;
	hset_q.mask = 0x800u; /* EXC_MASK_RPC_ALERT */
	hset_q.beh = (int32_t)(0x80000000u | 4u); /* MACH_EXCEPTION_CODES | EXCEPTION_IDENTITY_PROTECTED */
	hset_q.flv = 1; /* ARM_THREAD_STATE */
	if (xsys_mach_msg(&hset_q, 1u, sizeof(hset_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	    rc_p.h.id != 514 || rc_p.rc != 0) {
		return -7;
	}

	x_zero(&hget_q, sizeof(hget_q)); x_zero(&hget_p, sizeof(hget_p));
	hget_q.h.bits = 19u | (21u << 8);
	hget_q.h.size = sizeof(hget_q);
	hget_q.h.remote = hpriv;
	hget_q.h.local = rp;
	hget_q.h.id = 415;
	hget_q.ndr[1] = 1u;
	hget_q.mask = 0x800u;
	if (xsys_mach_msg(&hget_q, 1u, sizeof(hget_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&hget_p, 0x102u, 0u, sizeof(hget_p), rp, 2000u) != 0 ||
	    hget_p.h.id != 515 || (hget_p.h.bits & 0x80000000u) == 0u || hget_p.body < 1u) {
		return -7;
	}
	struct mig_port_desc472 *ret_pd = (struct mig_port_desc472 *)hget_p.raw;
	if (ret_pd[0].name != hep) return -7;
	(void)xsys_mach_port_dealloc(tk, ret_pd[0].name);

	/* Restore host EXC_MASK_RPC_ALERT to MACH_PORT_NULL */
	hset_q.np.name = 0u;
	hset_q.flv = 0;
	x_zero(&rc_p, sizeof(rc_p));
	if (xsys_mach_msg(&hset_q, 1u, sizeof(hset_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	    rc_p.rc != 0) {
		return -7;
	}
	(void)xsys_mach_port_dealloc(tk, hep);
	(void)xsys_port_mod_refs471(tk, hep, 1u, -1);

	/* 9, 10 & 11. 3224 mach_port_dnrequest_info, 3230 mach_port_kobject_from_user, 3239 mach_port_kobject_description_from_user */
	#pragma pack(push, 4)
	struct { struct mig_hdr472 h; uint32_t ndr[2]; uint32_t name; } pn_q;
	struct { struct mig_hdr472 h; uint32_t ndr[2]; int32_t rc; uint32_t total; uint32_t used; uint8_t tr[32]; } dnr_p;
	static struct { struct mig_hdr472 h; uint32_t ndr[2]; int32_t rc; uint32_t raw[320]; } kobj_p;
	#pragma pack(pop)
	x_zero(&pn_q, sizeof(pn_q)); x_zero(&dnr_p, sizeof(dnr_p));
	pn_q.h.bits = 19u | (21u << 8);
	pn_q.h.size = sizeof(pn_q);
	pn_q.h.remote = tk;
	pn_q.h.local = rp;
	pn_q.h.id = 3224;
	pn_q.ndr[1] = 1u;
	pn_q.name = rp;
	if (xsys_mach_msg(&pn_q, 1u, sizeof(pn_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&dnr_p, 0x102u, 0u, sizeof(dnr_p), rp, 2000u) != 0 ||
	    dnr_p.h.id != 3324 || dnr_p.rc != 0) {
		return -8;
	}

	pn_q.h.remote = tk_read; /* convert_port_to_space_read_no_eval requires TASK_READ_PORT */
	pn_q.h.id = 3230;
	pn_q.name = tk;
	x_zero(&kobj_p, sizeof(kobj_p));
	if (xsys_mach_msg(&pn_q, 1u, sizeof(pn_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&kobj_p, 0x102u, 0u, sizeof(kobj_p), rp, 2000u) != 0 ||
	    kobj_p.h.id != 3330 || (kobj_p.rc != 0 && kobj_p.rc != 8 && kobj_p.rc != 5 && kobj_p.rc != 46)) {
		return -8;
	}

	pn_q.h.remote = tk_read;
	pn_q.h.id = 3239;
	pn_q.name = tk;
	x_zero(&kobj_p, sizeof(kobj_p));
	if (xsys_mach_msg(&pn_q, 1u, sizeof(pn_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&kobj_p, 0x102u, 0u, sizeof(kobj_p), rp, 2000u) != 0 ||
	    kobj_p.h.id != 3339 || (kobj_p.rc != 0 && kobj_p.rc != 8 && kobj_p.rc != 5 && kobj_p.rc != 46)) {
		return -8;
	}

	/* 12. 3401 task_terminate on live BSD-backed child task -> KERN_FAILURE (5: get_bsdtask_info != NULL), then SIGKILL + wait4 */
	x_zero(&h_q, sizeof(h_q)); x_zero(&rc_p, sizeof(rc_p));
	h_q.bits = 19u | (21u << 8);
	h_q.size = sizeof(h_q);
	h_q.remote = child_tport;
	h_q.local = rp;
	h_q.id = 3401; /* task_terminate */
	if (xsys_mach_msg(&h_q, 1u, sizeof(h_q), 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&rc_p, 0x102u, 0u, sizeof(rc_p), rp, 2000u) != 0 ||
	    rc_p.h.id != 3501 || rc_p.rc != 5 /* KERN_FAILURE: BSD task rejected by raw Mach task_terminate */) {
		(void)xsys_kill(tpid, 9);
		return -9;
	}
	(void)xsys_kill(tpid, 9);
	int tst = 0;
	if (xsys_wait4_nocancel467(tpid, &tst, 0, (void *)0) != tpid) return -9;
	(void)xsys_mach_port_dealloc(tk, child_tport);

	(void)xsys_mach_port_dealloc(tk, tk_read);
	(void)xsys_mach_port_dealloc(tk, hpriv);
	(void)xsys_mach_port_dealloc(tk, hself);
	return 0;
}

int main(int argc, char **argv, char **envp) {
	uint32_t ord = xsys_step_order(3u);
	if (g_ctor472 != 3u || ord != 4u) return 0x81;
	if (argc < 2 || !x_streq(argv[1], "--skymux-472")) return 0x82;
	int env_ok = 0;
	for (int i = 0; envp && envp[i]; i++) {
		if (x_streq(envp[i], "SKYMUX_ENV=472")) env_ok = 1;
	}
	if (!env_ok) return 0x82;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rp == 0u || xsys_dyld_image_count() < 3u) return 0x83;

	x_zero(&g_sfs472, sizeof(g_sfs472));
	if (xsys_statfs64("/", &g_sfs472) != 0 || (g_sfs472.f_blocks - g_sfs472.f_bfree) != 335ull) return 0x83;

	/* 1 & 2. Cross-Process Skywalk Multiplexing + feth2 <-> netif_compat <-> flowswitch Cascade */
	uint32_t mux_ev = 0u;
	if (run_skywalk_xproc_mux_fsw472(self_pid, &mux_ev) != 0 || mux_ev != 5u) return 0x84;

	/* 3. +20 Brand-New BSD Syscall Suite (401 total BSD syscalls in libSystem) */
	if (run_bsd20_suite472(self_pid) != 0) return 0x85;

	/* 4. +12 Brand-New Mach MIG Suite */
	if (run_mig12_suite472(tk, rp) != 0) return 0x86;

	/* 5. 4-Core Pure-ARM GCD Workqueue + dlopen/dlsym/dlclose + ST7789 Band 232..252 (0xffe0) + XPC1 "SM472" */
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u) return 0x87;
	g_plug_fn472 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn472 == 0u) return 0x87;
	if (xsys_dispatch_wq_init() != 0) return 0x88;
	for (uint32_t s = 0u; s < 4u; s++) {
		g_plug_res472[s] = 0u;
		if (xsys_dispatch_async_f((uint32_t)&wq_item472, s, 1u) != 0) return 0x88;
	}
	for (uint32_t sp = 0u; sp < 40000u && xsys_wq_done_count() < 4u; sp++) xsys_swtch_pri();
	if (xsys_wq_done_count() < 4u) return 0x88;
	uint32_t g_plug_xor = 0u;
	for (uint32_t s = 0u; s < 4u; s++) g_plug_xor ^= g_plug_res472[s];
	if (xsys_dlclose(ph) != 0) return 0x88;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(232u, 252u, 0xffe0u, &fb_hash) != 0 || fb_hash == 0u) return 0x89;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u /* CONTEXT_AS_GUARD */, 8u, 0x4720cafeu, 0x12340472u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4721;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4722 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 10u || !x_memeq(sptr, "SKYMUX_472", 10u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv472 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "mockfs_pg"; kvs[0].vtype = 1u; kvs[0].u64_val = (g_sfs472.f_blocks - g_sfs472.f_bfree);
	kvs[1].key = "mux_ev";    kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)mux_ev;
	kvs[2].key = "new_sys";   kvs[2].vtype = 1u; kvs[2].u64_val = 20ull;
	kvs[3].key = "status";    kvs[3].vtype = 2u; kvs[3].ptr_val = "SM472"; kvs[3].ptr_len = 5u;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4723;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4724) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x95;
}
