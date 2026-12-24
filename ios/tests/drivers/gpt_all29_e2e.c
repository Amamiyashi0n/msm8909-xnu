/*
 * Milestone #486: userland/apps/gpt_all29_e2e.c (/tmp/gpt_all29_e2e486, armv7k MH_PIE, 0 blx, exit 0xa4) (/tmp/drv_e2e479, armv7k MH_PIE, 0 blx, exit 0x98)
 * Full-SoC 168-Family / 325-Node MSM8909+PM8909 Driver Matrix & 8-Stage End-to-End Hardware-to-Userland Suite:
 *  Stage 1: /dev/soc0 text read + MSM_IOC_DRV_SUMMARY + all 168/168 MSM_IOC_DRV_QUERY_FAM + 4 hw.msm8909.* sysctls
 *  Stage 2: MSM_IOC_LIVE_TELEMETRY monotonic 19.2 MHz CNTPCT + Cortex-A7 MIDR/PMCR + QGIC2 + WDT + PM8909 + TSENS + TLMM + USB
 *  Stage 3: Physical eMMC /dev/rdisk0 MBR (0x55AA) & GPT ("EFI PART") + /system/build.prop ext4 pread & mmap + /tmp atomic VFS
 *  Stage 4: All 6 dedicated hardware cdevs (/dev/pmic0, /dev/thermal0, /dev/gpio0, /dev/usb0, /dev/input0, /dev/urandom)
 *  Stage 5: ST7789 240x320 RGB565 SPI LCD (/dev/fb0 band y=188..208 0x07f8) + live /dev/soc0 fb_writes increment & QUP5 state
 *  Stage 6: 4-Core Cortex-A7 SMP dlopen("/tmp/libplug433.dylib") GCD workqueue + live Mach/BSD bsdthread_create -> bsdthread_terminate
 *  Stage 7: PF_SYSTEM com.apple.msm8909.socctl opt=3 (64B summary) + "SOC3" round-trip & Dual-Stack IPv4+IPv6 Skywalk Flowswitch zero-copy telemetry frames
 *  Stage 8: Guarded Mach port + OOL bplist00 XPC report ("DE479") to sysinfo supervisor
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;

#define MSM_DRV_SUMMARY_MAGIC   0x444d534du
#define MSM_LIVE_TELEM_MAGIC    0x544d534du
#define MSM_DRV_TOTAL_FAMILIES  168u
#define MSM_DRV_FL_BOUND        (1u << 0)
#define MSM_DRV_FL_LIVE_MMIO    (1u << 1)
#define MSM_DRV_FL_LIVE_SPMI    (1u << 2)
#define MSM_DRV_FL_CLK_GATED    (1u << 3)
#define MSM_DRV_FL_LOGICAL_BUS  (1u << 4)

#define MSM_IOC_DRV_SUMMARY     0x40404d01u
#define MSM_IOC_DRV_QUERY_FAM   0xc0604d02u
#define MSM_IOC_LIVE_TELEMETRY  0x40604d03u

struct msm_drv_summary479 {
	uint32_t magic;
	uint32_t dtb_magic;
	uint32_t dtb_size;
	uint32_t enabled_nodes;
	uint32_t bound_nodes;
	uint32_t unique_families;
	uint32_t bound_families;
	uint32_t unbound_nodes;
	uint32_t subsys_mask;
	uint32_t spmi_channels;
	uint32_t pm8909_periphs;
	uint32_t gdsc_on_mask;
	uint32_t gcc_active_clks;
	uint32_t cpu_midr;
	uint32_t qgic_typer;
	uint32_t qfprom_serial;
};
_Static_assert(sizeof(struct msm_drv_summary479) == 64, "msm_drv_summary == 64");

struct msm_drv_fam_info479 {
	uint32_t index;
	uint32_t subsys_id;
	uint32_t node_count;
	uint32_t flags;
	uint32_t first_reg_base;
	uint32_t first_reg_size;
	uint32_t clk_status_reg;
	uint32_t hw_sample_val;
	char     compatible[64];
};
_Static_assert(sizeof(struct msm_drv_fam_info479) == 96, "msm_drv_fam_info == 96");

struct msm_live_telemetry479 {
	uint32_t magic;
	uint32_t cntpct_lo;
	uint32_t cntpct_hi;
	uint32_t cntfrq_hz;
	uint32_t pmcr_reg;
	uint32_t qgic_typer;
	uint32_t wdt_sts;
	uint32_t wdt_bark;
	uint32_t pm8909_revid;
	uint32_t pm8909_rtc_sec;
	uint32_t pm8909_pon;
	uint32_t pm8909_temp;
	uint32_t tsens_sn[5];
	uint32_t tlmm_in[3];
	uint32_t usb_id;
	uint32_t usb_portsc;
	uint32_t qup5_spi_state;
	uint32_t fb_ext4_counts;
};
_Static_assert(sizeof(struct msm_live_telemetry479) == 96, "msm_live_telemetry == 96");

struct sk_nxctl_init479 {
	uint32_t ni_version;
	uint32_t __ni_align;
	uint64_t ni_guard __attribute__((aligned(8)));
};

struct sk_nxprov_params479 {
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

struct sk_nxprov_reg479 {
	uint32_t nxpreg_version;
	uint32_t nxpreg_requested;
	struct sk_nxprov_params479 nxpreg_params;
};

struct sk_nx_cfg_req479 {
	uint8_t nc_nx_uuid[16];
	int32_t nc_cmd;
	uint32_t nc_req_len;
	uint32_t nc_req;
};

struct sk_nx_spec_req479 {
	union {
		char nsru_name[64];
		uint8_t nsru_uuid[16];
		uint32_t nsru_ifp32;
	} nsr_u;
	uint32_t nsr_flags;
	uint8_t nsr_if_uuid[16];
	uint32_t __nsr_pad;
};

struct sk_flow_demux_pat479 {
	uint16_t fdp_offset;
	uint16_t fdp_len;
	uint8_t fdp_value[32];
	uint8_t fdp_mask[32];
};

struct sk_nx_flow_req479 {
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
	struct sk_flow_demux_pat479 nfr_flow_demux_patterns[4];
	uint16_t __nfr_pad_op;
	uint8_t _nfr_opaque[80];
	uint32_t __nfr_tail_align;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_nx_flow_req479) == 528, "nx_flow_req == 528");

struct sk_ch_ev_thresh479 {
	int32_t cet_unit;
	uint32_t cet_value;
};

struct sk_ch_init479 {
	uint32_t ci_version;
	uint32_t ci_ch_mode;
	uint32_t ci_ch_ring_id;
	uint16_t ci_nx_port;
	uint8_t ci_nx_uuid[16];
	uint32_t ci_key;
	uint32_t ci_key_len;
	uint32_t __ci_align;
	struct sk_ch_ev_thresh479 ci_tx_lowat;
	struct sk_ch_ev_thresh479 ci_rx_lowat;
	uint64_t ci_guard __attribute__((aligned(8)));
};

struct sk_ch_info479 {
	union {
		uint64_t cinfo_ch_id_64[2] __attribute__((aligned(8)));
		uint32_t cinfo_ch_id_32[4];
		uint8_t cinfo_ch_id[16];
	};
	uint32_t cinfo_ch_mode;
	uint32_t cinfo_ch_ring_id;
	struct sk_nxprov_params479 cinfo_nxprov_params;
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
	struct sk_ch_ev_thresh479 cinfo_tx_lowat;
	struct sk_ch_ev_thresh479 cinfo_rx_lowat;
} __attribute__((aligned(64)));
_Static_assert(sizeof(struct sk_ch_info479) == 384, "ch_info == 384");

struct sk_csm_ofs479 { uint32_t ring_off, sd_off; };
struct sk_csm479 {
	uint32_t csm_ver;
	volatile uint32_t csm_flags;
	char csm_kern_name[256];
	uint8_t csm_kern_uuid[16];
	uint32_t csm_tx_rings, csm_rx_rings, csm_allocator_ring_pairs, csm_num_event_rings, csm_large_buf_alloc_rings, csm_flowadv_max;
	uint32_t csm_flowadv_ofs __attribute__((aligned(8)));
	uint64_t csm_md_redzone_cookie __attribute__((aligned(8)));
	int32_t csm_md_type, csm_md_subtype;
	uint32_t csm_stats_ofs __attribute__((aligned(8)));
	int32_t csm_stats_type;
	uint32_t csm_nexusadv_ofs __attribute__((aligned(8)));
	struct sk_csm_ofs479 csm_ring_ofs[6] __attribute__((aligned(8)));
};

struct sk_ring479 {
	volatile uint32_t ring_head, ring_tail, ring_khead;
	uint32_t ring_num_slots, ring_def_buf_size, ring_large_buf_size;
	uint16_t ring_md_size, ring_bft_size, ring_id, ring_kind;
	uint32_t ring_def_buf_base __attribute__((aligned(8)));
	uint32_t ring_large_buf_base __attribute__((aligned(8)));
	uint32_t ring_md_base __attribute__((aligned(8)));
	uint32_t ring_sd_base __attribute__((aligned(8)));
	uint32_t ring_bft_base __attribute__((aligned(8)));
	volatile uint64_t ring_sync_time __attribute__((aligned(8)));
	volatile uint64_t ring_notify_time __attribute__((aligned(8)));
	volatile uint32_t ring_alloc_ws, ring_alloc_buf_ws;
};

struct sk_slot_desc479 {
	union {
		struct { uint32_t sd_md_idx; uint16_t sd_flags, sd_len; };
		uint64_t _sd_private[1] __attribute__((aligned(8)));
	};
};

struct sk_buflet479 {
	union { uint64_t __buflet_next; uint32_t __nbft_addr; };
	uint32_t __baddr, __bft_idx, __bidx, __nbft_idx, __dlim, __doff, __dlen;
	uint16_t __flag;
} __attribute__((packed));

struct sk_quantum479 {
	uint8_t __q_flow_id[16];
	uint32_t __q_len, __q_svc_class;
	volatile uint16_t __q_flags;
	uint16_t __q_pad[3];
} __attribute__((aligned(8)));

struct sk_uquantum479 {
	struct sk_quantum479 qum_com;
	struct sk_buflet479 qum_buf[1];
	uint16_t qum_usecnt;
} __attribute__((aligned(8)));

struct sk_packet_com479 {
	uint16_t __link_flags;
	uint8_t __headroom, __l2_len;
	uint32_t __csum_flags, __csum_data, __comp_gencnt, __trace_id;
	uint8_t __aggr_type, __seg_cnt;
	uint16_t __proto_seg_sz;
	volatile uint64_t __flags __attribute__((aligned(8)));
} __attribute__((aligned(8)));

struct sk_packet_opt479 { uint64_t __pkt_opt_data[5] __attribute__((aligned(8))); } __attribute__((aligned(8)));

struct sk_upacket479 {
	struct sk_uquantum479 pkt_qum;
	struct sk_packet_com479 pkt_com;
	struct sk_packet_opt479 pkt_com_opt;
	uint16_t pkt_bufs_max, pkt_bufs_cnt;
	uint32_t __pkt_pad;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_upacket479) == 152, "__user_packet == 152");

#pragma pack(push, 1)
struct cf_kv479 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in479 { uint8_t sin_len, sin_family; uint16_t sin_port; uint32_t sin_addr; uint8_t sin_zero[8]; };
struct sockaddr_in6_479 { uint8_t sin6_len, sin6_family; uint16_t sin6_port; uint32_t sin6_flowinfo; uint8_t sin6_addr[16]; uint32_t sin6_scope_id; };
struct sockaddr_ctl479 { uint8_t sc_len, sc_family; uint16_t ss_sysaddr; uint32_t sc_id, sc_unit; uint32_t sc_reserved[5]; };
struct ifreq32_479 { char ifr_name[16]; union { int16_t ifru_flags; uint32_t ifru_data; uint8_t ifru_pad[16]; } ifr_ifru; };
struct ifaliasreq32_479 { char ifra_name[16]; struct sockaddr_in479 ifra_addr, ifra_broadaddr, ifra_mask; };
struct in6_aliasreq32_479 {
	char ifra_name[16];
	struct sockaddr_in6_479 ifra_addr, ifra_dstaddr, ifra_prefixmask;
	int32_t ifra_flags;
	uint32_t ia6t_expire, ia6t_preferred, ia6t_vltime, ia6t_pltime;
};
struct in6_ifreq32_479 { char ifr_name[16]; struct sockaddr_in6_479 ifr_addr; uint8_t ifr_pad[244]; };
struct ifdrv32_479 { char ifd_name[16]; uint32_t ifd_cmd, ifd_len, ifd_data; };
struct if_fake_req479 { uint64_t iffr_reserved[4]; union { char iffru_buf[128]; char iffru_peer_name[16]; } iffr_u; };
struct sockaddr_ndrv479 { uint8_t snd_len, snd_family; char snd_name[16]; };
struct ndrv_demux_desc479 { uint16_t type, length; union { uint16_t ether_type; uint8_t other[28]; } data; };
struct ndrv_protocol_desc32_479 { uint32_t version, protocol_family, demux_count, demux_list; };
struct pollfd479 { int32_t fd; int16_t events, revents; };
struct statfs64_479 {
	uint32_t f_bsize; int32_t f_iosize;
	uint64_t f_blocks, f_bfree, f_bavail, f_files, f_ffree;
	int32_t f_fsid[2];
	uint32_t f_owner, f_type, f_flags, f_fssubtype;
	char f_fstypename[16], f_mntonname[1024], f_mntfromname[1024];
	uint32_t f_flags_ext, f_reserved[7];
};
#pragma pack(pop)

extern int xsys_getpid(void);
extern uint32_t xsys_task_self(void);
extern uint32_t xsys_host_self(void);
extern uint32_t xsys_reply_port441(void);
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
extern int xsys_read(int fd, void *buf, uint32_t len);
extern int xsys_write(int fd, const void *buf, uint32_t len);
extern int xsys_close(int fd);
extern int xsys_pread467(int fd, void *buf, uint32_t nbyte, uint64_t off);
extern int xsys_unlink453(const char *path);
extern int xsys_munmap(uint32_t va, uint32_t len);
extern int xsys_sysctlbyname464(const char *name, uint32_t namelen, void *oldp, uint32_t *oldlenp, const void *newp, uint32_t newlen);
extern int xsys_connect443(int s, const void *name, uint32_t namelen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int level, int name, void *val, uint32_t *vlen);
extern int xsys_statfs64(const char *path, void *buf);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_bind473(int s, const void *addr, uint32_t addrlen);
extern int xsys_bsdthread_create474(void *func, void *arg, void *stack, void *pth, uint32_t flags);

extern int xsys_nexus_open471(void *init, uint32_t init_len);
extern int xsys_nexus_register471(int ctl, const void *reg, uint32_t reg_len, void *prov_uuid, uint32_t prov_uuid_len);
extern int xsys_nexus_deregister471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len);
extern int xsys_nexus_create471(int ctl, const void *prov_uuid, uint32_t prov_uuid_len, void *nx_uuid, uint32_t nx_uuid_len);
extern int xsys_nexus_destroy471(int ctl, const void *nx_uuid, uint32_t nx_uuid_len);
extern int xsys_nexus_set_opt471(int ctl, uint32_t opt, const void *aoptval, uint32_t optlen);
extern int xsys_channel_open471(void *init, uint32_t init_len);
extern int xsys_channel_get_info471(int c, void *cinfo, uint32_t cinfolen);
extern int xsys_channel_sync471(int c, int mode, uint32_t flags);

static volatile uint32_t g_ctor479 = 0u;
__attribute__((constructor, used))
static void soc_full479_ctor(void) {
	g_ctor479 = xsys_step_order(2u);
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

static uint16_t ipv4_csum479(const uint8_t *hdr, uint32_t len) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i < len; i += 2u) {
		sum += ((uint32_t)hdr[i] << 8) | (uint32_t)hdr[i + 1u];
	}
	while (sum >> 16) sum = (sum & 0xffffu) + (sum >> 16);
	return (uint16_t)(~sum & 0xffffu);
}

static uint16_t udp4_csum479(uint32_t src_be, uint32_t dst_be, const uint8_t *udp, uint32_t ulen) {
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

static uint16_t ip6_l4_csum479(const uint8_t src6[16], const uint8_t dst6[16], uint8_t nxt, const uint8_t *l4, uint32_t l4len, int zero_to_ffff) {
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

static struct sk_nxprov_reg479 g_nxreg479;
static struct sk_nx_flow_req479 g_flow4_479;
static struct sk_nx_flow_req479 g_flow6_479;
static struct sk_ch_info479 g_info_479;
static struct statfs64_479 g_sfs479;
#define MSM_RTC_SAMPLE_MAGIC    0x30435452u
#define MSM_PWR_SAMPLE_MAGIC    0x30525750u
#define MSM_BLSP_SAMPLE_MAGIC   0x50534c42u
#define MSM_APCS_SAMPLE_MAGIC   0x53435041u
#define MSM_DRV_SELFTEST_MAGIC  0x54534c53u
#define MSM_IOC_DRV_QUERY_NODE  0xc0704d04u
#define MSM_IOC_RTC_SAMPLE      0x40204d05u
#define MSM_IOC_PWR_SAMPLE      0x40304d06u
#define MSM_IOC_BLSP_SAMPLE     0x40304d07u
#define MSM_IOC_APCS_SAMPLE     0x40304d08u
#define MSM_IOC_DRV_SELFTEST    0x40204d09u

struct msm_dtb_node_info479 {
	uint32_t node_index, family_index, subsys_id, depth;
	uint32_t reg_base, reg_size, irq_num, flags;
	char node_name[32];
	char compatible[48];
};
_Static_assert(sizeof(struct msm_dtb_node_info479) == 112, "dtb_node_info == 112");

struct msm_rtc_sample479 {
	uint32_t magic, mpm_32k_ticks, pm8909_rtc_sec, pm8909_rtc_id, pm8909_alm_id, cntpct_lo, cntpct_hi, cntfrq_hz;
};
_Static_assert(sizeof(struct msm_rtc_sample479) == 32, "rtc_sample == 32");

struct msm_pwr_sample479 {
	uint32_t magic, pm8909_revid, pon_reasons, chgr_status, chgr_id, usb_chg_sts;
	uint32_t temp_alarm, vadc_id, vadc_status, adctm_id, vmbms_status, periph_ok_mask;
};
_Static_assert(sizeof(struct msm_pwr_sample479) == 48, "pwr_sample == 48");

struct msm_blsp_sample479 {
	uint32_t magic, blsp1_ahb_cbcr, apcs_vote, qup5_cbcr, qup5_hw_ver, qup5_cfg_state, qup5_spi_cfg;
	uint32_t i2c_cbcr[3], i2c_hw_ver[2];
};
_Static_assert(sizeof(struct msm_blsp_sample479) == 48, "blsp_sample == 48");

struct msm_apcs_sample479 {
	uint32_t magic, online_cpus, avail_cpus, cpu_midr, a7_cmd_rcgr, a7_cfg_rcgr, l2_saw2_id;
	uint32_t cpu_pwr_ctl[4], sgi_irq_cnt;
};
_Static_assert(sizeof(struct msm_apcs_sample479) == 48, "apcs_sample == 48");

struct msm_drv_selftest479 {
	uint32_t magic, tested_subsys_mask, passed_subsys_mask, failed_subsys_mask;
	uint32_t nodes_verified, families_verified, cdevs_registered, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_selftest479) == 32, "drv_selftest == 32");

static struct msm_rtc_sample479 g_rtc0_479, g_rtc1_479;
static struct msm_pwr_sample479 g_pwr479;
static struct msm_blsp_sample479 g_blsp479;
static struct msm_apcs_sample479 g_apcs479;
#define MSM_CLK_SAMPLE_MAGIC    0x304b4c43u
#define MSM_ADC_SAMPLE_MAGIC    0x30434441u
#define MSM_PERF_SAMPLE_MAGIC   0x46524550u
#define MSM_IOC_CLK_SAMPLE      0x40304d0au
#define MSM_IOC_ADC_SAMPLE      0x40304d0bu
#define MSM_IOC_PERF_SAMPLE     0x40304d0cu
struct msm_clk_sample479 {
	uint32_t magic, gpll0_status, gpll0_l_val, gpll1_mode, gpll2_mode, bimc_pll_mode;
	uint32_t apcs_gpll_vote, apcs_branch_vote, bimc_ddr_cbcr, gdsc_on_mask, active_cbcr_mask, active_cbcr_cnt;
};
_Static_assert(sizeof(struct msm_clk_sample479) == 48, "clk_sample == 48");
struct msm_adc_sample479 {
	uint32_t magic, vadc_perph_id, vadc_status, vadc_mode_ctl, vadc_data_raw, adctm_perph_id;
	uint32_t vmbms_perph_id, vmbms_ocv_data, lbc_vbat_status, tsens_s0_raw, tsens_min_code, tsens_max_avg;
};
_Static_assert(sizeof(struct msm_adc_sample479) == 48, "adc_sample == 48");
struct msm_perf_sample479 {
	uint32_t magic, cpu_id, midr, mpidr, pmcr, pmcntenset;
	uint32_t calib_loops, cycles_delta, inst_retired_delta, cntpct_delta, est_cpu_mhz, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_perf_sample479) == 48, "perf_sample == 48");
static struct msm_clk_sample479 g_clk479;
static struct msm_adc_sample479 g_adc479;
static struct msm_perf_sample479 g_pf0_479, g_pf1_479;
static uint32_t g_emmc_ticks479 = 0u;
static uint32_t g_cdev_mask479 = 0u;
#define MSM_IPC_SAMPLE_MAGIC    0x30435049u
#define MSM_MEMCTL_SAMPLE_MAGIC 0x434d454du
#define MSM_SEC_SAMPLE_MAGIC    0x30434553u
#define MSM_MEDIA_SAMPLE_MAGIC  0x4149444du
#define MSM_SUBSYS_MTX_MAGIC    0x584d4253u
#define MSM_IOC_IPC_SAMPLE      0x40304d0du
#define MSM_IOC_MEMCTL_SAMPLE   0x40304d0eu
#define MSM_IOC_SEC_SAMPLE      0x40304d0fu
#define MSM_IOC_MEDIA_SAMPLE    0x40304d10u
#define MSM_IOC_SUBSYS_MATRIX   0x40584d11u
struct msm_ipc_sample479 {
	uint32_t magic, ipc_subsys_nodes, rpm_subsys_nodes, lpm_subsys_nodes, ipc_subsys_fams;
	uint32_t gicd_ctlr, gicd_typer, gicd_isenabler0, gicd_isenabler_spi, smem_phys_base, sgi_dispatch_cnt, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_ipc_sample479) == 48, "ipc_sample == 48");
struct msm_memctl_sample479 {
	uint32_t magic, dram_phys_base, dram_phys_size, bimc_ddr_cbcr, bimc_pll_mode, pcnoc_ahb_cbcr;
	uint32_t smmu_cfg_cbcr, apcs_branch_vote, smmu_nodes, bimc_ion_nodes, smmu_first_base, ext4_pagein_cnt;
};
_Static_assert(sizeof(struct msm_memctl_sample479) == 48, "memctl_sample == 48");
struct msm_sec_sample479 {
	uint32_t magic, qfprom_serial, qfprom_raw0, qfprom_pte, prng_ahb_cbcr, crypto_cbcr;
	uint32_t qdss_cbcr, rng_word0, rng_word1, sec_subsys_nodes, coresight_nodes, coresight_first_base;
};
_Static_assert(sizeof(struct msm_sec_sample479) == 48, "sec_sample == 48");
struct msm_media_sample479 {
	uint32_t magic, gdsc_pack, oxili_gx_gdscr, venus_cam_gdscr, kgsl_cbcr, mdss_mdp_cbcr;
	uint32_t pmic_leds_id, pmic_vib_pwm_wcd_ok, panel_geom, fb0_writes, mdss_nodes, media_gpu_audio_nodes;
};
_Static_assert(sizeof(struct msm_media_sample479) == 48, "media_sample == 48");
struct msm_subsys_matrix479 {
	uint32_t magic, subsys_mask, total_cdevs, total_nodes;
	uint16_t subsys_nodes[18];
	uint8_t  subsys_fams[18];
	uint8_t  subsys_cdev_id[18];
};
_Static_assert(sizeof(struct msm_subsys_matrix479) == 88, "subsys_matrix == 88");
static struct msm_ipc_sample479 g_ipc479;
static struct msm_memctl_sample479 g_mc479;
static struct msm_sec_sample479 g_sec479;
static struct msm_media_sample479 g_md0_479, g_md1_479;
#define MSM_WDT_SAMPLE_MAGIC    0x30544457u
#define MSM_GIC_SAMPLE_MAGIC    0x30434947u
#define MSM_SDHCI_SAMPLE_MAGIC  0x43484453u
#define MSM_LEDS_SAMPLE_MAGIC   0x5344454cu
#define MSM_IOC_WDT_SAMPLE      0x40304d12u
#define MSM_IOC_GIC_SAMPLE      0x40304d13u
#define MSM_IOC_SDHCI_SAMPLE    0x40304d14u
#define MSM_IOC_LEDS_SAMPLE     0x40304d15u
struct msm_wdt_sample479 {
	uint32_t magic, wdt_en, wdt_sts, wdt_bark_time, wdt_bite_time, pshold_val;
	uint32_t mpm_32k_ticks, cntpct_lo, cntpct_hi, cntfrq_hz, wdt_nodes, bark_margin;
};
_Static_assert(sizeof(struct msm_wdt_sample479) == 48, "wdt_sample == 48");
struct msm_gic_sample479 {
	uint32_t magic, gicd_ctlr, gicd_typer, gicd_iidr, max_irqs, gicc_ctlr;
	uint32_t gicc_pmr, gicc_iidr, isenabler0, isenabler_spi_or, dtb_irq_nodes, sgi_dispatch_cnt;
};
_Static_assert(sizeof(struct msm_gic_sample479) == 48, "gic_sample == 48");
struct msm_sdhci_sample479 {
	uint32_t magic, sdc1_ahb_cbcr, sdc1_apps_cbcr, sdc2_ahb_cbcr, sdc2_apps_cbcr, sdc1_clks_on;
	uint32_t sdc1_hc_caps0, sdc1_hc_ver, sdc1_mci_ver, sdc1_phys_base, sdhci_dtb_nodes, ext4_pagein_cnt;
};
_Static_assert(sizeof(struct msm_sdhci_sample479) == 48, "sdhci_sample == 48");
struct msm_leds_sample479 {
	uint32_t magic, leds_perph_id, leds_status, qpnp_pin_id, pwm_perph_id, pwm_status;
	uint32_t vib_perph_id, vib_status, wcd_perph_id, tlmm_keypad_in, hmi_dtb_nodes, hmi_spmi_ok_mask;
};
_Static_assert(sizeof(struct msm_leds_sample479) == 48, "leds_sample == 48");
static struct msm_wdt_sample479 g_wdt0_479, g_wdt1_479;
static struct msm_gic_sample479 g_gic479;
static struct msm_sdhci_sample479 g_sdh479;
static struct msm_leds_sample479 g_leds479;
static uint16_t g_fam_node_acc479[168];
static volatile uint32_t g_wq_drv_ok479 = 0u;

static struct msm_live_telemetry479 g_t0_479, g_t1_479, g_t2_479;

static volatile uint32_t g_plug_fn479 = 0u;
static volatile uint32_t g_plug_xor479 = 0u;
static uint32_t g_slots479[4] = { 0u, 1u, 2u, 3u };

static uint32_t call_plug2_479(uint32_t fn_va, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r12 __asm__("r12") = fn_va & ~1u;
	__asm__ volatile("mov lr, pc ; bx r12" : "+r"(r0) : "r"(r1), "r"(r12) : "r2", "r3", "lr", "memory", "cc");
	return r0;
}

/* Milestone #482: 40/40 Hardware /dev Drivers (rpm0/smmu0/bimc0/tsens0) + Native VCHR SYS_mmap Zero-Copy Shared Pages */
#define MSM_CDEV_CAT_MAGIC      0x54414343u
#define MSM_DRV_HEALTH_MAGIC    0x48544c48u
#define MSM_SHM_TELEM_MAGIC     0x4d4d534fu
#define MSM_FB0_MMAP_MAGIC      0x4d4d4246u
#define MSM_IOMAP_STATS_MAGIC   0x50414d49u
#define MSM_EVRING_MMAP_MAGIC   0x5256454du
#define MSM_EVRING_CTRL_MAGIC   0x50525645u
#define MSM_GPT_SLICE_MAGIC     0x53545047u
#define MSM_GPT_PART_MAGIC      0x50545047u
#define MSM_GPT_MMAP_MAGIC      0x4d545047u

