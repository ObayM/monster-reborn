#!/usr/bin/env python3
"""same.py OLD NEW [ADDR|FILE ..]: proves that a rewrite of decompiled functions changed nothing. OLD and NEW are two copies
of the repo. Each function is compiled in both (gcc and clang, several optimization levels) until one of them makes the
same machine code of both versions, and then they must do the same thing (except where C itself leaves it open, like index -1
of an array in a struct, fakeworld/judge.sh sees those). Where a function lives, what it's called, which
helpers and types it uses doesn't matter. Prints per function: SAME how, DIFF (with -d the difference), or ERROR.
Without addresses it does every function whose file differs. -j prints JSON lines. CLANG=path if it's not in PATH."""
import collections, difflib, glob, hashlib, json, os, re, struct, subprocess, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import irform, paths

CLANG = os.environ.get("CLANG", "clang")
BASE = ("-m32 -g0 -w -fno-pie -fno-pic -msse2 -mfpmath=sse -fno-strict-aliasing -fwrapv -fno-stack-protector -U_FORTIFY_SOURCE "
        "-D_FORTIFY_SOURCE=0 -D_FILE_OFFSET_BITS=64 -ffunction-sections -fdata-sections").split()
LEVELS = [("gcc -O1", ["gcc", "-O1", "-mincoming-stack-boundary=2"]), ("clang -O2", [CLANG, "-O2", "-mstack-alignment=4"]),
          ("gcc -O2", ["gcc", "-O2", "-mincoming-stack-boundary=2", "-finline-limit=2000"]), ("clang -O3", [CLANG, "-O3", "-mstack-alignment=4", "-mllvm", "-inline-threshold=5000"]),
          ("llvm", None), ("clang -Os", [CLANG, "-Os", "-mstack-alignment=4", "-mllvm", "-inline-threshold=5000"])]
DEF = re.compile(r"^GAME_FN\(\s*0x([0-9a-fA-F]+)\s*,\s*(\w+)\s*,\s*([^,]+?)\s*,\s*(\w+)\s*,\s*", re.M)
# macros of decomp.h that stand for a whole function
SHORT = {"GAME_DELETE": ("THISCALL", "uint32_t", "(void *self, uint32_t flags)"), "GAME_EMPTY_INIT": ("CDECLCALL", "uint32_t", "(void)"),
         "GAME_REF_DESTRUCT": ("THISCALL", "void", "(void *self)"), "GAME_REF_RELEASE": ("THISCALL", "void", "(void *self)"),
         "GAME_REF_CONSTRUCT": ("THISCALL", "uint32_t", "(void *self, void *obj, uint32_t owns)"),
         "GAME_REF_COPY": ("THISCALL", "uint32_t", "(void *self, void *other)"), "GAME_REF_COPY_TO": ("CDECLCALL", "void", "(void *self, void *other)"),
         "GAME_REF_COPY_NEW": ("CDECLCALL", "uint32_t", "(void *self, void *other)")}
LLVM = os.environ.get("LLVM", "clang-19 opt-19 llc-19").split()
CACHE = os.path.join(tempfile.gettempdir(), "same-cache-" + str(os.getuid()))


def llvm(root, rel, out):
    """the function as optimized LLVM IR, with address arithmetic turned into plain sums first, for irform.py to compare"""
    run = lambda cmd, **k: subprocess.run(cmd, cwd=root, capture_output=True, text=True, **k)
    r = run([LLVM[0], "-O1", "-Xclang", "-disable-llvm-passes", "-S", "-emit-llvm", "-mstack-alignment=4", *BASE, "-o", "-", rel])
    if r.returncode: return r
    r = run([LLVM[1], "-S", "-passes=function(sroa)"], input=r.stdout)
    if r.returncode: return r
    lines, local, types, k = [], set(), irform.Layout(r.stdout), 0
    for l in r.stdout.split("\n"):
        if l.startswith("define"): local = set()
        if m := re.match(r"  (%\S+) = alloca", l): local.add(m[1])
        if m := re.match(r"  (%\S+) = getelementptr (?:(?:inbounds|nuw|nusw) )*(.+)$", l):
            name, (ty, base, *index) = m[1], irform.split(m[2]); base = base[4:]
            if base in local: local.add(name)
            else:
                k += 1; lines.append(f"  %p.{k}.0 = ptrtoint ptr {base} to i32"); const, terms = types.address(ty, index)
                for n, (x, size) in enumerate(terms): lines += [f"  %m.{k}.{n} = mul i32 {x}, {size}", f"  %p.{k}.{n + 1} = add i32 %p.{k}.{n}, %m.{k}.{n}"]
                lines.append(f"  %p.{k}.c = add i32 %p.{k}.{len(terms)}, {const}"); l = f"  {name} = inttoptr i32 %p.{k}.c to ptr"
        lines.append(l)
    return run([LLVM[1], "-S", "-passes=default<O2>,function(reassociate,gvn,instcombine,simplifycfg)", "-inline-threshold=5000",
                "-vectorize-loops=false", "-vectorize-slp=false", "-unroll-threshold=0", "-o", out], input="\n".join(lines))


