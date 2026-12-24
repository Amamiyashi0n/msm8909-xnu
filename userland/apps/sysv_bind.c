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

struct xcf_kv449 {
	const char *key;
	uint32_t vtype;
	uint64_t u64_val;
	const void *ptr_val;
	uint32_t ptr_len;
};

#pragma pack(push, 4)
struct user32_siginfo449 {
	int32_t si_signo;
	int32_t si_errno;
	int32_t si_code;
	int32_t si_pid;
	uint32_t si_uid;
	int32_t si_status;
	uint32_t si_addr;
	uint32_t si_value;
	int32_t si_band;
	uint32_t __pad[7];
};

struct __user32_sigaction449 {
	uint32_t sa_handler;
	uint32_t sa_tramp;
	uint32_t sa_mask;
	int32_t sa_flags;
};

struct user32_sigaltstack449 {
	uint32_t ss_sp;
	uint32_t ss_size;
	int32_t ss_flags;
};

struct ipc_perm449 {
	uint32_t uid, gid, cuid, cgid;
	uint16_t mode, _seq;
	int32_t _key;
};

struct user32_shmid_ds449 {
	struct ipc_perm449 shm_perm;
	uint32_t shm_segsz;
	int32_t shm_lpid;
	int32_t shm_cpid;
	int16_t shm_nattch;
	uint16_t _pad0;
	uint32_t shm_atime, shm_dtime, shm_ctime;
	uint32_t shm_internal;
	uint32_t _guard[4];
};

struct sembuf449 {
	uint16_t sem_num;
	int16_t sem_op;
	int16_t sem_flg;
};

struct user32_msqid_ds449 {
	struct ipc_perm449 msg_perm;
	int32_t msg_first, msg_last;
	uint32_t msg_cbytes, msg_qnum, msg_qbytes;
	int32_t msg_lspid, msg_lrpid;
	uint32_t msg_stime; int32_t msg_pad1;
	uint32_t msg_rtime; int32_t msg_pad2;
	uint32_t msg_ctime; int32_t msg_pad3;
	int32_t msg_pad4[4];
};

struct msgbuf449 {
	int32_t mtype;
	char mtext[16];
};

