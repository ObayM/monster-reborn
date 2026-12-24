#!/bin/bash
# check.sh CASE [HOOKS] [N]: replays one suite case and checks every C version it reaches (or HOOKS, as in YGO_HOOKS)
# against the original code at up to N calls each (see core/check.c). The report goes to build/dc/chk/CASE.log.
# BIN=build/ygocore.try (absolute) checks drafts too. CASE is a line of tests/suite.txt, or SUITE:CASE for another suite file.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd) GAME=${GAME:-/root/yugioh/lr2}
S=$ROOT/tests/suite.txt C=$1; [[ $C == *:* ]] && { S=${C%%:*}; C=${C#*:}; }
read -ra e < <(awk -v c="$C" '$1 == c {$1 = ""; print}' "$S")
D=$ROOT/build/dc/chk; mkdir -p $D; d=$(mktemp -d /dev/shm/chk.XXXX); trap "rm -rf $d" EXIT
"$ROOT/tools/mkgamedir.sh" $GAME $d/g "${e[@]:1}" >/dev/null
(cd $d/g && env YGO_DET=1 YGO_CHECK=${3:-12} YGO_HOOKS=${2:-all} YGO_CLEAN_STACK=$ROOT/build/dc/clean.txt YGO_SCRIPT=$ROOT/tests/scripts/${e[0]} "${e[@]:1}" \
    "$ROOT/tools/decomp/sandbox.sh" . timeout ${LIM:-3000} ${BIN:-$ROOT/build/ygocore} . > $D/$C.log 2>&1); rc=$?
echo "$C exit $rc: $(grep -c ^CHECKED $D/$C.log) functions, $(grep -h '^CHECK ' $D/$C.log | grep -v ' EAX ' | cut -d' ' -f2 | sort -u | wc -l) wrong, $(grep -h ' EAX ' $D/$C.log | cut -d' ' -f2 | sort -u | wc -l) differ in eax"
