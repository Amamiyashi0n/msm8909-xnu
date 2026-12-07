# MSM8909 / Ctyon A3+ XNU-10063.141.1 移植项目全局上下文（更新至 #438，2026-12-07）

## 0. 文档导航索引（`.agent/` 目录结构）
- `context.md`（本文档）：目标硬件、核心工具链路径、安全与零手动重启红线、DRAM 与 `mockfs` 布局、里程碑全景总表及归档镜像索引。
- `architecture-and-abi.md`：XNU-10063（Darwin 23.5.0 / iOS 16，32 位 `armv7k`）内核修改模块地图、32 位 Mach/BSD ABI 沉淀、硬性架构不变量与系统调用/MIG 速查手册。
- `progress.md`：按里程碑记录的实机验证证据、硬件读回计数器与关键排障演进全集（覆盖早中期基础带起到最新 `#438`）。
- `aboot-fastboot-restore.md` 及 `aboot-restore/`：原厂 `aboot.bin` ELF32 Fastboot 命令注入详情、源码链接脚本与 `05c6:900e` Sahara 一键软复位脚本（`sahara_reset_900e.py`）。
- `history-bringup/`：早中期底层启动排障历史记录归档（原顶层 `agent/` 与零散调测记录）。
- **项目顶层统一工程目录**：`./xnu.sh` & `Makefile`（自带临时目录自动销毁与零缓存堆积治理的统一脚本入口）、`userland/`（规范化用户态源码树 `dyld/`、`libSystem/`、`dylibs/`、`apps/`、`init/`、`tools/`）以及 `artifacts/{latest,milestones,rescue}/`（统一镜像与救援文件归档）。

## 1. 目标设备与开发主机环境
- **物理真机**：Ctyon A3+（序列号 `dacbce4`），Qualcomm MSM8909（4x Cortex-A7 ARMv7-A SMP），1 GB 物理 DRAM（`0x80000000..0xbfffffff`），ST7789 `240x320 RGB565` SPI 屏幕，`secure: no`。
- **开发主机**：`192.168.30.120`（用户 `amamiya`，具备免密 `sudo`）。
- **核心工具与代码仓库路径**：
  - 工具链环境脚本：`. /home/amamiya/Dev-ws/tools/toolchain-armv7k/xnu-env.sh`
  - `fastboot` / `adb`：`/home/amamiya/Dev-ws/tools/platform-tools/`
  - EDL 9008 工具：`/home/amamiya/Dev-ws/tools/edl-venv/bin/python3 /home/amamiya/Dev-ws/repos/msm-xnu/msm8909-nura/edl/edl.py`
  - Firehose Loader：`/home/amamiya/Dev-ws/backups/ctyon-a3plus/2026-11-05-9008/firehose-msm8909.bin`
  - 原厂全量分区备份：`/home/amamiya/Dev-ws/backups/ctyon-a3plus/2026-11-05-9008/raw/`（含未修改 `aboot.bin`、`boot.bin` 等）
  - XNU-10063 内核源码树：`/home/amamiya/Dev-ws/repos/msm-xnu/xnu10063-port/xnu-10063`
  - 引导加载器与打包仓库：`/home/amamiya/Dev-ws/repos/msm-xnu/UniXNU-ctyon-a3plus`

## 2. 安全红线与永久零手动重启纪律
- **永久最高工程纪律（尽量不要我进行手动重启操作）**：所有阶段与后续里程碑严守零手动物理重启原则——保持硬件看门狗激活、内核退出经 `PEHaltRestartInternal` 在约 25–30 秒内自动回退 `lk2nd` `fastboot`、主机侧单步 USB 软复位自愈，严禁引发需人工长按电源键的挂死状态。
- **非持久化内存引导铁律**：全程仅使用 `fastboot -s dacbcea/dacbce4 boot artifacts/latest/xnu-boot.img` 在 RAM 中非持久化验证；未经用户明确指示，严禁执行 `fastboot flash` 或 `fastboot erase`，硬件外设（eMMC/TLMM/PMIC）保持严格只读（`/dev/fb0` 屏幕帧缓冲带绘制已实机验证安全）。
- **电源欠压（UVLO）注意事项**：`lk2nd` 停靠界面背光常亮且无完整充电管理，长时闲置（>70 分钟）会耗尽电池触发 PM8909 欠压关机并进入 `05c6:f006` 预充状态，补电后会自动恢复引导至 `fastboot`。
- **多重救砖与软复位安全网**：
  - `abootbak` 保持原厂未修改，原厂 `raw/aboot.bin` 与 9008 Firehose 随时兜底。
  - 若遇 `05c6:900e`（Sahara v2 崩溃内存调试模式），直接运行 `.agent/aboot-restore/sahara_reset_900e.py`（排空 `ep_in` 后发送原始 `SAHARA_RESET_REQ` `07000000 08000000`）可在 1 秒内远程软复位回 `fastboot`。
  - `fastboot oem debug readl` 仅允许传入物理 DRAM 地址（`0x80000000..0xbfffffff`），严禁传入虚拟地址（`0xcxxxxxxx`）。

