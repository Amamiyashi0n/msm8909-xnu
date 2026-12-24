# MSM8909 / Ctyon A3+ XNU-10063.141.1 代理协作规范与文档总索引

## 1. 永久最高工程纪律（所有当前与后续里程碑必须严格遵守）
1. **尽量不要我进行手动重启操作（永久零手动物理重启红线）**：
   - 全程**仅允许**使用非持久化内存引导 `./xnu.sh boot`（底层执行 `fastboot -s dacbcea/dacbce4 boot artifacts/latest/xnu-boot.img`），未经用户明确指令严禁执行 `fastboot flash` 或 `fastboot erase`。
   - 保持 AP 硬件看门狗激活与内核退出路径 `PEHaltRestartInternal` 畅通，确保单轮冷启动自动复位回到 `lk2nd fastboot`（早期精简套件约 25–38 秒，`#519` 全量 89 套件实测约 170 秒）。
   - 遇到主机侧 USB 端点占用时，通过 `usb.util.dispose_resources(dev)` / `dev.reset()` 在软件层秒级自愈；若因长时闲置触发 PM8909 `05c6:f006` 预充状态，`./xnu.sh boot`（`scripts/device-boot.sh`）会自动延长宽限等待并在约 45–50 秒补电后零人工操作重枚举回 `fastboot`；若异常落入 `05c6:900e` Sahara 模式，立即执行 `./xnu.sh rescue-900e` 在 1 秒内远程软复位回 `fastboot`，严禁引入需人工长按电源键的死锁或挂死修改。
   - **后续每次推进与更新 `.agent/` 文档时，必须在所有核心文档中持续保留并落实 `尽量不要我进行手动重启操作` 准则**（由 `./xnu.sh doctor` 自动强制校验）。
2. **仓库文件规范化管理（注意进行仓库文件的管理，不要东西乱放）**：
   - **顶层根目录（`/home/amamiya/Dev-ws/repos/msm-xnu`）**：仅保留统一入口 `xnu.sh`、`Makefile`、`README.md`、`.gitignore` 及既定一级子目录（`.agent/`、`docs/`、`scripts/`、`ios/`、`kernel/`、`boot/`、`artifacts/`）；**严禁**在根目录散落任何临时源码、脚本、日志、`.img`/`.bin`/`.o`/`.macho`、`*.bak` 或 `.agent-tmp`。
   - **`scripts/`**：唯一构建、预检、非持久化引导、回读校验、软复位与产物管理脚本目录（构建过程统一使用自动销毁的 `mktemp -d /tmp/msm-xnu-stage.XXXXXX`，零缓存残留）。
   - **`ios/`**：唯一 Darwin/iOS 用户态源码树，严格按职责分置于 `dyld/`、`libSystem/`、`frameworks/`、`init/`、`tests/{runtime,security,net,ipc_vm,skywalk,drivers}/`、`tools/`。
   - **`kernel/` & `boot/`**：内核移植树 `kernel/xnu-10063-port/`、引导器与救砖源码 `boot/{unixnu-loader,aboot-restore}/`（原 `refs/` 参考子仓已于 2026-12-24 清退，清单与导出 patch 见 `docs/retired-refs.md`）。
   - **`artifacts/`**：唯一构建与救援二进制归口目录——最新镜像固定覆盖 `artifacts/latest/xnu-boot.img`（含 `.sha256`），已通过 3/3 冷启动验证的里程碑镜像归档于 `artifacts/milestones/`（保留最近 5 个大镜像并永久维护全量 `SHA256SUMS`），救砖与内存转储统一归口于 `artifacts/rescue/`。
   - **`docs/` & `.agent/`**：技术文档与历史归口于 `docs/`（`architecture-and-abi.md`、`progress.md`、`aboot-fastboot-restore.md`、`history-bringup/`）；代理协作规范与全局上下文保留于 `.agent/`（`README.md`、`context.md`）。

## 2. 标准自治推进闭环流程
1. 修改或新增模块前运行 `./xnu.sh doctor && ./xnu.sh status`，确保设备在线、17/17 检查全绿、零临时文件泄漏。
2. 构建使用 `./xnu.sh build`，强制通过全部用户态与新增内核目标文件 `0 blx` 检查及 `mach.release.msm8909` `0 mod 8` 对齐门禁。
3. 每个大里程碑必须完成 **连续 3/3 轮独立非持久化冷启动**（`./xnu.sh boot` 与 `./xnu.sh verify` 分步验证）。
4. 验收通过后执行 `./xnu.sh archive <ID> --prune` 归档裁剪，同步更新 `.agent/context.md` 与 `docs/{architecture-and-abi.md,progress.md}`，并再次运行 `./xnu.sh doctor && ./xnu.sh status` 确认仓库整洁无杂物。
