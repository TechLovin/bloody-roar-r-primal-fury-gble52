/* 0x8002BAB4-0x8002E124. Original file name unknown; boundaries from constant pools. */
#include "common.h"

#define FLD(p, o, t) (*(t *)((u8 *)(p) + (o)))

typedef struct HudIcon { u8 pad0[4]; u32 flags; u8 pad8[8]; s32 unk10; s32 unk14; s32 unk18; u8 pad1C[0x40]; s32 unk5C; u8 pad60[0x89]; u8 unkE9; } HudIcon;
typedef struct HudCtr {
    HudIcon *a; HudIcon *b; HudIcon *c; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C;
    s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; s32 unk38; s32 unk3C; s32 unk40;
} HudCtr;
typedef struct HudSrc { u8 pad0[0x120]; u32 unk120; u32 unk124; u8 pad128[0x1c]; s16 unk144; s16 unk146; u8 pad148[0xf8]; s32 unk240; s32 unk244; u8 pad248[8]; s32 unk250; s32 unk254; } HudSrc;
typedef struct HudBar {
    u8 pad0[8]; s32 unk8; u8 padC[0x18]; s32 unk24; u8 pad28[0x14]; s32 unk3C; s32 unk40; u8 pad44[8];
    s32 unk4C; s32 unk50; u8 pad54[4]; s32 unk58; u8 pad5C[8]; s32 unk64; s32 unk68; u8 pad6C[4]; s32 unk70;
    u8 pad74[0x20]; f32 unk94; u8 pad98[0x14]; f32 unkAC; u8 padB0[4]; f32 unkB4; f32 unkB8; f32 unkBC; f32 unkC0;
    f32 unkC4; f32 unkC8; f32 unkCC; f32 unkD0;
} HudBar;
typedef struct HudGauge { HudBar *a; HudBar *b; HudBar *c; s32 unkC; } HudGauge;
typedef struct HudSelf { u8 pad0[4]; u32 flags; HudSrc *x; HudSrc *y; HudGauge g0; HudGauge g1; u8 pad30[0x88]; HudCtr c1; } HudSelf;

#define G51F ((s32 *)&lbl_801AAFF8)

#define BE_SC(n, d) ((f32)(n) * (100.0f / (f32)(d) / 100.0f))

#define BE_P(o, t, e, k) do { \
    *(f32 *)((o) + 0xAC) = (t); \
    *(f32 *)((o) + 0x94) = (t); \
    *(s32 *)((o) + 0x64) = (s32)(e); \
    *(s32 *)((o) + 0x4C) = ((k) - (s32)(e)) << 16; \
} while (0)

typedef struct { u8 pad[0x24]; s32 unk24; u8 pad2[4]; s32 unk2C; u8 pad3[4]; s32 unk34; s32 unk38; s32 unk3C; } fn_8002DE9C_Ent;
extern s32 lbl_8017E328[];
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
extern void fn_800A6CD8(s32, s32);
extern void fn_800A6050(s32);
typedef struct S8002BD0C {
    s32 state;
    s32 unk4;
    void *unk8;
    void *unkC;
    u8 pad10[0xC8];
    s32 unkD8, unkDC, unkE0, unkE4, unkE8, unkEC, unkF0, unkF4, unkF8;
    u8 padFC[0x20];
    s32 unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138, unk13C;
    s32 unk140, unk144, unk148, unk14C;
    u8 unk150[0x64];
    s32 unk1B4, unk1B8;
    u8 unk1BC[0x64];
} S8002BD0C;
extern u16 fn_8003A930(void *, s32);
void fn_800A5ED8(s32, s32);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u32 lbl_801A8C34[];
s32 *fn_80007F88(s32, void *, s32);
s32 fn_8002BBA8(s32 *arg0, u32 arg1);
s32 fn_8002BD0C(S8002BD0C *p, u32 arg);
extern s16 lbl_801AA1F8[];
void *memset(void *, int, unsigned long);
s32 *fn_80007EFC(s32 arg0, void *arg1, s32 arg2);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800085D0();
extern u8 lbl_801AA6A0[];
extern u8 lbl_801AA6A0[];
extern u8 lbl_801A8C74[];
void *fn_8002BAB4(s32 arg0, s32 arg1) {
    void *r;
    switch (arg0) {
    case 0:
        if (arg1 == 0) {
            r = fn_80007F88(9, fn_8002BBA8, 0x220);
        } else {
            r = fn_80007EFC(9, fn_8002BBA8, 0x220);
        }
        break;
    case 1:
        if (arg1 == 0) {
            r = fn_80007F88(9, fn_8002BD0C, 0x220);
        } else {
            r = fn_80007EFC(9, fn_8002BD0C, 0x220);
        }
        break;
    }
    if (r != NULL) {
        memset(r, 0, 0x220);
        ((s32 *)r)[2] = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x668);
        ((s32 *)r)[3] = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x66C);
        return r;
    }
    return NULL;
}

#define SETV(o, v) do { u8 *_o = (o); s32 _v; FLD(_o, 4, u32) &= ~0x8000; _v = (v); FLD(_o, 0x14, s32) = _v; FLD(_o, 0x10, s32) = _v; FLD(_o, 0x18, s32) = 0; } while (0)

#define CHK5(o) if (*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8) != 5) FLD(o, 4, u32) &= ~0x10000

