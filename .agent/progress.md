# MSM8909 / Ctyon A3+ XNU-10063.141.1 实机演进与里程碑验收全集

> **永久最高工程纪律（尽量不要我进行手动重启操作）**：全程严守非持久化 `fastboot boot`、硬件外设只读与 AP 看门狗约 25–30 秒自动回退 `lk2nd` `fastboot` 闭环。
> **文档编排说明**：
> - 全局硬件环境、65 页 `mockfs` 布局与 `#425`–`#436` 验证镜像总表请参阅同目录 `context.md`；
> - 内核修改文件地图与 32 位 `armv7k` 系统调用/Mach/MIG ABI 手册请参阅 `architecture-and-abi.md`；
> - 本文件上半部分（第 1 节起）按逆序记录 `#420` 及更早期底层带起里程碑，**文末追加章节按正序完整记录 `#421` 至最新 `#436` 大里程碑实机验收记录**（可直接跳转文末查阅 `#431`–`#436`）。

## #420 ★★★ BIG MILESTONE COMPLETED — 完整可写 /tmp 目录树（mkdir/rmdir/rename）与标准 POSIX /dev/null、/dev/zero 实机验收 (2026-12-05)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: dc65b1e6e7701ae3ebe9f09954c2a28e6e15be2769f50da46975432e5875335e`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），严格只读访问 eMMC/TLMM/PMIC，15s 自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2984）**：
  - **标准 POSIX `/dev/null` 与 `/dev/zero` 字符设备**：
    - `/dev/null`（主设备号 3、次设备号 2）：写入 2 字节返回 `2`、读取返回 `0`（EOF）；
    - `/dev/zero`（主设备号 3、次设备号 3）：读取 4 字节全部清零（`0x00000000`）；
    - 实机输出 **`CON:DEV_NULL_ZERO_OK!`**。
  - **可写 `/tmp` 完整嵌套目录树与重命名闭环（`mkdir` / `create` / `write` / `rename` / `read` / `unlink` / `rmdir`）**：
    - `SYS_mkdir(136)("/tmp/d", 0755)` -> `open("/tmp/d/a", O_CREAT|O_RDWR, 0644)` + `write("HI", 2)` -> `SYS_rename(128)("/tmp/d/a", "/tmp/d/b")` -> `open("/tmp/d/b")` + `read` 校验 `"HI"` -> `unlink("/tmp/d/b")` -> `SYS_rmdir(137)("/tmp/d")` -> 重开 `/tmp/d` 确认 `ENOENT (2)`；
    - 实机输出 **`CON:TMPFS_DIR_REN_OK!`**。
  - **全套 #414–#419 回归 100% 保持通过**：
    - 末尾输出：`EXIT:00000042`、`CON:TMP_EXEC_WAIT_OK!`、`CON:DEV_NULL_ZERO_OK!`、`CON:TMPFS_DIR_REN_OK!`、`EXIT:0000002c`；
    - 硬件计数：`PS_cpu = 0x50530003`、`onl_mask = 0x0e`、`processor_avail_count = 4`、`real_ncpus = 4`、`sgi3_sent = sgi3_recv = 0x18 (24)`、`sgi3_tgt_mask = sgi3_recv_mask = 0xf`、`EXT4_PAGEIN = 0x50470001`、`FB0_WRITES = 0x46420007`、`INPUT0_READS = 0x494e0001`、`EXT4_RL = 0x524c0007`、`TMP_PAGEIN = 0x54500001`、`PM_RC = 0x504d0000`、`TOTAL_IRQ = 0x60e`、`CPU0..3 irq_cnt = [0x5e3, 0x17, 0x0c, 0x08]`、`PANEL_USR = 0x504c0014`（20 行用户态输出至 LCD）。
- **关键工程实现与代码清理（#420）**：
  1. **可写 `/tmp` 层级目录树与重命名（`bsd/miscfs/mockfs/mockfs_vnops.c`）**：在 `mockfs_tmp_entry` 新增 `is_dir` 与 `parent_slot`，实现 SMP 安全的 `mockfs_mkdir`、`mockfs_rmdir`（校验非空返回 `ENOTEMPTY`）与 `mockfs_rename`（支持同/跨目录重命名与目标覆盖回收），更新 `mockfs_lookup` 放行 `RENAME` 并按父目录过滤 `mockfs_readdir`。
  2. **原生主设备号 3 `/dev/null` 与 `/dev/zero` 驱动（`bsd/kern/bsd_init.c`）**：将 `arm_mm_cdevsw` 挂载至 XNU `devfs` 原生主设备号 3（次设备号 2 为 `null`、3 为 `zero`），避免重复 `devfs_make_node` 碰撞。
  3. **内核代码清理（`bsd/kern/kern_exec.c`）**：移除 `#419` 排查期临时诊断写入，保持 `kern_exec.c` 整洁。

## #419 ★★★ BIG MILESTONE COMPLETED — 可写内存 /tmp 动态落地 Mach-O 并 execve 原生执行全链路实机验收 + copywithin 根因修复 (2026-12-05)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: 3520f57cf3e53a634f80d725473ae333876211f70b9d228f028c4b75b2e0eaad`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），严格只读访问 eMMC/TLMM/PMIC，15s 自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2972）**：
  - **PL0 动态写入可写 `/tmp/run`（`0755`）并 `fork()` + `execve()` 原生运行新 Mach-O 二进制**：
    - PID 1 从 `/sbin/launchd` 逐块读取 16,384 字节动态写入 `/tmp/run`（`mockfs_tmp_exec_buf @ 0x81544000`，DRAM 实测 `0xfeedface / 0xc / 0xc / 0x2`），随后 `fork()` 子进程调用 `SYS_execve(0x3b)` 启动 `/tmp/run TMP_EXEC`；
    - `mockfs_fsnode_vnode()` 通过 `pager_map_to_phys_contiguous` 将 `0x81544000` 接入 UBC（**`PM_RC = 0x504d0000`**），`exec_mach_imgact()` + `exec_copyout_strings()` 返回 `err = 0`；
    - 新进程在真机上执行 `argv[1] == "TMP_EXEC"` 分支输出 **`CON:TMP_EXEC_OK!`** 并以 **`EXIT:00000042`** 正常退出；
    - 父进程 `wait4()` 精准回收 `WEXITSTATUS == 0x42`、`unlink("/tmp/run")` 并输出 **`CON:TMP_EXEC_WAIT_OK!`**，随后 **`EXIT:0000002c`** 收尾。
  - **全套 #414–#418 回归 100% 保持通过**：
    - 硬件计数：`PS_cpu = 0x50530003`、`onl_mask = 0x0e`、`processor_avail_count = 4`、`real_ncpus = 4`、`sgi3_sent = sgi3_recv = 0x18 (24)`、`sgi3_tgt_mask = sgi3_recv_mask = 0xf`、`EXT4_PAGEIN = 0x50470001`、`FB0_WRITES = 0x46420007`、`INPUT0_READS = 0x494e0001`、`EXT4_RL = 0x524c0007`、`TMP_PAGEIN = 0x54500001`、`PM_RC = 0x504d0000`、`TOTAL_IRQ = 0x611`、`CPU0..3 irq_cnt = [0x5e6, 0x17, 0x0c, 0x08]`、`PANEL_USR = 0x504c0013`（19 行用户态输出至 LCD）。
- **关键工程实现与内核根因修复（#419）**：
  1. **修复 `copywithin()` 空桩导致 `exec_copyout_strings` 失败（`osfmk/arm/port_stubs.c`）**：通过 `badtoolate` 原因码 `0x30020006`（`EXEC_EXIT_REASON_COPYOUT_STRINGS = 6`）定位出 `copywithin()` 原为空桩并返回随机脏值 `r0`，导致 `execve` 在整理参数区后以 `SIGKILL(9)` 强杀新进程；实现真实支持区间重叠的 `int copywithin(void *src, void *dst, unsigned int count)`（返回 `0`）彻底根治。
  2. **可写 `/tmp` 升级 16KB 动态缓冲 + 可执行物理连续映射（`bsd/miscfs/mockfs/{mockfs_vnops.c, mockfs_fsnode.c}`）**：普通 `/tmp` 文件改用 `kalloc_data(16384)` 按需分配（零 `.bss` 膨胀，`unlink` 时 `kfree_data` 回收），带执行权限位（`mode & 0111`）的 `/tmp` 文件使用 4KB 对齐物理连续缓冲 `mockfs_tmp_exec_buf[16384]` 并在 `mockfs_fsnode_vnode()` 经 `pager_map_to_phys_contiguous` 接入 UBC。
  3. **PL0 全链路验证（`/tmp/launchd_c.c` -> `bsd/kern/bsd_init.c` 行 1501）**：保持 13,092 B（`<= 16 KB`）与零 NEON，完整验收动态写入 Mach-O、`fork`/`execve`、`wait4` 与 `unlink` 闭环。

## #418 ★★★ BIG MILESTONE COMPLETED — 可写内存 /tmp VM 按需缺页映射（mmap）与实时只读硬件按键输入设备 /dev/input0 首启实机验收 (2026-12-05)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: ab58560fbdd277bfdca357be2d17fe2634dd5a449df0a0c172448d580d345454`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），严格只读访问 eMMC/TLMM/PMIC，15s 自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2930）**：
  - **PL0 可写 `/tmp` 文件 VM 按需缺页映射闭环（`create` -> `write` -> `mmap` -> `vm_fault` -> `mockfs_pagein` -> `munmap` -> `unlink`）**：
    - 在 `/tmp/x` 动态创建并写入 `"TMP_OK"`（同步更新 `ubc_setsize`），重开后经 `SYS_mmap(197)` 映射至用户态虚址并直接解引用触发真实缺页换入，硬件计数 **`TMP_PAGEIN = 0x54500001`**；
    - 用户态从映射页直接校验 `"TMP_OK"`、`SYS_munmap(73)` 解除映射并 `unlink("/tmp/x")` 后重开确认 `ENOENT (2)`，实机输出 **`CON:TMPFS_MMAP_OK!`**。
  - **PL0 实时只读硬件按键输入设备 `/dev/input0`**：
    - `open("/dev/input0", O_RDONLY)` + `read(16)` 实时采样 MSM8909 TLMM 按键引脚电平（pins 90..95 + 0..15）、PM8909 状态与 ARMv7 Generic Timer `CNTPCT` 时间戳，校验魔数 `0x504e494b`（`"KINP"`）与实时计数器非零；
    - 硬件计数 **`INPUT0_READS = 0x494e0001`**，实机输出 **`CON:INPUT0_OK!`**。
  - **全套 #414 四核 SMP + #415 ext4 VFS + #416 mmap & /dev/fb0 + #417 readlink 回归 100% 保持通过**：
    - 用户态：`CON:SMP4_PL0=0000000f`、`CON:SMP_SCHED_OK!`、`EXIT:00000055`、`CON:C_MACHO_ALL_OK!`、`EXIT:000000dd`、`CON:EXT4_LS=20 lost+found,app,bin,build.prop`、`CON:EXT4_PROP=ro.product.model=Ctyon-A3+`、`CON:EXT4_VFS_OK!`、`CON:EXT4_SUBDIR_OK!`、`CON:EXT4_MMAP_OK!`、`CON:FB0_INFO=MSM8909-ST7789 240x320 RGB565`、`CON:FB0_DEV_OK!`、`CON:toolbox`、`CON:TMPFS_MMAP_OK!`、`CON:INPUT0_OK!`、`EXIT:0000002c`；
    - 硬件计数：`PS_cpu = 0x50530003`、`onl_mask = 0x0e`、`processor_avail_count = 4`、`real_ncpus = 4`、`sgi3_sent = sgi3_recv = 0x1b (27)`、`sgi3_tgt_mask = sgi3_recv_mask = 0xf`、`EXT4_PAGEIN = 0x50470001`、`FB0_WRITES = 0x46420001`、`EXT4_RL = 0x524c0007`、`TMP_PAGEIN = 0x54500001`、`INPUT0_READS = 0x494e0001`、`TOTAL_IRQ = 0x612`、`CPU0..3 irq_cnt = [0x5e8, 0x18, 0x0b, 0x07]`、`PANEL_USR = 0x504c0011`（17 行用户态输出至 LCD）。
- **关键工程实现清单（#418）**：
  1. **只读实时按键采样驱动（`osfmk/arm/msm8909_gic.c` + `bsd/kern/bsd_init.c`）**：持久化只读 `msm8909_tlmm_va` 映射并导出 `msm8909_input_sample(uint32_t out[4])`（返回 `"KINP"` + 实时 TLMM 电平 + PM8909 状态 + `CNTPCT` 并记录 `INPUT0_READS @ 0x82f80740`），在 `arm_register_console_dev()` 注册 `/dev/input0`（`0444`）。
  2. **`/tmp` 文件 VM 按需缺页支持（`bsd/miscfs/mockfs/mockfs_vnops.c`）**：在 `mockfs_write()` 写入后调用 `ubc_setsize(vp, new_sz)`，并在 `mockfs_pagein()` 新增 `MOCKFS_TMP_FILE` 分支（经 UPL 映射 + `mockfs_mnt_mtx` 加锁拷贝 + 提交，记录 `TMP_PAGEIN @ 0x82f80748`）。
  3. **PL0 用户态全链路验证（`/tmp/launchd_c.c` -> `bsd/kern/bsd_init.c` 行 1501）**：保持 13,068 B（`<= 16 KB`）与零 NEON，首启 100% 通过。

## #417 ★★★ BIG MILESTONE COMPLETED — 真实 eMMC ext4 符号链接（VLNK/readlink）与可写内存 /tmp VFS 全链路实机验收 (2026-12-05)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: 681cbefee29c25a0f80180bad49443864c9935998f9aa6deaa8b3e867a299712`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），严格只读访问 eMMC，自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2920 / k2923）**：
  - **PL0 可写内存 `/tmp` VFS 全生命周期闭环（`create` / `write` / `read` / `setattr` / `readdir` / `unlink`）**：
    - `open("/tmp/x", O_RDWR|O_CREAT|O_TRUNC, 0644)` 返回 `err=0, fd=1` -> `write(1, "TMP_OK", 6)` 返回 `6` -> `close(1)` -> `open("/tmp/x", O_RDONLY)` -> `read(1, 6)` 校验 `"TMP_OK"` -> `unlink("/tmp/x")`（`SYS_unlink=10`）返回 `0` -> 重开 `/tmp/x` 返回 `ENOENT (2)`；
    - 实机输出 **`CON:TMPFS_RW_OK!`**，而根文件系统与 eMMC `/system` 继续由 VFS 回调层严格拦截写入（返回 `EROFS`）。
  - **PL0 真实 eMMC `ext4` 符号链接解析（`VLNK` + `mockfs_readlink`）**：
    - `SYS_readlink(58)` 读取真实 eMMC `/system/bin/ls` 内联快速符号链接，实机输出 **`CON:toolbox`**，硬件标志 **`EXT4_RL = 0x524c0007`**（7 字节）。
  - **全套 #414 四核 SMP + #415 ext4 VFS + #416 mmap & /dev/fb0 回归 100% 保持通过**：
    - 用户态：`CON:SMP4_PL0=0000000f`、`CON:SMP_SCHED_OK!`、`EXIT:00000055`、`CON:C_MACHO_ALL_OK!`、`EXIT:000000dd`、`CON:EXT4_LS=20 lost+found,app,bin,build.prop`、`CON:EXT4_PROP=ro.product.model=Ctyon-A3+`、`CON:EXT4_VFS_OK!`、`CON:EXT4_SUBDIR_OK!`、`CON:EXT4_MMAP_OK!`、`CON:FB0_INFO=MSM8909-ST7789 240x320 RGB565`、`CON:FB0_DEV_OK!`、`CON:toolbox`、`CON:TMPFS_RW_OK!`、`EXIT:0000002c`；
    - 硬件计数：`PS_cpu = 0x50530003`、`onl_mask = 0x0e`、`processor_avail_count = 4`、`real_ncpus = 4`、`sgi3_sent = sgi3_recv = 0x1b (27)`、`sgi3_tgt_mask = sgi3_recv_mask = 0xf`、`EXT4_PAGEIN = 0x50470001`、`FB0_WRITES = 0x46420001`（已迁至无冲突地址 `0x82f80738`）、`TOTAL_IRQ = 0x8e4`、`CPU0..3 irq_cnt = [0x8b7, 0x19, 0x0c, 0x08]`、`PANEL_USR = 0x504c0010`（16 行用户态输出至 LCD）。
- **关键工程实现与缺陷修复清单（#417）**：
  1. **只读 `ext4` 符号链接后端（`osfmk/arm/msm8909_emmc.c`）**：新增 `msm8909_ext4_readlink()`（支持 `<=60B` 内联快速符号链接与 extent 慢速符号链接），并修复 `msm8909_ext4_init()` 在持自旋锁前先调用 `msm8909_emmc_init()`，彻底消除未先打开 `/dev/rdisk0` 时首次访问 `/system` 的死锁隐患。
  2. **SMP 安全内存可写 `/tmp` 与 `VLNK` 接入（`bsd/miscfs/mockfs/{mockfs_fsnode.h, mockfs_fsnode.c, mockfs_vfsops.c, mockfs_vnops.c}`）**：新增 `MOCKFS_EXT4_LNK`/`MOCKFS_TMP_DIR`/`MOCKFS_TMP_FILE` 节点类型、`mockfs_create`/`mockfs_setattr`/`mockfs_write`/`mockfs_remove`/`mockfs_readlink` 回调与 `mockfs_readdir` 的 `/tmp` 枚举；在 `mockfs_mountroot()` 清除 `MNT_RDONLY` 并由各写回调严格限定仅 `/tmp` 允许修改；修复 `mockfs_lookup` 对 `CREATE/DELETE` 放行与 `mockfs_fsnode_create` 类型白名单。
  3. **诊断地址清理（`osfmk/arm/msm8909_spi.c`）**：将 `FB0_WRITES` 从 `0x82f80730`（原 GIC 计数器）迁至独立地址 `0x82f80738`。

## #416 ★★★ BIG MILESTONE COMPLETED — 真实 eMMC ext4 VM 按需缺页映射（mmap）与 /dev/fb0 硬件帧缓冲设备实机验收 (2026-12-04)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: c8c551a9e6057f8981029dabbbc906c93d477f53d5fe3d524a4c955c7adf48ba`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），严格只读访问 eMMC，15s 自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2852）**：
  - **PL0 `mmap()` 真实 eMMC `ext4` 按需缺页换入（`vm_fault` -> `vnode_pager` -> `mockfs_pagein` -> eMMC）**：
    - `SYS_mmap(197)` 将 `/system/build.prop` 映射至用户态虚拟地址 `0x0000b000`（8192 字节，`PROT_READ | MAP_PRIVATE`）；
    - 用户态直接解引用触发真实 ARMv7 缺页异常，内核通过 `ubc_upl_map` + `msm8909_ext4_read` + `ubc_upl_commit_range` 从真实 eMMC 换入物理页，记录硬件标志 **`EXT4_PAGEIN = 0x50470001`**；
    - 用户态直接从映射虚拟内存校验 `Ctyon` 并 `SYS_munmap(73)` 解除映射，实机输出 **`CON:EXT4_MMAP_OK!`**。
  - **PL0 `/dev/fb0` ST7789 硬件帧缓冲字符设备（SMP 安全）**：
    - `open("/dev/fb0", O_RDWR)` + `read()` 实机输出 **`CON:FB0_INFO=MSM8909-ST7789 240x320 RGB565`**；
    - `write()` 写入 6 字节矩形绘图命令 `{y0=310, y1=319, color=0x07FF}` 直接驱动 ST7789 LCD 绘制青色状态条，记录硬件标志 **`FB0_WRITES = 0x46420001`**，实机输出 **`CON:FB0_DEV_OK!`**。
  - **全套 #414 四核 SMP + #415 ext4 VFS 回归 100% 保持通过**：
    - 用户态：`CON:SMP4_PL0=0000000f`、`CON:SMP_SCHED_OK!`、`EXIT:00000055`、`CON:C_MACHO_ALL_OK!`、`EXIT:000000dd`、`CON:EXT4_LS=20 lost+found,app,bin,build.prop`、`CON:EXT4_PROP=ro.product.model=Ctyon-A3+`、`CON:EXT4_VFS_OK!`、`CON:EXT4_SUBDIR_OK!`、`EXIT:0000002c`；
    - 四核硬件计数：`PS_cpu = 0x50530003`、`onl_mask = 0x0e`、`processor_avail_count = 4`、`real_ncpus = 4`、`sgi3_sent = sgi3_recv = 0x1b (27)`、`sgi3_tgt_mask = sgi3_recv_mask = 0xf`、`TOTAL_IRQ = 0x358`、`CPU0..3 irq_cnt = [0x32f, 0x17, 0x0b, 0x07]`、`PANEL_USR = 0x504c000f`（15 行用户态输出实时显示于 LCD）。
- **关键工程实现清单（#416）**：
  1. **`mockfs_pagein()` 支持 `MOCKFS_EXT4_REG` 按需缺页（`bsd/miscfs/mockfs/mockfs_vnops.c`）**：在 `mockfs_memory_backed` panic 判定之前拦截 `MOCKFS_EXT4_REG`，支持复用调用方 UPL 或通过 `ubc_create_upl_kernel` 创建 UPL，经 `ubc_upl_map` + `msm8909_ext4_read` + 尾字节清零 + `ubc_upl_unmap` + `ubc_upl_commit_range` 完成零拷贝换页，并记录 `EXT4_PAGEIN`（`0x82f80734`）。
  2. **SMP 安全 `/dev/fb0` 帧缓冲字符设备（`osfmk/arm/msm8909_spi.c` + `bsd/kern/bsd_init.c`）**：提升 `panel_lock` 为文件级自旋锁与 `msm8909_panel_usr_line()` 共享并发保护，新增 `msm8909_fb_rect(y0, y1, color)`（屏蔽 GIC SPI 131 并记录 `FB0_WRITES @ 0x82f80730`），在 `arm_register_console_dev()` 注册 `/dev/fb0`（`0666`）提供 `read` 几何信息与 `write` 矩形绘图。
  3. **PL0 用户态全链路验证（`/tmp/launchd_c.c` -> `bsd/kern/bsd_init.c` 行 1477）**：以 `-Os` 编译保持 13,044 B（`<= 16 KB`）与零 NEON，完成 `mmap`/`munmap` 缺页读取与 `/dev/fb0` 读写绘图验收。

## #415 ★★★ BIG MILESTONE COMPLETED — 真实 eMMC 只读 ext4 VFS 挂载（/system）与 PL0 POSIX 全链路实机验收 (2026-12-04)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: 41409df96af579c1388bb9f46792b68eecc69f5ddd9ed542c19f9f4767ba9e02`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），严格只读访问 eMMC，14s 自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2834 / k2835 / k2837）**：
  - **PL0 POSIX 目录枚举（`open("/system")` + `getdirentries()`）**：实机输出 **`CON:EXT4_LS=20 lost+found,app,bin,build.prop`**（从真实 eMMC `system` ext4 分区 LBA `0x70c60` 根目录实时枚举 20 个目录项）。
  - **PL0 POSIX 文件读取（`open("/system/build.prop")` + `read()`）**：实机输出 **`CON:EXT4_PROP=ro.product.model=Ctyon-A3+`** 与 **`CON:EXT4_VFS_OK!`**（经 XNU VFS `mockfs_lookup` -> `mockfs_getattr` -> `mockfs_read` -> `msm8909_ext4_read` -> eMMC 真实读取设备属性）。
  - **PL0 POSIX 多级子目录解析与读取（`open("/system/etc/hosts")` + `read()`）**：实机输出 **`CON:EXT4_SUBDIR_OK!`**（验证嵌套目录查找与 extent 文件读取全链路）。
  - **全套 #414 四核 SMP 调度与多进程回归 100% 保持通过**：
    - `CON:C_PTHREAD_OK!`、`CON:SMP4_PL0=0000000f`、`CON:SMP_SCHED_OK!`、`EXIT:00000055`、`CON:C_MACHO_ALL_OK!`、`EXIT:000000dd`、`EXIT:0000002c`；
    - `PS_cpu = 0x50530003`、`ONL1..3 = 0x4f4e4c01..03`、`onl_mask = 0xe`、`processor_avail_count = 4`、`real_ncpus = 4`；
    - `sgi3_sent = sgi3_recv = 0x1a (26)`、`sgi3_tgt_mask = sgi3_recv_mask = 0xf`；
    - `TOTAL_IRQ = 0x2e5 (741)`、`CPU0..3 irq_cnt = [0x2c4, 0x14, 0x8, 0x5]`、`PANEL_USR = 0x504c000c`（12 行用户态输出实时显示于 ST7789 LCD）。
- **关键工程实现清单（#415）**：
  1. **SMP 安全只读 ext4 块层后端（`osfmk/arm/msm8909_emmc.c`）**：实现 `msm8909_ext4_init()`、`msm8909_ext4_stat()`、`msm8909_ext4_lookup()`、`msm8909_ext4_readdir()` 与 `msm8909_ext4_read()`，通过 `msm8909_ext4_lock` 串行化只读扇区访问（基于 `msm8909_emmc_read_sectors`），支持多块组 inode 定位、叶节点与多级索引 extent 树、稀疏洞零填充及 `DT_DIR/DT_REG/DT_LNK` 目录项类型映射。
  2. **XNU VFS `mockfs` 只读 ext4 挂接（`bsd/miscfs/mockfs/{mockfs_fsnode.h, mockfs_fsnode.c, mockfs_vnops.c}`）**：新增 `MOCKFS_EXT4_DIR` / `MOCKFS_EXT4_REG` 节点类型与 `ext4_ino`/`ext4_mode` 字段，并在 `mockfs_fsnode_drop_vnode()` 回收动态 ext4 节点；在根目录下暴露 `/system`（ext4 inode 2），补齐递归 `mockfs_lookup`、真实 `va_fileid/va_mode/va_total_size` 的 `mockfs_getattr`、直连 `msm8909_ext4_read` + `uiomove` 的 `mockfs_read` 以及标准 Darwin `struct dirent` 打包的 `mockfs_readdir`。
  3. **PL0 用户态全链路验证（`/tmp/launchd_c.c` -> `bsd/kern/bsd_init.c` 行 1444）**：在零 NEON、12,980 B（<= 16 KB）的 `/sbin/launchd` 内新增 `/system` `getdirentries`（syscall 196）、`/system/build.prop` 与 `/system/etc/hosts` POSIX 只读验证，首启即 100% 实机通过。

## #414 ★★★ BIG MILESTONE COMPLETED — 原生 XNU 四核 SMP 调度与 PL0 全四核并发实机验收 (2026-12-04)

- **验收镜像**：`/tmp/xnuloader10063/xnu-boot.img`（`sha256: bca072fa3634ebf879f227c0afb85d710ddaeec023b172b016665a4585fc8151`），非持久化 `fastboot boot` 实机验证于 Ctyon A3+（`dacbce4`，Qualcomm MSM8909 4x Cortex-A7），14s 自动返回 `lk2nd` fastboot。
- **核心硬件读回证据（k2821）**：
  - **四核全部接入 XNU 原生调度器**：`PS_cpu = 0x50530003`、`ONL1..3 = 0x4f4e4c01..03`、`onl_mask = 0xe`、`processor_avail_count = 4`、`real_ncpus = 4`。
  - **四核全向 GICv2 SGI 3 IPI 100% 送达**：`sgi3_sent = 0x1b (27)`、`sgi3_recv = 0x1b (27)`、`sgi3_tgt_mask = 0xf`、`sgi3_recv_mask = 0xf`（CPU0–CPU3 双向全覆盖）。
  - **四核均触发真实硬件中断与 WFI 低竞争休眠**：`TOTAL_IRQ = 0x60 (96)`，各核 `irq_cnt`：`CPU0 = 0x44 (68)`、`CPU1 = 0x12 (18)`、`CPU2 = 0x5 (5)`、`CPU3 = 0x5 (5)`；`cpu_idle[0..3] = [0x1a, 0xc, 0x2, 0x2]`。
  - **PL0 用户态全四核真实并发调度与迁移**：`/sbin/launchd` 并发拉起 3 个 `bsdthread_create` 工作线程并读取 `TPIDRURO & 3`，实机输出 **`CON:SMP4_PL0=0000000f`**（CPU0|CPU1|CPU2|CPU3 全部命中）与 **`CON:SMP_SCHED_OK!`**！
  - **全套用户态与外设回归零崩溃通过**：`CON:C-MACHO Darwin 23.5.0 SMP=4/4`、`CON:PM8909 RTC=273335`、`CON:GPT boot LBA=396384`、`CON:C_SIG_OK!`、`CON:C_PTHREAD_OK!`、`CON:C_MACHO_ALL_OK!`、`CON:XNU-10063 MSM8909 4xA7 Native SMP`、`CON:SYSINFO_BIN_OK!`、`CON:MULTIBIN_FS_OK!`、`PANEL_USR = 0x504c000b`（11 行实时输出至 ST7789 LCD）、`EXIT:0000002c`。
- **关键工程修复清单（#414 Phase 1 + Phase 2）**：
  1. **原生 PERCPU 槽位与基址同步**（`osfmk/arm/cpu.c`、`cpu_common.c`、`startup.c`、`machine_routines.c`）：修复 `cpu_data_alloc(FALSE)` 按 `0x3000` 步长分配 PERCPU 槽位，修正 `current_percpu_base()` 读取 `MPIDR & 3`，并在 `load_context`/`machine_stack_handoff`/`machine_switch_context` 中同步 `CpuDatap` 与 `pcpu_data_base`。
  2. **从核上线、异常向量与 VFP/NEON 协处理器初始化**（`osfmk/arm/msm8909_gic.c`、`startup.c`）：绕过 `ml_install_interrupt_handler` 挂死的 `initialize_screen`，从核对齐 CPU0（Port #354）使用 `VBAR = ExceptionVectorsBase` + `SCTLR.V=0`，补齐 `CPACR`（CP10/CP11 全权访问、清 `ASEDIS`/`D32DIS`）与 `FPEXC.EN = 0x40000000`，使能 `CNTV_CTL = 1`，并排空冷启动残留的 SGI 1/2。
  3. **四核拓扑与 `zpercpu_early_count = 4`**（`osfmk/arm/port_stubs.c`）：将 `ml_get_topology_info()` 与 `ml_early_cpu_max_number()` 升级为 4 核（`max_cpu_id = 3`），解决从核在 `zfree` 统计中按 `cpu_number() << 12` 访问未映射页的缺页异常。
  4. **四核 IPI 发送、WFI 休眠与异步外部中止保护**（`osfmk/arm/msm8909_gic.c`、`cpu.c`、`locore.s`、`machine_routines.c`）：四核清除 `SIGPdisabled`，`PE_cpu_signal` 补齐 Group 1 `NSATT`（bit 15），`cpu_idle()` 在 `!idle_enable` 与 `!SetIdlePop()` 路径下均执行受 `cpu_signal` 保护的 `dsb sy; wfi` 消除总线忙等，`fleh_irq` 内保持 `CPSR.A` 屏蔽并在 `sleh_abort` 中安全恢复 `fs = 0x16` 异步外部中止。
  5. **QUP5 SPI LCD 驱动 SMP 并发安全修复**（`osfmk/arm/msm8909_spi.c`）：在 `msm8909_panel_usr_line()` 入口关闭 GIC SPI 131（`MSM8909_IRQ_BLSP1_QUP5`）并加原子自旋锁串行化，彻底消除主核 QUP5 中断抢走从核轮询标志导致的多核 LCD 死等。

# 项目进度总览（2026-12-02）

## #414 — 原生四核 XNU SMP 调度器接入（4 核全上线 + 全栈用户态通过，2026-12-04）

