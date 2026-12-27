# ZELAND

**A cozy little adventure on an island: smooth hills, a forest, and rocks to pick up.**

![Language: C](https://img.shields.io/badge/Language-C-555555?style=flat-square&logo=c&logoColor=white)
[![Engine: Zoxel](https://img.shields.io/badge/Engine-Zoxel-7B2CBF?style=flat-square)](https://github.com/deus0/zoxel)
[![ECS: Flecs](https://img.shields.io/badge/ECS-Flecs-168AAD?style=flat-square)](https://github.com/SanderMertens/flecs)
[![License: GPL](https://img.shields.io/badge/License-GPL-6A994E?style=flat-square)](license)
[![Build](https://img.shields.io/github/actions/workflow/status/deus0/zeland/build.yml?branch=master&style=flat-square&label=build&logo=github)](https://github.com/deus0/zeland/actions/workflows/build.yml)

[**Download**](#download) · [Play](#play) · [Build](#build-from-source) · [Layout](#layout)

![A bear by a rock on a green hill, firs and a mountain behind](img/island.png)

Zeland is young. There is an island to walk with a forest on it, and rocks to carry about. Climbing, gliding and things to collect are still to
come: [what it's to be](doc/design.md), [what's next](doc/todo.md).

## Download

The newest build of each platform is on the [releases](https://github.com/deus0/zeland/releases) page: Linux, Windows, Android and web.

## Play

| Key | Does |
| :--- | :--- |
| W, A, S, D | walk |
| Shift | run |
| Space | jump |
| Mouse | look around |
| Left click | pick up the rock ahead, or put it down |

## Build from Source

```bash
git clone https://github.com/deus0/zeland
cd zeland
make run
```

- Linux needs git, make, gcc, cmake and what `bash zox/bsh/deps.sh` lists (apt's names); on Windows use git bash
- The first run gets the engine, its [submodule](https://git-scm.com/docs/git-submodule), and what that builds with

| Command | Does |
| :--- | :--- |
| `make run` | builds it and starts it |
| `make dev` | builds it for debugging |
| `make test` | runs its tests |
| `make package` | makes a zip in `zox/zip/` |

## Layout

| Folder | Holds |
| :--- | :--- |
| `src/` | zeland: its land, trees and rocks, its tests, its icons |
| `doc/` | what it's to be, and what's next |
| `bsh/` | pictures of it: `bash bsh/looks.sh`, `bash bsh/trees.sh` |
| `zox/` | the engine, at the commit zeland was tested with |

Its code is small, a good one to start your own 3D game from: [how to make a game](https://github.com/deus0/zoxel/blob/master/doc/howto/game.md).

## License

Free and open source under the GPL, as the engine is ([license](license)).
