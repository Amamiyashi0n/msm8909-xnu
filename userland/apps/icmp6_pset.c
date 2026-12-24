/*
 * Milestone #458: userland/apps/icmp6_pset.c (/tmp/icmp6_pset458, armv7k MH_PIE, 0 blx, exit 0x87)
 * 1. IPv6 ICMPv6 Raw Type-Bitmap Filtering (SOCK_RAW IPPROTO_ICMPV6=58, ICMP6_FILTER=18) +
 *    Native Kernel ICMP6_ECHO_REQUEST (128) -> ICMP6_ECHO_REPLY (129) Reflection +
 *    RFC 3542 IPv6 Extension-Header Chain (IPV6_HOPOPTS=49, IPV6_DSTOPTS=50, IPV6_HOPLIMIT=47, IPV6_TCLASS=36)
 *    with recvmsg Ancillary CMSG Delivery & iptap0 (DLT_PKTAP=149) Wire Chain (0 -> 60 -> 17) Verification
 * 2. Entitled Darwin VFS Inode-Handle Tracking & Open Across Cross-Directory Rename
 *    (rename + SYS_fsgetpath 427 + Entitled SYS_openbyid_np 479 via Real Kernel cs_blob XML Entitlement Check)
 * 3. Mach Port-Set Multi-Source Multiplexing, Right Extraction, Space Enumeration & No-Senders Notification
 *    (MIG 3200, 3204, 3205, 3207, 3210, 3211, 3212, 3213, 3215, 3222, 3226, 3227; MACH_NOTIFY_NO_SENDERS=70)
 * 4. Mach VM Cross-Region OOL Write, Protection, Inheritance, Msync, Page-Query, Region-Recurse & OOL CoW Read
 *    (MIG 4802, 4803, 4804, 4806, 4809, 4814, 4815)
 * 5. 4-Core GCD Workqueue + dlclose + ST7789 Amber-Gold Band 156..178 (0xfd20) + XPC1 CoW OOL bplist00 ("IP458")
 */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

#pragma pack(push, 1)
struct xcf_kv458 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *buf_ptr;
	uint32_t buf_len;
};

struct sockaddr_in6_458 {
	uint8_t sin6_len;
	uint8_t sin6_family;
	uint16_t sin6_port;
	uint32_t sin6_flowinfo;
	uint8_t sin6_addr[16];
	uint32_t sin6_scope_id;
};

struct ifreq32_458 {
	char ifr_name[16];
	uint8_t ifr_ifru[16];
};

struct iovec32_458 {
	uint32_t iov_base;
	uint32_t iov_len;
};

struct user32_msghdr458 {
	uint32_t msg_name;
	uint32_t msg_namelen;
	uint32_t msg_iov;
	int32_t  msg_iovlen;
	uint32_t msg_control;
	uint32_t msg_controllen;
	int32_t  msg_flags;
};

