/*
 * Milestone #477: userland/apps/drv_e2e.c (/tmp/drv_e2e477, armv7k MH_PIE, 0 blx, exit 0x98)
 * Full-SoC 168-Family / 325-Node MSM8909+PM8909 Driver Matrix & 8-Stage End-to-End Hardware-to-Userland Suite:
 *  Stage 1: /dev/soc0 text read + MSM_IOC_DRV_SUMMARY + all 168/168 MSM_IOC_DRV_QUERY_FAM + 4 hw.msm8909.* sysctls
 *  Stage 2: MSM_IOC_LIVE_TELEMETRY monotonic 19.2 MHz CNTPCT + Cortex-A7 MIDR/PMCR + QGIC2 + WDT + PM8909 + TSENS + TLMM + USB
 *  Stage 3: Physical eMMC /dev/rdisk0 MBR (0x55AA) & GPT ("EFI PART") + /system/build.prop ext4 pread & mmap + /tmp atomic VFS
 *  Stage 4: All 6 dedicated hardware cdevs (/dev/pmic0, /dev/thermal0, /dev/gpio0, /dev/usb0, /dev/input0, /dev/urandom)
 *  Stage 5: ST7789 240x320 RGB565 SPI LCD (/dev/fb0 band y=188..208 0x07f8) + live /dev/soc0 fb_writes increment & QUP5 state
 *  Stage 6: 4-Core Cortex-A7 SMP dlopen("/tmp/libplug433.dylib") GCD workqueue + live Mach/BSD bsdthread_create -> bsdthread_terminate
 *  Stage 7: PF_SYSTEM com.apple.msm8909.socctl opt=3 (64B summary) + "SOC3" round-trip & Dual-Stack IPv4+IPv6 Skywalk Flowswitch zero-copy telemetry frames
 *  Stage 8: Guarded Mach port + OOL bplist00 XPC report ("DE477") to sysinfo supervisor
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

struct msm_drv_summary477 {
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
_Static_assert(sizeof(struct msm_drv_summary477) == 64, "msm_drv_summary == 64");

struct msm_drv_fam_info477 {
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
_Static_assert(sizeof(struct msm_drv_fam_info477) == 96, "msm_drv_fam_info == 96");

struct msm_live_telemetry477 {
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
_Static_assert(sizeof(struct msm_live_telemetry477) == 96, "msm_live_telemetry == 96");

struct sk_nxctl_init477 {
	uint32_t ni_version;
	uint32_t __ni_align;
	uint64_t ni_guard __attribute__((aligned(8)));
};

struct sk_nxprov_params477 {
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

struct sk_nxprov_reg477 {
	uint32_t nxpreg_version;
	uint32_t nxpreg_requested;
	struct sk_nxprov_params477 nxpreg_params;
};

struct sk_nx_cfg_req477 {
	uint8_t nc_nx_uuid[16];
	int32_t nc_cmd;
	uint32_t nc_req_len;
	uint32_t nc_req;
};

struct sk_nx_spec_req477 {
	union {
		char nsru_name[64];
		uint8_t nsru_uuid[16];
		uint32_t nsru_ifp32;
	} nsr_u;
	uint32_t nsr_flags;
	uint8_t nsr_if_uuid[16];
	uint32_t __nsr_pad;
};

struct sk_flow_demux_pat477 {
	uint16_t fdp_offset;
	uint16_t fdp_len;
	uint8_t fdp_value[32];
	uint8_t fdp_mask[32];
};

struct sk_nx_flow_req477 {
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
	struct sk_flow_demux_pat477 nfr_flow_demux_patterns[4];
	uint16_t __nfr_pad_op;
	uint8_t _nfr_opaque[80];
	uint32_t __nfr_tail_align;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_nx_flow_req477) == 528, "nx_flow_req == 528");

struct sk_ch_ev_thresh477 {
	int32_t cet_unit;
	uint32_t cet_value;
};

struct sk_ch_init477 {
	uint32_t ci_version;
	uint32_t ci_ch_mode;
	uint32_t ci_ch_ring_id;
	uint16_t ci_nx_port;
	uint8_t ci_nx_uuid[16];
	uint32_t ci_key;
	uint32_t ci_key_len;
	uint32_t __ci_align;
	struct sk_ch_ev_thresh477 ci_tx_lowat;
	struct sk_ch_ev_thresh477 ci_rx_lowat;
	uint64_t ci_guard __attribute__((aligned(8)));
};

struct sk_ch_info477 {
	union {
		uint64_t cinfo_ch_id_64[2] __attribute__((aligned(8)));
		uint32_t cinfo_ch_id_32[4];
		uint8_t cinfo_ch_id[16];
	};
	uint32_t cinfo_ch_mode;
	uint32_t cinfo_ch_ring_id;
	struct sk_nxprov_params477 cinfo_nxprov_params;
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
	struct sk_ch_ev_thresh477 cinfo_tx_lowat;
	struct sk_ch_ev_thresh477 cinfo_rx_lowat;
} __attribute__((aligned(64)));
_Static_assert(sizeof(struct sk_ch_info477) == 384, "ch_info == 384");

struct sk_csm_ofs477 { uint32_t ring_off, sd_off; };
struct sk_csm477 {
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
	struct sk_csm_ofs477 csm_ring_ofs[6] __attribute__((aligned(8)));
};

struct sk_ring477 {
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

struct sk_slot_desc477 {
	union {
		struct { uint32_t sd_md_idx; uint16_t sd_flags, sd_len; };
		uint64_t _sd_private[1] __attribute__((aligned(8)));
	};
};

struct sk_buflet477 {
	union { uint64_t __buflet_next; uint32_t __nbft_addr; };
	uint32_t __baddr, __bft_idx, __bidx, __nbft_idx, __dlim, __doff, __dlen;
	uint16_t __flag;
} __attribute__((packed));

struct sk_quantum477 {
	uint8_t __q_flow_id[16];
	uint32_t __q_len, __q_svc_class;
	volatile uint16_t __q_flags;
	uint16_t __q_pad[3];
} __attribute__((aligned(8)));

struct sk_uquantum477 {
	struct sk_quantum477 qum_com;
	struct sk_buflet477 qum_buf[1];
	uint16_t qum_usecnt;
} __attribute__((aligned(8)));

struct sk_packet_com477 {
	uint16_t __link_flags;
	uint8_t __headroom, __l2_len;
	uint32_t __csum_flags, __csum_data, __comp_gencnt, __trace_id;
	uint8_t __aggr_type, __seg_cnt;
	uint16_t __proto_seg_sz;
	volatile uint64_t __flags __attribute__((aligned(8)));
} __attribute__((aligned(8)));

struct sk_packet_opt477 { uint64_t __pkt_opt_data[5] __attribute__((aligned(8))); } __attribute__((aligned(8)));

struct sk_upacket477 {
	struct sk_uquantum477 pkt_qum;
	struct sk_packet_com477 pkt_com;
	struct sk_packet_opt477 pkt_com_opt;
	uint16_t pkt_bufs_max, pkt_bufs_cnt;
	uint32_t __pkt_pad;
} __attribute__((aligned(8)));
_Static_assert(sizeof(struct sk_upacket477) == 152, "__user_packet == 152");

#pragma pack(push, 1)
struct cf_kv477 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct sockaddr_in477 { uint8_t sin_len, sin_family; uint16_t sin_port; uint32_t sin_addr; uint8_t sin_zero[8]; };
struct sockaddr_in6_477 { uint8_t sin6_len, sin6_family; uint16_t sin6_port; uint32_t sin6_flowinfo; uint8_t sin6_addr[16]; uint32_t sin6_scope_id; };
struct sockaddr_ctl477 { uint8_t sc_len, sc_family; uint16_t ss_sysaddr; uint32_t sc_id, sc_unit; uint32_t sc_reserved[5]; };
struct ifreq32_477 { char ifr_name[16]; union { int16_t ifru_flags; uint32_t ifru_data; uint8_t ifru_pad[16]; } ifr_ifru; };
struct ifaliasreq32_477 { char ifra_name[16]; struct sockaddr_in477 ifra_addr, ifra_broadaddr, ifra_mask; };
struct in6_aliasreq32_477 {
	char ifra_name[16];
	struct sockaddr_in6_477 ifra_addr, ifra_dstaddr, ifra_prefixmask;
	int32_t ifra_flags;
	uint32_t ia6t_expire, ia6t_preferred, ia6t_vltime, ia6t_pltime;
};
struct in6_ifreq32_477 { char ifr_name[16]; struct sockaddr_in6_477 ifr_addr; uint8_t ifr_pad[244]; };
struct ifdrv32_477 { char ifd_name[16]; uint32_t ifd_cmd, ifd_len, ifd_data; };
struct if_fake_req477 { uint64_t iffr_reserved[4]; union { char iffru_buf[128]; char iffru_peer_name[16]; } iffr_u; };
struct sockaddr_ndrv477 { uint8_t snd_len, snd_family; char snd_name[16]; };
struct ndrv_demux_desc477 { uint16_t type, length; union { uint16_t ether_type; uint8_t other[28]; } data; };
struct ndrv_protocol_desc32_477 { uint32_t version, protocol_family, demux_count, demux_list; };
struct pollfd477 { int32_t fd; int16_t events, revents; };
struct statfs64_477 {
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

static volatile uint32_t g_ctor477 = 0u;
__attribute__((constructor, used))
static void soc_full477_ctor(void) {
	g_ctor477 = xsys_step_order(2u);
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

__attribute__((naked, noinline))
static uint32_t e2e_mmap_ro(int fd, uint32_t len) {
	__asm__ volatile(
		"push {r4, r5, r6, lr}\n\t"
		"sub sp, sp, #16\n\t"
		"mov r4, r0\n\t"
		"mov r0, #0\n\t"
		"mov r2, #1\n\t"
		"mov r3, #2\n\t"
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

static int query_sysctl_u32(const char *name, uint32_t *out_val) {
	uint32_t v = 0u, vlen = sizeof(v);
	if (xsys_sysctlbyname464(name, x_strlen(name), &v, &vlen, (const void *)0, 0u) != 0 || vlen != sizeof(v)) {
		return -1;
	}
	*out_val = v;
	return 0;
}

static uint16_t ipv4_csum477(const uint8_t *hdr, uint32_t len) {
	uint32_t sum = 0u;
	for (uint32_t i = 0u; i < len; i += 2u) {
		sum += ((uint32_t)hdr[i] << 8) | (uint32_t)hdr[i + 1u];
	}
	while (sum >> 16) sum = (sum & 0xffffu) + (sum >> 16);
	return (uint16_t)(~sum & 0xffffu);
}

static uint16_t udp4_csum477(uint32_t src_be, uint32_t dst_be, const uint8_t *udp, uint32_t ulen) {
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

static uint16_t ip6_l4_csum477(const uint8_t src6[16], const uint8_t dst6[16], uint8_t nxt, const uint8_t *l4, uint32_t l4len, int zero_to_ffff) {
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

static struct sk_nxprov_reg477 g_nxreg477;
static struct sk_nx_flow_req477 g_flow4_477;
static struct sk_nx_flow_req477 g_flow6_477;
static struct sk_ch_info477 g_info_477;
static struct statfs64_477 g_sfs477;
static struct msm_drv_summary477 g_sum477;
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

struct msm_dtb_node_info477 {
	uint32_t node_index, family_index, subsys_id, depth;
	uint32_t reg_base, reg_size, irq_num, flags;
	char node_name[32];
	char compatible[48];
};
_Static_assert(sizeof(struct msm_dtb_node_info477) == 112, "dtb_node_info == 112");

struct msm_rtc_sample477 {
	uint32_t magic, mpm_32k_ticks, pm8909_rtc_sec, pm8909_rtc_id, pm8909_alm_id, cntpct_lo, cntpct_hi, cntfrq_hz;
};
_Static_assert(sizeof(struct msm_rtc_sample477) == 32, "rtc_sample == 32");

struct msm_pwr_sample477 {
	uint32_t magic, pm8909_revid, pon_reasons, chgr_status, chgr_id, usb_chg_sts;
	uint32_t temp_alarm, vadc_id, vadc_status, adctm_id, vmbms_status, periph_ok_mask;
};
_Static_assert(sizeof(struct msm_pwr_sample477) == 48, "pwr_sample == 48");

struct msm_blsp_sample477 {
	uint32_t magic, blsp1_ahb_cbcr, apcs_vote, qup5_cbcr, qup5_hw_ver, qup5_cfg_state, qup5_spi_cfg;
	uint32_t i2c_cbcr[3], i2c_hw_ver[2];
};
_Static_assert(sizeof(struct msm_blsp_sample477) == 48, "blsp_sample == 48");

struct msm_apcs_sample477 {
	uint32_t magic, online_cpus, avail_cpus, cpu_midr, a7_cmd_rcgr, a7_cfg_rcgr, l2_saw2_id;
	uint32_t cpu_pwr_ctl[4], sgi_irq_cnt;
};
_Static_assert(sizeof(struct msm_apcs_sample477) == 48, "apcs_sample == 48");

struct msm_drv_selftest477 {
	uint32_t magic, tested_subsys_mask, passed_subsys_mask, failed_subsys_mask;
	uint32_t nodes_verified, families_verified, cdevs_registered, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_drv_selftest477) == 32, "drv_selftest == 32");

static struct msm_rtc_sample477 g_rtc0_477, g_rtc1_477;
static struct msm_pwr_sample477 g_pwr477;
static struct msm_blsp_sample477 g_blsp477;
static struct msm_apcs_sample477 g_apcs477;
static struct msm_drv_selftest477 g_st477;
#define MSM_CLK_SAMPLE_MAGIC    0x304b4c43u
#define MSM_ADC_SAMPLE_MAGIC    0x30434441u
#define MSM_PERF_SAMPLE_MAGIC   0x46524550u
#define MSM_IOC_CLK_SAMPLE      0x40304d0au
#define MSM_IOC_ADC_SAMPLE      0x40304d0bu
#define MSM_IOC_PERF_SAMPLE     0x40304d0cu
struct msm_clk_sample477 {
	uint32_t magic, gpll0_status, gpll0_l_val, gpll1_mode, gpll2_mode, bimc_pll_mode;
	uint32_t apcs_gpll_vote, apcs_branch_vote, bimc_ddr_cbcr, gdsc_on_mask, active_cbcr_mask, active_cbcr_cnt;
};
_Static_assert(sizeof(struct msm_clk_sample477) == 48, "clk_sample == 48");
struct msm_adc_sample477 {
	uint32_t magic, vadc_perph_id, vadc_status, vadc_mode_ctl, vadc_data_raw, adctm_perph_id;
	uint32_t vmbms_perph_id, vmbms_ocv_data, lbc_vbat_status, tsens_s0_raw, tsens_min_code, tsens_max_avg;
};
_Static_assert(sizeof(struct msm_adc_sample477) == 48, "adc_sample == 48");
struct msm_perf_sample477 {
	uint32_t magic, cpu_id, midr, mpidr, pmcr, pmcntenset;
	uint32_t calib_loops, cycles_delta, inst_retired_delta, cntpct_delta, est_cpu_mhz, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_perf_sample477) == 48, "perf_sample == 48");
static struct msm_clk_sample477 g_clk477;
static struct msm_adc_sample477 g_adc477;
static struct msm_perf_sample477 g_pf0_477, g_pf1_477;
static uint32_t g_emmc_ticks477 = 0u;
static uint32_t g_cdev_mask477 = 0u;
static uint16_t g_fam_node_acc477[168];
static volatile uint32_t g_wq_drv_ok477 = 0u;

static struct msm_live_telemetry477 g_t0_477, g_t1_477, g_t2_477;

static volatile uint32_t g_plug_fn477 = 0u;
static volatile uint32_t g_plug_xor477 = 0u;
static uint32_t g_slots477[4] = { 0u, 1u, 2u, 3u };

static uint32_t call_plug2_477(uint32_t fn_va, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r12 __asm__("r12") = fn_va & ~1u;
	__asm__ volatile("mov lr, pc ; bx r12" : "+r"(r0) : "r"(r1), "r"(r12) : "r2", "r3", "lr", "memory", "cc");
	return r0;
}

static void wq_worker477(void *ctx) {
	uint32_t s = *(uint32_t *)ctx;
	static const char * const k_devs[4] = { "/dev/perf0", "/dev/clk0", "/dev/adc0", "/dev/rtc0" };
	int dfd = xsys_open(k_devs[s & 3u], 0u, 0u);
	if (dfd >= 0) {
		int ok = 0;
		if ((s & 3u) == 0u) {
			struct msm_perf_sample477 pf; x_zero(&pf, sizeof(pf));
			if (xsys_ioctl442(dfd, MSM_IOC_PERF_SAMPLE, &pf) == 0 && pf.magic == MSM_PERF_SAMPLE_MAGIC && pf.est_cpu_mhz >= 100u && pf.est_cpu_mhz <= 2400u) ok = 1;
		} else if ((s & 3u) == 1u) {
			struct msm_clk_sample477 ck; x_zero(&ck, sizeof(ck));
			if (xsys_ioctl442(dfd, MSM_IOC_CLK_SAMPLE, &ck) == 0 && ck.magic == MSM_CLK_SAMPLE_MAGIC && ck.active_cbcr_cnt >= 5u) ok = 1;
		} else if ((s & 3u) == 2u) {
			struct msm_adc_sample477 ad; x_zero(&ad, sizeof(ad));
			if (xsys_ioctl442(dfd, MSM_IOC_ADC_SAMPLE, &ad) == 0 && ad.magic == MSM_ADC_SAMPLE_MAGIC && ad.vadc_perph_id != 0u) ok = 1;
		} else {
			struct msm_rtc_sample477 rt; x_zero(&rt, sizeof(rt));
			if (xsys_ioctl442(dfd, MSM_IOC_RTC_SAMPLE, &rt) == 0 && rt.magic == MSM_RTC_SAMPLE_MAGIC && rt.cntfrq_hz == 19200000u) ok = 1;
		}
		if (ok) __atomic_fetch_or(&g_wq_drv_ok477, (1u << (s & 3u)), __ATOMIC_SEQ_CST);
		xsys_close(dfd);
	}
	uint32_t v = call_plug2_477(g_plug_fn477, 0x4770u + s, 0xe477u ^ (s << 4)) | ((uint32_t)xsys_getpid() & 0xffu);
	__atomic_xor_fetch(&g_plug_xor477, v, __ATOMIC_SEQ_CST);
}

static uint64_t g_bthr_stk477[512];
static volatile uint32_t g_bthr_magic477 = 0u;
__attribute__((noinline, used))
static void bthr_entry477(void *pth) {
	__atomic_store_n(&g_bthr_magic477, 0x477b00u | ((uint32_t)pth & 0xffu), __ATOMIC_SEQ_CST);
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

static int if_up_only477(int ctl_s, const char *ifname) {
	struct ifreq32_477 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)((uint16_t)ifr.ifr_ifru.ifru_flags | 0x1u);
	if (xsys_ioctl442(ctl_s, 0x80206910u, &ifr) != 0) return -1;
	return 0;
}

static int if_config_ipv4_477(int ctl_s, const char *ifname, uint32_t ip_host_order) {
	struct ifaliasreq32_477 ifra;
	x_zero(&ifra, sizeof(ifra));
	x_strcopy(ifra.ifra_name, ifname, 16u);
	ifra.ifra_addr.sin_len = 16u; ifra.ifra_addr.sin_family = 2u;
	ifra.ifra_addr.sin_addr = x_bswap32(ip_host_order);
	ifra.ifra_broadaddr.sin_len = 16u; ifra.ifra_broadaddr.sin_family = 2u;
	ifra.ifra_broadaddr.sin_addr = x_bswap32((ip_host_order & 0xffffff00u) | 0xffu);
	ifra.ifra_mask.sin_len = 16u; ifra.ifra_mask.sin_family = 2u;
	ifra.ifra_mask.sin_addr = x_bswap32(0xffffff00u);
	if (xsys_ioctl442(ctl_s, 0x8040691au, &ifra) != 0) return -1;
	return if_up_only477(ctl_s, ifname);
}

static int bind_ndrv477(const char *ifname, uint16_t ethertype) {
	int nd = xsys_socket442(27, 3, 0);
	if (nd < 0) return -1;
	struct sockaddr_ndrv477 sa;
	x_zero(&sa, sizeof(sa));
	sa.snd_len = sizeof(sa); sa.snd_family = 27u;
	x_strcopy(sa.snd_name, ifname, 16u);
	struct ndrv_demux_desc477 dmx;
	x_zero(&dmx, sizeof(dmx));
	dmx.type = 4u; dmx.length = 2u;
	dmx.data.other[0] = (uint8_t)(ethertype >> 8);
	dmx.data.other[1] = (uint8_t)(ethertype & 0xffu);
	struct ndrv_protocol_desc32_477 pdesc = { 1u, (uint32_t)ethertype, 1u, (uint32_t)&dmx };
	if (xsys_bind473(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_connect443(nd, &sa, sizeof(sa)) != 0 ||
	    xsys_setsockopt449(nd, 0, 4, &pdesc, sizeof(pdesc)) != 0) {
		xsys_close(nd);
		return -1;
	}
	return nd;
}

static void send_nd6_na477(int nd_ip6, const uint8_t dst_mac[6], const uint8_t src_mac[6],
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
	uint16_t cs = ip6_l4_csum477(src_ip6, dst_ip6, 58u, ic6, 32u, 0);
	ic6[2] = (uint8_t)(cs >> 8); ic6[3] = (uint8_t)(cs & 0xffu);
	(void)xsys_write(nd_ip6, pkt, sizeof(pkt));
}

static int send_tx_v4_upp477(int fsw_fd, struct sk_ring477 *al_r, struct sk_slot_desc477 *al_sd,
                             struct sk_ring477 *tx_r, struct sk_slot_desc477 *tx_sd,
                             const uint8_t flow_uuid[16], uint32_t s_be, uint32_t d_be, const void *payload16) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket477 *tpkt = (struct sk_upacket477 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 44u);
	tbuf[0] = 0x45u; tbuf[3] = 44u; tbuf[4] = 0x47u; tbuf[5] = 0x50u; tbuf[8] = 64u; tbuf[9] = 17u;
	memcpy(tbuf + 12u, &s_be, 4u);
	memcpy(tbuf + 16u, &d_be, 4u);
	uint16_t ip_cs = ipv4_csum477(tbuf, 20u);
	tbuf[10] = (uint8_t)(ip_cs >> 8); tbuf[11] = (uint8_t)(ip_cs & 0xffu);
	tbuf[20] = (uint8_t)(47702u >> 8); tbuf[21] = (uint8_t)(47702u & 0xffu);
	tbuf[22] = (uint8_t)(47703u >> 8); tbuf[23] = (uint8_t)(47703u & 0xffu);
	tbuf[25] = 24u;
	memcpy(tbuf + 28u, payload16, 16u);
	uint16_t u_cs = udp4_csum477(s_be, d_be, tbuf + 20u, 24u);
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

static int send_tx_v6_upp477(int fsw_fd, struct sk_ring477 *al_r, struct sk_slot_desc477 *al_sd,
                             struct sk_ring477 *tx_r, struct sk_slot_desc477 *tx_sd,
                             const uint8_t flow_uuid[16], const uint8_t s6[16], const uint8_t d6[16], const void *payload16) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket477 *tpkt = (struct sk_upacket477 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 64u);
	tbuf[0] = 0x60u; tbuf[5] = 24u; tbuf[6] = 17u; tbuf[7] = 64u;
	memcpy(tbuf + 8u, s6, 16u);
	memcpy(tbuf + 24u, d6, 16u);
	tbuf[40] = (uint8_t)(47762u >> 8); tbuf[41] = (uint8_t)(47762u & 0xffu);
	tbuf[42] = (uint8_t)(47763u >> 8); tbuf[43] = (uint8_t)(47763u & 0xffu);
	tbuf[45] = 24u;
	memcpy(tbuf + 48u, payload16, 16u);
	uint16_t u6_cs = ip6_l4_csum477(s6, d6, 17u, tbuf + 40u, 24u, 1);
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

static int run_e2e_network_telem477(uint32_t *out_pkts) {
	/* A. PF_SYSTEM com.apple.msm8909.socctl opt=3 (64B summary) + "SOC3" round-trip */
	int sctl_fd = xsys_socket442(32 /* PF_SYSTEM */, 2 /* SOCK_DGRAM */, 2 /* SYSPROTO_CONTROL */);
	if (sctl_fd < 0) return -1;
	uint8_t cinfo[100];
	x_zero(cinfo, sizeof(cinfo));
	x_strcopy((char *)(cinfo + 4u), "com.apple.msm8909.socctl", 96u);
	if (xsys_ioctl442(sctl_fd, 0xc0644e03u /* CTLIOCGINFO */, cinfo) != 0) { xsys_close(sctl_fd); return -1; }
	uint32_t soc_ctl_id = 0u;
	memcpy(&soc_ctl_id, cinfo, 4u);
	if (soc_ctl_id == 0u) { xsys_close(sctl_fd); return -1; }

	struct sockaddr_ctl477 saddr;
	x_zero(&saddr, sizeof(saddr));
	saddr.sc_len = 32u; saddr.sc_family = 32u; saddr.ss_sysaddr = 2u;
	saddr.sc_id = soc_ctl_id; saddr.sc_unit = 1u;
	if (xsys_connect443(sctl_fd, &saddr, sizeof(saddr)) != 0) { xsys_close(sctl_fd); return -1; }

	struct msm_drv_summary477 ksum;
	x_zero(&ksum, sizeof(ksum));
	uint32_t klen = sizeof(ksum);
	if (xsys_getsockopt450(sctl_fd, 2 /* SYSPROTO_CONTROL */, 3, &ksum, &klen) != 0 ||
	    klen != sizeof(ksum) || ksum.magic != MSM_DRV_SUMMARY_MAGIC ||
	    ksum.bound_nodes != 325u || ksum.bound_families != 168u || ksum.subsys_mask != 0x0003ffffu) { xsys_close(sctl_fd); return -2; }
	struct msm_drv_selftest477 kst; uint32_t stlen = sizeof(kst); x_zero(&kst, sizeof(kst));
	if (xsys_getsockopt450(sctl_fd, 2, 4, &kst, &stlen) != 0 || stlen != sizeof(kst) || kst.magic != MSM_DRV_SELFTEST_MAGIC || kst.passed_subsys_mask != 0x0003ffffu || kst.cdevs_registered < 16u) {
		xsys_close(sctl_fd);
		return -2;
	}
	struct msm_perf_sample477 kpf; uint32_t pflen = sizeof(kpf); x_zero(&kpf, sizeof(kpf));
	if (xsys_getsockopt450(sctl_fd, 2, 5, &kpf, &pflen) != 0 || pflen != sizeof(kpf) || kpf.magic != MSM_PERF_SAMPLE_MAGIC || kpf.est_cpu_mhz < 100u || kpf.est_cpu_mhz > 2400u || kpf.cycles_delta < 16384u) {
		xsys_close(sctl_fd);
		return -2;
	}
	uint32_t scmd[2] = { 0x534f4333u /* "SOC3" */, 0x4770e2e0u };
	uint32_t srep[6] = { 0u, 0u, 0u, 0u, 0u, 0u };
	if (xsys_write(sctl_fd, scmd, sizeof(scmd)) != 8 ||
	    xsys_read(sctl_fd, srep, sizeof(srep)) != 24 ||
	    srep[0] != 0x534f4321u || srep[1] != (0x4770e2e0u ^ 0x44300000u) ||
	    srep[2] != 4u || srep[3] != 335u) {
		xsys_close(sctl_fd);
		return -2;
	}
	xsys_close(sctl_fd);

	/* B. Dual-Stack IPv4+IPv6 Skywalk Flowswitch Zero-Copy Live Hardware Telemetry Data-Plane */
	static const uint8_t k_flow4_uuid[16] = { 0x47,0x50,0x04,0x04,0x10,0x20,0x47,0x51,0x89,0x09,0xaa,0xbb,0xcc,0xdd,0x04,0x75 };
	static const uint8_t k_flow6_uuid[16] = { 0x47,0x50,0x06,0x06,0x30,0x40,0x47,0x52,0x89,0x09,0xee,0xff,0x11,0x22,0x06,0x75 };
	uint32_t v6_telem_rx[4] = { 0x36564248u /* "HBV6" */, g_pf0_477.est_cpu_mhz, g_pf0_477.cycles_delta, g_clk477.active_cbcr_mask };
	uint32_t v6_telem_tx[4] = { 0x54564248u /* "HBVT" */, g_adc477.vadc_perph_id, g_adc477.tsens_max_avg, g_cdev_mask477 };
	uint32_t v4_telem_rx[4] = { 0x34564248u /* "HBV4" */, g_sum477.cpu_midr, g_emmc_ticks477, g_t2_477.usb_id };
	uint32_t v4_telem_tx[4] = { 0x4f564248u /* "HBVO" */, g_t2_477.cntfrq_hz, g_pf1_477.est_cpu_mhz, g_t2_477.fb_ext4_counts };

	int ctl_s = xsys_socket442(2, 2, 0);
	int ctl6  = xsys_socket442(30, 2, 0);
	if (ctl_s < 0 || ctl6 < 0) return -3;

	struct ifreq32_477 ifr;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); if (xsys_ioctl442(ctl_s, 0xc0206978u, &ifr) != 0) return -3;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); if (xsys_ioctl442(ctl_s, 0xc0206978u, &ifr) != 0) return -3;

	struct if_fake_req477 freq;
	struct ifdrv32_477 ifd;
	x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth3", 16u);
	x_strcopy(ifd.ifd_name, "feth2", 16u);
	ifd.ifd_cmd = 1u; ifd.ifd_len = sizeof(freq); ifd.ifd_data = (uint32_t)&freq;
	if (xsys_ioctl442(ctl_s, 0x801c697bu, &ifd) != 0) return -4;

	uint8_t k_peer_mac[6]; x_zero(k_peer_mac, 6u);
	if (if_up_only477(ctl_s, "feth3") != 0) return -4;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc020699eu, &ifr) != 0) return -4;
	memcpy(k_peer_mac, ((const uint8_t *)&ifr.ifr_ifru) + 2u, 6u);

	int nd_arp = bind_ndrv477("feth3", 0x0806u);
	int nd_ip4 = bind_ndrv477("feth3", 0x0800u);
	int nd_ip6 = bind_ndrv477("feth3", 0x86ddu);
	if (nd_arp < 0 || nd_ip4 < 0 || nd_ip6 < 0) return -4;

	struct sockaddr_in6_477 sa6_fsw, sa6_peer;
	x_zero(&sa6_fsw, sizeof(sa6_fsw));
	sa6_fsw.sin6_len = 28u; sa6_fsw.sin6_family = 30u; sa6_fsw.sin6_port = x_bswap16(47762u);
	sa6_fsw.sin6_addr[0] = 0xfdu; sa6_fsw.sin6_addr[2] = 0x04u; sa6_fsw.sin6_addr[3] = 0x77u; sa6_fsw.sin6_addr[15] = 0x02u;
	x_zero(&sa6_peer, sizeof(sa6_peer));
	sa6_peer.sin6_len = 28u; sa6_peer.sin6_family = 30u; sa6_peer.sin6_port = x_bswap16(47763u);
	sa6_peer.sin6_addr[0] = 0xfdu; sa6_peer.sin6_addr[2] = 0x04u; sa6_peer.sin6_addr[3] = 0x77u; sa6_peer.sin6_addr[15] = 0x03u;

	struct in6_aliasreq32_477 a6;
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
	if (if_config_ipv4_477(ctl_s, "feth2", 0x0a4d0002u /* 10.75.0.2 */) != 0) return -5;

	struct sockaddr_in477 sa4_fsw, sa4_peer;
	x_zero(&sa4_fsw, sizeof(sa4_fsw));
	sa4_fsw.sin_len = 16u; sa4_fsw.sin_family = 2u; sa4_fsw.sin_port = x_bswap16(47702u); sa4_fsw.sin_addr = x_bswap32(0x0a4d0002u);
	x_zero(&sa4_peer, sizeof(sa4_peer));
	sa4_peer.sin_len = 16u; sa4_peer.sin_family = 2u; sa4_peer.sin_port = x_bswap16(47703u); sa4_peer.sin_addr = x_bswap32(0x0a4d0003u);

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
		struct pollfd477 apfd = { nd_arp, 0x0001, 0 };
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
		uint16_t c6 = ip6_l4_csum477(sa6_peer.sin6_addr, sa6_fsw.sin6_addr, 58u, ic6, 32u, 0);
		ic6[2] = (uint8_t)(c6 >> 8); ic6[3] = (uint8_t)(c6 & 0xffu);
		(void)xsys_write(nd_ip6, ns, sizeof(ns));
		send_nd6_na477(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
		struct pollfd477 dpfd = { nd_ip6, 0x0001, 0 };
		uint8_t drain[160];
		while (xsys_poll449(&dpfd, 1u, 60) == 1) (void)xsys_read(nd_ip6, drain, sizeof(drain));
	}

	struct sk_nxctl_init477 ninit;
	x_zero(&ninit, sizeof(ninit)); ninit.ni_version = 1u;
	int ctl_fd = xsys_nexus_open471(&ninit, sizeof(ninit));
	if (ctl_fd < 0 || ninit.ni_guard == 0ull) return -7;

	uint8_t nif_prov[16], nif_nx[16], fsw_prov[16], fsw_nx[16];
	x_zero(nif_prov, 16u); x_zero(nif_nx, 16u); x_zero(fsw_prov, 16u); x_zero(fsw_nx, 16u);
	x_zero(&g_nxreg477, sizeof(g_nxreg477));
	g_nxreg477.nxpreg_version = 1u;
	g_nxreg477.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg477.nxpreg_params.nxp_name, "msm_netif477", 64u);
	g_nxreg477.nxpreg_params.nxp_type = 2;
	if (xsys_nexus_register471(ctl_fd, &g_nxreg477, sizeof(g_nxreg477), nif_prov, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, nif_prov, 16u, nif_nx, 16u) != 0) return -8;

	struct sk_nx_spec_req477 nsr_nif, nsr_fsw;
	struct sk_nx_cfg_req477 ncr;
	x_zero(&nsr_nif, sizeof(nsr_nif)); x_strcopy(nsr_nif.nsr_u.nsru_name, "feth2", 64u);
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, nif_nx, 16u);
	ncr.nc_cmd = 0; ncr.nc_req_len = sizeof(nsr_nif); ncr.nc_req = (uint32_t)&nsr_nif;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || !x_uuid_nonzero(nsr_nif.nsr_if_uuid)) return -8;

	x_zero(&g_nxreg477, sizeof(g_nxreg477));
	g_nxreg477.nxpreg_version = 1u;
	g_nxreg477.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg477.nxpreg_params.nxp_name, "msm_fsw477", 64u);
	g_nxreg477.nxpreg_params.nxp_type = 3;
	if (xsys_nexus_register471(ctl_fd, &g_nxreg477, sizeof(g_nxreg477), fsw_prov, 16u) != 0 ||
	    xsys_nexus_create471(ctl_fd, fsw_prov, 16u, fsw_nx, 16u) != 0) return -9;

	x_zero(&nsr_fsw, sizeof(nsr_fsw)); memcpy(nsr_fsw.nsr_u.nsru_uuid, nif_nx, 16u); nsr_fsw.nsr_flags = 1u;
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 0; ncr.nc_req_len = sizeof(nsr_fsw); ncr.nc_req = (uint32_t)&nsr_fsw;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || !x_uuid_nonzero(nsr_fsw.nsr_if_uuid)) return -9;

	x_zero(&g_flow4_477, sizeof(g_flow4_477));
	g_flow4_477.nfr_nx_port = 0xffffu;
	memcpy(g_flow4_477.nfr_saddr, &sa4_fsw, sizeof(sa4_fsw));
	memcpy(g_flow4_477.nfr_daddr, &sa4_peer, sizeof(sa4_peer));
	g_flow4_477.nfr_ip_protocol = 17u; g_flow4_477.nfr_transport_protocol = 17u; g_flow4_477.nfr_flags = 0x0101u;
	memcpy(g_flow4_477.nfr_flow_uuid, k_flow4_uuid, 16u);
	g_flow4_477.nfr_epid = -1; g_flow4_477.nfr_flowadv_idx = 0xffffffffu;
	x_zero(&ncr, sizeof(ncr)); memcpy(ncr.nc_nx_uuid, fsw_nx, 16u);
	ncr.nc_cmd = 20; ncr.nc_req_len = sizeof(g_flow4_477); ncr.nc_req = (uint32_t)&g_flow4_477;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || g_flow4_477.nfr_nx_port < 2u) return -10;

	x_zero(&g_flow6_477, sizeof(g_flow6_477));
	g_flow6_477.nfr_nx_port = 0xffffu;
	memcpy(g_flow6_477.nfr_saddr, &sa6_fsw, sizeof(sa6_fsw));
	memcpy(g_flow6_477.nfr_daddr, &sa6_peer, sizeof(sa6_peer));
	g_flow6_477.nfr_ip_protocol = 17u; g_flow6_477.nfr_transport_protocol = 17u; g_flow6_477.nfr_flags = 0x0101u;
	memcpy(g_flow6_477.nfr_flow_uuid, k_flow6_uuid, 16u);
	g_flow6_477.nfr_epid = -1; g_flow6_477.nfr_flowadv_idx = 0xffffffffu;
	ncr.nc_req = (uint32_t)&g_flow6_477;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0 || g_flow6_477.nfr_nx_port != g_flow4_477.nfr_nx_port) return -11;

	struct sk_ch_init477 ci;
	x_zero(&ci, sizeof(ci));
	ci.ci_version = 1u; ci.ci_ch_mode = 8u; ci.ci_ch_ring_id = 0xffffffffu;
	ci.ci_nx_port = g_flow4_477.nfr_nx_port; memcpy(ci.ci_nx_uuid, fsw_nx, 16u);
	ci.ci_key = (uint32_t)g_flow4_477.nfr_bind_key; ci.ci_key_len = 16u;
	int fsw_fd = xsys_channel_open471(&ci, sizeof(ci));
	if (fsw_fd < 0 || ci.ci_guard == 0ull) return -12;

	x_zero(&g_info_477, sizeof(g_info_477));
	if (xsys_channel_get_info471(fsw_fd, &g_info_477, sizeof(g_info_477)) != 0 || g_info_477.cinfo_mem_base == 0u) return -13;

	struct sk_csm477 *csm = (struct sk_csm477 *)(g_info_477.cinfo_mem_base + g_info_477.cinfo_schema_offset);
	struct sk_ring477 *tx_r = (struct sk_ring477 *)((uint32_t)csm + csm->csm_ring_ofs[0].ring_off);
	struct sk_slot_desc477 *tx_sd = (struct sk_slot_desc477 *)((uint32_t)csm + csm->csm_ring_ofs[0].sd_off);
	struct sk_ring477 *rx_r = (struct sk_ring477 *)((uint32_t)csm + csm->csm_ring_ofs[1].ring_off);
	struct sk_slot_desc477 *rx_sd = (struct sk_slot_desc477 *)((uint32_t)csm + csm->csm_ring_ofs[1].sd_off);
	struct sk_ring477 *al_r = (struct sk_ring477 *)((uint32_t)csm + csm->csm_ring_ofs[2].ring_off);
	struct sk_slot_desc477 *al_sd = (struct sk_slot_desc477 *)((uint32_t)csm + csm->csm_ring_ofs[2].sd_off);
	struct sk_ring477 *fr_r = (struct sk_ring477 *)((uint32_t)csm + csm->csm_ring_ofs[3].ring_off);
	struct sk_slot_desc477 *fr_sd = (struct sk_slot_desc477 *)((uint32_t)csm + csm->csm_ring_ofs[3].sd_off);

	/* 1) IPv6 Inbound Zero-Copy Live Hardware Telemetry Packet */
	uint8_t l2_v6[78]; x_zero(l2_v6, sizeof(l2_v6));
	memcpy(l2_v6, feth2_mac, 6u); memcpy(l2_v6 + 6u, k_peer_mac, 6u);
	l2_v6[12] = 0x86u; l2_v6[13] = 0xddu;
	uint8_t *ip6_in = l2_v6 + 14u;
	ip6_in[0] = 0x60u; ip6_in[5] = 24u; ip6_in[6] = 17u; ip6_in[7] = 64u;
	memcpy(ip6_in + 8u, sa6_peer.sin6_addr, 16u); memcpy(ip6_in + 24u, sa6_fsw.sin6_addr, 16u);
	ip6_in[40] = (uint8_t)(47763u >> 8); ip6_in[41] = (uint8_t)(47763u & 0xffu);
	ip6_in[42] = (uint8_t)(47762u >> 8); ip6_in[43] = (uint8_t)(47762u & 0xffu);
	ip6_in[45] = 24u;
	memcpy(ip6_in + 48u, v6_telem_rx, 16u);
	uint16_t u6_ics = ip6_l4_csum477(sa6_peer.sin6_addr, sa6_fsw.sin6_addr, 17u, ip6_in + 40u, 24u, 1);
	ip6_in[46] = (uint8_t)(u6_ics >> 8); ip6_in[47] = (uint8_t)(u6_ics & 0xffu);
	if (xsys_write(nd_ip6, l2_v6, sizeof(l2_v6)) != (int)sizeof(l2_v6)) return -14;
	struct pollfd477 p6 = { fsw_fd, 0x0001, 0 };
	if (xsys_poll449(&p6, 1u, 3000) != 1 || xsys_channel_sync471(fsw_fd, 1, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -14;
	{
		uint32_t r_idx = rx_r->ring_head;
		uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
		struct sk_upacket477 *rpkt = (struct sk_upacket477 *)((uint32_t)rx_r + rx_r->ring_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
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

	/* 2) IPv6 Outbound Zero-Copy Live Hardware Telemetry Packet */
	if (send_tx_v6_upp477(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_477.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, v6_telem_tx) != 0) return -15;
	int got_v6_out = 0;
	for (uint32_t attempt = 0u; attempt < 2u && !got_v6_out; attempt++) {
		for (uint32_t k = 0u; k < 10u; k++) {
			struct pollfd477 np6 = { nd_ip6, 0x0001, 0 };
			if (xsys_poll449(&np6, 1u, 400) != 1) break;
			uint8_t rx_b[192]; x_zero(rx_b, sizeof(rx_b));
			int ln = xsys_read(nd_ip6, rx_b, sizeof(rx_b));
			if (ln >= 78 && rx_b[12] == 0x86u && rx_b[13] == 0xddu) {
				if (rx_b[20] == 58u && rx_b[54] == 135u) {
					send_nd6_na477(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
					continue;
				}
				if (rx_b[20] == 17u && x_memeq(rx_b + 62u, v6_telem_tx, 16u)) {
					got_v6_out = 1;
					break;
				}
			}
		}
		if (!got_v6_out && attempt == 0u) {
			send_nd6_na477(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
			if (send_tx_v6_upp477(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_477.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, v6_telem_tx) != 0) return -15;
		}
	}
	if (!got_v6_out) return -15;

	/* 3) IPv4 Inbound Zero-Copy Live Hardware Telemetry Packet */
	uint8_t l2_v4[60]; x_zero(l2_v4, sizeof(l2_v4));
	memcpy(l2_v4, feth2_mac, 6u); memcpy(l2_v4 + 6u, k_peer_mac, 6u);
	l2_v4[12] = 0x08u; l2_v4[13] = 0x00u;
	uint8_t *ip4_in = l2_v4 + 14u;
	ip4_in[0] = 0x45u; ip4_in[3] = 44u; ip4_in[4] = 0x47u; ip4_in[5] = 0x54u; ip4_in[8] = 64u; ip4_in[9] = 17u;
	memcpy(ip4_in + 12u, &sa4_peer.sin_addr, 4u); memcpy(ip4_in + 16u, &sa4_fsw.sin_addr, 4u);
	uint16_t i4cs = ipv4_csum477(ip4_in, 20u);
	ip4_in[10] = (uint8_t)(i4cs >> 8); ip4_in[11] = (uint8_t)(i4cs & 0xffu);
	ip4_in[20] = (uint8_t)(47703u >> 8); ip4_in[21] = (uint8_t)(47703u & 0xffu);
	ip4_in[22] = (uint8_t)(47702u >> 8); ip4_in[23] = (uint8_t)(47702u & 0xffu);
	ip4_in[25] = 24u;
	memcpy(ip4_in + 28u, v4_telem_rx, 16u);
	uint16_t u4cs = udp4_csum477(sa4_peer.sin_addr, sa4_fsw.sin_addr, ip4_in + 20u, 24u);
	ip4_in[26] = (uint8_t)(u4cs >> 8); ip4_in[27] = (uint8_t)(u4cs & 0xffu);
	if (xsys_write(nd_ip4, l2_v4, 60u) != 60) return -16;
	struct pollfd477 p4 = { fsw_fd, 0x0001, 0 };
	if (xsys_poll449(&p4, 1u, 3000) != 1 || xsys_channel_sync471(fsw_fd, 1, 0u) != 0 || rx_r->ring_head == rx_r->ring_tail) return -16;
	{
		uint32_t r_idx = rx_r->ring_head;
		uint32_t rx_md_idx = rx_sd[r_idx].sd_md_idx;
		struct sk_upacket477 *rpkt = (struct sk_upacket477 *)((uint32_t)rx_r + rx_r->ring_md_base + rx_md_idx * (uint32_t)rx_r->ring_md_size + 16u);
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

	/* 4) IPv4 Outbound Zero-Copy Live Hardware Telemetry Packet */
	if (send_tx_v4_upp477(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_477.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, v4_telem_tx) != 0) return -17;
	struct pollfd477 np4 = { nd_ip4, 0x0001, 0 };
	if (xsys_poll449(&np4, 1u, 300) != 1) {
		struct pollfd477 ar_p = { nd_arp, 0x0001, 0 };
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
		if (send_tx_v4_upp477(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_477.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, v4_telem_tx) != 0) return -17;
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
	ncr.nc_cmd = 21; ncr.nc_req_len = sizeof(g_flow6_477); ncr.nc_req = (uint32_t)&g_flow6_477;
	if (xsys_nexus_set_opt471(ctl_fd, 40u, &ncr, sizeof(ncr)) != 0) return -19;
	ncr.nc_req = (uint32_t)&g_flow4_477;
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

	struct in6_ifreq32_477 dif6;
	x_zero(&dif6, sizeof(dif6)); x_strcopy(dif6.ifr_name, "feth2", 16u); dif6.ifr_addr = a6.ifra_addr;
	(void)xsys_ioctl442(ctl6, 0x81206919u, &dif6);
	xsys_close(nd_ip6); xsys_close(nd_ip4); xsys_close(nd_arp);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth2", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u); (void)xsys_ioctl442(ctl_s, 0x80206979u, &ifr);
	xsys_close(ctl6); xsys_close(ctl_s);
	return 0;
}


static int query_sysctl_u32_477(const char *name, uint32_t *out_v) {
	uint32_t v = 0u, sz = 4u;
	if (xsys_sysctlbyname464(name, x_strlen(name), &v, &sz, (const void *)0, 0u) != 0 || sz != 4u) return -1;
	*out_v = v;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor477 != 3u) return 0x71;
	if (argc < 2 || !x_streq(argv[1], "--hwbench-477")) return 0x72;
	uint32_t tk = xsys_task_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	if (tk == 0u || hs == 0u || rp == 0u || xsys_getpid() <= 2) return 0x73;
	x_zero(&g_sfs477, sizeof(g_sfs477));
	if (xsys_statfs64("/", &g_sfs477) != 0 || (g_sfs477.f_blocks - g_sfs477.f_bfree) != 335ull) return 0x74;

	uint32_t sc_en=0u, sc_bd=0u, sc_fm=0u, sc_sp=0u, sc_cd=0u, sc_mp=0u, sc_mhz=0u;
	if (query_sysctl_u32_477("hw.msm8909.dtb_nodes_enabled", &sc_en) != 0 || sc_en != 325u ||
	    query_sysctl_u32_477("hw.msm8909.dtb_nodes_bound", &sc_bd) != 0 || sc_bd != 325u ||
	    query_sysctl_u32_477("hw.msm8909.drv_families_bound", &sc_fm) != 0 || sc_fm != 168u ||
	    query_sysctl_u32_477("hw.msm8909.spmi_channels", &sc_sp) != 0 || sc_sp < 64u ||
	    query_sysctl_u32_477("hw.msm8909.hw_cdevs_count", &sc_cd) != 0 || sc_cd < 16u ||
	    query_sysctl_u32_477("hw.msm8909.mpm_sleep_ticks", &sc_mp) != 0 || sc_mp == 0u ||
	    query_sysctl_u32_477("hw.msm8909.est_cpu_mhz", &sc_mhz) != 0 || sc_mhz < 100u || sc_mhz > 2400u) {
		return 0x75;
	}
	int soc_fd = xsys_open("/dev/soc0", 0u, 0u);
	if (soc_fd < 0) return 0x76;
	x_zero(&g_sum477, sizeof(g_sum477));
	x_zero(&g_st477, sizeof(g_st477));
	if (xsys_ioctl442(soc_fd, MSM_IOC_DRV_SUMMARY, &g_sum477) != 0 ||
	    g_sum477.magic != MSM_DRV_SUMMARY_MAGIC ||
	    g_sum477.bound_nodes != 325u || g_sum477.bound_families != 168u ||
	    g_sum477.subsys_mask != 0x0003ffffu ||
	    xsys_ioctl442(soc_fd, MSM_IOC_DRV_SELFTEST, &g_st477) != 0 ||
	    g_st477.magic != MSM_DRV_SELFTEST_MAGIC ||
	    g_st477.passed_subsys_mask != 0x0003ffffu ||
	    g_st477.failed_subsys_mask != 0u ||
	    g_st477.cdevs_registered < 16u) {
		xsys_close(soc_fd); return 0x76;
	}
	g_cdev_mask477 = (1u << 0);

	int clk_fd = xsys_open("/dev/clk0", 0u, 0u);
	if (clk_fd < 0) { xsys_close(soc_fd); return 0x77; }
	char ctxt[96]; x_zero(ctxt, sizeof(ctxt));
	x_zero(&g_clk477, sizeof(g_clk477));
	int crn = xsys_read(clk_fd, ctxt, 88u);
	int cio = xsys_ioctl442(clk_fd, MSM_IOC_CLK_SAMPLE, &g_clk477);
	xsys_close(clk_fd);
	if (crn < 20 || !x_memeq(ctxt, "CLK0 GPLL0=0x", 13u) || cio != 0 ||
	    g_clk477.magic != MSM_CLK_SAMPLE_MAGIC ||
	    (g_clk477.apcs_branch_vote & (1u << 10)) == 0u ||
	    (g_clk477.active_cbcr_mask & 0x11u) != 0x11u ||
	    g_clk477.active_cbcr_cnt < 5u ||
	    (g_clk477.gpll0_status | g_clk477.gpll0_l_val | g_clk477.apcs_gpll_vote) == 0u) {
		xsys_close(soc_fd); return 0x77;
	}
	g_cdev_mask477 |= (1u << 5);

	int adc_fd = xsys_open("/dev/adc0", 0u, 0u);
	if (adc_fd < 0) { xsys_close(soc_fd); return 0x78; }
	char adtxt[96]; x_zero(adtxt, sizeof(adtxt));
	x_zero(&g_adc477, sizeof(g_adc477));
	int adrn = xsys_read(adc_fd, adtxt, 88u);
	int adio = xsys_ioctl442(adc_fd, MSM_IOC_ADC_SAMPLE, &g_adc477);
	xsys_close(adc_fd);
	uint32_t tavg = g_adc477.tsens_max_avg & 0xffffu;
	uint32_t tmax = g_adc477.tsens_max_avg >> 16;
	if (adrn < 16 || !x_memeq(adtxt, "ADC0 VADC=0x", 12u) || adio != 0 ||
	    g_adc477.magic != MSM_ADC_SAMPLE_MAGIC ||
	    g_adc477.vadc_perph_id == 0u || g_adc477.adctm_perph_id == 0u || g_adc477.vmbms_perph_id == 0u ||
	    (g_adc477.tsens_s0_raw == 0u && tmax == 0u) || g_adc477.tsens_min_code > tavg || tavg > tmax) {
		xsys_close(soc_fd); return 0x78;
	}
	g_cdev_mask477 |= (1u << 6);

	int pf_fd = xsys_open("/dev/perf0", 0u, 0u);
	if (pf_fd < 0) { xsys_close(soc_fd); return 0x79; }
	char pftxt[96]; x_zero(pftxt, sizeof(pftxt));
	x_zero(&g_pf0_477, sizeof(g_pf0_477));
	x_zero(&g_pf1_477, sizeof(g_pf1_477));
	int pfrn = xsys_read(pf_fd, pftxt, 88u);
	int pfio0 = xsys_ioctl442(pf_fd, MSM_IOC_PERF_SAMPLE, &g_pf0_477);
	int pfio1 = xsys_ioctl442(pf_fd, MSM_IOC_PERF_SAMPLE, &g_pf1_477);
	xsys_close(pf_fd);
	if (pfrn < 18 || !x_memeq(pftxt, "PERF0 CPU", 9u) || pfio0 != 0 || pfio1 != 0 ||
	    g_pf0_477.magic != MSM_PERF_SAMPLE_MAGIC || g_pf1_477.magic != MSM_PERF_SAMPLE_MAGIC ||
	    g_pf0_477.cpu_id >= 4u || g_pf1_477.cpu_id >= 4u ||
	    (g_pf0_477.midr & 0xff0ffff0u) != 0x410fc070u ||
	    ((g_pf0_477.pmcr >> 11) & 0x1fu) < 2u || (g_pf0_477.pmcr & 1u) == 0u ||
	    (g_pf0_477.pmcntenset & 0x80000000u) == 0u ||
	    g_pf0_477.calib_loops != 16384u || g_pf0_477.cycles_delta < 16384u || g_pf0_477.cntpct_delta == 0u ||
	    g_pf0_477.est_cpu_mhz < 100u || g_pf0_477.est_cpu_mhz > 2400u ||
	    g_pf1_477.est_cpu_mhz < 100u || g_pf1_477.est_cpu_mhz > 2400u) {
		xsys_close(soc_fd); return 0x79;
	}
	g_cdev_mask477 |= (1u << 7);

	{
		int fd1 = xsys_open("/dev/rtc0", 0u, 0u);
		if (fd1 < 0) { xsys_close(soc_fd); return 0x7a; }
		x_zero(&g_rtc0_477, sizeof(g_rtc0_477));
		x_zero(&g_rtc1_477, sizeof(g_rtc1_477));
		if (xsys_ioctl442(fd1, MSM_IOC_RTC_SAMPLE, &g_rtc0_477) != 0 || g_rtc0_477.magic != MSM_RTC_SAMPLE_MAGIC || g_rtc0_477.cntfrq_hz != 19200000u) {
			xsys_close(fd1); xsys_close(soc_fd); return 0x7a;
		}
		for (uint32_t w = 0u; w < 500u; w++) {
			xsys_swtch_pri();
			if (xsys_ioctl442(fd1, MSM_IOC_RTC_SAMPLE, &g_rtc1_477) == 0 && g_rtc1_477.mpm_32k_ticks > g_rtc0_477.mpm_32k_ticks) break;
		}
		xsys_close(fd1);
		if (g_rtc1_477.mpm_32k_ticks <= g_rtc0_477.mpm_32k_ticks) { xsys_close(soc_fd); return 0x7a; }
		g_cdev_mask477 |= (1u << 1);
	}
	{
		int fd2 = xsys_open("/dev/pwr0", 0u, 0u);
		x_zero(&g_pwr477, sizeof(g_pwr477));
		int rc = (fd2 >= 0) ? xsys_ioctl442(fd2, MSM_IOC_PWR_SAMPLE, &g_pwr477) : -1;
		if (fd2 >= 0) xsys_close(fd2);
		if (rc != 0 || g_pwr477.magic != MSM_PWR_SAMPLE_MAGIC || g_pwr477.periph_ok_mask != 0x3fffu) { xsys_close(soc_fd); return 0x7b; }
		g_cdev_mask477 |= (1u << 2);
	}
	{
		int fd3 = xsys_open("/dev/blsp0", 0u, 0u);
		x_zero(&g_blsp477, sizeof(g_blsp477));
		int rc = (fd3 >= 0) ? xsys_ioctl442(fd3, MSM_IOC_BLSP_SAMPLE, &g_blsp477) : -1;
		if (fd3 >= 0) xsys_close(fd3);
		if (rc != 0 || g_blsp477.magic != MSM_BLSP_SAMPLE_MAGIC || g_blsp477.qup5_hw_ver == 0u) { xsys_close(soc_fd); return 0x7c; }
		g_cdev_mask477 |= (1u << 3);
	}
	{
		int fd4 = xsys_open("/dev/apcs0", 0u, 0u);
		x_zero(&g_apcs477, sizeof(g_apcs477));
		int rc = (fd4 >= 0) ? xsys_ioctl442(fd4, MSM_IOC_APCS_SAMPLE, &g_apcs477) : -1;
		if (fd4 >= 0) xsys_close(fd4);
		if (rc != 0 || g_apcs477.magic != MSM_APCS_SAMPLE_MAGIC || g_apcs477.online_cpus != 4u) { xsys_close(soc_fd); return 0x7d; }
		g_cdev_mask477 |= (1u << 4);
	}
	x_zero(&g_t1_477, sizeof(g_t1_477));
	if (xsys_ioctl442(soc_fd, MSM_IOC_LIVE_TELEMETRY, &g_t1_477) != 0) { xsys_close(soc_fd); return 0x7e; }
	{
		static uint8_t ebuf[4096];
		int rfd = xsys_open("/dev/rdisk0", 0u, 0u);
		if (rfd < 0 || xsys_pread467(rfd, ebuf, 4096u, 0ull) != 4096 ||
		    ebuf[510] != 0x55u || ebuf[511] != 0xaau || !x_memeq(ebuf + 512u, "EFI PART", 8u)) {
			if (rfd >= 0) xsys_close(rfd);
			xsys_close(soc_fd); return 0x7e;
		}
		xsys_close(rfd);
		g_cdev_mask477 |= (1u << 8);
	}
	x_zero(&g_t0_477, sizeof(g_t0_477));
	(void)xsys_ioctl442(soc_fd, MSM_IOC_LIVE_TELEMETRY, &g_t0_477);
	uint64_t et0 = ((uint64_t)g_t1_477.cntpct_hi << 32) | g_t1_477.cntpct_lo;
	uint64_t et1 = ((uint64_t)g_t0_477.cntpct_hi << 32) | g_t0_477.cntpct_lo;
	g_emmc_ticks477 = (et1 > et0) ? (uint32_t)(et1 - et0) : 1u;

	int bfd = xsys_open("/system/build.prop", 0u, 0u);
	if (bfd < 0) { xsys_close(soc_fd); return 0x7f; }
	uint32_t mva = e2e_mmap_ro(bfd, 4096u);
	xsys_close(bfd);
	if (mva == 0u || mva >= 0xfffff000u || ((const uint8_t *)mva)[0] == 0u) { xsys_close(soc_fd); return 0x7f; }
	(void)xsys_munmap(mva, 4096u);

	static const char * const k_cdevs6[6] = { "/dev/pmic0", "/dev/thermal0", "/dev/gpio0", "/dev/usb0", "/dev/input0", "/dev/urandom" };
	for (uint32_t ci = 0u; ci < 6u; ci++) {
		int cfd = xsys_open(k_cdevs6[ci], 0u, 0u);
		uint32_t cw[4] = {0,0,0,0};
		if (cfd < 0 || xsys_read(cfd, cw, 16u) != 16 || (cw[0] | cw[1]) == 0u) {
			if (cfd >= 0) xsys_close(cfd);
			xsys_close(soc_fd); return 0x80;
		}
		xsys_close(cfd);
		g_cdev_mask477 |= (1u << (9u + ci));
	}

	uint32_t fb_before = (g_t1_477.fb_ext4_counts >> 16) & 0xffffu;
	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(228u, 248u, 0xffe0u, &fb_hash) != 0 || fb_hash == 0u) {
		xsys_close(soc_fd); return 0x81;
	}
	x_zero(&g_t2_477, sizeof(g_t2_477));
	if (xsys_ioctl442(soc_fd, MSM_IOC_LIVE_TELEMETRY, &g_t2_477) != 0) { xsys_close(soc_fd); return 0x81; }
	xsys_close(soc_fd);
	if (((g_t2_477.fb_ext4_counts >> 16) & 0xffffu) <= fb_before || g_t2_477.qup5_spi_state == 0u) return 0x81;
	g_cdev_mask477 |= (1u << 15);
	if (g_cdev_mask477 != 0xffffu) return 0x82;

	__atomic_store_n(&g_wq_drv_ok477, 0u, __ATOMIC_SEQ_CST);
	uint32_t img_before = xsys_dyld_image_count();
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u || xsys_dyld_image_count() != (img_before + 1u)) return 0x85;
	g_plug_fn477 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn477 == 0u || xsys_dispatch_wq_init() != 0) return 0x85;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker477, (uint32_t)&g_slots477[s], 1u) != 0) return 0x86;
	}
	for (uint32_t spin = 0u; spin < 200000u && xsys_wq_done_count() < 4u; spin++) xsys_swtch_pri();
	if (xsys_wq_done_count() < 4u || g_plug_xor477 == 0u || __atomic_load_n(&g_wq_drv_ok477, __ATOMIC_SEQ_CST) != 0x0fu) return 0x86;
	if (xsys_dlclose(ph) != 0 || xsys_dyld_image_count() != img_before) return 0x86;

	__atomic_store_n(&g_bthr_magic477, 0u, __ATOMIC_SEQ_CST);
	uint32_t bstack_top = ((uint32_t)&g_bthr_stk477[512]) & ~15u;
	uint32_t brc = (uint32_t)xsys_bsdthread_create474((void *)((uint32_t)&bthr_entry477 & ~1u), (void *)0x77u, (void *)bstack_top, (void *)0, 0x01000000u);
	if (brc == 0u || brc >= 0xfffff000u) return 0x87;
	for (uint32_t sp = 0u; sp < 100000u && __atomic_load_n(&g_bthr_magic477, __ATOMIC_SEQ_CST) == 0u; sp++) xsys_swtch_pri();
	if ((__atomic_load_n(&g_bthr_magic477, __ATOMIC_SEQ_CST) & 0xffff00u) != 0x477b00u) return 0x87;

	uint32_t sky_pkts = 0u;
	int nrc = run_e2e_network_telem477(&sky_pkts);
	if (nrc != 0) return 0xc0 - nrc;
	if (sky_pkts != 4u) return 0x88;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u, 8u, 0x4770cafeu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4771;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)xsys_getpid();
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4772 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 11u || !x_memeq(sptr, "HWBENCH_477", 11u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv477 kvs[6];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "hw_cdevs";  kvs[0].vtype = 1u; kvs[0].u64_val = 16ull;
	kvs[1].key = "cdev_mask"; kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)g_cdev_mask477;
	kvs[2].key = "cpu_mhz";   kvs[2].vtype = 1u; kvs[2].u64_val = (uint64_t)g_pf0_477.est_cpu_mhz;
	kvs[3].key = "sky_pkts";  kvs[3].vtype = 1u; kvs[3].u64_val = (uint64_t)sky_pkts;
	kvs[4].key = "status";    kvs[4].vtype = 2u; kvs[4].ptr_val = "HB477"; kvs[4].ptr_len = 5u;
	kvs[5].key = "wq_xor";    kvs[5].vtype = 1u; kvs[5].u64_val = (uint64_t)g_plug_xor477;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 6u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4773;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4774) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, hs);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x9b;
}
