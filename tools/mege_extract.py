#!/usr/bin/env python3
"""Extract Power of Chaos Mege.dat ("KCEJYUGI" archive).
Layout: magic[8] count[u32] then count * {name[0x100] nibble-swapped, offset u32, size u32, size2 u32}."""
import struct, sys, os
src, out = sys.argv[1], sys.argv[2]
sw = lambda b: bytes(((x << 4) | (x >> 4)) & 0xff for x in b)
with open(src, 'rb') as f:
    magic, count = f.read(8), struct.unpack('<I', f.read(4))[0]
    assert magic == b'KCEJYUGI', magic
    entries = []
    for _ in range(count):
        raw = f.read(0x10c)
        name = sw(raw[:0x100]).split(b'\0')[0].decode('cp932')
        off, size, size2 = struct.unpack('<III', raw[0x100:])
        entries.append((name, off, size, size2))
    mismatched = 0
    for name, off, size, size2 in entries:
        mismatched += size != size2
        p = os.path.join(out, name.replace('\\', '/'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        f.seek(off)
        open(p, 'wb').write(f.read(size))
print(f'{count} files extracted, {mismatched} with size!=size2')
