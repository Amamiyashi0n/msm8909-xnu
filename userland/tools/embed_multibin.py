#!/usr/bin/env python3
import os
import sys

stage = sys.argv[1]
bsd_init_path = sys.argv[2]

b0 = open(os.path.join(stage, 'launchd.macho'), 'rb').read()
b1 = open(os.path.join(stage, 'sysinfo.macho'), 'rb').read()
b2 = b'XNU-10063 MSM8909 4xA7 MultiBin\n'
b3 = open(os.path.join(stage, 'dyld.macho'), 'rb').read()
b4 = open(os.path.join(stage, 'libSystem.B.dylib'), 'rb').read()

assert len(b0) <= 32768, ('launchd too big', len(b0))
assert len(b1) <= 1212416, ('sysinfo too big', len(b1))
assert len(b3) <= 24576, ('dyld too big', len(b3))
assert len(b4) <= 98304, ('libSystem too big', len(b4))

img = bytearray(1372160)
img[0:len(b0)] = b0
img[32768:32768+len(b1)] = b1
img[1245184:1245184+len(b2)] = b2
img[1249280:1249280+len(b3)] = b3
img[1273856:1273856+len(b4)] = b4

lines = open(bsd_init_path).readlines()
s = next(i for i, l in enumerate(lines) if '0xce, 0xfa, 0xed, 0xfe,' in l)
e = next(i for i in range(s, len(lines)) if '};' in lines[i])
rows = ['\t' + ', '.join('0x%02x' % b for b in img[i:i+16]) + ',\n' for i in range(0, len(img), 16)]
new_lines = lines[:s] + rows + lines[e:]
changed = (new_lines != lines)
if changed:
	open(bsd_init_path, 'w').writelines(new_lines)
print('EMBED_MULTIBIN_OK', len(b0), len(b1), len(b3), len(b4), len(img), 'UPDATED' if changed else 'UNCHANGED')