extern f32 lbl_802004B0, lbl_802004BC, lbl_802004C0, lbl_802004D0, lbl_802004D4, lbl_802004D8, lbl_802004DC, lbl_802004E0;
extern f64 lbl_802004E8;
extern void fn_8002BEEC(void *);
extern void fn_8002C48C(void *);
extern void fn_8002CE14(void *);
extern s32 fn_8003FFA8(s32);
s32 fn_8002BBA8(s32 *arg0, u32 arg1) {
    s32 v = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8);
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0xF2: case 0xF3: case 0xF4: case 0xF5: case 0xF6: case 0xF7:
        break;
    case 0:
        arg0[0] = 1;
        break;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            if (v >= 1 && v <= 5) {
                fn_8002BEEC(arg0);
            }
            if (v >= 1 && v <= 5 && fn_8003FFA8(-1) == 0) {
                fn_8002C48C(arg0);
            }
            if (v >= 4 && v <= 5) {
                if (fn_8003FFA8(-1) == 0) {
                    fn_8002CE14(arg0);
                } else {
                    arg0[1] &= ~0x820;
                }
            }
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

void fn_80036C2C(char *arg0, s32 arg1);

static inline void hudUpdate(HudSelf *self, HudSrc *A, HudSrc *B, HudCtr *p, u32 flag)
{
    s32 hp = B->unk144 + B->unk146;
    if (A->unk254 > 0) {
        p->unk2C = A->unk254;
        p->unk3C = p->unk3C + A->unk254;
        p->unk40 = 60;
    }
    if (A->unk124 & 0x20000000) {
        if (hp > 1) {
            HudIcon *i;
            s32 t;
            s32 v;
            s32 pad[2];
            if (hp > 99) v = 99; else v = hp;
            if (p->unk28 != hp) {
                i = p->b;
                i->unkE9 = v % 10;
                i->flags &= ~0x8000;
                i->unk10 = i->unk14 = p->unk10;
                i->unk18 = 0;
            }
            t = v / 10;
            if (t != 0 && p->unk20 != t) {
                i = p->c;
                i->unkE9 = t;
                i->flags &= ~0x8000;
                i->unk10 = i->unk14 = p->unk14;
                i->unk18 = 0;
                p->unk20 = t;
            }
            if ((hp == 2 && hp != p->unk28) || (hp - p->unk28 != 1 && hp != p->unk28)) {
                HudIcon *i = p->a;
                i->flags &= ~0x8000;
                i->unk10 = i->unk14 = p->unk18;
                i->unk18 = 0;
                self->flags |= flag;
            }
            if (!(self->flags & flag)) {
                HudIcon *i = p->a;
                i->unk5C = -1;
                i->flags &= ~0x10000;
                i = p->b;
                i->flags &= ~0x10000;
                i = p->c;
                i->flags &= ~0x10000;
                self->flags |= flag;
            }
            {
                s32 m = p->unk24;
                if (hp > m) m = hp;
                p->unk24 = m;
            }
            if (A->unk254 > 0) {
                p->unk34 += A->unk254;
                p->unk38 = (p->unk34 > p->unk38) ? p->unk34 : p->unk38;
            }
            p->unk40 = 60;
        } else if (hp == 1) {
            if (A->unk254 > 0) {
                p->unk34 = A->unk254;
                p->unk38 = (p->unk34 > p->unk38) ? p->unk34 : p->unk38;
            }
            p->unk40 = 60;
        }
    }
    if ((self->flags & flag) && hp == 0) {
        HudIcon *i = p->b;
        i->flags &= ~0x8000;
        i->unk10 = i->unk14 = p->unkC;
        i->unk18 = 0;
        if (p->unk20 != 0) {
            i = p->c;
            i->flags &= ~0x8000;
            i->unk10 = i->unk14 = p->unkC;
            i->unk18 = 0;
            p->unk20 = 0;
        }
        i = p->a;
        i->flags &= ~0x8000;
        i->unk10 = i->unk14 = p->unkC;
        i->unk18 = 0;
        self->flags &= ~flag;
        p->unk40 = 60;
    }
    p->unk28 = hp;
    if (G51F[4] == 4) {
        if (B->unk120 & 0x40000000) p->unk40 = 60;
        if (p->unk40 != 0) p->unk40--;
        if (p->unk40 == 0) fn_80036C2C((char *)A, 0xC8);
    }
}

