// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot126DE8 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x3f];
    s32 f48;
    u8 pad4C[0x10];
    s32 next;
} Slot126DE8;
extern Slot126DE8 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_80125F20(u32);
void fn_8012DA74(s32);

static inline s32 find126DE8(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void fn_80126DE8(u32 arg0) {
    s32 i;
    s32 j;
    s32 n;
    Slot126DE8 *s = lbl_801E2730;
    fn_80137D80();
    i = find126DE8(arg0);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        u8 *u = &s[0].used;
        u8 *e = u + i * 0x60;
        u8 t = *e;
        if (t == 1 || t == 2) {
            if (t == 2) {
                fn_8012DA74(s[i].f48);
            }
            *e = 3;
        }
        {
            s32 *q = &s[0].next;
            n = *(s32 *)((u8 *)q + i * 0x60);
            if ((u32)(n + 0x10000) != 0xFFFF) {
                fn_80137D80();
                j = fn_80125F20(n);
                if ((u32)(j + 0x10000) != 0xFFFF) {
                    u8 *f = u + j * 0x60;
                    u8 t2 = *f;
                    if (t2 == 1 || t2 == 2) {
                        if (t2 == 2) {
                            fn_8012DA74(s[j].f48);
                        }
                        *f = 3;
                    }
                    n = *(s32 *)((u8 *)q + j * 0x60);
                    if ((u32)(n + 0x10000) != 0xFFFF) {
                        fn_80126DE8(n);
                    }
                }
                fn_80137D48();
            }
        }
    }
    fn_80137D48();
}
