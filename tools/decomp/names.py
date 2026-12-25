#!/usr/bin/env python3
"""names.py [--check]: puts the names of re/names.tsv into the sources. Run it after adding or changing names there.
A function ("fn") gets its name in GAME_FN and wherever it is called, a global ("var") in every GAME_VAR that uses its
address. Everything else about the functions (address, convention) comes from their GAME_FN lines, and the result goes to
decomp/names.h, which CALL() in decomp.h reads. A function that isn't in the list is called sub_<address>, but a name
found only in a GAME_FN line is added to the list. A description there becomes the comment above the function (or goes
next to the global in names.h), an empty one leaves the comment alone. --check only says whether there's something to do."""
import glob, os, re, sys

root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TSV, HEADER = f"{root}/re/names.tsv", f"{root}/decomp/names.h"
CONV = {"CDECLCALL": "CDECL", "THISCALL": "THIS", "STDCALL": "STD", "FASTCALL": "FAST"}
# functions made by a macro: its convention and how it makes the name (WIPE takes the name as it is)
MACRO = {"soft_polygon.c": {"POLY": ("CDECL", "Poly_{0}"), "POLY_MIX": ("CDECL", "PolyMix_{0}")},
         "soft_blit_mmx.c": {"DRAW": ("THIS", "Draw_{0}"), "DRAW_MIX": ("THIS", "Draw_{0}"), "DRAW_KEY": ("THIS", "Draw_{0}")},
         "soft_blit.c": {"BLIT": ("CDECL", "Blit_{0}"), "DRAW": ("THIS", "Surface_{1}")},
         "wipes.c": {"WIPE": ("CDECL", "{1}")},
         "map.c": {"TREE_NEXT": ("THIS", "Next_{0}"), "TREE_PREVIOUS": ("THIS", "Previous_{0}"),
                    "TREE_ERASE_ALL": ("THIS", "EraseAll_{0}"), "TREE_ERASE": ("THIS", "Erase_{0}")}}
DEF = re.compile(r"^GAME_FN\(\s*0x([0-9a-fA-F]+)\s*,\s*(\w+)\s*,\s*([^,]+?)\s*,\s*(\w+)\s*,", re.M)
# the two shapes of function that are there hundreds of times: macros of decomp.h that stand for a whole GAME_FN
SHORT = re.compile(r"^(GAME_(?:DELETE|EMPTY_INIT|REF_\w+))\((0x[0-9a-fA-F]+), (\w+)(?=[,)])", re.M)
SHORT_CONV = {"GAME_EMPTY_INIT": "CDECL", "GAME_REF_COPY_TO": "CDECL", "GAME_REF_COPY_NEW": "CDECL"}
MADE = re.compile(r"^((?:POLY|BLIT|DRAW|TREE|WIPE)\w*)\((0x[0-9a-fA-F]+)\s*,\s*(\w+)", re.M)
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


# a global's address where something is read there or it is counted from, but not one just handed to a function
READ = re.compile(r"(\b(?:GAME_VAR|FIELD)\(\w+(?: \w+)*[ *]*, *(?:\([\w *]+\))* *)(0x[0-9a-fA-F]+)[uU]?(?= *[,)])")
COUNTED = re.compile(r"()\b(0x0*[a5][0-9a-fA-F]{5})[uU]?\b(?! *[,)])")


TYPE = {}


def use(m, var):
    """a global where its address stood"""
    a = int(m[2], 16)
    if a not in var: return m[0]
    return f"{m[1]}ADDR({var[a][0]})"


def read_list():
    fn, var = {}, {}
    for n, line in enumerate(open(TSV) if os.path.exists(TSV) else [], 1):
        if n == 1 or not line.strip(): continue
        kind, addr, name, text, ty = (line.rstrip("\n").split("\t") + [""] * 4)[:5]
        table = {"fn": fn, "var": var}[kind]; a = int(addr, 16)
        if a in table: sys.exit(f"names.tsv:{n}: {addr} is there twice")
        if not re.fullmatch(r"[A-Za-z_]\w*", name): sys.exit(f"names.tsv:{n}: {name!r} is not a name")
        table[a] = (name, text)
        if kind == "var": TYPE[a] = ty or "uint32_t"
    return fn, var