- **状态**：四核原生 XNU 调度器上线已真机验证通过（镜像 `sha256: 58de1e675e054589e2dd1098adc71cae34497af70eccca0bacc260ed494b8df8`）；PL0 四核并发掩码验证与 `atomic_private_impl.h` 掩码收尾待下一轮完成。
- **核心架构突破与修复**：
  1. **原生 PERCPU 槽位对齐（`osfmk/arm/cpu.c`）**：修复 32-bit `cpu_data_alloc(FALSE)` 沿用动态 `kmem_alloc` 与桩 `cpu_processor_alloc` 导致 `PERCPU_GET_RELATIVE(processor, cpu_data, ...)` 越界数据中止的根因，改用 `cpu_data_startup_init()` 预留的 `percpu_base_cur` 连续每核槽位（步长 `0x3000`：`CPU1=0x83a99620`、`CPU2=0x83a9c620`、`CPU3=0x83a9f620`）。
  2. **每核基址与上下文切换同步（`osfmk/arm/cpu_common.c`、`osfmk/kern/startup.c`、`osfmk/arm/machine_routines.c`）**：修复 32-bit `current_percpu_base()` 始终返回 `0`（误取 CPU0 `master_processor`）的问题，改为按硬件 `MPIDR & 3` 返回 `other_percpu_base(cpu)`，并在 `load_context`、`machine_stack_handoff` 与 `machine_switch_context` 同步更新 `CpuDatap` 与 `pcpu_data_base`。
  3. **从核事件唤醒与全模式栈（`osfmk/arm/msm8909_gic.c`）**：从核等待循环改用 `wfe` 响应 `PE_cpu_start` 的 `dsb sy; sev` 硬件广播，并在进入 `arm_init_cpu()` 前补齐 FIQ/IRQ/ABT/UND 模式栈，移除 `GICD_SGIR` 误置的 `NSATT` 位。
  4. **回调包装与跨核原子锁（`osfmk/kern/machine.c`、`osfmk/arm/cpu_common.c`、`libkern/os/atomic_private_impl.h`）**：包装 `ml_broadcast_cpu_event`、`cpu_handle_xcall`、`cpu_idle_tickle` 与 `cpu_broadcast_xcall_simple_cbk` 规避 `armv7k blx r*`；实现基于 `LDREX/STREX` 的跨核原子临界区锁与 GICv2 SGI 3 `PE_cpu_signal` IPI。
- **真机硬件回读证据（`dacbce4`，非持久化 `fastboot boot`）**：
  - `processor_avail_count = 4`，`real_ncpus = 4`；
  - `CpuDataEntries[0..3]`：`0x814d3ba0` / `0x83a99620` / `0x83a9c620` / `0x83a9f620`；
  - 四核 `cpu_data_t.interrupt_handler`（`cdp+0xc4`）全部注册为 `0x810eee8b`（`msm8909_gic_irq_dispatch`）；
  - 完整用户态回归零崩溃通过：`CON:SYSINFO_BIN_OK!` -> `EXIT:00000077` -> `CON:MULTIBIN_FS_OK!` -> `EXIT:0000002c`（`PANEL_USR=0x504c0009`、`TOTAL_IRQ=0x2c`、19s 自动回落 fastboot）。
- **下一步衔接（`#414b` 收尾）**：
  - 排查最新一次全量编译（`sha256: 631931b3...`）在 `bsd_init` `session_alloc(kernproc)`（`0x5359b011`）处停滞的原因，随后完成 `/sbin/launchd` 中 4 核并发 `bsdthread_create` + PL0 `TPIDRURO & 3` 掩码（`SMP4_PL0` / `SMP_SCHED_OK!`）与每核上下文切换计数（`0x82f80a80..8c`）真机验证。

## 一、原厂 aboot Fastboot 命令修复（已完成固化）
- [x] 反汇编定位原厂 `aboot.bin` 全部关键符号与 ELF Hash Segment 校验逻辑。
- [x] 实现并编译补丁模块 `aboot_fb_restore.c`（注册 `boot` / `flash:` / `erase:` / `reboot` / `reboot-bootloader` / `continue` / `oem device-info` / `oem reboot-edl`）。
- [x] 非持久化内存测试（v1）：`getvar product=MSM8909`、`oem device-info`、`flash misc`、`erase` 校验、`boot lk2nd`、`reboot` 全部实机通过。
- [x] 经用户确认固化 v1 至 `aboot` 分区，冷重启验证 `reboot-bootloader` 与各项命令持久化生效。
- [x] 发现并实现 v2 修复（`fn_boot_linux_mmc=0x8f61da6c` + `dev_tree_appended=0x8f615134` + `tags_addr=0x81e00000` 防踩踏），内存测试 `fastboot boot /tmp/stock-boot-31.5m.img` 不再掉进 900E（内核运行约 6 秒后重启）。
- [x] 验证 `05c6:900e` Sahara v2 原始 `SAHARA_RESET_REQ` 免按键软复位方案。
- [x] 已将 v2 `/tmp/aboot-patched-final.bin`（payload 2,351 B，5/5 SHA-256 校验通过）刷入 `aboot` 并经 `reboot-bootloader` 冷重启验证通过（`product: MSM8909`、`oem device-info OKAY`、`erase` 分区校验正常）。
- [ ] **待排查（可选）**：原厂 Android 启动约 6 秒重启及冷启动回落 `MSM8909` fastboot 的具体原因（检查 `boot` 分区/内核启动参数）。

## 二、XNU-10063（iOS 16 / Darwin 23.5.0）MSM8909 ARMv7 移植
- **当前实机最高里程碑（2026-12-02，未 commit，位于 `xnu10063-port/xnu-10063`）**：
  - **已实机突破 `load_context()` 并正式进入 `kernel_bootstrap_thread()`！**
  - **#269（`osfmk/kern/sched_prim.h` + `sched_dualq.c`）**：完成 `SCHED(f)`（`sched_dualq_dispatch`）去虚拟化，`sched_prim.o` 的 `blx rX` 从 **118 处降至 2 处**，清零 34 个受影响 C 目标文件的 `tbb`/`tbh`。
  - **#270（`osfmk/arm/machine_routines.c` + `port_stubs.c`）**：用移植自 XNU 4570 `pcb.c` 的真实 ARMv7 实现替换 `machine_stack_attach` / `detach` / `handoff` / `machine_switch_context`；在 `sleh_abort` / `sleh_undef` 与 `locore.s`（`fleh_undef` / `fleh_prefabt`）加入异常现场转储（`0x82f80200` / `0x82f88008`）。
  - **#271（`osfmk/kern/stack.c`）**：`stack_alloc_internal()` 兜底调用 `stack_init()`，修复 `kernel_stack_size == 0` 导致 `savestate` 踩入下保护页（`PAR=0x0b`）；实机验证 `stack=0xe49f4000`、`kernel_stack_size=0x4000`（16 KB）、`savestate=0xe49f7f60`，完整跑通 `kernel_thread_create()` → `load_context()`（`0x535900cc`）→ `machine_load_context()` → `thread_continue()`（`0x53590f43`）。
  - **#274（`osfmk/arm/cswitch.s`）**：将 `Call_continuation` 中的 `blx r6` 改为 `adr lr, 1f; bx r6; 1:`，实机成功切入 **`kernel_bootstrap_thread()`**，跑通 `STARTUP_SUB_EARLY_BOOT`、`idle_thread_create()`、`_ledger_template_complete`（`0x81028c0f`），并在 `thread_daemon_init()` 创建新内核线程（`machine_stack_attach` `0x53590f19`）时首次打印出完整 XNU 内核 panic 字符串（`0x82f80100`）：`Non-monotonic time: last_dispatch at 0x%llx, ctime 0x%llx`。
  - **#275（`osfmk/kern/sched_prim.c`）**：在 `check_monotonic_time()` 中加入 `startup_phase < STARTUP_SUB_LOCKDOWN` 阶段对 `processor->last_dispatch` 的早启动时间基重校准保护（避免 `rtclock_init` 重置 `CPU_BASE_TIMEBASE` 后误判非单调）。
- **待排查的偶发布局敏感问题**：
  - 轻微改动部分 `.o` 体积后，偶发在早期 `STARTUP_SUB_KALLOC`（`_kalloc_init`）或 `STARTUP_SUB_MACH_IPC`（`_bank_init` / `_waitq_bootstrap`）无异常向量记录（`0x82f88008` 未触发）提前复位；初步与 `kmem_hash_backtrace` 依赖 `fp` 哈希或 `startup_call_trampoline` 有关，下一步先根治该布局敏感问题，再放开验证 `#275` 推进至 `thread_daemon_init()` → `STARTUP_SUB_THREAD_CALL` → `bsd_init()`。
- **已验证的早期修复（#255 ~ #268）**：
  - Makefile 必须使用 `<file>.o_CFLAGS_ADD=-fno-jump-tables`（带 `.o`）；`llvm-objdump` 检查 Thumb-2 指令必须加 `--triple=thumbv7k-apple-ios`。
  - 临时绕过待清理：`osfmk/console/serial_console.c` 中 `console_init()` 目前有临时 `return; /* TEMP */`。

### 2026-12-02 续进：根治 `smr_shash` 2x 堆越界 (#276) 与真实抢占计数 (#277)，首次完成真机上下文切换
- **#276 (`osfmk/kern/smr.c`) — 根治 ILP32 `smr_shash` 2 倍堆越界**：
  - 在禁用 `vm_map_simplify` 的 A/B 测试中于 `coalitions_init()` 捕获到 `kalloc.64` 的 `element modified after free (off:0, val:0xc2fd2601, sz:0x40, ptr:0xc2fd2600)`。
  - 通过离线遍历 `_cpu_ttep`（`0x83a04000`）页表直接读取 DRAM（`0x83e275c0..0x83e2763f`），证实前一个 `kalloc.64` 槽位 `0xc2fd25c0` 被连续写入 16 项 × 8 字节的 `(&slot|1, 0)`（共 128 字节），精确越界 64 字节覆写相邻空闲槽位 `0xc2fd2600`。
  - 根因：Port #254 将 ILP32 的 `hw_lck_ptr_t` 扩为 8 字节，但 `smr.c` 中 `smr_shash` 的 4 处 alloc/free 仍复用按 `sizeof(struct smrq_slist_head) == 4` 分配的 `smr_hash_alloc_array` / `smr_hash_free_array`。新增按 `hw_lck_ptr_t` 分配/释放的 `smr_shash_alloc_array` / `smr_shash_free_array` 替换全部 4 处调用，并回退 `vm_kern.c` 临时 `vm_map_simplify` 绕过。
- **#277 (`osfmk/arm/port_stubs.c`) — 实现真实 ARMv7 抢占计数**：
  - 穿过 `idle_thread_create()` 进入 `sched_startup()`（`0x535900ce`）后，首次 `thread_invoke()` 触发 `thread_invoke: preemption_level %d` 恐慌。
  - 反汇编证实 `preemption_disable.c` 未编入内核，`get_preemption_level()` 与 `get_preemption_level_for_thread()` 仍落到 `port_stubs.c` 的 `port_stub_panic` 假实现导致返回垃圾 `r0`。
  - 依据 `assym.s` 中 `ACT_PREEMPT_CNT = 920`，在 `port_stubs.c` 中基于 `TPIDRPRW` 实现真实的 `_disable_preemption` / `_disable_preemption_without_measurements` / `_enable_preemption` / `get_preemption_level` / `get_preemption_level_for_thread`。
- **最新真机里程碑 (`k565`)**：
  - 已完成 XNU-10063 在 MSM8909 真机上的**首次真实线程上下文切换**：`kernel_bootstrap_thread` -> `sched_startup()` -> `thread_block()` -> `thread_invoke()` -> `machine_switch_context()` -> `sched_init_thread` 进入 `thread_continue()`（`0x82f80044 = 0x535900ce`，`0x82f80048 = 0x53590f43`，无 abort/panic）。
  - **下一前沿**：区分 `sched_init_thread` 在 `thread_continue()` 内停在首次非空 `thread_dispatch(kernel_bootstrap_thread, sched_init_thread)`，还是首次 `enable_interrupts=TRUE` 的 `call_continuation(sched_init_thread)` / 切回 `kernel_bootstrap_thread`，随后推进至 `thread_daemon_init()` -> `STARTUP_SUB_THREAD_CALL` -> `bsd_init()`。

### 2026-12-02 续进：完成往返上下文切换与 `thread_call_initialize` (#278, #279)
- **#278 (`osfmk/arm/machine_routines_common.c`) — 短路 `machine_switch_perfcontrol_context()`**：
  - 探针定位首次非空 `thread_dispatch(kernel_bootstrap_thread, sched_init_thread)` 卡在 `thread_csw_callout -> machine_switch_perfcontrol_context()`（其序言包含 `vpush {d8, d9}` 与 `blx` 回调）。在 `__arm__` 下短路返回后，完整打通 `sched_startup()` 往返上下文切换（`kernel_bootstrap_thread -> sched_init_thread -> kernel_bootstrap_thread`），穿过 `thread_daemon_init()`（`0x535900cf`），进入 `STARTUP_SUB_THREAD_CALL`（`0x535900d0`）。
- **#279 (`osfmk/arm/port_stubs.c`) — 修复 `nanotime_to_absolutetime()` 32 位 ILP32 ABI 错配**：
  - `thread_call_initialize()`（`0x813c9457`）按 `<kern/clock.h>` 传入 32 位 `clock_sec_t`（`r0`）、32 位 `clock_nsec_t`（`r1`）和 `uint64_t *result`（`r2`），但 `port_stubs.c` 误将前两参数声明为 `uint64_t`（占满 `r0..r3`），导致 `result` 错从栈上读取垃圾地址解引用崩溃。
  - 修正为 `(unsigned long s, unsigned int ns, uint64_t *result)` 后，顺利穿过 `thread_call_initialize()` 及 `thread_call_daemon` 线程创建（`0x82f80048 = 0x53590f19`），推进到下一个 `STARTUP(THREAD_CALL)` 回调 `0x8107f573`。

### 2026-12-02 续进：攻克 `_vm_analytics_init` 与定时器/优先队列全链路 (#280–#283)
- **#280 (`osfmk/arm/arm_timer.c`, `osfmk/arm/port_stubs.c`) — 懒初始化 `rtclock_timer.queue` 与修正时间转换 stub**：
  - 在 `timer_queue_assign()` 中为尚未初始化的 `rtclock_timer.queue` 补调 `timer_call_queue_init()` 并将 `deadline` 设为 `EndOfAllTime`。
  - 修正 `port_stubs.c` 中 `setPop(uint64_t)`、`clock_interval_to_absolutetime_interval(uint32_t, uint32_t, uint64_t *)` 与 `absolutetime_to_microtime(uint64_t, unsigned long *, unsigned int *)` 的 32 位 ILP32 签名。
- **#281 (`libkern/c++/priority_queue.cpp`) — 消除 `priority_queue_insert` 中的 `-fapple-kext` 长跳转 `blx rX`**：
  - 定位 `_delayed_call_enqueue()` 卡在 `priority_queue_insert` 内部由 `OS_NOINLINE` + `-fapple-kext` 强制生成的 `ldr r2; blx r2`（`merge_pair`）。将 `merge_pair` / `meld_pair` 在 `__arm__` 下改为 `OS_ALWAYS_INLINE` 并以 `-O2 -fno-jump-tables` 重编 `priority_queue.cpo`，`priority_queue_insert` 的 `blx rX` 清零（0 条），顺利穿过 `_delayed_call_enqueue()`。
- **#282 & #283 (`osfmk/kern/timer_call.c`) — 消除 `timer_longterm` 自核 IPI 与 NULL 队列解引用**：
  - 在 `timer_longterm_enqueue_unlocked()` 中增加 `timer_longterm_queue == NULL` 保护（回退到本地队列）并在 `__arm__` 单核早期启动下直接调用 `timer_longterm_update(tlp)` 替代 `cpu_signal(SIGPxcall)`。
- **最新真机里程碑 (`k655`)**：
  - 彻底穿过 `_vm_analytics_init()`，继续完成后续 `STARTUP(THREAD_CALL)` 内核线程创建与栈绑定（`0x82f80048 = 0x53590f19`），推进至 `0x82f800b0 = 0x81045031`。

### 2026-12-02 重大里程碑：冲出 `STARTUP_SUB_THREAD_CALL`，一举穿过 6 大阶段进入 `PE_init_iokit()` (#284, #285)
- **#284 (`osfmk/kern/printf.c` / `printf.o`)**：以 `-fno-jump-tables -mno-implicit-float -fno-vectorize -fno-slp-vectorize` 重编 `printf.o`，消除 `___doprnt` 中隐式 VFP/NEON 指令（`vfp_count: 0`）。
- **#285 (`osfmk/kern/smr.c`) — 修复 `__smr_cpu_init_thread()` 空 `smrw->processor` 指针**：
  - 从真机 DRAM 直接读出 `_percpu_slot_smr_worker`（`0x814cab80`）偏移 `+0x4` 为 `0x00000000`（`STARTUP_ARG(LOCKS)` 运行时 `master_processor` 尚未赋值），导致 `snprintf(..., smrw->processor->cpu_id)` 解引用 `0x50` 崩溃。
  - 在 `__smr_cpu_init_thread()` 中对 `smrw->processor == NULL` 补赋 `current_processor()`。
- **最新真机里程碑 (`k671`)**：
  - 一次性连续通过 `STARTUP_SUB_THREAD_CALL`、`thread_bind`（`0x53590e01`）、`mapping_adjust`（`0x53590e02`）、`clock_service_create`（`0x53590e03`）、`device_service_create`（`0x53590e04`）、`phys_carveout_init`（`0x53590e05`）、`STARTUP_SUB_SYSCTL`（`0x53590e06`），**正式进入 `PE_init_iokit()`（`0x82f80044 = 0x53590e07`）**，距离 `bsd_init()`（`0x53590e0a`）仅剩 2 步！

### 2026-12-02 续进：打通 `PE_init_iokit()` 与实时 `printf` 捕获，穿过 `_kmem_crypto_init` (#286, #287)
- **#286 (`osfmk/console/serial_console.c`) — 重定向 `console_write()` 至 memcon 环形缓冲区**：
  - 绕过 `_cnputs` 中的 6 处 `cons_ops` `blx r2` 间接调用，同时将所有内核 `printf()` 实时写入 DRAM `m2_memcon_data`（已实测捕获 `iBoot version: ...`）。
  - 完整穿过 `PE_init_iokit()`（`PE_init_printf` + `printf` + `InitIOKit` + `ConfigureIOKit`），正式进入 `STARTUP_SUB_EARLY_BOOT`（`0x82f80044 = 0x53590e08`）。
- **#287 (`libkern/crypto/corecrypto_rand.c`) — 为无 `corecrypto` kext 环境提供 xorshift64\* PRNG 降级**：
  - 解决 `_kmem_crypto_init()` 因 `g_crypto_funcs == NULL` 在 `_crypto_random_kmem_ctx_size` 解引用空指针的问题。
  - 已穿过 `_kmem_crypto_init()`，推进至 `STARTUP_SUB_EARLY_BOOT` 后续回调 `0x82f800b0 = 0x813c81ab`，距离 `spllo()`（`0x53590e09`）与 `bsd_init()`（`0x53590e0a`）仅一步之遥！

- **#288** (`osfmk/prng/prng_random.c`): Unconditionally routed `read_random()` and `read_frandom()` to `random_buf()` on `__arm__` (eliminating `prng_funcs.refresh`/`generate` `blx`). Cleared `_exe_boothash_salt_generate`, `_ktrace_startup`, `_sysctl_mib_startup`.
- **#289** (`osfmk/arm/locks.h`, `osfmk/kern/lock_rw.h`, `makedefs/MakeInc.def`): Fixed critical ILP32 ABI mismatch where `KERNEL_PRIVATE` `lck_mtx_t` and `lck_rw_t` used `uintptr_t opaque[2]` (8 bytes on 32-bit ARMv7) while `MACH_KERNEL_PRIVATE` structs are 16 bytes (`uint64_t opaque[2]` / `uint32_t opaque[4]`), eliminating BSD/IOKit mutex/rwlock 8-byte OOB corruption (`_lockdown_mode_init_done` overlapping `_lockdown_mode_init_mtx.lck_mtx.data`). Added `-fno-jump-tables` permanently to `CFLAGS_ARM` in `makedefs/MakeInc.def` (cutting ELF `tbb`/`tbh` from 476 to 9). Cleared all of `STARTUP_SUB_EARLY_BOOT` (`0x53590e08`), crossed `spllo()` (`0x53590e09`), `initialize_screen()`, `vm_commpage_init()`, `vm_commpage_text_init()`, `mac_policy_initmach()`.
- **#290** (`osfmk/kern/startup.c`): Guarded `trust_cache_runtime_init()` and `load_static_trust_cache()` with `#if !defined(BCM2837) && !defined(__arm__)` (bare-metal MSM8909 has no AppleImage4 kext; bypassed `image4 interface not available` panic).
- **#291** (`osfmk/kern/startup.c`): Guarded `OSKextRemoveKextBootstrap()` with `#ifndef __arm__` (no prelinked kext bootstrap segments; bypassed `-fapple-kext` `blx rX` in `OSKext::removeKextBootstrap`).
- **#292** (`osfmk/kern/startup.c`): Capped Port #262 `kernel_startup_initialize_upto()` loop at `STARTUP_SUB_EARLY_BOOT` when `upto == STARTUP_SUB_LOCKDOWN` (`~0u`), fixing 2^32 unsigned infinite loop. **Cleared `STARTUP_SUB_LOCKDOWN`, `mbuf_tag_init()`, `machine_lockdown()`, `PE_lockdown_iokit()`, `vm_set_restrictions()`, and achieved FIRST-EVER ENTRY INTO `bsd_init()` (`0x82f80044 = 0x53590e0a`, `0x82f80048 = 0x53590f19`, `memcon = 0xf8d` bytes, zero panic/exception/IRQ crash)!**

- **#293** (`bsd/kern/bsd_init.c`): Guarded `mac_cred_label_associate_kernel()` under `#ifndef __arm__` (bare-metal ARMv7 has no MAC policies; bypassed MAC_PERFORM hang).
- **#294** (`bsd/kern/bsd_init.c`): Ensured non-zero `bsd_pageable_map_size` and added `VM_FLAGS_ANYWHERE` fallback when fixed `bsd_pageable_range` suballoc fails (`bsd_pageable_map` allocated cleanly at `0xe4986000`). Cleared `bsd_bufferinit()` and `IOKitInitializeTime()`, entered `vfsinit()`.
- **#295** (`osfmk/arm/port_stubs.c`): Implemented real `clock_get_system_microtime()` and `clock_get_system_nanotime()` using `mach_absolute_time()` + `absolutetime_to_microtime()` (eliminated 50 KB `PORT STUB` memcon spam in `bsd_bufferinit()`).
- **#296** (`osfmk/kern/startup.c`): Executed all 36 `STARTUP_SUB_LOCKS` `lck_rw_startup_init` entries during `STARTUP_SUB_PMAP_STEAL` (since `kernel_startup_bootstrap()` was skipped on `__arm__`, fixing `Taking non-sleepable RW lock with preemption enabled` on `sysctl_geometry_lock` and all static `LCK_RW_DECLARE` locks).
- **#297** (`bsd/vfs/vfs_init.c`): Replaced `(*vfsp->vfc_vfsops->vfs_init)(&vfsc)` (`blx r1`) with inline `adr lr, 1f+1; bx r12` trampoline. Completed `devfs_init()` (`devfs_sinit:1..4` + `/dev/console`, `/dev/tty`, etc.)!
- **#298** (`bsd/kern/kern_subr.c`): Clamped `elements <= 0` to `16` in `hashinit()` on `__arm__` (fixed `hashinit: bad cnt` in `bindfs_init()`). **Completed ALL of `vfsinit()` (`devfs`, `bindfs`, `routefs`), `proc_uuid_policy_init()`, `mcache_init()`, `mbinit()`, `restricted_in_port_init()`, `knote_init()`, `eventhandler_init()`, `aio_init()`.**
- **#299** (`bsd/pthread/pthread_shims.c`): Returned cleanly from `pthread_init()` when `pthread_functions == NULL` on `__arm__` (no `com.apple.kec.pthread` kext). **Cleared `pshm_cache_init()`, `psem_cache_init()`, `nwk_wq_init()`, and entered `dlil_init()`!** Next: `assertion failed` at `0x813cb307` inside `dlil_init()`.

### #300-#310 (2026-12-02): Clearing dlil_init(), socketinit(), Entering domaininit() & _tcp_init()
- **#300** (osfmk/arm/port_stubs.c): Fixed IODTGetDefault() to return -1 instead of FALSE (0), fixing dlil.c:2765 skywalk_netagent VERIFY failure.
- **#301** (osfmk/arm/port_stubs.c): Fixed cdevsw_add() to return -1 so pfinit()/bpf_init() skip devnode cleanly; reached dlil:4 (msleep(&dlil_pending_thread_cnt)).
- **#302** (osfmk/arm/port_stubs.c): Implemented real current_proc() returning kernproc.
- **#303** (osfmk/arm/port_stubs.c): Implemented ml_get_speculative_timebase() returning mach_absolute_time(); quieted commpage_update_mach_approximate_time, kperf_lazy_off_cpu, kperf_on_cpu_internal.
- **#304** (osfmk/kern/thread_call.c): Replaced (*func)(param0, param1) in thread_call_invoke() with inline bx r12 trampoline.
- **#305** (osfmk/kern/sched_prim.c): Replaced both (*thread->sched_call)(...) sites with PORT_SCHED_CALL (bx r12 trampoline); _zone_expand_async ran and returned (TC_RET;).
- **#306** (osfmk/arm/port_stubs.c, osfmk/kern/sched_average.c): Fixed rtclock_init() stub to call clock_timebase_init() and return 1 (live DRAM: _sched_one_second_interval=0x3b9aca00, _sched_tick_interval=0x07735940, _std_quantum=0x00989680); quieted commpage_set_memory_pressure; replaced (*avg->comp)(avg->param) (blx r1) in compute_averages() with inline bx r12 trampoline. Cleared dlil_init() (full multi-threaded context switching & wakeup), cleared socketinit(), and entered domaininit()!
- **#307** (bsd/kern/uipc_domain.c): Replaced 4 indirect blx sites (pr_init_old, init_proto, dom_init_old, init_domain) with port_uipc_call{0,1,2} (bx r12 trampolines).
- **#308** (bsd/net/route.c, bsd/net/init.c): Replaced dom->dom_rtattach in rtable_init() and current->func() in net_init_run() (blx) with inline bx r12 trampolines.
- **#309** (osfmk/kern/startup.c): Expanded #296 STARTUP_SUB_LOCKS pass to initialize ALL static lock groups/attrs (lck_grp_startup_init, lck_attr_startup_init) first, then ALL static locks (lck_mtx/lck_rw/lck_spin/lck_ticket/usimple_lock_startup_init). Added non-cacheable 0x82f80190 mirror in bsd_init_kprintf and 0x82f80180..8c in uipc_domain.c. Verified entry into PF_INET (dom_family=2, _in_dinit) -> _tcp_init (0x8125769b)!
- **#310** (libkern/crypto/corecrypto_aes.c): Guarded 4 g_crypto_funcs dereferences with if (g_crypto_funcs == NULL) return 0; on __arm__ (live DRAM confirmed _g_crypto_funcs == 0x0, causing _tcp_init -> _aes_encrypt_key128 to dereference NULL).
- **Next**: Investigate why k999/k1000 (and earlier k971/k974) stopped in mbinit() (0x82f80190 = 'bsd_init: calling mbinit', zero panic/IRQ) after link-layout shifts, then verify #310 clears _tcp_init and completes domaininit() (0x82f8018c = 0x5359d001) -> skywalk_init(), memorystatus_init(), sysctl_mib_init(), loopattach, net_init_run(), vfs_mountroot().


### #311-#333 — 打通 bsd_autoconf() / loopattach() / ether_family_init()，推进至 net_init_run()（距 vfs_mountroot() 仅 3 行）
- **#311-#312** (bsd/net/if.c, bsd/kern/bsd_init.c, osfmk/arm/port_stubs.c): if_clone_attach() 与 bsd_autoconf() 替换为 bx r12 跳板，静默 IOKitBSDInit()。
- **#313** (26 文件): 全面清除 0x82f8xxxx 上会令 Cortex-A7 间歇挂死的 DCCMVAC 探针，改用安全 640 KB L1+L2 读驱逐。
- **#314-#315b** (osfmk/vm/vm_kern.c, osfmk/arm/port_stubs.c): 修复 kmem_alloc_guard_internal() alloc_pages blx；将 cdevsw/cdevsw_flags 扩展为 64 槽位数组与有界 cdevsw_add()。
- **#316-#317** (security/mac_vfs.c): __arm__ 下短路 mac_devfs_label_*，打通 pfinit() 与全部 bsd_autoconf()。
- **#318-#320** (bsd/net/dlil.c): 替换 net_flowhash、ni_finalize 及 dlil_event_internal() 3 处 blx。
- **#321 / #321b / #331** (osfmk/prng/prng_random.c, bsd/kern/uipc_mbuf.c, libkern/crypto/corecrypto_rand.c): 消除 _read_random 跨段尾调并将 cc_rand_generate/random_buf 改为纯 32 位 xorshift32（无 blx/无 ldrd/strd），在 mbinit() 使用确定性初始 cookie，彻底根治早期 mbinit/domaininit/skywalk_init 布局敏感停滞（连续 7+ 次实机启动稳定通过）。
- **#322** (bsd/net/route.c): ctrace_record() 在 __arm__ 下跳过 OSBacktrace() 栈帧回溯 —— 彻底打通 ifnet_attach(lo_ifp) (0x20000006)、loopattach() (0x10000004)、ether_family_init()、cfil_init()、utun/ipsec/netsrc/nstat/mptcp，实机推进至 bsd_init: calling net_init_run (memcon head=9538)！
- **#323-#330, #332-#333** (kpi_protocol.c, dlil.c, radix.c, route.c, if.c, nwk_wq.c, clock_oldops.c): 批量清理 proto_plumb/proto_unplumb、dlil_attach_protocol、ifnet_ioctl、dlil_resolve_multi、ifnet_notify_address、radix.c (0 blx)、route.c (21->1 blx)、link_rtrequest、nwk_wq_thread_cont (0 blx)、alarm_expire 的 blx 间接调用。
- **当前实机前沿**: net_init_run() -> _ip_init_delayed -> in_control(SIOCSIFADDR, lo0)（0x82f801ec = 0x50000001；此前 k1205 已验证通过 rtinit_locked 进入 in_addmulti），下一轮继续排查 in_control (0x50000001 -> in_addmulti) 并推进过 net_init_run() -> inittodr() -> setconf() -> vfs_mountroot()。


### #334-#337 — 修复 Apple armv7k r9 易失寄存器破坏、清零 pf_table/netinet6 blx，实机突破至 bsd_init: vfs_mountroot！
- **#334** (12 文件 / 34 处 bx r12 跳板): 发现 Apple iOS armv7k ABI 下 r9 为 caller-saved（易失寄存器），此前所有内联 bx r12 跳板未声明 "r9" clobber，导致 _lo_attach_proto 等被调函数破坏调用方保存在 r9 中的指针（如 _net_init_run 中的 current 节点指针）。全量补齐 "r9" clobber 后彻底打通 proto_plumb() -> dlil_attach_protocol() -> lo_attach_proto()。
- **#335** (bsd/net/pf_table.c, bsd/net/radix.c): 导出 rn_walktree 并将 pf_table.c 中全部 rnh_* 间接调用改为直接调用 rn_*，pf_table.o blx 从 25 降至 0，彻底打通 ip_init_delayed()（127.0.0.1 绑定 lo0 完成并返回 net_init_run，推进至 _ip6_init_delayed）。
- **#336** (bsd/netinet6/{nd6.c,nd6_nbr.c,nd6_rtr.c,in6_rmx.c}): 将 netinet6 中 10 处 rnh->rnh_walktree() 间接调用改为直接调用 rn_walktree()。
- **#337 探针** (bsd/kern/bsd_init.c): 临时跳过 net_init_run() 向前探测主线，dacbce4 实机顺利通过 inittodr() 与 setconf() (IOFindBSDRoot)，正式抵达 **bsd_init: vfs_mountroot**（memcon head=9611）！
- **当前实机前沿**: bsd_init: vfs_mountroot（_vfs_mountroot 含 2 处 blx r0/r3；当前 vfsconf 仅编入 devfs/bindfs/routefs，尚无 rootfs/ramdisk）。下一步：修复 vfs_mountroot 中 2 处 blx、启用 mockfs 或 devfs/ramdisk 根文件系统挂载、推进至 VFS_ROOT -> siginit -> bsd_utaskbootstrap() -> bsd_init: done -> bsdinit_task() (PID 1)。

