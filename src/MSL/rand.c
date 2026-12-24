/* MSL/rand.c: 0x800EEEB0-0x800EEEDC. Metrowerks C library. */
#include "common.h"

#pragma push
#pragma ppc_unroll_speculative on
void srand(s32 arg0) {
    extern s32 lbl_801FEF08;
    lbl_801FEF08 = arg0;
}
#pragma pop

#pragma push
#pragma ppc_unroll_speculative on
s32 rand(void) {
    extern u32 lbl_801FEF08;
    lbl_801FEF08 = (lbl_801FEF08 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FEF08 >> 0x10U) & 0x7FFF;
}
#pragma pop
