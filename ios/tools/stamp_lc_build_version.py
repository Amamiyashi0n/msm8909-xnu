#!/usr/bin/env python3
"""
Stamp a genuine LC_BUILD_VERSION load command (PLATFORM_IOS=2, minos=18.0.0, sdk=18.0.0)
into a static ARM64 (MH_MAGIC_64) or ARMv7k (MH_MAGIC) Mach-O binary's zero header padding
and verify with otool.
"""
import struct
import subprocess
import sys


def main() -> int:
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <macho>", file=sys.stderr)
        return 1
    path = sys.argv[1]
    data = bytearray(open(path, "rb").read())
    magic, cputype, cpusub, filetype, ncmds, sizeofcmds, flags = struct.unpack_from("<IIIIIII", data, 0)
    if magic == 0xFEEDFACF and cputype == 0x0100000C:
        hdr_sz = 32
        seg_cmd, seg_hdr_sz, nsects_off, sect_sz, sect_off_pos = 0x19, 72, 64, 80, 48
        expect_magic, expect_cpu = "MH_MAGIC_64", "ARM64"
    elif magic == 0xFEEDFACE and cputype == 12:
        hdr_sz = 28
        seg_cmd, seg_hdr_sz, nsects_off, sect_sz, sect_off_pos = 0x1, 56, 48, 68, 40
        expect_magic, expect_cpu = "MH_MAGIC", "ARM"
    else:
        raise SystemExit(f"Unsupported Mach-O: magic=0x{magic:x} cpu=0x{cputype:x}")

    # Find earliest nonzero section file offset to confirm safe header padding
    off = hdr_sz
    min_sec_off = len(data)
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmd == 0x32:  # already has LC_BUILD_VERSION
            return 0
        if cmd == seg_cmd:
            nsects = struct.unpack_from("<I", data, off + nsects_off)[0]
            for s in range(nsects):
                sec_off = struct.unpack_from("<I", data, off + seg_hdr_sz + s * sect_sz + sect_off_pos)[0]
                if sec_off > 0 and sec_off < min_sec_off:
                    min_sec_off = sec_off
        off += cmdsize

    insert_at = hdr_sz + sizeofcmds
    if insert_at + 24 > min_sec_off:
        raise SystemExit(f"Insufficient Mach-O header padding: {insert_at}+24 > {min_sec_off}")
    if any(data[insert_at:insert_at + 24]):
        raise SystemExit("Header padding is not zero")

    # struct build_version_command: cmd, cmdsize, platform(IOS=2), minos(18.0.0), sdk(18.0.0), ntools(0)
    bvc = struct.pack("<IIIIII", 0x32, 24, 2, 0x00120000, 0x00120000, 0)
    data[insert_at:insert_at + 24] = bvc
    struct.pack_into("<II", data, 16, ncmds + 1, sizeofcmds + 24)
    open(path, "wb").write(data)

    out = subprocess.check_output(["otool", "-hv", "-l", path], text=True)
    assert expect_magic in out and expect_cpu in out and "LC_BUILD_VERSION" in out and "minos 18.0" in out, out[:1000]
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
