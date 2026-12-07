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
