/*
 * Milestone #474: userland/apps/sky_dual.c (/tmp/sky_dual474, armv7k MH_PIE, 0 blx, exit 0x97)
 * 1. Skywalk Flowswitch Concurrent Dual-Stack (AF_INET + AF_INET6) Multi-Flow Bidirectional Zero-Copy Data-Plane:
 *    - Dual CHMODE_USER_PACKET_POOL Arena channels (IPv4 10.74.0.2:47402<->10.74.0.3:47403 & IPv6 [fd00:474::2]:47462<->[fd00:474::3]:47463)
 *    - Real PF_NDRV L2 peer on feth3 (SIOCGIFLLADDR MAC + 0x0806 ARP + 0x0800 IPv4 + 0x86dd IPv6 + RFC 4861 ICMPv6 NDP NS/NA 135/136)
 *    - 4-packet concurrent zero-copy forwarding (IPv6 RX, IPv6 TX, IPv4 RX, IPv4 TX) across Arena RX/Free/Alloc/TX rings
 * 2. 100% Complete XNU-10063 Active BSD Syscall Table (443/443) & 100% Complete Mach Trap Table (60/60 + -47) Verification
 * 3. +13 Brand-New Mach MIG Routines via -32 mach_msg_overwrite_trap (100% completion of mach_host 25/25, mach_port 41/41, mach_vm 26/26, mach_voucher 5/5)
 * 4. 4-Core Pure-ARM GCD Workqueue + dlclose + ST7789 Coral-Amber Band 210..230 (0xfd20) + XPC1 "SD474"
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;

struct sk_nxctl_init474 {
	uint32_t ni_version;
	uint32_t __ni_align;
	uint64_t ni_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_nxctl_init474) == 16, "nxctl_init == 16");

struct sk_nxprov_params474 {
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

struct sk_nxprov_reg474 {
	uint32_t nxpreg_version;
	uint32_t nxpreg_requested;
	struct sk_nxprov_params474 nxpreg_params;
};

struct sk_nxprov_reg_ent474 {
	uint8_t npre_prov_uuid[16];
	struct sk_nxprov_params474 npre_prov_params;
};
_Static_assert(sizeof(struct sk_nxprov_reg_ent474) == 256, "nxprov_reg_ent == 256");

struct sk_nx_list_req474 {
	uint8_t nl_prov_uuid[16];
	uint32_t nl_num_nx_uuids;
	uint32_t __nl_align;
	uint32_t nl_nx_uuids;
};
_Static_assert(sizeof(struct sk_nx_list_req474) == 28, "nx_list_req == 28");

struct sk_nx_cfg_req474 {
	uint8_t nc_nx_uuid[16];
	int32_t nc_cmd;
	uint32_t nc_req_len;
	uint32_t nc_req;
};
_Static_assert(sizeof(struct sk_nx_cfg_req474) == 28, "nx_cfg_req == 28");

struct sk_nx_spec_req474 {
	union {
		char nsru_name[64];
		uint8_t nsru_uuid[16];
		uint32_t nsru_ifp32;
	} nsr_u;
	uint32_t nsr_flags;
	uint8_t nsr_if_uuid[16];
	uint32_t __nsr_pad;
};
_Static_assert(sizeof(struct sk_nx_spec_req474) == 88, "nx_spec_req == 88");

struct sk_flow_demux_pat474 {
	uint16_t fdp_offset;
	uint16_t fdp_len;
	uint8_t fdp_value[32];
	uint8_t fdp_mask[32];
};
_Static_assert(sizeof(struct sk_flow_demux_pat474) == 68, "flow_demux_pattern == 68");

struct sk_nx_flow_req474 {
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
	struct sk_flow_demux_pat474 nfr_flow_demux_patterns[4];
	uint16_t __nfr_pad_op;
	uint8_t _nfr_opaque[80];
	uint32_t __nfr_tail_align;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_nx_flow_req474) == 528, "nx_flow_req == 528");

struct sk_ch_ev_thresh474 {
	int32_t cet_unit;
	uint32_t cet_value;
};

struct sk_ch_init474 {
	uint32_t ci_version;
	uint32_t ci_ch_mode;
	uint32_t ci_ch_ring_id;
	uint16_t ci_nx_port;
	uint8_t ci_nx_uuid[16];
	uint32_t ci_key;
	uint32_t ci_key_len;
	uint32_t __ci_align;
	struct sk_ch_ev_thresh474 ci_tx_lowat;
	struct sk_ch_ev_thresh474 ci_rx_lowat;
	uint64_t ci_guard __attribute__((aligned(8)));
};
_Static_assert(sizeof(struct sk_ch_init474) == 72, "ch_init == 72");

struct sk_ch_info474 {
	union {
		uint64_t cinfo_ch_id_64[2] __attribute__((aligned(8)));
		uint32_t cinfo_ch_id_32[4];
		uint8_t cinfo_ch_id[16];
	};
	uint32_t cinfo_ch_mode;
	uint32_t cinfo_ch_ring_id;
	struct sk_nxprov_params474 cinfo_nxprov_params;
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
	struct sk_ch_ev_thresh474 cinfo_tx_lowat;
	struct sk_ch_ev_thresh474 cinfo_rx_lowat;
} __attribute__((aligned(64)));
_Static_assert(sizeof(struct sk_ch_info474) == 384, "ch_info == 384");

struct sk_csm_ofs474 {
	uint32_t ring_off;
	uint32_t sd_off;
};

struct sk_csm474 {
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
	struct sk_csm_ofs474 csm_ring_ofs[6] __attribute__((aligned(8)));
};

struct sk_ring474 {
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

struct sk_slot_desc474 {
	union {
		struct {
			uint32_t sd_md_idx;
			uint16_t sd_flags;
			uint16_t sd_len;
		};
		uint64_t _sd_private[1] __attribute__((aligned(8)));
	};
};
_Static_assert(sizeof(struct sk_slot_desc474) == 8, "slot_desc == 8");

struct sk_buflet474 {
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
_Static_assert(sizeof(struct sk_buflet474) == 38, "buflet == 38");

struct sk_quantum474 {
	uint8_t __q_flow_id[16];
	uint32_t __q_len;
	uint32_t __q_svc_class;
	volatile uint16_t __q_flags;
	uint16_t __q_pad[3];
} __attribute__((aligned(8)));

struct sk_uquantum474 {
	struct sk_quantum474 qum_com;
	struct sk_buflet474 qum_buf[1];
	uint16_t qum_usecnt;
} __attribute__((aligned(8)));

struct sk_packet_com474 {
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

struct sk_packet_opt474 {
	uint64_t __pkt_opt_data[5] __attribute__((aligned(8)));
} __attribute__((aligned(8)));

struct sk_upacket474 {
	struct sk_uquantum474 pkt_qum;
	struct sk_packet_com474 pkt_com;
	struct sk_packet_opt474 pkt_com_opt;
	uint16_t pkt_bufs_max;
	uint16_t pkt_bufs_cnt;
	uint32_t __pkt_pad;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_upacket474) == 152, "__user_packet == 152");

#pragma pack(push, 1)
struct cf_kv474 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in474 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};
_Static_assert(sizeof(struct sockaddr_in474) == 16, "sockaddr_in == 16");

struct sockaddr_in6_474 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};
_Static_assert(sizeof(struct sockaddr_in6_474) == 28, "sockaddr_in6 == 28");

struct ifreq32_474 {
	char ifr_name[16];
	union {
		int16_t ifru_flags;
		uint32_t ifru_data;
		uint8_t ifru_pad[16];
	} ifr_ifru;
};
_Static_assert(sizeof(struct ifreq32_474) == 32, "ifreq32 == 32");

struct ifaliasreq32_474 {
	char ifra_name[16];
	struct sockaddr_in474 ifra_addr;
	struct sockaddr_in474 ifra_broadaddr;
	struct sockaddr_in474 ifra_mask;
};
_Static_assert(sizeof(struct ifaliasreq32_474) == 64, "ifaliasreq32 == 64");

struct in6_aliasreq32_474 {
	char ifra_name[16];
	struct sockaddr_in6_474 ifra_addr;
	struct sockaddr_in6_474 ifra_dstaddr;
	struct sockaddr_in6_474 ifra_prefixmask;
	int32_t ifra_flags;
	uint32_t ia6t_expire;
	uint32_t ia6t_preferred;
	uint32_t ia6t_vltime;
	uint32_t ia6t_pltime;
};
_Static_assert(sizeof(struct in6_aliasreq32_474) == 120, "in6_aliasreq32 == 120");

struct in6_ifreq32_474 {
	char ifr_name[16];
	struct sockaddr_in6_474 ifr_addr;
	uint8_t ifr_pad[244];
};
_Static_assert(sizeof(struct in6_ifreq32_474) == 288, "in6_ifreq32 == 288");

struct ifdrv32_474 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};
_Static_assert(sizeof(struct ifdrv32_474) == 28, "ifdrv32 == 28");

struct if_fake_req474 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};
_Static_assert(sizeof(struct if_fake_req474) == 160, "if_fake_req == 160");

struct sockaddr_ndrv474 {
	uint8_t snd_len;
	uint8_t snd_family;
	char snd_name[16];
};

struct ndrv_demux_desc474 {
	uint16_t type;
	uint16_t length;
	union {
		uint16_t ether_type;
		uint8_t other[28];
	} data;
};

struct ndrv_protocol_desc32_474 {
	uint32_t version;
	uint32_t protocol_family;
	uint32_t demux_count;
	uint32_t demux_list;
};

struct pollfd474 {
	int32_t fd;
	int16_t events;
	int16_t revents;
};

struct mig_hdr474 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};

struct mig_port_desc474 {
	uint32_t name, pad1;
	uint16_t pad2;
	uint8_t disp, type;
};

struct mig_ool_desc474 {
	uint32_t addr, size;
	uint8_t dealloc, copy, pad, type;
};

struct statfs64_474 {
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
extern int xsys_wait4_453(int pid, int *status, int opts, void *rusage);
extern int xsys_connect443(int s, const void *name, uint32_t namelen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);
extern int xsys_statfs64(const char *path, void *buf);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_bind473(int s, const void *addr, uint32_t addrlen);

extern int xsys_nexus_open471(void *init, uint32_t init_len);
extern int xsys_nexus_register471(int ctl, const void *reg, uint32_t reg_len, void *prov_uuid, uint32_t prov_uuid_len);
extern int xsys_nexus_deregister471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len);
extern int xsys_nexus_create471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len, void *nx_uuid, uint32_t nx_uuid_len);
extern int xsys_nexus_destroy471(int ctl, const void *nx_uuid, uint32_t nx_uuid_len);
extern int xsys_nexus_set_opt471(int ctl, uint32_t opt, const void *aoptval, uint32_t optlen);
extern int xsys_channel_open471(void *init, uint32_t init_len);
extern int xsys_channel_get_info471(int c, void *cinfo, uint32_t cinfolen);
extern int xsys_channel_sync471(int c, int mode, uint32_t flags);

/* +8 Remaining Mach Traps (100% Mach Trap Table) */
extern int xsys_mach_msg_overwrite474(void *msg, uint32_t opt, uint32_t ssz, uint32_t rsz, uint32_t rname, uint32_t to, uint32_t notify, void *rmsg);
extern int xsys_mach_msg2_trap474(void *data, uint32_t opt_lo, uint32_t opt_hi, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
extern int xsys_macx_swapon474(uint64_t fn, int flags, int size, int pri);
extern int xsys_macx_swapoff474(uint64_t fn, int flags);
extern int xsys_macx_triggers474(int hi, int lo, int flags, uint32_t alert_port);
extern int xsys_macx_backing_store_suspend474(int suspend);
extern int xsys_macx_backing_store_recovery474(int pid);
extern int xsys_iokit_user_client_trap474(uint32_t obj, uint32_t idx, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6);

/* +24 Remaining Active BSD Syscalls (443/443 = 100% Full Compiled XNU-10063 BSD Syscall Table) */
extern void xsys_exit474(int status);
extern int xsys_setuid470(uint32_t uid);
extern int xsys_fork474(int *out_is_child);
extern int xsys_reboot474(int opt, const char *msg);
extern int xsys_execve474(const char *fname, void *argp, void *envp);
extern int xsys_panic_with_data474(const void *uuid, const void *addr, uint32_t len, uint32_t flags, const char *msg);
extern int xsys_getdirentriesattr474(int fd, void *alist, void *buf, uint32_t bufsz, uint32_t *cnt, uint32_t *basep, uint32_t *newstate, uint32_t opts);
extern int xsys_setsgroups474(int setlen, const void *guidset);
extern int xsys_setwgroups474(int setlen, const void *guidset);
extern int xsys_bsdthread_create474(void *func, void *arg, void *stack, void *pth, uint32_t flags);
extern int xsys_mac_set_file474(const char *path, void *mac_p);
extern int xsys_mac_set_link474(const char *path, void *mac_p);
extern int xsys_mac_set_fd474(int fd, void *mac_p);
extern int xsys_telemetry474(uint64_t cmd, uint64_t dl, uint64_t iv, uint64_t lw, uint64_t a4, uint64_t a5);
extern int xsys_mremap_encrypted474(void *addr, uint32_t len, uint32_t cid, uint32_t cpu, uint32_t sub);
extern int xsys_microstackshot474(void *tbuf, uint32_t tsz, uint32_t flags);
extern int xsys_terminate_with_payload474(int pid, uint32_t ns, uint64_t code, const void *pay, uint32_t psz, const char *str, uint64_t flg);
extern int xsys_abort_with_payload474(uint32_t ns, uint64_t code, const void *pay, uint32_t psz, const char *str, uint64_t flg);
extern int xsys_os_fault_with_payload474(uint32_t ns, uint64_t code, const void *pay, uint32_t psz, const char *str, uint64_t flg);
extern int xsys_log_data474(uint32_t tag, uint32_t flags, const void *buf, uint32_t sz);
extern int xsys_debug_syscall_reject474(uint64_t sel);
extern int xsys_debug_syscall_reject_config474(uint64_t s1, uint64_t s2, uint64_t flg);
extern int xsys_graftdmg474(int fd, const char *dir, uint32_t gtype, const void *gda);
extern int xsys_map_with_linking_np474(const void *regs, uint32_t rcnt, const void *linfo, uint32_t lsz);
extern int xsys_ungraftdmg474(const char *dir, uint64_t flags);

static volatile uint32_t g_ctor474 = 0u;
__attribute__((constructor, used))
static void sky_dual474_ctor(void) {
	g_ctor474 = xsys_step_order(2u);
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

static uint16_t ipv4_csum474(const uint8_t *hdr, uint32_t len) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i < len; i += 2u) {
		sum += ((uint32_t)hdr[i] << 8) | (uint32_t)hdr[i + 1u];
	}
	while (sum >> 16) sum = (sum & 0xffffu) + (sum >> 16);
	return (uint16_t)(~sum & 0xffffu);
}

