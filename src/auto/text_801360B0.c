/* Functions from 0x801360B0 to 0x8013613C, found by decomp-toolkit. */
#include "common.h"

u16 fn_801360B0(void) {
    extern u32 lbl_801FF010;
    lbl_801FF010 *= 0xA8351D63;
    return (u16) ((u32) lbl_801FF010 >> 6U);
}

extern s16 lbl_801A3188[];
s16 fn_801360D0(s32 arg0) {
    s16 *tbl = lbl_801A3188;
    u32 t = arg0 & 0xFFF;
    if (t < 0x400) {
        return tbl[t];
    }
    if (t < 0x800) {
        return tbl[0x3FF - (t & 0x3FF)];
    }
    if (t < 0xC00) {
        return -tbl[t & 0x3FF];
    }
    return -tbl[0x3FF - (t & 0x3FF)];
}

