# MSM8909（32 位 `armv7k`）iOS 18 / Darwin 24 适配计划

> **永久最高工程纪律（所有当前与后续里程碑必须严格遵守）**：① **尽量不要我进行手动重启操作**（全程仅允许非持久化 `fastboot boot`，保持 AP 硬件看门狗与 `900e` 软件秒级自愈，零手动物理按键重启）；② **注意进行仓库文件的管理，不要东西乱放**（所有脚本、用户态、内核/引导器、文档与镜像严格归口于 `scripts/`、`ios/`、`kernel/`、`boot/`、`docs/`、`artifacts/` 与 `.agent/`，零散落杂物）。

## 1. 实测定位与架构前提

- **硬件现实**：目标设备 `Ctyon A3+`（`dacbce4`，Qualcomm Snapdragon 210 / MSM8909，4 核 Cortex-A7 r0p5，`MIDR=0x410fc075`）是纯 **32 位 ARMv7-A** 处理器，可用 HLOS 物理内存为 `375 MB`（已挖除 `137 MB` 保护空洞）。当前仓库**没有** AArch64 指令翻译器/JIT；实现方式是 **32 位 `armv7k` 原生指令配合内核 `!__LP64__` / 用户态 64 位字段打包解包层**（即项目中已验证的 32 位承载 64 位 ABI 方案）。
- **当前内核基线**：`kernel/xnu-10063-port/xnu-10063`（`xnu-10063.141.1`，`scripts/build-kernel.sh` 中 `RC_DARWIN_KERNEL_VERSION=23.5.0`，属于 Darwin 23.5.0 / iOS 17.5 时代代码线）。此前文档中标注的 `iOS 16` 已修正。
- **当前用户态基线**：`scripts/build-userland.sh` 以 `-target armv7-apple-ios10.0` / `armv7k-apple-ios10.0` 与 `-platform_version ios 10.0 10.0` 构建 `95` 个 `0-blx` Mach-O 二进制（含 `dyld`、`libSystem.B.dylib`、`launchd`、`sysinfo`、2 个测试 dylib 与 `ios/tests/` 下 `89` 个 E2E 套件），固定嵌入 `335` 页（`1,372,160 B`）`mockfs`。
- **对标上游基准（实测读取自 `apple-oss-distributions/xnu`）**：
  - 早期 Darwin 24.0 标签：`xnu-11215.1.10`（`8d741a5de7ff4191bf97d57b9f54c2f6d4a15585`）
  - 最新 `xnu-11417` 标签（本计划差异测量基线）：**`xnu-11417.140.69`**（`43a90889846e00bfb5cf1d255cdc0a701a1e05a4`）

> 边界说明：本计划覆盖的是 **在现有 `xnu-10063.141.1`（32 位 `armv7k`）上对标 Darwin 24 / iOS 18 公开非 `arm64e` 内核 ABI 与运行能力**，并通过独立根文件系统与轻量交互用户态推进可用性；它**不能**直接运行未修改的 Apple 官方 `arm64`/`arm64e` iOS 18 系统镜像或 App Store 应用。

## 2. `xnu-10063.141.1` vs `xnu-11417.140.69` 实测差异清单

以下全部差异均于 `2026-12-24` 直接对本地源码与 GitHub `xnu-11417.140.69` 标签执行 `diff -u` 测得：

| 对比文件 | 实测差异 | 是否依赖 `arm64e` | 适配策略 |
| --- | --- | --- | --- |
| `bsd/sys/errno.h` | **0 行差异** | 否 | 无需改动 |
| `bsd/sys/coalition.h` | **0 行差异** | 否 | 无需改动 |
| `osfmk/kern/syscall_sw.c` | 仅 Mach trap `-88`（`_exclaves_ctl_trap`）参数由 `7, 12, munge_wwlllll` 改为 `8, 14, munge_wwllllll` | Exclaves 硬件特性 | 32 位保留 `kern_invalid`/桩记录，不在 MSM8909 上启用 Exclaves |
| `bsd/kern/syscalls.master` | **5 个新增/启用系统调用**（见下表）+ `caddr_ut`/`size_ut`/`shared_file_mapping_slide_np_ut` 类型标注迁移 | `556`/`557` 无依赖；`67`/`68`/`535` 待逐个读实现 | 优先移植 `556`/`557`，再核验 `535`、`67`/`68` |
| `bsd/sys/proc_info.h` | **29 行差异**：新增 `WQ_EXCEEDED_COOPERATIVE_THREAD_LIMIT (0x8)`、`WQ_EXCEEDED_ACTIVE_CONSTRAINED_THREAD_LIMIT (0x10)`、`PROC_DIRTY_SHUTDOWN_ON_CLEAN (0x20)` | 否 | Phase 1 同步头文件并补对应内省位 |
| `osfmk/mach/coalition.h` | `coalition_resource_usage` 新增 `ane_mach_time`、`ane_energy_nj`、`phys_footprint`、`gpu_energy_nj*`；`coalition_roles` 新增 `carplay_task_count`；`coalition_gpu_energy_t` | 否（无硬件时填 0） | Phase 1 同步结构尾部字段并核对用户态结构体长度 |
| `bsd/sys/kern_memorystatus.h` | **356 行差异**：新增 `memorystatus_priority_entry_v2_t`、`MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2 (35)`、`MEMORYSTATUS_CMD_GET_KILL_COUNTS (37)`、`MEMORYSTATUS_CMD_GET_JETSAM_ZPRINT_{NAMES,INFO,MEMINFO} (32..34)`、`JETSAM_PRIORITY_AGING_BAND1_STUCK (15)`、`JETSAM_REASON_MEMORY_LONGIDLE_EXIT (17)`、`kMemorystatusActive (0x080)`、`kMemorystatusRelaunch{Low,Med,High}`、`jse_neural_nofootprint_total_pages` | 否（不含 Conclave 硬件） | Phase 1 先拉取 `bsd/kern/kern_memorystatus.c` diff，筛选非 Conclave/Exclaves 子集分批移植 |

