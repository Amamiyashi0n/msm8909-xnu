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


static struct sk_nxprov_reg479 g_nxreg479;
static struct sk_nx_flow_req479 g_flow4_479;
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





static volatile uint32_t g_wq_drv_ok479 = 0u;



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

#define MSM_CHG_SAMPLE_MAGIC     0x30474843u
#define MSM_TMALARM_SAMPLE_MAGIC 0x4c414d54u
#define MSM_PMPIN_SAMPLE_MAGIC   0x4e504d50u
#define MSM_MDSS_SAMPLE_MAGIC    0x5353444du
#define MSM_SMEM_SAMPLE_MAGIC    0x4d454d53u
#define MSM_LPM_SAMPLE_MAGIC     0x304d504cu
#define MSM_FM_SAMPLE_MAGIC      0x52494d46u
#define MSM_ADSP_SAMPLE_MAGIC    0x50534441u
#define MSM_CAMSENS_SAMPLE_MAGIC 0x534d4143u
#define MSM_ION_SAMPLE_MAGIC     0x304e4f49u
#define MSM_CPUFREQ_SAMPLE_MAGIC 0x51465043u
#define MSM_SPMI_SHM_MAGIC       0x4d535053u
#define MSM_DRV_COMP88_MAGIC     0x38385644u

#define MSM_IOC_CHG_SAMPLE       0x40304d36ul
#define MSM_IOC_TMALARM_SAMPLE   0x40304d37ul
#define MSM_IOC_PMPIN_SAMPLE     0x40304d38ul
#define MSM_IOC_MDSS_SAMPLE      0x40304d39ul
#define MSM_IOC_SMEM_SAMPLE      0x40304d3aul
#define MSM_IOC_LPM_SAMPLE       0x40304d3bul
#define MSM_IOC_FM_SAMPLE        0x40304d3cul
#define MSM_IOC_ADSP_SAMPLE      0x40304d3dul
#define MSM_IOC_CAMSENS_SAMPLE   0x40304d3eul
#define MSM_IOC_ION_SAMPLE       0x40304d3ful
#define MSM_IOC_CPUFREQ_SAMPLE   0x40304d40ul
#define MSM_IOC_DRV_COMP88       0x40404d41ul

struct msm_spmi_subsys_mmap_hdr487 {
	uint32_t magic, version, total_cdevs, mmap_capable_cdevs;
	uint32_t soc_board_cdevs, standalone_cdevs, gpt_slice_cdevs, shm_region_count;
	uint32_t cdev_subsys_mask, spmi_periph_count, spmi_periph_ok_mask, cdev_ext_mask;
	uint32_t spmi_id_xor, spmi_mmap_calls, total_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_spmi_subsys_mmap_hdr487) == 64, "spmi_hdr == 64");

struct msm_spmi_periph_slot487 {
	uint32_t slot_index, spmi_sid, spmi_pid, spmi_tag;
	uint32_t perph_id_word, status_word, cdev_index, dtb_nodes;
};
_Static_assert(sizeof(struct msm_spmi_periph_slot487) == 32, "spmi_slot == 32");

struct msm_subsys18_slot487 {
	uint32_t subsys_id, dtb_nodes, dtb_families, cdev_count;
	uint32_t first_cdev_idx, sample_magic0, live_sample_xor, flags;
};
_Static_assert(sizeof(struct msm_subsys18_slot487) == 32, "subsys_slot == 32");

struct msm_drv_complete88_487 {
	uint32_t magic, version, total_cdevs, healthy_cdevs, ioctl_capable_cdevs, mmap_capable_cdevs;
	uint32_t shm_region_count, cdev_subsys_mask, spmi_periph_count, spmi_periph_ok_mask;
	uint32_t gpt_bound_slices, cdev_lo_mask, cdev_hi_mask, cdev_ext_mask, spmi_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete88_487) == 64, "comp88 == 64");

#define MSM_GDSC_SAMPLE_MAGIC    0x43534447u
#define MSM_SPS_SAMPLE_MAGIC     0x30535053u
#define MSM_QFPROM_SAMPLE_MAGIC  0x52504651u
#define MSM_PIL_SAMPLE_MAGIC     0x304c4950u
#define MSM_SPDM_SAMPLE_MAGIC    0x4d445053u
#define MSM_REG_SAMPLE_MAGIC     0x30474552u
#define MSM_ARCHTMR_SAMPLE_MAGIC 0x524d5441u
#define MSM_QUPSPI_SAMPLE_MAGIC  0x49505351u
#define MSM_FW_SHM_MAGIC         0x4d535746u
#define MSM_DRV_COMP96_MAGIC     0x36395644u

#define MSM_IOC_GDSC_SAMPLE      0x40304d42ul
#define MSM_IOC_SPS_SAMPLE       0x40304d43ul
#define MSM_IOC_QFPROM_SAMPLE    0x40304d44ul
#define MSM_IOC_PIL_SAMPLE       0x40304d45ul
#define MSM_IOC_SPDM_SAMPLE      0x40304d46ul
#define MSM_IOC_REG_SAMPLE       0x40304d47ul
#define MSM_IOC_ARCHTMR_SAMPLE   0x40304d48ul
#define MSM_IOC_QUPSPI_SAMPLE    0x40304d49ul
#define MSM_IOC_DRV_COMP96       0x40404d4aul

struct msm_fw_cdev96_mmap_hdr488 {
	uint32_t magic, version, total_cdevs, mmap_capable_cdevs;
	uint32_t soc_board_cdevs, standalone_cdevs, gpt_slice_cdevs, shm_region_count;
	uint32_t cdev_lo_mask, cdev_hi_mask, cdev_ext_mask;
	uint32_t phys_vfs_mounts, phys_vfs_mask, fat16_fw_files, fw_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fw_cdev96_mmap_hdr488) == 64, "fw_hdr == 64");

struct msm_phys_vfs5_slot488 {
	uint32_t vol_index, fs_type, part_lba, unit_bytes;
	uint32_t total_units, inodes_or_files, live_vfs_ops, slice_minor;
};
_Static_assert(sizeof(struct msm_phys_vfs5_slot488) == 32, "vfs5_slot == 32");

struct msm_drv_complete96_488 {
	uint32_t magic, version, total_cdevs, healthy_cdevs, ioctl_capable_cdevs, mmap_capable_cdevs;
	uint32_t shm_region_count, phys_vfs_mounts, phys_vfs_mask, fat16_fw_files, fat16_vfs_ops;
	uint32_t cdev_lo_mask, cdev_hi_mask, cdev_ext_mask, fw_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete96_488) == 64, "comp96 == 64");

__attribute__((naked, noinline))
static uint32_t e2e_mmap_fd488(int fd, uint32_t len, uint32_t prot, uint32_t flags, uint32_t pos_lo) {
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


/* Milestone #489: 108/108 4-Word /dev Matrix + 100% 168/168 DTB Family Ownership + Physical Splash BMP & EFS2 + 8th SHM Page */
#define MSM_SMP2P_SAMPLE_MAGIC   0x50324d53u
#define MSM_IPCRTR_SAMPLE_MAGIC  0x52435049u
#define MSM_TZLOG_SAMPLE_MAGIC   0x474c5a54u
#define MSM_SPMI_SAMPLE_MAGIC    0x494d5053u
#define MSM_OTG_SAMPLE_MAGIC     0x47544f55u
#define MSM_DSI_SAMPLE_MAGIC     0x30495344u
#define MSM_CSI_SAMPLE_MAGIC     0x30495343u
#define MSM_MPM_SAMPLE_MAGIC     0x304d504du
#define MSM_RTB_SAMPLE_MAGIC     0x30425452u
#define MSM_AFE_SAMPLE_MAGIC     0x30454641u
#define MSM_EFS_SAMPLE_MAGIC     0x30534645u
#define MSM_SPLASH_SAMPLE_MAGIC  0x484c5053u
#define MSM_FAM168_SHM_MAGIC     0x38364d46u
#define MSM_DRV_COMP108_MAGIC    0x38303144u

#define MSM_IOC_SMP2P_SAMPLE     0x40304d4bu
#define MSM_IOC_IPCRTR_SAMPLE    0x40304d4cu
#define MSM_IOC_TZLOG_SAMPLE     0x40304d4du
#define MSM_IOC_SPMI_SAMPLE      0x40304d4eu
#define MSM_IOC_OTG_SAMPLE       0x40304d4fu
#define MSM_IOC_DSI_SAMPLE       0x40304d50u
#define MSM_IOC_CSI_SAMPLE       0x40304d51u
#define MSM_IOC_MPM_SAMPLE       0x40304d52u
#define MSM_IOC_RTB_SAMPLE       0x40304d53u
#define MSM_IOC_AFE_SAMPLE       0x40304d54u
#define MSM_IOC_EFS_SAMPLE       0x40304d55u
#define MSM_IOC_SPLASH_SAMPLE    0x40304d56u
#define MSM_IOC_DRV_COMP108      0x40404d57u

struct msm_fam168_owner_slot489 {
	uint16_t fam_index;
	uint8_t  subsys_id;
	uint8_t  owner_cdev_idx;
	uint32_t hw_sample_val;
};
_Static_assert(sizeof(struct msm_fam168_owner_slot489) == 8, "fam168_owner_slot == 8");

struct msm_fam168_cdev108_mmap_hdr489 {
	uint32_t magic;
	uint32_t version;
	uint32_t total_cdevs;
	uint32_t mmap_capable_cdevs;
	uint32_t soc_board_cdevs;
	uint32_t shm_region_count;
	uint32_t fam168_cdev_mapped;
	uint32_t dtb325_cdev_mapped;
	uint32_t cdev_mask[4];
	uint32_t splash_bmp_size;
	uint32_t efs_devinfo_mask;
	uint32_t fam168_mmap_calls;
	uint32_t mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fam168_cdev108_mmap_hdr489) == 64, "fam168_cdev108_mmap_hdr == 64");

struct msm_drv_complete108_489 {
	uint32_t magic;
	uint32_t version;
	uint32_t total_cdevs;
	uint32_t healthy_cdevs;
	uint32_t ioctl_capable_cdevs;
	uint32_t mmap_capable_cdevs;
	uint32_t shm_region_count;
	uint32_t phys_vfs_mounts;
	uint32_t fam168_cdev_mapped;
	uint32_t dtb325_cdev_mapped;
	uint32_t cdev_mask[4];
	uint32_t splash_bmp_wh;
	uint32_t efs_devinfo_mask;
};
_Static_assert(sizeof(struct msm_drv_complete108_489) == 64, "drv_complete108 == 64");


/* Milestone #490: 128/128 Saturated 4x32-Bit /dev Matrix + Physical Boot-Chain Drivers + Live Splash->ST7789 Blitter + 9th SHM Page */
#define MSM_ETM_SAMPLE_MAGIC      0x304d5445u
#define MSM_STM_SAMPLE_MAGIC      0x304d5453u
#define MSM_TMC_SAMPLE_MAGIC      0x30434d54u
#define MSM_DEVBW_SAMPLE_MAGIC    0x57425644u
#define MSM_RPMCC_SAMPLE_MAGIC    0x434d5052u
#define MSM_SUPPLM_SAMPLE_MAGIC   0x4d4c5053u
#define MSM_PMU_SAMPLE_MAGIC      0x30554d50u
#define MSM_QCE_SAMPLE_MAGIC      0x30454351u
#define MSM_MEMSHR_SAMPLE_MAGIC   0x5248534du
#define MSM_MCD_SAMPLE_MAGIC      0x3044434du
#define MSM_TLMMGP_SAMPLE_MAGIC   0x50474c54u
#define MSM_SPM_SAMPLE_MAGIC      0x304d5053u
#define MSM_RPMSTAT_SAMPLE_MAGIC  0x54535052u
#define MSM_SMMUCTX_SAMPLE_MAGIC  0x54434d53u
#define MSM_SBL_SAMPLE_MAGIC      0x304c4253u
#define MSM_RPMFW_SAMPLE_MAGIC    0x57465052u
#define MSM_TZFW_SAMPLE_MAGIC     0x57465a54u
#define MSM_ABOOT_SAMPLE_MAGIC    0x544f4241u
#define MSM_BOOTIMG_SAMPLE_MAGIC  0x474d4942u
#define MSM_CFGPART_SAMPLE_MAGIC  0x50474643u
#define MSM_SPLASH_BLIT_MAGIC     0x544c4253u
#define MSM_CDEV128_SHM_MAGIC     0x38324443u
#define MSM_DRV_COMP128_MAGIC     0x38323144u

#define MSM_IOC_ETM_SAMPLE        0x40304d58u
#define MSM_IOC_STM_SAMPLE        0x40304d59u
#define MSM_IOC_TMC_SAMPLE        0x40304d5au
#define MSM_IOC_DEVBW_SAMPLE      0x40304d5bu
#define MSM_IOC_RPMCC_SAMPLE      0x40304d5cu
#define MSM_IOC_SUPPLM_SAMPLE     0x40304d5du
#define MSM_IOC_PMU_SAMPLE        0x40304d5eu
#define MSM_IOC_QCE_SAMPLE        0x40304d5fu
#define MSM_IOC_MEMSHR_SAMPLE     0x40304d60u
#define MSM_IOC_MCD_SAMPLE        0x40304d61u
#define MSM_IOC_TLMMGP_SAMPLE     0x40304d62u
#define MSM_IOC_SPM_SAMPLE        0x40304d63u
#define MSM_IOC_RPMSTAT_SAMPLE    0x40304d64u
#define MSM_IOC_SMMUCTX_SAMPLE    0x40304d65u
#define MSM_IOC_SBL_SAMPLE        0x40304d66u
#define MSM_IOC_RPMFW_SAMPLE      0x40304d67u
#define MSM_IOC_TZFW_SAMPLE       0x40304d68u
#define MSM_IOC_ABOOT_SAMPLE      0x40304d69u
#define MSM_IOC_BOOTIMG_SAMPLE    0x40304d6au
#define MSM_IOC_CFGPART_SAMPLE    0x40304d6bu
#define MSM_IOC_SPLASH_BLIT       0xc0304d6cu
#define MSM_IOC_DRV_COMP128       0x40404d6du

struct msm_splash_blit_req490 {
	uint32_t magic, dst_y0, row_cnt, src_bmp_y0, src_bmp_y1, pixels_blitted;
	uint32_t nonzero_pixels, first_rgb565, mid_rgb565, rgb565_fnv1a, fb0_writes_after, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_splash_blit_req490) == 48, "splash_blit_req == 48");

struct msm_bootchain_part_slot490 {
	uint32_t part_id, start_lba, sector_count, hdr_magic, entry_or_size, status_flags;
};
_Static_assert(sizeof(struct msm_bootchain_part_slot490) == 24, "bootchain_part_slot == 24");

