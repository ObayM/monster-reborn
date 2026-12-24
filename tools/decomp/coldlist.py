#!/usr/bin/env python3
"""coldlist.py EXE ADDR.. > cold.txt: input for YGO_COLD, one function per line: "ADDR bBLOCK.. vVTABLE/OFF..".,
its basic blocks and where to find objects it is called on: vVTABLE/OFF/OFF.. any live object with that vtable (oADDR a
global), plus OFF, and for each further OFF a load and another offset. Found from vtables and from what callers put in ecx."""
import bisect, os, re, struct, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if not os.path.exists(ROOT + '/re/ghidra/blocks.tsv'): ROOT = os.getcwd()
exe = open(sys.argv[1], 'rb').read(); want = [int(a, 16) for a in sys.argv[2:]]
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec, opt = struct.unpack_from('<H', exe, pe + 6)[0], struct.unpack_from('<H', exe, pe + 20)[0]
img = bytearray(struct.unpack_from('<I', exe, pe + 24 + 56)[0])
for i in range(nsec):
    vs, va, rs, ro = struct.unpack_from('<IIII', exe, pe + 24 + opt + 40 * i + 8); n = min(rs, max(vs, rs)); img[va:va + n] = exe[ro:ro + n]
dw = lambda a: struct.unpack_from('<I', img, a - 0x400000)[0] if 0x400000 <= a <= 0x400000 + len(img) - 4 else 0
F = {int(l, 16) for l in open(ROOT + '/tools/decomp/game_funcs.txt')}
vt = set()
for m in re.finditer(rb'\xc7(?:[\x00-\x03\x06\x07]|[\x40-\x43\x45-\x47].|[\x80-\x83\x85-\x87]....)(....)', bytes(img[0x1000:0x1da000]), re.S):
    a = struct.unpack('<I', m[1])[0]
    if 0x5da000 <= a < 0xa00000 and not a & 3 and dw(a) in F: vt.add(a)
V = sorted(vt); held = {}
for i, a in enumerate(V):
    end = V[i + 1] if i + 1 < len(V) else a + 4096; p = a
    while p < end and 0x401000 <= dw(p) < 0x5da000: held.setdefault(dw(p), []).append(a); p += 4
# which objects each thiscall function gets, from what its callers have in ecx: (base, offset, further offsets, each after a
# load), where base is a vtable or a global's address. Straight-line tracking of "this" and constants, until nothing changes
import collections
CODE = collections.defaultdict(list); FS = sorted(F)
out = subprocess.run(['objdump', '-d', '-M', 'intel', '--no-show-raw-insn', sys.argv[1]], capture_output=True, text=True).stdout
for l in out.split('\n'):
    m = re.match(r'\s+([0-9a-f]+):\t(.*)', l)
    if m:
        a = int(m[1], 16); i = bisect.bisect(FS, a) - 1
        if i >= 0: CODE[FS[i]].append(re.sub(r'\s+', ' ', re.sub(r' <[^>]*>$', '', m[2])).strip())
REG = {'eax', 'ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp'}; NARROW = {n: r for r, ns in dict(eax='ax al ah', ebx='bx bl bh', ecx='cx cl ch', edx='dx dl dh', esi='si', edi='di', ebp='bp').items() for n in ns.split()}
def addr(t):
    """[reg+0x10] or ds:0x.. -> (reg or None, offset)"""
    m = re.fullmatch(r'(?:DWORD PTR )?(?:ds:)?\[?(?:(e[a-d]x|e[sd]i|ebp))?(?:([+-])?(0x[0-9a-f]+))?\]?', t)
    if not m or not (m[1] or m[3]): return None
    return m[1], int(m[3] or '0', 16) * (-1 if m[2] == '-' else 1)
calls = collections.defaultdict(set)   # callee -> {(caller or None, base, path)}
for g, code in CODE.items():
    r = {'ecx': ('this', (0,))}; slot = {}; depth = 0
    for t in code:
        op, _, rest = t.partition(' '); x = [y.strip() for y in rest.split(',')] if rest else []
        if op in ('call', 'jmp'):
            m = re.match(r'0x([0-9a-f]+)$', rest); f = int(m[1], 16) if m else 0
            if f in F and f != g and r.get('ecx'): b, p = r['ecx']; calls[f].add((g if b == 'this' else None, b, p))
            if op == 'call':
                for k in ('eax', 'ecx', 'edx'): r.pop(k, None)
            continue
        if not x: continue
        d = x[0]; v = None
        if d in REG and len(x) == 2:
            s_ = x[1]
            if op == 'mov' and s_ in REG: v = r.get(s_)
            elif op == 'mov' and re.fullmatch(r'0x[0-9a-f]+', s_): n = int(s_, 16); v = (n, (0,)) if 0x5f0000 <= n < 0xc00000 else None
            elif op == 'mov' and (q := addr(s_)):
                if q[0] is None: v = (q[1], (0, 0)) if 0x5f0000 <= q[1] < 0xc00000 else None
                elif r.get(q[0]) and len(r[q[0]][1]) < 4: b, p = r[q[0]]; v = (b, p[:-1] + (p[-1] + q[1], 0))
            elif op == 'lea' and (q := addr(s_)) and q[0] and r.get(q[0]): b, p = r[q[0]]; v = (b, p[:-1] + (p[-1] + q[1],))
            elif op == 'add' and re.fullmatch(r'0x[0-9a-f]+', s_) and r.get(d): b, p = r[d]; v = (b, p[:-1] + (p[-1] + int(s_, 16),))
            elif op in ('cmp', 'test'): v = r.get(d)
        elif op == 'push': continue
        if d in REG or d in NARROW:
            if op in ('cmp', 'test'): continue
            d = NARROW.get(d, d)
            if v: r[d] = v
            else: r.pop(d, None)
objs = collections.defaultdict(set)
for f, vs in held.items(): objs[f] = {(v, (0,)) for v in vs[:12]}
for f, code in CODE.items():
    r = {'ecx'}
    for t in code[:60]:
        if (m := re.fullmatch(r'mov (e\w\w),(e\w\w)', t)) and m[2] in r: r.add(m[1])
        elif (m := re.fullmatch(r'mov DWORD PTR \[(e\w\w)\],0x([0-9a-f]+)', t)) and m[1] in r and int(m[2], 16) in vt: objs[f].add((int(m[2], 16), (0,)))
for _ in range(12):
    more = 0
    for f, cs in calls.items():
        for g, b, p in list(cs):
            for o, q in ([(b, p)] if g is None else list(objs[g])):
                n = (o, p) if g is None else (o, q[:-1] + (q[-1] + p[0],) + p[1:])
                if len(n[1]) < 5 and n not in objs[f] and len(objs[f]) < 24: objs[f].add(n); more += 1
    if not more: break
blocks = {}
for l in open(ROOT + '/re/ghidra/blocks.tsv').read().split('\n')[1:]:
    if l: s, e, f = (int(x, 16) for x in l.split('\t')); blocks.setdefault(f, []).append(s)
n = 0
for a in want:
    o = sorted(objs[a], key=lambda o: (len(o[1]), a not in held or o[0] not in held[a]))[:12]; n += bool(o)
    print(f'{a:08x}', *(f'b{b:x}' for b in sorted(blocks.get(a, [])) if b >= a + 5 or b < a), *(f'{"v" if b in vt else "o"}{b:x}' + ''.join(f'/{x & 0xffffffff:x}' for x in p) for b, p in o))
print(len(V), 'vtables;', n, 'of', len(want), 'have a known object', file=sys.stderr)