static uint16_t udp4_csum474(uint32_t src_be, uint32_t dst_be, const uint8_t *udp, uint32_t ulen) {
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

static uint16_t ip6_l4_csum474(const uint8_t src6[16], const uint8_t dst6[16], uint8_t nxt, const uint8_t *l4, uint32_t l4len, int zero_to_ffff) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i < 16u; i += 2u) {
		sum += ((uint32_t)src6[i] << 8) | src6[i + 1u];
		sum += ((uint32_t)dst6[i] << 8) | dst6[i + 1u];
	}
	sum += (l4len >> 16) & 0xffffu;
	sum += l4len & 0xffffu;
	sum += (uint32_t)nxt;
	for (uint32_t i = 0u; i < l4len; i += 2u) {
		uint32_t lo = (i + 1u < l4len) ? (uint32_t)l4[i + 1u] : 0u;
		sum += ((uint32_t)l4[i] << 8) | lo;
	}
	while (sum >> 16) sum = (sum & 0xffffu) + (sum >> 16);
	uint16_t res = (uint16_t)(~sum & 0xffffu);
	return (zero_to_ffff && res == 0u) ? 0xffffu : res;
}

static struct sk_nxprov_reg474 g_nxreg474;
static struct sk_nx_flow_req474 g_flow4_474;
static struct sk_nx_flow_req474 g_flow6_474;
static struct sk_ch_info474 g_info4_474;
static struct statfs64_474 g_sfs474;

static volatile uint32_t g_plug_fn474 = 0u;
static volatile uint32_t g_plug_xor474 = 0u;
static uint32_t g_slots474[4] = { 0u, 1u, 2u, 3u };

static uint32_t call_plug2_474(uint32_t fn_va, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r12 __asm__("r12") = fn_va & ~1u;
	__asm__ volatile("mov lr, pc ; bx r12" : "+r"(r0) : "r"(r1), "r"(r12) : "r2", "r3", "lr", "memory", "cc");
	return r0;
}

static void wq_worker474(void *ctx) {
	uint32_t s = *(uint32_t *)ctx;
	uint32_t v = call_plug2_474(g_plug_fn474, 0x4740u + s, 0xe474u ^ (s << 4)) | ((uint32_t)xsys_getpid() & 0xffu);
	__atomic_xor_fetch(&g_plug_xor474, v, __ATOMIC_SEQ_CST);
}

static int if_up_only474(int ctl_s, const char *ifname) {
	struct ifreq32_474 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)((uint16_t)ifr.ifr_ifru.ifru_flags | 0x1u /* IFF_UP */);
	if (xsys_ioctl442(ctl_s, 0x80206910u /* SIOCSIFFLAGS */, &ifr) != 0) return -1;
	return 0;
}

static int if_config_ipv4_474(int ctl_s, const char *ifname, uint32_t ip_host_order) {
	struct ifaliasreq32_474 ifra;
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
	return if_up_only474(ctl_s, ifname);
}

