# MSM8909 XNU-10063.141.1（32 位 armv7k）架构实现与 ABI 速查手册

> **永久最高工程纪律（尽量不要我进行手动重启操作）**：所有架构演进、补丁修改与真机测试严守零手动物理重启原则——全程仅使用非持久化 `fastboot boot`，保持 AP 硬件看门狗与 `PEHaltRestartInternal` 自动回退 `lk2nd` `fastboot`，严禁触碰未确认持久化刷写。

## 1. 平台级关键架构不变量（Hard Invariants）
1. **低虚拟地址未映射保护**：`cpu_tte` 中 `VA 0x00000000..0x0fffffff` 必须保持未映射状态，防止内核态空指针或早期页表访问意外踩踏低物理内存区。
2. **纯 ARM32 指令集约束（`0 blx`）**：内核与全部用户态动态库/可执行文件统一携带 `-marm -fno-jump-tables -ffixed-r9 -mno-unaligned-access -mno-implicit-float -Xclang -target-feature -Xclang -neon`；跨模块函数指针调用统一采用 `adr lr, 1f; bx r12; 1:` 蹦床，编译后经 `objdump` 强制门禁校验 `0 blx r*`。
3. **内核二进制 8 字节对齐（`MACH_SIZE % 8 == 0`）**：`BUILD/obj/RELEASE_ARM_MSM8909/mach.release.msm8909` 文件字节长度必须整除 8，否则引导器重定位表解析会发生偏移；`./xnu.sh` 内置符号名 4 字节微调自动对齐机制。
4. **内核 Mach 消息描述符宽度**：保持内核侧全部 5 类 `mach_msg_*_descriptor_t` 为统一的 `16 B` 布局，确保复杂 Mach IPC（端口权能、OOL 零拷贝内存、OOL 端口数组、`IKOT_FILEPORT`）跨核跨进程序列化一致。
5. **位置无关 `/usr/lib/dyld` 零重定位启动（`rebase_size == 0`）**：`/usr/lib/dyld`（`MH_DYLINKER`，`-seg1addr 0x00100000`）内部禁止包含编译期静态绝对指针初值（含 `__DATA,__all_image_info` 初始全零），保证内核附加任意 `dyld_aslr_page_offset` 时从第 0 条指令起直接位置无关运行。
6. **`mockfs` `/tmp` 文件权限约定**：写入 `/tmp/*.dylib` 必须使用 `0644`（非 `0755`），因为 `mockfs` 针对 `0755` 可执行文件在 `close()` 时会重置 `live_vp` 以刷新 `execve` UBC 页面；而动态共享库保持 `0644` 可避免多进程并发加载时重置已映射的 vnode；同时 `mockfs_remove` 会在 `unlink` 时立即释放底层内存缓冲，故跨进程传递 `IKOT_FILEPORT` 时须待子进程读取完毕后再 `unlink`。

