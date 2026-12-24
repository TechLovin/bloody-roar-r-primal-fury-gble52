/* 0x80051E30-0x8005A7A4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

#define G51F ((s32 *)&lbl_801AAFF8)

#define D51F ((s32 *)lbl_801A8D78)

typedef struct { u8 pad[0x18]; s32 *list; } Fn52580Obj;
typedef struct A23CSlot { u8 pad0[0xE9]; u8 unkE9; } A23CSlot;
typedef struct A23CSel { u8 pad0[0x18]; s32 *list; u8 pad1C[4]; s32 count; u8 pad24[0x54]; s32 n0; s32 n1; u8 pad80[8]; s32 a0[9]; s32 a1[1]; } A23CSel;

static inline s32 A23C_has0(A23CSel *s, s32 i) {
    s32 j;
    for (j = 0; j < s->n0; j++) {
        if (s->a0[j] == i) {
            return 1;
        }
    }
    return 0;
}

static inline s32 A23C_has1(A23CSel *s, s32 i) {
    s32 j;
    for (j = 0; j < s->n1; j++) {
        if (s->a1[j] == i) {
            return 1;
        }
    }
    return 0;
}

typedef struct A23CObj { u8 pad0[0xC4]; A23CSlot *s0[5]; A23CSlot *s1[1]; u8 pad_DC[0x6C]; u32 flags; } A23CObj;
typedef struct F5470Obj { u8 pad0[0x10]; s32 unk10; u8 pad14[4]; u32 *unk18; u8 pad1C[4]; s32 unk20; u8 pad24[0x10]; s32 unk34; s32 flags[4]; s32 unk48[4]; s32 unk58[4]; s32 unk68[4]; } F5470Obj;
typedef struct F5470Par { u8 pad0[0x148]; u32 unk148; u8 pad14C[8]; s32 unk154; s32 unk158; u8 pad15C[8]; s32 unk164; s32 unk168; s32 unk16C; s32 unk170; } F5470Par;
typedef struct Fn50F90Ent { u8 pad0[0x20]; u32 unk20; u32 unk24; u32 unk28; u8 pad2C[0x14]; } Fn50F90Ent;
typedef struct Sub5A0A0 { char p0[8]; unsigned unk8; char p1[0x18]; int unk24; int unk28; char p2[0x20]; int unk4C; int unk50; int unk54; int unk58; int unk5C; int unk60; char p3[0x78]; int unkDC; char p4[8]; unsigned char unkE8, unkE9, unkEA; } Sub5A0A0;
typedef struct B5A0A0 { char pad0[0xF0]; Sub5A0A0 *unkF0[2]; char pad1[0x140 - 0xF8]; Sub5A0A0 *unk140; char pad2[4]; unsigned unk148; char pad3[0x164 - 0x14C]; int unk164; } B5A0A0;
typedef struct A5A0A0 { char pad[0x24]; int unk24; } A5A0A0;

struct G801A8D78 { char pad[0x60]; int unk60; };
extern s32 lbl_80180CA8[];
extern u8 lbl_80178CB4[];
extern s32 lbl_80200B10, lbl_80200B14, lbl_80200B18, lbl_80200B1C;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
void fn_800A5ED8(s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
typedef struct A53DAC { u8 pad0[0x18]; s32 *tbl; u8 pad1C[0x1C]; s32 f38[8]; s32 f58[4]; s32 f68[4]; s32 f78[4]; s32 f88[4][9]; s32 f118[4][9]; } A53DAC;
typedef struct P53DAC { s32 f0; u32 f4; } P53DAC;
typedef struct B53DAC { u8 pad0[0x138]; P53DAC *f138; P53DAC *f13C; u8 pad140[8]; u32 f148; u8 pad14C[8]; s32 f154; s32 f158; } B53DAC;
extern s32 lbl_80178B48[];
typedef struct E54 { u8 pad0[0x38]; u32 f38; u8 pad3C[0xc]; s32 f48; } E54;
extern u8 lbl_8020000A;
extern char lbl_80180AFC[];
extern void fn_800135B4(void *, u32);
extern s32 fn_8001345C(void *, s32, s32);
extern s32 HSD_LObjLoadDesc(void *);
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int fn_80007870();
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 fn_800083E8(s32 arg0);
void fn_800085D0();
extern void fn_800077F8(void *, s32);
s32 fn_8000CAD4(s32 arg0);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8000EC4C(u32 arg0, u32 arg1);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
void fn_800132CC(u8 *arg0);
s32 fn_8001345C(void *arg0, s32 arg1, s32 arg2);
s32 fn_8001356C(void);
void fn_800135B4(void *arg0, u32 arg1);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
void fn_8002354C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
void fn_80051E30(s32);
s32 fn_800249A8(s32 unused);
extern u8 lbl_801A8C74[];
extern s32 fn_800083E8(s32);
extern void *memset(void *, int, u32);
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 HSD_Rand();
void fn_80040014(void *arg, s32 arg1);
extern u32 HSD_Rand();
s32 HSD_CObjAlloc();
void HSD_CObjSetFlags(s32, s32);
void HSD_CObjSetProjectionType(s32, s32);
void HSD_CObjGetViewportf(s32, void *);
void HSD_CObjGetScissor(s32, void *);
void HSD_CObjSetViewportfx4(s32, f32, f32, f32, f32);
void HSD_CObjSetScissorx4(s32, s32, s32, s32, s32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
void HSD_CObjSetRoll(s32, f32);
void HSD_CObjSetNear(s32, f32);
void HSD_CObjSetFar(s32, f32);
void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
void HSD_CObjSetPerspective(s32, f32, f32);
void fn_80051E30(s32 arg0) {
    extern char lbl_80180428[];
    char *b = lbl_80180428;
    s32 a;
    char *r;
    fn_8000CAD4(0x2000);
    a = fn_8000E06C(b + 0xA0, 0);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0xB4), 0x800), 0x6A);
    fn_8000E338(a);
    fn_8000CAD4(0);
    fn_8000CAD4(0x2000);
    a = fn_8000E06C(b + 0xC4, 0);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0xD8), 0x800), 0x6B);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0xE8), 0x800), 0x69);
    fn_8000E338(a);
    fn_8000CAD4(0);
    r = fn_8006C780((s32)(b + 0xF8), 3, 0);
    if (r != 0) {
        *(s32 *)(*(char **)(r + 0x18) + 0x68) = arg0;
    }
}

s32 fn_80051F1C(s32 *self, u32 flag) {
    extern void fn_80056358(void);
    extern void fn_80056504(s32, s32, s32);
    extern void fn_800564D4(void);
    extern void fn_800565DC(void);
    extern void fn_800085D0(void *);
    extern void *memset(void *, int, u32);
    extern s32 lbl_80180530[];
    extern s32 lbl_801AC2B0[];
    extern void fn_8002354C(s32, s32, s32, s32, s32, s32);
    extern s32 fn_8003CE54(s32, s32, s32, s32, s32, s32);
    s32 *ob = (s32 *)self[4];
    s32 *fl = (s32 *)self[3];
    s32 i;

    if (flag != 0) {
        if (flag & 1) {
            self[2] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (self[2]) {
    case 0: {
        s32 **pp;
        s32 *r;
        fn_80056358();
        fn_80056504(0, 0, 0);
        pp = (s32 **)&G51F[0x664 / 4];
        *pp = (s32 *)fn_80007870(lbl_801A8760, 0x148);
        memset(*pp, 0, 0x148);
        r = (s32 *)fn_8006C780((s32)lbl_80180530, 0xC, 0);
        if (r != 0) {
            *(s32 *)(r[6] + 0x68) = (s32)*pp;
        }
        for (i = 0; i < G51F[0x54 / 4]; i++) {
            self[5 + i] = -1;
            self[9 + i] = -1;
            self[0xD + i] = 0;
            self[0x11 + i] = 0;
            self[0x19 + i] = 0;
        }
        self[2]++;
        break;
    }
    case 1:
    case 0xF0:
        fl[0] |= 0x20;
        if (D51F[0x54 / 4] == 0 && D51F[0x58 / 4] == 0) {
            fl[0] &= ~0x20;
            for (i = 0; i < G51F[0x54 / 4]; i++) {
                s32 t = fl[0xE + i];
                if (t != 0 && fl[0x12 + i] >= 0) {
                    s32 st = G51F[0x10 / 4];
                    if ((st == 2 || st == 5 || st == 6 || st == 9) && (t & 2)) {
                        continue;
                    }
                    switch (self[0x11 + i]) {
                    case 0:
                        if (i == ob[0x154 / 4]) {
                            if (ob[0x15C / 4] != 0) {
                                ob[0x15C / 4]--;
                                break;
                            }
                            if (ob[0x148 / 4] & 0x1000000) {
                                self[5 + i] = 0;
                                self[0x11 + i]++;
                                break;
                            }
                        } else if (i == ob[0x158 / 4]) {
                            if (ob[0x160 / 4] != 0) {
                                ob[0x160 / 4]--;
                                break;
                            }
                            if (ob[0x148 / 4] & 0x2000000) {
                                self[5 + i] = 0;
                                self[0x11 + i]++;
                                break;
                            }
                        }
                        {
                            s32 *tb = (s32 *)fl[6];
                            s32 b = fl[0x1A + i];
                            s32 a = tb[fl[0x16 + i]] & 0xFF;
                            if (t & 0x20) break;
                            if (self[5 + i] != a || self[9 + i] != b) {
                                if (i == ob[0x154 / 4]) {
                                    ob[0x148 / 4] |= 0x400;
                                } else if (i == ob[0x158 / 4]) {
                                    ob[0x148 / 4] |= 0x800;
                                }
                                self[0xD + i] = 0;
                                self[5 + i] = a;
                                self[9 + i] = b;
                                self[0x11 + i]++;
                                lbl_801AC2B0[i] = a;
                            } else {
                                s32 *p = (s32 *)G51F[0x668 / 4 + i];
                                if (p != 0) {
                                    p[0x128 / 4] &= ~2;
                                }
                            }
                        }
                        break;
                    case 1:
                        ((s32 *)G51F[0x664 / 4])[0x34 / 4] = 0x17;
                        ((s32 *)G51F[0x664 / 4])[0x38 / 4] = i;
                        fn_800083E8(0x100);
                        self[0x11 + i]++;
                        break;
                    case 2:
                        self[0x11 + i]++;
                        break;
                    case 3:
                        switch (i) {
                        case 0: fn_8000EDFC(0x4000000, 0x30000); break;
                        case 1: fn_8000EDFC(0x8000000, 0x30000); break;
                        case 2: fn_8000EDFC(0x10000000, 0x30000); break;
                        case 3: fn_8000EDFC(0x20000000, 0x30000); break;
                        }
                        self[0x19 + i] = 0;
                        self[0x11 + i]++;
                        if (self[5 + i] == 0 || self[5 + i] == 0x12 ||
                            (self[5 + i] != 5 && (((s32 *)fl[6])[fl[0x16 + i]] & 0x1000))) {
                            self[0x11 + i] = 0;
                            if (i == ob[0x154 / 4]) {
                                ob[0x148 / 4] &= ~0x400;
                                if (ob[0x148 / 4] & 0x1000000) self[0x11 + i] = -1;
                            } else if (i == ob[0x158 / 4]) {
                                ob[0x148 / 4] &= ~0x800;
                                if (ob[0x148 / 4] & 0x2000000) self[0x11 + i] = -1;
                            }
                        }
                        break;
                    case 4:
                        switch (i) {
                        case 0: fn_8002354C(-1, self[5 + i], self[9 + i], -1, -1, 1); break;
                        case 1: fn_8002354C(-1, -1, -1, self[5 + i], self[9 + i], 1); break;
                        }
                        self[0x11 + i]++;
                        break;
                    case 5:
                        self[0x19 + i] = fn_8003CE54(i, 0, self[5 + i], self[9 + i],
                                                     *(s32 *)((u8 *)G51F + i * 0x170 + 0xC0), ob[0x148 / 4]);
                        self[0x11 + i]++;
                        break;
                    case 6:
                        self[0x11 + i]++;
                        break;
                    case 7:
                        if (self[5 + i] == (((s32 *)fl[6])[fl[0x16 + i]] & 0xFF)) {
                            s32 *p = (s32 *)G51F[0x668 / 4 + i];
                            p[0x128 / 4] &= ~2;
                            if (i == ob[0x154 / 4]) {
                                ob[0x148 / 4] &= ~0x400;
                            } else if (i == ob[0x158 / 4]) {
                                ob[0x148 / 4] &= ~0x800;
                            }
                        }
                        self[0x11 + i] = 0;
                        break;
                    default:
                        break;
                    }
                    if (self[0x11 + i] > 0) {
                        fl[0] |= 0x20;
                    }
                }
            }
        }
        break;
    }
    switch (self[2]) {
    case 0xF0:
        if (!(self[0] & 0x20)) self[2] = 0xF1;
    case 0xF1:
        fn_800564D4();
        fn_800565DC();
        fn_800077F8(lbl_801A8760, G51F[0x664 / 4]);
        fn_800085D0(self);
        break;
    }
    return 0;
}

s32 fn_80052580(Fn52580Obj *arg0, s32 arg1) {
    s32 i;
    if (arg1 == 5) {
        return 5;
    }
    for (i = 0; i < 18; i++) {
        if (arg1 == arg0->list[i]) {
            return i;
        }
    }
    for (i = 0; i < 18; i++) {
        if (!(arg0->list[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}

void fn_800527C0(int a, int b, int c)
{
}

s32 fn_80053D18(void) {
    return 0;
}

extern s32 fn_800249A8(s32);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern char lbl_80180D48[];
extern char lbl_80180D5C[];
extern s32 lbl_801FF578;
s32 fn_80053D20(void) {
    switch (lbl_801AAFF8.f10) {
    case 5:
    case 6:
        fn_800249A8(0);
        return 0;
    case 2:
        fn_800249A8(0);
        return 1;
    case 9:
        fn_800249A8(0);
        return 1;
    case 0:
    case 1:
    case 10:
    case 11:
    case 12:
    case 13:
        return 0;
    case 3:
    case 4:
    case 7:
    case 8:
        return 1;
    default:
        return 0;
    }
}

void fn_80053DAC(A53DAC *a, B53DAC *b, s32 c) {
    s32 r0 = a->tbl[a->f58[b->f154]];
    s32 r8 = a->tbl[a->f58[b->f158]];
    s32 r9 = a->f68[b->f154];
    s32 r10 = a->f68[b->f158];
    s32 i, j;
    if (a->f38[c] & 0x50) {
        if (!(b->f148 & 0x4000)) {
            P53DAC *p = b->f138;
            p->f4 |= 0x10000;
            b->f148 &= ~0x10000;
            for (i = 0; i < lbl_801AAFF8.f54; i++) {
                if (a->f38[i] != 0) {
                    for (j = 0; j < a->f78[i]; j++) {
                        if (r0 == a->tbl[a->f88[i][j]]
                            && (i == b->f154 || a->f118[i][j] == r9)) {
                            p->f4 &= ~0x10000;
                            b->f148 |= 0x10000;
                        }
                    }
                }
            }
        }
        if (!(b->f148 & 0x8000)) {
            P53DAC *p = b->f13C;
            p->f4 |= 0x10000;
            b->f148 &= ~0x20000;
            for (i = 0; i < lbl_801AAFF8.f54; i++) {
                if (a->f38[i] != 0) {
                    for (j = 0; j < a->f78[i]; j++) {
                        if (r8 == a->tbl[a->f88[i][j]]
                            && (i == b->f158 || a->f118[i][j] == r10)) {
                            p->f4 &= ~0x10000;
                            b->f148 |= 0x20000;
                        }
                    }
                }
            }
        }
        return;
    }
    if (b->f148 & 0x8000) {
        P53DAC *p = b->f138;
        p->f4 |= 0x10000;
        b->f148 &= ~0x10000;
        if (r0 == r8 && r9 == r10) {
            p->f4 &= ~0x10000;
            b->f148 |= 0x10000;
        }
    }
    if (b->f148 & 0x4000) {
        P53DAC *p = b->f13C;
        p->f4 |= 0x10000;
        b->f148 &= ~0x20000;
        if (r0 == r8 && r9 == r10) {
            p->f4 &= ~0x10000;
            b->f148 |= 0x20000;
        }
    }
}

void fn_80054064(char *a) {
    E54 *p = (E54 *)a;
    s32 i;
    for (i = 0; i < lbl_801AAFF8.f54; p = (E54 *)((char *)p + 4), i++) {
        s32 f = p->f38;
        if (f != 0 && p->f48 < 0) {
            if (f & 2) {
                p->f48 = 1;
            }
            f = p->f38;
            if (f & 4) {
                a += i * 4;
                ((E54 *)a)->f48 = 0;
                return;
            }
            if (f & 8) {
                a += i * 4;
                ((E54 *)a)->f48 = 0;
                return;
            }
        }
    }
}

s32 fn_800540F4(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    extern u16 HSD_Rand();
    extern void fn_80040014(void *, s32);
    extern s32 lbl_802009E0;
    extern s32 lbl_802009E4;
    extern s32 lbl_801AC170[];
    extern char lbl_80180428[];
    typedef struct O54 { u32 f0; u8 pad4[0xC]; s32 f10; u8 pad14[4]; s32 *tbl; u8 pad1C[4]; s32 f20; u8 pad24[0xC]; s32 f30; s32 f34; s32 f38[4]; s32 f48[4]; s32 f58[4]; s32 f68[4]; s32 f78[4]; s32 f88[4][9]; s32 f118[4][9]; } O54;
    O54 *o = (O54 *)arg0;
    u8 *s = (u8 *)lbl_801AC170;
    s32 sp[2];
    u32 r31 = 0;
    s32 idx, i, j, found, v;
    u8 id;
#define g ((u8 *)&lbl_801AAFF8)
    sp[0] = lbl_802009E0;
    sp[1] = lbl_802009E4;
    if ((u8)o->tbl[o->f58[arg2]] == 0) {
        r31 = 1;
        do {
            do {
                idx = ((o->f20 - 2) * HSD_Rand()) / 65536 + 1;
                v = o->tbl[idx];
            } while ((v & 0xFF) == 0 || (v & 0xFF) == 0x12 || (v & 0x1000));
            found = 0;
            for (j = 0; j < o->f78[arg2]; j++) {
                if (o->f88[arg2][j] == idx) {
                    found = 1;
                    break;
                }
            }
        } while (found != 0);
        o->f58[arg2] = idx;
        v = o->tbl[o->f58[arg2]];
        if (o->f38[arg2] & 0x50) {
            for (i = 0; i < lbl_801AAFF8.f54; i++) {
                if (o->f38[i] != 0 && i != arg2) {
                    for (j = 0; j < o->f78[i]; j++) {
                        if (v == (u8)o->tbl[o->f88[i][j]] && o->f118[i][j] == arg3) {
                            if (arg3 == 0) {
                                arg3++;
                            } else {
                                arg3 = 0;
                            }
                            break;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i < lbl_801AAFF8.f54; i++) {
                if (o->f38[i] != 0 && o->f48[i] > 0 && v == (u8)o->tbl[o->f58[i]] && o->f68[i] == arg3) {
                    if (arg3 == 0) {
                        arg3++;
                    } else {
                        arg3 = 0;
                    }
                    break;
                }
            }
        }
    } else {
        if (o->tbl[o->f58[arg2]] == 0x12) {
            fn_8008F5E8(0x300, 3, 0x7F00, 0);
            return 0;
        }
        if (*(u32 *)((u8 *)arg1 + 0x148) & sp[arg2]) {
            fn_8008F5E8(0x300, 3, 0x7F00, 0);
            return 0;
        }
    }
    id = o->tbl[o->f58[arg2]];
    if (o->f38[arg2] & 0x50) {
        fn_8008F5E8(0x300, 1, 0x7F00, 0);
        if (!(o->f0 & 8)) {
            if (arg2 == 0) {
                fn_8008F5E8(0x300, *(s16 *)(lbl_80180428 + o->f58[arg2] * 2 + 0x78), 0x7F00, 5);
            } else if (arg2 == 1) {
                fn_8008F5E8(0x300, *(s16 *)(lbl_80180428 + o->f58[arg2] * 2 + 0x78) + 0x30, 0x7F00, 5);
            }
        }
        if (r31 != 0) {
            *(s32 *)(s + arg2 * 0x24 + o->f78[arg2] * 4 + 0x20) = 0;
        } else {
            *(s32 *)(s + arg2 * 0x24 + o->f78[arg2] * 4 + 0x20) = id;
        }
        *(s32 *)(s + arg2 * 0x24 + o->f78[arg2] * 4 + 0xB0) = arg3;
        *(s32 *)(g + arg2 * 0x170 + o->f78[arg2] * 4 + 0x108) = id;
        *(s32 *)(g + arg2 * 0x170 + o->f78[arg2] * 4 + 0x12C) = arg3;
        o->f88[arg2][o->f78[arg2]] = o->f58[arg2];
        o->f118[arg2][o->f78[arg2]] = arg3;
        o->f78[arg2]++;
        *(s16 *)(g + arg2 * 0x170 + 0xAE) = id;
        fn_80040014(g + arg2 * 0x170 + 0xA4, 0);
        if (o->f78[arg2] >= *(s32 *)(g + 0x58)) {
            if (o->f38[arg2] & 0x10) {
                *(u16 *)(g + arg2 * 0x170 + 0xA4) |= 0x40;
            }
            if (o->f34 < 0) {
                o->f34 = arg2;
            }
            o->f58[arg2] = id;
            o->f68[arg2] = arg3;
            o->f48[arg2] = 1;
        } else {
            if (r31 != 0) {
                o->f58[arg2] = 0;
                *(s32 *)(s + arg2 * 0x24 + o->f78[arg2] * 4 + 0x20) = 0;
            } else {
                *(s32 *)(s + arg2 * 0x24 + o->f78[arg2] * 4 + 0x20) = id;
            }
            o->f10++;
        }
    } else {
        if (r31 != 0) {
            lbl_801AC170[arg2] = 0;
            *(s32 *)(s + arg2 * 4 + 0x150) = id;
        } else {
            lbl_801AC170[arg2] = id;
            *(s32 *)(s + arg2 * 4 + 0x150) = 0;
        }
        *(s32 *)(s + arg2 * 4 + 0x10) = arg3;
        fn_8008F5E8(0x300, 1, 0x7F00, 0);
        if (!(o->f0 & 8)) {
            if (arg2 == 0) {
                fn_8008F5E8(0x300, *(s16 *)(lbl_80180428 + o->f58[arg2] * 2 + 0x78), 0x7F00, 5);
            } else if (arg2 == 1) {
                fn_8008F5E8(0x300, *(s16 *)(lbl_80180428 + o->f58[arg2] * 2 + 0x78) + 0x30, 0x7F00, 5);
            }
        }
        if (o->f34 < 0) {
            o->f34 = arg2;
        }
        o->f68[arg2] = arg3;
        o->f48[arg2] = 1;
        if (o->f38[arg2] & 4) {
            *(s32 *)(g + 0x30) = id;
            *(s32 *)(g + 0x34) = arg3;
            fn_80040014(g + arg2 * 0x170 + 0xA4, 0);
        } else if (o->f38[arg2] & 8) {
            *(s16 *)(g + arg2 * 0x170 + 0xAE) = id;
            *(s16 *)(g + arg2 * 0x170 + 0xB0) = arg3;
            fn_80040014(g + arg2 * 0x170 + 0xA4, 0);
        } else {
            *(u16 *)(g + arg2 * 0x170 + 0xA4) |= 0x40;
            *(s16 *)(g + arg2 * 0x170 + 0xAE) = id;
            *(s16 *)(g + arg2 * 0x170 + 0xB0) = arg3;
            fn_80040014(g + arg2 * 0x170 + 0xA4, 0);
        }
    }
    return 1;
#undef g
}

extern s32 fn_80057A80(void *, void *, s32, s32);
extern s32 fn_800540F4(void *, void *, s32, s32);
extern void fn_80058DC4(void *, void *, s32);
/* Input words of one entry in the pad table. */
static inline u32 padEntry_unk20(s32 i) {
    return ((Fn50F90Ent *)lbl_801A8C74)[i].unk20;
}

