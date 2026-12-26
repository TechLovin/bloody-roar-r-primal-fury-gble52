#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GBLE52",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags (runtime and C library), as in Gauntlet Dark Legacy
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-common off",
    "-inline auto",
]

# Runtime C++ exception support (ExceptionPPC.cpp)
cflags_runtime_eh = [
    *cflags_runtime,
    "-Cpp_exceptions on",
    "-RTTI on",
    "-str reuse,nopool",
]

# MetroTRK debugger stub: no automatic inlining
cflags_trk = [
    *[f for f in cflags_base if f != "-inline auto"],
    "-use_lmw_stmw on",
    "-rostr",
    "-common off",
    "-char signed",
    "-pool off",
    "-sdata 0",
    "-sdata2 0",
]

# Dolphin SDK. No fused multiply-add: GXPixel.c and mtx.c need it off, no file needs it on.
cflags_dolphin = ["-fp_contract off" if f == "-fp_contract on" else f for f in cflags_base]

# MusyX 1.5 Patch 1; like the SDK, no fused multiply-add
cflags_sound = ["-Cpp_exceptions on" if f == "-Cpp_exceptions off" else f for f in cflags_dolphin]

# SDK files built with only one level of inlining (SI, EXI)
cflags_inline1 = ["-inline auto,level=1" if f == "-inline auto" else f for f in cflags_dolphin]

