"""The second way of comparing two functions, for when irform.py's forms differ because their branches are arranged
differently. Both are followed at once along every path: wherever one of them depends on something not decided yet, both
outcomes are tried. At the end of a path the same calls and stores must have happened, with the same values, and the same
must be returned. A loop is followed once with counters and variables standing for any round: the variables of both are
paired by what they start with, and have to be equal again when the round is over."""
import itertools, re
import irform
from irform import Function, Lin, NAME, b_and, b_xor, below_zero, bit_of, is_zero, signed, split, whole


class Refuse(Exception): pass
class Fork(Exception): pass


def lin_of(key): return Lin(key[1], key[2], dict(key[3]))


class Facts:
    """what has been decided on this path: the value of atoms, and the ranges that follow for the sums they compare"""
    def __init__(self, known=(), ranges=()): self.known, self.ranges, self.memo, self.possible = dict(known), dict(ranges), {}, True

    def where(self, key):
        """a comparison as (what is compared, kind, number): == number or < number"""
        k = key[0]
        if k in ("zero", "below"):
            c, terms = key[1]; flip = tuple(sorted(((f, -n) for f, n in terms), key=repr))
            if repr(terms) <= repr(flip): return (terms, "==", -c) if k == "zero" else (terms, "<", -c)
            return (flip, "==", c) if k == "zero" else (flip, ">", c)
        if k in ("slt", "ult"):
            n, x, y = key[1:]
            if y[3] or x[2] or not x[3]: return None
            return ((k, n, x[3]), "<", signed(y[2], n) if k == "slt" else y[2])
        return None

    def implied(self, a):
        if a in self.known: return self.known[a]
        if a[0] != "b" or not (w := self.where(a[1])) or w[0] not in self.ranges: return None
        lo, hi, no = self.ranges[w[0]]; n = w[2]
        if w[1] == "==": return 0 if lo is not None and n < lo or hi is not None and n > hi or n in no else 1 if lo == hi == n and lo is not None else None
        if w[1] == "<": return 1 if hi is not None and hi < n else 0 if lo is not None and lo >= n else None
        return 1 if lo is not None and lo > n else 0 if hi is not None and hi <= n else None

    def poly(self, p, look=True):
        """a bit with everything known put in"""
        if p in (0, 1): return p
        r = p[1]
        for a in p[2]: r = b_xor(r, self.atom(a, look))
        return r

    def atom(self, a, look=True):
        if (m := self.memo.get((a, look))) is not None: return m
        if a[0] == "and":
            r = 1
            for z in a[1]: r = b_and(r, self.poly(z, look))
        elif a[0] == "m": r = ("x", 0, (("m", self.norm(a[1]), a[2], a[3]),))
        else:
            k = a[1]
            if k[0] in ("zero", "below") and a[2] == 0:
                c, terms = k[1]; t = {}
                for (first, w), n in terms:
                    f = self.poly(first, w == 1)
                    if f in (0, 1): c += f * n; continue
                    if f[1] and w == 1: c += n; n = -n; f = b_xor(f, 1)
                    t[f, w] = t.get((f, w), 0) + n
                r = (is_zero if k[0] == "zero" else below_zero)({f: n for f, n in t.items() if n}, c)
            elif k[0] in ("slt", "ult") and a[2] == 0: r = Function.compare(COMPARE, k[0], k[1], lin_of(self.norm(k[2])), lin_of(self.norm(k[3])))
            elif k[0] == "same" and a[2] == 0: z = lin_of(self.norm(k[1])); r = Function.compare(COMPARE, "eq", z.bits, z, Lin(z.bits))
            else: r = bit_of(self.norm(k), a[2])
        if look and r not in (0, 1):
            out = r[1]
            for b in r[2]:
                v = self.implied(b) if b[0] != "and" else self.product(b); out = b_xor(out, ("x", 0, (b,)) if v is None else v)
            r = out
        self.memo[a, look] = r
        return r

    def product(self, a):
        v = [z if z in (0, 1) else self.flat(z) for z in a[1]]
        return 0 if 0 in v else 1 if all(x == 1 for x in v) else None

    def flat(self, z):
        r = z[1]
        for b in z[2]:
            v = self.implied(b) if b[0] != "and" else self.product(b)
            if v is None: return None
            r ^= v
        return r

    def norm(self, x):
        """any description of a value with everything known put in"""
        if not isinstance(x, tuple) or not x: return x
        if (m := self.memo.get(x)) is not None: return m
        if x[0] == "sum" and len(x) == 4 and isinstance(x[3], tuple):
            c, t = x[2], {}
            for (first, w), k in x[3]:
                f = self.poly(first, w == 1)
                if f in (0, 1):
                    if w > 1: raise Refuse("half known field")
                    c += f * k; continue
                t[f, w] = t.get((f, w), 0) + k
            r = Lin(x[1], c, t).key()
        elif x[0] == "x" and len(x) == 3 and isinstance(x[2], tuple): r = self.poly(x)
        else: r = tuple(self.norm(y) for y in x)
        self.memo[x] = r
        return r

    def open(self, p):
        """an atom that decides this bit"""
        for a in p[2]:
            if a[0] != "and": return a
            for z in a[1]:
                if z not in (0, 1) and self.flat(z) is None: return self.open(z)
        raise Refuse("no atom")

    def add(self, a, v):
        new = Facts(self.known, self.ranges); new.known[a] = v; todo = [(a, v)]
        for _ in range(3):   # what's known is itself described with what's known now
            for b, u in todo:
                if b[0] != "b" or not (w := new.where(b[1])): continue
                lo, hi, no = new.ranges.get(w[0], (None, None, frozenset())); n = w[2]
                top = lambda x, y: y if x is None else min(x, y)
                bottom = lambda x, y: y if x is None else max(x, y)
                if w[1] == "==":
                    if u: lo, hi = bottom(lo, n), top(hi, n)
                    else: no = no | {n}
                elif (w[1] == "<") == bool(u): hi = top(hi, n - 1 if u else n)
                else: lo = bottom(lo, n + 1 if u else n)
                while lo is not None and lo in no: lo += 1
                while hi is not None and hi in no: hi -= 1
                if lo is not None and hi is not None and lo > hi: new.possible = False; return new
                new.ranges[w[0]] = lo, hi, no
            old, todo = dict(new.known), []; clean = Facts(); clean.known = {}; clean.ranges = {}
            for b, u in old.items():
                rest = Facts({k: x for k, x in old.items() if k != b}); r = rest.atom(b, True) if len(old) < 60 else ("x", 0, (b,))
                if r in (0, 1):
                    if r != u: new.possible = False; return new
                    continue
                if len(r[2]) == 1 and r[2][0] != b and r[2][0][0] != "and": new.known[r[2][0]] = u ^ r[1]; todo.append((r[2][0], u ^ r[1]))
            new.memo = {}
            if not todo: break
        return new


