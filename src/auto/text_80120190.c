// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct LN { struct LN *next; u8 pad[5]; u8 b9; u8 pad2[2]; u32 id; } LN;
extern LN *lbl_801FFCB8;
extern LN *lbl_801FFCBC;
extern u8 lbl_801D3DD8[];
void fn_80124394(s8, s32, u8, s32, s32);

static inline s32 fn_80120190_find(u32 arg2) {
    u32 key = arg2 & 0x7FFFFFFF;
    LN *p;

    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == key) {
            return (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
        }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == key) {
            return (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
        }
    }
    return -1;
}

void fn_80120190(s8 arg0, s32 arg1, u32 arg2, s32 arg3) {
    u32 key = arg2 & 0x7FFFFFFF;
    u8 *base = lbl_801D3DD8;
    LN *p;
    s32 r;
    u8 *e;
    u8 *a;
    u8 *b;
    u8 *q;
    u32 i;
    u32 idx;

    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == key) {
            r = (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
            goto found;
        }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == key) {
            r = (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
            goto found;
        }
    }
    r = -1;
found:
    if ((u32)(r + 0x10000) != 0xFFFFFFFF) {
        if (!(r & 0x80000000)) {
            e = base + r * 0x1868;
            fn_80124394(arg0, arg1, e[0x22B0], arg3, arg2);
            q = e + 0x1400;
            a = q;
            b = q;
            for (i = 0; i < 0x40; i++) {
                if (a[0x324] != q[0xEB0]) {
                    fn_80124394(arg0, arg1, b[0x324], 0, -1);
                }
                a++;
                b++;
            }
            return;
        }
        idx = r & 0x7FFFFFFF;
        switch (arg3 & 0xF) {
        case 0:
            (base + idx * 0x1868)[0x22CC] = arg0;
            break;
        case 1:
            *(u32 *)(base + idx * 0x1868 + 0x22DC) = 0;
            break;
        case 2:
            (base + idx * 0x1868)[0x22DA] |= 8;
            (base + idx * 0x1868)[0x22CC] = arg0;
            break;
        case 3:
            (base + idx * 0x1868)[0x22DA] |= 0x80;
            (base + idx * 0x1868)[0x22CC] = arg0;
            break;
        }
    }
}
