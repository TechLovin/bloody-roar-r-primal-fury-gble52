/* Functions from 0x80136E14 to 0x80136EB8, found by decomp-toolkit. */
#include "common.h"
typedef struct Ent80136E14 {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x78 - 0x24];
    u32 f78;
    u8 pad7C[0x90 - 0x7C];
    u8 f90;
    u8 pad91[0xE8 - 0x91];
    u8 fE8;
    u8 padE9[0xF0 - 0xE9];
} Ent80136E14;

extern Ent80136E14 *lbl_801FFDC4;

s32 fn_80136E14(s32 arg0) {
    Ent80136E14 *e = &lbl_801FFDC4[arg0];
    if (e->fE8 != 2) {
        return 0;
    }
    switch (e->f90) {
    case 0:
    case 1:
    case 4:
    case 5: {
        u32 v = lbl_801FFDC4[arg0].f20;
        s32 base = ((v - lbl_801FFDC4[arg0].f78 * 2) >> 4) * 0xE;
        u32 r = v & 0xF;
        if (r >= 2) {
            base = r + base;
            base -= 2;
        }
        return base;
    }
    case 3:
        return e->f20 - e->f78;
    case 2:
        return e->f20 - (e->f78 >> 1);
    }
    return arg0;
}