### #338-#343 (2026-12-02) — VFS zero-blx, kernel-wide -mno-implicit-float, mockfs+devfs mount, reached bsd_utaskbootstrap()
- **#338** (bsd/sys/vnode_internal.h, bsd/vfs/kpi_vfs.c, bsd/vfs/vfs_subr.c): Replaced VOCALL, all 63 v_op, 13 mnt_op, vfs_init, and 2 _vfs_mountroot blx sites with r9-safe bx r12 trampolines (kpi_vfs.o, devfs_vnops.o, _vfs_mountroot all blx=0).
- **#339** (config/MASTER.arm.msm8909, bsd/miscfs/mockfs/{mockfs_fsnode.c,mockfs_vnops.c}, osfmk/arm/port_stubs.c, bsd/kern/bsd_init.c): Enabled MOCKFS, fixed upstream kalloc_type(mockfs_fsnode_t) & vn_default_error cast, IOFindBSDRoot returns -1, bsd_rooted_ramdisk() returns true on __arm__ && MOCKFS.
- **#340-#342** (bsd/miscfs/specfs/spec_vnops.c, bsd/kern/bsd_init.c, osfmk/arm/port_stubs.c): Eliminated all 10 blx in spec_vnops.o (blx=0); implemented real 64-slot bdevsw[64*28]/cdevsw[64*56], bdevsw_add, cdevsw_add_with_bdev, nblkdev=nchrdev=64; registered 1-page memdev md0 in setconf().
- **#343 (Major Root Cause)** (makedefs/MakeInc.def): Disassembly of _VNOP_IOCTL revealed armv7k-apple-darwin emitted NEON vmov.i32/vst1.64 [r0:128]! for -ftrivial-auto-var-init=zero (178 in kpi_vfs.o, 103 in vfs_subr.o). Added -mno-implicit-float to CFLAGS_ARM and rebuilt kernel -> neon=0 everywhere.
- **Hardware Verified (k1342, dacbce4, memcon head=10228)**: Cleared bdevvp(), mockfs_mountroot(), vfs_mountroot() (returned 0, mounted /), IOSecureBSDRoot(), VFS_ROOT(), devfs_kernel_mount('/dev'), siginit(kernproc), and reached **bsd_init: calling bsd_utaskbootstrap** (1 step before bsd_init: done & PID 1 bsdinit_task).
- **Next**: Advance through bsd_utaskbootstrap() (cloneproc(CLONEPROC_INITPROC)) -> bsd_init: done -> PID 1 bsdinit_task() / load_init_program(), then re-enable net_init_run().

### #344-#346 (2026-12-02) — HISTORIC MILESTONE: bsd_init: done + PID 1 bsdinit_task() -> load_init_program(p)!
- **#344** (security/mac_internal.h, security/mac_label.c): Short-circuited MAC_POLICY_ITERATE on __arm__ (eliminated 440+ MACF blx hooks across security/*.o; mac_process.o blx 62->0, mac_vfs.o 186->6) and routed mac_labelzone_free_owned through mac_call_block1 (mac_label.o blx=0).
- **#345** (osfmk/vm/vm_kern.c): Replaced SHA256/g_crypto_funcs in vm_kernel_addrhash_internal() on __arm__ with fast 32-bit hash -> devfs_mount() succeeded and devfs_kernel_mount('/dev') genuinely mounted /dev (IOBSDMountChange).
- **#346** (bsd/pthread/pthread_shims.c): Guarded NULL pthread_functions in pth_proc_hashinit()/pth_proc_hashdelete() (pthread kext not loaded in standalone kernel).
- **Hardware Verified (k1381, dacbce4, memcon head=11034)**:
  - Cleared devfs_kernel_mount('/dev') (IOBSDMountChange), siginit(kernproc), cloneproc(CLONEPROC_INITPROC), ALL of bsd_utaskbootstrap(), and reached **bsd_init: done**!
  - Kernel scheduler context-switched into **PID 1 (bsdinit_task())**, cleared process_name('init'), ux_handler_setup(), mac_cred_label_associate_user(), vm_init_before_launchd(), printed **bsd_init: bsd_do_post - done**, and entered **load_init_program(p)**!
- **Next**: Inspect load_init_program(p) (kern_exec.o blx=2, mach_loader.o blx=1) and embed a minimal 32-bit ARMv7 Mach-O /sbin/launchd binary in the mockfs md0 ramdisk to reach first userspace execution (EL0/USR mode), plus re-enable net_init_run().

## 2026-12-03 — Milestone: First PL0 USR-Mode Execution & Syscall Loop on `dacbce4` (`#347`–`#372`)
- **Hardware-Verified End-to-End Flow (`dacbce4`, MSM8909, non-persistent `fastboot boot`, image sha256 `b152870f...`)**:
  - `bsd_init()` -> `mockfs` `/` (`md0` with embedded 4 KB 32-bit ARMv7k Mach-O `/sbin/launchd`) -> `bsdinit_task()` -> `load_init_program()` -> full ARMv7 hardware Data Abort demand-paging (`DA1..DA4` -> `sleh_abort` -> `vm_fault` -> `DA_OK`) -> `exec_mach_imgact()` -> `load_machfile()` (`LOAD_SUCCESS`) -> `exec_copyout_strings()` -> `proc_exec_switch_task()` -> `return_to_user_now` (`pc=0x4200, cpsr=0x10` PL0 USR).
  - **PL0 Userspace Execution Verified (`m2_dbg[146..149] = [0x4200, 0x4214, ..., 2]`)**:
    - Syscall #1: `SYS_write(1, 0x4224, 16)` -> `USWI:00000004,00000001,00004224,00000010,00004214,00000010,;` -> kernel `copyin` output **`USR:HELLO FROM USR!\n`** -> `thread_exception_return()` back to PL0 `0x4214`.
    - Syscall #2: `SYS_exit(42)` -> `USWI:00000001,0000002a,00004224,00000010,00004220,00000010,;` -> clean `USR_EXIT_DONE`.
- **Key Fixes (`#347`–`#372`)**:
  - `#347`–`#354`: ARMv7 `sleh_abort` demand-paging, `pmap_enter_options_addr` PA->`ppnum_t` + `TLBIALL`, zeroing stale `KL1[0]` BootROM mapping, direct `ExceptionVectorsBase` branches + `VBAR`/`SCTLR.V=0` moved cleanly into `osfmk/arm/arm_init.c`.
  - `#355`–`#358`, `#368`: `bx r12` / `r9`-safe trampolines eliminating indirect `blx rN` in `coalition.c`, `kern_authorization.c`, `kern_exec.c` (`execsw`), and `kern_credential.c` (`kauth_cred_derive` Block); `counter_load` alignment guard; `bsd_simul_execs` init.
  - `#359`–`#362`: Embedded static 32-bit ARMv7k Mach-O `/sbin/launchd` in `mockfs` `md0`; `grade_binary()`, `machine_thread_set_state()`, `__divdi3`/`__moddi3`, `m2_trace` tail `DCCMVAC`; allowed static Mach-O on `RELEASE^ARM`.
  - `#363`–`#372`: Implemented `thread_userstack`/`default`/`setuserstack`/`adjuserstack`/`entrypoint`/`setentrypoint` with 32-bit `uint32_t` (`mach_vm_offset_t`) ABI; atomic `TTBR0+ASID+TLBIALL` in `COPYIO_MAP_USER()` and `return_to_user_now`; `vm_commpage_enter`/`vm_shared_region_enter` 32-bit ARM bring-up paths; real `current_proc()` via `tro_proc`; `IOVnodeHasEntitlement` -> `0`, `machine_*_process_signature` -> `0`; guarded `fleh_swi_unix` stale `TASK_BSD_INFO` and wired bring-up `unix_syscall()`.
- **Next Phase**: Wire real BSD `unix_syscall()` dispatch (`bsd/dev/arm/systemcalls.c` / `sysent[]`) so `/sbin/launchd` executes real `write`/`exit`/`getpid`/`mmap`/`fork`/`execve`, and expand `mockfs`/ramdisk toward a real interactive shell.

### `#373` — Real BSD `sysent[]` `unix_syscall()` Verified on `dacbce4` (`k1739`, image sha256 `7a8b8375...`)
- Implemented real 32-bit ARM `unix_syscall()` / `unix_syscall_return()` in `bsd/kern/bsd_init.c` using `bx r12` trampolines (`arm_sy_munge`, `arm_sy_call`; `bsd_init.o` `blx=0`) dispatching directly into XNU's `sysent[]` (`_getpid`, `_write`, `_exit`, `_mmap`, etc.); removed bring-up stubs from `osfmk/arm/port_stubs.c`.
- Upgraded embedded `/sbin/launchd` to execute 3 real BSD syscalls in PL0 USR mode (`m2_dbg[146..149] = [0x4200, 0x4208, 0x4220, 3]`):
  - `SYS_getpid()` (`0x14`): real `sysent[20]` (`_getpid`) returned `err=0, rval=1` (`SYS:00000014,00000000,00000001,00000000,;`).
  - `SYS_write(1, 0x4230, 16)` (`0x04`): real `sysent[4]` (`_write`) returned `err=9` (`EBADF`, fd 1 not yet opened) + memcon mirror `USR:HELLO FROM USR!\n`.
  - `SYS_exit(pid + 41)` (`0x01`): entered real `sysent[1]` (`_exit`).
- **Next**: Wire `/dev/console` (`cnopen`/`cnwrite` -> `memcon`/UART) + `open("/dev/console", O_RDWR)` in `/sbin/launchd` so real `SYS_write(1, ...)` returns `16` (`err=0`), then test `mmap` / `fork` / `execve` and build a multi-command static ARMv7k userspace binary.

### #374-#376: Real /dev/console cdevsw + Full 5-Syscall PL0 Loop + Cortex-A7 devfs_dntovn blx r2 Erratum Fix (2026-12-03, Hardware-Verified on dacbce4, k1847 & k1848, sha256 66fee02ab8ce5c57c24cb4859ef2f700674190897b1b8294c44b1968e197c5cc)
- **#374** (bsd/kern/bsd_init.c): Added real character device arm_memcon_cdevsw (arm_con_open, arm_con_close, arm_con_write via uiomove -> m2_trace("CON:...")) registered via cdevsw_add(0, &arm_memcon_cdevsw) right after devfs_kernel_mount("/dev"), and upgraded embedded ARM /sbin/launchd at 0x4200 to run 5 real BSD syscalls: getpid() -> open("/dev/console", O_RDWR, 0) -> write(fd, "HELLO FROM USR!\n", 16) -> close(fd) -> exit(pid + write_ret).
- **#375** (bsd/vfs/vfs_syscalls.c, bsd/kern/kern_descrip.c, bsd/miscfs/specfs/spec_vnops.c): Replaced TIOCSCTTY fo_ioctl in open1() and fo_ioctl()/fo_close() in kern_descrip.c with 16-byte-aligned bx r12 trampolines; added 16-byte stack alignment to arm_spec_call3/arm_spec_call4 in spec_vnops.c.
- **#376** (bsd/miscfs/devfs/devfs_tree.c): Diagnosed and fixed a deterministic hang inside devfs_dntovn() on VCHR (/dev/console) caused by the MSM8909 Cortex-A7 Thumb-2 blx r2 (0x4790) immediately following cbz r2 for (*dnp->dn_clone)(...) (even when dn_clone == NULL). Replaced both (*dnp->dn_clone)(...) call sites with arm_devfs_clone_call() (bx r12 trampoline; devfs_tree.o thumb_blx=0).
- **Live Hardware Verification (dacbce4, 2/2 clean zero-probe boots k1847 & k1848)**:
  - SYS_getpid() (0x14) -> err=0, rval=1 (SYS:00000014,00000000,00000001,00000000,;)
  - SYS_open("/dev/console", O_RDWR, 0) (0x05) -> VFS + devfs + specfs + cdevsw[0].d_open -> err=0, fd=0 (SYS:00000005,00000000,00000000,00004258,;)
  - SYS_write(0, "HELLO FROM USR!\n", 16) (0x04) -> spec_write + arm_con_write (uiomove) -> CON:HELLO FROM USR!\n; + err=0, rval=16 (SYS:00000004,00000000,00000010,00000000,;)
  - SYS_close(0) (0x06) -> spec_close + arm_con_close -> err=0 (SYS:00000006,00000000,00000000,00000000,;)
  - SYS_exit(1 + 16 = 17) (0x01) -> EXIT:00000011;

### #377-#379: Full Multi-Process PL0 Userspace (mmap + fork + Prefetch Abort + COW + wait4 + exit) (2026-12-03, Hardware-Verified on dacbce4, k1919, sha256 4286c2b75934afa5df2da442b7d3fa5ca7431b1d9c97def93447307a7d9adfe1)
- **#377** (bsd/kern/bsd_init.c, osfmk/arm/port_stubs.c): Verified SYS_mmap (0xc5 -> 0x5000) + PL0 write Data Abort demand-paging (DA5:00000807,00005000,00004264 -> CON:MMAP_OK!\n) + SYS_munmap (0x49 -> 0). Implemented real 32-bit ARM machine_thread_dup() (copies 17-word arm_saved_state_t PCB) and thread_set_child() (sets r0=pid, r1=1, clears PSR_CF).
- **#378** (bsd/kern/kern_fork.c, osfmk/arm/locore.s, osfmk/arm/msm8909_gic.c): Guarded thread_yield_internal(1) in fork_create_child() on __arm__ (avoiding 1ms timer depress stall when GIC tick is idle), added TLBIALL+dsb to fleh_prefabt on TTBR0 switch, and capped m2_watchdog_pet() at 200 pets as a bring-up safety guard.
- **#379** (bsd/kern/kern_descrip.c, bsd/kern/kern_resource.c): Replaced the last blx r2 in kern_descrip.o (fo_drain) and the Clang Block blx r2 in proc_limitupdate() (kern_resource.o, hit by proc_exit() -> proc_limitsetcur_fsize()) with 16-byte-aligned bx r12 trampolines (kern_descrip.o thumb_blx=0, kern_resource.o thumb_blx=0).
- **Live Hardware Verification (dacbce4, clean zero-probe boot k1919, sha256 4286c2b7...)**:
  - PID 1: getpid()=1 -> open("/dev/console", O_RDWR)=0 -> write(0, "HELLO FROM USR!\n", 16) -> mmap(4096)=0x5000 -> PL0 write + DA5 -> write(0, 0x5000, 9) (CON:MMAP_OK!\n) -> munmap(0x5000, 4096)=0 -> fork()=2 -> wait4(2, &status, 0, 0).
  - PID 2 (Child): Prefetch Abort DA6:00000005,000042a4,000042a4 resolved cleanly -> getpid()=2 -> write(0, "CHILD_OK!\n", 10) via inherited /dev/console fd -> exit(0x2a) -> full proc_exit + reaper teardown.
  - PID 1 (Resumed): COW Write Permission Fault DA7:0000080f,27dffeb8,810ea5e8 resolved cleanly on wait4 copyout -> write(0, "WAIT_OK!\n", 9) -> close(0)=0 -> exit((0x2a00 >> 8) + 2 = 0x2c) (EXIT:0000002c).

### #380 — GICv2 + ARM Generic Timer + Full Hardware IRQ Delivery (Hardware-Verified `k1952`)
- **Root Causes Fixed**:
  1. `arm_init.c:742` called `msm8909_gic_timer_init()` before `STARTUP_SUB_KMEM` (`io_map_init()`), causing `ml_io_map()` to hit `pmap_map_bd()` with missing L2 page tables at `0xc0000000` and silently return an unmapped VA. Deferred `msm8909_gic_timer_init()` to `osfmk/kern/startup.c` right before `spllo()` so `ml_io_map()` uses `io_submap` + `pmap_enter_v7()`.
  2. Replaced empty/panic stubs in `osfmk/arm/port_stubs.c` (`interrupt_stats`, `rtclock_intr`, `setPop`, `SetIdlePop`, `ClearIdlePop`, `machine_delay_until`) with real ARMv7 generic-timer implementations in `osfmk/arm/msm8909_gic.c`.
  3. Eliminated Cortex-A7 `blx rN` hangs on the IRQ & timer-callout hot paths: replaced ARM `blx r5` in `osfmk/arm/locore.s` (`fleh_irq_handler`) with 16-byte-aligned `adr lr, 99f; bx r5`, and replaced Thumb-2 `blx r2` in `osfmk/arm/arm_timer.c` (`idle_timer_notify`) and `osfmk/kern/timer_call.c` (`timer_queue_expire` + `running_timers_expire`) with 16-byte-aligned `bx r12` trampolines (`msm8909_gic.o`, `arm_timer.o`, `timer_call.o` all `thumb_blx=0`).
  4. Added full GICv2 interrupt management API + MSM8909 DTS IRQ map (`osfmk/arm/msm8909_gic.h` / `msm8909_gic.c`): Non-Secure Group 1 SGI (`NSATT=1`), ARM Generic Timer PPIs (`17..20, 26, 27, 29, 30`) with `CNTV_CTL.ISTATUS` storm guard, and 256-entry SPI registration/dispatch/enable/disable/edge-config framework (`APPS_WDOG_BARK=35`, `MDP=104`, `BLSP1_UART2=140`, `SDCC1=155`, `SDCC2=157`, `USB_HS=166`).
  5. Removed temporary `#378` `#if !defined(__arm__)` bypass around `thread_yield_internal(1)` in `bsd/kern/kern_fork.c`.
- **Hardware Readback (`dacbce4`, clean zero-probe `k1952`, sha256 `97866f1c37da887357eeb2376193cf14361de4da1bbdabeb86418945eb1a0eae`)**:
  - `GIC_OK_MARKER=0x47494301`, `GICD_CTLR=0x1`, `GICD_ISEN0=0x6c1e7fff`, `GICC_CTLR=0x1`, `GICC_PMR=0xf0`
  - `TOTAL_IRQ=4`: `SGI_CNT=1` (`SGI_FLAG=0xdead`), `SPI35_CNT=1` (`LAST_IAR=0x23`), `GIC_IRQ_COUNT(timer)=2`, zero aborts, full PL0 `mmap`+`fork`+`CHILD_OK!`+`wait4`+COW+`WAIT_OK!`+`exit(0x2c)` passed.

### #381 — 19.2 MHz Timebase Calibration + Real Timed Sleep (`select`) & Preemption Verification (Hardware-Verified `k1987`)
- **Timebase Calibration (MSM8909 19.2 MHz `CNTPCT`, exact `125/24 ns/tick`)**:
  - `osfmk/arm/arm_init.c`: updated `gPEClockFrequencyInfo` (`timebase_frequency_hz = 19200000`, `num = 125`, `den = 24`, `dec_clock_rate_hz = 19200000`, `fix_frequency_hz = 19200000`).
  - `osfmk/arm/port_stubs.c`: replaced 1:1 / 1 GHz timebase stubs with overflow-free 19.2 MHz conversions (`absolutetime_to_nanoseconds`, `nanoseconds_to_absolutetime`, `absolutetime_to_microtime`, `nanotime_to_absolutetime`, `clock_interval_to_absolutetime_interval`, `clock_timebase_info -> {125, 24}`), and fixed `kperf_is_sampling()` to return `0`.
- **Additional Cortex-A7 `blx rN` Fixes Uncovered Under Real Timer Preemption & Sleep/Reaper Paths**:
  - `osfmk/kern/waitq.c` (`waitq_set_foreach_member_locked` Clang Block), `osfmk/kern/mpsc_queue.c` (`_mpsc_daemon_queue_drain` `invoke`), `osfmk/kern/ipc_kobject.c` (`ipc_kobject_notify_no_senders`), and `bsd/kern/kern_synch.c` (`_sleep_continue` `uu_continuation`): all replaced with 16-byte-aligned `bx r12` trampolines (`msm8909_gic.o`, `arm_timer.o`, `timer_call.o`, `waitq.o`, `mpsc_queue.o`, `kern_synch.o` all `thumb_blx=0`).
- **Upgraded PL0 `/sbin/launchd` (`bsd/kern/bsd_init.c`) & Hardware Verification (`dacbce4`, clean zero-probe `k1987`)**:
  - Added parent `select(0,0,0,0, 50ms)` -> `SLEEP_OK!` and child `select(0,0,0,0, 30ms)` -> `CHILD_OK!` -> `exit(0x2a)` -> parent `wait4` COW -> `WAIT_OK!` -> `exit(0x2c)`.
  - Live readback: `GIC_OK_MARKER=0x47494301`, `TOTAL_IRQ=8` (`SGI_CNT=1`, `SPI35_CNT=1`, `GIC_IRQ_COUNT(timer)=6`, `LAST_IAR=0x1d`), zero aborts, full end-to-end pass.

### #382 — Root-Cause Fix for Reaper/Timer Stall (`ipc_kobject_destroy` `blxne r1` + `zalloc` Cache/SMR `blx r2`, 3/3 Clean Boots Verified `k2002`–`k2003`)
- **Root Cause**: `osfmk/kern/ipc_kobject.c:1701` (`if (ops->iko_op_destroy) ops->iko_op_destroy(port);`) compiled to a predicated Thumb-2 `itt ne; movne r0, r4; blxne r1` (`0x4788`), which bypassed `blx\s+r` scans and triggered the Cortex-A7 `blx rN` erratum even when `r1 == 0` during `ipc_thread_terminate` -> `ipc_kobject_dealloc_port` -> `ipc_port_destroy` -> `ipc_kobject_destroy`. Also replaced all 11 hot-path cache/SMR indirect calls in `osfmk/kern/zalloc.c` (`ops->zc_op_*`, `zc_free`) with 16-byte-aligned `bx r12` trampolines.
- **Hardware Verification (`dacbce4`, sha256 `e6546f1f4b18de73fee8fd395374d325d0e274178e2872d5a23e32ae8dabcd31`)**: **3/3 consecutive clean boots passed** (`SLEEP_OK!` + `CHILD_OK!` + `WAIT_OK!` + `EXIT:0x2c`, `TOTAL_IRQ=8`: `SGI=1`, `SPI35=1`, `TIMER_PPI=6`, zero aborts).

### #383 — Peripheral SPI #1: SDCC1 eMMC (`INTID 155` / `INTID 170`) + Read-Only GPT Verification (Hardware-Verified `k2013`)
- **DTS-Verified Interrupt Map (`osfmk/arm/msm8909_gic.h`, `MSM8909_MAX_IRQS=288`)**: Populated full MSM8909 SPI table from `qcom-msm8909.dtsi` (BLSP1 QUP1..6 `127..132`, UART1..2 `139..140`, SDCC1 `155`/`170`, SDCC2 `157`/`253`, USB HS `166`/`172`, RPM `200`, SPMI `222`, TLMM `240`, BLSP1 BAM DMA `270`).
- **SDCC1 eMMC Hardware IRQ Bring-Up (`osfmk/arm/msm8909_emmc.c`, `osfmk/kern/startup.c`)**:
  - Registered `msm8909_emmc_irq_handler` on **INTID 155 (`GIC_SPI 123`)** and `msm8909_emmc_pwr_irq_handler` on **INTID 170 (`GIC_SPI 138`)**, enabled SDHCI `R_INTSIG` signal generation, and ran a read-only LBA 1 GPT header probe (`msm8909_emmc_irq_probe`) right after `spllo()`.
- **Hardware Readback (`dacbce4`, `k2013`, sha256 `cdaafc49b9820265f74cbad65a2ff751bffee80b0abbcfc75ad202b1f314c5ce`)**:
  - `TOTAL_IRQ=10`: `SGI=1`, `SPI35=1`, `TIMER_PPI=6`, **`EMMC_SPI155_CNT=1`**, `EMMC_MB1(caps)=0x342dc8b2`, `EMMC_MB0=0xe39c0040`, LBA 1 `"EFI PART"` GPT header read succeeded, and full PL0 userspace (`SLEEP_OK!` + `CHILD_OK!` + `WAIT_OK!` + `EXIT:0x2c`) passed with automatic return to `lk2nd` fastboot.
- **Host Tooling**: Upgraded `/tmp/boot_and_read.py` with per-command `timeout` guards and automatic `adb reboot recovery` fallback to minimize manual fastboot intervention.