struct msm_cdev128_mmap_hdr490 {
	uint32_t magic, version, total_cdevs, mmap_capable_cdevs, soc_board_cdevs, shm_region_count;
	uint32_t fam168_cdev_mapped, bootchain_ok_mask, cdev_mask[4], splash_blit_rows, splash_last_fnv, cdev128_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_cdev128_mmap_hdr490) == 64, "cdev128_mmap_hdr == 64");

struct msm_drv_complete128_490 {
	uint32_t magic, version, total_cdevs, healthy_cdevs, ioctl_capable_cdevs, mmap_capable_cdevs;
	uint32_t shm_region_count, phys_vfs_mounts, fam168_cdev_mapped, bootchain_ok_mask, cdev_mask[4], splash_blit_rows, splash_last_fnv;
};
_Static_assert(sizeof(struct msm_drv_complete128_490) == 64, "drv_complete128 == 64");


/* Milestone #491: Deep Live-Hardware Completion for All 8 Standalone /dev Drivers + 113-Pin TLMM + Dual-GPT CRC32 + ST7789 User-Row Shadow + 10th SHM Page */
#define MSM_TLMM_TOTAL_PINS       113u
#define MSM_FB0_SHADOW_Y0         240u
#define MSM_FB0_SHADOW_ROWS       16u

#define MSM_GPIO_QUERY_MAGIC      0x4e495047u
#define MSM_SPMI_QUERY_MAGIC      0x514d5053u
#define MSM_THERM_LIVE_MAGIC      0x564c4854u
#define MSM_USB_LIVE_MAGIC        0x4c425355u
#define MSM_INPUT_LIVE_MAGIC      0x4c504e49u
#define MSM_RNG_ENTROPY_MAGIC     0x45474e52u
#define MSM_GPT_DUAL_MAGIC        0x32545047u
#define MSM_FB0_ROW_MAGIC         0x57524246u
#define MSM_LIVEHW_SHM_MAGIC      0x5748564cu
#define MSM_DRV_COMP491_MAGIC     0x31393444u

#define MSM_IOC_GPIO_PIN_QUERY    0xc0304d6eu
#define MSM_IOC_SPMI_REG_QUERY    0xc0304d6fu
#define MSM_IOC_THERM_LIVE        0x40304d70u
#define MSM_IOC_USB_LIVE          0x40304d71u
#define MSM_IOC_INPUT_LIVE        0x40304d72u
#define MSM_IOC_RNG_ENTROPY       0x40304d73u
#define MSM_IOC_GPT_DUAL_AUDIT    0x40304d74u
#define MSM_IOC_FB0_USER_ROW      0xc2004d75u
#define MSM_IOC_DRV_COMP491       0x40404d76u

struct msm_gpio_pin_query491 {
	uint32_t magic, pin_num, cfg_reg, inout_reg, intr_cfg_reg, intr_sts_reg;
	uint32_t func_sel, dir_oe, pull_and_drv_ma, in_level, out_level, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_gpio_pin_query491) == 48, "gpio_pin_query == 48");

struct msm_spmi_reg_query491 {
	uint32_t magic, slave_id, periph_id, reg_offset, arb_channel, type_subtype;
	uint32_t status_word, reg_val4, pm8909_revid, spmi_total_chans, query_seq, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_spmi_reg_query491) == 48, "spmi_reg_query == 48");

struct msm_therm_live_sample491 {
	uint32_t magic, tsens_trdy, sn_raw[5], min_adc, max_adc, avg_deci_c, pmic_temp_sts, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_therm_live_sample491) == 48, "therm_live_sample == 48");

struct msm_usb_live_sample491 {
	uint32_t magic, usb_id, hwgeneral, hwdevice, usbcmd, usbsts, portsc1, otgsc, usbmode, ulpi_vid_pid, gcc_sys_ahb_cbcr, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_usb_live_sample491) == 48, "usb_live_sample == 48");

struct msm_input_live_sample491 {
	uint32_t magic, gpio_keys_bitmap, pon_rt_sts, pon_reason1, pmic_rtc_sec, cntpct_lo, cntpct_hi, cntfrq_hz, sample_seq, evring_seq, keypad_dtb_nodes, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_input_live_sample491) == 48, "input_live_sample == 48");

struct msm_rng_entropy_sample491 {
	uint32_t magic, words[8], bit_popcount, distinct_words, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_rng_entropy_sample491) == 48, "rng_entropy_sample == 48");

struct msm_gpt_dual_audit491 {
	uint32_t magic, disk_sectors, pri_my_lba, pri_alt_lba, num_entries, entry_size;
	uint32_t pri_hdr_crc_stored, pri_hdr_crc_calc, pri_pe_crc_stored, pri_pe_crc_calc, bak_pe_crc_calc, dual_ok_mask;
};
_Static_assert(sizeof(struct msm_gpt_dual_audit491) == 48, "gpt_dual_audit == 48");

struct msm_fb0_user_row491 {
	uint32_t magic, op, y, geom_wh, nonzero_pixels, row_fnv1a, fb0_writes_after, shadow_fnv1a;
	uint8_t  be_rgb565[480];
};
_Static_assert(sizeof(struct msm_fb0_user_row491) == 512, "fb0_user_row == 512");

struct msm_livehw_mmap_hdr491 {
	uint32_t magic, version, total_cdevs, shm_region_count, tlmm_pin_count, spmi_query_seq;
	uint32_t gpt_dual_ok_mask, gpt_pe_crc32, cdev_mask[4], fb0_user_blit_rows, fb0_shadow_fnv1a, livehw_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_livehw_mmap_hdr491) == 64, "livehw_mmap_hdr == 64");

struct msm_drv_complete491_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, tlmm_pins_probed;
	uint32_t gpt_dual_ok_mask, gpt_pe_crc32, bootchain_ok_mask, cdev_mask[4], fb0_user_blit_rows, fb0_shadow_fnv1a, spmi_query_seq;
};
_Static_assert(sizeof(struct msm_drv_complete491_u) == 64, "drv_complete491 == 64");

static struct msm_drv_complete491_u g_comp491;
static struct msm_fb0_user_row491   g_fbrow_tx491;
static struct msm_fb0_user_row491   g_fbrow_rx491;
static uint32_t g_shadow_fnv491 = 0u;

static struct msm_drv_complete128_490 g_comp128_490;
static uint32_t g_blit_fnv490 = 0u;

static struct msm_all_drivers_health484 g_hlth489;
static struct msm_iomap_stats484        g_ist489;
static struct msm_evring_ctrl484        g_evc489;
static struct msm_gpt_mmap_hdr484       g_ghdr489;
static struct msm_ext4_vols_summary486  g_ext4v489;
static struct msm_drv_complete108_489   g_comp108_489;
static uint32_t g_cmask489[4] = { 0u, 0u, 0u, 0u };
static uint32_t g_subsys_seen489 = 0u;
static uint32_t g_shm_fam_xor489 = 0u;
static uint32_t g_drv12_xor489   = 0u;
static uint32_t g_splash_fnv489  = 0u;

static const char k_wlan_nv_path489[] = "/persist/WCNSS_qcom_wlan_nv.bin";
static const char k_modem_mdt_path489[] = "/firmware/image/modem.mdt";

static const struct {
	const char *dev_path;
	uint32_t    ioc_cmd;
	uint32_t    exp_mag;
	uint8_t     nz_idx;
	uint8_t     eq_idx;
	uint16_t    pad;
	uint32_t    eq_val;
} k_new20_490[20] = {
	{ "/dev/etm0",     MSM_IOC_ETM_SAMPLE,     MSM_ETM_SAMPLE_MAGIC,     1u, 0u, 0u, MSM_ETM_SAMPLE_MAGIC     },
	{ "/dev/stm0",     MSM_IOC_STM_SAMPLE,     MSM_STM_SAMPLE_MAGIC,     1u, 0u, 0u, MSM_STM_SAMPLE_MAGIC     },
	{ "/dev/tmc0",     MSM_IOC_TMC_SAMPLE,     MSM_TMC_SAMPLE_MAGIC,     1u, 0u, 0u, MSM_TMC_SAMPLE_MAGIC     },
	{ "/dev/devbw0",   MSM_IOC_DEVBW_SAMPLE,   MSM_DEVBW_SAMPLE_MAGIC,   5u, 0u, 0u, MSM_DEVBW_SAMPLE_MAGIC   },
	{ "/dev/rpmcc0",   MSM_IOC_RPMCC_SAMPLE,   MSM_RPMCC_SAMPLE_MAGIC,   1u, 5u, 0u, 19200000u                },
	{ "/dev/supplm0",  MSM_IOC_SUPPLM_SAMPLE,  MSM_SUPPLM_SAMPLE_MAGIC,  1u, 0u, 0u, MSM_SUPPLM_SAMPLE_MAGIC  },
	{ "/dev/pmu0",     MSM_IOC_PMU_SAMPLE,     MSM_PMU_SAMPLE_MAGIC,     2u, 1u, 0u, 0x410fc075u              },
	{ "/dev/qce0",     MSM_IOC_QCE_SAMPLE,     MSM_QCE_SAMPLE_MAGIC,     1u, 0u, 0u, MSM_QCE_SAMPLE_MAGIC     },
	{ "/dev/memshr0",  MSM_IOC_MEMSHR_SAMPLE,  MSM_MEMSHR_SAMPLE_MAGIC,  5u, 1u, 0u, 0x80000000u              },
	{ "/dev/mcd0",     MSM_IOC_MCD_SAMPLE,     MSM_MCD_SAMPLE_MAGIC,     1u, 5u, 0u, 0x020000u                },
	{ "/dev/tlmmgp0",  MSM_IOC_TLMMGP_SAMPLE,  MSM_TLMMGP_SAMPLE_MAGIC,  1u, 0u, 0u, MSM_TLMMGP_SAMPLE_MAGIC  },
	{ "/dev/spm0",     MSM_IOC_SPM_SAMPLE,     MSM_SPM_SAMPLE_MAGIC,     1u, 4u, 0u, 4u                       },
	{ "/dev/rpmstat0", MSM_IOC_RPMSTAT_SAMPLE, MSM_RPMSTAT_SAMPLE_MAGIC, 1u, 0u, 0u, MSM_RPMSTAT_SAMPLE_MAGIC },
	{ "/dev/smmuctx0", MSM_IOC_SMMUCTX_SAMPLE, MSM_SMMUCTX_SAMPLE_MAGIC, 1u, 0u, 0u, MSM_SMMUCTX_SAMPLE_MAGIC },
	{ "/dev/sbl0",     MSM_IOC_SBL_SAMPLE,     MSM_SBL_SAMPLE_MAGIC,     1u, 3u, 0u, 0x464c457fu              },
	{ "/dev/rpmfw0",   MSM_IOC_RPMFW_SAMPLE,   MSM_RPMFW_SAMPLE_MAGIC,   1u, 3u, 0u, 0x464c457fu              },
	{ "/dev/tzfw0",    MSM_IOC_TZFW_SAMPLE,    MSM_TZFW_SAMPLE_MAGIC,    1u, 3u, 0u, 0x464c457fu              },
	{ "/dev/aboot0",   MSM_IOC_ABOOT_SAMPLE,   MSM_ABOOT_SAMPLE_MAGIC,   1u, 3u, 0u, 0x464c457fu              },
	{ "/dev/bootimg0", MSM_IOC_BOOTIMG_SAMPLE, MSM_BOOTIMG_SAMPLE_MAGIC, 1u, 2u, 0u, 0x52444e41u              },
	{ "/dev/cfgpart0", MSM_IOC_CFGPART_SAMPLE, MSM_CFGPART_SAMPLE_MAGIC, 1u, 5u, 0u, 0xffu                    }
};

static int check_fd_kq_read489(int kq, int fd, int write_mode) {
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

/* Milestone #492: 325/325 Per-Instance DTB Node Introspection + 4-Core SMP APCS + 256-IRQ QGIC2 + 4-Clock Calibrator + ST7789 Text Blit + 11th SHM Page */
#define MSM_DTB_NODE_MAGIC        0x4e425444u
#define MSM_SMP_CPU_MAGIC         0x34504d53u
#define MSM_GIC_BANK_MAGIC        0x42434947u
#define MSM_CLOCK_SYNC4_MAGIC     0x344b4c43u
#define MSM_FB0_TEXT_MAGIC        0x58544246u
#define MSM_DTB325_SHM_MAGIC      0x32335444u
#define MSM_DRV_COMP492_MAGIC     0x32393444u

#define MSM_IOC_DTB_QUERY_NODE    0xc0604d77u
#define MSM_IOC_SMP_CPU_QUERY     0xc0304d78u
#define MSM_IOC_GIC_IRQ_BANK      0xc0304d79u
#define MSM_IOC_CLOCK_SYNC4       0x40304d7au
#define MSM_IOC_FB0_DRAW_TEXT     0xc0404d7bu
#define MSM_IOC_DRV_COMP492       0x40404d7cu

struct msm_dtb_node_query492 {
	uint32_t magic, node_index, fam_idx, subsys_id, owner_cdev_idx, depth_and_flags, irq_num, reg_base, reg_size, hw_sample_val;
	char     node_name[32];
	char     compatible[24];
};
_Static_assert(sizeof(struct msm_dtb_node_query492) == 96, "dtb_node_query == 96");

struct msm_smp_cpu_query492 {
	uint32_t magic, cpu_id, online_avail_pack, cpu_midr, apcs_acc_reg, apcs_l2_saw2, apcs_clk_ctl, gcc_gpll_vote, gcc_branch_vote, gicc_ctlr_pmr, est_cpu_mhz, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_smp_cpu_query492) == 48, "smp_cpu_query == 48");

struct msm_gic_irq_bank492 {
	uint32_t magic, bank_idx, irq_start, isenabler, ispendr, isactiver, icfgr_lo, icfgr_hi, itargets_word0, enabled_popcount, gicd_typer, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_gic_irq_bank492) == 48, "gic_irq_bank == 48");

struct msm_clock_sync4_492 {
	uint32_t magic, cntfrq_hz, cntpct_lo, cntpct_hi, mpm_32k_start, mpm_32k_end, cntpct_delta, pmccntr_delta, pm8909_rtc_sec, gpll0_mode, xo_32k_ratio, sync_seq;
};
_Static_assert(sizeof(struct msm_clock_sync4_492) == 48, "clock_sync4 == 48");

struct msm_fb0_draw_text492 {
	uint32_t magic, y0, fg_bg_rgb565, fg_pixels, bg_pixels, text_fnv1a, fb0_writes_after, shadow_fnv1a;
	char     text[32];
};
_Static_assert(sizeof(struct msm_fb0_draw_text492) == 64, "fb0_draw_text == 64");

