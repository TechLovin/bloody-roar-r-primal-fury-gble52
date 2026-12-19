// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u32 fn_8012E7AC(s32, s32, s32);
s32 fn_8012E94C(s32 arg0, s32 arg1, s32 arg2) {
    u8 i;
    for (i = 0; i < 0xF; i++) {
        if (fn_8012E7AC(arg0, arg1, arg2) != 0) {
            return 1;
        }
    }
    return 0;
}
