/* Functions from 0x80136650 to 0x801366F4, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    char pad0[0x24];
    u32 flags[0x80 / 4];
    u8 stateA4;
    char padA5[0xC4 - 0xA5];
    s32 unkC4;
    char padC8[0xF0 - 0xC8];
} Ent_80136650;
extern Ent_80136650 *lbl_801FFDC4;
extern u8 lbl_801FFDF0;

void fn_80136650(s32 arg0) {
    Ent_80136650 *e = &lbl_801FFDC4[arg0];
    switch (e->stateA4) {
    case 0:
        e->unkC4 = 10;
        lbl_801FFDC4[arg0].flags[lbl_801FFDF0] |= 0x40;
        break;
    case 1:
        e->unkC4 = 10;
        lbl_801FFDC4[arg0].flags[lbl_801FFDF0] |= 0x40;
        break;
    }
}

void fn_801366CC(s32 arg0) {
    lbl_801FFDC4[arg0].flags[lbl_801FFDF0] |= 0x20;
}
