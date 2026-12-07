#!/usr/bin/env bash
# Unified Build, Non-Persistent Boot, Verification & Cache-Hygiene Entrypoint
# Target: Qualcomm MSM8909 (Ctyon A3+ dacbcea/dacbce4) — XNU-10063.141.1 (armv7k)
# Policy: Non-persistent 'fastboot boot' ONLY; zero manual resets; zero /tmp cache accumulation.
set -euo pipefail

export PYTHONDONTWRITEBYTECODE=1

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TOOLCHAIN_ENV="/home/amamiya/Dev-ws/tools/toolchain-armv7k/xnu-env.sh"
FASTBOOT="${FASTBOOT:-/home/amamiya/Dev-ws/tools/platform-tools/fastboot}"
DEVICE_SERIAL="${DEVICE_SERIAL:-dacbce4}"
STOCK_BOOT_REF="/home/amamiya/Dev-ws/backups/ctyon-a3plus/2026-11-05-9008/raw/boot.bin"

XNU_SRC="${ROOT_DIR}/xnu10063-port/xnu-10063"
XNU_KBIN="${XNU_SRC}/BUILD/obj/RELEASE_ARM_MSM8909/mach.release.msm8909"
UNIXNU_DIR="${ROOT_DIR}/UniXNU-ctyon-a3plus"
USERLAND_DIR="${ROOT_DIR}/userland"
ARTIFACTS_DIR="${ROOT_DIR}/artifacts"
LATEST_IMG="${ARTIFACTS_DIR}/latest/xnu-boot.img"
MILESTONE_DIR="${ARTIFACTS_DIR}/milestones"
MAX_MILESTONE_IMGS="${MAX_MILESTONE_IMGS:-5}"
STAGE_DIR=""
cleanup_stage() {
  if [ -n "${STAGE_DIR:-}" ]; then
    rm -rf -- "${STAGE_DIR}" 2>/dev/null || true
    STAGE_DIR=""
  fi
}
trap cleanup_stage EXIT INT TERM

sweep_stray_caches() {
 # Purge any orphaned ephemeral staging dirs >30m old & stray __pycache__ dirs
 find /tmp -maxdepth 1 -name "msm-xnu-stage.*" -mmin +30 -exec rm -rf {} + 2>/dev/null || true
 find "${ROOT_DIR}/userland" "${UNIXNU_DIR}/scripts" "${ROOT_DIR}/.agent" -name "__pycache__" -type d -exec rm -rf {} + 2>/dev/null || true
}

check_no_blx() {
 local label="$1"
 local bin="$2"
 if llvm-objdump --macho -d "${bin}" | grep -E "blx\s+r" >/dev/null; then
 echo "[ERROR] Thumb interworking 'blx r*' detected in ${label} (${bin})!" >&2
 exit 1
 fi
 echo "  [0-blx] ${label}: OK"
}

cmd_status() {
 sweep_stray_caches
 echo "=== MSM8909 XNU-10063 Workspace Status ==="
 echo -n "Fastboot Device : "
 "${FASTBOOT}" devices | tr '\n' ' '; echo ""
 if [ -f "${LATEST_IMG}" ]; then
 echo "Latest Image    : $(sha256sum "${LATEST_IMG}" | awk '{print $1}') ($(du -h "${LATEST_IMG}" | awk '{print $1}'))"
 else
 echo "Latest Image    : (not built)"
 fi
 local ms_cnt
 ms_cnt="$(find "${MILESTONE_DIR}" -maxdepth 1 -name "xnu-boot-*-verified.img" 2>/dev/null | wc -l)"
 echo "Milestone Imgs  : ${ms_cnt} archived in artifacts/milestones/ ($(du -sh "${MILESTONE_DIR}" 2>/dev/null | awk '{print $1}'))"
 echo "Rescue Imgs     : $(du -sh "${ARTIFACTS_DIR}/rescue" 2>/dev/null | awk '{print $1}') in artifacts/rescue/"
 echo "XNU BUILD Cache : $(du -sh "${XNU_SRC}/BUILD" 2>/dev/null | awk '{print $1}' || echo '0B') (incremental kernel objects)"
 local tmp_leaks
 tmp_leaks="$(find /tmp -maxdepth 1 \( -name "msm-xnu-stage.*" -o -name "xnu*log" -o -name "make_*.log" -o -name "dyld_*" -o -name "libsys_*" -o -name "sysinfo_*" -o -name "launchd_*" -o -name "xnuloader*" \) 2>/dev/null | wc -l)"
 echo "/tmp Leak Count : ${tmp_leaks} files"
}

