"""One form for every way to write the same function. Takes optimized LLVM IR and describes each function by what it does:
which calls and stores happen in which order, with which values, and where the branches go. Values are described by how
they're computed, never by name. Sums are kept as (constant, how many times each term), counters of a loop as
start + step * rounds, so a[i] in a loop and a pointer that walks give the same. Equal forms mean equal functions."""
import collections, hashlib, re

NAME = r'%(?:"[^"]+"|[-\w$.]+)'
H = lambda x: hashlib.sha1(repr(x).encode()).hexdigest()[:20]
SWAP = {"ne": "eq", "sge": "slt", "uge": "ult", "sle": "sgt", "ule": "ugt"}
PURE = ("umin", "umax", "smin", "smax", "abs", "fshl", "fshr", "ctpop", "ctlz", "cttz", "bswap", "usub.sat", "uadd.sat", "ssub.sat", "sadd.sat", "fabs", "sqrt", "floor", "ceil", "cos", "sin", "fmuladd")


def split(s):
    out, depth, cur = [], 0, ""
    for c in s:
        depth += (c in "([{<") - (c in ")]}>")
        if c == "," and not depth: out.append(cur.strip()); cur = ""
        else: cur += c
    return out + [cur.strip()] if cur.strip() else out


class Layout:
    """sizes and offsets of LLVM types on 32-bit x86"""
    def __init__(self, text): self.named = dict(re.findall(r"^(%\S+) = type (.+)$", text, re.M))
    def of(self, t):   # size, alignment
        t = t.strip()
        if t in self.named: return self.of(self.named[t])
        if t[0] == "[": n, e = t[1:-1].split(" x ", 1); s, a = self.of(e); return int(n) * s, a
        if t[0] in "{<":
            fields, packed = split(t.strip("<> ")[1:-1]), t[0] == "<"; at, al = 0, 1
            for f in fields: s, a = self.of(f); a = 1 if packed else a; at = -(-at // a) * a + s; al = max(al, a)
            return -(-at // al) * al, al
        if t in ("ptr", "float"): return 4, 4
        if t == "double": return 8, 4
        if t == "x86_fp80": return 12, 4
        n = max(1, int(t[1:]) // 8); return n, min(n, 4)
    def step(self, t, i):   # the type and offset of field i
        t = t.strip(); t = self.named.get(t, t); fields, packed = split(t.strip("<> ")[1:-1]), t[0] == "<"; at = 0
        for k, f in enumerate(fields):
            s, a = self.of(f); a = 1 if packed else a; at = -(-at // a) * a
            if k == i: return f, at
            at += s
    def elem(self, t): t = t.strip(); t = self.named.get(t, t); return t[1:-1].split(" x ", 1)[1] if t[0] == "[" else None
    def address(self, ty, index):
        """a getelementptr's constant part and its [(variable, size)]"""
        const, terms = 0, []
        for j, x in enumerate(index):
            x = x.split(" ")[-1]; e = self.elem(ty) if j else None
            if j and not e: ty, o = self.step(ty, int(x)); const += o; continue
            if e: ty = e
            size = self.of(ty)[0]
            if re.fullmatch(r"-?\d+", x): const += int(x) * size
            else: terms.append((x, size))
        return const, terms


class Lin:
    """a sum modulo 2^bits"""
    def __init__(self, bits, c=0, terms=()):
        self.bits, m = bits, (1 << bits) - 1; self.c = c & m; self.t = {k: v & m for k, v in dict(terms).items() if v & m}
    def plus(self, o, k=1):
        t = collections.Counter(self.t)
        for a, v in o.t.items(): t[a] += v * k
        return Lin(self.bits, self.c + o.c * k, t)
    def times(self, k): return Lin(self.bits, self.c * k, {a: v * k for a, v in self.t.items()})
    def key(self): return ("sum", self.bits, self.c, tuple(sorted(self.t.items(), key=repr)))
    def one(self): return next(iter(self.t)) if not self.c and len(self.t) == 1 and next(iter(self.t.values())) == 1 else None


class Module:
    def __init__(self, text):
        self.layout = Layout(text); self.memo, self.busy = {}, []
        self.globals = {m[1]: m[2] for m in re.finditer(r"^(@\S+) = (.+)$", text, re.M)}
        self.funcs = {m[1]: (m[2], m[3]) for m in re.finditer(r"^define [^@\n]*(@[-\w$.]+)\(([^\n]*)\)[^\n{]*\{\n(.*?)^\}", text, re.M | re.S)}
        if len(self.funcs) != len(re.findall(r"^define ", text, re.M)): raise ValueError("functions lost")
        self.outside = set(re.findall(r"^declare [^@\n]*(@[-\w$.]+)", text, re.M))

    def symbol(self, g):
        """a global by what's in it, a static function by what it does, everything outside by name"""
        if g in self.memo: return self.memo[g]
        if g in self.busy: return ("loop", len(self.busy) - self.busy.index(g))
        self.busy.append(g)
        if g in self.funcs: r = self.form(g)
        elif g in self.globals and "external" not in self.globals[g].split(" ")[:3]:
            s = re.sub(r", (align|comdat|section|!)[^\n]*", "", self.globals[g]); s = re.sub(r"\b(private|internal|unnamed_addr|local_unnamed_addr|dso_local)\b ?", "", s)
            r = ("data", re.sub(r"@[-\w$.]+", lambda m: str(self.symbol(m[0])), s))
        elif g in self.globals or g in self.outside: r = ("extern", g)
        else: raise ValueError(f"what is {g}?")
        self.busy.pop(); self.memo[g] = r = H(r) if r[0] != "extern" else r
        return r

    def form(self, g): return Function(self, *self.funcs[g]).form()


class Function:
    def __init__(self, mod, params, body):
        self.mod, self.defs, self.params = mod, {}, {}
        for i, p in enumerate(split(params)):
            if m := re.search(f"({NAME})$", p): self.params[m[1]] = i
        blocks, cur = collections.OrderedDict(), None
        body = re.sub(r"\[\n(.*?)\n  \]", lambda m: "[" + m[1].replace("\n", " ") + "]", body, flags=re.S)
        first = re.match(r'((?:"[^"]+"|[-\w$.]+)):', body)
        if not first: body = f"{sum(1 for p in self.params if re.fullmatch(r'%[0-9]+', p)) if self.params else 0}:\n" + body
        for l in body.split("\n"):
            if m := re.match(r'((?:"[^"]+"|[-\w$.]+)):', l): cur = blocks.setdefault("%" + m[1], []); continue
            l = re.sub(r"(, ![\w.]+ ![0-9]+|, !srcloc.*| #\d+)", "", l.split(" ; ")[0].rstrip()).strip()
            if not l or cur is None: continue
            m = re.match(f"({NAME}) = (.*)", l); cur.append((m[1], m[2]) if m else (None, l))
            if m: self.defs[m[1]] = m[2]
        self.blocks = blocks; self.home = {n: b for b, ins in blocks.items() for n, _ in ins if n}
        self.entry = next(iter(blocks)); self.phis = {}
        for n, d in self.defs.items():
            if d.startswith("phi "): ty = split(d)[0]; self.phis[n] = [(m[1].strip(), m[2]) for m in re.finditer(rf"\[ (.+?), ({NAME}) \]", d)]
        self.affine, self.phase, self.phihash, self.vals = {}, 0, {}, {}
        self.epoch, self.order, self.allocas = {}, {self.entry: 0}, {}
        # loop counters: phase 0 treats every phi as itself
        for n, inc in self.phis.items():
            bits = self.bits(self.defs[n][4:].split(" ")[0])
            if not bits or len(inc) != 2: continue
            for (a, _), (b, _) in (inc, inc[::-1]):
                l = self.lin(b, bits)
                if l.t.get(("ssa", n)) == 1 and len(l.t) == 1: self.affine[n] = (a, l.c, bits); break
        self.phase = 1; self.vals = {}
        # a counter that starts at another loop's counter or so must not go around in circles
        for n in list(self.affine):
            seen, x = {n}, self.affine[n][0]
            while x in self.affine and x not in seen: seen.add(x); x = self.affine[x][0]
            if x in seen: del self.affine[n]

    def bits(self, ty): return 32 if ty == "ptr" else int(ty[1:]) if re.fullmatch(r"i\d+", ty) else 0

    def lin(self, v, bits):
        k = self.value(v, bits)
        if k[0] == "sum": return Lin(k[1], k[2], k[3])
        return Lin(bits, 0, {k: 1})

    def value(self, v, bits=32):
        v = v.strip()
        if m := re.fullmatch(r"-?\d+", v): return Lin(bits or 32, int(v)).key()
        if v in ("true", "false"): return Lin(1, v == "true").key()
        if v == "null": return Lin(32, 0).key()
        if v in ("undef", "poison") or re.match(r"(0x|-?\d+\.|zeroinitializer|c\"|<|\[|\{)", v): return ("const", re.sub(r"@[-\w$.]+", lambda m: str(self.mod.symbol(m[0])), v))
        if v[0] == "@": return ("at", self.mod.symbol(v))
        if m := re.fullmatch(r"(?:inttoptr|ptrtoint) \((?:i32|ptr) (.+) to (?:ptr|i32)\)", v): return self.value(m[1], 32)
        if m := re.fullmatch(r"getelementptr (?:(?:inbounds|nuw|nusw|inrange\(.*?\)) )*\((.+)\)", v):
            ty, base, *index = split(m[1]); c, t = self.mod.layout.address(ty, index); r = self.lin(base[4:], 32).plus(Lin(32, c))
            for x, s in t: r = r.plus(self.lin(x, 32).times(s))
            return self.tidy(r)
        if v[0] != "%": return ("text", re.sub(r"@[-\w$.]+", lambda m: str(self.mod.symbol(m[0])), v))
        if v in self.params: return ("param", self.params[v])
        if v in self.vals: return self.vals[v]
        if v in self.phis:
            if not self.phase: return ("ssa", v)
            if v in self.affine:
                a, step, b = self.affine[v]; self.vals[v] = r = self.tidy(self.lin(a, b).plus(Lin(b, 0, {("round", self.order.get(self.home[v], -1)): step}))); return r
            return ("phi", self.order.get(self.home[v], -1), self.phihash.get(v, 0))
        if v not in self.defs: raise ValueError(f"what is {v}?")
        self.vals[v] = r = self.compute(v, self.defs[v])
        return r

    def tidy(self, l): o = l.one(); return o if o and (o[0] != "round") else l.key()

    def compute(self, v, d):
        op, _, rest = d.partition(" ")
        rest = re.sub(r"^((?:nuw|nsw|exact|disjoint|nneg|samesign|inbounds|nusw|fast|nnan|ninf|nsz|contract|reassoc|arcp|afn) )+", "", rest)
        if op in ("add", "sub", "mul", "shl", "or", "and", "xor"):
            ty, ab = rest.split(" ", 1); b = self.bits(ty); x, y = split(ab)
            if b:
                X, Y = self.lin(x, b), self.lin(y, b)
                if op == "add" or op == "or" and "disjoint" in d.split(ty)[0]: return self.tidy(X.plus(Y))
                if op == "sub": return self.tidy(X.plus(Y, -1))
                if op == "mul" and not Y.t: return self.tidy(X.times(Y.c))
                if op == "shl" and not Y.t and Y.c < b: return self.tidy(X.times(1 << Y.c))
                if op == "and" and not Y.t and Y.c in (0xff, 0xffff, 1): return self.low(X, b, {1: 1, 0xff: 8, 0xffff: 16}[Y.c])
                if op in ("mul", "or", "and", "xor"):   # any order
                    parts = []
                    for z in (self.tidy(X), self.tidy(Y)): parts += z[2] if z[0] == op and z[1] == b else [z]
                    return (op, b, tuple(sorted(parts, key=repr)))
        if op in ("ptrtoint", "inttoptr") and re.search(r"^(ptr|i32) .* to (ptr|i32)$", rest): return self.value(rest[4:rest.rindex(" to ")], 32)
        if op in ("trunc", "zext") and (m := re.fullmatch(r"i(\d+) (\S+) to i(\d+)", rest)):
            a, b = int(m[1]), int(m[3]); x = self.lin(m[2], a)
            if op == "trunc": r = self.low(x, a, b); return self.narrow(r, b)
            return self.widen(self.tidy(x), a, b)
        if op == "getelementptr":
            ty, base, *index = split(rest); c, t = self.mod.layout.address(ty, index); r = self.lin(base[4:], 32).plus(Lin(32, c))
            for x, s in t: r = r.plus(self.lin(x, 32).times(s))
            return self.tidy(r)
        if op == "icmp":
            pred, ty, ab = rest.split(" ", 2); b = self.bits(ty); x, y = split(ab)
            if not b: return ("icmp", pred, self.value(x), self.value(y))
            X, Y = self.lin(x, b), self.lin(y, b); neg = pred in SWAP
            pred = SWAP.get(pred, pred)
            if pred == "eq":
                z = X.plus(Y, -1); w = z.times(-1); k = min(z.key(), w.key(), key=repr); r = ("icmp", "eq", b, k)
            else:
                if pred in ("sgt", "ugt"): X, Y, pred = Y, X, pred[0] + "lt"
                r = ("icmp", pred, b, X.key(), Y.key())
            return ("not", r) if neg else r
        if op == "select":
            c, x, y = split(rest); cond = self.value(c.split(" ", 1)[1], 1); ty, x = x.rsplit(" ", 1) if not x.endswith(")") else x.split(" ", 1); y = y.split(" ", 1)[1]; b = self.bits(ty)
            x, y = self.value(x, b), self.value(y, b)
            if cond[0] == "not": cond, x, y = cond[1], y, x
            if b and x[0] == y[0] == "sum" and cond[0] == "bit" and b == cond[1]:   # x & 1 ? p : q
                X, Y = Lin(b, x[2], x[3]), Lin(b, y[2], y[3]); z = X.plus(Y, -1)
                if not z.t: return self.tidy(Y.plus(Lin(b, 0, {("low", cond[1], 1, cond[2]): z.c})))
            return ("select", b or ty, cond, x, y)
        if op == "alloca": return ("local", self.allocas.get(v, 0), H(rest.split(", align")[0]))
        if op == "load":
            ty, p = split(rest.replace("volatile ", ""))[:2]; at = self.lin(p[4:], 32)
            return ("load", "volatile" in rest, self.typ(ty), at.key(), self.epoch.get(v, 0) if self.phase else 0, *((v,) if not self.phase else ()))
        if op in ("call", "tail", "notail", "musttail"):
            if m := re.search(r"@llvm\.([\w.]+?)(?:\.[fip]\d*\w*)*\((.*)\)$", d):
                if m[1] in PURE: return ("pure", m[1], self.typ(d), tuple(self.arg(a) for a in split(m[2])))
            return ("result", self.epoch.get(v, 0) if self.phase else v)
        if op == "xor" : pass
        return (op, re.sub(NAME, lambda m: str(H(self.value(m[0]))), re.sub(r"@[-\w$.]+", lambda m: str(self.mod.symbol(m[0])), rest)))

    def low(self, x, a, b):
        """the low b bits of an a-bit sum, still a bits wide"""
        if b >= a: return self.tidy(x)
        t = {}
        for k, v in x.t.items():
            t[k] = v
        n = 1 << b; l = Lin(a, x.c % n, {k: v % n for k, v in t.items()})
        if not l.t: return l.key()
        o = l.one()
        if o and o[0] == "low" and o[2] <= b: return o
        if o and o[0] == "low": return ("low", a, b, o[3])
        if o and o[0] == "zext" and o[2] <= b: return o
        return ("low", a, b, l.key())

    def narrow(self, r, b):
        if r[0] == "sum": return Lin(b, r[2]).key() if not r[3] else ("trunc", b, r)
        if r[0] == "zext" and r[2] == b: return r[3]
        if b == 1 and r[0] == "low": return ("bit", r[1], r[3])
        return ("trunc", b, r)

    def widen(self, x, a, b):
        if x[0] == "trunc" and x[2][0] == "low" and x[2][1] == b: return x[2]   # a round trip only masks
        if x[0] == "bit" and x[1] == b: return ("low", b, 1, x[2])
        if x[0] == "sum" and not x[3]: return Lin(b, x[2]).key()
        return ("zext", b, a, x)

    def typ(self, t): return "i32" if t == "ptr" else t if not t.startswith("%") else H(t)

    def arg(self, a):
        a = re.sub(r"\b(noundef|nonnull|nocapture|readonly|writeonly|noalias|immarg|zeroext|signext|inreg|returned|align \d+|dereferenceable\(\d+\)|dereferenceable_or_null\(\d+\)|range\([^)]*\)|captures\(none\)|byval\([^)]*\)|initializes\(.*?\)\)) ", "", a + " ").strip()
        ty, _, v = a.partition(" ")
        return self.typ(ty), self.value(v, self.bits(ty)) if v else ""

    def term(self, l):
        """a block's end with its targets, always written the same way round"""
        if l.startswith("br label"): return ("go",), [l.split("label ")[1]]
        if l.startswith("br i1"):
            c, a, b = split(l[6:]); c = self.value(c, 1); a, b = a[6:], b[6:]
            if c[0] == "not": c, a, b = c[1], b, a
            return ("if", c), [a, b]
        if l.startswith("switch"):
            m = re.match(rf"switch (i\d+) (\S+), label ({NAME}) \[(.*)\]", l); cases = sorted((int(x) & (1 << self.bits(m[1])) - 1, t) for x, t in re.findall(rf"i\d+ (-?\d+), label ({NAME})", m[4]))
            return ("switch", self.value(m[2], self.bits(m[1])), tuple(c for c, _ in cases)), [m[3]] + [t for _, t in cases]
        if l.startswith("ret"): p = l[4:].split(" ", 1); return ("ret", self.value(p[1], self.bits(p[0])) if len(p) > 1 else ""), []
        return (l.split(" ")[0],), []

    def private(self, k):
        """an address no pointer in game memory can lead to a local variable from: made of constants and parameters only"""
        return k[0] == "param" or k[0] == "sum" and all(a[0] in ("param", "round") or a[0] in ("low", "zext") for a, _ in k[3])

    def number(self):
        """blocks in the order they're reached, effects in the order they happen, locals in the order they're used"""
        order, stack = {}, [self.entry]
        while stack:
            b = stack.pop()
            if b in order: continue
            order[b] = len(order); stack += self.term(self.blocks[b][-1][1])[1][::-1]
        changed = order != self.order; self.order = order; self.vals = {}
        ids, epoch = {}, {}
        for b in order:
            n = far = 0
            for name, d in self.blocks[b]:
                for x in re.findall(NAME, d):
                    if self.defs.get(x, "").startswith("alloca"): ids.setdefault(x, len(ids))
                if self.is_effect(d):
                    n += 1; far += not (d.startswith("store ") and self.local_store(d))
                    if name: epoch[name] = (order[b], "call", far)
                elif d.startswith("load "):
                    at = self.lin(split(d[5:])[1][4:], 32).key(); epoch[name] = (order[b], "far", far) if self.private(at) else (order[b], n)
        changed |= epoch != self.epoch or ids != self.allocas; self.epoch, self.allocas, self.vals = epoch, ids, {}
        return changed

    def local_store(self, d):
        a = self.lin(split(d[6:])[1][4:], 32); return next(iter(a.t)) if len(a.t) == 1 and next(iter(a.t))[0] == "local" else None

    def is_effect(self, d):
        if d.startswith(("store ", "load volatile", "fence", "atomicrmw", "cmpxchg", "load atomic")): return True
        if re.match(r"((tail|notail|musttail) )?call ", d): return not re.search(r"@llvm\.(" + "|".join(map(re.escape, PURE)) + r"|lifetime|assume|dbg|experimental\.noalias)", d)
        return False

    def form(self):
        for _ in range(6):
            if not self.number(): break
        rounds = len([p for p in self.phis if p not in self.affine and self.home[p] in self.order])
        for _ in range(min(rounds, 60) + 2):
            new = {p: H((self.order[self.home[p]], self.typ(self.defs[p][4:].split(" ")[0]), sorted(((self.order[b], self.value(v, self.bits(self.defs[p][4:].split(" ")[0]))) for v, b in inc if b in self.order), key=repr)))
                   for p, inc in self.phis.items() if p not in self.affine and self.home[p] in self.order}
            self.phihash, self.vals = new, {}
        out = []
        for b in self.order:
            effects, run = [], {}
            def flush():
                effects.extend(sorted(run.values(), key=repr)); run.clear()
            for name, d in self.blocks[b][:-1]:
                if not self.is_effect(d): continue
                if d.startswith("store ") and "volatile" not in d:
                    x, p = split(d[6:])[:2]; ty, _, v = x.partition(" "); e = ("store", self.typ(ty), self.value(v, self.bits(ty)), self.lin(p[4:], 32).key())
                    if self.local_store(d):
                        if any(self.overlap(e, o) for o in run.values()): flush()
                        run[len(run)] = e; continue
                    flush(); effects.append(e); continue
                flush()
                if m := re.match(r"(?:(?:tail|notail|musttail) )?call (.*)", d):
                    s = m[1]; i = s.index("("); depth = 0
                    m2 = re.search(rf"(@[-\w$.]+|{NAME})\(", s); callee, j = m2[1], m2.end(); depth, k = 1, j
                    while depth: depth += {"(": 1, ")": -1}.get(s[k], 0); k += 1
                    effects.append(("call", self.mod.symbol(callee) if callee[0] == "@" else self.value(callee), tuple(self.arg(a) for a in split(s[j:k - 1]))))
                else: effects.append((re.sub(NAME, lambda m: H(self.value(m[0])), d),))
            flush(); t, to = self.term(self.blocks[b][-1][1]); out.append((tuple(effects), t, tuple(self.order[x] for x in to)))
        return ("function", H(out))

    def overlap(self, a, b):
        x, y = a[3], b[3]; return x[3] != y[3] or not (x[2] + 4 <= y[2] or y[2] + 4 <= x[2]) or "64" in a[1] + b[1] or a[1][0] not in "i" or b[1][0] not in "i"