## 2. 内核源码树核心修改地图（`xnu10063-port/xnu-10063`）
| 子系统目录 | 关键修改源码文件 | 核心职责与移植增强内容 |
|---|---|---|
| **ARMv7 底层与多核启动** | `osfmk/arm/{start.s, locore.s, cswitch.s, arm_init.c, arm_vm_init.c, pmap.c, caches.c, cpu.c, locks_arm.c}` | Cortex-A7 四核 SMP 唤醒、L1/L2 与 PoU `I-Cache` 维护、TTBR0/TTBR1 页表与 `pmap` 驻留统计、四核原子排他锁（`ldrex`/`strex`）、上下文切换与全四核 `CNTKCTL`（`PL0PCTEN | PL0VCTEN = 0x3`）用户态 64 位物理计数器直读使能 |
| **MSM8909 板级驱动** | `osfmk/arm/{msm8909_gic.c, msm8909_gic.h, arm_timer.c, msm8909_emmc.c, msm8909_spi.c, port_stubs.c}` | QGIC2 SGI/SPI 四核中断分发、Arch Timer 时钟源、SDCC1 eMMC 只读块驱动与 `ext4` 解析器（目录/文件/符号链接）、BLSP SPI ST7789 `240x320` 帧缓冲与看门狗自动复位 |
| **Mach 微内核核心与调度** | `osfmk/kern/{startup.c, sched_dualq.c, sched_prim.c, smr.c, lock_rw.c, lock_ticket.c, task.c, bsd_kern.c, backtrace.c, ipc_kobject.c, mk_timer.c, printf.c}` | DualQ 四核抢占调度、四核安全内存回收（SMR）、`task.c`/`bsd_kern.c` 32 位物理页 RSS 统计回退、`backtrace_user` 基于 `find_user_regs` 的安全栈回溯、DRAM 环形镜像控制台输出 |
| **Mach IPC 与虚拟内存** | `osfmk/ipc/{mach_msg.c, ipc_kmsg.c, mach_kernelrpc.c, ipc_voucher.h, ipc_voucher.c, ipc_eventlink.c}`, `osfmk/conf/files`, `osfmk/vm/{vm_fault.c, vm_map.c, vm_object.c, vm_shared_region.c}` | 16B 复杂描述符拷贝、CoW OOL 虚拟页传输、命名内存对象（`IKOT_NAMED_ENTRY`）、严格 `W^X` 权限切换、32 位 `_kernelrpc_mach_port_destruct_trap` 5 字解包、SMR `MACH_VOUCHER_ATTR_KEY_USER_DATA (7)` 机器凭证去重与跨进程交付 |
| **BSD 进程、加载器与内省** | `bsd/kern/{bsd_init.c, kern_exec.c, mach_loader.c, proc_info.c, kern_descrip.c, kern_sig.c, kern_event.c, kern_credential.c, sys_generic.c, tty.c, tty_dev.c}` | 77 页内置 `mockfs` 装载、4 核 `kdebug`（`kdebug_common.c` `kdebug_init` + `SYS_kdebug_trace = 180`）与 32 位 `sys_work_interval.c` 5 字无空洞解包、`LC_LOAD_DYLINKER`/`MH_PIE` ASLR 与无 `fork` `posix_spawn`、`proc_info` 32 位 7 字无空洞解包、`kqueue` 全过滤器、PTY 主从终端与作业控制、`IKOT_FILEPORT` |
| **BSD 工作队列垫片** | `bsd/pthread/pthread_shims.c` | 免 `pthread.kext` 内置 `msm_pthread_functions` 五项工作队列回调、`bsdthread_register (366)`、`bsdthread_create (360)`、`bsdthread_terminate (361)` 与 `thread_selfid (372)` |
| **混合 VFS 与网络栈** | `bsd/miscfs/mockfs/{mockfs_fsnode.c, mockfs_vfsops.c, mockfs_vnops.c}`, `bsd/net/{if_loop.c, dlil.c, route.c}`, `bsd/netinet*` | 根 `mockfs` + 可写 `/tmp` 目录树 + `MOCKFS_EXT4_REG` UPL 零拷贝缺页换入 + `lo0` IPv4/IPv6 双栈回环 TCP/UDP 协议栈 |

## 3. 已验证 32 位 `armv7k` 关键 ABI 与内核边界细节
- **Mach VM 宽度（`osfmk/mach/arm/vm_types.h`）**：在当前 32 位目标宏下，`mach_vm_address_t` 与 `mach_vm_size_t` 均为 `uint32_t`（`4 B`）：
  - `task_info(TASK_DYLD_INFO = 17)`（`MIG 3405`）：`count = 3`（`all_image_info_addr` `4 B`、`all_image_info_size` `4 B`、`all_image_info_format` `4 B`）。
  - `mach_vm_read_overwrite`（`MIG 4808`）：请求帧 `44 B`，应答帧 `40 B`。
