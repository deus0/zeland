#!/usr/bin/env bash
# A clip of zeland's player walking, running, turning, jumping and up a hill, the same every time: how it moves, to look at
#   bash bsh/tour.sh [body] [--seed <n>] [--out <folder>] [--nobuild]
#   - body: src/dbg/body.txt instead, from close by, how its body moves
#   - its keys are src/dbg/tour.txt, played by zox's play_clip (zox/doc/engine/tools.md): out/tour/tour.mp4, or .gif without ffmpeg
set -euo pipefail
moves=tour size=480x270
[[ "${1:-}" == body ]] && { moves=body size=800x450; shift; }
here="$(cd "$(dirname "$0")/.." && pwd)"
make -s -C "${here}" link
cd "${here}/zox"
bash bsh/tools/play_clip.sh "${here}/src/dbg/${moves}.txt" --game zeland --size "${size}" --out "${here}/out/tour" "$@"
