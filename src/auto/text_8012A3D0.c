// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u16 fn_80135F78(u8 *, u32);
extern u32 lbl_801E226C[];
u32 fn_8012A3D0(u8 *arg0, u32 arg1, u32 arg2) {
    if (arg1 != 0) {
        return fn_80135F78(arg0, arg2);
    }
    arg2 &= 0x1F;
    if (arg2 < 0x10) {
        return ((u32 *)(arg0 + 0xAC))[arg2];
    }
    return (lbl_801E226C - 0x10)[arg2];
}