cmd_build() {
 local mode="${1:-all}"
 sweep_stray_caches
 mkdir -p "${ARTIFACTS_DIR}/latest"

 # Ephemeral self-cleaning staging directory: NEVER leaves build clutter in /tmp or repo!

 STAGE_DIR="$(mktemp -d /tmp/msm-xnu-stage.XXXXXX)"

 # shellcheck disable=SC1090
 . "${TOOLCHAIN_ENV}"

 local COMMON_DYN_FLAGS=(-target armv7-apple-ios10.0 -marm -Oz -fno-jump-tables -ffixed-r9 -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access -mno-implicit-float -Xclang -target-feature -Xclang -neon -Wno-inline-asm)
 local COMMON_STAT_FLAGS=(-target armv7k-apple-ios10.0 -marm -Oz -fno-jump-tables -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access -mno-implicit-float -Xclang -target-feature -Xclang -neon)

 echo "[1/4] Building userland dynamic runtime (dyld, libSystem, dylibs, PIE daemons) in ephemeral stage..."
 clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dyld/dyld.c" -o "${STAGE_DIR}/dyld.o"
 ld -arch armv7 -platform_version ios 10.0 10.0 -dylinker -dylinker_install_name /usr/lib/dyld -seg1addr 0x00100000 -e __dyld_start -segalign 0x1000 -o "${STAGE_DIR}/dyld.macho" "${STAGE_DIR}/dyld.o" 2>/dev/null
 check_no_blx "dyld" "${STAGE_DIR}/dyld.macho"

 clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/libSystem/libsys.c" -o "${STAGE_DIR}/libsys.o"
 ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /usr/lib/system/libsystem_kernel.dylib -no_encryption -no_warn_inits -segalign 0x1000 -o "${STAGE_DIR}/libSystem.B.dylib" "${STAGE_DIR}/libsys.o" 2>/dev/null
 python3 -c '
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
old = b"/usr/lib/system/libsystem_kernel.dylib"
new = b"/usr/lib/libSystem.B.dylib" + b"\x00" * (len(old) - len(b"/usr/lib/libSystem.B.dylib"))
assert old in b
open(p, "wb").write(b.replace(old, new, 1))
' "${STAGE_DIR}/libSystem.B.dylib"
 check_no_blx "libSystem.B.dylib" "${STAGE_DIR}/libSystem.B.dylib"

 clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dylibs/libui431.c" -o "${STAGE_DIR}/libui431.o"
 ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /tmp/libui431.dylib -no_encryption -segalign 0x1000 -o "${STAGE_DIR}/libui431.dylib" "${STAGE_DIR}/libui431.o" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
 check_no_blx "libui431.dylib" "${STAGE_DIR}/libui431.dylib"

 clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dylibs/libplug433.c" -o "${STAGE_DIR}/libplug433.o"
 ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /tmp/libplug433.dylib -no_encryption -segalign 0x1000 -o "${STAGE_DIR}/libplug433.dylib" "${STAGE_DIR}/libplug433.o" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
 check_no_blx "libplug433.dylib" "${STAGE_DIR}/libplug433.dylib"

 for item in "dyn_app:dyn_app.c" "spawn_worker:spawn_worker.c" "xpc_srv433:xpc_srv.c" "gcd_xpc434:gcd_xpc.c" "evt_xpc435:evt_xpc.c" "kdbg_wi436:kdbg_wi.c" "cfrun_coal437:cfrun_coal.c" "evlink_jet438:evlink_jet.c"; do
 local bin="${item%%:*}"
 local src="${item#*:}"
 clang "${COMMON_DYN_FLAGS[@]}" -fPIE -c "${USERLAND_DIR}/apps/${src}" -o "${STAGE_DIR}/${bin}.o"
 ld -arch armv7 -platform_version ios 10.0 10.0 -execute -pie -no_encryption -segalign 0x1000 -o "${STAGE_DIR}/${bin}" "${STAGE_DIR}/${bin}.o" "${STAGE_DIR}/libui431.dylib" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
 check_no_blx "${bin}" "${STAGE_DIR}/${bin}"
 done

 python3 "${USERLAND_DIR}/tools/gen_inc.py" "${STAGE_DIR}"

 echo "[2/4] Building PID 1 launchd & sysinfo suite and syncing 77-page mockfs..."
 clang "${COMMON_STAT_FLAGS[@]}" -c "${USERLAND_DIR}/init/launchd.c" -o "${STAGE_DIR}/launchd.o"
 ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 -o "${STAGE_DIR}/launchd.macho" "${STAGE_DIR}/launchd.o" 2>/dev/null
 check_no_blx "launchd" "${STAGE_DIR}/launchd.macho"

 clang "${COMMON_STAT_FLAGS[@]}" -I"${STAGE_DIR}" -I"${USERLAND_DIR}/dylibs" -c "${USERLAND_DIR}/init/sysinfo.c" -o "${STAGE_DIR}/sysinfo.o"
 ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 -o "${STAGE_DIR}/sysinfo.macho" "${STAGE_DIR}/sysinfo.o" 2>/dev/null
 check_no_blx "sysinfo" "${STAGE_DIR}/sysinfo.macho"

 python3 "${USERLAND_DIR}/tools/embed_multibin.py" "${STAGE_DIR}" "${XNU_SRC}/bsd/kern/bsd_init.c"

 if [ "${mode}" = "--userland-only" ]; then
 echo "Userland-only build & mockfs sync complete."
 return 0
 fi

 echo "[3/4] Building XNU-10063 kernel (RELEASE_ARM_MSM8909, 0 mod 8 enforced)..."
 (
 cd "${XNU_SRC}"
 export SRCROOT="$PWD" OBJROOT="$PWD/BUILD/obj" SYMROOT="$PWD/BUILD/sym" DSTROOT="$PWD/BUILD/dst"
 export RC_DARWIN_KERNEL_VERSION=23.5.0 HOST_FLEX=/usr/bin/flex HOST_BISON=/usr/bin/bison HOST_GM4=/usr/bin/m4
 if ! make -j14 MAKEJOBS=-j14 PLATFORM=iPhoneOS "TARGET_CONFIGS=RELEASE^ARM^MSM8909" MEMORY_SIZE=34359738368 SYSCTL_HW_PHYSICALCPU=14 >"${STAGE_DIR}/make.log" 2>&1; then
 grep -E -C 2 "error:|warning:|Undefined" "${STAGE_DIR}/make.log" | head -n 60 >&2
 exit 1
 fi
 SZ="$(stat -c %s "${XNU_KBIN}")"
 if [ $((SZ % 8)) -ne 0 ]; then
 python3 -c '
for p in ["osfmk/arm/msm8909_gic.c", "osfmk/arm/port_stubs.c"]:
    t = open(p).read()
    t = t.replace("m2_watchdog_fast_reset_pad4", "m2_watchdog_fast_reset_p") if "m2_watchdog_fast_reset_pad4" in t else t.replace("m2_watchdog_fast_reset_p", "m2_watchdog_fast_reset_pad4")
    open(p, "w").write(t)
'
 if ! make -j14 MAKEJOBS=-j14 PLATFORM=iPhoneOS "TARGET_CONFIGS=RELEASE^ARM^MSM8909" MEMORY_SIZE=34359738368 SYSCTL_HW_PHYSICALCPU=14 >"${STAGE_DIR}/make_pad.log" 2>&1; then
 grep -E -C 2 "error:|warning:|Undefined" "${STAGE_DIR}/make_pad.log" | head -n 60 >&2
 exit 1
 fi
 SZ="$(stat -c %s "${XNU_KBIN}")"
 fi
 test $((SZ % 8)) -eq 0
 echo "  Kernel size: ${SZ} bytes (MOD8=$((SZ % 8)))"
 )

 echo "[4/4] Packaging boot image -> artifacts/latest/xnu-boot.img..."
 (
 cd "${UNIXNU_DIR}"
 sh scripts/build_xnu_loader.sh "${XNU_KBIN}" "${STAGE_DIR}/loader" >/dev/null
 python3 scripts/build_xnu_image.py \
 --loader "${STAGE_DIR}/loader/loader.bin" \
 --xnu "${XNU_KBIN}" \
 --boot-image "${STOCK_BOOT_REF}" \
 -o "${LATEST_IMG}"
 )
 (cd "${ARTIFACTS_DIR}/latest" && sha256sum xnu-boot.img > xnu-boot.img.sha256)
 cat "${ARTIFACTS_DIR}/latest/xnu-boot.img.sha256"
  cleanup_stage
}