class Form:
    """like Obj, for the forms of irform.py"""
    def __init__(self, path): self.m = irform.Module(open(path).read())
    def fn(self, name): return self.m.symbol("@" + name)


def scan(root):
    out = {}
    for p in glob.glob(f"{root}/decomp/**/*.c", recursive=True):
        t = open(p, errors="replace").read()
        for m in DEF.finditer(t):
            i, depth = m.end() + 1, 1
            while depth and i < len(t): depth += {"(": 1, ")": -1}.get(t[i], 0); i += 1
            out[int(m[1], 16)] = (os.path.relpath(p, root), m[4], m[2], m[3], t[m.end():i])
        for m in re.finditer(r"^(GAME_\w+)\((0x[0-9a-fA-F]+), (\w+)(?=[,)])", t, re.M):
            if m[1] in SHORT: out[int(m[2], 16)] = (os.path.relpath(p, root), m[3], *SHORT[m[1]])
    return out


def width(s):
    s = re.sub(r"/\*.*?\*/", "", s)
    if "*" in s or "[" in s: return "p"
    for w in "uint8_t int8_t char uint16_t int16_t short uint64_t int64_t double float x87 struct".split():
        if re.search(rf"\b{w}\b", s): return w
    return "p"


def sig(conv, ret, args):
    ret = ret.strip(); args = re.sub(r"\s+", " ", args.strip()[1:-1]).strip()
    r = "void" if ret == "void" else width(ret)
    if args in ("", "void"): return conv, r, ()
    parts, depth, cur = [], 0, ""
    for c in args:
        depth += {"(": 1, ")": -1}.get(c, 0)
        if c == "," and not depth: parts.append(cur); cur = ""
        else: cur += c
    return conv, r, tuple(width(x) for x in parts + [cur])


def headers_hash(root):
    h = hashlib.sha1()
    for p in sorted(glob.glob(f"{root}/decomp/**/*.h", recursive=True) + [f"{root}/core/gcall.h"]): h.update(open(p, "rb").read())
    return h.hexdigest()


def compile_(root, hh, rel, level):
    name, cmd = LEVELS[level]
    src = open(f"{root}/{rel}", "rb").read()
    key = hashlib.sha1(b"13" + src + hh.encode() + name.encode() + rel.encode()).hexdigest()
    obj = f"{CACHE}/{key}.o"
    if not os.path.exists(obj):
        os.makedirs(CACHE, exist_ok=True); tmp = f"{obj}.{os.getpid()}.{id(src)}"
        r = subprocess.run(cmd + BASE + ["-c", "-o", tmp, rel], cwd=root, capture_output=True, text=True) if cmd else llvm(root, rel, tmp)
        if r.returncode: return None, "\n".join(l for l in r.stderr.split("\n") if "error" in l or "undefined" in l)[:1500] or r.stderr[:1500]
        os.replace(tmp, obj)
    return obj, ""


