#!/usr/bin/env python3
"""coldlist.py EXE CALLED ADDR.. > cold.txt: input for YGO_COLD, one function per line: "ADDR bBLOCK.. vVTABLE/OFF.. ..",
its basic blocks and where to find objects it is called on: vVTABLE/OFF/OFF.. any live object with that vtable (oADDR a
global), plus OFF, and for each further OFF a load and another offset. Found from vtables and from what callers put in ecx.
Then the constants, field offsets and globals it uses, and the ways to it (see core/check.c) from functions that a replay does
call. CALLED lists those, "ADDR CALLS" per line."""
import bisect, os, re, struct, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if not os.path.exists(ROOT + '/re/ghidra/blocks.tsv'): ROOT = os.getcwd()
exe = open(sys.argv[1], 'rb').read(); want = [int(a, 16) for a in sys.argv[3:]]
CALLED = {int(a, 16): int(n) for a, n in map(str.split, open(sys.argv[2]))}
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
CODE = collections.defaultdict(list); INS = collections.defaultdict(list); FS = sorted(F | {int(l[:8], 16) for l in open(ROOT + '/re/ghidra/functions.tsv').read().split('\n')[1:] if l})
out = subprocess.run(['objdump', '-d', '-M', 'intel', '--no-show-raw-insn', sys.argv[1]], capture_output=True, text=True).stdout
for l in out.split('\n'):
    m = re.match(r'\s+([0-9a-f]+):\t(.*)', l)
    if m:
        a = int(m[1], 16); i = bisect.bisect(FS, a) - 1
        if i >= 0: CODE[FS[i]].append(re.sub(r'\s+', ' ', re.sub(r' <[^>]*>$', '', m[2])).strip()); INS[FS[i]].append((a, CODE[FS[i]][-1]))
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
SIZE = {'BYTE': 1, 'WORD': 2, 'DWORD': 4}
def looks(f):
    """constants it compares with, (offset, size) it reads through pointers, (address, size) of globals"""
    k, fl, g = (collections.Counter() for _ in range(3))
    for t in CODE[f]:
        if (m := re.match(r'(cmp|sub|test|and|dec) .*,0x([0-9a-f]+)$', t)) and not 0x400000 <= int(m[2], 16) < 0xc00000: k[int(m[2], 16)] += 3 if m[1] == 'cmp' else 1
        for w, ds, reg, off in re.findall(r'(?:(BYTE|WORD|DWORD) PTR )?(ds:)?\[?(e[a-ds][xi]|ebp|edi)?[^\[\],]*?[+:]?(0x[0-9a-f]+)\]?', t):
            o = int(off, 16)
            z = SIZE.get(w) or (1 if re.search(r'\b[a-d][lh]\b', t) else 2 if re.search(r'\b[a-d]x\b', t) else 4)
            if 0x5f0000 <= o < 0xb00000: g[o, z] += 1
            elif reg and o < 0x8000 and '[' in t and w: fl[o, z] += 1
        if (m := re.search(r'(BYTE|WORD|DWORD) PTR \[(e[a-ds][xi]|ebp|edi)\]', t)): fl[0, SIZE[m[1]]] += 1
    return k, fl, g
def flow(f):
    """address -> where it goes on, and the calls: (address, function)"""
    ins = INS[f]; to = {}; sites = []; at = {a for a, _ in ins}; end = ins[-1][0]
    for i, (a, t) in enumerate(ins):
        nx = [ins[i + 1][0]] if i + 1 < len(ins) else []; op, _, rest = t.partition(' ')
        m = re.fullmatch(r'0x([0-9a-f]+)', rest); d = int(m[1], 16) if m else 0
        if op == 'call':
            if d in F: sites.append((a, d))
        elif op == 'jmp':
            nx = [d] if d in at else []
            if d in F and d != f: sites.append((a, d))
            if (m := re.fullmatch(r'DWORD PTR \[e..\*4\+0x([0-9a-f]+)\]', rest)):
                p = int(m[1], 16)
                while dw(p) in at and len(nx) < 1024: nx.append(dw(p)); p += 4
                to[a] = ('switch', list(dict.fromkeys(nx))); continue
        elif op in ('ret', 'int3', 'hlt'): nx = []
        elif op[0] == 'j': to[a] = ('if', [d if d in at else 0] + nx) if op != 'jecxz' else ('', [d] + nx); continue
        to[a] = ('', nx)
    seen = {f} & to.keys(); q = list(seen)   # what follows can be another function, one that nothing refers to
    while q:
        for b in to[q.pop()][1]:
            if b in to and b not in seen: seen.add(b); q.append(b)
    return {a: (k, [b for b in nx if b in to or k == 'if']) for a, (k, nx) in to.items() if a in seen}, [x for x in sites if x[0] in seen]
