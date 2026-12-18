// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_801320A8(void *arg0, s32 arg1) {
    extern s32 (*lbl_801FFDC8)(s32, s32);
    if (((s32 (*)(s32, s32)) lbl_801FFDC8) == NULL) {
        return 0;
    }
    return lbl_801FFDC8(arg1, M2C_FIELD(arg0, s32 *, 0x18));
}
