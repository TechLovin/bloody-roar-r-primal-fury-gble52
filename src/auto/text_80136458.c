/* Functions from 0x80136458 to 0x801364A4, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u8 pad[0x1C];
    s32 f1C;
    u8 pad2[0xF0 - 0x20];
} Ent80136490;

void fn_80136458(s8 arg0) {
    extern s8 lbl_801FFDF0;
    lbl_801FFDF0 = arg0;
}

u8 fn_80136460(void) {
    extern u8 lbl_801FFDF0;
    return lbl_801FFDF0;
}

s32 fn_80136468(s32 arg0) {
    extern u8 *lbl_801FFDC4;
    return (lbl_801FFDC4 + arg0 * 0xF0)[0xE8] != 0;
}

void fn_80136488(s32 arg0) {
    extern s32 lbl_801FFDC8;
    lbl_801FFDC8 = arg0;
}

void fn_80136490(s32 arg0, s32 arg1) {
    extern u8 *lbl_801FFDC4;
    u8 *p = lbl_801FFDC4 + arg0 * 0xF0;
    *(s32 *)(p + 0x1C) = arg1;
}

