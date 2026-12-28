#!/usr/bin/env bash
# Non-persistent 'fastboot boot' with auto-return polling back to lk2nd fastboot.
# Automatically rides through brief PM8909 05c6:f006 USB pre-charge cycles (zero manual resets).
# SAFETY: Never flashes or erases partitions.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

img="${1:-${LATEST_IMG}}"
test -f "${img}" || { echo "[ERROR] Image not found: ${img}" >&2; exit 1; }

python3 -u -c '
import subprocess, sys, time
fb, serial, img = sys.argv[1], sys.argv[2], sys.argv[3]
t0 = time.time()
r = subprocess.run([fb, "-s", serial, "boot", img], capture_output=True, text=True, timeout=20)
print("FASTBOOT_BOOT:", r.returncode, (r.stdout + r.stderr).strip())
assert r.returncode == 0
time.sleep(4.0)
# Milestone #530 (90 PIE suites + 12 ARM64/iOS 18 guests): allow ample margin past ~260-285s full boot.
deadline = time.time() + 380.0
extended_f006 = False
while time.time() < deadline:
    d = subprocess.run([fb, "devices"], capture_output=True, text=True, timeout=5).stdout.strip()
    if serial in d:
        print(f"AUTO_RETURNED_FASTBOOT elapsed={time.time()-t0:.1f}s devs={d}")
        sys.exit(0)
    if not extended_f006:
        u = subprocess.run(["lsusb"], capture_output=True, text=True, timeout=5).stdout
        if "05c6:f006" in u:
            deadline = max(deadline, time.time() + 95.0)
            extended_f006 = True
    time.sleep(1.0)
raise SystemExit("TIMEOUT_WAITING_FOR_FASTBOOT")
' "${FASTBOOT}" "${DEVICE_SERIAL}" "${img}"
