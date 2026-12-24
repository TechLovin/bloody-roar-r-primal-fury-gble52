# BLOODY ROAR(R): PRIMAL FURY (GBLE52) decompilation

A matching decompilation, in progress, of the GameCube version of Bloody Roar: Primal Fury (USA), built with
[decomp.wtf](https://decomp.wtf) on [dtk-template](https://github.com/encounter/dtk-template), the layout
GameCube and Wii decomps use. Every build rebuilds `main.dol` and checks it against your copy of the game, byte
for byte.

## Status

In progress: 3087 of 3936 functions and 45.8% of the code matched on 2026-12-24. Units that do not fully match yet
are linked from the original object, so the rebuilt `main.dol` is identical even though the source is incomplete.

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

## Layout

- `src/dolphin/`, `src/MSL/`, `src/Runtime*/`, `src/TRK_MINNOW_DOLPHIN/`: Dolphin SDK, C library, runtime and
  debugger stub, imported from the Gauntlet Dark Legacy decompilation
- `src/sysdolphin/baselib/`, `src/musyx/runtime/`: HAL's graphics library and the MusyX sound library, under their
  original file names
- `src/auto/`: units not yet split into original files; the name is the start address
- `include/`: shared headers
- `config/GBLE52/`: splits, symbols and build config for `dtk`

The planned source tree is in the handbook, section 4.