PLAIN = re.compile(r"\bGAME_VAR\((\w+(?: \*)?), ADDR\((\w+)\)\)")


def macro_of(path, name):
    table = MACRO.get(os.path.basename(path), {})
    return table.get(name) or next((table[k] for k in sorted(table, key=len, reverse=True) if name.startswith(k)), None)


def args_end(text, i):
    depth = 1
    while depth:
        depth += {"(": 1, ")": -1}.get(text[i], 0); i += 1
    return i - 1


def main():
    fn, var = read_list()
    files = {p: open(p).read() for p in sorted(glob.glob(f"{root}/decomp/**/*.[ch]", recursive=True)) if p != HEADER}
    before = dict(files); conv, made, old = {}, {}, {}
    if os.path.exists(HEADER):
        old = {m[2]: int(m[3], 16) for m in re.finditer(r"^([FC])\((\w+), 0x([0-9a-f]+)", open(HEADER).read(), re.M)}
        old |= {m[1]: int(m[2], 16) for m in re.finditer(r"^#define (\w+) (?:GAME_VAR\(.*?, |\(\*?\(.*?\))0x([0-9a-f]+)\)", open(HEADER).read(), re.M)}
    defined = {}
    for p, t in files.items():
        for m in DEF.finditer(t):
            a = int(m[1], 16); conv[a] = CONV[m[2]]; defined.setdefault(a, (p, m[4]))   # one is there twice
            if a not in fn and not m[4].startswith("sub_"): fn[a] = (m[4], "")
        for m in SHORT.finditer(t):
            a = int(m[2], 16); conv[a] = SHORT_CONV.get(m[1], "THIS"); defined.setdefault(a, (p, m[3])); fn.setdefault(a, (m[3], ""))
        for m in MADE.finditer(t):
            if how := macro_of(p, m[1]):
                a = int(m[2], 16); conv[a] = how[0]; made[a] = how[1].format(m[2], m[3])
    name = {a: f"sub_{a:x}" for a in conv} | {a: n for a, (n, _) in fn.items()} | made
    names = list(name.values()) + [n for n, _ in var.values()]
    if len(set(names)) != len(names): sys.exit("used twice: " + " ".join(sorted({n for n in names if names.count(n) > 1})))
    old |= {n: a for a, (_, n) in defined.items()}
    new_fn = {n: name[a] for n, a in old.items() if a in name}
    new_var = {n: var[a][0] if a in var else f"0x{a:x}" for n, a in old.items() if a not in name}
    gone = {n: m for n, m in new_var.items() if n != m}
    moved = {n: m for n, m in {**new_fn, **new_var}.items() if n != m and "_" in n}
    real = {a: n for a, n in name.items() if a in fn}

    types = {n: TYPE[a] for a, (n, _) in var.items()}

    def named(m):   # a function's address as a value
        a = int(m[0].rstrip("uU"), 16)
        return "AT_" + real[a] if a in real else m[0]

    def call(m):
        a = int(m[3], 16) if m[3].startswith("0x") else old.get(m[3][3:], -1)
        if a not in name: return m[0]
        if a in conv and conv[a] == m[1]: return f"CALL{m[2] or ''}({name[a]}"
        return f"CALL_{m[1]}{m[2] or ''}(AT_{name[a]}"

    def code(t, here, pointers):
        t = re.sub(r"\bCALL_(CDECL|THIS|STD|FAST)(64)?\(\s*(?:\(uint32_t\)|\(void \*\))?(0x[0-9a-fA-F]+|AT_\w+?)[uU]?(?=\s*[,)])", call, t)
        t = re.sub(r"\bCALL(64)?\((\w+)", lambda m: f"CALL{m[1] or ''}({new_fn.get(m[2], m[2])}", t)
        t = re.sub(r"\bAT_(\w+)", lambda m: "AT_" + new_fn.get(m[1], m[1]), t)
        t = re.sub(r"^(GAME_DELETE\(0x[0-9a-fA-F]+, \w+, )(\w+)", lambda m: m[1] + new_fn.get(m[2], m[2]), t, flags=re.M)
        if pointers: t = re.sub(r"(?<!GAME_FN\()(?<!GAME_DELETE\()(?<!GAME_EMPTY_INIT\()(?<!GAME_REF_DESTRUCT\()(?<!GAME_REF_RELEASE\()(?<!GAME_REF_CONSTRUCT\()(?<!GAME_REF_COPY\()(?<!GAME_REF_COPY_TO\()(?<!GAME_REF_COPY_NEW\()\b0x0*[45][0-9a-fA-F]{5}[uU]?\b", named, t)
        if here: t = re.sub(r"\b\w+\b", lambda m: here.get(m[0], m[0]), t)
        for where in READ, COUNTED: t = where.sub(lambda m: use(m, var), t)
        t = PLAIN.sub(lambda m: m[2] if types.get(m[2]) == m[1] else m[0], t)
        if gone: t = re.sub(r"\b[A-Z]\w*_\w+\b", lambda m: gone.get(m[0], m[0]), t)
        return t

    def comment(t):
        t = re.sub(r"\b\w+\b", lambda m: moved.get(m[0], m[0]), t)
        return re.sub(r"\b0x0*([45][0-9a-fA-F]{5}|a[0-9a-fA-F]{5})\b", lambda m: real.get(int(m[1], 16)) or var.get(int(m[1], 16), (m[0],))[0], t)

    for p, t in files.items():
        here = {n: name[a] for a, (q, n) in defined.items() if q == p and n != name[a]} if DEF.search(t) or SHORT.search(t) else {}
        pointers = os.path.basename(p) not in MACRO   # those make names out of addresses
        parts, i = [], 0
        for m in COMMENT.finditer(t): parts += [code(t[i:m.start()], here, pointers), comment(m[0])]; i = m.end()
        t = "".join(parts) + code(t[i:], here, pointers)
        for m in list(DEF.finditer(t))[::-1]:
            text = fn.get(int(m[1], 16), ("", ""))[1]
            if text:
                head = re.sub(r"(?<![^\n])/\*(?:(?!\*/).)*\*/\n\Z", "", t[:m.start()], flags=re.S)
                t = f"{head}/* {text} */\n{t[m.start():]}"
        files[p] = t

    rows = [("fn", a, n, d) for a, (n, d) in fn.items() if a not in made] + [("var", a, n, d) for a, (n, d) in var.items()]
    out = {p: t for p, t in files.items() if t != before[p]}
    out[TSV] = "kind\taddress\tname\tdescription\ttype\n" + "".join(f"{k}\t{a:08x}\t{n}\t{d}\t{TYPE[a] if k == 'var' else ''}\n" for k, a, n, d in sorted(rows, key=lambda r: r[1]))
    out[HEADER] = "".join([
        "/* Made by tools/decomp/names.py from re/names.tsv, change names there.\n",
        " * F is a function with the convention it's called with, C one that has no C version */\n#pragma once\n",
        "#define F(name, addr, conv) AT_##name = addr, CC_##name = CONV_##conv,\n#define C(name, addr) AT_##name = addr,\nenum {\n",
        *(f"F({name[a]}, 0x{a:x}, {conv[a]})\n" if a in conv else f"C({name[a]}, 0x{a:x})\n" for a in sorted(name)), "};\n#undef F\n#undef C\n\n/* the globals. A type with [] in names.tsv makes an array */\n",
        *(f"typedef struct {s} {s};\n" for s in sorted({ty[:-2] for ty in TYPE.values() if re.fullmatch(r"[A-Z]\w* \*", ty)})),
        *(f"#define {n} " + (f"(*({TYPE[a][:-2]} (*)[])0x{a:x})" if TYPE[a].endswith("[]") else f"GAME_VAR({TYPE[a]}, 0x{a:x})") + (f"   /* {d} */" if d else "") + "\n" for a, (n, d) in sorted(var.items()))])
    out = {p: t for p, t in out.items() if not os.path.exists(p) or open(p).read() != t}
    if "--check" in sys.argv: sys.exit(f"{len(out)} files to change" if out else 0)
    for p, t in out.items(): open(p, "w").write(t)
    print(f"{len(fn)} functions and {len(var)} globals have names, {len(out)} files changed")


main()
