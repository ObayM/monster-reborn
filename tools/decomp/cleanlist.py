#!/usr/bin/env python3
"""cleanlist.py EXE > build/dc/clean.txt: the functions YGO_CLEAN_STACK can wrap, one per line as
"addr e": e=1 if ecx holds nothing on entry."""
import re, subprocess, sys, os
from concurrent.futures import ThreadPoolExecutor
EXE = sys.argv[1]
F = [int(l, 16) for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'game_funcs.txt'))]
ENDS = dict(zip(F, F[1:] + [0x5da000]))
def dis(f):
    out = subprocess.run(['objdump', '-d', '-M', 'intel', f'--start-address={f:#x}', f'--stop-address={min(ENDS[f], f + 0x8000):#x}', EXE],
                         capture_output=True, text=True).stdout
    ins = []
    for l in out.split('\n'):
        m = re.match(r'\s+([0-9a-f]+):\t([0-9a-f ]+?)\s*(?:\t(.*))?$', l)
        if not m: continue
        a, n, t = int(m[1], 16), len(m[2].split()), re.sub(r' <[^>]*>$', '', re.sub(r'\s+', ' ', m[3] or '')).strip()
        if m[3] is None: ins[-1][1] += n
        else: ins.append([a, n, t])
    return ins
with ThreadPoolExecutor(4) as ex: CODE = dict(zip(F, ex.map(dis, F)))
PROLOGUE = {0x5c3dc0, 0x5c60ec}   # _chkstk and __EH_prolog: called from prologues, keep ecx
ECX = r'\b(ecx|cx|cl|ch)\b'
memo = {}
def ecx_in(f, depth=0):
    """does f use the ecx it was entered with (leading pushes only reserve stack)"""
    if f not in CODE or depth > 40: return True
    if f in memo: return memo[f]
    memo[f] = False
    at = {a: (n, t) for a, n, t in CODE[f]}
    lead, seen, todo = True, set(), [f]
    while todo:
        a = todo.pop()
        while a in at and a not in seen:
            seen.add(a); n, t = at[a]
            op, _, rest = re.sub(r'^rep\w* ', '', t).partition(' ')
            ops = [o.strip() for o in rest.split(',')] if rest else []
            if op == 'push' and lead: a += n; continue
            lead = False
            if op == 'call':
                m = re.fullmatch(r'0x([0-9a-f]+)', rest)
                if m and int(m[1], 16) in PROLOGUE: a += n; continue
                if (m and ecx_in(int(m[1], 16), depth + 1)) or (not m and re.search(ECX, rest)): memo[f] = True; return True
                if not m: memo[f] = True; return True
                break
            if op.startswith('ret'): break
            if op[0] == 'j' or op.startswith('loop'):
                m = re.fullmatch(r'0x([0-9a-f]+)', rest)
                if not m: memo[f] = True; return True
                t2 = int(m[1], 16)
                if t2 in at: todo.append(t2)
                elif op == 'jmp' and ecx_in(t2, depth + 1): memo[f] = True; return True
                if op == 'jmp' or op.startswith('loop'): break
                a += n; continue
            if op in ('mov', 'lea', 'movzx', 'movsx', 'pop') and ops[0] == 'ecx' and not (len(ops) > 1 and re.search(ECX, ops[1])): break
            if op in ('xor', 'sub') and ops == ['ecx', 'ecx']: break
            if re.search(ECX, rest) or t.startswith('rep') or op.startswith('sh') and 'cl' in rest: memo[f] = True; return True
            a += n
    return memo[f]
skipped = 0
for f in F:
    n = 0
    for a, k, t in CODE[f]:
        if n >= 5 or re.match(r'(loop\w*|jecxz|ret\w*|int3?|\(bad\))\b', t): break
        n += k
    into = any(f < int(m[1], 16) < f + 5 for a, k, t in CODE[f] for m in [re.fullmatch(r'(?:j\w+|call|loop\w*) 0x([0-9a-f]+)', t)] if m)
    if n < 5 or into or f in PROLOGUE or f + n > ENDS[f]: skipped += 1; continue
    print(f'{f:08x} {int(not ecx_in(f))}')
print(f'{len(F) - skipped} functions, {skipped} left alone', file=sys.stderr)
