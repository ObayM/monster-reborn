#!/bin/bash
# mkgamedir.sh SRC DST [VAR=VALUE...]: scratch game folder for a test run. Big read-only data is symlinked,
# everything the game may write (save, deck, registry) is copied so runs never touch SRC.
# DECKS=<seed> among the variables gives both sides random decks.
set -e
SRC=$(realpath "$1"); DST=$2; shift 2
rm -rf "$DST"; mkdir -p "$DST"
for f in "$SRC"/*; do
    case "$(basename "$f")" in
        _drive_c|deck.ydc|registry.txt|Region.dat) cp -r "$f" "$DST/" ;;
        *) if [ -d "$f" ]; then cp -rs "$f" "$DST/"; else ln -s "$f" "$DST/"; fi ;;   # real dirs: emscripten's node fs can't opendir a symlink
    esac
done
for v in "$@"; do [[ $v == DECKS=* ]] && python3 "$(dirname "$0")/decomp/rdeck.py" "$DST" "${v#DECKS=}"; done
exit 0