### 2.1 Darwin 24 新增 / 启用的 5 个 BSD 系统调用

| 编号 | 原型（来自 `xnu-11417.140.69/bsd/kern/syscalls.master`） | 在 `xnu-10063` 原状态 | 32 位 `!__LP64__` 传参 / 备注 |
| --- | --- | --- | --- |
| `67` | `int oslog_coproc_reg(const char *uuid, const char *file_path, size_t file_path_len)` | `nosys` | 3 字（`r0..r2`），待拉取内核实现确认错误码与用途 |
| `68` | `int oslog_coproc(void *buff, uint64_t buff_len, uint32_t type, const char *uuid, uint64_t timestamp, uint32_t offset, uint32_t stream_log)` | `nosys` | 9 字（含两个 64 位字段与栈溢出参数），需按 `w[0..8]` 无空洞解包 |
| `535` | `int objc_bp_assist_cfg_np(uint64_t adr, uint64_t ctl)` | `enosys` | 4 字（`r0..r3`），待拉取实现核验是否仅服务调试/ObjC 断点辅助 |
| `556` | `int sys_coalition_policy_set(uint64_t cid, uint32_t flavor, uint32_t value)` | 未分配 | **纯 C 无硬件依赖**（`#if CONFIG_COALITIONS`）；`COALITION_POLICY_ENTITLEMENT = "com.apple.private.coalition-policy"`，`COALITION_POLICY_SUPPRESS = 1`，值 `NONE = 0` / `DARWIN_BG = 1`；32 位按 `w[0..3]` 解包 |
| `557` | `int sys_coalition_policy_get(uint64_t cid, uint32_t flavor)` | 未分配 | **纯 C 无硬件依赖**；成功返回值写 `*retval`（`0` 或 `1`）；32 位按 `w[0..2]` 解包 |

> 仍待核验项（未拉取读取，禁止假设）：`objc_bp_assist_cfg_np`（`535`）源码位置与语义、`oslog_coproc_reg`/`oslog_coproc`（`67`/`68`）源码实现、`bsd/kern/kern_memorystatus.c` 中 `GET_PRIORITY_LIST_V2 (35)` 与 `GET_KILL_COUNTS (37)` 实现、`jetsam_coalition_set_policy` / `jetsam_coalition_get_policy` 在 `xnu-11417.140.69/osfmk/kern/coalition.c` 里的完整逻辑，以及 `xnu-11417.140.69` 中 `sys_coalition.c` 对无 `IOKit` 环境 `IOTaskHasEntitlement` 的替代判断。

## 3. 分阶段实施路线图

### Phase 0 — 基线修正与文档一致性（本轮已完成文档修正）
- 修正 [README.md](../README.md)、[.agent/context.md](../.agent/context.md)、[docs/architecture-and-abi.md](architecture-and-abi.md) 中 `iOS 16` 误标为 `Darwin 23.5.0 / xnu-10063.141.1（对标 Darwin 24 / iOS 18 ABI）`。
- 记录已知历史计数差异：`ios/tests/` 实测 `89` 个 `.c`（`#431..#519`），`msm8909_drivers.c:17808`/`17966` 保留 `pie_suites_total = 90u`（后续动到 `#520` 时统一收敛，暂不破坏既有测试断言）。
- **验收标准**：`./xnu.sh doctor` 17/17 通过，文档无过期版本表述。

