/* Functions from 0x801350D0 to 0x801352FC, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_801F0948[][16];
extern u8 lbl_801F09C8[];
void fn_801351EC(u8 arg0, u8 arg1, u8 arg2) {
    if (arg1 != 0xFF) {
        lbl_801F0948[arg1][arg0] = arg2;
    } else {
        lbl_801F09C8[arg0] = arg2;
    }
}

u8 fn_80135230(u8 arg0, u8 arg1) {
    if (arg1 != 0xFF) {
        return lbl_801F0948[arg1][arg0];
    }
    return lbl_801F09C8[arg0];
}

extern u8 lbl_801F6E88[][16];
extern u8 lbl_801F6F08[];
void fn_80135274(u8 arg0, u8 arg1, u8 arg2) {
    if (arg1 != 0xFF) {
        lbl_801F6E88[arg1][arg0] = arg2;
    } else {
        lbl_801F6F08[arg0] = arg2;
    }
}

extern u8 lbl_801F6E88[][16];
extern u8 lbl_801F6F08[];
u8 fn_801352B8(u8 arg0, u8 arg1) {
    if (arg1 != 0xFF) {
        return lbl_801F6E88[arg1][arg0];
    }
    return lbl_801F6F08[arg0];
}

