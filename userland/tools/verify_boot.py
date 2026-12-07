#!/usr/bin/env python3
import os
import re
import struct
import subprocess
import sys
import usb.core
import usb.util

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../..'))
FB = os.environ.get('FASTBOOT', '/home/amamiya/Dev-ws/tools/platform-tools/fastboot')
KBIN = os.environ.get(
    'XNU_KERNEL_BIN',
    os.path.join(ROOT, 'xnu10063-port/xnu-10063/BUILD/obj/RELEASE_ARM_MSM8909/mach.release.msm8909'),
)
SERIAL = os.environ.get('DEVICE_SERIAL', 'dacbce4')
tag = sys.argv[1] if len(sys.argv) > 1 else 'B437'

class FastbootBulkReader:
    def __init__(self, serial):
        self.dev = None
        self.intf_num = None
        self.ep_out = None
        self.ep_in = None
        for d in usb.core.find(find_all=True, idVendor=0x18d1, idProduct=0xd00d):
            try:
                if d.serial_number != serial:
                    continue
                cfg = d.get_active_configuration()
                for intf in cfg:
                    if intf.bInterfaceClass == 0xff and intf.bInterfaceSubClass == 0x42 and intf.bInterfaceProtocol == 0x03:
                        self.dev = d
                        self.intf_num = intf.bInterfaceNumber
                        self.ep_out = usb.util.find_descriptor(intf, custom_match=lambda e: usb.util.endpoint_direction(e.bEndpointAddress) == usb.util.ENDPOINT_OUT)
                        self.ep_in = usb.util.find_descriptor(intf, custom_match=lambda e: usb.util.endpoint_direction(e.bEndpointAddress) == usb.util.ENDPOINT_IN)
                        usb.util.claim_interface(d, self.intf_num)
                        return
            except Exception:
                continue

    def readl(self, addr):
        assert 0x80000000 <= addr <= 0xbfffffff, hex(addr)
        if self.ep_out is None:
            out = subprocess.run([FB, '-s', SERIAL, 'oem', 'debug', 'readl', hex(addr)], capture_output=True, text=True, timeout=15)
            for line in (out.stdout + out.stderr).splitlines():
                line = line.replace('(bootloader)', '').strip()
                if line.startswith(('0x', '0X')):
                    return int(line.split()[-1], 16) & 0xFFFFFFFF
            return 0
        self.ep_out.write(('oem debug readl ' + hex(addr)).encode('ascii'), timeout=2000)
        val = 0
        while True:
            pkt = bytes(self.ep_in.read(512, timeout=2000))
            if pkt.startswith(b'INFO'):
                s = pkt[4:].decode('latin1', errors='ignore').strip()
                if s.startswith(('0x', '0X')):
                    val = int(s.split()[-1], 16) & 0xFFFFFFFF
            elif pkt.startswith((b'OKAY', b'FAIL')):
                break
        return val

    def close(self):
        if self.dev is not None:
            try:
                usb.util.release_interface(self.dev, self.intf_num)
                usb.util.dispose_resources(self.dev)
            except Exception:
                pass

devs = subprocess.run([FB, 'devices'], capture_output=True, text=True, check=True).stdout.strip()
print(f'{tag}_PRE:', devs)
assert SERIAL in devs

nm = subprocess.run(['llvm-nm', KBIN], capture_output=True, text=True, check=True)
syms = {}
for ln in nm.stdout.splitlines():
    ps = ln.split()
    if len(ps) == 3 and ps[2].startswith('_m2_mirror_'):
        syms[ps[2]] = int(ps[0], 16)

hdr, data = syms['_m2_mirror_hdr'], syms['_m2_mirror_data']
rdr = FastbootBulkReader(SERIAL)
try:
    head, total, magic = rdr.readl(hdr), rdr.readl(hdr + 4), rdr.readl(hdr + 8)
    print(f'{tag}_MIRROR: hdr={hex(hdr)} data={hex(data)} magic={hex(magic)} wpos={hex(head)} total={hex(total)}')
    assert magic == 0x584E5530

    RBUF = 0xF000
    n = min(total, 36000)
    start = (head - n) % RBUF
    wa = start & ~3
    buf = bytearray()
    for i in range((n + (start - wa) + 3) // 4):
        buf += struct.pack('<I', rdr.readl(data + ((wa + i * 4) % RBUF)) or 0)
finally:
    rdr.close()

txt = bytes(buf)[start - wa:start - wa + n].decode('latin1', errors='replace')
print(f'{tag}_CON_MARKERS:', re.findall(r'CON:[^;]+', txt))
print(f'{tag}_EXITS:', re.findall(r'EXIT:[0-9a-fA-F]+', txt))
assert 'CON:SPAWN_TFP_DYLDINFO_OK!' in txt
assert 'CON:POSIX_SPAWN_DBG_OK!' in txt
assert 'CON:DYLD_DLOPEN_PROCINFO_OK!' in txt
assert 'CON:LIBDYLD_PROC_XPC_OK!' in txt
assert 'CON:GCD_WORKQ_FILEPORT_DLCLOSE_OK!' in txt
assert 'CON:DISPATCH_GUARD_XPC_OK!' in txt
assert 'CON:UNFAIR_KEV64_VOUCHER_OK!' in txt
assert 'CON:DISPATCH_SRC_NOTIFY_OK!' in txt
assert 'CON:KDEBUG_WORKINT_BPLIST_OK!' in txt
assert 'CON:SIGNPOST_RT_CF_OK!' in txt
assert 'CON:CFRUNLOOP_COALITION_LEDGER_OK!' in txt
assert 'CON:MKTIMER_COAL_LEDGER_OK!' in txt
assert 'CON:EVENTLINK_JETSAM_KCDATA_OK!' in txt
assert 'CON:EVLINK_JETSAM_OSREASON_OK!' in txt
assert 'EXIT:0000006c' in txt
assert 'EXIT:000000ac' in txt
assert 'EXIT:0000006d' in txt
assert 'EXIT:000000ad' in txt
assert 'EXIT:0000006e' in txt
assert 'EXIT:000000ae' in txt
assert 'EXIT:0000006f' in txt
assert 'EXIT:000000af' in txt
assert 'EXIT:00000070' in txt
assert 'EXIT:000000b0' in txt
assert 'EXIT:00000071' in txt
assert 'EXIT:000000b1' in txt
assert 'EXIT:00000072' in txt
assert 'EXIT:000000b2' in txt
assert 'EXIT:0000002c' in txt
print(f'{tag}_VERIFIED_OK!')
