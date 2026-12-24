# AGENTS.md: Bloody Roar: Primal Fury (GC, GBLE52) matching decompilation

Operating manual for AI agents. Human version, with the reasoning: `docs/HANDBOOK.md`.
Rules and lessons come from the finished Gauntlet Dark Legacy project (`../gauntlet-dark-legacy-gune5d`, "GDL" below), adapted: GDL is 100% linked and is being cleaned up; this project is still matching. Facts about this game were measured on 2026-12-24 unless marked otherwise. Counts go stale: recompute with §8.

## 0. Invariants

| ID | Rule |
|---|---|
| I1 | After a change, `ninja` must print `build/GBLE52/main.dol: OK`. Rework or revert anything that prints `FAILED`. |
| I2 | **I1 is not enough here.** A `NonMatching` unit is linked from the original object, so `OK` says nothing about its source. For those units, also check that no function's match percentage in objdiff dropped. |
| I2b | **100% in objdiff is not enough either.** It does not compare the values of constants, the contents of jump tables or which function a relocation names. The import found a matched `GXInitLightSpot` with every `case` off by one, and a matched `GXInitLightDistAttn` with `2.0f` for `0.5f`. Check literals and `case` values against the data; only linking the unit (`Matching`) proves it. A scan of all 2,987 matched functions on 2026-12-24 found 23 like this (14 with wrong `case` labels, 7 with a wrong constant, 2 naming the wrong string); they are fixed, but new matches can bring new ones. Run `python tools/check_matches.py [unit or function]` after `ninja` and a fresh report: it compares all of these and exits 1 on a difference. |
| I3 | Never commit `orig/`, `build/`, the DOL, disc images or extracted assets. Never publish them or upload them to a service. |
| I4 | Keep `config/GBLE52/symbols.txt`, `config/GBLE52/splits.txt`, `configure.py` and the source consistent, in the same commit. |
| I5 | An honest `fn_XXXXXXXX`, `lbl_XXXXXXXX` or `unkXX` beats a name without evidence. |
| I6 | Mark a reconstruction that matches but is not proven with `GUESS` in a comment. |
| I7 | One logical change per commit. For a name, the message states the evidence. |
| I8 | Do not commit `.decomp.wtf.json`, `.decomp-wtf/` or any agent configuration (they hold local paths and tokens). |
| I9 | Matching is the goal, plausible source is the tiebreaker: between two forms that match, keep the one a programmer would have written. |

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
| Small data | r13 = `0x80205860`, r2 = `0x80208100` |

## 3. Code map

| .text range | Content | Compiler | Evidence |
|---|---|---|---|
| `0x80006680–0x800EBEF4` | game (Hudson/Eighting), 72 units listed in `docs/game_files.tsv`; `main` is at `0x8005A7A4` | GC/1.2.5 | same epilogue mix as GDL's 1.2.5 game code (80% / 20%); assert strings name eight of the files (§5 S3) |
| `0x800EBEF4–0x800F06AC` | Metrowerks runtime and MSL: `src/Runtime*`, `src/MSL` | GC/1.2.5, `cflags_runtime` | functions identical to GDL's |
| `0x800F06AC–0x800F10D0` | MSL float math: `powf` and tables (`GUESS`), `src/auto/text_800F06AC.c` | GC/1.2.5 | between `trigf.c` and MetroTRK |
| `0x800F10D0–0x800F5998` | MetroTRK: `src/TRK_MINNOW_DOLPHIN` | GC/1.1p1, `cflags_trk` | functions identical to GDL's |
| `0x800F5998–0x8011E9C0` | Dolphin SDK: `src/dolphin`. No AX found | GC/1.2.5n, `cflags_dolphin` (`-fp_contract off`); SI/EXI `cflags_inline1` | functions identical to GDL's; `GXPixel.c` and `mtx.c` need `-fp_contract off`, nothing needs it on |
| `0x801125C4–0x80116B30` | 66 functions inside the SDK range, not identified: `src/auto/text_801125C4.c` | GC/1.2.5n | most improved or matched with this version |
| `0x8011EB90–0x801391C8` | sound driver, probably MusyX (`GUESS`) | GC/1.2.5, `cflags_sound` (`-Cpp_exceptions on`) | every framed function has an `extab` entry; with the flag 130+ units link byte for byte, without it none that has `extab` does |
| `0x801391C8–0x801710F0` | HAL sysdolphin (`HSD_*`), as in Super Smash Bros. Melee: 54 units listed in `docs/sysdolphin_files.tsv` | GC/1.2.5 | assert file names (`jobj.c`, `gobjproc.c`, ...); nine units link byte for byte with it, mixed epilogues rule out 1.2.5n |
| `0x801710F0–0x8017882C` | video decoder, probably HVQM4 (`GUESS`): `src/auto/text_801710F0.c` | GC/1.2.5 likely | bit readers, own `.bss`, no sysdolphin calls; only `exhvqm4read.c` calls it |

