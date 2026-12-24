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

# Sound driver: C with exception tables
cflags_sound = ["-Cpp_exceptions on" if f == "-Cpp_exceptions off" else f for f in cflags_base]

# Dolphin SDK. No fused multiply-add: GXPixel.c and mtx.c need it off, no file needs it on.
cflags_dolphin = ["-fp_contract off" if f == "-fp_contract on" else f for f in cflags_base]

# SDK files built with only one level of inlining (SI, EXI)
cflags_inline1 = ["-inline auto,level=1" if f == "-inline auto" else f for f in cflags_dolphin]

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
            Object(NonMatching, "auto/text_80006680.c"),
            Object(NonMatching, "auto/text_8000709C.c"),
            Object(NonMatching, "auto/text_800086DC.c"),
            Object(NonMatching, "auto/text_8000984C.c"),
            Object(NonMatching, "auto/text_8000B108.c"),
            Object(Matching, "auto/text_8000E92C.c"),
            Object(NonMatching, "auto/text_8000EBC4.c"),
            Object(NonMatching, "auto/text_80010120.c"),
            Object(NonMatching, "auto/text_80013358.c"),
            Object(NonMatching, "auto/text_80013C70.c"),
            Object(NonMatching, "auto/text_80013F24.c"),
            Object(NonMatching, "auto/text_80016DE4.c"),
            Object(NonMatching, "auto/text_80017E34.c"),
            Object(NonMatching, "game/gl_tex.c"),
            Object(NonMatching, "game/gl_shad.c"),
            Object(NonMatching, "auto/text_8001BE98.c"),
            Object(NonMatching, "auto/text_8001E430.c"),
            Object(NonMatching, "auto/text_80022F58.c"),
            Object(NonMatching, "auto/text_80026218.c"),
            Object(NonMatching, "auto/text_8002A980.c"),
            Object(NonMatching, "auto/text_8002BAB4.c"),
            Object(NonMatching, "auto/text_8002E124.c"),
            Object(NonMatching, "auto/text_8002FD08.c"),
            Object(NonMatching, "auto/text_800315DC.c"),
            Object(NonMatching, "auto/text_80036294.c"),
            Object(NonMatching, "auto/text_80036D40.c"),
            Object(NonMatching, "auto/text_800393D8.c"),
            Object(NonMatching, "auto/text_8003AA6C.c"),
            Object(NonMatching, "auto/text_8003B800.c"),
            Object(NonMatching, "auto/text_8003D61C.c"),
            Object(NonMatching, "auto/text_8003DD68.c"),
            Object(NonMatching, "auto/text_800415EC.c"),
            Object(NonMatching, "auto/text_80041CD8.c"),
            Object(NonMatching, "auto/text_80042844.c"),
            Object(NonMatching, "auto/text_80046AE8.c"),
            Object(NonMatching, "auto/text_80048C78.c"),
            Object(NonMatching, "auto/text_8004A0F4.c"),
            Object(NonMatching, "auto/text_8004A6F8.c"),
            Object(NonMatching, "auto/text_80051E30.c"),
            Object(NonMatching, "auto/text_8005A7A4.c"),
            Object(NonMatching, "auto/text_8005AD58.c"),
            Object(NonMatching, "auto/text_8005C244.c"),
            Object(NonMatching, "auto/text_8006BEF8.c"),
            Object(NonMatching, "auto/text_8006D608.c"),
            Object(NonMatching, "auto/text_80072544.c"),
            Object(NonMatching, "auto/text_80076B40.c"),
            Object(NonMatching, "auto/text_80077A1C.c"),
            Object(NonMatching, "auto/text_80078A50.c"),
            Object(NonMatching, "auto/text_8007C6D4.c"),
            Object(NonMatching, "auto/text_800813F0.c"),
            Object(NonMatching, "auto/text_800876F8.c"),
            Object(NonMatching, "auto/text_800885B4.c"),
            Object(NonMatching, "auto/text_8008B190.c"),
            Object(NonMatching, "auto/text_8008DFB4.c"),
            Object(NonMatching, "auto/text_8008FAB4.c"),
            Object(NonMatching, "game/ochi_put.c"),
            Object(NonMatching, "auto/text_80096184.c"),
            Object(NonMatching, "auto/text_80096D34.c"),
            Object(NonMatching, "game/d_put.c"),
            Object(NonMatching, "auto/text_800B083C.c"),
            Object(NonMatching, "auto/text_800B3848.c"),
            Object(NonMatching, "auto/text_800BBB4C.c"),
            Object(NonMatching, "game/mc_main.c"),
            Object(NonMatching, "auto/text_800C5380.c"),
            Object(NonMatching, "game/saho_par.c"),
            Object(NonMatching, "game/eft_main.c"),
            Object(NonMatching, "auto/text_800CA500.c"),
            Object(NonMatching, "auto/text_800D8D78.c"),
            Object(NonMatching, "auto/text_800DB7BC.c"),
            Object(NonMatching, "auto/text_800E4388.c"),
            Object(NonMatching, "auto/text_800E7A18.c"),
            Object(NonMatching, "game/exhvqm4read.c"),
            Object(NonMatching, "sysdolphin/baselib/dobj.c"),
            Object(NonMatching, "sysdolphin/baselib/tobj.c"),
            Object(NonMatching, "sysdolphin/baselib/state.c"),
            Object(NonMatching, "sysdolphin/baselib/tev.c"),
            Object(NonMatching, "sysdolphin/baselib/mobj.c"),
            Object(NonMatching, "sysdolphin/baselib/aobj.c"),
            Object(NonMatching, "sysdolphin/baselib/lobj.c"),
            Object(NonMatching, "sysdolphin/baselib/cobj.c"),
            Object(NonMatching, "sysdolphin/baselib/fobj.c"),
            Object(NonMatching, "sysdolphin/baselib/pobj.c"),
            Object(NonMatching, "sysdolphin/baselib/jobj.c"),
            Object(NonMatching, "sysdolphin/baselib/displayfunc.c"),
            Object(NonMatching, "sysdolphin/baselib/initialize.c"),
            Object(NonMatching, "sysdolphin/baselib/video.c"),
            Object(NonMatching, "sysdolphin/baselib/controller.c"),
            Object(NonMatching, "sysdolphin/baselib/rumble.c"),
            Object(NonMatching, "sysdolphin/baselib/spline.c"),
            Object(NonMatching, "sysdolphin/baselib/mtx.c"),
            Object(Matching, "sysdolphin/baselib/util.c"),
            Object(NonMatching, "sysdolphin/baselib/objalloc.c"),
            Object(NonMatching, "sysdolphin/baselib/robj.c"),
            Object(NonMatching, "sysdolphin/baselib/id.c"),
            Object(Matching, "sysdolphin/baselib/wobj.c"),
            Object(NonMatching, "sysdolphin/baselib/fog.c"),
            Object(Matching, "sysdolphin/baselib/perf.c"),
            Object(NonMatching, "sysdolphin/baselib/list.c"),
            Object(Matching, "sysdolphin/baselib/object.c"),
            Object(Matching, "sysdolphin/baselib/memory.c"),
            Object(NonMatching, "sysdolphin/baselib/shadow.c"),
            Object(NonMatching, "sysdolphin/baselib/archive.c"),
            Object(Matching, "sysdolphin/baselib/random.c"),
            Object(NonMatching, "sysdolphin/baselib/bytecode.c"),
            Object(NonMatching, "sysdolphin/baselib/class.c"),
            Object(Matching, "sysdolphin/baselib/hash.c"),
            Object(NonMatching, "sysdolphin/baselib/texp.c"),
            Object(NonMatching, "sysdolphin/baselib/texpdag.c"),
            Object(NonMatching, "auto/text_8016155C.c"),
            Object(NonMatching, "sysdolphin/baselib/audio.c"),
            Object(NonMatching, "sysdolphin/baselib/gobjproc.c"),
            Object(NonMatching, "sysdolphin/baselib/gobjplink.c"),
            Object(NonMatching, "sysdolphin/baselib/gobjgxlink.c"),
            Object(Matching, "sysdolphin/baselib/gobjobject.c"),
            Object(Matching, "sysdolphin/baselib/gobjuserdata.c"),
            Object(NonMatching, "auto/text_80163388.c"),
            Object(NonMatching, "auto/text_80163B40.c"),
            Object(NonMatching, "auto/text_80164754.c"),
            Object(NonMatching, "auto/text_80164C90.c"),
            Object(NonMatching, "sysdolphin/baselib/particle.c"),
            Object(NonMatching, "sysdolphin/baselib/psinterpret.c"),
            Object(NonMatching, "sysdolphin/baselib/generator.c"),
            Object(NonMatching, "sysdolphin/baselib/psdisp.c"),
            Object(NonMatching, "sysdolphin/baselib/psdisptev.c"),
            Object(NonMatching, "sysdolphin/baselib/psappsrt.c"),
            Object(NonMatching, "sysdolphin/baselib/pslist.c"),
            Object(NonMatching, "auto/text_801710F0.c"),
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
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/ppc/Generic/__exception.s"),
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
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/notify.c"),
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
            Object(NonMatching, "dolphin/os/OSThread.c"),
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
            Object(Matching, "MSL/ansi_fp.c"),
            Object(Matching, "MSL/buffer_io.c"),
            Object(Matching, "MSL/critical_regions.c"),
            Object(Matching, "MSL/ctype.c"),
            Object(Matching, "MSL/direct_io.c"),
            Object(Matching, "MSL/mbstring.c"),
            Object(Matching, "MSL/mem.c"),
            Object(Matching, "MSL/mem_funcs.c"),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/printf.c"),
            Object(Matching, "auto/text_800EEEB0.c"),
            Object(Matching, "MSL/strfind.c"),
            Object(Matching, "MSL/string.c"),
            Object(Matching, "MSL/uart_console_io.c"),
            Object(Matching, "MSL/wchar_io.c"),
            Object(Matching, "MSL/w_fabs.c"),
            Object(NonMatching, "auto/text_800EF3C4.c"),
            Object(Matching, "MSL/s_ldexp.c"),
            Object(Matching, "MSL/s_fpclassify.c"),
            Object(Matching, "MSL/s_copysign.c"),
            Object(Matching, "MSL/s_frexp.c"),
            Object(Matching, "MSL/s_scalbn.c"),
            Object(Matching, "auto/text_800EFEBC.c"),
            Object(Matching, "MSL/atanf.c"),
            Object(Matching, "auto/text_800F02C0.c"),
            Object(Matching, "MSL/trigf.c"),
            Object(NonMatching, "auto/text_800F06AC.c"),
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
            Object(NonMatching, "dolphin/OdemuExi2/DebuggerDriver.c"),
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
            Object(NonMatching, "auto/text_800F8EF4.c"),
            Object(NonMatching, "auto/text_800F91F4.c"),
            Object(NonMatching, "auto/text_800FA72C.c"),
            Object(Matching, "auto/text_8010B924.c"),
            Object(NonMatching, "auto/text_801125C4.c"),
            Object(Matching, "auto/text_8011A428.c"),
            Object(Matching, "auto/text_8011AD30.c"),
            Object(NonMatching, "auto/text_8011D704.c"),
            Object(NonMatching, "auto/text_8011E9C0.c"),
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
            Object(NonMatching, "dolphin/vi/vi.c"),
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
            Object(NonMatching, "dolphin/mtx/vec.c"),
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
            Object(NonMatching, "dolphin/gx/GXFifo.c"),
            Object(Matching, "dolphin/gx/GXAttr.c"),
            Object(Matching, "dolphin/gx/GXMisc.c"),
            Object(Matching, "dolphin/gx/GXGeometry.c"),
            Object(NonMatching, "dolphin/gx/GXFrameBuf.c"),
            Object(Matching, "dolphin/gx/GXLighting.c"),
            Object(Matching, "dolphin/gx/GXTexture.c"),
            Object(Matching, "dolphin/gx/GXBump.c"),
            Object(Matching, "dolphin/gx/GXTev.c"),
            Object(Matching, "dolphin/gx/GXPixel.c"),
            Object(NonMatching, "dolphin/gx/GXTransform.c"),
            Object(Matching, "dolphin/gx/GXPerf.c"),
        ],
    ),
    {
        "lib": "sound",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_sound,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "auto/text_8011EB90.c"),
            Object(Matching, "auto/text_8011ECBC.c"),
            Object(Matching, "auto/text_8011ED8C.c"),
            Object(NonMatching, "auto/text_8011EEF4.c"),
            Object(Matching, "auto/text_8011F9D4.c"),
            Object(Matching, "auto/text_8011FA7C.c"),
            Object(NonMatching, "auto/text_8011FAE0.c"),
            Object(NonMatching, "auto/text_8011FC94.c"),
            Object(Matching, "auto/text_8011FE64.c"),
            Object(Matching, "auto/text_8011FEF4.c"),
            Object(NonMatching, "auto/text_80120190.c"),
            Object(NonMatching, "auto/text_8012032C.c"),
            Object(Matching, "auto/text_80120860.c"),
            Object(NonMatching, "auto/text_80120B90.c"),
            Object(Matching, "auto/text_801212A8.c"),
            Object(Matching, "auto/text_80121350.c"),
            Object(NonMatching, "auto/text_80121414.c"),
            Object(NonMatching, "auto/text_801215EC.c"),
            Object(NonMatching, "auto/text_80121B38.c"),
            Object(Matching, "auto/text_80121DE4.c"),
            Object(NonMatching, "auto/text_80121E90.c"),
            Object(NonMatching, "auto/text_80122088.c"),
            Object(NonMatching, "auto/text_80122474.c"),
            Object(NonMatching, "auto/text_801226B8.c"),
            Object(NonMatching, "auto/text_80122884.c"),
            Object(NonMatching, "auto/text_80123050.c"),
            Object(Matching, "auto/text_801236E8.c"),
            Object(Matching, "auto/text_80123878.c"),
            Object(Matching, "auto/text_801239C8.c"),
            Object(Matching, "auto/text_80123A2C.c"),
            Object(Matching, "auto/text_80123A70.c"),
            Object(NonMatching, "auto/text_80123A98.c"),
            Object(Matching, "auto/text_80123B2C.c"),
            Object(NonMatching, "auto/text_80123B98.c"),
            Object(NonMatching, "auto/text_80123EB0.c"),
            Object(NonMatching, "auto/text_801240B4.c"),
            Object(NonMatching, "auto/text_8012419C.c"),
            Object(Matching, "auto/text_80124284.c"),
            Object(Matching, "auto/text_80124308.c"),
            Object(NonMatching, "auto/text_80124394.c"),
            Object(Matching, "auto/text_801247A4.c"),
            Object(Matching, "auto/text_80124820.c"),
            Object(NonMatching, "auto/text_80124884.c"),
            Object(Matching, "auto/text_80124D70.c"),
            Object(Matching, "auto/text_80124DB8.c"),
            Object(Matching, "auto/text_80124DF0.c"),
            Object(Matching, "auto/text_80124E48.c"),
            Object(Matching, "auto/text_80124EB0.c"),
            Object(Matching, "auto/text_80124ED0.c"),
            Object(NonMatching, "auto/text_80124F10.c"),
            Object(Matching, "auto/text_80125064.c"),
            Object(NonMatching, "auto/text_801250A8.c"),
            Object(Matching, "auto/text_80125108.c"),
            Object(Matching, "auto/text_8012519C.c"),
            Object(Matching, "auto/text_8012521C.c"),
            Object(Matching, "auto/text_80125384.c"),
            Object(Matching, "auto/text_80125430.c"),
            Object(Matching, "auto/text_80125520.c"),
            Object(Matching, "auto/text_80125540.c"),
            Object(NonMatching, "auto/text_80125560.c"),
            Object(NonMatching, "auto/text_8012562C.c"),
            Object(Matching, "auto/text_80125E98.c"),
            Object(Matching, "auto/text_80125E9C.c"),
            Object(Matching, "auto/text_80125F20.c"),
            Object(NonMatching, "auto/text_80126080.c"),
            Object(NonMatching, "auto/text_8012632C.c"),
            Object(Matching, "auto/text_80126740.c"),
            Object(NonMatching, "auto/text_80126784.c"),
            Object(NonMatching, "auto/text_801269D8.c"),
            Object(NonMatching, "auto/text_80126BE8.c"),
            Object(NonMatching, "auto/text_80126DE8.c"),
            Object(Matching, "auto/text_80127028.c"),
            Object(Matching, "auto/text_80127218.c"),
            Object(Matching, "auto/text_8012739C.c"),
            Object(Matching, "auto/text_801275E4.c"),
            Object(NonMatching, "auto/text_801277B0.c"),
            Object(Matching, "auto/text_801279A8.c"),
            Object(NonMatching, "auto/text_80127B2C.c"),
            Object(NonMatching, "auto/text_80127C98.c"),
            Object(Matching, "auto/text_80127F58.c"),
            Object(NonMatching, "auto/text_80128030.c"),
            Object(Matching, "auto/text_801280C8.c"),
            Object(Matching, "auto/text_801281F0.c"),
            Object(NonMatching, "auto/text_8012834C.c"),
            Object(NonMatching, "auto/text_8012865C.c"),
            Object(Matching, "auto/text_801288F8.c"),
            Object(Matching, "auto/text_80128908.c"),
            Object(Matching, "auto/text_8012899C.c"),
            Object(Matching, "auto/text_801289AC.c"),
            Object(Matching, "auto/text_80128AD4.c"),
            Object(Matching, "auto/text_80128AE4.c"),
            Object(Matching, "auto/text_80128B44.c"),
            Object(Matching, "auto/text_80128BA4.c"),
            Object(NonMatching, "auto/text_80128BB4.c"),
            Object(Matching, "auto/text_80128C34.c"),
            Object(NonMatching, "auto/text_80128C44.c"),
            Object(NonMatching, "auto/text_80128CEC.c"),
            Object(Matching, "auto/text_80128DD0.c"),
            Object(Matching, "auto/text_801290D8.c"),
            Object(NonMatching, "auto/text_80129230.c"),
            Object(NonMatching, "auto/text_801293C8.c"),
            Object(Matching, "auto/text_801295AC.c"),
            Object(NonMatching, "auto/text_8012972C.c"),
            Object(NonMatching, "auto/text_801298BC.c"),
            Object(NonMatching, "auto/text_80129B14.c"),
            Object(NonMatching, "auto/text_80129D94.c"),
            Object(NonMatching, "auto/text_80129E34.c"),
            Object(NonMatching, "auto/text_80129EB4.c"),
            Object(Matching, "auto/text_80129FE0.c"),
            Object(NonMatching, "auto/text_8012A180.c"),
            Object(Matching, "auto/text_8012A2B4.c"),
            Object(Matching, "auto/text_8012A3D0.c"),
            Object(Matching, "auto/text_8012A434.c"),
            Object(Matching, "auto/text_8012A49C.c"),
            Object(NonMatching, "auto/text_8012A500.c"),
            Object(NonMatching, "auto/text_8012A630.c"),
            Object(NonMatching, "auto/text_8012A864.c"),
            Object(NonMatching, "auto/text_8012A938.c"),
            Object(Matching, "auto/text_8012BDEC.c"),
            Object(Matching, "auto/text_8012BF34.c"),
            Object(Matching, "auto/text_8012BFE4.c"),
            Object(Matching, "auto/text_8012C0D8.c"),
            Object(Matching, "auto/text_8012C1E4.c"),
            Object(Matching, "auto/text_8012C288.c"),
            Object(Matching, "auto/text_8012C364.c"),
            Object(Matching, "auto/text_8012C46C.c"),
            Object(NonMatching, "auto/text_8012C568.c"),
            Object(NonMatching, "auto/text_8012C878.c"),
            Object(Matching, "auto/text_8012CA0C.c"),
            Object(NonMatching, "auto/text_8012CD60.c"),
            Object(NonMatching, "auto/text_8012CFA0.c"),
            Object(NonMatching, "auto/text_8012D130.c"),
            Object(Matching, "auto/text_8012D578.c"),
            Object(NonMatching, "auto/text_8012D65C.c"),
            Object(NonMatching, "auto/text_8012D98C.c"),
            Object(Matching, "auto/text_8012DA74.c"),
            Object(Matching, "auto/text_8012DAF4.c"),
            Object(NonMatching, "auto/text_8012DB94.c"),
            Object(NonMatching, "auto/text_8012DCA4.c"),
            Object(NonMatching, "auto/text_8012DEF4.c"),
            Object(NonMatching, "auto/text_8012E234.c"),
            Object(NonMatching, "auto/text_8012E324.c"),
            Object(Matching, "auto/text_8012E378.c"),
            Object(Matching, "auto/text_8012E5EC.c"),
            Object(NonMatching, "auto/text_8012E614.c"),
            Object(Matching, "auto/text_8012E768.c"),
            Object(Matching, "auto/text_8012E7AC.c"),
            Object(Matching, "auto/text_8012E94C.c"),
            Object(Matching, "auto/text_8012E9D0.c"),
            Object(NonMatching, "auto/text_8012E9DC.c"),
            Object(Matching, "auto/text_8012EC40.c"),
            Object(Matching, "auto/text_8012ECDC.c"),
            Object(NonMatching, "auto/text_8012EDCC.c"),
            Object(NonMatching, "auto/text_8012EF3C.c"),
            Object(Matching, "auto/text_8012F07C.c"),
            Object(Matching, "auto/text_8012F1BC.c"),
            Object(Matching, "auto/text_8012F1E4.c"),
            Object(Matching, "auto/text_8012F56C.c"),
            Object(NonMatching, "auto/text_8012F5A4.c"),
            Object(Matching, "auto/text_8012F6AC.c"),
            Object(Matching, "auto/text_8012F984.c"),
            Object(NonMatching, "auto/text_8012FA80.c"),
            Object(Matching, "auto/text_801320A8.c"),
            Object(Matching, "auto/text_801320EC.c"),
            Object(Matching, "auto/text_8013218C.c"),
            Object(Matching, "auto/text_80132318.c"),
            Object(NonMatching, "auto/text_80132478.c"),
            Object(NonMatching, "auto/text_80132C10.c"),
            Object(NonMatching, "auto/text_80132CD4.c"),
            Object(NonMatching, "auto/text_801330B0.c"),
            Object(NonMatching, "auto/text_8013328C.c"),
            Object(Matching, "auto/text_80133748.c"),
            Object(Matching, "auto/text_80133968.c"),
            Object(Matching, "auto/text_801339D8.c"),
            Object(NonMatching, "auto/text_80133A88.c"),
            Object(NonMatching, "auto/text_80133CB4.c"),
            Object(Matching, "auto/text_80133EA0.c"),
            Object(Matching, "auto/text_8013426C.c"),
            Object(Matching, "auto/text_8013429C.c"),
            Object(NonMatching, "auto/text_801343A4.c"),
            Object(NonMatching, "auto/text_8013452C.c"),
            Object(NonMatching, "auto/text_80134AFC.c"),
            Object(Matching, "auto/text_80134C24.c"),
            Object(NonMatching, "auto/text_80134D28.c"),
            Object(Matching, "auto/text_80135034.c"),
            Object(NonMatching, "auto/text_801350D0.c"),
            Object(NonMatching, "auto/text_801352FC.c"),
            Object(Matching, "auto/text_80135784.c"),
            Object(Matching, "auto/text_801357CC.c"),
            Object(Matching, "auto/text_80135814.c"),
            Object(Matching, "auto/text_8013585C.c"),
            Object(Matching, "auto/text_801358A4.c"),
            Object(Matching, "auto/text_801358EC.c"),
            Object(Matching, "auto/text_80135934.c"),
            Object(Matching, "auto/text_8013597C.c"),
            Object(Matching, "auto/text_801359C4.c"),
            Object(Matching, "auto/text_80135A0C.c"),
            Object(Matching, "auto/text_80135A54.c"),
            Object(Matching, "auto/text_80135A9C.c"),
            Object(Matching, "auto/text_80135AE4.c"),
            Object(NonMatching, "auto/text_80135B2C.c"),
            Object(NonMatching, "auto/text_80135BE8.c"),
            Object(NonMatching, "auto/text_80135CA4.c"),
            Object(Matching, "auto/text_80135F78.c"),
            Object(NonMatching, "auto/text_80136018.c"),
            Object(Matching, "auto/text_801360B0.c"),
            Object(NonMatching, "auto/text_8013613C.c"),
            Object(Matching, "auto/text_801361D4.c"),
            Object(Matching, "auto/text_801361E4.c"),
            Object(Matching, "auto/text_8013622C.c"),
            Object(NonMatching, "auto/text_80136234.c"),
            Object(Matching, "auto/text_80136394.c"),
            Object(Matching, "auto/text_80136458.c"),
            Object(Matching, "auto/text_801364A4.c"),
            Object(Matching, "auto/text_80136650.c"),
            Object(Matching, "auto/text_801366F4.c"),
            Object(Matching, "auto/text_801368A4.c"),
            Object(NonMatching, "auto/text_801368B8.c"),
            Object(Matching, "auto/text_801368F4.c"),
            Object(Matching, "auto/text_80136A48.c"),
            Object(Matching, "auto/text_80136D18.c"),
            Object(Matching, "auto/text_80136D44.c"),
            Object(Matching, "auto/text_80136D6C.c"),
            Object(Matching, "auto/text_80136D8C.c"),
            Object(NonMatching, "auto/text_80136DAC.c"),
            Object(NonMatching, "auto/text_80136DE0.c"),
            Object(Matching, "auto/text_80136E14.c"),
            Object(Matching, "auto/text_80136EB8.c"),
            Object(Matching, "auto/text_80136F40.c"),
            Object(Matching, "auto/text_80136F60.c"),
            Object(Matching, "auto/text_80136F80.c"),
            Object(Matching, "auto/text_80136FA4.c"),
            Object(NonMatching, "auto/text_80136FA8.c"),
            Object(Matching, "auto/text_80137004.c"),
            Object(Matching, "auto/text_80137028.c"),
            Object(Matching, "auto/text_801370BC.c"),
            Object(Matching, "auto/text_80137140.c"),
            Object(Matching, "auto/text_80137160.c"),
            Object(Matching, "auto/text_80137184.c"),
            Object(Matching, "auto/text_80137204.c"),
            Object(Matching, "auto/text_8013739C.c"),
            Object(Matching, "auto/text_801373AC.c"),
            Object(Matching, "auto/text_801375C0.c"),
            Object(Matching, "auto/text_801375E0.c"),
            Object(NonMatching, "auto/text_80137648.c"),
            Object(NonMatching, "auto/text_80137968.c"),
            Object(Matching, "auto/text_80137A0C.c"),
            Object(Matching, "auto/text_80137A1C.c"),
            Object(NonMatching, "auto/text_80137A84.c"),
            Object(Matching, "auto/text_80137B50.c"),
            Object(Matching, "auto/text_80137B70.c"),
            Object(NonMatching, "auto/text_80137B9C.c"),
            Object(Matching, "auto/text_80137C5C.c"),
            Object(Matching, "auto/text_80137CD0.c"),
            Object(Matching, "auto/text_80137D1C.c"),
            Object(Matching, "auto/text_80137D48.c"),
            Object(Matching, "auto/text_80137D80.c"),
            Object(Matching, "auto/text_80137DB8.c"),
            Object(Matching, "auto/text_80137DD8.c"),
            Object(Matching, "auto/text_80137DF8.c"),
            Object(Matching, "auto/text_80137E20.c"),
            Object(Matching, "auto/text_80137E4C.c"),
            Object(NonMatching, "auto/text_80137EA8.c"),
            Object(Matching, "auto/text_80137F00.c"),
            Object(NonMatching, "auto/text_80137F40.c"),
            Object(NonMatching, "auto/text_8013840C.c"),
            Object(NonMatching, "auto/text_80138600.c"),
            Object(NonMatching, "auto/text_80138C9C.c"),
            Object(Matching, "auto/text_80138D94.c"),
            Object(NonMatching, "auto/text_80138F80.c"),
            Object(Matching, "auto/text_80139154.c"),
            Object(Matching, "auto/text_8013917C.c"),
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
