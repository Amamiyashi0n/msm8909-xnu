/*
 * Milestone #473: userland/apps/sky_flow.c (/tmp/sky_flow473, armv7k MH_PIE, 0 blx, exit 0x96)
 * 1. 100% Skywalk Nexus & Channel Option Completion (7/7 NXOPT_* & 3/3 CHOPT_*) + Live Bidirectional Zero-Copy Flowswitch:
 *    - Virtual Ethernet pair feth2 (10.73.0.2/24) <-> feth3 (10.73.0.3/24) paired via SIOCSDRVSPEC IF_FAKE_S_CMD_SET_PEER
 *    - NXOPT_NEXUS_PROV_ENTRY (2) & NXOPT_NEXUS_LIST (20) completing 7/7 NXOPT_* + NXCFG_CMD_GET_LLINK_INFO (40) -> -ENOTSUP
 *    - NXCFG_CMD_FLOW_ADD (20) & NXCFG_CMD_FLOW_DEL (21) with verified 528-byte 32-bit struct nx_flow_req ephemeral port/key bind
 *    - CHOPT_TX_LOWAT_THRESH (1), CHOPT_RX_LOWAT_THRESH (2), CHOPT_IF_ADV_CONF (3) completing 3/3 CHOPT_*
 *    - Bidirectional zero-copy Flowswitch CHMODE_USER_PACKET_POOL Arena RX & Alloc/TX <-> BSD SOCK_DGRAM peer over feth2<->feth3
 *    - Live kern.skywalk.stats.{flow,flow_owner,flow_route,flow_switch,net_if,flowidns,protons} & nexus_{provider,channel}_list
 * 2. +20 Brand-New Active BSD Syscalls in libSystem.B.dylib (421 total BSD syscalls):
 *    85, 253, 262, 350, 351, 357, 358, 359, 380, 382, 384, 388, 424, 425, 432, 435, 440, 477, 491, 526
 * 3. +12 Brand-New Mach MIG Routines:
 *    207 kmod_get_info, 222 host_create_mach_voucher, 225 host_set_atm_diagnostic_flag, 227 mach_memory_info,
 *    233 mach_zone_get_zlog_zones, 416 host_swap_exception_ports (0x80000004), 418 mach_vm_wire_external,
 *    3206 mach_port_deallocate, 3231 mach_port_construct (24B OOL), 3232 mach_port_destruct, 3233/3234 mach_port_{un}guard
 * 4. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Cyan-Teal Band 252..272 (0x07ff) + XPC1 "SF473"
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

struct sk_nxctl_init473 {
	uint32_t ni_version;
	uint32_t __ni_align;
	uint64_t ni_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_nxctl_init473) == 16, "nxctl_init == 16");

struct sk_nxprov_params473 {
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

struct sk_nxprov_reg473 {
	uint32_t nxpreg_version;
	uint32_t nxpreg_requested;
	struct sk_nxprov_params473 nxpreg_params;
};

struct sk_nxprov_reg_ent473 {
	uint8_t npre_prov_uuid[16];
	struct sk_nxprov_params473 npre_prov_params;
};
_Static_assert(sizeof(struct sk_nxprov_reg_ent473) == 256, "nxprov_reg_ent == 256");

struct sk_nx_list_req473 {
	uint8_t nl_prov_uuid[16];
	uint32_t nl_num_nx_uuids;
	uint32_t __nl_align;
	uint32_t nl_nx_uuids;
};
_Static_assert(sizeof(struct sk_nx_list_req473) == 28, "nx_list_req == 28");

struct sk_nx_cfg_req473 {
	uint8_t nc_nx_uuid[16];
	int32_t nc_cmd;
	uint32_t nc_req_len;
	uint32_t nc_req;
};
_Static_assert(sizeof(struct sk_nx_cfg_req473) == 28, "nx_cfg_req == 28");

struct sk_nx_spec_req473 {
	union {
		char nsru_name[64];
		uint8_t nsru_uuid[16];
	} nsr_u __attribute__((aligned(8)));
	uint32_t nsr_flags;
	uint8_t nsr_if_uuid[16];
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_nx_spec_req473) == 88, "nx_spec_req == 88");

struct sk_llink_info_req473 {
	uint32_t nlir_version;
	uint16_t nlir_llink_cnt;
	uint16_t __nlir_pad;
	uint64_t __nlir_rsvd[2] __attribute__((aligned(8)));
	uint8_t nlir_llink_buf[128];
};

struct sk_flow_demux_pat473 {
	uint16_t fdp_offset;
	uint16_t fdp_len;
	uint8_t fdp_value[32];
	uint8_t fdp_mask[32];
};
_Static_assert(sizeof(struct sk_flow_demux_pat473) == 68, "flow_demux_pattern == 68");

struct sk_nx_flow_req473 {
	uint16_t nfr_nx_port;
	uint16_t nfr_ethertype;
	uint8_t nfr_etheraddr[6];
	uint16_t __nfr_pad0;
	uint8_t nfr_saddr[28];
	uint8_t nfr_daddr[28];
	uint8_t nfr_ip_protocol;
	uint8_t nfr_transport_protocol;
	uint16_t nfr_flags;
	uint8_t nfr_flow_uuid[16];
	uint32_t nfr_svc_class;
	uint8_t nfr_euuid[16];
	uint32_t nfr_policy_id;
	uint32_t nfr_skip_policy_id;
	int32_t nfr_epid;
	uint32_t nfr_flowadv_idx;
	uint8_t nfr_bind_key[16];
	uint32_t __nfr_pad_qset;
	uint64_t nfr_qset_id __attribute__((aligned(8)));
	uint8_t nfr_parent_flow_uuid[16];
	uint8_t nfr_flow_demux_count;
	uint8_t __nfr_pad_demux;
	struct sk_flow_demux_pat473 nfr_flow_demux_patterns[4];
	uint16_t __nfr_pad_op;
	uint8_t _nfr_opaque[80];
	uint32_t __nfr_tail_align;
} __attribute__((aligned(8)));
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, nfr_saddr) == 0x0c, "nfr_saddr @ 0x0c");
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, nfr_daddr) == 0x28, "nfr_daddr @ 0x28");
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, nfr_flow_uuid) == 0x48, "nfr_flow_uuid @ 0x48");
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, nfr_epid) == 0x74, "nfr_epid @ 0x74");
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, nfr_bind_key) == 0x7c, "nfr_bind_key @ 0x7c");
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, nfr_qset_id) == 0x90, "nfr_qset_id @ 0x90");
_Static_assert(__builtin_offsetof(struct sk_nx_flow_req473, _nfr_opaque) == 0x1bc, "_nfr_opaque @ 0x1bc");
_Static_assert(sizeof(struct sk_nx_flow_req473) == 528, "nx_flow_req == 528");

struct sk_ch_ev_thresh473 {
	int32_t cet_unit;
	uint32_t cet_value;
};

struct sk_ch_init473 {
	uint32_t ci_version;
	uint32_t ci_ch_mode;
	uint32_t ci_ch_ring_id;
	uint16_t ci_nx_port;
	uint8_t ci_nx_uuid[16];
	uint32_t ci_key;
	uint32_t ci_key_len;
	uint32_t __ci_align;
	struct sk_ch_ev_thresh473 ci_tx_lowat;
	struct sk_ch_ev_thresh473 ci_rx_lowat;
	uint64_t ci_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_ch_init473) == 72, "ch_init == 72");

struct sk_ch_info473 {
	union {
		uint64_t cinfo_ch_id_64[2] __attribute__((aligned(8)));
		uint32_t cinfo_ch_id_32[4];
		uint8_t cinfo_ch_id[16];
	};
	uint32_t cinfo_ch_mode;
	uint32_t cinfo_ch_ring_id;
	struct sk_nxprov_params473 cinfo_nxprov_params;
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
	struct sk_ch_ev_thresh473 cinfo_tx_lowat;
	struct sk_ch_ev_thresh473 cinfo_rx_lowat;
} __attribute__((aligned(64)));
_Static_assert(sizeof(struct sk_ch_info473) == 384, "ch_info == 384");

struct sk_csm_ofs473 {
	uint32_t ring_off;
	uint32_t sd_off;
};

struct sk_csm473 {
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
	struct sk_csm_ofs473 csm_ring_ofs[6] __attribute__((aligned(8)));
};

struct sk_ring473 {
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

struct sk_slot_desc473 {
	union {
		struct {
			uint32_t sd_md_idx;
			uint16_t sd_flags;
			uint16_t sd_len;
		};
		uint64_t _sd_private[1] __attribute__((aligned(8)));
	};
};
_Static_assert(sizeof(struct sk_slot_desc473) == 8, "slot_desc == 8");

struct sk_buflet473 {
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
_Static_assert(sizeof(struct sk_buflet473) == 38, "buflet == 38");

struct sk_quantum473 {
	uint8_t __q_flow_id[16];
	uint32_t __q_len;
	uint32_t __q_svc_class;
	volatile uint16_t __q_flags;
	uint16_t __q_pad[3];
} __attribute__((aligned(8)));

struct sk_uquantum473 {
	struct sk_quantum473 qum_com;
	struct sk_buflet473 qum_buf[1];
	uint16_t qum_usecnt;
} __attribute__((aligned(8)));

struct sk_packet_com473 {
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

struct sk_packet_opt473 {
	uint64_t __pkt_opt_data[5] __attribute__((aligned(8)));
} __attribute__((aligned(8)));

struct sk_upacket473 {
	struct sk_uquantum473 pkt_qum;
	struct sk_packet_com473 pkt_com;
	struct sk_packet_opt473 pkt_com_opt;
	uint16_t pkt_bufs_max;
	uint16_t pkt_bufs_cnt;
	uint32_t __pkt_pad;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_upacket473) == 152, "__user_packet == 152");

#pragma pack(push, 1)
struct cf_kv473 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in473 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};
_Static_assert(sizeof(struct sockaddr_in473) == 16, "sockaddr_in == 16");

struct ifreq32_473 {
	char ifr_name[16];
	union {
		int16_t ifru_flags;
		uint32_t ifru_data;
		uint8_t ifru_pad[16];
	} ifr_ifru;
};
_Static_assert(sizeof(struct ifreq32_473) == 32, "ifreq32 == 32");

struct ifaliasreq32_473 {
	char ifra_name[16];
	struct sockaddr_in473 ifra_addr;
	struct sockaddr_in473 ifra_broadaddr;
	struct sockaddr_in473 ifra_mask;
};
_Static_assert(sizeof(struct ifaliasreq32_473) == 64, "ifaliasreq32 == 64");

struct ifdrv32_473 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};
_Static_assert(sizeof(struct ifdrv32_473) == 28, "ifdrv32 == 28");

struct if_fake_req473 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};
_Static_assert(sizeof(struct if_fake_req473) == 160, "if_fake_req == 160");

struct sockaddr_ndrv473 {
	uint8_t snd_len;
	uint8_t snd_family;
	char snd_name[16];
};

struct ndrv_demux_desc473 {
	uint16_t type;
	uint16_t length;
	union {
		uint16_t ether_type;
		uint8_t other[28];
	} data;
};

struct ndrv_protocol_desc32_473 {
	uint32_t version;
	uint32_t protocol_family;
	uint32_t demux_count;
	uint32_t demux_list;
};

struct pollfd473 {
	int32_t fd;
	int16_t events;
	int16_t revents;
};

struct mig_hdr473 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc473 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};

struct mig_ool_desc473 {
	uint32_t addr, size;
	uint8_t dealloc, copy, pad, type;
};

struct statfs64_473 {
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

extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_connect443(int s, const void *name, uint32_t namelen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);
extern int xsys_statfs64(const char *path, void *buf);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_sysctlbyname464(const char *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);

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

extern int xsys_bind473(int s, const void *addr, uint32_t addrlen);
extern int xsys_sendto473(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom473(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);

/* +20 Brand-New #473 BSD Syscalls */
extern int xsys_swapon473(void);
extern int xsys_shmsys473(uint32_t which, int a2, int a3, int a4);
extern int xsys_shmat473(int shmid, const void *shmaddr, int shmflg);
extern int xsys_audit473(const void *record, int length);
extern int xsys_auditon473(int cmd, void *data, int length);
extern int xsys_getaudit_addr473(void *ai_addr, int length);
extern int xsys_setaudit_addr473(const void *ai_addr, int length);
extern int xsys_auditctl473(const char *path);
extern int xsys_mac_execve473(const char *fname, void *argp, void *envp, void *mac_p);
extern int xsys_mac_get_file473(const char *path_p, void *mac_p);
extern int xsys_mac_get_link473(const char *path_p, void *mac_p);
extern int xsys_mac_get_fd473(int fd, void *mac_p);
extern int xsys_mac_mount473(const char *type, const char *path, int flags, void *data, void *mac_p);
extern int xsys_mac_get_mount473(const char *path, void *mac_p);
extern int xsys_audit_session_port473(int asid, uint32_t *portnamep);
extern int xsys_pid_hibernate473(int pid);
extern int xsys_memorystatus_control473(uint32_t command, int32_t pid, uint32_t flags, void *buffer, uint32_t buffersize);
extern int xsys_proc_trace_log473(int pid, uint64_t uniqueid);
extern int xsys_stack_snapshot_with_config473(int ver, void *cfg, uint32_t cfgsz);
extern int xsys_fmount473(const char *type, int fd, int flags, void *data);

