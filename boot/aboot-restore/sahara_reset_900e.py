#!/home/amamiya/Dev-ws/tools/edl-venv/bin/python3
"""Instant USB soft-reset out of Qualcomm 05c6:900e (Sahara v2 memory debug mode)."""
import struct, sys, usb.core, usb.util

dev = usb.core.find(idVendor=0x05c6, idProduct=0x900e)
if dev is None:
    print("05c6:900e device not found", file=sys.stderr)
    sys.exit(1)

if dev.is_kernel_driver_active(0):
    dev.detach_kernel_driver(0)
dev.set_configuration()
cfg = dev.get_active_configuration()
intf = cfg[(0, 0)]
ep_out = usb.util.find_descriptor(
    intf, custom_match=lambda e: usb.util.endpoint_direction(e.bEndpointAddress) == usb.util.ENDPOINT_OUT
)
ep_in = usb.util.find_descriptor(
    intf, custom_match=lambda e: usb.util.endpoint_direction(e.bEndpointAddress) == usb.util.ENDPOINT_IN
)

drained = 0
for _ in range(256):
    try:
        drained += len(ep_in.read(16384, timeout=100))
    except usb.core.USBTimeoutError:
        break
if drained:
    print(f"Drained {drained} bytes from ep_in")

# Send SAHARA_RESET_REQ (cmd=7, len=8)
ep_out.write(struct.pack("<II", 7, 8), timeout=2000)
try:
    resp = ep_in.read(64, timeout=1000)
    print("Sahara reset resp:", bytes(resp).hex())
except Exception as e:
    print("Reset sent (device rebooting):", e)
