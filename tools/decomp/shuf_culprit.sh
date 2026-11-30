#!/bin/bash
# shuf_culprit.sh SEED...: culprit search on the quit case with all functions in a shuffled order, one search per seed
R=$(pwd); L=($(grep -ho "GAME_FN(0x[0-9a-f]*" decomp/*.c | sed "s/GAME_FN(0x/00/" | cut -c1-8; ls decomp/auto | cut -c1-8))
d=$(mktemp -d build/dc/t.XXXX); trap "rm -rf $d" EXIT; tools/mkgamedir.sh /root/yugioh/lr2 $d/g >/dev/null
ok() { local s=$(IFS=,; echo "$*"); (cd $d/g && env YGO_DET=1 YGO_HOOKS=only:$s YGO_SCRIPT=$R/tests/scripts/quit.script YGO_STATE_TRACE=../t.trace timeout 120 $R/build/ygocore . > ../log 2>&1) && cmp -s $d/t.trace build/dc/ref/quit.trace; }
for seed in "$@"; do
    l=($(printf '%s\n' "${L[@]}" | shuf --random-source=<(yes $seed))); base=()
    while [ ${#l[@]} -gt 1 ]; do h=$((${#l[@]} / 2)); if ok "${base[@]}" "${l[@]:0:h}"; then base+=("${l[@]:0:h}"); l=("${l[@]:h}"); else l=("${l[@]:0:h}"); fi; done
    echo "seed $seed: culprit ${l[0]} after a passing base of ${#base[@]}"
done