s32 fn_8002BD0C(S8002BD0C *p, u32 arg) {
    s32 pad[2];
    if (arg != 0) {
        if (arg & 1) {
            p->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (p->state) {
    case 0:
        p->state = 1;
        break;
    case 1:
        p->unk140 = (*(u32 **)((char *)&lbl_801AAFF8 + 0x668))[0] & 2 ? 1 : 0;
        p->state = 2;
        break;
    case 2:
        if (lbl_801AA1F8[0] == 0) {
            if (lbl_801A8C34[10] & 0x100000) {
                p->unk4 = 0;
                memset(p->unk150, 0, 0x64);
                memset(p->unk1BC, 0, 0x64);
                p->unk14C = 0;
                p->unk148 = 0;
                p->unk144 = 0;
                p->unk1B8 = 0;
                p->unk1B4 = 0;
                p->unkF8 = 0;
                p->unkF4 = 0;
                p->unkF0 = 0;
                p->unkEC = 0;
                p->unkE8 = 0;
                p->unkE4 = 0;
                p->unkE0 = 0;
                p->unkDC = 0;
                p->unkD8 = 0;
                p->unk13C = 0;
                p->unk138 = 0;
                p->unk134 = 0;
                p->unk130 = 0;
                p->unk12C = 0;
                p->unk128 = 0;
                p->unk124 = 0;
                p->unk120 = 0;
                p->unk11C = 0;
                fn_80036C2C(p->unk8, 0xC8);
                fn_80036C2C(p->unkC, 0xC8);
            }
            fn_8002BEEC(p);
            fn_8002C48C(p);
            fn_8002CE14(p);
        }
        break;
    case 0xF0:
        p->state = 0xF1;
        break;
    case 0xF1:
        p->state = -1;
        fn_800085D0(p);
        break;
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
    case 0xF6:
    case 0xF7:
        break;
    default:
        break;
    }
    return 0;
}

static inline void hudGaugeLeft(HudSrc *A, HudSrc *B, HudGauge *p)
{
    s32 v = A->unk240;
    s32 hp = B->unk144 + B->unk146;
    HudBar *a = p->a;
    HudBar *b = p->b;
    HudBar *c = p->c;
    f32 t;
    f32 x;
    s32 d;
    if (v != -1) {
        if (p->unkC != v) {
            t = BE_SC(v, A->unk250);
            x = 240.0f - 2.4f * (100.0f * t);
            a->unk94 = a->unkAC = t;
            a->unk64 = x;
            a->unk4C = (0x107 - (s32)x) << 16;
            p->unkC = A->unk240;
        }
        t = BE_SC(A->unk244, A->unk250);
        x = 240.0f - 2.4f * (100.0f * t);
        c->unk94 = c->unkAC = t;
        c->unk64 = x;
        c->unk4C = (0x107 - (s32)x) << 16;
        if (hp == 0) {
            if (*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8) == 1) {
                t = BE_SC(A->unk240, A->unk250);
                x = 240.0f - 2.4f * (100.0f * t);
                b->unk94 = b->unkAC = t;
                b->unk64 = x;
                b->unk4C = (0x107 - (s32)x) << 16;
            } else {
                t = BE_SC(A->unk240, A->unk250);
                x = 240.0f - 2.4f * (100.0f * t);
                b->unkB4 = b->unkCC = t;
                b->unkBC = b->unkC4 = b->unkC8 = b->unkD0 = 1.0f;
                b->unkB8 = b->unkC0 = 0.0f;
                b->unk68 = x;
                b->unk70 = 0x10;
                b->unk50 = (0x107 - (s32)x) << 16;
                b->unk58 = 0x320000;
                d = (b->unk64 - (s32)x) >> 1;
                b->unk40 = b->unk3C = b->unk24 = d;
                b->unk8 |= 0x62;
            }
        }
    } else {
        a->unk64 = 0;
        b->unk64 = 0;
        c->unk64 = 0;
        a->unk8 = 0;
        b->unk8 = 0;
        c->unk8 = 0;
    }
}

static inline void hudGaugeRight(HudSrc *A, HudSrc *B, HudGauge *p)
{
    s32 v = A->unk240;
    s32 hp = B->unk144 + B->unk146;
    HudBar *a = p->a;
    HudBar *b = p->b;
    HudBar *c = p->c;
    f32 t;
    f32 x;
    s32 d;
    if (v != -1) {
        if (p->unkC != v) {
            t = BE_SC(v, A->unk250);
            x = 2.4f * (100.0f * t) + -240.0f;
            a->unk94 = a->unkAC = t;
            a->unk64 = x;
            a->unk4C = (0x179 - (s32)x) << 16;
            p->unkC = A->unk240;
        }
        t = BE_SC(A->unk244, A->unk250);
        x = 2.4f * (100.0f * t) + -240.0f;
        c->unk94 = c->unkAC = t;
        c->unk64 = x;
        c->unk4C = (0x179 - (s32)x) << 16;
        if (hp == 0) {
            if (*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8) == 1) {
                t = BE_SC(A->unk240, A->unk250);
                x = 2.4f * (100.0f * t) + -240.0f;
                b->unk94 = b->unkAC = t;
                b->unk64 = x;
                b->unk4C = (0x179 - (s32)x) << 16;
            } else {
                t = BE_SC(A->unk240, A->unk250);
                x = 2.4f * (100.0f * t) + -240.0f;
                b->unkB4 = b->unkCC = t;
                b->unkBC = b->unkC4 = b->unkC8 = b->unkD0 = 1.0f;
                b->unkB8 = b->unkC0 = 0.0f;
                b->unk68 = x;
                b->unk70 = 0x10;
                b->unk50 = (0x179 - (s32)x) << 16;
                b->unk58 = 0x320000;
                d = -(b->unk64 - (s32)x) >> 1;
                b->unk40 = b->unk3C = b->unk24 = d;
                b->unk8 |= 0x62;
            }
        }
    } else {
        a->unk64 = 0;
        b->unk64 = 0;
        c->unk64 = 0;
        a->unk8 = 0;
        b->unk8 = 0;
        c->unk8 = 0;
    }
}

