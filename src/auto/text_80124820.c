// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { char pad[0xF4]; u32 unkF4; char pad2[0x408 - 0xF8]; } Unk408;

s32 fn_80124820(s32 arg0, u32 arg1) {
    void fn_8012BF34();
    void fn_8012DAF4(u8);
    extern char *lbl_801FFCE8;
    switch (arg0) {
    case 0:
        if (arg1 == *(u32 *)(lbl_801FFCE8 + (u8) arg1 * 0x408 + 0xF4)) {
            fn_8012BF34();
        }
        break;
    case 1:
        fn_8012DAF4(arg1);
        break;
    }
    return 0;
}