struct msm_dtb325_shm_slot492 {
	uint32_t reg_base, hw_sample_val, packed_meta;
};
_Static_assert(sizeof(struct msm_dtb325_shm_slot492) == 12, "dtb325_shm_slot == 12");

struct msm_dtb325_mmap_hdr492 {
	uint32_t magic, version, total_cdevs, shm_region_count, dtb_node_count, dtb_irq_nodes, dtb_mmio_nodes, gic_enabled_irqs;
	uint32_t cdev_mask[4], smp_online_pack, fb0_text_draws, dtb325_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_dtb325_mmap_hdr492) == 64, "dtb325_mmap_hdr == 64");

struct msm_drv_complete492_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, dtb_nodes_mapped, gic_enabled_irqs, smp_online_pack;
	uint32_t xo_32k_ratio, cdev_mask[4], fb0_text_draws, fb0_shadow_fnv1a, dtb_nodes_xor;
};
_Static_assert(sizeof(struct msm_drv_complete492_u) == 64, "drv_complete492 == 64");

static struct msm_drv_complete492_u g_comp492;
static uint32_t g_dtb_nodes_xor492  = 0u;
static uint32_t g_dtb_irq_nodes492  = 0u;
static uint32_t g_dtb_mmio_nodes492 = 0u;
static uint32_t g_gic_en_total492   = 0u;
static uint32_t g_gic_spi_en492     = 0u;

/* Milestone #499: 8-Group TLMM Functional Pinmux & Drive/Pull Auditor + 8-File Physical eMMC ext4/FAT16 ELF32 Header Parser + MDSS GDSC/MDP3/ST7789 Display-Pipe Cross-Auditor + ST7789 8x2 Dual-Row Pinmux/ELF32 Status Grid Blitter + 18th SHM Page */
#define MSM_SP29_SHM_MAGIC          0x39325053u
#define MSM_DRV_COMP493_MAGIC       0x33393444u
#define MSM_BVW4_SHM_MAGIC          0x34575642u
#define MSM_DRV_COMP494_MAGIC       0x34393444u
#define MSM_STTU_SHM_MAGIC          0x55545453u
#define MSM_DRV_COMP495_MAGIC       0x35393444u
#define MSM_ARVP_SHM_MAGIC          0x50565241u
#define MSM_DRV_COMP496_MAGIC       0x36393444u
#define MSM_GGPH_SHM_MAGIC          0x48504747u
#define MSM_DRV_COMP497_MAGIC       0x37393444u
#define MSM_DMSH_SHM_MAGIC          0x48534d44u
#define MSM_DRV_COMP498_MAGIC       0x38393444u

#define MSM_TLMM_PMXGRP_MAGIC       0x584d5054u
#define MSM_ELF32_VFS_MAGIC         0x464c4556u
#define MSM_MDSS_PIPE_MAGIC         0x5050444du
#define MSM_FB0_PMXGRID_MAGIC       0x47504246u
#define MSM_PEMS_SHM_MAGIC          0x534d4550u
#define MSM_DRV_COMP499_MAGIC       0x39393444u

#define MSM_IOC_TLMM_PINMUX_GROUPS  0xc0404d9fu
#define MSM_IOC_ELF32_VFS_AUDIT     0xc0404da0u
#define MSM_IOC_MDSS_MDP_PIPE_AUDIT 0x40404da1u
#define MSM_IOC_FB0_PINMUX_GRID     0xc0404da2u
#define MSM_IOC_DRV_COMP499         0x40404da3u

struct msm_tlmm_pinmux_group499 {
	uint32_t magic, slot_idx, total_slots, first_pin_and_cnt, alt_func_mask, oe_and_high_mask;
	uint32_t pull_and_drv_sum, intr_en_mask, pin0_cfg_reg, pin0_inout_intr_pack, mpm_32k_ticks, group_fnv1a;
	char     group_tag[16];
};
_Static_assert(sizeof(struct msm_tlmm_pinmux_group499) == 64, "pmxgrp == 64");

struct msm_elf32_vfs_audit499 {
	uint32_t magic, slot_idx, total_slots, vol_and_class, file_ino, file_byte_size;
	uint32_t elf_magic, etype_emachine, e_entry, phoff_phnum_pack, ph0_type_flags, elf_fnv1a;
	char     file_tag[16];
};
_Static_assert(sizeof(struct msm_elf32_vfs_audit499) == 64, "elf32_vfs == 64");

struct msm_mdss_mdp_pipe_audit499 {
	uint32_t magic, mdss_gdscr, mdss_ahb_cbcr, mdss_axi_cbcr, mdss_mdp_cbcr, mdss_vsync_cbcr, mdp_cfg_rcgr, mdp3_hw_version;
	uint32_t qup5_spi_ver, qup5_spi_cfg, panel_res_pack, panel_bpp_bus_pack, fb0_total_writes, fb0_shadow_fnv1a, mdss_pipe_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_mdss_mdp_pipe_audit499) == 64, "mdss_pipe == 64");

struct msm_fb0_pinmux_grid499 {
	uint32_t magic, y0, border_glyph_rgb565, pmx_elf_rgb565, off_bg_rgb565, pmx_elf_mask_pack;
	uint32_t border_glyph_px_pack, pmx_elf_px_pack, off_bg_px_pack, grid_fnv1a, shadow_fnv1a, grid_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_pinmux_grid499) == 64, "fb0_pmxgrid == 64");

struct msm_pems_mmap_hdr499 {
	uint32_t magic, version, total_cdevs, shm_region_count, pinmux_groups_audited, vfs_elf32_audited, mdss_pipe_healthy, active_alt_pins_total;
	uint32_t cdev_mask[4], pmx_mdp_fnv_xor, vfs_elf_fnv_xor, pems_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_pems_mmap_hdr499) == 64, "pems_mmap_hdr == 64");

struct msm_drv_complete499_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, pinmux_groups_audited, vfs_elf32_audited, mdss_pipe_fnv1a;
	uint32_t cdev_mask[4], fb0_grid_draws, fb0_shadow_fnv1a, pmx_elf_mdp_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete499_u) == 64, "drv_complete499 == 64");

#define MSM_SUBSYS18_CAP_MAGIC          0x43383153u
#define MSM_QFPROM_BID_MAGIC            0x44494651u
#define MSM_VFS5_MAN_MAGIC              0x434d3556u
#define MSM_FB0_CAP500_MAGIC            0x43354246u
#define MSM_CAP500_SHM_MAGIC            0x30303543u
#define MSM_DRV_COMP500_MAGIC           0x30303544u

#define MSM_IOC_SUBSYS18_CAPSTONE_AUDIT 0xc0404da4u
#define MSM_IOC_QFPROM_BOARD_ID_AUDIT   0x40404da5u
#define MSM_IOC_VFS5_MANIFEST_CAPSTONE  0xc0404da6u
#define MSM_IOC_FB0_CAPSTONE500_BANNER  0xc0404da7u
#define MSM_IOC_DRV_COMP500             0x40404da8u

struct msm_subsys18_capstone_audit500 {
	uint32_t magic, slot_idx, total_slots, dtb_fams_and_nodes, cdev_cnt_and_first, live_hw_reg0;
	uint32_t live_hw_reg1, clk_pwr_status, subsys_healthy, mpm_32k_ticks, subsys_fnv1a, domain_flags;
	char     subsys_tag[16];
};
_Static_assert(sizeof(struct msm_subsys18_capstone_audit500) == 64, "subsys18_cap == 64");

struct msm_qfprom_board_id_audit500 {
	uint32_t magic, cpu_midr, cpu_mpidr, cpu_ctr, cpu_pfr0_mmfr0_xor, online_avail_cpus_pack, qfprom_raw0, qfprom_raw1;
	uint32_t qfprom_pte0, prng_hw_word, apcs_l2_clk_pack, dram_hlos_hole_pack, emmc_sectors_total, dtb_fams_nodes_pack, board_id_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_qfprom_board_id_audit500) == 64, "qfprom_bid == 64");

struct msm_vfs5_manifest_capstone500 {
	uint32_t magic, slot_idx, total_slots, vol_and_kind, file_ino, file_byte_size;
	uint32_t read_bytes, head_word0, head_word1, head64_fnv1a, mpm_32k_ticks, entry_flags;
	char     entry_tag[16];
};
_Static_assert(sizeof(struct msm_vfs5_manifest_capstone500) == 64, "vfs5_man == 64");

struct msm_fb0_capstone500_banner500 {
	uint32_t magic, y0, border_glyph_rgb565, hi9_lo9_rgb565, off_bg_rgb565, subsys18_mask;
	uint32_t border_glyph_px_pack, hi9_lo9_px_pack, off_bg_px_pack, banner_fnv1a, shadow_fnv1a, banner_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_capstone500_banner500) == 64, "fb0_cap500 == 64");

struct msm_cap500_mmap_hdr500 {
	uint32_t magic, version, total_cdevs, shm_region_count, subsys18_ok, vfs5_manifest_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], subsys_board_fnv_xor, vfs5_manifest_fnv_xor, cap500_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_cap500_mmap_hdr500) == 64, "cap500_mmap_hdr == 64");

struct msm_drv_complete500_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, subsys18_ok, vfs5_manifest_ok, board_id_fnv1a;
	uint32_t cdev_mask[4], fb0_banner_draws, fb0_shadow_fnv1a, capstone500_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete500_u) == 64, "drv_complete500 == 64");

#define MSM_HSUSB_OTG_MAGIC             0x47544f55u
#define MSM_TSENS5_ZONES_MAGIC          0x355a5354u
#define MSM_GCC_TREE16_MAGIC            0x36314347u
#define MSM_FB0_THCLK501_MAGIC          0x43544246u
#define MSM_USTC501_SHM_MAGIC           0x31303555u
#define MSM_DRV_COMP501_MAGIC           0x31303544u

#define MSM_IOC_HSUSB_OTG_LINK_AUDIT     0x40404da9u
#define MSM_IOC_TSENS5_THERM_ZONES_AUDIT 0xc0404daau
#define MSM_IOC_GCC_CLK_TREE16_AUDIT     0xc0404dabu
#define MSM_IOC_FB0_THERM_CLK_HUD        0xc0404dacu
#define MSM_IOC_DRV_COMP501              0x40404dadu

struct msm_hsusb_otg_link_audit501 {
	uint32_t magic, hw_id, hw_general, hw_device, usbcmd, usbsts, portsc1, otgsc;
	uint32_t usbmode, gcc_sys_cbcr, gcc_ahb_cbcr, gcc_phy_sleep_cbcr, link_speed_state, usb_dtb_nodes, usb_link_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_hsusb_otg_link_audit501) == 64, "hsusb_otg == 64");

struct msm_tsens5_therm_zones_audit501 {
	uint32_t magic, slot_idx, total_slots, raw_status_reg, adc_code_10b, est_deci_celsius;
	uint32_t trdy_and_valid, pm8909_temp_stage, pm8909_vadc_id, mpm_32k_ticks, zone_fnv1a, zone_flags;
	char     zone_tag[16];
};
_Static_assert(sizeof(struct msm_tsens5_therm_zones_audit501) == 64, "tsens5_zones == 64");

struct msm_gcc_clk_tree16_audit501 {
	uint32_t magic, slot_idx, total_slots, reg_offset, raw_reg_val, branch_kind_and_subsys;
	uint32_t clk_active, pll_locked_or_gdsc, parent_freq_khz, mpm_32k_ticks, branch_fnv1a, branch_flags;
	char     branch_tag[16];
};
_Static_assert(sizeof(struct msm_gcc_clk_tree16_audit501) == 64, "gcc_tree16 == 64");

struct msm_fb0_therm_clk_hud501 {
	uint32_t magic, y0, border_glyph_rgb565, clk_therm_rgb565, off_bg_rgb565, clk16_active_mask;
	uint32_t border_glyph_px_pack, clk_therm_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_therm_clk_hud501) == 64, "fb0_thclk501 == 64");

struct msm_ustc501_mmap_hdr501 {
	uint32_t magic, version, total_cdevs, shm_region_count, tsens5_zones_ok, gcc16_branches_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], usb_tsens_fnv_xor, gcc16_fnv_xor, ustc501_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_ustc501_mmap_hdr501) == 64, "ustc501_mmap_hdr == 64");

struct msm_drv_complete501_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, tsens5_zones_ok, gcc16_branches_ok, usb_link_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, ustc501_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete501_u) == 64, "drv_complete501 == 64");

static struct msm_drv_complete500_u g_comp500;
static struct msm_drv_complete501_u g_comp501;

#define MSM_SDCC1_HC_AUDIT_MAGIC        0x32354453u
#define MSM_APCS4_ACC_MAGIC             0x32355041u
#define MSM_SPMI12_QUP_MAGIC            0x32315153u
#define MSM_FB0_SDAP502_MAGIC           0x41534246u
#define MSM_SDAP502_SHM_MAGIC           0x32303553u
#define MSM_DRV_COMP502_MAGIC           0x32303544u

#define MSM_IOC_SDCC1_HC_CID_AUDIT      0x40404daeu
#define MSM_IOC_APCS4_ACC_SAW_AUDIT     0xc0404dafu
#define MSM_IOC_SPMI12_QUP_BUS_AUDIT    0xc0404db0u
#define MSM_IOC_FB0_SDAP_MATRIX_HUD     0xc0404db1u
#define MSM_IOC_DRV_COMP502             0x40404db2u

struct msm_sdcc1_hc_cid_audit502 {
	uint32_t magic, sdhci_caps0, sdhci_present_state, clk_pwr_hostctl, mci_hc_mode, mci_and_spec_ver, cid_word0, cid_word1;
	uint32_t cid_word2, rca_and_slices_pack, gcc_apps_cbcr, gcc_ahb_cbcr, disk_sectors, vfs_ops_total, sdcc1_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_sdcc1_hc_cid_audit502) == 64, "sdcc1_hc == 64");

struct msm_apcs4_acc_saw_audit502 {
	uint32_t magic, slot_idx, total_slots, cpu_midr, acc_phys_base, acc_pwr_ctl;
	uint32_t a7_rcgr_pack, l2_saw2_id, gic_ppi_isenabler0, cntfrq_hz, core_fnv1a, core_healthy_flags;
	char     core_tag[16];
};
_Static_assert(sizeof(struct msm_apcs4_acc_saw_audit502) == 64, "apcs4_acc == 64");

struct msm_spmi12_qup_bus_audit502 {
	uint32_t magic, slot_idx, total_slots, bus_kind_and_id, phys_or_spmi_addr, hw_id_or_ver;
	uint32_t status_or_cbcr, live_cfg_val, dtb_nodes_and_ok, mpm_32k_ticks, chan_fnv1a, chan_flags;
	char     chan_tag[16];
};
_Static_assert(sizeof(struct msm_spmi12_qup_bus_audit502) == 64, "spmi12_qup == 64");