### #384 — Peripheral SPI #2: BLSP1 QUP5 SPI (`INTID 131`) Verified Alongside SDCC1 (`INTID 155`) (Hardware-Verified `k2018`)
- **BLSP1 QUP5 Hardware IRQ (`osfmk/arm/msm8909_spi.c`, `osfmk/kern/startup.c`)**:
  - Registered `msm8909_qup5_irq_handler` on **INTID 131 (`GIC_SPI 99`)** with `QUP_OPERATIONAL_MASK` storm-guard and added non-intrusive `msm8909_spi_irq_probe()` (`msm8909_spi.o thumb_blx=0`).
  - Moved `EMMC_GPT_MAGIC` to `0x82f8071c` (clear of `cpu_idle`'s `0x82f8074c`).
- **Hardware Readback (`dacbce4`, `k2018`, sha256 `1c9731e96189bcfbd55dd9c02938f4cded5df08de5dc7c979f78989a94923aba`)**:
  - `TOTAL_IRQ=11`: `SGI0=1`, `SPI35=1`, `TIMER_PPI=6`, **`EMMC_SPI155=1`** (`EMMC_GPT_MAGIC=0x67707431` `"gpt1"`), **`QUP5_SPI131=1`** (`QUP5_LAST_OP=0xc0`), and full PL0 userspace (`SLEEP_OK!` + `CHILD_OK!` + `WAIT_OK!` + `EXIT:0x2c`) passed with automatic return to `lk2nd` fastboot.

### #385 — Peripheral SPI #3: USB2 HS OTG (`INTID 166` / `INTID 172`, `0x078d9000`) Verified (Hardware-Verified `k2021`)
- **USB2 HS OTG IRQ Bring-Up (`osfmk/arm/msm8909_gic.c`, `osfmk/kern/startup.c`)**:
  - Mapped ChipIdea CI13xxx controller at `0x078d9000` non-destructively (no USB reset), registered `msm8909_usb_irq_handler` on **INTID 166 (`GIC_SPI 134`)** and **INTID 172 (`GIC_SPI 140`)**, and verified real controller readback + SPI 134 delivery alongside SDCC1 and QUP5.
- **Hardware Readback (`dacbce4`, `k2021`, sha256 `3d86c7cc3937b58f8a73074b3e7334f3d871907fefa917ad51c1d6e1633f4a8b`)**:
  - `GIC_TIMER_IRQ      (0x82f806a0) = 0x00000006 | TOTAL_IRQ          (0x82f8072c) = 0x0000000c | SPI35_WDT_CNT      (0x82f80730) = 0x00000001 | SGI0_CNT           (0x82f80738) = 0x00000001 | EMMC_SPI155_CNT    (0x82f80740) = 0x00000001 | EMMC_GPT_MAGIC     (0x82f8071c) = 0x67707431 | QUP5_SPI131_CNT    (0x82f80720) = 0x00000001 | USB_SPI166_CNT     (0x82f80708) = 0x00000001 | USB_LAST_STS       (0x82f8070c) = 0x00000080 | USB_CHIP_ID        (0x82f80710) = 0x0042fa05 | USB_PORTSC         (0x82f80714) = 0x8c000004`
  - Full PL0 userspace (`SLEEP_OK!` + `CHILD_OK!` + `WAIT_OK!` + `EXIT:0x2c`) passed with automatic return to `lk2nd` fastboot.

### #386 — Peripheral SPIs #4-#6: TLMM (INTID 240), PM8909 SPMI (INTID 222), BLSP1 UART2 (INTID 140) Verified
- Registered non-destructive handlers for TLMM GPIO Summary (INTID 240 / GIC_SPI 208), PM8909 SPMI Arbiter (INTID 222 / GIC_SPI 190), and BLSP1 UART2 (INTID 140 / GIC_SPI 108) (`msm8909_gic.o thumb_blx=0`).
- Hardware Readback (`dacbce4`, sha256 `7267a3121132d4629cf223abcee69d23ded56fd8e90a920488c63ccd100f4516`): GIC_TIMER_IRQ      (0x82f806a0) = 0x00000006 | TOTAL_IRQ          (0x82f8072c) = 0x0000000f | SGI0_CNT           (0x82f80738) = 0x00000001 | SPI35_WDT_CNT      (0x82f80730) = 0x00000001 | QUP5_SPI131_CNT    (0x82f80720) = 0x00000001 | UART2_SPI140_CNT   (0x82f80700) = 0x00000001 | EMMC_SPI155_CNT    (0x82f80740) = 0x00000001 | EMMC_GPT_MAGIC     (0x82f8071c) = 0x67707431 | USB_SPI166_CNT     (0x82f80708) = 0x00000001 | USB_CHIP_ID        (0x82f80710) = 0x0042fa05 | SPMI_SPI222_CNT    (0x82f806fc) = 0x00000001 | SPMI_VERSION       (0x82f80704) = 0x20010000 | TLMM_SPI240_CNT    (0x82f806f8) = 0x00000001 | TLMM_GPIO24_CFG    (0x82f80718) = 0x00000001
- All 9 interrupt sources verified cleanly in one boot with zero aborts and full PL0 userspace pass.

### #387 — PL0 用户态真实只读 eMMC 字符设备 `/dev/rdisk0` 贯通 (`CON:DISK_OK!`)
- **镜像**: `xnu-boot.img` sha256 `a9714a5253715032ebabdf645d37f8c44cfba0cc7ab4fef4ce608b4fe47997e2`（实机 `dacbce4` 非持久化验证通过，自动看门狗返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  1. `bsd/kern/bsd_init.c`：注册只读字符设备 `arm_emmc_cdevsw`（动态分配 `cdevsw_add(-1, ...)` 避开 `md0` 占用的 major 14，通过 `devfs_make_node(..., DEVFS_CHAR, 0, 0, 0444, "rdisk0")` 暴露 `/dev/rdisk0`），读回调 `arm_rdisk_read` 调用 `msm8909_emmc_read_sectors()` + `uiomove()`，写回调恒为 `eno_rdwrt` 保证严格只读。
  2. `osfmk/arm/msm8909_emmc.c`：
     - 将早期硬编码的 ADMA 缓冲地址 `0x82f90000/0x82f91000`（与 XNU VM 自由页分配冲突）替换为内核静态对齐 `.bss` 缓冲区 `emmc_adma_buf[512]` / `emmc_adma_desc[4]` + `kvtophys()`。
     - 修正 eMMC `CMD3`（`SET_RELATIVE_ADDR` 使用非零 `rca = 2`）、补齐 SDHCI 3.7.1 `CMD_INHIBIT/DAT_INHIBIT` 等待、修正 `ERR_INT_STS_EN` 寄存器偏移（`0x36`），并将初始化命令阶段改为纯轮询、数据块读取阶段先清状态再开 `R_INTSIG`（SPI 155）。
  3. `osfmk/arm/caches.c`：将 `cpu_cache_dispatch` 间接调用全部替换为 16 字节对齐的 `bx r12` 跳板（`arm_cache_dispatch_call`），彻底消除 `_flush_dcache` 偏移 `0x7c` 处的 Cortex-A7 `blx r4` 挂死（`caches.o` `blx*` 降为 0）。
  4. PL0 `/sbin/launchd`：新增 `open("/dev/rdisk0", O_RDONLY)` -> `read(fd, r11, 512)` (LBA 0 MBR) -> `read(fd, r11, 512)` (LBA 1 GPT) -> 校验 `"EFI PART"` -> 输出 `CON:DISK_OK!`。
- **实机回读证据 (`k2082`/`k2083`)**:
  - `open("/dev/rdisk0", O_RDONLY)` -> `fd = 1`；两次 `read(1, r11, 512)` 均返回 `0x200` (512B)；`close(1) = 0`。
  - 完整输出：`CON:MMAP_OK!` -> `CON:DISK_OK!` -> `CON:SLEEP_OK!` -> `CON:CHILD_OK!` -> `EXIT:0000002a` -> `CON:WAIT_OK!` -> `EXIT:0000002c`。
  - 中断与驱动状态：`MB0 = 0xe39c00aa`、`EMMC_GPT_MAGIC = 0x67707431`、`EMMC_SPI155_CNT = 3`（启动 GPT 探测 1 次 + 用户态 `/dev/rdisk0` LBA 0/1 各 1 次）、`TIMER_CNT = 8`、`TOTAL_IRQ = 19`。

### #388 — PL0 用户态 `gettimeofday()` 19.2 MHz 墙钟校验 + BSD `pipe()` 跨进程阻塞 IPC (`TIME_OK!` + `PIPE_OK!`)
- **镜像**: `xnu-boot.img` sha256 `0dcc8c7a5857f5f9a8d7bcd84def22327b4ca6d467d1d15e178d78ea4bfa0614`（实机 `dacbce4` 12s 自动返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  1. `bsd/kern/kern_descrip.c`：将 `_falloc_withinit` 中 `fp_init(fp, initarg)` 回调替换为 16 字节对齐的 `bx r12` 跳板（`arm_fp_init_call`），消除 `kern_descrip.o` 仅存的 `blxne r6`（降为 0）。
  2. `osfmk/kern/clock.c`：在 `clock_config()` 中基于已校准的 19.2 MHz `ticks_per_sec` 初始化 `clock_calend.tick_scale_x`、`s_scale_ns`、`s_adj_nsx` 与 `offset_count`，使无 IOKit RTC 驱动时 `gettimeofday()` 立即按真实硬件时钟推进。
  3. PL0 `/sbin/launchd`（载荷 1008B，ramdisk 1520B）：
     - `gettimeofday(&tv0)` -> `select(50ms)` -> `gettimeofday(&tv1)` -> 校验 `40000 <= dt_us <= 250000` -> 输出 `CON:TIME_OK!`。
     - `pipe()` -> `fork()` -> 子进程(PID 2) `select(30ms)` 后向管道写入 `"IPC_PING"` 并关闭写端；父进程(PID 1) 阻塞 `read(pipe_rfd, 8)` 被内核唤醒后校验 `"IPC_PING"` -> 输出 `CON:PIPE_OK!`。
- **实机回读证据 (`k2100`)**:
  - 9/9 全链路贯通：`CON:HELLO FROM USR!` -> `CON:MMAP_OK!` -> `CON:DISK_OK!` -> `CON:TIME_OK!` -> `CON:SLEEP_OK!` -> `CON:PIPE_OK!` -> `CON:CHILD_OK!` -> `EXIT:0000002a` -> `CON:WAIT_OK!` -> `EXIT:0000002c`。
  - 中断与驱动状态：`TIMER_CNT = 8`、`EMMC_SPI155_CNT = 3`、`TOTAL_IRQ = 19`、`EMMC_GPT_MAGIC = 0x67707431`。

### #389 — 三进程生命周期 + POSIX `kill(SIGTERM)` 信号投递与 `wait4(WTERMSIG)` 回收 (`SIG_OK!`)
- **镜像**: `xnu-boot.img` sha256 `596c0bb4efd85a6ff4abe33a40188208ac99749ac150a6e3390965e3fb778ebb`（实机 `dacbce4` 12s 自动返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  - 扩展 PL0 `/sbin/launchd`（载荷 1240B，ramdisk 1752B）：父进程(PID 1) 在回收 PID 2 后第二次 `fork()` 创建 PID 3；PID 3 进入 `select(500ms)` 阻塞睡眠；父进程 `select(10ms)` 后调用 `kill(pid=3, SIGTERM=15, posix=1)`（`SYS_kill = 37`）中断唤醒并终止 PID 3，再通过 `wait4(3, &status2, 0, 0)` 校验 `(status2 & 0x7f) == 15`（`WIFSIGNALED && WTERMSIG == SIGTERM`），输出 `CON:SIG_OK!`。
- **实机回读证据 (`k2105`)**:
  - `SYS:00000025,00000000,00000000,00000003`（`kill(3, SIGTERM) = 0`）。
  - 10/10 全链路贯通：`CON:HELLO FROM USR!` -> `CON:MMAP_OK!` -> `CON:DISK_OK!` -> `CON:TIME_OK!` -> `CON:SLEEP_OK!` -> `CON:PIPE_OK!` -> `CON:CHILD_OK!` -> `EXIT:0000002a` -> `CON:WAIT_OK!` -> `CON:SIG_OK!` -> `EXIT:0000002c`。
  - 中断与驱动状态：`TIMER_CNT = 10`、`EMMC_SPI155_CNT = 3`、`TOTAL_IRQ = 21`、`EMMC_GPT_MAGIC = 0x67707431`。

### #390 — PL0 用户态真实 `execve()` Mach-O 重新加载与 `argv[]` 传递 (`EXEC_OK!` + `EXEC_WAIT_OK!`)
- **镜像**: `xnu-boot.img` sha256 `c168de05afdb5ce49d0e35c36d9b8c743ef58a29762ade553632963ed56e82ee`（实机 `dacbce4` 16s 自动返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  1. `bsd/kern/kern_exec.c`：在 `vnode_is_rsr()` 中于 MSM8909 下屏蔽 `rsr_check_vnode` 间接调用，使 `kern_exec.o` `blx*` 降为 0。
  2. PL0 `/sbin/launchd`（载荷 1600B，ramdisk 2112B）：
     - `_start` 入口检查栈顶 `argc = [sp, #0]`：`argc == 1` 为初始 PID 1，`argc >= 2` 为 `execve()` 新加载进程。
     - PID 1 在完成全部 10 项测试后第三次 `fork()` 创建 PID 4，子进程调用 `execve("/sbin/launchd", {"/sbin/launchd", "EXEC_ARG", NULL}, {NULL})`（`SYS_execve = 59`）。
     - 内核销毁旧地址空间并从 `mockfs` 重新加载 `/sbin/launchd` Mach-O，新进程校验 `argv[1] == "EXEC_ARG"` 后向 `/dev/console` 打印 `CON:EXEC_OK!` 并以退出码 `0x33` 退出；父进程 `wait4()` 校验 `WEXITSTATUS == 0x33` 后输出 `CON:EXEC_WAIT_OK!` 并以 `0x2c` 正常退出。
- **实机回读证据 (`k2121`)**:
  - `SYS:0000003b,00000000,00000000,00004438`（`execve() = 0`）。
  - 12/12 全链路贯通（4 进程生命周期 PID 1..4）：`HELLO FROM USR!` -> `MMAP_OK!` -> `DISK_OK!` -> `TIME_OK!` -> `SLEEP_OK!` -> `PIPE_OK!` -> `CHILD_OK!` (`EXIT:0x2a`) -> `WAIT_OK!` -> `SIG_OK!` -> `EXEC_OK!` (`EXIT:0x33`) -> `EXEC_WAIT_OK!` -> `EXIT:0x2c`。

### #391 — PL0 `/dev/console` 实时镜像至实体 GC9305 SPI LCD 屏幕 + `_kill` 16B 对齐根治
- **镜像**: `xnu-boot.img` sha256 `39fde04c687896790cc79e3bde4958b6ff011f06a3d4e9f5acb8fe9b7ff35f7e`（实机 `dacbce4` 13s 自动返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  1. `osfmk/arm/msm8909_spi.c` + `bsd/kern/bsd_init.c`：新增 `msm8909_panel_usr_line()` 并接入 `arm_con_write()`，将 PL0 用户态每一行 `/dev/console` 输出通过 BLSP1 QUP5 SPI 131 实时绘制到实体 Ctyon A3+ GC9305 LCD 屏幕（顶部蓝底白字 `"XNU-10063 MSM8909 PL0"`，下方黑底绿字逐行渲染，跳过 153KB 全屏清屏以在 11s 看门狗窗口内完成全部 11 行绘制），并记录行数至 `0x82f80728`。
  2. `bsd/kern/kern_sig.c`：为 `kill()` 与 `psignal()` 添加 `__attribute__((aligned(16)))`（链接地址 `0x8131fa10` / `0x8131fb80`），彻底消除 `_kill` 落在 `0x..fe` 缓存行尾 2 字节时在 Cortex-A7 上触发的确定性挂死（`k2110`/`k2113`/`k2131`）。
- **实机回读证据 (`k2134`)**:
  - `PANEL_USR_LINES (0x82f80728) = 0x504c000b`（全部 11 行 PL0 控制台日志完整绘制到实体 LCD 屏）。
  - `QUP5_SPI131_CNT = 12`、`EMMC_SPI155_CNT = 3`、`TIMER_CNT = 21`、`TOTAL_IRQ = 43`、`EMMC_GPT_MAGIC = 0x67707431`。
  - 12/12 全链路贯通（4 进程生命周期 PID 1..4）：`HELLO FROM USR!` .. `SIG_OK!` -> `EXEC_OK!` (`EXIT:0x33`) -> `EXEC_WAIT_OK!` -> `EXIT:0x2c`。

### #392 — 真实 ARMv7 `sendsig()`/`sigreturn()` + PL0 `sigaction(SIGUSR1)` 用户态信号处理器 + `priority_queue_remove` `blx` 根治 (`SIGHAND_OK!` + `SIGRET_OK!`)
- **镜像**: `xnu-boot.img` sha256 `f8a36199c6b48b65e4becc8dd9eb2659bf602cf3030fae3f9c712a44c698c4c8`（实机 `dacbce4` 13s 自动返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  1. `libkern/c++/priority_queue.cpp`：通过 `_thread_abort` 6 层调用图 BFS 定位到 `priority_queue_remove` 调用 `remove_non_root` 生成的 Cortex-A7 挂死指令 `blx r2`（彻底根治此前 `k2110`/`k2113`/`k2131`/`k2155`–`k2171` 在 `kill(SIGTERM)` 取消活跃 500ms `wait_timer` 时的停滞）；将 `remove_non_root` 强制 `__attribute__((always_inline))`，`priority_queue_sched_*` 与 `priority_queue_deadline_*` 全部 `blx*` 清零。
  2. `bsd/kern/kern_sig.c` + `osfmk/arm/port_stubs.c` + `osfmk/arm/arm_init.c`：
     - 移除 `port_stubs.c` 中的 `sendsig`/`sigreturn` 空桩，在 `arm_init.c` 导出 ARMv7 32 位 `find_user_regs(thread)` 返回 `&thread->machine.PcbData`（修正 `upcb` 恒为 NULL 的问题）。
     - 在 `kern_sig.c` 实现真实 ARMv7 32 位 `sendsig()`（压入 8B 对齐 `arm32_sigframe` 与 XOR 校验 `token`，设置 `r0=catcher/r1=infostyle/r2=sig/pc=trampact`）与 `sigreturn()`（校验 `token`、`copyin` 恢复完整 17 寄存器与信号掩码、返回 `EJUSTRETURN`）。
  3. PL0 `/sbin/launchd`（载荷 1859B，ramdisk 2371B）：在 `execve()` 加载的 PID 4 内注册 `sigaction(SIGUSR1=30, {sigusr1_handler, sigtramp})` 并向自身发送 `kill(getpid(), 30, 1)`，进入 `sigtramp` -> `sigusr1_handler(30)` 写入栈标志并打印 `CON:SIGHAND_OK!` -> 调用 `SYS_sigreturn(184)` 恢复原执行流 -> 校验栈标志为 30 并打印 `CON:SIGRET_OK!`。
- **实机回读证据 (`k2190`)**:
  - `CON:SIGHAND_OK!` -> `SYS:000000b8,fffffffe`（`sigreturn` 返回 `EJUSTRETURN = -2`）-> `CON:SIGRET_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`。
  - 全部 **13 行** PL0 `/dev/console` 日志实时绘制至实体 GC9305 LCD（`PANEL_USR_LINES = 0x504c000d`、`QUP5_SPI131_CNT = 14`、`EMMC_SPI155_CNT = 3`、`TIMER_CNT = 23`、`TOTAL_IRQ = 47`、`EMMC_GPT_MAGIC = 0x67707431`）。

### #393 — PL0 用户态真实 Mach IPC (`mach_reply_port(-26)` + `mach_msg_trap(-31)` 收发 `"MACH"` 载荷 -> `CON:MACH_IPC_OK!`)
- **镜像**: `xnu-boot.img` sha256 `da713f323f474a7e631a621bac4f74ae0a2e47f4e9b208417b037737dd38b831`（实机 `dacbce4` 13s 自动返回 `lk2nd` fastboot，零异常）
- **核心改动**:
  1. `osfmk/arm/locore.s`：修正 `fleh_swi_mach` 中的 `#if __BIGGEST_ALIGNMENT__ > 4` 为同时判断 `MACH_TRAP_TABLE_ENTRY_SIZE_NUM >= 12`（保留 `ALIGN_STACK/UNALIGN_STACK` 的 16B 对齐），消除 ILP32 ARMv7 下 8 字节 `mach_trap_t` 越界读取 `[r6,#8]` 的崩溃，改用 `r8` 原生传递 7 个 32 位 Mach trap 参数，并替换 `blxne r11`。
  2. `osfmk/ipc/ipc_policy.c` + `osfmk/ipc/mach_msg.c`：在裸机 MSM8909 下屏蔽无 Sandbox kext 的 `ipc_filter_kmsg_header_from_user`（清零 `ipc_policy.o` 仅存的 `blx r1`），并放行 `ipc_policy_allow_legacy_send_trap` 以兼容 32 位 ARMv7 `mach_msg_trap`。
  3. `osfmk/kern/lock_ticket.c` + `osfmk/arm/port_stubs.c`：移除 `hw_lck_ticket_reserve_orig_allow_invalid` 空桩，按 `hw_lck_ticket_t` 完整 32 位 `lck_value`（覆盖 `lck_valid` 与 `cticket/nticket`）实现真实原子 `os_atomic_rmw_loop` ticket 锁获取原语。
  4. PL0 `/sbin/launchd`（载荷 2076B，ramdisk 2588B）：在 PID 4 内调用 `mach_reply_port()` 分配受保护回复端口（`0x203`），构造 28 字节内联 Mach 消息（`msgh_bits=MACH_MSG_TYPE_MAKE_SEND_ONCE(21)`、`msgh_id=0x1337`、payload=`"MACH"`），通过 `mach_msg_trap(MACH_SEND_MSG|MACH_RCV_MSG)` 完成真实微内核队列发送与接收并校验返回 0、`msgh_id` 与 `"MACH"`，输出 `CON:MACH_IPC_OK!`。
- **实机回读证据 (`k2233`)**:
  - 15/15 全链路贯通（BSD + Mach 双子系统 + 4 进程 PID 1..4）：`HELLO FROM USR!` .. `SIGRET_OK!` -> `CON:MACH_IPC_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`。
  - 全部 **14 行** PL0 `/dev/console` 日志实时绘制至实体 GC9305 LCD（`PANEL_USR_LINES = 0x504c000e`、`QUP5_SPI131_CNT = 15`、`EMMC_SPI155_CNT = 3`、`TIMER_CNT = 24`、`TOTAL_IRQ = 49`、`EMMC_GPT_MAGIC = 0x67707431`）。

### #394 — 真实 PL0 BSD `sysctl()` 查询（`CTL_KERN/KERN_OSTYPE == "Darwin"` -> `CON:SYSCTL_OK!`）真机闭环通过
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `1c08cfbc2d56d2489dfd40217a1674c55656ba1703b8d50674e08bff68c05bc9`，`k2244`/`k2245`）
- **根因与修复**：
  - `bsd/kern/kern_newsysctl.c`：新增 16 字节对齐 `bx r12` 跳板 `arm_sysctl_io_call` 与 `arm_sysctl_oid_call`，重定义 `SYSCTL_OUT`/`SYSCTL_IN` 并包装 `oid_handler`，将 `kern_newsysctl.o` 的寄存器 `blx r*` 从 58 处清零至 **0**。
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=2194`）：PID 4 调用 `SYS_sysctl(202)` 查询 `{CTL_KERN=1, KERN_OSTYPE=1}`，在用户态校验返回串前 4 字节为 `"Darw"` 后输出 `CON:SYSCTL_OK!`。
- **真机硬件实测（`dacbce4`，`k2245`，13s 自动回落 fastboot）**：
  - 全链路 16/16 里程碑打印完整通过：`CON:HELLO FROM USR!` .. `CON:SIGRET_OK!` -> `CON:MACH_IPC_OK!` -> `SYS_sysctl(0xca) = 0` -> `CON:SYSCTL_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`。
  - 关键硬件计数：`PANEL_USR_LINES = 0x504c000f`（物理 GC9305 SPI LCD 实时渲染 15 行）、`QUP5_SPI131_CNT = 16`、`EMMC_SPI155_CNT = 3`、`TIMER_CNT = 27`、`TOTAL_IRQ = 53`、`EMMC_GPT_MAGIC = 0x67707431`、`MB0 = 0xe39c00aa`。

### #395 — 真实 PL0 `mmap()` + 缺页异常读写 + `mprotect(PROT_READ)` + `munmap()`（`CON:MMAP_OK!`）真机闭环通过
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `0ae037ee2d86eaae1a176c8a0ba9b19e1d263c8eec123f74fcf5ee6cffeeb2a8`，`k2251`/`k2252`）
- **实现内容**：
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=2412`，`RAMDISK_UPDATED=2924`）：PID 4 调用 `SYS_mmap(197)` 申请 4 KB `MAP_PRIVATE|MAP_ANON` 可读写匿名页，写入页首/页尾校验值（`0xcafebabe` / `0x12345678`）触发真实 ARMv7 缺页异常与 `vm_fault()` 物理页分配映射并回读校验，随后调用 `SYS_mprotect(74)` 将该页降权为 `PROT_READ` 再次验证可读，最后调用 `SYS_munmap(73)` 解除映射并输出 `CON:MMAP_OK!`。
- **真机硬件实测（`dacbce4`，`k2252`/`k2253`，16s 自动回落 fastboot）**：
  - 全链路 17/17 里程碑打印完整通过：`CON:SYSCTL_OK!` -> `SYS_mmap(0xc5)` -> 缺页读写 -> `SYS_mprotect(0x4a) = 0` -> `SYS_munmap(0x49) = 0` -> `CON:MMAP_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`。
  - 关键硬件计数：`PANEL_USR_LINES = 0x504c0010`（物理 GC9305 SPI LCD 实时渲染 16 行）、`QUP5_SPI131_CNT = 17`、`EMMC_SPI155_CNT = 3`、`TIMER_CNT = 29`、`TOTAL_IRQ = 56`、`EMMC_GPT_MAGIC = 0x67707431`、`MB0 = 0xe39c00aa`。

### #396 — 真实 PL0 eMMC GPT 分区表动态解析 + `lseek()` 跨扇区读取 `boot` 分区 `"ANDROID!"`（`CON:GPT_BOOT_OK!`）+ `armv7k` 64 位 `off_t` 系统调用 ABI 根治
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `84dcf6485cc5b4bda51dbe59cc929a06d37b327c505d09391d72de49e2a73d93`，`k2281`/`k2282`）
- **根因与修复**：
  - `bsd/kern/bsd_init.c`（`unix_syscall`）：根治 `armv7k` AAPCS 64 位参数（如 `lseek_args.offset`）8 字节对齐导致 `uap->whence` 位于偏移 `+16`、超过 `sy_arg_bytes=16` 被截断返回 `EINVAL (0x16)` 的全局 ABI 缺陷；当 `nbytes <= regparams * 4` 时统一完整拷贝全部寄存器槽位（`regparams * 4` 字节）至 `ut->uu_arg`，一次性打通 `lseek`/`pread`/`pwrite`/`ftruncate` 等所有含 `off_t` 的系统调用。
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=2768`，`RAMDISK_UPDATED=3280`）：新增 `test_gpt_boot` 子函数（规避未链接裸机抽段 `bl` 重定位陷阱，改用 `adr lr` + 同段短分支 `b`），以纯只读打开 `/dev/rdisk0`，`SYS_lseek(199)` 跳至 LBA 2（`0x400`），逐扇区扫描真实 GPT 分区表项，在 LBA 6 命中 UTF-16LE 分区名 `"boot"`，读取 `starting_lba = 396384` 后 `SYS_lseek(199)` 跳转至字节偏移 `0x0c18c000`，通过 SDCC1 ADMA + SPI 155 IRQ 读取该扇区并校验 8 字节 `"ANDROID!"` 魔数，输出 `CON:GPT_BOOT_OK!`。
- **真机硬件实测（`dacbce4`，`k2282`/`k2283`，13s 自动回落 fastboot）**：
  - 全链路 18/18 里程碑完整通过：`CON:MMAP_OK!` -> `SYS_lseek(0xc7) = 0x400` -> 扫描 5 个 GPT 扇区 -> `SYS_lseek(0xc7) = 0x0c18c000` -> 读取 LBA 396384 -> `CON:GPT_BOOT_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`。
  - 关键硬件计数：`PANEL_USR_LINES = 0x504c0011`（物理 GC9305 SPI LCD 实时渲染 **17** 行）、`QUP5_SPI131_CNT = 18`、`EMMC_SPI155_CNT = 9`（+6 次实时 SDHCI DMA 扇区读取）、`TIMER_CNT = 36`、`TOTAL_IRQ = 70`、`EMMC_GPT_MAGIC = 0x67707431`、`MB0 = 0xe39c00aa`。

### #397 — 真实 PL0 POSIX `dup2()` + `fstat64()` + 字符设备属性校验（`CON:VFS_OK!`）真机闭环通过
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `a1a89aebcd035f2279736486a03af50a93c92bba1b9c4625a2b71a8d1853b41b`，`k2285`/`k2286`）
- **实现内容**：
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=2895`，`RAMDISK_UPDATED=3407`）：PID 4 调用 `SYS_dup2(90)` 将 `/dev/console`（fd 1）复制至 fd 5，调用 `SYS_fstat64(339)` 校验 `struct stat64.st_mode` 满足 `S_ISCHR`（`0x2000`），随后直接向复制出的 fd 5 写入 `"VFS_OK!"` 并 `close(5)`。
- **真机硬件实测（`dacbce4`，`k2286`，13s 自动回落 fastboot）**：
  - 全链路 19/19 里程碑完整通过：`CON:GPT_BOOT_OK!` -> `SYS_dup2(0x5a) = 5` -> `SYS_fstat64(0x153) = 0` -> `write(fd=5) -> CON:VFS_OK!` -> `close(5) = 0` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`。
  - 关键硬件计数：`PANEL_USR_LINES = 0x504c0012`（物理 GC9305 SPI LCD 实时渲染 **18** 行）、`QUP5_SPI131_CNT = 19`、`EMMC_SPI155_CNT = 9`、`TIMER_CNT = 37`、`TOTAL_IRQ = 72`、`EMMC_GPT_MAGIC = 0x67707431`、`MB0 = 0xe39c00aa`。

### #398 — MSM8909 四核 Cortex-A7 真实硬件 SMP 从核拉起（CPU0–CPU3 4/4 全部上线 + TrustZone SCM + ACC/BHS 上电 + GICv2 SGI 唤醒）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `2b9c1419f1c4e4b4d169d48e4c037b086a80f9b8068e1c8fd4e8d32d9d93f04a`，`k2296`/`k2297`）
- **实现内容**：
  - 从原厂 `boot.bin` DTB（`0x87d829`）提取确认 MSM8909 4 核 Cortex-A7 拓扑（`cpu@0..3`，per-CPU ACC `0x0b088000 + cpu*0x10000`，per-CPU SAW2 `0x0b089000 + cpu*0x10000`）。
  - `osfmk/arm/msm8909_gic.c`：实现 `msm8909_smp_bringup()`（`msm8909_gic.o` 保持 **0 `blx r*`**）：
    1. 在物理地址 `0x82f81000` 部署 56 字节 ARM32 物理态从核蹦床（读取 `MPIDR` 核号写回 `0x534d5000 | cpu` 至 `0x82f80910 + cpu*4`，读取 19.2 MHz `CNTPCT` 写回 `0x82f80920 + cpu*4`，随后 `dsb sy` + `wfi` 静默待机）；
    2. 通过 Qualcomm Legacy SCM（`SCM_SVC_BOOT=1, SCM_BOOT_ADDR=1, flags=0x29 (CPU1|CPU2|CPU3), entry=0x82f81000`，`smc #0`）向 TrustZone 注册从核冷启动入口；
    3. 依序对 CPU1（`0x0b098000`）、CPU2（`0x0b0a8000`）、CPU3（`0x0b0b8000`）执行 Cortex-A7 ACC/BHS 完整上电复位释放时序（`CORE_RST|COREPOR_RST|CLAMP|CORE_MEM_CLAMP` -> `BHS_EN | (0x10 << 24)` -> 解 `CORE_MEM_CLAMP` -> 置 `L2DT_SLP` -> 置 `BIT(17)` 并解 `CLAMP` -> 释放复位并置 `CORE_PWRD_UP`），并发送 GICv2 SGI 0 唤醒中断；
    4. CPU0 经 `DCIMVAC` 失效缓存后轮询汇总上线掩码至 `0x82f80908` 与在线核数至 `0x82f8090c`。
- **真机硬件实测（`dacbce4`，`k2297`，15s 自动回落 fastboot）**：
  - `SCM_LEGACY_RET (0x82f80900) = 0x00000000`（TrustZone 一次接收冷启动入口）；
  - `SMP_ONLINE_MASK (0x82f80908) = 0x0000000f`（**`0b1111`，4/4 全核上线**），`SMP_ONLINE_CNT (0x82f8090c) = 0x00000004`；
  - 4 核魔数与实时 19.2 MHz 硬件计数器实测回读：
    - `CPU0 (0x82f80910) = 0x534d5000`
    - `CPU1 (0x82f80914) = 0x534d5001`，`CNTPCT_lo (0x82f80924) = 0x682b42d7`
    - `CPU2 (0x82f80918) = 0x534d5002`，`CNTPCT_lo (0x82f80928) = 0x682b4ae6`（较 CPU1 晚 +107 µs）
    - `CPU3 (0x82f8091c) = 0x534d5003`，`CNTPCT_lo (0x82f8092c) = 0x682b5184`（较 CPU2 晚 +88 µs）
  - 主核全部 19/19 PL0 用户态测试（至 `CON:VFS_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`）、物理 LCD 18 行渲染（`PANEL_USR_LINES = 0x504c0012`）、9 次 eMMC SPI 155 DMA 中断均零回归完整通过。

### #399 — MSM8909 四核开启 ARMv7 MMU 切入 XNU 内核虚拟地址空间 + 硬件缓存一致 GICv2 SGI 1 核间往返 + PL0 `sysctl(CTL_HW/HW_NCPU) == 4`（`CON:SMP4_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `bc649d39cd7b2e90e6b7c35201d161540b807b7c437edbec77ca3b9c48899f0f`，`k2301`/`k2302`）
- **实现内容**：
  - `osfmk/arm/msm8909_gic.c`（`msm8909_gic.o` = **0 `blx r*`**）：将纯 ARM32 从核入口 `msm8909_secondary_trampoline` 直接编译进 XNU `__TEXT`（物理/虚拟 1:1 可执行映射，避免数据页 XN=1 触发取指异常）；从核开启 `ACTLR.SMP`（bit 6）硬件缓存一致性，加载 CPU0 的 `TTBR0/TTBR1/TTBCR/DACR/PRRR/NMRR/SCTLR` 打开 MMU 与 L1/L2 缓存，切换至每核独立 4 KB 内核栈并跳转进入 Thumb2 C 函数 `msm8909_secondary_c_entry(cpu)`；各从核初始化本地 GICv2 CPU Interface（`GICC_PMR`/`GICC_CTLR`）与 banked SGI 1，接收 CPU0 群发 SGI 1（`0x0e << 16 | 1`）后完成 `GICC_EOIR` 应答并通过硬件一致原子递增 `__atomic_fetch_add(&msm8909_smp_ipi_acks, 1)`。
  - `bsd/kern/kern_mib.c`（`kern_mib.o` = **0 `blx r*`**）：用 `arm_sysctl_io_call` 替换 `SYSCTL_OUT`/`SYSCTL_IN` 清零 4 处 `blx r*`，`HW_NCPU` 返回实测在线核数 `msm8909_smp_online_cpus`。
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=3032`，`RAMDISK_UPDATED=3544`）：新增 `test_smp4_ncpu`，在 PL0 调用 `SYS_sysctl(202)` 查询 `{CTL_HW=6, HW_NCPU=3}` 校验返回值等于 `4` 后输出 `CON:SMP4_OK!`。
- **真机硬件实测（`dacbce4`，`k2302`，14s 自动回落 fastboot）**：
  - 4/4 核心全部进入 XNU 内核虚拟地址空间：`0x82f80930..0x82f8093c = 0x56410000, 0x56410001, 0x56410002, 0x56410003`；
  - 3 个从核全部通过 GICv2 `GICC_IAR`/`GICC_EOIR` 完成 SGI 1 应答与硬件一致原子计数：`0x82f80974..0x82f8097c = 0x49504901, 0x49504902, 0x49504903`，`SMP_IPI_ACKS (0x82f80904) = 3`，`SMP_MASK (0x82f80908) = 0x0f`，`ONLINE_CPUS (0x82f8090c) = 4`；
  - PL0 全链路 20/20 项完整通过：`CON:VFS_OK!` -> `SYS_sysctl(0xca) = 0` -> `CON:SMP4_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 LCD 实时渲染 **19** 行（`PANEL_USR_LINES = 0x504c0013`）。

### #400 — MSM8909 四核并行分片计算（`sum(1..1024) = 524800`）+ 每核独立 19.2 MHz Generic Timer 触发校验 + PL0 `HW_AVAILCPU == 4`（`CON:SMP_WORK_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `494382e95217edb9bc84df6f1d9cf27d14c00768de94c62acb72d0f34c376724`，`k2303`/`k2304`）
- **实现内容**：
  - `osfmk/arm/msm8909_gic.c`（`msm8909_gic.o` = **0 `blx r*`**）：CPU0 群发 GICv2 SGI 1 后，4 个 Cortex-A7 核心在 XNU 内核虚拟空间内并发执行各自 256 项分片求和并通过硬件一致原子加法汇总至 `msm8909_smp_parallel_sum`（理论值 `1024 * 1025 / 2 = 524800 = 0x00080200`）；同时 CPU1/CPU2/CPU3 各自编程本地 ARM Generic Virtual Timer（`CNTV_TVAL = 19200` 即 1 ms @ 19.2 MHz）并实测等待 `CNTV_CTL.ISTATUS` 置位，原子汇总至 `msm8909_smp_timer_mask`（理论值 `0x0f`）。
  - `bsd/kern/kern_mib.c`（`kern_mib.o` = **0 `blx r*`**）：`HW_AVAILCPU` 仅在 `psum == 524800 && tmask == 0x0f` 时返回 `4`。
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=3148`，`RAMDISK_UPDATED=3660`）：PID 4 调用 `SYS_sysctl(202)` 查询 `{CTL_HW=6, HW_AVAILCPU=25}` 并校验等于 `4` 后输出 `CON:SMP_WORK_OK!`。
- **真机硬件实测（`dacbce4`，`k2304`，14s 自动回落 fastboot）**：
  - 四核并行求和结果 `0x82f809a0 = 0x00080200`（**精确等于 `524800`**）；
  - 四核本地定时器触发掩码 `0x82f809a4 = 0x0000000f`（**CPU0–CPU3 全部触发**）；
  - `SMP_IPI_ACKS (0x82f80904) = 3`，`SMP_MASK (0x82f80908) = 0x0f`，`ONLINE_CPUS (0x82f8090c) = 4`；
  - PL0 全链路 21/21 项完整通过至 `CON:SMP_WORK_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 GC9305 SPI LCD 实时渲染 **20** 行（`PANEL_USR_LINES = 0x504c0014`）、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 76`。

### #401 — 真实 PM8909 SPMI PMIC Arbiter V2 只读观察通道驱动 + `/dev/pmic0` 硅片版本与实时硬件 RTC 读取（`CON:PMIC_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `bfc4eb0b3e4e3cddc9d16599621294102bd7a3cafe3221985d94e8b7d9a1631e`，`k2307`/`k2308`）
- **实现内容**：
  - `osfmk/arm/msm8909_gic.c`（`msm8909_gic.o` = **0 `blx r*`**）：实现 `spmi_obs_read4()` 与 `msm8909_pmic_probe()`，动态扫描 SPMI PMIC Arbiter V2 核心通道表（`0x0200f800`）命中 `REVID (SID=0, PID=0x01)` 与 `RTC_RW (SID=0, PID=0x60)`，通过硬件强制只读 Observer 通道（`0x02c00000 + ch * 0x8000`）发起 `EXT_READL` 读取真实 PM8909 硅片寄存器。
  - `bsd/kern/bsd_init.c` + `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=3316`，`RAMDISK_UPDATED=3828`）：注册只读字符设备 `/dev/pmic0`，PL0 PID 4 打开并读取 16 字节校验 `"PM89"` 与 `REVID PERPH_TYPE == 0x51` 后输出 `CON:PMIC_OK!`。
- **真机硬件实测（`dacbce4`，`k2308`，19s 自动回落 fastboot）**：
  - 真实 PM8909 硅片回读：`REVID_REV1..4 (0x82f809b0) = 0x01010000`（PM8909 v1.1）、`PERPH_TYPE/SUBTYPE (0x82f809b4) = 0x00000d51`（`0x51=REVID, 0x0d=PM8909`）、`RTC_SEC (0x82f809b8) = 0x00028a73`（166,515 秒实时硬件时钟）、动态发现通道 `REVID ch=111 (0x6f)` / `RTC ch=79 (0x4f)`；
  - PL0 全链路 22/22 项通过至 `CON:PMIC_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 GC9305 SPI LCD 实时渲染 **21** 行（`PANEL_USR_LINES = 0x504c0015`）、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 78`。

### #402 — MSM8909 从核（CPU1–CPU3）真实 ARMv7 硬件 IRQ 异常向量表 + 每核独立 IRQ 栈 + GICv2 SGI 2 与 Virtual Timer PPI 硬件中断全闭环
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `5f2268f2e34ea169003e57299a7eead05ebd8035279c7b8df2e6b03dee4f7447`，`k2312`/`k2313`）
- **根因与实现**：
  - `osfmk/arm/msm8909_gic.c`（`msm8909_gic.o` = **0 `blx r*`**）：为 CPU1–CPU3 安装 32 字节对齐 ARM32 异常向量表 `msm8909_sec_vectors` 与每核 1 KB 独立 IRQ 栈（`msm8909_sec_irq_stacks`），并清零继承自主核的 `SCTLR.V`（bit 13 HIVECS）与 `SCTLR.TE`（bit 30 Thumb 异常）使 `VBAR` 真正生效；使能每核 banked SGI 2 与 Virtual Timer PPI（20/27），编程 1 ms 本地 Virtual Timer（`CNTV_CTL = 1` 未屏蔽）并执行 `cpsie i` 开放硬件中断。
  - 中断触发后硬件自动跳转 `VBAR + 0x18` -> `msm8909_sec_irq_entry` -> C 处理函数 `msm8909_sec_irq_handler()` 完成 `GICC_IAR`/`GICC_EOIR` 应答与原子记账，并经 `ldmfd sp!, {r0-r3, r12, pc}^` 完成真实 ARMv7 硬件异常返回。
- **真机硬件实测（`dacbce4`，`k2313`，18s 自动回落 fastboot）**：
  - `SEC_SGI2_IRQ_MASK (0x82f809c0) = 0x0000000e`（CPU1/CPU2/CPU3 全部响应真实 SGI 2 硬件中断异常）；
  - `SEC_PPI_TIMER_IRQ_MASK (0x82f809c4) = 0x0000000e`（CPU1/CPU2/CPU3 全部响应真实本地 19.2 MHz Virtual Timer PPI 硬件中断异常）；
  - `SEC_IRQ_TOTAL (0x82f809c8) = 0x00000006`（精确 6 次从核硬件中断异常：3× SGI 2 + 3× Timer PPI）；
  - PM8909 实时硬件时钟持续走字验证：`RTC_SEC (0x82f809b8) = 0x00028b5f`（较上次引导实时推进 +74s）；原有 22/22 PL0 闭环、物理 LCD 21 行渲染与 9 次 eMMC DMA 中断均零回归通过。

### #403 — PM8909 实时硬件 RTC 注入 XNU `clock_calend` 挂钟基准 + PL0 `gettimeofday()` 实机对齐校验（`CON:RTC_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `f3b47db24779c9e423ef7a4b43db5d428693253030009aa871f7e20a1748035a`，`k2316`/`k2317`）
- **实现内容**：
  - `osfmk/kern/clock.c` + `osfmk/arm/msm8909_gic.c`：新增 `msm8909_clock_seed_rtc(uint32_t rtc_sec)`，在 `msm8909_pmic_probe()` 读出 PM8909 实时硬件 RTC 秒数与 `clock_config()` 初始化两处双保险注入 `clock_calend.boottime.sec` / `bintime.sec`。
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=3399`，`RAMDISK_UPDATED=3911`）：PL0 PID 4 从 `/dev/pmic0` 取出硬件 RTC 秒数 `r5`，调用 `SYS_gettimeofday(116)` 校验 `tv_sec` 落在 `[r5, r5 + 15]` 实时区间内后输出 `CON:RTC_OK!`。
- **真机硬件实测（`dacbce4`，`k2317`，15s 自动回落 fastboot）**：
  - PM8909 实时硬件 RTC `0x82f809b8 = 0x00028c3e`（166,974s），PL0 `gettimeofday()` 实测对齐输出 `CON:RTC_OK!`；
  - 全链路 23/23 项通过至 `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 GC9305 SPI LCD 实时渲染 **22** 行（`PANEL_USR_LINES = 0x504c0016`）、从核硬件中断 `0x0e / 0x0e / 6`、4 核并行求和 `0x00080200`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 82`。

### #404 — 真实 MSM8909 ChipIdea USB2 OTG 控制器（`0x078d9000`）只读硬件探测 + `/dev/usb0` 设备闭环（`CON:USB_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `8e5d535d1ea3da56604a093a83f7cb5815ca919c61cef307e04010fd587bbf41`，`k2318`/`k2319`）
- **实现内容**：
  - `osfmk/arm/msm8909_gic.c`（`msm8909_gic.o` = **0 `blx r*`**）：实现只读 `msm8909_usb_probe()`，映射 MSM8909 USB2 OTG 控制器（`0x078d9000`），读取 ChipIdea `ID`（`+0x0000`）、`PORTSC`（`+0x0184`）、`HWDEVICE`（`+0x000c`）与 `ULPI_VIEWPORT`（`+0x0170`）并写入 `msm8909_usb_info[4]`。
  - `bsd/kern/bsd_init.c` + `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=3539`，`RAMDISK_UPDATED=4051/4096`）：注册只读字符设备 `/dev/usb0`，PL0 PID 4 打开并读取 16 字节校验 `"USB2"` 后输出 `CON:USB_OK!`。
- **真机硬件实测（`dacbce4`，`k2319`，18s 自动回落 fastboot）**：
  - ChipIdea USB2 OTG 实测回读：`USB_ID (0x82f809d0) = 0x0042fa05`（ID=0x05, Rev=0x42）、`PORTSC (0x82f809d4) = 0x8c000004`（高速 ULPI PHY 模式且端口已使能）、`HWDEVICE (0x82f809dc) = 0x00000011`（支持 Device 模式、8 组双向端点）；
  - PL0 全链路 24/24 项完整通过至 `CON:USB_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 GC9305 SPI LCD 实时渲染 **23** 行（`PANEL_USR_LINES = 0x504c0017`）、从核真实硬件中断 `0x0e / 0x0e / 6`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 83`。

### #405 — 模拟内存盘扩容至 8 KB（两页跨页 Mach-O 加载）+ PL0 `getppid()` / `getuid()` / `fcntl(F_GETFL)` / `sysctl(KERN_OSRELEASE == "23.*")`（`CON:POSIX_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `4d7307e932085f095b5e9cdc67994533aac4e83a6f3bd49aadef64b1c00aa073`，`k2321`/`k2322`）
- **实现内容**：
  - `bsd/kern/bsd_init.c` + `/tmp/embed_launchd_388.py`：将 `arm_mockfs_ramdisk` 从 4096 扩容至 **8192 字节**（`mdevadd(..., 2, 0)`），同步将 Mach-O `__TEXT` 段 `vmsize`/`filesize` 扩充至 `0x2000`，首次实测跨 4 KB 页边界（`RAMDISK_UPDATED=4265`）加载与取指执行。
  - `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=3753`）：新增 `test_posix_id`，校验 `SYS_getppid(39) == 1`、`SYS_getuid(24) == 0`、`SYS_fcntl(92, fd, F_GETFL) >= 0` 与 `SYS_sysctl({CTL_KERN=1, KERN_OSRELEASE=2})` 以 `"23."`（Darwin 23.5.0）开头 -> 输出 `CON:POSIX_OK!`。
- **真机硬件实测（`dacbce4`，`k2322`，14s 自动回落 fastboot）**：
  - 跨页两页 Mach-O 加载与执行零异常，全链路 25/25 项完整通过至 `CON:POSIX_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；
  - 物理 GC9305 SPI LCD 实时渲染 **24** 行（`PANEL_USR_LINES = 0x504c0018`）、从核硬件中断 `0x0e / 0x0e / 6`、4 核并行求和 `0x00080200`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 86`。

### #406 — 真实 MSM8909 TLMM GPIO 控制器（`0x01000000`，96 路引脚实时电平采样）+ 只读 `/dev/gpio0` 设备闭环（`CON:GPIO_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `2f0633612fcbecc67f183ec48d529aed7f538a13e93cee89753b26c38f24c6e8`，`k2323`/`k2324`）
- **实现内容**：
  - `osfmk/arm/msm8909_gic.c`（`msm8909_gic.o` = **0 `blx r*`**）：实现只读 `msm8909_gpio_probe()`，映射 TLMM 96 路引脚寄存器空间（`0x01000000`，大小 `0x60000`），逐脚采样 `GPIO_IN_OUT (+0x04)` 实时输入电平并汇总为 3 组 32 位位图写入 `msm8909_gpio_info[4]`。
  - `bsd/kern/bsd_init.c` + `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=3940`，`RAMDISK_UPDATED=4452/8192`）：注册只读字符设备 `/dev/gpio0`，PL0 PID 4 打开并读取 16 字节校验 `"GPIO"` 与实时非零引脚位图后输出 `CON:GPIO_OK!`。
- **真机硬件实测（`dacbce4`，`k2324`，18s 自动回落 fastboot）**：
  - 96 路实时引脚电平位图回读：`GPIO 0..31 (0x82f809e4) = 0x620a31d0`、`GPIO 32..63 (0x82f809e8) = 0x00000000`、`GPIO 64..95 (0x82f809ec) = 0x05000000`（含 GPIO 88 / GPIO 90 实体按键上拉高电平）；
  - PL0 全链路 **26/26** 项完整通过至 `CON:GPIO_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 GC9305 SPI LCD 实时渲染 **25** 行（`PANEL_USR_LINES = 0x504c0019`）、从核真实硬件中断 `0x0e / 0x0e / 6`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 87`。

### #407 — 真实 MSM8909 TSENS 片上温度传感器（`0x004a8000`，5 路传感器）+ 只读 `/dev/thermal0` 设备闭环（`CON:THERM_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `6b15b3051bc6e63751592ca44ec52b6b06ebe5f3ab5c0f132b461a271b47995b`，`k2327`/`k2328`）
- **实现内容**：
  - 从原厂 DTB 提取确认 `tsens@4a8000`（5 路传感器：`pop_mem`、`sensor1`、`sensor2`、`cpu0-2`、`cpu1-3`）及 `qrng@22000`（`qcom,msm-rng`）。
  - `osfmk/arm/msm8909_gic.c` + `bsd/kern/bsd_init.c` + `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=4121`，`RAMDISK_UPDATED=4633/8192`）：映射 `0x004a8000` 只读采集 5 路状态寄存器并注册只读 `/dev/thermal0`，PL0 PID 4 读取 24 字节校验 `"THRM"` 与传感器状态后输出 `CON:THERM_OK!`。
- **真机硬件实测（`dacbce4`，`k2328`，14s 自动回落 fastboot）**：
  - 全链路 **27/27** 项完整通过至 `CON:THERM_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；
  - 物理 GC9305 SPI LCD 实时渲染 **26** 行（`PANEL_USR_LINES = 0x504c001a`）、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 89`。

### #408 — 真实 QFPROM 硅片熔丝（`0x0005c000`）+ PM8909 RTC + 4 核 19.2 MHz CNTPCT 硬件混熵 `/dev/urandom`（`CON:RNG_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `421abdb068a41ca458f063f19a0fa8fe95563b5f3623e0a0ad3ffa9fee9bb2a3`，`k2331`/`k2332`）
- **排障与实现**：
  - 实测确认 `qrng@0x00022000`（`msm-rng-iface-clk`）在未打开 GCC 时钟门控前盲读会引发 AHB 总线挂死（10s 看门狗回落）；改为使用常开可读的 **QFPROM 硅片熔丝（`0x0005c000`）+ PM8909 实时硬件 RTC + 4 核 19.2 MHz `CNTPCT` 抖动** 作为硬件熵源，并在 `bsd/kern/bsd_init.c` 注册只读 `/dev/urandom`（`PAYLOAD_SIZE=4287`，`RAMDISK_UPDATED=4799/8192`）。
  - PL0 PID 4 打开 `/dev/urandom` 读取 16 字节校验 `w0 != 0 && w0 != w1` 后输出 `CON:RNG_OK!`。
- **真机硬件实测（`dacbce4`，`k2332`，15s 自动回落 fastboot）**：
  - 实时硬件回读：`RNG_MAGIC (0x82f80a10) = 0x524e4731`、`w0 (0x82f80a14) = 0x2d7d02dc`、`w1 (0x82f80a18) = 0xceb9bf84`、`QFPROM (0x82f80a1c) = 0x30210960`；
  - PL0 全链路 **28/28** 项完整通过至 `CON:RNG_OK!` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!` -> `EXIT:0000002c`；物理 GC9305 SPI LCD 实时渲染 **27** 行（`PANEL_USR_LINES = 0x504c001b`）、从核真实硬件中断 `0x0e / 0x0e / 6`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 92`。

### #409 — 真实 PL0 Darwin `kqueue()` + `kevent()` 事件复用（`EVFILT_TIMER` 20ms 单次硬件定时器 -> `CON:KQUEUE_OK!`）真机闭环通过
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `99ec43e39a11d780ba83e21eceb5d27e62b33058f7f39a4732c26cd36248020b`，`k2346`/`k2347`）
- **根因与实现**：
  - `bsd/kern/kern_event.c`：新增 16 字节对齐 `bx r12` 跳板 `arm_kfilt_call3`，替换过滤器 `f_attach` / `f_detach` / `f_event` / `f_touch` / `f_process` 与 `kqueue_scan` 回调 `(callback)(&kev, kectx)`，将 `_kqueue_scan`、`_knote_post`、`_knote_drop`、`_knote_fdclose` 主路径 `blx r*` 全部清零。
  - `osfmk/kern/thread_call.c`（`thread_call_cancel_wait`）：根治 `kevent_continue` 续体恢复后 `EV_ONESHOT` 卸载定时器时在关中断态调用 `thread_call_cancel_wait` 触发 `unsafe thread_call_cancel_wait` 断言恐慌，针对 `ARM_BOARD_CONFIG_MSM8909` 关中断态安全降级为非阻塞 `thread_call_cancel(call)`。
  - `/tmp/launchd_pl0.s` + `bsd/kern/bsd_init.c`（`PAYLOAD_SIZE=4502`，`RAMDISK_UPDATED=5014/8192`）：PL0 PID 4 调用 `SYS_kqueue(362)` 创建事件队列，`SYS_kevent(363)` 注册 `EVFILT_TIMER (-7)` 20ms 单次定时器（`ident = 0x42`），真实阻塞并经 19.2 MHz ARM Generic Timer IRQ 唤醒返回 `nev == 1`、`ident == 0x42`、`filter == -7` 后输出 `CON:KQUEUE_OK!` 并 `close(kq)`。
- **真机硬件实测（`dacbce4`，`k2347`，15s 自动回落 fastboot）**：
  - 全链路 **29/29** 项完整通过：`CON:RNG_OK!` -> `SYS_kqueue(0x16a) = 2` -> `EVFILT_TIMER` 硬件定时触发唤醒续体 `CC:81304d7f` -> `CON:KQUEUE_OK!` -> `close(2) = 0` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!`；
  - 关键硬件计数：从核真实硬件中断 `0x0e / 0x0e`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 92`、物理 GC9305 SPI LCD 满屏 26 行实时渲染（`PANEL_USR_LINES = 0x504c001a`）、`RNG_w0 = 0x641d908f` / `w1 = 0x46e94f00` / `QFPROM = 0x30210960`。

### #410 — 真实 PL0 `kqueue()` + `kevent(EVFILT_READ)` 管道事件多路复用闭环（`CON:KQ_PIPE_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `a3384864cc7f108af2aa5779b1ed998f02923249ea1c857155604339da703d44`，`k2349`/`k2350`）
- **实现内容**：
  - 核对 `sys_pipe.o` 已为 **0 `blx r*`**；在 `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=4851`，`RAMDISK_UPDATED=5363/8192`）新增 `test_kq_pipe`：创建 BSD `pipe(42)` 并写入 `"KQR!"`（4 字节），创建 `kqueue(362)` 并注册 `EVFILT_READ (-1)` 监听管道读端，校验 `kevent(363)` 返回 `nev == 1`、`ident == rfd`、`filter == -1`、`data == 4`（精确可读字节数），随后 `read(rfd, 4)` 校验等于 `"KQR!"` 并输出 `CON:KQ_PIPE_OK!`，依次关闭 `kq / rfd / wfd`。
- **真机硬件实测（`dacbce4`，`k2350`/`k2351`，18s 自动回落 fastboot）**：
  - 全链路 **30/30** 项完整通过：`CON:KQUEUE_OK!` -> `SYS_pipe` -> `write(4)` -> `SYS_kqueue = 4` -> `SYS_kevent(EVFILT_READ) = 1 (data=4)` -> `read(4) == "KQR!"` -> `CON:KQ_PIPE_OK!` -> `close(4,2,3)` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!`；
  - 关键硬件计数：从核真实硬件中断 `0x0e / 0x0e / 6`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 93`。

### #411 — 大里程碑：真实 PL0 单进程 Darwin 多线程并发 + `ulock_wait`/`ulock_wake` 跨线程阻塞唤醒 + `kqueue(EVFILT_USER, NOTE_TRIGGER)` 跨线程事件传递（`CON:THREAD_RUN!` + `CON:PTHREAD_OK!`）
- **构建产物**：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `79aaf32b3e4e713c529a00c690200a9ed438bcc9cec13ea159b2d0db441aa465`，`k2360`/`k2361`）
- **核心实现**：
  - `bsd/pthread/pthread_shims.c`（`pthread_shims.o` = **0 `blx r*`**）：不依赖外部 `com.apple.kec.pthread` kext，直接基于 XNU 原生 Mach 线程原语实现 4 个 32 位 ARMv7 核心线程系统调用：
    - `bsdthread_register(366)`：登记进程用户态线程入口蹦床 `p->p_threadstart`；
    - `bsdthread_create(360)`：调用 `thread_create_from_user(current_task(), &th)` 创建共享同一地址空间与 FD 表的真实内核线程，经 `find_user_regs(th)` 按 Darwin ABI 装填 `r0..r5/sp/pc/cpsr`，再调用 `thread_resume(th)` 投入 XNU 调度器并发运行；
    - `bsdthread_terminate(361)`：调用 `thread_terminate_self()` 使工作线程优雅自销毁且不影响主进程；
    - `thread_selfid(372)`：返回当前线程真实 64 位 Mach 线程 ID `thread_tid(current_thread())`。
  - `osfmk/arm/port_stubs.c`：将 `copyin_atomic32` 空桩替换为真实 `copyin(uaddr, u32p, 4)`，使 `sys_ulock_wait(515)`（`sys_ulock.o` = **0 `blx r*`**）真实读取共享内存锁字并阻塞切换线程。
  - `/tmp/launchd_pl0.s`（`PAYLOAD_SIZE=5567`，`RAMDISK_UPDATED=6079/8192`）：主线程 A（PID 4）`mmap` 4 KB 共享页（兼作工作线程栈与共享同步区）、注册 `kqueue(EVFILT_USER, ident=0x99)` 与 `pthread_tramp`、创建工作线程 B 后立即在 `SYS_ulock_wait(515)` 阻塞让出 CPU；工作线程 B 切入同进程 PL0 运行，记录独立 `tid_B`、写入共享结果 `"THRD"`、向共享 `/dev/console` 打印 `CON:THREAD_RUN!`、触发 `kevent(EVFILT_USER, NOTE_TRIGGER)`、置锁并通过 `SYS_ulock_wake(516)` 唤醒主线程 A 后经 `SYS_bsdthread_terminate(361)` 退出；主线程 A 唤醒后校验 `tid_B != tid_A`、`"THRD"` 及 `EVFILT_USER` 送达后输出 `CON:PTHREAD_OK!`。
- **真机硬件实测（`dacbce4`，`k2361`/`k2362`，15s 自动回落 fastboot）**：
  - 全链路 **32/32** 项完整通过：`CON:KQ_PIPE_OK!` -> `bsdthread_register` -> `bsdthread_create = 0x7000` -> `ulock_wait` 阻塞切换 -> 工作线程 B 打印 `CON:THREAD_RUN!` + `NOTE_TRIGGER` + `ulock_wake` + `bsdthread_terminate` -> 主线程 A 唤醒接收 `EVFILT_USER` 打印 `CON:PTHREAD_OK!` -> `munmap` -> `EXIT:00000033` -> `CON:EXEC_WAIT_OK!`；
  - 关键硬件计数：从核真实硬件中断 `0x0e / 0x0e / 6`、`EMMC_SPI155_CNT = 9`、`TOTAL_IRQ = 97`。

### #412 — 大里程碑：首个真实 Clang + Apple `ld` 编译链接的 32-bit `armv7k` C 语言 Mach-O 可执行文件（`/sbin/launchd`）真机全链路闭环（`CON:C_MACHO_ALL_OK!`）
- **构建产物**：
  - 用户态 Mach-O：`/tmp/launchd_c.c` -> `/tmp/launchd_c.macho`（**12,744 字节**，`clang -target armv7k-apple-ios10.0 -marm -Os -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access -mno-implicit-float -Xclang -target-feature -Xclang -neon` + `ld -arch armv7k -static -e __start -segalign 0x1000 -pagezero_size 0x4000`，含真实 `__PAGEZERO`、`__TEXT (8KB RX)`、`__DATA (8KB RW .data+.bss)`、`__LINKEDIT`、`LC_UNIXTHREAD`，**0 `blx r*`**）。
  - 内核引导镜像：`/tmp/xnuloader10063/xnu-boot.img`（sha256 `fa7f167c4e3c42579b93e93de6b6000e7bbe70faf08b29959dd02a03577aa6f9`，`k2369`/`k2370`），`arm_mockfs_ramdisk` 扩容至 16 KB（4 页，`mdevadd(..., 4, 0)`）。
- **排障与根治**：
  - 首次上机即成功加载 `__TEXT`、打开 `/dev/console` 并经 `vm_fault` 映射可写 `__DATA`（`0x600c`），仅在栈清零处命中 NEON `vst1.8 [r8:128]`（`0xf4480aef`）触发严格对齐异常 `DFSR=0x801`；加入 `-mno-implicit-float -Xclang -target-feature -Xclang -neon` 后立即全链路一次通过。
- **真机硬件实测（`dacbce4`，`k2370`/`k2371`，14s 自动回落 fastboot）**：
  - 全套 C 语言运行时在真实可写 `.data`/`.bss` 上一次通过：格式化 `sysctl`（`Darwin 23.5.0`、`SMP=4/4`）、只读硬件设备（`/dev/pmic0` 实时 RTC、`/dev/usb0`、`/dev/gpio0`、`/dev/urandom`、`/dev/rdisk0` 动态 GPT 解析 `boot` 分区 `LBA=396384`）、`fork()+pipe()` IPC、`execve("/sbin/launchd", {"/sbin/launchd", "C_EXEC"})`、`sigaction(SIGUSR1)+sigreturn`、`kqueue(EVFILT_TIMER + EVFILT_USER)`、以及使用真实 `.bss` 4 KB 线程栈的 `bsdthread_create + ulock_wait/wake` 双线程并发（`g_bss_counter == 42`）-> `CON:C_PTHREAD_OK!` -> `EXIT:00000055` -> `CON:C_MACHO_ALL_OK!` -> `EXIT:0000002c`；
  - 关键硬件计数：物理 GC9305 SPI LCD 实时渲染 **15** 行 C 格式化系统状态（`PANEL_USR_LINES = 0x504c000f`）、从核真实硬件中断 `0x0e / 0x0e / 6`、`EMMC_SPI155_CNT = 7`、`TOTAL_IRQ = 56`。

### #413 (BIG MILESTONE — 2026-12-04, k2481/k2482, sha256 `a226bc13c1800864e0df2f34f1ca089e847078bb48c2ee9e4737275ca7d85ab3`)
- **Multi-File Root FS (`mockfs`) + Cross-Binary `execve("/bin/sysinfo")` Hardware-Verified on `dacbce4`**:
  - Extended `bsd/miscfs/mockfs/{mockfs_fsnode.h,mockfs_fsnode.c,mockfs_vfsops.c,mockfs_vnops.c}` to support 4 root children (`MOCKFS_DEV`, `MOCKFS_FILE` `/sbin/launchd` @ offset `0`, `MOCKFS_SYSINFO` `/bin/sysinfo` @ offset `16384`, `MOCKFS_MOTD` `/etc/motd` @ offset `32768`), directory aliases (`sbin`, `bin`, `etc`), `nop_open`/`nop_close`/`nop_access`, and per-vnode `pager_map_to_phys_contiguous` offset `(mockfs_memdev_base + (data_offset >> 12)) << PAGE_SHIFT`.
  - Packed two independent Clang + Apple `ld` 32-bit `armv7k` C Mach-O executables (`/tmp/launchd_c.macho` 12,756 B + `/tmp/sysinfo_c.macho` 8,328 B) plus `/etc/motd` (`"XNU-10063 MSM8909 4xA7 MultiBin"`) into 36,864-byte (9-page) `arm_mockfs_ramdisk` in `bsd/kern/bsd_init.c`.
  - Eliminated `blx r*` in `osfmk/kern/sched_prim.c` (`(*thread->sched_call)` in `thread_unblock`/`thread_dispatch`) and `bsd/vfs/vfs_syscalls.c` (`bdevsw[maj].d_open`), and used inherited `fd 0` (`/dev/console`) in `/bin/sysinfo` alongside fresh `open("/dev/pmic0")` + `sysctl(CTL_HW, HW_NCPU)`.
  - **Live `dacbce4` Readback**:
    - `/etc/motd`: `CON:XNU-10063 MSM8909 4xA7 MultiBin`
    - Cross-binary `fork()` -> PID 4 `execve("/bin/sysinfo", {"/bin/sysinfo", "--live"})`: verified `argc/argv[1] == "--live"`, writable `.data` (`0x53595349`), zero-init `.bss`, `sysctl(HW_NCPU) == 4`, live `/dev/pmic0` (`"PM89"`), printed `CON:SYSINFO_BIN_OK!`, exited `EXIT:00000077`.
    - PID 1 `wait4(4)` reaped `0x77` -> printed `CON:MULTIBIN_FS_OK!` -> exited cleanly `EXIT:0000002c` (`PANEL=0x504c0009`, `IRQ=0x2c`, 14s auto-return to `lk2nd` fastboot).

### #421 (BIG MILESTONE — 2026-12-05, k3272/k3273, sha256 `d8c019f7a88226024cd33f9125271abdf585a58095771848b15fa7c190b7f89f`)
- **Native XNU BSD Networking Stack (`AF_UNIX` + `AF_INET` `lo0` UDP Loopback) 100% Hardware-Verified on `dacbce4`**:
  - **ARM32 Indirect-Call Hardening**: Added `port_arm_icall1/2/3/4/5/6` (`adr lr, 1f + 1; bx r12`) in `bsd/sys/protosw.h` and wrapped indirect `blx rX` callbacks across `bsd/kern/uipc_socket.c`, `bsd/kern/uipc_socket2.c`, `bsd/kern/sys_socket.c`, `bsd/kern/uipc_syscalls.c`, `bsd/kern/uipc_domain.c` (`pfctlinput2` `pr_ctlinput`), `bsd/net/if.c`, `bsd/net/dlil.c`, `bsd/net/kpi_protocol.c` (4x `entry->input`), `bsd/netinet/ip_input.c`, and `bsd/netinet/in_pcb.c`.
  - **IPv4 Checksum, NetNS & Loopback Fixes**: Implemented real 32-bit `os_cpu_in_cksum_mbuf()` in `bsd/netinet/in_cksum.c`, returned `0` for `netns_{is_enabled,lookup_reservations_count_in,lookup_reservations_count_in6,release,reserve,reserve_ephemeral,find_anyres_byaddr}` in `osfmk/arm/port_stubs.c`, guarded `necp_update_all_clients` / `KEV_INET_SUBCLASS` in `dlil_post_complete_msg`, switched `bsd/net/nwk_wq.c` to standard `msleep`, and skipped `in_addmulti` on `IFF_LOOPBACK` in `bsd/netinet/in.c:in_ifinit` (eliminating the IGMP multicast/timer freeze during `lo0` `SIOCAIFADDR`). Also restored `#if defined(__arm__) return; #endif` in `osfmk/kern/debug.c:debug_log_init`.
  - **Live `dacbce4` Clean-Build Readback (`wpos=0x8fb9`, zero debug tracers, 19s auto-return to `lk2nd` fastboot)**:
    - `#421a` `AF_UNIX`: `SYS:00000087` (`socketpair(1, 1, 0, sv) == 0`) -> `write("U_OK") == 4` -> `read == 4` -> **`CON:UNIX_SOCK_OK!`**.
    - `#421b` `AF_INET` UDP Loopback: `SYS:00000061` (`socket(2, 2, 0) == 3`) -> `SYS:00000036` (`ioctl(3, SIOCAIFADDR, lo0 127.0.0.1/8) == 0`) -> `SYS:00000068` (`bind(3, 127.0.0.1:12345) == 0`) -> `SYS:00000085` (`sendto(3, "UDP!", 4) == 4`) -> `SYS:0000001d` (`recvfrom(3, buf, 4) == 4`) -> **`CON:INET_UDP_OK!`**.
    - Full `#414`–`#420` regression (`CON:TMP_EXEC_OK!`, `EXIT:00000042`, `CON:TMP_EXEC_WAIT_OK!`, `CON:DEV_NULL_ZERO_OK!`, `CON:TMPFS_DIR_REN_OK!`) + clean `close()` x4 + **`EXIT:0000002c`**.

### #422 (BIG MILESTONE — 2026-12-05, k3521b/k3522, sha256 `adbf3c54d70e987bc60dd026e22164af81c2713b6df61b7cf94cff1404a0617d`)
- **Native XNU `AF_INET` `lo0` Full TCP Loopback (`socket` + `bind` + `listen` + `connect` 3-Way Handshake + `accept` + Bidirectional Stream I/O) 100% Hardware-Verified on `dacbce4`**:
  - **Root-Cause #1 — Eliminate Silent TrustZone XPU Hard Reset (`osfmk/arm/arm_vm_init.c`)**: `start.s` mapped all 256 L1 entries `VA 0x00000000..0x0fffffff` to physical `PA 0x00000000` (Qualcomm Secure BootROM / TZ XPU) and `arm_vm_init()` only cleared `gPhysBase..gPhysBase+gPhysSize`, so any Cortex-A7 branch-predictor speculative fetch or low-VA access in kernel mode triggered an instant hardware `PS_HOLD` reset (~15s fastboot cycle) before any CPU exception could run. Clearing `cpu_tte[0..255] = ARM_TTE_TYPE_FAULT` permanently eliminated silent XPU resets.
  - **Root-Cause #2 — 64-Bit Exclusive Alignment Invariant (`mach.release.msm8909 = 6,344,496 B`, `0 mod 8`)**: Preserved 8-byte alignment of `__BSS` / `mach.release.msm8909` so 64-bit `ldrexd`/`strexd` counters in `ifclassq` (`dlil_ifclassq_setup`) never shift to `8n + 4` on Cortex-A7.
  - **Root-Cause #3 — 20-Bit APPS Watchdog & Fast Exit Reset (`osfmk/arm/start.s`, `osfmk/arm/msm8909_gic.c`, `osfmk/arm/port_stubs.c`)**: Fixed 20-bit register truncation on `0x0b017010`/`0x0b017014` (`max 0xfffff`), raised `m2_watchdog_pet_once()` from `0x70000` to `0x000e0000`/`0x000f0000` (~30s auto-recovery window, zero manual resets), and wired `PEHaltRestartInternal` to `m2_watchdog_fast_reset_pad4()` for clean 15s return to `lk2nd` fastboot after PID 1 exit.
  - **Root-Cause #4 — Thumb-2 Indirect Calls & Subsystem Fixes**:
    - Wrapped TCP `pru_listen`, `pru_accept`, `soconnectlock` `pru_connect`, `accept_nocancel` `pr_getlock`, and 22x `CC_ALGO(tp)->*` callbacks (`uipc_socket.c`, `uipc_syscalls.c`, `tcp_{subr,input,output,timer}.c`) with `port_arm_icall*`, and routed `tcp_cache.c` directly to `net_flowhash_jhash`.
    - Guarded `in_management_interface_event_callback` (`in_pcb.c`) and `soflow_gc` thread creation (`socket_flows.c`) on `__arm__`.
    - Implemented atomic monotonic `flowidns_allocate_flowid` / `flowidns_release_flowid` (`port_stubs.c`) to fix `RB_INSERT(inp_fc_tree) == NULL` collision in `inp_calc_flowhash` (`in_pcb.c:3407`).
    - Added stateless pure-C digest fallbacks when `g_crypto_funcs == NULL` in `libkern/crypto/corecrypto_{md5,sha1,sha2}.c` so `tcp_new_isn()` (`MD5Init`/`MD5Update`/`MD5Final`) generates valid RFC 1948 ISNs without `corecrypto.kext`.
    - Implemented `int machine_thread_on_core(void *)` and `int machine_thread_on_core_allow_invalid(void *)` returning `0` in `port_stubs.c` (previously `void` stubs left `r0 = 0x814a0000` non-zero, causing `lck_mtx_lock_adaptive_spin` to sleep indefinitely in `WFE` during `lo0` `SYN+ACK` delivery while the lock owner was off-core).
  - **Live `dacbce4` Zero-Probe Clean-Build Readback (`wpos=0x9bd6`, 15s auto-return to `lk2nd` fastboot)**:
    - Userland `/tmp/launchd_c.macho` (`13,092 B`, `-Os`, `0 blx r*`).
    - Full `#414`–`#421` regression: `CON:TMP_EXEC_OK!` -> `EXIT:00000042` -> `CON:TMP_EXEC_WAIT_OK!` -> `CON:DEV_NULL_ZERO_OK!` -> `CON:TMPFS_DIR_REN_OK!` -> `CON:UNIX_SOCK_OK!` -> `CON:INET_UDP_OK!`.
    - `#422` Native `AF_INET` `lo0` TCP Loopback (`127.0.0.1:12346`):
      - `SYS:00000061,00000000,00000003,00000002` (`ls = socket(2, 1, 0) == 3`)
      - `SYS:00000068,00000000,00000000,00000003` (`bind(3, 127.0.0.1:12346, 16) == 0`)
      - `SYS:0000006a,00000000,00000000,00000003` (`listen(3, 4) == 0`)
      - `SYS:00000061,00000000,00000004,00000002` (`cs = socket(2, 1, 0) == 4`)
      - `SYS:00000062,00000000,00000000,00000004` (`connect(4, 127.0.0.1:12346, 16) == 0`, full `SYN -> SYN/ACK -> ACK` over `lo0`)
      - `SYS:0000001e,00000000,00000005,00000003` (`as = accept(3, 0, 0) == 5`)
      - `SYS:00000004` (`write(4, "TCP!", 4) == 4`) -> `SYS:00000003` (`read(5, buf, 4) == "TCP!"`)
      - `SYS:00000004` (`write(5, "ACK!", 4) == 4`) -> `SYS:00000003` (`read(4, buf, 4) == "ACK!"`)
      - **`CON:INET_TCP_OK!`** -> clean `close(5,4,3,1,2,0)` -> **`EXIT:0000002c`**.

### #423 (BIG MILESTONE — 2026-12-05, k3537/k3538, sha256 `0ae55042f475a2e81eb6487741243c8a84d66293df4b0fc3b83b5e8168d4ef2b`)
- **Cross-Binary Multi-Process Event-Driven `kqueue` TCP HTTP/Telemetry Daemon (`/bin/sysinfo --netd`) + `setsockopt`/`getsockopt` + `getsockname`/`getpeername` + `shutdown(SHUT_WR)` Half-Close EOF 100% Hardware-Verified on `dacbce4`**:
  - **Kernel Thumb-2 Indirect-Call Hardening (9 Sites Across 4 Subsystems)**:
    - `bsd/kern/uipc_socket.c`: wrapped `sosetoptlock` & `sogetoptlock` (`pr_ctloutput` x4, `pru_socheckopt` x2) and `soo_kqfilter` (`knote_fops(kn)->f_attach`) with `port_arm_icall2`.
    - `bsd/kern/uipc_syscalls.c`: wrapped `getsockname` (`pru_sockaddr`) and `getpeername` (`pru_peeraddr`) with `port_arm_icall2`.
    - `bsd/kern/kern_descrip.c`: wrapped `fo_kqfilter` (`fp->f_ops->fo_kqfilter`) with 16-byte-aligned `bx r12` trampoline.
    - `bsd/kern/kern_event.c`: wrapped `f_allow_drop` in `_kevent_register` with `arm_kfilt_call3`.
  - **Multi-Binary `mockfs` Packaging (`36,864 B`, `MACH_SIZE = 6,344,496 B`, `0 mod 8`)**:
    - Compiled `/sbin/launchd` (`12,936 B`, `-Oz`, `0 blx r*`) at offset `0`, `/bin/sysinfo` (`8,328 B`, `-Os`, `0 blx r*`, supporting both `--live` and `--netd`) at offset `16384`, and `/etc/motd` at offset `32768`.
  - **Live `dacbce4` Hardware Readback (`wpos = 0xb7ae`, 16s auto-return to `lk2nd` fastboot)**:
    - Full `#414`–`#422` regression (`CON:TMP_EXEC_OK!`, `EXIT:00000042`, `CON:TMP_EXEC_WAIT_OK!`, `CON:DEV_NULL_ZERO_OK!`, `CON:TMPFS_DIR_REN_OK!`, `CON:UNIX_SOCK_OK!`, `CON:INET_UDP_OK!`, `CON:INET_TCP_OK!`).
    - PID 1 `fork()` + cross-binary `execve("/bin/sysinfo", {"/bin/sysinfo", "--netd", NULL})` (`SYS:0000003b`):
      - Server sets `SOL_SOCKET/SO_REUSEADDR` (`SYS:00000069`) + `IPPROTO_TCP/TCP_NODELAY` (`SYS:00000069`), verifies via `getsockopt` (`SYS:00000076`), `bind(127.0.0.1:12380)` (`SYS:00000068`), `listen(4)` (`SYS:0000006a`), registers listening socket in `kqueue(362)` + `kevent(363, EVFILT_READ)`.
      - Forked Client Process connects (`SYS:00000062`), verifies ephemeral client port & server peer via `getsockname` (`SYS:00000020`) + `getpeername` (`SYS:0000001f`), writes `"GET /telemetry\n"` (`15 B`), and executes `shutdown(cs, SHUT_WR)` (`SYS:00000086`) sending real TCP `FIN`.
      - Server wakes from `kevent(EVFILT_READ)` on `ls`, `accept()`s connection (`SYS:0000001e == 3`), registers accepted socket in `kqueue(EVFILT_READ)`, wakes on request arrival, reads `15 B` + observes `read() == 0` EOF (`TCPS_CLOSE_WAIT`), queries `sysctl(HW_NCPU) == 4` + `/dev/thermal0` (`24 B`) + `/dev/pmic0` (`16 B`), streams `34 B` `"HTTP/1.0 200 OK\nCPU=4 TSENS0=0 OK!"` back to client, reaps client (`EXIT:00000033`), prints **`CON:NETD_HTTP200_TSENS=0_OK!`**, exits `EXIT:00000066`.
      - PID 1 reaps daemon (`0x66`) -> prints **`CON:TCP_KQUEUE_DAEMON_OK!`** -> exits cleanly **`EXIT:0000002c`**.

### #424 (BIG MILESTONE — 2026-12-05, k3623/k3624/k3625/k3628, sha256 `d46e31c0d1b2f617b8525cb63a3d60ca44c38fde9fdde096dc62b15cbf811ce2`)
- **Non-Blocking (`O_NONBLOCK`) Multi-Client Async TCP (`EINPROGRESS` + `SO_ERROR`) + Tri-Multiplexer (`select` / `poll` / `kqueue(EVFILT_WRITE)`) + Native Dual-Stack `AF_INET6` (`[::1]`) `lo0` IPv6 Loopback (`SIOCPROTOATTACH_IN6` + `UDP6` + `TCP6`) 100% Hardware-Verified on `dacbce4`**:
  - **Root-Cause Kernel Fixes Across SMP Locks, Event Multiplexing & `netinet6` (5 Files, Zero Debug Probes)**:
    - `osfmk/arm/locks_arm.c`: paired `load_exclusive32` (`ldrex` + `dmb ish`) with `store_exclusive32` (`strex` + `dmb ish`) and routed `atomic_exchange_begin32` / `atomic_exchange_complete32` through hardware LL/SC when `msm8909_smp_xnu_active != 0`, fixing asymmetric UP `ldr` + SMP `strex` livelocks on `lck_rw_t` (`lock_rw.c`) and mutex slowpaths under 4-core contention.
    - `bsd/kern/kern_event.c`:
      1. Guarded `thread_block_parameter(kqueue_scan_continue, ...)` in `kqueue_scan` so blocking `kevent()` sleeps in place with `THREAD_CONTINUE_NULL` (fixing PC-relative load of `static` Thumb `_kqueue_scan_continue` with `bit 0 == 0` causing `Call_continuation` `bx r6` to switch to 32-bit ARM mode).
      2. Restored `if (!knote_fops(kn)->f_extended_codes) result = !!result;` normalization after `arm_kfilt_call3` in `knote_post`, `_kevent_register` (`f_touch`), and `knote_process` (`f_process`), matching upstream `filter_call` macro semantics.
    - `bsd/kern/sys_generic.c`: switched `selprocess` `tsleep1(..., NULL)` to in-place wakeup instead of `static` Thumb `selcontinue` continuation.
    - `bsd/netinet6/ip6_input.c`: wrapped both `pr_input(&m, &off, nxt)` indirect dispatches with `port_arm_icall3` (eliminating `blx r5` when delivering IPv6 packets to `udp6_input` / `tcp6_input`).
    - `bsd/netinet6/in6.c`: skipped solicited-node multicast group join on `IFF_LOOPBACK` in `in6_ifaupdate_aux` (symmetric to `bsd/netinet/in.c`).
  - **Multi-Binary Userland (`36,864 B` `mockfs`, `MACH_SIZE = 6,344,496 B`, `0 mod 8`)**:
    - `/sbin/launchd` (`12,972 B`, `-Oz`, `0 blx r*`) at `mockfs` offset `0`, spawning both `/bin/sysinfo --netd` (`#423`) and `/bin/sysinfo --mux6` (`#424`).
    - `/bin/sysinfo` (`12,544 B`, `-Oz -fno-jump-tables`, `0 blx r*`, carry-aware `rsbcs` `sys3e` helper with explicit `r0..r2,r12` + `r3` clobbers) at `mockfs` offset `16384`.
  - **Live `dacbce4` Hardware Readback (`wpos = 0xe56e`, 15s auto-return to `lk2nd` fastboot)**:
    - Full `#414`–`#423` regression passed zero-error (`CON:TMP_EXEC_OK!`, `EXIT:00000042`, `CON:TMP_EXEC_WAIT_OK!`, `CON:DEV_NULL_ZERO_OK!`, `CON:TMPFS_DIR_REN_OK!`, `CON:UNIX_SOCK_OK!`, `CON:INET_UDP_OK!`, `CON:INET_TCP_OK!`, `EXIT:00000033`, `CON:NETD_HTTP200_TSENS=0_OK!`, `EXIT:00000066`, `CON:TCP_KQUEUE_DAEMON_OK!`).
    - `#424` Part A — Non-Blocking Multi-Client Async TCP + `select`/`poll`/`kqueue(EVFILT_WRITE)` (`127.0.0.1:12381`):
      - Non-blocking `fcntl(F_SETFL, O_NONBLOCK)` (`SYS:0000005c`) on listener verified empty `accept()` returns `-EAGAIN` (`-35`); 2 concurrent non-blocking client sockets hit `connect() == -EINPROGRESS` (`SYS:00000062,00000024` x2), awaited `kevent(EVFILT_WRITE | EV_ONESHOT)` (`SYS:0000016b == 1` x2), verified `getsockopt(SOL_SOCKET, SO_ERROR) == 0` (`SYS:00000076 == 0` x2).
      - Server blocked in `select(93)` (`SYS:0000005d == 1`), accepted both non-blocking clients (`SYS:0000001e`), multiplexed `"MUX0\n"`/`"MUX1\n"` requests and `"ACK0!"`/`"ACK1!"` replies across both sockets via `poll(230)` (`SYS:000000e6`), and reaped async client worker (`EXIT:00000044`).
    - `#424` Part B — Native Dual-Stack `AF_INET6` (`[::1]`) `lo0` Loopback (`UDP6` + `TCP6`):
      - Attached `PF_INET6` and auto-configured `::1/128` (`IN6_IFF_NODAD`) on `lo0` via `ioctl(SIOCPROTOATTACH_IN6_32 = 0xc078696e)` (`SYS:00000036 == 0`).
      - `UDP6` (`[::1]:12386`): `bind(104) == 0` -> `sendto("UDP6_OK!", 8)` (`SYS:00000085 == 8`) -> `recvfrom(..., 8)` (`SYS:0000001d == 8`) verified peer `AF_INET6` (`30`) `::1`.
      - `TCP6` (`[::1]:12387`): `socket(30, 1, 0)` -> `setsockopt(SO_REUSEADDR & TCP_NODELAY)` -> `bind` -> `listen(4)` -> `connect([::1]:12387)` (`SYS:00000062 == 0`, full IPv6 `SYN -> SYN+ACK -> ACK`) -> `accept` (`SYS:0000001e == 3`) -> `getsockname` (`SYS:00000020 == 0`) & `getpeername` (`SYS:0000001f == 0`) verified `::1:12387` -> bidirectional `10 B` `"PING_IPV6!"` / `"PONG_IPV6!"` stream I/O -> **`CON:MUX_SEL_POLL_IPV6_OK!`** -> `EXIT:00000088` -> PID 1 prints **`CON:ASYNC_MUX_IPV6_OK!`** -> clean **`EXIT:0000002c`**.

### #425 (BIG MILESTONE — 2026-12-06, k3801/k3802/k3803/k3804, sha256 `6b38f4cdf084897f8da35624c9ba4f8ae10acdba691dfb33f0f0596d8bc037f2`)
- **Native XNU Pseudo-Terminal (`PTY`: `/dev/ptmx` Master + `/dev/ttys000` Slave Dynamic Cloning, `TIOCPTYGRANT`/`TIOCPTYUNLK`/`TIOCPTYGNAME`, `setsid()` Session + `TIOCSCTTY` Controlling TTY + `TIOCGPGRP`, `TIOCSWINSZ`/`TIOCGWINSZ` `24x80`, `TIOCGETA_32`/`TIOCSETA_32` Canonical Line Discipline `ICANON` + `VERASE` `0x7f` + `ECHO` + `OPOST|ONLCR`, and Interactive `AF_INET6` `TCP6` `[::1]:12323` <-> `kqueue` <-> `/dev/ptmx` <-> `/dev/ttys000` Remote Shell Bridge Daemon) + Full 4-Core Cortex-A7 SMP Atomic/Lock Unification — 3/3 Consecutive Clean Boots Verified on `dacbce4`**:
 - **Root-Cause #1 — Complete 4-Core Cortex-A7 SMP Atomic & Lock Serialization (`libkern/os/atomic_private.h`, `atomic_private_impl.h`, `atomic_private_arch.h`, `osfmk/arm/locks.h`, `osfmk/arm/locks_arm.c`, `osfmk/kern/lock_ticket.c`, `osfmk/kern/lock_rw.c`, `osfmk/arm/cpu.c`, `osfmk/arm/msm8909_gic.c`)**:
 1. **Idempotent `_os_atomic_up_irq_restore` + Eager `os_atomic_rmw_loop_give_up` Release**: In C, `os_atomic_rmw_loop_give_up({ return lck_mtx_ilk_lock_contended(...); })` evaluates `lck_mtx_ilk_lock_contended(...)` *before* unwinding `__attribute__((cleanup(_os_atomic_up_irq_restore)))`, which previously held the global `msm8909_atomic_lock` with IRQs masked throughout the 10-second spin loop and froze all other cores; meanwhile `hw_lock_trylock_bit` (`locks.c:392`) executes a raw `return false;` without `give_up()`. Making `_os_atomic_up_irq_restore` idempotent via the architecturally impossible ARMv7 CPSR sentinel `0xfffffffful` (APSR bits `[23:20]` are RAZ) and releasing eagerly in `os_atomic_rmw_loop_give_up` while keeping `cleanup` on `_upf` cured both `Mutex interlock` and `hw_lock_bit` deadlocks simultaneously.
 2. **Unified `os_atomic_store`, 8-Byte `os_atomic_load`, `lck_rw_t` CAS & `lck_ticket_t` Unlock**: Serialized `os_atomic_store`, 8-byte `os_atomic_load`/`os_atomic_load_exclusive`, `atomic_exchange_complete32`, and `hw_lck_ticket_unlock_inner` (`os_atomic_add`) under `_os_atomic_up_irq_save()`, eliminating 64-bit `lck_mtx.val` RMWs overwriting concurrent 32-bit `lck_mtx.data` unlocks and `lck_rw_t` reader-count clobbers.
 3. **Spin/Idle Wakeup & Realistic 19.2 MHz Timeouts**: Replaced monitor-less `wait_for_event()` (`wfe`) in `__hw_spin_wait_load` and `lock_rw.c` with `__builtin_arm_yield()`/`cpu_pause()` + `sev` in `msm8909_smp_atomic_exit`, capped secondary-CPU `wfi` `CNTV_TVAL` to `38400` ticks (`2 ms`), and set both `lock_panic_timeout` and `TicketLockPanicTimeout` (previously `60` ticks = `3.1 us`!) to `192000000ULL` (`10 s @ 19.2 MHz`).
 - **Root-Cause #2 — TTY/PTY Thumb-2 Indirect-Call Hardening (27 Sites, `0 blx`) & Kernel Support**:
 - Wrapped all 11 function-pointer call sites in `bsd/kern/tty.c`, all 15 in `bsd/kern/tty_dev.c`, and `arm_devfs_clone_call` in `bsd/miscfs/devfs/devfs_tree.c` with `orr r12, r12, #1; adr lr, 1f + 1; bx r12` trampolines (`tty.o`, `tty_dev.o`, `tty_ptmx.o`, `devfs_tree.o` all `0 blx`, preserving Thumb bit-0 on `static _ptmx_clone`).
 - Implemented `copy_constty`/`set_constty` returning `NULL` and `cdevsw_setkqueueok` setting `cdevsw_flags[maj]` in `osfmk/arm/port_stubs.c` so `spec_kqfilter` routes `/dev/ptmx` -> `ptmx_kqfilter` and `/dev/ttys000` -> `ptsd_kqfilter`.
 - Expanded `mockfs` `/bin/sysinfo` slot from `16 KB` to `24 KB` (`45,056 B` / 11-page ramdisk; `MACH_SIZE = 6,360,936 B`, `0 mod 8`; `/sbin/launchd` `13,004 B` & `/bin/sysinfo` `16,824 B`, both `0 blx`).
 - **Live `dacbce4` Hardware Verification (3/3 Consecutive Clean Boots, 15s–19s Auto-Return to `lk2nd` Fastboot, `total_written = 0x11a35` / 72,245 B)**:
 - `/bin/sysinfo --ptyd` opens `/dev/ptmx`, executes `TIOCPTYGRANT` (`0x20007454`), `TIOCPTYUNLK` (`0x20007452`), `TIOCPTYGNAME` (`0x40807453`) -> dynamically clones `"/dev/ttys000"`, binds `AF_INET6` `[::1]:12323`, and forks shell session + `TCP6` client.
 - Child session calls `setsid(147)`, opens `/dev/ttys000`, sets controlling TTY via `TIOCSCTTY` (`0x20007461`) & verifies `TIOCGPGRP == sid`, configures `24x80` window via `TIOCSWINSZ`/`TIOCGWINSZ`, enables `ICANON | ECHO | VERASE(0x7f) | OPOST | ONLCR` via `TIOCGETA_32`/`TIOCSETA_32`, `dup2`s `0/1/2`, and `execve`s `/bin/sysinfo --sh`.
 - Over `TCP6 [::1]:12323` <-> `kqueue(EVFILT_Read)` <-> `/dev/ptmx` <-> `/dev/ttys000`, client receives `"SH_READY\r\n"`, sends `"unX\177ame\ncpu\nexit\n"` (testing canonical `0x7f` backspace line-editing `unX\177ame` -> `uname` in XNU `ttyinput`!), verifies `"OS=Darwin-23.5.0\r\n"` + `"CPU=4\r\n"` + `"BYE!\r\n"` (`EXIT:00000055`, `EXIT:00000042`) -> **`CON:PTY_SSH6_SHELL_OK!`** -> `EXIT:00000099` -> **`CON:PTMX_TTYS000_DAEMON_OK!`** -> clean PID 1 **`EXIT:0000002c`**.

### #426 (BIG MILESTONE — 2026-12-06, k3829/k3830/k3831/k3832, sha256 `f6042c3c006dbd577e32478fac6541d6b2796407b2536cc4e2b728847323677f`)
- **Native XNU `AF_UNIX` `SCM_RIGHTS` Cross-Process File-Descriptor Passing (`sendmsg=28` / `recvmsg=27` via `unp_internalize` / `unp_externalize` + POSIX Open-Unlinked `/tmp` `fileglob` Survival) + Multi-Process `pipe()` (`SYS_pipe=42`) & File-Redirected Shell Pipeline (`producer | filter > /tmp/pipe426.out`) + Full POSIX/BSD Process-Group & Foreground TTY `ISIG` Job Control (`setsid=147`, `getpgrp=81`, `setpgid=82`, `getpgid=151`, `sigprocmask=48` `SIGTTOU`, `TIOCSPGRP`/`TIOCGPGRP`, PTY Master `Ctrl-Z` `0x1a` -> `SIGTSTP=18` -> `wait4(WUNTRACED=2)` -> `kill(-pgid, SIGCONT=19)` Resume -> `Ctrl-C` `0x03` -> `SIGINT=2` Termination) — 3/3 Consecutive Clean Boots Verified on `dacbce4`**:
  - **Kernel Audit & POSIX Open-Unlinked `/tmp` VFS Fix (`bsd/miscfs/mockfs/mockfs_vnops.c`)**:
    - Audited all 12 relevant BSD/Mach `.o` modules (`uipc_syscalls.o`, `uipc_usrreq.o`, `uipc_mbuf.o`, `uipc_socket.o`, `uipc_socket2.o`, `tty.o`, `sys_pipe.o`, `kern_sig.o`, `kern_prot.o`, `kern_exit.o`, `kern_descrip.o`, `task.o`) — `0 blx r*` across the entire `sendmsg`/`recvmsg` `SCM_RIGHTS`, `pipe`, `dup2`, `TIOCSPGRP`, `stop()`, and `task_suspend_internal`/`task_resume_internal` call graph, and `mockfs_vnops.o` verified `0 blx r*`.
    - Upgraded `bsd/miscfs/mockfs/mockfs_vnops.c` (`MOCKFS_TMP_MAX_FILES` `8 -> 16`) with `mockfs_open` / `mockfs_close` `open_refs` tracking and `unlinked` deferred reclamation: when `unlink()` (`mockfs_remove`) removes an open `/tmp` file (including a `fileglob` solely in flight inside an `AF_UNIX` `SCM_RIGHTS` control mbuf with zero directory entries and zero userland FD-table slots), `mockfs_remove` detaches its directory name (`unlinked = 1`) while preserving `data` and `size` until the final `fileglob` closes (`open_refs -> 0`), then frees the `16 KB` slab and recycles the slot.
  - **Multi-Binary Userland (`MACH_SIZE = 6,360,944 B`, `0 mod 8`, Compressed `3,796,239 B`, `xnu-boot.img = 3,954,688 B`)**:
    - `/sbin/launchd` (`13,036 B`, `0 blx`) spawns `/bin/sysinfo --jobd` (`20,964 B`, `0 blx`) after `#423` (`--netd`), `#424` (`--mux6`), and `#425` (`--ptyd`).
  - **Live `dacbce4` Hardware Verification (3/3 Consecutive Clean Boots, 22s Auto-Return to `lk2nd` Fastboot, `tot = 0x15dde..0x160ad` / ~90 KB Ring Log)**:
    - **Part A (`AF_UNIX` `SCM_RIGHTS` FD Passing + Open-Unlinked Survival)**: `/bin/sysinfo --jobd` creates `/tmp/scm426.dat` (`"SCM_FD_OK!\n"`, `11 B`), opens read-only `pfd`, calls `unlink("/tmp/scm426.dat")` (`SYS_unlink=10`), sends `pfd` across `socketpair(AF_UNIX, SOCK_STREAM)` via `sendmsg(28)` (`SOL_SOCKET=0xffff`, `SCM_RIGHTS=1`, `cmsg_len=16`), and **closes `pfd` in the sender before waking the child**; child calls `recvmsg(27)`, receives materialized `got_fd`, confirms `open("/tmp/scm426.dat")` fails with `ENOENT` (`2`), and reads all `11 B` `"SCM_FD_OK!\n"` (`EXIT:00000031`).
    - **Part B (`pipe()` Pipeline + `TIOCSPGRP` + `Ctrl-Z` `SIGTSTP` Stop & `SIGCONT` Process-Group Resume)**: Session leader (`setsid=147`, `SIGTTOU=22` masked via `sigprocmask=48`) clones `/dev/ptmx` + `/dev/ttys000` (`TIOCSCTTY`, `ISIG | ICANON | ECHO`, `VINTR=0x03`, `VSUSP=0x1a`), forks 2-stage pipeline `producer | filter > /tmp/pipe426.out` via `pipe(42)` + `dup2(90)` into non-orphaned job process group `c1_pid` (`pg_jobc == 2 > 0`, verified via `setpgid=82` & `getpgid=151`), assigns foreground TTY via `TIOCSPGRP` (`0x80047476`) & verifies `TIOCGPGRP`, writes `Ctrl-Z` (`0x1a`) to `/dev/ptmx` -> XNU `ttyinput` dispatches `SIGTSTP` (`18`) to `c1_pid` -> parent `wait4(..., WUNTRACED=2)` confirms `(st & 0xff) == 0x7f` and `WSTOPSIG == 18` on **both** pipeline stages -> `kill(-c1_pid, SIGCONT=19, posix=1)` (`SYS_kill=37`) resumes both stages -> `producer` streams `"pipe_job_426\n"` through `filter` -> `/tmp/pipe426.out` verified as `"PIPE_JOB_426\n"` (`13 B`, `EXIT:00000041` & `0x42`).
    - **Part C (`Ctrl-C` `SIGINT` Foreground Termination & Shell TTY Reclaim)**: Forks foreground job `c3_pid`, sets `TIOCSPGRP`, writes `Ctrl-C` (`0x03`) to `/dev/ptmx` -> XNU `ttyinput` delivers `SIGINT` (`2`) -> `wait4` verifies `(st3 & 0x7f) == 2` (`WTERMSIG == SIGINT`), reclaims foreground TTY back to shell session `sid` (`TIOCSPGRP` + `TIOCGPGRP == sid`) -> **`CON:SCM_PIPE_JOBCTL_OK!`** -> `EXIT:000000a6` -> PID 1 prints **`CON:UNIX_SCM_JOBCTL_OK!`** -> clean **`EXIT:0000002c`**.

### Milestone #427 — Native POSIX Shared Memory (`shm_open` + `MAP_SHARED` + Shared `ulock` Futex), Named Semaphores (`sem_open`), Multi-User DAC Isolation (`setgroups`/`setgid`/`setuid` + VFS KAuth) & `kqueue` `EVFILT_PROC`/`EVFILT_SIGNAL` Supervisor (2026-12-06, 3/3 Hardware Boots Verified)
- **Image & Binary Metrics**:
  - `mach.release.msm8909`: `6,393,712 B` (`MOD8 = 0`), compressed `3,799,598 B`.
  - `xnu-boot.img` (`/tmp/xnu-boot-427-verified.img`): `3,958,784 B`, `sha256: a416f63fe377ffab3250a95b8e629fd7bf0366856860e50463085425f76ecabd`.
  - Expanded `mockfs` `/bin/sysinfo` slot `24 KB -> 32 KB` (`32,768 B`, `/etc/motd` `@49152`, `arm_mockfs_ramdisk[53248]` / `13` pages); `/sbin/launchd` (`13,068 B`, `0 blx`) + `/bin/sysinfo` (`25,188 B`, `0 blx`, `--ipcd`).
- **End-to-End Userland Capabilities Verified on `dacbce4` (`--ipcd`)**:
  - **Part A — POSIX Shared Memory, Physical-Page Futex & Named Semaphores**: `shm_open("/xnu427", O_CREAT|O_EXCL|O_RDWR, 0600)` (`266`) + `ftruncate(4096)` (`201`) + `mmap(MAP_SHARED)` (`197`); forked child unmaps inherited VA, re-opens `/xnu427` by POSIX name, writes 64-word payload + magic `0x53484d21`, wakes parent via cross-process physical-page `ulock_wake(UL_COMPARE_AND_WAIT_SHARED | ULF_WAKE_ALL)` (`516`) -> `ulock_wait(UL_COMPARE_AND_WAIT_SHARED)` (`515`), signals named POSIX semaphore `/s427` via `sem_open` (`268`) / `sem_post` (`273`) / `sem_wait` (`271`) / `sem_close` (`269`), and cleans up via `munmap` (`73`), `shm_unlink` (`267`, verified `-ENOENT` on re-open), and `sem_unlink` (`270`).
  - **Part B — Multi-User Credential Drop & VFS KAuth DAC Enforcement**: Root creates `/tmp/root427.sec` (`0600`, `0:0` via `fchown=123` / `fchmod=124`) and `/tmp/grp427.shr` (`0640`, `0:20`); forked child configures supplementary groups `{501, 20, 80}` via `setgroups` (`80`) / `getgroups` (`79`), drops privileges to `gid=501` (`setgid=181`) and `uid=501` (`setuid=23`), verifies irreversible non-root lock-in (`setuid(0) == -EPERM`, `seteuid(0) == -EPERM`), confirms `-EACCES` on `/tmp/root427.sec` read and `/tmp/grp427.shr` write, and reads `DAC_GRP20_OK!` from `/tmp/grp427.shr` via supplementary group `20`.
  - **Part C — `launchd`-Grade `kqueue` `EVFILT_SIGNAL` + `EVFILT_PROC` Supervisor**: Arms `SIGUSR2` (`31`, `SIG_IGN`) on `EVFILT_SIGNAL` (`-6`, verified coalesced `data == 2` across two `kill(self, SIGUSR2, posix=1)` calls) and attaches `EVFILT_PROC` (`-5`, `NOTE_FORK | NOTE_EXEC | NOTE_EXIT | NOTE_EXITSTATUS = 0xe4000000`) to supervised child through grandchild `fork()`, `execve("/bin/sysinfo", "--live")`, and `exit(0x77)`, capturing all lifecycle flags and exact exit status `0x77`.
- **Critical Kernel Bugs Found & Cured**:
  1. **Darwin `armv7k` Inline `bx r12` Missing `"r9"` Clobber (`ipc_kobject.c`, `cpu_common.c`, `arm_timer.c`, `sched_prim.c`, `vfs_syscalls.c`)**: Added `"r9"` to clobber lists so Clang never caches `ipc_port_t` across `mach_memory_entry_no_senders`, eliminating `os_refcnt: underflow` in `shm_unlink`; unified `libkern/os/refcnt.c` & `refcnt_internal.h` onto `os_atomic_*` (`0 ldrex/strex/blx`).
  2. **Boot-CPU `percpu_slot_smr_worker` Uninitialized Queue & SMR Callback Trampoline (`osfmk/kern/smr.c`, `cpu_common.c`, `sched_prim.c`)**: Mapped `master_processor` (`cpu_id == 0`) to `PERCPU_GET_MASTER(smr_worker)` / `PERCPU_GET_MASTER(sched_stats)` and initialized `smrw` (`waitq`, `sect_queue`, `wold_tail`/`wage_tail`/`wcur_tail`, `barrier_queue`) before `__smr_cpu_init_thread` + wrapped SMR callbacks via 16-byte aligned `smr_invoke_cb` (`bx r12` with `"r9"` clobber), curing the `smr_call` NULL `wcur_tail` fault on first `kauth_cred_unref` credential retirement.
  3. **Thread Credential Sync & VFS DAC (`port_stubs.c`, `mockfs_vnops.c`)**: Wired `mach_kauth_cred_uthread_update` -> `current_cached_proc_cred_update` (guarded on non-null `uthread`/`tro_proc`) and added `uid`/`gid`/`va_mode`/`0755` root traversal + `fchown`/`fchmod` support in `mockfs_vnops.c`.
  4. **Clean Panic Diagnostics (`machine_routines.c`, `port_stubs.c`)**: Routed kernel `bkpt #0` (`mode == T_PREFETCH_ABT && fs == 2`) in `sleh_abort` to `handle_debugger_trap(EXC_BREAKPOINT)` to eliminate 5-deep nested debugger panics, and unified `port_stub_panic` / `m2_mem_console_write` ring clamp at `0xF000u`.
- **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean runs on `dacbce4` (`22s`, `25s`, `22s` auto-return to `fastboot`, zero manual resets): `CON:SYSINFO_BIN_OK!` -> `EXIT:00000077` -> `CON:SHM_DAC_KPROC_OK!` -> `EXIT:000000a7` -> `CON:POSIX_SHM_DAC_SUP_OK!` -> `EXIT:0000002c`.

### Milestone #428 — Native Darwin `launchd` Mach Bootstrap Server (`TASK_BOOTSTRAP_PORT` MIG `3409`/`3410`), Zero-Copy CoW `MACH_MSG_OOL_DESCRIPTOR` & Port-Right `mach_msg`, Mach Kernel Semaphores (`MIG 3418`/`3419` + Traps `-33`/`-38`), and Unified `kqueue` `EVFILT_MACHPORT` / `EVFILT_VNODE` / `EVFILT_TIMER` (2026-12-06, 3/3 Hardware Boots Verified)
- **Image & Binary Metrics**:
  - `mach.release.msm8909`: `6,393,704 B` (`MOD8 = 0`), compressed `3,802,880 B`.
  - `xnu-boot.img` (`/tmp/xnu-boot-428-verified.img`): `3,960,832 B`, `sha256: 64ebbd480dd4c44c00003d177485969039c17a6af25cf598eb16766c8f2382bf`.
  - Userland Mach-Os: `/sbin/launchd` (`13,104 B`, `0 blx`) + `/bin/sysinfo` (`29,460 B`, `0 blx`, `--machd` + `--mcli`).
- **End-to-End Userland Capabilities Verified on `dacbce4` (`--machd` + `--mcli`)**:
  - **Part A — Darwin `launchd` Mach Bootstrap Server, Zero-Copy CoW OOL VM Pages & `EVFILT_MACHPORT`**: Server verifies `task_self_trap` (`-28`), `mach_reply_port` (`-26`), and `pid_for_task` (`-46`), allocates receive right `bs_port` + port-set `pset` (`-16`), inserts send right (`-21`, `MAKE_SEND=20`), moves `bs_port` into `pset` (`-20`), registers `TASK_BOOTSTRAP_PORT = 4` via in-kernel MIG `task_set_special_port` (`3410`), and monitors `pset` via `kqueue` `EVFILT_MACHPORT` (`filter = -8`). Forked + `execve("/bin/sysinfo", "--mcli")` client inherits `bs_port` via in-kernel MIG `task_get_special_port` (`3409`), allocates a `4096 B` VM page via `_kernelrpc_mach_vm_allocate_trap` (`-10`), sends a complex `mach_msg` (`0x4280`) carrying both a `MACH_MSG_PORT_DESCRIPTOR` (`MAKE_SEND`) callback port and a `4096 B` `MACH_MSG_OOL_DESCRIPTOR` (`MACH_MSG_VIRTUAL_COPY = 1`), and mutates its source page (`w[0] = 0xdeadbeef`) immediately after send. Server wakes via `EVFILT_MACHPORT` (`kev.ident == pset`, `kev.data == bs_port`), receives the complex message, verifies intact CoW snapshot isolation (`0x4d414348`, 64-word sequence, `"XPC_BOOTSTRAP_OOL_428!\n"`), deallocates the OOL page (`-12`), and completes bidirectional callback (`0x4281`) + `MOVE_SEND_ONCE` reply (`0x4282`) with client exiting `0x61`.
  - **Part B — Native Mach Kernel Semaphores Across Processes**: Server creates `IKOT_SEMAPHORE` via in-kernel MIG `semaphore_create` (`3418`), verifies `semaphore_timedwait_trap` (`-38`, `5 ms`) returns `KERN_OPERATION_TIMED_OUT` (`49`), hands a `COPY_SEND` right to the forked child over `bs_port` (`0x4283`/`0x4284`), wakes cleanly (`KERN_SUCCESS = 0`) upon child `semaphore_signal_trap` (`-33`, child exit `0x62`), clears `TASK_BOOTSTRAP_PORT`, and destroys the semaphore via MIG `semaphore_destroy` (`3419`).
  - **Part C — Unified `kqueue` `EVFILT_VNODE` + `EVFILT_TIMER`**: Detaches `pset` (`EV_DELETE`) and arms `EVFILT_VNODE` (`filter = -4`, `NOTE_WRITE | NOTE_ATTRIB | NOTE_DELETE`) on `/tmp/watch428.log` alongside high-resolution `EVFILT_TIMER` (`filter = -7`, `NOTE_NSECONDS = 4`, `10 ms` one-shot), verifying delivery of all three VFS lifecycle flags (`0x0b`) across `write` + `fchmod(0644)` + `unlink` and the nanosecond timer event (`CON:MACH_BS_OOL_VNODE_OK!` -> `EXIT:000000a8` -> `CON:MACH_IPC_KQUEUE_OK!` -> `EXIT:0000002c`).
- **Critical Kernel Bugs Found & Cured**:
  1. **Real `mach_copyin` / `mach_copyout` via ARMv7 `copyio` (`osfmk/arm/port_stubs.c`)**: Replaced legacy pre-userland raw pointer dereference stubs (`*dst++ = *src++`, which spun in infinite kernel page faults because `TTBR0` maps `_cpu_tte` until `COPYIO_MAP_USER()`) with `copyin` / `copyout` returning `KERN_SUCCESS` (`0`) or `KERN_MEMORY_ERROR` (`10`), and quieted `_Z11counter_incPPy` / `dec` / `add` ring spam + returned `NULL` from `IOService` matching stubs to cure `_core_analytics_family_match` background dereference.
  2. **ARM32 `mach_msg_trap` Frame Pointer `r7` Preservation (`osfmk/ipc/mach_msg.c`)**: Copied `*args` (`arm_saved_state *` on ARM32 where `MACH_TRAP_TABLE_ENTRY_SIZE_NUM == 8`) to a stack `local_args` before clearing `local_args.rcv_msg = 0`, preventing `mach_msg_trap` (`-31`) from zeroing userland's frame pointer `r7` (`saved_state->r[7]`).
  3. **16-Byte `KERNEL_DESC_SIZE` Alignment for 32-Bit Kernel Port Descriptors (`osfmk/mach/message.h`, `osfmk/ipc/ipc_kmsg.c`)**: Moved `!__LP64__` `pad1` outside the `name` union in `mach_msg_port_descriptor_t` and padded `mach_msg_guarded_port_descriptor_t`'s union to `8 B` so all 5 kernel descriptor types satisfy `sizeof == 16 == KERNEL_DESC_SIZE` (with `static_assert`s enabled unconditionally in `ipc_kmsg.c`) and `type` sits at `+11`, fixing both complex MIG `msgh_size` validation (`MIG_BAD_ARGUMENTS = -304`) and all 5-element MIG port template initializers.
  4. **ARMv7 `pmap_enter_v7` Argument Order, `kqueue` / `ipc_kobject` Trampolines & Canonical `/tmp` Vnode Identity (`osfmk/arm/pmap.c`, `bsd/kern/kern_event.c`, `osfmk/kern/ipc_kobject.c`, `bsd/miscfs/mockfs/mockfs_vnops.c`)**: Fixed swapped `(flags, wired)` arguments in `pmap_enter_options_addr`, hardened `arm_kfilt_call3` / `f_sanitized_copyout` / `ipc_kobj_call5` with 16-byte stack alignment + `"r9"` clobber, and cached canonical `live_vp` via `vnode_getwithvid` on `mockfs` `/tmp` entries so path `unlink` posts `NOTE_DELETE` to the open file's vnode.
- **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean runs on `dacbce4` (`22s`, `22s`, `22s` auto-return to `fastboot`, zero manual resets): `EXIT:00000061` -> `EXIT:00000062` -> `CON:MACH_BS_OOL_VNODE_OK!` -> `EXIT:000000a8` -> `CON:MACH_IPC_KQUEUE_OK!` -> `EXIT:0000002c`.

### Milestone #429 — Native Darwin Mach Exception Server (`task_set_exception_ports` MIG `3413` / `exception_raise` `2401` + `thread_get_state` `3603` / `thread_set_state` `3604` Live `EXC_BAD_ACCESS` Recovery), Zero-Copy Shared Memory Entries (`_mach_make_memory_entry` `4817` `MAP_MEM_VM_SHARE` + `mach_vm_map_external` `4811` + `mach_vm_remap_external` `4813`), and Strict `W^X` ARM32 JIT Code Synthesis + Hardware PoU `I-Cache` Sync (`0x80000000`) (2026-12-06, 3/3 Hardware Boots Verified)
- **Image & Binary Metrics**:
  - `mach.release.msm8909`: `6,393,704 B` (`MOD8 = 0`), compressed `3,805,289 B`.
  - `xnu-boot.img` (`/tmp/xnu-boot-429-verified.img`): `3,964,928 B`, `sha256: 1b781130dcf27628dea621d56d06179a94ab37bfef365f73da8d4876f2092e2a`.
  - Expanded `mockfs` `/bin/sysinfo` slot `32 KB -> 40 KB` (`40,960 B`, `/etc/motd` `@57344`, `arm_mockfs_ramdisk[61440]` / `15` pages); `/sbin/launchd` (`13,136 B`, `0 blx`) + `/bin/sysinfo` (`33,728 B`, `0 blx`, `--jitd` + `--jcli`).
- **End-to-End Userland Capabilities Verified on `dacbce4` (`--jitd` + `--jcli`)**:
  - **Part A — `mach_vm_remap` & Cross-`execve` `IKOT_NAMED_ENTRY` Zero-Copy Physical-Page Sharing**: Allocates a `4096 B` `RW` page `sh_va` (`0x4d454d39` + 64-word vector), remaps it zero-copy (`copy = FALSE`) to a distinct alias `alias_va` via in-kernel MIG `mach_vm_remap_external` (`4813`), verifies live physical-page aliasing (`alias[1] = 0x52454d50` immediately visible at `sh_va[1]`), unmaps `alias_va`, extracts a `MAP_MEM_VM_SHARE` (`0x400003`) `IKOT_NAMED_ENTRY` handle `mem_port` via `_mach_make_memory_entry` (`4817`), and passes `mem_port` over `TASK_BOOTSTRAP_PORT` (`bs_port`) to forked + `execve("/bin/sysinfo", "--jcli")` client. Client maps `mem_port` zero-copy via `mach_vm_map_external` (`4811`), verifies `"MEM9"` + `"REMP"`, transforms all 64 words + writes `0x4a434c49` (`"JCLI"`) directly into the shared physical page, and exits `0x69`.
  - **Part B — Strict `W^X` Dynamic ARM32 Code Synthesis & Hardware PoU Cache Coherency**: Allocates a `4096 B` `RW` page `jit_va`, emits ARM32 instructions at runtime (`add r0, r0, r1, lsl #3; add r0, r0, #42; eor r0, r0, #0x42000000; bx lr`), transitions page protection from `RW` (`3`) to strict `RX` (`5 = VM_PROT_READ | VM_PROT_EXECUTE`, dropping `VM_PROT_WRITE`) via `_kernelrpc_mach_vm_protect_trap` (`-14`), flushes Cortex-A7 PoU D-Cache & invalidates PoU I-Cache via Darwin ARM32 fast trap `sys_icache_invalidate` (`svc #0x80` with `r12 = 0x80000000, r3 = 0`), and executes the synthesized code directly in PL0 userland (`jit_fn(100, 7) == 0x420000c6`, `jit_fn(5, 10) == 0x4200007f`).
  - **Part C — Native Darwin Mach Exception Server Catching & Recovering `W^X` `EXC_BAD_ACCESS`**: Registers `exc_port` via `task_set_exception_ports` (`3413`, `EXC_MASK_BAD_ACCESS = 2`, `EXCEPTION_DEFAULT = 1`, `ARM_THREAD_STATE = 1`). Forked child inherits both `RX`-protected `jit_va` and `exc_port`, then executes `str r1, [r2, #0]` (`0xe5821000`) targeting `jit_va`. Hardware MMU triggers PL0 permission fault -> `fleh_dataabt` -> `sleh_abort` -> `vm_fault` (`KERN_PROTECTION_FAILURE = 2`) -> `exception_triage(EXC_BAD_ACCESS)` -> delivers `exception_raise` (`2401`) to parent `exc_port`. Parent verifies `exception == 1`, `code[0] == 2`, `code[1] == jit_va`, inspects faulting thread's 17 registers via `thread_get_state_to_user` (`3603`, confirming `*(uint32_t *)PC == 0xe5821000` and `r2 == jit_va`), advances `PC += 4` and injects `r0 = 0x4290cafe` via `thread_set_state_from_user` (`3604`), and replies `KERN_SUCCESS` (`2501`). Faulting child resumes cleanly in PL0 with `r0 == 0x4290cafe`, confirms `jit_va` machine code stayed uncorrupted and still executes (`0x420000c6`), and exits `0x6a` (`CON:MACH_EXC_REMAP_JIT_OK!` -> `EXIT:000000a9` -> `CON:EXC_VMREMAP_WXJIT_OK!` -> `EXIT:0000002c`).
- **Critical Kernel Enhancements**:
  1. **PL0 User-Mode `sleh_abort` -> `exception_triage(EXC_BAD_ACCESS)` (`osfmk/arm/machine_routines.c`)**: Routed unresolved PL0 user-mode data/prefetch aborts (`(state->cpsr & 0x1fu) == 0x10u`) to `exception_triage(EXC_BAD_ACCESS, {fault_kr, vaddr}, 2)` instead of kernel `panic()`, enabling both Mach exception port fault recovery (`load_and_go_user` resuming updated `ACT_PCBDATA`) and POSIX `SIGSEGV`/`SIGBUS` isolation.
  2. **ARM32 Thread State Inspection & Conversion (`osfmk/arm/port_stubs.c` + Recompiled `mach/*exc*.o`)**: Implemented real `machine_thread_get_state` (`ARM_THREAD_STATE = 1`, copying 17 words from `ACT_PCBDATA` `+0xa8`) and `machine_thread_state_convert_from/to_user`, and rebuilt `exc_user.o` / `mach_exc_user.o` against the 16-byte `KERNEL_DESC_SIZE` port descriptors.
- **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean runs on `dacbce4` (`26s`, `23s`, `23s` auto-return to `fastboot`, zero manual resets): `EXIT:00000069` -> `MTS` -> `EXIT:0000006a` -> `CON:MACH_EXC_REMAP_JIT_OK!` -> `EXIT:000000a9` -> `CON:EXC_VMREMAP_WXJIT_OK!` -> `EXIT:0000002c`.

### #430 (BIG MILESTONE — 2026-12-06, k4103/k4105/k4106, sha256 `34c116c09b595e90ea399108249e7bc853793b705ff9cbc4f8e666021d41ea88`)
- **`dyld`-Grade Mach-O `MH_DYLIB` Dynamic Shared Library Loader (Arbitrary ASLR Slide, `LC_DYLD_INFO_ONLY` Rebase Bytecode VM, `LC_SYMTAB` Symbol Resolution & Strict `W^X` Segment Protection) + Native Darwin Mach Host / Task / `OOL_PORTS` Thread-Array / `mach_vm_region` Introspection + Interactive `TCP6 [::1]:12330` <-> `kqueue` <-> `PTY` System Introspection Shell — 3/3 Consecutive Clean Boots Verified on `dacbce4`**:
  - **Part A — `dyld`-Grade Mach-O `MH_DYLIB` Dynamic Loader (`dlopen_macho` / `dlsym_macho` / `dlclose_macho`)**:
    - Built a standalone position-independent 32-bit `armv7k` Mach-O shared library (`/tmp/libxnu430.dylib`, `8,536 B`, `MH_MAGIC = 0xfeedface`, `MH_DYLIB = 6`, `0 blx`, `-ffixed-r9`) containing a 3-pointer `__DATA,__data` dispatch vtable (`g_xnu430_vt`: `__TEXT,__const` banner pointer, `__TEXT,__text` `_xnu430_inner_mix` code pointer, and `__DATA,__data` `_g_xnu430_acc` state pointer) encoded via `LC_DYLD_INFO_ONLY` rebase opcodes.
    - Materialized `/tmp/libxnu430.dylib` in VFS `/tmp` and loaded two concurrent instances simultaneously at `+0x0` and `+0x20000` ASLR slide offset, executing the full Apple `dyld` Rebase Bytecode VM (`REBASE_OPCODE_*` + ULEB128), enforcing strict `W^X` per-segment protection (`__TEXT` -> `RX = 5` + `sys_icache_invalidate` `0x80000000`, `__DATA` -> `RW = 3`, `__LINKEDIT` -> `RO = 1`), resolving `_xnu430_dylib_add` & `_xnu430_dylib_get_acc` via `LC_SYMTAB`, proving isolated stateful `__DATA` execution across slid instances (`0x432a` vs `0x4346`), and unmapping cleanly via `dlclose_macho`.
  - **Part B — Native Darwin Mach Host, Task, `OOL_PORTS` Thread-Array & `mach_vm_region` Introspection**:
    - Verified `host_self_trap` (`-29`) + `host_info` (`MIG 200`, `HOST_BASIC_INFO = 1`): `max_cpus == 4`, `avail_cpus == 4`, `cpu_type == CPU_TYPE_ARM (12)`, `memory_size > 0`.
    - Fixed 32-bit ILP32 `MACH_TASK_BASIC_INFO` (`osfmk/kern/task.c`) to avoid 64-bit `ledger_amount_t *` buffer overrun on 4-byte `mach_vm_size_t` and wired real hardware `pmap_resident_count(task->map->pmap) * PAGE_SIZE` & `pmap_resident_max` RSS reporting; verified `MIG 3405` `MACH_TASK_BASIC_INFO` (`virtual_size > 0`, `resident_size > 0`) and `TASK_EVENTS_INFO` (`faults > 0`, `syscalls_mach > 0`, `syscalls_unix > 0`).
    - Spawned a live `bsdthread_create` worker thread and introspected `task_threads_from_user` (`MIG 3402`) returning `MACH_MSG_OOL_PORTS_DESCRIPTOR` (`type = 2`, `act_listCnt >= 2`), inspected every active thread's ARM32 register state via `MIG 3603`, and cleanly deallocated all returned send rights and OOL VM pages.
    - Audited live `MH_DYLIB` segments via `mach_vm_region` (`MIG 4816`, `VM_REGION_BASIC_INFO_64 = 9`): verified `__TEXT` `protection == 5 (r-x)`, `__DATA` `protection == 3 (rw-)`, and `__LINKEDIT` `protection == 1 (r--)`.
  - **Part C — Interactive `PTY`/`TCP6` System Introspection Shell (`--sysd` / `--dlsh` over `[::1]:12330`)**:
    - Bridged `TCP6 [::1]:12330` <-> `kqueue` <-> `/dev/ptmx` + `/dev/ttys000` (`setsid`, `TIOCSCTTY`, `ICANON` + `VERASE` `0x7f` line editing `"hostX\177info\nvmmap\ndlcall\nexit\n"`) to `execve("/bin/sysinfo", "--dlsh")`, dynamically loading `/tmp/libxnu430.dylib` inside the TTY session and returning `HOST CPU=4/4 TYPE=12 RSS>0`, `VMMAP TEXT=5 DATA=3`, `DYLIB ACC=17184`, `DLSH_BYE!` (`EXIT:00000056` -> `EXIT:00000043` -> `CON:DYLD_HOST_VMREG_PTY_OK!` -> `EXIT:000000aa` -> `CON:MACH_DYLD_INTROSPECT_OK!` -> `EXIT:0000002c`).
  - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`24.3s`, `27.4s`, and Boot 3 below; `MACH_SIZE = 6,426,472 B`, `0 mod 8`, `86,016 B` / 21-page `mockfs`, archived at `/tmp/xnu-boot-430-verified.img`).

