# MusyX in this game

The sound library (`src/musyx/runtime`, `include/musyx`, `0x8011E9C0–0x801391C8`) is the public MusyX source:
[AxioDL/musyx](https://github.com/AxioDL/musyx), commit `465f76c42191bdb6a73d61212759b4fa3c64da08`, licence CC0 1.0.
It was imported on 24 December 2026. All 26 files with source are linked and reproduce the original bytes, code and data.

The public source covers many versions with `#if MUSY_VERSION`. Only the branches this game needs were kept;
debug code (`_DEBUG`, `MUSY_BUILD_DEBUG`, the assertions) stays in, switched off. To compare with another version, read
the public source.

## Which version

MusyX 1.5 Patch 1 (1.5.1), plus some changes the public source lists under Patch 2 and 3. No single version of the
public source matches every function. Compiler: GC/1.2.5 with `-fp_contract off` and `-Cpp_exceptions on`.

| Form | Where |
|---|---|
| as in 1.5.1 or earlier | 4 studios; `InitStream` and `HandleStream` without a check for zero; `mcmdScaleVolume` shifts by 7; `sAddr` in `SYNTH_VOICE`; `synthActivateStudio` enables interrupts before `hwActivateStudio` |
| as in Patch 2 or 3 | `HandleJobQueue` skips blocked voices; `synthKillVoicesByMacroReferences`; `volPosOff` in `SND_LISTENER`; silent start in `s3dHandle`; partial stream flush; upload functions with callback and user value; the message callback returns `u32`; `dspMixerCycles` has 32 constant entries; `HandleDepopVoice` |
| in no public version | see below |

## Written for this game

These parts match, but their exact wording is ours:

- `hw_aramdma.c`: one queue of 16 transfers, each with its own callback.
- `hw_dspctrl.c`, `salBuildCommandList`: volume ramps of the second auxiliary bus, for both studio types. The unused
  local `u8 i` takes stack space.
- `synth.c`: `synthITDDefault` is defined after the other small variables; the order of the variables shows it.

## Not included

- The DSP microcode (`dspSlave` in `dsp_import.c`). It is binary data, so the build takes it from your own copy of the
  game (`extract:` in `config.yml`) and the source file only includes it.
- The PC backend, the debugger, the chorus and cheap reverb effects, and the virtual samples of later versions.
