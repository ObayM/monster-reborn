#!/usr/bin/env python3
"""Decomp progress: functions defined with GAME_FN() in decomp/ out of the game functions Ghidra found."""
import csv, glob, re, os

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
funcs = {r["entry"]: int(r["size"]) for r in csv.DictReader(open(f"{root}/re/ghidra/functions.tsv"), delimiter="\t")
         if r["thunk"] == "0" and r["name"].startswith("FUN_")}
done = set()
for path in glob.glob(f"{root}/decomp/**/*.c", recursive=True):
    done |= {int(a, 16) for a in re.findall(r"^(?:GAME_FN|(?:POLY|BLIT|DRAW|TREE|WIPE)\w*)\(0x([0-9a-fA-F]+)", open(path).read(), re.M)}
done = {f"{a:08x}" for a in done}
done |= {r["part"] for r in csv.DictReader(open(f"{root}/re/parts.tsv"), delimiter="\t") if r["of"] in done}  # Ghidra cut these off
done &= funcs.keys()
n, b = len(done), sum(funcs[a] for a in done)
print(f"decompiled: {n}/{len(funcs)} functions ({100 * n / len(funcs):.2f}%), "
      f"{b}/{sum(funcs.values())} bytes ({100 * b / sum(funcs.values()):.2f}%)")