void fn_8002BEEC(void *self) {
    u8 *arg0 = self;
    u8 *a, *b, *o0, *o1, *o2;
    s32 *p;
    s32 v, sum, r;
    f32 t;

    p = (s32 *)(arg0 + 0x10);
    a = *(u8 **)(arg0 + 8);
    b = *(u8 **)(arg0 + 0xC);
    v = *(s32 *)(a + 0x240);
    sum = *(s16 *)(b + 0x144) + *(s16 *)(b + 0x146);
    o0 = *(u8 **)(arg0 + 0x10);
    o1 = *(u8 **)(arg0 + 0x14);
    o2 = *(u8 **)(arg0 + 0x18);
    if (v != -1) {
        if (p[3] != v) {
            t = BE_SC(v, *(s32 *)(a + 0x250));
            BE_P(o0, t, 240.0f - 2.4f * (100.0f * t), 0x107);
            p[3] = *(s32 *)(a + 0x240);
        }
        t = BE_SC(*(s32 *)(a + 0x244), *(s32 *)(a + 0x250));
        BE_P(o2, t, 240.0f - 2.4f * (100.0f * t), 0x107);
        if (sum == 0) {
            if (*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8) == 1) {
                t = BE_SC(*(s32 *)(a + 0x240), *(s32 *)(a + 0x250));
                BE_P(o1, t, 240.0f - 2.4f * (100.0f * t), 0x107);
            } else {
                t = BE_SC(*(s32 *)(a + 0x240), *(s32 *)(a + 0x250));
                *(f32 *)(o1 + 0xCC) = t;
                *(f32 *)(o1 + 0xB4) = t;
                *(f32 *)(o1 + 0xD0) = 1.0f;
                *(f32 *)(o1 + 0xC8) = 1.0f;
                *(f32 *)(o1 + 0xC4) = 1.0f;
                *(f32 *)(o1 + 0xBC) = 1.0f;
                *(f32 *)(o1 + 0xC0) = 0.0f;
                *(f32 *)(o1 + 0xB8) = 0.0f;
                r = (s32)(240.0f - 2.4f * (100.0f * t));
                *(s32 *)(o1 + 0x68) = r;
                *(s32 *)(o1 + 0x70) = 0x10;
                *(s32 *)(o1 + 0x50) = (0x107 - (s32)(240.0f - 2.4f * (100.0f * t))) << 16;
                *(s32 *)(o1 + 0x58) = 0x320000;
                r = (*(s32 *)(o1 + 0x64) - (s32)(240.0f - 2.4f * (100.0f * t))) >> 1;
                *(s32 *)(o1 + 0x24) = r;
                *(s32 *)(o1 + 0x3C) = r;
                *(s32 *)(o1 + 0x40) = r;
                *(s32 *)(o1 + 8) |= 0x62;
            }
        }
    } else {
        *(s32 *)(o0 + 0x64) = 0;
        *(s32 *)(o1 + 0x64) = 0;
        *(s32 *)(o2 + 0x64) = 0;
        *(s32 *)(o0 + 8) = 0;
        *(s32 *)(o1 + 8) = 0;
        *(s32 *)(o2 + 8) = 0;
    }

    p = (s32 *)(arg0 + 0x20);
    b = *(u8 **)(arg0 + 0xC);
    a = *(u8 **)(arg0 + 8);
    v = *(s32 *)(b + 0x240);
    sum = *(s16 *)(a + 0x144) + *(s16 *)(a + 0x146);
    o0 = *(u8 **)(arg0 + 0x20);
    o1 = *(u8 **)(arg0 + 0x24);
    o2 = *(u8 **)(arg0 + 0x28);
    if (v != -1) {
        if (p[3] != v) {
            t = BE_SC(v, *(s32 *)(b + 0x250));
            BE_P(o0, t, 2.4f * (100.0f * t) + -240.0f, 0x179);
            p[3] = *(s32 *)(b + 0x240);
        }
        t = BE_SC(*(s32 *)(b + 0x244), *(s32 *)(b + 0x250));
        BE_P(o2, t, 2.4f * (100.0f * t) + -240.0f, 0x179);
        if (sum == 0) {
            if (*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8) == 1) {
                t = BE_SC(*(s32 *)(b + 0x240), *(s32 *)(b + 0x250));
                BE_P(o1, t, 2.4f * (100.0f * t) + -240.0f, 0x179);
            } else {
                t = BE_SC(*(s32 *)(b + 0x240), *(s32 *)(b + 0x250));
                *(f32 *)(o1 + 0xCC) = t;
                *(f32 *)(o1 + 0xB4) = t;
                *(f32 *)(o1 + 0xD0) = 1.0f;
                *(f32 *)(o1 + 0xC8) = 1.0f;
                *(f32 *)(o1 + 0xC4) = 1.0f;
                *(f32 *)(o1 + 0xBC) = 1.0f;
                *(f32 *)(o1 + 0xC0) = 0.0f;
                *(f32 *)(o1 + 0xB8) = 0.0f;
                r = (s32)(2.4f * (100.0f * t) + -240.0f);
                *(s32 *)(o1 + 0x68) = r;
                *(s32 *)(o1 + 0x70) = 0x10;
                *(s32 *)(o1 + 0x50) = (0x179 - (s32)(2.4f * (100.0f * t) + -240.0f)) << 16;
                *(s32 *)(o1 + 0x58) = 0x320000;
                r = -(*(s32 *)(o1 + 0x64) - (s32)(2.4f * (100.0f * t) + -240.0f)) >> 1;
                *(s32 *)(o1 + 0x24) = r;
                *(s32 *)(o1 + 0x3C) = r;
                *(s32 *)(o1 + 0x40) = r;
                *(s32 *)(o1 + 8) |= 0x62;
            }
        }
    } else {
        *(s32 *)(o0 + 0x64) = 0;
        *(s32 *)(o1 + 0x64) = 0;
        *(s32 *)(o2 + 0x64) = 0;
        *(s32 *)(o0 + 8) = 0;
        *(s32 *)(o1 + 8) = 0;
        *(s32 *)(o2 + 8) = 0;
    }
}