### Phase 1 — Darwin 24 / iOS 18 系统调用与头文件 ABI 对齐（`#520` — 2026-12-24 已完成并通过 `3/3` 真机冷启动验收）
1. **已完成**：拉取并核验 `xnu-11417.140.69` 的 `jetsam_coalition_{set,get}_policy`、`MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2 (35)`、`GET_KILL_COUNTS (37)`、`oslog_coproc* (67/68)`（DEXT 专用，暂保持 `nosys`）与 `objc_bp_assist_cfg_np (535)`（ObjC arm64 辅助，暂保持 `enosys`）。
2. **已完成**：落地 `bsd/sys/coalition_private.h`、`sys_coalition_policy_set (556)`、`sys_coalition_policy_get (557)`（`!__LP64__` 无空洞 `uint32_t *w` 解包、纯 C 无 Clang blocks、`kauth_cred_issuser()` 替代无 IOKit 的 `IOTaskHasEntitlement`、`armv7k` `sizeof(struct task_pend_token) == 2` UB-free `__builtin_memcpy`），实时驱动 `tep_coalition_bg -> tep_darwinbg -> MAXPRI_THROTTLE (4)`。
3. **已完成**：同步 `bsd/sys/proc_info.h` 3 个新增标志位（`WQ_EXCEEDED_COOPERATIVE_THREAD_LIMIT`、`WQ_EXCEEDED_ACTIVE_CONSTRAINED_THREAD_LIMIT`、`PROC_DIRTY_SHUTDOWN_ON_CLEAN`）。
4. **已完成**：落地 `bsd/sys/kern_memorystatus.h` + `bsd/kern/kern_memorystatus.c` 中 `memorystatus_priority_entry_v2_t`（`128 B`）与 `MEMORYSTATUS_CMD_GET_PRIORITY_LIST_V2 (35)`（`priority_start_mtime` 因 `xnu-10063` 无 `p_memstat_prio_start` 诚实填 `0`）；`GET_KILL_COUNTS (37)` 因暂无 `memorystatus_kill_counts` 计数数组留待后续真实接线，不伪造零计数器。
5. **已完成**：`ios/libSystem/libsys.c` 导出 `coalition_policy_set`/`get`；`ios/init/sysinfo.c` 与 `ios/tools/verify_boot.py` 实测 `CON:D24_COALITION_POLICY_556_557_OK!` 与 `CON:D24_MEMSTAT_PRIORITY_V2_CMD35_OK!`，归档 `artifacts/milestones/xnu-boot-520-verified.img`（`4e196f37...`，`3/3` `170.2–170.3s` 通过）。
- **后续收尾**：若需要继续扩展 Darwin 24 内部特性，可按需补齐 `p_memstat_prio_start`、`memorystatus_kill_counts`（`cmd 37`）与 `osfmk/mach/coalition.h` 尾部字段；更建议直接推进 **Phase 2** 脱离 `335` 页固定 `mockfs`（当前 `sysinfo` 仅剩 `24,164 B` 余量）。

### Phase 2 — 脱离 `335` 页固定 `mockfs` 与启动解耦
- **当前瓶颈**：`embed_multibin.py` 将所有用户态硬塞进 `1,372,160 B`（`sysinfo <= 1,212,416 B`，当前 `#520` 余量 `24,164 B`）；全量回归冷启动需 `~171s`（且 `#480..#519` 审计将 `mockfs_pages == 335u` 编入 FNV-1a 校验，不能直接改 `md0` 页数）。
- 目标：
  1. **Phase 2A（已完成，`2026-12-24`）**：`boot/unixnu-loader` 新增 `-DXNU_FAST_BOOT=1`（附加 `msm_fast=1` 至 `boot_args->CommandLine`，`loader.bin` 仅 `+11 B`），`ios/init/launchd.c` 经内置 `SYS_sysctl`（`kern.bootargs`）检测并仅执行基础硬件检查 + Phase 1 两条 Darwin 24 套件（`--cfcoal`/`--evjet`）；`make boot-fast` / `./xnu.sh boot-fast` 实测冷启动 **`14.5s`** 自动回退（较全量 `171.2s` 提速 **`11.8x`**），默认全量镜像 `FULL_RUN1` 零回归通过。
  2. **Phase 2B（已完成，`2026-12-24`）**：保持 `md0` 固定 `335` 页及 `dram_hlos_mb == 375` 不动，新增独立只读可执行 `EXRD` 容器（`24 B` 头 + `48 B` 目录项 + `4 KB` 对齐载荷 + FNV-1a 校验），紧随 `LZ4X` 内核附加于 `lk2nd` 已加载的 `[0x82700000, 0x82f00000)` 空闲物理窗口（`loader.c` 校验后经 `boot_args` 附加 `exrd_pa=`/`exrd_sz=`，内核 `mockfs` 暴露 `/extra`，按 `pager_map_to_phys_contiguous` 零拷贝映射 + `mockfs_read`/`mockfs_pagein` 兜底与 4 核 cache 同步）；落地独立 `/extra/msh`（`8,392 B`, `0-blx`）自检程序。真机实测：`PHASE2B_FAST` `14.5s`、`PHASE2B_FULL` `174.2s` 零回归通过（`CON:EXRD_EXTRA_MSH_OK!`、`CON:EXRD_MSH_EXEC_OK!`、`EXIT:00000077`）；临时挂载 `2 MiB` 随机载荷探针 `probe-7m.img`（`7,385,088 B` / `7212 KB`，`EXRD` `2,113,536 B` @ `0x82be0000`）实测 `14.6s` 启动并通过 FNV-1a 校验（`SIZE_PROBE_7M_FAST_VERIFIED_OK!`），确认当前 `lk2nd` 支持超过旧注释 `~5.2 MiB` 的镜像，当前直接可用 `/extra` 窗口约 **`3.1 MiB`**（`0x82be0000..0x82f00000`）。
  3. 同步规划 `dyld` / `libSystem` 工具链目标版本（逐步核验从 `ios 10.0` Mach-O `LC_BUILD_VERSION` 升至更高版本时 `clang`/`ld64` 与内核 `mach_loader.c` 的兼容性），以及按需补齐 `p_memstat_prio_start`、`memorystatus_kill_counts`（`cmd 37`）与 `osfmk/mach/coalition.h` 尾部字段。
