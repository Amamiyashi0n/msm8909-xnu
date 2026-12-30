#!/usr/bin/env python3
"""Sign a thin arm64 Mach-O-64 executable or dylib with a spec-compliant
Apple LC_CODE_SIGNATURE CS_SuperBlob (CodeDirectory v0x20400, SHA-256 4KB
page hashes, optional embedded XML entitlements plist, real CDHash).

Matches XNU osfmk/kern/cs_blobs.h verbatim. Allocates the load command
using Apple cctools codesign_allocate.
"""
import argparse
import hashlib
import math
import os
import struct
import subprocess
import sys

CSMAGIC_CODEDIRECTORY = 0xFADE0C02
CSMAGIC_EMBEDDED_SIGNATURE = 0xFADE0CC0
CSMAGIC_EMBEDDED_ENTITLEMENTS = 0xFADE7171

CSSLOT_CODEDIRECTORY = 0
CSSLOT_ENTITLEMENTS = 5

CS_ADHOC = 0x00000002
CS_HARD = 0x00000100
CS_KILL = 0x00000200
CS_RUNTIME = 0x00010000
CS_HASH_TYPE_SHA256 = 2
PAGE_LOG2 = 12
PAGE_SIZE = 1 << PAGE_LOG2

CODESIGN_ALLOCATE = "/opt/unixnu-linux/CommandLineTools/usr/bin/codesign_allocate"


def find_lc_cs_and_text(data: bytes):
    magic = struct.unpack_from("<I", data, 0)[0]
    if magic != 0xFEEDFACF:
        raise ValueError(f"not thin MH_MAGIC_64 (magic=0x{magic:08x})")
    ncmds = struct.unpack_from("<I", data, 16)[0]
    off = 32
    cs_off = None
    cs_sz = None
    text_base = 0
    text_limit = 0
    for _ in range(ncmds):
        cmd, csz = struct.unpack_from("<II", data, off)
        if cmd == 0x1D and csz >= 16:  # LC_CODE_SIGNATURE
            cs_off, cs_sz = struct.unpack_from("<II", data, off + 8)
        elif cmd == 0x19 and csz >= 72:  # LC_SEGMENT_64
            segname = data[off + 8:off + 24].split(b"\x00", 1)[0]
            if segname == b"__TEXT":
                _, _, foff, fsz = struct.unpack_from("<QQQQ", data, off + 24)
                text_base = foff
                text_limit = fsz
        off += csz
    return cs_off, cs_sz, text_base, text_limit


def build_entitlements_blob(ident: str, team: str) -> bytes:
    xml = (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" '
        '"http://www.apple.com/DTDs/PropertyList-1.0.dtd">\n'
        '<plist version="1.0"><dict>\n'
        f'<key>application-identifier</key><string>{team}.{ident}</string>\n'
        f'<key>com.apple.developer.team-identifier</key><string>{team}</string>\n'
        '<key>get-task-allow</key><true/>\n'
        '</dict></plist>\n'
    ).encode("utf-8")
    return struct.pack(">II", CSMAGIC_EMBEDDED_ENTITLEMENTS, 8 + len(xml)) + xml


