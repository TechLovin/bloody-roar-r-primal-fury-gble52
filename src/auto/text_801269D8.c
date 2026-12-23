// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot2730 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x52];
    u8 f5B;
    s32 next;
} Slot2730;
extern Slot2730 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_80125F20(u32);
void fn_80126DE8(u32);
void fn_80136F60(u8);

static inline s32 find2730(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void fn_801269D8(u32 arg0) {
    s32 i;
    s32 j;
    u32 n;
    u8 *p;
    u8 *q;
    Slot2730 *s = lbl_801E2730;
    fn_80137D80();
    i = find2730(arg0);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        s32 *np;
        fn_80126DE8(arg0);
        p = (u8 *)s + 0x5B;
        fn_80136F60(p[i * 0x60]);
        q = (u8 *)s + 0x5C;
        np = (s32 *)(q + i * 0x60);
        n = *np;
        if ((u32)(n + 0x10000) != 0xFFFF) {
            fn_80137D80();
            j = fn_80125F20(n);
            if ((u32)(j + 0x10000) != 0xFFFF) {
                fn_80126DE8(n);
                fn_80136F60(p[j * 0x60]);
                np = (s32 *)(q + j * 0x60);
                if ((u32)(*np + 0x10000) != 0xFFFF) {
                    fn_801269D8(*np);
                }
                s[j].used = 0;
            }
            fn_80137D48();
        }
        s[i].used = 0;
    }
    fn_80137D48();
}
