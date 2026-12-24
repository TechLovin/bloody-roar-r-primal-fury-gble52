// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 *fn_80128AE4(u16);
u32 fn_80129E34(u32 arg0, u16 arg1) {
    u8 *tbl;
    u32 idx;
    u32 a;
    u32 frac;
    u32 b;

    if (arg1 != 0xFFFF) {
        tbl = fn_80128AE4(arg1);
        if (tbl != NULL) {
            idx = arg0 >> 16;
            frac = arg0 & 0xFFFF;
            if (idx < 0x7F) {
                a = tbl[idx];
                b = (tbl + idx)[1];
                arg0 = (a << 16) + frac * (b - a);
            } else {
                arg0 = tbl[idx] << 16;
            }
        }
    }
    return arg0;
}
