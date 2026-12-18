// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 pad[0xAC]; s32 tbl[16]; } T8012A434;

extern s32 lbl_801E226C[];
extern u16 fn_80135F78(T8012A434*, s32);
s16 fn_8012A434(T8012A434* arg0, u32 arg1, u32 arg2) {
    s32 v;
    if (arg1 != 0) {
        v = fn_80135F78(arg0, arg2);
    } else {
        arg2 &= 0x1F;
        if (arg2 < 0x10) {
            v = arg0->tbl[arg2];
        } else {
            v = lbl_801E226C[arg2 - 16];
        }
    }
    return v;
}
