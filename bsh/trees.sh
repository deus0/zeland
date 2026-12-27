#!/usr/bin/env bash
# Pictures of its low poly trees (src/dbg/trees.c)
#   bash bsh/trees.sh [--seed <n>] [--out <folder>] [--nobuild]
#   - each kind small to tall, all of them, the forest and the island: out/trees/<seed>_<picture>.png
set -uo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
make -s -C "${here}" link
cd "${here}/zox"
source bsh/devops/pictures.sh
pictures_game=zeland
pictures_begin "${here}/out/trees" "$@"
pictures_run trees --zeland-trees "${shots}" --autostart --novsync --nohud --nouis --window 1920x1080
