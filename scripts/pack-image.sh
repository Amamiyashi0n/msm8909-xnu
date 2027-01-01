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
EXTRA_CFLAGS=(
  -target armv7k-apple-ios10.0 -marm -Oz -fno-jump-tables
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access
  -mno-implicit-float -Xclang -target-feature -Xclang -neon
  -I"${IOS_DIR}/extra"
)
for app in msh springui arm64run; do
  clang "${EXTRA_CFLAGS[@]}" -c "${IOS_DIR}/extra/${app}.c" -o "${STAGE_DIR}/${app}.o"
  ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
    -o "${EXTRA_STAGE}/${app}" "${STAGE_DIR}/${app}.o" 2>/dev/null
  chmod 0755 "${EXTRA_STAGE}/${app}"
  check_no_blx "${app}" "${EXTRA_STAGE}/${app}"
  echo "  /extra/${app}: $(wc -c < "${EXTRA_STAGE}/${app}") bytes (0-blx)"
done
# Genuine 64-bit ARM64 iOS 18.0 static executable (LC_UNIXTHREAD + stamped LC_BUILD_VERSION iOS 18.0)
clang -target arm64-apple-ios18.0 -Oz -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_hello64.c" -o "${STAGE_DIR}/ios18_hello64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${EXTRA_STAGE}/ios18_hello64" "${STAGE_DIR}/ios18_hello64.o" 2>/dev/null
python3 "${IOS_DIR}/tools/stamp_lc_build_version.py" "${EXTRA_STAGE}/ios18_hello64"
chmod 0755 "${EXTRA_STAGE}/ios18_hello64"
echo "  /extra/ios18_hello64: $(wc -c < "${EXTRA_STAGE}/ios18_hello64") bytes (arm64 static iOS 18.0)"

# Genuine 64-bit ARM64 iOS 18.0 dynamic library (MH_DYLIB, LC_BUILD_VERSION iOS 18.0, EXPORTS_TRIE)
clang -target arm64-apple-ios18.0 -fPIC -Oz -fblocks -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/libSystem64.c" -o "${STAGE_DIR}/libSystem64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib \
  -install_name /usr/lib/system/libsystem_kernel.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${EXTRA_STAGE}/libSystem64.dylib" "${STAGE_DIR}/libSystem64.o" 2>/dev/null
python3 -c '
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
old = b"/usr/lib/system/libsystem_kernel.dylib"
ns = b"/usr/lib/libSystem.B.dylib"
assert old in b, "install_name marker not found"
open(p, "wb").write(b.replace(old, ns + b"\x00" * (len(old) - len(ns)), 1))
' "${EXTRA_STAGE}/libSystem64.dylib"
chmod 0755 "${EXTRA_STAGE}/libSystem64.dylib"
echo "  /extra/libSystem64.dylib: $(wc -c < "${EXTRA_STAGE}/libSystem64.dylib") bytes (arm64 MH_DYLIB iOS 18.0)"

# Genuine dynamically-linked PIE ARM64 iOS 18.0 executable (LC_BUILD_VERSION + LC_DYLD_CHAINED_FIXUPS)
clang -target arm64-apple-ios18.0 -fPIC -Oz -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_dyn64.c" -o "${STAGE_DIR}/ios18_dyn64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_dyn64" "${STAGE_DIR}/ios18_dyn64.o" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_dyn64"
echo "  /extra/ios18_dyn64: $(wc -c < "${EXTRA_STAGE}/ios18_dyn64") bytes (arm64 PIE dynamic iOS 18.0)"

# Genuine ARM64e iOS 18.0 executable (CPU_SUBTYPE_ARM64E + PAC/BTI compat)
clang -target arm64e-apple-ios18.0 -Oz -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_arm64e.c" -o "${STAGE_DIR}/ios18_arm64e.o"
ld -arch arm64e -platform_version ios 18.0 18.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${EXTRA_STAGE}/ios18_arm64e" "${STAGE_DIR}/ios18_arm64e.o" 2>/dev/null
python3 "${IOS_DIR}/tools/stamp_lc_build_version.py" "${EXTRA_STAGE}/ios18_arm64e"
chmod 0755 "${EXTRA_STAGE}/ios18_arm64e"
echo "  /extra/ios18_arm64e: $(wc -c < "${EXTRA_STAGE}/ios18_arm64e") bytes (arm64e MH_MAGIC_64 iOS 18.0)"

# Genuine Universal FAT_MAGIC (arm64 + arm64e slices) iOS 18.0 executable
lipo -create -output "${EXTRA_STAGE}/ios18_univ" "${EXTRA_STAGE}/ios18_hello64" "${EXTRA_STAGE}/ios18_arm64e"
chmod 0755 "${EXTRA_STAGE}/ios18_univ"
echo "  /extra/ios18_univ: $(wc -c < "${EXTRA_STAGE}/ios18_univ") bytes (FAT universal arm64+arm64e)"

# Genuine 64-bit ARM64 iOS 18.0 Objective-C runtime (/usr/lib/libobjc.A.dylib)
clang -target arm64-apple-ios18.0 -fPIC -Oz -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/libobjc64.c" -o "${STAGE_DIR}/libobjc64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib \
  -install_name /usr/lib/libobjc.A.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${EXTRA_STAGE}/libobjc64.dylib" "${STAGE_DIR}/libobjc64.o" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/libobjc64.dylib"
echo "  /extra/libobjc64.dylib: $(wc -c < "${EXTRA_STAGE}/libobjc64.dylib") bytes (arm64 ObjC runtime iOS 18.0)"

# Genuine 64-bit ARM64 iOS 18.0 Foundation.framework
clang -target arm64-apple-ios18.0 -fPIC -Oz -fblocks -fno-objc-arc -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -Wno-objc-root-class -c "${IOS_DIR}/extra/Foundation64.m" -o "${STAGE_DIR}/Foundation64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib \
  -install_name /System/Library/Frameworks/Foundation.framework/Foundation \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${EXTRA_STAGE}/Foundation64.dylib" "${STAGE_DIR}/Foundation64.o" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/Foundation64.dylib"
echo "  /extra/Foundation64.dylib: $(wc -c < "${EXTRA_STAGE}/Foundation64.dylib") bytes (arm64 Foundation iOS 18.0)"

# Genuine 64-bit ARM64 iOS 18.0 UIKit.framework (4-layer transitive DAG)
clang -target arm64-apple-ios18.0 -fPIC -Oz -fblocks -fno-objc-arc -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/UIKit64.m" -o "${STAGE_DIR}/UIKit64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib \
  -install_name /System/Library/Frameworks/UIKit.framework/UIKit \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${EXTRA_STAGE}/UIKit64.dylib" "${STAGE_DIR}/UIKit64.o" \
  "${EXTRA_STAGE}/Foundation64.dylib" "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/UIKit64.dylib"
echo "  /extra/UIKit64.dylib: $(wc -c < "${EXTRA_STAGE}/UIKit64.dylib") bytes (arm64 UIKit iOS 18.0)"

# Runtime dlopen()'d Objective-C plugin (@rpath/ios18_plug64.dylib)
clang -target arm64-apple-ios18.0 -fPIC -Oz -fno-objc-arc -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -Wno-objc-root-class -c "${IOS_DIR}/extra/ios18_plug64.m" -o "${STAGE_DIR}/ios18_plug64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib \
  -install_name @rpath/ios18_plug64.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_plug64.dylib" "${STAGE_DIR}/ios18_plug64.o" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_plug64.dylib"
echo "  /extra/ios18_plug64.dylib: $(wc -c < "${EXTRA_STAGE}/ios18_plug64.dylib") bytes (arm64 dlopen ObjC plugin)"

# Genuine Objective-C iOS 18.0 PIE app linking UIKit -> Foundation -> libobjc -> libSystem
clang -target arm64-apple-ios18.0 -fPIC -Oz -fno-objc-arc -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_app.m" -o "${STAGE_DIR}/ios18_app.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_app" "${STAGE_DIR}/ios18_app.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_app"
echo "  /extra/ios18_app: $(wc -c < "${EXTRA_STAGE}/ios18_app") bytes (arm64 ObjC UIKit PIE app)"

# Classic LC_DYLD_INFO_ONLY (-no_fixup_chains) ARM64 PIE binary
clang -target arm64-apple-ios14.0 -fPIC -O2 -ffreestanding -fno-stack-protector -fno-builtin -mno-outline-atomics \
  -c "${IOS_DIR}/extra/ios18_classic64.c" -o "${STAGE_DIR}/ios18_classic64.o"
ld -arch arm64 -platform_version ios 14.0 14.0 -no_fixup_chains -undefined dynamic_lookup -execute -pie -e _main \
  -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_classic64" "${STAGE_DIR}/ios18_classic64.o" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_classic64"
echo "  /extra/ios18_classic64: $(wc -c < "${EXTRA_STAGE}/ios18_classic64") bytes (arm64 LC_DYLD_INFO_ONLY PIE)"

# Genuine Objective-C++20 -O2 -fobjc-arc -fblocks iOS 18.0 modern app
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -ffreestanding -fno-stack-protector -fno-builtin -fno-exceptions -fno-rtti \
  -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_modern.mm" -o "${STAGE_DIR}/ios18_modern.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_modern" "${STAGE_DIR}/ios18_modern.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_modern"
echo "  /extra/ios18_modern: $(wc -c < "${EXTRA_STAGE}/ios18_modern") bytes (arm64 ObjC++20 O2 ARC Blocks MT)"

# Default-clang (stack-protector-strong + builtins enabled) ObjC++20 iOS 18.0 app
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_std.mm" -o "${STAGE_DIR}/ios18_std.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_std" "${STAGE_DIR}/ios18_std.o" \
  "${EXTRA_STAGE}/Foundation64.dylib" "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_std"
echo "  /extra/ios18_std: $(wc -c < "${EXTRA_STAGE}/ios18_std") bytes (arm64 default-SSP/builtins ObjC++20)"

# Runtime semantics & ISA closure ObjC++20 iOS 18.0 app (#527)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_rt64.mm" -o "${STAGE_DIR}/ios18_rt64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_rt64" "${STAGE_DIR}/ios18_rt64.o" \
  "${EXTRA_STAGE}/Foundation64.dylib" "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_rt64"
echo "  /extra/ios18_rt64: $(wc -c < "${EXTRA_STAGE}/ios18_rt64") bytes (arm64 RT64 semantics+ISA ObjC++20)"

# Real-world stdio/libm/dyld/protocol/Foundation-FS/ISA ObjC++20 app (#528)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_apps64.mm" -o "${STAGE_DIR}/ios18_apps64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_apps64" "${STAGE_DIR}/ios18_apps64.o" \
  "${EXTRA_STAGE}/Foundation64.dylib" "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_apps64"
echo "  /extra/ios18_apps64: $(wc -c < "${EXTRA_STAGE}/ios18_apps64") bytes (arm64 stdio/libm/FS/ISA ObjC++20)"

# Full libc/libm/dirent/bplist00/Foundation/UIKit64 VC+Nav+Controls ObjC++20 app (#529)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_fw64.mm" -o "${STAGE_DIR}/ios18_fw64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_fw64" "${STAGE_DIR}/ios18_fw64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_fw64"
echo "  /extra/ios18_fw64: $(wc -c < "${EXTRA_STAGE}/ios18_fw64") bytes (arm64 libc/bplist00/UIKit64 VC)"

# Full GCD dispatch_source/C++20 aligned/XML plist/ObjC subscript/UIKit64 Tabs+Table app (#530)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_ui64.mm" -o "${STAGE_DIR}/ios18_ui64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_ui64" "${STAGE_DIR}/ios18_ui64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_ui64"
echo "  /extra/ios18_ui64: $(wc -c < "${EXTRA_STAGE}/ios18_ui64") bytes (arm64 GCD/XML/UIKit64 Tabs+Table)"

# Ecosystem closure: proc_info/ulock64/Mach traps/CommonCrypto/zlib/CF*/regex/UIKit64 lifecycle+controls (#531)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod \
  -c "${IOS_DIR}/extra/ios18_eco64.mm" -o "${STAGE_DIR}/ios18_eco64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_eco64" "${STAGE_DIR}/ios18_eco64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_eco64"
echo "  /extra/ios18_eco64: $(wc -c < "${EXTRA_STAGE}/ios18_eco64") bytes (arm64 Crypto/zlib/CF/UIKit64 eco)"

# Deep closure: ARMv8.3+FP16+CASP, AES-256/SHA-512/HMAC/PBKDF2, zlib BTYPE=2/gzip, NSCoder, NSURLSession HTTP/1.1, CoreGraphics (#532)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fstack-protector-strong -fno-exceptions -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16 \
  -c "${IOS_DIR}/extra/ios18_net64.mm" -o "${STAGE_DIR}/ios18_net64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_net64" "${STAGE_DIR}/ios18_net64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_net64"
echo "  /extra/ios18_net64: $(wc -c < "${EXTRA_STAGE}/ios18_net64") bytes (arm64 FP16/CASP/HTTP/CG net64)"

# Zero-cost Apple ARM64 @try/@catch/@finally/@throw, SHA3/SIMD, streaming zlib/CCCryptor, HTTP/1.1 bugfixes, AutoLayout/CGPath (#533)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fobjc-exceptions -fstack-protector-strong -fno-rtti -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_eh64.mm" -o "${STAGE_DIR}/ios18_eh64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_eh64" "${STAGE_DIR}/ios18_eh64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_eh64"
echo "  /extra/ios18_eh64: $(wc -c < "${EXTRA_STAGE}/ios18_eh64") bytes (arm64 ObjC-EH/SHA3/stream/CG eh64)"

# Full C++20 -fexceptions -frtti + unified C++/ObjC EH, Itanium RTTI, block-IMPs, KVO, AF_INET6 HTTP, NSLayoutAnchor (#534)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_cpp64.mm" -o "${STAGE_DIR}/ios18_cpp64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_cpp64" "${STAGE_DIR}/ios18_cpp64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_cpp64"
echo "  /extra/ios18_cpp64: $(wc -c < "${EXTRA_STAGE}/ios18_cpp64") bytes (arm64 C++20-EH/RTTI/KVO/IPv6/Anchor cpp64)"

# C++20 std exceptions, AEAD (AES-GCM/ChaCha20-Poly1305), SHA512/FCMLA ISA, KVO Old/New/Initial, POST HTTP, RadialGrad/Pan (#535)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_stdcxx64.mm" -o "${STAGE_DIR}/ios18_stdcxx64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_stdcxx64" "${STAGE_DIR}/ios18_stdcxx64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_stdcxx64"
echo "  /extra/ios18_stdcxx64: $(wc -c < "${EXTRA_STAGE}/ios18_stdcxx64") bytes (arm64 AEAD/SHA512/C++20-std/KVO/POST stdcxx64)"

# X25519 ECDH, HKDF-SHA256, SHA3-256/512, std::exception_ptr, NSURLSession Upload/Download, NSProgress, CG2D (#536)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_crypto64.mm" -o "${STAGE_DIR}/ios18_crypto64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_crypto64" "${STAGE_DIR}/ios18_crypto64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_crypto64"
echo "  /extra/ios18_crypto64: $(wc -c < "${EXTRA_STAGE}/ios18_crypto64") bytes (arm64 X25519/HKDF/SHA3/excptr/dl crypto64)"

# Pure Ed25519 (RFC 8032), SHAKE128/256, fnmatch/getopt/barrier/sem, NSMeasurement/CFUUID, CG dash/rotate/crop (#537)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_ed25519_64.mm" -o "${STAGE_DIR}/ios18_ed25519_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_ed25519_64" "${STAGE_DIR}/ios18_ed25519_64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_ed25519_64"
echo "  /extra/ios18_ed25519_64: $(wc -c < "${EXTRA_STAGE}/ios18_ed25519_64") bytes (arm64 Ed25519/SHAKE/barrier/UI ed25519_64)"

# NIST P-256 ECDH/ECDSA (RFC 6979), HKDF-SHA384/512, POSIX TSD/attr/IO/qsort_r, NSURLCache/Layers/Picker (#538)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_p256_64.mm" -o "${STAGE_DIR}/ios18_p256_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_p256_64" "${STAGE_DIR}/ios18_p256_64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_p256_64"
echo "  /extra/ios18_p256_64: $(wc -c < "${EXTRA_STAGE}/ios18_p256_64") bytes (arm64 P-256/HKDF/TSD/Cache/Layer p256_64)"

# Real __DATA,__interpose hook dylib injected via DYLD_INSERT_LIBRARIES (#539)
clang -target arm64-apple-ios18.0 -fPIC -Oz -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_hook64.c" -o "${STAGE_DIR}/ios18_hook64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib \
  -install_name /extra/ios18_hook64.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_hook64.dylib" "${STAGE_DIR}/ios18_hook64.o" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_hook64.dylib"
echo "  /extra/ios18_hook64.dylib: $(wc -c < "${EXTRA_STAGE}/ios18_hook64.dylib") bytes (arm64 __interpose hook dylib)"

# Reverse-engineering/hook adaptation guest with rewritten Apple split-library install names (#539)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_adapt64.mm" -o "${STAGE_DIR}/ios18_adapt64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_adapt64" "${STAGE_DIR}/ios18_adapt64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
python3 -c '
import sys
p = sys.argv[1]; b = bytearray(open(p, "rb").read())
pairs = [
  (b"/usr/lib/libSystem.B.dylib", b"/usr/lib/libSystem.dylib"),
  (b"/System/Library/Frameworks/Foundation.framework/Foundation", b"/System/Library/Frameworks/CFNetwork.framework/CFNetwork"),
]
for old, new in pairs:
  assert old in b and len(new) <= len(old), f"rewrite fail: {old}"
  b = b.replace(old, new + b"\x00" * (len(old) - len(new)), 1)
open(p, "wb").write(b)
' "${EXTRA_STAGE}/ios18_adapt64"
chmod 0755 "${EXTRA_STAGE}/ios18_adapt64"
echo "  /extra/ios18_adapt64: $(wc -c < "${EXTRA_STAGE}/ios18_adapt64") bytes (arm64 DYLD_INSERT/interpose/inline-hook adapt64)"

# Live Mach-O reversing, fishhook rebind_symbols() & branch-relocating inline hook guest (#540)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_rebind64.mm" -o "${STAGE_DIR}/ios18_rebind64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_rebind64" "${STAGE_DIR}/ios18_rebind64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_rebind64"
echo "  /extra/ios18_rebind64: $(wc -c < "${EXTRA_STAGE}/ios18_rebind64") bytes (arm64 fishhook/rebind/branch-hook rebind64)"

# CydiaSubstrate/ElleKit ABI, private LC_SYMTAB MSFindSymbol, chained hooks & dynamic ObjC swizzle (#541)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_tweak64.mm" -o "${STAGE_DIR}/ios18_tweak64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_tweak64" "${STAGE_DIR}/ios18_tweak64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_tweak64"
echo "  /extra/ios18_tweak64: $(wc -c < "${EXTRA_STAGE}/ios18_tweak64") bytes (arm64 Substrate/MSFind/chain-hook tweak64)"

# Unprefixed POSIX pthread_*, IDA wildcard AOB scanner + MSHookFunction & ARMv8.3-A PAC/AUT/XPAC/LDRAA (#542)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_aob64.mm" -o "${STAGE_DIR}/ios18_aob64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_aob64" "${STAGE_DIR}/ios18_aob64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_aob64"
echo "  /extra/ios18_aob64: $(wc -c < "${EXTRA_STAGE}/ios18_aob64") bytes (arm64 pthread/AOB/PAC aob64)"

