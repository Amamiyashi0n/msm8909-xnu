#!/usr/bin/env bash
# Build ARMv7 loader.bin and package artifacts/latest/xnu-boot.img + SHA-256 manifest.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

init_stage
load_toolchain

test -f "${XNU_KBIN}" || { echo "[ERROR] Kernel binary not found: ${XNU_KBIN} (run build-kernel first)" >&2; exit 1; }
test -f "${STOCK_BOOT_REF}" || { echo "[ERROR] Stock boot reference not found: ${STOCK_BOOT_REF}" >&2; exit 1; }

mkdir -p "${ARTIFACTS_DIR}/latest"

fast=0
if [ "${1:-}" = "--fast" ] || [ "${XNU_FAST_BOOT:-0}" = "1" ]; then
  fast=1
fi

out_img="${LATEST_IMG}"
out_name="xnu-boot.img"
if [ "${fast}" -eq 1 ]; then
  out_img="${ARTIFACTS_DIR}/latest/xnu-boot-fast.img"
  out_name="xnu-boot-fast.img"
fi

echo "[4/4] Packaging boot image -> artifacts/latest/${out_name} (fast=${fast})..."
(
  cd "${UNIXNU_DIR}"
  if [ "${fast}" -eq 1 ]; then
    XNU_FAST_BOOT=1 sh scripts/build_xnu_loader.sh "${XNU_KBIN}" "${STAGE_DIR}/loader" >/dev/null
  else
    sh scripts/build_xnu_loader.sh "${XNU_KBIN}" "${STAGE_DIR}/loader" >/dev/null
  fi
  python3 scripts/build_xnu_image.py \
    --loader "${STAGE_DIR}/loader/loader.bin" \
    --xnu "${XNU_KBIN}" \
    --boot-image "${STOCK_BOOT_REF}" \
    -o "${out_img}"
)
(cd "${ARTIFACTS_DIR}/latest" && sha256sum "${out_name}" > "${out_name}.sha256")
cat "${ARTIFACTS_DIR}/latest/${out_name}.sha256"
