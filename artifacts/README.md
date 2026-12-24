# `artifacts/` — 构建产物、里程碑归档与救砖备份

本目录下的 `.img`、`.bin` 与 `ramdump-*/` 均被顶层 `.gitignore` 忽略，仅跟踪 `milestones/SHA256SUMS`。

- `latest/`：当前唯一活跃的非持久化启动镜像 `xnu-boot.img` 及其 `.sha256`（由 `./xnu.sh build` / `make pack` 覆盖更新）。
- `milestones/`：已验证里程碑镜像（`./xnu.sh prune-milestones` 默认滚动保留最新 5 个，如 `#515..#519`）与全量历史 `SHA256SUMS`（`#425..#519`）。
- `rescue/`：应急 `lk2nd`、补丁版 `aboot`、原厂 `stock-boot-31.5m.img` 以及 Sahara `900e` 内存转储 `ramdump-*/`。
