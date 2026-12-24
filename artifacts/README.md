# `artifacts/` — 构建产物、里程碑归档与救砖备份

本目录下的 `.img`、`.bin` 与 `ramdump-*/` 均被顶层 `.gitignore` 忽略，仅跟踪 `milestones/SHA256SUMS`。

- `latest/`：当前唯一活跃的非持久化启动镜像 `xnu-boot.img` 及其 `.sha256`（由 `./xnu.sh build` / `make pack` 覆盖更新）。
- `milestones/`：已验证里程碑镜像（2026-12-24 已清退 `#515..#518`，当前保留 `#519`；后续 `./xnu.sh prune-milestones` 默认最多保留 `MAX_MILESTONE_IMGS=5` 个）与全量历史 `SHA256SUMS`（`#425..#519`）。
- `rescue/`：应急 `lk2nd-force-fastboot.img`、补丁版 `aboot-patched-{final.bin,test.img}` 与 `bcb-boot-recovery.img`（重复的 `stock-boot-31.5m.img` 与一次性 `ramdump-20261202/` 已于 2026-12-24 清退；完整原厂 9008 全分区归档位于 `/home/amamiya/Dev-ws/backups/ctyon-a3plus/msm8909-ctyon-a3plus-k802-edl9008-full-backup-20261105.tar.zst`，外置活跃副本为 `msm8909-ctyon-a3plus-k802-stock-boot.bin`）。
