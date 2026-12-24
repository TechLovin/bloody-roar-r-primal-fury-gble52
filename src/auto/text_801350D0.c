/* Functions from 0x801350D0 to 0x801352FC, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_801F0948[][16];
extern u8 lbl_801F09C8[];
void fn_801350D0(u8 arg0, u8 *arg1, u8 *arg2) {
    u8 *base = (u8 *)lbl_801F0948;
    u8 dst = *(u32 *)(arg1 + 0xF4);
    u8 src = *(u32 *)(arg2 + 0xF4);
    if (arg0 < 0x40) {
        u8 i = arg0 & 0x1F;
        u8 (*t)[0x86] = (u8 (*)[0x86])(base + 0x43E0);
        (base + dst * 0x86 + i)[0x43C0] = (base + src * 0x86 + i)[0x43C0];
        t[dst][i] = t[src][i];
        return;
    }
    if ((u8)(arg0 - 0x80) <= 1) {
        u8 i = arg0 & 0xFE;
        u8 (*t)[0x86] = (u8 (*)[0x86])(base + 0x43C1);
        (base + dst * 0x86 + i)[0x43C0] = (base + src * 0x86 + i)[0x43C0];
        t[dst][i] = t[src][i];
        return;
    }
    if ((u8)(arg0 - 0x84) <= 1) {
        u8 i = arg0 & 0xFE;
        u8 (*t)[0x86] = (u8 (*)[0x86])(base + 0x43C1);
        (base + dst * 0x86 + i)[0x43C0] = (base + src * 0x86 + i)[0x43C0];
        t[dst][i] = t[src][i];
        return;
    }
    (base + dst * 0x86 + arg0)[0x43C0] = (base + src * 0x86 + arg0)[0x43C0];
}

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

