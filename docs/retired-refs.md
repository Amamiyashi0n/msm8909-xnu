# 已清退的 `refs/` 参考仓库记录（2026-12-24）

原 `refs/` 目录（合计约 `2.8G`）已按用户确认全量清退，以精简工作区。外部工具链脚本 `/home/amamiya/Dev-ws/tools/toolchain-armv7k/xnu-env.sh` 已改指向同目录字节完全相同的 `TargetConditionals.h`（SHA-256 `2dbd9a6885bd6ece5195c2f67c75e29c63bd7519cbbe8b6bcc6ebd279de118b2`），不再依赖 `refs/msm8916-xnu/`。

两个包含独有本地提交的仓库在删除前已导出 patch 保存至 [`patches/`](patches/)：

- [`patches/linux-msm8909-ctyon-a3plus-dts.patch`](patches/linux-msm8909-ctyon-a3plus-dts.patch)（源自 `refs/msm8909-nura/linux-msm8909` 分支 `codex/ctyon-a3plus` 提交 `9e6b65207`：`arm: dts: qcom: add initial Ctyon A3+ MSM8909 board`，基线 tag `v6.12.1-msm8916`）
- [`patches/lk2nd-keep-display.patch`](patches/lk2nd-keep-display.patch)（源自 `refs/lk2nd` 提交 `5e8a457`：`Keep display/MDP clocks across kernel handoff (KEEP_DISPLAY)`，基线 `3e86db9`）

原厂固件镜像副本 `refs/msm8909-nura/firmware/{boot-current,recovery-current}.img` 已确认与外部主备份 `msm8909-ctyon-a3plus-k802-edl9008-full-backup-20261105.tar.zst`（原 `2026-11-05-9008/raw/{boot,recovery}.bin`）字节完全一致（SHA-256 分别为 `6ae5f1bf2556f9c332cd7123d582d0e653a7b8dfa2c353c2c88f6748e20fbe16` 与 `b8718f899f554798ea9414eed5ac32f47a90a852f721534c395ce4ad7ee67053`）。

## 已清退仓库清单与上游 URL

| 原路径 | 原体积 | 原提交 | 上游 URL / 说明 |
| --- | --- | --- | --- |
| `refs/msm8909-nura/linux-msm8909` | `1.9G` | `9e6b65207` | `https://github.com/msm8916-mainline/linux.git`（本地提交已备份为 patch） |
| `refs/msm8909-nura/edl` | `446M` | `1cda1a616` | `https://github.com/bkerler/edl.git` |
| `refs/msm8909-nura/pmaports` | `112M` | `e9d94928e` | `https://gitlab.nura.eco/postmarketOS/pmaports.git` |
| `refs/msm8909-nura/pmbootstrap` | `2.3M` | `e0dfe2cda` | `https://gitlab.nura.eco/postmarketOS/pmbootstrap.git` |
| `refs/msm8909-nura/{firmware,tools}` | `64M` | 顶层跟踪 | 与外部主备份重复的 `boot`/`recovery` 镜像与一次性备份脚本 |
| `refs/xnu-armv7-port` | `111M` | `992fcc738` | 无远端（早期 XNU 4570 ARMv7 移植仓，已按用户确认删除） |
| `refs/xnu-armv7-reference` | `69M` | `d0030a388` | `https://github.com/apple-oss-distributions/xnu.git`（`xnu-3789.70.16`） |
| `refs/msm8916-xnu` | `41M` | `8ddccb1e4` | `https://github.com/UniXNU/UniXNU.git` |
| `refs/lk2nd` | `39M` | `5e8a457c3` | `https://github.com/msm8916-mainline/lk2nd.git`（本地提交已备份为 patch） |
| `refs/UniXNU-msm8916-common` | `192K` | `6910029a7` | 无远端（早期 MSM8916 SoC 配置参考，已按用户确认删除） |