static inline u32 padEntry_unk24(s32 i) {
    return ((Fn50F90Ent *)lbl_801A8C74)[i].unk24;
}

static inline u32 padEntry_unk28(s32 i) {
    return ((Fn50F90Ent *)lbl_801A8C74)[i].unk28;
}

/* Moves unk58[idx] to the previous or next usable entry; the buttons depend on the side. */
static inline void moveCursor(F5470Obj *obj, F5470Par *par, s32 idx, s32 port) {
    s32 prev, next;
    u32 pad;

    if (idx == par->unk154) {
        if (par->unk148 & 1) {
            prev = 0x50009;
            next = 0xA0006;
        } else {
            prev = 0x60005;
            next = 0x9000A;
        }
    } else if (idx == par->unk158) {
        if (par->unk148 & 1) {
            prev = 0x9000A;
            next = 0x60005;
        } else {
            prev = 0xA0006;
            next = 0x50009;
        }
    }
    pad = padEntry_unk20(port);
    if (prev & pad) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        do {
            obj->unk58[idx]--;
            if (obj->unk58[idx] < 0) {
                obj->unk58[idx] = obj->unk20 - 1;
            }
        } while (obj->unk18[obj->unk58[idx]] & 0x1000);
        fn_80057A80(obj, par, idx, prev);
        fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
    } else if (next & pad) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        do {
            obj->unk58[idx]++;
            if (obj->unk58[idx] >= obj->unk20) {
                obj->unk58[idx] = 0;
            }
        } while (obj->unk18[obj->unk58[idx]] & 0x1000);
        fn_80057A80(obj, par, idx, next);
        fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
    }
}

