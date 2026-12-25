"""One form for every way to write the same function. Takes optimized LLVM IR and describes each function by what it does:
which calls and stores happen in which order, with which values, and where the branches go. Values are described by how
they're computed, never by name. Sums are kept as (constant, how many times each term), counters of a loop as
start + step * rounds, so a[i] in a loop and a pointer that walks give the same. Equal forms mean equal functions."""
import collections, hashlib, math, re

NAME = r'%(?:"[^"]+"|[-\w$.]+)'
H = lambda x: hashlib.sha1(repr(x).encode()).hexdigest()[:20]
SWAP = {"ne": "eq", "sge": "slt", "uge": "ult", "sle": "sgt", "ule": "ugt"}
FLAGS = r"^((?:nuw|nsw|exact|disjoint|nneg|samesign|inbounds|nusw|fast|nnan|ninf|nsz|contract|reassoc|arcp|afn|tail|notail|musttail) )+"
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


# A number is a sum of terms, each a multiple of a field: some neighbouring bits of a value or of memory. So x & 0x3e and
# (x >> 1 & 31) << 1 are the same thing, and so are a byte and the lower half of a 16-bit read. A bit is 0, 1 or
# ("x", inverted, atoms), the xor of its atoms, and an atom is bit i of a value, bit i of memory, or the and of other bits.
def bit_of(key, i): return ("x", 0, (("b", key, i),))


def b_xor(p, q):
    if p in (0, 1) and q in (0, 1): return p ^ q
    if p in (0, 1): p, q = q, p
    if q in (0, 1): inv, atoms = p[1] ^ q, p[2]
    else: inv, atoms = p[1] ^ q[1], tuple(sorted(set(p[2]) ^ set(q[2]), key=repr))
    return ("x", inv, atoms) if atoms else inv


def b_and(p, q):
    if p == 0 or q == 0: return 0
    if p == 1 or p == q: return q
    if q == 1: return p
    if b_xor(p, q) == 1: return 0
    parts = set()
    for z in (p, q): parts |= set(z[2][0][1]) if not z[1] and len(z[2]) == 1 and z[2][0][0] == "and" else {z}
    return ("x", 0, (("and", tuple(sorted(parts, key=repr))),))


def b_or(p, q): return b_xor(b_and(b_xor(p, 1), b_xor(q, 1)), 1)


def b_next(p):
    """the bit after this one in the same place"""
    def atom(a): return ("and", tuple(sorted((b_next(z) for z in a[1]), key=repr))) if a[0] == "and" else a[:-1] + (a[-1] + 1,)
    return ("x", p[1], tuple(sorted((atom(a) for a in p[2]), key=repr)))


def signed(v, bits): return v - (1 << bits) if v >> (bits - 1) & 1 else v


class Lin:
    """a sum of (first bit, width) fields modulo 2^bits"""
    def __init__(self, bits, c=0, terms=(), regroup=True):
        self.bits, m = bits, (1 << bits) - 1; self.c = c & m; t = collections.Counter()
        for (first, w), k in dict(terms).items():
            k &= m
            if not k: continue
            w = min(w, bits - ((k & -k).bit_length() - 1))   # higher bits don't reach the result
            if first[1]: first = b_xor(first, 1); self.c = self.c + k * ((1 << w) - 1) & m; k = -k & m   # not x = all ones - x
            t[first, w] = t[first, w] + k & m
        self.t = {f: k for f, k in t.items() if k}
        if regroup and len(self.t) > 1 and all(not k & (k - 1) for k in self.t.values()) and (v := self.to_bits(False)): r = from_bits(v); self.c, self.t = r.c, r.t
    def plus(self, o, k=1):
        t = collections.Counter(self.t)
        for a, v in o.t.items(): t[a] += v * k
        return Lin(self.bits, self.c + o.c * k, t)
    def times(self, k): return Lin(self.bits, self.c * k, {a: v * k for a, v in self.t.items()})
    def key(self): return ("sum", self.bits, self.c, tuple(sorted(self.t.items(), key=repr)))
    def to_bits(self, opaque=True):
        """every bit by itself, None if carries make that impossible. Then the sum becomes a value of its own if that's fine"""
        if (r := BITS.get(self.key())) is not None: return r
        out = [self.c >> i & 1 for i in range(self.bits)]; ok = True
        for (first, w), k in self.t.items():
            if k & (k - 1): ok = False; break
            at, b = k.bit_length() - 1, first
            for i in range(at, min(at + w, self.bits)):
                if out[i] != 0: ok = False
                out[i] = b; b = b_next(b)
        if ok: return out
        return [bit_of(self.key(), i) for i in range(self.bits)] if opaque else None
    def range(self):
        lo = hi = signed(self.c, self.bits)
        for (_, w), k in self.t.items():
            k = signed(k, self.bits); lo += min(0, k * ((1 << w) - 1)); hi += max(0, k * ((1 << w) - 1))
        return lo, hi
    def exact(self, is_signed):
        """as a plain integer sum {field: factor}, constant, if it can't wrap around"""
        lo, hi = self.range(); n = self.bits
        if is_signed and -(1 << n - 1) <= lo and hi < 1 << n - 1 or not is_signed and lo >= 0 and hi < 1 << n: return {f: signed(k, n) for f, k in self.t.items()}, signed(self.c, n)
        if not is_signed and not self.t: return {}, self.c
        if not is_signed and not self.c and len(self.t) == 1 and next(iter(self.t.values())) == 1: return dict(self.t), 0


