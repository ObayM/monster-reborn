#!/bin/bash
# webreplay.sh [CASE..]: plays the recorded cases (default: all of tests/suite.txt) on the web build in node (make build/node/ygo.js)
# and compares clock, picture and sound of every frame with the original's traces from tools/decomp/refs.sh.
# The memory columns can't match, they hold host pointers. HOOKS=only:.. or skip:.. goes to YGO_HOOKS, GAME is the game folder.
ROOT=$(cd "$(dirname "$0")/../.." && pwd); GAME=${GAME:-/root/yugioh/lr2}; export ROOT GAME
one() {
    local ref=$ROOT/build/dc/ref/$1 d; d=$(mktemp -d); mapfile -t e < $ref.env
    "$ROOT/tools/mkgamedir.sh" "$GAME" $d/g "${e[@]:1}" > /dev/null; cd $d/g
    env YGO_DET=1 ${HOOKS:+YGO_HOOKS=$HOOKS} YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} YGO_STATE_TRACE=$d/trace "${e[@]:1}" timeout ${T:-1800} node $ROOT/build/node/ygo.js . > $d/log 2>&1
    local a=$(cut -d' ' -f1-3,5 $d/trace | md5sum) b=$(cut -d' ' -f1-3,5 $ref.trace | md5sum)
    if [ "$a" = "$b" ]; then echo "PASS $1 ($(wc -l < $d/trace) frames)"; rm -rf $d
    else echo "FAIL $1 at frame $(cmp <(cut -d' ' -f1-3,5 $d/trace) <(cut -d' ' -f1-3,5 $ref.trace) 2>&1 | grep -oE 'line [0-9]+' | cut -c6- || true) of $(wc -l < $ref.trace), see $d"; fi
}
export -f one
if [ $# -gt 0 ]; then printf '%s\n' "$@"; else grep -vE '^\s*(#|$)' $ROOT/tests/suite.txt | awk '{print $1}'; fi | xargs -P ${JOBS:-$(nproc)} -I{} bash -c 'one {}'
