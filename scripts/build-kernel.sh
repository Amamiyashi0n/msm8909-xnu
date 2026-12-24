#!/usr/bin/env bash
# Build XNU-10063 kernel (RELEASE_ARM_MSM8909) with 0 mod 8 binary size enforcement.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

init_stage
load_toolchain

echo "[3/4] Building XNU-10063 kernel (RELEASE_ARM_MSM8909, jobs=${JOBS}, 0 mod 8 enforced)..."
(
  cd "${XNU_SRC}"
  export SRCROOT="$PWD" OBJROOT="$PWD/BUILD/obj" SYMROOT="$PWD/BUILD/sym" DSTROOT="$PWD/BUILD/dst"
  export RC_DARWIN_KERNEL_VERSION=23.5.0 HOST_FLEX=/usr/bin/flex HOST_BISON=/usr/bin/bison HOST_GM4=/usr/bin/m4

  # Seed historic hand-placed EXPORT_HDRS shims dropped when BUILD/ was untracked in f0b76569.
  if [ -d "${XNU_SRC}/../export-hdrs-shims" ]; then
    mkdir -p "${OBJROOT}/EXPORT_HDRS"
    cp -rn "${XNU_SRC}/../export-hdrs-shims/." "${OBJROOT}/EXPORT_HDRS/"
  fi
  # Empty iokit filelists (no IOKit C++ runtime objects linked on bare-metal MSM8909).
  mkdir -p "${OBJROOT}/RELEASE_ARM_MSM8909/iokit/RELEASE"
  touch "${OBJROOT}/RELEASE_ARM_MSM8909/iokit/RELEASE/iokit.filelist" \
        "${OBJROOT}/RELEASE_ARM_MSM8909/iokit/RELEASE/iokit.libfilelist"

  run_kmake() {
    local logfile="$1"
    if ! make -j"${JOBS}" MAKEJOBS="-j${JOBS}" PLATFORM=iPhoneOS \
      "TARGET_CONFIGS=RELEASE^ARM^MSM8909" MEMORY_SIZE=34359738368 SYSCTL_HW_PHYSICALCPU="${JOBS}" \
      >"${logfile}" 2>&1; then
      grep -E -C 2 "error:|warning:|Undefined" "${logfile}" | head -n 60 >&2
      exit 1
    fi
  }

  run_kmake "${STAGE_DIR}/make.log"
  SZ="$(stat -c %s "${XNU_KBIN}")"
  if [ $((SZ % 8)) -ne 0 ]; then
    echo "  Kernel size ${SZ} is not 0 mod 8 (MOD8=$((SZ % 8))); toggling pad symbol & relinking..."
    python3 -c '
for p in ["osfmk/arm/msm8909_gic.c", "osfmk/arm/port_stubs.c"]:
    t = open(p).read()
    t = t.replace("m2_watchdog_fast_reset_pad40", "m2_watchdog_fast_reset_p") if "m2_watchdog_fast_reset_pad40" in t else t.replace("m2_watchdog_fast_reset_p", "m2_watchdog_fast_reset_pad40")
    open(p, "w").write(t)
'
    run_kmake "${STAGE_DIR}/make_pad.log"
    SZ="$(stat -c %s "${XNU_KBIN}")"
  fi
  test $((SZ % 8)) -eq 0
  echo "  Kernel binary: ${XNU_KBIN}"
  echo "  Kernel size  : ${SZ} bytes (MOD8=$((SZ % 8)))"
)