### #431 (BIG MILESTONE — 2026-12-06, k4125/k4127/k4128, sha256 `b2bf7884d4bdb19b7a03cf30efc45dd9864d5f3c1c4313dae4a6325b1a91c4ba`)
- **Native Kernel `LC_LOAD_DYLINKER` (`/usr/lib/dyld` `MH_DYLINKER`) + `/usr/lib/libSystem.B.dylib` + Multi-Dylib `LC_LOAD_DYLIB` DAG Deduplication, `LC_DYLD_INFO_ONLY` Export-Trie Prefix-Tree Resolver, `Bind` / `Lazy-Bind` / `Rebase` Bytecode VMs, Topological `S_MOD_INIT_FUNC_POINTERS` Constructors & Real `execve()`-Launched ASLR `MH_PIE` Dynamic Application (`LC_MAIN` + `/dev/fb0` ST7789 Framebuffer Rendering) — 3/3 Consecutive Clean Boots Verified on `dacbce4`**:
  - **Part A — Kernel VFS `/usr/lib/dyld` & `/usr/lib/libSystem.B.dylib` Integration + Position-Independent `MH_DYLINKER`**:
    - Expanded `mockfs` to `135,168 B` (`33` pages: `/sbin/launchd` `24 KB @0`, `/bin/sysinfo` `72 KB @24576`, `/etc/motd` `4 KB @98304`, `/usr/lib/dyld` `16 KB @102400`, `/usr/lib/libSystem.B.dylib` `16 KB @118784`) while keeping root `/system` mounted to read-only eMMC `ext4` and resetting `live_vp` on `close()` of `0755` `/tmp` executables so `execve()` always establishes fresh UBC pages.
    - Built a real `MH_DYLINKER` `/usr/lib/dyld` (`12,692 B`, `-seg1addr 0x00100000`, `0 blx`, verified `rebase_size == 0` so any XNU `dyld_aslr_page_offset` runs position-independently from instruction 0) receiving `[sp+0] = mh`, `argc`, `argv`, `envp`, `apple` directly from XNU `load_dylinker` / `kern_exec.c`.
  - **Part B — Multi-Dylib `LC_LOAD_DYLIB` DAG, Export-Trie Walker, Bind/Lazy-Bind VMs & Topological Constructors**:
    - Built `/usr/lib/libSystem.B.dylib` (`8,784 B`, `0 blx`, exporting `dyld_stub_binder`, syscall/sysctl/urandom wrappers, `_xsys_step_order`, and Mach `TASK_BOOTSTRAP_PORT` telemetry `_xsys_report_bootstrap`) and dependent framework `/tmp/libui431.dylib` (`8,828 B`, `0 blx`, `LC_LOAD_DYLIB "/usr/lib/libSystem.B.dylib"`, driving ST7789 `/dev/fb0` + `/dev/urandom` FNV-1a verification).
    - Implemented breadth-first `LC_LOAD_DYLIB` DAG loading with install-name singleton deduplication (`/usr/lib/libSystem.B.dylib` shared across `libui431.dylib` and `dyn_app`), full `LC_DYLD_INFO_ONLY` **Export-Trie** prefix-tree lookup, **Rebase** + **Bind** + multi-entry `0x00`-delimited **Lazy-Bind** bytecode VMs (`ldr pc, [pc]` ARM symbol stubs, `0 blx`), strict `W^X` segment protection + PoU `sys_icache_invalidate`, and post-order DFS execution of `S_MOD_INIT_FUNC_POINTERS` (`__mod_init_func`) constructors (`libSystem (1) -> libui431 (2) -> dyn_app (3) -> main (4)`).
  - **Part C — Real Dynamically-Linked ASLR `MH_PIE` Executable (`/tmp/dyn_app`, `LC_MAIN`) Launched Twice via `execve()`**:
    - Built `/tmp/dyn_app` (`8,712 B`, `MH_EXECUTE | MH_DYLDLINK | MH_PIE`, `0 blx`, standard `int main(argc, argv, envp, apple)` via `LC_MAIN`) and launched two consecutive `execve("/tmp/dyn_app", {"/tmp/dyn_app", "--pie-ui", "431", NULL}, {"DYLD_ENV=431", NULL})` processes under `--dyldd`, verifying `apple[0] != NULL`, `seq == 4`, `/dev/fb0` ST7789 `240x320 RGB565` band rendering + entropy hash, Mach `0x4311` bootstrap report, and exit code `0x6b` x2 (`EXIT:0000006b` x2 -> `CON:DYLD_PIE_TRIE_BIND_OK!` -> `EXIT:000000ab` -> `CON:NATIVE_DYLD_EXEC_OK!` -> `EXIT:0000002c`).
  - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`28.3s`, `~27s`, `28.3s` auto-return; `MACH_SIZE = 6,475,624 B`, `0 mod 8`, archived at `/tmp/xnu-boot-431-verified.img`).

