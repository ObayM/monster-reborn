#!/bin/bash
# deploy.sh BUILD_DIR: run on the server. Puts the web build in /srv/duel and the game data (hardlinked,
# no extra disk) in /srv/duel/game, with the file list the page needs and the boot prefetch list.
set -e
B=$(realpath "$1"); GAME=/root/yugioh/lr2; OUT=/srv/duel; ROOT=$(realpath "$(dirname "$0")/../.."); CORE=$ROOT/build/ygocore
mkdir -p $OUT/game
cd $GAME
for f in Mege.dat Mege Audio Region.dat "Yugi Reborn - Normal.exe" "Here are some Decks"; do [ -e "$OUT/game/$f" ] || cp -al "$f" $OUT/game/; done
mkdir -p "$OUT/game/All Cards - UNLOCKER"
[ -e "$OUT/game/All Cards - UNLOCKER/system.dat" ] || cp -l "All Cards - UNLOCKER/system.dat" "$OUT/game/All Cards - UNLOCKER/"
find $OUT -type d -exec chmod 755 {} +
cd $OUT/game && find . -type f ! -name files.txt ! -name boot.txt ! -name Thumbs.db -printf "%s\t%P\n" | sort -t "	" -k2 > files.txt
# files the game opens while booting, in order (from a scripted native run)
if [ -x "$CORE" ]; then
    T=$(mktemp -d); "$ROOT/tools/mkgamedir.sh" $GAME $T/g >/dev/null
    (cd $T/g && YGO_DET=1 YGO_SCRIPT=$ROOT/tests/scripts/boot.script timeout 120 strace -f -e trace=openat -o $T/s $CORE . >/dev/null 2>&1 || true)
    grep -o 'openat(AT_FDCWD, "[^"]*' $T/s | sed "s|.*\"$T/g/||" | grep -E '^(Mege|Audio)/' | awk '!seen[$0]++' | awk -F'\t' 'NR==FNR{f[$2]=1;next} f[$0]' $OUT/game/files.txt - > $OUT/game/boot.txt
    rm -rf $T
fi
cp "$B"/index.html "$B"/main.js "$B"/game-worker.js "$B"/savedb.js "$B"/audio.js "$B"/ygo.js "$B"/ygo.wasm $OUT/
chmod 644 $OUT/*.* $OUT/game/files.txt $OUT/game/boot.txt
echo "deployed: $(wc -l < $OUT/game/files.txt) files, $(wc -l < $OUT/game/boot.txt 2>/dev/null) in the boot list"
