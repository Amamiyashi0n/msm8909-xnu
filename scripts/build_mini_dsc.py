#!/usr/bin/env python3
"""Build a spec-compliant compact Apple dyld_v1 arm64e shared cache
containing the 4 MSM8909 iOS 18.0 system dylibs for /extra/arm64run.
"""
import hashlib
import os
import struct
import sys

SHARED_REGION_BASE = 0x180000000
PAGE = 0x1000
HDR_SIZE = 0x1000
MAPPING_OFF = 0x200
IMAGES_OFF = 0x280
STRINGS_OFF = 0x700

def page_up(n: int) -> int:
    return (n + PAGE - 1) & ~(PAGE - 1)

def macho_vm_span(data: bytes) -> int:
    ncmds = struct.unpack_from("<I", data, 16)[0]
    off = 32
    lo = None
    hi = 0
    for _ in range(ncmds):
        cmd, csz = struct.unpack_from("<II", data, off)
        if cmd == 0x19 and csz >= 72:
            va, vs, fo, fs, mp, ip = struct.unpack_from("<QQQQII", data, off + 24)
            if ip != 0 and vs > 0:
                lo = va if lo is None else min(lo, va)
                hi = max(hi, va + vs)
        off += csz
    if lo is None or hi <= lo:
        return page_up(len(data))
    return page_up(hi - lo)

def main() -> int:
    if len(sys.argv) < 6 or len(sys.argv) > 38:
        print("usage: build_mini_dsc.py <out> <libSystem64> <libobjc64> <Foundation64> <UIKit64> [opt dylibs...]", file=sys.stderr)
        return 2
    out_path = sys.argv[1]
    opt_names = [
        "/usr/lib/libz.1.dylib",
        "/usr/lib/libmbedtls.dylib",
        "/usr/lib/libbz2.1.0.dylib",
        "/usr/lib/libexpat.1.dylib",
        "/usr/lib/libjson-c.dylib",
        "/usr/lib/libnghttp2.14.dylib",
        "/usr/lib/libzstd.1.dylib",
        "/usr/lib/libpcre.1.dylib",
        "/usr/lib/libyaml-0.2.dylib",
        "/usr/lib/liblzma.5.dylib",
        "/usr/lib/libsodium.23.dylib",
        "/usr/lib/libucode.dylib",
        "/usr/lib/libmd.0.dylib",
        "/usr/lib/libjansson.4.dylib",
        "/usr/lib/libev.4.dylib",
        "/usr/lib/libubox.dylib",
        "/usr/lib/libnettle.8.dylib",
        "/usr/lib/libcares.2.dylib",
        "/usr/lib/libuci.dylib",
        "/usr/lib/libjsonfilter.dylib",
        "/usr/lib/libwolfssl.dylib",
        "/usr/lib/libgmp.10.dylib",
        "/usr/lib/libudns.0.dylib",
        "/usr/lib/libusign.dylib",
        "/usr/lib/libucl.dylib",
        "/usr/lib/liblucihttp.dylib",
        "/usr/lib/libuuid.1.dylib",
        "/usr/lib/libustream-ssl.dylib",
    ]
    specs = [
        ("/usr/lib/libSystem.B.dylib", sys.argv[2]),
        ("/usr/lib/libobjc.A.dylib", sys.argv[3]),
        ("/System/Library/Frameworks/Foundation.framework/Foundation", sys.argv[4]),
        ("/System/Library/Frameworks/UIKit.framework/UIKit", sys.argv[5]),
    ]
    for idx, fpath in enumerate(sys.argv[6:]):
        specs.append((opt_names[idx], fpath))
    blobs = []
    for install_name, fpath in specs:
        data = open(fpath, "rb").read()
        if data[:4] != b"\xcf\xfa\xed\xfe":
            raise ValueError(f"{fpath}: not MH_MAGIC_64")
        blobs.append((install_name, data))

    cur_off = HDR_SIZE
    va_cursor = HDR_SIZE
    placed = []
    str_blob = bytearray()
    for idx, (install_name, data) in enumerate(blobs):
        str_off = STRINGS_OFF + len(str_blob)
        str_blob += install_name.encode("ascii") + b"\x00"
        vm_span = macho_vm_span(data)
        placed.append((va_cursor, cur_off, len(data), str_off, data))
        cur_off += page_up(len(data))
        va_cursor += vm_span + PAGE  # 1 unmapped guard page between cached images
    if STRINGS_OFF + len(str_blob) > HDR_SIZE:
        raise ValueError("DSC strings overflow header page")

    total_size = cur_off
    region_size = va_cursor
    out = bytearray(total_size)
    for _, foff, _, _, data in placed:
        out[foff:foff + len(data)] = data

    uuid = hashlib.sha256(bytes(out[HDR_SIZE:])).digest()[:16]
    # Standard public dyld_cache_header layout (mach-o/dyld_cache_format.h)
    out[0x00:0x10] = b"dyld_v1  arm64e\x00"
    struct.pack_into("<IIII", out, 0x10, MAPPING_OFF, 1, IMAGES_OFF, len(placed))
    struct.pack_into("<Q", out, 0x20, SHARED_REGION_BASE)
    out[0x58:0x68] = uuid
    struct.pack_into("<I", out, 0x70, 2)  # PLATFORM_IOS = 2
    struct.pack_into("<QQ", out, 0x1c0, SHARED_REGION_BASE, region_size)
    struct.pack_into("<II", out, 0x1d8, IMAGES_OFF, len(placed))

    # dyld_cache_mapping_info[0]: address, size, fileOffset, maxProt, initProt
    struct.pack_into("<QQQII", out, MAPPING_OFF, SHARED_REGION_BASE, total_size, 0, 7, 5)

    # dyld_cache_image_info[0..3]: address (virtual, BSS-spaced), modTime=file_size, inode=file_off, pathFileOffset, pad
    for i, (va_off, foff, sz, str_off, _) in enumerate(placed):
        struct.pack_into("<QQQII", out, IMAGES_OFF + i * 32,
                         SHARED_REGION_BASE + va_off, sz, foff, str_off, 0)
    out[STRINGS_OFF:STRINGS_OFF + len(str_blob)] = str_blob

    tmp_path = out_path + ".tmp"
    with open(tmp_path, "wb") as f:
        f.write(out)
    os.replace(tmp_path, out_path)
    print(f"  /extra/dyld_shared_cache_arm64e: {total_size} bytes ({len(placed)} images @ 0x{SHARED_REGION_BASE:x}, vspan=0x{region_size:x}, uuid={uuid[:4].hex()}...)")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
