// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot632C {
    u32 id;
    u32 flags;
    u8 used;
    u8 state;
    u8 pad_a[2];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    s16 f20;
    u8 pad22[6];
    s16 f28[16];
    s32 f48;
    s32 f4C;
    s32 f50;
    u8 f54;
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 f5B;
    s32 f5C;
} Slot632C;
extern Slot632C lbl_801E2730[64];
extern u8 lbl_801FFCE4;
extern u8 lbl_801FFCE5;
extern u32 lbl_801FFD04;
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_80126740(s32, s32);
s32 fn_80126BE8(u32);
u8 fn_80136F40(s32);

u32 fn_8012632C(u8 a0, s32 a1, s32 a2, s32 a3, u8 a4, s8 a5, s8 a6, u8 a7, u8 a8, u8 a9, u32 flags, s32 a11, s32 a12, s16 *a13) {
    Slot632C *s = lbl_801E2730;
    Slot632C *p;
    Slot632C *e;
    u32 id;
    u32 i;
    u32 j;
    u32 ret;
    fn_80137D80();
    for (i = 0, p = s; i < 64; p++, i++) {
        if (p->used == 0) break;
    }
    if (i != 64) {
        do {
            id = lbl_801FFD04++;
            if ((u32)(id + 0x10000) == 0xFFFF) {
                id = lbl_801FFD04;
                lbl_801FFD04 = id + 1;
            }
            for (j = 0, p = s; j < 64; p++, j++) {
                if (p->used != 0 && id == p->id) break;
            }
        } while (j != 64);
        s[i].id = id;
        e = &s[i];
        ret = id;
        e->f10 = a1;
        e->f18 = fn_80126740(a2, flags);
        e->flags = flags;
        e->f14 = a2;
        e->f0C = a11;
        e->f48 = -1;
        if (flags & 1) {
            if (a13 != NULL) {
                s32 k;
                for (k = 0; k < 16; k++) {
                    e->f28[k] = a13[k];
                }
                e->f20 = 8;
            }
            s[i].state = 1;
        } else {
            e->state = 0;
        }
        s[i].f50 = a3;
        s[i].f5A = a9;
        s[i].f54 = a0;
        if (lbl_801FFCE5 != 0) {
            a5 = 0x40;
            a6 = 0;
        } else if (lbl_801FFCE4 == 0) {
            a6 = 0;
        }
        e = &s[i];
        e->f55 = a4;
        e->f56 = a5;
        e->f57 = a6;
        e->f58 = a7;
        e->f59 = a8;
        e->f4C = a12;
        e->f5C = -1;
        e->used = 3;
        e->f5B = fn_80136F40(-1);
        if (e->f5B != 0xFF) {
            if (!(flags & 0x10000) && fn_80126BE8(ret) == 0) {
                ret = -1;
            }
        } else {
            ret = -1;
        }
        if ((u32)(ret + 0x10000) == 0xFFFF) {
            e->used = 0;
        }
    } else {
        ret = -1;
    }
    fn_80137D48();
    return ret;
}