struct msm_fb0_sdap_matrix_hud502 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, sdap_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_sdap_matrix_hud502) == 64, "fb0_sdap502 == 64");

struct msm_sdap502_mmap_hdr502 {
	uint32_t magic, version, total_cdevs, shm_region_count, apcs4_cores_ok, spmi12_chans_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], sdcc_apcs_fnv_xor, spmi12_fnv_xor, sdap502_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_sdap502_mmap_hdr502) == 64, "sdap502_mmap_hdr == 64");

struct msm_drv_complete502_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, apcs4_cores_ok, spmi12_chans_ok, sdcc1_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, sdap502_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete502_u) == 64, "drv_complete502 == 64");

#define MSM_QGIC8_AUDIT_MAGIC           0x33354751u
#define MSM_WDT_MPM_XO_MAGIC            0x33354d57u
#define MSM_VFS5_GEOM503_MAGIC          0x33354756u
#define MSM_FB0_QWV503_MAGIC            0x57514246u
#define MSM_QWV503_SHM_MAGIC            0x33303551u
#define MSM_DRV_COMP503_MAGIC           0x33303544u

#define MSM_IOC_QGIC8_DIST_CPU_AUDIT    0xc0404db3u
#define MSM_IOC_WDT_MPM_XO_AUDIT        0x40404db4u
#define MSM_IOC_VFS5_VOL_GEOM_AUDIT     0xc0404db5u
#define MSM_IOC_FB0_QWV503_MATRIX_HUD   0xc0404db6u
#define MSM_IOC_DRV_COMP503             0x40404db7u

struct msm_qgic8_dist_cpu_audit503 {
	uint32_t magic, slot_idx, total_slots, gicd_ctlr_typer_pack, gicd_gicc_iidr_xor, isenabler_word;
	uint32_t icfgr_lo, icfgr_hi, gicc_ctlr_pmr_pack, enabled_and_edge_pack, bank_fnv1a, bank_flags;
	char     bank_tag[16];
};
_Static_assert(sizeof(struct msm_qgic8_dist_cpu_audit503) == 64, "qgic8 == 64");

struct msm_wdt_mpm_xo_audit503 {
	uint32_t magic, wdt_phys_base, wdt_en_and_pshold, wdt_sts, wdt_bark_time, wdt_bite_time, bite_bark_margin, cntfrq_hz;
	uint32_t cntpct_lo, cntpct_hi, xo_to_32k_nom_ratio, qfprom_serial_lo, qfprom_pte0, online_cpus_and_subsys, wdt_xo_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_wdt_mpm_xo_audit503) == 64, "wdt_xo == 64");

struct msm_vfs5_vol_geom_audit503 {
	uint32_t magic, slot_idx, total_slots, fs_kind_and_magic, part_lba, sb_or_fat_lba;
	uint32_t block_or_clus_bytes, total_blocks_or_secs, total_inodes_or_roots, live_vfs_ops, vol_fnv1a, vol_flags;
	char     vol_tag[16];
};
_Static_assert(sizeof(struct msm_vfs5_vol_geom_audit503) == 64, "vfs5_geom == 64");

struct msm_fb0_qwv503_matrix_hud503 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, qwv_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_qwv503_matrix_hud503) == 64, "fb0_qwv503 == 64");

struct msm_qwv503_mmap_hdr503 {
	uint32_t magic, version, total_cdevs, shm_region_count, qgic8_banks_ok, vfs5_vols_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], wdt_qgic8_fnv_xor, vfs5_geom_fnv_xor, qwv503_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_qwv503_mmap_hdr503) == 64, "qwv503_mmap_hdr == 64");

struct msm_drv_complete503_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, qgic8_banks_ok, vfs5_vols_ok, wdt_xo_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, qwv503_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete503_u) == 64, "drv_complete503 == 64");

#define MSM_SMEM_RPM_IPC_MAGIC          0x34355253u
#define MSM_BIMC_SMMU_DOM8_MAGIC        0x34355342u
#define MSM_CDEV_SHM23_MAGIC            0x33325343u
#define MSM_FB0_SRBS504_MAGIC           0x52534246u
#define MSM_SRBS504_SHM_MAGIC           0x34303553u
#define MSM_DRV_COMP504_MAGIC           0x34303544u

#define MSM_IOC_SMEM_RPM_IPC_AUDIT      0xc0404db8u
#define MSM_IOC_BIMC_SMMU_DOM8_AUDIT    0xc0404db9u
#define MSM_IOC_CDEV_SHM23_HEALTH_AUDIT 0x40404dbau
#define MSM_IOC_FB0_SRBS504_MATRIX_HUD  0xc0404dbbu
#define MSM_IOC_DRV_COMP504             0x40404dbcu

struct msm_smem_rpm_ipc_audit504 {
	uint32_t magic, slot_idx, total_slots, subsys_and_fams_pack, dtb_node_count, first_phys_base;
	uint32_t clk_or_spmi_word0, clk_or_spmi_word1, gic_spi_isenabler, mpm_32k_ticks, ipc_fnv1a, ipc_flags;
	char     chan_tag[16];
};
_Static_assert(sizeof(struct msm_smem_rpm_ipc_audit504) == 64, "smem_rpm_ipc == 64");

struct msm_bimc_smmu_dom8_audit504 {
	uint32_t magic, slot_idx, total_slots, dom_kind_and_mb, base_or_start_pa, size_or_end_pa;
	uint32_t gcc_cbcr_word, aux_hw_word, hlos_total_mb, rsvd_and_nodes_pack, dom_fnv1a, dom_flags;
	char     dom_tag[16];
};
_Static_assert(sizeof(struct msm_bimc_smmu_dom8_audit504) == 64, "bimc_smmu_dom8 == 64");

struct msm_cdev_shm23_health_audit504 {
	uint32_t magic, total_cdevs, healthy_cdevs, mmap_capable_cdevs, dtb_nodes_and_fams, gpt_and_vfs_pack, shm_and_sysctl_pack, dram_hlos_and_hole_mb;
	uint32_t cdev_subsys_mask, rng_live_word, ext4_pagein_cnt, fb0_writes, total_mmap_calls, online_cpus, cs23_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_cdev_shm23_health_audit504) == 64, "cdev_shm23 == 64");

struct msm_fb0_srbs504_matrix_hud504 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, srbs_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_srbs504_matrix_hud504) == 64, "fb0_srbs504 == 64");

struct msm_srbs504_mmap_hdr504 {
	uint32_t magic, version, total_cdevs, shm_region_count, ipc6_chans_ok, dom8_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], cs23_ipc_fnv_xor, dom8_fnv_xor, srbs504_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_srbs504_mmap_hdr504) == 64, "srbs504_mmap_hdr == 64");

struct msm_drv_complete504_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, ipc6_chans_ok, dom8_ok, cs23_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, srbs504_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete504_u) == 64, "drv_complete504 == 64");

#define MSM_HGPH505_SHM_MAGIC            0x35303548u
#define MSM_DRV_COMP505_MAGIC            0x35303544u

#define MSM_MGNV506_SHM_MAGIC            0x3630354du
#define MSM_DRV_COMP506_MAGIC            0x36303544u

#define MSM_PMPN507_SHM_MAGIC            0x37303550u
#define MSM_DRV_COMP507_MAGIC            0x37303544u

#define MSM_ACSG508_SHM_MAGIC                0x38303541u
#define MSM_DRV_COMP508_MAGIC                0x38303544u

#define MSM_CRGT509_SHM_MAGIC                0x39303543u
#define MSM_DRV_COMP509_MAGIC                0x39303544u

#define MSM_CAP510_SHM_MAGIC                 0x30313543u
#define MSM_DRV_COMP510_MAGIC                0x30313544u

#define MSM_FMVF511_SHM_MAGIC                0x31313546u
#define MSM_DRV_COMP511_MAGIC                0x31313544u

#define MSM_SMRL512_SHM_MAGIC                0x32313553u
#define MSM_DRV_COMP512_MAGIC                0x32313544u

#define MSM_BLTL513_SHM_MAGIC                0x33313542u
#define MSM_DRV_COMP513_MAGIC                0x33313544u

#define MSM_USB8_TSENS5_THRM_MAGIC           0x45355455u
#define MSM_GCC8_DUAL16_CLK_MAGIC            0x45354347u
#define MSM_FULLPIPE514_SHM33_MAGIC          0x45355046u
#define MSM_FB0_UG514_MAGIC                  0x45354246u
#define MSM_USGC514_SHM_MAGIC                0x34313555u
#define MSM_DRV_COMP514_MAGIC                0x34313544u

#define MSM_IOC_USB8_TSENS5_THRM_AUDIT       0xc0404deau
#define MSM_IOC_GCC8_DUAL16_CLK_AUDIT        0xc0404debu
#define MSM_IOC_FULLPIPE514_SHM33_AUDIT      0x40404decu
#define MSM_IOC_FB0_UG514_MATRIX_HUD         0xc0404dedu
#define MSM_IOC_DRV_COMP514                  0x40404deeu

struct msm_usb8_tsens5_thrm_audit514 {
	uint32_t magic, slot_idx, total_slots, subsys_and_kind, mmio_or_spmi_pa, cfg_id_word;
	uint32_t live_sample_word, aux_deci_or_rev, dtb_node_count, mpm_32k_ticks, ut_fnv1a, ut_flags;
	char     ut_tag[16];
};
_Static_assert(sizeof(struct msm_usb8_tsens5_thrm_audit514) == 64, "usb8_tsens5_thrm == 64");

struct msm_gcc8_dual16_clk_audit514 {
	uint32_t magic, slot_idx, total_slots, offsets_pair_pack, subsys_kinds_pack, khz_sum;
	uint32_t raw0_val, raw1_val, active_pair_mask, mpm_32k_ticks, gcc_fnv1a, gcc_flags;
	char     gcc_tag[16];
};
_Static_assert(sizeof(struct msm_gcc8_dual16_clk_audit514) == 64, "gcc8_dual16_clk == 64");

struct msm_fullpipe514_shm33_audit514 {
	uint32_t magic, subsys18_mask, dtb_nodes_bound, drv_families_bound, cdevs_and_mmap_pack, gpt29_and_vfs5_pack, mockfs_pages, hlos_dram_mb;
	uint32_t online_cpus, total_shm_pages, sysctls_total, pie_suites_total, fb0_writes, total_mmap_calls, soc514_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fullpipe514_shm33_audit514) == 64, "fullpipe514_shm33 == 64");

struct msm_fb0_ug514_matrix_hud514 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, usgc_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_ug514_matrix_hud514) == 64, "fb0_ug514 == 64");

struct msm_usgc514_mmap_hdr514 {
	uint32_t magic, version, total_cdevs, shm_region_count, usb8_tsens_ok, gcc8_pairs_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], soc_usb8_fnv_xor, gcc8_clk_fnv_xor, usgc514_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_usgc514_mmap_hdr514) == 64, "usgc514_mmap_hdr == 64");

struct msm_drv_complete514_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, usb8_tsens_ok, gcc8_pairs_ok, soc514_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, usgc514_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete514_u) == 64, "drv_complete514 == 64");

#define MSM_SMEM8_BIMC_SMMU_MAGIC            0x46354d53u
#define MSM_DISP8_MDSS_FB0_MAGIC             0x46355044u
#define MSM_FULLPIPE515_SHM34_MAGIC          0x46355046u
#define MSM_FB0_SD515_MAGIC                  0x46354246u
#define MSM_SMDP515_SHM_MAGIC                0x35313553u
#define MSM_DRV_COMP515_MAGIC                0x35313544u

#define MSM_IOC_SMEM8_BIMC_SMMU_AUDIT        0xc0404defu
#define MSM_IOC_DISP8_MDSS_FB0_AUDIT         0xc0404df0u
#define MSM_IOC_FULLPIPE515_SHM34_AUDIT      0x40404df1u
#define MSM_IOC_FB0_SD515_MATRIX_HUD         0xc0404df2u
#define MSM_IOC_DRV_COMP515                  0x40404df3u

struct msm_smem8_bimc_smmu_audit515 {
	uint32_t magic, slot_idx, total_slots, subsys_and_kind, phys_or_mmio_pa, cfg_id_word;
	uint32_t live_sample_word, aux_span_or_rev, dtb_node_count, mpm_32k_ticks, sm_fnv1a, sm_flags;
	char     sm_tag[16];
};
_Static_assert(sizeof(struct msm_smem8_bimc_smmu_audit515) == 64, "smem8_bimc_smmu == 64");

struct msm_disp8_mdss_fb0_audit515 {
	uint32_t magic, slot_idx, total_slots, subsys_and_kind, reg_or_pa, cfg_geom_word;
	uint32_t live_clk_word, aux_metric_word, dtb_node_count, mpm_32k_ticks, dp_fnv1a, dp_flags;
	char     dp_tag[16];
};
_Static_assert(sizeof(struct msm_disp8_mdss_fb0_audit515) == 64, "disp8_mdss_fb0 == 64");

struct msm_fullpipe515_shm34_audit515 {
	uint32_t magic, subsys18_mask, dtb_nodes_bound, drv_families_bound, cdevs_and_mmap_pack, gpt29_and_vfs5_pack, mockfs_pages, hlos_dram_mb;
	uint32_t online_cpus, total_shm_pages, sysctls_total, pie_suites_total, fb0_writes, total_mmap_calls, soc515_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fullpipe515_shm34_audit515) == 64, "fullpipe515_shm34 == 64");

struct msm_fb0_sd515_matrix_hud515 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, smdp_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_sd515_matrix_hud515) == 64, "fb0_sd515 == 64");

struct msm_smdp515_mmap_hdr515 {
	uint32_t magic, version, total_cdevs, shm_region_count, smem8_blocks_ok, disp8_pipes_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], soc_smem8_fnv_xor, disp8_pipe_fnv_xor, smdp515_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_smdp515_mmap_hdr515) == 64, "smdp515_mmap_hdr == 64");

struct msm_drv_complete515_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, smem8_blocks_ok, disp8_pipes_ok, soc515_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, smdp515_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete515_u) == 64, "drv_complete515 == 64");

#define MSM_GPT29_BANK8_DISJ_MAGIC           0x30365047u
#define MSM_VFS8_PHYS5_MOUNT_MAGIC           0x30364656u
#define MSM_FULLPIPE516_SHM35_MAGIC          0x30365046u
#define MSM_FB0_GV516_MAGIC                  0x30364246u
#define MSM_GVFS516_SHM_MAGIC                0x36313547u
#define MSM_DRV_COMP516_MAGIC                0x36313544u