class Compare:
    compare = Function.compare
COMPARE = Compare()


class Side:
    def __init__(self, mod, name):
        self.f = f = Function(mod, *mod.funcs["@" + name]); f.phihash = {p: p for p in f.phis}
        for _ in range(9):
            if not f.number(): break
        else: raise Refuse("doesn't settle")
        self.heads, seen, busy = set(), set(), set()
        def walk(b):
            stack = [(b, iter(self.targets(b)))]; seen.add(b); busy.add(b)
            while stack:
                x, it = stack[-1]; y = next(it, None)
                if y is None: busy.discard(x); stack.pop()
                elif y in busy: self.heads.add(y)
                elif y not in seen: seen.add(y); busy.add(y); stack.append((y, iter(self.targets(y))))
        walk(f.entry)

    def targets(self, b): return re.findall(rf"label ({NAME})", self.f.blocks[b][-1][1])

    def decide(self, p, facts):
        p = facts.poly(p)
        if p in (0, 1): return p
        raise Fork(facts.open(p))

    def run(self, start, facts, budget):
        """follows one path from (block, where from, values) to the function's end or a loop's head"""
        b, came, env, seg, inside = start; f = self.f; f.vals = dict(env); f.epoch = {}; f.phihash = {}
        done, effects, run_of, first, closed = [], [], [], None, []
        def close():
            nonlocal first
            if first is not None: closed.append((first, len(done))); first = None
        while True:
            if b in self.heads and not inside: return effects, run_of, ("loop", b, came, dict(f.vals))
            if not inside:
                new = {}
                for n, inc in f.phis.items():
                    if f.home[n] == b: v = next(v for v, p in inc if p == came); w = f.bits(f.defs[n][4:].split(" ")[0]); new[n] = f.lin(v, w) if w else f.value(v)
                f.vals.update(new)
            inside = False
            for name, d in f.blocks[b][:-1]:
                budget[0] -= 1
                if budget[0] < 0: raise Refuse("too long")
                if d.startswith("phi "): continue
                if f.is_effect(d):
                    s = f.plain(d); i = len(done)
                    if s:
                        if first is None or any(not f.apart(s, o) for o in done[first:]): close(); first = i
                    else: close()
                    run_of.append(first if s else None); effects.append(self.effect(d)); done.append(s)
                    if name: f.epoch[name] = (seg, "call", i)
                elif d.startswith("load "):
                    ty, p = split(d[5:])[:2]; s = f.piece(p, ty); j = n = len(done)
                    while j and done[j - 1] and f.apart(s, done[j - 1]): j -= 1
                    if first is not None and first < j: j = n; close()
                    else: j = next((q for p, q in closed if p < j < q), j)
                    f.epoch[name] = (seg, j)
                if not name: continue
                if d.startswith("select "):
                    c, x, y = split(re.sub(irform.FLAGS, "", d[7:])); x = x if self.decide(f.truth(c.split(" ", 1)[1]), facts) else y; ty, _, x = x.partition(" "); w = f.bits(ty)
                    f.vals[name] = f.lin(x, w) if w else f.value(x)
                elif w := f.result_bits(d): f.vals[name] = f.lin(name, w)
                elif not d.startswith("call void"): f.vals[name] = f.value(name)
            l = f.blocks[b][-1][1]; came = b
            if l.startswith("br label"): b = l.split("label ")[1]
            elif l.startswith("br i1"): c, x, y = split(l[6:]); b = (x if self.decide(f.truth(c), facts) else y)[6:]
            elif l.startswith("switch"):
                m = re.match(rf"switch (i\d+) (\S+), label ({NAME}) \[(.*)\]", l); w = f.bits(m[1]); x = f.lin(m[2], w); b = m[3]
                for c, to in re.findall(rf"i\d+ (-?\d+), label ({NAME})", m[4]):
                    if self.decide(f.compare("eq", w, x, Lin(w, int(c))), facts): b = to; break
            elif l.startswith("ret"): p = l[4:].split(" ", 1); return effects, run_of, ("ret", f.value(p[1], f.bits(p[0])) if len(p) > 1 else "")
            else: return effects, run_of, (l.split(" ")[0],)

    def effect(self, d):
        f = self.f
        if d.startswith("store ") and "volatile" not in d:
            x, p = split(d[6:])[:2]; ty, _, v = x.partition(" "); return ("store", f.typ(ty), f.value(v, f.bits(ty)), f.lin(p[4:], 32).key())
        if m := re.match(r"(?:(?:tail|notail|musttail) )?call (.*)", d):
            if (args := f.lists.get(id(d))) is not None:
                fn, conv, *_ = split(re.search(r"@guest_call(?:64)?\((.*)\)$", d)[1]); return ("guest_call", "guest_call64" in d, f.arg(fn), f.arg(conv), tuple(f.value(x, 32) for x in args))
            s = m[1]; m2 = re.search(rf"(@[-\w$.]+|{NAME})\(", s); callee, j = m2[1], m2.end(); depth, k = 1, j
            while depth: depth += {"(": 1, ")": -1}.get(s[k], 0); k += 1
            return ("call", f.mod.symbol(callee) if callee[0] == "@" else f.value(callee, 32), tuple(f.arg(a) for a in split(s[j:k - 1])))
        names = []
        return (re.sub(NAME, lambda m: names.append(f.value(m[0], 32 if f.result_bits(f.defs.get(m[0], "alloca")) == 32 else 0)) or "%", d), tuple(names))