static volatile uint32_t g_ctor473 = 0u;
__attribute__((constructor, used))
static void sky_flow473_ctor(void) {
	g_ctor473 = xsys_step_order(2u);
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
	while (s && s[n]) n++;
	return n;
}

static uint32_t x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	if (cap == 0u) return 0u;
	while (src[i] && (i + 1u) < cap) { dst[i] = src[i]; i++; }
	dst[i] = 0;
	return i;
}

static int x_uuid_nonzero(const uint8_t u[16]) {
	uint8_t acc = 0u;
	for (uint32_t i = 0u; i < 16u; i++) acc |= u[i];
	return acc != 0u;
}

static uint16_t x_bswap16(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static uint32_t x_bswap32(uint32_t v) {
	return ((v >> 24) & 0xffu) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | ((v << 24) & 0xff000000u);
}

static uint16_t ipv4_csum473(const uint8_t *hdr, uint32_t len) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i < len; i += 2u) {
		sum += ((uint32_t)hdr[i] << 8) | (uint32_t)hdr[i + 1u];
	}
	while (sum >> 16) sum = (sum & 0xffffu) + (sum >> 16);
	return (uint16_t)(~sum & 0xffffu);
}

static uint16_t udp4_csum473(uint32_t src_be, uint32_t dst_be, const uint8_t *udp, uint32_t ulen) {
	uint32_t sum = 0u;
	const uint8_t *sp = (const uint8_t *)&src_be;
	const uint8_t *dp = (const uint8_t *)&dst_be;
	sum += ((uint32_t)sp[0] << 8) | sp[1];
	sum += ((uint32_t)sp[2] << 8) | sp[3];
	sum += ((uint32_t)dp[0] << 8) | dp[1];
	sum += ((uint32_t)dp[2] << 8) | dp[3];
	sum += 17u;
	sum += ulen;
	for (uint32_t i = 0u; i < ulen; i += 2u) {
		uint32_t lo = (i + 1u < ulen) ? (uint32_t)udp[i + 1u] : 0u;
		sum += ((uint32_t)udp[i] << 8) | lo;
	}
	while (sum >> 16) sum = (sum & 0xffffu) + (sum >> 16);
	uint16_t res = (uint16_t)(~sum & 0xffffu);
	return res == 0u ? 0xffffu : res;
}

static struct sk_nxprov_reg473 g_nxreg473;
static struct sk_nxprov_reg_ent473 g_pentry473;
static struct sk_nx_flow_req473 g_flowreq473;
static struct sk_nx_flow_req473 g_flowdup473;
static struct sk_ch_info473 g_fsw_info473;
static struct statfs64_473 g_sfs473;
static uint8_t g_mib_buf473[8192];
static uint8_t g_jetsam_buf473[2048];

static volatile uint32_t g_plug_fn473 = 0u;
static volatile uint32_t g_plug_xor473 = 0u;
static uint32_t g_slots473[4] = { 0u, 1u, 2u, 3u };

static uint32_t call_plug2_473(uint32_t fn_va, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r12 __asm__("r12") = fn_va & ~1u;
	__asm__ volatile("mov lr, pc ; bx r12" : "+r"(r0) : "r"(r1), "r"(r12) : "r2", "r3", "lr", "memory", "cc");
	return r0;
}

static void wq_worker473(void *ctx) {
	uint32_t s = *(uint32_t *)ctx;
	uint32_t v = call_plug2_473(g_plug_fn473, 0x4730u + s, 0xe473u ^ (s << 4)) | ((uint32_t)xsys_getpid() & 0xffu);
	__atomic_xor_fetch(&g_plug_xor473, v, __ATOMIC_SEQ_CST);
}

static int if_config_ipv4_473(int ctl_s, const char *ifname, uint32_t ip_host_order) {
	struct ifaliasreq32_473 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u;
	ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = x_bswap32(ip_host_order);
	ifra.ifra_broadaddr.sin_len = 16u;
	ifra.ifra_broadaddr.sin_family = 2u;
	ifra.ifra_broadaddr.sin_addr = x_bswap32((ip_host_order & 0xffffff00u) | 0xffu);
	ifra.ifra_mask.sin_len = 16u;
	ifra.ifra_mask.sin_family = 2u;
	ifra.ifra_mask.sin_addr = x_bswap32(0xffffff00u);
	if (xsys_ioctl442(ctl_s, 0x8040691au /* SIOCAIFADDR */, &ifra) != 0) return -1;
	struct ifreq32_473 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)((uint16_t)ifr.ifr_ifru.ifru_flags | 0x1u /* IFF_UP */);
	if (xsys_ioctl442(ctl_s, 0x80206910u /* SIOCSIFFLAGS */, &ifr) != 0) return -1;
	return 0;
}

static int if_up_only473(int ctl_s, const char *ifname) {
	struct ifreq32_473 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)((uint16_t)ifr.ifr_ifru.ifru_flags | 0x1u /* IFF_UP */);
	if (xsys_ioctl442(ctl_s, 0x80206910u /* SIOCSIFFLAGS */, &ifr) != 0) return -1;
	return 0;
}

