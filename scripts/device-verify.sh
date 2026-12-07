#!/usr/bin/env bash
# Read physical DRAM console ring mirror via lk2nd 'oem debug readl' and assert milestone markers.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

tag="${1:-VERIFY}"
FASTBOOT="${FASTBOOT}" DEVICE_SERIAL="${DEVICE_SERIAL}" XNU_KERNEL_BIN="${XNU_KBIN}" \
  python3 -u "${USERLAND_DIR}/tools/verify_boot.py" "${tag}"
