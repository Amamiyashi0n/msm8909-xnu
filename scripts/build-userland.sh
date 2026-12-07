#!/usr/bin/env bash
# Build armv7k Darwin userland runtime (dyld, libSystem, dylibs, PIE apps, launchd, sysinfo)
# and synchronize the 77-page mockfs payload into xnu-10063/bsd/kern/bsd_init.c.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

sweep_stray_caches
init_stage
load_toolchain

COMMON_DYN_FLAGS=(
  -target armv7-apple-ios10.0 -marm -Oz -fno-jump-tables -ffixed-r9
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access
  -mno-implicit-float -Xclang -target-feature -Xclang -neon -Wno-inline-asm
)
COMMON_STAT_FLAGS=(
  -target armv7k-apple-ios10.0 -marm -Oz -fno-jump-tables
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access
  -mno-implicit-float -Xclang -target-feature -Xclang -neon
)

echo "[1/4] Building userland dynamic runtime (dyld, libSystem, dylibs, PIE daemons) in ephemeral stage..."
clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dyld/dyld.c" -o "${STAGE_DIR}/dyld.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylinker -dylinker_install_name /usr/lib/dyld \
  -seg1addr 0x00100000 -e __dyld_start -segalign 0x1000 \
  -o "${STAGE_DIR}/dyld.macho" "${STAGE_DIR}/dyld.o" 2>/dev/null
check_no_blx "dyld" "${STAGE_DIR}/dyld.macho"

clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/libSystem/libsys.c" -o "${STAGE_DIR}/libsys.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib \
  -install_name /usr/lib/system/libsystem_kernel.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${STAGE_DIR}/libSystem.B.dylib" "${STAGE_DIR}/libsys.o" 2>/dev/null
python3 -c '
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
old = b"/usr/lib/system/libsystem_kernel.dylib"
new = b"/usr/lib/libSystem.B.dylib" + b"\x00" * (len(old) - len(b"/usr/lib/libSystem.B.dylib"))
assert old in b, "install_name marker not found"
open(p, "wb").write(b.replace(old, new, 1))
' "${STAGE_DIR}/libSystem.B.dylib"
check_no_blx "libSystem.B.dylib" "${STAGE_DIR}/libSystem.B.dylib"

clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dylibs/libui431.c" -o "${STAGE_DIR}/libui431.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /tmp/libui431.dylib \
  -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/libui431.dylib" "${STAGE_DIR}/libui431.o" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
check_no_blx "libui431.dylib" "${STAGE_DIR}/libui431.dylib"

clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dylibs/libplug433.c" -o "${STAGE_DIR}/libplug433.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /tmp/libplug433.dylib \
  -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/libplug433.dylib" "${STAGE_DIR}/libplug433.o" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
check_no_blx "libplug433.dylib" "${STAGE_DIR}/libplug433.dylib"

PIE_APPS=(
  "dyn_app:dyn_app.c"
  "spawn_worker:spawn_worker.c"
  "xpc_srv433:xpc_srv.c"
  "gcd_xpc434:gcd_xpc.c"
  "evt_xpc435:evt_xpc.c"
  "kdbg_wi436:kdbg_wi.c"
  "cfrun_coal437:cfrun_coal.c"
  "evlink_jet438:evlink_jet.c"
)

for item in "${PIE_APPS[@]}"; do
  bin="${item%%:*}"
  src="${item#*:}"
  clang "${COMMON_DYN_FLAGS[@]}" -fPIE -c "${USERLAND_DIR}/apps/${src}" -o "${STAGE_DIR}/${bin}.o"
  ld -arch armv7 -platform_version ios 10.0 10.0 -execute -pie -no_encryption -segalign 0x1000 \
    -o "${STAGE_DIR}/${bin}" "${STAGE_DIR}/${bin}.o" "${STAGE_DIR}/libui431.dylib" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
  check_no_blx "${bin}" "${STAGE_DIR}/${bin}"
done

python3 "${USERLAND_DIR}/tools/gen_inc.py" "${STAGE_DIR}"

echo "[2/4] Building PID 1 launchd & sysinfo suite and syncing 77-page mockfs..."
clang "${COMMON_STAT_FLAGS[@]}" -c "${USERLAND_DIR}/init/launchd.c" -o "${STAGE_DIR}/launchd.o"
ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${STAGE_DIR}/launchd.macho" "${STAGE_DIR}/launchd.o" 2>/dev/null
check_no_blx "launchd" "${STAGE_DIR}/launchd.macho"

clang "${COMMON_STAT_FLAGS[@]}" -I"${STAGE_DIR}" -I"${USERLAND_DIR}/dylibs" \
  -c "${USERLAND_DIR}/init/sysinfo.c" -o "${STAGE_DIR}/sysinfo.o"
ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${STAGE_DIR}/sysinfo.macho" "${STAGE_DIR}/sysinfo.o" 2>/dev/null
check_no_blx "sysinfo" "${STAGE_DIR}/sysinfo.macho"

python3 "${USERLAND_DIR}/tools/embed_multibin.py" "${STAGE_DIR}" "${XNU_SRC}/bsd/kern/bsd_init.c"
