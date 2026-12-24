typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;

void *memcpy(void *dst, const void *src, unsigned long n) {
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	while (n--) *d++ = *s++;
	return dst;
}

void *memset(void *dst, int c, unsigned long n) {
	unsigned char *d = (unsigned char *)dst;
	while (n--) *d++ = (unsigned char)c;
	return dst;
}

struct xcf_kv448 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

struct sockaddr_in448 {
	uint8_t sin_len;
	uint8_t sin_family;
	uint16_t sin_port;
	uint32_t sin_addr;
	uint8_t sin_zero[8];
};

#pragma pack(push, 4)
struct stat64_32_448 {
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
extern uint32_t xsys_mmap_shared_rw(int fd, uint32_t len);
extern int xsys_munmap(uint32_t va, uint32_t len);
extern int xsys_bplist_encode_dict(void *dst, uint32_t cap, const void *items_raw, uint32_t count);
extern int xsys_bplist_get(const void *blob, uint32_t blob_len, const char *want_key, uint32_t *out_vtype, uint64_t *out_u64, const void **out_ptr, uint32_t *out_len);
extern int xui_render_and_hash(uint16_t y0, uint16_t y1, uint16_t rgb565, uint32_t *out_hash);

extern int xsys_ioctl442(int fd, uint32_t cmd, void *arg);
extern int xsys_socket442(int dom, int type, int proto);
extern int xsys_connect443(int s, const void *addr, uint32_t alen);
extern int xsys_openat446(int dfd, const char *path, int flags, int mode);
extern int xsys_fstatat64_446(int dfd, const char *path, void *ub, int flag);
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);

extern int xsys_msync448(uint32_t addr, uint32_t len, int flags);
extern int xsys_mprotect448(uint32_t addr, uint32_t len, int prot);
extern int xsys_madvise448(uint32_t addr, uint32_t len, int behav);
extern int xsys_mincore448(uint32_t addr, uint32_t len, void *vec);
extern int xsys_mlock448(uint32_t addr, uint32_t len);
extern int xsys_munlock448(uint32_t addr, uint32_t len);
extern int xsys_minherit448(uint32_t addr, uint32_t len, int inherit);
extern int xsys_chflags448(const char *path, uint32_t flags);
extern int xsys_fchflags448(int fd, uint32_t flags);
extern int xsys_pathconf448(const char *path, int name);
extern int xsys_fpathconf448(int fd, int name);
extern int xsys_renameatx_np448(int fdfd, const char *from, int tdfd, const char *to, uint32_t flags);
extern int xsys_getpeername448(int s, void *addr, uint32_t *alen);
extern int xsys_shutdown448(int s, int how);
extern int xsys_recv448(int s, void *buf, uint32_t len, int flags);
extern int xsys_geteuid448(void);
extern int xsys_getegid448(void);
extern int xsys_getgroups448(uint32_t gidsetsize, uint32_t *gidset);

static volatile uint32_t g_ctor448 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

__attribute__((constructor))
static void vmswap448_ctor(void) {
	g_ctor448 = xsys_step_order(2u);
}

static int x_streq(const char *a, const char *b) {
	if (!a || !b) return 0;
	while (*a && *b) { if (*a++ != *b++) return 0; }
	return *a == *b;
}

static int x_memeq(const void *a, const void *b, uint32_t n) {
	const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
	for (uint32_t i = 0u; i < n; i++) if (pa[i] != pb[i]) return 0;
	return 1;
}

static void x_zero(void *p, uint32_t n) {
	uint8_t *b = (uint8_t *)p;
	for (uint32_t i = 0u; i < n; i++) b[i] = 0u;
}

static uint16_t x_htons(uint16_t v) {
	return (uint16_t)((v << 8) | (v >> 8));
}

static uint32_t x_htonl(uint32_t v) {
	return ((v & 0xffu) << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | ((v >> 24) & 0xffu);
}

static uint32_t call_plug2_arm(uint32_t fn, uint32_t a0, uint32_t a1) {
	register uint32_t r0 __asm__("r0") = a0;
	register uint32_t r1 __asm__("r1") = a1;
	register uint32_t r3 __asm__("r3") = fn;
	__asm__ volatile(
		"mov lr, pc\n\t"
		"mov pc, r3\n\t"
		: "+r"(r0), "+r"(r1), "+r"(r3)
		:
		: "r2", "r12", "lr", "memory", "cc"
	);
	return r0;
}

static void wq_vmswap_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4480u + slot, 0xee80u ^ (slot << 4));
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