void fn_8002C48C(void *this) {
    extern f32 lbl_802004B0, lbl_802004BC, lbl_802004C0, lbl_802004D0, lbl_802004D4, lbl_802004D8, lbl_802004DC, lbl_802004E0;
    extern f64 lbl_802004E8;
    u8 *a = (u8 *)this + 0x30;
    u8 *p = FLD(this, 0x30, u8 *);
    u8 *e = FLD(this, 8, u8 *);
    u32 fl = FLD(this, 4, u32);
    if (!(fl & 0x10)) {
        if (FLD(e, 0x20, s32) != 0) {
            f32 t = lbl_802004D0 * (f32)FLD(e, 0x260, s32);
            f32 u = lbl_802004BC - t;
            f32 w = lbl_802004D4 * (lbl_802004B0 * t);
            FLD(p, 0xAC, f32) = u;
            FLD(p, 0x94, f32) = u;
            FLD(p, 0x64, s32) = (s32)w;
            FLD(p, 0x4C, s32) = (0x8F - (s32)w) << 16;
            {
                s32 k = FLD(e, 0x20, s32);
                if (k == 0x31 && !(FLD(this, 4, u32) & 8)) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x18, s32));
                    SETV(p, FLD(a, 0x1C, s32));
                    FLD(this, 4, u32) |= 8;
                } else if (k == 0x21 && !(FLD(this, 4, u32) & 4)) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x18, s32));
                    SETV(FLD(a, 8, u8 *), FLD(a, 0x24, s32));
                    SETV(p, FLD(a, 0x40, s32));
                    FLD(this, 4, u32) |= 4;
                }
            }
        } else {
            s32 v = FLD(e, 0x260, s32);
            if (v <= 0x1E00) {
                f32 t = lbl_802004D8 * (f32)v;
                f32 u = lbl_802004BC - t;
                f32 w = lbl_802004D4 * (lbl_802004B0 * t);
                FLD(p, 0xAC, f32) = u;
                FLD(p, 0x94, f32) = u;
                FLD(p, 0x64, s32) = (s32)w;
                FLD(p, 0x4C, s32) = (0x8F - (s32)w) << 16;
                if (FLD(this, 4, u32) & 3) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x28, s32));
                    SETV(p, FLD(a, 0x34, s32));
                    FLD(this, 4, u32) &= ~3;
                }
            } else if (v < 0x3BFF) {
                f32 t = lbl_802004DC * (f32)(v - 0x1E00);
                f32 u = lbl_802004BC - t;
                f32 w = lbl_802004D4 * (lbl_802004B0 * t);
                FLD(p, 0xAC, f32) = u;
                FLD(p, 0x94, f32) = u;
                FLD(p, 0x64, s32) = (s32)w;
                FLD(p, 0x4C, s32) = (0x8F - (s32)w) << 16;
                if (!(FLD(this, 4, u32) & 1)) {
                    u8 *o = FLD(a, 4, u8 *);
                    SETV(o, FLD(a, 0x10, s32));
                    CHK5(o);
                    SETV(FLD(a, 8, u8 *), FLD(a, 0x1C, s32));
                    SETV(p, FLD(a, 0x38, s32));
                    FLD(this, 4, u32) |= 1;
                }
                if (FLD(this, 4, u32) & 2) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x10, s32));
                    SETV(p, FLD(a, 0x38, s32));
                    FLD(this, 4, u32) &= ~2;
                    FLD(this, 4, u32) |= 1;
                }
            } else if (!(fl & 2)) {
                u8 *o = FLD(a, 4, u8 *);
                SETV(o, FLD(a, 0x14, s32));
                CHK5(o);
                SETV(FLD(a, 8, u8 *), FLD(a, 0x20, s32));
                SETV(p, FLD(a, 0x3C, s32));
                FLD(p, 0xAC, f32) = lbl_802004C0;
                FLD(p, 0x94, f32) = lbl_802004C0;
                FLD(p, 0x64, s32) = 0x78;
                FLD(p, 0x4C, s32) = 0x170000;
                FLD(this, 4, u32) |= 2;
            }
            if (FLD(this, 4, u32) & 0xC) {
                FLD(p, 4, u32) &= ~0x8000;
                {
                    s32 _v = FLD(a, 0x34, s32);
                    FLD(p, 0x14, s32) = _v;
                    FLD(p, 0x10, s32) = _v;
                }
                FLD(p, 0x18, s32) = 0;
                FLD(this, 4, u32) &= ~0xF;
            }
        }
    }
    fl = FLD(this, 4, u32);
    a = (u8 *)this + 0x74;
    e = FLD(this, 0xC, u8 *);
    p = FLD(this, 0x74, u8 *);
    if (!(fl & 0x400)) {
        if (FLD(e, 0x20, s32) != 0) {
            f32 t = lbl_802004D0 * (f32)FLD(e, 0x260, s32);
            f32 w = lbl_802004E0 * (lbl_802004B0 * t);
            f32 u = (f32)(lbl_802004E8 - (f64)t);
            FLD(p, 0xAC, f32) = u;
            FLD(p, 0x94, f32) = u;
            FLD(p, 0x64, s32) = (s32)w;
            FLD(p, 0x4C, s32) = (0x1F1 - (s32)w) << 16;
            {
                s32 k = FLD(e, 0x20, s32);
                if (k == 0x31 && !(FLD(this, 4, u32) & 0x200)) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x18, s32));
                    SETV(p, FLD(a, 0x1C, s32));
                    FLD(this, 4, u32) |= 0x200;
                } else if (k == 0x21 && !(FLD(this, 4, u32) & 0x100)) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x18, s32));
                    SETV(FLD(a, 8, u8 *), FLD(a, 0x24, s32));
                    SETV(p, FLD(a, 0x40, s32));
                    FLD(this, 4, u32) |= 0x100;
                }
            }
        } else {
            s32 v = FLD(e, 0x260, s32);
            if (v <= 0x1E00) {
                f32 t = lbl_802004D8 * (f32)v;
                f32 w = lbl_802004E0 * (lbl_802004B0 * t);
                f32 u = (f32)(lbl_802004E8 - (f64)t);
                FLD(p, 0xAC, f32) = u;
                FLD(p, 0x94, f32) = u;
                FLD(p, 0x64, s32) = (s32)w;
                FLD(p, 0x4C, s32) = (0x1F1 - (s32)w) << 16;
                if (FLD(this, 4, u32) & 0xC0) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x28, s32));
                    SETV(p, FLD(a, 0x34, s32));
                    FLD(this, 4, u32) &= ~0xC0;
                }
            } else if (v < 0x3BFF) {
                f32 t = lbl_802004DC * (f32)(v - 0x1E00);
                f32 w = lbl_802004E0 * (lbl_802004B0 * t);
                f32 u = (f32)(lbl_802004E8 - (f64)t);
                FLD(p, 0xAC, f32) = u;
                FLD(p, 0x94, f32) = u;
                FLD(p, 0x64, s32) = (s32)w;
                FLD(p, 0x4C, s32) = (0x1F1 - (s32)w) << 16;
                if (!(FLD(this, 4, u32) & 0x40)) {
                    u8 *o = FLD(a, 4, u8 *);
                    SETV(o, FLD(a, 0x10, s32));
                    CHK5(o);
                    SETV(FLD(a, 8, u8 *), FLD(a, 0x1C, s32));
                    SETV(p, FLD(a, 0x38, s32));
                    FLD(this, 4, u32) |= 0x40;
                }
                if (FLD(this, 4, u32) & 0x80) {
                    SETV(FLD(a, 4, u8 *), FLD(a, 0x10, s32));
                    SETV(p, FLD(a, 0x38, s32));
                    FLD(this, 4, u32) &= ~0x80;
                    FLD(this, 4, u32) |= 0x40;
                }
            } else if (!(fl & 0x80)) {
                u8 *o = FLD(a, 4, u8 *);
                SETV(o, FLD(a, 0x14, s32));
                CHK5(o);
                SETV(FLD(a, 8, u8 *), FLD(a, 0x20, s32));
                SETV(p, FLD(a, 0x3C, s32));
                FLD(p, 0xAC, f32) = lbl_802004C0;
                FLD(p, 0x94, f32) = lbl_802004C0;
                FLD(p, 0x64, s32) = -0x78;
                FLD(p, 0x4C, s32) = 0x02690000;
                FLD(this, 4, u32) |= 0x80;
            }
            if (FLD(this, 4, u32) & 0x300) {
                FLD(p, 4, u32) &= ~0x8000;
                {
                    s32 _v = FLD(a, 0x34, s32);
                    FLD(p, 0x14, s32) = _v;
                    FLD(p, 0x10, s32) = _v;
                }
                FLD(p, 0x18, s32) = 0;
                FLD(this, 4, u32) &= ~0x3C0;
            }
        }
    }
}

