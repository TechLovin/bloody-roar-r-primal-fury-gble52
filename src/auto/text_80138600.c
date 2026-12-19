/* Functions from 0x80138600 to 0x80138C9C, found by decomp-toolkit. */
#include "common.h"
typedef struct Rev80138790 {
    s32 i0, i1, lim0;
    u8 *buf0;
    f32 last0;
    s32 j0, j1, lim1;
    u8 *buf1;
    f32 last1;
    s32 k0, k1, lim2;
    u8 *buf2;
    f32 last2;
} Rev80138790;

typedef struct Obj80138790 {
    Rev80138790 b[3];
    u8 pad0xB4[0xB4];
    f32 unk168;
    f32 coef[3][3];
    f32 st[3];
    u8 pad19C[0x4];
    f32 unk19C;
    f32 unk1A0;
    s32 unk1A4;
    u8 pad1A8[4];
    f32 *start[3];
    f32 *cur[3];
} Obj80138790;
