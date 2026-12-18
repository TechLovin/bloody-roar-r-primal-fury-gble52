/* Functions from 0x801368F4 to 0x80136A48, found by decomp-toolkit. */
#include "common.h"

typedef struct Ent801369EC {
    u8 pad0[0x24];
    u32 flags0[5];
    u32 unk38[(0xCC - 0x38) / 4];
    u16 unkCC;
    u16 unkCE;
    s16 f0;
    s16 f2;
    u8 pad2[0xE4 - 0xD4];
    u8 unkE4;
    u8 padE5[7];
    u32 flags;
} Ent801369EC;

extern Ent801369EC *lbl_801FFDC4;
extern u8 lbl_801FFDF0;
extern u16 lbl_801FF018[4];
extern u16 lbl_801FF020[4];
void fn_801368F4(s32 arg0) {
    lbl_801FFDC4[arg0].flags0[lbl_801FFDF0] |= 0x40;
}

void fn_8013691C(s32 arg0, u16 arg1) {
    Ent801369EC *e = &lbl_801FFDC4[arg0];
    if (arg1 >= 0x4000) {
        arg1 = 0x3FFF;
    }
    if (e->unkE4 == 0xFF || e->unk38[e->unkE4] != ((arg1 << 4) & 0xFFFF0)) {
        e->unk38[lbl_801FFDF0] = (arg1 << 4) & 0xFFFF0;
        e->flags0[lbl_801FFDF0] |= 8;
        e->unkE4 = lbl_801FFDF0;
    }
}

void fn_80136994(s32 arg0, u8 arg1) {
    Ent801369EC *e = &lbl_801FFDC4[arg0];
    e->unkCC = lbl_801FF018[arg1];
    e->flags0[0] |= 0x100;
}

void fn_801369C0(s32 arg0, u8 arg1) {
    Ent801369EC *e = &lbl_801FFDC4[arg0];
    e->unkCE = lbl_801FF020[arg1];
    e->flags0[0] |= 0x80;
}

void fn_801369EC(s32 arg0, u8 arg1) {
    if (arg1 == 0) {
        lbl_801FFDC4[arg0].flags |= 0x80000000;
        lbl_801FFDC4[arg0].f0 = 0x10;
        lbl_801FFDC4[arg0].f2 = 0x10;
        return;
    }
    lbl_801FFDC4[arg0].flags &= 0x7FFFFFFF;
}
