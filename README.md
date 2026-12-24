# MSM8909 (Ctyon A3+) XNU-10063.141.1 Port Workspace

Unified workspace for porting Apple `xnu-10063.141.1` (Darwin 23.5.0 / iOS 16, 32-bit `armv7k`) to Qualcomm MSM8909 (`Ctyon A3+`, 4x Cortex-A7, 1 GB DRAM).

## Directory Layout
- `xnu.sh` / `Makefile`: Unified zero-cache-leak CLI entrypoints delegating to modular scripts in `scripts/`.
- `scripts/`: Modular build, preflight, non-persistent boot, DRAM verification, rescue, and artifact management scripts — see [`scripts/README.md`](scripts/README.md) for the complete repetitive build & operations playbook.
- `userland/`: Canonical Darwin userland sources (`dyld/`, `libSystem/`, `dylibs/`, `apps/`, `init/`) and host build/verification tools (`tools/`).
- `xnu10063-port/xnu-10063/`: Patched XNU-10063 kernel source tree (`RELEASE_ARM_MSM8909`).
- `UniXNU-ctyon-a3plus/`: ARMv7 kernel loader (`loader.bin`) and Android boot image packager.
- `artifacts/`:
 - `latest/xnu-boot.img`: Single active non-persistent boot image (overwritten in place).
 - `milestones/`: Verified milestone images & `SHA256SUMS` manifest (supports `./xnu.sh prune-milestones`).
 - `rescue/`: Partition reference, emergency fastboot/`lk2nd`/patched `aboot` images, and Sahara 900e RAM dumps (`ramdump-*/`, gitignored).
- `.agent/`: Engineering context, architecture & 32-bit ABI reference, hardware verification logs, `05c6:900e` soft-reset scripts, and `history-bringup/` archive.

### Reference & Preserved Upstream Directories
- `msm8909-nura/`: MSM8909 Linux DTS reference (`linux-msm8909/`), `edl/` (9008 flashing/dump tool), `pmaports/`, `pmbootstrap/`, and firmware references.
- `lk2nd/`: Secondary fastboot bootloader source for MSM8909 recovery.
- `msm8916-xnu/` & `UniXNU-msm8916-common/`: Earlier upstream ARM64 UniXNU references (retained for shared headers/scripts).
- `xnu-armv7-port/` & `xnu-armv7-reference/`: Earlier Apple XNU ARMv7 (`xnu-3789` / `xnu-4570`) port & source references.

## Quick Start
```bash
make doctor     # Preflight check: toolchain, device, caches & nested git hygiene
make status     # Check device, image hash, cache sizes & /tmp hygiene
make build      # Full build (userland -> mockfs -> kernel -> artifacts/latest/xnu-boot.img)
make userland   # Fast userland-only rebuild & 335-page mockfs sync
make kernel     # Kernel-only incremental build (0 mod 8 enforced)
make pack       # Repackage loader.bin + kernel -> artifacts/latest/xnu-boot.img
make boot       # Non-persistent fastboot boot & auto-return wait
make verify     # Read physical DRAM console mirror & assert markers
make cycle3     # Full build + 3x consecutive cold-boot verification
make clean      # Sweep stray caches (make deep-clean also wipes XNU BUILD/)
make rescue-900e # 1-second Sahara 05c6:900e soft-reset back to fastboot
```
For detailed repetitive workflow guidance and troubleshooting, read [`scripts/README.md`](scripts/README.md).