`configure.py` has one library per row above; the game and sysdolphin units share the `game` library (GC/1.2.5, `cflags_base`).

`docs/library_functions.tsv` maps 1,152 functions to library names and files. Column `evidence`:
- `code`: same instructions as a matched GDL function, relocations ignored. These are imported now.
- `size-run`: part of a run of at least 3 functions with the same sizes, in the same order, as Melee's sysdolphin. A candidate only; check the body before renaming (I5).

Where an assert string names a function's file, it agrees with the table in 113 of 114 cases. The exception: `0x800C5158` is GDL's `UnpackTexPalette` (`gc/texPalette.c`), but here it was compiled as part of `mc_main.c`.

## 4. Matching

### 4.1 Before writing C
1. Look the address up in `docs/library_functions.tsv`. If it is `code`, it is already imported at `src/<library_file>`; do not re-derive it.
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

## 5. Structural tasks (fleet stopped)

| ID | Task | Done when |
|---|---|---|
| S1 | Library compilers | done 2026-12-24 for runtime, MSL, MetroTRK, SDK, sound driver and sysdolphin; open: the video decoder |
| S2 | Import libraries | done 2026-12-24 for all `code` rows. Open: the units in `src/auto/` between `0x800EBEF4` and `0x8011EB90` (below) |
| S3 | Split the game and sysdolphin | done 2026-12-24 as far as the evidence goes (below) |
| S4 | Leave `src/auto/` | every unit has a path from §6 |

**S1/S2 result.** 2,456 → 2,985 functions and 491,884 → 626,212 bytes matched; 289 of 438 units linked from source. 1.2.5n was chosen because all 451 framed SDK functions checked have its `mtlr`/`addi r1` order.

**S2 leftovers**, with their real file where known:

| Unit | What it is |
|---|---|
| `text_800EF3C4`, `text_800EFEBC` | `__ieee754_pow` (99.6%), `pow` |
| `text_800F8EF4`, `text_800F91F4` | with `dolphin/os/OSFont.c` they are one file, `OSFont.c` (`0x800F8EF4–0x800F9EAC`) |
| `text_800FA72C` | `OSMessage.c`; only `OSInitMessageQueue` is left (99.5%) |
| `text_8011A428`, `text_8011AD30` | the start of `GXLighting.c` and `GXTexture.c`; matched and linked, still with raw offsets |
| `text_8011D704` | `GXStubs.c` (`__GXSetRange`) and `GXDisplayList.c` |
| in imported files | `DBQueryData`, `OSCheckActiveThreads`, `VIGetNextField`, `PSVECDistance`, `__GXSaveCPUFifoAux`, `GXSetTexCopyDst`, `GXProject`: written for this game, 91–99.99% |

To link a finished unit: `Matching` in `configure.py`, then `ninja` must print `OK`. An imported file may hold functions this game lacks; the linker drops them.

**Sound driver boundaries.** Units that load the same `.sdata2` constant belong to one file, for example `text_8012DEF4`/`8012E234`, `8012E324`/`8012E614`, `80132C10`/`80132CD4`/`801330B0`. Those units match but cannot link until they are merged and given their `.sdata2` range.

**S3 result, game.** `text_80006680.c` became 72 units. The constant pools require at least 71 boundaries and nothing contradicts them. `docs/game_files.tsv` has one row per unit; `start_choices` is how many start positions the evidence allows (1 = exact, `earliest_start`/`latest_start` give the range). Only 7 of the 71 starts are exact; the others were placed where the fewest shared variables and local calls cross.
- Move a boundary, or split further, when new evidence says so: change `splits.txt` (with its `.sdata2` range), the source and the table together. A unit may still hold more than one original file.
- Named by asserts: `src/game/` `gl_tex.c`, `gl_shad.c`, `ochi_put.c`, `d_put.c`, `mc_main.c`, `saho_par.c`, `eft_main.c`, `exhvqm4read.c`. The rest are `src/auto/text_<start>.c`.
- Each unit has its `.sdata2` range. `.data`, `.sdata`, `.rodata` and `.bss` are not divided yet; a unit that emits its own jump table or strings needs its range before it can link (`text_8000E92C.c` shows how).
- `#pragma X reset` undoes only the last setting of X, not all of them. Settings leaked through the old file this way; removing them raised 91 functions.
- `fn_80023E8C` is inlined into another unit (`text_8003D61C.c` has a copy, marked `GUESS`), so it probably came from a header.

