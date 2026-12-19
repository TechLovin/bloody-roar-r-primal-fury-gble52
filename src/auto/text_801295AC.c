// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void fn_801361D4(u32 *);
extern void fn_801361E4(u32 *, void *);
void fn_801295AC(u8 *arg0, u32 *arg1) {
    u32 sp10;
    s8 var_r3;
    s8 var_r4;
    u32 temp_r3;

    if ((arg1[0] >> 24) & 3) {
        *(u64 *)(arg0 + 0x114) |= 0x4000;
    } else {
        *(u64 *)(arg0 + 0x114) &= ~0x4000ULL;
    }
    sp10 = arg1[1] >> 16;
    if ((arg1[1] >> 8) & 1) {
        fn_801361D4(&sp10);
    } else {
        fn_801361E4(&sp10, arg0);
    }
    if (sp10 != 0) {
        *(u64 *)(arg0 + 0x114) |= 0x2000;
        *(u32 *)(arg0 + 0x148) = sp10;
        temp_r3 = arg1[0];
        var_r4 = (s8)(temp_r3 >> 8);
        var_r3 = (s8)(temp_r3 >> 16);
        if (var_r4 < 0) {
            if (var_r3 < 0) {
                *(s8 *)(arg0 + 0x145) = -var_r3;
            } else {
                *(s8 *)(arg0 + 0x145) = var_r3;
            }
            *(s8 *)(arg0 + 0x144) = -var_r4;
            *(u32 *)(arg0 + 0x14C) = *(u32 *)(arg0 + 0x148) >> 1;
            return;
        }
        if (var_r3 < 0) {
            if (var_r4 == 0) {
                *(s8 *)(arg0 + 0x145) = -var_r3;
                *(u32 *)(arg0 + 0x14C) = *(u32 *)(arg0 + 0x148) >> 1;
            } else {
                *(s8 *)(arg0 + 0x145) = 0x64 - var_r3;
                var_r4 -= 1;
                *(u32 *)(arg0 + 0x14C) = 0;
            }
        } else {
            *(s8 *)(arg0 + 0x145) = var_r3;
            *(u32 *)(arg0 + 0x14C) = 0;
        }
        *(s8 *)(arg0 + 0x144) = var_r4;
        return;
    }
    *(u64 *)(arg0 + 0x114) &= ~0x2000ULL;
}