# extra_cflags=["-inline noauto"] below: files built without automatic inlining. They call small functions of
# their own that MWCC would expand; what is expanded in them is `static inline`.

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/1.2.5"
config.shift_jis = False


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_dolphin,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "game",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "auto/text_80006680.c"),
            Object(Matching, "auto/text_80006718.c"),
            Object(Matching, "auto/text_8000709C.c"),
            Object(Matching, "auto/text_80007778.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_800086DC.c"),
            Object(Matching, "auto/text_8000984C.c"),
            Object(Matching, "auto/text_8000A300.c"),
            Object(Matching, "auto/text_8000B108.c"),
            Object(Matching, "auto/text_8000B850.c"),
            Object(Matching, "auto/text_8000C1BC.c"),
            Object(Matching, "auto/text_8000C85C.c"),
            Object(Matching, "auto/text_8000D294.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_8000DDBC.c"),
            Object(Matching, "auto/text_8000E92C.c"),
            Object(Matching, "auto/text_8000EBC4.c"),
            Object(Matching, "auto/text_80010120.c"),
            Object(Matching, "auto/text_80013358.c"),
            Object(Matching, "auto/text_80013C70.c"),
            Object(Matching, "auto/text_80013F24.c"),
            Object(Matching, "auto/text_80016DE4.c"),
            Object(Matching, "auto/text_80017E34.c"),
            Object(Matching, "game/gl_tex.c"),
            Object(Matching, "game/gl_shad.c"),
            Object(Matching, "auto/text_8001BE98.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_8001E430.c"),
            Object(Matching, "auto/text_8001EADC.c"),
            Object(Matching, "auto/text_80021D60.c"),
            Object(Matching, "auto/text_800225B0.c"),
            Object(Matching, "auto/text_80022DCC.c"),
            Object(Matching, "auto/text_80022F58.c"),
            Object(Matching, "auto/text_80026218.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_8002A980.c"),
            Object(Matching, "auto/text_8002BAB4.c"),
            Object(Matching, "auto/text_8002E124.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_8002FD08.c"),
            Object(Matching, "auto/text_800315DC.c"),
            Object(Matching, "auto/text_80036294.c"),
            Object(Matching, "auto/text_80036D40.c"),
            Object(Matching, "auto/text_800393D8.c"),
            Object(Matching, "auto/text_8003A81C.c"),
            Object(Matching, "auto/text_8003B800.c"),
            Object(Matching, "auto/text_8003CC08.c"),
            Object(Matching, "auto/text_8003DD68.c"),
            Object(Matching, "auto/text_800415EC.c"),
            Object(Matching, "auto/text_80041CD8.c"),
            Object(Matching, "auto/text_80042844.c"),
            Object(Matching, "auto/text_80046AE8.c"),
            Object(Matching, "auto/text_80048C78.c"),
            Object(Matching, "auto/text_8004A0F4.c"),
            Object(Matching, "auto/text_8004A6F8.c"),
            Object(Matching, "auto/text_8004FA64.c"),
            Object(Matching, "auto/text_80051E30.c"),
            Object(Matching, "auto/text_8005A654.c"),
            Object(Matching, "auto/text_8005A7A4.c"),
            Object(Matching, "auto/text_8005AD58.c"),
            Object(Matching, "auto/text_8005C244.c"),
            Object(Matching, "auto/text_8006BDA8.c"),
            Object(Matching, "auto/text_8006BEF8.c"),
            Object(Matching, "auto/text_8006D608.c"),
            Object(Matching, "auto/text_80072544.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_80076B40.c"),
            Object(Matching, "auto/text_80077A1C.c"),
            Object(Matching, "auto/text_80078A50.c"),
            Object(Matching, "auto/text_8007C6D4.c"),
            Object(Matching, "auto/text_800813F0.c"),
            Object(Matching, "auto/text_800876F8.c"),
            Object(Matching, "auto/text_80087A28.c"),
            Object(Matching, "auto/text_80089318.c"),
            Object(Matching, "auto/text_8008B190.c"),
            Object(Matching, "auto/text_8008DFB4.c"),
            Object(Matching, "auto/text_8008FAB4.c"),
            Object(Matching, "game/ochi_put.c"),
            Object(Matching, "auto/text_80096184.c"),
            Object(Matching, "auto/text_80096D34.c"),
            Object(Matching, "game/d_put.c"),
            Object(Matching, "auto/text_800B083C.c"),
            Object(Matching, "auto/text_800B3848.c"),
            Object(Matching, "auto/text_800BBB4C.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "game/mc_main.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_800C5380.c"),
            Object(Matching, "auto/text_800C8E70.c"),
            Object(Matching, "game/saho_par.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "game/eft_main.c"),
            Object(Matching, "auto/text_800CA500.c"),
            Object(Matching, "auto/text_800D8B2C.c"),
            Object(Matching, "auto/text_800DB7BC.c"),
            Object(Matching, "auto/text_800E4388.c"),
            Object(Matching, "auto/text_800E7A18.c"),
            Object(Matching, "auto/text_800E8D34.c"),
            Object(Matching, "game/hvqm_decode.c"),
            Object(Matching, "game/hvqm_player.c"),
            Object(Matching, "game/exhvqm4read.c"),
            Object(Matching, "sysdolphin/baselib/dobj.c"),
            Object(Matching, "sysdolphin/baselib/tobj.c"),
            Object(Matching, "sysdolphin/baselib/state.c"),
            Object(Matching, "sysdolphin/baselib/tev.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "sysdolphin/baselib/mobj.c"),
            Object(Matching, "sysdolphin/baselib/aobj.c"),
            Object(Matching, "sysdolphin/baselib/lobj.c"),
            Object(Matching, "sysdolphin/baselib/cobj.c"),
            Object(Matching, "sysdolphin/baselib/fobj.c"),
            Object(Matching, "sysdolphin/baselib/pobj.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "sysdolphin/baselib/jobj.c"),
            Object(Matching, "sysdolphin/baselib/displayfunc.c"),
            Object(Matching, "sysdolphin/baselib/initialize.c"),
            Object(Matching, "sysdolphin/baselib/video.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "sysdolphin/baselib/controller.c"),
            Object(Matching, "sysdolphin/baselib/rumble.c"),
            Object(Matching, "sysdolphin/baselib/spline.c"),
            Object(Matching, "sysdolphin/baselib/mtx.c"),
            Object(Matching, "sysdolphin/baselib/util.c"),
            Object(Matching, "sysdolphin/baselib/objalloc.c"),
            Object(Matching, "sysdolphin/baselib/robj.c"),
            Object(Matching, "sysdolphin/baselib/id.c"),
            Object(Matching, "sysdolphin/baselib/wobj.c"),
            Object(Matching, "sysdolphin/baselib/fog.c"),
            Object(Matching, "sysdolphin/baselib/perf.c"),
            Object(Matching, "sysdolphin/baselib/list.c"),
            Object(Matching, "sysdolphin/baselib/object.c"),
            Object(Matching, "sysdolphin/baselib/memory.c"),
            Object(Matching, "sysdolphin/baselib/shadow.c"),
            Object(Matching, "sysdolphin/baselib/archive.c"),
            Object(Matching, "sysdolphin/baselib/random.c"),
            Object(Matching, "sysdolphin/baselib/bytecode.c"),
            Object(Matching, "sysdolphin/baselib/class.c"),
            Object(Matching, "sysdolphin/baselib/hash.c"),
            Object(Matching, "sysdolphin/baselib/texp.c"),
            Object(Matching, "sysdolphin/baselib/texpdag.c"),
            Object(Matching, "sysdolphin/baselib/debug.c"),
            Object(Matching, "sysdolphin/baselib/audio.c"),
            Object(Matching, "sysdolphin/baselib/gobjproc.c"),
            Object(Matching, "sysdolphin/baselib/gobjplink.c"),
            Object(Matching, "sysdolphin/baselib/gobjgxlink.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "sysdolphin/baselib/gobjobject.c"),
            Object(Matching, "sysdolphin/baselib/gobjuserdata.c"),
            Object(Matching, "sysdolphin/baselib/gobj.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "auto/text_80163B40.c"),
            Object(Matching, "auto/text_80164754.c"),
            Object(Matching, "auto/text_80164C90.c"),
            Object(Matching, "sysdolphin/baselib/particle.c"),
            Object(Matching, "sysdolphin/baselib/psinterpret.c"),
            Object(Matching, "sysdolphin/baselib/generator.c"),
            Object(Matching, "sysdolphin/baselib/psdisp.c"),
            Object(Matching, "sysdolphin/baselib/psdisptev.c"),
            Object(Matching, "sysdolphin/baselib/psappsrt.c"),
            Object(Matching, "sysdolphin/baselib/pslist.c"),
            Object(Matching, "auto/text_801710F0.c", mw_version="GC/1.2.5n"),
            Object(Matching, "auto/text_80178410.c", mw_version="GC/1.2.5n"),
        ],
    },
    {
        "lib": "Runtime",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_runtime,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "Runtime/__mem.c", cflags=cflags_base),
            Object(Matching, "Runtime.PPCEABI.H/__va_arg.c"),
            Object(Matching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(Matching, "Runtime.PPCEABI.H/ExceptionPPC.cpp", cflags=cflags_runtime_eh),
            Object(Matching, "Runtime.PPCEABI.H/runtime.c"),
            Object(Matching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
    {
        "lib": "TRK_MINNOW_DOLPHIN",
        "mw_version": "GC/1.1p1",
        "cflags": cflags_trk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/__exception.s"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mainloop.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubevent.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubinit.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/msg.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/msgbuf.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/serpoll.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/usr_put.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/dispatch.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/msghndlr.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/support.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mutex_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/notify.c", extra_cflags=["-use_lmw_stmw off"]),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/flush_cache.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mem_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/targimpl.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/mpc_7xx_603e.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/main_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_glue.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/targcont.c"),
        ],
    },
    DolphinLib(
        "dolphin_os",
        [
            Object(Matching, "dolphin/os/__start.c"),
            Object(Matching, "dolphin/os/OS.c"),
            Object(Matching, "dolphin/os/OSAlarm.c"),
            Object(Matching, "dolphin/os/OSAlloc.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(Matching, "dolphin/os/OSContext.c"),
            Object(Matching, "dolphin/os/OSError.c"),
            Object(Matching, "dolphin/os/OSFont.c"),
            Object(Matching, "dolphin/os/OSInterrupt.c"),
            Object(Matching, "dolphin/os/OSLink.c"),
            Object(Matching, "dolphin/os/OSMemory.c"),
            Object(Matching, "dolphin/os/OSMutex.c"),
            Object(Matching, "dolphin/os/OSReboot.c"),
            Object(Matching, "dolphin/os/OSReset.c"),
            Object(Matching, "dolphin/os/OSResetSW.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(Matching, "dolphin/os/OSSync.c"),
            Object(Matching, "dolphin/os/OSThread.c"),
            Object(Matching, "dolphin/os/OSTime.c"),
            Object(Matching, "dolphin/os/__ppc_eabi_init.c"),
        ],
    ),
    {
        "lib": "MSL",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_runtime,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "MSL/abort_exit.c"),
            Object(Matching, "MSL/ansi_files.c"),
            Object(Matching, "MSL/ansi_fp.c"),
            Object(Matching, "MSL/buffer_io.c", extra_cflags=["-inline deferred"]),
            Object(Matching, "MSL/critical_regions.c"),
            Object(Matching, "MSL/ctype.c"),
            Object(Matching, "MSL/direct_io.c"),
            Object(Matching, "MSL/errno.c"),
            Object(Matching, "MSL/mbstring.c"),
            Object(Matching, "MSL/mem.c"),
            Object(Matching, "MSL/mem_funcs.c", extra_cflags=["-inline deferred"]),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/printf.c", extra_cflags=["-inline deferred"]),
            Object(Matching, "MSL/rand.c"),
            Object(Matching, "MSL/strfind.c"),
            Object(Matching, "MSL/string.c"),
            Object(Matching, "MSL/uart_console_io.c", extra_cflags=["-inline deferred"]),
            Object(Matching, "MSL/wchar_io.c"),
            Object(Matching, "MSL/w_fabs.c"),
            Object(Matching, "MSL/e_pow.c"),
            Object(Matching, "MSL/s_ldexp.c"),
            Object(Matching, "MSL/s_fpclassify.c"),
            Object(Matching, "MSL/s_copysign.c"),
            Object(Matching, "MSL/s_frexp.c"),
            Object(Matching, "MSL/s_scalbn.c"),
            Object(Matching, "MSL/w_pow.c"),
            Object(Matching, "MSL/atanf.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "MSL/trigf.c"),
            Object(Matching, "MSL/math.c"),
            Object(Matching, "MSL/logf.c"),
            Object(Matching, "MSL/float_tables.c"),
        ],
    },
    DolphinLib(
        "dolphin_amcstubs",
        [
            Object(Matching, "dolphin/amcstubs/AmcExi2Stubs.c", mw_version="GC/1.2.5"),
        ],
    ),
    DolphinLib(
        "dolphin_odemuexi2",
        [
            Object(Matching, "dolphin/OdemuExi2/DebuggerDriver.c", extra_cflags=["-inline deferred"]),
        ],
    ),
    DolphinLib(
        "dolphin_odenotstub",
        [
            Object(Matching, "dolphin/odenotstub/odenotstub.c", mw_version="GC/1.2.5"),
        ],
    ),
    DolphinLib(
        "dolphin_base",
        [
            Object(Matching, "dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "dolphin_unknown",
        [
            Object(Matching, "dolphin/os/OSMessage.c"),
            Object(Matching, "dolphin/dsp/dsp_debug.c"),
            Object(Matching, "dolphin/hio/hio.c"),
            Object(Matching, "dolphin/mcc/mcc.c", extra_cflags=["-inline auto,level=4"]),
            Object(Matching, "dolphin/mcc/fio.c"),
            Object(Matching, "dolphin/gx/GXLight.c"),
            Object(Matching, "dolphin/gx/GXStubs.c"),
            Object(Matching, "dolphin/gx/GXDisplayList.c"),
        ],
    ),
    DolphinLib(
        "dolphin_exi",
        [
            Object(Matching, "dolphin/exi/EXIBios.c", cflags=cflags_inline1),
            Object(Matching, "dolphin/exi/EXIUart.c", cflags=cflags_inline1),
        ],
    ),
    DolphinLib(
        "dolphin_si",
        [
            Object(Matching, "dolphin/si/SIBios.c", cflags=cflags_inline1),
            Object(Matching, "dolphin/si/SISamplingRate.c", cflags=cflags_inline1),
        ],
    ),
    DolphinLib(
        "dolphin_vi",
        [
            Object(Matching, "dolphin/vi/vi.c"),
        ],
    ),
    DolphinLib(
        "dolphin_db",
        [
            Object(Matching, "dolphin/db/db.c"),
        ],
    ),
    DolphinLib(
        "dolphin_mtx",
        [
            Object(Matching, "dolphin/mtx/mtx.c"),
            Object(Matching, "dolphin/mtx/mtxvec.c"),
            Object(Matching, "dolphin/mtx/mtx44.c"),
            Object(Matching, "dolphin/mtx/vec.c"),
        ],
    ),
    DolphinLib(
        "dolphin_dvd",
        [
            Object(Matching, "dolphin/dvd/dvdlow.c"),
            Object(Matching, "dolphin/dvd/dvdfs.c"),
            Object(Matching, "dolphin/dvd/dvd.c"),
            Object(Matching, "dolphin/dvd/dvdqueue.c"),
            Object(Matching, "dolphin/dvd/dvderror.c"),
            Object(Matching, "dolphin/dvd/fstload.c"),
        ],
    ),
    DolphinLib(
        "dolphin_pad",
        [
            Object(Matching, "dolphin/pad/Pad.c"),
        ],
    ),
    DolphinLib(
        "dolphin_ai",
        [
            Object(Matching, "dolphin/ai/ai.c"),
        ],
    ),
    DolphinLib(
        "dolphin_dtk",
        [
            Object(Matching, "dolphin/dtk/dtk.c"),
        ],
    ),
    DolphinLib(
        "dolphin_ar",
        [
            Object(Matching, "dolphin/ar/ar.c"),
            Object(Matching, "dolphin/ar/arq.c"),
        ],
    ),
    DolphinLib(
        "dolphin_dsp",
        [
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "dolphin/dsp/dsp_task.c"),
        ],
    ),
    DolphinLib(
        "dolphin_card",
        [
            Object(Matching, "dolphin/card/CARDBios.c"),
            Object(Matching, "dolphin/card/CARDUnlock.c"),
            Object(Matching, "dolphin/card/CARDRdwr.c"),
            Object(Matching, "dolphin/card/CARDBlock.c"),
            Object(Matching, "dolphin/card/CARDDir.c"),
            Object(Matching, "dolphin/card/CARDCheck.c"),
            Object(Matching, "dolphin/card/CARDMount.c"),
            Object(Matching, "dolphin/card/CARDFormat.c"),
            Object(Matching, "dolphin/card/CARDOpen.c"),
            Object(Matching, "dolphin/card/CARDCreate.c"),
            Object(Matching, "dolphin/card/CARDRead.c"),
            Object(Matching, "dolphin/card/CARDWrite.c"),
            Object(Matching, "dolphin/card/CARDDelete.c"),
            Object(Matching, "dolphin/card/CARDStat.c"),
        ],
    ),
    DolphinLib(
        "dolphin_gx",
        [
            Object(Matching, "dolphin/gx/GXInit.c"),
            Object(Matching, "dolphin/gx/GXFifo.c"),
            Object(Matching, "dolphin/gx/GXAttr.c"),
            Object(Matching, "dolphin/gx/GXMisc.c"),
            Object(Matching, "dolphin/gx/GXGeometry.c"),
            Object(Matching, "dolphin/gx/GXFrameBuf.c"),
            Object(Matching, "dolphin/gx/GXTexture.c"),
            Object(Matching, "dolphin/gx/GXBump.c"),
            Object(Matching, "dolphin/gx/GXTev.c"),
            Object(Matching, "dolphin/gx/GXPixel.c"),
            Object(Matching, "dolphin/gx/GXTransform.c"),
            Object(Matching, "dolphin/gx/GXPerf.c"),
        ],
    ),
    {
        "lib": "sound",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_sound,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "musyx/runtime/seq.c"),
            Object(Matching, "musyx/runtime/synth.c"),
            Object(Matching, "musyx/runtime/seq_api.c"),
            Object(Matching, "musyx/runtime/snd_synthapi.c"),
            Object(Matching, "musyx/runtime/stream.c"),
            Object(Matching, "musyx/runtime/synthdata.c"),
            Object(Matching, "musyx/runtime/synthmacros.c"),
            Object(Matching, "musyx/runtime/synthvoice.c"),
            Object(Matching, "musyx/runtime/synth_ac.c"),
            Object(Matching, "musyx/runtime/synth_adsr.c"),
            Object(Matching, "musyx/runtime/synth_dbtab.c"),
            Object(Matching, "musyx/runtime/s_data.c"),
            Object(Matching, "musyx/runtime/hw_dspctrl.c"),
            Object(Matching, "musyx/runtime/hw_volconv.c"),
            Object(Matching, "musyx/runtime/snd3d.c"),
            Object(Matching, "musyx/runtime/snd_init.c"),
            Object(Matching, "musyx/runtime/snd_math.c"),
            Object(Matching, "musyx/runtime/snd_midictrl.c"),
            Object(Matching, "musyx/runtime/snd_service.c"),
            Object(Matching, "musyx/runtime/hardware.c"),
            Object(Matching, "musyx/runtime/hw_aramdma.c"),
            Object(Matching, "musyx/runtime/hw_dolphin.c"),
            # The DSP microcode; binary data, linked from the DOL, so there is no source file
            Object(Matching, "musyx/runtime/dsp_import.c"),
            Object(Matching, "musyx/runtime/hw_memory.c"),
            Object(Matching, "musyx/runtime/StdReverb/reverb_fx.c"),
            Object(Matching, "musyx/runtime/StdReverb/reverb.c"),
            Object(Matching, "musyx/runtime/Delay/delay_fx.c"),
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