#define MSM_IOC_CDEV_CATALOG    0xc0404d22u
#define MSM_IOC_SHM_REFRESH     0x40404d27u
#define MSM_IOC_EVRING_PULSE    0xc0304d30u
#define MSM_DKIOCGETBLOCKSIZE   0x40046418u
#define MSM_DKIOCGETBLOCKCOUNT  0x40086419u
#define MSM_IOC_GPT_SLICE_INFO  0x40304d31u
#define MSM_IOC_GPT_QUERY_PART  0xc0404d32u

extern int xsys_kqueue(void);
extern int xsys_kevent64(int kq, const void *chg, int nchg, void *ev, int nev, uint32_t flags, const void *timeout);

__attribute__((naked, noinline))
static uint32_t e2e_mmap_cdev(int fd, uint32_t len, uint32_t prot, uint32_t flags) {
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"sub sp, sp, #16\n\t"
		"mov r4, r0\n\t"
		"mov r0, #0\n\t"
		"mov r5, #0\n\t"
		"mov r6, #0\n\t"
		"str r5, [sp, #0]\n\t"
		"str r5, [sp, #4]\n\t"
		"movw r12, #197\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #16\n\t"
		"pop {r4, r5, r6, pc}\n\t"
	);
}

#pragma pack(push, 4)
struct kevent64_484 {
	uint64_t ident;
	int16_t  filter;
	uint16_t flags;
	uint32_t fflags;
	int64_t  data;
	uint64_t udata;
	uint64_t ext[2];
};
#pragma pack(pop)
_Static_assert(sizeof(struct kevent64_484) == 48, "kevent64 == 48");

