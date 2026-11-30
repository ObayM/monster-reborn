#!/usr/bin/env python3
"""heapdiff.py REF_DIR OURS_DIR N: one-line summary of how the heap_N.bin / data_N_*.bin dumps (YGO_HEAP_DUMP=N)
of a decompiled function's run differ from the original's, with each heap word placed in its ymalloc block
(16-byte header {size, cls, start, total} before every block) so it reads as object size + field offset."""
import sys, glob, os, re, struct

HEAP_BASE = 0x01000000

def class_size(c):
    if c < 64: return (c + 1) * 16
    i, b = 64, 1024
    while True:
        for q in range(5, 9):
            if i == c: return b // 4 * q
            i += 1
        b *= 2

def block_of(d, off):
    """(user offset, requested size) of the block holding heap offset off, found by walking back to its header"""
    q = (off - 16) & ~15
    while q >= 0 and off - q < 0x48000:
        size, cls, start, total = struct.unpack_from('<4I', d, q)
        if cls < 128 and start == 0 and total == class_size(cls) and size <= total and q + 16 <= off < q + 16 + total:
            return q + 16, size
        if cls == 0xffff and start <= HEAP_BASE + q and off < start - HEAP_BASE + total and size <= total:
            return q + 16, size
        q -= 16
    return None, None

def words(x, y):
    return sorted({i & ~3 for i in range(min(len(x), len(y))) if x[i] != y[i]})

def w32(d, i): return d[i:i + 4][::-1].hex()

def is_stack(v): return 0x0c000000 <= v < 0x0c000000 + 16 * (4 << 20)

def main():
    ref, ours, n = sys.argv[1], sys.argv[2], sys.argv[3]
    out = []
    try:
        x, y = open(f'{ref}/heap_{n}.bin', 'rb').read(), open(f'{ours}/heap_{n}.bin', 'rb').read()
    except OSError:
        print('(no heap dump)'); return
    if len(x) != len(y):
        out.append(f'the heap is {len(y):#x} bytes instead of {len(x):#x}, so it allocates different sizes or counts than the original')
    ws = words(x, y)
    if ws:
        blocks = {}
        for w in ws[:60]:
            b, size = block_of(x, w)
            blocks.setdefault((b, size), []).append(w)
        parts = []
        for (b, size), lst in list(blocks.items())[:6]:
            fields = ', '.join(f'+{w - b:#x} original {w32(x, w)} yours {w32(y, w)}' for w in lst[:4]) if b is not None else \
                ', '.join(f'{HEAP_BASE + w:08x} original {w32(x, w)} yours {w32(y, w)}' for w in lst[:4])
            more = f' (+{len(lst) - 4} more words)' if len(lst) > 4 else ''
            parts.append(f'object at {HEAP_BASE + b:08x} of size {size:#x}: {fields}{more}' if b is not None else f'heap {fields}{more}')
        out.append(f'{len(ws)} heap words differ: ' + '; '.join(parts))
    for fa in sorted(glob.glob(f'{ref}/data_{n}_*.bin')):
        name = os.path.basename(fa); base = int(name.split('_')[2][:8], 16)
        try: dx, dy = open(fa, 'rb').read(), open(f'{ours}/{name}', 'rb').read()
        except OSError: continue
        dw = words(dx, dy)
        if dw:
            out.append(f'{len(dw)} words of game globals differ: ' +
                       ', '.join(f'{base + w:08x} original {w32(dx, w)} yours {w32(dy, w)}' for w in dw[:6]))
    vals = [int(v, 16) for pair in re.findall(r'original ([0-9a-f]{8}) yours ([0-9a-f]{8})', ' '.join(out)) for v in pair]
    if vals and all(is_stack(v) for v in vals):
        out.append('these are guest stack addresses: callees ran at a different stack depth than in the original')
    print(' | '.join(out) if out else '(the dumps match, so the difference is in the frame or audio)')

main()
