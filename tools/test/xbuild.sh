#!/bin/bash
# xbuild.sh SCRIPT [ENV=..]: runs a det case on build/ygocore and on a differently compiled copy; traces
# must match, otherwise some host address or host state leaks into game memory
set -u
ROOT=$PWD; S=$1; shift
make -s build/ygocore && cp build/ygocore build/ygocore_a
make -s -B build/ygocore EXTRA="-O2 -falign-functions=128" 2>&1 | grep error; mv build/ygocore build/ygocore_b; mv build/ygocore_a build/ygocore
for v in ygocore ygocore_b; do
  d=build/xb/$v; rm -rf $d; tools/mkgamedir.sh "${GAME:-/root/yugioh/lr2}" $d/g
  (cd $d/g && env YGO_DET=1 YGO_SCRIPT=$ROOT/tests/scripts/$S YGO_STATE_TRACE=$ROOT/$d/t.trace "$@" timeout 900 $ROOT/build/$v . > $ROOT/$d/log 2>&1; echo "$v rc=$?") &
done; wait
wc -l build/xb/*/t.trace; cmp build/xb/ygocore/t.trace build/xb/ygocore_b/t.trace && echo SAME || { diff build/xb/ygocore/t.trace build/xb/ygocore_b/t.trace | head -4; }