FLOW = {}
def patches(f, site):
    """what to change in f so that it gets to the call at site"""
    to = FLOW[f][0]; back = collections.defaultdict(list)
    for a, (_, nx) in to.items():
        for b in nx: back[b].append(a)
    seen = {site}; q = [site]
    while q:
        for b in back[q.pop()]:
            if b not in seen: seen.add(b); q.append(b)
    if f not in seen: return None
    out = {}; q = [f]; done = {f}
    while q:
        a = q.pop(); kind, nx = to[a]
        if a == site: continue
        good = [b for b in nx if b in seen]
        if kind == 'if' and len(nx) == 2 and len(good) == 1 and nx[0] != nx[1]: out[a] = '+' if good[0] == nx[0] else '-'
        if kind == 'switch' and len(good) < len(nx) and good: out[a] = f'>{good[0]:x}'; good = good[:1]
        for b in good:
            if b not in done: done.add(b); q.append(b)
    return out
def leaders(f):
    """where its basic blocks start, with the cases of switches that Ghidra missed"""
    out = set(blocks.get(f, []))
    for k, nx in FLOW[f][0].values():
        if k: out.update(b for b in nx if b)
    return sorted(b for b in out if b >= f + 5 or b < f)
callers = collections.defaultdict(list)
for f in FS:
    if INS[f]:
        FLOW[f] = flow(f)
        for a, d in FLOW[f][1]: callers[d].append((f, a))
import heapq
via = {}; dist = {}; q = [(0, -n, f, None, None) for f, n in CALLED.items() if f in F]   # else from something with a known object, or that nothing calls directly
q += [(10 if objs[f] else 20, 0, f, None, None) for f in F if f not in CALLED and (objs[f] or not callers[f])]; heapq.heapify(q)
def pops(f):
    n = [int(m[1], 16) // 4 for t in CODE[f] if (m := re.fullmatch(r'ret 0x([0-9a-f]+)', t))]
    return max(n) if n else 4
while q:   # shortest chain of calls from something that is called
    d, n, f, g, a = heapq.heappop(q)
    if f in dist: continue
    dist[f] = d; via[f] = (g, a)
    if f in FLOW:
        for a, b in FLOW[f][1]:
            if b not in dist: heapq.heappush(q, (d + 1, n, b, f, a))
ways = collections.defaultdict(list); found = set()
for z in want:
    got = 0
    for y, a in sorted((c for c in callers[z] if c[0] in dist and c[0] != z), key=lambda c: (dist[c[0]], -CALLED.get(c[0], 0), c[1])):
        ch = [(y, a)]
        while via[ch[-1][0]][0]: ch.append(via[ch[-1][0]])
        ps = [patches(*c) for c in ch]
        if None in ps or len(ch) > 6: continue
        al = {k: v for p in ps for k, v in p.items()}
        if len(al) > 500: continue
        ways[ch[-1][0]].append(f'p{z:x}:' + ','.join(f'{k:x}{v}' for k, v in sorted(al.items()))); got += 1; found.add(z)
        if got == 8: break
n = 0
for a in want + sorted(set(ways) - set(want)):
    cold = a in set(want); o = sorted(objs[a], key=lambda o: (len(o[1]), a not in held or o[0] not in held[a]))[:12]; n += bool(o) and cold
    k, fl, g = looks(a)
    for b in {d for _, d in FLOW.get(a, (0, []))[1]}:
        if len(CODE[b]) < 60: k2, f2, g2 = looks(b); g.update(dict.fromkeys(g2, 0)); k.update(dict.fromkeys(k2, 0))
    print(f'{"" if cold else "d"}{a:08x}', *([] if cold else [f'n{pops(a):x}']), *(f'b{b:x}' for b in leaders(a) if cold), *(f'{"v" if b in vt else "o"}{b:x}' + ''.join(f'/{x & 0xffffffff:x}' for x in p) for b, p in o),
          *(f'c{x:x}' for x, _ in k.most_common(32)), *(f'f{x:x}/{z}' for (x, z), _ in fl.most_common(32) if cold), *(f'g{x:x}/{z}' for (x, z), _ in g.most_common(32) if cold), *ways[a][:250])
print(len(V), 'vtables;', n, 'of', len(want), 'have a known object,', len(found), 'a way to them', file=sys.stderr)
