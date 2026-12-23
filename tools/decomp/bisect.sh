#!/bin/bash
# bisect.sh CASE ADDR...: finds which decompiled functions make CASE differ from its reference run
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd) GAME=${GAME:-/root/yugioh/lr2}
REF=$ROOT/build/dc/ref C=$1; shift
mkdir -p $ROOT/build/dc; d=$(mktemp -d $ROOT/build/dc/bisect.XXXX); trap "rm -rf $d" EXIT
mapfile -t e < $REF/$C.env
ok() {
    local s; s=$(IFS=,; echo "$*")
    "$ROOT/tools/mkgamedir.sh" $GAME $d/g "${e[@]:1}" >/dev/null   # fresh each run: the game writes its save and deck files here
    (cd $d/g && env YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_HOOKS=only:$s YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_STATE_TRACE=$d/t.trace "${e[@]:1}" \
        timeout 900 $ROOT/build/ygocore . > $d/log 2>&1) && cmp -s $d/t.trace $REF/$C.trace
}
# culprit N BASE... LIST...: BASE passes and BASE + LIST (the last N args) fails. Grows BASE by halves of LIST
# that keep it passing and returns the function that first breaks it, so interacting groups still give an answer.
culprit() {
    local n=$1; shift; local a=("$@"); local base=("${a[@]:0:$((${#a[@]} - n))}") l=("${a[@]: -n}") h
    while [ ${#l[@]} -gt 1 ]; do
        h=$((${#l[@]} / 2))
        if ok "${base[@]}" "${l[@]:0:h}"; then base+=("${l[@]:0:h}"); l=("${l[@]:h}"); else l=("${l[@]:0:h}"); fi
    done
    echo "${l[0]}"
}
# prints "BAD addr" for each function taken out until the rest passes
left=("$@")
while ! ok "${left[@]}"; do
    x=$(culprit ${#left[@]} "${left[@]}")
    echo "BAD $x"
    left=($(printf '%s\n' "${left[@]}" | grep -vx "$x"))
done
