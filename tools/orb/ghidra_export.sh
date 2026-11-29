#!/bin/bash
# Orb job: analyze the game exe with Ghidra headless and export tables into re/ghidra.
# Needs FILES_URL (game folder link, ending in /).
set -euo pipefail
: "${FILES_URL:?set FILES_URL}"
REPO=$(cd "$(dirname "$0")/../.." && pwd)
W=$(mktemp -d)
SUDO=$(command -v sudo || true)
$SUDO apt-get update -qq && $SUDO DEBIAN_FRONTEND=noninteractive apt-get install -y -qq unzip wget curl >/dev/null
# pinned to the version the original recon used; it needs JDK 21
wget -q -O "$W/jdk.tgz" https://api.adoptium.net/v3/binary/latest/21/ga/linux/x64/jdk/hotspot/normal/eclipse
mkdir -p "$W/jdk" && tar -xzf "$W/jdk.tgz" -C "$W/jdk" --strip-components=1
export JAVA_HOME="$W/jdk" PATH="$W/jdk/bin:$PATH"
wget -q -O "$W/ghidra.zip" https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.1.4_build/ghidra_12.1.4_PUBLIC_20260921.zip
unzip -q "$W/ghidra.zip" -d "$W"
G=$(echo "$W"/ghidra_*_PUBLIC)
sed -i 's/^MAXMEM=.*/MAXMEM=16G/' "$G/support/analyzeHeadless"
wget -q -O "$W/yugi_reborn.exe" "${FILES_URL}Yugi%20Reborn%20-%20Normal.exe"
mkdir -p "$REPO/re/ghidra" "$W/proj"
{ echo "ghidra: $(basename "$G")"; echo "exe sha256: $(sha256sum "$W/yugi_reborn.exe" | cut -d' ' -f1)"; } > "$REPO/re/ghidra/VERSION"
"$G/support/analyzeHeadless" "$W/proj" yugioh -import "$W/yugi_reborn.exe" -max-cpu "$(nproc)" \
    -scriptPath "$REPO/tools/ghidra" -postScript ExportInfo.java "$REPO/re/ghidra" 2>&1 | grep -E "EXPORT|ERROR|Exception" || true
test -s "$REPO/re/ghidra/functions.tsv"
gzip -9f "$REPO/re/ghidra/decomp.c"
wc -l "$REPO"/re/ghidra/*.tsv
