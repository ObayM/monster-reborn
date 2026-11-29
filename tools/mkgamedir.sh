#!/bin/bash
# mkgamedir.sh SRC DST: scratch game folder for a test run. Big read-only data is symlinked,
# everything the game may write (save, deck, registry) is copied so runs never touch SRC.
set -e
SRC=$(realpath "$1"); DST=$2
rm -rf "$DST"; mkdir -p "$DST"
for f in "$SRC"/*; do
    case "$(basename "$f")" in
        _drive_c|deck.ydc|registry.txt|Region.dat) cp -r "$f" "$DST/" ;;
        *) ln -s "$f" "$DST/" ;;
    esac
done
