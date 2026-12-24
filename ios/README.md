# `ios/` — 32 位 `armv7k` iOS / Darwin 用户态

- `dyld/`：动态链接器 `dyld.c`（`/usr/lib/dyld`，`MH_DYLINKER`，`0 blx`，零重定位启动）。
- `libSystem/`：最小化 `libSystem.B.dylib`（`libsys.c`，覆盖 443 项 BSD 系统调用与 60 项 Mach 陷阱）。
- `frameworks/`：内嵌动态库源码与镜像头（`libui431.c`、`libplug433.c`、`libxnu430.c`、`libxnu430_inc.h`）。
- `init/`：静态 PID 1 `launchd.c` 与主测控套件 `sysinfo.c`。
- `extra/`：脱离 `335` 页固定 `mockfs` 的独立 `EXRD` 只读可执行用户态（`msh_abi.h`、交互式 `AF_UNIX` shell `/extra/msh`、ST7789 `240x320 RGB565` 状态 UI `/extra/springui`，打包阶段编译于临时 stage 目录并附着于 `[0x82700000, 0x82f00000)`）。
- `tests/`：按子系统域划分的 **89 个 `0-blx` PIE 端到端测试套件**（`#431..#519`）：
  - `runtime/`（8）：`dyld`、`posix_spawn`、XPC、GCD、CFRunLoop、`kdebug`、`eventlink`
  - `security/`（8）：NECP 防火墙、代码签名、MACF/Sandbox、Persona、PF/BPF、`pflog`、IPsec、`pktap`
  - `net/`（9）：路由、ICMP/ICMPv6、VLAN、GIF、`raw6`、TCP、`netagent`、`utun`
  - `ipc_vm/`（15）：PSYNCH、VFS、VM/swap、SysV IPC、VFP/NEON、异常、信号量、时钟、VM32
  - `skywalk/`（4）：零拷贝、多路复用、FlowSwitch、双栈（`#471..#474`）
  - `drivers/`（45）：MSM8909/PM8909 全片上驱动、ST7789 HUD 与 38 页零拷贝 SHM（`#475..#519`）
- `tools/`：宿主机压缩打包与验证工具（`gen_inc.py`、`embed_multibin.py`、`verify_boot.py`）。

快速重建：`make ios`（等价 `./xnu.sh build --userland-only`）。