struct msm_gpt_slice_info484 {
	uint32_t magic, slice_minor, gpt_part_index, total_gpt_parts;
	uint32_t first_lba, last_lba, sector_count, hdr_magic_word;
	char     part_name[16];
};
_Static_assert(sizeof(struct msm_gpt_slice_info484) == 48, "gpt_slice == 48");

struct msm_gpt_part_entry484 {
	uint32_t magic, part_index, first_lba, last_lba, sector_count, size_kb;
	uint32_t type_guid_lo, uniq_guid_lo, attr_lo, slice_minor, hdr_magic_word, flags;
	char     part_name[16];
};
_Static_assert(sizeof(struct msm_gpt_part_entry484) == 64, "gpt_part == 64");

struct msm_gpt_mmap_hdr484 {
	uint32_t magic, version, disk_sectors, usable_first_lba, usable_last_lba;
	uint32_t valid_partitions, slice_cdevs, shm_region_count;
	uint32_t gpt_hdr_crc32, pe_array_crc32, slice_hdr_xor, gpt_mmap_calls;
	uint32_t emmc_sector_reads, slice_pread_calls, total_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_gpt_mmap_hdr484) == 64, "gpt_hdr == 64");

struct msm_cdev_catalog_entry484 {
	uint32_t magic, cdev_index, minor_or_kind, subsys_id, ioctl_cmd, sample_magic, caps_flags, live_word0;
	char dev_path[32];
};
_Static_assert(sizeof(struct msm_cdev_catalog_entry484) == 64, "cat == 64");

struct msm_all_drivers_health484 {
	uint32_t magic, total_cdevs, healthy_cdevs, kqueue_poll_cdevs, cdev_lo_mask, cdev_hi_mask;
	uint32_t dtb_bound_nodes, dtb_bound_fams, subsys_pass_mask, node_reg_xor, fam_sample_xor;
	uint32_t spmi_ok_periphs, active_cbcr_cnt, est_cpu_mhz, wdt_bark_ticks, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_all_drivers_health484) == 64, "health == 64");

struct msm_soc_mmap_hdr484 {
	uint32_t magic, version, total_cdevs, healthy_cdevs, dtb_nodes, dtb_fams, subsys_mask;
	uint32_t cdev_lo_mask, cdev_hi_mask, refresh_seq, soc_mmap_calls, fb0_mmap_calls;
	uint32_t mpm_32k_ticks, cntpct_lo, est_cpu_mhz, fb0_writes;
};
_Static_assert(sizeof(struct msm_soc_mmap_hdr484) == 64, "soc_hdr == 64");

struct msm_fb0_mmap_hdr484 {
	uint32_t magic, width, height, bpp, stride, fb_writes;
	uint32_t last_y0, last_y1, last_rgb565, fb0_mmap_calls;
	uint32_t req_seq, req_y0, req_y1, req_rgb565, ack_seq, ack_mpm_ticks;
};
_Static_assert(sizeof(struct msm_fb0_mmap_hdr484) == 64, "fb0_hdr == 64");

struct msm_iomap_stats484 {
	uint32_t magic, total_cdevs, mmap_capable_cdevs, soc_shm_pages, fb0_shm_pages;
	uint32_t soc_mmap_calls, fb0_mmap_calls, total_mmap_calls, soc_refresh_seq, fb0_ack_seq;
	uint32_t fb0_writes, last_rgb565, cdev_lo_mask, cdev_hi_mask, fam_xor_40, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_iomap_stats484) == 64, "iomap == 64");

struct msm_evring_ctrl484 {
	uint32_t magic, in_source_tag, total_cdevs, mmap_capable_cdevs, shm_region_count, ring_capacity;
	uint32_t write_seq, head_idx, last_crc_xor, ev_mmap_calls, total_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_evring_ctrl484) == 48, "ev_ctrl == 48");


#define MSM_STANDALONE_MAGIC    0x56454453u
#define MSM_EXT4_VOLS_MAGIC     0x34545845u
#define MSM_VFS_MMAP_MAGIC      0x4d534656u
#define MSM_DRV_COMP77_MAGIC    0x37375644u
#define MSM_IOC_STANDALONE_INFO 0x40304d33ul
#define MSM_IOC_EXT4_VOLS       0x40404d34ul
#define MSM_IOC_DRV_COMP77      0x40404d35ul

struct msm_standalone_cdev_info486 {
	uint32_t magic, dev_major, dev_minor, dev_kind, mmap_region_id;
	uint32_t live_words[4];
	uint32_t total_cdevs, mmap_capable_cdevs, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_standalone_cdev_info486) == 48, "sdev == 48");

struct msm_ext4_vols_summary486 {
	uint32_t magic, mounted_vols, vol_mask, total_cdevs;
	uint32_t vol_lba[4], vol_blocks[4], vol_inodes[4];
};
_Static_assert(sizeof(struct msm_ext4_vols_summary486) == 64, "ext4 == 64");

struct msm_vfs_mmap_hdr486 {
	uint32_t magic, version, total_cdevs, mmap_capable_cdevs, shm_region_count;
	uint32_t gpt_slices_total, gpt_slices_bound_mask;
	uint32_t cdev_lo_mask, cdev_hi_mask, cdev_ext_mask;
	uint32_t ext4_mounted_vols, ext4_vol_mask, ext4_total_ops;
	uint32_t vfs_mmap_calls, total_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_vfs_mmap_hdr486) == 64, "vfs_hdr == 64");

struct msm_vfs_vol_slot486 {
	uint32_t vol_index, part_lba, block_size, inodes_per_grp;
	uint32_t total_blocks, total_inodes, live_vfs_ops, slice_minor;
};
_Static_assert(sizeof(struct msm_vfs_vol_slot486) == 32, "vslot == 32");

struct msm_cdev77_slot486 {
	uint32_t cdev_index, minor_or_kind, sample_magic, caps_flags;
};
_Static_assert(sizeof(struct msm_cdev77_slot486) == 16, "cslot == 16");

struct msm_drv_complete77_486 {
	uint32_t magic, version, total_cdevs, healthy_cdevs, ioctl_capable_cdevs, mmap_capable_cdevs;
	uint32_t shm_region_count, gpt_total_parts, gpt_bound_slices, gpt_slice_mask;
	uint32_t cdev_lo_mask, cdev_hi_mask, cdev_ext_mask, ext4_vol_ops_sum, vfs_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete77_486) == 64, "comp77 == 64");

extern int xsys_getdirentries468(int fd, void *buf, uint32_t cnt, int32_t *basep);

__attribute__((naked, noinline))
static uint32_t e2e_mmap_cdev_off486(int fd, uint32_t len, uint32_t prot, uint32_t flags, uint32_t pos_lo) {
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"sub sp, sp, #16\n\t"
		"mov r4, r0\n\t"
		"mov r0, #0\n\t"
		"mov r5, #0\n\t"
		"ldr r6, [sp, #32]\n\t"
		"str r5, [sp, #0]\n\t"
		"str r5, [sp, #4]\n\t"
		"movw r12, #197\n\t"
		"svc #0x80\n\t"
		"bcc 1f\n\t"
		"mvn r0, #0\n\t"
		"1:\n\t"
		"add sp, sp, #16\n\t"
		"pop {r4, r5, r6, pc}\n\t"
	);
}

static struct msm_all_drivers_health484 g_hlth486;
static struct msm_iomap_stats484        g_ist486;
static struct msm_evring_ctrl484        g_evc486;
static struct msm_gpt_mmap_hdr484       g_ghdr486;
static struct msm_ext4_vols_summary486  g_ext4v486;
static struct msm_drv_complete77_486    g_comp486;
static uint32_t g_cdev_lo486 = 0u, g_cdev_hi486 = 0u, g_cdev_ext486 = 0u;
static uint32_t g_shm_fam_xor486 = 0u;
static uint32_t g_slice29_xor486 = 0u;

static const char k_wlan_nv_path486[] = "/persist/WCNSS_qcom_wlan_nv.bin";
static void build_slice_path486(uint32_t minor_num, char out[20]) {
	x_strcopy(out, "/dev/rdisk0s", 13u);
	if (minor_num >= 20u) {
		out[12] = '2'; out[13] = (char)('0' + (minor_num - 20u)); out[14] = 0;
	} else if (minor_num >= 10u) {
		out[12] = '1'; out[13] = (char)('0' + (minor_num - 10u)); out[14] = 0;
	} else {
		out[12] = (char)('0' + minor_num); out[13] = 0;
	}
}

static const struct {
	const char *pname;
	uint32_t    exp_lba;
	uint32_t    exp_secs;
	uint32_t    must_magic;
} k_slices13_486[13] = {
	{ "sbl1bak",  0x040400u, 1024u,   0x464c457fu },
	{ "tzbak",    0x042600u, 1536u,   0x464c457fu },
	{ "pad",      0x042c00u, 2048u,   0u          },
	{ "modemst1", 0x043400u, 3072u,   0u          },
	{ "modemst2", 0x044000u, 3072u,   0u          },
	{ "misc",     0x044c00u, 2048u,   0u          },
	{ "fsc",      0x045400u, 2u,      0u          },
	{ "ssd",      0x045402u, 16u,     0u          },
	{ "DDR",      0x060000u, 64u,     0u          },
	{ "sec",      0x060c40u, 32u,     0x3b7251cau },
	{ "keystore", 0x380000u, 1024u,   0u          },
	{ "oem",      0x380400u, 131072u, 0u          },
	{ "config",   0x3a0400u, 1024u,   0u          }
};

