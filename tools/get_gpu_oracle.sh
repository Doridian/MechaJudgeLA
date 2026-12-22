#!/bin/sh
# Fetch Mednafen's GPU (src/psx/gpu*.cpp, gpu_common.inc of Mednafen 1.32.1,
# GPLv2+) for tools/src/gpu_oracle.c, which draws an emulator's recorded GPU
# input with it beside port/gpu's software renderer (what PCSX-ReARMed's GPU
# plugin and the port draw differently, docs/PORT.md).  Source only, compiled
# into that test tool alone, never part of the port, nothing committed.
# (FutureTankSR's tools/get_av_oracles.sh, its GPU part.)
#
# sha256-pinned.  Output: build/tools/gpu_oracle.src/.  Needs: curl, tar, xz.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
B=$ROOT/build/tools/gpu_oracle.src
mkdir -p "$B/mednafen"

MED=mednafen-1.32.1
MED_SHA256=de7eb94ab66212ae7758376524368a8ab208234b33796625ca630547dbc83832
MED_TXZ=$B/$MED.tar.xz
if [ ! -f "$MED_TXZ" ]; then
    curl -fsSL "https://mednafen.github.io/releases/files/$MED.tar.xz" -o "$MED_TXZ.part"
    mv "$MED_TXZ.part" "$MED_TXZ"
fi
echo "$MED_SHA256  $MED_TXZ" | sha256sum --check --quiet
tar xJf "$MED_TXZ" -C "$B/mednafen" --strip-components=1 mednafen/COPYING \
    mednafen/src/psx/gpu.cpp mednafen/src/psx/gpu.h mednafen/src/psx/gpu_common.inc mednafen/src/psx/FastFIFO.h \
    mednafen/src/psx/gpu_polygon.cpp mednafen/src/psx/gpu_line.cpp mednafen/src/psx/gpu_sprite.cpp

# The GPU's commands alone (tools/src/gpu_oracle_mednafen.cpp): gpu.cpp
# without its video output, timing and save states (the parts that need
# the rest of Mednafen), as gpu_core.cpp; gpu_*.cpp are compiled as they are.
G=$B/mednafen/src/psx/gpu.cpp
{
    echo '#include "psx.h"'
    echo '#include "gpu.h"'
    sed -n '/^namespace MDFN_IEN_PSX/,/^void GPU_Kill/p' "$G" | sed '$d'
    sed -n '/^static INLINE void InvalidateTexCache/,/^void GPU_ResetTS/p' "$G" | sed '$d'
    sed -n '/^\/\/ Special RAM write mode/,/^uint32 GPU_ReadDMA/p' "$G" | sed '$d'
    echo 'uint32 GPU_ReadDMA(void) { return ReadData(); }'
    echo 'void GPU_InvalidateCache(void) { InvalidateCache(); }'
    echo '}'
} > "$B/mednafen/src/psx/gpu_core.cpp"
grep -q 'static void ProcessFIFO' "$B/mednafen/src/psx/gpu_core.cpp"
touch "$B/mednafen/src/psx/gpu_core.cpp" # newer than this script: make fetches once