def tidy(effects, run_of, facts):
    out = []
    for r, g in itertools.groupby(zip(run_of, effects), key=lambda x: x[0] if x[0] is not None else object()):
        out += sorted((facts.norm(e) for _, e in g), key=repr)
    return out


def same(ma, na, mb, nb, limit=40000, why=None):
    a, b = Side(ma, na), Side(mb, nb); budget = [limit]; count = itertools.count(1)
    say = lambda *x: why is not None and why.append(x)

    def explore(sa, sb, facts, active):
        todo = [facts]
        while todo:
            facts = todo.pop()
            if not facts.possible: continue
            try: ea, ra, xa = a.run(sa, facts, budget); eb, rb, xb = b.run(sb, facts, budget)
            except Fork as e: todo += [facts.add(e.args[0], 0), facts.add(e.args[0], 1)]; continue
            pa, pb = tidy(ea, ra, facts), tidy(eb, rb, facts)
            if pa != pb or xa[0] != xb[0]: say(*next((("effect", i, x, y) for i, (x, y) in enumerate(itertools.zip_longest(pa, pb)) if x != y), ("then", xa[0], xb[0])), facts.known); return False
            if xa[0] != "loop":
                if facts.norm(xa) != facts.norm(xb): say("end", facts.norm(xa), facts.norm(xb), facts.known); return False
                continue
            (_, ha, ca, va), (_, hb, cb, vb) = xa, xb
            def incoming(s, h, c, vals):
                f = s.f; f.vals = dict(vals); out = {}
                for n, inc in f.phis.items():
                    if f.home[n] == h: v = next(v for v, p in inc if p == c); w = f.bits(f.defs[n][4:].split(" ")[0]); out[n] = (w or f.defs[n][4:].split(" ")[0], f.lin(v, w).key() if w else f.value(v))
                return out
            ia, ib = incoming(a, ha, ca, va), incoming(b, hb, cb, vb)
            if (ha, hb) in active:
                bad = [(p, q) for p, q in active[ha, hb] if facts.norm(ia[p]) != facts.norm(ib[q])]
                if bad: say("round", [(facts.norm(ia[p]), facts.norm(ib[q])) for p, q in bad]); return False
                continue
            if any(ha == x or hb == y for x, y in active): say("other loop"); return False
            seg = next(count); start = []
            for s, i in ((a, ia), (b, ib)):
                f = s.f; f.vals = dict(va if s is a else vb); new = {}
                for n in i:
                    if n in f.affine: st, step, w = f.affine[n]; new[n] = f.lin(st, w).plus(whole(("round", seg), w), step)
                start.append(new)
            free = [[n for n in i if n not in s.f.affine] for s, i in ((a, ia), (b, ib))]
            choices = [[p for p in free[0] if facts.norm(ia[p]) == facts.norm(ib[q])] or [None] for q in free[1]]
            tries = list(itertools.islice(itertools.product(*choices), 24)); fine = False
            for pairs in tries:
                na_, nb_ = dict(va) | start[0], dict(vb) | start[1]
                sym = lambda s, k: whole(("phi", seg, *k), s[0]) if isinstance(s[0], int) else ("phi", seg, *k)
                for k, p in enumerate(free[0]): na_[p] = sym(ia[p], (0, k))
                for k, (p, q) in enumerate(zip(pairs, free[1])): nb_[q] = sym(ib[q], (0, free[0].index(p)) if p else (1, k))
                if explore((ha, ca, na_, seg, True), (hb, cb, nb_, seg, True), facts, active | {(ha, hb): [(p, q) for p, q in zip(pairs, free[1]) if p]}): fine = True; break
            if not fine: return False
        return True

    return explore((a.f.entry, None, {}, 0, True), (b.f.entry, None, {}, 0, True), Facts(), {})
