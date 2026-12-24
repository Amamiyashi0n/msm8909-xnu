#!/usr/bin/env bash
# Unified CLI Dispatcher for MSM8909 (Ctyon A3+) XNU-10063.141.1 Workspace.
# Modular implementations live under ./scripts/ (see scripts/README.md for recipes).
# Policy: Non-persistent 'fastboot boot' ONLY; zero manual resets; zero /tmp cache accumulation.
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/lib/common.sh
source "${ROOT_DIR}/scripts/lib/common.sh"

cmd_build() {
  local mode="${1:-all}"
  init_stage
  export STAGE_DIR

  case "${mode}" in
    all)
      "${SCRIPTS_DIR}/build-userland.sh"
      "${SCRIPTS_DIR}/build-kernel.sh"
      "${SCRIPTS_DIR}/pack-image.sh"
      ;;
    --userland-only|--ios-only|userland|ios)
      "${SCRIPTS_DIR}/build-userland.sh"
      echo "iOS/userland build & mockfs sync complete."
      ;;
    --kernel-only|kernel)
      "${SCRIPTS_DIR}/build-kernel.sh"
      ;;
    --pack-only|pack)
      "${SCRIPTS_DIR}/pack-image.sh"
      ;;
    *)
      echo "Usage: ./xnu.sh build [--userland-only|--kernel-only|--pack-only]" >&2
      exit 1
      ;;
  esac
  cleanup_stage
}

cmd_cycle() {
  local runs="${1:-1}"
  cmd_build all
  for ((i = 1; i <= runs; i++)); do
    echo "=== Hardware Cold Boot Cycle ${i}/${runs} ==="
    "${SCRIPTS_DIR}/device-boot.sh" "${LATEST_IMG}"
    "${SCRIPTS_DIR}/device-verify.sh" "CYCLE_RUN${i}"
  done
}

cmd_help() {
  cat <<EOF
Usage: ./xnu.sh <command> [args]

Preflight & Status:
  doctor                          Check toolchain, device, cache hygiene & nested git status
  status                          Show device, latest image hash, cache sizes & /tmp leak count

Build Pipeline (see scripts/README.md for repetitive recipes):
  build                           Full build: userland -> mockfs -> kernel -> boot image
  build --userland-only           Build userland + 0-blx checks + 335-page mockfs sync only
  build --kernel-only             Build XNU-10063 kernel (0 mod 8 enforced) only
  build --pack-only               Build loader.bin & package artifacts/latest/xnu-boot.img only

Hardware Boot, Verification & Rescue (non-persistent boot ONLY):
  boot [img]                      Non-persistent 'fastboot boot' & wait for auto-return
  verify [tag]                    Read physical DRAM ring mirror & assert milestone markers
  cycle [N]                       Full build + run N consecutive boot & verify cycles (default: 1)
  rescue-900e                     1-second Sahara 05c6:900e soft-reset back to fastboot
  archive-ramdump [src] [stamp]   Archive EDL memory/ dump into artifacts/rescue/ramdump-<stamp>/

Artifacts & Hygiene:
  archive <ID> [--prune]          Save verified milestone image & update SHA256SUMS
  prune-milestones [KEEP=5]       Keep newest N milestone .img binaries (hashes retained)
  clean [--deep]                  Sweep stray /tmp & bytecode caches (--deep wipes XNU BUILD/)
EOF
}

case "${1:-help}" in
  doctor)           "${SCRIPTS_DIR}/preflight.sh" ;;
  status)           "${SCRIPTS_DIR}/manage-artifacts.sh" status ;;
  build)            cmd_build "${2:-all}" ;;
  build-userland)   cmd_build --userland-only ;;
  build-kernel)     cmd_build --kernel-only ;;
  pack)             cmd_build --pack-only ;;
  boot)             "${SCRIPTS_DIR}/device-boot.sh" "${2:-${LATEST_IMG}}" ;;
  verify)           "${SCRIPTS_DIR}/device-verify.sh" "${2:-VERIFY}" ;;
  cycle)            cmd_cycle "${2:-1}" ;;
  archive)          "${SCRIPTS_DIR}/manage-artifacts.sh" archive "${2:-}" "${3:-}" ;;
  prune-milestones) "${SCRIPTS_DIR}/manage-artifacts.sh" prune "${2:-${MAX_MILESTONE_IMGS}}" ;;
  clean)            "${SCRIPTS_DIR}/manage-artifacts.sh" clean "${2:-}" ;;
  rescue-900e)      "${SCRIPTS_DIR}/device-rescue.sh" 900e ;;
  archive-ramdump)  "${SCRIPTS_DIR}/device-rescue.sh" archive-ramdump "${2:-}" "${3:-}" ;;
  help|-h|--help|*) cmd_help ;;
esac
