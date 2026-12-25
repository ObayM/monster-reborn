#!/bin/bash
# judge.sh EXE [-t SECS] [ADDR..]: runs C versions (default: all) against the original in a made-up world (see fw.c),
# without playing the game. Functions made by a macro (engine/soft_*) are judged with the rest of their file.
# GOOD: every branch agreed both ways, PART: some branches were never reached, FEW: too few runs got to the end,
# BAD: they did something different. Details per file in build/fakeworld/res.
# DEPTH=1 also lists calls that start at another stack depth than in the original (only visible as junk in the heap).
# Some BADs are the tester's fault, false.txt says which and why. Judging everything lists only the others.
set -e
F=$(cd $(dirname $0); pwd); P=$(cd $F/../../..; pwd); W=$P/build/fakeworld; EXE=$(realpath "$1"); shift; T=5
[ "$1" = -t ] && { T=$2; shift 2; }
bash $F/mk.sh $W; cd $W; rm -rf o; mkdir -p o res; python3 $F/sigs.py $P > sigs.txt; tail -n +2 $P/re/ghidra/blocks.tsv > blocks.txt
# the object of decomp/duel/chain.c is o/duel.chain.o
unset ONLY; if [ $# -gt 0 ]; then
    for a in "$@"; do a=$(echo ${a#0x} | sed 's/^0*//'); printf ' %s ' $a; grep -rlE "^GAME_\w+\(0x0*$a," $P/decomp --include=*.c >> src.new || true; done > only.txt
    sort -u src.new > src.txt; rm -f src.new; export ONLY=only.txt
else find $P/decomp -name '*.c' > src.txt; fi
export P; xargs -P $(nproc) -I{} sh -c 'b=$(echo ${1#$P/decomp/} | sed "s,/,.,g; s,\.c$,,"); mkdir -p o; gcc -m32 -O1 -finline-functions -finline-small-functions -finline-limit=2000 -march=i386 -mno-sse -mno-mmx -mfpmath=387 -fno-pic -fno-pie -fwrapv -fno-strict-aliasing -fno-stack-protector -mincoming-stack-boundary=2 -w -Iinc -idirafter /usr/include/x86_64-linux-gnu "inc/decomp/${1#$P/decomp/}" -c -o "o/$b.o" || echo "does not compile: $b"' _ {} < src.txt
export KNOWN=$F/known.txt NEEDS=$F/needs.txt EXE T
names() { sed "s,^$P/decomp/,,; s,/,.,g; s,\.c$,," src.txt; }
names | xargs -P $(nproc) -I{} sh -c './fw -t $T "$EXE" blocks.txt sigs.txt o/{}.o > res/{}.txt 2>&1'
if [ $# -gt 0 ]; then names | while read b; do cat res/$b.txt; done
else cat res/*.txt | grep -aoE '(GOOD|PART|FEW|BAD) ok' | sort | uniq -c; python3 $F/new.py $F/false.txt res/*.txt; fi
