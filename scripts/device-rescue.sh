#!/usr/bin/env bash
# Device rescue & RAM dump archival helper (Sahara 05c6:900e soft-reset & memory/ archival).
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

action="${1:-help}"
shift || true

case "${action}" in
  900e|reset-900e)
    python3 "${ROOT_DIR}/.agent/aboot-restore/sahara_reset_900e.py"
    ;;
  archive-ramdump)
    src="${1:-${HOME}/memory}"
    if [ ! -d "${src}" ]; then
      echo "[ERROR] Source RAM dump directory not found: ${src}" >&2
      exit 1
    fi
    stamp="${2:-$(date +%Y%m%d-%H%M%S)}"
    dst="${RESCUE_DIR}/ramdump-${stamp}"
    mkdir -p "${RESCUE_DIR}"
    if [ -w "${src}" ] && [ -w "$(dirname "${src}")" ]; then
      mv "${src}" "${dst}"
    else
      sudo mv "${src}" "${dst}"
      sudo chown -R "$(id -un):$(id -gn)" "${dst}"
    fi
    echo "Archived RAM dump -> ${dst} ($(du -sh "${dst}" | awk '{print $1}'))"
    ;;
  *)
    cat <<EOF
Usage: scripts/device-rescue.sh <action> [args]
  900e                            1-second Sahara 05c6:900e USB soft-reset back to fastboot
  archive-ramdump [src] [stamp]   Move EDL memory/ dump into artifacts/rescue/ramdump-<stamp>/
EOF
    ;;
esac
