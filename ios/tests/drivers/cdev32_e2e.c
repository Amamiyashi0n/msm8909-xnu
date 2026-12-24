/*
 * Milestone #479: userland/apps/drv_e2e.c (/tmp/drv_e2e479, armv7k MH_PIE, 0 blx, exit 0x98)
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
static struct msm_drv_summary479 g_sum479;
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
static struct msm_drv_selftest479 g_st479;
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
static struct msm_subsys_matrix479 g_mtx479;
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

/* Milestone #480: 8 New Granular Hardware /dev Drivers (minor 16..23 -> 32/32 Full 32-Bit Mask) */
#define MSM_I2C_SAMPLE_MAGIC    0x30433249u
#define MSM_SPI_SAMPLE_MAGIC    0x30495053u
#define MSM_UART_SAMPLE_MAGIC   0x54524155u
#define MSM_BAM_SAMPLE_MAGIC    0x304d4142u
#define MSM_GPU_SAMPLE_MAGIC    0x30555047u
#define MSM_AUDIO_SAMPLE_MAGIC  0x30445541u
#define MSM_MODEM_SAMPLE_MAGIC  0x304d444du
#define MSM_PON_SAMPLE_MAGIC    0x304e4f50u

#define MSM_IOC_I2C_SAMPLE      0x40304d16u
#define MSM_IOC_SPI_SAMPLE      0x40304d17u
#define MSM_IOC_UART_SAMPLE     0x40304d18u
#define MSM_IOC_BAM_SAMPLE      0x40304d19u
#define MSM_IOC_GPU_SAMPLE      0x40304d1au
#define MSM_IOC_AUDIO_SAMPLE    0x40304d1bu
#define MSM_IOC_MODEM_SAMPLE    0x40304d1cu
#define MSM_IOC_PON_SAMPLE      0x40304d1du

struct msm_i2c_sample480 {
	uint32_t magic, blsp1_ahb_cbcr, i2c_cbcr[3], active_bus_mask;
	uint32_t i2c_hw_ver[3], first_i2c_base, i2c_ctrl_nodes, i2c_client_nodes;
};
_Static_assert(sizeof(struct msm_i2c_sample480) == 48, "i2c_sample == 48");

struct msm_spi_sample480 {
	uint32_t magic, blsp1_ahb_cbcr, qup5_spi_cbcr, qup5_clks_on, qup5_hw_ver, qup5_config;
	uint32_t qup5_state, qup5_io_modes, spi_config, spi_io_control, spi_dtb_nodes, fb0_spi_flushes;
};
_Static_assert(sizeof(struct msm_spi_sample480) == 48, "spi_sample == 48");

struct msm_uart_sample480 {
	uint32_t magic, blsp1_ahb_cbcr, uart1_apps_cbcr, uart2_apps_cbcr, apcs_branch_vote, uart_clks_mask;
	uint32_t first_uart_base, first_uart_size, first_uart_irq, uart_dtb_nodes, mpm_32k_ticks, cntpct_lo;
};
_Static_assert(sizeof(struct msm_uart_sample480) == 48, "uart_sample == 48");

struct msm_bam_sample480 {
	uint32_t magic, blsp1_ahb_cbcr, usb_hs_cbcr, sdc1_ahb_cbcr, mss_cfg_cbcr, pcnoc_ahb_cbcr;
	uint32_t blsp_bam_base, usb_bam_base, sps_dma_nodes, usb_bam_nodes, bam_dmux_nodes, bam_total_nodes;
};
_Static_assert(sizeof(struct msm_bam_sample480) == 48, "bam_sample == 48");

struct msm_gpu_sample480 {
	uint32_t magic, oxili_gx_gdscr, oxili_cx_gdscr, kgsl_gfx3d_cbcr, mdss_gdscr, mdss_ahb_cbcr;
	uint32_t mdp_hw_ver, kgsl_phys_base, kgsl_phys_size, gpu_dtb_nodes, mdss_dtb_nodes, fb0_writes;
};
_Static_assert(sizeof(struct msm_gpu_sample480) == 48, "gpu_sample == 48");

struct msm_audio_sample480 {
	uint32_t magic, wcd_perph_id, wcd_status, wcd_analog_id, pwm_perph_id, vib_perph_id;
	uint32_t audio_gcc_cbcr, audio_spmi_ok_mask, codec_dtb_nodes, pcm_dtb_nodes, dai_dtb_nodes, audio_total_nodes;
};
_Static_assert(sizeof(struct msm_audio_sample480) == 48, "audio_sample == 48");

struct msm_modem_sample480 {
	uint32_t magic, mss_cfg_cbcr, venus_gdscr, apcs_branch_vote, mss_phys_base, wcnss_phys_base;
	uint32_t smem_phys_base, mss_pil_nodes, wcnss_nodes, smd_ipc_nodes, smp2p_nodes, sgi_dispatch_cnt;
};
_Static_assert(sizeof(struct msm_modem_sample480) == 48, "modem_sample == 48");

struct msm_pon_sample480 {
	uint32_t magic, pm8909_revid, pm8909_rev_raw, pon_perph_id, pon_reason1, warm_reset_reason1;
	uint32_t poff_reason1, pon_rt_sts, temp_alarm_sts, pshold_val, pon_dtb_nodes, mpm_32k_ticks;
};
_Static_assert(sizeof(struct msm_pon_sample480) == 48, "pon_sample == 48");

