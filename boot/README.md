# `boot/` — 引导加载器与救砖工具

- `unixnu-loader/`（独立嵌套 Git 仓，gitlink）：MSM8909 / Ctyon A3+ ARMv7 内核引导器 `loader.bin`（LZ4X 解压与缓存控制）、探针代码与 Android `boot.img` 打包脚本（`build_xnu_loader.sh`、`build_xnu_image.py`）。
- `aboot-restore/`：原厂 `aboot.bin` ELF32 Fastboot 命令修复补丁源码（`aboot_fb_restore.c`、`aboot_fb_restore.ld`）以及 `05c6:900e` Sahara 秒级软复位脚本（`sahara_reset_900e.py`，由 `./xnu.sh rescue-900e` 调用）。

详细原厂 `aboot` 修复与 `05c6:f006` 预充机制记录见 [`../docs/aboot-fastboot-restore.md`](../docs/aboot-fastboot-restore.md)。
