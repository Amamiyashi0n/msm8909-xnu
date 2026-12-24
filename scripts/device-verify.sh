#!/usr/bin/env bash
# Read physical DRAM console ring mirror via lk2nd 'oem debug readl' and assert milestone markers.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

tag="${1:-VERIFY}"
fast_mode="${MSM_VERIFY_FAST:-0}"
if [ "${tag}" = "--fast" ]; then
  fast_mode=1
  tag="${2:-VERIFY_FAST}"
fi
FASTBOOT="${FASTBOOT}" DEVICE_SERIAL="${DEVICE_SERIAL}" XNU_KERNEL_BIN="${XNU_KBIN}" MSM_VERIFY_FAST="${fast_mode}" \
  python3 -u "${IOS_DIR}/tools/verify_boot.py" "${tag}"
