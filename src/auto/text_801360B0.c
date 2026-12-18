/* Functions from 0x801360B0 to 0x8013613C, found by decomp-toolkit. */
#include "common.h"

u16 fn_801360B0(void) {
    extern u32 lbl_801FF010;
    lbl_801FF010 *= 0xA8351D63;
    return (u16) ((u32) lbl_801FF010 >> 6U);
}
