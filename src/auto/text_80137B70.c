/* Functions from 0x80137B70 to 0x80137B9C, found by decomp-toolkit. */
#include "common.h"

s32 fn_80137B70(void) {
    extern s32 lbl_801FFE24;
    extern u8 lbl_801FFE44;
    return lbl_801FFE24 + ((u8) ((lbl_801FFE44 + 2) % 4) * 0x280);
}
