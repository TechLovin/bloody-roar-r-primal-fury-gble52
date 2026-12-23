// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80136DE0(u8 arg0) {
    extern void fn_80132294(void *);
    extern char lbl_801EFB48[];
    fn_80132294(lbl_801EFB48 + arg0 * 0xBC);
}
