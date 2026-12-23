// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u32 w0; u32 w1; } In129230;
typedef struct { u8 pad[0xEC]; u32 unkEC; u32 unkF0; u32 unkF4; u32 *unkF8; u8 pad2[0x408 - 0xFC]; } Ent129230;

extern u32 fn_8012C568(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80124284(void *, void *);
extern Ent129230 *lbl_801FFCE8;
void fn_80129230(u8 *arg0, In129230 *arg1) {
    u32 r;
    s32 sum;
    u8 v;

    sum = arg0[0x133] + (s8)((arg1->w0 >> 8) & 0xFF);
    if (0 > sum) {
        v = 0;
    } else if (sum > 0x7F) {
        v = 0x7F;
    } else {
        v = sum;
    }
    if (arg0[0x11D] != 0) {
        v |= 0x80;
    }
    *(arg0 + 0x11C) = 1;
    r = fn_8012C568(arg1->w0 >> 16, (arg1->w1 >> 16) & 0xFF, arg1->w1 >> 24, *(u16 *)(arg0 + 0x100), v & 0xFF,
                    (*(u32 *)(arg0 + 0x158) >> 16) & 0xFF, (*(u32 *)(arg0 + 0x174) >> 16) & 0xFF, arg0[0x121],
                    arg0[0x122], arg0[0x123], arg1->w1 & 0xFFFF, arg0[0x120], 0, arg0[0x11E], arg0[0x11F],
                    arg0[0x197] == 0);
    arg0[0x11C] = 0;
    if (r + 0x10000 != 0xFFFF) {
        *(u32 *)(arg0 + 0x108) = lbl_801FFCE8[(u8)r].unkF8[2];
        lbl_801FFCE8[(u8)r].unkF0 = *(u32 *)(arg0 + 0xF4);
        if (*(u32 *)(arg0 + 0xEC) + 0x10000 != 0xFFFF) {
            lbl_801FFCE8[(u8)r].unkEC = *(u32 *)(arg0 + 0xEC);
            lbl_801FFCE8[(u8)*(u32 *)(arg0 + 0xEC)].unkF0 = r;
        }
        *(u32 *)(arg0 + 0xEC) = r;
        if (arg0[0x11D] != 0) {
            fn_80124284(&lbl_801FFCE8[(u8)r], arg0);
        }
    } else {
        *(s32 *)(arg0 + 0x108) = -1;
    }
}
