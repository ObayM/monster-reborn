#!/bin/bash
# mkgamedir.sh SRC DST: scratch game folder for a test run. Big read-only data is symlinked,
# everything the game may write (save, deck, registry) is copied so runs never touch SRC.
set -e
SRC=$(realpath "$1"); DST=$2
rm -rf "$DST"; mkdir -p "$DST"
for f in "$SRC"/*; do
    case "$(basename "$f")" in
        _drive_c|deck.ydc|registry.txt|Region.dat) cp -r "$f" "$DST/" ;;
        *) if [ -d "$f" ]; then cp -rs "$f" "$DST/"; else ln -s "$f" "$DST/"; fi ;;   # real dirs: emscripten's node fs can't opendir a symlink
    esac
done
