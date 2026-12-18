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

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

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
        "cflags": cflags_base,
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
            Object(NonMatching, "auto/text_800EC030.c"),
            Object(NonMatching, "auto/text_800EC77C.c"),
            Object(NonMatching, "auto/text_800F06AC.c"),
            Object(NonMatching, "auto/text_8011ED8C.c"),
            Object(NonMatching, "auto/text_8011FA7C.c"),
            Object(NonMatching, "auto/text_8011FEF4.c"),
            Object(NonMatching, "auto/text_80120860.c"),
            Object(NonMatching, "auto/text_80121B38.c"),
            Object(NonMatching, "auto/text_80123878.c"),
            Object(NonMatching, "auto/text_801247A4.c"),
            Object(NonMatching, "auto/text_80124EB0.c"),
            Object(NonMatching, "auto/text_80125560.c"),
            Object(Matching, "auto/text_80125E98.c"),
            Object(NonMatching, "auto/text_80125F20.c"),
            Object(NonMatching, "auto/text_80126740.c"),
            Object(Matching, "auto/text_801288F8.c"),
            Object(Matching, "auto/text_8012899C.c"),
            Object(Matching, "auto/text_80128AD4.c"),
            Object(Matching, "auto/text_80128BA4.c"),
            Object(Matching, "auto/text_80128C34.c"),
            Object(NonMatching, "auto/text_8012972C.c"),
            Object(NonMatching, "auto/text_8012C1E4.c"),
            Object(NonMatching, "auto/text_8012C46C.c"),
            Object(NonMatching, "auto/text_8012C878.c"),
            Object(NonMatching, "auto/text_8012CD60.c"),
            Object(NonMatching, "auto/text_8012D130.c"),
            Object(NonMatching, "auto/text_8012D65C.c"),
            Object(NonMatching, "auto/text_8012DEF4.c"),
            Object(NonMatching, "auto/text_8012E378.c"),
            Object(Matching, "auto/text_8012E9D0.c"),
            Object(NonMatching, "auto/text_8012F6AC.c"),
            Object(NonMatching, "auto/text_8013218C.c"),
            Object(NonMatching, "auto/text_80132C10.c"),
            Object(NonMatching, "auto/text_80133A88.c"),
            Object(Matching, "auto/text_8013426C.c"),
            Object(NonMatching, "auto/text_801343A4.c"),
            Object(NonMatching, "auto/text_80134D28.c"),
            Object(NonMatching, "auto/text_801350D0.c"),
            Object(NonMatching, "auto/text_80135CA4.c"),
            Object(NonMatching, "auto/text_801360B0.c"),
            Object(Matching, "auto/text_801361D4.c"),
            Object(Matching, "auto/text_8013622C.c"),
            Object(NonMatching, "auto/text_80136458.c"),
            Object(NonMatching, "auto/text_80136650.c"),
            Object(NonMatching, "auto/text_801368A4.c"),
            Object(NonMatching, "auto/text_801368F4.c"),
            Object(NonMatching, "auto/text_80136D44.c"),
            Object(NonMatching, "auto/text_80136E14.c"),
            Object(Matching, "auto/text_80136FA4.c"),
            Object(NonMatching, "auto/text_80137160.c"),
            Object(NonMatching, "auto/text_8013739C.c"),
            Object(NonMatching, "auto/text_80137648.c"),
            Object(Matching, "auto/text_80137A0C.c"),
            Object(Matching, "auto/text_80137B70.c"),
            Object(NonMatching, "auto/text_80138600.c"),
            Object(NonMatching, "auto/text_80138D94.c"),
            Object(NonMatching, "auto/text_801391C8.c"),
            Object(NonMatching, "auto/text_800EBFE8.c"),
            Object(NonMatching, "auto/text_800F067C.c"),
            Object(NonMatching, "auto/text_8011EB90.c"),
            Object(NonMatching, "auto/text_8011ECBC.c"),
            Object(NonMatching, "auto/text_8011EEF4.c"),
            Object(NonMatching, "auto/text_8011F9D4.c"),
            Object(NonMatching, "auto/text_8011FAE0.c"),
            Object(NonMatching, "auto/text_8011FC94.c"),
            Object(NonMatching, "auto/text_8011FE64.c"),
            Object(NonMatching, "auto/text_80120190.c"),
            Object(NonMatching, "auto/text_8012032C.c"),
            Object(NonMatching, "auto/text_80120B90.c"),
            Object(NonMatching, "auto/text_801212A8.c"),
            Object(NonMatching, "auto/text_80121350.c"),
            Object(NonMatching, "auto/text_80121414.c"),
            Object(NonMatching, "auto/text_801215EC.c"),
            Object(NonMatching, "auto/text_80121DE4.c"),
            Object(NonMatching, "auto/text_80121E90.c"),
            Object(NonMatching, "auto/text_80122088.c"),
            Object(NonMatching, "auto/text_80122474.c"),
            Object(NonMatching, "auto/text_801226B8.c"),
            Object(NonMatching, "auto/text_80122884.c"),
            Object(NonMatching, "auto/text_80123050.c"),
            Object(NonMatching, "auto/text_801236E8.c"),
            Object(NonMatching, "auto/text_801239C8.c"),
            Object(NonMatching, "auto/text_80123A2C.c"),
            Object(NonMatching, "auto/text_80123A70.c"),
            Object(NonMatching, "auto/text_80123A98.c"),
            Object(NonMatching, "auto/text_80123B2C.c"),
            Object(NonMatching, "auto/text_80123B98.c"),
            Object(NonMatching, "auto/text_80123EB0.c"),
            Object(NonMatching, "auto/text_801240B4.c"),
            Object(NonMatching, "auto/text_8012419C.c"),
            Object(NonMatching, "auto/text_80124284.c"),
            Object(NonMatching, "auto/text_80124308.c"),
            Object(NonMatching, "auto/text_80124394.c"),
            Object(NonMatching, "auto/text_80124820.c"),
            Object(NonMatching, "auto/text_80124884.c"),
            Object(NonMatching, "auto/text_80124D70.c"),
            Object(NonMatching, "auto/text_80124DB8.c"),
            Object(NonMatching, "auto/text_80124DF0.c"),
            Object(NonMatching, "auto/text_80124E48.c"),
            Object(NonMatching, "auto/text_80124ED0.c"),
            Object(NonMatching, "auto/text_80124F10.c"),
            Object(NonMatching, "auto/text_80125064.c"),
            Object(NonMatching, "auto/text_801250A8.c"),
            Object(NonMatching, "auto/text_80125108.c"),
            Object(NonMatching, "auto/text_8012519C.c"),
            Object(NonMatching, "auto/text_8012521C.c"),
            Object(NonMatching, "auto/text_80125384.c"),
            Object(NonMatching, "auto/text_80125430.c"),
            Object(NonMatching, "auto/text_80125520.c"),
            Object(NonMatching, "auto/text_80125540.c"),
            Object(NonMatching, "auto/text_8012562C.c"),
            Object(NonMatching, "auto/text_80125E9C.c"),
            Object(NonMatching, "auto/text_80126080.c"),
            Object(NonMatching, "auto/text_8012632C.c"),
            Object(NonMatching, "auto/text_80126784.c"),
            Object(NonMatching, "auto/text_801269D8.c"),
            Object(NonMatching, "auto/text_80126BE8.c"),
            Object(NonMatching, "auto/text_80126DE8.c"),
            Object(NonMatching, "auto/text_80127028.c"),
            Object(NonMatching, "auto/text_80127218.c"),
            Object(NonMatching, "auto/text_8012739C.c"),
            Object(NonMatching, "auto/text_801275E4.c"),
            Object(NonMatching, "auto/text_801277B0.c"),
            Object(NonMatching, "auto/text_801279A8.c"),
            Object(NonMatching, "auto/text_80127B2C.c"),
            Object(NonMatching, "auto/text_80127C98.c"),
            Object(NonMatching, "auto/text_80127F58.c"),
            Object(NonMatching, "auto/text_80128030.c"),
            Object(NonMatching, "auto/text_801280C8.c"),
            Object(NonMatching, "auto/text_801281F0.c"),
            Object(NonMatching, "auto/text_8012834C.c"),
            Object(NonMatching, "auto/text_8012865C.c"),
            Object(NonMatching, "auto/text_80128908.c"),
            Object(NonMatching, "auto/text_801289AC.c"),
            Object(NonMatching, "auto/text_80128AE4.c"),
            Object(NonMatching, "auto/text_80128B44.c"),
            Object(NonMatching, "auto/text_80128BB4.c"),
            Object(NonMatching, "auto/text_80128C44.c"),
            Object(NonMatching, "auto/text_80128CEC.c"),
            Object(NonMatching, "auto/text_80128DD0.c"),
            Object(NonMatching, "auto/text_801290D8.c"),
            Object(NonMatching, "auto/text_80129230.c"),
            Object(NonMatching, "auto/text_801293C8.c"),
            Object(NonMatching, "auto/text_801295AC.c"),
            Object(NonMatching, "auto/text_801298BC.c"),
            Object(NonMatching, "auto/text_80129B14.c"),
            Object(NonMatching, "auto/text_80129D94.c"),
            Object(NonMatching, "auto/text_80129E34.c"),
            Object(NonMatching, "auto/text_80129EB4.c"),
            Object(NonMatching, "auto/text_80129FE0.c"),
            Object(NonMatching, "auto/text_8012A180.c"),
            Object(NonMatching, "auto/text_8012A2B4.c"),
            Object(NonMatching, "auto/text_8012A3D0.c"),
            Object(NonMatching, "auto/text_8012A434.c"),
            Object(NonMatching, "auto/text_8012A49C.c"),
            Object(NonMatching, "auto/text_8012A500.c"),
            Object(NonMatching, "auto/text_8012A630.c"),
            Object(NonMatching, "auto/text_8012A864.c"),
            Object(NonMatching, "auto/text_8012A938.c"),
            Object(NonMatching, "auto/text_8012BDEC.c"),
            Object(NonMatching, "auto/text_8012BF34.c"),
            Object(NonMatching, "auto/text_8012BFE4.c"),
            Object(NonMatching, "auto/text_8012C0D8.c"),
            Object(NonMatching, "auto/text_8012C288.c"),
            Object(NonMatching, "auto/text_8012C364.c"),
            Object(NonMatching, "auto/text_8012C568.c"),
            Object(NonMatching, "auto/text_8012CA0C.c"),
            Object(NonMatching, "auto/text_8012CFA0.c"),
            Object(NonMatching, "auto/text_8012D578.c"),
            Object(NonMatching, "auto/text_8012D98C.c"),
            Object(NonMatching, "auto/text_8012DA74.c"),
            Object(NonMatching, "auto/text_8012DAF4.c"),
            Object(NonMatching, "auto/text_8012DB94.c"),
            Object(NonMatching, "auto/text_8012DCA4.c"),
            Object(NonMatching, "auto/text_8012E234.c"),
            Object(NonMatching, "auto/text_8012E324.c"),
            Object(NonMatching, "auto/text_8012E5EC.c"),
            Object(NonMatching, "auto/text_8012E614.c"),
            Object(NonMatching, "auto/text_8012E768.c"),
            Object(NonMatching, "auto/text_8012E7AC.c"),
            Object(NonMatching, "auto/text_8012E94C.c"),
            Object(NonMatching, "auto/text_8012E9DC.c"),
            Object(NonMatching, "auto/text_8012EC40.c"),
            Object(NonMatching, "auto/text_8012ECDC.c"),
            Object(NonMatching, "auto/text_8012EDCC.c"),
            Object(NonMatching, "auto/text_8012EF3C.c"),
            Object(NonMatching, "auto/text_8012F07C.c"),
            Object(NonMatching, "auto/text_8012F1BC.c"),
            Object(NonMatching, "auto/text_8012F1E4.c"),
            Object(NonMatching, "auto/text_8012F56C.c"),
            Object(NonMatching, "auto/text_8012F5A4.c"),
            Object(NonMatching, "auto/text_8012F984.c"),
            Object(NonMatching, "auto/text_8012FA80.c"),
            Object(NonMatching, "auto/text_801320A8.c"),
            Object(NonMatching, "auto/text_801320EC.c"),
            Object(NonMatching, "auto/text_80132318.c"),
            Object(NonMatching, "auto/text_80132478.c"),
            Object(NonMatching, "auto/text_80132CD4.c"),
            Object(NonMatching, "auto/text_801330B0.c"),
            Object(NonMatching, "auto/text_8013328C.c"),
            Object(NonMatching, "auto/text_80133748.c"),
            Object(NonMatching, "auto/text_80133968.c"),
            Object(NonMatching, "auto/text_801339D8.c"),
            Object(NonMatching, "auto/text_80133CB4.c"),
            Object(NonMatching, "auto/text_80133EA0.c"),
            Object(NonMatching, "auto/text_8013429C.c"),
            Object(NonMatching, "auto/text_8013452C.c"),
            Object(NonMatching, "auto/text_80134AFC.c"),
            Object(NonMatching, "auto/text_80134C24.c"),
            Object(NonMatching, "auto/text_80135034.c"),
            Object(NonMatching, "auto/text_801352FC.c"),
            Object(NonMatching, "auto/text_80135784.c"),
            Object(NonMatching, "auto/text_801357CC.c"),
            Object(NonMatching, "auto/text_80135814.c"),
            Object(NonMatching, "auto/text_8013585C.c"),
            Object(NonMatching, "auto/text_801358A4.c"),
            Object(NonMatching, "auto/text_801358EC.c"),
            Object(NonMatching, "auto/text_80135934.c"),
            Object(NonMatching, "auto/text_8013597C.c"),
            Object(NonMatching, "auto/text_801359C4.c"),
            Object(NonMatching, "auto/text_80135A0C.c"),
            Object(NonMatching, "auto/text_80135A54.c"),
            Object(NonMatching, "auto/text_80135A9C.c"),
            Object(NonMatching, "auto/text_80135AE4.c"),
            Object(NonMatching, "auto/text_80135B2C.c"),
            Object(NonMatching, "auto/text_80135BE8.c"),
            Object(NonMatching, "auto/text_80135F78.c"),
            Object(NonMatching, "auto/text_80136018.c"),
            Object(NonMatching, "auto/text_8013613C.c"),
            Object(NonMatching, "auto/text_801361E4.c"),
            Object(NonMatching, "auto/text_80136234.c"),
            Object(NonMatching, "auto/text_80136394.c"),
            Object(NonMatching, "auto/text_801364A4.c"),
            Object(NonMatching, "auto/text_801366F4.c"),
            Object(NonMatching, "auto/text_801368B8.c"),
            Object(NonMatching, "auto/text_80136A48.c"),
            Object(NonMatching, "auto/text_80136D18.c"),
            Object(NonMatching, "auto/text_80136D6C.c"),
            Object(NonMatching, "auto/text_80136D8C.c"),
            Object(NonMatching, "auto/text_80136DAC.c"),
            Object(NonMatching, "auto/text_80136DE0.c"),
            Object(NonMatching, "auto/text_80136EB8.c"),
            Object(NonMatching, "auto/text_80136F40.c"),
            Object(NonMatching, "auto/text_80136F60.c"),
            Object(NonMatching, "auto/text_80136F80.c"),
            Object(NonMatching, "auto/text_80136FA8.c"),
            Object(NonMatching, "auto/text_80137004.c"),
            Object(NonMatching, "auto/text_80137028.c"),
            Object(NonMatching, "auto/text_801370BC.c"),
            Object(NonMatching, "auto/text_80137140.c"),
            Object(NonMatching, "auto/text_80137184.c"),
            Object(NonMatching, "auto/text_80137204.c"),
            Object(NonMatching, "auto/text_801373AC.c"),
            Object(NonMatching, "auto/text_801375C0.c"),
            Object(NonMatching, "auto/text_801375E0.c"),
            Object(NonMatching, "auto/text_80137968.c"),
            Object(NonMatching, "auto/text_80137A1C.c"),
            Object(NonMatching, "auto/text_80137A84.c"),
            Object(NonMatching, "auto/text_80137B50.c"),
            Object(NonMatching, "auto/text_80137B9C.c"),
            Object(NonMatching, "auto/text_80137C5C.c"),
            Object(NonMatching, "auto/text_80137CD0.c"),
            Object(NonMatching, "auto/text_80137D1C.c"),
            Object(NonMatching, "auto/text_80137D48.c"),
            Object(NonMatching, "auto/text_80137D80.c"),
            Object(NonMatching, "auto/text_80137DB8.c"),
            Object(NonMatching, "auto/text_80137DD8.c"),
            Object(NonMatching, "auto/text_80137DF8.c"),
            Object(NonMatching, "auto/text_80137E20.c"),
            Object(NonMatching, "auto/text_80137E4C.c"),
            Object(NonMatching, "auto/text_80137EA8.c"),
            Object(NonMatching, "auto/text_80137F00.c"),
            Object(NonMatching, "auto/text_80137F40.c"),
            Object(NonMatching, "auto/text_8013840C.c"),
            Object(NonMatching, "auto/text_80138C9C.c"),
            Object(NonMatching, "auto/text_80138F80.c"),
            Object(NonMatching, "auto/text_80139154.c"),
            Object(NonMatching, "auto/text_8013917C.c"),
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
