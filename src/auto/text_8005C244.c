/* 0x8005C244-0x8006BEF8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct { u16 f[25]; } Rec64130;
typedef struct O65 { u8 pad0[4]; u32 f4; u32 f8; u8 pad0C[0x18]; s32 f24; s32 f28; u8 pad2C[0x20]; s32 f4C; s32 f50; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 pad68[4]; s32 f6C; } O65;
typedef struct B65 { u8 pad0[0x28]; O65 *a28[23]; u8 pad84[8]; O65 *a8C[18]; O65 *aD4[18]; u8 pad11C[8]; O65 *a124; u8 pad128[0xC]; s32 f134; u8 pad138[8]; s32 f140; u8 pad144[4]; O65 *a148[18][18]; } B65;
extern s32 fn_800C045C(s32);

#define FLD(p, o, t) (*(t *)((u8 *)(p) + (o)))

typedef struct SelB { u32 pad0; u32 f4; u32 pad8[2]; s32 f10; s32 f14; s32 f18; u8 pad1c[0x40]; u32 f5C; } SelB;
typedef struct SelA {
    u8 pad0[0x38]; SelB *f38; SelB *f3C; u8 pad40[4]; SelB *f44; SelB *f48; SelB *f4C;
    u8 pad50[0xD8]; s32 f128; s32 f12C; u32 f130; s32 f134; s32 f138; s32 f13C; s32 f140; s32 f144;
} SelA;

#define GS ((s32 *)&lbl_801AAFF8)

#define RT ((s32 *)lbl_801AC6B0)

#define ROT_TBL() do { \
    *p110 = RT[0x114/4]; \
    RT[0x13c/4] = RT[0x140/4]; RT[0x168/4] = RT[0x16c/4]; RT[0x194/4] = RT[0x198/4]; \
    RT[0x1c0/4] = RT[0x114/4]; RT[0x114/4] = RT[0x118/4]; RT[0x140/4] = RT[0x144/4]; \
    RT[0x16c/4] = RT[0x170/4]; RT[0x198/4] = RT[0x19c/4]; RT[0x1c4/4] = RT[0x118/4]; \
    RT[0x118/4] = RT[0x11c/4]; RT[0x144/4] = RT[0x148/4]; RT[0x170/4] = RT[0x174/4]; \
    RT[0x19c/4] = RT[0x1a0/4]; RT[0x1c8/4] = RT[0x11c/4]; RT[0x11c/4] = RT[0x120/4]; \
    RT[0x148/4] = RT[0x14c/4]; RT[0x174/4] = RT[0x178/4]; RT[0x1a0/4] = RT[0x1a4/4]; \
    *p1cc = RT[0x120/4]; RT[0x120/4] = RT[0x124/4]; RT[0x14c/4] = RT[0x150/4]; \
    RT[0x178/4] = RT[0x17c/4]; RT[0x1a4/4] = RT[0x1a8/4]; RT[0x1d0/4] = RT[0x124/4]; \
} while (0)

typedef struct S69984Ent { u8 pad0[8]; u32 flags; u8 pad1[0x18]; s32 unk24; u8 pad2[0x30]; s32 unk58; u8 pad3[0x10]; s32 unk6C; } S69984Ent;
typedef struct S69984Obj { S69984Ent *a[2][13]; S69984Ent *b[14]; S69984Ent *c[14]; } S69984Obj;

#define S69984_SETUP(e) do { (e)->unk58 = ((e)->unk6C * 4 + 0x1e0) << 16; (e)->unk24 = 20; (e)->flags |= 0x2000000; } while (0)

typedef struct Item60 {
    char pad0[4];
    u32 f4;
    u32 f8;
    char pad0C[0x24 - 0xC];
    s32 f24;
    char pad28[0x4C - 0x28];
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    char pad60[4];
    s32 f64;
    char pad68[4];
    s32 f6C;
    char pad70[0xDC - 0x70];
    s32 fDC;
    char padE0[4];
    s32 fE4;
} Item60;
typedef struct Menu69DF4 {
    char pad0[0x28];
    Item60 *items[23];
    char pad84[0x134 - 0x84];
    s32 sel134;
} Menu69DF4;
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

struct G801A8D78 { char pad[0x60]; int unk60; };
typedef struct O67554 { u8 pad0[4]; u32 unk4; u32 unk8; u8 padC[0xC]; s32 unk18; u8 pad1C[0x40]; u32 unk5C; u8 pad60[0x2C]; f32 unk8C; u8 pad90[0x60]; f32 unkF0; } O67554;
typedef struct P67554 { u8 pad0[0x2C]; O67554 *objs[8]; O67554 *unk4C; O67554 *unk50; O67554 *unk54; O67554 *unk58; u8 pad5C[0x44]; s32 unkA0; } P67554;
extern f32 lbl_80200B44, lbl_80200B58;
s32 fn_8008ED30(void);
typedef struct PageRange {
    s16 start, end;
} PageRange;
typedef struct Lbl80178CE8 {
    u8 pad[0xD34];
    PageRange ranges[20];
    s32 unkD84[18];
    s32 unkDCC[18];
    u8 unkE14[18];
} Lbl80178CE8;
extern Lbl80178CE8 lbl_80178CE8;
typedef struct ColorItem {
    u8 pad[0x5C];
    u32 color;
} ColorItem;
typedef struct SelMenuA {
    u8 pad_00[0xAC];
    ColorItem *items[0x4D];
    s32 sel;
    s32 unk_1E4;
    s32 page;
} SelMenuA;
typedef struct SelInner {
    ColorItem *items[0x4D];
    s32 sel;
} SelInner;
typedef struct SelMenuB {
    ColorItem *items[0x43];
    s32 page;
    s32 sel[2];
} SelMenuB;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
void fn_800A5ED8(s32, s32);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
s32 fn_800E8ADC(void);
typedef struct Obj6C { s32 f0, f4, f8, fC; void *f10; char *f14; char *f18; } Obj6C;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
typedef struct F68E90Pair { u32 a, b; } F68E90Pair;
extern F68E90Pair lbl_80200B5C;
s32 fn_80069984();
s32 fn_800693C0();
extern s32 fn_8001A3C4(s32, s32);
extern u8 lbl_80181170[];
extern s32 lbl_801FE584;
extern u32 lbl_801A8C34[];
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
extern s32 fn_80067554(void *);
extern s32 fn_80067ED0(u8 *, s32);
extern u8 lbl_8018508C[];
extern s32 lbl_801FF58C;
s32 fn_80067514();
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];

typedef struct Unlocks12C { u8 pad0[0x24]; u32 f24; } Unlocks12C;
#define UNLOCKS (((Unlocks12C *)lbl_801AA12C)->f24)
/* slot 5 is never listed; 4, 7, 9 and 14 only once their bit is set */
#define SLOT_HIDDEN(i, f) (((i) == 4 && !((f) & 8)) || (i) == 5 || ((i) == 7 && !((f) & 4)) || ((i) == 9 && !((f) & 1)) || ((i) == 14 && !((f) & 2)))

/* GUESS: inlined twice in fn_80063D64 */
static inline void placeSlots(O65 **items, s32 sel, Lbl80178CE8 *tbl) {
    s32 k;
    s32 *pos = tbl->unkD84;
    s32 *alpha = tbl->unkDCC;
    u8 *show = tbl->unkE14;
    for (k = 0; k < 18; k++, pos++, alpha++, show++, sel++) {
        O65 *o;
        if (sel >= 18) {
            sel = 0;
        }
        if (sel == 0 || SLOT_HIDDEN(sel, UNLOCKS)) continue;
        o = items[sel];
        o->f50 = *pos;
        o->f58 = o->f54;
        o->f60 = (o->f5C & ~0xFF) + *alpha;
        o->f24 = o->f28 = 4;
        o->f8 |= 6;
        if (*show != 0) {
            o->f4 &= ~0x10000;
        } else {
            o->f4 |= 0x10000;
        }
    }
}

extern s16 lbl_801AA188[];
s32 fn_800083E8(s32 arg0);
s32 fn_8000CAD4(s32 arg0);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern u8 lbl_801AA6A0[];
void *memcpy(void *, const void *, unsigned long);
extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void *memcpy(void *, const void *, unsigned long);
extern void *fn_800E8C14(s32, s32);
extern u8 lbl_801A8C74[];
extern s32 fn_800083E8(s32);
s32 sprintf(char *s, const char *fmt, ...);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void fn_80068DC8(s32);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
void fn_8005C244(s32 arg0) {
    u8 *b = lbl_80181170;
    s32 h;
    Obj6C *p;
    fn_8000CAD4(0x2000);
    h = fn_8000E06C(b + 0x1D0C, 0);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0x1D20), 0x800), 0x6F);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0x1D30), 0x800), 0x69);
    fn_8000E338(h);
    fn_8000CAD4(0);
    p = fn_8006C780((s32)(b + 0x1D40), 5, 0);
    if (p != 0) {
        *(s32 *)(p->f18 + 0x68) = arg0;
    }
}

s32 fn_8005C2F4(u8 *arg0, s32 arg1) {
    s32 *q = (s32 *)(arg0 + 0xAC);
    s32 pad[2];
    lbl_801AAFF8.pad0[0] = 1;
    lbl_801AAFF8.f10 = 1;
    ((s32 *)&lbl_801AAFF8)[5] = 2;
    if (lbl_801FE584 >= 0) {
        *(s32 *)(arg0 + 0x9C) = lbl_801FE584;
    } else {
        *(s32 *)(arg0 + 0x9C) = 0;
    }
    *(s32 *)(arg0 + 0x94) = 0;
    *(s32 *)(arg0 + 0x98) = 0;
    *(s32 *)(arg0 + 0xA0) = 0;
    *(s32 *)(arg0 + 0xA4) = 0;
    *(s32 *)(arg0 + 0xA8) = 0;
    q[0x4C] = 0;
    q[0x4F] = 0;
    q[0x4D] = 0;
    q[0x4E] = 0;
    q[0x50] = 0;
    q[0x51] = 0;
    if (*(u32 *)(lbl_801A8D78 + 0x1370) & 0x20) {
        fn_8008F5E8(0x203, 0xA, 0, 0);
        fn_8008F5E8(0x200, 0xA, 0, 0);
        fn_80067ED0(arg0, arg1);
    } else {
        fn_80067514(arg0, arg1);
    }
    return 0;
}

s32 fn_8005C3EC(u8 *arg0, s32 arg1) {
    s32 v = *(s32 *)(arg0 + 0xA0);
    if (v != 0) {
        if ((lbl_801A8C34[10] & 0x1000) && v < 0x73) {
            fn_80067554(arg0);
            return 0;
        }
        *(s32 *)(arg0 + 0xA0) -= 1;
        return 1;
    }
    return 0;
}

s32 fn_8005C45C(u8 *p, s32 arg1) {
    if (*(s32 *)(p + 0xA0) != 0) {
        *(s32 *)(p + 0xA0) = *(s32 *)(p + 0xA0) - 1;
        return 1;
    }
    *(s32 *)(p + 0xA8) = *(s32 *)(p + 0xA8) + 1;
    if (lbl_801A8C34[0x28 / 4] & 0x1000) {
        fn_8008F5E8(0x303, -1, 0x7F00, 0);
        fn_8008F5E8(0x300, 6, 0x7F00, 0);
        fn_800BF774(1);
        fn_8008F5E8(0x203, 0xA, 0, 0);
        fn_8008F5E8(0x200, 0xA, 0, 0);
        fn_80067C44(p, arg1);
        return 0;
    }
    if (*(s32 *)(p + 0xA8) > 0x12C) {
        *(s32 *)(lbl_801A8D78 + 0x44) = 4;
        lbl_801AAFF8.f10 = 1;
        *(s32 *)&lbl_801AAFF8 = 1;
        lbl_801FE584 = *(s32 *)(p + 0x9C);
        return -1;
    }
    return 1;
}

s32 fn_8005C57C(s32 *p, s32 arg) {
    extern s32 fn_8006A1F8(s32 *, s32);
    extern s32 fn_8006B220(s32 *, s32);
    extern s32 fn_80068388(s32 *, s32);
    extern s32 fn_8006811C(s32 *, s32);
    extern s32 fn_80067E90(s32 *, s32);
    extern s32 fn_800688D4(s32 *, s32);
    extern s32 fn_8008F00C();
    typedef struct H12C { u8 pad[0x28]; u32 f28; u32 f2C; } H12C;
#define H ((H12C *)lbl_801AA12C)
    s32 ret = 5;
    if (p[0x28] != 0) {
        p[0x28]--;
        return 5;
    }
    if (p[0x25] & 2) {
        switch (p[0x27]) {
        case 8:
            fn_8006A1F8(p, arg);
            ret = 2;
            break;
        case 9:
            fn_8006B220(p, arg);
            ret = 4;
            break;
        case 10:
            fn_80068388(p, arg);
            ret = 1;
            break;
        }
        p[0x25] &= ~2;
        return ret;
    }
    if (p[0x29] == 0) {
        if (lbl_801A8C34[8] & 0x10008) {
            s32 v;
            fn_8008F5E8(0x300, 0, 0x7F00, 0);
            do {
                p[0x27]--;
                if (p[0x27] < 0) {
                    p[0x27] = 10;
                }
                v = p[0x27];
            } while ((v == 7 && !(H->f2C & 2)) ||
                     (v == 8 && !(H->f2C & 1)) ||
                     (v == 9 && H->f28 == 0));
            fn_8006811C(p, arg);
        } else if (lbl_801A8C34[8] & 0x20004) {
            s32 v;
            fn_8008F5E8(0x300, 0, 0x7F00, 0);
            do {
                p[0x27]++;
                if (p[0x27] > 10) {
                    p[0x27] = 0;
                }
                v = p[0x27];
            } while ((v == 7 && !(H->f2C & 2)) ||
                     (v == 8 && !(H->f2C & 1)) ||
                     (v == 9 && H->f28 == 0));
            fn_8006811C(p, arg);
        }
    } else {
        p[0x29]--;
    }
    switch (p[0x27]) {
    case 0: GS[4] = 2; break;
    case 1: GS[4] = 3; break;
    case 3: GS[4] = 5; break;
    case 2: GS[4] = 6; break;
    case 4: GS[4] = 9; break;
    case 5: GS[4] = 8; break;
    case 6: GS[4] = 4; break;
    case 7: GS[4] = 7; break;
    case 8:
        GS[4] = 0;
        if (lbl_801A8C34[10] & 0x1100) {
            s32 *e;
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            e = (s32 *)p[p[0x27]];
            e[1] &= ~0x8000;
            e[4] = e[5] = p[0x22];
            e[6] = 0;
            p[0x25] |= 2;
            p[0x28] = 0x28;
        }
        break;
    case 9:
        GS[4] = 0;
        if (lbl_801A8C34[10] & 0x1100) {
            s32 *e;
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            e = (s32 *)p[p[0x27]];
            e[1] &= ~0x8000;
            e[4] = e[5] = p[0x22];
            e[6] = 0;
            p[0x25] |= 2;
            p[0x28] = 0x28;
        }
        break;
    case 10: {
        u32 *in = &lbl_801A8C34[9];
        if ((*in & 0x60) && lbl_801AA188[0] != 0) {
            GS[4] = 0;
            if (lbl_801A8C34[10] & 0x1100) {
                u8 *g;
                s32 *q;
                u32 a, b, v;
                fn_8008F5E8(0x300, 6, 0x7F00, 0);
                g = lbl_801A8D78;
                *(s32 *)(g + 0x44) = 9;
                ret = 0;
                q = (s32 *)(g + 0x48);
                *q = 0;
                lbl_801FE584 = p[0x27];
                v = *in;
                a = v & 0x40;
                if (a) *q = 0;
                b = v & 0x20;
                if (b) *q = 10;
                if (a && b) {
                    if ((v & 0x800) || (v & 0x400)) {
                        *q = 4;
                    } else {
                        *q = 1;
                    }
                }
                break;
            }
        }
        GS[4] = 0;
        if (lbl_801A8C34[10] & 0x1100) {
            s32 *e;
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            e = (s32 *)p[p[0x27]];
            e[1] &= ~0x8000;
            e[4] = e[5] = p[0x22];
            e[6] = 0;
            p[0x25] |= 2;
            p[0x28] = 0x28;
        }
        break;
    }
    }
    GS[0] = 0;
    if (lbl_801A8C34[10] & 0x200) {
        fn_8008F00C();
        p[0x2A] = 0;
        p[0x28] = 12;
        GS[4] = 1;
        fn_80067E90(p, arg);
        return 3;
    }
    if (GS[3] != 0) {
        fn_8008F00C();
        *(s32 *)(lbl_801A8D78 + 0x44) = 6;
        ret = 0;
        lbl_801FE584 = p[0x27];
        fn_800688D4(p, arg);
    }
    return ret;
}

s32 fn_80061018();
s32 fn_80068AD4(void *, s32);
s32 fn_80068BF0(void *, s32);
s32 fn_80068CDC(void *, s32);
s32 fn_8005D224(s32);
s32 fn_800BF1E8(s32);
s32 fn_80061890();
s32 fn_80068914(void *, s32);
s32 fn_8005EF58(void *, s32, s32, s32);
s32 fn_8005FA34(void *, s32, void *, s32, s32);
s32 fn_8005E2F4(void *, s32, s32, s32);

static inline void fn_8005E2F4_set(u8 *o, s32 i, u32 val)
{
    *(s32 *)(o + 0x64) = 0x14;
    *(s32 *)(o + 0x6C) = 0x18;
    *(s32 *)(o + 0x4C) = 0x120000;
    *(s32 *)(o + 0x54) = (*(s32 *)(o + 0x6C) * i + 0x168) << 16;
    *(s32 *)(o + 0x5C) = -0x100;
    *(s32 *)(o + 0x60) = -1;
    *(u32 *)(o + 0xDC) = val;
    *(s32 *)(o + 0x28) = 0x14;
    *(u32 *)(o + 8) |= 4;
    *(u32 *)(o + 4) &= 0xFFFEFFFF;
}

s32 fn_8005D61C(void *, s32, s32, s32);
s32 fn_80062E38();
s32 fn_8006685C();
s32 fn_80067020();
s32 fn_80068578(void *, s32);
s32 fn_80068A00(void *, s32);
s32 fn_8005CB24(u8 *arg0) {
    u8 *self = arg0;
    u8 *p = self + 0xac;
    s32 ret = 1;
    if (*(s32 *)(arg0 + 0x1ec) != 0) {
        *(s32 *)(p + 0x140) -= 1;
        return 1;
    }
    switch (*(u32 *)(p + 0x13c)) {
    case 0:
        ret = fn_80061018(self);
        break;
    case 1:
        ret = fn_80061890(self);
        break;
    case 2:
        if (*(s32 *)(lbl_801A8D78 + 0x5c) == 1) {
            *(s32 *)(p + 0x13c) = 0;
            *(s32 *)(p + 0x134) = 2;
            fn_80068A00(self, 0);
        }
        break;
    case 3:
        ret = fn_80062E38(self);
        break;
    case 4:
        ret = fn_8006685C(self);
        break;
    case 5:
        ret = fn_80067020(self);
    case 6:
        if (ret == 0) {
            fn_80068578(self, 0);
        }
        break;
    }
    return ret;
}

