# sigs.py ROOT: calling convention, return and argument widths of every function in decomp/, for fw
import re,glob,sys
sys.path.insert(0,sys.argv[1]+'/tools/decomp'); from same import SHORT   # macros that stand for a whole function
R=sys.argv[1]+'/'; out={}
W=lambda t: 8 if '64' in t and '*' not in t or 'double' in t and '*' not in t else 4 if '*' in t or '32' in t else 2 if re.search(r'16|short',t) else 1 if re.search(r'8_t|\bchar\b|bool',t) else 4
for f in glob.glob(R+'decomp/**/*.c',recursive=True):
    t=open(f).read()
    t+=''.join(f'\nGAME_FN({a}, {SHORT[k][0]}, {SHORT[k][1]}, {n}, {SHORT[k][2]})' for k,a,n in re.findall(r'^(GAME_\w+)\((0x\w+), (\w+)',t,re.M) if k in SHORT)
    for m in re.finditer(r'GAME_FN\(\s*0x([0-9a-fA-F]+)\s*,\s*(\w+)\s*,\s*([^,]+?),\s*(\w+)\s*,\s*\(',t):
        i=m.end(); d=1; j=i
        while d and j<len(t): d+= {'(':1,')':-1}.get(t[j],0); j+=1
        a=t[i:j-1]; w=''
        if a.strip() not in('','void'):
            for q in a.split(','): k=W(q); w+='44' if k==8 else str(k)
        r=m[3].strip(); out[int(m[1],16)]=(dict(STDCALL=0,CDECLCALL=1,THISCALL=2,FASTCALL=3)[m[2]],0 if r=='void' else 9 if re.search('float|double',r) and '*' not in r else W(r),len(w),w or '-')
sys.stdout.write(''.join('%x %d %d %d %s\n'%(a,*x) for a,x in sorted(out.items())))