s32 fn_8005470C(F5470Obj *obj, F5470Par *par, s32 idx, s32 unused) {
    s32 prev, next;
    s32 i = idx;
    u32 pad;
    if (obj->flags[idx] == 0) {
        return -1;
    }
    obj->flags[idx] &= ~0x20;
    if (obj->unk48[idx] < 0) {
        obj->unk10++;
        return 0;
    }
    if (obj->unk48[idx] != 0) {
        return 0;
    }
    if (idx == par->unk154 && par->unk164 != 0) {
        par->unk164--;
        obj->unk10++;
        return 0;
    }
    if (idx == par->unk158 && par->unk168 != 0) {
        par->unk168--;
        obj->unk10++;
        return 0;
    }
    if (obj->flags[idx] & 0xC) {
        i = obj->unk34;
    }
    if (idx == par->unk154 && par->unk16C != 0) {
        par->unk16C--;
    } else if (idx == par->unk158 && par->unk170 != 0) {
        par->unk170--;
    } else {
        if (idx == par->unk154) {
            if (par->unk148 & 1) {
                prev = 0x50009;
                next = 0xA0006;
            } else {
                prev = 0x60005;
                next = 0x9000A;
            }
        } else if (idx == par->unk158) {
            if (par->unk148 & 1) {
                prev = 0x9000A;
                next = 0x60005;
            } else {
                prev = 0xA0006;
                next = 0x50009;
            }
        }
        pad = padEntry_unk20(i);
        if (prev & pad) {
            fn_8008F5E8(0x300, 0, 0x7F00, 0);
            do {
                obj->unk58[idx]--;
                if (obj->unk58[idx] < 0) {
                    obj->unk58[idx] = obj->unk20 - 1;
                }
            } while (obj->unk18[obj->unk58[idx]] & 0x1000);
            fn_80057A80(obj, par, idx, prev);
            fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
        } else if (next & pad) {
            fn_8008F5E8(0x300, 0, 0x7F00, 0);
            do {
                obj->unk58[idx]++;
                if (obj->unk58[idx] >= obj->unk20) {
                    obj->unk58[idx] = 0;
                }
            } while (obj->unk18[obj->unk58[idx]] & 0x1000);
            fn_80057A80(obj, par, idx, next);
            fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
        }
    }
    if ((idx == par->unk154 && (par->unk148 & 0x400)) || (idx == par->unk158 && (par->unk148 & 0x800))) {
    } else {
        if (padEntry_unk28(i) & 0x100) {
            if (fn_800540F4(obj, par, idx, obj->unk68[idx]) != 0) {
                fn_80058DC4(obj, par, idx);
                fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
                return 1;
            }
            fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
        }
        if (padEntry_unk28(i) & 0x800) {
            if (obj->unk68[idx] == 0) {
                obj->unk68[idx] = 1;
            } else if (obj->unk68[idx] == 1) {
                obj->unk68[idx] = 0;
            }
            fn_80053DAC((A53DAC *)obj, (B53DAC *)par, idx);
        }
    }
    if (padEntry_unk24(i) & 0xF000F) {
        obj->flags[idx] |= 0x20;
    }
    obj->unk10++;
    return 0;
}

