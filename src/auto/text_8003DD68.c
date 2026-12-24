/* 0x8003DD68-0x800415EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct E800410A0 { s16 w[6]; } E800410A0;
typedef struct C800410A0 { u8 pad0[0x10]; s16 f10; u8 pad1[0x22]; s16 idx; u8 pad2[0x18]; s32 f50; u8 pad3[0x58]; E800410A0 e[1]; } C800410A0;
extern u32 HSD_Rand();

#define FN_CP(d, s, n) do { u32 _n = (n); void *_s = (s); memcpy((d), _s, _n); } while (0)

typedef struct FnSub30 { char pad0[0x18]; void *unk18; } FnSub30;
typedef struct FnObj {
    char pad0[0x20]; u32 unk20; char pad24[0xC]; FnSub30 *unk30;
    char pad34[0x48 - 0x34]; void *unk48;
    char pad4C[4]; void *unk50;
    char pad54[0x78 - 0x54]; void *unk78;
    char pad7C[4]; void *unk80;
    char pad84[0xD8 - 0x84]; void *unkD8;
    char padDC[4]; void *unkE0;
    char padE4[0x108 - 0xE4]; void *unk108;
    char pad10C[0x148 - 0x10C]; void *unk148;
    void *unk14C; void *unk150;
} FnObj;
typedef struct FnSub2C { char pad0[0xC]; FnSub30 *unkC; char pad10[0x38 - 0x10]; s32 unk38; void *unk3C; s32 unk40; void *unk44; void *unk48; void *unk4C; } FnSub2C;
typedef struct FnA { char pad0[0x668]; FnObj *unk668; FnObj *unk66C; } FnA;
typedef struct FnEnt { char pad0[4]; s16 unk4; s16 unk6; void *unk8; u32 unkC; void *unk10; void *unk14; void *unk18; u32 unk1C; u32 unk20; u32 unk24; void *unk28; void *unk2C; void *unk30; u32 unk34; u32 unk38; u32 unk3C; void *unk40; char pad44[8]; u32 unk4C; char pad50[8]; void *unk58; u32 unk5C; void *unk60; void *unk64; void *unk68; u32 unk6C; u32 unk70; u32 unk74; void *unk78; void *unk7C; void *unk80; u32 unk84; u32 unk88; u32 unk8C; void *unk90; char pad94[8]; u32 unk9C; char padA0[8]; void *unkA8; u32 unkAC; void *unkB0; void *unkB4; u32 unkB8; u32 unkBC; void *unkC0; void *unkC4; u32 unkC8; u32 unkCC; } FnEnt;
typedef struct FnC { char pad0[0x30]; struct { char pad[0x10]; s32 unk10; } *unk30; } FnC;
typedef struct FnD { char pad0[0x440]; struct { char pad[0x2C]; FnSub2C *unk2C; } *unk440; } FnD;
extern void *memcpy(void *, const void *, unsigned long);
typedef struct S8003F018Sub { u8 pad0[0x18]; void *f18; } S8003F018Sub;
typedef struct S8003F018Src {
    u8 pad0[0x30]; S8003F018Sub *f30; u8 pad34[0x14]; void *f48; u8 pad4c[4]; void *f50;
    u8 pad54[0x24]; void *f78; u8 pad7c[4]; void *f80; u8 pad84[0x54]; void *fd8; u8 padDC[4]; void *fe0;
    u8 pade4[0x64]; void *f148;
} S8003F018Src;
typedef struct S8003F018Dst {
    u32 f0; s16 f4; s16 f6; void *f8; u32 fc; void *f10; void *f14; void *f18; u32 f1c; u32 f20; u32 f24;
    void *f28; void *f2c; void *f30; u32 f34; u32 f38; u32 f3c; void *f40; u8 pad44[8]; u32 f4c;
    u8 pad50[8]; void *f58; u32 f5c; void *f60; void *f64; void *f68; u32 f6c; u32 f70; u32 f74;
    void *f78; void *f7c; void *f80; u32 f84; u32 f88; u32 f8c; void *f90; u8 pad94[8]; u32 f9c;
    u8 padA0[8]; void *fa8; u32 fac; void *fb0; void *fb4; u32 fb8; u32 fbc; void *fc0; void *fc4; u32 fc8; u32 fcc;
} S8003F018Dst;
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

static inline void cp8003F018r(void *dst, void *src, u32 n) {
    memcpy(dst, src, n);
}

#define CPR(n, s, d) cp8003F018r(d, s, n)

#define RW(p, o) (*(u32 *)((u8 *)(p) + (o)))

#define RP(p, o) (*(u8 **)((u8 *)(p) + (o)))

void fn_800415A8(void *);
void fn_800415C4(void *);
void fn_80041500(u8 *);
void fn_8008E238(s32 arg0);
typedef struct { u8 pad0[0x48]; void *p48; u8 pad1[0x2C]; void *p78; u8 pad2[0x2C]; void *pA8; u8 pad3[0x2C]; void *pD8; } FnObjA;
typedef struct { u8 pad0[0x10]; void *p10; void *p14; void *p18; void *p1C; void *p20; void *p24; u8 pad1[0x84]; f32 fAC; } FnObjB;
typedef struct { u8 pad[0xA0]; struct { u32 v, b, c; } ent[1]; } R_8004082C;
typedef struct E40EF0 { s32 a; s16 b[4]; } E40EF0;
typedef struct O40EF0 { u8 pad[0xac]; E40EF0 e[8]; } O40EF0;
extern void fn_80040EF0();
extern void fn_800406B0(void *);
extern void fn_8004082C(void *);
extern void fn_8004097C(void *);
extern void fn_80040BC4();
extern void fn_80040D18(void *);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
typedef struct S8003E6FCSrc {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x24];
    u32 f48;
    u8 pad4C[4];
    u32 f50;
    u8 pad54[0x24];
    u32 f78;
    u8 pad7C[4];
    u32 f80;
    u8 pad84[0x54];
    u32 fd8;
    u8 padDC[4];
    u32 fe0;
    u8 pade4[0x24];
    u32 f108;
    u8 pad10C[0x3C];
    u32 f148;
} S8003E6FCSrc;
typedef struct PadSt { u8 pad0[0x24]; u32 f24; u8 pad28[0x18]; } PadSt;
typedef struct PlEnt { u32 flags; s16 f4; s16 f6; s16 f8; s16 fA; } PlEnt;
typedef struct PlSt { u8 pad0[4]; s16 f4; u8 pad6[4]; s16 fA; u8 padC[0x10]; u32 f1C; u8 pad20[0x8C]; PlEnt ent[16]; s32 f16C; } PlSt;
typedef struct GMode { u8 pad0[0x10]; s32 f10; u8 pad14[0x2C]; s32 f40; u8 pad44[0x18]; s32 f5C; u8 pad60[0x14]; s32 f74[16]; u8 padB4[0x5D8]; s32 f68C; } GMode;
typedef struct StageTbl { s16 a[8]; s16 b[8]; s16 c[12]; s16 d[14]; s16 e[16]; s16 f[12]; s16 g[12]; s16 h[12]; s16 i[12]; } StageTbl;
typedef struct PadSys { u8 pad0[0x28]; u32 f28; } PadSys;
void fn_80041014();
extern StageTbl lbl_8017F0A0;
static s16 sTbl_8017F0A0[7] = { 1, 2, 3, 4, 5, 6, 7 };
static s16 sTbl_8017F0B0[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static s16 sTbl_8017F0C0[12] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F0D8[14] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14, 7, 9 };
static s16 sTbl_8017F0F4[16] = { 17, 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14, 7, 9, 15, 4 };
static s16 sTbl_8017F114[11] = { 17, 13, 16, 11, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F12C[11] = { 13, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F144[11] = { 17, 16, 11, 10, 12, 3, 6, 1, 2, 8, 14 };
static s16 sTbl_8017F15C[11] = { 17, 13, 16, 11, 10, 12, 3, 1, 2, 8, 14 };
static s16 sTbl_8017F174[12] = { 3, 4, 5, 7, 1, 2, 3, 10, 17, 16, 11, 8 };
static s16 sTbl_8017F18C[8][16] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8 },
    { 0, 1, 3, 4, 5, 6, 7, 8, 9, 9, 9 },
    { 0, 2, 3, 4, 6, 7, 8, 9, 10, 10, 10 },
    { 0, 2, 4, 6, 7, 8, 9, 10, 11, 11, 11 },
    { 0, 3, 5, 7, 8, 9, 10, 11, 12, 12, 12 },
    { 0, 4, 6, 8, 9, 10, 11, 12, 13, 13, 13 },
    { 3, 6, 8, 9, 10, 11, 12, 14, 15, 15, 15 },
    { 4, 8, 10, 12, 14, 15, 15, 15, 15, 15, 15 },
};
extern void fn_800239C4();
extern void strcpy(void *, u32 *);
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
void fn_800077F8();
int fn_80007870();
void *fn_8000790C(char *heap, s32 size);
s32 fn_80007DA8(void *arg0, s32 arg1);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800085D0();
void fn_80009A48();
extern s32 fn_80007DA8(void *, s32);
extern void fn_800077F8(void *, s32);

struct EOwner;
void fn_80011864(EOwner *p);
s32 fn_80013EFC(void *arg0, f32 arg1);
void fn_8001708C(s32 a0, s32 arg1);
extern u8 lbl_801AA6A0[];
void *memcpy(void *, const void *, unsigned long);
extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA12C[];
void *memcpy(void *, const void *, unsigned long);
extern void fn_800412E4();
extern s32 fn_80024928();
void fn_800239C4();
extern s32 fn_8003DED8(void *, s32);
extern void fn_8003E098();
s32 fn_80024858(void);
s32 fn_80024928(void);
extern u8 lbl_801A8C74[];
extern s32 fn_8003FFA8(s32);
extern s32 fn_8003E2E0(void *);
extern void fn_80041340(s32, s32);
s32 fn_8003FFA8(s32 arg0);
s32 fn_8003FFD4(void);
s32 fn_8003FFD4();
extern void fn_8003FD24(s32, s32);
extern s32 fn_8003FF88(s32);
void fn_80041418(s32, s32);
void fn_8003D3A4(void *p, s32 arg1);
void fn_8003DD68(void *arg0, s32 arg1) {
    extern s32 lbl_801FF538;
    extern u32 lbl_801FE120;
    extern s32 lbl_80178A70[];
    s32 *p = arg0;
    s32 i;
    for (i = 0; i < lbl_801FF538; p += 7, i++) {
        unsigned idx = (i < lbl_801FF538) ? i : lbl_801FF538 - 1;
        p[1] = 0;
        p[2] = 0;
        if (arg1 == 0) {
            p[3] = lbl_80178A70[idx + 0x78 / 4];
        } else {
            p[3] = lbl_80178A70[idx + 0xA0 / 4];
        }
        p[4] = lbl_80178A70[idx];
        p[5] = lbl_80178A70[idx];
        if (arg1 == 0) {
            *(s16 *)&p[6] = lbl_80178A70[idx + 0x28 / 4];
        } else {
            *(s16 *)&p[6] = lbl_80178A70[idx + 0x50 / 4];
        }
        *((s16 *)&p[6] + 1) = 0;
        strcpy(p, &lbl_801FE120);
    }
}

void fn_8003DE6C(s32 arg0) {
    extern s32 lbl_801FF538;
    extern s32 lbl_801FF53C;
    extern void fn_8003DD68(void *, s32);
    lbl_801FF538 = 0xA;
    lbl_801FF53C = 0;
    fn_8003DD68(lbl_801AA6A0 + 0xEC, 0);
    fn_8003DD68(lbl_801AA6A0 + 0x204, 1);
    fn_8003DD68(lbl_801AA6A0 + 0x31C, 0);
    fn_8003DD68(lbl_801AA6A0 + 0x434, 0);
}

s32 fn_8003DED8(void *a0, s32 arg1) {
    typedef struct { s32 w[7]; } E;
    extern u8 lbl_801AA6A0[];
    extern s32 lbl_801FF538;
    extern s32 lbl_801FF53C;
    u8 *arg0 = a0;
    s32 start;
    s32 i;
    s32 end;
    E *e;
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && *(u32 *)((u8 *)lbl_801AA12C + 0x54) != 0) {
        return -1;
    }
    switch (arg1) {
    case 0:
        end = lbl_801FF53C;
        i = end;
        end = lbl_801FF538 + end;
        e = (E *)(lbl_801AA6A0 + 0xEC);
        for (; i < end; i++) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)e[i].w[3]) return i;
        }
        break;
    case 1:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        e = (E *)(lbl_801AA6A0 + 0x204);
        for (; i < end; i++) {
            if (*(s32 *)(arg0 + 0x3C) >= e[i].w[4]) return i;
        }
        break;
    case 2:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        e = (E *)(lbl_801AA6A0 + 0x434);
        for (; i < end; i++) {
            if (*(s32 *)(arg0 + 0x48) >= e[i].w[5]) return i;
        }
        break;
    case 3:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        e = (E *)(lbl_801AA6A0 + 0x31C);
        for (; i < end; i++) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)e[i].w[3]) return i;
        }
        break;
    }
    return -1;
}

void fn_8003E098(s32 idx, u8 *a, u8 *b, s32 kind) {
    typedef struct { s32 w[7]; } Ent1C;
    extern u8 lbl_801AA6A0[];
    extern s32 lbl_801FF538;
    extern s32 lbl_801FF53C;
    GSt *g = &lbl_801AAFF8;
    Ent1C *base;
    Ent1C *e;
    s32 lo;
    s32 n;
    s32 i;
    switch (kind) {
    case 0: base = (Ent1C *)(lbl_801AA6A0 + 0xEC); break;
    case 1: base = (Ent1C *)(lbl_801AA6A0 + 0x204); break;
    case 2: base = (Ent1C *)(lbl_801AA6A0 + 0x434); break;
    case 3: base = (Ent1C *)(lbl_801AA6A0 + 0x31C); break;
    }
    e = base + idx;
    n = lbl_801FF538 + lbl_801FF53C;
    lo = lbl_801FF53C;
    if (idx >= n || idx < lo) return;
    for (i = n - 2; i >= idx; i--) {
        base[i + 1] = base[i];
    }
    ((u8 *)e)[0] = b[0];
    ((u8 *)e)[1] = b[1];
    ((u8 *)e)[2] = b[2];
    ((u8 *)e)[3] = b[3];
    *(s16 *)((u8 *)e + 0x18) = *(s16 *)(a + 0xA);
    *(s32 *)((u8 *)e + 8) = *(s32 *)(a + 0x24);
    *(s16 *)((u8 *)e + 0x1A) = g->f10;
    *(s32 *)((u8 *)e + 0xC) = *(s32 *)(a + 0x58);
    *(s32 *)((u8 *)e + 0x10) = *(s32 *)(a + 0x3C);
    *(s32 *)((u8 *)e + 0x14) = *(s32 *)(a + 0x48);
}

s32 fn_8003E2E0(void *arg0) {
    return 0;
}

void *fn_8003E2E8(s32 arg0, s32 arg1) {
    u8 *p = (u8 *)arg1;
    switch (arg1) {
    case 0:
        p = lbl_801AA6A0 + 0xEC;
        break;
    case 1:
        p = lbl_801AA6A0 + 0x204;
        break;
    case 2:
        p = lbl_801AA6A0 + 0x434;
        break;
    case 3:
        p = lbl_801AA6A0 + 0x31C;
        break;
    }
    return p + arg0 * 0x1C;
}

extern s32 fn_8003E650(s32 *, u32);
void fn_8003E358(s32 *arg0, s32 arg1) {
    extern s32 lbl_801ABBE8[];
    extern char lbl_801A8760[];
    extern s32 *lbl_801FF540[2];
    s32 pad[2];
    s32 z = 0;
    s32 *r;
    s32 i;
    s32 *p = lbl_801ABBE8;
    s32 *q;
    q = p + 0x104;
    q[0] = z;
    q[1] = z;
    q[2] = z;
    q[3] = z;
    q[4] = z;
    q[5] = z;
    q[6] = z;
    q[7] = z;
    q[12] = (s32)arg0;
    if (arg0 != 0) {
        r = fn_80007F88(0x13, fn_8003E650, 8);
        r[0] = 0;
        r[1] = arg1;
        q[9] = arg0[5];
        q[10] = arg0[6];
        q[11] = arg0[7];
        for (i = 0; i < 5; i++) {
            p[0] = 0;
            *(s16 *)(p + 1) = -1;
            p[0x2A] = 0;
            p[0x2C] = 0;
            p[0x2D] = 0;
            p[0x30] = 0;
            p[0x31] = 0;
            p[2] = 0;
            p[0x10] = 0;
            p[0x11] = 0;
            p[0x12] = 0;
            p[4] = 0;
            p[10] = 0;
            p[5] = 0;
            p[0xB] = 0;
            p[6] = 0;
            p[0xC] = 0;
            p[0x16] = 0;
            p[0x24] = 0;
            p[0x25] = 0;
            p[0x26] = 0;
            p[0x18] = 0;
            p[0x1E] = 0;
            p[0x19] = 0;
            p[0x1F] = 0;
            p[0x1A] = 0;
            p[0x20] = 0;
            p += 0x34;
        }
        lbl_801FF540[0] = (s32 *)fn_80007870(lbl_801A8760, 0xE10);
        lbl_801FF540[1] = (s32 *)fn_80007870(lbl_801A8760, 0xE10);
    }
}

void fn_8003E4A0() {
    extern char lbl_801A8760[];
    extern u8 lbl_801ABBE8[];
    extern s32 lbl_801ABFF8[];
    extern s32 lbl_801FF540[2];
    extern void fn_800077F8(void *, s32);
    s32 pad[2];
    s32 i;
    s32 j;
    s32 k;
    u8 *p;
    u8 *q;
    u8 *r;
    lbl_801ABFF8[0] = 0;
    for (i = 0, p = lbl_801ABBE8; i < 5; i++, p += 0xD0) {
        if (*(u32 *)(p + 0xA8) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(p + 0xA8));
        if (*(u32 *)(p + 0xB0) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(p + 0xB0));
        if (*(u32 *)(p + 0xB4) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(p + 0xB4));
        if (*(u32 *)(p + 0xC0) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(p + 0xC0));
        if (*(u32 *)(p + 0xC4) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(p + 0xC4));
        for (j = 0, q = p; j < 2; j++, q += 0x50) {
            if (*(u32 *)(q + 8) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(q + 8));
            if (*(u32 *)(q + 0x40) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(q + 0x40));
            if (*(u32 *)(q + 0x44) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(q + 0x44));
            if (*(u32 *)(q + 0x48) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(q + 0x48));
            for (k = 0, r = q; k < 3; k++, r += 4) {
                if (*(u32 *)(r + 0x10) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(r + 0x10));
                if (*(u32 *)(r + 0x28) != 0) fn_800077F8(lbl_801A8760, *(s32 *)(r + 0x28));
            }
        }
    }
    fn_800077F8(lbl_801A8760, lbl_801FF540[0]);
    fn_800077F8(lbl_801A8760, lbl_801FF540[1]);
}

s32 fn_8003E648(s32 arg0) {
    return 0;
}

extern void fn_8003FA24(s32);
s32 fn_8003E650(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[0]++;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            fn_8003FA24(arg0[1]);
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

void fn_8003E6FC(s32 idx, s32 a, s32 unused, s32 b) {
    extern u32 lbl_801ABBE8[];
    extern u8 lbl_801ABFF8[];
    u32 *e = (u32 *)((u8 *)lbl_801ABBE8 + idx * 0xD0);
    S8003E6FCSrc *p0 = *(S8003E6FCSrc **)((u8 *)&lbl_801AAFF8 + 0x668);
    S8003E6FCSrc *p1 = *(S8003E6FCSrc **)((u8 *)&lbl_801AAFF8 + 0x66c);
    u8 *q = *(u8 **)(*(u8 **)(lbl_801ABFF8 + 0x30) + 0x2c);
    u8 pad[8];
    e[0] = b;
    *(s16 *)((u8 *)e + 4) = a;
    *(s16 *)((u8 *)e + 6) = *(s32 *)(*(u8 **)(lbl_801ABFF8 + 0x30) + 0x10);
    CPR(e[3], *(void **)(*(u8 **)((u8 *)p0 + 0x30) + 0x18), (void *)e[2]);
    if ((p0->f20 & 0xF) == 0) {
        CPR(e[7], (void *)p0->f48, (void *)e[4]);
        CPR(e[13], (void *)p0->f50, (void *)e[10]);
    } else if (p0->f108 == p0->f48) {
        CPR(e[7], (void *)p0->f48, (void *)e[4]);
        CPR(e[13], (void *)p0->f50, (void *)e[10]);
    } else if (p0->f108 == p0->f78) {
        CPR(e[8], (void *)p0->f78, (void *)e[5]);
        CPR(e[14], (void *)p0->f80, (void *)e[11]);
    } else {
        CPR(e[9], (void *)p0->fd8, (void *)e[6]);
        CPR(e[15], (void *)p0->fe0, (void *)e[12]);
    }
    CPR(e[19], (void *)p0->f148, (void *)e[16]);
    CPR(e[23], *(void **)(*(u8 **)((u8 *)p1 + 0x30) + 0x18), (void *)e[22]);
    if ((p1->f20 & 0xF) == 0) {
        CPR(e[27], (void *)p1->f48, (void *)e[24]);
        CPR(e[33], (void *)p1->f50, (void *)e[30]);
    } else if (p1->f108 == p1->f48) {
        CPR(e[27], (void *)p1->f48, (void *)e[24]);
        CPR(e[33], (void *)p1->f50, (void *)e[30]);
    } else if (p1->f108 == p1->f78) {
        CPR(e[28], (void *)p1->f78, (void *)e[25]);
        CPR(e[34], (void *)p1->f80, (void *)e[31]);
    } else {
        CPR(e[29], (void *)p1->fd8, (void *)e[26]);
        CPR(e[35], (void *)p1->fe0, (void *)e[32]);
    }
    CPR(e[39], (void *)p1->f148, (void *)e[36]);
    if (q != 0) {
        CPR(e[43], *(void **)(*(u8 **)(q + 0xc) + 0x18), (void *)e[42]);
        CPR(e[46], *(void **)(q + 0x3c), (void *)e[44]);
        CPR(e[47], *(void **)(q + 0x44), (void *)e[45]);
        CPR(e[50], *(void **)(q + 0x48), (void *)e[48]);
        CPR(e[51], *(void **)(q + 0x4c), (void *)e[49]);
    }
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void fn_8003E984(FnObjA *a, FnObjA *b, FnObjB *c) {
    fn_8008E238(-1);
    if (a != NULL) {
        if (a->p48 != NULL) fn_80011864(a->p48);
        if (a->p78 != NULL) fn_80011864(a->p78);
        if (a->pA8 != NULL) fn_80011864(a->pA8);
        if (a->pD8 != NULL) fn_80011864(a->pD8);
        fn_8003D3A4(a, 0);
    }
    if (b != NULL) {
        if (b->p48 != NULL) fn_80011864(b->p48);
        if (b->p78 != NULL) fn_80011864(b->p78);
        if (b->pA8 != NULL) fn_80011864(b->pA8);
        if (b->pD8 != NULL) fn_80011864(b->pD8);
        fn_8003D3A4(b, 0);
    }
    if (c != NULL) {
        if (c->p10 != NULL) {
            if (*(u32 *)c->p10 & 0x40) fn_80013EFC(c->p10, c->fAC);
            fn_80011864(c->p10);
        }
        if (c->p14 != NULL) fn_80011864(c->p14);
        if (c->p18 != NULL) fn_80011864(c->p18);
        if (c->p1C != NULL) fn_80011864(c->p1C);
        if (c->p20 != NULL) fn_80011864(c->p20);
        if (c->p24 != NULL) fn_80011864(c->p24);
    }
    fn_8008E238(0);
}

s32 fn_8003EAFC(s32 idx, s32 unused) {
    extern FnEnt lbl_801ABBE8[];
    FnEnt *e = &lbl_801ABBE8[idx];
    FnEnt *tbl = lbl_801ABBE8;
    FnObj *b = ((FnA *)&lbl_801AAFF8)->unk66C;
    FnObj *a = ((FnA *)&lbl_801AAFF8)->unk668;
    FnSub2C *c = ((FnD *)lbl_801ABBE8)->unk440->unk2C;
    FnC *p = (FnC *)((char *)lbl_801ABBE8 + 0x410);

    if (a->unk14C) fn_8001708C((s32)a->unk14C, 0);
    if (a->unk150) fn_8001708C((s32)a->unk150, 0);
    CPR(e->unkC, e->unk8, a->unk30->unk18);
    if ((a->unk20 & 0xF) == 0) {
        CPR(e->unk1C, e->unk10, a->unk48);
        CPR(e->unk34, e->unk28, a->unk50);
        CPR(e->unk20, tbl[3].unk14, a->unk78);
        CPR(e->unk38, tbl[3].unk2C, a->unk80);
        if (a->unkD8 && a->unk48 != a->unkD8) {
            CPR(e->unk24, tbl[3].unk18, a->unkD8);
            CPR(e->unk3C, tbl[3].unk30, a->unkE0);
        }
    } else if (a->unk108 == a->unk48) {
        CPR(e->unk1C, e->unk10, a->unk48);
        CPR(e->unk34, e->unk28, a->unk50);
        CPR(e->unk20, tbl[3].unk14, a->unk78);
        CPR(e->unk38, tbl[3].unk2C, a->unk80);
    } else if (a->unk108 == a->unk78) {
        CPR(e->unk1C, tbl[3].unk10, a->unk48);
        CPR(e->unk34, tbl[3].unk28, a->unk50);
        CPR(e->unk20, e->unk14, a->unk78);
        CPR(e->unk38, e->unk2C, a->unk80);
        if (a->unkD8 && a->unk48 != a->unkD8) {
            CPR(e->unk24, tbl[3].unk18, a->unkD8);
            CPR(e->unk3C, tbl[3].unk30, a->unkE0);
        }
    } else {
        CPR(e->unk1C, tbl[3].unk10, a->unk48);
        CPR(e->unk34, tbl[3].unk28, a->unk50);
        CPR(e->unk20, tbl[3].unk14, a->unk78);
        CPR(e->unk38, tbl[3].unk2C, a->unk80);
        CPR(e->unk24, e->unk18, a->unkD8);
        CPR(e->unk3C, e->unk30, a->unkE0);
    }
    CPR(e->unk4C, e->unk40, a->unk148);
    if (a->unk14C) fn_8001708C((s32)a->unk14C, 1);
    if (a->unk150) fn_8001708C((s32)a->unk150, 1);
    if (b->unk14C) fn_8001708C((s32)b->unk14C, 0);
    if (b->unk150) fn_8001708C((s32)b->unk150, 0);
    CPR(e->unk5C, e->unk58, b->unk30->unk18);
    if ((b->unk20 & 0xF) == 0) {
        CPR(e->unk6C, e->unk60, b->unk48);
        CPR(e->unk84, e->unk78, b->unk50);
        CPR(e->unk70, tbl[3].unk64, b->unk78);
        CPR(e->unk88, tbl[3].unk7C, b->unk80);
        if (b->unkD8 && b->unk48 != b->unkD8) {
            CPR(e->unk74, tbl[3].unk68, b->unkD8);
            CPR(e->unk8C, tbl[3].unk80, b->unkE0);
        }
    } else if (b->unk108 == b->unk48) {
        CPR(e->unk6C, e->unk60, b->unk48);
        CPR(e->unk84, e->unk78, b->unk50);
        CPR(e->unk70, tbl[3].unk64, b->unk78);
        CPR(e->unk88, tbl[3].unk7C, b->unk80);
    } else if (b->unk108 == b->unk78) {
        CPR(e->unk6C, tbl[3].unk60, b->unk48);
        CPR(e->unk84, tbl[3].unk78, b->unk50);
        CPR(e->unk70, e->unk64, b->unk78);
        CPR(e->unk88, e->unk7C, b->unk80);
        if (b->unkD8 && b->unk48 != b->unkD8) {
            CPR(e->unk74, tbl[3].unk68, b->unkD8);
            CPR(e->unk8C, tbl[3].unk80, b->unkE0);
        }
    } else {
        CPR(e->unk6C, tbl[3].unk60, b->unk48);
        CPR(e->unk84, tbl[3].unk78, b->unk50);
        CPR(e->unk70, tbl[3].unk64, b->unk78);
        CPR(e->unk88, tbl[3].unk7C, b->unk80);
        CPR(e->unk74, e->unk68, b->unkD8);
        CPR(e->unk8C, e->unk80, b->unkE0);
    }
    CPR(e->unk9C, e->unk90, b->unk148);
    if (b->unk14C) fn_8001708C((s32)b->unk14C, 1);
    if (b->unk150) fn_8001708C((s32)b->unk150, 1);
    if (c) {
        CPR(e->unkAC, e->unkA8, c->unkC->unk18);
        CPR(e->unkB8, e->unkB0, c->unk3C);
        CPR(e->unkBC, e->unkB4, c->unk44);
        CPR(e->unkC8, e->unkC0, c->unk48);
        CPR(e->unkCC, e->unkC4, c->unk4C);
    }
    fn_8003E984((void *)a, (void *)b, (void *)c);
    p->unk30->unk10 = e->unk6;
    return e->unk4;
}

void fn_8003F018(s32 idx, s32 a, s32 unused, s32 b) {
    extern S8003F018Dst lbl_801ABBE8[];
    extern u8 lbl_801ABFF8[];
    S8003F018Dst *e = &lbl_801ABBE8[idx];
    S8003F018Src *p1 = (S8003F018Src *)RP((u8 *)&lbl_801AAFF8, 0x66c);
    S8003F018Src *p0 = (S8003F018Src *)RP((u8 *)&lbl_801AAFF8, 0x668);
    u8 *q = RP(RP(lbl_801ABFF8, 0x30), 0x2c);
    s32 pad[2];
    e->f0 = b;
    e->f4 = (s16)a;
    e->f6 = (s16)RW(RP(lbl_801ABFF8, 0x30), 0x10);
    FN_CP(e->f8, p0->f30->f18, e->fc);
    FN_CP(e->f10, p0->f48, e->f1c);
    FN_CP(e->f14, p0->f78, e->f20);
    if (p0->fd8 != 0 && p0->fd8 != p0->f48) {
        u32 n = e->f24; memcpy(e->f18, p0->fd8, n);
    }
    FN_CP(e->f28, p0->f50, e->f34);
    FN_CP(e->f2c, p0->f80, e->f38);
    if (p0->fe0 != 0 && p0->fe0 != p0->f50) {
        u32 n = e->f3c; memcpy(e->f30, p0->fe0, n);
    }
    FN_CP(e->f40, p0->f148, e->f4c);
    FN_CP(e->f58, p1->f30->f18, e->f5c);
    FN_CP(e->f60, p1->f48, e->f6c);
    FN_CP(e->f64, p1->f78, e->f70);
    if (p1->fd8 != 0 && p1->fd8 != p1->f48) {
        u32 n = e->f74; memcpy(e->f68, p1->fd8, n);
    }
    FN_CP(e->f78, p1->f50, e->f84);
    FN_CP(e->f7c, p1->f80, e->f88);
    if (p1->fe0 != 0 && p1->fe0 != p1->f50) {
        u32 n = e->f8c; memcpy(e->f80, p1->fe0, n);
    }
    FN_CP(e->f90, p1->f148, e->f9c);
    if (q != 0) {
        FN_CP(e->fa8, RP(RP(q, 0xc), 0x18), e->fac);
        FN_CP(e->fb0, RP(q, 0x3c), e->fb8);
        FN_CP(e->fb4, RP(q, 0x44), e->fbc);
        FN_CP(e->fc0, RP(q, 0x48), e->fc8);
        FN_CP(e->fc4, RP(q, 0x4c), e->fcc);
    }
}

s32 fn_8003F258(s32 arg0, s32 arg1) {
    extern s32 lbl_801ABBE8[];
    FnEnt *e = (FnEnt *)((char *)lbl_801ABBE8 + arg0 * 0xD0);
    FnObj *b = ((FnA *)&lbl_801AAFF8)->unk66C;
    FnObj *a = ((FnA *)&lbl_801AAFF8)->unk668;
    FnSub2C *c = ((FnD *)lbl_801ABBE8)->unk440->unk2C;
    FnC *p = (FnC *)((char *)lbl_801ABBE8 + 0x410);
    if (a->unk14C) fn_8001708C((s32)a->unk14C, 0);
    if (a->unk150) fn_8001708C((s32)a->unk150, 0);
    FN_CP(a->unk30->unk18, e->unk8, e->unkC);
    FN_CP(a->unk48, e->unk10, e->unk1C);
    FN_CP(a->unk78, e->unk14, e->unk20);
    if (a->unkD8 && a->unkD8 != a->unk48) FN_CP(a->unkD8, e->unk18, e->unk24);
    FN_CP(a->unk50, e->unk28, e->unk34);
    FN_CP(a->unk80, e->unk2C, e->unk38);
    if (a->unkE0 && a->unkE0 != a->unk50) FN_CP(a->unkE0, e->unk30, e->unk3C);
    FN_CP(a->unk148, e->unk40, e->unk4C);
    if (a->unk14C) fn_8001708C((s32)a->unk14C, 1);
    if (a->unk150) fn_8001708C((s32)a->unk150, 1);
    if (b->unk14C) fn_8001708C((s32)b->unk14C, 0);
    if (b->unk150) fn_8001708C((s32)b->unk150, 0);
    FN_CP(b->unk30->unk18, e->unk58, e->unk5C);
    FN_CP(b->unk48, e->unk60, e->unk6C);
    FN_CP(b->unk78, e->unk64, e->unk70);
    if (b->unkD8 && b->unkD8 != b->unk48) FN_CP(b->unkD8, e->unk68, e->unk74);
    FN_CP(b->unk50, e->unk78, e->unk84);
    FN_CP(b->unk80, e->unk7C, e->unk88);
    if (b->unkE0 && b->unkE0 != b->unk50) FN_CP(b->unkE0, e->unk80, e->unk8C);
    FN_CP(b->unk148, e->unk90, e->unk9C);
    if (b->unk14C) fn_8001708C((s32)b->unk14C, 1);
    if (b->unk150) fn_8001708C((s32)b->unk150, 1);
    if (c) {
        FN_CP(c->unkC->unk18, e->unkA8, e->unkAC);
        FN_CP(c->unk3C, e->unkB0, e->unkB8);
        FN_CP(c->unk44, e->unkB4, e->unkBC);
        FN_CP(c->unk48, e->unkC0, e->unkC8);
        FN_CP(c->unk4C, e->unkC4, e->unkCC);
    }
    fn_8003E984((void *)a, (void *)b, (void *)c);
    p->unk30->unk10 = e->unk6;
    return e->unk4;
}

s32 fn_8003F524(void) {
    extern FnEnt lbl_801ABBE8[];
    extern u8 lbl_801ABFF8[];
    FnEnt *tbl = lbl_801ABBE8;
    FnEnt *e;
    s32 i;
    u8 *p = *(u8 **)(lbl_801ABFF8 + 0x30);
    FnObj *a = ((FnA *)&lbl_801AAFF8)->unk668;
    FnObj *b = ((FnA *)&lbl_801AAFF8)->unk66C;
    FnSub2C *c = *(FnSub2C **)(p + 0x2C);

    for (i = 0; i < 5; i++) {
        e = &tbl[i];
        e->unk4 = -1;
        if (e->unk8 == NULL) {
            e->unkC = fn_80007DA8(lbl_801A8760, (s32)a->unk30->unk18);
            e->unk8 = fn_8000790C(lbl_801A8760, e->unkC);
        }
        if (e->unk10 == NULL) {
            e->unk1C = fn_80007DA8(lbl_801A8760, (s32)a->unk48);
            e->unk10 = fn_8000790C(lbl_801A8760, e->unk1C);
        }
        if (e->unk14 == NULL) {
            e->unk20 = fn_80007DA8(lbl_801A8760, (s32)a->unk78);
            e->unk14 = fn_8000790C(lbl_801A8760, e->unk20);
        }
        if (e->unk18 == NULL && a->unkD8 != NULL && a->unkD8 != a->unk48) {
            e->unk24 = fn_80007DA8(lbl_801A8760, (s32)a->unkD8);
            e->unk18 = fn_8000790C(lbl_801A8760, e->unk24);
        }
        if (e->unk28 == NULL) {
            e->unk34 = fn_80007DA8(lbl_801A8760, (s32)a->unk50);
            e->unk28 = fn_8000790C(lbl_801A8760, e->unk34);
        }
        if (e->unk2C == NULL) {
            e->unk38 = fn_80007DA8(lbl_801A8760, (s32)a->unk80);
            e->unk2C = fn_8000790C(lbl_801A8760, e->unk38);
        }
        if (e->unk30 == NULL && a->unkE0 != NULL && a->unkE0 != a->unk50) {
            e->unk3C = fn_80007DA8(lbl_801A8760, (s32)a->unkE0);
            e->unk30 = fn_8000790C(lbl_801A8760, e->unk3C);
        }
        if (e->unk40 == NULL) {
            e->unk4C = fn_80007DA8(lbl_801A8760, (s32)a->unk148);
            e->unk40 = fn_8000790C(lbl_801A8760, e->unk4C);
        }
        if (e->unk58 == NULL) {
            e->unk5C = fn_80007DA8(lbl_801A8760, (s32)b->unk30->unk18);
            e->unk58 = fn_8000790C(lbl_801A8760, e->unk5C);
        }
        if (e->unk60 == NULL) {
            e->unk6C = fn_80007DA8(lbl_801A8760, (s32)b->unk48);
            e->unk60 = fn_8000790C(lbl_801A8760, e->unk6C);
        }
        if (e->unk64 == NULL) {
            e->unk70 = fn_80007DA8(lbl_801A8760, (s32)b->unk78);
            e->unk64 = fn_8000790C(lbl_801A8760, e->unk70);
        }
        if (e->unk68 == NULL && b->unkD8 != NULL && b->unkD8 != b->unk48) {
            e->unk74 = fn_80007DA8(lbl_801A8760, (s32)b->unkD8);
            e->unk68 = fn_8000790C(lbl_801A8760, e->unk74);
        }
        if (e->unk78 == NULL) {
            e->unk84 = fn_80007DA8(lbl_801A8760, (s32)b->unk50);
            e->unk78 = fn_8000790C(lbl_801A8760, e->unk84);
        }
        if (e->unk7C == NULL) {
            e->unk88 = fn_80007DA8(lbl_801A8760, (s32)b->unk80);
            e->unk7C = fn_8000790C(lbl_801A8760, e->unk88);
        }
        if (e->unk80 == NULL && b->unkE0 != NULL && b->unkE0 != b->unk50) {
            e->unk8C = fn_80007DA8(lbl_801A8760, (s32)b->unkE0);
            e->unk80 = fn_8000790C(lbl_801A8760, e->unk8C);
        }
        if (e->unk90 == NULL) {
            e->unk9C = fn_80007DA8(lbl_801A8760, (s32)b->unk148);
            e->unk90 = fn_8000790C(lbl_801A8760, e->unk9C);
        }
        if (c != NULL) {
            if (e->unkA8 == NULL) {
                e->unkAC = fn_80007DA8(lbl_801A8760, (s32)c->unkC->unk18);
                e->unkA8 = fn_8000790C(lbl_801A8760, e->unkAC);
            }
            if (e->unkB0 == NULL) {
                e->unkB8 = c->unk38 * 0x10;
                e->unkB0 = fn_8000790C(lbl_801A8760, e->unkB8);
            }
            if (e->unkB4 == NULL) {
                e->unkBC = c->unk40 * 0x34;
                e->unkB4 = fn_8000790C(lbl_801A8760, e->unkBC);
            }
            if (e->unkC0 == NULL) {
                e->unkC8 = fn_80007DA8(lbl_801A8760, (s32)c->unk48);
                e->unkC0 = fn_8000790C(lbl_801A8760, e->unkC8);
            }
            if (e->unkC4 == NULL) {
                e->unkCC = fn_80007DA8(lbl_801A8760, (s32)c->unk4C);
                e->unkC4 = fn_8000790C(lbl_801A8760, e->unkCC);
            }
        }
    }
    return 0;
}

void fn_8003E6FC(s32, s32, s32, s32);
void fn_8003FA24(s32 arg0) {
    extern s32 lbl_801ABFF8[];
    s32 *p = lbl_801ABFF8;
    switch (p[0]) {
    case 0:
        break;
    case 1:
        if (p[4] == 0) {
            fn_8003E6FC(p[1], p[3], 0, 0);
            p[4] = 0x14;
            p[1] = p[1] + 1;
            if (p[1] >= 3) {
                p[1] = 0;
            }
        } else {
            p[4] = p[4] - 1;
        }
        p[3] = p[3] + 1;
        break;
    case 2:
        p[3] = p[3] + 1;
        break;
    case 3:
    case 4:
    case 5:
        p[3] = p[3] + 1;
        break;
    case 6:
        fn_8003E6FC(p[1], p[3], 0, 1);
        p[4] = 0x168;
        p[1] = p[1] + 1;
        if (p[1] >= 3) {
            p[1] = 0;
        }
        p[0] = 1;
        p[3] = p[3] + 1;
        break;
    }
}

u16 fn_8003FB54(s32 a, u16 v) {
    extern s32 lbl_801ABFF8[];
    extern u16 *lbl_801FF540[2];
    s32 *p = lbl_801ABFF8;
    u16 r;
    if (a >= 2) {
        return v;
    }
    switch (p[0]) {
    case 0:
    default:
        return v;
    case 1:
    case 2:
    case 6:
    write:
        if (p[3] >= 0x708) {
            p[3] = 0;
        }
        p[2] = p[3];
        lbl_801FF540[a][p[3]] = v;
        return v;
    case 3:
        if (p[3] >= 0x708) {
            p[3] = 0;
        }
        r = lbl_801FF540[a][p[3]];
        if (p[3] != p[2]) {
            return r;
        }
        p[0] = 4;
    case 4:
        return 0;
    case 5:
        if (p[3] >= 0x708) {
            p[3] = 0;
        }
        r = lbl_801FF540[a][p[3]];
        if (p[3] != p[2]) {
            return r;
        }
        p[0] = 1;
        goto write;
    }
}

void fn_8003FC80(s32 arg0) {
    extern s32 lbl_801ABBE8[];
    extern void fn_8003F018(s32, s32, s32, s32);
    extern void fn_8003F524(s32, void *);
    s32 *p = lbl_801ABBE8 + 0x104;
    s32 a, b;
    p[0] = 2;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    p[3] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    fn_8003F524(0, lbl_801ABBE8);
    a = p[3];
    fn_8003F018(3, a, 0, 0);
}

void fn_8003FCF4(s32 arg0) {
    extern s32 lbl_801ABFF8[];
    lbl_801ABFF8[0] = 1;
}

void fn_8003FD04(s32 arg0) {
    extern s32 lbl_801ABFF8[];
    lbl_801ABFF8[0] = 2;
}

void fn_8003FD14(s32 arg0) {
    extern s32 lbl_801ABFF8[];
    lbl_801ABFF8[0] = 0;
}

void fn_8003FD24(s32 arg0, s32 arg1) {
    extern u8 lbl_801ABBE8[];
    extern void fn_8003F018(s32, s32, s32, s32);
    extern s32 fn_8003EAFC(s32, s32);
    u8 *b = lbl_801ABBE8;
    s32 *g = (s32 *)(b + 0x410);
    g[0] = 3;
    fn_8003F018(4, *(s32 *)(b + 0x41c), 0, 0);
    if (arg0 < 0) {
        g[3] = fn_8003EAFC(3, 0);
        if (g[3] < 0) {
            g[3] = 0x707;
        }
    } else {
        s32 i;
        s32 idx = g[1];
        u8 *p;
        for (i = 0; i < arg0 + 1; i++) {
            idx--;
            if (idx < 0) {
                idx = 2;
            }
        }
        p = b + idx * 0xD0;
        while (idx > 0) {
            if (*(s16 *)(p + 4) >= 0) {
                break;
            }
            p -= 0xD0;
            idx--;
        }
        g[3] = fn_8003EAFC(idx, 0) + 1;
        ((s32 *)g[12])[4]--;
        if (g[3] < 0) {
            g[3] = 0x707;
        }
    }
    fn_80009A48(0);
}

extern s32 fn_8003F258(s32, s32);
extern s32 fn_8003EAFC(s32, s32);
extern u32 HSD_Rand();
extern s16 lbl_8017F0F4[16];
void fn_80040E70();
void fn_8003FE3C(s32 arg0, s32 arg1) {
    extern u8 lbl_801ABBE8[];
    u8 *b = lbl_801ABBE8;
    s32 *g = (s32 *)(b + 0x410);
    g[0] = 3;
    if (arg0 < 0) {
        g[3] = fn_8003EAFC(3, 0);
        if (g[3] < 0) {
            g[3] = 0x707;
        }
    } else {
        s32 i;
        s32 idx = g[1];
        u8 *p;
        for (i = 0; i < arg0 + 1; i++) {
            idx--;
            if (idx < 0) {
                idx = 2;
            }
        }
        p = b + idx * 0xD0;
        while (idx > 0) {
            if (*(s16 *)(p + 4) >= 0) {
                break;
            }
            p -= 0xD0;
            idx--;
        }
        g[3] = fn_8003EAFC(idx, 0) + 1;
        ((s32 *)g[12])[4]--;
        if (g[3] < 0) {
            g[3] = 0x707;
        }
    }
    fn_80009A48(0);
}

void fn_8003FF2C(s32 arg0) {
    extern s32 lbl_801ABFF8[];
    lbl_801ABFF8[0] = 0;
}

void fn_8003FF3C(void) {
    extern s32 lbl_801ABFF8[];
    s32 pad[2];
    lbl_801ABFF8[0] = 0;
    lbl_801ABFF8[3] = fn_8003F258(4, 0);
    fn_80009A48(0);
}

s32 fn_8003FF88(s32 arg0) {
    extern char lbl_801ABFF8[];
    s32 *p = (s32 *)lbl_801ABFF8;
    if (arg0 < 0) {
        return p[0];
    }
    p[0] = arg0;
    return arg0;
}

s32 fn_8003FFA8(s32 arg0) {
    extern char lbl_801ABFF8[];
    s32 *p = (s32 *)lbl_801ABFF8;
    if (arg0 < 0) {
        return p[5];
    }
    p[5] = arg0;
    return arg0;
}

void *fn_8003FFC8(void) {
    extern char lbl_801ABFF8[];
    return lbl_801ABFF8;
}

s32 fn_8003FFD4(void) {
    extern char lbl_801ABBE8[];
    s32 *p = (s32 *)lbl_801ABBE8;
    s32 r = 0;
    if (*p & 1) {
        r = 1;
    }
    if (*(p += 0xd0 / 4) & 1) {
        r = 1;
    }
    if (p[0xd0 / 4] & 1) {
        return 1;
    }
    return r;
}

void fn_80040014(PlSt *a, s32 arg1) {
    GMode *g = (GMode *)&lbl_801AAFF8;
    PadSt *pad;
    s32 i;
    if (g->f10 != 4 && g->f10 != 7 && g->f68C != 0) {
        if (((PadSys *)lbl_801AA12C)->f28 & 1) {
            pad = (PadSt *)lbl_801A8C74;
            if (pad[a->f4].f24 & 0x40) {
                a->f1C &= 0xF;
                a->f1C |= 0x10;
            }
        }
        if (((PadSys *)lbl_801AA12C)->f28 & 2) {
            pad = (PadSt *)lbl_801A8C74;
            if (pad[a->f4].f24 & 0x20) {
                a->f1C &= 0xF;
                a->f1C |= 0x20;
            }
        }
        if (((PadSys *)lbl_801AA12C)->f28 & 4) {
            pad = (PadSt *)lbl_801A8C74;
            if ((pad[a->f4].f24 & 0x40) && (pad[a->f4].f24 & 0x20)) {
                a->f1C &= 0xF;
                a->f1C |= 0x40;
            }
        }
    }
    if (g->f10 == 2) {
        fn_80040E70(sTbl_8017F0A0, 7, 0);
        fn_80040E70(sTbl_8017F0B0, 8, 0);
        switch (a->fA) {
        case 1: case 2: case 12:
            for (i = 0; i < g->f40; i++) {
                if (i == g->f40 - 1) {
                    a->ent[i].f4 = 8;
                } else {
                    a->ent[i].f4 = sTbl_8017F0A0[i];
                }
            }
            break;
        case 7:
            for (i = 0; i < g->f40; i++) {
                if (i == g->f40 - 1) {
                    a->ent[i].f4 = 9;
                } else {
                    a->ent[i].f4 = sTbl_8017F0B0[i];
                }
            }
            break;
        case 4: case 13: case 15:
            for (i = 0; i < g->f40; i++) {
                if (i == g->f40 - 1) {
                    a->ent[i].f4 = 10;
                } else if (i == g->f40 - 2) {
                    a->ent[i].f4 = 8;
                } else {
                    a->ent[i].f4 = sTbl_8017F0A0[i];
                }
            }
            break;
        case 0: case 3: case 5: case 6: case 8: case 9: case 10: case 11: case 14: case 16: case 17:
        default:
            for (i = 0; i < g->f40; i++) {
                if (i == g->f40 - 1) {
                    a->ent[i].f4 = 9;
                } else if (i == g->f40 - 2) {
                    a->ent[i].f4 = 8;
                } else {
                    a->ent[i].f4 = sTbl_8017F0A0[i];
                }
            }
            break;
        }
        fn_80040E70(sTbl_8017F0C0, 12, 0);
        a->f16C = sTbl_8017F0C0[11];
        a->ent[0].flags |= 1;
        a->ent[g->f40 - 2].flags |= 2;
        a->ent[g->f40 - 1].flags |= 6;
        switch (a->fA) {
        case 1:
            fn_80040E70(sTbl_8017F114, 11, 0);
            a->f16C = sTbl_8017F114[10];
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F114[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 10;
            break;
        case 2:
            fn_80040E70(sTbl_8017F12C, 11, 0);
            a->f16C = sTbl_8017F12C[10];
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F12C[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 17;
            break;
        case 3:
            fn_80040E70(sTbl_8017F144, 11, 0);
            a->f16C = sTbl_8017F144[10];
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F144[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 13;
            break;
        case 8:
            fn_80040E70(sTbl_8017F15C, 11, 0);
            a->f16C = sTbl_8017F15C[10];
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F15C[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 6;
            break;
        case 7:
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F0C0[i];
            }
            a->ent[g->f40 - 1].f6 = 4;
            a->ent[g->f40 - 2].flags &= ~2;
            break;
        case 4: case 13: case 15:
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F0C0[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 15;
            break;
        case 9:
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F0C0[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 15;
            break;
        case 0: case 5: case 6: case 10: case 11: case 12: case 14: case 16: case 17:
        default:
            for (i = 0; i < g->f40; i++) {
                a->ent[i].f6 = sTbl_8017F0C0[i];
            }
            a->ent[g->f40 - 2].f6 = 7;
            a->ent[g->f40 - 1].f6 = 4;
            break;
        }
        fn_80041014(arg1);
    }
}

void fn_800406B0(void *arg) {
    u8 *arg0 = arg;
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)&lbl_8017F0A0;
    s16 idx = lbl_801AA12C[2];
    s16 *q;
    s16 *r;
    s32 i;
    if (*(s32 *)(g + 0x40) == 0) {
        *(s32 *)(g + 0x40) = 2;
    } else {
        *(s32 *)(g + 0x40) = 8;
    }
    fn_80040E70(p, 7, 0);
    fn_80040E70(p + 0x10, 12, 0);
    *(s32 *)(arg0 + 0x16C) = p[0x1B];
    q = p + 0x10;
    r = &p[idx << 4] + 0x76;
    for (i = 0; i < *(s32 *)(g + 0x40); i++) {
        u8 *e = arg0 + i * 0xC;
        if (i == *(s32 *)(g + 0x40) - 1) {
            *(s16 *)(e + 0xB0) = 9;
            *(s16 *)(e + 0xB2) = 4;
        } else if (i == *(s32 *)(g + 0x40) - 2) {
            *(s16 *)(e + 0xB0) = 8;
            *(s16 *)(e + 0xB2) = 7;
        } else {
            *(s16 *)(e + 0xB0) = p[i];
            *(s16 *)(e + 0xB2) = q[i];
        }
        *(s16 *)(e + 0xB4) = r[i] << 4;
    }
    *(u32 *)(arg0 + 0xAC) |= 1;
    *(u32 *)(arg0 + *(s32 *)(g + 0x40) * 0xC + 0x94) |= 2;
    *(u32 *)(arg0 + *(s32 *)(g + 0x40) * 0xC + 0xA0) |= 6;
}

void fn_8004082C(void *arg) {
    void fn_80040E70();
    R_8004082C *arg0 = arg;
    s16 *t = (s16 *)&lbl_8017F0A0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    u8 *p;
    s16 *q;
    s32 i;
    u32 k;

    if (g[0x10] == 0) {
        g[0x10] = 2;
    } else {
        g[0x10] = 0x10;
    }
    fn_80040E70(t + 8, 8, 0);
    fn_80040E70(t + 0x1C, 0xE, 0);
    p = (u8 *)arg0;
    q = t + 0x1C;
    for (i = 0; i < g[0x10]; i++) {
        if (i == g[0x10] - 1) {
            *(s16 *)(p + 0xB0) = 0xA;
            *(s16 *)(p + 0xB2) = 0xF;
        } else if (i == g[0x10] - 2) {
            *(s16 *)(p + 0xB0) = 9;
            *(s16 *)(p + 0xB2) = 4;
        } else {
            k = (u32)i % 7;
            *(s16 *)(p + 0xB0) = *(s16 *)((u8 *)(t + k) + 0x10);
            *(s16 *)(p + 0xB2) = *q;
        }
        p += 0xC;
        q++;
    }
    *(u32 *)((u8 *)arg0 + 0xAC) |= 1;
    arg0->ent[g[0x10]].v |= 2;
}

void fn_8004097C(void *arg) {
    typedef struct { u8 pad[0x94]; struct { u32 v; s16 x, y, z, w; } ent[1]; } R;
    R *a = arg;
    s32 *g = (s32 *)&lbl_801AAFF8;
    s16 *base = (s16 *)&lbl_8017F0A0;
    s16 *q;
    s16 *r;
    s16 *r6;
    s32 i;
    s16 *e;
    if (g[0x10] == 0) {
        g[0x10] = 2;
    } else {
        g[0x10] = 10;
    }
    fn_80040E70(base + 8, 8, 0);
    fn_80040E70(base + 0x1C, 14, 0);
    q = base + 8;
    r = base + 0x1C;
    r6 = base + 0x76;
    for (i = 0; i < g[0x10]; i++) {
        if (i == g[0x10] - 1) {
            a->ent[2 + i].x = 10;
            a->ent[2 + i].y = 15;
        } else if (i == g[0x10] - 2) {
            a->ent[2 + i].x = 9;
            a->ent[2 + i].y = 4;
        } else {
            a->ent[2 + i].x = *q;
            a->ent[2 + i].y = *r;
        }
        e = r6;
        a->ent[2 + i].z = (s16)(e[0x40] << 4);
        r6++;
        q++;
        r++;
    }
    a->ent[2].v |= 1;
    a->ent[g[0x10]].v |= 2;
    a->ent[g[0x10] + 1].v |= 6;
}

void fn_80040E70();
void fn_80040AD8(u8 *arg0) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    u32 *w = (u32 *)(arg0 + 0xAC) + *(s16 *)(arg0 + 0x34) * 3;
    s16 *src;
    s32 *dst;
    s32 i;
    if (*w & 4) {
        switch (g[0x5C / 4]) {
        case 3:
            g[0x74 / 4] = 0x10;
            g[0x78 / 4] = 4;
            g[0x7C / 4] = 0xF;
            break;
        default:
            g[0x74 / 4] = 6;
            g[0x78 / 4] = 0xC;
            g[0x7C / 4] = 0x10;
            g[0x80 / 4] = 4;
            g[0x84 / 4] = 0xF;
            break;
        }
    } else {
        src = lbl_8017F0F4;
        fn_80040E70(src, 0x10, 0);
        dst = g;
        for (i = 0; i < g[0x5C / 4]; i++) {
            dst[0x74 / 4] = *src++;
            dst++;
        }
    }
}

void fn_80040AD8();
void fn_80040BC4(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *e;
    s16 *r;
    s16 *q;
    s32 i;
    s16 idx = lbl_801AA12C[2];
    s16 *p = (s16 *)&lbl_8017F0A0;
    u8 *g = (u8 *)&lbl_801AAFF8;
    if (*(s32 *)(g + 0x40) == 0) {
        *(s32 *)(g + 0x40) = 2;
    } else {
        *(s32 *)(g + 0x40) = 9;
    }
    fn_80040E70(p, 7, 0);
    fn_80040E70(p + 0x1C, 0xE, 0);
    q = p + 0x1C;
    r = &p[idx << 4] + 0x76;
    e = arg0;
    for (i = 0; i < *(s32 *)(g + 0x40); i++) {
        if (i == *(s32 *)(g + 0x40) - 1) {
            *(s16 *)(e + 0xB0) = 0xA;
            *(s16 *)(e + 0xB2) = 4;
        } else if (i == *(s32 *)(g + 0x40) - 2) {
            *(s16 *)(e + 0xB0) = 8;
            *(s16 *)(e + 0xB2) = 7;
        } else {
            *(s16 *)(e + 0xB0) = *p;
            *(s16 *)(e + 0xB2) = *q;
        }
        *(s16 *)(e + 0xB4) = *r++ << 4;
        e += 0xC;
        p++;
        q++;
    }
    *(u32 *)(arg0 + 0xAC) |= 1;
    *(u32 *)(arg0 + *(s32 *)(g + 0x40) * 0xC + 0xA0) |= 6;
    fn_80040AD8(arg0, arg1);
}

void fn_80040D18(void *arg) {
    struct { u8 pad0[0xA0]; struct { u32 flags; u32 x; u32 y; } ent[1]; } *a0 = arg;
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p;
    s32 sel;
    s16 *q;
    s16 *q2;
    s16 *r;
    s16 *e;
    s32 i;
    s32 *d;
    sel = lbl_801AA12C[2];
    p = (s16 *)&lbl_8017F0A0;
    if (*(s32 *)(g + 0x40) == 0) {
        *(s32 *)(g + 0x40) = 2;
    } else {
        *(s32 *)(g + 0x40) = 6;
    }
    fn_80040E70(p, 7, 0);
    fn_80040E70(p + 0x10, 12, 0);
    *(s32 *)((u8 *)a0 + 0x16C) = p[0x1B];
    q = p + 0x10;
    e = (s16 *)a0;
    q2 = q;
    r = (s16 *)((u8 *)(p + sel * 16) + 0xEC);
    for (i = 0; i < *(s32 *)(g + 0x40); i++) {
        e[0x58] = *p++;
        e[0x59] = *q2++;
        e[0x5A] = (s16)(*r++ << 4);
        e += 6;
    }
    *(u32 *)((u8 *)a0 + 0xAC) |= 1;
    a0->ent[*(s32 *)(g + 0x40)].flags |= 6;
    d = (s32 *)g;
    for (i = 0; i < *(s32 *)(g + 0x5C); i++) {
        d[0x74 / 4] = *q++;
        d++;
    }
}

extern u32 HSD_Rand();
void fn_80040E70(s16 *arg0, s32 arg1) {
    s16 *p = arg0;
    s32 i;
    s32 pad[2];
    for (i = 0; i < arg1 - 1; i++) {
        s32 r = i + (((s32)HSD_Rand() >> 8) % (arg1 - i));
        s16 t = *p;
        s16 *q = arg0 + r;
        *p = *q;
        p++;
        *q = t;
    }
}

void fn_80040EF0(u8 *arg0) {
    GSt *g = &lbl_801AAFF8;
    O40EF0 *p;
    s32 i;
    s32 j;
    for (i = 0, p = (O40EF0 *)arg0; i < 2; i++, p = (O40EF0 *)((u8 *)p + 0x60)) {
        for (j = 0; j < 8; j++) {
            p->e[j].a = 0;
            p->e[j].b[0] = 0;
            p->e[j].b[1] = 0;
            p->e[j].b[2] = 0;
            p->e[j].b[3] = 0;
        }
    }
    switch (g->f10) {
    case 2: fn_800406B0(arg0); break;
    case 5: fn_8004082C(arg0); break;
    case 6: fn_8004097C(arg0); break;
    case 9: fn_80040BC4(arg0); break;
    case 0: case 1: case 3: case 4: case 7: case 8: case 10: case 11: case 12: case 13:
    default: fn_80040D18(arg0); break;
    }
}

void fn_80041014(void *a, s32 b, s32 c, s32 d, u8 *p) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    if (*(s16 *)(g + 0xAA) == 2) {
        p = g + 0xA4;
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        p = g + 0x214;
    }
    *(s32 *)(g + 0x48) = *(s16 *)(p + 0x34);
    *(u8 **)(g + 0xA0) = p + (*(s16 *)(p + 0x34) % *(s32 *)(g + 0x40)) * 12 + 0xAC;
    *(s32 *)(g + 0x44) = (*(s16 **)(g + 0xA0))[2];
    *(s32 *)(g + 0x30) = (*(s16 **)(g + 0xA0))[3];
    fn_800239C4(a);
}

int fn_800410A0(arg0)
s32 arg0;
{
    extern s32 fn_80024858(void);
    extern s32 fn_80024928(void);
    extern void fn_8004082C(C800410A0 *, s32);
    extern void fn_80040AD8(C800410A0 *, s32);
    extern void fn_800239C4(s32);
    extern s16 lbl_801AA12C[];
    u8 *g = (u8 *)&lbl_801AAFF8;
    C800410A0 *b;
    s16 *p = (s16 *)(g + 0xAA);
    C800410A0 *c;
    s32 pad[2];
    if (*(s16 *)(g + 0xAA) == 2) {
        c = (C800410A0 *)(g + 0xA4);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        c = (C800410A0 *)(g + 0x214);
    }
    if (*(s32 *)(g + 0x10) == 5) {
        if (fn_80024858() != 0) {
            *(s32 *)(g + 0x9C) |= 4;
            return 1;
        }
        if (fn_80024928() != 0) {
            fn_8004082C(c, arg0);
        }
        c->idx += 1;
        g = (u8 *)&lbl_801AAFF8;
        if (*p == 2) {
            b = (C800410A0 *)(g + 0xA4);
        }
        if (*(s16 *)(g + 0x21A) == 2) {
            b = (C800410A0 *)(g + 0x214);
        }
        *(s32 *)(g + 0x48) = b->idx;
        *(E800410A0 **)(g + 0xA0) = &b->e[b->idx % *(s32 *)(g + 0x40)];
        *(s32 *)(g + 0x44) = (*(E800410A0 **)(g + 0xA0))->w[2];
        *(s32 *)(g + 0x30) = (*(E800410A0 **)(g + 0xA0))->w[3];
        fn_800239C4(arg0);
        return 0;
    }
    if (*(s32 *)(g + 0x10) == 2) {
        if (c->idx == 3 && c->f50 >= 4 && c->f10 == 1 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 8)) {
            c->e[c->idx].w[9] = 9;
            c->e[c->idx].w[10] += 0x10;
        }
    }
    if (fn_80024858() != 0) {
        *(s32 *)(g + 0x9C) |= 4;
        return 1;
    }
    c->idx += 1;
    if (*(s32 *)(g + 0x10) == 9) {
        fn_80040AD8(c, arg0);
    }
    g = (u8 *)&lbl_801AAFF8;
    if (*p == 2) {
        b = (C800410A0 *)(g + 0xA4);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        b = (C800410A0 *)(g + 0x214);
    }
    *(s32 *)(g + 0x48) = b->idx;
    *(E800410A0 **)(g + 0xA0) = &b->e[b->idx % *(s32 *)(g + 0x40)];
    *(s32 *)(g + 0x44) = (*(E800410A0 **)(g + 0xA0))->w[2];
    *(s32 *)(g + 0x30) = (*(E800410A0 **)(g + 0xA0))->w[3];
    fn_800239C4(arg0);
    return 0;
}

void fn_800412E4(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[4] == 5) {
        g[0x50 / 4] = g[0x48 / 4] * 12;
    } else {
        g[0x50 / 4] = (*(s16 **)((u8 *)g + 0xA0))[4];
    }
    if (g[0x50 / 4] < 0) {
        g[0x50 / 4] = 0;
    }
    if (g[0x50 / 4] > 0xFF) {
        g[0x50 / 4] = 0xFF;
    }
}

void fn_80041340(s32 arg0, s32 arg1) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[4] == 5) {
        g[0x14] = g[0x12] * 12;
    } else if (g[4] == 7) {
        g[0x14] = 0xFF;
    } else {
        s32 v = *(s16 *)(g[0x28] + 8);
        if ((g[0x14] & 0x100) || arg1 != 0) {
            g[0x14] &= 0xFF;
            if (g[0x14] < v - 0x32) g[0x14] = v - 0x32;
            if (g[0x14] > v + 0x1F) g[0x14] = v + 0x1F;
        } else {
            if (g[0x14] < v) g[0x14] = v;
            if (g[0x14] > v + 0x1F) g[0x14] = v + 0x1F;
        }
    }
    if (g[0x14] < 0) g[0x14] = 0;
    if (g[0x14] > 0xFF) g[0x14] = 0xFF;
}

void fn_80041418(s32 arg0, s32 arg1) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 t = g[0x14] + arg0;
    if (t < 0) {
        g[0x14] = 0;
    } else if (t > 0xFF) {
        g[0x14] = 0xFF;
    } else {
        g[0x14] = t;
    }
    if (arg1 != 0) {
        g[0x14] |= 0x100;
    }
}

void fn_80041468(s16 *p) {
    int i;
    for (i = 0; i < 6; i++) {
        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0;
        p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0; p[14] = 0; p[15] = 0;
        p[16] = 0; p[17] = 0; p[18] = 0; p[19] = 0; p[20] = 0; p[21] = 0; p[22] = 0; p[23] = 0;
        p[24] = 0; p[25] = 0; p[26] = 0; p[27] = 0; p[28] = 0; p[29] = 0; p[30] = 0; p[31] = 0;
        p += 32;
    }
}

void fn_80041500(u8 *a) {
    s16 *p = (s16 *)a;
    int i;
    *(s32 *)(a + 0x500) = 0;
    *(s16 *)(a + 0x504) = 0;
    *(s16 *)(a + 0x506) = 0;
    for (i = 0; i < 6; i++) {
        p[0x37c/2] = 0; p[0x37e/2] = 0; p[0x380/2] = 0; p[0x382/2] = 0;
        p[0x384/2] = 0; p[0x386/2] = 0; p[0x388/2] = 0; p[0x38a/2] = 0;
        p[0x38c/2] = 0; p[0x38e/2] = 0; p[0x390/2] = 0; p[0x392/2] = 0;
        p[0x394/2] = 0; p[0x396/2] = 0; p[0x398/2] = 0; p[0x39a/2] = 0;
        p[0x39c/2] = 0; p[0x39e/2] = 0; p[0x3a0/2] = 0; p[0x3a2/2] = 0;
        p[0x3a4/2] = 0; p[0x3a6/2] = 0; p[0x3a8/2] = 0; p[0x3aa/2] = 0;
        p[0x3ac/2] = 0; p[0x3ae/2] = 0; p[0x3b0/2] = 0; p[0x3b2/2] = 0;
        p[0x3b4/2] = 0; p[0x3b6/2] = 0; p[0x3b8/2] = 0; p[0x3ba/2] = 0;
        p += 32;
    }
}

void fn_800415A8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7D8) = 0;
    M2C_FIELD(arg0, s16 *, 0x7DC) = -1;
    M2C_FIELD(arg0, s16 *, 0x7DE) = 0;
    M2C_FIELD(arg0, s16 *, 0x7E4) = -1;
}

void fn_800415C4(void *arg0) {
    extern f32 lbl_802006C8;
    M2C_FIELD(arg0, s32 *, 0x7E8) = 0;
    M2C_FIELD(arg0, s16 *, 0x7EC) = -1;
    M2C_FIELD(arg0, s16 *, 0x7EE) = 0;
    M2C_FIELD(arg0, f32 *, 0x7F0) = (f32) lbl_802006C8;
}

void fn_800415E4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4FC) = arg1;
}
