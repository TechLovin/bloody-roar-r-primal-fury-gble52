// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Obj8012BF34 {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
    u8 pad3C[0x10];
    s32 unk4C;
    u8 pad50[4];
    u32 unk54;
    u8 pad58[8];
    u32 unk60;
    u8 pad64[4];
    u8 unk68;
    u8 pad69[0xA7];
    u32 unk110;
    u32 unk114;
} Obj8012BF34;

void fn_8012C364(Obj8012BF34 *);

void fn_8012BF34(Obj8012BF34 *arg0) {
    u32 done;
    if (arg0->unk4C == 1) {
        if (arg0->unk68 != 0 && arg0->unk54 != 0) {
            arg0->unk38 = arg0->unk60;
            arg0->unk34 = arg0->unk54;
            arg0->unk54 = 0;
            fn_8012C364(arg0);
            done = 1;
        } else {
            done = 0;
        }
        if (done == 0 && (*(u64 *)&arg0->unk114 & 0x40000) != 0) {
            fn_8012C364(arg0);
        }
    }
}