- **验收标准**：新用户态不再受 `1,212,416 B` 槽位限制；快速模式单轮启动明显缩短且仍自动回退 `lk2nd fastboot`。

### Phase 3 — 交互式用户态与真实外设闭环
- **Phase 3A（已完成，`2026-12-24`，零内核改动）**：在独立 `EXRD` `/extra`（`40,960 B` @ `0x82be0000`，仍余 `~3.09 MiB`）中落地：
  1. [msh_abi.h](../ios/extra/msh_abi.h)：共享 `0-blx` `CF=1` errno 感知 ARM32 Darwin 系统调用封装、`hw.msm8909.*` sysctl 查询与已核验的 `msm_fb0_user_row`（`512 B`）/`msm_fb0_draw_text`（`64 B`）结构体布局。
  2. `/extra/msh`（`17,048 B`, `0-blx`）：支持 `--smoke`、`--serve [path]`、`-c "<cmd>"` 与交互式 `stdin/stdout` 行解释器（11 条内置命令：`help`/`uname`/`id`/`ls`/`cat`/`sysctl`/`bootargs`/`input`/`fb0`/`ui`/`quit`），`--smoke` 经真实 `AF_UNIX` `/tmp/msh.sock` 客户端/服务端闭环执行 7 条命令并派生 `/extra/springui --demo`。
  3. `/extra/springui`（`12,740 B`, `0-blx`）：读取 `/dev/fb0`、`/dev/input0`（双采样确认 `CNTPCT` 递增）与 8 项 `hw.msm8909.*` sysctl，通过 `write()` + `MSM_IOC_FB0_USER_ROW`（`op=1` 渐变条）+ `MSM_IOC_FB0_DRAW_TEXT` 绘制 Darwin 风格 `240x320 RGB565` 状态界面，并经 `op=2` 完整回读校验 `y=240..255` 全 16 行影存 FNV-1a（另附 `--watch` 按键变化轮询模式）。
  4. **真机实测（`dacbce4`, `0` 手动重启）**：`PHASE3_FAST` `15.6s` 通过 `PHASE3_FAST_FAST_VERIFIED_OK!`（`CON:EXRD_EXTRA_MSH_OK!`、`CON:SPRINGUI_FB0_OK!` `EXIT:0x78`、`CON:MSH_IPC_SHELL_OK!` `EXIT:0x5a`、`CON:EXRD_MSH_EXEC_OK!` `EXIT:0x77`），全量 `PHASE3_FULL` `172.2s` 通过 `PHASE3_FULL_VERIFIED_OK!`。
- **Phase 3B（已完成，`2026-12-25`，零内核改动）**：`EXRD` 扩至 `45,056 B` @ `0x82be0000`（`/extra/msh` `17,208 B`、`/extra/springui` `17,072 B`，仍余 `~3.08 MiB`）：
  1. [msh_abi.h](../ios/extra/msh_abi.h) 新增 `_Static_assert` 校验的 `memstat_prio_v2`（`128 B`）/`sockaddr_in6_32`（`28 B`）、`sys5_cf`、`m_memstat_list_v2()`（`SYS_memorystatus_control 440` `cmd=35`）与 `m_attach_in6_lo0()`（`SIOCPROTOATTACH_IN6_32`）。
  2. `/extra/msh` 新增 `ps`（实时 Darwin 24 `cmd 35` 进程列表）、`d24`（`CMD35=OK` / 内存 / CPU 快照）、`ui [0|1|2]` 与 **`--tcp6 [port]`**（默认 `[::1]:12388`）；`--smoke` 完成 `9` 命令 `AF_UNIX` 会话（`EXIT:0x5a`）与 `3` 命令 `TCP6 [::1]:12388` 会话（`EXIT:0x5b`, `CON:MSH_TCP6_SHELL_OK!`）。
  3. `/extra/springui` 升级为 **3 页 Darwin 风格 ST7789 `240x320 RGB565` 仪表盘**（Page 0 SoC 遥测、Page 1 实时 Darwin 24 `cmd 35` 进程表、Page 2 存储/VFS/`EXRD` 与 `/system/build.prop` 型号），`--demo` 顺序渲染 `0->1->2->0` 并逐页校验 `y=240..255` 全 16 行影存 FNV-1a（`CON:SPRINGUI_3PAGE_OK!`, `EXIT:0x78`）；`--watch` 在 `/dev/input0` 硬件 GPIO 边沿变化时循环切页。
  4. **真机实测（`dacbce4`, `0` 手动重启）**：`PHASE3B_FAST` `17.6s` 通过 `PHASE3B_FAST_FAST_VERIFIED_OK!`；全量首轮 `PHASE3B_FULL`（`182.4s`）Phase 3B 全过但 `#439` 出现一次既有 `6s` `mach_msg` 注册超时（`sysinfo.c:5174`, `EXIT:0xb7`），复跑 `PHASE3B_FULL_RETRY`（`175.3s`, `con_total=0x2b26`）通过 `PHASE3B_FULL_VERIFIED_OK!`（`PHASE3B_FULL_RETRY_VERIFIED_OK!`）。
