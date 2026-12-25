#!/bin/bash
# judge.sh EXE [-t SECS] [ADDR..]: runs C versions (default: all) against the original in a made-up world (see fw.c),
# without playing the game. A function in a shared file (gfx_*) is judged with the rest of its file.
# GOOD: every branch agreed both ways, PART: some branches were never reached, FEW: too few runs got to the end,
# BAD: they did something different. Details per file in build/fakeworld/res.
# DEPTH=1 also lists calls that start at another stack depth than in the original (only visible as junk in the heap).
# Some BADs are the tester's fault, false.txt says which and why. Judging everything lists only the others.
set -e
F=$(cd $(dirname $0); pwd); P=$(cd $F/../../..; pwd); W=$P/build/fakeworld; EXE=$(realpath "$1"); shift; T=5
[ "$1" = -t ] && { T=$2; shift 2; }
bash $F/mk.sh $W; cd $W; rm -rf o; mkdir -p o res; python3 $F/sigs.py $P > sigs.txt; tail -n +2 $P/re/ghidra/blocks.tsv > blocks.txt
if [ $# -gt 0 ]; then for a in "$@"; do grep -rlE "GAME_FN\(0x0*$(echo $a | sed s/^0*//)," $P/decomp --include=*.c || true; done | sort -u; else find $P/decomp -name '*.c'; fi > src.txt
xargs -P $(nproc) -I{} sh -c 'b=$(basename {} .c); sed -E "s,#include \"[^\"]*/([a-z_0-9]+)\\.h\",#include \"decomp/\1.h\"," {} | gcc -m32 -O1 -finline-functions -finline-small-functions -finline-limit=2000 -march=i386 -mno-sse -mno-mmx -mfpmath=387 -fno-pic -fno-pie -fwrapv -fno-strict-aliasing -fno-stack-protector -mincoming-stack-boundary=2 -w -Iinc -Iinc/decomp -idirafter /usr/include/x86_64-linux-gnu -I'$P'/decomp -xc - -c -o o/$b.o || echo "does not compile: $b"' < src.txt
export KNOWN=$F/known.txt NEEDS=$F/needs.txt EXE T
sed 's,.*/,,; s,\.c$,,' src.txt | xargs -P $(nproc) -I{} sh -c './fw -t $T "$EXE" blocks.txt sigs.txt o/{}.o > res/{}.txt 2>&1'
if [ $# -gt 0 ]; then sed 's,.*/,,; s,\.c$,,' src.txt | while read b; do cat res/$b.txt; done
else cat res/*.txt | grep -aoE '(GOOD|PART|FEW|BAD) ok' | sort | uniq -c; python3 $F/new.py $F/false.txt res/*.txt; fi
