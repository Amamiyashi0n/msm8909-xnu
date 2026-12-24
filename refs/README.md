# `refs/` — 参考源码与上游嵌套仓库

本目录统一归口所有参考与上游 Git 仓库（`160000` gitlink）。由于顶层另有 5 个仅本地子仓暂无远端地址，暂不启用 `.gitmodules`（避免 `git submodule status` 报错）；以下列出全部仓库的实测上游 URL 供后续补建 `.gitmodules` 使用。

| 路径 | 体积 | 上游 URL / 本地状态 |
| --- | --- | --- |
| `msm8909-nura/linux-msm8909` | `1.9G` | `https://github.com/msm8916-mainline/linux.git`（本地分支 `codex/ctyon-a3plus`） |
| `msm8909-nura/edl` | `446M` | `https://github.com/bkerler/edl.git` |
| `msm8909-nura/pmaports` | `112M` | `https://gitlab.nura.eco/postmarketOS/pmaports.git` |
| `msm8909-nura/pmbootstrap` | `2.3M` | `https://gitlab.nura.eco/postmarketOS/pmbootstrap.git` |
| `msm8909-nura/{firmware,tools}` | `64M` | 原厂参考镜像备份与脚本（非 Git 子仓） |
| `xnu-armv7-port/` | `111M` | 无远端（早期 XNU 4570 ARMv7 移植参考仓） |
| `xnu-armv7-reference/` | `69M` | `https://github.com/apple-oss-distributions/xnu.git`（`xnu-3789.70.16`） |
| `msm8916-xnu/` | `41M` | `https://github.com/UniXNU/UniXNU.git`（外部 `xnu-env.sh` 仍引用其 `TargetConditionals.h`） |
| `lk2nd/` | `39M` | `https://github.com/msm8916-mainline/lk2nd.git`（本地超前 1 个提交：`KEEP_DISPLAY`） |
| `UniXNU-msm8916-common/` | `192K` | 无远端（早期 MSM8916 SoC 配置参考） |
