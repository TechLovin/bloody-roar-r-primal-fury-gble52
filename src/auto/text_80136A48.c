// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 *lbl_801FFDC4;
typedef struct { u8 pad[0x54]; s32 f54; u8 pad2[0xBC - 0x58]; } Ent80136A48;
extern Ent80136A48 lbl_801EFB48[];
extern u16 lbl_8017B1D0[];
extern f32 lbl_80201A40;
extern f32 lbl_80201A44;
void fn_80132478(s32, f32 *, u32, s32, s32, s32, f32, f32, f32);
static inline f32 clamp80136A48(f32 x) {
    if (x >= lbl_80201A40) x = lbl_80201A40;
    return x;
}
#pragma opt_common_subs off
void fn_80136A48(s32 arg0, s32 arg1, u32 arg2, s32 un, f32 f1, f32 f2, f32 f3) {
    f32 v[9];
    u8 *e = lbl_801FFDC4 + arg0 * 0xF0;
    if (f1 >= lbl_80201A40) f1 = lbl_80201A40;
    if (f2 >= lbl_80201A40) f2 = lbl_80201A40;
    if (f3 >= lbl_80201A40) f3 = lbl_80201A40;
    fn_80132478(arg1, v, arg2, un, (*(u32 *)(e + 0xEC) & 0x80000000) != 0,
                lbl_801EFB48[e[0xEA]].f54 == 1, f1, f2, f3);
    {
        s32 a = lbl_80201A44 * v[0], b = lbl_80201A44 * v[1], c = lbl_80201A44 * v[2];
        if (e[0xE5] == 0xFF || *(u16 *)(e + 0x4C) != (u16)a || *(u16 *)(e + 0x4E) != (u16)b || *(u16 *)(e + 0x50) != (u16)c) {
            *(u16 *)(e + 0x4C) = a; *(u16 *)(e + 0x4E) = b; *(u16 *)(e + 0x50) = c;
            *(u32 *)(e + 0x24) |= 1;
            e[0xE5] = 0;
        }
    }
    {
        s32 a = lbl_80201A44 * v[3], b = lbl_80201A44 * v[4], c = lbl_80201A44 * v[5];
        if (e[0xE6] == 0xFF || *(u16 *)(e + 0x52) != (u16)a || *(u16 *)(e + 0x54) != (u16)b || *(u16 *)(e + 0x56) != (u16)c) {
            *(u16 *)(e + 0x52) = a; *(u16 *)(e + 0x54) = b; *(u16 *)(e + 0x56) = c;
            *(u32 *)(e + 0x24) |= 2;
            e[0xE6] = 0;
        }
    }
    {
        s32 a = lbl_80201A44 * v[6], b = lbl_80201A44 * v[7], c = lbl_80201A44 * v[8];
        if (e[0xE7] == 0xFF || *(u16 *)(e + 0x58) != (u16)a || *(u16 *)(e + 0x5A) != (u16)b || *(u16 *)(e + 0x5C) != (u16)c) {
            *(u16 *)(e + 0x58) = a; *(u16 *)(e + 0x5A) = b; *(u16 *)(e + 0x5C) = c;
            *(u32 *)(e + 0x24) |= 4;
            e[0xE7] = 0;
        }
    }
    if (*(u32 *)(e + 0xEC) & 0x80000000) {
        u16 *p = lbl_8017B1D0 + ((arg2 >> 16) & 0xFF);
        *(u16 *)(e + 0xD0) = *p;
        *(u16 *)(e + 0xD2) = 0x20 - *p;
        *(u32 *)(e + 0x24) |= 0x200;
    }
}
#pragma opt_common_subs reset
