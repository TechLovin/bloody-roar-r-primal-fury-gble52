// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8012ECDC(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    u16 *p;

    if (arg0[0] != 0xFFFF) {
        p = arg0;
        while (p[0] != 0xFFFF) {
            p++;
        }
        p--;
        while (p >= arg0) {
            if (p != arg0) {
                if (p[-1] & 0x8000) {
                    for (i = (s16)p[0]; (s16)i >= (s16)(p[-1] & 0x3FFF); i--) {
                        fn_8012E9DC(i, arg1, arg2, arg3);
                    }
                    p -= 2;
                } else {
                    fn_8012E9DC(p[0], arg1, arg2, arg3);
                    p--;
                }
            } else {
                fn_8012E9DC(p[0], arg1, arg2, arg3);
                p--;
            }
        }
    }
}