# Unmodified upstream Lua 5.1.5 compiled from SHA-256 pinned tarball as arm64-apple-ios18.0 PIE (#543)
LUA_TARBALL="${LUA_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/lua-5.1.5.tar.gz}"
LUA_SHA256="2640fc56a795f29d28ef15e13c34a47e223960b0240e8cb0a82d9b0738695333"
test -f "${LUA_TARBALL}" || { echo "[ERROR] Lua 5.1.5 tarball missing: ${LUA_TARBALL}" >&2; exit 1; }
echo "${LUA_SHA256}  ${LUA_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/lua_build" "${STAGE_DIR}/lua_obj"
mkdir -p "${STAGE_DIR}/lua_build" "${STAGE_DIR}/lua_obj"
tar -xzf "${LUA_TARBALL}" -C "${STAGE_DIR}/lua_build"
LUA_SRC="${STAGE_DIR}/lua_build/lua-5.1.5/src"
LUA_INC="${IOS_DIR}/extra/ios18_sdk_inc"
LUA_CFLAGS=(-target arm64-apple-ios18.0 -O2 -fPIC -fno-stack-protector -fno-builtin -mno-outline-atomics -DLUA_USE_ULONGJMP -nostdinc -I"${LUA_INC}" -I"${LUA_SRC}")
for f in lapi lcode ldebug ldo ldump lfunc lgc llex lmem lobject lopcodes lparser lstate lstring ltable ltm lundump lvm lzio lauxlib lbaselib ldblib liolib lmathlib loslib ltablib lstrlib loadlib linit; do
  clang "${LUA_CFLAGS[@]}" -c "${LUA_SRC}/${f}.c" -o "${STAGE_DIR}/lua_obj/${f}.o" 2>/dev/null
done
clang "${LUA_CFLAGS[@]}" -c "${IOS_DIR}/extra/ios18_lua64.c" -o "${STAGE_DIR}/lua_obj/ios18_lua64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_lua64" "${STAGE_DIR}/lua_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_lua64"
echo "  /extra/ios18_lua64: $(wc -c < "${EXTRA_STAGE}/ios18_lua64") bytes (unmodified upstream Lua 5.1.5 arm64 iOS 18.0)"

# Unmodified upstream zlib 1.2.12 (/usr/lib/libz.1.dylib) inside shared cache (#547)
CLANG_RES_INC="$(clang -print-resource-dir)/include"
ZLIB_TARBALL="${ZLIB_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/zlib-1.2.12.tar.xz}"
ZLIB_SHA256="a162fc219763635f0c1591ec515d4b08684e4b0bfb4b1c8e65e4eab18d597c27"
test -f "${ZLIB_TARBALL}" || { echo "[ERROR] zlib 1.2.12 tarball missing: ${ZLIB_TARBALL}" >&2; exit 1; }
echo "${ZLIB_SHA256}  ${ZLIB_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/zlib_build" "${STAGE_DIR}/zlib_obj"
mkdir -p "${STAGE_DIR}/zlib_build" "${STAGE_DIR}/zlib_obj"
tar -xJf "${ZLIB_TARBALL}" -C "${STAGE_DIR}/zlib_build"
ZLIB_SRC="${STAGE_DIR}/zlib_build/zlib-1.2.12"
ZLIB_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DNO_VSNPRINTF -DSTDC -w
  -isystem "${CLANG_RES_INC}" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
  -I"${ZLIB_SRC}"
)
for f in adler32 compress crc32 deflate infback inffast inflate inftrees trees uncompr zutil; do
  clang "${ZLIB_CFLAGS[@]}" -c "${ZLIB_SRC}/${f}.c" -o "${STAGE_DIR}/zlib_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libz.1.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libz.1.dylib" "${STAGE_DIR}/zlib_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libz.1.dylib" 2>/dev/null || true
echo "  /extra/libz.1.dylib: $(wc -c < "${EXTRA_STAGE}/libz.1.dylib") bytes (unmodified upstream zlib 1.2.12)"

# Unmodified upstream mbedTLS 2.28.0 (/usr/lib/libmbedtls.dylib) inside shared cache (#546/#547)
MBED_TARBALL="${MBEDTLS_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/mbedtls-2.28.0.tar.gz}"
MBED_SHA256="6519579b836ed78cc549375c7c18b111df5717e86ca0eeff4cb64b2674f424cc"
test -f "${MBED_TARBALL}" || { echo "[ERROR] mbedTLS 2.28.0 tarball missing: ${MBED_TARBALL}" >&2; exit 1; }
echo "${MBED_SHA256}  ${MBED_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/mbed_build" "${STAGE_DIR}/mbed_obj" "${STAGE_DIR}/mbed_inc"
mkdir -p "${STAGE_DIR}/mbed_build" "${STAGE_DIR}/mbed_obj" "${STAGE_DIR}/mbed_inc"
tar -xzf "${MBED_TARBALL}" -C "${STAGE_DIR}/mbed_build"
MBED_SRC="${STAGE_DIR}/mbed_build/mbedtls-2.28.0"
openssl ecparam -name prime256v1 -genkey -noout -out "${STAGE_DIR}/mbed_inc/ca.key"
openssl req -x509 -new -key "${STAGE_DIR}/mbed_inc/ca.key" -sha256 -days 3650 \
  -subj "/CN=MSM8909 Root CA/O=XNU" -addext "basicConstraints=critical,CA:TRUE" \
  -addext "keyUsage=critical,keyCertSign,cRLSign" -outform DER -out "${STAGE_DIR}/mbed_inc/ca.der" 2>/dev/null
openssl x509 -in "${STAGE_DIR}/mbed_inc/ca.der" -inform DER -out "${STAGE_DIR}/mbed_inc/ca.pem" 2>/dev/null
openssl ecparam -name prime256v1 -genkey -noout -out "${STAGE_DIR}/mbed_inc/srv.key"
openssl req -new -key "${STAGE_DIR}/mbed_inc/srv.key" -subj "/CN=msm8909.local/O=XNU" \
  -out "${STAGE_DIR}/mbed_inc/srv.csr" 2>/dev/null
printf "basicConstraints=CA:FALSE\nkeyUsage=critical,digitalSignature\nsubjectAltName=DNS:msm8909.local,IP:127.0.0.1\n" > "${STAGE_DIR}/mbed_inc/ext.cnf"
openssl x509 -req -in "${STAGE_DIR}/mbed_inc/srv.csr" -CA "${STAGE_DIR}/mbed_inc/ca.der" -CAform DER \
  -CAkey "${STAGE_DIR}/mbed_inc/ca.key" -CAcreateserial -days 3650 -sha256 \
  -extfile "${STAGE_DIR}/mbed_inc/ext.cnf" -outform DER -out "${STAGE_DIR}/mbed_inc/srv.der" 2>/dev/null
openssl ec -in "${STAGE_DIR}/mbed_inc/srv.key" -outform DER -out "${STAGE_DIR}/mbed_inc/srv_key.der" 2>/dev/null
python3 - "${STAGE_DIR}/mbed_inc" <<'PY'
import sys
d = sys.argv[1]
with open(f"{d}/certs_546.h", "w") as out:
    for name, fn in [("k_ca_der", "ca.der"), ("k_srv_der", "srv.der"), ("k_srv_key_der", "srv_key.der")]:
        b = open(f"{d}/{fn}", "rb").read()
        out.write(f"static const unsigned char {name}[{len(b)}] = {{\n")
        for i in range(0, len(b), 16):
            out.write("\t" + ",".join(f"0x{x:02x}" for x in b[i:i+16]) + ",\n")
        out.write("};\n")
with open(f"{d}/certs_547.h", "w") as out:
    pem = open(f"{d}/ca.pem", "rb").read() + b"\x00"
    out.write(f"static const unsigned char k_ca_pem[{len(pem)}] = {{\n")
    for i in range(0, len(pem), 16):
        out.write("\t" + ",".join(f"0x{x:02x}" for x in pem[i:i+16]) + ",\n")
    out.write("};\n")
    for name, fn in [("k_srv_der", "srv.der"), ("k_srv_key_der", "srv_key.der")]:
        b = open(f"{d}/{fn}", "rb").read()
        out.write(f"static const unsigned char {name}[{len(b)}] = {{\n")
        for i in range(0, len(b), 16):
            out.write("\t" + ",".join(f"0x{x:02x}" for x in b[i:i+16]) + ",\n")
        out.write("};\n")
PY
MBED_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w
  -isystem "${CLANG_RES_INC}" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
  -I"${MBED_SRC}/include" -I"${IOS_DIR}/extra" -I"${STAGE_DIR}/mbed_inc"
  -DMBEDTLS_CONFIG_FILE='"ios18_mbedtls_config.h"'
)
for f in aes asn1parse asn1write base64 bignum cipher cipher_wrap constant_time ctr_drbg ecdh ecdsa ecp ecp_curves entropy gcm md oid pem pk pk_wrap pkparse pkwrite platform platform_util sha256 ssl_ciphersuites ssl_cli ssl_msg ssl_srv ssl_tls x509 x509_crt version error; do
  clang "${MBED_CFLAGS[@]}" -c "${MBED_SRC}/library/${f}.c" -o "${STAGE_DIR}/mbed_obj/${f}.o"
done
clang "${MBED_CFLAGS[@]}" -c "${IOS_DIR}/extra/ios18_mbed_glue.c" -o "${STAGE_DIR}/mbed_obj/ios18_mbed_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libmbedtls.dylib \
  -segalign 0x1000 -no_warn_inits -o "${EXTRA_STAGE}/libmbedtls.dylib" \
  "${STAGE_DIR}/mbed_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libmbedtls.dylib" 2>/dev/null || true
echo "  /extra/libmbedtls.dylib: $(wc -c < "${EXTRA_STAGE}/libmbedtls.dylib") bytes (unmodified upstream mbedTLS 2.28.0)"

# Unmodified upstream bzip2 1.0.8 (/usr/lib/libbz2.1.0.dylib) inside shared cache (#548)
BZ2_TARBALL="${BZ2_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/bzip2-1.0.8.tar.gz}"
BZ2_SHA256="ab5a03176ee106d3f0fa90e381da478ddae405918153cca248e682cd0c4a2269"
test -f "${BZ2_TARBALL}" || { echo "[ERROR] bzip2 1.0.8 tarball missing: ${BZ2_TARBALL}" >&2; exit 1; }
echo "${BZ2_SHA256}  ${BZ2_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/eco2_inc" "${STAGE_DIR}/bz2_build" "${STAGE_DIR}/bz2_obj"
mkdir -p "${STAGE_DIR}/eco2_inc" "${STAGE_DIR}/bz2_build" "${STAGE_DIR}/bz2_obj"
tar -xzf "${BZ2_TARBALL}" -C "${STAGE_DIR}/bz2_build"
BZ2_SRC="${STAGE_DIR}/bz2_build/bzip2-1.0.8"
printf 'void bz_internal_error(int errcode) { (void)errcode; for (;;) {} }\n' > "${STAGE_DIR}/eco2_inc/bz_glue.c"
BZ2_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DBZ_NO_STDIO -w
  -isystem "${CLANG_RES_INC}" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
  -I"${BZ2_SRC}"
)
for f in blocksort bzlib compress crctable decompress huffman randtable; do
  clang "${BZ2_CFLAGS[@]}" -c "${BZ2_SRC}/${f}.c" -o "${STAGE_DIR}/bz2_obj/${f}.o"
done
clang "${BZ2_CFLAGS[@]}" -c "${STAGE_DIR}/eco2_inc/bz_glue.c" -o "${STAGE_DIR}/bz2_obj/bz_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libbz2.1.0.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libbz2.1.0.dylib" "${STAGE_DIR}/bz2_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libbz2.1.0.dylib" 2>/dev/null || true
echo "  /extra/libbz2.1.0.dylib: $(wc -c < "${EXTRA_STAGE}/libbz2.1.0.dylib") bytes (unmodified upstream bzip2 1.0.8)"

# Unmodified upstream expat 2.4.7 (/usr/lib/libexpat.1.dylib) inside shared cache (#548)
EXPAT_TARBALL="${EXPAT_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/expat-2.4.7.tar.bz2}"
EXPAT_SHA256="e149bdd8b90254c62b3d195da53a09bd531a4d63a963b0d8a5268d48dd2f6a65"
test -f "${EXPAT_TARBALL}" || { echo "[ERROR] expat 2.4.7 tarball missing: ${EXPAT_TARBALL}" >&2; exit 1; }
echo "${EXPAT_SHA256}  ${EXPAT_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/expat_build" "${STAGE_DIR}/expat_obj"
mkdir -p "${STAGE_DIR}/expat_build" "${STAGE_DIR}/expat_obj"
tar -xjf "${EXPAT_TARBALL}" -C "${STAGE_DIR}/expat_build"
EXPAT_SRC="${STAGE_DIR}/expat_build/expat-2.4.7"
cp "${IOS_DIR}/extra/ios18_expat_config.h" "${STAGE_DIR}/eco2_inc/expat_config.h"
EXPAT_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_EXPAT_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/eco2_inc" -I"${IOS_DIR}/extra/ios18_curl_inc"
  -isystem "${IOS_DIR}/extra/ios18_sdk_inc" -I"${EXPAT_SRC}/lib"
)
for f in xmlparse xmlrole xmltok; do
  clang "${EXPAT_CFLAGS[@]}" -c "${EXPAT_SRC}/lib/${f}.c" -o "${STAGE_DIR}/expat_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libexpat.1.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libexpat.1.dylib" "${STAGE_DIR}/expat_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libexpat.1.dylib" 2>/dev/null || true
echo "  /extra/libexpat.1.dylib: $(wc -c < "${EXTRA_STAGE}/libexpat.1.dylib") bytes (unmodified upstream expat 2.4.7)"

# Unmodified upstream json-c 0.15 (/usr/lib/libjson-c.dylib) inside shared cache (#548)
JSONC_TARBALL="${JSONC_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/json-c-0.15-nodoc.tar.gz}"
JSONC_SHA256="99bca4f944b8ced8ae0bbc6310d6a3528ca715e69541793a1ef51f8c5b4b0878"
test -f "${JSONC_TARBALL}" || { echo "[ERROR] json-c 0.15 tarball missing: ${JSONC_TARBALL}" >&2; exit 1; }
echo "${JSONC_SHA256}  ${JSONC_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/jsonc_build" "${STAGE_DIR}/jsonc_obj"
mkdir -p "${STAGE_DIR}/jsonc_build" "${STAGE_DIR}/jsonc_obj"
tar -xzf "${JSONC_TARBALL}" -C "${STAGE_DIR}/jsonc_build"
JSONC_SRC="${STAGE_DIR}/jsonc_build/json-c-0.15"
cp "${IOS_DIR}/extra/ios18_jsonc_config.h" "${STAGE_DIR}/eco2_inc/config.h"
printf '#define JSON_C_HAVE_INTTYPES_H 1\n' > "${STAGE_DIR}/eco2_inc/json_config.h"
JSONC_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/eco2_inc" -I"${IOS_DIR}/extra/ios18_curl_inc"
  -isystem "${IOS_DIR}/extra/ios18_sdk_inc" -I"${JSONC_SRC}"
)
for f in arraylist debug json_c_version json_object json_object_iterator json_pointer json_tokener json_util json_visit linkhash printbuf; do
  clang "${JSONC_CFLAGS[@]}" -c "${JSONC_SRC}/${f}.c" -o "${STAGE_DIR}/jsonc_obj/${f}.o"
done
clang "${JSONC_CFLAGS[@]}" -c "${IOS_DIR}/extra/ios18_eco2_glue.c" -o "${STAGE_DIR}/jsonc_obj/ios18_eco2_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libjson-c.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libjson-c.dylib" "${STAGE_DIR}/jsonc_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libjson-c.dylib" 2>/dev/null || true
echo "  /extra/libjson-c.dylib: $(wc -c < "${EXTRA_STAGE}/libjson-c.dylib") bytes (unmodified upstream json-c 0.15)"

# Unmodified upstream nghttp2 1.44.0 (/usr/lib/libnghttp2.14.dylib) inside shared cache (#549)
NGHTTP2_TARBALL="${NGHTTP2_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/nghttp2-1.44.0.tar.xz}"
NGHTTP2_SHA256="5699473b29941e8dafed10de5c8cb37a3581edf62ba7d04b911ca247d4de3c5d"
test -f "${NGHTTP2_TARBALL}" || { echo "[ERROR] nghttp2 1.44.0 tarball missing: ${NGHTTP2_TARBALL}" >&2; exit 1; }
echo "${NGHTTP2_SHA256}  ${NGHTTP2_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/h2_inc" "${STAGE_DIR}/ng_build" "${STAGE_DIR}/ng_obj"
mkdir -p "${STAGE_DIR}/h2_inc/nghttp2" "${STAGE_DIR}/ng_build" "${STAGE_DIR}/ng_obj"
tar -xJf "${NGHTTP2_TARBALL}" -C "${STAGE_DIR}/ng_build"
NG_SRC="${STAGE_DIR}/ng_build/nghttp2-1.44.0"
sed -e 's/@PACKAGE_VERSION@/1.44.0/g' -e 's/@PACKAGE_VERSION_NUM@/0x012c00/g' \
  "${NG_SRC}/lib/includes/nghttp2/nghttp2ver.h.in" > "${STAGE_DIR}/h2_inc/nghttp2/nghttp2ver.h"
cat > "${STAGE_DIR}/h2_inc/config.h" <<'NGCFG'
#define NGHTTP2_NO_SSIZE_T 0
#define htons(x) __builtin_bswap16((unsigned short)(x))
#define ntohs(x) __builtin_bswap16((unsigned short)(x))
#define htonl(x) __builtin_bswap32((unsigned int)(x))
#define ntohl(x) __builtin_bswap32((unsigned int)(x))
NGCFG
NG_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -DBUILDING_NGHTTP2 -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/h2_inc" -I"${NG_SRC}/lib/includes" -I"${NG_SRC}/lib"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in "${NG_SRC}/lib/"nghttp2_*.c; do
  bn="$(basename "${f}" .c)"
  clang "${NG_CFLAGS[@]}" -c "${f}" -o "${STAGE_DIR}/ng_obj/${bn}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libnghttp2.14.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libnghttp2.14.dylib" "${STAGE_DIR}/ng_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libnghttp2.14.dylib" 2>/dev/null || true
echo "  /extra/libnghttp2.14.dylib: $(wc -c < "${EXTRA_STAGE}/libnghttp2.14.dylib") bytes (unmodified upstream nghttp2 1.44.0)"

# Unmodified upstream zstd 1.5.2 (/usr/lib/libzstd.1.dylib) inside shared cache (#549)
ZSTD_TARBALL="${ZSTD_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/zstd-1.5.2.tar.gz}"
ZSTD_SHA256="7c42d56fac126929a6a85dbc73ff1db2411d04f104fae9bdea51305663a83fd0"
test -f "${ZSTD_TARBALL}" || { echo "[ERROR] zstd 1.5.2 tarball missing: ${ZSTD_TARBALL}" >&2; exit 1; }
echo "${ZSTD_SHA256}  ${ZSTD_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/zstd_build" "${STAGE_DIR}/zstd_obj"
mkdir -p "${STAGE_DIR}/zstd_build" "${STAGE_DIR}/zstd_obj"
tar -xzf "${ZSTD_TARBALL}" -C "${STAGE_DIR}/zstd_build"
ZSTD_SRC="${STAGE_DIR}/zstd_build/zstd-1.5.2/lib"
ZSTD_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w
  -DZSTD_DISABLE_ASM -DZSTD_LEGACY_SUPPORT=0 -DHUF_FORCE_DECOMPRESS_X1 -DZSTD_FORCE_DECOMPRESS_SEQUENCES_SHORT
  -isystem "${CLANG_RES_INC}" -I"${ZSTD_SRC}" -I"${ZSTD_SRC}/common"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in "${ZSTD_SRC}/common/"*.c "${ZSTD_SRC}/compress/"*.c "${ZSTD_SRC}/decompress/"*.c; do
  bn="$(basename "${f}" .c)"
  case "${bn}" in pool|threading|zstdmt_compress) continue ;; esac
  clang "${ZSTD_CFLAGS[@]}" -c "${f}" -o "${STAGE_DIR}/zstd_obj/${bn}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libzstd.1.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libzstd.1.dylib" "${STAGE_DIR}/zstd_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libzstd.1.dylib" 2>/dev/null || true
echo "  /extra/libzstd.1.dylib: $(wc -c < "${EXTRA_STAGE}/libzstd.1.dylib") bytes (unmodified upstream zstd 1.5.2)"