s32 fn_80054B08(s32 *arg0) {
    extern s32 lbl_801FE418;
    extern u16 HSD_Rand();
    u32 *tbl = (u32 *)arg0[5];
    s32 idx;
    u32 v;
    if (tbl[arg0[9]] & 0x1000) {
        fn_8008F5E8(0x300, 3, 0x7F00, 0);
        return 0;
    }
    lbl_801FE418 = -1;
    if ((u8)((u32 *)arg0[5])[arg0[9]] == 0) {
        lbl_801FE418 = 0;
        do {
            do {
                idx = ((arg0[7] - 2) * HSD_Rand()) / 65536 + 1;
                v = ((u32 *)arg0[5])[idx];
            } while ((u8)v == 0);
        } while (v & 0x1000);
        arg0[9] = idx;
    }
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = (u8)((u32 *)arg0[5])[arg0[9]];
    if (lbl_801FE418 < 0) {
        lbl_801FE418 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44);
    }
    arg0[10] = arg0[10] + 1;
    return 1;
}

s32 fn_80054C10(void *arg0, s32 idx) {
    s32 *p = lbl_80178B48;
    switch (lbl_801AAFF8.f10) {
    case 2:
        if (*(u32 *)((char *)arg0 + 0x148) & 1) {
            return (p + 0x38)[idx];
        }
        return (p + 0x33)[idx];
    case 3:
        return (p + 0x38)[idx];
    case 7:
        return (p + 0x3d)[idx];
    case 8:
        return (p + 0x42)[idx];
    case 9:
        return (p + 0x47)[idx];
    case 4:
        return (p + 0x4c)[idx];
    case 5: return 0;
    case 6: return 0;
    case 10: return 0;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    default:
        return 0;
    }
}

extern s32 lbl_801FE41C;
extern int fn_8005A0A0();
typedef struct { u8 pad0[0x14]; u32 *tab; s32 pad18; s32 cnt; s32 pad20; s32 idx; } S55558;
s32 fn_80055558(S55558 *arg0, void *arg1, s32 arg2) {
    u8 *p;
    if (arg2 < 0) {
        p = *(u8 **)((u8 *)arg1 + 0x130);
        *(s32 *)(p + 0x68) = *(s32 *)(p + 0x64);
        *(s32 *)(p + 0x64) = *(s32 *)(p + 0x64) << 1;
        *(s32 *)(p + 0x70) = *(s32 *)(p + 0x6c);
        *(s32 *)(p + 0x60) = 0xFF8020FF;
        *(s32 *)(p + 0x5c) = -1;
        *(s32 *)(p + 0x3c) = 4;
        *(s32 *)(p + 0x28) = 4;
        *(u32 *)(p + 8) |= 0x24;
    } else if (arg2 > 0) {
        p = *(u8 **)((u8 *)arg1 + 0x134);
        *(s32 *)(p + 0x68) = *(s32 *)(p + 0x64);
        *(s32 *)(p + 0x64) = *(s32 *)(p + 0x64) << 1;
        *(s32 *)(p + 0x70) = *(s32 *)(p + 0x6c);
        *(s32 *)(p + 0x60) = 0xFF8020FF;
        *(s32 *)(p + 0x5c) = -1;
        *(s32 *)(p + 0x3c) = 4;
        *(s32 *)(p + 0x28) = 4;
        *(u32 *)(p + 8) |= 0x24;
    }
    *(s32 *)((u8 *)arg1 + 0x164) = 4;
    switch (*(s32 *)((u8 *)arg1 + 0x14C)) {
    case 0:
        break;
    case 1:
        fn_8008F5E8(0x300, 8, 0x7F00, 0);
        do {
            arg0->idx += arg2;
            if (arg0->idx < 0) {
                arg0->idx = arg0->cnt - 1;
            }
            if (arg0->idx >= arg0->cnt) {
                arg0->idx = 0;
            }
        } while (arg0->tab[arg0->idx] & 0x1000);
        fn_80054CF8(arg0, arg1, 1);
        fn_8005A0A0(arg0, arg1, arg2);
        break;
    case 2:
        fn_8008F5E8(0x300, 8, 0x7F00, 0);
        lbl_801FE41C += arg2;
        if (lbl_801FE41C < 1) {
            lbl_801FE41C = 1;
        }
        if (lbl_801FE41C >= 8) {
            lbl_801FE41C = 7;
        }
        switch (lbl_801FE41C) {
        case 0: break;
        case 1: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x46; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x82; break;
        case 2: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x50; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x78; break;
        case 3: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x5a; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x6e; break;
        case 4: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x64; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x64; break;
        case 5: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x6e; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x5a; break;
        case 6: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x78; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x50; break;
        case 7: *(s16 *)((u8 *)&lbl_801AAFF8 + 0xd0) = 0x82; *(s16 *)((u8 *)&lbl_801AAFF8 + 0x240) = 0x46; break;
        }
        fn_80054CF8(arg0, arg1, 2);
        break;
    case 3:
        fn_8008F5E8(0x300, 8, 0x7F00, 0);
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) += arg2;
        if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) < 0) {
            *(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) = 4;
        }
        if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) >= 5) {
            *(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) = 0;
        }
        fn_80054CF8(arg0, arg1, 3);
        break;
    case 4:
        fn_8008F5E8(0x300, 8, 0x7F00, 0);
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) += arg2;
        if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) < 1) {
            *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) = 5;
        }
        if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) >= 6) {
            *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) = 1;
        }
        fn_80054CF8(arg0, arg1, 4);
        break;
    }
    return 0;
}

extern s32 fn_80059F38();
s32 fn_80055908(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *tab = lbl_801A8C74 + 0x20;
    u32 a = *(u32 *)(tab + (*(s32 *)(arg0 + 0x34) << 6));
    u32 b;
    if ((a & 0x10008) && !(a & 0xC0003)) {
        fn_8008F5E8(0x300, 7, 0x7F00, 0);
        do {
            *(s32 *)(arg1 + 0x14C) = *(s32 *)(arg1 + 0x14C) - 1;
            if (*(s32 *)(arg1 + 0x14C) < 0) {
                *(s32 *)(arg1 + 0x14C) = 4;
            }
            if (*(s32 *)(arg1 + 0x14C) >= 5) {
                *(s32 *)(arg1 + 0x14C) = 0;
            }
        } while (fn_80054C10(arg1, *(s32 *)(arg1 + 0x14C)) == 0);
        fn_80059F38(arg0, arg1, arg2);
    } else if ((a & 0x20004) && !(a & 0xC0003)) {
        fn_8008F5E8(0x300, 7, 0x7F00, 0);
        do {
            *(s32 *)(arg1 + 0x14C) = *(s32 *)(arg1 + 0x14C) + 1;
            if (*(s32 *)(arg1 + 0x14C) < 0) {
                *(s32 *)(arg1 + 0x14C) = 4;
            }
            if (*(s32 *)(arg1 + 0x14C) >= 5) {
                *(s32 *)(arg1 + 0x14C) = 0;
            }
        } while (fn_80054C10(arg1, *(s32 *)(arg1 + 0x14C)) == 0);
        fn_80059F38(arg0, arg1, arg2);
    }
    b = *(u32 *)(tab + (*(s32 *)(arg0 + 0x34) << 6));
    if ((b & 0x80002) && !(b & 0x3000C)) {
        if (fn_80055558((S55558 *)arg0, arg1, 1) != 0) {
            return 1;
        }
        goto end;
    }
    if ((b & 0x40001) && !(b & 0x3000C)) {
        if (fn_80055558((S55558 *)arg0, arg1, -1) != 0) {
            return 1;
        }
        goto end;
    }
    if (*(u32 *)(lbl_801A8C74 + (*(s32 *)(arg0 + 0x34) << 6) + 0x28) & 0x500) {
        if (*(u32 *)(arg1 + 0x148) & 1) {
            if (fn_80054B08((s32 *)arg0) != 0) {
                fn_8008F5E8(0x300, 1, 0x7F00, 0);
                *(s32 *)(arg1 + 0x14C) = 0;
                fn_80059F38(arg0, arg1, arg2);
                fn_80054CF8(arg0, arg1, 0x14);
                return 1;
            }
            fn_8008F5E8(0x300, 3, 0x7F00, 0);
            goto end;
        }
        fn_8008F5E8(0x300, 1, 0x7F00, 0);
        *(s32 *)(arg1 + 0x14C) = 0;
        fn_80059F38(arg0, arg1, arg2);
        fn_80054CF8(arg0, arg1, 0x14);
        return 1;
    }
end:
    return 0;
}

