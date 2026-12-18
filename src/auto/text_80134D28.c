/* Functions from 0x80134D28 to 0x80135034, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_801F7148[][16];
extern u8 lbl_801F71C8[];
u8 *fn_80134FB4(u8 arg0, u8 arg1) {
    if (arg1 == 0xFF) {
        return &lbl_801F71C8[arg0];
    }
    return &lbl_801F7148[arg1][arg0];
}

void fn_80134FF0(u8 arg0, u8 arg1) {
    u8 *p;
    if (arg1 != 0xFF) {
        p = &lbl_801F7148[arg1][arg0];
    } else {
        p = &lbl_801F71C8[arg0];
    }
    *p = 2;
}