int fn_8005CC38(u32 x) {
    switch (x) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 8: return 9;
    case 9: return 10;
    }
    return 0;
}

short fn_8005CC60(int a, short b) {
    if (a == 0) {
        switch (b) {
        case 0x10: return 0;
        case 0x20: return 1;
        case 0x40: return 2;
        case 0x280: return 3;
        case 0x800: return 4;
        case 0x1000: return 5;
        case 0x2000: return 6;
        }
        return 7;
    }
    switch (b) {
    case 0: return 0x10;
    case 1: return 0x20;
    case 2: return 0x40;
    case 3: return 0x280;
    case 4: return 0x800;
    case 5: return 0x1000;
    case 6: return 0x2000;
    }
    return 0;
}

s32 fn_8005CD64(u32 arg0) {
    extern s16 lbl_801AC6B0[];
    extern s16 lbl_801AA12C[];
    extern u8 lbl_801AA6A0[];
    extern s16 lbl_801FF588;
    s16 *rt = lbl_801AC6B0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    s16 *s;
    s16 *d;
    s16 *a;
    u32 f;
    s16 *p;
    s32 i;
    switch (arg0) {
    case 1:
        rt[0] = lbl_801AA12C[2];
        rt[1] = lbl_801AA12C[0x18];
        rt[2] = lbl_801AA12C[0x19];
        rt[3] = (lbl_801AA12C[0x1A] == 3) ? 0 : 1;
        rt[4] = lbl_801AA12C[0x1B];
        rt[5] = lbl_801AA12C[0x1D];
        rt[6] = (lbl_801AA12C[0x1E] == 0x80) ? 1 : 0;
        break;
    case 2:
        i = 0;
        a = lbl_801AA12C;
        s = rt + 0x16;
        do {
            d = (s16 *)(lbl_801AA6A0 + i * 16);
            s[1] = fn_8005CC60(0, d[0x914 / 2]);
            s[0] = fn_8005CC60(0, d[0x916 / 2]);
            s[2] = fn_8005CC60(0, d[0x918 / 2]);
            s[3] = fn_8005CC60(0, d[0x91A / 2]);
            s[4] = fn_8005CC60(0, d[0x91C / 2]);
            s[5] = fn_8005CC60(0, d[0x91E / 2]);
            s[6] = fn_8005CC60(0, d[0x920 / 2]);
            s[7] = fn_8005CC60(0, d[0x922 / 2]);
            i++;
            s[8] = a[0x24];
            s = (s16 *)((u8 *)s + 0x12);
            a++;
        } while (i < 4);
        break;
    case 3:
        rt[8] = lbl_801AA12C[3];
        rt[10] = lbl_801AA12C[6];
        rt[9] = lbl_801AA12C[5];
        rt[11] = 0;
        rt[12] = 0;
        rt[13] = 0;
        rt[14] = rt[12];
        rt[15] = 0;
        rt[16] = 0;
        rt[17] = 0;
        break;
    case 4:
        p = rt + 0x15;
        rt[0x12] = 1;
        rt[0x13] = 1;
        *p = 0xd;
        f = *(u32 *)((u8 *)lbl_801AA12C + 0x24);
        if (f & 1) *p += 1;
        if (f & 2) *p += 1;
        if (f & 4) *p += 1;
        if (f & 8) *p += 1;
        if (f & 0x10) *p += 1;
        break;
    case 5:
        rt[0x14] = lbl_801AA12C[0xE];
        break;
    case 8:
        lbl_801FF588 = 0;
        break;
    case 9:
        rt[0x74] = 3;
        f = *(u32 *)((u8 *)lbl_801AA12C + 0x28);
        if (f & 7) rt[0x74]++;
        if (f & 0x38) rt[0x74]++;
        if (f & 0xC0) rt[0x74]++;
        if (f & 0x100) rt[0x74]++;
        if (f & 0x200) rt[0x74]++;
        if (f & 0x3800) rt[0x74]++;
        if (f & 0x200) rt[0x74]++;
        if (f & 0x400) rt[0x74]++;
        rt[0x75] = g[0x68C / 4];
        f = *(u32 *)((u8 *)lbl_801AA12C + 0x54);
        if (f & 1) rt[0x76] = 1;
        else if (f & 2) rt[0x76] = 2;
        else if (f & 4) rt[0x76] = 3;
        else rt[0x76] = 0;
        if (f & 8) rt[0x77] = 1;
        else if (f & 0x10) rt[0x77] = 2;
        else if (f & 0x20) rt[0x77] = 3;
        else rt[0x77] = 0;
        if (f & 0x40) rt[0x78] = 1;
        else if (f & 0x80) rt[0x78] = 2;
        else rt[0x78] = 0;
        if (f & 0x100) rt[0x79] = 1;
        else rt[0x79] = 0;
        if (f & 0x200) rt[0x7A] = 1;
        else rt[0x7A] = 0;
        if (f & 0x400) rt[0x7B] = 1;
        else rt[0x7B] = 0;
        if (f & 0x800) rt[0x7C] = 1;
        else if (f & 0x1000) rt[0x7C] = 2;
        else if (f & 0x2000) rt[0x7C] = 3;
        else rt[0x7C] = 0;
        break;
    }
    return 0;
}

#pragma opt_propagation on
s32 fn_8005D224(s32 arg0) {
    extern s16 lbl_801AC6B0[];
    extern s16 lbl_801AA12C[];
    extern u8 lbl_801AA6A0[];
    typedef struct PadRow { s16 v[9]; } PadRow;
    typedef struct PadCfg { s16 f0[0x16]; PadRow rows[4]; } PadCfg;
    typedef struct PadMap { s16 v[8]; } PadMap;
    typedef struct PadSave { u8 pad0[0x914]; PadMap maps[4]; } PadSave;
#define PAD_ROW(i) ((PadRow *)((s32)((PadCfg *)rt)->rows + (i) * sizeof(PadRow)))
    s16 *rt = lbl_801AC6B0;
    u32 *f;
    s32 i;
    switch (arg0) {
    case 1:
        lbl_801AA12C[2] = rt[0];
        lbl_801AA12C[0x18] = rt[1];
        lbl_801AA12C[0x19] = rt[2];
        lbl_801AA12C[0x1A] = (rt[3] == 0) ? 3 : 5;
        lbl_801AA12C[0x1B] = rt[4];
        lbl_801AA12C[0x1D] = rt[5];
        lbl_801AA12C[0x1E] = (rt[6] == 1) ? 0x80 : 0;
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            ((PadSave *)lbl_801AA6A0)->maps[i].v[0] = fn_8005CC60(1, PAD_ROW(i)->v[1]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[1] = fn_8005CC60(1, PAD_ROW(i)->v[0]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[2] = fn_8005CC60(1, PAD_ROW(i)->v[2]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[3] = fn_8005CC60(1, PAD_ROW(i)->v[3]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[4] = fn_8005CC60(1, PAD_ROW(i)->v[4]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[5] = fn_8005CC60(1, PAD_ROW(i)->v[5]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[6] = fn_8005CC60(1, PAD_ROW(i)->v[6]);
            ((PadSave *)lbl_801AA6A0)->maps[i].v[7] = fn_8005CC60(1, PAD_ROW(i)->v[7]);
            lbl_801AA12C[0x24 + i] = PAD_ROW(i)->v[8];
        }
        break;
    case 3:
        lbl_801AA12C[3] = rt[8];
        lbl_801AA12C[5] = rt[9];
        lbl_801AA12C[6] = rt[10];
        break;
    case 5:
        lbl_801AA12C[0xE] = rt[0x14];
        break;
    case 9:
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) = rt[0x75];
        f = (u32 *)((u8 *)lbl_801AA12C + 0x54);
        *f &= ~7;
        switch (rt[0x76]) {
        case 0: break;
        case 1: *f |= 1; break;
        case 2: *f |= 2; break;
        case 3: *f |= 4; break;
        }
        *f &= ~0x38;
        switch (rt[0x77]) {
        case 0: break;
        case 1: *f |= 8; break;
        case 2: *f |= 0x10; break;
        case 3: *f |= 0x20; break;
        }
        *f &= ~0xC0;
        switch (rt[0x78]) {
        case 0: break;
        case 1: *f |= 0x40; break;
        case 2: *f |= 0x80; break;
        }
        *f &= ~0x100;
        switch (rt[0x79]) {
        case 0: break;
        case 1: *f |= 0x100; break;
        }
        *f &= ~0x200;
        switch (rt[0x7A]) {
        case 0: break;
        case 1: *f |= 0x200; break;
        }
        *f &= ~0x400;
        switch (rt[0x7B]) {
        case 0: break;
        case 1: *f |= 0x400; break;
        }
        *f &= ~0x3800;
        switch (rt[0x7C]) {
        case 0: break;
        case 1: *f |= 0x800; break;
        case 2: *f |= 0x1000; break;
        case 3: *f |= 0x2000; break;
        }
        break;
    }
    return 0;
}
extern s16 lbl_801AC6B0[];
int fn_8008E740(int v);
int fn_8008E7AC(int v);
s32 fn_8005DF9C(u32 arg0, s32 arg1) {
    s16 *b = lbl_801AC6B0;
    switch (arg0) {
    case 0:
        b[0] = 3; b[1] = 3; b[2] = 2; b[3] = 0; b[4] = 2; b[5] = 1; b[6] = 1;
        break;
    case 1: {
        s16 *c = b + arg1 * 9;
        b = c;
        b[0x17] = 0; b[0x16] = 1; b[0x18] = 2; b[0x19] = 3;
        b[0x1A] = 4; b[0x1B] = 5; b[0x1C] = 6; b[0x1D] = 7; b[0x1E] = 0;
        break;
    }
    case 2: {
        s16 *p3, *p2, *p1;
        p1 = &b[9];
        p2 = &b[10];
        p3 = &b[17];
        b[8] = 1; b[9] = 100; b[10] = 100; b[11] = 0; b[12] = 0; b[13] = 0;
        b[14] = b[12]; b[15] = 0; b[16] = 0;
        goto test;
        do {
            fn_8008ED30();
        test:
            *p3 -= 1;
        } while (*p3 != 0);
        fn_8008E740(*p2);
        fn_8008E7AC(*p1);
        break;
    }
    case 3:
        b[18] = 1; b[19] = 1;
        break;
    case 4:
        b[20] = 0;
        break;
    case 5:
        b[0x75] = 0; b[0x76] = 0; b[0x77] = 0; b[0x78] = 0;
        b[0x79] = 0; b[0x7A] = 0; b[0x7B] = 0; b[0x7C] = 0;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    return 0;
}

s32 fn_8005E130(void) {
    s16 *b = lbl_801AC6B0;
    s16 *p;
    s16 *q;
    s32 i;
    if (b[0x3A] != b[0]) return 1;
    if (b[0x3B] != b[1]) return 1;
    if (b[0x3C] != b[2]) return 1;
    if (b[0x3D] != b[3]) return 1;
    if (b[0x3E] != b[4]) return 1;
    if (b[0x44] != b[10]) return 1;
    if (b[0x43] != b[9]) return 1;
    p = b + 0x16;
    q = b + 0x50;
    for (i = 0; i < 4; i++) {
        if (q[0] != p[0]) return 1;
        if (q[1] != p[1]) return 1;
        if (q[2] != p[2]) return 1;
        if (q[3] != p[3]) return 1;
        if (q[4] != p[4]) return 1;
        if (q[5] != p[5]) return 1;
        if (q[6] != p[6]) return 1;
        if (q[7] != p[7]) return 1;
        if (q[8] != p[8]) return 1;
        p += 9;
        q += 9;
    }
    if (b[0x4E] != b[0x14]) return 1;
    return 0;
}

s32 fn_8005E2F4(void *a, s32 b0, s32 c, s32 d)
{
    u8 *p = (u8 *)a;
    u8 *b = (u8 *)b0;
    s32 r0;
    s32 v;
    s32 i;
    u8 *rt = (u8 *)RT;
    u8 *base = lbl_80181170;
    s16 *e;

    if (p != 0) {
        r0 = *(s32 *)(p + 0x1E8);
        p += 0xAC;
    } else if (b != 0) {
        r0 = *(s32 *)(b + 0x10C);
        switch (((u32 *)(b + 0x110))[d]) {
        case 2: v = ((s16 *)(rt + 0x2C))[d * 9 + 0]; break;
        case 3: v = ((s16 *)(rt + 0x2C))[d * 9 + 1]; break;
        case 4: v = ((s16 *)(rt + 0x2C))[d * 9 + 2]; break;
        case 5: v = ((s16 *)(rt + 0x2C))[d * 9 + 3]; break;
        case 6: v = ((s16 *)(rt + 0x2C))[d * 9 + 4]; break;
        case 7: v = ((s16 *)(rt + 0x2C))[d * 9 + 5]; break;
        case 8: v = ((s16 *)(rt + 0x2C))[d * 9 + 6]; break;
        case 0: case 1: case 9: case 10: case 11: case 12:
        default: v = 0; break;
        }
    }
    if (c == 1) {
        switch (r0) {
        case 0:
            fn_8005E2F4_set(*(u8 **)(p + 0x11C), 0, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x1FB4));
            fn_8005E2F4_set(*(u8 **)(p + 0x120), 1, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x1FB8));
            break;
        case 1:
            fn_8005E2F4_set(*(u8 **)(p + 0x11C), 0, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x2118));
            fn_8005E2F4_set(*(u8 **)(p + 0x120), 1, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x211C));
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                u8 *o = *(u8 **)(b + 0xE8 + d * 8 + i * 4);
                s32 sel;
                s32 f;
                if (d == 0) {
                    *(s32 *)(o + 0x4C) = 0x120000;
                } else if (d == 1) {
                    *(s32 *)(o + 0x4C) = 0x1520000;
                }
                *(s32 *)(o + 0x64) = 0x10;
                *(s32 *)(o + 0x6C) = 0x18;
                *(s32 *)(o + 0x54) = (*(s32 *)(o + 0x6C) * i + 0x16E) << 16;
                *(s32 *)(o + 0x5C) = -0x100;
                *(s32 *)(o + 0x60) = -1;
                *(u32 *)(o + 0xDC) = *(u32 *)(base + v * 8 + 0x2240 + *(s32 *)(b + d * 4 + 0x110) * 64 + i * 4);
                f = GS[4];
                sel = *(s32 *)(b + d * 4 + 0x110);
                if (f == 0 && sel == 0xC) {
                    *(u32 *)(o + 0xDC) = *(u32 *)(base + sel * 64 + i * 4 + 0x2248);
                } else if (f == 4 && sel == 0xC) {
                    *(u32 *)(o + 0xDC) = *(u32 *)(base + sel * 64 + i * 4 + 0x2250);
                }
                *(s32 *)(o + 0x28) = 0x14;
                *(u32 *)(o + 8) |= 4;
                *(u32 *)(o + 4) &= 0xFFFEFFFF;
            }
            break;
        case 3:
            fn_8005E2F4_set(*(u8 **)(p + 0x11C), 0, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x2688));
            fn_8005E2F4_set(*(u8 **)(p + 0x120), 1, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x268C));
            break;
        case 5:
            fn_8005E2F4_set(*(u8 **)(p + 0x11C), 0, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x2738));
            fn_8005E2F4_set(*(u8 **)(p + 0x120), 1, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x273C));
            break;
        case 8:
            fn_8005E2F4_set(*(u8 **)(p + 0x11C), 0, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x2778));
            fn_8005E2F4_set(*(u8 **)(p + 0x120), 1, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x277C));
            break;
        case 9:
            fn_8005E2F4_set(*(u8 **)(p + 0x11C), 0, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x2914));
            fn_8005E2F4_set(*(u8 **)(p + 0x120), 1, *(u32 *)(base + *(s32 *)(p + 0x134) * 8 + 0x2918));
            break;
        }
    } else if (c == 0) {
        switch (r0) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            *(u32 *)(*(u8 **)(p + 0x11C) + 4) |= 0x10000;
            *(u32 *)(*(u8 **)(p + 0x120) + 4) |= 0x10000;
            break;
        }
    }
    return 0;
}