static int check_fd_kq_read486(int kq, int fd, int write_mode) {
	struct kevent64_484 chg, ev;
	x_zero(&chg, sizeof(chg)); x_zero(&ev, sizeof(ev));
	chg.ident = (uint64_t)(uint32_t)fd; chg.filter = -1; chg.flags = 0x0015u;
	if (xsys_kevent64(kq, &chg, 1, &ev, 1, 1u, 0) != 1 || ev.filter != -1 || (ev.flags & 0x4000u) != 0u || ev.data < 1ll) return -1;
	if (write_mode != 0) {
		x_zero(&ev, sizeof(ev)); chg.filter = -2;
		if (xsys_kevent64(kq, &chg, 1, &ev, 1, 1u, 0) != 1) return -2;
		if (write_mode == 1 ? ((ev.flags & 0x4000u) == 0u || ev.data != 22ll) : ((ev.flags & 0x4000u) != 0u || ev.data < 1ll)) return -3;
	}
	return 0;
}

static void wq_worker486(void *ctx) {
	uint32_t s = *(uint32_t *)ctx & 3u;
	int kq = xsys_kqueue();
	uint32_t sl_idx = s * 3u; /* s17 sbl1bak, s20 modemst1, s23 fsc, s26 sec */
	char sp_wq[20];
	build_slice_path486(17u + sl_idx, sp_wq);
	int sfd = xsys_open(sp_wq, 0u, 0u);
	int pfd = xsys_open(k_wlan_nv_path486, 0u, 0u);
	if (kq >= 0 && sfd >= 0 && pfd >= 0) {
		uint64_t bcnt = 0ull;
		struct msm_gpt_slice_info484 si;
		x_zero(&si, sizeof(si));
		uint32_t nv_w[2] = { 0u, 0u };
		uint32_t vva = e2e_mmap_cdev_off486(sfd, 4096u, 1u, 1u, 4096u);
		int vok = 0;
		if (vva != 0u && vva < 0xfffff000u) {
			const volatile struct msm_vfs_mmap_hdr486 *vh = (const volatile struct msm_vfs_mmap_hdr486 *)vva;
			if (vh->magic == MSM_VFS_MMAP_MAGIC && vh->gpt_slices_bound_mask == 0x1fffffffu && (vh->cdev_ext_mask & 0x00001fffu) == 0x00001fffu) vok = 1;
			(void)xsys_munmap(vva, 4096u);
		}
		struct pollfd479 pp = { sfd, 0x0001, 0 };
		if (vok && xsys_poll449(&pp, 1u, 0) == 1 && pp.revents == 0x0001 &&
		    check_fd_kq_read486(kq, sfd, 0) == 0 &&
		    xsys_ioctl442(sfd, MSM_DKIOCGETBLOCKCOUNT, &bcnt) == 0 && bcnt == (uint64_t)k_slices13_486[sl_idx].exp_secs &&
		    xsys_ioctl442(sfd, MSM_IOC_GPT_SLICE_INFO, &si) == 0 && si.first_lba == k_slices13_486[sl_idx].exp_lba &&
		    xsys_pread467(pfd, nv_w, 8u, 0ull) == 8 && nv_w[0] == 0xffffffffu && nv_w[1] == 0xcafebabeu) {
			__atomic_fetch_or(&g_wq_drv_ok479, (1u << s), __ATOMIC_SEQ_CST);
		}
	}
	if (pfd >= 0) xsys_close(pfd);
	if (sfd >= 0) xsys_close(sfd);
	if (kq >= 0) xsys_close(kq);
	uint32_t v = call_plug2_479(g_plug_fn479, 0x4860u + s, 0xe486u ^ (s << 4)) | ((uint32_t)xsys_getpid() & 0xffu);
	__atomic_xor_fetch(&g_plug_xor479, v, __ATOMIC_SEQ_CST);
}

static uint64_t g_bthr_stk486[256];
static volatile uint32_t g_bthr_magic486 = 0u;
__attribute__((noinline, used))
static void bthr_entry486(void *pth) {
	__atomic_store_n(&g_bthr_magic486, 0x486b00u | ((uint32_t)pth & 0xffu), __ATOMIC_SEQ_CST);
	__asm__ volatile(
		"mov r0, #0\n\t"
		"mov r1, #0\n\t"
		"mov r2, #0\n\t"
		"mov r3, #0\n\t"
		"movw r12, #361\n\t"
		"svc #0x80\n\t"
		"b .\n\t"
	);
}
static int if_up_only481(int ctl_s, const char *ifname) {
	struct ifreq32_479 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)((uint16_t)ifr.ifr_ifru.ifru_flags | 0x1u);
	if (xsys_ioctl442(ctl_s, 0x80206910u, &ifr) != 0) return -1;
	return 0;
}

static int if_config_ipv4_481(int ctl_s, const char *ifname, uint32_t ip_host_order) {
	struct ifaliasreq32_479 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u; ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = x_bswap32(ip_host_order);
	ifra.ifra_broadaddr.sin_len = 16u; ifra.ifra_broadaddr.sin_family = 2u;
	ifra.ifra_broadaddr.sin_addr = x_bswap32((ip_host_order & 0xffffff00u) | 0xffu);
	ifra.ifra_mask.sin_len = 16u; ifra.ifra_mask.sin_family = 2u;
	ifra.ifra_mask.sin_addr = x_bswap32(0xffffff00u);
	if (xsys_ioctl442(ctl_s, 0x8040691au, &ifra) != 0) return -1;
	return if_up_only481(ctl_s, ifname);
}

