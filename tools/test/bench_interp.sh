#!/bin/bash
# bench_interp.sh [SCRIPT]: wall time of a det run in the interpreter (default boot.script)
R=$(cd "$(dirname "$0")/../.." && pwd); S=${1:-boot.script}; d=$R/build/bench
rm -rf $d; "$R/tools/mkgamedir.sh" "${GAME:-/root/yugioh/lr2}" $d/g >/dev/null; cd $d/g
/usr/bin/time -f "$S interp: %e s" env YGO_DET=1 YGO_INTERP=1 YGO_SCRIPT=$R/tests/scripts/$S YGO_STATE_TRACE=$d/t.trace timeout 1800 $R/build/ygocore . > $d/log 2>&1
tail -1 $d/log
