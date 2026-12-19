// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_801375E0(s32, s32);
void fn_80137028(void **arg0, s32 *arg1) {
    u32 v = ((u32 *)*arg0)[1];
    s32 t = v >> 24;
    u32 n = v & 0xFFFFFF;
    switch (t) {
    case 0:
    case 1:
    case 4:
    case 5:
        n = (n + 13) / 7 * 4;
        n = n & ~7;
        break;
    case 2:
        n = n * 2;
        break;
    }
    *arg1 = fn_801375E0(*arg1, n);
}
