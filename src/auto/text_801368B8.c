// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8* lbl_801FFDC4;
extern u8 lbl_801FFDF0;
void fn_801320EC(u8*);
extern u8 *lbl_801FFDC4;
void fn_801320EC(u8 *);
void fn_801368B8(s32 arg0, s32 arg1, s32 arg2) {
    lbl_801FFDC4[arg0 * 0xF0 + 0xD4] = lbl_801FFDF0;
    fn_801320EC(lbl_801FFDC4 + arg0 * 0xF0);
}