- **`SYS_proc_info = 336`（`bsd/kern/proc_info.c`）**：
  - 32 位 ARM 无参数转换层（`sy_arg_bytes = 28`），内核入口直接按 `const uint32_t *w = (const uint32_t *)uap` 解包 `callnum=w[0]`、`pid=w[1]`、`flavor=w[2]`、`arg=(w[4]<<32)|w[3]`、`buffer=w[5]`、`buffersize=w[6]`。
  - 已实机打通子命令：`LISTPIDS (1)`、`SHORTBSDINFO (13, 64 B)`、`TASKINFO (4, 96 B)`、`LISTFDS (1, 8 B/项)`、`WORKQUEUEINFO (12, 16 B)`、`LISTFILEPORTS (14, 8 B/项)`、`PIDFDVNODEINFO (call=3, flavor=1)`、`SETTHREADNAME (call=5, flavor=2)`。
  - 注意 `fill_fileinfo` 中 `fi_guardflags`（偏移 `+20`）仅导出 `CLOSE(1)|DUP(2)|SOCKET_IPC(4)|FILEPORT(8)` 四位掩码，不导出 `GUARD_WRITE(16)`；且 `fill_procworkqueue` 采用 `workq_lock_try(wq)`，当其它核心工作线程正执行 `WQOPS_THREAD_RETURN` 归还休眠时可能瞬态返回 `EBUSY -> ESRCH`，调用方配合 `swtch_pri (-59)` 重试即可稳定读取。
- **严格守卫 Mach 端口与受保护文件描述符**：
  - `_kernelrpc_mach_port_construct_trap (-24)` / `_kernelrpc_mach_port_destruct_trap (-25)`：`ipc_port->ip_context` 在 `!__LP64__` 下为 32 位 `vm_offset_t`，故 `guard_hi` 必须传 `0`。
  - `guarded_open_np (441)` / `guarded_close_np (442)` / `change_fdguard_np (444)` / `guarded_write_np (485)`：`guardid_t *` 均通过 32 位用户指针传入（64 位完整守卫值有效）；`guarded_open_np` 强制要求 `flags` 包含 `O_CLOEXEC (0x01000000)` 且 `guardflags` 包含 `GUARD_DUP (0x02)`。
- **`libdispatch` 内核工作队列优先级编码（`bsd/pthread/priority_private.h`）**：
  - `_pthread_priority_make_from_thread_qos(qos, relpri=0, flags)` 低字节编码为 `((uint8_t)relpri - 1) & 0xff = 0xff`（若误传 `0x00` 会被解码为 `relpri = +1 > 0` 触发 `EINVAL`）：受限 `THREAD_QOS_DEFAULT (4)` = `0x000008ff`，超额提交 `THREAD_QOS_USER_INITIATED (5)` = `0x800010ff`。