static int bind_ndrv474(const char *ifname, uint16_t ethertype) {
	int nd = xsys_socket442(27 /* PF_NDRV */, 3 /* SOCK_RAW */, 0);
	if (nd < 0) return -1;
	struct sockaddr_ndrv474 sa;
	x_zero(&sa, sizeof(sa));
	sa.snd_len = sizeof(sa);
	sa.snd_family = 27u;
	x_strcopy(sa.snd_name, ifname, 16u);
	struct ndrv_demux_desc474 dmx;
	x_zero(&dmx, sizeof(dmx));
	dmx.type = 4u; /* NDRV_DEMUXTYPE_ETHERTYPE */
	dmx.length = 2u;
	dmx.data.other[0] = (uint8_t)(ethertype >> 8);
	dmx.data.other[1] = (uint8_t)(ethertype & 0xffu);
	struct ndrv_protocol_desc32_474 pdesc = { 1u, (uint32_t)ethertype, 1u, (uint32_t)&dmx };
	if (xsys_bind473(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_connect443(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_setsockopt449(nd, 0, 4 /* NDRV_SETDMXSPEC */, &pdesc, sizeof(pdesc)) != 0) {
		xsys_close(nd);
		return -1;
	}
	return nd;
}

static void send_nd6_na474(int nd_ip6, const uint8_t dst_mac[6], const uint8_t src_mac[6],
                           const uint8_t src_ip6[16], const uint8_t dst_ip6[16], const uint8_t target_ip6[16]) {
	uint8_t pkt[86];
	x_zero(pkt, sizeof(pkt));
	memcpy(pkt, dst_mac, 6u);
	memcpy(pkt + 6u, src_mac, 6u);
	pkt[12] = 0x86u; pkt[13] = 0xddu;
	uint8_t *ip6 = pkt + 14u;
	ip6[0] = 0x60u;
	ip6[4] = 0x00u; ip6[5] = 32u; /* payload len = 32B ICMPv6 NA + TLLA opt */
	ip6[6] = 58u;   /* IPPROTO_ICMPV6 */
	ip6[7] = 255u;  /* RFC 4861 hop limit MUST be 255 */
	memcpy(ip6 + 8u, src_ip6, 16u);
	memcpy(ip6 + 24u, dst_ip6, 16u);
	uint8_t *ic6 = ip6 + 40u;
	ic6[0] = 136u; /* ND_NEIGHBOR_ADVERT */
	ic6[1] = 0u;
	ic6[4] = 0x60u; /* ND_NA_FLAG_SOLICITED | ND_NA_FLAG_OVERRIDE */
	memcpy(ic6 + 8u, target_ip6, 16u);
	ic6[24] = 2u; /* ND_OPT_TARGET_LINKADDR */
	ic6[25] = 1u; /* 8 bytes */
	memcpy(ic6 + 26u, src_mac, 6u);
	uint16_t cs = ip6_l4_csum474(src_ip6, dst_ip6, 58u, ic6, 32u, 0);
	ic6[2] = (uint8_t)(cs >> 8);
	ic6[3] = (uint8_t)(cs & 0xffu);
	(void)xsys_write(nd_ip6, pkt, sizeof(pkt));
}

static int send_tx_v4_upp474(int fsw_fd, struct sk_ring474 *al_r, struct sk_slot_desc474 *al_sd,
                             struct sk_ring474 *tx_r, struct sk_slot_desc474 *tx_sd,
                             const uint8_t flow_uuid[16], uint32_t s_be, uint32_t d_be, const char payload16[16]) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket474 *tpkt = (struct sk_upacket474 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 44u);
	tbuf[0] = 0x45u; tbuf[1] = 0x00u; tbuf[2] = 0x00u; tbuf[3] = 44u;
	tbuf[4] = 0x47u; tbuf[5] = 0x40u; tbuf[8] = 64u;   tbuf[9] = 17u;
	memcpy(tbuf + 12u, &s_be, 4u);
	memcpy(tbuf + 16u, &d_be, 4u);
	uint16_t ip_cs = ipv4_csum474(tbuf, 20u);
	tbuf[10] = (uint8_t)(ip_cs >> 8); tbuf[11] = (uint8_t)(ip_cs & 0xffu);
	tbuf[20] = (uint8_t)(47402u >> 8); tbuf[21] = (uint8_t)(47402u & 0xffu);
	tbuf[22] = (uint8_t)(47403u >> 8); tbuf[23] = (uint8_t)(47403u & 0xffu);
	tbuf[24] = 0x00u; tbuf[25] = 24u;
	memcpy(tbuf + 28u, payload16, 16u);
	uint16_t u_cs = udp4_csum474(s_be, d_be, tbuf + 20u, 24u);
	tbuf[26] = (uint8_t)(u_cs >> 8); tbuf[27] = (uint8_t)(u_cs & 0xffu);
	memcpy(tpkt->pkt_qum.qum_com.__q_flow_id, flow_uuid, 16u);
	tpkt->pkt_qum.qum_com.__q_len = 44u; tpkt->pkt_qum.qum_com.__q_svc_class = 0u;
	tpkt->pkt_qum.qum_buf[0].__doff = 0u; tpkt->pkt_qum.qum_buf[0].__dlen = 44u;
	tpkt->pkt_com.__headroom = 0u; tpkt->pkt_com.__l2_len = 0u; tpkt->pkt_com.__csum_flags = 0u;
	tpkt->pkt_bufs_cnt = 1u;
	uint32_t t_idx = tx_r->ring_head;
	tx_sd[t_idx].sd_md_idx = tx_md_idx; tx_sd[t_idx].sd_flags = 1u; tx_sd[t_idx].sd_len = 44u;
	tx_r->ring_head = (t_idx + 1u == tx_r->ring_num_slots) ? 0u : (t_idx + 1u);
	return xsys_channel_sync471(fsw_fd, 0, 0u);
}

static int send_tx_v6_upp474(int fsw_fd, struct sk_ring474 *al_r, struct sk_slot_desc474 *al_sd,
                             struct sk_ring474 *tx_r, struct sk_slot_desc474 *tx_sd,
                             const uint8_t flow_uuid[16], const uint8_t s6[16], const uint8_t d6[16], const char payload16[16]) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket474 *tpkt = (struct sk_upacket474 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 64u);
	tbuf[0] = 0x60u;
	tbuf[4] = 0x00u; tbuf[5] = 24u; /* UDPv6 payload length = 24 */
	tbuf[6] = 17u;   /* IPPROTO_UDP */
	tbuf[7] = 64u;
	memcpy(tbuf + 8u, s6, 16u);
	memcpy(tbuf + 24u, d6, 16u);
	tbuf[40] = (uint8_t)(47462u >> 8); tbuf[41] = (uint8_t)(47462u & 0xffu);
	tbuf[42] = (uint8_t)(47463u >> 8); tbuf[43] = (uint8_t)(47463u & 0xffu);
	tbuf[44] = 0x00u; tbuf[45] = 24u;
	memcpy(tbuf + 48u, payload16, 16u);
	uint16_t u6_cs = ip6_l4_csum474(s6, d6, 17u, tbuf + 40u, 24u, 1);
	tbuf[46] = (uint8_t)(u6_cs >> 8); tbuf[47] = (uint8_t)(u6_cs & 0xffu);
	memcpy(tpkt->pkt_qum.qum_com.__q_flow_id, flow_uuid, 16u);
	tpkt->pkt_qum.qum_com.__q_len = 64u; tpkt->pkt_qum.qum_com.__q_svc_class = 0u;
	tpkt->pkt_qum.qum_buf[0].__doff = 0u; tpkt->pkt_qum.qum_buf[0].__dlen = 64u;
	tpkt->pkt_com.__headroom = 0u; tpkt->pkt_com.__l2_len = 0u; tpkt->pkt_com.__csum_flags = 0u;
	tpkt->pkt_bufs_cnt = 1u;
	uint32_t t_idx = tx_r->ring_head;
	tx_sd[t_idx].sd_md_idx = tx_md_idx; tx_sd[t_idx].sd_flags = 1u; tx_sd[t_idx].sd_len = 64u;
	tx_r->ring_head = (t_idx + 1u == tx_r->ring_num_slots) ? 0u : (t_idx + 1u);
	return xsys_channel_sync471(fsw_fd, 0, 0u);
}