extern s32 lbl_801FE5AC;
s32 fn_8005EAA8(u8 *a, u8 *b, s32 mode, s32 val, s32 idx) {
    s32 *out1;
    s32 *out2;
    s32 type;
    u8 *s;

    if (a != 0) {
        s = a + 0xac;
        out1 = (s32 *)(s + 0x140);
        out2 = (s32 *)(s + 0x144);
        type = *(s32 *)(s + 0x13c);
        b = *(u8 **)(s + 0x88);
        a = *(u8 **)(a + 0x130);
    } else if (b != 0) {
        type = *(s32 *)(b + 0x10c);
        a = *(u8 **)(b + idx * 8 + 0xd8);
        out1 = (s32 *)(b + idx * 4 + 0x120);
        out2 = (s32 *)(b + idx * 4 + 0x130);
        b = *(u8 **)(b + idx * 8 + 0xdc);
    }
    switch (mode) {
    case 0:
        switch (type) {
        case 0:
            *(s32 *)(a + 0x5c) = 0xff8020ff;
            *(s32 *)(a + 0xdc) = lbl_801FE5AC;
            *(s32 *)(b + 0x5c) = 0xff8020ff;
            *(s32 *)(b + 0xdc) = lbl_801FE5AC;
            break;
        case 1:
            *(s32 *)(a + 0x4c) = 0x1710000;
            *(s32 *)(a + 0x64) = -0x12;
            *(s32 *)(a + 0x6c) = 0x12;
            *(s32 *)(b + 0x4c) = 0x20a0000;
            *(s32 *)(b + 0x64) = 0x12;
            *(s32 *)(b + 0x6c) = 0x12;
            break;
        case 2:
            if (idx == 0) {
                *(s32 *)(a + 0x4c) = 0x870000;
                *(s32 *)(a + 0x64) = -0x12;
                *(s32 *)(a + 0x6c) = 0x12;
                *(s32 *)(a + 0x5c) = 0xff8020ff;
                *(s32 *)(a + 0xdc) = lbl_801FE5AC;
                *(s32 *)(b + 0x4c) = 0x1200000;
                *(s32 *)(b + 0x64) = 0x12;
                *(s32 *)(b + 0x6c) = 0x12;
                *(s32 *)(b + 0x5c) = 0xff8020ff;
                *(s32 *)(b + 0xdc) = lbl_801FE5AC;
            } else if (idx == 1) {
                *(s32 *)(a + 0x4c) = 0x1cb0000;
                *(s32 *)(a + 0x64) = -0x12;
                *(s32 *)(a + 0x6c) = 0x12;
                *(s32 *)(a + 0x5c) = 0xff8020ff;
                *(s32 *)(a + 0xdc) = lbl_801FE5AC;
                *(s32 *)(b + 0x4c) = 0x2640000;
                *(s32 *)(b + 0x64) = 0x12;
                *(s32 *)(b + 0x6c) = 0x12;
                *(s32 *)(b + 0x5c) = 0xff8020ff;
                *(s32 *)(b + 0xdc) = lbl_801FE5AC;
            }
            break;
        case 3:
            *(s32 *)(a + 0x4c) = 0x1710000;
            *(s32 *)(a + 0x64) = -0x12;
            *(s32 *)(a + 0x6c) = 0x12;
            *(s32 *)(b + 0x4c) = 0x22e0000;
            *(s32 *)(b + 0x64) = 0x12;
            *(s32 *)(b + 0x6c) = 0x12;
            break;
        case 4:
            *(s32 *)(a + 0x4c) = 0xcf0000;
            *(s32 *)(a + 0x64) = -0x12;
            *(s32 *)(a + 0x6c) = 0x12;
            *(s32 *)(b + 0x4c) = 0x22e0000;
            *(s32 *)(b + 0x64) = 0x12;
            *(s32 *)(b + 0x6c) = 0x12;
            break;
        case 5:
            *(s32 *)(a + 0x4c) = 0xf30000;
            *(s32 *)(a + 0x64) = -0x12;
            *(s32 *)(a + 0x6c) = 0x12;
            *(s32 *)(b + 0x4c) = 0x1320000;
            *(s32 *)(b + 0x64) = 0x12;
            *(s32 *)(b + 0x6c) = 0x12;
            break;
        case 8:
            *(s32 *)(a + 0x4c) = 0x1050000;
            *(s32 *)(a + 0x64) = -0x12;
            *(s32 *)(a + 0x6c) = 0x12;
            *(s32 *)(a + 0x5c) = 0xff8020ff;
            *(s32 *)(a + 0xdc) = lbl_801FE5AC;
            *(s32 *)(b + 0x4c) = 0x19e0000;
            *(s32 *)(b + 0x64) = 0x12;
            *(s32 *)(b + 0x6c) = 0x12;
            *(s32 *)(b + 0x5c) = 0xff8020ff;
            *(s32 *)(b + 0xdc) = lbl_801FE5AC;
            break;
        case 9:
            *(s32 *)(a + 0x4c) = 0x1830000;
            *(s32 *)(a + 0x64) = -0x12;
            *(s32 *)(a + 0x6c) = 0x12;
            *(s32 *)(a + 0x5c) = 0xff8020ff;
            *(s32 *)(a + 0xdc) = lbl_801FE5AC;
            *(s32 *)(b + 0x4c) = 0x2520000;
            *(s32 *)(b + 0x64) = 0x12;
            *(s32 *)(b + 0x6c) = 0x12;
            *(s32 *)(b + 0x5c) = 0xff8020ff;
            *(s32 *)(b + 0xdc) = lbl_801FE5AC;
            break;
        }
        break;
    case 2:
        *(s32 *)(a + 0x54) = val;
        *(u32 *)(a + 4) &= 0xfffeffff;
        *(s32 *)(b + 0x54) = val;
        *(u32 *)(b + 4) &= 0xfffeffff;
        break;
    case 1:
        *(u32 *)(a + 4) |= 0x10000;
        *(u32 *)(b + 4) |= 0x10000;
        break;
    case 3:
        *(s32 *)(a + 0x68) = *(s32 *)(a + 0x64);
        *(s32 *)(a + 0x64) = *(s32 *)(a + 0x64) << 1;
        *(s32 *)(a + 0x70) = *(s32 *)(a + 0x6c);
        *(s32 *)(a + 0x5c) = -1;
        *(s32 *)(a + 0x60) = 0xff8020ff;
        *(s32 *)(a + 0x3c) = 4;
        *(s32 *)(a + 0x28) = 4;
        *(u32 *)(a + 8) |= 0x24;
        *out2 = 4;
        break;
    case 4:
        *(s32 *)(b + 0x68) = *(s32 *)(b + 0x64);
        *(s32 *)(b + 0x64) = *(s32 *)(b + 0x64) << 1;
        *(s32 *)(b + 0x70) = *(s32 *)(b + 0x6c);
        *(s32 *)(b + 0x5c) = -1;
        *(s32 *)(b + 0x60) = 0xff8020ff;
        *(s32 *)(b + 0x3c) = 4;
        *(s32 *)(b + 0x28) = 4;
        *(u32 *)(b + 8) |= 0x24;
        *out2 = 4;
        break;
    case 5:
        switch (type) {
        case 8:
        case 9:
            *(s32 *)(a + 0x50) = *(s32 *)(a + 0x4c);
            *(s32 *)(a + 0x54) = -*(s32 *)(a + 0x6c) << 18;
            *(s32 *)(a + 0x58) = val;
            *(s32 *)(a + 0x24) = 0x14;
            *(u32 *)(a + 8) |= 0x2000000;
            *(u32 *)(a + 4) &= 0xfffeffff;
            *(s32 *)(b + 0x50) = *(s32 *)(b + 0x4c);
            *(s32 *)(b + 0x54) = -*(s32 *)(b + 0x6c) << 18;
            *(s32 *)(b + 0x58) = val;
            *(s32 *)(b + 0x24) = 0x14;
            *(u32 *)(b + 8) |= 0x2000000;
            *(u32 *)(b + 4) &= 0xfffeffff;
            *out1 = 0x14;
            break;
        default:
            *(s32 *)(a + 0x50) = *(s32 *)(a + 0x4c);
            *(s32 *)(a + 0x54) = (*(s32 *)(a + 0x6c) * 4 + 0x1e0) << 16;
            *(s32 *)(a + 0x58) = val;
            *(s32 *)(a + 0x24) = 0x14;
            *(u32 *)(a + 8) |= 0x2000000;
            *(u32 *)(a + 4) &= 0xfffeffff;
            *(s32 *)(b + 0x50) = *(s32 *)(b + 0x4c);
            *(s32 *)(b + 0x54) = (*(s32 *)(b + 0x6c) * 4 + 0x1e0) << 16;
            *(s32 *)(b + 0x58) = val;
            *(s32 *)(b + 0x24) = 0x14;
            *(u32 *)(b + 8) |= 0x2000000;
            *(u32 *)(b + 4) &= 0xfffeffff;
            *out1 = 0x14;
            break;
        }
        break;
    }
    return 0;
}

s32 fn_80060B00(SelMenuA *a, SelMenuB *b, void *c) {
    u8 *tbl = (u8 *)&lbl_80178CE8;
    s32 i, j;
    ColorItem *it;
    if (a != NULL) {
        SelInner *p = (SelInner *)&a->items[0];
        ColorItem **list = &p->items[10];
        s32 start, end;
        s16 *pp = (s16 *)(tbl + a->page * 4);
        start = pp[0xD34 / 2];
        end = pp[0xD36 / 2];
        if (a->page == 0) {
            list = p->items;
        }
        for (j = start; j < end; j++) {
            it = list[j];
            if (j == p->sel) {
                it->color = 0xFF8020FF;
            } else {
                it->color = 0x808080FF;
            }
        }
    } else if (b != NULL) {
        s32 start = *(s16 *)(tbl + b->page * 4 + 0xD34);
        s32 end = *(s16 *)(tbl + b->page * 4 + 0xD36);
        for (i = 0; i < 2; i++) {
            ColorItem **row = &b->items[i * 13];
            for (j = start; j < end; j++) {
                it = row[j];
                if (j == b->sel[i]) {
                    it->color = 0xFF8020FF;
                } else {
                    it->color = 0x808080FF;
                }
            }
            if (b->sel[i] == 10) {
                b->items[i * 13 + 9]->color = 0xFF8020FF;
            }
        }
    }
    return 0;
}

#pragma push
#pragma opt_strength_reduction off
s32 fn_80060C48(u8 *arg0, s32 arg1) {
    extern void fn_8005D61C(void *, s32, s32, s32);
    extern void fn_8005E2F4(void *, s32, s32, s32);
    u8 *base = arg0 + 0xAC;
    Item60 **list = (Item60 **)base;
    Item60 **q;
    s32 y;
    s32 i;
    Item60 *it;
    switch (arg1) {
    case 1:
        it = list[0];
        it->f64 = 0x16;
        it->f6C = 0x16;
        it->f4C = 0x200000;
        it->f50 = it->f4C;
        it->f54 = -(it->f6C * 4) << 16;
        it->f58 = 0x200000;
        it->f5C = 0x40A0FFFF;
        it->f24 = 0x14;
        it->f8 |= 0x02000000;
        it->f4 &= 0xFFFEFFFF;
        for (i = 1, y = 0x5C, q = list + 1; i < 7; i++) {
            it = *q;
            it->f64 = 0x12;
            it->f6C = 0x12;
            it->f4C = 0x200000;
            it->f50 = it->f4C;
            it->f54 = -(it->f6C * 4) << 16;
            it->f58 = y << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
            it->f4 &= 0xFFFEFFFF;
            if (i == *(s32 *)(base + 0x134)) {
                it->f5C = 0xFF8020FF;
            } else {
                it->f5C = 0x808080FF;
            }
            q++;
            y += 0x2C;
        }
        fn_8005D61C(arg0, 0, 0, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 7; i++) {
            it = list[i];
            it->f50 = it->f4C;
            it->f58 = -(it->f6C * 4) << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
        }
        break;
    }
    *(s32 *)(base + 0x140) = 0x14;
    return 0;
}
#pragma pop

#pragma push
#pragma opt_common_subs off
s32 fn_80061018(u8 *arg0, void *arg1) {
    s32 ret = 1;
    u8 *p = arg0 + 0xac;
    u8 *q;
    s32 v;
    if (*(u32 *)(arg0 + 0x1dc) & 2) {
        switch (*(u32 *)(p + 0x134)) {
        case 0:
            break;
        case 1:
            *(s32 *)(p + 0x13c) = 1;
            *(s32 *)(p + 0x134) = 1;
            fn_80068914(arg0, 1);
            break;
        case 2:
            fn_8005E2F4(arg0, 0, 0, 0);
            *(s32 *)(p + 0x13c) = 2;
            *(s32 *)(p + 0x134) = 2;
            fn_80068A00(arg0, 1);
            break;
        case 3:
            *(s32 *)(p + 0x13c) = 3;
            *(s32 *)(p + 0x134) = 1;
            fn_80068AD4(arg0, 1);
            break;
        case 4:
            fn_8005E2F4(arg0, 0, 0, 0);
            *(s32 *)(p + 0x13c) = 4;
            *(s32 *)(p + 0x134) = 1;
            fn_80068BF0(arg0, 1);
            break;
        case 5:
            *(s32 *)(p + 0x13c) = 5;
            *(s32 *)(p + 0x134) = 1;
            fn_80068CDC(arg0, 1);
            break;
        case 6:
            if (*(s16 *)((u8 *)lbl_801AA12C + 0x1c) != 0) {
                if (fn_8005E130() != 0) {
                    fn_8005D224(5);
                    *(s32 *)((u8 *)lbl_801AA6A0 + 0x20) = 1;
                }
                if (*(s32 *)((u8 *)lbl_801AA6A0 + 0x20) != 0) {
                    fn_8008F00C();
                    *(u32 *)(p + 0x130) |= 8;
                    fn_800C045C(1);
                    fn_8008F5E8(0x203, 10, 0, 0);
                    fn_8008F5E8(0x200, 10, 0, 0);
                } else {
                    *(u32 *)(p + 0x130) &= ~8;
                }
            } else {
                fn_800BF1E8(-9);
            }
            ret = 0;
            break;
        }
        *(u32 *)(p + 0x130) &= ~2;
        return ret;
    }
    if (lbl_801A8C34[8] & 0x10008) {
        *(s32 *)(p + 0x134) -= 1;
        if (*(s32 *)(p + 0x134) < 1) {
            *(s32 *)(p + 0x134) = 6;
        }
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
    } else if (lbl_801A8C34[8] & 0x20004) {
        *(s32 *)(p + 0x134) += 1;
        if (*(s32 *)(p + 0x134) > 6) {
            *(s32 *)(p + 0x134) = 1;
        }
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
    }
    if (lbl_801A8C34[10] & 0x200) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        *(s32 *)(p + 0x134) = 6;
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        q = *(u8 **)(p + 0x18);
        *(u32 *)(q + 4) &= 0xFFFF7FFF;
        v = *(s32 *)(p + 0x12c);
        *(s32 *)(q + 0x14) = v;
        *(s32 *)(q + 0x10) = v;
        *(s32 *)(q + 0x18) = 0;
        *(u32 *)(p + 0x130) |= 2;
        *(s32 *)(p + 0x140) = 0x18;
    } else if (lbl_801A8C34[10] & 0x1100) {
        fn_8008F5E8(0x300, 6, 0x7F00, 0);
        q = *(u8 **)(p + *(s32 *)(p + 0x134) * 4);
        *(u32 *)(q + 4) &= 0xFFFF7FFF;
        v = *(s32 *)(p + 0x12c);
        *(s32 *)(q + 0x14) = v;
        *(s32 *)(q + 0x10) = v;
        *(s32 *)(q + 0x18) = 0;
        *(u32 *)(p + 0x130) |= 2;
        *(s32 *)(p + 0x140) = 0x18;
    }
    return 1;
}
#pragma pop

s32 fn_800613F8(u8 *arg0, s32 arg1) {
    extern void fn_8005D61C(void *, s32, s32, s32);
    extern void fn_8005E2F4(void *, s32, s32, s32);
    u8 *base = arg0 + 0xAC;
    Menu69DF4 *m = (Menu69DF4 *)base;
    Item60 **q;
    s32 y;
    s32 i;
    Item60 *it;
    switch (arg1) {
    case 1:
        i = 0;
        while (i < 23) {
            it = m->items[i];
            it->f5C = 0;
            it->f4 |= 0x10000;
            i++;
        }
        it = m->items[0];
        it->f64 = 0x16;
        it->f6C = 0x16;
        it->f4C = 0x200000;
        it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
        it->f50 = it->f4C;
        it->f58 = 0x200000;
        it->f5C = 0x40A0FFFF;
        it->f24 = 0x14;
        it->f8 |= 0x02000000;
        it->f4 &= 0xFFFEFFFF;
        for (i = 1, y = 0x57; i < 8; i++, y += 0x27) {
            it = m->items[i];
            it->f64 = 0x12;
            it->f6C = 0x12;
            it->f4C = 0x200000;
            it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f50 = it->f4C;
            it->f58 = (i * 0x27 + 0x30) << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
            it->f4 &= 0xFFFEFFFF;
            if (i == m->sel134) {
                it->f5C = 0xFF8020FF;
            } else {
                it->f5C = 0x808080FF;
            }
        }
        fn_8005D61C(arg0, 0, 1, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 8; i++) {
            it = m->items[i];
            it->f50 = it->f4C;
            it->f58 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
        }
        break;
    }
    *(s32 *)(base + 0x140) = 0x14;
    return 0;
}

s32 fn_80061890(u8 *arg0, void *arg1) {
    u8 *p = arg0 + 0xac;
    u8 *q;
    s32 v;
    s32 sel;
    if (*(u32 *)(arg0 + 0x1dc) & 2) {
        *(s32 *)(p + 0x13c) = 0;
        *(s32 *)(p + 0x134) = 1;
        fn_80068914(arg0, 0);
        *(u32 *)(p + 0x130) &= ~2;
        return 1;
    }
    if (*(s32 *)(p + 0x144) == 0) {
        if (lbl_801A8C34[8] & 0x10008) {
            *(s32 *)(p + 0x134) -= 1;
            if (*(s32 *)(p + 0x134) < 1) {
                *(s32 *)(p + 0x134) = 7;
            }
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
        } else if (lbl_801A8C34[8] & 0x20004) {
            *(s32 *)(p + 0x134) += 1;
            if (*(s32 *)(p + 0x134) > 7) {
                *(s32 *)(p + 0x134) = 1;
            }
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
        } else if (lbl_801A8C34[8] & 0x40001) {
            if (fn_8005FA34(arg0, 0, arg1, -1, 0) != 0) {
                fn_8005EF58(arg0, 0, 3, 0);
            }
        } else if (lbl_801A8C34[8] & 0x80002) {
            if (fn_8005FA34(arg0, 0, arg1, 1, 0) != 0) {
                fn_8005EF58(arg0, 0, 4, 0);
            }
        }
    } else {
        *(s32 *)(p + 0x144) -= 1;
    }
    if (lbl_801A8C34[10] & 0x200) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        *(s32 *)(p + 0x134) = 7;
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        q = *(u8 **)(p + 0x44);
        *(u32 *)(q + 4) &= 0xFFFF7FFF;
        v = *(s32 *)(p + 0x12c);
        *(s32 *)(q + 0x14) = v;
        *(s32 *)(q + 0x10) = v;
        *(s32 *)(q + 0x18) = 0;
        *(u32 *)(p + 0x130) |= 2;
        *(s32 *)(p + 0x140) = 0x18;
    } else if (lbl_801A8C34[10] & 0x100) {
        sel = *(s32 *)(p + 0x134);
        switch (sel) {
        case 6:
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            fn_8005DF9C(1, 0);
            fn_8005D61C(arg0, 0, 1, 0);
            q = *(u8 **)(p + 0x40);
            *(u32 *)(q + 4) &= 0xFFFF7FFF;
            v = *(s32 *)(p + 0x128);
            *(s32 *)(q + 0x14) = v;
            *(s32 *)(q + 0x10) = v;
            *(s32 *)(q + 0x18) = 0;
            *(s32 *)(p + 0x140) = 6;
            break;
        case 7:
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            q = *(u8 **)(p + 0x44);
            *(u32 *)(q + 4) &= 0xFFFF7FFF;
            v = *(s32 *)(p + 0x12c);
            *(s32 *)(q + 0x14) = v;
            *(s32 *)(q + 0x10) = v;
            *(s32 *)(q + 0x18) = 0;
            *(u32 *)(p + 0x130) |= 2;
            *(s32 *)(p + 0x140) = 0x18;
            break;
        }
    }
    return 1;
}

