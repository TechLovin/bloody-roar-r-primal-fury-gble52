// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { char b[0xBC]; } S_BC;

#pragma scheduling off
void fn_80136DAC(u8 arg0) {
    void fn_801321EC(void *);
    extern char lbl_801EFB48[];
    fn_801321EC(lbl_801EFB48 + arg0 * 0xBC);
}
#pragma scheduling reset
typedef struct { char d[0xBC]; } E80136DAC;
