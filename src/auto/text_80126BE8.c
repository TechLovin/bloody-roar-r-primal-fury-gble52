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
    s32 t;
    Slot126BE8 *s;
    u32 id = arg0;
    s = lbl_801E2730;
    fn_80137D80();
    i = find126(id);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        u8 *p;
        if (s[i].used == 3) {
            t = fn_8012D98C(s[i].f54);
            s[i].f48 = t;
            if ((u32)(t + 0x10000) == 0xFFFF) {
                fn_80137D48();
                return 0;
            }
            s[i].f1C = 0;
            s[i].used = 1;
        }
        p = (u8 *)s + 0x5C;
        if ((u32)(*(s32 *)(p + i * 0x60) + 0x10000) != 0xFFFF) {
            ret = fn_80126BE8(*(s32 *)(p + i * 0x60));
        } else {
            ret = 1;
        }
    }
    fn_80137D48();
    return ret;
}
#pragma scheduling reset
