// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct E98C {
    char pad0[0x34];
    u32 unk34;
    char pad38[0xF4 - 0x38];
    u32 unkF4;
    char padF8[0x11C - 0xF8];
    u8 unk11C;
    u8 unk11D;
    char pad11E[0x408 - 0x11E];
} E98C;

extern E98C *lbl_801FFCE8;
s32 fn_8012D130(s32, s32, s32, s32);
u32 fn_80136468(s32);
void fn_801366CC(s32);
void fn_8012CA0C(E98C *, s32);
void fn_8012C46C(E98C *, s32);
void fn_8012CFA0(E98C *, s32, s32);
s32 fn_8012D98C(s32 arg0) {
    s32 i = fn_8012D130(arg0, 0xFF, 0xFFFF, 1);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        u8 one = 1;
        s32 zero = 0;
        lbl_801FFCE8[i].unk11C = one;
        lbl_801FFCE8[i].unk11D = one;
        fn_8012CA0C(&lbl_801FFCE8[i], one);
        lbl_801FFCE8[i].unkF4 = i | 0xFFFFFF00;
        if (fn_80136468(i) != 0) {
            fn_801366CC(i);
        }
        fn_8012C46C(&lbl_801FFCE8[i], 2);
        lbl_801FFCE8[i].unk34 = zero;
        fn_8012CFA0(&lbl_801FFCE8[i], arg0, zero);
    }
    return i;
}
