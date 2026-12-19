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
    s32 i = 0;
    Slot125F20 *p = lbl_801E2730;
    s32 n;
    for (n = 8; n != 0; n--, i++, p++) {
        if (p->used != 0 && arg0 == p->id) {
            return i;
        }
    }
    return -1;
}