void fn_8002CE14(void *arg0)
{
    s32 pad[2];
    HudSelf *self = arg0;
    HudCtr *p = (HudCtr *)((u8 *)self + 0xb8);
    hudUpdate(self, self->y, self->x, p, 0x20);
    p = (HudCtr *)((u8 *)self + 0xfc);
    hudUpdate(self, self->x, self->y, p, 0x800);
}

void fn_8002D4B8(u8 *arg0) {
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801AA6A0[];
    extern u16 fn_8003A930(void *, s32);
    extern void fn_8002D6C8(void *, s32);
    extern void fn_8002D7B8(void *);
    u32 a, b;
    u8 *p = arg0 + 0x140;
    s32 cnt = 0;
    u8 *tbl = lbl_801AA6A0;
    s32 m1, m2, m3, m4;
    s32 r4;
    s32 mask = 0xF0F7F;
    u8 *e = lbl_801A8C74 + (*(s32 *)p << 6);

    a = fn_8003A930(tbl + (*(s32 *)p << 4) + 0x914, *(s32 *)(e + 0x24) & mask);
    b = fn_8003A930(tbl + (*(s32 *)p << 4) + 0x914, *(s32 *)(e + 0x28) & mask);
    if (*(s32 *)(p + 8) >= 0x3C && b != 0) {
        memset(p + 0x10, 0, 0x64);
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 4) = 0;
    }
    if (b != 0) {
        *(s32 *)(p + 8) = 0;
    } else if (*(s32 *)(p + 8) <= 0x3C) {
        *(s32 *)(p + 8) += 1;
    }
    if (b != 0 || ((a & 0xF) != 0 && (*(u32 *)(p + 0xC) & 0xF) != (a & 0xF))) {
        u32 lo = a & 0xF;
        if (lo != 0) cnt = 1;
        m1 = a & 0x10;
        if (m1 != 0) cnt++;
        m2 = a & 0x20;
        if (m2 != 0) cnt++;
        m3 = a & 0x40;
        if (m3 != 0) cnt++;
        m4 = a & 0x80;
        if (m4 != 0) cnt++;
        r4 = ((cnt >= 2) ? 0x80000000 : 0) | lo;
        if (r4 & 0x7FFFFFFF) {
            fn_8002D6C8(p, r4);
            r4 = 0;
        }
        if (m1 != 0) {
            fn_8002D6C8(p, r4 | 0x10);
            r4 = 0;
        }
        if (m2 != 0) {
            fn_8002D6C8(p, r4 | 0x20);
            r4 = 0;
        }
        if (m3 != 0) {
            fn_8002D6C8(p, r4 | 0x40);
            r4 = 0;
        }
        if (m4 != 0) {
            fn_8002D6C8(p, r4 | 0x80);
        }
        if (cnt >= 2) {
            s32 t = *(s32 *)(p + 4);
            if (t == 0x19) {
                *(u32 *)(p + 0x70) |= 0x40000000;
            } else {
                *(u32 *)(p + 0xC + t * 4) |= 0x40000000;
            }
        }
        *(u32 *)(p + 0xC) = a;
    }
    fn_8002D7B8(p);
}

