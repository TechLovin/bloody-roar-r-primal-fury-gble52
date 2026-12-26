# AGENTS.md: Bloody Roar: Primal Fury (GC, GBLE52) matching decompilation

Operating manual for AI agents. Human version, with the reasoning: `docs/HANDBOOK.md`.
Rules and lessons come from the finished Gauntlet Dark Legacy project (`../gauntlet-dark-legacy-gune5d`, "GDL" below), adapted. Both are 100% linked (this one since 2026-12-25) and are being cleaned up. Facts about this game were measured on 2026-12-24 unless marked otherwise. Counts go stale: recompute with §8.

## 0. Invariants

| ID | Rule |
|---|---|
| I1 | After a change, `ninja` must print `build/GBLE52/main.dol: OK`. Rework or revert anything that prints `FAILED`. |
| I2 | **Every unit is `Matching`; keep it so.** A `NonMatching` unit is linked from the original object, so `OK` says nothing about its source. If one is ever needed, also check that no function's match percentage in objdiff dropped. |
| I2b | **100% in objdiff is not enough either.** It does not compare the values of constants, the contents of jump tables or which function a relocation names. The import found a matched `GXInitLightSpot` with every `case` off by one, and a matched `GXInitLightDistAttn` with `2.0f` for `0.5f`. Check literals and `case` values against the data; only linking the unit (`Matching`) proves it. A scan of all 2,987 matched functions on 2026-12-24 found 23 like this (14 with wrong `case` labels, 7 with a wrong constant, 2 naming the wrong string); they are fixed, but new matches can bring new ones. Run `python tools/check_matches.py [unit or function]` after `ninja` and a fresh report: it compares all of these and exits 1 on a difference. |
| I3 | Never commit `orig/`, `build/`, the DOL, disc images or extracted assets. Never publish them or upload them to a service. |
| I4 | Keep `config/GBLE52/symbols.txt`, `config/GBLE52/splits.txt`, `configure.py` and the source consistent, in the same commit. |
| I5 | An honest `fn_XXXXXXXX`, `lbl_XXXXXXXX` or `unkXX` beats a name without evidence. |
| I6 | Mark a reconstruction that matches but is not proven with `GUESS` in a comment. |
| I7 | One logical change per commit. For a name, the message states the evidence. |
| I8 | Do not commit `.decomp.wtf.json`, `.decomp-wtf/` or any agent configuration (they hold local paths and tokens). |
| I9 | Matching is the goal, plausible source is the tiebreaker: between two forms that match, keep the one a programmer would have written. |
| I10 | **Name what is known.** When the original name of a file or function is known, use it, for every file you touch, and update decomp.wtf's database as soon as it is safe (P14). The user asked for this on 2026-12-24. Known means: an assert string, code identical to a library whose source is public, or callers and callees that leave one candidate. Address names (`hsd_80391AC8`) and `_Unk` names from other projects are not original names. |

## 1. Before you edit: is the fleet running?

decomp.wtf helper agents edit `src/` and commit straight to `main`, often several times a minute.

- Check first: the decomp MCP `progress()` tool, or `git log -5 --format='%ar %s'`.
- **Fleet running:** change functions only through decomp.wtf (`claim_function` → `compile_and_diff` → `release_function`). Do not run `ninja` or `configure.py`, and do not hand-edit `src/`, `config/` or `configure.py`. Do not stage files you did not write.
- **Fleet stopped:** direct edits are fine. decomp.wtf keeps its own copy of each function, so resync or reimport before using it on those functions again.
- Structural work (splits, compiler versions, library imports, moving files: §5 S1–S4) needs the fleet stopped. Ask the user; do not stop it yourself.

## 2. Environment

| Item | Value |
|---|---|
| Input | the user's disc image in `orig/GBLE52/`; `sys/main.dol` is extracted from it |
| Expected SHA-1 | `1042a2bce3642e660ae51f435d25f7040ccb5998` (`config/GBLE52/build.sha1`) |
| Configure / build | `python configure.py`, then `ninja`. decomp.wtf setups pass local tool paths, kept in `.decomp.wtf.json` |
| Diff | `objdiff` with `objdiff.json`; `ninja build/GBLE52/report.json` rebuilds the report (check its date before quoting it) |
| Check matched functions | `ninja && ninja build/GBLE52/report.json && python tools/check_matches.py` (I2b); under a second. With the fleet running, run only the script |
| One unit's command | `ninja -t commands build/GBLE52/src/<path>.o \| tail -1`. Copy it with a scratch `-o`; `-MMD` drops `.d` files in the working directory |
| Upload progress | automatic: `tools/hooks/pre-push` (on with `git config core.hooksPath tools/hooks`) uploads the report of every push to `main` in the background; the user asked for this. After a push, check `.git/bytematch-upload.log`; if it failed, run `python3 tools/upload_report.py`. It builds the pushed commit in a temporary checkout, so a dirty tree is fine, and sends only the report. The token is in `~/.config/bytematch/`; never put it in the repo |
| Small data | r13 = `0x80205860`, r2 = `0x80208100` |

## 3. Code map

| .text range | Content | Compiler | Evidence |
|---|---|---|---|
| `0x80006680–0x800EBEF4` | game (Hudson/Eighting), 92 units listed in `docs/game_files.tsv`; `main` is at `0x8005A7A4` | GC/1.2.5 | same epilogue mix as GDL's 1.2.5 game code (80% / 20%); assert strings name eight of the files (§5 S3) |
| `0x800EBEF4–0x800F06AC` | Metrowerks runtime and MSL: `src/Runtime*`, `src/MSL` | GC/1.2.5, `cflags_runtime` | functions identical to GDL's |
| `0x800F06AC–0x800F10D0` | MSL float math: `src/MSL/math.c` (`powf`, `expf`), `logf.c` and their tables in `float_tables.c` (all three file names are a `GUESS`; the pools show three files) | GC/1.2.5 | `logf` identical to Melee's; `powf` and `expf` by their callers |
| `0x800F10D0–0x800F5998` | MetroTRK: `src/TRK_MINNOW_DOLPHIN` | GC/1.1p1, `cflags_trk` | functions identical to GDL's |
| `0x800F5998–0x8011E9C0` | Dolphin SDK: `src/dolphin`. No AX found | GC/1.2.5n, `cflags_dolphin` (`-fp_contract off`); SI/EXI `cflags_inline1` | functions identical to GDL's or to the SDK source in doldecomp/melee; `GXPixel.c` and `mtx.c` need `-fp_contract off`, nothing needs it on |
| `0x801125C4–0x80116B30` | SDK host I/O: `dolphin/hio/hio.c`, `dolphin/mcc/mcc.c`, `dolphin/mcc/fio.c` | GC/1.2.5n | 65 of 66 functions identical to the source in doldecomp/melee; all three link with their data since 2026-12-25 |
| `0x8011E9C0–0x801391C8` | MusyX sound library, 1.5 Patch 1 with some later fixes: `src/musyx/runtime`, 26 files, all linked, `dsp_import.c` with the DSP program taken from the DOL (`docs/musyx.md`) | GC/1.2.5, `cflags_sound` (`-Cpp_exceptions on`, `-fp_contract off`) | links byte for byte from the public source (github.com/AxioDL/musyx, CC0) |
| `0x801391C8–0x801710F0` | HAL sysdolphin (`HSD_*`), as in Super Smash Bros. Melee: 54 units listed in `docs/sysdolphin_files.tsv` | GC/1.2.5 | assert file names (`jobj.c`, `gobjproc.c`, ...); nine units link byte for byte with it, mixed epilogues rule out 1.2.5n |
| `0x801710F0–0x8017882C` | Hudson's HVQM4 decoder: video in `src/hvqm4/hvqm4_video.c`, audio from `0x80178410` in `src/hvqm4/hvqm4_audio.c`; 31 functions have their original names | GC/1.2.5n | `fn_801774F8` and `fn_8017795C` match only with its epilogue order, no function gets worse; same functions as the public decoder github.com/Tilka/hvqm4 (LGPL: names used, no code copied), which lists the library's symbols; only the movie player calls it |

