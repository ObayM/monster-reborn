#!/usr/bin/env python3
"""Decomp progress: functions defined with GAME_FN() in decomp/ out of the ones Ghidra found.
re/not_c.tsv lists what isn't a function of its own (kind "part" or "data") or can't be plain C ("asm")."""
import csv, glob, re, os

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
table = lambda path: csv.DictReader(open(f"{root}/{path}"), delimiter="\t")
not_c = {r["address"]: r["kind"] for r in table("re/not_c.tsv")}
funcs = {r["entry"]: int(r["size"]) for r in table("re/ghidra/functions.tsv")
         if r["thunk"] == "0" and not r["name"].startswith(("Unwind@", "Catch@")) and not_c.get(r["entry"]) not in ("part", "data")}
done = set()
for path in glob.glob(f"{root}/decomp/**/*.c", recursive=True):
    done |= {int(a, 16) for a in re.findall(r"^(?:GAME_(?:FN|DELETE|EMPTY_INIT|REF_\w+)|(?:POLY|BLIT|DRAW|TREE|WIPE)\w*)\(0x([0-9a-fA-F]+)", open(path).read(), re.M)}
done = {f"{a:08x}" for a in done} & funcs.keys()
n, b, asm = len(done), sum(funcs[a] for a in done), [a for a in funcs if not_c.get(a) == "asm"]
print(f"decompiled: {n}/{len(funcs)} functions ({100 * n / len(funcs):.2f}%), "
      f"{b}/{sum(funcs.values())} bytes ({100 * b / sum(funcs.values()):.2f}%)")
print(f"staying as they are: {len(asm)} pieces of the C library written in assembly ({sum(funcs[a] for a in asm)} bytes)")
left = sorted(funcs.keys() - done - set(asm))
if left: print("left:", *left)
