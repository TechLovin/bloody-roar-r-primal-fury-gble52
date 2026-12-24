// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 *lbl_801FFCA0;
int fn_80120B90(int p, int q, u32 *r)
{
    if (*(u8 *)(p + 0x14) == 3) {
        *r |= 1;
        return 0;
    }
    return 0;
}
