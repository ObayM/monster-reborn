#!/usr/bin/env python3
"""profile_report.py PROFILE [N]: top game functions by instructions executed (YGO_PROFILE output)."""
import sys, csv, bisect, os
root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
funcs = sorted((int(r["entry"], 16), int(r["size"]), r["name"]) for r in csv.DictReader(open(f"{root}/re/ghidra/functions.tsv"), delimiter="\t"))
starts = [f[0] for f in funcs]
per, total = {}, 0
for line in open(sys.argv[1]):
    a, n = line.split(); a = int(a, 16); n = int(n); total += n
    i = bisect.bisect_right(starts, a) - 1
    key = funcs[i][0] if i >= 0 and a < funcs[i][0] + max(funcs[i][1], 1) else None
    per[key] = per.get(key, 0) + n
print(f"{total} instructions")
for k, n in sorted(per.items(), key=lambda x: -x[1])[:int(sys.argv[2]) if len(sys.argv) > 2 else 30]:
    name = next((f"{f[2]} ({f[1]}b)" for f in funcs if f[0] == k), "?") if k else "outside functions"
    print(f"{100 * n / total:6.2f}%  {n:12d}  {k or 0:08x}  {name}")