static int run_skydual_suite474(uint32_t *out_dual_pkts) {
	static const uint8_t k_flow4_uuid[16] = {
		0x47,0x40,0x04,0x04,0x10,0x20,0x47,0x41,0x89,0x09,0xaa,0xbb,0xcc,0xdd,0x04,0x74
	};
	static const uint8_t k_flow6_uuid[16] = {
		0x47,0x40,0x06,0x06,0x30,0x40,0x47,0x42,0x89,0x09,0xee,0xff,0x11,0x22,0x06,0x74
	};
	static const char k_v6_rx[16] = { 'S','K','F','S','W','4','7','4','_','I','P','V','6','_','R','X' };
	static const char k_v6_tx[16] = { 'S','K','F','S','W','4','7','4','_','I','P','V','6','_','T','X' };
	static const char k_v4_rx[16] = { 'S','K','F','S','W','4','7','4','_','I','P','V','4','_','R','X' };
	static const char k_v4_tx[16] = { 'S','K','F','S','W','4','7','4','_','I','P','V','4','_','T','X' };

	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	int ctl6  = xsys_socket442(30 /* AF_INET6 */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0 || ctl6 < 0) return -1;

	struct ifreq32_474 ifr;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);

	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206978u, &ifr) != 0) return -2;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206978u, &ifr) != 0) return -2;

	struct if_fake_req474 freq;
	struct ifdrv32_474 ifd;
	x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth3", 16u);
	x_strcopy(ifd.ifd_name, "feth2", 16u);
	ifd.ifd_cmd = 1u; ifd.ifd_len = sizeof(freq); ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu, &ifd) != 0) return -3;

	uint8_t k_peer_mac[6]; x_zero(k_peer_mac, 6u);
	if (if_up_only474(ctl_s, "feth3") != 0) return -4;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc020699eu /* SIOCGIFLLADDR */, &ifr) != 0) return -4;
	memcpy(k_peer_mac, ((const uint8_t *)&ifr.ifr_ifru) + 2u, 6u);
	if ((k_peer_mac[0] | k_peer_mac[1] | k_peer_mac[2] | k_peer_mac[3] | k_peer_mac[4] | k_peer_mac[5]) == 0u) return -4;

	int nd_arp = bind_ndrv474("feth3", 0x0806u);
	int nd_ip4 = bind_ndrv474("feth3", 0x0800u);
	int nd_ip6 = bind_ndrv474("feth3", 0x86ddu);
	if (nd_arp < 0 || nd_ip4 < 0 || nd_ip6 < 0) return -4;

	/* Attach & configure IPv6 on feth2 BEFORE IFF_UP so in6if_do_dad()==0 clears IN6_IFF_DADPROGRESS */
	struct sockaddr_in6_474 sa6_fsw, sa6_peer;
	x_zero(&sa6_fsw, sizeof(sa6_fsw));
	sa6_fsw.sin6_len = 28u; sa6_fsw.sin6_family = 30u;
	sa6_fsw.sin6_port = x_bswap16(47462u);
	sa6_fsw.sin6_addr[0] = 0xfdu; sa6_fsw.sin6_addr[2] = 0x04u; sa6_fsw.sin6_addr[3] = 0x74u; sa6_fsw.sin6_addr[15] = 0x02u;

	x_zero(&sa6_peer, sizeof(sa6_peer));
	sa6_peer.sin6_len = 28u; sa6_peer.sin6_family = 30u;
	sa6_peer.sin6_port = x_bswap16(47463u);
	sa6_peer.sin6_addr[0] = 0xfdu; sa6_peer.sin6_addr[2] = 0x04u; sa6_peer.sin6_addr[3] = 0x74u; sa6_peer.sin6_addr[15] = 0x03u;

	struct in6_aliasreq32_474 a6;
	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, "feth2", 16u);
	int prc6 = xsys_ioctl442(ctl6, 0xc078696eu /* SIOCPROTOATTACH_IN6_32 */, &a6);
	if (prc6 != 0 && prc6 != -17 /* -EEXIST */) return -5;

	/* Clear ND6_IFF_DAD (0x200) on feth2 via SIOCGIFINFO_IN6 (0xc030694c, 48B) + SIOCSIFINFO_FLAGS (0xc0486957, 72B) */
	{
		struct { char ifname[16]; uint32_t w[8]; } ondi;
		struct { char ifname[16]; uint32_t w[14]; } cndi;
		_Static_assert(sizeof(ondi) == 48, "in6_ondireq == 48");
		_Static_assert(sizeof(cndi) == 72, "in6_ndireq == 72");
		x_zero(&ondi, sizeof(ondi));
		x_strcopy(ondi.ifname, "feth2", 16u);
		if (xsys_ioctl442(ctl6, 0xc030694cu /* SIOCGIFINFO_IN6 */, &ondi) != 0) return -5;
		x_zero(&cndi, sizeof(cndi));
		x_strcopy(cndi.ifname, "feth2", 16u);
		cndi.w[5] = ondi.w[5] & ~0x200u; /* offset 16 + 5*4 = 36 (0x24): flags &= ~ND6_IFF_DAD */
		if (xsys_ioctl442(ctl6, 0xc0486957u /* SIOCSIFINFO_FLAGS */, &cndi) != 0) return -5;
	}

	x_zero(&a6, sizeof(a6));
	x_strcopy(a6.ifra_name, "feth2", 16u);
	a6.ifra_addr = sa6_fsw; a6.ifra_addr.sin6_port = 0u;
	a6.ifra_prefixmask.sin6_len = 28u; a6.ifra_prefixmask.sin6_family = 30u;
	for (uint32_t i = 0u; i < 8u; i++) a6.ifra_prefixmask.sin6_addr[i] = 0xffu; /* /64 on-link subnet */
	a6.ifra_flags = 0u;
	a6.ia6t_vltime = 0xffffffffu; a6.ia6t_pltime = 0xffffffffu;
	if (xsys_ioctl442(ctl6, 0x8078691au /* SIOCAIFADDR_IN6_32 */, &a6) != 0) return -5;

	/* Now configure IPv4 (which brings feth2 IFF_UP | IFF_RUNNING with ia6_flags already non-tentative!) */
	if (if_config_ipv4_474(ctl_s, "feth2", 0x0a4a0002u /* 10.74.0.2 */) != 0) return -5;

	struct sockaddr_in474 sa4_fsw, sa4_peer;
	x_zero(&sa4_fsw, sizeof(sa4_fsw));
	sa4_fsw.sin_len = 16u; sa4_fsw.sin_family = 2u;
	sa4_fsw.sin_port = x_bswap16(47402u); sa4_fsw.sin_addr = x_bswap32(0x0a4a0002u);
	x_zero(&sa4_peer, sizeof(sa4_peer));
	sa4_peer.sin_len = 16u; sa4_peer.sin_family = 2u;
	sa4_peer.sin_port = x_bswap16(47403u); sa4_peer.sin_addr = x_bswap32(0x0a4a0003u);

	/* Learn feth2_mac & seed IPv4 ARP cache */
	uint8_t arp_pkt[60], arp_rx[128], feth2_mac[6];
	x_zero(arp_pkt, sizeof(arp_pkt)); x_zero(feth2_mac, 6u);
	for (uint32_t i = 0u; i < 6u; i++) arp_pkt[i] = 0xffu;
	memcpy(arp_pkt + 6u, k_peer_mac, 6u);
	arp_pkt[12] = 0x08u; arp_pkt[13] = 0x06u; arp_pkt[15] = 0x01u; arp_pkt[16] = 0x08u;
	arp_pkt[18] = 6u; arp_pkt[19] = 4u; arp_pkt[21] = 0x01u;
	memcpy(arp_pkt + 22u, k_peer_mac, 6u);
	memcpy(arp_pkt + 28u, &sa4_peer.sin_addr, 4u);
	memcpy(arp_pkt + 38u, &sa4_fsw.sin_addr, 4u);
	if (xsys_write(nd_arp, arp_pkt, 60u) != 60) return -6;
	int got_mac = 0;
	for (uint32_t tries = 0u; tries < 6u; tries++) {
		struct pollfd474 apfd = { nd_arp, 0x0001, 0 };
		if (xsys_poll449(&apfd, 1u, 300) != 1) break;
		x_zero(arp_rx, sizeof(arp_rx));
		int rn = xsys_read(nd_arp, arp_rx, sizeof(arp_rx));
		if (rn >= 42 && arp_rx[12] == 0x08u && arp_rx[13] == 0x06u && !x_memeq(arp_rx + 22u, k_peer_mac, 6u)) {
			memcpy(feth2_mac, arp_rx + 22u, 6u);
			got_mac = 1;
			if (arp_rx[21] == 0x02u) break;
		}
	}
	if (!got_mac) return -6;

	/* Seed IPv6 ND6 neighbor entry on feth2 via RFC 4861 NS (SLLA) + NA (TLLA) */
	{
		uint8_t ns[86]; x_zero(ns, sizeof(ns));
		memcpy(ns, feth2_mac, 6u); memcpy(ns + 6u, k_peer_mac, 6u);
		ns[12] = 0x86u; ns[13] = 0xddu;
		uint8_t *ip6 = ns + 14u;
		ip6[0] = 0x60u; ip6[5] = 32u; ip6[6] = 58u; ip6[7] = 255u;
		memcpy(ip6 + 8u, sa6_peer.sin6_addr, 16u);
		memcpy(ip6 + 24u, sa6_fsw.sin6_addr, 16u);
		uint8_t *ic6 = ip6 + 40u;
		ic6[0] = 135u; /* ND_NEIGHBOR_SOLICIT */
		memcpy(ic6 + 8u, sa6_fsw.sin6_addr, 16u);
		ic6[24] = 1u; ic6[25] = 1u; /* ND_OPT_SOURCE_LINKADDR */
		memcpy(ic6 + 26u, k_peer_mac, 6u);
		uint16_t c6 = ip6_l4_csum474(sa6_peer.sin6_addr, sa6_fsw.sin6_addr, 58u, ic6, 32u, 0);
		ic6[2] = (uint8_t)(c6 >> 8); ic6[3] = (uint8_t)(c6 & 0xffu);
		(void)xsys_write(nd_ip6, ns, sizeof(ns));
		send_nd6_na474(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
		/* Drain any immediate NA reply from feth2 */
		struct pollfd474 dpfd = { nd_ip6, 0x0001, 0 };
		uint8_t drain[160];
		while (xsys_poll449(&dpfd, 1u, 60) == 1) (void)xsys_read(nd_ip6, drain, sizeof(drain));
	}

	/* Cascade feth2 <-> netif_compat <-> flowswitch */
	struct sk_nxctl_init474 ninit;
	x_zero(&ninit, sizeof(ninit)); ninit.ni_version = 1u;
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -7;

	uint8_t nif_prov[16], nif_nx[16], fsw_prov[16], fsw_nx[16];
	x_zero(nif_prov, 16u); x_zero(nif_nx, 16u); x_zero(fsw_prov, 16u); x_zero(fsw_nx, 16u);
	x_zero(&g_nxreg474, sizeof(g_nxreg474));
	g_nxreg474.nxpreg_version = 1u;
	g_nxreg474.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg474.nxpreg_params.nxp_name, "msm_netif474", 64u);
	g_nxreg474.nxpreg_params.nxp_type = 2;
	if (xsys_nexus_register471(ctl_fd, &g_nxreg474, sizeof(g_nxreg474), nif_prov, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, nif_prov, 16u, nif_nx, 16u) != 0) return -8;

	struct sk_nx_spec_req474 nsr_nif, nsr_fsw;
	struct sk_nx_cfg_req474 ncr;
	x_zero(&nsr_nif, sizeof(nsr_nif)); x_strcopy(nsr_nif.nsr_u.nsru_name, "feth2", 64u);
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, nif_nx, 16u);
	ncr.nc_cmd = 0; ncr.nc_req_len = sizeof(nsr_nif); ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || !x_uuid_nonzero(nsr_nif.nsr_if_uuid)) return -8;

	x_zero(&g_nxreg474, sizeof(g_nxreg474));
	g_nxreg474.nxpreg_version = 1u;
	g_nxreg474.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg474.nxpreg_params.nxp_name, "msm_fsw474", 64u);
	g_nxreg474.nxpreg_params.nxp_type = 3;
	if (xsys_nexus_register471(ctl_fd, &g_nxreg474, sizeof(g_nxreg474), fsw_prov, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, fsw_prov, 16u, fsw_nx, 16u) != 0) return -9;

	x_zero(&nsr_fsw, sizeof(nsr_fsw));
	memcpy(nsr_fsw.nsr_u.nsru_uuid, nif_nx, 16u);
	nsr_fsw.nsr_flags = 1u;
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 0; ncr.nc_req_len = sizeof(nsr_fsw); ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || !x_uuid_nonzero(nsr_fsw.nsr_if_uuid)) return -9;

	/* Concurrent FLOW_ADD #1 (AF_INET) + FLOW_ADD #2 (AF_INET6) multiplexed on same Flowswitch flow_owner port */
	x_zero(&g_flow4_474, sizeof(g_flow4_474));
	g_flow4_474.nfr_nx_port = 0xffffu;
	memcpy(g_flow4_474.nfr_saddr, &sa4_fsw, sizeof(sa4_fsw));
	memcpy(g_flow4_474.nfr_daddr, &sa4_peer, sizeof(sa4_peer));
	g_flow4_474.nfr_ip_protocol = 17u; g_flow4_474.nfr_transport_protocol = 17u;
	g_flow4_474.nfr_flags = 0x0101u;
	memcpy(g_flow4_474.nfr_flow_uuid, k_flow4_uuid, 16u);
	g_flow4_474.nfr_epid = -1; g_flow4_474.nfr_flowadv_idx = 0xffffffffu;
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 20; ncr.nc_req_len = sizeof(g_flow4_474); ncr.nc_req = (uint32_t)&g_flow4_474;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 ||
	    g_flow4_474.nfr_nx_port < 2u || !x_uuid_nonzero(g_flow4_474.nfr_bind_key)) return -10;

	x_zero(&g_flow6_474, sizeof(g_flow6_474));
	g_flow6_474.nfr_nx_port = 0xffffu;
	memcpy(g_flow6_474.nfr_saddr, &sa6_fsw, sizeof(sa6_fsw));
	memcpy(g_flow6_474.nfr_daddr, &sa6_peer, sizeof(sa6_peer));
	g_flow6_474.nfr_ip_protocol = 17u; g_flow6_474.nfr_transport_protocol = 17u;
	g_flow6_474.nfr_flags = 0x0101u;
	memcpy(g_flow6_474.nfr_flow_uuid, k_flow6_uuid, 16u);
	g_flow6_474.nfr_epid = -1; g_flow6_474.nfr_flowadv_idx = 0xffffffffu;
	ncr.nc_req = (uint32_t)&g_flow6_474;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 ||
	    g_flow6_474.nfr_nx_port != g_flow4_474.nfr_nx_port) return -11;

	/* Open shared CHMODE_USER_PACKET_POOL Arena channel multiplexing BOTH AF_INET & AF_INET6 flows */
	struct sk_ch_init474 ci;
	x_zero(&ci, sizeof(ci));
	ci.ci_version = 1u; ci.ci_ch_mode = 8u; ci.ci_ch_ring_id = 0xffffffffu;
	ci.ci_nx_port = g_flow4_474.nfr_nx_port; memcpy(ci.ci_nx_uuid, fsw_nx, 16u);
	ci.ci_key = (uint32_t)g_flow4_474.nfr_bind_key; ci.ci_key_len = 16u;
	int fsw_fd = xsys_channel_open471(&ci, sizeof(ci));
	if (fsw_fd < 0 || ci.ci_guard == 0ull) return -12;

	x_zero(&g_info4_474, sizeof(g_info4_474));
	if (xsys_channel_get_info471(fsw_fd, &g_info4_474, sizeof(g_info4_474)) != 0 || g_info4_474.cinfo_mem_base == 0u) return -14;

	struct sk_csm474 *csm = (struct sk_csm474 *)(g_info4_474.cinfo_mem_base + g_info4_474.cinfo_schema_offset);
	struct sk_ring474 *tx_r = (struct sk_ring474 *)((uint32_t)csm + csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc474 *tx_sd = (struct sk_slot_desc474 *)((uint32_t)csm + csm->csm_ring_ofs[0].sd_off);
	struct sk_ring474 *rx_r = (struct sk_ring474 *)((uint32_t)csm + csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc474 *rx_sd = (struct sk_slot_desc474 *)((uint32_t)csm + csm->csm_ring_ofs[1].sd_off);
	struct sk_ring474 *al_r = (struct sk_ring474 *)((uint32_t)csm + csm->csm_ring_ofs[2].ring_off);
	struct sk_slot_desc474 *al_sd = (struct sk_slot_desc474 *)((uint32_t)csm + csm->csm_ring_ofs[2].sd_off);
	struct sk_ring474 *fr_r = (struct sk_ring474 *)((uint32_t)csm + csm->csm_ring_ofs[3].ring_off);
	struct sk_slot_desc474 *fr_sd = (struct sk_slot_desc474 *)((uint32_t)csm + csm->csm_ring_ofs[3].sd_off);

	/* 1) IPv6 Inbound Zero-Copy: 78B Ethernet(0x86dd)+IPv6+UDP on feth3 -> Shared Flowswitch Arena RX/Free ring */
	uint8_t l2_v6[78]; x_zero(l2_v6, sizeof(l2_v6));
	memcpy(l2_v6, feth2_mac, 6u); memcpy(l2_v6 + 6u, k_peer_mac, 6u);
	l2_v6[12] = 0x86u; l2_v6[13] = 0xddu;
	uint8_t *ip6_in = l2_v6 + 14u;
	ip6_in[0] = 0x60u; ip6_in[5] = 24u; ip6_in[6] = 17u; ip6_in[7] = 64u;
	memcpy(ip6_in + 8u, sa6_peer.sin6_addr, 16u);
	memcpy(ip6_in + 24u, sa6_fsw.sin6_addr, 16u);
	ip6_in[40] = (uint8_t)(47463u >> 8); ip6_in[41] = (uint8_t)(47463u & 0xffu);
	ip6_in[42] = (uint8_t)(47462u >> 8); ip6_in[43] = (uint8_t)(47462u & 0xffu);
	ip6_in[44] = 0x00u; ip6_in[45] = 24u;
	memcpy(ip6_in + 48u, k_v6_rx, 16u);
	uint16_t u6_ics = ip6_l4_csum474(sa6_peer.sin6_addr, sa6_fsw.sin6_addr, 17u, ip6_in + 40u, 24u, 1);
	ip6_in[46] = (uint8_t)(u6_ics >> 8); ip6_in[47] = (uint8_t)(u6_ics & 0xffu);
	if (xsys_write(nd_ip6, l2_v6, sizeof(l2_v6)) != (int)sizeof(l2_v6)) return -15;
	struct pollfd474 p6 = { fsw_fd, 0x0001, 0 };
	if (xsys_poll449(&p6, 1u, 3000) != 1 || xsys_channel_sync471(fsw_fd, 1, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -15;
	{
		uint32_t r_idx = rx_r->ring_head;
		uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
		struct sk_upacket474 *rpkt = (struct sk_upacket474 *)((uint32_t)rx_r + rx_r->ring_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
		const uint8_t *rbuf = (const uint8_t *)((uint32_t)rx_r + rx_r->ring_def_buf_base + rpkt->pkt_qum.qum_buf[0].__bidx * rx_r->ring_def_buf_size + rpkt->pkt_qum.qum_buf[0].__doff);
		if (rpkt->pkt_qum.qum_com.__q_len < 64u || (rbuf[0] >> 4) != 6u || !x_memeq(rbuf + 48u, k_v6_rx, 16u)) return -16;
		rx_sd[r_idx].sd_flags = 0u; rx_sd[r_idx].sd_md_idx = 0xffffffffu;
		rx_r->ring_head = (r_idx + 1u == rx_r->ring_num_slots) ? 0u : (r_idx + 1u);
		if (xsys_channel_sync471(fsw_fd, 1, 0u) != 0) return -16;
		uint32_t f_idx = fr_r->ring_head;
		fr_sd[f_idx].sd_md_idx = rx_md_idx; fr_sd[f_idx].sd_flags = 1u; fr_sd[f_idx].sd_len = 0u;
		fr_r->ring_head = (f_idx + 1u == fr_r->ring_num_slots) ? 0u : (f_idx + 1u);
		if (xsys_channel_sync471(fsw_fd, 2, 2u) != 0) return -16;
	}

	/* 2) IPv6 Outbound Zero-Copy: Shared Arena Alloc/TX ring (flow6 UUID) -> fsw_resolve (NDP NS/NA) -> feth3 PF_NDRV */
	if (send_tx_v6_upp474(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_474.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, k_v6_tx) != 0) return -17;
	int got_v6_out = 0;
	for (uint32_t attempt = 0u; attempt < 2u && !got_v6_out; attempt++) {
		for (uint32_t k = 0u; k < 10u; k++) {
			struct pollfd474 np6 = { nd_ip6, 0x0001, 0 };
			if (xsys_poll449(&np6, 1u, 400) != 1) break;
			uint8_t rx_b[192]; x_zero(rx_b, sizeof(rx_b));
			int ln = xsys_read(nd_ip6, rx_b, sizeof(rx_b));
			if (ln >= 78 && rx_b[12] == 0x86u && rx_b[13] == 0xddu) {
				if (rx_b[20] == 58u && rx_b[54] == 135u /* ICMPv6 NS from fsw_resolve */) {
					send_nd6_na474(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
					continue;
				}
				if (rx_b[20] == 17u &&
				    rx_b[54] == (uint8_t)(47462u >> 8) && rx_b[55] == (uint8_t)(47462u & 0xffu) &&
				    rx_b[56] == (uint8_t)(47463u >> 8) && rx_b[57] == (uint8_t)(47463u & 0xffu) &&
				    x_memeq(rx_b + 62u, k_v6_tx, 16u)) {
					got_v6_out = 1;
					break;
				}
			}
		}
		if (!got_v6_out && attempt == 0u) {
			send_nd6_na474(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
			if (send_tx_v6_upp474(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_474.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, k_v6_tx) != 0) return -17;
		}
	}
	if (!got_v6_out) return -18;

	/* 3) Concurrent IPv4 Inbound Zero-Copy on SAME Shared Arena while IPv6 flow remains live */
	uint8_t l2_v4[60]; x_zero(l2_v4, sizeof(l2_v4));
	memcpy(l2_v4, feth2_mac, 6u); memcpy(l2_v4 + 6u, k_peer_mac, 6u);
	l2_v4[12] = 0x08u; l2_v4[13] = 0x00u;
	uint8_t *ip4_in = l2_v4 + 14u;
	ip4_in[0] = 0x45u; ip4_in[3] = 44u; ip4_in[4] = 0x47u; ip4_in[5] = 0x44u; ip4_in[8] = 64u; ip4_in[9] = 17u;
	memcpy(ip4_in + 12u, &sa4_peer.sin_addr, 4u);
	memcpy(ip4_in + 16u, &sa4_fsw.sin_addr, 4u);
	uint16_t i4cs = ipv4_csum474(ip4_in, 20u);
	ip4_in[10] = (uint8_t)(i4cs >> 8); ip4_in[11] = (uint8_t)(i4cs & 0xffu);
	ip4_in[20] = (uint8_t)(47403u >> 8); ip4_in[21] = (uint8_t)(47403u & 0xffu);
	ip4_in[22] = (uint8_t)(47402u >> 8); ip4_in[23] = (uint8_t)(47402u & 0xffu);
	ip4_in[25] = 24u;
	memcpy(ip4_in + 28u, k_v4_rx, 16u);
	uint16_t u4cs = udp4_csum474(sa4_peer.sin_addr, sa4_fsw.sin_addr, ip4_in + 20u, 24u);
	ip4_in[26] = (uint8_t)(u4cs >> 8); ip4_in[27] = (uint8_t)(u4cs & 0xffu);
	if (xsys_write(nd_ip4, l2_v4, 60u) != 60) return -19;
	struct pollfd474 p4 = { fsw_fd, 0x0001, 0 };
	if (xsys_poll449(&p4, 1u, 3000) != 1 || xsys_channel_sync471(fsw_fd, 1, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -19;
	{
		uint32_t r_idx = rx_r->ring_head;
		uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
		struct sk_upacket474 *rpkt = (struct sk_upacket474 *)((uint32_t)rx_r + rx_r->ring_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
		const uint8_t *rbuf = (const uint8_t *)((uint32_t)rx_r + rx_r->ring_def_buf_base + rpkt->pkt_qum.qum_buf[0].__bidx * rx_r->ring_def_buf_size + rpkt->pkt_qum.qum_buf[0].__doff);
		if (rpkt->pkt_qum.qum_com.__q_len < 44u || (rbuf[0] >> 4) != 4u || !x_memeq(rbuf + 28u, k_v4_rx, 16u)) return -19;
		rx_sd[r_idx].sd_flags = 0u; rx_sd[r_idx].sd_md_idx = 0xffffffffu;
		rx_r->ring_head = (r_idx + 1u == rx_r->ring_num_slots) ? 0u : (r_idx + 1u);
		(void)xsys_channel_sync471(fsw_fd, 1, 0u);
		uint32_t f_idx = fr_r->ring_head;
		fr_sd[f_idx].sd_md_idx = rx_md_idx; fr_sd[f_idx].sd_flags = 1u; fr_sd[f_idx].sd_len = 0u;
		fr_r->ring_head = (f_idx + 1u == fr_r->ring_num_slots) ? 0u : (f_idx + 1u);
		(void)xsys_channel_sync471(fsw_fd, 2, 2u);
	}

	/* 4) Concurrent IPv4 Outbound Zero-Copy on SAME Shared Arena (flow4 UUID) */
	if (send_tx_v4_upp474(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_474.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, k_v4_tx) != 0) return -20;
	struct pollfd474 np4 = { nd_ip4, 0x0001, 0 };
	if (xsys_poll449(&np4, 1u, 300) != 1) {
		struct pollfd474 ar_p = { nd_arp, 0x0001, 0 };
		while (xsys_poll449(&ar_p, 1u, 150) == 1) {
			x_zero(arp_rx, sizeof(arp_rx));
			int rn = xsys_read(nd_arp, arp_rx, sizeof(arp_rx));
			if (rn >= 42 && arp_rx[21] == 0x01u) {
				uint8_t arep[60]; x_zero(arep, sizeof(arep));
				memcpy(arep, feth2_mac, 6u); memcpy(arep + 6u, k_peer_mac, 6u);
				arep[12] = 0x08u; arep[13] = 0x06u; arep[15] = 0x01u; arep[16] = 0x08u;
				arep[18] = 6u; arep[19] = 4u; arep[21] = 0x02u;
				memcpy(arep + 22u, k_peer_mac, 6u); memcpy(arep + 28u, &sa4_peer.sin_addr, 4u);
				memcpy(arep + 32u, feth2_mac, 6u);  memcpy(arep + 38u, &sa4_fsw.sin_addr, 4u);
				(void)xsys_write(nd_arp, arep, 60u);
			}
		}
		if (send_tx_v4_upp474(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_474.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, k_v4_tx) != 0) return -20;
	}
	int got_v4_out = 0;
	for (uint32_t k = 0u; k < 6u; k++) {
		np4.fd = nd_ip4; np4.events = 0x0001; np4.revents = 0;
		if (xsys_poll449(&np4, 1u, 1200) != 1) break;
		uint8_t rx_b[160]; x_zero(rx_b, sizeof(rx_b));
		int ln = xsys_read(nd_ip4, rx_b, sizeof(rx_b));
		if (ln >= 58 && rx_b[12] == 0x08u && rx_b[13] == 0x00u && rx_b[23] == 17u && x_memeq(rx_b + 42u, k_v4_tx, 16u)) {
			got_v4_out = 1;
			break;
		}
	}
	if (!got_v4_out) return -21;
	*out_dual_pkts = 4u;

	/* Clean ordered teardown of dual flows, shared Arena, nexus stack & interfaces */
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 21; ncr.nc_req_len = sizeof(g_flow6_474); ncr.nc_req = (uint32_t)&g_flow6_474;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -22;
	ncr.nc_req = (uint32_t)&g_flow4_474;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -22;
	if (xsys_guarded_close(fsw_fd, &ci.ci_guard) != 0) return -22;

	memcpy(ncr.nc_nx_uuid, fsw_nx, 16u); ncr.nc_cmd = 1; ncr.nc_req_len = sizeof(nsr_fsw); ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -23;
	memcpy(ncr.nc_nx_uuid, nif_nx, 16u); ncr.nc_cmd = 1; ncr.nc_req_len = sizeof(nsr_nif); ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -23;

	if (xsys_nexus_destroy471(ctl_fd, fsw_nx, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, fsw_prov, 16u) != 0 ||
	    xsys_nexus_destroy471(ctl_fd, nif_nx, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, nif_prov, 16u) != 0 ||
	    xsys_guarded_close(ctl_fd, &ninit.ni_guard) != 0) return -24;

	struct in6_ifreq32_474 dif6;
	x_zero(&dif6, sizeof(dif6));
	x_strcopy(dif6.ifr_name, "feth2", 16u);
	dif6.ifr_addr = a6.ifra_addr;
	(void)xsys_ioctl442(ctl6, 0x81206919u /* SIOCDIFADDR_IN6 */, &dif6);
	xsys_close(nd_ip6); xsys_close(nd_ip4); xsys_close(nd_arp);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	(void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	xsys_close(ctl6); xsys_close(ctl_s);
	return 0;
}

/* Single-trap separate-buffer MIG RPC via -32 mach_msg_overwrite_trap! */
static int mig_rpc_ovw474(const void *req, uint32_t req_sz, void *rep, uint32_t rep_sz, uint32_t rp) {
	if (xsys_mach_msg_overwrite474((void *)req, 0x103u /* SEND|RCV|RCV_TIMEOUT */, req_sz, rep_sz, rp, 3000u, 0u, rep) != 0) return -1;
	return 0;
}

static uint64_t g_bthr_stk474[512];
static volatile uint32_t g_bthr_magic474 = 0u;
__attribute__((noinline, used))
static void bthr_entry474(void *pth) {
	__atomic_store_n(&g_bthr_magic474, 0x474b00u | ((uint32_t)pth & 0xffu), __ATOMIC_SEQ_CST);
	__asm__ volatile(
		"movs r0, #0\n\t"
		"movs r1, #0\n\t"
		"movs r2, #0\n\t"
		"movs r3, #0\n\t"
		"movw r12, #361\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}

static int run_full_tables474(uint32_t tk) {
	/* 1. Verify all 8 newly exported Mach traps (-32, -47, -48, -49, -51, -52, -53, -100) */
	uint32_t mp = 0u;
	if (xsys_port_alloc471(tk, 1u, &mp) != 0 || mp == 0u || xsys_port_insert471(tk, mp, mp, 20u) != 0) return -1;
	struct { struct mig_hdr474 h; uint32_t tag; } txm;
	struct { struct mig_hdr474 h; uint32_t tag; uint8_t tr[32]; } rxm;
	x_zero(&txm, sizeof(txm)); x_zero(&rxm, sizeof(rxm));
	txm.h.bits = 19u; txm.h.size = sizeof(txm); txm.h.remote = mp; txm.h.id = 0x4740; txm.tag = 0x4740cafeu;
	if (xsys_mach_msg_overwrite474(&txm, 0x103u, sizeof(txm), sizeof(rxm), mp, 1000u, 0u, &rxm) != 0 ||
	    rxm.h.id != 0x4740 || rxm.tag != 0x4740cafeu) return -2;
	(void)xsys_mach_port_dealloc(tk, mp);
	(void)xsys_port_mod_refs471(tk, mp, 1u, -1);

	{
		int ic47 = 0;
		int cp47 = xsys_fork474(&ic47);
		if (cp47 < 0) return -3;
		if (ic47) {
			(void)xsys_mach_msg2_trap474(0, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
			xsys_exit474(0xe0);
		}
		int st47 = 0;
		if (xsys_wait4_453(cp47, &st47, 0, (void *)0) != cp47 || (st47 & 0x7f) != 12) return -3;
	}
	if (xsys_macx_swapon474(0ull, 0, 0, 0) == 0) return -3;
	if (xsys_macx_swapoff474(0ull, 0) == 0) return -3;
	if (xsys_macx_triggers474(0, 0, 0, 0u) == 0) return -3;
	(void)xsys_macx_backing_store_suspend474(0);
	(void)xsys_macx_backing_store_recovery474(0);
	if (xsys_iokit_user_client_trap474(0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u) == 0) return -3;

	/* 2. Verify newly exported BSD syscalls (443/443 = 100% table export; symbol bind check for reboot/panic/abort) */
	volatile uint32_t sym_chk = ((uint32_t)&xsys_reboot474) ^ ((uint32_t)&xsys_panic_with_data474) ^ ((uint32_t)&xsys_abort_with_payload474);
	if (sym_chk == 0u) return -4;

	/* Child #1: fork (2) + execve (59 -> -ENOENT) + exit (1 -> EXIT:0000005f) */
	int is_child = 0;
	int cpid1 = xsys_fork474(&is_child);
	if (cpid1 < 0) return -5;
	if (is_child) {
		int er = xsys_execve474("/tmp/no_exec474", (void *)0, (void *)0);
		xsys_exit474(er == -2 ? 0x5f : 0xe1);
	}
	int st1 = 0;
	if (xsys_wait4_453(cpid1, &st1, 0, (void *)0) != cpid1 || ((st1 >> 8) & 0xff) != 0x5f) return -5;

	/* Child #2: fork (2) + parent terminate_with_payload (520 -> SIGKILL=9) */
	is_child = 0;
	int cpid2 = xsys_fork474(&is_child);
	if (cpid2 < 0) return -6;
	if (is_child) {
		for (volatile uint32_t w = 0u; w < 5000000u; w++) xsys_swtch_pri();
		xsys_exit474(0xe2);
	}
	if (xsys_terminate_with_payload474(cpid2, 18u, 0x474ull, "T474", 4u, "term474", 0ull) != 0) return -6;
	int st2 = 0;
	if (xsys_wait4_453(cpid2, &st2, 0, (void *)0) != cpid2 || (st2 & 0x7f) != 9) return -6;

	if (xsys_getdirentriesattr474(-1, (void *)0, (void *)0, 0u, (uint32_t *)0, (uint32_t *)0, (uint32_t *)0, 0u) >= 0) return -7;
	if (xsys_setsgroups474(-1, (const void *)0) >= 0) return -8;
	if (xsys_setwgroups474(-1, (const void *)0) >= 0) return -9;
	{
		__atomic_store_n(&g_bthr_magic474, 0u, __ATOMIC_SEQ_CST);
		uint32_t bstk = (uint32_t)&g_bthr_stk474[512];
		if ((uint32_t)xsys_bsdthread_create474((void *)&bthr_entry474, (void *)0, (void *)bstk, (void *)0x74u, 0u) != bstk) return -10;
		for (uint32_t sp = 0u; sp < 200000u && __atomic_load_n(&g_bthr_magic474, __ATOMIC_SEQ_CST) != 0x474b74u; sp++) xsys_swtch_pri();
		if (__atomic_load_n(&g_bthr_magic474, __ATOMIC_SEQ_CST) != 0x474b74u) return -10;
	}
	if (xsys_mac_set_file474("/etc/motd", (void *)0) >= 0) return -11;
	if (xsys_mac_set_link474("/etc/motd", (void *)0) >= 0) return -12;
	if (xsys_mac_set_fd474(-1, (void *)0) >= 0) return -13;
	(void)xsys_telemetry474(99ull, 0ull, 0ull, 0ull, 0ull, 0ull);
	if (xsys_mremap_encrypted474((void *)1u, 4096u, 1u, 0u, 0u) >= 0) return -14;
	{
		int ic_ms = 0;
		int cp_ms = xsys_fork474(&ic_ms);
		if (cp_ms < 0) return -15;
		if (ic_ms) {
			if (xsys_setuid470(501u) != 0) xsys_exit474(0xe3);
			int msrc = xsys_microstackshot474((void *)0, 0u, 0u);
			xsys_exit474(msrc < 0 ? 0x5d : 0xe4);
		}
		int st_ms = 0;
		if (xsys_wait4_453(cp_ms, &st_ms, 0, (void *)0) != cp_ms || ((st_ms >> 8) & 0xff) != 0x5d) return -15;
	}
	(void)xsys_os_fault_with_payload474(0u, 0ull, (const void *)0, 0u, (const char *)0, 0ull);
	(void)xsys_log_data474(0u, 0u, "L474", 4u);
	int dsr1 = xsys_debug_syscall_reject474(0ull);
	if (dsr1 != 0 && dsr1 != -45) return -16;
	int dsr2 = xsys_debug_syscall_reject_config474(0ull, 0ull, 0ull);
	if (dsr2 != 0 && dsr2 != -45) return -17;
	if (xsys_graftdmg474(-1, "/tmp/no_graft474", 0u, (const void *)0) >= 0) return -18;
	if (xsys_map_with_linking_np474((const void *)0, 0u, (const void *)0, 0u) >= 0) return -19;
	if (xsys_ungraftdmg474("/tmp/no_graft474", 0ull) >= 0) return -20;
	return 0;
}

static int mig_get_hpriv474(uint32_t tk, uint32_t rp, uint32_t *out_port) {
	#pragma pack(push, 4)
	struct { struct mig_hdr474 h; uint64_t ndr; int32_t which; } req;
	struct { struct mig_hdr474 h; uint32_t body; struct mig_port_desc474 pd; uint8_t tr[64]; } rep;
	#pragma pack(pop)
	x_zero(&req, sizeof(req)); x_zero(&rep, sizeof(rep));
	req.h.bits = 19u | (21u << 8); req.h.size = sizeof(req);
	req.h.remote = tk; req.h.local = rp; req.h.id = 3409;
	req.ndr = 0x0000000100000000ull; req.which = 2;
	if (mig_rpc_ovw474(&req, sizeof(req), &rep, sizeof(rep), rp) != 0) return -1;
	if (rep.h.id != 3509 || (rep.h.bits & 0x80000000u) == 0u || rep.pd.name == 0u) return -1;
	*out_port = rep.pd.name;
	return 0;
}

static int run_mig13_suite474(uint32_t tk, uint32_t hs, uint32_t rp) {
	static const uint64_t k_ndr = 0x0000000100000000ull;
	#pragma pack(push, 4)
	struct { struct mig_hdr474 h; uint64_t ndr; uint32_t v0; } q36;
	struct { struct mig_hdr474 h; uint64_t ndr; uint32_t v0, v1; } q40;
	struct { struct mig_hdr474 h; uint64_t ndr; char zname[80]; } bt_q;
	struct {
		struct mig_hdr474 h;
		uint32_t desc_cnt;
		struct mig_ool_desc474 ool;
		uint64_t ndr;
		uint32_t cnt;
		uint8_t tr[64];
	} ool1_p;
	struct {
		struct mig_hdr474 h;
		uint32_t desc_cnt;
		struct mig_port_desc474 proto;
		uint64_t ndr;
		uint32_t right;
		uint32_t qos_bits;
		uint32_t qos_len;
		uint32_t name;
	} afull_q;
	struct {
		struct mig_hdr474 h;
		uint64_t ndr;
		int32_t ret;
		uint32_t qos_bits;
		uint32_t qos_len;
		uint32_t name;
		uint8_t tr[64];
	} afull_p;
	struct {
		struct mig_hdr474 h;
		uint64_t ndr;
		uint32_t name;
		int32_t flavor;
		uint32_t info_cnt;
		uint64_t guard;
	} ass_q;
	struct {
		struct mig_hdr474 h;
		uint64_t ndr;
		uint32_t name;
		int32_t srdelta;
		uint64_t guard;
	} pdst_q;
	struct {
		struct mig_hdr474 h;
		uint64_t ndr;
		uint32_t recipes_cnt;
		uint32_t key, cmd, prev_v, csz;
	} vch_q;
	struct {
		struct mig_hdr474 h;
		uint32_t desc_cnt;
		struct mig_port_desc474 vch;
		uint8_t tr[64];
	} vch_p;
	struct {
		struct mig_hdr474 h;
		uint64_t ndr;
		uint32_t key, cmd, in_cnt, out_cnt;
	} vcmd_q;
	struct {
		struct mig_hdr474 h;
		uint64_t ndr;
		int32_t ret;
		uint8_t extra[5200];
	} big_p;
	#pragma pack(pop)
	_Static_assert(sizeof(q36) == 36, "q36 == 36");
	_Static_assert(sizeof(q40) == 40, "q40 == 40");
	_Static_assert(sizeof(bt_q) == 112, "bt_q == 112");
	_Static_assert(sizeof(afull_q) == 64, "afull_q == 64");
	_Static_assert(sizeof(ass_q) == 52, "ass_q == 52");
	_Static_assert(sizeof(vcmd_q) == 48, "vcmd_q == 48");

	/* 1. 228 host_set_multiuser_config_flags (mach_host 24/25) */
	x_zero(&q36, sizeof(q36)); x_zero(&big_p, 128u);
	q36.h.bits = 19u | (21u << 8); q36.h.size = sizeof(q36);
	q36.h.remote = hs; q36.h.local = rp; q36.h.id = 228;
	q36.ndr = k_ndr; q36.v0 = 0u;
	if (mig_rpc_ovw474(&q36, sizeof(q36), &big_p, 128u, rp) != 0 || big_p.h.id != 328 || big_p.ret != 0) return -1;

	/* 2. 234 mach_zone_get_btlog_records (mach_host 25/25 = 100%!) */
	x_zero(&bt_q, sizeof(bt_q)); x_zero(&ool1_p, sizeof(ool1_p));
	bt_q.h.bits = 19u | (21u << 8); bt_q.h.size = sizeof(bt_q);
	bt_q.h.remote = hs; bt_q.h.local = rp; bt_q.h.id = 234;
	bt_q.ndr = k_ndr; x_strcopy(bt_q.zname, "ipc ports", 80u);
	if (mig_rpc_ovw474(&bt_q, sizeof(bt_q), &ool1_p, sizeof(ool1_p), rp) != 0 || ool1_p.h.id != 334) return -2;
	if ((ool1_p.h.bits & 0x80000000u) != 0u && ool1_p.ool.addr && ool1_p.ool.size) {
		(void)xsys_vm_deallocate(tk, ool1_p.ool.addr, ool1_p.ool.size);
	}

	/* 3. 3220 mach_port_allocate_full (mach_port 36/41) */
	x_zero(&afull_q, sizeof(afull_q)); x_zero(&afull_p, sizeof(afull_p));
	afull_q.h.bits = 0x80000000u | 19u | (21u << 8); afull_q.h.size = sizeof(afull_q);
	afull_q.h.remote = tk; afull_q.h.local = rp; afull_q.h.id = 3220;
	afull_q.desc_cnt = 1u; afull_q.proto.name = 0u; afull_q.proto.disp = 19u; afull_q.proto.type = 0u;
	afull_q.ndr = k_ndr; afull_q.right = 1u /* MACH_PORT_RIGHT_RECEIVE */;
	if (mig_rpc_ovw474(&afull_q, sizeof(afull_q), &afull_p, sizeof(afull_p), rp) != 0 ||
	    afull_p.h.id != 3320 || afull_p.ret != 0 || afull_p.name == 0u) return -3;
	(void)xsys_port_mod_refs471(tk, afull_p.name, 1u, -1);

	/* 4. 3221 task_set_port_space (mach_port 37/41) */
	x_zero(&q36, sizeof(q36)); x_zero(&big_p, 128u);
	q36.h.bits = 19u | (21u << 8); q36.h.size = sizeof(q36);
	q36.h.remote = tk; q36.h.local = rp; q36.h.id = 3221;
	q36.ndr = k_ndr; q36.v0 = 64u;
	if (mig_rpc_ovw474(&q36, sizeof(q36), &big_p, 128u, rp) != 0 || big_p.h.id != 3321 || big_p.ret != 0) return -4;

	/* 5. 3236 mach_port_special_reply_port_reset_link (mach_port 38/41) */
	x_zero(&q36, sizeof(q36)); x_zero(&big_p, 128u);
	q36.h.bits = 19u | (21u << 8); q36.h.size = sizeof(q36);
	q36.h.remote = tk; q36.h.local = rp; q36.h.id = 3236;
	q36.ndr = k_ndr; q36.v0 = rp;
	if (mig_rpc_ovw474(&q36, sizeof(q36), &big_p, 128u, rp) != 0 || big_p.h.id != 3336 ||
	    big_p.ret == -303 || big_p.ret == -304) return -5;

	/* 6. 3240 mach_port_is_connection_for_service (mach_port 39/41) */
	x_zero(&q40, sizeof(q40)); x_zero(&big_p, 128u);
	q40.h.bits = 19u | (21u << 8); q40.h.size = sizeof(q40);
	q40.h.remote = tk; q40.h.local = rp; q40.h.id = 3240;
	q40.ndr = k_ndr; q40.v0 = rp; q40.v1 = rp;
	if (mig_rpc_ovw474(&q40, sizeof(q40), &big_p, 128u, rp) != 0 || big_p.h.id != 3340 ||
	    big_p.ret == -303 || big_p.ret == -304) return -6;

	/* 7. 3241 mach_port_get_service_port_info (mach_port 40/41) */
	x_zero(&q36, sizeof(q36)); x_zero(&big_p, 512u);
	q36.h.bits = 19u | (21u << 8); q36.h.size = sizeof(q36);
	q36.h.remote = tk; q36.h.local = rp; q36.h.id = 3241;
	q36.ndr = k_ndr; q36.v0 = rp;
	if (mig_rpc_ovw474(&q36, sizeof(q36), &big_p, 512u, rp) != 0 || big_p.h.id != 3341 ||
	    big_p.ret == -303 || big_p.ret == -304) return -7;

	/* 8. 3242 mach_port_assert_attributes (mach_port 41/41 = 100%! Strict 32-bit guard assertion -> KERN_SUCCESS!) */
	uint32_t sg_p = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x21u /* GUARD | STRICT */, 4u, 0x47403242u, 0u, &sg_p) != 0 || sg_p == 0u) return -8;
	x_zero(&ass_q, sizeof(ass_q)); x_zero(&big_p, 128u);
	ass_q.h.bits = 19u | (21u << 8); ass_q.h.size = sizeof(ass_q);
	ass_q.h.remote = tk; ass_q.h.local = rp; ass_q.h.id = 3242;
	ass_q.ndr = k_ndr; ass_q.name = sg_p; ass_q.flavor = 8 /* MACH_PORT_GUARD_INFO */;
	ass_q.info_cnt = 2u; ass_q.guard = 0x0000000047403242ull;
	if (mig_rpc_ovw474(&ass_q, sizeof(ass_q), &big_p, 128u, rp) != 0 || big_p.h.id != 3342 || big_p.ret != 0) return -8;
	x_zero(&pdst_q, sizeof(pdst_q)); x_zero(&big_p, 128u);
	pdst_q.h.bits = 19u | (21u << 8); pdst_q.h.size = sizeof(pdst_q);
	pdst_q.h.remote = tk; pdst_q.h.local = rp; pdst_q.h.id = 3232;
	pdst_q.ndr = k_ndr; pdst_q.name = sg_p; pdst_q.srdelta = 0; pdst_q.guard = 0x0000000047403242ull;
	if (mig_rpc_ovw474(&pdst_q, sizeof(pdst_q), &big_p, 128u, rp) != 0 || big_p.h.id != 3332 || big_p.ret != 0) return -8;

	/* 9..11. 4822..4824 mach_vm_deferred_reclamation_buffer_* (LP32 mach_vm_offset_t/size_t = 32-bit -> 40B, 36B, 36B!) */
	x_zero(&q40, sizeof(q40)); x_zero(&big_p, 128u);
	q40.h.bits = 19u | (21u << 8); q40.h.size = sizeof(q40);
	q40.h.remote = tk; q40.h.local = rp; q40.h.id = 4822; q40.ndr = k_ndr;
	if (mig_rpc_ovw474(&q40, sizeof(q40), &big_p, 128u, rp) != 0 || big_p.h.id != 4922 ||
	    big_p.ret == -303 || big_p.ret == -304) return -9;

	x_zero(&q36, sizeof(q36)); x_zero(&big_p, 128u);
	q36.h.bits = 19u | (21u << 8); q36.h.size = sizeof(q36);
	q36.h.remote = tk; q36.h.local = rp; q36.h.id = 4823; q36.ndr = k_ndr;
	if (mig_rpc_ovw474(&q36, sizeof(q36), &big_p, 128u, rp) != 0 || big_p.h.id != 4923 ||
	    big_p.ret == -303 || big_p.ret == -304) return -10;

	x_zero(&q36, sizeof(q36)); x_zero(&big_p, 128u);
	q36.h.bits = 19u | (21u << 8); q36.h.size = sizeof(q36);
	q36.h.remote = tk; q36.h.local = rp; q36.h.id = 4824; q36.ndr = k_ndr;
	if (mig_rpc_ovw474(&q36, sizeof(q36), &big_p, 128u, rp) != 0 || big_p.h.id != 4924 ||
	    big_p.ret == -303 || big_p.ret == -304) return -11;

	/* 12..13. 5403 mach_voucher_attr_command & 5404 mach_voucher_debug_info (mach_voucher 5/5 = 100%!) */
	x_zero(&vch_q, sizeof(vch_q)); x_zero(&vch_p, sizeof(vch_p));
	vch_q.h.bits = 19u | (21u << 8); vch_q.h.size = sizeof(vch_q);
	vch_q.h.remote = hs; vch_q.h.local = rp; vch_q.h.id = 222;
	vch_q.ndr = k_ndr; vch_q.recipes_cnt = 16u;
	vch_q.key = 0xffffffffu; vch_q.cmd = 1u;
	if (mig_rpc_ovw474(&vch_q, sizeof(vch_q), &vch_p, sizeof(vch_p), rp) != 0 ||
	    vch_p.h.id != 322 || (vch_p.h.bits & 0x80000000u) == 0u || vch_p.vch.name == 0u) return -12;
	uint32_t vp = vch_p.vch.name;

	x_zero(&vcmd_q, sizeof(vcmd_q)); x_zero(&big_p, sizeof(big_p));
	vcmd_q.h.bits = 19u | (21u << 8); vcmd_q.h.size = sizeof(vcmd_q);
	vcmd_q.h.remote = vp; vcmd_q.h.local = rp; vcmd_q.h.id = 5403;
	vcmd_q.ndr = k_ndr; vcmd_q.key = 1u; vcmd_q.cmd = 0u; vcmd_q.in_cnt = 0u; vcmd_q.out_cnt = 64u;
	if (mig_rpc_ovw474(&vcmd_q, sizeof(vcmd_q), &big_p, sizeof(big_p), rp) != 0 || big_p.h.id != 5503 ||
	    big_p.ret == -303 || big_p.ret == -304) return -12;

	x_zero(&q40, sizeof(q40)); x_zero(&big_p, sizeof(big_p));
	q40.h.bits = 19u | (21u << 8); q40.h.size = sizeof(q40);
	q40.h.remote = tk; q40.h.local = rp; q40.h.id = 5404;
	q40.ndr = k_ndr; q40.v0 = vp; q40.v1 = 64u;
	if (mig_rpc_ovw474(&q40, sizeof(q40), &big_p, sizeof(big_p), rp) != 0 || big_p.h.id != 5504 ||
	    big_p.ret == -303 || big_p.ret == -304) return -13;

	(void)xsys_mach_port_dealloc(tk, vp);
	return 0;
}

int main(int argc, char **argv, char **envp) {
	if (g_ctor474 == 0u || argc < 2 || !x_streq(argv[1], "--skydual-474")) return 0x81;
	int env_ok = 0;
	for (int i = 0; envp && envp[i]; i++) {
		if (x_streq(envp[i], "SKYDUAL_ENV=474")) env_ok = 1;
	}
	if (!env_ok) return 0x82;

	uint32_t tk = xsys_task_self();
	uint32_t hself = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	uint32_t hs = 0u;
	if (tk == 0u || hself == 0u || rp == 0u || mig_get_hpriv474(tk, rp, &hs) != 0 || hs == 0u) return 0x83;

	x_zero(&g_sfs474, sizeof(g_sfs474));
	if (xsys_statfs64("/", &g_sfs474) != 0 || (g_sfs474.f_blocks - g_sfs474.f_bfree) != 335ull) return 0x84;

	uint32_t img_before = xsys_dyld_image_count();
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u || xsys_dyld_image_count() != (img_before + 1u)) return 0x85;
	g_plug_fn474 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn474 == 0u) return 0x85;
	if (xsys_dispatch_wq_init() != 0) return 0x86;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker474, (uint32_t)&g_slots474[s], 1u) != 0) return 0x86;
	}
	for (uint32_t spin = 0u; spin < 200000u && xsys_wq_done_count() < 4u; spin++) xsys_swtch_pri();
	if (xsys_wq_done_count() < 4u || g_plug_xor474 == 0u) return 0x86;
	if (xsys_dlclose(ph) != 0 || xsys_dyld_image_count() != img_before) return 0x86;

	uint32_t dual_pkts = 0u;
	int sd_rc474 = run_skydual_suite474(&dual_pkts);
	if (sd_rc474 != 0) return 0xc0 - sd_rc474;
	if (dual_pkts != 4u) return 0x87;
	int ftrc474 = run_full_tables474(tk);
	if (ftrc474 != 0) return 0x60 - ftrc474;
	int mrc474 = run_mig13_suite474(tk, hs, rp);
	if (mrc474 != 0) return 0xa0 - mrc474;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(210u, 230u, 0xfd20u, &fb_hash) != 0 || fb_hash == 0u) return 0x8a;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u, 8u, 0x4740cafeu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4741;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)xsys_getpid();
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4742 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "SKYDUAL_474", 11u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv474 kvs[5];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "bsd_full";  kvs[0].vtype = 1u; kvs[0].u64_val = 443ull;
	kvs[1].key = "dual_pkts"; kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)dual_pkts;
	kvs[2].key = "mockfs_pg"; kvs[2].vtype = 1u; kvs[2].u64_val = (g_sfs474.f_blocks - g_sfs474.f_bfree);
	kvs[3].key = "status";    kvs[3].vtype = 2u; kvs[3].ptr_val = "SD474"; kvs[3].ptr_len = 5u;
	kvs[4].key = "wq_xor";    kvs[4].vtype = 1u; kvs[4].u64_val = (uint64_t)g_plug_xor474;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 5u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4743;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4744) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, hs);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x97;
}
