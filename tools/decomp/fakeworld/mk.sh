# mk.sh OUT: builds the tester (fw) in OUT from the interpreter's own code, and the changed headers the C versions are compiled with
F=$(cd $(dirname $0); pwd); P=$(cd $F/../../..; pwd); mkdir -p $1; cd $1; mkdir -p inc/core inc/decomp
python3 - "$P" <<'PY'
import re,sys
P=sys.argv[1]; h=open(P+'/core/x86.h').read()
h=re.sub(r'(?ms)^HOT uint8_t rd8.*?(?=^static inline uint32_t mask)','',h)
open('fx.h','w').write(h)
s=open(P+'/core/x86.c').read()
a=s.index('/* ---------------- x87'); b=s.index('HOT void step(struct cpu *c)')
body=s[a:b]
i=body.index('/* ---------------- host calls'); body=body[:i]+body[body.index('static void string_op'):]
body=re.sub(r'(?ms)^        if \(rep && d > 0\) \{\n.*?^        \}\n','',body,count=1)
body=re.sub(r'(?m)^        if \(rep && d > 0 && sz == [14]\) .*\n','',body)
f=s.index('uint32_t x86_frame_depth'); body+=s[f:s.index('\n}\n',f)+3]
body=re.sub(r'(?m)^    case 0x(f1|d6): .*\n','',body)
open('fx.c','w').write(body)
g=open(P+'/core/gcall.h').read()
g=g.replace('uint32_t guest_call(uint32_t fn, int conv, int n, const uint32_t *args);','uint32_t guest_call(uint32_t fn, int conv, int n, const uint32_t *args, const int *sizes);').replace('uint64_t guest_call64(uint32_t fn, int conv, int n, const uint32_t *args);','uint64_t guest_call64(uint32_t fn, int conv, int n, const uint32_t *args, const int *sizes);')
s2=['#define OSZ_(a) (int)__builtin_object_size((const void *)(uintptr_t)(a), 1)','#define MAPS_0(...)','#define MAPS_1(a) OSZ_(a),']+[f'#define MAPS_{k}(a, ...) OSZ_(a), MAPS_{k-1}(__VA_ARGS__)' for k in range(2,15)]+['#define MAPS__(n, ...) MAPS_##n(__VA_ARGS__)','#define MAPS_(n, ...) MAPS__(n, __VA_ARGS__)']
g=re.sub(r'(?m)^#define GCALL_\(.*$','\n'.join(s2).replace('\\','\\\\')+'\n#define GCALL_(call, conv, fn, ...) call(U32_(fn), conv, NARGS(__VA_ARGS__), (const uint32_t[]){ MAPU_(NARGS(__VA_ARGS__), ##__VA_ARGS__) 0 }, (const int[]){ MAPS_(NARGS(__VA_ARGS__), ##__VA_ARGS__) 0 })',g)
open('inc/core/gcall.h','w').write(g)
PY
rm -rf inc/decomp; cp -r $P/decomp inc/decomp; mkdir -p inc/gnu; : > inc/gnu/stubs-32.h   # for machines without 32-bit libc headers, nothing here gets linked
gcc -O2 -w -fno-strict-aliasing -I. -o fw $F/fw.c -lm
