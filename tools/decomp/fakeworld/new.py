# new.py FALSE.TXT RES/*.txt: the functions with differences false.txt has no reason for (it names an address or a whole file)
import os, re, sys
ok = {}
for l in open(sys.argv[1]):
    name, kind = l.split('#')[0].split(None, 1)
    ok[name.lstrip('0')] = kind.strip()
for f in sys.argv[2:]:
    file = os.path.basename(f)[:-4]
    if ok.get(file) == '*': continue
    for t in re.split(r'^(?=[0-9a-f]{8} )', open(f, errors='replace').read(), flags=re.M):
        name = t[:8].lstrip('0'); k = ok.get(name)
        if k == '*': continue
        for l in re.findall(r'BAD ok[^|]*\|([^|]*)\|', t):
            kinds = set(re.findall(r'([A-Z][A-Z ]*[A-Z])~?@', l))
            if kinds - {k}: print(name, file, *sorted(kinds - {k}), sep='\t')
        n = set(re.findall(r'NEVER PAST (\w+)', t))
        if n: print(name, file, 'NEVER PAST', *sorted(n), sep='\t')
