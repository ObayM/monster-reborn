#!/bin/bash
# Orb job: build the core, fetch the game folder, run a test suite on every core.
#   FILES_URL  game folder link (ending in /)      MODE   compare (default), interp or coverage
#   SUITE      suite file (default tests/suite.txt) FILTER regex on case lines (default all)
# coverage mode writes re/coverage/{hits.txt,functions.tsv,summary.txt}.
set -euo pipefail
: "${FILES_URL:?set FILES_URL}"
REPO=$(cd "$(dirname "$0")/../.." && pwd); cd "$REPO"
MODE=${MODE:-compare}; SUITE=${SUITE:-tests/suite.txt}; FILTER=${FILTER:-.}
SUDO=$(command -v sudo || true)
$SUDO apt-get update -qq && $SUDO DEBIAN_FRONTEND=noninteractive apt-get install -y -qq gcc-multilib make wget python3 fonts-liberation >/dev/null
make build/ygocore >/dev/null
G=$HOME/game; rm -rf "$G"; mkdir -p "$G"
t0=$SECONDS
wget -q -r -np -nH --cut-dirs=1 -R 'index.html*' -e robots=off -P "$G" "$FILES_URL"
test -f "$G/Mege.dat"
echo "game folder: $(du -sh "$G" | cut -f1) in $((SECONDS - t0))s"
N=$(nproc); [ "$MODE" != coverage ] && N=$(( (N + 1) / 2 ))
if [ "$MODE" = coverage ]; then
    tools/test/run_suite.sh -j "$N" -m coverage -c re/ghidra/blocks.tsv -f "$FILTER" "$G" "$SUITE" "$HOME/out" | tail -n 25 || true
    mkdir -p re/coverage
    cp "$HOME/out/coverage_hits.txt" re/coverage/hits.txt
    python3 tools/test/coverage_report.py re/ghidra re/coverage/hits.txt re/coverage/functions.tsv | tee re/coverage/summary.txt
    grep -E '^(ERROR)' "$HOME/out/summary.txt" >> re/coverage/summary.txt || true
else
    tools/test/run_suite.sh -j "$N" -m "$MODE" -f "$FILTER" "$G" "$SUITE" "$HOME/out" | tail -n 40
fi
