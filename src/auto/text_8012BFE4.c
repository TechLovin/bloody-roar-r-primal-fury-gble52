// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Obj8012BFE4 {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
    u8 pad3C[0x14];
    u32 unk50;
    u8 pad54[8];
    u32 unk5C;
    u8 pad60[8];
    u8 unk68;
    u8 pad69[0x114 - 0x69];
    u32 unk114;
    u32 unk118;
} Obj8012BFE4;

void fn_8012C364(Obj8012BFE4 *);

void fn_8012BFE4(Obj8012BFE4 *arg0) {
    u32 done;
    *(u64 *)&arg0->unk114 |= 8;
    if (arg0->unk34 != 0) {
        if ((*(u64 *)&arg0->unk114 & 0x10000000000ULL) == 0) {
            if (arg0->unk68 != 0 && arg0->unk50 != 0) {
                arg0->unk38 = arg0->unk5C;
                arg0->unk34 = arg0->unk50;
                arg0->unk50 = 0;
                fn_8012C364(arg0);
                done = 1;
            } else {
                done = 0;
            }
            if (done == 0 && (*(u64 *)&arg0->unk114 & 4) != 0) {
                fn_8012C364(arg0);
            }
        } else {
            *(u64 *)&arg0->unk114 |= 0x40000000000ULL;
        }
    }
}
