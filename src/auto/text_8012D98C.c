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
} E98C;

extern char *lbl_801FFCE8;
s32 fn_8012D130(s32, s32, s32, s32);
u32 fn_80136468(s32);
void fn_801366CC(s32);
void fn_8012CA0C(char *, s32);
void fn_8012C46C(char *, s32);
void fn_8012CFA0(char *, s32, s32);
s32 fn_8012D98C(s32 arg0) {
    s32 i = fn_8012D130(arg0, 0xFF, 0xFFFF, 1);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        s32 off = i * 0x408;
        (lbl_801FFCE8 + off)[0x11C] = 1;
        (lbl_801FFCE8 + off)[0x11D] = 1;
        fn_8012CA0C(lbl_801FFCE8 + off, 1);
        *(u32 *)((lbl_801FFCE8 + off) + 0xF4) = i | 0xFFFFFF00;
        if (fn_80136468(i) != 0) {
            fn_801366CC(i);
        }
        fn_8012C46C(lbl_801FFCE8 + off, 2);
        *(u32 *)((lbl_801FFCE8 + off) + 0x34) = 0;
        fn_8012CFA0(lbl_801FFCE8 + off, arg0, 0);
    }
    return i;
}