s32 fn_80061C10(u8 *arg0, s32 arg1) {
    extern void fn_8005D61C(void *, s32, s32, s32);
    extern void fn_8005E2F4(void *, s32, s32, s32);
    Menu69DF4 *m = (Menu69DF4 *)(arg0 + 0xAC);
    Item60 **q;
    s32 y;
    s32 i;
    Item60 *it;
    switch (arg1) {
    case 1:
        for (i = 0; i < 0x17; i++) {
            it = m->items[i];
            it->f5C = 0;
            it->f4 |= 0x10000;
        }
        it = m->items[0];
        it->f64 = 0x16;
        it->f6C = 0x16;
        it->f4C = 0x200000;
        it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
        it->f50 = it->f4C;
        it->f58 = 0x200000;
        it->f5C = 0x40A0FFFF;
        it->f24 = 0x14;
        it->f8 |= 0x02000000;
        it->f4 &= 0xFFFEFFFF;
        for (i = 1, y = 0x4F, q = m->items + 1; i < 10; i++) {
            it = *q;
            it->f64 = 0x12;
            it->f6C = 0x12;
            it->f4C = 0x200000;
            it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f50 = it->f4C;
            it->f58 = y << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
            it->f4 &= 0xFFFEFFFF;
            if (i == m->sel134) {
                it->f5C = 0xFF8020FF;
            } else {
                it->f5C = 0x808080FF;
            }
            q++;
            y += 0x1F;
        }
        fn_8005D61C(arg0, 0, 3, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        break;
    case 0:
        for (i = 0; i < 10; i++) {
            it = m->items[i];
            it->f58 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
        }
        break;
    }
    *(s32 *)((u8 *)m + 0x140) = 0x14;
    return 0;
}

int fn_800621B4(int param_1)
{
    int st = *(int *)(param_1 + 0x1e4);
    if (st == 0) {
        *(int *)(param_1 + 0xac + 0x138) = 1;
    } else if (st == 1) {
        *(int *)(param_1 + 0xac + 0x138) = 0xf0;
    }
    return 0;
}

s32 fn_80062E38(void *arg0, s32 arg1) {
    u8 *tbl = (u8 *)&lbl_80178CE8;
    SelA *p = (SelA *)((u8 *)arg0 + 0xAC);
    u8 *rt = (u8 *)&lbl_801AC6B0;
    extern s32 fn_800621B4(void *, s32);
    extern s32 fn_80068AD4(void *, s32);
    extern s32 fn_80060B00(void *, s32, s32);
    extern s32 fn_8005DF9C(s32, s32);
    extern s32 fn_8008F00C(void);
    if (FLD(arg0, 0x1DC, u32) & 1) {
        fn_800621B4(arg0, arg1);
        return 1;
    }
    if (p->f130 & 2) {
        p->f13C = 0;
        p->f134 = 3;
        fn_80068AD4(arg0, 0);
        p->f130 &= ~2;
        return 1;
    }
    if (p->f144 == 0) {
        if (lbl_801A8C34[8] & 0x10008) {
            do {
                p->f134 = p->f134 - 1;
                if (p->f134 < 1) p->f134 = 9;
            } while (p->f134 == 5);
            fn_80060B00(arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
            if (p->f134 == 7) {
                if (FLD(rt, 0x18, s16) != FLD(rt, 0x1C, s16)) {
                    p->f138 = 0;
                    p->f130 |= 1;
                }
                return 1;
            }
            if (p->f134 == 4) {
                p->f3C->f5C = 0xFF8020FF;
            }
        } else if (lbl_801A8C34[8] & 0x20004) {
            do {
                p->f134 = p->f134 + 1;
                if (p->f134 > 9) p->f134 = 1;
            } while (p->f134 == 5);
            fn_80060B00(arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
            if (p->f134 == 7) {
                if (FLD(rt, 0x18, s16) != FLD(rt, 0x1C, s16)) {
                    p->f138 = 0;
                    p->f130 |= 1;
                }
                return 1;
            }
            if (p->f134 == 4) {
                p->f3C->f5C = 0xFF8020FF;
            }
        } else if (lbl_801A8C34[8] & 0x40001) {
            if (fn_8005FA34(arg0, 0, (void *)arg1, -1, 0) != 0) {
                fn_8005EF58(arg0, 0, 3, 0);
            }
        } else if (lbl_801A8C34[8] & 0x80002) {
            if (fn_8005FA34(arg0, 0, (void *)arg1, 1, 0) != 0) {
                fn_8005EF58(arg0, 0, 4, 0);
            }
        }
    } else {
        p->f144 = p->f144 - 1;
    }
    if (lbl_801A8C34[10] & 0x200) {
        SelB *q;
        fn_8008F5E8(0x303, -1, 0x7F00, 0);
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        p->f134 = 9;
        fn_80060B00(arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        q = p->f4C;
        q->f4 &= 0xFFFF7FFF;
        q->f10 = q->f14 = p->f12C;
        q->f18 = 0;
        p->f130 |= 2;
        p->f140 = 0x18;
    } else if (lbl_801A8C34[10] & 0x100) {
        switch (p->f134) {
        case 8: {
            SelB *q;
            fn_8008F00C();
            fn_8008F5E8(0x303, -1, 0x7F00, 0);
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            fn_8005DF9C(3, 0);
            fn_8005D61C(arg0, 0, 3, 0);
            q = p->f48;
            q->f4 &= 0xFFFF7FFF;
            q->f10 = q->f14 = p->f128;
            q->f18 = 0;
            p->f140 = 6;
            break;
        }
        case 9: {
            SelB *q;
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            while (FLD(rt, 0x22, s16) != 0) {
                fn_8008ED30();
                FLD(rt, 0x22, s16) = FLD(rt, 0x22, s16) - 1;
            }
            q = p->f4C;
            q->f4 &= 0xFFFF7FFF;
            q->f10 = q->f14 = p->f12C;
            q->f18 = 0;
            p->f130 |= 2;
            p->f140 = 0x18;
            break;
        }
        }
    } else if (lbl_801A8C34[10] & 0x400) {
        switch (p->f134) {
        case 4: {
            SelB *q;
            fn_8008F00C();
            fn_8008F5E8(0x203, FLD(tbl, FLD(rt, 0x16, s16) * 2, s16), 0, 0);
            fn_8008F5E8(0x200, FLD(tbl, FLD(rt, 0x16, s16) * 2, s16), 0, 0);
            q = p->f38;
            q->f4 &= 0xFFFF7FFF;
            q->f10 = q->f14 = p->f128;
            q->f18 = 0;
            p->f140 = 6;
            break;
        }
        case 7: {
            SelB *q;
            fn_8008F5E8(0x303, -1, 0x7F00, 0);
            fn_8008F5E8(0x300, FLD(tbl, FLD(rt, 0x18, s16) * 0x64 + FLD(rt, 0x1A, s16) * 2 + 0x30, s16), 0x7F00, 0);
            q = p->f44;
            q->f4 &= 0xFFFF7FFF;
            q->f10 = q->f14 = p->f128;
            q->f18 = 0;
            p->f140 = 6;
            break;
        }
        }
    } else if (lbl_801A8C34[10] & 0x800) {
        switch (p->f134) {
        case 4:
            fn_8008F00C();
            break;
        case 7:
            fn_8008F5E8(0x303, -1, 0x7F00, 0);
            break;
        default:
            break;
        }
    }
    return 1;
}

s32 fn_8006342C(s32 arg0, s32 arg1) {
    u8 rows[18 * 0x32];
    s32 i;
    for (i = 0; i < 18; i++) {
        memcpy(rows + i * 0x32, lbl_801AA6A0 + i * 0x32 + 0x54C, 0x32);
    }
    return 0;
}

s32 fn_80063D64(u8 *arg0, s32 arg1) {
    typedef struct H24 { u8 pad[0x24]; u32 f24; } H24;
#define FLAGS (((H24 *)lbl_801AA12C)->f24)
#define SKIP(i, f) (((i) == 4 && !((f) & 8)) || (i) == 5 || ((i) == 7 && !((f) & 4)) || ((i) == 9 && !((f) & 1)) || ((i) == 14 && !((f) & 2)))
    Lbl80178CE8 *tbl = &lbl_80178CE8;
    O65 *o;
    s32 *pos;
    s32 *alpha;
    u8 *show;
    u32 flags;
    u32 *pflags;
    s32 i;
    B65 *b;
    s32 j, k;
    b = (B65 *)(arg0 + 0xAC);
    for (i = 1; i < 18; i++) {
        if (SKIP(i, FLAGS)) continue;
        o = b->a28[i + 4];
        if (i == arg1) {
            o->f5C = 0xFF8020FF;
        } else {
            o->f5C = -1;
        }
    }
    pflags = &FLAGS;
    flags = *pflags;
    do {
        arg1--;
        if (arg1 < 0) {
            arg1 = 17;
        }
    } while (arg1 <= 0 || SKIP(arg1, flags));
    for (i = 1; i < 18; i++) {
        if (SKIP(i, *pflags)) continue;
        j = arg1;
        pos = tbl->unkD84;
        alpha = tbl->unkDCC;
        show = tbl->unkE14;
        for (k = 0; k < 18; k++, pos++, alpha++, show++, j++) {
            if (j >= 18) {
                j = 0;
            }
            if (j == 0 || SKIP(j, *pflags)) continue;
            o = b->a148[i][j];
            o->f50 = *pos;
            o->f58 = o->f54;
            o->f60 = (o->f5C & ~0xFF) + *alpha;
            o->f24 = o->f28 = 4;
            o->f8 |= 6;
            if (*show != 0) {
                o->f4 &= ~0x10000;
            } else {
                o->f4 |= 0x10000;
            }
        }
    }
    j = arg1;
    pos = tbl->unkD84;
    alpha = tbl->unkDCC;
    show = tbl->unkE14;
    for (k = 0; k < 18; k++, pos++, alpha++, show++, j++) {
        if (j >= 18) {
            j = 0;
        }
        if (j == 0 || SKIP(j, *pflags)) continue;
        o = b->aD4[j];
        o->f50 = *pos;
        o->f58 = o->f54;
        o->f60 = (o->f5C & ~0xFF) + *alpha;
        o->f24 = o->f28 = 4;
        o->f8 |= 6;
        if (*show != 0) {
            o->f4 &= ~0x10000;
        } else {
            o->f4 |= 0x10000;
        }
    }
    return 0;
#undef SKIP
#undef FLAGS
}

s32 fn_80064130(s32 arg0) {
    Rec64130 r[18];
    s32 idx[18];
    s32 i, j, k, total;
    for (i = 0; i < 18; i++) {
        memcpy(&r[i], lbl_801AA6A0 + 0x54C + i * 0x32, 0x32);
    }
    memcpy(&r[0], &r[11], 0x32); memcpy(&r[11], &r[12], 0x32); memcpy(&r[12], &r[0], 0x32);
    for (i = 0; i < 18; i++) { u16 t = r[i].f[18]; r[i].f[18] = r[i].f[19]; r[i].f[19] = t; }
    for (i = 0; i < 18; i++) idx[i] = i;
    for (i = 1; i < 17; i++) {
        for (j = 1; j < 17; j++) {
            if (r[idx[j + 1]].f[0] > r[idx[j]].f[0]) {
                k = idx[j]; idx[j] = idx[j + 1]; idx[j + 1] = k;
            }
        }
    }
    total = 0;
    for (i = 1; i < 18; i++) total += r[i].f[0];
    if (total == 0) total = 1;
    return 0;
}

s32 fn_80064AA4(u8 *arg0, s32 arg1) {
    extern u8 lbl_801AA6A0[];
    extern u8 lbl_80181170[];
    extern s16 lbl_801AA12C[];
    extern s16 lbl_801AC6B0[];
    extern f32 lbl_80200B40, lbl_80200B44, lbl_80200B48;
    extern int sprintf(s32, u8 *, ...);
    u16 buf[18][25];
    s32 tail;
    s32 pad[3];
    u8 *base;
    u8 *e;
    u8 *e2;
    f32 f27, f29, f30, f31;
    s32 i, k, sum, v, q, r, wa, wb;
    u8 *f = lbl_80181170;
    base = arg0 + 0xAC;
    for (i = 0; i < 18; i++) {
        memcpy(buf[i], lbl_801AA6A0 + 0x54C + i * 0x32, 0x32);
    }
    memcpy(buf[0], buf[11], 0x32);
    memcpy(buf[11], buf[12], 0x32);
    memcpy(buf[12], buf[0], 0x32);
    for (i = 0; i < 18; i++) {
        u16 t = buf[i][18];
        buf[i][18] = buf[i][19];
        buf[i][19] = t;
    }
    memcpy(buf[0], buf[14], 0x32);
    memcpy(buf[14], buf[15], 0x32);
    memcpy(buf[15], buf[0], 0x32);
    for (i = 0; i < 18; i++) {
        u16 t = buf[i][21];
        buf[i][21] = buf[i][22];
        buf[i][22] = t;
    }
    sprintf(*(s32 *)(f + 0x3260), f + 0x3E2C);
    e = *(u8 **)(base + 0x38);
    *(s32 *)(e + 0x64) = 0x10;
    *(s32 *)(e + 0x6C) = 0x10;
    *(s32 *)(e + 0x4C) = 0x200000;
    *(s32 *)(e + 0x50) = *(s32 *)(e + 0x4C);
    *(s32 *)(e + 0x54) = 0x870000;
    *(s32 *)(e + 0x5C) = 0x40FF40FF;
    *(s32 *)(e + 0xDC) = *(s32 *)(f + 0x3260);
    *(s32 *)(e + 4) &= 0xFFFEFFFF;
    tail = 0x900000;
    f29 = lbl_80200B40;
    f30 = lbl_80200B44;
    f31 = lbl_80200B48;
    k = 1;
    for (i = 1; i < 18; i++, base += 4) {
        switch (i) {
        case 4:
            if (!(*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 8)) continue;
            break;
        case 5:
            continue;
        case 7:
            if (!(*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 4)) continue;
            break;
        case 9:
            if (!(*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 1)) continue;
            break;
        case 14:
            if (!(*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 2)) continue;
            break;
        }
        wa = *(u16 *)((u8 *)buf + arg1 * 0x32 + 2 + (i - 1) * 2 + 0xE);
        wb = *(u16 *)((u8 *)buf + arg1 * 2 + 0x32 + (i - 1) * 0x32 + 0xE);
        sum = wa + wb;
        v = wa * 1000 / (sum == 0 ? 1 : sum);
        f27 = (f32)v / f29;
        q = v / 10;
        r = v % 10;
        if (wa > 9999) wa = 9999;
        if (wb > 9999) wb = 9999;
        sprintf(*(s32 *)(f + 0x3260 + i * 4), f + 0x3E54, *(s32 *)(f + 0x3260 + i * 4 + 0xE4), q, r, wa, wb);
        e = *(u8 **)(base + 4 + 0x38);
        *(s32 *)(e + 0x64) = 0x10;
        *(s32 *)(e + 0x6C) = 0x10;
        *(s32 *)(e + 0x4C) = 0x100000;
        *(s32 *)(e + 0x50) = *(s32 *)(e + 0x4C);
        *(s32 *)(e + 0x54) = ((0x119 / lbl_801AC6B0[0x15]) * k + 0x87) << 16;
        if (i == arg1) *(s32 *)(e + 0x5C) = 0xFF8020FF;
        else if (sum == 0) *(s32 *)(e + 0x5C) = 0x808080FF;
        else *(s32 *)(e + 0x5C) = -1;
        *(s32 *)(e + 0xDC) = *(s32 *)(f + 0x3260 + i * 4);
        *(s32 *)(e + 4) &= 0xFFFEFFFF;
        e2 = *(u8 **)(base + 4 + 0x8C);
        *(s32 *)(e2 + 0x4C) = tail;
        *(s32 *)(e2 + 0x54) = ((0x119 / lbl_801AC6B0[0x15]) * k + 0x89) << 16;
        *(s32 *)(e2 + 0x68) = (r > 4 ? q + 1 : q) * 2;
        k++;
        *(s32 *)(e2 + 0x70) = *(s32 *)(e2 + 0x6C);
        *(f32 *)(e2 + 0xB4) = f30;
        *(f32 *)(e2 + 0xB8) = f30;
        *(f32 *)(e2 + 0xBC) = f27;
        *(f32 *)(e2 + 0xC0) = f30;
        *(f32 *)(e2 + 0xC4) = f27;
        *(f32 *)(e2 + 0xC8) = f31;
        *(f32 *)(e2 + 0xCC) = f30;
        *(f32 *)(e2 + 0xD0) = f31;
        *(s32 *)(e2 + 0x5C) = -1;
        *(s32 *)(e2 + 0x3C) = 4;
        *(s32 *)(e2 + 0x40) = 4;
        *(s32 *)(e2 + 8) |= 0x60;
        *(s32 *)(e2 + 4) &= 0xFFFEFFFF;
    }
    return 0;
}

int fn_80065130(char *arg0, int arg1) {
    unsigned int **p = (unsigned int **)(arg0 + 0xe4);
    int i;
    for (i = 0; i < 23; i++) {
        p[i][1] |= 0x10000;
    }
    return 0;
}

s32 fn_80065BAC(void *arg0, s32 arg1) {
    extern void fn_8005D61C(void *, s32, s32, s32);
    extern void fn_80065130(void *, s32);
    B65 *b = (B65 *)((u8 *)arg0 + 0xAC);
    O65 *o;
    u32 i;
    s32 k;
    s32 j;
    switch (arg1) {
    case 1:
        for (i = 0; i < 23; i++) {
            o = b->a28[i];
            o->f5C = 0;
            o->f4 |= 0x10000;
        }
        o = b->a28[0];
        o->f64 = 0x16;
        o->f6C = 0x16;
        o->f4C = 0x200000;
        o->f54 = ((o->f6C * 4) + 0x1E0) << 16;
        o->f50 = o->f4C;
        o->f58 = 0x200000;
        o->f5C = 0x40A0FFFF;
        o->f24 = 0x14;
        o->f8 |= 0x02000000;
        o->f4 &= ~0x10000;
        k = 0x42;
        for (j = 1; j < 4; j++) {
            o = b->a28[j];
            o->f64 = 0x12;
            o->f6C = 0x12;
            o->f4C = 0x200000;
            o->f54 = ((o->f6C * 4) + 0x1E0) << 16;
            o->f50 = o->f4C;
            o->f58 = (k & 0xFFFF) << 16;
            o->f24 = 0x14;
            o->f8 |= 0x02000000;
            if (j == 2) o->f4 |= 0x10000;
            else o->f4 &= ~0x10000;
            if (j == b->f134) o->f5C = 0xFF8020FF;
            else o->f5C = 0x808080FF;
            k += 0x12;
        }
        for (i = 0; i < 18; i++) {
            o = b->a8C[i];
            o->f50 = o->f4C;
            o->f64 = 0;
            o->f4 |= 0x10000;
        }
        o = b->a124;
        o->f60 = 0;
        o->f28 = 0x14;
        o->f8 |= 4;
        fn_8005D61C(arg0, 0, 4, 0);
        fn_80065130(arg0, 1);
        break;
    case 0:
        for (i = 0; i < 23; i++) {
            o = b->a28[i];
            o->f50 = o->f4C;
            o->f58 = ((o->f6C * 4) + 0x1E0) << 16;
            o->f24 = 0x14;
            o->f8 |= 0x02000000;
        }
        for (i = 0; i < 18; i++) {
            o = b->a8C[i];
            o->f50 = o->f4C;
            o->f58 = ((o->f6C * 4) + 0x1E0) << 16;
            o->f24 = 0x14;
            o->f8 |= 0x02000000;
        }
        for (j = 0; j < 18; j++) {
            for (i = 0; i < 18; i++) {
                o = b->a148[j][i];
                o->f50 = o->f4C;
                o->f58 = ((o->f6C * 4) + 0x1E0) << 16;
                o->f24 = 0x14;
                o->f8 |= 0x02000000;
            }
        }
        for (i = 0; i < 18; i++) {
            o = b->aD4[i];
            o->f50 = o->f4C;
            o->f58 = ((o->f6C * 4) + 0x1E0) << 16;
            o->f24 = 0x14;
            o->f8 |= 0x02000000;
        }
        o = b->a124;
        o->f60 = 0x80;
        o->f28 = 0x14;
        o->f8 |= 4;
        break;
    }
    b->f140 = 0x14;
    return 0;
}

s32 fn_80068BF0(void *, s32);
s32 fn_8006685C(u8 *arg0, void *arg1) {
    u8 *p = arg0 + 0xac;
    u8 *q;
    s32 v;
    s32 sel;
    if (*(u32 *)(arg0 + 0x1dc) & 2) {
        *(s32 *)(p + 0x13c) = 0;
        *(s32 *)(p + 0x134) = 4;
        fn_80068BF0(arg0, 0);
        *(u32 *)(p + 0x130) &= ~2;
        return 1;
    }
    if (*(s32 *)(p + 0x144) == 0) {
        if (lbl_801A8C34[8] & 0x10008) {
            do {
                *(s32 *)(p + 0x134) -= 1;
                if (*(s32 *)(p + 0x134) < 1) {
                    *(s32 *)(p + 0x134) = 3;
                }
            } while (*(s32 *)(p + 0x134) == 2 && lbl_801AC6B0[0x24 / 2] < 4);
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
        } else if (lbl_801A8C34[8] & 0x20004) {
            do {
                *(s32 *)(p + 0x134) += 1;
                if (*(s32 *)(p + 0x134) > 3) {
                    *(s32 *)(p + 0x134) = 1;
                }
            } while (*(s32 *)(p + 0x134) == 2 && lbl_801AC6B0[0x24 / 2] < 4);
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
        } else if (lbl_801A8C34[8] & 0x40001) {
            if (fn_8005FA34(arg0, 0, arg1, -1, 0) != 0) {
                fn_8005EF58(arg0, 0, 3, 0);
            }
        } else if (lbl_801A8C34[8] & 0x80002) {
            if (fn_8005FA34(arg0, 0, arg1, 1, 0) != 0) {
                fn_8005EF58(arg0, 0, 4, 0);
            }
        }
    } else {
        *(s32 *)(p + 0x144) -= 1;
    }
    if (lbl_801A8C34[10] & 0x200) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        *(s32 *)(p + 0x134) = 3;
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        q = *(u8 **)(p + 0x34);
        *(u32 *)(q + 4) &= 0xFFFF7FFF;
        v = *(s32 *)(p + 0x12c);
        *(s32 *)(q + 0x14) = v;
        *(s32 *)(q + 0x10) = v;
        *(s32 *)(q + 0x18) = 0;
        *(u32 *)(p + 0x130) |= 2;
        *(s32 *)(p + 0x140) = 0x18;
    } else if (lbl_801A8C34[10] & 0x100) {
        sel = *(s32 *)(p + 0x134);
        switch (sel) {
        case 3:
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            q = *(u8 **)(p + 0x34);
            *(u32 *)(q + 4) &= 0xFFFF7FFF;
            v = *(s32 *)(p + 0x12c);
            *(s32 *)(q + 0x14) = v;
            *(s32 *)(q + 0x10) = v;
            *(s32 *)(q + 0x18) = 0;
            *(u32 *)(p + 0x130) |= 2;
            *(s32 *)(p + 0x140) = 0x18;
            break;
        }
    }
    return 1;
}

s32 fn_80066B70(u8 *arg0, s32 arg1) {
    extern void fn_8005D61C(void *, s32, s32, s32);
    extern void fn_8005E2F4(void *, s32, s32, s32);
    extern void fn_8008F00C(void);
    extern void fn_8008F5E8(s32, s32, s32, s32);
    u8 *base = arg0 + 0xAC;
    Item60 **list = (Item60 **)base;
    Item60 **q;
    s32 y;
    s32 i;
    Item60 *it;
    switch (arg1) {
    case 1:
        for (i = 0; i < 0x17; i++) {
            it = list[i];
            it->f5C = 0;
            it->f4 |= 0x10000;
        }
        it = list[0];
        it->f64 = 0x16;
        it->f6C = 0x16;
        it->f4C = 0x200000;
        it->f50 = it->f4C;
        it->f54 = -(it->f6C * 4) << 16;
        it->f58 = 0x200000;
        it->f5C = 0x40A0FFFF;
        it->f24 = 0x14;
        it->f8 |= 0x02000000;
        it->f4 &= 0xFFFEFFFF;
        for (i = 1, y = 0x6E, q = list + 1; i < 5; i++) {
            it = *q;
            it->f64 = 0x12;
            it->f6C = 0x12;
            it->f4C = 0x200000;
            it->f50 = it->f4C;
            it->f54 = -(it->f6C * 4) << 16;
            it->f58 = y << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
            it->f4 &= 0xFFFEFFFF;
            if (i == *(s32 *)(base + 0x134)) {
                it->f5C = 0xFF8020FF;
            } else {
                it->f5C = 0x808080FF;
            }
            q++;
            y += 0x3E;
        }
        fn_8005D61C(arg0, 0, 5, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        fn_8008F00C();
        break;
    case 0:
        for (i = 0; i < 5; i++) {
            it = list[i];
            it->f50 = it->f4C;
            it->f58 = -(it->f6C * 4) << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
        }
        fn_8008F5E8(0x203, 0xA, 0, 0);
        fn_8008F5E8(0x200, 0xA, 0, 0);
        break;
    }
    *(s32 *)(base + 0x140) = 0x14;
    return 0;
}

s32 fn_800BF1FC(s32);
void fn_800C0414(s32);
void fn_800C1678(s32);
s32 fn_80067020(u8 *arg0, void *arg1) {
    u8 *q;
    s32 v;
    s32 sel;
    u8 *tbl = (u8 *)lbl_801AC6B0;
    u8 *p = arg0 + 0xac;
    if (fn_800BF1FC(2) != 0) {
        return 1;
    }
    if (fn_800BF1FC(4) != 0) {
        fn_8005CD64(5);
        fn_8005D61C(arg0, 0, 5, 0);
        fn_800BF1E8(-5);
    }
    if (*(u32 *)(p + 0x130) & 2) {
        *(s32 *)(p + 0x13c) = 0;
        *(s32 *)(p + 0x134) = 5;
        fn_80068CDC(arg0, 0);
        *(u32 *)(p + 0x130) &= ~2;
        return 1;
    }
    if (*(s32 *)(p + 0x144) == 0) {
        if (lbl_801A8C34[8] & 0x10008) {
            *(s32 *)(p + 0x134) -= 1;
            if (*(s32 *)(p + 0x134) < 1) {
                *(s32 *)(p + 0x134) = 4;
            }
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
        } else if (lbl_801A8C34[8] & 0x20004) {
            *(s32 *)(p + 0x134) += 1;
            if (*(s32 *)(p + 0x134) > 4) {
                *(s32 *)(p + 0x134) = 1;
            }
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
        } else if (lbl_801A8C34[8] & 0x40001) {
            if (fn_8005FA34(arg0, 0, arg1, 1, 0) != 0) {
                fn_8005EF58(arg0, 0, 3, 0);
            }
        } else if (lbl_801A8C34[8] & 0x80002) {
            if (fn_8005FA34(arg0, 0, arg1, 1, 0) != 0) {
                fn_8005EF58(arg0, 0, 4, 0);
            }
        }
    } else {
        *(s32 *)(p + 0x144) -= 1;
    }
    if (lbl_801A8C34[10] & 0x200) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        *(s32 *)(p + 0x134) = 4;
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        q = *(u8 **)(p + 0x38);
        *(u32 *)(q + 4) &= 0xFFFF7FFF;
        v = *(s32 *)(p + 0x12c);
        *(s32 *)(q + 0x14) = v;
        *(s32 *)(q + 0x10) = v;
        *(s32 *)(q + 0x18) = 0;
        *(u32 *)(p + 0x130) |= 2;
        *(s32 *)(p + 0x140) = 0x18;
    } else if (lbl_801A8C34[10] & 0x100) {
        sel = *(s32 *)(p + 0x134);
        switch (sel) {
        case 3:
            if (fn_8005E130() != 0) {
                fn_8005D224(5);
                *(s32 *)(lbl_801AA6A0 + 0x20) = 1;
            }
            fn_800C1678(0);
            fn_8005CD64(1);
            fn_8005CD64(2);
            fn_8005CD64(3);
            fn_8005CD64(4);
            fn_8005CD64(5);
            memcpy(tbl + 0x74, tbl, 0x2C);
            memcpy(tbl + 0xA0, tbl + 0x2C, 0x12);
            memcpy(tbl + 0xB2, tbl + 0x3E, 0x12);
            memcpy(tbl + 0xC4, tbl + 0x50, 0x12);
            memcpy(tbl + 0xD6, tbl + 0x62, 0x12);
            break;
        case 2:
            fn_8005D224(5);
            fn_800C0414(0);
            break;
        case 4:
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            q = *(u8 **)(p + 0x38);
            *(u32 *)(q + 4) &= 0xFFFF7FFF;
            v = *(s32 *)(p + 0x12c);
            *(s32 *)(q + 0x14) = v;
            *(s32 *)(q + 0x10) = v;
            *(s32 *)(q + 0x18) = 0;
            *(u32 *)(p + 0x130) |= 2;
            *(s32 *)(p + 0x140) = 0x18;
            break;
        }
    }
    return 1;
}

s32 fn_80067460(void) {
    if (fn_800E8ADC() == 0) {
        fn_800A5ED8(0x69, 5);
        fn_800A5F90(0xB, 0, 0);
        fn_800A600C(0x80, 0x1AC);
        fn_800A6038(0x80, 0x10);
        fn_800A6218();
        fn_800A5ED8(0x69, 5);
        fn_800A5F90(0xC, 0, 0);
        fn_800A600C(0x168, 0x1AC);
        fn_800A6038(0x98, 0x10);
        fn_800A6218();
    }
    return 0;
}

s32 fn_800674FC(void) {
    *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
    return 0;
}

s32 fn_80067514(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xA0) = 0x78;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80067554(void *p) {
    P67554 *arg0 = p;
    int i;
    O67554 *o;
    for (i = 0; i < 8; i++) {
        o = arg0->objs[i];
        o->unk5C = (o->unk5C & ~0xFF) + 0xFF;
        o->unk8 &= ~4;
        if (o->unk8C == 0.0f) o->unk18 = 0;
    }
    o = arg0->unk4C;
    o->unk5C = (o->unk5C & ~0xFF) + 0xFF;
    o->unkF0 = 1.0f;
    o->unk8 &= ~0x14;
    if (o->unk8C == 0.0f) o->unk18 = 0;
    o = arg0->unk50;
    o->unk5C = (o->unk5C & ~0xFF) + 0xFF;
    o->unkF0 = 1.0f;
    o->unk8 &= ~0x14;
    if (o->unk8C == 0.0f) o->unk18 = 0;
    o = arg0->unk54;
    o->unk5C = (o->unk5C & ~0xFF) + 0xFF;
    o->unk18 = 0;
    o->unk8 &= ~4;
    o->unk4 |= 0x8000;
    o = arg0->unk58;
    o->unk5C = (o->unk5C & ~0xFF) + 0xFF;
    o->unk18 = 0;
    o->unk8 &= ~4;
    arg0->unkA0 = 0;
    ((struct G801A8D78*)lbl_801A8D78)->unk60 = 1;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80067748(void) {
    s32 *p110 = &RT[0x110/4];
    s32 *p1cc;
    s32 flags;
    RT[0xfc/4] = 0xff; RT[0x100/4] = 0x80; RT[0x104/4] = 0x40; RT[0x108/4] = 0; RT[0x10c/4] = 0;
    *p110 = 0; RT[0x114/4] = 0; RT[0x118/4] = 0; RT[0x11c/4] = 0; RT[0x120/4] = 0x40; RT[0x124/4] = 0x80;
    RT[0x1ac/4] = 0xff; RT[0x1b0/4] = 0x80; RT[0x1b4/4] = 0x40; RT[0x1b8/4] = 0; RT[0x1bc/4] = 0; RT[0x1c0/4] = 0;
    p1cc = &RT[0x1cc/4];
    RT[0x1c4/4] = 0; RT[0x1c8/4] = 0; *p1cc = 0; RT[0x1d0/4] = 0x40; RT[0x1d4/4] = 0x80;
    RT[0x128/4] = 0x14; RT[0x12c/4] = 0xf;
    RT[0x130/4] = 7; RT[0x134/4] = 7; RT[0x138/4] = 7; RT[0x13c/4] = 7; RT[0x140/4] = 7; RT[0x144/4] = 7; RT[0x148/4] = 7; RT[0x14c/4] = 7;
    RT[0x150/4] = 0xf;
    RT[0x154/4] = 0x14a0000; RT[0x158/4] = 0x1600000; RT[0x15c/4] = 0x1710000; RT[0x160/4] = 0x17a0000;
    RT[0x164/4] = 0x14a0000; RT[0x168/4] = 0x14a0000; RT[0x16c/4] = 0x14a0000; RT[0x170/4] = 0x14a0000;
    RT[0x174/4] = 0x1270000; RT[0x178/4] = 0x1300000; RT[0x17c/4] = 0x1390000; RT[0x180/4] = 0x1540000;
    RT[0x184/4] = 0x1680000; RT[0x188/4] = 0x1750000; RT[0x18c/4] = 0x17e0000; RT[0x190/4] = 0x14a0000;
    RT[0x194/4] = 0x14a0000; RT[0x198/4] = 0x14a0000; RT[0x19c/4] = 0x14a0000;
    RT[0x1a0/4] = 0x12a0000; RT[0x1a4/4] = 0x1330000; RT[0x1a8/4] = 0x1400000;
    lbl_801FF58C = 0xb;
    flags = *(s32 *)(0x801B0000 - 0x5ed4 + 0x2c);
    if (!(flags & 1)) { ROT_TBL(); lbl_801FF58C = lbl_801FF58C - 1; }
    if (!(flags & 2)) { ROT_TBL(); lbl_801FF58C = lbl_801FF58C - 1; }
    if (*(u32 *)(0x801B0000 - 0x5ed4 + 0x28) == 0) { ROT_TBL(); lbl_801FF58C -= 1; }
    return 0;
}

s32 fn_80067748();
int fn_80067C44(u8 *arg0, void *arg1) {
    extern u8 lbl_8018508C[];
    extern s32 lbl_801FF58C;
    u8 *tbl = (u8 *)&lbl_80178CE8;
    u8 *s = (u8 *)lbl_801AC6B0;
    u8 *g;
    s32 *p6, *p7, *p8, *p9, *p10;
    s32 idx;
    s32 k, i;
    u8 *o, *q;
    u32 pad[2];
    fn_80067748(arg0, arg1);
    g = (u8 *)lbl_801AA12C;
    p6 = (s32 *)(s + 0x154);
    p7 = (s32 *)(s + 0xFC);
    p8 = (s32 *)(s + 0x128);
    p9 = (s32 *)(s + 0x180);
    p10 = (s32 *)(s + 0x1AC);
    for (k = 0, i = 0; k < 11; k++) {
        idx = *(s32 *)(arg0 + 0x9C) + k;
        if (idx > 10) idx -= 11;
        if (idx == 7 && (*(u32 *)(g + 0x2C) & 2) == 0) continue;
        if (idx == 8 && (*(u32 *)(g + 0x2C) & 1) == 0) continue;
        if (idx == 9 && *(u32 *)(g + 0x28) == 0) continue;
        o = *(u8 **)(arg0 + idx * 4);
        *(s32 *)(o + 0x4C) = 0;
        *(s32 *)(o + 0x54) = *p6;
        *(s32 *)(o + 0x5C) = *p7 - 0x100;
        *(s32 *)(o + 0x60) = *(s32 *)(o + 0x5C);
        *(s32 *)(o + 0x64) = 0x14;
        *(s32 *)(o + 0x6C) = *p8;
        *(s32 *)(o + 0xDC) = *(s32 *)(lbl_8018508C + idx * 4);
        *(u32 *)(o + 4) &= ~0x10000;
        q = *(u8 **)(arg0 + 0x5C + idx * 4);
        *(s32 *)(q + 0x54) = *p9;
        if (i == 0) {
            *(u32 *)(q + 0x5C) = *(u32 *)(tbl + 0xE28 + idx * 4);
            *(s32 *)(q + 0x10) = *(s32 *)(q + 0x14) = *(s32 *)(arg0 + 0x8C);
            *(s32 *)(q + 0x18) = 0;
        } else if (i == 1 || i == lbl_801FF58C - 1) {
            u32 v = *(u32 *)(tbl + 0xE28 + idx * 4);
            u32 h = (((v >> 9) & 0x7F) << 8) | (((v >> 17) & 0x7F) << 16) | (((v >> 25) & 0x7F) << 24);
            *(u32 *)(q + 0x5C) = h + *p10;
            *(s32 *)(q + 0x10) = *(s32 *)(q + 0x14) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(q + 0x18) = 0;
        } else {
            u32 v = *(u32 *)(tbl + 0xE28 + idx * 4);
            u32 r = (((v >> 8) & 0xFF) / 3 << 8) | (((v >> 16) & 0xFF) / 3 << 16) | ((v >> 24) / 3 << 24);
            *(u32 *)(q + 0x5C) = r + *p10;
            *(s32 *)(q + 0x10) = *(s32 *)(q + 0x14) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(q + 0x18) = 0;
        }
        *(s32 *)(q + 0x6C) = *p8;
        p6++; p7++; p8++; p9++; p10++;
        *(u32 *)(q + 0x4) &= ~0x18000;
        i++;
    }
    *(s32 *)(arg0 + 0xA0) = 0xC;
    *(s32 *)(lbl_801A8D78 + 0x60) = 2;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80067E90(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xA0) = 0xC;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xE;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80067ED0(u8 *arg0, s32 arg1) {
    s32 pad[4];
    s32 *p6, *p7, *p8, *p9, *p10;
    u32 *f;
    s32 i, n, v;
    u8 *a, *b;
    u32 c;
    fn_80067748(lbl_801AC6B0, &lbl_80178CE8);
    p6 = (s32 *)((u8 *)lbl_801AC6B0 + 0x154);
    p7 = (s32 *)((u8 *)lbl_801AC6B0 + 0xFC);
    p8 = (s32 *)((u8 *)lbl_801AC6B0 + 0x128);
    p9 = (s32 *)((u8 *)lbl_801AC6B0 + 0x180);
    p10 = (s32 *)((u8 *)lbl_801AC6B0 + 0x1AC);
    f = (u32 *)lbl_801AA12C;
    n = 0;
    for (i = 0; i < 11; i++) {
        v = *(s32 *)(arg0 + 0x9C) + i;
        if (v > 10) v -= 11;
        if (v == 7 && !(f[0x2C / 4] & 2)) continue;
        if (v == 8 && !(f[0x2C / 4] & 1)) continue;
        if (v == 9 && f[0x28 / 4] == 0) continue;
        a = *(u8 **)(arg0 + v * 4);
        *(s32 *)(a + 0x4C) = 0;
        *(s32 *)(a + 0x54) = *p6;
        *(s32 *)(a + 0x5C) = *p7 - 0x100;
        *(s32 *)(a + 0x60) = *(s32 *)(a + 0x5C);
        *(s32 *)(a + 0x64) = 0x14;
        *(s32 *)(a + 0x6C) = *p8;
        *(s32 *)(a + 0xDC) = *(s32 *)(lbl_8018508C + v * 4);
        *(u32 *)(a + 4) &= 0xFFFEFFFF;
        b = *(u8 **)(arg0 + v * 4 + 0x5C);
        *(s32 *)(b + 0x54) = *p9;
        if (n == 0) {
            *(u32 *)(b + 0x5C) = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(s32 *)(b + 0x14) = *(s32 *)(arg0 + 0x8C);
            *(s32 *)(b + 0x10) = *(s32 *)(arg0 + 0x8C);
            *(s32 *)(b + 0x18) = 0;
        } else if (n == 1 || n == lbl_801FF58C - 1) {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x5C) = (((((c >> 16) & 0xFF) >> 1) << 16) | ((((c >> 8) & 0xFF) >> 1) << 8) | (((c >> 24) >> 1) << 24)) + *p10;
            *(s32 *)(b + 0x14) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x10) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x18) = 0;
        } else {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x5C) = ((((c >> 24) / 3) << 24) | ((((c >> 16) & 0xFF) / 3) << 16) | ((((c >> 8) & 0xFF) / 3) << 8)) + *p10;
            *(s32 *)(b + 0x14) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x10) = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x18) = 0;
        }
        p6++; p7++;
        *(s32 *)(b + 0x6C) = *p8;
        p8++; p9++; p10++;
        n++;
        *(u32 *)(b + 4) &= 0xFFFE7FFF;
    }
    *(s32 *)(arg0 + 0xA0) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xF;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_8006811C(u8 *arg0) {
    s32 pad[4];
    s32 *p6, *p7, *p8, *p9, *p10;
    u32 *f;
    u8 *a, *b;
    s32 i, n, v, t;
    u32 c;
    f = (u32 *)lbl_801AA12C;
    p6 = (s32 *)((u8 *)lbl_801AC6B0 + 0x154);
    p7 = (s32 *)((u8 *)lbl_801AC6B0 + 0xFC);
    p8 = (s32 *)((u8 *)lbl_801AC6B0 + 0x128);
    p9 = (s32 *)((u8 *)lbl_801AC6B0 + 0x180);
    p10 = (s32 *)((u8 *)lbl_801AC6B0 + 0x1AC);
    for (i = 0, n = 0; i < 11; i++) {
        v = *(s32 *)(arg0 + 0x9C) + i;
        if (v > 10) v -= 11;
        if (v == 7 && !(f[0x2C / 4] & 2)) continue;
        if (v == 8 && !(f[0x2C / 4] & 1)) continue;
        if (v == 9 && f[0x28 / 4] == 0) continue;
        a = *(u8 **)(arg0 + v * 4);
        *(s32 *)(a + 0x50) = 0;
        *(s32 *)(a + 0x58) = *p6;
        *(u32 *)(a + 0x60) = (*(u32 *)(a + 0x60) & 0xFFFFFF00) + *p7;
        *(s32 *)(a + 0x68) = 0x14;
        *(s32 *)(a + 0x70) = *p8;
        *(s32 *)(a + 0x3C) = 6;
        *(s32 *)(a + 0x28) = 6;
        *(s32 *)(a + 0x24) = 6;
        *(u32 *)(a + 8) |= 0x26;
        b = *(u8 **)(arg0 + v * 4 + 0x5C);
        *(s32 *)(b + 0x50) = *(s32 *)(b + 0x4C);
        *(s32 *)(b + 0x58) = *p9;
        if (n == 0) {
            *(u32 *)(b + 0x5C) = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            t = *(s32 *)(arg0 + 0x8C);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        } else if (n == 1 || n == lbl_801FF58C - 1) {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x60) = (((((c >> 16) & 0xFF) >> 1) << 16) | ((((c >> 8) & 0xFF) >> 1) << 8) | (((c >> 24) >> 1) << 24)) + *p10;
            t = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        } else {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x60) = ((((c >> 24) / 3) << 24) | ((((c >> 16) & 0xFF) / 3) << 16) | ((((c >> 8) & 0xFF) / 3) << 8)) + *p10;
            t = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        }
        p6++; p7++;
        *(s32 *)(b + 0x68) = *(s32 *)(b + 0x64);
        p8++; p9++; p10++;
        *(s32 *)(b + 0x70) = *(p8 - 1);
        n++;
        *(s32 *)(b + 0x3C) = 6;
        *(s32 *)(b + 0x28) = 6;
        *(s32 *)(b + 0x24) = 6;
        *(u32 *)(b + 4) &= 0xFFFF7FFF;
        *(u32 *)(b + 8) |= 0x26;
    }
    *(s32 *)(arg0 + 0xA4) = 6;
    *(s32 *)(lbl_801A8D78 + 0x60) = 3;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80068388(u8 *arg0) {
    u8 *s = (u8 *)lbl_801AC6B0;
    s32 *q = (s32 *)(arg0 + 0xAC);
    u8 *p;
    s32 v = 0x14;
    q[0x4C] = 0;
    q[0x4F] = 0;
    q[0x4D] = 1;
    p = *(u8 **)(arg0 + 0x2C);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x30);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x34);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x38);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x3C);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x40);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x44);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x48);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = v; *(s32 *)(p + 8) |= 4;
    fn_8005CD64(1);
    fn_8005CD64(2);
    fn_8005CD64(3);
    fn_8005CD64(4);
    fn_8005CD64(5);
    memcpy(s + 0x74, s, 0x2C);
    memcpy(s + 0xA0, s + 0x2C, 0x12);
    memcpy(s + 0xB2, s + 0x3E, 0x12);
    memcpy(s + 0xC4, s + 0x50, 0x12);
    memcpy(s + 0xD6, s + 0x62, 0x12);
    fn_80060C48(arg0, 1);
    fn_8005EAA8(arg0, 0, 0, 0, 0);
    q[0x50] = v;
    *(s32 *)(lbl_801A8D78 + 0x60) = 4;
    fn_800083E8(0x100000);
    return 0;
}

