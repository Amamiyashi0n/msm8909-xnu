# MSM8909 (Snapdragon 210 / Ctyon A3+) iOS / XNU-10063.141.1 Adaptation

Unified workspace for adapting Apple `xnu-10063.141.1` (Darwin 23.5.0 / iOS 16, 32-bit `armv7k`) and a minimal Darwin/iOS userspace to Qualcomm **MSM8909 / Snapdragon 210** (`Ctyon A3+`, 4x Cortex-A7 r0p5, `MIDR=0x410fc075`, PM8909, 1 GB DRAM, ST7789 `240x320` SPI LCD).

## Project Structure
```text
.
├── Makefile                     # Unified Make entrypoint (make doctor/build/ios/kernel/boot/verify)
├── xnu.sh                       # Zero-cache-leak CLI dispatcher delegating to scripts/
├── .gitignore / .gitmodules     # Ignore rules + 7 upstream public-URL submodule declarations
├── kernel/                      # See kernel/README.md
│   └── xnu-10063-port/          # Patched XNU-10063 tree (xnu-10063/) + 43 EXPORT_HDRS shims (export-hdrs-shims/)
├── boot/                        # See boot/README.md
│   ├── unixnu-loader/           # ARMv7 loader.bin, LZ4X decompressor & Android boot image packager
│   └── aboot-restore/           # Stock aboot ELF32 fastboot patch source & Sahara 900e soft-reset script
├── ios/                         # 32-bit armv7k iOS/Darwin userspace runtime & tests (see ios/README.md)
│   ├── dyld/                    # Dynamic linker (/usr/lib/dyld)
│   ├── libSystem/               # Minimal libSystem.B.dylib (443 BSD syscalls, 60 Mach traps)
│   ├── frameworks/              # Embedded runtime dylibs (libui431, libplug433, libxnu430)
│   ├── init/                    # Static PID 1 launchd & sysinfo harness
│   ├── tests/                   # 89 0-blx PIE E2E suites grouped by subsystem domain:
│   │   ├── runtime/             # #431..#438 dyld, posix_spawn, XPC, GCD, CFRunLoop, kdebug, eventlink (8)
│   │   ├── security/            # NECP FW, CS, MACF/Sandbox, Persona, PF/BPF, pflog, IPsec, pktap (8)
│   │   ├── net/                 # Route, ICMP/ICMPv6, VLAN, GIF, raw6, TCP, netagent, utun (9)
│   │   ├── ipc_vm/              # PSYNCH, VFS, VM/swap, SysV IPC, VFP/NEON, exc, sem, clocks, VM32 (15)
│   │   ├── skywalk/             # #471..#474 zero-copy, mux, flowswitch, dual-stack (4)
│   │   └── drivers/             # #475..#519 MSM8909/PM8909 drivers, HUD & SHM38 suites (45)
│   └── tools/                   # gen_inc.py, embed_multibin.py, verify_boot.py
├── scripts/                     # Modular build, preflight, non-persistent boot, verify & rescue scripts
├── docs/                        # Technical handbook, logs & history archive (see docs/README.md)
│   ├── architecture-and-abi.md
│   ├── progress.md
│   ├── aboot-fastboot-restore.md
│   └── history-bringup/         # Earlier bringup archive (nested gitlink)
├── artifacts/                   # Build images, milestones & rescue dumps (see artifacts/README.md)
│   ├── latest/xnu-boot.img      # Single active non-persistent boot image (gitignored)
│   ├── milestones/              # Verified milestone images (#515..#519 retained) & SHA256SUMS
│   └── rescue/                  # Emergency lk2nd/aboot images & Sahara 900e RAM dumps
├── .agent/                      # Agent collaboration rules & global session context (README.md, context.md)
└── refs/                        # Preserved upstream & reference nested Git repos (see refs/README.md)
    ├── lk2nd/                   # Secondary fastboot bootloader source (KEEP_DISPLAY)
    ├── msm8909-nura/            # MSM8909 Linux DTS, edl/ 9008 tools, pmaports, pmbootstrap, firmware
    ├── msm8916-xnu/             # Upstream ARM64 UniXNU reference
    ├── UniXNU-msm8916-common/   # MSM8916 SoC profile reference
    ├── xnu-armv7-port/          # Earlier XNU 4570 ARMv7 port reference
    └── xnu-armv7-reference/     # Apple upstream xnu-3789.70.16 source reference
```

> Note: 7 upstream reference repos with public URLs are declared in `.gitmodules`; the 6 local-only nested repos (`kernel/xnu-10063-port`, nested `kernel/xnu-10063-port/xnu-10063`, `boot/unixnu-loader`, `docs/history-bringup`, `refs/UniXNU-msm8916-common`, `refs/xnu-armv7-port`) remain local gitlinks without fabricated URLs.

## Quick Start
```bash
make doctor      # Preflight check: toolchain, device, policy, caches & nested git hygiene
make status      # Check device, latest image hash, cache sizes & /tmp hygiene
make build       # Full build (ios -> mockfs -> kernel -> artifacts/latest/xnu-boot.img)
make ios         # Fast iOS/userland-only rebuild & 335-page mockfs sync (alias: make userland)
make kernel      # Kernel-only incremental build (0 mod 8 enforced)
make pack        # Repackage loader.bin + kernel -> artifacts/latest/xnu-boot.img
make boot        # Non-persistent fastboot boot & auto-return wait (~170s on #519)
make verify      # Read physical DRAM console mirror & assert #412..#519 markers
make cycle3      # Full build + 3x consecutive cold-boot verification
make clean       # Sweep stray caches (make deep-clean also wipes XNU BUILD/)
make rescue-900e # 1-second Sahara 05c6:900e soft-reset back to fastboot
```
For detailed repetitive build & ops recipes, see [`scripts/README.md`](scripts/README.md).
