#!/usr/bin/env python3
"""sample_report.py SAMPLES BINARY [N]: top host functions in a YGO_SAMPLE profile."""
import sys, subprocess, bisect
syms = []
for line in subprocess.run(['nm', '-n', '--defined-only', sys.argv[2]], capture_output=True, text=True).stdout.split('\n'):
    p = line.split()
    if len(p) == 3 and p[1] in 'tTwW': syms.append((int(p[0], 16), p[2]))
starts = [s[0] for s in syms]
per, total = {}, 0
for line in open(sys.argv[1]):
    a, n = line.split(); a = int(a, 16); n = int(n); total += n
    i = bisect.bisect_right(starts, a) - 1
    name = syms[i][1] if i >= 0 else '?'
    if a < 0x60000000: name = 'game code %06x' % (a >> 12 << 12)
    per[name] = per.get(name, 0) + n
print(f'{total} samples')
for k, n in sorted(per.items(), key=lambda x: -x[1])[:int(sys.argv[3]) if len(sys.argv) > 3 else 30]:
    print(f'{100 * n / total:6.2f}%  {n:8d}  {k}')