typedef struct Spr80068578 {
    u32 unk0;
    u32 flags4;
    u32 flags8;
    u8 unkC[4];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 unk1C[0xC];
    s32 unk28;
    u8 unk2C[0x20];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u32 unk5C;
    u32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70[0x6C];
    s32 unkDC;
} Spr80068578;
typedef struct Menu80068578 {
    Spr80068578 *unk0[23];
    Spr80068578 *unk5C[12];
    s32 unk8C;
    s32 unk90;
    s32 unk94[2];
    s32 unk9C;
    s32 unkA0;
} Menu80068578;
s32 fn_80068578(void *a0, s32 arg1) {
    u8 *arg0 = a0;
    u8 *tbl = (u8 *)&lbl_80178CE8;
    u8 *s = (u8 *)lbl_801AC6B0;
    Spr80068578 *a, *b;
    s32 i, n, v;
    u32 c;
    Spr80068578 *t;
    s32 pad[8];

    switch (arg1) {
    case 0:
        fn_80067748(a0, arg1);
        for (i = 0, n = 0; i < 11; i++) {
            v = *(s32 *)(arg0 + 0x9C) + i;
            if (v > 10) v -= 11;
            if (v == 7 && !(((u32 *)lbl_801AA12C)[0x2C / 4] & 2)) continue;
            if (v == 8 && !(((u32 *)lbl_801AA12C)[0x2C / 4] & 1)) continue;
            if (v == 9 && ((u32 *)lbl_801AA12C)[0x28 / 4] == 0) continue;
            a = ((Menu80068578 *)arg0)->unk0[v];
            a->unk4C = 0;
            a->unk54 = ((s32 *)(s + 0x154))[n];
            a->unk5C = -0x100;
            a->unk60 = (a->unk5C & 0xFFFFFF00) + ((s32 *)(s + 0xFC))[n];
            a->unk64 = 0x14;
            a->unk6C = ((s32 *)(s + 0x128))[n];
            a->unkDC = ((s32 *)lbl_8018508C)[v];
            a->unk28 = 0x14;
            a->flags8 |= 4;
            a->flags4 &= 0xFFFEFFFF;
            b = ((Menu80068578 *)arg0)->unk5C[v];
            b->unk54 = ((s32 *)(s + 0x180))[n];
            if (n == 0) {
                b->unk5C = ((u32 *)(tbl + 0xE28))[v];
                b->unk10 = b->unk14 = *(s32 *)(arg0 + 0x8C);
                b->unk18 = 0;
            } else if (n == 1 || n == lbl_801FF58C - 1) {
                c = ((u32 *)(tbl + 0xE28))[v];
                b->unk60 = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + ((s32 *)(s + 0x1AC))[n];
                b->unk10 = b->unk14 = *(s32 *)(arg0 + 0x90);
                b->unk18 = 0;
            } else {
                c = ((u32 *)(tbl + 0xE28))[v];
                b->unk60 = ((((((c >> 8) & 0xFF) / 3) << 8) | ((((c >> 16) & 0xFF) / 3) << 16) | (((c >> 24) / 3) << 24))) + ((s32 *)(s + 0x1AC))[n];
                b->unk10 = b->unk14 = *(s32 *)(arg0 + 0x90);
                b->unk18 = 0;
            }
            b->unk6C = ((s32 *)(s + 0x128))[n];
            b->unk28 = 0x14;
            n++;
            b->flags8 |= 4;
            b->flags4 &= 0xFFFE7FFF;
        }
        *(s32 *)(arg0 + 0xA0) = 0x14;
        *(s32 *)(lbl_801A8D78 + 0x60) = 5;
        fn_800083E8(0x100000);
        break;
    default:
        break;
    }
    t = ((Menu80068578 *)arg0)->unk0[11];
    t->unk60 = 0x960000FF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[12];
    t->unk60 = 0x960000FF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[13];
    t->unk60 = 0x960000FF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[14];
    t->unk60 = 0x960000FF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[15];
    t->unk60 = 0x4E4BFF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[16];
    t->unk60 = 0x4E4BFF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[17];
    t->unk60 = 0x4E4BFF; t->unk28 = 0x14; t->flags8 |= 4;
    t = ((Menu80068578 *)arg0)->unk0[18];
    t->unk60 = 0x4E4BFF; t->unk28 = 0x14; t->flags8 |= 4;
    return 0;
}