void fn_8002D6C8(s32 *a, s32 v) {
    if (a[1] == 0x19) {
        a[4] = a[5];
        a[5] = a[6];
        a[6] = a[7];
        a[7] = a[8];
        a[8] = a[9];
        a[9] = a[10];
        a[10] = a[11];
        a[11] = a[12];
        a[12] = a[13];
        a[13] = a[14];
        a[14] = a[15];
        a[15] = a[16];
        a[16] = a[17];
        a[17] = a[18];
        a[18] = a[19];
        a[19] = a[20];
        a[20] = a[21];
        a[21] = a[22];
        a[22] = a[23];
        a[23] = a[24];
        a[24] = a[25];
        a[25] = a[26];
        a[26] = a[27];
        a[27] = a[28];
        a[28] = v;
        return;
    }
    a[4 + a[1]] = v;
    a[1] = a[1] + 1;
}

void fn_8002D7B8(u32 *arg0) {
    s8 a, b, c;
    int i;

    fn_800A5ED8(0, 4);
    fn_800A5F90(0, 0, 0);
    fn_800A600C(0, 0x168);
    fn_800A6038(0x280, 0x18);
    fn_800A6050(0x280F80);
    fn_800A6218();
    for (i = 0; i < 0x19; i++) {
        switch (arg0[i + 4] & 0x3FFFFFFF) {
        case 0xA: a = 0; b = 0; c = 0; break;
        case 0x8: a = 0; b = 1; c = 0; break;
        case 0x9: a = 0; b = 2; c = 0; break;
        case 0x2: a = 0; b = 3; c = 0; break;
        case 0x1: a = 0; b = 4; c = 0; break;
        case 0x6: a = 0; b = 5; c = 0; break;
        case 0x4: a = 0; b = 6; c = 0; break;
        case 0x5: a = 0; b = 7; c = 0; break;
        case 0x10: a = 1; b = 3; c = 3; break;
        case 0x20: a = 1; b = 2; c = 2; break;
        case 0x40: a = 1; b = 0; c = 0; break;
        case 0x80: a = 5; b = 0; c = 0; break;
        case 0x800: a = 1; b = 1; c = 0; break;
        case 0x1000: a = 1; b = 2; c = 0; break;
        case 0x2000: a = 1; b = 3; c = 0; break;
        default: continue;
        }
        fn_800A5ED8(0x68, 4);
        fn_800A5F90(a, b, c);
        fn_800A600C(i * 0x18 + 0x14, 0x168);
        fn_800A6038(0x18, 0x18);
        fn_800A6050(-1);
        fn_800A6218();
        if (arg0[i + 4] & 0x80000000) {
            fn_800A5ED8(0x68, 4);
            fn_800A5F90(3, 0, 0);
            fn_800A600C(i * 0x18 + 0x14, 0x168);
            fn_800A6038(0x10, 0x10);
            fn_800A6050(0xFFFF00FF);
            fn_800A6218();
        } else if (arg0[i + 4] & 0x40000000) {
            fn_800A5ED8(0x68, 4);
            fn_800A5F90(3, 1, 0);
            fn_800A600C(i * 0x18 + 0x1C, 0x170);
            fn_800A6038(0x10, 0x10);
            fn_800A6050(0xFFFF00FF);
            fn_800A6218();
        }
    }
}

extern void fn_8002DBD0(s32 *, s32);
extern void fn_8002DCC0(void *);
extern void *memset(void *, int, u32);
void fn_8002DACC(void *arg0) {
    s32 temp_r3;
    s32 var_r30 = 0;
    s32 cnt;
    u8 *temp_r29;
    u8 *temp_r31;

    temp_r29 = ((u8 **)((u8 *)arg0 + 8))[*(s32 *)((u8 *)arg0 + 0x140)];
    cnt = *(s32 *)((u8 *)arg0 + 0x1B8);
    temp_r31 = (u8 *)arg0 + 0x140;
    if (cnt >= 0x3C && (*(u32 *)(temp_r29 + 0x120) & 0x80000000)) {
        memset(temp_r31 + 0x7C, 0, 0x64);
        *(s32 *)(temp_r31 + 0x74) = 0;
    }
    if (*(u32 *)(temp_r29 + 0x120) & 0x80000000) {
        if (*(u32 *)(temp_r29 + 0x134) & 0x800) {
            temp_r3 = *(s32 *)(temp_r29 + 0x12C);
            if (temp_r3 & 0x100) {
                var_r30 |= 1;
            }
            if (temp_r3 & 0x80) {
                var_r30 |= 2;
            }
            if (temp_r3 & 0x40) {
                var_r30 |= 4;
            }
            if (temp_r3 & 0x80000000) {
                var_r30 |= 8;
            }
            if (var_r30 & 0xFFFFFFF7) {
                fn_8002DBD0((s32 *)temp_r31, var_r30);
            }
        }
        *(s32 *)(temp_r31 + 0x78) = 0;
    } else {
        temp_r3 = *(s32 *)(temp_r31 + 0x78);
        if (temp_r3 <= 0x3C) {
            *(s32 *)(temp_r31 + 0x78) = temp_r3 + 1;
        }
    }
    fn_8002DCC0(temp_r31);
}

