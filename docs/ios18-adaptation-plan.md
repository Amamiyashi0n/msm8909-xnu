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
- **下一步候选**：补齐 Darwin 24 剩余内核项（`p_memstat_prio_start` + `MEMORYSTATUS_CMD_GET_KILL_COUNTS = 37` + `osfmk/mach/coalition.h` 尾部字段），或收敛 `sysinfo.c:5174` `#439` 注册超时余量与 `pie_suites_total`（`89` vs `90u`）历史偏差。
- **验收标准**：真机上可稳定接收输入、切换界面并在看门狗策略下安全退出回 `lk2nd fastboot`。

### Phase 4 — 32 位承载 64 位兼容层边界评估（按需）
- 维持并补齐 `libSystem` / 内核中 `!__LP64__` 64 位字段对齐与回归校验（`uint64_t` 参数、`kevent64`、`ulock_wait2`、`work_interval_ctl`、`coalition_policy_*`）。
- 仅在用户明确要求并接受性能与内存成本时，再单独评估用户态小型 AArch64 指令解释/转换实验（必须明确标注：`375 MB` HLOS DRAM、`IOKit`/Metal/`dyld shared cache` 缺失意味着无法承载完整官方 iOS 18 用户态）。

## 4. 风险与约束
- `kernel/xnu-10063-port/xnu-10063/BUILD/` 当前已清退，Phase 1 首次编译内核需从零全量重编（`scripts/build-kernel.sh` 会自动补种 `export-hdrs-shims/` 与空 `iokit` filelist）。
- 4 个活跃嵌套仓库（`boot/unixnu-loader`、`kernel/xnu-10063-port`、`kernel/xnu-10063-port/xnu-10063`、`docs/history-bringup`）仍为本地 gitlink，大改前建议确保随时可用本地提交回滚。
- 严格保留 `boot/aboot-restore/sahara_reset_900e.py` 与 `aboot` v2/`lk2nd` 安全网，禁止执行未确认的 `fastboot flash` / `fastboot erase`。