cmd_boot() {
 local img="${1:-${LATEST_IMG}}"
 test -f "${img}" || { echo "[ERROR] Image not found: ${img}" >&2; exit 1; }
 python3 -u -c '
import subprocess, sys, time
fb, serial, img = sys.argv[1], sys.argv[2], sys.argv[3]
t0 = time.time()
r = subprocess.run([fb, "-s", serial, "boot", img], capture_output=True, text=True, timeout=20)
print("FASTBOOT_BOOT:", r.returncode, (r.stdout + r.stderr).strip())
assert r.returncode == 0
time.sleep(4.0)
deadline = time.time() + 50.0
while time.time() < deadline:
    d = subprocess.run([fb, "devices"], capture_output=True, text=True, timeout=5).stdout.strip()
    if serial in d:
        print(f"AUTO_RETURNED_FASTBOOT elapsed={time.time()-t0:.1f}s devs={d}")
        sys.exit(0)
    time.sleep(1.0)
raise SystemExit("TIMEOUT_WAITING_FOR_FASTBOOT")
' "${FASTBOOT}" "${DEVICE_SERIAL}" "${img}"
}

cmd_verify() {
 local tag="${1:-VERIFY}"
 FASTBOOT="${FASTBOOT}" DEVICE_SERIAL="${DEVICE_SERIAL}" XNU_KERNEL_BIN="${XNU_KBIN}" \
 python3 -u "${USERLAND_DIR}/tools/verify_boot.py" "${tag}"
}

