#!/bin/bash
# newgames.sh FROM TO: games nobody recorded. Each number is a duel with random decks and random players, played
# once by the original code and once by the C, "SAME" if every frame's clock, picture, memory and sound agree.
# Every call makes its own folder in build/dc/new, the results are in all.txt there.
# newgames.sh again FOLDER: after a fix, plays its games that differed once more with the C only, results in again.txt.
# BIN is the build to test (default build/ygocore), YGO_CPUS=1 lets the game's own CPU play both sides, CHAOS=1 keeps the
# life points up and swaps cards in the hands for random others, EFFECTS=1 starts one card's effect after the other, EVENTS=1 one
# step of a duel after the other, WILD=ms brings the wilder random player (core/host.c). YGO_PROCESSOR works too.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd); export ROOT GAME=${GAME:-/root/yugioh/lr2} BIN=${BIN:-$ROOT/build/ygocore} N R=all.txt HOW="none all"
if [ $1 = again ]; then N=$(realpath $2); R=again.txt HOW=all; list=$(grep -h DIFF $N/all.txt | cut -d' ' -f2); : > $N/$R
else N=$ROOT/build/dc/new/$(date +%m%d_%H%M%S); mkdir -p $N; list=$(seq $1 $2); fi
one() {
    local k=$1 d=$N/$1 v h; mkdir -p $d; v=(YGO_MONKEY=60000:$((k + 10)) DECKS=$k); [ -n "${YGO_CPUS:-}" ] || v+=(YGO_RIVAL_RANDOM=$k); [ -n "${CHAOS:-}" ] && v+=(YGO_CHAOS=$k); [ -n "${EFFECTS:-}" ] && v+=(YGO_EFFECTS=$k); [ -n "${EVENTS:-}" ] && v+=(YGO_EVENTS=$k); [ -n "${WILD:-}" ] && v+=(YGO_MONKEY= YGO_WILD=$WILD:$((k + 10)))
    for h in $HOW; do
        "$ROOT/tools/mkgamedir.sh" $GAME $d/$h "${v[@]}" > /dev/null
        (cd $d/$h; [ $h = none ] && export YGO_HOOKS=none; env YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_SCRIPT=$ROOT/tests/scripts/${SCRIPT:-duel_long.script} YGO_STATE_TRACE=$d/$h.trace "${v[@]}" timeout 1500 $BIN . > $d/$h.log 2>&1; echo $? > $d/$h.exit)
    done
    if cmp -s $d/none.trace $d/all.trace && cmp -s $d/none.exit $d/all.exit; then echo "SAME $k $(wc -l < $d/all.trace) frames, exit $(cat $d/all.exit)"
    else echo "DIFFERENT $k at $(cmp $d/none.trace $d/all.trace 2>&1 | grep -o 'line [0-9]*') of $(wc -l < $d/none.trace), exit $(cat $d/none.exit) $(cat $d/all.exit)"; fi >> $N/$R
}
export -f one
xargs -P ${JOBS:-$(nproc)} -I{} bash -c 'one {}' <<< "$list"
echo DONE >> $N/$R
