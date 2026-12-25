#!/bin/bash
# Orb job: check staged decomp drafts against the original game. Each draft runs alone in the N cheapest suite
# cases that reach it (tools/decomp/verify.sh), after reference runs made on this machine (refs.sh).
#   FILES_URL  game folder link (ending in /), or GAME=<game folder> to use one already here
#   DRAFTS     folder of <addr>.c drafts (default build/dc/drafts)    SHARD  i/n to check every n-th draft from i
#   N          cases per draft (default 3)                            OUT    results file (default orb-results.txt)
# OUT gets "PASS addr cases", "FAIL addr why", "NOCOV addr" and "COMPILE addr error" lines.
set -uo pipefail
REPO=$(cd "$(dirname "$0")/../.." && pwd); cd "$REPO"
DRAFTS=${DRAFTS:-build/dc/drafts}; SHARD=${SHARD:-0/1}; OUT=${OUT:-$REPO/orb-results.txt}; N=${N:-3}
SUDO=$(command -v sudo || true)
if ! echo 'int main(){}' | gcc -m32 -x c - -o /dev/null 2>/dev/null || ! command -v bc >/dev/null; then
    $SUDO apt-get update -qq && $SUDO DEBIAN_FRONTEND=noninteractive apt-get install -y -qq gcc-multilib make wget python3 bc fonts-liberation >/dev/null
fi
if [ -z "${GAME:-}" ]; then
    : "${FILES_URL:?set FILES_URL or GAME}"
    GAME=$HOME/game; rm -rf "$GAME"; mkdir -p "$GAME"
    wget -q -r -np -nH --cut-dirs=1 -R 'index.html*' -e robots=off -P "$GAME" "$FILES_URL"
fi
test -f "$GAME/Mege.dat" || { echo "no game folder"; exit 1; }
export GAME JOBS=${JOBS:-$(nproc)}

# reference runs with the original code, before any draft is in the build
make -j"$JOBS" build/ygocore > build/make.log 2>&1 || { tail -20 build/make.log; exit 1; }
tools/decomp/refs.sh | tail -3

i=${SHARD%/*} n=${SHARD#*/}
mine=$(ls "$DRAFTS" | grep -E '^[0-9a-f]{8}\.c$' | sort | awk -v i="$i" -v n="$n" '(NR - 1) % n == i')
: > "$OUT"; mkdir -p decomp/auto
ok=()
for f in $mine; do
    a=${f%.c}; cp "$DRAFTS/$f" decomp/auto/
    e=$(gcc -m32 -O1 -c -o /dev/null -std=gnu11 -Wall -Wno-unused -Wno-parentheses -Werror=implicit-function-declaration \
        -Werror=int-conversion -Werror=incompatible-pointer-types -Werror=return-type -Werror=uninitialized -Werror=maybe-uninitialized decomp/auto/$f 2>&1 | grep -m1 error | cut -c1-200)
    if [ -n "$e" ]; then echo "COMPILE $a $e" >> "$OUT"; rm decomp/auto/$f; else ok+=("$a"); fi
done
# drafts that break the link (clashing names) go out one round at a time
for try in 1 2 3 4 5; do
    make -j"$JOBS" build/ygocore > build/make.log 2>&1 && break
    grep -E 'error|multiple definition|undefined reference' build/make.log > build/make.err
    bad=$(grep -oE 'decomp/auto/[0-9a-f]{8}\.c' build/make.err | sort -u | sed 's|decomp/auto/||; s|\.c||')
    [ -z "$bad" ] && { tail -20 build/make.log; exit 1; }
    for a in $bad; do echo "COMPILE $a $(grep -m1 "$a" build/make.err | cut -c1-200)" >> "$OUT"; rm -f decomp/auto/$a.c; ok=("${ok[@]/$a}"); done
done
ok=($(printf '%s\n' "${ok[@]}" | grep .))
echo "checking ${#ok[@]} drafts on $JOBS cores"
SPREAD=${SPREAD:-1} tools/decomp/verify.sh -n "$N" "${ok[@]}" >> "$OUT"
grep -c '^PASS' "$OUT" | sed 's/$/ pass/'; grep -cE '^(FAIL|NOCOV|COMPILE)' "$OUT" | sed 's/$/ not/'
