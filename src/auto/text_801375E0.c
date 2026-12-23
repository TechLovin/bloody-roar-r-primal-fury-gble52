// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void DCFlushRange(void *, u32);
s32 fn_80137204(void *, u8 *, u32, s32, s32, s32);
extern u8 *lbl_801FFE04;
u8 *fn_801375E0(void *arg0, u32 arg1) {
    u32 size = (arg1 + 0x1F) & ~0x1F;
    u8 *old;
    DCFlushRange(arg0, size);
    fn_80137204(arg0, lbl_801FFE04, size, 0, 0, 0);
    old = lbl_801FFE04;
    lbl_801FFE04 = old + size;
    return old;
}

