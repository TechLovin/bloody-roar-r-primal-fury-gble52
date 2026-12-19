// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent801366F4 {
    u8 pad0[0x24];
    u32 flags;
    u8 pad28[0xA4 - 0x28];
    u8 fA4;
    u8 padA5[0xB8 - 0xA5];
    s32 fB8;
    s32 fBC;
    u16 fC0;
    s16 padC2;
    s32 fC4;
    u8 padC8[2];
    u8 fCA;
    u8 padCB[0xF0 - 0xCB];
} Ent801366F4;

extern Ent801366F4 *lbl_801FFDC4;
extern u8 lbl_801A28FC[];
u16 fn_8012E324(s32 arg0);
void fn_801366F4(s32 arg0, u16 *arg1, u8 arg2) {
    s32 v;
    u16 w;
    switch (arg2) {
    case 0:
        lbl_801FFDC4[arg0].fA4 = 0;
        lbl_801FFDC4[arg0].fB8 = arg1[0];
        lbl_801FFDC4[arg0].fBC = arg1[1];
        v = arg1[2] * 8;
        if ((u32)v > 0x7FFF) v = 0x7FFF;
        lbl_801FFDC4[arg0].fC0 = v;
        lbl_801FFDC4[arg0].fC4 = arg1[3];
        break;
    case 1:
    case 2:
        lbl_801FFDC4[arg0].fA4 = 1;
        lbl_801FFDC4[arg0].fCA = 0;
        if (arg2 == 1) {
            lbl_801FFDC4[arg0].fB8 = fn_8012E324(*(s32 *)&arg1[0]);
            lbl_801FFDC4[arg0].fBC = fn_8012E324(*(s32 *)&arg1[2]);
            v = (s32)arg1[4] >> 2;
            if ((u32)v > 0x3FF) v = 0x3FF;
            lbl_801FFDC4[arg0].fC0 = 0xC1 - lbl_801A28FC[v];
        } else {
            lbl_801FFDC4[arg0].fB8 = (u16)*(s32 *)&arg1[0];
            lbl_801FFDC4[arg0].fBC = (u16)*(s32 *)&arg1[2];
            w = arg1[4];
            lbl_801FFDC4[arg0].fC0 = w;
        }
        lbl_801FFDC4[arg0].fC4 = arg1[5];
        break;
    }
    lbl_801FFDC4[arg0].flags |= 0x10;
}