# Unmodified upstream pcre 8.45 (/usr/lib/libpcre.1.dylib) inside shared cache (#549)
PCRE_TARBALL="${PCRE_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/pcre-8.45.tar.bz2}"
PCRE_SHA256="4dae6fdcd2bb0bb6c37b5f97c33c2be954da743985369cddac3546e3218bffb8"
test -f "${PCRE_TARBALL}" || { echo "[ERROR] pcre 8.45 tarball missing: ${PCRE_TARBALL}" >&2; exit 1; }
echo "${PCRE_SHA256}  ${PCRE_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/pcre_build" "${STAGE_DIR}/pcre_obj" "${STAGE_DIR}/pcre_inc"
mkdir -p "${STAGE_DIR}/pcre_build" "${STAGE_DIR}/pcre_obj" "${STAGE_DIR}/pcre_inc"
tar -xjf "${PCRE_TARBALL}" -C "${STAGE_DIR}/pcre_build"
PCRE_SRC="${STAGE_DIR}/pcre_build/pcre-8.45"
cp "${PCRE_SRC}/pcre.h.generic" "${STAGE_DIR}/pcre_inc/pcre.h"
cp "${PCRE_SRC}/pcre_chartables.c.dist" "${STAGE_DIR}/pcre_inc/pcre_chartables.c"
cat > "${STAGE_DIR}/pcre_inc/config.h" <<'PCCFG'
#define HAVE_STDINT_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STRING_H 1
#define HAVE_MEMMOVE 1
#define HAVE_STRERROR 1
#define LINK_SIZE 2
#define MATCH_LIMIT 10000000
#define MATCH_LIMIT_RECURSION 10000000
#define NEWLINE 10
#define MAX_NAME_SIZE 32
#define MAX_NAME_COUNT 10000
#define PARENS_NEST_LIMIT 250
#define POSIX_MALLOC_THRESHOLD 10
#define PCRE_STATIC 0
#define SUPPORT_PCRE8 1
PCCFG
PCRE_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/pcre_inc" -I"${PCRE_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in pcre_byte_order pcre_compile pcre_config pcre_dfa_exec pcre_exec pcre_fullinfo pcre_get pcre_globals pcre_maketables pcre_newline pcre_ord2utf8 pcre_refcount pcre_string_utils pcre_study pcre_tables pcre_ucd pcre_valid_utf8 pcre_version pcre_xclass pcreposix; do
  clang "${PCRE_CFLAGS[@]}" -c "${PCRE_SRC}/${f}.c" -o "${STAGE_DIR}/pcre_obj/${f}.o"
done
clang "${PCRE_CFLAGS[@]}" -c "${STAGE_DIR}/pcre_inc/pcre_chartables.c" -o "${STAGE_DIR}/pcre_obj/pcre_chartables.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libpcre.1.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libpcre.1.dylib" "${STAGE_DIR}/pcre_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libpcre.1.dylib" 2>/dev/null || true
echo "  /extra/libpcre.1.dylib: $(wc -c < "${EXTRA_STAGE}/libpcre.1.dylib") bytes (unmodified upstream pcre 8.45 + pcreposix)"

# Unmodified upstream yaml 0.2.5 (/usr/lib/libyaml-0.2.dylib) inside shared cache (#550)
YAML_TARBALL="${YAML_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/yaml-0.2.5.tar.gz}"
YAML_SHA256="c642ae9b75fee120b2d96c712538bd2cf283228d2337df2cf2988e3c02678ef4"
test -f "${YAML_TARBALL}" || { echo "[ERROR] yaml 0.2.5 tarball missing: ${YAML_TARBALL}" >&2; exit 1; }
echo "${YAML_SHA256}  ${YAML_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/yaml_build" "${STAGE_DIR}/yaml_obj" "${STAGE_DIR}/yaml_inc"
mkdir -p "${STAGE_DIR}/yaml_build" "${STAGE_DIR}/yaml_obj" "${STAGE_DIR}/yaml_inc"
tar -xzf "${YAML_TARBALL}" -C "${STAGE_DIR}/yaml_build"
YAML_SRC="${STAGE_DIR}/yaml_build/yaml-0.2.5"
cat > "${STAGE_DIR}/yaml_inc/config.h" <<'YCFG'
#define YAML_VERSION_MAJOR 0
#define YAML_VERSION_MINOR 2
#define YAML_VERSION_PATCH 5
#define YAML_VERSION_STRING "0.2.5"
#define HAVE_CONFIG_H 1
YCFG
YAML_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/yaml_inc" -I"${YAML_SRC}/include" -I"${YAML_SRC}/src"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in api dumper emitter loader parser reader scanner writer; do
  clang "${YAML_CFLAGS[@]}" -c "${YAML_SRC}/src/${f}.c" -o "${STAGE_DIR}/yaml_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libyaml-0.2.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libyaml-0.2.dylib" "${STAGE_DIR}/yaml_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libyaml-0.2.dylib" 2>/dev/null || true
echo "  /extra/libyaml-0.2.dylib: $(wc -c < "${EXTRA_STAGE}/libyaml-0.2.dylib") bytes (unmodified upstream yaml 0.2.5)"

# Unmodified upstream xz 5.2.5 (/usr/lib/liblzma.5.dylib) inside shared cache (#550)
XZ_TARBALL="${XZ_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/xz-5.2.5.tar.bz2}"
XZ_SHA256="5117f930900b341493827d63aa910ff5e011e0b994197c3b71c08a20228a42df"
test -f "${XZ_TARBALL}" || { echo "[ERROR] xz 5.2.5 tarball missing: ${XZ_TARBALL}" >&2; exit 1; }
echo "${XZ_SHA256}  ${XZ_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/xz_build" "${STAGE_DIR}/xz_obj" "${STAGE_DIR}/xz_inc"
mkdir -p "${STAGE_DIR}/xz_build" "${STAGE_DIR}/xz_obj" "${STAGE_DIR}/xz_inc"
tar -xjf "${XZ_TARBALL}" -C "${STAGE_DIR}/xz_build"
XZ_SRC="${STAGE_DIR}/xz_build/xz-5.2.5/src"
echo '#include <string.h>' > "${STAGE_DIR}/xz_inc/memory.h"
cat > "${STAGE_DIR}/xz_inc/config.h" <<'XCFG'
#define HAVE_INTTYPES_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDBOOL_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STRING_H 1
#define HAVE_STDLIB_H 1
#define HAVE_MEMORY_H 1
#define HAVE_ENCODER_LZMA2 1
#define HAVE_DECODER_LZMA2 1
#define HAVE_ENCODER_LZMA1 1
#define HAVE_DECODER_LZMA1 1
#define HAVE_CHECK_CRC32 1
#define HAVE_CHECK_CRC64 1
#define HAVE_CHECK_SHA256 1
#define HAVE_MF_HC3 1
#define HAVE_MF_HC4 1
#define HAVE_MF_BT2 1
#define HAVE_MF_BT3 1
#define HAVE_MF_BT4 1
#define TUKLIB_FAST_UNALIGNED_ACCESS 1
#define ASSUME_RAM 128
#define PACKAGE_NAME "XZ Utils"
#define PACKAGE_VERSION "5.2.5"
#define PACKAGE_BUGREPORT "noreply"
XCFG
cat > "${STAGE_DIR}/xz_inc/mythread.h" <<'XMT'
#ifndef MYTHREAD_H
#define MYTHREAD_H
#include "sysdefs.h"
#include <errno.h>
typedef int mythread_mutex;
#define MYTHREAD_MUTEX_INITIALIZER 0
#define mythread_once(func) do { static unsigned char once_ = 0; if (!once_) { (func)(); once_ = 1; } } while (0)
#define mythread_mutex_init(m) 0
#define mythread_mutex_destroy(m) ((void)0)
#define mythread_mutex_lock(m) ((void)0)
#define mythread_mutex_unlock(m) ((void)0)
#define mythread_sync(mutex) for (int mythread_i_ = 0; mythread_i_ < 1; mythread_i_++)
#endif
XMT
XZ_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -DTUKLIB_SYMBOL_PREFIX=lzma_ -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/xz_inc" -I"${XZ_SRC}/common" -I"${XZ_SRC}/liblzma/api"
  -I"${XZ_SRC}/liblzma/common" -I"${XZ_SRC}/liblzma/check" -I"${XZ_SRC}/liblzma/lz"
  -I"${XZ_SRC}/liblzma/rangecoder" -I"${XZ_SRC}/liblzma/lzma" -I"${XZ_SRC}/liblzma/delta" -I"${XZ_SRC}/liblzma/simple"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in common/common.c common/block_util.c common/easy_preset.c \
  common/filter_common.c common/index.c common/stream_flags_common.c common/vli_size.c \
  common/alone_encoder.c common/block_buffer_encoder.c common/block_encoder.c \
  common/block_header_encoder.c common/easy_buffer_encoder.c common/easy_encoder.c \
  common/easy_encoder_memusage.c common/filter_buffer_encoder.c common/filter_encoder.c \
  common/filter_flags_encoder.c common/index_encoder.c common/stream_buffer_encoder.c \
  common/stream_encoder.c common/stream_flags_encoder.c common/vli_encoder.c \
  common/alone_decoder.c common/auto_decoder.c common/block_buffer_decoder.c \
  common/block_decoder.c common/block_header_decoder.c common/easy_decoder_memusage.c \
  common/filter_buffer_decoder.c common/filter_decoder.c common/filter_flags_decoder.c \
  common/index_decoder.c common/index_hash.c common/stream_buffer_decoder.c \
  common/stream_decoder.c common/stream_flags_decoder.c common/vli_decoder.c \
  check/check.c check/crc32_table.c check/crc32_fast.c check/crc64_table.c check/crc64_fast.c check/sha256.c \
  lz/lz_encoder.c lz/lz_encoder_mf.c lz/lz_decoder.c \
  lzma/lzma_encoder_presets.c lzma/lzma_encoder.c lzma/lzma_encoder_optimum_fast.c \
  lzma/lzma_encoder_optimum_normal.c lzma/fastpos_table.c lzma/lzma_decoder.c \
  lzma/lzma2_encoder.c lzma/lzma2_decoder.c rangecoder/price_table.c; do
  bn="$(basename "${f}" .c)"
  clang "${XZ_CFLAGS[@]}" -c "${XZ_SRC}/liblzma/${f}" -o "${STAGE_DIR}/xz_obj/${bn}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/liblzma.5.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/liblzma.5.dylib" "${STAGE_DIR}/xz_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/liblzma.5.dylib" 2>/dev/null || true
echo "  /extra/liblzma.5.dylib: $(wc -c < "${EXTRA_STAGE}/liblzma.5.dylib") bytes (unmodified upstream xz 5.2.5)"

# Unmodified upstream libsodium 1.0.18 (/usr/lib/libsodium.23.dylib) inside shared cache (#550)
SOD_TARBALL="${SOD_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/libsodium-1.0.18-2022-02-27-2e9b4c47.tar.xz}"
SOD_SHA256="7bec6dcc5f5591db34b103efff6989feea573b63913c6ce400db1c583c475554"
test -f "${SOD_TARBALL}" || { echo "[ERROR] libsodium 1.0.18 tarball missing: ${SOD_TARBALL}" >&2; exit 1; }
echo "${SOD_SHA256}  ${SOD_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/sod_build" "${STAGE_DIR}/sod_obj" "${STAGE_DIR}/sod_inc"
mkdir -p "${STAGE_DIR}/sod_build" "${STAGE_DIR}/sod_obj" "${STAGE_DIR}/sod_inc/sodium"
tar -xJf "${SOD_TARBALL}" -C "${STAGE_DIR}/sod_build"
SOD_SRC="${STAGE_DIR}/sod_build/libsodium-1.0.18-2022-02-27-2e9b4c47/src/libsodium"
sed -e 's/@VERSION@/1.0.18/g' -e 's/@SODIUM_LIBRARY_VERSION_MAJOR@/10/g' -e 's/@SODIUM_LIBRARY_VERSION_MINOR@/3/g' \
  -e 's/@SODIUM_LIBRARY_MINIMAL_DEF@//g' "${SOD_SRC}/include/sodium/version.h.in" > "${STAGE_DIR}/sod_inc/sodium/version.h"
cat > "${STAGE_DIR}/sod_inc/config.h" <<'SCFG'
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_INTTYPES_H 1
#define NATIVE_LITTLE_ENDIAN 1
#define CONFIGURED 1
SCFG
cat > "${STAGE_DIR}/sod_inc/sod_glue.c" <<'SGLUE'
#include <stddef.h>
#include "runtime.h"
extern int getentropy(void *buf, size_t buflen);
int _sodium_runtime_get_cpu_features(void) { return 0; }
int sodium_runtime_has_neon(void) { return 0; }
int sodium_runtime_has_sse2(void) { return 0; }
int sodium_runtime_has_sse3(void) { return 0; }
int sodium_runtime_has_ssse3(void) { return 0; }
int sodium_runtime_has_sse41(void) { return 0; }
int sodium_runtime_has_avx(void) { return 0; }
int sodium_runtime_has_avx2(void) { return 0; }
int sodium_runtime_has_avx512f(void) { return 0; }
int sodium_runtime_has_pclmul(void) { return 0; }
int sodium_runtime_has_aesni(void) { return 0; }
int sodium_runtime_has_rdrand(void) { return 0; }
int _crypto_pwhash_argon2_pick_best_implementation(void) { return 0; }
void randombytes_stir(void) {}
void randombytes_buf(void *buf, size_t size) {
	unsigned char *p = (unsigned char *)buf;
	while (size > 0u) {
		size_t chunk = (size > 256u) ? 256u : size;
		(void)getentropy(p, chunk);
		p += chunk; size -= chunk;
	}
}
SGLUE
SOD_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -DNATIVE_LITTLE_ENDIAN -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/sod_inc" -I"${STAGE_DIR}/sod_inc/sodium" -I"${SOD_SRC}/include" -I"${SOD_SRC}/include/sodium"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in sodium/utils.c sodium/codecs.c sodium/core.c sodium/version.c \
  crypto_verify/sodium/verify.c \
  crypto_hash/sha256/hash_sha256.c crypto_hash/sha256/cp/hash_sha256_cp.c \
  crypto_hash/sha512/hash_sha512.c crypto_hash/sha512/cp/hash_sha512_cp.c \
  crypto_generichash/blake2b/generichash_blake2.c \
  crypto_generichash/blake2b/ref/blake2b-ref.c \
  crypto_generichash/blake2b/ref/blake2b-compress-ref.c \
  crypto_generichash/blake2b/ref/generichash_blake2b.c \
  crypto_onetimeauth/poly1305/onetimeauth_poly1305.c \
  crypto_onetimeauth/poly1305/donna/poly1305_donna.c \
  crypto_stream/chacha20/stream_chacha20.c \
  crypto_stream/chacha20/ref/chacha20_ref.c \
  crypto_stream/salsa20/stream_salsa20.c \
  crypto_stream/salsa20/ref/salsa20_ref.c \
  crypto_core/hchacha20/core_hchacha20.c \
  crypto_core/hsalsa20/core_hsalsa20.c crypto_core/hsalsa20/ref2/core_hsalsa20_ref2.c \
  crypto_core/salsa/ref/core_salsa_ref.c \
  crypto_aead/chacha20poly1305/sodium/aead_chacha20poly1305.c \
  crypto_aead/xchacha20poly1305/sodium/aead_xchacha20poly1305.c \
  crypto_scalarmult/curve25519/scalarmult_curve25519.c \
  crypto_scalarmult/curve25519/ref10/x25519_ref10.c \
  crypto_core/ed25519/ref10/ed25519_ref10.c \
  crypto_sign/ed25519/sign_ed25519.c \
  crypto_sign/ed25519/ref10/open.c crypto_sign/ed25519/ref10/sign.c \
  crypto_sign/ed25519/ref10/keypair.c \
  crypto_auth/hmacsha256/auth_hmacsha256.c \
  crypto_kdf/crypto_kdf.c crypto_kdf/blake2b/kdf_blake2b.c; do
  bn="${f//\//_}"
  clang "${SOD_CFLAGS[@]}" -c "${SOD_SRC}/${f}" -o "${STAGE_DIR}/sod_obj/${bn}.o"
done
clang "${SOD_CFLAGS[@]}" -c "${STAGE_DIR}/sod_inc/sod_glue.c" -o "${STAGE_DIR}/sod_obj/sod_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libsodium.23.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libsodium.23.dylib" "${STAGE_DIR}/sod_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libsodium.23.dylib" 2>/dev/null || true
echo "  /extra/libsodium.23.dylib: $(wc -c < "${EXTRA_STAGE}/libsodium.23.dylib") bytes (unmodified upstream libsodium 1.0.18)"

# Unmodified upstream ucode 2021-10-25 (/usr/lib/libucode.dylib) linking libjson-c + libpcre inside shared cache (#550)
UC_TARBALL="${UC_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/ucode-2021-10-25-a7976c28.tar.xz}"
UC_SHA256="6bc3ddeef41d68fd96894957356472e576c625fcf7277cbb36aa464b8d3c274d"
test -f "${UC_TARBALL}" || { echo "[ERROR] ucode tarball missing: ${UC_TARBALL}" >&2; exit 1; }
echo "${UC_SHA256}  ${UC_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/uc_build" "${STAGE_DIR}/uc_obj" "${STAGE_DIR}/uc_inc"
mkdir -p "${STAGE_DIR}/uc_build" "${STAGE_DIR}/uc_obj" "${STAGE_DIR}/uc_inc"
tar -xJf "${UC_TARBALL}" -C "${STAGE_DIR}/uc_build"
UC_SRC="${STAGE_DIR}/uc_build/ucode-2021-10-25-a7976c28"
ln -s "${JSONC_SRC}" "${STAGE_DIR}/uc_inc/json-c"
echo '#include <pcreposix.h>' > "${STAGE_DIR}/uc_inc/regex.h"
printf '#define assert(x) ((void)0)\n' > "${STAGE_DIR}/uc_inc/assert.h"
cat > "${STAGE_DIR}/uc_inc/endian.h" <<'UCEND'
#define htobe64(x) __builtin_bswap64(x)
#define be64toh(x) __builtin_bswap64(x)
#define htobe32(x) __builtin_bswap32(x)
#define be32toh(x) __builtin_bswap32(x)
#define htole32(x) (x)
#define le32toh(x) (x)
#define htole64(x) (x)
#define le64toh(x) (x)
UCEND
cat > "${STAGE_DIR}/uc_inc/uc_compat.h" <<'UCCMP'
#ifndef UC_COMPAT_H
#define UC_COMPAT_H
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
typedef long ssize_t;
#ifndef NAN
#define NAN __builtin_nanf("")
#endif
#ifndef INFINITY
#define INFINITY __builtin_inf()
#endif
#ifndef isnan
#define isnan(x) __builtin_isnan(x)
#endif
#ifndef isinf
#define isinf(x) __builtin_isinf(x)
#endif
#ifndef isfinite
#define isfinite(x) __builtin_isfinite(x)
#endif
#define llabs(x) __builtin_llabs(x)
long long strtoll(const char *nptr, char **endptr, int base);
int vasprintf(char **ret, const char *fmt, va_list ap);
int asprintf(char **ret, const char *fmt, ...);
FILE *fmemopen(void *buf, size_t size, const char *mode);
#endif
UCCMP
cat > "${STAGE_DIR}/uc_inc/uc_glue.c" <<'UCGLUE'
#include <stdio.h>
#include <stddef.h>
extern int sys_open(const char *path, int flags, int mode);
extern long sys_write(int fd, const void *buf, size_t n);
extern int sys_close(int fd);
extern int sys_unlink(const char *path);
FILE *fmemopen(void *buf, size_t size, const char *mode) {
	(void)mode;
	if (!buf && size > 0u) return NULL;
	static const char p[] = "/tmp/.uc_fmem";
	int fd = sys_open(p, 0x601, 0644);
	if (fd < 0) return NULL;
	if (size > 0u) (void)sys_write(fd, buf, size);
	(void)sys_close(fd);
	FILE *fp = fopen(p, "rb");
	(void)sys_unlink(p);
	return fp;
}
int uc_source_context_format(void *buf, void *src, size_t off, int compact) {
	(void)buf; (void)src; (void)off; (void)compact;
	return 0;
}
int uc_error_context_format(void *buf, void *src, void *stacktrace, size_t off) {
	(void)buf; (void)src; (void)stacktrace; (void)off;
	return 0;
}
UCGLUE
UC_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DLIB_SEARCH_PATH='"/extra"' -include "${STAGE_DIR}/uc_inc/uc_compat.h"
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/uc_inc" -I"${UC_SRC}/include" -I"${STAGE_DIR}/eco2_inc"
  -I"${STAGE_DIR}/pcre_inc" -I"${PCRE_SRC}" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in chunk compiler lexer source types vallist vm; do
  clang "${UC_CFLAGS[@]}" -c "${UC_SRC}/${f}.c" -o "${STAGE_DIR}/uc_obj/${f}.o"
done
clang "${UC_CFLAGS[@]}" -c "${STAGE_DIR}/uc_inc/uc_glue.c" -o "${STAGE_DIR}/uc_obj/uc_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libucode.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libucode.dylib" "${STAGE_DIR}/uc_obj/"*.o \
  "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libpcre.1.dylib" "${EXTRA_STAGE}/libSystem64.dylib"
strip -x "${EXTRA_STAGE}/libucode.dylib" 2>/dev/null || true
echo "  /extra/libucode.dylib: $(wc -c < "${EXTRA_STAGE}/libucode.dylib") bytes (unmodified upstream ucode -> libjson-c + libpcre)"

# Unmodified upstream libmd 1.1.0 (/usr/lib/libmd.0.dylib) inside shared cache (#551)
LIBMD_TARBALL="${LIBMD_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/libmd-1.1.0.tar.xz}"
LIBMD_SHA256="1bd6aa42275313af3141c7cf2e5b964e8b1fd488025caf2f971f43b00776b332"
test -f "${LIBMD_TARBALL}" || { echo "[ERROR] libmd 1.1.0 tarball missing: ${LIBMD_TARBALL}" >&2; exit 1; }
echo "${LIBMD_SHA256}  ${LIBMD_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/md_build" "${STAGE_DIR}/md_obj" "${STAGE_DIR}/md_inc"
mkdir -p "${STAGE_DIR}/md_build" "${STAGE_DIR}/md_obj" "${STAGE_DIR}/md_inc"
tar -xJf "${LIBMD_TARBALL}" -C "${STAGE_DIR}/md_build"
MD_SRC="${STAGE_DIR}/md_build/libmd-1.1.0"
cat > "${STAGE_DIR}/md_inc/config.h" <<'MDCFG'
#define HAVE_STDINT_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_TYPES_H 1
#define LIBMD_BIG_ENDIAN 0
MDCFG
MD_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/md_inc" -I"${MD_SRC}/include" -I"${MD_SRC}/src"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in md2 md4 md5 rmd160 sha1 sha2; do
  clang "${MD_CFLAGS[@]}" -c "${MD_SRC}/src/${f}.c" -o "${STAGE_DIR}/md_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libmd.0.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libmd.0.dylib" "${STAGE_DIR}/md_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libmd.0.dylib" 2>/dev/null || true
echo "  /extra/libmd.0.dylib: $(wc -c < "${EXTRA_STAGE}/libmd.0.dylib") bytes (unmodified upstream libmd 1.1.0)"

# Unmodified upstream jansson 2.13.1 (/usr/lib/libjansson.4.dylib) inside shared cache (#551)
JAN_TARBALL="${JAN_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/jansson-2.13.1.tar.bz2}"
JAN_SHA256="ee90a0f879d2b7b7159124ff22b937a2a9a8c36d3bb65d1da7dd3f04370a10bd"
test -f "${JAN_TARBALL}" || { echo "[ERROR] jansson 2.13.1 tarball missing: ${JAN_TARBALL}" >&2; exit 1; }
echo "${JAN_SHA256}  ${JAN_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/jan_build" "${STAGE_DIR}/jan_obj" "${STAGE_DIR}/jan_inc"
mkdir -p "${STAGE_DIR}/jan_build" "${STAGE_DIR}/jan_obj" "${STAGE_DIR}/jan_inc"
tar -xjf "${JAN_TARBALL}" -C "${STAGE_DIR}/jan_build"
JAN_SRC="${STAGE_DIR}/jan_build/jansson-2.13.1"
cat > "${STAGE_DIR}/jan_inc/jansson_config.h" <<'JCFG'
#ifndef JANSSON_CONFIG_H
#define JANSSON_CONFIG_H
#define JSON_INLINE inline
#define JSON_INTEGER_IS_LONG_LONG 1
#define JSON_HAVE_LOCALECONV 1
#define JSON_HAVE_ATOMIC_BUILTINS 1
#define JSON_HAVE_SYNC_BUILTINS 1
#define JANSSON_THREAD_SAFE 0
#endif
JCFG
cat > "${STAGE_DIR}/jan_inc/jansson_private_config.h" <<'JPCFG'
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LOCALE_H 1
#define HAVE_STRTOLL 1
#define HAVE_STRTOUL 1
#define HAVE_SNPRINTF 1
#define HAVE_VSNPRINTF 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_GETPID 1
#define INITIAL_HASHTABLE_ORDER 3
#define JSON_PARSER_MAX_DEPTH 2048
long long strtoll(const char *nptr, char **endptr, int base);
JPCFG
cat > "${STAGE_DIR}/jan_inc/sched.h" <<'JSCH'
static inline int sched_yield(void) { return 0; }
JSCH
cat > "${STAGE_DIR}/jan_inc/jan_glue.c" <<'JGLUE'
#include <sys/time.h>
#include <sys/types.h>
extern int sys_gettimeofday(long long tv[2]);
extern int sys_getpid(void);
extern long sys_read(int fd, void *b, size_t n);
extern long sys_write(int fd, const void *b, size_t n);
int gettimeofday(struct timeval *tv, void *tz) {
	(void)tz;
	if (!tv) return 0;
	long long raw[2] = { 0, 0 };
	int r = sys_gettimeofday(raw);
	tv->tv_sec = (long)raw[0];
	tv->tv_usec = (int)raw[1];
	return r;
}
pid_t getpid(void) { return (pid_t)sys_getpid(); }
ssize_t read(int fd, void *b, size_t n) { return sys_read(fd, b, n); }
ssize_t write(int fd, const void *b, size_t n) { return sys_write(fd, b, n); }
JGLUE
JAN_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/jan_inc" -I"${JAN_SRC}/src"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in dump error hashtable hashtable_seed load memory pack_unpack strbuffer strconv utf value version; do
  clang "${JAN_CFLAGS[@]}" -c "${JAN_SRC}/src/${f}.c" -o "${STAGE_DIR}/jan_obj/${f}.o"
done
clang "${JAN_CFLAGS[@]}" -c "${STAGE_DIR}/jan_inc/jan_glue.c" -o "${STAGE_DIR}/jan_obj/jan_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libjansson.4.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libjansson.4.dylib" "${STAGE_DIR}/jan_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libjansson.4.dylib" 2>/dev/null || true
echo "  /extra/libjansson.4.dylib: $(wc -c < "${EXTRA_STAGE}/libjansson.4.dylib") bytes (unmodified upstream jansson 2.13.1)"

# Unmodified upstream libev 4.33 (/usr/lib/libev.4.dylib, EVBACKEND_KQUEUE) inside shared cache (#551)
EV_TARBALL="${EV_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/libev-4.33.tar.gz}"
EV_SHA256="507eb7b8d1015fbec5b935f34ebed15bf346bed04a11ab82b8eee848c4205aea"
test -f "${EV_TARBALL}" || { echo "[ERROR] libev 4.33 tarball missing: ${EV_TARBALL}" >&2; exit 1; }
echo "${EV_SHA256}  ${EV_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/ev_build" "${STAGE_DIR}/ev_obj" "${STAGE_DIR}/ev_inc"
mkdir -p "${STAGE_DIR}/ev_build" "${STAGE_DIR}/ev_obj" "${STAGE_DIR}/ev_inc/sys"
tar -xzf "${EV_TARBALL}" -C "${STAGE_DIR}/ev_build"
EV_SRC="${STAGE_DIR}/ev_build/libev-4.33"
cat > "${STAGE_DIR}/ev_inc/sys/event.h" <<'EVHDR'
#ifndef _SYS_EVENT_H
#define _SYS_EVENT_H
#include <stdint.h>
#include <sys/types.h>
#include <time.h>
#define EVFILT_READ   (-1)
#define EVFILT_WRITE  (-2)
#define EV_ADD        0x0001
#define EV_DELETE     0x0002
#define EV_ENABLE     0x0004
#define EV_DISABLE    0x0008
#define EV_ONESHOT    0x0010
#define EV_CLEAR      0x0020
#define EV_ERROR      0x4000
struct kevent {
	uintptr_t ident;
	int16_t   filter;
	uint16_t  flags;
	uint32_t  fflags;
	intptr_t  data;
	void     *udata;
};
#define EV_SET(kevp, a, b, c, d, e, f) do { \
	struct kevent *kevp_ = (kevp); \
	kevp_->ident = (uintptr_t)(a); kevp_->filter = (int16_t)(b); \
	kevp_->flags = (uint16_t)(c); kevp_->fflags = (uint32_t)(d); \
	kevp_->data = (intptr_t)(e); kevp_->udata = (void *)(f); \
} while (0)
int kqueue(void);
int kevent(int kq, const struct kevent *changelist, int nchanges,
           struct kevent *eventlist, int nevents, const struct timespec *timeout);
