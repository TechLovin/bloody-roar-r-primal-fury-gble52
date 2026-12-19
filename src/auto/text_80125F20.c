/* Functions from 0x80125F20 to 0x80126080, found by decomp-toolkit. */
#include "common.h"
typedef struct Slot125F20 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x60 - 9];
} Slot125F20;
extern Slot125F20 lbl_801E2730[64];

s32 fn_80125F20(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}