cmd_cycle() {
 local runs="${1:-1}"
 cmd_build
 for ((i = 1; i <= runs; i++)); do
 echo "=== Hardware Cold Boot Cycle ${i}/${runs} ==="
 cmd_boot "${LATEST_IMG}"
 cmd_verify "CYCLE_RUN${i}"
 done
}

cmd_prune_milestones() {
 local keep="${1:-${MAX_MILESTONE_IMGS}}"
 mkdir -p "${MILESTONE_DIR}"
 mapfile -t imgs < <(ls -1v "${MILESTONE_DIR}"/xnu-boot-*-verified.img 2>/dev/null || true)
 local total="${#imgs[@]}"
 if [ "${total}" -gt "${keep}" ]; then
 local del_cnt=$((total - keep))
 for ((i = 0; i < del_cnt; i++)); do
 echo "Pruning older milestone binary (hash preserved in SHA256SUMS): ${imgs[$i]}"
 rm -f "${imgs[$i]}"
 done
 fi
}

cmd_archive() {
 local m_id="${1:-}"
 test -n "${m_id}" || { echo "Usage: ./xnu.sh archive <MILESTONE_NUM> [--prune]" >&2; exit 1; }
 test -f "${LATEST_IMG}" || { echo "[ERROR] Build image first" >&2; exit 1; }
 mkdir -p "${MILESTONE_DIR}"
 local dst="${MILESTONE_DIR}/xnu-boot-${m_id}-verified.img"
 cp -f "${LATEST_IMG}" "${dst}"
 local sum_line
 sum_line="$(cd "${MILESTONE_DIR}" && sha256sum "xnu-boot-${m_id}-verified.img")"
 touch "${MILESTONE_DIR}/SHA256SUMS"
 grep -v "xnu-boot-${m_id}-verified.img" "${MILESTONE_DIR}/SHA256SUMS" > "${MILESTONE_DIR}/SHA256SUMS.tmp" || true
 echo "${sum_line}" >> "${MILESTONE_DIR}/SHA256SUMS.tmp"
 sort -k2 "${MILESTONE_DIR}/SHA256SUMS.tmp" > "${MILESTONE_DIR}/SHA256SUMS"
 rm -f "${MILESTONE_DIR}/SHA256SUMS.tmp"
 echo "Archived: ${sum_line}"
 if [ "${2:-}" = "--prune" ]; then
 cmd_prune_milestones "${MAX_MILESTONE_IMGS}"
 fi
}