static int bind_ndrv473(const char *ifname, uint16_t ethertype) {
	int nd = xsys_socket442(27 /* PF_NDRV */, 3 /* SOCK_RAW */, 0);
	if (nd < 0) return -1;
	struct sockaddr_ndrv473 sa;
	x_zero(&sa, sizeof(sa));
	sa.snd_len = sizeof(sa);
	sa.snd_family = 27u;
	x_strcopy(sa.snd_name, ifname, 16u);
	struct ndrv_demux_desc473 dmx;
	x_zero(&dmx, sizeof(dmx));
	dmx.type = 4u; /* NDRV_DEMUXTYPE_ETHERTYPE */
	dmx.length = 2u;
	dmx.data.other[0] = (uint8_t)(ethertype >> 8);
	dmx.data.other[1] = (uint8_t)(ethertype & 0xffu);
	struct ndrv_protocol_desc32_473 pdesc = { 1u, (uint32_t)ethertype, 1u, (uint32_t)&dmx };
	if (xsys_bind473(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_connect443(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_setsockopt449(nd, 0, 4 /* NDRV_SETDMXSPEC */, &pdesc, sizeof(pdesc)) != 0) {
		xsys_close(nd);
		return -1;
	}
	return nd;
}

static int send_tx_upp_pkt473(int fsw_fd, struct sk_ring473 *al_r, struct sk_slot_desc473 *al_sd,
                              struct sk_ring473 *tx_r, struct sk_slot_desc473 *tx_sd,
                              const uint8_t flow_uuid[16], uint32_t s_be, uint32_t d_be, const char payload16[16]) {
	if (xsys_channel_sync471(fsw_fd, 2 /* CHANNEL_SYNC_UPP */, 1u /* CHANNEL_SYNCF_ALLOC */) != 0 ||
	    al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u;
	al_sd[a_idx].sd_md_idx = 0xffffffffu;
	al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket473 *tpkt = (struct sk_upacket473 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 44u);
	tbuf[0] = 0x45u; tbuf[1] = 0x00u; tbuf[2] = 0x00u; tbuf[3] = 44u;
	tbuf[4] = 0x47u; tbuf[5] = 0x31u; tbuf[6] = 0x00u; tbuf[7] = 0x00u;
	tbuf[8] = 64u;   tbuf[9] = 17u;
	memcpy(tbuf + 12u, &s_be, 4u);
	memcpy(tbuf + 16u, &d_be, 4u);
	uint16_t ip_cs = ipv4_csum473(tbuf, 20u);
	tbuf[10] = (uint8_t)(ip_cs >> 8); tbuf[11] = (uint8_t)(ip_cs & 0xffu);
	tbuf[20] = (uint8_t)(47302u >> 8); tbuf[21] = (uint8_t)(47302u & 0xffu);
	tbuf[22] = (uint8_t)(47303u >> 8); tbuf[23] = (uint8_t)(47303u & 0xffu);
	tbuf[24] = 0x00u; tbuf[25] = 24u; tbuf[26] = 0x00u; tbuf[27] = 0x00u;
	memcpy(tbuf + 28u, payload16, 16u);
	uint16_t u_cs = udp4_csum473(s_be, d_be, tbuf + 20u, 24u);
	tbuf[26] = (uint8_t)(u_cs >> 8); tbuf[27] = (uint8_t)(u_cs & 0xffu);
	memcpy(tpkt->pkt_qum.qum_com.__q_flow_id, flow_uuid, 16u);
	tpkt->pkt_qum.qum_com.__q_len = 44u;
	tpkt->pkt_qum.qum_com.__q_svc_class = 0u;
	tpkt->pkt_qum.qum_buf[0].__doff = 0u;
	tpkt->pkt_qum.qum_buf[0].__dlen = 44u;
	tpkt->pkt_com.__headroom = 0u;
	tpkt->pkt_com.__l2_len = 0u;
	tpkt->pkt_com.__csum_flags = 0u;
	tpkt->pkt_bufs_cnt = 1u;
	uint32_t t_idx = tx_r->ring_head;
	tx_sd[t_idx].sd_md_idx = tx_md_idx;
	tx_sd[t_idx].sd_flags = 1u;
	tx_sd[t_idx].sd_len = 44u;
	tx_r->ring_head = (t_idx + 1u == tx_r->ring_num_slots) ? 0u : (t_idx + 1u);
	return xsys_channel_sync471(fsw_fd, 0 /* CHANNEL_SYNC_TX */, 0u);
}

static int run_skyflow_suite473(uint32_t *out_bi_pkts) {
	static const uint8_t k_flow_uuid[16] = {
		0x47,0x30,0x10,0x20,0x30,0x40,0x47,0x31,0x89,0x09,0xaa,0xbb,0xcc,0xdd,0xee,0x73
	};
	static const uint8_t k_bad_uuid[16] = {
		0xde,0xad,0xbe,0xef,0x47,0x30,0x47,0x39,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88
	};
	static const char k_peer_rx[16] = { 'S','K','F','S','W','4','7','3','_','P','E','E','R','_','R','X' };
	static const char k_zero_tx[16] = { 'S','K','F','S','W','4','7','3','_','Z','E','R','O','_','T','X' };

	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return -1;
	struct ifreq32_473 ifr;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u /* SIOCIFDESTROY */, &ifr);

	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206978u /* SIOCIFCREATE */, &ifr) != 0) { xsys_close(ctl_s); return -2; }
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206978u /* SIOCIFCREATE */, &ifr) != 0) { xsys_close(ctl_s); return -2; }

	struct if_fake_req473 freq;
	struct ifdrv32_473 ifd;
	x_zero(&freq, sizeof(freq));
	x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth3", 16u);
	x_strcopy(ifd.ifd_name, "feth2", 16u);
	ifd.ifd_cmd = 1u; /* IF_FAKE_S_CMD_SET_PEER */
	ifd.ifd_len = sizeof(freq);
	ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC */, &ifd) != 0) { xsys_close(ctl_s); return -3; }

	uint8_t k_peer_mac[6]; x_zero(k_peer_mac, 6u);
	if (if_up_only473(ctl_s, "feth3") != 0) { xsys_close(ctl_s); return -4; }
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc020699eu /* SIOCGIFLLADDR */, &ifr) != 0) { xsys_close(ctl_s); return -4; }
	memcpy(k_peer_mac, ((const uint8_t *)&ifr.ifr_ifru) + 2u, 6u);
	if ((k_peer_mac[0] | k_peer_mac[1] | k_peer_mac[2] | k_peer_mac[3] | k_peer_mac[4] | k_peer_mac[5]) == 0u) { xsys_close(ctl_s); return -4; }
	int nd_arp = bind_ndrv473("feth3", 0x0806u /* ETHERTYPE_ARP */);
	int nd_ip4 = bind_ndrv473("feth3", 0x0800u /* ETHERTYPE_IP */);
	if (nd_arp < 0 || nd_ip4 < 0) { xsys_close(ctl_s); return -4; }
	if (if_config_ipv4_473(ctl_s, "feth2", 0x0a490002u /* 10.73.0.2 */) != 0) {
		xsys_close(ctl_s);
		return -4;
	}
	struct sockaddr_in473 sa_fsw, sa_peer;
	x_zero(&sa_fsw, sizeof(sa_fsw));
	sa_fsw.sin_len = 16u; sa_fsw.sin_family = 2u;
	sa_fsw.sin_port = x_bswap16(47302u); sa_fsw.sin_addr = x_bswap32(0x0a490002u);
	x_zero(&sa_peer, sizeof(sa_peer));
	sa_peer.sin_len = 16u; sa_peer.sin_family = 2u;
	sa_peer.sin_port = x_bswap16(47303u); sa_peer.sin_addr = x_bswap32(0x0a490003u);

	/* Send L2 ARP who-has 10.73.0.2 tell 10.73.0.3 on feth3 -> resolves 10.73.0.3 in feth2 ARP cache & learns feth2_mac */
	uint8_t arp_pkt[60], arp_rx[128], feth2_mac[6];
	x_zero(arp_pkt, sizeof(arp_pkt)); x_zero(feth2_mac, 6u);
	for (uint32_t i = 0u; i < 6u; i++) arp_pkt[i] = 0xffu;
	memcpy(arp_pkt + 6u, k_peer_mac, 6u);
	arp_pkt[12] = 0x08u; arp_pkt[13] = 0x06u;
	arp_pkt[14] = 0x00u; arp_pkt[15] = 0x01u; arp_pkt[16] = 0x08u; arp_pkt[17] = 0x00u;
	arp_pkt[18] = 6u;    arp_pkt[19] = 4u;    arp_pkt[20] = 0x00u; arp_pkt[21] = 0x01u; /* ARPOP_REQUEST */
	memcpy(arp_pkt + 22u, k_peer_mac, 6u);
	memcpy(arp_pkt + 28u, &sa_peer.sin_addr, 4u);
	memcpy(arp_pkt + 38u, &sa_fsw.sin_addr, 4u);
	if (xsys_write(nd_arp, arp_pkt, 60u) != 60) return -5;
	int got_mac = 0;
	for (uint32_t tries = 0u; tries < 6u; tries++) {
		struct pollfd473 apfd = { nd_arp, 0x0001, 0 };
		if (xsys_poll449(&apfd, 1u, 1000) != 1) break;
		x_zero(arp_rx, sizeof(arp_rx));
		int an = xsys_read(nd_arp, arp_rx, sizeof(arp_rx));
		if (an >= 42 && arp_rx[12] == 0x08u && arp_rx[13] == 0x06u && x_memeq(arp_rx + 28u, &sa_fsw.sin_addr, 4u)) {
			memcpy(feth2_mac, arp_rx + 22u, 6u);
			if (arp_rx[21] == 0x02u) { got_mac = 1; break; }
			got_mac = 1;
		}
	}
	if (!got_mac) return -5;

	/* Open Skywalk nxctl and cascade feth2 <-> netif_compat <-> flowswitch */
	struct sk_nxctl_init473 ninit;
	x_zero(&ninit, sizeof(ninit));
	ninit.ni_version = 1u;
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -6;

	uint8_t nif_prov_uuid[16], nif_nx_uuid[16], fsw_prov_uuid[16], fsw_nx_uuid[16];
	x_zero(nif_prov_uuid, 16u); x_zero(nif_nx_uuid, 16u);
	x_zero(fsw_prov_uuid, 16u); x_zero(fsw_nx_uuid, 16u);
	x_zero(&g_nxreg473, sizeof(g_nxreg473));
	g_nxreg473.nxpreg_version = 1u;
	g_nxreg473.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg473.nxpreg_params.nxp_name, "msm_netif473", 64u);
	g_nxreg473.nxpreg_params.nxp_type = 2; /* NEXUS_TYPE_NET_IF */
	if (xsys_nexus_register471(ctl_fd, &g_nxreg473, sizeof(g_nxreg473), nif_prov_uuid, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, nif_prov_uuid, 16u, nif_nx_uuid, 16u) != 0) {
		return -7;
	}

	struct sk_nx_spec_req473 nsr_nif, nsr_fsw;
	struct sk_nx_cfg_req473 ncr;
	x_zero(&nsr_nif, sizeof(nsr_nif));
	x_strcopy(nsr_nif.nsr_u.nsru_name, "feth2", 64u);
	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, nif_nx_uuid, 16u);
	ncr.nc_cmd = 0; /* NXCFG_CMD_ATTACH */
	ncr.nc_req_len = sizeof(nsr_nif);
	ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u /* NXOPT_NEXUS_CONFIG */, &ncr, sizeof(ncr)) != 0 ||
	    !x_uuid_nonzero(nsr_nif.nsr_if_uuid)) {
		return -8;
	}

	/* NXCFG_CMD_GET_LLINK_INFO (40) on netif_compat -> -45 (-ENOTSUP) */
	struct sk_llink_info_req473 nlir;
	x_zero(&nlir, sizeof(nlir));
	nlir.nlir_version = 1u;
	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, nif_nx_uuid, 16u);
	ncr.nc_cmd = 40; /* NXCFG_CMD_GET_LLINK_INFO */
	ncr.nc_req_len = sizeof(nlir);
	ncr.nc_req = (uint32_t)&nlir;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != -45) return -9;

	x_zero(&g_nxreg473, sizeof(g_nxreg473));
	g_nxreg473.nxpreg_version = 1u;
	g_nxreg473.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg473.nxpreg_params.nxp_name, "msm_fsw473", 64u);
	g_nxreg473.nxpreg_params.nxp_type = 3; /* NEXUS_TYPE_FLOW_SWITCH */
	if (xsys_nexus_register471(ctl_fd, &g_nxreg473, sizeof(g_nxreg473), fsw_prov_uuid, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, fsw_prov_uuid, 16u, fsw_nx_uuid, 16u) != 0) {
		return -10;
	}

	/* Complete 7/7 NXOPT_*: NXOPT_NEXUS_PROV_ENTRY (2) & NXOPT_NEXUS_LIST (20) */
	x_zero(&g_pentry473, sizeof(g_pentry473));
	memcpy(g_pentry473.npre_prov_uuid, fsw_prov_uuid, 16u);
	uint32_t pelen = sizeof(g_pentry473);
	if (xsys_nexus_get_opt471(ctl_fd, 2u /* NXOPT_NEXUS_PROV_ENTRY */, &g_pentry473, &pelen) != 0 ||
	    g_pentry473.npre_prov_params.nxp_type != 3 ||
	    !x_memeq(g_pentry473.npre_prov_params.nxp_name, "msm_fsw473", 10u)) {
		return -11;
	}
	x_zero(&g_pentry473, sizeof(g_pentry473));
	memcpy(g_pentry473.npre_prov_uuid, k_bad_uuid, 16u);
	pelen = sizeof(g_pentry473);
	if (xsys_nexus_get_opt471(ctl_fd, 2u, &g_pentry473, &pelen) != -2 /* -ENOENT */) return -11;

	uint8_t nx_list_buf[64];
	x_zero(nx_list_buf, sizeof(nx_list_buf));
	struct sk_nx_list_req473 nlr;
	x_zero(&nlr, sizeof(nlr));
	memcpy(nlr.nl_prov_uuid, fsw_prov_uuid, 16u);
	nlr.nl_num_nx_uuids = 4u;
	nlr.nl_nx_uuids = (uint32_t)nx_list_buf;
	uint32_t nlr_len = sizeof(nlr);
	if (xsys_nexus_get_opt471(ctl_fd, 20u /* NXOPT_NEXUS_LIST */, &nlr, &nlr_len) != 0 ||
	    nlr.nl_num_nx_uuids != 1u || !x_memeq(nx_list_buf, fsw_nx_uuid, 16u)) {
		return -12;
	}

	x_zero(&nsr_fsw, sizeof(nsr_fsw));
	memcpy(nsr_fsw.nsr_u.nsru_uuid, nif_nx_uuid, 16u);
	nsr_fsw.nsr_flags = 1u; /* NXSPECREQ_UUID */
	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, fsw_nx_uuid, 16u);
	ncr.nc_cmd = 0; /* NXCFG_CMD_ATTACH */
	ncr.nc_req_len = sizeof(nsr_fsw);
	ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 ||
	    !x_uuid_nonzero(nsr_fsw.nsr_if_uuid)) {
		return -13;
	}

	/* NXCFG_CMD_FLOW_ADD (20): 5-tuple IPv4 UDP flow 10.73.0.2:47302 <-> 10.73.0.3:47303 */
	x_zero(&g_flowreq473, sizeof(g_flowreq473));
	g_flowreq473.nfr_nx_port = 0xffffu; /* NEXUS_PORT_ANY -> auto ephemeral bind */
	memcpy(g_flowreq473.nfr_saddr, &sa_fsw, sizeof(sa_fsw));
	memcpy(g_flowreq473.nfr_daddr, &sa_peer, sizeof(sa_peer));
	g_flowreq473.nfr_ip_protocol = 17u;
	g_flowreq473.nfr_transport_protocol = 17u;
	g_flowreq473.nfr_flags = 0x0101u; /* NXFLOWREQF_TRACK | NXFLOWREQF_FLOWADV */
	memcpy(g_flowreq473.nfr_flow_uuid, k_flow_uuid, 16u);
	g_flowreq473.nfr_epid = -1;
	g_flowreq473.nfr_flowadv_idx = 0xffffffffu;
	memcpy(&g_flowdup473, &g_flowreq473, sizeof(g_flowreq473));

	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, fsw_nx_uuid, 16u);
	ncr.nc_cmd = 20; /* NXCFG_CMD_FLOW_ADD */
	ncr.nc_req_len = sizeof(g_flowreq473);
	ncr.nc_req = (uint32_t)&g_flowreq473;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 ||
	    g_flowreq473.nfr_nx_port < 2u || g_flowreq473.nfr_nx_port == 0xffffu ||
	    g_flowreq473.nfr_flowadv_idx == 0xffffffffu ||
	    !x_uuid_nonzero(g_flowreq473.nfr_bind_key)) {
		return -14;
	}

	/* Duplicate flow UUID -> -17 (-EEXIST) */
	ncr.nc_req = (uint32_t)&g_flowdup473;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != -17) return -15;

	/* Open CHMODE_USER_PACKET_POOL channel directly on kernel-assigned nfr_nx_port + nfr_bind_key */
	struct sk_ch_init473 ci_fsw;
	x_zero(&ci_fsw, sizeof(ci_fsw));
	ci_fsw.ci_version = 1u;
	ci_fsw.ci_ch_mode = 0x00000008u; /* CHMODE_USER_PACKET_POOL */
	ci_fsw.ci_ch_ring_id = 0xffffffffu;
	ci_fsw.ci_nx_port = g_flowreq473.nfr_nx_port;
	memcpy(ci_fsw.ci_nx_uuid, fsw_nx_uuid, 16u);
	ci_fsw.ci_key = (uint32_t)g_flowreq473.nfr_bind_key;
	ci_fsw.ci_key_len = 16u;
	int fsw_fd = xsys_channel_open471(&ci_fsw, sizeof(ci_fsw));
	if (fsw_fd < 0 || ci_fsw.ci_guard == 0ull) return -16;

	/* Complete 3/3 CHOPT_*: TX_LOWAT_THRESH (1), RX_LOWAT_THRESH (2), IF_ADV_CONF (3) */
	struct sk_ch_ev_thresh473 tx_th = { 1 /* BYTES */, 256u }, rx_th = { 0 /* SLOTS */, 1u }, rd_th;
	uint32_t th_len = sizeof(rd_th);
	if (xsys_channel_set_opt471(fsw_fd, 1u, &tx_th, sizeof(tx_th)) != 0) return -17;
	x_zero(&rd_th, sizeof(rd_th)); th_len = sizeof(rd_th);
	if (xsys_channel_get_opt471(fsw_fd, 1u, &rd_th, &th_len) != 0 ||
	    rd_th.cet_unit != 1 || rd_th.cet_value != 256u) return -17;
	if (xsys_channel_set_opt471(fsw_fd, 2u, &rx_th, sizeof(rx_th)) != 0) return -17;
	x_zero(&rd_th, sizeof(rd_th)); th_len = sizeof(rd_th);
	if (xsys_channel_get_opt471(fsw_fd, 2u, &rd_th, &th_len) != 0 ||
	    rd_th.cet_unit != 0 || rd_th.cet_value != 1u) return -17;
	uint32_t adv_en = 1u, adv_len = sizeof(adv_en);
	if (xsys_channel_set_opt471(fsw_fd, 3u /* CHOPT_IF_ADV_CONF */, &adv_en, sizeof(adv_en)) != 0) return -18;
	if (xsys_channel_get_opt471(fsw_fd, 3u, &adv_en, &adv_len) != -42 /* -ENOPROTOOPT */) return -18;
	adv_en = 0u;
	if (xsys_channel_set_opt471(fsw_fd, 3u, &adv_en, sizeof(adv_en)) != 0) return -18;

	x_zero(&g_fsw_info473, sizeof(g_fsw_info473));
	if (xsys_channel_get_info471(fsw_fd, &g_fsw_info473, sizeof(g_fsw_info473)) != 0 ||
	    g_fsw_info473.cinfo_mem_base == 0u) return -19;
	struct sk_csm473 *csm = (struct sk_csm473 *)(g_fsw_info473.cinfo_mem_base + g_fsw_info473.cinfo_schema_offset);
	if (csm->csm_ver != 18u || csm->csm_tx_rings != 1u || csm->csm_rx_rings != 1u || csm->csm_allocator_ring_pairs < 1u) return -19;
	struct sk_ring473 *tx_r = (struct sk_ring473 *)((uint32_t)csm + csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc473 *tx_sd = (struct sk_slot_desc473 *)((uint32_t)csm + csm->csm_ring_ofs[0].sd_off);
	struct sk_ring473 *rx_r = (struct sk_ring473 *)((uint32_t)csm + csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc473 *rx_sd = (struct sk_slot_desc473 *)((uint32_t)csm + csm->csm_ring_ofs[1].sd_off);
	struct sk_ring473 *al_r = (struct sk_ring473 *)((uint32_t)csm + csm->csm_ring_ofs[2].ring_off);
	struct sk_slot_desc473 *al_sd = (struct sk_slot_desc473 *)((uint32_t)csm + csm->csm_ring_ofs[2].sd_off);
	struct sk_ring473 *fr_r = (struct sk_ring473 *)((uint32_t)csm + csm->csm_ring_ofs[3].ring_off);
	struct sk_slot_desc473 *fr_sd = (struct sk_slot_desc473 *)((uint32_t)csm + csm->csm_ring_ofs[3].sd_off);

	/* 1) Inbound Zero-Copy: PF_NDRV L2 Ethernet+IPv4+UDP on feth3 -> feth2 -> netif -> flowswitch -> Arena RX ring */
	uint8_t l2_in[60]; x_zero(l2_in, sizeof(l2_in));
	memcpy(l2_in, feth2_mac, 6u);
	memcpy(l2_in + 6u, k_peer_mac, 6u);
	l2_in[12] = 0x08u; l2_in[13] = 0x00u;
	uint8_t *ip_in = l2_in + 14u;
	ip_in[0] = 0x45u; ip_in[1] = 0x00u; ip_in[2] = 0x00u; ip_in[3] = 44u;
	ip_in[4] = 0x47u; ip_in[5] = 0x30u; ip_in[6] = 0x00u; ip_in[7] = 0x00u;
	ip_in[8] = 64u;   ip_in[9] = 17u;
	memcpy(ip_in + 12u, &sa_peer.sin_addr, 4u);
	memcpy(ip_in + 16u, &sa_fsw.sin_addr, 4u);
	uint16_t in_ics = ipv4_csum473(ip_in, 20u);
	ip_in[10] = (uint8_t)(in_ics >> 8); ip_in[11] = (uint8_t)(in_ics & 0xffu);
	ip_in[20] = (uint8_t)(47303u >> 8); ip_in[21] = (uint8_t)(47303u & 0xffu);
	ip_in[22] = (uint8_t)(47302u >> 8); ip_in[23] = (uint8_t)(47302u & 0xffu);
	ip_in[24] = 0x00u; ip_in[25] = 24u; ip_in[26] = 0x00u; ip_in[27] = 0x00u;
	memcpy(ip_in + 28u, k_peer_rx, 16u);
	uint16_t in_ucs = udp4_csum473(sa_peer.sin_addr, sa_fsw.sin_addr, ip_in + 20u, 24u);
	ip_in[26] = (uint8_t)(in_ucs >> 8); ip_in[27] = (uint8_t)(in_ucs & 0xffu);
	if (xsys_write(nd_ip4, l2_in, 60u) != 60) return -20;
	struct pollfd473 fpfd = { fsw_fd, 0x0001 /* POLLIN */, 0 };
	if (xsys_poll449(&fpfd, 1u, 3000) != 1 || (fpfd.revents & 0x0001) == 0) return -20;
	if (xsys_channel_sync471(fsw_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -20;
	uint32_t r_idx = rx_r->ring_head;
	uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
	uint32_t r_md_base = (uint32_t)rx_r + rx_r->ring_md_base;
	uint32_t r_buf_base = (uint32_t)rx_r + rx_r->ring_def_buf_base;
	struct sk_upacket473 *rpkt = (struct sk_upacket473 *)(r_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
	const uint8_t *rbuf = (const uint8_t *)(r_buf_base + rpkt->pkt_qum.qum_buf[0].__bidx * rx_r->ring_def_buf_size + rpkt->pkt_qum.qum_buf[0].__doff);
	if (rpkt->pkt_qum.qum_com.__q_len < 44u || (rbuf[0] >> 4) != 4u || !x_memeq(rbuf + 28u, k_peer_rx, 16u)) return -21;
	/* Detach RX slot while preserving sd_len for kr_rxprologue_upp, then return packet to Free ring */
	rx_sd[r_idx].sd_flags = 0u;
	rx_sd[r_idx].sd_md_idx = 0xffffffffu;
	rx_r->ring_head = (r_idx + 1u == rx_r->ring_num_slots) ? 0u : (r_idx + 1u);
	if (xsys_channel_sync471(fsw_fd, 1 /* CHANNEL_SYNC_RX */, 0u) != 0) return -21;
	uint32_t f_idx = fr_r->ring_head;
	fr_sd[f_idx].sd_md_idx = rx_md_idx;
	fr_sd[f_idx].sd_flags = 1u;
	fr_sd[f_idx].sd_len = 0u;
	fr_r->ring_head = (f_idx + 1u == fr_r->ring_num_slots) ? 0u : (f_idx + 1u);
	if (xsys_channel_sync471(fsw_fd, 2 /* CHANNEL_SYNC_UPP */, 2u /* CHANNEL_SYNCF_FREE */) != 0) return -21;

	/* 2) Outbound Zero-Copy: Arena Alloc/TX ring -> flowswitch -> netif -> feth2 -> feth3 -> PF_NDRV nd_ip4 */
	if (send_tx_upp_pkt473(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flowreq473.nfr_flow_uuid, sa_fsw.sin_addr, sa_peer.sin_addr, k_zero_tx) != 0) return -22;
	struct pollfd473 ip_pfd = { nd_ip4, 0x0001, 0 };
	if (xsys_poll449(&ip_pfd, 1u, 300) != 1) {
		/* Answer on-demand fsw_resolve ARP request if flow_route triggered ARP probe on 1st TX */
		struct pollfd473 ar_pfd = { nd_arp, 0x0001, 0 };
		while (xsys_poll449(&ar_pfd, 1u, 200) == 1) {
			x_zero(arp_rx, sizeof(arp_rx));
			int rn = xsys_read(nd_arp, arp_rx, sizeof(arp_rx));
			if (rn >= 42 && arp_rx[21] == 0x01u && x_memeq(arp_rx + 38u, &sa_peer.sin_addr, 4u)) {
				uint8_t arep[60]; x_zero(arep, sizeof(arep));
				memcpy(arep, feth2_mac, 6u); memcpy(arep + 6u, k_peer_mac, 6u);
				arep[12] = 0x08u; arep[13] = 0x06u; arep[15] = 0x01u; arep[16] = 0x08u;
				arep[18] = 6u; arep[19] = 4u; arep[21] = 0x02u;
				memcpy(arep + 22u, k_peer_mac, 6u); memcpy(arep + 28u, &sa_peer.sin_addr, 4u);
				memcpy(arep + 32u, feth2_mac, 6u);  memcpy(arep + 38u, &sa_fsw.sin_addr, 4u);
				(void)xsys_write(nd_arp, arep, 60u);
			}
		}
		if (send_tx_upp_pkt473(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flowreq473.nfr_flow_uuid, sa_fsw.sin_addr, sa_peer.sin_addr, k_zero_tx) != 0) return -22;
	}
	int got_out = 0;
	for (uint32_t k = 0u; k < 8u; k++) {
		ip_pfd.fd = nd_ip4; ip_pfd.events = 0x0001; ip_pfd.revents = 0;
		if (xsys_poll449(&ip_pfd, 1u, 1500) != 1) break;
		uint8_t l2_rx[160]; x_zero(l2_rx, sizeof(l2_rx));
		int ln = xsys_read(nd_ip4, l2_rx, sizeof(l2_rx));
		if (ln >= 58 && l2_rx[12] == 0x08u && l2_rx[13] == 0x00u && l2_rx[23] == 17u &&
		    l2_rx[34] == (uint8_t)(47302u >> 8) && l2_rx[35] == (uint8_t)(47302u & 0xffu) &&
		    l2_rx[36] == (uint8_t)(47303u >> 8) && l2_rx[37] == (uint8_t)(47303u & 0xffu) &&
		    x_memeq(l2_rx + 42u, k_zero_tx, 16u)) {
			got_out = 1;
			break;
		}
	}
	if (!got_out) return -23;
	*out_bi_pkts = 2u;

	/* Live Flowswitch, Netif & Namespace MIB sysctl telemetry */
	static const char *const k_mibs[9] = {
		"kern.skywalk.stats.flow",
		"kern.skywalk.stats.flow_owner",
		"kern.skywalk.stats.flow_route",
		"kern.skywalk.stats.flow_switch",
		"kern.skywalk.stats.net_if",
		"kern.skywalk.stats.flowidns",
		"kern.skywalk.stats.protons",
		"kern.skywalk.nexus_provider_list",
		"kern.skywalk.nexus_channel_list"
	};
	for (uint32_t i = 0u; i < 9u; i++) {
		uint32_t mlen = sizeof(g_mib_buf473);
		if (xsys_sysctlbyname464(k_mibs[i], x_strlen(k_mibs[i]), g_mib_buf473, &mlen, (const void *)0, 0u) != 0 || mlen == 0u) {
			return -24;
		}
	}

	/* NXCFG_CMD_FLOW_DEL (21) + negative repeat delete (-ENOENT) + ordered clean teardown */
	x_zero(&ncr, sizeof(ncr));
	memcpy(ncr.nc_nx_uuid, fsw_nx_uuid, 16u);
	ncr.nc_cmd = 21; /* NXCFG_CMD_FLOW_DEL */
	ncr.nc_req_len = sizeof(g_flowreq473);
	ncr.nc_req = (uint32_t)&g_flowreq473;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -25;
	if (xsys_guarded_close(fsw_fd, &ci_fsw.ci_guard) != 0) return -25;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) >= 0) return -25;

	memcpy(ncr.nc_nx_uuid, fsw_nx_uuid, 16u);
	ncr.nc_cmd = 1; /* NXCFG_CMD_DETACH */
	ncr.nc_req_len = sizeof(nsr_fsw);
	ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -26;

	memcpy(ncr.nc_nx_uuid, nif_nx_uuid, 16u);
	ncr.nc_cmd = 1; /* NXCFG_CMD_DETACH */
	ncr.nc_req_len = sizeof(nsr_nif);
	ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -26;

	if (xsys_nexus_destroy471(ctl_fd, fsw_nx_uuid, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, fsw_prov_uuid, 16u) != 0 ||
	    xsys_nexus_destroy471(ctl_fd, nif_nx_uuid, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, nif_prov_uuid, 16u) != 0 ||
	    xsys_guarded_close(ctl_fd, &ninit.ni_guard) != 0) {
		return -27;
	}
	xsys_close(nd_ip4);
	xsys_close(nd_arp);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u);
	if (xsys_ioctl442(ctl_s, 0x80206979u, &ifr) != 0) { xsys_close(ctl_s); return -28; }
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0x80206979u, &ifr) != 0) { xsys_close(ctl_s); return -28; }
	xsys_close(ctl_s);
	return 0;
}

