#!/usr/bin/env python3
"""draft.py [--batch N] [--max-size B] [--rounds R] [--only ADDR,...]
Decompiles game functions in batches: an LLM (use-deepseek) drafts each one from Ghidra's C and the
disassembly into decomp/auto/<addr>.c, the server compiles them and checks each against the original
(tools/decomp/verify.sh); what fails gets one retry with the error, then lands in rejected.txt.
Needs tools/decomp/refs.sh run on the server first, the game exe (YGO_EXE) and the LLM keys in the env.
Touch build/dc/STOP to end after the current batch."""
import argparse, concurrent.futures as cf, gzip, json, os, re, struct, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HERE = os.path.join(ROOT, 'tools/decomp')
AUTO = os.path.join(ROOT, 'decomp/auto')
CACHE = os.path.join(ROOT, 'build/dc'); os.makedirs(CACHE, exist_ok=True); os.makedirs(AUTO, exist_ok=True)
EXE = os.environ.get('YGO_EXE', os.path.expanduser('~/.cache/monster-reborn/game.exe'))
REJECTED = os.path.join(HERE, 'rejected.txt')

def log(*a): print(time.strftime('%H:%M:%S'), *a, flush=True)
def magic(cmd, timeout=3600):
    r = subprocess.run(['magic', 'run', 'nice', '-n', '10', 'bash', '-c', cmd], cwd=ROOT, capture_output=True, text=True, timeout=timeout)
    return r.stdout + r.stderr

# ---------------- what we know about the program ----------------
def tsv(path):
    rows = open(path).read().split('\n')
    head = rows[0].split('\t')
    return [dict(zip(head, r.split('\t'))) for r in rows[1:] if r]
FUNCS = {int(r['entry'], 16): r for r in tsv(f'{ROOT}/re/ghidra/functions.tsv')}
BLOCKS = {}
for r in tsv(f'{ROOT}/re/ghidra/blocks.tsv'):
    BLOCKS.setdefault(int(r['func'], 16), []).append((int(r['start'], 16), int(r['end'], 16)))
STARTS = {lo for bl in BLOCKS.values() for lo, _ in bl}
GAME = {int(l, 16) for l in open(f'{HERE}/game_funcs.txt')}
GHIDRA = {}
for chunk in gzip.open(f'{ROOT}/re/ghidra/decomp.c.gz', 'rt').read().split('// ==== ')[1:]:
    GHIDRA[int(chunk[:8], 16)] = chunk.split('\n', 1)[1].strip()

