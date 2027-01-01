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
    os.path.join(ROOT, 'kernel/xnu-10063-port/xnu-10063/BUILD/obj/RELEASE_ARM_MSM8909/mach.release.msm8909'),
)
SERIAL = os.environ.get('DEVICE_SERIAL', 'dacbce4')
tag = sys.argv[1] if len(sys.argv) > 1 else 'B448'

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
                        usb.util.claim_interface(d, intf.bInterfaceNumber)
                        self.dev = d
                        self.intf_num = intf.bInterfaceNumber
                        self.ep_out = usb.util.find_descriptor(intf, custom_match=lambda e: usb.util.endpoint_direction(e.bEndpointAddress) == usb.util.ENDPOINT_OUT)
                        self.ep_in = usb.util.find_descriptor(intf, custom_match=lambda e: usb.util.endpoint_direction(e.bEndpointAddress) == usb.util.ENDPOINT_IN)
                        return
            except Exception:
                continue

    def _oem_hex(self, cmd, addr, mask):
        assert 0x80000000 <= addr <= 0xbfffffff, hex(addr)
        if self.ep_out is None:
            out = subprocess.run([FB, '-s', SERIAL, 'oem', 'debug', cmd, hex(addr)], capture_output=True, text=True, timeout=15)
            for line in (out.stdout + out.stderr).splitlines():
                line = line.replace('(bootloader)', '').strip()
                if line.startswith(('0x', '0X')):
                    return int(line.split()[-1], 16) & mask
            return 0
        self.ep_out.write(('oem debug ' + cmd + ' ' + hex(addr)).encode('ascii'), timeout=2000)
        val = 0
        while True:
            pkt = bytes(self.ep_in.read(512, timeout=2000))
            if pkt.startswith(b'INFO'):
                s = pkt[4:].decode('latin1', errors='ignore').strip()
                if s.startswith(('0x', '0X')):
                    val = int(s.split()[-1], 16) & mask
            elif pkt.startswith((b'OKAY', b'FAIL')):
                break
        return val

    def readl(self, addr):
        return self._oem_hex('readl', addr, 0xFFFFFFFF)

    def readq(self, addr):
        return self._oem_hex('readq', addr, 0xFFFFFFFFFFFFFFFF)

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
    head, total, magic, ctotal = rdr.readl(hdr), rdr.readl(hdr + 4), rdr.readl(hdr + 8), rdr.readl(hdr + 12)
    print(f'{tag}_MIRROR: hdr={hex(hdr)} data={hex(data)} magic={hex(magic)} wpos={hex(head)} total={hex(total)} con_total={hex(ctotal)}')
    assert magic == 0x584E5530

    if ctotal > 0:
        RBUF = 0x4000
        rdata = data + 0x14000
        rhead = ctotal % RBUF
        n = min(ctotal, RBUF)
    else:
        RBUF = 0x18000
        rdata = data
        rhead = head
        n = min(total, 70000)

    start = (rhead - n) % RBUF
    wa = start & ~3
    buf = bytearray()
    total_words = (n + (start - wa) + 3) // 4
    i = 0
    while i < total_words:
        off = (wa + i * 4) % RBUF
        addr = rdata + off
        if (i + 1 < total_words) and (off + 8 <= RBUF) and ((addr & 7) == 0):
            buf += struct.pack('<Q', rdr.readq(addr) or 0)
            i += 2
        else:
            buf += struct.pack('<I', rdr.readl(addr) or 0)
            i += 1
finally:
    rdr.close()

