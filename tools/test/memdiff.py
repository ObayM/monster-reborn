#!/usr/bin/env python3
"""memdiff.py DIR_A DIR_B N: compares heap_N.bin / data_N_*.bin dumps (YGO_HEAP_DUMP=N) of two runs."""
import sys, glob, os
a, b, n = sys.argv[1], sys.argv[2], sys.argv[3]
for fa in sorted(glob.glob(f"{a}/heap_{n}.bin") + glob.glob(f"{a}/data_{n}_*.bin")):
    name = os.path.basename(fa)
    base = 0x01000000 if name.startswith("heap") else int(name.split("_")[2][:8], 16)
    x, y = open(fa, "rb").read(), open(f"{b}/{name}", "rb").read()
    words = sorted({i & ~3 for i in range(min(len(x), len(y))) if x[i] != y[i]})
    print(f"{name}: {len(x)} vs {len(y)} bytes, {len(words)} words differ")
    for w in words[:20]:
        print(f"  {base + w:08x}  {x[w:w+4][::-1].hex()}  {y[w:w+4][::-1].hex()}   before: {x[max(0,w-16):w].hex()}")