cmd_clean() {
 local deep="${1:-}"
 echo "Sweeping ephemeral /tmp XNU artifacts, __pycache__, and legacy probe outputs..."
 rm -rf /tmp/msm-xnu-stage.* /tmp/xnuloader10063 2>/dev/null || true
 find "${ROOT_DIR}" -name "__pycache__" -type d -exec rm -rf {} + 2>/dev/null || true
 rm -rf "${UNIXNU_DIR}/out/probe"* 2>/dev/null || true
 if [ "${deep}" = "--deep" ]; then
 echo "Deep-cleaning XNU kernel BUILD directory (${XNU_SRC}/BUILD)..."
 rm -rf "${XNU_SRC}/BUILD"
 fi
 echo "Clean complete."
}

cmd_rescue_900e() {
 python3 "${ROOT_DIR}/.agent/aboot-restore/sahara_reset_900e.py"
}

case "${1:-help}" in
 status) cmd_status ;;
 build) cmd_build "${2:-all}" ;;
 boot) cmd_boot "${2:-${LATEST_IMG}}" ;;
 verify) cmd_verify "${2:-VERIFY}" ;;
 cycle) cmd_cycle "${2:-1}" ;;
 archive) cmd_archive "${2:-}" "${3:-}" ;;
 prune-milestones) cmd_prune_milestones "${2:-${MAX_MILESTONE_IMGS}}" ;;
 clean) cmd_clean "${2:-}" ;;
 rescue-900e) cmd_rescue_900e ;;
 *)
 cat <<EOF
Usage: ./xnu.sh <command> [args]
 status Show device, latest image hash, cache sizes & /tmp leak count
 build [--userland-only] Zero-leak staged build -> artifacts/latest/xnu-boot.img
 boot [img] Non-persistent 'fastboot boot' & wait for auto-return
 verify [tag] Read physical DRAM ring mirror & assert milestone markers
 cycle [N] Build + run N consecutive boot & verify cycles (default: 1)
 archive <ID> [--prune] Save verified milestone image & update SHA256SUMS
 prune-milestones [KEEP=5] Keep only newest N milestone .img binaries (hashes retained)
 clean [--deep] Sweep stray /tmp & bytecode caches (--deep wipes XNU BUILD/)
 rescue-900e 1-second Sahara 05c6:900e soft-reset back to fastboot
EOF
 ;;
esac
