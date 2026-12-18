/* Functions from 0x80136458 to 0x801364A4, found by decomp-toolkit. */
#include "common.h"

void fn_80136458(s8 arg0) {
    extern s8 lbl_801FFDF0;
    lbl_801FFDF0 = arg0;
}

u8 fn_80136460(void) {
    extern u8 lbl_801FFDF0;
    return lbl_801FFDF0;
}

void fn_80136488(s32 arg0) {
    extern s32 lbl_801FFDC8;
    lbl_801FFDC8 = arg0;
}