#endif
EVHDR
: > "${STAGE_DIR}/ev_inc/sys/wait.h"
cat > "${STAGE_DIR}/ev_inc/ev_compat.h" <<'EVCMP'
#ifndef EV_COMPAT_H
#define EV_COMPAT_H
typedef unsigned int sigset_t;
static inline int getgid(void) { return 0; }
static inline int getegid(void) { return 0; }
static inline void perror(const char *s) { (void)s; }
#endif
EVCMP
cat > "${STAGE_DIR}/ev_inc/ev_glue.c" <<'EVGLUE'
#include <sys/types.h>
#include <sys/event.h>
#include <sys/time.h>
extern int sys_kqueue(void);
extern int sys_kevent(int kq, const void *cl, int nch, void *el, int nev, const void *ts);
extern int sys_pipe(int fds[2]);
extern long sys_read(int fd, void *b, size_t n);
extern long sys_write(int fd, const void *b, size_t n);
extern int sys_close(int fd);
extern int sys_getpid(void);
extern int sys_gettimeofday(long long tv[2]);
int kqueue(void) { return sys_kqueue(); }
int kevent(int kq, const struct kevent *cl, int nch, struct kevent *el, int nev, const struct timespec *ts) {
	return sys_kevent(kq, cl, nch, el, nev, ts);
}
int pipe(int fds[2]) { return sys_pipe(fds); }
ssize_t read(int fd, void *b, size_t n) { return sys_read(fd, b, n); }
ssize_t write(int fd, const void *b, size_t n) { return sys_write(fd, b, n); }
int close(int fd) { return sys_close(fd); }
pid_t getpid(void) { return (pid_t)sys_getpid(); }
uid_t getuid(void) { return 0u; }
uid_t geteuid(void) { return 0u; }
int gettimeofday(struct timeval *tv, void *tz) {
	(void)tz;
	if (!tv) return 0;
	long long raw[2] = { 0, 0 };
	int r = sys_gettimeofday(raw);
	tv->tv_sec = (long)raw[0];
	tv->tv_usec = (int)raw[1];
	return r;
}
EVGLUE
EV_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -include "${STAGE_DIR}/ev_inc/ev_compat.h"
  -DEV_STANDALONE=1 -DEV_USE_KQUEUE=1 -DEV_USE_POLL=0 -DEV_USE_SELECT=0 -DEV_USE_EPOLL=0
  -DEV_USE_PORT=0 -DEV_USE_LINUXAIO=0 -DEV_USE_IOURING=0 -DEV_USE_EVENTFD=0 -DEV_USE_INOTIFY=0
  -DEV_USE_SIGNALFD=0 -DEV_USE_TIMERFD=0 -DEV_USE_CLOCK_SYSCALL=0 -DEV_USE_REALTIME=0
  -DEV_USE_MONOTONIC=0 -DEV_USE_NANOSLEEP=0 -DEV_MULTIPLICITY=1 -DEV_FEATURE_BACKENDS=1
  -DEV_NO_THREADS=1 -DEV_SIGNAL_ENABLE=0 -DEV_CHILD_ENABLE=0 -DEV_STAT_ENABLE=0
  -DEV_FORK_ENABLE=0 -DEV_ASYNC_ENABLE=0 -DEV_EMBED_ENABLE=0 -DEV_VERIFY=0
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/ev_inc" -I"${EV_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
clang "${EV_CFLAGS[@]}" -c "${EV_SRC}/ev.c" -o "${STAGE_DIR}/ev_obj/ev.o"
clang "${EV_CFLAGS[@]}" -c "${STAGE_DIR}/ev_inc/ev_glue.c" -o "${STAGE_DIR}/ev_obj/ev_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libev.4.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libev.4.dylib" "${STAGE_DIR}/ev_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libev.4.dylib" 2>/dev/null || true
echo "  /extra/libev.4.dylib: $(wc -c < "${EXTRA_STAGE}/libev.4.dylib") bytes (unmodified upstream libev 4.33 EVBACKEND_KQUEUE)"

# Unmodified upstream libubox 2021-08-19 (/usr/lib/libubox.dylib) linking libjson-c inside shared cache (#551)
UBOX_TARBALL="${UBOX_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/libubox-2021-08-19-d716ac4b.tar.xz}"
UBOX_SHA256="1cdb91ac0ee925f133ee9f70eac131a99def312fe7cf0aed44df84eb1762e30b"
test -f "${UBOX_TARBALL}" || { echo "[ERROR] libubox tarball missing: ${UBOX_TARBALL}" >&2; exit 1; }
echo "${UBOX_SHA256}  ${UBOX_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/ubox_build" "${STAGE_DIR}/ubox_obj" "${STAGE_DIR}/ubox_inc"
mkdir -p "${STAGE_DIR}/ubox_build" "${STAGE_DIR}/ubox_obj" "${STAGE_DIR}/ubox_inc/sys" "${STAGE_DIR}/ubox_inc/machine"
tar -xJf "${UBOX_TARBALL}" -C "${STAGE_DIR}/ubox_build"
UBOX_SRC="${STAGE_DIR}/ubox_build/libubox-2021-08-19-d716ac4b"
ln -s "${UBOX_SRC}" "${STAGE_DIR}/ubox_inc/libubox"
cat > "${STAGE_DIR}/ubox_inc/machine/endian.h" <<'UBEND'
#ifndef _MACHINE_ENDIAN_H
#define _MACHINE_ENDIAN_H
#ifndef LITTLE_ENDIAN
#define LITTLE_ENDIAN 1234
#define BIG_ENDIAN    4321
#define BYTE_ORDER    LITTLE_ENDIAN
#endif
#define __LITTLE_ENDIAN LITTLE_ENDIAN
#define __BIG_ENDIAN    BIG_ENDIAN
#define __BYTE_ORDER    BYTE_ORDER
#endif
UBEND
echo '#include <machine/endian.h>' > "${STAGE_DIR}/ubox_inc/machine/byte_order.h"
echo '#define assert(x) ((void)0)' > "${STAGE_DIR}/ubox_inc/assert.h"
cat > "${STAGE_DIR}/ubox_inc/sys/mman.h" <<'UBMM'
#define PROT_NONE  0
#define PROT_READ  1
#define PROT_WRITE 2
#define MAP_SHARED 1
#define MAP_PRIVATE 2
#define MAP_FIXED  0x0010
#define MAP_ANON   0x1000
#define MAP_FAILED ((void *)-1)
static inline void *mmap(void *a, unsigned long l, int p, int f, int fd, long o) { (void)a;(void)l;(void)p;(void)f;(void)fd;(void)o; return MAP_FAILED; }
static inline int munmap(void *a, unsigned long l) { (void)a;(void)l; return 0; }
UBMM
cat > "${STAGE_DIR}/ubox_inc/ubox_compat.h" <<'UBCMP'
#ifndef UBOX_COMPAT_H
#define UBOX_COMPAT_H
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned char u_char;
#ifndef alloca
#define alloca __builtin_alloca
#endif
#ifndef _SC_PAGESIZE
#define _SC_PAGESIZE 29
#define EEXIST 17
static inline long sysconf(int name) { return (name == _SC_PAGESIZE) ? 4096L : -1L; }
static inline int ftruncate(int fd, long long len) { (void)fd;(void)len; return -1; }
static inline int mkdir(const char *p, unsigned int m) { (void)p;(void)m; return -1; }
static inline int mkstemp(char *t) { (void)t; return -1; }
#endif
#ifndef htobe32
#define htobe32(x) __builtin_bswap32(x)
#define be32toh(x) __builtin_bswap32(x)
#define htobe64(x) __builtin_bswap64(x)
#define be64toh(x) __builtin_bswap64(x)
#define htobe16(x) __builtin_bswap16(x)
#define be16toh(x) __builtin_bswap16(x)
#define htole32(x) (x)
#define le32toh(x) (x)
#define htole64(x) (x)
#define le64toh(x) (x)
#define htole16(x) (x)
#define le16toh(x) (x)
#endif
#ifndef cpu_to_be32
#define cpu_to_be32(x) __builtin_bswap32(x)
#define be32_to_cpu(x) __builtin_bswap32(x)
#define cpu_to_be64(x) __builtin_bswap64(x)
#define be64_to_cpu(x) __builtin_bswap64(x)
#define cpu_to_be16(x) __builtin_bswap16(x)
#define be16_to_cpu(x) __builtin_bswap16(x)
#define cpu_to_le32(x) (x)
#define le32_to_cpu(x) (x)
#define cpu_to_le64(x) (x)
#define le64_to_cpu(x) (x)
#define cpu_to_le16(x) (x)
#define le16_to_cpu(x) (x)
#endif
#ifndef bswap_16
#define bswap_16(x) __builtin_bswap16(x)
#define bswap_32(x) __builtin_bswap32(x)
#define bswap_64(x) __builtin_bswap64(x)
#endif
#endif
UBCMP
UBOX_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DJSONC -U__APPLE__
  -include "${STAGE_DIR}/ubox_inc/ubox_compat.h" -include "${STAGE_DIR}/ubox_inc/assert.h"
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/ubox_inc" -I"${UBOX_SRC}"
  -I"${STAGE_DIR}/eco2_inc" -I"${JSONC_SRC}" -I"${STAGE_DIR}/uc_inc"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in avl avl-cmp base64 blob blobmsg blobmsg_json kvlist safe_list utils vlist; do
  clang "${UBOX_CFLAGS[@]}" -c "${UBOX_SRC}/${f}.c" -o "${STAGE_DIR}/ubox_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libubox.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libubox.dylib" "${STAGE_DIR}/ubox_obj/"*.o \
  "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libSystem64.dylib"
strip -x "${EXTRA_STAGE}/libubox.dylib" 2>/dev/null || true
echo "  /extra/libubox.dylib: $(wc -c < "${EXTRA_STAGE}/libubox.dylib") bytes (unmodified upstream libubox -> libjson-c)"

# Unmodified upstream nettle 3.7.3 (/usr/lib/libnettle.8.dylib) inside shared cache (#552)
NETTLE_TARBALL="${NETTLE_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/nettle-3.7.3.tar.gz}"
NETTLE_SHA256="661f5eb03f048a3b924c3a8ad2515d4068e40f67e774e8a26827658007e3bcf0"
test -f "${NETTLE_TARBALL}" || { echo "[ERROR] nettle 3.7.3 tarball missing: ${NETTLE_TARBALL}" >&2; exit 1; }
echo "${NETTLE_SHA256}  ${NETTLE_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/nettle_build" "${STAGE_DIR}/nettle_obj" "${STAGE_DIR}/nettle_inc"
mkdir -p "${STAGE_DIR}/nettle_build" "${STAGE_DIR}/nettle_obj" "${STAGE_DIR}/nettle_inc"
tar -xzf "${NETTLE_TARBALL}" -C "${STAGE_DIR}/nettle_build"
NETTLE_SRC="${STAGE_DIR}/nettle_build/nettle-3.7.3"
cat > "${STAGE_DIR}/nettle_inc/config.h" <<'NTCFG'
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define SIZEOF_LONG 8
#define HAVE_BUILTIN_BSWAP64 1
#define NETTLE_VERSION "3.7.3"
NTCFG
cat > "${STAGE_DIR}/nettle_inc/version.h" <<'NTVER'
#ifndef NETTLE_VERSION_H_INCLUDED
#define NETTLE_VERSION_H_INCLUDED
#define NETTLE_VERSION_MAJOR 3
#define NETTLE_VERSION_MINOR 7
#endif
NTVER
cat > "${STAGE_DIR}/nettle_inc/hashes_stub.c" <<'NTHS'
#include "nettle-meta.h"
const struct nettle_hash * const _nettle_hashes[] = { &nettle_sha256, 0 };
NTHS
cat > "${STAGE_DIR}/nettle_inc/nettle_glue.c" <<'NTGL'
#include <stddef.h>
int nettle_version_major(void) { return 3; }
int nettle_version_minor(void) { return 7; }
NTGL
NETTLE_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/nettle_inc" -I"${NETTLE_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in aes128-set-decrypt-key aes128-set-encrypt-key aes192-set-decrypt-key aes192-set-encrypt-key \
  aes256-set-decrypt-key aes256-set-encrypt-key aes-decrypt-internal aes-decrypt aes-encrypt-internal \
  aes-encrypt aes-encrypt-table aes-invert-internal aes-set-decrypt-key aes-set-encrypt-key \
  aes-set-key-internal chacha-core-internal chacha-crypt chacha-poly1305 chacha-set-key chacha-set-nonce \
  ctr16 gcm-aes128 gcm-aes256 gcm hkdf hmac hmac-sha256 memxor3 memxor nettle-lookup-hash \
  pbkdf2-hmac-sha256 pbkdf2 poly1305-aes poly1305-internal sha256-compress sha256-meta sha256 \
  sha3-256 sha3 sha3-permute write-be32 write-le32 write-le64; do
  clang "${NETTLE_CFLAGS[@]}" -c "${NETTLE_SRC}/${f}.c" -o "${STAGE_DIR}/nettle_obj/${f}.o"
done
clang "${NETTLE_CFLAGS[@]}" -c "${STAGE_DIR}/nettle_inc/hashes_stub.c" -o "${STAGE_DIR}/nettle_obj/hashes_stub.o"
clang "${NETTLE_CFLAGS[@]}" -c "${STAGE_DIR}/nettle_inc/nettle_glue.c" -o "${STAGE_DIR}/nettle_obj/nettle_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libnettle.8.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libnettle.8.dylib" "${STAGE_DIR}/nettle_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libnettle.8.dylib" 2>/dev/null || true
echo "  /extra/libnettle.8.dylib: $(wc -c < "${EXTRA_STAGE}/libnettle.8.dylib") bytes (unmodified upstream nettle 3.7.3)"

# Unmodified upstream c-ares 1.18.1 (/usr/lib/libcares.2.dylib) inside shared cache (#552)
CARES_TARBALL="${CARES_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/c-ares-1.18.1.tar.gz}"
CARES_SHA256="1a7d52a8a84a9fbffb1be9133c0f6e17217d91ea5a6fa61f6b4729cda78ebbcf"
test -f "${CARES_TARBALL}" || { echo "[ERROR] c-ares 1.18.1 tarball missing: ${CARES_TARBALL}" >&2; exit 1; }
echo "${CARES_SHA256}  ${CARES_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/cares_build" "${STAGE_DIR}/cares_obj" "${STAGE_DIR}/cares_inc"
mkdir -p "${STAGE_DIR}/cares_build" "${STAGE_DIR}/cares_obj" "${STAGE_DIR}/cares_inc"
tar -xzf "${CARES_TARBALL}" -C "${STAGE_DIR}/cares_build"
CARES_SRC="${STAGE_DIR}/cares_build/c-ares-1.18.1"
cat > "${STAGE_DIR}/cares_inc/ares_build.h" <<'CABLD'
#ifndef __CARES_BUILD_H
#define __CARES_BUILD_H
#include <sys/types.h>
#include <sys/socket.h>
#define CARES_TYPEOF_ARES_SOCKLEN_T socklen_t
#define CARES_TYPEOF_ARES_SSIZE_T ssize_t
typedef CARES_TYPEOF_ARES_SOCKLEN_T ares_socklen_t;
typedef CARES_TYPEOF_ARES_SSIZE_T ares_ssize_t;
#endif
CABLD
cat > "${STAGE_DIR}/cares_inc/ares_config.h" <<'CACFG'
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_ERRNO_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_SOCKET_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_TIME_H 1
#define TIME_WITH_SYS_TIME 1
#define HAVE_NETINET_IN_H 1
#define HAVE_ARPA_INET_H 1
#define HAVE_UNISTD_H 1
#define HAVE_STDBOOL_H 1
#define HAVE_BOOL_T 1
#define HAVE_NETDB_H 1
#define HAVE_STRUCT_IN6_ADDR 1
#define HAVE_STRUCT_SOCKADDR_IN6 1
#define HAVE_STRUCT_TIMEVAL 1
#define HAVE_AF_INET6 1
#define HAVE_RECV 1
#define HAVE_SEND 1
#define RECV_TYPE_ARG1 int
#define RECV_TYPE_ARG2 void *
#define RECV_TYPE_ARG3 size_t
#define RECV_TYPE_ARG4 int
#define RECV_TYPE_RETV ssize_t
#define SEND_TYPE_ARG1 int
#define SEND_QUAL_ARG2 const
#define SEND_TYPE_ARG2 void *
#define SEND_TYPE_ARG3 size_t
#define SEND_TYPE_ARG4 int
#define SEND_TYPE_RETV ssize_t
#define EMSGSIZE 40
#define isascii(c) (((unsigned)(c)) < 128)
#define CARES_STATICLIB 0
CACFG
cat > "${STAGE_DIR}/cares_inc/ares_ipv6.h" <<'CA6'
#ifndef _ARES_IPV6_H
#define _ARES_IPV6_H
#include <netinet/in.h>
#endif
CA6
cat > "${STAGE_DIR}/cares_inc/netdb.h" <<'CANDB'
#ifndef _CARES_NETDB_H
#define _CARES_NETDB_H
#include <sys/socket.h>
struct hostent { char *h_name; char **h_aliases; int h_addrtype; int h_length; char **h_addr_list; };
#endif
CANDB
cat > "${STAGE_DIR}/cares_inc/cares_glue.c" <<'CAGL'
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "ares_setup.h"
#include "ares.h"
#include "ares_private.h"
void *(*ares_malloc)(size_t size) = malloc;
void *(*ares_realloc)(void *ptr, size_t size) = realloc;
void (*ares_free)(void *ptr) = free;
int ares_library_init(int flags) { (void)flags; return 0; }
void ares_library_cleanup(void) {}
int ares__is_onion_domain(const char *name) {
	if (!name) return 0;
	size_t l = strlen(name);
	if (l > 0 && name[l - 1] == '.') l--;
	return (l >= 6 && memcmp(name + l - 6, ".onion", 6) == 0);
}
struct ares_addrinfo_cname *ares__malloc_addrinfo_cname(void) {
	struct ares_addrinfo_cname *c = ares_malloc(sizeof(*c));
	if (!c) return NULL;
	memset(c, 0, sizeof(*c));
	return c;
}
struct ares_addrinfo_cname *ares__append_addrinfo_cname(struct ares_addrinfo_cname **head) {
	struct ares_addrinfo_cname *tail = ares__malloc_addrinfo_cname();
	struct ares_addrinfo_cname *last = *head;
	if (!tail) return NULL;
	if (!last) { *head = tail; return tail; }
	while (last->next) last = last->next;
	last->next = tail;
	return tail;
}
void ares__addrinfo_cat_cnames(struct ares_addrinfo_cname **head, struct ares_addrinfo_cname *tail) {
	struct ares_addrinfo_cname *last = *head;
	if (!last) { *head = tail; return; }
	while (last->next) last = last->next;
	last->next = tail;
}
struct ares_addrinfo_node *ares__malloc_addrinfo_node(void) {
	struct ares_addrinfo_node *n = ares_malloc(sizeof(*n));
	if (!n) return NULL;
	memset(n, 0, sizeof(*n));
	return n;
}
struct ares_addrinfo_node *ares__append_addrinfo_node(struct ares_addrinfo_node **head) {
	struct ares_addrinfo_node *tail = ares__malloc_addrinfo_node();
	struct ares_addrinfo_node *last = *head;
	if (!tail) return NULL;
	if (!last) { *head = tail; return tail; }
	while (last->ai_next) last = last->ai_next;
	last->ai_next = tail;
	return tail;
}
void ares__addrinfo_cat_nodes(struct ares_addrinfo_node **head, struct ares_addrinfo_node *tail) {
	struct ares_addrinfo_node *last = *head;
	if (!last) { *head = tail; return; }
	while (last->ai_next) last = last->ai_next;
	last->ai_next = tail;
}
CAGL
CARES_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -DHAVE_CONFIG_H -DBUILDING_CARES -w
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/cares_inc" -I"${CARES_SRC}/include"
  -I"${CARES_SRC}/src/lib" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in ares__addrinfo2hostent ares__addrinfo_localhost ares__parse_into_addrinfo ares_create_query \
  ares_data ares_expand_name ares_expand_string ares_free_hostent ares_free_string ares_freeaddrinfo \
  ares_llist ares_mkquery ares_nowarn ares_parse_a_reply ares_parse_aaaa_reply ares_parse_srv_reply \
  ares_parse_txt_reply ares_strcasecmp ares_strdup ares_strerror ares_version bitncmp inet_net_pton; do
  clang "${CARES_CFLAGS[@]}" -c "${CARES_SRC}/src/lib/${f}.c" -o "${STAGE_DIR}/cares_obj/${f}.o"
done
clang "${CARES_CFLAGS[@]}" -c "${STAGE_DIR}/cares_inc/cares_glue.c" -o "${STAGE_DIR}/cares_obj/cares_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libcares.2.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libcares.2.dylib" "${STAGE_DIR}/cares_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libcares.2.dylib" 2>/dev/null || true
echo "  /extra/libcares.2.dylib: $(wc -c < "${EXTRA_STAGE}/libcares.2.dylib") bytes (unmodified upstream c-ares 1.18.1)"

# Unmodified upstream uci (/usr/lib/libuci.dylib -> libubox -> libjson-c -> libSystem 4-layer DAG) (#552)
UCI_TARBALL="${UCI_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/uci-2019-05-17-f199b961.tar.xz}"
UCI_SHA256="bd860a1a97a5c8f1cd77875afcadba9dafff0c4a0d6743ba0c915d76e1c624cd"
test -f "${UCI_TARBALL}" || { echo "[ERROR] uci tarball missing: ${UCI_TARBALL}" >&2; exit 1; }
echo "${UCI_SHA256}  ${UCI_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/uci_build" "${STAGE_DIR}/uci_obj" "${STAGE_DIR}/uci_inc"
mkdir -p "${STAGE_DIR}/uci_build" "${STAGE_DIR}/uci_obj" "${STAGE_DIR}/uci_inc/sys"
tar -xJf "${UCI_TARBALL}" -C "${STAGE_DIR}/uci_build"
UCI_SRC="${STAGE_DIR}/uci_build/uci-2019-05-17-f199b961"
cat > "${STAGE_DIR}/uci_inc/uci_config.h" <<'UCCFG'
#define UCI_PREFIX "/tmp"
UCCFG
cat > "${STAGE_DIR}/uci_inc/sys/file.h" <<'UCFILE'
#ifndef _SYS_FILE_H
#define _SYS_FILE_H
#define LOCK_SH 1
#define LOCK_EX 2
#define LOCK_UN 8
static inline int flock(int fd, int op) { (void)fd; (void)op; return 0; }
#endif
UCFILE
cat > "${STAGE_DIR}/uci_inc/sys/stat.h" <<'UCSTAT'
#ifndef _SYS_STAT_H
#define _SYS_STAT_H
#include <stdint.h>
#define S_IFMT   0170000
#define S_IFREG  0100000
#define S_IFDIR  0040000
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
struct stat { uint32_t st_dev; uint16_t st_mode; uint16_t st_nlink; uint8_t _rest[136]; };
int stat(const char *path, struct stat *st);
int fstat(int fd, struct stat *st);
#endif
UCSTAT
cat > "${STAGE_DIR}/uci_inc/dlfcn.h" <<'UCDL'
#ifndef _DLFCN_H
#define _DLFCN_H
#define RTLD_NOW 2
#define RTLD_GLOBAL 8
static inline void *dlopen(const char *p, int f) { (void)p; (void)f; return (void *)0; }
static inline void *dlsym(void *h, const char *s) { (void)h; (void)s; return (void *)0; }
static inline int dlclose(void *h) { (void)h; return 0; }
#endif
UCDL
cat > "${STAGE_DIR}/uci_inc/glob.h" <<'UCGLOB'
#ifndef _GLOB_H
#define _GLOB_H
#include <stddef.h>
#define GLOB_MARK 2
typedef struct { size_t gl_pathc; char **gl_pathv; } glob_t;
static inline int glob(const char *pat, int fl, int (*err)(const char *, int), glob_t *p) { (void)pat; (void)fl; (void)err; p->gl_pathc = 0; p->gl_pathv = NULL; return 3; }
static inline void globfree(glob_t *p) { (void)p; }
#endif
UCGLOB
cat > "${STAGE_DIR}/uci_inc/libgen.h" <<'UCLG'
#ifndef _LIBGEN_H
#define _LIBGEN_H
static inline char *basename(char *p) {
	if (!p || !*p) return (char *)".";
	char *last = p;
	for (char *s = p; *s; s++) if (*s == '/') last = s + 1;
	return last;
}
#endif
UCLG
cat > "${STAGE_DIR}/uci_inc/uci_compat.h" <<'UCCMP'
#ifndef UCI_COMPAT_H
#define UCI_COMPAT_H
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#ifndef O_RDONLY
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR   2
#define O_CREAT  0x0200
#define O_TRUNC  0x0400
#endif
#ifndef ENOSYS
#define ENOSYS 78
#endif
int asprintf(char **ret, const char *fmt, ...);
int open(const char *path, int flags, ...);
int fsync(int fd);
int fileno(FILE *fp);
FILE *fdopen(int fd, const char *mode);
char *strtok(char *s, const char *delim);
char *strsep(char **stringp, const char *delim);
char *realpath(const char *path, char *resolved);
char *mktemp(char *tmpl);
#endif
UCCMP
cat > "${STAGE_DIR}/uci_inc/uci_glue.c" <<'UCGLUE'
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
extern int sys_open(const char *p, int f, int m);
extern int sys_close(int fd);
extern long sys_lseek(int fd, long long off, int whence);
extern int sys_fstat(int fd, void *st144);
extern char *strtok_r(char *str, const char *delim, char **saveptr);
struct uci_ios18_file {
	int fd;
	uint8_t used;
	uint8_t eof;
	uint8_t err;
	uint8_t unget_v;
	uint8_t unget_c[4];
};
static struct uci_ios18_file g_ufiles[8];
int open(const char *path, int flags, ...) {
	int mode = 0;
	if (flags & 0x0200) {
		va_list ap;
		va_start(ap, flags);
		mode = va_arg(ap, int);
		va_end(ap);
	}
	return sys_open(path, flags, mode);
}
int close(int fd) { return sys_close(fd); }
off_t lseek(int fd, off_t off, int whence) { return (off_t)sys_lseek(fd, (long long)off, whence); }
int fsync(int fd) { (void)fd; return 0; }
int fstat(int fd, struct stat *st) { return sys_fstat(fd, st); }
int stat(const char *path, struct stat *st) {
	int fd = sys_open(path, 0, 0);
	if (fd < 0) return -1;
	int r = sys_fstat(fd, st);
	(void)sys_close(fd);
	return r;
}
int fileno(FILE *fp) {
	if (!fp) return -1;
	return ((struct uci_ios18_file *)fp)->fd;
}
FILE *fdopen(int fd, const char *mode) {
	(void)mode;
	if (fd < 0) return (FILE *)0;
	for (unsigned i = 0u; i < 8u; i++) {
		if (!g_ufiles[i].used) {
			g_ufiles[i].fd = fd;
			g_ufiles[i].used = 1u;
			g_ufiles[i].eof = 0u;
			g_ufiles[i].err = 0u;
			g_ufiles[i].unget_v = 0u;
			return (FILE *)&g_ufiles[i];
		}
	}
	return (FILE *)0;
}
char *strtok(char *s, const char *delim) {
	static char *sv = (char *)0;
	return strtok_r(s, delim, &sv);
}
char *strsep(char **sp, const char *delim) {
	char *s = *sp;
	if (!s) return (char *)0;
	char *p = s;
	while (*p) {
		for (const char *d = delim; *d; d++) {
			if (*p == *d) { *p = '\0'; *sp = p + 1; return s; }
		}
		p++;
	}
	*sp = (char *)0;
	return s;
}
char *realpath(const char *path, char *resolved) {
	if (!path) return (char *)0;
	if (resolved) { strcpy(resolved, path); return resolved; }
	return strdup(path);
}
char *mktemp(char *tmpl) { return tmpl; }
UCGLUE
UCI_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DUCI_PREFIX='"/tmp"' -U__APPLE__
  -include "${STAGE_DIR}/ubox_inc/ubox_compat.h" -include "${STAGE_DIR}/ubox_inc/assert.h"
  -include "${STAGE_DIR}/uci_inc/uci_compat.h"
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/uci_inc" -I"${UCI_SRC}"
  -I"${STAGE_DIR}/ubox_inc" -I"${UBOX_SRC}" -I"${STAGE_DIR}/eco2_inc" -I"${JSONC_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in libuci file util delta parse; do
  clang "${UCI_CFLAGS[@]}" -c "${UCI_SRC}/${f}.c" -o "${STAGE_DIR}/uci_obj/${f}.o"
done
clang "${UCI_CFLAGS[@]}" -c "${STAGE_DIR}/uci_inc/uci_glue.c" -o "${STAGE_DIR}/uci_obj/uci_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libuci.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libuci.dylib" "${STAGE_DIR}/uci_obj/"*.o \
  "${EXTRA_STAGE}/libubox.dylib" "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libSystem64.dylib"
strip -x "${EXTRA_STAGE}/libuci.dylib" 2>/dev/null || true
echo "  /extra/libuci.dylib: $(wc -c < "${EXTRA_STAGE}/libuci.dylib") bytes (unmodified upstream uci -> libubox -> libjson-c)"

# Unmodified upstream jsonfilter (/usr/lib/libjsonfilter.dylib -> libubox + libjson-c + libpcre) (#552)
JF_TARBALL="${JF_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/jsonfilter-2018-02-04-c7e938d6.tar.xz}"
JF_SHA256="0601b4d7aa5ee096e99388a57cb0701673ab58fccd6ed2984a2abbd4f846e045"
test -f "${JF_TARBALL}" || { echo "[ERROR] jsonfilter tarball missing: ${JF_TARBALL}" >&2; exit 1; }
echo "${JF_SHA256}  ${JF_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/jf_build" "${STAGE_DIR}/jf_obj" "${STAGE_DIR}/jf_inc"
mkdir -p "${STAGE_DIR}/jf_build" "${STAGE_DIR}/jf_obj" "${STAGE_DIR}/jf_inc"
tar -xJf "${JF_TARBALL}" -C "${STAGE_DIR}/jf_build"
JF_SRC="${STAGE_DIR}/jf_build/jsonfilter-2018-02-04-c7e938d6"
echo '#include <pcreposix.h>' > "${STAGE_DIR}/jf_inc/regex.h"
env -i PATH=/usr/bin:/bin /usr/bin/gcc -std=gnu11 -O2 -w "${JF_SRC}/contrib/lemon.c" -o "${STAGE_DIR}/jf_inc/lemon"
cp "${JF_SRC}/contrib/lempar.c" "${JF_SRC}/lempar.c"
(cd "${JF_SRC}" && "${STAGE_DIR}/jf_inc/lemon" parser.y)
JF_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DJSONC -D_GNU_SOURCE -U__APPLE__
  -include "${STAGE_DIR}/ubox_inc/ubox_compat.h" -include "${STAGE_DIR}/ubox_inc/assert.h"
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/jf_inc" -I"${JF_SRC}"
  -I"${STAGE_DIR}/ubox_inc" -I"${UBOX_SRC}" -I"${STAGE_DIR}/eco2_inc" -I"${JSONC_SRC}"
  -I"${STAGE_DIR}/pcre_inc" -I"${PCRE_SRC}" -I"${IOS_DIR}/extra/ios18_curl_inc"
  -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in ast lexer matcher parser; do
  clang "${JF_CFLAGS[@]}" -c "${JF_SRC}/${f}.c" -o "${STAGE_DIR}/jf_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libjsonfilter.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libjsonfilter.dylib" "${STAGE_DIR}/jf_obj/"*.o \
  "${EXTRA_STAGE}/libubox.dylib" "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libpcre.1.dylib" \
  "${EXTRA_STAGE}/libSystem64.dylib"
strip -x "${EXTRA_STAGE}/libjsonfilter.dylib" 2>/dev/null || true
echo "  /extra/libjsonfilter.dylib: $(wc -c < "${EXTRA_STAGE}/libjsonfilter.dylib") bytes (unmodified upstream jsonfilter -> libubox+json-c+pcre)"

# Unmodified upstream wolfSSL 5.3.0 (/usr/lib/libwolfssl.dylib, real TLS 1.3 RFC 8446) inside shared cache (#553)
WOLF_TARBALL="${WOLF_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/wolfssl-5.3.0-stable.tar.gz}"
WOLF_SHA256="1a3bb310dc01d3e73d9ad91b6ea8249d081016f8eef4ae8f21d3421f91ef1de9"
test -f "${WOLF_TARBALL}" || { echo "[ERROR] wolfSSL 5.3.0 tarball missing: ${WOLF_TARBALL}" >&2; exit 1; }
echo "${WOLF_SHA256}  ${WOLF_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/wolf_build" "${STAGE_DIR}/wolf_obj" "${STAGE_DIR}/wolf_inc"
mkdir -p "${STAGE_DIR}/wolf_build" "${STAGE_DIR}/wolf_obj" "${STAGE_DIR}/wolf_inc/wolfssl"
tar -xzf "${WOLF_TARBALL}" -C "${STAGE_DIR}/wolf_build"
WOLF_SRC="${STAGE_DIR}/wolf_build/wolfssl-5.3.0-stable"
echo '#include "user_settings.h"' > "${STAGE_DIR}/wolf_inc/wolfssl/options.h"
cat > "${STAGE_DIR}/wolf_inc/user_settings.h" <<'WCFG'
#ifndef _MSM_WOLF_USER_SETTINGS_H
#define _MSM_WOLF_USER_SETTINGS_H
#define WOLFSSL_USER_SETTINGS
#define WOLFSSL_TLS13
#define HAVE_TLS_EXTENSIONS
#define HAVE_SUPPORTED_CURVES
#define HAVE_EXTENDED_MASTER
#define HAVE_HKDF
#define HAVE_AESGCM
#define GCM_SMALL
#define HAVE_ECC
#define ECC_USER_CURVES
#define HAVE_ECC256
#define HAVE_CURVE25519
#define HAVE_ED25519
#define HAVE_CHACHA
#define HAVE_POLY1305
#define HAVE_ONE_TIME_AUTH
#define WOLFSSL_SHA384
#define WOLFSSL_SHA512
#define WOLFSSL_SP_MATH
#define WOLFSSL_SP_NO_MALLOC
#define WOLFSSL_HAVE_SP_ECC
#define WOLFSSL_SP_NO_DYN_STACK
#define SP_WORD_SIZE 32
#define WOLFSSL_SMALL_STACK
#define WOLFSSL_NO_SOCK
#define WOLFSSL_USER_IO
#define SINGLE_THREADED
#define NO_FILESYSTEM
#define NO_DEV_RANDOM
#define NO_WOLFSSL_DIR
#define NO_MAIN_DRIVER
#define NO_WRITEV
#define NO_RSA
#define NO_DH
#define NO_DSA
#define NO_DES3
#define NO_RC4
#define NO_MD4
#define NO_MD5
#define NO_SHA
#define NO_PSK
#define NO_PWDBASED
#define NO_OLD_TLS
#define NO_SESSION_CACHE
#define NO_ERROR_STRINGS
#define NO_STDIO_FILESYSTEM
#define WC_NO_HARDEN
#define WOLFSSL_NO_SIG_WRAPPER
#define WOLFSSL_IGNORE_FILE_WARN
#define WOLFSSL_USER_MUTEX
#define NO_ASN_TIME
#define CUSTOM_RAND_GENERATE_BLOCK msm_wolf_rng
extern int msm_wolf_rng(unsigned char *out, unsigned int sz);
#define SIZEOF_LONG 8
#define SIZEOF_LONG_LONG 8
#define XSTRNCASECMP strncasecmp
int strncasecmp(const char *a, const char *b, unsigned long n);
#endif
WCFG
cat > "${STAGE_DIR}/wolf_inc/wolf_glue.c" <<'WGLUE'
extern int getentropy(void *buf, unsigned long buflen);
int msm_wolf_rng(unsigned char *out, unsigned int sz) {
	while (sz > 0u) {
		unsigned int chunk = (sz > 256u) ? 256u : sz;
		if (getentropy(out, (unsigned long)chunk) != 0) return -1;
		out += chunk; sz -= chunk;
	}
	return 0;
}
WGLUE
WOLF_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DWOLFSSL_USER_SETTINGS
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/wolf_inc" -I"${WOLF_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in src/internal.c src/keys.c src/ssl.c src/tls13.c src/tls.c src/wolfio.c \
  wolfcrypt/src/aes.c wolfcrypt/src/asn.c wolfcrypt/src/chacha20_poly1305.c \
  wolfcrypt/src/chacha.c wolfcrypt/src/coding.c wolfcrypt/src/curve25519.c \
  wolfcrypt/src/ecc.c wolfcrypt/src/ed25519.c wolfcrypt/src/error.c \
  wolfcrypt/src/fe_operations.c wolfcrypt/src/ge_operations.c wolfcrypt/src/hash.c \
  wolfcrypt/src/hmac.c wolfcrypt/src/kdf.c wolfcrypt/src/logging.c \
  wolfcrypt/src/memory.c wolfcrypt/src/misc.c wolfcrypt/src/poly1305.c \
  wolfcrypt/src/random.c wolfcrypt/src/sha256.c wolfcrypt/src/sha512.c \
  wolfcrypt/src/signature.c wolfcrypt/src/sp_c32.c wolfcrypt/src/sp_int.c \
  wolfcrypt/src/wc_port.c wolfcrypt/src/wolfmath.c; do
  bn="${f//\//_}"
  clang "${WOLF_CFLAGS[@]}" -c "${WOLF_SRC}/${f}" -o "${STAGE_DIR}/wolf_obj/${bn}.o"
done
clang "${WOLF_CFLAGS[@]}" -c "${STAGE_DIR}/wolf_inc/wolf_glue.c" -o "${STAGE_DIR}/wolf_obj/wolf_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libwolfssl.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libwolfssl.dylib" "${STAGE_DIR}/wolf_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libwolfssl.dylib" 2>/dev/null || true
echo "  /extra/libwolfssl.dylib: $(wc -c < "${EXTRA_STAGE}/libwolfssl.dylib") bytes (unmodified upstream wolfSSL 5.3.0 TLS 1.3)"

# Unmodified upstream GNU MP 6.2.1 mini-gmp (/usr/lib/libgmp.10.dylib) inside shared cache (#553)
GMP_TARBALL="${GMP_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/gmp-6.2.1.tar.xz}"
GMP_SHA256="fd4829912cddd12f84181c3451cc752be224643e87fac497b69edddadc49b4f2"
test -f "${GMP_TARBALL}" || { echo "[ERROR] gmp 6.2.1 tarball missing: ${GMP_TARBALL}" >&2; exit 1; }
echo "${GMP_SHA256}  ${GMP_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/gmp_build" "${STAGE_DIR}/gmp_obj"
mkdir -p "${STAGE_DIR}/gmp_build" "${STAGE_DIR}/gmp_obj"
tar -xJf "${GMP_TARBALL}" -C "${STAGE_DIR}/gmp_build"
GMP_SRC="${STAGE_DIR}/gmp_build/gmp-6.2.1/mini-gmp"
GMP_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w
  -isystem "${CLANG_RES_INC}" -I"${GMP_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
clang "${GMP_CFLAGS[@]}" -c "${GMP_SRC}/mini-gmp.c" -o "${STAGE_DIR}/gmp_obj/mini-gmp.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libgmp.10.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libgmp.10.dylib" "${STAGE_DIR}/gmp_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libgmp.10.dylib" 2>/dev/null || true
echo "  /extra/libgmp.10.dylib: $(wc -c < "${EXTRA_STAGE}/libgmp.10.dylib") bytes (unmodified upstream gmp 6.2.1 mini-gmp)"

# Unmodified upstream udns 0.4 (/usr/lib/libudns.0.dylib) inside shared cache (#553)
UDNS_TARBALL="${UDNS_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/udns-0.4.tar.gz}"
UDNS_SHA256="115108dc791a2f9e99e150012bcb459d9095da2dd7d80699b584ac0ac3768710"
test -f "${UDNS_TARBALL}" || { echo "[ERROR] udns 0.4 tarball missing: ${UDNS_TARBALL}" >&2; exit 1; }
echo "${UDNS_SHA256}  ${UDNS_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/udns_build" "${STAGE_DIR}/udns_obj" "${STAGE_DIR}/udns_inc"
mkdir -p "${STAGE_DIR}/udns_build" "${STAGE_DIR}/udns_obj" "${STAGE_DIR}/udns_inc/sys"
tar -xzf "${UDNS_TARBALL}" -C "${STAGE_DIR}/udns_build"
UDNS_SRC="${STAGE_DIR}/udns_build/udns-0.4"
cat > "${STAGE_DIR}/udns_inc/config.h" <<'UDCFG'
#define HAVE_INET_PTON_NTOP 1
#define HAVE_POLL 0
#define HAVE_GETOPT 0
#define HAVE_IPv6 1
UDCFG
cat > "${STAGE_DIR}/udns_inc/sys/poll.h" <<'UDP'
#ifndef _SYS_POLL_H
#define _SYS_POLL_H
struct pollfd { int fd; short events; short revents; };
#define POLLIN 1
static inline int poll(struct pollfd *p, unsigned int n, int t) { (void)p; (void)n; (void)t; return -1; }
#endif
UDP
cat > "${STAGE_DIR}/udns_inc/udns_glue.c" <<'UDGL'
#include <sys/socket.h>
#include <sys/time.h>
extern int sys_close(int fd);
extern int sys_socket(int dom, int type, int proto);
extern long sys_sendto(int fd, const void *b, unsigned long n, int fl, const void *sa, unsigned int sal);
extern long sys_recvfrom(int fd, void *b, unsigned long n, int fl, void *sa, unsigned int *sal);
extern int sys_gettimeofday(long long tv[2]);
int close(int fd) { return sys_close(fd); }
int socket(int d, int t, int p) { return sys_socket(d, t, p); }
long sendto(int fd, const void *b, unsigned long n, int fl, const struct sockaddr *sa, unsigned int sal) { return sys_sendto(fd, b, n, fl, sa, sal); }
long recvfrom(int fd, void *b, unsigned long n, int fl, struct sockaddr *sa, unsigned int *sal) { return sys_recvfrom(fd, b, n, fl, sa, sal); }
int gettimeofday(struct timeval *tv, void *tz) { (void)tz; long long r[2]={0,0}; int rc=sys_gettimeofday(r); if(tv){tv->tv_sec=(long)r[0];tv->tv_usec=(int)r[1];} return rc; }
UDGL
UDNS_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DHAVE_CONFIG_H -DENFILE=23 -include time.h
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/udns_inc" -I"${UDNS_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in udns_codes udns_dn udns_dntosp udns_jran udns_misc udns_parse udns_resolver udns_rr_a udns_rr_mx udns_rr_ptr udns_rr_srv udns_rr_txt udns_XtoX; do
  clang "${UDNS_CFLAGS[@]}" -c "${UDNS_SRC}/${f}.c" -o "${STAGE_DIR}/udns_obj/${f}.o"
done
clang "${UDNS_CFLAGS[@]}" -c "${STAGE_DIR}/udns_inc/udns_glue.c" -o "${STAGE_DIR}/udns_obj/udns_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libudns.0.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libudns.0.dylib" "${STAGE_DIR}/udns_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libudns.0.dylib" 2>/dev/null || true
echo "  /extra/libudns.0.dylib: $(wc -c < "${EXTRA_STAGE}/libudns.0.dylib") bytes (unmodified upstream udns 0.4)"

# Unmodified upstream usign (/usr/lib/libusign.dylib, Ed25519 + SHA-512 + Base64) inside shared cache (#553)
USIGN_TARBALL="${USIGN_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/usign-2020-05-23-f1f65026.tar.xz}"
USIGN_SHA256="3f6569a5e63fdfd032976ac0f79d736d3935101ac1b97fb370514b013c5e6bb6"
test -f "${USIGN_TARBALL}" || { echo "[ERROR] usign tarball missing: ${USIGN_TARBALL}" >&2; exit 1; }
echo "${USIGN_SHA256}  ${USIGN_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/usign_build" "${STAGE_DIR}/usign_obj" "${STAGE_DIR}/usign_inc"
mkdir -p "${STAGE_DIR}/usign_build" "${STAGE_DIR}/usign_obj" "${STAGE_DIR}/usign_inc"
tar -xJf "${USIGN_TARBALL}" -C "${STAGE_DIR}/usign_build"
USIGN_SRC="${STAGE_DIR}/usign_build/usign-2020-05-23-f1f65026"
echo 'typedef unsigned char u_char;' > "${STAGE_DIR}/usign_inc/usign_compat.h"
USIGN_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -include "${STAGE_DIR}/usign_inc/usign_compat.h"
  -Ded25519_add=usign_ed25519_add -Ded25519_base=usign_ed25519_base -Ded25519_smult=usign_ed25519_smult
  -Dfprime_add=usign_fprime_add -Dfprime_mul=usign_fprime_mul -Dfprime_select=usign_fprime_select
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/usign_inc" -I"${USIGN_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in base64 ed25519 edsign f25519 fprime sha512; do
  clang "${USIGN_CFLAGS[@]}" -c "${USIGN_SRC}/${f}.c" -o "${STAGE_DIR}/usign_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libusign.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libusign.dylib" "${STAGE_DIR}/usign_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libusign.dylib" 2>/dev/null || true
echo "  /extra/libusign.dylib: $(wc -c < "${EXTRA_STAGE}/libusign.dylib") bytes (unmodified upstream usign Ed25519/SHA-512/Base64)"

# Unmodified upstream UCL 1.03 (/usr/lib/libucl.dylib, NRV2B/2D/2E) inside shared cache (#554)
UCL_TARBALL="${UCL_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/ucl-1.03.tar.gz}"
UCL_SHA256="b865299ffd45d73412293369c9754b07637680e5c826915f097577cd27350348"
test -f "${UCL_TARBALL}" || { echo "[ERROR] ucl 1.03 tarball missing: ${UCL_TARBALL}" >&2; exit 1; }
echo "${UCL_SHA256}  ${UCL_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/ucl_build" "${STAGE_DIR}/ucl_obj"
mkdir -p "${STAGE_DIR}/ucl_build" "${STAGE_DIR}/ucl_obj"
tar -xzf "${UCL_TARBALL}" -C "${STAGE_DIR}/ucl_build"
UCL_SRC="${STAGE_DIR}/ucl_build/ucl-1.03"
UCL_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -D__UCL_NO_ACC=1
  -isystem "${CLANG_RES_INC}" -I"${UCL_SRC}" -I"${UCL_SRC}/include" -I"${UCL_SRC}/src"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in alloc n2b_99 n2b_d n2b_ds n2b_to n2d_99 n2d_d n2d_ds n2d_to n2e_99 n2e_d n2e_ds n2e_to ucl_crc ucl_init ucl_ptr ucl_str ucl_util; do
  clang "${UCL_CFLAGS[@]}" -c "${UCL_SRC}/src/${f}.c" -o "${STAGE_DIR}/ucl_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libucl.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libucl.dylib" "${STAGE_DIR}/ucl_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libucl.dylib" 2>/dev/null || true
echo "  /extra/libucl.dylib: $(wc -c < "${EXTRA_STAGE}/libucl.dylib") bytes (unmodified upstream ucl 1.03 NRV2B/2D/2E)"

# Unmodified upstream lucihttp 2023.03.15 (/usr/lib/liblucihttp.dylib) inside shared cache (#554)
LH_TARBALL="${LH_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/lucihttp-2023.03.15~9b5b683f.tar.zst}"
LH_SHA256="dc054c1ed2b90ae6a97080f999e8571770e9ed86aa0100bbc1bdab820c78f10b"
test -f "${LH_TARBALL}" || { echo "[ERROR] lucihttp tarball missing: ${LH_TARBALL}" >&2; exit 1; }
echo "${LH_SHA256}  ${LH_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/lh_build" "${STAGE_DIR}/lh_obj" "${STAGE_DIR}/lh_inc"
mkdir -p "${STAGE_DIR}/lh_build" "${STAGE_DIR}/lh_obj" "${STAGE_DIR}/lh_inc"
tar --zstd -xf "${LH_TARBALL}" -C "${STAGE_DIR}/lh_build"
LH_SRC="${STAGE_DIR}/lh_build/lucihttp-2023.03.15~9b5b683f"
cat > "${STAGE_DIR}/lh_inc/lh_compat.h" <<'LHCMP'
#include <stdarg.h>
#include <stddef.h>
int vasprintf(char **ret, const char *fmt, va_list ap);
int asprintf(char **ret, const char *fmt, ...);
int strncasecmp(const char *s1, const char *s2, size_t n);
int strcasecmp(const char *s1, const char *s2);
LHCMP
LH_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -include "${STAGE_DIR}/lh_inc/lh_compat.h"
  -isystem "${CLANG_RES_INC}" -I"${LH_SRC}/include"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in multipart-parser urlencoded-parser utils; do
  clang "${LH_CFLAGS[@]}" -c "${LH_SRC}/lib/${f}.c" -o "${STAGE_DIR}/lh_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/liblucihttp.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/liblucihttp.dylib" "${STAGE_DIR}/lh_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/liblucihttp.dylib" 2>/dev/null || true
echo "  /extra/liblucihttp.dylib: $(wc -c < "${EXTRA_STAGE}/liblucihttp.dylib") bytes (unmodified upstream lucihttp 2023.03.15)"

# Unmodified upstream e2fsprogs 1.46.4 libuuid (/usr/lib/libuuid.1.dylib) inside shared cache (#554)
E2_TARBALL="${E2_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/e2fsprogs-1.46.4.tar.xz}"
E2_SHA256="b11042533c1b1dcf17512f0da48e05b0c573dada1dd8b762864d10f4dc399713"
test -f "${E2_TARBALL}" || { echo "[ERROR] e2fsprogs tarball missing: ${E2_TARBALL}" >&2; exit 1; }
echo "${E2_SHA256}  ${E2_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/uu_build" "${STAGE_DIR}/uu_obj" "${STAGE_DIR}/uu_inc"
mkdir -p "${STAGE_DIR}/uu_build" "${STAGE_DIR}/uu_obj" "${STAGE_DIR}/uu_inc/uuid"
tar -xJf "${E2_TARBALL}" -C "${STAGE_DIR}/uu_build" e2fsprogs-1.46.4/lib/uuid
UU_SRC="${STAGE_DIR}/uu_build/e2fsprogs-1.46.4/lib/uuid"
sed -e 's/@SIZEOF_SHORT@/2/g' -e 's/@SIZEOF_INT@/4/g' -e 's/@SIZEOF_LONG@/8/g' -e 's/@SIZEOF_LONG_LONG@/8/g' \
  -e 's/@UINT32_TYPE@/unsigned int/g' -e 's/@UINT16_TYPE@/unsigned short/g' \
  "${UU_SRC}/uuid_types.h.in" > "${STAGE_DIR}/uu_inc/uuid/uuid_types.h"
cp "${UU_SRC}/uuid.h.in" "${STAGE_DIR}/uu_inc/uuid/uuid.h"
cat > "${STAGE_DIR}/uu_inc/config.h" <<'UUCFG'
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1
#define HAVE_FCNTL_H 1
#define HAVE_ERRNO_H 1
#define HAVE_SRANDOM 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_INTTYPES_H 1
UUCFG
UU_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DHAVE_CONFIG_H
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/uu_inc" -I"${UU_SRC}"
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
for f in clear compare copy isnull pack parse unpack unparse uuid_time; do
  clang "${UU_CFLAGS[@]}" -c "${UU_SRC}/${f}.c" -o "${STAGE_DIR}/uu_obj/${f}.o"
done
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libuuid.1.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libuuid.1.dylib" "${STAGE_DIR}/uu_obj/"*.o "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libuuid.1.dylib" 2>/dev/null || true
echo "  /extra/libuuid.1.dylib: $(wc -c < "${EXTRA_STAGE}/libuuid.1.dylib") bytes (unmodified upstream e2fsprogs 1.46.4 libuuid)"

# Unmodified upstream ustream-ssl 2022.01.16 (/usr/lib/libustream-ssl.dylib -> libubox + libmbedtls -> libjson-c) (#554)
USSL_TARBALL="${USSL_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/ustream-ssl-2022-01-16-868fd881.tar.xz}"
USSL_SHA256="dd28d5e846b391917cf83d66176653bdfa4e8a0d5b11144b65a012fe7693ddeb"
test -f "${USSL_TARBALL}" || { echo "[ERROR] ustream-ssl tarball missing: ${USSL_TARBALL}" >&2; exit 1; }
echo "${USSL_SHA256}  ${USSL_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/ussl_build" "${STAGE_DIR}/ussl_obj" "${STAGE_DIR}/ussl_inc"
mkdir -p "${STAGE_DIR}/ussl_build" "${STAGE_DIR}/ussl_obj" "${STAGE_DIR}/ussl_inc/libubox"
tar -xJf "${USSL_TARBALL}" -C "${STAGE_DIR}/ussl_build"
USSL_SRC="${STAGE_DIR}/ussl_build/ustream-ssl-2022-01-16-868fd881"
ln -sf "${UBOX_SRC}/"*.h "${STAGE_DIR}/ussl_inc/libubox/"
ln -sf "${USSL_SRC}/ustream-ssl.h" "${STAGE_DIR}/ussl_inc/libubox/"
cat > "${STAGE_DIR}/ussl_inc/us_compat.h" <<'USCMP'
#ifndef US_COMPAT_H
#define US_COMPAT_H
#include <stddef.h>
#include <stdint.h>
#define alloca __builtin_alloca
#define HAVE_MBEDTLS 1
#define EAGAIN 35
#define EWOULDBLOCK 35
#define EINVAL 22
#define ENOMEM 12
#define ENOENT 2
#define EIO 5
#define O_RDONLY 0
struct mbedtls_x509_crt;
struct mbedtls_pk_context;
int mbedtls_x509_crt_parse_file(struct mbedtls_x509_crt *chain, const char *path);
int mbedtls_pk_parse_keyfile(struct mbedtls_pk_context *ctx, const char *path, const char *pwd);
void mbedtls_strerror(int errnum, char *buffer, size_t buflen);
#endif
USCMP
cat > "${STAGE_DIR}/ussl_inc/us_glue.c" <<'USGLUE'
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "mbedtls/x509_crt.h"
#include "mbedtls/pk.h"
extern int sys_open(const char *p, int fl, int m);
extern long sys_read(int fd, void *b, size_t n);
extern int sys_close(int fd);
extern int getentropy(void *b, size_t n);
int open(const char *p, int fl, ...) {
	(void)fl;
	if (p && strcmp(p, "/dev/urandom") == 0) return 0x7fff;
	return -1;
}
long read(int fd, void *b, size_t n) {
	if (fd == 0x7fff && b && n > 0u) {
		size_t done = 0u;
		while (done < n) {
			size_t ch = (n - done > 256u) ? 256u : (n - done);
			if (getentropy((unsigned char *)b + done, ch) != 0) return -1;
			done += ch;
		}
		return (long)n;
	}
	return sys_read(fd, b, n);
}
void mbedtls_strerror(int errnum, char *buffer, size_t buflen) {
	if (buffer && buflen > 0u) (void)snprintf(buffer, buflen, "mbedtls:-0x%x", (unsigned)(-errnum));
}
int uloop_timeout_set(void *t, int msecs) { (void)t; (void)msecs; return 0; }
int uloop_timeout_cancel(void *t) { (void)t; return 0; }
static unsigned char *slurp_file(const char *path, size_t *out_n) {
	int fd = sys_open(path, 0, 0);
	if (fd < 0) return NULL;
	size_t cap = 4096u, len = 0u;
	unsigned char *buf = (unsigned char *)malloc(cap);
	if (!buf) { (void)sys_close(fd); return NULL; }
	for (;;) {
		if (len + 1024u + 1u > cap) {
			cap *= 2u;
			unsigned char *nb = (unsigned char *)realloc(buf, cap);
			if (!nb) { free(buf); (void)sys_close(fd); return NULL; }
			buf = nb;
		}
		long r = sys_read(fd, buf + len, 1024u);
		if (r <= 0) break;
		len += (size_t)r;
	}
	(void)sys_close(fd);
	buf[len] = 0u;
	*out_n = len + 1u;
	return buf;
}
int mbedtls_x509_crt_parse_file(mbedtls_x509_crt *chain, const char *path) {
	size_t n = 0u; unsigned char *b = slurp_file(path, &n);
	if (!b) return -0x2180;
	int r = mbedtls_x509_crt_parse(chain, b, n);
	free(b); return r;
}
int mbedtls_pk_parse_keyfile(mbedtls_pk_context *ctx, const char *path, const char *pwd) {
	(void)pwd;
	size_t n = 0u; unsigned char *b = slurp_file(path, &n);
	if (!b) return -0x3E00;
	int r = mbedtls_pk_parse_key(ctx, b, n, NULL, 0u);
	free(b); return r;
}
USGLUE
USSL_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w -DHAVE_MBEDTLS=1 -DMBEDTLS_CONFIG_FILE='"ios18_mbedtls_config.h"'
  -include "${STAGE_DIR}/ussl_inc/us_compat.h"
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/ussl_inc" -I"${USSL_SRC}" -I"${UBOX_SRC}" -I"${MBED_SRC}/include"
  -I"${IOS_DIR}/extra" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
)
clang "${USSL_CFLAGS[@]}" -c "${USSL_SRC}/ustream-ssl.c" -o "${STAGE_DIR}/ussl_obj/ustream-ssl.o"
clang "${USSL_CFLAGS[@]}" -c "${USSL_SRC}/ustream-mbedtls.c" -o "${STAGE_DIR}/ussl_obj/ustream-mbedtls.o"
clang "${USSL_CFLAGS[@]}" -c "${UBOX_SRC}/ustream.c" -o "${STAGE_DIR}/ussl_obj/ustream.o"
clang "${USSL_CFLAGS[@]}" -c "${STAGE_DIR}/ussl_inc/us_glue.c" -o "${STAGE_DIR}/ussl_obj/us_glue.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -dylib -install_name /usr/lib/libustream-ssl.dylib \
  -segalign 0x1000 -o "${EXTRA_STAGE}/libustream-ssl.dylib" "${STAGE_DIR}/ussl_obj/"*.o \
  "${EXTRA_STAGE}/libubox.dylib" "${EXTRA_STAGE}/libmbedtls.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
strip -x "${EXTRA_STAGE}/libustream-ssl.dylib" 2>/dev/null || true
echo "  /extra/libustream-ssl.dylib: $(wc -c < "${EXTRA_STAGE}/libustream-ssl.dylib") bytes (unmodified upstream ustream-ssl -> libubox + libmbedtls)"

# Real-format compact Apple dyld_v1 arm64e shared cache holding 32 system dylibs (#545..#554)
python3 "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/build_mini_dsc.py" \
  "${EXTRA_STAGE}/dyld_shared_cache_arm64e" \
  "${EXTRA_STAGE}/libSystem64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" \
  "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/UIKit64.dylib" \
  "${EXTRA_STAGE}/libz.1.dylib" \
  "${EXTRA_STAGE}/libmbedtls.dylib" \
  "${EXTRA_STAGE}/libbz2.1.0.dylib" \
  "${EXTRA_STAGE}/libexpat.1.dylib" \
  "${EXTRA_STAGE}/libjson-c.dylib" \
  "${EXTRA_STAGE}/libnghttp2.14.dylib" \
  "${EXTRA_STAGE}/libzstd.1.dylib" \
  "${EXTRA_STAGE}/libpcre.1.dylib" \
  "${EXTRA_STAGE}/libyaml-0.2.dylib" \
  "${EXTRA_STAGE}/liblzma.5.dylib" \
  "${EXTRA_STAGE}/libsodium.23.dylib" \
  "${EXTRA_STAGE}/libucode.dylib" \
  "${EXTRA_STAGE}/libmd.0.dylib" \
  "${EXTRA_STAGE}/libjansson.4.dylib" \
  "${EXTRA_STAGE}/libev.4.dylib" \
  "${EXTRA_STAGE}/libubox.dylib" \
  "${EXTRA_STAGE}/libnettle.8.dylib" \
  "${EXTRA_STAGE}/libcares.2.dylib" \
  "${EXTRA_STAGE}/libuci.dylib" \
  "${EXTRA_STAGE}/libjsonfilter.dylib" \
  "${EXTRA_STAGE}/libwolfssl.dylib" \
  "${EXTRA_STAGE}/libgmp.10.dylib" \
  "${EXTRA_STAGE}/libudns.0.dylib" \
  "${EXTRA_STAGE}/libusign.dylib" \
  "${EXTRA_STAGE}/libucl.dylib" \
  "${EXTRA_STAGE}/liblucihttp.dylib" \
  "${EXTRA_STAGE}/libuuid.1.dylib" \
  "${EXTRA_STAGE}/libustream-ssl.dylib"
chmod 0644 "${EXTRA_STAGE}/dyld_shared_cache_arm64e"

# Real bundle Info.plist parsed by NSBundle.mainBundle (#548/#549/#553)
cat > "${EXTRA_STAGE}/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
	<key>CFBundleIdentifier</key>
	<string>com.msm8909.ios18.runtime</string>
	<key>CFBundleDisplayName</key>
	<string>MSM8909 iOS 18</string>
	<key>CFBundleShortVersionString</key>
	<string>18.0</string>
	<key>MinimumOSVersion</key>
	<string>18.0</string>
	<key>MSM8909SharedCacheCount</key>
	<string>32</string>
</dict>
</plist>
PLIST
chmod 0644 "${EXTRA_STAGE}/Info.plist"

# QARMA-64 PAC + dyld_v1 arm64e shared cache + IOKit64 + software Metal64 3D + SwiftUI64 (#545)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -march=armv8.3-a+crypto+dotprod+fp16+sha3 \
  -c "${IOS_DIR}/extra/ios18_hw64.mm" -o "${STAGE_DIR}/ios18_hw64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_hw64" "${STAGE_DIR}/ios18_hw64.o" \
  "${EXTRA_STAGE}/UIKit64.dylib" "${EXTRA_STAGE}/Foundation64.dylib" \
  "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_hw64"
echo "  /extra/ios18_hw64: $(wc -c < "${EXTRA_STAGE}/ios18_hw64") bytes (arm64 QARMA-PAC/DSC/IOKit/Metal3D/SwiftUI hw64)"

# ios18_tls64 dynamically linked against shared-cache /usr/lib/libmbedtls.dylib (#546/#547)
clang "${MBED_CFLAGS[@]}" -c "${IOS_DIR}/extra/ios18_tls64.c" -o "${STAGE_DIR}/mbed_obj/ios18_tls64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_tls64" "${STAGE_DIR}/mbed_obj/ios18_tls64.o" \
  "${EXTRA_STAGE}/libmbedtls.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_tls64"
echo "  /extra/ios18_tls64: $(wc -c < "${EXTRA_STAGE}/ios18_tls64") bytes (dynamic DSC mbedTLS 2.28.0 client/server)"

# Real Apple LC_CODE_SIGNATURE + SYS_csops (169/170) + tamper reject + DSC libz.1.dylib (#547)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -isystem "${CLANG_RES_INC}" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_cs64.c" -o "${STAGE_DIR}/ios18_cs64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_cs64" "${STAGE_DIR}/ios18_cs64.o" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_cs64"
echo "  /extra/ios18_cs64: $(wc -c < "${EXTRA_STAGE}/ios18_cs64") bytes (arm64 CS/csops/tamper/DSC-zlib cs64)"

# Unmodified upstream libcurl 7.83.1 linking 3 DSC images: libmbedtls + libz.1 + libSystem.B (#547)
CURL_TARBALL="${CURL_TARBALL:-/home/amamiya/Dev-ws/repos/openwrt-rm2100/dl/curl-7.83.1.tar.xz}"
CURL_SHA256="2cb9c2356e7263a1272fd1435ef7cdebf2cd21400ec287b068396deb705c22c4"
test -f "${CURL_TARBALL}" || { echo "[ERROR] curl 7.83.1 tarball missing: ${CURL_TARBALL}" >&2; exit 1; }
echo "${CURL_SHA256}  ${CURL_TARBALL}" | sha256sum -c - >/dev/null
rm -rf "${STAGE_DIR}/curl_build" "${STAGE_DIR}/curl_obj"
mkdir -p "${STAGE_DIR}/curl_build" "${STAGE_DIR}/curl_obj"
tar -xJf "${CURL_TARBALL}" -C "${STAGE_DIR}/curl_build"
CURL_SRC="${STAGE_DIR}/curl_build/curl-7.83.1"
CURL_CFLAGS=(
  -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin
  -mno-outline-atomics -nostdinc -w
  -isystem "${CLANG_RES_INC}" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc"
  -I"${CURL_SRC}/include" -I"${CURL_SRC}/lib" -I"${MBED_SRC}/include" -I"${ZLIB_SRC}"
  -I"${IOS_DIR}/extra" -I"${STAGE_DIR}/mbed_inc"
  -DHAVE_CONFIG_H -DBUILDING_LIBCURL -DCURL_STATICLIB
  -DMBEDTLS_CONFIG_FILE='"ios18_mbedtls_config.h"'
)
for f in base64 bufref conncache connect content_encoding curl_addrinfo curl_ctype curl_endian curl_get_line curl_gethostname curl_memrchr curl_range curl_threads dotdot dynbuf easy escape getenv getinfo hash headers hmac hostasyn hostip hostip4 hostip6 hostsyn http http_chunks http_proxy if2ip inet_ntop inet_pton llist mprintf multi nonblock parsedate progress rand rename select sendf setopt sha256 share slist speedcheck splay strcase strdup strerror strtok strtoofft timediff timeval transfer url urlapi version warnless vtls/vtls vtls/mbedtls vtls/mbedtls_threadlock vtls/hostcheck vtls/keylog; do
  bn="${f//\//_}"
  clang "${CURL_CFLAGS[@]}" -c "${CURL_SRC}/lib/${f}.c" -o "${STAGE_DIR}/curl_obj/${bn}.o"
done
clang "${CURL_CFLAGS[@]}" -c "${IOS_DIR}/extra/ios18_curl64.c" -o "${STAGE_DIR}/curl_obj/ios18_curl64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_curl64" "${STAGE_DIR}/curl_obj/"*.o \
  "${EXTRA_STAGE}/libmbedtls.dylib" "${EXTRA_STAGE}/libz.1.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_curl64"
echo "  /extra/ios18_curl64: $(wc -c < "${EXTRA_STAGE}/ios18_curl64") bytes (unmodified upstream curl 7.83.1 + DSC mbedTLS/zlib)"

# Real /extra/Info.plist + 9-image DSC (bzip2/expat/json-c) + MSHookFunction + Library Validation (#548)
clang++ -target arm64-apple-ios18.0 -std=c++20 -O2 -fPIC -fobjc-arc -fblocks \
  -fexceptions -frtti -fobjc-exceptions -fstack-protector-strong -mno-outline-atomics -Wno-objc-root-class \
  -c "${IOS_DIR}/extra/ios18_eco2_64.mm" -o "${STAGE_DIR}/ios18_eco2_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_eco2_64" "${STAGE_DIR}/ios18_eco2_64.o" \
  "${EXTRA_STAGE}/libbz2.1.0.dylib" "${EXTRA_STAGE}/libexpat.1.dylib" "${EXTRA_STAGE}/libjson-c.dylib" \
  "${EXTRA_STAGE}/Foundation64.dylib" "${EXTRA_STAGE}/libobjc64.dylib" "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_eco2_64"
echo "  /extra/ios18_eco2_64: $(wc -c < "${EXTRA_STAGE}/ios18_eco2_64") bytes (arm64 Info.plist/bz2/expat/json-c/LV eco2_64)"

# Real HTTP/2 multiplexed client/server (nghttp2 1.44.0) + zstd 1.5.2 + pcre 8.45 + MSHookFunction (#549)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -w \
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/h2_inc" -I"${NG_SRC}/lib/includes" -I"${ZSTD_SRC}" \
  -I"${STAGE_DIR}/pcre_inc" -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_h2_64.c" -o "${STAGE_DIR}/ios18_h2_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_h2_64" "${STAGE_DIR}/ios18_h2_64.o" \
  "${EXTRA_STAGE}/libnghttp2.14.dylib" "${EXTRA_STAGE}/libzstd.1.dylib" "${EXTRA_STAGE}/libpcre.1.dylib" \
  "${EXTRA_STAGE}/libSystem64.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_h2_64"
echo "  /extra/ios18_h2_64: $(wc -c < "${EXTRA_STAGE}/ios18_h2_64") bytes (arm64 DSC nghttp2/zstd/pcre h2_64)"

# Real JS-syntax bytecode VM (ucode -> libjson-c + libpcre) + libsodium + liblzma + libyaml + MSHookFunction (#550)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -w -include "${STAGE_DIR}/uc_inc/uc_compat.h" \
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/uc_inc" -I"${UC_SRC}/include" -I"${STAGE_DIR}/eco2_inc" \
  -I"${STAGE_DIR}/pcre_inc" -I"${PCRE_SRC}" -I"${STAGE_DIR}/sod_inc" -I"${SOD_SRC}/include" -I"${SOD_SRC}/include/sodium" \
  -I"${XZ_SRC}/liblzma/api" -I"${YAML_SRC}/include" \
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_js64.c" -o "${STAGE_DIR}/ios18_js64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_js64" "${STAGE_DIR}/ios18_js64.o" \
  "${EXTRA_STAGE}/libucode.dylib" "${EXTRA_STAGE}/libsodium.23.dylib" \
  "${EXTRA_STAGE}/liblzma.5.dylib" "${EXTRA_STAGE}/libyaml-0.2.dylib" \
  "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libpcre.1.dylib" \
  "${EXTRA_STAGE}/libSystem64.dylib"
chmod 0755 "${EXTRA_STAGE}/ios18_js64"
echo "  /extra/ios18_js64: $(wc -c < "${EXTRA_STAGE}/ios18_js64") bytes (arm64 DSC ucode/sodium/lzma/yaml js64)"

# Darwin 24 syscalls 67/68/535 + dyld4/os_log + DSC libev/libmd/jansson/libubox + MSHookFunction (#551)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -w -include "${STAGE_DIR}/ubox_inc/ubox_compat.h" \
  -isystem "${CLANG_RES_INC}" -I"${MD_SRC}/include" -I"${STAGE_DIR}/jan_inc" -I"${JAN_SRC}/src" \
  -I"${STAGE_DIR}/ev_inc" -I"${EV_SRC}" -I"${STAGE_DIR}/ubox_inc" -I"${UBOX_SRC}" \
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_d24_64.c" -o "${STAGE_DIR}/ios18_d24_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_d24_64" "${STAGE_DIR}/ios18_d24_64.o" \
  "${EXTRA_STAGE}/libmd.0.dylib" "${EXTRA_STAGE}/libjansson.4.dylib" \
  "${EXTRA_STAGE}/libev.4.dylib" "${EXTRA_STAGE}/libubox.dylib" \
  "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libSystem64.dylib"
chmod 0755 "${EXTRA_STAGE}/ios18_d24_64"
echo "  /extra/ios18_d24_64: $(wc -c < "${EXTRA_STAGE}/ios18_d24_64") bytes (arm64 D24 sc/libev/libmd/jansson/ubox d24_64)"

# Native 32-bit armv7k Mach-O compiled natively with clang -cc1 -triple armv7k-apple-ios18.0.0 (#553)
# (ld64 -static omits LC_BUILD_VERSION intentionally, so stamp_lc_build_version.py stamps the final static exe)
/opt/unixnu-linux/llvm/bin/clang -cc1 -triple armv7k-apple-ios18.0.0 -target-cpu cortex-a7 \
  -Os -ffreestanding -fno-builtin -target-feature -neon -emit-obj \
  "${IOS_DIR}/extra/ios18_v7k.c" -o "${STAGE_DIR}/ios18_v7k.o"
ld -arch armv7k -platform_version ios 18.0 18.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${EXTRA_STAGE}/ios18_v7k" "${STAGE_DIR}/ios18_v7k.o" 2>/dev/null
python3 "${IOS_DIR}/tools/stamp_lc_build_version.py" "${EXTRA_STAGE}/ios18_v7k"
chmod 0755 "${EXTRA_STAGE}/ios18_v7k"
check_no_blx "ios18_v7k" "${EXTRA_STAGE}/ios18_v7k"
echo "  /extra/ios18_v7k: $(wc -c < "${EXTRA_STAGE}/ios18_v7k") bytes (armv7k -cc1 ios18.0 static, 0-blx)"

# 24-image DSC (nettle/c-ares/uci/jsonfilter 4-layer DAG) + MSHookFunction(ares_version) (#552)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -w -DJSONC -include "${STAGE_DIR}/ubox_inc/ubox_compat.h" -U__APPLE__ \
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/nettle_inc" -I"${NETTLE_SRC}" \
  -I"${STAGE_DIR}/cares_inc" -I"${CARES_SRC}/include" \
  -I"${STAGE_DIR}/uci_inc" -I"${UCI_SRC}" \
  -I"${STAGE_DIR}/jf_inc" -I"${JF_SRC}" \
  -I"${STAGE_DIR}/ubox_inc" -I"${UBOX_SRC}" -I"${STAGE_DIR}/eco2_inc" -I"${STAGE_DIR}/uc_inc" -I"${JSONC_SRC}" \
  -I"${STAGE_DIR}/pcre_inc" -I"${PCRE_SRC}" \
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_eco3_64.c" -o "${STAGE_DIR}/ios18_eco3_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_eco3_64" "${STAGE_DIR}/ios18_eco3_64.o" \
  "${EXTRA_STAGE}/libnettle.8.dylib" "${EXTRA_STAGE}/libcares.2.dylib" \
  "${EXTRA_STAGE}/libuci.dylib" "${EXTRA_STAGE}/libjsonfilter.dylib" \
  "${EXTRA_STAGE}/libubox.dylib" "${EXTRA_STAGE}/libjson-c.dylib" \
  "${EXTRA_STAGE}/libpcre.1.dylib" "${EXTRA_STAGE}/libSystem64.dylib"
chmod 0755 "${EXTRA_STAGE}/ios18_eco3_64"
echo "  /extra/ios18_eco3_64: $(wc -c < "${EXTRA_STAGE}/ios18_eco3_64") bytes (arm64 DSC nettle/cares/uci/jf eco3_64)"

# Genuine signed dynamic arm64e PIE (/extra/ios18_e64 + /extra/ios18_e64_lib.dylib, ptr_fmt=12 AUTH_BIND/AUTH_REBASE) (#552)
clang -target arm64e-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_e64_lib.c" -o "${STAGE_DIR}/ios18_e64_lib.o"
ld -arch arm64e -platform_version ios 18.0 18.0 -dylib \
  -install_name /usr/lib/system/libsystem_kernel.dylib -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_e64_lib.dylib" "${STAGE_DIR}/ios18_e64_lib.o" 2>/dev/null
clang -target arm64e-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -c "${IOS_DIR}/extra/ios18_e64.c" -o "${STAGE_DIR}/ios18_e64.o"
ld -arch arm64e -platform_version ios 18.0 18.0 -execute -pie -e _main -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_e64" "${STAGE_DIR}/ios18_e64.o" "${EXTRA_STAGE}/ios18_e64_lib.dylib" 2>/dev/null
python3 -c '
import sys
old = b"/usr/lib/system/libsystem_kernel.dylib"
new = b"/extra/ios18_e64_lib.dylib"
pad = new + b"\x00" * (len(old) - len(new))
for p in sys.argv[1:]:
    b = bytearray(open(p, "rb").read())
    assert old in b, f"marker missing in {p}"
    open(p, "wb").write(b.replace(old, pad, 1))
' "${EXTRA_STAGE}/ios18_e64_lib.dylib" "${EXTRA_STAGE}/ios18_e64"
chmod 0755 "${EXTRA_STAGE}/ios18_e64_lib.dylib" "${EXTRA_STAGE}/ios18_e64"
echo "  /extra/ios18_e64_lib.dylib: $(wc -c < "${EXTRA_STAGE}/ios18_e64_lib.dylib") bytes (arm64e AUTH_REBASE dylib)"
echo "  /extra/ios18_e64: $(wc -c < "${EXTRA_STAGE}/ios18_e64") bytes (arm64e dynamic PIE ptr_fmt=12)"

# Native 32-bit armv7 dynamic PIE with ld64-emitted LC_BUILD_VERSION(PLATFORM_IOS=2, minos=18.0, sdk=18.0) (#552)
# Links against staging-only v7_libSystem.B.dylib (NOT copied to EXRD; mockfs supplies real /usr/lib/libSystem.B.dylib)
V7_DYN_CFLAGS=(
  -target armv7-apple-ios10.0 -marm -Oz -fno-jump-tables -ffixed-r9
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access
  -mno-implicit-float -Xclang -target-feature -Xclang -neon -Wno-inline-asm
)
clang "${V7_DYN_CFLAGS[@]}" -fPIC -c "${IOS_DIR}/libSystem/libsys.c" -o "${STAGE_DIR}/v7_libsys.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib \
  -install_name /usr/lib/system/libsystem_kernel.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${STAGE_DIR}/v7_libSystem.B.dylib" "${STAGE_DIR}/v7_libsys.o" 2>/dev/null
python3 -c '
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
old = b"/usr/lib/system/libsystem_kernel.dylib"
new = b"/usr/lib/libSystem.B.dylib"
assert old in b, "install_name marker not found"
open(p, "wb").write(b.replace(old, new + b"\x00" * (len(old) - len(new)), 1))
' "${STAGE_DIR}/v7_libSystem.B.dylib"
/opt/unixnu-linux/llvm/bin/clang -cc1 -triple armv7-apple-ios18.0.0 -target-cpu cortex-a7 \
  -Os -ffreestanding -fno-builtin -target-feature -neon -pic-level 2 -emit-obj \
  "${IOS_DIR}/extra/ios18_v7k_dyn.c" -o "${STAGE_DIR}/ios18_v7k_dyn.o"
ld -arch armv7 -platform_version ios 18.0 18.0 -execute -pie -no_fixup_chains -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_v7k_dyn" "${STAGE_DIR}/ios18_v7k_dyn.o" "${STAGE_DIR}/v7_libSystem.B.dylib" 2>/dev/null
chmod 0755 "${EXTRA_STAGE}/ios18_v7k_dyn"
check_no_blx "ios18_v7k_dyn" "${EXTRA_STAGE}/ios18_v7k_dyn"
echo "  /extra/ios18_v7k_dyn: $(wc -c < "${EXTRA_STAGE}/ios18_v7k_dyn") bytes (armv7 -cc1 native iOS 18.0 PIE, 0-blx)"

# 28-image DSC wolfSSL 5.3.0 TLS 1.3 loopback + mini-gmp + udns + usign + MSHookFunction (#553)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -w -DWOLFSSL_USER_SETTINGS \
  -isystem "${CLANG_RES_INC}" -I"${STAGE_DIR}/wolf_inc" -I"${WOLF_SRC}" -I"${STAGE_DIR}/mbed_inc" \
  -I"${GMP_SRC}" -I"${STAGE_DIR}/udns_inc" -I"${UDNS_SRC}" -I"${STAGE_DIR}/usign_inc" -I"${USIGN_SRC}" \
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_tls13_64.c" -o "${STAGE_DIR}/ios18_tls13_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_tls13_64" "${STAGE_DIR}/ios18_tls13_64.o" \
  "${EXTRA_STAGE}/libwolfssl.dylib" "${EXTRA_STAGE}/libgmp.10.dylib" \
  "${EXTRA_STAGE}/libudns.0.dylib" "${EXTRA_STAGE}/libusign.dylib" \
  "${EXTRA_STAGE}/libSystem64.dylib"
chmod 0755 "${EXTRA_STAGE}/ios18_tls13_64"
echo "  /extra/ios18_tls13_64: $(wc -c < "${EXTRA_STAGE}/ios18_tls13_64") bytes (arm64 28-img DSC wolfSSL TLS 1.3/gmp/udns/usign)"

# Genuine signed arm64e Objective-C ARC + Blocks PIE with AUTH_BIND directly into 28-image DSC (#553)
# Staging-only arm64e stubs (NOT placed in EXRD); each symbol sits in its true DSC library home.
rm -rf "${STAGE_DIR}/e64_objc_stubs"
mkdir -p "${STAGE_DIR}/e64_objc_stubs"
cat > "${STAGE_DIR}/e64_objc_stubs/s_sys.c" <<'E64SYS'
int sys_open(const char *p, int f, int m) { (void)p;(void)f;(void)m; return 0; }
long sys_write(int fd, const void *b, unsigned long n) { (void)fd;(void)b;(void)n; return 0; }
int sys_close(int fd) { (void)fd; return 0; }
int strcmp(const char *a, const char *b) { (void)a;(void)b; return 0; }
unsigned long strlen(const char *s) { (void)s; return 0; }
void *_NSConcreteGlobalBlock = 0;
void *_NSConcreteStackBlock = 0;
void *_Block_copy(void *b) { return b; }
void _Block_release(void *b) { (void)b; }
E64SYS
cat > "${STAGE_DIR}/e64_objc_stubs/s_objc.c" <<'E64OBJC'
void *objc_msgSend(void *s, void *op, ...) { (void)s;(void)op; return 0; }
void *objc_retain(void *o) { return o; }
void objc_release(void *o) { (void)o; }
void *objc_retainBlock(void *b) { return b; }
void *objc_alloc_init(void *c) { (void)c; return 0; }
void *objc_claimAutoreleasedReturnValue(void *o) { return o; }
void *objc_autoreleasePoolPush(void) { return 0; }
void objc_autoreleasePoolPop(void *p) { (void)p; }
void *_objc_empty_cache = 0;
E64OBJC
cat > "${STAGE_DIR}/e64_objc_stubs/s_found.c" <<'E64FND'
void *OBJC_CLASS_$_NSObject = 0;
void *OBJC_METACLASS_$_NSObject = 0;
void *OBJC_CLASS_$_NSString = 0;
void *OBJC_CLASS_$_NSNumber = 0;
void *OBJC_CLASS_$_NSArray = 0;
int __CFConstantStringClassReference = 0;
E64FND
for sn in s_sys s_objc s_found; do
  clang -target arm64e-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
    -mno-outline-atomics -c "${STAGE_DIR}/e64_objc_stubs/${sn}.c" -o "${STAGE_DIR}/e64_objc_stubs/${sn}.o"
done
ld -arch arm64e -platform_version ios 18.0 18.0 -dylib \
  -install_name /usr/lib/system/libsystem_kernel.dylib -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/e64_objc_stubs/s_sys.dylib" "${STAGE_DIR}/e64_objc_stubs/s_sys.o" 2>/dev/null
ld -arch arm64e -platform_version ios 18.0 18.0 -dylib \
  -install_name /usr/lib/libobjc.A.dylib -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/e64_objc_stubs/s_objc.dylib" "${STAGE_DIR}/e64_objc_stubs/s_objc.o" "${STAGE_DIR}/e64_objc_stubs/s_sys.dylib" 2>/dev/null
ld -arch arm64e -platform_version ios 18.0 18.0 -dylib \
  -install_name /System/Library/Frameworks/Foundation.framework/Foundation -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/e64_objc_stubs/s_found.dylib" "${STAGE_DIR}/e64_objc_stubs/s_found.o" "${STAGE_DIR}/e64_objc_stubs/s_sys.dylib" 2>/dev/null
clang -target arm64e-apple-ios18.0 -fPIC -fobjc-arc -fblocks -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -Wno-objc-root-class -c "${IOS_DIR}/extra/ios18_e64_objc.m" -o "${STAGE_DIR}/ios18_e64_objc.o"
ld -arch arm64e -platform_version ios 18.0 18.0 -execute -pie -e _main -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_e64_objc" "${STAGE_DIR}/ios18_e64_objc.o" \
  "${STAGE_DIR}/e64_objc_stubs/s_found.dylib" "${STAGE_DIR}/e64_objc_stubs/s_objc.dylib" "${STAGE_DIR}/e64_objc_stubs/s_sys.dylib" 2>/dev/null
python3 -c '
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
old = b"/usr/lib/system/libsystem_kernel.dylib"
new = b"/usr/lib/libSystem.B.dylib"
assert old in b, f"marker missing in {p}"
open(p, "wb").write(b.replace(old, new + b"\x00" * (len(old) - len(new)), 1))
' "${EXTRA_STAGE}/ios18_e64_objc"
chmod 0755 "${EXTRA_STAGE}/ios18_e64_objc"
echo "  /extra/ios18_e64_objc: $(wc -c < "${EXTRA_STAGE}/ios18_e64_objc") bytes (arm64e ObjC ARC+Blocks AUTH_BIND -> DSC)"

# 32-image DSC ucl/lucihttp/libuuid/ustream-ssl 4-layer DAG + MSHookFunction(ucl_crc32) (#554)
clang -target arm64-apple-ios18.0 -fPIC -Os -ffreestanding -fno-stack-protector -fno-builtin \
  -mno-outline-atomics -nostdinc -w -include "${STAGE_DIR}/ussl_inc/us_compat.h" \
  -isystem "${CLANG_RES_INC}" -I"${UCL_SRC}/include" -I"${LH_SRC}/include" -I"${STAGE_DIR}/uu_inc" \
  -I"${STAGE_DIR}/ussl_inc" -I"${USSL_SRC}" -I"${UBOX_SRC}" \
  -I"${IOS_DIR}/extra/ios18_curl_inc" -isystem "${IOS_DIR}/extra/ios18_sdk_inc" \
  -c "${IOS_DIR}/extra/ios18_eco4_64.c" -o "${STAGE_DIR}/ios18_eco4_64.o"
ld -arch arm64 -platform_version ios 18.0 18.0 -execute -pie -e _main -dead_strip \
  -rpath /extra -no_encryption -segalign 0x1000 \
  -o "${EXTRA_STAGE}/ios18_eco4_64" "${STAGE_DIR}/ios18_eco4_64.o" \
  "${EXTRA_STAGE}/libucl.dylib" "${EXTRA_STAGE}/liblucihttp.dylib" \
  "${EXTRA_STAGE}/libuuid.1.dylib" "${EXTRA_STAGE}/libustream-ssl.dylib" \
  "${EXTRA_STAGE}/libubox.dylib" "${EXTRA_STAGE}/libmbedtls.dylib" \
  "${EXTRA_STAGE}/libSystem64.dylib"
chmod 0755 "${EXTRA_STAGE}/ios18_eco4_64"
echo "  /extra/ios18_eco4_64: $(wc -c < "${EXTRA_STAGE}/ios18_eco4_64") bytes (arm64 32-img DSC ucl/lucihttp/uuid/ustream-ssl eco4_64)"

# Sign all thin arm64/arm64e Mach-O-64 executables and disk-loaded plugin dylibs with real Apple LC_CODE_SIGNATURE (#547..#554)
SIGN_PY="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/sign_macho_cs.py"
for bin in "${EXTRA_STAGE}"/ios18_*; do
  [ -f "${bin}" ] || continue
  bn="$(basename "${bin}")"
  case "${bn}" in
    *.dylib|ios18_univ|ios18_v7k|ios18_v7k_dyn) continue ;;
  esac
  if [ "${bn}" = "ios18_cs64" ] || [ "${bn}" = "ios18_curl64" ] || [ "${bn}" = "ios18_eco2_64" ] || [ "${bn}" = "ios18_h2_64" ] || [ "${bn}" = "ios18_js64" ] || [ "${bn}" = "ios18_d24_64" ] || [ "${bn}" = "ios18_eco3_64" ] || [ "${bn}" = "ios18_e64" ] || [ "${bn}" = "ios18_tls13_64" ] || [ "${bn}" = "ios18_e64_objc" ] || [ "${bn}" = "ios18_eco4_64" ]; then
    python3 "${SIGN_PY}" "${bin}" --ident "com.msm8909.ios18.${bn#ios18_}" --entitlements --quiet
  else
    python3 "${SIGN_PY}" "${bin}" --ident "com.msm8909.ios18.${bn#ios18_}" --quiet
  fi
done
for plug in ios18_plug64.dylib ios18_hook64.dylib ios18_e64_lib.dylib; do
  python3 "${SIGN_PY}" "${EXTRA_STAGE}/${plug}" --ident "com.msm8909.ios18.${plug%.dylib}" --team MSM8909DEV --quiet
done
echo "  LC_CODE_SIGNATURE: signed all thin arm64/arm64e executables + 3 plugin dylibs (entitlements on cs64/curl64/eco2_64/h2_64/js64/d24_64/eco3_64/e64/tls13_64/e64_objc/eco4_64)"

# True iOS 18 shared-cache-only layout (#546..#554): drop all 32 duplicated loose system dylibs from /extra EXRD
rm -f "${EXTRA_STAGE}/libSystem64.dylib" "${EXTRA_STAGE}/libobjc64.dylib" \
      "${EXTRA_STAGE}/Foundation64.dylib" "${EXTRA_STAGE}/UIKit64.dylib" \
      "${EXTRA_STAGE}/libz.1.dylib" "${EXTRA_STAGE}/libmbedtls.dylib" \
      "${EXTRA_STAGE}/libbz2.1.0.dylib" "${EXTRA_STAGE}/libexpat.1.dylib" \
      "${EXTRA_STAGE}/libjson-c.dylib" "${EXTRA_STAGE}/libnghttp2.14.dylib" \
      "${EXTRA_STAGE}/libzstd.1.dylib" "${EXTRA_STAGE}/libpcre.1.dylib" \
      "${EXTRA_STAGE}/libyaml-0.2.dylib" "${EXTRA_STAGE}/liblzma.5.dylib" \
      "${EXTRA_STAGE}/libsodium.23.dylib" "${EXTRA_STAGE}/libucode.dylib" \
      "${EXTRA_STAGE}/libmd.0.dylib" "${EXTRA_STAGE}/libjansson.4.dylib" \
      "${EXTRA_STAGE}/libev.4.dylib" "${EXTRA_STAGE}/libubox.dylib" \
      "${EXTRA_STAGE}/libnettle.8.dylib" "${EXTRA_STAGE}/libcares.2.dylib" \
      "${EXTRA_STAGE}/libuci.dylib" "${EXTRA_STAGE}/libjsonfilter.dylib" \
      "${EXTRA_STAGE}/libwolfssl.dylib" "${EXTRA_STAGE}/libgmp.10.dylib" \
      "${EXTRA_STAGE}/libudns.0.dylib" "${EXTRA_STAGE}/libusign.dylib" \
      "${EXTRA_STAGE}/libucl.dylib" "${EXTRA_STAGE}/liblucihttp.dylib" \
      "${EXTRA_STAGE}/libuuid.1.dylib" "${EXTRA_STAGE}/libustream-ssl.dylib"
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
