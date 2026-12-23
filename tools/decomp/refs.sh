#!/bin/bash
# refs.sh: run on the server once per build of the original game. Runs every suite case with the original
# code to get its reference trace, and once more with coverage tracing to see which game functions it
# reaches. Writes build/dc/ref/<case>.trace, build/dc/ref/<case>.env and build/dc/ref/cover.txt
# ("addr case" per line, cheapest case first) for verify.sh.
# ONLY="case case" records just those traces again.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd); GAME=${GAME:-/root/yugioh/lr2}; D=$ROOT/build/dc; REF=$D/ref
[ -n "${ONLY:-}" ] || rm -rf $REF; mkdir -p $REF
cp $ROOT/tools/decomp/game_funcs.txt $D/entries.txt
python3 $ROOT/tools/decomp/cleanlist.py "$(ls $GAME/Yugi*.exe | head -1)" > $D/clean.txt
[ -n "${ONLY:-}" ] || "$ROOT/tools/test/run_suite.sh" -j ${JOBS:-3} -m coverage -c $D/entries.txt $GAME "$ROOT/tests/suite.txt" $D/cov > $D/cov.log 2>&1 || true
run() {   # name script [env...]
    local name=$1 script=$2; shift 2
    local d=$REF/g_$name; "$ROOT/tools/mkgamedir.sh" $GAME $d "$@" >/dev/null
    local t0=$(date +%s.%N)
    (cd $d && env YGO_DET=1 YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_HOOKS=none YGO_SCRIPT=$ROOT/tests/scripts/$script YGO_STATE_TRACE=$REF/$name.trace "$@" timeout 900 $ROOT/build/ygocore . > $REF/$name.log 2>&1)
    [ -n "${ONLY:-}" ] || echo "$(echo "$(date +%s.%N) - $t0" | bc) $name" >> $REF/times.txt
    printf '%s\n' "$script" "$@" > $REF/$name.env
    rm -rf $d
}
export -f run; export ROOT GAME REF
grep -vE '^\s*(#|$)' "$ROOT/tests/suite.txt" | awk -v o=" ${ONLY:-} " 'o == "  " || index(o, " " $1 " ")' | xargs -P ${JOBS:-3} -L 1 bash -c 'run "$@"' _
[ -n "${ONLY:-}" ] && exit
sort -n $REF/times.txt | while read -r t name; do sed "s/\$/ $name/" $D/cov/$name/cov.txt; done > $REF/cover.txt
echo "refs: $(wc -l < $REF/times.txt) cases, $(cut -d' ' -f1 $REF/cover.txt | sort -u | wc -l) functions reached"; sort -n $REF/times.txt