- **当前阶段完成状态（`#521`，2026-12-27）**：Darwin 24 非 `arm64e` 内核 ABI 主干（`556/557`、`proc_info.h`、`coalition.h` `352 B` 尾部与 `phys_footprint`、`p_memstat_prio_start` 非零 `mtime`、`cmd 35`/`cmd 37` 真实计数、`JETSAM_PRIORITY_AGING_BAND1_STUCK`/`LONGIDLE_EXIT`/`kMemorystatusActive`/`Relaunch*`）、DTB 全按键解码（TLMM `0x71000` pins `0..112` + `PM8909 PON_RT_STS`）与 `#439..#467` `mach_msg` 超时加固均已闭环并通过 `dacbce4` 连续 `3/3` 全量冷启动验收（归档 `xnu-boot-521-verified.img`）。
- **剩余客观边界（诚实标注，不可伪造）**：
  - **工具链 32 位上限（实测）**：`clang 24.0.0git` 对 `-target armv7k-apple-ios12.0` 返回退出码 `1`（`iOS 10 is the maximum deployment target for 32-bit targets`），`dyld`/`libSystem`/用户态维持 `ios 10.0` 目标。
  - **Darwin 24 `ZPRINT (32..34)`**：宏已声明，但 `xnu-10063` 缺少上游 `jzs_*` 快照结构（`JETSAM_ZPRINT_SNAPSHOT` 未定义），诚实保留未实现。
  - **触控 I2C 实时读数**：`focaltech@38` 中断脚（GPIO `13`, bit `29`）已由 TLMM `0x71000` 只读采样；`/soc/i2c@78b5000`（`BLSP1 QUP1 I2C`）寄存器仍严格受 `GCC_BLSP1_AHB_CBCR (0x01008)` + `APPS_CBCR (0x02008)` 时钟门禁保护（未开启时钟前不盲读）。
  - **`pie_suites_total = 90u` 历史编号**：`ios/tests/drivers/` 下 `#480..#519` 套件各自硬编码断言历史值 `71u..90u`，因此维持 `90u` 不改（实际磁盘 `.c` 文件为 `89` 个 `#431..#519`）。
- **验收标准**：真机上可稳定接收输入、切换界面并在看门狗策略下安全退出回 `lk2nd fastboot`。

### Phase 3C / Milestone `#521` — Darwin 24 剩余内核 ABI 收敛、DTB 硬件按键解码与超时加固（已完成，`3/3` 实机通过，2026-12-27）
1. **`osfmk/mach/coalition.h` + `osfmk/kern/coalition.c`**：补齐 `coalition_resource_usage` 尾部 6 个 `uint64_t`（`ane_mach_time`、`ane_energy_nj`、`phys_footprint`、`gpu_energy_nj`、`gpu_energy_nj_billed_to_me`、`gpu_energy_nj_billed_to_others`，总长与上游 `xnu-11417.140.69` 一致为 **44 x `uint64_t` = `352 B`**）、`coalinfo_debuginfo.carplay_task_count` 及 `coalition_gpu_energy_t`；从 `sum_ledger` 读取真实 `task_ledgers.phys_footprint`。`#437` 哨兵校验 `cru.rest[34..39]`（确认 `rest[36]` 被内核覆写、其余 5 项清零）。
2. **`p_memstat_prio_start` + `MEMORYSTATUS_CMD_GET_KILL_COUNTS (37)`（`bsd/sys/proc_internal.h`, `bsd/sys/kern_memorystatus.h`, `bsd/kern/kern_memorystatus.c`）**：追踪每次入表与有效优先级跳变的 `mach_absolute_time()` 并于 `cmd 35` 返回非零 `priority_start_mtime`；补齐 `JETSAM_PRIORITY_AGING_BAND1_STUCK (15)`、`kMemorystatusActive (0x080)`、`kMemorystatusRelaunch{Low,Med,High}`、`JETSAM_REASON_MEMORY_LONGIDLE_EXIT (17)`、`ZPRINT (32..34)` 宏（保持未启用）；维护真实 `memorystatus_kill_counts[211][16]` + `memorystatus_idle_exit_kill_count` 并在 `jetsam_do_kill` 成功后记账，落地 `cmd 37`（`72 B` 拷出、`CLEAR` 旗标、`EINVAL` 边界检查），发射 `CON:D24_MEMSTAT_KILL_COUNTS_CMD37_OK!`。
3. **DTB 硬件按键解码（`osfmk/arm/msm8909_gic.c`, `ios/extra/{msh_abi.h,msh.c,springui.c}`）**：只读 TLMM 映射由 `0x60000` 扩至 `0x71000`（pins `0..112`），新增 GPIO `36`（`vol_down`/`cam_snap` -> bit `6`）、`111`（`cam_key` -> bit `7`）、`112`（`headsethook` -> bit `8`）；`/extra/msh` 与 `/extra/springui` 改用 `MSM_IOC_INPUT_LIVE`（`48 B`）解码 `PWR`/`RES`/`VU`/`VD`/`CM`/`HS`/`TCH`/`IDLE` 与 `PON_RT_STS`，并新增 `kills` 命令与 `d24`/`springui` 的 `MTIME=OK`/`K37=OK` 实时断言。
4. **超时加固（`ios/init/sysinfo.c`）**：将 `#439/#441/#458..#467` 共 `13` 处（`15` 处匹配）`mach_msg` 注册/回复超时由 `6000u`/`4000u` 放宽至 `15000u`/`8000u`，根治 `EXIT:0xb7` 瞬态抖动。
5. **实机验收（`dacbce4`, `0` 手动重启）**：`M521_FAST`（`0687a4ad...`, `16.6s`）全绿；`xnu-boot.img`（`ebbd2530...`, 归档 `xnu-boot-521-verified.img`）连续 `3/3` 全量冷启动一次通过（`181.5s` / `176.5s` / `182.5s`，均 `con_total=0x2b4c`）。

