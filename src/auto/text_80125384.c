// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s32 lbl_801E223C[];
extern s32 lbl_801E225C[];
extern u8 lbl_801FFCD8[8];
extern u8 lbl_801FFCD0[8];
extern u8 lbl_801FFCC4[4][2];
void fn_80137D80(void);
void fn_80137D48(void);
void fn_80136D6C(u8, s32, s32);
void fn_80125384(u8 arg0, s32 arg1, s32 arg2) {
    fn_80137D80();
    lbl_801E223C[arg0] = 0;
    lbl_801E225C[arg0] = 0;
    lbl_801FFCD8[arg0] = 0xFF;
    lbl_801FFCD0[arg0] = 0xFF;
    lbl_801FFCC4[arg0][1] = 0;
    lbl_801FFCC4[arg0][0] = 0;
    fn_80137D48();
    fn_80136D6C(arg0, arg1, arg2);
}