s32 fn_800688D4(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xA0) = 0xF0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 6;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80068914(void *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        fn_8005CD64(1);
        fn_800613F8(arg0, 1);
        fn_80060C48(arg0, 0);
        fn_8005EAA8(arg0, 0, 0, 0, 0);
        fn_8005EF58(arg0, 0, 5, 0);
        break;
    case 0:
        fn_8005D224(1);
        fn_800613F8(arg0, 0);
        fn_80060C48(arg0, 1);
        fn_8005EAA8(arg0, 0, 1, 0, 0);
        break;
    }
    *(s32 *)((u8 *)arg0 + 0xA0) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 7;
    fn_800083E8(0x100000);
    return 0;
}

extern void fn_80068DC8(s32);
s32 fn_80068A00(void *arg0, s32 arg1) {
    u8 *p = (u8 *)arg0 + 0xAC;
    u8 *q;
    switch (arg1) {
    case 1:
        fn_80060C48(arg0, 0);
        fn_80068DC8(0);
        q = *(u8 **)(p + 0x124);
        *(s32 *)(q + 0x60) = 0;
        *(s32 *)(q + 0x28) = 0x14;
        *(u32 *)(q + 8) |= 4;
        break;
    case 0:
        fn_80060C48(arg0, 1);
        q = *(u8 **)(p + 0x124);
        *(s32 *)(q + 0x60) = 0x80;
        *(s32 *)(q + 0x28) = 0x14;
        *(u32 *)(q + 8) |= 4;
        break;
    }
    *(s32 *)((u8 *)arg0 + 0xA0) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xC;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80068AD4(void *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        fn_8005CD64(3);
        fn_80061C10(arg0, 1);
        fn_80060C48(arg0, 0);
        fn_8005EAA8(arg0, 0, 0, 0, 0);
        fn_8005EF58(arg0, 0, 5, 0);
        fn_8008F00C();
        break;
    case 0:
        fn_8005D224(3);
        fn_80061C10(arg0, 0);
        fn_80060C48(arg0, 1);
        fn_8005EAA8(arg0, 0, 1, 0, 0);
        fn_8008F00C();
        fn_8008F5E8(0x203, 0xA, 0, 0);
        fn_8008F5E8(0x200, 0xA, 0, 0);
        break;
    }
    *(s32 *)((u8 *)arg0 + 0xA0) = 0x14;
    *(s32 *)((u8 *)&lbl_801A8D78 + 0x60) = 8;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80068BF0(void *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        fn_8005CD64(4);
        fn_80065BAC(arg0, 1);
        fn_80060C48(arg0, 0);
        fn_8005EAA8(arg0, 0, 0, 0, 0);
        fn_8005EF58(arg0, 0, 5, 0);
        break;
    case 0:
        fn_8005D224(4);
        fn_80065BAC(arg0, 0);
        fn_80060C48(arg0, 1);
        fn_8005EAA8(arg0, 0, 1, 0, 0);
        break;
    }
    *(s32 *)((u8 *)arg0 + 0xA0) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xD;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80068CDC(void *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        fn_8005CD64(5);
        fn_80066B70(arg0, 1);
        fn_80060C48(arg0, 0);
        fn_8005EAA8(arg0, 0, 0, 0, 0);
        fn_8005EF58(arg0, 0, 5, 0);
        break;
    case 0:
        fn_8005D224(5);
        fn_80066B70(arg0, 0);
        fn_80060C48(arg0, 1);
        fn_8005EAA8(arg0, 0, 1, 0, 0);
        break;
    }
    *(s32 *)((u8 *)arg0 + 0xA0) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 9;
    fn_800083E8(0x100000);
    return 0;
}

void fn_80068DC8(s32 arg0) {
    extern u8 lbl_801850B8[];
    u8 *p;
    *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
    fn_8005CD64(2);
    p = fn_8006C780((s32)lbl_801850B8, 5, 0);
    if (p != NULL) {
        *(s32 *)(*(u8 **)(p + 0x18) + 0x68) = arg0;
    }
}

s32 fn_80068E2C(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x108) = 0;
    *(s32 *)(arg0 + 0x10C) = 2;
    *(s32 *)(arg0 + 0x11C) = 2;
    *(s32 *)(arg0 + 0x118) = 2;
    *(s32 *)(arg0 + 0x114) = 2;
    *(s32 *)(arg0 + 0x110) = 2;
    *(s32 *)(arg0 + 0x12C) = 0;
    *(s32 *)(arg0 + 0x128) = 0;
    *(s32 *)(arg0 + 0x124) = 0;
    *(s32 *)(arg0 + 0x120) = 0;
    *(s32 *)(arg0 + 0x13C) = 0;
    *(s32 *)(arg0 + 0x138) = 0;
    *(s32 *)(arg0 + 0x134) = 0;
    *(s32 *)(arg0 + 0x130) = 0;
    fn_800693C0(arg0, arg1);
    return 0;
}

