#!/bin/bash
# langames.sh FROM TO: duels over the LAN between two copies of the game with random players, once with the original code
# in both and once with the C in both. SAME if both players saw, heard and remembered the same things at the same time.
# Results are in all.txt in a new folder in build/dc/new. BIN and JOBS as in newgames.sh, WILD=1 for the wilder player,
# RANDOM_ANSWERS=1 lets both answer the duel's questions at random instead of clicking around until something happens,
# HANGUP=join:MS or host:MS quits one of the two games after around that long.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd); export HANGUP=${HANGUP:-} ROOT GAME=${GAME:-/root/yugioh/lr2} BIN=${BIN:-$ROOT/build/ygocore} N=$ROOT/build/dc/new/$(date +%m%d_%H%M%S)_lan; mkdir -p $N
side() { # K HOOKS host|join SEED
    local d=$N/$1 g=$N/$1/$2_$3 v=(YGO_MONKEY=53000:$4); [ -n "${WILD:-}" ] && v=(YGO_WILD=53000:$4); [ -n "${RANDOM_ANSWERS:-}" ] && v+=(YGO_RIVAL_RANDOM=$4)
    "$ROOT/tools/mkgamedir.sh" $GAME $g DECKS=$4 > /dev/null
    { grep -v quit $ROOT/tests/scripts/lan_$3.script; [ "${HANGUP%:*}" = $3 ] && echo "$((${HANGUP#*:} + $1 * 7919 % 20000)) quit"; echo "600000 quit"; } > $g/script
    (cd $g; [ $2 = none ] && export YGO_HOOKS=none; env YGO_LINK=$3:$d/$2.sock YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_SCRIPT=script YGO_STATE_TRACE=$d/$2_$3.trace "${v[@]}" timeout 1500 $BIN . > $d/$2_$3.log 2>&1; echo $? > $d/$2_$3.exit)
}
one() {
    local k=$1 d=$N/$1 h s r=SAME; mkdir -p $d
    for h in none all; do side $k $h host $((k * 2)) & side $k $h join $((k * 2 + 1)) & wait; done
    for s in host join; do cmp -s $d/none_$s.trace $d/all_$s.trace && cmp -s $d/none_$s.exit $d/all_$s.exit || r="DIFFERENT $s at $(cmp $d/none_$s.trace $d/all_$s.trace 2>&1 | grep -o 'line [0-9]*') $r"; done
    echo "$r $k frames $(wc -l < $d/none_host.trace) $(wc -l < $d/none_join.trace), exit $(cat $d/*.exit | tr '\n' ' ')" >> $N/all.txt
}
export -f one side
seq $1 $2 | xargs -P ${JOBS:-$(($(nproc) / 2))} -I{} bash -c 'one {}'
echo DONE >> $N/all.txt
