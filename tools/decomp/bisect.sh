#!/bin/bash
# bisect.sh CASE ADDR...: finds which decompiled functions make CASE differ from its reference run
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd) GAME=${GAME:-/root/yugioh/lr2}
REF=$ROOT/build/dc/ref C=$1; shift
mkdir -p $ROOT/build/dc; d=$(mktemp -d $ROOT/build/dc/bisect.XXXX); trap "rm -rf $d" EXIT; "$ROOT/tools/mkgamedir.sh" $GAME $d/g >/dev/null
mapfile -t e < $REF/$C.env
ok() {
    local s; s=$(IFS=,; echo "$*")
    (cd $d/g && env YGO_DET=1 YGO_HOOKS=only:$s YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_STATE_TRACE=$d/t.trace "${e[@]:1}" \
        timeout 300 $ROOT/build/ygocore . > $d/log 2>&1) && cmp -s $d/t.trace $REF/$C.trace
}
# one() N BASE... LIST...: the one function in LIST (the last N args) that makes BASE + it fail
one() {
    local n=$1; shift; local a=("$@"); local base=("${a[@]:0:$((${#a[@]} - n))}") l=("${a[@]: -n}") h
    while [ ${#l[@]} -gt 1 ]; do
        h=$((${#l[@]} / 2))
        if ok "${base[@]}" "${l[@]:0:h}"; then l=("${l[@]:h}"); else l=("${l[@]:0:h}"); fi
    done
    echo "${l[0]}"
}
search() {
    ok "$@" && return
    [ $# = 1 ] && { echo "BAD $1"; return; }
    local h=$(($# / 2)) a=("$@") x y
    if ok "${a[@]:0:h}"; then
        if ok "${a[@]:h}"; then
            # each half is fine alone: find one function from each side that only fail together
            y=$(one $(($# - h)) "${a[@]:0:h}" "${a[@]:h}")
            x=$(one $h "$y" "${a[@]:0:h}")
            echo "PAIR $x $y"; return
        fi
        search "${a[@]:h}"
    else
        search "${a[@]:0:h}"; search "${a[@]:h}"
    fi
}
search "$@"
