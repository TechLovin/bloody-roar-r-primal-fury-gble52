/* MSL/rand.c: 0x800EEEB0-0x800EEEDC. Metrowerks C library. */
#include "common.h"

void srand(s32 arg0) {
    extern s32 lbl_801FEF08;
    lbl_801FEF08 = arg0;
}

s32 rand(void) {
    extern u32 lbl_801FEF08;
    lbl_801FEF08 = (lbl_801FEF08 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FEF08 >> 0x10U) & 0x7FFF;
}
