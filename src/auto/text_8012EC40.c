// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void fn_8012E9DC(u16, s32, s32, s32);
void fn_8012EC40(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 i;
    while (arg0[0] != 0xFFFF) {
        if (arg0[0] & 0x8000) {
            for (i = arg0[0] & 0x3FFF; i <= arg0[1]; i++) {
                fn_8012E9DC(i, arg1, arg2, arg3);
            }
            arg0 += 2;
        } else {
            fn_8012E9DC(*arg0++, arg1, arg2, arg3);
        }
    }
}
