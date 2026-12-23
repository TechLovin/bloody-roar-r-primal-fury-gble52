// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 lbl_801A3140[];
extern u32 lbl_801F6F48[][16];

static inline u32 fn_80135B2C_test(u8 a, u8 b, u8 c) {
    u32 mask = lbl_801A3140[a];
    u32 *p = &lbl_801F6F48[c][b];
    u32 val = *p;
    u32 hit = (mask & val) != 0;
    if (hit) {
        *p = val & ~mask;
    }
    return hit;
}

static inline s32 fn_80135B2C_test3(u8 a, u8 b, u8 c) {
    u32 mask = lbl_801A3140[a];
    u32 *p = &lbl_801F6F48[c][b];
    s32 hit = (mask & *p) != 0;
    if (hit) {
        *p &= ~mask;
    }
    return hit;
}

static inline u32 fn_80135B2C_test2(u8 a, u8 b, u8 c) {
    u32 mask = lbl_801A3140[a];
    u32 *p = &lbl_801F6F48[c][b];
    u32 val = *p;
    u32 hit = mask & val;
    if (hit != 0) {
        *p = val & ~mask;
    }
    return hit != 0;
}

u16 fn_80135B2C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    extern u16 fn_801352FC(s32, void *);
    extern u32 lbl_801A3140[];
    extern u8 lbl_801E24EC[];
    extern u32 lbl_801F6F48[][16];
    u32 idx = arg1;
    u32 mask = lbl_801A3140[arg1];
    u32 *p = &lbl_801F6F48[arg3][arg2];
    u32 v = *p;
    u32 hit = (mask & v) != 0;

    if (hit) {
        *p = v & ~mask;
    }
    if (hit == 0) {
        return *(u16 *)(lbl_801E24EC + arg0 * 0x90 + idx * 0x24 + 0x20);
    }
    return fn_801352FC(0, lbl_801E24EC + arg0 * 0x90 + idx * 0x24);
}
