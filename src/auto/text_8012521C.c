// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s32 fn_8011EE88(u32 arg0);
extern void fn_80136D44(u8, u32, s32, u32, s32);
extern void fn_80137D48(void);
extern void fn_80137D80(void);
extern s32 lbl_801E222C[];
extern u32 lbl_801E223C[];
extern s32 lbl_801E224C[];
extern u32 lbl_801E225C[];
extern u8 lbl_801FFCCC[8];
extern u8 lbl_801FFCD0[8];
extern u8 lbl_801FFCD4[8];
extern u8 lbl_801FFCD8[8];
void fn_8012521C(u8 arg0, u32 arg1, s32 arg2, u8 arg3, s32 arg4, u32 arg5, s32 arg6, u8 arg7, s32 arg8) {
    fn_80137D80();
    if (arg1 != 0U) {
        lbl_801FFCD8[arg0] = arg3;
        if (arg3 != 0xFF) {
            lbl_801FFCD4[arg0] = fn_8011EE88(arg4);
            lbl_801E223C[arg0] = arg1;
            lbl_801E222C[arg0] = arg2;
        }
    } else {
        lbl_801E223C[arg0] = 0;
        lbl_801FFCD8[arg0] = 0xFF;
    }
    if (arg5 != 0U) {
        lbl_801FFCD0[arg0] = arg7;
        if (arg7 != 0xFF) {
            lbl_801FFCCC[arg0] = fn_8011EE88(arg8);
            lbl_801E225C[arg0] = arg5;
            lbl_801E224C[arg0] = arg6;
        }
    } else {
        lbl_801E225C[arg0] = 0;
        lbl_801FFCD0[arg0] = 0xFF;
    }
    fn_80136D44(arg0, arg1, arg2, arg5, arg6);
    fn_80137D48();
}
