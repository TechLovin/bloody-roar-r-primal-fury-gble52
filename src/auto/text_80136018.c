// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 fn_80135F08(s32);
extern void fn_80134AFC(s32, u8, u8, s16);
void fn_80136018(u8 *arg0, s32 arg1, s16 arg2) {
    s32 x;
    s16 v;
    s32 t;
    u8 a;
    if (arg2 < 0) {
        x = 0;
    } else {
        x = arg2;
        if (x > 0x3FFF) {
            x = 0x3FFF;
        }
    }
    v = x;
    t = fn_80135F08(arg1);
    if ((t >= 0xA2 || t < 0xA0) && (a = arg0[0x121]) != 0xFF) {
        fn_80134AFC(arg1, a, arg0[0x122], v);
    }
    return;
}
