// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u16 lbl_801FFE3C;
extern s32 lbl_801FFE40;
s32 OSDisableInterrupts(void);
void fn_80137D80(void) {
    u16 n = lbl_801FFE3C;
    lbl_801FFE3C = n + 1;
    if (n == 0) {
        lbl_801FFE40 = OSDisableInterrupts();
    }
}
