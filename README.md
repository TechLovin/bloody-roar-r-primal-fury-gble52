# BLOODY ROAR(R): PRIMAL FURY (GBLE52) decompilation

[![Progress](https://bytematch.dev/TechLovin/bloody-roar-r-primal-fury-gble52.svg)](https://bytematch.dev/TechLovin/bloody-roar-r-primal-fury-gble52)

A complete matching decompilation of the GameCube version of Bloody Roar: Primal Fury (USA), built with
[decomp.wtf](https://decomp.wtf) on [dtk-template](https://github.com/encounter/dtk-template), the layout
GameCube and Wii decomps use. Every build rebuilds `main.dol` and checks it against your copy of the game, byte
for byte.

## Status

Complete since 2026-12-25: all 3935 functions match, and all 316 units are linked from source with their data, so nothing
in the rebuilt `main.dol` comes from an original object. Two unused test models and the sound chip's program are game
content and not in this repository; the build takes them from your copy of the game. What is left is cleaning up: names
that are guesses are marked `GUESS`.

## Working on it

- [`docs/HANDBOOK.md`](docs/HANDBOOK.md): how to make changes safely, what the binary is made of, and the plan.
- [`AGENTS.md`](AGENTS.md): the same for AI coding agents, as rules, tasks and commands.
- [`docs/musyx.md`](docs/musyx.md): the sound library, its version and where its source comes from.
- [`docs/library_functions.tsv`](docs/library_functions.tsv): functions identified as Dolphin SDK, C library,
  MetroTRK, MusyX or HAL sysdolphin code.

## Building

1. Put your own copy of the game in `orig/GBLE52/` (never commit it).
2. `python configure.py` (downloads the tools it needs), then `ninja`.
3. The build ends with `build/GBLE52/main.dol: OK` when the result matches `config/GBLE52/build.sha1`.
4. `objdiff` (it reads `objdiff.json`) shows each function's progress.

## Progress

The badge above is from [ByteMatch](https://bytematch.dev/TechLovin/bloody-roar-r-primal-fury-gble52), which reads
objdiff's `report.json`. CI cannot build it without the original `main.dol`, so the maintainer's `pre-push` hook
(`tools/hooks/pre-push`, on with `git config core.hooksPath tools/hooks`) runs `tools/upload_report.py` after each push
to `main`. It builds the pushed commit in a temporary checkout and sends only the report; `--dry-run` builds without
sending.

## Layout

- `src/dolphin/`, `src/MSL/`, `src/Runtime*/`, `src/TRK_MINNOW_DOLPHIN/`: Dolphin SDK, C library, runtime and
  debugger stub, imported from the Gauntlet Dark Legacy decompilation
- `src/sysdolphin/baselib/`, `src/musyx/runtime/`: HAL's graphics library and the MusyX sound library, under their
  original file names
- `src/game/`: the game. Eight files have their original names; the others are named after their content, because the
  original names are not known (`docs/game_files.tsv` says which)
- `src/hvqm4/`: Hudson's video decoder
- `include/`: shared headers
- `config/GBLE52/`: splits, symbols and build config for `dtk`

The planned source tree is in the handbook, section 4.