struct statfs64_449 {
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

struct ifreq32_449 {
	char ifr_name[16];
	union {
		int16_t ifru_flags;
		uint8_t ifru_pad[16];
	} ifr_ifru;
};

struct ifdrv32_449 {
	char ifd_name[16];
	uint32_t ifd_cmd;
	uint32_t ifd_len;
	uint32_t ifd_data;
};

struct if_fake_req449 {
	uint64_t iffr_reserved[4];
	union {
		char iffru_buf[128];
		char iffru_peer_name[16];
	} iffr_u;
};

struct ifbreq449 {
	char ifbr_ifsname[16];
	uint32_t ifbr_ifsflags, ifbr_stpflags, ifbr_path_cost;
	uint8_t ifbr_portno, ifbr_priority, ifbr_proto, ifbr_role, ifbr_state;
	uint8_t _pad_align[3];
	uint32_t ifbr_addrcnt, ifbr_addrmax, ifbr_addrexceeded;
	uint8_t pad[32];
};

struct ifbareq32_449 {
	char ifba_ifsname[16];
	uint32_t ifba_expire;
	uint8_t ifba_flags;
	uint8_t ifba_dst[6];
	uint8_t _pad0;
	uint16_t ifba_vlan;
	uint16_t _pad1;
};

struct ifbaconf32_449 {
	uint32_t ifbac_len;
	uint32_t ifbac_buf;
};

struct sockaddr_ndrv449 {
	uint8_t snd_len;
	uint8_t snd_family;
	char snd_name[16];
};

struct ndrv_demux_desc449 {
	uint16_t type;
	uint16_t length;
	union {
		uint16_t ether_type;
		uint8_t other[28];
	} data;
};

struct ndrv_protocol_desc32_449 {
	uint32_t version;
	uint32_t protocol_family;
	uint32_t demux_count;
	uint32_t demux_list;
};

struct pollfd449 {
	int32_t fd;
	int16_t events;
	int16_t revents;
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
extern int xsys_kill(int pid, int sig);
extern int xsys_sigprocmask(int how, const uint32_t *mask, uint32_t *omask);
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
extern int xsys_unlinkat446(int dfd, const char *path, int flag);
extern int xsys_mkdirat446(int dfd, const char *path, int mode);
extern int xsys_mprotect448(uint32_t addr, uint32_t len, int prot);

extern uint32_t xsys_sigtramp_addr449(void);
extern int xsys_sigaction449(int signum, const void *nsa, void *osa);
extern int xsys_sigpending449(uint32_t *osv);
extern int xsys_sigaltstack449(const void *nss, void *oss);
extern int xsys_sigsuspend449(uint32_t mask);
extern int xsys_sigwait449(const uint32_t *set, int *sig);
extern int xsys_semctl449(int semid, int semnum, int cmd, uint32_t arg);
extern int xsys_semop449(int semid, void *sops, uint32_t nsops);
extern int xsys_msgctl449(int msqid, int cmd, void *buf);
extern int xsys_msgsnd449(int msqid, const void *msgp, uint32_t msgsz, int msgflg);
extern int xsys_msgrcv449(int msqid, void *msgp, uint32_t msgsz, int32_t msgtyp, int msgflg);
extern uint32_t xsys_shmat449(int shmid, uint32_t shmaddr, int shmflg);
extern int xsys_shmctl449(int shmid, int cmd, void *buf);
extern int xsys_shmdt449(uint32_t shmaddr);
extern int xsys_ulock_wait2_449(uint32_t op, void *addr, uint64_t val, uint64_t timeout_ns, uint64_t val2);
extern int xsys_ulock_wake449(uint32_t op, void *addr, uint64_t wake_val);
extern int xsys_mount449(const char *type, const char *path, int flags, const void *data);
extern int xsys_unmount449(const char *path, int flags);
extern int xsys_statfs64_449(const char *path, void *buf);
extern int xsys_select449(int nd, void *in, void *ou, void *ex, void *tv);
extern int xsys_pselect449(int nd, void *in, void *ou, void *ex, const void *ts, const uint32_t *mask);
extern int xsys_poll449(void *fds, uint32_t nfds, int timeout);
extern int xsys_getentropy449(void *buf, uint32_t len);
extern int xsys_gethostuuid449(void *uuid_buf, const void *timeoutp);
extern int xsys_bind449(int s, const void *addr, uint32_t alen);
extern int xsys_setsockopt449(int s, int level, int name, const void *val, uint32_t vlen);

static volatile uint32_t g_ctor449 = 0u;
static volatile uint32_t g_plug_fn = 0u;
static volatile uint32_t g_plug_xor = 0u;
static volatile uint32_t g_done_mask = 0u;

static volatile uint32_t g_alt_base = 0u;
static volatile uint32_t g_fault_expect_va = 0u;
static volatile uint32_t g_fault_sig = 0u;
static volatile uint32_t g_fault_onstack = 0u;
static volatile uint32_t g_fault_healed = 0u;
static volatile uint32_t g_usr1_hits = 0u;
static volatile uint32_t g_usr1_onstack = 0u;

__attribute__((constructor))
static void sysvbind449_ctor(void) {
	g_ctor449 = xsys_step_order(2u);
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

static void x_strcopy(char *dst, const char *src, uint32_t cap) {
	uint32_t i = 0u;
	while (i + 1u < cap && src[i]) { dst[i] = src[i]; i++; }
	while (i < cap) dst[i++] = 0;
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

static void wq_sysvbind_worker(uint32_t slot) {
	uint32_t fn = g_plug_fn;
	if (!fn) return;
	uint32_t v = call_plug2_arm(fn, 0x4490u + slot, 0xaa90u ^ (slot << 4));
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

static void fault_sigaction449(int sig, struct user32_siginfo449 *info, void *uctx) {
	(void)uctx;
	uint32_t cur_sp = 0u;
	__asm__ volatile("mov %0, sp" : "=r"(cur_sp));
	struct user32_sigaltstack449 cur_ss;
	x_zero(&cur_ss, sizeof(cur_ss));
	(void)xsys_sigaltstack449(0, &cur_ss);
	uint32_t ab = g_alt_base;
	if (cur_sp >= ab && cur_sp < ab + 8192u && (cur_ss.ss_flags & 1) != 0) {
		g_fault_onstack = 1u;
	}
	g_fault_sig = (uint32_t)sig;
	if (info && info->si_addr == g_fault_expect_va) {
		if (xsys_mprotect448(g_fault_expect_va, 4096u, 3 /* PROT_READ|PROT_WRITE */) == 0) {
			*(volatile uint32_t *)g_fault_expect_va = 0x4490fa17u;
			g_fault_healed = 1u;
		}
	}
}

static void usr1_sigaction449(int sig, struct user32_siginfo449 *info, void *uctx) {
	(void)info; (void)uctx;
	uint32_t cur_sp = 0u;
	__asm__ volatile("mov %0, sp" : "=r"(cur_sp));
	if (sig == 30) {
		g_usr1_hits = g_usr1_hits + 1u;
		uint32_t ab = g_alt_base;
		if (cur_sp >= ab && cur_sp < ab + 8192u) g_usr1_onstack = 1u;
	}
}

static int if_set_up449(int s, const char *ifname) {
	struct ifreq32_449 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	if (xsys_ioctl442(s, 0xc0206911u /* SIOCGIFFLAGS */, &ifr) != 0) return -1;
	ifr.ifr_ifru.ifru_flags = (int16_t)(ifr.ifr_ifru.ifru_flags | 0x1 /* IFF_UP */);
	return xsys_ioctl442(s, 0x80206910u /* SIOCSIFFLAGS */, &ifr);
}

static int if_create449(int s, const char *ifname) {
	struct ifreq32_449 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	return xsys_ioctl442(s, 0xc0206978u /* SIOCIFCREATE */, &ifr);
}

static void if_destroy449(int s, const char *ifname) {
	struct ifreq32_449 ifr;
	x_zero(&ifr, sizeof(ifr));
	x_strcopy(ifr.ifr_name, ifname, 16u);
	(void)xsys_ioctl442(s, 0x80206979u /* SIOCIFDESTROY */, &ifr);
}

int main(int argc, char **argv) {
	if (g_ctor449 != 3u) return 0xd1;
	if (argc < 2 || !x_streq(argv[1], "--sysv-bind-449")) return 0xd2;

	int self_pid = xsys_getpid();
	uint32_t tk = xsys_task_self();
	uint32_t rport = xsys_reply_port441();
	if (self_pid <= 2 || tk == 0u || rport == 0u) return 0xd3;

	uint32_t bs_port = 0u;
	if (xsys_get_bootstrap_port(&bs_port) != 0 || bs_port == 0u) return 0xd4;

	uint32_t h = xsys_dlopen("/tmp/libplug433.dylib", 2);
	if (!h || xsys_dyld_image_count() != 4u) return 0xd5;
	g_plug_fn = xsys_dlsym(h, "plug_xpc_eval");
	if (!g_plug_fn || xsys_dispatch_wq_init() != 0) return 0xd5;

	uint32_t gport = 0u;
	if (xsys_mach_port_construct_guarded(tk, 0x12u, 8u, 0x4490beefu, 0u, &gport) != 0 || gport == 0u) return 0xd6;

	#pragma pack(push, 4)
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt, p_name, p_pad1;
		uint16_t p_pad2;
		uint8_t p_disp, p_type;
		uint32_t srv_pid;
	} reg_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt, ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad1, ool_type;
		uint32_t magic, sup_pid, bplist_len;
		uint8_t tr[64];
	} req_msg;
	struct {
		uint32_t bits, size, remote, local, voucher;
		int32_t id;
		uint32_t desc_cnt, ool_addr, ool_size;
		uint8_t ool_dealloc, ool_copy, ool_pad1, ool_type;
		uint32_t magic, bplist_len, fb_hash;
	} rep_msg;
	#pragma pack(pop)

	x_zero(&reg_msg, sizeof(reg_msg));
	reg_msg.bits = 0x80000000u | 19u;
	reg_msg.size = sizeof(reg_msg);
	reg_msg.remote = bs_port;
	reg_msg.id = 0x4491;
	reg_msg.desc_cnt = 1u;
	reg_msg.p_name = gport;
	reg_msg.p_disp = 20u;
	reg_msg.p_type = 0u;
	reg_msg.srv_pid = (uint32_t)self_pid;
	if (xsys_mach_msg(&reg_msg, 1u, sizeof(reg_msg), 0u, 0u, 0u) != 0) return 0xd7;

	x_zero(&req_msg, sizeof(req_msg));
	if (xsys_mach_msg(&req_msg, 0x03000102u, 0u, sizeof(req_msg), gport, 4000u) != 0) return 0xd8;
	if (req_msg.id != 0x4492 || (req_msg.bits & 0x80000000u) == 0u || req_msg.desc_cnt != 1u ||
	    req_msg.magic != 0x58504331u || req_msg.ool_addr == 0u || req_msg.ool_size != 4096u) return 0xd8;

	uint32_t reply_port = req_msg.remote;
	uint32_t vt = 0u, slen = 0u; uint64_t u64_shm = 0ull, u64_sem = 0ull, u64_msq = 0ull; const void *sptr = 0;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "op", &vt, &u64_shm, &sptr, &slen) != 0 ||
	    vt != 2u || slen != 9u || !x_memeq(sptr, "sysv_bind", 9u)) return 0xd9;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "shmid", &vt, &u64_shm, &sptr, &slen) != 0 || vt != 1u) return 0xd9;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "semid", &vt, &u64_sem, &sptr, &slen) != 0 || vt != 1u) return 0xd9;
	if (xsys_bplist_get((const void *)req_msg.ool_addr, req_msg.bplist_len, "msqid", &vt, &u64_msq, &sptr, &slen) != 0 || vt != 1u) return 0xd9;
	int shmid = (int)u64_shm;
	int semid = (int)u64_sem;
	int msqid = (int)u64_msq;
	xsys_vm_deallocate(tk, req_msg.ool_addr, req_msg.ool_size);

	/* 1. Full System V XSI IPC Matrix (shmat/shmctl/shmdt + semop/semctl + msgctl/msgrcv priority dequeue/msgsnd) */
	uint32_t shm_va = xsys_shmat449(shmid, 0u, 0);
	if (shm_va == 0xffffffffu || shm_va < 0x4000u) return 0xda;
	struct user32_shmid_ds449 sds;
	x_zero(&sds, sizeof(sds));
	if (xsys_shmctl449(shmid, 2 /* IPC_STAT */, &sds) != 0 ||
	    sds.shm_segsz != 4096u || sds.shm_nattch != 2) {
		xsys_shmdt449(shm_va);
		return 0xda;
	}
	volatile uint32_t *shmp = (volatile uint32_t *)shm_va;
	if (shmp[0] != 0x53563434u) { xsys_shmdt449(shm_va); return 0xda; }
	shmp[1] = 0x394f4b21u;
	if (xsys_shmdt449(shm_va) != 0) return 0xda;

	if (xsys_semctl449(semid, 0, 5 /* GETVAL */, 0u) != 2 ||
	    xsys_semctl449(semid, 1, 5 /* GETVAL */, 0u) != 0) return 0xdb;
	struct sembuf449 sops[2] = { { 0u, -1, 0 }, { 1u, 3, 0 } };
	if (xsys_semop449(semid, sops, 2u) != 0 ||
	    xsys_semctl449(semid, 0, 5 /* GETVAL */, 0u) != 1 ||
	    xsys_semctl449(semid, 1, 5 /* GETVAL */, 0u) != 3) return 0xdb;

	struct user32_msqid_ds449 mds;
	x_zero(&mds, sizeof(mds));
	if (xsys_msgctl449(msqid, 2 /* IPC_STAT */, &mds) != 0 || mds.msg_qnum != 3u) return 0xdc;
	struct msgbuf449 mb1, mb2, mb3, mrep;
	x_zero(&mb1, sizeof(mb1)); x_zero(&mb2, sizeof(mb2)); x_zero(&mb3, sizeof(mb3));
	/* Priority selective dequeue: msgtyp = -20 picks lowest mtype <= 20 first (10, then 20), leaving 30! */
	if (xsys_msgrcv449(msqid, &mb1, 12u, -20, 0x0800 /* IPC_NOWAIT */) != 12 ||
	    mb1.mtype != 10 || !x_memeq(mb1.mtext, "MSG449_HI10!", 12u)) return 0xdc;
	if (xsys_msgrcv449(msqid, &mb2, 12u, -20, 0x0800 /* IPC_NOWAIT */) != 12 ||
	    mb2.mtype != 20 || !x_memeq(mb2.mtext, "MSG449_MID20", 12u)) return 0xdc;
	if (xsys_msgrcv449(msqid, &mb3, 12u, 30, 0x0800 /* IPC_NOWAIT */) != 12 ||
	    mb3.mtype != 30 || !x_memeq(mb3.mtext, "MSG449_LOW30", 12u)) return 0xdc;
	x_zero(&mrep, sizeof(mrep));
	mrep.mtype = 99;
	memcpy(mrep.mtext, "MSG449_ACK99", 12u);
	if (xsys_msgsnd449(msqid, &mrep, 12u, 0) != 0) return 0xdc;

	/* 2. SA_SIGINFO + SA_ONSTACK Hardware MMU Fault Self-Healing on Alternate Signal Stack + sigpending/sigwait/sigsuspend */
	uint32_t alt_va = 0u, fault_va = 0u;
	if (xsys_vm_allocate(tk, &alt_va, 8192u) != 0 || alt_va < 0x4000u) return 0xdd;
	if (xsys_vm_allocate(tk, &fault_va, 4096u) != 0 || fault_va < 0x4000u) return 0xdd;
	g_alt_base = alt_va;
	g_fault_expect_va = fault_va;

	struct user32_sigaltstack449 nss, oss;
	x_zero(&nss, sizeof(nss)); x_zero(&oss, sizeof(oss));
	nss.ss_sp = alt_va;
	nss.ss_size = 8192u;
	nss.ss_flags = 0;
	if (xsys_sigaltstack449(&nss, &oss) != 0) return 0xdd;

	struct __user32_sigaction449 sa;
	x_zero(&sa, sizeof(sa));
	sa.sa_handler = (uint32_t)&fault_sigaction449;
	sa.sa_tramp = xsys_sigtramp_addr449();
	sa.sa_mask = 0u;
	sa.sa_flags = 0x0040 /* SA_SIGINFO */ | 0x0001 /* SA_ONSTACK */;
	if (xsys_sigaction449(10 /* SIGBUS */, &sa, 0) != 0 ||
	    xsys_sigaction449(11 /* SIGSEGV */, &sa, 0) != 0) return 0xdd;

	if (xsys_mprotect448(fault_va, 4096u, 0 /* PROT_NONE */) != 0) return 0xdd;
	uint32_t healed_val = *(volatile uint32_t *)fault_va;
	struct user32_sigaltstack449 post_ss;
	x_zero(&post_ss, sizeof(post_ss));
	if (xsys_sigaltstack449(0, &post_ss) != 0 ||
	    healed_val != 0x4490fa17u || g_fault_healed != 1u ||
	    g_fault_onstack != 1u || g_fault_sig != 10u /* Darwin KERN_PROTECTION_FAILURE -> SIGBUS */ ||
	    (post_ss.ss_flags & 1) != 0) return 0xdd;
	xsys_vm_deallocate(tk, fault_va, 4096u);

	x_zero(&sa, sizeof(sa));
	sa.sa_handler = (uint32_t)&usr1_sigaction449;
	sa.sa_tramp = xsys_sigtramp_addr449();
	sa.sa_flags = 0x0040 /* SA_SIGINFO */ | 0x0001 /* SA_ONSTACK */;
	if (xsys_sigaction449(30 /* SIGUSR1 */, &sa, 0) != 0) return 0xde;

	uint32_t blk_mask = (1u << 29) /* SIGUSR1 */ | (1u << 30) /* SIGUSR2 */, prev_mask = 0u;
	if (xsys_sigprocmask(1 /* SIG_BLOCK */, &blk_mask, &prev_mask) != 0) return 0xde;
	if (xsys_kill(self_pid, 30 /* SIGUSR1 */) != 0 ||
	    xsys_kill(self_pid, 31 /* SIGUSR2 */) != 0) return 0xde;
	uint32_t pend = 0u;
	if (xsys_sigpending449(&pend) != 0 || (pend & blk_mask) != blk_mask) return 0xde;
	uint32_t wait_u2 = (1u << 30);
	int got_sig = 0;
	if (xsys_sigwait449(&wait_u2, &got_sig) != 0 || got_sig != 31) return 0xde;
	int susp_rc = xsys_sigsuspend449(prev_mask);
	if (susp_rc != -4 /* -EINTR */ || g_usr1_hits != 1u || g_usr1_onstack != 1u) return 0xde;
	(void)xsys_sigprocmask(3 /* SIG_SETMASK */, &prev_mask, 0);
	x_zero(&nss, sizeof(nss));
	nss.ss_flags = 4 /* SS_DISABLE */;
	(void)xsys_sigaltstack449(&nss, 0);
	xsys_vm_deallocate(tk, alt_va, 8192u);

	/* 3. Cross-Process Shared-Memory Futex (SYS_ulock_wait2 = 544 64-bit ns timeout -ETIMEDOUT & SYS_ulock_wake = 516) */
	int ul_fd = xsys_open("/tmp/ulock449.bin", 2u /* O_RDWR */, 0u);
	if (ul_fd < 0) return 0xdf;
	uint32_t ul_va = xsys_mmap_shared_rw(ul_fd, 4096u);
	xsys_close(ul_fd);
	if (ul_va == 0u || ul_va == 0xffffffffu) return 0xdf;
	volatile uint32_t *ulp = (volatile uint32_t *)ul_va;
	/* Test 32-bit & 64-bit shared ulock_wait2 1.5 ms timeout -> -ETIMEDOUT (-60) */
	int ul_to32 = xsys_ulock_wait2_449(3u /* UL_COMPARE_AND_WAIT_SHARED */, (void *)&ulp[2], (uint64_t)ulp[2], 1500000ull, 0ull);
	volatile uint64_t *ulp64 = (volatile uint64_t *)(ul_va + 16u);
	int ul_to64 = xsys_ulock_wait2_449(6u /* UL_COMPARE_AND_WAIT64_SHARED */, (void *)ulp64, *ulp64, 1500000ull, 0ull);
	if (ul_to32 != -60 || ul_to64 != -60) {
		xsys_munmap(ul_va, 4096u);
		return 0xdf;
	}
	/* Wait until supervisor indicates it is ready/waiting on ulp[0] == 0x44900001u, then flip & wake across processes! */
	ulp[0] = 0x44900002u;
	__asm__ volatile("dmb ish" ::: "memory");
	for (uint32_t w = 0u; w < 200u; w++) {
		(void)xsys_ulock_wake449(3u /* UL_COMPARE_AND_WAIT_SHARED */ | 0x100u /* ULF_WAKE_ALL */, (void *)&ulp[0], 0ull);
		if (ulp[1] == 0x4490ac49u) break;
		xsys_swtch_pri();
	}
	int ul_ack = (ulp[1] == 0x4490ac49u);
	xsys_munmap(ul_va, 4096u);
	if (!ul_ack) return 0xdf;

	/* 4. Live VFS bindfs Mirror Mount (SYS_mount 167, statfs64 345, read-only enforcement, SYS_unmount 159) */
	(void)xsys_unmount449("/tmp/bmnt449", 0x00080000 /* MNT_FORCE */);
	(void)xsys_unlinkat446(-2, "/tmp/bsrc449/mirror.txt", 0);
	(void)xsys_unlinkat446(-2, "/tmp/bsrc449", 0x80 /* AT_REMOVEDIR */);
	(void)xsys_unlinkat446(-2, "/tmp/bmnt449", 0x80 /* AT_REMOVEDIR */);

	if (xsys_mkdirat446(-2, "/tmp/bsrc449", 0755) != 0 ||
	    xsys_mkdirat446(-2, "/tmp/bmnt449", 0755) != 0) return 0xe0;
	int sfd = xsys_open("/tmp/bsrc449/mirror.txt", 0x0602u /* O_CREAT|O_TRUNC|O_RDWR */, 0644u);
	if (sfd < 0 || xsys_write(sfd, "BINDFS449_VFS_MIRROR_OK!", 24u) != 24) return 0xe0;
	xsys_close(sfd);

	if (xsys_mount449("bindfs", "/tmp/bmnt449", 1 /* MNT_RDONLY */, "/tmp/bsrc449") != 0) return 0xe0;
	struct statfs64_449 sfs;
	x_zero(&sfs, sizeof(sfs));
	int bind_ok = 0;
	if (xsys_statfs64_449("/tmp/bmnt449", &sfs) == 0 &&
	    x_streq(sfs.f_fstypename, "bindfs") &&
	    (sfs.f_flags & 1u /* MNT_RDONLY */) != 0u) {
		int mfd = xsys_open("/tmp/bmnt449/mirror.txt", 0u /* O_RDONLY */, 0u);
		char mbuf[32];
		x_zero(mbuf, sizeof(mbuf));
		if (mfd >= 0) {
			int mrn = xsys_read(mfd, mbuf, 24u);
			xsys_close(mfd);
			int w_ro = xsys_open("/tmp/bmnt449/mirror.txt", 1u /* O_WRONLY */, 0u);
			if (mrn == 24 && x_memeq(mbuf, "BINDFS449_VFS_MIRROR_OK!", 24u) && w_ro < 0) {
				bind_ok = 1;
			}
			if (w_ro >= 0) xsys_close(w_ro);
		}
	}
	int unm_rc = xsys_unmount449("/tmp/bmnt449", 0);
	(void)xsys_unlinkat446(-2, "/tmp/bsrc449/mirror.txt", 0);
	(void)xsys_unlinkat446(-2, "/tmp/bsrc449", 0x80);
	(void)xsys_unlinkat446(-2, "/tmp/bmnt449", 0x80);
	if (!bind_ok || unm_rc != 0) return 0xe0;

	/* 5. Kernel CSPRNG getentropy (500) & Platform Host UUID gethostuuid (142) +
	 * Virtual Layer-2 Ethernet Switching (feth0 <-> feth1 [bridge0] feth2 <-> feth3) via PF_NDRV (27) + select/pselect/poll */
	uint8_t ent[256], seen[32], huuid[16];
	x_zero(ent, sizeof(ent)); x_zero(seen, sizeof(seen)); x_zero(huuid, sizeof(huuid));
	struct { int32_t tv_sec, tv_nsec; } hts = { 0, 0 };
	if (xsys_getentropy449(ent, 256u) != 0 ||
	    xsys_gethostuuid449(huuid, &hts) != 0) return 0xe1;
	uint32_t uniq_bytes = 0u;
	for (uint32_t i = 0u; i < 256u; i++) {
		uint8_t b = ent[i];
		if ((seen[b >> 3] & (1u << (b & 7u))) == 0u) {
			seen[b >> 3] |= (uint8_t)(1u << (b & 7u));
			uniq_bytes++;
		}
	}
	if (uniq_bytes < 64u || huuid[0] != 0x89u || huuid[1] != 0x09u || (huuid[6] >> 4) != 4u) return 0xe1;

	int ctl_s = xsys_socket442(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 0);
	if (ctl_s < 0) return 0xe2;
	if_destroy449(ctl_s, "bridge0");
	if_destroy449(ctl_s, "feth0");
	if_destroy449(ctl_s, "feth1");
	if_destroy449(ctl_s, "feth2");
	if_destroy449(ctl_s, "feth3");

	if (if_create449(ctl_s, "feth0") != 0 || if_create449(ctl_s, "feth1") != 0 ||
	    if_create449(ctl_s, "feth2") != 0 || if_create449(ctl_s, "feth3") != 0 ||
	    if_create449(ctl_s, "bridge0") != 0) {
		xsys_close(ctl_s);
		return 0xe2;
	}

	struct if_fake_req449 freq;
	struct ifdrv32_449 ifd;
	x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
	x_strcopy(freq.iffr_u.iffru_peer_name, "feth1", 16u);
	x_strcopy(ifd.ifd_name, "feth0", 16u);
	ifd.ifd_cmd = 1u /* IF_FAKE_S_CMD_SET_PEER */;
	ifd.ifd_len = sizeof(freq);
	ifd.ifd_data = (uint32_t)&freq;
	int l2_ok = 0;
	uint32_t learned_cnt = 0u;

	if (xsys_ioctl442(ctl_s, 0x801c697bu /* SIOCSDRVSPEC32 */, &ifd) == 0) {
		x_zero(&freq, sizeof(freq)); x_zero(&ifd, sizeof(ifd));
		x_strcopy(freq.iffr_u.iffru_peer_name, "feth3", 16u);
		x_strcopy(ifd.ifd_name, "feth2", 16u);
		ifd.ifd_cmd = 1u;
		ifd.ifd_len = sizeof(freq);
		ifd.ifd_data = (uint32_t)&freq;
		if (xsys_ioctl442(ctl_s, 0x801c697bu, &ifd) == 0 &&
		    if_set_up449(ctl_s, "feth0") == 0 && if_set_up449(ctl_s, "feth1") == 0 &&
		    if_set_up449(ctl_s, "feth2") == 0 && if_set_up449(ctl_s, "feth3") == 0 &&
		    if_set_up449(ctl_s, "bridge0") == 0) {
			struct ifbreq449 breq1, breq2;
			x_zero(&breq1, sizeof(breq1)); x_zero(&breq2, sizeof(breq2));
			x_strcopy(breq1.ifbr_ifsname, "feth1", 16u);
			x_strcopy(breq2.ifbr_ifsname, "feth2", 16u);
			x_zero(&ifd, sizeof(ifd));
			x_strcopy(ifd.ifd_name, "bridge0", 16u);
			ifd.ifd_cmd = 0u /* BRDGADD */;
			ifd.ifd_len = sizeof(breq1);
			ifd.ifd_data = (uint32_t)&breq1;
			int b1 = xsys_ioctl442(ctl_s, 0x801c697bu, &ifd);
			ifd.ifd_data = (uint32_t)&breq2;
			int b2 = xsys_ioctl442(ctl_s, 0x801c697bu, &ifd);
			if (b1 == 0 && b2 == 0) {
				int nd0 = xsys_socket442(27 /* PF_NDRV */, 3 /* SOCK_RAW */, 0);
				int nd3 = xsys_socket442(27 /* PF_NDRV */, 3 /* SOCK_RAW */, 0);
				if (nd0 >= 0 && nd3 >= 0) {
					struct sockaddr_ndrv449 sa0, sa3;
					x_zero(&sa0, sizeof(sa0)); x_zero(&sa3, sizeof(sa3));
					sa0.snd_len = sizeof(sa0); sa0.snd_family = 27u; x_strcopy(sa0.snd_name, "feth0", 16u);
					sa3.snd_len = sizeof(sa3); sa3.snd_family = 27u; x_strcopy(sa3.snd_name, "feth3", 16u);
					struct ndrv_demux_desc449 dmx;
					x_zero(&dmx, sizeof(dmx));
					dmx.type = 4u /* NDRV_DEMUXTYPE_ETHERTYPE */;
					dmx.length = 2u;
					dmx.data.other[0] = 0x88u; dmx.data.other[1] = 0xb5u;
					struct ndrv_protocol_desc32_449 pdesc;
					x_zero(&pdesc, sizeof(pdesc));
					pdesc.version = 1u;
					pdesc.protocol_family = 0x88b5u;
					pdesc.demux_count = 1u;
					pdesc.demux_list = (uint32_t)&dmx;
					if (xsys_bind449(nd0, &sa0, sizeof(sa0)) == 0 &&
					    xsys_connect443(nd0, &sa0, sizeof(sa0)) == 0 &&
					    xsys_setsockopt449(nd0, 0 /* SOL_NDRVPROTO */, 4 /* NDRV_SETDMXSPEC */, &pdesc, sizeof(pdesc)) == 0 &&
					    xsys_bind449(nd3, &sa3, sizeof(sa3)) == 0 &&
					    xsys_connect443(nd3, &sa3, sizeof(sa3)) == 0 &&
					    xsys_setsockopt449(nd3, 0 /* SOL_NDRVPROTO */, 4 /* NDRV_SETDMXSPEC */, &pdesc, sizeof(pdesc)) == 0) {
						uint8_t tx03[64], rx3[64], tx30[64], rx0[64];
						x_zero(tx03, 64u); x_zero(rx3, 64u); x_zero(tx30, 64u); x_zero(rx0, 64u);
						memcpy(tx03 + 0, "feth\x00\x03", 6u);
						memcpy(tx03 + 6, "feth\x00\x00", 6u);
						tx03[12] = 0x88u; tx03[13] = 0xb5u;
						memcpy(tx03 + 14, "L2BR449_FETH0_TO_3!", 19u);

						struct pollfd449 pfd_w = { nd0, 0x0004 /* POLLOUT */, 0 };
						if (xsys_poll449(&pfd_w, 1u, 1000) == 1 && (pfd_w.revents & 0x0004) != 0 &&
						    xsys_write(nd0, tx03, 64u) == 64) {
							uint32_t rfds[4] = { 0u, 0u, 0u, 0u };
							rfds[(uint32_t)nd3 >> 5] |= (1u << ((uint32_t)nd3 & 31u));
							struct { int32_t tv_sec, tv_nsec; } pts = { 1, 0 };
							uint32_t emask = 0u;
							struct pollfd449 pfd_r = { nd3, 0x0001 /* POLLIN */, 0 };
							if (xsys_pselect449(nd3 + 1, rfds, 0, 0, &pts, &emask) == 1 &&
							    xsys_poll449(&pfd_r, 1u, 1000) == 1 && (pfd_r.revents & 0x0001) != 0 &&
							    xsys_read(nd3, rx3, 64u) == 64 &&
							    x_memeq(rx3 + 14, "L2BR449_FETH0_TO_3!", 19u)) {
								memcpy(tx30 + 0, "feth\x00\x00", 6u);
								memcpy(tx30 + 6, "feth\x00\x03", 6u);
								tx30[12] = 0x88u; tx30[13] = 0xb5u;
								memcpy(tx30 + 14, "L2BR449_FETH3_TO_0!", 19u);
								uint32_t sfds[4] = { 0u, 0u, 0u, 0u };
								sfds[(uint32_t)nd0 >> 5] |= (1u << ((uint32_t)nd0 & 31u));
								struct { int32_t tv_sec, tv_usec; } stv = { 1, 0 };
								if (xsys_write(nd3, tx30, 64u) == 64 &&
								    xsys_select449(nd0 + 1, sfds, 0, 0, &stv) == 1 &&
								    xsys_read(nd0, rx0, 64u) == 64 &&
								    x_memeq(rx0 + 14, "L2BR449_FETH3_TO_0!", 19u)) {
									struct ifbareq32_449 rts[8];
									x_zero(rts, sizeof(rts));
									struct ifbaconf32_449 bac = { sizeof(rts), (uint32_t)rts };
									x_zero(&ifd, sizeof(ifd));
									x_strcopy(ifd.ifd_name, "bridge0", 16u);
									ifd.ifd_cmd = 7u /* BRDGRTS */;
									ifd.ifd_len = sizeof(bac);
									ifd.ifd_data = (uint32_t)&bac;
									if (xsys_ioctl442(ctl_s, 0xc01c697bu /* SIOCGDRVSPEC32 */, &ifd) == 0) {
										learned_cnt = bac.ifbac_len / (uint32_t)sizeof(struct ifbareq32_449);
										if (learned_cnt >= 2u) l2_ok = 1;
									}
								}
							}
						}
					}
				}
				if (nd0 >= 0) xsys_close(nd0);
				if (nd3 >= 0) xsys_close(nd3);
			}
		}
	}
	if_destroy449(ctl_s, "bridge0");
	if_destroy449(ctl_s, "feth0");
	if_destroy449(ctl_s, "feth1");
	if_destroy449(ctl_s, "feth2");
	if_destroy449(ctl_s, "feth3");
	xsys_close(ctl_s);
	if (!l2_ok) return 0xe2;

	/* 6. 4-Core GCD Workqueue + dlclose + ST7789 Electric-Amber Band 184..208 (0xfd20) + XPC1 CoW OOL bplist00 */
	uint32_t wfn = (uint32_t)&wq_sysvbind_worker;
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
	if (xui_render_and_hash(184u, 208u, 0xfd20u /* Electric-Amber */, &fb_hash) != 0 || fb_hash == 0u) return 0xe4;

	uint32_t ool_va = 0u;
	if (xsys_vm_allocate(tk, &ool_va, 4096u) != 0 || ool_va < 0x4000u) return 0xe5;
	struct xcf_kv449 kvs[5] = {
		{ "status", 2u, 0ull, "SB449", 5u },
		{ "wq_xor", 1u, (uint64_t)g_plug_xor, 0, 0u },
		{ "healed", 1u, (uint64_t)healed_val, 0, 0u },
		{ "mac_learned", 1u, (uint64_t)learned_cnt, 0, 0u },
		{ "entropy_uniq", 1u, (uint64_t)uniq_bytes, 0, 0u },
	};
	int bp_len = xsys_bplist_encode_dict((void *)ool_va, 4096u, kvs, 5u);
	if (bp_len <= 40) return 0xe5;

	x_zero(&rep_msg, sizeof(rep_msg));
	rep_msg.bits = 0x80000000u | 18u;
	rep_msg.size = sizeof(rep_msg);
	rep_msg.remote = reply_port;
	rep_msg.id = 0x4493;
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
	if (xsys_mach_msg(&ack, 0x102u, 0u, sizeof(ack), gport, 3000u) != 0 || ack.id != 0x4494) return 0xe5;

	if (xsys_mach_port_destruct_guarded(tk, gport, -1, 0x4490beefu, 0u) != 0) return 0xe5;
	xsys_mach_port_dealloc(tk, rport);
	return 0x7e;
}