s32 fn_80068E90(u8 *arg0, void *arg1) {
    extern u8 lbl_801A8C74[];
    extern s32 lbl_80200B60;
    u32 masks[2];
    s32 pad[1];
    u32 *m = masks;
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *q = lbl_801A8C74;
    s32 i;
    masks[0] = lbl_80200B5C.a;
    masks[1] = lbl_80200B60;
    for (i = 0; i < 2; i++) {
        s32 *pl = (s32 *)(arg0 + i * 4);
#define F110 (pl[0x110 / 4])
        if (*(s32 *)(g + 0x10) != 0 && !(*(u16 *)(g + i * 0x170 + 0xA4) & 2) && *(s32 *)(*(u8 **)(g + i * 4 + 0x668) + 0x10) != 0x1E) {
            if (*(u32 *)(arg0 + 0x108) & m[i]) {
                *(s32 *)(pl[0xF8 / 4] + 0xE4) = 5;
                *(u32 *)(arg0 + 0x108) &= ~m[i];
            }
            continue;
        }
        if (*(s32 *)(q + i * 0x40 + 0x38) == -1) {
            if (*(u32 *)(arg0 + 0x108) & m[i]) {
                *(s32 *)(pl[0xF8 / 4] + 0xE4) = 5;
                *(u32 *)(arg0 + 0x108) &= ~m[i];
            }
            continue;
        }
        if (!(*(u32 *)(arg0 + 0x108) & m[i])) {
            *(s32 *)(pl[0xF8 / 4] + 0xE4) = 4;
            *(u32 *)(arg0 + 0x108) |= m[i];
        }
        if (pl[0x120 / 4] != 0) {
            pl[0x120 / 4] = pl[0x120 / 4] - 1;
            continue;
        }
        if (*(u32 *)(arg0 + 0x108) & 2) {
            fn_80069984(arg0, 0);
            *(u32 *)(arg0 + 0x108) &= ~2;
            return 0;
        }
        if (pl[0x130 / 4] == 0) {
            u32 in = *(u32 *)(q + i * 0x40 + 0x20);
            if (in & 0x10008) {
                do {
                    F110 = F110 - 1;
                    if (F110 < 2) {
                        F110 = 0xC;
                    }
                } while (F110 == 9);
                fn_80060B00(0, (SelMenuB *)arg0, arg1);
                fn_8005EF58(0, (s32)arg0, 2, i);
                fn_8005E2F4(0, (s32)arg0, 1, i);
            } else if (in & 0x20004) {
                do {
                    F110 = F110 + 1;
                    if (F110 > 0xC) {
                        F110 = 2;
                    }
                } while (F110 == 9);
                fn_80060B00(0, (SelMenuB *)arg0, arg1);
                fn_8005EF58(0, (s32)arg0, 2, i);
                fn_8005E2F4(0, (s32)arg0, 1, i);
            } else if (in & 0x40001) {
                if (fn_8005FA34(0, (s32)arg0, arg1, -1, i) != 0) {
                    fn_8005EF58(0, (s32)arg0, 3, i);
                    if (F110 != 0xA) {
                        fn_8005E2F4(0, (s32)arg0, 1, i);
                    }
                }
            } else if (in & 0x80002) {
                if (fn_8005FA34(0, (s32)arg0, arg1, 1, i) != 0) {
                    fn_8005EF58(0, (s32)arg0, 4, i);
                    if (F110 != 0xA) {
                        fn_8005E2F4(0, (s32)arg0, 1, i);
                    }
                }
            }
        } else {
            pl[0x130 / 4] = pl[0x130 / 4] - 1;
        }
        {
            u32 in2 = *(u32 *)(q + i * 0x40 + 0x28);
            if (in2 & 0x200) {
                u8 *p;
                s32 v;
                fn_8008F5E8(0x300, 5, 0x7F00, 0);
                F110 = 0xC;
                fn_80060B00(0, (SelMenuB *)arg0, arg1);
                fn_8005EF58(0, (s32)arg0, 2, i);
                fn_8005E2F4(0, (s32)arg0, 1, i);
                p = *(u8 **)(arg0 + i * 0x34 + 0x30);
                *(u32 *)(p + 4) &= 0xFFFF7FFF;
                v = *(s32 *)(arg0 + 0x104);
                *(s32 *)(p + 0x14) = v;
                *(s32 *)(p + 0x10) = v;
                *(s32 *)(p + 0x18) = 0;
                *(u32 *)(arg0 + 0x108) |= 2;
                *(s32 *)(arg0 + 0x120) = 0x18;
                *(s32 *)(arg0 + 0x124) = 0x18;
            } else if (in2 & 0x500) {
                switch (F110) {
                case 11: {
                    u8 *p;
                    s32 v;
                    fn_8008F5E8(0x300, 6, 0x7F00, 0);
                    fn_8005DF9C(2, i);
                    fn_8005D61C(0, (s32)arg0, 2, i);
                    p = *(u8 **)(arg0 + i * 0x34 + 0x2C);
                    *(u32 *)(p + 4) &= 0xFFFF7FFF;
                    v = *(s32 *)(arg0 + 0x100);
                    *(s32 *)(p + 0x14) = v;
                    *(s32 *)(p + 0x10) = v;
                    *(s32 *)(p + 0x18) = 0;
                    pl[0x120 / 4] = 6;
                    break;
                }
                case 12: {
                    u8 *p;
                    s32 v;
                    fn_8008F5E8(0x300, 6, 0x7F00, 0);
                    p = *(u8 **)(arg0 + i * 0x34 + 0x30);
                    *(u32 *)(p + 4) &= 0xFFFF7FFF;
                    v = *(s32 *)(arg0 + 0x104);
                    *(s32 *)(p + 0x14) = v;
                    *(s32 *)(p + 0x10) = v;
                    *(s32 *)(p + 0x18) = 0;
                    *(u32 *)(arg0 + 0x108) |= 2;
                    *(s32 *)(arg0 + 0x120) = 0x18;
                    *(s32 *)(arg0 + 0x124) = 0x18;
                    return 1;
                }
                }
            }
        }
    }
    return 1;
}

s32 fn_80069380(void) {
    return 0;
}

s32 fn_80069388(void) {
    *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
    fn_8005D224(2);
    return 0;
}

s32 fn_800693C0(u8 *arg0) {
    extern s32 lbl_80179B3C[];
    extern s32 lbl_801850C4[];
    extern u32 lbl_80200B64;
    extern u32 lbl_80200B68;
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801A8D78[];
    extern void fn_8005D61C(s32, u8 *, s32, s32);
    extern void fn_8005EAA8(s32, u8 *, s32, s32, s32);
    extern void fn_8005EF58(s32, u8 *, s32, s32);
    extern void fn_8005E2F4(s32, u8 *, s32, s32);
    Item60 *it;
    u8 *b = arg0;
    u8 *pl = arg0;
    s32 i, j, x;
    union { u32 mk[2]; double d; } u;
    u.mk[0] = lbl_80200B64;
    u.mk[1] = lbl_80200B68;
    it = ((Item60 **)arg0)[0];
    it->f64 = 0x16;
    it->f6C = 0x16;
    it->f4C = 0x200000;
    it->f50 = it->f4C;
    it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
    it->f58 = 0x200000;
    it->f5C = 0x40A0FFFF;
    it->f24 = 0x14;
    it->f8 |= 0x02000000;
    x = 0x12;
    for (i = 0; i < 2; i++) {
        for (j = 1; j < 13; j++) {
            it = ((Item60 **)b)[j];
            it->f64 = 0x10;
            it->f6C = 0x12;
            it->f4C = x << 16;
            it->f50 = it->f4C;
            it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f58 = (0x30 + j * 0x18) << 16;
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
            if (j == 1) {
                it->f5C = -1;
            } else if (j == *(s32 *)(pl + 0x110)) {
                it->f5C = 0xFF8020FF;
            } else {
                it->f5C = 0x808080FF;
            }
        }
        fn_8005D61C(0, arg0, 2, i);
        x = 0x152;
        b += 0x34;
        pl += 4;
    }
    x = 0x12;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            it = ((Item60 **)(arg0 + i * 0x1C))[0x68 / 4 + j];
            it->f64 = 0x12;
            it->f6C = 0x12;
            it->f4C = x << 16;
            it->f50 = it->f4C;
            it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f58 = (((j + 2) * 0x18) + 0x30) << 16;
            it->f5C = lbl_80179B3C[j];
            it->fDC = lbl_801850C4[j];
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
        }
        x = 0x152;
    }
    x = 0x2A;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            it = ((Item60 **)(arg0 + i * 0x1C))[0xA0 / 4 + j];
            it->f64 = 0xC;
            it->f6C = 0xC;
            it->f4C = x << 16;
            it->f50 = it->f4C;
            it->f54 = ((it->f6C * 4) + 0x1E0) << 16;
            it->f58 = (((j + 2) * 0x18) + 0x35) << 16;
            it->f5C = lbl_80179B3C[j];
            it->f24 = 0x14;
            it->f8 |= 0x02000000;
        }
        x = 0x16A;
    }
    fn_8005EAA8(0, arg0, 0, 0, 0);
    fn_8005EAA8(0, arg0, 0, 0, 1);
    fn_8005EF58(0, arg0, 5, 0);
    fn_8005EF58(0, arg0, 5, 1);
    fn_8005E2F4(0, arg0, 1, 0);
    fn_8005E2F4(0, arg0, 1, 1);
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) == 0) {
        for (i = 0; i < 2; i++) {
            it = ((Item60 **)arg0)[0xF8 / 4 + i];
            it->f4C = (0xA2 + i * 0x140) << 16;
            if (*(s32 *)(lbl_801A8C74 + i * 0x40 + 0x38) != -1) {
                *(u32 *)(arg0 + 0x108) |= u.mk[i];
                it->fE4 = 4;
                it->f5C = 0;
            } else {
                it->fE4 = 5;
                it->f5C = 0;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            it = ((Item60 **)arg0)[0xF8 / 4 + i];
            it->f4C = (0xA2 + i * 0x140) << 16;
            if ((*(u16 *)((u8 *)&lbl_801AAFF8 + i * 0x170 + 0xA4) & 2) || *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + i * 4 + 0x668) + 0x10) == 0x1E) {
                *(u32 *)(arg0 + 0x108) |= u.mk[i];
                it->fE4 = 4;
                it->f5C = 0;
            } else {
                it->fE4 = 5;
                it->f5C = 0;
            }
        }
    }
    *(s32 *)(arg0 + 0x12C) = 0x14;
    *(s32 *)(arg0 + 0x128) = 0x14;
    *(s32 *)(arg0 + 0x124) = 0x14;
    *(s32 *)(arg0 + 0x120) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    fn_800083E8(0x200000);
    return 0;
}

s32 fn_80069984(S69984Obj *o) {
    int i, j;
    S69984Obj *p;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 13; j++) {
            S69984Ent *e = o->a[i][j];
            S69984_SETUP(e);
        }
    }
    p = o;
    for (i = 0; i < 2; i++, p = (S69984Obj *)((u8 *)p + 0x1c)) {
        for (j = 0; j < 7; j++) { S69984Ent *e = p->b[j]; S69984_SETUP(e); }
    }
    p = o;
    for (i = 0; i < 2; i++, p = (S69984Obj *)((u8 *)p + 0x1c)) {
        for (j = 0; j < 7; j++) { S69984Ent *e = p->c[j]; S69984_SETUP(e); }
    }
    ((s32 *)o)[0x12c/4] = 20;
    ((s32 *)o)[0x128/4] = 20;
    ((s32 *)o)[0x124/4] = 20;
    ((s32 *)o)[0x120/4] = 20;
    *(s32 *)(lbl_801A8D78 + 0x60) = 1;
    fn_800083E8(0x200000);
    return 0;
}

s32 fn_80069DF4(u8 *arg0, s32 arg1) {
    Menu69DF4 *b = (Menu69DF4 *)(arg0 + 0xAC);
    Item60 *f;
    s32 i;
    switch (arg1) {
    case 1:
        for (i = 0; i < 23; i++) {
            f = b->items[i];
            f->f5C = 0;
            f->f4 |= 0x10000;
        }
        f = b->items[0];
        f->f64 = 0x16;
        f->f6C = 0x16;
        f->f4C = 0x200000;
        f->f54 = (-(f->f6C * 4)) << 16;
        f->f50 = f->f4C;
        f->f58 = 0x200000;
        f->f5C = 0x40A0FFFF;
        f->f24 = 0x14;
        f->f8 |= 0x2000000;
        f->f4 &= 0xFFFEFFFF;
        f = b->items[1];
        f->f64 = 0x12;
        f->f6C = 0x12;
        f->f4C = 0x200000;
        f->f54 = (-(f->f6C * 4)) << 16;
        f->f50 = f->f4C;
        f->f58 = 0x980000;
        f->f24 = 0x14;
        f->f8 |= 0x2000000;
        f->f4 &= 0xFFFEFFFF;
        if (b->sel134 == 1) {
            f->f5C = 0xFF8020FF;
        } else {
            f->f5C = 0x808080FF;
        }
        f = b->items[2];
        f->f64 = 0x12;
        f->f6C = 0x12;
        f->f4C = 0x200000;
        f->f54 = (-(f->f6C * 4)) << 16;
        f->f50 = f->f4C;
        f->f58 = 0x1000000;
        f->f24 = 0x14;
        f->f8 |= 0x2000000;
        f->f4 &= 0xFFFEFFFF;
        if (b->sel134 == 2) {
            f->f5C = 0xFF8020FF;
        } else {
            f->f5C = 0x808080FF;
        }
        fn_8005D61C(arg0, 0, 8, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        break;
    case 0:
        f = b->items[0];
        f->f50 = f->f4C;
        f->f58 = (-(f->f6C * 4)) << 16;
        f->f24 = 0x14;
        f->f8 |= 0x2000000;
        f = b->items[1];
        f->f50 = f->f4C;
        f->f58 = (-(f->f6C * 4)) << 16;
        f->f24 = 0x14;
        f->f8 |= 0x2000000;
        f = b->items[2];
        f->f50 = f->f4C;
        f->f58 = (-(f->f6C * 4)) << 16;
        f->f24 = 0x14;
        f->f8 |= 0x2000000;
        break;
    }
    *(s32 *)(arg0 + 0xA0) = 0x14;
    return 0;
}

s32 fn_8006A1F8(void *arg0) {
    u8 *p = (u8 *)arg0 + 0xAC;
    s32 i;
    s32 pad[2];
    *(s32 *)((u8 *)arg0 + 0x1DC) = 0;
    *(s32 *)((u8 *)arg0 + 0x1E8) = 8;
    *(s32 *)((u8 *)arg0 + 0x1E0) = 1;
    fn_8005CD64(8);
    fn_80069DF4(arg0, 1);
    fn_8005EAA8(arg0, 0, 0, 0, 0);
    fn_8005EF58(arg0, 0, 5, 0);
    for (i = 0; i < 4; i++) {
        u8 *q = *(u8 **)((u8 *)arg0 + 0x2C + i * 4);
        *(s32 *)(q + 0x60) = 0x3500A0FF;
        *(s32 *)(q + 0x28) = 0x14;
        *(u32 *)(q + 8) |= 4;
    }
    for (i = 4; i < 8; i++) {
        u8 *q = *(u8 **)((u8 *)arg0 + 0x2C + i * 4);
        *(s32 *)(q + 0x60) = 0x5944FF;
        *(s32 *)(q + 0x28) = 0x14;
        *(u32 *)(q + 8) |= 4;
    }
    *(s32 *)(p + 0x140) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 10;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_8006A378(u8 *arg0, void *arg1) {
    extern s32 lbl_801AC7AC[];
    extern s32 lbl_801AC85C[];
    s32 *p4;
    s32 *p5;
    u32 *f;
    u8 *a, *b;
    s32 i, n, v, t;
    u32 c;
    fn_80067748(arg0, arg1);
    p4 = lbl_801AC7AC;
    p5 = lbl_801AC85C;
    f = (u32 *)lbl_801AA12C;
    for (i = 0, n = 0; i < 11; i++) {
        v = *(s32 *)(arg0 + 0x9C) + i;
        if (v > 10) v -= 11;
        if (v == 7 && !(f[0x2C / 4] & 2)) continue;
        if (v == 8 && !(f[0x2C / 4] & 1)) continue;
        if (v == 9 && f[0x28 / 4] == 0) continue;
        a = *(u8 **)(arg0 + v * 4);
        *(u32 *)(a + 0x60) = (*(u32 *)(a + 0x60) & 0xFFFFFF00) + *p4;
        *(s32 *)(a + 0x28) = 0x14;
        *(u32 *)(a + 8) |= 4;
        *(u32 *)(a + 4) &= 0xFFFEFFFF;
        b = *(u8 **)(arg0 + v * 4 + 0x5C);
        if (n == 0) {
            *(u32 *)(b + 0x5C) = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            t = *(s32 *)(arg0 + 0x8C);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        } else if (n == 1 || n == lbl_801FF58C - 1) {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x60) = (((((c >> 16) & 0xFF) >> 1) << 16) | ((((c >> 8) & 0xFF) >> 1) << 8) | (((c >> 24) >> 1) << 24)) + *p5;
            t = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        } else {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x60) = ((((c >> 24) / 3) << 24) | ((((c >> 16) & 0xFF) / 3) << 16) | ((((c >> 8) & 0xFF) / 3) << 8)) + *p5;
            t = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        }
        *(s32 *)(b + 0x28) = 0x14;
        p4++; p5++;
        n++;
        *(u32 *)(b + 8) |= 4;
        *(u32 *)(b + 4) &= 0xFFFE7FFF;
    }
    fn_80069DF4(arg0, 0);
    {
        u8 *p;
        p = *(u8 **)(arg0 + 0x2C);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x30);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x34);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x38);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x3C);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x40);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x44);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x48);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    }
    *(s32 *)(arg0 + 0xA0) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xB;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_8006A684(u32 id) {
    switch (id) {
    case 0: return 1;
    case 1: return 1;
    case 2: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x2;
    case 3: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x4;
    case 4: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x8;
    case 5: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x10;
    case 6: return 0;
    case 7: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x40;
    case 8: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x80;
    case 9: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x100;
    case 10: return 0;
    case 11: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x400;
    case 12: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x1000;
    case 13: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x800;
    case 14: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x2000;
    case 15: return 0;
    case 16: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x4000;
    case 17: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x10000;
    case 18: return *(u32 *)((u8 *)lbl_801AA12C + 0x20) & 0x20000;
    case 19: return 1;
    default: return 0;
    }
}

