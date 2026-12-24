# `kernel/` — XNU-10063.141.1 内核移植树

- `xnu-10063-port/`（独立嵌套 Git 仓，gitlink）：
  - `xnu-10063/`（嵌套 Git 仓，gitlink）：针对 Qualcomm MSM8909 / Snapdragon 210（32 位 `armv7k`，`RELEASE_ARM_MSM8909`）修改的 Apple XNU-10063 内核源码。
  - `export-hdrs-shims/`：从历史提交 `f0b76569~1` 恢复的 43 个 `EXPORT_HDRS` 补种头文件（27 个 `DriverKit/` + 16 个 `osfmk/`），由 `scripts/build-kernel.sh` 在从零构建时自动补种至 `BUILD/obj/EXPORT_HDRS/`。
  - `PORTING.md`：早期第 5 轮移植归档快照。

日常构建请使用顶层 `make kernel` 或 `./xnu.sh build --kernel-only`（强制校验 `0 mod 8`）。架构与 ABI 细节见 [`../docs/architecture-and-abi.md`](../docs/architecture-and-abi.md)。