## 4. 常用 BSD 系统调用、Mach 陷阱与 MIG 子系统号速查
| 类别 | 名称 | 编号 | 实机验证里程碑与用途 |
|---|---|---|---|
| BSD Syscall | `SYS_posix_spawn` | `244` | `#432`–`#434` 无 `fork` 挂起派生、信号掩码与文件动作表 |
| BSD Syscall | `SYS_proc_info` | `336` | `#433`–`#434` 进程/任务/FD/文件端口/工作队列/线程名内省 |
| BSD Syscall | `SYS_bsdthread_terminate` / `register` | `361` / `366` | `#434` 工作队列线程退出回收与蹦床入口注册 |
| BSD Syscall | `SYS_workq_open` / `workq_kernreturn` | `367` / `368` | `#434` 创建内核工作队列、投递 QoS 任务（`0x20`）与驻留休眠（`0x04`） |
| BSD Syscall | `SYS_fileport_makeport` / `makefd` | `430` / `431` | `#434` `fileglob` <-> `IKOT_FILEPORT` 零拷贝跨进程传递 |
| BSD Syscall | `SYS_guarded_open_np` / `close` / `change` / `write` | `441` / `442` / `444` / `485` | `#434` 64 位守卫文件句柄创建、保护写、动态轮换与销毁 |
| Mach Trap | `_kernelrpc_mach_vm_deallocate` / `protect` | `-12` / `-14` | `#429`–`#434` `dlclose()` 段卸载与严格 `W^X` 页权限切换 |
| Mach Trap | `_kernelrpc_mach_port_construct` / `destruct` | `-24` / `-25` | `#433`–`#434` 严格守卫 Mach 服务端口（`0x31`）生命周期 |
| Mach Trap | `task_for_pid` / `pid_for_task` / `swtch_pri` | `-45` / `-46` / `-59` | `#432`–`#434` 跨进程调试任务端口获取与多核让出调度 |
| Mach MIG | `host_info` / `task_threads` / `task_info` | `200` / `3402` / `3405` | `#430`–`#434` 四核主机统计、线程枚举与 `TASK_DYLD_INFO (17)` |
| Mach MIG | `task_get_special_port` / `set_special_port` | `3409` / `3410` | `#428`–`#434` `TASK_BOOTSTRAP_PORT (4)` 服务注册与发现 |
| BSD Syscall | `SYS_kdebug_trace` / `SYS_work_interval_ctl` | `180` / `499` | `#436` 四核 `os_signpost` 打点与 `IKOT_WORK_INTERVAL` 创建/命名/加入/截止通知 |
| Mach Trap | `mach_timebase_info_trap` / `mach_wait_until_trap` | `-89` / `-90` | `#436` 19.2 MHz 时间基准比例读取（`125/24`）与 64 位绝对时间截止点休眠 |
| Mach Trap | `mk_timer_create` / `destroy` / `arm` / `cancel` / `arm_leeway` | `-91`..`-95` | `#437` `IKOT_TIMER` 硬件定时器创建、截止武装、取消回读与 `MK_TIMER_CRITICAL` 宽限调度 |
| BSD Syscall | `SYS_ledger` / `SYS_coalition` / `SYS_coalition_info` / `SYS_bsdthread_ctl` | `373` / `458` / `459` / `478` | `#437` 内核 `cpu_time` 账本审计、双类型进程联盟生命周期与四核 QoS 并行度/覆盖控制 |
| Mach MIG | `mach_eventlink_create` / `destroy` / `associate` / `disassociate` | `716200`..`716203` | `#438` `IKOT_EVENTLINK` 双端端口对创建、实时线程绑定、解绑与销毁 |
| BSD Syscall | `SYS_mach_eventlink_signal` / `wait_until` / `signal_wait_until` | `496` / `497` / `498` | `#438` 零消息分配跨进程实时线程直接交接（9 字寄存器+栈传参、56 位计数+高 8 位错误码） |
| BSD Syscall | `SYS_memorystatus_control` / `get_level` / `available_memory` | `440` / `453` / `534` | `#438` `RunningBoard` 受管标记、Jetsam 优先级断言带（`100`）与进程剩余内存上限查询 |
| BSD Syscall | `SYS_terminate_with_payload` / `abort_with_payload` / `os_fault_with_payload` | `520` / `521` / `529` | `#438` 结构化 `os_reason` / `kcdata`（`0x53A20900`）退出原因注入与僵尸态 `proc_info`（`24`/`25`）解析 |
| Mach MIG | `mach_vm_read_overwrite` / `map` / `remap` / `region` | `4808` / `4811` / `4813` / `4816` | `#429`–`#436` 跨进程动态镜像表读取与零拷贝共享内存映射 |

- **`os_unfair_lock`（`UL_UNFAIR_LOCK = 2`）、`kevent64 (369)` 与 SMR 机器凭证 / 审计尾帧（`#435`）**：
  - `mach_thread_self (-27)` 返回低两位恒为 `0x3` 的端口名；`os_unfair_lock` 无竞争锁字直存该端口名（最低位 `1` 表示无等待者），竞争者通过原子清除最低位（`cur & ~1u`）进入 `SYS_ulock_wait (515, UL_UNFAIR_LOCK)`，内核 `ipc_entry_name_mask` 按位或 `0x3` 还原拥有者线程并激活 `TURNSTILE_ULOCK` 优先级继承；解锁若旧值最低位为 `0` 则调用 `SYS_ulock_wake (516, UL_UNFAIR_LOCK)`。
  - `struct kevent64_s`（`48 B`）在 32 位 ARM 下全字段天然 8 字节对齐；监听端口集 `EVFILT_MACHPORT (-8)` 若未立即取空消息须配 `EV_ONESHOT (0x0010)` 或 `EV_DISPATCH` 防止电平触发空转。
  - `host_create_mach_voucher_trap (-70)` / `mach_voucher_extract_attr_recipe_trap (-72)` 需同时在 `osfmk/ipc/ipc_voucher.{h,c}` 开启 `MACH_VOUCHER_ATTR_KEY_NUM = 8` 与 `user_data_manager`；跨进程接收 `msgh_voucher_port` 时接收端 `mach_msg` `option` 必须显式包含 `MACH_RCV_VOUCHER (0x0800)`，附加 `MACH_RCV_TRAILER_ELEMENTS(MACH_RCV_TRAILER_AUDIT) (3 << 24)` 可在 `(uint8_t *)&msg + msg.msgh_size` 处获得内核签发的 `52 B` `mach_msg_audit_trailer_t`。