static struct msm_i2c_sample480 g_i2c480;
static struct msm_spi_sample480 g_spi0_480, g_spi1_480;
static struct msm_uart_sample480 g_uart480;
static struct msm_bam_sample480 g_bam480;
static struct msm_gpu_sample480 g_gpu480;
static struct msm_audio_sample480 g_aud480;
static struct msm_modem_sample480 g_mdm480;
static struct msm_pon_sample480 g_pon480;

static const struct {
	const char *path;
	const char *prefix;
	uint32_t    plen;
	uint32_t    cmd;
	uint32_t    magic;
} k_new8_480[8] = {
	{ "/dev/i2c0",   "I2C0 AHB=0x",    11u, MSM_IOC_I2C_SAMPLE,   MSM_I2C_SAMPLE_MAGIC   },
	{ "/dev/spi0",   "SPI0 ON=",        8u, MSM_IOC_SPI_SAMPLE,   MSM_SPI_SAMPLE_MAGIC   },
	{ "/dev/uart0",  "UART0 AHB=0x",   12u, MSM_IOC_UART_SAMPLE,  MSM_UART_SAMPLE_MAGIC  },
	{ "/dev/bam0",   "BAM0 AHB=0x",    11u, MSM_IOC_BAM_SAMPLE,   MSM_BAM_SAMPLE_MAGIC   },
	{ "/dev/gpu0",   "GPU0 GDSC=0x",   12u, MSM_IOC_GPU_SAMPLE,   MSM_GPU_SAMPLE_MAGIC   },
	{ "/dev/audio0", "AUDIO0 WCD=0x",  13u, MSM_IOC_AUDIO_SAMPLE, MSM_AUDIO_SAMPLE_MAGIC },
	{ "/dev/modem0", "MODEM0 MSS=0x",  13u, MSM_IOC_MODEM_SAMPLE, MSM_MODEM_SAMPLE_MAGIC },
	{ "/dev/pon0",   "PON0 REVID=0x",  13u, MSM_IOC_PON_SAMPLE,   MSM_PON_SAMPLE_MAGIC   }
};

static void wq_worker480(void *ctx) {
	uint32_t s = *(uint32_t *)ctx & 3u;
	for (uint32_t k = 0u; k < 2u; k++) {
		uint32_t idx = (s << 1) + k;
		int dfd = xsys_open(k_new8_480[idx].path, 0u, 0u);
		if (dfd >= 0) {
			uint32_t wbuf[12];
			x_zero(wbuf, sizeof(wbuf));
			if (xsys_ioctl442(dfd, k_new8_480[idx].cmd, wbuf) == 0 && wbuf[0] == k_new8_480[idx].magic) {
				__atomic_fetch_or(&g_wq_drv_ok479, (1u << idx), __ATOMIC_SEQ_CST);
			}
			xsys_close(dfd);
		}
	}
	uint32_t v = call_plug2_479(g_plug_fn479, 0x4800u + s, 0xe480u ^ (s << 4)) | ((uint32_t)xsys_getpid() & 0xffu);
	__atomic_xor_fetch(&g_plug_xor479, v, __ATOMIC_SEQ_CST);
}

