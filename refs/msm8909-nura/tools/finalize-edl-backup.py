#!/usr/bin/env python3
"""Validate an EDL partition dump and make verified per-image zstd copies."""

import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import xml.etree.ElementTree as ET


def sha256_file(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as source:
        for block in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def sha256_decompressed(path: Path) -> str:
    digest = hashlib.sha256()
    process = subprocess.Popen(["zstd", "-dc", str(path)], stdout=subprocess.PIPE)
    assert process.stdout is not None
    for block in iter(lambda: process.stdout.read(1024 * 1024), b""):
        digest.update(block)
    if process.wait() != 0:
        raise RuntimeError(f"Could not decompress {path}")
    return digest.hexdigest()


def main(base: Path) -> None:
    raw = base / "raw"
    compressed = base / "compressed"
    compressed.mkdir(mode=0o700, exist_ok=True)
    expected = {}
    for item in ET.parse(raw / "rawprogram0.xml").getroot().findall("program"):
        name = item.attrib["filename"]
        # EDL emits symbolic GPT offsets and shorter GPT metadata dumps. Keep
        # those images, but validate partition payloads against exact sectors.
        if name in {"gpt_main0.bin", "gpt_backup0.bin"}:
            continue
        expected[name] = {
            "label": item.attrib["label"],
            "start_sector": int(item.attrib["start_sector"]),
            "expected_bytes": int(item.attrib["num_partition_sectors"])
            * int(item.attrib["SECTOR_SIZE_IN_BYTES"]),
        }

    missing = sorted(set(expected) - {path.name for path in raw.glob("*.bin")})
    if missing:
        raise RuntimeError(f"Missing partition images: {', '.join(missing)}")

    manifest = {"source": "Qualcomm EDL 9008 / Firehose / eMMC", "images": []}
    for path in sorted(raw.glob("*.bin")):
        metadata = expected.get(path.name, {})
        if not metadata and path.name not in {"gpt_main0.bin", "gpt_backup0.bin"}:
            raise RuntimeError(f"Unexpected image: {path.name}")
        size = path.stat().st_size
        if metadata and size != metadata["expected_bytes"]:
            raise RuntimeError(f"Size mismatch for {path.name}: {size} != {metadata['expected_bytes']}")

        raw_hash = sha256_file(path)
        output = compressed / f"{path.name}.zst"
        subprocess.run(["zstd", "-q", "-3", "-T2", "--check", "-f", str(path), "-o", str(output)], check=True)
        if sha256_decompressed(output) != raw_hash:
            raise RuntimeError(f"Decompressed hash mismatch for {path.name}")
        output.chmod(0o600)
        entry = {
            "name": path.name,
            "bytes": size,
            "sha256": raw_hash,
            "compressed_name": output.name,
            "compressed_bytes": output.stat().st_size,
            "compressed_sha256": sha256_file(output),
            **metadata,
        }
        manifest["images"].append(entry)
        print(f"Verified {path.name}: {size} bytes -> {entry['compressed_bytes']} bytes", flush=True)

    temporary = base / "manifest.json.tmp"
    temporary.write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n")
    temporary.chmod(0o600)
    os.replace(temporary, base / "manifest.json")
    print(f"Finished {len(manifest['images'])} images", flush=True)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: finalize-edl-backup.py BACKUP_DIRECTORY")
    main(Path(sys.argv[1]).resolve())