## 3. 分区状态、物理内存映射与 77 页 `mockfs` 布局
- **当前 eMMC 分区状态（自 2026-12-02 固化后未改动）**：
  - `aboot`：修复版 v2（payload `2,351 B`，支持 `boot` QCDT+Appended DTB 与 `tags_addr=0x81e00000` 防踩踏、`flash:`、`erase:`、`reboot`、`reboot-bootloader`、`continue`、`oem device-info`、`oem reboot-edl`）。
  - `recovery`：`artifacts/rescue/lk2nd-force-fastboot.img`（`lk2nd-msm8909`）。
  - `boot`：`artifacts/rescue/stock-boot-31.5m.img`（与 `raw/boot.bin` 有效数据段一致）；`misc` 已清空。
- **关键物理 DRAM 地址布局**：
  - `0x80008000`：`loader.bin`（`1,526 B`）
  - `0x814a8000` / `0x814a8010`：`_m2_mirror_hdr` / `_m2_mirror_data`（`magic = 0x584e5530`，`0xF000` 字节环形控制台镜像缓冲区，跨热重启保留供 `fastboot oem debug readl` 读回）
  - `0x81e00000`：DTB / `tags_addr` 安全加载区（`151,516 B` MSM8909-PM8909 1GB MTP DTB）
  - `0x82700000`：LZSS 压缩内核载荷（`mach.release.msm8909` `6,656,016 B` -> 压缩后 `3,878,821 B`，总引导镜像 `4,036,608 B`）
  - `0x82f80730..0x82f80738`：GIC / `EXT4_PAGEIN`（`0x82f80734`）/ `FB0_WRITES`（`0x82f80738`）实机硬件诊断槽
- **最新 `#438` 77 页（`315,392 B`）内核内置 `mockfs` 布局**：
  - `/sbin/launchd`：偏移 `0`，槽位 `24 KB`（实占 `17,540 B`）
  - `/bin/sysinfo`：偏移 `24,576`，槽位 `232 KB / 237,568 B`（实占 `195,620 B`，内嵌动态测试套件 `dyn431_inc.h`）
  - `/etc/motd`：偏移 `262,144`，槽位 `4 KB`
  - `/usr/lib/dyld`：偏移 `266,240`，槽位 `24 KB`（实占 `17,572 B`，`MH_DYLINKER`，`0 blx`，`rebase_size == 0`）
  - `/usr/lib/libSystem.B.dylib`：偏移 `290,816`，槽位 `24 KB`（实占 `21,776 B`，`MH_DYLIB`，`0 blx`）

## 4. 已完成核心里程碑全景总表（更新至 #438）

### 4.1 基础内核与硬件外设阶段（#414–#424）
- **`#414`**：四核 Cortex-A7 SMP 完整带起（`processor_avail_count = 4`、GIC SGI/SPI 多核分发、PL0 四核并行调度 `SMP4_PL0=0000000f`）。
- **`#415`–`#417`**：真实 eMMC 只读 `ext4` VFS 挂载（`/system` 目录枚举、`build.prop` 读取、内联/extent 符号链接 `readlink`）、`mockfs_pagein` UPL 按需缺页 `mmap()`、SMP 安全 `/dev/fb0` ST7789 硬件帧缓冲字符设备与可写 `/tmp` 内存文件系统。
- **`#418`–`#424`**：`/dev/input0` 按键输入设备、`/dev/null` & `/dev/zero`、`/tmp` 嵌套目录树（`mkdir`/`rmdir`/`rename`）、`/dev/urandom` 内核密码学随机数、`fork`/`execve`/`wait4` 写时复制进程模型与 `lo0` IPv4/IPv6 双栈回环 TCP/UDP 套接字通信。