**S3 result, sysdolphin.** `text_801391C8.c` became 55 units (`docs/sysdolphin_files.tsv`): 39 named by asserts, 10 by function sizes that match Melee's (marked `GUESS` in the file), 6 unnamed. The names and the constant pools are independent and never contradict each other. Of the 54 starts, 26 are exact and the rest have 2 to 9 choices, except three with `content` evidence only, placed by what the code does: `0x8016155C` (assert and panic code), `0x801616E4` and `0x801710F0`.
- Library names in `library_functions.tsv` are not applied to the functions yet. Renaming them needs P14.

**S3 evidence for boundaries**, strongest first:
1. Assert file names (`__FILE__`) and the functions using them. Game: `gl_tex.c`, `gl_shad.c` (`0x8001AF94`), `ochi_put.c`, `d_put.c` (`0x800A497C`), `mc_main.c` (`0x800C5158`), `saho_par.c`, `eft_main.c` (`0x800C9E4C`), `exhvqm4read.c` (`0x800EB2C0`). sysdolphin has 40.
2. Header assert strings (`jobj.h`, `objalloc.h`, `shadow.h`): each file that inlines from the header gets its own copy, so each copy is a different file.
3. Literal pools: a constant repeated in `.sdata2` means a new file. Within a file each value appears once.
4. `.data`, `.sdata`, `.bss` and `extab` run in the same file order as `.text`.
End each section where its data ends, not at the next unit's alignment.

sysdolphin source: doldecomp/melee publishes matching source for this library, but no licence was found in it. Use it as a reference for names and boundaries; ask the user before copying source. It builds sysdolphin with 1.2.5n; this game's copy does not look like that, and it may be another library version.

## 6. Target layout

| Path | Content |
|---|---|
| `src/game/<file>.c` | game files under their original names where asserts give them, else a descriptive name marked `GUESS` |
| `src/sysdolphin/baselib/` | HAL sysdolphin, original file names |
| `src/dolphin/`, `src/MSL/`, `src/Runtime*/`, `src/TRK_MINNOW_DOLPHIN/` | libraries, same paths as GDL |
| `include/<same path>.h` | one header per game file: prototypes, sized globals, its own structs |
| `include/dolphin/`, `include/*.h` | SDK and C library headers, from GDL |
| `src/auto/` | not yet identified; should only shrink |

Headers from the start: GDL had to remove 4,987 pasted `extern` lines, and this project already has twice as many. In a split unit, declare another file's symbol by including its header, with the exact type and array size of the definition. Define each struct once, in the header of the file that creates the objects. No new inline bodies in shared headers unless the original had them there.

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
| P14 | Renaming a function in `symbols.txt` leaves its old row in decomp.wtf's database (status `nosource`, same `vram`) if it has attempts, so "Check again" shows too many functions. Moving it to another file does not | with no claims open: back up `~/Decomp/.decomp/decomp.db`, then in one transaction move `attempts`, `notes` and the attempt count to the row with the new name and delete the old row. Done 2026-12-24 for 692 rows; the total must equal the report's |

## 8. Measurement

```sh
# pasted externs / pragmas by kind / decompiler macros / unknown labels
grep -rhE '^\s*extern\b' src | wc -l
grep -rhoE '#pragma\s+\w+(\s+\w+)?' src | sort | uniq -c | sort -rn
grep -rhoE 'M2C_(FIELD|ERROR|UNK)' src | wc -l
grep -rhoE '\blbl_[0-9A-F]{8}\b' src | sort -u | wc -l
# guesses / units not yet identified
grep -rn GUESS src | wc -l
ls src/auto | wc -l
```
After both splits, 2026-12-24: 10,405 externs (each new unit repeats the ones it needs), 1,709 pragma lines by the command above (1,214 of them came with the MetroTRK source), 1,734 `M2C_*` uses, 17 `GUESS`, 358 units in `src/auto`; 2,987 of 3,938 functions and 41.1% of code matched, 12.9% linked (299 of 564 units). Left: 609 game functions, 195 sysdolphin and later, 101 sound driver, 46 in the library range.

## 9. After 100%

Clean up in GDL's order, one kind of change at a time, checking `OK` each time: headers and `extern`s → partial structs → raw offsets and `M2C_*` → names → pragmas (delete, then lift to flags, then rework) → padding → `volatile`. Procedures and lessons for each: §4 of `../gauntlet-dark-legacy-gune5d/AGENTS.md`.
