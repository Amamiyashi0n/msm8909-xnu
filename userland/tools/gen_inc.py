#!/usr/bin/env python3
import os
import struct
import sys

stage = sys.argv[1]

def patch_v7k(name):
    p = os.path.join(stage, name)
    b = bytearray(open(p, 'rb').read())
    struct.pack_into('<I', b, 8, 12)
    open(p, 'wb').write(b)
    return b

dy = patch_v7k('dyld.macho')
ncmds = struct.unpack_from('<I', dy, 16)[0]
off = 28
found_aii = False
for _ in range(ncmds):
    cmd, sz = struct.unpack_from('<II', dy, off)
    if cmd == 1:
        segname = dy[off+8:off+24].split(b'\x00', 1)[0]
        nsects = struct.unpack_from('<I', dy, off + 48)[0]
        for k in range(nsects):
            so = off + 56 + k * 68
            sname = dy[so:so+16].split(b'\x00', 1)[0]
            ssz = struct.unpack_from('<I', dy, so + 36)[0]
            if segname == b'__DATA' and sname == b'__all_image_info':
                assert ssz >= 176, ('__all_image_info too small', ssz)
                found_aii = True
    if cmd in (0x22, 0x80000022):
        rsz = struct.unpack_from('<I', dy, off + 12)[0]
        assert rsz == 0, ('dyld has non-zero rebase_size!', rsz)
    off += sz
assert found_aii

patch_v7k('libSystem.B.dylib')
ui = patch_v7k('libui431.dylib')
ap = patch_v7k('dyn_app')
sw = patch_v7k('spawn_worker')
pl = patch_v7k('libplug433.dylib')
xp = patch_v7k('xpc_srv433')
gx = patch_v7k('gcd_xpc434')
ev = patch_v7k('evt_xpc435')
kw = patch_v7k('kdbg_wi436')
cf = patch_v7k('cfrun_coal437')
ej = patch_v7k('evlink_jet438')

out_hdr = os.path.join(stage, 'dyn431_inc.h')
with open(out_hdr, 'w') as f:
    for name, data in [
        ('g_libui431_img', ui),
        ('g_dyn_app431_img', ap),
        ('g_spawn_worker432_img', sw),
        ('g_libplug433_img', pl),
        ('g_xpc_srv433_img', xp),
        ('g_gcd_xpc434_img', gx),
        ('g_evt_xpc435_img', ev),
        ('g_kdbg_wi436_img', kw),
        ('g_cfrun_coal437_img', cf),
        ('g_evlink_jet438_img', ej),
    ]:
        f.write('static const uint8_t %s[%d] = {\n' % (name, len(data)))
        for i in range(0, len(data), 16):
            f.write('\t' + ', '.join('0x%02xu' % x for x in data[i:i+16]) + ',\n')
        f.write('};\n')
print('GEN_INC_OK', len(dy), len(ui), len(ap), len(sw), len(pl), len(xp), len(gx), len(ev), len(kw), len(cf), len(ej))
