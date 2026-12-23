// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 lbl_801FFCC0;
extern char *lbl_801FFCE8;
extern u32 fn_8012CE70(void);
extern void fn_8012BFE4(char *);
s32 fn_80124308(void) {
    s32 pad[2];
    u8 i;
    s32 ret = 0;
    if (lbl_801FFCC0 != 0) {
        u32 v = fn_8012CE70();
        while (v + 0x10000 != 0xFFFF) {
            i = v;
            if (v == *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xF4)) {
                fn_8012BFE4(lbl_801FFCE8 + i * 0x408);
                ret = 1;
            }
            v = *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xEC);
        }
    }
    return ret;
}
