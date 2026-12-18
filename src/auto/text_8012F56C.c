// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8012F56C(void) {
    M2C_UNK DCFlushRangeNoSync(s32, M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern s32 lbl_801FFDB8;
    memset(lbl_801FFDB8, 0, 0x100);
    DCFlushRangeNoSync(lbl_801FFDB8, 0x100);
}
