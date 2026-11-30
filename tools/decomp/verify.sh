#!/bin/bash
# verify.sh [-n N] ADDR...: checks decompiled functions one at a time against the reference runs from
# refs.sh. Each runs alone (YGO_HOOKS=only:ADDR) in the N cheapest suite cases that reach it (default 2)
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
    [ -z "$cases" ] && { echo "NOCOV $a"; return; }
    for c in $cases; do
        local d=$V/$a.$c rc; rm -rf $d; mkdir -p $d
        "$ROOT/tools/mkgamedir.sh" $GAME $d/g >/dev/null
        mapfile -t e < $REF/$c.env
        (cd $d/g && env YGO_DET=1 YGO_HOOKS=only:$a YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_STATE_TRACE=$d/t.trace "${e[@]:1}" \
            timeout 300 $ROOT/build/ygocore . > $d/log 2>&1); rc=$?
        if [ $rc != 0 ]; then echo "FAIL $a $c exit $rc: $(grep -v '^\[' $d/log | tail -2 | tr '\n' ' ' | cut -c1-240)"; rm -rf $d; return; fi
        if ! cmp -s $d/t.trace $REF/$c.trace; then
            echo "FAIL $a $c trace differs at present $(cmp $d/t.trace $REF/$c.trace 2>&1 | grep -o 'line [0-9]*' | cut -d' ' -f2) of $(wc -l < $REF/$c.trace)"
            rm -rf $d; return
        fi
        rm -rf $d; ok="$ok $c"
    done
    echo "PASS $a$ok"
}
export -f check
mkdir -p $V
printf '%s\n' "$@" | xargs -P ${JOBS:-3} -I{} bash -c 'check {}'