static int bind_ndrv481(const char *ifname, uint16_t ethertype) {
	int nd = xsys_socket442(27, 3, 0);
	if (nd < 0) return -1;
	struct sockaddr_ndrv479 sa;
	x_zero(&sa, sizeof(sa));
	sa.snd_len = sizeof(sa); sa.snd_family = 27u;
	x_strcopy(sa.snd_name, ifname, 16u);
	struct ndrv_demux_desc479 dmx;
	x_zero(&dmx, sizeof(dmx));
	dmx.type = 4u; dmx.length = 2u;
	dmx.data.other[0] = (uint8_t)(ethertype >> 8);
	dmx.data.other[1] = (uint8_t)(ethertype & 0xffu);
	struct ndrv_protocol_desc32_479 pdesc = { 1u, (uint32_t)ethertype, 1u, (uint32_t)&dmx };
	if (xsys_bind473(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_connect443(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_setsockopt449(nd, 0, 4, &pdesc, sizeof(pdesc)) != 0) {
		xsys_close(nd);
		return -1;
	}
	return nd;
}

static void send_nd6_na481(int nd_ip6, const uint8_t dst_mac[6], const uint8_t src_mac[6],
                           const uint8_t src_ip6[16], const uint8_t dst_ip6[16], const uint8_t target_ip6[16]) {
	uint8_t pkt[86];
	x_zero(pkt, sizeof(pkt));
	memcpy(pkt, dst_mac, 6u);
	memcpy(pkt + 6u, src_mac, 6u);
	pkt[12] = 0x86u; pkt[13] = 0xddu;
	uint8_t *ip6 = pkt + 14u;
	ip6[0] = 0x60u; ip6[5] = 32u; ip6[6] = 58u; ip6[7] = 255u;
	memcpy(ip6 + 8u, src_ip6, 16u);
	memcpy(ip6 + 24u, dst_ip6, 16u);
	uint8_t *ic6 = ip6 + 40u;
	ic6[0] = 136u; ic6[4] = 0x60u;
	memcpy(ic6 + 8u, target_ip6, 16u);
	ic6[24] = 2u; ic6[25] = 1u;
	memcpy(ic6 + 26u, src_mac, 6u);
	uint16_t cs = ip6_l4_csum479(src_ip6, dst_ip6, 58u, ic6, 32u, 0);
	ic6[2] = (uint8_t)(cs >> 8); ic6[3] = (uint8_t)(cs & 0xffu);
	(void)xsys_write(nd_ip6, pkt, sizeof(pkt));
}

static uint8_t *sk_tx_acquire485(int fsw_fd, struct sk_ring479 *al_r, struct sk_slot_desc479 *al_sd,
                                 struct sk_ring479 *tx_r, uint32_t plen, const uint8_t flow_uuid[16], uint32_t *out_md) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return (uint8_t *)0;
	uint32_t a_idx = al_r->ring_head, md = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	struct sk_upacket479 *tpkt = (struct sk_upacket479 *)((uint32_t)tx_r + tx_r->ring_md_base + md * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)((uint32_t)tx_r + tx_r->ring_def_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, plen);
	memcpy(tpkt->pkt_qum.qum_com.__q_flow_id, flow_uuid, 16u);
	tpkt->pkt_qum.qum_com.__q_len = plen; tpkt->pkt_qum.qum_com.__q_svc_class = 0u;
	tpkt->pkt_qum.qum_buf[0].__doff = 0u; tpkt->pkt_qum.qum_buf[0].__dlen = plen;
	tpkt->pkt_com.__headroom = 0u; tpkt->pkt_com.__l2_len = 0u; tpkt->pkt_com.__csum_flags = 0u;
	tpkt->pkt_bufs_cnt = 1u;
	*out_md = md;
	return tbuf;
}
static int sk_tx_commit485(int fsw_fd, struct sk_ring479 *tx_r, struct sk_slot_desc479 *tx_sd, uint32_t md, uint16_t plen) {
	uint32_t t_idx = tx_r->ring_head;
	tx_sd[t_idx].sd_md_idx = md; tx_sd[t_idx].sd_flags = 1u; tx_sd[t_idx].sd_len = plen;
	tx_r->ring_head = (t_idx + 1u == tx_r->ring_num_slots) ? 0u : (t_idx + 1u);
	return xsys_channel_sync471(fsw_fd, 0, 0u);
}
static int send_tx_v4_upp481(int fsw_fd, struct sk_ring479 *al_r, struct sk_slot_desc479 *al_sd,
                             struct sk_ring479 *tx_r, struct sk_slot_desc479 *tx_sd,
                             const uint8_t flow_uuid[16], uint32_t s_be, uint32_t d_be, const void *payload16) {
	uint32_t md = 0u;
	uint8_t *tbuf = sk_tx_acquire485(fsw_fd, al_r, al_sd, tx_r, 44u, flow_uuid, &md);
	if (!tbuf) return -1;
	tbuf[0] = 0x45u; tbuf[3] = 44u; tbuf[4] = 0x48u; tbuf[5] = 0x10u; tbuf[8] = 64u; tbuf[9] = 17u;
	memcpy(tbuf + 12u, &s_be, 4u); memcpy(tbuf + 16u, &d_be, 4u);
	uint16_t ip_cs = ipv4_csum479(tbuf, 20u);
	tbuf[10] = (uint8_t)(ip_cs >> 8); tbuf[11] = (uint8_t)(ip_cs & 0xffu);
	tbuf[20] = (uint8_t)(48102u >> 8); tbuf[21] = (uint8_t)(48102u & 0xffu);
	tbuf[22] = (uint8_t)(48103u >> 8); tbuf[23] = (uint8_t)(48103u & 0xffu);
	tbuf[25] = 24u; memcpy(tbuf + 28u, payload16, 16u);
	uint16_t u_cs = udp4_csum479(s_be, d_be, tbuf + 20u, 24u);
	tbuf[26] = (uint8_t)(u_cs >> 8); tbuf[27] = (uint8_t)(u_cs & 0xffu);
	return sk_tx_commit485(fsw_fd, tx_r, tx_sd, md, 44u);
}
static int send_tx_v6_upp481(int fsw_fd, struct sk_ring479 *al_r, struct sk_slot_desc479 *al_sd,
                             struct sk_ring479 *tx_r, struct sk_slot_desc479 *tx_sd,
                             const uint8_t flow_uuid[16], const uint8_t s6[16], const uint8_t d6[16], const void *payload16) {
	uint32_t md = 0u;
	uint8_t *tbuf = sk_tx_acquire485(fsw_fd, al_r, al_sd, tx_r, 64u, flow_uuid, &md);
	if (!tbuf) return -1;
	tbuf[0] = 0x60u; tbuf[5] = 24u; tbuf[6] = 17u; tbuf[7] = 64u;
	memcpy(tbuf + 8u, s6, 16u); memcpy(tbuf + 24u, d6, 16u);
	tbuf[40] = (uint8_t)(48162u >> 8); tbuf[41] = (uint8_t)(48162u & 0xffu);
	tbuf[42] = (uint8_t)(48163u >> 8); tbuf[43] = (uint8_t)(48163u & 0xffu);
	tbuf[45] = 24u; memcpy(tbuf + 48u, payload16, 16u);
	uint16_t u6_cs = ip6_l4_csum479(s6, d6, 17u, tbuf + 40u, 24u, 1);
	tbuf[46] = (uint8_t)(u6_cs >> 8); tbuf[47] = (uint8_t)(u6_cs & 0xffu);
	return sk_tx_commit485(fsw_fd, tx_r, tx_sd, md, 64u);
}

static int run_e2e_network_telem481(uint32_t *out_pkts) {
	int sctl_fd = xsys_socket442(32, 2, 2);
	if (sctl_fd < 0) return -1;
	uint8_t cinfo[100];
	x_zero(cinfo, sizeof(cinfo));
	x_strcopy((char *)(cinfo + 4u), "com.apple.msm8909.socctl", 96u);
	if (xsys_ioctl442(sctl_fd, 0xc0644e03u, cinfo) != 0) { xsys_close(sctl_fd); return -1; }
	uint32_t soc_ctl_id = 0u;
	memcpy(&soc_ctl_id, cinfo, 4u);
	if (soc_ctl_id == 0u) { xsys_close(sctl_fd); return -1; }

	struct sockaddr_ctl479 saddr;
	x_zero(&saddr, sizeof(saddr));
	saddr.sc_len = 32u; saddr.sc_family = 32u; saddr.ss_sysaddr = 2u;
	saddr.sc_id = soc_ctl_id; saddr.sc_unit = 1u;
	if (xsys_connect443(sctl_fd, &saddr, sizeof(saddr)) != 0) { xsys_close(sctl_fd); return -1; }

	struct { int opt; void *buf; uint32_t sz; uint32_t mag; } oreq[6] = {
		{ 9,  &g_hlth486,  sizeof(g_hlth486),  MSM_DRV_HEALTH_MAGIC },
		{ 10, &g_ist486,   sizeof(g_ist486),   MSM_IOMAP_STATS_MAGIC },
		{ 11, &g_evc486,   sizeof(g_evc486),   MSM_EVRING_CTRL_MAGIC },
		{ 12, &g_ghdr486,  sizeof(g_ghdr486),  MSM_GPT_MMAP_MAGIC },
		{ 13, &g_ext4v486, sizeof(g_ext4v486), MSM_EXT4_VOLS_MAGIC },
		{ 14, &g_comp486,  sizeof(g_comp486),  MSM_DRV_COMP77_MAGIC }
	};
	for (uint32_t oi = 0u; oi < 6u; oi++) {
		x_zero(oreq[oi].buf, oreq[oi].sz);
		uint32_t olen = oreq[oi].sz;
		if (xsys_getsockopt450(sctl_fd, 2, oreq[oi].opt, oreq[oi].buf, &olen) != 0 ||
		    olen != oreq[oi].sz || *(uint32_t *)oreq[oi].buf != oreq[oi].mag) {
			xsys_close(sctl_fd); return -2;
		}
	}
	if (g_hlth486.total_cdevs < 77u || g_hlth486.healthy_cdevs < 77u || g_hlth486.kqueue_poll_cdevs < 77u ||
	    g_hlth486.cdev_lo_mask != 0xffffffffu || g_hlth486.cdev_hi_mask != 0xffffffffu ||
	    g_hlth486.fam_sample_xor != g_shm_fam_xor486 ||
	    g_ist486.total_cdevs < 77u || g_ist486.mmap_capable_cdevs < 76u || g_ist486.fb0_ack_seq != 0x4861u ||
	    g_evc486.total_cdevs < 77u || g_evc486.mmap_capable_cdevs < 76u || g_evc486.shm_region_count < 5u ||
	    g_ghdr486.valid_partitions != 29u || g_ghdr486.slice_cdevs < 29u || g_ghdr486.shm_region_count < 5u ||
	    g_ext4v486.mounted_vols != 4u || g_ext4v486.vol_mask != 0x0fu || g_ext4v486.total_cdevs < 77u ||
	    g_comp486.version < 486u || g_comp486.total_cdevs < 77u || g_comp486.ioctl_capable_cdevs < 77u ||
	    g_comp486.mmap_capable_cdevs < 76u || g_comp486.shm_region_count < 5u ||
	    g_comp486.gpt_bound_slices < 29u || g_comp486.gpt_slice_mask != 0x1fffffffu ||
	    (g_comp486.cdev_ext_mask & 0x00001fffu) != 0x00001fffu || g_comp486.vfs_mmap_calls < 2u) {
		xsys_close(sctl_fd); return -2;
	}

	uint32_t scmd[2] = { 0x534f4333u, 0x4810e2e0u };
	uint32_t srep[6] = { 0u, 0u, 0u, 0u, 0u, 0u };
	if (xsys_write(sctl_fd, scmd, sizeof(scmd)) != 8 ||
	    xsys_read(sctl_fd, srep, sizeof(srep)) != 24 ||
	    srep[0] != 0x534f4321u || srep[1] != (0x4810e2e0u ^ 0x44300000u) ||
	    srep[2] != 4u || srep[3] != 335u) { xsys_close(sctl_fd); return -2; }
	xsys_close(sctl_fd);

	static const uint8_t k_flow4_uuid[16] = { 0x48,0x10,0x04,0x04,0x10,0x20,0x48,0x11,0x89,0x09,0xaa,0xbb,0xcc,0xdd,0x04,0x81 };
	static const uint8_t k_flow6_uuid[16] = { 0x48,0x10,0x06,0x06,0x30,0x40,0x48,0x12,0x89,0x09,0xee,0xff,0x11,0x22,0x06,0x81 };
	uint32_t v6_telem_rx[4] = { 0x36564444u, g_cdev_lo486, g_cdev_hi486, g_cdev_ext486 };
	uint32_t v6_telem_tx[4] = { 0x54564444u, g_comp486.gpt_slice_mask, g_ghdr486.gpt_hdr_crc32, g_ghdr486.pe_array_crc32 };
	uint32_t v4_telem_rx[4] = { 0x34564444u, g_slice29_xor486, g_hlth486.est_cpu_mhz, g_shm_fam_xor486 };
	uint32_t v4_telem_tx[4] = { 0x4f564444u, g_hlth486.healthy_cdevs, g_comp486.shm_region_count, g_hlth486.wdt_bark_ticks };

	int ctl_s = xsys_socket442(2, 2, 0);
	int ctl6  = xsys_socket442(30, 2, 0);
	if (ctl_s < 0 || ctl6 < 0) return -3;

	struct ifreq32_479 ifr;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); if (xsys_ioctl442(ctl_s, 0xc0206978u, &ifr) != 0) return -3;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); if (xsys_ioctl442(ctl_s, 0xc0206978u, &ifr) != 0) return -3;

	struct if_fake_req479 freq;
	struct ifdrv32_479 ifd;
	x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth3", 16u);
	x_strcopy(ifd.ifd_name, "feth2", 16u);
	ifd.ifd_cmd = 1u; ifd.ifd_len = sizeof(freq); ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu, &ifd) != 0) return -4;

	uint8_t k_peer_mac[6]; x_zero(k_peer_mac, 6u);
	if (if_up_only481(ctl_s, "feth3") != 0) return -4;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc020699eu, &ifr) != 0) return -4;
	memcpy(k_peer_mac, ((const uint8_t *)&ifr.ifr_ifru) + 2u, 6u);

	int nd_arp = bind_ndrv481("feth3", 0x0806u);
	int nd_ip4 = bind_ndrv481("feth3", 0x0800u);
	int nd_ip6 = bind_ndrv481("feth3", 0x86ddu);
	if (nd_arp < 0 || nd_ip4 < 0 || nd_ip6 < 0) return -4;

	struct sockaddr_in6_479 sa6_fsw, sa6_peer;
	x_zero(&sa6_fsw, sizeof(sa6_fsw));
	sa6_fsw.sin6_len = 28u; sa6_fsw.sin6_family = 30u; sa6_fsw.sin6_port = x_bswap16(48162u);
	sa6_fsw.sin6_addr[0] = 0xfdu; sa6_fsw.sin6_addr[2] = 0x04u; sa6_fsw.sin6_addr[3] = 0x81u; sa6_fsw.sin6_addr[15] = 0x02u;
	x_zero(&sa6_peer, sizeof(sa6_peer));
	sa6_peer.sin6_len = 28u; sa6_peer.sin6_family = 30u; sa6_peer.sin6_port = x_bswap16(48163u);
	sa6_peer.sin6_addr[0] = 0xfdu; sa6_peer.sin6_addr[2] = 0x04u; sa6_peer.sin6_addr[3] = 0x81u; sa6_peer.sin6_addr[15] = 0x03u;

	struct in6_aliasreq32_479 a6;
	x_zero(&a6, sizeof(a6)); x_strcopy(a6.ifra_name, "feth2", 16u);
	int prc6 = xsys_ioctl442(ctl6, 0xc078696eu, &a6);
	if (prc6 != 0 && prc6 != -17) return -5;
	{
		struct { char ifname[16]; uint32_t w[8]; } ondi;
		struct { char ifname[16]; uint32_t w[14]; } cndi;
		x_zero(&ondi, sizeof(ondi)); x_strcopy(ondi.ifname, "feth2", 16u);
		if (xsys_ioctl442(ctl6, 0xc030694cu, &ondi) != 0) return -5;
		x_zero(&cndi, sizeof(cndi)); x_strcopy(cndi.ifname, "feth2", 16u);
		cndi.w[5] = ondi.w[5] & ~0x200u;
		if (xsys_ioctl442(ctl6, 0xc0486957u, &cndi) != 0) return -5;
	}
	x_zero(&a6, sizeof(a6)); x_strcopy(a6.ifra_name, "feth2", 16u);
	a6.ifra_addr = sa6_fsw; a6.ifra_addr.sin6_port = 0u;
	a6.ifra_prefixmask.sin6_len = 28u; a6.ifra_prefixmask.sin6_family = 30u;
	for (uint32_t i = 0u; i < 8u; i++) a6.ifra_prefixmask.sin6_addr[i] = 0xffu;
	a6.ia6t_vltime = 0xffffffffu; a6.ia6t_pltime = 0xffffffffu;
	if (xsys_ioctl442(ctl6, 0x8078691au, &a6) != 0) return -5;
	if (if_config_ipv4_481(ctl_s, "feth2", 0x0a510002u) != 0) return -5;

	struct sockaddr_in479 sa4_fsw, sa4_peer;
	x_zero(&sa4_fsw, sizeof(sa4_fsw));
	sa4_fsw.sin_len = 16u; sa4_fsw.sin_family = 2u; sa4_fsw.sin_port = x_bswap16(48102u); sa4_fsw.sin_addr = x_bswap32(0x0a510002u);
	x_zero(&sa4_peer, sizeof(sa4_peer));
	sa4_peer.sin_len = 16u; sa4_peer.sin_family = 2u; sa4_peer.sin_port = x_bswap16(48103u); sa4_peer.sin_addr = x_bswap32(0x0a510003u);

	uint8_t arp_pkt[60], arp_rx[128], feth2_mac[6];
	x_zero(arp_pkt, sizeof(arp_pkt)); x_zero(feth2_mac, 6u);
	for (uint32_t i = 0u; i < 6u; i++) arp_pkt[i] = 0xffu;
	memcpy(arp_pkt + 6u, k_peer_mac, 6u);
	arp_pkt[12] = 0x08u; arp_pkt[13] = 0x06u; arp_pkt[15] = 0x01u; arp_pkt[16] = 0x08u;
	arp_pkt[18] = 6u; arp_pkt[19] = 4u; arp_pkt[21] = 0x01u;
	memcpy(arp_pkt + 22u, k_peer_mac, 6u); memcpy(arp_pkt + 28u, &sa4_peer.sin_addr, 4u); memcpy(arp_pkt + 38u, &sa4_fsw.sin_addr, 4u);
	if (xsys_write(nd_arp, arp_pkt, 60u) != 60) return -6;
	int got_mac = 0;
	for (uint32_t tries = 0u; tries < 6u; tries++) {
		struct pollfd479 apfd = { nd_arp, 0x0001, 0 };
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

	{
		uint8_t ns[86]; x_zero(ns, sizeof(ns));
		memcpy(ns, feth2_mac, 6u); memcpy(ns + 6u, k_peer_mac, 6u);
		ns[12] = 0x86u; ns[13] = 0xddu;
		uint8_t *ip6 = ns + 14u;
		ip6[0] = 0x60u; ip6[5] = 32u; ip6[6] = 58u; ip6[7] = 255u;
		memcpy(ip6 + 8u, sa6_peer.sin6_addr, 16u); memcpy(ip6 + 24u, sa6_fsw.sin6_addr, 16u);
		uint8_t *ic6 = ip6 + 40u;
		ic6[0] = 135u; memcpy(ic6 + 8u, sa6_fsw.sin6_addr, 16u);
		ic6[24] = 1u; ic6[25] = 1u; memcpy(ic6 + 26u, k_peer_mac, 6u);
		uint16_t c6 = ip6_l4_csum479(sa6_peer.sin6_addr, sa6_fsw.sin6_addr, 58u, ic6, 32u, 0);
		ic6[2] = (uint8_t)(c6 >> 8); ic6[3] = (uint8_t)(c6 & 0xffu);
		(void)xsys_write(nd_ip6, ns, sizeof(ns));
		send_nd6_na481(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
		struct pollfd479 dpfd = { nd_ip6, 0x0001, 0 };
		uint8_t drain[160];
		while (xsys_poll449(&dpfd, 1u, 60) == 1) (void)xsys_read(nd_ip6, drain, sizeof(drain));
	}

	struct sk_nxctl_init479 ninit;
	x_zero(&ninit, sizeof(ninit)); ninit.ni_version = 1u;
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -7;

	uint8_t nif_prov[16], nif_nx[16], fsw_prov[16], fsw_nx[16];
	x_zero(nif_prov, 16u); x_zero(nif_nx, 16u); x_zero(fsw_prov, 16u); x_zero(fsw_nx, 16u);
	x_zero(&g_nxreg479, sizeof(g_nxreg479));
	g_nxreg479.nxpreg_version = 1u;
	g_nxreg479.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg479.nxpreg_params.nxp_name, "msm_netif482", 64u);
	g_nxreg479.nxpreg_params.nxp_type = 2;
	if (xsys_nexus_register471(ctl_fd, &g_nxreg479, sizeof(g_nxreg479), nif_prov, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, nif_prov, 16u, nif_nx, 16u) != 0) return -8;

	struct sk_nx_spec_req479 nsr_nif, nsr_fsw;
	struct sk_nx_cfg_req479 ncr;
	x_zero(&nsr_nif, sizeof(nsr_nif)); x_strcopy(nsr_nif.nsr_u.nsru_name, "feth2", 64u);
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, nif_nx, 16u);
	ncr.nc_cmd = 0; ncr.nc_req_len = sizeof(nsr_nif); ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || !x_uuid_nonzero(nsr_nif.nsr_if_uuid)) return -8;

	x_zero(&g_nxreg479, sizeof(g_nxreg479));
	g_nxreg479.nxpreg_version = 1u;
	g_nxreg479.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg479.nxpreg_params.nxp_name, "msm_fsw482", 64u);
	g_nxreg479.nxpreg_params.nxp_type = 3;
	if (xsys_nexus_register471(ctl_fd, &g_nxreg479, sizeof(g_nxreg479), fsw_prov, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, fsw_prov, 16u, fsw_nx, 16u) != 0) return -9;

	x_zero(&nsr_fsw, sizeof(nsr_fsw)); memcpy(nsr_fsw.nsr_u.nsru_uuid, nif_nx, 16u); nsr_fsw.nsr_flags = 1u;
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 0; ncr.nc_req_len = sizeof(nsr_fsw); ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || !x_uuid_nonzero(nsr_fsw.nsr_if_uuid)) return -9;

	x_zero(&g_flow4_479, sizeof(g_flow4_479));
	g_flow4_479.nfr_nx_port = 0xffffu;
	memcpy(g_flow4_479.nfr_saddr, &sa4_fsw, sizeof(sa4_fsw));
	memcpy(g_flow4_479.nfr_daddr, &sa4_peer, sizeof(sa4_peer));
	g_flow4_479.nfr_ip_protocol = 17u; g_flow4_479.nfr_transport_protocol = 17u; g_flow4_479.nfr_flags = 0x0101u;
	memcpy(g_flow4_479.nfr_flow_uuid, k_flow4_uuid, 16u);
	g_flow4_479.nfr_epid = -1; g_flow4_479.nfr_flowadv_idx = 0xffffffffu;
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 20; ncr.nc_req_len = sizeof(g_flow4_479); ncr.nc_req = (uint32_t)&g_flow4_479;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || g_flow4_479.nfr_nx_port < 2u) return -10;

	x_zero(&g_flow6_479, sizeof(g_flow6_479));
	g_flow6_479.nfr_nx_port = 0xffffu;
	memcpy(g_flow6_479.nfr_saddr, &sa6_fsw, sizeof(sa6_fsw));
	memcpy(g_flow6_479.nfr_daddr, &sa6_peer, sizeof(sa6_peer));
	g_flow6_479.nfr_ip_protocol = 17u; g_flow6_479.nfr_transport_protocol = 17u; g_flow6_479.nfr_flags = 0x0101u;
	memcpy(g_flow6_479.nfr_flow_uuid, k_flow6_uuid, 16u);
	g_flow6_479.nfr_epid = -1; g_flow6_479.nfr_flowadv_idx = 0xffffffffu;
	ncr.nc_req = (uint32_t)&g_flow6_479;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || g_flow6_479.nfr_nx_port != g_flow4_479.nfr_nx_port) return -11;

	struct sk_ch_init479 ci;
	x_zero(&ci, sizeof(ci));
	ci.ci_version = 1u; ci.ci_ch_mode = 8u; ci.ci_ch_ring_id = 0xffffffffu;
	ci.ci_nx_port = g_flow4_479.nfr_nx_port; memcpy(ci.ci_nx_uuid, fsw_nx, 16u);
	ci.ci_key = (uint32_t)g_flow4_479.nfr_bind_key; ci.ci_key_len = 16u;
	int fsw_fd = xsys_channel_open471(&ci, sizeof(ci));
	if (fsw_fd < 0 || ci.ci_guard == 0ull) return -12;

	x_zero(&g_info_479, sizeof(g_info_479));
	if (xsys_channel_get_info471(fsw_fd, &g_info_479, sizeof(g_info_479)) != 0 || g_info_479.cinfo_mem_base == 0u) return -13;

	struct sk_csm479 *csm = (struct sk_csm479 *)(g_info_479.cinfo_mem_base + g_info_479.cinfo_schema_offset);
	struct sk_ring479 *tx_r = (struct sk_ring479 *)((uint32_t)csm + csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc479 *tx_sd = (struct sk_slot_desc479 *)((uint32_t)csm + csm->csm_ring_ofs[0].sd_off);
	struct sk_ring479 *rx_r = (struct sk_ring479 *)((uint32_t)csm + csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc479 *rx_sd = (struct sk_slot_desc479 *)((uint32_t)csm + csm->csm_ring_ofs[1].sd_off);
	struct sk_ring479 *al_r = (struct sk_ring479 *)((uint32_t)csm + csm->csm_ring_ofs[2].ring_off);
	struct sk_slot_desc479 *al_sd = (struct sk_slot_desc479 *)((uint32_t)csm + csm->csm_ring_ofs[2].sd_off);
	struct sk_ring479 *fr_r = (struct sk_ring479 *)((uint32_t)csm + csm->csm_ring_ofs[3].ring_off);
	struct sk_slot_desc479 *fr_sd = (struct sk_slot_desc479 *)((uint32_t)csm + csm->csm_ring_ofs[3].sd_off);

	uint8_t l2_v6[78]; x_zero(l2_v6, sizeof(l2_v6));
	memcpy(l2_v6, feth2_mac, 6u); memcpy(l2_v6 + 6u, k_peer_mac, 6u);
	l2_v6[12] = 0x86u; l2_v6[13] = 0xddu;
	uint8_t *ip6_in = l2_v6 + 14u;
	ip6_in[0] = 0x60u; ip6_in[5] = 24u; ip6_in[6] = 17u; ip6_in[7] = 64u;
	memcpy(ip6_in + 8u, sa6_peer.sin6_addr, 16u); memcpy(ip6_in + 24u, sa6_fsw.sin6_addr, 16u);
	ip6_in[40] = (uint8_t)(48163u >> 8); ip6_in[41] = (uint8_t)(48163u & 0xffu);
	ip6_in[42] = (uint8_t)(48162u >> 8); ip6_in[43] = (uint8_t)(48162u & 0xffu);
	ip6_in[45] = 24u;
	memcpy(ip6_in + 48u, v6_telem_rx, 16u);
	uint16_t u6_ics = ip6_l4_csum479(sa6_peer.sin6_addr, sa6_fsw.sin6_addr, 17u, ip6_in + 40u, 24u, 1);
	ip6_in[46] = (uint8_t)(u6_ics >> 8); ip6_in[47] = (uint8_t)(u6_ics & 0xffu);
	if (xsys_write(nd_ip6, l2_v6, sizeof(l2_v6)) != (int)sizeof(l2_v6)) return -14;
	struct pollfd479 p6 = { fsw_fd, 0x0001, 0 };
	if (xsys_poll449(&p6, 1u, 3000) != 1 || xsys_channel_sync471(fsw_fd, 1, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -14;
	{
		uint32_t r_idx = rx_r->ring_head;
		uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
		struct sk_upacket479 *rpkt = (struct sk_upacket479 *)((uint32_t)rx_r + rx_r->ring_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
		const uint8_t *rbuf = (const uint8_t *)((uint32_t)rx_r + rx_r->ring_def_buf_base + rpkt->pkt_qum.qum_buf[0].__bidx * rx_r->ring_def_buf_size + rpkt->pkt_qum.qum_buf[0].__doff);
		if (rpkt->pkt_qum.qum_com.__q_len < 64u || (rbuf[0] >> 4) != 6u || !x_memeq(rbuf + 48u, v6_telem_rx, 16u)) return -14;
		rx_sd[r_idx].sd_flags = 0u; rx_sd[r_idx].sd_md_idx = 0xffffffffu;
		rx_r->ring_head = (r_idx + 1u == rx_r->ring_num_slots) ? 0u : (r_idx + 1u);
		if (xsys_channel_sync471(fsw_fd, 1, 0u) != 0) return -14;
		uint32_t f_idx = fr_r->ring_head;
		fr_sd[f_idx].sd_md_idx = rx_md_idx; fr_sd[f_idx].sd_flags = 1u; fr_sd[f_idx].sd_len = 0u;
		fr_r->ring_head = (f_idx + 1u == fr_r->ring_num_slots) ? 0u : (f_idx + 1u);
		if (xsys_channel_sync471(fsw_fd, 2, 2u) != 0) return -14;
	}

	if (send_tx_v6_upp481(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_479.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, v6_telem_tx) != 0) return -15;
	int got_v6_out = 0;
	for (uint32_t attempt = 0u; attempt < 2u && !got_v6_out; attempt++) {
		for (uint32_t k = 0u; k < 10u; k++) {
			struct pollfd479 np6 = { nd_ip6, 0x0001, 0 };
			if (xsys_poll449(&np6, 1u, 400) != 1) break;
			uint8_t rx_b[192]; x_zero(rx_b, sizeof(rx_b));
			int ln = xsys_read(nd_ip6, rx_b, sizeof(rx_b));
			if (ln >= 78 && rx_b[12] == 0x86u && rx_b[13] == 0xddu) {
				if (rx_b[20] == 58u && rx_b[54] == 135u) {
					send_nd6_na481(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
					continue;
				}
				if (rx_b[20] == 17u && x_memeq(rx_b + 62u, v6_telem_tx, 16u)) {
					got_v6_out = 1;
					break;
				}
			}
		}
		if (!got_v6_out && attempt == 0u) {
			send_nd6_na481(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
			if (send_tx_v6_upp481(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_479.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, v6_telem_tx) != 0) return -15;
		}
	}
	if (!got_v6_out) return -15;

	uint8_t l2_v4[60]; x_zero(l2_v4, sizeof(l2_v4));
	memcpy(l2_v4, feth2_mac, 6u); memcpy(l2_v4 + 6u, k_peer_mac, 6u);
	l2_v4[12] = 0x08u; l2_v4[13] = 0x00u;
	uint8_t *ip4_in = l2_v4 + 14u;
	ip4_in[0] = 0x45u; ip4_in[3] = 44u; ip4_in[4] = 0x48u; ip4_in[5] = 0x14u; ip4_in[8] = 64u; ip4_in[9] = 17u;
	memcpy(ip4_in + 12u, &sa4_peer.sin_addr, 4u); memcpy(ip4_in + 16u, &sa4_fsw.sin_addr, 4u);
	uint16_t i4cs = ipv4_csum479(ip4_in, 20u);
	ip4_in[10] = (uint8_t)(i4cs >> 8); ip4_in[11] = (uint8_t)(i4cs & 0xffu);
	ip4_in[20] = (uint8_t)(48103u >> 8); ip4_in[21] = (uint8_t)(48103u & 0xffu);
	ip4_in[22] = (uint8_t)(48102u >> 8); ip4_in[23] = (uint8_t)(48102u & 0xffu);
	ip4_in[25] = 24u;
	memcpy(ip4_in + 28u, v4_telem_rx, 16u);
	uint16_t u4cs = udp4_csum479(sa4_peer.sin_addr, sa4_fsw.sin_addr, ip4_in + 20u, 24u);
	ip4_in[26] = (uint8_t)(u4cs >> 8); ip4_in[27] = (uint8_t)(u4cs & 0xffu);
	if (xsys_write(nd_ip4, l2_v4, 60u) != 60) return -16;
	struct pollfd479 p4 = { fsw_fd, 0x0001, 0 };
	if (xsys_poll449(&p4, 1u, 3000) != 1 || xsys_channel_sync471(fsw_fd, 1, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -16;
	{
		uint32_t r_idx = rx_r->ring_head;
		uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
		struct sk_upacket479 *rpkt = (struct sk_upacket479 *)((uint32_t)rx_r + rx_r->ring_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
		const uint8_t *rbuf = (const uint8_t *)((uint32_t)rx_r + rx_r->ring_def_buf_base + rpkt->pkt_qum.qum_buf[0].__bidx * rx_r->ring_def_buf_size + rpkt->pkt_qum.qum_buf[0].__doff);
		if (rpkt->pkt_qum.qum_com.__q_len < 44u || (rbuf[0] >> 4) != 4u || !x_memeq(rbuf + 28u, v4_telem_rx, 16u)) return -16;
		rx_sd[r_idx].sd_flags = 0u; rx_sd[r_idx].sd_md_idx = 0xffffffffu;
		rx_r->ring_head = (r_idx + 1u == rx_r->ring_num_slots) ? 0u : (r_idx + 1u);
		(void)xsys_channel_sync471(fsw_fd, 1, 0u);
		uint32_t f_idx = fr_r->ring_head;
		fr_sd[f_idx].sd_md_idx = rx_md_idx; fr_sd[f_idx].sd_flags = 1u; fr_sd[f_idx].sd_len = 0u;
		fr_r->ring_head = (f_idx + 1u == fr_r->ring_num_slots) ? 0u : (f_idx + 1u);
		(void)xsys_channel_sync471(fsw_fd, 2, 2u);
	}

	if (send_tx_v4_upp481(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_479.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, v4_telem_tx) != 0) return -17;
	struct pollfd479 np4 = { nd_ip4, 0x0001, 0 };
	if (xsys_poll449(&np4, 1u, 300) != 1) {
		struct pollfd479 ar_p = { nd_arp, 0x0001, 0 };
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
		if (send_tx_v4_upp481(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_479.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, v4_telem_tx) != 0) return -17;
	}
	int got_v4_out = 0;
	for (uint32_t k = 0u; k < 6u; k++) {
		np4.fd = nd_ip4; np4.events = 0x0001; np4.revents = 0;
		if (xsys_poll449(&np4, 1u, 1200) != 1) break;
		uint8_t rx_b[160]; x_zero(rx_b, sizeof(rx_b));
		int ln = xsys_read(nd_ip4, rx_b, sizeof(rx_b));
		if (ln >= 58 && rx_b[12] == 0x08u && rx_b[13] == 0x00u && rx_b[23] == 17u && x_memeq(rx_b + 42u, v4_telem_tx, 16u)) {
			got_v4_out = 1;
			break;
		}
	}
	if (!got_v4_out) return -18;
	*out_pkts = 4u;

	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 21; ncr.nc_req_len = sizeof(g_flow6_479); ncr.nc_req = (uint32_t)&g_flow6_479;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -19;
	ncr.nc_req = (uint32_t)&g_flow4_479;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -19;
	if (xsys_guarded_close(fsw_fd, &ci.ci_guard) != 0) return -19;

	memcpy(ncr.nc_nx_uuid, fsw_nx, 16u); ncr.nc_cmd = 1; ncr.nc_req_len = sizeof(nsr_fsw); ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -20;
	memcpy(ncr.nc_nx_uuid, nif_nx, 16u); ncr.nc_cmd = 1; ncr.nc_req_len = sizeof(nsr_nif); ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -20;

	if (xsys_nexus_destroy471(ctl_fd, fsw_nx, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, fsw_prov, 16u) != 0 ||
	    xsys_nexus_destroy471(ctl_fd, nif_nx, 16u) != 0 ||
	    xsys_nexus_deregister471(ctl_fd, nif_prov, 16u) != 0 ||
	    xsys_guarded_close(ctl_fd, &ninit.ni_guard) != 0) return -21;

	struct in6_ifreq32_479 dif6;
	x_zero(&dif6, sizeof(dif6)); x_strcopy(dif6.ifr_name, "feth2", 16u); dif6.ifr_addr = a6.ifra_addr;
	(void)xsys_ioctl442(ctl6, 0x81206919u, &dif6);
	xsys_close(nd_ip6); xsys_close(nd_ip4); xsys_close(nd_arp);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	xsys_close(ctl6); xsys_close(ctl_s);
	return 0;
}



static int query_sysctl_u32_481(const char *sub, uint32_t *out_v) {
	char full[44];
	x_strcopy(full, "hw.msm8909.", 12u);
	x_strcopy(full + 11u, sub, 32u);
	uint32_t v = 0u, sz = 4u;
	if (xsys_sysctlbyname464(full, x_strlen(full), &v, &sz, (const void *)0, 0u) != 0 || sz != 4u) return -1;
	*out_v = v;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor479 != 3u) return 0x71;
	if (argc < 2 || !x_streq(argv[1], "--gpt29-486")) return 0x72;
	uint32_t tk = xsys_task_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	if (tk == 0u || hs == 0u || rp == 0u || xsys_getpid() <= 2) return 0x73;
	x_zero(&g_sfs479, sizeof(g_sfs479));
	if (xsys_statfs64("/", &g_sfs479) != 0 || (g_sfs479.f_blocks - g_sfs479.f_bfree) != 335ull) return 0x74;

	/* Stage 1: All 16/16 hw.msm8909.* Sysctls (77/77 Drivers + 29/29 Mounted GPT Slices + 4 ext4 Mounts) */
	{
		static const struct { const char *name; uint32_t minv; uint32_t maxv; } k_sys[16] = {
			{ "dtb_nodes_enabled",   325u,        325u        },
			{ "dtb_nodes_bound",     325u,        325u        },
			{ "drv_families_bound",  168u,        168u        },
			{ "spmi_channels",       64u,         256u        },
			{ "hw_cdevs_count",      77u,         128u        },
			{ "mpm_sleep_ticks",     1u,          0xffffffffu },
			{ "est_cpu_mhz",         100u,        2400u       },
			{ "subsys_covered_mask", 0x0003ffffu, 0x0003ffffu },
			{ "wdt_bark_ticks",      1u,          0xffffffffu },
			{ "pon_reason",          0x00010000u, 0xffffffffu },
			{ "cdevs_healthy_count", 77u,         128u        },
			{ "cdev_mmap_calls",     0u,          100000u     },
			{ "evring_events",       1u,          100000u     },
			{ "gpt_partitions",      29u,         29u         },
			{ "ext4_mounts",         4u,          4u          },
			{ "gpt_slices_mounted",  29u,         29u         }
		};
		for (uint32_t i = 0u; i < 16u; i++) {
			uint32_t v = 0u;
			if (query_sysctl_u32_481(k_sys[i].name, &v) != 0 || v < k_sys[i].minv || v > k_sys[i].maxv) return 0x75;
		}
	}

	int kq_main = xsys_kqueue();
	if (kq_main < 0) return 0x76;

	/* Stage 2: All 13 Newly Completed Darwin eMMC GPT Slice Character Devices (/dev/rdisk0s17..s29 -> 29/29 Complete!) */
	g_slice29_xor486 = 0u;
	for (uint32_t s = 0u; s < 13u; s++) {
		char sp_m[20];
		build_slice_path486(17u + s, sp_m);
		int fd = xsys_open(sp_m, 0u, 0u);
		if (fd < 0) { xsys_close(kq_main); return 0x77; }
		struct pollfd479 pfd = { fd, 0x0001, 0 };
		struct pollfd479 pfd_w = { fd, 0x0004, 0 };
		uint32_t bsz = 0u;
		uint64_t bcnt = 0ull;
		struct msm_gpt_slice_info484 si;
		x_zero(&si, sizeof(si));
		uint8_t sbuf[64];
		x_zero(sbuf, sizeof(sbuf));
		int ok = (xsys_poll449(&pfd, 1u, 0) == 1 && pfd.revents == 0x0001 &&
		          xsys_poll449(&pfd_w, 1u, 0) == 1 && pfd_w.revents == 0x0020 &&
		          check_fd_kq_read486(kq_main, fd, 1) == 0 &&
		          xsys_ioctl442(fd, MSM_DKIOCGETBLOCKSIZE, &bsz) == 0 && bsz == 512u &&
		          xsys_ioctl442(fd, MSM_DKIOCGETBLOCKCOUNT, &bcnt) == 0 && bcnt == (uint64_t)k_slices13_486[s].exp_secs &&
		          xsys_ioctl442(fd, MSM_IOC_GPT_SLICE_INFO, &si) == 0 &&
		          si.magic == MSM_GPT_SLICE_MAGIC && si.slice_minor == (17u + s) &&
		          si.total_gpt_parts == 29u && si.first_lba == k_slices13_486[s].exp_lba &&
		          si.sector_count == k_slices13_486[s].exp_secs &&
		          x_streq(si.part_name, k_slices13_486[s].pname) &&
		          xsys_pread467(fd, sbuf, 64u, 0ull) == 64);
		if (ok) {
			uint32_t hw = (uint32_t)sbuf[0] | ((uint32_t)sbuf[1] << 8) | ((uint32_t)sbuf[2] << 16) | ((uint32_t)sbuf[3] << 24);
			if (hw != si.hdr_magic_word) ok = 0;
			if (k_slices13_486[s].must_magic != 0u && hw != k_slices13_486[s].must_magic) ok = 0;
			g_slice29_xor486 ^= hw ^ (si.first_lba << (s & 7u));
		}
		/* Exact 1024-byte (2-sector) EOF boundary isolation on /dev/rdisk0s23 ("fsc") + read-only guard */
		if (ok && (s == 6u || s == 12u)) {
			if (xsys_pread467(fd, sbuf, 16u, (uint64_t)si.sector_count * 512ull) != 0 ||
			    xsys_write(fd, sbuf, 16u) >= 0) ok = 0;
		}
		xsys_close(fd);
		if (!ok) { xsys_close(kq_main); return 0x78; }
	}
	/* Out-of-range minor 30 does not exist */
	{
		if (xsys_open("/dev/rdisk0s30", 0u, 0u) >= 0) { xsys_close(kq_main); return 0x78; }
	}

	/* Stage 3: Full 77/77 Kernel Catalog Sweep (lo=0xffffffff, hi=0xffffffff, ext=0x1fff, 77/77 ioctl + 76/77 MMAP_SHM) */
	int soc_fd = xsys_open("/dev/soc0", 0u, 0u);
	if (soc_fd < 0) { xsys_close(kq_main); return 0x79; }
	g_cdev_lo486 = 0u; g_cdev_hi486 = 0u; g_cdev_ext486 = 0u;
	uint32_t mmap_cap_cnt = 0u, sdev_kind_mask = 0u;
	for (uint32_t idx = 0u; idx < 77u; idx++) {
		struct msm_cdev_catalog_entry484 cat;
		x_zero(&cat, sizeof(cat));
		cat.cdev_index = idx;
		if (xsys_ioctl442(soc_fd, MSM_IOC_CDEV_CATALOG, &cat) != 0 ||
		    cat.magic != MSM_CDEV_CAT_MAGIC || cat.dev_path[0] != '/' ||
		    (cat.caps_flags & 0x07u) != 0x07u) {
			xsys_close(soc_fd); xsys_close(kq_main); return 0x7a;
		}
		if ((cat.caps_flags & 0x20u) != 0u) mmap_cap_cnt++;
		int is_rw = (idx == 34u) ? 1 : 0;
		int dfd = xsys_open(cat.dev_path, is_rw ? 2u : 0u, 0u);
		if (dfd < 0) { xsys_close(soc_fd); xsys_close(kq_main); return 0x7b; }
		struct pollfd479 pfd = { dfd, (int16_t)(is_rw ? 0x0005 : 0x0001), 0 };
		int exp_rev = is_rw ? 0x0005 : 0x0001;
		int ok = (xsys_poll449(&pfd, 1u, 0) == 1 && pfd.revents == exp_rev &&
		          check_fd_kq_read486(kq_main, dfd, is_rw ? 2 : 0) == 0);
		if (ok && cat.ioctl_cmd != 0u) {
			uint32_t ibuf[24];
			x_zero(ibuf, sizeof(ibuf));
			if (xsys_ioctl442(dfd, cat.ioctl_cmd, ibuf) != 0 || ibuf[0] != cat.sample_magic) ok = 0;
		} else if (ok) {
			struct msm_standalone_cdev_info486 sdi;
			x_zero(&sdi, sizeof(sdi));
			if (xsys_ioctl442(dfd, MSM_IOC_STANDALONE_INFO, &sdi) != 0 ||
			    sdi.magic != MSM_STANDALONE_MAGIC || sdi.total_cdevs < 77u ||
			    sdi.mmap_capable_cdevs < 76u || sdi.dev_kind > 7u ||
			    (sdi.live_words[0] | sdi.live_words[1] | sdi.live_words[2] | sdi.live_words[3]) == 0u) {
				ok = 0;
			} else {
				uint32_t exp_reg = (idx == 33u) ? 0u : ((idx == 34u) ? 2u : 3u);
				if (sdi.mmap_region_id != exp_reg) ok = 0;
				sdev_kind_mask |= (1u << sdi.dev_kind);
			}
		}
		xsys_close(dfd);
		if (!ok) { xsys_close(soc_fd); xsys_close(kq_main); return 0x7c; }
		if (idx < 32u)      g_cdev_lo486  |= (1u << idx);
		else if (idx < 64u) g_cdev_hi486  |= (1u << (idx - 32u));
		else                g_cdev_ext486 |= (1u << (idx - 64u));
	}
	xsys_close(kq_main);
	if (mmap_cap_cnt != 76u || sdev_kind_mask != 0xffu ||
	    g_cdev_lo486 != 0xffffffffu || g_cdev_hi486 != 0xffffffffu || g_cdev_ext486 != 0x00001fffu) {
		xsys_close(soc_fd); return 0x7d;
	}

	/* Stage 4: 4-Volume ext4 Per-Vol Telemetry + All 5 Zero-Copy VCHR SYS_mmap Pages (including vfs_shm @ offset 4096) */
	{
		static const char * const k_vdirs[4] = { "/system/bin", "/persist", "/cache/recovery", "/userdata/media" };
		for (uint32_t d = 0u; d < 4u; d++) {
			int dfd = xsys_open(k_vdirs[d], 0u, 0u);
			if (dfd < 0) { xsys_close(soc_fd); return 0x7e; }
			uint8_t dbuf[512];
			x_zero(dbuf, sizeof(dbuf));
			int32_t dbase = 0;
			int dn = xsys_getdirentries468(dfd, dbuf, sizeof(dbuf), &dbase);
			xsys_close(dfd);
			if (dn <= 0) { xsys_close(soc_fd); return 0x7e; }
		}

		/* Map Region 4 (gpt_shm @ off 0) & Region 5 (vfs_shm @ off 4096) via /dev/rdisk0s29 ("config", minor 29) */
		char sp29[20]; build_slice_path486(29u, sp29);
		int s29fd = xsys_open(sp29, 0u, 0u);
		if (s29fd < 0) { xsys_close(soc_fd); return 0x7f; }
		if (e2e_mmap_cdev_off486(s29fd, 4096u, 1u, 1u, 8192u) != 0xffffffffu) { xsys_close(s29fd); xsys_close(soc_fd); return 0x7f; }
		uint32_t gpt_va = e2e_mmap_cdev(s29fd, 4096u, 1u, 1u);
		uint32_t vfs_va = e2e_mmap_cdev_off486(s29fd, 4096u, 1u, 1u, 4096u);
		xsys_close(s29fd);
		if (gpt_va == 0u || gpt_va >= 0xfffff000u || vfs_va == 0u || vfs_va >= 0xfffff000u) {
			if (gpt_va != 0u && gpt_va < 0xfffff000u) (void)xsys_munmap(gpt_va, 4096u);
			if (vfs_va != 0u && vfs_va < 0xfffff000u) (void)xsys_munmap(vfs_va, 4096u);
			xsys_close(soc_fd); return 0x7f;
		}
		const volatile struct msm_gpt_mmap_hdr484 *gh = (const volatile struct msm_gpt_mmap_hdr484 *)gpt_va;
		const struct msm_gpt_part_entry484 *garr = (const struct msm_gpt_part_entry484 *)(gpt_va + 64u);
		uint32_t sm_mask = 0u;
		for (uint32_t p = 0u; p < 29u; p++) {
			if (garr[p].slice_minor >= 1u && garr[p].slice_minor <= 29u && (garr[p].flags & 2u) != 0u) {
				sm_mask |= (1u << (garr[p].slice_minor - 1u));
			}
		}
		int g_ok = (gh->magic == MSM_GPT_MMAP_MAGIC && gh->version >= 486u &&
		            gh->valid_partitions == 29u && gh->slice_cdevs >= 29u &&
		            gh->shm_region_count >= 5u && sm_mask == 0x1fffffffu);
		(void)xsys_munmap(gpt_va, 4096u);

		/* Cross-map Region 5 (vfs_shm @ off 4096) via /dev/soc0 as well & verify live 4-vol ops + 77-cdev table */
		uint32_t vfs_va2 = e2e_mmap_cdev_off486(soc_fd, 4096u, 1u, 1u, 4096u);
		if (vfs_va2 != 0u && vfs_va2 < 0xfffff000u) (void)xsys_munmap(vfs_va2, 4096u);
		else g_ok = 0;

		const volatile struct msm_vfs_mmap_hdr486 *vh = (const volatile struct msm_vfs_mmap_hdr486 *)vfs_va;
		const struct msm_vfs_vol_slot486 *vslots = (const struct msm_vfs_vol_slot486 *)(vfs_va + 64u);
		const struct msm_cdev77_slot486  *cslots = (const struct msm_cdev77_slot486 *)(vfs_va + 256u);
		int v_ok = (g_ok && vh->magic == MSM_VFS_MMAP_MAGIC && vh->version >= 486u &&
		            vh->total_cdevs >= 77u && vh->mmap_capable_cdevs >= 76u &&
		            vh->shm_region_count >= 5u && vh->gpt_slices_total >= 29u &&
		            vh->gpt_slices_bound_mask == 0x1fffffffu &&
		            vh->cdev_lo_mask == 0xffffffffu && vh->cdev_hi_mask == 0xffffffffu &&
		            (vh->cdev_ext_mask & 0x00001fffu) == 0x00001fffu &&
		            vh->ext4_mounted_vols == 4u && vh->ext4_vol_mask == 0x0fu &&
		            vh->vfs_mmap_calls >= 2u &&
		            vslots[0].block_size == 4096u && vslots[0].live_vfs_ops > 0u &&
		            vslots[1].block_size == 4096u && vslots[1].live_vfs_ops > 0u &&
		            vslots[2].block_size == 4096u && vslots[2].live_vfs_ops > 0u &&
		            vslots[3].block_size == 4096u && vslots[3].live_vfs_ops > 0u &&
		            cslots[64].minor_or_kind == 0x211u && cslots[76].minor_or_kind == 0x21du &&
		            cslots[76].sample_magic == MSM_GPT_SLICE_MAGIC);
		(void)xsys_munmap(vfs_va, 4096u);
		if (!v_ok) { xsys_close(soc_fd); return 0x80; }

		struct msm_drv_complete77_486 c77;
		x_zero(&c77, sizeof(c77));
		if (xsys_ioctl442(soc_fd, MSM_IOC_DRV_COMP77, &c77) != 0 ||
		    c77.magic != MSM_DRV_COMP77_MAGIC || c77.total_cdevs < 77u ||
		    c77.ioctl_capable_cdevs < 77u || c77.mmap_capable_cdevs < 76u ||
		    c77.gpt_bound_slices < 29u || c77.gpt_slice_mask != 0x1fffffffu ||
		    (c77.cdev_ext_mask & 0x00001fffu) != 0x00001fffu) {
			xsys_close(soc_fd); return 0x81;
		}

		/* Map Region 3 (ev_shm) + Region 1 (soc_shm) + Region 2 (fb0_shm y=300..318, 0xf81f, req_seq=0x4861) */
		int d0fd = xsys_open("/dev/rdisk0", 0u, 0u);
		if (d0fd < 0) { xsys_close(soc_fd); return 0x81; }
		uint32_t ev_va = e2e_mmap_cdev(d0fd, 4096u, 1u, 1u);
		xsys_close(d0fd);
		if (ev_va == 0u || ev_va >= 0xfffff000u || *(const volatile uint32_t *)ev_va != MSM_EVRING_MMAP_MAGIC) {
			if (ev_va != 0u && ev_va < 0xfffff000u) (void)xsys_munmap(ev_va, 4096u);
			xsys_close(soc_fd); return 0x81;
		}
		(void)xsys_munmap(ev_va, 4096u);

		uint32_t soc_va = e2e_mmap_cdev(soc_fd, 4096u, 1u, 1u);
		if (soc_va == 0u || soc_va >= 0xfffff000u) { xsys_close(soc_fd); return 0x82; }
		const volatile struct msm_soc_mmap_hdr484 *sh = (const volatile struct msm_soc_mmap_hdr484 *)soc_va;
		const volatile uint32_t *fsamp = (const volatile uint32_t *)(soc_va + 256u);
		const volatile uint32_t *cmags_all = (const volatile uint32_t *)(soc_va + 1024u);
		if (sh->magic != MSM_SHM_TELEM_MAGIC || sh->version < 486u ||
		    sh->total_cdevs < 77u || sh->healthy_cdevs < 77u ||
		    cmags_all[64] != MSM_GPT_SLICE_MAGIC || cmags_all[76] != MSM_GPT_SLICE_MAGIC) {
			(void)xsys_munmap(soc_va, 4096u); xsys_close(soc_fd); return 0x82;
		}
		g_shm_fam_xor486 = 0u;
		for (uint32_t f = 0u; f < 168u; f++) {
			struct msm_drv_fam_info479 fi;
			x_zero(&fi, sizeof(fi));
			fi.index = f;
			if (xsys_ioctl442(soc_fd, MSM_IOC_DRV_QUERY_FAM, &fi) != 0 || fi.hw_sample_val != fsamp[f]) {
				(void)xsys_munmap(soc_va, 4096u); xsys_close(soc_fd); return 0x82;
			}
			g_shm_fam_xor486 ^= fsamp[f] ^ (fi.node_count << (f & 15u));
		}

		int fbrw = xsys_open("/dev/fb0", 2u, 0u);
		if (fbrw < 0) { (void)xsys_munmap(soc_va, 4096u); xsys_close(soc_fd); return 0x83; }
		uint32_t fb_va = e2e_mmap_cdev(fbrw, 4096u, 3u, 1u);
		xsys_close(fbrw);
		if (fb_va == 0u || fb_va >= 0xfffff000u) { (void)xsys_munmap(soc_va, 4096u); xsys_close(soc_fd); return 0x83; }
		volatile struct msm_fb0_mmap_hdr484 *fbh = (volatile struct msm_fb0_mmap_hdr484 *)fb_va;
		uint32_t fb_before = fbh->fb_writes;
		fbh->req_y0 = 300u;
		fbh->req_y1 = 318u;
		fbh->req_rgb565 = 0xf81fu;
		__atomic_store_n(&fbh->req_seq, 0x4861u, __ATOMIC_RELEASE);

		struct msm_iomap_stats484 rst;
		x_zero(&rst, sizeof(rst));
		if (xsys_ioctl442(soc_fd, MSM_IOC_SHM_REFRESH, &rst) != 0 ||
		    rst.magic != MSM_IOMAP_STATS_MAGIC || rst.fb0_ack_seq != 0x4861u ||
		    rst.mmap_capable_cdevs < 76u || fbh->ack_seq != 0x4861u ||
		    fbh->last_rgb565 != 0xf81fu || fbh->fb_writes <= fb_before ||
		    rst.fam_xor_40 != g_shm_fam_xor486) {
			(void)xsys_munmap(fb_va, 4096u); (void)xsys_munmap(soc_va, 4096u); xsys_close(soc_fd); return 0x83;
		}
		(void)xsys_munmap(fb_va, 4096u);
		(void)xsys_munmap(soc_va, 4096u);
	}
	xsys_close(soc_fd);

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(300u, 318u, 0xf81fu, &fb_hash) != 0 || fb_hash == 0u) return 0x84;

	/* Stage 5: 4-Core Cortex-A7 SMP Concurrent vfs_shm (offset 4096) + s17..s26 + /persist ext4 pread + bsdthread */
	__atomic_store_n(&g_wq_drv_ok479, 0u, __ATOMIC_SEQ_CST);
	__atomic_store_n(&g_plug_xor479, 0u, __ATOMIC_SEQ_CST);
	uint32_t img_before = xsys_dyld_image_count();
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u || xsys_dyld_image_count() != (img_before + 1u)) return 0x85;
	g_plug_fn479 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn479 == 0u || xsys_dispatch_wq_init() != 0) return 0x85;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker486, (uint32_t)&g_slots479[s], 1u) != 0) return 0x86;
	}
	for (uint32_t spin = 0u; spin < 200000u && xsys_wq_done_count() < 4u; spin++) xsys_swtch_pri();
	if (xsys_wq_done_count() < 4u || g_plug_xor479 == 0u || __atomic_load_n(&g_wq_drv_ok479, __ATOMIC_SEQ_CST) != 0x0fu) return 0x86;
	if (xsys_dlclose(ph) != 0 || xsys_dyld_image_count() != img_before) return 0x86;

	__atomic_store_n(&g_bthr_magic486, 0u, __ATOMIC_SEQ_CST);
	uint32_t bstack_top = ((uint32_t)&g_bthr_stk486[256]) & ~15u;
	uint32_t brc = (uint32_t)xsys_bsdthread_create474((void *)((uint32_t)&bthr_entry486 & ~1u), (void *)0x86u, (void *)bstack_top, (void *)0, 0x01000000u);
	if (brc == 0u || brc >= 0xfffff000u) return 0x87;
	for (uint32_t sp = 0u; sp < 100000u && __atomic_load_n(&g_bthr_magic486, __ATOMIC_SEQ_CST) == 0u; sp++) xsys_swtch_pri();
	if ((__atomic_load_n(&g_bthr_magic486, __ATOMIC_SEQ_CST) & 0xffff00u) != 0x486b00u) return 0x87;

	/* Stage 6: PF_SYSTEM socctl opt=9..14 (77-Driver Complete + 5-SHM + 29-Slice GPT) + Skywalk Flowswitch */
	uint32_t sky_pkts = 0u;
	int nrc = run_e2e_network_telem481(&sky_pkts);
	if (nrc != 0) return 0xc0 - nrc;
	if (sky_pkts != 4u) return 0x88;

	/* Stage 7: Guarded Mach Port + Out-of-Line bplist00 XPC 57-App / 77-Driver / 29-Slice Report ("GA486") */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u, 8u, 0x4860cafeu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4861;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)xsys_getpid();
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4862 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 9u || !x_memeq(sptr, "ALL29_486", 9u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv479 kvs[6];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "hw_cdevs";   kvs[0].vtype = 1u; kvs[0].u64_val = 77ull;
	kvs[1].key = "ext_mask";   kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)g_cdev_ext486;
	kvs[2].key = "gpt_slices"; kvs[2].vtype = 1u; kvs[2].u64_val = (uint64_t)g_comp486.gpt_bound_slices;
	kvs[3].key = "shm_pages";  kvs[3].vtype = 1u; kvs[3].u64_val = (uint64_t)g_comp486.shm_region_count;
	kvs[4].key = "status";     kvs[4].vtype = 2u; kvs[4].ptr_val = "GA486"; kvs[4].ptr_len = 5u;
	kvs[5].key = "wq_xor";     kvs[5].vtype = 1u; kvs[5].u64_val = (uint64_t)g_plug_xor479;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 6u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4863;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4864) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, hs);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0xa4;
}
