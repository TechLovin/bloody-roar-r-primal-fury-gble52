// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot6080 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 mode;
    u8 padA[6];
    u32 f10;
    u8 pad14[0x34];
    u32 f48;
    u8 pad4C[0xF];
    u8 f5B;
    s32 next;
} Slot6080;
extern Slot6080 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
void fn_80136EB8(u32, u32, u32, u8, s32, s32);
void fn_801368A4(u32, u32);

static inline s32 find6080(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void fn_80126080(u32 arg0, u32 a, u32 b, u32 c, u32 d) {
    s32 i;
    s32 idx;
    fn_80137D80();
    idx = -1;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            idx = i;
            break;
        }
    }
    if ((u32)(idx + 0x10000) != 0xFFFF) {
        u8 *m = &lbl_801E2730[idx].mode;
        switch (*m) {
        case 0:
            a <<= 1;
            b <<= 1;
            c <<= 1;
            d <<= 1;
            break;
        case 1:
            a = (a / 7) & ~7;
            b = ((b + 13) / 7) & ~7;
            c = (c / 7) & ~7;
            d = ((d + 13) / 7) & ~7;
            break;
        }
        if (b != 0) {
            fn_80136EB8(lbl_801E2730[idx].f10, a, b, lbl_801E2730[idx].f5B, 0, 0);
        }
        if (d != 0) {
            fn_80136EB8(lbl_801E2730[idx].f10, c, d, lbl_801E2730[idx].f5B, 0, 0);
        }
        if (*m == 1) {
            fn_801368A4(lbl_801E2730[idx].f48, *(u32 *)(lbl_801E2730[idx].f10 + 0x40000000) >> 24);
        }
    }
    fn_80137D48();
}