static int run_bsd20_suite473(void) {
	uint8_t dummy[64]; x_zero(dummy, sizeof(dummy));
	uint32_t pnam = 0u;
	if (xsys_swapon473() != -45) return -1;
	if (xsys_shmsys473(99u, 0, 0, 0) >= 0) return -2;
	if (xsys_shmat473(-1, (const void *)0, 0) >= 0) return -3;
	if (xsys_audit473(dummy, 16) != -78) return -4;
	if (xsys_auditon473(0, dummy, 16) != -78) return -5;
	if (xsys_getaudit_addr473(dummy, 64) != -78) return -6;
	if (xsys_setaudit_addr473(dummy, 64) != -78) return -7;
	if (xsys_auditctl473("/tmp/no_audit473") != -78) return -8;
	if (xsys_mac_execve473("/tmp/no_exec473", (void *)0, (void *)0, (void *)0) >= 0) return -9;
	if (xsys_mac_get_file473("/etc/motd", (void *)0) >= 0) return -10;
	if (xsys_mac_get_link473("/etc/motd", (void *)0) >= 0) return -11;
	if (xsys_mac_get_fd473(-1, (void *)0) >= 0) return -12;
	if (xsys_mac_mount473("mockfs", "/tmp/no_mnt473", 0, (void *)0, (void *)0) >= 0) return -13;
	if (xsys_mac_get_mount473("/", (void *)0) >= 0) return -14;
	if (xsys_audit_session_port473(0, &pnam) != -78) return -15;
	if (xsys_pid_hibernate473(-2) != 0) return -16;
	int self_pid = xsys_getpid();
	int jsz = xsys_memorystatus_control473(1u /* MEMORYSTATUS_CMD_GET_PRIORITY_LIST */, self_pid, 0u, (void *)0, 0u);
	if (jsz <= 0 || (uint32_t)jsz > sizeof(g_jetsam_buf473)) return -17;
	x_zero(g_jetsam_buf473, sizeof(g_jetsam_buf473));
	if (xsys_memorystatus_control473(1u, self_pid, 0u, g_jetsam_buf473, (uint32_t)jsz) != jsz) return -17;
	(void)xsys_proc_trace_log473(xsys_getpid(), 0x47300473ull);
	if (xsys_stack_snapshot_with_config473(0, (void *)0, 0u) >= 0) return -19;
	if (xsys_fmount473("mockfs", -1, 0, (void *)0) >= 0) return -20;
	return 0;
}