int main(int argc, char **argv) {
	if (g_ctor448 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--vm-swap-448")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (h == 0u || xsys_dyld_image_count() != 4u) return 0xd3;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (g_plug_fn == 0u || xsys_dispatch_wq_init() != 0) return 0xd3;

	/* 1. Guarded Mach Bootstrap Registration & XPC1 Request Handshake */
	uint32_t bs_port = 0u, gport = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd4;
	if (xsys_mach_port_construct_guarded(tk, 0x31u, 8u, 0x4480beefu, 0u, &gport) != 0 || gport == 0u) return 0xd4;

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
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt;
		uint32_t ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4481;
	reg_msg.desc_cnt = 1u;
	reg_msg.sp_name = gport;
	reg_msg.sp_disp = 20u;
	reg_msg.sp_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd4;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd5;
	if (req_msg.id != 0x4482 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	 req_msg.magic != 0x58504331u || req_msg.ool_addr < 0x4000u || req_msg.ool_size != 4096u) {
		return 0xd5;
	}
	uint32_t reply_port = req_msg.remote;
	const void *op_ptr = 0, *tk_ptr = 0;
	uint32_t op_len = 0u, tk_len = 0u, vt = 0u;
	uint64_t tcp_port_u64 = 0ull;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, 0, &op_ptr, &op_len) != 0 ||
	 vt != 2u || op_len != 7u || !x_memeq(op_ptr, "vm_swap", 7u) ||
	 xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "token", &vt, 0, &tk_ptr, &tk_len) != 0 ||
	 vt != 3u || tk_len != 9u || !x_memeq(tk_ptr, "VMSWAP448", 9u) ||
	 xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "tcp_port", &vt, &tcp_port_u64, 0, 0) != 0 ||
	 vt != 1u || tcp_port_u64 == 0ull) {
		return 0xd5;
	}
	uint16_t tcp_port = (uint16_t)tcp_port_u64;
	xsys_vm_deallocate(tk, req_msg.ool_addr, 4096u);

	uint32_t gids[16];
	x_zero(gids, sizeof(gids));
	if (xsys_geteuid448() != 0 || xsys_getegid448() != 0 || xsys_getgroups448(16u, gids) < 1) {
		return 0xd6;
	}

	/* 2. Writable MAP_SHARED File Mapping + UBC Dirty-Page Writeback (msync 65 -> mockfs_pageout) + mincore/mlock/munlock/madvise/mprotect */
	(void)xsys_unlinkat446(-2, "/tmp/msync448.dat", 0);
	int mfd = xsys_open("/tmp/msync448.dat", 0x0602u /* O_RDWR|O_CREAT|O_TRUNC */, 0644u);
	if (mfd < 0) return 0xd7;
	uint8_t zchunk[256];
	x_zero(zchunk, sizeof(zchunk));
	memcpy(zchunk, "MMAP448_INIT_000", 16u);
	for (uint32_t k = 0u; k < 16u; k++) {
		if (xsys_write(mfd, zchunk, 256u) != 256) { xsys_close(mfd); return 0xd7; }
		if (k == 0u) x_zero(zchunk, 16u);
	}
	uint32_t mva = xsys_mmap_shared_rw(mfd, 4096u);
	if (mva == 0xffffffffu || mva < 0x4000u) { xsys_close(mfd); return 0xd7; }
	if (!x_memeq((const void *)mva, "MMAP448_INIT_000", 16u)) {
		xsys_munmap(mva, 4096u); xsys_close(mfd); return 0xd7;
	}

	const char *wb_msg = "MSYNC448_PAGEOUT_PERSIST_OK!"; /* 28 B */
	memcpy((void *)mva, wb_msg, 28u);
	uint8_t mcore = 0u;
	if (xsys_mincore448(mva, 4096u, &mcore) != 0 || (mcore & 0x1u /* MINCORE_INCORE */) == 0u ||
	 xsys_mlock448(mva, 4096u) != 0 ||
	 xsys_madvise448(mva, 4096u, 3 /* MADV_WILLNEED */) != 0 ||
	 xsys_munlock448(mva, 4096u) != 0 ||
	 xsys_msync448(mva, 4096u, 0x0010 /* MS_SYNC */) != 0 ||
	 xsys_munmap(mva, 4096u) != 0) {
		xsys_close(mfd);
		return 0xd8;
	}
	xsys_close(mfd);

	int rfd = xsys_open("/tmp/msync448.dat", 0u /* O_RDONLY */, 0u);
	char rback[32];
	x_zero(rback, sizeof(rback));
	int rbn = (rfd >= 0) ? xsys_read(rfd, rback, 28u) : -1;
	if (rfd >= 0) xsys_close(rfd);
	(void)xsys_unlinkat446(-2, "/tmp/msync448.dat", 0);
	if (rbn != 28 || !x_memeq(rback, wb_msg, 28u)) return 0xd8;

	uint32_t ava = 0u;
	if (xsys_vm_allocate(tk, &ava, 4096u) != 0 || ava < 0x4000u) return 0xd9;
	((volatile uint32_t *)ava)[0] = 0x448cafe0u;
	uint8_t acore = 0u;
	int avm_ok = (xsys_mincore448(ava, 4096u, &acore) == 0 && (acore & 0x1u) != 0u &&
	 xsys_mprotect448(ava, 4096u, 1 /* PROT_READ */) == 0 &&
	 ((volatile uint32_t *)ava)[0] == 0x448cafe0u &&
	 xsys_mprotect448(ava, 4096u, 3 /* PROT_READ|PROT_WRITE */) == 0 &&
	 xsys_minherit448(ava, 4096u, 1 /* VM_INHERIT_COPY */) == 0 &&
	 xsys_madvise448(ava, 4096u, 5 /* MADV_FREE */) == 0);
	xsys_vm_deallocate(tk, ava, 4096u);
	if (!avm_ok) return 0xd9;

	/* 3. Atomic Two-Way File Swap & Exclusive Rename (renameatx_np 488) + BSD chflags/fchflags (34/35 UF_IMMUTABLE) + pathconf/fpathconf (191/192) */
	(void)xsys_chflags448("/tmp/sw448/alpha.dat", 0u);
	(void)xsys_chflags448("/tmp/sw448/beta.dat", 0u);
	(void)xsys_unlinkat446(-2, "/tmp/sw448/alpha.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/sw448/beta.dat", 0);
	(void)xsys_unlinkat446(-2, "/tmp/sw448", 0x0080);

	if (xsys_mkdirat446(-2, "/tmp/sw448", 0755) != 0) return 0xda;
	int dfd = xsys_open("/tmp/sw448", 0u, 0u);
	if (dfd < 0) return 0xda;

	int afd = xsys_openat446(dfd, "alpha.dat", 0x0602, 0644);
	int bfd = xsys_openat446(dfd, "beta.dat", 0x0602, 0644);
	if (afd < 0 || bfd < 0 ||
	 xsys_write(afd, "ALPHA448_ONE", 12u) != 12 ||
	 xsys_write(bfd, "BETA448_TWO_LONG", 16u) != 16) {
		if (afd >= 0) xsys_close(afd);
		if (bfd >= 0) xsys_close(bfd);
		xsys_close(dfd);
		return 0xda;
	}
	xsys_close(afd);
	xsys_close(bfd);

	if (xsys_pathconf448("/tmp/sw448/alpha.dat", 1 /* _PC_LINK_MAX */) != 32 ||
	 xsys_fpathconf448(dfd, 4 /* _PC_NAME_MAX */) != 63 ||
	 xsys_fpathconf448(dfd, 5 /* _PC_PATH_MAX */) != 1024) {
		xsys_close(dfd);
		return 0xda;
	}

	struct stat64_32_448 sta0, stb0, sta1, stb1;
	x_zero(&sta0, sizeof(sta0)); x_zero(&stb0, sizeof(stb0));
	if (xsys_fstatat64_446(dfd, "alpha.dat", &sta0, 0) != 0 ||
	 xsys_fstatat64_446(dfd, "beta.dat", &stb0, 0) != 0 ||
	 sta0.st_ino == stb0.st_ino || sta0.st_size != 12ll || stb0.st_size != 16ll) {
		xsys_close(dfd);
		return 0xdb;
	}

	/* RENAME_EXCL (0x4) on existing target must fail -EEXIST (-17); RENAME_SWAP (0x2) must atomically exchange inodes & contents! */
	if (xsys_renameatx_np448(dfd, "alpha.dat", dfd, "beta.dat", 0x4u /* RENAME_EXCL */) != -17 /* -EEXIST */ ||
	 xsys_renameatx_np448(dfd, "alpha.dat", dfd, "beta.dat", 0x2u /* RENAME_SWAP */) != 0) {
		xsys_close(dfd);
		return 0xdb;
	}
	x_zero(&sta1, sizeof(sta1)); x_zero(&stb1, sizeof(stb1));
	char sbuf_a[20], sbuf_b[20];
	x_zero(sbuf_a, sizeof(sbuf_a)); x_zero(sbuf_b, sizeof(sbuf_b));
	afd = xsys_openat446(dfd, "alpha.dat", 0, 0);
	bfd = xsys_openat446(dfd, "beta.dat", 0, 0);
	int swap_ok = (afd >= 0 && bfd >= 0 &&
	 xsys_fstatat64_446(dfd, "alpha.dat", &sta1, 0) == 0 &&
	 xsys_fstatat64_446(dfd, "beta.dat", &stb1, 0) == 0 &&
	 sta1.st_ino == stb0.st_ino && stb1.st_ino == sta0.st_ino &&
	 sta1.st_size == 16ll && stb1.st_size == 12ll &&
	 xsys_read(afd, sbuf_a, 16u) == 16 && x_memeq(sbuf_a, "BETA448_TWO_LONG", 16u) &&
	 xsys_read(bfd, sbuf_b, 12u) == 12 && x_memeq(sbuf_b, "ALPHA448_ONE", 12u));
	if (afd >= 0) xsys_close(afd);
	if (bfd >= 0) xsys_close(bfd);
	if (!swap_ok) { xsys_close(dfd); return 0xdb; }

	/* UF_IMMUTABLE | UF_NODUMP | UF_HIDDEN (0x8003) enforcement via chflags (34) & clearance via fchflags (35) */
	if (xsys_chflags448("/tmp/sw448/alpha.dat", 0x8003u) != 0 ||
	 xsys_fstatat64_446(dfd, "alpha.dat", &sta1, 0) != 0 || sta1.st_flags != 0x8003u ||
	 xsys_openat446(dfd, "alpha.dat", 1 /* O_WRONLY */, 0) >= 0 ||
	 xsys_unlinkat446(dfd, "alpha.dat", 0) >= 0 ||
	 xsys_renameatx_np448(dfd, "alpha.dat", dfd, "beta.dat", 0x2u) >= 0) {
		(void)xsys_chflags448("/tmp/sw448/alpha.dat", 0u);
		xsys_close(dfd);
		return 0xdc;
	}
	int ifd = xsys_openat446(dfd, "alpha.dat", 0 /* O_RDONLY */, 0);
	if (ifd < 0 || xsys_fchflags448(ifd, 0u) != 0) {
		if (ifd >= 0) xsys_close(ifd);
		xsys_close(dfd);
		return 0xdc;
	}
	xsys_close(ifd);
	if (xsys_fstatat64_446(dfd, "alpha.dat", &sta1, 0) != 0 || sta1.st_flags != 0u ||
	 xsys_unlinkat446(dfd, "alpha.dat", 0) != 0 ||
	 xsys_unlinkat446(dfd, "beta.dat", 0) != 0) {
		xsys_close(dfd);
		return 0xdc;
	}
	xsys_close(dfd);
	if (xsys_unlinkat446(-2, "/tmp/sw448", 0x0080) != 0) return 0xdc;

	/* 4. Full-Duplex TCP Half-Close (shutdown 134 SHUT_WR), getpeername (31), & Urgent Out-of-Band Byte (MSG_OOB + SIOCATMARK) */
	int tfd = xsys_socket442(2 /* AF_INET */, 1 /* SOCK_STREAM */, 6 /* IPPROTO_TCP */);
	if (tfd < 0) return 0xdd;
	struct sockaddr_in448 tsin, psin;
	x_zero(&tsin, sizeof(tsin)); x_zero(&psin, sizeof(psin));
	tsin.sin_len = 16u;
	tsin.sin_family = 2u;
	tsin.sin_port = x_htons(tcp_port);
	tsin.sin_addr = x_htonl(0x7f000001u);
	uint32_t pslen = sizeof(psin);
	if (xsys_connect443(tfd, &tsin, 16u) != 0 ||
	 xsys_getpeername448(tfd, &psin, &pslen) != 0 ||
	 pslen != 16u || psin.sin_family != 2u || psin.sin_port != tsin.sin_port || psin.sin_addr != tsin.sin_addr) {
		xsys_close(tfd);
		return 0xdd;
	}
	if (xsys_write(tfd, "HALFCLOSE448_TX!", 16u) != 16 ||
	 xsys_shutdown448(tfd, 1 /* SHUT_WR */) != 0) {
		xsys_close(tfd);
		return 0xde;
	}

	int32_t atmark = 0, saw_mark = 0;
	char oob_ch = 0;
	for (uint32_t sp = 0u; sp < 80000u; sp++) {
		if (xsys_ioctl442(tfd, 0x40047307u /* SIOCATMARK */, &atmark) == 0 && atmark == 1) saw_mark = 1;
		if (saw_mark && xsys_recv448(tfd, &oob_ch, 1u, 0x1 /* MSG_OOB */) == 1) break;
		xsys_swtch_pri();
	}
	atmark = saw_mark;
	char post_oob[20];
	x_zero(post_oob, sizeof(post_oob));
	int got_post = 0;
	while (got_post < 16) {
		int rn = xsys_read(tfd, post_oob + got_post, 16u - (uint32_t)got_post);
		if (rn <= 0) break;
		got_post += rn;
	}
	char eof_ch = 0;
	int rev_eof = xsys_read(tfd, &eof_ch, 1u);
	xsys_close(tfd);
	if (atmark != 1 || oob_ch != 'U' || got_post != 16 || !x_memeq(post_oob, "AFTER_OOB_448_OK", 16u) || rev_eof != 0) {
		return 0xdf;
	}

	/* 5. 4-Core GCD Workqueue + dlclose + ST7789 Rose-Magenta Band 212..236 (0xf813) + XPC1 CoW OOL bplist00 */
	uint32_t wfn = (uint32_t)&wq_vmswap_worker;
	for (uint32_t s = 0u; s < 4u; s++) {
		if (xsys_dispatch_async_f(wfn, s, (s & 1u)) != 0) return 0xe3;
	}
	for (uint32_t sp = 0u; sp < 400000u; sp++) {
		if (g_done_mask == 0x0fu && xsys_wq_done_count() >= 4u) break;
		xsys_swtch_pri();
	}
	if (g_done_mask != 0x0fu) return 0xe3;

	g_plug_fn = 0u;
	if (xsys_dlclose(h) != 0 || xsys_dyld_image_count() != 3u) return 0xe3;

	uint32_t fb_hash = 0u;
	if (xui_render_and_hash(212u, 236u, 0xf813u /* Rose-Magenta */, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe5;
	struct xcf_kv448 kvs[5] = {
		{ "status", 2u, 0ull, "VS448", 5u },
		{ "wq_xor", 1u, (uint64_t)g_plug_xor, 0, 0u },
		{ "msync_len", 1u, (uint64_t)(uint32_t)rbn, 0, 0u },
		{ "swap_ok", 1u, (uint64_t)(uint32_t)swap_ok, 0, 0u },
		{ "oob_byte", 1u, (uint64_t)(uint8_t)oob_ch, 0, 0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe5;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4483;
	rep_msg.desc_cnt = 1u;
	rep_msg.ool_addr = ool_va;
	rep_msg.ool_size = 4096u;
	rep_msg.ool_dealloc = 1u;
	rep_msg.ool_copy = 1u;
	rep_msg.ool_type = 1u;
	rep_msg.magic = 0x58504331u;
	rep_msg.bplist_len = (uint32_t)bp_len;
	rep_msg.fb_hash = fb_hash;
	if (xsys_mach_msg(&rep_msg, 1u, sizeof(rep_msg), 0u, 0u, 0u) != 0) return 0xe5;

	struct { uint32_t bits, size, remote, local, voucher; int32_t id; uint8_t tr[32]; } ack;
	x_zero(&ack, sizeof(ack));
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4484) return 0xe5;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4480beefu, 0u) != 0) return 0xe5;
	xsys_mach_port_dealloc(tk, rport);
	return 0x7d;
}
