// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s32 lbl_801FFCF8;
extern s32 lbl_801FFCFC;
void fn_80123878(void *, s32, s32);

void fn_801239C8(void *arg0) {
    *(u64 *)((u8 *)arg0 + 0x24) = *(u64 *)&lbl_801FFCF8;
    *(u64 *)((u8 *)arg0 + 0x2C) = *(u64 *)&lbl_801FFCF8;
    fn_80123878(arg0, 0, 0);
    fn_80123878(arg0, 1, 0);
}
