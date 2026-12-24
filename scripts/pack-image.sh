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

echo "[4/4] Building /extra EXRD payload & packaging boot image -> artifacts/latest/${out_name} (fast=${fast})..."
EXTRA_STAGE="${STAGE_DIR}/extra"
rm -rf "${EXTRA_STAGE}"
mkdir -p "${EXTRA_STAGE}"
clang -target armv7k-apple-ios10.0 -marm -Oz -fno-jump-tables \
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access \
  -mno-implicit-float -Xclang -target-feature -Xclang -neon \
  -c "${IOS_DIR}/extra/msh.c" -o "${STAGE_DIR}/msh.o"
ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${EXTRA_STAGE}/msh" "${STAGE_DIR}/msh.o" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/msh"
check_no_blx "msh" "${EXTRA_STAGE}/msh"
echo "  /extra/msh: $(wc -c < "${EXTRA_STAGE}/msh") bytes (0-blx)"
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
    --extra-dir "${EXTRA_STAGE}" \
    --boot-image "${STOCK_BOOT_REF}" \
    -o "${out_img}"
)
(cd "${ARTIFACTS_DIR}/latest" && sha256sum "${out_name}" > "${out_name}.sha256")
cat "${ARTIFACTS_DIR}/latest/${out_name}.sha256"