static int mig_rpc473(const void *req, uint32_t req_sz, void *rep, uint32_t rep_sz, uint32_t rp) {
	if (xsys_mach_msg((void *)req, 1u, req_sz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u, 0u, rep_sz, rp, 3000u) != 0) return -1;
	return 0;
}

static int mig_get_hpriv473(uint32_t tk, uint32_t rp, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr473 h; uint64_t ndr; int32_t which; } req;
	struct { struct mig_hdr473 h; uint32_t body; struct mig_port_desc473 pd; uint8_t tr[64]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req);
	req.h.remote = tk; req.h.local = rp; req.h.id = 3409 /* task_get_special_port */;
	req.ndr = 0x0000000100000000ull; req.which = 2 /* TASK_HOST_PORT -> host_priv */;
	if (mig_rpc473(&req, sizeof(req), &rep, sizeof(rep), rp) != 0) return -1;
	if (rep.h.id != 3509 || (rep.h.bits & 0x80000000u) == 0u || rep.pd.name == 0u) return -1;
	*out_port = rep.pd.name;
	return 0;
}

static int run_mig12_suite473(uint32_t tk, uint32_t hs, uint32_t rp) {
	static const uint64_t k_ndr = 0x0000000100000000ull;
	#pragma pack(push, 4)
	struct { struct mig_hdr473 h; } h_only_q;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_ool_desc473 ool;
		uint64_t ndr;
		uint32_t cnt;
		uint8_t tr[64];
	} ool1_p;
	struct {
		struct mig_hdr473 h;
		uint64_t ndr;
		uint32_t recipes_cnt;
		uint32_t key, cmd, prev_v, csz;
	} vch_q;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_port_desc473 vch;
		uint8_t tr[64];
	} vch_p;
	struct {
		struct mig_hdr473 h;
		uint64_t ndr;
		uint32_t flag;
	} u32_q;
	struct {
		struct mig_hdr473 h;
		uint64_t ndr;
		int32_t ret;
		uint32_t out_val;
		uint8_t tr[64];
	} std_p;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_ool_desc473 names, info, mem_info;
		uint64_t ndr;
		uint32_t names_cnt, info_cnt, mem_cnt;
		uint8_t tr[64];
	} mmi_p;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_port_desc473 new_p;
		uint64_t ndr;
		uint32_t mask;
		int32_t behavior, flavor;
	} swp_q;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_port_desc473 old_h[32];
		uint64_t ndr;
		uint32_t masks_cnt;
		uint32_t masks[32];
		int32_t behaviors[32];
		int32_t flavors[32];
		uint8_t tr[64];
	} swp_p;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_port_desc473 task_p;
		uint64_t ndr;
		uint32_t addr, size;
		int32_t prot;
	} wire_q;
	struct {
		uint32_t flags;
		uint32_t mpl_qlimit;
		uint64_t reserved[2];
	} mpo24;
	struct {
		struct mig_hdr473 h;
		uint32_t desc_cnt;
		struct mig_ool_desc473 opt_ool;
		uint64_t ndr;
		uint64_t context;
	} pcon_q;
	struct {
		struct mig_hdr473 h;
		uint64_t ndr;
		uint32_t name;
		uint64_t guard;
		int32_t strict;
	} pgrd_q;
	struct {
		struct mig_hdr473 h;
		uint64_t ndr;
		uint32_t name;
		uint64_t guard;
	} pung_q;
	struct {
		struct mig_hdr473 h;
		uint64_t ndr;
		uint32_t name;
		int32_t srdelta;
		uint64_t guard;
	} pdst_q;
	#pragma pack(pop)
	_Static_assert(sizeof(mpo24) == 24, "mach_port_options == 24");
	_Static_assert(sizeof(pcon_q) == 56, "pcon_q == 56");
	_Static_assert(sizeof(pgrd_q) == 48, "pgrd_q == 48");
	_Static_assert(sizeof(pung_q) == 44, "pung_q == 44");
	_Static_assert(sizeof(pdst_q) == 48, "pdst_q == 48");

	/* 1. 207 kmod_get_info */
	x_zero(&h_only_q, sizeof(h_only_q)); x_zero(&ool1_p, sizeof(ool1_p));
	h_only_q.h.bits = 19u | (21u << 8); h_only_q.h.size = sizeof(h_only_q);
	h_only_q.h.remote = hs; h_only_q.h.local = rp; h_only_q.h.id = 207;
	if (mig_rpc473(&h_only_q, sizeof(h_only_q), &ool1_p, sizeof(ool1_p), rp) != 0) return -1;
	if (ool1_p.h.id != 307) return -1;
	if ((ool1_p.h.bits & 0x80000000u) != 0u && ool1_p.ool.addr != 0u && ool1_p.ool.size != 0u) {
		(void)xsys_vm_deallocate(tk, ool1_p.ool.addr, ool1_p.ool.size);
	}

	/* 2. 222 host_create_mach_voucher (16B NOOP recipe -> valid Mach voucher port) */
	x_zero(&vch_q, sizeof(vch_q)); x_zero(&vch_p, sizeof(vch_p));
	vch_q.h.bits = 19u | (21u << 8); vch_q.h.size = sizeof(vch_q);
	vch_q.h.remote = hs; vch_q.h.local = rp; vch_q.h.id = 222;
	vch_q.ndr = k_ndr; vch_q.recipes_cnt = 16u;
	vch_q.key = 0xffffffffu /* MACH_VOUCHER_ATTR_KEY_ALL */; vch_q.cmd = 1u /* MACH_VOUCHER_ATTR_COPY */; vch_q.prev_v = 0u; vch_q.csz = 0u;
	if (mig_rpc473(&vch_q, sizeof(vch_q), &vch_p, sizeof(vch_p), rp) != 0 || vch_p.h.id != 322 ||
	    (vch_p.h.bits & 0x80000000u) == 0u) return -2;
	if (vch_p.vch.name != 0u) (void)xsys_mach_port_dealloc(tk, vch_p.vch.name);

	/* 3. 225 host_set_atm_diagnostic_flag */
	x_zero(&u32_q, sizeof(u32_q)); x_zero(&std_p, sizeof(std_p));
	u32_q.h.bits = 19u | (21u << 8); u32_q.h.size = sizeof(u32_q);
	u32_q.h.remote = hs; u32_q.h.local = rp; u32_q.h.id = 225;
	u32_q.ndr = k_ndr; u32_q.flag = 0u;
	if (mig_rpc473(&u32_q, sizeof(u32_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 325 ||
	    std_p.ret == -303 /* MIG_BAD_ID */ || std_p.ret == -304 /* MIG_BAD_ARGUMENTS */) return -3;

	/* 4. 227 mach_memory_info (live kernel zone & VM tag telemetry) */
	x_zero(&h_only_q, sizeof(h_only_q)); x_zero(&mmi_p, sizeof(mmi_p));
	h_only_q.h.bits = 19u | (21u << 8); h_only_q.h.size = sizeof(h_only_q);
	h_only_q.h.remote = hs; h_only_q.h.local = rp; h_only_q.h.id = 227;
	if (mig_rpc473(&h_only_q, sizeof(h_only_q), &mmi_p, sizeof(mmi_p), rp) != 0 || mmi_p.h.id != 327 ||
	    (mmi_p.h.bits & 0x80000000u) == 0u || mmi_p.desc_cnt != 3u || mmi_p.names_cnt < 32u) return -4;
	if (mmi_p.names.addr && mmi_p.names.size) (void)xsys_vm_deallocate(tk, mmi_p.names.addr, mmi_p.names.size);
	if (mmi_p.info.addr && mmi_p.info.size) (void)xsys_vm_deallocate(tk, mmi_p.info.addr, mmi_p.info.size);
	if (mmi_p.mem_info.addr && mmi_p.mem_info.size) (void)xsys_vm_deallocate(tk, mmi_p.mem_info.addr, mmi_p.mem_info.size);

	/* 5. 233 mach_zone_get_zlog_zones */
	x_zero(&h_only_q, sizeof(h_only_q)); x_zero(&ool1_p, sizeof(ool1_p));
	h_only_q.h.bits = 19u | (21u << 8); h_only_q.h.size = sizeof(h_only_q);
	h_only_q.h.remote = hs; h_only_q.h.local = rp; h_only_q.h.id = 233;
	if (mig_rpc473(&h_only_q, sizeof(h_only_q), &ool1_p, sizeof(ool1_p), rp) != 0 || ool1_p.h.id != 333) return -5;
	if ((ool1_p.h.bits & 0x80000000u) != 0u && ool1_p.ool.addr && ool1_p.ool.size) {
		(void)xsys_vm_deallocate(tk, ool1_p.ool.addr, ool1_p.ool.size);
	}

	/* 6. 416 host_swap_exception_ports (0x80000004 MACH_EXCEPTION_CODES | EXCEPTION_IDENTITY_PROTECTED) */
	uint32_t exc_p = 0u;
	if (xsys_port_alloc471(tk, 1u, &exc_p) != 0 || exc_p == 0u ||
	    xsys_port_insert471(tk, exc_p, exc_p, 20u) != 0) return -6;
	x_zero(&swp_q, sizeof(swp_q)); x_zero(&swp_p, sizeof(swp_p));
	swp_q.h.bits = 0x80000000u | 19u | (21u << 8); swp_q.h.size = sizeof(swp_q);
	swp_q.h.remote = hs; swp_q.h.local = rp; swp_q.h.id = 416;
	swp_q.desc_cnt = 1u; swp_q.new_p.name = exc_p; swp_q.new_p.disp = 19u; swp_q.new_p.type = 0u;
	swp_q.ndr = k_ndr; swp_q.mask = 0x800u /* EXC_MASK_RPC_ALERT */;
	swp_q.behavior = (int32_t)0x80000004u; swp_q.flavor = 1 /* ARM_THREAD_STATE */;
	if (mig_rpc473(&swp_q, sizeof(swp_q), &swp_p, sizeof(swp_p), rp) != 0 || swp_p.h.id != 516 ||
	    (swp_p.h.bits & 0x80000000u) == 0u) return -6;
	for (uint32_t i = 0u; i < 32u; i++) {
		if (swp_p.old_h[i].name != 0u && swp_p.old_h[i].name != exc_p) (void)xsys_mach_port_dealloc(tk, swp_p.old_h[i].name);
	}
	swp_q.new_p.name = 0u; swp_q.flavor = 0; x_zero(&swp_p, sizeof(swp_p));
	if (mig_rpc473(&swp_q, sizeof(swp_q), &swp_p, sizeof(swp_p), rp) != 0 || swp_p.h.id != 516 ||
	    (swp_p.h.bits & 0x80000000u) == 0u || swp_p.masks_cnt < 1u || swp_p.old_h[0].name != exc_p) return -6;
	(void)xsys_mach_port_dealloc(tk, swp_p.old_h[0].name);
	(void)xsys_mach_port_dealloc(tk, exc_p);
	(void)xsys_port_mod_refs471(tk, exc_p, 1u, -1);

	/* 7. 418 mach_vm_wire_external (wire RW -> unwire NONE) */
	uint32_t w_va = 0u;
	if (xsys_vm_allocate(tk, &w_va, 4096u) != 0 || w_va == 0u) return -7;
	*(volatile uint32_t *)w_va = 0x47304180u;
	x_zero(&wire_q, sizeof(wire_q)); x_zero(&std_p, sizeof(std_p));
	wire_q.h.bits = 0x80000000u | 19u | (21u << 8); wire_q.h.size = sizeof(wire_q);
	wire_q.h.remote = hs; wire_q.h.local = rp; wire_q.h.id = 418;
	wire_q.desc_cnt = 1u; wire_q.task_p.name = tk; wire_q.task_p.disp = 19u; wire_q.task_p.type = 0u;
	_Static_assert(sizeof(wire_q) == 60, "wire_q == 60");
	wire_q.ndr = k_ndr; wire_q.addr = w_va; wire_q.size = 4096u; wire_q.prot = 3;
	if (mig_rpc473(&wire_q, sizeof(wire_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 518 || std_p.ret != 0) return -7;
	wire_q.prot = 0; x_zero(&std_p, sizeof(std_p));
	if (mig_rpc473(&wire_q, sizeof(wire_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 518 || std_p.ret != 0) return -7;
	(void)xsys_vm_deallocate(tk, w_va, 4096u);

	/* 8. 3206 mach_port_deallocate */
	uint32_t tmp_p = 0u;
	if (xsys_port_alloc471(tk, 1u, &tmp_p) != 0 || tmp_p == 0u || xsys_port_insert471(tk, tmp_p, tmp_p, 20u) != 0) return -8;
	x_zero(&u32_q, sizeof(u32_q)); x_zero(&std_p, sizeof(std_p));
	u32_q.h.bits = 19u | (21u << 8); u32_q.h.size = sizeof(u32_q);
	u32_q.h.remote = tk; u32_q.h.local = rp; u32_q.h.id = 3206;
	u32_q.ndr = k_ndr; u32_q.flag = tmp_p;
	if (mig_rpc473(&u32_q, sizeof(u32_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 3306 || std_p.ret != 0) return -8;
	(void)xsys_port_mod_refs471(tk, tmp_p, 1u, -1);

	/* 9..12. 3231 mach_port_construct (24B OOL) -> 3234 unguard -> 3233 guard -> 3232 destruct */
	x_zero(&mpo24, sizeof(mpo24));
	mpo24.flags = 0x13u; /* MPO_CONTEXT_AS_GUARD (1) | MPO_QLIMIT (2) | MPO_INSERT_SEND_RIGHT (0x10) */
	mpo24.mpl_qlimit = 5u;
	x_zero(&pcon_q, sizeof(pcon_q)); x_zero(&std_p, sizeof(std_p));
	pcon_q.h.bits = 0x80000000u | 19u | (21u << 8); pcon_q.h.size = sizeof(pcon_q);
	pcon_q.h.remote = tk; pcon_q.h.local = rp; pcon_q.h.id = 3231;
	pcon_q.desc_cnt = 1u;
	pcon_q.opt_ool.addr = (uint32_t)&mpo24; pcon_q.opt_ool.size = 24u;
	pcon_q.opt_ool.dealloc = 0u; pcon_q.opt_ool.copy = 0u; pcon_q.opt_ool.type = 1u; /* MACH_MSG_OOL_DESCRIPTOR */
	pcon_q.ndr = k_ndr; pcon_q.context = 0ull;
	if (mig_rpc473(&pcon_q, sizeof(pcon_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 3331 ||
	    std_p.ret != 0 || std_p.out_val == 0u) return -9;
	uint32_t g_p = std_p.out_val;

	x_zero(&pgrd_q, sizeof(pgrd_q)); x_zero(&std_p, sizeof(std_p));
	pgrd_q.h.bits = 19u | (21u << 8); pgrd_q.h.size = sizeof(pgrd_q);
	pgrd_q.h.remote = tk; pgrd_q.h.local = rp; pgrd_q.h.id = 3233;
	pgrd_q.ndr = k_ndr; pgrd_q.name = g_p; pgrd_q.guard = 0x0000000047303344ull; pgrd_q.strict = 0;
	if (mig_rpc473(&pgrd_q, sizeof(pgrd_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 3333 || std_p.ret != 0) return -10;

	x_zero(&pung_q, sizeof(pung_q)); x_zero(&std_p, sizeof(std_p));
	pung_q.h.bits = 19u | (21u << 8); pung_q.h.size = sizeof(pung_q);
	pung_q.h.remote = tk; pung_q.h.local = rp; pung_q.h.id = 3234;
	pung_q.ndr = k_ndr; pung_q.name = g_p; pung_q.guard = 0x0000000047303344ull;
	if (mig_rpc473(&pung_q, sizeof(pung_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 3334 || std_p.ret != 0) return -11;

	x_zero(&pgrd_q, sizeof(pgrd_q)); x_zero(&std_p, sizeof(std_p));
	pgrd_q.h.bits = 19u | (21u << 8); pgrd_q.h.size = sizeof(pgrd_q);
	pgrd_q.h.remote = tk; pgrd_q.h.local = rp; pgrd_q.h.id = 3233;
	pgrd_q.ndr = k_ndr; pgrd_q.name = g_p; pgrd_q.guard = 0x000000004731cafeull; pgrd_q.strict = 0;
	if (mig_rpc473(&pgrd_q, sizeof(pgrd_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 3333 || std_p.ret != 0) return -11;

	x_zero(&pdst_q, sizeof(pdst_q)); x_zero(&std_p, sizeof(std_p));
	pdst_q.h.bits = 19u | (21u << 8); pdst_q.h.size = sizeof(pdst_q);
	pdst_q.h.remote = tk; pdst_q.h.local = rp; pdst_q.h.id = 3232;
	pdst_q.ndr = k_ndr; pdst_q.name = g_p; pdst_q.srdelta = 0; pdst_q.guard = 0x000000004731cafeull;
	if (mig_rpc473(&pdst_q, sizeof(pdst_q), &std_p, sizeof(std_p), rp) != 0 || std_p.h.id != 3332 || std_p.ret != 0) return -12;
	return 0;
}

int main(int argc, char **argv, char **envp) {
	if (g_ctor473 == 0u || argc < 2 || !x_streq(argv[1], "--skyflow-473")) return 0x81;
	int env_ok = 0;
	for (int i = 0; envp && envp[i]; i++) {
		if (x_streq(envp[i], "SKYFLOW_ENV=473")) env_ok = 1;
	}
	if (!env_ok) return 0x82;

	uint32_t tk = xsys_task_self();
	uint32_t hself = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	uint32_t hs = 0u;
	if (tk == 0u || hself == 0u || rp == 0u || mig_get_hpriv473(tk, rp, &hs) != 0 || hs == 0u) return 0x83;

	x_zero(&g_sfs473, sizeof(g_sfs473));
	if (xsys_statfs64("/", &g_sfs473) != 0 || (g_sfs473.f_blocks - g_sfs473.f_bfree) != 335ull) return 0x84;

	uint32_t img_before = xsys_dyld_image_count();
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u || xsys_dyld_image_count() != (img_before + 1u)) return 0x85;
	g_plug_fn473 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn473 == 0u) return 0x85;
	if (xsys_dispatch_wq_init() != 0) return 0x86;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker473, (uint32_t)&g_slots473[s], 1u) != 0) return 0x86;
	}
	for (uint32_t spin = 0u; spin < 200000u && xsys_wq_done_count() < 4u; spin++) xsys_swtch_pri();
	if (xsys_wq_done_count() < 4u || g_plug_xor473 == 0u) return 0x86;
	if (xsys_dlclose(ph) != 0 || xsys_dyld_image_count() != img_before) return 0x86;

	uint32_t bi_pkts = 0u;
	if (run_skyflow_suite473(&bi_pkts) != 0 || bi_pkts != 2u) return 0x87;
	if (run_bsd20_suite473() != 0) return 0x88;
	int mrc473 = run_mig12_suite473(tk, hs, rp);
	if (mrc473 != 0) return 0xa0 - mrc473;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(252u, 272u, 0x07ffu, &fb_hash) != 0 || fb_hash == 0u) return 0x8a;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u, 8u, 0x4730cafeu, 0u, &gport) != 0 || gport == 0u) return 0x90;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t sp_name, sp_pad1; uint16_t sp_pad2; uint8_t sp_disp, sp_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size; uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} rpc_rx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size; uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rpc_tx;
	struct {
		uint32_t bits, size, remote, local, voucher; int32_t id;
		uint8_t tr[64];
	} ack_rx;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4731;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)xsys_getpid();
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4732 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "SKYFLOW_473", 11u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv473 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "bi_pkts";   kvs[0].vtype = 1u; kvs[0].u64_val = (uint64_t)bi_pkts;
	kvs[1].key = "mockfs_pg"; kvs[1].vtype = 1u; kvs[1].u64_val = (g_sfs473.f_blocks - g_sfs473.f_bfree);
	kvs[2].key = "new_sys";   kvs[2].vtype = 1u; kvs[2].u64_val = 20ull;
	kvs[3].key = "status";    kvs[3].vtype = 2u; kvs[3].ptr_val = "SF473"; kvs[3].ptr_len = 5u;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor473;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4733;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4734) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, hs);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x96;
}
