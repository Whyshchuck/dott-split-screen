#!/bin/bash
# Builds the patched ScummVM and the starter, and puts the package together
# in out/dott-split-screen. Run from an MSYS2 MinGW 64-bit shell, with the
# dott-coop branch of the patched ScummVM cloned into ./scummvm.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="$HERE/out/dott-split-screen"

mkdir -p "$HERE/scummvm/build"
cd "$HERE/scummvm/build"
[ -f config.mk ] || ../configure --disable-all-engines --enable-engine=scumm --enable-release
make -j"$(nproc)"

rm -rf "$OUT"
mkdir -p "$OUT/program" "$OUT/game"
gcc -O2 -municode -mwindows "$HERE/starter/starter.c" -o "$OUT/Day of the Tentacle - 2 players.exe"
cp scummvm.exe "$OUT/program/"
strip "$OUT/program/scummvm.exe"
for dll in $(ldd scummvm.exe | grep -i mingw64 | awk '{print $3}'); do cp "$dll" "$OUT/program/"; done
cp ../COPYING "$OUT/program/COPYING.txt"
cp "$HERE/package/README.txt" "$OUT/README.txt"
cat > "$OUT/game/PUT YOUR GAME HERE.txt" <<'TXT'
Copy your own copy of Day of the Tentacle into this folder:

  TENTACLE.000
  TENTACLE.001
  MONSTER.SOU     (the voices; on some editions MONSTER.SOF, .SO3 or .SOG)

Copying the game's whole folder here works too.
TXT
echo "done: $OUT"
