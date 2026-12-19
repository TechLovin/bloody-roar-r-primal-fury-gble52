// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct LNode { struct LNode *next; struct LNode *prev; u32 pad; u32 id; } LNode;
typedef struct Req {
    u32 f0; u16 f4; u16 f6; u32 f8; u16 fC; u16 fE;
    u32 f10; u16 f14; u16 f16; u8 f18; u8 f19; u8 pad1A[2];
    u32 f1C; u32 f20; u16 f24; u8 f26;
} Req;
extern LNode *lbl_801FFCBC;
extern LNode *lbl_801FFCB8;
extern u8 lbl_801D3DD8[];
extern void fn_80120190(u8, u16, u32, int);
extern void fn_80124E48(u8, u16, u32, int);
extern void fn_8011FFD0(void);
extern void fn_80124DB8(void);
extern void fn_80124DF0(u32, u32, u32);
extern void fn_80124D70(u32, u16);
extern s32 fn_8012F07C(u16, u16, u32, void *, int, u8);
extern s32 fn_8012F1BC(u16, u16, u32, void *, u8);

typedef struct Copy40 { u32 w[10]; } Copy40;

static inline s32 lookup(u32 h) {
    LNode *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == (h & 0x7FFFFFFF)) return *((u8 *)p + 9) | (h & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == (h & 0x7FFFFFFF)) return *((u8 *)p + 9) | (h & 0x80000000);
    }
    return -1;
}

void fn_8012032C(Req *r, s32 *out, u8 flag) {
    u8 *tbl = lbl_801D3DD8;
    u8 *e;
    s32 idx;
    u32 sp20[5];
    u16 sp2C;
    u16 sp2E;
    u8 sp30;
    u8 sp38;
    idx = lookup(r->f0);
    if (r->f26 & 4) {
        e = tbl + idx * 0x1868;
        *(u32 *)(e + 0x22B4) = r->f0;
        *(u32 *)(e + 0x22B8) = *(u32 *)((u8 *)r + 4);
        *(u32 *)(e + 0x22BC) = r->f8;
        *(u32 *)(e + 0x22C0) = *(u32 *)((u8 *)r + 0xC);
        *(u32 *)(e + 0x22C4) = r->f10;
        *(u32 *)(e + 0x22C8) = *(u32 *)((u8 *)r + 0x14);
        *(u32 *)(e + 0x22CC) = *(u32 *)((u8 *)r + 0x18);
        *(u32 *)(e + 0x22D0) = r->f1C;
        *(u32 *)(e + 0x22D4) = r->f20;
        *(u32 *)(e + 0x22D8) = *(u32 *)((u8 *)r + 0x24);
        e[0x22E0] = 1;
        *(s32 **)(e + 0x22DC) = out;
        e[0x22DA] &= ~4;
        *out = r->f0 | 0x80000000;
        return;
    }
    if (flag) {
        u16 v = r->f4;
        if (v < 5) v = 5;
        if (r->f26 & 1) fn_80120190(0, v, r->f0, 2);
        else if (r->f26 & 0x40) fn_80120190(0, v, r->f0, 3);
        else fn_80120190(0, v, r->f0, 1);
    } else {
        if (r->f26 & 1) fn_80124E48(0, r->f4, r->f0, 2);
        else if (r->f26 & 0x40) fn_80124E48(0, r->f4, r->f0, 3);
        else fn_80124E48(0, r->f4, r->f0, 1);
    }
    if (out == 0) return;
    if (r->f26 & 2) {
        if (lookup(r->f8) + 0x10000 != -1U) {
            if (flag) {
                fn_8011FFD0();
                fn_80120190(r->f18, r->fC, r->f8, 0);
                if (r->f26 & 0x10) {
                    u32 b = r->f20;
                    u32 a = r->f1C;
                    s32 i = lookup(r->f8);
                    if (i + 0x10000 != -1U) {
                        if (!(i & 0x80000000)) {
                            e = tbl + i * 0x1868;
                            *(u32 *)(e + 0x151C) = a;
                            *(u32 *)(e + 0x1520) = b;
                        } else {
                            e = tbl + (i & 0x7FFFFFFF) * 0x1868;
                            e[0x22DA] |= 0x10;
                            *(u32 *)(e + 0x22D0) = a;
                            *(u32 *)(e + 0x22D4) = b;
                        }
                    }
                }
                if (r->f26 & 0x20) {
                    u16 s = r->f24;
                    s32 i = lookup(r->f8);
                    if (!(i & 0x80000000)) {
                        e = tbl + i * 0x1868;
                        *(u16 *)(e + 0x291A) = s;
                        *(u16 *)(e + 0x2952) = s;
                        *(u16 *)(e + 0x298A) = s;
                        *(u16 *)(e + 0x29C2) = s;
                        *(u16 *)(e + 0x29FA) = s;
                        *(u16 *)(e + 0x2A32) = s;
                        *(u16 *)(e + 0x2A6A) = s;
                        *(u16 *)(e + 0x2AA2) = s;
                        *(u16 *)(e + 0x2ADA) = s;
                        *(u16 *)(e + 0x2B12) = s;
                        *(u16 *)(e + 0x2B4A) = s;
                        *(u16 *)(e + 0x2B82) = s;
                        *(u16 *)(e + 0x2BBA) = s;
                        *(u16 *)(e + 0x2BF2) = s;
                        *(u16 *)(e + 0x2C2A) = s;
                        *(u16 *)(e + 0x2C62) = s;
                    } else {
                        e = tbl + (i & 0x7FFFFFFF) * 0x1868;
                        e[0x22DA] |= 0x20;
                        *(u16 *)(e + 0x22D8) = s;
                    }
                }
            } else {
                fn_80124DB8();
                fn_80124E48(r->f18, r->fC, r->f8, 0);
                if (r->f26 & 0x10) fn_80124DF0(r->f8, r->f1C, r->f20);
                if (r->f26 & 0x20) fn_80124D70(r->f8, r->f24);
            }
            *out = r->f8;
        } else {
            *out = -1;
        }
        return;
    }
    sp20[0] = 4;
    if (r->f26 & 8) sp20[0] |= 0x10;
    if (r->f26 & 0x20) {
        sp20[0] |= 2;
        sp2C = r->f24;
    }
    if (r->f26 & 0x10) {
        sp20[0] |= 1;
        sp20[1] = r->f1C;
        sp20[2] = r->f20;
    }
    sp2E = r->fC;
    sp30 = r->f18;
    sp38 = 0;
    if (flag) {
        *out = fn_8012F07C(r->f14, r->f16, r->f10, sp20, 1, r->f19);
        if (*out + 0x10000 != -1U && (r->f26 & 0x80)) {
            s32 i = lookup(*out);
            if (i + 0x10000 != -1U) {
                if (!(i & 0x80000000)) {
                    e = tbl + i * 0x1868;
                    *(u32 *)(e + 0x151C) = 0;
                    *(u32 *)(e + 0x1520) = 0;
                } else {
                    e = tbl + (i & 0x7FFFFFFF) * 0x1868;
                    e[0x22DA] |= 0x10;
                    *(u32 *)(e + 0x22D0) = 0;
                    *(u32 *)(e + 0x22D4) = 0;
                }
            }
        }
    } else {
        *out = fn_8012F1BC(r->f14, r->f16, r->f10, sp20, r->f19);
        if (*out + 0x10000 != -1U && (r->f26 & 0x80)) fn_80124DF0(*out, 0, 0);
    }
}