void fn_8002DBD0(s32 *a, s32 arg1) {
    if (a[0x74 / 4] == 0x19) {
        a[0x7C / 4] = a[0x80 / 4];
        a[0x80 / 4] = a[0x84 / 4];
        a[0x84 / 4] = a[0x88 / 4];
        a[0x88 / 4] = a[0x8C / 4];
        a[0x8C / 4] = a[0x90 / 4];
        a[0x90 / 4] = a[0x94 / 4];
        a[0x94 / 4] = a[0x98 / 4];
        a[0x98 / 4] = a[0x9C / 4];
        a[0x9C / 4] = a[0xA0 / 4];
        a[0xA0 / 4] = a[0xA4 / 4];
        a[0xA4 / 4] = a[0xA8 / 4];
        a[0xA8 / 4] = a[0xAC / 4];
        a[0xAC / 4] = a[0xB0 / 4];
        a[0xB0 / 4] = a[0xB4 / 4];
        a[0xB4 / 4] = a[0xB8 / 4];
        a[0xB8 / 4] = a[0xBC / 4];
        a[0xBC / 4] = a[0xC0 / 4];
        a[0xC0 / 4] = a[0xC4 / 4];
        a[0xC4 / 4] = a[0xC8 / 4];
        a[0xC8 / 4] = a[0xCC / 4];
        a[0xCC / 4] = a[0xD0 / 4];
        a[0xD0 / 4] = a[0xD4 / 4];
        a[0xD4 / 4] = a[0xD8 / 4];
        a[0xD8 / 4] = a[0xDC / 4];
        a[0xDC / 4] = arg1;
        return;
    }
    a[0x7C / 4 + a[0x74 / 4]] = arg1;
    a[0x74 / 4] = a[0x74 / 4] + 1;
}

void fn_8002DCC0(void *arg0) {
    extern void fn_800A5ED8(s32, s32);
    extern void fn_800A5F90(s32, s32, s32);
    extern void fn_800A600C(s16, s32);
    extern void fn_800A6038(s32, s32);
    extern void fn_800A6050(s32);
    extern void fn_800A6218(void);
    u32 *p;
    s32 y;
    s32 i;
    fn_800A5ED8(0, 4);
    fn_800A5F90(0, 0, 0);
    fn_800A600C(0, 0x140);
    fn_800A6038(0x280, 0x28);
    fn_800A6050(0xA1480);
    fn_800A6218();
    i = 0;
    p = arg0;
    y = i * 0x18 + 0x14;
    do {
        if (p[0x7C / 4] & 8) {
            fn_800A5ED8(0, 4);
            fn_800A5F90(0, 0, 0);
            fn_800A600C(y, 0x140);
            fn_800A6038(0x18, 0x28);
            fn_800A6050(0xA0A0A080);
            fn_800A6218();
        }
        if (p[0x7C / 4] & 2) {
            fn_800A5ED8(0x67, 4);
            fn_800A5F90(0, 0x16, 1);
            fn_800A600C(y, 0x148);
            fn_800A6038(0x18, 0x18);
            fn_800A6050(-1);
            fn_800A6218();
        }
        if (p[0x7C / 4] & 1) {
            fn_800A5ED8(0x67, 4);
            fn_800A5F90(0, 0x11, 2);
            fn_800A600C(y, 0x140);
            fn_800A6038(0x18, 0x18);
            fn_800A6050(-1);
            fn_800A6218();
        }
        if (p[0x7C / 4] & 4) {
            fn_800A5ED8(0x67, 4);
            fn_800A5F90(0, 0x15, 3);
            fn_800A600C(y, 0x150);
            fn_800A6038(0x18, 0x18);
            fn_800A6050(-1);
            fn_800A6218();
        }
        i++;
        p++;
        y += 0x18;
    } while (i < 0x19);
}

void fn_8002DE9C(u8 *arg0) {
    s32 v, x, j, i;
    fn_8002DE9C_Ent *ents[2];
    s32 a, n;
    s32 t;

    a = 10;
    for (n = 0; n < 2; n++) {
        fn_800A5ED8(0, 4);
        fn_800A5F90(0, 0, 0);
        fn_800A600C(a, 0x7F);
        fn_800A6038(0xA8, 0xB0);
        fn_800A6050(0x80);
        fn_800A6218();
        a = 0x1CE;
    }
    x = 0x10;
    for (i = 0; i < 2; i++) {
        v = 0x87;
        for (j = 0; j < 5; j++) {
            fn_800A76F0(x, v);
            fn_800A711C(0xC, 0x10, 0);
            fn_800A73DC(-1);
            fn_800A6B0C(((s32 (*)[5])lbl_8017E328)[i][j]);
            v += 0x20;
        }
        x = 0x1D4;
    }
    ents[0] = (fn_8002DE9C_Ent *)(arg0 + 0xB8);
    ents[1] = (fn_8002DE9C_Ent *)(arg0 + 0xFC);
    x = 0x30;
    for (i = 0; i < 2; i++) {
        fn_800A76F0(x, 0x97);
        fn_800A711C(0x10, 0x10, 0);
        fn_800A73DC(-1);
        fn_800A6CD8(ents[i]->unk2C, 0x25);
        t = ents[i]->unk34;
        if (t > 99999) t = 99999;
        v = t;
        fn_800A76F0(x, 0xB7);
        fn_800A711C(0x10, 0x10, 0);
        fn_800A73DC(-1);
        fn_800A6CD8(v, 0x25);
        v = ents[i]->unk38;
        if (v > 99999) v = 99999;
        fn_800A76F0(x, 0xD7);
        fn_800A711C(0x10, 0x10, 0);
        fn_800A73DC(-1);
        fn_800A6CD8(v, 0x25);
        v = ents[i]->unk3C;
        if (v > 99999) v = 99999;
        fn_800A76F0(x, 0xF7);
        fn_800A711C(0x10, 0x10, 0);
        fn_800A73DC(-1);
        fn_800A6CD8(v, 0x25);
        v = ents[i]->unk24;
        if (v > 99) v = 99;
        fn_800A76F0(x, 0x117);
        fn_800A711C(0x10, 0x10, 0);
        fn_800A73DC(-1);
        fn_800A6CD8(v, 0x25);
        x = 0x200;
    }
}
