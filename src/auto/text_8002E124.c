/* 0x8002E124-0x8002FD08. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
typedef struct UnkE {
    char pad0[0x8];
    int u8;
    char pad1[0x10];
    int u1C;
    int u20;
    int u24;
    char pad2[0x24];
    int u4C;
    int u50;
    int u54;
    int u58;
    char pad3[0x8];
    int u64;
    char pad4[4];
    int u6C;
} UnkE;
typedef struct UnkD {
    char pad[0x88];
    UnkE* a;
    UnkE* b;
    UnkE* c;
    UnkE* d;
    UnkE* e;
    UnkE* f;
} UnkD;
typedef struct F164Ctx { u8 pad0[0x10]; u8 *ents[0x17]; u8 pad6C[0xC4 - 0x6C]; u8 *pC4; u8 *pC8; u8 padCC[0xD8 - 0xCC]; s32 fD8; s32 fDC; u8 padE0[4]; s32 fE4; } F164Ctx;
typedef struct TblEnt8C { u8 pad[0x30]; u8 a, b, c, d; } TblEnt8C;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern s32 strlen(const char *);
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern char lbl_8017E350[];
void fn_800083A0(void *arg0);
s32 fn_800083E8(s32 arg0);
s32 fn_80008924(const char *fmt, ...);
s32 fn_8000CAD4(s32 arg0);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s32 fn_8003DED8(void *, s32);
extern void fn_8002E124(void *, s32);
s32 fn_80023F88(s32 arg0, u8 *arg1);
extern void fn_8002FBC8(void);
extern void fn_8002FBC8();
void fn_8002FC10(s32);
extern u8 lbl_801A8C74[];
extern s32 fn_800083E8(s32);
void fn_8002E124(void *arg0, s32 arg1) {
    extern char lbl_8017E350[];
    extern s32 lbl_801FF530;
    char *b = lbl_8017E350;
    s32 t;
    u8 *p;

    fn_8000CAD4(0x2000);
    t = fn_8000E06C(b, 0);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0x14), 0x800), 0x6D);
    fn_8000E338(t);
    fn_8000CAD4(0);
    p = fn_8006C780((s32)(b + 0x24), 5, 0);
    if (p != NULL) {
        *(s32 *)(*(u8 **)(p + 0x18) + 0x68) = arg1;
    }
    lbl_801FF530 = (s32)arg0;
}

s32 fn_8002E1D0(u8 *arg0, u8 *arg1) {
    extern s32 fn_8003DED8(void *);
    extern void fn_8002EE2C(void *, u8 *);
    extern u8 *lbl_801FF530;
    u8 *p = arg1;
    *(s32 *)(arg0 + 0xCC) = 0;
    *(s32 *)(arg0 + 0xD0) = 0;
    *(s32 *)(arg0 + 0xD4) = 0;
    *(s32 *)(arg0 + 0xD8) = 0x1D;
    *(s32 *)(arg0 + 0xDC) = 0;
    *(s32 *)(arg0 + 0xE0) = 0;
    *(s32 *)(arg0 + 0xE4) = 0;
    *(s32 *)(arg0 + 0xF8) = 0;
    arg0[0xFC] = 0x20;
    arg0[0xFD] = 0x20;
    arg0[0xFE] = 0x20;
    arg0[0xFF] = 0;
    *(s32 *)(arg0 + 0xE8) = *(s32 *)(lbl_801FF530 + 0x3C);
    *(s32 *)(arg0 + 0xEC) = *(s32 *)(lbl_801FF530 + 0x48);
    *(s32 *)(arg0 + 0xF0) = *(s32 *)(lbl_801FF530 + 0x58);
    *(s32 *)(arg0 + 0xF4) = fn_8003DED8(lbl_801FF530);
    fn_8002EE2C(arg0, p + 0);
    return 0;
}

s32 fn_8002E280(u8 *arg0) {
    extern u8 lbl_801788C8[];
    extern u8 lbl_801A8D78[];
    extern void fn_800083E8(s32);
    u8 *tbl = lbl_801788C8;
    s32 flags = *(s32 *)(arg0 + 0xCC);
    if (flags & 1) {
        s32 i;
        s32 *var_r8;
        f32 *var_r9;
        *(s32 *)(arg0 + 0xDC) -= 1;
        *(s32 *)(arg0 + 0xD8) -= 1;
        if (*(s32 *)(arg0 + 0xDC) < 0) {
            *(s32 *)(arg0 + 0xDC) = 0x16;
        }
        if (*(s32 *)(arg0 + 0xD8) < 0) {
            *(s32 *)(arg0 + 0xD8) = 0x2C;
        }
        if (*(s32 *)(arg0 + 0xD8) == 0x1C) {
            *(s32 *)(arg0 + 0xCC) &= ~1;
            *(s32 *)(arg0 + 0xCC) |= 4;
        }
        var_r8 = (s32 *)(tbl + 0xE4);
        var_r9 = (f32 *)(tbl + 0x140);
        for (i = 0; i < 0x17; i++) {
            s32 v;
            u8 *e;
            s32 idx = *(s32 *)(arg0 + 0xDC) + i;
            if (idx > 0x16) {
                idx -= 0x17;
            }
            e = *(u8 **)(arg0 + idx * 4 + 0x10);
            v = *(s32 *)(e + 0x64);
            *(s32 *)(e + 0x50) = (v * i - v) << 16;
            *(s32 *)(e + 0x58) = 0x018C0000;
            *(s32 *)(e + 0x60) = *var_r8;
            *(f32 *)(e + 0xF4) = *var_r9;
            *(s32 *)(e + 0x38) = 3;
            *(s32 *)(e + 0x28) = 3;
            *(s32 *)(e + 0x24) = 3;
            *(s32 *)(e + 8) |= 0x16;
            if (i == 0) {
                u8 *t = tbl + *(s32 *)(arg0 + 0xD8) * 4;
                *(s16 *)(e + 0xE0) = t[0x30];
                e[0xE8] = t[0x31];
                e[0xE9] = t[0x32];
                e[0xEA] = t[0x33];
                if (e[0xE9] == 0xFF) {
                    *(s32 *)(e + 4) |= 0x10000;
                } else {
                    *(s32 *)(e + 4) &= 0xFFFEFFFF;
                }
            }
            var_r8++;
            var_r9++;
        }
        *(s32 *)(arg0 + 0xE0) = 3;
        *(s32 *)(lbl_801A8D78 + 0x60) = 4;
        fn_800083E8(0x10000);
    } else if (flags & 2) {
        s32 i;
        s32 *var_r5;
        f32 *var_r6;
        *(s32 *)(arg0 + 0xDC) += 1;
        *(s32 *)(arg0 + 0xD8) += 1;
        if (*(s32 *)(arg0 + 0xDC) > 0x16) {
            *(s32 *)(arg0 + 0xDC) = 0;
        }
        if (*(s32 *)(arg0 + 0xD8) > 0x2C) {
            *(s32 *)(arg0 + 0xD8) = 0;
        }
        if (*(s32 *)(arg0 + 0xD8) == 0x1C) {
            *(s32 *)(arg0 + 0xCC) &= ~2;
            *(s32 *)(arg0 + 0xCC) |= 4;
        }
        var_r5 = (s32 *)(tbl + 0xE4);
        var_r6 = (f32 *)(tbl + 0x140);
        for (i = 0; i < 0x17; i++) {
            s32 v;
            u8 *e;
            s32 idx = *(s32 *)(arg0 + 0xDC) + i;
            if (idx > 0x16) {
                idx -= 0x17;
            }
            e = *(u8 **)(arg0 + idx * 4 + 0x10);
            v = *(s32 *)(e + 0x64);
            *(s32 *)(e + 0x50) = (v * i - v) << 16;
            *(s32 *)(e + 0x58) = 0x018C0000;
            *(s32 *)(e + 0x60) = *var_r5;
            *(f32 *)(e + 0xF4) = *var_r6;
            *(s32 *)(e + 0x38) = 3;
            *(s32 *)(e + 0x28) = 3;
            *(s32 *)(e + 0x24) = 3;
            *(s32 *)(e + 8) |= 0x16;
            if (i == 0x16) {
                s32 d8 = *(s32 *)(arg0 + 0xD8);
                s32 k = d8 + 0x16;
                u8 *t;
                if (k > 0x2C) {
                    k = d8 - 0x17;
                }
                t = tbl + k * 4;
                *(s16 *)(e + 0xE0) = t[0x30];
                e[0xE8] = t[0x31];
                e[0xE9] = t[0x32];
                e[0xEA] = t[0x33];
                if (e[0xE9] == 0xFF) {
                    *(s32 *)(e + 4) |= 0x10000;
                } else {
                    *(s32 *)(e + 4) &= 0xFFFEFFFF;
                }
            }
            var_r5++;
            var_r6++;
        }
        *(s32 *)(arg0 + 0xE0) = 3;
        *(s32 *)(lbl_801A8D78 + 0x60) = 5;
        fn_800083E8(0x10000);
    }
    return 0;
}

extern s32 lbl_801FF530;
extern void *fn_8004A0F4(u8 *, s32);
extern s32 fn_8002E64C();
extern s32 fn_8002F634(u8 *);
extern s32 fn_80023F88(s32, u8 *);
extern s32 fn_8002F164(F164Ctx *, s32);
extern s32 fn_8002E280();
extern s32 fn_8002F370(void *, s32);
extern u8 lbl_801788C8[];
extern f32 lbl_802004F4;
extern f32 lbl_802004F8;
s32 fn_8002E5A8(u8 *arg0, s32 arg1) {
    s32 t = *(s32 *)(arg0 + 0xD8);
    s32 w = t + 0x10;
    s32 v;
    if (w > 0x2C) {
        v = t - 0x1D;
    } else {
        v = w;
    }
    if (v == 0x2C) {
        fn_8002F634(arg0);
        fn_80023F88(lbl_801FF530, arg0 + 0xFC);
        return 1;
    }
    if (*(s32 *)(arg0 + 0xF8) == 3) {
        if (v < 0x16) {
            *(u32 *)(arg0 + 0xCC) |= 1;
        } else {
            *(u32 *)(arg0 + 0xCC) |= 2;
        }
        return 0;
    }
    return 0;
}

s32 fn_8002E64C(u8 *arg0, s32 arg1) {
    extern u8 lbl_801A8C74[];
    s32 idx;
    s32 res = 0;
    u32 flags = *(u32 *)(arg0 + 0xCC);
    u32 in;

    idx = *(s16 *)((u8 *)lbl_801FF530 + 4);
    if (flags & 3) {
        fn_8002E280(arg0, arg1);
        return 0;
    }
    if (!(flags & 4)) {
        if (*(s32 *)(arg0 + 0xE4) == 0) {
            in = *(u32 *)(&lbl_801A8C74[idx * 64 + 0x20]);
            if (in & 0x40001) {
                fn_8008F5E8(0x300, 0, 0x7F00, 0);
                *(s32 *)(arg0 + 0xDC) = *(s32 *)(arg0 + 0xDC) - 1;
                *(s32 *)(arg0 + 0xD8) = *(s32 *)(arg0 + 0xD8) - 1;
                if (*(s32 *)(arg0 + 0xDC) < 0) {
                    *(s32 *)(arg0 + 0xDC) = 0x16;
                }
                if (*(s32 *)(arg0 + 0xD8) < 0) {
                    *(s32 *)(arg0 + 0xD8) = 0x2C;
                }
                fn_8002F164((F164Ctx *)arg0, 1);
            } else if (in & 0x80002) {
                fn_8008F5E8(0x300, 0, 0x7F00, 0);
                *(s32 *)(arg0 + 0xDC) = *(s32 *)(arg0 + 0xDC) + 1;
                *(s32 *)(arg0 + 0xD8) = *(s32 *)(arg0 + 0xD8) + 1;
                if (*(s32 *)(arg0 + 0xDC) > 0x16) {
                    *(s32 *)(arg0 + 0xDC) = 0;
                }
                if (*(s32 *)(arg0 + 0xD8) > 0x2C) {
                    *(s32 *)(arg0 + 0xD8) = 0;
                }
                fn_8002F164((F164Ctx *)arg0, 0);
            }
        } else {
            *(s32 *)(arg0 + 0xE4) = *(s32 *)(arg0 + 0xE4) - 1;
        }
    }
    in = *(u32 *)(&lbl_801A8C74[idx * 64 + 0x28]);
    if (in & 0x100) {
        if (*(s32 *)(arg0 + 0xF8) < 4) {
            fn_8008F5E8(0x300, 1, 0x7F00, 0);
            *(s32 *)(arg0 + 0xF8) = *(s32 *)(arg0 + 0xF8) + 1;
            if (fn_8002E5A8(arg0, arg1) != 0) {
                res = 1;
            } else {
                fn_8002F370(arg0, 1);
                res = 0;
            }
        }
    } else if (in & 0x200) {
        if (*(s32 *)(arg0 + 0xF8) > 0) {
            fn_8008F5E8(0x300, 3, 0x7F00, 0);
            *(s32 *)(arg0 + 0xF8) = *(s32 *)(arg0 + 0xF8) - 1;
            fn_8002F370(arg0, 0);
        }
        if (*(u32 *)(arg0 + 0xCC) & 4) {
            *(u32 *)(arg0 + 0xCC) &= ~4;
        }
    }
    return res;
}

extern s32 fn_8002F7A4(u8 *);
s32 fn_8002E8A4(u8 *arg0, s32 arg1) {
    s32 r = 1;
    if (*(s32 *)(arg0 + 0xE0) != 0) {
        *(s32 *)(arg0 + 0xE0) = *(s32 *)(arg0 + 0xE0) - 1;
        return 1;
    }
    switch (*(s32 *)(arg0 + 0xD0)) {
    case 0:
        if (fn_8002E64C(arg0, arg1) != 0) {
            *(s32 *)(arg0 + 0xD0) = *(s32 *)(arg0 + 0xD0) + 1;
        }
        break;
    case 1:
        fn_8002F7A4(arg0);
        *(s32 *)(arg0 + 0xD0) = *(s32 *)(arg0 + 0xD0) + 1;
        break;
    case 2:
        r = 0;
        break;
    }
    return r;
}

extern char lbl_801FDF08, lbl_801FDF10, lbl_801FDF14, lbl_801FDF1C, lbl_801FDF24;
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
s32 fn_8002E95C(void) {
    s32 pad[2];
    fn_800A76F0(0x60, 0x1AE);
    fn_800A711C(0x10, 0x10, 0);
    fn_800A73DC(-0x7F01);
    fn_800A6B0C((u32)&lbl_801FDF08);
    fn_800A76F0(0xC8, 0x1AE);
    fn_800A711C(0x10, 0x10, 0);
    fn_800A73DC(0x40FF40FF);
    fn_800A6B0C((u32)&lbl_801FDF10);
    fn_800A76F0(0xE0, 0x1B2);
    fn_800A711C(0xC, 0xC, 0);
    fn_800A73DC(0x40FF40FF);
    fn_800A6B0C((u32)&lbl_801FDF14);
    fn_800A76F0(0x148, 0x1AE);
    fn_800A711C(0x10, 0x10, 0);
    fn_800A73DC(-0x7F01);
    fn_800A6B0C((u32)&lbl_801FDF1C);
    fn_800A76F0(0x1C0, 0x1AE);
    fn_800A711C(0x10, 0x10, 0);
    fn_800A73DC(0xFF4040FF);
    fn_800A6B0C((u32)&lbl_801FDF24);
    fn_800A76F0(0x1D8, 0x1B2);
    fn_800A711C(0xC, 0xC, 0);
    fn_800A73DC(0xFF4040FF);
    fn_800A6B0C((u32)&lbl_801FDF14);
    return 0;
}

s32 fn_8002EA94(void) {
    return 0;
}

s32 sprintf(char *s, const char *fmt, ...);
char *fn_8002EA9C(void *arg0, s32 arg1) {
    extern char lbl_801ABBD8[];
    extern char lbl_8017E350[];
    extern char lbl_801FDF88;
    char *buf = lbl_801ABBD8;
    char *fmts = lbl_8017E350;
    s32 f, c, h;
    switch (arg1) {
    case 3:
    case 0:
        f = *(s32 *)((char *)arg0 + 0xF0);
        c = (f % 60) * 100 / 60;
        h = f / 60 / 60;
        sprintf(buf, fmts + 0xC0, h, f / 60 - h * 60, c);
        break;
    case 1:
        sprintf(buf, &lbl_801FDF88, *(s32 *)((char *)arg0 + 0xE8));
        break;
    case 2:
        if (*(s32 *)((char *)arg0 + 0xEC) > 1) {
            sprintf(buf, fmts + 0xD0);
        } else {
            sprintf(buf, fmts + 0xDC);
        }
        break;
    }
    return buf;
}

extern char* lbl_8017E39C[];
extern char* lbl_8017E3D8[];
int fn_8002EBCC(UnkD* p, int idx) {
    UnkE* e;
    int n;
    int m;
    n = (strlen(lbl_8017E39C[idx]) / 2) << 5;
    e = p->a;
    e->u64 = n;
    e->u6C = 0x20;
    e->u4C = ((e->u64 / 2) + 0x20) << 16;
    e->u54 = 0xFFE00000;
    e->u50 = e->u4C;
    e->u58 = 0x300000;
    e->u24 = 0x32;
    e->u8 |= 0x02000000;
    e->u1C = 0x32;
    e = p->b;
    e->u64 = -n;
    e->u6C = 0x20;
    m = e->u64;
    e->u4C = (((-m / 2) - m) + 0x20) << 16;
    e->u54 = 0xFFE00000;
    e->u50 = e->u4C;
    e->u58 = 0x300000;
    e->u24 = 0x32;
    e->u8 |= 0x02000000;
    e->u1C = 0x32;
    e = p->c;
    e->u64 = 0x48;
    e->u6C = 0x20;
    e->u4C = ((e->u64 / 2) + 0x20) << 16;
    e->u54 = 0xFFE00000;
    e->u50 = e->u4C;
    e->u58 = 0x600000;
    e->u24 = 0x32;
    e->u8 |= 0x02000000;
    e->u1C = 0x32;
    e = p->d;
    e->u64 = -0x48;
    e->u6C = 0x20;
    m = e->u64;
    e->u4C = (((-m / 2) - m) + 0x20) << 16;
    e->u54 = 0xFFE00000;
    e->u50 = e->u4C;
    e->u58 = 0x600000;
    e->u24 = 0x32;
    e->u8 |= 0x02000000;
    e->u1C = 0x32;
    n = (strlen(lbl_8017E3D8[idx]) / 2) * 0xC;
    e = p->e;
    e->u64 = n;
    e->u6C = 0x20;
    e->u4C = ((e->u64 / 2) + 0x20) << 16;
    e->u54 = 0xFFE00000;
    e->u50 = e->u4C;
    e->u58 = 0xB00000;
    e->u24 = 0x32;
    e->u8 |= 0x02000000;
    e->u1C = 0x32;
    e = p->f;
    e->u64 = -n;
    e->u6C = 0x20;
    m = e->u64;
    e->u4C = (((-m / 2) - m) + 0x20) << 16;
    e->u54 = 0xFFE00000;
    e->u50 = e->u4C;
    e->u58 = 0xB00000;
    e->u24 = 0x32;
    e->u8 |= 0x02000000;
    e->u1C = 0x32;
    return 0;
}

typedef struct EE2CEnt {
    u8 pad0[4];
    u32 flags4;
    u32 flags8;
    u8 padC[0x10];
    s32 f1C;
    u8 pad20[8];
    s32 f28;
    u8 pad2C[0xC];
    s32 f38;
    u8 pad3C[0x10];
    s32 f4C;
    u8 pad50[0xC];
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[0x74];
    s32 fDC;
    s16 fE0;
    u8 padE2[6];
    u8 fE8;
    u8 fE9;
    u8 fEA;
    u8 padEB[5];
    f32 fF0;
    f32 fF4;
} EE2CEnt;
typedef struct EE2CCtx {
    EE2CEnt *a;
    EE2CEnt *b;
    EE2CEnt *c;
    EE2CEnt *d;
    EE2CEnt *list[0x17];
    EE2CEnt *g;
    EE2CEnt *h;
    EE2CEnt *i;
    EE2CEnt *j[3];
    u8 pad84[0xD8 - 0x84];
    s32 start;
    s32 fDC;
    s32 fE0;
    u8 padE4[0x10];
    s32 fF4;
    s32 fF8;
} EE2CCtx;
typedef struct EE2CCol {
    u8 r, g, b, a;
} EE2CCol;
typedef struct EE2CTbl {
    u8 pad0[0x30];
    EE2CCol col[0x2D];
    s32 x[0x17];
    f32 y[0x17];
} EE2CTbl;
s32 fn_8002EE2C(EE2CCtx *arg0, s32 arg1) {
    EE2CTbl *t = (EE2CTbl *)lbl_801788C8;
    EE2CEnt *o;
    s32 i;
    s32 k;
    s32 *x;
    f32 *y;
    EE2CEnt *p;

    arg0->a->fDC = ((s32 *)(lbl_8017E350 + 0x4C))[arg1];
    arg0->b->fDC = ((s32 *)(lbl_8017E350 + 0x98))[arg0->fF4];
    arg0->c->fDC = ((s32 *)(lbl_8017E350 + 0x88))[arg1];
    p = arg0->d;
    p->fDC = (s32)fn_8002EA9C(arg0, arg1);
    x = t->x;
    y = t->y;
    for (i = 0; i < 0x17; i++) {
        s32 idx = arg0->start + i;
        if (idx > 0x2C) {
            idx -= 0x2D;
        }
        o = arg0->list[i];
        o->f4C = (o->f64 * i - o->f64) << 16;
        o->f5C = 0;
        o->f60 = x[i];
        o->fF0 = 1.0f;
        o->fF4 = y[i];
        o->fE0 = t->col[idx].r;
        o->fE8 = t->col[idx].g;
        o->fE9 = t->col[idx].b;
        o->fEA = t->col[idx].a;
        o->f38 = 0x32;
        o->f28 = 0x32;
        o->flags8 |= 0x14;
        o->f1C = 0x32;
        if (o->fE9 == 0xFF) {
            o->flags4 |= 0x10000;
        } else {
            o->flags4 &= ~0x10000;
        }
    }
    p = arg0->g;
    p->f4C = (p->f64 + 0x20) << 16;
    p = arg0->h;
    p->f4C = (p->f64 + p->f64 / 2 + p->f64 + 0x20) << 16;
    p = arg0->i;
    k = p->f64 * 2;
    p->f4C = (k + k / 2 + p->f64 + 0x20) << 16;
    for (k = 0; k < 3; k++) {
        EE2CEnt *o2 = arg0->j[k];
        s32 w = (k == arg0->fF8) ? -1 : -0xE0;
        s32 v = o2->f64 * k;
        o2->f4C = (v + v / 2 + o2->f64 + 0x20) << 16;
        o2->f60 = w;
        o2->f28 = 0x32;
        o2->flags8 |= 4;
        o2->f1C = 0x32;
    }
    fn_8002EBCC((UnkD *)arg0, arg1);
    arg0->fE0 = 0x64;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    fn_800083E8(0x10000);
    return 0;
}

s32 fn_8002F164(F164Ctx *arg0, s32 arg1) {
    extern u8 lbl_801788C8[];
    extern u8 lbl_801A8D78[];
    extern void fn_800083E8(s32);
    s32 *var_r6 = (s32 *)(lbl_801788C8 + 0xE4);
    f32 *var_r7 = (f32 *)(lbl_801788C8 + 0x140);
    u8 *e;
    s32 i;
    s32 idx;
    s32 d8;
    u8 *t;
    u8 *a;

    for (i = 0; i < 0x17; i++) {
        s32 v;
        idx = arg0->fDC + i;
        if (idx > 0x16) {
            idx -= 0x17;
        }
        e = arg0->ents[idx];
        v = *(s32 *)(e + 0x64);
        *(s32 *)(e + 0x50) = (v * i - v) << 16;
        *(s32 *)(e + 0x58) = 0x018C0000;
        *(s32 *)(e + 0x60) = *var_r6;
        *(f32 *)(e + 0xF4) = *var_r7;
        *(s32 *)(e + 0x38) = 6;
        *(s32 *)(e + 0x28) = 6;
        *(s32 *)(e + 0x24) = 6;
        *(s32 *)(e + 8) |= 0x16;
        if (i == 0x16 && arg1 == 0) {
            d8 = arg0->fD8;
            idx = d8 + 0x16;
            if (idx > 0x2C) {
                idx = d8 - 0x17;
            }
            t = lbl_801788C8 + idx * 4;
            *(s16 *)(e + 0xE0) = t[0x30];
            e[0xE8] = t[0x31];
            e[0xE9] = t[0x32];
            e[0xEA] = t[0x33];
            if (e[0xE9] == 0xFF) {
                *(s32 *)(e + 4) |= 0x10000;
            } else {
                *(s32 *)(e + 4) &= 0xFFFEFFFF;
            }
        } else if (i == 0 && arg1 == 1) {
            t = lbl_801788C8 + arg0->fD8 * 4;
            *(s16 *)(e + 0xE0) = t[0x30];
            e[0xE8] = t[0x31];
            e[0xE9] = t[0x32];
            e[0xEA] = t[0x33];
            if (e[0xE9] == 0xFF) {
                *(s32 *)(e + 4) |= 0x10000;
            } else {
                *(s32 *)(e + 4) &= 0xFFFEFFFF;
            }
        }
        var_r6++;
        var_r7++;
    }
    if (arg1 != 0) {
        a = arg0->pC4;
        *(s32 *)(a + 0x68) = *(s32 *)(a + 0x64);
        *(s32 *)(a + 0x64) = 0x40;
        *(s32 *)(a + 0x3C) = 6;
        *(s32 *)(a + 8) |= 0x20;
    } else {
        a = arg0->pC8;
        *(s32 *)(a + 0x68) = *(s32 *)(a + 0x64);
        *(s32 *)(a + 0x64) = -0x40;
        *(s32 *)(a + 0x3C) = 6;
        *(s32 *)(a + 8) |= 0x20;
    }
    arg0->fE4 = 6;
    *(s32 *)(lbl_801A8D78 + 0x60) = 1;
    fn_800083E8(0x10000);
    return 0;
}

s32 fn_8002F370(void *a0, s32 arg1) {
    u8 *arg0 = a0;
    s32 *w = a0;
    u8 *tbl = lbl_801788C8;
    u8 *t;
    s32 idx;
    s32 v;
    s32 val;
    u8 *p;
    u8 *e;
    s32 i;
    if (arg1 != 0) {
        p = arg0;
        for (i = 0; i < 3; i++) {
            val = (i == w[0x3E]) ? -1 : -0xE0;
            e = *(u8 **)(p + 0x78);
            p += 4;
            *(s32 *)(e + 0x60) = val;
            *(s32 *)(e + 0x28) = 0x12;
            *(u32 *)(e + 8) |= 4;
        }
        v = w[0x36] + 0x10;
        if (v > 0x2C) idx = w[0x36] - 0x1D;
        else idx = v;
        t = tbl + idx * 4;
        e = (u8 *)w[0x1A + w[0x3E]];
        *(s16 *)(e + 0xE0) = t[0x30];
        e[0xE8] = t[0x31];
        e[0xE9] = t[0x32];
        e[0xEA] = t[0x33];
        *(s32 *)(e + 0x5C) = -0x100;
        *(s32 *)(e + 0x60) = -1;
        *(f32 *)(e + 0xF0) = lbl_802004F4;
        *(f32 *)(e + 0xF4) = lbl_802004F8;
        *(s32 *)(e + 0x38) = 0x12;
        *(s32 *)(e + 0x28) = 0x12;
        *(u32 *)(e + 8) |= 0x14;
        if (e[0xE9] == 0xFF) *(u32 *)(e + 4) |= 0x10000;
        else *(u32 *)(e + 4) &= 0xFFFEFFFF;
        arg0[w[0x3E] + 0xFB] = tbl[idx];
        *(s32 *)(arg0 + 0xE0) = 6;
        *(s32 *)(lbl_801A8D78 + 0x60) = 2;
        fn_800083E8(0x10000);
    } else {
        p = arg0;
        for (i = 0; i < 3; i++) {
            val = (i == w[0x3E]) ? -1 : -0xE0;
            e = *(u8 **)(p + 0x78);
            p += 4;
            *(s32 *)(e + 0x60) = val;
            *(s32 *)(e + 0x28) = 0x12;
            *(u32 *)(e + 8) |= 4;
        }
        e = (u8 *)w[0x1B + w[0x3E]];
        *(s32 *)(e + 0x60) = -0x100;
        *(s32 *)(e + 0x28) = 0x12;
        *(u32 *)(e + 8) |= 4;
        arg0[w[0x3E] + 0xFC] = 0x20;
        *(s32 *)(arg0 + 0xE0) = 6;
        *(s32 *)(lbl_801A8D78 + 0x60) = 3;
        fn_800083E8(0x10000);
    }
    return 0;
}

extern u8 lbl_801788C8[];
extern f32 lbl_802004F4;
extern f32 lbl_802004F8;
extern s32 fn_8003E2E0(void *);
s32 fn_8002F634(u8 *o) {
    s32 pad[2];
    u8 *tbl = lbl_801788C8;
    u8 *t;
    t = *(u8 **)(o + 0x78); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    t = *(u8 **)(o + 0x7c); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    t = *(u8 **)(o + 0x80); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    if (fn_8003E2E0(o + 0xFC) != 0) {
        f32 b;
        f32 a;
        u8 *q = o;
        s32 *ip = (s32 *)(tbl + 0x19c);
        int i;
        a = lbl_802004F4;
        b = lbl_802004F8;
        for (i = 0; i < 3; i++) {
            TblEnt8C *e;
            u8 *t2 = *(u8 **)(q + 0x6c);
            q += 4;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(s16 *)(t2 + 0xE0) = e->a;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(u8 *)(t2 + 0xE8) = e->b;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(u8 *)(t2 + 0xE9) = e->c;
            e = (TblEnt8C *)(tbl + *ip++ * 4);
            *(u8 *)(t2 + 0xEA) = e->d;
            *(s32 *)(t2 + 0x5C) = -0x80;
            *(s32 *)(t2 + 0x60) = -1;
            *(f32 *)(t2 + 0xF0) = a;
            *(f32 *)(t2 + 0xF4) = b;
            *(s32 *)(t2 + 0x38) = 0x12;
            *(s32 *)(t2 + 0x28) = 0x12;
            *(u32 *)(t2 + 8) |= 0x14;
            *(u32 *)(t2 + 4) &= 0xFFFEFFFF;
        }
    }
    *(s32 *)(o + 0xE0) = 0x12;
    *(s32 *)(lbl_801A8D78 + 0x60) = 6;
    fn_800083E8(0x10000);
    return 0;
}

extern s32 fn_8002F7E4(u8 *, s32);
s32 fn_8002F7A4(u8 *arg0) {
    *(s32 *)(arg0 + 0xE0) = 0x32;
    *(s32 *)(lbl_801A8D78 + 0x60) = 7;
    fn_800083E8(0x10000);
    return 0;
}

extern void fn_80041340(s32, s32);
extern void fn_8003B7E0(u8 *, s32);
s32 fn_8002F7E4(u8 *arg, s32 b) {
    u32 *a = (u32 *)arg;
    s32 *st = &lbl_801AAFF8.f10;
    s32 *p68c;
    s32 m;
    s32 s0, s1;
    if (*st == 2 || *st == 9 || (u32)(*st - 5) <= 2) {
        fn_80041340(0, a[6]);
    }
    p68c = (s32 *)((u8 *)&lbl_801AAFF8 + 0x68C);
    if (*p68c != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x200)) {
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x50) = 0xFF;
    }
    m = a[0] & 0x400000;
    a[0] = 0;
    if (b == 0 || m != 0) {
        a[0] |= 0x400000;
    }
    if (*st == 7) {
        a[0] |= 0x80000;
    } else {
        s0 = (*(s16 *)((u8 *)&lbl_801AAFF8 + 0xAA) == 2);
        s1 = (*(s16 *)((u8 *)&lbl_801AAFF8 + 0x21A) == 2);
        if (*(s16 *)((u8 *)&lbl_801AAFF8 + 0xAA) == 2) {
            a[0] |= 0x20;
        }
        if (s1) {
            a[0] |= 0x40;
        }
        if (s0 && !s1) {
            a[0] |= 0x10000;
        }
        if (!s0 && s1) {
            a[0] |= 0x20000;
        }
        if (s0 && s1) {
            a[0] |= 0x40000;
        }
        if (!s0 && !s1) {
            a[0] |= 0x80000;
        }
    }
    if ((s32)(a[6] + 1) >= *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) * 2 - 1) {
        a[0] |= 0x100000;
    }
    if ((s32)a[6] < 0) {
        a[0] |= 0x200000;
    }
    if (s0) {
        fn_8003B7E0((u8 *)&lbl_801AAFF8 + 0xA4, 0);
    }
    if (s1) {
        fn_8003B7E0((u8 *)&lbl_801AAFF8 + 0x214, 0);
    }
    switch (*(u32 *)((u8 *)&lbl_801AAFF8 + 0x60)) {
    case 0: a[4] = 0x4B0; break;
    case 1: a[4] = 0x960; break;
    case 2: a[4] = 0xE10; break;
    case 3: a[4] = 0x1518; break;
    case 4: a[4] = -1; break;
    case 5: a[4] = 0x3C; break;
    case 6: a[4] = -1; break;
    }
    if (*st == 5) {
        a[4] = 0xE10;
    }
    if (*p68c != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x2000)) {
        a[4] = -1;
    }
    if (*st != 4) {
        a[7] = *(u32 *)((u8 *)&lbl_801AAFF8 + 0x50);
    }
    a[8] = *(u32 *)((u8 *)&lbl_801AAFF8 + 0x68);
    if (*st == 6) {
        a[4] = 0xE10;
    }
    return 0;
}

void fn_8002FB00(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 4) = 0;
    *(s32 *)(arg0 + 8) = 0;
    *(s32 *)(arg0 + 0xC) = 0;
    *(s32 *)(arg0 + 0x14) = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x48);
    *(s32 *)(arg0 + 0x18) = 0;
    *(s32 *)(arg0 + 0x24) = 0;
    if (lbl_801AAFF8.f10 == 8 || lbl_801AAFF8.f10 == 9) {
        *(s32 *)(arg0 + 0x18) = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x70);
        if (*(s32 *)(arg0 + 0x18) < 0) {
            *(s32 *)(arg0 + 0x24) = 3;
        }
    }
    fn_8002F7E4(arg0, arg1);
    *(s32 *)(arg0 + 0x2C) = 0;
    *(s32 *)(arg0 + 0x30) = 0;
    *(s32 *)(arg0 + 0x28) = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x6C);
    fn_8004A0F4(arg0, arg1);
}

void fn_8002FBC8(void) {
    extern void *fn_8006C780(void *, s32, s32);
    extern char lbl_8017E454[];
    *(u32 *)&lbl_801AAFF8 |= 0x80;
    fn_800083A0(fn_8006C780(lbl_8017E454, 3, 0));
}

void fn_8002FC10(s32 arg0) {
    *(s32 *)(lbl_801A8D78 + 0x60) = arg0;
    fn_800083E8(0x4000);
}

void fn_8002FC40(s32 *arg0, s32 unused) {
    extern void fn_80008924(void *, ...);
    extern char lbl_8017E460[];
    extern char lbl_8017E490[];
    fn_80008924(lbl_8017E460, arg0[0], arg0[1], arg0[2], arg0[3], arg0[4], arg0[4] / 60, (arg0[4] % 60) * 100 / 60);
    fn_80008924(lbl_8017E490, arg0[5], arg0[6], arg0[7], arg0[8], arg0[9], arg0[10], arg0[11], arg0[12]);
}
