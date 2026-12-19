// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8013452C(u32, u8, u8, u8);
void fn_80134AFC(u32 arg0, u8 arg1, u8 arg2, u16 arg3) {
    if (arg1 != 0xFF) {
        u8 a = arg0;
        if (a < 0x40) {
            u8 t = a & 0x1F;
            fn_8013452C(t, arg1, arg2, (u8)(arg3 >> 7));
            fn_8013452C(t + 0x20, arg1, arg2, arg3 & 0x7F);
            return;
        }
        if ((u8)(arg0 - 0x80) <= 1) {
            u8 t2 = a & 0xFE;
            fn_8013452C(t2, arg1, arg2, (u8)(arg3 >> 7));
            fn_8013452C(t2 + 1, arg1, arg2, arg3 & 0x7F);
            return;
        }
        if ((u8)(arg0 - 0x84) <= 1) {
            u8 t3 = a & 0xFE;
            fn_8013452C(t3, arg1, arg2, (u8)(arg3 >> 7));
            fn_8013452C(t3 + 1, arg1, arg2, arg3 & 0x7F);
            return;
        }
        fn_8013452C(arg0, arg1, arg2, (u8)(arg3 >> 7));
    }
}