#define MSM_IOC_GPT29_BANK8_DISJOINT_AUDIT   0xc0404df4u
#define MSM_IOC_VFS8_PHYS5_MOUNT_AUDIT       0xc0404df5u
#define MSM_IOC_FULLPIPE516_SHM35_AUDIT      0x40404df6u
#define MSM_IOC_FB0_GV516_MATRIX_HUD         0xc0404df7u
#define MSM_IOC_DRV_COMP516                  0x40404df8u

struct msm_gpt29_bank8_disjoint_audit516 {
	uint32_t magic, slot_idx, total_slots, bank_range_pack, first_lba_min, sectors_sum;
	uint32_t guid_hdr_xor, slice_bit_mask, crc_disk_word, mpm_32k_ticks, gp_fnv1a, gp_flags;
	char     gp_tag[16];
};
_Static_assert(sizeof(struct msm_gpt29_bank8_disjoint_audit516) == 64, "gpt29_bank8 == 64");

struct msm_vfs8_phys5_mount_audit516 {
	uint32_t magic, slot_idx, total_slots, tier_and_slice, first_lba_or_pg, sectors_or_units;
	uint32_t live_io_word, cap_kb_word, fs_sig_word, mpm_32k_ticks, vf_fnv1a, vf_flags;
	char     vf_tag[16];
};
_Static_assert(sizeof(struct msm_vfs8_phys5_mount_audit516) == 64, "vfs8_phys5 == 64");

struct msm_fullpipe516_shm35_audit516 {
	uint32_t magic, subsys18_mask, dtb_nodes_bound, drv_families_bound, cdevs_and_mmap_pack, gpt29_and_vfs5_pack, mockfs_pages, hlos_dram_mb;
	uint32_t online_cpus, total_shm_pages, sysctls_total, pie_suites_total, fb0_writes, total_mmap_calls, soc516_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fullpipe516_shm35_audit516) == 64, "fullpipe516_shm35 == 64");

struct msm_fb0_gv516_matrix_hud516 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, gvfs_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_gv516_matrix_hud516) == 64, "fb0_gv516 == 64");

struct msm_gvfs516_mmap_hdr516 {
	uint32_t magic, version, total_cdevs, shm_region_count, gpt8_banks_ok, vfs8_tiers_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], soc_gpt8_fnv_xor, vfs8_tier_fnv_xor, gvfs516_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_gvfs516_mmap_hdr516) == 64, "gvfs516_mmap_hdr == 64");

struct msm_drv_complete516_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, gpt8_banks_ok, vfs8_tiers_ok, soc516_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, gvfs516_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete516_u) == 64, "drv_complete516 == 64");

#define MSM_IRQ8_QGIC_SPI_MAGIC              0x31365249u
#define MSM_DMA8_BAM_PWR18_MAGIC             0x31364d44u
#define MSM_FULLPIPE517_SHM36_MAGIC          0x31365046u
#define MSM_FB0_ID517_MAGIC                  0x31364246u
#define MSM_IRDM517_SHM_MAGIC                0x37313549u
#define MSM_DRV_COMP517_MAGIC                0x37313544u

#define MSM_IOC_IRQ8_QGIC_SPI_AUDIT          0xc0404df9u
#define MSM_IOC_DMA8_BAM_PWR18_AUDIT         0xc0404dfau
#define MSM_IOC_FULLPIPE517_SHM36_AUDIT      0x40404dfbu
#define MSM_IOC_FB0_ID517_MATRIX_HUD         0xc0404dfcu
#define MSM_IOC_DRV_COMP517                  0x40404dfdu

struct msm_irq8_qgic_spi_audit517 {
	uint32_t magic, slot_idx, total_slots, sub_and_bank, irq_vec_pack, gic_cfg_word;
	uint32_t live_irq_word, dtb_irq_nodes, typer_max_pack, mpm_32k_ticks, ir_fnv1a, ir_flags;
	char     ir_tag[16];
};
_Static_assert(sizeof(struct msm_irq8_qgic_spi_audit517) == 64, "irq8_qgic_spi == 64");

struct msm_dma8_bam_pwr18_audit517 {
	uint32_t magic, slot_idx, total_slots, dom_and_submask, phys_or_bus_pa, dma_chan_pack;
	uint32_t live_pwr_word, pwr_cfg_word, bound_unit_cnt, mpm_32k_ticks, dm_fnv1a, dm_flags;
	char     dm_tag[16];
};
_Static_assert(sizeof(struct msm_dma8_bam_pwr18_audit517) == 64, "dma8_bam_pwr18 == 64");

struct msm_fullpipe517_shm36_audit517 {
	uint32_t magic, subsys18_mask, dtb_nodes_bound, drv_families_bound, cdevs_and_mmap_pack, gpt29_and_vfs5_pack, mockfs_pages, hlos_dram_mb;
	uint32_t online_cpus, total_shm_pages, sysctls_total, pie_suites_total, fb0_writes, total_mmap_calls, soc517_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fullpipe517_shm36_audit517) == 64, "fullpipe517_shm36 == 64");

struct msm_fb0_id517_matrix_hud517 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, irdm_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_id517_matrix_hud517) == 64, "fb0_id517 == 64");

struct msm_irdm517_mmap_hdr517 {
	uint32_t magic, version, total_cdevs, shm_region_count, irq8_domains_ok, dma8_pwr_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], soc_irq8_fnv_xor, dma8_pwr_fnv_xor, irdm517_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_irdm517_mmap_hdr517) == 64, "irdm517_mmap_hdr == 64");

struct msm_drv_complete517_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, irq8_domains_ok, dma8_pwr_ok, soc517_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, irdm517_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete517_u) == 64, "drv_complete517 == 64");

#define MSM_CSHM518_SHM_MAGIC                0x38313543u
#define MSM_DRV_COMP518_MAGIC                0x38313544u

#define MSM_DTB325_BANK8_MAGIC               0x33365444u
#define MSM_PMIC8_CLK16_MAGIC                0x33364350u
#define MSM_FULLPIPE519_SHM38_MAGIC          0x33365046u
#define MSM_FB0_DP519_MAGIC                  0x33364246u
#define MSM_DTPM519_SHM_MAGIC                0x39313550u
#define MSM_DRV_COMP519_MAGIC                0x39313544u

#define MSM_IOC_DTB325_BANK8_DISJOINT_AUDIT  0xc0405106u
#define MSM_IOC_PMIC8_CLK16_THERM_AUDIT      0xc0405107u
#define MSM_IOC_FULLPIPE519_SHM38_AUDIT      0x40405108u
#define MSM_IOC_FB0_DP519_MATRIX_HUD         0xc0405109u
#define MSM_IOC_DRV_COMP519                  0x4040510au

struct msm_dtb325_bank8_disjoint_audit519 {
	uint32_t magic, slot_idx, total_slots, node_range_pack, subsys_bit_mask, reg_and_irq_cnt_pack;
	uint32_t reg_irq_xor, total_bound_nodes, total_bound_fams, mpm_32k_ticks, dt_fnv1a, dt_flags;
	char     dt_tag[16];
};
_Static_assert(sizeof(struct msm_dtb325_bank8_disjoint_audit519) == 64, "dtb325_bank8 == 64");

struct msm_pmic8_clk16_therm_audit519 {
	uint32_t magic, slot_idx, total_slots, clk_pair_off_pack, freq_khz_sum, spmi_and_tsens_pack;
	uint32_t live_gcc_word, subsys_pair_mask, healthy_domains, mpm_32k_ticks, pc_fnv1a, pc_flags;
	char     pc_tag[16];
};
_Static_assert(sizeof(struct msm_pmic8_clk16_therm_audit519) == 64, "pmic8_clk16 == 64");

struct msm_fullpipe519_shm38_audit519 {
	uint32_t magic, subsys18_mask, dtb_nodes_bound, drv_families_bound, cdevs_and_mmap_pack, gpt29_and_vfs5_pack, mockfs_pages, hlos_dram_mb;
	uint32_t online_cpus, total_shm_pages, sysctls_total, pie_suites_total, fb0_writes, total_mmap_calls, soc519_fnv1a, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_fullpipe519_shm38_audit519) == 64, "fullpipe519_shm38 == 64");

struct msm_fb0_dp519_matrix_hud519 {
	uint32_t magic, y0, border_glyph_rgb565, hi_lo_rgb565, off_bg_rgb565, dtpm_active_mask;
	uint32_t border_glyph_px_pack, hi_lo_px_pack, off_bg_px_pack, hud_fnv1a, shadow_fnv1a, hud_draws;
	char     label[16];
};
_Static_assert(sizeof(struct msm_fb0_dp519_matrix_hud519) == 64, "fb0_dp519 == 64");

struct msm_dtpm519_mmap_hdr519 {
	uint32_t magic, version, total_cdevs, shm_region_count, dtb8_banks_ok, pmic8_clk_ok, pie_suites_total, sysctls_total;
	uint32_t cdev_mask[4], soc_dtb8_fnv_xor, pmic8_clk_fnv_xor, dtpm519_mmap_calls, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_dtpm519_mmap_hdr519) == 64, "dtpm519_mmap_hdr == 64");

struct msm_drv_complete519_u {
	uint32_t magic, version, total_cdevs, healthy_cdevs, shm_region_count, dtb8_banks_ok, pmic8_clk_ok, soc519_fnv1a;
	uint32_t cdev_mask[4], fb0_hud_draws, fb0_shadow_fnv1a, dtpm519_total_xor, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_complete519_u) == 64, "drv_complete519 == 64");

static struct msm_drv_complete519_u g_comp519;
static uint32_t g_soc_fnv519        = 0u;
static uint32_t g_dt_xor519         = 0u;
static uint32_t g_pc_xor519         = 0u;
static uint32_t g_dtpm_total_xor519 = 0u;

static void wq_worker519(void *ctx) {
	uint32_t s = *(uint32_t *)ctx & 3u;
	int kq  = xsys_kqueue();
	int sfd = xsys_open("/dev/soc0", 0u, 0u);
	int gfd = xsys_open("/dev/rdisk0s12", 0u, 0u);
	int ffd = xsys_open(k_modem_mdt_path489, 0u, 0u);
	int pfd = xsys_open(k_wlan_nv_path489, 0u, 0u);
	if (kq >= 0 && sfd >= 0 && gfd >= 0 && ffd >= 0 && pfd >= 0) {
		uint32_t fw_w = 0u, nv_w[2] = { 0u, 0u };
		uint32_t mva = e2e_mmap_fd488(gfd, 4096u, 1u, 1u, 126976u);
		int mok = 0;
		if (mva != 0u && mva < 0xfffff000u) {
			const volatile struct msm_dtpm519_mmap_hdr519 *dh =
			    (const volatile struct msm_dtpm519_mmap_hdr519 *)mva;
			if (dh->magic == MSM_DTPM519_SHM_MAGIC && dh->dtb8_banks_ok == 8u &&
			    dh->pmic8_clk_ok == 8u && dh->pie_suites_total == 90u &&
			    dh->shm_region_count >= 38u) {
				mok = 1;
			}
			(void)xsys_munmap(mva, 4096u);
		}
		int iok = 0;
		if (s == 0u) {
			struct msm_fullpipe519_shm38_audit519 fp;
			x_zero(&fp, sizeof(fp));
			iok = (xsys_ioctl442(sfd, MSM_IOC_FULLPIPE519_SHM38_AUDIT, &fp) == 0 && fp.magic == MSM_FULLPIPE519_SHM38_MAGIC && fp.subsys18_mask == 0x0003ffffu && fp.soc519_fnv1a == g_soc_fnv519);
		} else if (s == 1u) {
			struct msm_dtb325_bank8_disjoint_audit519 dt;
			x_zero(&dt, sizeof(dt)); dt.slot_idx = 0u;
			iok = (xsys_ioctl442(sfd, MSM_IOC_DTB325_BANK8_DISJOINT_AUDIT, &dt) == 0 && dt.magic == MSM_DTB325_BANK8_MAGIC && (dt.node_range_pack & 0xffu) == 41u && (dt.dt_flags & 1u) == 1u);
		} else if (s == 2u) {
			struct msm_pmic8_clk16_therm_audit519 pc;
			x_zero(&pc, sizeof(pc)); pc.slot_idx = 7u;
			iok = (xsys_ioctl442(gfd, MSM_IOC_PMIC8_CLK16_THERM_AUDIT, &pc) == 0 && pc.magic == MSM_PMIC8_CLK16_MAGIC && pc.healthy_domains == 16u && (pc.pc_flags & 1u) == 1u);
		} else {
			struct msm_drv_complete519_u dc;
			x_zero(&dc, sizeof(dc));
			iok = (xsys_ioctl442(gfd, MSM_IOC_DRV_COMP519, &dc) == 0 && dc.magic == MSM_DRV_COMP519_MAGIC && dc.dtpm519_total_xor == g_dtpm_total_xor519);
		}
		struct pollfd479 pp = { sfd, 0x0001, 0 };
		if (mok && iok && xsys_poll449(&pp, 1u, 0) == 1 && pp.revents == 0x0001 &&
		    check_fd_kq_read489(kq, sfd, 0) == 0 &&
		    xsys_pread467(ffd, &fw_w, 4u, 0ull) == 4 && fw_w == 0x464c457fu &&
		    xsys_pread467(pfd, nv_w, 8u, 0ull) == 8 && nv_w[0] == 0xffffffffu && nv_w[1] == 0xcafebabeu) {
			__atomic_fetch_or(&g_wq_drv_ok479, (1u << s), __ATOMIC_SEQ_CST);
		}
	}
	if (pfd >= 0) xsys_close(pfd);
	if (ffd >= 0) xsys_close(ffd);
	if (gfd >= 0) xsys_close(gfd);
	if (sfd >= 0) xsys_close(sfd);
	if (kq >= 0) xsys_close(kq);
	uint32_t v = call_plug2_479(g_plug_fn479, 0x5193u + s, 0xe519u ^ (s << 4)) | ((uint32_t)xsys_getpid() & 0xffu);
	__atomic_xor_fetch(&g_plug_xor479, v, __ATOMIC_SEQ_CST);
}

