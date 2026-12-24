// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80137D48(void);
void fn_80137D80(void);
void fn_80124394(s32, s32, s32, s32, s32);
extern void fn_80124394(s32, s32, s32, s32, s32);
extern void fn_80137D48(void);
extern void fn_80137D80(void);
void fn_801250A8(s32 arg0, s32 arg1, s32 arg2) {
    fn_80137D80();
    fn_80124394(arg0, arg1, arg2, 0, -1);
    fn_80137D48();
    return;
}
