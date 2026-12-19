// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s32 OSDisableInterrupts();
extern volatile s16 lbl_801FFE3C;
extern volatile s32 lbl_801FFE40;
void fn_80137D1C(void) {
    s32 old = OSDisableInterrupts();
    lbl_801FFE40 = old;
    lbl_801FFE3C = 1;
}
