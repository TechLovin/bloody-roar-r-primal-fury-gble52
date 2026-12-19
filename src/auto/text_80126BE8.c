// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot126BE8 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x13];
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 pad55[7];
    s32 next;
} Slot126BE8;
extern Slot126BE8 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_8012D98C(u8);

static inline s32 find126(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

s32 fn_80126BE8(u32 arg0) {
    s32 ret = 0;
    s32 i;
    fn_80137D80();
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            break;
        }
    }
    if (i == 64) {
        i = -1;
    }
    if (i != -1) {
        if (lbl_801E2730[i].used == 3) {
            lbl_801E2730[i].f48 = fn_8012D98C(lbl_801E2730[i].f54);
            if (lbl_801E2730[i].f48 == -1) {
                fn_80137D48();
                return 0;
            }
            lbl_801E2730[i].f1C = 0;
            lbl_801E2730[i].used = 1;
        }
        if (lbl_801E2730[i].next != -1) {
            ret = fn_80126BE8(lbl_801E2730[i].next);
        } else {
            ret = 1;
        }
    }
    fn_80137D48();
    return ret;
}
