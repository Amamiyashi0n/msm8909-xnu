#!/usr/bin/env bash
# Shared paths, toolchain helpers, and ephemeral staging hygiene for msm-xnu scripts.
# Sourced by scripts/*.sh and top-level xnu.sh.

export PYTHONDONTWRITEBYTECODE=1

SCRIPTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROOT_DIR="$(cd "${SCRIPTS_DIR}/.." && pwd)"

TOOLCHAIN_ENV="${TOOLCHAIN_ENV:-/home/amamiya/Dev-ws/tools/toolchain-armv7k/xnu-env.sh}"
FASTBOOT="${FASTBOOT:-/home/amamiya/Dev-ws/tools/platform-tools/fastboot}"
DEVICE_SERIAL="${DEVICE_SERIAL:-dacbce4}"
STOCK_BOOT_REF="${STOCK_BOOT_REF:-/home/amamiya/Dev-ws/backups/ctyon-a3plus/2026-11-05-9008/raw/boot.bin}"

XNU_SRC="${ROOT_DIR}/xnu10063-port/xnu-10063"
XNU_KBIN="${XNU_SRC}/BUILD/obj/RELEASE_ARM_MSM8909/mach.release.msm8909"
UNIXNU_DIR="${ROOT_DIR}/UniXNU-ctyon-a3plus"
USERLAND_DIR="${ROOT_DIR}/userland"
ARTIFACTS_DIR="${ROOT_DIR}/artifacts"
LATEST_IMG="${ARTIFACTS_DIR}/latest/xnu-boot.img"
MILESTONE_DIR="${ARTIFACTS_DIR}/milestones"
RESCUE_DIR="${ARTIFACTS_DIR}/rescue"
MAX_MILESTONE_IMGS="${MAX_MILESTONE_IMGS:-5}"
JOBS="${JOBS:-14}"

STAGE_DIR="${STAGE_DIR:-}"
_STAGE_OWNED=0

init_stage() {
  if [ -z "${STAGE_DIR}" ]; then
    STAGE_DIR="$(mktemp -d /tmp/msm-xnu-stage.XXXXXX)"
    _STAGE_OWNED=1
    trap cleanup_stage EXIT INT TERM
  fi
}

cleanup_stage() {
  if [ "${_STAGE_OWNED:-0}" -eq 1 ] && [ -n "${STAGE_DIR:-}" ]; then
    rm -rf -- "${STAGE_DIR}" 2>/dev/null || true
    STAGE_DIR=""
    _STAGE_OWNED=0
  fi
}

load_toolchain() {
  if [ ! -f "${TOOLCHAIN_ENV}" ]; then
    echo "[ERROR] Toolchain env script not found: ${TOOLCHAIN_ENV}" >&2
    exit 1
  fi
  # shellcheck disable=SC1090
  . "${TOOLCHAIN_ENV}"
}

sweep_stray_caches() {
  find /tmp -maxdepth 1 -name "msm-xnu-stage.*" -mmin +30 -exec rm -rf {} + 2>/dev/null || true
  find "${ROOT_DIR}/userland" "${ROOT_DIR}/scripts" "${UNIXNU_DIR}/scripts" "${ROOT_DIR}/.agent" \
    -name "__pycache__" -type d -exec rm -rf {} + 2>/dev/null || true
}

check_no_blx() {
  local label="$1"
  local bin="$2"
  if llvm-objdump --macho -d "${bin}" | grep -E "blx[[:space:]]+r" >/dev/null; then
    echo "[ERROR] Thumb interworking 'blx r*' detected in ${label} (${bin})!" >&2
    exit 1
  fi
  echo "  [0-blx] ${label}: OK"
}