static uint64_t g_bthr_stk489[128];
static volatile uint32_t g_bthr_magic489 = 0u;
__attribute__((noinline, used))
static void bthr_entry519(void *pth) {
	__atomic_store_n(&g_bthr_magic489, 0x519b00u | ((uint32_t)pth & 0xffu), __ATOMIC_SEQ_CST);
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
	tbuf[0] = 0x45u; tbuf[3] = 44u; tbuf[4] = 0x48u; tbuf[5] = 0x90u; tbuf[8] = 64u; tbuf[9] = 17u;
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

static int run_e2e_network_telem489(uint32_t *out_pkts) {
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

	uint32_t tmp64[16];
	struct { int opt; void *buf; uint32_t sz; uint32_t mag; } oreq[7] = {
		{ 9,  &g_hlth489,     sizeof(g_hlth489),     MSM_DRV_HEALTH_MAGIC  },
		{ 10, &g_ist489,      sizeof(g_ist489),      MSM_IOMAP_STATS_MAGIC },
		{ 11, &g_evc489,      sizeof(g_evc489),      MSM_EVRING_CTRL_MAGIC },
		{ 12, &g_ghdr489,     sizeof(g_ghdr489),     MSM_GPT_MMAP_MAGIC    },
		{ 13, &g_ext4v489,    sizeof(g_ext4v489),    MSM_EXT4_VOLS_MAGIC   },
		{ 17, &g_comp108_489, sizeof(g_comp108_489), MSM_DRV_COMP108_MAGIC },
		{ 47, &g_comp519,     sizeof(g_comp519),     MSM_DRV_COMP519_MAGIC }
	};
	for (uint32_t oi = 0u; oi < 7u; oi++) {
		x_zero(oreq[oi].buf, oreq[oi].sz);
		uint32_t olen = oreq[oi].sz;
		if (xsys_getsockopt450(sctl_fd, 2, oreq[oi].opt, oreq[oi].buf, &olen) != 0 ||
		    olen != oreq[oi].sz || *(uint32_t *)oreq[oi].buf != oreq[oi].mag) {
			xsys_close(sctl_fd); return -2;
		}
	}
	static const uint32_t k_copt_mags[33] = {
		MSM_DRV_COMP77_MAGIC,  MSM_DRV_COMP88_MAGIC,  MSM_DRV_COMP96_MAGIC,
		MSM_DRV_COMP108_MAGIC, MSM_DRV_COMP128_MAGIC, MSM_DRV_COMP491_MAGIC,
		MSM_DRV_COMP492_MAGIC, MSM_DRV_COMP493_MAGIC, MSM_DRV_COMP494_MAGIC,
		MSM_DRV_COMP495_MAGIC, MSM_DRV_COMP496_MAGIC, MSM_DRV_COMP497_MAGIC,
		MSM_DRV_COMP498_MAGIC, MSM_DRV_COMP499_MAGIC, MSM_DRV_COMP500_MAGIC,
		MSM_DRV_COMP501_MAGIC, MSM_DRV_COMP502_MAGIC, MSM_DRV_COMP503_MAGIC,
		MSM_DRV_COMP504_MAGIC, MSM_DRV_COMP505_MAGIC, MSM_DRV_COMP506_MAGIC,
		MSM_DRV_COMP507_MAGIC, MSM_DRV_COMP508_MAGIC, MSM_DRV_COMP509_MAGIC,
		MSM_DRV_COMP510_MAGIC, MSM_DRV_COMP511_MAGIC, MSM_DRV_COMP512_MAGIC,
		MSM_DRV_COMP513_MAGIC, MSM_DRV_COMP514_MAGIC, MSM_DRV_COMP515_MAGIC,
		MSM_DRV_COMP516_MAGIC, MSM_DRV_COMP517_MAGIC, MSM_DRV_COMP518_MAGIC
	};
	for (uint32_t k = 0u; k < 33u; k++) {
		x_zero(tmp64, sizeof(tmp64));
		uint32_t olen = 64u;
		if (xsys_getsockopt450(sctl_fd, 2, (int)(14u + k), tmp64, &olen) != 0 ||
		    olen != 64u || tmp64[0] != k_copt_mags[k]) {
			xsys_close(sctl_fd); return -2;
		}
	}
	if (g_hlth489.healthy_cdevs != 128u || g_hlth489.fam_sample_xor != g_shm_fam_xor489 ||
	    g_ist489.fb0_ack_seq != 0x5191u || g_evc489.shm_region_count < 38u ||
	    g_ghdr489.valid_partitions != 29u || g_ext4v489.vol_mask != 0x0fu ||
	    g_comp519.version < 519u || g_comp519.total_cdevs != 128u ||
	    g_comp519.healthy_cdevs != 128u || g_comp519.shm_region_count < 38u ||
	    g_comp519.dtb8_banks_ok != 8u || g_comp519.pmic8_clk_ok != 8u ||
	    g_comp519.soc519_fnv1a != g_soc_fnv519 ||
	    (g_comp519.cdev_mask[0] & g_comp519.cdev_mask[1] & g_comp519.cdev_mask[2] & g_comp519.cdev_mask[3]) != 0xffffffffu ||
	    g_comp519.fb0_hud_draws < 2u || g_comp519.fb0_shadow_fnv1a != g_shadow_fnv491 ||
	    g_comp519.dtpm519_total_xor != g_dtpm_total_xor519 || g_comp519.mpm_32k_ticks == 0u) {
		xsys_close(sctl_fd); return -2;
	}

	uint32_t scmd[2] = { 0x534f4333u, 0x5160e2e0u };
	uint32_t srep[6] = { 0u, 0u, 0u, 0u, 0u, 0u };
	if (xsys_write(sctl_fd, scmd, sizeof(scmd)) != 8 ||
	    xsys_read(sctl_fd, srep, sizeof(srep)) != 24 ||
	    srep[0] != 0x534f4321u || srep[1] != (0x5160e2e0u ^ 0x44300000u) ||
	    srep[2] != 4u || srep[3] != 335u) { xsys_close(sctl_fd); return -2; }
	xsys_close(sctl_fd);

	static const uint8_t k_flow4_uuid[16] = { 0x48,0x90,0x04,0x04,0x10,0x20,0x48,0x91,0x89,0x09,0xaa,0xbb,0xcc,0xdd,0x04,0x89 };
	uint32_t v4_telem_rx[4] = { 0x39383446u, g_drv12_xor489 ^ g_splash_fnv489, g_cmask489[3], g_shm_fam_xor489 };
	uint32_t v4_telem_tx[4] = { 0x4f383446u, g_comp108_489.total_cdevs, (g_comp108_489.fam168_cdev_mapped << 16) | g_comp108_489.dtb325_cdev_mapped, g_comp108_489.splash_bmp_wh };
	int ctl_s = xsys_socket442(2, 2, 0);
	if (ctl_s < 0) return -3;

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
	if (nd_arp < 0 || nd_ip4 < 0) return -4;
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

	struct sk_nxctl_init479 ninit;
	x_zero(&ninit, sizeof(ninit)); ninit.ni_version = 1u;
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -7;

	uint8_t nif_prov[16], nif_nx[16], fsw_prov[16], fsw_nx[16];
	x_zero(nif_prov, 16u); x_zero(nif_nx, 16u); x_zero(fsw_prov, 16u); x_zero(fsw_nx, 16u);
	x_zero(&g_nxreg479, sizeof(g_nxreg479));
	g_nxreg479.nxpreg_version = 1u;
	g_nxreg479.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg479.nxpreg_params.nxp_name, "msm_netif489", 64u);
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
	g_nxreg479.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg479.nxpreg_params.nxp_name, "msm_fsw489", 64u);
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

	uint8_t l2_v4[60]; x_zero(l2_v4, sizeof(l2_v4));
	memcpy(l2_v4, feth2_mac, 6u); memcpy(l2_v4 + 6u, k_peer_mac, 6u);
	l2_v4[12] = 0x08u; l2_v4[13] = 0x00u;
	uint8_t *ip4_in = l2_v4 + 14u;
	ip4_in[0] = 0x45u; ip4_in[3] = 44u; ip4_in[4] = 0x48u; ip4_in[5] = 0x94u; ip4_in[8] = 64u; ip4_in[9] = 17u;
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
	*out_pkts = 2u;

	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 21; ncr.nc_req_len = sizeof(g_flow4_479); ncr.nc_req = (uint32_t)&g_flow4_479;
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

	xsys_close(nd_ip4); xsys_close(nd_arp);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	xsys_close(ctl_s);
	return 0;
}