extern s32 lbl_801AC170[];
extern s32 lbl_801AC180[];
void fn_80058130(void *, void *, s32);
s32 fn_8005A43C(void *, char *);
s32 fn_80059DF4(void *, void *);
s32 fn_8005A23C(A23CSel *, A23CObj *);
typedef void (*Fn55BD0)(void *, void *, s32);

#pragma push
#pragma inline_depth(0)
s32 fn_80055BD0(s32 *a, u8 *b, s32 c) {
    s32 r;
    s32 ret;
    s32 *p;
    s32 **pp;
    s32 n;
    s32 j;
    s32 i;
    if (a[0] & 0x20) {
        ret = 0;
    } else if (lbl_801AAFF8.f10 == 2 && *(s32 *)(b + 0x150) != 0) {
        ret = 0;
    } else if (lbl_801A8C34[10] & 0x200) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        ret = -1;
        *(u32 *)(lbl_801A8D78 + 0x1370) |= 0x20;
        a[0] |= 2;
    } else {
        ret = 0;
    }
    if (ret != 0) {
        return -1;
    }
    for (i = 0; i < lbl_801AAFF8.f54; i++) {
        u8 *s = (u8 *)&lbl_801AAFF8 + i * 0x170;
        if ((*(u16 *)(s + 0xA4) & 1) && a[0xE + i] == 2 && *(s16 *)(s + 0xAA) == 2) {
            a[0xE + i] = 1;
            a[0x12 + i] = 0;
            a[0x16 + i] = fn_80052580((void *)a, lbl_801AC170[i]);
            a[0x1A + i] = lbl_801AC180[i];
            fn_80058130(a, b, i);
        }
    }
    switch (a[2]) {
    case 0:
        a[4] = 0;
        n = 0;
        for (j = 0; j < lbl_801AAFF8.f54; j++) {
            if (fn_8005470C((void *)a, (void *)b, j, c) > 0) {
                n++;
            }
        }
        if (n != 0) {
            fn_80054064((void *)a);
        }
        if (a[4] == 0) {
            *(u32 *)&lbl_801AAFF8 |= 1;
            a[2]++;
        }
        if (*(u32 *)(b + 0x148) & 0x30) {
            ((Fn55BD0)fn_8005A23C)(a, b, c);
        }
        if (*(u32 *)(b + 0x148) & 0xC000000) {
            ((Fn55BD0)fn_8005A43C)(a, b, c);
        }
        break;
    case 1:
        if (*(s32 *)(b + 0x15C) == 0 && *(s32 *)(b + 0x160) == 0) {
            a[2]++;
        }
        break;
    case 2:
        if (!(*(u32 *)(b + 0x148) & 0xC00)) {
            if (*(u32 *)(b + 0x148) & 1) {
                *(s32 *)(b + 0x164) = 30;
                a[2] = 3;
            } else {
                switch (lbl_801AAFF8.f10) {
                case 5:
                case 6:
                    fn_800249A8(0);
                    r = 0;
                    break;
                case 2:
                    fn_800249A8(0);
                    r = 1;
                    break;
                case 9:
                    fn_800249A8(0);
                    r = 1;
                    break;
                case 0:
                case 1:
                case 10:
                case 11:
                case 12:
                case 13:
                    r = 0;
                    break;
                case 3:
                case 4:
                case 7:
                case 8:
                    r = 1;
                    break;
                default:
                    r = 0;
                    break;
                }
                if (r) {
                    ((Fn55BD0)fn_80059DF4)(a, b, c);
                    a[2] = 5;
                } else {
                    a[2] = 0xF0;
                }
            }
        }
        break;
    case 3:
        if (*(s32 *)(b + 0x164) != 0) {
            *(s32 *)(b + 0x164) -= 1;
        } else {
            p = (s32 *)(b + 0x154);
            pp = (s32 **)((u8 *)&lbl_801AAFF8 + 0x664);
            for (j = 0; j < 2; j++) {
                (*pp)[0xD] = 12;
                (*pp)[0xE] = *p;
                (*pp)[0x11] = 0x10000000;
                fn_800083E8(0x100);
                (*pp)[0xD] = 11;
                (*pp)[0xE] = *p;
                (*pp)[0x11] = 0x20000000;
                fn_800083E8(0x100);
                (*pp)[0xD] = 0x18;
                (*pp)[0xE] = *p;
                (*pp)[0xF] = 0x26;
                fn_800083E8(0x100);
                p++;
            }
            switch (lbl_801AAFF8.f10) {
            case 5:
            case 6:
                fn_800249A8(0);
                r = 0;
                break;
            case 2:
                fn_800249A8(0);
                r = 1;
                break;
            case 9:
                fn_800249A8(0);
                r = 1;
                break;
            case 0:
            case 1:
            case 10:
            case 11:
            case 12:
            case 13:
                r = 0;
                break;
            case 3:
            case 4:
            case 7:
            case 8:
                r = 1;
                break;
            default:
                r = 0;
                break;
            }
            if (r) {
                ((Fn55BD0)fn_80059DF4)(a, b, c);
                a[2] = 5;
            } else {
                a[2] = 0xF0;
            }
        }
        break;
    case 4:
        break;
    case 5:
        if (*(s32 *)(b + 0x164) != 0) {
            *(s32 *)(b + 0x164) -= 1;
        } else if (fn_80055908((u8 *)a, b, c) > 0) {
            a[2]++;
        }
        break;
    case 6:
        if (*(s32 *)(b + 0x164) != 0) {
            *(s32 *)(b + 0x164) -= 1;
        } else {
            a[2] = 0xF0;
        }
        break;
    case 0xF0:
        return 0;
    }
    return 1;
}
#pragma pop

s32 fn_80056110(s32 *arg0) {
    s32 pad[2];
    switch (arg0[2]) {
    case 0:
        if (arg0[0] & 0x40) {
            fn_800A5ED8(0x69, 4);
            fn_800A5F90(0xB, 0, 0);
            fn_800A600C(0x60, 0x1AC);
            fn_800A6038(0x80, 0x10);
            fn_800A6218();
            fn_800A5ED8(0x69, 4);
            fn_800A5F90(0xD, 0, 0);
            fn_800A600C(0x110, 0x1AC);
            fn_800A6038(0x110, 0x10);
            fn_800A6218();
        } else {
            fn_800A5ED8(0x69, 4);
            fn_800A5F90(0xB, 0, 0);
            fn_800A600C(0x20, 0x1AC);
            fn_800A6038(0x80, 0x10);
            fn_800A6218();
            fn_800A5F34(0x69, 4);
            fn_800A5F90(0xD, 0, 0);
            fn_800A600C(0x134, 0x1B4);
            fn_800A6038(0x110, 0x10);
            fn_800A6218();
            if (arg0[0] & 1) {
                fn_800A5ED8(0x69, 4);
                fn_800A5F90(0xC, 0, 0);
                fn_800A600C(0x1C8, 0x1AC);
                fn_800A6038(0x98, 0x10);
                fn_800A6218();
            }
        }
        break;
    default:
        if (lbl_801AAFF8.f10 != 5 && lbl_801AAFF8.f10 != 6) {
            if (arg0[0] & 1) {
                fn_800A5ED8(0x69, 4);
                fn_800A5F90(0xB, 0, 0);
                fn_800A600C(0x80, 0x1AC);
                fn_800A6038(0x80, 0x10);
                fn_800A6218();
                fn_800A5ED8(0x69, 4);
                fn_800A5F90(0xC, 0, 0);
                fn_800A600C(0x168, 0x1AC);
                fn_800A6038(0x98, 0x10);
                fn_800A6218();
            } else {
                fn_800A5F34(0x69, 4);
                fn_800A5F90(0xB, 0, 0);
                fn_800A600C(0x140, 0x1B4);
                fn_800A6038(0x80, 0x10);
                fn_800A6218();
            }
        }
        break;
    }
    return 1;
}

void fn_80056358(void) {
    extern void *GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLinkMax(void *, void *, s32);
    extern void fn_801631CC(s32 *, u8, s32);
    extern u8 lbl_8020000B;
    extern f32 lbl_802009E8;
    extern f32 lbl_802009EC;
    extern f32 lbl_802009F0;
    extern f32 lbl_802009F4;
    extern f32 lbl_802009F8;
    extern f32 lbl_802009FC;
    extern f32 lbl_80200A00;
    extern f32 lbl_80200A04;
    extern f32 lbl_80200A08;
    extern f32 lbl_80200A0C;
    extern void fn_800132CC();
    f32 v[3];
    u8 sp18[16];
    u8 sp10[8];
    s32 o;
    f32 *p;
    s32 *q;
    s32 pad[2];

    q = (s32 *)GObj_Create(0, 0, 0x80);
    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, sp18);
    HSD_CObjGetScissor(o, sp10);
    HSD_CObjSetViewportfx4(o, lbl_802009E8, lbl_802009EC, lbl_802009E8, lbl_802009F0);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_802009E8;
    p[1] = lbl_802009F4;
    p[2] = lbl_802009F8;
    HSD_CObjSetEyePosition(o, p);
    p[0] = lbl_802009E8;
    p[1] = lbl_802009F4;
    p[2] = lbl_802009FC;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, lbl_802009E8);
    HSD_CObjSetNear(o, lbl_80200A00);
    HSD_CObjSetFar(o, lbl_80200A04);
    HSD_CObjSetOrtho(o, lbl_802009E8, lbl_802009F0, lbl_802009E8, lbl_802009EC);
    HSD_CObjSetPerspective(o, lbl_80200A08, lbl_80200A0C);
    {
        s32 oo = o;
        u8 b = lbl_8020000B;
        fn_801631CC(q, b, oo);
    }
    GObj_SetupGXLinkMax(q, fn_800132CC, 0xA);
    q[9] = 0x40100401;
    q[8] = 0;
}

