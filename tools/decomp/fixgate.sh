#!/bin/bash
# fixgate.sh (on the laptop): runs the gate on the server until it passes. Each time a case fails, bisects it over
# every decompiled function, moves the culprits out of decomp/auto (kept in build/dc/pulled) and lists them
# in build/dc/retry/gate.res with the failing case, so they can be redrafted. Uses magic bg so a dropped
# connection doesn't leave a job running unseen.
set -uo pipefail
cd "$(dirname "$0")/../.."
mkdir -p build/dc/retry build/dc/drafts build/dc/pulled
BOX=/root/magicbox/.boxes/monster-reborn
job() {   # name cmd: run cmd on the server in tmux, output to build/dc/<name>.out, and wait for it
    local f=build/dc/job-$1-$$-$RANDOM.out
    magic kill "$1" >/dev/null 2>&1
    magic bg "$1" -- bash -c "$2 > $f 2>&1; echo JOB_DONE >> $f" >/dev/null
    until ssh -o BatchMode=yes root@62.238.122.54 "grep -q JOB_DONE $BOX/$f" 2>/dev/null; do sleep 20; done
    ssh -o BatchMode=yes root@62.238.122.54 "cat $BOX/$f" | grep -E '^(PASS|FAIL|BAD|PAIR) '
}
order="quit boot level lan replay options cardlist deckcon match duel_s1 duel_s2 duel_s3 duel_s4"
for round in 1 2 3 4 5 6 7 8; do
    out=$(job gate 'make build/ygocore 2>&1 | grep -E "error" | head -3; nice -n 10 tools/decomp/gate.sh')
    fails=$(echo "$out" | awk '/^FAIL/{print $2}')
    echo "$(date +%T) gate: $(echo "$out" | grep -c ^PASS) pass, failing: ${fails:-none}"
    [ -z "$fails" ] && exit 0
    c=$(for x in $order; do echo "$fails" | grep -qx $x && { echo $x; break; }; done)
    why=$(echo "$out" | awk -v c=$c '$1 == "FAIL" && $2 == c' | cut -d' ' -f3-)
    # hand-written ones first: the bisect trusts what comes first and blames what comes after
    all=$( (grep -ho 'GAME_FN(0x[0-9a-f]*' decomp/*.c | sed 's/GAME_FN(0x/00/' | cut -c1-8; ls decomp/auto | cut -c1-8) | tr '\n' ' ')
    bad=$(job bisect "nice -n 10 tools/decomp/bisect.sh $c $all")
    echo "$(date +%T) bisect $c: $(echo $bad)"
    culprits=$(echo "$bad" | awk '/^BAD/{print $2} /^PAIR/ && NF == 3 {print $2; print $3}')
    [ -z "$culprits" ] && { echo "no single culprit, stopping"; exit 1; }
    for a in $culprits; do
        [ -f decomp/auto/$a.c ] || { echo "$a is not in decomp/auto, stopping"; exit 1; }
        cp decomp/auto/$a.c build/dc/pulled/$a.c   # exactly what was in, for redrafting or putting back
        echo "FAIL $a $c trace $why (it passed the cheaper cases, so look at paths those don't take)" >> build/dc/retry/gate.res
        git rm -q --cached decomp/auto/$a.c 2>/dev/null; rm decomp/auto/$a.c
    done
done
exit 1