def pe_imports(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]; opt = pe + 24
    base = struct.unpack_from('<I', d, opt + 28)[0]
    nsec, optsz = struct.unpack_from('<HH', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
    secs = [struct.unpack_from('<IIII', d, opt + optsz + 40 * i + 8) for i in range(nsec)]   # vsize, va, rawsize, rawptr
    def off(rva):
        for vs, va, rs, rp in secs:
            if va <= rva < va + max(vs, rs): return rp + rva - va
    imp_rva = struct.unpack_from('<I', d, opt + 104)[0]
    out, p = {}, off(imp_rva)
    while True:
        oft, _, _, name, ft = struct.unpack_from('<IIIII', d, p); p += 20
        if not name: break
        dll = d[off(name):d.index(b'\0', off(name))].decode()
        t, i = off(oft or ft), 0
        while True:
            e = struct.unpack_from('<I', d, t + 4 * i)[0]
            if not e: break
            sym = f'#{e & 0xffff}' if e & 0x80000000 else d[off(e) + 2:d.index(b'\0', off(e) + 2)].decode()
            out[base + ft + 4 * i] = f'{dll}!{sym}'; i += 1
    return out
IMPORTS = pe_imports(EXE)
def pe_image(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]; opt = pe + 24
    base, size = struct.unpack_from('<I', d, opt + 28)[0], struct.unpack_from('<I', d, opt + 56)[0]
    nsec, optsz = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
    img = bytearray(size)
    for i in range(nsec):
        vs, va, rs, rp = struct.unpack_from('<IIII', d, opt + optsz + 40 * i + 8)
        img[va:va + min(rs, size - va)] = d[rp:rp + min(rs, size - va)]
    return base, bytes(img)
IMG_BASE, IMG = pe_image(EXE)
def string_at(va):
    """the C string at va in the image, if it looks like text"""
    o = va - IMG_BASE
    if not 0 <= o < len(IMG) or va < 0x5d1000: return None
    end = IMG.find(b'\0', o, o + 200)
    if end - o < 3: return None
    s = IMG[o:end]
    return s.decode('latin-1') if all(32 <= c < 127 or c in (9, 10, 13) for c in s) else None

def disasm(lo, hi):
    out = subprocess.run(['objdump', '-d', '-M', 'intel', '--no-show-raw-insn', f'--start-address={lo:#x}', f'--stop-address={hi:#x}', EXE],
                         capture_output=True, text=True).stdout
    lines = []
    for l in out.split('\n'):
        m = re.match(r'\s+([0-9a-f]+):\s+(.*)', l)
        if not m: continue
        text = re.sub(r'\s+', ' ', m.group(2)).strip()
        for a in re.findall(r'ds:0x([0-9a-f]+)', text):
            if int(a, 16) in IMPORTS: text += f'  <IAT {IMPORTS[int(a, 16)]}>'
        text = re.sub(r' <[^>]*>$', '', text) if '<IAT' not in text else text
        for a in re.findall(r'\b0x([0-9a-f]{6,8})\b', text):
            st = string_at(int(a, 16))
            if st is not None: text += f'  ; "{st[:60]}"'; break
        lines.append((int(m.group(1), 16), text))
    return lines
def func_asm(f):
    ins = []
    for lo, hi in sorted(set(BLOCKS.get(f, []))): ins += disasm(lo, hi)
    return ins

REGS = {'ecx': r'\b(ecx|cx|cl|ch)\b', 'edx': r'\b(edx|dx|dl|dh)\b'}
def conv_hint(f):
    """calling convention from the code: who pops the stack, and whether ECX/EDX come in set"""
    ins = func_asm(f)
    rets = {int(m.group(1), 16) for _, t in ins for m in [re.match(r'ret +0x([0-9a-f]+)', t)] if m}
    written, inregs = set(), set()
    for _, t in ins:
        if re.match(r'(call|j\w+|ret)\b', t): break
        m = re.match(r'(?:rep\w* )?(\w+) *(.*)', t)
        op, ops = m.group(1), [o.strip() for o in m.group(2).split(',')] if m.group(2) else []
        for r, pat in REGS.items():
            if r in written: continue
            if op in ('mov', 'lea', 'movzx', 'movsx') and ops and ops[0] == r:
                if re.search(pat, ops[1]): inregs.add(r)
                written.add(r)
            elif op in ('xor', 'sub') and len(ops) == 2 and ops[0] == ops[1] == r: written.add(r)
            elif op == 'pop' and ops == [r]: written.add(r)
            elif op == 'push' and ops == [r]: pass   # MSVC reserves a stack slot this way
            elif any(re.search(pat, o) for o in ops) or (op.startswith(('movs', 'stos', 'lods', 'scas', 'cmps')) and 'rep' in t and r == 'ecx'):
                inregs.add(r)
    pops = max(rets) if rets else 0
    conv = 'FASTCALL' if {'ecx', 'edx'} <= inregs else 'THISCALL' if 'ecx' in inregs else 'STDCALL' if pops else 'CDECLCALL'
    return conv, pops

def hookable(f):
    """the hook writes a 5-byte jmp over the entry: nothing may start or jump inside those bytes"""
    if int(FUNCS[f]['size']) < 5: return False
    return not any(f + k in STARTS or f + k in FUNCS for k in range(1, 5))

def uses_x87_seh_mmx(ins):
    """x87/MMX, or fs: for anything but the exception frame at fs:0"""
    for _, t in ins:
        op = t.split(' ')[0]
        if op.startswith('f') and op not in ('fs',) or re.search(r'\bmm[0-7]\b', t): return True
        if 'fs:' in t and not re.search(r'fs:(?:0x0|0)\b', t): return True
    return False

def has_eh_frame(ins): return any(re.search(r'fs:(?:0x0|0)\b', t) for _, t in ins)

def done_set():
    s = set()
    for dp, _, fs in os.walk(f'{ROOT}/decomp'):
        for fn in fs:
            if fn.endswith('.c'): s |= {int(a, 16) for a in re.findall(r'^(?:GAME_(?:FN|DELETE|EMPTY_INIT|REF_\w+)|(?:POLY|BLIT|DRAW|TREE|WIPE)\w*)\(0x([0-9a-fA-F]+)', open(os.path.join(dp, fn)).read(), re.M)}
    return s
def decomp_names():
    """address -> (signature line, name) of every decompiled function"""
    out = {}
    for dp, _, fs in os.walk(f'{ROOT}/decomp'):
        for fn in fs:
            if fn.endswith('.c'):
                for m in re.finditer(r'^GAME_FN\(0x([0-9a-fA-F]+),\s*(\w+),\s*([^,]+),\s*(\w+),\s*(\([^)]*\))', open(os.path.join(dp, fn)).read(), re.M):
                    out[int(m.group(1), 16)] = (f'{m.group(2)} {m.group(3).strip()} {m.group(4)}{m.group(5)}', m.group(4))
    return out
def rejected_set():
    return {int(l.split()[0], 16) for l in open(REJECTED)} if os.path.exists(REJECTED) else set()

def covered():
    p = f'{CACHE}/cover.txt'
    if not os.path.exists(p) or time.time() - os.path.getmtime(p) > 3600:
        open(p, 'w').write(magic('cat build/dc/ref/cover.txt'))
    return {int(l.split()[0], 16) for l in open(p) if re.match(r'[0-9a-f]{8} ', l)}

# ---------------- drafting ----------------
SYSTEM = open(f'{HERE}/PROMPT.md').read()
def prompt_for(f, feedback=None, previous=None):
    r = FUNCS[f]; ins = func_asm(f)
    conv, pops = conv_hint(f)
    callees = sorted({int(m.group(1), 16) for _, t in ins for m in [re.match(r'call +(?:0x)?([0-9a-f]+)$', t)] if m})
    hints, known = [], decomp_names()
    for c in callees:
        if c in known:
            hints.append(f'  {c:#x}: already decompiled as `{known[c][1]}` ({known[c][0]})')
        elif c in FUNCS:
            cc, cp = conv_hint(c)
            hints.append(f'  {c:#x} {FUNCS[c]["name"]}: code looks like {cc}' + (f', pops {cp} bytes' if cp else '') + f'; Ghidra: {FUNCS[c]["signature"]}')
    p = [f'Function at {f:#x} ({r["size"]} bytes). From its code it looks {conv}' + (f', popping {pops} bytes of arguments.' if pops else '.'),
         '', 'Ghidra:', '```c', GHIDRA.get(f, '(none)'), '```', '', 'Disassembly (Intel syntax):', '```']
    p += [f'{a:x}: {t}' for a, t in ins] + ['```']
    if hints: p += ['', 'Functions it calls:'] + hints
    if has_eh_frame(ins): p += ['', 'It sets up an MSVC exception frame at fs:0. Leave the frame out (see the rules).']
    if feedback:
        p += ['', 'Your previous answer:', '```c', previous, '```', '', f'It failed: {feedback}', 'Fix it and answer again with the whole function.']
    return '\n'.join(p)

LLM = 'deepseek'
ASKS = {'ok': 0, 'down': 0, 'why': ''}
CLAUDE_MODEL = 'sonnet'
AGY_MODEL = 'gemini-4-hydrogen-medium'
def ask(prompt, effort='high'):
    """the model's reply, or None when the backend itself is failing"""
    for attempt in range(3):
        try:
            if LLM == 'claude':
                os.makedirs(f'{CACHE}/cl', exist_ok=True)
                r = subprocess.run(['claude', '-p', '--model', CLAUDE_MODEL, '--effort', effort, '--system-prompt', SYSTEM, '--tools', '',
                                    '--strict-mcp-config', '--no-session-persistence', '--setting-sources', '', '--output-format', 'json'],
                                   input=prompt, capture_output=True, text=True, timeout=900, cwd=f'{CACHE}/cl')
                try: d = json.loads(r.stdout)
                except ValueError: d = {'is_error': True, 'result': r.stdout[-300:] + r.stderr[-300:]}
                if not d.get('is_error') and d.get('result', '').strip(): ASKS['ok'] += 1; return d['result']
                ASKS['why'] = str(d.get('result', ''))[-300:]
                time.sleep(10 * (attempt + 1)); continue
            if LLM == 'agy':
                os.makedirs(f'{CACHE}/agy', exist_ok=True)
                r = subprocess.run(['agy', '-p', SYSTEM + '\n\n---\n\n' + prompt + "\n\nAnswer in this reply, don't use tools or files.",
                                    '--model', AGY_MODEL, '--mode', 'plan', '--print-timeout', '12m'],
                                   stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=900, cwd=f'{CACHE}/agy')
            else:
                # deepseek: the Modal endpoint (reasoning effort works there); deepseek-pro: Eclipse's v4-pro
                flags = ['--pro'] if LLM == 'deepseek-pro' else ['-e', 'high']
                r = subprocess.run(['use-deepseek', '--no-fallback', *flags, '-s', SYSTEM, '-'], input=prompt, capture_output=True, text=True, timeout=900)
            if r.returncode == 0 and r.stdout.strip(): ASKS['ok'] += 1; return r.stdout
            ASKS['why'] = (r.stderr or r.stdout).strip()[-300:]
        except subprocess.TimeoutExpired: ASKS['why'] = 'timed out'
        time.sleep(10 * (attempt + 1))
    ASKS['down'] += 1
    return None

def agy_quota():
    """(five hour %, weekly %, five hour reset as unix time) left on the Antigravity Gemini pool"""
    out = subprocess.run(['agy', '-p', '/usage'], stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=120).stdout
    q = {m.group(1): (int(m.group(2)), m.group(3)) for m in re.finditer(r'Gemini Models\s+(Weekly|Five Hour) Limit Remaining\s+(\d+)%\s+(\S+)', out)}
    if len(q) < 2: return 100, 100, 0
    import datetime
    reset = datetime.datetime.fromisoformat(q['Five Hour'][1].replace('Z', '+00:00')).timestamp()
    return q['Five Hour'][0], q['Weekly'][0], reset

def no_answer(f, reply, why, drafts=None):
    """a reply without code is the model's fault; no reply at all is the backend's, so try the function again later"""
    if drafts is not None: drafts.pop(f, None)
    if reply is not None: return reject(f, why)
    try: os.remove(f'{AUTO}/{f:08x}.c')
    except FileNotFoundError: pass

def extract(reply, f):
    if not reply: return None
    m = re.findall(r'```c\n(.*?)```', reply, re.S)
    code = m[-1] if m else reply
    code = '\n'.join(l for l in code.split('\n') if not re.match(r'\s*#include\s*"', l)).strip()
    if not re.search(rf'GAME_FN\(\s*0x0*{f:x}\s*,', code, re.I): return None
    return code

def write(f, code):
    open(f'{AUTO}/{f:08x}.c', 'w').write(f'#include "../decomp.h"\n\n{code}\n')

def syntax_check(addrs):
    files = ' '.join(f'decomp/auto/{a:08x}.c' for a in addrs)
    out = magic(f'for f in {files}; do e=$(gcc -m32 -O1 -c -o /dev/null -std=gnu11 -Wall -Wno-unused -Wno-parentheses -Werror=implicit-function-declaration '
                f'-Werror=int-conversion -Werror=incompatible-pointer-types -Werror=return-type -Werror=uninitialized -Werror=maybe-uninitialized $f 2>&1 | grep -E "error|warning" | head -4); '
                f'[ -n "$e" ] && echo "@@ $f" && echo "$e"; done; true', 600)
    errs, cur = {}, None
    for l in out.split('\n'):
        m = re.match(r'@@ decomp/auto/([0-9a-f]{8})\.c', l)
        if m: cur = int(m.group(1), 16); errs[cur] = ''
        elif cur is not None and l.strip(): errs[cur] += l.replace(f'decomp/auto/{cur:08x}.c:', 'line ') + '\n'
    return errs

def name_clash(addrs):
    """GAME_FN names must be unique across the decomp"""
    names = {}
    for dp, _, fs in os.walk(f'{ROOT}/decomp'):
        for fn in fs:
            if fn.endswith('.c'):
                for m in re.finditer(r'^GAME_FN\(0x([0-9a-fA-F]+),\s*\w+,\s*[^,]+,\s*(\w+)', open(os.path.join(dp, fn)).read(), re.M):
                    names.setdefault(m.group(2), []).append(int(m.group(1), 16))
    return {a for n, l in names.items() if len(l) > 1 for a in l if a in addrs}

def reject(f, why):
    with open(REJECTED, 'a') as o: o.write(f'{f:08x} {why[:200]}\n')
    try: os.remove(f'{AUTO}/{f:08x}.c')
    except FileNotFoundError: pass

def verify(addrs):
    for attempt in range(3):
        out = magic('make build/ygocore > build/dc/make.log 2>&1 || { echo BUILD_FAILED; grep -E "error|multiple definition" build/dc/make.log | head -30; exit 0; }; '
                    f'tools/decomp/verify.sh {" ".join(f"{a:08x}" for a in addrs)}', 7200)
        if 'BUILD_FAILED' not in out: break
        bad = {int(m, 16) for m in re.findall(r'decomp/auto/([0-9a-f]{8})\.c', out)} & set(addrs)
        log('build failed, dropping', ' '.join(f'{a:x}' for a in bad) or '(nothing to blame)', out[-600:] if not bad else '')
        if not bad: return {}, out
        for a in bad: reject(a, 'link/build error')
        addrs = [a for a in addrs if a not in bad]
    res = {}
    for l in out.split('\n'):
        m = re.match(r'(PASS|FAIL|NOCOV) ([0-9a-f]{8})(.*)', l)
        if m: res[int(m.group(2), 16)] = (m.group(1), m.group(3).strip())
    if not res: log('verify produced nothing:', out[-1500:])
    return res, out

def batch(cands, jobs):
    log(f'drafting {len(cands)}:', ' '.join(f'{c:x}' for c in cands))
    drafts = {}
    with cf.ThreadPoolExecutor(jobs) as ex:
        for f, reply in zip(cands, ex.map(lambda f: ask(prompt_for(f)), cands)):
            code = extract(reply, f)
            if code: drafts[f] = code; write(f, code)
            else: no_answer(f, reply, 'no usable answer')
    for attempt in range(2):
        errs = syntax_check(list(drafts))
        clash = name_clash(set(drafts))
        for f in clash: errs[f] = errs.get(f, '') + 'the function name is already used, pick another (end it with _ADDR)\n'
        if not errs: break
        log(f'{len(errs)} do not compile' + (', retrying' if attempt == 0 else ', dropping'))
        if attempt == 1:
            for f in errs: reject(f, 'compile: ' + errs[f].split('\n')[0]); drafts.pop(f, None)
            break
        with cf.ThreadPoolExecutor(jobs) as ex:
            for f, reply in zip(list(errs), ex.map(lambda f: ask(prompt_for(f, 'it does not compile:\n' + errs[f], drafts[f])), list(errs))):
                code = extract(reply, f)
                if code: drafts[f] = code; write(f, code)
                else: no_answer(f, reply, 'no usable answer on retry', drafts)
    if not drafts: return 0
    res, out = verify(list(drafts))
    if not res:
        for f in drafts: reject(f, 'build failed')
        return 0
    drafts = {f: c for f, c in drafts.items() if os.path.exists(f'{AUTO}/{f:08x}.c')}
    for f in drafts:
        if f not in res: res[f] = ('FAIL', 'no result from the replay')
    for f, (st, why) in res.items():
        if st == 'NOCOV': reject(f, 'not reached by the suite')
    failed = {f: why for f, (st, why) in res.items() if st == 'FAIL'}
    retry = list(failed)
    log(f'{sum(1 for st, _ in res.values() if st == "PASS")} pass, {len(failed)} fail, retrying them')
    if retry:
        with cf.ThreadPoolExecutor(jobs) as ex:
            for f, reply in zip(retry, ex.map(lambda f: ask(prompt_for(f, 'replaying the game with it gives different results than the original: ' + failed[f] +
                                                                         '. Check the calling convention, argument count, signedness, widths and every memory write against the disassembly.', drafts[f])), retry)):
                code = extract(reply, f)
                if code: drafts[f] = code; write(f, code)
                else: no_answer(f, reply, 'no usable answer on retry')
        again = [f for f in retry if os.path.exists(f'{AUTO}/{f:08x}.c')]
        errs = syntax_check(again)
        for f in errs: reject(f, 'compile on retry: ' + errs[f].split('\n')[0])
        again = [f for f in again if f not in errs]
        if again:
            res2, _ = verify(again)
            for f in again:
                st, why = res2.get(f, ('FAIL', 'no result'))
                if st == 'PASS': failed.pop(f)
                else: failed[f] = why
        for f in failed:
            if os.path.exists(f'{AUTO}/{f:08x}.c'): reject(f, failed[f])
    return sum(1 for f in drafts if os.path.exists(f'{AUTO}/{f:08x}.c'))

def stage(a):
    """draft every remaining function into a folder, for checking elsewhere (tools/orb/verify_drafts.sh)"""
    out = a.stage; os.makedirs(out, exist_ok=True)
    have = {int(x[:8], 16) for x in os.listdir(out) if x.endswith('.c')}
    skip = done_set() | rejected_set() | have
    todo = []
    for f in sorted(GAME & covered() - skip):
        if f not in FUNCS or FUNCS[f]['thunk'] != '0' or int(FUNCS[f]['size']) > a.max_size: continue
        if not hookable(f): reject(f, 'too small to hook'); continue
        if uses_x87_seh_mmx(func_asm(f)): continue
        todo.append(f)
    log(f'drafting {len(todo)} into {out} ({len(have)} there already)')
    def one(f):
        reply = ask(prompt_for(f), 'low' if int(FUNCS[f]['size']) <= 120 else 'medium')
        code = extract(reply, f)
        if code: open(f'{out}/{f:08x}.c', 'w').write(f'#include "../decomp.h"\n\n{code}\n')
        return f, reply is not None, code is not None
    n = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for fut in cf.as_completed([ex.submit(one, f) for f in todo]):
            f, answered, ok = fut.result(); n += 1
            if not ok: log(f'{f:x}:', 'no code in the answer' if answered else 'no answer: ' + ASKS['why'])
            if n % 50 == 0: log(f'{n}/{len(todo)} drafted')
            if ASKS['down'] >= 10 and ASKS['down'] > ASKS['ok'] / 4:
                log('the model backend is not answering, stopping:', ASKS['why']); os._exit(3)
    log('drafting done')

def restage(a):
    """second drafts for the ones an orb turned down: RESULTS lines "FAIL addr why" / "COMPILE addr error" from --stage drafts in DRAFTS"""
    out = a.stage; os.makedirs(out, exist_ok=True)
    todo = {}
    for l in open(a.retry):
        m = re.match(r'(FAIL|COMPILE|NOCOV) ([0-9a-f]{8}) ?(.*)', l.strip())
        if m and m.group(1) != 'NOCOV': todo[int(m.group(2), 16)] = (m.group(1), m.group(3))
    todo = {f: v for f, v in todo.items() if not os.path.exists(f'{out}/{f:08x}.c')}
    log(f'redrafting {len(todo)} into {out}')
    def one(f):
        kind, why = todo[f]
        prev = open(f'{a.drafts}/{f:08x}.c').read().replace('#include "../decomp.h"\n\n', '')
        fb = ('it does not compile:\n' + why if kind == 'COMPILE' else
              'replaying the game with it gives different results than the original: ' + why +
              '. Check the calling convention, argument count, signedness, widths and every memory write against the disassembly.' +
              (' "object at X of size N: +off" is a heap object of that size and the field offset in it that ends up different;'
               ' "game globals" are fixed addresses. Find which of your writes (or a callee you pass wrong arguments to) produces them.'
               if 'differ:' in why else ''))
        reply = ask(prompt_for(f, fb, prev), 'high')
        code = extract(reply, f)
        if code: open(f'{out}/{f:08x}.c', 'w').write(f'#include "../decomp.h"\n\n{code}\n')
        return f, code is not None
    n = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for fut in cf.as_completed([ex.submit(one, f) for f in todo]):
            n += 1
            if n % 50 == 0: log(f'{n}/{len(todo)} redrafted')
    log('redrafting done')

def gate():
    """the whole suite with every decompiled function in at once"""
    out = magic('make build/ygocore 2>&1 | grep -E "error" | head; nice -n 10 tools/decomp/gate.sh', 7200)
    bad = [l for l in out.split('\n') if l.startswith(('FAIL', 'ERROR'))]
    return not bad, bad

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--batch', type=int, default=24); ap.add_argument('--max-size', type=int, default=300)
    ap.add_argument('--rounds', type=int, default=1000); ap.add_argument('--jobs', type=int, default=8)
    ap.add_argument('--only'); ap.add_argument('--gate-every', type=int, default=4)
    ap.add_argument('--llm', choices=['deepseek', 'deepseek-pro', 'agy', 'claude'], default='deepseek'); ap.add_argument('--model', default='sonnet'); ap.add_argument('--agy-model', default='gemini-4-hydrogen-medium')
    ap.add_argument('--stage', help='only draft everything left into this folder')
    ap.add_argument('--retry', help='with --stage: orb results to redraft the failures of'); ap.add_argument('--drafts', default='build/dc/drafts')
    a = ap.parse_args()
    global LLM, CLAUDE_MODEL, AGY_MODEL; LLM = a.llm; CLAUDE_MODEL = a.model; AGY_MODEL = a.agy_model
    if a.stage: return restage(a) if a.retry else stage(a)
    cov = covered()
    total = 0
    for rnd in range(a.rounds):
        if os.path.exists(f'{CACHE}/STOP'): log('stop file found'); break
        if LLM == 'agy':
            five, week, reset = agy_quota()
            if week < 20: log(f'antigravity weekly quota down to {week}%, leaving the rest'); break
            if five < 15:
                log(f'antigravity five hour quota at {five}%, waiting for its reset'); time.sleep(max(60, reset - time.time() + 120)); continue
        skip = done_set() | rejected_set()
        if a.only: pool = [int(x, 16) for x in a.only.split(',') if int(x, 16) not in skip]
        else: pool = sorted((f for f in GAME & cov - skip if f in FUNCS and int(FUNCS[f]['size']) <= a.max_size and FUNCS[f]['thunk'] == '0'),
                            key=lambda f: int(FUNCS[f]['size']))
        cands = []
        for f in pool:
            if len(cands) == a.batch: break
            if not hookable(f): reject(f, 'too small to hook'); continue
            if uses_x87_seh_mmx(func_asm(f)): reject(f, 'uses x87/MMX or fs (skipped for now)'); continue
            cands.append(f)
        if not cands: log('nothing left'); break
        ASKS.update(ok=0, down=0)
        n = batch(cands, a.jobs); total += n
        log(f'round {rnd}: kept {n}, {total} this run')
        if ASKS['down'] > ASKS['ok']:
            log('the model backend is not answering, stopping:', ASKS['why'])
            if n:
                subprocess.run(['git', 'add', 'decomp/auto', 'tools/decomp/rejected.txt'], cwd=ROOT)
                subprocess.run(['git', 'commit', '-qm', 'more decomp'], cwd=ROOT)
            break
        if n:
            subprocess.run(['git', 'add', 'decomp/auto', 'tools/decomp/rejected.txt'], cwd=ROOT)
            subprocess.run(['git', 'commit', '-qm', 'more decomp'], cwd=ROOT)
        if (rnd + 1) % a.gate_every == 0 or a.only:
            ok, bad = gate()
            log('gate:', 'all pass' if ok else ' / '.join(bad))
            if not ok: log('gate failed, stopping so it can be looked at'); break

if __name__ == '__main__':
    main()