### 4.2 高阶 Darwin 子系统与动态运行时阶段（#425–#438，均完成连续 3/3 轮实机冷启动验证并归档镜像）
| 里程碑 | 归档镜像文件 | SHA-256 校验和 | 实机 3 轮冷启动表现 | 核心实现与验证闭环 |
|---|---|---|---|---|
| `#425` | `artifacts/milestones/xnu-boot-425-verified.img` | `6b38f4cdf084897f8da35624c9ba4f8ae10acdba691dfb33f0f0596d8bc037f2` | 3/3 通过 | 原生 `PTY`（`/dev/ptmx` + `/dev/ttys000`）+ `TCP6 [::1]:12323` `kqueue` 远程 Shell（`--ptyd`/`--sh`）+ 四核 SMP 原子锁统一 |
| `#426` | `artifacts/milestones/xnu-boot-426-verified.img` | `f6042c3c006dbd577e32478fac6541d6b2796407b2536cc4e2b728847323677f` | 3/3 通过 | `AF_UNIX` `SCM_RIGHTS` 跨进程 FD 传递 + `pipe`/`dup2` 管道流水线 + 前台 TTY `ISIG`/`TIOCSPGRP` 作业控制（`--jobd`） |
| `#427` | `artifacts/milestones/xnu-boot-427-verified.img` | `a416f63fe377ffab3250a95b8e629fd7bf0366856860e50463085425f76ecabd` | 3/3 通过 | POSIX `shm_open`/`MAP_SHARED` + 跨进程物理页 `ulock` + `sem_open` + 多用户 KAuth DAC + `EVFILT_PROC`/`SIGNAL` + 四核 SMR（`--ipcd`） |
| `#428` | `artifacts/milestones/xnu-boot-428-verified.img` | `64ebbd480dd4c44c00003d177485969039c17a6af25cf598eb16766c8f2382bf` | 3/3 通过 | `launchd` `TASK_BOOTSTRAP_PORT`（MIG `3409`/`3410`）+ 零拷贝 CoW `OOL` 消息 + Mach 信号量 + `EVFILT_MACHPORT`/`VNODE`/`TIMER`（`--machd`/`--mcli`） |
| `#429` | `artifacts/milestones/xnu-boot-429-verified.img` | `1b781130dcf27628dea621d56d06179a94ab37bfef365f73da8d4876f2092e2a` | 3/3 通过 | Mach 异常端口服务（MIG `3413`/`2401`/`3603`/`3604` 恢复 `EXC_BAD_ACCESS`）+ 跨 `execve` `IKOT_NAMED_ENTRY`（`4817`/`4811`/`4813`）+ 严格 `W^X` JIT（`--jitd`/`--jcli`） |
| `#430` | `artifacts/milestones/xnu-boot-430-verified.img` | `34c116c09b595e90ea399108249e7bc853793b705ff9cbc4f8e666021d41ea88` | 3/3 通过 | 双 ASLR `MH_DYLIB` 加载器 + Mach 主机/任务/`OOL_PORTS` 线程/`mach_vm_region` 内省（修复 `task.c` RSS）+ `[::1]:12330` PTY 终端（`--sysd`/`--dlsh`） |
| `#431` | `artifacts/milestones/xnu-boot-431-verified.img` | `b2bf7884d4bdb19b7a03cf30efc45dd9864d5f3c1c4313dae4a6325b1a91c4ba` | 3/3（`28.3s`/`~27s`/`28.3s`） | 原生 `LC_LOAD_DYLINKER` 启动 `/usr/lib/dyld` + `libSystem.B.dylib` + 多库 DAG 去重、Export-Trie、Bind/Lazy-Bind/Rebase VM、构造函数链及 ASLR `MH_PIE` `/tmp/dyn_app` |
| `#432` | `artifacts/milestones/xnu-boot-432-verified.img` | `fb39210b6336aabe04b076964c9e54a7275b9387f5d69c388d6cc7ae344ad143` | 3/3（`~24s` x3） | 原生无 `fork` `SYS_posix_spawn (244)` + 内核锚定 `176 B` `__DATA,__all_image_info` + `task_for_pid (-45)`/`TASK_DYLD_INFO (17)`/`mach_vm_read_overwrite (4808)`（`--spawnd`） |
| `#433` | `artifacts/milestones/xnu-boot-433-verified.img` | `80241ed67478ef197d0589354988d93e269695ebdb5b3bf636a5c50cb7f9c2b6` | 3/3（`25s`/`26s`/`26s`） | `libdyld` 运行时 `dlopen`/`dlsym`/`dladdr` 热加载插件 + 原生 `SYS_proc_info (336)` 内省 + 严格守卫 Mach 端口（`-24`/` -25`）+ `XPC3` 字典 RPC（`--procd`） |
| `#434` | `artifacts/milestones/xnu-boot-434-verified.img` | `d64124bda05d251cd464dbf528a2cfe4e0e41b922a7c20f34782148ea61e6682` | 3/3（`30.4s`/`29.4s`/`26.4s`） | 原生 `libdispatch` 四核内核工作队列（`366`/`367`/`368` + `PROC_PIDWORKQUEUEINFO 12`）+ 受保护 FD（`441`/`485`/`444`/`442`）+ `IKOT_FILEPORT`（`430`/`431`）`XPC4` + `dlclose()` 紧缩（`--gcdd`） |
| `#435` | `artifacts/milestones/xnu-boot-435-verified.img` | `0a7343af0062ab206f565f9369ccafe82b9734a9cc954b9e757192b74a24f155` | 3/3（`26.4s`/`25.4s`/`25.4s`） | 原生 `os_unfair_lock` 四核 `TURNSTILE_ULOCK` 优先级继承（`515`/`516`）+ `kevent64 (369)` 三路 `dispatch_source_t`（`EVFILT_USER`/`TIMER`/`MACHPORT`）+ SMR `IKOT_VOUCHER`（`-70`/`-72` + `0x800`）+ `MACH_RCV_TRAILER_AUDIT` 尾帧与 `/noti435` 共享内存通知（`--evtd`） |
| `#436` | `artifacts/milestones/xnu-boot-436-verified.img` | `bbdd94af75215bd550cd70acfff799eec5fac9c4e9e32447b3a7a732caa36408` | 3/3（`28.4s`/`32.4s`/`28.4s`） | 原生 XNU 四核 `kdebug` / `os_signpost` 内核追踪子系统（`180` + `sysctl 1.24` 合并读取）+ 实时 `work_interval_t`（`499` `IKOT_WORK_INTERVAL` 跨进程线程组加入与截止通知）+ 全四核 PL0 `CNTPCT` / `-89` / `-90` 高精度等待 + 标准 `CoreFoundation` `"bplist00"` 二进制属性列表零拷贝 CoW `OOL` RPC（`--kdbgd` / `/tmp/kdbg_wi436`） |

