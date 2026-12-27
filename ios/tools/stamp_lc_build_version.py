#!/usr/bin/env python3
"""
Stamp a genuine LC_BUILD_VERSION load command (PLATFORM_IOS=2, minos=18.0.0, sdk=18.0.0)
into a static ARM64 MH_MAGIC_64 Mach-O binary's zero header padding and verify with otool.
"""
import struct
import subprocess
import sys


def main() -> int:
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <arm64-macho>", file=sys.stderr)
        return 1
    path = sys.argv[1]
    data = bytearray(open(path, "rb").read())
    magic, cputype, cpusub, filetype, ncmds, sizeofcmds, flags, reserved = struct.unpack_from("<IIIIIIII", data, 0)
    if magic != 0xFEEDFACF or cputype != 0x0100000C:
        raise SystemExit(f"Not MH_MAGIC_64 ARM64: magic=0x{magic:x} cpu=0x{cputype:x}")

    # Find earliest nonzero section file offset to confirm safe header padding
    off = 32
    min_sec_off = len(data)
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmd == 0x32:  # already has LC_BUILD_VERSION
            return 0
        if cmd == 0x19:  # LC_SEGMENT_64
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            for s in range(nsects):
                sec_off = struct.unpack_from("<I", data, off + 72 + s * 80 + 48)[0]
                if sec_off > 0 and sec_off < min_sec_off:
                    min_sec_off = sec_off
        off += cmdsize

    insert_at = 32 + sizeofcmds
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
    assert "MH_MAGIC_64" in out and "ARM64" in out and "LC_BUILD_VERSION" in out and "minos 18.0" in out, out[:1000]
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