def build_superblob(code_bytes: bytes, ident: str, team: str, flags: int,
                    text_base: int, text_limit: int, with_entitlements: bool) -> bytes:
    code_limit = len(code_bytes)
    n_code_slots = math.ceil(code_limit / PAGE_SIZE)
    ident_b = ident.encode("utf-8") + b"\x00"
    team_b = team.encode("utf-8") + b"\x00"

    ent_blob = build_entitlements_blob(ident, team) if with_entitlements else b""
    n_special = CSSLOT_ENTITLEMENTS if with_entitlements else 0

    # CodeDirectory v0x20400 fixed header = 88 bytes
    # (44 base + 4 scatter + 4 team + 4 spare3 + 8 codeLimit64 + 24 execSeg = 88)
    cd_hdr_sz = 88
    ident_off = cd_hdr_sz
    team_off = ident_off + len(ident_b)
    hash_zero_off = team_off + len(team_b) + n_special * 32

    special_hashes = bytearray()
    for slot in range(n_special, 0, -1):
        if slot == CSSLOT_ENTITLEMENTS and with_entitlements:
            special_hashes += hashlib.sha256(ent_blob).digest()
        else:
            special_hashes += b"\x00" * 32

    code_hashes = bytearray()
    for i in range(n_code_slots):
        s = i * PAGE_SIZE
        e = min(s + PAGE_SIZE, code_limit)
        code_hashes += hashlib.sha256(code_bytes[s:e]).digest()

    cd_len = hash_zero_off + len(code_hashes)
    cd_hdr = struct.pack(
        ">IIIIIIIIIBBBBIIIIQQQQ",
        CSMAGIC_CODEDIRECTORY,
        cd_len,
        0x00020400,
        flags,
        hash_zero_off,
        ident_off,
        n_special,
        n_code_slots,
        code_limit,
        32,
        CS_HASH_TYPE_SHA256,
        0,
        PAGE_LOG2,
        0,
        0,          # scatterOffset
        team_off,   # teamOffset
        0,          # spare3
        code_limit, # codeLimit64
        text_base,  # execSegBase
        text_limit, # execSegLimit
        1,          # CS_EXECSEG_MAIN_BINARY
    )
    assert len(cd_hdr) == cd_hdr_sz
    cd_blob = cd_hdr + ident_b + team_b + bytes(special_hashes) + bytes(code_hashes)
    assert len(cd_blob) == cd_len

    blobs = [(CSSLOT_CODEDIRECTORY, cd_blob)]
    if with_entitlements:
        blobs.append((CSSLOT_ENTITLEMENTS, ent_blob))

    sb_hdr_sz = 12 + len(blobs) * 8
    cur = sb_hdr_sz
    idx_bytes = bytearray()
    payload = bytearray()
    for btype, bdata in blobs:
        idx_bytes += struct.pack(">II", btype, cur)
        payload += bdata
        cur += len(bdata)
    sb = struct.pack(">III", CSMAGIC_EMBEDDED_SIGNATURE, cur, len(blobs)) + bytes(idx_bytes) + bytes(payload)
    return sb, hashlib.sha256(cd_blob).digest()[:20]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("path")
    ap.add_argument("--ident", required=True)
    ap.add_argument("--team", default="MSM8909DEV")
    ap.add_argument("--entitlements", action="store_true")
    ap.add_argument("--no-runtime", action="store_true")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    raw = open(args.path, "rb").read()
    _, _, tb, tl = find_lc_cs_and_text(raw)
    cpusub = struct.unpack_from("<I", raw, 8)[0] & 0x00FFFFFF
    arch_name = "arm64e" if cpusub == 2 else "arm64"
    flags = CS_ADHOC | CS_HARD | CS_KILL | (0 if args.no_runtime else CS_RUNTIME)
    est_sb, _ = build_superblob(raw, args.ident, args.team, flags, tb, tl, args.entitlements)
    alloc_sz = (len(est_sb) + 15) & ~15

    tmp_alloc = args.path + ".csalloc"
    tmp_out = args.path + ".cssigned"
    try:
        subprocess.run(
            [CODESIGN_ALLOCATE, "-i", args.path, "-a", arch_name, str(alloc_sz), "-o", tmp_alloc],
            check=True,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
        )
        allocated = open(tmp_alloc, "rb").read()
        cs_off, cs_sz, tb2, tl2 = find_lc_cs_and_text(allocated)
        if cs_off is None or cs_sz < len(est_sb):
            raise RuntimeError(f"bad allocated LC_CODE_SIGNATURE off={cs_off} sz={cs_sz} need={len(est_sb)}")
        # Sign the exact allocated bytes [0, cs_off) so header/LC_CODE_SIGNATURE changes are covered!
        sb, cdhash = build_superblob(allocated[:cs_off], args.ident, args.team, flags, tb2, tl2, args.entitlements)
        if len(sb) > cs_sz:
            raise RuntimeError(f"SuperBlob grew past allocation: {len(sb)} > {cs_sz}")
        final = bytearray(allocated)
        final[cs_off:cs_off + cs_sz] = sb + b"\x00" * (cs_sz - len(sb))
        with open(tmp_out, "wb") as f:
            f.write(final)
        os.chmod(tmp_out, os.stat(args.path).st_mode & 0o777)
        os.replace(tmp_out, args.path)
        if not args.quiet:
            print(f"  signed {os.path.basename(args.path)}: ident={args.ident} cs={len(sb)}/{cs_sz} cdhash={cdhash.hex()}")
    finally:
        for p in (tmp_alloc, tmp_out):
            if os.path.exists(p):
                os.unlink(p)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
