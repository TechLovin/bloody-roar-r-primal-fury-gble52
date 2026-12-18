// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8012DA74(s32 arg0) {
    u32 fn_80136468(s32);
    void fn_801366CC(s32);
    void fn_8012D578(void *);
    extern char *lbl_801FFCE8;
    s32 off;

    if ((u32) (arg0 + 0x10000) != 0xFFFF) {
        if (fn_80136468(arg0) != 0U) {
            fn_801366CC(arg0);
        }
        off = arg0 * 0x408;
        *(s32 *) (lbl_801FFCE8 + off + 0xF4) = arg0;
        fn_8012D578(lbl_801FFCE8 + off);
        *(s8 *) (lbl_801FFCE8 + off + 0x11C) = 0;
    }
}
typedef struct Obj8012DA74 {
    char pad0[0xF4];
    s32 unkF4;
    char padF8[0x11C - 0xF8];
    s8 unk11C;
    char pad11D[0x408 - 0x11D];
} Obj8012DA74_unused;