### #432 (BIG MILESTONE — 2026-12-06, k4184/k4186/k4187, sha256 `fb39210b6336aabe04b076964c9e54a7275b9387f5d69c388d6cc7ae344ad143`, 3/3 Hardware Boots Verified)
- **Permanent Zero-Manual-Reset Policy (`尽量不要我进行手动重启操作`)**: Enforced across all `.agent/` files; all kernel exits auto-return to `lk2nd` fastboot in ~28s via `PEHaltRestartInternal`, with non-persistent `fastboot boot` ONLY.
- **Native Darwin Forkless `posix_spawn` (`SYS_posix_spawn = 244`, `POSIX_SPAWN_START_SUSPENDED | SETPGROUP | SETSIGDEF | SETSIGMASK` + `PSFA_OPEN`/`PSFA_DUP2`/`PSFA_CLOSE`) + Kernel-Anchored `/usr/lib/dyld` `__DATA,__all_image_info` (`176 B`, `0` Relocations) + `lldb`-Grade Cross-Process Inspection (`task_for_pid -45`, `pid_for_task -46`, `TASK_DYLD_INFO = 17`, `mach_vm_read_overwrite = MIG 4808`)**:
  - **Mockfs Expansion (`167,936 B` / `41` Pages)**: Expanded `MOCKFS_SYSINFO` `72 KB -> 88 KB` (`90,112 B @24576`), `MOCKFS_MOTD` `4 KB @114688`, `MOCKFS_DYLD` `16 KB -> 24 KB` (`24,576 B @118784`), and `MOCKFS_LIBSYSTEM` `16 KB -> 24 KB` (`24,576 B @143360`).
  - **Part A — `libSystem.B.dylib` (`9,016 B`, `0 blx`) & `SYS_posix_spawn (244)` ABI**: Verified exact 32-bit `armv7k` kernel ABI sizes (`sizeof(user32__posix_spawn_args_desc) = 72 B`, `px_sa_offset = 188 B`, `sizeof(_psfa_action_t) = 1040 B` with `uint16_t psfao_mode` and `psfao_path` at `+14`), padded parent FDs `1..3` to `/dev/null` so `pipe()` descriptors land at `>= 4` without `PSFA_DUP2`/`PSFA_CLOSE` self-clobber, and exported `_xsys_getppid`, `_xsys_getpgrp`, `_xsys_kill`, `_xsys_sigprocmask`, and `_xsys_posix_spawn_simple` in `/usr/lib/libSystem.B.dylib`.
  - **Part B — `/usr/lib/dyld` (`17,044 B`, `0 blx`, `rebase_size == 0`) `__DATA,__all_image_info`**: Added `176 B` (`0xb0`) `struct dyld_all_image_infos32` in `__DATA,__all_image_info` (auto-registered by XNU `mach_loader.c:348` -> `task_set_dyld_info`), keeping link-time `version == 0` and zero pointer initializers so `rebase_size == 0` holds under arbitrary `dyld_aslr_page_offset`, then populating `version = 17`, `infoArrayCount`, `infoArray`, `dyldImageLoadAddress`, `dyldAllImageInfosAddress`, `executable_path=` main path, and `libSystemInitialized = 1` after topological constructors complete.
  - **Part C — `--spawnd` & ASLR `MH_PIE` `/tmp/spawn_worker` (`9,000 B`, `0 blx`)**: Spawns `/tmp/spawn_worker` suspended via `SYS_posix_spawn(244)`, attaches via `task_for_pid (-45)` & verifies `pid_for_task (-46)`, confirms `MACH_TASK_BASIC_INFO.suspend_count >= 1` and pre-bootstrap `TASK_DYLD_INFO` (`flavor = 17, count = 3` under 32-bit `mach_vm_address_t`) `version == 0` via `mach_vm_read_overwrite` (`MIG 4808`, `44 B` request / `40 B` reply under 32-bit `mach_vm_address_t`), sends masked `SIGUSR1 (30)` + `SIGCONT (19)` to resume into `/usr/lib/dyld`, then reads live `version == 17`, `libSystemInitialized == 1`, remote `0xfeedface` `MH_DYLINKER`/`MH_EXECUTE`/`MH_DYLIB` headers and all 3 remote path strings from `child_task` VM before worker renders to `/dev/fb0` and exits `0x6c` (`CON:SPAWN_TFP_DYLDINFO_OK!` -> `EXIT:000000ac` -> `CON:POSIX_SPAWN_DBG_OK!` -> `EXIT:0000002c`).
   - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`~24s`, `24s`, `~24s` auto-return to `lk2nd` fastboot, zero manual resets; `MACH_SIZE = 6,508,392 B`, `MOD8 = 0`, archived at `/tmp/xnu-boot-432-verified.img`): `CON:DYLD_PIE_TRIE_BIND_OK!` -> `CON:NATIVE_DYLD_EXEC_OK!` -> `EXIT:0000006c` -> `CON:SPAWN_TFP_DYLDINFO_OK!` -> `EXIT:000000ac` -> `CON:POSIX_SPAWN_DBG_OK!` -> `EXIT:0000002c`.