class Obj:
    """what a function is made of: its code with every relocation replaced by what it points at"""
    def __init__(self, path):
        d = self.d = open(path, "rb").read()
        off, = struct.unpack_from("<I", d, 32); n, sx = struct.unpack_from("<HH", d, 48)
        self.S = [struct.unpack_from("<10I", d, off + 40 * i) for i in range(n)]
        cs = lambda t, o: d[self.S[t][4] + o:d.index(b"\0", self.S[t][4] + o)].decode("latin-1")
        self.names = [cs(sx, s[0]) for s in self.S]; self.syms, self.rel, self.at = [], collections.defaultdict(list), {}
        for i, s in enumerate(self.S):
            if s[1] == 2:
                for k in range(s[5] // 16):
                    y = struct.unpack_from("<IIIBBH", d, s[4] + 16 * k); self.syms.append((cs(s[6], y[0]),) + y[1:])
        for y in self.syms:
            if y[3] & 15 == 2: self.at[y[0]] = y
        for i, s in enumerate(self.S):
            if s[1] == 9:
                for k in range(s[5] // 8):
                    o, info = struct.unpack_from("<II", d, s[4] + 8 * k); self.rel[s[7]].append((o, info & 255, self.syms[info >> 8]))
        self.memo, self.busy = {}, []

    def data(self, i): s = self.S[i]; return self.d[s[4]:s[4] + s[5]] if s[1] != 8 else b"\0" * s[5]

    def place(self, sec, off, kind):
        """what lies at an offset of a section, whatever its name is"""
        s = self.S[sec]
        if s[2] & 4: # code
            for y in self.at.values():
                if y[5] == sec and y[1] <= off < y[1] + max(y[2], 1): return ("code", self.fn(y[0]), off - y[1])
            return ("code?", off)
        b = self.data(sec)
        if s[2] & 0x20: return ("str", b[off:b.index(b"\0", off)]) if 0 <= off < len(b) else ("off", off)
        if self.names[sec].startswith(".rodata.cst"): return ("cst", b[off:off + s[9]])
        y = next((y for y in self.syms if y[5] == sec and y[3] & 15 == 1 and y[1] <= off < y[1] + max(y[2], 1)), None)
        lo, hi = (y[1], y[1] + y[2]) if y else (0, len(b))
        key = ("d", sec, lo)
        if key in self.memo: return ("data", self.memo[key], off - lo)
        if key in self.busy: return ("data loop", len(self.busy) - self.busy.index(key))
        self.busy.append(key); v = self.canon(sec, lo, hi); self.busy.pop(); self.memo[key] = v
        return ("data", v, off - lo)

    def canon(self, sec, lo, hi):
        b = bytearray(self.data(sec)[lo:hi]); out = []
        for o, kind, y in sorted(self.rel[sec], key=lambda r: r[0]):
            if not lo <= o < hi: continue
            add = struct.unpack_from("<i", b, o - lo)[0]; b[o - lo:o - lo + 4] = b"RRRR"
            if y[5] == 0: to = ("ext", y[0], add)
            elif y[5] > 0xff00: to = ("abs", y[1], add)
            elif self.S[y[5]][2] & 4 and self.busy and y[5] == getattr(self, "cur", -1) : to = ("self", y[1] + add - getattr(self, "curlo", 0))
            else:
                a = add + (4 if kind == 2 else 0); to = self.place(y[5], y[1] + a, kind)
            out.append((o - lo, kind, to))
        return hashlib.sha1(repr((bytes(b), out)).encode()).hexdigest()

    def fn(self, name):
        if name in self.memo: return self.memo[name]
        if name in self.busy: return f"loop{len(self.busy) - self.busy.index(name)}"
        y = self.at[name]; old = getattr(self, "cur", -1), getattr(self, "curlo", 0)
        self.busy.append(name); self.cur, self.curlo = y[5], y[1]
        v = self.canon(y[5], y[1], y[1] + y[2])
        self.busy.pop(); self.cur, self.curlo = old; self.memo[name] = v
        return v


def asm(obj, name):
    o = Obj(obj); sec = o.names[o.at[name][5]]
    t = subprocess.run(["objdump", "-dr", "--no-show-raw-insn", "-M", "intel", "-j", sec, obj], capture_output=True, text=True).stdout
    return [re.sub(r"^\s*[0-9a-f]+:\s*", "", l).split("<")[0].strip() for l in t.split("\n")[7:] if l.strip()]


def files_job(a):
    """all functions of one new file against the old ones, one compiler setting"""
    old, new, hho, hhn, addrs, A, B, level = a
    rel = B[addrs[0]][0]; nobj, err = compile_(new, hhn, rel, level)
    if not nobj: return {x: ("ERROR", err) for x in addrs}
    kind = Form if LEVELS[level][1] is None else Obj; N = kind(nobj); out = {}; cache = {}
    for x in addrs:
        orel, oname = A[x][0], A[x][1]
        if orel not in cache:
            p, err = compile_(old, hho, orel, level); cache[orel] = (kind(p) if p else None, p)
        O, p = cache[orel]
        if not O: out[x] = ("ERROR", "the old version does not compile: " + err); continue
        try:
            same = O.fn(oname) == N.fn(B[x][1])
            if not same and kind is Form: same = paths.same(O.m, oname, N.m, B[x][1])
        except (KeyError, RecursionError, ValueError, IndexError, TypeError, AttributeError, StopIteration, paths.Refuse) as e:
            if LEVELS[level][1] is None: out[x] = ("DIFF", (p, oname, nobj, B[x][1])); continue
            out[x] = ("ERROR", f"no code for {e}"); continue
        out[x] = ("SAME" if same else "DIFF", (p, oname, nobj, B[x][1]))
    return out


def compare(old, new, want=None, detail=False):
    A, B = scan(old), scan(new); res = {}
    if want is None:
        rd = lambda r, f: open(f"{r}/{f}", "rb").read() if os.path.exists(f"{r}/{f}") else None
        differ = {f for f in {v[0] for v in B.values()} if rd(old, f) != rd(new, f)}
        if headers_hash(old) != headers_hash(new): differ = {v[0] for v in B.values()}
        want = [x for x in B if B[x][0] in differ]
        for x in A.keys() - B.keys(): res[x] = ("ERROR", "gone")
    todo = collections.defaultdict(list); kept = {}
    for x in want:
        if x not in B or x not in A: res[x] = ("ERROR", "not in " + ("the new" if x not in B else "the old") + " version"); continue
        so, sn = sig(*A[x][2:]), sig(*B[x][2:])
        # a parameter may get wider: it's a whole stack slot either way, what's read of it is compared
        so = so[:2] + (tuple(n if n == "p" and o in ("uint8_t", "int8_t", "char", "uint16_t", "int16_t", "short") else o for o, n in zip(so[2], sn[2])),) if len(so[2]) == len(sn[2]) else so
        if so != sn: res[x] = ("ERROR", f"the signature must keep its convention and widths (p = 32 bits or a pointer): was {so}, now {sn}"); continue
        todo[B[x][0]].append(x)
    hho, hhn = headers_hash(old), headers_hash(new)
    with ProcessPoolExecutor() as ex:
        for level in range(len(LEVELS)):
            jobs = [(old, new, hho, hhn, xs, {x: A[x] for x in xs}, {x: B[x] for x in xs}, level) for xs in todo.values()]
            todo = collections.defaultdict(list)
            for job, r in zip(jobs, ex.map(files_job, jobs, chunksize=4)):
                for x, (what, how) in r.items():
                    if what == "SAME": res[x] = ("SAME", LEVELS[level][0])
                    elif what == "ERROR" and level == 0: res[x] = (what, how)
                    else:
                        if what == "DIFF" and (level < 2): kept[x] = how
                        todo[B[x][0]].append(x)
            if not todo: break
    for xs in todo.values():
        for x in xs:
            d = ""
            if detail and x in kept:
                p, a, q, b = kept[x]; d = "\n".join(list(difflib.unified_diff(asm(p, a), asm(q, b), "old", "new", n=2, lineterm=""))[2:50])
            res[x] = ("DIFF", d)
    return res


if __name__ == "__main__":
    av = [a for a in sys.argv[1:] if a not in ("-d", "-j")]
    old, new = (os.path.abspath(p) for p in av[:2]); want = None
    if av[2:]:
        B = scan(new); want = []
        for a in av[2:]: want += [int(a, 16)] if re.fullmatch(r"(0x)?[0-9a-fA-F]+", a) else [x for x, v in B.items() if v[0] == a]
    r = compare(old, new, want, "-d" in sys.argv)
    for x, (what, how) in sorted(r.items()):
        if "-j" in sys.argv: print(json.dumps([f"{x:08x}", what, how]))
        elif what != "SAME": print(f"{x:08x} {what} {how}")
    c = collections.Counter(v[0] + (" " + v[1] if v[0] == "SAME" else "") for v in r.values())
    if "-j" not in sys.argv: print(", ".join(f"{n} {k}" for k, n in c.most_common()))
    sys.exit(any(v[0] != "SAME" for v in r.values()))
