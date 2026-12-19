// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 fn_80135F08(s32);
extern u16 fn_80134D28(s32, u8, u8);
u16 fn_80135F78(u8 *arg0, s32 arg1) {
    u32 var_r0;

    switch (fn_80135F08(arg1)) {
    case 0xA0:
        return *(s16 *)(arg0 + 0x1C8) * 2 + 0x2000;
    case 0xA1:
        return *(s16 *)(arg0 + 0x1D4) * 2 + 0x2000;
    default:
        if (arg0[0x121] != 0xFF) {
            var_r0 = fn_80134D28(arg1, arg0[0x121], arg0[0x122]);
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
}