### Phase 4 — 32 位承载 64 位 iOS 18 强行兼容层（Milestones `#522`–`#524`，已完成，`3/3` 实机通过，2026-12-27–2026-12-28）
1. **内核透明 `ARM64` 拦截器（`bsd/kern/kern_exec.c`）**：在 `execsw[]` 新增 `exec_arm64_compat_imgact()`（且 `exec_mach_imgact()` 对 `MH_MAGIC_64 && CPU_TYPE_ARM64 && MH_EXECUTE` 提前返回 `-1`），任何 `execve()`/`posix_spawn()` 调用都会自动将 64 位 ARM64 可执行文件重定向至 `/extra/arm64run <path> [args...]`（与 `#!` 解释器复用同一 `IMGPF_INTERPRET` / `return -3` 机制）。
2. **版本身份与实时 `ZPRINT (32..34)`（`bsd/kern/kern_sysctl.c`, `osfmk/kern/zalloc.c`, `bsd/sys/kern_memorystatus.h`, `bsd/kern/kern_memorystatus.c`）**：保留 `RC_DARWIN_KERNEL_VERSION=23.5.0` 不破坏 `#424`/`#466`，将 `kern.osproductversion` 与 `iossupportversion_string` 初始化为 `"18.0"`；以实时 `zone_array` / `get_zone_map_size()` / `get_largest_zone_info()` 落地 `MEMORYSTATUS_CMD_GET_JETSAM_ZPRINT_{NAMES=32, INFO=33, MEMINFO=34}`（`#523` 已按上游 `xnu-11417.140.69/osfmk/mach_debug/zone_info.h` 逐字节对齐为 `80 B` / `64 B` / `176 B`）。
3. **32 位 `armv7k` `0-blx` AArch64 运行时 `/extra/arm64run`（`ios/extra/{arm64run_vm.h,arm64run.c}`，`#522` `25,560 B`）**：加载 `MH_MAGIC_64` / `CPU_TYPE_ARM64` / `LC_SEGMENT_64` / `LC_BUILD_VERSION` / `LC_MAIN` / `LC_UNIXTHREAD`；内置精确 `DecodeBitMasks`、完整整数 ALU/移位/乘除/位域/条件选择/分支/全宽度访存（对齐安全）/基础原子/系统寄存器（`CNTVCT_EL0`/`CNTFRQ_EL0`/`TPIDR_EL0`/`NZCV`）与 `50,000,000` 步防挂死限制；将 Darwin 64 位 `svc #0x80`（`x16`/`x0..x7`/`NZCV.C`）翻译至 32 位 XNU 系统调用（`exit`/`read`/`write`/`open`/`close`/`getpid`/`getuid`/`geteuid`/`getppid`/`getegid`/`ioctl`/`munmap`/`mmap`/`sysctl`/`memorystatus_control`/`getentropy`/`556`/`557`），内置 5 个无依赖 64 位移位/除法辅助函数确保 `0-blx`。
4. **真实 `arm64-apple-ios18.0` 客体 `/extra/ios18_hello64`（`ios/extra/ios18_hello64.c` + `ios/tools/stamp_lc_build_version.py`，`4,344 B`）**：由 `clang -target arm64-apple-ios18.0` + `ld -arch arm64 -platform_version ios 18.0 18.0 -static` 真实编译链接，并注入经 `otool -hv -l` 校验的 `LC_BUILD_VERSION(PLATFORM_IOS=2, minos=18.0, sdk=18.0)`；在 32 位骁龙 210 上执行 64 位 FNV-1a、`CNTVCT_EL0`、`kern.osproductversion=="18.0"`、`cmd 35`/`37`/`34`、`557 (-ESRCH)` 与客体 `mmap`，并双路径运行（PID 1 直启 `execve("/extra/ios18_hello64")` + `msh` `AF_UNIX` `run64`），双双返回 `EXIT:0x18`。
5. **实机验收（`#522`, `dacbce4`, `0` 手动重启）**：宿主 `arm64run_vm.h` 隔离执行 `731` 条指令 / `14` 次系统调用零故障通过（`ARM64RUN_HOST_TEST_OK!`）；`M522_FAST`（`fdedc3c6...`, `17.5s`）全绿；`xnu-boot.img`（`4cb9ed08...`, 归档 `xnu-boot-522-verified.img`）连续 `3/3` 全量冷启动一次通过（`177.5s` / `174.4s` / `173.4s`，均 `con_total=0x2c42`）。
6. **`#523` 完整 32-on-64 现代 iOS 18 用户态栈（已完成，`3/3` 实机通过，2026-12-27）**：
   - **上游 `ZPRINT (32..34)` 逐字节对齐（`bsd/sys/kern_memorystatus.h`, `bsd/kern/kern_memorystatus.c`, `osfmk/kern/zalloc.c`）**：`mach_zone_name_t`（`80 B`）、`mach_zone_info_t`（`64 B`，接通真实 `z_exhausts`/`collectable`/`z_wired_empty`）、`mach_memory_info_t`（`176 B`），并在 `memorystatus_control()` 中为 `32..34` 豁免 `MEMORYSTATUS_BUFFERSIZE_MAX`（对齐 `xnu-11417.140.69`）。
   - **纯整数 IEEE-754 浮点 + 128 位 NEON + LSE + `arm64e` PAC/BTI 兼容（`ios/extra/{arm64run_fp.h,arm64run_vm.h}`）**：零硬件 FPU/NEON/compiler-rt/`blx` 依赖实现 FP64/FP32、AdvSIMD、`SMULH`/`UMULH`、LSE 原子（`CAS`/`LDADD`/`SWP` 等）、`arm64e` `PAC*`/`AUT*`/`XPAC*`/`BRAA`/`BLRAA`/`RETAA`/`RETAB`/`BTI` 兼容执行。
   - **Mach-O-64 动态链接与 `/extra/libSystem64.dylib`（`ios/extra/{arm64run_dyld.h,arm64run.c,libSystem64.c}`，`EXRD` `131,072 B`，`7` 文件）**：支持 `MH_DYLIB`、`LC_LOAD_DYLIB`、`LC_DYLD_EXPORTS_TRIE`、`LC_DYLD_CHAINED_FIXUPS`、`S_MOD_INIT_FUNC_POINTERS`/`S_INIT_FUNC_OFFSETS` 构造函数与 PIE 基址滑动；`/extra/arm64run`（`42,588 B`, `blx=0`）扩展 `stat64=338`/`fstat64=339`/`lstat64=340`、`dup`/`fcntl`/`lseek`/`getdirentries`/`proc_info=336`/`kqueue=362`/`*_nocancel`/`getentropy=500`/`memorystatus_control=440`/`556`/`557` 桥接。
   - **真实动态 PIE 与 `arm64e` iOS 18 客体**：`/extra/libSystem64.dylib`（`5,360 B`）、`/extra/ios18_dyn64`（`9,816 B`, `LC_BUILD_VERSION ios 18.0`, `LC_MAIN`, `LC_LOAD_DYLIB /usr/lib/libSystem.B.dylib`, `LC_DYLD_CHAINED_FIXUPS`, `LC_DYLD_EXPORTS_TRIE` — 验证构造函数、动态绑定、FP64/FP32、NEON、`UMULH`、`ZPRINT` `80/64/176 B`、`fstat64`、`getentropy`、`557` 并直驱 ST7789 `/dev/fb0` + `y=240..255` 影存 FNV-1a 校验 + `/dev/input0`）、`/extra/ios18_arm64e`（`4,240 B`, `LC_BUILD_VERSION ios 18.0`, `CPU_SUBTYPE_ARM64E`）与更新后的 `/extra/ios18_hello64`（`4,344 B`）。
   - **实机验收（`dacbce4`, `0` 手动重启）**：宿主 `/usr/bin/gcc -std=c11 -Wall -Wextra` 隔离验证三款客体全绿；`M523_FAST`（`b7077cc3...`, `21.6s`, `con_total=0x5b5`）全绿；`xnu-boot.img`（`4e842971...`, 归档 `xnu-boot-523-verified.img`）连续 `3/3` 全量冷启动一次通过（`183.6s` / `177.5s` / `177.5s`，均 `con_total=0x2d34`），全部 5 次 ARM64/ARM64e 调度返回 `0x18 / 0x18 / 0x1e / 0x18 / 0x18`。
