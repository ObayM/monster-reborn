#!/bin/bash
# whichlan.sh PAIRDIR SIDE LINE [ADDR..]: whichfn.sh for langames.sh: which C function made SIDE (host or join) of the
# pair in PAIRDIR differ at LINE. Same BIN, JOBS, WILD and RANDOM_ANSWERS as for langames.sh.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd); D=$(realpath $1); S=$2 L=$3; k=$(basename $D); shift 3
export ROOT D S L k GAME=${GAME:-/root/yugioh/lr2} BIN=${BIN:-$ROOT/build/ygocore} W=$D/which_$(date +%H%M%S); mkdir -p $W
t=$(sed -n ${L}p $D/none_$S.trace | grep -oE 't=[0-9]+' | cut -c3-)
for x in host join; do { grep -v '^600000' $D/none_$x/script; echo "$((t + 200)) quit"; } > $W/$x.script; done
side() { # PART host|join SEED
    local d=$W/$1 v=(YGO_MONKEY=53000:$3); [ -n "${WILD:-}" ] && v=(YGO_WILD=53000:$3); [ -n "${RANDOM_ANSWERS:-}" ] && v+=(YGO_RIVAL_RANDOM=$3)
    "$ROOT/tools/mkgamedir.sh" $GAME $d/$2 DECKS=$3 > /dev/null
    (cd $d/$2; env YGO_HOOKS=skip:$(paste -sd, $W/$1.txt) YGO_LINK=$2:$d/s YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_SCRIPT=$W/$2.script YGO_STATE_TRACE=$d/$2.trace "${v[@]}" timeout 900 $BIN . > $d/$2.log 2>&1)
}
one() { mkdir -p $W/$1; side $1 host $((k * 2)) & side $1 join $((k * 2 + 1)) & wait; cmp -s <(head -$L $W/$1/$S.trace) <(head -$L $D/none_$S.trace) && echo $1; }
export -f one side
J=${JOBS:-8}; r=0
if [ $# -gt 0 ]; then printf '%s\n' "$@"; else grep -rhoE 'GAME_(FN|DELETE|EMPTY_INIT|REF_[A-Z_]+)\(0x[0-9a-f]+' $ROOT/decomp --include=*.c | cut -dx -f2; fi | sort -u > $W/list
while [ $(wc -l < $W/list) -gt 1 ]; do
    r=$((r + 1)); n=$(wc -l < $W/list); split -d -a 3 -n l/$((n < J ? n : J)) --additional-suffix=.txt $W/list $W/r${r}_
    good=$(ls $W/r${r}_*.txt | xargs -n1 basename | sed 's/.txt//' | xargs -P $J -I{} bash -c 'one {}'); echo "round $r, $n functions: agrees without" $good
    [ -z "$good" ] && { echo "no single part explains it"; exit 1; }
    cp $W/$(echo $good | cut -d' ' -f1).txt $W/list
done
echo "FUNCTION $(cat $W/list)"