void fn_800564D4(void) {
    M2C_UNK HSD_GObjFree();
    u32 fn_8016317C(M2C_UNK);
    if (fn_8016317C(0) != 0U) {
        HSD_GObjFree();
    }
}

void fn_80056504(void *arg0) {
    s32 pad[2];
    s32 h2;
    s32 h;
    s32 i;
    s32 r;
    s32 s;
    if (arg0 != 0) {
        for (i = 0;; i++) {
            r = fn_8001345C(arg0, i, 0);
            if (r == 0) break;
            h = GObj_Create(0x6000, 10, 0x80);
            fn_801631CC(h, lbl_8020000A, r);
            GObj_SetupGXLink(h, (void *)fn_800135B4, 0, 0x80);
        }
    } else {
        h2 = GObj_Create(0x6000, 10, 0x80);
        s = HSD_LObjLoadDesc(lbl_80180AFC);
        fn_801631CC(h2, lbl_8020000A, s);
        GObj_SetupGXLink(h2, (void *)fn_800135B4, 0, 0x80);
    }
}

void fn_800565DC(void) {
    M2C_UNK fn_8001356C();
    fn_8001356C();
}

void fn_800565FC(char *a) {
    *(s32 *)(a + 0x148) = 0;
    *(s32 *)(a + 0x14c) = 0;
    *(s32 *)(a + 0x150) = ((s32 *)&lbl_801AAFF8)[0x12];
    *(s32 *)(a + 0x158) = 0;
    *(s32 *)(a + 0x154) = 0;
    *(s32 *)(a + 0x168) = 0;
    *(s32 *)(a + 0x164) = 0;
    *(s32 *)(a + 0x160) = 0;
    *(s32 *)(a + 0x15c) = 0;
    *(s32 *)(a + 0x170) = 0;
    *(s32 *)(a + 0x16c) = 0;
    *(s32 *)(a + 0x178) = 0;
    *(s32 *)(a + 0x174) = 0;
    *(s32 *)(a + 0x180) = 0;
    *(s32 *)(a + 0x17c) = 0;
}

void fn_8005664C(u8 *arg0) {
    extern s16 lbl_801AA12C[];
    extern s32 lbl_801AC170[];
    extern f32 *lbl_801FF46C;
    extern f32 lbl_802009E8, lbl_80200A10, lbl_80200A14, lbl_80200A18, lbl_80200A1C, lbl_80200A20, lbl_80200A24, lbl_80200A28, lbl_80200A2C, lbl_80200A30, lbl_80200A34, lbl_80200A38, lbl_80200A3C, lbl_80200A40, lbl_80200A44, lbl_80200A48, lbl_80200A4C, lbl_80200A50, lbl_80200A54, lbl_80200A58, lbl_80200A5C, lbl_80200A60, lbl_80200A64, lbl_80200A68, lbl_80200A6C, lbl_80200A70, lbl_80200A74, lbl_80200A78, lbl_80200A7C, lbl_80200A80, lbl_80200A84;
    u32 *fl = (u32 *)lbl_801AA12C;
    s32 n = 0;
    s32 i;
    for (i = 0; i < 18; i++) {
        u32 *p = (u32 *)(*(u8 **)(arg0 + 0x18) + i * 4);
        u32 v = *p;
        s32 t = v & 0xFF;
        if (t == 4) {
            if (fl[9] & 8) { *p = v & ~0x1000; n++; *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x24) &= ~0x1000; }
            else { *p = v | 0x1000; *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x24) |= 0x1000; }
        } else if (t == 7) {
            if (fl[9] & 4) { *p = v & ~0x1000; n++; *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x20) &= ~0x1000; }
            else { *p = v | 0x1000; *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x20) |= 0x1000; }
        } else if (t == 15) {
            if (fl[9] & 2) { *p = v & ~0x1000; n++; *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x28) &= ~0x1000; }
            else { *p = v | 0x1000; *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x28) |= 0x1000; }
        } else if (t == 9) {
            if (fl[9] & 1) { *p = v & ~0x1000; n++; }
            else { *p = v | 0x1000; }
        } else if (t != 5) {
            if (!(v & 0x1000)) n++;
        }
    }
    if (n < 0x11) {
        n++;
        *(u32 *)(*(u8 **)(arg0 + 0x18) + 0x48) &= ~0x1000;
    } else {
        *(u32 *)(*(u8 **)(arg0 + 0x18) + 0x48) |= 0x1000;
    }
    {
        f32 *a = (f32 *)((u8 *)lbl_801AC170 + 0x160);
        f32 *b = (f32 *)((u8 *)lbl_801AC170 + 0x244);
        f32 *c = (f32 *)((u8 *)lbl_801AC170 + 0x328);
        f32 *d = (f32 *)((u8 *)lbl_801AC170 + 0x40C);
        f64 s58 = lbl_80200A64, s20 = lbl_80200A68, s28 = lbl_80200A6C, s30 = lbl_80200A70, s38 = lbl_80200A74, s40 = lbl_80200A7C, s48 = lbl_80200A80, s50 = lbl_80200A84;
        for (i = 0; i < n; i++) {
            f32 t = (lbl_80200A10 / (f32)n) * (f32)i;
            f32 t1 = lbl_80200A1C + t;
            f32 t2 = lbl_80200A24 + t;
            f32 t3 = lbl_80200A2C + t;
            f32 *r9 = (f32 *)((u8 *)lbl_801FF46C + ((((s32)(lbl_80200A18 * t1)) + 2) & 0xFFFC));
            f32 *r12 = (f32 *)((u8 *)lbl_801FF46C + ((((s32)(lbl_80200A18 * t2)) + 2) & 0xFFFC));
            f32 *r10 = (f32 *)((u8 *)lbl_801FF46C + ((((s32)(lbl_80200A18 * t3)) + 2) & 0xFFFC));
            f32 *r11 = (f32 *)((u8 *)lbl_801FF46C + (((((s32)((s32)(lbl_80200A18 * (lbl_80200A38 + t1)) + 2) >> 2) + 0x1000) * 4) & 0xFFFC));
            f32 *r26 = (f32 *)((u8 *)lbl_801FF46C + (((((s32)((s32)(lbl_80200A18 * (lbl_80200A38 + t2)) + 2) >> 2) + 0x1000) * 4) & 0xFFFC));
            f32 *r27 = (f32 *)((u8 *)lbl_801FF46C + (((((s32)((s32)(lbl_80200A18 * (lbl_80200A38 + t3)) + 2) >> 2) + 0x1000) * 4) & 0xFFFC));
            s32 q = (s32)((s32)(lbl_80200A18 * t) + 2) >> 2;
            f32 *r25 = (f32 *)((u8 *)lbl_801FF46C + ((q * 4) & 0xFFFC));
            f32 *r28 = (f32 *)((u8 *)lbl_801FF46C + (((q + 0x1000) * 4) & 0xFFFC));
            a[0] = lbl_80200A14 * *r9;
            a[1] = lbl_80200A20 * *r12;
            a[2] = lbl_80200A28 * *r10;
            a[0] = a[0] + -((lbl_80200A34 * *r11) - lbl_80200A30);
            a[1] = a[1] + -((lbl_80200A40 * *r26) - lbl_80200A3C);
            a[2] = a[2] + lbl_80200A44;
            a += 3;
            b[0] = lbl_80200A48 * *r9;
            b[1] = lbl_802009E8;
            b[2] = lbl_80200A4C * *r10;
            b[0] = b[0] + lbl_80200A50;
            b[1] = b[1] + (lbl_80200A54 - *r28);
            b[2] = b[2] + -((lbl_80200A40 * *r27) - lbl_80200A58);
            b += 3;
            c[0] = lbl_80200A5C * *r9;
            c[1] = lbl_80200A60 * *r12;
            c[2] = (f32)s58 * *r10;
            c[0] = c[0] + -(((f32)s20 * *r11) - lbl_80200A30);
            c[1] = c[1] + -(((f32)s28 * *r26) - lbl_80200A3C);
            c[2] = c[2] + -(((f32)s30 * *r27) - lbl_80200A44);
            c += 3;
            d[0] = (f32)s38 * *r9;
            d[1] = lbl_80200A78 * *r25;
            d[2] = (f32)s40 * *r10;
            d[0] = d[0] + -((lbl_80200A78 * *r11) - lbl_80200A50);
            d[1] = d[1] + -(((f32)s48 * *r28) - lbl_80200A54);
            d[2] = d[2] + -(((f32)s50 * *r27) - lbl_80200A58);
            d += 3;
        }
    }
    {
        s32 half = n / 2;
        s32 step = 200 / half;
        u32 *o = (u32 *)((u8 *)lbl_801AC170 + 0x4F0);
        s32 k = 0, j;
        for (j = 0; j < n; j++) {
            u32 m = step * k;
            o[j] = ~((m << 8) | (m << 16) | (m << 24));
            if (j < half) k++; else k--;
        }
    }
}

int fn_80056C90(int param_1, int *param_2)
{
    return 0;
}

