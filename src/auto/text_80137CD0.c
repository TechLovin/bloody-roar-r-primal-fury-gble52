// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 OSGetTick(void);
extern u32 lbl_801FFE34;
u32 fn_80137CD0(void) {
    return ((OSGetTick() - lbl_801FFE34) * 8) / ((*(u32 *)0x800000F8 / 4) / 125000);
}
