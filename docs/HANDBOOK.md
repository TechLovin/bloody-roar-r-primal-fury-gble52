# Bloody Roar: Primal Fury (GameCube) Decompilation: Project Handbook

This handbook is for people working on the project: how to make changes safely, what the game's binary is made
of, and what to do next. [`AGENTS.md`](../AGENTS.md) has the same plan for AI coding agents, as rules and
checklists.

Much of it comes from the finished Gauntlet Dark Legacy decompilation, a sibling checkout at
`../gauntlet-dark-legacy-gune5d`. That project reached 100% first and then spent a long time undoing the
shortcuts it had taken to get there. This one can avoid many of them.

Facts were measured on 24 December 2026 unless a date is given.

## Contents

1. [Where the project stands](#1-where-the-project-stands)
2. [Working on the project](#2-working-on-the-project)
3. [What the binary is made of](#3-what-the-binary-is-made-of)
4. [The plan](#4-the-plan)
5. [Matching without making a mess](#5-matching-without-making-a-mess)
6. [What is known about the game](#6-what-is-known-about-the-game)
7. [What did not carry over from Gauntlet](#7-what-did-not-carry-over-from-gauntlet)

---

## 1. Where the project stands

All 3935 functions match and all 315 files are linked from source, with their data (25 December 2026). How the last
seven functions were solved is in `AGENTS.md`, §4.5 and §4.6. What is left is making the source clearer.

The Dolphin SDK, C library, runtime and debugger stub have their own folders. The game was one file of 81,000 lines until
24 December 2026; it is now 91 files. Eight have their original names and are in `src/game/`, the rest are in
`src/auto/` under their start address. [`game_files.tsv`](game_files.tsv) lists them.

The cuts come from the constants each file keeps for itself: when the same constant is stored twice, a new file has
begun. That proves there are at least 72 files, but it usually narrows a boundary to a few functions rather than one
exact spot, and it cannot rule out more files. The table says how certain each boundary is. sysdolphin was
split the same way into 55 files, listed in [`sysdolphin_files.tsv`](sysdolphin_files.tsv). There the error checks name
39 of them, so its boundaries are much more certain. Its last file is not HAL's: it is a video decoder.

## 2. Working on the project

### 2.1 The one rule, and its blind spot

**Every change must keep `main.dol` byte-identical.** The build ends with

```
build/GBLE52/main.dol: OK
```

If it prints `FAILED`, undo or rework the change.

In Gauntlet that check is enough, because all of its source is linked. Since 25 December 2026 that is true here as well, as long as no file goes back to
`NonMatching`. A unit marked
`NonMatching` in `configure.py` is linked from the *original* object, so the build says `OK` whatever its source
contains. For such a unit, look at `objdiff` too and make sure no function got worse.

`objdiff` has a blind spot as well: it does not compare the values of constants or the contents of jump tables. Two
light functions showed 100% with wrong numbers in them, and only linking them exposed it. A file is proven when it is
marked `Matching` and the build still says `OK`.

### 2.2 The decomp.wtf agents

decomp.wtf can run a dozen helper agents that edit `src/` and commit to `main` several times a minute. While
they run, do not build, reconfigure or edit files by hand; you would overwrite each other's work. Stop them
before any structural change: splitting files, changing compiler versions, importing libraries. decomp.wtf also
keeps its own copy of each function, so resync it after direct edits.

### 2.3 Names

Names live in `config/GBLE52/symbols.txt` and in the source, and both must change together. A name needs
evidence: a debug string, a library whose source is known, or behaviour that leaves no doubt. Say which in the
commit message. If nothing tells you what something is, leave it `fn_...` or `unkXX`. A wrong name is worse than
an honest unknown: Gauntlet had to correct about 60 functions that carried a neighbour's name.

When an original name is known, use it: that is the rule here, for files and functions. After renaming functions, update
decomp.wtf's database too, or it lists them twice (`AGENTS.md`, pitfall P14).

Mark anything that matches but is not proven with `GUESS`, so it can be found later.

### 2.4 Commits

One logical change per commit, with the build checked. Never commit anything from `orig/` or `build/`.

## 3. What the binary is made of

| Addresses | What | Share of code |
|---|---|---|
| `0x80006680–0x800EBEF4` | the game, by Eighting and Hudson | 62% |
| `0x800EBEF4–0x800F06AC` | Metrowerks runtime and C library | 1% |
| `0x800F06AC–0x800F5998` | MetroTRK, the debugger stub | 1% |
| `0x800F5998–0x8011E9C0` | Nintendo's Dolphin SDK | 11% |
| `0x8011E9C0–0x801391C8` | the MusyX sound library | 7% |
| `0x801391C8–0x801710F0` | HAL's sysdolphin library | 15% |
| `0x801710F0–0x80178840` | a video decoder, probably HVQM4 | 2% |

So more than a third of the "game" is libraries, and most of that exists as source elsewhere.

**The SDK, C library and debugger stub are the ones Gauntlet uses**, linked in the same order. Their source was
imported from there on 24 December 2026, together with the right compiler settings: a variant called 1.2.5n for the
SDK and GC/1.1p1 for MetroTRK. That raised the matched functions from 2456 to 2985.

**A matched function can still be wrong.** The matching tool does not compare constants or the order of `case`
labels. A check of every matched function on 24 December 2026 found 23 with such mistakes, all fixed. Run
`python tools/check_matches.py` after a build to find new ones. Only linking a file from source proves it right.

**The sound driver is MusyX,** Factor 5's library, version 1.5 Patch 1 with some later fixes. Its source is public
(AxioDL/musyx, CC0 licence) and was imported on 24 December 2026. Every file with source is linked, so this part is
finished. [`musyx.md`](musyx.md) lists the version differences and the few places written for this game.

**sysdolphin** is the graphics library HAL wrote for Super Smash Bros. Melee. It handles models (`jobj`, `dobj`,
`mobj`, `tobj`), cameras, lights, animation and particles. The game's error checks still contain its file names,
and long runs of functions have the same sizes in the same order as Melee's. The public Melee decompilation has
source for it, but no licence was found there, so treat it as a reference and decide before copying anything.

The same test against Melee's source named 611 sysdolphin functions, and identified the SDK's host I/O code
(`hio.c`, `mcc.c`, `fio.c`).

[`library_functions.tsv`](library_functions.tsv) lists 1674 identified functions. Rows marked `code` are identical
instruction by instruction, `near` almost identical, and `context` named by what calls them and what they call.

## 4. The plan

1. **Give the libraries their own compiler settings.** Done.
2. **Import the shared libraries from Gauntlet.** Done. 45 functions in that range are left; `AGENTS.md` lists them.
3. **Split the game and sysdolphin into original files.** Done. Error checks give file names and approximate positions.
   Each original file also has its own pool of constants, so a repeated constant marks a boundary.
4. **Match the game code.** Done except for seven functions, which `AGENTS.md` lists.
5. **Clean up,** as Gauntlet did. Started: functions and shared variables are declared in headers. Next come the structs.

Step 3 needs the agents stopped. Doing it early matters: every function matched under a wrong compiler or in
a merged file brings pragmas and pasted declarations that have to be removed later.

The target tree:

```
src/game/                    the game, under original file names where known
src/sysdolphin/baselib/      HAL's library
src/musyx/runtime/           the sound library
src/dolphin/  src/MSL/  src/Runtime*/  src/TRK_MINNOW_DOLPHIN/
include/                     one header per source file at the same path, plus SDK headers
src/auto/                    whatever is not identified yet
```

## 5. Matching without making a mess

"Matching" only means the bytes are right. The goal is source that the original programmers might have written.

| Leftover | Gauntlet at 100% | Here, before the import | Here, 2026-12-25 |
|---|---|---|---|
| `extern` lines pasted into source files | 4987 | 10,691 | 165 |
| Pragma lines | 3829 | 1253 | 1,502 (1,214 came with the MetroTRK source) |
| `M2C_*` decompiler macros | 147 | 2116 | 0 |

What Gauntlet learned while removing them:

- **Pragmas usually hide something real:** a wrong compiler, a missing inline function, or a library call written
  out by hand. It got from 3829 lines to 102.
- **Padding variables stand for real ones.** Mostly three separate variables that were an array, the locals of an
  inlined helper, or a parameter the callers pass but the function had lost.
- **Write constants as constants.** `0.5f` and `extern f32 lbl_80200450` compile differently.
- **Fix the type before fighting the registers.** Signedness and field width explain many last differences.
- **Declare things once, in a header.** When files disagree about a function, the compiler cannot warn you.
- **Doubt old notes.** Many "the compiler needs this" comments turned out to be wrong when tested.

If a trick is the only way to a match, use it, and leave a comment on what changes without it.

## 6. What is known about the game

Read from the disc and from strings in `main.dol`. How the code uses it is mostly still open.

| Path on disc | Content |
|---|---|
| `fpack/chr/<code><nnnn>.fpk` | character data; 17 three-letter codes (`ali`, `bak`, `bus`, ...) and `cmn` for shared data |
| `fpack/stg/<nnn>0000.fpk` | ten stages |
| `fpack/game*.fpk`, `cmn0000.fpk`, `seq0000.fpk` | menus and shared data; textures inside are addressed by names such as `game/0140.txg` |
| `audio/bgm/m01.trk`–`m24.trk` | music |
| `movie/*.h4m` | movies in Hudson's HVQM4 format; the reader comes from a file called `exhvqm4read.c` |

The debug displays still in the binary name many fields, and are the best naming evidence so far. Examples:

- `flag%x id%d step%d mode%d cpu%x`, `plr_id%d type%d body%d beast%x lose%d` (player)
- `flag%x mode%d step%d result%x time%d(%d:%02d)`, `stage%d round%d diffic%x wall%x` (match)
- `anm_atkpow(%d)`, `anm_atktime(%d,%d)`, `cam_moveCAMI( cam_p,...)`, `act_reversal( plr_p,...)` (what look like the
  original macro or function names of the move scripts)

Add to this section when a subsystem becomes clear. Gauntlet's handbook, section 6, shows what a finished one
looks like: start-up, main loop, game modes, memory, loading and file formats.

## 7. What did not carry over from Gauntlet

- **Its engine description, file formats and names.** The game code is unrelated.
- **Its Xbox and PS2 symbol sources.** Those named most of Gauntlet. No symbol file is known for this game. Other
  releases, such as Bloody Roar Extreme on Xbox, are worth checking from your own copy for leftover symbols.
- **Its cleanup tasks,** for now. They assume everything is linked and the build check proves every edit.