struct cmsghdr458 {
	uint32_t cmsg_len;
	int32_t  cmsg_level;
	int32_t  cmsg_type;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct stat64_32_458 {
	int32_t st_dev;
	uint16_t st_mode;
	uint16_t st_nlink;
	uint64_t st_ino;
	uint32_t st_uid;
	uint32_t st_gid;
	int32_t st_rdev;
	uint32_t st_times[8];
	uint32_t _aapcs_pad60;
	int64_t st_size;
	int64_t st_blocks;
	int32_t st_blksize;
	uint32_t st_flags;
	uint32_t st_gen;
	int32_t st_lspare;
	int64_t st_qspare[2];
	uint32_t _tail_guard[4];
};

struct statfs64_458 {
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

struct mig_hdr458 {
	uint32_t bits, size, remote, local, voucher;
	int32_t id;
};
#pragma pack(pop)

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
extern int xsys_fsgetpath(char *buf, uint32_t bsz, const void *fsid, uint64_t objid);

extern int xsys_fcntl442(int fd, int cmd, uint32_t arg);
extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_bind442(int s, const void *addr, uint32_t alen);
extern int xsys_sendto442(int s, const void *buf, uint32_t len, int flags, const void *to, uint32_t tolen);
extern int xsys_recvfrom442(int s, void *buf, uint32_t len, int flags, void *from, uint32_t *fromlen);
extern int xsys_setsockopt443(int s, int lvl, int opt, const void *val, uint32_t vlen);
extern int xsys_getsockopt450(int s, int lvl, int opt, void *val, uint32_t *vlen);
extern int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag);
extern int xsys_statfs64_449(const char *path, void *buf);
extern int xsys_rename451(const char *from, const char *to);
extern int xsys_recvmsg452(int s, void *msg, int flags);
extern int xsys_sendmsg452(int s, const void *msg, int flags);
extern int xsys_unlink453(const char *path);
extern int xsys_mkdir454(const char *path, int mode);
extern int xsys_rmdir454(const char *path);
extern int xsys_openbyid458(const void *fsid, const void *objid, int oflags);

static volatile uint32_t g_ctor458 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static uint8_t g_bpf_buf[16384];
static struct statfs64_458 g_sfs458;

__attribute__((constructor))
static void icmp6pset458_ctor(void) {
	g_ctor458 = xsys_step_order(2u);
}

void *memset(void *dst, int c, uint32_t n) {
	uint8_t *b = (uint8_t *)dst;
	for (uint32_t i = 0u; i < n; i++) b[i] = (uint8_t)c;
	return dst;
}

void *memcpy(void *dst, const void *src, uint32_t n) {
	uint8_t *d = (uint8_t *)dst;
	const uint8_t *s = (const uint8_t *)src;
	for (uint32_t i = 0u; i < n; i++) d[i] = s[i];
	return dst;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	if (cap == 0u) return;
	while (i + 1u < cap && src[i] != '\0') { dst[i] = src[i]; i++; }
	dst[i] = '\0';
}

static uint16_t bswap16_458(uint16_t v) {
	return (uint16_t)((v >> 8) | (v << 8));
}

static uint32_t get_u32_le458(const uint8_t *p) {
	return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint16_t get_u16_le458(const uint8_t *p) {
	return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static int if_create458(int s, const char *name) {
	struct ifreq32_458 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, name, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy458(int s, const char *name) {
	struct ifreq32_458 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, name, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

__attribute__((noinline))
static uint32_t call_plug_u32x2_458(uint32_t fn_addr, uint32_t a, uint32_t b) {
	register uint32_t r0 __asm__("r0") = a;
	register uint32_t r1 __asm__("r1") = b;
	register uint32_t r3 __asm__("r3") = fn_addr;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"mov pc, r3\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r3)
		:
		: "r2", "r12", "lr", "memory", "cc"
	);
	return r0;
}

static void wq_worker458(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t a = 0x4580u + slot;
	uint32_t b = 0xd458u ^ (slot << 4);
	uint32_t v = call_plug_u32x2_458(fn, a, b);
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

static int mig_rpc458(void *req, uint32_t ssz, void *rep, uint32_t rsz, uint32_t rport, int32_t exp_id) {
	struct mig_hdr458 *rh = (struct mig_hdr458 *)rep;
	if (xsys_mach_msg(req, 1u /* MACH_SEND_MSG */, ssz, 0u, 0u, 0u) != 0) return -1;
	if (xsys_mach_msg(rep, 0x102u /* MACH_RCV_MSG | MACH_RCV_TIMEOUT */, 0u, rsz, rport, 3000u) != 0) return -2;
	if (rh->id != exp_id) return -3;
	return 0;
}

int main(int argc, char **argv) {
	if (g_ctor458 != 3u) return 0xd0;
	if (argc >= 2 && argv[1] && argv[1][0] == '-' && argv[1][1] == '-' &&
	    argv[1][2] == 'u' && argv[1][3] == 'n') {
		int32_t dummy_fsid[2] = { 1, 1 };
		uint64_t dummy_ino = 2ull;
		if (xsys_openbyid458(dummy_fsid, &dummy_ino, 0) != -1 /* -EPERM */) return 0xd0;
		return 0x4f;
	}

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rp = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rp == 0u) return 0xd0;

	/* === 1A. IPv6 ICMPv6 SOCK_RAW (58) + ICMP6_FILTER (18) 256-Bit Bitmap & Kernel Echo Reflection === */
	int ic6_rx = xsys_socket442(30 /* AF_INET6 */, 3 /* SOCK_RAW */, 58 /* IPPROTO_ICMPV6 */);
	int ic6_tx = xsys_socket442(30 /* AF_INET6 */, 3 /* SOCK_RAW */, 58 /* IPPROTO_ICMPV6 */);
	if (ic6_rx < 0 || ic6_tx < 0) return 0xd1;
	(void)xsys_fcntl442(ic6_rx, 4 /* F_SETFL */, 4u /* O_NONBLOCK */);

	struct sockaddr_in6_458 lo6;
	x_zero(&lo6, sizeof(lo6));
	lo6.sin6_len = 28u;
	lo6.sin6_family = 30u;
	lo6.sin6_addr[15] = 1u;
	if (xsys_bind442(ic6_rx, &lo6, 28u) != 0) return 0xd1;

	uint32_t flt[8];
	uint32_t flen = sizeof(flt);
	x_zero(flt, sizeof(flt));
	if (xsys_getsockopt450(ic6_rx, 58 /* IPPROTO_ICMPV6 */, 18 /* ICMP6_FILTER */, flt, &flen) != 0 ||
	    flen != 32u || flt[0] != 0xffffffffu || flt[4] != 0xffffffffu) {
		return 0xd1;
	}

	/* In XNU/KAME icmp6_filter, 1 = PASS and 0 = BLOCK: block 128/129, pass ONLY experimental type 200 */
	x_zero(flt, sizeof(flt));
	flt[200u >> 5] = (1u << (200u & 31u));
	if (xsys_setsockopt443(ic6_rx, 58, 18 /* ICMP6_FILTER */, flt, 32u) != 0) return 0xd2;

	uint8_t echo_pkt[27], exp_pkt[27], ic_buf[64];
	x_zero(echo_pkt, sizeof(echo_pkt));
	echo_pkt[0] = 128u; /* ICMP6_ECHO_REQUEST */
	echo_pkt[1] = 0u;
	echo_pkt[4] = 0x04u; echo_pkt[5] = 0x58u;
	echo_pkt[6] = 0x00u; echo_pkt[7] = 0x01u;
	memcpy(echo_pkt + 8u, "ICMP6_ECHO458_PING!", 19u);
	if (xsys_sendto442(ic6_tx, echo_pkt, 27u, 0, &lo6, 28u) != 27) return 0xd2;
	for (uint32_t t = 0u; t < 32u; t++) xsys_swtch_pri();
	if (xsys_recvfrom442(ic6_rx, ic_buf, sizeof(ic_buf), 0, 0, 0) != -35 /* -EAGAIN */) return 0xd2;

	x_zero(exp_pkt, sizeof(exp_pkt));
	exp_pkt[0] = 200u; /* Experimental ICMPv6 type 200 */
	exp_pkt[1] = 7u;
	exp_pkt[4] = 0x04u; exp_pkt[5] = 0x58u;
	exp_pkt[6] = 0x00u; exp_pkt[7] = 0x02u;
	memcpy(exp_pkt + 8u, "ICMP6_EXP200_PASS!!", 19u);
	if (xsys_sendto442(ic6_tx, exp_pkt, 27u, 0, &lo6, 28u) != 27) return 0xd2;

	int ic_len = -35;
	x_zero(ic_buf, sizeof(ic_buf));
	for (uint32_t t = 0u; t < 400u; t++) {
		ic_len = xsys_recvfrom442(ic6_rx, ic_buf, sizeof(ic_buf), 0, 0, 0);
		if (ic_len >= 0) break;
		xsys_swtch_pri();
	}
	if (ic_len != 27 || ic_buf[0] != 200u || ic_buf[1] != 7u ||
	    (ic_buf[2] | ic_buf[3]) == 0u /* kernel auto-filled ICMPv6 checksum */ ||
	    !x_memeq(ic_buf + 8u, "ICMP6_EXP200_PASS!!", 19u)) {
		return 0xd2;
	}

	/* Reconfigure ICMP6_FILTER to pass ONLY 129 (ICMP6_ECHO_REPLY), blocking outbound 128 request */
	x_zero(flt, sizeof(flt));
	flt[129u >> 5] = (1u << (129u & 31u));
	if (xsys_setsockopt443(ic6_rx, 58, 18 /* ICMP6_FILTER */, flt, 32u) != 0) return 0xd3;

	echo_pkt[7] = 0x03u; /* seq = 3 */
	if (xsys_sendto442(ic6_tx, echo_pkt, 27u, 0, &lo6, 28u) != 27) return 0xd3;
	ic_len = -35;
	x_zero(ic_buf, sizeof(ic_buf));
	for (uint32_t t = 0u; t < 400u; t++) {
		ic_len = xsys_recvfrom442(ic6_rx, ic_buf, sizeof(ic_buf), 0, 0, 0);
		if (ic_len >= 0) break;
		xsys_swtch_pri();
	}
	if (ic_len != 27 || ic_buf[0] != 129u /* ICMP6_ECHO_REPLY */ || ic_buf[1] != 0u ||
	    (ic_buf[2] | ic_buf[3]) == 0u ||
	    ic_buf[4] != 0x04u || ic_buf[5] != 0x58u || ic_buf[6] != 0x00u || ic_buf[7] != 0x03u ||
	    !x_memeq(ic_buf + 8u, "ICMP6_ECHO458_PING!", 19u)) {
		return 0xd3;
	}
	xsys_close(ic6_rx);
	xsys_close(ic6_tx);

	/* === 1B. RFC 3542 IPv6 HOPOPTS (49) + DSTOPTS (50) + HOPLIMIT (47) + TCLASS (36) & iptap0 Wire Chain === */
	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xd4;
	if_destroy458(ctl_s, "iptap0");
	if (if_create458(ctl_s, "iptap0") != 0) { xsys_close(ctl_s); return 0xd4; }

	int bpf_fd = xsys_open("/dev/bpf0", 2u /* O_RDWR */, 0u);
	if (bpf_fd < 0) { if_destroy458(ctl_s, "iptap0"); xsys_close(ctl_s); return 0xd4; }
	(void)xsys_fcntl442(bpf_fd, 4, 4u);
	uint32_t req_blen = 16384u, bpf_dlt = 0u, one = 1u;
	struct ifreq32_458 tap_ifr;
	x_zero(&tap_ifr, sizeof(tap_ifr));
	x_strcopy(tap_ifr.ifr_name, "iptap0", 16u);
	if (xsys_ioctl442(bpf_fd, 0xc0044266u /* BIOCSBLEN */, &req_blen) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x8020426cu /* BIOCSETIF */, &tap_ifr) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x4004426au /* BIOCGDLT */, &bpf_dlt) != 0 || bpf_dlt != 149u ||
	    xsys_ioctl442(bpf_fd, 0x80044270u /* BIOCIMMEDIATE */, &one) != 0 ||
	    xsys_ioctl442(bpf_fd, 0x80044277u /* BIOCSSEESENT */, &one) != 0) {
		xsys_close(bpf_fd); if_destroy458(ctl_s, "iptap0"); xsys_close(ctl_s); return 0xd4;
	}

	int u6_rx = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	int u6_tx = xsys_socket442(30, 2 /* SOCK_DGRAM */, 17 /* IPPROTO_UDP */);
	(void)xsys_fcntl442(u6_rx, 4, 4u);
	struct sockaddr_in6_458 ep6;
	x_zero(&ep6, sizeof(ep6));
	ep6.sin6_len = 28u; ep6.sin6_family = 30u;
	ep6.sin6_port = bswap16_458(14581u);
	ep6.sin6_addr[15] = 1u;

	uint8_t hbh_opt[8] = { 0u, 0u /* (0+1)*8 = 8 B */, 0x1eu /* RFC 4727 skip exp */, 4u, 'H', 'B', '5', '8' };
	uint8_t dst_opt[8] = { 0u, 0u /* (0+1)*8 = 8 B */, 0x1eu /* RFC 4727 skip exp */, 4u, 'D', 'S', '5', '8' };
	uint8_t chk_opt[16];
	uint32_t chk_len1 = sizeof(chk_opt), chk_len2 = sizeof(chk_opt);
	int hlim45 = 45, tcls88 = 0x88;

	int opt_ok = (u6_rx >= 0 && u6_tx >= 0 &&
	    xsys_bind442(u6_rx, &ep6, 28u) == 0 &&
	    xsys_setsockopt443(u6_rx, 41, 35 /* IPV6_RECVTCLASS */, &one, 4u) == 0 &&
	    xsys_setsockopt443(u6_rx, 41, 37 /* IPV6_RECVHOPLIMIT */, &one, 4u) == 0 &&
	    xsys_setsockopt443(u6_rx, 41, 39 /* IPV6_RECVHOPOPTS */, &one, 4u) == 0 &&
	    xsys_setsockopt443(u6_rx, 41, 40 /* IPV6_RECVDSTOPTS */, &one, 4u) == 0 &&
	    xsys_setsockopt443(u6_tx, 41, 49 /* IPV6_HOPOPTS */, hbh_opt, 8u) == 0 &&
	    xsys_setsockopt443(u6_tx, 41, 50 /* IPV6_DSTOPTS */, dst_opt, 8u) == 0 &&
	    xsys_setsockopt443(u6_tx, 41, 4 /* IPV6_UNICAST_HOPS */, &hlim45, 4u) == 0 &&
	    xsys_setsockopt443(u6_tx, 41, 47 /* sticky IPV6_HOPLIMIT deprecated in RFC 3542 */, &hlim45, 4u) == -42 /* -ENOPROTOOPT */ &&
	    xsys_setsockopt443(u6_tx, 41, 36 /* IPV6_TCLASS */, &tcls88, 4u) == 0 &&
	    xsys_getsockopt450(u6_tx, 41, 49, chk_opt, &chk_len1) == 0 && chk_len1 == 8u &&
	    xsys_getsockopt450(u6_tx, 41, 50, chk_opt, &chk_len2) == 0 && chk_len2 == 8u);

	(void)xsys_ioctl442(bpf_fd, 0x20004268u /* BIOCFLUSH */, 0);
	const char *ext_msg = "EXTHDR458_HBH_DST_UDP_OK";
	struct iovec32_458 tiov = { (uint32_t)ext_msg, 24u };
	struct user32_msghdr458 tmh;
	x_zero(&tmh, sizeof(tmh));
	tmh.msg_name = (uint32_t)&ep6;
	tmh.msg_namelen = 28u;
	tmh.msg_iov = (uint32_t)&tiov;
	tmh.msg_iovlen = 1;
	if (!opt_ok || xsys_sendmsg452(u6_tx, &tmh, 0) != 24) {
		if (u6_rx >= 0) xsys_close(u6_rx);
		if (u6_tx >= 0) xsys_close(u6_tx);
		xsys_close(bpf_fd); if_destroy458(ctl_s, "iptap0"); xsys_close(ctl_s);
		return 0xd5;
	}

	uint8_t rx_pay[32], rx_ctl[256] __attribute__((aligned(4)));
	struct iovec32_458 riov = { (uint32_t)rx_pay, sizeof(rx_pay) };
	struct user32_msghdr458 rmh;
	int mrn = -35;
	for (uint32_t t = 0u; t < 400u; t++) {
		x_zero(rx_pay, sizeof(rx_pay));
		x_zero(rx_ctl, sizeof(rx_ctl));
		x_zero(&rmh, sizeof(rmh));
		rmh.msg_iov = (uint32_t)&riov;
		rmh.msg_iovlen = 1;
		rmh.msg_control = (uint32_t)rx_ctl;
		rmh.msg_controllen = sizeof(rx_ctl);
		mrn = xsys_recvmsg452(u6_rx, &rmh, 0);
		if (mrn >= 0) break;
		xsys_swtch_pri();
	}

	uint32_t cmsg_mask = 0u;
	if (mrn == 24 && x_memeq(rx_pay, ext_msg, 24u)) {
		uint32_t co = 0u;
		while (co + 12u <= rmh.msg_controllen) {
			const struct cmsghdr458 *cm = (const struct cmsghdr458 *)(rx_ctl + co);
			if (cm->cmsg_len < 12u || co + cm->cmsg_len > rmh.msg_controllen) break;
			const uint8_t *cd = rx_ctl + co + 12u;
			if (cm->cmsg_level == 41 /* IPPROTO_IPV6 */) {
				if (cm->cmsg_type == 49 /* IPV6_HOPOPTS */ && cm->cmsg_len >= 20u && x_memeq(cd + 4u, "HB58", 4u))
					cmsg_mask |= 1u;
				if (cm->cmsg_type == 50 /* IPV6_DSTOPTS */ && cm->cmsg_len >= 20u && x_memeq(cd + 4u, "DS58", 4u))
					cmsg_mask |= 2u;
				if (cm->cmsg_type == 47 /* IPV6_HOPLIMIT */ && cm->cmsg_len >= 16u && *(const int32_t *)cd == 45)
					cmsg_mask |= 4u;
				if (cm->cmsg_type == 36 /* IPV6_TCLASS */ && cm->cmsg_len >= 16u && *(const int32_t *)cd == 0x88)
					cmsg_mask |= 8u;
			}
			uint32_t adv = (cm->cmsg_len + 3u) & ~3u;
			if (adv == 0u) break;
			co += adv;
		}
	}

	int wire_chain_ok = 0;
	for (uint32_t rd = 0u; rd < 3u && !wire_chain_ok; rd++) {
		int bn = xsys_read(bpf_fd, g_bpf_buf, sizeof(g_bpf_buf));
		if (bn <= 0) break;
		uint32_t boff = 0u;
		while (boff + 18u <= (uint32_t)bn) {
			uint32_t caplen = get_u32_le458(g_bpf_buf + boff + 8u);
			uint32_t hdrlen = (uint32_t)get_u16_le458(g_bpf_buf + boff + 16u);
			if (hdrlen < 18u || boff + hdrlen + caplen > (uint32_t)bn) break;
			const uint8_t *pkt = g_bpf_buf + boff + hdrlen;
			if (caplen >= 224u && get_u32_le458(pkt) == 156u && get_u32_le458(pkt + 156u) == 30u /* AF_INET6 */) {
				const uint8_t *ip6 = pkt + 160u;
				if ((ip6[0] >> 4) == 6u && ip6[6] == 0u /* IPPROTO_HOPOPTS */ && ip6[7] == 45u &&
				    ip6[40] == 60u /* IPPROTO_DSTOPTS */ && x_memeq(ip6 + 44u, "HB58", 4u) &&
				    ip6[48] == 17u /* IPPROTO_UDP */ && x_memeq(ip6 + 52u, "DS58", 4u)) {
					wire_chain_ok = 1;
					break;
				}
			}
			uint32_t adv = (hdrlen + caplen + 3u) & ~3u;
			if (adv == 0u) break;
			boff += adv;
		}
	}

	/* Also verify per-packet RFC 3542 sendmsg ancillary IPV6_HOPLIMIT (47) = 58 override */
	int per_pkt_hlim_ok = 0;
	{
		struct { struct cmsghdr458 h; int32_t hlim; } tx_cmsg __attribute__((aligned(4)));
		x_zero(&tx_cmsg, sizeof(tx_cmsg));
		tx_cmsg.h.cmsg_len = 16u;
		tx_cmsg.h.cmsg_level = 41 /* IPPROTO_IPV6 */;
		tx_cmsg.h.cmsg_type = 47 /* IPV6_HOPLIMIT */;
		tx_cmsg.hlim = 58;
		tmh.msg_control = (uint32_t)&tx_cmsg;
		tmh.msg_controllen = 16u;
		if (xsys_sendmsg452(u6_tx, &tmh, 0) == 24) {
			for (uint32_t t = 0u; t < 400u; t++) {
				x_zero(rx_pay, sizeof(rx_pay));
				x_zero(rx_ctl, sizeof(rx_ctl));
				x_zero(&rmh, sizeof(rmh));
				rmh.msg_iov = (uint32_t)&riov;
				rmh.msg_iovlen = 1;
				rmh.msg_control = (uint32_t)rx_ctl;
				rmh.msg_controllen = sizeof(rx_ctl);
				int mrn2 = xsys_recvmsg452(u6_rx, &rmh, 0);
				if (mrn2 >= 0) {
					uint32_t co2 = 0u;
					while (mrn2 == 24 && co2 + 12u <= rmh.msg_controllen) {
						const struct cmsghdr458 *cm2 = (const struct cmsghdr458 *)(rx_ctl + co2);
						if (cm2->cmsg_len < 12u || co2 + cm2->cmsg_len > rmh.msg_controllen) break;
						if (cm2->cmsg_level == 41 && cm2->cmsg_type == 47 && cm2->cmsg_len >= 16u &&
						    *(const int32_t *)(rx_ctl + co2 + 12u) == 58) {
							per_pkt_hlim_ok = 1;
						}
						uint32_t adv2 = (cm2->cmsg_len + 3u) & ~3u;
						if (adv2 == 0u) break;
						co2 += adv2;
					}
					break;
				}
				xsys_swtch_pri();
			}
		}
	}

	xsys_close(u6_rx);
	xsys_close(u6_tx);
	xsys_close(bpf_fd);
	if_destroy458(ctl_s, "iptap0");
	xsys_close(ctl_s);
	if (cmsg_mask != 0xfu || !wire_chain_ok || !per_pkt_hlim_ok) return 0xd6;

	/* === 2. Entitled VFS Inode-ID Tracking & Open Across Cross-Directory Rename (fsgetpath 427 + openbyid_np 479) === */
	(void)xsys_unlink453("/tmp/byid_src458/orig458.dat");
	(void)xsys_unlink453("/tmp/byid_dst458/moved458.dat");
	(void)xsys_rmdir454("/tmp/byid_src458");
	(void)xsys_rmdir454("/tmp/byid_dst458");
	if (xsys_mkdir454("/tmp/byid_src458", 0755) != 0 ||
	    xsys_mkdir454("/tmp/byid_dst458", 0755) != 0) {
		return 0xd7;
	}
	int bfd = xsys_open("/tmp/byid_src458/orig458.dat", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (bfd < 0 || xsys_write(bfd, "OPENBYID458_VFS_RENAME_OK!", 26u) != 26) {
		if (bfd >= 0) xsys_close(bfd);
		return 0xd7;
	}
	xsys_close(bfd);

	struct stat64_32_458 bst;
	x_zero(&g_sfs458, sizeof(g_sfs458));
	x_zero(&bst, sizeof(bst));
	if (xsys_statfs64_449("/tmp", &g_sfs458) != 0 ||
	    xsys_fstatat64_446(-2 /* AT_FDCWD */, "/tmp/byid_src458/orig458.dat", &bst, 0) != 0 ||
	    bst.st_ino == 0ull) {
		return 0xd7;
	}
	uint64_t obj_ino = bst.st_ino;

	if (xsys_rename451("/tmp/byid_src458/orig458.dat", "/tmp/byid_dst458/moved458.dat") != 0) return 0xd7;

	char id_path[128], id_data[32];
	x_zero(id_path, sizeof(id_path));
	x_zero(id_data, sizeof(id_data));
	int fp_len = xsys_fsgetpath(id_path, sizeof(id_path), g_sfs458.f_fsid, obj_ino);
	int id_fd = xsys_openbyid458(g_sfs458.f_fsid, &obj_ino, 0 /* O_RDONLY */);
	int id_rn = (id_fd >= 0) ? xsys_read(id_fd, id_data, 26u) : -1;
	if (id_fd >= 0) xsys_close(id_fd);
	(void)xsys_unlink453("/tmp/byid_dst458/moved458.dat");
	(void)xsys_rmdir454("/tmp/byid_src458");
	(void)xsys_rmdir454("/tmp/byid_dst458");
	if (fp_len <= 0 || !x_memeq(id_path, "/tmp/byid_dst458/moved458.dat", 29u) ||
	    id_rn != 26 || !x_memeq(id_data, "OPENBYID458_VFS_RENAME_OK!", 26u)) {
		return 0xd7;
	}

	/* === 3. Mach Port-Set Multiplexing, Right Extraction, Space Names & MACH_NOTIFY_NO_SENDERS (70) === */
	#pragma pack(push, 4)
	struct { struct mig_hdr458 h; uint32_t ndr[2]; uint32_t a1, a2, a3, a4; } mq;
	struct { struct mig_hdr458 h; uint32_t ndr[2]; int32_t rc; uint32_t v1, v2; uint8_t tr[64]; } mp;
	struct {
		struct mig_hdr458 h;
		uint32_t body_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t dealloc, copy, pad1, type;
		uint32_t ndr[2];
		uint32_t cnt;
		uint8_t tr[32];
	} set_rep;
	struct {
		struct mig_hdr458 h;
		uint32_t body_cnt;
		uint32_t p_name, p_pad1;
		uint16_t p_pad2;
		uint8_t p_disp, p_type;
		uint8_t tr[32];
	} ext_rep;
	struct {
		struct mig_hdr458 h;
		uint32_t body_cnt;
		uint32_t p_name, p_pad1;
		uint16_t p_pad2;
		uint8_t p_disp, p_type;
		uint32_t ndr[2];
		uint32_t name, msgid, sync;
	} notif_req;
	struct {
		struct mig_hdr458 h;
		uint32_t body_cnt;
		uint32_t a_addr, a_size;
		uint8_t a_dealloc, a_copy, a_pad1, a_type;
		uint32_t b_addr, b_size;
		uint8_t b_dealloc, b_copy, b_pad1, b_type;
		uint32_t ndr[2];
		uint32_t names_cnt, types_cnt;
		uint8_t tr[32];
	} names_rep;
	#pragma pack(pop)

	uint32_t pset = 0u, mp_a = 0u, mp_b = 0u, ns_port = 0u;
	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3204;
	mq.ndr[1] = 1u; mq.a1 = 3u; /* MACH_PORT_RIGHT_PORT_SET */
	if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 3304) != 0 || mp.rc != 0 || mp.v1 == 0u) return 0xd8;
	pset = mp.v1;

	mq.a1 = 1u; /* MACH_PORT_RIGHT_RECEIVE */
	x_zero(&mp, sizeof(mp));
	if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 3304) != 0 || mp.rc != 0 || mp.v1 == 0u) return 0xd8;
	mp_a = mp.v1;
	x_zero(&mp, sizeof(mp));
	if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 3304) != 0 || mp.rc != 0 || mp.v1 == 0u) return 0xd8;
	mp_b = mp.v1;
	x_zero(&mp, sizeof(mp));
	if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 3304) != 0 || mp.rc != 0 || mp.v1 == 0u) return 0xd8;
	ns_port = mp.v1;

	/* MIG 3226: mach_port_insert_member(mp_a, pset) & (mp_b, pset) */
	x_zero(&mq, sizeof(mq));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3226;
	mq.ndr[1] = 1u; mq.a1 = mp_a; mq.a2 = pset;
	if (mig_rpc458(&mq, 40u, &mp, sizeof(mp), rp, 3326) != 0 || mp.rc != 0) return 0xd8;
	mq.a1 = mp_b;
	if (mig_rpc458(&mq, 40u, &mp, sizeof(mp), rp, 3326) != 0 || mp.rc != 0) return 0xd8;

	/* MIG 3211: mach_port_get_set_status(pset) -> OOL members array */
	x_zero(&mq, sizeof(mq)); x_zero(&set_rep, sizeof(set_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3211;
	mq.ndr[1] = 1u; mq.a1 = pset;
	if (mig_rpc458(&mq, 36u, &set_rep, sizeof(set_rep), rp, 3311) != 0 ||
	    (set_rep.h.bits & 0x80000000u) == 0u || set_rep.cnt != 2u || set_rep.ool_addr == 0u) {
		return 0xd8;
	}
	const uint32_t *mems = (const uint32_t *)set_rep.ool_addr;
	int has_ab = ((mems[0] == mp_a && mems[1] == mp_b) || (mems[0] == mp_b && mems[1] == mp_a));
	uint32_t pset_cnt = set_rep.cnt;
	(void)xsys_vm_deallocate(tk, set_rep.ool_addr, set_rep.ool_size);
	if (!has_ab) return 0xd8;

	/* MIG 3215: mach_port_extract_right(mp_a/mp_b, MAKE_SEND=20), MIG 3207 get_refs, MIG 3222 get_srights */
	x_zero(&mq, sizeof(mq)); x_zero(&ext_rep, sizeof(ext_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3215;
	mq.ndr[1] = 1u; mq.a1 = mp_a; mq.a2 = 20u /* MACH_MSG_TYPE_MAKE_SEND */;
	if (mig_rpc458(&mq, 40u, &ext_rep, sizeof(ext_rep), rp, 3315) != 0 ||
	    (ext_rep.h.bits & 0x80000000u) == 0u || ext_rep.p_name != mp_a) {
		return 0xd9;
	}
	mq.a1 = mp_b;
	x_zero(&ext_rep, sizeof(ext_rep));
	if (mig_rpc458(&mq, 40u, &ext_rep, sizeof(ext_rep), rp, 3315) != 0 ||
	    (ext_rep.h.bits & 0x80000000u) == 0u || ext_rep.p_name != mp_b) {
		return 0xd9;
	}

	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3207;
	mq.ndr[1] = 1u; mq.a1 = mp_a; mq.a2 = 0u /* MACH_PORT_RIGHT_SEND */;
	if (mig_rpc458(&mq, 40u, &mp, sizeof(mp), rp, 3307) != 0 || mp.rc != 0 || mp.v1 != 1u) return 0xd9;

	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3222;
	mq.ndr[1] = 1u; mq.a1 = mp_a;
	if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 3322) != 0 || mp.rc != 0 || mp.v1 != 1u) return 0xd9;

	/* Multiplexed send to mp_b then mp_a -> single port-set receive demux via msgh_local_port */
	struct { struct mig_hdr458 h; uint32_t tag; uint8_t tr[32]; } pm1, pm2, prx1, prx2;
	x_zero(&pm1, sizeof(pm1)); x_zero(&pm2, sizeof(pm2));
	pm1.h.bits = 19u; pm1.h.size = 28u; pm1.h.remote = mp_b; pm1.h.id = 0x458a; pm1.tag = 0xb4580001u;
	pm2.h.bits = 19u; pm2.h.size = 28u; pm2.h.remote = mp_a; pm2.h.id = 0x458b; pm2.tag = 0xa4580002u;
	x_zero(&prx1, sizeof(prx1)); x_zero(&prx2, sizeof(prx2));
	if (xsys_mach_msg(&pm1, 1u, 28u, 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&pm2, 1u, 28u, 0u, 0u, 0u) != 0 ||
	    xsys_mach_msg(&prx1, 0x102u, 0u, sizeof(prx1), pset, 1000u) != 0 ||
	    xsys_mach_msg(&prx2, 0x102u, 0u, sizeof(prx2), pset, 1000u) != 0 ||
	    prx1.h.local != mp_b || prx1.h.id != 0x458a || prx1.tag != 0xb4580001u ||
	    prx2.h.local != mp_a || prx2.h.id != 0x458b || prx2.tag != 0xa4580002u) {
		return 0xd9;
	}

	/* MIG 3227 extract_member(mp_b, pset) + MIG 3212 move_member(mp_a, 0) */
	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3227;
	mq.ndr[1] = 1u; mq.a1 = mp_b; mq.a2 = pset;
	if (mig_rpc458(&mq, 40u, &mp, sizeof(mp), rp, 3327) != 0 || mp.rc != 0) return 0xda;

	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3212;
	mq.ndr[1] = 1u; mq.a1 = mp_a; mq.a2 = 0u /* MACH_PORT_NULL = remove from pset */;
	if (mig_rpc458(&mq, 40u, &mp, sizeof(mp), rp, 3312) != 0 || mp.rc != 0) return 0xda;

	/* MIG 3210 set_mscount(mp_a, 1) + MIG 3213 MACH_NOTIFY_NO_SENDERS (70) -> drop send right */
	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3210;
	mq.ndr[1] = 1u; mq.a1 = mp_a; mq.a2 = 1u;
	if (mig_rpc458(&mq, 40u, &mp, sizeof(mp), rp, 3310) != 0 || mp.rc != 0) return 0xda;

	x_zero(&notif_req, sizeof(notif_req)); x_zero(&ext_rep, sizeof(ext_rep));
	notif_req.h.bits = 0x80000000u | 19u | (21u << 8); notif_req.h.size = 60u;
	notif_req.h.remote = tk; notif_req.h.local = rp; notif_req.h.id = 3213;
	notif_req.body_cnt = 1u; notif_req.p_name = ns_port; notif_req.p_disp = 21u /* MAKE_SEND_ONCE */; notif_req.p_type = 0u;
	notif_req.ndr[1] = 1u; notif_req.name = mp_a; notif_req.msgid = 70 /* MACH_NOTIFY_NO_SENDERS */; notif_req.sync = 1u;
	if (mig_rpc458(&notif_req, 60u, &ext_rep, sizeof(ext_rep), rp, 3313) != 0 ||
	    (ext_rep.h.bits & 0x80000000u) == 0u) {
		return 0xda;
	}

	if (xsys_mach_port_dealloc(tk, mp_a) != 0) return 0xda;
	struct { struct mig_hdr458 h; uint32_t ndr[2]; uint32_t not_count; uint8_t tr[32]; } ns_rx;
	x_zero(&ns_rx, sizeof(ns_rx));
	if (xsys_mach_msg(&ns_rx, 0x102u, 0u, sizeof(ns_rx), ns_port, 2000u) != 0 ||
	    ns_rx.h.id != 70 || ns_rx.not_count < 1u) {
		return 0xda;
	}

	/* MIG 3200: mach_port_names -> 2 OOL arrays (names & types), locate pset (MACH_PORT_TYPE_PORT_SET=0x00080000) */
	struct mig_hdr458 nm_q;
	x_zero(&nm_q, sizeof(nm_q)); x_zero(&names_rep, sizeof(names_rep));
	nm_q.bits = 19u | (21u << 8); nm_q.size = 24u; nm_q.remote = tk; nm_q.local = rp; nm_q.id = 3200;
	if (mig_rpc458(&nm_q, 24u, &names_rep, sizeof(names_rep), rp, 3300) != 0 ||
	    (names_rep.h.bits & 0x80000000u) == 0u || names_rep.body_cnt != 2u ||
	    names_rep.names_cnt < 4u || names_rep.names_cnt != names_rep.types_cnt) {
		return 0xda;
	}
	int saw_pset_type = 0;
	const uint32_t *narr = (const uint32_t *)names_rep.a_addr;
	const uint32_t *tarr = (const uint32_t *)names_rep.b_addr;
	for (uint32_t i = 0u; i < names_rep.names_cnt; i++) {
		if (narr[i] == pset && (tarr[i] & 0x00080000u) != 0u) saw_pset_type = 1;
	}
	(void)xsys_vm_deallocate(tk, names_rep.a_addr, names_rep.a_size);
	(void)xsys_vm_deallocate(tk, names_rep.b_addr, names_rep.b_size);
	if (!saw_pset_type) return 0xda;

	uint32_t to_destroy[4] = { pset, mp_a, mp_b, ns_port };
	for (uint32_t i = 0u; i < 4u; i++) {
		x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
		mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 3205;
		mq.ndr[1] = 1u; mq.a1 = to_destroy[i];
		if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 3305) != 0 || mp.rc != 0) return 0xda;
	}

	/* === 4. Mach VM OOL Write (4806), Inherit (4803), Protect (4802), Msync (4809), Page-Query (4814),
	 *        Region-Recurse (4815) & OOL CoW Read (4804) === */
	uint32_t vm_va = 0u, src_va = 0u;
	if (xsys_vm_allocate(tk, &vm_va, 8192u) != 0 || vm_va == 0u ||
	    xsys_vm_allocate(tk, &src_va, 4096u) != 0 || src_va == 0u) {
		return 0xdb;
	}
	volatile uint32_t *srcp = (volatile uint32_t *)src_va;
	for (uint32_t i = 0u; i < 1024u; i++) srcp[i] = 0x45800000u ^ (i * 0x01000193u);

	#pragma pack(push, 4)
	struct {
		struct mig_hdr458 h;
		uint32_t body_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t dealloc, copy, pad1, type;
		uint32_t ndr[2];
		uint32_t address, data_cnt;
	} vmw_q;
	struct {
		struct mig_hdr458 h;
		uint32_t ndr[2];
		int32_t rc;
		uint32_t address, size, depth, cnt;
		int32_t info[19];
		uint8_t tr[32];
	} vmr_rep;
	#pragma pack(pop)

	x_zero(&vmw_q, sizeof(vmw_q)); x_zero(&mp, sizeof(mp));
	vmw_q.h.bits = 0x80000000u | 19u | (21u << 8); vmw_q.h.size = 56u;
	vmw_q.h.remote = tk; vmw_q.h.local = rp; vmw_q.h.id = 4806; /* mach_vm_write */
	vmw_q.body_cnt = 1u; vmw_q.ool_addr = src_va; vmw_q.ool_size = 4096u;
	vmw_q.dealloc = 0u; vmw_q.copy = 1u /* VIRTUAL_COPY */; vmw_q.type = 1u /* OOL_DESCRIPTOR */;
	vmw_q.ndr[1] = 1u; vmw_q.address = vm_va; vmw_q.data_cnt = 4096u;
	if (mig_rpc458(&vmw_q, 56u, &mp, sizeof(mp), rp, 4906) != 0 || mp.rc != 0) return 0xdb;

	/* MIG 4803 mach_vm_inherit (VM_INHERIT_NONE=2), MIG 4802 mach_vm_protect (VM_PROT_READ=1), MIG 4809 mach_vm_msync */
	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 44u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 4803;
	mq.ndr[1] = 1u; mq.a1 = vm_va; mq.a2 = 8192u; mq.a3 = 2u /* VM_INHERIT_NONE */;
	if (mig_rpc458(&mq, 44u, &mp, sizeof(mp), rp, 4903) != 0 || mp.rc != 0) return 0xdb;

	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 48u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 4802;
	mq.ndr[1] = 1u; mq.a1 = vm_va; mq.a2 = 8192u; mq.a3 = 0u /* set_maximum=FALSE */; mq.a4 = 1u /* VM_PROT_READ */;
	if (mig_rpc458(&mq, 48u, &mp, sizeof(mp), rp, 4902) != 0 || mp.rc != 0) return 0xdb;

	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 44u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 4809;
	mq.ndr[1] = 1u; mq.a1 = vm_va; mq.a2 = 8192u; mq.a3 = 1u /* VM_SYNC_ASYNCHRONOUS */;
	if (mig_rpc458(&mq, 44u, &mp, sizeof(mp), rp, 4909) != 0 || mp.rc != 0) return 0xdb;

	/* MIG 4814 mach_vm_page_query & MIG 4815 mach_vm_region_recurse */
	x_zero(&mq, sizeof(mq)); x_zero(&mp, sizeof(mp));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 36u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 4814;
	mq.ndr[1] = 1u; mq.a1 = vm_va;
	if (mig_rpc458(&mq, 36u, &mp, sizeof(mp), rp, 4914) != 0 || mp.rc != 0 ||
	    (mp.v1 & 1u /* VM_PAGE_QUERY_PAGE_PRESENT */) == 0u) {
		return 0xdc;
	}

	x_zero(&mq, sizeof(mq)); x_zero(&vmr_rep, sizeof(vmr_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 44u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 4815;
	mq.ndr[1] = 1u; mq.a1 = vm_va; mq.a2 = 16u /* nesting_depth */; mq.a3 = 19u /* VM_REGION_SUBMAP_INFO_COUNT_64 */;
	if (mig_rpc458(&mq, 44u, &vmr_rep, sizeof(vmr_rep), rp, 4915) != 0 || vmr_rep.rc != 0 ||
	    vmr_rep.address != vm_va || vmr_rep.size < 8192u ||
	    vmr_rep.info[0] != 1 /* VM_PROT_READ */ || vmr_rep.info[2] != 2 /* VM_INHERIT_NONE */) {
		return 0xdc;
	}

	/* MIG 4804 mach_vm_read -> OOL CoW snapshot of 4,096 B */
	x_zero(&mq, sizeof(mq)); x_zero(&set_rep, sizeof(set_rep));
	mq.h.bits = 19u | (21u << 8); mq.h.size = 40u; mq.h.remote = tk; mq.h.local = rp; mq.h.id = 4804;
	mq.ndr[1] = 1u; mq.a1 = vm_va; mq.a2 = 4096u;
	if (mig_rpc458(&mq, 40u, &set_rep, sizeof(set_rep), rp, 4904) != 0 ||
	    (set_rep.h.bits & 0x80000000u) == 0u || set_rep.cnt != 4096u ||
	    set_rep.ool_addr == 0u || set_rep.ool_addr == vm_va) {
		return 0xdc;
	}
	int rd_match = 1;
	const uint32_t *rdp = (const uint32_t *)set_rep.ool_addr;
	for (uint32_t i = 0u; i < 1024u; i++) {
		if (rdp[i] != (0x45800000u ^ (i * 0x01000193u))) { rd_match = 0; break; }
	}
	(void)xsys_vm_deallocate(tk, set_rep.ool_addr, set_rep.ool_size);
	(void)xsys_vm_deallocate(tk, src_va, 4096u);
	(void)xsys_vm_deallocate(tk, vm_va, 8192u);
	if (!rd_match) return 0xdc;

	/* === 5. 4-Core GCD Workqueue + dlclose + ST7789 Amber-Gold Band 156..178 (0xfd20) + XPC1 "IP458" === */
	uint32_t base_imgs = xsys_dyld_image_count();
	uint32_t dlh = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (dlh == 0u || xsys_dyld_image_count() != base_imgs + 1u) return 0xdd;
	uint32_t pfn = xsys_dlsym(dlh, "plug_xpc_eval");
	if (pfn == 0u) return 0xdd;
	g_plug_fn = pfn;
	g_plug_xor = 0u;
	g_done_mask = 0u;

	if (xsys_dispatch_wq_init() != 0) return 0xdd;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f((uint32_t)&wq_worker458, s, 1u) != 0) return 0xdd;
	}
	for (uint32_t spin = 0u; spin < 4000000u; spin++) {
		if (g_done_mask == 0xfu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0xfu || g_plug_xor == 0u) return 0xdd;
	g_plug_fn = 0u;
	if (xsys_dlclose(dlh) != 0 || xsys_dyld_image_count() != base_imgs) return 0xdd;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(156u, 178u, 0xfd20u /* Amber-Gold */, &fb_hash) != 0 || fb_hash == 0u) return 0xde;

	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xdf;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4580beefu, 0u, &gport) != 0 || gport == 0u) return 0xdf;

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
		uint8_t dealloc, copy, pad1, type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t dealloc, copy, pad1, type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint8_t tr[64];
	} ack_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4581;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xe0;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 5000u) != 0) return 0xe0;
	if (req_msg.id != 0x4582 || (req_msg.bits & 0x80000000u) == 0u ||
	    req_msg.desc_cnt != 1u || req_msg.magic != 0x58504331u ||
	    req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xe0;

	const void *req_blob = (const void *)req_msg.ool_addr;
	uint32_t vt = 0u, op_len = 0u;
	const void *op_ptr = 0;
	uint64_t sup_u64 = 0ull;
	if (xsys_bplist_get(req_blob, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	    vt != 2u || op_len != 10u || !x_memeq(op_ptr, "icmp6_pset", 10u) ||
	    xsys_bplist_get(req_blob, req_msg.bplist_len, "sup_pid", &vt, &sup_u64, 0, 0) != 0 ||
	    vt != 1u || (uint32_t)sup_u64 != req_msg.sup_pid) {
		xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);
		return 0xe0;
	}
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t rep_va = 0u;
	if (xsys_vm_allocate(tk, &rep_va, 4096u) != 0 || rep_va == 0u) return 0xe1;
	struct xcf_kv458 rep_kvs[5] = {
		{ "cmsg_mask",   1u, (uint64_t)cmsg_mask, 0,       0u },
		{ "openbyid_rn", 1u, (uint64_t)id_rn,     0,       0u },
		{ "pset_cnt",    1u, (uint64_t)pset_cnt,  0,       0u },
		{ "status",      2u, 0ull,                "IP458", 5u },
		{ "wq_xor",      1u, (uint64_t)g_plug_xor, 0,      0u },
	};
	int rep_bplen = xsys_bplist_encode_dict((void *)rep_va, 4096u, rep_kvs, 5u);
	if (rep_bplen <= 32) return 0xe1;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = req_msg.remote;
	rep_msg.id = 0x4583;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = rep_va;
	rep_msg.ool_size = 4096u;
	rep_msg.dealloc = 1u;
	rep_msg.copy = 1u;
	rep_msg.type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)rep_bplen;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe1;

	x_zero(&ack_msg, sizeof(ack_msg));
	if (xsys_mach_msg(&ack_msg, 0x102u, 0u, sizeof(ack_msg), gport, 5000u) != 0 || ack_msg.id != 0x4584) return 0xe1;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4580beefu, 0u) != 0) return 0xe1;
	xsys_mach_port_dealloc(tk, bs_port);
	xsys_mach_port_dealloc(tk, rp);
	return 0x87;
}