## 5. 统一脚本入口（`./xnu.sh` / `Makefile`）与防缓存堆积规范
- **防缓存堆积机制**：
  - `./xnu.sh build` 全程使用 `mktemp -d /tmp/msm-xnu-stage.XXXXXX` 配合 `trap EXIT INT TERM` 自动销毁全部 `.o`/`.macho`/生成头文件/编译日志，构建结束后 `/tmp` 零残留；
  - 全局启用 `PYTHONDONTWRITEBYTECODE=1` 并自动清扫 `__pycache__`；
  - `embed_multibin.py` 仅在 77 页 `mockfs` 字节内容实际变化时更新 `bsd_init.c`，避免无谓触发内核重编译；
  - 统一输出单一镜像 `artifacts/latest/xnu-boot.img`（原位覆盖），历史里程碑镜像集中存放于 `artifacts/milestones/`（支持 `./xnu.sh prune-milestones [KEEP=5]` 裁剪旧二进制同时永久保留 `SHA256SUMS` 校验记录）。
- **标准命令速查**：
  - `./xnu.sh status`（或 `make status`）：查看真机在线状态、最新镜像哈希、缓存体积与 `/tmp` 泄漏计数（应恒为 `0`）。
  - `./xnu.sh build [--userland-only]`（或 `make build`）：一键无泄漏编译用户态与内核并打包 `artifacts/latest/xnu-boot.img`。
  - `./xnu.sh boot` / `./xnu.sh verify [TAG]`：非持久化 `fastboot boot` 自动回退等待与物理 DRAM 环形镜像断言校验。
  - `./xnu.sh cycle 3`（或 `make cycle3`）：一键构建并连续执行 3 轮真机非持久化冷启动验收。
  - `./xnu.sh archive <ID> [--prune]`：归档里程碑镜像并更新 `artifacts/milestones/SHA256SUMS`。
  - `./xnu.sh clean [--deep]`（或 `make clean` / `make deep-clean`）：清理残留临时文件（`--deep` 额外释放 `xnu-10063/BUILD` 约 2.0 GB 增量对象缓存）。
  - `./xnu.sh rescue-900e`：调用 `.agent/aboot-restore/sahara_reset_900e.py` 1 秒软复位 `05c6:900e`。