s32 fn_8006A7F4(u8 *arg0, void *arg1) {
    extern s32 lbl_801FF590;
    extern s16 lbl_801FF588;
    extern s16 lbl_801798D0[];
    extern s32 fn_800E8B4C(void);
    u8 *p = arg0 + 0xac;
    u8 *q;
    s32 v;
    s32 pad[2];
    if (*(s32 *)(arg0 + 0x1ec) != 0) {
        *(s32 *)(p + 0x140) -= 1;
        return 1;
    }
    if (lbl_801FF590 != 0) {
        lbl_801FF590 -= 1;
    }
    if (fn_800E8B4C() & 0x200) {
        fn_800083E8(0x80000000);
        fn_8008F5E8(0x203, 0xA, 0, 0);
        fn_8008F5E8(0x200, 0xA, 0, 0);
        *(u32 *)(p + 0x130) &= ~0x10;
        lbl_801FF590 = 0x14;
        return 1;
    }
    switch (fn_800E8ADC()) {
    case 2:
        return 1;
    case 1:
    case -1:
    default:
        return 1;
    case 0:
        if (*(u32 *)(p + 0x130) & 2) {
            *(s32 *)(p + 0x13c) = 0;
            *(s32 *)(p + 0x134) = 8;
            fn_8006A378(arg0, 0);
            *(u32 *)(p + 0x130) &= ~2;
            return 0;
        }
        if (!(*(u32 *)(p + 0x130) & 0x10)) {
            if (*(s32 *)(p + 0x144) == 0) {
                if (lbl_801A8C34[8] & 0x10008) {
                    *(s32 *)(p + 0x134) -= 1;
                    if (*(s32 *)(p + 0x134) < 1) {
                        *(s32 *)(p + 0x134) = 2;
                    }
                    fn_80060B00((SelMenuA *)arg0, 0, arg1);
                    fn_8005EF58(arg0, 0, 2, 0);
                    fn_8005E2F4(arg0, 0, 1, 0);
                } else if (lbl_801A8C34[8] & 0x20004) {
                    *(s32 *)(p + 0x134) += 1;
                    if (*(s32 *)(p + 0x134) > 2) {
                        *(s32 *)(p + 0x134) = 1;
                    }
                    fn_80060B00((SelMenuA *)arg0, 0, arg1);
                    fn_8005EF58(arg0, 0, 2, 0);
                    fn_8005E2F4(arg0, 0, 1, 0);
                } else if (lbl_801A8C34[8] & 0x40001) {
                    if (fn_8005FA34(arg0, 0, arg1, -1, 0) != 0) {
                        fn_8005EF58(arg0, 0, 3, 0);
                    }
                } else if (lbl_801A8C34[8] & 0x80002) {
                    if (fn_8005FA34(arg0, 0, arg1, 1, 0) != 0) {
                        fn_8005EF58(arg0, 0, 4, 0);
                    }
                }
            } else {
                *(s32 *)(p + 0x144) -= 1;
            }
            if (lbl_801A8C34[10] & 0x200) {
                fn_8008F5E8(0x300, 5, 0x7F00, 0);
                *(s32 *)(p + 0x134) = 2;
                fn_80060B00((SelMenuA *)arg0, 0, arg1);
                fn_8005EF58(arg0, 0, 2, 0);
                fn_8005E2F4(arg0, 0, 1, 0);
                q = *(u8 **)(p + 0x30);
                *(u32 *)(q + 4) &= 0xFFFF7FFF;
                v = *(s32 *)(p + 0x12c);
                *(s32 *)(q + 0x14) = v;
                *(s32 *)(q + 0x10) = v;
                *(s32 *)(q + 0x18) = 0;
                *(u32 *)(p + 0x130) |= 2;
                *(s32 *)(p + 0x140) = 0x18;
            } else if (lbl_801A8C34[10] & 0x100) {
                switch (*(s32 *)(p + 0x134)) {
                case 2:
                    fn_8008F5E8(0x300, 6, 0x7F00, 0);
                    q = *(u8 **)(p + 0x30);
                    *(u32 *)(q + 4) &= 0xFFFF7FFF;
                    v = *(s32 *)(p + 0x12c);
                    *(s32 *)(q + 0x14) = v;
                    *(s32 *)(q + 0x10) = v;
                    *(s32 *)(q + 0x18) = 0;
                    *(u32 *)(p + 0x130) |= 2;
                    *(s32 *)(p + 0x140) = 0x18;
                    break;
                }
            } else if (lbl_801A8C34[10] & 0x400) {
                switch (*(s32 *)(p + 0x134)) {
                case 1:
                    if (lbl_801FF590 == 0 && fn_800E8C14(lbl_801798D0[lbl_801FF588], 3) != 0) {
                        fn_8008F00C();
                        fn_8008F5E8(0x300, 6, 0x7F00, 0);
                        fn_800083E8(0x40000000);
                        *(u32 *)(p + 0x130) |= 0x10;
                    }
                    break;
                }
            }
        }
        return 1;
    }
}

s32 fn_8006AC4C(u8 *arg0, s32 arg1) {
    extern s32 fn_8006B6AC(u8 *, s32);
    extern s16 lbl_801AC798[];
    u8 *p = arg0 + 0xac;
    u32 *g;
    u8 *e;
    s32 i;
    s32 n;
    switch (arg1) {
    case 1:
        i = 0;
        while (i < 0x17) {
            e = *(u8 **)(p + 0x28 + i * 4);
            *(s32 *)(e + 0x5c) = 0;
            *(u32 *)(e + 4) |= 0x10000;
            i++;
        }
        e = *(u8 **)(p + 0x28);
        *(s32 *)(e + 0x64) = 0x16;
        *(s32 *)(e + 0x6c) = 0x16;
        *(s32 *)(e + 0x4c) = 0x200000;
        *(s32 *)(e + 0x54) = -(*(s32 *)(e + 0x6c) << 2) << 16;
        *(s32 *)(e + 0x50) = *(s32 *)(e + 0x4c);
        *(s32 *)(e + 0x58) = 0x200000;
        *(s32 *)(e + 0x5c) = 0x40A0FFFF;
        *(s32 *)(e + 0x24) = 0x14;
        *(u32 *)(e + 8) |= 0x2000000;
        *(u32 *)(e + 4) &= 0xFFFEFFFF;
        g = (u32 *)lbl_801AA12C;
        n = 1;
        for (i = 1; i < 10; i++) {
            if (i == 2 && !(g[10] & 7)) continue;
            if (i == 3 && !(g[10] & 0x38)) continue;
            if (i == 4 && !(g[10] & 0xC0)) continue;
            if (i == 5 && !(g[10] & 0x100)) continue;
            if (i == 6 && !(g[10] & 0x200)) continue;
            if (i == 8 && !(g[10] & 0x3800)) continue;
            if (i == 7 && !(g[10] & 0x400)) continue;
            e = *(u8 **)(p + 0x28 + i * 4);
            *(s32 *)(e + 0x64) = 0x12;
            *(s32 *)(e + 0x6c) = 0x12;
            *(s32 *)(e + 0x4c) = 0x200000;
            *(s32 *)(e + 0x54) = -(*(s32 *)(e + 0x6c) << 2) << 16;
            *(s32 *)(e + 0x50) = *(s32 *)(e + 0x4c);
            *(s32 *)(e + 0x58) = ((0x138 / lbl_801AC798[0]) * n + 0x30) << 16;
            *(s32 *)(e + 0x24) = 0x14;
            *(u32 *)(e + 8) |= 0x2000000;
            *(u32 *)(e + 4) &= 0xFFFEFFFF;
            if (i == *(s32 *)(p + 0x134)) {
                *(u32 *)(e + 0x5c) = 0xFF8020FF;
            } else {
                *(u32 *)(e + 0x5c) = 0x808080FF;
            }
            n++;
        }
        fn_8005D61C(arg0, 0, 9, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        fn_8006B6AC(arg0, lbl_801AC798[1]);
        break;
    case 0:
        fn_8005D224(9);
        for (i = 0; i < 10; i++) {
            e = *(u8 **)(p + 0x28 + i * 4);
            *(s32 *)(e + 0x50) = *(s32 *)(e + 0x4c);
            *(s32 *)(e + 0x58) = -(*(s32 *)(e + 0x6c) << 2) << 16;
            *(s32 *)(e + 0x24) = 0x14;
            *(u32 *)(e + 8) |= 0x2000000;
        }
        break;
    }
    *(s32 *)(arg0 + 0xa0) = 0x14;
    return 0;
}

extern s32 fn_8006AC4C(u8 *, s32);
s32 fn_8006B220(void *arg0) {
    u8 *p = (u8 *)arg0 + 0xAC;
    s32 i;
    s32 pad[2];
    *(s32 *)((u8 *)arg0 + 0x1DC) = 0;
    *(s32 *)((u8 *)arg0 + 0x1E8) = 9;
    *(s32 *)((u8 *)arg0 + 0x1E0) = 1;
    fn_8005CD64(9);
    fn_8006AC4C(arg0, 1);
    fn_8005EAA8(arg0, 0, 0, 0, 0);
    fn_8005EF58(arg0, 0, 5, 0);
    for (i = 0; i < 4; i++) {
        u8 *q = *(u8 **)((u8 *)arg0 + 0x2C + i * 4);
        *(s32 *)(q + 0x60) = 0x3500A0FF;
        *(s32 *)(q + 0x28) = 0x14;
        *(u32 *)(q + 8) |= 4;
    }
    for (i = 4; i < 8; i++) {
        u8 *q = *(u8 **)((u8 *)arg0 + 0x2C + i * 4);
        *(s32 *)(q + 0x60) = 0x5944FF;
        *(s32 *)(q + 0x28) = 0x14;
        *(u32 *)(q + 8) |= 4;
    }
    *(s32 *)(p + 0x140) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0x10;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_8006B3A0(u8 *arg0, void *arg1) {
    extern s32 lbl_801AC7AC[];
    extern s32 lbl_801AC85C[];
    s32 *p4;
    s32 *p5;
    u32 *f;
    u8 *a, *b;
    s32 i, n, v, t;
    u32 c;
    s32 pad[8];
    fn_80067748(arg0, arg1);
    p4 = lbl_801AC7AC;
    p5 = lbl_801AC85C;
    f = (u32 *)lbl_801AA12C;
    for (i = 0, n = 0; i < 11; i++) {
        v = *(s32 *)(arg0 + 0x9C) + i;
        if (v > 10) v -= 11;
        if (v == 7 && !(f[0x2C / 4] & 2)) continue;
        if (v == 8 && !(f[0x2C / 4] & 1)) continue;
        if (v == 9 && f[0x28 / 4] == 0) continue;
        a = *(u8 **)(arg0 + v * 4);
        *(u32 *)(a + 0x60) = (*(u32 *)(a + 0x60) & 0xFFFFFF00) + *p4;
        *(s32 *)(a + 0x28) = 0x14;
        *(u32 *)(a + 8) |= 4;
        *(u32 *)(a + 4) &= 0xFFFEFFFF;
        b = *(u8 **)(arg0 + v * 4 + 0x5C);
        if (n == 0) {
            *(u32 *)(b + 0x5C) = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            t = *(s32 *)(arg0 + 0x8C);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        } else if (n == 1 || n == lbl_801FF58C - 1) {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x60) = (((((c >> 8) & 0xFF) >> 1) << 8) | ((((c >> 16) & 0xFF) >> 1) << 16) | (((c >> 24) >> 1) << 24)) + *p5;
            t = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        } else {
            c = *(u32 *)((u8 *)&lbl_80178CE8 + v * 4 + 0xE28);
            *(u32 *)(b + 0x60) = ((((c >> 24) / 3) << 24) | ((((c >> 16) & 0xFF) / 3) << 16) | ((((c >> 8) & 0xFF) / 3) << 8)) + *p5;
            t = *(s32 *)(arg0 + 0x90);
            *(s32 *)(b + 0x14) = t;
            *(s32 *)(b + 0x10) = t;
            *(s32 *)(b + 0x18) = 0;
        }
        *(s32 *)(b + 0x28) = 0x14;
        p4++; p5++;
        n++;
        *(u32 *)(b + 8) |= 4;
        *(u32 *)(b + 4) &= 0xFFFE7FFF;
    }
    fn_8006AC4C(arg0, 0);
    {
        u8 *p;
        p = *(u8 **)(arg0 + 0x2C);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x30);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x34);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x38);
        *(s32 *)(p + 0x60) = 0x960000FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x3C);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x40);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x44);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
        p = *(u8 **)(arg0 + 0x48);
        *(s32 *)(p + 0x60) = 0x4E4BFF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    }
    *(s32 *)(arg0 + 0xA0) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0x11;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_8006B6AC(u8 *arg0, s32 arg1) {
    u8 *base = arg0 + 0xAC;
    u8 *pp;
    u32 *e;
    s32 i;
    switch (arg1) {
    case 1:
        pp = base + 8;
        for (i = 2; i < 9; i++) {
            e = *(u32 **)(pp + 0x28);
            e[0x5C / 4] = 0x808080FF;
            if (i == *(s32 *)(base + 0x134)) {
                e[0x5C / 4] = 0xFF8020FF;
            }
            if (i == 2 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 7)) e[0x5C / 4] = 0;
            if (i == 3 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x38)) e[0x5C / 4] = 0;
            if (i == 4 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0xC0)) e[0x5C / 4] = 0;
            if (i == 5 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x100)) e[0x5C / 4] = 0;
            if (i == 6 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x200)) e[0x5C / 4] = 0;
            if (i == 8 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x3800)) e[0x5C / 4] = 0;
            if (i == 7 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x400)) e[0x5C / 4] = 0;
            pp += 4;
        }
        break;
    case 0:
        pp = base + 8;
        for (i = 2; i < 9; i++) {
            e = *(u32 **)(pp + 0x28);
            e[0x5C / 4] = 0x202020FF;
            if (i == 2 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 7)) e[0x5C / 4] = 0;
            if (i == 3 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x38)) e[0x5C / 4] = 0;
            if (i == 4 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0xC0)) e[0x5C / 4] = 0;
            if (i == 5 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x100)) e[0x5C / 4] = 0;
            if (i == 6 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x200)) e[0x5C / 4] = 0;
            if (i == 8 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x3800)) e[0x5C / 4] = 0;
            if (i == 7 && !(((u32 *)lbl_801AA12C)[0x28 / 4] & 0x400)) e[0x5C / 4] = 0;
            pp += 4;
        }
        break;
    }
    return 0;
}

s32 fn_8006B8DC(u8 *arg0, void *arg1) {
    u8 *p = arg0 + 0xac;
    s16 *b = lbl_801AC6B0;
    u8 *q;
    s32 v;
    s32 pad[2];
    if (*(s32 *)(arg0 + 0x1ec) != 0) {
        *(s32 *)(p + 0x140) -= 1;
        return 1;
    }
    if (*(u32 *)(p + 0x130) & 2) {
        *(s32 *)(p + 0x13c) = 0;
        *(s32 *)(p + 0x134) = 9;
        fn_8006B3A0(arg0, 0);
        *(u32 *)(p + 0x130) &= ~2;
        return 0;
    }
    if (*(s32 *)(p + 0x144) == 0) {
        if (lbl_801A8C34[8] & 0x10008) {
            s32 s;
            u8 *g = (u8 *)lbl_801AA12C;
            do {
                *(s32 *)(p + 0x134) -= 1;
                if (*(s32 *)(p + 0x134) < 1) {
                    *(s32 *)(p + 0x134) = 9;
                }
                s = *(s32 *)(p + 0x134);
            } while ((s != 1 && s != 9 && b[0xEA / 2] == 0)
                  || (s == 2 && !(*(u32 *)(g + 0x28) & 7))
                  || (s == 3 && !(*(u32 *)(g + 0x28) & 0x38))
                  || (s == 4 && !(*(u32 *)(g + 0x28) & 0xC0))
                  || (s == 5 && !(*(u32 *)(g + 0x28) & 0x100))
                  || (s == 6 && !(*(u32 *)(g + 0x28) & 0x200))
                  || (s == 7 && !(*(u32 *)(g + 0x28) & 0x400))
                  || (s == 8 && !(*(u32 *)(g + 0x28) & 0x3800)));
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
            fn_8006B6AC(arg0, b[0xEA / 2]);
        } else if (lbl_801A8C34[8] & 0x20004) {
            s32 s;
            u8 *g = (u8 *)lbl_801AA12C;
            do {
                *(s32 *)(p + 0x134) += 1;
                if (*(s32 *)(p + 0x134) > 9) {
                    *(s32 *)(p + 0x134) = 1;
                }
                s = *(s32 *)(p + 0x134);
            } while ((s != 1 && s != 9 && b[0xEA / 2] == 0)
                  || (s == 2 && !(*(u32 *)(g + 0x28) & 7))
                  || (s == 3 && !(*(u32 *)(g + 0x28) & 0x38))
                  || (s == 4 && !(*(u32 *)(g + 0x28) & 0xC0))
                  || (s == 5 && !(*(u32 *)(g + 0x28) & 0x100))
                  || (s == 6 && !(*(u32 *)(g + 0x28) & 0x200))
                  || (s == 7 && !(*(u32 *)(g + 0x28) & 0x400))
                  || (s == 8 && !(*(u32 *)(g + 0x28) & 0x3800)));
            fn_80060B00((SelMenuA *)arg0, 0, arg1);
            fn_8005EF58(arg0, 0, 2, 0);
            fn_8005E2F4(arg0, 0, 1, 0);
            fn_8006B6AC(arg0, b[0xEA / 2]);
        } else if (lbl_801A8C34[8] & 0x40001) {
            if (fn_8005FA34(arg0, 0, arg1, -1, 0) != 0) {
                fn_8005EF58(arg0, 0, 3, 0);
            }
        } else if (lbl_801A8C34[8] & 0x80002) {
            if (fn_8005FA34(arg0, 0, arg1, 1, 0) != 0) {
                fn_8005EF58(arg0, 0, 4, 0);
            }
        }
    } else {
        *(s32 *)(p + 0x144) -= 1;
    }
    if (lbl_801A8C34[10] & 0x200) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        *(s32 *)(p + 0x134) = 9;
        fn_80060B00((SelMenuA *)arg0, 0, arg1);
        fn_8005EF58(arg0, 0, 2, 0);
        fn_8005E2F4(arg0, 0, 1, 0);
        fn_8006B6AC(arg0, b[0xEA / 2]);
        q = *(u8 **)(p + 0x4c);
        *(u32 *)(q + 4) &= 0xFFFF7FFF;
        v = *(s32 *)(p + 0x12c);
        *(s32 *)(q + 0x14) = v;
        *(s32 *)(q + 0x10) = v;
        *(s32 *)(q + 0x18) = 0;
        *(u32 *)(p + 0x130) |= 2;
        *(s32 *)(p + 0x140) = 0x18;
    } else if (lbl_801A8C34[10] & 0x100) {
        if (*(s32 *)(p + 0x134) == 9) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            q = *(u8 **)(p + 0x4c);
            *(u32 *)(q + 4) &= 0xFFFF7FFF;
            v = *(s32 *)(p + 0x12c);
            *(s32 *)(q + 0x14) = v;
            *(s32 *)(q + 0x10) = v;
            *(s32 *)(q + 0x18) = 0;
            *(u32 *)(p + 0x130) |= 2;
            *(s32 *)(p + 0x140) = 0x18;
        }
    }
    return 1;
}

void fn_8006BDA8(s32 arg0) {
    extern u8 lbl_80185130[];
    u8 *b = lbl_80185130;
    s32 t;
    void *p;
    fn_8000CAD4(0x2000);
    t = fn_8000E06C(b, 0);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0x14), 0x800), 0x6E);
    fn_8000E338(t);
    fn_8000CAD4(0);
    p = fn_8006C780((s32)(b + 0x24), 5, 0);
    if (p != 0) {
        *(s32 *)(*(u8 **)((u8 *)p + 0x18) + 0x68) = arg0;
    }
}

s32 fn_8006BE44(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    return 0;
}

s32 fn_8006BEBC(void *arg0, s32 arg1);
s32 fn_8006BE60(void *a) {
    extern s32 lbl_801FF598;
    if (!(*(u32 *)&lbl_801AAFF8 & 0x81)) {
        fn_8006BEBC(a, lbl_801FF598);
        lbl_801FF598 += 1;
        return 0;
    }
    return 1;
}

s32 fn_8006BEAC(void) {
    return 0;
}

s32 fn_8006BEB4(void) {
    return 0;
}

s32 fn_8006BEBC(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x88) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    fn_800083E8(0x10000);
    return 0;
}
