#!/usr/bin/env bash
# Pictures of zeland from four places, with neither, one and both of Colour Grading and Pixelation (src/dbg/looks.c)
#   bash bsh/looks.sh [--seed <n>] [--out <folder>] [--nobuild]
#   - as it's played, over the island, by a rock, down at the ground: out/looks/<seed>_<view>_<look>.png, and each look's frame time
set -uo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
make -s -C "${here}" link
cd "${here}/zox"
source bsh/devops/pictures.sh
pictures_game=zeland
pictures_begin "${here}/out/looks" "$@"
pictures_run looks --zeland-looks "${shots}" --autostart --novsync --nohud --nouis --window 1920x1080
