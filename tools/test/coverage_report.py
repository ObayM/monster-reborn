#!/usr/bin/env python3
"""coverage_report.py GHIDRA_DIR HITS OUT_TSV: block and function coverage of the game code.
Library code (functions Ghidra named from its signature database) is reported separately."""
import csv, sys, collections

gdir, hits_path, out_path = sys.argv[1:4]
funcs = {}
for r in csv.DictReader(open(f"{gdir}/functions.tsv"), delimiter="\t"):
    if r["thunk"] == "1":
        continue
    funcs[r["entry"]] = r["name"]
blocks = collections.defaultdict(list)
for r in csv.DictReader(open(f"{gdir}/blocks.tsv"), delimiter="\t"):
    blocks[r["func"]].append(r["start"])
hits = {l.strip() for l in open(hits_path) if l.strip()}

rows, tot = [], collections.Counter()
for entry, name in sorted(funcs.items()):
    kind = "game" if name.startswith("FUN_") else "lib"
    bl = blocks.get(entry, [])
    nh = sum(b in hits for b in bl)
    rows.append((entry, name, kind, len(bl), nh))
    tot[kind, "f"] += 1; tot[kind, "fhit"] += nh > 0
    tot[kind, "b"] += len(bl); tot[kind, "bhit"] += nh
with open(out_path, "w") as f:
    f.write("entry\tname\tkind\tblocks\tblocks_hit\n")
    for r in rows:
        f.write("\t".join(map(str, r)) + "\n")
for kind in ("game", "lib"):
    f, fh, b, bh = (tot[kind, k] for k in ("f", "fhit", "b", "bhit"))
    print(f"{kind:4}: functions {fh}/{f} ({100 * fh / max(f, 1):.1f}%), blocks {bh}/{b} ({100 * bh / max(b, 1):.1f}%)")
