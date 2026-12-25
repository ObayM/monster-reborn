#!/bin/bash
# whichfn.sh GAMEDIR LINE [ADDR..]: after newgames.sh said DIFFERENT, which C function did it. GAMEDIR is the game's
# folder, LINE the differing line. Plays it again and again with a part of the functions (default all) switched back
# to the original, the part that makes it agree up to LINE gets split further. BIN is the build to test.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd); D=$(realpath $1); L=$2; k=$(basename $D); shift 2
export ROOT D L k GAME=${GAME:-/root/yugioh/lr2} BIN=${BIN:-$ROOT/build/ygocore} W=$D/which_$(date +%H%M%S); mkdir -p $W
t=$(sed -n ${L}p $D/none.trace | grep -oE 't=[0-9]+' | cut -c3-)
{ grep -v quit $ROOT/tests/scripts/${SCRIPT:-duel_long.script}; echo "$((t + 200)) quit"; } > $W/script
one() {
    local d=$W/$1 v; v=(YGO_MONKEY=60000:$((k + 10)) DECKS=$k); [ -n "${YGO_CPUS:-}" ] || v+=(YGO_RIVAL_RANDOM=$k); [ -n "${CHAOS:-}" ] && v+=(YGO_CHAOS=$k); [ -n "${EFFECTS:-}" ] && v+=(YGO_EFFECTS=$k); [ -n "${EVENTS:-}" ] && v+=(YGO_EVENTS=$k); [ -n "${WILD:-}" ] && v+=(YGO_MONKEY= YGO_WILD=$WILD:$((k + 10)))
    "$ROOT/tools/mkgamedir.sh" $GAME $d/g "${v[@]}" > /dev/null
    (cd $d/g; env YGO_HOOKS=skip:$(paste -sd, $W/$1.txt) YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_SCRIPT=$W/script YGO_STATE_TRACE=$d/t.trace "${v[@]}" timeout 900 $BIN . > $d/log 2>&1)
    cmp -s <(head -$L $d/t.trace) <(head -$L $D/none.trace) && echo $1
}
export -f one
J=${JOBS:-16}; r=0
if [ $# -gt 0 ]; then printf '%s\n' "$@"; else grep -rhoE 'GAME_(FN|DELETE|EMPTY_INIT|REF_[A-Z_]+)\(0x[0-9a-f]+' $ROOT/decomp --include=*.c | cut -dx -f2; fi | sort -u > $W/list
while [ $(wc -l < $W/list) -gt 1 ]; do
    r=$((r + 1)); n=$(wc -l < $W/list); split -d -a 3 -n l/$((n < J ? n : J)) --additional-suffix=.txt $W/list $W/r${r}_
    good=$(ls $W/r${r}_*.txt | xargs -n1 basename | sed 's/.txt//' | xargs -P $J -I{} bash -c 'one {}'); echo "round $r, $n functions: agrees without" $good
    [ -z "$good" ] && { echo "no single part explains it"; exit 1; }
    cp $W/$(echo $good | cut -d' ' -f1).txt $W/list
done
echo "FUNCTION $(cat $W/list)"