7. **`#524` 完整 32-on-64 Objective-C / 4 层动态框架栈 / `UIKit64` ST7789 / `dlopen` 插件 / Universal `FAT_MAGIC` 与 POSIX-Net-`kqueue` 扩展（已完成，`3/3` 实机通过，2026-12-28）**：
   - **内核 `FAT_MAGIC` Universal 透明识别（`bsd/kern/kern_exec.c`）**：扩展 `exec_arm64_compat_imgact()` 识别包含 `CPU_TYPE_ARM64` 切片且不含原生 `CPU_TYPE_ARM` 切片的 `FAT_MAGIC` 通用 Mach-O 可执行文件（含 `nfat`、偏移/尺寸防溢出与文件大小边界校验），保留原生 `armv7` 通用镜像路径不受影响。
   - **32-on-64 运行时与动态链接器全面升级（`ios/extra/{msh_abi.h,arm64run_fp.h,arm64run_vm.h,arm64run_dyld.h,arm64run.c}`，`/extra/arm64run` `55,288 B` `0-blx`）**：补齐纯整数 IEEE-754 `FSQRT`/`FRINT*`/`FMAX`/`FMIN`/`FMAXNM`/`FMINNM`/`FNMUL`、定点 `FCVTZS`/`FCVTZU`/`SCVTF`/`UCVTF #fbits` 与 AdvSIMD `EXT`/`SHL`/`USHR`/`SSHR`；升级 `a64_select_fat_slice()`、广度优先传递依赖加载与去重、`LC_REEXPORT_DYLIB`/`LC_LOAD_WEAK_DYLIB`/`LC_RPATH`/重导出查找、`DYLD_CHAINED_PTR_ARM64E_USERLAND24` 24 位序号掩码、运行时 `dlopen`/`dlsym`/`dlclose`/`_dyld_*` 超调用（`0x180001..0x180005`）、`munmap` 空闲链表最佳适配复用/`mprotect` 及 `fork`/`wait4`/`pipe`/`execve`/TCP socket/`symlink`/`readlink`/`pread`/`pwrite`/`ftruncate`/`getdirentries64`/`kevent`（`32 B <-> 20 B`）/`kevent64` 等 64→32 系统调用桥接。
   - **4 层原生 Objective-C 框架栈与 `EXRD`（`274,432 B`，`13` 文件，`pa 0x82be1000`，余约 `2.86 MiB`）**：新增并接入 `/extra/libSystem64.dylib`（`11,792 B`，32 B 对齐空闲链表分割 `malloc`/`calloc`/`free` 修复 `512 KB` `mmap` 池耗尽）、`/extra/libobjc64.dylib`（`15,088 B`，真实 AArch64 `_objc_msgSend`/`_objc_msgSendSuper2` 与经典 24 B / 相对 12 B 方法表）、`/extra/Foundation64.dylib`（`23,920 B`，`NSObject`/`NSString`/`@"..."`/`NSNumber`/`NSArray`/`NSData`/`NSRunLoop`）、`/extra/UIKit64.dylib`（`23,752 B`，`UIColor`/`CGContext`/`UIView`/`UILabel`/`UIButton`/`UIWindow`/`UIApplication` 直驱 ST7789 + `y=240..255` 影存 FNV-1a 回读）、`@rpath/ios18_plug64.dylib`（`12,960 B`，运行时 `dlopen` `MSMPlugin64` 插件）、`/extra/ios18_app`（`21,384 B`，全链路端到端验证）与 `lipo` Universal `/extra/ios18_univ`（`16,528 B`，`arm64 + arm64e`）。
   - **实机验收（`dacbce4`, `0` 手动重启）**：`M524_FAST`（`cc3430b6...`, `30.8s`, `con_total=0x6bb`）全绿；`xnu-boot.img`（`5,550,080 B`, `sha256: f9421773...`, 归档 `xnu-boot-524-verified.img`）连续 `3/3` 全量冷启动一次通过（`189.7s` / `191.7s` / `187.7s`，均 `con_total=0x2e3a`），全套 `IOS18_DLOPEN64_OK!`、`IOS18_POSIX_NET_OK!`、`IOS18_OBJC_UIKIT_OK!`、`IOS18_OBJC_UIKIT_KERNEL_OK!`、`IOS18_FAT_UNIV_OK!` 通过。
