// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { char b[0xBC]; } S_BC;

void fn_80136DAC(u8 arg0) {
    void fn_801321EC(void *, s32);
    extern char lbl_801EFB48[];
    s32 t = arg0 * 0xBC;
    fn_801321EC(lbl_801EFB48 + t, t);
}

