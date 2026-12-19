// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s8 fn_80135F08(s8);
void fn_80135034(u8 *arg0, s8 arg1, s32 arg2, u8 arg3, u32 arg4) {
    u32 idx;
    if (arg3 == 0) {
        arg0[0x22] = 0;
    }
    idx = arg0[0x22];
    if (idx < 4) {
        arg0[0x22] = idx + 1;
        if (arg4 == 0) {
            arg1 = fn_80135F08(arg1);
        } else {
            arg3 |= 0x10;
        }
        arg0[(u8)idx * 8] = arg1;
        arg0[(u8)idx * 8 + 1] = arg3;
        *(s32 *)&arg0[(u8)idx * 8 + 4] = arg2;
    }
}