### #433 (BIG MILESTONE — 2026-12-06, k60..k65, sha256 `80241ed67478ef197d0589354988d93e269695ebdb5b3bf636a5c50cb7f9c2b6`, 3/3 Hardware Boots Verified)
- **Permanent Zero-Manual-Reset Policy (`尽量不要我进行手动重启操作`)**: Strictly upheld across all `.agent/` files; non-persistent `fastboot boot` ONLY, auto-returning cleanly to `lk2nd` fastboot in `25s..26s`.
- **Native `libdyld` <-> `/usr/lib/dyld` Runtime `dlopen` / `dlsym` / `dladdr` Plugin Architecture + Native XNU `SYS_proc_info (336)` Process/Task/Open-FD/Thread-Name Introspection + Strict Guarded Mach Service Ports (`-24` / `-25`) & Binary XPC-Lite Dictionary RPC Daemon (`/tmp/xpc_srv433` + `--procd`)**:
  - **Mockfs Expansion (`192,512 B` / `47` Pages)**: `/sbin/launchd` `24 KB @0`, `/bin/sysinfo` `112 KB @24576` (`114,688 B`), `/etc/motd` `4 KB @139264`, `/usr/lib/dyld` `24 KB @143360` (`17,488 B`, `0 blx`, `rebase_size == 0`), `/usr/lib/libSystem.B.dylib` `24 KB @167936` (`10,072 B`, `0 blx`).
  - **Part A — Runtime `libdyld` Plugin Hot-Loading (`dlopen` / `dlsym` / `dladdr` / `_dyld_image_count`)**: Persistent `.bss` `g_dyld_ctx` in `/usr/lib/dyld` binds 6 runtime `libdyld` dispatch vectors into `/usr/lib/libSystem.B.dylib` via `_xsys_bind_dyld_ops` prior to constructor execution. Inside `/tmp/xpc_srv433` (`9,724 B`, `MH_PIE`, `0 blx`), `xsys_dlopen("/tmp/libplug433.dylib", RTLD_NOW)` hot-loads `/tmp/libplug433.dylib` (`8,552 B`, `0644`, `0 blx`), deduplicates `libSystem.B.dylib`, runs Rebase/Bind/Lazy-Bind VMs, enforces `W^X` + PoU `sys_icache_invalidate`, runs plugin constructors, updates `__DATA,__all_image_info` (`infoArrayCount: 3 -> 4`, `timestamp: 2 -> 3`), resolves `plug_xpc_eval` via `dlsym` Export-Trie lookup, and verifies reverse symbol/header ownership via `dladdr`.
  - **Part B — Four 32-Bit `armv7k` XNU-10063 Kernel Fixes & Native `SYS_proc_info (336)` Introspection**:
    1. `bsd/kern/proc_info.c`: Unpacked 7-word `uu_arg[0..6]` directly under `!__LP64__` to eliminate the 4-byte 8-byte-alignment hole before `uint64_t arg` in `struct proc_info_args` (`sy_arg_bytes = 28` vs `sizeof = 32`).
    2. `osfmk/kern/bsd_kern.c` (`fill_taskprocinfo`): Added `!__LP64__` `pmap_resident_count(map->pmap) * PAGE_SIZE` RSS fallback when `task_ledgers.phys_mem` is zero, matching `MACH_TASK_BASIC_INFO`.
    3. `osfmk/ipc/mach_kernelrpc.c` (`_kernelrpc_mach_port_destruct_trap`): Unpacked 5-word unmunged ARM32 Mach trap register frame (`MACH_TRAP_TABLE_ENTRY_SIZE_NUM = 8`) under `!__LP64__` to eliminate the 4-byte alignment hole at `+12` before `uint64_t guard`; aligned guard value to 32-bit `mach_port_context_t` (`vm_offset_t ip_context = 0xbeefcafeu`).
    4. `osfmk/kern/backtrace.c` (`backtrace_user`): Replaced `getCpuDatap()->cpu_int_state` (NULL outside hardware IRQ, crashing `vm_record_rtfault`) with `find_user_regs((thread_t)thread)` + NULL guard.
    - Verified `PROC_SELFSET_THREADNAME` (`"xpc.srv.433"`), `PROC_INFO_CALL_LISTPIDS`, `PROC_PIDT_SHORTBSDINFO` (PID 1 `"launchd"`), `PROC_PIDTASKINFO` (`pti_resident_size > 0`, `pti_syscalls_unix > 0`, `pti_threadnum >= 1`), and `PROC_PIDLISTFDS` (`>= 8 B`).
  - **Part C — Strict Guarded Mach Service Port & Binary `XPC3` Dictionary RPC + Remote 4-Image Verification**: `--procd` spawns `/tmp/xpc_srv433` via forkless `SYS_posix_spawn(244)`, receives strict guarded (`MPO_CONTEXT_AS_GUARD | MPO_INSERT_SEND_RIGHT | MPO_STRICT = 0x31`) service port over `TASK_BOOTSTRAP_PORT` (`0x4331`), exchanges `0x58504333` (`"XPC3"`) key-value dictionaries (`0x4332 -> 0x4333`) invoking hot-loaded `plug_xpc_eval(0x1234, 0x5678)`, inspects live remote `__all_image_info` (`infoArrayCount == 4`, `imgs[3] == "/tmp/libplug433.dylib"`) via `task_for_pid (-45)` + `TASK_DYLD_INFO (17)` + `mach_vm_read_overwrite (MIG 4808)`, acknowledges `0x4334` so `xpc_srv433` tears down the strict guarded port via `_kernelrpc_mach_port_destruct_trap (-25)`, renders cyan band `252..276` (`0x07ff`) to `/dev/fb0`, and exits `0x6d`.
  - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`25s`, `26s`, `26s` auto-return to `lk2nd` fastboot, zero manual resets; `MACH_SIZE = 6,524,776 B`, `MOD8 = 0`, archived at `/tmp/xnu-boot-433-verified.img`): `CON:SPAWN_TFP_DYLDINFO_OK!` -> `CON:POSIX_SPAWN_DBG_OK!` -> `EXIT:0000006d` -> `CON:DYLD_DLOPEN_PROCINFO_OK!` -> `EXIT:000000ad` -> `CON:LIBDYLD_PROC_XPC_OK!` -> `EXIT:0000002c`.