- **四核 `kdebug` / `os_signpost`、`SYS_work_interval_ctl (499)`、全核 PL0 `CNTPCT` 与 32 位 `mach_ool_desc32`（`#436`）**：
  - **`kdebug` 32 位 ABI**：在 `!__LP64__ && !__arm64__` 下 `sizeof(kd_buf) == 32 B`（`timestamp` `8 B` + `arg1..arg5` 各 `4 B` + `debugid` `4 B`），CPU 核心编号（`0..3`）直接编码在 `timestamp >> 56` 高 8 位，`arg5` 恒为内核 `thread_tid`。`sysctl {CTL_KERN=1, KERN_KDEBUG=24, KERN_KDREADTR=10}` 输入 `*oldlenp` 为缓冲区**字节数**，返回时内核将其改写为合并输出的 **`kd_buf` 记录条数**（切勿再次除以 `32`）。注意 `osfmk/kperf/kperf.h` 将 `kperf_kdebug_active` 与 `kperf_on_cpu_active` 声明为 `extern boolean_t` 全局变量（而非函数），在 `port_stubs.c` 中必须定义为 `.bss` 零值 `int` 变量，避免读取 `.text` 机器码字导致非零误触发。
  - **`SYS_work_interval_ctl = 499`（`bsd/kern/sys_work_interval.c`）**：`struct work_interval_ctl_args` 在 `!__LP64__` 下于 `operation`（`+0`）与 `uint64_t work_interval_id`（`+8`）之间存在 4 字节对齐空洞，内核侧须按 5 个 32 位寄存器字 `uap_w[0..4]` 解包；`WORK_INTERVAL_OPERATION_SET_NAME (10)` 必须在任何线程 `JOIN (5)` 前调用；`IKOT_WORK_INTERVAL` 发送权可跨进程通过 Mach 消息传递并由外部进程 `GET_FLAGS (9)` 与 `JOIN (5)` 加入同一内核 `thread_group`（传入 `port_name = 0` 退出），而 `NOTIFY (3)` 仅允许创建任务中已加入该区间的线程发起。
  - **全四核 PL0 `mach_absolute_time`**：`osfmk/arm/tlb.h` 定义的是 `__ARM_TIME_TIMEBASE_ONLY__` 而非 `__ARM_TIME__`，故在 `osfmk/arm/cpu.c` 的全核入口 `cpu_timebase_init()` 中统一置位 `CNTKCTL |= 0x3`（`PL0PCTEN | PL0VCTEN`），使四核用户态均可直接通过 `isb; mrrc p15, 0, lo, hi, c14` 零系统调用读取单调递增的 64 位物理计数器并配合 `mach_wait_until_trap (-90)` 精确休眠。
  - **32 位 `mach_msg_ool_descriptor32_t` 偏移**：`address` 在 `+0`（`4 B`），**`size` 在 `+4`（`4 B`）**，`deallocate/copy/pad1/type` 在 `+8..+11`（与 64 位描述符 `size` 在末尾的顺序相反）。

