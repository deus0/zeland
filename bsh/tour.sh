#!/usr/bin/env bash
# A clip of zeland's player walking, running, turning, jumping and up a hill, the same every time: how it moves, to look at
#   bash bsh/tour.sh [--seed <n>] [--out <folder>] [--nobuild]
#   - its keys are src/dbg/tour.txt, played by zox's play_clip (zox/doc/engine/tools.md): out/tour/tour.mp4, or .gif without ffmpeg
set -euo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
make -s -C "${here}" link
cd "${here}/zox"
bash bsh/tools/play_clip.sh "${here}/src/dbg/tour.txt" --game zeland --size 480x270 --out "${here}/out/tour" "$@"
