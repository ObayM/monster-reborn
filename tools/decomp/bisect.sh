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
search() {
    ok "$@" && return
    [ $# = 1 ] && { echo "BAD $1"; return; }
    local h=$(($# / 2)) a=("$@")
    if ok "${a[@]:0:h}"; then
        ok "${a[@]:h}" && { echo "PAIR $*"; return; }
        search "${a[@]:h}"
    else
        search "${a[@]:0:h}"; search "${a[@]:h}"
    fi
}
search "$@"
