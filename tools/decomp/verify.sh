#!/bin/bash
# verify.sh [-n N] ADDR...: checks decompiled functions one at a time against the reference runs from
# refs.sh. Each runs alone (YGO_HOOKS=only:ADDR) in the N cheapest suite cases that reach it (default 2, or CASES)
# and its trace must match the original's. Prints "PASS addr cases", "FAIL addr case why" or "NOCOV addr".
set -uo pipefail
N=2; [ "${1:-}" = -n ] && { N=$2; shift 2; }
export N ROOT=$(cd "$(dirname "$0")/../.." && pwd) GAME=${GAME:-/root/yugioh/lr2}
export REF=$ROOT/build/dc/ref V=$ROOT/build/dc/v
check() {
    local a=$1 c cases ok=
    cases=$(awk -v a="$a" '$1 == a {print $2}' $REF/cover.txt)
    # SPREAD=1: the cheapest cases plus the most expensive one, which usually takes paths the cheap ones don't
    if [ "${SPREAD:-}" = 1 ] && [ $N -ge 2 ]; then cases=$( (echo "$cases" | head -$((N - 1)); echo "$cases" | tail -1) | awk '!s[$0]++')
    else cases=$(echo "$cases" | head -$N); fi
    [ -n "${CASES:-}" ] && cases=$(awk -v a="$a" '$1 == a {print $2}' $REF/cover.txt | grep -xE "${CASES// /|}")   # CASES="deckcon match": just those
    [ -z "$cases" ] && { echo "NOCOV $a"; return; }
    for c in $cases; do
        local d=$V/$a.$c rc; rm -rf $d; mkdir -p $d
        mapfile -t e < $REF/$c.env
        "$ROOT/tools/mkgamedir.sh" $GAME $d/g "${e[@]:1}" >/dev/null
        (cd $d/g && env YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_HOOKS=only:$a YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_STATE_TRACE=$d/t.trace "${e[@]:1}" \
            timeout 900 $ROOT/build/ygocore . > $d/log 2>&1); rc=$?
        if [ $rc != 0 ]; then echo "FAIL $a $c exit $rc: $(grep -v '^\[' $d/log | tail -2 | tr '\n' ' ' | cut -c1-240)"; rm -rf $d; return; fi
        if ! cmp -s $d/t.trace $REF/$c.trace; then
            local k=$(cmp $d/t.trace $REF/$c.trace 2>&1 | grep -o 'line [0-9]*' | cut -d' ' -f2) what
            what=$(diff <(sed -n "${k}p" $REF/$c.trace | tr ' ' '\n') <(sed -n "${k}p" $d/t.trace | tr ' ' '\n') | grep -o '^> [a-z]*' | cut -c3- | sort -u | tr '\n' ' ')
            echo "FAIL $a $c trace differs at present $k of $(wc -l < $REF/$c.trace) (${what% }): $(dumpdiff $a $c $k $d)"
            rm -rf $d; return
        fi
        rm -rf $d; ok="$ok $c"
    done
    echo "PASS $a$ok"
}
# dumps the heap and globals at present K with and without the function, and says which objects/fields differ
dumpdiff() {
    local a=$1 c=$2 k=$3 d=$4 r=$REF/dump/$2.$3 e
    mapfile -t e < $REF/$c.env
    run() { (cd $1 && env YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_HOOKS=$2 YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_HEAP_DUMP=$k YGO_DUMP_EXIT=1 YGO_STATE_TRACE=$1/dump.trace "${e[@]:1}" \
        timeout 900 $ROOT/build/ygocore . > /dev/null 2>&1); }
    if [ ! -f $r/heap_$k.bin ]; then
        local t=$r.$$; rm -rf $t; "$ROOT/tools/mkgamedir.sh" $GAME $t/g "${e[@]:1}" >/dev/null; run $t/g none
        mv $t/g/heap_$k.bin $t/g/data_${k}_*.bin $t/ 2>/dev/null; rm -rf $t/g
        mkdir -p $REF/dump; mv -T $t $r 2>/dev/null || rm -rf $t
    fi
    rm -rf $d/g; "$ROOT/tools/mkgamedir.sh" $GAME $d/g "${e[@]:1}" >/dev/null; run $d/g only:$a
    python3 $ROOT/tools/decomp/heapdiff.py $r $d/g $k | cut -c1-900
}
export -f check dumpdiff
mkdir -p $V
printf '%s\n' "$@" | xargs -P ${JOBS:-3} -I{} bash -c 'check {}'
