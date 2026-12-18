// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80137C5C(s32 arg0) {
    M2C_UNK fn_800F6458();
    u32 fn_8010B7B0();
    M2C_UNK fn_8010B7E8(s32);
    M2C_UNK fn_8012FA80(s32, s32);
    s32 fn_80137CD0();
    extern u16 lbl_801FFDAC;
    extern s32 lbl_801FFDB0;
    extern s32 lbl_801FFE28;
    s32 temp_r31;

    fn_8012FA80(arg0, fn_80137CD0());
    temp_r31 = lbl_801FFDB0;
    lbl_801FFE28 = 0;
    fn_800F6458();
    fn_8010B7E8(lbl_801FFDAC | 0xBABE0000);
    do {

    } while (fn_8010B7B0() != 0U);
    fn_8010B7E8(temp_r31);
    do {

    } while (fn_8010B7B0() != 0U);
}
