#!/usr/bin/env bash
# Pictures of who lives on its islands (src/dbg/life.c)
#   bash bsh/life.sh [--seed <n>] [--out <folder>] [--nobuild]
#   - the folk, chickens, a headbutt at a tree, one talking: out/life/<seed>_<picture>.png
set -uo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
make -s -C "${here}" link
cd "${here}/zox"
source bsh/devops/pictures.sh
pictures_game=zeland
pictures_begin "${here}/out/life" "$@"
pictures_run life --zeland-life "${shots}" --autostart --novsync --nohud --window 1920x1080
