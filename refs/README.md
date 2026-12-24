# `refs/` — 参考源码与上游嵌套仓库

本目录统一归口所有参考与上游 Git 仓库（`160000` gitlink）。其中 7 个已有公开上游 URL 的仓库已写入顶层 `.gitmodules`；其余 2 个仅本地参考仓未写入 `.gitmodules`。

| 路径 | 体积 | 说明与状态 |
| --- | --- | --- |
| `msm8909-nura/` | `2.5G` | 含 4 个上游子仓：`linux-msm8909/`（本地分支 `codex/ctyon-a3plus` 添加 Ctyon A3+ DTS）、`edl/`（9008 刷写/转储）、`pmaports/`、`pmbootstrap/`，另有 `firmware/` 与 `tools/` |
| `xnu-armv7-port/` | `111M` | 早期 XNU 4570 ARMv7 移植参考仓（无远端，仅本地） |
| `xnu-armv7-reference/` | `69M` | Apple 上游 `xnu-3789.70.16` 只读参考源码 |
| `msm8916-xnu/` | `41M` | 上游 ARM64 UniXNU 参考仓（注意：外部 `xnu-env.sh` 仍引用其 `TargetConditionals.h`） |
| `lk2nd/` | `39M` | 二级 fastboot 引导器源码（本地超前 1 个提交：`KEEP_DISPLAY`） |
| `UniXNU-msm8916-common/` | `192K` | 早期 MSM8916 SoC 配置参考（无远端，仅本地） |