`configure.py` has one library per row above; the game, sysdolphin and video decoder units share the `game` library (GC/1.2.5, `cflags_base`), where the decoder sets its own `mw_version`.

`docs/library_functions.tsv` maps 1,689 functions to library names and files. Column `evidence`:
- `code`: same instructions as the library's source compiled with this project's compiler, relocations ignored (GDL, doldecomp/melee or MusyX). Where several functions share the same instructions, the position in the file or the callees decided.
- `near`: at least 90% the same instructions, at the same position in the same file.
- `context`: less alike, or no compiled source to compare; named by callers, callees, assert lines or position. Check these first if something looks wrong.
All are applied in `symbols.txt` and the source. Functions the libraries' public sources know only by address keep `fn_`. The code itself comes from GDL (SDK, MSL, runtime, MetroTRK) or was written here; MusyX is the public CC0 source; none was copied from Melee.

`docs/game_functions.tsv` lists the functions named by reading the code (the game's, and the ones left over in sysdolphin), with the old symbol and the evidence. The names are descriptive (`GUESS`: the originals are not known), in camelCase with the subsystem first (`taskCreate`, `sndRequest`). Exceptions: `F_SetMode`, `F_Load`, `F_LoadSize`, `F_IsFile` and `F_GetLength` are original names, from their error strings; so are the 31 HVQM4 decoder names marked in the table. Add a row for each new one. Since 2026-12-25 only 74 functions keep `fn_`: empty ones, stubs, and ones whose purpose the code does not show. Name one only when new evidence turns up.

`docs/game_variables.tsv` does the same for variables: old symbol, new name and evidence. They follow the functions' style (`mcFlags`, `fxTaskPool`); the `HSD_`/`hsd` names are Melee's, and `HSD_GObjLibInitData` and `psCamera` stand in asserts. `config.yml` also names symbols (relocation targets): rename there too. Not renamed: strings and float constants, which belong into the code as literals.

`docs/struct_fields.tsv` does it for struct fields: object, offset, name, old names and evidence. Many structs were partial views of the same object, pasted into several files; `docs/struct_views.tsv` lists the struct of each object, and since 2026-12-25 each has only one. Include its header and add a field there; do not write a new view. Most names are descriptive (`GUESS`: the originals are not known); those of sysdolphin objects are Melee's. The naming pass ended on 2026-12-25: what still has a number (`unk1C`, `f20`) or an `lbl_` name showed no clear purpose in the code. Name one only when new evidence turns up.

Where an assert string names a function's file, it agrees with the table in 113 of 114 cases. The exception: `0x800C5158` is GDL's `UnpackTexPalette` (`gc/texPalette.c`), but here it was compiled as part of `mc_main.c`.

`0x80090D44–0x800915B8` is the SDK's disc music library, `dolphin/dtk/dtk.c` (15 functions; the string `__DTKCallbackForStop()` and the same order and structure as in github.com/doldecomp/dolsdk2001). It is its own unit now and links from source (compiled with 1.2.5n like the rest of the SDK); it lies between two game files, outside the SDK's range.

## 4. Matching

### 4.1 Before writing C
1. Look the address up in `docs/library_functions.tsv`. For the SDK, MSL and runtime it is already imported at `src/<library_file>`. MusyX is finished. For sysdolphin, use Melee's as a reference only (§5).
2. Compilers and flags are set per range (§3). Do not add `scheduling` or `peephole` pragmas to imitate another compiler: on SDK functions they now make matches worse. Delete old ones first when you take a function.
3. Read the notes on the function and its callers (decomp MCP `search_notes`). The same finding often applies to neighbours.

### 4.2 What a mismatch usually means
Ordered as in GDL's experience; each replaced a trick with real source.

| Symptom | Look for |
|---|---|
| Epilogue `mtlr`/`addi r1` order differs | wrong compiler (1.2.5 vs 1.2.5n), not source |
| Float constant loaded early, kept in f2x–f31 | write the literal (`0.5f`), not `extern f32 lbl_...`; the compiler hoists its own literals but reloads a variable after stores |
| Frame too small | an array the source has as scalars (`dx, dy, dz` → `d[3]`), an inlined helper's locals, or a missing parameter |
| Frame off by 4–8 bytes with callers passing an extra argument | an unused parameter: add it and shrink the pad |
| Walking pointers, `mulli` of an element size | index a struct array (`arr[i].field`); strength reduction makes the pointers |
| Same block repeated in several functions | a `static inline`; one inline often fixes all of them |
| One register swap left | declaration order (also inside inlines), `(m + 4)[i]` vs `m[4 + i]`, signedness, order of element assignments |
| `cmpwi` vs `cmplwi`, `extsh` vs none | signedness or width of the field or parameter |
| `void` function whose caller uses r3 | it returns its last call's value |
| Caller evaluates arguments in another order | parameter order in the definition is wrong; trust the callers |
| `opt_propagation off` or `opt_lifetimes off` "fixes" it | a missing inline, an unlisted local, or an inlined library call (`sqrtf`, `atan2f`) |

### 4.3 Tricks and their price
Pragmas, `pad` locals, `volatile` casts, `(void)x;` and `M2C_*` macros are allowed to reach a match, never as a first resort. GDL ended up with 3,829 pragma lines and removed all but 102, by hand, afterwards. So:
- Prefer, in order: right compiler and flags → right types → real inline → right locals → trick.
- Leave a comment on each trick: `/* needs <what>: <what changes without it> */`. Locals named `pad` are frame space tested as needed.
- Scope pragmas with `push`/`pop` (or a matching `reset`) around one function. An unbalanced one changes every function after it.
- When the same setting is needed by most of a file, it is that file's compiler flag: move it to `configure.py`.
- A failed experiment leaves nothing behind: remove the helpers, types and pragmas it added.

### 4.4 Stopping
After about four compiles without improvement, release the function with a note: best score, what differs, what was tried, what is untried. No note claims "impossible"; many GDL notes that did were wrong.

### 4.5 The last functions (2026-12-25)
All 3,935 functions match and every unit links from source since 2026-12-25; no function is open. The last seven (`aramFileAdd`, `psDispParticles`, `viewSpeedTest`, `GetAotSum`, `editAttackFlags`, `cpuRunOp`, `fxOpAnim`) differed only in their registers. Thousands of blind variants, every `int`/`s32` swap, other compiler versions and flags all failed; the compiler's own allocation dump (§4.6) gave each answer in minutes. None was a compiler or flag question.

Inline `asm` in a function turns off MWCC's global optimizer for all of it. That is what the original did in the video decoder (`cntlzw`) and in the SDK's fast casts (`OSFastCast`), so the `asm` there is not a trick.

### 4.6 Looking into the compiler
When only registers or stack slots differ, do not try variants blindly: look at the compiler's own allocation. cadmic's `mwcc-debugger` (github.com/cadmic/mwcc-debugger) dumps it for GC/1.1; its addresses for 1.2.5 and 1.2.5n are the same code a few hundred bytes away, and a small `ptrace` program can stand in for gdb (the user has this in `../tools/mwcc-trace`, with a guide in `GUIDE.md`; not part of the repo). What it shows:
- The arguments get the virtual registers from r32 up, then the variables: the last declared local of a function comes before the first. Temporaries get higher numbers.
- Nodes are visited in ascending number. One with fewer than 29 remaining neighbours is taken out, which lowers the count of its neighbours. Registers are then given in the reverse order: r31 to the one taken out last, a volatile register or one already in use if possible.
- So the levers are the order of the declarations, a named variable instead of a temporary (it has a lower number and is taken out earlier), and what is live at the same time.

Also seen there (`psDispParticles`):
- A copy such as `a.x = ax` exists while the code is scheduled and is merged away only when registers are given. If the instructions are right and their order is not, move the copies to the other side of a call.
- `p * x + q * y + r * z` becomes `fmuls` with y, then `fmadds` with x and z. `(x - a) * (x - a) + ...` written out gives `fmuls` and `fadds`, but `dx * dx + dy * dy` with variables gives `fmadds`.
- A `Vec` used only through its fields is split into a variable per field. One that disappears still takes 4 bytes at the bottom of the frame, and a stack shift may come from another inline of the same function.

From `viewSpeedTest` and `GetAotSum`:
- One variable reused for unrelated things stays one register: MWCC does not split it. If the original uses the same register for a sum and later for a counter, try one variable for both.
- A new saved register (from r31 down) is opened only when none of those already in use is free; otherwise the variable gets the lowest-numbered free one.
- Locals of an inlined function are numbered above the function's own, those of the first call above those of the second. If two copies of a block have their registers in opposite orders, no shared inline produces both: write them out.
- `x = expr;` as a statement leaves the value in a temporary with a high number, which can replace `x`; set inside a condition or a `switch`, `(x = expr)`, `x` keeps the number of its declaration (`editAttackFlags`, `cpuRunOp`).
- A variable that gets independent values is split. The first part keeps its number, the later ones get higher numbers and so earlier registers. In `cpuRunOp` `e = (Cpu *)e;` does that, the one trick left there (`GUESS`; without the cast MWCC removes the assignment). About 25 forms with a second read of `ctx->globals`, another variable or an inline did not replace it.
- `mr x,T` disappears if every use of `x` can become `T`; it stays if `x` is passed directly in a call.
- `Vec v` and `f32 v[3]` as a struct member or a local compile differently even through the same `Vec *` inline: as an array more of the address sits in registers, and the last peephole pass folds it away again (`FxAnimCircle.center` in `fxOpAnim`). A volatile register that the original skips in a block without a call is the trace of such a value.
- Write the needed order as a chain (`v1 > rd1 > tree1 > stream`), then look for declarations that give it. That took minutes where thousands of blind variants had failed.

Example: `aramFileAdd` resisted 9,555 blind variants. In the dump, `src` had to come before `offset`, so it is declared after it; `offset` then had 29 neighbours instead of 28, until `offset + size` became a variable of its own.

## 5. Structural tasks (fleet stopped)

| ID | Task | Done when |
|---|---|---|
| S1 | Library compilers | done 2026-12-24 for runtime, MSL, MetroTRK, SDK, sound driver and sysdolphin; the video decoder 2026-12-25 |
| S2 | Import libraries | done 2026-12-24 for GDL's functions; every library file has its name. MusyX done the same day. Open: the leftovers below |
| S3 | Split the game and sysdolphin | done 2026-12-24 as far as the evidence goes (below) |
| S4 | Leave `src/auto/` | done 2026-12-26: 87 files got descriptive names (`GUESS`); the last column of `docs/game_files.tsv` has the old name of each |

**S1/S2 result.** 2,456 → 2,985 functions and 491,884 → 626,212 bytes matched; 289 of 438 units linked from source. 1.2.5n was chosen because all 451 framed SDK functions checked have its `mtlr`/`addi r1` order.

**S2 leftovers:** none; every library function matches and every library file links from source since 2026-12-25. `OdemuExi2/DebuggerDriver.c` needs `-inline deferred`, which reverses the order of its functions.

To link a finished unit: `Matching` in `configure.py`, then `ninja` must print `OK`. An imported file may hold functions this game lacks; the linker drops them.

**Sound library.** Finished: MusyX's public source (CC0) replaced the decompiled functions, all 322 match and all 26 files with source link, with their `.data`, `.bss`, `.sdata*` and `.sbss` ranges and original variable names. Version, differences and the parts written here: `docs/musyx.md`. Two "functions" of the old count (`0x80125628`, `0x80137724`) were the last `blr` of `streamInit` and `InitStreamBuffers`. Lessons: pairing the relocations of a matched function with the original's gives the address of every variable, and so the file's data ranges; `.sbss` and `.bss` follow the definitions in reverse, initialised ones first; a data section may be shorter in the DOL than in our object, because the linker drops unused constants.

**S3 result, game.** `text_80006680.c` became 72 units, 92 by now (the data gave the rest, below); `exhvqm4read.c` was later split in two (`hvqm_player.c`, a `GUESS` name, at `0x800E9068`; `exhvqm4read.c` at `0x800EB0AC`), the player again on 2026-12-26 (`hvqm_decode.c` up to `0x800E9D28`: each half uses only its own static variables, and three small functions of the first are called, not expanded, by the second), and the SDK's `dtk.c` was taken out of the start of `ochi_put.c`. The constant pools require at least 71 boundaries and nothing contradicts them. `docs/game_files.tsv` has one row per unit; `start_choices` is how many start positions the evidence allows (1 = exact, `earliest_start`/`latest_start` give the range). Only 7 of the first 71 starts are exact; the others were placed where the fewest shared variables and local calls cross.
- Move a boundary, or split further, when new evidence says so: change `splits.txt` (with its `.sdata2` range), the source and the table together. A unit may still hold more than one original file.
- Named by asserts: `src/game/` `gl_tex.c`, `gl_shad.c`, `ochi_put.c`, `d_put.c`, `mc_main.c`, `saho_par.c`, `eft_main.c`, `exhvqm4read.c`. The rest are named after their content since 2026-12-26 (`GUESS`; before, `src/auto/text_<start>.c`).
- Every unit has all its data ranges and defines its own data since 2026-12-25; nine boundaries were added and four moved for it, and `text_8003D61C.c`, `text_800885B4.c` and `text_800D8D78.c` are gone. Rows of `docs/game_files.tsv` without start choices are these.
- `#pragma X reset` undoes only the last setting of X, not all of them. Settings leaked through the old file this way; removing them raised 91 functions.
- `gameGetChr` is inlined into another unit (there is a copy, marked `GUESS`), so it probably came from a header.

**S3 result, sysdolphin.** `text_801391C8.c` became 55 units (`docs/sysdolphin_files.tsv`): 39 named by asserts, 11 by functions identical to Melee's in the file of that name, `gobj.c` by a `GUESS`, 4 unnamed. Every function that is identical to exactly one Melee function sits in the file Melee has it in; this moved four boundaries (`cobj.c`, `pobj.c`, `rumble.c`, `gobjobject.c`), each within its allowed range. The names and the constant pools are independent and never contradict each other. Of the 54 starts, 26 are exact and the rest have 2 to 9 choices, except three with `content` evidence only, placed by what the code does: `0x8016155C` (`debug.c`), `0x801616E4` and `0x801710F0`.
- 611 functions carry Melee's names. The `gobj*` files are the weakest part: some names there may be the Melee project's own. 80391xxx-style names were not used.

**S3 result, data.** Every byte of data belongs to a unit, and all 316 units link from source. A gap before a 32-byte boundary means that the next file has a variable with `ATTRIBUTE_ALIGN(32)`: write `align:32` in its line of `splits.txt` (dtk then makes no unit for the gap) and give the variable the attribute. If `report.json` then fails with `gap_... size out of section bounds`, define that gap symbol in `symbols.txt` with the size up to the end of the unit's section. How MWCC and the linker lay data out, which is also evidence for boundaries:
- `.data`, `.sdata`: in source order. The strings of a pointer table come just before the table, a function's strings and jump tables where the function stands. Objects of up to 8 bytes go to `.sdata`, unless an earlier `extern T x[];` hides the size. A global set to `0` goes to `.sbss`, an array or struct set to `{0}` to `.sdata`.
- `.sbss`: statics in the order of their definition, then globals in reverse. `.bss`: statics, then globals in the order of first use.
- A section start aligned to 8 with a gap before it, or the same string or constant twice, means a new file. So does the base address from which a function reaches its data: with real definitions MWCC makes the shared base pointer by itself, and it points to the start of the file's data.
- The linker drops constants and variables nothing refers to. A word that is left over belongs to a neighbour: the neighbour is an array, or it is padding. An array indexed past its end was one bigger object (`menuWork` is a `MenuWork`: the values and their saved copy).
- A function inlined everywhere is still emitted where it stands and dropped by the linker; leaving it out changes the order of what follows. Strings of dropped functions need a stand-in (P8).
- Strings in a helper that MWCC inlines by itself come out at the helper, those of a `static inline` at its use.
- `static T x;` followed by `static T x = {...};` is an error: a table that refers to itself needs an `extern` declaration first. The 18 in `test_modes.c` are that.
- Use the global itself, not a local pointer to it: that alone fixed the order of registers in several functions.
- Game content stays out of the repo (I3): `extract:` in `config/GBLE52/config.yml` writes the geometry of two unused test models and the DSP program to `build/GBLE52/include/assets/`, from where the source includes them. `block_relocations:` there stops dtk from taking numbers in them for addresses.

**S3 evidence for boundaries**, strongest first:
1. Assert file names (`__FILE__`) and the functions using them. Game: `gl_tex.c`, `gl_shad.c` (`0x8001AF94`), `ochi_put.c`, `d_put.c` (`0x800A497C`), `mc_main.c` (`0x800C5158`), `saho_par.c`, `eft_main.c` (`0x800C9E4C`), `exhvqm4read.c` (`0x800EB2C0`). sysdolphin has 40.
2. Header assert strings (`jobj.h`, `objalloc.h`, `shadow.h`): each file that inlines from the header gets its own copy, so each copy is a different file.
3. Literal pools: a constant repeated in `.sdata2` means a new file. Within a file each value appears once.
4. `.data`, `.sdata`, `.bss` and `extab` run in the same file order as `.text`.
End each section where its data ends, not at the next unit's alignment. The padding after it needs no unit; with it, objdiff counts the section as not matching. What objdiff still does not count as matched (4,112 bytes of 566,986) are sections in which our object holds more than the DOL: constants and exception tables of functions the linker dropped (`atanf.c`, MusyX).

sysdolphin source: doldecomp/melee publishes matching source for this library, but no licence was found in it. Use it as a reference for names and boundaries; ask the user before copying source. It builds sysdolphin with 1.2.5n; this game's copy does not look like that, and it may be another library version.

## 6. Target layout

| Path | Content |
|---|---|
| `src/game/<file>.c` | game files under their original names where asserts give them, else a descriptive name marked `GUESS` |
| `src/sysdolphin/baselib/` | HAL sysdolphin, original file names |
| `src/musyx/runtime/` | MusyX, original file names |
| `src/dolphin/`, `src/MSL/`, `src/Runtime*/`, `src/TRK_MINNOW_DOLPHIN/` | libraries, same paths as GDL |
| `include/<same path>.h` | one header per game file: prototypes, sized globals, its own structs |
| `include/dolphin/`, `include/*.h` | SDK and C library headers, from GDL |
| `src/hvqm4/` | Hudson's video decoder: `hvqm4_video.c`, `hvqm4_audio.c` (file names are a `GUESS`) |

Every game and sysdolphin file has its header since 2026-12-25 (126 of them). Declare another file's symbol by including its header, never by pasting an `extern`; put the exact type and array size of the definition there. Define each struct once, in the header of the file that creates the objects. No new inline bodies in shared headers unless the original had them there.

Header conventions and what the cleanup taught:
- Prototypes are in address order. A parameter the function ignores is `unusedN`. `f(); /* no parameter list: callers pass different arguments */` is for functions whose callers disagree. A type name with a file's suffix (`EObjOchiPut`, `F7Set800315DC`) is that file's different view of a struct that another header already names.
- A declaration left inside a function has a reason: the comment `used differently here than in its header`, or the function is defined earlier in the same file, where a local declaration keeps MWCC from inlining it. Remove one only if the object stays the same.
- What removed most of the last 1,900 externs, best first: include the header; cast the arguments; pass the argument that had been lost (`discErrorCheck(DVDGetCommandBlockStatus(...))`); give the definition the unused parameter its callers pass (often in place of a `pad`); put the parameters in the order in which the callers evaluate them (`primAddCircle(pos, color, radius, ...)`). A caller that converts to `u8` or `u16` before the call shows the parameter's type.
- In C, MWCC accepts a function redeclared inside a block with another type, but not a variable.
- `gameWork` (`GSt`), `sysWork` (`SysWork`), `padAll` and `padStates` (`PadInput`), `saveData` and `editWork` are structs in the headers of the files that define them. Add a field there, not a new local view. `sysWork`'s message arguments are three arrays by type (`msgArgs`, `msgFloats`, `msgPtrs`), its scratch matrices and vectors `workMtx` and `workVec`; many functions also use them for their own data.
- The movie player is `MoviePlayer` (`game/hvqm_player.h`), with the headers of the movie file, `MovieFrame`, `MovieBlock` and `MovieAudioNode`; the read thread's buffers are `MovieReadBlock`, the decoder's objects `SeqObj` and `AdpcmState`, its state `SeqWork` with a `PlaneDesc` per colour plane, `HuffTree` and `BitReader` (`hvqm4/hvqm4_video.h`).
- Indexing a struct array is not free of type effects: a loop over `p->frames[i]` was unrolled 8 times instead of 4 with `u32 i`; `s32 i` matched. Casting an element of a nested array (`(T *) p->arr[0]`) adds a register copy, an element of a struct type does not: hence `Vec4 workVec[64]`, not `f32 [64][4]`.
- A game object is `HSD_GObj` (`gobj.h`): callbacks are `(HSD_GObj *gobj, u32 pass)` for drawing, `(HSD_GObj *gobj)` for procs and `(void *data)` for freeing user data, also when they ignore the arguments. Giving them their real parameters explained several `pad` locals: an unused parameter takes 4 bytes of frame.
- sysdolphin's objects have one struct each, in the header of their file, with Melee's names: `HSD_JObj`, `HSD_DObj`, `HSD_MObj`, `HSD_TObj`, `HSD_PObj`, `HSD_LObj`, `HSD_WObj`, `HSD_Fog`, `HSD_AObj`, `HSD_FObj`, `HSD_RObj`, `HSD_TExp`, `HSD_CObj`, `HSD_Shadow`, `HSD_VIInfo` and their `...Desc` (the form in the data files) and `...Info` (the class: call a method with `HSD_JOBJ_METHOD(jobj)->make_mtx`). Use them; do not write a view with offsets. Unused parameters, struct copies and `pad` locals each take frame space, so a struct passed by value or a lost parameter often explains a `pad`.
- A model is `Model`, its joints are `ModelJoint` (both in `game/model.h`), a joint's swinging state is `BoneSlot` and its parameters `BoneSwing` (`game/bone.h`). A fighter's current model is `chr->model`; write `chr->model->joints[17].jobj`, not a chain of offsets.
- A motion that moves a model is `Motion` (`game/motion.h`): `tracks` has one `MotTrack` per joint, each with three `MotValue`s (position, scale, rotation); a motion file is a `MotBank` of `MotData`, whose `MotKeys` are the keys of one value.
- A player is `Player` and its list of opponents holds `Opponent`s; `GSt` (`gameWork`) has the four players, the fighters and the running fight (`FightWork`), all in `game/game.h`. A sprite is `Obj2d`, a controller `PadInput`, a page of a debug menu `DbgMenu`, and hit shapes are `ColShape` in a `ColSet` in a `ColList` (`game/model.h`).
- A fighter is `Chr`, with `ChrForm` for each of its forms and `ChrInput` for its buttons (all in `game/chr.h`). `gameWork.chrs[n]` holds them and `chr->enemy` is the opponent. Flags are `u32` and times `s32`: with the wrong sign `/ 16`, `>>` and comparisons compile differently.
- A sprite is `Sprite`, a list of them `SpriteList`; the select screen has `SelectWork` (state), `SelectView` (what it shows) and `SelectLoader`; the options are `Options` (`game/dbg_menu.h`: `optionData`, with a copy in `saveData.options`).
- The script engine (`game/script.h`): a `ScrTask` owns a `Script`, whose `ScrThread`s run the code. Thread 0 has its own use of the fields: `SCR_MAIN(script)` gives it as `ScrMain`. An opcode is `(Script *script, ScrThread *thread, u32 *args)`.
- Memory and tasks (`game/heap_task.h`): `Heap`, `HeapBlk`, `Pool`, `Task` (in front of the task's data; `task + 1` is the data) and `ListNode`, the link of every ring list; `LIST_END` ends one. A loaded file set is `Asset` (`game/asset.h`), a texture file `Txg` with `TxgEntry`s (`game/col_test.h`), a key recording `KeyRec` (`game/util.h`).
- A stage is `Stage` with `StageChunk`s (the breakable walls) and `StageLine`s (`game/stage.h`), the fight camera `FightCam` (`game/fight_cam.h`), the computer opponent `Cpu` (`game/cpu.h`; it is the memory of its script), the gauges `Hud` (`game/hud.h`), the result screen with the name entry `NameEntry` (`game/name_entry.h`). Bolts and sparks are `FxBolt` and `FxSpark` (`game/fx_bolt.h`). Every debug menu starts with a `DbgMenu` (`game/dbg_menu.h`): put `DbgMenu menu;` first in the menu's own struct.
- sysdolphin's `HSD_Archive`, `HSD_Generator`, `HSD_Particle` and `HSD_psAppSRT` have one struct each as well.
- Trail effects (`game/fx_trail.h`): `FxTrail`, `FxTrailMulti`, `FxTrailClaw`, `FxTrailGlow`, `FxTrailBolt`, `FxTrailParticle`, one struct per task pool of `eft_main.c`. The sizes given to the pools prove the sizes of the structs.
- Host I/O (`dolphin/hio/hio.h`, `dolphin/mcc/mcc.h`, `dolphin/mcc/fio.h`): the functions' names are the SDK's; the constants, struct fields and variables are descriptive.
- `Chr *p = arg0;` was mostly left over from casting a `void *` parameter: with the right parameter type 32 of 37 went away. Where one stays (`throwCheck`, `cmdUpdate`), it takes frame space or changes a register.
- sysdolphin's assert is an expression: use `HSD_ASSERT(file, line, cond)` from `debug.h`. Written as `if (!cond) { __assert(...); }`, MWCC inlines the function less deeply and gives it less frame; the macro explained most `pad` locals and pragmas in `cobj.c`, `fobj.c`, `gobjproc.c` and `shadow.c`. Files that still have the `if` form together with a `pad` are worth trying.
- MWCC inlines a function only into code after its definition, so keep the original order. Define a file's class info, strings and static vectors in the file itself: the original addresses them from one base.
- A partial view that ends before the object does hides mistakes: a view of `Motion` called the list of tracks a model, and the values of joints 1 and 3 its scale and offset. Merging the views showed it.
- Casting a pointer before indexing it (`((T *) p)[i].x`) gives `stwx` where the original has `add; stw`: type the field as the array it is indexed as most. `f32 pos[3]` and `Vec pos` also compile differently.
- `if (!(mode == A || mode == B))` compares unsigned once (`cmplwi mode,1`) with a signed `mode`; `mode < A || mode > B` does not.
- A function MWCC inlines but the original calls may lack a statement: with `i--; if (i == 0)` for `if (--i == 0)` `FlushChannelInfo` stopped being inlined and needed no pragma.
- A file that defines its own variables and strings matches with less help: the `pad`s, `goto` and base pointers in `hio.c`, `mcc.c` and `fio.c` were mostly there to imitate that. Strings of a function the linker dropped show up as a gap in `.data` (P8).
- `int` and `s32` (`long`) are different types to MWCC, also where the size is the same: a loop that moves an array down one place was unrolled completely with `int i` or `u32 i`, but kept a test in front with `s32 i`; `dbgPrintfColorSize` needs `int count` in `DbgText`, though the difference shows in no other function. Try the other one when a function is off by a few registers.
- A field's type also decides how an address is made: `p->entries[n]` gives `add; lwz 4`, `((T **) p)[n + 1]` gives `addi 4; lwzx`; a local for the element (`e = blk->entries + i;`) is a third form. A typed local for the argument (`FightCam *cam = arg0;`) is sometimes needed, and its scope matters: in `scrOpFightCam` it had to stand in one `case` only.
- When a function changes after a merge although its own lines did not, look at the types it uses, by putting the old text back one difference at a time.
- `T *tev = (T *) texp;` and `&texp->tev` compile differently, and so do a field read twice and the same field kept in a local. If a function changes after a type fix, try these before anything else.
- What decides whether MWCC expands a function of the same file by itself (it only takes simple ones). Before `dont_inline` or `inline_depth`, try in the called function: an early return, `if (jobj == NULL) return;` instead of `if (jobj != NULL) { ... }` (`HSD_JObjReqAnimByFlags`); an empty statement, `((void) 0);`, which is what an `ASSERT` of the SDK leaves in the release version (`UnsetRun`, `getTiming`, `GetDates`, `GXSetTevIndirect`, the macro `SET_REG_FIELD`); or a local copy of a parameter (`jobjSetupDirtyMtx`). `;` and `{ }` do not count.
- If many functions of a file call its small functions, the file was built without automatic inlining: `extra_cflags=["-inline noauto"]` in `configure.py` (16 lines; `gobjgxlink.c`, `gobj.c`, `mc_main.c`, ...). What is expanded there is `static inline`. Test: compile the file with the flag; if no function changes and the file had declarations against inlining, it is the real flag. Counter-test: a function that MWCC must have expanded by itself, seen in the order of the `.sdata2` constants (`ochi_put.c`, `hvqm_player.c`).
- MWCC leaves the peephole optimizer off for the rest of a file after an `asm` function. So `#pragma peephole off` at the top means that the original file began with one: `__ppc_eabi_init.c` holds `__init_hardware` and `__flush_cache`; in `OS.c` and `GXInit.c` the linker dropped it (stand-ins marked `GUESS`).
- A repeated expression belongs in a `static inline` (`sortKey` in `pslist.c`), a repeated block may be a call to the neighbour (`HSD_GObjProc_RemoveAllProcs` calls `HSD_GObjProc_RemoveProc`): each made a `dont_inline` unnecessary. `list[i]` with `i * 0x2C + 0x30` instead of a moving pointer and a running `y` made `opt_strength_reduction off` unnecessary.
- Pass `GXColor` by value and drop the copy local. Write `GX_TRUE`/`GX_FALSE` where the parameter is a `GXBool`: `x ? 1 : 0` compiles differently.
- Calls without the arguments (`HSD_GObjFree();` after `gobjFind(...)`) were lost arguments: pass the result.
- Private copies of the SDK's and C library's types are gone too: `va_list` (`stdarg.h`), `DVDFileInfo`, `FIOFindData`, `GXColorS10`. Since the struct pass of 2026-12-25 every struct used by more than one function has a row in `docs/struct_views.tsv` and its named fields in `docs/struct_fields.tsv`; small helper types and unions have none. The offset comments (`/* 0x1C */`) in the structs were computed, so trust them.
- A table copied into a local array is that array's initializer: write `s32 stages[7] = {...};`, not a copy of an `lbl_` struct. It must stand in the block where the copy happens (`demoTask`). An unused parameter explained the `pad` of `modelAddAnim` as well.
- What a frame draws directly is a list of `Prim`s, one struct per type (`PrimLine`, `PrimSprite`, `PrimMesh`, `PrimDisc`, ...; `game/d_put.h`). A vertex description is always `HSD_VtxDescList`, a texture file always `Txg`, the ROM font `OSFontHeader`. The model viewer's menu is `ViewMenu` (`game/ochi_put.h`), its camera `DebugCam` (`game/versus_test.h`).
- A file's first static often hid several: `sndRequests + 0x568` was MusyX's `SND_AUX_REVERBHI`. The gap to the next variable gave away two unused effect structs by the sum of their sizes. With the real variables MWCC makes the shared base pointer itself (`sound.c`).
- An argument that a caller masks (`clrlwi`) and mine did not, or the other way round, is the width of a local or a parameter: `u16 flags` in `hitMarkTask`, `u16` for the group in `sndLoadGroup`.
- The menus of the test programs start like `TestMenu` (`game/util.h`).
- What the memory card keeps is `SaveData` (`saveData`, `game/save_data.h`), complete: the options, four rankings of ten `RankEntry`, a `CharRecord` for each fighter, the play counts and the players' button settings. The title screen is `TitleWork` with an `OptionMenu` inside, the page with the button settings `PadPage` (`game/title.h`).
- Use a parameter itself, not a local copy of it, and a global array, not a local pointer to it: both fixed frames or registers in the menus. In `rankingInitTable` it was the other way round, so try both. An array of structs and a two-dimensional array also differ: `menuStorePage` matches with `((s16 (*)[9]) &rt[0x16])[i][n]`, not with a struct of nine values.
- An effect with a script is `FxOwner`, its threads are `FxScript` and its models `FxModel` (`game/fx_script.h`); every operation is `(FxOwner *obj, FxScript *script, u32 *p)`. It used private views of `Model`, `HSD_DObj` and the fighter before. A lens flare is `FxFlare` with `FxFlarePart`s, a picture that faces the camera `FxSprite` (`game/fx_trail.h`); the arguments of long effect commands are structs too (`FxTrailArgs`, `game/fx_ops.h`). The effect viewer's menus are in `game/fx_view.h`.
- A local array that looks too short (`f32 sp[2]` for a vector) means that a local too many was invented elsewhere: in `fxSendJointAlpha` it was a copy of an argument. `Vec` and `f32 [3]` still differ in the order of stores (`fxFlareGXProc`), so an array may stay where only it matches. A parameter that a loop changes may need a local copy (`fxViewPrintTObj`).
- The debug options are `DbgOptions` (`dbgOptions`, `game/dbg_menu.h`; `DBG_` flags), a loading request `FileReq`, a file in the ARAM `AramFile`, the memory card's task `McTask` and what it writes `CardHeader` and `McSaveSector`; a `.tpl` file is the SDK's `TEXPalette` (`game/mc_main.h`).
- A vector is the SDK's `Vec` and a matrix `Mtx` or `MtxPtr`: 25 files had their own copy of `Vec`, and replacing them changed nothing. Four floats are `Vec4` or `Quaternion`, and there the choice matters: `Vec4 *` helpers that take `(Vec4 *) &joint->quat` match in `boneRunCommands`, the same helpers with `Quaternion *` do not.
- A field that is tested with `cmplwi x,0` is a pointer or unsigned; with `(u32) field != 0` in the source, the field usually is a pointer (`CardHeader.banner`).
- A struct set field by field where the original has 8 bytes less frame than expected may be a call that MWCC inlined: `gameStart` calls `gameApplyDebugMenu`.
- The controllers are `PadLibData` and `HSD_PadData` (`sysdolphin/baselib/controller.h`), the video mode and its buffers `VideoConfig` (`game/dbg_menu.h`), what effects send to the camera and fighters `FxControl` (`game/fx_control.h`), a particle command file `PsCmdFile`, the files of a particle bank `ParticleFiles` and a model in a `.dat` file `ModelDesc` (`game/asset.h`), the class table `HSD_Hash`. `fightPrint` prints most fields of `FightWork` by name, so those names are original.
- Globals defined at the top of the file, before their first use, make MWCC address several of them from one shared base (`padAll` and `padStates`, `HSD_PadLibData` and the rumble tables). Defined further down, each gets its own address.
- Raw pointer arithmetic does not always become a field access one to one. If the function changes, try: one local pointer more or less (8 bytes of frame, `HSD_PadInit`); an explicit cast from `void *` (`_readTree`); `(&p->arr[i * 16])[j]` for a moving pointer (`cmdClear`); a cast to the type the field already has, `((BoneSlot *) model->bones)[n].rot[1]`, for `stfsx` (`scrOpBone`); one set of locals for two lists (`fxBoltRemoveBranch`); a `u16` local for a masked argument.
- Including a header is nearly free: of 517 unused declarations, types and `static inline`s, removing one (in `movie_audio.c`) changed the object. An `OK` with `ninja -k 0` can hide a file that no longer compiles: look for `FAILED`.
- What the leftover `pad` locals stood for (pass of 2026-12-25, 185 before, 95 after). Each of these takes frame space although it leaves no instruction, mostly 8 bytes. Look for them in this order:
  1. A parameter the function ignores. Take one only with evidence, because it fits almost any 8-byte `pad`: a caller that passes more arguments, or the type of a callback. `HSD_JObjWalkTree` calls `(HSD_JObj *, void *, s32)`, MusyX's stream callback has five parameters, a thread takes a `void *`.
  2. A loop that MWCC unrolled: a list of assignments to `x[0]`, `x[1]`, `x[2]`... (`gameClear`, `stageInit`, `nameEntryFinish`, `spriteCurSetUV`, `HSD_TExpTev`, `get_shape_vertex_xyz`).
  3. A `static inline`: its parameters and its result count. Look for a block repeated in the neighbours (`titleItemAt` and `barSetCmd` explained four functions at once), the header's getters (`HSD_GObjGetHSDObj`, `HSD_LObjGetNext`, `HSD_CObjGetViewingMtxPtrDirect`), allocations with their assert (`HSD_EnvelopeAlloc`), and `SeqPush`/`SeqPop` in the script engine.
  A lost parameter also hides behind *invented* locals, without any `pad`: 25 functions with `no parameter list` took their callers' arguments on 2026-12-26 once a surplus local was gone. In order of success: a constant or a value used once kept in a variable (`zero`, `one`, `t = 1.0f`); an unused array that was really a `pad`; an invented small inline written out (`lightNew`, `getEntries`, `tbl_sin`); a pointer to a field; a local for an element read once. `cpuDebugMenuRun`, `lightCreate*` and `viewSpeedTest` (its `pad`) became ordinary code this way. An expression `x++` of a value behind a pointer takes 4 bytes of frame.
  4. A local pointer to a global that is used through it: `GSt *g = &gameWork;`. One that is never used fits as well, but proves nothing.
- `volatile f32 y` was a private copy of `sqrtf` or `fabsf`: include `math.h` and pass `sqrtf(...)` directly as the argument; assigning it to a local first adds a branch. `*(u32 *) &y &= 0x7FFFFFFF` is the other absolute value (`gen_fabsf`, `fabs_bits`), used directly in the condition. `atan2f` in `math.h` is a `GUESS`.
- `t = x; x = t + 1; f(0, t);` was `x++; f(0);`: the decompiler took the old value left in a register for an argument. A call without an argument, after a call or an assignment, usually passes that result (`HSD_LObjSetupInit(HSD_CObjGetCurrent())`).
- Raw writes to `0xCC008000` are the inlines of `GXVert.h`. The inlines of `jobj.h`, `dobj.h`, `lobj.h`, `cobj.h`, `gobj.h` and `object.h` are in the headers now. Two of them keep the `if (!x) { __assert(...); }` form, because `HSD_ASSERT` changes their callers.

Lessons of 2026-12-26:
- The labels in the debug prints are the programmers' own words. `texPrintInfo` prints "palnum" and "palflag" for a texture header; sysdolphin's copy of that struct had `palnum` on the flag. `docs/struct_fields.tsv` quotes the labels of fighters, players, sprites and the fight. Compare label and field when you name something.
- A cast at a call hides the real prototype. Drop `(s32)` first: a float passed straight to a `s16` or `u16` parameter has no extra `extsh` or `clrlwi`. A `clrlwi` both at the call and in the function: the parameter is 32 bits wide and both sides cast (`audioStopSound`).
- An extra argument in one caller only is usually a register left over from before (`editClear`, `camFreeAll`). `f() {` or a `(void)` header whose callers pass something hides a lost, unused parameter.
- Integers that hold addresses came from the decompiler. Retype the whole chain of calls at once.
- `if ((x = f()) == NULL)` and an assignment before the `if` differ. So do `(s32) blk == -1` and `blk == (void *) -1`.
- Local arrays of bytes, words or floats passed with a cast are SDK objects: `Mtx`, `GXTexObj`, `GXTlutObj`, `GXLightObj`, `DVDFileInfo`, `OSMessage`, `ARQRequest`. All matched with the real type.
- Most `f32 [3]` match as `Vec`, but not all; 75 `f32 *` parameters were tried as `Vec *` and none got better. The cast in `(Vec *) &v` of a `Vec` is not always without effect (`fx_trail.c`): keep it.
- A base pointer used past the end of its variable hides the next variable.
- Decompiled arithmetic: `(u32)(x + 0x10000) == 0xFFFF` is `x == 0xFFFFFFFF`; `x - 5 <= 1U` is `x == 5 || x == 6` (but the range test of the palette formats in `txgRelocate` and `psInitDataBankLocate` is real); `__cvt_fp2unsigned(t)` is `(u32) t`; `*(u32 *) 0x800000F8 / 4` is `OS_TIMER_CLOCK`; `(m ^ b) - m` is `__abs(b)`. `((x) << 16) >> 16` is real, `(s16)` gives another instruction.
- Odd double constants are products: `0.010000000149011612` is `0.1f * 0.1`, `0.7853981633974483` is `M_PI / 4.0`.
- Frame space without an instruction: a helper that returns a value takes 4 bytes for each use, one that returns a joint's matrix 12 (`getObjMtx` in `stage.c`), one that changes its pointer parameter 4. Too much space can come from locals: with the expressions written as arguments `viewDrawJoint` needs none. Look for hidden padding too: locals nothing uses and arrays of one element.
- Declarations against inlining that all cross one line of a file mark a boundary between two files (`hvqm_decode.c`, `hvqm_player.c`).
- `.bss` globals lie in the order of their first use, so a dropped function may need a stand-in for that alone (`removeMenuRow`).

## 7. Pitfalls

| ID | Pitfall | Mitigation |
|---|---|---|
| P1 | A whole-word rename also hits fields, parameters and locals | read the diff |
| P2 | Renaming a symbol listed under `force_active` in `config.yml` drops it at link (the list is empty today) | change both |
| P3 | `extern u8 x[];` and `extern u8 x[4];` compile differently (8 bytes or less goes through r13/r2) | copy type and size from the definition |
| P4 | A missing prototype passes `float` as `double` and passes silently | also compile with `-requireprotos` |
| P5 | `const` and `volatile` change code | test each |
| P6 | `.bss` order follows definition and first use | do not reorder globals |
| P7 | Two files with the same static name | `scope:local` in `symbols.txt` |
| P8 | Unused functions the linker dropped still leave strings and `extab` entries | keep a stand-in body, with a comment |
| P9 | `@N` labels renumber when a function changes | compare code, not labels |
| P10 | Giving a pointer a type rescales its arithmetic: `p + N` becomes N elements | `(u8 *)p + N`, or use the field |
| P11 | MWCC ignores unknown `-opt` options silently | show that removing a flag changes the object |
| P12 | Equal size is not identity | check body and callers before naming |
| P13 | wibo opens files case-insensitively | after a case-only rename, delete the old object |
| P14 | decomp.wtf matches its rows by unit and symbol. A function renamed in `symbols.txt` gets a new row and its old row stays as `nosource` if it has attempts, so "Check again" shows too many functions | right after a rename lands and builds, before "Check again": agents stopped, no claims, back up `~/Decomp/.decomp/decomp.db` under a new name, then in one transaction update `name`, `unit`, `meta.symbol`, `meta.source` and the names inside `best_source`/`matched_source` of the existing rows, found by `vram`. Check that rows equal the report's functions and that attempts and notes are unchanged. Done 2026-12-24 for 1,015 names. If the duplicates already exist, move `attempts`, `notes` and the attempt count to the new row and delete the old one (692 rows, same day) |
| P15 | A file in the wrong library of `configure.py` still builds, with another compiler: `mtlr`/`addi r1` order changes in every framed function | after moving a file, check its library |

## 8. Measurement

```sh
# pasted externs / pragmas by kind / decompiler macros / unknown labels
grep -rhE '^\s*extern\b' src | wc -l
grep -rhoE '#pragma\s+\w+(\s+\w+)?' src | sort | uniq -c | sort -rn
grep -rhoE 'M2C_(FIELD|ERROR|UNK)' src | wc -l
grep -rhoE '\blbl_[0-9A-F]{8}\b' src | sort -u | wc -l
# guesses / files without an original name
grep -rn GUESS src | wc -l
grep -c GUESS docs/game_files.tsv
```
2026-12-26: all 3,935 functions and 316 units match and link, code 100%, data 100% linked (99.27% by objdiff, §5). 73 externs (24 in the game and sysdolphin), 20 pragma lines, no `M2C_*` uses, 47 different `lbl_` names, 24 `pad` locals with `cause unknown` (`git grep "cause unknown"`), 3 declarations with `no parameter list`, 84 of 92 game files with a guessed name. Before the cleanup: 10,691 externs, 1,502 pragma lines, 282 `M2C_*`, 185 `pad` locals.

## 9. After 100%

Started on 2026-12-25. Done by 2026-12-26: headers and `extern`s, one struct per object, the host I/O sources, the data sections, raw offsets, `M2C_*`, pragmas, `volatile`, file names, names of locals and parameters. What is left, and why:
- Externs in the game and sysdolphin: 18 are the tables of `test_modes.c` that refer to each other; the others keep MWCC from expanding a function. 22 of those in the libraries are in `MSL/math.c`.
- About 190 lines look like raw offsets on purpose: operands in the words of a script (`fx_script.c`, `obj2d.c`, `scr_op_sys.c`, `scr_op_file.c`, `fx_ops.c`, `scr_op_draw.c`), vertex data and display lists whose format is known only at run time (`pobj.c`, `psdisp.c`, `ochi_put.c`, `d_put.c`), and the SDK's own (`GXLight.c`, `OSFont.c`, MetroTRK).
- 24 `pad` locals. Any small helper fits a gap of 8 bytes, so do not invent one: take it only if neighbours use the same helper or it exists in a header.
- Numbered fields that are only ever cleared, or only read by scripts.

decomp.wtf's copies of the functions predate the headers: resync before using it on them (§1). Its rows have the current names and units (P14).

Clean up in GDL's order, one kind of change at a time, checking `OK` each time: headers and `extern`s → partial structs → raw offsets and `M2C_*` → names → pragmas (delete, then lift to flags, then rework) → padding → `volatile`. Procedures and lessons for each: §4 of `../gauntlet-dark-legacy-gune5d/AGENTS.md`.
