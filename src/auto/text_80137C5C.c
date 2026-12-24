// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80137C5C(s32 arg0) {
    M2C_UNK PPCSync();
    u32 DSPCheckMailToDSP();
    M2C_UNK DSPSendMailToDSP(s32);
    M2C_UNK fn_8012FA80(s32, s32);
    s32 fn_80137CD0();
    extern u16 lbl_801FFDAC;
    extern s32 lbl_801FFDB0;
    extern s32 lbl_801FFE28;
    s32 temp_r31;

    fn_8012FA80(arg0, fn_80137CD0());
    temp_r31 = lbl_801FFDB0;
    lbl_801FFE28 = 0;
    PPCSync();
    DSPSendMailToDSP(lbl_801FFDAC | 0xBABE0000);
    do {

    } while (DSPCheckMailToDSP() != 0U);
    DSPSendMailToDSP(temp_r31);
    do {

    } while (DSPCheckMailToDSP() != 0U);
}