- **`CFRunLoop` / `IKOT_TIMER`（`-91..-95`）、进程联盟（`458`/`459`）与 `SYS_ledger (373)` / `SYS_bsdthread_ctl (478)`（`#437`）**：
  - **32 位 `mk_timer` 陷阱无空洞解包（`osfmk/kern/mk_timer.c`）**：32 位 ARM 下 `MACH_TRAP_TABLE_ENTRY_SIZE_NUM == 8`（`locore.s:665`），`args` 直接指向未重排的 `arm_saved_state_t.r[0]`；`mk_timer_arm_trap (-93)` 必须按 3 个寄存器字 `w[0..2]` 解包 `name` 与 64 位 `expire_time`，`mk_timer_arm_leeway_trap (-95)` 必须按 7 个寄存器字 `w[0..6]` 解包 `name`、`mk_timer_flags`、`expire_time` 与 `mk_leeway`（规避编译器结构体 8 字节对齐空洞）。
  - **进程联盟与 `posix_spawn (244)` 联盟注入**：`kern_exec.c:3901` 校验 `if (imgp->ip_px_sa == NULL || !px_args.coal_info) goto do_fork1;`，因此使用 `user32__posix_spawn_args_desc.coal_info`（`coal_size = 48`）将子进程直接派生入 `[COALITION_TYPE_RESOURCE, COALITION_TYPE_JETSAM]` 时，**必须同时提供非空 `attrp`（`attr_size = 188`）**；且在执行 `COALITION_OP_REAP (3)` 回收已终止联盟前，必须先 `mach_port_deallocate` 释放任何通过 `task_for_pid` 持有的子任务发送权，使联盟活跃引用计数归零。
  - **内核账本 `SYS_ledger (373)` 与 `SYS_bsdthread_ctl (478)`**：`LEDGER_TEMPLATE_INFO (2)` 每项 `ledger_template_info` 为 `96 B`（`lti_name[32]`、`lti_group[32]`、`lti_units[32]`），`LEDGER_ENTRY_INFO (1)` 每项 `ledger_entry_info` 为 `56 B`（`lei_balance`、`lei_credit` 等 7 个 `int64_t`）；`BSDTHREAD_CTL_QOS_MAX_PARALLELISM (0x700)` 在四核 Cortex-A7 上对 `THREAD_QOS_USER_INITIATED (5)` 返回 `4`。

- **实时 `mach_eventlink`（`MIG 716200..716203` + `496..498`）、`Jetsam`（`440`/`453`/`534`）与 `os_reason` / `kcdata`（`520` + `proc_info 24/25`）（`#438`）**：
  - **32 位 7+N 字系统调用用户栈溢出约定（`bsd/dev/arm/systemcalls.c:444`）**：32 位 ARM 内核在 `r12 != 0` 直接系统调用下从 `r0..r6` 读取前 `7` 个 32 位字（`28 B`），超出部分从 **`regs->sp + 7 * sizeof(int)`（即 `svc #0x80` 时刻的 `[sp + 28]`）** 处 `copyin`。因此 `9` 字系统调用（如 `498` `mach_eventlink_signal_wait_until` 与 `520` `terminate_with_payload`，`sy_arg_bytes = 36`）在用户态裸汇编桩入口执行 `push {r4, r5, r6}`（`sp -= 12`）后，原调用栈上的第 8、9 个参数字天然对齐到 `[sp + 28]` 与 `[sp + 32]`；同时必须在 `bsd/kern/sys_eventlink.c`、`bsd/kern/kern_sig.c` 与 `bsd/kern/kern_exit.c` 中对 `!__LP64__` 按无空洞 `uint32_t *w` 数组还原 64 位字段。
  - **`IKOT_EVENTLINK` 无发送者通知（`ipc_eventlink_no_senders`）生命周期注意**：`mach_eventlink_create` 为双端端口均注册了 `IPC_KOBJECT_ALLOC_NSREQUEST`，一旦任一端端口的最后一个发送权被 `mach_port_deallocate` 释放，内核立即触发 `ipc_eventlink_destroy_internal` 将整条事件链路置为 `KERN_TERMINATED`；故跨进程协作时子进程在 `mach_eventlink_disassociate` 后须保持其发送权存活，直至父进程完成父端 `disassociate` 与显式 `mach_eventlink_destroy` 后再行释放。
  - **`Jetsam` 状态位与 `os_proc_available_memory (534)`**：`memorystatus_priority_entry_t.state` 中 `kMemorystatusAssertion` 掩码为 `0x40`（`0x08` 为 `kMemorystatusTracked`，对 `P_MEMSTAT_MANAGED` 受管应用默认关闭）；进程经 `MEMORYSTATUS_CMD_SET_PROCESS_IS_MANAGED (16)` 标记受管并设置 `memlimit_active` 后，`SYS_memorystatus_available_memory (534)` 返回 `(memlimit_mb << 20) - phys_footprint`。
