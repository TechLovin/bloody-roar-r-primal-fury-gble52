// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s32 lbl_801E226C[];
void fn_80136018();
void fn_8012A49C(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    extern void fn_80136018(u8 *, s32, s16);
    if (arg1 != 0U) {
        fn_80136018(arg0, arg2, arg3);
        return;
    }
    arg2 &= 0x1F;
    if (arg2 < 0x10U) {
        ((s32 *)(arg0 + 0xAC))[arg2] = arg3;
        return;
    }
    lbl_801E226C[arg2 - 16] = arg3;
}
#pragma scheduling reset