s32 fn_80057A80(void *a0, void *a1, s32 arg2, s32 arg3) {
    typedef struct O {
        u8 p0[4];
        u32 f4;
        u32 f8;
        u8 p1[0x24 - 0xC];
        s32 f24;
        s32 f28;
        u8 p2[0x4C - 0x2C];
        s32 f4C;
        u8 p3[0x5C - 0x50];
        s32 f5C;
        s32 f60;
        s32 f64;
        u8 p4[0xE9 - 0x68];
        u8 fE9;
        u8 fEA;
        u8 p5[0x108 - 0xEB];
        f32 f108;
        f32 f10C;
        f32 f110;
        u8 p6[0x128 - 0x114];
        u32 f128;
    } O;
    typedef struct P {
        O *a[19];
        O *b[19];
        u8 p0[0xBC - 0x98];
        O *d[10];
        u8 p1[0x148 - 0xE4];
        u32 flags;
        u8 p2[0x154 - 0x14C];
        s32 s154;
        s32 s158;
        s32 s15C;
        s32 s160;
        u8 p3[0x16C - 0x164];
        s32 s16C;
        s32 s170;
    } P;
    typedef struct A {
        u8 p0[0x18];
        s32 *tbl;
        u8 p1[0x58 - 0x1C];
        s32 x58[8];
        s32 x78[8];
    } A;
    typedef struct V {
        f32 a, b, c;
    } V;
    A *arg0 = a0;
    P *arg1 = a1;
    extern s32 lbl_801AC170[];
    s32 *g = lbl_801AC170;
    u8 *gb = (u8 *)lbl_80178B48;
    V *tab;
    s32 r5, k, n, idx;
    O *o, *pl;
    u8 *e;
    if (arg1->flags & 1) {
        tab = (V *)((u8 *)g + 0x244);
    } else {
        tab = (V *)((u8 *)g + 0x160);
    }
    if (arg2 == arg1->s154) {
        r5 = arg0->x58[arg2];
        if (arg0->tbl[r5] == 0) {
            arg1->flags = arg1->flags | 0x10;
        } else {
            arg1->flags = arg1->flags & ~0x10;
        }
        if (arg0->tbl[r5] == 0x12) {
            arg1->flags = arg1->flags | 0x04000000;
        } else if (arg1->flags & 0x04000000) {
            o = arg1->a[18];
            o->f128 = 0x1111;
            o->f5C = -1;
            o->f8 = o->f8 & ~4;
            arg1->flags = arg1->flags & ~0x04000000;
        }
        if (arg1->flags & 1) {
            n = 0;
            for (k = 0; k < 0x13; k++) {
                idx = r5 + k;
                if (idx >= 0x13) idx -= 0x13;
                if (arg0->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    pl = arg1->a[idx];
                    if (arg1->flags & 1) {
                        pl->f108 = tab[n].a;
                    } else {
                        pl->f108 = -tab[n].a;
                    }
                    pl->f10C = tab[n].b;
                    pl->f110 = tab[n].c;
                    pl->f60 = g[0x4F0 / 4 + n];
                    pl->f28 = 10;
                    pl->f24 = 10;
                    pl->f8 = pl->f8 | 0x1004;
                }
                n++;
            }
        } else {
            n = 0;
            for (k = 0; k < 0x13; k++) {
                idx = r5 - k;
                if (idx < 0) idx += 0x13;
                if (arg0->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    pl = arg1->a[idx];
                    if (arg1->flags & 1) {
                        pl->f108 = tab[n].a;
                    } else {
                        pl->f108 = -tab[n].a;
                    }
                    pl->f10C = tab[n].b;
                    pl->f110 = tab[n].c;
                    pl->f60 = g[0x4F0 / 4 + n];
                    pl->f28 = 10;
                    pl->f24 = 10;
                    pl->f8 = pl->f8 | 0x1004;
                }
                n++;
            }
        }
        e = gb + r5;
        o = arg1->d[0];
        o->fE9 = e[0x28];
        o->fEA = e[0x28];
        if (r5 == 0x12) {
            o->f4 = o->f4 | 0x10000;
        } else {
            o->f4 = o->f4 & ~0x10000;
        }
        if (!(arg1->flags & 0x10)) {
            (*(O **)((u8 *)arg1 + arg0->x78[arg2] * 4 + 0xC4))->fE9 = (gb + r5)[0x14];
        }
        o = ((O **)((u8 *)&lbl_801AAFF8 + 0x668))[arg2];
        if (o != 0) {
            o->f128 = o->f128 | 2;
        }
        if (arg3 & 0x40001) {
            arg1->flags = arg1->flags | 0x40000;
        } else if (arg3 & 0x80002) {
            arg1->flags = arg1->flags | 0x80000;
        }
        arg1->s15C = 0x32;
        arg1->s16C = 10;
    } else if (arg2 == arg1->s158) {
        r5 = arg0->x58[arg2];
        if (arg0->tbl[r5] == 0) {
            arg1->flags = arg1->flags | 0x20;
        } else {
            arg1->flags = arg1->flags & ~0x20;
        }
        if (arg0->tbl[r5] == 0x12) {
            arg1->flags = arg1->flags | 0x08000000;
        } else if (arg1->flags & 0x08000000) {
            o = arg1->b[18];
            o->f128 = 0x1111;
            o->f5C = -1;
            o->f8 = o->f8 & ~4;
            arg1->flags = arg1->flags & ~0x08000000;
        }
        if (arg1->flags & 1) {
            n = 0;
            for (k = 0; k < 0x13; k++) {
                idx = r5 + k;
                if (idx >= 0x13) idx -= 0x13;
                if (arg0->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    pl = arg1->b[idx];
                    if (arg1->flags & 1) {
                        pl->f108 = -tab[n].a;
                    } else {
                        pl->f108 = tab[n].a;
                    }
                    pl->f10C = tab[n].b;
                    pl->f110 = tab[n].c;
                    pl->f60 = g[0x4F0 / 4 + n];
                    pl->f28 = 10;
                    pl->f24 = 10;
                    pl->f8 = pl->f8 | 0x1004;
                }
                n++;
            }
        } else {
            n = 0;
            for (k = 0; k < 0x13; k++) {
                idx = r5 - k;
                if (idx < 0) idx += 0x13;
                if (arg0->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    pl = arg1->b[idx];
                    if (arg1->flags & 1) {
                        pl->f108 = -tab[n].a;
                    } else {
                        pl->f108 = tab[n].a;
                    }
                    pl->f10C = tab[n].b;
                    pl->f110 = tab[n].c;
                    pl->f60 = g[0x4F0 / 4 + n];
                    pl->f28 = 10;
                    pl->f24 = 10;
                    pl->f8 = pl->f8 | 0x1004;
                }
                n++;
            }
        }
        o = arg1->d[1];
        if (arg1->flags & 0x20) {
            o->fE9 = 0x11;
            o->fEA = 0x11;
            o->f64 = 0x100;
            o->f4C = 0x01800000;
        } else {
            e = gb + r5;
            o->fE9 = e[0];
            o->fEA = e[0];
            o->f64 = -0x100;
            o->f4C = 0x02800000;
        }
        if (r5 == 0x12) {
            o->f4 = o->f4 | 0x10000;
        } else {
            o->f4 = o->f4 & ~0x10000;
        }
        if (!(arg1->flags & 0x20)) {
            (*(O **)((u8 *)arg1 + arg0->x78[arg2] * 4 + 0xD8))->fE9 = (gb + r5)[0x14];
        }
        o = ((O **)((u8 *)&lbl_801AAFF8 + 0x668))[arg2];
        if (o != 0) {
            o->f128 = o->f128 | 2;
        }
        if (arg3 & 0x40001) {
            arg1->flags = arg1->flags | 0x100000;
        } else if (arg3 & 0x80002) {
            arg1->flags = arg1->flags | 0x200000;
        }
        arg1->s160 = 0x32;
        arg1->s170 = 10;
    }
    *(s32 *)(lbl_801A8D78 + 0x60) = 1;
    fn_800083E8(0x40000);
    return 0;
}

void fn_80058130(void *arg0, void *arg1, s32 arg2) {
}

void fn_80058DC4(void *a, void *b, s32 c) {
}

s32 fn_80059DF4(void *a0, void *a1) {
    extern void fn_80054CF8(void *, void *, s32);
    extern s32 lbl_80180CA8[];
    extern s32 lbl_80180D34[];
    s32 pad[4];
    s32 i;
    u8 *t;
    s32 *arg1 = a1;
    u8 *base = (u8 *)lbl_80178B48;

    if (arg1[0x148 / 4] & 1) {
        t = (u8 *)arg1[0xF4 / 4];
        t[0xE9] = base[((s32 *)a0)[9] + 0x16C];
        t[0xEA] = base[((s32 *)a0)[9] + 0x16C];
        *(s32 *)(t + 0x4C) = 0x01400000;
        *(s32 *)(t + 0x54) = 0xA00000;
        t = (u8 *)arg1[0xF8 / 4];
        t[0xE9] = base[((s32 *)a0)[9] + 0x16C];
        t[0xEA] = base[((s32 *)a0)[9] + 0x16C];
        *(s32 *)(t + 0x4C) = 0x03C00000;
        *(s32 *)(t + 0x54) = 0xA00000;
    } else {
        ((s32 *)a0)[9] = 0;
    }
    *(s32 *)((u8 *)arg1[0x140 / 4] + 0xDC) = lbl_80180CA8[((s32 *)a0)[9]];
    *(s32 *)((u8 *)arg1[0x144 / 4] + 0xDC) = lbl_80180D34[((s32 *)a0)[0x34 / 4]];
    for (i = 0; i < 5; i++) {
        fn_80054CF8(a0, arg1, i + 0xA);
    }
    arg1[0x164 / 4] = 0x28;
    *(s32 *)(lbl_801A8D78 + 0x60) = 5;
    fn_800083E8(0x40000);
    return 0;
}