BITS = {}


def from_bits(v):
    terms, c, i, n = collections.Counter(), 0, 0, len(v)
    while i < n:
        if v[i] in (0, 1): c |= v[i] << i; i += 1; continue
        w = 1; b = v[i]
        while i + w < n and v[i + w] == (b := b_next(b)): w += 1
        terms[v[i], w] += 1 << i; i += w
    r = Lin(n, c, terms, False)
    if any(k & (k - 1) for k in r.t.values()) or r.c != c: BITS[r.key()] = list(v)
    return r


def whole(key, bits): return Lin(bits, 0, {(bit_of(key, 0), bits): 1})


def is_zero(terms, c):
    """an integer sum == 0"""
    if not terms: return TRUE if c == 0 else FALSE
    g = 0
    for k in terms.values(): g = math.gcd(g, k)
    if c % g: return FALSE
    terms, c = {f: k // g for f, k in terms.items()}, c // g; lo = c + sum(min(0, k * ((1 << w) - 1)) for (_, w), k in terms.items()); hi = c + sum(max(0, k * ((1 << w) - 1)) for (_, w), k in terms.items())
    if lo > 0 or hi < 0: return FALSE
    if len(terms) == 1:
        (first, w), k = next(iter(terms.items()))
        if w == 1: return b_xor(first, 1) if c == 0 else first   # one bit is its own truth
    x = (c, tuple(sorted(terms.items(), key=repr))); y = (-c, tuple(sorted(((f, -k) for f, k in terms.items()), key=repr)))
    return bit_of(("zero", min(x, y, key=repr)), 0)


def below_zero(terms, c):
    if not terms: return TRUE if c < 0 else FALSE
    g = 0
    for k in terms.values(): g = math.gcd(g, k)
    terms, c = {f: k // g for f, k in terms.items()}, c // g
    lo = c + sum(min(0, k * ((1 << w) - 1)) for (_, w), k in terms.items()); hi = c + sum(max(0, k * ((1 << w) - 1)) for (_, w), k in terms.items())
    if hi < 0: return TRUE
    if lo >= 0: return FALSE
    if hi == 0: return b_xor(is_zero(terms, c), 1)
    if lo == -1: return is_zero(terms, c + 1)
    x = (c, tuple(sorted(terms.items(), key=repr))); y = (-c - 1, tuple(sorted(((f, -k) for f, k in terms.items()), key=repr)))
    return bit_of(("below", x), 0) if repr(x) <= repr(y) else b_xor(bit_of(("below", y), 0), 1)


TRUE, FALSE = 1, 0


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
        self.epoch, self.order, self.allocas, self.pieces = {}, {self.entry: 0}, {}, {}
        self.lists = self.argument_lists()
        # loop counters: phase 0 treats every phi as itself
        for n, inc in self.phis.items():
            bits = self.bits(self.defs[n][4:].split(" ")[0])
            if not bits or bits == 1 or len(inc) != 2: continue
            for (a, _), (b, _) in (inc, inc[::-1]):
                l = self.lin(b, bits); me = whole(("ssa", n), bits)
                if l.t == me.t: self.affine[n] = (a, l.c, bits); break
        self.phase = 1; self.vals = {}
        for n in list(self.affine):   # one that starts at another counter must not go around in circles
            seen, x = {n}, self.affine[n][0]
            while x in self.affine and x not in seen: seen.add(x); x = self.affine[x][0]
            if x in seen: del self.affine[n]

    def argument_lists(self):
        """guest_call only reads the array it gets, so what's in one belongs to the call, whenever it was put there. The value
        of every slot at each call, for the arrays that are used for nothing else"""
        at, bad = {}, set()   # pointer -> (array, offset)
        for n, d in self.defs.items():
            if m := re.match(r"alloca \[(\d+) x i32\]", d): at[n] = (n, 0)
            elif m := re.match(rf"getelementptr (?:(?:inbounds|nuw|nusw) )*(.+)$", d):
                ty, base, *index = split(m[1])
                if base[4:] in at:
                    c, rest = self.mod.layout.address(ty, index)
                    if rest: bad.add(at[base[4:]][0])
                    else: at[n] = (at[base[4:]][0], at[base[4:]][1] + c)
        calls = {}
        for b, ins in self.blocks.items():
            slots = collections.defaultdict(dict)
            for i, (n, d) in enumerate(ins):
                used = [x for x in re.findall(NAME, d) if x in at]
                if not used or n in at: continue
                a = at[used[-1]][0]
                if d.startswith("store i32 ") and len(used) == 1 and split(d[6:])[1] == "ptr " + used[0]: slots[a][at[used[0]][1]] = split(d[6:])[0][4:]
                elif d.startswith("store ptr ") and len(used) == 1 and split(d[6:])[1] == "ptr " + used[0]: slots[a][at[used[0]][1]] = split(d[6:])[0][4:]
                elif len(used) == 1 and (m := re.search(r"@llvm\.memset\S*\(.*i8 0, i64 (\d+), i1 false\)", d)): slots[a].update({at[used[0]][1] + k: "0" for k in range(0, int(m[1]), 4)})
                elif len(used) == 1 and (m := re.search(r"@llvm\.memcpy\S*\(ptr [^,]*, ptr [^@,]*(@[-\w$.]+), i64 (\d+), i1 false\)", d)) and (g := re.search(r"constant \[\d+ x i32\] \[(.*?)\]", self.mod.globals.get(m[1], ""))):
                    v = [x.split(" ", 1)[1] for x in split(g[1])]; slots[a].update({at[used[0]][1] + 4 * k: v[k] for k in range(int(m[2]) // 4)})
                elif len(used) == 1 and (m := re.search(r"@guest_call(?:64)?\((.*)\)$", d)) and at[used[0]][1] == 0 and split(m[1])[3].endswith(used[0]) and (k := split(m[1])[2].split(" ")[-1]).isdigit() and all(4 * j in slots[a] for j in range(int(k))):
                    calls[id(d)] = (a, [slots[a][4 * j] for j in range(int(k))])
                elif "@llvm.lifetime" not in d: bad.update(at[x][0] for x in used)
        self.listed = {n for n, (a, _) in at.items() if a not in bad}
        return {k: v for k, (a, v) in calls.items() if a not in bad}

    def bits(self, ty): return 32 if ty == "ptr" else int(ty[1:]) if re.fullmatch(r"i\d+", ty) else 0

    def lin(self, v, bits):
        """an integer or pointer"""
        v = v.strip()
        if m := re.fullmatch(r"-?\d+", v): return Lin(bits, int(v))
        if v in ("true", "false"): return Lin(1, v == "true")
        if v == "null": return Lin(32, 0)
        if v in self.params: return whole(("param", self.params[v]), bits)
        if v in self.vals: return self.vals[v]
        if v in self.phis:
            if not self.phase: return whole(("ssa", v), bits)
            if v in self.affine:
                a, step, b = self.affine[v]; self.vals[v] = r = self.lin(a, b).plus(whole(("round", self.order.get(self.home[v], -1)), b), step); return r
            return whole(("phi", self.order.get(self.home[v], -1), self.phihash.get(v, 0)), bits)
        if v[0] == "%":
            if v not in self.defs: raise ValueError(f"what is {v}?")
            r = self.compute(v, self.defs[v], bits); r = r if isinstance(r, Lin) else whole(r, bits); assert r.bits == bits, (v, self.defs[v]); self.vals[v] = r
            return r
        if v[0] == "@": return whole(("at", self.mod.symbol(v)), 32)
        if m := re.fullmatch(r"(?:inttoptr|ptrtoint) \((?:i32|ptr) (.+) to (?:ptr|i32)\)", v): return self.lin(m[1], 32)
        if m := re.fullmatch(r"getelementptr (?:(?:inbounds|nuw|nusw|inrange\(.*?\)) )*\((.+)\)", v): return self.address(m[1])
        return whole(("text", re.sub(r"@[-\w$.]+", lambda m: str(self.mod.symbol(m[0])), v)), bits)

    def value(self, v, bits=0):
        """what a value is, as something to compare"""
        if bits: return self.lin(v, bits).key()
        v = v.strip()
        if v[0] != "%": return ("const", re.sub(r"@[-\w$.]+", lambda m: str(self.mod.symbol(m[0])), v))
        if v in self.params: return ("param", self.params[v])
        if v in self.vals: r = self.vals[v]; return r.key() if isinstance(r, Lin) else r
        if v in self.phis: return ("phi", self.order.get(self.home[v], -1), self.phihash.get(v, 0)) if self.phase else ("ssa", v)
        d = self.defs[v]; b = self.result_bits(d)
        if b: return self.lin(v, b).key()
        self.vals[v] = r = self.compute(v, d, 0)
        return r

    def result_bits(self, d):
        op, _, rest = d.partition(" ")
        if op in ("icmp", "fcmp"): return 1
        if op in ("trunc", "zext", "sext", "ptrtoint", "inttoptr", "fptosi", "fptoui", "bitcast"): return self.bits(rest.rsplit(" to ", 1)[1])
        if op in ("getelementptr", "alloca"): return 32
        rest = re.sub(FLAGS, "", rest)
        if op == "select": return self.bits(split(rest)[1].split(" ")[0])
        if op == "load": return self.bits(split(rest.replace("volatile ", ""))[0])
        if "call" in (op, rest.split(" ")[0]):
            s = re.sub(r"^((tail|notail|musttail) )?call ", "", d); s = re.sub(r"^((noundef|nonnull|noalias|zeroext|signext|inreg|fastcc|nnan|ninf|nsz|contract|dso_local|align \d+|range\([^)]*\)) )+", "", s); return self.bits(s.split(" ")[0])
        return self.bits(rest.split(" ")[0])

    def address(self, s):
        ty, base, *index = split(s); c, t = self.mod.layout.address(ty, index); r = self.lin(base[4:], 32).plus(Lin(32, c))
        for x, k in t: r = r.plus(self.lin(x, 32), k)
        return r

    def truth(self, v): return self.lin(v, 1).to_bits()[0]

    def compute(self, v, d, bits):
        op, _, rest = d.partition(" "); disjoint = rest.startswith("disjoint "); rest = re.sub(FLAGS, "", rest)
        if op in ("add", "sub", "mul", "shl", "or", "and", "xor", "lshr", "ashr"):
            ty, ab = rest.split(" ", 1); x, y = split(ab); X, Y = self.lin(x, bits), self.lin(y, bits)
            if op == "add" and bits > 1 or op == "or" and disjoint: return X.plus(Y)
            if op == "sub" and bits > 1: return X.plus(Y, -1)
            if op == "mul":
                if not Y.t or not X.t: return X.times(Y.c) if not Y.t else Y.times(X.c)
                return ("mul", bits, tuple(sorted((X.key(), Y.key()), key=repr)))
            if op in ("shl", "lshr", "ashr"):
                if Y.t or Y.c >= bits: return (op, bits, X.key(), Y.key())
                if op == "shl": return X.times(1 << Y.c)
                b = X.to_bits(); return from_bits(b[Y.c:] + [0 if op == "lshr" else b[-1]] * Y.c)
            if op == "and" and not Y.t:   # carries from above the mask can't matter
                X = Lin(bits, X.c, X.t); n = Y.c.bit_length()
                if n < bits and Y.c == (1 << n) - 1 and X.to_bits(False) is None and (e := Lin(n, X.c, X.t).exact(False)): return Lin(bits, e[1], e[0])
                if n < bits: b = self.cut(X, n) + [0] * (bits - n); return from_bits([z if Y.c >> i & 1 else 0 for i, z in enumerate(b)])
            f = {"and": b_and, "or": b_or, "xor": b_xor, "add": b_xor, "sub": b_xor}[op]
            return from_bits([f(p, q) for p, q in zip(X.to_bits(), Y.to_bits())])
        if op in ("ptrtoint", "inttoptr") and re.search(r"^(ptr|i32) .* to (ptr|i32)$", rest): return self.lin(rest[4:rest.rindex(" to ")], 32)
        if op in ("trunc", "zext", "sext") and (m := re.fullmatch(r"i(\d+) (\S+) to i(\d+)", rest)):
            X = self.lin(m[2], int(m[1]))
            if op == "trunc": b = X.to_bits(False); return from_bits(b[:bits]) if b else Lin(bits, X.c, X.t)
            if X.to_bits(False) is None and (e := X.exact(op == "sext")): return Lin(bits, e[1], e[0])   # no carry gets lost
            b = X.to_bits(); return from_bits(b + [0 if op == "zext" else b[-1]] * (bits - len(b)))
        if op == "getelementptr": return self.address(rest)
        if op == "icmp":
            pred, ty, ab = rest.split(" ", 2); n = self.bits(ty); x, y = split(ab)
            if not n: return ("icmp", pred, self.value(x), self.value(y))
            return from_bits([self.compare(pred, n, self.lin(x, n), self.lin(y, n))])
        if op == "select":
            c, x, y = split(rest); cond = self.truth(c.split(" ", 1)[1]); ty, _, x = x.partition(" "); y = y.partition(" ")[2]
            if bits == 1: p, q = self.truth(x), self.truth(y); return from_bits([b_or(b_and(cond, p), b_and(b_xor(cond, 1), q))])
            if bits:
                X, Y = self.lin(x, bits), self.lin(y, bits); z = X.plus(Y, -1)
                if not z.t and cond not in (0, 1): return Y.plus(Lin(bits, 0, {(cond, 1): z.c}))   # one of two numbers
                X, Y = X.key(), Y.key()
            else: X, Y = self.value(x), self.value(y)
            if cond in (0, 1): return X if cond else Y
            if cond[1]: cond, X, Y = b_xor(cond, 1), Y, X
            return ("select", bits or ty, cond, X, Y)
        if op == "alloca": return ("local", self.allocas.get(v, 0), self.mod.layout.of(split(rest)[0])[0])
        if op == "load":
            ty, p = split(rest.replace("volatile ", ""))[:2]; at = self.lin(p[4:], 32); epoch = self.epoch.get(v, 0) if self.phase else v
            if "volatile" in rest or not bits: return ("load", "volatile" in rest, self.typ(ty), at.key(), epoch)
            return from_bits([("x", 0, (("m", Lin(32, 0, at.t).key(), epoch, at.c * 8 + i),)) for i in range(bits)])
        if op in ("call", "tail", "notail", "musttail"):
            if m := re.search(r"@llvm\.([\w.]+?)(?:\.[fip]\d*\w*)*\((.*)\)$", d):
                if m[1] in PURE:
                    a = [self.arg(a) for a in split(m[2])]
                    return ("pure", m[1], bits, tuple(sorted(a, key=repr) if m[1] in ("umin", "umax", "smin", "smax") else a))
            return ("result", self.epoch.get(v, 0) if self.phase else v)
        if op == "phi": raise ValueError("phi")
        return (op, re.sub(NAME, lambda m: str(H(self.value(m[0]))), re.sub(r"@[-\w$.]+", lambda m: str(self.mod.symbol(m[0])), rest)))

    def cut(self, X, n):
        """the lowest n bits, without what only matters higher up"""
        if (b := X.to_bits(False)) is not None: return b[:n]
        return Lin(n, X.c, X.t).to_bits()

    def compare(self, pred, n, X, Y):
        """a comparison as one bit"""
        if pred in SWAP: return b_xor(self.compare(SWAP[pred], n, X, Y), 1)
        if pred in ("sgt", "ugt"): X, Y, pred = Y, X, pred[0] + "lt"
        if pred == "eq":
            x, y = X.exact(False), Y.exact(False)
            if not (x and y): x, y = X.exact(True), Y.exact(True)
        else: x, y = X.exact(pred == "slt"), Y.exact(pred == "slt")
        if x and y:
            t = collections.Counter(x[0])
            for f, k in y[0].items(): t[f] -= k
            t = {f: k for f, k in t.items() if k}; c = x[1] - y[1]
            return is_zero(t, c) if pred == "eq" else below_zero(t, c)
        if pred == "eq":
            z = X.plus(Y, -1); k = [z.c, *z.t.values()]; s = min((q & -q).bit_length() - 1 for q in k if q) if any(k) else 0
            z = Lin(n - s, z.c >> s, {f: q >> s for f, q in z.t.items()}); return bit_of(("same", min(z.key(), z.times(-1).key(), key=repr)), 0)
        if not X.t:   # number < y is not (y < number + 1)
            if X.c == (1 << n - (pred == "slt")) - 1: return 0
            return b_xor(self.compare(pred, n, Y, Lin(n, X.c + 1)), 1)
        if pred == "ult" and not Y.t and 2 <= Y.c < 4 and X.c:   # x + 1 < 2 is x == -1 or x == 0
            r = 0
            for j in range(Y.c): r = b_or(r, self.compare("eq", n, X, Lin(n, j)))
            return r
        if pred == "ult" and not Y.t and X.c and 0 < (1 << n) - Y.c < 4:
            r = 0
            for j in range(Y.c, 1 << n): r = b_or(r, self.compare("eq", n, X, Lin(n, j)))
            return b_xor(r, 1)
        if pred == "ult" and not Y.t and Y.c < 2: return self.compare("eq", n, X, Lin(n)) if Y.c else 0
        return bit_of((pred, n, X.key(), Y.key()), 0)

    def typ(self, t): return "i32" if t == "ptr" else t if not t.startswith("%") else H(t)

    def arg(self, a):
        a = re.sub(r"\b(noundef|nonnull|nocapture|readonly|writeonly|noalias|immarg|zeroext|signext|inreg|returned|align \d+|dereferenceable\(\d+\)|dereferenceable_or_null\(\d+\)|range\([^)]*\)|captures\(none\)|byval\([^)]*\)|initializes\(.*?\)\)) ", "", a + " ").strip()
        ty, _, v = a.partition(" ")
        return self.typ(ty), self.value(v, self.bits(ty)) if v else ""

    def term(self, l):
        """a block's end with its targets, always written the same way round"""
        if l.startswith("br label"): return ("go",), [l.split("label ")[1]]
        if l.startswith("br i1"):
            c, a, b = split(l[6:]); c = self.truth(c); a, b = a[6:], b[6:]
            if c not in (0, 1) and c[1]: c, a, b = b_xor(c, 1), b, a
            return ("if", c), [a, b]
        if l.startswith("switch"):
            m = re.match(rf"switch (i\d+) (\S+), label ({NAME}) \[(.*)\]", l); cases = sorted((int(x) & (1 << self.bits(m[1])) - 1, t) for x, t in re.findall(rf"i\d+ (-?\d+), label ({NAME})", m[4]))
            return ("switch", self.value(m[2], self.bits(m[1])), tuple(c for c, _ in cases)), [m[3]] + [t for _, t in cases]
        if l.startswith("ret"): p = l[4:].split(" ", 1); return ("ret", self.value(p[1], self.bits(p[0])) if len(p) > 1 else ""), []
        return (l.split(" ")[0],), []

    def private(self, at):
        """an address that can't lead to a local variable: a number, a parameter or a loop counter plus something small"""
        def ok(x): return x[0] == "b" and (x[1][0] in ("param", "round") or x[1][0] == "sum" and all(ok(z) for (f, _), _ in x[1][3] for z in f[2])) or x[0] == "and" and all(ok(z) for p in x[1] for z in p[2])
        return int(all((1 << w) * abs(signed(k, 32)) <= 1 << 24 or all(ok(z) for z in first[2]) for (first, w), k in at.t.items()))

    def number(self):
        """blocks in the order they're reached, effects in the order they happen, locals in the order they're used"""
        order, stack = {}, [self.entry]
        while stack:
            b = stack.pop()
            if b in order: continue
            order[b] = len(order); stack += self.term(self.blocks[b][-1][1])[1][::-1]
        changed = order != self.order; self.order = order; self.vals = {}
        ids, epoch, preds = {}, {}, collections.defaultdict(list)
        for b in order:
            for s in self.term(self.blocks[b][-1][1])[1]: preds[s].append(b)
        # what memory looks like at the start and end of each block: the last thing that changed it, or the block where
        # different pasts meet. "far" leaves out writes to local variables, which only a pointer from memory could see
        ins = {b: [d for _, d in self.blocks[b]] for b in order}
        last = {b: ([i for i, d in enumerate(ds) if self.is_effect(d)], [i for i, d in enumerate(ds) if self.is_effect(d) and not (d.startswith("store ") and self.local_store(d))]) for b, ds in ins.items()}
        state = {}
        for k in 0, 1:
            out, start = {}, {}
            for _ in range(len(order) + 2):
                old = dict(out)
                for b in order:
                    seen = {out[q] for q in preds[b] if q in out} | ({"start"} if b == self.entry else set())
                    start[b] = seen.pop() if len(seen) == 1 else ("meet", order[b]) if start.get(b) is None or len(seen) != 1 else start[b]
                    out[b] = (order[b], len(last[b][k])) if last[b][k] else start[b]
                if old == out: break
            state[k] = start
        for b in order:
            n = far = 0
            done = [self.plain(d) for _, d in self.blocks[b] if self.is_effect(d)]; runs = self.runs(done); cuts = set()
            for name, d in self.blocks[b]:
                for x in re.findall(NAME, d) if "@llvm.lifetime" not in d else ():
                    if self.defs.get(x, "").startswith("alloca") and x not in self.listed: ids.setdefault(x, len(ids))
                if self.is_effect(d):
                    n += 1; far += not (d.startswith("store ") and self.local_store(d))
                    if name: epoch[name] = (order[b], "call", far)
                elif d.startswith("load "):
                    # as if read before the stores that don't touch it, but after a whole run of them, never inside
                    ty, p = split(d[5:])[:2]; s = self.piece(p, ty); k, j = s[3], n
                    while j and done[j - 1] and self.apart(s, done[j - 1]): j -= 1
                    if inside := next((q for p, q in runs if p < j < q), 0):
                        if inside <= n: j = inside
                        else: cuts.add(j)
                    m = sum(not (e and e[2]) for e in done[:j]) if k else j
                    epoch[name] = ("far" if k else "all", (order[b], m) if m else state[k][b])
            self.pieces[b] = [sum(p < c <= i for c in cuts for p, q in runs if p <= i < q) + (1 + p) * 1000 if (p := next((p for p, q in runs if p <= i < q), None)) is not None else 0 for i in range(len(done))]
        changed |= epoch != self.epoch or ids != self.allocas; self.epoch, self.allocas, self.vals = epoch, ids, {}
        return changed

    def piece(self, p, ty):
        """a piece of memory: address, size, whether it's a whole local or part of one, whether it can't be"""
        a = self.lin(p[4:], 32); return a, self.mod.layout.of(ty)[0], len(a.t) == 1 and next(iter(a.t))[0][2][0][1][0] == "local", self.private(a)

    def plain(self, d):
        """what an ordinary store writes to"""
        if not d.startswith("store ") or "volatile" in d: return None
        x, p = split(d[6:])[:2]; return self.piece(p, x.partition(" ")[0])

    def apart(self, x, y):
        """two pieces of memory that surely don't touch"""
        (a, n, la, pa), (b, k, lb, pb) = x, y
        if la and pb or lb and pa or la and lb and a.t != b.t: return True
        d = signed((b.c - a.c) & 0xffffffff, 32); return a.t == b.t and (d >= n or -d >= k)

    def runs(self, done):
        """stores in a row that don't touch each other, they can happen in any order"""
        out, p = [], 0
        for i in range(len(done) + 1):
            if i == len(done) or not done[i] or any(not self.apart(done[i], o) for o in done[p:i]):
                if i - p > 1: out.append((p, i))
                p = i if i < len(done) and done[i] else i + 1
        return out

    def local_store(self, d):
        a = self.lin(split(d[6:])[1][4:], 32); return len(a.t) == 1 and next(iter(a.t))[0][2][0][1][0] == "local"

    def is_effect(self, d):
        if self.listed and (d.startswith("store ") or "@llvm.mem" in d) and any(x in self.listed for x in re.findall(NAME, d)): return False
        if d.startswith(("store ", "load volatile", "fence", "atomicrmw", "cmpxchg", "load atomic")): return True
        if re.match(r"((tail|notail|musttail) )?call ", d): return not re.search(r"@llvm\.(" + "|".join(map(re.escape, PURE)) + r"|lifetime|assume|dbg|experimental\.noalias)", d)
        return False

    def form(self):
        self.phihash = {p: p for p in self.phis}   # only the same one is the same
        for _ in range(9):
            if not self.number(): break
        else: raise ValueError("doesn't settle")
        self.phihash, self.vals = {}, {}
        rounds = len([p for p in self.phis if p not in self.affine and self.home[p] in self.order])
        for _ in range(min(rounds, 60) + 2):
            new = {p: H((self.order[self.home[p]], self.typ(self.defs[p][4:].split(" ")[0]), sorted(((self.order[b], self.value(v, self.bits(self.defs[p][4:].split(" ")[0]))) for v, b in inc if b in self.order), key=repr)))
                   for p, inc in self.phis.items() if p not in self.affine and self.home[p] in self.order}
            self.phihash, self.vals = new, {}
        out = []
        for b in self.order:
            effects, run, i, piece = [], {}, -1, 0
            def flush():
                effects.extend(sorted(run.values(), key=repr)); run.clear()
            for name, d in self.blocks[b][:-1]:
                if not self.is_effect(d): continue
                i += 1
                if self.pieces[b][i] != piece or not piece: flush(); piece = self.pieces[b][i]
                if d.startswith("store ") and "volatile" not in d:
                    x, p = split(d[6:])[:2]; ty, _, v = x.partition(" "); e = ("store", self.typ(ty), self.value(v, self.bits(ty)), self.lin(p[4:], 32).key())
                    run[len(run)] = e; continue
                if m := re.match(r"(?:(?:tail|notail|musttail) )?call (.*)", d):
                    if (args := self.lists.get(id(d))) is not None:
                        fn, conv, *_ = split(re.search(r"@guest_call(?:64)?\((.*)\)$", d)[1]); effects.append(("guest_call", "guest_call64" in d, self.arg(fn), self.arg(conv), tuple(self.value(x, 32) for x in args))); continue
                    s = m[1]
                    m2 = re.search(rf"(@[-\w$.]+|{NAME})\(", s); callee, j = m2[1], m2.end(); depth, k = 1, j
                    while depth: depth += {"(": 1, ")": -1}.get(s[k], 0); k += 1
                    effects.append(("call", self.mod.symbol(callee) if callee[0] == "@" else self.value(callee, 32), tuple(self.arg(a) for a in split(s[j:k - 1]))))
                else: effects.append((re.sub(NAME, lambda m: H(self.value(m[0], 0)), d),))
            flush(); t, to = self.term(self.blocks[b][-1][1]); out.append((tuple(effects), t, tuple(self.order[x] for x in to)))
        self.out = out
        return ("function", H(out))
