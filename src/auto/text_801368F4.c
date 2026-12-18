/* Functions from 0x801368F4 to 0x80136A48, found by decomp-toolkit. */
#include "common.h"

typedef struct Ent801369EC {
    u8 pad[0xD0];
    s16 f0;
    s16 f2;
    u8 pad2[0x18];
    u32 flags;
} Ent801369EC;

extern Ent801369EC *lbl_801FFDC4;
void fn_801369EC(s32 arg0, u8 arg1) {
    if (arg1 == 0) {
        lbl_801FFDC4[arg0].flags |= 0x80000000;
        lbl_801FFDC4[arg0].f0 = 0x10;
        lbl_801FFDC4[arg0].f2 = 0x10;
        return;
    }
    lbl_801FFDC4[arg0].flags &= 0x7FFFFFFF;
}