extern s32 fn_80054C10(void *, s32);
s32 fn_80059F38(void *unused, u8 *arg0) {
    u8 *p = arg0;
    s32 i;
    for (i = 0; i < 5; i++) {
        if (fn_80054C10(arg0, i) != 0) {
            u32 col = (i == *(s32 *)(arg0 + 0x14C)) ? 0xFF8020FF : 0x808080FF;
            u8 *o = *(u8 **)(p + 0x110);
            *(u32 *)(o + 0x60) = col;
            *(s32 *)(o + 0x28) = 4;
            *(u32 *)(o + 8) |= 4;
        }
        p += 4;
    }
    if (*(s32 *)(arg0 + 0x14C) != 0) {
        u8 *a, *b;
        s32 k, n, base;
        if (*(u32 *)(arg0 + 0x148) & 1) {
            n = *(s32 *)(arg0 + 0x14C) + 1;
            base = 0x12C;
            k = 0;
        } else {
            n = *(s32 *)(arg0 + 0x14C);
            base = 0xC2;
            k = 8;
        }
        a = *(u8 **)(arg0 + 0x130);
        *(u32 *)(a + 0x54) = (s32)(((*(s32 *)(a + 0x6C) * n - 0xC) + k * n) + base) << 16;
        *(u32 *)(a + 4) &= 0xFFFEFFFF;
        b = *(u8 **)(arg0 + 0x134);
        *(u32 *)(b + 0x54) = (s32)(((*(s32 *)(b + 0x6C) * n - 0xC) + k * n) + base) << 16;
        *(u32 *)(b + 4) &= 0xFFFEFFFF;
    } else {
        *(u32 *)(*(u8 **)(arg0 + 0x130) + 4) |= 0x10000;
        *(u32 *)(*(u8 **)(arg0 + 0x134) + 4) |= 0x10000;
    }
    *(s32 *)(arg0 + 0x164) = 4;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xA;
    fn_800083E8(0x40000);
    return 0;
}

int fn_8005A0A0(A5A0A0* arg0, B5A0A0* arg1, int arg2) {
    int sp1C[2];
    int sp14[2];
    Sub5A0A0* a;
    Sub5A0A0* b;
    int *p, *q;
    p = sp1C;
    q = sp14;
    p[0] = lbl_80200B10;
    p[1] = lbl_80200B14;
    q[0] = lbl_80200B18;
    q[1] = lbl_80200B1C;
    if (arg1->unk148 & 0x2000) {
        p[0] = 2;
        p[1] = 1;
        arg1->unk148 &= ~0x2000;
    } else {
        arg1->unk148 |= 0x2000;
    }
    if (arg2 == 1) {
        q[0] = -0x140;
        q[1] = 0x140;
    }
    a = arg1->unk140;
    a->unk5C = 0;
    a->unk60 = -1;
    a->unkDC = lbl_80180CA8[arg0->unk24];
    a->unk28 = 0x14;
    a->unk8 |= 4;
    a = arg1->unkF0[sp1C[0]];
    a->unk4C = 0x1400000;
    a->unk54 = 0xA00000;
    a->unk50 = (sp14[0] + 0x140) << 16;
    a->unk58 = 0xA00000;
    a->unk24 = 0x14;
    a->unk8 |= 0x2000000;
    b = arg1->unkF0[sp1C[1]];
    b->unkE8 = 4;
    b->unkE9 = lbl_80178CB4[arg0->unk24];
    b->unkEA = lbl_80178CB4[arg0->unk24];
    b->unk4C = (sp14[1] + 0x140) << 16;
    b->unk54 = 0xA00000;
    b->unk50 = 0x1400000;
    b->unk58 = 0xA00000;
    b->unk24 = 0x14;
    b->unk8 |= 0x2000000;
    arg1->unk164 = 0x14;
    ((struct G801A8D78*)lbl_801A8D78)->unk60 = 6;
    fn_800083E8(0x40000);
    return 0;
}

extern u8 lbl_80178B5C[];
s32 fn_8005A23C(A23CSel *arg0, A23CObj *arg1) {
    s32 pad[2];
    s32 skip;
    s32 i;
    s32 target;
    s32 v;
    s32 t;

    if (arg1->flags & 0x10) {
        target = ((arg0->count - 1) * (s32)(u16)HSD_Rand()) / 65536 + 1;
        skip = 0;
        i = 0;
        while (1) {
            if (i >= arg0->count) {
                i = 0;
            }
            v = arg0->list[i];
            t = v & 0xFF;
            if (t != 0 && !(v & 0x1000) && t != 0x12) {
                if (!A23C_has0(arg0, i)) {
                    if (skip == target) {
                        arg1->s0[*(s32 *)((u8 *)arg0 + 0x78)]->unkE9 = lbl_80178B5C[i];
                        break;
                    }
                    skip++;
                }
            }
            i++;
        }
    }
    if (arg1->flags & 0x20) {
        target = ((arg0->count - 1) * (s32)(u16)HSD_Rand()) / 65536 + 1;
        skip = 0;
        i = 0;
        while (1) {
            if (i >= arg0->count) {
                i = 0;
            }
            v = arg0->list[i];
            if ((v & 0xFF) != 0 && !(v & 0x1000)) {
                if (!A23C_has1(arg0, i)) {
                    if (skip == target) {
                        arg1->s1[*(s32 *)((u8 *)arg0 + 0x7C)]->unkE9 = lbl_80178B5C[i];
                        break;
                    }
                    skip++;
                }
            }
            i++;
        }
    }
    *(s32 *)(lbl_801A8D78 + 0x60) = 9;
    fn_800083E8(0x40000);
    return 0;
}

extern s32 lbl_80200B28, lbl_80200B2C;
extern s32 lbl_801FF570;
extern u8 lbl_80200B20;
s32 fn_8005A43C(void *unused, char *arg) {
    s32 mask[2];
    s32 i;
    u32 *pad;
    s32 *a = (s32 *)arg;
    mask[0] = lbl_80200B28;
    mask[1] = lbl_80200B2C;
    pad = (u32 *)lbl_801AA12C;
    for (i = 0; i < 2; i++) {
        if (a[0x148 / 4] & mask[i]) {
            switch (a[0x174 / 4 + i]) {
            case 0: {
                char *o = *(char **)(arg + i * 0x4C + 0x48);
                *(s32 *)(o + 0x60) = -0xF0;
                *(s32 *)(o + 0x28) = 0x1E;
                *(u32 *)(o + 8) |= 4;
                a[0x174 / 4 + i]++;
                break;
            }
            case 1: {
                char *o = *(char **)(arg + i * 0x4C + 0x48);
                if (!(*(u32 *)(o + 8) & 4)) {
                    do {
                        a[0x17C / 4 + i] += 1;
                        if (a[0x17C / 4 + i] >= 4) a[0x17C / 4 + i] = 0;
                        switch (a[0x17C / 4 + i]) {
                        case 0: if (pad[9] & 4) continue; break;
                        case 1: if (pad[9] & 8) continue; break;
                        case 2: if (pad[9] & 1) continue; break;
                        case 3: if (pad[9] & 2) continue; break;
                        case 4: if (pad[9] & 0x10) continue; break;
                        }
                        break;
                    } while (1);
                    {
                        long c = (&lbl_80200B20)[a[0x17C / 4 + i]];
                        *(u32 *)(o + 0x128) = c | (c << 8);
                    }
                    *(s32 *)(o + 0x60) = -1;
                    *(s32 *)(o + 0x28) = 0x1E;
                    *(u32 *)(o + 8) |= 4;
                    a[0x174 / 4 + i]++;
                }
                break;
            }
            case 2: {
                char *o = *(char **)(arg + i * 0x4C + 0x48);
                if (!(*(u32 *)(o + 8) & 4)) {
                    (&lbl_801FF570)[i] = 10;
                    a[0x174 / 4 + i] = 3;
                }
                break;
            }
            case 3:
                if ((&lbl_801FF570)[i] == 0) a[0x174 / 4 + i] = 0;
                else (&lbl_801FF570)[i] = (&lbl_801FF570)[i] - 1;
                break;
            }
        }
    }
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xC;
    fn_800083E8(0x40000);
    return 0;
}

s32 fn_8005A654(void) {
    s32 h;
    s32 pad[2];
    if (lbl_801AAFF8.f10 != 1) {
        fn_8000CAD4(0x2000);
        h = fn_8000E06C(lbl_80180D48, 0);
        lbl_801FF578 = fn_8001A3C4((s32)lbl_80180D5C, 0x800);
        fn_800A5AC4(lbl_801FF578, 0x6e);
        fn_8000E338(h);
        fn_8000CAD4(0);
    }
    return 0;
}

s32 fn_8005A6E0(void *arg0) {
    M2C_UNK fn_8005A768();
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    fn_8005A768();
    return 0;
}

s32 fn_8005A718(void) {
    return 0;
}

s32 fn_8005A720(void) {
    return 0;
}

s32 fn_8005A728(void) {
    if (lbl_801AAFF8.f10 != 1) {
        fn_8000EC4C(lbl_801FF578, 8);
    }
    return 0;
}

s32 fn_8005A768(void *arg0) {
    *(s32 *)((char *)arg0 + 0xC) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    fn_800083E8(0x20000);
    return 0;
}
