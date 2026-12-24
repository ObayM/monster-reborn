# new.py FALSE.TXT RES/*.txt: the files with differences false.txt has no reason for
import os, re, sys
ok = {}
for l in open(sys.argv[1]):
    name, kind = l.split('#')[0].split(None, 1)
    ok[name.lstrip('0')] = kind.strip()
for f in sys.argv[2:]:
    t = open(f, errors='replace').read(); name = os.path.basename(f)[:-4]; k = ok.get(name.lstrip('0'))
    for l in re.findall(r'BAD ok[^|]*\|([^|]*)\|', t):
        kinds = set(re.findall(r'([A-Z][A-Z ]*[A-Z])~?@', l))
        if k != '*' and kinds - {k}: print(name, *sorted(kinds - {k}), sep='\t')
    n = set(re.findall(r'NEVER PAST (\w+)', t))
    if n and k != '*': print(name, 'NEVER PAST', *sorted(n), sep='\t')
