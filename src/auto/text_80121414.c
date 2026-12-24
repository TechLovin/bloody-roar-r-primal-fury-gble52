// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct N1414 { struct N1414 *next; struct N1414 *prev; u32 val; } N1414;
extern u8 *lbl_801FFCA0;
extern void fn_8011F9D4(u8);
extern void fn_80121350(u8);
extern void fn_80120B1C(void *, void *);
extern void *fn_80120B90(N1414 *, u8, u32 *);

int fn_80121414(u8 arg0, u32 arg1) {
    u8 *p = lbl_801FFCA0 + arg0 * 0x38 + 0x14E8;
    u32 flag = 0;
    u32 q = (arg1 << 8) / 1000;
    N1414 *n;
    u32 v;
    while ((n = *(N1414 **)(p + 0x1C), v = (n == 0) ? 0 : n->val, v <= *(u32 *)(p + p[0x30] * 8 + 0x24))) {
        if (n != 0) {
            N1414 *nx = n->next;
            *(N1414 **)(p + 0x1C) = nx;
            if (nx != 0) (*(N1414 **)(p + 0x1C))->prev = 0;
        }
        if (n == 0) {
            u8 *b;
            u8 *t;
            u32 s;
            if (flag == 0) return 0;
            flag = 0;
            p[0x30] ^= 1;
            t = *(u8 **)(lbl_801FFCA0 + 0x118) + 0x14;
            *(u32 *)(p + p[0x30] * 8 + 0x24) = *(u32 *)(t + (arg0 << 2));
            *(u32 *)(p + p[0x30] * 8 + 0x20) = *(u32 *)(p + (p[0x30] ^ 1) * 8 + 0x20);
            b = lbl_801FFCA0 + arg0 * 0x38;
            if (*(u32 *)(b + 0x14E8) != 0) {
                *(u32 *)(b + 0x14EC) = *(u32 *)(b + 0x14E8);
                fn_8011F9D4(arg0);
                b = lbl_801FFCA0 + arg0 * 0x38 + 0x14E8;
                s = (q * ((*(u32 *)(b + 8) * 0xC00) / 60) / 8) * *(u16 *)(b + 0x32);
                *(u32 *)(b + b[0x30] * 8 + 0xC) = (s >> 8) & 0xFFFF;
                *(u32 *)(b + b[0x30] * 8 + 0x10) = s >> 24;
            }
            *(u16 *)(p + 0x34) += 1;
            fn_80121350(arg0);
        } else {
            void *r = fn_80120B90(n, arg0, &flag);
            if (r != 0) fn_80120B1C(p, r);
        }
    }
    return 1;
}