static int query_sysctl_u32_489(const char *sub, uint32_t *out_v) {
	char full[48];
	x_strcopy(full, "hw.msm8909.", 12u);
	x_strcopy(full + 11u, sub, 36u);
	uint32_t v = 0u, sz = 4u;
	if (xsys_sysctlbyname464(full, x_strlen(full), &v, &sz, (const void *)0, 0u) != 0 || sz != 4u) return -1;
	*out_v = v;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor479 != 3u) return 0x71;
	if (argc < 2 || !x_streq(argv[1], "--dtpm-519")) return 0x72;
	uint32_t tk = xsys_task_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	if (tk == 0u || hs == 0u || rp == 0u || xsys_getpid() <= 2) return 0x73;
	x_zero(&g_sfs479, sizeof(g_sfs479));
	if (xsys_statfs64("/", &g_sfs479) != 0 || (g_sfs479.f_blocks - g_sfs479.f_bfree) != 335ull) return 0x74;

	/* Stage 1: All 38/38 hw.msm8909.* Sysctls (+ 38th acsu8_periphs_ready == 8) */
	{
		static const struct { const char *name; uint32_t minv; uint32_t maxv; } k_sys[49] = {
			{ "dtb_nodes_enabled",        325u,        325u        },
			{ "dtb_nodes_bound",          325u,        325u        },
			{ "drv_families_bound",       168u,        168u        },
			{ "spmi_channels",            64u,         256u        },
			{ "hw_cdevs_count",           128u,        128u        },
			{ "mpm_sleep_ticks",          1u,          0xffffffffu },
			{ "est_cpu_mhz",              100u,        2400u       },
			{ "subsys_covered_mask",      0x0003ffffu, 0x0003ffffu },
			{ "wdt_bark_ticks",           1u,          0xffffffffu },
			{ "pon_reason",               0x00010000u, 0xffffffffu },
			{ "cdevs_healthy_count",      128u,        128u        },
			{ "cdev_mmap_calls",          0u,          0xffffffffu },
			{ "evring_events",            0u,          0xffffffffu },
			{ "gpt_partitions",           29u,         29u         },
			{ "ext4_mounts",              4u,          4u          },
			{ "gpt_slices_mounted",       29u,         29u         },
			{ "cdev_subsys_mask",         0x0003ffffu, 0x0003ffffu },
			{ "phys_vfs_mounts",          5u,          5u          },
			{ "fam168_cdev_mapped",       168u,        168u        },
			{ "bootchain_ok_mask",        0xffu,       0xffu       },
			{ "gpt_dual_crc_ok",          1u,          1u          },
			{ "dtb325_cdev_bound",        325u,        325u        },
			{ "gpt29_sec0_audited",       29u,         29u         },
			{ "vfs5_assets_verified",     12u,         12u         },
			{ "tlmm_pins_audited",        113u,        113u        },
			{ "vfs5_superblocks_audited", 5u,          5u          },
			{ "ext4_bgd_audited",         8u,          8u          },
			{ "dram_hlos_mb",             375u,        375u        },
			{ "vfs_elf32_audited",        8u,          8u          },
			{ "subsys18_capstone_ok",     18u,         18u         },
			{ "tsens5_zones_ready",       5u,          5u          },
			{ "apcs4_cores_healthy",      4u,          4u          },
			{ "qgic8_banks_audited",      8u,          8u          },
			{ "smmu_bimc_domains_ok",     8u,          8u          },
			{ "hmi8_periphs_ready",       8u,          8u          },
			{ "mmgpu8_domains_ready",     8u,          8u          },
			{ "pmic8_blocks_ready",       8u,          8u          },
			{ "acsu8_periphs_ready",      8u,          8u          },
			{ "clk8_rpm_blocks_ready",    8u,          8u          },
			{ "cdev128_banks8_ready",     8u,          8u          },
			{ "drv_fam168_banks8_ok",     8u,          8u          },
			{ "smp8_qgic_tmr_ok",         8u,          8u          },
			{ "blsp8_qup_sdcc_ok",        8u,          8u          },
			{ "usb8_tsens_pipe_ok",       8u,          8u          },
			{ "smem8_bimc_smmu_ok",       8u,          8u          },
			{ "gpt29_banks8_ready",       8u,          8u          },
			{ "irq8_qgic_spi_ok",         8u,          8u          },
			{ "cdev8_subsys18_ok",        8u,          8u          },
			{ "dtb325_banks8_ok",         8u,          8u          }
		};
		for (uint32_t i = 0u; i < 49u; i++) {
			uint32_t v = 0u;
			if (query_sysctl_u32_489(k_sys[i].name, &v) != 0 || v < k_sys[i].minv || v > k_sys[i].maxv) return 0x75;
		}
	}

	int kq_main = xsys_kqueue();
	if (kq_main < 0) return 0x76;
	int soc_fd = xsys_open("/dev/soc0", 0u, 0u);
	if (soc_fd < 0) { xsys_close(kq_main); return 0x76; }

	/* Stage 2a: 90-Suite Full-SoC Pipe + All 8/8 Disjoint 325-Node DTB Banks */
	g_soc_fnv519 = 0u;
	g_dt_xor519  = 0u;
	{
		struct msm_fullpipe519_shm38_audit519 fp, fpr;
		x_zero(&fp, sizeof(fp));
		x_zero(&fpr, sizeof(fpr));
		int urfd = xsys_open("/dev/urandom", 0u, 0u);
		int uok = (urfd >= 0 && xsys_ioctl442(urfd, MSM_IOC_FULLPIPE519_SHM38_AUDIT, &fpr) == 0 &&
		           fpr.magic == MSM_FULLPIPE519_SHM38_MAGIC && fpr.subsys18_mask == 0x0003ffffu && fpr.pie_suites_total == 90u);
		if (urfd >= 0) xsys_close(urfd);
		if (!uok || xsys_ioctl442(soc_fd, MSM_IOC_FULLPIPE519_SHM38_AUDIT, &fp) != 0 ||
		    fp.magic != MSM_FULLPIPE519_SHM38_MAGIC || fp.subsys18_mask != 0x0003ffffu ||
		    fp.dtb_nodes_bound != 325u || fp.drv_families_bound != 168u ||
		    fp.cdevs_and_mmap_pack != ((128u << 16) | 127u) || fp.gpt29_and_vfs5_pack != ((29u << 16) | (29u << 8) | 5u) ||
		    fp.mockfs_pages != 335u || fp.hlos_dram_mb != 375u || fp.online_cpus != 4u ||
		    fp.total_shm_pages != 38u || fp.sysctls_total != 49u || fp.pie_suites_total != 90u ||
		    fp.soc519_fnv1a == 0u || fp.soc519_fnv1a != fpr.soc519_fnv1a || fp.mpm_32k_ticks == 0u) {
			xsys_close(soc_fd); xsys_close(kq_main); return 0x77;
		}
		g_soc_fnv519 = fp.soc519_fnv1a;
		g_dt_xor519  = fp.soc519_fnv1a;

		struct msm_dtb325_bank8_disjoint_audit519 dbad, dt;
		x_zero(&dbad, sizeof(dbad)); dbad.slot_idx = 8u;
		if (xsys_ioctl442(soc_fd, MSM_IOC_DTB325_BANK8_DISJOINT_AUDIT, &dbad) == 0) {
			xsys_close(soc_fd); xsys_close(kq_main); return 0x78;
		}
		uint32_t node_sum = 0u, mmio_sum = 0u, irq_sum = 0u, seen_sub = 0u;
		for (uint32_t s = 0u; s < 8u; s++) {
			x_zero(&dt, sizeof(dt)); dt.slot_idx = s;
			uint32_t exp_cnt = (s < 5u) ? 41u : 40u;
			if (xsys_ioctl442(soc_fd, MSM_IOC_DTB325_BANK8_DISJOINT_AUDIT, &dt) != 0 ||
			    dt.magic != MSM_DTB325_BANK8_MAGIC || dt.slot_idx != s || dt.total_slots != 8u ||
			    (dt.node_range_pack & 0xffu) != exp_cnt || dt.subsys_bit_mask == 0u ||
			    dt.reg_irq_xor == 0u || dt.total_bound_nodes != 325u || dt.total_bound_fams != 168u ||
			    (dt.dt_flags & 1u) != 1u || dt.dt_fnv1a == 0u || dt.dt_tag[0] == 0) {
				xsys_close(soc_fd); xsys_close(kq_main); return 0x78;
			}
			node_sum += (dt.node_range_pack & 0xffu);
			mmio_sum += (dt.reg_and_irq_cnt_pack >> 16);
			irq_sum  += (dt.reg_and_irq_cnt_pack & 0xffffu);
			seen_sub |= dt.subsys_bit_mask;
			g_dt_xor519 ^= dt.dt_fnv1a ^ (s << 6);
		}
		if (node_sum != 325u || mmio_sum == 0u || irq_sum == 0u || seen_sub != 0x0003ffffu) {
			xsys_close(soc_fd); xsys_close(kq_main); return 0x78;
		}
	}

	/* Stage 2b: All 8/8 Disjoint PM8909 SPMI / 16-GCC Clock / 5-TSENS Domains */
	g_pc_xor519         = 0u;
	g_dtpm_total_xor519 = 0u;
	{
		int rfd = xsys_open("/dev/rdisk0", 0u, 0u);
		if (rfd < 0) { xsys_close(soc_fd); xsys_close(kq_main); return 0x79; }
		struct msm_pmic8_clk16_therm_audit519 pbad, pc;
		x_zero(&pbad, sizeof(pbad)); pbad.slot_idx = 8u;
		if (xsys_ioctl442(rfd, MSM_IOC_PMIC8_CLK16_THERM_AUDIT, &pbad) == 0) {
			xsys_close(rfd); xsys_close(soc_fd); xsys_close(kq_main); return 0x79;
		}
		uint32_t fsum_all = 0u;
		for (uint32_t s = 0u; s < 8u; s++) {
			x_zero(&pc, sizeof(pc)); pc.slot_idx = s;
			if (xsys_ioctl442(rfd, MSM_IOC_PMIC8_CLK16_THERM_AUDIT, &pc) != 0 ||
			    pc.magic != MSM_PMIC8_CLK16_MAGIC || pc.slot_idx != s || pc.total_slots != 8u ||
			    pc.clk_pair_off_pack == 0u || pc.freq_khz_sum == 0u ||
			    (pc.spmi_and_tsens_pack >> 16) < 1u || ((pc.spmi_and_tsens_pack >> 8) & 0xffu) != 5u ||
			    pc.live_gcc_word == 0u || pc.subsys_pair_mask == 0u || pc.healthy_domains != 16u ||
			    (pc.pc_flags & 1u) != 1u || pc.pc_fnv1a == 0u || pc.pc_tag[0] == 0) {
				xsys_close(rfd); xsys_close(soc_fd); xsys_close(kq_main); return 0x79;
			}
			fsum_all += pc.freq_khz_sum;
			g_pc_xor519 ^= pc.pc_fnv1a ^ (s << 7);
		}
		xsys_close(rfd);
		if (fsum_all < 2000000u) {
			xsys_close(soc_fd); xsys_close(kq_main); return 0x79;
		}
		g_dtpm_total_xor519 = g_dt_xor519 ^ g_pc_xor519;
		g_drv12_xor489      = g_dtpm_total_xor519;
	}

	/* Stage 3: /dev/fb0 Live ST7789 240x16 Framed 16-Col DP519 Matrix HUD -> 3,840-Pixel Shadow Readback (y0=240..255) */
	g_shadow_fnv491 = 0u;
	{
		int fbfd = xsys_open("/dev/fb0", 2u, 0u);
		if (fbfd < 0) { xsys_close(soc_fd); xsys_close(kq_main); return 0x7a; }
		struct msm_fb0_dp519_matrix_hud519 hbad, hd1, hd2;
		x_zero(&hbad, sizeof(hbad)); hbad.y0 = 305u;
		if (xsys_ioctl442(fbfd, MSM_IOC_FB0_DP519_MATRIX_HUD, &hbad) == 0) {
			xsys_close(fbfd); xsys_close(soc_fd); xsys_close(kq_main); return 0x7a;
		}

		x_zero(&hd1, sizeof(hd1));
		hd1.y0 = 240u;
		hd1.border_glyph_rgb565 = (0xffffu << 16) | 0xffe0u;
		hd1.hi_lo_rgb565        = (0x07ffu << 16) | 0xf81fu;
		hd1.off_bg_rgb565       = (0x7befu << 16) | 0x0008u;
		hd1.dtpm_active_mask    = 0x003fffffu;
		x_strcopy(hd1.label, "DTPM 519", 16u);
		if (xsys_ioctl442(fbfd, MSM_IOC_FB0_DP519_MATRIX_HUD, &hd1) != 0 ||
		    hd1.magic != MSM_FB0_DP519_MAGIC ||
		    (hd1.border_glyph_px_pack >> 16) != 508u || (hd1.border_glyph_px_pack & 0xffffu) < 40u ||
		    hd1.hi_lo_px_pack != ((512u << 16) | 512u) || (hd1.off_bg_px_pack >> 16) != 0u ||
		    (508u + (hd1.border_glyph_px_pack & 0xffffu) + 512u + 512u + (hd1.off_bg_px_pack & 0xffffu)) != 3840u) {
			xsys_close(fbfd); xsys_close(soc_fd); xsys_close(kq_main); return 0x7a;
		}

		x_zero(&hd2, sizeof(hd2));
		hd2.y0 = 240u;
		hd2.border_glyph_rgb565 = (0xffffu << 16) | 0xffe0u;
		hd2.hi_lo_rgb565        = (0x07ffu << 16) | 0xf81fu;
		hd2.off_bg_rgb565       = (0x7befu << 16) | 0x0010u;
		hd2.dtpm_active_mask    = (0x2du << 16) | 0xdf7bu;
		x_strcopy(hd2.label, "DTPM 38S", 16u);
		if (xsys_ioctl442(fbfd, MSM_IOC_FB0_DP519_MATRIX_HUD, &hd2) != 0 ||
		    hd2.magic != MSM_FB0_DP519_MAGIC ||
		    (hd2.border_glyph_px_pack >> 16) != 508u || (hd2.border_glyph_px_pack & 0xffffu) < 40u ||
		    hd2.hi_lo_px_pack != ((416u << 16) | 320u) || (hd2.off_bg_px_pack >> 16) != 288u ||
		    (508u + (hd2.border_glyph_px_pack & 0xffffu) + 416u + 320u + 288u + (hd2.off_bg_px_pack & 0xffffu)) != 3840u ||
		    hd2.hud_fnv1a == 0u || hd2.shadow_fnv1a == 0u || hd2.hud_draws < 2u) {
			xsys_close(fbfd); xsys_close(soc_fd); xsys_close(kq_main); return 0x7a;
		}

		uint32_t rb_bdr = 0u, rb_glp = 0u, rb_hi = 0u, rb_lo = 0u, rb_off = 0u, rb_bg = 0u, rb_fnv = 2166136261u;
		int fb_ok = 1;
		for (uint32_t r = 0u; r < 16u; r++) {
			x_zero(&g_fbrow_rx491, sizeof(g_fbrow_rx491));
			g_fbrow_rx491.magic = MSM_FB0_ROW_MAGIC;
			g_fbrow_rx491.op    = 2u;
			g_fbrow_rx491.y     = 240u + r;
			if (xsys_ioctl442(fbfd, MSM_IOC_FB0_USER_ROW, &g_fbrow_rx491) != 0 ||
			    g_fbrow_rx491.magic != MSM_FB0_ROW_MAGIC) {
				fb_ok = 0; break;
			}
			for (uint32_t x = 0u; x < 240u; x++) {
				uint16_t px = (uint16_t)(((uint16_t)g_fbrow_rx491.be_rgb565[x * 2u] << 8) |
				                         (uint16_t)g_fbrow_rx491.be_rgb565[x * 2u + 1u]);
				if (px == 0xffffu) rb_bdr++;
				else if (px == 0xffe0u) rb_glp++;
				else if (px == 0x07ffu) rb_hi++;
				else if (px == 0xf81fu) rb_lo++;
				else if (px == 0x7befu) rb_off++;
				else if (px == 0x0010u) rb_bg++;
				else fb_ok = 0;
				rb_fnv ^= (uint32_t)px;
				rb_fnv *= 16777619u;
			}
		}
		if (rb_fnv == 0u) rb_fnv = 1u;
		if (!fb_ok || rb_bdr != 508u || rb_glp != (hd2.border_glyph_px_pack & 0xffffu) ||
		    rb_hi != 416u || rb_lo != 320u || rb_off != 288u ||
		    rb_bg != (hd2.off_bg_px_pack & 0xffffu) ||
		    rb_fnv != hd2.hud_fnv1a || g_fbrow_rx491.shadow_fnv1a != hd2.shadow_fnv1a) {
			xsys_close(fbfd); xsys_close(soc_fd); xsys_close(kq_main); return 0x7a;
		}
		g_shadow_fnv491 = hd2.shadow_fnv1a;
		g_splash_fnv489 = g_shadow_fnv491;
		g_blit_fnv490   = g_shadow_fnv491;
		xsys_close(fbfd);
	}

	/* Stage 4: Full 128/128 Saturated 4x32-Bit /dev Matrix Sweep + All 27 Zero-Copy VCHR SYS_mmap Pages */
	x_zero(g_cmask489, sizeof(g_cmask489));
	g_subsys_seen489 = 0u;
	uint32_t mmap_cap_cnt = 0u, sdev_kind_mask = 0u;
	for (uint32_t idx = 0u; idx < 128u; idx++) {
		struct msm_cdev_catalog_entry484 cat;
		x_zero(&cat, sizeof(cat));
		cat.cdev_index = idx;
		if (xsys_ioctl442(soc_fd, MSM_IOC_CDEV_CATALOG, &cat) != 0 ||
		    cat.magic != MSM_CDEV_CAT_MAGIC || cat.dev_path[0] != '/' ||
		    cat.subsys_id >= 18u || (cat.caps_flags & 0x07u) != 0x07u) {
			xsys_close(soc_fd); xsys_close(kq_main); return 0x7b;
		}
		g_subsys_seen489 |= (1u << cat.subsys_id);
		if ((cat.caps_flags & 0x20u) != 0u) mmap_cap_cnt++;
		int is_rw = (idx == 34u) ? 1 : 0;
		int dfd = xsys_open(cat.dev_path, is_rw ? 2u : 0u, 0u);
		if (dfd < 0) { xsys_close(soc_fd); xsys_close(kq_main); return 0x7c; }
		struct pollfd479 pfd = { dfd, (int16_t)(is_rw ? 0x0005 : 0x0001), 0 };
		int exp_rev = is_rw ? 0x0005 : 0x0001;
		int ok = (xsys_poll449(&pfd, 1u, 0) == 1 && pfd.revents == exp_rev &&
		          check_fd_kq_read489(kq_main, dfd, is_rw ? 2 : 0) == 0);
		if (ok && cat.ioctl_cmd != 0u) {
			uint32_t ibuf[24];
			x_zero(ibuf, sizeof(ibuf));
			if (xsys_ioctl442(dfd, cat.ioctl_cmd, ibuf) != 0 || ibuf[0] != cat.sample_magic) ok = 0;
		} else if (ok) {
			struct msm_standalone_cdev_info486 sdi;
			x_zero(&sdi, sizeof(sdi));
			if (xsys_ioctl442(dfd, MSM_IOC_STANDALONE_INFO, &sdi) != 0 ||
			    sdi.magic != MSM_STANDALONE_MAGIC || sdi.total_cdevs != 128u ||
			    sdi.mmap_capable_cdevs != 127u || sdi.dev_kind > 7u ||
			    (sdi.live_words[0] | sdi.live_words[1] | sdi.live_words[2] | sdi.live_words[3]) == 0u) {
				ok = 0;
			} else {
				sdev_kind_mask |= (1u << sdi.dev_kind);
			}
		}
		xsys_close(dfd);
		if (!ok) { xsys_close(soc_fd); xsys_close(kq_main); return 0x7c; }
		g_cmask489[idx >> 5] |= (1u << (idx & 31u));
	}
	xsys_close(kq_main);
	if (mmap_cap_cnt != 127u || sdev_kind_mask != 0xffu || g_subsys_seen489 != 0x0003ffffu ||
	    (g_cmask489[0] & g_cmask489[1] & g_cmask489[2] & g_cmask489[3]) != 0xffffffffu) {
		xsys_close(soc_fd); return 0x7d;
	}

	{
		int cfg_fd = xsys_open("/dev/cfgpart0", 0u, 0u);
		int gp_fd  = xsys_open("/dev/gpio0", 0u, 0u);
		int s12_fd = xsys_open("/dev/rdisk0s12", 0u, 0u);
		int fbrw   = xsys_open("/dev/fb0", 2u, 0u);
		if (cfg_fd < 0 || gp_fd < 0 || s12_fd < 0 || fbrw < 0) {
			if (fbrw >= 0) xsys_close(fbrw);
			if (s12_fd >= 0) xsys_close(s12_fd);
			if (gp_fd >= 0) xsys_close(gp_fd);
			if (cfg_fd >= 0) xsys_close(cfg_fd);
			xsys_close(soc_fd); return 0x7e;
		}
		if (e2e_mmap_fd488(cfg_fd, 4096u, 1u, 1u, 143360u) != 0xffffffffu ||
		    e2e_mmap_fd488(gp_fd, 4096u, 1u, 1u, 12288u) != 0xffffffffu ||
		    e2e_mmap_fd488(fbrw, 4096u, 1u, 1u, 12288u) != 0xffffffffu ||
		    e2e_mmap_fd488(s12_fd, 4096u, 1u, 1u, 8192u) != 0xffffffffu ||
		    e2e_mmap_fd488(s12_fd, 4096u, 1u, 1u, 131072u) != 0xffffffffu) {
			xsys_close(fbrw); xsys_close(s12_fd); xsys_close(gp_fd); xsys_close(cfg_fd); xsys_close(soc_fd);
			return 0x7e;
		}

		static const uint32_t k_cfg_mags[33] = {
			MSM_VFS_MMAP_MAGIC,   MSM_SPMI_SHM_MAGIC,    MSM_FW_SHM_MAGIC,
			MSM_FAM168_SHM_MAGIC, MSM_CDEV128_SHM_MAGIC, MSM_LIVEHW_SHM_MAGIC,
			MSM_DTB325_SHM_MAGIC, MSM_SP29_SHM_MAGIC,    MSM_BVW4_SHM_MAGIC,
			MSM_STTU_SHM_MAGIC,   MSM_ARVP_SHM_MAGIC,    MSM_GGPH_SHM_MAGIC,
			MSM_DMSH_SHM_MAGIC,   MSM_PEMS_SHM_MAGIC,    MSM_CAP500_SHM_MAGIC,
			MSM_USTC501_SHM_MAGIC,MSM_SDAP502_SHM_MAGIC, MSM_QWV503_SHM_MAGIC,
			MSM_SRBS504_SHM_MAGIC,MSM_HGPH505_SHM_MAGIC, MSM_MGNV506_SHM_MAGIC,
			MSM_PMPN507_SHM_MAGIC,MSM_ACSG508_SHM_MAGIC, MSM_CRGT509_SHM_MAGIC,
			MSM_CAP510_SHM_MAGIC, MSM_FMVF511_SHM_MAGIC, MSM_SMRL512_SHM_MAGIC,
			MSM_BLTL513_SHM_MAGIC,MSM_USGC514_SHM_MAGIC, MSM_SMDP515_SHM_MAGIC,
			MSM_GVFS516_SHM_MAGIC,MSM_IRDM517_SHM_MAGIC, MSM_CSHM518_SHM_MAGIC
		};
		int m27_ok = 1;
		for (uint32_t mi = 0u; mi < 33u; mi++) {
			uint32_t va = e2e_mmap_fd488(cfg_fd, 4096u, 1u, 1u, (mi + 1u) * 4096u);
			if (va == 0u || va >= 0xfffff000u || *(const volatile uint32_t *)va != k_cfg_mags[mi]) m27_ok = 0;
			if (va != 0u && va < 0xfffff000u) (void)xsys_munmap(va, 4096u);
		}
		for (uint32_t ei = 0u; ei < 2u; ei++) {
			uint32_t va = e2e_mmap_fd488(ei == 0u ? gp_fd : s12_fd, 4096u, 1u, 1u, 0u);
			uint32_t em = (ei == 0u) ? MSM_EVRING_MMAP_MAGIC : MSM_GPT_MMAP_MAGIC;
			if (va == 0u || va >= 0xfffff000u || *(const volatile uint32_t *)va != em) m27_ok = 0;
			if (va != 0u && va < 0xfffff000u) (void)xsys_munmap(va, 4096u);
		}
		uint32_t dp_va1 = e2e_mmap_fd488(cfg_fd, 4096u, 1u, 1u, 139264u);
		uint32_t dp_va2 = e2e_mmap_fd488(s12_fd, 4096u, 1u, 1u, 126976u);
		uint32_t fb_va  = e2e_mmap_fd488(fbrw, 4096u, 3u, 1u, 0u);
		xsys_close(fbrw); xsys_close(s12_fd); xsys_close(gp_fd); xsys_close(cfg_fd);

		if (!m27_ok || dp_va1 == 0u || dp_va1 >= 0xfffff000u ||
		    dp_va2 == 0u || dp_va2 >= 0xfffff000u || fb_va == 0u || fb_va >= 0xfffff000u) {
			xsys_close(soc_fd); return 0x7f;
		}

		const volatile struct msm_dtpm519_mmap_hdr519 *dh1 = (const volatile struct msm_dtpm519_mmap_hdr519 *)dp_va1;
		const volatile struct msm_dtpm519_mmap_hdr519 *dh2 = (const volatile struct msm_dtpm519_mmap_hdr519 *)dp_va2;
		const struct msm_fullpipe519_shm38_audit519 *fp = (const struct msm_fullpipe519_shm38_audit519 *)(dp_va1 + 64u);
		const struct msm_dtb325_bank8_disjoint_audit519 *dt = (const struct msm_dtb325_bank8_disjoint_audit519 *)(dp_va1 + 128u);
		const struct msm_pmic8_clk16_therm_audit519 *pc = (const struct msm_pmic8_clk16_therm_audit519 *)(dp_va1 + 640u);

		int slots_ok = (fp->magic == MSM_FULLPIPE519_SHM38_MAGIC && fp->subsys18_mask == 0x0003ffffu && fp->soc519_fnv1a == g_soc_fnv519);
		uint32_t shm_dtxor = fp->soc519_fnv1a, shm_pcxor = 0u, shm_submask = 0u, shm_ndsum = 0u;
		for (uint32_t s = 0u; s < 8u && slots_ok; s++) {
			uint32_t exp_cnt = (s < 5u) ? 41u : 40u;
			if (dt[s].magic != MSM_DTB325_BANK8_MAGIC || (dt[s].node_range_pack & 0xffu) != exp_cnt || dt[s].dt_fnv1a == 0u) slots_ok = 0;
			shm_submask |= dt[s].subsys_bit_mask;
			shm_ndsum   += (dt[s].node_range_pack & 0xffu);
			shm_dtxor   ^= dt[s].dt_fnv1a ^ (s << 6);
			if (pc[s].magic != MSM_PMIC8_CLK16_MAGIC || pc[s].healthy_domains != 16u || pc[s].pc_fnv1a == 0u) slots_ok = 0;
			shm_pcxor   ^= pc[s].pc_fnv1a ^ (s << 7);
		}

		int s38_ok = (slots_ok && shm_submask == 0x0003ffffu && shm_ndsum == 325u &&
		    shm_dtxor == g_dt_xor519 && shm_pcxor == g_pc_xor519 &&
		    dh1->magic == MSM_DTPM519_SHM_MAGIC && dh2->magic == MSM_DTPM519_SHM_MAGIC &&
		    dh1->version >= 519u && dh1->total_cdevs == 128u && dh1->shm_region_count >= 38u &&
		    dh1->dtb8_banks_ok == 8u && dh1->pmic8_clk_ok == 8u &&
		    dh1->pie_suites_total == 90u && dh1->sysctls_total == 49u &&
		    (dh1->cdev_mask[0] & dh1->cdev_mask[1] & dh1->cdev_mask[2] & dh1->cdev_mask[3]) == 0xffffffffu &&
		    dh1->soc_dtb8_fnv_xor == g_dt_xor519 && dh1->pmic8_clk_fnv_xor == g_pc_xor519 &&
		    dh1->dtpm519_mmap_calls >= 2u);

		uint32_t soc_va = e2e_mmap_fd488(soc_fd, 4096u, 1u, 1u, 0u);
		if (soc_va == 0u || soc_va >= 0xfffff000u) s38_ok = 0;
		g_shm_fam_xor489 = 0u;
		if (s38_ok) {
			const volatile struct msm_soc_mmap_hdr484 *sh_soc = (const volatile struct msm_soc_mmap_hdr484 *)soc_va;
			const volatile uint32_t *fsamp = (const volatile uint32_t *)(soc_va + 256u);
			if (sh_soc->magic != MSM_SHM_TELEM_MAGIC || sh_soc->version < 519u || sh_soc->total_cdevs != 128u) s38_ok = 0;
			uint32_t total_nodes = 0u;
			for (uint32_t f = 0u; f < 168u && s38_ok; f++) {
				struct msm_drv_fam_info479 fi;
				x_zero(&fi, sizeof(fi));
				fi.index = f;
				if (xsys_ioctl442(soc_fd, MSM_IOC_DRV_QUERY_FAM, &fi) != 0 || fi.hw_sample_val != fsamp[f]) s38_ok = 0;
				total_nodes += fi.node_count;
				g_shm_fam_xor489 ^= fsamp[f] ^ (fi.node_count << (f & 15u));
			}
			if (total_nodes != 325u) s38_ok = 0;
		}
		if (soc_va != 0u && soc_va < 0xfffff000u) (void)xsys_munmap(soc_va, 4096u);
		(void)xsys_munmap(dp_va1, 4096u);
		(void)xsys_munmap(dp_va2, 4096u);
		if (!s38_ok) { (void)xsys_munmap(fb_va, 4096u); xsys_close(soc_fd); return 0x80; }

		volatile struct msm_fb0_mmap_hdr484 *fbh = (volatile struct msm_fb0_mmap_hdr484 *)fb_va;
		uint32_t fb_w0 = fbh->fb_writes;
		fbh->req_y0 = 306u;
		fbh->req_y1 = 320u;
		fbh->req_rgb565 = 0x07e0u;
		__atomic_store_n(&fbh->req_seq, 0x5191u, __ATOMIC_RELEASE);
		struct msm_iomap_stats484 ist;
		x_zero(&ist, sizeof(ist));
		if (xsys_ioctl442(soc_fd, MSM_IOC_SHM_REFRESH, &ist) != 0 ||
		    fbh->ack_seq != 0x5191u || fbh->last_rgb565 != 0x07e0u || fbh->fb_writes <= fb_w0) {
			(void)xsys_munmap(fb_va, 4096u); xsys_close(soc_fd); return 0x83;
		}
		(void)xsys_munmap(fb_va, 4096u);

		struct msm_drv_complete519_u c519i, c519r;
		x_zero(&c519i, sizeof(c519i));
		x_zero(&c519r, sizeof(c519r));
		int urfd = xsys_open("/dev/urandom", 0u, 0u);
		int uok = (urfd >= 0 && xsys_ioctl442(urfd, MSM_IOC_DRV_COMP519, &c519r) == 0 &&
		    c519r.magic == MSM_DRV_COMP519_MAGIC && c519r.dtb8_banks_ok == 8u && c519r.pmic8_clk_ok == 8u);
		if (urfd >= 0) xsys_close(urfd);
		if (!uok || xsys_ioctl442(soc_fd, MSM_IOC_DRV_COMP519, &c519i) != 0 ||
		    c519i.magic != MSM_DRV_COMP519_MAGIC || c519i.total_cdevs != 128u ||
		    c519i.dtb8_banks_ok != 8u || c519i.pmic8_clk_ok != 8u ||
		    c519i.dtpm519_total_xor != g_dtpm_total_xor519) {
			xsys_close(soc_fd); return 0x81;
		}
	}
	xsys_close(soc_fd);

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(306u, 320u, 0x07e0u, &fb_hash) != 0 || fb_hash == 0u) return 0x84;

	/* Stage 5: 4-Core Cortex-A7 SMP GCD Workqueue Concurrent DTPM519 + dtpm519_shm + FAT16 + ext4 Stress */
	uint32_t img_before = xsys_dyld_image_count();
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u || xsys_dyld_image_count() != (img_before + 1u)) return 0x85;
	g_plug_fn479 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn479 == 0u || xsys_dispatch_wq_init() != 0) return 0x85;
	uint32_t wq_base = xsys_wq_done_count();
	g_plug_xor479 = 0u;
	g_wq_drv_ok479 = 0u;
	for (uint32_t i = 0u; i < 4u; i++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker519, (uint32_t)&g_slots479[i], 1u) != 0) return 0x86;
	}
	for (uint32_t spin = 0u; spin < 6000000u; spin++) {
		if ((xsys_wq_done_count() - wq_base) >= 4u) break;
		if ((spin & 0x3ffu) == 0u) xsys_swtch_pri();
	}
	if ((xsys_wq_done_count() - wq_base) < 4u || g_wq_drv_ok479 != 0x0fu || g_plug_xor479 == 0u) return 0x86;
	if (xsys_dlclose(ph) != 0 || xsys_dyld_image_count() != img_before) return 0x86;

	void *stk_top = (void *)(((uint32_t)&g_bthr_stk489[128]) & ~15u);
	__atomic_store_n(&g_bthr_magic489, 0u, __ATOMIC_SEQ_CST);
	int brc = xsys_bsdthread_create474((void *)((uint32_t)&bthr_entry519 & ~1u), (void *)0x5190u, stk_top, (void *)0, 0x01000000u);
	if (brc == -1 || brc == 0) return 0x87;
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (__atomic_load_n(&g_bthr_magic489, __ATOMIC_SEQ_CST) != 0u) break;
		if ((spin & 0x1ffu) == 0u) xsys_swtch_pri();
	}
	if ((__atomic_load_n(&g_bthr_magic489, __ATOMIC_SEQ_CST) >> 8) != 0x519bu) return 0x87;

	/* Stage 6: PF_SYSTEM socctl opt=9..47 + Dual-Stack Skywalk Flowswitch */
	uint32_t sky_pkts = 0u;
	int nrc = run_e2e_network_telem489(&sky_pkts);
	if (nrc != 0) return 0xc0 - nrc;
	if (sky_pkts != 2u) return 0x88;

	/* Stage 7: Guarded Mach Port + Out-of-Line bplist00 XPC 90th-App Report ("DP519") */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u, 8u, 0x5190cafeu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x5191;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)xsys_getpid();
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x5192 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 8u || !x_memeq(sptr, "DTPM_519", 8u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv479 kvs[6];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "dtb8";      kvs[0].vtype = 1u; kvs[0].u64_val = (uint64_t)g_comp519.dtb8_banks_ok;
	kvs[1].key = "pmic8";     kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)g_comp519.pmic8_clk_ok;
	kvs[2].key = "soc_fnv";   kvs[2].vtype = 1u; kvs[2].u64_val = (uint64_t)g_comp519.soc519_fnv1a;
	kvs[3].key = "shm_pages"; kvs[3].vtype = 1u; kvs[3].u64_val = (uint64_t)g_comp519.shm_region_count;
	kvs[4].key = "status";    kvs[4].vtype = 2u; kvs[4].ptr_val = "DP519"; kvs[4].ptr_len = 5u;
	kvs[5].key = "wq_xor";    kvs[5].vtype = 1u; kvs[5].u64_val = (uint64_t)g_plug_xor479;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 6u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x5193;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x5194) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, hs);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x10;
}
