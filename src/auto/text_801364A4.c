// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent801364A4 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[4];
    u32 flags[1];
    u8 pad28[0x48];
    s16 f70;
    u8 pad72[2];
    s32 v[8];
    u8 pad94[0x10];
    u8 fA4;
    u8 padA5[0x13];
    s32 fB8;
    s32 fBC;
    s16 fC0;
    u8 padC2[2];
    s32 fC4;
    u8 padC8[0x1C];
    u8 fE4, fE5, fE6, fE7;
    u8 padE8[4];
    s32 fEC;
} Ent801364A4;

typedef struct V8 { s32 a[8]; } V8;
extern Ent801364A4 *lbl_801FFDC4;
extern u8 lbl_801FFDF0;
void fn_80136994(s32, u8);
void fn_801369C0(s32, u8);
void fn_801369EC(s32, s32);
void fn_801364A4(s32 arg0, s16 arg1, s32 *arg2, u32 arg3, s32 arg4, s32 arg5, u32 arg6, s32 arg7) {
    u32 acc = 0;
    u8 i;
    s32 j = 0;
    for (i = 0; i <= lbl_801FFDF0; i++) {
        u32 *p = &lbl_801FFDC4[arg0].flags[j];
        j++;
        acc |= *p & 0x20;
        *p = 0;
    }
    lbl_801FFDC4[arg0].flags[0] = acc;
    lbl_801FFDC4[arg0].f1C = arg4;
    lbl_801FFDC4[arg0].f18 = arg5;
    lbl_801FFDC4[arg0].fEC = 0;
    lbl_801FFDC4[arg0].f70 = arg1;
    {
        Ent801364A4 *e = &lbl_801FFDC4[arg0];
        e->v[0] = arg2[0];
        e->v[1] = arg2[1];
        e->v[2] = arg2[2];
        e->v[3] = arg2[3];
        e->v[4] = arg2[4];
        e->v[5] = arg2[5];
        e->v[6] = arg2[6];
        e->v[7] = arg2[7];
    }
    if (arg3 != 0) {
        lbl_801FFDC4[arg0].fA4 = 0;
        lbl_801FFDC4[arg0].fB8 = 0;
        lbl_801FFDC4[arg0].fBC = 0;
        lbl_801FFDC4[arg0].fC0 = 0x7FFF;
        lbl_801FFDC4[arg0].fC4 = 0;
    }
    lbl_801FFDC4[arg0].fE4 = 0xFF;
    lbl_801FFDC4[arg0].fE5 = 0xFF;
    lbl_801FFDC4[arg0].fE6 = 0xFF;
    lbl_801FFDC4[arg0].fE7 = 0xFF;
    if (arg6 != 0) {
        fn_80136994(arg0, 0);
        fn_801369C0(arg0, 1);
    }
    fn_801369EC(arg0, arg7);
}
