// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u32 a; u32 b; u32 c; s16 pos; s16 last; } LfoEnt;
typedef struct Chan {
    u8 _0[0x24];
    u32 t24; u32 t28; u8 _2c[8]; u32 t34;
    u8 _38[0x70];
    u8 a8; u8 _a9[0x6b];
    u64 flags;
    u8 _11c[5]; u8 b121; u8 b122; u8 _123[5];
    u32 _128; u8 _12c[4]; u16 h130; u8 _132pad; s8 b132;
    u8 _133; u8 b134; u8 b135; u8 _136[2];
    u32 w138; u32 w13c; u32 w140; u8 _144[1]; u8 b144; u8 b145; u8 _146[2];
    u32 w148; u32 w14c; u32 w150; s16 h154; u8 _156[0x1e];
    u32 w174; u32 w178; u32 w17c; u32 _180; u32 w184; u32 w188; u32 w18c;
    u8 _190[0x14]; u32 w1a4; u32 w1a8; u32 w1ac; u8 _1b0[4]; u32 w1b4; u8 _1b8[4]; u8 b1bc; u8 b1bd; u8 _1be[2];
    LfoEnt lfo[2];
    u8 _1d8[2]; u8 b1da; u8 b1db; u16 h1dc; u8 _1de[2];
    u8 w1e0[8]; u32 w1e8; u8 _1ec[0x1c]; s16 h208; u16 h20a; u8 _20c[0xc]; u32 w218;
    u8 _21c[0x1ec];
} Chan;
extern Chan *lbl_801FFCE8;
extern u32 lbl_801FFCF8, lbl_801FFCFC;
u32 fn_80136468(s32);
s16 fn_801360D0(u16, u32, u32);
void fn_8013691C(s32, u16);
void fn_80123878(void *, s32, s32);

void fn_80122884(s32 arg0) {
    Chan *c = (Chan *)((u8 *)lbl_801FFCE8 + arg0 * 0x408);
    if (fn_80136468(arg0) != 0 || c->t34 != 0) {
        u32 dt; u32 r30;
        s32 i;
        c->t24 = lbl_801FFCF8;
        dt = lbl_801FFCFC - c->t28;
        c->t28 = lbl_801FFCFC;
        for (i = 0; i < 2; i++) {
            if (c->lfo[i].b != 0) {
                c->lfo[i].a += dt;
                c->lfo[i].pos = fn_801360D0((u16)(((c->lfo[i].a % c->lfo[i].b) * 16) / (c->lfo[i].b >> 8)), c->lfo[i].a, c->lfo[i].b);
            }
        }
        r30 = 0;
        fn_80123878(c, 0, 0xF00);
        fn_8013691C(arg0, (u16)r30);
    }
    if (c->a8 != 0) {
        c->a8 = 0;
        c->w218 = 0x1fff;
    }
}
