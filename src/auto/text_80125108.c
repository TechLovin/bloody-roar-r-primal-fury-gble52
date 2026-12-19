// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
M2C_UNK fn_80124394(s32, s32, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK fn_80137D48();
M2C_UNK fn_80137D80();

void fn_80125108(s32 arg0, s32 arg1, u8 arg2, u8 arg3) {
    fn_80137D80();
    if (arg2 != 0) {
        fn_80124394(arg0, arg1, 0x15, 0, -1);
    }
    if (arg3 != 0) {
        fn_80124394(arg0, arg1, 0x16, 0, -1);
    }
    fn_80137D48();
}