### #434 (BIG MILESTONE — 2026-12-06, k4241..k4247, sha256 `d64124bda05d251cd464dbf528a2cfe4e0e41b922a7c20f34782148ea61e6682`, 3/3 Hardware Boots Verified)
- **Permanent Zero-Manual-Reset Policy (`尽量不要我进行手动重启操作`)**: Strictly upheld across all `.agent/` files; non-persistent `fastboot boot` ONLY, auto-returning cleanly to `lk2nd` fastboot in `30.4s` / `29.4s` / `26.4s`.
- **Native Apple Grand Central Dispatch (`libdispatch`) Kernel Workqueue (`SYS_bsdthread_register = 366`, `SYS_workq_open = 367`, `SYS_workq_kernreturn = 368`, `PROC_PIDWORKQUEUEINFO = 12`) Across 4 Cortex-A7 Cores + Native `libxpc` `IKOT_FILEPORT` Zero-Copy Mach FD Passing (`SYS_fileport_makeport = 430` / `SYS_fileport_makefd = 431`, `PROC_PIDLISTFILEPORTS = 14`) + Kernel Guarded File Descriptors (`441`/`485`/`444`/`442`, `PROC_PIDFDVNODEINFO = 1`) + Runtime `libdyld` `dlclose()` Unloading & Live `all_image_infos` Compaction (`/tmp/gcd_xpc434` + `--gcdd`)**:
  - **Mockfs Expansion (`217,088 B` / `53` Pages)**: `/sbin/launchd` `24 KB @0` (`17,404 B`), `/bin/sysinfo` `136 KB @24576` (`116,956 B` / `139,264 B` slot), `/etc/motd` `4 KB @163840`, `/usr/lib/dyld` `24 KB @167936` (`17,572 B`, `0 blx`, `rebase_size == 0`), `/usr/lib/libSystem.B.dylib` `24 KB @192512` (`10,948 B`, `0 blx`).
  - **Part A — Kernel Workqueue Shims (`bsd/pthread/pthread_shims.c`) & Lock-Free `libdispatch` Workqueue Runtime**:
    - Registered built-in ARMv7 `msm_pthread_functions` (`workq_create_threadstack`, `workq_destroy_threadstack`, `workq_markfree_threadstack`, `workq_handle_stack_events`, and `workq_setup_thread` populating `r0..r5, sp, pc, cpsr` via `find_user_regs(th)` and returning via `thread_exception_return()`) alongside `bsdthread_register (366)` (`p_threadstart`, `p_wqthread`, `P_LREGISTER`) and `bsdthread_terminate (361)` (`workq_thread_terminate` + `thread_terminate_self`).
    - Implemented lock-free `ldrex`/`strex` workqueue ring + naked `_xsys_wqthread_trampoline` in `/usr/lib/libSystem.B.dylib`, dispatching both constrained `THREAD_QOS_DEFAULT` (`0x000008ff`) and overcommit `THREAD_QOS_USER_INITIATED` (`0x800010ff`) work items via `WQOPS_QUEUE_REQTHREADS (0x20)`, parking idle workers via `WQOPS_THREAD_RETURN (0x04)`, exiting cleanly on `WQ_SETUP_EXIT_THREAD (8)`, and auditing `PROC_PIDWORKQUEUEINFO (12)` with `swtch_pri` backoff across `workq_lock_try` SMP contention.
  - **Part B — Kernel Guarded File Descriptors & Zero-Copy `IKOT_FILEPORT` Mach RPC (`XPC4`)**:
    - Verified `guarded_open_np (441)` (`O_CLOEXEC | O_CREAT | O_TRUNC | O_RDWR = 0x01000602`, 64-bit `guard1 = 0x4340deadbeefcafeULL`, `0x1b = CLOSE|DUP|FILEPORT|WRITE`), `PROC_PIDFDVNODEINFO` (`fi_status & PROC_FP_GUARDED`, exported `fi_guardflags == 0x0b`), `guarded_write_np (485)` (`22 B` `"GVAULT434:GCD_XPC_OK!\n"`), `change_fdguard_np (444)` rotating to `guard2 = 0x4341cafebabe1234ULL` (`0x13`, dropping `GUARD_FILEPORT` to unlock `fileport_makeport`), and `guarded_close_np (442)`.
    - Exported `/tmp/gvault434.bin` `fileglob` via `fileport_makeport (430)`, closed local `rfd0`, verified `PROC_PIDLISTFILEPORTS (14)`, and shipped `xfer_fport` (`MOVE_SEND = 17`) over complex `XPC4` (`0x58504334`) Mach RPC (`0x4342 -> 0x4343`) to `posix_spawn`-launched `/tmp/gcd_xpc434` (`10,144 B`, `MH_PIE`, `0 blx`), which reconstituted the BSD FD via `fileport_makefd (431)` and hashed the payload inside a GCD workqueue worker thread alongside 3 concurrent plugin workers.
  - **Part C — Runtime `libdyld` `dlclose()` Unloading & Live `all_image_infos` Compaction**:
    - Extended `/usr/lib/dyld` to a 7-op runtime dispatch vector adding `dyld_api_dlclose` (`_xsys_dlclose`), firing `dyld_image_removing (mode = 1)`, unmapping plugin segments via `_kernelrpc_mach_vm_deallocate_trap (-12)`, compacting `infoArrayCount: 4 -> 3`, and bumping `timestamp` (`3 -> 4`), verified both in-process (`dladdr(plug_fn) == 0`) and cross-process via `task_for_pid (-45)` + `TASK_DYLD_INFO (17)` + `mach_vm_read_overwrite (MIG 4808)`.
  - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`30.4s`, `29.4s`, `26.4s` auto-return to `lk2nd` fastboot, zero manual resets; `MACH_SIZE = 6,557,552 B`, `MOD8 = 0`, archived at `/tmp/xnu-boot-434-verified.img`): `EXIT:0000006c` -> `CON:SPAWN_TFP_DYLDINFO_OK!` -> `EXIT:000000ac` -> `CON:POSIX_SPAWN_DBG_OK!` -> `EXIT:0000006d` -> `CON:DYLD_DLOPEN_PROCINFO_OK!` -> `EXIT:000000ad` -> `CON:LIBDYLD_PROC_XPC_OK!` -> `EXIT:0000006e` -> `CON:GCD_WORKQ_FILEPORT_DLCLOSE_OK!` -> `EXIT:000000ae` -> `CON:DISPATCH_GUARD_XPC_OK!` -> `EXIT:0000002c`.

### #435 (BIG MILESTONE — 2026-12-06, k4297..k4303, sha256 `0a7343af0062ab206f565f9369ccafe82b9734a9cc954b9e757192b74a24f155`, 3/3 Hardware Boots Verified)
- **Permanent Zero-Manual-Reset Policy (`尽量不要我进行手动重启操作`) & Unified Zero-Leak Entrypoint (`./xnu.sh`)**: Strictly upheld across all `.agent/` files; built, booted, verified, and archived via unified `./xnu.sh` with `0` `/tmp` leaks and automatic `26.4s` / `25.4s` / `25.4s` return to `lk2nd` fastboot.
- **Native Apple `os_unfair_lock` Kernel Turnstile Priority Inheritance (`SYS_ulock_wait = 515` / `SYS_ulock_wake = 516`, `UL_UNFAIR_LOCK = 2`) Across 4 Cortex-A7 Cores + `libdispatch` `SYS_kevent64 (369)` Event-Source Multiplexer (`EVFILT_USER` `DATA_OR` + `EVFILT_TIMER` + `EVFILT_MACHPORT`) + SMR Mach Voucher Propagation (`host_create_mach_voucher_trap = -70` / `extract = -72`, `MACH_RCV_VOUCHER = 0x800`) + Kernel-Verified `audit_token_t` (`MACH_RCV_TRAILER_AUDIT`) & Shared-Memory `notifyd` (`/noti435`, `/tmp/evt_xpc435` + `--evtd`)**:
  - **Mockfs Expansion (`241,664 B` / `59` Pages)**: `/sbin/launchd` `24 KB @0` (`17,436 B`), `/bin/sysinfo` `160 KB @24576` (`133,488 B` / `163,840 B` slot), `/etc/motd` `4 KB @188416`, `/usr/lib/dyld` `24 KB @192512` (`17,572 B`, `0 blx`, `rebase_size == 0`), `/usr/lib/libSystem.B.dylib` `24 KB @217088` (`15,812 B`, `0 blx`).
  - **Part A — SMR Mach Voucher Resource Manager (`osfmk/ipc/ipc_voucher.{h,c}`) & `os_unfair_lock` Turnstile**:
    - Enabled `MACH_VOUCHER_ATTR_KEY_NUM = MACH_VOUCHER_ATTR_KEY_TEST (8)` and `user_data_manager` (`MACH_VOUCHER_ATTR_KEY_USER_DATA = 7`, `MACH_VOUCHER_ATTR_USER_DATA_STORE = 211`) on `ARM_BOARD_CONFIG_MSM8909`; verified SMR hash-bucket deduplication (`vport1 == vport2`) and recipe extraction (`-72`) on `"VCH435:ACT_9901"`.
    - Implemented authentic Darwin `os_unfair_lock` in `/usr/lib/libSystem.B.dylib`: owner stores `mach_thread_self() (-27)` (low 2 bits `0x3`, bit 0 = no waiters), contenders clear bit 0 (`cur & ~1u`) and block in `SYS_ulock_wait (515, UL_UNFAIR_LOCK)` where XNU's `ipc_entry_name_mask` restores `| 0x3` to resolve `owner_thread` and activate `TURNSTILE_ULOCK` priority inheritance across all 4 Cortex-A7 cores (`g_ul_waits >= 1`, `g_ul_wakes >= 1`, `g_protected_acc == 4`).
  - **Part B — `libdispatch` `kevent64 (369)` Event-Source Multiplexer, `MACH_RCV_TRAILER_AUDIT` & `notifyd` Shared Memory**:
    - Armed 3 live `kevent64_s` (`48 B`) sources in `/tmp/evt_xpc435` (`14,756 B`, `MH_PIE`, `0 blx`): `EVFILT_USER (-10)` coalescing `NOTE_FFOR | NOTE_TRIGGER` bitmasks (`0x1|0x2|0x4|0x8 = 0x0f`) from 4 concurrent GCD workers, `EVFILT_TIMER (-7, NOTE_NSECONDS = 5 ms)`, and `EVFILT_MACHPORT (-8, EV_ONESHOT)` on a Mach portset wrapping a strict guarded service port (`0x31`, `0x4350beef`).
    - Received `XPC5` notification (`0x4352`) with `MACH_RCV_VOUCHER (0x800) | MACH_RCV_TRAILER_ELEMENTS(MACH_RCV_TRAILER_AUDIT)` (`0x03000902`), verifying the kernel-forged `52 B` `mach_msg_audit_trailer_t` (`euid == 0`, `audit_pid == supervisor_pid`, `pidversion != 0`), extracting the cross-process `IKOT_VOUCHER` recipe via trap `-72`, reading/acking Darwin `notifyd` `/noti435` shared memory (`0x4350dead12345678ULL` -> `"NOTK"`), unloading `/tmp/libplug433.dylib` via `dlclose()` (`4 -> 3`), and rendering gold band `250..274` (`0xffe0`) on `/dev/fb0`.
  - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`26.4s`, `25.4s`, `25.4s` auto-return; `MACH_SIZE = 6,574,024 B`, `MOD8 = 0`, archived at `artifacts/milestones/xnu-boot-435-verified.img`): `CON:SPAWN_TFP_DYLDINFO_OK!` .. `CON:DISPATCH_GUARD_XPC_OK!` -> `EXIT:0000006f` -> `CON:UNFAIR_KEV64_VOUCHER_OK!` -> `EXIT:000000af` -> `CON:DISPATCH_SRC_NOTIFY_OK!` -> `EXIT:0000002c`.

### #436 (BIG MILESTONE — 2026-12-07, k4354..k4360, sha256 `bbdd94af75215bd550cd70acfff799eec5fac9c4e9e32447b3a7a732caa36408`, 3/3 Hardware Boots Verified)
- **Permanent Zero-Manual-Reset Policy (`尽量不要我进行手动重启操作`) & Unified Zero-Leak Entrypoint (`./xnu.sh`)**: Strictly upheld across all `.agent/` files; built, booted, verified, and archived via `./xnu.sh` with `0` `/tmp` leaks and automatic `28.4s` / `32.4s` / `28.4s` return to `lk2nd` fastboot.
- **Native XNU 4-Core `kdebug` / `os_signpost` Kernel Trace Subsystem (`SYS_kdebug_trace = 180` + `sysctl [CTL_KERN=1, KERN_KDEBUG=24]` `KDSETBUF`/`KDSETUP`/`KDENABLE`/`KDGETBUF`/`KDREADTR`/`KDREMOVE`) + Real-Time `work_interval_t` (`SYS_work_interval_ctl = 499`, Cross-Process `IKOT_WORK_INTERVAL` Thread-Group Join & Deadline `NOTIFY`) + 4-Core PL0 `CNTPCT` `mach_absolute_time` & Precision `mach_timebase_info (-89)` / `mach_wait_until (-90)` + Authentic `CoreFoundation` `"bplist00"` Binary Property-List Zero-Copy CoW `OOL` RPC (`/tmp/kdbg_wi436` + `--kdbgd`)**:
  - **Mockfs Expansion (`266,240 B` / `65` Pages)**: `/sbin/launchd` `24 KB @0` (`17,472 B`), `/bin/sysinfo` `184 KB @24576` (`154,376 B` / `188,416 B` slot), `/etc/motd` `4 KB @212992`, `/usr/lib/dyld` `24 KB @217088` (`17,572 B`, `0 blx`, `rebase_size == 0`), `/usr/lib/libSystem.B.dylib` `24 KB @241664` (`16,512 B`, `0 blx`), `/tmp/kdbg_wi436` (`14,544 B`, `MH_PIE`, `0 blx`).
  - **Part A — Four Targeted 32-Bit `armv7k` XNU-10063 Kernel Fixes**:
    1. `bsd/kern/kdebug_common.c` (`kdebug_startup`): Restored boot-time `kdebug_init(new_nkdbufs, trace_typefilter, ...)` (with `new_nkdbufs == 0` and triage buffers still skipped) so the `8 KB` `kdbg_typefilter` bitmap + `IKOT_NAMED_ENTRY` are allocated and `kd_early_done = true` is armed for live per-CPU `kd_storage` tracing.
    2. `osfmk/arm/port_stubs.c`: Defined `kperf_kdebug_active = 0` and `kperf_on_cpu_active = 0` as zero-initialized `.bss` `int` variables matching `osfmk/kperf/kperf.h` (`extern boolean_t`, eliminating false-positive `.text` instruction-word reads), and silenced `commpage_update_kdebug_state`, `interrupt_trace`/`interrupt_trace_exit`, `mach_syscall_trace`/`mach_syscall_trace_exit`, `IOSleep`, `kperf_reset`, and `_os_log_internal`.
    3. `bsd/kern/sys_work_interval.c` (`work_interval_ctl`): Unpacked 5 register words `uap_w[0..4]` under `!__LP64__` to eliminate the 4-byte alignment hole before `uint64_t work_interval_id`.
    4. `osfmk/arm/cpu.c` (`cpu_timebase_init`): Enabled `CNTKCTL |= 0x3` (`PL0PCTEN | PL0VCTEN`) across CPU 0 and secondary CPUs 1..3 under `__ARM_TIME_TIMEBASE_ONLY__`, enabling zero-syscall 64-bit PL0 `CNTPCT` (`mrrc p15, 0, lo, hi, c14`) reads on all 4 Cortex-A7 cores.
  - **Part B — 4-Core `kdebug` / `os_signpost` Merging & Cross-Process `IKOT_WORK_INTERVAL` Deadline Pacing**:
    - `--kdbgd` configures `nkdbufs = 8192` (`KERN_KDSETBUF` -> `KERN_KDSETUP` -> `KERN_KDENABLE(1)`), verifies `KERN_KDGETBUF` (`nkdbufs == 8127 >= 4096`, `nolog == 0`, `nkdthreads > 0`, `bufid == self_pid`), spawns `/tmp/kdbg_wi436` via forkless `SYS_posix_spawn(244)`, receives both its guarded service port (`0x4360beef`) and its `IKOT_WORK_INTERVAL` send right (`CREATE2` `flags = 0x7 = JOINABLE|GROUP|UNRESTRICTED`, named `"rt436"` via `SET_NAME`), verifies `GET_FLAGS == 0x7` and joins the shared kernel `thread_group` across tasks via `JOIN (5)`.
    - `/tmp/kdbg_wi436` hot-loads `/tmp/libplug433.dylib` via `dlopen()`, dispatches 4 concurrent GCD workqueue workers emitting matched `DBG_APPS` `DBG_FUNC_START` (`0x21044361`) and `DBG_FUNC_END` (`0x21044362`) signposts across the 4 Cortex-A7 cores, joins its `work_interval`, queries `mach_timebase_info_trap (-89)` (`numer/denom = 125/24`), paces a `4000 us` hardware deadline window via PL0 `CNTPCT` + `mach_wait_until_trap (-90)`, reports `WORK_INTERVAL_OPERATION_NOTIFY (3)` + `DESTROY (2)`, compacts dynamic images via `dlclose()` (`4 -> 3`), and renders cyan-mint band `300..320` (`0x07ef`) on ST7789 `/dev/fb0`.
    - `--kdbgd` disables live tracing and drains merged 32-byte `kd_buf` records via `KERN_KDREADTR (10)` (bytes in, record count out), verifying supervisor signpost `0x2104435c` + all 4 worker `START` (`start_mask == 0x0f`) + all 4 worker `END` (`end_mask == 0x0f`, `end_xor == exp_xor`, valid `cpu < 4` in `timestamp >> 56`, non-zero `thread_tid` in `arg5`), then tears down cleanly via `KERN_KDREMOVE (7)` and `JOIN(0)`.
  - **Part C — Spec-Compliant `CoreFoundation` `"bplist00"` Binary Property-List Zero-Copy CoW `OOL` RPC (`XPC6`)**:
    - Implemented full `"bplist00"` binary serializer & parser (`CFDictionary` `0xD0|count`, `CFString` `0x50`, `CFNumber` 64-bit big-endian `0x13`, `CFData` `0x40`, 2-byte big-endian offset table, and 32-byte trailer) in `/usr/lib/libSystem.B.dylib` and `/bin/sysinfo`, exchanging configuration & telemetry dictionaries zero-copy via `MACH_MSG_OOL_DESCRIPTOR` (`MACH_MSG_VIRTUAL_COPY`) with post-send sender mutation proving XNU CoW snapshot isolation.
  - **Hardware Verification (Non-Persistent `fastboot boot` ONLY)**: 3/3 consecutive clean cold boots on `dacbce4` (`28.4s`, `32.4s`, `28.4s` auto-return; `MACH_SIZE = 6,606,784 B`, `MOD8 = 0`, archived at `artifacts/milestones/xnu-boot-436-verified.img`): `CON:SPAWN_TFP_DYLDINFO_OK!` .. `CON:DISPATCH_SRC_NOTIFY_OK!` -> `EXIT:00000070` -> `CON:KDEBUG_WORKINT_BPLIST_OK!` -> `EXIT:000000b0` -> `CON:SIGNPOST_RT_CF_OK!` -> `EXIT:0000002c`.

### Milestone #437 — Native `CoreFoundation` `CFRunLoop` + `IKOT_TIMER` (`-91..-95`) + Process Resource/Jetsam Coalitions (`458`/`459`) + Kernel `SYS_ledger (373)` & `SYS_bsdthread_ctl (478)` (2026-12-07)
- **SHA-256**: `515d9832c2c826166043aed1148d1686abf481f96ba4f30b3bbc2b6abae8cc2a` (`artifacts/milestones/xnu-boot-437-verified.img`, `4,026,368 B`; `mach.release.msm8909` `6,623,160 B`, `MOD8 = 0`, `71`-page `mockfs` `290,816 B`)
- **Kernel Enhancements**:
  - Fixed 32-bit `!__LP64__` 4-byte alignment holes in `osfmk/kern/mk_timer.c` (`mk_timer_arm_trap = -93` 3-word unpack `mkt_w[0..2]` and `mk_timer_arm_leeway_trap = -95` 7-word unpack `mkt_w[0..6]`).
  - Silenced 5 harmless lifecycle trace stubs in `osfmk/arm/port_stubs.c` (`kperf_lazy_make_runnable`, `kpc_thread_destroy`, `machine_thread_destroy`, `machine_task_terminate`, `iokit_task_terminate`), shrinking boot console log volume by ~`41 KB` (`total = 0x175bc`) and stabilizing full DRAM console verification at ~`33s` via persistent `pyusb` `FastbootBulkReader`.
- **Userland Subsystem Closure (`--cfcoal` & `/tmp/cfrun_coal437`, `0 blx`)**:
  - **Part A (`CFRunLoop` + `IKOT_TIMER`)**: Exported `CFRunLoop` (`CFRunLoopGetCurrent`, `CFRunLoopAddTimer`, `CFRunLoopAddMachPort`, `CFRunLoopRunInMode`, `CFRunLoopStop`) in `/usr/lib/libSystem.B.dylib`, multiplexing a guarded `CFMachPort` (`0x4370beef`) with one-shot `MK_TIMER_NORMAL` and repeating `MK_TIMER_CRITICAL` leeway `IKOT_TIMER` sources inside a Mach portset, plus exact `mk_timer_arm` + `mk_timer_cancel` armed-deadline round-trip verification.
  - **Part B (Resource & Jetsam Coalitions)**: Created `COALITION_TYPE_RESOURCE` (`0x400`) and `COALITION_TYPE_JETSAM` (`0x410`) coalitions via `SYS_coalition (458)`, named the Jetsam thread group `"com.xnu.cf437"` via `SYS_coalition_info (459, SET_NAME = 2)`, verified `PROC_INFO_CALL_LISTCOALITIONS (11)`, spawned `/tmp/cfrun_coal437` directly into `[ROLE_LEADER=1, ROLE_XPC=2]` via `SYS_posix_spawn (244)` `coal_info`, verified `PROC_PIDCOALITIONINFO (20)`, audited post-exit `COALITION_INFO_RESOURCE_USAGE (1)` (`tasks_started == 1`, `tasks_exited == 1`, `cpu_time > 0`), and executed `COALITION_OP_TERMINATE (2)` + `COALITION_OP_REAP (3)`.
  - **Part C (`SYS_ledger 373` + `SYS_bsdthread_ctl 478` + `XPC7` `"bplist00"`)**: Verified 4-core `BSDTHREAD_CTL_QOS_MAX_PARALLELISM == 4` and pthread QoS override start/end via `SYS_bsdthread_ctl (478)`, ran a 4-core GCD compute burst, audited `SYS_ledger (373)` (`LEDGER_INFO`, `LEDGER_TEMPLATE_INFO`, `LEDGER_ENTRY_INFO` `cpu_time` `lei_credit > 0`), compacted `/tmp/libplug433.dylib` via `dlclose()` (`4 -> 3`), exchanged `"bplist00"` CoW OOL dictionary `0x4373`, and painted coral band `224..248` (`0xfbe0`) on ST7789 `/dev/fb0`.
- **3/3 Consecutive Cold-Boot Verification on `dacbce4` (Non-Persistent `fastboot boot` ONLY)**:
  - Run 1: `28.4s` auto-return, `wpos=0x8524 total=0x175bc` -> `B437_RUN1_VERIFIED_OK!`
  - Run 2: `28.4s` auto-return, `wpos=0x84e4 total=0x1756b` -> `B437_RUN2_VERIFIED_OK!`
  - Run 3: `29.4s` auto-return, `wpos=0x8674 total=0x176e0` -> `B437_RUN3_VERIFIED_OK!` (`EXIT:00000071` -> `CON:CFRUNLOOP_COALITION_LEDGER_OK!` -> `EXIT:000000b1` -> `CON:MKTIMER_COAL_LEDGER_OK!` -> `EXIT:0000002c`).

### Milestone #438 — Native Real-Time `mach_eventlink` (`MIG 716200..716203` + `SYS 496..498`) + `RunningBoard` / `Jetsam` `memorystatus` (`440`/`453`/`534`) + Structured `os_reason` / `kcdata` Exit Telemetry (`520` + `proc_info 24/25`) (2026-12-07)
- **SHA-256**: `ec6bb4611ee413ded0b55c7caee169ea2cfbf84a2a4ca54f0e311d634196fcee` (`artifacts/milestones/xnu-boot-438-verified.img`, `4,036,608 B`; `mach.release.msm8909` `6,656,016 B`, `MOD8 = 0`, `77`-page `mockfs` `315,392 B`)
- **Kernel Enhancements**:
  - Enabled real MIG-generated `./mach/mach_eventlink_server.c` (`716200..716203`) in `osfmk/conf/files` and removed the early bringup zero-entry `mach_eventlink_subsystem` stub from `osfmk/arm/port_stubs.c`.
  - Fixed 32-bit `!__LP64__` 4-byte struct alignment holes across `bsd/kern/sys_eventlink.c` (`mach_eventlink_signal = 496`, `mach_eventlink_wait_until = 497`, `mach_eventlink_signal_wait_until = 498`), `bsd/kern/kern_sig.c` (`terminate_with_payload = 520`), and `bsd/kern/kern_exit.c` (`abort_with_payload = 521`, `os_fault_with_payload = 529`), ensuring `OS_REASON_FLAG_NO_CRASH_REPORT (0x1)` is accurately unpacked on 9-word 32-bit `[sp + 28]` spillover syscalls.
  - Expanded `mockfs` from `71` pages (`290,816 B`) to `77` pages (`315,392 B`, `/bin/sysinfo` slot `237,568 B`).
- **Userland Subsystem Closure (`--evjet` & `/tmp/evlink_jet438`, `0 blx`)**:
  - **Part A (Real-Time `mach_eventlink` `IKOT_EVENTLINK`)**: Created bidirectional `IKOT_EVENTLINK` pair via MIG `716200` (`MELC_OPTION_NO_COPYIN`), transferred remote port + `"bplist00"` CoW OOL request `0x4382` across processes, associated supervisor and child threads via MIG `716202`, executed 4 rounds of direct kernel thread-handoff ping-pong over `/rtel438` shared memory via `SYS_mach_eventlink_wait_until (497)`, 9-word `SYS_mach_eventlink_signal_wait_until (498)`, and `SYS_mach_eventlink_signal (496)` (plus `MELSW_OPTION_NO_WAIT` `KERN_OPERATION_TIMED_OUT = 49` check), and serialized `mach_eventlink_disassociate` (`716203`) + `mach_eventlink_destroy` (`716201`) ahead of `no_senders` port deallocation.
  - **Part B (`RunningBoard` / `Jetsam` `memorystatus`)**: Verified `SYS_memorystatus_get_level (453)`, configured `/tmp/evlink_jet438` via `SYS_memorystatus_control (440)` (`SET_PROCESS_IS_MANAGED = 16`, `GET_PROCESS_IS_MANAGED = 17`, `SET_PRIORITY_PROPERTIES = 2` `JETSAM_PRIORITY_FOREGROUND = 100` `kMemorystatusAssertion = 0x40`, `SET_MEMLIMIT_PROPERTIES = 7` `64/32 MB`), verified `GET_MEMLIMIT_PROPERTIES (8)` and `GET_PRIORITY_LIST (1)` (both per-PID and `pid = 0` system-wide table scan), and verified live `os_proc_available_memory` via `SYS_memorystatus_available_memory (534)`, plus 4-core GCD burst, `dlclose()` compaction (`4 -> 3`), and ST7789 `/dev/fb0` royal-violet band `196..220` (`0x781f`).
  - **Part C (`os_reason` / `kcdata` Structured Exit Telemetry)**: Terminated dedicated child via 9-word `SYS_terminate_with_payload (520)` (`OS_REASON_RUNNINGBOARD = 15`, `code = 0x000004384380cafeULL`, `16 B` binary payload `"RBD8"`, `"rbd_jetsam_438"`, `OS_REASON_FLAG_NO_CRASH_REPORT = 0x1`), synchronized zombie transition via `EVFILT_PROC` `NOTE_EXIT`, queried `PROC_PIDEXITREASONBASICINFO (25)` and `PROC_PIDEXITREASONINFO (24)`, parsed the kernel `kcdata` container (`0x53A20900..0xF19158ED`) verifying `EXIT_REASON_USER_DESC (0x1002)` and `EXIT_REASON_USER_PAYLOAD (0x1003)`, and reaped `SIGKILL (9)`.
- **3/3 Consecutive Cold-Boot Verification on `dacbce4` (Non-Persistent `fastboot boot` ONLY)**:
  - Run 1: `29.4s` auto-return, `wpos=0x9ffa total=0x19021` -> `B438_RUN1_VERIFIED_OK!`
  - Run 2: `32.4s` auto-return, `wpos=0x9e4e total=0x18ee7` -> `B438_RUN2_VERIFIED_OK!`
  - Run 3: `29.4s` auto-return, `wpos=0x9cf9 total=0x18dcb` -> `B438_RUN3_VERIFIED_OK!` (`EXIT:00000072` -> `CON:EVENTLINK_JETSAM_KCDATA_OK!` -> `EXIT:000000b2` -> `CON:EVLINK_JETSAM_OSREASON_OK!` -> `EXIT:0000002c`).
