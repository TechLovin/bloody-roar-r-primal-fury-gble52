// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u8 pad0[0x118]; u32 unk118; u8 pad1[0x158-0x11C]; s32 unk158; u8 pad2[0x198-0x15C]; s32 unk198; s32 unk19C; s32 unk1A0; } T129;

extern u8* fn_80128AE4(void);
extern void fn_801361D4(u32*);
extern void fn_801361E4(u32*, void*);
extern s32 fn_8013622C(u32);
void fn_80129EB4(T129* arg0, u32* arg1, s32 arg2) {
    u32 sp1C;
    u32 pad[2];
    s32 div;
    u32 v;
    u32 r5;
    u8* tbl;
    u32 idx;
    u32 fr;

    sp1C = arg1[1] >> 16;
    if ((arg1[1] >> 8) & 1) {
        fn_801361D4(&sp1C);
    } else {
        fn_801361E4(&sp1C, arg0);
    }
    div = fn_8013622C(sp1C);
    if (div == 0) {
        div = 1;
    }
    r5 = arg1[0];
    v = (arg0->unk158 * ((r5 >> 8) & 0xFF)) >> 7;
    v += (r5 & 0xFF0000);
    if (v > 0x7F0000) {
        v = 0x7F0000;
    }
    if ((u16)((r5 >> 24) + ((arg1[1] & 0xFF) << 8)) != 0xFFFF) {
        tbl = fn_80128AE4();
        if (tbl != 0) {
            u32 a;
            idx = v >> 16;
            fr = v & 0xFFFF;
            if (idx < 0x7F) {
                a = tbl[idx];
                v = fr * (tbl[idx + 1] - a) + (a << 16);
            } else {
                v = tbl[idx] << 16;
            }
        }
    }
    arg0->unk19C = v;
    arg0->unk1A0 = arg2;
    arg0->unk198 = ((s32)v - arg2) / div;
    arg0->unk158 = arg2;
    arg0->unk118 = arg0->unk118 | 0x8000;
}