txt = bytes(buf)[start - wa:start - wa + n].decode('latin1', errors='replace')
print(f'{tag}_CON_MARKERS:', re.findall(r'CON:[^;]+', txt))
print(f'{tag}_EXITS:', re.findall(r'EXIT:[0-9a-fA-F]+', txt))
if os.environ.get('MSM_VERIFY_FAST', '0') == '1':
    assert 'CON:C_SIG_OK!' in txt
    assert 'CON:EXT4_VFS_OK!' in txt
    assert 'CON:FB0_DEV_OK!' in txt
    assert 'CON:INET_TCP_OK!' in txt
    assert 'CON:D24_COALITION_POLICY_556_557_OK!' in txt
    assert 'CON:CFRUNLOOP_COALITION_LEDGER_OK!' in txt
    assert 'CON:MKTIMER_COAL_LEDGER_OK!' in txt
    assert 'CON:D24_MEMSTAT_PRIORITY_V2_CMD35_OK!' in txt
    assert 'CON:D24_MEMSTAT_KILL_COUNTS_CMD37_OK!' in txt
    assert 'CON:D24_ZPRINT_CMD32_34_OK!' in txt
    assert 'CON:IOS18_PRODUCTVER_OK!' in txt
    assert 'CON:ARM64_IOS18_EXEC_OK!' in txt
    assert 'CON:ARM64_IOS18_SYSCALLS_OK!' in txt
    assert 'CON:ARM64_IOS18_KERNEL_EXEC_OK!' in txt
    assert 'CON:IOS18_FP_NEON_OK!' in txt
    assert 'CON:IOS18_DYN64_OK!' in txt
    assert 'CON:IOS18_LCD64_OK!' in txt
    assert 'CON:IOS18_DYN64_KERNEL_OK!' in txt
    assert 'CON:IOS18_ARM64E_OK!' in txt
    assert 'CON:IOS18_ARM64E_KERNEL_OK!' in txt
    assert 'CON:IOS18_DLOPEN64_OK!' in txt
    assert 'CON:IOS18_POSIX_NET_OK!' in txt
    assert 'CON:IOS18_OBJC_UIKIT_OK!' in txt
    assert 'CON:IOS18_OBJC_UIKIT_KERNEL_OK!' in txt
    assert 'CON:IOS18_FAT_UNIV_OK!' in txt
    assert 'CON:IOS18_CLASSIC_DYLD_OK!' in txt
    assert 'CON:IOS18_CLASSIC_KERNEL_OK!' in txt
    assert 'CON:IOS18_MT_GCD_OK!' in txt
    assert 'CON:IOS18_ARC_BLOCKS_CPP_OK!' in txt
    assert 'CON:IOS18_MODERN_UIKIT_OK!' in txt
    assert 'CON:IOS18_MODERN_KERNEL_OK!' in txt
    assert 'CON:IOS18_STD_LIBC_GCD_OK!' in txt
    assert 'CON:IOS18_STD_OBJC_OK!' in txt
    assert 'CON:IOS18_STD_JSON_ISA_OK!' in txt
    assert 'CON:IOS18_STD_KERNEL_OK!' in txt
    assert 'CON:IOS18_RT64_SYNC_GCD_OK!' in txt
    assert 'CON:IOS18_RT64_FOUND_OK!' in txt
    assert 'CON:IOS18_RT64_ISA_OK!' in txt
    assert 'CON:IOS18_RT64_ATEXIT_OK!' in txt
    assert 'CON:IOS18_RT64_KERNEL_OK!' in txt
    assert 'CON:IOS18_APPS64_STDIO_MATH_OK!' in txt
    assert 'CON:IOS18_APPS64_OBJC_DYLD_OK!' in txt
    assert 'CON:IOS18_APPS64_FOUND_FS_OK!' in txt
    assert 'CON:IOS18_APPS64_ISA_OK!' in txt
    assert 'CON:IOS18_APPS64_KERNEL_OK!' in txt
    assert 'CON:IOS18_FW64_LIBC_MATH_DIR_OK!' in txt
    assert 'CON:IOS18_FW64_OBJC_FOUND_PLIST_OK!' in txt
    assert 'CON:IOS18_FW64_UIKIT_VC_OK!' in txt
    assert 'CON:IOS18_FW64_KERNEL_OK!' in txt
    assert 'CON:IOS18_UI64_SYS_CXX_GCD_OK!' in txt
    assert 'CON:IOS18_UI64_OBJC_FOUND_XML_OK!' in txt
    assert 'CON:IOS18_UI64_UIKIT_TABS_TBL_OK!' in txt
    assert 'CON:IOS18_UI64_KERNEL_OK!' in txt
    assert 'CON:IOS18_ECO64_ABI_CRYPTO_ZLIB_OK!' in txt
    assert 'CON:IOS18_ECO64_CF_FOUND_REGEX_OK!' in txt
    assert 'CON:IOS18_ECO64_UIKIT_MODAL_SEG_OK!' in txt
    assert 'CON:IOS18_ECO64_KERNEL_OK!' in txt
    assert 'CON:IOS18_NET64_ISA_CRYPTO_ZLIB_OK!' in txt
    assert 'CON:IOS18_NET64_OBJC_FOUND_CODER_OK!' in txt
    assert 'CON:IOS18_NET64_URLSESSION_HTTP_OK!' in txt
    assert 'CON:IOS18_NET64_CG_FB0_OK!' in txt
    assert 'CON:IOS18_NET64_KERNEL_OK!' in txt
    assert 'CON:IOS18_EH64_ISA_CRYPTO_STREAM_OK!' in txt
    assert 'CON:IOS18_EH64_OBJC_TRY_FWD_OK!' in txt
    assert 'CON:IOS18_EH64_FOUND_HTTP_OK!' in txt
    assert 'CON:IOS18_EH64_CG_AUTOLAYOUT_FB0_OK!' in txt
    assert 'CON:IOS18_EH64_KERNEL_OK!' in txt
    assert 'CON:IOS18_CPP64_ISA_NET_CRYPTO_OK!' in txt
    assert 'CON:IOS18_CPP64_EXCEPT_RTTI_OK!' in txt
    assert 'CON:IOS18_CPP64_OBJC_KVO_NET6_OK!' in txt
    assert 'CON:IOS18_CPP64_ANCHOR_CG_FB0_OK!' in txt
    assert 'CON:IOS18_CPP64_KERNEL_OK!' in txt
    assert 'CON:IOS18_STDCXX64_ISA_AEAD_OK!' in txt
    assert 'CON:IOS18_STDCXX64_CXXABI_OK!' in txt
    assert 'CON:IOS18_STDCXX64_KVO_OBJC_HTTP_OK!' in txt
    assert 'CON:IOS18_STDCXX64_UI_LAYOUT_FB0_OK!' in txt
    assert 'CON:IOS18_STDCXX64_KERNEL_OK!' in txt
    assert 'CON:IOS18_CRYPTO64_KEX_KDF_SHA3_OK!' in txt
    assert 'CON:IOS18_CRYPTO64_EXCPTR_OBJC_OK!' in txt
    assert 'CON:IOS18_CRYPTO64_URLDL_PROG_OK!' in txt
    assert 'CON:IOS18_CRYPTO64_CG2D_FB0_OK!' in txt
    assert 'CON:IOS18_CRYPTO64_KERNEL_OK!' in txt
    assert 'CON:IOS18_ED25519_SIGN_SHAKE_OK!' in txt
    assert 'CON:IOS18_ED25519_OBJC_FOUND_OK!' in txt
    assert 'CON:IOS18_ED25519_CG_UIKIT_FB0_OK!' in txt
    assert 'CON:IOS18_ED25519_KERNEL_OK!' in txt
    assert 'CON:IOS18_P256_HKDF_POSIX_OK!' in txt
    assert 'CON:IOS18_P256_OBJC_FOUND_OK!' in txt
    assert 'CON:IOS18_P256_LAYER_UIKIT_FB0_OK!' in txt
    assert 'CON:IOS18_P256_KERNEL_OK!' in txt
    assert 'CON:IOS18_ADAPT_INTERPOSE_OK!' in txt
    assert 'CON:IOS18_ADAPT_INLINE_HOOK_OK!' in txt
    assert 'CON:IOS18_ADAPT_OBJC_HOOK_FB0_OK!' in txt
    assert 'CON:IOS18_ADAPT_KERNEL_OK!' in txt
    assert 'CON:IOS18_REBIND_MACHO_DYLD_OK!' in txt
    assert 'CON:IOS18_REBIND_FISHHOOK_DLOPEN_OK!' in txt
    assert 'CON:IOS18_REBIND_BRANCH_HOOK_FB0_OK!' in txt
    assert 'CON:IOS18_REBIND_KERNEL_OK!' in txt
    assert 'CON:IOS18_TWEAK_MSFIND_OK!' in txt
    assert 'CON:IOS18_TWEAK_CHAIN_HOOK_OK!' in txt
    assert 'CON:IOS18_TWEAK_OBJC_SUBSTRATE_FB0_OK!' in txt
    assert 'CON:IOS18_TWEAK_KERNEL_OK!' in txt
    assert 'CON:IOS18_AOB_PTHREAD_STD_OK!' in txt
    assert 'CON:IOS18_AOB_SIG_HOOK_OK!' in txt
    assert 'CON:IOS18_AOB_ARM64E_PAC_FB0_OK!' in txt
    assert 'CON:IOS18_AOB_KERNEL_OK!' in txt
    assert 'CON:IOS18_LUA515_VM_STDLIB_OK!' in txt
    assert 'CON:IOS18_LUA515_MSHOOK_OK!' in txt
    assert 'CON:IOS18_LUA515_KERNEL_OK!' in txt
    assert re.search(r'CON:JIT_STAT ios18_ed25519_64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
    assert re.search(r'CON:JIT_STAT ios18_p256_64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
    assert re.search(r'CON:JIT_STAT ios18_lua64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
    assert 'CON:IOS18_HW64_QARMA_PAC_OK!' in txt
    assert 'CON:IOS18_HW64_DSC_OK!' in txt
    assert 'CON:IOS18_HW64_IOKIT_METAL_OK!' in txt
    assert 'CON:IOS18_HW64_KERNEL_OK!' in txt
    assert 'CON:IOS18_TLS_X509_OK!' in txt
    assert 'CON:IOS18_TLS12_HTTPS_OK!' in txt
    assert 'CON:IOS18_TLS_MSHOOK_OK!' in txt
    assert 'CON:IOS18_TLS_KERNEL_OK!' in txt
    assert re.search(r'CON:JIT_STAT ios18_tls64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
    assert 'CON:IOS18_CS64_CSOPS_OK!' in txt
    assert 'CON:IOS18_CS64_TAMPER_REJECT_OK!' in txt
    assert 'CON:IOS18_CS64_DSCZLIB_OK!' in txt
    assert 'CON:IOS18_CS64_KERNEL_OK!' in txt
    assert 'CON:IOS18_CURL_ZLIB_OK!' in txt
    assert 'CON:IOS18_CURL_HTTPS_GZIP_OK!' in txt
    assert 'CON:IOS18_CURL_MSHOOK_OK!' in txt
    assert 'CON:IOS18_CURL_KERNEL_OK!' in txt
    assert re.search(r'CON:JIT_STAT ios18_curl64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
    assert 'CON:IOS18_ECO2_BUNDLE_OK!' in txt
    assert 'CON:IOS18_ECO2_LIBS_OK!' in txt
    assert 'CON:IOS18_ECO2_LV_HOOK_OK!' in txt
    assert 'CON:IOS18_ECO2_KERNEL_OK!' in txt
    assert 'CON:IOS18_H2_NGHTTP2_OK!' in txt
    assert 'CON:IOS18_H2_ZSTD_PCRE_OK!' in txt
    assert 'CON:IOS18_H2_MSHOOK_OK!' in txt
    assert 'CON:IOS18_H2_KERNEL_OK!' in txt
    assert 'CON:IOS18_JS_UCODE_OK!' in txt
    assert 'CON:IOS18_JS_SODIUM_OK!' in txt
    assert 'CON:IOS18_JS_LZMA_YAML_OK!' in txt
    assert 'CON:IOS18_JS_MSHOOK_OK!' in txt
    assert 'CON:IOS18_JS_KERNEL_OK!' in txt
    assert 'CON:IOS18_D24_SYSCALLS_OK!' in txt
    assert 'CON:IOS18_D24_LIBEV_OK!' in txt
    assert 'CON:IOS18_D24_LIBS_OK!' in txt
    assert 'CON:IOS18_D24_MSHOOK_OK!' in txt
    assert 'CON:IOS18_D24_KERNEL_OK!' in txt
    assert 'CON:IOS18_V7K_OK!' in txt
    assert 'CON:IOS18_V7K_KERNEL_OK!' in txt
    assert 'CON:IOS18_ECO3_NETTLE_OK!' in txt
    assert 'CON:IOS18_ECO3_CARES_OK!' in txt
    assert 'CON:IOS18_ECO3_DAG_OK!' in txt
    assert 'CON:IOS18_ECO3_MSHOOK_OK!' in txt
    assert 'CON:IOS18_ECO3_KERNEL_OK!' in txt
    assert 'CON:IOS18_E64_AUTH_PAC_OK!' in txt
    assert 'CON:IOS18_E64_KERNEL_OK!' in txt
    assert 'CON:IOS18_V7K_DYN_OK!' in txt
    assert 'CON:IOS18_V7K_DYN_KERNEL_OK!' in txt
    assert 'CON:IOS18_TLS13_WOLF_OK!' in txt
    assert 'CON:IOS18_TLS13_GMP_OK!' in txt
    assert 'CON:IOS18_TLS13_UDNS_USIGN_OK!' in txt
    assert 'CON:IOS18_TLS13_MSHOOK_OK!' in txt
    assert 'CON:IOS18_TLS13_KERNEL_OK!' in txt
    assert 'CON:IOS18_E64_OBJC_OK!' in txt
    assert 'CON:IOS18_E64_OBJC_KERNEL_OK!' in txt
    assert 'CON:IOS18_ECO4_UCL_OK!' in txt
    assert 'CON:IOS18_ECO4_LUCIHTTP_OK!' in txt
    assert 'CON:IOS18_ECO4_UUID_OK!' in txt
    assert 'CON:IOS18_ECO4_USTREAM_OK!' in txt
    assert 'CON:IOS18_ECO4_MSHOOK_OK!' in txt
    assert 'CON:IOS18_ECO4_KERNEL_OK!' in txt
    assert 'CON:EVENTLINK_JETSAM_KCDATA_OK!' in txt
    assert 'CON:EVLINK_JETSAM_OSREASON_OK!' in txt
    assert 'CON:EXRD_EXTRA_MSH_OK!' in txt
    assert 'CON:SPRINGUI_3PAGE_OK!' in txt
    assert 'CON:SPRINGUI_FB0_OK!' in txt
    assert 'CON:MSH_IPC_SHELL_OK!' in txt
    assert 'CON:MSH_TCP6_SHELL_OK!' in txt
    assert 'CON:EXRD_MSH_EXEC_OK!' in txt
    assert 'CON:MSM_FAST_BOOT_OK!' in txt
    print(f'{tag}_FAST_VERIFIED_OK!')
    sys.exit(0)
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
assert 'CON:D24_COALITION_POLICY_556_557_OK!' in txt
assert 'CON:D24_MEMSTAT_PRIORITY_V2_CMD35_OK!' in txt
assert 'CON:D24_MEMSTAT_KILL_COUNTS_CMD37_OK!' in txt
assert 'CON:D24_ZPRINT_CMD32_34_OK!' in txt
assert 'CON:IOS18_PRODUCTVER_OK!' in txt
assert 'CON:ARM64_IOS18_EXEC_OK!' in txt
assert 'CON:ARM64_IOS18_SYSCALLS_OK!' in txt
assert 'CON:ARM64_IOS18_KERNEL_EXEC_OK!' in txt
assert 'CON:IOS18_FP_NEON_OK!' in txt
assert 'CON:IOS18_DYN64_OK!' in txt
assert 'CON:IOS18_LCD64_OK!' in txt
assert 'CON:IOS18_DYN64_KERNEL_OK!' in txt
assert 'CON:IOS18_ARM64E_OK!' in txt
assert 'CON:IOS18_ARM64E_KERNEL_OK!' in txt
assert 'CON:IOS18_DLOPEN64_OK!' in txt
assert 'CON:IOS18_POSIX_NET_OK!' in txt
assert 'CON:IOS18_OBJC_UIKIT_OK!' in txt
assert 'CON:IOS18_OBJC_UIKIT_KERNEL_OK!' in txt
assert 'CON:IOS18_FAT_UNIV_OK!' in txt
assert 'CON:IOS18_CLASSIC_DYLD_OK!' in txt
assert 'CON:IOS18_CLASSIC_KERNEL_OK!' in txt
assert 'CON:IOS18_MT_GCD_OK!' in txt
assert 'CON:IOS18_ARC_BLOCKS_CPP_OK!' in txt
assert 'CON:IOS18_MODERN_UIKIT_OK!' in txt
assert 'CON:IOS18_MODERN_KERNEL_OK!' in txt
assert 'CON:IOS18_STD_LIBC_GCD_OK!' in txt
assert 'CON:IOS18_STD_OBJC_OK!' in txt
assert 'CON:IOS18_STD_JSON_ISA_OK!' in txt
assert 'CON:IOS18_STD_KERNEL_OK!' in txt
assert 'CON:IOS18_RT64_SYNC_GCD_OK!' in txt
assert 'CON:IOS18_RT64_FOUND_OK!' in txt
assert 'CON:IOS18_RT64_ISA_OK!' in txt
assert 'CON:IOS18_RT64_ATEXIT_OK!' in txt
assert 'CON:IOS18_RT64_KERNEL_OK!' in txt
assert 'CON:IOS18_APPS64_STDIO_MATH_OK!' in txt
assert 'CON:IOS18_APPS64_OBJC_DYLD_OK!' in txt
assert 'CON:IOS18_APPS64_FOUND_FS_OK!' in txt
assert 'CON:IOS18_APPS64_ISA_OK!' in txt
assert 'CON:IOS18_APPS64_KERNEL_OK!' in txt
assert 'CON:IOS18_FW64_LIBC_MATH_DIR_OK!' in txt
assert 'CON:IOS18_FW64_OBJC_FOUND_PLIST_OK!' in txt
assert 'CON:IOS18_FW64_UIKIT_VC_OK!' in txt
assert 'CON:IOS18_FW64_KERNEL_OK!' in txt
assert 'CON:IOS18_UI64_SYS_CXX_GCD_OK!' in txt
assert 'CON:IOS18_UI64_OBJC_FOUND_XML_OK!' in txt
assert 'CON:IOS18_UI64_UIKIT_TABS_TBL_OK!' in txt
assert 'CON:IOS18_UI64_KERNEL_OK!' in txt
assert 'CON:IOS18_ECO64_ABI_CRYPTO_ZLIB_OK!' in txt
assert 'CON:IOS18_ECO64_CF_FOUND_REGEX_OK!' in txt
assert 'CON:IOS18_ECO64_UIKIT_MODAL_SEG_OK!' in txt
assert 'CON:IOS18_ECO64_KERNEL_OK!' in txt
assert 'CON:IOS18_NET64_ISA_CRYPTO_ZLIB_OK!' in txt
assert 'CON:IOS18_NET64_OBJC_FOUND_CODER_OK!' in txt
assert 'CON:IOS18_NET64_URLSESSION_HTTP_OK!' in txt
assert 'CON:IOS18_NET64_CG_FB0_OK!' in txt
assert 'CON:IOS18_NET64_KERNEL_OK!' in txt
assert 'CON:IOS18_EH64_ISA_CRYPTO_STREAM_OK!' in txt
assert 'CON:IOS18_EH64_OBJC_TRY_FWD_OK!' in txt
assert 'CON:IOS18_EH64_FOUND_HTTP_OK!' in txt
assert 'CON:IOS18_EH64_CG_AUTOLAYOUT_FB0_OK!' in txt
assert 'CON:IOS18_EH64_KERNEL_OK!' in txt
assert 'CON:IOS18_CPP64_ISA_NET_CRYPTO_OK!' in txt
assert 'CON:IOS18_CPP64_EXCEPT_RTTI_OK!' in txt
assert 'CON:IOS18_CPP64_OBJC_KVO_NET6_OK!' in txt
assert 'CON:IOS18_CPP64_ANCHOR_CG_FB0_OK!' in txt
assert 'CON:IOS18_CPP64_KERNEL_OK!' in txt
assert 'CON:IOS18_STDCXX64_ISA_AEAD_OK!' in txt
assert 'CON:IOS18_STDCXX64_CXXABI_OK!' in txt
assert 'CON:IOS18_STDCXX64_KVO_OBJC_HTTP_OK!' in txt
assert 'CON:IOS18_STDCXX64_UI_LAYOUT_FB0_OK!' in txt
assert 'CON:IOS18_STDCXX64_KERNEL_OK!' in txt
assert 'CON:IOS18_CRYPTO64_KEX_KDF_SHA3_OK!' in txt
assert 'CON:IOS18_CRYPTO64_EXCPTR_OBJC_OK!' in txt
assert 'CON:IOS18_CRYPTO64_URLDL_PROG_OK!' in txt
assert 'CON:IOS18_CRYPTO64_CG2D_FB0_OK!' in txt
assert 'CON:IOS18_CRYPTO64_KERNEL_OK!' in txt
assert 'CON:IOS18_ED25519_SIGN_SHAKE_OK!' in txt
assert 'CON:IOS18_ED25519_OBJC_FOUND_OK!' in txt
assert 'CON:IOS18_ED25519_CG_UIKIT_FB0_OK!' in txt
assert 'CON:IOS18_ED25519_KERNEL_OK!' in txt
assert 'CON:IOS18_P256_HKDF_POSIX_OK!' in txt
assert 'CON:IOS18_P256_OBJC_FOUND_OK!' in txt
assert 'CON:IOS18_P256_LAYER_UIKIT_FB0_OK!' in txt
assert 'CON:IOS18_P256_KERNEL_OK!' in txt
assert 'CON:IOS18_ADAPT_INTERPOSE_OK!' in txt
assert 'CON:IOS18_ADAPT_INLINE_HOOK_OK!' in txt
assert 'CON:IOS18_ADAPT_OBJC_HOOK_FB0_OK!' in txt
assert 'CON:IOS18_ADAPT_KERNEL_OK!' in txt
assert 'CON:IOS18_REBIND_MACHO_DYLD_OK!' in txt
assert 'CON:IOS18_REBIND_FISHHOOK_DLOPEN_OK!' in txt
assert 'CON:IOS18_REBIND_BRANCH_HOOK_FB0_OK!' in txt
assert 'CON:IOS18_REBIND_KERNEL_OK!' in txt
assert 'CON:IOS18_TWEAK_MSFIND_OK!' in txt
assert 'CON:IOS18_TWEAK_CHAIN_HOOK_OK!' in txt
assert 'CON:IOS18_TWEAK_OBJC_SUBSTRATE_FB0_OK!' in txt
assert 'CON:IOS18_TWEAK_KERNEL_OK!' in txt
assert 'CON:IOS18_AOB_PTHREAD_STD_OK!' in txt
assert 'CON:IOS18_AOB_SIG_HOOK_OK!' in txt
assert 'CON:IOS18_AOB_ARM64E_PAC_FB0_OK!' in txt
assert 'CON:IOS18_AOB_KERNEL_OK!' in txt
assert 'CON:IOS18_LUA515_VM_STDLIB_OK!' in txt
assert 'CON:IOS18_LUA515_MSHOOK_OK!' in txt
assert 'CON:IOS18_LUA515_KERNEL_OK!' in txt
assert re.search(r'CON:JIT_STAT ios18_ed25519_64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
assert re.search(r'CON:JIT_STAT ios18_p256_64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
assert re.search(r'CON:JIT_STAT ios18_lua64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
assert 'CON:IOS18_HW64_QARMA_PAC_OK!' in txt
assert 'CON:IOS18_HW64_DSC_OK!' in txt
assert 'CON:IOS18_HW64_IOKIT_METAL_OK!' in txt
assert 'CON:IOS18_HW64_KERNEL_OK!' in txt
assert 'CON:IOS18_TLS_X509_OK!' in txt
assert 'CON:IOS18_TLS12_HTTPS_OK!' in txt
assert 'CON:IOS18_TLS_MSHOOK_OK!' in txt
assert 'CON:IOS18_TLS_KERNEL_OK!' in txt
assert re.search(r'CON:JIT_STAT ios18_tls64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
assert 'CON:IOS18_CS64_CSOPS_OK!' in txt
assert 'CON:IOS18_CS64_TAMPER_REJECT_OK!' in txt
assert 'CON:IOS18_CS64_DSCZLIB_OK!' in txt
assert 'CON:IOS18_CS64_KERNEL_OK!' in txt
assert 'CON:IOS18_CURL_ZLIB_OK!' in txt
assert 'CON:IOS18_CURL_HTTPS_GZIP_OK!' in txt
assert 'CON:IOS18_CURL_MSHOOK_OK!' in txt
assert 'CON:IOS18_CURL_KERNEL_OK!' in txt
assert re.search(r'CON:JIT_STAT ios18_curl64 blk=\d+ fl=\d+ pct=\d+% dis=0!', txt)
assert 'CON:IOS18_ECO2_BUNDLE_OK!' in txt
assert 'CON:IOS18_ECO2_LIBS_OK!' in txt
assert 'CON:IOS18_ECO2_LV_HOOK_OK!' in txt
assert 'CON:IOS18_ECO2_KERNEL_OK!' in txt
assert 'CON:IOS18_H2_NGHTTP2_OK!' in txt
assert 'CON:IOS18_H2_ZSTD_PCRE_OK!' in txt
assert 'CON:IOS18_H2_MSHOOK_OK!' in txt
assert 'CON:IOS18_H2_KERNEL_OK!' in txt
assert 'CON:IOS18_JS_UCODE_OK!' in txt
assert 'CON:IOS18_JS_SODIUM_OK!' in txt
assert 'CON:IOS18_JS_LZMA_YAML_OK!' in txt
assert 'CON:IOS18_JS_MSHOOK_OK!' in txt
assert 'CON:IOS18_JS_KERNEL_OK!' in txt
assert 'CON:IOS18_D24_SYSCALLS_OK!' in txt
assert 'CON:IOS18_D24_LIBEV_OK!' in txt
assert 'CON:IOS18_D24_LIBS_OK!' in txt
assert 'CON:IOS18_D24_MSHOOK_OK!' in txt
assert 'CON:IOS18_D24_KERNEL_OK!' in txt
assert 'CON:IOS18_V7K_OK!' in txt
assert 'CON:IOS18_V7K_KERNEL_OK!' in txt
assert 'CON:IOS18_ECO3_NETTLE_OK!' in txt
assert 'CON:IOS18_ECO3_CARES_OK!' in txt
assert 'CON:IOS18_ECO3_DAG_OK!' in txt
assert 'CON:IOS18_ECO3_MSHOOK_OK!' in txt
assert 'CON:IOS18_ECO3_KERNEL_OK!' in txt
assert 'CON:IOS18_E64_AUTH_PAC_OK!' in txt
assert 'CON:IOS18_E64_KERNEL_OK!' in txt
assert 'CON:IOS18_V7K_DYN_OK!' in txt
assert 'CON:IOS18_V7K_DYN_KERNEL_OK!' in txt
assert 'CON:IOS18_TLS13_WOLF_OK!' in txt
assert 'CON:IOS18_TLS13_GMP_OK!' in txt
assert 'CON:IOS18_TLS13_UDNS_USIGN_OK!' in txt
assert 'CON:IOS18_TLS13_MSHOOK_OK!' in txt
assert 'CON:IOS18_TLS13_KERNEL_OK!' in txt
assert 'CON:IOS18_E64_OBJC_OK!' in txt
assert 'CON:IOS18_E64_OBJC_KERNEL_OK!' in txt
assert 'CON:IOS18_ECO4_UCL_OK!' in txt
assert 'CON:IOS18_ECO4_LUCIHTTP_OK!' in txt
assert 'CON:IOS18_ECO4_UUID_OK!' in txt
assert 'CON:IOS18_ECO4_USTREAM_OK!' in txt
assert 'CON:IOS18_ECO4_MSHOOK_OK!' in txt
assert 'CON:IOS18_ECO4_KERNEL_OK!' in txt
assert 'CON:MKTIMER_COAL_LEDGER_OK!' in txt
assert 'CON:EVENTLINK_JETSAM_KCDATA_OK!' in txt
assert 'CON:EVLINK_JETSAM_OSREASON_OK!' in txt
assert 'CON:WORKLOOP_NECP_AIO_OK!' in txt
assert 'CON:KQWL_NECP_AIOVEC_OK!' in txt
assert 'CON:NECPSESS_CSOPS_GKQ_OK!' in txt
assert 'CON:NECPFW_CSAUDIT_SFI_OK!' in txt
assert 'CON:MACF_SANDBOX_PERSONA_OK!' in txt
assert 'CON:SEATBELT_PERSONA_CSR_OK!' in txt
assert 'CON:PF_BPF_ATTRBULK_OK!' in txt
assert 'CON:PACKETFILTER_BPFVM_VFS_OK!' in txt
assert 'CON:UTUN_KCTL_XATTR_OK!' in txt
assert 'CON:PFSYSTEM_UTUN_XATTR_OK!' in txt
assert 'CON:ROUTE_ICMP_FLOCK_OK!' in txt
assert 'CON:PFROUTE_ICMP_ADVLOCK_OK!' in txt
assert 'CON:PSYNCH_MCAST_RLIM_OK!' in txt
assert 'CON:PTHREAD_MCAST_RES_OK!' in txt
assert 'CON:VFSAT_PEER_ITIMER_OK!' in txt
assert 'CON:SYMLINK_CHROOT_TIMER_OK!' in txt
assert 'CON:LINK_FIFO_CONNECTX_OK!' in txt
assert 'CON:HARDLINK_CLONE_TCPINFO_OK!' in txt
assert 'CON:MSYNC_RENAMEX_MINHERIT_OK!' in txt
assert 'CON:PAGEOUT_SWAP_CHFLAGS_OK!' in txt
assert 'CON:SYSV_SIGALT_BINDFS_OK!' in txt
assert 'CON:ULOCK2_NDRV_BRIDGE_OK!' in txt
assert 'CON:SPAWNFA_VFP_NEON_OK!' in txt
assert 'CON:BPFETH_FSSTAT_LOGIN_OK!' in txt
assert 'CON:FSEVENTS_FDESC_OK!' in txt
assert 'CON:VLAN8021Q_SENDFILE_VMREMAP_OK!' in txt
assert 'CON:RESTARTABLE_GIF6IN4_OK!' in txt
assert 'CON:MACHCLK_PKTINFO_UUID452_OK!' in txt
assert 'CON:PFLOG_BOND8023AD_OK!' in txt
assert 'CON:HOSTCPU_THRPOL_ACCT453_OK!' in txt
assert 'CON:IPSEC_ESP_PFKEYV2_OK!' in txt
assert 'CON:IPSEC0_LOCKGRP_ZONE454_OK!' in txt
assert 'CON:PKTAP_IPSEC_AH_MPTCP_OK!' in txt
assert 'CON:HOSTVM64_THRINFO_FDG455_OK!' in txt
assert 'CON:IPV6_ESP256_IKEV2_SADB_OK!' in txt
assert 'CON:PROCFD_TASKINFO_VMCOPY456_OK!' in txt
assert 'CON:IPV6_RAWCSUM_FRAG4K_OFD_OK!' in txt
assert 'CON:PROCDIRTY_MACHPORT_PEEK457_OK!' in txt
assert 'CON:ICMPV6_FILTER_HOPOPTS_DSTOPTS_OK!' in txt
assert 'CON:PORTSET_VMREAD_OPENBYID458_OK!' in txt
assert 'CON:MACH_EXC_SEMA_PMTU459_OK!' in txt
assert 'CON:EXCPORT_SEMA_SSM459_OK!' in txt
assert 'CON:PSEM_THRACT_MSFILTER460_OK!' in txt
assert 'CON:MOCKFS261_MSF6_IFSTAT460_OK!' in txt
assert 'CON:IDTOK_SUSP2_PURGABLE461_OK!' in txt
assert 'CON:FMOUNT_IPTAP_TCLASS461_OK!' in txt
assert 'CON:TASKPOL_PIDSUSP_SWAPG462_OK!' in txt
assert 'CON:TCPINFO_SONPX_ATTRAT462_OK!' in txt
assert 'CON:NETAGENT_KEV_NECPMATCH463_OK!' in txt
assert 'CON:PORTNOTIF_VMQRY_EXTID463_OK!' in txt
assert 'CON:VOUCHER_TRACKER_PORTS3_464_OK!' in txt
assert 'CON:SYSCTLBYNAME_FSCTL_EXCGUARD464_OK!' in txt
assert 'CON:CLOCK_PSET_ACTIVITY465_OK!' in txt
assert 'CON:ULOCKW2_FSGETPATHEXT_PPOL465_OK!' in txt
assert 'CON:PORTTRAP_ZONE_WAITID466_OK!' in txt
assert 'CON:VMMAP_EXCPINFO_DPROT466_OK!' in txt
assert 'CON:PORTQOS_SPACE_DYLDN467_OK!' in txt
assert 'CON:VMREADLIST_STATFS_TID467_OK!' in txt
assert 'CON:MMO_KDBGSTR_AUDIT468_OK!' in txt
assert 'CON:EXTVFS_SEMWAIT_NOCAN468_OK!' in txt
assert 'CON:MOCKFS335_VM32_SAE469_OK!' in txt
assert 'CON:PIPE42_STAT32_NOCAN469_OK!' in txt
assert 'CON:VM32FULL_SHMSYS_KEV470_OK!' in txt
assert 'CON:AIOFSYNC_LOCKDOWN470_OK!' in txt
assert 'CON:SKYWALK_UPIPE_ZERO471_OK!' in txt
assert 'CON:PSYNCH_COAL_HOST471_OK!' in txt
assert 'CON:SKYWALK_MUX_FSW_NETIF472_OK!' in txt
assert 'CON:VMREMAPNEW_LOCKGRP_MACFS472_OK!' in txt
assert 'CON:SKYWALK_FLOW_BI473_OK!' in txt
assert 'CON:FSWFLOW_VOUCH_MEMINFO473_OK!' in txt
assert 'CON:SKYWALK_DUAL_IPV6_BI474_OK!' in txt
assert 'CON:BSD443_TRAP60_MIG4SUB474_OK!' in txt
assert 'CON:MSM8909_DRV168_DTB325_OK!' in txt
assert 'CON:FULL_SOC_E2E_SUITE475_OK!' in txt
assert 'CON:SOC_FULL_CDEV13_NODE325_OK!' in txt
assert 'CON:MSM8909_ALL_DRIVERS_E2E476_OK!' in txt
assert 'CON:HW_BENCH_CDEV16_PMU_ADC_CLK_OK!' in txt
assert 'CON:FULL_DRIVER_BENCH_E2E477_OK!' in txt
assert 'CON:SUBSYS18_CDEV20_ALL_DRIVERS_OK!' in txt
assert 'CON:MSM8909_COMPLETE_SOC_E2E478_OK!' in txt
assert 'CON:GOLDEN50_CDEV24_SUBSYS18_OK!' in txt
assert 'CON:MSM8909_ALL24_DRIVERS_E2E479_OK!' in txt
assert 'CON:CDEV32_FULL_DRIVERS_STRESS_OK!' in txt
assert 'CON:MSM8909_ALL32_DRIVERS_E2E480_OK!' in txt
assert 'CON:DRV36_POLL_CATALOG_DIAG_OK!' in txt
assert 'CON:MSM8909_COMPLETE36_E2E481_OK!' in txt
assert 'CON:IOMAP40_SHM_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE40_MMAP482_OK!' in txt
assert 'CON:BOARD48_EVRING_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE48_EVRING483_OK!' in txt
assert 'CON:GPT29_SLICE56_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE56_GPT484_OK!' in txt
assert 'CON:FULL64_EXT4VFS4_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE64_EXT4VFS485_OK!' in txt
assert 'CON:ALL29_GPT77_VFS5SHM_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE77_ALL29GPT486_OK!' in txt
assert 'CON:SPMI13_SUBSYS18_CDEV88_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE88_SPMI13_SUBSYS18_487_OK!' in txt
assert 'CON:FULL96_FAT16FW_VFS5_SHM7_DRIVERS_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE96_FAT16FW_VFS5_488_OK!' in txt
assert 'CON:FULL108_FAM168_SPLASH_EFS_SHM8_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE108_FAM168_ALL_DRIVERS_489_OK!' in txt
assert 'CON:FULL128_BOOTCHAIN8_SPLASHBLIT_SHM9_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SATURATED4X32_ALL_DRIVERS_490_OK!' in txt
assert 'CON:LIVEHW8_TLMM113_FB0SHADOW_GPT2_SHM10_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_LIVEHW8_ALL_DRIVERS_491_OK!' in txt
assert 'CON:DTB325_SMP4_GIC256_FB0TEXT_SHM11_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_DTB325_SMP4_GIC_492_OK!' in txt
assert 'CON:SP29_PMICRAILS_GCC24_FB0GAUGE_SHM12_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SP29_RAILS_GCC_493_OK!' in txt
assert 'CON:BLSP8_VFS12_WDTFUSE_FB0SPARK_SHM13_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_BLSP8_VFS12_WDT_494_OK!' in txt
assert 'CON:SPMI256_TSENS5_TLMM113_USBOTG_FB0GRID_SHM14_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SPMI256_TSENS5_TLMM113_495_OK!' in txt
assert 'CON:APCS4_RNG2048_VFS5SB_PON113_FB0DWAVE_SHM15_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_APCS4_RNG2048_VFS5SB_496_OK!' in txt
assert 'CON:GIC256_EXT4BGD8_PMIC12_SDCC_FB0GLYPH_SHM16_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_GIC256_EXT4BGD8_PMIC12_497_OK!' in txt
assert 'CON:DRAM375_BLSP8_VFSD8_FB0MEMBAR_SHM17_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_DRAM375_BLSP8_VFSD8_498_OK!' in txt
assert 'CON:PMX8_ELF8_MDPP_FB0GRID16_SHM18_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_PMX8_ELF8_MDPP_499_OK!' in txt
assert 'CON:SUBSYS18_QFID_VFS5M8_FB0CAP500_SHM19_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SUBSYS18_CAPSTONE_500_OK!' in txt
assert 'CON:USBOTG_TSENS5_GCC16_FB0THCLK_SHM20_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_USBOTG_TSENS5_GCC16_501_OK!' in txt
assert 'CON:SDCC1_APCS4_SPMI12_FB0SDAP_SHM21_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SDCC1_APCS4_SPMI12_502_OK!' in txt
assert 'CON:QGIC8_WDTXO_VFS5G_FB0QWV_SHM22_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_QGIC8_WDTXO_VFS5G_503_OK!' in txt
assert 'CON:SMEM6_DOM8_CS23_FB0SRBS_SHM23_E2E_OK!' in txt
assert 'CON:HMI8_GPT8_DISP_FB0HGPH_SHM24_E2E_OK!' in txt
assert 'CON:MMGPU8_NVRAM8_BAM_FB0MGNV_SHM25_E2E_OK!' in txt
assert 'CON:PMIC8_PIN8_SMP4_FB0PM57_SHM26_E2E_OK!' in txt
assert 'CON:ACSU8_GPT8AUX_FS58_FB0AC58_SHM27_E2E_OK!' in txt
assert 'CON:CLK8_GPT29T_CP59_FB0CR59_SHM28_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SMEM6_BIMC8_SMMU_504_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_HMI8_GPT8_DISP_505_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_MMGPU8_NVRAM8_BAM_506_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_PMIC8_PIN8_SMP4_507_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_ACSU8_GPT8AUX_SOC_508_OK!' in txt
assert 'CON:CLK8_GPT29T_CP59_FB0CR59_SHM28_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_CLK8_GPT29T_SOC80_509_OK!' in txt
assert 'CON:SUBSYS18_CDEV128B8_CP5A_FB0510_SHM29_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SUBSYS18_CAPSTONE_510_OK!' in txt
assert 'CON:FAM168B8_VFS5S8_FP5B_FB0511_SHM30_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_FAM168_VFS5_SHM30_511_OK!' in txt
assert 'CON:SMP8QGIC_RAIL8SPMI_FP5C_FB0512_SHM31_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SMP8_RAIL8_SHM31_512_OK!' in txt
assert 'CON:BLSP8QUP_TLMM113B8_FP5D_FB0513_SHM32_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_BLSP8_TLMM113_SHM32_513_OK!' in txt
assert 'CON:USB8TSENS5_GCC16P8_FP5E_FB0514_SHM33_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_USB8_GCC16_SHM33_514_OK!' in txt
assert 'CON:SMEM8BIMC_DISP8MDSS_FP5F_FB0515_SHM34_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_SMEM8_DISP8_SHM34_515_OK!' in txt
assert 'CON:GPT29B8_VFS8PHYS5_FP60_FB0516_SHM35_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_GPT29_VFS8_SHM35_516_OK!' in txt
assert 'CON:IRQ8QGIC_DMA8PWR18_FP61_FB0517_SHM36_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_IRQ8_DMA8_SHM36_517_OK!' in txt
assert 'CON:CDEV8SUB18_SHM8AR37_FP62_FB0518_SHM37_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_CDEV8_SHM37_518_OK!' in txt
assert 'CON:DTB325B8_PMIC8CLK_FP63_FB0519_SHM38_E2E_OK!' in txt
assert 'CON:MSM8909_COMPLETE128_DTB325_PMIC8_SHM38_519_OK!' in txt
assert 'CON:EXRD_EXTRA_MSH_OK!' in txt
assert 'CON:SPRINGUI_3PAGE_OK!' in txt
assert 'CON:SPRINGUI_FB0_OK!' in txt
assert 'CON:MSH_IPC_SHELL_OK!' in txt
assert 'CON:MSH_TCP6_SHELL_OK!' in txt
assert 'CON:EXRD_MSH_EXEC_OK!' in txt
assert 'EXIT:00000010' in txt
assert 'EXIT:00000011' in txt
assert 'EXIT:00000012' in txt
assert 'EXIT:00000013' in txt
assert 'EXIT:00000014' in txt
assert 'EXIT:00000015' in txt
assert 'EXIT:00000016' in txt
assert 'EXIT:00000017' in txt
assert 'EXIT:00000018' in txt
assert 'EXIT:00000019' in txt
assert 'EXIT:0000001a' in txt
assert 'EXIT:0000001b' in txt
assert 'EXIT:0000001c' in txt
assert 'EXIT:0000001d' in txt
assert 'EXIT:0000001e' in txt
assert 'EXIT:0000001f' in txt
assert 'EXIT:00000022' in txt
assert 'EXIT:00000023' in txt
assert 'EXIT:00000020' in txt
assert 'EXIT:00000021' in txt
assert 'EXIT:0000002a' in txt
assert 'EXIT:0000002b' in txt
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
assert 'EXIT:00000073' in txt
assert 'EXIT:000000b3' in txt
assert 'EXIT:00000074' in txt
assert 'EXIT:000000b4' in txt
assert 'EXIT:00000075' in txt
assert 'EXIT:000000b5' in txt
assert 'EXIT:00000076' in txt
assert 'EXIT:000000b6' in txt
assert 'EXIT:00000078' in txt
assert 'EXIT:000000b7' in txt
assert 'EXIT:00000079' in txt
assert 'EXIT:000000b8' in txt
assert 'EXIT:0000007a' in txt
assert 'EXIT:000000b9' in txt
assert 'EXIT:00000046' in txt
assert 'EXIT:0000007b' in txt
assert 'EXIT:000000ba' in txt
assert 'EXIT:00000047' in txt
assert 'EXIT:0000007c' in txt
assert 'EXIT:000000bb' in txt
assert 'EXIT:00000048' in txt
assert 'EXIT:0000007d' in txt
assert 'EXIT:000000bc' in txt
assert 'EXIT:00000049' in txt
assert 'EXIT:0000004a' in txt
assert 'EXIT:0000007e' in txt
assert 'EXIT:000000bd' in txt
assert 'EXIT:0000004b' in txt
assert 'EXIT:0000007f' in txt
assert 'EXIT:000000be' in txt
assert 'EXIT:0000004c' in txt
assert 'EXIT:00000080' in txt
assert 'EXIT:000000bf' in txt
assert 'EXIT:00000081' in txt
assert 'EXIT:000000c0' in txt
assert 'EXIT:0000004d' in txt
assert 'EXIT:00000082' in txt
assert 'EXIT:000000c1' in txt
assert 'EXIT:00000083' in txt
assert 'EXIT:000000c2' in txt
assert 'EXIT:00000084' in txt
assert 'EXIT:000000c3' in txt
assert 'EXIT:00000085' in txt
assert 'EXIT:000000c4' in txt
assert 'EXIT:0000004e' in txt
assert 'EXIT:00000086' in txt
assert 'EXIT:000000c5' in txt
assert 'EXIT:0000004f' in txt
assert 'EXIT:00000087' in txt
assert 'EXIT:000000c6' in txt
assert 'EXIT:00000088' in txt
assert 'EXIT:000000c7' in txt
assert 'EXIT:00000050' in txt
assert 'EXIT:00000089' in txt
assert 'EXIT:000000c8' in txt
assert 'EXIT:0000008a' in txt
assert 'EXIT:000000c9' in txt
assert 'EXIT:00000051' in txt
assert 'EXIT:00000052' in txt
assert 'EXIT:0000008b' in txt
assert 'EXIT:000000ca' in txt
assert 'EXIT:00000053' in txt
assert 'EXIT:0000008c' in txt
assert 'EXIT:000000cb' in txt
assert 'EXIT:00000054' in txt
assert 'EXIT:0000008d' in txt
assert 'EXIT:000000cc' in txt
assert 'EXIT:00000057' in txt
assert 'EXIT:0000008e' in txt
assert 'EXIT:000000cd' in txt
assert 'EXIT:00000058' in txt
assert 'EXIT:0000008f' in txt
assert 'EXIT:000000ce' in txt
assert 'EXIT:00000059' in txt
assert 'EXIT:00000090' in txt
assert 'EXIT:000000cf' in txt
assert 'EXIT:0000005a' in txt
assert 'EXIT:00000091' in txt
assert 'EXIT:000000d0' in txt
assert 'EXIT:0000005b' in txt
assert 'EXIT:00000092' in txt
assert 'EXIT:000000d1' in txt
assert 'EXIT:0000005c' in txt
assert 'EXIT:00000093' in txt
assert 'EXIT:000000d2' in txt
assert 'EXIT:0000005d' in txt
assert 'EXIT:00000094' in txt
assert 'EXIT:000000d3' in txt
assert 'EXIT:0000005e' in txt
assert 'EXIT:00000095' in txt
assert 'EXIT:000000d4' in txt
assert 'EXIT:00000096' in txt
assert 'EXIT:000000d5' in txt
assert 'EXIT:0000005f' in txt
assert 'EXIT:00000097' in txt
assert 'EXIT:000000d6' in txt
assert 'EXIT:00000098' in txt
assert 'EXIT:000000d7' in txt
assert 'EXIT:0000009a' in txt
assert 'EXIT:000000d8' in txt
assert 'EXIT:0000009b' in txt
assert 'EXIT:000000d9' in txt
assert 'EXIT:0000009c' in txt
assert 'EXIT:000000da' in txt
assert 'EXIT:0000009d' in txt
assert 'EXIT:000000db' in txt
assert 'EXIT:0000009e' in txt
assert 'EXIT:000000dc' in txt
assert 'EXIT:0000009f' in txt
assert 'EXIT:000000dd' in txt
assert 'EXIT:000000a0' in txt
assert 'EXIT:000000de' in txt
assert 'EXIT:000000a1' in txt
assert 'EXIT:000000df' in txt
assert 'EXIT:000000a2' in txt
assert 'EXIT:000000e0' in txt
assert 'EXIT:000000a3' in txt
assert 'EXIT:000000e1' in txt
assert 'EXIT:000000a4' in txt
assert 'EXIT:000000e2' in txt
assert 'EXIT:000000a5' in txt
assert 'EXIT:000000e3' in txt
assert 'EXIT:000000a6' in txt
assert 'EXIT:000000e4' in txt
assert 'EXIT:000000a7' in txt
assert 'EXIT:000000e5' in txt
assert 'EXIT:000000a8' in txt
assert 'EXIT:000000e6' in txt
assert 'EXIT:000000a9' in txt
assert 'EXIT:000000e7' in txt
assert 'EXIT:000000aa' in txt
assert 'EXIT:000000e8' in txt
assert 'EXIT:000000ab' in txt
assert 'EXIT:000000e9' in txt
assert 'EXIT:000000ac' in txt
assert 'EXIT:000000ea' in txt
assert 'EXIT:000000ad' in txt
assert 'EXIT:000000eb' in txt
assert 'EXIT:000000ae' in txt
assert 'EXIT:000000ec' in txt
assert 'EXIT:000000f1' in txt
assert 'EXIT:000000ed' in txt
assert 'EXIT:000000f2' in txt
assert 'EXIT:000000ee' in txt
assert 'EXIT:000000f3' in txt
assert 'EXIT:000000ef' in txt
assert 'EXIT:000000f4' in txt
assert 'EXIT:000000f0' in txt
assert 'EXIT:000000f5' in txt
assert 'EXIT:000000f6' in txt
assert 'EXIT:000000f7' in txt
assert 'EXIT:000000f8' in txt
assert 'EXIT:000000f9' in txt
assert 'EXIT:000000fa' in txt
assert 'EXIT:000000fb' in txt
assert 'EXIT:000000fc' in txt
assert 'EXIT:00000062' in txt
assert 'EXIT:00000063' in txt
assert 'EXIT:00000024' in txt
assert 'EXIT:00000025' in txt
assert 'EXIT:00000026' in txt
assert 'EXIT:00000027' in txt
assert 'EXIT:00000028' in txt
assert 'EXIT:00000029' in txt
assert 'EXIT:0000002c' in txt
print(f'{tag}_VERIFIED_OK!')
