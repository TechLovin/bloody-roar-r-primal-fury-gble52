// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s32 fn_80121E90(s32, s32, s32);
extern s32 fn_80122088();
extern s32 fn_80122474();
extern s32 fn_8012C568();
extern u8 fn_801352B8(s32, s32);
s32 fn_801226B8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, u8 s8, u16 sC, u16 s10, u8 s14, s16 s18, u8 s1C, s32 s20) {
    u8 v = a1 + s18;
    s32 r;
    if (v > 0xFF) {
        v = 0xFF;
    }
    switch (a0 & 0xC000) {
    case 0x0:
        if (fn_801352B8(a6, a7) != 0) {
            r = fn_80121E90(a3 & 0x7F, a6, a7);
            if (r == -1) {
                r = -1;
            }
        } else {
            r = -1;
        }
        if (r != -1) {
            return r;
        }
        return fn_8012C568(a0, v, a2, a0, a3, a4, a5, a6, a7, s8, sC, s10, 1, s14, s1C, s20);
    case 0x4000:
        return fn_80122474(a0, v, a2, a0, a3, a4, a5, a6, a7, s8, sC, s10, 1, s14, s1C);
    case 0x8000:
        return fn_80122088(a0, v, a2, a0, a3, a4, a5, a6, a7, s8, sC, s10, s14);
    default:
        return -1;
    }
}
