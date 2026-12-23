#!/bin/bash
# gate.sh: every suite case with all decompiled functions in, compared to the reference runs from refs.sh
# (half the work of run_suite.sh compare). Prints "PASS case" or "FAIL case why", longest cases first.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
export ROOT GAME=${GAME:-/root/yugioh/lr2} REF=$ROOT/build/dc/ref G=$ROOT/build/dc/gate2
one() {
    local c=$1 d=$G/$1 rc; rm -rf $d; mkdir -p $d
    mapfile -t e < $REF/$c.env
    "$ROOT/tools/mkgamedir.sh" $GAME $d/g "${e[@]:1}" >/dev/null
    (cd $d/g && env YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_STATE_TRACE=$d/t.trace "${e[@]:1}" timeout 900 $ROOT/build/ygocore . > $d/log 2>&1); rc=$?
    if [ $rc = 0 ] && cmp -s $d/t.trace $REF/$c.trace; then echo "PASS $c"; rm -rf $d
    else echo "FAIL $c exit $rc, differs at present $(cmp $d/t.trace $REF/$c.trace 2>&1 | grep -o 'line [0-9]*' | cut -d' ' -f2)"; rm -rf $d/g; fi
}
export -f one
# ONLY="case case" limits it
sort -rn $REF/times.txt | awk -v o=" ${ONLY:-} " 'o == "  " || index(o, " " $2 " ") {print $2}' | xargs -P ${JOBS:-3} -I{} bash -c 'one {}'
