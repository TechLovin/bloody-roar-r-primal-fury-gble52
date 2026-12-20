// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
M2C_UNK fn_80124394();
M2C_UNK fn_80137D48();
M2C_UNK fn_80137D80();

void fn_80125108(u8 arg0, u16 arg1, u8 arg2, u8 arg3) {
    extern void fn_80124394(u8, u16, u8, s8, s32);
    extern void fn_80137D48(void);
    extern void fn_80137D80(void);
    fn_80137D80();
    if (arg2) {
        fn_80124394(arg0, arg1, 0x15, 0, -1);
    }
    if (arg3) {
        fn_80124394(arg0, arg1, 0x16, 0, -1);
    }
    fn_80137D48();
}
