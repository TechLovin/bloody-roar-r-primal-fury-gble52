// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80137D48(void) {
    M2C_UNK OSRestoreInterrupts(s32);
    extern u16 lbl_801FFE3C;
    extern s32 lbl_801FFE40;
    u16 temp_r3;

    temp_r3 = lbl_801FFE3C - 1;
    lbl_801FFE3C = temp_r3;
    if (temp_r3 == 0) {
        OSRestoreInterrupts(lbl_801FFE40);
    }
}
