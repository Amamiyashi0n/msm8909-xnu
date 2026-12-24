# `docs/` — 架构手册、里程碑日志与历史归档

- [`architecture-and-abi.md`](architecture-and-abi.md)：XNU-10063 内核修改地图、32 位 `armv7k` Mach/BSD/MIG ABI 速查与硬性架构不变量。
- [`progress.md`](progress.md)：从早期基础带起到 `#519` 的实机冷启动验证日志与硬件读回证据。
- [`aboot-fastboot-restore.md`](aboot-fastboot-restore.md)：原厂 `aboot.bin` Fastboot 命令修复详情及 SBL1 `05c6:f006` 机制分析（对应源码位于 [`../boot/aboot-restore/`](../boot/aboot-restore/)）。
- `history-bringup/`（独立嵌套 Git 仓，gitlink）：早期底层带起记录归档（`NEXT-SESSION.md`、`PROGRESS.md`、`rcd2.txt`）。

代理协作规范与全局环境总览见 [`../.agent/README.md`](../.agent/README.md) 与 [`../.agent/context.md`](../.agent/context.md)；构建与真机操作手册见 [`../scripts/README.md`](../scripts/README.md)。
