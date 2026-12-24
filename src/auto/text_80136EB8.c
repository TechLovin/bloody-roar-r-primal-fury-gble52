// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void DCStoreRange(s32, s32);
extern void fn_80137204(s32, s32, s32, s32, s32, s32);
extern s32 fn_80137834(s32, void *);
void fn_80136EB8(s32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 sp20[8];
    s32 d;
    s32 p;
    d = fn_80137834(arg3, sp20);
    arg2 += arg1 & 0x1F;
    arg1 &= ~0x1F;
    arg2 = (arg2 + 0x1F) & ~0x1F;
    p = arg0 + arg1;
    DCStoreRange(p, arg2);
    fn_80137204(p, d + arg1, arg2, 1, arg4, arg5);
}