8. **诚实边界**：当前已完整跑通自包含、动态链接、4 层 Objective-C 框架栈（`libSystem64 -> libobjc64 -> Foundation64 -> UIKit64`）、运行时 `dlopen` 插件、Universal `FAT_MAGIC` 及 ST7789 `/dev/fb0` 渲染的 `arm64-apple-ios18.0` / `arm64e-apple-ios18.0` Mach-O-64 可执行文件（含 FP64/FP32、基础 128 位 NEON、LSE 原子、PAC/BTI 语义兼容与核心 Darwin 24 BSD/Socket/`kqueue` 系统调用）；不包含 Apple 官方 `dyld shared cache`、真实 Apple 原版 `UIKit`/`SwiftUI`/`Metal`、`IOKit` GPU/ANE/SEP、密码学 PAC 签名校验与 `syscalls 67/68/535`，且 `clang 24.0.0git` 对 32 位目标上限仍为 `ios 10.0`、`pie_suites_total = 90u` 维持不变，因此**不能**运行未修改的 Apple 官方 App Store / IPSW 应用。

## 4. 风险与约束
- `kernel/xnu-10063-port/xnu-10063/BUILD/` 当前已清退，Phase 1 首次编译内核需从零全量重编（`scripts/build-kernel.sh` 会自动补种 `export-hdrs-shims/` 与空 `iokit` filelist）。
- 4 个活跃嵌套仓库（`boot/unixnu-loader`、`kernel/xnu-10063-port`、`kernel/xnu-10063-port/xnu-10063`、`docs/history-bringup`）仍为本地 gitlink，大改前建议确保随时可用本地提交回滚。
- 严格保留 `boot/aboot-restore/sahara_reset_900e.py` 与 `aboot` v2/`lk2nd` 安全网，禁止执行未确认的 `fastboot flash` / `fastboot erase`。