static uint64_t g_bthr_stk480[512];
static volatile uint32_t g_bthr_magic480 = 0u;
__attribute__((noinline, used))
static void bthr_entry480(void *pth) {
	__atomic_store_n(&g_bthr_magic480, 0x480b00u | ((uint32_t)pth & 0xffu), __ATOMIC_SEQ_CST);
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

static int if_up_only480(int ctl_s, const char *ifname) {
	struct ifreq32_479 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(ctl_s, 0xc0206911u, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)((uint16_t)ifr.ifr_ifru.ifru_flags | 0x1u);
	if (xsys_ioctl442(ctl_s, 0x80206910u, &ifr) != 0) return -1;
	return 0;
}

static int if_config_ipv4_480(int ctl_s, const char *ifname, uint32_t ip_host_order) {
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
	return if_up_only480(ctl_s, ifname);
}

static int bind_ndrv480(const char *ifname, uint16_t ethertype) {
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

static void send_nd6_na480(int nd_ip6, const uint8_t dst_mac[6], const uint8_t src_mac[6],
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

static int send_tx_v4_upp480(int fsw_fd, struct sk_ring479 *al_r, struct sk_slot_desc479 *al_sd,
                             struct sk_ring479 *tx_r, struct sk_slot_desc479 *tx_sd,
                             const uint8_t flow_uuid[16], uint32_t s_be, uint32_t d_be, const void *payload16) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket479 *tpkt = (struct sk_upacket479 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 44u);
	tbuf[0] = 0x45u; tbuf[3] = 44u; tbuf[4] = 0x48u; tbuf[5] = 0x00u; tbuf[8] = 64u; tbuf[9] = 17u;
	memcpy(tbuf + 12u, &s_be, 4u);
	memcpy(tbuf + 16u, &d_be, 4u);
	uint16_t ip_cs = ipv4_csum479(tbuf, 20u);
	tbuf[10] = (uint8_t)(ip_cs >> 8); tbuf[11] = (uint8_t)(ip_cs & 0xffu);
	tbuf[20] = (uint8_t)(48002u >> 8); tbuf[21] = (uint8_t)(48002u & 0xffu);
	tbuf[22] = (uint8_t)(48003u >> 8); tbuf[23] = (uint8_t)(48003u & 0xffu);
	tbuf[25] = 24u;
	memcpy(tbuf + 28u, payload16, 16u);
	uint16_t u_cs = udp4_csum479(s_be, d_be, tbuf + 20u, 24u);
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

static int send_tx_v6_upp480(int fsw_fd, struct sk_ring479 *al_r, struct sk_slot_desc479 *al_sd,
                             struct sk_ring479 *tx_r, struct sk_slot_desc479 *tx_sd,
                             const uint8_t flow_uuid[16], const uint8_t s6[16], const uint8_t d6[16], const void *payload16) {
	if (xsys_channel_sync471(fsw_fd, 2, 1u) != 0 || al_r->ring_head == al_r->ring_tail) return -1;
	uint32_t a_idx = al_r->ring_head;
	uint32_t tx_md_idx = al_sd[a_idx].sd_md_idx;
	al_sd[a_idx].sd_flags = 0u; al_sd[a_idx].sd_md_idx = 0xffffffffu; al_sd[a_idx].sd_len = 0u;
	al_r->ring_head = (a_idx + 1u == al_r->ring_num_slots) ? 0u : (a_idx + 1u);
	uint32_t t_md_base = (uint32_t)tx_r + tx_r->ring_md_base;
	uint32_t t_buf_base = (uint32_t)tx_r + tx_r->ring_def_buf_base;
	struct sk_upacket479 *tpkt = (struct sk_upacket479 *)(t_md_base + tx_md_idx * (uint32_t)tx_r->ring_md_size + 16u);
	uint8_t *tbuf = (uint8_t *)(t_buf_base + tpkt->pkt_qum.qum_buf[0].__bidx * tx_r->ring_def_buf_size);
	x_zero(tbuf, 64u);
	tbuf[0] = 0x60u; tbuf[5] = 24u; tbuf[6] = 17u; tbuf[7] = 64u;
	memcpy(tbuf + 8u, s6, 16u);
	memcpy(tbuf + 24u, d6, 16u);
	tbuf[40] = (uint8_t)(48062u >> 8); tbuf[41] = (uint8_t)(48062u & 0xffu);
	tbuf[42] = (uint8_t)(48063u >> 8); tbuf[43] = (uint8_t)(48063u & 0xffu);
	tbuf[45] = 24u;
	memcpy(tbuf + 48u, payload16, 16u);
	uint16_t u6_cs = ip6_l4_csum479(s6, d6, 17u, tbuf + 40u, 24u, 1);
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

static int run_e2e_network_telem480(uint32_t *out_pkts) {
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

	struct msm_drv_summary479 ksum; uint32_t klen = sizeof(ksum); x_zero(&ksum, sizeof(ksum));
	if (xsys_getsockopt450(sctl_fd, 2, 3, &ksum, &klen) != 0 || klen != sizeof(ksum) ||
	    ksum.magic != MSM_DRV_SUMMARY_MAGIC || ksum.bound_nodes != 325u || ksum.bound_families != 168u) { xsys_close(sctl_fd); return -2; }

	struct msm_drv_selftest479 kst; uint32_t stlen = sizeof(kst); x_zero(&kst, sizeof(kst));
	if (xsys_getsockopt450(sctl_fd, 2, 4, &kst, &stlen) != 0 || stlen != sizeof(kst) ||
	    kst.magic != MSM_DRV_SELFTEST_MAGIC || kst.passed_subsys_mask != 0x0003ffffu || kst.cdevs_registered < 32u) { xsys_close(sctl_fd); return -2; }

	struct msm_subsys_matrix479 kmtx; uint32_t mlen = sizeof(kmtx); x_zero(&kmtx, sizeof(kmtx));
	if (xsys_getsockopt450(sctl_fd, 2, 6, &kmtx, &mlen) != 0 || mlen != sizeof(kmtx) ||
	    kmtx.magic != MSM_SUBSYS_MTX_MAGIC || kmtx.total_cdevs < 32u || kmtx.total_nodes != 325u) { xsys_close(sctl_fd); return -2; }

	struct msm_wdt_sample479 kwd; uint32_t wlen = sizeof(kwd); x_zero(&kwd, sizeof(kwd));
	if (xsys_getsockopt450(sctl_fd, 2, 7, &kwd, &wlen) != 0 || wlen != sizeof(kwd) ||
	    kwd.magic != MSM_WDT_SAMPLE_MAGIC || (kwd.wdt_en & 1u) == 0u) { xsys_close(sctl_fd); return -2; }

	struct msm_pon_sample480 kpn; uint32_t pnlen = sizeof(kpn); x_zero(&kpn, sizeof(kpn));
	if (xsys_getsockopt450(sctl_fd, 2, 8, &kpn, &pnlen) != 0 || pnlen != sizeof(kpn) ||
	    kpn.magic != MSM_PON_SAMPLE_MAGIC || kpn.pm8909_revid == 0u || kpn.pon_perph_id == 0u) { xsys_close(sctl_fd); return -2; }

	uint32_t scmd[2] = { 0x534f4333u, 0x4800e2e0u };
	uint32_t srep[6] = { 0u, 0u, 0u, 0u, 0u, 0u };
	if (xsys_write(sctl_fd, scmd, sizeof(scmd)) != 8 ||
	    xsys_read(sctl_fd, srep, sizeof(srep)) != 24 ||
	    srep[0] != 0x534f4321u || srep[1] != (0x4800e2e0u ^ 0x44300000u) ||
	    srep[2] != 4u || srep[3] != 335u) { xsys_close(sctl_fd); return -2; }
	xsys_close(sctl_fd);

	static const uint8_t k_flow4_uuid[16] = { 0x48,0x00,0x04,0x04,0x10,0x20,0x48,0x01,0x89,0x09,0xaa,0xbb,0xcc,0xdd,0x04,0x80 };
	static const uint8_t k_flow6_uuid[16] = { 0x48,0x00,0x06,0x06,0x30,0x40,0x48,0x02,0x89,0x09,0xee,0xff,0x11,0x22,0x06,0x80 };
	uint32_t v6_telem_rx[4] = { 0x36564443u, g_cdev_mask479, g_i2c480.first_i2c_base, g_spi1_480.qup5_hw_ver };
	uint32_t v6_telem_tx[4] = { 0x54564443u, g_gpu480.kgsl_phys_base, g_aud480.audio_total_nodes, g_pon480.pm8909_revid };
	uint32_t v4_telem_rx[4] = { 0x34564443u, g_pf0_479.est_cpu_mhz, g_mdm480.smd_ipc_nodes, g_bam480.bam_total_nodes };
	uint32_t v4_telem_tx[4] = { 0x4f564443u, g_mtx479.subsys_mask, g_mtx479.total_cdevs, g_spi1_480.fb0_spi_flushes };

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
	if (if_up_only480(ctl_s, "feth3") != 0) return -4;
	x_zero(&ifr, sizeof(ifr)); x_strcopy(ifr.ifr_name, "feth3", 16u);
	if (xsys_ioctl442(ctl_s, 0xc020699eu, &ifr) != 0) return -4;
	memcpy(k_peer_mac, ((const uint8_t *)&ifr.ifr_ifru) + 2u, 6u);

	int nd_arp = bind_ndrv480("feth3", 0x0806u);
	int nd_ip4 = bind_ndrv480("feth3", 0x0800u);
	int nd_ip6 = bind_ndrv480("feth3", 0x86ddu);
	if (nd_arp < 0 || nd_ip4 < 0 || nd_ip6 < 0) return -4;

	struct sockaddr_in6_479 sa6_fsw, sa6_peer;
	x_zero(&sa6_fsw, sizeof(sa6_fsw));
	sa6_fsw.sin6_len = 28u; sa6_fsw.sin6_family = 30u; sa6_fsw.sin6_port = x_bswap16(48062u);
	sa6_fsw.sin6_addr[0] = 0xfdu; sa6_fsw.sin6_addr[2] = 0x04u; sa6_fsw.sin6_addr[3] = 0x80u; sa6_fsw.sin6_addr[15] = 0x02u;
	x_zero(&sa6_peer, sizeof(sa6_peer));
	sa6_peer.sin6_len = 28u; sa6_peer.sin6_family = 30u; sa6_peer.sin6_port = x_bswap16(48063u);
	sa6_peer.sin6_addr[0] = 0xfdu; sa6_peer.sin6_addr[2] = 0x04u; sa6_peer.sin6_addr[3] = 0x80u; sa6_peer.sin6_addr[15] = 0x03u;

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
	if (if_config_ipv4_480(ctl_s, "feth2", 0x0a500002u) != 0) return -5;

	struct sockaddr_in479 sa4_fsw, sa4_peer;
	x_zero(&sa4_fsw, sizeof(sa4_fsw));
	sa4_fsw.sin_len = 16u; sa4_fsw.sin_family = 2u; sa4_fsw.sin_port = x_bswap16(48002u); sa4_fsw.sin_addr = x_bswap32(0x0a500002u);
	x_zero(&sa4_peer, sizeof(sa4_peer));
	sa4_peer.sin_len = 16u; sa4_peer.sin_family = 2u; sa4_peer.sin_port = x_bswap16(48003u); sa4_peer.sin_addr = x_bswap32(0x0a500003u);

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
		send_nd6_na480(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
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
	g_nxreg479.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg479.nxpreg_params.nxp_name, "msm_netif480", 64u);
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
	g_nxreg479.nxpreg_params.nxp_namelen = x_strcopy((char *)g_nxreg479.nxpreg_params.nxp_name, "msm_fsw480", 64u);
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
	ip6_in[40] = (uint8_t)(48063u >> 8); ip6_in[41] = (uint8_t)(48063u & 0xffu);
	ip6_in[42] = (uint8_t)(48062u >> 8); ip6_in[43] = (uint8_t)(48062u & 0xffu);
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

	if (send_tx_v6_upp480(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_479.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, v6_telem_tx) != 0) return -15;
	int got_v6_out = 0;
	for (uint32_t attempt = 0u; attempt < 2u && !got_v6_out; attempt++) {
		for (uint32_t k = 0u; k < 10u; k++) {
			struct pollfd479 np6 = { nd_ip6, 0x0001, 0 };
			if (xsys_poll449(&np6, 1u, 400) != 1) break;
			uint8_t rx_b[192]; x_zero(rx_b, sizeof(rx_b));
			int ln = xsys_read(nd_ip6, rx_b, sizeof(rx_b));
			if (ln >= 78 && rx_b[12] == 0x86u && rx_b[13] == 0xddu) {
				if (rx_b[20] == 58u && rx_b[54] == 135u) {
					send_nd6_na480(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
					continue;
				}
				if (rx_b[20] == 17u && x_memeq(rx_b + 62u, v6_telem_tx, 16u)) {
					got_v6_out = 1;
					break;
				}
			}
		}
		if (!got_v6_out && attempt == 0u) {
			send_nd6_na480(nd_ip6, feth2_mac, k_peer_mac, sa6_peer.sin6_addr, sa6_fsw.sin6_addr, sa6_peer.sin6_addr);
			if (send_tx_v6_upp480(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow6_479.nfr_flow_uuid, sa6_fsw.sin6_addr, sa6_peer.sin6_addr, v6_telem_tx) != 0) return -15;
		}
	}
	if (!got_v6_out) return -15;

	uint8_t l2_v4[60]; x_zero(l2_v4, sizeof(l2_v4));
	memcpy(l2_v4, feth2_mac, 6u); memcpy(l2_v4 + 6u, k_peer_mac, 6u);
	l2_v4[12] = 0x08u; l2_v4[13] = 0x00u;
	uint8_t *ip4_in = l2_v4 + 14u;
	ip4_in[0] = 0x45u; ip4_in[3] = 44u; ip4_in[4] = 0x48u; ip4_in[5] = 0x04u; ip4_in[8] = 64u; ip4_in[9] = 17u;
	memcpy(ip4_in + 12u, &sa4_peer.sin_addr, 4u); memcpy(ip4_in + 16u, &sa4_fsw.sin_addr, 4u);
	uint16_t i4cs = ipv4_csum479(ip4_in, 20u);
	ip4_in[10] = (uint8_t)(i4cs >> 8); ip4_in[11] = (uint8_t)(i4cs & 0xffu);
	ip4_in[20] = (uint8_t)(48003u >> 8); ip4_in[21] = (uint8_t)(48003u & 0xffu);
	ip4_in[22] = (uint8_t)(48002u >> 8); ip4_in[23] = (uint8_t)(48002u & 0xffu);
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

	if (send_tx_v4_upp480(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_479.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, v4_telem_tx) != 0) return -17;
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
		if (send_tx_v4_upp480(fsw_fd, al_r, al_sd, tx_r, tx_sd, g_flow4_479.nfr_flow_uuid, sa4_fsw.sin_addr, sa4_peer.sin_addr, v4_telem_tx) != 0) return -17;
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

static int query_sysctl_u32_480(const char *name, uint32_t *out_v) {
	uint32_t v = 0u, sz = 4u;
	if (xsys_sysctlbyname464(name, x_strlen(name), &v, &sz, (const void *)0, 0u) != 0 || sz != 4u) return -1;
	*out_v = v;
	return 0;
}

int main(int argc, char **argv) {
	/* Stage 0: DYLD PIE Constructor & 335-Page MockFS Baseline */
	if (g_ctor479 != 3u) return 0x71;
	if (argc < 2 || !x_streq(argv[1], "--cdev32-480")) return 0x72;
	uint32_t tk = xsys_task_self();
	uint32_t hs = xsys_host_self();
	uint32_t rp = xsys_reply_port441();
	if (tk == 0u || hs == 0u || rp == 0u || xsys_getpid() <= 2) return 0x73;
	x_zero(&g_sfs479, sizeof(g_sfs479));
	if (xsys_statfs64("/", &g_sfs479) != 0 || (g_sfs479.f_blocks - g_sfs479.f_bfree) != 335ull) return 0x74;

	/* Stage 1: All 10 hw.msm8909.* Sysctls + /dev/soc0 Summary, Self-Test & 18-Subsystem Matrix (32 Hardware cdevs) */
	{
		static const struct { const char *name; uint32_t minv; uint32_t maxv; } k_sys[10] = {
			{ "hw.msm8909.dtb_nodes_enabled",   325u,        325u        },
			{ "hw.msm8909.dtb_nodes_bound",     325u,        325u        },
			{ "hw.msm8909.drv_families_bound",  168u,        168u        },
			{ "hw.msm8909.spmi_channels",       64u,         256u        },
			{ "hw.msm8909.hw_cdevs_count",      32u,         128u        },
			{ "hw.msm8909.mpm_sleep_ticks",     1u,          0xffffffffu },
			{ "hw.msm8909.est_cpu_mhz",         100u,        2400u       },
			{ "hw.msm8909.subsys_covered_mask", 0x0003ffffu, 0x0003ffffu },
			{ "hw.msm8909.wdt_bark_ticks",      1u,          0xffffffffu },
			{ "hw.msm8909.pon_reason",          0x00010000u, 0xffffffffu }
		};
		for (uint32_t i = 0u; i < 10u; i++) {
			uint32_t v = 0u;
			if (query_sysctl_u32_480(k_sys[i].name, &v) != 0 || v < k_sys[i].minv || v > k_sys[i].maxv) return 0x75;
		}
	}
	int soc_fd = xsys_open("/dev/soc0", 0u, 0u);
	if (soc_fd < 0) return 0x76;
	x_zero(&g_sum479, sizeof(g_sum479));
	x_zero(&g_st479, sizeof(g_st479));
	x_zero(&g_mtx479, sizeof(g_mtx479));
	if (xsys_ioctl442(soc_fd, MSM_IOC_DRV_SUMMARY, &g_sum479) != 0 || g_sum479.bound_nodes != 325u ||
	    xsys_ioctl442(soc_fd, MSM_IOC_DRV_SELFTEST, &g_st479) != 0 || g_st479.cdevs_registered < 32u || g_st479.passed_subsys_mask != 0x0003ffffu ||
	    xsys_ioctl442(soc_fd, MSM_IOC_SUBSYS_MATRIX, &g_mtx479) != 0 || g_mtx479.total_cdevs < 32u || g_mtx479.total_nodes != 325u) {
		xsys_close(soc_fd); return 0x76;
	}
	xsys_close(soc_fd);
	g_cdev_mask479 = (1u << 0); /* Bit 0: /dev/soc0 */

	/* Stage 2: Sweep Bits 1..15 (15 Established Minor-Multiplexed Hardware /dev Drivers) */
	{
		static const struct { const char *path; uint32_t cmd; uint32_t magic; uint8_t bit; } k_iodevs[15] = {
			{ "/dev/rtc0",    MSM_IOC_RTC_SAMPLE,    MSM_RTC_SAMPLE_MAGIC,    1u  },
			{ "/dev/pwr0",    MSM_IOC_PWR_SAMPLE,    MSM_PWR_SAMPLE_MAGIC,    2u  },
			{ "/dev/blsp0",   MSM_IOC_BLSP_SAMPLE,   MSM_BLSP_SAMPLE_MAGIC,   3u  },
			{ "/dev/apcs0",   MSM_IOC_APCS_SAMPLE,   MSM_APCS_SAMPLE_MAGIC,   4u  },
			{ "/dev/clk0",    MSM_IOC_CLK_SAMPLE,    MSM_CLK_SAMPLE_MAGIC,    5u  },
			{ "/dev/adc0",    MSM_IOC_ADC_SAMPLE,    MSM_ADC_SAMPLE_MAGIC,    6u  },
			{ "/dev/perf0",   MSM_IOC_PERF_SAMPLE,   MSM_PERF_SAMPLE_MAGIC,   7u  },
			{ "/dev/ipc0",    MSM_IOC_IPC_SAMPLE,    MSM_IPC_SAMPLE_MAGIC,    8u  },
			{ "/dev/memctl0", MSM_IOC_MEMCTL_SAMPLE, MSM_MEMCTL_SAMPLE_MAGIC, 9u  },
			{ "/dev/sec0",    MSM_IOC_SEC_SAMPLE,    MSM_SEC_SAMPLE_MAGIC,    10u },
			{ "/dev/media0",  MSM_IOC_MEDIA_SAMPLE,  MSM_MEDIA_SAMPLE_MAGIC,  11u },
			{ "/dev/wdt0",    MSM_IOC_WDT_SAMPLE,    MSM_WDT_SAMPLE_MAGIC,    12u },
			{ "/dev/gic0",    MSM_IOC_GIC_SAMPLE,    MSM_GIC_SAMPLE_MAGIC,    13u },
			{ "/dev/sdhci0",  MSM_IOC_SDHCI_SAMPLE,  MSM_SDHCI_SAMPLE_MAGIC,  14u },
			{ "/dev/leds0",   MSM_IOC_LEDS_SAMPLE,   MSM_LEDS_SAMPLE_MAGIC,   15u }
		};
		uint32_t sbuf[16];
		for (uint32_t i = 0u; i < 15u; i++) {
			x_zero(sbuf, sizeof(sbuf));
			int f = xsys_open(k_iodevs[i].path, 0u, 0u);
			if (f >= 0 && xsys_ioctl442(f, k_iodevs[i].cmd, sbuf) == 0 && sbuf[0] == k_iodevs[i].magic) {
				g_cdev_mask479 |= (1u << k_iodevs[i].bit);
				if (i == 5u) memcpy(&g_adc479, sbuf, sizeof(g_adc479));
				if (i == 6u) memcpy(&g_pf0_479, sbuf, sizeof(g_pf0_479));
			}
			if (f >= 0) xsys_close(f);
		}
	}

	/* Stage 3: Deep ASCII + Binary Ioctl Verification of All 8 New Granular Hardware /dev Drivers (Bits 16..23) */
	{
		void * const k_dsts[8] = {
			&g_i2c480, &g_spi0_480, &g_uart480, &g_bam480,
			&g_gpu480, &g_aud480,   &g_mdm480,  &g_pon480
		};
		for (uint32_t i = 0u; i < 8u; i++) {
			char txt[96];
			x_zero(txt, sizeof(txt));
			x_zero(k_dsts[i], 48u);
			int fd = xsys_open(k_new8_480[i].path, 0u, 0u);
			int rn = (fd >= 0) ? xsys_read(fd, txt, 88u) : -1;
			int io = (fd >= 0) ? xsys_ioctl442(fd, k_new8_480[i].cmd, k_dsts[i]) : -1;
			if (fd >= 0) xsys_close(fd);
			if (rn < (int)k_new8_480[i].plen || !x_memeq(txt, k_new8_480[i].prefix, k_new8_480[i].plen) ||
			    io != 0 || ((const uint32_t *)k_dsts[i])[0] != k_new8_480[i].magic) {
				return (int)(0x77u + i);
			}
		}
		if (g_i2c480.first_i2c_base == 0u || g_i2c480.i2c_ctrl_nodes < 1u || g_i2c480.i2c_client_nodes < 2u) return 0x77;
		g_cdev_mask479 |= (1u << 16);
		if (g_spi0_480.qup5_clks_on != 1u || g_spi0_480.qup5_hw_ver == 0u || g_spi0_480.spi_dtb_nodes < 2u) return 0x78;
		g_cdev_mask479 |= (1u << 17);
		if (g_uart480.first_uart_base == 0u || g_uart480.uart_dtb_nodes < 1u || g_uart480.mpm_32k_ticks == 0u) return 0x79;
		g_cdev_mask479 |= (1u << 18);
		if (g_bam480.blsp_bam_base == 0u || g_bam480.usb_bam_base == 0u || g_bam480.bam_total_nodes < 3u) return 0x7a;
		g_cdev_mask479 |= (1u << 19);
		if (g_gpu480.kgsl_phys_base == 0u || g_gpu480.gpu_dtb_nodes < 2u || g_gpu480.mdss_dtb_nodes < 4u) return 0x7b;
		g_cdev_mask479 |= (1u << 20);
		if (g_aud480.wcd_perph_id == 0u || g_aud480.audio_spmi_ok_mask != 0x7u || g_aud480.audio_total_nodes < 15u) return 0x7c;
		g_cdev_mask479 |= (1u << 21);
		if (g_mdm480.mss_pil_nodes < 2u || g_mdm480.wcnss_nodes < 1u || g_mdm480.smd_ipc_nodes < 5u) return 0x7d;
		g_cdev_mask479 |= (1u << 22);
		if (g_pon480.pm8909_revid == 0u || g_pon480.pon_perph_id == 0u || (g_pon480.pshold_val & 1u) == 0u || g_pon480.pon_dtb_nodes < 2u) return 0x7e;
		g_cdev_mask479 |= (1u << 23);
	}

	/* Stage 4: Standalone Block/SPMI/Thermal/GPIO/USB/Input/RNG/FB0 Sweep (Bits 24..31 -> Full 32-Bit 0xffffffff) */
	{
		static uint8_t ebuf[1024];
		int rfd = xsys_open("/dev/rdisk0", 0u, 0u);
		if (rfd >= 0 && xsys_pread467(rfd, ebuf, 1024u, 0ull) == 1024 &&
		    ebuf[510] == 0x55u && ebuf[511] == 0xaau && x_memeq(ebuf + 512u, "EFI PART", 8u)) {
			g_cdev_mask479 |= (1u << 24);
		}
		if (rfd >= 0) xsys_close(rfd);
	}
	int bfd = xsys_open("/system/build.prop", 0u, 0u);
	if (bfd < 0) return 0x7f;
	uint32_t mva = e2e_mmap_ro(bfd, 4096u);
	xsys_close(bfd);
	if (mva == 0u || mva >= 0xfffff000u || ((const uint8_t *)mva)[0] == 0u) return 0x7f;
	(void)xsys_munmap(mva, 4096u);

	static const char * const k_cdevs6[6] = { "/dev/pmic0", "/dev/thermal0", "/dev/gpio0", "/dev/usb0", "/dev/input0", "/dev/urandom" };
	for (uint32_t ci = 0u; ci < 6u; ci++) {
		int cfd = xsys_open(k_cdevs6[ci], 0u, 0u);
		uint32_t cw[4] = { 0u, 0u, 0u, 0u };
		if (cfd >= 0 && xsys_read(cfd, cw, 16u) == 16 && (cw[0] | cw[1]) != 0u) g_cdev_mask479 |= (1u << (25u + ci));
		if (cfd >= 0) xsys_close(cfd);
	}

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(288u, 308u, 0x07efu, &fb_hash) != 0 || fb_hash == 0u) return 0x81;
	{
		int sfd = xsys_open("/dev/spi0", 0u, 0u);
		x_zero(&g_spi1_480, sizeof(g_spi1_480));
		if (sfd >= 0 && xsys_ioctl442(sfd, MSM_IOC_SPI_SAMPLE, &g_spi1_480) == 0 &&
		    g_spi1_480.fb0_spi_flushes > g_spi0_480.fb0_spi_flushes) {
			g_cdev_mask479 |= (1u << 31);
		}
		if (sfd >= 0) xsys_close(sfd);
	}
	if (g_cdev_mask479 != 0xffffffffu) return 0x82;

	/* Stage 5: 4-Core Cortex-A7 SMP Concurrent 8-Driver GCD Stress + TSENS Thermal Stability + bsdthread */
	__atomic_store_n(&g_wq_drv_ok479, 0u, __ATOMIC_SEQ_CST);
	uint32_t img_before = xsys_dyld_image_count();
	uint32_t ph = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (ph == 0u || xsys_dyld_image_count() != (img_before + 1u)) return 0x85;
	g_plug_fn479 = xsys_dlsym(ph, "plug_xpc_eval");
	if (g_plug_fn479 == 0u || xsys_dispatch_wq_init() != 0) return 0x85;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker480, (uint32_t)&g_slots479[s], 1u) != 0) return 0x86;
	}
	for (uint32_t spin = 0u; spin < 200000u && xsys_wq_done_count() < 4u; spin++) xsys_swtch_pri();
	if (xsys_wq_done_count() < 4u || g_plug_xor479 == 0u || __atomic_load_n(&g_wq_drv_ok479, __ATOMIC_SEQ_CST) != 0xffu) return 0x86;
	if (xsys_dlclose(ph) != 0 || xsys_dyld_image_count() != img_before) return 0x86;
	{
		struct msm_adc_sample479 ad_post; x_zero(&ad_post, sizeof(ad_post));
		int afd = xsys_open("/dev/adc0", 0u, 0u);
		uint32_t tavg_p = ad_post.tsens_max_avg & 0xffffu, tmax_p = ad_post.tsens_max_avg >> 16;
		int aok = (afd >= 0 && xsys_ioctl442(afd, MSM_IOC_ADC_SAMPLE, &ad_post) == 0 &&
		           (ad_post.tsens_s0_raw != 0u || tmax_p != 0u) &&
		           ad_post.tsens_min_code <= tavg_p && tavg_p <= tmax_p && tmax_p < 0x3f8u);
		if (afd >= 0) xsys_close(afd);
		if (!aok) return 0x86;
	}

	__atomic_store_n(&g_bthr_magic480, 0u, __ATOMIC_SEQ_CST);
	uint32_t bstack_top = ((uint32_t)&g_bthr_stk480[512]) & ~15u;
	uint32_t brc = (uint32_t)xsys_bsdthread_create474((void *)((uint32_t)&bthr_entry480 & ~1u), (void *)0x80u, (void *)bstack_top, (void *)0, 0x01000000u);
	if (brc == 0u || brc >= 0xfffff000u) return 0x87;
	for (uint32_t sp = 0u; sp < 100000u && __atomic_load_n(&g_bthr_magic480, __ATOMIC_SEQ_CST) == 0u; sp++) xsys_swtch_pri();
	if ((__atomic_load_n(&g_bthr_magic480, __ATOMIC_SEQ_CST) & 0xffff00u) != 0x480b00u) return 0x87;

	/* Stage 6: PF_SYSTEM socctl opt=3..8 + Dual-Stack IPv4+IPv6 Skywalk Flowswitch 32-Device Telemetry */
	uint32_t sky_pkts = 0u;
	int nrc = run_e2e_network_telem480(&sky_pkts);
	if (nrc != 0) return 0xc0 - nrc;
	if (sky_pkts != 4u) return 0x88;

	/* Stage 7: Guarded Mach Port + Out-of-Line bplist00 XPC 51-App / 32-Driver Report ("CD480") */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0x90;
	if (xsys_mach_port_construct_guarded(tk, 1u, 8u, 0x4800cafeu, 0u, &gport) != 0 || gport == 0u) return 0x90;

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
	reg_msg.id = 0x4801;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)xsys_getpid();
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0x91;

	x_zero(&rpc_rx, sizeof(rpc_rx));
	if (xsys_mach_msg(&rpc_rx, 0x03000102u, 0u, sizeof(rpc_rx), gport, 6000u) != 0) return 0x92;
	if (rpc_rx.id != 0x4802 || rpc_rx.magic != 0x58504331u || rpc_rx.ool_addr == 0u || rpc_rx.bplist_len < 16u) return 0x92;

	uint32_t vt = 0u, slen = 0u;
	uint64_t op_val = 0ull;
	const void *sptr = (const void *)0;
	if (xsys_bplist_get((const void *)rpc_rx.ool_addr, rpc_rx.bplist_len, "op", &vt, &op_val, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 10u || !x_memeq(sptr, "CDEV32_480", 10u)) {
		return 0x92;
	}
	(void)xsys_vm_deallocate(tk, rpc_rx.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0x93;
	struct cf_kv479 kvs[6];
	x_zero(kvs, sizeof(kvs));
	kvs[0].key = "hw_cdevs";  kvs[0].vtype = 1u; kvs[0].u64_val = 32ull;
	kvs[1].key = "cdev_mask"; kvs[1].vtype = 1u; kvs[1].u64_val = (uint64_t)g_cdev_mask479;
	kvs[2].key = "subsys_ok"; kvs[2].vtype = 1u; kvs[2].u64_val = 18ull;
	kvs[3].key = "sky_pkts";  kvs[3].vtype = 1u; kvs[3].u64_val = (uint64_t)sky_pkts;
	kvs[4].key = "status";    kvs[4].vtype = 2u; kvs[4].ptr_val = "CD480"; kvs[4].ptr_len = 5u;
	kvs[5].key = "wq_xor";    kvs[5].vtype = 1u; kvs[5].u64_val = (uint64_t)g_plug_xor479;
	int bp_len = xsys_bplist_encode_dict((void *)rep_va, 4096u, kvs, 6u);
	if (bp_len <= 16) return 0x93;

	x_zero(&rpc_tx, sizeof(rpc_tx));
	rpc_tx.bits = 0x80000000u | 18u;
	rpc_tx.size = sizeof(rpc_tx);
	rpc_tx.remote = rpc_rx.remote;
	rpc_tx.id = 0x4803;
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
	if (xsys_mach_msg(&ack_rx, 0x102u, 0u, sizeof(ack_rx), gport, 6000u) != 0 || ack_rx.id != 0x4804) return 0x93;

	(void)xsys_mach_port_dealloc(tk, bs_port);
	(void)xsys_mach_port_dealloc(tk, hs);
	(void)xsys_mach_port_dealloc(tk, rp);
	return 0x9e;
}
