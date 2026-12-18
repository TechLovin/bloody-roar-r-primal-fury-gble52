// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_8012E614(u8 *, s32);
s32 fn_8012E768(u8 *arg0) {
    switch (arg0[0]) {
    case 0:
    case 1:
        return fn_8012E614(arg0, *(s32 *)(arg0 + 0x20));
    default:
        return 0;
    }
}
