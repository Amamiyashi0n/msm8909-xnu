# `scripts/` 目录说明与重复构造 / 日常操作指引

本目录把原本耦合在单脚本中的用户态编译、内核构建、镜像打包、真机非持久化引导、DRAM 验收、900e 软复位和缓存清理拆分为独立模块。日常操作仍优先通过顶层 `./xnu.sh` 或 `make <target>` 调用，也可以直接执行对应子脚本进行单步调试。

---

## 1. 脚本清单与职责

| 脚本 | 职责 | 对应统一命令 |
| --- | --- | --- |
| `scripts/lib/common.sh` | 公共路径、工具链加载、`STAGE_DIR` 自动销毁、`0-blx` 检查与缓存清扫 | （供各脚本 `source`） |
| `scripts/preflight.sh` | 环境与仓库健康自检（工具链、fastboot、参考镜像、`/tmp` 泄漏、全子仓库 Git 状态） | `./xnu.sh doctor` / `make doctor` |
| `scripts/build-userland.sh` | 编译 `dyld`、`libSystem.B.dylib`、`frameworks/` dylib、`ios/tests/` 下 6 个域共 89 个 PIE 应用、静态 `launchd`/`sysinfo`，逐个校验 `0-blx` 并同步 335 页 `mockfs` 至 `bsd_init.c` | `./xnu.sh build --userland-only` / `make ios` |
| `scripts/build-kernel.sh` | 编译 `XNU-10063`（`RELEASE_ARM_MSM8909`），自动补种 43 个 `EXPORT_HDRS` shim 与空 `iokit.filelist`，校验并修正内核体积 `0 mod 8` 对齐 | `./xnu.sh build --kernel-only` / `make kernel` |
| `scripts/pack-image.sh` | 编译 ARMv7 `loader.bin` 并打包 `artifacts/latest/xnu-boot.img` 与 `.sha256` | `./xnu.sh build --pack-only` / `make pack` |
| `scripts/device-boot.sh` | 非持久化 `fastboot boot` 并自动轮询等待真机回退至 `lk2nd fastboot` | `./xnu.sh boot [img]` / `make boot` |
| `scripts/device-verify.sh` | 经 `fastboot oem debug readl` 读取物理 DRAM 环形控制台镜像并断言里程碑标记 | `./xnu.sh verify [TAG]` / `make verify` |
| `scripts/device-rescue.sh` | `05c6:900e` 1 秒 USB 软复位，以及将 EDL `memory/` RAM dump 规范归档至 `artifacts/rescue/` | `./xnu.sh rescue-900e` / `./xnu.sh archive-ramdump` |
| `scripts/manage-artifacts.sh` | 工作区状态总览、里程碑镜像归档/裁剪（保留 `SHA256SUMS`）、常规/深度缓存清理 | `./xnu.sh status` / `archive` / `prune-milestones` / `clean` |

---

## 2. 常见重复场景速查（照表执行即可）

### 场景 A：新开终端 / 切回项目先做一次环境自检
```bash
make doctor
# 等价：./xnu.sh doctor
```
检查工具链、参考 `boot.bin`、在线 `fastboot` 设备、`/tmp` 泄漏计数及全部嵌套仓库 Git 状态。

### 场景 B：只改了 iOS / 用户态代码（`ios/`）
1. 只验证编译、`0-blx` 与 `mockfs` 同步（不编内核、不打包）：
   ```bash
   make ios   # 等价：make userland
   ```
2. 编译并生成可启动镜像（`embed_multibin.py` 仅在 335 页字节变化时更新 `bsd_init.c`，内核仅增量重编必要目标）：
   ```bash
   make build
   ```

### 场景 C：只改了 XNU 内核源码（`kernel/xnu-10063-port/xnu-10063/`）
```bash
make kernel && make pack
# 或直接跑全链路（用户态若无字节变化不会触发 bsd_init.c 重写）：
make build
```
> 内核链接结果若不满足 `size % 8 == 0`，`build-kernel.sh` 会自动切换 `m2_watchdog_fast_reset_pad4` 并重链一次，无需手工干预。

### 场景 D：完整项目构造（用户态 + mockfs + 内核 + loader + 引导镜像）
```bash
make build
# 等价：./xnu.sh build
```
输出固定覆盖写入 `artifacts/latest/xnu-boot.img` 与 `artifacts/latest/xnu-boot.img.sha256`，所有中间 `.o`/`.macho`/日志均在 `/tmp/msm-xnu-stage.*` 中生成并在退出时自动销毁。

### 场景 E：真机非持久化引导与 3 轮冷启动验收
```bash
# 单轮引导 + 验收（复用已有 latest 镜像）
make boot && make verify

# 完整构建 + 连续 3 轮冷启动自动验收（里程碑签收标准流程）
make cycle3
# 等价：./xnu.sh cycle 3
```

### 场景 F：里程碑镜像归档与旧镜像裁剪
```bash
./xnu.sh archive 519 --prune
```
会复制 `artifacts/latest/xnu-boot.img` 到 `artifacts/milestones/xnu-boot-519-verified.img`，更新排序后的 `SHA256SUMS`，并仅保留最近 `MAX_MILESTONE_IMGS`（默认 `5`）个 `.img` 文件（历史校验和永久保留在 `SHA256SUMS`）。

### 场景 G：真机掉入 `05c6:900e`（Sahara 内存调试模式）或处理 RAM Dump
```bash
# 1 秒软复位回 lk2nd fastboot（零手动长按电源键）
make rescue-900e

# 若在 ~/memory 产生了 Sahara RAM dump，一键规范归档并修正权限：
./xnu.sh archive-ramdump ~/memory
```

### 场景 H：清理缓存与从零重建
```bash
# 常规清理（清 /tmp 残留、__pycache__、旧 probe 输出，保留 252M 内核增量 BUILD）
make clean

# 深度清理（同时删除 xnu-10063/BUILD，下次 make build 将执行全量内核编译）
make deep-clean
```

---

## 3. 常用环境变量覆盖

| 变量 | 默认值 | 用途 |
| --- | --- | --- |
| `DEVICE_SERIAL` | `dacbce4` | 目标 `fastboot` 设备序列号 |
| `JOBS` | `14` | 内核编译并发数（`make -j${JOBS}`） |
| `MAX_MILESTONE_IMGS` | `5` | `prune-milestones` 保留的里程碑 `.img` 数量 |
| `FASTBOOT` | `/home/amamiya/Dev-ws/tools/platform-tools/fastboot` | `fastboot` 可执行路径 |
| `TOOLCHAIN_ENV` | `/home/amamiya/Dev-ws/tools/toolchain-armv7k/xnu-env.sh` | `armv7k` 工具链环境脚本 |

示例：
```bash
JOBS=8 ./xnu.sh build
MAX_MILESTONE_IMGS=8 ./xnu.sh prune-milestones
```

---

## 4. 硬性工程约束（不可违背）
1. **仅非持久化启动**：脚本只调用 `fastboot boot`，绝不执行 `fastboot flash` 或 `fastboot erase`。
2. **`0-blx` 与 `0 mod 8` 门禁**：所有用户态 Mach-O 禁止 `blx r*`，内核镜像体积必须满足 `0 mod 8`；脚本已内置强校验。
3. **零缓存泄漏**：构建过程一律在 `init_stage` 创建的临时目录内完成，`EXIT/INT/TERM` 自动清理，随时可用 `./xnu.sh status` 确认 `/tmp Leak Count : 0 files`。
