#!/bin/bash
# run_suite.sh [-j JOBS] [-m compare|interp|coverage] [-c ADDR_FILE] [-f FILTER] GAMEDIR SUITE OUTDIR
#   compare:  every case runs twice in deterministic mode, original code (YGO_HOOKS=none) and with all
#             decompiled functions installed; the per-present state traces must be byte-identical. Functions start with a
#             cleared stack in both (YGO_CLEAN_STACK), since the game copies stack bytes it never wrote.
#   interp:   both runs have all decompiled functions in, the second in the x86 interpreter (YGO_INTERP=1).
#   coverage: every case runs once with the original code, tracing the addresses in ADDR_FILE;
#             hits are merged into OUTDIR/coverage_hits.txt.
set -uo pipefail
JOBS=$(nproc); MODE=compare; COV=; FILTER=.
while getopts j:m:c:f: o; do case $o in j) JOBS=$OPTARG;; m) MODE=$OPTARG;; c) COV=$(realpath "$OPTARG");; f) FILTER=$OPTARG;; *) exit 2;; esac; done
shift $((OPTIND - 1))
[ $# -eq 3 ] || { sed -n '2,6p' "$0"; exit 2; }
export GAME=$(realpath "$1") SUITE=$(realpath "$2") OUT=$(realpath -m "$3") MODE COV
export ROOT=$(cd "$(dirname "$0")/../.." && pwd)
export CORE=$ROOT/build/ygocore
[ -x "$CORE" ] || { echo "build $CORE first (make build/ygocore)"; exit 2; }
mkdir -p "$OUT"
export CLEAN=
[ "$MODE" = compare ] && { CLEAN=$OUT/clean.txt; python3 "$ROOT/tools/decomp/cleanlist.py" "$(ls "$GAME"/Yugi*.exe | head -1)" > "$CLEAN" || exit 2; }

run_one() {   # dir tag hooks script [env...]
    local d=$1 tag=$2 hooks=$3 script=$4; shift 4
    "$ROOT/tools/mkgamedir.sh" "$GAME" "$d/g_$tag" "$@"
    (cd "$d/g_$tag" && env YGO_DET=1 YGO_CLEAN_STACK="$CLEAN" YGO_HOOKS="$hooks" YGO_SCRIPT="$ROOT/tests/scripts/$script" YGO_STATE_TRACE="$d/$tag.trace" "$@" \
        timeout 3600 "$CORE" . > "$d/$tag.log" 2>&1)
    echo $? > "$d/$tag.rc"
    rm -rf "$d/g_$tag"
}
run_case() {  # name script [env...]
    local name=$1 script=$2; shift 2
    local d=$OUT/$name; rm -rf "$d"; mkdir -p "$d"
    local t0=$SECONDS
    if [ "$MODE" = coverage ]; then
        run_one "$d" cov none "$script" YGO_COVERAGE="$COV" YGO_COVERAGE_OUT="$d/cov.txt" "$@"
        local rc=$(cat "$d/cov.rc")
        [ "$rc" = 0 ] && echo "OK    $name $(wc -l < "$d/cov.txt") addresses hit ($((SECONDS - t0))s)" || echo "ERROR $name exit $rc, see $d/cov.log"
        return
    fi
    if [ "$MODE" = interp ]; then run_one "$d" off all "$script" "$@" & run_one "$d" on all "$script" YGO_INTERP=1 "$@"; wait
    else run_one "$d" off none "$script" "$@" & run_one "$d" on all "$script" "$@"; wait; fi
    local rc_off=$(cat "$d/off.rc") rc_on=$(cat "$d/on.rc") n=$(wc -l < "$d/off.trace")
    if [ "$rc_off" != 0 ]; then echo "ERROR $name original code exited $rc_off, see $d/off.log"
    elif [ "$n" = 0 ]; then echo "ERROR $name no frames presented"
    elif cmp -s "$d/off.trace" "$d/on.trace" && [ "$rc_on" = 0 ]; then echo "PASS  $name $n presents ($((SECONDS - t0))s)"
    else
        local first=$(cmp "$d/off.trace" "$d/on.trace" 2>/dev/null | grep -o 'line [0-9]*' | cut -d' ' -f2)
        echo "FAIL  $name second run differs at present ${first:-end} (exit $rc_on), see $d"
    fi
}
export -f run_one run_case

grep -vE '^\s*(#|$)' "$SUITE" | grep -E -- "$FILTER" | xargs -r -P "$JOBS" -L 1 bash -c 'run_case "$@"' _ | tee "$OUT/summary.txt"
if [ "$MODE" = coverage ]; then cat "$OUT"/*/cov.txt 2>/dev/null | sort -u > "$OUT/coverage_hits.txt"; echo "merged: $(wc -l < "$OUT/coverage_hits.txt") distinct addresses hit"; fi
! grep -qE '^(FAIL|ERROR)' "$OUT/summary.txt"
