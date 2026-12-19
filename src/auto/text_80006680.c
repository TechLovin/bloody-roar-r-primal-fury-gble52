/* Functions from 0x80006680 to 0x800EBFE8, found by decomp-toolkit. */
#include "common.h"
typedef struct { u8 r, g, b, a; } Col8B380;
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
typedef struct { u8 pad[0x18]; s32 *list; } Fn52580Obj;
extern void *memcpy(void *, const void *, u32);
static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}
typedef struct S800C16C0 { s32 f0; s32 f4; s16 f8; } S800C16C0;
typedef struct { u8 pad[0x18]; s32 tbl[18]; } Fn36D40Str;
#define RW(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define RP(p, o) (*(u8 **)((u8 *)(p) + (o)))
extern f32 lbl_802002A0;
extern f32 lbl_802002C8;
extern f32 lbl_802002CC;
static inline s32 clp_8001695C(f32 x) {
    s32 v, r;
    if (lbl_802002C8 * x > lbl_802002A0) {
        v = (s32)(lbl_802002C8 * x + lbl_802002CC);
    } else {
        v = (s32)(lbl_802002C8 * x - lbl_802002CC);
    }
    r = v - 1;
    if (v - 1 < 0) {
        r = 0;
    }
    return r;
}
#define CLP_8001695C(x) clp_8001695C(x)
typedef struct Rnd1695C_Arr { s32 pad0; s16 b4; s16 b6; s32 pad8; f32 *v10; } Rnd1695C_Arr;
typedef struct Rnd1695C_In { s32 pad0; Rnd1695C_Arr *arr; f32 f8; f32 fC; } Rnd1695C_In;
typedef struct Rnd1695C { s32 f0; s32 pad4; s32 pad8; f32 fC; f32 f10; s32 pad14; s32 pad18; Rnd1695C_In *f1C; s32 f20; } Rnd1695C;
#define CLS_8001695C(dst, x) { \
    s32 rv_; \
    if (lbl_802002C8 * (x) > lbl_802002A0) { \
        rv_ = (s32)(lbl_802002C8 * (x) + lbl_802002CC); \
    } else { \
        rv_ = (s32)(lbl_802002C8 * (x) - lbl_802002CC); \
    } \
    dst = rv_ - 1; \
    if (rv_ - 1 < 0) { \
        dst = 0; \
    } \
}
typedef struct { f32 x, y, z; } V3_455E8;
static inline void v3sub_455E8(V3_455E8 *a, V3_455E8 *b, V3_455E8 *o) { o->x = a->x - b->x; o->y = a->y - b->y; o->z = a->z - b->z; }
static inline void v3scale_455E8(V3_455E8 *a, f32 s, V3_455E8 *o) { o->x = a->x * s; o->y = a->y * s; o->z = a->z * s; }
static inline void v3add_455E8(V3_455E8 *a, V3_455E8 *b, V3_455E8 *o) { o->x = a->x + b->x; o->y = a->y + b->y; o->z = a->z + b->z; }
typedef struct F2B2E4Row {
    f32 a[3];
    f32 b[3];
    f32 c[3];
} F2B2E4Row;
typedef struct F2B2E4V3 { f32 x, y, z; } F2B2E4V3;
typedef struct F2B2E4Tbl {
    F2B2E4V3 a;
    F2B2E4V3 b;
    F2B2E4V3 c;
} F2B2E4Tbl;
typedef struct F2B2E4Fx {
    u32 flags;
    char pad04[0x18];
    F2B2E4V3 p0;
    f32 f28;
    char pad2C[0x3C];
    F2B2E4V3 p1;
    f32 f74;
    char pad78[0x3C];
    F2B2E4V3 p2;
    f32 fc0;
    char padC4[0x42];
    s16 s106;
    s16 s108;
    char pad10A[0xA];
    s32 f114;
} F2B2E4Fx;
typedef struct F2B2E4Obj {
    char pad0[0x18];
    s32 cls;
    char pad1C[0xEC];
    s32 f108;
    s32 f10C;
} F2B2E4Obj;
#define LZ_GETBIT(bit) \
    do { \
        if (mask == 0x8000) { \
            mask = (*src++ << 8) | 0x80; \
        } \
        bit = mask & 0x8000; \
        mask <<= 1; \
    } while (0)
extern void fn_80010A64(void *, void *, void *);
extern void fn_80102FE4(void *, void *, void *);
typedef struct F123S { u32 flags; u8 pad[0xA0]; u8 *unkA4; u8 *unkA8; } F123S;
#define F123_tail(o) do { \
    u8 *p; F123S *s; \
    **(u32 **)((o) + 0x38) &= ~0x1D0; \
    s = *(F123S **)((o) + 0x38); \
    p = s->unkA8; \
    fn_80010A64(p, &s->flags, s->unkA4 + 0xCC); \
    if (s->flags & 8) { \
        u8 *q = s->unkA4; \
        fn_80102FE4(q + 0x9C, q + 0xCC, p + 0x44); \
    } \
    if (*(u8 **)(p + 0xC) != 0) { \
        fn_80102FE4(*(u8 **)(p + 0xC) + 0x44, p + 0x44, p + 0x44); \
    } else if (*(u8 **)((o) + 0xFC) != 0) { \
        fn_80102FE4(*(u8 **)((o) + 0xFC), p + 0x44, p + 0x44); \
    } \
    *(u32 *)s |= 0x1D0; \
} while (0)
#define F123_tail2(o) do { \
    F123S *s; u8 *p; \
    **(u32 **)((o) + 0x38) &= ~0x1D0; \
    s = *(F123S **)((o) + 0x38); \
    p = s->unkA8; \
    fn_80010A64(p, &s->flags, s->unkA4 + 0xCC); \
    if (s->flags & 8) { \
        u8 *q = s->unkA4; \
        fn_80102FE4(q + 0x9C, q + 0xCC, p + 0x44); \
    } \
    if (*(u8 **)(p + 0xC) != 0) { \
        fn_80102FE4(*(u8 **)(p + 0xC) + 0x44, p + 0x44, p + 0x44); \
    } else if (*(u8 **)((o) + 0xFC) != 0) { \
        fn_80102FE4(*(u8 **)((o) + 0xFC), p + 0x44, p + 0x44); \
    } \
    *(u32 *)s |= 0x1D0; \
} while (0)
typedef struct { f32 x, y, z; } V3_c56;
static inline void cross_c56(V3_c56 *a, V3_c56 *b, V3_c56 *o) {
    f32 az = a->z, ay = a->y, ax = a->x;
    f32 bx = b->x, by = b->y, bz = b->z;
    o->x = ay * bz - az * by;
    o->y = az * bx - ax * bz;
    o->z = ax * by - ay * bx;
}
typedef struct F164Ctx { u8 pad0[0x10]; u8 *ents[0x17]; u8 pad6C[0xC4 - 0x6C]; u8 *pC4; u8 *pC8; u8 padCC[0xD8 - 0xCC]; s32 fD8; s32 fDC; u8 padE0[4]; s32 fE4; } F164Ctx;
typedef struct B8288Ent { u8 pad0[0xA8]; s32 unkA8; u8 padAC[0xB4 - 0xAC]; } B8288Ent;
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
typedef struct { s32 pad0; char *buf; char pad8[0x1c]; void *p24; void *p28; s32 cnt; } Fn14BF0;
#define FN14BF0_W(o, v) (*(u32 *)(a->buf + (o)) = (v))
extern char lbl_8017C234[];
extern char lbl_8017C2EC[];
extern f32 lbl_802002A8;
typedef struct C91Item { u32 flags; u8 pad4[0x34]; void *unk38; void (*unk3C)(void *); } C91Item;
typedef struct C91Node { C91Item *item; void *unk4; struct C91Node *next; } C91Node;
typedef struct C91List { u8 pad0[0xC]; C91Node *head; s32 count; s32 cur; } C91List;
typedef struct C91Arg { u8 pad0[0x2C]; C91List *list; } C91Arg;
typedef struct C91Glob { u8 pad[0x20]; u32 unk20; u32 unk24; } C91Glob;
extern char lbl_8019A830[];
typedef struct { u32 *unk0; u32 **unk4; } E97E40;
typedef struct { u8 pad[0x28]; struct { u8 pad[8]; E97E40 **list; } *unk28; } H97E40;
typedef struct { s16 a; u8 b; u8 c; s16 d; s16 e; } P97E40;
typedef struct F2A8 { s32 *unk0; void *unk4; u8 pad8[0x18]; u8 unk20; u8 pad21[3]; struct F2AC *unk24; } F2A8;
typedef struct F2AC { u8 pad[8]; u16 unk8; u8 padA[6]; u8 unk10, unk11, unk12; } F2AC;
typedef struct F2V { f32 x, y, z; } F2V;
typedef struct Fn50F90Ent { u8 pad0[0x20]; u32 unk20; u32 unk24; u32 unk28; u8 pad2C[0x14]; } Fn50F90Ent;
typedef struct Fn50F90Obj { u8 pad0[0x10]; s32 unk10; u8 pad14[0xC]; s32 unk20; u8 pad24[0x10]; s32 unk34; u32 flags[4]; s32 unk48[4]; s32 unk58[4]; } Fn50F90Obj;
typedef struct E0 {
    u32 unk0; s32 unk4; s32 unk8; struct E1 *unkC; struct E1 *unk10;
    s32 unk14; s32 *unk18; s32 unk1C; s32 unk20; s32 unk24; void *unk28;
    s16 unk2C; s16 unk2E; s32 pad30[2]; s32 unk38; f32 unk3C;
} E0;
typedef struct E1 {
    struct E1 *unk0; void *unk4; struct E1 *unk8; E0 *unkC; s32 pad[10]; void *unk38;
} E1;
typedef struct Fn7BB0Node { struct Fn7BB0Node *next; s32 unk4; u32 unk8; s32 unkC; } Fn7BB0Node;
typedef struct Sub5A0A0 { char p0[8]; unsigned unk8; char p1[0x18]; int unk24; int unk28; char p2[0x20]; int unk4C; int unk50; int unk54; int unk58; int unk5C; int unk60; char p3[0x78]; int unkDC; char p4[8]; unsigned char unkE8, unkE9, unkEA; } Sub5A0A0;
typedef struct B5A0A0 { char pad0[0xF0]; Sub5A0A0 *unkF0[2]; char pad1[0x140 - 0xF8]; Sub5A0A0 *unk140; char pad2[4]; unsigned unk148; char pad3[0x164 - 0x14C]; int unk164; } B5A0A0;
typedef struct A5A0A0 { char pad[0x24]; int unk24; } A5A0A0;
struct G801A8D78 { char pad[0x60]; int unk60; };
typedef struct S1FCFC { u8 pad0[0x120]; u32 unk120; u32 unk124; u8 pad128[0xC]; u32 unk134; u8 pad138[0xE0]; s32 unk218; u8 pad21C[0x7C]; s32 unk298; u8 pad29C[0xD2]; u16 unk36E; u16 unk370; u16 pad372; u16 pad374; u16 unk376; } S1FCFC;
typedef struct O67554 { u8 pad0[4]; u32 unk4; u32 unk8; u8 padC[0xC]; s32 unk18; u8 pad1C[0x40]; u32 unk5C; u8 pad60[0x2C]; f32 unk8C; u8 pad90[0x60]; f32 unkF0; } O67554;
static inline void Reset67554(O67554 *o, u32 mask) {
    o->unk5C = (o->unk5C & ~0xFF) + 0xFF;
    o->unk8 &= ~mask;
}
typedef struct P67554 { u8 pad0[0x2C]; O67554 *objs[8]; O67554 *unk4C; O67554 *unk50; O67554 *unk54; O67554 *unk58; u8 pad5C[0x44]; s32 unkA0; } P67554;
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
extern s32 lbl_80180CA8[];
extern u8 lbl_80178CB4[];
typedef struct V3C5500 { f32 x, y, z; } V3C5500;
static inline void cross_C5500(V3C5500 *a, V3C5500 *b, V3C5500 *o) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    o->x = x; o->y = y; o->z = z;
}
extern f32 lbl_80200B44, lbl_80200B58;
extern s32 lbl_801FF518, lbl_801FF51C, lbl_801FF520;
extern s32 lbl_80200B10, lbl_80200B14, lbl_80200B18, lbl_80200B1C;

s32 fn_8008ED30(void);
void fn_8001E430(void *, s32);
void fn_800415A8(void *);
void fn_800415C4(void *);
void fn_80022688(s16 *);
void fn_8002A918();
void fn_80041500(u8 *);
extern char lbl_801CC700[];
s32 fn_800EB5F4(u8 *arg0, s32 arg1);
void fn_8017795C(void *, s32 *, s32);
void fn_80177E5C(void *, s32 *, s32, s32);
void fn_80177E80(void *, s32 *, s32, s32, s32);
typedef struct Slot800E9174 { s32 *unk0; s32 unk4; s32 unk8; u16 unkC; } Slot800E9174;
typedef struct { s32 a, b, c; void *d; s32 e, f; } SndParams;
typedef struct Fn800DD4D4Item {
    struct Fn800DD4D4Obj *owner;
    u8 pad4[0x28];
    void *unk2C;
    u8 pad30[4];
} Fn800DD4D4Item;
typedef struct Fn800DD4D4Obj {
    u32 flags;
    s32 unk4;
    void *parent;
    s32 unkC;
    s32 unk10;
    u8 *items;
    s16 count;
    s16 unk1A;
    u8 pad1C[4];
    s16 unk20;
    s16 unk22;
    u8 pad24[8];
    f32 unk2C;
    f32 unk30;
    s32 unk34;
} Fn800DD4D4Obj;
extern f32 lbl_80201478;
typedef struct E0F10_Node { struct E0F10_Node *unk0; s32 unk4; struct E0F10_Node *unk8; struct E0F10 *unkC; u8 pad10[0x28]; struct E0F10_Node *unk38; u8 pad3C[4]; } E0F10_Node;
typedef struct E0F10 {
    u32 unk0; s32 unk4; s32 unk8; s32 *unkC; E0F10_Node *unk10; s32 unk14; u8 pad18[0xC];
    u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; E0F10_Node *unk34; s16 unk38; s16 unk3A; u8 pad3C[8];
    s32 unk44; f32 unk48; u8 pad4C[0xC];
} E0F10;
typedef struct E59AC_Node { struct E59AC_Node *unk0; struct E59AC_Node *unk4; void *unk8; void *unkC; } E59AC_Node;
typedef struct E59AC {
    s32 unk0; s32 unk4; s32 unk8; E59AC_Node *unkC; E59AC_Node *unk10; s32 unk14; s32 *unk18; s32 unk1C;
    s32 pad20; s32 unk24; u8 pad28[0x1C]; s16 unk44; s16 unk46; s16 unk48; s16 unk4A; u8 pad4C[0x1C]; s32 unk68; u8 pad6C[4];
} E59AC;
typedef struct Obj94B6C {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x10 - 6];
    void *f10;
    u8 pad14[0x21 - 0x14];
    u8 f21;
    u8 pad22[0x2C - 0x22];
    void *f2C;
    u8 pad30[0x3D - 0x30];
    u8 f3D;
    u8 pad3E[0x48 - 0x3E];
    void *f48;
    u8 pad4C[0x59 - 0x4C];
    u8 f59;
    u8 pad5A[0x64 - 0x5A];
    void *f64;
    u8 pad68[0xA8 - 0x68];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s16 fBC;
    s16 fBE;
    s16 fC0;
    s16 fC2;
    s16 fC4;
    s16 fC6;
    s16 fC8;
    s16 fCA;
    s16 fCC;
    s16 fCE;
    s16 fD0;
    s16 fD2;
    u8 padD4[0xEA - 0xD4];
    s16 fEA;
    s16 fEC;
    s16 fEE;
    s16 fF0;
} Obj94B6C;
typedef struct { u8 pad[0x668]; u32 slot[4]; } TN_8003DB30;
typedef union { u32 i; f32 f; } U32F_80015F44;
typedef struct { f32 x, y, z, w; } V4_80015F44;
static inline void ldp_80015F44(V4_80015F44 *r, u16 *p) {
    U32F_80015F44 a, b, c, d;
    a.i = p[0] << 16;
    b.i = p[1] << 16;
    c.i = p[2] << 16;
    d.i = p[3] << 16;
    r->x = a.f;
    r->y = b.f;
    r->z = c.f;
    r->w = d.f;
}
static inline V4_80015F44 ld_80015F44(u16 *p) {
    U32F_80015F44 a, b, c, d;
    V4_80015F44 r;
    a.i = p[0] << 16;
    b.i = p[1] << 16;
    c.i = p[2] << 16;
    d.i = p[3] << 16;
    r.x = a.f;
    r.y = b.f;
    r.z = c.f;
    r.w = d.f;
    return r;
}
typedef struct Fx6A1F8 { u8 pad0[8]; u32 flags; u8 pad1[0x1C]; s32 f28; u8 pad2[0x34]; u32 color; } Fx6A1F8;
typedef struct TblEnt8C { u8 pad[0x30]; u8 a, b, c, d; } TblEnt8C;
typedef struct { u32 a; u32 pos; s32 state; u32 pad; } Ent800EA;
typedef struct {
    u8 pad0[0x1C]; u32 unk1C;
    u8 pad1[0xF0-0x20]; Ent800EA *unkF0; u8 pad2[0xFC-0xF4]; void (*unkFC)(void *, u32, s32);
    u8 pad3[0x118-0x100]; u32 unk118;
    u8 pad4[0x12C-0x11C]; u32 unk12C;
    u8 pad5[0x138-0x130]; s32 unk138; s32 unk13C; s32 unk140; s32 unk144;
    u8 pad6[0x15C-0x148]; u16 unk15C;
    u8 pad7[0x162-0x15E]; u16 unk162; u16 unk164;
} Obj800EA;

void fn_8008E238(s32 arg0);
typedef struct FnObj800E9E00 {
    u8 pad0[0x1C]; u32 unk1C;
    u8 pad20[0xF0 - 0x20]; Ent800EA *unkF0;
    u8 padF4[0x12C - 0xF4]; u32 unk12C;
    u8 pad130[0x138 - 0x130]; s64 unk138; s64 unk140; s64 unk148;
    u8 pad150[0x162 - 0x150]; u16 unk162; u16 unk164;
} FnObj800E9E00;
extern s32 lbl_801FF8B4;
typedef struct { u8 pad0[0x48]; void *p48; u8 pad1[0x2C]; void *p78; u8 pad2[0x2C]; void *pA8; u8 pad3[0x2C]; void *pD8; } FnObjA;
typedef struct { u8 pad0[0x10]; void *p10; void *p14; void *p18; void *p1C; void *p20; void *p24; u8 pad1[0x84]; f32 fAC; } FnObjB;

typedef struct { u8 pad0[4]; f32 f4, f8, fC, f10, f14, f18; u8 pad1c[8]; u32 f24; u8 pad28[0x2C]; f32 f54, f58; } Blk_801A8C74;
typedef struct Pool800A5C { u8 pad[0xC]; u8 *head[8]; u8 **tail[8]; u8 pad4C[0x18]; u8 *start; u8 *cur; s32 used; s32 count; } Pool800A5C;
typedef struct Blk800A5C { u8 *start; u8 *cur; s32 used; s32 count; } Blk800A5C;
static inline u8 *Blk800A5C_alloc(Blk800A5C *p) {
    u8 **pc = &p->cur;
    u8 *s = p->start;
    u8 *r = *pc;
    u8 *n = r + 0x30;
    if ((u32)(n - s) > 0x40000) {
        return NULL;
    }
    *pc = n;
    p->used = *pc - p->start;
    p->count++;
    return r;
}
typedef struct Ent800A5C { u8 *next; s16 a; u8 b; u8 c; s16 d8; s16 dA; s16 dC; s16 dE; s16 d10; s16 d12; s32 d14; s32 d18; u8 d1C; u8 d1D; u8 d1E; u8 d1F; f32 f20; f32 f24; f32 f28; f32 f2C; } Ent800A5C;

static inline u8 *Pool800A5C_alloc(Pool800A5C *p) {
    u8 **pc = &p->cur;
    u8 *s = p->start;
    u8 *r = *pc;
    u8 *n = r + 0x30;
    if ((u32)(n - s) > 0x40000) {
        return NULL;
    }
    *pc = n;
    p->used = *pc - s;
    p->count++;
    return r;
}
typedef struct { f32 x, y, z; } V3_8001295C;
static inline void V3Cross_80015538(V3_8001295C *a, V3_8001295C *b, V3_8001295C *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}
typedef struct { f32 x, y, z, w; } V4_8001295C;
typedef struct { u8 pad[0x10]; s16 v; } E10_8004082C;
typedef struct { u8 pad[0xA0]; u32 v; } EA0_8004082C;
typedef struct { u8 pad[0x10]; s16 v[7]; s16 pad1e[0x0A]; s16 w[14]; } T10_8004082C;
typedef struct { u8 pad[0xA0]; struct { u32 v, b, c; } ent[1]; } R_8004082C;

extern f32 lbl_80200380;
extern f32 lbl_80200384;
extern f32 lbl_80200390;

static inline s32 fn_8001C294_rnd(f32 f) {
    s32 x;
    if (lbl_80200384 * f > lbl_80200380) {
        x = (s32)(lbl_80200384 * f + lbl_80200390);
    } else {
        x = (s32)(lbl_80200384 * f - lbl_80200390);
    }
    x = x - 1;
    if (x < 0) x = 0;
    return x;
}

typedef struct PageRange {
    s16 start, end;
} PageRange;

typedef struct Lbl80178CE8 {
    u8 pad[0xD34];
    PageRange ranges[1];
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

typedef struct RelocEntry {
    u32 count;
    u32 type;
    u8 pad_08[0xC];
    u16 extra;
    u16 flags;
    u32 data[1];
} RelocEntry;

typedef struct RelocTable {
    u32 count;
    RelocEntry *entries[1];
} RelocTable;

typedef struct Fn8005AB14Obj {
    u8 unk0, unk1, unk2, unk3;
    s16 unk4, unk6, unk8, unkA, unkC, unkE, unk10, unk12, unk14, unk16, unk18, unk1A, unk1C;
    s32 unk20, unk24, unk28, unk2C;
    s16 unk30, unk32, unk34, unk36, unk38, unk3A, unk3C, unk3E, unk40, unk42, unk44, unk46;
    s16 unk48, unk4A, unk4C, unk4E, unk50, unk52;
    s32 unk54;
    s16 unk58, unk5A;
} Fn8005AB14Obj;

void fn_8008E818(s32 arg0);
s32 fn_800FC194(void);

typedef struct S9E4C {
    s32 count;
    s32 type;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 items[1];
} S9E4C;

typedef struct Node98 { u32 pad0; struct Node98 *next; } Node98;
typedef struct Out98 { u16 a, b, c, d; f32 f; u32 u0, u1; u32 count; Node98 **arr; } Out98;

typedef struct E4388 {
    s32 unk0;
    s32 unk4;
    void *unk8;
    void *unkC;
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
    s32 *unk24;
    s16 unk28;
    u8 pad2A[0x16];
    s32 unk40;
    s32 unk44;
    u8 pad48[0x30];
    s32 unk78;
    s32 unk7C;
    f32 unk80;
    u8 pad84[8];
    s16 unk8C;
    u8 pad8E[2];
} E4388;
typedef struct RelocSub { u8 pad0[2]; u8 flagA; u8 pad3[5]; u32 ptr; u8 padC[0x17]; u8 flagB; } RelocSub;
typedef struct RelocHdr { u32 magic; u32 count; RelocSub **table; } RelocHdr;
typedef struct RelocA { u8 pad0[8]; u32 ptr; u8 padC[0x17]; u8 flag; } RelocA;
typedef struct RelocB { u8 pad0[2]; u8 flag; u8 pad3[5]; u32 ptr; } RelocB;
typedef struct RelocPair { RelocA *a; RelocB *b; } RelocPair;
typedef struct D8A4_Sub { u8 pad0[0x28]; u32 unk28; } D8A4_Sub;
typedef struct D8A4_Obj { u8 pad0[4]; s32 unk4; u8 pad8[0x24]; D8A4_Sub *unk2C; u8 pad30[0x18]; u32 unk48; u8 pad4C[0x8C]; u32 unkD8; u8 padDC[4]; u32 unkE0, unkE4, unkE8, unkEC; u8 padF0[0x58]; void *unk148; } D8A4_Obj;
typedef struct RelocHdr2 { u32 magic; u32 count; RelocPair *table; } RelocHdr2;
typedef struct F9A4_Ent { char pad0[0x2c]; s16 unk2C; char pad2E[0x4c-0x2e]; } F9A4_Ent;
typedef struct F9A4_Obj8 { int pad0; int unk4; } F9A4_Obj8;
typedef struct F9A4_Ctx { char pad0[4]; int unk4; F9A4_Obj8 *unk8; char padC[0x100-0xc]; s16 unk100; } F9A4_Ctx;
typedef struct F9A4_Arg { char pad[0x2c]; F9A4_Ctx *unk2C; } F9A4_Arg;
typedef struct B6F9C_Obj { u8 pad0[4]; u32 flags; } B6F9C_Obj;
typedef struct B6F9C_Node { u8 pad0[0xC]; struct B6F9C_Node *next; u8 pad10[0x70]; B6F9C_Obj *obj; } B6F9C_Node;
typedef struct B6F9C_Ent { u8 pad0[0xA8]; B6F9C_Node *node; u8 padAC[8]; } B6F9C_Ent;
typedef struct B6F9C_Ctx { u8 pad0[0x34]; s32 count; B6F9C_Ent *ents; } B6F9C_Ctx;

typedef struct G16 {
    struct G16 *self;
    struct G16 *owner;
    struct G16 *next;
    s32 unkC;
    f32 f10, f14, f18, f1C;
    s32 unk20;
    s32 pad24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 count;
    s32 pad38;
    u8 *ents;
} G16;
typedef struct O16 {
    s32 pad[2];
    G16 *head;
    s32 pad2[2];
    s32 cnt;
} O16;

void fn_800B7A10(f32 *out, f32 *in);
typedef struct L16 { s32 pad0; G16 *head; s32 pad8[3]; s32 cnt; } L16;

typedef struct Fn8004BEF4Obj { s32 state; s32 unk4; s32 timer; u8 *unkC; } Fn8004BEF4Obj;

static inline void push_free(s32 **head, s32 *n) {
    *--n = (s32) *head;
    *head = n;
}

extern f32 lbl_802011B8;
static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}
extern f64 lbl_802011D0;
extern f64 lbl_802011D8;
static inline f32 fsqrt_802011B8(f32 d) {
    if (d > lbl_802011B8) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_802011D0 * r * -(((f64) d * (r * r)) - lbl_802011D8);
        r = lbl_802011D0 * r * -(((f64) d * (r * r)) - lbl_802011D8);
        r = lbl_802011D0 * r * -(((f64) d * (r * r)) - lbl_802011D8);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

typedef struct E40EF0 { s32 a; s16 b[4]; } E40EF0;
typedef struct O40EF0 { u8 pad[0xac]; E40EF0 e[8]; } O40EF0;
extern void fn_80040EF0();
extern void fn_800406B0(void *);
extern void fn_8004082C(void *);
extern void fn_8004097C(void *);
extern void fn_80040BC4();
extern void fn_80040D18(void *);

typedef struct Node24 { s32 a; struct Node24 *b; struct Node24 *c; s32 d; s32 e; s32 f; } Node24;
typedef struct { f32 x, y, z; } LV3;
typedef struct { u8 pad[0x88]; u16 buf[16]; s16 head; s16 tail; s16 idle; } InputHist;
typedef struct { u8 pad[0xA8]; u8 *p; u8 pad2[8]; } E_DAA08;
typedef struct { u8 pad[0x38]; E_DAA08 *e; } B_DAA08;
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;
extern f32 lbl_8020114C;
#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void fn_80119668(u32, u32, u16);
static inline void gx_quad_vtx(f32 x, f32 y, s16 h, s32 sx, s32 sy, f32 u, f32 v) {
    GXWGFifoF.u16 = (s32)x + (sx ? h : -h);
    GXWGFifoF.u16 = (s32)y + (sy ? h : -h);
    GXWGFifoF.f32 = u;
    GXWGFifoF.f32 = v;
}
void fn_801197CC(u32, u32);
extern f32 fn_80103CB4(f32 *, f32 *);
typedef struct { f32 a, b, c, d; } V4_17;
typedef struct { f32 x, y, z; } V3_17;
static inline void pos17o(V3_17 *r, f32 *q) {
    r->x = q[3];
    r->y = q[7];
    r->z = q[11];
}
static inline V3_17 pos17(f32 *q) {
    V3_17 r;
    r.x = q[3];
    r.y = q[7];
    r.z = q[11];
    return r;
}
static inline void snd_put16(u8 **cur, u32 v) {
    u8 *q = *cur;
    q[1] = v;
    q[0] = v >> 8;
    *cur = q + 2;
}
typedef struct Sub17 { u32 flags; u8 pad[0x18]; f32 f1C; u8 pad2[0x20]; } Sub17;
typedef struct Node17 { u8 pad[0xC]; struct Node17 *next; u8 pad2[0x24]; s32 count; u8 pad3[4]; Sub17 *items; } Node17;
typedef struct { char pad[0xA8]; char *obj; char pad2[8]; } Fn48764Ent;
typedef struct { char pad[0x38]; Fn48764Ent *ents; } Fn48764Ctx;
typedef struct { u16 flags; u16 pad; u16 pad2; s16 count; u8 pad3[0x10]; s32 field18; } Unk8003C55C;
void fn_8003C55C(void *arg0, s32 arg1);
typedef struct Slot4A618 {
    u32 flags;
    s16 s4;
    s16 s6;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[0x34 - 0x1C];
    s32 handle;
    u32 arg;
} Slot4A618;
typedef struct Obj4A618 {
    u8 pad[0x58];
    Slot4A618 slots[1];
} Obj4A618;
extern f32 lbl_802002D4;
extern s32 fn_80017E34(void *, s32, s32 *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list_struct;
typedef struct { f32 x, y, z, w; } LV4;
typedef struct { s32 a, b, c; } Vec12_13858;
typedef struct { s32 w; } Word13858;
static inline void lv3sub(LV3 *r, LV3 *a, LV3 *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }
static inline void lv3scale(LV3 *r, f32 t) { r->x *= t; r->y *= t; r->z *= t; }
static inline void lv3add(LV3 *r, LV3 *a, LV3 *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }
static inline void lv4sub(LV4 *r, LV4 *a, LV4 *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; r->w = a->w - b->w; }
static inline void lv4scale(LV4 *r, f32 t) { r->x *= t; r->y *= t; r->z *= t; r->w *= t; }
static inline void lv4add(LV4 *r, LV4 *a, LV4 *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; r->w = a->w + b->w; }
typedef struct Node161 { struct Node161 *next; s32 id; u16 key; } Node161;
extern s32 lbl_801FF634;
s32 fn_80124F10(s32, ...);
void fn_8014D92C(void *);
extern u8 lbl_8017B838[];
extern u8 lbl_801A8990[];
typedef struct Blk32 { s32 w[8]; } Blk32;
typedef struct BoneSlot {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x3C];
    s32 f50;
    f32 f54;
    s16 f58;
    s16 f5A;
    s16 h5C[8];
    f32 f6C[4];
    s32 w7C[1];
    u8 pad80[0x80 - 0x80];
} BoneSlot;
typedef struct Own8001C { u8 pad0[0x120]; u32 f120; u8 pad124[0x10]; u32 f134; } Own8001C;
typedef struct Chr8001C { u8 pad0[4]; s32 f4; u8 pad8[0x30]; Own8001C *f38; u8 pad3C[4]; struct { u8 pad[0x18]; u32 f18; u32 f1C; } *f40; u8 pad44[0xC8]; u32 *f10C; u8 pad110[0x24]; u32 f134; u8 pad138[4]; s32 f13C; u8 pad140[0x12C]; s32 f26C; s32 f270; s32 f274; s32 f278; u8 pad27C[4]; s32 f280; u8 pad284[0x590]; s32 f814; } Chr8001C;
void fn_8002B078();
void fn_80034170(void *);
typedef struct Ent8001BF44 {
    u32 f0; u8 pad4[0x1C]; s32 f20; u8 pad24[0xFC]; u32 f120; u32 f124; u32 f128; u8 pad12C[8]; u32 f134; u8 pad138[4]; s32 f13C; s32 f140; u8 pad144[0x70]; f32 f1B4; f32 f1B8; u8 pad1BC[0x60]; s32 f21C; s32 f220; u8 pad224[4]; s32 f228; u8 pad22C[4]; s32 f230; u8 pad234[4]; s32 f238; u8 pad23C[0x2C]; s32 f268; s32 f26C; s32 f270; s32 f274; u8 pad278[0x14]; s32 f28C; s32 f290;
} Ent8001BF44;
typedef struct HeapBlk { struct HeapBlk *next; struct HeapBlk *prev; u32 size; s32 used; } HeapBlk;
extern f32 lbl_802002A0;
typedef struct { s32 hdr; u8 *ents; u8 *srcs; u8 pad[0x20]; s32 n; } EntList;
extern f32 lbl_802002C4;
extern f32 lbl_8017C1B4[];
extern u32 lbl_8017C3EC[];
extern char lbl_801FD9D4, lbl_801FD9DC, lbl_801FD92C;
typedef struct { char pad0[4]; s16 a; s16 count; char pad8[8]; f32 *vals; } AnimTbl;
typedef struct { char pad0[4]; AnimTbl *tbl; } AnimInner;
typedef struct { char pad0[0x1c]; AnimInner *inner; } AnimObj;
typedef struct { u32 flags; char pad[0xc]; f32 v[4]; char pad2[8]; f32 *out; } BlendObj;
void fn_80151974(s32, void *, s32, void *);
void fn_80151E08(s32);
void fn_80009920(u8 *arg0);
void fn_80009A6C(void);
void OSGetResetCode(void);

typedef struct Unk800A5 { u8 pad0[4]; u16 flags; u8 pad6[0x17]; s8 unk1D; s8 unk1E; s8 unk1F; } Unk800A5;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Spline800E { u8 pad0[0x2C]; s16 max; s16 steps; } Spline800E;
typedef struct Trail800E { u8 pad0[0x10]; void *obj; f32 pos[3]; f32 cur[3]; f32 prev[3]; V3 *buf; s16 count; s16 head; } Trail800E;
static inline void v3scale_800DDAB4(V3 *o, V3 *a, f32 s) {
    o->x = a->x * s;
    o->y = a->y * s;
    o->z = a->z * s;
}
static inline void v3add_800DDAB4(V3 *o, V3 *a, V3 *b) {
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}
typedef struct F7NodeA { s32 unk0; struct F7NodeA *prev; struct F7NodeA *next; s32 unkC; f32 f10, f14, f18, f1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } F7NodeA;
typedef struct F7ListA { s32 unk0; s32 unk4; F7NodeA *tail; s32 unkC; s32 unk10; s32 count; } F7ListA;
typedef struct F7Ent { u32 flags; void *ptr; s32 id; s32 unkC; char pad[0x30]; } F7Ent;
typedef struct F7Set { char pad[0x34]; s32 count; char *tbl; F7Ent *ents; } F7Set;
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
extern u16 fn_8003A930(void *, s32);
typedef struct S800A58DC { u16 unk0; s16 unk2; void *unk4; void *unk8; f32 unkC; f32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; s32 unk38; s32 unk3C; s32 unk40; s32 unk44; s32 unk48; } S800A58DC;
typedef struct BufState { u32 flags; u32 *data; s32 count; u16 hi; u16 lo; s32 pos; s32 rem; } BufState;
typedef struct IdTable800A { u16 cap; u16 count; u32 *vals; u16 *ids; } IdTable800A;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Unk90D60 { char pad[0xC]; u32 flags; void (*cb)(void); } Unk90D60;
typedef struct Unk90E5C { char pad0[4]; struct Unk90E5C *next; char pad8[4]; u32 flags; void (*cb)(void); } Unk90E5C;
typedef struct { char pad[0x12C]; u32 f12C; } Unk31AF4A;
typedef struct { char pad0[0x120]; u32 f120; u32 f124; char pad1[0x8]; u32 f130; char pad2[0x138]; s32 f26C; s32 f270; } Unk31AF4B;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct Pool { void **head; void **first; s32 count; s32 size; } Pool;
typedef struct Ent80026 { u8 pad0[0x21C]; s32 f21C; u8 pad220[0x10]; s32 f230; } Ent80026;
typedef struct St80026 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 f520; u8 *f524; } St80026;
typedef struct UnkObjBF { u8 pad[0x14]; u32 r : 8; u32 g : 8; u32 b : 8; u32 a : 8; } UnkObjBF;
typedef struct UnkObj800A6 { u8 pad[0x14]; u32 color; } UnkObj800A6;
typedef struct TblEnt { s32 a; s32 b; s32 c; } TblEnt;
typedef struct SndBuf711 { u8 pad[0x2C]; u8 *cur; } SndBuf711;
typedef struct LblEnt { f32 v0, v1, v2, v3; } LblEnt;
typedef struct LblObj { u8 pad0[4]; s16 unk4; u16 flags; u8 pad8[2]; u8 unkA; u8 padB; s16 unkC; u8 padE[2]; LblEnt e[4]; } LblObj;
typedef struct SndObj { u8 pad0[8]; u32 flags; u8 pad1[0x33 - 0xC]; u8 unk33; u8 pad34; u8 unk35; u8 unk36; u8 unk37; } SndObj;
typedef struct SndEnt { u8 pad[0x4c]; s32 unk4C; u8 pad50[4]; u8 unk54, unk55, unk56, unk57; u8 pad58[4]; s32 unk5C; } SndEnt;
typedef struct SndSub68D8 { u8 p0[2]; u8 b2; u8 p3; u8 b4; u8 b5; u8 p6; u8 b7; s32 w8; } SndSub68D8;
typedef struct SndO68D8 { void *unk0; s32 unk4; s32 unk8; f32 unkC; f32 unk10; f32 unk14; f32 unk18; s32 unk1C; SndSub68D8 *unk20; void *unk24; void *unk28; void *unk2C; u8 unk30; u8 unk31; u8 unk32; u8 unk33; u8 unk34; u8 unk35; u8 unk36; u8 unk37; } SndO68D8;
void fn_800A497C(u32, s32, u8, u8, u8);
void fn_800A6868(u8);
extern f32 lbl_80201578;
extern f32 lbl_8020157C;
static inline f32 clamp800EA(f32 x) {
    if (x < lbl_80201578) {
        x = lbl_80201578;
    } else if (x > lbl_8020157C) {
        x = lbl_8020157C;
    }
    return x;
}
typedef struct Node800B { u8 pad0[8]; struct Node800B *next; u8 padC[4]; struct Node800B *child; } Node800B;
typedef struct Slot8001C1B8 { char pad[0x34]; s32 a, b, c, d; } Slot8001C1B8;
typedef struct Glob8001C1B8 { char pad[0x664]; Slot8001C1B8 *slot; } Glob8001C1B8;
typedef struct V2f { f32 x, y; } V2f;
typedef struct G8017C1A8 { f32 pad[3]; f32 v[16]; } G8017C1A8;
typedef struct Obj80013F24 { u32 flags; f32 f[16]; } Obj80013F24;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern s32 lbl_801FF610;
void fn_8008F7F0(void);
void fn_8005AC58(u8 *arg0);
void fn_8005ACF0(void *arg0);
void fn_800B7170(s32 *arg0);
void fn_8008B5F0(void);
void fn_800A5ED8(s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
s32 fn_800E8ADC(void);
static inline s32 *pool_get(s32 **fl) {
    s32 *n = *fl;
    s32 *r;
    if (n == 0) {
        r = 0;
    } else {
        r = n + 1;
        *fl = (s32 *)*n;
    }
    return r;
}
typedef struct Obj8001C104 { char pad[0x110]; f32 a, b, c; char pad2[8]; u32 flags; } Obj8001C104;
typedef struct Chan80 { s32 a; s32 b; char pad[0x78]; } Chan80;
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];
#define va_start_(ap, fmt) __builtin_va_info(&ap)
s64 OSGetTime();
int OSDisableInterrupts();
int OSRestoreInterrupts();
static inline void *q_pop(void **head) {
    void **n;
    int en = OSDisableInterrupts();
    n = *head;
    if (n != NULL) {
        *head = *n;
        *n = NULL;
    }
    OSRestoreInterrupts(en);
    return n;
}

static inline void q_push(void **head, void **n) {
    void **p;
    int en = OSDisableInterrupts();
    p = *head;
    if (p != NULL) {
        while (*p != NULL) p = *p;
        *n = NULL;
        *p = n;
    } else {
        *n = NULL;
        *head = n;
    }
    OSRestoreInterrupts(en);
}
typedef struct { u8 pad[0x34]; u32 length; u8 pad2[0]; } FileInfoTmp;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s32 *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Unk801AA3A8;
extern Unk801AA3A8 lbl_801AA3A8;
extern s32 lbl_801FF4A4;
typedef struct RingEnt {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[4];
    u32 unkC;
} RingEnt;

typedef struct RingBuf {
    u8 pad0[0xF8];
    RingEnt *ents;
    u8 padFC[8];
    u32 unk104;
    u32 unk108;
    u32 unk10C;
    u32 unk110;
    u8 pad114[0x1C];
    u32 unk130;
    u8 pad134[0x2A];
    u16 unk15E;
    u16 unk160;
    u16 unk162;
    u16 unk164;
} RingBuf;

typedef struct RingOut {
    u8 pad0[4];
    u32 unk4;
    s32 unk8;
} RingOut;

typedef struct Obj8008AF5C {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0x40];
    s32 unk48;
    s32 unk4C;
    u8 pad50[4];
    s32 unk54;
    u8 pad58[4];
    s32 unk5C;
    u8 pad60[4];
    s32 unk64;
    u8 pad68[4];
    s32 unk6C;
    u8 pad70[4];
    s32 unk74;
    u8 pad78[4];
    f32 unk7C;
    u8 pad80[4];
    f32 unk84;
    u8 pad88[4];
    f32 unk8C;
    u8 pad90[4];
    u8 unk94[0x40];
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    u16 unkE0;
    u8 padE2[2];
    s32 unkE4;
    u8 unkE8;
    u8 unkE9;
    u8 unkEA;
    u8 unkEB;
    s32 unkEC;
    f32 unkF0;
    u8 padF4[4];
    u16 unkF8;
    u8 padFA[2];
    u8 unkFC[0x18];
    u8 unk114[0x10];
    s32 unk124;
    s32 unk128;
} Obj8008AF5C;
static inline void vlsub3(f32 *r, f32 *a, f32 *b) {
    s32 i;
    for (i = 0; i < 3; i++) r[i] = a[i] - b[i];
}
static inline void vlscale3(f32 *r, f32 s) {
    s32 i;
    for (i = 0; i < 3; i++) r[i] *= s;
}
static inline void vladd3(f32 *r, f32 *a) {
    s32 i;
    for (i = 0; i < 3; i++) r[i] += a[i];
}

static inline void vsub3(f32 *r, f32 *a, f32 *b) {
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
    r[2] = a[2] - b[2];
}
static inline void vscale3(f32 *r, f32 *a, f32 s) {
    r[0] = a[0] * s;
    r[1] = a[1] * s;
    r[2] = a[2] * s;
}
static inline void vadd3(f32 *r, f32 *a, f32 *b) {
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
    r[2] = a[2] + b[2];
}

void fn_80036B58(char *, int);
typedef struct PoolEnt { s32 a; f32 *p; f32 x, y, z; } PoolEnt;
typedef struct Obj88 { u8 pad[0x10]; u8 *m10; } Obj88;
typedef struct Obj90 { u8 pad0[0x20]; u8 *m20; u8 pad24[6]; u16 m2A; u8 pad2C[0x5C]; Obj88 *m88; u8 pad8c[4]; PoolEnt *m90; } Obj90;
typedef struct Node { struct Node *next; int unk4; u32 unk8; } Node;
typedef struct Obj6C { s32 f0, f4, f8, fC; void *f10; char *f14; char *f18; } Obj6C;
typedef struct Obj6D { s32 f0; s32 f4; } Obj6D;
typedef struct Seq800B { u32 flags; u32 *data; s32 count; u16 wait; u16 val; s32 last; s32 idx; } Seq800B;
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
typedef struct Hdr { Blk *a; Blk *b; Blk *c; s32 d; s32 e; s32 f; } Hdr;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
typedef struct GEnt8003C { u8 pad[0x104]; s32 f104; u8 pad2[0x68]; } GEnt8003C;
void fn_80041014();
extern s16 lbl_8017F0A0[];
typedef struct { u8 pad0[0x64]; s32 x[9]; s32 y[9]; u8 pad1[0x16C - 0xAC]; s32 z; } P800239;
extern void fn_800239C4();
typedef struct Fn4463C {
    u32 flags;
    char pad04[0x34];
    f32 f38;
    char pad3C[0xC];
    s32 i48;
} Fn4463C;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;
extern f32 lbl_80200710;
extern f32 lbl_80200714;
typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;
typedef struct E64 { u8 pad[0x24]; s32 f24; u8 pad2[0x18]; } E64;
typedef struct SelE { s16 pad0; s16 f2; s16 f4; s16 f6; s16 f8; s16 fA; } SelE;
extern f32 lbl_802013A8;
typedef struct BndA { u8 p0[0x30]; f32 f30; u8 p34[0x10]; f32 f44; } BndA;
typedef struct BndB { u8 p0[0x154]; f32 f154; } BndB;
typedef struct BndD { u8 p0[0x28]; f32 *f28; } BndD;
typedef struct BndC { u8 p0[0x20]; u8 *f20; u8 p24[0x64]; BndD *f88; u8 p8c[4]; f32 *f90; } BndC;
extern s32 lbl_80178B48[];
typedef struct E54 { u8 pad0[0x38]; u32 f38; u8 pad3C[0xc]; s32 f48; } E54;
extern u8 lbl_8020000A;
extern char lbl_80180AFC[];
extern void fn_800135B4(void *, u32);
extern s32 fn_8001345C(void *, s32, s32);
extern s32 fn_80142634(void *);
extern s32 fn_801623A4(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void fn_801628D4(s32, void *, s32, s32);
extern void fn_8000878C(void);
extern s32 fn_8001A3C4(s32, s32);
extern u8 lbl_80181170[];
extern s32 lbl_801FE584;
extern u32 lbl_801A8C34[];
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern void fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
extern s32 fn_80067554(void *);
extern s32 fn_80067ED0(u8 *, s32);
extern u8 lbl_8018508C[];
extern s32 lbl_801FF58C;
s32 fn_80067514();
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern f32 *lbl_801FF46C;
static inline int relRef(u16 *cnt) {
    u16 old;
    if (*cnt == 0xFFFF) {
        return 1;
    }
    old = *cnt;
    *cnt = old - 1;
    return old == 0;
}
extern void fn_80164820(void *);
extern void *fn_8000B380(void);
extern void fn_80164D98(void);
extern void **lbl_801FF470;
extern void fn_8006C8D0(void *, s32, s32, s32);
extern s32 fn_8006D0BC(void *, s32);
extern void *fn_8000F478(s32, s32);
typedef struct Obj8958 { int a; int b; int c; int d; int e; int f; f32 k; f32 l; f32 g; f32 h; f32 i; f32 j; u8 m; u8 n; u8 o; u8 p; u8 q; } Obj8958;
typedef struct LNode { struct LNode *prev; struct LNode *next; struct LObj *obj; } LNode;
typedef struct LObj { int unk0; u32 flags; } LObj;
typedef struct LOwner { char pad[0x14]; u32 flags; LNode *list; } LOwner;
typedef struct FNode { struct FNode *next; void *data; } FNode;
typedef struct PNode { u32 *item; void *unk4; struct PNode *next; } PNode;
typedef struct PHead { u32 unk0; s16 unk4; u32 *unk8; u32 unkC; PNode *unk10; PNode *unk14; } PHead;
typedef struct PLnk { u32 unk0; struct PLnk **unk4; } PLnk;
typedef struct PRing { u32 unk0; u32 unk4; PLnk *unk8; } PRing;
typedef struct PFree { struct PFree *next; } PFree;
typedef struct ZSub { u8 pad[8]; u16 flags; u8 padA[2]; struct ZSub *next; } ZSub;
typedef struct ZNode { u16 id; u8 pad2[6]; struct ZNode *next; u8 padC[0x1C]; ZSub *sub; } ZNode;
typedef struct PEnt { u32 unk0; u32 unk4; void *unk8; void *unkC; void *unk10; char name[0x10]; u32 unk24; u32 unk28; u32 unk2C; u32 unk30; u32 unk34; u32 unk38; u32 unk3C; } PEnt;
extern PHead lbl_801AA428;
void fn_8000F230(void *, const char *);
extern void fn_800EF0E8(void *, u32 *);
typedef struct { char pad0[0x14]; u32 f14; char pad18[8]; } E20;
typedef struct { s32 f0; s32 f4; E20 *f8; } E4;
typedef struct { s32 f0; E4 *f4; char pad8[0x80]; } E88;
typedef struct { s16 f0; s32 f4; void *f8; void *fC; } L440;
typedef struct { u8 pad0[0x14]; u32 f14; u32 f18; u32 f1c; } E5AC;
extern s32 strlen(const char *);
extern s32 lbl_801FF4C0;
extern E88 *lbl_801FF4C8;
extern E88 *lbl_801FF4CC;
extern L440 lbl_801AA440;
extern u32 fn_8000EEAC(u32 *);
extern s32 fn_8000F288(void *, s32);
extern void fn_80149E88(void *, void *, int);
typedef struct Ent12 {
    char pad0[0xB0];
    void *obj;
} Ent12;
extern Node lbl_801A8778;
extern char lbl_801A8760[];
extern Obj8958 lbl_801A8958;
typedef struct Ent8D70 { s32 a, b, c, d, e; f32 x, y; char buf[0x80]; } Ent8D70;
typedef struct { s32 w[7]; s32 a; s32 b; s32 tail[3]; } S384B0;
typedef struct { s32 w[7]; s32 a; s32 b; s32 tail[11]; } S38A74;
extern f32 lbl_80200188, lbl_8020018C, lbl_80200190, lbl_80200194;
extern int fn_80007870();
extern void fn_800ED580(void *, const char *, void *);
typedef struct EN8EC4 { struct EN8EC4 *next; int unk4; int unk8; int unkC; int unk10; } EN8EC4;
extern void fn_80009420(void *, int *, void *);
void fn_8000900C(void);
void fn_8008B22C(void);
void fn_8008C364(void);
extern s32 lbl_80197DB8[];
extern char fn_800BFDD4[];
s32 *fn_80007F88(s32, void *, s32);
s32 fn_8002BBA8(s32 *arg0, u32 arg1);
s32 fn_8002BD0C(S8002BD0C *p, u32 arg);
extern void fn_800C9700(void);
void fn_800C9660(void);
typedef struct { int pad; int state; } St588;

typedef struct Obj38B48 {
    u8 pad0[0x1C];
    s32 state;
    s32 pad20;
    s32 f24;
    s16 h28, h2A, h2C, h2E, h30, h32, h34, h36, h38, h3A, h3C, h3E, h40, h42, h44, h46, h48, h4A, h4C;
} Obj38B48;

typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 fn_80008924(const char *, ...);
typedef struct { f32 x, y, z; } Vec3_;
static inline void getpos2(char *m, Vec3_ *out) {
    Vec3_ v;
    f32 *p = (f32 *)(m + 0x44);
    v.x = p[3]; v.y = p[7]; v.z = p[11];
    out->x = v.x; out->y = v.y; out->z = v.z;
}
static inline Vec3_ getpos(char *m) {
    Vec3_ v;
    f32 *p = (f32 *)(m + 0x44);
    v.x = p[3]; v.y = p[7]; v.z = p[11];
    return v;
}
extern char lbl_801FD888;
extern char lbl_801FD890;
extern char lbl_801FD898;
extern char lbl_801FD88C;
extern char lbl_801FD868;
extern char lbl_801FD870;
extern char lbl_801FD878;
extern char lbl_801FD880;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void fn_80102F84(void *);
extern void fn_80151D14();
void fn_8000A3D0(ObjA3 *);
void fn_8000A6B0(ObjA3 *);
void fn_8000A6E8(ObjA3 *);
void fn_8000A474(ObjA3 *);

extern void fn_801615F4(void *, int, void *);
extern char lbl_801FD918, lbl_801FD920;
extern void fn_8014D598(void *);
extern void fn_8014D808(void *);
extern f32 lbl_802008A0;
typedef struct { s32 pad[3]; s32 n; s32 pad2[3]; struct { u8 pad[0x38]; char *objs; } *g; } St49834;
extern void fn_8014C11C(void *, int);
extern void fn_8014C31C(void *, int);
extern void fn_8014B2F0(void *);
extern void fn_80149CB0(void *);
extern char fn_80010BAC[];
extern s32 lbl_801FF4D0, lbl_801FF4D4, lbl_801FF4DC, lbl_801FF4E0;
extern void *lbl_801FF4D8;
extern void *lbl_801FF4E4;

extern void fn_80102FB0(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
typedef struct ENode { struct ENode *prev; struct ENode *next; } ENode;

extern char lbl_801FE128, lbl_801FE130;
static inline s32 eobj_check2(EObj *o) {
    s32 r;
    if (o == NULL) {
        fn_801615F4(&lbl_801FE128, 0x232, &lbl_801FE130);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

static inline s32 eobj_check(EObj *o) {
    s32 r;
    if (o == NULL) {
        fn_801615F4(&lbl_801FD918, 0x232, &lbl_801FD920);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

extern char lbl_801FEAF8, lbl_801FEB00;
static inline s32 eobj_check4(EObj *o) {
    s32 r;
    if (o == NULL) {
        fn_801615F4(&lbl_801FEAF8, 0x232, &lbl_801FEB00);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

extern char lbl_801FEE00, lbl_801FEE08;
static inline s32 eobj_check3(EObj *o) {
    s32 r;
    if (o == NULL) {
        fn_801615F4(&lbl_801FEE00, 0x232, &lbl_801FEE08);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

typedef struct F92E04Sub { u32 flags; u8 pad4[0x3C]; } F92E04Sub;
typedef struct F92E04B { u8 pad0[0x1C]; f32 f1C; u8 pad20[8]; f32 f28; u8 pad2C[4]; void *f30; F92E04Sub *f34; } F92E04B;
typedef struct F92E04A { u8 pad0[0x14]; u32 f14; u8 pad18[8]; f32 f20; u8 pad24[0x18]; f32 f3C; } F92E04A;
typedef struct F9AA78 { u8 pad0[8]; s16 f8; s16 fA; u8 padC[4]; s32 f10; u8 pad14[0x4C]; s32 f60; s32 f64; s32 f68; s32 f6C; u8 pad70[4]; f32 f74[4]; void *f84; } F9AA78;
typedef struct F92E04 { u8 pad0[0x28]; F92E04A *a; F92E04B *b; } F92E04;

typedef struct Obj14 {
    u32 flags;
    u8 pad4[8];
    f32 unkC;
    u8 pad10[8];
    f32 unk18;
    u8 pad1C[0x18];
    s32 *unk34;
    s32 unk38;
    u8 pad3C[4];
} Obj14;

extern f32 lbl_802002A4;
s32 fn_80014E2C(Obj14 *, s32, s32);
s32 fn_80014E90(Obj14 *, s32, s32, f32);

void fn_80006680(void) {
    M2C_UNK OSInit();
    M2C_UNK fn_80101994();
    M2C_UNK fn_8010580C();
    OSInit();
    fn_80101994();
    fn_8010580C();
}

void fn_800066A8(void) {
    M2C_UNK fn_8000B22C();
    fn_8000B22C();
}

void fn_800066C8(s32 arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF460;
    extern s32 fn_800F7A5C(s32, s32);
    extern void fn_80007778(void *, s32, s32);
    extern void OSGetArenaLo(void);
    extern void OSGetArenaHi(void);
    lbl_801FF460 = fn_800F7A5C(arg0, 4);
    fn_80007778(lbl_801A8760, lbl_801FF460, arg0);
    OSGetArenaLo();
    OSGetArenaHi();
}

void fn_80006718(void) {
    extern char lbl_801A8760[];
    extern void *fn_80007870(void *, s32);
    extern f32 fn_800EFEE4(f32);
    extern f32 fn_800F04D8(f32);
    extern f32 *lbl_801FF46C;
    extern s16 *lbl_801FF468;
    extern f32 lbl_80200100, lbl_80200104, lbl_80200108, lbl_8020010C, lbl_80200110;
    int i;
    f32 e, d, c, b, a;
    lbl_801FF46C = fn_80007870(lbl_801A8760, 0x10000);
    lbl_801FF468 = fn_80007870(lbl_801A8760, 0x1002);
    a = lbl_80200100; b = lbl_80200104; c = lbl_80200108;
    for (i = 0; i < 0x4000; i++) {
        lbl_801FF46C[i] = fn_800F04D8(a * ((b * (f32)i) / c));
    }
    d = lbl_8020010C; e = lbl_80200110;
    for (i = 0; i < 0x800; i++) {
        lbl_801FF468[i] = (s16)(d * fn_800EFEE4((f32)i / e));
    }
    lbl_801FF468[0x800] = 0x2000;
}

void fn_80006BA0(void *arg0) {
    M2C_UNK fn_80006854(f32, f32);
    fn_80006854(M2C_FIELD(arg0, f32 *, 8), M2C_FIELD(arg0, f32 *, 0));
}

void fn_80006BC8(void *arg0) {
    extern f32 lbl_80200120;
    extern f64 lbl_80200128;
    extern f64 lbl_80200130;
    f32 x = M2C_FIELD(arg0, f32 *, 0);
    f32 z = M2C_FIELD(arg0, f32 *, 8);
    f32 a = x * x;
    f32 b = z * z;
    f32 d = a + b;
    if (d > lbl_80200120) {
        volatile f32 y;
        f64 r = __frsqrte(d);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        y = (f32) ((f64) d * r);
        d = y;
    }
    fn_80006854(M2C_FIELD(arg0, f32 *, 4), d);
}

void fn_80006C5C(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[b & 0x3FFF];
    out[2] = lbl_801FF46C[a & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
}

extern f32 *lbl_801FF46C;
extern f32 lbl_80200120, lbl_80200138, lbl_8020013C;
void fn_80006CBC(f32 *out, s32 x, s32 y, f32 scale) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[b & 0x3FFF];
    out[2] = lbl_801FF46C[a & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[0] *= scale;
    out[1] *= scale;
    out[2] *= scale;
}

void fn_80006D40(f32 *v, f32 *w, f32 k) {
    extern f32 lbl_80200120, lbl_80200138, lbl_8020013C;
    f32 dot = w[0] * v[0] + w[1] * v[1] + w[2] * v[2];
    f32 t;
    if (dot >= lbl_80200120) {
        return;
    }
    {
        f32 *py = &v[1];
        f32 *pz = &v[2];
        t = dot * lbl_80200138;
        v[0] += w[0] * t;
        v[1] += w[1] * t;
        v[2] += w[2] * t;
        k = lbl_8020013C - k;
        v[0] *= k;
        *py *= k;
        *pz *= k;
    }
}

void fn_80006DDC(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_80200100;
    extern f32 lbl_80200120;
    extern f64 lbl_80200128;
    extern f64 lbl_80200130;
    extern f32 lbl_80200144;
    f32 d;
    arg0[2] = lbl_80200144 * (f32) fn_80006854(arg1[1], arg1[0]);
    d = arg1[1] * arg1[1] + arg1[0] * arg1[0];
    if (d > lbl_80200120) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        s = (f32) ((f64) d * r);
        d = s;
    }
    arg0[1] = lbl_80200144 * (f32) fn_80006854(-arg1[2], d);
    arg0[0] = lbl_80200100 * arg1[3];
}

void fn_80006EF4(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_80200120;
    extern f64 lbl_80200128;
    extern f64 lbl_80200130;
    extern f32 lbl_80200140;
    f32 y = arg1[1];
    f32 d;
    arg0[1] = lbl_80200140 * (f32) fn_80006854(arg1[2], y);
    d = y * y + arg1[2] * arg1[2];
    if (d > lbl_80200120) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        s = (f32) ((f64) d * r);
        d = s;
    }
    arg0[0] = lbl_80200140 * (f32) fn_80006854(d, arg1[0]);
    arg0[2] = lbl_80200120;
    arg0[3] = arg1[3];
}

extern f32 *lbl_801FF46C;
extern f32 lbl_80200148;
extern u8 lbl_801FF338, lbl_801FF33C;
extern u8 *lbl_801FF340;
extern s16 lbl_801AA188[];
extern u8 lbl_801FAEA0[];
void fn_8000700C(f32 *out, f32 *in) {
    f32 *tbl = lbl_801FF46C;
    s32 a = ((s32)(lbl_80200148 * in[0]) + 2) >> 2;
    s32 b = ((s32)(lbl_80200148 * in[1]) + 2) >> 2;
    f32 c = tbl[a & 0x3FFF];
    f32 d = tbl[(a + 0x1000) & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = d;
    out[1] = c * e;
    out[2] = c * f;
    out[3] = in[3];
}

void fn_8000709C(void) {
    void fn_80009A48();
    void fn_801505FC();
    void fn_8014FA00(void *);
    extern char fn_800098EC[];
    fn_80009A48(0);
    fn_801505FC(0);
    fn_8014FA00(fn_800098EC);
    lbl_801FF340 = &lbl_801FF338;
}

void fn_800070DC(void) {
    M2C_UNK fn_8014FA00(M2C_UNK);
    fn_801505FC(1);
    fn_8014FA00(0);
}

u8 fn_80007108(void) {
    s32 fn_801507F8();
    void fn_80157650();
    void fn_801576A8();
    void fn_801577BC();
    extern s16 lbl_801AA188[];
    u8 r;

    if (lbl_801AA188[0] != 0) {
        fn_801577BC();
    }
    if (lbl_801AA188[0] != 0) {
        fn_80157650();
    }
    do {
        r = fn_801507F8();
    } while (r == 0);
    if (lbl_801AA188[0] != 0) {
        fn_801576A8();
    }
    return r;
}

void fn_80007178(void) {
    s32 t = *(s32 *)(lbl_801A8D78 + 0x38);
    s32 fn_80150484();
    void fn_80007624();
    void fn_8014F608();
    void fn_80007628();
    void fn_8014F6A8();
    void fn_80157744();
    void fn_80150234();
    void fn_80008310();
    void fn_800A3E4C();
    *(s32 *)(lbl_801A8D78 + 0x38) = t + 1;
    fn_80007624(0, t, lbl_801A8D78);
    if (fn_80150484() != 0) {
        lbl_801FF340 = &lbl_801FF33C;
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            fn_8014F608(0);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                fn_80157744();
            }
        } else {
            fn_8014F608(1);
            fn_80007628(0);
            fn_8014F6A8();
            fn_80150234(1);
            fn_8014F608(2);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                fn_80157744();
            }
        }
        fn_80008310(0x19, 0x1E);
        lbl_801FF340 = &lbl_801FF338;
    }
    fn_800A3E4C();
}

extern f32 lbl_80200120, lbl_80200138, lbl_8020013C;
void fn_8000726C(void) {
    void fn_801576D0();
    s32 fn_80150484();
    void fn_801504D4();
    void fn_80150234();
    void fn_801502DC();
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    if (lbl_801AA188[0] != 0) {
        fn_801576D0();
    }
    if (fn_80150484() != 0) {
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            fn_801504D4();
            fn_80150234(0);
            fn_801502DC();
            return;
        }
        fn_801504D4();
        fn_80150234(2);
        fn_801502DC();
    }
}

void fn_800072EC(void) {
    void fn_801576D0();
    s32 fn_80150484();
    void fn_801504D4();
    void fn_80150234();
    void fn_801502DC();
    void fn_80007624();
    void fn_8014F608();
    void fn_80007628();
    void fn_8014F6A8();
    void fn_80157744();
    void fn_80008310();
    void fn_800A3E4C();
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    s32 *p = (s32 *)lbl_801A8D78;
    p[14]++;
    if (lbl_801AA188[0] != 0) {
        fn_801576D0();
    }
    fn_80007624(0);
    if (fn_80150484() != 0) {
        lbl_801FF340 = &lbl_801FF33C;
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            fn_8014F608(0);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                fn_80157744();
            }
            fn_80008310(0x19, 0x1E);
            fn_801504D4();
            fn_80150234(0);
            fn_801502DC();
        } else {
            fn_8014F608(1);
            fn_80007628(0);
            fn_8014F6A8();
            fn_80150234(1);
            fn_8014F608(2);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                fn_80157744();
            }
            fn_80008310(0x19, 0x1E);
            fn_801504D4();
            fn_80150234(2);
            fn_801502DC();
        }
        lbl_801FF340 = &lbl_801FF338;
    }
    fn_800A3E4C();
}

void fn_80007420(void) {
    s32 fn_80145110();
    void fn_801450D8(s32, s32);
    void fn_80145064(s32, s32);
    void fn_80144F78(s32, void *);
    void fn_80144F24(s32, void *);
    void fn_80145030(s32, f32, f32, f32, f32);
    void fn_80144F5C(s32, s32, s32, s32, s32);
    void fn_80143814(s32, f32 *);
    void fn_8014373C(s32, f32 *);
    void fn_80144888(s32, f32);
    void fn_80144EEC(s32, f32);
    void fn_80144F14(s32, f32);
    void fn_801450B4(s32, f32, f32, f32, f32);
    void fn_80164D64(s32, s32, s32);
    void fn_801647FC(void *);
    void fn_800086DC(s32, s32);
    extern f32 lbl_80200150;
    extern f32 lbl_80200154;
    extern f32 lbl_80200158;
    extern f32 lbl_8020015C;
    extern f32 lbl_80200160;
    extern f32 lbl_80200164;
    f32 v[3];
    u8 sp1c[16];
    u8 sp14[8];
    u8 sp8[12];
    s32 o;
    f32 *p;

    o = fn_80145110();
    fn_801450D8(o, 0);
    fn_80145064(o, 3);
    fn_80144F78(o, sp1c);
    fn_80144F24(o, sp14);
    fn_80145030(o, lbl_80200150, lbl_80200154, lbl_80200150, lbl_80200158);
    fn_80144F5C(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_80200150;
    p[1] = lbl_80200150;
    p[2] = lbl_8020015C;
    fn_80143814(o, p);
    p[0] = lbl_80200150;
    p[1] = lbl_80200150;
    p[2] = lbl_80200150;
    fn_8014373C(o, p);
    fn_80144888(o, lbl_80200150);
    fn_80144EEC(o, lbl_80200160);
    fn_80144F14(o, lbl_80200164);
    fn_801450B4(o, lbl_80200150, lbl_80200158, lbl_80200150, lbl_80200154);
    lbl_801FF470 = (void **)o;
    fn_80164D64(2, 1, 0);
    fn_801647FC(&fn_8000B380);
    fn_801647FC(&fn_80164D98);
    fn_800086DC(0, 0x100);
}

extern void fn_8000878C(void);
extern void fn_80164820(void *);
extern void fn_80164D98(void);
extern void **lbl_801FF470;
void fn_80007564(void) {
    void **obj;
    fn_8000878C();
    fn_80164820(fn_8000B380);
    fn_80164820(fn_80164D98);
    obj = lbl_801FF470;
    if (obj != NULL) {
        int r = (*(u16 *)((u8 *)obj + 4) == 0xFFFF);
        if (r != 0) {
        } else {
            u16 old = *(u16 *)((u8 *)obj + 4);
            *(u16 *)((u8 *)obj + 4) = old - 1;
            r = old == 0;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
}

void fn_80007624() {

}

void fn_80007678(s32);
void fn_80007628(s32 arg0) {
    void fn_8000E9FC();
    void fn_8016360C();
    if (*(u32 *)((u8 *)lbl_801A8D78 + 0x1370) & 1) {
        fn_8000E9FC();
    } else {
        fn_8016360C();
    }
    fn_80007678(arg0);
}

void fn_80007678(s32 arg0) {
    M2C_UNK fn_80007BB0(char *, s32, s32);
    M2C_UNK fn_80008EC4();
    M2C_UNK fn_8014366C();
    M2C_UNK fn_801450B4(void *, f32, f32, f32, f32);
    M2C_UNK fn_801648A8();
    M2C_UNK fn_80164C90();
    extern s16 lbl_801AA188[];
    extern f32 lbl_80200150;
    extern f32 lbl_80200154;
    extern f32 lbl_80200158;
    extern f32 lbl_80200168;
    extern f32 lbl_8020016C;
    extern f32 lbl_80200170;
    extern f32 lbl_80200174;
    s32 var_r31;

    var_r31 = arg0;
    if (!(M2C_FIELD(lbl_801AA188, s32 *, 4) & 0x40)) {
        var_r31 |= 3;
    }
    if (lbl_801AA188[0] == 0) {
        var_r31 |= 3;
    }
    if (lbl_801AA188[0] == 1) {
        var_r31 |= 2;
    }
    if (!(var_r31 & 1)) {
        fn_801450B4(lbl_801FF470, lbl_80200168, lbl_8020016C, lbl_80200170, lbl_80200174);
        fn_801434BC(lbl_801FF470);
        fn_80164C90();
        fn_801648A8();
    }
    if (!(var_r31 & 2)) {
        fn_801450B4(lbl_801FF470, lbl_80200150, lbl_80200158, lbl_80200150, lbl_80200154);
        fn_801434BC(lbl_801FF470);
        fn_80007BB0(lbl_801A8760, 0x14, 0x1C6);
    }
    if (!(var_r31 & 4)) {
        fn_801450B4(lbl_801FF470, lbl_80200150, lbl_80200158, lbl_80200150, lbl_80200154);
        fn_801434BC(lbl_801FF470);
        fn_80008EC4();
        fn_8014366C();
    }
}

void *memset(void *, int, unsigned long);
void fn_80007778(Hdr *arg0, Blk *arg1, s32 arg2) {
    memset(arg1, 0, arg2);
    arg0->e = 1;
    arg0->c = arg1;
    arg0->b = arg1;
    arg0->d = 0;
    arg1->c = 0;
    arg1->b = (Blk *)&arg0->b;
    arg1->a = (Blk *)&arg0->b;
    arg1->size = arg2;
    arg0->f = arg2;
    arg0->a = arg1;
}

void fn_800077F8(arg0, arg1)
Blk **arg0;
Blk *arg1;
{
    Blk *p = arg1[-2].a;
    Blk *blk = arg1 - 2;
    Blk *next = blk->b;
    Blk *pa = p->a;
    blk->c = 0;
    *arg0 = blk;
    if (next->c == 0) {
        *arg0 = next;
        next->a = blk->a;
        next->size += blk->size;
        p->b = next;
        blk = next;
    }
    if (p->c == 0) {
        blk->a = p->a;
        blk->size += p->size;
        pa->b = blk;
    }
}

int fn_80007870(arg0, arg1)
Blk **arg0;
s32 arg1;
{
    Blk *start = *arg0;
    Blk *b = start;
    Blk *n;
    u32 want = (arg1 + 0x1F) & ~0x1F;
    int ret;
    for (;;) {
        if (b->c == 0) {
            u32 avail = b->size - 0x20;
            if (avail >= want) {
                u32 rest = avail - want;
                if (rest >= 0x60) {
                    n = (Blk *)((u8 *)b + want + 0x20);
                    n->c = 0;
                    n->b = b;
                    n->a = b->a;
                    n->size = rest;
                    b->a->b = n;
                    b->size = want + 0x20;
                    b->a = n;
                }
                b->c = 1;
                *arg0 = b->a;
                ret = (int)((u8 *)b + 0x20);
                break;
            }
        }
        b = b->a;
        if (b == start) {
            ret = 0;
            break;
        }
    }
    return ret;
}

void *fn_8000790C(char *heap, s32 size) {
    s32 asz = (size + 0x1F) & ~0x1F;
    HeapBlk *head = (HeapBlk *)(heap + 4);
    HeapBlk *cur = head;
    HeapBlk *best = NULL;
    u32 bestSize = 0;
    HeapBlk *nb;
    do {
        if (cur->used == 0 && bestSize < cur->size) {
            bestSize = cur->size;
            best = cur;
        }
        cur = cur->next;
    } while (cur != head);
    if (best == NULL || bestSize < (u32)(asz + 0x40)) {
        return NULL;
    }
    nb = (HeapBlk *)((char *)best + bestSize - asz - 0x20);
    nb->used = 1;
    nb->prev = best;
    nb->next = best->next;
    nb->size = asz + 0x20;
    best->next->prev = nb;
    best->size = bestSize - asz - 0x20;
    best->next = nb;
    return (char *)nb + 0x20;
}

void *fn_800079B4(void *arg0, void *arg1, int arg2) {
    extern void fn_800077F8(void *, void *);
    extern void *fn_80007870(void *, u32);
    extern void *memcpy(void *, const void *, u32);
    void *r;
    u32 sz = (arg2 + 0x1F) & ~0x1F;
    if (arg1 == 0) {
        r = fn_80007870(arg0, sz);
    } else {
        fn_800077F8(arg0, arg1);
        r = fn_80007870(arg0, sz);
        if (arg1 != r) {
            memcpy(r, arg1, sz);
        }
    }
    return r;
}

u32 fn_80007A48(char *arg0) {
    char *p = arg0 + 4;
    char *start = p;
    u32 best = 0;
    do {
        if (*(int *)(p + 0xC) == 0) {
            u32 t = *(u32 *)(p + 8) - 0x40;
            if (best < t) best = t;
        }
        p = *(char **)p;
    } while (p != start);
    return best;
}

void fn_80007A84(void *arg0) {
    AllocNode *head = (AllocNode *)((char *)arg0 + 4);
    AllocNode *n = head;
    u32 max1, max2;
    do {
        switch (n->unkC) {
        case 0:
            break;
        case 1:
            break;
        }
        n = n->next;
    } while (n != head);
    n = head;
    max1 = 0;
    do {
        if (n->unkC == 0) {
            u32 s = n->unk8 - 0x40;
            if (max1 < s) max1 = s;
        }
        n = n->next;
    } while (n != head);
    n = head;
    max2 = 0;
    do {
        if (n->unkC == 0) {
            u32 s = n->unk8 - 0x40;
            if (max2 < s) max2 = s;
        }
        n = n->next;
    } while (n != head);
}

s32 fn_80007B18(void *arg0) {
    s32 z = 0;
    s32 cnt = 0;
    AllocNode *n = (AllocNode *)((char *)arg0 + 4);
    AllocNode *head = (AllocNode *)((char *)arg0 + 4);
    do {
        switch (n->unkC) {
        case 0:
            cnt++;
            break;
        case 1:
            break;
        default:
            *(s32 *)1 = z;
            break;
        }
        n = n->next;
    } while (n != head);
    return cnt;
}

s32 fn_80007B64(s32 arg0) {
    Node *head = (Node *)(arg0 + 4);
    Node *p = head;
    s32 a = 0;
    s32 z = 0;
    do {
        switch (*(s32 *)((char *)p + 0xC)) {
        case 1:
            a++;
            break;
        case 0:
            break;
        default:
            *(s32 *)1 = z;
            break;
        }
        p = p->next;
    } while (p != head);
    return a;
}

void fn_80007BB0(char *arg0, s32 arg1, s32 arg2) {
    void fn_80118498(s32, s32);
    void fn_801189AC(s32, s32, s32, s32, s32);
    void fn_80119668(s32, s32, s32);
    void fn_8011DC60(void *, s32);
    void fn_8011DCDC(s32);
    void fn_8013CC18(s32);
    void fn_8013CCF0(s32, s32);
    void fn_8013CEDC(s32, s32);
    void fn_8014428C(s32, void *);
    s32 fn_80145108();
    void fn_801472A8();
    char sp14[0x30];
    u32 unit;
    Fn7BB0Node *head, *n;
    char *base;
    u32 total;
    total = *(u32 *)(arg0 + 0x14);
    base = *(char **)(arg0 + 4);
    fn_801472A8();
    fn_8011DCDC(0);
    fn_8014428C(fn_80145108(), sp14);
    fn_8011DC60(sp14, 0);
    fn_8013CC18(0x68000002);
    fn_801189AC(0, 9, 0, 4, 0);
    fn_801189AC(0, 0xB, 1, 5, 0);
    fn_80118498(9, 1);
    fn_80118498(0xB, 1);
    fn_8013CCF0(0x10, 5);
    fn_8013CEDC(0x20, 5);
    unit = total / 600;
    n = (Fn7BB0Node *)(arg0 + 4);
    head = n;
    do {
        if (n->unkC == 0) {
            u32 w = n->unk8 / unit;
            u32 x;
            fn_80119668(0xA8, 0, 2);
            x = arg1 + ((u32)((char *)n - base) / unit);
            *(volatile f32 *)0xCC008000 = (f32)x;
            *(volatile f32 *)0xCC008000 = (f32)arg2;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile f32 *)0xCC008000 = (f32)(w + x);
            *(volatile f32 *)0xCC008000 = (f32)arg2;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
        }
        n = n->next;
    } while (n != head);
}

s32 fn_80007D6C(void *arg1, s32 arg2) {
    extern s32 fn_8000BB90();
    s32 temp_r6;

    if (arg1 == NULL) {
        return 0;
    }
    temp_r6 = M2C_FIELD(arg1, s32 *, -0x18);
    return fn_8000BB90(arg2, temp_r6 - 0x20, temp_r6);
}

#pragma dont_inline on
s32 fn_80007DA8(void *arg0, s32 arg1) {
    if ((u32)arg1 == 0U) {
        return 0;
    }
    return *(s32 *)(arg1 - 0x18) - 0x20;
}
#pragma dont_inline reset

void fn_80007E34(Pool *arg0, s32 arg1, s32 arg2);
s32 fn_80007DC4(s32 arg0, s32 arg1) {
    Pool *r = (Pool *)fn_80007870(lbl_801A8760, (((arg1 + 0x1F) & ~0x1F) + 4) * arg0 + 0x10);
    fn_80007E34(r, arg0, arg1);
    return (s32)r;
}

void fn_80007E34(Pool *arg0, s32 arg1, s32 arg2) {
    s32 size;
    s32 stride;
    u32 n;
    char *p;

    size = (arg2 + 0x1F) & ~0x1F;
    arg0->size = size;
    n = arg1 - 1;
    p = (char *)arg0 + 0x10;
    arg0->count = arg1;
    stride = size + 4;
    arg0->first = (void **)p;
    arg0->head = arg0->first;
    for (; n != 0; n--) {
        char *next = p + stride;
        *(char **)p = next;
        p = next;
    }
    *(void **)p = NULL;
}

#pragma dont_inline on
s32 *fn_80007EFC(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)fn_80007870(lbl_801A8760, arg2 + 0x10);
    AllocNode *next;
    AllocNode *head;
    if (n == NULL) {
        return NULL;
    }
    head = (AllocNode *)&lbl_801A8778 + arg0;
    next = head->next;
    n->next = next;
    n->prev = head;
    next->prev = n;
    head->next = n;
    n->unk8 = (s32)arg1;
    n->unkC = 0;
    return (s32 *)(n + 1);
}
#pragma dont_inline on
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)fn_80007870(lbl_801A8760, arg2 + 0x10);
    AllocNode *tail;
    AllocNode *next;
    AllocNode *base;
    if (n == NULL) {
        return NULL;
    }
    base = (AllocNode *)&lbl_801A8778;
    tail = base[(arg0 + 1) % 30].prev;
    next = tail->next;
    n->next = next;
    n->prev = tail;
    next->prev = n;
    tail->next = n;
    n->unk8 = (s32)arg1;
    n->unkC = 0;
    return (s32 *)(n + 1);
}

void fn_80008040(s32 arg0, s32 arg1) {
    void fn_80007DC4(s32, s32);
    fn_80007DC4(arg0, arg1 + 0x10);
}

#pragma dont_inline reset

s32 *fn_80008064(s32 arg0, s32 arg1, AllocNode **arg2) {
    AllocNode *n;
    AllocNode *tail;
    AllocNode *next;
    AllocNode *head = *arg2;
    AllocNode *base;
    if (head == NULL) {
        n = NULL;
    } else {
        n = (AllocNode *)((char *)head + 4);
        *arg2 = *(AllocNode **)head;
    }
    if (n == NULL) {
        return NULL;
    }
    base = (AllocNode *)&lbl_801A8778;
    tail = (base + (arg0 + 1) % 30)->prev;
    next = tail->next;
    n->next = next;
    n->prev = tail;
    next->prev = n;
    tail->next = n;
    n->unk8 = arg1;
    n->unkC = 0;
    n->unkC = (s32)arg2;
    return (s32 *)(n + 1);
}

void fn_800080FC(void) {
    extern s32 lbl_801FF478;
    AllocNode *p = (AllocNode *)&lbl_801A8778;
    s32 i;
    lbl_801FF478 = 0;
    p->next = p;
    p->prev = p;
    p->unk8 = 0;
    p->unkC = 0;
    for (i = 0; i < 29; i++) {
        AllocNode *n = p + 1;
        AllocNode *next = p->next;
        n->next = next;
        n->prev = p;
        next->prev = n;
        p->next = n;
        n->unk8 = 0;
        n->unkC = 0;
        p = n;
    }
}

void fn_800082A8(void) {
    Node *p = &lbl_801A8778;
    Node *next;
    s32 pad[2];
    for (;;) {
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            ((ObjA3 *)p)->f8((char *)p + 0x10, 0);
        }
        if (next == &lbl_801A8778) break;
        p = next;
    }
}

void fn_80008310(s32 a, s32 b) {
    Node *q;
    Node *p = (Node *)((char *)&lbl_801A8778 + a * 16);
    s32 i;
    s32 pad[2];
    for (i = a; i < b; i++) {
        q = p;
        for (;;) {
            q = q->next;
            if (((ObjA3 *)q)->f8 == NULL) break;
            ((ObjA3 *)q)->f8((char *)q + 0x10, 0);
        }
        p = (Node *)((char *)p + 0x10);
    }
}

void fn_800083A0(void *arg0) {
    if (*(void (**)(void *, s32))((char *)arg0 - 8) != NULL) {
        (*(void (**)(void *, s32))((char *)arg0 - 8))(arg0, 0);
    }
}

s32 fn_800083D4(void) {
    extern s32 lbl_801FF478;
    lbl_801FF478 += 1;
    return lbl_801FF478;
}

s32 fn_800083E8(s32 arg0) {
    extern s32 lbl_801FF478;
    Node *p;
    Node *next;
    s32 r;
    s32 pad[2];
    r = -1;
    lbl_801FF478 = 0;
    p = (Node *)&lbl_801A8778;
    for (;;) {
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            r = ((s32 (*)(void *, s32))((ObjA3 *)p)->f8)((char *)p + 0x10, arg0);
        }
        if (next == (Node *)&lbl_801A8778) break;
        p = next;
    }
    return r;
}

s32 fn_80008468(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF478;
    Node *p;
    Node *next;
    s32 r;
    s32 pad[2];
    r = -1;
    lbl_801FF478 = 0;
    p = (Node *)&lbl_801A8778;
    for (;;) {
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            r = ((s32 (*)(void *, s32))((ObjA3 *)p)->f8)((char *)p + 0x10, arg0);
            if (arg1 != 0 && lbl_801FF478 >= arg1) break;
        }
        if (next == (Node *)&lbl_801A8778) break;
        p = next;
    }
    return r;
}

s32 fn_80008508(void *arg0) {
    s32 (*f)() = *(s32 (**)())((char *)arg0 - 8);
    s32 r;
    if (f != NULL) {
        r = f();
    } else {
        r = -1;
    }
    return r;
}

void *fn_80008628(u32 arg0) {
    Node *p = &lbl_801A8778;
    for (;;) {
        p = p->next;
        if (p == &lbl_801A8778) break;
        if (p->unk8 == arg0) return (char *)p + 0x10;
    }
    return NULL;
}

int fn_8000865C(void) {
    Node *p = &lbl_801A8778;
    int n = 0;
    for (;;) {
        p = p->next;
        if (p == &lbl_801A8778) break;
        if (p->unk8 != 0) n++;
    }
    return n;
}

#pragma dont_inline on
void fn_80008690(Node *head) {
    Node *p = head;
    for (;;) {
        p = p->next;
        if (p->unk8 == 0 && p == head) break;
    }
}
#pragma dont_inline reset

void fn_800086B4(void) {
    fn_80008690(&lbl_801A8778);
}

int fn_800086DC(int arg0, int arg1) {
    int zero = 0;
    lbl_801A8958.a = zero;
    lbl_801A8958.b = arg0;
    lbl_801A8958.d = arg1;
    lbl_801A8958.e = fn_80007870(lbl_801A8760, arg1 * 0x9C, lbl_801A8760);
    lbl_801A8958.g = lbl_80200188;
    lbl_801A8958.h = lbl_8020018C;
    lbl_801A8958.i = lbl_80200190;
    lbl_801A8958.j = lbl_80200190;
    lbl_801A8958.m = 0xC;
    lbl_801A8958.n = 0xFF;
    lbl_801A8958.o = 0xFF;
    lbl_801A8958.p = 0xFF;
    lbl_801A8958.q = 0xFF;
    lbl_801A8958.f = lbl_801A8958.e;
    lbl_801A8958.c = zero;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return lbl_801A8958.e;
}

void fn_8000878C(void) {
    void fn_800077F8(void *, u32);
    if ((u32) lbl_801A8958.e != 0) {
        fn_800077F8(lbl_801A8760, lbl_801A8958.e);
    }
    lbl_801A8958.e = 0;
}

void fn_800087DC(s32 arg0, s32 arg1) {
    lbl_801A8958.k = (f32) arg0;
    lbl_801A8958.l = (f32) arg1;
}

void fn_80008828(s32 arg0) {
    lbl_801A8958.l = (f32) arg0;
}

void fn_8000885C(s32 arg0, s32 arg1, s32 arg2) {
    extern char lbl_801FD860;
    extern char lbl_801FD864;
    if (arg2 != 0) {
        fn_80008924(&lbl_801FD860);
    } else {
        fn_80008924(&lbl_801FD864);
    }
    lbl_801A8958.k = (f32) arg0;
    lbl_801A8958.l = (f32) arg1;
}

void fn_800088F4(u8 a, u8 b, u8 c, u8 d) {
    lbl_801A8958.n = a;
    lbl_801A8958.o = b;
    lbl_801A8958.p = c;
    lbl_801A8958.q = d;
}

extern char lbl_801FD860;
extern char lbl_801FD864;
void fn_80008910(f32 a, f32 b) {
    lbl_801A8958.i = a;
    lbl_801A8958.j = b;
}

s32 fn_80008924(const char *fmt, ...) {
    Ent8D70 *e;
    VaList ap;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    *(u8 *)((char *)e + 0x10) = lbl_801A8958.n;
    *(u8 *)((char *)e + 0x11) = lbl_801A8958.o;
    *(u8 *)((char *)e + 0x12) = lbl_801A8958.p;
    *(u8 *)((char *)e + 0x13) = lbl_801A8958.q;
    e->x = lbl_801A8958.i;
    e->y = lbl_801A8958.j;
    va_start_(ap, fmt);
    fn_800ED580(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

s32 fn_80008AA0(s32 arg0, const char *fmt, ...) {
    Ent8D70 *e;
    VaList ap;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    e->e = arg0;
    e->x = lbl_801A8958.i;
    e->y = lbl_801A8958.j;
    va_start_(ap, fmt);
    fn_800ED580(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

s32 fn_80008BFC(const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    Ent8D70 *e;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    *(u8 *)((char *)e + 0x10) = lbl_801A8958.n;
    *(u8 *)((char *)e + 0x11) = lbl_801A8958.o;
    *(u8 *)((char *)e + 0x12) = lbl_801A8958.p;
    *(u8 *)((char *)e + 0x13) = lbl_801A8958.q;
    e->x = x;
    e->y = y;
    va_start_(ap, fmt);
    fn_800ED580(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

extern void fn_800ED580(void *, const char *, void *);
s32 fn_80008D70(s32 arg0, const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    Ent8D70 *e;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    e->e = arg0;
    e->x = x;
    e->y = y;
    va_start_(ap, fmt);
    fn_800ED580(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

void fn_80008EC4(void) {
    int sp8;
    int *sp;
    EN8EC4 *p;
    f32 k;
    lbl_801A8958.g = lbl_80200188;
    lbl_801A8958.k = lbl_80200188;
    lbl_801A8958.l = lbl_80200188;
    if (lbl_801A8958.c != 0) {
        p = (EN8EC4 *)lbl_801A8958.e;
        sp = &sp8;
        k = lbl_80200194;
        for (; p != 0; p = p->next) {
            if (p->unk4 == 0) {
                if (k != (f32)p->unk8) {
                    lbl_801A8958.g = lbl_801A8958.k = (f32)p->unk8;
                }
                if (k != (f32)p->unkC) {
                    lbl_801A8958.l = (f32)p->unkC;
                }
                fn_8000900C();
                sp8 = p->unk10;
                fn_80009420((char *)p + 0x1C, sp, p);
            }
        }
    }
}

void fn_80008FE4(void) {
    lbl_801A8958.f = lbl_801A8958.e;
    lbl_801A8958.c = 0;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
}

void fn_8000900C(void) {
    M2C_UNK fn_80118498(M2C_UNK, M2C_UNK);
    M2C_UNK fn_801189AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8011DC60(M2C_UNK *, M2C_UNK);
    M2C_UNK fn_8011DCDC(M2C_UNK);
    M2C_UNK fn_8013CC18(M2C_UNK);
    M2C_UNK fn_8013CCF0(u8, M2C_UNK);
    M2C_UNK fn_8013CEDC(u8, M2C_UNK);
    M2C_UNK fn_8014428C(M2C_UNK, M2C_UNK *);
    M2C_UNK fn_80145108();
    M2C_UNK fn_801472A8();
    M2C_UNK sp8[12];

    fn_801472A8();
    fn_8011DCDC(0);
    fn_8014428C(fn_80145108(), sp8);
    fn_8011DC60(sp8, 0);
    fn_8013CCF0(lbl_801A8958.m, 5);
    fn_8013CEDC(lbl_801A8958.m, 5);
    fn_8013CC18(0x68000002);
    fn_801189AC(0, 9, 0, 4, 0);
    fn_801189AC(0, 0xB, 1, 5, 0);
    fn_80118498(9, 1);
    fn_80118498(0xB, 1);
}

void fn_8000984C(void) {
    fn_80151974(5, lbl_801A8990, 0xC, lbl_801A8990 + 0x104);
    fn_80151E08(3);
    *(Blk32 *)(lbl_801A8990 + 0x284) = *(Blk32 *)lbl_8017B838;
    fn_80009920((u8 *)1);
    fn_80009A6C();
    OSGetResetCode();
}

void fn_800098EC(void) {
    extern void fn_80150834(s32, void *);
    s32 v = *(s32 *)(lbl_801A8D78 + 0x30);
    *(s32 *)(lbl_801A8D78 + 0x30) = v + 1;
    fn_80150834(v, lbl_801A8D78);
}

extern u8 lbl_8017B838[];
extern u8 lbl_8017B858[];
extern u8 lbl_801A8C14[];
extern u8 lbl_801A8990[];
extern u8 lbl_801FB098[];
extern u8 *lbl_801FF490;
extern u8 *lbl_801FF494;
u8 *fn_80009974(u8 *arg0);
void fn_80151974(s32, void *, s32, void *);
void fn_80151E08(s32);
void fn_80009920(u8 *arg0);
void fn_80009A6C(void);
void OSGetResetCode(void);
void fn_80009920(u8 *arg0) {
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = lbl_801A8C14;
    }
    lbl_801FF494 = arg0;
    fn_80009974(arg0);
}

extern u8 lbl_8017B858[];
extern u8 lbl_801A8C14[];
extern u8 lbl_801FB098[];
extern u8 *lbl_801FF490;
extern u8 *lbl_801FF494;
void fn_80151974(s32, void *, s32, void *);
void fn_80151E08(s32);
void fn_80009920(u8 *arg0);
void fn_80009A6C(void);
void OSGetResetCode(void);
u8 *fn_80009974(u8 *arg0) {
    u8 *prev = lbl_801FF490;
    if (arg0 == NULL) {
        arg0 = lbl_801FF494;
    }
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = lbl_801A8C14;
    }
    lbl_801FF490 = arg0;
    {
        s32 x = *(s32 *)(arg0 + 0);
        s32 y = *(s32 *)(arg0 + 4);
        *(s32 *)(lbl_801FB098 + 0xC) = x;
        *(s32 *)(lbl_801FB098 + 0x10) = y;
    }
    {
        f32 f = *(f32 *)(arg0 + 0xC);
        u8 c = arg0[8];
        u8 d = arg0[9];
        lbl_801FB098[0x14] = c;
        lbl_801FB098[0x15] = d;
        *(f32 *)(lbl_801FB098 + 0x18) = f;
    }
    {
        u8 a, b, c, d;
        d = arg0[0x13]; c = arg0[0x12]; b = arg0[0x11]; a = arg0[0x10];
        lbl_801FB098[0x1C] = a;
        lbl_801FB098[0x1D] = b;
        lbl_801FB098[0x1E] = c;
        lbl_801FB098[0x1F] = d;
    }
    lbl_801FB098[0x26] = arg0[0x14];
    {
        u8 a, b, c;
        c = arg0[0x1B]; b = arg0[0x1A]; a = arg0[0x19];
        lbl_801FB098[0x20] = a;
        lbl_801FB098[0x21] = b;
        lbl_801FB098[0x22] = c;
    }
    lbl_801FB098[0x27] = arg0[0x1C];
    lbl_801FB098[0x29] = arg0[0x1D];
    return prev;
}

void fn_80009A48() {
    M2C_UNK fn_80150ADC(M2C_UNK);
    fn_80150ADC(1);
}

extern f32 lbl_802001D0;
void fn_80009A6C(void) {
    u8 *p = lbl_801A8990;
    f32 f = lbl_802001D0;
    *(s32 *)(p + 0x2D0) = 0;
    *(s32 *)(p + 0x2C8) = 0;
    *(s32 *)(p + 0x2CC) = 0;
    *(s32 *)(p + 0x2C4) = 0;
    *(s32 *)(p + 0x2C0) = 0;
    *(f32 *)(p + 0x2BC) = f;
    *(f32 *)(p + 0x2B8) = f;
    *(f32 *)(p + 0x2AC) = f;
    *(f32 *)(p + 0x2A8) = f;
    *(f32 *)(p + 0x2B4) = f;
    *(f32 *)(p + 0x2B0) = f;
    *(s32 *)(p + 0x320) = -1;
    *(s32 *)(p + 0x318) = -1;
    *(s32 *)(p + 0x314) = -1;
    *(s32 *)(p + 0x310) = -1;
    *(s32 *)(p + 0x308) = -1;
    *(s32 *)(p + 0x30C) = -1;
    *(s32 *)(p + 0x304) = -1;
    *(s32 *)(p + 0x300) = -1;
    *(s32 *)(p + 0x2E4) = -1;
    *(f32 *)(p + 0x2FC) = f;
    *(f32 *)(p + 0x2F8) = f;
    *(f32 *)(p + 0x2EC) = f;
    *(f32 *)(p + 0x2E8) = f;
    *(f32 *)(p + 0x2F4) = f;
    *(f32 *)(p + 0x2F0) = f;
    *(s32 *)(p + 0x360) = -1;
    *(s32 *)(p + 0x358) = -1;
    *(s32 *)(p + 0x354) = -1;
    *(s32 *)(p + 0x350) = -1;
    *(s32 *)(p + 0x348) = -1;
    *(s32 *)(p + 0x34C) = -1;
    *(s32 *)(p + 0x344) = -1;
    *(s32 *)(p + 0x340) = -1;
    *(s32 *)(p + 0x324) = -1;
    *(f32 *)(p + 0x33C) = f;
    *(f32 *)(p + 0x338) = f;
    *(f32 *)(p + 0x32C) = f;
    *(f32 *)(p + 0x328) = f;
    *(f32 *)(p + 0x334) = f;
    *(f32 *)(p + 0x330) = f;
    *(s32 *)(p + 0x3A0) = -1;
    *(s32 *)(p + 0x398) = -1;
    *(s32 *)(p + 0x394) = -1;
    *(s32 *)(p + 0x390) = -1;
    *(s32 *)(p + 0x388) = -1;
    *(s32 *)(p + 0x38C) = -1;
    *(s32 *)(p + 0x384) = -1;
    *(s32 *)(p + 0x380) = -1;
    *(s32 *)(p + 0x364) = -1;
    *(f32 *)(p + 0x37C) = f;
    *(f32 *)(p + 0x378) = f;
    *(f32 *)(p + 0x36C) = f;
    *(f32 *)(p + 0x368) = f;
    *(f32 *)(p + 0x374) = f;
    *(f32 *)(p + 0x370) = f;
    *(s32 *)(p + 0x3E0) = -1;
    *(s32 *)(p + 0x3D8) = -1;
    *(s32 *)(p + 0x3D4) = -1;
    *(s32 *)(p + 0x3D0) = -1;
    *(s32 *)(p + 0x3C8) = -1;
    *(s32 *)(p + 0x3CC) = -1;
    *(s32 *)(p + 0x3C4) = -1;
    *(s32 *)(p + 0x3C0) = -1;
    *(s32 *)(p + 0x3A4) = -1;
    *(f32 *)(p + 0x3BC) = f;
    *(f32 *)(p + 0x3B8) = f;
    *(f32 *)(p + 0x3AC) = f;
    *(f32 *)(p + 0x3A8) = f;
    *(f32 *)(p + 0x3B4) = f;
    *(f32 *)(p + 0x3B0) = f;
}

extern char lbl_8017B818[];
extern void fn_80151C04();
void fn_8000A130(char *arg0) {
    char *s = lbl_8017B818;
    fn_80008924(s + 0x60, *(s32 *)(arg0 + 0x24), *(s32 *)(arg0 + 0x28), *(s32 *)(arg0 + 0x2C), *(s32 *)(arg0 + 0x20), *(s32 *)(arg0 + 0x38));
    fn_80008924(s + 0x78, *(f32 *)(arg0 + 4), *(f32 *)(arg0 + 8));
    fn_80008924(s + 0x78, *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    fn_80008924(s + 0x8C, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
}

void fn_8000A1C4(u8 arg0, s32 arg1) {
    switch (arg1) {
    case 3:
        fn_80151D14(arg0, 0, 0xA, 0, &lbl_801FD868);
        break;
    case 2:
    case 0:
        fn_80151C04(arg0);
        break;
    }
}

void fn_8000A224(void) {
    M2C_UNK fn_80151C9C();
    fn_80151C9C();
}

void fn_8000A244(s32 a, s32 b) {
    s32 u;
    if (lbl_801AA12C[a + 0x24] != 0) {
        switch (b) {
        case 0:
            fn_80151D14((u8)a, 0, u, 0, &lbl_801FD868);
            break;
        case 1:
            fn_80151D14((u8)a, 1, u, 0, &lbl_801FD870);
            break;
        case 2:
            fn_80151D14((u8)a, 2, u, 0, &lbl_801FD878);
            break;
        case 3:
            fn_80151D14((u8)a, 3, u, 0, &lbl_801FD880);
            break;
        }
    }
}

void fn_8000A300(void *arg0, s32 arg1, s8 arg2) {
    M2C_FIELD(arg0, s16 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s8 *, 6) = arg2;
    M2C_FIELD(arg0, s8 *, 7) = 1;
    M2C_FIELD(arg0, void **, 0x10) = arg0;
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}

void fn_8000A33C(ObjA3 *o) {
    switch (o->f2) {
    case 0:
        o->f2 = o->f2 + 1;
    case 1:
        if (o->f3 == 0) {
            fn_8000A474(o);
            o->f8(o->f10, o->f7);
        }
        fn_8000A3D0(o);
        break;
    case 0xF0:
    case 0xF8:
        break;
    }
}

void fn_8000A3D0(ObjA3 *o) {
    s32 i;
    o->f8(o->f10, 0x100);
    for (i = 1; i <= o->f6; i++) {
        if (i == o->f7) {
            fn_8000A6B0(o);
        } else {
            fn_8000A6E8(o);
        }
        o->f8(o->f10, i + 0x100);
    }
    o->f8(o->f10, 0x1FF);
}

void fn_8000A474(ObjA3 *arg0) {
    u8 *o = (u8 *)arg0;
    u32 *in = lbl_801A8C34;
    if (*(u32 **)(o + 0x18) != 0) {
        in = *(u32 **)(o + 0x18);
    }
    if (in[9] & 0xFFF0FFF0) {
        return;
    }
    switch (o[5]) {
    case 0:
        if (in[8] & 0x20004) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x10008) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    case 1:
        if (in[8] & 0x20000) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x10000) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    case 2:
        if (in[8] & 0x80002) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x40001) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    }
}

void fn_8000A6B0(ObjA3 *o) {
    switch (o->f4) {
    case 0:
        fn_80008924(&lbl_801FD888);
        break;
    }
}

void fn_8000A6E8(ObjA3 *o) {
    switch (o->f4) {
    case 0:
        fn_80008924(&lbl_801FD88C);
        break;
    }
}

s32 fn_8000A720(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r31;
    s32 var_r26;

    temp_r31 = *arg0;
    if (temp_r31 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (lbl_801A8C34[9] & 0xFFF0FFF0) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r26 = lbl_801A8C34[9];
    } else {
        var_r26 = lbl_801A8C34[8];
    }
    if (var_r26 & 0x80002) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 += 1;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (var_r26 & 0x40001) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= 1;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
    }
    if (temp_r31 == *arg0) {
        return 0;
    }
    return 1;
}

s32 fn_8000A864(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r31;
    s32 var_r30;

    var_r30 = 1;
    temp_r31 = *arg0;
    if (temp_r31 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (lbl_801A8C34[9] & 0xFF90FFF0) {
        return 0;
    }
    if (lbl_801A8C34[9] & 0x40) {
        var_r30 = 0xA;
    }
    if (lbl_801A8C34[9] & 0x20) {
        var_r30 = 0x64;
    }
    if (lbl_801A8C34[8] & 0x80002) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 += var_r30;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (lbl_801A8C34[8] & 0x40001) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= var_r30;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
    }
    if (temp_r31 == *arg0) {
        return 0;
    }
    return 1;
}

s32 fn_8000A9C4(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 var_r4;

    if (*arg0 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (lbl_801A8C34[9] & 0xFFF3FFFC) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r4 = lbl_801A8C34[9];
    } else {
        var_r4 = lbl_801A8C34[8];
    }
    if (var_r4 & 0x80002) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 += 1;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
        return 1;
    }
    if (var_r4 & 0x40001) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= 1;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
        return -1;
    }
    return 0;
}

void fn_8000AB10(s32 unused, s32 a) {
    switch (a) {
    case 0:
        fn_80008924(&lbl_801FD890);
        break;
    case 1:
        fn_80008924(&lbl_801FD898);
        break;
    }
}

void fn_8000AB60(void) {
    u8 *p = lbl_801A8D78;
    memset(p, 0, 0x1374);
    memset(p + 0x1374, 0, 0x40);
    fn_80102F84(p);
    *(s32 *)(p + 0x1360) = 0;
    *(s32 *)(p + 0x1364) = 1;
    *(s32 *)(p + 0x1368) = 1;
    *(s32 *)(p + 0x136C) = 0;
    *(s32 *)(p + 0x1370) = 0;
    *(s32 *)(p + 0x1374) = 4;
    *(s32 *)(p + 0x1378) = 1;
    *(s32 *)(p + 0x137C) = 0;
    *(s32 *)(p + 0x13A8) = 0;
    *(s32 *)(p + 0x13AC) = 0;
}

s16 fn_8000ABE8(s32 a) {
    s32 t;
    s16 *p = lbl_801AA1F8;
    s16 *q;
    s16 *r;
    if (p[2] < 0) {
        p[0] = 0;
        return 0;
    }
    q = &p[3];
    t = p[3];
    if (t != 0) {
        *q = t - 1;
        r = &p[1];
        p[0] = p[1];
        if (*q == 0) {
            p[0] = 0;
            *r = 0;
        }
    } else {
        p[0] = a;
    }
    return p[0];
}

void fn_8000AC5C(s32 arg0) {
    s16 *p = &lbl_801AA1F8[1];
    s16 v = arg0;
    *p = 8;
    lbl_801AA1F8[3] = v;
    if (lbl_801AA1F8[3] == 0) {
        lbl_801AA1F8[0] = 0;
        *p = 0;
    }
}

void fn_8000AC94(s32 arg0) {
    extern void fn_8004A6F8(void);
    extern void fn_8004C2D8(void);
    extern void fn_8004C984(void);
    extern s16 lbl_801AA188[];
    lbl_801AA1F8[0] = 0;
    lbl_801AA1F8[1] = 0;
    lbl_801AA1F8[2] = 0;
    *(u32 *)((char *)lbl_801AA1F8 + 8) = 0;
    *(u32 *)((char *)lbl_801AA1F8 + 0xC) = 0;
    lbl_801AA1F8[3] = 0;
    if (arg0 < 0) {
        lbl_801AA1F8[2] = -1;
    }
    switch (arg0) {
    case 0:
        break;
    case 1:
        if (lbl_801AA188[0] != 0) {
            fn_8004A6F8();
        }
        break;
    case 2:
        fn_8004C2D8();
        break;
    case 3:
        fn_8004C984();
        break;
    }
}

void fn_8000AD30(void) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, u32);
    u32 *p = (u32 *)((char *)lbl_801AA1F8 + 0xC);
    if (*p != 0) {
        fn_800077F8(lbl_801A8760, *p);
    }
    *p = 0;
}

s32 fn_8008F05C(void);
s32 fn_8008F084(void);
s32 fn_8000AD80(void *arg) {
    extern char lbl_801FD8A0;
    u32 *a = arg;
    s16 *p = lbl_801AA1F8;
    s16 *r = &p[1];
    s16 *b = &p[2];
    s16 *q;
    s32 t;
    s32 (*f)(u32, void *);
    if (*b < 0) {
        p[0] = 0;
        return 0;
    }
    q = &p[3];
    t = *q;
    if (t != 0) {
        *q = t - 1;
        p[0] = *r;
        if (*q == 0) {
            p[0] = 0;
            *r = 0;
        }
        return p[0];
    }
    if (lbl_801AA12C[0xC] == 0) {
        return p[0];
    }
    f = *(s32 (**)(u32, void *))((char *)p + 8);
    if (f != 0) {
        return f(*(u32 *)((char *)p + 0xC), arg);
    }
    if (*r == 0) {
        if (a[10] & 0x1000) {
            fn_8008F5E8(0x300, 2, 0x7F00, 0);
            *r = 0xF;
            *b = 0;
            fn_8008F05C();
            *(u8 **)((char *)p + 0x10) = fn_80009974((u8 *)1);
        }
        p[0] = *r ^ *b;
    } else if (*r > 0) {
        *b = 0;
        if (!(a[9] & 0x60)) {
            fn_80008924(&lbl_801FD8A0);
        }
        if (a[10] & 0x1000) {
            fn_80009974(*(u8 **)((char *)p + 0x10));
            if (a[9] & 0x10) {
                fn_8008F5E8(0x300, 5, 0x7F00, 0);
                fn_8008F084();
                return -1;
            }
            fn_8008F5E8(0x300, 4, 0x7F00, 0);
            *r = -4;
            *b = 0;
            p[0] = 0xF;
            fn_8008F084();
        } else {
            if (a[8] & 0x10) {
                *b = 0xF;
            }
            p[0] = *r ^ *b;
        }
    } else {
        if (*r < 0) {
            *r = *r + 1;
        }
        p[0] = 0xF;
    }
    return p[0];
}

void fn_8000AFAC(void) {
    extern char lbl_801A1980[];
    extern char lbl_801FC2E0[];
    extern struct { u8 pad[0x3C]; s32 f3c; } lbl_801AA0EC;
    extern s32 fn_8014F808(s32, ...);
    extern s32 *fn_8014F164(s32, void *);
    extern void *fn_8014F37C(s32);
    extern void GXInit(void *, s32);
    extern void fn_8014F148(void);
    extern void fn_8014F034(void);
    extern void fn_8014EF50(s32, s32);
    extern void fn_801638BC(void *);
    extern void fn_801638D0(void *);
    extern void *fn_80153FC0(void *, s32);
    extern void *fn_8013F4F8(void);
    extern void *fn_801458F8(void);
    extern void *fn_80155E18(void);
    extern void *fn_801578D4(void);
    extern void *fn_80153C68(void);
    extern void *fn_80153CA4(void);
    extern void *fn_801544C4(void);
    extern void *fn_801544D0(void);
    extern void *fn_80157C30(void);
    u8 sp[4];
    char *p = lbl_801A1980;
    fn_8014F808(0, 0x40000);
    fn_8014F808(1, 2);
    fn_8014F808(2, 2);
    fn_8014F808(3, 0x80000);
    fn_8014F808(4, p);
    lbl_801AA0EC.f3c = *fn_8014F164(2, p);
    GXInit(fn_8014F37C(0x40000), 0x40000);
    fn_8014F148();
    fn_8014F034();
    fn_8014EF50(0, 0);
    fn_801638BC(sp);
    sp[0] = 0x3F;
    sp[2] = 3;
    fn_801638D0(sp);
    fn_80153FC0(lbl_801FC2E0, 0x226);
    fn_80153FC0(fn_8013F4F8(), 0x28A);
    fn_80153FC0(fn_801458F8(), 0xBB8);
    fn_80153FC0(fn_80155E18(), 0x578);
    fn_80153FC0(fn_801578D4(), 0xC1C);
    fn_80153FC0(fn_80153C68(), 0x44C);
    fn_80153FC0(fn_80153CA4(), 0x2BC);
    fn_80153FC0(fn_801544C4(), 0xFA);
    fn_80153FC0(fn_801544D0(), 0xC8);
    fn_80153FC0(fn_80157C30(), 0xA);
}

extern void fn_8015B188(int, int, int);
extern void fn_80153EC8(void *, void *);
extern void fn_80153EF8(void);
extern void fn_80153F2C(void);
extern void fn_80153F68(void);
extern void fn_80153F94(void);
extern void fn_8014F708(void);
extern void fn_8000B7A4(void);
extern void fn_8000D268(s32);
extern void fn_8000E3CC(s32);
extern char lbl_8017B8B8[];
extern char lbl_801FC2E0[];
extern char lbl_801FD8B8;
void fn_8000B108(s32 arg0) {
    extern void fn_8014F5EC(void);
    extern int fn_800F76DC(void);
    char *p;
    s32 var_r30;
    char sp10[4];
    char spC[4];

    p = lbl_8017B8B8;
    var_r30 = arg0;
    if (var_r30 == 0) {
        var_r30 = lbl_801AA188[0];
    }
    if (var_r30 != 0) {
        fn_8015B188(0, 1, 1);
        fn_80153EC8(sp10, spC);
        fn_80153EF8();
        fn_80153F2C();
        fn_80153F68();
        fn_80153F94();
        if (lbl_801FC2E0 == NULL) {
            fn_801615F4(p + 0x78, 0xCD, &lbl_801FD8B8);
        }
        if (lbl_801FC2E0 == NULL) {
            fn_801615F4(p + 0x78, 0xDD, &lbl_801FD8B8);
        }
        if (lbl_801FC2E0 == NULL) {
            fn_801615F4(p + 0x78, 0xED, &lbl_801FD8B8);
        }
        fn_8014F708();
        fn_8000B7A4();
        if (var_r30 > 2) {
            fn_80007A84(lbl_801A8760);
        }
        fn_8000D268(0);
        fn_8000E3CC(0);
    }
    fn_8014F5EC();
    if (fn_800F76DC() > 0) {
        fn_80007B64((s32)lbl_801A8760);
        fn_80007B18(lbl_801A8760);
    }
    fn_8000865C();
}

void fn_8000B22C(void) {
    M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_80007108();
    M2C_UNK fn_800072EC();
    M2C_UNK fn_8014F9A8(M2C_UNK);
    fn_8000A224();
    fn_8014F9A8(0);
    fn_8014FA00(0);
    fn_801505FC(1);
    fn_800072EC();
    fn_80007108();
    fn_800072EC();
    fn_80007108();
    OSResetSystem(0, 1, 0);
loop_1:
    goto loop_1;
}

void fn_8000B278(void) {
    M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_80007108();
    M2C_UNK fn_800072EC();
    u32 flags = *(u32 *)(lbl_801A8D78 + 0x1370);
    if ((flags & 0x10) && !(flags & 4)) {
        fn_80161B58();
        fn_8008F00C();
        if (fn_8000D724() == 0 && fn_800FB98C() == 0) {
            fn_8000A224();
            fn_8014F9A8(0);
            fn_8014FA00(0);
            fn_801505FC(1);
            fn_800072EC();
            fn_80007108();
            fn_800072EC();
            fn_80007108();
            OSResetSystem(0, 1, 0);
            while (1) {
            }
        }
    }
}

void fn_8000B310(void *fmt, ...) {
    VaList ap;
    va_start_(ap, fmt);
    *(s32 *)1 = 0;
}

void *fn_8000B380(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801AA210[];
    extern s32 lbl_801FD8A8;
    extern s32 lbl_801FD8AC;
    extern s32 lbl_801FD8B0;
    extern s32 lbl_801FD8B4;
    extern f32 lbl_80200230;
    extern f32 lbl_80200234;
    extern f32 lbl_80200238;
    extern u32 *fn_8014F5F4();
    extern void fn_8014F5EC();
    extern u32 fn_800F76DC();
    Col8B380 sp8;
    f32 temp_f1;
    f32 var_f5;
    u32 temp_r3;
    s32 temp_r9;
    u32 *temp_r31;
    s32 *ip = lbl_801AA210;
    f32 *fp = (f32 *)lbl_801AA210;

    if (lbl_801AA188[0] <= 1) {
        return 0;
    }
    temp_r31 = fn_8014F5F4();
    fn_8014F5EC();
    temp_r3 = fn_800F76DC();
    temp_r9 = (u32)(temp_r31[0] + 0xFFFFF) >> 20;
    if (temp_r9 == 0) {
        return 0;
    }
    ip[1] = 1;
    ip[2] = temp_r9;
    *(s32 *)&sp8 = lbl_801FD8A8;
    ip[3] = *(s32 *)&sp8;
    ip[4] = -1;
    ip[0] = (s32)&ip[0x22];
    ip[0x23] = 2;
    temp_f1 = ((f32)(temp_r31[1] + 0x80000) / lbl_80200230) / (f32)temp_r9;
    var_f5 = temp_f1;
    if (temp_f1 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x24] = var_f5;
    ip[0x25] = *(s32 *)&sp8;
    var_f5 = var_f5 + (((f32)temp_r31[2] / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x26] = var_f5;
    ip[0x27] = lbl_801FD8AC;
    var_f5 = var_f5 + (((f32)temp_r31[3] / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x28] = var_f5;
    ip[0x29] = lbl_801FD8B0;
    var_f5 = var_f5 + (((f32)(temp_r31[4] - temp_r3) / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x2A] = var_f5;
    ip[0x2B] = lbl_801FD8B4;
    fp[0x2C] = lbl_80200238;
    ip[0x22] = 0;
    return ip;
}

static void fn_8000B380_tmp(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801AA210[];
    extern s32 lbl_801FD8A8;
    extern s32 lbl_801FD8AC;
    extern s32 lbl_801FD8B0;
    extern s32 lbl_801FD8B4;
    extern f32 lbl_80200230;
    extern f32 lbl_80200234;
    extern f32 lbl_80200238;
    extern s32 *fn_8014F5F4();
    extern void fn_8014F5EC();
    extern s32 fn_800F76DC();
    s32 sp8;
    f32 temp_f1;
    f32 var_f5;
    s32 temp_r3;
    s32 temp_r9;
    s32 *temp_r31;
    f32 *fp = (f32 *)lbl_801AA210;

    if (lbl_801AA188[0] <= 1) {
        return;
    }
    temp_r31 = fn_8014F5F4();
    fn_8014F5EC();
    temp_r3 = fn_800F76DC();
    temp_r9 = (u32)(temp_r31[0] + 0xFFFFF) >> 20;
    if (temp_r9 == 0) {
        return;
    }
    lbl_801AA210[1] = 1;
    lbl_801AA210[2] = temp_r9;
    sp8 = lbl_801FD8A8;
    lbl_801AA210[3] = sp8;
    lbl_801AA210[4] = -1;
    lbl_801AA210[0] = (s32)&lbl_801AA210[0x22];
    lbl_801AA210[0x23] = 2;
    temp_f1 = ((f32)(temp_r31[1] + 0x80000) / lbl_80200230) / (f32)temp_r9;
    var_f5 = temp_f1;
    if (temp_f1 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x24] = var_f5;
    lbl_801AA210[0x25] = sp8;
    var_f5 = var_f5 + (((f32)(u32)temp_r31[2] / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x26] = var_f5;
    lbl_801AA210[0x27] = lbl_801FD8AC;
    var_f5 = var_f5 + (((f32)(u32)temp_r31[3] / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x28] = var_f5;
    lbl_801AA210[0x29] = lbl_801FD8B0;
    var_f5 = var_f5 + (((f32)(temp_r31[4] - temp_r3) / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x2A] = var_f5;
    lbl_801AA210[0x2B] = lbl_801FD8B4;
    fp[0x2C] = lbl_80200238;
    lbl_801AA210[0x22] = 0;
}

void fn_8000B5C8(void) {
    extern char lbl_8017B8B8[];
    extern s32 lbl_801FEF20;
    extern u32 *fn_8014F5F4(void);
    extern void fn_8014F5EC(void);
    extern u32 fn_800F76DC(void);
    extern s32 fn_800F7478(s32, s32);
    extern void fn_800F7574(s32, s32);
    extern s32 fn_8000C134(void);
    char *s = lbl_8017B8B8;
    u32 *p;
    u32 total;
    s32 sz;
    s32 n;
    s32 blk;
    u32 v;
    if (lbl_801AA188[0] > 1) {
        p = fn_8014F5F4();
        fn_8014F5EC();
        total = fn_800F76DC();
        v = p[0] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0x84, v);
        v = (p[1] + 0x80000) >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0x98, v);
        v = p[2] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xAC, v);
        v = p[3] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xC0, v);
        v = p[4] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xD4, v);
        v = (p[4] - total) >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xEC, v);
        v = total >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0x104, v, total);
        n = 1;
        sz = n << 17;
        for (;;) {
            blk = fn_800F7478(lbl_801FEF20, sz);
            if (blk == 0) break;
            fn_800F7574(lbl_801FEF20, blk);
            sz += 0x20000;
            n++;
        }
        fn_80008924(s + 0x11C, n << 7, n << 17);
        fn_80008924(s + 0x134, fn_8000C134());
    }
}

void fn_8000B7A4(void) {
    extern void fn_8000C134(void);
    extern void fn_800F76DC(void);
    extern void fn_8014F5EC(void);
    extern void fn_8014F5F4(void);
    extern s16 lbl_801AA188[];
    s32 i;
    if (lbl_801AA188[0] > 1) {
        fn_8014F5F4();
        fn_8014F5EC();
        fn_800F76DC();
        fn_8000C134();
    }
}

s32 fn_8000B7E8(void) {
    extern u32 lbl_801FF498;
    lbl_801FF498 = (lbl_801FF498 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FF498 >> 0x10U) & 0x7FFF;
}

extern void fn_800EEEB0(s32);
extern s32 lbl_801FF498;
void fn_8000B80C(s32 arg0) {
    s32 var_r31;

    var_r31 = arg0;
    if (var_r31 == 0) {
        var_r31 += 1;
    }
    lbl_801FF498 = var_r31;
    fn_800EEEB0(var_r31);
    *(s32 *)lbl_801FF340 = var_r31;
}

void fn_8000B850(void) {
    M2C_UNK fn_8000B88C();
    M2C_UNK fn_8000C1BC(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8000C874(M2C_UNK);
    M2C_UNK fn_8000DDBC(M2C_UNK);
    fn_8000B88C();
    fn_8000C1BC(0, 0);
    fn_8000DDBC(0);
    fn_8000C874(0);
}

void fn_8000B88C(s32 arg0) {
    extern char lbl_8017BA18[];
    extern s16 lbl_801FF4A0;
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000C840();
    lbl_801FF4A0 = (s16)arg0;
    switch (lbl_801FF4A0) {
    case 0:
        break;
    case 1:
        fn_8000C840();
        break;
    case 2:
        break;
    default:
        fn_8000B310(lbl_8017BA18);
        break;
    }
}

#pragma dont_inline on
s32 fn_8000B8F0(void) {
    extern s16 lbl_801FF4A0;
    return lbl_801FF4A0;
}
#pragma dont_inline reset

u32 fn_8000B8F8(s32 arg0, s32 arg1) {
    extern void fn_8000B310(const char *, ...);
    extern u32 fn_8000B9A4(s32, s32);
    extern u32 fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC();
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    u32 r;

    r = fn_8000E5AC();
    if (r != 0) {
        return r;
    }
    r = fn_8000CEC0(arg0, arg1);
    if (r != 0) {
        return r;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000B9A4(arg0, arg1);
    case 1:
        return fn_8000C844(arg0, arg1);
    default:
        fn_8000B310(lbl_8017BA34);
        return 0;
    }
}

s32 fn_8000B9A4(s32 arg0, s32 arg1) {
    extern void fn_8000B310(const char *, ...);
    extern s32 fn_80104EF4(s32, void *);
    extern void fn_80104FBC(void *);
    extern s32 fn_80105448(void *, s32, s32, s32, s32);
    extern s32 fn_8000CAEC(s32, s32, s32);
    extern char lbl_8017BA50[];
    u8 sp10[0x40];
    s32 temp_r31;
    s32 temp_r30;
    s32 name = arg0;
    if (fn_80104EF4(name, sp10) == 0) {
        fn_8000B310(lbl_8017BA50, name);
    }
    temp_r31 = (*(s32 *)(sp10 + 0x34) + 0x1F) & ~0x1F;
    temp_r30 = fn_80105448(sp10, arg1, temp_r31, 0, 2);
    fn_80104FBC(sp10);
    fn_8000CAEC(arg0, arg1, temp_r30);
    return temp_r31;
}

s32 fn_8000BA58(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_8000B310(const char *, ...);
    extern u32 fn_8000CFB4();
    extern s32 fn_8000BAF4(s32, s32, s32, s32);
    extern char lbl_8017BA68[];
    extern s16 lbl_801FF4A0;
    u32 temp_r3;

    temp_r3 = fn_8000CFB4();
    if (temp_r3 != 0U) {
        return temp_r3;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000BAF4(arg0, arg1, arg2, arg3);
    default:
        fn_8000B310(lbl_8017BA68);
        return 0;
    }
}

s32 fn_8000BAF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_8000B310(const char *, ...);
    extern s32 fn_80104EF4(void *);
    extern void fn_80104FBC(void *);
    extern void fn_80105448(void *, s32, s32, s32, s32);
    extern char lbl_8017BA50[];
    u8 sp18[0x40];
    s32 temp_r31;

    if (fn_80104EF4(sp18) == 0) {
        fn_8000B310(lbl_8017BA50, arg0);
    }
    temp_r31 = (arg3 + 0x1F) & 0xFFFFFFE0;
    fn_80105448(sp18, arg1, temp_r31, arg2, 2);
    fn_80104FBC(sp18);
    return temp_r31;
}

s32 fn_8000BB90(void) {
    return 0;
}

s32 fn_8000BB98(s32 arg0) {
    extern s32 fn_80007870(void *, s32);
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000B9A4(s32, s32);
    extern s32 fn_8000C010();
    extern void fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[], lbl_801A8760[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;
    s32 t;

    t = fn_8000C010();
    if (t == 0) {
        return 0;
    }
    temp_r3 = fn_80007870(lbl_801A8760, t);
    if (temp_r3 == 0) {
        return 0;
    }
    if (fn_8000E5AC(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    if (fn_8000CEC0(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    switch (lbl_801FF4A0) {
    case 0:
        fn_8000B9A4(arg0, temp_r3);
        break;
    case 1:
        fn_8000C844(arg0, temp_r3);
        break;
    default:
        fn_8000B310(lbl_8017BA34);
        break;
    }
    return temp_r3;
}

s32 fn_8000BC78(s32 arg0) {
    extern s32 fn_8000790C(void *, s32);
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000B9A4(s32, s32);
    extern s32 fn_8000C010();
    extern void fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[], lbl_801A8760[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;
    s32 t;

    t = fn_8000C010();
    if (t == 0) {
        return 0;
    }
    temp_r3 = fn_8000790C(lbl_801A8760, t);
    if (temp_r3 == 0) {
        return 0;
    }
    if (fn_8000E5AC(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    if (fn_8000CEC0(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    switch (lbl_801FF4A0) {
    case 0:
        fn_8000B9A4(arg0, temp_r3);
        break;
    case 1:
        fn_8000C844(arg0, temp_r3);
        break;
    default:
        fn_8000B310(lbl_8017BA34);
        break;
    }
    return temp_r3;
}

s32 fn_8000BD58(s32 arg0) {
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000B9A4(s32, s32);
    extern s32 fn_8000C010();
    extern s32 fn_8000C13C();
    extern void fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;

    if (fn_8000C010() == 0) {
        return 0;
    }
    temp_r3 = fn_8000C13C();
    if (temp_r3 == 0) {
        return 0;
    }
    if (fn_8000E5AC(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    if (fn_8000CEC0(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    switch (lbl_801FF4A0) {
    case 0:
        fn_8000B9A4(arg0, temp_r3);
        break;
    case 1:
        fn_8000C844(arg0, temp_r3);
        break;
    default:
        fn_8000B310(lbl_8017BA34);
        break;
    }
    return temp_r3;
}

s32 fn_8000BF08(s32 arg0) {
    extern void fn_8000B310(const char *, ...);
    extern s32 fn_8000BFDC(s32);
    extern s32 fn_8000C758(s32);
    extern s32 fn_8000C84C(s32);
    extern s32 fn_8000CD90(s32);
    extern s32 fn_8000E53C(s32);
    extern char lbl_8017BA88[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;

    if (arg0 == 0) {
        return 0;
    }
    temp_r3 = fn_8000C758(arg0);
    if (temp_r3 >= 0) {
        return 0;
    }
    if (temp_r3 == -1) {
        return -1;
    }
    if (fn_8000E53C(arg0) == 0) {
        return 0;
    }
    if (fn_8000CD90(arg0) == 0) {
        return 0;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000BFDC(arg0);
    case 1:
        return fn_8000C84C(arg0);
    default:
        fn_8000B310(lbl_8017BA88);
        return 0;
    }
}

s32 fn_8000BFDC(void) {
    s32 fn_80104B8C();
    if (fn_80104B8C() < 0) {
        return 1;
    }
    return 0;
}

u32 fn_8000C010(s32 arg0) {
    extern void fn_8000B310(const char *, ...);
    extern char lbl_8017BAA4[];
    extern s16 lbl_801FF4A0;
    extern s32 fn_8000C758();
    extern u32 fn_8000C81C();
    extern u32 fn_8000E570();
    extern u32 fn_8000CE28();
    extern u32 fn_8000C0CC();
    extern u32 fn_8000C854();
    u32 r;
    s32 t = fn_8000C758();
    if (t >= 0) {
        return fn_8000C81C();
    }
    if (t == -1) {
        return 0;
    }
    r = fn_8000E570(arg0);
    if (r != 0) {
        return r;
    }
    r = fn_8000CE28(arg0);
    if (r != 0) {
        return r;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000C0CC(arg0);
    case 1:
        return fn_8000C854(arg0);
    default:
        fn_8000B310(lbl_8017BAA4);
        return 0;
    }
}

extern s32 fn_80104B8C();
extern s32 fn_80104E80(s32, void *);
extern void fn_80104FBC(void *, s32);
extern void *fn_8014F5EC();
extern void fn_800F7574(void *, void *);
u32 fn_8000C0CC(void) {
    u32 size;
    FileInfoTmp info;
    s32 h = fn_80104B8C();
    if (h < 0) {
        return 0;
    }
    if (fn_80104E80(h, &info) == 0) {
        return 0;
    }
    size = (info.length + 0x1F) & ~0x1F;
    fn_80104FBC(&info, info.length);
    return size;
}

s32 fn_8000C134(void) {
    extern s32 lbl_801FF4A4;
    return lbl_801FF4A4;
}

s32 fn_8000C13C(s32 arg0) {
    extern void *fn_8014F5EC();
    extern s32 fn_800F7478(void *, s32);
    s32 r = fn_800F7478(fn_8014F5EC(), arg0);
    lbl_801FF4A4++;
    return r;
}

void fn_8000C17C(void *arg0) {
    lbl_801FF4A4 -= 1;
    fn_800F7574(fn_8014F5EC(), arg0);
}

void fn_8000C424(void) {
    s32 **tbl;
    s32 i;
    Unk801AA3A8 *g = &lbl_801AA3A8;
    if (g->unk0 != 0) {
        g->unk0 = 1;
        g->unk2 = 0;
        tbl = &g->unk8;
        for (i = 0; i < g->unk4; i++) {
            (*tbl)[i * 3] = 0;
            (*tbl)[i * 3 + 1] = 0;
            (*tbl)[i * 3 + 2] = 0;
        }
        g->unk14 = g->unk10;
    }
}

s16 fn_8000C738(void) {
    if (lbl_801AA3A8.unk0 == 0) {
        return -2;
    }
    return lbl_801AA3A8.unk2;
}

extern s32 fn_8000C498(s32);
extern s32 fn_800EEF54(s32, s32);
s32 fn_8000C758(s32 arg0) {
    s32 i;
    if (lbl_801AA3A8.unk0 == 0) {
        return -2;
    }
    for (i = 0; i < lbl_801AA3A8.unk2; i++) {
        if (fn_800EEF54(lbl_801AA3A8.unk8[i * 3], arg0) == 0) {
            if ((u32)lbl_801AA3A8.unk8[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (fn_8000B8F0() == 1) {
        return -1;
    }
    return fn_8000C498(arg0);
}

u32 fn_8000C81C(s32 arg0) {
    return (lbl_801AA3A8.unk8[arg0 * 3 + 2] + 0x7FF) & 0xFFFFF800;
}

void fn_8000C840(void) {

}

s32 fn_8000C844(void) {
    return 0;
}

s32 fn_8000C84C(void) {
    return 0;
}

s32 fn_8000C854(void) {
    return 0;
}

void fn_8000C85C(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4B8;
    lbl_801FF4B4 = arg0;
    lbl_801FF4B8 = arg1;
}

void fn_8000C868(void) {
    extern s32 lbl_801FF4BC;
    lbl_801FF4BC = 0;
}

void fn_8000C874(s32 arg0) {
    extern s32 fn_80007DC4(s16, s32);
    extern char lbl_801AA3C0[];
    char *p = lbl_801AA3C0;
    if (arg0 == 0) {
        *(s32 *)(p + 8) = 0;
        *(s32 *)(p + 4) = 0;
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = 0;
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 0x10) = 1;
        *(char **)(p + 0x14) = p + 0x10;
        *(char **)(p + 0x18) = p + 0x10;
        return;
    }
    *(s32 *)(p + 8) = 0;
    *(s32 *)(p + 4) = 0;
    *(s16 *)(p + 0) = 0;
    *(s16 *)(p + 2) = arg0;
    *(s32 *)(p + 0xC) = fn_80007DC4(*(s16 *)(p + 2), 0x2C);
    *(s32 *)(p + 0x10) = 1;
    *(char **)(p + 0x14) = p + 0x10;
    *(char **)(p + 0x18) = p + 0x10;
}

s32 fn_8000C918(u32 arg0, u32 arg1) {
    extern void fn_8000C9C8();
    extern char lbl_801AA3C0[];
    u32 **cur;
    u32 **next;
    u32 *d;
    s32 count = 0;

    if (*(u32 *)(lbl_801AA3C0 + 0xC) == 0) {
        return 0;
    }
    cur = *(u32 ***)(lbl_801AA3C0 + 0x18);
    while ((d = cur[0]) != (u32 *)1) {
        next = (u32 **)cur[2];
        if (arg0 == 0 || (*d & arg0)) {
            if (!(*d & arg1)) {
                fn_8000C9C8();
                count++;
            }
        }
        cur = next;
    }
    return count;
}

s32 fn_8000C9C8(u32 *arg0) {
    extern char lbl_801AA3C0[];
    char *p = lbl_801AA3C0;
    u32 *prev;
    u32 *next;
    u32 *link;
    u32 *head;
    u32 *q;
    if (arg0 == NULL) {
        return 0;
    }
    link = arg0 - 1;
    *(s16 *)p = *(s16 *)p - 1;
    head = (u32 *)arg0[3];
    arg0[0] = 0;
    *(u8 *)(arg0 + 7) = 0;
    arg0[4] = 0;
    prev = (u32 *)arg0[2];
    next = (u32 *)arg0[3];
    prev[2] = (u32)next;
    next[1] = (u32)prev;
    q = *(u32 **)(p + 0xC);
    *link = *q;
    *q = (u32)link;
    return *head;
}

extern s32 fn_8000CCF4();
extern s32 fn_8000BB98(s32);
extern s32 fn_80007DA8(void *, s32);
extern s32 fn_8000CB28(s32, s32, s32, s32);
extern void fn_800077F8(void *, s32);
s32 fn_8000CA2C(s32 arg0, s32 arg1) {
    s32 res;
    s32 blk;
    u32 r;
    r = fn_8000CCF4();
    if (r != 0) {
        return r;
    }
    blk = fn_8000BB98(arg0);
    if (blk == 0) {
        return 0;
    }
    res = fn_8000CB28(arg0, blk, fn_80007DA8(lbl_801A8760, blk), arg1);
    fn_800077F8(lbl_801A8760, blk);
    return res;
}

s32 fn_8000CAEC(s32 a, s32 b, s32 c) {
    extern char lbl_801AA3C0[];
    extern s32 fn_8000CB28(s32, s32, s32);
    if (*(u32 *)(lbl_801AA3C0 + 8) == 0) {
        return 0;
    }
    return fn_8000CB28(a, b, c);
}

s32 fn_8000CB28(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern char lbl_801AA3C0[];
    extern u32 lbl_801FF4B0;
    extern s32 lbl_801FF4B4;
    extern u32 lbl_801FF4B8;
    extern s32 lbl_801FF4BC;
    extern void DCFlushRange(void *, u32);
    extern void fn_8010B654(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    extern void *fn_8000CC30(s32, const char *);
    s32 *r;
    s32 dst;
    u32 pos;
    u32 *np;
    s32 size = (arg2 + 0x1F) & ~0x1F;
    if (*(s16 *)lbl_801AA3C0 + 1 >= *(s16 *)(lbl_801AA3C0 + 2)) {
        return 0;
    }
    np = (u32 *)(lbl_801AA3C0 + 4);
    pos = *np;
    if (pos + size >= lbl_801FF4B8) {
        return 0;
    }
    dst = arg1;
    lbl_801FF4BC = 1;
    DCFlushRange((void *)dst, (size + 0x1F) & ~0x1F);
    fn_8010B654(lbl_801AA3C0 + 0x1C, 0, 0, 1, dst, lbl_801FF4B4 + pos, size, fn_8000C868);
    while (lbl_801FF4BC != 0) {
    }
    *np += size;
    if (lbl_801FF4B0 < *np) {
        lbl_801FF4B0 = *np;
    }
    r = (s32 *)fn_8000CC30(pos, (const char *)arg0);
    r[5] = size;
    r[0] = arg3;
    r[6] = 0;
    return (s32)r;
}

void *fn_8000CC30(s32 arg0, const char *arg1) {
    extern char lbl_801AA3C0[];
    extern void fn_800EF0E8(void *, const char *);
    extern s32 strlen(const char *);
    char *p = lbl_801AA3C0;
    s32 *node;
    s32 *head;
    s32 len;

    *(s16 *)p += 1;
    node = pool_get(*(s32 ***)(p + 0xC));
    head = *(s32 **)(p + 0x14);
    *(s32 **)(((s32 *)head[2]) + 1) = node + 1;
    node[1] = (s32)node;
    node[2] = (s32)head;
    node[3] = head[2];
    head[2] = (s32)(node + 1);
    len = strlen(arg1);
    if (len > 0xF) {
        arg1 = len + arg1;
        arg1 -= 0xF;
    }
    fn_800EF0E8(node + 7, arg1);
    node[4] = arg0;
    return node;
}

s32 fn_8000CCF4(char *name) {
    extern char lbl_801AA3C0[];
    s32 s;
    char *e;
    char **p;
    s32 len;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (fn_800EEF54((s32)(e + 0x1C), s) == 0) {
            return (s32)e;
        }
    }
    return 0;
}

s32 fn_8000CD90(s32 arg) {
    extern char lbl_801AA3C0[];
    char **p;
    char *n;
    s32 s;
    char *e;
    char *name = (char *)arg;
    s32 len;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (fn_800EEF54((s32)n, s) != 0) {
            continue;
        }
        goto done;
    }
    e = 0;
done:
    if (e != 0) {
        return 0;
    }
    return 1;
}

u32 fn_8000CE28(char *name) {
    extern char lbl_801AA3C0[];
    char **p;
    char *n;
    s32 s;
    char *e;
    s32 len;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (fn_800EEF54((s32)n, s) != 0) {
            continue;
        }
        goto done;
    }
    e = 0;
done:
    if (e == 0) {
        return 0;
    }
    return *(u32 *)(e + 0x14);
}

u32 fn_8000CEC0(s32 arg, s32 arg1) {
    extern char lbl_801AA3C0[];
    extern char lbl_801AA3DC[];
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void fn_8010B654(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    char **p;
    char *n;
    s32 s;
    char *e;
    s32 len;
    s32 size;
    s32 off;
    s32 dst = arg1;
    char *name = (char *)arg;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (fn_800EEF54((s32)n, s) == 0) {
            goto done;
        }
    }
    e = 0;
done:
    if (e == 0) {
        return 0;
    }
    size = *(s32 *)(e + 0x14);
    off = *(s32 *)(e + 0x10);
    lbl_801FF4BC = 1;
    DCInvalidateRange(dst, size);
    fn_8010B654(lbl_801AA3DC, 0, 1, 1, lbl_801FF4B4 + off, dst, size, fn_8000C868);
    while (lbl_801FF4BC != 0) {
    }
    return *(u32 *)(e + 0x14);
}

s32 fn_8000CFB4(s32 arg, s32 arg1, s32 arg2, s32 arg3) {
    extern char lbl_801AA3C0[];
    extern char lbl_801AA3DC[];
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void fn_8010B654(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    s32 pos;
    char **p;
    char *n;
    s32 s;
    char *e;
    s32 len;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = arg;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (fn_800EEF54((s32)n, s) == 0) {
            goto done;
        }
    }
    e = 0;
done:
    if (e == 0) {
        return 0;
    }
    pos = *(s32 *)(e + 0x10) + arg2;
    lbl_801FF4BC = 1;
    DCInvalidateRange(arg1, arg3);
    fn_8010B654(lbl_801AA3DC, 0, 1, 1, lbl_801FF4B4 + pos, arg1, arg3, fn_8000C868);
    while (lbl_801FF4BC != 0) {
    }
    return arg3;
}

void fn_8000D0B0(void) {
    extern char lbl_801AA3C0[];
    extern char lbl_801A8760[];
    extern s32 lbl_801FF4B4;
    extern u32 lbl_801FF4B8;
    extern s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void DCFlushRange(s32, s32);
    extern s32 fn_80007870(void *, s32);
    extern void fn_800077F8(void *, s32);
    extern void fn_8010B654(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    extern void fn_8000C868(void);
    char *base = lbl_801AA3C0;
    u32 *np = (u32 *)(base + 4);
    u32 **first;
    u32 **p;
    u32 *best;
    u32 *e;
    u32 min;
    s32 buf, size, off;

    *np = 0;
    while (1) {
        first = *(u32 ***)(base + 0x18);
        best = 0;
        min = lbl_801FF4B8;
        for (p = first; (e = *p) != (u32 *)1; p = (u32 **)p[2]) {
            if (!(e[0] & 0x80000000) && e[4] < min) {
                best = e;
                min = e[4];
            }
        }
        if (best == 0) break;
        best[0] |= 0x80000000;
        if (best[4] == *np) {
            *np = *np + best[5];
        } else {
            buf = fn_80007870(lbl_801A8760, best[5]);
            size = best[5];
            off = best[4];
            lbl_801FF4BC = 1;
            DCInvalidateRange(buf, size);
            fn_8010B654(base + 0x1C, 0, 1, 1, lbl_801FF4B4 + off, buf, size, fn_8000C868);
            while (lbl_801FF4BC != 0) {
            }
            best[4] = *np;
            size = best[5];
            off = best[4];
            lbl_801FF4BC = 1;
            DCFlushRange(buf, (size + 0x1F) & ~0x1F);
            fn_8010B654(base + 0x1C, 0, 0, 1, buf, lbl_801FF4B4 + off, size, fn_8000C868);
            while (lbl_801FF4BC != 0) {
            }
            *np = *np + best[5];
            fn_800077F8(lbl_801A8760, buf);
        }
    }
    for (p = first; (e = *p) != (u32 *)1; p = (u32 **)p[2]) {
        e[0] &= 0x7FFFFFFF;
    }
}

void fn_8000D268(s32 arg0) {
    extern char lbl_801AA3C0[];
    char *base = lbl_801AA3C0;
    char **p;
    if (arg0 != 0) {
        p = *(char ***)(base + 0x18);
        while ((u32)*p != 1) {
            p = (char **)p[2];
        }
    }
}

void fn_8000EA2C(void);
void fn_8000EBA0(void);
void fn_8008FAB4(void);
void fn_800E8B54(void);
s32 fn_8000D294(void) {
    extern char lbl_801AA414[];
    extern void fn_8000D364(void *, s32);
    extern void fn_8000EA50(s32, s32);
    extern s32 fn_80007108(void);
    extern void fn_8008F900(void);
    extern void fn_800072EC(void);
    extern void fn_80009DF8(void);
    s32 ret = 0;
    u8 *g;
    u32 *flags;
    s32 pad[2];
    fn_8000D364(lbl_801AA414, 0);
    fn_8008FAB4();
    fn_800E8B54();
    g = lbl_801A8D78;
    flags = (u32 *)(g + 0x1370);
    if (*(u32 *)(g + 0x1370) & 1) {
        fn_8000EA2C();
        do {
            *(s32 *)(g + 0x3C) = 0;
            fn_8000EA50(*(s32 *)(g + 0x136C), 0);
            fn_800072EC();
            ret = fn_80007108();
            fn_80009DF8();
            if (!(*flags & 2)) {
                *flags |= 4;
                fn_8000D364(lbl_801AA414, 0);
                fn_8008F900();
                fn_8008FAB4();
                fn_800E8B54();
            }
        } while (*flags & 0xC3);
        fn_8000EBA0();
        *flags &= ~4;
    }
    return ret;
}

int fn_8000D724() {
    extern char lbl_801AA400[];
    PNode *n;
    s32 i = 0;
    if (*(u32 *)(lbl_801AA400 + 4) == 0) {
        return 0;
    }
    n = *(PNode **)(lbl_801AA400 + 0x10);
    while ((u32)n->item != 1) {
        if (!(*n->item & 0x100)) {
            i++;
        }
        n = n->next;
    }
    return i;
}

s32 fn_8000D770(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x1C);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 1;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = arg1;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = arg2;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = arg3;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

#pragma dont_inline reset
s32 fn_8000D82C(s32 arg0) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D8C0(s32 arg0) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 4;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D958(s32 arg0) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 8;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D9F0(s32 arg0, s32 arg1) {
    M2C_UNK fn_8000DB64();
    void *fn_8000CCF4(s32);
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r3_2 = fn_8000DD20();
    if (temp_r3_2 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3_2, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3_2, s32 *, 0x1C);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3 = fn_8000CCF4(arg0);
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s32 *, 0x14);
    }
    temp_r3_3 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_3, s32 *, 0) = 0x20;
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_3, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x24) = arg1;
    return -1;
}

void fn_8000DAB0(s32 arg0) {
    extern s32 fn_80007DC4(s16, s32);
    extern char lbl_801AA400[];
    char *p = lbl_801AA400;
    if (arg0 == 0) {
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = 0;
        *(s32 *)(p + 4) = 0;
        *(s32 *)(p + 8) = 1;
        *(char **)(p + 0xC) = p + 8;
        *(char **)(p + 0x10) = p + 8;
        return;
    }
    *(s16 *)(p + 0) = 0;
    *(s16 *)(p + 2) = arg0;
    *(s32 *)(p + 4) = fn_80007DC4(*(s16 *)(p + 2), 0xA4);
    *(s32 *)(p + 8) = 1;
    *(char **)(p + 0xC) = p + 8;
    *(char **)(p + 0x10) = p + 8;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x1C) = 0x14;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
}

s32 fn_8000DB64(u32 *arg0) {
    extern char lbl_801AA400[];
    char *p = lbl_801AA400;
    u32 *prev;
    u32 *next;
    u32 *link;
    u32 *head;
    u32 *q;
    if (arg0 == NULL) {
        return 0;
    }
    link = arg0 - 1;
    *(s16 *)p = *(s16 *)p - 1;
    head = (u32 *)arg0[3];
    arg0[0] = 0;
    arg0[5] = 0;
    *(u8 *)(arg0 + 25) = 0;
    arg0[4] = 0;
    prev = (u32 *)arg0[2];
    next = (u32 *)arg0[3];
    prev[2] = (u32)next;
    next[1] = (u32)prev;
    q = *(u32 **)(p + 4);
    *link = *q;
    *q = (u32)link;
    return *head;
}

void fn_8000DBCC(void) {
    extern char lbl_801AA400[];
    char *p = lbl_801AA400;
    u32 *n;
    u32 *item;
    u32 *next;
    u32 *link;
    u32 *prev;
    u32 *nx;
    u32 *q;
    u32 **fl = (u32 **)(p + 4);
    if (*(u32 *)(p + 4) == 0) {
        return;
    }
    n = *(u32 **)(p + 0x10);
    while ((item = (u32 *)*n) != (u32 *)1) {
        next = (u32 *)n[2];
        if (item != NULL) {
            link = item - 1;
            *(s16 *)p = *(s16 *)p - 1;
            item[0] = 0;
            item[5] = 0;
            *(u8 *)(item + 25) = 0;
            item[4] = 0;
            prev = (u32 *)item[2];
            nx = (u32 *)item[3];
            prev[2] = (u32)nx;
            nx[1] = (u32)prev;
            q = *fl;
            *link = *q;
            *q = (u32)link;
        }
        n = next;
    }
    if (*(s16 *)p != 0) {
        *(s32 *)1 = 0;
    }
}

void *fn_8000DC64(const char *arg1) {
    extern char lbl_801AA400[];
    extern void fn_800EF0E8(void *, const char *);
    char *p = lbl_801AA400;
    s32 *node;
    s32 *head;
    s32 len;
    char *dst;
    s32 s;

    *(s16 *)p += 1;
    node = pool_get(*(s32 ***)(p + 4));
    head = *(s32 **)(p + 0xC);
    *(s32 **)(((s32 *)head[2]) + 1) = node + 1;
    node[1] = (s32)node;
    node[2] = (s32)head;
    node[3] = head[2];
    head[2] = (s32)(node + 1);
    s = (s32)arg1;
    dst = (char *)(node + 25);
    len = strlen((char *)s);
    if (len > 0x3F) {
        s = len + s;
        s -= 0x3F;
    }
    fn_800EF0E8(dst, (const char *)s);
    return node;
}

s32 fn_8000DD20(char *name) {
    extern char lbl_801AA400[];
    s32 s;
    char *e;
    char **p;
    s32 len;
    for (p = *(char ***)(lbl_801AA400 + 0x10); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        len = strlen((char *)s);
        if (len > 0x3F) {
            s = len + s;
            s -= 0x3F;
        }
        if (fn_800EEF54((s32)(e + 0x64), s) == 0) {
            return (s32)e;
        }
    }
    return 0;
}

void fn_8000DDBC(s32 n) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801A8760[];
    extern void *fn_80007870(void *, s32);
    s32 zero = 0;
    s32 off;
    s32 i;
    if (n == 0) {
        lbl_801FF4C0 = 0;
        lbl_801FF4C4 = 0;
        lbl_801FF4C8 = 0;
        return;
    }
    lbl_801FF4C0 = n;
    lbl_801FF4C4 = zero;
    lbl_801FF4C8 = fn_80007870(lbl_801A8760, lbl_801FF4C0 * 0x88);
    off = zero;
    for (i = 0; i < lbl_801FF4C0; i++) {
        *(s32 *)((char *)lbl_801FF4C8 + off) = zero;
        *(s32 *)((char *)lbl_801FF4C8 + off + 4) = zero;
        *(u8 *)((char *)lbl_801FF4C8 + off + 8) = zero;
        off += 0x88;
    }
}

s32 fn_8000DE60(void *arg0, s32 flags) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801FD8C0;
    extern char *strchr(const char *, int);
    extern void fn_800EF078(void *, void *);
    char buf[0x100];
    char *dot;
    s32 *blk;
    char *dst;
    s32 len;
    s32 off;
    s32 i;
    s32 s;

    fn_800EF0E8(buf, (u32 *)arg0);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    fn_800EF078(buf, &lbl_801FD8C0);
    if (lbl_801FF4C4 + 1 > lbl_801FF4C0) {
        *(s32 *)1 = 0;
    }
    switch (flags & 0xF) {
    case 0:
        blk = (s32 *)fn_8000BD58((s32)buf);
        break;
    case 1:
        blk = (s32 *)fn_8000BB98((s32)buf);
        break;
    case 2:
        blk = (s32 *)fn_8000D958((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 3:
        blk = (s32 *)fn_8000D82C((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 4:
        blk = (s32 *)fn_8000D8C0((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (blk == 0) {
        return 0;
    }
    blk[2] += (s32)blk;
    i = 0;
    off = 0;
    while (i < blk[1]) {
        s32 p = blk[2] + off;
        i++;
        off += 0x20;
        *(s32 *)(p + 0x14) += (s32)blk;
    }
    s = (s32)arg0;
    lbl_801FF4C8[lbl_801FF4C4].f0 = flags;
    lbl_801FF4C8[lbl_801FF4C4].f4 = (E4 *)blk;
    dst = lbl_801FF4C8[lbl_801FF4C4].pad8;
    len = strlen((char *)s);
    if (len > 0x7F) {
        s = len + s;
        s -= 0x7F;
    }
    fn_800EF0E8(dst, (u32 *)s);
    lbl_801FF4C4 += 1;
    return lbl_801FF4C4;
}

s32 fn_8000E06C(void *arg0, s32 flags) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801FD8C0;
    extern char *strchr(const char *, int);
    extern void fn_800EF078(void *, void *);
    extern s32 fn_8000BA58(s32, s32, s32, s32);
    char buf[0x100];
    char *dot;
    s32 *blk;
    s32 *mem;
    s32 size;
    char *dst;
    s32 len;
    s32 s = (s32)arg0;

    fn_800EF0E8(buf, (u32 *)s);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    fn_800EF078(buf, &lbl_801FD8C0);
    if (lbl_801FF4C4 + 1 > lbl_801FF4C0) {
        *(s32 *)1 = 0;
    }
    if ((s32)fn_8000C010(s) == 0) {
        return 0;
    }
    blk = (s32 *)fn_80007870(lbl_801A8760, 0x20);
    fn_8000BA58((s32)buf, (s32)blk, 0, 0x20);
    size = (blk[1] * 0x20 + 0x2F) & ~0x1F;
    fn_800077F8(lbl_801A8760, (s32)blk);
    switch (flags & 0xF) {
    case 0:
        mem = (s32 *)fn_8000C13C(size);
        break;
    case 1:
        mem = (s32 *)fn_80007870(lbl_801A8760, size);
        break;
    case 4:
        mem = (s32 *)fn_8000790C(lbl_801A8760, size);
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (mem == 0) {
        *(s32 *)1 = 0;
    }
    fn_8000BA58((s32)buf, (s32)mem, 0, size);
    mem[2] += (s32)mem;
    lbl_801FF4C8[lbl_801FF4C4].f0 = flags | 0x100;
    lbl_801FF4C8[lbl_801FF4C4].f4 = (E4 *)mem;
    dst = lbl_801FF4C8[lbl_801FF4C4].pad8;
    len = strlen((char *)s);
    if (len > 0x7F) {
        s = len + s;
        s -= 0x7F;
    }
    fn_800EF0E8(dst, (u32 *)s);
    lbl_801FF4C4 += 1;
    return lbl_801FF4C4;
}

s32 fn_8000E25C(s32 arg0) {
    s32 off = arg0 * 0x88;
    s32 p = (s32)lbl_801FF4C8[arg0].f4;
    if (p != 0) {
        switch (*(u32 *)((char *)lbl_801FF4C8 + off) & 0xF) {
        case 0:
            fn_8000C17C((void *)p);
            break;
        case 1:
            fn_800077F8(lbl_801A8760, p);
            break;
        case 2:
            fn_8000C17C((void *)p);
            break;
        case 3:
            fn_800077F8(lbl_801A8760, p);
            break;
        case 4:
            fn_800077F8(lbl_801A8760, p);
            break;
        }
    }
    lbl_801FF4C8[arg0].f4 = NULL;
    lbl_801FF4C8[arg0].f0 = 0;
    *((u8 *)lbl_801FF4C8 + off + 8) = 0;
    return 0;
}

void fn_8000E3CC(s32 arg0) {
    s32 i, j;
    E88 *p;
    if (arg0 != 0) {
        p = lbl_801FF4C8;
        for (i = 0; i < lbl_801FF4C0; i++) {
            E4 *q = p->f4;
            if (q != NULL) {
                E20 *e;
                for (j = 0; j < q->f4; j++) {
                    e = (E20 *)0 + j;
                }
            }
            p++;
        }
    }
}

u32 fn_8000E46C(arg0)
const char *arg0;
{
    E20 *e;
    s32 j;
    s32 i;
    E4 *p;
    E88 *g;
    const char *s;
    s32 len;
    for (i = 0; i < lbl_801FF4C0; i++) {
        g = &lbl_801FF4C8[i];
        lbl_801FF4CC = g;
        p = g->f4;
        if (p != NULL) {
            for (j = 0; j < p->f4; j++) {
                e = &p->f8[j];
                s = arg0;
                len = strlen(s);
                if (len > 15) {
                    s = len + s;
                    s -= 15;
                }
                if (fn_800EEF54((s32)e, (s32)s) == 0 && e->f14 != 0) {
                    return (u32)e;
                }
            }
        }
    }
    return 0;
}

s32 fn_8000E53C(void) {
    u32 fn_8000E46C();
    if (fn_8000E46C() == 0U) {
        return 1;
    }
    return 0;
}

u32 fn_8000E570(void) {
    u8 *r = (u8 *)fn_8000E46C();
    if (r == NULL) {
        return 0;
    }
    return (*(u32 *)(r + 0x1C) + 0x1F) & ~0x1F;
}

u32 fn_8000E5AC(const char *name, void *dst) {
    extern char lbl_801A8760[];
    extern s32 fn_8000C13C();
    extern void fn_8000C17C();
    extern s32 fn_8000790C();
    extern void fn_800077F8();
    extern void fn_8000BA58();
    extern u32 fn_8000E704();
    extern void DCFlushRange(void *, u32);
    E5AC *e = (E5AC *)fn_8000E46C(name);
    s32 heap;
    s32 buf;
    u32 n;
    if (e == NULL) {
        return 0;
    }
    if (lbl_801FF4CC->f0 & 0x100) {
        heap = 0;
        buf = fn_8000C13C((e->f18 + 0x3F) & ~0x1F);
        if (buf == 0) {
            heap = 1;
            buf = fn_8000790C(lbl_801A8760, (e->f18 + 0x3F) & ~0x1F);
            if (buf == 0) {
                *(s32 *)1 = 0;
            }
        }
        fn_8000BA58((u8 *)lbl_801FF4CC + 8, buf, e->f14 & ~0x1F, (e->f18 + 0x3F) & ~0x1F);
        n = fn_8000E704(dst, buf + (e->f14 & 0x1F), e->f18, e->f1c);
        DCFlushRange(dst, (n + 0x1F) / 32 * 32);
        if (heap == 0) {
            fn_8000C17C(buf);
        } else {
            fn_800077F8(lbl_801A8760, buf);
        }
        return (n + 0x1F) / 32 * 32;
    }
    n = fn_8000E704(dst, e->f14, e->f18, e->f1c) + 0x1F;
    DCFlushRange(dst, n / 32 * 32);
    return n / 32 * 32;
}

u32 fn_8000E704(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3) {
    extern void *memcpy(void *, const void *, u32);
    u8 *dst = arg0;
    u8 *src = arg1;
    s32 len;
    u16 mask;
    u8 *ref;
    s32 bit;
    s32 i;

    if (arg2 == arg3) {
        memcpy(arg0, arg1, arg3);
        return arg3;
    }
    mask = 0x8000;
    while (1) {
        LZ_GETBIT(bit);
        if (bit) {
            *dst++ = *src++;
            continue;
        }
        LZ_GETBIT(bit);
        if (!bit) {
            len = 0;
            LZ_GETBIT(bit);
            if (bit) len = 2;
            LZ_GETBIT(bit);
            if (bit) len += 1;
            len += 1;
            ref = dst + (*src++ - 0x100);
        } else {
            u8 lo = src[1];
            u8 hi = src[0];
            s32 v = (hi << 8) | lo;
            src += 2;
            ref = dst + ((v >> 3) - 0x2000);
            if ((lo & 7) != 0) {
                len = (lo & 7) + 1;
            } else {
                len = *src++;
                if (len == 0) break;
            }
        }
        len += 1;
        for (i = len; i > 0; i--) {
            *dst++ = *ref++;
        }
    }
    if (dst != arg0 + arg3) return 0;
    return arg3;
}

u32 fn_8000E92C(s32 arg0) {
    u32 *p = (u32 *)(lbl_801A8D78 + 0x1370);
    *p &= ~0xC1;
    switch (arg0) {
    case -1: *p |= 0x80; break;
    case 0: *(s32 *)(lbl_801A8D78 + 0x136C) = 0; *p |= 1; break;
    case 1: *(s32 *)(lbl_801A8D78 + 0x136C) = 1; *p |= 1; break;
    case 2: *(s32 *)(lbl_801A8D78 + 0x136C) = 2; *p |= 1; break;
    case 3: *(s32 *)(lbl_801A8D78 + 0x136C) = 3; *p |= 1; break;
    case 4: *(s32 *)(lbl_801A8D78 + 0x136C) = 4; *p |= 3; break;
    case 5: case 6: case 7: case 8: case 9: case 10: case 11: break;
    }
    return *p & 1;
}

void fn_8000E9FC(void) {
    M2C_UNK fn_800AA1E4(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8016317C(M2C_UNK);
    fn_800AA1E4(fn_8016317C(0xB000), 2);
}

void fn_8000EA2C(void) {
    M2C_UNK fn_801505FC(M2C_UNK);
    fn_801505FC(0);
}

extern u8 lbl_8017BAC8[];
void fn_8000EA50(s32 arg0, s32 arg1) {
    extern void fn_800A6BB0(s32);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s32, s32);
    extern void fn_800A7A8C(s32);
    extern void fn_800A7B30(s32);
    extern void fn_800A83C0(s32, s32, s32, s32, s32, s32, s32);
    extern void fn_800B1C18(s32);
    u8 *base = lbl_8017BAC8;
    u8 *p;
    fn_800B1C18(1);
    switch (arg1) {
    case 1:
        break;
    case 0:
        fn_800A83C0(0, 0, 0, 0xFF, 0x280, 0x1E0, 0);
        break;
    }
    fn_800A76F0(0x10, 0x96);
    fn_800A73DC(-1);
    fn_800A7B30(0x13);
    if (*(s32 *)(lbl_801A8D78 + 0x1364) == 0) {
        fn_800A71CC(0x18, 0x18);
        p = base + arg0 * 0x18;
        fn_800A6BB0(*(s32 *)(p + 0x4D0));
        fn_800A6BB0(*(s32 *)(p + 0x4D4));
        fn_800A6BB0(*(s32 *)(p + 0x4D8));
        fn_800A6BB0(*(s32 *)(p + 0x4DC));
        fn_800A6BB0(*(s32 *)(p + 0x4E0));
        fn_800A6BB0(*(s32 *)(p + 0x4E4));
    } else {
        fn_800A71CC(0x18, 0x18);
        p = base + arg0 * 0x18;
        fn_800A6BB0(*(s32 *)(p + 0x208));
        fn_800A6BB0(*(s32 *)(p + 0x20C));
        fn_800A6BB0(*(s32 *)(p + 0x210));
        fn_800A6BB0(*(s32 *)(p + 0x214));
        fn_800A6BB0(*(s32 *)(p + 0x218));
        fn_800A6BB0(*(s32 *)(p + 0x21C));
    }
    fn_800A7A8C(-4);
    fn_800A7A8C(-0x31);
}

void fn_8000EBA0(void) {
    M2C_UNK fn_800A7B30(M2C_UNK);
    fn_800A7B30(0x80);
}

void fn_8000EBC4(s32 arg0) {
    s32 fn_80007DC4(M2C_UNK, M2C_UNK);
    PHead *h = &lbl_801AA428;
    if (arg0 == 0) {
        h->unk0 = 0;
        h->unk4 = 0;
        *(s16 *)((u8 *)h + 6) = 0;
        h->unk8 = 0;
    } else {
        PNode *n;
        h->unk0 = 0;
        h->unk4 = 0;
        *(s16 *)((u8 *)h + 6) = arg0;
        h->unk8 = (u32 *)fn_80007DC4(*(s16 *)((u8 *)h + 6), 0x40);
        h->unkC = 1;
        n = (PNode *)&h->unkC;
        h->unk10 = n;
        h->unk14 = n;
    }
}

s32 fn_8000EC4C(u32 arg0, u32 arg1) {
    PNode *n;
    PEnt *e;
    PNode *next;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while ((u32)n->item != 1) {
        next = n->next;
        e = (PEnt *)n->item;
        if ((arg1 & 2) && e->unk30 == arg0) { fn_8000EEAC((u32 *)e); i++; }
        if ((arg1 & 4) && e->unk34 == arg0) { fn_8000EEAC((u32 *)e); i++; }
        if ((arg1 & 8) && e->unk38 == arg0) { fn_8000EEAC((u32 *)e); i++; }
        if ((arg1 & 0x10) && e->unk3C == arg0) { fn_8000EEAC((u32 *)e); i++; }
        n = next;
    }
    return i;
}

s32 fn_8000ED48(s32 arg0, u32 arg1, u32 arg2) {
    PNode *n;
    u32 *it;
    PNode *next;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while (n->item != (u32 *)1) {
        next = n->next;
        it = n->item;
        if (fn_8000F288(it + 5, arg0) == 0 && (arg1 == 0 || (*it & arg1)) && !(*it & arg2)) {
            fn_8000EEAC(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 fn_8000EDFC(u32 arg0, u32 arg1) {
    PNode *n;
    u32 *it;
    PNode *next;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while (n->item != (u32 *)1) {
        next = n->next;
        it = n->item;
        if ((arg0 == 0 || (*it & arg0)) && !(*it & arg1)) {
            fn_8000EEAC(it);
            i++;
        }
        n = next;
    }
    return i;
}

u32 fn_8000EEAC(u32 *arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, void *);
    void fn_8000FF1C(u8 *);
    PEnt *e = (PEnt *)arg0;
    PNode *ret;
    PNode *b;
    PNode *a;
    u32 **head;
    u32 *q;
    if (e == NULL) {
        return (u32)arg0;
    }
    if (e->unk0 == 0U) {
        return (u32)arg0;
    }
    lbl_801AA428.unk4--;
    ret = (PNode *)e->unk10;
    e->unk0 = 0;
    e->unk4 = 0;
    e->name[0] = 0;
    if (e->unk24 != 0U) {
        fn_8000FF1C((u8 *)e->unk24);
        e->unk24 = 0;
    }
    if (e->unk28 != 0U) {
        e->unk28 = 0;
    }
    if (e->unk2C != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk2C);
        e->unk2C = 0;
    }
    if (e->unk30 != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk30);
        e->unk30 = 0;
    }
    if (e->unk34 != 0U) {
        u32 *p = (u32 *)e->unk34;
        if (p[0] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)p[0]);
        }
        if (((u32 *)e->unk34)[1] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)((u32 *)e->unk34)[1]);
        }
        if (((u32 *)e->unk34)[2] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)((u32 *)e->unk34)[2]);
        }
        if (((u32 *)e->unk34)[3] != 0U) {
            fn_800077F8(lbl_801A8760, (void *)((u32 *)e->unk34)[3]);
        }
        fn_800077F8(lbl_801A8760, (void *)e->unk34);
        e->unk34 = 0;
    }
    if (e->unk38 != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk38);
        e->unk3C = 0;
    }
    if (e->unk3C != 0U) {
        fn_800077F8(lbl_801A8760, (void *)e->unk3C);
        e->unk3C = 0;
    }
    a = (PNode *)e->unkC;
    b = (PNode *)e->unk10;
    a->next = b;
    b->unk4 = a;
    q = (u32 *)e - 1;
    head = (u32 **)lbl_801AA428.unk8;
    *q = (u32)*head;
    *head = q;
    return *(u32 *)ret;
}

s32 fn_8000F094(s32 arg0) {
    s32 old = *(s32 *)&lbl_801AA428;
    *(s32 *)&lbl_801AA428 = arg0;
    return old;
}

PEnt *fn_8000F0A8(const char *name) {
    PHead *h = &lbl_801AA428;
    PEnt *e;
    PFree *f;
    PRing *r;
    h->unk4++;
    f = *(PFree **)h->unk8;
    if (f == NULL) {
        e = NULL;
    } else {
        e = (PEnt *)((u32 *)f + 1);
        *(PFree **)h->unk8 = f->next;
    }
    if (e == NULL) {
        *(u32 *)1 = 0;
    }
    r = (PRing *)h->unk10;
    r->unk8->unk4 = (PLnk **)&e->unk8;
    e->unk8 = e;
    e->unkC = r;
    e->unk10 = r->unk8;
    r->unk8 = (PLnk *)&e->unk8;
    fn_8000F230(e->name, name);
    e->unk0 = 0;
    e->unk4 = 0;
    e->unk24 = 0;
    e->unk28 = 0;
    e->unk2C = 0;
    e->unk30 = 0;
    e->unk34 = 0;
    e->unk3C = 0;
    e->unk38 = 0;
    return e;
}

u32 *fn_8000F170(u32 arg0, u32 arg1, s32 arg2) {
    PNode *n;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return NULL;
    }
    n = lbl_801AA428.unk14;
    while ((u32)n->item != 1) {
        u32 f = *n->item;
        u32 *it = n->item;
        n = n->next;
        if ((f & arg0) && !(f & arg1)) {
            if (i >= arg2) {
                return it;
            }
            i++;
        }
    }
    return NULL;
}

s32 fn_8000F1D8(u32 arg0, u32 arg1) {
    PNode *n;
    s32 i = 0;
    if (lbl_801AA428.unk8 == NULL) {
        return 0;
    }
    n = lbl_801AA428.unk14;
    while ((u32)n->item != 1) {
        u32 f = *n->item;
        n = n->next;
        if ((f & arg0) && !(f & arg1)) {
            i++;
        }
    }
    return i;
}

void fn_8000F230(void *dst, const char *s) {
    s32 len = strlen(s);
    if (len > 15) {
        s = len + s;
        s -= 15;
    }
    fn_800EF0E8(dst, (u32 *)s);
}

s32 fn_8000F2E0(u8 *name) {
    s32 fn_800ECD40(s32);
    char *strchr(const char *, int);
    u8 *ext;

    ext = (u8 *)strchr((char *)name, 0x2E);
    if (ext != NULL && (s32)ext[0] == 0x2E) {
        if (fn_800ECD40((s8)ext[1]) == 0x64 && fn_800ECD40((s8)ext[2]) == 0x61 && fn_800ECD40((s8)ext[3]) == 0x74) {
            return 1;
        }
        if (fn_800ECD40((s8)ext[1]) == 0x6D && fn_800ECD40((s8)ext[2]) == 0x6F && fn_800ECD40((s8)ext[3]) == 0x74) {
            return 2;
        }
        if (fn_800ECD40((s8)ext[1]) == 0x70 && fn_800ECD40((s8)ext[2]) == 0x74 && fn_800ECD40((s8)ext[3]) == 0x6C) {
            return 4;
        }
        if (fn_800ECD40((s8)ext[1]) == 0x74 && fn_800ECD40((s8)ext[2]) == 0x78 && fn_800ECD40((s8)ext[3]) == 0x67) {
            return 8;
        }
        if (fn_800ECD40((s8)ext[1]) == 0x73 && fn_800ECD40((s8)ext[2]) == 0x65 && fn_800ECD40((s8)ext[3]) == 0x71) {
            return 0x10;
        }
    }
    return 0;
}

extern void *fn_8001000C(s32, u32);
extern void *fn_80158AB8(void *, s32);
extern void fn_80158AF0(void *, void *, s32);
extern void fn_80158BB4(void);
extern void fn_80158FB0(void *, s32, void *, s32);
extern void fn_80159100(void *, s32);
void fn_8000FE3C(u32 **a);
void fn_8000FE38(void);
void fn_8000FEA0(void);
void fn_8000FEA4(void);
void *fn_8000FCBC(s32 a, u32 flags) {
    s32 i;
    void *p = fn_8001000C(a, flags & 0x800);
    void *q;
    if (p == 0) {
        return 0;
    }
    fn_80158FB0(p, 0, (void *)fn_80158BB4, 0);
    fn_80159100(p, 0);
    i = 0;
    for (;;) {
        q = fn_80158AB8(p, i);
        if (q == 0) break;
        fn_80158AF0(p, q, 0);
        i++;
    }
    return p;
}

void fn_8000FD54(s32 arg0) {
    PNode *n = lbl_801AA428.unk14;
    PEnt *e;
    while ((u32)(e = (PEnt *)n->item) != 1) {
        if (arg0 != 0 && e->unk24 != 0) fn_8000FE38();
        if (arg0 != 0 && e->unk28 != 0) fn_8000FE3C((u32 **)e->unk28);
        if (arg0 != 0 && e->unk30 != 0) fn_8000FEA0();
        if (arg0 != 0 && e->unk34 != 0) fn_8000FEA4();
        n = n->next;
    }
}

void fn_8000FE38(void) {

}

void fn_8000FE3C(u32 **a) {
    u32 *p = a[0];
    u32 *q;
    if (p != 0) {
        for (q = p; *p != 0; p++) q++;
    }
    p = a[2];
    if (p != 0) {
        for (q = p; *p != 0; p++) q++;
    }
    a[1] != 0;
    a[3] != 0;
}

void fn_8000FEA0(void) {

}

void fn_8000FEA4(void) {

}

void fn_8000FEA8(void *arg0, u32 arg1) {
    void fn_80007870(void *, void *);
    void fn_8000790C(void *, void *);
    extern char lbl_801A8760[];
    if (arg1 == 0U) {
        fn_80007870(lbl_801A8760, arg0);
    } else {
        fn_8000790C(lbl_801A8760, arg0);
    }
}

void fn_8000FEEC(void *arg0, u32 arg1) {
    void fn_8000BB98();
    void fn_8000BC78();
    if (arg1 == 0U) {
        fn_8000BB98();
    } else {
        fn_8000BC78();
    }
}

void fn_8000FF1C(u8 *p) {
    void fn_800077F8(void *, void *);
    extern char lbl_801A8760[];
    if (p != NULL) {
        if (!(*(u32 *)(p + 0x3c) & 1)) {
            if (*(u32 *)(p + 0x20) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x20));
            if (*(u32 *)(p + 0x24) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x24));
            if (*(u32 *)(p + 0x28) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x28));
            if (*(u32 *)(p + 0x2c) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x2c));
            if (*(u32 *)(p + 0x30) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x30));
            if (*(u32 *)(p + 0x38) != 0U) fn_800077F8(lbl_801A8760, *(void **)(p + 0x38));
        } else {
            fn_800077F8(lbl_801A8760, (void *)(*(u32 *)(p + 0x20) - 0x20));
        }
        fn_800077F8(lbl_801A8760, p);
    }
}

void *fn_8001000C(s32 arg0, u32 arg1) {
    extern u32 fn_8000BB98();
    extern u32 fn_8000BC78();
    extern void *fn_8000790C();
    extern s32 fn_801588A4();
    extern void *memcpy(void *, const void *, unsigned long);
    u32 var_r31;
    u32 var_r3;
    u8 pad[8];

    var_r3 = (arg1 == 0U) ? fn_8000BB98() : fn_8000BC78();
    if (var_r3 == 0) {
        return NULL;
    }
    var_r31 = (arg1 == 0U) ? fn_80007870(lbl_801A8760, 0x44) : (u32)fn_8000790C(lbl_801A8760, 0x44);
    arg1 = var_r31;
    if (var_r31 == 0) {
        fn_800077F8(lbl_801A8760, var_r3);
        return NULL;
    }
    memcpy((void *)arg1, (void *)var_r3, 0x20);
    if (fn_801588A4(arg1, var_r3, *(s32 *)var_r31) != 0) {
        fn_800077F8(lbl_801A8760, arg1);
        fn_800077F8(lbl_801A8760, var_r3);
        return NULL;
    }
    return (void *)var_r31;
}

void fn_80010120(void) {
    lbl_801AA440.f0 = 0;
    lbl_801AA440.f4 = 1;
    lbl_801AA440.f8 = &lbl_801AA440.f4;
    lbl_801AA440.fC = &lbl_801AA440.f4;
}

s16 fn_80010144(void) {
    return lbl_801AA440.f0;
}

u32 fn_80010160(s32 arg0) {
    s32 i;
    u32 *n;
    u32 v;
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= lbl_801AA440.f0) {
        return 0;
    }
    n = lbl_801AA440.fC;
    i = 0;
    while ((v = *n) != 1) {
        if (i == arg0) {
            return v;
        }
        n = *(u32 **)(n + 2);
        i++;
    }
    return 0;
}

void *fn_800101C0(s32 arg0) {
    u32 *n;
    if (arg0 != 0) {
        return &lbl_801AA440;
    }
    n = lbl_801AA440.fC;
    while (*n != 1) {
        n = *(u32 **)(n + 2);
    }
    return n;
}

s32 fn_800101EC(u32 **arg0) {
    u32 *p = *arg0;
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

extern s32 fn_8014B7B0(s32);
extern void fn_800112E8(void *, s32);
struct EOwner;
void fn_800114F0(struct EOwner *, s32);
void *fn_80010210(void *arg0, s32 arg1, s32 arg2) {
    L440 *g = &lbl_801AA440;
    s32 *owner;
    s32 *o;
    s32 *n;
    s32 cnt;
    s32 hash;
    s32 v0;
    s32 v1;
    u32 tbl;
    u32 *list;
    u32 *p;
    s16 *a;
    s16 *b;
    s32 sz;

    owner = fn_8000F478((s32)arg0, arg2 | 1);
    if (owner == NULL) {
        return NULL;
    }
    cnt = 0;
    p = list = *(u32 **)owner[10];
    while (*p != 0) {
        p++;
        cnt++;
    }
    if (arg1 >= cnt) {
        return NULL;
    }
    hash = fn_8014B7B0(*(s32 *)list[arg1]);
    tbl = owner[11];
    a = NULL;
    b = NULL;
    v0 = -1;
    v1 = -1;
    sz = 0;
    if (tbl != 0) {
        s32 *e = *(s32 **)(tbl + arg1 * 4);
        a = (s16 *)e[0];
        b = (s16 *)e[1];
    }
    if (a != NULL) {
        v0 = *a;
    }
    if (v0 > 0) {
        sz = v0;
    }
    if (b != NULL) {
        v1 = *b;
    }
    if (v1 > sz) {
        sz = v1;
    }
    o = (s32 *)fn_80007870(lbl_801A8760, sz * 0xB4 + 0x120);
    if (o == NULL) {
        return NULL;
    }
    g->f0 += 1;
    n = (s32 *)g->f8;
    ((s32 *)n[2])[1] = (s32)(o + 1);
    o[1] = (s32)o;
    o[2] = (s32)n;
    o[3] = n[2];
    n[2] = (s32)(o + 1);
    o[4] = 1;
    o[5] = (s32)(o + 4);
    o[6] = (s32)(o + 4);
    o[9] = (s32)a;
    o[10] = (s32)b;
    o[0] = 0;
    o[7] = (s32)owner;
    o[8] = list[arg1];
    o[11] = 0;
    o[12] = hash;
    o[13] = sz;
    o[64] = 0;
    o[65] = 0;
    o[66] = 0;
    o[68] = 0;
    o[70] = -1;
    o[69] = 0;
    o[71] = -1;
    fn_80102F84(o + 15);
    fn_80102F84(o + 27);
    fn_80102F84(o + 39);
    fn_80102F84(o + 51);
    o[63] = 0;
    if (sz != 0) {
        o[14] = (s32)(o + 72);
        fn_800112E8(o, 0);
        fn_800114F0((struct EOwner *)o, 0);
    } else {
        o[14] = 0;
    }
    return o;
}

static inline u32 *fn_800105A8_first(void) {
    u32 *n;
    u32 v;
    s32 i;
    if (lbl_801AA440.f0 <= 0) {
        return NULL;
    }
    n = lbl_801AA440.fC;
    i = 0;
    while ((v = *n) != 1) {
        if (i == 0) {
            return (u32 *)v;
        }
        n = *(u32 **)(n + 2);
        i++;
    }
    return NULL;
}

void fn_800114F0(EOwner *, s32);
void fn_8001AD14(u8 *);
void fn_8001040C(void *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern void fn_8014BCDC(s32);
    void **p = (void **)arg0;
    void **temp_r5;
    void **temp_r6;
    fn_800114F0(arg0, 1);
    fn_8001AD14(arg0);
    if (p[0x2C / 4] != 0) {
        fn_8016247C(p[0x2C / 4]);
    } else {
        fn_8014BCDC((s32)p[0x30 / 4]);
    }
    lbl_801AA440.f0 -= 1;
    temp_r6 = (void **)p[2];
    temp_r5 = (void **)p[3];
    temp_r6[2] = temp_r5;
    temp_r5[1] = temp_r6;
    fn_800077F8(lbl_801A8760, arg0);
}

#pragma push
#pragma dont_inline on
void fn_800105A8(void) {
    u32 *o;
    u32 *p;
    u32 *n;
    s32 i;
    for (;;) {
        if (lbl_801AA440.f0 <= 0) {
            o = NULL;
        } else {
            n = lbl_801AA440.fC;
            i = 0;
            while ((o = (u32 *)*n) != (u32 *)1) {
                if (i == 0) {
                    break;
                }
                n = *(u32 **)(n + 2);
                i++;
            }
            if (o == (u32 *)1) {
                o = NULL;
            }
        }
        if (o == NULL) {
            break;
        }
        if (o[0] & 0x10000) {
            p = (u32 *)o[0x18 / 4];
            while (*p != 1) {
                fn_8001040C(p);
                p = *(u32 **)(p + 2);
            }
        }
        fn_8001040C(o);
    }
}

typedef struct Sub75D4 {
    u32 flags;
    u8 pad[0x70];
    f32 v[12];
} Sub75D4;

typedef struct Obj75D4 {
    u32 flags;
    u8 pad0[0x28];
    s32 unk2C;
    s32 unk30;
    s32 count;
    Sub75D4 *arr;
} Obj75D4;

void *fn_80010210(void *, s32, s32);
extern void fn_80010494(u32);
extern s32 fn_800C8FB4(s32, void *, void *, void *, void *);
s32 fn_8001066C(s32 *arg0, s32 arg1) {
    s32 pad[2];
    s32 count = 0;
    s32 i = 0;
    s32 *p = (s32 *)arg0[7];
    arg0[0] |= 0x10000;
    while (i < arg1) {
        s32 *n = fn_80010210(p + 5, 0, *p);
        s32 *h = (s32 *)arg0[5];
        count++;
        i++;
        ((s32 *)h[2])[1] = (s32)(n + 4);
        n[4] = (s32)n;
        n[5] = (s32)h;
        n[6] = h[2];
        h[2] = (s32)(n + 4);
    }
    return count;
}

s32 *fn_80010700(s32 *arg0, s32 arg1) {
    u32 next;
    s32 *p;
    s32 i = 1;
    if (arg1 == 0 && !(*arg0 & 0x20000)) {
        return arg0;
    }
    p = (s32 *)arg0[6];
    while ((next = p[0]) != 1) {
        arg0 = (s32 *)next;
        if (arg1 < 0) {
            if (!(*arg0 & 0x20000)) {
                return arg0;
            }
        } else if (i == arg1) {
            if (!(*arg0 & 0x20000)) {
                return arg0;
            }
            return NULL;
        }
        p = (s32 *)p[2];
        i++;
    }
    return NULL;
}

extern void fn_80010778(void *, void *, void *, void *, u32);
extern void fn_801537B0(void *, void *, void *, void *, u32);
void fn_80010A64(void *a0, void *a1, void *a2) {
    u8 *arg0 = a0;
    u8 *arg1 = a1;
    u8 *o;
    int ok;
    if (!(*(u32 *)arg1 & 2)) {
        if (!(*(u32 *)arg1 & 4)) {
            fn_80006DDC((f32 *)(arg1 + 0x34), (f32 *)(arg1 + 0x24));
        }
        *(f32 *)(arg0 + 0x1C) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(arg0 + 0x20) = *(f32 *)(arg1 + 0x38);
        *(f32 *)(arg0 + 0x24) = *(f32 *)(arg1 + 0x3C);
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(arg0 + 0x30) = *(f32 *)(arg1 + 0x18);
        *(f32 *)(arg0 + 0x34) = *(f32 *)(arg1 + 0x1C);
        *(f32 *)(arg0 + 0x38) = *(f32 *)(arg1 + 0x4);
        *(f32 *)(arg0 + 0x3C) = *(f32 *)(arg1 + 0x8);
        *(f32 *)(arg0 + 0x40) = *(f32 *)(arg1 + 0xC);
    }
    if (!(*(u32 *)arg1 & 6)) {
        o = *(u8 **)(arg0 + 0xC);
        ok = 0;
        if (o != 0 && *(u32 *)(o + 0x74) != 0) ok = 1;
        fn_80010778(a2, arg1 + 0x24, arg0 + 0x2C, arg0 + 0x38, ok ? *(u32 *)(o + 0x74) : 0);
        return;
    }
    o = *(u8 **)(arg0 + 0xC);
    ok = 0;
    if (o != 0 && *(u32 *)(o + 0x74) != 0) ok = 1;
    fn_801537B0(a2, arg0 + 0x2C, arg0 + 0x1C, arg0 + 0x38, ok ? *(u32 *)(o + 0x74) : 0);
}

#pragma pop
void fn_80011238(EObj *o) {
    ENode *n;
    ENode *first;
    s32 ok;
    s32 pad[2];
    fn_8014C31C(o, 0x600000);
    if (lbl_801FF4D4 == lbl_801FF4D0) {
        lbl_801FF4D8 = o;
    }
    lbl_801FF4D0++;
    if (o->f14 & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        first = o->f18;
        if (first != NULL) {
            n = first;
            while (n != NULL) {
                if (lbl_801FF4E0 == lbl_801FF4DC) {
                    lbl_801FF4E4 = n;
                }
                lbl_801FF4DC++;
                n = n->next;
            }
        }
    }
}

extern void fn_80013F24();
void fn_800112E8(void *a0, s32 unused) {
    char *arg0 = a0;
    s32 off;
    s32 i;
    for (i = 0; i < *(s32 *)(arg0 + 0x34); i++) {
        char *p;
        off = i * 0xB4;
        fn_80013F24(*(char **)(arg0 + 0x38) + off, 0);
        lbl_801FF4D4 = (*(s16 **)(arg0 + 0x24))[i + 1];
        lbl_801FF4E0 = (*(s16 **)(arg0 + 0x28))[i + 1];
        if (i >= **(s16 **)(arg0 + 0x24)) lbl_801FF4D4 = -1;
        if (i >= **(s16 **)(arg0 + 0x28)) lbl_801FF4E0 = -1;
        *(char **)(*(char **)(arg0 + 0x38) + off + 0xA4) = arg0;
        if (lbl_801FF4D4 >= 0 || lbl_801FF4E0 >= 0) {
            lbl_801FF4D0 = 0;
            lbl_801FF4DC = 0;
            lbl_801FF4D8 = 0;
            lbl_801FF4E4 = 0;
            fn_80149E88(*(void **)(arg0 + 0x30), fn_80011238, 0);
            *(void **)(*(char **)(arg0 + 0x38) + off + 0xA8) = lbl_801FF4D8;
            *(void **)(*(char **)(arg0 + 0x38) + off + 0xB0) = lbl_801FF4E4;
            if (lbl_801FF4D4 >= 0) {
                p = *(char **)((char *)lbl_801FF4D8 + 0x84);
                if (0.0f == *(f32 *)(p + 0x20) && 0.0f == *(f32 *)(p + 0x24) && 0.0f == *(f32 *)(p + 0x28)
                    && 1.0f == *(f32 *)(p + 0x2C) && 1.0f == *(f32 *)(p + 0x30) && 1.0f == *(f32 *)(p + 0x34)
                    && 1.0f == *(f32 *)(p + 0x14) && 1.0f == *(f32 *)(p + 0x18) && 1.0f == *(f32 *)(p + 0x1C)) {
                    fn_80102F84(*(char **)(arg0 + 0x38) + off + 0x74);
                } else {
                    *(u32 *)(*(char **)(arg0 + 0x38) + off) |= 0x20;
                    fn_801537B0(*(char **)(arg0 + 0x38) + off + 0x74, p + 0x20, p + 0x14, p + 0x2C, 0);
                }
            }
        }
    }
    *(u32 *)*(char **)(arg0 + 0x38) |= 8;
}

void fn_800114F0(EOwner *p, s32 mode) {
    u8 sp[0x30];
    ESlot *s;
    s32 off;
    s32 i;
    EObj *o;
    fn_80102F84(sp);
    off = 0;
    for (i = 0; i < p->count; i++) {
        s = (ESlot *)((char *)p->slots + off);
        o = s->obj;
        if (o != NULL) {
            switch (mode) {
            case 0:
                fn_8014C11C(o, 0x10000 - 0x8000);
                s->link = o->f84;
                o->f84 = s;
                o->vt->f40 = (void *)fn_80010BAC;
                break;
            case 1:
                fn_8014C31C(o, 0x10000 - 0x8000);
                o->f84 = s->link;
                break;
            case 2:
                s->flags |= 6;
                break;
            case 3:
                s->flags &= ~6;
                break;
            }
        }
        off += 0xB4;
    }
}

void fn_800115E8(EOwner *p, s32 arg1) {
    s32 off = 0;
    s32 i = 0;
    ESlot *s;
    EObj *o;
    for (; i < p->count; i++) {
        s = (ESlot *)((char *)p->slots + off);
        o = s->obj;
        if (o != NULL) {
            if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                s->flags &= ~0x1C0;
                if (o != NULL) {
                    if (!eobj_check(o)) {
                        fn_8014D808(o);
                    }
                }
            }
        }
        off += 0xB4;
    }
    if (p->flags & 0x40) {
        fn_8014B2F0(p->f30);
    } else {
        fn_80149CB0(p->f30);
    }
}

void fn_800116E4(EObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check(o)) {
            fn_8014D598(o);
        }
    }
}

void fn_80011750(EOwner *p) {
    s32 off, i;
    EObj *o;
    ESlot *s;
    fn_800115E8(p, 0);
    if (p->flags & 0x20) {
        fn_80149E88(p->f30, fn_800116E4, 0);
    } else if (p->flags & 0x10) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            o = *(EObj **)((char *)p->slots + off + 0xA8);
            if (o != NULL) {
                if (o != NULL) {
                    if (eobj_check(o)) {
                        fn_8014D598(o);
                    }
                }
            }
            off += 0xB4;
        }
    }
    if (p->slots != NULL) {
        s = p->slots;
        if (*(void **)((char *)s + 0xA8) != NULL) {
            fn_80102FB0(*(char **)((char *)s + 0xA8) + 0x44, (char *)p + 0x6C);
        }
    }
}

void fn_80011864(EOwner *p) {
    s32 off, i;
    EObj *o;
    if (p->flags & 0x40) {
        fn_8014B2F0(p->f30);
    } else {
        fn_80149CB0(p->f30);
    }
    i = 0;
    off = 0;
    for (; i < p->count; i++) {
        o = *(EObj **)((char *)p->slots + off + 0xA8);
        if (o != NULL) {
            if (!eobj_check(o)) {
                fn_8014D808(o);
            }
        }
        off += 0xB4;
    }
    fn_80149E88(p->f30, fn_800116E4, 0);
    if (p->slots != NULL) {
        void *q = p->slots->obj;
        if (q != NULL) {
            fn_80102FB0((char *)q + 0x44, (char *)p + 0x6C);
        }
    }
}

static inline void fn_800125D4_sub(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x38);
    u8 *q;
    u8 *r;
    *(u32 *)p &= ~0x1D0;
    q = *(u8 **)(arg0 + 0x38);
    r = *(u8 **)(q + 0xA8);
    fn_80010A64(r, q, *(u8 **)(q + 0xA4) + 0xCC);
    if (*(u32 *)q & 8) {
        u8 *s = *(u8 **)(q + 0xA4);
        fn_80102FE4(s + 0x9C, s + 0xCC, r + 0x44);
    }
    if (*(u8 **)(r + 0xC) != 0) {
        fn_80102FE4(*(u8 **)(r + 0xC) + 0x44, r + 0x44, r + 0x44);
    } else if (*(void **)(arg0 + 0xFC) != 0) {
        fn_80102FE4(*(void **)(arg0 + 0xFC), r + 0x44, r + 0x44);
    }
    *(u32 *)q |= 0x1D0;
}

#pragma push
#pragma dont_inline on
void fn_80011974(u8 *a, s32 arg1) {
    s32 pad[2];
    u8 *q;
    u8 *p;
    u8 *o;
    int ok;
    p = *(u8 **)(a + 0x38);
    q = *(u8 **)(p + 0xA8);
    if (arg1 == 0) {
        u8 *a2 = *(u8 **)(p + 0xA4) + 0xCC;
        if (!(*(u32 *)p & 2)) {
            if (!(*(u32 *)p & 4)) {
                fn_80006DDC((f32 *)(p + 0x34), (f32 *)(p + 0x24));
            }
            *(f32 *)(q + 0x1C) = *(f32 *)(p + 0x34);
            *(f32 *)(q + 0x20) = *(f32 *)(p + 0x38);
            *(f32 *)(q + 0x24) = *(f32 *)(p + 0x3C);
            *(f32 *)(q + 0x2C) = *(f32 *)(p + 0x14);
            *(f32 *)(q + 0x30) = *(f32 *)(p + 0x18);
            *(f32 *)(q + 0x34) = *(f32 *)(p + 0x1C);
            *(f32 *)(q + 0x38) = *(f32 *)(p + 0x4);
            *(f32 *)(q + 0x3C) = *(f32 *)(p + 0x8);
            *(f32 *)(q + 0x40) = *(f32 *)(p + 0xC);
        }
        if (!(*(u32 *)p & 6)) {
            o = *(u8 **)(q + 0xC);
            ok = 0;
            if (o != 0 && *(u32 *)(o + 0x74) != 0) ok = 1;
            fn_80010778(a2, p + 0x24, q + 0x2C, q + 0x38, ok ? *(u32 *)(o + 0x74) : 0);
        } else {
            o = *(u8 **)(q + 0xC);
            ok = 0;
            if (o != 0 && *(u32 *)(o + 0x74) != 0) ok = 1;
            fn_801537B0(a2, q + 0x2C, q + 0x1C, q + 0x38, ok ? *(u32 *)(o + 0x74) : 0);
        }
    }
    if (*(u32 *)p & 8) {
        u8 *r = *(u8 **)(p + 0xA4);
        fn_80102FE4(r + 0x9C, r + 0xCC, q + 0x44);
    }
    if (*(u8 **)(q + 0xC) != NULL) {
        fn_80102FE4(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
    } else if (*(void **)(a + 0xFC) != NULL) {
        fn_80102FE4(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
    }
    *(u32 *)p |= 0x1D0;
}

extern void fn_80012874(void *, f32 *);
extern void fn_80010A64(void *, void *, void *);
void fn_800123B8(u8 *o, f32 *arg1) {
    f32 v[3];
    if (*(u32 *)o & 0x400) {
        fn_80012874(o, v);
        *(f32 *)(o + 0xA8) += arg1[0] - v[0];
        *(f32 *)(o + 0xB8) += arg1[1] - v[1];
        *(f32 *)(o + 0xC8) += arg1[2] - v[2];
        F123_tail(o);
    } else {
        fn_80012874(o, v);
        *(f32 *)(o + 0xC8) += arg1[0] - v[0];
        *(f32 *)(o + 0xA8) += arg1[1] - v[1];
        *(f32 *)(o + 0xB8) += arg1[2] - v[2];
        F123_tail2(o);
    }
}

void fn_800125D4(u8 *arg0, f32 *arg1) {
    u8 *p;
    u8 *q;
    u8 *r;
    if (*(u32 *)arg0 & 0x400) {
        *(f32 *)(arg0 + 0xA8) += arg1[0];
        *(f32 *)(arg0 + 0xB8) += arg1[1];
        *(f32 *)(arg0 + 0xC8) += arg1[2];
        p = *(u8 **)(arg0 + 0x38);
        *(u32 *)p &= ~0x1D0;
        q = *(u8 **)(arg0 + 0x38);
        r = *(u8 **)(q + 0xA8);
        fn_80010A64(r, q, *(u8 **)(q + 0xA4) + 0xCC);
        if (*(u32 *)q & 8) {
            u8 *s = *(u8 **)(q + 0xA4);
            fn_80102FE4(s + 0x9C, s + 0xCC, r + 0x44);
        }
        if (*(u8 **)(r + 0xC) != 0) {
            fn_80102FE4(*(u8 **)(r + 0xC) + 0x44, r + 0x44, r + 0x44);
        } else if (*(void **)(arg0 + 0xFC) != 0) {
            fn_80102FE4(*(void **)(arg0 + 0xFC), r + 0x44, r + 0x44);
        }
        *(u32 *)q |= 0x1D0;
    } else {
        u8 *p2;
        u8 *q2;
        u8 *r2;
        *(f32 *)(arg0 + 0xC8) += arg1[0];
        *(f32 *)(arg0 + 0xA8) += arg1[1];
        *(f32 *)(arg0 + 0xB8) += arg1[2];
        p2 = *(u8 **)(arg0 + 0x38);
        *(u32 *)p2 &= ~0x1D0;
        q2 = *(u8 **)(arg0 + 0x38);
        r2 = *(u8 **)(q2 + 0xA8);
        fn_80010A64(r2, q2, *(u8 **)(q2 + 0xA4) + 0xCC);
        if (*(u32 *)q2 & 8) {
            u8 *s = *(u8 **)(q2 + 0xA4);
            fn_80102FE4(s + 0x9C, s + 0xCC, r2 + 0x44);
        }
        if (*(u8 **)(r2 + 0xC) != 0) {
            fn_80102FE4(*(u8 **)(r2 + 0xC) + 0x44, r2 + 0x44, r2 + 0x44);
        } else if (*(void **)(arg0 + 0xFC) != 0) {
            fn_80102FE4(*(void **)(arg0 + 0xFC), r2 + 0x44, r2 + 0x44);
        }
        *(u32 *)q2 |= 0x1D0;
    }
}

#pragma pop
void fn_80010A64(void *, void *, void *);
s32 fn_800127A4(void *arg0) {
    u8 *a = arg0;
    u8 *p = *(u8 **)(a + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    if (!(*(u32 *)p & 0x10)) {
        fn_80010A64(q, p, *(u8 **)(p + 0xA4) + 0xCC);
        if (*(u32 *)p & 8) {
            u8 *r = *(u8 **)(p + 0xA4);
            fn_80102FE4(r + 0x9C, r + 0xCC, q + 0x44);
        }
        if (*(u8 **)(q + 0xC) != NULL) {
            fn_80102FE4(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
        } else if (*(void **)(a + 0xFC) != NULL) {
            fn_80102FE4(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
        }
        *(u32 *)p |= 0x1D0;
    }
    return fn_80006854(*(f32 *)(q + 0x6C), *(f32 *)(q + 0x4C));
}

void fn_80012874(void *arg0, f32 *arg1) {
    u8 *a = arg0;
    u8 *p = *(u8 **)(a + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    if (!(*(u32 *)p & 0x10)) {
        fn_80010A64(q, p, *(u8 **)(p + 0xA4) + 0xCC);
        if (*(u32 *)p & 8) {
            u8 *r = *(u8 **)(p + 0xA4);
            fn_80102FE4(r + 0x9C, r + 0xCC, q + 0x44);
        }
        if (*(u8 **)(q + 0xC) != NULL) {
            fn_80102FE4(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
        } else if (*(void **)(a + 0xFC) != NULL) {
            fn_80102FE4(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
        }
        *(u32 *)p |= 0x1D0;
    }
    arg1[0] = *(f32 *)(q + 0x50);
    arg1[1] = *(f32 *)(q + 0x60);
    arg1[2] = *(f32 *)(q + 0x70);
}

extern void fn_80102FB0(void *dst, void *src);
void fn_8001295C(u8 *dst, u8 *src, s32 count) {
    s32 off;
    s32 i;
    fn_80102FB0(src + 0x3C, dst + 0x3C);
    fn_80102FB0(src + 0x9C, dst + 0x9C);
    fn_80102FB0(src + 0xCC, dst + 0xCC);
    i = 0;
    off = 0;
    for (; i < count; i++) {
        V3_8001295C *d, *s;
        V4_8001295C *d4, *s4;
        fn_80102FB0(*(u8 **)(*(u8 **)(src + 0x38) + off + 0xA8) + 0x44, *(u8 **)(*(u8 **)(dst + 0x38) + off + 0xA8) + 0x44);
        s = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 4);
        d = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 4);
        d->x = s->x; d->y = s->y; d->z = s->z;
        s = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 0x14);
        d = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x14);
        d->x = s->x; d->y = s->y; d->z = s->z;
        s = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 0x34);
        d = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x34);
        d->x = s->x; d->y = s->y; d->z = s->z;
        s4 = (V4_8001295C *)(*(u8 **)(src + 0x38) + off + 0x24);
        d4 = (V4_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x24);
        d4->x = s4->x; d4->y = s4->y; d4->z = s4->z; d4->w = s4->w;
        off += 0xB4;
    }
}

extern f32 lbl_801AA450[];
void fn_80012AB4(f32 *o) {
    f32 *t = lbl_801AA450;
    if (lbl_801FF4D0 < 0) {
        if (lbl_801FF4D8 == o) {
            lbl_801FF4D0 = 1;
        }
        return;
    }
    o[0x14] += t[3];
    o[0x18] += t[7];
    o[0x1C] += t[11];
    lbl_801FF4D0++;
}

extern void fn_80012AB4(f32 *);
#pragma dont_inline on
void fn_80012B20(char *arg0) {
    char *p = *(char **)(arg0 + 0x38);
    f32 *t = lbl_801AA450;
    if (p != NULL) {
        char *q = *(char **)(p + 0xA8);
        if (q != NULL) {
            t[3] = *(f32 *)(q + 0x50) - *(f32 *)(arg0 + 0x78);
            t[7] = *(f32 *)(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x60) - *(f32 *)(arg0 + 0x88);
            t[11] = *(f32 *)(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x70) - *(f32 *)(arg0 + 0x98);
            lbl_801FF4D0 = -1;
            lbl_801FF4D8 = *(void **)(*(char **)(arg0 + 0x38) + 0xA8);
            fn_80149E88(*(void **)(arg0 + 0x30), fn_80012AB4, 0);
            fn_80102FB0(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x44, arg0 + 0x6C);
        }
    }
}

typedef struct { u32 flags; u8 pad[0xA4]; void *obj; u8 pad2[8]; } E14Ent;
typedef struct { u32 flags; u8 pad[0x30]; s32 count; E14Ent *ents; } E14Grp;
typedef struct { u8 pad[0x28]; u32 f28; } E14Obj;

void fn_80012BE4(void *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    extern void fn_8013D768(void);
    extern void fn_8013D8D0(void *);
    extern void fn_8013D738(void);
    extern void fn_8013C9F4(int, void *);
    extern void fn_8013D68C(void *);
    extern void fn_8014B3A4(u32, int, int, int);
    extern u8 lbl_8017C0A0[];
    u8 *r1, *r2;
    u8 *file = lbl_8017C0A0;

    fn_8013D768();
    fn_8013D8D0(file + 0x60);
    fn_8013D738();
    switch (arg5 & 0xF0) {
    case 0:
        fn_8013C9F4(0, file + 0xD4);
        break;
    case 0x10:
        fn_8013C9F4(0, file + 0xE0);
        break;
    case 0x20:
        fn_8013C9F4(0, file + 0xEC);
        break;
    default:
    case 0x30:
        fn_8013C9F4(0, file + 0xF8);
        break;
    }
    switch (arg5 & 0xF00) {
    case 0:
        file[0x10] = arg1;
        file[0x11] = arg2;
        file[0x12] = arg3;
        file[0x13] = arg4;
        fn_8013D68C(file);
        break;
    default:
    case 0x100:
        *(s32 *)(file + 0x50) = 1;
        file[0x40] = arg1;
        file[0x41] = arg2;
        file[0x42] = arg3;
        file[0x43] = arg4;
        fn_8013D68C(file + 0x30);
        break;
    }
    fn_8014B3A4(*(u32 *)((char *)arg0 + 0x28), 0, 5, 0x4000000);
}

void fn_80012D14(void *a0, void *a1, u32 arg2) {
    extern void fn_8014B3A4(u32, int, int, int);
    extern void fn_8014C1B8(void *, s32);
    extern void fn_8014C3B8(void *, s32);
    extern s32 fn_80163504(s32);
    E14Grp *arg0;
    E14Obj *arg1;
    s32 i;
    s32 off;
    u32 t;
    arg0 = a0;
    arg1 = a1;
    if (arg0->flags & 0x1000) {
        if (arg2 == 2) {
            fn_80012BE4(arg1, 0x80, 0x80, 0x80, 0x80, 0x120);
        }
    } else {
        if (arg2 == 2) {
            t = arg1->f28;
            fn_8014B3A4(t, 0, fn_80163504(arg2), 0);
            for (i = 0, off = 0; i < arg0->count; i++, off += sizeof(E14Ent)) {
                E14Ent *p = (E14Ent *)((u8 *)arg0->ents + off);
                if (p->flags & 0x10000) {
                    fn_8014C3B8(p->obj, 0x10);
                }
                p = (E14Ent *)((u8 *)arg0->ents + off);
                if (p->flags & 0x20000) {
                    fn_8014C1B8(p->obj, 0x10);
                }
            }
            fn_80012BE4(arg1, 0x80, 0x80, 0x80, 0x20, 0x10);
            return;
        }
        t = arg1->f28;
        fn_8014B3A4(t, 0, fn_80163504(arg2), 0);
    }
}

typedef struct { u32 flags; } E54Node;
typedef struct { u8 pad[0x28]; u32 f28; E54Node *node; } E54Obj;
typedef struct { u8 pad[0x34]; s32 f34; } E54G;
extern void fn_80012D14(void *, void *, u32);
extern void fn_80012FBC(void *, s32, s32);
extern void fn_800130F8(void *, s32, s32);
extern void fn_80013B80(void);
extern void fn_80013BC4(void);
extern s32 fn_80163504(s32);
void fn_80012E54(void *arg0, u32 arg1) {
    extern u8 lbl_801AA0EC[];
    u32 *p = *(u32 **)((char *)arg0 + 0x2C);
    if (p != NULL) {
        if ((*p & 3) == 0) {
            s32 v;
            if (*p & 0x80) {
                fn_80013BC4();
            } else {
                fn_80013B80();
            }
            v = *(s32 *)(lbl_801AA0EC + 0x34);
            if (v == 0 && (*p & 0x100)) {
                v = 1;
            }
            fn_8014EF50(v, 0);
            goto tail;
        }
    } else {
tail:
        if (*p & 0x2000) {
            fn_80012D14(p, arg0, arg1);
            return;
        }
        if (*p & 0x800) {
            fn_80012FBC(p, p[0x10C / 4], 0);
            fn_800130F8(p, p[0x10C / 4], 1);
        }
        if (*p & 0x1000) {
            if (arg1 == 2) {
                fn_80012BE4(arg0, 0x80, 0x80, 0x80, 0x80, 0x120);
            }
        } else {
            u32 t = *(u32 *)((char *)arg0 + 0x28);
            fn_8014B3A4(t, 0, fn_80163504(arg1), 0);
        }
    }
}

#pragma dont_inline reset

void fn_80012F88(void) {

}

extern void fn_80012F88(void);
extern M2C_UNK fn_80163294(void *, s32, void *, void *);
extern void fn_801391D0(void *, s32);
extern void fn_801391E8(void *, s32);
extern void *fn_8014C0CC(void);
extern void *lbl_801FF4E8;
extern s32 lbl_801FF4EC;
void fn_80013048(void);
void fn_80012F8C(void *arg0, void *arg1) {
    fn_80163294(arg0, 1, fn_80012F88, arg1);
}

void fn_80012FBC(void *arg0, s32 idx, s32 mode) {
    s16 *cnt = *(s16 **)((char *)arg0 + 0x24);
    void *o;
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    o = (*(Ent12 **)((char *)arg0 + 0x38))[idx].obj;
    switch (mode) {
    case 0: fn_801391D0(o, 1); break;
    case 1: fn_801391E8(o, 1); break;
    }
}

void fn_80013048(void) {
    void *p = fn_8014C0CC();
    while (p != NULL) {
        if (p == lbl_801FF4E8) {
            p = p != NULL ? *(void **)((char *)p + 4) : NULL;
            continue;
        }
        switch (lbl_801FF4EC) {
        case 0: fn_801391D0(p, 1); break;
        case 1: fn_801391E8(p, 1); break;
        }
        p = p != NULL ? *(void **)((char *)p + 4) : NULL;
    }
}

void fn_800130F8(void *arg0, s32 idx, s32 mode) {
    s16 *cnt = *(s16 **)((char *)arg0 + 0x24);
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    lbl_801FF4E8 = (*(Ent12 **)((char *)arg0 + 0x38))[idx].obj;
    lbl_801FF4EC = mode;
    fn_80149E88(*(void **)((char *)arg0 + 0x30), fn_80013048, 0);
}

s32 fn_80013174(void *arg0) {
    extern void fn_80144C4C(f32);
    extern s32 fn_80145544(s32);
    extern void fn_8016C370(s32);
    extern f32 lbl_80200270;
    s32 pad[2];
    s32 *temp_r3_2;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = *(void **)((char *)arg0 + 0x1C);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = *(s32 **)(*(char **)((char *)temp_r3 + 0x28) + 4);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r31 = fn_80145544(*temp_r3_2);
    fn_80144C4C(lbl_80200270);
    fn_8016C370(temp_r31);
    return temp_r31;
}

s32 fn_800131E4(s32 arg0, s32 arg1) {
    extern void *fn_8000F478(s32, s32);
    extern void fn_80144C4C(f32);
    extern s32 fn_80145544(s32);
    extern void fn_8016C370(s32);
    extern f32 lbl_80200270;
    s32 pad[2];
    s32 *temp_r3_2;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = fn_8000F478(arg0, arg1 | 1);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = *(s32 **)(*(char **)((char *)temp_r3 + 0x28) + 4);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r31 = fn_80145544(*temp_r3_2);
    fn_80144C4C(lbl_80200270);
    fn_8016C370(temp_r31);
    return temp_r31;
}

s32 fn_80013258(void) {
    return 0;
}

s32 fn_80013260(void) {
    extern void *fn_8016317C(s32);
    extern void fn_8016C370(s32);
    extern void fn_8016247C(void *);
    s32 n = 0;
    u8 *p;
    for (;;) {
        p = fn_8016317C(0);
        if (p == NULL) break;
        fn_8016C370(0);
        p[6] = 0xFF;
        fn_8016247C(p);
        n++;
    }
    return n;
}

void fn_800132CC(u8 *arg0) {
    extern void fn_8013D240(s32);
    extern s32 fn_801434BC(s32);
    extern void fn_8016351C(void *, s32);
    extern void fn_8014EF50(s32, s32);
    extern void fn_8014366C();
    extern void fn_800C9E48(void *);
    extern void fn_800C9458(void *);
    extern void fn_800AEC00(void *);
    extern void fn_8014195C(s32);
    extern void fn_80156E5C(s32);
    extern u8 lbl_801AA0EC[];
    fn_8013D240(-1);
    if (fn_801434BC(*(s32 *)(arg0 + 0x28)) != 0) {
        fn_8016351C(arg0, 7);
        fn_8014EF50(*(s32 *)(lbl_801AA0EC + 0x34), *(s32 *)(lbl_801AA0EC + 0x38));
        fn_8014366C();
        fn_800C9E48(arg0);
        fn_800C9458(arg0);
        fn_800AEC00(arg0);
        fn_8014195C(0);
        fn_80156E5C(0);
    }
}

void *fn_80013358(u8 *arg0, s32 arg1) {
    extern s32 fn_80097E1C(void *);
    extern void *fn_80142730(void *, s32);
    extern void fn_801409F0(void *, f32);
    extern void fn_8014070C(void *, s32);
    extern f32 lbl_80200278;
    extern s16 lbl_801AA188[];
    u8 *t;
    s32 **ent;
    s32 *p;
    u8 *n;
    void *obj;
    u8 *c;
    u8 *list;

    t = *(u8 **)(arg0 + 0x1C);
    if (t == NULL) {
        return NULL;
    }
    t = *(u8 **)(t + 0x28);
    list = *(u8 **)(t + 8);
    if (arg1 >= fn_80097E1C(t)) {
        return NULL;
    }
    ent = (s32 **)(list + arg1 * 4);
    obj = (void *)fn_80142634((void *)(*ent)[0]);
    p = (s32 *)(*ent)[1];
    if (p != NULL) {
        fn_80142730(obj, *p);
    } else {
        fn_80142730(obj, 0);
    }
    fn_801409F0(obj, lbl_80200278);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x80)) {
        c = obj;
        while (c != NULL) {
            if (c == NULL) {
                n = NULL;
            } else {
                n = *(u8 **)(c + 0xC);
            }
            if (*(u16 *)(c + 8) & 3) {
                fn_8014070C(c, 0x20);
            }
            c = n;
        }
    }
    return obj;
}

s32 fn_8001345C(void *arg0, s32 arg1, s32 arg2) {
    extern void *fn_8000F478(void *, s32);
    extern s32 fn_80097E1C(void *);
    extern void fn_8014070C(void *, s32);
    extern void fn_801409F0(void *, f32);
    extern void *fn_80142634(s32);
    extern void fn_80142730(void *, s32);
    extern f32 lbl_80200278;
    void **e;
    u8 *n;
    u8 *next;
    s32 *t;
    void **tbl;
    void *obj;
    void *r;

    r = fn_8000F478(arg0, arg2 | 1);
    if (r == NULL) {
        return 0;
    }
    obj = *(void **)((u8 *)r + 0x28);
    tbl = *(void ***)((u8 *)obj + 8);
    if (arg1 >= fn_80097E1C(obj)) {
        return 0;
    }
    e = tbl + arg1;
    r = fn_80142634(**(s32 **)e);
    t = *(s32 **)((u8 *)*e + 4);
    if (t != NULL) {
        fn_80142730(r, *t);
    } else {
        fn_80142730(r, 0);
    }
    fn_801409F0(r, lbl_80200278);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x80)) {
        n = r;
        while (n != NULL) {
            if (n == NULL) {
                next = NULL;
            } else {
                next = *(u8 **)(n + 0xC);
            }
            if (*(u16 *)(n + 8) & 3) {
                fn_8014070C(n, 0x20);
            }
            n = next;
        }
    }
    return (s32)r;
}

s32 fn_80013564(void) {
    return 0;
}

s32 fn_8001356C(void) {
    s32 var_r31;

    var_r31 = 0;
loop_1:
    if (fn_8016317C(0x6000) != 0U) {
        fn_8016247C();
        var_r31 += 1;
        goto loop_1;
    }
    return var_r31;
}

void fn_800135B4(void *arg0, u32 arg1) {
    if (arg1 == 0) {
        if (lbl_801AA1F8[0] == 0) {
            fn_8014097C(*(void **)((u8 *)arg0 + 0x28));
        }
        fn_8014179C(*(void **)((u8 *)arg0 + 0x28));
        fn_80145108();
        fn_80141220();
    }
}

void fn_80140724(void *, s32);
void *fn_80142174(void);
void fn_8014070C(void *, s32);
void fn_80141FE4(void *, s32 *);
s32 fn_8001360C(void) {
    extern ZNode **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    ZNode *n;
    ZSub *s;
    ZSub *next;
    u8 pad[8];
    for (i = 0; i <= lbl_801FFFC8; i++) {
        for (n = lbl_801FFFEC[i & 0xFF]; n != 0; n = n->next) {
            if (n->id == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->sub; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        fn_80140724(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

s32 fn_800136C8(void) {
    extern ZNode **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    ZNode *n;
    ZSub *s;
    ZSub *next;
    u8 pad[8];
    for (i = 0; i <= lbl_801FFFC8; i++) {
        for (n = lbl_801FFFEC[i & 0xFF]; n != 0; n = n->next) {
            if (n->id == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->sub; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        fn_8014070C(s, 0x20);
                    }
                }
            }
        }
    }
    return i;
}

void *fn_80013784(void) {
    typedef struct { s32 v; } W;
    extern W lbl_8020027C;
    W sp14 = lbl_8020027C;
    W sp10;
    W pad[2];
    s32 r = (s32)fn_80142174();
    fn_8014070C((void *)r, 0);
    sp10 = sp14;
    fn_80141FAC((void *)r, (s32 *)&sp10);
    return (void *)r;
}

void *fn_800137D8(void) {
    typedef struct { s32 v; } W;
    typedef struct { s32 a, b, c; } W3;
    extern W lbl_80200280;
    extern W3 lbl_80178880;
    W sp20 = lbl_80200280;
    W3 sp14 = lbl_80178880;
    W sp10;
    W pad[2];
    s32 r = (s32)fn_80142174();
    fn_8014070C((void *)r, 5);
    sp10 = sp20;
    fn_80141FAC((void *)r, (s32 *)&sp10);
    fn_80141FE4((void *)r, (s32 *)&sp14);
    return (void *)r;
}

s32 fn_80013858(void) {
    extern void fn_8014070C(s32, s32);
    extern void fn_80141FAC(s32, Word13858 *);
    extern void fn_80141FCC(s32, s32, f32, f32);
    extern void fn_80141FE4(s32, Vec12_13858 *);
    extern s32 fn_80142174();
    extern Vec12_13858 lbl_8017888C;
    extern f32 lbl_80200278;
    extern Word13858 lbl_80200284;
    extern f32 lbl_80200288;
    Word13858 sp20 = lbl_80200284;
    f32 f31 = lbl_80200278;
    f32 f30 = lbl_80200288;
    Vec12_13858 v = lbl_8017888C;
    Word13858 sp10;
    s32 pad[2];
    s32 r31;

    r31 = fn_80142174();
    fn_8014070C(r31, 6);
    sp10.w = sp20.w;
    fn_80141FAC(r31, &sp10);
    fn_80141FE4(r31, &v);
    fn_80141FCC(r31, 0, f30, f31);
    return r31;
}

s32 fn_80013904(void) {
    extern void fn_8014070C(s32, s32);
    extern void fn_80141FAC(s32, Word13858 *);
    extern void fn_80141FB8(s32, s32, f32);
    extern void fn_80141FCC(s32, s32, f32, f32);
    extern void fn_80141FE4(s32, Vec12_13858 *);
    extern void fn_801420AC(s32, Vec12_13858 *);
    extern s32 fn_80142174();
    extern Vec12_13858 lbl_80178898;
    extern Vec12_13858 lbl_801788A4;
    extern f32 lbl_80200278;
    extern f32 lbl_80200288;
    extern Word13858 lbl_8020028C;
    extern f32 lbl_80200290;
    Word13858 sp2c = lbl_8020028C;
    f32 f31 = lbl_80200290;
    f32 f30 = lbl_80200278;
    Vec12_13858 v2 = lbl_80178898;
    f32 f29 = lbl_80200288;
    Vec12_13858 v1 = lbl_801788A4;
    Word13858 sp10;
    s32 pad[2];
    s32 r31;

    r31 = fn_80142174();
    fn_8014070C(r31, 7);
    sp10 = sp2c;
    fn_80141FAC(r31, &sp10);
    fn_80141FE4(r31, &v2);
    fn_801420AC(r31, &v1);
    fn_80141FCC(r31, 0, f29, f30);
    fn_80141FB8(r31, 0, f31);
    return r31;
}

void *fn_800139F8(u8 *arg0) {
    extern void *fn_8015711C(s32);
    extern s32 lbl_801FF4F0;
    u8 *a = *(u8 **)(arg0 + 0x1c);
    s32 *b;
    u8 *r;
    if (a == NULL) {
        return NULL;
    }
    b = *(s32 **)(*(u8 **)(a + 0x28) + 0xc);
    if (b == NULL) {
        return NULL;
    }
    r = fn_8015711C(*b);
    lbl_801FF4F0 = (s32)r;
    if (r != NULL) {
        *(s32 *)(r + 8) = 4;
    }
    return r;
}

void *fn_80013A5C(s32 arg0, s32 arg1) {
    extern void *fn_8015711C(s32);
    extern s32 lbl_801FF4F0;
    u8 *a = fn_8000F478(arg0, arg1 | 1);
    s32 *b;
    u8 *r;
    if (a == NULL) {
        return NULL;
    }
    b = *(s32 **)(*(u8 **)(a + 0x28) + 0xc);
    if (b == NULL) {
        return NULL;
    }
    r = fn_8015711C(*b);
    lbl_801FF4F0 = (s32)r;
    if (r != NULL) {
        *(s32 *)(r + 8) = 4;
    }
    return r;
}

s32 fn_80013AC4(void) {
    return 0;
}

s32 fn_80013ACC(void) {
    extern s32 lbl_801FF4F0;
    s32 var_r31;

    var_r31 = 0;
loop_1:
    if (fn_8016317C(0x7000) != 0U) {
        fn_8016247C();
        var_r31 += 1;
        goto loop_1;
    }
    fn_80156E5C(0);
    lbl_801FF4F0 = 0;
    return var_r31;
}

void fn_80013B24(u8 *arg0) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF4F0;
    extern void fn_80156E5C(s32);
    s32 pad[2];
    s32 v = *(s32 *)(arg0 + 0x28);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x100) {
        fn_80156E5C(v);
        lbl_801FF4F0 = v;
        return;
    }
    fn_80156E5C(0);
    lbl_801FF4F0 = 0;
}

void fn_80013B80(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF4F0;
    extern void fn_80156E5C(s32);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x100) {
        fn_80156E5C(lbl_801FF4F0);
    } else {
        fn_80156E5C(0);
    }
}

#pragma dont_inline on
void fn_80013BC4(void) {
    M2C_UNK fn_80156E5C(M2C_UNK);
    fn_80156E5C(0);
}
#pragma dont_inline reset

s32 fn_80013BE8(void *arg0) {
    void *t = *(void **)((char *)arg0 + 0x20);
    u32 *p;
    s32 n;
    p = *(u32 **)((char *)t + 4);
    if (p != NULL) {
        n = 0;
        while (*p != 0) { p++; n++; }
        return n;
    }
    p = *(u32 **)((char *)t + 8);
    if (p != NULL) {
        n = 0;
        while (*p != 0) { p++; n++; }
        return n;
    }
    p = *(u32 **)((char *)t + 0xC);
    if (p != NULL) {
        n = 0;
        while (*p != 0) { p++; n++; }
    }
    return n;
}

s32 fn_80013C70(void *arg0, s32 arg1) {
    extern f32 lbl_80200298;
    s32 fn_8014A620(s32, s32, s32, s32);
    s32 fn_8014A404(s32, f32);
    s32 ret = 0;
    u32 **d = *(u32 ***)((char *)arg0 + 0x20);
    u32 *p;
    s32 n;
    if (d[1] != NULL) {
        p = d[1];
        n = 0;
        while (*p != 0) { p++; n++; }
        if (n > arg1) {
            ret = 1;
            fn_8014A620(*(s32 *)((char *)arg0 + 0x30), d[1][arg1],
                        d[2] != NULL ? d[2][arg1] : 0,
                        d[3] != NULL ? d[3][arg1] : 0);
        }
    } else if (d[2] != NULL) {
        p = d[2];
        n = 0;
        while (*p != 0) { p++; n++; }
        if (n > arg1) {
            ret = 1;
            fn_8014A620(*(s32 *)((char *)arg0 + 0x30), 0, d[2][arg1],
                        d[3] != NULL ? d[3][arg1] : 0);
        }
    } else if (d[3] != NULL) {
        p = d[3];
        n = 0;
        while (*p != 0) { p++; n++; }
        if (n > arg1) {
            ret = 1;
            fn_8014A620(*(s32 *)((char *)arg0 + 0x30), 0, 0, d[3][arg1]);
        }
    }
    if (ret != 0) {
        fn_8014A404(*(s32 *)((char *)arg0 + 0x30), lbl_80200298);
    }
    return ret;
}

void fn_80013E00(void *arg0) {
    M2C_UNK fn_8014A404(s32);
    fn_8014A404(M2C_FIELD(arg0, s32 *, 0x30));
}

extern f32 lbl_80200298;
extern f32 lbl_8020029C;
extern f32 lbl_8017C1A8[];
void fn_80102F84(void *);
s32 fn_80140008(void *, s32, s32, void *, s32, f32 *, ...);
void fn_80013E24(f32 *arg0, f32 *arg1) {
    if (arg0[3] > arg1[1]) {
        arg1[0] = arg0[1];
        arg1[1] = arg0[3];
    }
}

void fn_80013E24(f32 *arg0, f32 *arg1);
s32 fn_80013E48(void *arg0, f32 *arg1, f32 *arg2) {
    f32 sp[2];
    void *p;
    sp[0] = lbl_80200298;
    sp[1] = lbl_8020029C;
    for (p = *(void **)((char *)arg0 + 0x30); p != NULL; p = *(void **)((char *)p + 8)) {
        fn_80140008(p, 6, 0xFFFF, fn_80013E24, 2, sp);
    }
    if (sp[1] < lbl_80200298) {
        *arg1 = lbl_80200298;
        *arg2 = lbl_8020029C;
        return -1;
    }
    *arg1 = sp[0];
    *arg2 = sp[1];
    return 0;
}

#pragma dont_inline on
s32 fn_80013EFC(void *arg0, f32 arg1) {
    fn_8014A404(M2C_FIELD(arg0, s32 *, 0x30));
    return 0;
}
#pragma dont_inline reset

void fn_80013F24(Obj80013F24 *o) {
    f32 *s = lbl_8017C1A8;
    *(u32 *)o = 0;
    *(u32 *)((char *)o + 0xA8) = 0;
    *(u32 *)((char *)o + 0xAC) = 0;
    *(u32 *)((char *)o + 0xB0) = 0;
    *(u32 *)((char *)o + 0xA4) = 0;
    o->flags |= 0x1C0;
    fn_80102F84((char *)o + 0x44);
    fn_80102F84((char *)o + 0x74);
    o->f[0] = s[3];
    o->f[1] = s[4];
    o->f[2] = s[5];
    o->f[3] = s[6];
    o->f[4] = s[7];
    o->f[5] = s[8];
    o->f[6] = s[9];
    o->f[7] = s[10];
    o->f[8] = s[11];
    o->f[9] = s[12];
    o->f[10] = s[13];
    o->f[11] = s[14];
    o->f[12] = s[15];
    o->f[13] = s[16];
    o->f[14] = s[17];
    o->f[15] = s[18];
}

void fn_800142F4(s32 arg0) {
    if (arg0 != 0) {
        fn_800077F8(lbl_801A8760, arg0);
    }
}

void fn_80014324(Obj14 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    if (arg2 < arg0->unk38) {
        for (i = 0; i < arg1; i++) {
            arg0[i].unk34[arg2] = arg3;
        }
    }
}

s32 fn_800143EC(Obj14 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0->unk38; i++) {
        if (fn_80014E2C(arg0, arg0->unk34[i], arg1) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_80014478(Obj14 *arg0, s32 arg1, f32 farg0) {
    s32 i;
    f32 z = lbl_802002A4;
    arg0->unkC = z;
    arg0->unk18 = z;
    if (arg0->flags & 0x200) {
        arg0->flags &= ~0x200;
        arg0->flags ^= 4;
    }
    for (i = 0; i < arg0->unk38; i++) {
        if (fn_80014E90(arg0, arg0->unk34[i], arg1, farg0) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_80014540(s32 *arg0) {
    s32 temp_r4;

    temp_r4 = *arg0;
    if (temp_r4 & 0x200) {
        *arg0 = temp_r4 & 0xFFFFFDFF;
        *arg0 ^= 4;
        return 1;
    }
    return 0;
}

s32 fn_80014570(Obj14 *arg0, Obj14 *arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < arg1->unk38; i++) {
        if (fn_80014E2C(arg0, arg1->unk34[i], arg2) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_800145E8(Obj14 *arg0, Obj14 *arg1, s32 arg2, f32 farg0) {
    s32 i;
    f32 z = lbl_802002A4;
    arg0->unkC = z;
    arg0->unk18 = z;
    if (arg0->flags & 0x200) {
        arg0->flags &= ~0x200;
        arg0->flags ^= 4;
    }
    for (i = 0; i < arg1->unk38; i++) {
        if (fn_80014E90(arg0, arg1->unk34[i], arg2, farg0) != 0) {
            return i;
        }
    }
    return -1;
}

extern void fn_8001469C(s32, s32, s32);
void fn_80014B04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    for (i = 0; i < arg2; i++) {
        fn_8001469C(arg0 + i * 0x40, arg1 + i * 0x40, arg4);
    }
}

u32 fn_80014DE4(s32 *arg0, s32 arg1);
s32 fn_80014B68(s32 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0[0x38 / 4]; i++) {
        if (fn_80014DE4(((s32 **)arg0[0x34 / 4])[i], arg1) != 0) {
            return 1;
        }
    }
    return 0;
}

void fn_80014BF0(Fn14BF0 *a) {
    if (a->cnt >= 0x5A) {
        f32 z;
        a->p24 = lbl_8017C234;
        a->p28 = lbl_8017C2EC;
        FN14BF0_W(0, 0x010044C1);
        z = lbl_802002A8;
        *(f32 *)(a->buf + 8) = z;
        FN14BF0_W(0xA0, 0x01002140);
        *(f32 *)(a->buf + 0xA4) = z;
        FN14BF0_W(0x140, 0x010004C0); FN14BF0_W(0x1E0, 0x010004C0); FN14BF0_W(0x280, 0x010004C0); FN14BF0_W(0x320, 0x010004C0);
        FN14BF0_W(0x3C0, 0x010004C0); FN14BF0_W(0x460, 0x010004C0); FN14BF0_W(0x500, 0x010004C0); FN14BF0_W(0x5A0, 0x010004C0);
        FN14BF0_W(0x640, 0x010004C0); FN14BF0_W(0x6E0, 0x010004C0); FN14BF0_W(0x780, 0x010004C0); FN14BF0_W(0x820, 0x010004C0);
        FN14BF0_W(0x8C0, 0x010004C0); FN14BF0_W(0x960, 0x010004C0); FN14BF0_W(0xA00, 0x010004C0); FN14BF0_W(0xAA0, 0x010004C0);
        FN14BF0_W(0xB40, 0x010004C0); FN14BF0_W(0xBE0, 0x010004C0); FN14BF0_W(0xC80, 0x010004C0);
        FN14BF0_W(0x2580, 0x020004C0); FN14BF0_W(0x2620, 0x020004C0); FN14BF0_W(0x26C0, 0x020004C0); FN14BF0_W(0x2760, 0x020004C0);
        FN14BF0_W(0x2800, 0x020004C0); FN14BF0_W(0x28A0, 0x020004C0); FN14BF0_W(0x2940, 0x020004C0); FN14BF0_W(0x29E0, 0x020004C0);
        FN14BF0_W(0x2A80, 0x020004C0); FN14BF0_W(0x2B20, 0x020004C0); FN14BF0_W(0x2BC0, 0x020004C0); FN14BF0_W(0x2C60, 0x020004C0);
        FN14BF0_W(0x2D00, 0x020004C0); FN14BF0_W(0x2DA0, 0x020004C0); FN14BF0_W(0x2E40, 0x020004C0);
        FN14BF0_W(0x2EE0, 0x040004C0); FN14BF0_W(0x2F80, 0x040004C0); FN14BF0_W(0x3020, 0x040004C0); FN14BF0_W(0x30C0, 0x040004C0);
        FN14BF0_W(0x3160, 0x040004C0); FN14BF0_W(0x3200, 0x040004C0); FN14BF0_W(0x32A0, 0x040004C0); FN14BF0_W(0x3340, 0x040004C0);
        FN14BF0_W(0x33E0, 0x040004C0); FN14BF0_W(0x3480, 0x040004C0); FN14BF0_W(0x3520, 0x040004C0); FN14BF0_W(0x35C0, 0x040004C0);
        FN14BF0_W(0x3660, 0x040004C0); FN14BF0_W(0x3700, 0x040004C0); FN14BF0_W(0x37A0, 0x040004C0);
    }
}

u32 fn_80014DE4(s32 *arg0, s32 arg1);
u32 fn_80014DE4(s32 *arg0, s32 arg1) {
    s16 a;
    if (arg0 == 0) {
        return 0;
    }
    a = ((s16 *)arg0)[2];
    if (arg1 < a || arg1 >= a + ((s16 *)arg0)[3]) {
        return 0;
    }
    return ((u32 *)arg0[2])[arg1 - a];
}

s32 fn_80014E2C(Obj14 *arg0, s32 arg1, s32 arg2) {
    s16 a;
    s16 *p = (s16 *)arg1;
    if (p == 0) {
        return 0;
    }
    *(s32 *)((u8 *)arg0 + 0x1c) = 0;
    a = p[2];
    if (arg2 < a || arg2 >= a + p[3]) {
        return 0;
    }
    if (((u32 *)*(u32 *)(p + 4))[arg2 - a] == 0) {
        return 0;
    }
    return 1;
}

s32 fn_80014E90(Obj14 *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern void fn_800156A8(void *, s32);
    extern s32 fn_80014F68(void *);
    typedef struct {
        u32 flags;
        u8 pad4[0x10];
        f32 unk14;
        u8 pad18[4];
        u32 *unk1C;
        s32 unk20;
    } O;
    O *o = (O *)arg0;
    s16 a;
    u32 *t;
    s16 *p = (s16 *)arg1;
    if (p == 0) {
        return 0;
    }
    o->unk1C = 0;
    a = p[2];
    if (arg2 < a || arg2 >= a + p[3]) {
        return 0;
    }
    t = (u32 *)((u32 *)*(u32 *)(p + 4))[arg2 - a];
    if (t == 0) {
        return 0;
    }
    o->unk1C = t;
    o->unk20 = arg2;
    if (0.0f == farg0) {
        o->unk14 = *(f32 *)((u8 *)o->unk1C + 8);
    } else {
        o->unk14 = farg0;
    }
    if (!(o->flags & 0x80)) {
        fn_800156A8(o, 0);
    }
    o->flags &= ~2;
    return fn_80014F68(o);
}

void fn_80015538(f32 *m) {
    extern f32 lbl_802002A0;
    extern f32 lbl_802002A8;
    extern f32 fn_80103BF4(void *);
    V3_8001295C v[3];
    f32 len;
    v[2].x = lbl_802002A8;
    v[2].y = lbl_802002A0;
    v[2].z = lbl_802002A0;
    v[1].x = m[1];
    v[1].y = m[5];
    v[1].z = m[9];
    v[0].x = m[2];
    v[0].y = m[6];
    v[0].z = m[10];
    len = fn_80103BF4(&v[1]);
    if (lbl_802002A0 != len) {
        f32 s = lbl_802002A8 / len;
        v[1].x *= s;
        v[1].y *= s;
        v[1].z *= s;
    }
    V3Cross_80015538(&v[2], &v[1], &v[0]);
    len = fn_80103BF4(&v[0]);
    if (lbl_802002A0 != len) {
        f32 s = lbl_802002A8 / len;
        v[0].x *= s;
        v[0].y *= s;
        v[0].z *= s;
    }
    m[0] = v[2].x;
    m[4] = v[2].y;
    m[8] = v[2].z;
    m[1] = v[1].x;
    m[5] = v[1].y;
    m[9] = v[1].z;
    m[2] = v[0].x;
    m[6] = v[0].y;
    m[10] = v[0].z;
}

extern u8 lbl_8017C1F4[];
void fn_80015998(EntList *arg0) {
    u8 *e;
    u8 *q;
    u8 *t;
    s32 i;
    f32 z = lbl_802002A0;
    for (i = 0; i < arg0->n; i++) {
        e = arg0->ents + i * 0xa0;
        *(s32 *)e = 0x01000000;
        *(s32 *)(e + 0xc) = 0;
        if (i < arg0->n) {
            q = arg0->srcs + i * 0xb4;
            if (*(u32 *)(q + 0xa8) == 0) {
                continue;
            }
            *(u8 **)(e + 0xc) = q;
        }
        *(s32 *)(e + 0x10) = 0;
        t = lbl_8017C1F4 + 0x10;
        *(s32 *)(e + 0x14) = 0;
        *(f32 *)(e + 0x18) = z;
        *(s32 *)(e + 0x1c) = 0;
        *(s32 *)(e + 0x30) = 0;
        *(f32 *)(e + 0x20) = lbl_8017C1B4[0];
        *(f32 *)(e + 0x24) = lbl_8017C1B4[1];
        *(f32 *)(e + 0x28) = lbl_8017C1B4[2];
        *(f32 *)(e + 0x2c) = lbl_8017C1B4[3];
        *(u8 **)(e + 0x38) = lbl_8017C1F4;
        *(s32 *)(e + 0x40) = 0;
        *(s32 *)(e + 0x44) = 0;
        *(f32 *)(e + 0x48) = z;
        *(s32 *)(e + 0x4c) = 0;
        *(s32 *)(e + 0x60) = 0;
        *(f32 *)(e + 0x50) = lbl_8017C1B4[4];
        *(f32 *)(e + 0x54) = lbl_8017C1B4[5];
        *(f32 *)(e + 0x58) = lbl_8017C1B4[6];
        *(f32 *)(e + 0x5c) = lbl_8017C1B4[7];
        *(u8 **)(e + 0x68) = t;
        t += 0x10;
        *(s32 *)(e + 0x70) = 0;
        *(s32 *)(e + 0x74) = 0;
        *(f32 *)(e + 0x78) = z;
        *(s32 *)(e + 0x7c) = 0;
        *(s32 *)(e + 0x90) = 0;
        *(f32 *)(e + 0x80) = lbl_8017C1B4[8];
        *(f32 *)(e + 0x84) = lbl_8017C1B4[9];
        *(f32 *)(e + 0x88) = lbl_8017C1B4[10];
        *(f32 *)(e + 0x8c) = lbl_8017C1B4[11];
        *(u8 **)(e + 0x98) = t;
    }
}

extern f32 lbl_802002C0;
void fn_80015F44(f32 *out, void *arg1, s32 idx, f32 t) {
    f32 *times = *(f32 **)((u8 *)arg1 + 0x10);
    u16 *keys = (u16 *)(*(u8 **)((u8 *)arg1 + 0x14) + idx * 8);
    f32 t0 = times[idx];
    f32 dt = times[idx + 1] - t0;
    f32 a[4];
    f32 b[4];
    f32 k;
    if (dt <= lbl_802002C0) {
        ldp_80015F44((V4_80015F44 *)out, keys + 4);
        return;
    }
    k = (t - t0) / dt;
    ldp_80015F44((V4_80015F44 *)a, keys);
    ldp_80015F44((V4_80015F44 *)b, keys + 4);
    out[0] = a[0] + k * (b[0] - a[0]);
    out[1] = a[1] + k * (b[1] - a[1]);
    out[2] = a[2] + k * (b[2] - a[2]);
    out[3] = a[3] + k * (b[3] - a[3]);
}

void fn_800160D0(void) {

}

void fn_800167D4(BlendObj *o, s32 idx, f32 a, f32 b, f32 c) {
    f32 *src;
    f32 *out;
    f32 t;
    if (lbl_802002A0 == b || a >= b) {
        out = o->out;
        src = lbl_8017C1B4 + idx * 4;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
        o->v[0] = src[0];
        o->v[1] = src[1];
        o->v[2] = src[2];
        o->v[3] = src[3];
        o->flags &= ~2;
        return;
    }
    t = (a - c) / (b - c);
    src = lbl_8017C1B4 + idx * 4;
    out = o->out;
    out[0] = t * (src[0] - o->v[0]) + o->v[0];
    out[1] = t * (src[1] - o->v[1]) + o->v[1];
    out[2] = t * (src[2] - o->v[2]) + o->v[2];
    out[3] = t * (src[3] - o->v[3]) + o->v[3];
}

s32 fn_800168C4(AnimObj *obj, s32 idx, f32 val) {
    AnimTbl *t = obj->inner->tbl;
    f32 *vals = t->vals;
    f32 *p;
    if (t->a < 0) {
        p = vals;
        val = lbl_802002C4 + val;
        for (idx = 0; idx < t->count; idx++) {
            if (*p > val) {
                return idx - 1;
            }
            p++;
        }
    }
    return idx - 1;
}

f32 fn_80016924(AnimObj *obj, s32 idx) {
    AnimTbl *t = obj->inner->tbl;
    f32 *vals = t->vals;
    if (t->a < 0 && idx < t->count) {
        return vals[idx];
    }
    return lbl_802002A0;
}

extern void fn_80016B90(u32 *p);
extern f32 lbl_802002C8;
extern f32 lbl_802002CC;
extern char lbl_8017C3A4[];
extern char lbl_8017C3CC[];
extern char lbl_801FD928;
extern char lbl_801FD92C;
void fn_8001695C(void *arg0) {
    Rnd1695C *p = arg0;
    Rnd1695C_Arr *r;
    f32 *v;
    s32 i;
    if (p->f1C != NULL) {
        fn_80016B90((u32 *)p);
        fn_80008924(lbl_8017C3A4, p->f0, p->f20, p->fC, p->f10);
        fn_80008924(lbl_8017C3CC, CLP_8001695C(p->fC), CLP_8001695C(p->f1C->f8), CLP_8001695C(p->f1C->fC));
        r = p->f1C->arr;
        if (r->b4 < 0) {
            v = r->v10;
            for (i = 0; i < r->b6; i++) {
                fn_80008924(&lbl_801FD928, CLP_8001695C(*v));
                v++;
            }
            fn_80008924(&lbl_801FD92C);
        }
    }
}

void fn_80016B90(u32 *p) {
    u32 flags;
    u32 i;
    fn_80008924((char *)&lbl_801FD9D4);
    flags = *p;
    for (i = 0; i < 32; i++) {
        if (flags & 1) {
            fn_80008924((char *)&lbl_801FD9DC, lbl_8017C3EC[i]);
        }
        flags >>= 1;
    }
    fn_80008924((char *)&lbl_801FD92C);
}

s32 fn_80016C24(u8 *arg0) {
    u8 **pp;
    s32 i, j;
    if (*(u16 *)(arg0 + 2) != 0) {
        return 1;
    }
    *(u16 *)(arg0 + 2) = 1;
    *(u8 **)(arg0 + 8) += (u32)arg0;
    pp = *(u8 ***)(arg0 + 8);
    for (i = 0; i < *(s16 *)(arg0 + 6); pp++, i++) {
        if (*(u32 *)pp != 0) {
            u8 *q, *e;
            *(u32 *)pp += (u32)arg0;
            q = *pp;
            *(u32 *)(q + 4) += (u32)q;
            e = *(u8 **)(q + 4);
            for (j = 0; j < *(s16 *)(q + 2); j++, e += 0x20) {
                *(u32 *)(e + 0x10) += (u32)q;
                *(u32 *)(e + 0x14) += (u32)q;
            }
        }
    }
    return 0;
}

void fn_80016CD0(Node24 *p, int n) {
    int i;
    for (i = 0; i < n; i++, p++) {
        p->a = 1;
        p->b = p;
        p->c = p;
        p->d = 0;
        p->e = 0;
        p->f = 0;
    }
}

G16 *fn_80016DE4(s32 arg0, O16 *arg1) {
    extern char lbl_801A8760[];
    extern f32 lbl_802002D0;
    extern void *fn_80007870(void *, s32);
    G16 *p;
    f32 *f;
    s32 off, i;
    f32 z;
    s32 zero;
    p = fn_80007870(lbl_801A8760, (arg0 << 6) + 0x40);
    if (p == NULL) return NULL;
    zero = 0;
    p->unk20 = zero;
    p->unk28 = zero;
    ((G16 *)arg1->head)->owner = p;
    p->self = p;
    p->owner = (G16 *)arg1;
    p->next = arg1->head;
    arg1->head = p;
    arg1->cnt++;
    p->unkC = zero;
    z = lbl_802002D0;
    p->f10 = z;
    p->f14 = z;
    p->f18 = z;
    p->f1C = z;
    p->unk2C = zero;
    p->unk30 = zero;
    p->count = arg0;
    p->ents = (u8 *)p + 0x40;
    off = zero;
    for (i = 0; i < p->count; i++) {
        *(s32 *)(p->ents + off) = 3;
        *(s32 *)(p->ents + off + 4) = zero;
        *(s32 *)(p->ents + off + 8) = zero;
        *(s32 *)(p->ents + off + 0xC) = zero;
        f = (f32 *)(p->ents + off + 0x10);
        f[0] = z;
        f[1] = z;
        f[2] = z;
        f[3] = z;
        off += 0x40;
    }
    return p;
}

G16 *fn_80016F08(s32 arg0, L16 *arg1) {
    extern char lbl_801A8760[];
    extern f32 lbl_802002D0;
    extern void *fn_80007870(void *, s32, s32);
    G16 *p;
    G16 *h;
    f32 *f;
    s32 off, i;
    f32 z;
    s32 zero;
    p = fn_80007870(lbl_801A8760, (arg0 << 6) + 0x40, arg0 << 6);
    if (p == NULL) return NULL;
    zero = 0;
    p->unk20 = zero;
    off = zero;
    p->unk28 = zero;
    i = 0;
    h = arg1->head;
    h->next->owner = p;
    p->self = p;
    p->owner = h;
    p->next = h->next;
    h->next = p;
    arg1->cnt++;
    p->unkC = zero;
    z = lbl_802002D0;
    p->f10 = z;
    p->f14 = z;
    p->f18 = z;
    p->f1C = z;
    p->unk2C = zero;
    p->unk30 = zero;
    p->count = arg0;
    p->ents = (u8 *)p + 0x40;
    for (; i < p->count; i++) {
        *(s32 *)(p->ents + off) = 3;
        *(s32 *)(p->ents + off + 4) = zero;
        *(s32 *)(p->ents + off + 8) = zero;
        *(s32 *)(p->ents + off + 0xC) = zero;
        f = (f32 *)(p->ents + off + 0x10);
        f[0] = z;
        f[1] = z;
        f[2] = z;
        f[3] = z;
        off += 0x40;
    }
    return p;
}

#pragma dont_inline on
void fn_80017030(u8 *arg0, u8 *arg1) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, void *);
    u8 *p = *(u8 **)(arg0 + 4);
    if (p != NULL) {
        u8 *n = *(u8 **)(arg0 + 8);
        *(u8 **)(p + 8) = n;
        *(u8 **)(n + 4) = p;
        *(u8 **)(arg0 + 4) = NULL;
        *(s32 *)(arg1 + 0x14) -= 1;
    }
    fn_800077F8(lbl_801A8760, arg0);
}
#pragma dont_inline reset

void fn_8001708C(s32 a0, s32 arg1) {
    u8 *arg0 = (u8 *)a0;
    s32 off, i;
    switch (arg1) {
    case 0:
        for (i = 0, off = 0; i < *(s32 *)(arg0 + 0x34); i++, off += 0x40) {
            u8 *p = *(u8 **)(arg0 + 0x3C);
            *(u32 *)(p + off) |= 1;
        }
        break;
    case 1:
        for (off = 0, i = 0; i < *(s32 *)(arg0 + 0x34); i++, off += 0x40) {
            u32 *p = (u32 *)(*(u8 **)(arg0 + 0x3C) + off);
            if (*p & 0x3C) {
                *p &= ~1;
            }
        }
        break;
    case 2:
        for (off = 0, i = 0; i < *(s32 *)(arg0 + 0x34); i++, off += 0x40) {
            u8 *p = *(u8 **)(arg0 + 0x3C);
            *(u32 *)(p + off) = 3;
        }
        break;
    }
}

void fn_80017154(F7Set *a, F7Src *b) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        F7Ent *e = &a->ents[i];
        void *r;
        e->flags &= ~2;
        if (e->flags & 0x3C) {
            F7Ent *f = &a->ents[i];
            s32 idx = f->id;
            r = NULL;
            if (idx < 0) {
                r = lbl_801A8D78;
            } else {
                char *t = b->recs[idx].p;
                if (t != NULL) r = t + 0x44;
            }
            f->ptr = r;
            a->ents[i].unkC = 0;
            if (r == NULL) e->flags |= 2;
        } else {
            e->flags |= 2;
        }
    }
}

void fn_80017210(F7Set *a, s32 mode, s32 mask) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        F7Ent *e = &a->ents[i];
        if (e->flags & mask) {
            switch (mode) {
            case 0: e->flags |= 1; break;
            case 1: e->flags &= ~1; break;
            case 2: e->flags |= 2; break;
            case 3: e->flags &= ~2; break;
            }
        }
    }
}

void fn_8001729C(F7NodeA *a, F7ListA *b) {
    extern f32 lbl_802002D0;
    f32 z;
    a->unk20 = 0;
    a->unk28 = 0;
    b->tail->prev = a;
    a->unk0 = (s32)a;
    a->prev = (F7NodeA *)b;
    a->next = b->tail;
    b->tail = a;
    b->count = b->count + 1;
    a->unkC = 0;
    z = lbl_802002D0;
    a->f10 = z;
    a->f14 = z;
    a->f18 = z;
    a->f1C = z;
    a->unk2C = 0;
    a->unk30 = 0;
}

extern f32 lbl_802002D0;
void fn_800172F4(F7NodeA *a, F7ListA *b) {
    F7NodeA *m;
    F7NodeA *n;
    n = a->prev;
    if (n != NULL) {
        m = a->next;
        m->prev = n;
        n->next = m;
        a->prev = NULL;
        b->count--;
    }
}

void fn_8001762C(s32 arg0, s32 arg1, s32 arg2, LstHead *arg3) {
    LstNode *p;
    LstEnt *e;
    for (p = arg3->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        if (!(e->flags & arg1) && (e->flags & arg0)) {
            s32 n = *(s32 *)((char *)e + 0x34);
            if (n != 0 && !(n & 0x80000000)) {
                fn_80017324(e, arg2);
            }
        }
    }
}

f32 fn_800176BC(LstHead *arg0, void *arg1) {
    f32 best = lbl_802002D4;
    struct { u8 pad[0x860]; void *grp; void *slot; } *g = (void *)lbl_801A8D78;
    s32 i;
    char *a = *(char **)((char *)arg0 + 0xC);
    char *b;
    void **out = &g->slot;
    *out = NULL;
    for (; a != NULL; a = *(char **)(a + 0xC)) {
        b = *(char **)(a + 0x3C);
        for (i = 0; i < *(s32 *)(a + 0x34); i++, b += 0x40) {
            if (!(*(u32 *)b & 3)) {
                f32 v = *(f32 *)(b + 0x1C);
                if (best < v) {
                    *out = b;
                    best = v;
                    g->grp = a;
                }
            }
        }
    }
    return best;
}

extern f32 lbl_802002D8;
f32 fn_80017730(LstHead *arg0) {
    extern f32 fn_80103BF4(void *);
    f32 d[3];
    struct { u8 pad[0x860]; void *grp; void *slot; } *g = (void *)lbl_801A8D78;
    f32 *p = (f32 *)(lbl_801A8D78 + 0xF60);
    f32 v = lbl_802002D0;
    f32 zero = v;
    f32 z2 = v;
    f32 one = lbl_802002D8;
    f32 len;
    char *a = *(char **)((char *)arg0 + 0xC);
    char *b;
    s32 i;
    p[0] = v;
    p[1] = v;
    p[2] = v;
    p[3] = v;
    g->slot = 0;
    for (; a != NULL; a = *(char **)(a + 0xC)) {
        b = *(char **)(a + 0x3C);
        for (i = 0; i < *(s32 *)(a + 0x34); i++, b += 0x40) {
            if (!(*(u32 *)b & 3)) {
                s32 k;
                v = *(f32 *)(b + 0x1C);
                if (v > z2) {
                    len = fn_80103BF4(b + 0x10);
                    if (zero != len) {
                        f32 r = one / len;
                        for (k = 0; k < 3; k++) d[k] = ((f32 *)(b + 0x10))[k] * r;
                    }
                    for (k = 0; k < 3; k++) d[k] *= v;
                    for (k = 0; k < 3; k++) p[k] += d[k];
                    g->slot = b;
                    g->grp = a;
                }
            }
        }
    }
    return v;
}

extern void fn_8001A26C();
extern void fn_8001A3A4();
f32 fn_8001789C(s32 arg0, Node17 *arg1) {
    V4_17 *dst = (V4_17 *)(lbl_801A8D78 + 0xF60);
    V4_17 *src = (V4_17 *)&arg0;
    f32 zero = lbl_802002D0;
    f32 ret;
    s32 i;
    Node17 *n;
    Sub17 *s;
    for (n = arg1->next; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0) {
                ret = s->f1C;
                if (zero != ret) {
                    if (s->flags & 0x10) fn_8001A26C(s, arg0, dst);
                    else if (s->flags & 0x20) fn_8001A3A4(s, arg0, dst);
                    else { dst->a = src->a; dst->b = src->b; dst->c = src->c; dst->d = src->d; }
                }
            }
        }
    }
    return ret;
}

f32 fn_800179A8(s32 arg0, Node17 *arg1) {
    Sub17 *s;
    Node17 *n;
    s32 i;
    f32 best = 1e30f;
    f32 d;
    f32 v[3];
    f32 zero = 0.0f;
    *(u32 *)(lbl_801A8D78 + 0x864) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    for (n = arg1->next; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && zero != s->f1C) {
                if (s->flags & 0xF0) {
                    d = fn_80103CB4((f32 *)&arg0, (f32 *)((u8 *)s + 0x10));
                } else {
                    f32 *q = *(f32 **)((u8 *)s + 4);
                    v[0] = q[3];
                    v[1] = q[7];
                    v[2] = q[11];
                    d = fn_80103CB4((f32 *)&arg0, v);
                }
                if (!(d > 1e30) && best > d) {
                    *(Sub17 **)(lbl_801A8D78 + 0x864) = s;
                    best = d;
                    *(Node17 **)(lbl_801A8D78 + 0x860) = n;
                    *(s32 *)(lbl_801A8D78 + 0x60) = i;
                }
            }
        }
    }
    if (best == 1e30) return 1.0f;
    return best;
}

extern f32 lbl_802002DC;
extern f32 lbl_802002F0;
f32 fn_80017AD4(char *arg0, Node17 *arg1, f32 lim) {
    Sub17 *s;
    Node17 *n;
    s32 i;
    s32 ok;
    f32 best = lbl_802002DC;
    f32 zero = lbl_802002D0;
    f32 d;
    f32 *p;
    *(u32 *)(lbl_801A8D78 + 0x864) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    for (n = arg1->next; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && zero != s->f1C) {
                ok = 0;
                p = (f32 *)s;
                if ((s->flags & 0x10) && (s->flags & 0x8000000)) {
                    V3_17 v;
                    pos17o(&v, *(f32 **)((u8 *)s + 4));
                    ok = 1;
                    p[4] = v.x + p[12];
                    p[5] = v.y + p[13];
                    p[6] = v.z + p[14];
                } else if ((s->flags & 0x20) && (s->flags & 0x4000000)) {
                    V3_17 v;
                    pos17o(&v, *(f32 **)((u8 *)s + 4));
                    ok = 1;
                    p[4] = v.x + p[8];
                    p[5] = v.y + p[9];
                    p[6] = v.z + p[10];
                }
                if (ok && p[5] < lim) {
                    d = *(f32 *)(arg0 + 4) - p[5];
                    if (d > lbl_802002F0 && best > d) {
                        *(Sub17 **)(lbl_801A8D78 + 0x864) = s;
                        best = d;
                        *(Node17 **)(lbl_801A8D78 + 0x860) = n;
                        *(s32 *)(lbl_801A8D78 + 0x60) = i;
                    }
                }
            }
        }
    }
    if (best == 1e30) return lbl_802002D4;
    return best;
}

void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4) {
    char *rec;
    LstEnt *e;
    LstNode *p;
    s32 f;
    arg4->cnt = 0;
    arg4->res = NULL;
    if (arg0 == NULL) {
        return NULL;
    }
    f = *(s32 *)(arg0 + 0x34);
    if (f == 0 || (f & 0x80000000)) {
        return NULL;
    }
    rec = *(char **)(arg0 + 0x3C) + (arg1 << 6);
    if (*(u32 *)rec & 3) {
        return NULL;
    }
    for (p = arg4->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        f = e->flags;
        if ((f & arg3) == 0 && (f & arg2) != 0) {
            if ((char *)e != arg0 || (*(u32 *)((char *)e + 0x2C) & 0x40000000)) {
                e->chain = NULL;
                if (fn_80017E34(e, (s32)arg0, (s32 *)rec)) {
                    e->chain = arg4->res;
                    arg4->res = e;
                    arg4->cnt++;
                }
            }
        }
    }
    return arg4->res;
}

void *fn_80017D7C(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3) {
    LstEnt *e;
    LstNode *p;
    s32 f;
    arg3->cnt = 0;
    arg3->res = NULL;
    if (*arg0 & 3) {
        return NULL;
    }
    for (p = arg3->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        f = e->flags;
        if ((f & arg2) == 0 && (f & arg1) != 0) {
            e->chain = NULL;
            if (fn_80017E34(e, 0, arg0)) {
                e->chain = arg3->res;
                arg3->res = e;
                arg3->cnt++;
            }
        }
    }
    return arg3->res;
}

s32 fn_80018120(u8 *a, u8 *b, f32 *out) {
    extern f32 lbl_802002F8;
    extern void fn_80103888(void *, f32 *, f32 *);
    extern f32 fn_80103BF4(void *);
    extern void fn_800B0C64(f32 *, void *, f32 *, f32);
    f32 va[4];
    f32 vb[4];
    f32 ra, rb;
    f32 t[3], u[3];
    f32 pad[2];
    if (*(u32 *)a & 0x800) {
        u8 *p = *(u8 **)(a + 4);
        va[0] = *(f32 *)(p + 0xC);
        va[1] = *(f32 *)(p + 0x1C);
        va[2] = *(f32 *)(p + 0x2C);
    } else {
        va[0] = *(f32 *)(a + 0x20);
        va[1] = *(f32 *)(a + 0x24);
        va[2] = *(f32 *)(a + 0x28);
        fn_80103888(*(void **)(a + 4), va, va);
    }
    if (*(u32 *)b & 0x800) {
        u8 *p = *(u8 **)(b + 4);
        vb[0] = *(f32 *)(p + 0xC);
        vb[1] = *(f32 *)(p + 0x1C);
        vb[2] = *(f32 *)(p + 0x2C);
    } else {
        vb[0] = *(f32 *)(b + 0x20);
        vb[1] = *(f32 *)(b + 0x24);
        vb[2] = *(f32 *)(b + 0x28);
        fn_80103888(*(void **)(b + 4), vb, vb);
    }
    if (!(*(u32 *)a & 0x10000)) {
        ra = *(f32 *)(a + 0x2C);
    } else {
        f32 x = *(f32 *)(a + 0x2C);
        t[0] = x;
        t[1] = lbl_802002F8;
        t[2] = lbl_802002F8;
        fn_800B0C64(t, *(void **)(a + 4), t, x);
        ra = fn_80103BF4(t);
    }
    if (!(*(u32 *)b & 0x10000)) {
        ra = ra + *(f32 *)(b + 0x2C);
    } else {
        f32 x = *(f32 *)(b + 0x2C);
        u[0] = x;
        u[1] = lbl_802002F8;
        u[2] = lbl_802002F8;
        fn_800B0C64(u, *(void **)(b + 4), u, x);
        ra = ra + fn_80103BF4(u);
    }
    out[0] = va[0] - vb[0];
    out[1] = va[1] - vb[1];
    out[2] = va[2] - vb[2];
    rb = fn_80103BF4(out);
    if (rb > ra) return 0;
    out[3] = ra - rb;
    return 1;
}

void fn_8001A26C(void *arg0, f32 *arg1, f32 *arg2) {
    extern void fn_80103888(void *, f32 *, f32 *);
    f32 x, y, z;
    switch (*(s32 *)arg0) {
    case 0x800000:
        z = arg1[2]; y = arg1[1]; x = *(f32 *)((u8 *)arg0 + 0x20);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x2000000:
        z = arg1[2]; y = arg1[1]; x = *(f32 *)((u8 *)arg0 + 0x30);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x4000000:
        z = arg1[2]; y = *(f32 *)((u8 *)arg0 + 0x24); x = arg1[0];
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x8000000:
        z = arg1[2]; y = *(f32 *)((u8 *)arg0 + 0x34); x = arg1[0];
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x400000:
        z = *(f32 *)((u8 *)arg0 + 0x28); y = arg1[1]; x = arg1[0];
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x1000000:
        z = *(f32 *)((u8 *)arg0 + 0x38); y = arg1[1]; x = arg1[0];
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    }
    if (*(void **)((u8 *)arg0 + 4) != 0) {
        fn_80103888(*(void **)((u8 *)arg0 + 4), arg2, arg2);
    }
}

void fn_8001A3A4(void) {
    M2C_UNK fn_8001A26C();
    fn_8001A26C();
}

void fn_8001B2A8();
#pragma dont_inline on
s32 fn_8001A3C4(s32 arg0, s32 arg1) {
    u8 *r = (u8 *)fn_8000F478(arg0, arg1 | 8);
    if (r == NULL) {
        return 0;
    }
    return *(s32 *)(r + 0x38);
}

void fn_8001A3FC(RelocTable *tbl) {
    u32 i, j;
    RelocEntry *e;
    for (i = 1; i <= tbl->count; i++) {
        tbl->entries[i - 1] = (RelocEntry *)((u32)tbl->entries[i - 1] + (u32)tbl);
    }
    for (i = 0; i < tbl->count; i++) {
        for (j = 0; j < tbl->entries[i]->count; j++) {
            tbl->entries[i]->data[j] += (u32)tbl;
        }
        e = tbl->entries[i];
        if (e->type == 8 || e->type - 9 <= 1) {
            if (e->flags & 1) {
                e->data[e->count] += (u32)tbl;
            } else if (e->extra != 0) {
                for (j = e->count; j < tbl->entries[i]->count + tbl->entries[i]->extra; j++) {
                    tbl->entries[i]->data[j] += (u32)tbl;
                }
            } else {
                for (j = e->count; j < tbl->entries[i]->count * 2; j++) {
                    tbl->entries[i]->data[j] += (u32)tbl;
                }
            }
        }
    }
}

#pragma dont_inline reset

s32 fn_8001A544(u32 fmt, s32 w, s32 h) {
    switch (fmt) {
    case 0:
    case 8:
    case 14:
        return (((w + 7) & ~7) / 2) * ((h + 7) & ~7);
    case 1:
    case 2:
    case 9:
    case 10:
        return ((w + 7) & ~7) * ((h + 3) & ~3);
    case 3:
    case 4:
    case 5:
        return (((w + 3) & ~3) * ((h + 3) & ~3)) << 1;
    case 6:
        return (((w + 3) & ~3) * ((h + 3) & ~3)) << 2;
    default:
        return 0;
    }
}

void fn_8001AD14(u8 *arg0) {
    s32 i;
    if (arg0 != NULL) {
        for (i = 0; i < 2; i++) {
            if (*(u32 *)(arg0 + 0x110 + i * 4) != 0) {
                fn_80157D6C(*(u32 *)(arg0 + 0x110 + i * 4));
            }
        }
    }
}

void fn_8001AD70(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 != NULL) {
        s32 *p;
        s32 v = fn_8001AF94(arg1, arg3);
        p = (s32 *)arg0 + arg2;
        p[0x44] = v;
        fn_8015857C(*(s32 *)((u8 *)p + 0x110), *(s32 *)(arg0 + 0x30));
        fn_801584C4(*(s32 *)((u8 *)p + 0x110), 1);
    }
}

#pragma dont_inline on
void fn_8001ADD8(u8 *arg0, s32 arg1) {
    s32 i;
    if (arg0 != NULL) {
        if (*(u32 *)arg0 & 0x800) {
            fn_80012FBC(arg0, *(s32 *)(arg0 + 0x10C), 1);
            fn_800130F8(arg0, *(s32 *)(arg0 + 0x10C), 0);
        }
        for (i = 0; i < 2; i++) {
            if (*(u32 *)(arg0 + 0x110 + i * 4) != 0) {
                fn_8001B2A8(*(u32 *)(arg0 + 0x110 + i * 4), *(s32 *)(*(u8 **)(arg0 + 0x38) + 0x2C4), *(s32 *)(arg0 + 0x118 + i * 4), arg1);
            }
        }
    }
}
ZSub *fn_8001AE84(s32 arg0) {
    extern ZNode **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    s32 cnt = -1;
    ZSub *s;
    ZNode *n;
    ZSub *next;
    for (i = 0; i <= lbl_801FFFC8; i++) {
        for (n = lbl_801FFFEC[i & 0xFF]; n != 0; n = n->next) {
            if (n->id == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->sub; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        cnt++;
                        if (cnt == arg0) {
                            return s;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#pragma dont_inline reset
void fn_8001AF28(u8 *arg0, s32 arg1) {
    s32 i;
    if (arg0 != NULL) {
        for (i = 0; i < 2; i++) {
            if (*(u32 *)(arg0 + 0x110 + i * 4) != 0) {
                fn_801584C4(*(u32 *)(arg0 + 0x110 + i * 4), arg1);
            }
        }
    }
}

int fn_8001AF94(arg0)
u8 *arg0;
{
    extern char lbl_8017C760[], lbl_8017C76C[], lbl_801FD9F0, lbl_801FD9F8;
    extern f32 lbl_80200330, lbl_80200334;
    extern void *fn_80157C6C();
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80145064(void *, s32);
    extern void fn_80157EEC(void *, s32, s32);
    extern void fn_80144EEC(void *, f32);
    extern void fn_80144F14(void *, f32);
    u8 *p = fn_80157C6C();
    if (p == NULL) {
        fn_801615F4(lbl_8017C760, 0x73, &lbl_801FD9F0);
    }
    *(u8 **)(p + 0x24) = arg0;
    switch (*(u16 *)(arg0 + 8) & 3) {
    case 1:
        fn_80145064(*(void **)(p + 4), 3);
        break;
    case 2:
    case 3:
        fn_80145064(*(void **)(p + 4), 2);
        break;
    default:
        fn_801615F4(lbl_8017C76C, 0x12D, &lbl_801FD9F8);
        break;
    }
    fn_80157EEC(p, 0x200, 0x200);
    fn_80144EEC(*(void **)(p + 4), lbl_80200330);
    fn_80144F14(*(void **)(p + 4), lbl_80200334);
    return (int)p;
}

void fn_8001B068(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    extern void fn_800F01E8(f32, f32);
    extern f32 fn_8014398C(s32);
    extern void fn_80144C2C(s32);
    extern void fn_80144C4C(s32, f32);
    extern f32 fn_80144ED4(s32);
    extern s32 fn_8014504C(s32);
    extern void fn_80145090(s32, f32, f32, f32, f32);
    extern void fn_801450B4(s32, f32, f32, f32, f32);
    extern void fn_801615F4(void *, s32, void *);
    extern char lbl_8017C760[];
    extern char lbl_801FD9F0, lbl_801FD9F8;
    extern f32 lbl_80200338;
    extern f32 lbl_8020033C;
    char *file = lbl_8017C760;
    f32 var_f2;
    f32 var_f30;
    f32 var_f31;
    s32 obj;

    if (arg0 == NULL) {
        fn_801615F4(file + 0xC, 0x13D, &lbl_801FD9F0);
    }
    obj = ((s32 *)arg0)[1];
    var_f31 = fn_8014398C(obj);
    if (!(var_f31 > lbl_80200338)) {
        var_f31 = lbl_8020033C;
    }
    if (!(var_f31 > lbl_80200338)) {
        fn_801615F4(file + 0xC, 0x14E, file + 0x18);
    }
    switch (fn_8014504C(obj)) {
    case 1:
        if (fabs_bits(farg0) > fabs_bits(farg1)) {
            var_f2 = fabs_bits(farg0);
        } else {
            var_f2 = fabs_bits(farg1);
        }
        if (fabs_bits(farg2) > fabs_bits(farg3)) {
            var_f30 = fabs_bits(farg2);
        } else {
            var_f30 = fabs_bits(farg3);
        }
        fn_80144C4C(obj, var_f30 / var_f2);
        fn_800F01E8(var_f30, var_f31);
        fn_80144C2C(obj);
        return;
    case 3:
        fn_801450B4(obj, farg0, farg1, farg2, farg3);
        return;
    case 2:
        var_f30 = fn_80144ED4(obj) / var_f31;
        if (!(var_f30 > lbl_80200338)) {
            fn_801615F4(file + 0xC, 0x16B, file + 0x28);
        }
        fn_80145090(obj, var_f30 * farg0, var_f30 * farg1, var_f30 * farg2, var_f30 * farg3);
        return;
    default:
        fn_801615F4(file + 0xC, 0x173, &lbl_801FD9F8);
        return;
    }
}

void fn_8001B2A8(arg0, arg1, arg2)
F2A8 *arg0;
u32 arg1;
s32 arg2;
{
    extern void fn_801534EC(s32, void *);
    extern void fn_8014373C(void *, void *);
    extern void fn_801437A8(void *, void *);
    extern void fn_80158390(void *, void *, f32);
    extern void fn_80143D30(void *, void *);
    extern void fn_801587CC(void *, void *, void *, void *, s32);
    extern void fn_8001B068(void *, f32, f32, f32, f32);
    extern void fn_8014F608(s32);
    extern void fn_80157E7C(void *);
    extern void fn_8015818C(void *);
    extern void fn_80158308(void *);
    extern void fn_8014F6A8(void);
    extern void fn_801615F4(void *, s32, void *);
    extern char lbl_8017C760[];
    extern char lbl_801FD9F0;
    extern f32 lbl_80200340, lbl_80200344, lbl_80200348, lbl_8020034C, lbl_80200350;
    extern f32 lbl_80200354, lbl_80200358, lbl_8020035C;
    F2V sp8C;
    char sp38[0x54];
    F2V sp2C;
    F2V sp20;
    F2V sp14;
    char *file = lbl_8017C760;
    F2AC *p;
    s32 v;
    f32 t;
    if (arg0 == NULL) {
        fn_801615F4(file, 0x7F, &lbl_801FD9F0);
    }
    p = *(F2AC **)((char *)arg0 + 0x24);
    if (!(p->unk8 & 0x20)) {
        if (arg1 == 0) {
            arg1 = arg0->unk0[1];
        }
        fn_801534EC(arg1 + 0x44, &sp8C);
        fn_8014373C(arg0->unk4, &sp8C);
        fn_801437A8(arg0->unk4, &sp2C);
        fn_80158390(arg0, p, lbl_80200340);
        fn_80143D30(arg0->unk4, &sp20);
        fn_801587CC(sp38, &sp2C, &sp8C, &sp20, (u32)(p->unk8 & 3) == 1 ? 0 : 1);
        fn_8001B068(arg0, lbl_80200344, lbl_80200348, lbl_8020034C, lbl_80200350);
        if (arg2 < 0) {
            t = lbl_80200354 * (f32)p->unk12 + (lbl_80200358 * (f32)p->unk10 + lbl_8020035C * (f32)p->unk11);
            v = (s32)t;
            if ((s32)t > 0xFF) {
                v = 0xFF;
            }
            if (arg0 == NULL) {
                fn_801615F4(file, 0x63, &lbl_801FD9F0);
            }
            arg0->unk20 = 0xFF - v;
        } else {
            if (arg0 == NULL) {
                fn_801615F4(file, 0x63, &lbl_801FD9F0);
            }
            arg0->unk20 = arg2;
        }
        fn_8014F608(3);
        fn_80157E7C(arg0);
        fn_8015818C(arg0);
        fn_80158308(arg0);
        fn_8014F6A8();
    }
}

#pragma dont_inline reset

void fn_8001B484(LOwner *arg0) {
    LNode *n;
    int ok;
    if (arg0->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        for (n = arg0->list; n != 0; n = n->next) {
            if (n->obj != 0) {
                n->obj->flags |= 0x04000000;
            }
        }
    }
}

void fn_8001B4D4(LOwner *arg0) {
    LNode *n;
    int ok;
    if (arg0->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        for (n = arg0->list; n != 0; n = n->next) {
            if (n->obj != 0) {
                n->obj->flags &= ~0x04000000;
            }
        }
    }
}

void fn_8001B524(char *arg0) {
    if (arg0 != 0) {
        fn_80149E88(*(void **)(arg0 + 0x30), fn_8001B484, 0);
    }
}

void fn_8001B55C(char *arg0) {
    if (arg0 != 0) {
        fn_80149E88(*(void **)(arg0 + 0x30), fn_8001B4D4, 0);
    }
}

void fn_8001B594(char *arg0, int arg1) {
    if (arg0 != 0) {
        char *p = *(char **)(arg0 + 0x38) + arg1 * 0xB4;
        fn_80149E88(*(void **)(p + 0xA8), fn_8001B484, 0);
    }
}

void fn_8001B5D8(char *arg0, int arg1) {
    if (arg0 != 0) {
        char *p = *(char **)(arg0 + 0x38) + arg1 * 0xB4;
        fn_80149E88(*(void **)(p + 0xA8), fn_8001B4D4, 0);
    }
}

void fn_8001B61C(void *arg0, s32 arg1) {
    struct E { char pad[0xB0]; char *list; };
    struct E *ents;
    char *n;
    if (arg0 != 0) {
        ents = *(struct E **)((char *)arg0 + 0x38);
        for (n = ents[arg1].list; n != 0; n = *(char **)(n + 4)) {
            char *o = *(char **)(n + 8);
            if (o != 0) {
                *(unsigned *)(o + 4) |= 0x04000000;
            }
        }
    }
}

void fn_8001B660(void *arg0, int arg1) {
    struct E { char pad[0xB0]; char *list; };
    struct E *ents;
    char *n;
    if (arg0 != 0) {
        ents = *(struct E **)((char *)arg0 + 0x38);
        for (n = ents[arg1].list; n != 0; n = *(char **)(n + 4)) {
            char *o = *(char **)(n + 8);
            if (o != 0) {
                *(unsigned *)(o + 4) &= ~0x04000000;
            }
        }
    }
}

void fn_8001B954(void *, s32);
void fn_8001B6A4(void *arg0) {
    f32 fn_80047458(M2C_UNK);
    char *p = arg0;
    *(int *)(p + 0x120) = 0;
    *(int *)(p + 0x124) = 0;
    *(int *)(p + 0x128) = 0;
    *(int *)(p + 0x12C) = 0;
    *(int *)(p + 0x130) = 0;
    *(int *)(p + 0x134) = 0;
    *(int *)(p + 0x138) = 0;
    *(int *)(p + 0x218) = 0x100;
    *(int *)(p + 0x21C) = -1;
    *(int *)(p + 0x220) = -1;
    *(int *)(p + 0x224) = -1;
    *(int *)(p + 0x22C) = -1;
    *(int *)(p + 0x230) = -1;
    *(int *)(p + 0x234) = -1;
    *(int *)(p + 0x234) = -1;
    *(int *)(p + 0x238) = 0;
    *(int *)(p + 0x268) = 0;
    *(int *)(p + 0x26C) = 0;
    *(int *)(p + 0x270) = 0;
    *(int *)(p + 0x274) = 0;
    *(int *)(p + 0x278) = 0;
    *(int *)(p + 0x27C) = 0;
    *(int *)(p + 0x280) = 0;
    *(int *)(p + 0x284) = 0;
    *(int *)(p + 0x28C) = 0;
    *(int *)(p + 0x290) = 0;
    *(int *)(p + 0x294) = 0;
    *(int *)(p + 0x298) = 0;
    *(int *)(p + 0x29C) = 0;
    *(int *)(p + 0x2A0) = 0;
    *(int *)(p + 0x2A4) = 0x1E00;
    *(int *)(p + 0x2A8) = 0;
    *(int *)(p + 0x2AC) = 0;
    *(int *)(p + 0x2B0) = 0;
    *(int *)(p + 0x2B4) = 0;
    *(int *)(p + 0x2B8) = 0;
    *(f32 *)(p + 0x154) = fn_80047458(0);
    *(int *)(p + 0x81C) = 0x208;
    *(int *)(p + 0x820) = 0x100;
    *(int *)(p + 0x824) = 0x100;
    *(int *)(p + 0x828) = 0x100;
    fn_8001B954(p, 0);
}

void fn_8001B7A0(void *arg0, int arg1, int arg2) {
    void fn_8000A244(s32, s32, s32);
    s32 fn_8003FF88(s32);
    s32 r = fn_8003FF88(-1);
    switch (r) {
    case 6:
        break;
    default:
        if (r >= 6) break;
        if (r >= 3) return;
        break;
    }
    if (*(int *)((char *)arg0 + 0x10) == 0) {
        fn_8000A244(*(int *)((char *)arg0 + 4), arg1, arg2);
    }
}

void fn_800225B0(s16 *p);
void fn_8001B820(void *arg0, int unused) {
    u8 *a = arg0;
    if (*(s16 *)(a + 0x506) != 0) {
        (*(s16 *)(a + 0x506))--;
        if (*(s16 *)(a + 0x506) == 0) {
            *(s16 *)(a + 0x504) = -1;
        }
    }
    if (*(s16 *)(a + 0x7EE) != 0) {
        (*(s16 *)(a + 0x7EE))--;
        if (*(s16 *)(a + 0x7EE) == 0) {
            *(s16 *)(a + 0x7EC) = -1;
        }
    }
    if (*(s16 *)(a + 0x7DE) != 0 && !(*(u32 *)(a + 0x7D8) & 0x8000)) {
        (*(s16 *)(a + 0x7DE))--;
        if (*(s16 *)(a + 0x7DE) == 0) {
            *(s16 *)(a + 0x7DC) = -1;
            *(s16 *)(a + 0x7E4) = -1;
        }
    }
    if (!(*(u32 *)(a + 0x120) & 0x80000000) && *(s16 *)(a + 0x7D2) != *(s16 *)(a + 0x7D4)) {
        *(s16 *)(a + 0x7D4) = 0;
        *(s16 *)(a + 0x7D2) = 0;
        *(s16 *)(a + 0x7D6) = -1;
    }
    if ((*(u16 *)(a + 0x370) & 0x200) && !(*(u16 *)(a + 0x36E) & 0x7F)) {
        *(u32 *)(a + 0x128) |= 0x40000;
        fn_800225B0((s16 *)(a + 0x508));
        *(u32 *)(a + 0x134) &= 0xFDFFFFFF;
    } else if (!(*(u32 *)(a + 0x120) & 0x80000000)) {
        *(u32 *)(a + 0x128) &= 0xFFFBFFFF;
    }
}

void fn_8001B954(void *arg0, s32 arg1) {
    unsigned *p = arg0;
    p[0] &= 0xFFE07FFF;
    *(unsigned *)((char *)arg0 + 0x124) &= 0x7FF7FFFF;
}

extern f32 lbl_80200378;
extern f32 lbl_8020037C;
s32 fn_8001BD6C(void *arg0, s32 arg1) {
    extern f32 lbl_80200378;
    extern f32 lbl_8020037C;
    u32 old;
    u32 v;
    s32 ret;
    s32 was;
    u8 *p = arg0;
    old = *(u32 *)(p + 0x124);
    ret = 0;
    *(u32 *)(p + 0x124) = old & 0x7FFFFFFF;
    was = old & 0x80000000;
    v = *(u32 *)(p + 0x124);
    if (v & 0x80000) {
        *(u32 *)(p + 0x124) = v | 0x80000000;
    } else if ((*(u32 *)p & 0x10000) && (**(u32 **)(p + 0x38) & 0x8000)) {
        *(u32 *)(p + 0x124) = v | 0x80000000;
        if (was == 0) {
            ret = 1;
        }
    }
    if (ret != 0) {
        *(s32 *)(p + 0x1D0) = *(s32 *)(p + 0x190) + *(s32 *)(p + 0x194) + 0x8000;
        *(f32 *)(p + 0x1D4) = lbl_80200378;
        *(f32 *)(p + 0x1D8) = lbl_8020037C;
    }
    return ret;
}

void fn_8001BE00(void *arg0, s32 arg1) {
    u8 *p = arg0;
    u8 *q;
    u32 f;
    *(u32 *)(p + 0x134) &= 0xFFFFF7FF;
    *(u32 *)(p + 0x124) &= 0xEFFFA5FC;
    q = *(u8 **)(p + 0x38);
    if (q != 0) {
        if (*(u32 *)(q + 0x120) & 0x80000000) {
            *(u32 *)(p + 0x124) |= 0x1000;
        }
        f = *(u32 *)(*(u8 **)(p + 0x38) + 0x120);
        if ((f & 0x30000) && !(f & 0x40800)) {
            *(u32 *)(p + 0x124) |= 0xA00;
        }
        f = *(u32 *)(*(u8 **)(p + 0x38) + 0x120);
        if ((f & 0x08000000) && !(f & 0x40000)) {
            *(u32 *)(p + 0x124) |= 0x200;
        }
    }
}

void fn_8001BE98(void *arg0) {
    struct S { u8 pad[0x124]; u32 flags; u8 pad2[0x21C - 0x128]; s32 val; };
    s32 fn_800211F4(void *, s32);
    s32 fn_8003ABBC(void *, s32);
    void fn_8003AC58(void *);
    extern s32 lbl_801FF510;
    struct S *s = arg0;
    s32 temp_r31;
    s32 temp_r3;

    lbl_801FF510 = 0;
    temp_r31 = fn_800211F4(arg0, 0);
    if (lbl_801FF510 == 0 && fn_8003ABBC(arg0, 0) != 0) {
        fn_8003AC58(arg0);
    }
    temp_r3 = temp_r31 & 0x3FFF;
    if (temp_r31 >= 0 && s->val != temp_r3) {
        s->val = temp_r3;
        if (temp_r31 & 0x8000) {
            s->flags |= 0x40;
        } else {
            s->flags &= ~0x40;
        }
    }
}

void fn_8001C0F0();
s32 fn_8001BF44(Ent8001BF44 *o) {
    f32 z;
    if (o->f20 / 16 != 3 || !(o->f120 & 0x1000000)) {
        if (o->f0 & 0x800) {
            o->f0 &= ~0x800;
            o->f21C = o->f228;
        }
        if ((o->f0 & 0x1000) && (o->f124 & 0x10000000)) {
            o->f0 &= ~0x1000;
            o->f21C = o->f228;
        }
    }
    if (o->f21C < 0) {
        return 0;
    }
    if (o->f21C != o->f220) {
        if (o->f21C >= 0x90) {
            o->f124 &= 0xEFFFBFFC;
            o->f230 = (o->f21C - 0x90) & 0xFFF;
        }
        o->f124 &= 0xFFFC7FC7;
        o->f128 &= 0x91CFFE2E;
        o->f134 &= ~0x2010;
        if (o->f21C >= 0x2000) {
            o->f128 |= 0x100;
            o->f21C -= 0x2000;
        } else if (o->f21C >= 0x1000) {
            o->f128 |= 0x10000000;
        }
        fn_8001C0F0(o, 0);
        z = lbl_80200380;
        o->f1B4 = z;
        o->f1B8 = z;
        o->f13C = -1;
        o->f274 = -1;
        fn_80034170(o);
        o->f140 = 0;
        o->f270 = 0;
        o->f26C = 0;
        o->f268 = 0;
        o->f238 = 0;
        o->f28C = 0;
        o->f290 = -1;
        return 1;
    }
    return 0;
}

extern f32 lbl_80200380;
extern f32 lbl_80200384;
void fn_8001C0F0(void *arg0) {
    f32 z = lbl_80200380;
    *(f32 *)((char *)arg0 + 0x110) = z;
    *(f32 *)((char *)arg0 + 0x114) = z;
    *(f32 *)((char *)arg0 + 0x118) = z;
}

void fn_8001C104(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->flags & 0x10)) {
        o->a = farg0;
        o->b = farg1;
        o->c = (o->b - o->a) / ((f32)arg1 / lbl_80200384);
    }
}

void fn_8001C15C(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->flags & 0x10)) {
        o->a = farg0;
        o->b = farg1;
        o->c = (o->b - o->a) / ((f32)arg1 / lbl_80200384 + (o->b - o->a));
    }
}

void fn_8001C1B8(void *arg0, s32 arg1, s32 arg2) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&lbl_801AAFF8)->slot;
    (*p)->a = 0x14;
    (*p)->b = *(s32 *)((char *)arg0 + 4);
    (*p)->c = arg1;
    (*p)->d = arg2;
    fn_800083E8(0x100);
}

s32 fn_8001C210(Chr8001C *o) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&lbl_801AAFF8)->slot;
    (*p)->a = 0x15;
    (*p)->b = o->f4;
    fn_800083E8(0x100);
    return (*p)->a;
}

void fn_8001C268(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x28C) = (s32) (arg1 << 8);
}

void fn_8001C274(void *arg0, s32 arg1) {
    if (arg1 < 0) {
        M2C_FIELD(arg0, s32 *, 0x290) = -1;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x290) = (s32) (arg1 << 8);
}

extern f32 lbl_80200390;
void fn_8001C294(void *arg0, s32 arg1) {
    extern f32 lbl_80200380;
    extern f32 lbl_80200384;
    extern f32 lbl_80200390;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_r0;
    s32 var_r0;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    void *temp_r5;
    void *temp_r7;
    void *temp_r8;
    void *temp_r9;

    temp_r5 = M2C_FIELD(arg0, void **, 0x38);
    temp_r8 = M2C_FIELD(arg0, void **, 0x10C);
    temp_r9 = M2C_FIELD(temp_r5, void **, 0x10C);
    if ((s32) M2C_FIELD(temp_r5, s32 *, 0x290) >= 0) {
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) | 0x10);
        temp_r7 = M2C_FIELD(arg0, void **, 0x38);
        temp_r0 = M2C_FIELD(temp_r7, s32 *, 0x290);
        var_r6 = temp_r0;
        if (temp_r0 == 0) {
            temp_f3 = M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x1C), f32 *, 0xC);
            if ((lbl_80200384 * temp_f3) > lbl_80200380) {
                var_r5 = (s32) ((lbl_80200384 * temp_f3) + lbl_80200390);
            } else {
                var_r5 = (s32) ((lbl_80200384 * temp_f3) - lbl_80200390);
            }
            var_r5_2 = var_r5 - 1;
            if ((var_r5 - 1) < 0) {
                var_r5_2 = 0;
            }
            temp_f3_2 = M2C_FIELD(temp_r9, f32 *, 0xC);
            if ((lbl_80200384 * temp_f3_2) > lbl_80200380) {
                var_r6_2 = (s32) ((lbl_80200384 * temp_f3_2) + lbl_80200390);
            } else {
                var_r6_2 = (s32) ((lbl_80200384 * temp_f3_2) - lbl_80200390);
            }
            var_r0 = var_r6_2 - 1;
            if ((var_r6_2 - 1) < 0) {
                var_r0 = 0;
            }
            var_r6 = (var_r5_2 - var_r0) + 1;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(temp_r8, f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(M2C_FIELD(temp_r8, void **, 0x1C), f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((M2C_FIELD(arg0, f32 *, 0x114) - M2C_FIELD(arg0, f32 *, 0x110)) / ((f32) (M2C_FIELD(temp_r7, s32 *, 0x28C) + (arg1 + var_r6)) / lbl_80200384));
    }
}

void fn_8001C3E4(void *arg0, s32 arg1) {
    s32 temp_r5;
    s32 var_r6;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x120);
    var_r6 = 0x100;
    if ((temp_r5 & 0x80000000) && !(temp_r5 & 0x40000000) && ((s32) M2C_FIELD(arg0, s32 *, 0x21C) != 0xBE)) {
        var_r6 = M2C_FIELD(arg0, s32 *, 0x820);
    }
    if (arg1 != 0) {
        var_r6 = arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x218) = var_r6;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), void **, 0x18), s32 *, 0x2C) = var_r6;
}

void fn_8001C980(Chr8001C *o, s32 a, s32 b) {
    o->f280 = a;
    if (*o->f10C & 4) {
        o->f278 = (-b << 16) >> 16;
    } else {
        o->f278 = (b << 16) >> 16;
    }
}

void fn_8001C9B8(Chr8001C *o, s32 a, s32 b, s32 c) {
    Own8001C *p;
    o->f13C = -1;
    fn_80034170(o);
    if (a == 0) {
        o->f274 = 0;
    } else {
        o->f274 = -1;
    }
    if (b < 0) {
        fn_8002B078(o);
        o->f270 = -1;
    } else {
        o->f270 = b << 8;
        if (o->f270 == 0) {
            o->f134 |= 0x800;
            p = o->f38;
            if (!(p->f120 & 0x400000) || !(p->f120 & 0x10000000) || !(p->f134 & 0x20)) {
                o->f13C = 0;
            }
        }
    }
    if (c < 0) {
        o->f26C = -1;
    } else {
        o->f26C = c << 8;
    }
    o->f814 = o->f270;
}

void fn_8001CA9C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7F4) = -1;
    M2C_FIELD(arg0, s32 *, 0x7F8) = -1;
    M2C_FIELD(arg0, s32 *, 0x7FC) = -1;
    M2C_FIELD(arg0, s32 *, 0x800) = -1;
}

void fn_8001CEF0(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    s32 v;
    s32 t;
    if (arg2 != 0) {
        if (!(*(u32 *)(p + 0x20) & 0xF)) {
            v = *(s32 *)(*(char **)(p + 0x40) + 0x8);
        } else {
            v = *(s32 *)(*(char **)(p + 0x40) + 0x14);
        }
        if (v >= 0) {
            if ((v & 0xF00) == 0x200) {
                fn_8008F5E8(0x300, v + (*(s32 *)(p + 4) << 8), 0x7F00, 5);
                return;
            }
            fn_8008F5E8(0x300, v, 0x7F00, 5);
        }
    } else {
        t = *(s32 *)(p + 0x130);
        if ((t & 0x08000000) && (arg1 & 0x04000000)) {
            if (!(*(u32 *)(p + 0x20) & 0xF)) {
                if (!(t & 0x80)) {
                    v = *(s32 *)(*(char **)(p + 0x40) + 0);
                    fn_8008F5E8(0x300, 0x11A, 0x7F00, 0);
                } else {
                    v = *(s32 *)(*(char **)(p + 0x40) + 4);
                    fn_8008F5E8(0x300, 0x11B, 0x7F00, 0);
                }
            } else {
                if (!(t & 0x80)) {
                    fn_8008F5E8(0x300, 0x11A, 0x7F00, 0);
                } else {
                    fn_8008F5E8(0x300, 0x11B, 0x7F00, 0);
                }
                v = *(s32 *)(*(char **)(p + 0x40) + 0xC);
            }
            if (v >= 0) {
                if ((v & 0xF00) == 0x200) {
                    fn_8008F5E8(0x300, v + (*(s32 *)(p + 4) << 8), 0x7F00, 5);
                    return;
                }
                fn_8008F5E8(0x300, v, 0x7F00, 5);
            }
        }
    }
}

s32 fn_8001D07C(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!(temp_r4 & 0xF)) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x20);
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x28);
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x24);
}

s32 fn_8001D0BC(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!(temp_r4 & 0xF)) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x20);
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x28);
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x24);
}

void fn_8001D0FC(Chr8001C *o) {
    s32 v = o->f40->f18;
    if ((v & 0xF00) == 0x200) {
        fn_8008F5E8(0x308, v + (o->f4 << 8), 0x7F00, 0);
    } else {
        fn_8008F5E8(0x308, v, 0x7F00, 0);
    }
    v = o->f40->f1C;
    if ((v & 0xF00) == 0x200) {
        fn_8008F5E8(0x308, v + (o->f4 << 8), 0x7F00, 0x14);
    } else {
        fn_8008F5E8(0x308, v, 0x7F00, 0x14);
    }
}

s32 fn_8001D1AC(void *arg0, s32 arg1) {
    u32 fn_80159278();
    u8 *p = arg0;

    if (!(*(s32 *)(p + 0x20) & 0xF)) {
        switch (arg1) {
        case 0x21F:
            arg1 = **(s32 **)(p + 0x40);
            break;
        case 0x21E:
            arg1 = *(s32 *)(*(u8 **)(p + 0x40) + 4);
            break;
        case 0x21D:
            arg1 = *(s32 *)(*(u8 **)(p + 0x40) + 8);
            break;
        case 0x21C:
            arg1 = *(s32 *)(*(u8 **)(p + 0x40) + 0x10);
            break;
        case 0x21A:
        case 0x21B:
            if ((fn_80159278() >> 8) & 1) {
                arg1 = *(s32 *)(*(u8 **)(p + 0x40) + 0x2C);
            } else {
                arg1 = *(s32 *)(*(u8 **)(p + 0x40) + 0x30);
            }
            break;
        default:
            break;
        }
    } else {
        switch (arg1) {
        case 0x21C:
        case 0x21D:
        case 0x21E:
        case 0x21F:
            arg1 = *(s32 *)(*(u8 **)(p + 0x40) + 0xC);
            break;
        }
    }
    return arg1;
}

extern s32 lbl_8017CD0C[];
extern char lbl_8017C95C[];
extern char lbl_8017C98C[];
extern char lbl_8017C8C4[];
extern char jumptable_8017C798[];

void fn_8001D284(char *arg0) {
    fn_80008924(lbl_8017C8C4, *(s32 *)(arg0 + 0x218), *(s32 *)(arg0 + 0x21C), *(s32 *)(arg0 + 0x220), *(s32 *)(arg0 + 0x224), *(s32 *)(arg0 + 0x22C));
}

void fn_8001D2C8(char *arg0) {
    fn_80008924(jumptable_8017C798 + 0x154, *(s32 *)(arg0 + 0x230), *(s32 *)(arg0 + 0x234), *(s32 *)(arg0 + 0x13C));
    fn_80008924(jumptable_8017C798 + 0x16C, *(s32 *)(arg0 + 0x268), *(s32 *)(arg0 + 0x26C), *(s32 *)(arg0 + 0x270), *(s32 *)(arg0 + 0x274));
    fn_80008924(jumptable_8017C798 + 0x190, *(s32 *)(arg0 + 0x278), *(s32 *)(arg0 + 0x27C), *(s32 *)(arg0 + 0x280), *(s32 *)(arg0 + 0x284));
    fn_80008924(jumptable_8017C798 + 0x1B4, *(s32 *)(arg0 + 0x28C), *(s32 *)(arg0 + 0x290));
}

void fn_8001D364(char *arg0) {
    extern char lbl_8017C95C[];
    extern char lbl_8017C98C[];
    fn_80008924(lbl_8017C95C, *(s32 *)(arg0 + 0x294), *(s32 *)(arg0 + 0x298), *(s32 *)(arg0 + 0x29C), *(s32 *)(arg0 + 0x2A0), *(s32 *)(arg0 + 0x2A4));
    fn_80008924(lbl_8017C98C, *(s32 *)(arg0 + 0x2A8), *(s32 *)(arg0 + 0x2AC), *(s32 *)(arg0 + 0x2B0), *(s32 *)(arg0 + 0x2B4), *(s32 *)(arg0 + 0x238));
}

s32 fn_8001D3D4(s32 arg0) {
    return lbl_8017CD0C[arg0];
}

void fn_8001DFAC(void *arg0) {
    u8 *p = arg0;
    u8 *q;
    s32 v = 0;

    q = *(u8 **)(p + 0x38);
    if (q != 0) {
        q = *(u8 **)(q + 0x108);
        if (q != 0) {
            v = *(s32 *)(*(u8 **)(q + 0x38) + 0x4E0);
        }
    }
    *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x3090) = v;
    *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x3210) = v;
    if (*(u32 *)(p + 0x124) & 0x10000) {
        u8 *r = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        *(u32 *)(r + 0x438) |= 1;
        *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x310) = v;
        return;
    }
    {
        u8 *r = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        *(u32 *)(r + 0x438) &= ~1;
    }
}

s32 fn_8001E030(u8 *p) {
    extern void fn_80022688(void *);
    extern void fn_80041500(void *);
    s16 t;
    if (*(u32 *)(p + 0x500) & 0x100000) {
        *(u32 *)(p + 0x134) |= 0x100;
    }
    if ((*(u32 *)(p + 0x124) & 0x800) && (*(u32 *)(p + 0x500) & 0x10)) {
        t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
    }
    if (*(u32 *)(p + 0x120) & 0x800) {
        if (*(u32 *)(p + 0x500) & 4) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
        }
        if (*(u32 *)(p + 0x500) & 8) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
        }
    } else if (*(u32 *)(p + 0x120) & 0x10) {
        if (*(u32 *)(p + 0x500) & 2) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
        }
    } else if (*(u32 *)(p + 0x500) & 1) {
        t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
    }
    *(u32 *)(p + 0x134) &= ~0x100;
    return -1;
}

s32 fn_8001E194(void *arg0, int arg1) {
    s32 temp_r5;
    u16 temp_r3;
    u16 temp_r4;
    u8 *temp_r6;
    if (*(s32 *)arg0 & 0x10) {
        return 0;
    }
    if ((*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0) && (*(s32 *)((u8 *)lbl_801AA12C + 0x54) & 0x800)) {
        return 0;
    }
    if ((*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0) && (*(s32 *)((u8 *)lbl_801AA12C + 0x54) & 0x1000)) {
        return 0;
    }
    temp_r6 = *(u8 **)((u8 *)arg0 + 0x38);
    temp_r5 = *(s32 *)(temp_r6 + 0x128);
    if (temp_r5 & 0x100) {
        return 0;
    }
    if (temp_r5 & 0x810001) {
        return 0;
    }
    if (*(s32 *)(temp_r6 + 0x7D8) & 0x8000) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0x134) & 0x800000) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0x128) & 0x10000) {
        return 0;
    }
    if (arg1 == 0) {
        temp_r3 = *(u16 *)((u8 *)arg0 + 0x376);
        if (!(temp_r3 & 0x2000) && ((temp_r4 = *(u16 *)((u8 *)arg0 + 0x36E), (((temp_r4 & 0x200) == 0) != 0)) || !(temp_r3 & 0x40) || !(temp_r4 & 0x30))) {
            return 0;
        }
        if (*(s32 *)((u8 *)arg0 + 0x818) & 8) {
            return 0;
        }
    }
    fn_8001B7A0(arg0, 0, 0x3C);
    fn_80036B58((char *)arg0, 0);
    *(s32 *)((u8 *)arg0 + 0x818) = 8;
    fn_8001D0FC((Chr8001C *)arg0);
    return 1;
}

s32 fn_8001E194(void *, int);
#pragma inline_depth(0)
void fn_8001E30C(char *self, int arg) {
    u32 f;
    u16 h;
    switch (arg) {
    case -1:
        if (*(s32 *)(self + 0x260) == 0x3BFF) {
            fn_8001E194(self, 1);
        } else {
            *(s32 *)(self + 0x818) = 4;
        }
        break;
    case 0:
        *(s32 *)(self + 0x818) = 4;
        break;
    case 1:
        *(s32 *)(self + 0x818) = 2;
        break;
    case 2:
        *(s32 *)(self + 0x818) = 4;
        break;
    case 3:
        *(s32 *)(self + 0x818) = 8;
        break;
    case 4:
        fn_8001B7A0(self, 0, 0x3C);
        h = *(u16 *)(self + 0x36E);
        if ((h & 0x200) && (h & 0x30) && !(*(u32 *)(self + 0x818) & 8)) {
            fn_8001E194(self, 1);
        } else {
            *(s32 *)(self + 0x818) = 4;
        }
        break;
    case 5:
        f = *(u32 *)(self + 0x818) & 8;
        if (f == 0) {
            h = *(u16 *)(self + 0x376);
            if ((h & 0x200) && (h & 0x30) && f == 0) {
                fn_8001E194(self, 1);
            }
        }
        break;
    }
}

void fn_8001E7E4(u8 *p, s32 a, s32 b) {
    u32 f20;
    if (a < 0) {
        *(s32 *)(p + 0x818) = 1;
        fn_8001E430(p, 0);
        if (*(s32 *)(p + 0x260) < 0x1E00) {
            *(s32 *)(p + 0x260) = 0x1E00;
        }
    } else {
        *(u32 *)(p + 0x134) &= 0xFFFF7FFF;
        f20 = *(u32 *)(p + 0x20);
        if ((f20 & 0xF0) && ((a & 0x10) || ((*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) == 0 || !(*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x1000) || (*(u32 *)(p + 0x128) & 0x810001)) && (((s32)f20 / 16 != 3) || ((*(u32 *)(p + 0x128) & 0x810001) && !(*(u32 *)(p + 0x120) & 0x80000000)))))) {
            if (!(a & 2) && (f20 & 0xF)) {
                if (b == 0) {
                    fn_8008F5E8(0x300, 0x12A, 0x7F00, 0);
                } else {
                    fn_8008F5E8(0x300, 0x12B, 0x7F00, 0);
                }
            }
            if (!(a & 1) && (*(u32 *)(p + 0x20) & 0xF)) {
                fn_8002A918(p, 0);
            }
            *(s32 *)(p + 0x244) = *(s32 *)(p + 0x240);
            if (!(a & 4)) {
                *(s32 *)(p + 0x260) = 0;
            }
            if (!(a & 0x20) && (*(u32 *)(p + 0x818) & 0x200000)) {
                fn_8001C1B8(p, -0x20, 0);
            }
            *(s32 *)(p + 0x818) = 1;
            *(s32 *)(p + 0x264) = 0;
            fn_8001E430(p, 0);
            fn_80022688((s16 *)p);
            fn_80041500(p);
            fn_800415A8(p);
            fn_800415C4(p);
        }
    }
}

s32 fn_8001E9B0(u8 *arg0) {
    extern s32 fn_8003ABBC(void *, s32);
    extern void fn_8003AC58(void *);
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF510;
    extern f64 lbl_802003C8;
    s32 r;
    u8 *p;
    s32 v;
    if (*(u32 *)(arg0 + 0x124) & 0x02000000) {
        return -1;
    }
    if (!(*(u32 *)(arg0 + 0x120) & 0x400000) && ((*(u32 *)(arg0 + 0x120) & 0x10000000) || (*(u32 *)(arg0 + 0x124) & 0x40000000))) {
        return -1;
    }
    lbl_801FF510++;
    r = fn_8003ABBC(arg0, 0);
    if (r != 0) {
        p = *(u8 **)(arg0 + 0x38);
        if ((*(u32 *)(p + 0x120) & 0x80000000) &&
            (v = *(s32 *)(p + 0x270)) >= 0 &&
            v < lbl_801AA188[0x31] * *(s32 *)(p + 0x218) &&
            *(s32 *)(p + 0x274) <= 0 &&
            (*(f32 *)(arg0 + 0x1A4) < lbl_802003C8 || (*(u32 *)(p + 0x12C) & 0x02000000))) {
            if (!(*(u32 *)(arg0 + 0x120) & 0x400000) && r != 2) {
                fn_8003AC58(arg0);
                return -1;
            }
            if (*(s32 *)(p + 0x27C) == 0) {
                return -1;
            }
            return 0;
        }
        fn_8003AC58(arg0);
    }
    return -1;
}

#pragma inline_depth(1000)
void fn_8001EADC(u8 *arg0) {
    extern s32 lbl_801FF520;
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0) {
        if (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x100) return;
    }
    if (!(*(u16 *)(arg0 + 0x36E) & 0x400)) return;
    if (*(u32 *)(arg0 + 0x128) & 0x01000000) return;
    if (!(*(u32 *)(arg0 + 0x124) & 0x1000)) return;
    if (*(u32 *)(arg0 + 0x124) & 0x400) return;
    if (*(u16 *)(arg0 + 0x36E) & 0x80) {
        if ((*(u32 *)(arg0 + 0x11C) & 1) || (lbl_801FF520 & 2)) {
            *(u32 *)(arg0 + 0x124) |= 2;
        }
        *(u32 *)(arg0 + 0x124) |= 1;
        return;
    }
    if (!(lbl_801FF520 & 1)) {
        *(u32 *)(arg0 + 0x124) |= 1;
    }
}

extern f32 lbl_802003D0;
extern f32 lbl_802003D4;
void fn_8001EB84(u8 *arg0) {
    s32 v;
    u8 *p;
    s32 *q;
    s32 r;
    s32 s;
    s32 s2;
    fn_8001EADC(arg0);
    if (fn_8001E9B0(arg0) == 0) {
        *(u32 *)(arg0 + 0x134) &= ~0x20;
        *(s32 *)(arg0 + 0x2B8) = 0;
        if (*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x134) & 0x800) {
            *(s32 *)(arg0 + 0x2B8) = *(s32 *)(arg0 + 0x2B8) + 1;
        }
        q = (s32 *)(*(u8 **)(arg0 + 0x38) + 0x13C);
        if (*q >= 0) {
            *q = -1;
        }
        p = *(u8 **)(arg0 + 0x38);
        if (*(s32 *)(p + 0x278) != 0) {
            *(u32 *)(arg0 + 0x134) |= 8;
        } else {
            r = *(s32 *)(p + 0x280);
            s = r >> 31;
            if (((s ^ r) - s) <= 0x2AAA || (s2 = r >> 31, ((s2 ^ r) - s2) >= 0x5555)) {
                *(u32 *)(arg0 + 0x134) &= ~8;
            }
        }
        if (*(u32 *)(arg0 + 0x120) & 0x800) {
            if (*(f32 *)(arg0 + 0x1C0) == lbl_802003D0) {
                *(f32 *)(arg0 + 0x1C0) = lbl_802003D4;
            }
            v = 0x25;
        } else {
            v = 0x24;
        }
        if (!(*(u32 *)(arg0 + 0x20) & 0xF) && *(s32 *)(arg0 + 0x21C) != v) {
            r = *(s32 *)(arg0 + 0x264);
            *(s32 *)(arg0 + 0x264) = r + 0x168;
        }
    }
}

s32 fn_8001FCFC(S1FCFC *arg0) {
    s32 var_r5;
    if (arg0->unk120 & 0x08000000) {
        return lbl_801FF518;
    }
    arg0->unk124 |= 0x8000;
    if (arg0->unk298 > 0) {
        arg0->unk298 = arg0->unk298 - arg0->unk218;
        if (arg0->unk298 < 0) {
            arg0->unk298 = 0;
        }
        if (arg0->unk370 & 0x7F) {
            if (arg0->unk298 != 0) {
                arg0->unk298 = arg0->unk298 - arg0->unk218;
            }
            if (arg0->unk298 < 0) {
                arg0->unk298 = 0;
            }
        }
        if ((arg0->unk298 < 0xF00) && (arg0->unk376 & 0x20)) {
            arg0->unk134 |= 0x10000;
        }
    } else if (arg0->unk298 == 0) {
        var_r5 = lbl_801FF520;
        if (arg0->unk36E & 0x100) {
            var_r5 = lbl_801FF520 & ~0xC;
            if (lbl_801FF520 & 4) {
                var_r5 |= 8;
            }
            if (lbl_801FF520 & 8) {
                var_r5 |= 4;
            }
        }
        if (arg0->unk120 & 0x20000) {
            if (arg0->unk134 & 0x10000) {
                lbl_801FF51C = 0x1E;
            } else {
                switch (var_r5) {
                case 4: lbl_801FF518 = 0x76; break;
                case 8: lbl_801FF518 = 0x75; break;
                case 1: lbl_801FF518 = 0x73; break;
                case 2: lbl_801FF518 = 0x74; break;
                default: lbl_801FF518 = 0x71; break;
                }
            }
        } else if (arg0->unk134 & 0x10000) {
            lbl_801FF51C = 0x1F;
        } else {
            switch (var_r5) {
            case 4: lbl_801FF518 = 0x7C; break;
            case 8: lbl_801FF518 = 0x7B; break;
            case 1: lbl_801FF518 = 0x79; break;
            case 2: lbl_801FF518 = 0x7A; break;
            default: lbl_801FF518 = 0x77; break;
            }
        }
    }
    return -2;
}

s32 fn_8001FEF4(u8 *arg0) {
    extern s32 fn_8001EB84();
    u32 f = *(u32 *)(arg0 + 0x120);
    if (!(f & 0x40)) {
        switch (f & 0x2800) {
        case 0:
            *(u32 *)(arg0 + 0x124) |= 0x4000;
            break;
        case 0x2000:
            *(u32 *)(arg0 + 0x124) |= 0x4000;
            {
                s32 r = fn_8001EB84();
                if (r >= 0) return r;
            }
            break;
        case 0x800:
        case 0x2800:
            if (!(f & 0x4000)) {
                s32 r;
                *(u32 *)(arg0 + 0x124) |= 0x4000;
                r = fn_8001EB84();
                if (r >= 0) return r;
            }
            break;
        }
    }
    return -2;
}

s32 fn_8001FFA4(u8 *arg0) {
    extern s32 fn_8001EB84();
    extern s32 lbl_801FF520;
    extern s32 lbl_801FF518;
    extern f32 lbl_80200404;
    s32 r;
    u32 f;
    f32 z;
    u32 *fp = (u32 *)(arg0 + 0x124);
    u8 *p = arg0;
    *fp |= 0x10000000;
    *fp |= 0x4000;
    r = fn_8001EB84();
    if (r >= 0) return r;
    if (*(u16 *)(p + 0x370) & 0x200) return 1;
    f = *(u16 *)(p + 0x36E);
    if (!(f & 0x1800) && (!(f & 0x200) || !(f & 0x70))) return 1;
    if ((f & 0x200) && (f & 0x70) && !(lbl_801FF520 & 0xC)) {
        lbl_801FF518 = 0x39;
        return 0x39;
    }
    *(s32 *)(p + 0x1D0) = ((*(s32 *)(p + 0x190) + *(s32 *)(p + 0x19C)) << 16) >> 16;
    z = lbl_802003D0;
    *(f32 *)(p + 0x1D8) = z;
    *(f32 *)(p + 0x1D4) = z;
    if (lbl_801FF520 & 3) *(f32 *)(p + 0x1D4) = lbl_80200404;
    if (lbl_801FF520 & 2) *(s32 *)(p + 0x1D0) += 0x8000;
    if (lbl_801FF520 & 0x100) *(s32 *)(p + 0x1D0) += 0x8000;
    r = *(s32 *)(p + 0x21C);
    if (r == 0x1F && (*(u16 *)(p + 0x370) & 0x1000)) return 0x1E;
    if (r == 0x1E && (*(u16 *)(p + 0x370) & 0x800)) return 0x1F;
    return -2;
}

s32 fn_80020108(void *arg0) {
    s32 fn_8001EB84();
    extern s32 lbl_801FF518;
    extern s32 lbl_801FF520;
    s32 temp_r3;
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x120);
    if (temp_r4 & 8) {
        if (temp_r4 & 2) {
            switch ((s32) lbl_801FF520) {           /* irregular */
            case 1:
                break;
            case 4:
                lbl_801FF518 = 0x1A;
                break;
            case 5:
                lbl_801FF518 = 0x1B;
                break;
            case 6:
                lbl_801FF518 = 0x1C;
                break;
            default:
                lbl_801FF518 = 6;
                break;
            }
            if (M2C_FIELD(arg0, s32 *, 0x124) & 0x01000000) {
                lbl_801FF518 = 6;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) | 0x4000);
    } else if ((s32) lbl_801FF520 != 1) {
        M2C_FIELD(arg0, s32 *, 0x224) = 6;
    }
    if (M2C_FIELD(arg0, u16 *, 0x370) & 0x200) {
        lbl_801FF518 = 0x3C;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x21C) == 6) {
        temp_r3 = fn_8001EB84();
        if (temp_r3 >= 0) {
            return temp_r3;
        }
    }
    return -2;
}

extern u8 lbl_801AA6A0[];
void fn_80021D60(void) {
    *(s32 *)(lbl_801AA6A0 + 0x20) = 0;
}

#pragma dont_inline on
void fn_80021D74(void *unused, s32 unused2) {
    if (lbl_801AAFF8.f10 == 2) {
        return;
    }
    if (lbl_801AAFF8.f10 >= 2) {
        return;
    }
}

void fn_80021D90(void *arg0, s32 arg1) {
    u32 *g = (u32 *)&lbl_801AAFF8;
    u8 *s = lbl_801AA6A0;
    s16 *a = arg0;
    switch (g[4]) {
    case 2:
        switch (arg1) {
        case 0:
            if (!(g[0x688 / 4] & 0x40)) {
                g[0x688 / 4] = 0;
            }
            return;
        case 1:
            if (!(g[0x688 / 4] & 0x40)) {
                g[0x688 / 4] = 0;
            }
            break;
        case 2:
            *(s32 *)(s + 0x904) += 1;
            *(s32 *)(s + 0x90C) += a[8];
            *(s32 *)(s + 0x908) += *(s32 *)(a + 10);
            *(s32 *)(s + 0x20) = 1;
            *(u32 *)((char *)lbl_801AA12C + 0x20) |= 1 << a[5];
            g[0x688 / 4] |= 1;
            if (a[5] == 5) {
                g[0x688 / 4] |= 0x20;
            }
            break;
        }
        if (a[8] == 1) {
            *(s32 *)(s + 0x8F8) += 1;
        } else if (a[8] < 6) {
            *(s32 *)(s + 0x8FC) += 1;
        } else {
            *(s32 *)(s + 0x900) += 1;
        }
        *(s32 *)(s + 0x20) = 1;
        return;
    case 5:
        if (arg1 == 0) {
            if (!(g[0x688 / 4] & 0x40)) {
                g[0x688 / 4] = 0;
            }
        }
        return;
    case 6:
        if (arg1 == 0 || arg1 == 1) {
            if (!(g[0x688 / 4] & 0x40)) {
                g[0x688 / 4] = 0;
            }
        }
        return;
    }
}

#pragma dont_inline reset

void fn_80021F70(s32 *a, s32 b) {
    u16 *p = (u16 *)(lbl_801AA6A0 + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
    switch (lbl_801AAFF8.f10) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[4]++;
            p[5]++;
            p[7 + *(s32 *)(*(s32 *)(*(s32 *)((u8 *)a + 0x28) + 0x38) + 0x18)]++;
        } else {
            p[2]++;
            p[3]++;
        }
        p[1]++;
        if (p[6] < *(s32 *)((u8 *)a + 0x3c)) {
            p[6] = *(s32 *)((u8 *)a + 0x3c);
        }
        *(s32 *)(lbl_801AA6A0 + 0x20) = 1;
        break;
    }
}

void fn_80022048(s32 *a, s32 b) {
    u16 *p = (u16 *)(lbl_801AA6A0 + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
    switch (lbl_801AAFF8.f10) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[5]++;
        } else {
            p[3]++;
        }
        *(s32 *)(lbl_801AA6A0 + 0x20) = 1;
        break;
    }
}

void fn_800220C8(void *arg, s32 b) {
    extern u8 lbl_801AA6A0[];
    s32 *a = arg;
    u8 *g = lbl_801AA6A0;
    u8 *s = (u8 *)&lbl_801AAFF8;
    s32 i;
    s32 sum;
    u8 *q;
    u16 *p;
    if (a[5] == 0) {
        return;
    }
    switch (*(s32 *)(s + 0x10)) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        p = (u16 *)(g + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
        p[0]++;
        *(s32 *)(g + 0x20) = 1;
        return;
    case 8:
    case 9:
        q = (u8 *)a;
        for (i = 0; i < *(s32 *)(s + 0x5C); i++) {
            (*(u16 *)(g + 0x54c + *(s32 *)(q + 0x64) * 0x32))++;
            q += 4;
        }
        *(s32 *)(g + 0x20) = 1;
        sum = 0;
        for (i = 1; i < 18; i++) {
            sum += *(u16 *)(g + 0x54c + i * 0x32);
        }
#define FL (*(u32 *)((u8 *)lbl_801AA12C + 0x24))
        if (!(FL & 4)) {
            if (sum > 0x32) {
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 2;
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x40;
            }
        } else if (!(FL & 8) && (FL & 4)) {
            if (sum > 0x64) {
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 4;
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x40;
            }
        } else if (!(FL & 1) && (FL & 8)) {
            if (sum > 0x96) {
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 8;
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x40;
            }
        } else if (!(FL & 2)) {
            if ((FL & 1) && sum > 0xC8) {
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x10;
                *(u32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x40;
            }
        }
        return;
    }
}

void *memcpy(void *, const void *, unsigned long);
#pragma dont_inline on
void fn_80022310(s32 arg0) {
    (*(s32 *)(lbl_801AA6A0 + 0x8F0))++;
    if (arg0 != 0) {
        u8 *q = lbl_801AA6A0;
        (*(s32 *)(q + 0x8F4))++;
    }
}
#pragma dont_inline reset

void *fn_80022344(void) {
    void *r = lbl_801AA6A0;
    memcpy((u8 *)r + 0x90, lbl_801AA12C, 0x5C);
    memcpy((u8 *)lbl_801AA6A0 + 0x24, lbl_801AA188, 0x6C);
    return lbl_801AA6A0;
}

void fn_8002239C(void *arg0) {
    extern u8 lbl_801AA6A0[];
    extern s16 lbl_801AA12C[];
    extern s16 lbl_801AA188[];
    extern s8 *lbl_801FDE60;
    s32 n;
    s8 *b;
    u8 *a;
    s32 i;
    memcpy(lbl_801AA6A0, arg0, 0x954);
    memcpy(lbl_801AA12C, lbl_801AA6A0 + 0x90, 0x5C);
    memcpy(lbl_801AA188, lbl_801AA6A0 + 0x24, 0x6C);
    n = 0;
    *(s32 *)(lbl_801AA6A0 + 0x20) = 0;
    fn_8005AC58((u8 *)lbl_801AA12C);
    fn_8005ACF0(lbl_801AA188);
    lbl_801AA188[0] = 0;
    a = lbl_801AA6A0;
    b = lbl_801FDE60;
    for (i = 0; i < 16; i++) {
        if ((s32)*a != (u8)(*b ^ 0xFF)) break;
        n++;
        a++;
        b++;
    }
    if (n == 16) {
        lbl_801AA188[0] = 1;
    }
    for (i = 0; i < 16; i++) {
        lbl_801AA6A0[i] = 0;
    }
}

void fn_800225B0(s16 *p) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            p[j * 5 + 0] = 0;
            p[j * 5 + 1] = 0;
            p[j * 5 + 2] = 0;
        }
        p += 0x50;
    }
}

extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void *memcpy(void *, const void *, unsigned long);
void fn_80022688(s16 *base) {
    s16 *p;
    int i, j;
    base[0x7D4 / 2] = 0;
    base[0x7D2 / 2] = 0;
    base[0x7D6 / 2] = -1;
    p = base;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            p[0x284 + j * 5 + 0] = 0;
            p[0x284 + j * 5 + 1] = 0;
            p[0x284 + j * 5 + 2] = 0;
        }
        p += 0x50;
    }
}

void fn_80022774(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x788) = arg1;
}

extern char lbl_8017D418[];
extern char lbl_8017D434[];
extern char lbl_801FDE70, lbl_801FDE74, lbl_801FDE7C, lbl_801FDE80;
void fn_80022CF8(u8 *arg0) {
    s32 i;
    fn_80008924(lbl_8017D418, *(s16 *)(arg0 + 0x7D2) + 1, *(s16 *)(arg0 + 0x7D4) + 1, *(s16 *)(arg0 + 0x790));
    fn_80008924(lbl_8017D434, *(s16 *)(arg0 + 0x7D6));
    if (*(u32 *)(arg0 + 0x124) & 0x40) {
        fn_80008924(&lbl_801FDE70);
        for (i = 0; i < *(s16 *)(arg0 + 0x7D4); i++) {
            fn_80008924(&lbl_801FDE74, *(s16 *)(arg0 + 0x792 + i * 2));
        }
        fn_80008924(&lbl_801FDE7C);
    }
    fn_80008924(&lbl_801FDE80);
}

void *fn_80022DCC(s32 *arg0) {
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern void *fn_8006C780(void *, s32, s32);
    extern u32 fn_80159278();
    extern char lbl_801FDE88;
    f64 sp10[0x20];
    s32 *p;

    if (arg0[3] != 0) {
        return NULL;
    }
    if (!(arg0[0] & 4)) {
        arg0[0xF] = 0;
        fn_80036D40(sp10, 1, arg0[6], 0, 0xA, &lbl_801FDE88);
        p = fn_8006C780(sp10, 0xB, 0);
        if (p == NULL) {
            return p;
        }
        ((s32 *)p[6])[0x1A] = (s32)arg0;
        arg0[0xF] = ((s32 *)p[6])[0x14];
        ((s32 *)arg0[0xF])[4] = (s32)fn_80159278() >> 8;
    }
    if (arg0[4] != 0) {
        arg0[0] |= 2;
    }
    return (void *)arg0[0xF];
}

#pragma dont_inline on
s32 fn_80022E94(void *arg0, s32 arg1) {
    extern E64 lbl_801A8C74[];
    void *temp_r4 = *(void **)((u8 *)arg0 + 0x3C);
    if (temp_r4 == NULL) {
        return lbl_801A8C74[*(s32 *)((u8 *)arg0 + 0x14)].f24;
    }
    if (*(s32 *)((u8 *)arg0 + 0x10) == 0) {
        return *(s32 *)((u8 *)temp_r4 + 0x14);
    }
    if (*(s32 *)arg0 & 0x200000) {
        return 0;
    }
    return *(s32 *)((u8 *)temp_r4 + 0x14);
}

#pragma dont_inline reset
void fn_80022EEC(void) {

}

s32 fn_80022EF0(LcgObj *arg0) {
    arg0->seed = arg0->seed * 0x41C64E6D + 0x3039;
    return (arg0->seed / 65536) & 0x7FFF;
}

s32 fn_80022F1C(LcgObj *arg0, s32 arg1, s32 arg2) {
    arg0->seed = arg0->seed * 0x41C64E6D + 0x3039;
    return arg1 + ((u32)(((arg0->seed / 65536) & 0x7FFF) * (arg2 - arg1)) >> 15);
}

void fn_80022F58(s32 arg0) {
    s32 *fn_80007F88(s32, void *, s32);
    void fn_800083A0(void);
    void fn_80024D64(s32);
    extern u8 fn_80024D94[];
    s32 *h;
    switch (arg0) {
    case 0:
        h = fn_80007F88(2, fn_80024D94, 8);
        *h = 0;
        fn_800083A0();
        break;
    case 1:
        lbl_801AAFF8.f10 = 0;
        break;
    case 2:
        fn_80024D64(0);
        lbl_801AAFF8.f10 = 0;
        break;
    }
}

void fn_80022FE8(s16 *arg0, s32 arg1, s32 arg2) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (arg0[0x30 / 2]) {
    case 0: arg2 = 0x7D; break;
    case 1: arg2 = 0x73; break;
    case 2: arg2 = 0x69; break;
    case 3: arg2 = 0x64; break;
    case 4: arg2 = 0x5F; break;
    case 5: arg2 = 0x5A; break;
    case 6: arg2 = 0x55; break;
    case 7: arg2 = 0x50; break;
    }
    g[0x3C / 4] = arg2;
    *(s16 *)((u8 *)g + 0xD0) = arg2;
    *(s16 *)((u8 *)g + 0x240) = arg2;
    *(s16 *)((u8 *)g + 0x3B0) = arg2;
    *(s16 *)((u8 *)g + 0x520) = arg2;
}

extern void fn_80022FE8();
s32 fn_8008F5C0(s32 arg0);
s32 fn_8008F5D4(s32 arg0);
void fn_8002306C(u8 *arg0) {
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x60) = *(s16 *)(arg0 + 0x36);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58) = *(s16 *)(arg0 + 0x32);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x5C) = *(s16 *)(arg0 + 0x34);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x64) = *(s16 *)(arg0 + 0x38);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x68) = *(s16 *)(arg0 + 0x3A);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x6C) = *(s16 *)(arg0 + 0x3C);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0xC0) = *(s16 *)(arg0 + 0x3E);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x230) = *(s16 *)(arg0 + 0x40);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x3A0) = *(s16 *)(arg0 + 0x42);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x510) = *(s16 *)(arg0 + 0x44);
    fn_80022FE8(arg0);
    fn_8008F5D4(0x24);
    switch (*(s16 *)(arg0 + 0x38)) {
    case 0:
        fn_8008F5C0(0x24);
        break;
    case 1:
        fn_8008F5C0(0x20);
        break;
    case 2:
        fn_8008F5C0(4);
        break;
    case 3:
        break;
    }
}

void fn_80023140(u8 *arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    *(s32 *)(g + 0x50) = *(s16 *)(arg0 + 0x34);
    *(s32 *)(g + 0xC0) = *(s16 *)(arg0 + 0xC);
    *(s32 *)(g + 0x230) = *(s16 *)(arg0 + 0xE);
    *(s32 *)(g + 0x3A0) = *(s16 *)(arg0 + 0x10);
    *(s32 *)(g + 0x510) = *(s16 *)(arg0 + 0x12);
    *(s16 *)(g + 0xD0) = *(s16 *)(arg0 + 0x46);
    *(s16 *)(g + 0x240) = *(s16 *)(arg0 + 0x48);
    *(s16 *)(g + 0x3B0) = *(s16 *)(arg0 + 0x4A);
    *(s16 *)(g + 0x520) = *(s16 *)(arg0 + 0x4C);
}

void fn_80023194(s32 arg0) {
    extern void fn_8003B440(void *, s32, s32);
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 i;
    *(s32 *)(g + 0x0) = 0;
    *(s32 *)(g + 0x8) = 0;
    *(s32 *)(g + 0xC) = 0;
    *(s32 *)(g + 0x10) = 0;
    *(s32 *)(g + 0x14) = 0;
    *(s32 *)(g + 0x18) = 0;
    *(s32 *)(g + 0x1C) = 0;
    *(s32 *)(g + 0x20) = 0;
    *(s32 *)(g + 0x24) = 0;
    *(s32 *)(g + 0x28) = 0;
    *(s32 *)(g + 0x2C) = 0x10;
    *(s32 *)(g + 0x30) = 0xB;
    *(s32 *)(g + 0x34) = 0;
    *(s32 *)(g + 0x38) = 1;
    *(s32 *)(g + 0x3C) = 0x4B;
    *(s32 *)(g + 0x40) = 9;
    *(s32 *)(g + 0x4C) = 0;
    *(s32 *)(g + 0x44) = 0;
    *(s32 *)(g + 0x48) = 0;
    *(s32 *)(g + 0x50) = 0;
    *(s32 *)(g + 0x54) = 4;
    *(s32 *)(g + 0x9C) = 0;
    *(s32 *)(g + 0xA0) = 0;
    *(s32 *)(g + 0x70) = 0;
    for (i = 0; i < 4; i++) {
        fn_8003B440(g + i * 0x170 + 0xA4, i, arg0);
    }
    *(s32 *)(g + 0x664) = 0;
    *(s32 *)(g + 0x668) = 0;
    *(s32 *)(g + 0x66C) = 0;
    *(s32 *)(g + 0x670) = 0;
    *(s32 *)(g + 0x674) = 0;
    *(s32 *)(g + 0x690) = 0;
    *(s32 *)(g + 0x694) = -1;
    *(s32 *)(g + 0x698) = -1;
    *(s32 *)(g + 0x6A8) = -1;
    *(s32 *)(g + 0x69C) = -1;
    *(s32 *)(g + 0x6AC) = -1;
    *(s32 *)(g + 0x6A0) = -1;
    *(s32 *)(g + 0x6B0) = -1;
    *(s32 *)(g + 0x6A4) = -1;
    *(s32 *)(g + 0x6B4) = -1;
    *(s32 *)(g + 0x678) = 0;
    *(s32 *)(g + 0x67C) = 0;
    *(s32 *)(g + 0x680) = 0;
    *(s32 *)(g + 0x684) = 0;
    *(s32 *)(g + 0x688) = 0;
    *(s32 *)(g + 0x68C) = 0;
}

extern s32 fn_80024928();
void fn_800239C4() {
    u8 *g = (u8 *)&lbl_801AAFF8;
    P800239 *p;
    s32 a = -1;
    s32 b = -1;
    s32 cur, flag, i, found;
    s32 pad[2];
    if (*(s16 *)(g + 0xAA) == 2) {
        a = *(s16 *)(g + 0xAE);
        p = (P800239 *)(g + 0xA4);
        b = *(s16 *)(g + 0xB0);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        a = *(s16 *)(g + 0x21E);
        p = (P800239 *)(g + 0x214);
        b = *(s16 *)(g + 0x220);
    }
    cur = *(s32 *)(g + 0x30);
    flag = *(s32 *)(g + 0x34);
    if (*(s32 *)(g + 0x10) == 2 && fn_80024928() == 0 && a != 9 && a == cur) {
        s32 t = p->z;
        p->z = cur;
        cur = t;
        *(s16 *)(*(u8 **)(g + 0xA0) + 6) = t;
        *(s32 *)(g + 0x30) = t;
    }
    if (*(s32 *)(g + 0x10) != 4) {
        if (*(s16 *)(g + 0xAA) != 2) {
            flag = 1;
        }
        if (*(s16 *)(g + 0x21A) != 2) {
            flag = 0;
        }
    }
    if (*(s32 *)(g + 0x10) == 9) {
        found = 0;
        for (i = 0; i < *(s32 *)(g + 0x5C); i++) {
            if (p->x[i] == cur) {
                found = 1;
                break;
            }
        }
        if (found != 0 && p->y[i] == flag) {
            if (flag == 0) {
                flag++;
            } else {
                flag = 0;
            }
        }
    } else if (a == cur && b == flag) {
        if (flag == 0) {
            flag++;
        } else {
            flag = 0;
        }
    }
    *(s32 *)(g + 0x34) = flag;
}

void fn_80023B40(s32 arg0) {
    void fn_800239C4(s32);
    void fn_8002354C(s32, s32, s32, s32, s32, s32);
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 a = -1;
    s32 b = -1;
    s32 c = -1;
    s32 d = -1;
    if (*(s32 *)(g + 0x10) == 8 || *(s32 *)(g + 0x10) == 9) {
        if (*(s16 *)(g + 0xAA) == 2) {
            *(s16 *)(g + 0xAE) = ((s32 *)(g + 0x108))[*(s32 *)(g + 0x104)];
            *(s16 *)(g + 0xB0) = ((s32 *)(g + 0x12C))[*(s32 *)(g + 0x104)];
        }
        if (*(s16 *)(g + 0x21A) == 2) {
            *(s16 *)(g + 0x21E) = ((s32 *)(g + 0x278))[*(s32 *)(g + 0x274)];
            *(s16 *)(g + 0x220) = ((s32 *)(g + 0x29C))[*(s32 *)(g + 0x274)];
        }
        if (*(s16 *)(g + 0xAA) != 2) {
            *(s32 *)(g + 0x30) = ((s32 *)(g + 0x74))[*(s32 *)(g + 0x104)];
        }
        if (*(s16 *)(g + 0x21A) != 2) {
            *(s32 *)(g + 0x30) = ((s32 *)(g + 0x74))[*(s32 *)(g + 0x274)];
        }
    }
    if (*(s16 *)(g + 0xAA) == 2) {
        a = *(s16 *)(g + 0xAE);
        b = *(s16 *)(g + 0xB0);
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        c = *(s16 *)(g + 0x21E);
        d = *(s16 *)(g + 0x220);
    }
    if (*(s16 *)(g + 0xAA) != 2) {
        fn_800239C4(arg0);
        a = *(s32 *)(g + 0x30);
        b = *(s32 *)(g + 0x34);
    }
    if (*(s16 *)(g + 0x21A) != 2) {
        fn_800239C4(arg0);
        c = *(s32 *)(g + 0x30);
        d = *(s32 *)(g + 0x34);
    }
    if (*(s32 *)(g + 0x10) == 7) {
        a = *(s16 *)(g + 0xAE);
        b = *(s16 *)(g + 0xB0);
        c = *(s16 *)(g + 0x21E);
        d = *(s16 *)(g + 0x220);
    }
    fn_8002354C(*(s32 *)(g + 0x44), a, b, c, d, 2);
}

extern s32 fn_8003DED8(void *, s32);
extern void fn_8002E124(void *, s32);
extern void fn_8003E098();
extern s32 fn_800244C8(void);
extern void fn_800B1C18(s16);
extern void *fn_800E8C14(s32, s32);
extern void fn_80024750(s32);
extern char lbl_801FDE90;
s32 fn_800242F0();
s32 fn_80023E8C(s32 arg0) {
    return ((s32 *)((u8 *)&lbl_801AAFF8 + 0x668))[arg0];
}

s32 fn_80023EA4(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *sel;
    s32 r;
    s32 r2;
    if (*(s16 *)(g + 0xAA) != 0) {
        sel = g + 0xA4;
    } else if (*(s16 *)(g + 0x21A) != 0) {
        sel = g + 0x214;
    }
    r = fn_8003DED8(sel, arg0);
    if (r >= 0) {
        fn_8002E124(sel, arg0);
    } else if (arg0 == 0) {
        r2 = fn_8003DED8(sel, 1);
        if (*(s8 *)lbl_801AA12C == 0) {
            if (r2 >= 0) {
                fn_8003E098(r2, sel, &lbl_801FDE90, 1);
            }
        } else if (r2 >= 0) {
            fn_8003E098(r2, sel, lbl_801AA12C, 1);
        }
    }
    return r;
}

s32 fn_80023F88(s32 arg0, u8 *arg1) {
    s32 r;
    s32 pad[2];
    ((u8 *)lbl_801AA12C)[0] = arg1[0];
    ((u8 *)lbl_801AA12C)[1] = arg1[1];
    ((u8 *)lbl_801AA12C)[2] = arg1[2];
    switch (lbl_801AAFF8.f10) {
    case 2:
        r = fn_8003DED8((void *)arg0, 0);
        if (r >= 0) {
            fn_8003E098(r, arg0, lbl_801AA12C, 0);
        }
        r = fn_8003DED8((void *)arg0, 1);
        if (r >= 0) {
            fn_8003E098(r, arg0, lbl_801AA12C, 1);
        }
        break;
    case 5:
        r = fn_8003DED8((void *)arg0, 2);
        if (r >= 0) {
            fn_8003E098(r, arg0, lbl_801AA12C, 2);
        }
        break;
    case 6:
        r = fn_8003DED8((void *)arg0, 3);
        if (r >= 0) {
            fn_8003E098(r, arg0, lbl_801AA12C, 3);
        }
        break;
    case 0: case 1:
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        break;
    }
    return 0;
}

s32 fn_800240B4(void) {
    return 0;
}

extern void fn_8002FBC8(void);
extern void fn_8003CD00(void *, s32);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
extern void fn_8002FBC8();
s32 fn_800240BC(void) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    void *p;
    s32 flag = 0;
    s32 a, b, c, d;
    s32 pad[2];
    if (*(s16 *)(g + 0xAA) != 0) {
        p = g + 0xA4;
        flag = 1;
    } else if (*(s16 *)(g + 0x21A) != 0) {
        p = g + 0x214;
        flag = 0;
    }
    *(s32 *)(g + 0x14) = 5;
    *(s32 *)(g + 0x684) = 3;
    *(s32 *)(g + 0x50) = 0xFF;
    a = *(s32 *)(g + 0x698);
    b = *(s32 *)(g + 0x69C);
    c = *(s32 *)(g + 0x6A8);
    d = *(s32 *)(g + 0x6AC);
    *(s32 *)(g + 0x44) = *(s32 *)(g + 0x694);
    fn_8002FBC8(0);
    fn_8003CD00(p, 0);
    if (flag == 0) {
        fn_8003CE54(0, 0x10, a, c, 0, 0x4B, 0);
    } else {
        fn_8003CE54(1, 0x10, b, d, 0, 0x4B, 0);
    }
    *(u32 *)(*(u8 **)(g + 0x668) + 0x11C) |= 2;
    *(u32 *)(*(u8 **)(g + 0x66C) + 0x11C) |= 2;
    return 0;
}

s32 fn_80024950(s32);
s32 fn_800241CC(void) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    SelE *sel;
    s32 v;
    s32 pad[2];
    if (*(s16 *)(g + 0xAA) == 2) {
        sel = (SelE *)(g + 0xA4);
    } else if (*(s16 *)(g + 0x21A) == 2) {
        sel = (SelE *)(g + 0x214);
    }
    if (*(u32 *)(g + 0x684) != 0) {
        return 0;
    }
    *(s32 *)(g + 0x684) = 1;
    if (*(s32 *)(g + 0x10) != 2) {
        return 0;
    }
    if (*(s32 *)(g + 0x48) != 0) {
        return 0;
    }
    if (fn_80024950(0) == 2) {
        return 0;
    }
    if (*(s16 *)((u8 *)sel + 0x10) > 1) {
        return 0;
    }
    fn_800244C8();
    fn_800B1C18(1);
    if (sel->f4 == 0) {
        v = 0x10;
    } else {
        v = 0x11;
    }
    switch (sel->fA) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        fn_800E8C14(0x14, v | 0x100);
        break;
    default:
        return 0;
    }
    return 1;
}

s32 fn_800242F0(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    SelE *sel;
    s32 v;
    if (*(s16 *)(g + 0xAA) != 0) {
        sel = (SelE *)(g + 0xA4);
    } else if (*(s16 *)(g + 0x21A) != 0) {
        sel = (SelE *)(g + 0x214);
    }
    fn_800244C8();
    fn_800B1C18(1);
    *(s32 *)(g + 0x684) = 2;
    v = 1;
    if (*(u32 *)((u8 *)lbl_801AA12C + 0x20) != 0) {
        if (sel->f4 == 0) {
            v = 0x10;
        } else {
            v = 0x11;
        }
    }
    switch (sel->fA) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        fn_800E8C14(0x15, v | 0x100);
        break;
    default:
        fn_800E8C14(0x16, v | 0x100);
        break;
    }
    return 1;
}

s32 fn_800243D0(void) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    SelE *sel;
    s32 v;
    s32 pad[2];
    if (*(s16 *)(g + 0xAA) != 0) {
        sel = (SelE *)(g + 0xA4);
    } else if (*(s16 *)(g + 0x21A) != 0) {
        sel = (SelE *)(g + 0x214);
    }
    if (*(s32 *)(g + 0x10) != 2) {
        fn_80024750(0);
        return 0;
    }
    fn_800244C8();
    fn_800B1C18(1);
    if ((*(u32 *)((u8 *)lbl_801AA12C + 0x20) & (1 << sel->fA)) == 0) {
        v = 1;
    } else if (sel->f4 == 0) {
        v = 0x10;
    } else {
        v = 0x11;
    }
    switch (sel->fA) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16: case 17:
        fn_800E8C14(sel->fA, v | 0x100);
        break;
    default:
        fn_800242F0(v);
        return 0;
    }
    return 1;
}

void fn_800232E0(s32);
void fn_8002FC10(s32);
void fn_80051E30(s32);
void fn_80023B40(s32);
void fn_80023CE0(s32);
s32 fn_800244C8(void) {
    ((s32 *)&lbl_801AAFF8)[5] = 7;
    return 0;
}

void fn_800244E0(s32 a, s32 b) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 0:
        fn_800232E0(0);
        g[0] = b;
        g[3] = 6;
        g[8] = 0;
        break;
    case 1:
        fn_8002FC10(3);
        g[0] = b;
        g[8] = 0;
        break;
    case 6:
        if (g[0] & 0xC) {
            fn_8002FC10(2);
            g[8] = 0;
        }
        break;
    case 3:
        if (g[0] & 0xC) {
            fn_8002FC10(2);
            g[0] = 2;
            g[3] = 4;
            g[8] = 0;
        }
        break;
    case 2:
    case 4:
    case 5:
    case 7:
        break;
    }
}

void fn_800245C0(s32 a, s32 b) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        g[0] = a | 1;
        g[3] = 6;
        g[8] = 0;
        g[0x684 / 4] = 0;
        fn_80051E30(b);
        break;
    }
}

void fn_80024620(s32 a) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        g[0] = a | 1;
        g[3] = 3;
        g[8] = 0;
        fn_80023B40(0);
        fn_80023CE0(0);
        break;
    }
}

void fn_80024684(s32 arg0) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 2:
    case 7:
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        switch (g[4]) {
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        case 2:
        case 6:
        case 9:
            fn_8002FC10(0);
            g[0] = arg0;
            g[3] = 2;
            g[8] = 0;
            break;
        case 5:
            g[0] = 1;
            g[3] = 7;
            g[8] = 0;
            g[0x684 / 4] = 3;
            fn_8002FC10(6);
            break;
        }
        break;
    }
}

void fn_800247D8(s32 arg0);
void fn_80024750(s32 unused) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    switch (g[3]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        fn_800247D8(0); break;
    case 7: fn_800247D8(2); break;
    }
    *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
    *(s32 *)(lbl_801A8D78 + 0x44) = 3;
    g[0] = 0;
    g[3] = 0;
    g[8] = 0;
    g[4] = 0;
}

void fn_800247D8(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *p = g;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        if (*(u16 *)(p + 0xA4) & 1) {
            fn_8003C55C(p + 0xA4, arg0);
        }
        p += 0x170;
    }
}

s32 fn_80024858(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[3] == 0) {
        return 0;
    }
    if (g[4] == 5 && g[0x48 / 4] >= 0x3E8) {
        return 1;
    }
    if (**(s32 **)((u8 *)g + 0xA0) & 4) {
        return 1;
    }
    return 0;
}

#pragma dont_inline on
s32 fn_800248B4(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[3] == 0) {
        return 0;
    }
    if (**(s32 **)((u8 *)g + 0xA0) & 0x40) {
        return 1;
    }
    return 0;
}

s32 fn_800248F0(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (g[3] == 0) {
        return 0;
    }
    if (*(s32 *)((u8 *)g + 0x9C) & 4) {
        return 1;
    }
    return 0;
}

#pragma dont_inline reset

s32 fn_80024928(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (**(s32 **)((u8 *)g + 0xA0) & 2) {
        return 1;
    }
    return 0;
}

s32 fn_80024950(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)(g + 0xA4);
    s32 n = 0;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s16 v = p[3];
        if (v == 2) {
            n++;
        }
        if (arg0 != 0 && v == 3) {
            n++;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    *(s32 *)(g + 0x18) = n;
    return n;
}

#pragma dont_inline on
s32 fn_800249A8(s32 unused) {
    u8 *g;
    s16 *p;
    s32 cnt;
    s32 n = 0;
    s32 i;
    g = (u8 *)&lbl_801AAFF8;
    cnt = *(s32 *)(g + 0x54);
    p = (s16 *)(g + 0xA4);
    for (i = 0; i < cnt; i++) {
        if ((*(u16 *)(g + 0xA4) & 1) && p[3] == 0) {
            n++;
        }
        g += 0x170;
        p = (s16 *)((u8 *)p + 0x170);
    }
    return n;
}
#pragma dont_inline reset

#pragma dont_inline on
s32 fn_800249F4(s32 unused) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)(g + 0xA4);
    s32 n = 0;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        if (p[3] == 3) {
            n++;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    return n;
}
#pragma dont_inline reset

s32 fn_80024A30(void) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *b = g + 0xA4;
    s16 *p = (s16 *)(g + 0xA4);
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        if (p[3] == 3) {
            b += i * 0x170;
            return *(s32 *)(b + 0x18) / 114;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    return -1;
}

void fn_80024AA0(void) {
    extern void fn_8002FC10(s32);
    s32 *g = (s32 *)&lbl_801AAFF8;
    u8 *e = (u8 *)g + 0xA4;
    u8 *e2 = e;
    s32 i;
    s32 n;
    switch (lbl_801AAFF8.f10) {
    case 0: case 1: case 3: case 4: case 5: case 7: case 8:
    case 10: case 11: case 12: case 13:
        break;
    case 2:
    case 6:
    case 9:
        for (i = 0; i < g[0x54 / 4]; i++) {
            if (*(s16 *)(e + 6) == 3 && *(s32 *)(e + 0x18) < 0) {
                *(s32 *)(e + 0x18) = 0x474;
            }
            e += 0x170;
        }
        n = 0;
        for (i = 0; i < g[0x54 / 4]; i++) {
            if (*(s16 *)(e2 + 6) == 2) {
                n++;
            }
            e2 += 0x170;
        }
        g[6] = n;
        if (n == 0) {
            switch (g[3]) {
            case 1:
                break;
            case 0: case 2: case 3: case 4: case 5: case 6: case 7:
                fn_8002FC10(1);
                g[0] = 0;
                g[3] = 1;
                g[8] = 0;
                break;
            }
        }
        break;
    }
}

extern u8 lbl_801A8C74[];
#pragma dont_inline on
s32 fn_80024BA8(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = (s16 *)(g + 0xA4);
    s32 n = 0;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s16 v = p[3];
        if (v == 1) {
            n++;
        }
        if (v == 2) {
            n++;
        }
        p = (s16 *)((u8 *)p + 0x170);
    }
    return n;
}
#pragma dont_inline reset

void fn_80024BF0(u16 *arg0, s32 arg1) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *p;
    s32 c;
    s32 i;
    s32 n = 0;
    switch (arg1) {
    case 0:
        c = *(s32 *)(g + 0x54);
        for (i = 0; i < c; i++) {
            if (*(u16 *)(g + 0xA4) & 4) {
                n++;
            }
            g += 0x170;
        }
        if (n == 0) {
            *arg0 |= 4;
        }
        break;
    case 1:
        p = g;
        n = 0;
        while (n < *(s32 *)(g + 0x54)) {
            n++;
            *(u16 *)(p + 0xA4) &= ~4;
            p += 0x170;
        }
        *arg0 |= 4;
        break;
    }
}

s32 fn_80024C8C(s32 arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *q = lbl_801A8C74;
    u8 *p = g + 0xA4;
    s32 i;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s32 f = 0;
        s16 t = *(s16 *)(p + 6);
        if (t == 2 && *(s32 *)(p + 0x18) > 10) {
            f = 1;
        }
        if (t == 3 && *(s32 *)(p + 0x18) < 0) {
            f = 1;
        }
        if (f) {
            if (arg0 == 0) {
                if (*(s32 *)(q + 0x28) & 0x1000) {
                    return 1;
                }
            } else {
                if (*(s32 *)(q + 0x28) & 0x100) {
                    return 1;
                }
                if (*(s32 *)(q + 0x28) & 0x1000) {
                    return 1;
                }
            }
        }
        if (*(s32 *)(g + 0x10) == 10 && (*(s32 *)(q + 0x28) & 0x1000)) {
            return 1;
        }
        p += 0x170;
        q += 0x40;
    }
    return 0;
}

void fn_80024D64(s32 arg0) {
    *(s32 *)((u8 *)&lbl_801AAFF8 + 4) = arg0;
    fn_800083E8(2);
}

void fn_80025060(void) {

}

s32 fn_80025064(void) {
    return 0;
}

void fn_8002506C(void) {
    extern u8 lbl_801A8C74[];
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *e = g + 0xA4;
    u8 *p;
    u8 *q;
    s32 i;
    s32 cnt;
    s32 st;

    if (*(s32 *)(lbl_801A8D78 + 0x44) == 9) return;
    st = *(s32 *)(g + 0xC);
    if (st == 4) return;
    if (st < 4) {
        if (st == 0) return;
        if (st < 0) return;
    } else if (st >= 8) return;
    cnt = 0;
    p = e;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        s16 t = *(s16 *)(p + 6);
        if (t == 2) cnt++;
        if (t == 3) cnt++;
        p += 0x170;
    }
    *(s32 *)(g + 0x18) = cnt;
    if (cnt == 0) return;
    lbl_801A8C34[0xB] = 0;
    lbl_801A8C34[8] = 0;
    lbl_801A8C34[0xA] = 0;
    lbl_801A8C34[9] = 0;
    lbl_801A8C34[0xE] = 0;
    q = lbl_801A8C74;
    p = e;
    for (i = 0; i < *(s32 *)(g + 0x54); i++) {
        if (*(s16 *)(p + 6) == 2 && *(s32 *)(p + 0x18) > 10) {
            lbl_801A8C34[9] |= *(u32 *)(q + 0x24);
            lbl_801A8C34[0xA] |= *(u32 *)(q + 0x28);
            lbl_801A8C34[8] |= *(u32 *)(q + 0x20);
            lbl_801A8C34[0xB] |= *(u32 *)(q + 0x2C);
            if (*(s32 *)(q + 0x38) < 0) {
                lbl_801A8C34[0xE] = -1 - i;
            }
        }
        p += 0x170;
        q += 0x40;
    }
}

void fn_800251D4(void) {
    s16 fn_8000ABE8(s32);
    s32 fn_8000AD80(void *);
    s32 *g = (s32 *)&lbl_801AAFF8;
    u8 *p = (u8 *)&g[3];
    s32 i;

    switch (g[3]) {
    case 0:
        break;
    case 1: case 2: case 3: case 5: case 6: case 7:
        if (g[0] & 0x20) {
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                fn_800083E8(1);
                switch (*(s32 *)p) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6:
                    p = (u8 *)g;
                    for (i = 0; i < g[0x54 / 4]; i++, p += 0x170) {
                        if (*(u16 *)(p + 0xA4) & 1) fn_8003C55C(p + 0xA4, 0);
                    }
                    break;
                case 7:
                    p = (u8 *)g;
                    for (i = 0; i < g[0x54 / 4]; i++, p += 0x170) {
                        if (*(u16 *)(p + 0xA4) & 1) fn_8003C55C(p + 0xA4, 2);
                    }
                    break;
                }
                *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
                *(s32 *)(lbl_801A8D78 + 0x44) = 3;
                g[0] = 0;
                g[3] = 0;
                g[8] = 0;
                g[4] = 0;
            }
        } else {
            fn_8000ABE8(0);
        }
        break;
    case 4:
        fn_8000ABE8(1);
        break;
    }
}

extern void fn_80025338(s32);
extern void fn_80022310(s32);
typedef struct { s32 pad[6]; s32 n; s32 pad2; u32 a[1]; } Set80026;

void fn_80025E6C(void) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 v;
    if (g[0] & 0x40) {
        fn_80025338(0);
    }
    fn_80022310(g[3]);
    g[8] = g[8] + 1;
    v = g[3];
    switch (v) {
    case 0: case 1: case 2: case 3:
    case 4: case 5: case 6: case 7:
        g[7] = g[7] + 1;
        break;
    }
}

void fn_80025EE4(void) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    u8 (*bb)[8] = (u8 (*)[8])s->b;
    s32 i, j;
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = -1;
    s->fC = 0;
    s->f10 = -1;
    s->f14 = -1;
    s->f18 = 0;
    s->f1C = 0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 8; j++) {
            s->w[i][j] = 0;
            bb[i * 2][j] = 0;
        }
        for (j = 8; j < 16; j++) {
            s->w[i][j] = 0;
            bb[i * 2 + 1][j - 8] = 0;
        }
    }
    s->f520 = 0;
    s->f524 = NULL;
}

void fn_80025FD0(u8 *arg0, s32 arg1) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    s32 i, j;
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = arg1;
    s->fC = 0;
    s->f10 = -1;
    s->f14 = -1;
    s->f18 = 0;
    s->f1C = 0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 8; j++) {
            s->w[i][j] = 0;
            s->b[i][j] = 0;
        }
        for (j = 8; j < 16; j++) {
            s->w[i][j] = 0;
            s->b[i][j] = 0;
        }
    }
    s->f520 = 0;
    s->f524 = arg0;
    if (s->f524 != NULL) {
        *s->f524 = 0;
    }
}

void fn_800260CC(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    int i, j;
    if (!(s->fC & 8) && (s->fC & 1) && s->f10 >= 0) {
        s->fC |= 8;
        return;
    }
    s->fC = 1;
    s->f10 = arg0;
    s->f14 = -1;
    s->f18 = 0;
    s->f1C = 0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 8; j++) {
            s->w[i][j] = 0;
            s->b[i][j] = 0;
        }
        for (j = 8; j < 16; j++) {
            s->w[i][j] = 0;
            s->b[i][j] = 0;
        }
    }
    s->f520 = 0;
    if (s->f524 != 0) *s->f524 = 0;
}

void fn_800261E8(s32 arg0) {
    extern s32 lbl_801AB6B0[];
    lbl_801AB6B0[3] &= ~arg0;
}

void fn_80026200(s32 arg0) {
    extern s32 lbl_801AB6B0[];
    lbl_801AB6B0[3] ^= arg0;
}

void fn_80026218(u32 arg0) {
    extern Set80026 lbl_801AB6B0;
    extern void fn_80026454();
    Set80026 *s = &lbl_801AB6B0;
    u32 v;
    s32 i, j, n, k;
    fn_80026454(arg0);
    for (i = 0; i < s->n; i++) {
        if (s->a[i] == arg0) goto done;
    }
    s->n++;
    s->a[i] = arg0;
    v = s->a[i];
    n = s->n - 1;
    for (k = 0; k < n; k++) {
        if (s->a[k] > v) {
            for (j = n; j > k; j--) {
                s->a[j] = s->a[j - 1];
            }
            s->a[k] = v;
            break;
        }
    }
done:;
}

void fn_80026370(void) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    Ent80026 *p = ((Ent80026 **)((char *)&lbl_801AAFF8 + 0x668))[s->f8];
    if ((s->fC & 0x40) && p != NULL && s->f14 != p->f21C) {
        s->fC &= ~0x40;
    }
}

#pragma dont_inline on
void fn_800263C0(void) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    Ent80026 *p = ((Ent80026 **)((char *)&lbl_801AAFF8 + 0x668))[s->f8];
    if (s->fC & 0x81) {
        if ((s->fC & 0x20) && (s->fC & 0x40) && s->f10 != p->f230) {
            s->fC &= ~0x40;
        }
        if (!(s->fC & 0x40)) {
            s->f520 = -10;
            if (s->fC & 0x20) {
                s->f10 = p->f230;
            }
            s->f14 = p->f21C;
            s->fC |= 0x40;
        }
    }
}
#pragma dont_inline reset

void fn_80026454(void) {
    extern St80026 lbl_801AB6B0;
    extern void fn_80007108();
    St80026 *s = &lbl_801AB6B0;
    while (s->f520 < 0) {
        s->f520++;
        fn_800072EC();
        fn_80007108();
        fn_80009DF8();
    }
}

void fn_800264A8(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE98;
    St80026 *s = &lbl_801AB6B0;
    if ((s->fC & 0x30) && s->f524 != NULL) {
        s32 off, i;
        u8 c;
        s32 n;
        fn_80008910(1.0f, 0.0f);
        n = (u32)strlen((char *)s->f524) >> 8;
        off = 0;
        i = off;
        while (i < n) {
            c = s->f524[off + 0x100];
            s->f524[off + 0x100] = 0;
            fn_80008924((char *)&lbl_801FDE98, s->f524 + off);
            i++;
            off += 0x100;
            if (i != 0) {
                s->f524[off] = c;
            }
        }
        fn_80008924((char *)&lbl_801FDE98, s->f524 + (i << 8));
        if (arg0 != 0) {
            *s->f524 = 0;
        }
        fn_80008910(0.0f, 0.0f);
    }
}

void fn_80026594(void) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE9C;
    if ((lbl_801AB6B0.fC & 1) && lbl_801AB6B0.f10 >= 0) {
        lbl_801FDE9C = -1;
    } else if (lbl_801AB6B0.fC & 0x80) {
        lbl_801FDE9C = -1;
    } else {
        lbl_801FDE9C = -1;
    }
}

void fn_800265E4(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE9C;
    St80026 *s = &lbl_801AB6B0;
    u32 i;

    if (!(s->fC & 0x40) && lbl_801FDE9C >= 0 && (s->fC & 2) && (s->fC & 4) && arg0 != 0) {
        s->f10 = -1;
        s->fC &= ~0x8F;
        s->f18 = 0;
        s->f1C = 0;
        for (i = 0; i < 256; i++) {
            s->w[0][i] = 0;
        }
    }
}

void fn_80029EA0(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017E038[];
    extern char lbl_8017E050[];
    extern s32 lbl_801FDE9C;
    extern int fn_800ED4AC(char *, char *, ...);
    extern void fn_800EF078(u8 *, char *);
    extern void fn_800EF0E8(u8 *, char *);
    St80026 *s = &lbl_801AB6B0;
    s32 *fl = &s->fC;
    u8 *p;
    s32 ok;
    s32 r;
    s32 a, b, c, d;
    char buf[0x88];
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        a = (s16)(arg2[1] >> 16);
        b = (s16)arg2[1];
        c = (s16)(arg2[2] >> 16);
        d = (s16)arg2[2];
        fn_800263C0();
        if (*fl & 0x30) {
            fn_800ED4AC(buf, lbl_8017E038, a, b, c, d);
            if (s->f520 < 0) {
                s->f520 = 0;
                fn_800EF0E8(s->f524, buf);
                return;
            }
            fn_800EF078(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            s32 i;
            u32 *t = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (t[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                t++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                fn_800ED4AC(buf, lbl_8017E050, a, b, c, d);
            }
        } else {
            fn_80026218((u32)arg2);
        }
    }
}

void fn_8002A064(u8 *arg0, void *arg1, u32 *arg2) {
    extern u8 lbl_801AB6B0[];
    u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    void fn_8002A130(s32 *, s32, u8, u32 *);
    u8 *p;
    s32 ok;
    u8 op;
    s32 *sp18;
    s32 *sp14;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((*(u32 *)(lbl_801AB6B0 + 0xC) & 1) && p != 0 && *(s32 *)(lbl_801AB6B0 + 8) == *(s32 *)(p + 4)
        && ((*(u32 *)(lbl_801AB6B0 + 0xC) & 0x20) || *(s32 *)(p + 0x230) == *(s32 *)(lbl_801AB6B0 + 0x10))) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        op = *arg2 >> 16;
        if ((u8 *)sp18 == p + 0x12C) {
            fn_8002A130(sp14, *sp14, op, arg2);
        }
    }
}

extern s32 fn_800083E8(s32);
extern void fn_80008544(s32, s32, s32);
extern u8 lbl_801AB6B0[];
extern void fn_8002A130(s32 *, s32, u32, u32 *);
void fn_8002A8E4(void) {
    *(s32 *)(lbl_801A8D78 + 0x58) = 0x3E9;
    fn_800083E8(0x800);
}

void fn_8002A918(u8 *arg0) {
    s32 fn_800C5B7C(void *, void *, s32);
    *(void **)(lbl_801A8D78 + 0x860) = arg0;
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), 5);
    *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    *(s32 *)(lbl_801A8D78 + 0x58) = 0x10;
    fn_80008544(0x10, 0x800, 1);
}

void fn_800C5320(f32 *out, s32 x, s32 y);
void fn_8002A980(void *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    extern f32 lbl_80200448;
    extern f32 lbl_8020044C;
    extern f32 lbl_80200450;
    extern f32 lbl_80200454;
    extern f32 lbl_80200458;
    extern f32 lbl_8020045C;
    extern f32 lbl_80200460;
    extern f32 lbl_80200464;
    extern void fn_80008544();
    extern s32 fn_80013858();
    extern void *fn_8004A618();
    extern void fn_80141FCC();
    extern void fn_80141FE4();
    s32 r30;
    s32 r29;
    s32 zero;
    u8 *t;
    f32 one;
    f32 two;
    if (!(*(u32 *)(*(u8 **)((u8 *)arg0 + 0x38) + 0x128) & 0x40)) {
        *(f32 *)(lbl_801A8D78 + 0xF60) = arg1[0];
        *(f32 *)(lbl_801A8D78 + 0xF64) = arg1[1];
        *(f32 *)(lbl_801A8D78 + 0xF68) = arg1[2];
        fn_800C5320((f32 *)(lbl_801A8D78 + 0xF70), arg3 - 0x4000, arg2 + 0x4000);
        *(f32 *)(lbl_801A8D78 + 0x460) = lbl_80200448;
        zero = 0;
        *(s32 *)(lbl_801A8D78 + 0x860) = zero;
        *(s32 *)(lbl_801A8D78 + 0x54) = zero;
        *(s32 *)(lbl_801A8D78 + 0x58) = 2;
        fn_80008544(0x10, 0x800, 1);
        r30 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
        r29 = fn_80013858(0, 0);
        fn_80141FE4(r29, arg1);
        fn_80141FCC(r29, 3, lbl_8020044C, lbl_80200450);
        t = fn_8004A618(r30, r29, 0, 0);
        *(s32 *)(t + 0) = 1;
        *(s16 *)(t + 6) = zero;
        *(f32 *)(t + 8) = lbl_80200454;
        *(f32 *)(t + 0xC) = lbl_80200458;
        one = lbl_8020045C;
        *(f32 *)(t + 0x1C) = one;
        *(f32 *)(t + 0x20) = lbl_80200460;
        *(f32 *)(t + 0x24) = one;
        two = lbl_80200464;
        *(f32 *)(t + 0x28) = two;
        *(f32 *)(t + 0x2C) = two;
        *(f32 *)(t + 0x30) = two;
    }
}

void fn_8002AE2C(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    extern f32 lbl_8020044C;
    extern f32 lbl_80200450;
    extern f32 lbl_80200454;
    extern f32 lbl_80200458;
    extern f32 lbl_80200460;
    extern f32 lbl_80200464;
    extern f32 lbl_80200484;
    extern void fn_80008544();
    extern s32 fn_80013858();
    extern void *fn_8004A618();
    extern void fn_80141FCC();
    extern void fn_80141FE4();
    extern void fn_800C5320(f32 *out, s32 x, s32 y);
    extern u8 *fn_8016BC70(s32, s32, s32);
    s32 r26;
    s32 r27;
    f32 *p;
    f32 *a1;
    f32 *a2;
    u8 *t;
    f32 *t2;
    if (!(*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x128) & 0x40)) {
        a1 = arg1 + 1;
        a2 = arg1 + 2;
        *(f32 *)(lbl_801A8D78 + 0xF60) = arg1[0];
        *(f32 *)(lbl_801A8D78 + 0xF64) = *a1;
        *(f32 *)(lbl_801A8D78 + 0xF68) = *a2;
        p = (f32 *)(lbl_801A8D78 + 0xF70);
        fn_800C5320(p, arg3 + 0x4000, arg2 + 0x4000);
        *(s32 *)(lbl_801A8D78 + 0x860) = 0;
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *(s32 *)(lbl_801A8D78 + 0x58) = 1;
        if (*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x12C) & 0x20000) {
            *(s32 *)(lbl_801A8D78 + 0x58) = 6;
        }
        fn_80008544(0x10, 0x800, 1);
        if (*(u32 *)(arg0 + 0x120) & 0x80000000) {
            t = fn_8016BC70(0, 5, 8);
            if (t != 0) {
                *(f32 *)(t + 0x24) = arg1[0];
                *(f32 *)(t + 0x28) = *a1;
                *(f32 *)(t + 0x2C) = *a2;
                *(f32 *)(t + 0x30) = p[0];
                *(f32 *)(t + 0x34) = p[1];
                *(f32 *)(t + 0x38) = p[2];
                t = *(u8 **)(t + 0x20);
                t[0] = 0xE1;
                t[1] = 1;
            }
        } else {
            r26 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
            r27 = fn_80013858(0, 0);
            fn_80141FE4(r27, arg1);
            fn_80141FCC(r27, 3, lbl_8020044C, lbl_80200450);
            t2 = fn_8004A618(r26, r27, 0, 0);
            *(s32 *)t2 = 1;
            *(s16 *)((u8 *)t2 + 6) = 0;
            t2[2] = lbl_80200454;
            t2[3] = lbl_80200458;
            t2[7] = lbl_80200460;
            t2[8] = lbl_80200484;
            t2[9] = lbl_80200454;
            t2[10] = lbl_80200464;
            t2[11] = lbl_80200464;
            t2[12] = lbl_80200464;
        }
    }
}

void fn_8002AFE0(void) {

}

void fn_8002AFE4(u8 *arg0, s32 arg1) {
    s32 fn_800C5B7C(void *, void *, s32);
    switch (arg1) {
    case 3: case 6: case 10: case 14: case 17: case 20:
        *(void **)(lbl_801A8D78 + 0x860) = 0;
        *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *(s32 *)(lbl_801A8D78 + 0x58) = 3;
        fn_80008544(0x10, 0x800, 1);
        break;
    case 4: case 5: case 7: case 8: case 9: case 11: case 12: case 13:
    case 15: case 16: case 18: case 19:
        break;
    }
}

void fn_8002B078(void) {

}

void fn_8002B2E4(F2B2E4Obj *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 fn_8001A3C4(void *, s32);
    extern s32 fn_800C5B7C(s32, s32, s32);
    extern F2B2E4Fx *fn_800DE850(s32, void *, s32, s32, s32, s16);
    extern char lbl_8019B9AC[];
    extern s16 lbl_8019BACC[][2];
    extern F2B2E4Tbl lbl_8019BCA0[];
    extern F2B2E4Tbl lbl_8019BF28[];
    extern f32 lbl_80200498;
    extern f32 lbl_8020049C;
    s32 h = fn_8001A3C4(lbl_8019B9AC + arg0->cls * 16, 0);
    s32 x = fn_800C5B7C(arg0->f10C, arg0->f108, arg1);
    F2B2E4Fx *r;
    F2B2E4V3 *s;
    f32 k;
    switch (arg1) {
    case 0xE:
    case 0xA:
        r = fn_800DE850(h, arg0, x, 3, 8, lbl_8019BACC[arg0->cls][0]);
        if (r == 0) return;
        s = &lbl_8019BCA0[arg0->cls].a;
        r->p0.x = s->x; r->p0.y = s->y; r->p0.z = s->z;
        s = &lbl_8019BCA0[arg0->cls].b;
        r->p1.x = s->x; r->p1.y = s->y; r->p1.z = s->z;
        s = &lbl_8019BCA0[arg0->cls].c;
        r->p2.x = s->x; r->p2.y = s->y; r->p2.z = s->z;
        break;
    case 0x2D:
    case 0x33:
        r = fn_800DE850(h, arg0, x, 3, 8, lbl_8019BACC[arg0->cls][1]);
        if (r == 0) return;
        s = &lbl_8019BF28[arg0->cls].a;
        r->p0.x = s->x; r->p0.y = s->y; r->p0.z = s->z;
        s = &lbl_8019BF28[arg0->cls].b;
        r->p1.x = s->x; r->p1.y = s->y; r->p1.z = s->z;
        s = &lbl_8019BF28[arg0->cls].c;
        r->p2.x = s->x; r->p2.y = s->y; r->p2.z = s->z;
        break;
    default:
        break;
    }
    k = lbl_80200498;
    r->f28 = k;
    r->f74 = lbl_8020049C;
    r->fc0 = k;
    r->flags |= 0x11;
    r->s106 = arg2;
    r->s108 = arg3;
    r->f114 = arg4;
}

void fn_8002B50C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8017E240[];
    extern u8 lbl_8019BB14[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    extern f32 lbl_80200464;
    extern f32 lbl_8020046C;
    extern f32 lbl_8020047C;
    extern f32 lbl_80200490;
    extern f32 lbl_802004A0;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800E0F10(s32, s32, u8 *, s32, s32, s32);
    u8 *r = fn_800E0F10(9, fn_8001A3C4((s32)lbl_8017E240, 0), arg0, 3, 0x10, 2);
    if (r != NULL) {
        u8 *p;
        f32 *f;
        u8 *e;
        u8 **n;
        *(s32 *)(r + 0x18) = ((s16 *)lbl_8019BB14)[*(s32 *)(arg0 + 0x18)];
        *(f32 *)(r + 0x1C) = lbl_8020047C;
        *(f32 *)(r + 0x20) = lbl_80200464;
        *(s16 *)(r + 0x3C) = (s16)arg2;
        *(s16 *)(r + 0x3E) = (s16)arg3;
        *(s32 *)(r + 0x44) = arg4;
        *(f32 *)(r + 0x4C) = lbl_802004A0;
        *(f32 *)(r + 0x50) = lbl_80200490;
        *(f32 *)(r + 0x54) = lbl_8020046C;
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x2D:
        case 0x33:
            p = lbl_8019BF28 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        n = *(u8 ***)(r + 0x10);
        f = (f32 *)p;
        while ((e = *n) != (u8 *)1) {
            *(s32 *)(e + 0x10) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
            *(f32 *)(e + 0x14) = f[0];
            *(f32 *)(e + 0x18) = f[1];
            *(f32 *)(e + 0x1C) = f[2];
            f += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void fn_8002B688(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8019B120[];
    extern u8 lbl_8019BCA0[];
    extern f32 lbl_80200464;
    extern f32 lbl_80200480;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DB7BC(u8 *, s32, s32, s32, s32);
    u8 *r = fn_800DB7BC(arg0, fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1), 9, 0xC, 6);
    if (r != NULL) {
        u8 *p = lbl_8019B120 + *(s32 *)(arg0 + 0x18) * 4;
        f32 *f;
        r[0x4C] = p[0];
        r[0x4D] = p[1];
        r[0x4E] = p[2];
        r[0x4F] = p[3];
        p = lbl_8019B120 + *(s32 *)(arg0 + 0x18) * 4;
        r[0x50] = p[0];
        r[0x51] = p[1];
        r[0x52] = p[2];
        r[0x53] = p[3];
        f = (f32 *)(lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24 + 0xC);
        *(f32 *)(r + 0x38) = f[0];
        *(f32 *)(r + 0x3C) = f[1];
        *(f32 *)(r + 0x40) = f[2];
        r[0x53] = 0;
        *(f32 *)(r + 0x68) = lbl_80200480;
        *(f32 *)(r + 0x6C) = lbl_80200464;
        *(s16 *)(r + 0x5C) = (s16)arg2;
        *(s16 *)(r + 0x5E) = (s16)arg3;
        *(s32 *)(r + 0x74) = arg4;
    }
}

void fn_8002B7C0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8019B9AC[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    extern f32 lbl_802004A4;
    extern f32 lbl_802004A8;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DFEB0(u8 *, s32, s32, s32, s32);
    u8 *r = fn_800DFEB0(arg0, fn_8001A3C4((s32)(lbl_8019B9AC + *(s32 *)(arg0 + 0x18) * 0x10), 0), 1, 0xC, 5);
    if (r != NULL) {
        s32 id;
        u8 *p;
        f32 *f;
        u8 *e;
        u8 **n;
        *(s16 *)(r + 0x30) = (s16)arg2;
        *(s16 *)(r + 0x32) = (s16)arg3;
        *(s32 *)(r + 0x38) = arg4;
        *(f32 *)(r + 0x40) = lbl_802004A4;
        *(f32 *)(r + 0x44) = lbl_802004A8;
        id = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x2D:
        case 0x33:
            p = lbl_8019BF28 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        n = *(u8 ***)(r + 0x10);
        f = (f32 *)p;
        while ((e = *n) != (u8 *)1) {
            *(s32 *)(e + 0x10) = id;
            *(f32 *)(e + 0x14) = f[0];
            *(f32 *)(e + 0x18) = f[1];
            *(f32 *)(e + 0x1C) = f[2];
            f += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void fn_8002B90C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u8 lbl_8019BB38[];
    extern u8 lbl_8019BBEC[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    extern f32 lbl_802004A4;
    s32 fn_800C5B7C(s32, s32, s32);
    u8 *fn_800E2374(u8 *, s32, s32, s32);
    u8 *fn_8016BC70(s32, s32, s32);
    s32 fn_801706E8(u8 *, s32);
    s32 pad[2];
    s16 *e;
    u8 *r;
    u8 *p;
    if (*(u32 *)(arg0 + 0x818) & 8) {
        e = (s16 *)(lbl_8019BBEC + *(s32 *)(arg0 + 0x18) * 10);
    } else {
        e = (s16 *)(lbl_8019BB38 + *(s32 *)(arg0 + 0x18) * 10);
    }
    r = fn_800E2374(arg0, 0, e[1], e[2]);
    if (r != NULL) {
        *(s32 *)(r + 0x14) = fn_800C5B7C(*(s32 *)(arg0 + 0x10C), *(s32 *)(arg0 + 0x108), arg1);
        if (e[0] == 0) {
            *(s32 *)r = 0x10008;
        } else {
            *(s32 *)r = 0x20008;
        }
        *(s32 *)(r + 0x48) = 5;
        *(s16 *)(r + 0x56) = arg2;
        *(s16 *)(r + 0x58) = arg3;
        *(f32 *)(r + 0x4C) = lbl_802004A4;
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x2D:
        case 0x33:
            p = lbl_8019BF28 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        *(f32 *)(r + 0x18) = *(f32 *)(p + 0xC);
        *(f32 *)(r + 0x1C) = *(f32 *)(p + 0x10);
        *(f32 *)(r + 0x20) = *(f32 *)(p + 0x14);
        {
            s16 a = e[3];
            if (a != 0) {
                u8 *q = fn_8016BC70(0, a, e[4]);
                *(u8 **)(r + 0x5C) = q;
                if (q != NULL) {
                    *(s32 *)(r + 0x60) = fn_801706E8(*(u8 **)(r + 0x5C), 0);
                    *(u32 *)r |= 0x40000;
                }
            }
        }
    }
}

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
    case 0xF8:
        break;
    }
    return 0;
}

void fn_80036C2C(char *arg0, s32 arg1);
s32 fn_8002BD0C(S8002BD0C *p, u32 arg) {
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
    }
    return 0;
}

void fn_8002D4B8(u8 *arg0) {
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801AA6A0[];
    extern u16 fn_8003A930(void *, s32);
    extern void fn_8002D6C8(void *, s32);
    extern void fn_8002D7B8(void *);
    u8 *p = arg0 + 0x140;
    s32 cnt = 0;
    s32 idx = *(s32 *)(arg0 + 0x140);
    u8 *e = lbl_801A8C74 + (idx << 6);
    s32 k1 = *(s32 *)(e + 0x24) & 0xF0F7F;
    s32 k2 = *(s32 *)(e + 0x28) & 0xF0F7F;
    s32 m1, m2, m3, m4;
    s32 r4;
    u32 b;
    u32 a;

    a = fn_8003A930(lbl_801AA6A0 + (idx << 4) + 0x914, k1);
    b = fn_8003A930(lbl_801AA6A0 + (*(s32 *)p << 4) + 0x914, k2);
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

extern void fn_8002DBD0(s32 *, s32);
extern void fn_8002DCC0(void *);
extern void *memset(void *, int, u32);
void fn_8002DACC(void *arg0) {
    s32 temp_r3;
    s32 var_r30;
    u8 *temp_r29;
    u8 *temp_r31;
    s32 cnt;

    temp_r31 = (u8 *)arg0 + 0x140;
    var_r30 = 0;
    cnt = *(s32 *)((u8 *)arg0 + 0x1B8);
    temp_r29 = ((u8 **)((u8 *)arg0 + 8))[*(s32 *)((u8 *)arg0 + 0x140)];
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

s32 fn_8002E1D0(u8 *arg0, s32 *arg1) {
    extern s32 fn_8003DED8(void *);
    extern void fn_8002EE2C(void *, void *);
    extern u8 *lbl_801FF530;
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
    fn_8002EE2C(arg0, arg1);
    return 0;
}

extern s32 lbl_801FF530;
extern void fn_8002F7E4(u8 *, s32);
extern void fn_8004A0F4(u8 *, s32);
extern s32 fn_8002E64C(u8 *);
extern s32 fn_8002F634(u8 *);
extern s32 fn_80023F88(s32, u8 *);
s32 fn_8002E5A8(u8 *arg0) {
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

extern s32 fn_8002F7A4(u8 *);
s32 fn_8002E8A4(u8 *arg0) {
    s32 r = 1;
    if (*(s32 *)(arg0 + 0xE0) != 0) {
        *(s32 *)(arg0 + 0xE0) = *(s32 *)(arg0 + 0xE0) - 1;
        return 1;
    }
    switch (*(s32 *)(arg0 + 0xD0)) {
    case 0:
        if (fn_8002E64C(arg0) != 0) {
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

s32 fn_800ED4AC(char *s, const char *fmt, ...);
char *fn_8002EA9C(void *arg0, s32 arg1) {
    extern char lbl_801ABBD8[];
    extern char lbl_8017E350[];
    extern char lbl_801FDF88[];
    char *buf = lbl_801ABBD8;
    char *fmts = lbl_8017E350;
    s32 frames, secs, hours;
    switch (arg1) {
    case 3:
    case 0:
        frames = *(s32 *)((char *)arg0 + 0xF0);
        secs = frames / 60;
        hours = secs / 60;
        fn_800ED4AC(buf, fmts + 0xC0, hours, secs - hours * 60, (frames - secs * 60) * 100 / 60);
        break;
    case 1:
        fn_800ED4AC(buf, lbl_801FDF88, *(s32 *)((char *)arg0 + 0xE8));
        break;
    case 2:
        if (*(s32 *)((char *)arg0 + 0xEC) > 1) {
            fn_800ED4AC(buf, fmts + 0xD0);
        } else {
            fn_800ED4AC(buf, fmts + 0xDC);
        }
        break;
    }
    return buf;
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

extern u8 lbl_801788C8[];
extern f32 lbl_802004F4;
extern f32 lbl_802004F8;
extern s32 fn_8003E2E0(void *);
s32 fn_8002F634(u8 *o) {
    u8 *t;
    u8 *tbl = lbl_801788C8;
    u8 *q;
    int i;
    t = *(u8 **)(o + 0x78); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    t = *(u8 **)(o + 0x7c); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    t = *(u8 **)(o + 0x80); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    if (fn_8003E2E0(o + 0xFC) != 0) {
        f32 b = lbl_802004F8;
        f32 a = lbl_802004F4;
        s32 *ip = (s32 *)(tbl + 0x19c);
        q = o;
        for (i = 0; i < 3; i++) {
            TblEnt8C *e;
            t = *(u8 **)(q + 0x6c);
            q += 4;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(s16 *)(t + 0xE0) = e->a;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(u8 *)(t + 0xE8) = e->b;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(u8 *)(t + 0xE9) = e->c;
            e = (TblEnt8C *)(tbl + *ip++ * 4);
            *(u8 *)(t + 0xEA) = e->d;
            *(s32 *)(t + 0x5C) = -0x80;
            *(s32 *)(t + 0x60) = -1;
            *(f32 *)(t + 0xF0) = a;
            *(f32 *)(t + 0xF4) = b;
            *(s32 *)(t + 0x38) = 0x12;
            *(s32 *)(t + 0x28) = 0x12;
            *(u32 *)(t + 8) |= 0x14;
            *(u32 *)(t + 4) &= 0xFFFEFFFF;
        }
    }
    *(s32 *)(o + 0xE0) = 0x12;
    *(s32 *)(lbl_801A8D78 + 0x60) = 6;
    fn_800083E8(0x10000);
    return 0;
}

extern s32 lbl_801FF530;
extern void fn_8002F7E4(u8 *, s32);
extern void fn_8004A0F4(u8 *, s32);
extern s32 fn_8002E64C(u8 *);
s32 fn_8002F7A4(u8 *arg0) {
    *(s32 *)(arg0 + 0xE0) = 0x32;
    *(s32 *)(lbl_801A8D78 + 0x60) = 7;
    fn_800083E8(0x10000);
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

void fn_8002FC40(s32 *arg0) {
    extern void fn_80008924(void *, ...);
    extern char lbl_8017E460[];
    extern char lbl_8017E490[];
    fn_80008924(lbl_8017E460, arg0[0], arg0[1], arg0[2], arg0[3], arg0[4], arg0[4] / 60, (arg0[4] % 60) * 100 / 60);
    fn_80008924(lbl_8017E490, arg0[5], arg0[6], arg0[7], arg0[8], arg0[9], arg0[10], arg0[11], arg0[12]);
}

s32 fn_8002FD08(s32 *arg0) {
    extern s32 fn_80030608(void *, s32);
    extern void fn_8002FEE0(void *, s32);
    s32 r = -1;
    switch (arg0[2]) {
    case 3:
    case 4:
        r = fn_80030608(arg0, 0);
        if (r >= 0) {
            return r;
        }
        break;
    case 5:
        fn_8002FEE0(arg0, 0);
        break;
    case 6:
        fn_80030608(arg0, 1);
        break;
    }
    return r;
}

s32 fn_8003FFA8(s32 arg0);
s32 fn_8003FFD4(void);
s32 fn_8003FFD4();
void fn_8002FD90(u32 *arg0, u8 *arg1) {
    fn_8003FFA8(0);
    if (*arg0 & 0x1800) {
        fn_8003FFA8(-1);
        return;
    }
    if (fn_8003FFD4(0) != 0) {
        fn_8003FFA8(-1);
        return;
    }
    if (*(u32 *)(arg1 + 0x124) & 8) {
        if (*(u32 *)(*(u8 **)(arg1 + 0x38) + 0x120) & 0x04000000) {
            fn_8003FFA8(1);
        }
        if ((*(u32 *)(arg1 + 0x124) & 0x40) && !(*(u32 *)(arg1 + 0x134) & 0x02000000) && *(s16 *)(arg1 + 0x7D6) < 0) {
            if (*(u32 *)(arg1 + 0x20) & 0xF0) {
                fn_8003FFA8(0x101);
            } else {
                fn_8003FFA8(1);
            }
        }
        if (*(u32 *)(arg1 + 0x12C) & 0x2000) {
            if (*(u32 *)(arg1 + 0x20) & 0xF0) {
                fn_8003FFA8(0x201);
            } else {
                fn_8003FFA8(1);
            }
            if ((*(u32 *)(arg1 + 0x124) & 0x40) && !(*(u32 *)(arg1 + 0x134) & 0x02000000) && *(s16 *)(arg1 + 0x7D6) < 0) {
                if (*(u32 *)(arg1 + 0x20) & 0xF0) {
                    fn_8003FFA8(0x301);
                } else {
                    fn_8003FFA8(1);
                }
            }
        }
    }
    fn_8003FFA8(-1);
}

s32 fn_80030AFC(u8 *arg0) {
    s32 fn_80159278();
    s32 pad[2];
    u8 *p1 = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    u8 *p2 = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    u8 *a = *(u8 **)(p1 + 0x2C);
    u8 *b = *(u8 **)(p2 + 0x2C);
    if (*(s32 *)(arg0 + 0x18) < 0) {
        s32 f = *(s32 *)arg0;
        if (f & 0x80000) {
            if (fn_80159278() & 0x100) {
                (*(s32 *)(p1 + 0x24))++;
            } else {
                (*(s32 *)(p2 + 0x24))++;
            }
        } else if (f & 0x40000) {
            if (*(s32 *)(a + 0x3C) != 0) {
                (*(s32 *)(p2 + 0x24))++;
            } else if (*(s32 *)(b + 0x3C) != 0) {
                (*(s32 *)(p1 + 0x24))++;
            } else if (*(u16 *)a & 4) {
                (*(s32 *)(p2 + 0x24))++;
            } else {
                (*(s32 *)(p1 + 0x24))++;
            }
        } else if (f & 0x20000) {
            (*(s32 *)(p2 + 0x24))++;
        } else {
            (*(s32 *)(p1 + 0x24))++;
        }
    } else {
        (*(s32 *)(p1 + 0x24))++;
        (*(s32 *)(p2 + 0x24))++;
    }
    return 0;
}

void fn_80030C34(s32 *arg0) {
    M2C_UNK fn_80041418(M2C_UNK, M2C_UNK);
    s32 temp_r3;
    s32 var_r4;

    temp_r3 = *arg0;
    if (temp_r3 & 0x30000) {
        var_r4 = 0;
        if ((temp_r3 & 0x10000) && (temp_r3 & 0x200)) {
            var_r4 = 1;
        }
        if ((temp_r3 & 0x20000) && (temp_r3 & 0x400)) {
            var_r4 = 1;
        }
        if (temp_r3 & 0x800) {
            if (var_r4 != 0) {
                fn_80041418(0xA, 0);
                return;
            }
            fn_80041418(-0xA, 0);
            return;
        }
        if (temp_r3 & 0x1000) {
            if (var_r4 != 0) {
                fn_80041418(0xA, 0);
                return;
            }
            fn_80041418(-0xA, 0);
            return;
        }
        if (temp_r3 & 0x2000) {
            if (var_r4 != 0) {
                fn_80041418(0xF, 0);
                return;
            }
            fn_80041418(-0xA, 0);
            return;
        }
        if (var_r4 != 0) {
            fn_80041418(0xA, 0);
            return;
        }
        fn_80041418(-0xA, 0);
    }
}

void fn_80030D3C(u8 *arg0, u8 *arg1) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 n;
    s16 *p;
    s16 v;
    p = (s16 *)(g + *(s32 *)(arg1 + 4) * 0x170 + 0xA4);
    n = *(s32 *)(arg0 + 0x10);
    if (lbl_801AAFF8.f10 != 5 && lbl_801AAFF8.f10 != 8 && lbl_801AAFF8.f10 != 9) {
        return;
    }
    if (n < 0) {
        n = 0;
    }
    p[0x17] = *(s32 *)(arg1 + 0x240);
    v = p[0x17];
    if (v >= *(s32 *)(arg1 + 0x250) || v < 0) {
        p[0x17] = *(s32 *)(arg1 + 0x250) - 1;
    }
    if (n > 0xE10 || n < 0) {
        n = 0xE10;
    }
    p[0x17] = p[0x17] - *(s32 *)(arg1 + 0x250) * n / 3600 / 2;
    if (p[0x17] < 0) {
        p[0x17] = 0;
    }
    if (*(s32 *)(arg1 + 0x20) / 16 == 3 || (*(u32 *)(arg1 + 0x134) & 0x8000)) {
        p[0x18] = 0;
        p[0x19] = 0;
        return;
    }
    p[0x18] = *(s32 *)(arg1 + 0x20);
    p[0x19] = *(s32 *)(arg1 + 0x260);
}

s32 fn_80030E54(u32 *arg0, s32 arg1) {
    extern void fn_80030C34(void);
    s32 *a = *(s32 **)((u8 *)&lbl_801AAFF8 + 0x668);
    s32 *b = *(s32 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    if (*arg0 & 0x200) {
        b[9] += 1;
        if (a[0x240 / 4] == 0) {
            *arg0 |= 0x2000;
        }
        if (b[0] & 0x20) {
            *arg0 |= 0x1000;
        }
    }
    if (*arg0 & 0x400) {
        a[9] += 1;
        if (b[0x240 / 4] == 0) {
            *arg0 |= 0x2000;
        }
        if (a[0] & 0x20) {
            *arg0 |= 0x1000;
        }
    }
    fn_80030C34();
    return 0;
}

    extern void fn_80024AA0();
s32 fn_80030F18(u32 *arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *a = *(u8 **)(g + 0x668);
    u8 *b = *(u8 **)(g + 0x66C);
    if (*arg0 & 0x20) {
        s32 *p = *(s32 **)(a + 0x2C);
        p[0x58 / 4] = p[0x58 / 4] - p[0x5C / 4];
        p[0x5C / 4] = 0;
    }
    if (*arg0 & 0x40) {
        s32 *p = *(s32 **)(b + 0x2C);
        p[0x58 / 4] = p[0x58 / 4] - p[0x5C / 4];
        p[0x5C / 4] = 0;
    }
    fn_80024AA0(0);
    return 0;
}

s32 fn_80030FA0(s32 *arg0) {
    u8 *a = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    u8 *b = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    if (arg0[6] >= 0) {
        arg0[6] = arg0[6] + 1;
    }
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x70) = arg0[6];
    if (lbl_801AAFF8.f10 == 8 || lbl_801AAFF8.f10 == 9) {
        u8 *x = (u8 *)&lbl_801AAFF8 + 0xA4;
        u8 *y = (u8 *)&lbl_801AAFF8 + 0x214;
        if (arg0[6] >= 0) {
            *(s32 *)(x + 0x60) = *(s32 *)(a + 0x24);
            *(s32 *)(y + 0x60) = *(s32 *)(b + 0x24);
        }
    }
    if (arg0[6] < 0) {
        arg0[9] = 3;
    } else {
        arg0[9] = 2;
    }
    arg0[2] = 1;
    return 0;
}

void fn_80031044(s32 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, s32 arg4) {
    s32 temp_r3;

    if (lbl_801AAFF8.f10 != 7) {
        if (fn_800248B4() != 0) {
            *(s32 *)(arg1 + 0x58) = *(s32 *)(arg1 + 0x58) - *(s32 *)(arg1 + 0x5C);
        }
        *(s32 *)(arg1 + 0x5C) = 0;
        if (arg4 == 0) {
            *(s32 *)(arg1 + 0x3C) = *(s32 *)(arg1 + 0x3C) + 1;
            temp_r3 = *(s32 *)(arg1 + 0x3C);
            if (temp_r3 > *(s32 *)(arg1 + 0x38)) {
                *(s32 *)(arg1 + 0x38) = temp_r3;
            }
        } else {
            if (*(s32 *)(arg2 + 0x24) == 0) {
                *(s32 *)(arg1 + 0x50) = *(s32 *)(arg1 + 0x50) + 1;
            }
            *(s32 *)(arg1 + 0x44) = *(s32 *)(arg1 + 0x44) + 1;
            if (lbl_801AAFF8.f10 == 2 && *(s32 *)(arg3 + 0x18) == 7) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 2;
            }
            if ((lbl_801AAFF8.f10 == 2 || (u32)(lbl_801AAFF8.f10 - 5) <= 1U) && *(s32 *)(arg3 + 0x18) == 4) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 4;
            }
            if (lbl_801AAFF8.f10 == 2 && *(s32 *)(arg3 + 0x18) == 9) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 8;
            }
            if (lbl_801AAFF8.f10 == 5 && *(s32 *)(arg3 + 0x18) == 0xF) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x10;
            }
        }
        {
            s32 temp_r5 = *(s32 *)(arg1 + 0x48);
            *(s32 *)(arg1 + 0x48) = temp_r5 + 1;
        }
        fn_80021F70((s32 *)arg1, arg4);
        fn_80024BF0((u16 *)arg1, 1);
        if (!(*arg0 & 0x40000)) {
            fn_800410A0(0);
            return;
        }
        fn_80041014(0);
    }
}

void fn_80031208(s32 a, u8 *arg1, s32 b, s32 arg3) {
    extern s32 fn_800248B4();
    extern void fn_8003C42C(u8 *, s32);
    extern void fn_800410A0(s32);
    extern void fn_80022048(u8 *, s32);
    s32 *st = &lbl_801AAFF8.f10;
    if (*st != 7) {
        if (fn_800248B4() != 0) {
            *(s32 *)(arg1 + 0x58) = *(s32 *)(arg1 + 0x58) - *(s32 *)(arg1 + 0x5C);
        }
        *(s32 *)(arg1 + 0x5C) = 0;
        if (arg3 == 0) {
            if (*st == 2) {
                fn_8003C42C(arg1, 0);
            }
            *(s32 *)(arg1 + 0x3C) = 0;
        } else if (*st == 2 || *st == 6 || *st == 9) {
            if (fn_800248B4() != 0) {
                fn_800410A0(0);
            } else {
                fn_8003C42C(arg1, 0);
            }
        }
        fn_80022048(arg1, arg3);
    }
}

s32 fn_800312F8(u8 *arg0) {
    extern void fn_80030D3C();
    extern void fn_80031044();
    extern void fn_80031208();
    s32 sp8[2];
    s32 flag;
    u8 *a = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    u8 *b = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    s32 ea = *(s32 *)(a + 0x2C);
    s32 eb = *(s32 *)(b + 0x2C);
    s32 av, bv, t;

    if (*(u32 *)arg0 & 0x200) {
        fn_80030D3C(arg0, a, 0);
    }
    if (*(u32 *)arg0 & 0x400) {
        fn_80030D3C(arg0, b, 0);
    }
    if (*(u32 *)arg0 & 0x40000) {
        flag = 0;
    } else {
        flag = 1;
    }
    av = *(s32 *)(a + 0x24);
    t = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58);
    if (av >= t && *(s32 *)(b + 0x24) >= t) {
        bv = *(s32 *)(b + 0x24);
        if (bv <= av) {
            if (av <= bv) {
                *(s32 *)(arg0 + 0x18) = -1;
                goto end;
            }
            goto second;
        }
        goto first;
    }
    if (*(s32 *)(b + 0x24) >= t) {
first:
        *(u32 *)arg0 |= 0x4000;
        if (*(u32 *)arg0 & 0x20) {
            fn_80031044(arg0, ea, a, b, flag);
        }
        if (*(u32 *)arg0 & 0x40) {
            fn_80031208(arg0, eb, b, flag);
        }
        *(s32 *)(arg0 + 8) = 9;
        return 1;
    }
    if (av >= t) {
second:
        *(u32 *)arg0 |= 0x8000;
        if (*(u32 *)arg0 & 0x40) {
            fn_80031044(arg0, eb, b, a, flag);
        }
        if (*(u32 *)arg0 & 0x20) {
            fn_80031208(arg0, ea, a, flag);
        }
        *(s32 *)(arg0 + 8) = 9;
        return 1;
    }
end:
    *(s32 *)(arg0 + 8) = 8;
    return 0;
}

extern void fn_80024AA0(s32);
extern void fn_8003C42C(s32, s32);
s32 fn_800314B0(s32 *arg0, s32 arg1) {
    s32 pad[2];
    s32 r;
    s32 a, b;
    r = 0;
    a = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x2C);
    b = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C) + 0x2C);
    if (lbl_801AAFF8.f10 == 7) {
        return 0;
    }
    if (lbl_801AAFF8.f10 == 2 && fn_800248B4() != 0) {
        return 0;
    }
    fn_80024AA0(0);
    if (!(*arg0 & 0x40000)) {
        switch (arg1) {
        case 0:
            if (*arg0 & 0x40) {
                if (lbl_801AAFF8.f10 != 2 && lbl_801AAFF8.f10 != 6 && lbl_801AAFF8.f10 != 9) {
                    fn_8003C42C(b, 0);
                }
                r = 1;
            }
            break;
        case 1:
            if (*arg0 & 0x20) {
                if (lbl_801AAFF8.f10 != 2 && lbl_801AAFF8.f10 != 6 && lbl_801AAFF8.f10 != 9) {
                    fn_8003C42C(a, 0);
                }
                r = 1;
            }
            break;
        }
    }
    if (*arg0 & 0x30000) {
        return r;
    }
    return 0;
}

void fn_800315DC(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f64 lbl_80200540;
    extern f64 lbl_80200548;
    extern f32 lbl_80200550;
    extern f32 lbl_80200554;
    extern f32 lbl_80200558;
    s32 idx;
    s32 s;
    s32 b = *(s16 *)(arg0 + 0x144);
    s32 a = *(s32 *)(arg0 + 0x280);
    f32 c;
    s = a >> 31;
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    idx = (((u16)((s ^ a) - s) * 6 / 8 + 0x2000) * (0x41 - b)) / 64;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    idx = (idx + 2) >> 2;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    *(f32 *)(arg1 + 0x1BC) = lbl_80200540 * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    *(f32 *)(arg1 + 0x1C8) = lbl_80200548 * -lbl_801FF46C[idx & 0x3FFF];
    if ((*(u32 *)(arg0 + 0x20) & 0xF0) && (*(u32 *)(arg0 + 0x12C) & 0x480000)) {
        *(f32 *)(arg1 + 0x1BC) = lbl_80200550 * *(f32 *)(arg1 + 0x1BC) * lbl_80200554;
    }
    c = lbl_80200558;
    *(f32 *)(arg1 + 0x1BC) = (c * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = (c * *(f32 *)(arg1 + 0x1C8)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
}

void fn_80031718(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f32 lbl_80200558;
    extern f64 lbl_80200568;
    s32 a = *(s32 *)(arg0 + 0x280);
    s32 b = *(s16 *)(arg0 + 0x144);
    s32 s = a >> 31;
    s32 idx;
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    idx = (((s32)(u16)((s ^ a) - s) / 2 + 0x4000) * (0x41 - b)) / 64;
    idx = (idx + 2) >> 2;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    *(f32 *)(arg1 + 0x1BC) = lbl_80200568 * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    *(f32 *)(arg1 + 0x1BC) = (lbl_80200558 * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = lbl_80200534;
}

void fn_800317D8(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f32 lbl_80200558;
    extern f64 lbl_80200570;
    extern f64 lbl_80200578;
    s32 a = *(s32 *)(arg0 + 0x280);
    s32 idx;
    f32 c;
    f64 k;
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    idx = (((u16)((a ^ (a >> 31)) - (a >> 31))) / 4 + 0x3002) >> 2;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    *(f32 *)(arg1 + 0x1BC) = lbl_80200570 * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    k = lbl_80200578;
    *(f32 *)(arg1 + 0x1C8) = k * -lbl_801FF46C[idx & 0x3FFF];
    if (*(u32 *)(arg0 + 0x20) & 0xF0) {
        *(f32 *)(arg1 + 0x1C8) = *(f32 *)(arg1 + 0x1C8) - k;
    }
    c = lbl_80200558;
    *(f32 *)(arg1 + 0x1BC) = (c * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = (c * *(f32 *)(arg1 + 0x1C8)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
}

void fn_800318E4(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f32 lbl_80200558;
    extern f64 lbl_80200570;
    s32 a = *(s32 *)(arg0 + 0x280);
    s32 idx;
    f32 c;
    f64 k;
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    idx = (((u16)((a ^ (a >> 31)) - (a >> 31))) / 4 + 2) >> 2;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    k = lbl_80200570;
    *(f32 *)(arg1 + 0x1BC) = k * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    *(f32 *)(arg1 + 0x1C8) = k * -lbl_801FF46C[idx & 0x3FFF];
    c = lbl_80200558;
    *(f32 *)(arg1 + 0x1BC) = (c * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = (c * *(f32 *)(arg1 + 0x1C8)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
}

extern int abs(int);
s32 fn_800319D0(void *arg0, void *arg1) {
    s32 flags = *(s32 *)((u8 *)arg1 + 0x130) & 0xB0000000;
    s32 target = *(s32 *)((u8 *)arg1 + 0x190);
    s32 sum;
    s16 d;

    if (*(s32 *)((u8 *)arg0 + 0x280) == 0) {
        sum = *(s32 *)((u8 *)arg0 + 0x190) + *(s32 *)((u8 *)arg0 + 0x19C);
    } else {
        s32 base = *(s32 *)((u8 *)arg0 + 0x190);
        sum = base + *(s32 *)((u8 *)arg0 + 0x278);
        if (*(s32 *)((u8 *)arg1 + 0x124) & 0x400000) {
            if (__abs((s16)(target - sum - 0x8000)) < 0x4000) {
                s32 b = *(s32 *)((u8 *)arg0 + 0x19C);
                if (__abs(b) > 0x4000) {
                    sum = base + b;
                    flags |= 0x800000;
                }
            }
        } else {
            if (__abs((s16)(target - sum - 0x8000)) > 0x4000) {
                s32 b = *(s32 *)((u8 *)arg0 + 0x19C);
                if (__abs(b) > 0x4000) {
                    sum = base + b;
                }
            }
        }
    }
    d = target - sum - 0x8000;
    if (d < 0) {
        flags |= 4;
    } else {
        flags |= 8;
    }
    if (__abs(d) < 0x1555) {
        flags |= 1;
    } else if (__abs(d) > 0x4E38) {
        flags |= 2;
    }
    return flags;
}

s32 fn_80031AF4(Unk31AF4A *arg0, Unk31AF4B *arg1) {
    u32 temp_r5 = arg1->f130;
    s32 var_r6 = 0x80;
    u32 temp_r3;
    u32 temp_r7 = arg0->f12C;
    if ((temp_r5 & 0x20000000) || (!(arg1->f124 & 0x20000000) && (temp_r5 & 0x10000000))) {
        var_r6 = 0x99;
        arg1->f130 |= 0x08000000;
    }
    if (arg1->f120 & 0x80000000) {
        if (arg1->f270 != 0) {
            var_r6 = (var_r6 * 0x99) / 128;
            arg1->f130 |= 0x08000000;
        } else if (arg1->f26C != 0) {
            var_r6 = (var_r6 * 0x99) / 128;
            arg1->f130 |= 0x08000000;
        } else {
            var_r6 = (var_r6 << 7) / 128;
        }
    }
    temp_r3 = arg1->f120;
    if ((temp_r3 & 0x20) && (temp_r7 & 0x40) && !(temp_r3 & 0x10)) {
        return (var_r6 << 8) / 128;
    }
    if (arg1->f130 & 2) {
        return (var_r6 * 0x99) / 128;
    }
    if (temp_r3 & 8) {
        return (var_r6 * 0x99) / 128;
    }
    if (temp_r3 == 0x402) {
        return (var_r6 * 0x99) / 128;
    }
    return var_r6;
}

s32 fn_80031C14(u8 *arg0, u8 *arg1) {
    u32 a;
    u32 b;
    if (*(s32 *)(arg0 + 0x284) == 0) {
        return 0;
    }
    if (*(s32 *)(arg0 + 0x13C) == -1) {
        return 0;
    }
    if (*(u32 *)(arg0 + 0x818) & 0x800000) {
        if (*(u32 *)(arg0 + 0x7D8) & 0x8000) {
            return 0;
        }
        if ((*(u32 *)(arg1 + 0x120) & 0x10008000) && *(s32 *)(arg1 + 0x238) <= *(s32 *)(arg1 + 0x218)) {
            return 0;
        }
    }
    if (*(s32 *)(arg1 + 0x140) == -1) {
        return 0;
    }
    if (*(u32 *)(arg1 + 0x128) & 4) {
        return 0;
    }
    a = *(u32 *)(arg0 + 0x12C);
    b = *(u32 *)(arg1 + 0x120);
    if ((a & 0x2000000) && (*(u32 *)(arg1 + 0x124) & 0x80000000)) {
        return 0;
    }
    if (a & 0x80) {
        if ((b & 0x20) && !(b & 0x10)) {
            return 0;
        }
    } else if (a & 0x40) {
        if (b & 0x4000) {
            return 0;
        }
    } else if (a & 0x100) {
        if (b & 0x10) {
            return 0;
        }
        if (b & 0x20) {
            return 0;
        }
    }
    return 1;
}

s32 fn_80031D3C(char *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    void fn_80103888(char *, f32 *, f32 *);
    extern f32 lbl_80200580;
    f32 k = lbl_80200580;
    s32 i;
    s32 off = 0;
    s32 ret = -1;
    for (i = 0; i < 0x14; i++, off += 0x40) {
        char *e = *(char **)(arg0 + 0x148);
        u32 *slot;
        char *a;
        char *b;
        char *ent;
        s32 v;
        s32 idx;
        s16 *p;
        f32 *q;
        f32 sp18[3];
        slot = (u32 *)(*(char **)((char *)e + 0x3C) + off);
        if (!(*slot & 3)) continue;
        a = *(char **)(arg0 + 0x10C);
        b = *(char **)(arg0 + 0x108);
        if (*(u32 *)a & 4) {
            arg3[2] = arg3[2] * k;
            p = *(s16 **)(*(char **)(arg0 + 0x10C) + 0x28);
        } else {
            p = *(s16 **)(a + 0x24);
        }
        if (arg2 < *p) {
            v = p[1 + arg2];
        } else {
            v = arg2;
        }
        p = *(s16 **)(b + 0x24);
        if (p == 0) {
            idx = -1;
        } else if (*p <= 0) {
            idx = -1;
        } else if (v >= *p) {
            idx = -1;
        } else {
            idx = v;
        }
        if (idx < 0) continue;
        if (arg1 != 0) {
            *slot = 0x1004;
        } else {
            *slot = 8;
        }
        *(void **)((char *)slot + 4) = lbl_801A8D78;
        q = (f32 *)((char *)slot + 0x30);
        *(s32 *)((char *)slot + 0xC) = 0;
        ((f32 *)slot)[4] = arg3[0];
        ((f32 *)slot)[5] = arg3[1];
        ((f32 *)slot)[6] = arg3[2];
        sp18[0] = arg3[0];
        sp18[1] = arg3[1];
        sp18[2] = arg3[2];
        ent = *(char **)(b + 0x38) + idx * 0xB4;
        fn_80103888(*(char **)(ent + 0xA8) + 0x44, sp18, q);
        ret = arg2;
        ((f32 *)slot)[8] = q[0];
        ((f32 *)slot)[9] = q[1];
        ((f32 *)slot)[10] = q[2];
        ((f32 *)slot)[11] = arg3[3];
        ((s32 *)slot)[2] = arg2;
        break;
    }
    return ret;
}

s32 fn_800321F8(u8 *obj, s32 id) {
    s32 off;
    s32 i;
    i = 0;
    off = 0;
    for (; i < 20; i++) {
        u8 *e = *(u8 **)(*(u8 **)(obj + 0x148) + 0x3c) + off;
        if ((*(u32 *)e & 3) == 0 && *(s32 *)(e + 8) == id) {
            return 1;
        }
        off += 0x40;
    }
    return 0;
}

void fn_80032314(u8 *arg0) {
    extern void fn_80103888(void *, f32 *, f32 *);
    u8 *e;
    f32 *py;
    f32 *pz;
    s32 i;
    u8 *obj;
    s16 *tbl;
    s32 idx;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 sp0c[3];
    s32 v;
    s16 *p;
    s16 n;
    f32 t;

    obj = *(u8 **)(arg0 + 0x108);
    if (**(u32 **)(arg0 + 0x10C) & 4) {
        tbl = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x28);
    } else {
        tbl = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x24);
    }
    for (i = 0; i < 20; i++) {
        e = *(u8 **)(*(u8 **)(arg0 + 0x148) + 0x3C) + i * 0x40;
        if ((*(u32 *)e & 3) == 0) {
            s32 k = *(s32 *)(e + 8);
            if (k < tbl[0]) {
                v = tbl[k + 1];
            } else {
                v = k;
            }
            p = *(s16 **)(obj + 0x24);
            if (p == NULL) {
                idx = -1;
            } else {
                n = *p;
                if (n <= 0) {
                    idx = -1;
                } else if (v >= n) {
                    idx = -1;
                } else {
                    idx = v;
                }
            }
            if (idx >= 0) {
                py = (f32 *)(e + 0x34);
                pz = (f32 *)(e + 0x38);
                *(f32 *)(e + 0x20) = *(f32 *)(e + 0x30);
                *(f32 *)(e + 0x24) = *py;
                *(f32 *)(e + 0x28) = *pz;
                sp30[0] = *(f32 *)(e + 0x10);
                sp30[1] = *(f32 *)(e + 0x14);
                sp30[2] = *(f32 *)(e + 0x18);
                if (*(u32 *)e & 0x20000000) {
                    fn_80103888((void *)(*(u32 *)(*(u8 **)(obj + 0x38) + *(s32 *)(e + 0xC) * 0xB4 + 0xA8) + 0x44), sp30, sp24);
                    fn_80103888((void *)(*(u32 *)(*(u8 **)(obj + 0x38) + idx * 0xB4 + 0xA8) + 0x44), sp30, sp30);
                    t = *(f32 *)(e + 0x3C);
                    *(f32 *)(e + 0x30) = (sp30[0] - sp24[0]) * t + sp24[0];
                    *py = (sp30[1] - sp24[1]) * t + sp24[1];
                    *pz = (sp30[2] - sp24[2]) * t + sp24[2];
                } else {
                    fn_80103888((void *)(*(u32 *)(*(u8 **)(obj + 0x38) + idx * 0xB4 + 0xA8) + 0x44), sp30, (f32 *)(e + 0x30));
                }
            }
        }
    }
}

void fn_800324E0(u8 *arg0, f32 *arg1) {
    extern f32 lbl_80200534;
    extern f32 lbl_80200584;
    f32 cnt = lbl_80200534;
    f32 zero = cnt;
    f32 one;
    u8 *p;
    s32 i;
    f32 inv;
    f32 *y = arg1 + 1;
    f32 *z = arg1 + 2;
    arg1[0] = cnt;
    arg1[1] = cnt;
    arg1[2] = cnt;
    one = lbl_80200584;
    i = 0;
    p = 0;
    for (; i < *(s32 *)(arg0 + 0x34); i++, p += 0x40) {
        u8 *e = *(u8 **)(arg0 + 0x3C) + (s32)p;
        if ((*(u32 *)e & 3) == 0 && *(f32 *)(e + 0x1C) > zero) {
            cnt += one;
            arg1[0] = arg1[0] + *(f32 *)(*(u8 **)(e + 4) + 0xC);
            arg1[1] = arg1[1] + *(f32 *)(*(u8 **)(e + 4) + 0x1C);
            arg1[2] = arg1[2] + *(f32 *)(*(u8 **)(e + 4) + 0x2C);
        }
    }
    inv = lbl_80200584 / cnt;
    arg1[0] = arg1[0] * inv;
    *y = *y * inv;
    *z = *z * inv;
}

#pragma inline_depth(0)
s32 fn_80034010(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    extern f32 lbl_80200534;
    extern f64 lbl_802005A0;
    extern f32 lbl_802005A8;
    extern f32 lbl_802005AC;
    extern f32 lbl_802005C0;
    extern f32 lbl_802005C4;
    extern f64 lbl_802005C8;
    extern f32 lbl_802005D0;
    s32 temp;
    f32 f;

    temp = *(s32 *)(arg0 + 0x284) * arg2 / 128;
    *(s32 *)(arg1 + 0x1D0) = ((*(s32 *)(arg0 + 0x190) + *(s32 *)(arg0 + 0x19C)) << 16) >> 16;
    if (*(s32 *)(arg0 + 0x280) == 0) {
        *(s32 *)(arg0 + 0x280) = 0x4000;
    }
    *(s32 *)(arg0 + 0x130) |= 0x40000000;
    *(s32 *)(arg0 + 0x13C) = -1;
    fn_8001B7A0(arg0, 0, 0x1E);
    f = (f32)((temp << 7) + 0x500);
    *(f32 *)(arg1 + 0x1D4) = lbl_802005A0 * (lbl_802005A8 * (f / lbl_802005AC));
    if (lbl_80200534 != *(f32 *)(arg1 + 0x1D4)) {
        *(f32 *)(arg1 + 0x1D8) = lbl_802005C0;
    }
    if (lbl_80200534 != *(f32 *)(arg1 + 0x1D4)) {
        if (*(f32 *)(arg1 + 0x1D4) < lbl_80200534) {
            *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
        }
        *(f32 *)(arg1 + 0x1D4) = (lbl_802005C4 * *(f32 *)(arg1 + 0x1D4)) / (f32)*(s32 *)(arg1 + 0x81C);
        if (*(f32 *)(arg1 + 0x1D4) > lbl_802005C8) {
            *(f32 *)(arg1 + 0x1D4) = lbl_802005D0;
        }
    }
    return arg3;
}
#pragma inline_depth(1000)
void fn_80034170(void *arg0) {
    M2C_UNK fn_8001708C(s32, M2C_UNK);
    fn_8001708C(M2C_FIELD(arg0, s32 *, 0x148), 2);
}

void fn_80034198(void *arg0) {
    f32 fn_80047458(M2C_UNK);
    M2C_FIELD(arg0, s32 *, 0x13C) = -1;
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s16 *, 0x144) = 0;
    M2C_FIELD(arg0, s16 *, 0x146) = 0;
    if (!(M2C_FIELD(arg0, s32 *, 0) & 4)) {
        M2C_FIELD(arg0, s32 *, 0x14C) = 0;
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
    }
    M2C_FIELD(arg0, f32 *, 0x154) = fn_80047458(0);
    fn_8001708C(M2C_FIELD(arg0, s32 *, 0x148), 2);
}

#pragma dont_inline on
void fn_80034204(void *arg0) {

}
#pragma dont_inline reset

extern f32 lbl_80200530;
extern f32 lbl_80200538;
extern f32 lbl_80200558;
extern f64 lbl_80200570;
extern f32 lbl_80200584;
#pragma dont_inline on
void fn_800345F8(u8 *arg0, s32 arg1) {
    fn_8001708C(*(s32 *)(arg0 + 0x150), 1);
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x0) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x40) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x80) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0xC0) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x100) |= 1;
}
#pragma dont_inline reset

f32 fn_80034690(char *arg0) {
    extern u32 fn_80017C74(s32, s32, s32, void *);
    extern char lbl_801AA480[];
    extern f32 lbl_80200534;
    s32 i;
    s32 flags = 0;
    f32 max = lbl_80200534;
    s32 type = *(s32 *)(arg0 + 4);
    if (type == 0) {
        flags = 0x200;
    }
    if (type == 1) {
        flags = 0x400;
    }
    for (i = 0; i < *(s32 *)(*(char **)(arg0 + 0x150) + 0x34); i++) {
        if (fn_80017C74(i, 0x40, flags, lbl_801AA480) != 0) {
            f32 d;
            char *other;
            *(u32 *)(arg0 + 0x124) |= 0x800000;
            other = *(char **)(arg0 + 0x38);
            *(u32 *)(other + 0x124) |= 0x800000;
            d = fn_800176BC((LstHead *)lbl_801AA480, other);
            if (max < d) {
                max = d;
            }
        }
    }
    return max;
}

extern char lbl_8017E4D8[];
void fn_80035CB0(char *arg0) {
    fn_80008924(lbl_8017E4D8, *(s32 *)(arg0 + 0x13C), *(s32 *)(arg0 + 0x140), *(s16 *)(arg0 + 0x144), *(s16 *)(arg0 + 0x146));
}

void fn_80036224(void *arg0) {
    M2C_UNK fn_80036034();
    M2C_FIELD(arg0, s32 *, 0x24C) = 0;
    M2C_FIELD(arg0, s32 *, 0x254) = 0;
    M2C_FIELD(arg0, s32 *, 0x258) = 0;
    M2C_FIELD(arg0, s32 *, 0x25C) = 0;
    M2C_FIELD(arg0, s32 *, 0x264) = 0;
    fn_80036034();
}

s32 fn_8003625C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x260) >= 0x1E00;
}

s32 fn_80036278(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x260) < 0) {
        return 0;
    }
    return 1;
}

void fn_80036B00(char *arg0) {
    s32 flags = *(s32 *)(arg0 + 0x134);
    if ((flags & 0x800) && !(*(s32 *)(arg0 + 0x20) & 0xF0) && !(flags & 0x8000)) {
        *(s32 *)(arg0 + 0x264) += (*(s32 *)(arg0 + 0x27C) * 0x3C) / 8;
        if (*(s32 *)(arg0 + 0x230) == 0x2D) {
            *(s32 *)(arg0 + 0x264) += 0x1E0;
        }
    }
}

void fn_80036B58(char *arg0, int arg1) {
    s32 v;
    s32 add;
    s32 f;
    if (*(s32 *)(arg0 + 0x240) < 0) return;
    if (*(s32 *)(arg0 + 0x128) & 0x810000) return;
    f = *(s32 *)arg0;
    if (!(f & 1)) return;
    if (f & 8) return;
    v = *(s32 *)(arg0 + 0x260);
    if (v == 0x3BFF) return;
    if (v < 0) v = 0x3BFF; else v = 0x3BFF - v;
    add = (v * 0x32) / 15359 + 0x1E;
    *(s32 *)(arg0 + 0x240) += add;
    *(s32 *)(arg0 + 0x244) += (add * 0x3C) / 100;
    if (*(s32 *)(arg0 + 0x244) > *(s32 *)(arg0 + 0x250)) {
        *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x250);
    }
    if (*(s32 *)(arg0 + 0x240) > *(s32 *)(arg0 + 0x250)) {
        *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x250);
    }
    *(s32 *)(arg0 + 0x260) = 0x3BFF;
}

void fn_80036C2C(char *arg0, s32 arg1) {
    if (*(s32 *)(arg0 + 0x240) >= 0 && !(*(s32 *)(arg0 + 0x128) & 0x810000)) {
        s32 f = *(s32 *)arg0;
        if ((f & 1) && !(f & 8)) {
            *(s32 *)(arg0 + 0x240) -= arg1;
            *(s32 *)(arg0 + 0x244) -= arg1;
            *(s32 *)(arg0 + 0x23C) -= arg1;
            if (*(s32 *)(arg0 + 0x240) < 0) *(s32 *)(arg0 + 0x240) = 0;
            if (*(s32 *)(arg0 + 0x244) < 0) *(s32 *)(arg0 + 0x244) = 0;
            if (*(s32 *)(arg0 + 0x23C) < 0) *(s32 *)(arg0 + 0x23C) = 0;
        }
    }
}

extern char lbl_8017E4F0[];
void fn_80036CB8(char *arg0) {
    char *s = lbl_8017E4F0;
    fn_80008924(s, *(s32 *)(arg0 + 0x23C), *(s32 *)(arg0 + 0x240), *(s32 *)(arg0 + 0x244), *(s32 *)(arg0 + 0x248), *(s32 *)(arg0 + 0x24C));
    s += 0x20;
    fn_80008924(s, *(s32 *)(arg0 + 0x250), *(s32 *)(arg0 + 0x254), *(s32 *)(arg0 + 0x258), *(s32 *)(arg0 + 0x25C));
    fn_80008924(lbl_8017E4F0 + 0x38, *(s32 *)(arg0 + 0x260), *(s32 *)(arg0 + 0x264));
}

extern char lbl_8017E538[];
extern char lbl_801FE054;
extern char lbl_801FE05C;
#define lbl_801FE054 (&lbl_801FE054)
#define lbl_801FE05C (&lbl_801FE05C)
void fn_80036D40(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5) {
    extern s32 fn_800ED4AC(char *s, const char *fmt, ...);
    extern void fn_800EF078(char *, char *);
    char *str = lbl_8017E538;
    switch (arg1) {
    case 0:
        fn_800ED4AC(arg0, str + 0xCC, (arg3 + (arg4 / 100)) % 100, arg4 % 100);
        break;
    case 4:
        fn_800ED4AC(arg0, str + 0xDC, (arg3 + (arg4 / 100)) % 100, arg4 % 100);
        break;
    case 1:
        if (arg2 < 0x12) {
            fn_800ED4AC(arg0, lbl_801FE054, ((Fn36D40Str *)str)->tbl[arg2]);
        } else {
            fn_800ED4AC(arg0, str + 0xEC);
        }
        break;
    case 2:
        if (arg2 == 0) {
            fn_800ED4AC(arg0, lbl_801FE05C);
        } else {
            fn_800ED4AC(arg0, str + 0xF8);
        }
        break;
    case 3:
        if (arg2 < 0x12) {
            fn_800ED4AC(arg0, lbl_801FE054, ((Fn36D40Str *)str)->tbl[arg2]);
        } else {
            fn_800ED4AC(arg0, str + 0xEC);
        }
        break;
    }
    if (arg1 != 0 && arg1 != 4) {
        fn_800ED4AC(arg0 + 7, str + 0x104, (arg3 + (arg4 / 100)) % 100, arg4 % 100);
    }
    if (arg5 != 0) {
        fn_800EF078(arg0, arg5);
    }
}

void fn_800371D8(s32 arg0, s32 arg1, s32 arg2) {
    lbl_801AA188[0x36 / 2] = arg1;
    lbl_801AA188[0x3E / 2] = 0;
    lbl_801AA188[0x46 / 2] = 0x64;
    lbl_801AA188[0x4E / 2] = 0;
    lbl_801AA188[0xC / 2] = 1;
    lbl_801AA188[0x38 / 2] = arg2;
    lbl_801AA188[0x40 / 2] = 0;
    lbl_801AA188[0x48 / 2] = 0x64;
    lbl_801AA188[0x50 / 2] = 0;
    lbl_801AA188[0xE / 2] = 0;
    lbl_801AA188[0x3A / 2] = 0;
    lbl_801AA188[0x42 / 2] = 0;
    lbl_801AA188[0x4A / 2] = 0x64;
    lbl_801AA188[0x52 / 2] = 0;
    lbl_801AA188[0x10 / 2] = 1;
    lbl_801AA188[0x3C / 2] = 0;
    lbl_801AA188[0x44 / 2] = 0;
    lbl_801AA188[0x4C / 2] = 0x64;
    lbl_801AA188[0x54 / 2] = 0;
    lbl_801AA188[0x12 / 2] = 1;
    lbl_801AA188[0x2C / 2] = 0;
    lbl_801AA188[0x30 / 2] = 0;
    lbl_801AA188[0x32 / 2] = arg0;
    lbl_801AA188[0x34 / 2] = 0x80;
    lbl_801AA188[0x60 / 2] = 0xD;
    lbl_801AA188[0x62 / 2] = 0xA;
    lbl_801AA188[0x64 / 2] = 0xC;
    lbl_801AA188[0x66 / 2] = 8;
    lbl_801AA188[0x68 / 2] = 0xA;
}

s32 fn_80037284(s32 arg0) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_80037358(void *, s32);
    extern void fn_80163388(void);
    struct { s32 w[7]; s32 a; s32 b; s32 tail[21]; } s;

    s.a = 0;
    s.b = arg0;
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80037358(&s, 0);
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

void fn_80038488(void) {
    lbl_801AA188[0x2B] = 1;
    lbl_801AA188[0x2C] = 1;
    lbl_801AA188[0x2D] = 0;
    lbl_801AA188[0x2E] = 0;
    lbl_801AA188[0x2F] = 1;
}

s32 fn_800384B0(s32 arg0) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_80038584(void *, s32);
    extern void fn_80163388(void);
    S384B0 s;

    s.a = 0;
    s.b = arg0;
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80038584(&s, 0);
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

s32 fn_80038584(u8 *arg0, u32 arg1) {
    extern void fn_80038740();
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA188[];
    extern void fn_8000A33C();
    extern void fn_8000A300();
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x24) = 0;
        switch (*(s32 *)(arg0 + 0x20)) {
        case 0:
            fn_8000A300(arg0, fn_80038740, 4);
            break;
        case 1:
            fn_8000A300(arg0, fn_80038740, 5);
            break;
        case 2:
            fn_8000A300(arg0, fn_80038740, 4);
            break;
        }
        *(s16 *)(arg0 + 0x28) = lbl_801AA188[0x2B];
        *(s16 *)(arg0 + 0x2A) = lbl_801AA188[0x2C];
        *(s16 *)(arg0 + 0x2C) = lbl_801AA188[0x2D];
        *(s16 *)(arg0 + 0x2E) = lbl_801AA188[0x2E];
        *(s16 *)(arg0 + 0x30) = lbl_801AA188[0x2F];
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        fn_8000A33C();
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x24) = 0;
        }
        break;
    case 0xF0:
        if (*(s32 *)(arg0 + 0x24) == 0) {
            lbl_801AA188[0x2B] = *(s16 *)(arg0 + 0x28);
            lbl_801AA188[0x2C] = *(s16 *)(arg0 + 0x2A);
            lbl_801AA188[0x2D] = *(s16 *)(arg0 + 0x2C);
            lbl_801AA188[0x2E] = *(s16 *)(arg0 + 0x2E);
            lbl_801AA188[0x2F] = *(s16 *)(arg0 + 0x30);
        }
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1:
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x24);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

s32 fn_80038A74(s32 arg0) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_80038B48(void *, s32);
    extern void fn_80163388(void);
    S38A74 s;

    s.a = 0;
    s.b = arg0;
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80038B48(&s, 0);
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

extern void fn_80038D50(void);
s32 fn_80038B48(Obj38B48 *arg0, u32 arg1) {
    f32 f;
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->f24 = 0;
        fn_8000A300(arg0, (s32)fn_80038D50, 0xF);
        arg0->h28 = *(s32 *)(lbl_801A8C14 + 0);
        arg0->h2A = *(s32 *)(lbl_801A8C14 + 4);
        arg0->h2C = lbl_801A8C14[8];
        arg0->h2E = lbl_801A8C14[9];
        f = 57.29578f * *(f32 *)(lbl_801A8C14 + 0xC);
        arg0->h30 = (f > 0.0f) ? (s32)(f + 0.5f) : (s32)(f - 0.5f);
        arg0->h32 = lbl_801A8C14[0x10];
        arg0->h34 = lbl_801A8C14[0x11];
        arg0->h36 = (s8)lbl_801A8C14[0x12];
        arg0->h38 = (s8)lbl_801A8C14[0x13];
        arg0->h3A = (s8)lbl_801A8C14[0x14];
        arg0->h3C = lbl_801A8C14[0x15];
        arg0->h3E = lbl_801A8C14[0x16];
        arg0->h40 = lbl_801A8C14[0x17];
        arg0->h42 = lbl_801A8C14[0x18];
        arg0->h44 = lbl_801A8C14[0x19];
        arg0->h46 = lbl_801A8C14[0x1A];
        arg0->h48 = lbl_801A8C14[0x1B];
        arg0->h4A = lbl_801A8C14[0x1C];
        arg0->h4C = lbl_801A8C14[0x1D];
        arg0->state += 1;
        break;
    case 1:
        fn_8000A33C((void *)arg0);
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            arg0->state = 0xF0;
            arg0->f24 = 0;
        }
        break;
    case 0xF0:
        fn_80009920(lbl_801A8C14);
        arg0->state += 1;
    case 0xF1:
        arg0->state = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = arg0->f24;
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

void fn_800393D8(u8 *arg0) {
    extern f32 lbl_80200660;
    f32 z;
    *(s32 *)(arg0 + 0x1AC) = 0;
    *(s32 *)(arg0 + 0x1B0) = 0;
    z = lbl_80200660;
    *(f32 *)(arg0 + 0x1B4) = z;
    *(f32 *)(arg0 + 0x1B8) = z;
    *(f32 *)(arg0 + 0x1BC) = z;
    *(f32 *)(arg0 + 0x1C0) = z;
    *(s32 *)(arg0 + 0x1C4) = 0;
    *(f32 *)(arg0 + 0x1C8) = z;
    *(f32 *)(arg0 + 0x1CC) = z;
    *(s32 *)(arg0 + 0x1D0) = 0;
    *(f32 *)(arg0 + 0x1D4) = z;
    *(f32 *)(arg0 + 0x1D8) = z;
    *(s32 *)(arg0 + 0x1DC) = 0;
    *(f32 *)(arg0 + 0x1E0) = z;
    *(f32 *)(arg0 + 0x1E4) = z;
    *(s32 *)(arg0 + 0x1E8) = 0;
    *(f32 *)(arg0 + 0x1EC) = z;
    *(f32 *)(arg0 + 0x1F0) = z;
    *(f32 *)(arg0 + 0x1F4) = z;
    *(f32 *)(arg0 + 0x1F8) = z;
    *(f32 *)(arg0 + 0x1FC) = z;
    *(f32 *)(arg0 + 0x200) = z;
    *(f32 *)(arg0 + 0x204) = z;
    *(f32 *)(arg0 + 0x208) = z;
    *(s32 *)(arg0 + 0x20C) = 0;
}

typedef struct F3A254Tbl {
    char pad[0xC]; f32 c; char pad2[0x1C]; f32 x2c;
} F3A254Tbl;
typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;
typedef struct F3A254Peer { char pad[0x108]; F3A254Obj *unk108; } F3A254Peer;
typedef struct F3A254 {
    char pad0[0x38]; F3A254Peer *unk38; char pad3C[0xCC]; F3A254Obj *unk108; char pad10C[0x28]; s32 unk134;
} F3A254;

void fn_80039448(s32 arg0) {
    fn_800125D4(*(void **)(arg0 + 0x108), (f32 *)(arg0 + 0x1EC));
    fn_80011F5C(*(s32 *)(arg0 + 0x108), *(s32 *)(arg0 + 0x20C));
}

#pragma dont_inline on
void fn_80039488(void *arg0) {
    f32 v[3];
    f32 a;
    fn_80012874(*(void **)((char *)arg0 + 0x108), v);
    *(f32 *)((char *)arg0 + 0x1FC) = v[0] - *(f32 *)((char *)arg0 + 0x17C);
    *(f32 *)((char *)arg0 + 0x200) = v[1] - *(f32 *)((char *)arg0 + 0x180);
    *(f32 *)((char *)arg0 + 0x204) = v[2] - *(f32 *)((char *)arg0 + 0x184);
}

extern s32 fn_80039624(void *, s32);
extern void *fn_80047480(void);
extern f32 fn_80103BF4(void *);
extern f64 lbl_80200678;
extern f32 fn_80047458(s32);
extern void *fn_80047480();
typedef struct { f32 x, y, z; } V3_394;
#pragma dont_inline reset
static inline void sub_394(V3_394 *o, V3_394 *a, V3_394 *b) {
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}
#pragma dont_inline on

void fn_800394EC(char *arg0, s32 arg1) {
    V3_394 v;
    V3_394 d;
    char *p;
    v.x = *(f32 *)((char *)fn_80047480(0) + 0xC);
    v.y = fn_80047458(0);
    v.z = *(f32 *)((char *)fn_80047480(0) + 0x2C);
    fn_80012874(*(void **)(arg0 + 0x108), (f32 *)(arg0 + 0x17C));
    *(s32 *)(arg0 + 0x190) = fn_800127A4(*(void **)(arg0 + 0x108));
    *(s32 *)(arg0 + 0x18C) = fn_80039624(arg0, *(s32 *)(arg0 + 0x190));
    sub_394(&d, (V3_394 *)(arg0 + 0x17C), &v);
    *(s32 *)(arg0 + 0x194) = (s16)(fn_80006854(d.x, -d.z) - *(s32 *)(arg0 + 0x190));
    *(f32 *)(arg0 + 0x198) = fn_80103BF4(&d);
    p = *(char **)(*(char **)(arg0 + 0x108) + 0x38);
    *(u32 *)(arg0 + 0x124) &= 0xFFFBFFFF;
    {
        f32 t = lbl_80200678 + *(f32 *)(arg0 + 0x154);
        if (*(f32 *)(*(char **)(p + 0x2C4) + 0x60) > t && *(f32 *)(*(char **)(p + 0xEB8) + 0x60) > t && *(f32 *)(*(char **)(p + 0xC9C) + 0x60) > t) {
            *(u32 *)(arg0 + 0x124) |= 0x40000;
        }
    }
}

#pragma dont_inline reset

extern f32 lbl_80200680;
s32 fn_80039624(void *arg0, s32 arg1) {
    return (s16) (arg1 + (s32) (lbl_80200680 * *(f32 *)((char *)*(void **)((char *)*(void **)((char *)arg0 + 0x108) + 0x38) + 0x30)));
}

s16 fn_8003965C(void *arg0, s32 arg1) {
    s32 r = arg1;
    r -= (s32) (lbl_80200680 * *(f32 *)((char *)*(void **)((char *)*(void **)((char *)arg0 + 0x108) + 0x38) + 0x30));
    return (s16)r;
}

static inline void set_msb_3D4C4(u32 *q) {
    if (!(*q & 0x80000000)) {
        *q |= 0x80000000;
    }
}

static inline void clr_msb_3D4C4(u32 *q) {
    if (*q & 0x80000000) {
        *q &= 0x7FFFFFFF;
    }
}

static inline void sync_3D4C4(u8 *p) {
    if (*(u32 *)(p + 0x120) & 0x100) {
        set_msb_3D4C4((u32 *)(p + 0x130));
    } else {
        clr_msb_3D4C4((u32 *)(p + 0x130));
    }
}

void fn_80039F24(u8 *arg0, s32 arg1) {
    extern void fn_800123B8(void *, f32 *);
    extern f32 lbl_80200660;
    extern f64 lbl_80200688;
    extern f64 lbl_80200690;
    extern f32 lbl_802006B8;
    union { f64 d[2]; f32 f[4]; } sp;
    f32 f1, f2, f3, f4, f31;

    f2 = *(f32 *)(arg0 + 0x180);
    f31 = *(f32 *)(arg0 + 0x154);
    f3 = *(f32 *)(arg0 + 0x1BC);
    f4 = *(f32 *)(arg0 + 0x1C0);
    f1 = f2 - f31;
    *(s32 *)(arg0 + 0x124) &= 0xFFFFFE7F;
    if (!(f1 < lbl_80200688) || !(f1 > lbl_80200690) || (lbl_80200660 != f4) || (lbl_80200660 != f3)) {
        *(s32 *)(arg0 + 0x124) |= 0x80;
        if (((f2 + f3) - lbl_802006B8 < f31) && !(*(s32 *)(arg0 + 0x120) & 0x01000000)) {
            *(s32 *)(arg0 + 0x124) &= 0xFFFFFF7F;
            *(s32 *)(arg0 + 0x134) |= 0x80000;
            *(f32 *)(arg0 + 0x1BC) = *(f32 *)(arg0 + 0x1C0) = lbl_80200660;
            fn_80012874(*(void **)(arg0 + 0x108), sp.f);
            sp.f[1] = f31;
            fn_800123B8(*(void **)(arg0 + 0x108), sp.f);
            fn_80012B20(*(char **)(arg0 + 0x108));
            return;
        }
        if (f3 < lbl_80200660) {
            *(s32 *)(arg0 + 0x124) |= 0x100;
        }
    }
}

void fn_8003A030(void *arg0) {
    extern f32 *lbl_801FF46C;
    extern f32 lbl_80200660;
    extern f64 lbl_80200698;
    extern f64 lbl_802006A0;
    f32 *p = (f32 *)arg0;
    s32 *q = (s32 *)arg0;
    f32 t = p[0x6D];
    f32 v;
    s32 idx = q[0x63] + q[0x6C];
    if (t > lbl_80200660) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -lbl_801FF46C[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * lbl_801FF46C[(k + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        v = p[0x6D];
        p[0x6D] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
        v = p[0x6D];
        if (v < lbl_80200660) {
            p[0x6E] = lbl_80200660;
            p[0x6D] = lbl_80200660;
        }
    } else if (t < lbl_80200660) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -lbl_801FF46C[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * lbl_801FF46C[(k + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        v = p[0x6D];
        p[0x6D] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
        v = p[0x6D];
        if (v > lbl_80200660) {
            p[0x6E] = lbl_80200660;
            p[0x6D] = lbl_80200660;
        }
    }
    t = p[0x75];
    if (t > lbl_80200660) {
        p[0x7B] = t * -*(f32 *)((char *)lbl_801FF46C + ((q[0x74] + 2) & 0xFFFC)) + p[0x7B];
        p[0x7D] = p[0x75] * lbl_801FF46C[(((q[0x74] + 2) >> 2) + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x75] = p[0x75] * p[0x76];
        v = p[0x75];
        p[0x75] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
    }
}

void fn_8003A254(F3A254 *arg0) {
    extern void fn_800125D4(void *, f32 *);
    extern f32 lbl_80200660;
    f32 v[3];
    f32 w[4];
    f32 t[3];
    F3A254Tbl *p;
    s32 f;
    if (arg0->unk134 & 0x60000) {
        arg0->unk134 &= 0xFFFDFFFF;
        v[0] = arg0->unk38->unk108->c8 - arg0->unk108->c8;
        v[1] = arg0->unk38->unk108->a8 - arg0->unk108->a8;
        v[2] = arg0->unk38->unk108->b8 - arg0->unk108->b8;
        fn_800125D4(arg0->unk108, v);
        fn_80012B20((char *)arg0->unk108);
    }
    f = arg0->unk134;
    if (f & 0x80) {
        p = (F3A254Tbl *)(arg0->unk38->unk108->unk38->unk2C4 + 0x44);
        arg0->unk134 = f & 0xFFFFFF7F;
        w[0] = p->c - arg0->unk108->c8;
        w[2] = p->x2c - arg0->unk108->b8;
        w[1] = lbl_80200660;
        fn_800125D4(arg0->unk108, w);
        fn_80012B20((char *)arg0->unk108);
    }
}

extern char lbl_8017EBA8[];
extern f32 lbl_802006BC;
void fn_8003A364(void *arg0) {
    fn_80008924(lbl_8017EBA8, *(f32 *)((char *)arg0 + 0x17C), *(f32 *)((char *)arg0 + 0x180), *(f32 *)((char *)arg0 + 0x184), lbl_802006BC * *(s32 *)((char *)arg0 + 0x18C), lbl_802006BC * *(s32 *)((char *)arg0 + 0x190));
    fn_80008924(lbl_8017EBA8 + 0x2C, *(f32 *)((char *)arg0 + 0x154), fn_80047458(0));
    fn_80008924(lbl_8017EBA8 + 0x4C, lbl_802006BC * *(s32 *)((char *)arg0 + 0x19C), lbl_802006BC * *(s32 *)((char *)arg0 + 0x1A0), *(f32 *)((char *)arg0 + 0x1A4), *(f32 *)((char *)arg0 + 0x1A8));
    fn_80008924(lbl_8017EBA8 + 0x70, lbl_802006BC * *(s32 *)((char *)arg0 + 0x194), *(f32 *)((char *)arg0 + 0x198));
}

extern char lbl_801FE0D8;
void fn_8003A4A4(void *arg0) {
    char *a = (char *)arg0;
    char *s = lbl_8017EBA8;
    fn_80008924(&lbl_801FE0D8, *(s32 *)(a + 0x1AC));
    fn_80008924(s + 0x88, lbl_802006BC * *(s32 *)(a + 0x1B0), *(f32 *)(a + 0x1B4), *(f32 *)(a + 0x1B8));
    fn_80008924(s + 0xA8, lbl_802006BC * *(s32 *)(a + 0x1D0), *(f32 *)(a + 0x1D4), *(f32 *)(a + 0x1D8));
    fn_80008924(s + 0xC8, lbl_802006BC * *(s32 *)(a + 0x1C4), *(f32 *)(a + 0x1C8), *(f32 *)(a + 0x1CC));
    fn_80008924(s + 0xE8, *(f32 *)(a + 0x1BC), *(f32 *)(a + 0x1C0));
    fn_80008924(s + 0x100, lbl_802006BC * *(s32 *)(a + 0x1DC), lbl_802006BC * *(f32 *)(a + 0x1E0), *(s32 *)(a + 0x1E8));
    fn_80008924(s + 0x11C, lbl_802006BC * *(s32 *)(a + 0x20C), *(f32 *)(a + 0x1EC), *(f32 *)(a + 0x1F0), *(f32 *)(a + 0x1F4));
}

void fn_8003A62C(u8 *arg0) {
    extern char lbl_8017EBA8[];
    extern char lbl_801FE0E0, lbl_801FE0E4, lbl_801FE0EC, lbl_801FE0F4;
    char *s = lbl_8017EBA8;
    f32 *p;
    f32 tmp[6];
    fn_80008924(&lbl_801FE0E0);
    p = (f32 *)(*(u8 **)(arg0 + 0x108) + 0x9C);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    fn_80008924(&lbl_801FE0E4);
    p = (f32 *)(*(u8 **)(arg0 + 0x108) + 0xCC);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    fn_80008924(&lbl_801FE0EC);
    p = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0xA8) + 0x44);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    fn_80008924(&lbl_801FE0F4);
    p = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0x2C4) + 0x44);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
}

extern u16 lbl_8017ED08[8];
void fn_8003A81C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    u16 *s = lbl_8017ED08;
    u16 *d = (u16 *)lbl_801AA6A0;
    int j;
    for (j = 0; j < 8; j++) d[0x48A + j] = s[j];
    for (j = 0; j < 8; j++) d[0x492 + j] = s[j];
    for (j = 0; j < 8; j++) d[0x49A + j] = s[j];
    for (j = 0; j < 8; j++) d[0x4A2 + j] = s[j];
}

u16 fn_8003A930(void *p, s32 arg1) {
    u16 *arg0 = p;
    u16 var_r0 = 0;
    if (lbl_801AA188[0] != 0) {
        if (arg1 & 0x80000) var_r0 |= 1;
        if (arg1 & 0x40000) var_r0 |= 2;
        if (arg1 & 0x10000) var_r0 |= 4;
        if (arg1 & 0x20000) var_r0 |= 8;
    } else {
        if (arg1 & 0x80002) var_r0 |= 1;
        if (arg1 & 0x40001) var_r0 |= 2;
        if (arg1 & 0x10008) var_r0 |= 4;
        if (arg1 & 0x20004) var_r0 |= 8;
        if (arg1 & 0x10) var_r0 |= arg0[6];
    }
    if (arg1 & 0x200) var_r0 |= arg0[0];
    if (arg1 & 0x100) var_r0 |= arg0[1];
    if (arg1 & 0x400) var_r0 |= arg0[2];
    if (arg1 & 0x800) var_r0 |= arg0[3];
    if (arg1 & 0x40) var_r0 |= arg0[4];
    if (arg1 & 0x20) var_r0 |= arg0[5];
    return var_r0;
}

void fn_8003AA44(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x36C) = 0;
    M2C_FIELD(arg0, s16 *, 0x36E) = 0;
    M2C_FIELD(arg0, s16 *, 0x370) = 0;
    M2C_FIELD(arg0, s16 *, 0x372) = 0;
    M2C_FIELD(arg0, s16 *, 0x374) = 0;
    M2C_FIELD(arg0, s16 *, 0x376) = 0;
    M2C_FIELD(arg0, s16 *, 0x378) = 0;
    M2C_FIELD(arg0, s16 *, 0x37A) = 0;
}

void fn_8003AA6C(u8 *arg0) {
    extern void fn_80022688(void *);
    extern void fn_800225B0(void *);
    extern void fn_80041468(void *);
    extern void fn_80041500(void *);
    extern void fn_800415A8(void *);
    extern void fn_800415C4(void *);
    s32 pad[4];
    s16 *h = (s16 *)(arg0 + 0x36C);
    h[0] = 0;
    h[1] = 0;
    h[2] = 0;
    h[3] = 0;
    h[4] = 0;
    h[5] = 0;
    h[6] = 0;
    h[7] = 0;
    *(s32 *)(arg0 + 0x2BC) = 0; *(s32 *)(arg0 + 0x2FC) = 100;
    *(s32 *)(arg0 + 0x2C0) = 0; *(s32 *)(arg0 + 0x300) = 100;
    *(s32 *)(arg0 + 0x2C4) = 0; *(s32 *)(arg0 + 0x304) = 100;
    *(s32 *)(arg0 + 0x2C8) = 0; *(s32 *)(arg0 + 0x308) = 100;
    *(s32 *)(arg0 + 0x2CC) = 0; *(s32 *)(arg0 + 0x30C) = 100;
    *(s32 *)(arg0 + 0x2D0) = 0; *(s32 *)(arg0 + 0x310) = 100;
    *(s32 *)(arg0 + 0x2D4) = 0; *(s32 *)(arg0 + 0x314) = 100;
    *(s32 *)(arg0 + 0x2D8) = 0; *(s32 *)(arg0 + 0x318) = 100;
    *(s32 *)(arg0 + 0x2DC) = 0; *(s32 *)(arg0 + 0x31C) = 100;
    *(s32 *)(arg0 + 0x2E0) = 0; *(s32 *)(arg0 + 0x320) = 100;
    *(s32 *)(arg0 + 0x2E4) = 0; *(s32 *)(arg0 + 0x324) = 100;
    *(s32 *)(arg0 + 0x2E8) = 0; *(s32 *)(arg0 + 0x328) = 100;
    *(s32 *)(arg0 + 0x2EC) = 0; *(s32 *)(arg0 + 0x32C) = 100;
    *(s32 *)(arg0 + 0x2F0) = 0; *(s32 *)(arg0 + 0x330) = 100;
    *(s32 *)(arg0 + 0x2F4) = 0; *(s32 *)(arg0 + 0x334) = 100;
    *(s32 *)(arg0 + 0x2F8) = 0; *(s32 *)(arg0 + 0x338) = 100;
    *(s32 *)(arg0 + 0x33C) = 0;
    *(s32 *)(arg0 + 0x340) = 0;
    *(s16 *)(arg0 + 0x364) = 0;
    *(s16 *)(arg0 + 0x366) = 0;
    *(s16 *)(arg0 + 0x368) = 0;
    *(s16 *)(arg0 + 0x344) = 0;
    *(s16 *)(arg0 + 0x346) = 0;
    *(s16 *)(arg0 + 0x348) = 0;
    *(s16 *)(arg0 + 0x34A) = 0;
    *(s16 *)(arg0 + 0x34C) = 0;
    *(s16 *)(arg0 + 0x34E) = 0;
    *(s16 *)(arg0 + 0x350) = 0;
    *(s16 *)(arg0 + 0x352) = 0;
    *(s16 *)(arg0 + 0x354) = 0;
    *(s16 *)(arg0 + 0x356) = 0;
    *(s16 *)(arg0 + 0x358) = 0;
    *(s16 *)(arg0 + 0x35A) = 0;
    *(s16 *)(arg0 + 0x35C) = 0;
    *(s16 *)(arg0 + 0x35E) = 0;
    *(s16 *)(arg0 + 0x360) = 0;
    *(s16 *)(arg0 + 0x362) = 0;
    fn_80022688(arg0);
    fn_800225B0(arg0 + 0x508);
    fn_80041500(arg0);
    fn_80041468(arg0 + 0x37C);
    fn_800415A8(arg0);
    fn_800415C4(arg0);
}

s32 fn_8003ABBC(void *arg0, s32 arg1) {
    char *p = arg0;
    char *q = p + 0x2BC;
    s32 r = 0;
    u16 t;
    if (*(u32 *)(p + 0x120) & 0x800) {
        t = *(u16 *)(p + 0x36E);
        if (((t & 0xF) == 0 || (t & 0xC)) && (*(u16 *)(p + 0x376) & 0x200)) {
            r = 1;
            if (*(u32 *)(q + 0x84) >= (u32)lbl_801AA188[0x30]) {
                r = 2;
            }
        }
    }
    t = *(u16 *)(p + 0x36E);
    if (((t & 0xF) == 0 || (t & 8)) && (*(u16 *)(p + 0x376) & 0x200)) {
        r = 1;
        if (*(u32 *)(q + 0x84) >= (u32)lbl_801AA188[0x30]) {
            r = 2;
        }
    }
    return r;
}

extern char lbl_8017ED18[];
void fn_8003B510(void *, s32);
void fn_8003AC58(void *arg0) {
    char *p = arg0;
    char *q = p + 0x2BC;
    s32 flags = *(s32 *)(p + 0x120);
    if (!(flags & 0x400000)) {
        *(s32 *)(q + 0x84) = 0;
    }
}

void fn_8003AC74(void *arg0, int arg1) {
    u8 *base = (u8 *)arg0;
    u32 *p;
    u32 *temp_r31 = (u32 *)(base + 0x2BC);
    u16 r30 = 0;
    u16 r29 = 0;
    u16 r28 = 0;
    int i;
    if (*(u32 *)arg0 & 0x10) {
        *(u16 *)(base + 0x370) = 0;
        *(u16 *)(base + 0x374) = 0;
        *(u16 *)(base + 0x372) = 0;
        *(u16 *)(base + 0x36E) = 0;
        *(u16 *)(base + 0x36C) = 0;
        *(u16 *)(base + 0x378) = 0;
        *(u16 *)(base + 0x376) = 0;
        *(u16 *)(base + 0x37A) = 0;
        return;
    }
    p = temp_r31;
    for (i = 0; i < 16; i++, p++) {
        int m = 1 << i;
        if (*(u16 *)(base + 0x370) & m) {
            u32 t = p[0x10];
            if (t <= temp_r31[0x20] && t < 12) {
                r30 |= m;
            }
            p[0x10] = 0;
            p[0] = 0;
        } else {
            if (*(u16 *)(base + 0x36E) & m) {
                p[0] = p[0] + 1;
                if (p[0] <= 0x10 && (*(u16 *)(base + 0x378) & m)) {
                    r30 |= m;
                }
            } else {
                p[0] = 0;
            }
            p[0x10] = p[0x10] + 1;
        }
        if (p[0x10] <= 4) {
            r29 |= m;
        }
        if (p[0] >= 3) {
            r28 |= m;
        }
    }
    if (temp_r31[0x21] < 0x3E8) {
        temp_r31[0x21] = temp_r31[0x21] + 1;
    }
    fn_8003ABBC(arg0, 0);
    if (*(u16 *)(base + 0x370) != 0) {
        temp_r31[0x20] = 0;
    } else {
        temp_r31[0x20] = temp_r31[0x20] + 1;
    }
    *(u16 *)(base + 0x37A) = r28;
    *(u16 *)(base + 0x376) = r29;
    *(u16 *)(base + 0x378) = r30;
}

void fn_8003AEAC(void *p, int unused) {
    u8 *obj = p;
    InputHist *h = (InputHist *)(obj + 0x2BC);
    u16 cur = *(u16 *)(obj + 0x36E) & 0x27F;
    u16 prev = *(u16 *)(obj + 0x370) & 0x27F;
    s32 n;
    int i;

    if (*(s16 *)(obj + 0x368) >= 0x3C && prev != 0) {
        h->head = 0;
        h->tail = 0;
        h->idle = 0;
        for (i = 0; i < 16; i++) {
            h->buf[i] = 0;
        }
    }
    if (prev != 0) {
        h->idle = 0;
    } else if (h->idle <= 0x3C) {
        h->idle++;
    }
    h->head %= 16;
    h->tail %= 16;
    if ((prev & 0x27F) || ((n = cur & 0xF) != 0 && (h->buf[h->tail] & 0xF) != n)) {
        h->tail++;
        h->tail %= 16;
        if (h->tail == h->head) {
            h->head++;
            h->head %= 16;
        }
        h->buf[h->tail] = cur;
    }
}

void fn_8003B01C(void *arg0, int arg1) {
    u16 fn_8003A930(void *, int);
    u16 fn_8003FB54(s32, u16, M2C_UNK);
    s32 fn_800468F4(M2C_UNK);
    s32 var_r0;
    s32 *temp_r4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r31;
    s32 var_r3;
    u16 temp_r3_4;
    s32 var_r30;
    s32 var_r5;

    var_r31 = 0;
    var_r30 = 0;
    temp_r3 = fn_800468F4(0);
    if (!(M2C_FIELD(arg0, s32 *, 0) & 0x10)) {
        var_r30 = arg1;
        if ((M2C_FIELD(arg0, s32 *, 0x124) & 0x40) || (M2C_FIELD(arg0, s32 *, 0x128) & 0x10)) {
            var_r0 = temp_r3 + M2C_FIELD(arg0, s32 *, 0x18C);
        } else {
            var_r0 = temp_r3 + M2C_FIELD(arg0, s32 *, 0x190);
        }
        if (((var_r0 << 16) >> 16) < 0) {
            var_r3 = 0;
        } else {
            var_r3 = 1;
        }
        var_r31 = var_r3;
        if (M2C_FIELD(arg0, s32 *, 0x134) & 0x2000) {
            var_r31 = !var_r3;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x10) == 0) {
            var_r30 = fn_8003A930(lbl_801AA6A0 + (M2C_FIELD(arg0, s32 *, 4) * 0x10) + 0x914, arg1);
            if (var_r31 != 0) {
                arg1 = var_r30 & 0xFFFFFFFC;
                if (var_r30 & 2) {
                    arg1 |= 1;
                }
                if (var_r30 & 1) {
                    arg1 |= 2;
                }
                var_r30 = arg1;
            }
            if (!(M2C_FIELD(arg0, s32 *, 0x128) & 0x400000) && ((M2C_FIELD(arg0, s32 *, 0x11C) & 1) || (var_r30 & 0x80))) {
                var_r30 |= 0x400;
            }
        }
    }
    if ((M2C_FIELD(arg0, s32 *, 0x11C) & 1) && (var_r30 & 2)) {
        var_r30 |= 0x80;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x128);
    if (temp_r3_2 & 0x80000000) {
        var_r30 &= ~0x3A0F;
    }
    if (temp_r3_2 & 0x20000) {
        var_r30 &= 0x3A0F;
    }
    if (var_r31 != 0) {
        var_r30 |= 0x100;
    }
    var_r5 = fn_8003FB54(M2C_FIELD(arg0, s32 *, 4), var_r30, 0);
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x3C);
    if (temp_r4 != NULL) {
        temp_r3_3 = *temp_r4;
        if (temp_r3_3 & 0x40000) {
            *temp_r4 = temp_r3_3 & 0xFFFBFFFF;
            var_r5 &= ~0x3A7F;
        }
    }
    M2C_FIELD(arg0, u16 *, 0x36C) = (u16) M2C_FIELD(arg0, u16 *, 0x36E);
    M2C_FIELD(arg0, u16 *, 0x36E) = var_r5;
    M2C_FIELD(arg0, u16 *, 0x372) = (u16) (var_r5 & (var_r5 ^ M2C_FIELD(arg0, u16 *, 0x36C)));
    temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x36C);
    M2C_FIELD(arg0, u16 *, 0x374) = (u16) (temp_r3_4 & (var_r5 ^ temp_r3_4));
    M2C_FIELD(arg0, u16 *, 0x370) = (u16) M2C_FIELD(arg0, u16 *, 0x372);
}

void fn_8003B210(void *arg0) {
    char *p = arg0;
    fn_80008924(lbl_8017ED18, *(u16 *)(p + 0x36E), *(u16 *)(p + 0x370), *(u16 *)(p + 0x374), *(u16 *)(p + 0x376), *(u16 *)(p + 0x378), *(u16 *)(p + 0x37A));
}

extern char lbl_801FE100[];
void fn_8003B258(u8 *arg0) {
    u8 *base = arg0 + 0x2bc;
    u8 buf[8];
    u8 buf2[4];
    s32 idx;
    s32 i = 0;
    idx = *(s16 *)(arg0 + 0x364) + 1;
    idx = idx % 16;
    for (; i < 16; i++) {
        u16 *e = (u16 *)(base + idx * 2 + 0x88);
        switch (*e & 0xF) {
        case 0: buf[0] = '-'; break;
        case 1: buf[0] = '6'; break;
        case 2: buf[0] = '4'; break;
        case 4: buf[0] = '8'; break;
        case 8: buf[0] = '2'; break;
        case 5: buf[0] = '9'; break;
        case 9: buf[0] = '3'; break;
        case 6: buf[0] = '7'; break;
        case 10: buf[0] = '1'; break;
        default: buf[0] = 'X'; break;
        }
        if (*e & 0x10) buf[1] = 'P'; else buf[1] = '-';
        if (*e & 0x20) buf[2] = 'K'; else buf[2] = '-';
        if (*e & 0x40) buf[3] = 'B'; else buf[3] = '-';
        if (*e & 0x200) buf[4] = 'G'; else buf[4] = '-';
        buf[5] = ' ';
        buf[6] = 0;
        fn_80008924((char *)buf);
        if (i == 7) {
            fn_80008924("\n");
        }
        idx++;
        idx = idx % 16;
    }
    fn_80008924("\n");
}

void fn_8003B440(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    *(u16 *)p = 0;
    if (arg1 == 0) {
        *(u16 *)p |= 1;
    }
    if (arg1 == 1) {
        *(u16 *)p |= 1;
    }
    *(s16 *)(p + 4) = arg1;
    *(s16 *)(p + 6) = 0;
    *(s16 *)(p + 8) = 0;
    fn_8003B510(arg0, arg2);
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x10) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2C) = 0x4B;
    *(s16 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5C) = 0;
}

void fn_8003B7E0(void) {

}

void fn_8003B7E4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 1);
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
}

void fn_8003B800(void *arg0, int arg1) {
    char *p = arg0;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x10) = 1;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x34) = 0;
    *(s16 *)(p + 0x2E) = 0;
    *(s16 *)(p + 0x30) = 0;
    *(s16 *)(p + 0x32) = 0x1E00;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5C) = 0;
    fn_80040EF0(arg0);
}

extern char lbl_8017ED68[];
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);
void fn_8003B880(u16 *arg0, s32 arg1, s32 arg2) {
    char buf[260];
    char *str = lbl_8017ED68;
    s32 n;
    s32 t;
    u16 flags = arg0[0];
    if (!(flags & 0x20)) {
        if (!(flags & 4)) {
            if (lbl_801AAFF8.f10 == 2) {
                fn_800A7B30(1);
                fn_800A73DC(0xFF8020FF);
                fn_800A71CC(0xE, 0xE);
                fn_800A76F0(arg1, arg2);
                fn_800A6BB0(str + 0x98);
                fn_800A7A8C(-2);
            }
        } else {
            t = *(s32 *)((char *)arg0 + 0x3C);
            n = t;
            if (t != 0) {
                if (n > 999) {
                    n = 999;
                }
                if (n == 1) {
                    fn_800ED4AC(buf, str + 0xA4, n);
                } else {
                    fn_800ED4AC(buf, str + 0xB4, n);
                }
                fn_800A7B30(1);
                fn_800A73DC(0xFF8020FF);
                fn_800A71CC(0xE, 0xE);
                fn_800A76F0(arg1, arg2);
                fn_800A6BB0(buf);
                fn_800A7A8C(-2);
            }
        }
    }
}

#pragma push
#pragma inline_depth(0)
void fn_8003B9B0(u16 *arg0, s32 arg1, s32 arg2) {
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n = ((s32 *)&lbl_801AAFF8)[0x12] + 1;
    u8 *p = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x664);
    s32 st;
    if (p == NULL) {
        return;
    }
    st = *(s32 *)(p + 8);
    if (*arg0 & 0x20) {
        return;
    }
    if (st >= 7 && st < 0xD) {
        return;
    }
    switch (lbl_801AAFF8.f10) {
    case 2:
    case 6:
    case 9:
        if (fn_800248B4()) {
            fn_800ED4AC(buf, str + 0xC8);
            fn_800A7B30(1);
            fn_800A73DC(0x40FF40FF);
            fn_800A71CC(0xE, 0xE);
            fn_800A76F0(arg1, arg2);
            fn_800A6BB0(buf);
            fn_800A7A8C(-2);
            return;
        }
        if (fn_80024858()) {
            fn_800ED4AC(buf, str + 0xD8);
            fn_800A7B30(1);
            fn_800A73DC(0x40FF40FF);
            fn_800A71CC(0xC, 0xE);
            fn_800A76F0(arg1, arg2);
            fn_800A6BB0(buf);
            fn_800A7A8C(-2);
            return;
        }
        fn_800ED4AC(buf, str + 0xE4, n);
        break;
    case 3:
    case 7:
    case 8:
        fn_800ED4AC(buf, str + 0xF0, n);
        break;
    case 5:
        fn_800ED4AC(buf, str + 0xE4, n);
        break;
    case 0:
    case 1:
    case 4:
    case 10:
    case 11:
    case 12:
    case 13:
    default:
        return;
    }
    fn_800A7B30(1);
    fn_800A73DC(0x40FF40FF);
    fn_800A71CC(0xE, 0xE);
    fn_800A76F0(arg1, arg2);
    fn_800A6BB0(buf);
    fn_800A7A8C(-2);
}
#pragma pop
void fn_8003BBAC(u8 *arg0, s16 arg1, s16 arg2) {
    extern s32 fn_800248B4();
    extern void fn_8003B9B0(void *, s16, s16, s32);
    extern void fn_800A6BB0(char *);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s16, s16);
    extern void fn_800ED4AC(char *, char *, ...);
    extern char lbl_8017EF04[];
    extern char lbl_8017EF1C[];
    char sp1C[0x10C];
    s32 t;
    s32 mins;
    s32 secs;
    s32 hund;
    s32 st;

    if (!(*(u16 *)arg0 & 0x20) && *(s32 *)((u8 *)&lbl_801AAFF8 + 0xC) != 6) {
        fn_8003B9B0(arg0, arg1, arg2, 0);
        if (fn_800248B4() == 0
            && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) != 2
            && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) != 5
            && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) != 9
            && *(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) != NULL) {
            st = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8);
            if (st < 6) {
                goto ok;
            }
            if (st < 0xD) {
                return;
            }
ok:
            t = *(s32 *)(arg0 + 0x58);
            if ((u32)t != 0) {
                mins = t / 60;
                secs = mins % 60;
                hund = ((t % 60) * 0x64) / 60;
                mins = mins / 60;
                if (mins == 0) {
                    fn_800ED4AC(sp1C, lbl_8017EF04, secs, hund);
                } else {
                    if (mins > 0x63) {
                        hund = 0x63;
                        mins = 0x63;
                        secs = 0x3B;
                    }
                    fn_800ED4AC(sp1C, lbl_8017EF1C, mins, secs, hund);
                }
                fn_800A73DC(-1);
                fn_800A71CC(0xE, 0xE);
                fn_800A76F0(arg1, arg2);
                fn_800A6BB0(sp1C);
            }
        }
    }
}

void fn_8003C22C(void *arg0, int arg1) {
    char *p = arg0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (*(s16 *)(p + 6) != 2) {
        fn_80021D74(arg0, 0);
        *(u16 *)p |= 2;
        *(u16 *)p &= ~0x40;
        if (arg1 == 0) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
        }
        if (g[3] == 0) {
            fn_80024BF0(arg0, 0);
        }
        if (g[0x12] != 0) {
            *(u16 *)p |= 8;
        }
        *(s16 *)(p + 6) = 1;
        if (!(g[0] & 2)) {
            *(s16 *)(p + 6) = 2;
        }
        fn_8003B800(arg0, arg1);
        fn_800244E0(*(s16 *)(p + 4), 0);
    }
}

void fn_80041418(s32, s32);
void fn_8003C320(void *arg0, s32 arg1) {
    char *p = arg0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (*(s16 *)(p + 6) != 2) {
        s32 t;
        fn_80021D74(arg0, 1);
        fn_800220C8(arg0, arg1);
        fn_8008F5E8(0x300, 6, 0x7F00, 0);
        *(s16 *)(p + 6) = 1;
        if (!(g[0] & 2)) {
            *(s16 *)(p + 6) = 2;
        }
        t = *(s32 *)(p + 0x58);
        *(s32 *)(p + 0x18) = 0;
        *(s32 *)(p + 0x38) = 0;
        *(s32 *)(p + 0x3C) = 0;
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x44) = 0;
        *(s32 *)(p + 0x48) = 0;
        *(s32 *)(p + 0x4C) = 0;
        *(s32 *)(p + 0x50) = 0;
        *(s32 *)(p + 0x54) = *(s32 *)(p + 0x54) + 1;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x5C) = 0;
        *(s16 *)(p + 0x10) = *(s16 *)(p + 0x10) + 1;
        *(s32 *)(p + 0x58) = t;
        fn_800244E0(*(s16 *)(p + 4), 0);
        if (fn_80024950(1) < 2) {
            fn_80041418(-0x14, 1);
        }
    }
}

extern char lbl_801FE108;
void fn_80024684(s32);
void fn_8003C42C(s32 arg0, s32 arg1) {
    s32 r;
    s16 st = *(s16 *)(arg0 + 6);
    GSt *g = &lbl_801AAFF8;
    if (st != 0 && st != 3) {
        switch (g->f10) {
        case 2:
            r = fn_8003DED8((void *)arg0, 1);
            if (*(s8 *)lbl_801AA12C == 0) {
                if (r >= 0) {
                    fn_8003E098(r, arg0, &lbl_801FE108, 1);
                }
            } else if (r >= 0) {
                fn_8003E098(r, arg0, lbl_801AA12C, 1);
            }
            /* fallthrough */
        case 6:
        case 9:
            switch (arg1) {
            case 0:
                *(s16 *)(arg0 + 6) = 3;
                *(s32 *)(arg0 + 0x18) = -1;
                if (fn_80024950(0) != 0) {
                    *(s32 *)(arg0 + 0x18) = 0x474;
                }
                break;
            case 1:
                fn_8003C55C((void *)arg0, 1);
                break;
            }
            break;
        case 5:
            *(s16 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x18) = 0;
            fn_80024684(1);
            break;
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        }
    }
}

void fn_8003C55C(void *arg0, s32 arg1) {
    s32 flag = arg1;
    Unk8003C55C *p = arg0;
    s32 pad[2];
    if (p->count != 0) {
        fn_800220C8(p, flag);
        fn_80021D90(p, flag);
        p->flags &= 1;
        p->count = 0;
        p->field18 = 0;
        if (flag != 0) {
            p->flags |= 0x10;
            if (fn_80024BA8(0) == 0) {
                fn_80024684(1);
            }
        }
    }
}

void fn_8003C5F8(void *arg0, int arg1) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (*(u16 *)arg0 & 1) {
        if ((g[0] & 1) || ((*(s16 *)((char *)arg0 + 6) != 3) && (fn_800249F4(0) == 1)) || (fn_800248B4() != 0) || (fn_800248F0() != 0)) {
            fn_8003BD6C(arg0, 1, arg1);
            return;
        }
        fn_8003BD6C(arg0, 0, arg1);
    }
}

void fn_8003CC08(s32 *p, s16 *q, s32 arg2) {
    p[0] = 1;
    p[2] = 0;
    p[3] = 0;
    p[8] = 0;
    p[10] = 0x64;
    p[11] = 0;
    p[12] = arg2;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    if (q != NULL) {
        p[1] = q[2];
        p[3] = q[4];
        p[4] = q[7];
        p[5] = q[2];
        p[6] = q[5];
        p[7] = q[6];
        p[0x47] = *(s32 *)((char *)q + 0x1C);
        p[10] = q[0x16];
        p[11] = (s32)q;
    }
    p[0x12] = 0;
    p[0x15] = 0;
    p[0x16] = 0;
    p[0x17] = 0;
    p[0x13] = 0;
    p[0x14] = 0;
    p[0x1E] = 0;
    p[0x21] = 0;
    p[0x22] = 0;
    p[0x23] = 0;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x2A] = 0;
    p[0x2D] = 0;
    p[0x2E] = 0;
    p[0x2F] = 0;
    p[0x2B] = 0;
    p[0x2C] = 0;
    p[0x36] = 0;
    p[0x39] = 0;
    p[0x3A] = 0;
    p[0x3B] = 0;
    p[0x37] = 0;
    p[0x38] = 0;
    p[0x206] = 0;
    p[0x41] = 0;
    p[0x42] = 0;
    p[0x43] = 0;
}

#pragma dont_inline on
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern void *fn_8006C780(void *, s32, s32);
    extern void fn_8003CC08(void *, s32, void *, s32);
    extern s32 lbl_801FE110;
    extern void *memset(void *, int, u32);
    u8 sp24[0x100];
    u8 *r24;
    u8 *r23;
    fn_80036D40(sp24, 1, arg2, 0, 0, &lbl_801FE110);
    if (arg2 == 0) {
        return NULL;
    }
    switch (arg0) {
    case 0:
        fn_8000F094(0x04002000);
        break;
    case 1:
        fn_8000F094(0x08002000);
        break;
    case 2:
        fn_8000F094(0x10002000);
        break;
    case 3:
        fn_8000F094(0x20002000);
        break;
    }
    r23 = fn_8006C780(sp24, 0xD, 0);
    fn_8000F094(0);
    if (r23 == NULL) {
        return r23;
    }
    r24 = *(u8 **)(*(u8 **)(r23 + 0x18) + 0x50);
    memset(r24, 0, 0x82C);
    ((u8 **)((u8 *)&lbl_801AAFF8 + 0x668))[arg0] = r24;
    fn_8003CC08(r24, 0, r23, 0);
    *(s32 *)(r24 + 4) = arg0;
    *(s32 *)(r24 + 0xC) = arg6;
    *(s32 *)(r24 + 0x10) = arg1;
    *(s32 *)(r24 + 0x14) = arg0;
    *(s32 *)(r24 + 0x18) = arg2;
    *(s32 *)(r24 + 0x1C) = arg3;
    *(s32 *)(r24 + 0x11C) = arg4;
    *(s32 *)(r24 + 0x28) = arg5;
    return r23;
}

void fn_8003CFB0(u8 *p, s32 arg1) {
    void fn_8003AA6C(u8 *, s32);
    void fn_8001B6A4(u8 *, s32);
    void fn_80036224(u8 *, s32);
    void fn_80034198(u8 *, s32);
    void fn_80022DCC(u8 *, s32);
    void fn_80022774(u8 *, s32);
    void fn_800415E4(u8 *, s32);
    void fn_800393D8(u8 *, s32);
    void fn_8001E430(u8 *, s32);
    if (arg1 == 0) {
        *(s32 *)(p + 0x20) = 0;
    } else if (*(u32 *)(p + 0x134) & 0x8000) {
        if (*(s32 *)(p + 0x20) / 16 == 3) {
            fn_8001E7E4(p, 0x33, 0);
        } else {
            *(s32 *)(p + 0x264) = 0;
            *(s32 *)(p + 0x260) = 0;
            *(s32 *)(p + 0x20) = 0;
        }
    }
    *(u32 *)p &= 0x206007;
    fn_8003AA6C(p, arg1);
    fn_8001B6A4(p, arg1);
    fn_80036224(p, arg1);
    fn_80034198(p, arg1);
    fn_80022DCC(p, arg1);
    if (!(*(u32 *)p & 4)) {
        fn_80022774(p, 0);
        fn_800415E4(p, 0);
        *(s32 *)(p + 0x24) = 0;
        if (lbl_801AAFF8.f10 == 8 || lbl_801AAFF8.f10 == 9) {
            *(s32 *)(p + 0x24) = ((GEnt8003C *)&lbl_801AAFF8)[*(s32 *)(p + 4)].f104;
        }
    }
    fn_800393D8(p, arg1);
    if (*(s32 *)(p + 0x20) / 16 == 3) {
        fn_8001E7E4(p, 0x33, 0);
    } else {
        fn_8001E430(p, -1);
    }
    if (*(s32 *)(p + 0x24) + 1 >= *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58)) {
        *(u32 *)p |= 0x4000;
    }
    *(f32 *)(p + 0x110) = 0.0f;
    *(f32 *)(p + 0x114) = 0.0f;
    *(f32 *)(p + 0x118) = 0.0f;
    *(s32 *)(p + 0x7F4) = -1;
    *(s32 *)(p + 0x7F8) = -1;
    *(s32 *)(p + 0x7FC) = -1;
    *(s32 *)(p + 0x800) = -1;
    *(s32 *)(p + 0x804) = -1;
    *(s32 *)(p + 0x808) = -1;
    *(s32 *)(p + 0x80C) = -1;
    *(s32 *)(p + 0x810) = -1;
    *(s32 *)(p + 0x814) = 0;
    *(u32 *)p |= 4;
}

#pragma dont_inline reset
extern void fn_80039694(void *, int);
extern void fn_8003B01C(void *, int);
extern void fn_8003AC74(void *, int);
extern void fn_8003AEAC(void *, int);
extern void fn_8001B820(void *, int);
extern void fn_8002277C(void *, int);
extern void fn_800415EC(void *, int);
extern void fn_8001B978(void *, int);
void fn_8003D19C(u8 *arg0) {
    u32 *p;
    int i;
    for (i = 0; i < 4; i++) {
        p = *(u32 **)(arg0 + i * 0x30 + 0x48);
        if (p != NULL) {
            *p |= 1;
        }
    }
    fn_80039694(arg0, 0);
    fn_8003B01C(arg0, fn_80022E94(arg0, 0));
    fn_8003AC74(arg0, 0);
    fn_8003AEAC(arg0, 0);
    fn_8001B820(arg0, 0);
    fn_8002277C(arg0, 0);
    fn_800415EC(arg0, 0);
    fn_8001B978(arg0, 0);
    *(u32 *)arg0 &= ~0x200;
}

extern void fn_8001CEF0(void *, s32, s32);
extern s32 fn_80036564(void *, s32);
extern void fn_8003999C(void *, s32);
extern void fn_80042280(void *, s32);
void fn_8003D2A4(void *arg0) {
    M2C_UNK fn_8001BD6C(M2C_UNK);
    M2C_UNK fn_8001BE00(void *, M2C_UNK);
    M2C_UNK fn_8001BE98(void *, M2C_UNK);
    M2C_UNK fn_8001CEF0(void *, s32, s32);
    s32 fn_80036564(void *, M2C_UNK);
    M2C_UNK fn_8003999C(void *, M2C_UNK);
    M2C_UNK fn_80042280(void *, M2C_UNK);
    s32 temp_r30;
    s32 temp_r31;

    temp_r30 = M2C_FIELD(arg0, s32 *, 0x124);
    fn_8001BD6C(0);
    fn_80042280(arg0, 0);
    temp_r31 = fn_80036564(arg0, 0);
    fn_8003999C(arg0, 0);
    fn_8001BE00(arg0, 0);
    fn_8001BE98(arg0, 0);
    fn_8001CEF0(arg0, temp_r30, temp_r31);
}

void fn_8003D338(u32 *arg0) {
    extern void fn_8001C42C(u32 *, s32);
    extern void fn_80036B00(u32 *, s32);
    extern void fn_80039448(u32 *, s32);
    extern void fn_80039CC0(u32 *, s32);
    extern void fn_8003A030(u32 *, s32);
    fn_8001C42C(arg0, 0);
    fn_80036B00(arg0, 0);
    fn_8003A030(arg0, 0);
    fn_80039CC0(arg0, 0);
    fn_80039448(arg0, 0);
    *arg0 &= ~0x400;
}

void fn_8003D3A4(void *p, s32 arg1) {
    typedef struct F3D3A4 {
        char pad0[4]; s32 unk4; char pad8[0x100]; u32 *unk108; char pad10C[0x1C]; u32 unk128; char pad12C[8]; u32 unk134;
    } F3D3A4;
    F3D3A4 *arg0 = p;
    s16 var_r4;
    if (arg1 == 0) {
        fn_80011750((void *)arg0->unk108);
        ((void (*)(void *, s32))fn_80039488)(arg0, 0);
        fn_800345F8((u8 *)arg0, 0);
        return;
    }
    *arg0->unk108 &= ~1;
    switch (arg0->unk4) {
    case 0: var_r4 = lbl_801AA188[0x14 / 2]; break;
    case 1: var_r4 = lbl_801AA188[0x16 / 2]; break;
    case 2: var_r4 = lbl_801AA188[0x18 / 2]; break;
    case 3: var_r4 = lbl_801AA188[0x1A / 2]; break;
    }
    if (!(var_r4 & 1)) {
        *arg0->unk108 |= 1;
    }
    if (arg0->unk128 & 2) {
        *arg0->unk108 |= 1;
    }
    if (arg0->unk134 & 0x400) {
        *arg0->unk108 |= 1;
    }
}

typedef void (*F2_3D4C4)(void *, s32);
extern void fn_80034208(void *, s32);
extern void fn_80034770(void *, s32);
extern void fn_800358AC(void *, s32);
void fn_8003D4C4(u8 *a) {
    extern void fn_8003A254();
    u8 *b = *(u8 **)(a + 0x38);
    if (b != 0 && *(u32 *)(b + 0x108) != 0) {
        if (!(*(u32 *)a & 0x400) && !(*(u32 *)b & 0x400)) {
            *(u32 *)a |= 0x400;
            *(u32 *)*(u8 **)(a + 0x38) |= 0x400;
            fn_80039F24(a, 0);
            fn_80039F24(*(u8 **)(a + 0x38), 0);
            fn_8003A254(a, 0);
            fn_8003A254(*(u8 **)(a + 0x38), 0);
            fn_80034208(a, 0);
            fn_80034770(a, 0);
            fn_800358AC(a, 0);
            if (*(u32 *)(a + 0x120) & 0x100) {
                if (!(*(u32 *)(a + 0x130) & 0x80000000)) {
                    *(u32 *)(a + 0x130) |= 0x80000000;
                }
            } else if (*(u32 *)(a + 0x130) & 0x80000000) {
                *(u32 *)(a + 0x130) &= 0x7FFFFFFF;
            }
            sync_3D4C4(*(u8 **)(a + 0x38));
        }
    }
    fn_800394EC((char *)a, 0);
    fn_8001DFAC(a);
}

void fn_8003D618(void) {

}

void fn_8003D8A4(D8A4_Obj *obj) {
    extern char lbl_801AA480[];
    void fn_800077F8(void *, void *);
    void fn_800BBA1C(u8 *);
    void fn_80010494(u32);
    u32 *p;
    int i;
    if (obj->unk48 == obj->unkD8) {
        obj->unkD8 = 0;
        obj->unkE0 = 0;
        obj->unkE4 = 0;
        obj->unkE8 = 0;
        obj->unkEC = 0;
    }
    p = (u32 *)obj;
    for (i = 0; i < 4; i++, p += 12) {
        if (p[0x48 / 4] != 0) {
            fn_800BBA1C((u8 *)p[0x48 / 4]);
            fn_80010494(p[0x48 / 4]);
        }
        if (p[0x50 / 4] != 0) {
            fn_800077F8(lbl_801A8760, (void *)p[0x50 / 4]);
        }
        if (p[0x54 / 4] != 0) {
            fn_80017030((u8 *)p[0x54 / 4], (u8 *)lbl_801AA480 + 0x30);
        }
        if (p[0x58 / 4] != 0) {
            fn_80017030((u8 *)p[0x58 / 4], (u8 *)lbl_801AA480 + 0x30);
        }
        if (p[0x5C / 4] != 0) {
            fn_80017030((u8 *)p[0x5C / 4], (u8 *)lbl_801AA480);
        }
    }
    fn_80034204(obj);
    if (obj->unk148 != 0) {
        fn_80017030((u8 *)obj->unk148, (u8 *)lbl_801AA480 + 0x30);
    }
    if (obj->unk2C != 0) {
        obj->unk2C->unk28 = 0;
    }
    *(u32 *)((u8 *)&lbl_801AAFF8 + obj->unk4 * 4 + 0x668) = 0;
}

s32 fn_8003D9D4(s32 a0, s32 arg1) {
    u32 arg0 = a0;
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&lbl_801AAFF8)[0x19A + i];
        if (p != 0 && arg0 != p && (*(u32 *)p & 1)) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = fn_80023E8C(i);
                break;
            }
        }
    }
    return res;
}

s32 fn_8003DB30(u32 arg0, s32 arg1) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&lbl_801AAFF8)[0x19A + i];
        if (p != 0 && arg0 != p && (*(u32 *)p & 1) && arg0 == ((u32 *)p)[0x38 / 4]) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = fn_80023E8C(i);
                break;
            }
        }
    }
    return res;
}

void fn_8003DCBC(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0x38) = arg1;
    if (arg1 == NULL) {
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg1, s32 *, 0x30);
}

s32 fn_8003DCE0(s32 unused) {
    s32 n = 0;
    s32 i;
    s32 **g = (s32 **)&lbl_801AAFF8;
    for (i = 0; i < 4; i++) {
        s32 *e = g[0x668 / 4 + i];
        if (e != NULL && (*e & 1)) n++;
    }
    return n;
}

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
        fn_800EF0E8(p, &lbl_801FE120);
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
    extern u8 lbl_801AA6A0[];
    extern s32 lbl_801FF538;
    extern s32 lbl_801FF53C;
    u8 *arg0 = a0;
    s32 i;
    s32 end;
    s32 *p;
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && *(u32 *)((u8 *)lbl_801AA12C + 0x54) != 0) {
        return -1;
    }
    switch (arg1) {
    case 0:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        for (p = (s32 *)lbl_801AA6A0 + i * 7 + 0xEC / 4; i < end; i++, p += 7) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)p[3]) return i;
        }
        break;
    case 1:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        for (p = (s32 *)lbl_801AA6A0 + i * 7 + 0x204 / 4; i < end; i++, p += 7) {
            if (*(s32 *)(arg0 + 0x3C) >= p[4]) return i;
        }
        break;
    case 2:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        for (p = (s32 *)lbl_801AA6A0 + i * 7 + 0x434 / 4; i < end; i++, p += 7) {
            if (*(s32 *)(arg0 + 0x48) >= p[5]) return i;
        }
        break;
    case 3:
        i = lbl_801FF53C;
        end = lbl_801FF538 + lbl_801FF53C;
        for (p = (s32 *)lbl_801AA6A0 + i * 7 + 0x31C / 4; i < end; i++, p += 7) {
            if (*(u32 *)(arg0 + 0x58) <= (u32)p[3]) return i;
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
    if (idx < n) {
        if (idx < lbl_801FF53C) return;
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
}

s32 fn_8003E2E0(void *arg0) {
    return 0;
}

extern s32 lbl_801FF538;
extern s32 lbl_801FF53C;
extern void fn_8003DD68(void *, s32);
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
    s32 *p = lbl_801ABBE8;
    s32 *q = lbl_801ABBE8 + 0x104;
    s32 i;
    s32 *r;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
    q[6] = 0;
    q[7] = 0;
    lbl_801ABBE8[0x110] = (s32)arg0;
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

void fn_8003E4A0(s32 arg0) {
    extern char lbl_801A8760[];
    extern u8 lbl_801ABBE8[];
    extern s32 lbl_801ABFF8[];
    extern s32 lbl_801FF540[2];
    extern void fn_800077F8(void *, s32);
    u8 *p = lbl_801ABBE8;
    s32 i;
    u8 *q;
    s32 j;
    u8 *r;
    s32 k;
    lbl_801ABFF8[0] = 0;
    for (i = 0; i < 5; i++, p += 0xD0) {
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

void fn_8003F018(s32 idx, s16 a, s32 b) {
    extern S8003F018Dst lbl_801ABBE8[];
    extern u8 lbl_801ABFF8[];
    S8003F018Dst *e = &lbl_801ABBE8[idx];
    S8003F018Src *p0 = (S8003F018Src *)RP((u8 *)&lbl_801AAFF8, 0x668);
    S8003F018Src *p1 = (S8003F018Src *)RP((u8 *)&lbl_801AAFF8, 0x66c);
    u8 *q = RP(RP(lbl_801ABFF8, 0x30), 0x2c);
    e->f0 = b;
    e->f4 = a;
    e->f6 = (s16)RW(RP(lbl_801ABFF8, 0x30), 0x10);
    cp8003F018(e->fc, p0->f30->f18, e->f8);
    cp8003F018(e->f1c, p0->f48, e->f10);
    cp8003F018(e->f20, p0->f78, e->f14);
    if (p0->fd8 != 0 && p0->fd8 != p0->f48) {
        cp8003F018(e->f24, p0->fd8, e->f18);
    }
    cp8003F018(e->f34, p0->f50, e->f28);
    cp8003F018(e->f38, p0->f80, e->f2c);
    if (p0->fe0 != 0 && p0->fe0 != p0->f50) {
        cp8003F018(e->f3c, p0->fe0, e->f30);
    }
    cp8003F018(e->f4c, p0->f148, e->f40);
    cp8003F018(e->f5c, p1->f30->f18, e->f58);
    cp8003F018(e->f6c, p1->f48, e->f60);
    cp8003F018(e->f70, p1->f78, e->f64);
    if (p1->fd8 != 0 && p1->fd8 != p1->f48) {
        cp8003F018(e->f74, p1->fd8, e->f68);
    }
    cp8003F018(e->f84, p1->f50, e->f78);
    cp8003F018(e->f88, p1->f80, e->f7c);
    if (p1->fe0 != 0 && p1->fe0 != p1->f50) {
        cp8003F018(e->f8c, p1->fe0, e->f80);
    }
    cp8003F018(e->f9c, p1->f148, e->f90);
    if (q != 0) {
        cp8003F018(e->fac, RP(RP(q, 0xc), 0x18), e->fa8);
        cp8003F018(e->fb8, RP(q, 0x3c), e->fb0);
        cp8003F018(e->fbc, RP(q, 0x44), e->fb4);
        cp8003F018(e->fc8, RP(q, 0x48), e->fc0);
        cp8003F018(e->fcc, RP(q, 0x4c), e->fc4);
    }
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
extern u32 fn_80159278();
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

void fn_800406B0(void *arg) {
    u8 *arg0 = arg;
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = lbl_8017F0A0;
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
    s16 *t = lbl_8017F0A0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    u8 *p;
    s16 *q;
    s32 i;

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
            *(s16 *)(p + 0xB0) = ((T10_8004082C *)t)->v[(u32)i % 7];
            *(s16 *)(p + 0xB2) = *q;
        }
        p += 0xC;
        q++;
    }
    *(u32 *)((u8 *)arg0 + 0xAC) |= 1;
    arg0->ent[g[0x10]].v |= 2;
}

void fn_8004097C(void *arg) {
    u8 *arg0 = arg;
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *base = lbl_8017F0A0;
    s16 *q;
    s16 *r;
    s16 *r6;
    u8 *e;
    s32 i;
    if (*(s32 *)(g + 0x40) == 0) {
        *(s32 *)(g + 0x40) = 2;
    } else {
        *(s32 *)(g + 0x40) = 10;
    }
    fn_80040E70(base + 8, 8, 0);
    fn_80040E70(base + 0x1C, 14, 0);
    e = arg0;
    q = base + 8;
    r = base + 0x1C;
    r6 = base + 0x76;
    for (i = 0; i < *(s32 *)(g + 0x40); i++) {
        if (i == *(s32 *)(g + 0x40) - 1) {
            *(s16 *)(e + 0xB0) = 10;
            *(s16 *)(e + 0xB2) = 15;
        } else if (i == *(s32 *)(g + 0x40) - 2) {
            *(s16 *)(e + 0xB0) = 9;
            *(s16 *)(e + 0xB2) = 4;
        } else {
            *(s16 *)(e + 0xB0) = *q;
            *(s16 *)(e + 0xB2) = *r;
        }
        *(s16 *)(e + 0xB4) = (s16)(r6[0x40] << 4);
        r6++;
        q++;
        r++;
        e += 0xC;
    }
    *(u32 *)(arg0 + 0xAC) |= 1;
    {
        u8 *t = arg0 + *(s32 *)(g + 0x40) * 0xC;
        *(u32 *)(t + 0x94) |= 2;
    }
    {
        u8 *t = arg0 + *(s32 *)(g + 0x40) * 0xC;
        *(u32 *)(t + 0xA0) |= 6;
    }
}

void fn_80040E70();
void fn_80040AD8(u8 *arg0) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    u32 *w = (u32 *)(arg0 + 0xAC) + *(s16 *)(arg0 + 0x34) * 3;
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
        s32 *dst;
        s32 i;
        s16 *src = lbl_8017F0F4;
        fn_80040E70(src, 0x10, 0);
        for (i = 0, dst = g; i < g[0x5C / 4]; i++, dst++) {
            dst[0x74 / 4] = *src++;
        }
    }
}

void fn_80040AD8();
void fn_80040BC4(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *g = (u8 *)&lbl_801AAFF8;
    s16 *p = lbl_8017F0A0;
    s16 idx = lbl_801AA12C[2];
    s16 *q;
    s16 *r;
    u8 *e;
    s32 i;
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
    u8 *arg0 = arg;
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 sel = lbl_801AA12C[2];
    s16 *p = lbl_8017F0A0;
    s16 *q;
    s16 *q2;
    s16 *r;
    u8 *e;
    s32 i;
    if (*(s32 *)(g + 0x40) == 0) {
        *(s32 *)(g + 0x40) = 2;
    } else {
        *(s32 *)(g + 0x40) = 6;
    }
    fn_80040E70(p, 7, 0);
    fn_80040E70(p + 0x10, 12, 0);
    *(s32 *)(arg0 + 0x16C) = p[0x1B];
    q = p + 0x10;
    e = arg0;
    q2 = q;
    r = (s16 *)((u8 *)p + sel * 32 + 0xEC);
    for (i = 0; i < *(s32 *)(g + 0x40); i++) {
        *(s16 *)(e + 0xB0) = *p++;
        *(s16 *)(e + 0xB2) = *q2++;
        *(s16 *)(e + 0xB4) = (s16)(*r++ << 4);
        e += 0xC;
    }
    *(u32 *)(arg0 + 0xAC) |= 1;
    {
        u8 *t = arg0 + *(s32 *)(g + 0x40) * 0xC;
        *(u32 *)(t + 0xA0) |= 6;
    }
    {
        s32 *d = (s32 *)g;
        for (i = 0; i < *(s32 *)(g + 0x5C); i++) {
            d[0x74 / 4] = *q++;
            d++;
        }
    }
}

extern s32 fn_8003F258(s32, s32);
extern s32 fn_8003EAFC(s32, s32);
extern u32 fn_80159278();
void fn_80040E70(s16 *arg0, s32 arg1) {
    s16 *p = arg0;
    s32 i;
    s32 pad[2];
    for (i = 0; i < arg1 - 1; i++) {
        s32 r = i + (((s32)fn_80159278() >> 8) % (arg1 - i));
        s16 t = *p;
        s16 *q = arg0 + r;
        *p = *q;
        p++;
        *q = t;
    }
}

void fn_80040EF0(u8 *arg0, s32 arg1) {
    O40EF0 *p = (O40EF0 *)arg0;
    GSt *g = &lbl_801AAFF8;
    s32 i;
    s32 j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            p->e[j].a = 0;
            p->e[j].b[0] = 0;
            p->e[j].b[1] = 0;
            p->e[j].b[2] = 0;
            p->e[j].b[3] = 0;
        }
        p = (O40EF0 *)((u8 *)p + 0x60);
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
    typedef struct E800410A0 { u8 pad[0xBE]; s16 a; s16 b; } E800410A0;
    extern s32 fn_80024858(void);
    extern s32 fn_80024928(void);
    extern void fn_8004082C(u8 *, s32);
    extern void fn_80040AD8(u8 *, s32);
    extern void fn_800239C4(s32);
    extern s16 lbl_801AA12C[];
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *b;
    s16 *p = (s16 *)(g + 0xAA);
    u8 *c;
    E800410A0 *t;
    if (*(s16 *)(g + 0xAA) == 2) {
        c = g + 0xA4;
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        c = g + 0x214;
    }
    if (*(s32 *)(g + 0x10) == 5) {
        if (fn_80024858() != 0) {
            *(s32 *)(g + 0x9C) |= 4;
            return 1;
        }
        if (fn_80024928() != 0) {
            fn_8004082C(c, arg0);
        }
        *(s16 *)(c + 0x34) += 1;
        g = (u8 *)&lbl_801AAFF8;
        if (*p == 2) {
            b = g + 0xA4;
        }
        if (*(s16 *)(g + 0x21A) == 2) {
            b = g + 0x214;
        }
        *(s32 *)(g + 0x48) = *(s16 *)(b + 0x34);
        *(u8 **)(g + 0xA0) = (u8 *)(b + 0xAC) + (*(s16 *)(b + 0x34) % *(s32 *)(g + 0x40)) * 0xC;
        *(s32 *)(g + 0x44) = *(s16 *)(*(u8 **)(g + 0xA0) + 4);
        *(s32 *)(g + 0x30) = *(s16 *)(*(u8 **)(g + 0xA0) + 6);
        fn_800239C4(arg0);
        return 0;
    }
    if (*(s32 *)(g + 0x10) == 2) {
        if (*(s16 *)(c + 0x34) == 3 && *(s32 *)(c + 0x50) >= 4 && *(s16 *)(c + 0x10) == 1 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 8)) {
            t = (E800410A0 *)(c + *(s16 *)(c + 0x34) * 0xC);
            t->a = 9;
            t = (E800410A0 *)(c + *(s16 *)(c + 0x34) * 0xC);
            t->b += 0x10;
        }
    }
    if (fn_80024858() != 0) {
        *(s32 *)(g + 0x9C) |= 4;
        return 1;
    }
    *(s16 *)(c + 0x34) += 1;
    if (*(s32 *)(g + 0x10) == 9) {
        fn_80040AD8(c, arg0);
    }
    g = (u8 *)&lbl_801AAFF8;
    if (*p == 2) {
        b = g + 0xA4;
    }
    if (*(s16 *)(g + 0x21A) == 2) {
        b = g + 0x214;
    }
    *(s32 *)(g + 0x48) = *(s16 *)(b + 0x34);
    *(u8 **)(g + 0xA0) = (u8 *)(b + 0xAC) + (*(s16 *)(b + 0x34) % *(s32 *)(g + 0x40)) * 0xC;
    *(s32 *)(g + 0x44) = *(s16 *)(*(u8 **)(g + 0xA0) + 4);
    *(s32 *)(g + 0x30) = *(s16 *)(*(u8 **)(g + 0xA0) + 6);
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
    s16 v;
    if (g[4] == 5) {
        g[0x14] = g[0x12] * 12;
    } else if (g[4] == 7) {
        g[0x14] = 0xFF;
    } else {
        v = *(s16 *)(g[0x28] + 8);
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

extern char lbl_8017F380[], lbl_8017F398[], lbl_8017F3B0[];
extern f32 lbl_802006E8;
extern f32 fn_80103CB4(f32 *, f32 *);
void fn_80041C20(char *arg0) {
    fn_80008924(lbl_8017F380, *(s32 *)(arg0 + 0x500), *(s16 *)(arg0 + 0x504), *(s16 *)(arg0 + 0x506));
}

void fn_80041C5C(char *arg0) {
    fn_80008924(lbl_8017F398, *(s32 *)(arg0 + 0x7E8), *(s16 *)(arg0 + 0x7EC), *(s16 *)(arg0 + 0x7EE));
}

void fn_80041C98(char *arg0) {
    fn_80008924(lbl_8017F3B0, *(s32 *)(arg0 + 0x7D8), *(s16 *)(arg0 + 0x7DC), *(s16 *)(arg0 + 0x7DE), *(s32 *)(arg0 + 0x2B0));
}

f32 fn_80041CD8(char *arg0, char *arg1) {
    f32 a[3], b[3], c[3];
    f32 *p;
    f32 d1, d2;
    p = (f32 *)(*(char **)(*(char **)(*(char **)(arg0 + 0x108) + 0x38) + 0x4E0) + 0x44);
    a[0] = p[3]; a[1] = p[7]; a[2] = p[11];
    p = (f32 *)(*(char **)(*(char **)(*(char **)(arg1 + 0x108) + 0x38) + 0x4E0) + 0x44);
    b[0] = p[3]; b[1] = p[7]; b[2] = p[11];
    p = (f32 *)(*(char **)(*(char **)(*(char **)(arg1 + 0x108) + 0x38) + 0x2C4) + 0x44);
    c[0] = p[3]; c[1] = p[7]; c[2] = p[11];
    a[1] = lbl_802006E8;
    b[1] = lbl_802006E8;
    c[1] = lbl_802006E8;
    d1 = fn_80103CB4(a, b);
    d2 = fn_80103CB4(a, c);
    if (d1 > d2) {
        return d2;
    }
    return d1;
}

void fn_80042844(s32 *p) {
    f32 *f = (f32 *)p;
    f32 f1, f3, f2, f0;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = -1;
    p[8] = -1;
    p[9] = 0;
    p[10] = 4;
    p[11] = 4;
    p[0x10] = 0;
    p[0x11] = 0;
    p[0x12] = 0;
    p[0x13] = 0;
    f3 = lbl_80200708;
    f[0xC] = f3;
    f[0xD] = f3;
    f[0xE] = f3;
    f[0xF] = f3;
    p[0x14] = 0;
    f2 = lbl_8020070C;
    f[0x15] = f2;
    f[0x16] = f2;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x25] = 0x438E;
    p[0x21] = 0;
    p[0x22] = 0;
    p[0x23] = 0;
    p[0x24] = 0;
    f[0x35] = f2;
    f[0x36] = f2;
    f[0x37] = f2;
    f[0x29] = f2;
    f1 = lbl_80200710;
    f[0x2A] = f1;
    f0 = lbl_80200714;
    f[0x2B] = f0;
    f[0x2C] = f2;
    f[0x2D] = f1;
    f[0x2E] = f2;
    f[0x26] = f2;
    f[0x27] = f2;
    f[0x28] = f3;
}

void fn_80042910(void) {

}

void fn_80103B58(s32, void *, void *);
void fn_80103B98(void *, void *);
f32 fn_80103BF4(void *);
void fn_80103B7C(void *, void *, f32);
s32 fn_8003DCE0(s32);
s32 fn_8003D9D4(s32, s32);
void fn_80042914(s32 arg0) {
    s32 fn_8003DCE0(s32);
    s32 fn_8003D9D4(s32, s32);
    s32 *p;
    s32 i;
    *(s32 *)(arg0 + 0x7C) = fn_8003DCE0(0);
    p = (s32 *)arg0;
    for (i = 0; i < *(s32 *)(arg0 + 0x7C); i++) {
        p[0x21] = fn_8003D9D4(0, i + 1);
        p++;
    }
}

void fn_80042988(s32 arg0, void *arg1) {
    extern f32 lbl_8020070C;
    extern f64 lbl_80200718;
    extern f64 lbl_80200720;
    extern f64 lbl_80200728;
    extern f64 lbl_80200730;
    void fn_80103B58(s32, void *, void *);
    void fn_80103310(void *, void *, f32);
    void fn_801038DC(void *, void *, void *);
    void fn_80103B98(void *, void *);
    f32 a[3];
    f32 b[3];
    char q[16];
    char m[48];
    f32 d;
    f64 t;
    fn_80103B58(arg0 + 0xB0, (void *)(arg0 + 0xA4), a);
    fn_80103B98(a, a);
    t = lbl_80200718;
    if (t - __fabs(a[1]) < lbl_80200720) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_8020070C) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_8020070C) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    fn_80103310(m, a, -*(s32 *)(arg0 + 0x40));
    fn_801038DC(m, b, q);
    fn_80103B98(q, arg1);
}

void fn_80042B80(s32 arg0, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f lbl_80178B38;
    extern f32 lbl_80200708, lbl_8020070C, lbl_80200740, lbl_80200744, lbl_80200748, lbl_8020074C;
    f32 fn_800F01A4(void);
    void fn_80103310(void *, void *, f32);
    void fn_80103888(void *, void *, void *);
    void fn_80103B58(s32, void *, void *);
    void fn_80103B7C(void *, void *, f32);
    void fn_80103B98(void *, void *);
    f32 fn_80103BF4(void *);
    void fn_80103C30(void *, void *);
    void fn_80103C50(void *, void *, void *);
    f32 sp48[12];
    V3f sp3C;
    V3f sp30;
    V3f sp24 = lbl_80178B38;
    f32 sp18[4];
    f32 b, a, c;
    if (lbl_8020070C != farg0 || lbl_8020070C != farg1) {
        fn_80103B58(arg0 + 0xB0, (void *)(arg0 + 0xA4), &sp3C);
        fn_80103B98(&sp3C, &sp3C);
        fn_80103C30(&sp3C, &sp24);
        a = fn_800F01A4();
        a = lbl_80200740 * a;
        b = lbl_80200744 * farg1;
        if (a + b > lbl_80200748) b = lbl_80200748 - a;
        if (a + b < lbl_80200708) b = lbl_80200708 - a;
        fn_80103C50(&sp24, &sp3C, &sp30);
        fn_80103B98(&sp30, &sp30);
        fn_80103310(sp48, &sp30, lbl_8020074C * b);
        fn_80103888(sp48, &sp3C, &sp3C);
        fn_80103B58(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp18);
        c = fn_80103BF4(sp18);
        b = c;
        fn_80103310(sp48, &sp24, lbl_8020074C * (lbl_80200744 * farg0));
        fn_80103888(sp48, &sp3C, &sp3C);
        fn_80103B7C(&sp3C, &sp3C, b);
        fn_80103B58(arg0 + 0xB0, &sp3C, (void *)(arg0 + 0xA4));
    }
}

void fn_80042D08(s32 arg0, f32 farg0, f32 farg1) {
    extern f32 lbl_80200708;
    extern f32 lbl_8020070C;
    extern f32 lbl_80200750;
    void fn_80103B58(s32, void *, void *);
    void fn_80103B98(void *, void *);
    f32 fn_80103BF4(void *);
    void fn_80103B7C(void *, void *, f32, f32);
    f32 sp24[3];
    f32 sp18[3];
    f32 len;
    if (lbl_8020070C != farg1) {
        fn_80103B58(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp24);
        fn_80103B98(sp24, sp24);
        fn_80103B58(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp18);
        len = fn_80103BF4(sp18);
        fn_80103B7C(sp24, sp24, len * (lbl_80200708 - (lbl_80200750 * farg1)), lbl_80200750);
        fn_80103B58(arg0 + 0xB0, sp24, (void *)(arg0 + 0xA4));
    }
}

s32 fn_8004463C(Fn4463C *a, char *b, char *c) {
    extern void fn_800451C0(void *, s32);
    extern u32 fn_80159278();
    extern f32 lbl_80200758;
    extern f32 lbl_80200760;
    extern f32 lbl_8020076C;
    extern f32 lbl_80200770;
    if (b == NULL) {
        return 0;
    }
    if (c == NULL) {
        return 0;
    }
    if (*(u32 *)(b + 0x124) & 0x80000000) {
        if (!(a->flags & 0x60000)) {
            a->flags ^= 0x800;
        }
        a->flags |= 0x40000;
    } else if (*(u32 *)(c + 0x124) & 0x80000000) {
        if (!(a->flags & 0x60000)) {
            a->flags ^= 0x800;
        }
        a->flags |= 0x20000;
    } else {
        a->flags &= 0xFFF9FFFF;
    }
    if (*(u32 *)(b + 0x120) & 0x04000000) {
        a->flags |= 0x10;
    }
    if (*(u32 *)(c + 0x120) & 0x04000000) {
        a->flags |= 0x10;
    }
    if (((*(u32 *)(b + 0x120) & 0x40000000) && (*(u32 *)(c + 0x120) & 0x100000)) ||
        ((*(u32 *)(c + 0x120) & 0x40000000) && (*(u32 *)(b + 0x120) & 0x100000))) {
        if (!(a->flags & 0x600) && lbl_80200708 == a->f38 && a->i48 == 0 && !(a->flags & 0x100)) {
            a->flags |= 0x110;
            if ((*(u32 *)(b + 0x124) & 0x40000) || (*(u32 *)(c + 0x124) & 0x40000)) {
                if ((fn_80159278() >> 8) & 1) {
                    a->f38 = lbl_8020076C;
                } else {
                    a->f38 = lbl_80200770;
                }
            } else if ((fn_80159278() >> 8) & 1) {
                a->f38 = lbl_80200758;
            } else {
                a->f38 = lbl_80200760;
            }
            a->i48 = 0x1555;
            if ((fn_80159278() >> 8) & 1) {
                a->i48 *= 2;
            }
            if ((fn_80159278() >> 8) & 1) {
                a->i48 *= -1;
            }
        }
    } else {
        if (a->flags & 0x100) {
            a->flags &= 0xFFFFFEFF;
            fn_800451C0(a, 0);
            a->f38 = lbl_80200708;
            a->i48 = 0;
        }
    }
    return 1;
}

s32 fn_80044850(s32 *arg0, void *arg1, f32 *arg2) {
    extern f32 lbl_8020070C;
    extern f32 lbl_80200710;
    extern f64 lbl_80200778;
    char *o = (char *)arg1;
    f32 sp20, sp24, sp28;
    f32 *m;
    arg2[0] = lbl_8020070C;
    arg2[1] = lbl_80200710;
    arg2[2] = lbl_8020070C;
    if (o == 0) {
        return 0;
    }
    if (*(void **)(o + 0x108) == 0) {
        return 0;
    }
    if (*arg0 & 0x200000) {
        arg2[0] = *(f32 *)(o + 0x17C);
        arg2[1] = *(f32 *)(o + 0x180);
        arg2[2] = *(f32 *)(o + 0x184);
        arg2[1] = lbl_80200778 + *(f32 *)(o + 0x154);
        return 1;
    }
    arg2[1] = lbl_80200778 + *(f32 *)(o + 0x154);
    m = (f32 *)(*(char **)(*(char **)(*(char **)(o + 0x108) + 0x38) + 0x2C4) + 0x44);
    sp20 = m[3];
    sp24 = m[7];
    sp28 = m[11];
    if (*(u32 *)(o + 0x120) & 0x40100000) {
        arg2[0] = sp20;
        arg2[1] = sp24;
        arg2[2] = sp28;
        if (arg2[1] < lbl_80200778 + *(f32 *)(o + 0x154)) {
            arg2[1] = lbl_80200778 + *(f32 *)(o + 0x154);
        }
    } else if (*(u32 *)(o + 0x124) & 0x40000) {
        arg2[0] = sp20;
        arg2[1] = sp24;
        arg2[2] = sp28;
        if (arg2[1] < lbl_80200778 + *(f32 *)(o + 0x154)) {
            arg2[1] = lbl_80200778 + *(f32 *)(o + 0x154);
        }
    } else {
        arg2[0] = *(f32 *)(o + 0x17C);
        arg2[1] = *(f32 *)(o + 0x180);
        arg2[2] = *(f32 *)(o + 0x184);
        arg2[1] = lbl_80200778 + *(f32 *)(o + 0x154);
    }
    return 1;
}

void fn_80045430(void *arg0, s32 arg1) {
    extern f32 lbl_80200708;
    f32 z;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    z = lbl_80200708;
    M2C_FIELD(arg0, f32 *, 0x34) = z;
    M2C_FIELD(arg0, f32 *, 0x30) = z;
    M2C_FIELD(arg0, f32 *, 0x38) = z;
    M2C_FIELD(arg0, f32 *, 0x3C) = z;
}

void fn_80045464(s32 *p, s32 arg1) {
    extern void fn_800430E8(void *, s32);
    extern void fn_80043DB8(void *, s32);
    extern void fn_80044180(void *, s32);
    extern void fn_800449CC(void *, s32);
    extern void fn_800451C0(void *, s32);
    extern u8 lbl_801A8C74[];
    extern s16 lbl_801AA188[];
    extern s16 lbl_801AA1F8[];
    if (lbl_801AA188[0] >= 3) {
        switch (p[1]) {
        case 2:
            fn_80044180(p, arg1);
            break;
        case 0:
        case 1:
        case 3:
            break;
        }
    }
    if (lbl_801AA188[0] != 0) {
        if (*(u32 *)(lbl_801A8C74 + 0x68) & 0x10) {
            p[0] ^= 0x20;
        }
        if (lbl_801AA1F8[0] == 0xF || (p[0] & 0x20)) {
            fn_800451C0(p, 1);
            fn_800430E8(p, arg1);
            return;
        }
    }
    if (lbl_801AA1F8[0] == 0) {
        if (p[2] == 0 || (p[0] & 0x80)) {
            p[2]++;
            switch (p[1]) {
            case 3:
                fn_800451C0(p, 0);
                break;
            case 0:
            case 1:
            case 2:
                break;
            }
            p[0] &= ~0x80;
        }
        switch (p[1]) {
        case 0:
            fn_800430E8(p, arg1);
            break;
        case 2:
            fn_80043DB8(p, arg1);
            break;
        case 3:
            fn_800449CC(p, arg1);
            break;
        }
    }
}

void fn_800455E8(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    extern f32 lbl_80200764;
    extern f64 lbl_80200808;
    extern f32 lbl_80200810;
    void fn_801436D0(void *, V3_455E8 *);
    void fn_8014373C(void *, V3_455E8 *);
    void fn_801437A8(V3_455E8 *);
    void fn_80143814(void *, V3_455E8 *);
    f32 fn_801446C4(void *);
    void fn_80144888(void *, f32);
    f32 fn_80144C08(void *);
    void fn_80144C2C(void *, f32);
    V3_455E8 b, a, d;
    V3_455E8 *pd = &d;
    f32 t;

    fn_801437A8(&a);
    pd->x = ((V3_455E8 *)arg1)->x - a.x;
    pd->y = ((V3_455E8 *)arg1)->y - a.y;
    pd->z = ((V3_455E8 *)arg1)->z - a.z;
    pd->x = pd->x * farg0;
    pd->y = pd->y * farg0;
    pd->z = pd->z * farg0;
    a.x = a.x + pd->x;
    a.y = a.y + pd->y;
    a.z = a.z + pd->z;
    fn_801436D0(arg0, &b);
    pd->x = ((V3_455E8 *)arg2)->x - b.x;
    pd->y = ((V3_455E8 *)arg2)->y - b.y;
    pd->z = ((V3_455E8 *)arg2)->z - b.z;
    pd->x = pd->x * farg0;
    pd->y = pd->y * farg0;
    pd->z = pd->z * farg0;
    b.x = b.x + pd->x;
    b.y = b.y + pd->y;
    b.z = b.z + pd->z;
    if ((a.x == b.x) && (a.y == b.y) && (a.z == b.z)) {
        a.y = (f32) ((f64) a.y + lbl_80200808);
    }
    fn_80143814(arg0, &a);
    fn_8014373C(arg0, &b);
    t = fn_801446C4(arg0);
    fn_80144888(arg0, (farg0 * ((lbl_80200810 * (f32) arg3) - t)) + t);
    t = fn_80144C08(arg0);
    fn_80144C2C(arg0, (farg0 * ((lbl_80200764 * (f32) (arg4 / 2)) - t)) + t);
}

extern f32 lbl_80200834;
void fn_800455E8(void *, void *, void *, s32, s32, f32);
void fn_80045814(void *, void *, void *, s32, s32, f32);
s32 fn_80144210(void *);
void fn_80143408(void *);
void fn_80045AB4(void *arg0, void *arg1) {
    char *p = arg0;
    char *q = arg1;
    f32 f = *(f32 *)(p + 0x54);
    f32 s;
    if (*(u32 *)p & 0x10000) {
        f = lbl_80200708;
    }
    if (*(u32 *)p & 0x10) {
        *(u32 *)p &= ~0x10;
        f = lbl_80200708;
    }
    if (*(u32 *)p & 8) {
        fn_80045814(arg1, p + 0xA4, p + 0xB0, *(s32 *)(p + 0x40), *(s32 *)(p + 0x94), f);
    } else {
        fn_800455E8(arg1, p + 0xA4, p + 0xB0, *(s32 *)(p + 0x40), *(s32 *)(p + 0x94), f);
    }
    fn_80144210(arg1);
    fn_80143408(arg1);
    if (*(s32 *)(p + 0x2C) == 0) {
        *(s32 *)(p + 0x2C) = *(s32 *)(p + 0x28);
        s = lbl_80200834;
        *(f32 *)(p + 0xD4) = *(f32 *)(p + 0xD4) * s;
        *(f32 *)(p + 0xD8) = *(f32 *)(p + 0xD8) * s;
        *(f32 *)(p + 0xDC) = *(f32 *)(p + 0xDC) * s;
        *(f32 *)(q + 0x60) += *(f32 *)(p + 0xD4);
        *(f32 *)(q + 0x70) += *(f32 *)(p + 0xD8);
        *(f32 *)(q + 0x80) += *(f32 *)(p + 0xDC);
    } else {
        *(s32 *)(p + 0x2C) -= 1;
    }
}

extern char jumptable_8017F3D0[];
extern f32 lbl_80200764;
extern s32 fn_800468F4();
extern s32 fn_80046868();
extern f32 fn_80144C08();
extern void *fn_80144324();
extern void *fn_801444D8();
void fn_80045BDC(u8 *arg0) {
    char *s = jumptable_8017F3D0;
    if (arg0 != NULL) {
        s32 h;
        f32 f;
        f32 *p;
        fn_80008924(s + 0xAC, *(s32 *)(arg0 + 0), *(s32 *)(arg0 + 4), *(s32 *)(arg0 + 8), *(s32 *)(arg0 + 0x10), *(s32 *)(arg0 + 0x14), *(s32 *)(arg0 + 0x1C), *(s32 *)(arg0 + 0x20));
        fn_80008924(s + 0xDC, *(s32 *)(arg0 + 0x50), *(f32 *)(arg0 + 0x54), *(f32 *)(arg0 + 0x58), lbl_80200764 * *(s32 *)(arg0 + 0x94), lbl_80200764 * fn_800468F4(0));
        fn_80008924(s + 0x110, *(f32 *)(arg0 + 0xA4), *(f32 *)(arg0 + 0xA8), *(f32 *)(arg0 + 0xAC));
        fn_80008924(s + 0x128, *(f32 *)(arg0 + 0xB0), *(f32 *)(arg0 + 0xB4), *(f32 *)(arg0 + 0xB8));
        h = fn_80046868(0);
        f = fn_80144C08();
        fn_80008924(s + 0x140);
        p = fn_80144324(h);
        fn_80008924(s + 0x14C, p[0], p[1], p[2], p[3]);
        fn_80008924(s + 0x14C, p[4], p[5], p[6], p[7]);
        fn_80008924(s + 0x14C, p[8], p[9], p[10], p[11]);
        fn_80008924(s + 0x168);
        p = fn_801444D8(h);
        fn_80008924(s + 0x14C, p[0], p[1], p[2], p[3]);
        fn_80008924(s + 0x14C, p[4], p[5], p[6], p[7]);
        fn_80008924(s + 0x14C, p[8], p[9], p[10], p[11]);
        fn_80008924(s + 0x178, f);
    }
}

void fn_80045DDC(s32 arg0, s32 arg1) {
    extern void fn_800083E8(s32);
    extern f32 lbl_8020070C;
    extern f64 lbl_80200838;
    s32 v = arg0;
    f32 z;
    f32 *p;
    M2C_FIELD(lbl_801A8D78, s32 *, 0x60) = 2;
    if (arg1 < 0) {
        M2C_FIELD(lbl_801A8D78, s32 *, 0x64) = 2;
        if (v >= 0x320) {
            v = 0x320;
        }
        z = lbl_8020070C;
        p = (f32 *)(lbl_801A8D78 + 0xF60);
        p[0] = z;
        p[1] = lbl_80200838 * (f32) (v / 48);
        p[2] = z;
    } else {
        M2C_FIELD(lbl_801A8D78, s32 *, 0x64) = 1;
        M2C_FIELD(lbl_801A8D78, f32 *, 0xF60) = lbl_80200838 * (f32) (arg0 / 3);
        z = lbl_8020070C;
        M2C_FIELD(lbl_801A8D78, f32 *, 0xF64) = z;
        M2C_FIELD(lbl_801A8D78, f32 *, 0xF68) = z;
    }
    fn_800083E8(0x400);
}

extern f32 lbl_8020070C;
extern f32 lbl_80200710;
extern f32 lbl_80200750;
extern f32 lbl_80200844;
extern f32 lbl_80200848;
extern f32 lbl_8020084C;
extern f32 lbl_80200850;
extern f32 lbl_80200854;
s32 fn_80145110();
void fn_801450D8(s32, s32);
void fn_80145064(s32, s32);
void fn_80144F78(s32, void *);
void fn_80144F24(s32, void *);
void fn_80145030(s32, f32, f32, f32, f32);
void fn_80144F5C(s32, s32, s32, s32, s32);
void fn_80143814(s32, f32 *);
void fn_8014373C(s32, f32 *);
void fn_80144888(s32, f32);
void fn_80144EEC(s32, f32);
void fn_80144F14(s32, f32);
void fn_801450B4(s32, f32, f32, f32, f32);
void fn_80145074(s32, f32, f32);
s32 fn_80046740(void) {
    u8 sp24[12];
    u8 sp14[16];
    f32 v[3];
    f32 *p;
    s32 o;

    o = fn_80145110();
    fn_801450D8(o, 0);
    fn_80145064(o, 1);
    fn_80144F78(o, sp14);
    fn_80144F24(o, sp24);
    fn_80145030(o, lbl_8020070C, lbl_80200844, lbl_8020070C, lbl_80200848);
    fn_80144F5C(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_8020070C;
    p[1] = lbl_80200710;
    p[2] = lbl_8020084C;
    fn_80143814(o, p);
    p[0] = lbl_8020070C;
    p[1] = lbl_80200710;
    p[2] = lbl_8020070C;
    fn_8014373C(o, p);
    fn_80144888(o, lbl_8020070C);
    fn_80144EEC(o, lbl_80200750);
    fn_80144F14(o, lbl_80200850);
    fn_801450B4(o, lbl_8020070C, lbl_80200848, lbl_8020070C, lbl_80200844);
    fn_80145074(o, lbl_8020084C, lbl_80200854);
    return o;
}

static inline u8 *fn_80046868_get(void) {
    extern u8 lbl_8020000B;
    extern void fn_800132CC(u8 *);
    extern s32 fn_80046740(void);
    void *fn_8016317C(s32);
    void *fn_801623A4(s32, s32, s32);
    void fn_801631CC(void *, u8, s32);
    void fn_80162AD4(void *, void *, s32);
    u8 *h = fn_8016317C(0);
    if (h == NULL) {
        u8 *n = fn_801623A4(0, 0, 0x80);
        fn_801631CC(n, lbl_8020000B, fn_80046740());
        fn_80162AD4(n, fn_800132CC, 0xA);
        *(s32 *)(n + 0x24) = 0x40100401;
        *(s32 *)(n + 0x20) = 0;
        h = n;
    }
    return h;
}

#pragma dont_inline on
s32 fn_80046868() {
    return *(s32 *)(fn_80046868_get() + 0x28);
}
#pragma dont_inline reset

#pragma dont_inline on
s32 fn_800468F4(s32 unused) {
    extern s32 fn_80006854(f32, f32);
    void *fn_801444D8(s32);
    u8 *t = fn_801444D8(*(s32 *)(fn_80046868_get() + 0x28));
    return -fn_80006854(*(f32 *)(t + 0x20), *(f32 *)(t + 0x28));
}

f32 fn_80046994(void *arg0) {
    typedef struct { f32 x, y, z; } V3;
    extern s32 fn_80044850(void *, void *, V3 *);
    extern void fn_80103888(void *, V3 *, V3 *);
    extern void *fn_801623A4(s32, s32, s32);
    extern void fn_80162AD4(void *, void *, s32);
    extern void *fn_8016317C(s32);
    extern void fn_801631CC(void *, u8, s32);
    extern void fn_800132CC(u8 *);
    extern u8 lbl_8020000B;
    V3 a;
    V3 b;
    f32 pad[13];
    char *r;
    char *t30;
    char *o1;
    char *o2;
    int r1, r2;
    s32 id;

    r = fn_8016317C(0);
    if (r == 0) {
        r = fn_801623A4(0, 0, 0x80);
        id = fn_80046740();
        fn_801631CC(r, lbl_8020000B, id);
        fn_80162AD4(r, fn_800132CC, 10);
        *(int *)(r + 0x24) = 0x40100401;
        *(int *)(r + 0x20) = 0;
    }
    o1 = *(char **)((char *)arg0 + 0x84);
    t30 = *(char **)(r + 0x28);
    o2 = *(char **)((char *)arg0 + 0x88);
    r1 = fn_80044850(arg0, o1, &a);
    r2 = fn_80044850(arg0, o2, &b);
    if (r1 == 0 && r2 == 0) {
        a.x = lbl_8020070C;
        a.y = lbl_8020070C;
        a.z = lbl_8020070C;
        fn_80103888(t30 + 0x54, &a, &a);
        return a.z;
    }
    r = t30 + 0x54;
    fn_80103888(r, &a, &a);
    fn_80103888(r, &b, &b);
    if (*(u32 *)(o1 + 0x124) & 0x80000000) return b.z;
    if (*(u32 *)(o2 + 0x124) & 0x80000000) return a.z;
    if (a.z > b.z) return a.z;
    return b.z;
}

#pragma dont_inline reset

void fn_80046AE8(s32 *p) {
    extern f32 lbl_80200858;
    s32 pad[4];
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    p[20] = 0;
    p[21] = 2;
    p[22] = 0;
    p[23] = 0;
    p[24] = 0;
    p[25] = 0;
    ((f32 *)p)[26] = lbl_80200858;
    p[27] = 0;
    p[28] = -1;
    p[29] = -1;
    p[30] = -1;
    fn_80102F84((u8 *)p + 0x7C);
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
}

void fn_80046BA8(u32 *p) {
    extern char lbl_801AA480[];
    extern void fn_80010494(u32);
    extern void fn_80017030(u8 *, u8 *);
    int i;
    u32 *q;
    if (p[4] != 0) { fn_80010494(p[4]); }
    p[4] = 0;
    if (p[5] != 0) { fn_80010494(p[5]); }
    p[5] = 0;
    if (p[6] != 0) { fn_80010494(p[6]); }
    p[6] = 0;
    if (p[7] != 0) { fn_80010494(p[7]); }
    p[7] = 0;
    if (p[8] != 0) { fn_80010494(p[8]); }
    p[8] = 0;
    if (p[9] != 0) { fn_80010494(p[9]); }
    i = 0;
    p[9] = 0;
    for (; i < 4; i++) {
        q = (u32 *)((u8 *)p + (i << 2));
        fn_80010494(q[10]);
        q[10] = 0;
    }
    if (p[18] != 0) { fn_80017030((u8 *)p[18], (u8 *)lbl_801AA480 + 0x18); }
    p[18] = 0;
    if (p[19] != 0) { fn_80017030((u8 *)p[19], (u8 *)lbl_801AA480 + 0x18); }
    p[19] = 0;
    if (p[20] != 0) { fn_80017030((u8 *)p[20], (u8 *)lbl_801AA480 + 0x18); }
    p[20] = 0;
}

extern f32 lbl_80200858;
void fn_80047078(s32 arg0) {
    *(s32 *)(lbl_801A8D78 + 0x60) = 7;
    *(s32 *)(lbl_801A8D78 + 0x64) = arg0;
    fn_800083E8(0x200);
}
void fn_800470B0(s32 arg0) {
    *(s32 *)(lbl_801A8D78 + 0x60) = 6;
    *(s32 *)(lbl_801A8D78 + 0x64) = arg0;
    fn_800083E8(0x200);
}

void *fn_80047480(void) {
    u8 *p = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
    if (p == NULL) {
        return lbl_801A8D78;
    }
    return p + 0x7C;
}

s32 fn_800474AC(f32 *arg0, f32 *arg1, s32 arg2) {
    extern f32 lbl_80200858;
    extern f32 lbl_8020085C;
    extern f32 lbl_80200868;
    extern char lbl_801AA480[];
    struct { s32 k; void *p1; s32 p2; void *p3; f32 pad[4]; f32 a[4]; f32 b[4]; } h;
    s32 r = 0;
    if (*(u32 *)(*(char **)((char *)&lbl_801AAFF8 + 0x664) + 0x2C) == 0) {
        return 0;
    }
    h.k = 8;
    h.p1 = lbl_801A8D78;
    h.p3 = lbl_801A8D78;
    h.a[0] = arg0[0]; h.a[1] = arg0[1]; h.a[2] = arg0[2];
    h.b[0] = arg0[0]; h.b[1] = arg0[1]; h.b[2] = arg0[2];
    h.a[1] = lbl_80200868;
    h.b[1] = lbl_8020085C;
    h.a[3] = lbl_80200858;
    h.b[3] = lbl_80200858;
    *arg1 = lbl_80200858;
    if (fn_80017D7C((s32 *)&h, 2, 0, (LstHead *)(lbl_801AA480 + 0x18)) != NULL) {
        if (fn_80017AD4((char *)arg0, (Node17 *)(lbl_801AA480 + 0x18), lbl_8020085C) > lbl_80200858) {
            r = 0;
            *arg1 = *(f32 *)(*(char **)(lbl_801A8D78 + 0x864) + 0x14);
        }
    } else if (fn_80017D7C((s32 *)&h, 4, 0, (LstHead *)(lbl_801AA480 + 0x18)) != NULL) {
        if (fn_80017AD4((char *)arg0, (Node17 *)(lbl_801AA480 + 0x18), arg0[1]) > lbl_80200858) {
            r = 1;
            *arg1 = *(f32 *)(*(char **)(lbl_801A8D78 + 0x864) + 0x14);
        }
    }
    if (arg2 != 0) {
        Node17 *n = *(Node17 **)(lbl_801AA480 + 0x24);
        for (; n != NULL; n = n->next) {
            Sub17 *s = n->items;
            s32 i;
            for (i = 0; i < n->count; i++, s++) {
                if (!(s->flags & 3) && lbl_80200858 != s->f1C) {
                    r |= s->flags & 0xC000F000;
                }
            }
        }
    }
    return r;
}

void fn_80047678(void *arg0, s32 arg1) {
    s16 a = *(s16 *)((char *)arg0 + 0x18);
    s16 b;
    if (a >= 0 && *(s16 *)((char *)arg0 + 0x1A) >= 0) {
        fn_8008F5E8(0x300, a, 0x7F00, 0);
        return;
    }
    if (a >= 0) {
        fn_8008F5E8(0x300, a + arg1, 0x7F00, 0);
    }
    b = *(s16 *)((char *)arg0 + 0x1A);
    if (b >= 0) {
        switch (arg1) {
        case 0: arg1 = 0; break;
        case 1: arg1 = 1; break;
        case 2: arg1 = 1; break;
        case 3: arg1 = 2; break;
        }
        fn_8008F5E8(0x300, b + arg1, 0x7F00, 0);
    }
}

void fn_80047FB8(s32 *p, s32 arg1) {
    u32 flags = p[0];
    if (flags & 0x20) {
        return;
    }
    if (p[23] >= 0x7D0) {
        return;
    }
    if (!(flags & 0x2000)) {
        p[23] = p[23] + arg1;
    }
    if (p[23] >= 0x7D0) {
        p[0] |= 0x20;
    }
}

s32 fn_80047FFC(void) {
    s32 *p = *(s32 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
    s32 f;
    if (p == NULL) {
        return 0;
    }
    f = *p;
    if (!(f & 0x20)) {
        return 0;
    }
    if (f & 0x10) {
        if (f & 0x20000) {
            return 1;
        }
        return 0;
    }
    return 1;
}

void fn_80048058(void) {

}

s32 fn_8004805C(Fn48764Ctx *arg0, s32 arg1) {
    extern void fn_801615F4(void *, s32, void *);
    extern char lbl_801FE128, lbl_801FE130;
    extern char *lbl_801FF54C;
    extern f32 lbl_80200858;
    f32 buf[16];
    s32 flags;
    s32 ok;
    char *o;
    s32 var_r31;

    var_r31 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = arg0->ents[arg1].obj) != NULL) {
        if (o == NULL) {
            fn_801615F4(&lbl_801FE128, 0x232, &lbl_801FE130);
        }
        flags = *(s32 *)(o + 0x14);
        ok = 0;
        if (!(flags & 0x800000) && (flags & 0x40)) {
            ok = 1;
        }
        if (ok != 0) {
            fn_8014D598(o);
        }
    }
    fn_80102FE4(lbl_801FF54C + 0x54, arg0->ents[arg1].obj + 0x44, &buf[3]);
    if (buf[14] >= lbl_80200858) {
        var_r31 = 1;
    }
    if (var_r31 != 0) {
        *(u32 *)arg0 |= 2;
    } else {
        *(u32 *)arg0 &= ~2;
    }
    return var_r31;
}

s32 fn_80048168(Fn48764Ctx *arg0, s32 arg1) {
    extern void fn_8014C1B8(void *, s32);
    extern void fn_8014C3B8(void *, s32);
    extern char *lbl_801FF54C;
    extern f32 lbl_80200858;
    f32 buf[16];
    s32 var_r30;
    EObj *o;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            fn_8014D598(o);
        }
    }
    fn_80102FE4(lbl_801FF54C + 0x54, arg0->ents[arg1].obj + 0x44, &buf[3]);
    if (buf[14] >= lbl_80200858) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        fn_8014C1B8(arg0->ents[arg1].obj, 0x10);
    } else {
        fn_8014C3B8(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

s32 fn_80048764(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_8014C1B8(void *, s32);
    extern void fn_8014C3B8(void *, s32);
    extern void fn_801615F4(void *, s32, void *);
    extern char lbl_801FE128, lbl_801FE130;
    extern s32 lbl_801FF548;
    s32 var_r30 = 0;
    char *o;
    s32 ok;
    s32 flags;
    s16 d;
    s32 m;
    s32 a;

    if (arg1 < 0) {
        return 0;
    }
    if ((o = arg0->ents[arg1].obj) != NULL) {
        if (o == NULL) {
            fn_801615F4(&lbl_801FE128, 0x232, &lbl_801FE130);
        }
        flags = *(s32 *)(o + 0x14);
        ok = 0;
        if (!(flags & 0x800000) && (flags & 0x40)) {
            ok = 1;
        }
        if (ok != 0) {
            fn_8014D598(o);
        }
    }
    d = (s16)(arg2 + 0x4000) - lbl_801FF548;
    m = d >> 31;
    a = (m ^ d) - m;
    if (a < arg3) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        fn_8014C1B8(arg0->ents[arg1].obj, 0x10);
    } else {
        fn_8014C3B8(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

void fn_80048BA8(void *arg0) {
    s32 i;
    u8 *p;
    for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x38); i++) {
        p = (u8 *)(i * 16);
    }
    for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x40); i++) {
        p = (u8 *)(i * 0x34);
    }
}

extern void fn_8004A41C(s32, s32);
extern f32 lbl_802008A0;
s32 fn_80049834(St49834 *arg0, s32 arg1) {
    s32 i;
    f32 z = lbl_802008A0;
    for (i = 1; i < arg0->n; i++) {
        char *p = arg0->g->objs + i * 0xB4;
        void *q = *(void **)(p + 0xA8);
        if (q != NULL) {
            if (arg1 != 0) {
                fn_8014C11C(q, 0x10);
            } else {
                fn_8014C31C(q, 0x10);
            }
            *(f32 *)(p + 4) = z;
            *(f32 *)(p + 8) = z;
            *(f32 *)(p + 0xC) = z;
            *(f32 *)(p + 0x34) = z;
            *(f32 *)(p + 0x38) = z;
            *(f32 *)(p + 0x3C) = z;
            *(u32 *)p |= 0x1C0;
        }
    }
    return 0;
}

s32 fn_8004A178(s32 *arg0, u32 arg1) {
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
            fn_8004A41C(arg0[2], arg0[1]);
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

void fn_8004A230(u8 *p) {
    extern f32 lbl_80200998;
    f32 z = lbl_80200998;
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *q = p + i * 0x3C;
        *(s32 *)(q + 0x58) = 0;
        *(s16 *)(q + 0x5C) = 0;
        *(s16 *)(q + 0x5E) = 0;
        *(f32 *)(q + 0x60) = z;
        *(f32 *)(q + 0x64) = z;
        *(s32 *)(q + 0x8C) = 0;
        *(s32 *)(q + 0x90) = 0;
        *(f32 *)(q + 0x68) = z;
        *(f32 *)(q + 0x6C) = z;
        *(f32 *)(q + 0x70) = z;
    }
}

s32 fn_8004A2DC(arg0, arg1) void *arg0; void *arg1; {
    extern f32 lbl_80200998;
    extern f32 lbl_8020099C;
    extern void fn_8016247C(s32);
    s32 *flags = (s32 *)arg1;
    f32 *p = (f32 *)arg1;
    f32 v;
    f32 z;
    if (!(*flags & 1)) {
        return 0;
    }
    v = p[3];
    z = lbl_80200998;
    if (v < z) {
        p[2] = p[2] + v;
        if (p[2] <= z) {
            p[2] = z;
            if (*flags & 2) {
                p[3] = -p[3];
            } else if (*flags & 4) {
                p[2] = lbl_8020099C;
            } else {
                p[3] = z;
                *flags |= 0x20;
                *flags &= ~1;
                fn_8016247C(*(s32 *)((char *)arg1 + 0x34));
                return -1;
            }
        }
    } else if (v > z) {
        p[2] = p[2] + v;
        if (p[2] >= lbl_8020099C) {
            p[2] = lbl_8020099C;
            if (*flags & 2) {
                p[3] = -p[3];
            } else if (*flags & 4) {
                p[2] = z;
            } else {
                p[3] = z;
                *flags |= 0x20;
                *flags &= ~1;
                fn_8016247C(*(s32 *)((char *)arg1 + 0x34));
                return -1;
            }
        }
    }
    return 1;
}

extern void *fn_801444D8(s32);
extern f32 lbl_802009A0;
extern f64 lbl_802009A8;
void fn_8004A41C(s32 arg0, s32 arg1) {
    extern f32 lbl_80200998;
    extern void fn_80103888(void *, f32 *, f32 *);
    f32 v[3];
    s32 col;
    f32 t[3];
    u8 b[4];
    s32 *cp;
    u8 *p;
    s32 i;
    s32 h;
    f32 k, z;
    f64 d;
    h = fn_80046868(0);
    z = lbl_80200998;
    k = lbl_802009A0;
    p = (u8 *)arg0;
    d = lbl_802009A8;
    cp = &col;
    for (i = 0; i < 4; i++, p += 0x3C) {
        u32 fl = *(u32 *)(p + 0x58);
        if (fl & 1) {
            if (fl & 0x40) {
                void *r = fn_801444D8(h);
                v[0] = d * *(f32 *)(p + 0x68);
                v[1] = d * *(f32 *)(p + 0x6C);
                v[2] = d * *(f32 *)(p + 0x70);
                fn_80103888(r, v, v);
                fn_80141FE4(*(void **)(p + 0x90), (s32 *)v);
            }
            fn_8004A2DC(arg0, p + 0x58, arg1);
            if (!(*(u32 *)(p + 0x58) & 0x20)) {
                if (z != *(f32 *)(p + 0x64)) {
                    f32 a = *(f32 *)(p + 0x60);
                    f32 *s = (f32 *)(p + 0x80);
                    f32 *e = (f32 *)(p + 0x74);
                    t[0] = s[0] + a * (e[0] - s[0]);
                    t[1] = s[1] + a * (e[1] - s[1]);
                    t[2] = s[2] + a * (e[2] - s[2]);
                    b[0] = k * t[0];
                    b[1] = k * t[1];
                    b[2] = k * t[2];
                    b[3] = 0;
                } else {
                    b[0] = k * *(f32 *)(p + 0x74);
                    b[1] = k * *(f32 *)(p + 0x78);
                    b[2] = k * *(f32 *)(p + 0x7C);
                    b[3] = 0;
                }
                col = *(s32 *)b;
                fn_80141FAC(*(void **)(p + 0x90), cp);
            }
        }
    }
}

void *fn_8004A618(s32 arg0, u32 arg1, s32 arg2) {
    extern s32 fn_801623A4(s32, s32, s32);
    extern void fn_8016247C(s32);
    extern void fn_801628D4(s32, void *, s32, s32);
    extern void fn_801631CC(u8, u32);
    extern void fn_800135B4(void);
    extern u8 lbl_8020000A;
    extern f32 lbl_80200998;
    s32 temp_r29;
    s32 temp_r31;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r3;

    temp_r31 = arg2 * 0x3C;
    temp_r30 = (u8 *)(arg0 + temp_r31);
    if (*(u32 *)(temp_r30 + 0x58) & 1) {
        fn_8016247C(*(s32 *)((u8 *)(arg0 + temp_r31) + 0x8C));
    }
    if (arg1 == 0) {
        *(s32 *)(temp_r30 + 0x58) = 0;
        return 0;
    }
    temp_r29 = fn_801623A4(0x6000, 0xA, 0x80);
    fn_801631CC(lbl_8020000A, arg1);
    fn_801628D4(temp_r29, fn_800135B4, 0, 0x80);
    *(s32 *)(temp_r30 + 0x58) = 0;
    temp_r4 = (u8 *)(arg0 + temp_r31);
    *(s16 *)(temp_r4 + 0x5C) = 0;
    temp_r3 = (u8 *)(arg0 + (temp_r31 + 0x58));
    *(s16 *)(temp_r4 + 0x5E) = 0;
    *(f32 *)(temp_r4 + 0x60) = lbl_80200998;
    *(f32 *)(temp_r4 + 0x64) = lbl_80200998;
    *(s32 *)(temp_r4 + 0x8C) = 0;
    *(s32 *)(temp_r4 + 0x90) = 0;
    *(f32 *)(temp_r3 + 0x10) = lbl_80200998;
    *(f32 *)(temp_r3 + 0x14) = lbl_80200998;
    *(f32 *)(temp_r3 + 0x18) = lbl_80200998;
    *(u32 *)(temp_r4 + 0x90) = arg1;
    *(s32 *)(temp_r4 + 0x8C) = temp_r29;
    return temp_r3;
}

s32 fn_8004ABA0(s32 arg0, u16 arg1) {
    extern char lbl_8017F584[];
    extern char lbl_8017F594[];
    extern char lbl_801FE140[8];
    extern char lbl_801FE148[8];
    extern char lbl_801FE150[8];
    extern char lbl_801FE158[8];
    extern char lbl_801FE160[8];
    switch (arg1) {
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 0x1FF:
        break;
    case 0x100: fn_80008924(lbl_8017F584); break;
    case 0x101: fn_80008924(lbl_8017F594); break;
    case 0x102: fn_80008924(lbl_801FE140); break;
    case 0x103: fn_80008924(lbl_801FE148); break;
    case 0x104: fn_80008924(lbl_801FE150); break;
    case 0x105: fn_80008924(lbl_801FE158); break;
    case 0x106: fn_80008924(lbl_801FE160); break;
    default:
        return 1;
    }
    return 0;
}

extern void fn_8004ACEC(void);
extern char lbl_8017F584[];
extern char lbl_8017F594[];
extern char lbl_801FE140[];
extern char lbl_801FE148[];
extern char lbl_801FE150[];
extern char lbl_801FE158[];
extern char lbl_801FE160[];
s32 fn_8004ACA0(s32 arg0) {
    s32 *p = fn_80007EFC(0xA, fn_8004ACEC, 0x30);
    p[7] = 0;
    p[3] = arg0;
    return 0;
}

void fn_8004B188(s16 *arg0) {
    switch (arg0[0x36 / 2]) {
    case 0:
        arg0[0x38 / 2] = lbl_801AA188[0x14 / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x24 / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x1C / 2];
        break;
    case 1:
        arg0[0x38 / 2] = lbl_801AA188[0x16 / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x26 / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x1E / 2];
        break;
    case 2:
        arg0[0x38 / 2] = lbl_801AA188[0x18 / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x28 / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x20 / 2];
        break;
    case 3:
        arg0[0x38 / 2] = lbl_801AA188[0x1A / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x2A / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x22 / 2];
        break;
    }
}

void fn_8004B244(s16 *arg0) {
    switch (arg0[0x36 / 2]) {
    case 0:
        lbl_801AA188[0x14 / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x24 / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x1C / 2] = arg0[0x3C / 2];
        break;
    case 1:
        lbl_801AA188[0x16 / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x26 / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x1E / 2] = arg0[0x3C / 2];
        break;
    case 2:
        lbl_801AA188[0x18 / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x28 / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x20 / 2] = arg0[0x3C / 2];
        break;
    case 3:
        lbl_801AA188[0x1A / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x2A / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x22 / 2] = arg0[0x3C / 2];
        break;
    }
}

s32 fn_8004B300(s32 arg0) {
    extern void fn_8004B34C(void);
    s32 *p = fn_80007EFC(0xA, fn_8004B34C, 0x40);
    p[7] = 0;
    p[3] = arg0;
    return 0;
}

extern void fn_8004B588(void);
s32 fn_8004B34C(u8 *arg0, u32 arg1) {
    u32 *flags;
    u8 *t;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8000A300(arg0, (s32)fn_8004B588, 0xD);
        arg0[5] = 1;
        *(void **)(arg0 + 0x10) = arg0;
        *(s16 *)(arg0 + 0x24) = lbl_801AA188[0x17];
        *(s16 *)(arg0 + 0x26) = lbl_801AA188[0x18];
        flags = (u32 *)((u8 *)lbl_801AA188 + 4);
        *(s16 *)(arg0 + 0x28) = (*flags & 4) ? 1 : 0;
        *(s16 *)(arg0 + 0x2A) = (*flags & 8) ? 1 : 0;
        *(s16 *)(arg0 + 0x2C) = (*flags & 0x10) ? 1 : 0;
        *(s16 *)(arg0 + 0x2E) = (*flags & 0x20) ? 1 : 0;
        *(s16 *)(arg0 + 0x30) = (*flags & 0x80) ? 1 : 0;
        *(s16 *)(arg0 + 0x32) = (*flags & 0x40) ? 1 : 0;
        *(s16 *)(arg0 + 0x34) = (*flags & 0x100) ? 1 : 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((void *)arg0);
        break;
    case 0xF0:
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1: {
        struct { u8 pad[0x54]; s32 a; s32 pad2; s32 b; } *g = (void *)lbl_801A8D78;
        *(s32 *)(arg0 + 0x1C) = -1;
        g->b = *(s32 *)(arg0 + 0x20);
        g->a = g->a + 1;
        t = *(u8 **)(arg0 + 0xC);
        if (t != 0) {
            t[2] = 0;
        }
        fn_800085D0(arg0);
        break;
    }
    }
    return 0;
}

void fn_80068DC8(s32);
s32 fn_8004BEF4(Fn8004BEF4Obj *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    if (arg0->timer != 0) {
        arg0->timer = arg0->timer - 1;
        return 0;
    }
    switch (arg0->state) {
    case 0:
        fn_80068DC8(0);
        arg0->unk4 = 0;
        arg0->state = 1;
        if (arg0->unkC != NULL) {
            arg0->unkC[2] = 0xF8;
        }
        break;
    case 1:
        if (*(s32 *)(lbl_801A8D78 + 0x5C) == 1) {
            arg0->timer = 0x14;
            arg0->state = 0xF0;
        }
        break;
    case 0xF0:
        arg0->state = arg0->state + 1;
    case 0xF1:
        arg0->state = -1;
        if (arg0->unkC != NULL) {
            arg0->unkC[2] = 0xF9;
        }
        *(s32 *)(lbl_801A8D78 + 0x5C) = arg0->unk4;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_8004C2D8(void) {
    extern void *fn_80007870(void *, s32);
    extern void fn_8004C328(void);
    char *p = fn_80007870(lbl_801A8760, 0x2C);
    *(void **)((char *)lbl_801AA1F8 + 8) = fn_8004C328;
    *(void **)((char *)lbl_801AA1F8 + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    return 0;
}

s32 fn_8004C7AC(void *arg0, u16 arg1) {
    M2C_UNK fn_800A6B0C(M2C_UNK *);
    M2C_UNK fn_800A71CC(M2C_UNK, M2C_UNK);
    M2C_UNK fn_800A73DC(M2C_UNK);
    M2C_UNK fn_800A76F0(s16, s16);
    M2C_UNK fn_800A7A8C(M2C_UNK);
    M2C_UNK fn_800A83C0(M2C_UNK, s32, s32, M2C_UNK, s32, M2C_UNK, M2C_UNK);
    f32 fn_800A9F00(char *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *);
    M2C_UNK fn_800ED4AC(char *, char *, ...);
    s32 strlen(char *);
    extern char lbl_8017F854[];
    extern M2C_UNK lbl_8017F870[];
    extern M2C_UNK lbl_801FE284;
    extern M2C_UNK lbl_801FE29C;
    extern M2C_UNK lbl_801FE2A4;
    extern f32 lbl_802009B0;
    char sp18[0x58];
    M2C_UNK sp10[2];
    M2C_UNK var_r30;
    s32 var_r29;
    s32 var_r28;
    s32 temp_r0;
    s32 temp_r31;
    s32 id = arg1;

    var_r30 = 0xA0A0A0FF;
    if (id == (s32) (M2C_FIELD(arg0, u8 *, 7) + 0x100)) {
        var_r30 = 0xFF8020FF;
    }
    temp_r0 = id - 0x100;
    var_r29 = 0x11C;
    var_r28 = 0x60;
    if (temp_r0 != 0) {
        var_r29 = 0xCC;
        var_r28 = temp_r0 * 0x12 + 0x64;
    }
    fn_800A71CC(0x12, 0x12);
    fn_800A73DC(var_r30);
    fn_800A76F0(var_r29, var_r28);
    switch (id) {
    case 0x100:
        fn_800ED4AC(sp18, lbl_8017F854);
        temp_r31 = strlen(sp18);
        fn_800A83C0(0, (s32) (fn_800A9F00(sp18, 0x12, 0x12, 0, 0, sp10) - lbl_802009B0), var_r28 - 9, 0xA0, (temp_r31 + 1) * 0x12, 0x5E, 0);
        fn_800A7B30(2);
        fn_800A73DC(-1);
        fn_800A6B0C(&lbl_801FE29C);
        fn_800A7A8C(-3);
        break;
    case 0x101:
        fn_800A7B30(2);
        fn_800A6B0C(&lbl_801FE2A4);
        fn_800A7A8C(-3);
        break;
    case 0x102:
        fn_800A7B30(2);
        fn_800A6B0C(lbl_8017F870);
        fn_800A7A8C(-3);
        break;
    case 0x103:
        fn_800A7B30(2);
        fn_800A6B0C(&lbl_801FE284);
        fn_800A7A8C(-3);
        break;
    case 1:
    case 2:
    case 3:
    case 0x1FF:
        break;
    default:
        return 1;
    }
    return 0;
}

s32 fn_8004C984(void) {
    extern void *fn_80007870(void *, s32);
    extern void fn_8004CA04(void);
    char *p = fn_80007870(lbl_801A8760, 0x44);
    *(void **)((char *)lbl_801AA1F8 + 8) = fn_8004CA04;
    *(void **)((char *)lbl_801AA1F8 + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x2C) = 0;
    *(s16 *)(p + 0x2E) = 1;
    *(s16 *)(p + 0x30) = 0;
    *(s16 *)(p + 0x32) = 1;
    *(s16 *)(p + 0x34) = 0;
    *(s16 *)(p + 0x36) = 0;
    *(s16 *)(p + 0x38) = 0;
    *(s16 *)(p + 0x3A) = 0;
    *(s16 *)(p + 0x3C) = 0;
    *(s16 *)(p + 0x3E) = 0;
    *(s16 *)(p + 0x40) = 0;
    return 0;
}

s32 fn_8005082C(void) {
    return 0;
}

s32 fn_80050834(void) {
    switch (lbl_801AAFF8.f10) {
    case 2:
    case 5:
    case 6:
        if (fn_800249A8(0)) {
            return 0;
        }
        return 1;
    case 0:
    case 1:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    default:
        return 1;
    }
}

extern s16 lbl_8018025C[];
void fn_800508A0(s32 *arg0) {
    s32 i;
    s32 j;
    s32 *p = arg0;
    s32 n = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x54);
    for (i = 0; i < n; i++, p++) {
        s32 f = p[0x38 / 4];
        if (f != 0 && p[0x48 / 4] < 0) {
            if (f & 2) {
                s32 *q = arg0;
                s32 *pi = arg0 + i;
                n = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x54);
                for (j = 0; j < n; j++, q++) {
                    if (q[0x38 / 4] != 0 && q[0x48 / 4] > 0
                        && (((s32 *)arg0[0x18 / 4])[q[0x58 / 4]] & 0xFF) == (((s32 *)arg0[0x18 / 4])[pi[0x58 / 4]] & 0xFF)
                        && q[0x68 / 4] == pi[0x68 / 4]) {
                        s32 *r = &(arg0 + i)[0x68 / 4];
                        if (*r == 0) {
                            *r = *r + 1;
                        } else {
                            *r = 0;
                        }
                        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x34) = *r;
                        break;
                    }
                }
                pi = arg0 + i;
                pi[0x48 / 4] = 1;
                if (!(arg0[0] & 8)) {
                    fn_8008F5E8(0x300, lbl_8018025C[((s32 *)arg0[0x18 / 4])[pi[0x58 / 4]] & 0xFF], 0x7F00, 0xF);
                }
                return;
            } else if (f & 4) {
                arg0[i + 0x48 / 4] = 0;
                return;
            } else if (f & 8) {
                arg0[i + 0x48 / 4] = 0;
                return;
            }
        }
    }
}

s32 fn_80050A3C(void *, s32, s32);
s32 fn_80050F90(Fn50F90Obj *obj, s32 idx) {
    s32 i = idx;
    s32 off;
    Fn50F90Ent *e;
    if ((s32)obj->flags[idx] == 0) {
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
    if (obj->flags[idx] & 0xC) {
        i = obj->unk34;
    }
    off = i << 6;
    e = (Fn50F90Ent *)(lbl_801A8C74 + off);
    if (e->unk20 & 0x10008) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        obj->unk58[idx]--;
    }
    if (e->unk20 & 0x20004) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        obj->unk58[idx]++;
    }
    if (obj->unk58[idx] < 0) {
        obj->unk58[idx] = obj->unk20 - 1;
    }
    if (obj->unk58[idx] >= obj->unk20) {
        obj->unk58[idx] = 0;
    }
    e = (Fn50F90Ent *)(lbl_801A8C74 + off);
    if ((e->unk28 & 0x100) && fn_80050A3C(obj, idx, 0) != 0) {
        return 1;
    }
    if ((e->unk28 & 0x200) && fn_80050A3C(obj, idx, 1) != 0) {
        return 1;
    }
    if (((Fn50F90Ent *)(lbl_801A8C74 + off))->unk24 & 0xF000F) {
        obj->flags[idx] |= 0x20;
    }
    obj->unk10++;
    return 0;
}

s32 fn_80051174(s32 *arg0) {
    extern s32 lbl_801FE3D0;
    extern u16 fn_80159278();
    u32 *tbl;
    s32 i, cnt, target;
    u32 v;
    if (((u32 *)arg0[5])[arg0[9]] & 0x1000) {
        fn_8008F5E8(0x300, 3, 0x7F00, 0);
        return 0;
    }
    lbl_801FE3D0 = -1;
    if ((u8)((u32 *)arg0[5])[arg0[9]] == 0) {
        target = ((arg0[7] - 1) * (s32)fn_80159278()) / 65536;
        lbl_801FE3D0 = 0;
        tbl = (u32 *)arg0[5];
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= arg0[7]) i = 0;
            v = tbl[i];
            if ((u8)v != 0 && !(v & 0x1000)) {
                if (cnt == target) {
                    arg0[9] = i;
                    break;
                }
                cnt++;
            }
            i++;
        }
    }
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = (u8)((u32 *)arg0[5])[arg0[9]];
    if (lbl_801FE3D0 < 0) {
        lbl_801FE3D0 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44);
    }
    fn_8008F5E8(0x300, 1, 0x7F00, 0);
    arg0[10] = arg0[10] + 1;
    return 1;
}

void fn_8005172C(u32 a, u32 b, s32 c, s32 fmt, ...) {
    extern void fn_800ED580(void *, s32, void *);
    extern void fn_800A73DC(s32);
    extern void fn_800A71CC(u8, u8);
    extern void fn_800A7B30(s32);
    extern void fn_800A6BB0(void *);
    extern void fn_800A7A8C(s32);
    struct { char b[0x100]; } buf;
    struct { VaList ap; } v;
    va_start_(v.ap, fmt);
    fn_800ED580(&buf, fmt, v.ap);
    fn_800A73DC(c);
    fn_800A71CC(a, b);
    fn_800A7B30(1);
    fn_800A6BB0(&buf);
    fn_800A7A8C(-2);
}

extern char lbl_801FE3E4, lbl_801FE3EC, lbl_801FE3F0, lbl_801FE3F8, lbl_801FE3FC, lbl_801FE404, lbl_801FE40C;
void fn_80051808(int *p, int n) {
    int *r;
    int *q = p + n;
    int i;
    if (q[0xE] == 0) return;
    fn_800A76F0(n * 0x32 + 0x96, 0x96);
    r = p + n * 9;
    for (i = 0; i < p[8]; i++) {
        if (i == q[0x16]) {
            if (q[0xE] & 9) {
                switch (q[0x12]) {
                case 1: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3EC, n + 1); break;
                case 0: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E4, n + 1); break;
                }
            }
            if (q[0xE] & 6) {
                switch (q[0x12]) {
                case 1: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3F8); break;
                case 0: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3F0); break;
                }
            }
            if (q[0xE] & 0x10) {
                switch (q[0x12]) {
                case 0:
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE3FC, n + 1);
                    continue;
                }
            }
        }
        {
            int j;
            for (j = 0; j < ((s32 *)&lbl_801AAFF8)[0x16]; j++) {
                if (i == r[0x22 + j]) {
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE404, n + 1, j + 1);
                    break;
                }
            }
        }
        fn_8005172C(12, 12, -1, (s32)&lbl_801FE40C);
    }
}

void fn_80051E30(s32 arg0) {
    extern char lbl_80180428[];
    char *b = lbl_80180428;
    s32 a;
    struct O { char pad[0x18]; struct I { char pad[0x68]; s32 f68; } *p; } *r;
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
        r->p->f68 = arg0;
    }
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

s32 fn_80053D18(void) {
    return 0;
}

extern s32 fn_800249A8(s32);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern void fn_8000E338(s32);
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

void fn_80054064(char *a) {
    E54 *p = (E54 *)a;
    s32 i;
    for (i = 0; i < lbl_801AAFF8.f54; i++, p = (E54 *)((char *)p + 4)) {
        s32 f = p->f38;
        if (f != 0 && p->f48 < 0) {
            if (f & 2) {
                p->f48 = 1;
            }
            f = p->f38;
            if (f & 4) {
                ((E54 *)(a + i * 4))->f48 = 0;
                return;
            }
            if (f & 8) {
                ((E54 *)(a + i * 4))->f48 = 0;
                return;
            }
        }
    }
}

s32 fn_80054B08(s32 *arg0) {
    extern s32 lbl_801FE418;
    extern u16 fn_80159278();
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
                idx = ((arg0[7] - 2) * fn_80159278()) / 65536 + 1;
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
    case 0:
        if (*(u32 *)((char *)arg0 + 0x148) & 1) {
            return (p + 0x38)[idx];
        }
        return (p + 0x33)[idx];
    case 1:
        return (p + 0x38)[idx];
    case 2:
        return (p + 0x3d)[idx];
    case 3:
        return (p + 0x42)[idx];
    case 4:
        return (p + 0x47)[idx];
    case 5:
        return (p + 0x4c)[idx];
    case 8: return 0;
    case 9: return 0;
    case 10: return 0;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    default:
        return 0;
    }
}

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
    extern void *fn_801623A4(s32, s32, s32);
    extern void fn_80162AD4(void *, void *, s32);
    extern void fn_801631CC(void *, u8, s32);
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

    pad[0] = 0;
    q = (s32 *)fn_801623A4(0, 0, 0x80);
    o = fn_80145110();
    fn_801450D8(o, 0);
    fn_80145064(o, 1);
    fn_80144F78(o, sp18);
    fn_80144F24(o, sp10);
    fn_80145030(o, lbl_802009E8, lbl_802009EC, lbl_802009E8, lbl_802009F0);
    fn_80144F5C(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_802009E8;
    p[1] = lbl_802009F4;
    p[2] = lbl_802009F8;
    fn_80143814(o, p);
    p[0] = lbl_802009E8;
    p[1] = lbl_802009F4;
    p[2] = lbl_802009FC;
    fn_8014373C(o, p);
    fn_80144888(o, lbl_802009E8);
    fn_80144EEC(o, lbl_80200A00);
    fn_80144F14(o, lbl_80200A04);
    fn_801450B4(o, lbl_802009E8, lbl_802009F0, lbl_802009E8, lbl_802009EC);
    fn_80145074(o, lbl_80200A08, lbl_80200A0C);
    fn_801631CC(q, lbl_8020000B, o);
    fn_80162AD4(q, fn_800132CC, 0xA);
    q[9] = 0x40100401;
    q[8] = 0;
}

void fn_800564D4(void) {
    M2C_UNK fn_8016247C();
    u32 fn_8016317C(M2C_UNK);
    if (fn_8016317C(0) != 0U) {
        fn_8016247C();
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
            h = fn_801623A4(0x6000, 10, 0x80);
            fn_801631CC(h, lbl_8020000A, r);
            fn_801628D4(h, (void *)fn_800135B4, 0, 0x80);
        }
    } else {
        h2 = fn_801623A4(0x6000, 10, 0x80);
        s = fn_80142634(lbl_80180AFC);
        fn_801631CC(h2, lbl_8020000A, s);
        fn_801628D4(h2, (void *)fn_800135B4, 0, 0x80);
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

s32 fn_80059DF4(void *a0, void *a1) {
    extern void fn_80054CF8(void *, void *, s32);
    extern s32 lbl_80180CA8[];
    extern s32 lbl_80180D34[];
    u8 *base = (u8 *)lbl_80178B48;
    s32 i;
    u8 *t;
    u8 *arg0 = a0;
    u8 *arg1 = a1;

    if (*(u32 *)(arg1 + 0x148) & 1) {
        t = *(u8 **)(arg1 + 0xF4);
        t[0xE9] = base[*(s32 *)(arg0 + 0x24) + 0x16C];
        t[0xEA] = base[*(s32 *)(arg0 + 0x24) + 0x16C];
        *(s32 *)(t + 0x4C) = 0x01400000;
        *(s32 *)(t + 0x54) = 0xA00000;
        t = *(u8 **)(arg1 + 0xF8);
        t[0xE9] = base[*(s32 *)(arg0 + 0x24) + 0x16C];
        t[0xEA] = base[*(s32 *)(arg0 + 0x24) + 0x16C];
        *(s32 *)(t + 0x4C) = 0x03C00000;
        *(s32 *)(t + 0x54) = 0xA00000;
    } else {
        *(s32 *)(arg0 + 0x24) = 0;
    }
    i = 0;
    *(s32 *)(*(u8 **)(arg1 + 0x140) + 0xDC) = lbl_80180CA8[*(s32 *)(arg0 + 0x24)];
    *(s32 *)(*(u8 **)(arg1 + 0x144) + 0xDC) = lbl_80180D34[*(s32 *)(arg0 + 0x34)];
    do {
        fn_80054CF8(arg0, arg1, i + 0xA);
        i++;
    } while (i < 5);
    *(s32 *)(arg1 + 0x164) = 0x28;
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
        s32 n, base, k;
        u8 *a, *b;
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
        *(u32 *)(a + 0x54) = (base + ((*(s32 *)(a + 0x6C) * n - 0xC) + k * n)) << 16;
        *(u32 *)(a + 4) &= 0xFFFEFFFF;
        b = *(u8 **)(arg0 + 0x134);
        *(u32 *)(b + 0x54) = (base + ((*(s32 *)(b + 0x6C) * n - 0xC) + k * n)) << 16;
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
    s32 skip;
    s32 i;
    s32 target;
    s32 v;
    s32 t;

    if (arg1->flags & 0x10) {
        target = ((arg0->count - 1) * (s32)(u16)fn_80159278()) / 65536 + 1;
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
                        arg1->s0[arg0->n0]->unkE9 = lbl_80178B5C[i];
                        break;
                    }
                    skip++;
                }
            }
            i++;
        }
    }
    if (arg1->flags & 0x20) {
        target = ((arg0->count - 1) * (s32)(u16)fn_80159278()) / 65536 + 1;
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
                        arg1->s1[arg0->n1]->unkE9 = lbl_80178B5C[i];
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

void fn_8005AB14(Fn8005AB14Obj *arg0) {
    arg0->unk0 = 0;
    arg0->unk1 = 0;
    arg0->unk2 = 0;
    arg0->unk3 = 0;
    arg0->unk4 = 3;
    arg0->unk6 = 1;
    arg0->unk8 = 0x64;
    arg0->unkA = 0x64;
    arg0->unkC = 0x64;
    arg0->unkE = 1;
    arg0->unk10 = 1;
    arg0->unk12 = 1;
    arg0->unk14 = 1;
    arg0->unk16 = 1;
    arg0->unk18 = 1;
    arg0->unk1A = 1;
    arg0->unk1C = 0;
    arg0->unk20 = 0;
    arg0->unk24 = 0;
    arg0->unk28 = 0;
    arg0->unk2C = 0;
    arg0->unk30 = 3;
    arg0->unk32 = 2;
    arg0->unk34 = 3;
    arg0->unk36 = 2;
    arg0->unk38 = 3;
    arg0->unk3A = 1;
    arg0->unk3C = 0x80;
    arg0->unk3E = 1;
    arg0->unk40 = 1;
    arg0->unk42 = 1;
    arg0->unk44 = 1;
    arg0->unk46 = 1;
    arg0->unk48 = 0;
    arg0->unk4A = 0;
    arg0->unk4C = 0;
    arg0->unk4E = 0;
    arg0->unk50 = 0;
    arg0->unk52 = 0;
    arg0->unk54 = 0;
    arg0->unk58 = 0;
    arg0->unk5A = 0;
    fn_8003A81C(0, 2, 0x64, 3);
    fn_8003DE6C(0);
    arg0->unk6 = fn_800FC194();
    switch (arg0->unk6) {
    case 0:
        arg0->unk6 = 0;
        break;
    case 1:
        arg0->unk6 = 1;
        break;
    }
    fn_8008E818(arg0->unk6);
}

void fn_8008E818(s32 arg0);
void fn_8005AC58(u8 *arg0) {
    s32 fn_800FC194(void);
    fn_8002306C(arg0);
    fn_8000A1C4(0, *(s16 *)(arg0 + 0x48));
    fn_8000A1C4(1, *(s16 *)(arg0 + 0x4A));
    fn_8008E740(*(s16 *)(arg0 + 0xC));
    fn_8008E7AC(*(s16 *)(arg0 + 0xA));
    *(s16 *)(arg0 + 6) = fn_800FC194();
    switch (*(s16 *)(arg0 + 6)) {
    case 0:
        *(s16 *)(arg0 + 6) = 0;
        break;
    case 1:
        *(s16 *)(arg0 + 6) = 1;
        break;
    }
    fn_8008E818(*(s16 *)(arg0 + 6));
}

void fn_8005ACF0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = 2;
    M2C_FIELD(arg0, s8 *, 2) = 9;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0x1FC;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = 0xA;
    M2C_FIELD(arg0, s16 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x26) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2A) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 0;
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0;
    M2C_FIELD(arg0, s16 *, 0x14) = 1;
    M2C_FIELD(arg0, s16 *, 0x16) = 1;
    M2C_FIELD(arg0, s16 *, 0x18) = 1;
    M2C_FIELD(arg0, s16 *, 0x1A) = 1;
    M2C_FIELD(arg0, s16 *, 0x2E) = 1;
}

s32 fn_8005B840(s32 arg0) {
    extern void fn_8005B34C(void);
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_80007108(void);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000D294(s32);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern u8 fn_801507F8(void);
    extern void fn_80163388(void);
    u32 *p3c;
    s32 *p4c;

    switch (arg0) {
    case 1:
        break;
    case 0:
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *fn_80007F88(5, fn_8005B34C, 0x14) = 0;
        *(s32 *)(lbl_801A8D78 + 0x54) = 1;
        break;
    }
    fn_800A3C58(0x100, 1);
    fn_80007420(0);
    fn_8000709C();
    p4c = (s32 *)(lbl_801A8D78 + 0x4C);
    *p4c = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*p4c >= 0) {
        p3c = (u32 *)(lbl_801A8D78 + 0x3C);
        *p3c = fn_801507F8();
        while (*p3c != 0) {
            fn_80009DF8();
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *p3c = *p3c - 1;
        }
        fn_80007108();
        fn_8000D294(0);
        fn_80007178();
        *p3c = 0;
        fn_80009DF8();
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
    }
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_800A3EA8();
    fn_8000EDFC(0xFF, 0x10000);
    return *p4c;
}

s32 fn_8005BEE8(s32 arg0) {
    extern void fn_8000B108(s32);
    extern void fn_800C9A68(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8000AC94(s32);
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_8005C244(s32);
    extern void fn_8005B9A8(void);
    extern s32 *fn_80007F88(s32, void *, s32);
    extern void fn_8006BDA8(s32);
    extern s32 fn_800E8ADC(void);
    extern u8 fn_801507F8(void);
    extern void fn_80009DF8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80163388(void);
    extern void fn_80007108(void);
    extern void fn_8000D294(s32);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_800083E8(s32);
    extern void fn_800082A8(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_8000EDFC(s32, s32);
    u8 *g;
    s32 *res;
    s32 *cnt;
    s32 *p;

    fn_8000B108(0);
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    fn_8000AC94(1);
    fn_80007420(0);
    fn_8000709C();
    switch (arg0) {
    case 0:
        fn_8005C244(0);
        break;
    case 1:
        p = fn_80007F88(5, fn_8005B9A8, 0x10);
        *p = 0;
        fn_8006BDA8(0);
        break;
    }
    g = lbl_801A8D78;
    cnt = (s32 *)(g + 0x3C);
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    while (*res >= 0) {
        if (fn_800E8ADC() == 0) {
            *cnt = fn_801507F8();
            while ((u32)*cnt != 0) {
                fn_80009DF8();
                fn_80008310(0, 5);
                fn_80163388();
                fn_80008310(5, 0x19);
                *cnt = *cnt - 1;
            }
        }
        fn_80007108();
        fn_8000D294(0);
        fn_80007178();
        *(s32 *)(g + 0x3C) = 0;
        fn_80009DF8();
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
    }
    fn_800082A8();
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

s32 fn_8005C084(s32 arg0) {
    extern void fn_80007420(s32);
    extern void fn_8000B108(s32);
    extern void fn_800C9A68(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8000AC94(s32);
    extern void fn_8000709C(void);
    extern void fn_800245C0(s32, s32);
    extern s32 fn_800E8ADC(void);
    extern u8 fn_801507F8(void);
    extern void fn_80009DF8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80163388(void);
    extern void fn_80007108(void);
    extern void fn_8000D294(s32);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_800083E8(s32);
    extern void fn_800082A8(void);
    extern void fn_8006BEF8(s32);
    extern void fn_800C045C(s32);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_8000EDFC(s32, s32);
    u8 *g;
    s32 *res;
    u32 *cnt;
    fn_8000B108(0);
    *(s32 *)&lbl_801AAFF8 = 1;
    if (arg0 >= 0) {
        lbl_801AAFF8.f10 = arg0;
    }
    g = (u8 *)&lbl_801AAFF8;
    *(s32 *)(g + 0x14) = 4;
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    if (*(s32 *)(g + 0x10) == 4) {
        fn_8000AC94(3);
    } else {
        fn_8000AC94(2);
    }
    fn_80007420(0);
    fn_8000709C();
    fn_800245C0(8, 1);
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    cnt = (u32 *)(g + 0x3C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    while (*res >= 0) {
        if (fn_800E8ADC() == 0) {
            *cnt = fn_801507F8();
            while (*cnt != 0) {
                fn_80009DF8();
                fn_80008310(0, 5);
                fn_80163388();
                fn_80008310(5, 0x19);
                (*cnt)--;
            }
        }
        fn_80007108();
        fn_8000D294(0);
        fn_80007178();
        *(u32 *)(g + 0x3C) = 0;
        fn_80009DF8();
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
    }
    fn_800082A8();
    fn_8006BEF8(0);
    if (lbl_801AA12C[0xE] != 0) {
        fn_800C045C(1);
    }
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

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
        s32 *c = (s32 *)p->f18;
        c[0x1A] = arg0;
    }
}

s32 fn_8005C2F4(u8 *arg0, s32 arg1) {
    s32 *q;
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
    q = (s32 *)(arg0 + 0xAC);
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

s32 fn_8005C3EC(u8 *arg0) {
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

s32 fn_80061018(void *);
s32 fn_80061890(void *);
s32 fn_80062E38(void *);
s32 fn_8006685C(void *);
s32 fn_80067020(void *);
s32 fn_80068578(void *, s32);
s32 fn_80068A00(void *, s32);
s32 fn_8005CB24(u8 *arg0) {
    u8 *p = arg0 + 0xac;
    s32 ret;
    ret = 1;
    if (*(s32 *)(arg0 + 0x1ec) != 0) {
        *(s32 *)(p + 0x140) -= 1;
        return 1;
    }
    switch (*(u32 *)(p + 0x13c)) {
    case 0:
        ret = fn_80061018(arg0);
        break;
    case 1:
        ret = fn_80061890(arg0);
        break;
    case 2:
        if (*(s32 *)(lbl_801A8D78 + 0x5c) == 1) {
            *(s32 *)(p + 0x13c) = 0;
            *(s32 *)(p + 0x134) = 2;
            fn_80068A00(arg0, 0);
        }
        break;
    case 3:
        ret = fn_80062E38(arg0);
        break;
    case 4:
        ret = fn_8006685C(arg0);
        break;
    case 5:
        ret = fn_80067020(arg0);
    case 6:
        if (ret == 0) {
            fn_80068578(arg0, 0);
        }
        break;
    }
    return ret;
}

int fn_8005CC60(int a, short b) {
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

typedef struct RunBuf {
    u32 flags;
    u32 *data;
    s32 size;
    u16 count;
    u16 value;
    s32 pos;
    s32 total;
} RunBuf;

extern s16 lbl_801AC6B0[];
int fn_8008E740(int v);
int fn_8008E7AC(int v);
s32 fn_8005DF9C(u32 arg0, s32 arg1) {
    s16 *b = lbl_801AC6B0;
    switch (arg0) {
    case 0:
        b[0] = 3; b[1] = 3; b[2] = 2; b[3] = 0; b[4] = 2; b[5] = 1; b[6] = 1;
        break;
    case 1:
        b = (s16 *)((u8 *)b + arg1 * 0x12);
        b[0x17] = 0; b[0x16] = 1; b[0x18] = 2; b[0x19] = 3;
        b[0x1A] = 4; b[0x1B] = 5; b[0x1C] = 6; b[0x1D] = 7; b[0x1E] = 0;
        break;
    case 2: {
        s16 *p3 = &b[17];
        s16 *p2 = &b[10];
        s16 *p1 = &b[9];
        b[8] = 1; b[9] = 100; b[10] = 100; b[11] = 0; b[12] = 0; b[13] = 0;
        b[14] = b[12]; b[15] = 0; b[16] = 0;
        while ((*p3 = *p3 - 1, *p3) != 0) {
            fn_8008ED30();
        }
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

s32 fn_80060B00(SelMenuA *a, SelMenuB *b) {
    u8 *tbl = (u8 *)&lbl_80178CE8;
    s32 i, j;
    ColorItem *it;
    if (a != NULL) {
        ColorItem **list;
        SelInner *p = (SelInner *)&a->items[0];
        s32 start = *(s16 *)(tbl + a->page * 4 + 0xD34);
        s32 end = *(s16 *)(tbl + a->page * 4 + 0xD36);
        list = &p->items[10];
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
        s32 end, start;
        start = *(s16 *)(tbl + b->page * 4 + 0xD34);
        end = *(s16 *)(tbl + b->page * 4 + 0xD36);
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

s32 fn_80067748(void *, void *);
int fn_80067C44(u8 *arg0, void *arg1) {
    extern u8 lbl_8018508C[];
    extern s32 lbl_801FF58C;
    u8 *tbl = (u8 *)&lbl_80178CE8;
    u8 *s = (u8 *)lbl_801AC6B0;
    u8 *g;
    s32 *p6, *p7, *p8, *p9, *p10;
    s32 i = 0, k;
    fn_80067748(arg0, arg1);
    p6 = (s32 *)(s + 0x154);
    p7 = (s32 *)(s + 0xFC);
    p8 = (s32 *)(s + 0x128);
    p9 = (s32 *)(s + 0x180);
    p10 = (s32 *)(s + 0x1AC);
    g = (u8 *)lbl_801AA12C;
    for (k = 0; k < 11; k++) {
        s32 idx = *(s32 *)(arg0 + 0x9C) + k;
        u8 *o, *q;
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

static inline void set_140_68388(u8 *q) {
    *(s32 *)(q + 0x140) = 0x14;
}

s32 fn_80067E90(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xA0) = 0xC;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0xE;
    fn_800083E8(0x100000);
    return 0;
}

s32 fn_80067ED0(u8 *arg0, s32 arg1) {
    s32 v;
    s32 *p6, *p7, *p8, *p9, *p10;
    u32 *f;
    s32 i, n;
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

s32 fn_80068388(u8 *arg0) {
    u8 *s = (u8 *)lbl_801AC6B0;
    u8 *q = arg0 + 0xAC;
    u8 *p;
    *(s32 *)(arg0 + 0x1DC) = 0;
    *(s32 *)(arg0 + 0x1E8) = 0;
    *(s32 *)(arg0 + 0x1E0) = 1;
    p = *(u8 **)(arg0 + 0x2C);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x30);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x34);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x38);
    *(s32 *)(p + 0x60) = 0x3500A0FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x3C);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x40);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x44);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
    p = *(u8 **)(arg0 + 0x48);
    *(s32 *)(p + 0x60) = 0x5944FF; *(s32 *)(p + 0x28) = 0x14; *(s32 *)(p + 8) |= 4;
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
    set_140_68388(q);
    *(s32 *)(lbl_801A8D78 + 0x60) = 4;
    fn_800083E8(0x100000);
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
    s32 *p;
    *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
    fn_8005CD64(2);
    p = fn_8006C780((s32)lbl_801850B8, 5, 0);
    if (p != NULL) {
        s32 *q = (s32 *)p[6];
        q[0x1A] = arg0;
    }
}

s32 fn_80068E2C(u8 *arg0) {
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
    fn_800693C0();
    return 0;
}

s32 fn_80069380(void) {
    return 0;
}

s32 fn_80069388(void) {
    *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
    fn_8005D224(2);
    return 0;
}

s32 fn_8006A1F8(u8 *arg0) {
    u8 *base = arg0 + 0xAC;
    Fx6A1F8 **p;
    s32 i;
    *(s32 *)(arg0 + 0x1DC) = 0;
    *(s32 *)(arg0 + 0x1E8) = 8;
    *(s32 *)(arg0 + 0x1E0) = 1;
    fn_8005CD64(8);
    fn_80069DF4(arg0, 1);
    fn_8005EAA8(arg0, 0, 0, 0, 0);
    fn_8005EF58(arg0, 0, 5, 0);
    p = (Fx6A1F8 **)(arg0 + 0x2C);
    for (i = 0; i < 4; i++) {
        Fx6A1F8 *f = p[i];
        f->color = 0x3500A0FF;
        f->f28 = 0x14;
        f->flags |= 4;
    }
    for (i = 4; i < 8; i++) {
        Fx6A1F8 *f = p[i];
        f->color = 0x5944FF;
        f->f28 = 0x14;
        f->flags |= 4;
    }
    *(s32 *)(base + 0x140) = 0x14;
    *(s32 *)(lbl_801A8D78 + 0x60) = 10;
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

extern void fn_8006AC4C(void *, s32);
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

s32 fn_8006B6AC(u8 *arg0, s32 arg1) {
    u8 *base = arg0 + 0xAC;
    u32 *g;
    u32 *e;
    s32 i;
    u8 *pp;
    switch (arg1) {
    case 1:
        pp = base + 8;
        g = (u32 *)lbl_801AA12C;
        for (i = 2; i < 9; i++) {
            e = *(u32 **)(pp + 0x28);
            e[0x5C / 4] = 0x808080FF;
            if (i == *(s32 *)(base + 0x134)) {
                e[0x5C / 4] = 0xFF8020FF;
            }
            if (i == 2 && !(g[0x28 / 4] & 7)) e[0x5C / 4] = 0;
            if (i == 3 && !(g[0x28 / 4] & 0x38)) e[0x5C / 4] = 0;
            if (i == 4 && !(g[0x28 / 4] & 0xC0)) e[0x5C / 4] = 0;
            if (i == 5 && !(g[0x28 / 4] & 0x100)) e[0x5C / 4] = 0;
            if (i == 6 && !(g[0x28 / 4] & 0x200)) e[0x5C / 4] = 0;
            if (i == 8 && !(g[0x28 / 4] & 0x3800)) e[0x5C / 4] = 0;
            if (i == 7 && !(g[0x28 / 4] & 0x400)) e[0x5C / 4] = 0;
            pp += 4;
        }
        break;
    case 0:
        pp = base + 8;
        g = (u32 *)lbl_801AA12C;
        for (i = 2; i < 9; i++) {
            e = *(u32 **)(pp + 0x28);
            e[0x5C / 4] = 0x202020FF;
            if (i == 2 && !(g[0x28 / 4] & 7)) e[0x5C / 4] = 0;
            if (i == 3 && !(g[0x28 / 4] & 0x38)) e[0x5C / 4] = 0;
            if (i == 4 && !(g[0x28 / 4] & 0xC0)) e[0x5C / 4] = 0;
            if (i == 5 && !(g[0x28 / 4] & 0x100)) e[0x5C / 4] = 0;
            if (i == 6 && !(g[0x28 / 4] & 0x200)) e[0x5C / 4] = 0;
            if (i == 8 && !(g[0x28 / 4] & 0x3800)) e[0x5C / 4] = 0;
            if (i == 7 && !(g[0x28 / 4] & 0x400)) e[0x5C / 4] = 0;
            pp += 4;
        }
        break;
    }
    return 0;
}

void fn_8006BDA8(s32 arg0) {
    extern u8 lbl_80185130[];
    u8 *b = lbl_80185130;
    s32 t;
    s32 *p;
    s32 *q;
    fn_8000CAD4(0x2000);
    t = fn_8000E06C(b, 0);
    fn_800A5AC4(fn_8001A3C4((s32)(b + 0x14), 0x800), 0x6E);
    fn_8000E338(t);
    fn_8000CAD4(0);
    p = fn_8006C780((s32)(b + 0x24), 5, 0);
    if (p != 0) {
        q = (s32 *)p[6];
        q[0x1A] = arg0;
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

extern u8 lbl_80185130[];
extern u8 lbl_801AA0EC[];
extern s32 lbl_801FF598;
s32 fn_8006BEBC(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x88) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    fn_800083E8(0x10000);
    return 0;
}

void *fn_8006C658(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)fn_80007F88(arg2, fn_8006D0BC, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg3;
    fn_8006C8D0(p, arg0, 0, arg1);
    return p;
}

s32 *fn_80007EFC(s32, void *, s32);
void *fn_8006C6EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)fn_80007EFC(arg2, fn_8006D0BC, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg3;
    fn_8006C8D0(p, arg0, 0, arg1);
    return p;
}

void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)fn_80007F88(arg1, fn_8006D0BC, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg2;
    q = fn_8000F478(arg0, 0x10);
    if (q == NULL) {
        fn_800085D0(p);
        return NULL;
    }
    fn_8006C8D0(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void *fn_8006C828(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)fn_80007EFC(arg1, fn_8006D0BC, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg2;
    q = fn_8000F478(arg0, 0x10);
    if (q == NULL) {
        fn_800085D0(p);
        return NULL;
    }
    fn_8006C8D0(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void fn_8006CA4C(Obj6C *o, s32 a, s32 b, s32 c);
void fn_8006C8D0(void *self, s32 arg1, s32 arg2, s32 arg3) {
    s32 *arg0 = (s32 *)self;
    s32 *p = (s32 *)(arg1 + arg3);
    s32 *q = arg0 + 2;
    s32 *r;
    s32 i;
    s32 j;
    arg0[10] = arg1;
    arg0[9] = arg2;
    fn_8006CA4C((Obj6C *)q, p[0], p[1], p[2]);
    for (i = 1; i < q[1]; i++) {
        *(s32 *)((char *)q[4] + i * 0x60 + 0x5c) = q[6] + q[3] * (q[1] - i) * 4;
    }
    r = (s32 *)q[4];
    for (j = 0; j < 0x17; j++) {
        r[j] = 0;
    }
    r[13] = (s32)arg0;
    r[15] = q[0];
    r[16] = q[1];
    r[17] = q[2];
    r[18] = q[3];
    r[19] = q[4];
    r[20] = q[5];
    r[21] = q[6];
    r[22] = q[7];
    r[23] = q[8];
    r[11] = 0x100;
    *(s32 *)((char *)q[4] + 0xb8) = (s32)(p + 4);
}

void fn_8006CA4C(Obj6C *o, s32 a, s32 b, s32 c) {
    o->f4 = a + 1;
    o->f8 = b;
    o->fC = c;
    o->f0 = o->f8 + ((u32)(o->f4 * 0x60) >> 2) + o->fC * (o->f4 - 1);
    o->f10 = (void *)fn_80007870(lbl_801A8760, o->f0 << 2);
    o->f14 = (char *)o->f10 + ((o->f4 * 0x60) & ~3);
    o->f18 = o->f14 + o->f8 * 4;
    memset(o->f10, 0, (o->f4 * 0x60) & ~3);
}

extern void fn_8006C8D0(void *, s32, s32, s32);
extern void *fn_8000F478(s32, s32);
#pragma dont_inline on
void fn_8006CB08(void *arg0, s32 arg1) {
    char *t = *(char **)((char *)arg0 + 0x10);
    if (*(s32 *)(t + 0x30) <= 0 && (*(s32 *)(t + 8) & 4)) {
        fn_80008924((const char *)arg1);
    }
}

void fn_8006CB4C(void) {

}

void fn_8006CB50(void) {

}
#pragma dont_inline reset

s32 fn_8006CB54(s32 c, s32 *out, s32 r5) {
    switch (c) {
    case 0x30: *out = (s32)lbl_801A8D78; break;
    case 0x32: *out = (s32)lbl_801A8C74; break;
    case 0x33: *out = (s32)lbl_801A8C34; break;
    case 0x34: *out = (s32)lbl_801AA0EC; break;
    case 0x39: *out = (s32)lbl_801AA12C; break;
    case 0x3A: *out = (s32)lbl_801AA188; break;
    case 0x3B: *out = (s32)lbl_801AA1F8; break;
    case 0x3C: *out = (s32)&lbl_801AAFF8; break;
    case 0x3E: *out = r5 + 4; r5 += 8; break;
    case 0x3F: r5 += 4; *out = r5; break;
    }
    return r5;
}

u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3) {
    u32 v = arg3[0];
    u32 idx = v & 0xFF;
    if (v & 0x40) {
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg3 + 1));
        }
        *(s32 *)arg2 += arg3[1];
        arg3 += 2;
    } else if (idx & 0x80) {
        u32 w;
        s32 r5;
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg3 + 1));
        }
        w = arg3[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        *(s32 *)arg2 += r5 + ((s32)w >> 16);
        arg3 += 2;
    } else if ((s32)idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        arg3 += 1;
    } else if ((s32)idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        arg3 += 1;
    } else {
        arg3 = (u32 *)(fn_8006CB54(idx, (s32 *)arg2, (s32)arg3) + 4);
    }
    return arg3;
}

s32 fn_8006D474(u8 *arg0, s32 a1, u32 *arg2);
u32 *fn_8006D558(u8 *arg0, u32 *arg1, u32 *arg2);
u32 *fn_8006D558();
s32 fn_8006D0BC(void *arg0, s32 arg1) {
    u8 *p = arg0;
    s32 flags = arg1;
    u32 *t;
    if (flags != 0) {
        fn_8006D474(p + 8, *(s32 *)(p + 4), (u32 *)flags);
        if (flags & 1) {
            if (!(*(u32 *)(*(u8 **)(p + 0x18) + 8) & 8)) {
                *(s32 *)p = 0xF0;
            }
            return 1;
        }
        if (flags & 0x200) {
            return 1;
        }
        return 0;
    }
    if (*(s32 *)p != 0xF0 && fn_8006D1D8(p + 8, *(s32 *)(p + 4)) == 0) {
        *(s32 *)p = 0xF0;
    }
    if (*(s32 *)p == 0xF0) {
        fn_8006D558(p + 8, *(u32 **)(p + 4));
        t = *(u32 **)(p + 0x24);
        if (t != NULL && !(*t & 0x30000)) {
            fn_8000EEAC(t);
        }
        *(u32 **)(p + 0x24) = NULL;
        *(s32 *)(p + 0x28) = 0;
        if (*(void **)(p + 0x18) != NULL) {
            fn_800077F8(lbl_801A8760, *(s32 *)(p + 0x18));
        }
        *(void **)(p + 0x18) = NULL;
        fn_800085D0(p);
    }
    return 0;
}

s32 fn_8006D474(u8 *arg0, s32 a1, u32 *arg2) {
    extern u8 lbl_801856A8[];
    u8 *s = *(u8 **)(arg0 + 0x10);
    u8 *p;
    s32 saved;
    s32 *sp;
    if (*(u32 *)(s + 8) & 0x10) {
        return 0;
    }
    *(u32 **)(s + 0x18) = arg2;
    *(s32 *)(s + 0xC) = 0;
    if (*(u32 *)(s + 0x10) & 0x100) {
        *(s32 *)(s + 0xC) = 0x100;
        s = *(u8 **)(arg0 + 0x10);
        p = s + 0x60;
        if ((arg2 = *(u32 **)(s + 0x14)) != NULL) {
            sp = (s32 *)(s + 4);
            saved = *sp;
            *sp = 0xFFFD0001;
            do {
                arg2 = ((u32 *(*)(u8 *, u8 *, u32 *))*(u32 *)(lbl_801856A8 + ((*arg2 >> 22) & 0x3FC)))(arg0, p, arg2);
            } while (arg2 != NULL);
            *(s32 *)(*(u8 **)(arg0 + 0x10) + 4) = saved;
            return 1;
        }
    }
    return 0;
}

u32 *fn_8006D558(u8 *arg0, u32 *arg1, u32 *arg2) {
    extern u8 lbl_801856A8[];
    u8 *s = *(u8 **)(arg0 + 0x10);
    u8 *p;
    u32 *r5 = arg2;
    *(s32 *)(s + 0xC) = 0;
    if (*(u32 *)(s + 0x10) & 0x200) {
        *(s32 *)(s + 0xC) = 0x200;
        *(s32 *)(*(u8 **)(arg0 + 0x10) + 4) = 0xFFFC0001;
        s = *(u8 **)(arg0 + 0x10);
        r5 = *(u32 **)(s + 0x14);
        p = s + 0x60;
        if (r5 != NULL) {
            do {
                r5 = ((u32 *(*)(u8 *, u8 *, u32 *))*(u32 *)(lbl_801856A8 + ((*r5 >> 22) & 0x3FC)))(arg0, p, r5);
            } while (r5 != NULL);
        }
    }
    return r5;
}

extern char lbl_801857C8[];
extern void fn_8006CB4C();
extern void fn_8006CB50();
u32 *fn_8006D608(s32 *ctx, u8 *p2, u32 *p) {
    char buf[0x100];
    s32 off;
    s32 i;
    u32 w;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = 0;
        break;
    case 1:
        *(s32 *)(p2 + 0x58) = 0;
        p = 0;
        break;
    case 2:
        for (i = 1, off = 0x60; i < ctx[1]; i++) {
            *(s32 *)((u8 *)ctx[4] + off + 0x58) = 0;
            *(s32 *)((u8 *)ctx[4] + off + 4) = 0;
            off += 0x60;
        }
        p = 0;
        break;
    case 3:
        fn_800ED4AC(buf, lbl_801857C8, ctx, p2, p);
        fn_8006CB08(ctx, (s32)buf);
        if (*(s32 *)((u8 *)ctx[4] + 0x30) > 0) {
            fn_8006CB4C(ctx, 0);
            fn_8006CB50(ctx, -1);
        }
        *(s32 *)1 = 0;
        p += 1;
        break;
    case 4:
        p += 1;
        fn_8006CB08(ctx, (s32)p);
        while (1) {
            w = *p;
            if ((w & 0xFF000000) == 0 || (w & 0xFF0000) == 0 || (w & 0xFF00) == 0 || (w & 0xFF) == 0) {
                break;
            }
            p += 1;
        }
        p += 1;
        break;
    case 5:
        fn_8006CB4C(ctx, 0);
        p += 1;
        break;
    case 6:
        fn_8006CB50(ctx, -1);
        p += 1;
        break;
    case 7:
        p += 1;
        *(u32 *)((u8 *)ctx[4] + 8) &= ~0x10;
        *(s32 *)((u8 *)ctx[4] + 0x5C) = ctx[8];
        break;
    case 8:
        memset((void *)ctx[5], 0, ctx[2] * 4);
        p += 1;
        break;
    }
    return p;
}

u32 *fn_8006E5C0(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    s32 *a;
    s32 *b;
    s32 t;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *b = *a;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *a;
        *a = *b;
        *b = t;
        break;
    case 3: {
        s32 *c;
        s32 v;
        p = fn_8006CC18(a0, a1, &a, p);
        v = *a;
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = v;
        break;
    }
    case 4: {
        s32 *d;
        p = fn_8006CC18(a0, a1, &a, p);
        t = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        *a = t;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    }
    }
    return p;
}

s32 fn_8007253C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

void *fn_80072DE0(u8 *arg0) {
    extern u8 lbl_80200008;
    extern u8 lbl_80200009;
    extern u8 lbl_8020000A;
    extern u8 lbl_8020000B;
    extern void fn_800132CC(u8 *);
    extern void fn_80013B24(u8 *);
    extern void fn_80012E54(void *, u32);
    extern void fn_800135B4(void *, u32);
    s32 t = arg0[6];
    if (t == lbl_8020000B) {
        return fn_800132CC;
    }
    if (t == lbl_80200008) {
        return fn_80013B24;
    }
    if (t == lbl_80200009) {
        return fn_80012E54;
    }
    if (t == lbl_8020000A) {
        return fn_800135B4;
    }
    return 0;
}

u32 *fn_800734E4(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern u8 *fn_8000F478(u32 *, u32);
    extern s32 fn_8000ED48(u32 *, s32, s32);
    extern s32 fn_8000EDFC(s32, s32);
    extern s32 fn_8000EEAC(s32);
    extern s32 fn_8000F094(s32);
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        r = (s32)fn_8000F478(p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8000F478((u32 *)*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        fn_8000EDFC(0xFF, 0x10000);
        p++;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000ED48(p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_8000ED48((u32 *)*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000EEAC(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000EDFC(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000F094(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *fn_800757E0(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern void fn_8000AC94(s32, s32 *);
    extern void fn_8000AD30(void);
    extern s32 fn_8000AD80(s32, s32 *);
    extern void fn_8000AC5C(s32, s32 *);
    extern void fn_80009A48(s32, s32 *);
    extern s32 fn_80009974(s32, s32 *);
    s32 *a;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8000AC94(*a, a);
        break;
    case 1:
        fn_8000AD30();
        p += 1;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000AD80(*a, a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8000AC5C(*a, a);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80009A48(*a, a);
        break;
    case 11:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80009974(*a, a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *fn_80075BA4(void *arg0, void *arg1, u32 *arg2) {
    void fn_8000B310(void *, ...);
    void fn_800EF0E8(void *, u32 *);
    extern u8 lbl_80185F9C[];
    u32 sp14[64];
    s32 *p;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2++;
        fn_800EF0E8(sp14, arg2);
        p = (s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30);
        if (*p < 0) {
            fn_8000B310(lbl_80185F9C);
        } else {
            *p = *p + 1;
        }
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2++;
        *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30) = 0;
        break;
    }
    return arg2;
}

extern u8 lbl_80200008;
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern u8 lbl_8020000B;
void fn_800132CC(u8 *);
void fn_80013B24(u8 *);
extern void fn_80012E54(void *, u32);
extern void fn_800135B4(void *, u32);
extern void fn_8000B310(void *, ...);
extern void fn_800EF0E8(void *, u32 *);
extern u8 lbl_80185F9C[];
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, s32 **, s32 **, u32 *);
extern s32 fn_8001A3C4(s32, s32);
u32 *fn_80075C84(void *arg0, u8 *arg1, u32 *arg2) {
    u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    u32 *fn_8006CDC0(void *, u8 *, s32 **, s32 **, u32 *);
    s32 fn_8001A3C4(u32 *, s32);
    s32 *sp18;
    s32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, &sp18, arg2);
        r = fn_8001A3C4(arg2, *sp18 | 8);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        r = fn_8001A3C4((u32 *)*sp18, *sp14 | 8);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        break;
    }
    return arg2;
}

u32 *fn_800768F8(void *arg0, u8 *arg1, u32 *arg2) {
    u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    u32 *fn_8006CDC0(void *, u8 *, u32 **, u32 **, u32 *);
    s32 fn_800131E4(u32, u32);
    s32 fn_80013258(u32);
    s32 fn_80013260(u32);
    u32 *sp18;
    u32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, (void *)&sp18, arg2);
        r = fn_800131E4((u32)arg2, *sp18 | 1);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        r = fn_800131E4(*sp18, *sp14 | 1);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        break;
    case 2:
        arg2 = fn_8006CC18(arg0, arg1, (void *)&sp18, arg2);
        if (*sp18 == 0) {
            r = fn_80013260(*sp18);
            *(s32 *)(arg1 + 0x4C) = r;
            *(s32 *)(arg1 + 0x54) = r;
        } else {
            r = fn_80013258(*sp18);
            *(s32 *)(arg1 + 0x4C) = r;
            *(s32 *)(arg1 + 0x54) = r;
        }
        break;
    }
    return arg2;
}

u32 *fn_80076A38(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, void *, u32 *);
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern s32 fn_80013C70(s32, s32, s32);
    extern s32 fn_80013BE8(s32);
    extern void fn_80013E00(s32, f32);
    s32 *a;
    s32 *b;
    f32 *c;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_80013C70(*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80013BE8(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &c, p);
        fn_80013E00(*a, *c);
        break;
    }
    return p;
}

u32 *fn_80078884(void *arg0, u8 *arg1, u32 *arg2) {
    void *fn_80007870(void *, s32);
    u8 *fn_8000F478(u32 *, u32);
    u32 *fn_8006CC18(void *, u8 *, s32 **, u32 *);
    u32 *fn_8006CDC0(void *, u8 *, s32 **, void ***, u32 *);
    void *fn_80145108(void);
    void fn_801654D4(s32, void *, s32, s32, s32);
    void fn_80165D98(void);
    void fn_8016A2A4(void);
    void fn_8016C370(void *);
    s32 *sp18;
    void **sp14;
    s32 r;
    u8 *t;
    void *o;
    s32 *q;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, &sp18, arg2);
        t = fn_8000F478(arg2, *sp18 | 4);
        if (t == 0) {
            r = 0;
        } else {
            r = *(s32 *)(t + 0x34);
        }
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        q = (s32 *)*sp14;
        fn_801654D4(*sp18, (void *)q[0], q[1], q[2], 0);
        break;
    case 2:
        arg2 = fn_8006CC18(arg0, arg1, &sp18, arg2);
        q = (s32 *)*sp18;
        o = (void *)q[0];
        fn_801654D4(*(u16 *)((u8 *)o + 2), o, q[1], q[2], 0);
        break;
    case 3:
        fn_80165D98();
        fn_8016A2A4();
        arg2++;
        break;
    case 4:
        if (arg2[1] != 0) {
            o = fn_80007870(lbl_801A8760, 0x8C);
            memcpy(o, fn_80145108(), 0x8C);
            memset(o, 0, 8);
            *(s32 *)((u8 *)o + 0x84) = 0;
            fn_8016C370(o);
        } else {
            fn_8016C370(0);
        }
        arg2 += 2;
        break;
    }
    return arg2;
}

s32 fn_8007BD7C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD84(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD8C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD94(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD9C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

u32 *fn_8007C098(void *x, void *y, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_8003B440(s32, s32, s32);
    extern void fn_8003C6A4(s32, s32);
    extern void fn_80040014(s32, s32);
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(x, y, &a, &b, p);
        fn_8003B440(*a, *b, 0);
        break;
    case 1:
        p = fn_8006CDC0(x, y, &a, &b, p);
        fn_8003C6A4(*a, *b);
        break;
    case 2:
        p = fn_8006CDC0(x, y, &a, &b, p);
        fn_80040014(*a, *b);
        break;
    case 3:
        break;
    }
    return p;
}

typedef u32 *(*F6CDC0)(void *, void *, s32 **, s32 **, u32 *);
extern s32 fn_8003F524();
#pragma push
#pragma inline_depth(0)
u32 *fn_800811F4(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003E358((s32 *)*a, *b);
        break;
    case 1:
        p += 1;
        fn_8003E4A0(0);
        break;
    case 2:
        p += 1;
        fn_8003FC80(0);
        break;
    case 3:
        p += 1;
        fn_8003FCF4(0);
        break;
    case 4:
        p += 1;
        fn_8003FD04(0);
        break;
    case 5:
        p += 1;
        fn_8003FD14(0);
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8003FD24(*a, 0);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8003FE3C(*a, 0);
        break;
    case 8:
        p += 1;
        fn_8003FF2C(0);
        break;
    case 9:
        {
            extern void fn_8003FF3C();
            p += 1;
            fn_8003FF3C(0);
        }
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003FF88(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003FFA8(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003F524(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 13:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003E648(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}
#pragma pop
void fn_800835BC(void *a, char *p) {
    s32 v = *(s32 *)(*(char **)((char *)a + 0x10) + 0x38);
    *(s32 *)(p + 0) = 0x1020;
    *(s32 *)(p + 4) = 0;
    *(s16 *)(p + 8) = 0;
    *(s8 *)(p + 0xA) = 0;
    *(s32 *)(p + 0xC) = v;
    *(s16 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x1A) = 0;
    *(s16 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x1E) = 0;
    *(s16 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = 0;
    *(s16 *)(p + 0x26) = 0;
    *(s16 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2A) = 0;
    *(s32 *)(p + 0x2C) = 0;
    *(s32 *)(p + 0x30) = 0;
    *(s32 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
}

extern char jumptable_80186C28[];
void fn_8008363C(void *unused, void **p) {
    char *t = jumptable_80186C28;
    p[0xB] = t + 0x528;
    p[0xC] = t + 0x448;
    p[0xD] = t + 0x458;
    p[0xE] = t + 0x498;
    p[0xF] = t + 0x4A8;
    p[0x10] = t + 0x4B8;
    p[0x11] = t + 0x4C8;
    p[0x12] = t + 0x4D8;
    p[0x13] = t + 0x4E8;
    p[0x14] = t + 0x4F8;
    p[0x15] = t + 0x508;
    p[0x16] = t + 0x518;
}

s32 fn_800876F8(void) {
    extern void fn_8000FD54(s32);
    extern void fn_800C9A68(void);
    extern void fn_8000AC94(s32);
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_80087888(s32);
    extern u8 fn_801507F8(void);
    extern void fn_80009DF8(void);
    extern s32 fn_8000AD80(void *);
    extern void fn_800083E8(s32);
    extern void fn_80008310(s32, s32);
    extern void fn_80163388(void);
    extern void fn_80007108(void);
    extern void fn_800072EC(void);
    extern void fn_800082A8(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_800879F8(s32);
    extern void fn_800105A8(void);
    extern void fn_8000EDFC(s32, s32);
    u8 *g;
    s32 *cnt;
    s32 *res;
    s32 neg;

    fn_8000FD54(0);
    fn_800C9A68();
    fn_8000AC94(1);
    fn_80007420(0);
    fn_8000709C();
    fn_800A3C58(0x100, 0);
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    fn_80087888(9);
    cnt = (s32 *)(g + 0x3C);
    while (*res >= 0) {
        *cnt = fn_801507F8();
        neg = -1;
        while ((u32)*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                fn_800083E8(1);
                *res = neg;
            }
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        fn_80007108();
        *cnt = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            fn_800083E8(1);
            *res = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800072EC();
    }
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_800879F8(9);
    fn_800105A8();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

extern u8 lbl_801874A8[];
extern u8 lbl_801AC8F0[];
void fn_80087A28(void);
void fn_8008B190(void);
void fn_8006BDA8(s32);
s32 fn_8005A654(void);
s32 fn_800885B4(void);
s32 fn_80088750(s32);
s32 fn_8005A654();
s32 fn_800885B4();
#pragma inline_depth(0)
void fn_80087888(u32 arg0) {
    s32 h;
    switch (arg0) {
    case 0:
        memset(lbl_801AC8F0, 0, 0x12);
        break;
    case 1:
        fn_80087A28();
        break;
    case 2:
        fn_8008B190();
        break;
    case 3:
        fn_80051E30(0);
        break;
    case 4:
        fn_8006BDA8(((u16)fn_80159278() * 3) / 65536);
        break;
    case 5:
        fn_8002E124(0, ((u16)fn_80159278() * 4) / 65536);
        break;
    case 6:
        fn_8005A654(0);
        break;
    case 7:
        fn_8000CAD4(0x2000);
        h = fn_8000E06C(lbl_801874A8, 0);
        fn_800A5AC4(fn_8001A3C4((s32)lbl_801874A8 + 0x14, 0x800), 0x69);
        fn_800A5AC4(fn_8001A3C4((s32)lbl_801874A8 + 0x24, 0x800), 0x68);
        fn_8000E338(h);
        fn_8000CAD4(0);
        fn_80068DC8(0);
        break;
    case 8:
        fn_800885B4(0);
        break;
    case 9:
        if (lbl_801A8C34[9] & 0x400) {
            fn_80088750(1);
        } else if (lbl_801A8C34[9] & 0x800) {
            fn_80088750(0);
        } else {
            fn_80088750(0);
        }
        break;
    }
}
#pragma inline_depth(1000)
void fn_8008B204(void);
void fn_800879F8(s32 arg0) {
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 2:
        fn_8008B204();
        break;
    }
}

void fn_80087A28(void) {
    extern char fn_80087A98[];
    extern char lbl_80187508[];
    s32 *temp_r3;

    fn_800A5AC4(fn_8001A3C4((s32)lbl_80187508, 0x800), 0x69);
    temp_r3 = fn_80007F88(6, fn_80087A98, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

s32 fn_800885B4(void) {
    extern char fn_800885F0[];
    s32 *p = fn_80007F88(5, fn_800885F0, 0x10);
    *p = 0;
    return 0;
}

s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2);
s32 fn_8008ED30(void);
s32 fn_800885F0(s32 *arg0, u32 arg1) {
    extern char lbl_801876AC[];
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[2] = 0;
        arg0[1] = 0;
        arg0[3] = 0;
        arg0[0] = 1;
        break;
    case 1:
        arg0[3] = fn_8000DE60(lbl_801876AC, 0);
        if (arg0[3] >= 0) {
            arg0[1] = fn_8008ECA8(0x11, 2, 0);
            arg0[2] = arg0[2] + 1;
            fn_8000E338(arg0[3]);
            arg0[0] = 2;
        }
        break;
    case 2:
        if (*(u32 *)((u8 *)&lbl_801A8C34 + 0x28) & 0x100) {
            fn_8008F5E8(0x300, 0x225, 0x7F00, 0);
        } else if (*(u32 *)((u8 *)&lbl_801A8C34 + 0x28) & 0x200) {
            arg0[0] = 0xF0;
        }
        break;
    case 0xF0:
        while (arg0[2] != 0) {
            fn_8008ED30();
            arg0[2] = arg0[2] - 1;
        }
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_80088750(s32 arg0) {
    extern char fn_8008882C[];
    extern char fn_80088CE4[];
    extern char lbl_801876C4[];
    extern char lbl_801876D8[];
    s32 t;
    s32 *p;

    switch (arg0) {
    case 0:
        p = fn_80007F88(5, fn_8008882C, 0x10);
        fn_8000CAD4(0x2000);
        t = fn_8000E06C(lbl_801876C4, 0);
        fn_800A5AC4(fn_8001A3C4((s32)lbl_801876D8, 0x800), 0x69);
        fn_8000E338(t);
        fn_8000CAD4(0);
        break;
    case 1:
        p = fn_80007F88(5, fn_80088CE4, 0x10);
        break;
    }
    p[0] = 0;
    p[1] = arg0;
    return 0;
}

extern void fn_800897FC(void *);
extern void fn_8008AF5C(void *);
extern f32 lbl_80200DA0;
s32 fn_8008962C(s32 *arg0, u32 arg1) {
    u32 flags;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        if (arg1 & 0x40000000) {
            arg0[0] = 0xF8;
            return 1;
        }
        if (arg1 & 0x80000000) {
            arg0[0] = 1;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[0] = 1;
        break;
    case 1:
        if ((u32)arg0[5] == 0) {
            return 0;
        }
        if (lbl_801AA1F8[0] == 0 || (arg0[1] & 0x100)) {
            fn_800897FC(arg0);
        }
        flags = arg0[1];
        if (flags & 0x10) {
            if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 4)) {
                return 0;
            }
        } else if (flags & 0x20) {
            if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10)) {
                return 0;
            }
        }
        if (flags & 0x10000) {
            return 0;
        }
        if (arg0[0x19] == 0 || arg0[0x1B] == 0) {
            if (lbl_80200DA0 == ((f32 *)arg0)[0x45] || lbl_80200DA0 == ((f32 *)arg0)[0x46]) {
                return 0;
            }
        }
        fn_8008AF5C(arg0);
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        *(s32 *)arg0[0x11] = 0;
        arg0[0] = -1;
        fn_800085D0(arg0);
        break;
    case 0xF2:
    case 0xF7:
        break;
    }
    return 0;
}

void fn_8008AF5C(void *p) {
    Obj8008AF5C *arg0 = p;
    extern void fn_800A5ED8(u16, s32);
    extern void fn_800A5F34(u16, s32);
    extern void fn_800A5F90(u8, u8, u8);
    extern void fn_800A5FDC(s32);
    extern void fn_800A5FF8(u8);
    extern void fn_800A600C(s16, s16);
    extern void fn_800A6024(s16);
    extern void fn_800A6038(s16, s16);
    extern void fn_800A6050(s32);
    extern void fn_800A60AC(f32);
    extern void fn_800A60EC(s32, f32);
    extern void fn_800A6150(void *);
    extern void fn_800A6218(void);
    extern void fn_800A6B0C(s32);
    extern void fn_800A6CD8(s32, s32);
    extern void fn_800A711C(u8, u8, s8);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s16, s16);
    extern void fn_800A7A8C(s32);
    extern void fn_800A7B30(s32);
    extern void fn_800ABDBC(u16, void *, void *, s32, s32, s32, void *, u16, f32);
    switch (arg0->unk4 & 0x7F) {
    case 1:
        fn_800A76F0(arg0->unk4C >> 16, arg0->unk54 >> 16);
        fn_800A711C(arg0->unk64, arg0->unk6C, arg0->unk74);
        fn_800A73DC(arg0->unk5C);
        fn_800A7B30(arg0->unk48);
        fn_800A6B0C(arg0->unkDC);
        fn_800A7A8C(~arg0->unk48);
        break;
    case 2:
        fn_800A76F0(arg0->unk4C >> 16, arg0->unk54 >> 16);
        fn_800A711C(arg0->unk64, arg0->unk6C, arg0->unk74);
        fn_800A73DC(arg0->unk5C);
        fn_800A7B30(arg0->unk48);
        fn_800A6CD8(arg0->unkD4, arg0->unkD8);
        fn_800A7A8C(~arg0->unk48);
        break;
    case 0x80:
        break;
    case 0x10:
    case 0x20:
        if (arg0->unk4 & 0x20000) {
            fn_800A5F34(arg0->unkE0, arg0->unkE4);
        } else {
            fn_800A5ED8(arg0->unkE0, arg0->unkE4);
        }
        fn_800A5F90(arg0->unkE8, arg0->unkE9, arg0->unkEA);
        fn_800A5FF8(arg0->unkEB);
        fn_800A600C(arg0->unk4C / 65536, arg0->unk54 / 65536);
        fn_800A6038(arg0->unk64, arg0->unk6C);
        fn_800A6024(arg0->unkEC);
        fn_800A6050(arg0->unk5C);
        fn_800A60AC(arg0->unkF0);
        fn_800A60EC(0x200, arg0->unk7C);
        fn_800A60EC(0x400, arg0->unk84);
        fn_800A60EC(0x800, arg0->unk8C);
        fn_800A6150(arg0->unk94);
        fn_800A5FDC(arg0->unk48);
        fn_800A6218();
        break;
    case 0x40:
        fn_800ABDBC(arg0->unkF8, arg0->unkFC, arg0->unk114, arg0->unk5C, arg0->unk124, arg0->unk128, arg0->unk94, arg0->unk48, arg0->unk8C);
        break;
    }
}

void fn_8008B190(void) {
    extern void *fn_8001A3C4(void *, s32);
    extern u8 lbl_80188450[];
    fn_800A5AC4((s32)fn_8001A3C4(lbl_80188450, 0x800), 0x6A);
    fn_800A5AC4((s32)fn_8001A3C4(lbl_80188450 + 0x10, 0x800), 0x6B);
    fn_800A5AC4((s32)fn_8001A3C4(lbl_80188450 + 0x20, 0x800), 0x69);
    fn_8008B5F0();
    fn_8008C364();
    fn_8008B22C();
}

void fn_8008B204(void) {
    M2C_UNK fn_8008C304();
    M2C_UNK fn_8008C608();
    M2C_UNK fn_8008B5EC();
    fn_8008C304();
    fn_8008C608();
    fn_8008B5EC();
}

void fn_8008B22C(void) {
    s32 *fn_80007F88(s32, void *, s32);
    void *memset(void *, s32, s32);
    extern char fn_8008B284[];
    s32 *temp_r3;

    temp_r3 = fn_80007F88(0xF, fn_8008B284, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

void fn_8008B5EC(void) {

}

void fn_8008B5F0(void) {
    extern u8 lbl_8020000B;
    extern f32 lbl_80200DB0;
    extern char lbl_801A8760[];
    extern void fn_800132CC(u8 *);
    extern void fn_8008B824();
    extern void fn_8008C338();
    extern s32 fn_8008B6FC(void);
    void *fn_801623A4(s32, s32, s32);
    void fn_801631CC(void *, u8, s32);
    void fn_80162AD4(void *, void *, s32);
    void fn_80161F10(void *, void *, s32);
    void *fn_80007870(void *, s32);
    void fn_80163294(void *, s32, void *, void *);
    void fn_801436D0(s32, f32 *);
    void fn_801437A8(s32, f32 *);
    f32 fn_801446C4(s32);
    f32 fn_80144C08(s32);
    u8 *n = fn_801623A4(0, 0, 0x80);
    s32 o = fn_8008B6FC();
    f32 *p;
    fn_801631CC(n, lbl_8020000B, o);
    fn_80162AD4(n, fn_800132CC, 0xA);
    *(s32 *)(n + 0x24) = 0x40100001;
    *(s32 *)(n + 0x20) = 0;
    fn_80161F10(n, fn_8008B824, 0);
    p = fn_80007870(lbl_801A8760, 0x2C);
    memset(p, 0, 0x2C);
    fn_801436D0(o, p + 5);
    fn_801437A8(o, p + 2);
    p[9] = fn_80144C08(o);
    p[10] = fn_801446C4(o);
    p[8] = lbl_80200DB0;
    fn_80163294(n, 0, fn_8008C338, p);
}

s32 fn_8008B6FC(void) {
    extern f32 lbl_80200DB0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DB8;
    extern f32 lbl_80200DBC;
    extern f32 lbl_80200DC0;
    extern f32 lbl_80200DC4;
    extern f32 lbl_80200DC8;
    extern f32 lbl_80200DCC;
    u8 sp24[12];
    u8 sp14[16];
    f32 v[3];
    f32 *p;
    s32 o;

    o = fn_80145110();
    fn_801450D8(o, 0);
    fn_80145064(o, 1);
    fn_80144F78(o, sp14);
    fn_80144F24(o, sp24);
    fn_80145030(o, lbl_80200DB4, lbl_80200DB8, lbl_80200DB4, lbl_80200DBC);
    fn_80144F5C(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_80200DB4;
    p[1] = lbl_80200DC0;
    p[2] = lbl_80200DC4;
    fn_80143814(o, p);
    p[0] = lbl_80200DB4;
    p[1] = lbl_80200DC0;
    p[2] = lbl_80200DB4;
    fn_8014373C(o, p);
    fn_80144888(o, lbl_80200DB4);
    fn_80144EEC(o, lbl_80200DB0);
    fn_80144F14(o, lbl_80200DC8);
    fn_801450B4(o, lbl_80200DB4, lbl_80200DBC, lbl_80200DB4, lbl_80200DB8);
    fn_80145074(o, lbl_80200DC0, lbl_80200DCC);
    return o;
}

void fn_8008B824(void *arg0) {
    extern void fn_8008BA28(int, void *, f32, f32);
    extern void fn_8008BB8C(int, void *, f32, f32);
    extern void fn_8008BC9C(int, void *, f32, f32);
    extern void fn_8008C154(int, void *);
    extern u8 lbl_80188450[];
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801FE9A0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DD0;
    extern f32 lbl_80200DD4;
    extern f32 lbl_80200DD8;
    char *p = *(char **)((char *)arg0 + 0x2C);
    int a = *(int *)((char *)arg0 + 0x28);
    u8 *s = lbl_80188450;
    s16 v;
    int x;
    if (*(u32 *)(lbl_801A8C74 + 0x28) & 1) {
        v = *(s16 *)(p + 4);
        if (v <= 0) x = 0; else x = v - 1;
        *(s16 *)(p + 4) = x;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x28) & 2) {
        v = *(s16 *)(p + 4);
        if (v >= 3) x = 3; else x = v + 1;
        *(s16 *)(p + 4) = x;
    }
    switch (*(s16 *)(p + 4)) {
    case 0:
        fn_8008BA28(a, p, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 1:
        fn_8008BB8C(a, p, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 2:
        fn_8008BC9C(a, p, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 3:
        if (lbl_80200DB4 != *(f32 *)(lbl_801A8C74 + 0xC) || lbl_80200DB4 != *(f32 *)(lbl_801A8C74 + 0x10)) {
            f32 y = lbl_80200DD0;
            f32 z = lbl_80200DB4;
            *(f32 *)(p + 8) = z;
            *(f32 *)(p + 0xC) = y;
            *(f32 *)(p + 0x10) = lbl_80200DD4;
            *(f32 *)(p + 0x14) = z;
            *(f32 *)(p + 0x18) = y;
            *(f32 *)(p + 0x1C) = z;
            *(f32 *)(p + 0x24) = lbl_80200DD8;
            *(f32 *)(p + 0x28) = z;
        }
        break;
    }
    fn_8008C154(a, p);
    fn_800087DC(0x30, 0x20);
    switch (*(s16 *)(p + 4)) {
    case 0: fn_80008924((char *)s + 0x160); return;
    case 1: fn_80008924((char *)s + 0x170); return;
    case 2: fn_80008924((char *)s + 0x180); return;
    case 3: fn_80008924((char *)&lbl_801FE9A0); return;
    }
}

void fn_8008BA28(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f lbl_80179D20;
    extern f32 lbl_80200DB4, lbl_80200DDC, lbl_80200DE0, lbl_80200DE4, lbl_80200DE8, lbl_80200DEC;
    void fn_8008C0D4(s32, void *);
    f32 fn_8008C11C(s32);
    f32 fn_800F01A4(f32);
    void fn_80103310(void *, void *, f32);
    void fn_80103888(void *, void *, void *);
    void fn_80103B58(s32, void *, s32);
    void fn_80103B7C(void *, void *, f32);
    void fn_80103B98(void *, void *);
    f32 fn_80103C30(void *, void *);
    void fn_80103C50(void *, void *, void *);
    V3f sp60;
    V3f sp54;
    V3f sp48 = lbl_80179D20;
    f32 sp18[12];
    f32 b, a;
    if (lbl_80200DB4 != farg0 || lbl_80200DB4 != farg1) {
        fn_8008C0D4(arg1, &sp60);
        a = fn_800F01A4(fn_80103C30(&sp60, &sp48));
        a = lbl_80200DDC * a;
        b = lbl_80200DE0 * farg1;
        if (a + b > lbl_80200DE4) b = lbl_80200DE4 - a;
        if (a + b < lbl_80200DE8) b = lbl_80200DE8 - a;
        fn_80103C50(&sp48, &sp60, &sp54);
        fn_80103B98(&sp54, &sp54);
        fn_80103310(sp18, &sp54, lbl_80200DEC * b);
        fn_80103888(sp18, &sp60, &sp60);
        b = fn_8008C11C(arg1);
        fn_80103310(sp18, &sp48, lbl_80200DEC * (lbl_80200DE0 * farg0));
        fn_80103888(sp18, &sp60, &sp60);
        fn_80103B7C(&sp60, &sp60, b);
        fn_80103B58(arg1 + 0x14, &sp60, arg1 + 8);
    }
}

extern f32 lbl_80200DB4;
extern f64 lbl_80200E10;
extern f64 lbl_80200E18;
static inline f32 fsqrt_8008BD1C(f32 d) {
    if (d > lbl_80200DB4) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
        r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
        r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

void fn_8008BB8C(s32 arg0, u8 *arg1, f32 farg0, f32 farg1) {
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DEC;
    extern f32 lbl_80200DF0;
    extern f32 lbl_80200DF4;
    extern f32 lbl_80200DF8;
    char sp24[12];
    char sp18[12];
    void fn_8008BEE4(void *, void *);
    void fn_8008BD1C(void *, void *);
    f32 fn_8008C11C(void *);
    f32 fn_800F02C0(f32, f32);
    void fn_80103B34(void *, void *, void *);
    void fn_80103B7C(void *, void *, f32);
    if (lbl_80200DB4 != farg0 || lbl_80200DB4 != farg1) {
        f32 len, b;
        f32 k;
        fn_8008BEE4(arg1, sp24);
        fn_8008BD1C(arg1, sp18);
        len = fn_8008C11C(arg1);
        k = lbl_80200DEC;
        b = lbl_80200DF0 * (lbl_80200DF4 * (len * fn_800F02C0(k * *(f32 *)(arg1 + 0x24) * lbl_80200DF8, k)));
        fn_80103B7C(sp24, sp24, b * -farg0);
        fn_80103B7C(sp18, sp18, b * farg1);
        fn_80103B34(arg1 + 0x14, sp24, arg1 + 0x14);
        fn_80103B34(arg1 + 0x14, sp18, arg1 + 0x14);
        fn_80103B34(arg1 + 8, sp24, arg1 + 8);
        fn_80103B34(arg1 + 8, sp18, arg1 + 8);
    }
}

void fn_8008BC9C(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    extern f32 lbl_80200DB0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DE8;
    char sp18[12];
    void fn_8008C0D4(s32, void *);
    f32 fn_8008C11C(s32);
    void fn_80103B58(s32, void *, s32);
    void fn_80103B7C(void *, void *, f32, f32);
    if (lbl_80200DB4 != farg1) {
        f32 len;
        fn_8008C0D4(arg1, sp18);
        len = fn_8008C11C(arg1);
        fn_80103B7C(sp18, sp18, len * (lbl_80200DE8 - (lbl_80200DB0 * farg1)), lbl_80200DB0);
        fn_80103B58(arg1 + 0x14, sp18, arg1 + 8);
    }
}

void fn_8008BD1C(s32 arg0, void *arg1) {
    extern f64 lbl_80200E00;
    extern f64 lbl_80200E08;
    void fn_8008C0D4(s32, void *);
    void fn_80103310(void *, void *, f32);
    void fn_801038DC(void *, void *, void *);
    void fn_80103B98(void *, void *);
    f32 a[3];
    f32 b[3];
    char q[16];
    char m[48];
    f32 d;
    f64 t;
    fn_8008C0D4(arg0, a);
    t = lbl_80200E00;
    if (t - __fabs(a[1]) < lbl_80200E08) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    fn_80103310(m, a, -*(f32 *)(arg0 + 0x28));
    fn_801038DC(m, b, q);
    fn_80103B98(q, arg1);
}

void fn_8008BEE4(s32 arg0, void *arg1) {
    extern f64 lbl_80200E00;
    extern f64 lbl_80200E08;
    void fn_8008C0D4(s32, void *);
    void fn_80103310(void *, void *, f32);
    void fn_801038DC(void *, void *, void *);
    void fn_80103B98(void *, void *);
    void fn_80103C50(void *, void *, void *);
    f32 d;
    f64 t;
    char v1[12];
    char v0[12];
    char m[48];
    char q[12];
    f32 b[3];
    f32 a[3];
    fn_8008C0D4(arg0, v0);
    fn_8008C0D4(arg0, a);
    t = lbl_80200E00;
    if (t - __fabs(a[1]) < lbl_80200E08) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    fn_80103310(m, a, -*(f32 *)(arg0 + 0x28));
    fn_801038DC(m, b, q);
    fn_80103B98(q, v1);
    fn_80103C50(v1, v0, arg1);
    fn_80103B98(arg1, arg1);
}

void fn_8008C0D4(s32 arg0, s32 arg1) {
    M2C_UNK fn_80103B58(s32, s32, s32, s32);
    M2C_UNK fn_80103B98(s32, s32);
    fn_80103B58(arg0 + 0x14, arg0 + 8, arg1, arg0);
    fn_80103B98(arg1, arg1);
}

void fn_8008C11C(s32 arg0) {
    void fn_80103B58(s32, s32, void *);
    void fn_80103BF4(void *);
    char spC[8];
    fn_80103B58(arg0 + 0x14, arg0 + 8, spC);
    fn_80103BF4(spC);
}

void fn_801437A8(s32, f32 *);
void fn_801436D0(s32, f32 *);
f32 fn_801446C4(s32);
f32 fn_80144C08(s32);
void fn_80144C2C(s32, f32);
void fn_8008C154(s32 o, f32 *p) {
    f32 v;
    f32 *dp;
    f32 b[3];
    f32 a[3];
    f32 d[3];

    dp = d;
    fn_801437A8(o, a);
    dp[0] = p[2] - a[0];
    dp[1] = p[3] - a[1];
    dp[2] = p[4] - a[2];
    dp[0] = p[8] * dp[0];
    dp[1] *= p[8];
    dp[2] *= p[8];
    a[0] += dp[0];
    a[1] += dp[1];
    a[2] += dp[2];
    fn_80143814(o, a);
    fn_801436D0(o, b);
    dp[0] = p[5] - b[0];
    dp[1] = p[6] - b[1];
    dp[2] = p[7] - b[2];
    dp[0] = p[8] * dp[0];
    dp[1] *= p[8];
    dp[2] *= p[8];
    b[0] += dp[0];
    b[1] += dp[1];
    b[2] += dp[2];
    fn_8014373C(o, b);
    v = fn_801446C4(o);
    fn_80144888(o, p[8] * (p[10] - v) + v);
    v = fn_80144C08(o);
    fn_80144C2C(o, p[8] * (p[9] - v) + v);
}

void *fn_8008C304(void) {
    extern void **lbl_801FFFEC;
    while (*lbl_801FFFEC != 0) {
        fn_8016247C();
    }
    return *lbl_801FFFEC;
}

void fn_8008C338(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_8008C364(void) {
    s32 fn_801623A4(s32, s32, s32);
    void fn_801628D4(s32, void *, s32, s32);
    void fn_80161F10(s32, void *, s32);
    extern char fn_8008C3C8[];
    extern char fn_8008C3CC[];
    s32 temp = fn_801623A4(0xA000, 0x28, 0x80);
    fn_801628D4(temp, fn_8008C3CC, 0x1E, 0x80);
    fn_80161F10(temp, fn_8008C3C8, 0);
}

void fn_8008C3C8(void) {

}

void fn_8008C3CC(void) {
    extern s32 lbl_801FF608;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DC0;
    extern f32 lbl_80200E20;
    extern f32 lbl_80200E24;
    extern f32 lbl_80200E28;
    extern void fn_8013CE34(s32, s32, s32);
    u8 sp14[0x30];
    s32 pad[3];
    s32 i;
    f32 lim, nlim, x;
    if (lbl_801FF608 > 10) {
        fn_8014DE0C(0, 2);
        fn_8014428C(fn_80145108(), (void *)sp14);
        fn_8011DC60(sp14, 0);
        fn_8013CCF0(0xC, 5);
        fn_80119668(0xA8, 0, 6);
        PV_80091CEC(lbl_80200E20, lbl_80200DB4, lbl_80200DB4, 0xFF, 0, 0, 0xFF)
        PV_80091CEC(lbl_80200E24, lbl_80200DB4, lbl_80200DB4, 0xFF, 0, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200E20, lbl_80200DB4, 0, 0xFF, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200E24, lbl_80200DB4, 0, 0xFF, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200DB4, lbl_80200E20, 0, 0, 0xFF, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200DB4, lbl_80200E24, 0, 0, 0xFF, 0xFF)
        fn_8014DE0C(0, 2);
        fn_8013CE34(1, 3, 1);
        fn_8014428C(fn_80145108(), (void *)sp14);
        fn_8011DC60(sp14, 0);
        fn_8013CCF0(6, 5);
        fn_80119668(0xA8, 0, 0x54);
        lim = lbl_80200E28;
        nlim = -lim;
        for (i = -10; i < 11; i++) {
            x = lbl_80200DC0 * (f32)i;
            PV_80091CEC(x, lbl_80200DB4, nlim, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(x, lbl_80200DB4, lim, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(nlim, lbl_80200DB4, x, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(lim, lbl_80200DB4, x, 0x7F, 0x7F, 0x7F, 0xFF)
        }
    }
}

void *fn_8008C608(void) {
    extern struct { u8 pad[0xA0]; void *unkA0; } *lbl_801FFFEC;
    while (lbl_801FFFEC->unkA0 != 0) {
        fn_8016247C();
    }
    return lbl_801FFFEC->unkA0;
}

void fn_8008CBF4(void) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_80200DB0, lbl_80200DF4, lbl_80200E20, lbl_80200E44, lbl_80200E50;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FE9FC += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FE9FC -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA00 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA00 -= lbl_80200DB0;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FE9F0 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FE9F0 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FE9F4 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FE9F4 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FE9F8 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FE9F8 -= lbl_80200DB0;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9F0 = lbl_80200E20;
        lbl_801FE9F4 = lbl_801FE9FC = lbl_80200E44;
        lbl_801FE9F8 = lbl_80200E50;
        lbl_801FEA00 = lbl_80200DF4;
    }
    fn_80008924(lbl_8018863C, lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8);
    fn_80008924(lbl_801885FC, lbl_801FE9FC, lbl_801FEA00);
}

void fn_8008D870(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = lbl_801FEA04;
        a[1] = lbl_801FEA08;
        a[2] = lbl_801FEA0C;
        b[0] = lbl_801FEA10;
        b[1] = lbl_801FEA14;
    } else {
        a[0] = lbl_801FE9F0;
        a[1] = lbl_801FE9F4;
        a[2] = lbl_801FE9F8;
        b[0] = lbl_801FE9FC;
        b[1] = lbl_801FEA00;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x10000, 0, 0x214, lbl_80200DB4);
}

void fn_8008D910(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -lbl_801FEA04;
        a[1] = lbl_801FEA08;
        a[2] = lbl_801FEA0C;
        b[0] = lbl_801FEA10;
        b[1] = lbl_801FEA14;
    } else {
        a[0] = -lbl_801FE9F0;
        a[1] = lbl_801FE9F4;
        a[2] = lbl_801FE9F8;
        b[0] = lbl_801FE9FC;
        b[1] = lbl_801FEA00;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x11010, 0, 0x214, lbl_80200DB4);
}

void fn_8008D9BC(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34, lbl_801FEA38, lbl_801FEA3C;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = lbl_801FEA2C;
        a[1] = lbl_801FEA30;
        a[2] = lbl_801FEA34;
        b[0] = lbl_801FEA38;
        b[1] = lbl_801FEA3C;
    } else {
        a[0] = lbl_801FEA18;
        a[1] = lbl_801FEA1C;
        a[2] = lbl_801FEA20;
        b[0] = lbl_801FEA24;
        b[1] = lbl_801FEA28;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void fn_8008DA5C(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34, lbl_801FEA38, lbl_801FEA3C;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -lbl_801FEA2C;
        a[1] = lbl_801FEA30;
        a[2] = lbl_801FEA34;
        b[0] = -lbl_801FEA38;
        b[1] = lbl_801FEA3C;
    } else {
        a[0] = -lbl_801FEA18;
        a[1] = lbl_801FEA1C;
        a[2] = lbl_801FEA20;
        b[0] = -lbl_801FEA24;
        b[1] = lbl_801FEA28;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void fn_8008DB0C(void) {
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DE8;
    void fn_800A5F34(s16 arg0, s32 arg1);
    void fn_800A5FDC(s32 a);
    void fn_800A6050(s32 arg0);
    void fn_800A60AC(f32 farg0);
    void fn_800A60C0(f32 farg0);
    fn_800A5F34(0x6B, 7);
    fn_800A5F90(1, 0, 0);
    fn_800A600C(0x140, 0xA0);
    fn_800A6038(0x280, 0xF0);
    fn_800A6050(-1);
    fn_800A60AC(lbl_80200DE8);
    fn_800A60C0(lbl_80200DB4);
    fn_800A5FDC(0x4000);
    fn_800A6218();
    fn_800A5F34(0x6B, 6);
    fn_800A5F90(4, 0, 0);
    fn_800A600C(0x140, 0xA0);
    fn_800A6038(0x140, 0xC0);
    fn_800A6050(-1);
    fn_800A60AC(lbl_80200DE8);
    fn_800A60C0(lbl_80200DB4);
    fn_800A5FDC(0x4000);
    fn_800A6218();
}

s32 fn_8008DFB4(s32 arg0, s32 arg1) {
    extern char lbl_801A8760[];
    extern char lbl_801FEA40[8], lbl_801FEA48[8], lbl_801FEA50[8], lbl_801FEA58[8];
    extern s32 *lbl_801FF63C;
    extern s32 lbl_801FF640, lbl_801FF644;
    s32 a, b, c, d;
    s32 *node;
    s32 r27;
    char sp20[200];
    char pad[16];

    lbl_801FF640 += 1;
    lbl_801FF644 += 1;
    fn_800ED4AC(sp20, lbl_801FEA40, arg0);
    a = fn_8000BE30(sp20);
    if (a == 0) {
        return 0;
    }
    fn_800ED4AC(sp20, lbl_801FEA48, arg0);
    b = fn_8000BE30(sp20);
    if (b == 0) {
        return 0;
    }
    fn_800ED4AC(sp20, lbl_801FEA50, arg0);
    c = fn_8000BE30(sp20);
    if (c == 0) {
        return 0;
    }
    fn_800ED4AC(sp20, lbl_801FEA58, arg0);
    d = fn_8000BB98((s32)sp20);
    if (d == 0) {
        return 0;
    }
    r27 = fn_8012EDCC(b, arg1, d, c, a);
    fn_800077F8(lbl_801A8760, d);
    node = (s32 *)fn_801616E4(0x10);
    node[1] = a;
    node[2] = b;
    node[3] = c;
    node[0] = (s32)lbl_801FF63C;
    lbl_801FF63C = node;
    return r27;
}

extern Node161 **lbl_801FFFC4;
extern Node161 *lbl_801FFFC0;
s32 fn_80125064(s32);
void fn_8008E0FC(void) {
    Node161 *n = *lbl_801FFFC4;
    while (n != NULL) {
        Node161 *next = n->next;
        if ((u32)(fn_80125064(n->id) + 0x10000) == 0xffff) {
            Node161 **pp = lbl_801FFFC4;
            while (*pp != NULL) {
                if (*pp == n) {
                    *pp = n->next;
                    n->next = lbl_801FFFC0;
                    lbl_801FFFC0 = n;
                    break;
                }
                pp = (Node161 **)*pp;
            }
        }
        n = next;
    }
}

void fn_8008E190(s32 arg0) {
    s32 r = fn_80124F10(arg0 + 0x80, 0xFF, 0x40, 0, 2, 0x5B, lbl_801FF634, 0x5D, 0);
    if (lbl_801FFFC0 != NULL || (fn_8008E0FC(), lbl_801FFFC0 != NULL)) {
        Node161 *t = lbl_801FFFC0;
        lbl_801FFFC0 = t->next;
        t->id = r;
        t->key = arg0;
        t->next = *lbl_801FFFC4;
        *lbl_801FFFC4 = t;
    }
}

void fn_8008E238(s32 arg0) {
    if (arg0 < 0) {
        fn_8014D92C(NULL);
        return;
    }
    fn_8014D92C(fn_8008E190);
}

s32 fn_8008E274(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_8010A9C4(void *, s32);
    extern void fn_8010B5EC(void);
    extern void fn_8010A37C(s32);
    extern s32 fn_8010A95C(s32);
    extern void fn_80161768(s32, s32, s32, s32);
    extern s32 fn_8008E870(void);
    extern void fn_8008F7F0(void);
    extern void fn_80091180(void);
    extern int fn_8008E740(int);
    extern int fn_8008E7AC(int);
    extern char lbl_801ACE50[];
    extern u8 lbl_801ACD50[0x100];
    extern s32 lbl_801FF614, lbl_801FF618, lbl_801FF61C, lbl_801FF620;
    extern s32 lbl_801FF628, lbl_801FF62C, lbl_801FF630;
    u32 i;

    if (arg3 == 0) {
        fn_8010A9C4(lbl_801ACE50, 8);
        fn_8010B5EC();
        fn_8010A37C(0);
        fn_8010A95C(0x500000);
        {
            s32 base = fn_8010A95C(0x100000);
            fn_8000C85C(base, 0x1000000 - base);
        }
    }
    fn_80161768(0x20, 0, 0x20, 0x500000);
    fn_80091180();
    lbl_801FF618 = 0;
    lbl_801FF61C = 0;
    lbl_801FF620 = -1;
    lbl_801FF628 = 0;
    lbl_801FF62C = 0x2000;
    lbl_801FF630 = 0;
    lbl_801FF614 = 0;
    fn_8008E740(arg1);
    fn_8008E7AC(arg2);
    fn_8008E870();
    fn_8008F7F0();
    fn_8014D92C(fn_8008E190);
    for (i = 0; i < 0x100; i++) {
        lbl_801ACD50[i] = 0;
    }
    return 0;
}

s32 fn_8008E470(void) {
    M2C_UNK fn_8008E4C8();
    M2C_UNK fn_8008E870();
    M2C_UNK fn_8008ECA8(M2C_UNK, M2C_UNK, M2C_UNK);
    fn_8008E870();
    fn_8008ECA8(0, 0, 0);
    fn_8008ECA8(0, 1, 0);
    fn_8008ECA8(0, 5, 0);
    fn_8008E4C8();
    return 0;
}

extern char lbl_801AC908[];
extern f32 lbl_80200E70;
extern f32 lbl_80200E74;
extern f32 lbl_80200E78;
extern f32 lbl_80200E7C;
extern f32 lbl_80200E80;
extern f32 lbl_80200E84;
extern void fn_80137F00(void *, s32, s32, s32);
extern void fn_80139154(void *);
extern void fn_80137E4C(void);
extern void fn_80138D94(void);
extern void fn_8012521C(s32, void *, void *, s32, s32, void *, void *, s32, s32);
extern void fn_80091570(u8, u8);
extern void fn_80161BF8(u8, s32);
void fn_8008E4C8(void) {
    extern s32 lbl_801FF638;
    lbl_801FF634 = 0;
    lbl_801FF638 = 0;
    *(u8 *)(lbl_801AC908 + 0x72C) = 0;
    *(f32 *)(lbl_801AC908 + 0x738) = lbl_80200E70;
    *(f32 *)(lbl_801AC908 + 0x740) = lbl_80200E74;
    *(f32 *)(lbl_801AC908 + 0x73C) = lbl_80200E78;
    *(f32 *)(lbl_801AC908 + 0x730) = lbl_80200E7C;
    *(f32 *)(lbl_801AC908 + 0x744) = lbl_80200E80;
    *(f32 *)(lbl_801AC908 + 0x734) = lbl_80200E84;
    *(s32 *)(lbl_801AC908 + 0x974) = 0xFA;
    *(s32 *)(lbl_801AC908 + 0x978) = 0xFA;
    *(s32 *)(lbl_801AC908 + 0x97C) = 0xA;
    *(s32 *)(lbl_801AC908 + 0x980) = 0x2D;
    *(s32 *)(lbl_801AC908 + 0x984) = 0x2D;
    *(s32 *)(lbl_801AC908 + 0x988) = 0;
    *(s32 *)(lbl_801AC908 + 0x98C) = 0x1E;
    *(s32 *)(lbl_801AC908 + 0x990) = 0x1E;
    *(s32 *)(lbl_801AC908 + 0x994) = 0;
    fn_80137F00(lbl_801AC908 + 0x568, 0x2D, 0xA, 0xFA);
    fn_80139154(lbl_801AC908 + 0x938);
    fn_8012521C(0, fn_80137E4C, lbl_801AC908 + 0x568, 0xFF, 0, fn_80138D94, lbl_801AC908 + 0x938, 0xFF, 0);
}

void fn_8008E5B0(void) {
    extern s32 lbl_801FF634;
    extern s32 lbl_801FF638;
    lbl_801FF634 = 0;
    lbl_801FF638 = 0;
}

extern f32 lbl_80200E88;
extern f32 lbl_80200E8C;
extern f32 lbl_80200E90;
extern f32 lbl_80200E94;
extern f32 lbl_80200E98;
extern f32 lbl_80200E9C;
extern f32 lbl_80200EA0;
extern f32 lbl_80200EA4;
extern f32 lbl_80200EA8;
extern void fn_80137EA8(void *);
void fn_8008E5C0(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF638;
    char *p = lbl_801AC908;
    f32 t;
    switch (arg0) {
    case 0:
    default:
        lbl_801FF634 = 0;
        lbl_801FF638 = 0;
        return;
    case 1:
        *(f32 *)(p + 0x738) = lbl_80200E88;
        *(f32 *)(p + 0x740) = lbl_80200E8C;
        *(f32 *)(p + 0x73C) = lbl_80200E90;
        *(f32 *)(p + 0x730) = lbl_80200E94;
        *(f32 *)(p + 0x744) = lbl_80200E98;
        *(f32 *)(p + 0x734) = lbl_80200E9C;
        break;
    case 2:
        t = lbl_80200E84;
        *(f32 *)(p + 0x738) = t;
        *(f32 *)(p + 0x740) = lbl_80200E8C;
        *(f32 *)(p + 0x73C) = t;
        t = lbl_80200E9C;
        *(f32 *)(p + 0x730) = t;
        *(f32 *)(p + 0x744) = lbl_80200EA0;
        *(f32 *)(p + 0x734) = t;
        break;
    case 3:
        t = lbl_80200E9C;
        *(f32 *)(p + 0x738) = t;
        *(f32 *)(p + 0x740) = lbl_80200EA4;
        *(f32 *)(p + 0x73C) = t;
        *(f32 *)(p + 0x730) = t;
        *(f32 *)(p + 0x744) = lbl_80200E80;
        *(f32 *)(p + 0x734) = lbl_80200EA8;
        break;
    case 4:
        t = lbl_80200E9C;
        *(f32 *)(p + 0x738) = t;
        *(f32 *)(p + 0x740) = lbl_80200E8C;
        *(f32 *)(p + 0x73C) = lbl_80200E84;
        *(f32 *)(p + 0x730) = lbl_80200E94;
        *(f32 *)(p + 0x744) = lbl_80200E98;
        *(f32 *)(p + 0x734) = t;
        break;
    }
    *(s32 *)(p + 0x974) = 0xAA;
    *(s32 *)(p + 0x978) = 0xB9;
    *(s32 *)(p + 0x97C) = 0xBE;
    *(s32 *)(p + 0x980) = 0x41;
    *(s32 *)(p + 0x984) = 0x3C;
    *(s32 *)(p + 0x988) = 0x3C;
    *(s32 *)(p + 0x98C) = 0x46;
    *(s32 *)(p + 0x990) = 0x46;
    *(s32 *)(p + 0x994) = 0x28;
    fn_80137EA8(p + 0x568);
    lbl_801FF634 = arg1;
    lbl_801FF638 = arg2;
}

int fn_8008E740(int v) {
    u8 t;
    if (v < 0) {
        v = lbl_801AA12C[6];
    }
    t = (((v * 0x64) / 100) * 0x78) / 100;
    fn_80091570(t, t);
}

extern void fn_80091570(u8, u8);
extern void fn_80161BF8(u8, s32);
int fn_8008E7AC(int v) {
    if (v < 0) {
        v = lbl_801AA12C[5];
    }
    fn_80161BF8((((v * 0x64) / 100) * 0x7A) / 100, 0);
}

void fn_8008E818(s32 arg0) {
    M2C_UNK fn_800FC214(M2C_UNK);
    M2C_UNK fn_8012519C(M2C_UNK);
    switch (arg0) {                                 /* irregular */
    case 0:
        fn_8012519C(0);
        fn_800FC214(0);
        return;
    case 1:
        fn_8012519C(1);
        fn_800FC214(1);
        return;
    }
}

s32 fn_8008E870(void) {
    s32 *p = (s32 *)lbl_801AC908;
    p[0x430 / 4] = -1;
    p[0x434 / 4] = -1;
    p[0x438 / 4] = -1;
    p[0x43C / 4] = -1;
    p[0x440 / 4] = -1;
    p[0x444 / 4] = -1;
    p[0x418 / 4] = 0;
    p[0x41C / 4] = 0;
    p[0x420 / 4] = 0;
    p[0x424 / 4] = 0;
    p[0x428 / 4] = 0;
    p[0x42C / 4] = 0;
    return 0;
}

s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_8008DFB4(void *, u16);
    s32 fn_8008E8B8(void *, s32, s32, s32);
    extern s32 lbl_801FF630;
    extern s32 lbl_801FF648;
    char sp14[0x100];
    s32 temp_r3;

    temp_r3 = fn_8008E8B8(&sp14, arg0, arg1, arg2);
    if (temp_r3 < 0) {
        return arg1;
    }
    if (temp_r3 == 0) {
        return -1;
    }
    if (fn_8008DFB4(&sp14, (u16) lbl_801FF648) == 0) {
        return 0;
    }
    lbl_801FF630 += 1;
    return arg1;
}

extern s32 fn_8012EF3C(s32);
extern void fn_80161740(void *);
extern s32 lbl_801FF630;
extern void **lbl_801FF63C;
extern s32 lbl_801FF640;
extern void fn_80091314(s32);
extern void fn_80091378(s32);
extern s32 fn_80091380(s32);
extern s32 fn_80091560(void);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5FDC(s32 a);
void fn_800A6050(s32 arg0);
void fn_800A60AC(f32 farg0);
void fn_800A60C0(f32 farg0);
s32 fn_8008ED30(void) {
    extern s32 fn_8012EF3C(s32);
    extern void fn_80161740(void *);
    extern s32 lbl_801FF630;
    extern void **lbl_801FF63C;
    extern s32 lbl_801FF640;
    void **p;
    s32 r;
    s32 pad[4];
    if (lbl_801FF630 <= 1) {
        return 1;
    }
    r = fn_8012EF3C(lbl_801FF640--);
    p = lbl_801FF63C;
    fn_80161740(p[1]);
    fn_80161740(p[2]);
    fn_80161740(p[3]);
    lbl_801FF63C = (void **)p[0];
    fn_80161740(p);
    lbl_801FF630 = lbl_801FF630 - 1;
    return r;
}

extern void fn_80091314(s32);
extern s32 fn_80091380(s32);
int fn_8008F00C(void) {
    u32 fn_80091560();
    void fn_80091314(s32);
    if (fn_80091560() == 0U) {
        return 1;
    }
    if (fn_80091560() == 3U) {
        return 0;
    }
    fn_80091314(0);
    return 0;
}

s32 fn_8008F05C(void) {
    M2C_UNK fn_80091380(M2C_UNK);
    fn_80091380(0);
    return 1;
}

s32 fn_8008F084(void) {
    fn_80091380(1);
    return 1;
}

s32 fn_8008F0AC(void) {
    return 1;
}

s32 fn_8008F318(u32 op, s32 arg, s32 a, s32 b) {
    extern s32 lbl_801FF614;
    extern u32 lbl_801ACD20[];
    extern void fn_8008F0B4(s32, s32);
    extern void fn_80161AA0(s32);
    s32 hi;
    switch (op) {
    case 0:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 0);
        break;
    case 4:
        if (arg < 0) {
            fn_80161B58();
        } else {
            fn_80161AA0((u16)((arg & 0xFF) + lbl_801ACD20[arg >> 8]));
        }
        break;
    case 1:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 1);
        break;
    case 2:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 2);
        break;
    case 3:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 3);
        break;
    case 10:
        break;
    }
    return 1;
}

extern s32 fn_80091560(void);
extern s32 fn_80091568(void);
extern s32 fn_80107970(void);
s32 fn_8008F4F0(u32 arg0) {
    s32 v;
    switch (arg0) {
    case 1: v = 6; break;
    case 2: v = 2; break;
    case 3: v = 7; break;
    case 4: v = 3; break;
    case 5: v = 4; break;
    case 6: v = 5; break;
    case 7: v = 1; break;
    case 8: v = 8; break;
    case 9: v = 9; break;
    case 10: v = 0x15; break;
    case 0:
    default: v = 9; break;
    }
    fn_8008F5E8(0x203, v, 0, 0);
    fn_8008F5E8(0x200, v, 0, 0);
    return 1;
}

s32 fn_8008F5B4(s32 arg0) {
    extern volatile s32 lbl_801FF614;
    lbl_801FF614 = arg0;
    return lbl_801FF614;
}

s32 fn_8008F5C0(s32 arg0) {
    extern s32 lbl_801FF614;
    lbl_801FF614 |= arg0;
    return lbl_801FF614;
}

s32 fn_8008F5D4(s32 arg0) {
    extern s32 lbl_801FF614;
    lbl_801FF614 &= ~arg0;
    return lbl_801FF614;
}

s32 fn_8008F5E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 key;
    s32 i;
    s16 *p;
    if ((arg0 & 0xFF) == 0 && arg1 < 0) {
        return 0;
    }
    if (arg0 == 0) {
        fn_8008F7F0();
    } else if (arg0 & 0x1000) {
        key = arg0 & 0xFFF;
        p = (s16 *)lbl_801AC908;
        for (i = 0; i < 64; i++, p += 8) {
            if ((p[0] & 0xFFF) == key && p[1] == arg1) {
                p[0] = 0;
                lbl_801FF610--;
            }
        }
    } else if (lbl_801FF610 < 0x40) {
        p = (s16 *)lbl_801AC908;
        for (i = 0; i < 64; i++, p += 8) {
            if (p[0] == 0) break;
        }
        p[0] = arg0;
        p[1] = arg1;
        p[3] = arg3;
        p[4] = arg2;
        lbl_801FF610++;
    }
    return 1;
}

extern s32 lbl_801FF610;
extern s32 lbl_801FF614;
void fn_8008F7F0(void) {
    s16 *p = (s16 *)lbl_801AC908;
    lbl_801FF610 = 0;
    p[0x000] = 0; p[0x008] = 0; p[0x010] = 0; p[0x018] = 0;
    p[0x020] = 0; p[0x028] = 0; p[0x030] = 0; p[0x038] = 0;
    p[0x040] = 0; p[0x048] = 0; p[0x050] = 0; p[0x058] = 0;
    p[0x060] = 0; p[0x068] = 0; p[0x070] = 0; p[0x078] = 0;
    p[0x080] = 0; p[0x088] = 0; p[0x090] = 0; p[0x098] = 0;
    p[0x0A0] = 0; p[0x0A8] = 0; p[0x0B0] = 0; p[0x0B8] = 0;
    p[0x0C0] = 0; p[0x0C8] = 0; p[0x0D0] = 0; p[0x0D8] = 0;
    p[0x0E0] = 0; p[0x0E8] = 0; p[0x0F0] = 0; p[0x0F8] = 0;
    p[0x100] = 0; p[0x108] = 0; p[0x110] = 0; p[0x118] = 0;
    p[0x120] = 0; p[0x128] = 0; p[0x130] = 0; p[0x138] = 0;
    p[0x140] = 0; p[0x148] = 0; p[0x150] = 0; p[0x158] = 0;
    p[0x160] = 0; p[0x168] = 0; p[0x170] = 0; p[0x178] = 0;
    p[0x180] = 0; p[0x188] = 0; p[0x190] = 0; p[0x198] = 0;
    p[0x1A0] = 0; p[0x1A8] = 0; p[0x1B0] = 0; p[0x1B8] = 0;
    p[0x1C0] = 0; p[0x1C8] = 0; p[0x1D0] = 0; p[0x1D8] = 0;
    p[0x1E0] = 0; p[0x1E8] = 0; p[0x1F0] = 0; p[0x1F8] = 0;
}

extern s32 fn_8008EDC0();
void fn_8008F900(void) {
    s32 i = 0;
    s32 done = 0;
    s16* e = (s16*)lbl_801AC908;
    s32 r;
    s16 arg;
    do {
        if (e[0] != 0) {
            if (e[3] != 0) {
                e[3]--;
            } else {
                switch (e[0] & 0xF00) {
                case 0x200:
                    if (done == 0) {
                        arg = e[1];
                        done++;
                        switch (e[0] & 0xFF) {
                        case 0:
                            if (lbl_801FF614 & 0x20) r = 1;
                            else if (!(lbl_801FF614 & 0x10)) r = 1;
                            else r = fn_8008EDC0();
                            break;
                        case 1: fn_80091380(0); r = 1; break;
                        case 2: fn_80091380(1); r = 1; break;
                        case 3:
                            if (fn_80091560() == 0) r = 1;
                            else if (fn_80091560() == 3) r = 0;
                            else { fn_80091314(0); r = 0; }
                            break;
                        case 4: r = 1; break;
                        default: r = 1; break;
                        }
                        if (r != 0) { e[0] = 0; lbl_801FF610--; }
                    }
                    break;
                case 0x300:
                    if (done == 0) {
                        done++;
                        r = fn_8008F318(e[0] & 0xFF, e[1], 0, 0);
                        if (r != 0) { e[0] = 0; lbl_801FF610--; }
                    }
                    break;
                }
            }
        }
        i++;
        e += 8;
    } while (i < 0x40);
}

void fn_8008FAB4(void) {
    if (fn_80091560() != 0U) {
        fn_80091568();
        fn_8000E92C(fn_80107970());
    }
}

s32 fn_8008FAE8(void) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000D294(s32);
    extern void fn_8008FBD0(void *, s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_80163388(void);
    struct { s32 w[7]; s32 a; s32 tail[10]; } s;
    s32 pad;

    pad = 0;
    s.a = 0;
    fn_800A3C58(0x100, 0);
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        fn_8000D294(0);
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_8008FBD0(&s, 0);
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *(s32 *)(lbl_801A8D78 + 0x3C) = *(s32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    fn_800A3EA8();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

extern void fn_8008FD74(void);
extern s32 lbl_801FEEE0;
#pragma dont_inline on
s32 fn_8008FBD0(u8 *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8008F00C();
        fn_8000A300(arg0, (s32)fn_8008FD74, 0xE);
        *(s16 *)(arg0 + 0x24) = 0;
        *(s16 *)(arg0 + 0x26) = 0;
        *(s16 *)(arg0 + 0x28) = 0;
        *(s16 *)(arg0 + 0x2A) = 0;
        *(s16 *)(arg0 + 0x2C) = 0;
        *(s16 *)(arg0 + 0x2E) = 0x40;
        *(s16 *)(arg0 + 0x30) = 0x40;
        *(s16 *)(arg0 + 0x32) = 0x40;
        *(s16 *)(arg0 + 0x34) = 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s16 *)(arg0 + 0x38) = 0;
        *(s16 *)(arg0 + 0x3A) = lbl_801AA12C[4];
        *(s16 *)(arg0 + 0x3C) = lbl_801AA12C[6];
        *(s16 *)(arg0 + 0x3E) = lbl_801AA12C[5];
        *(s16 *)(arg0 + 0x44) = 0;
        *(s16 *)(arg0 + 0x46) = 0;
        *(s16 *)(arg0 + 0x42) = lbl_801FEEE0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((ObjA3 *)arg0);
        break;
    case 0xF0:
        fn_8008E5B0();
        while (*(s16 *)(arg0 + 0x46)) {
            (*(s16 *)(arg0 + 0x46))--;
            fn_8008ED30();
        }
        lbl_801AA12C[4] = *(s16 *)(arg0 + 0x3A);
        lbl_801AA12C[6] = *(s16 *)(arg0 + 0x3C);
        lbl_801AA12C[5] = *(s16 *)(arg0 + 0x3E);
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x20);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}
#pragma dont_inline reset
extern void fn_801076AC(void *, int);
extern void fn_80107824(void *, void *);
extern void fn_8010A040(void);
extern void fn_8010A058(s32);
extern void fn_8010A064(int);
extern void fn_8010A324(u8);
extern void fn_8010A350(u8);
extern void fn_80090E5C(s32);
void fn_80090D44(u8 arg0) {
    extern s32 lbl_801FF664;
    extern s32 lbl_801FF674;
    s32 zero = 0;
    if (arg0 == 0) {
        lbl_801FF674 = 1;
        lbl_801FF664 = zero;
    }
}

s32 fn_80090D60(void) {
    extern char lbl_801AD2F0[];
    extern s32 lbl_801FF650;
    extern s32 lbl_801FF65C;
    extern u8 lbl_801FF66C;
    extern u8 lbl_801FF66D;
    extern s32 lbl_801FF668;
    Unk90D60 *p;
    s32 r;
    fn_8010A324(lbl_801FF66C);
    fn_8010A350(lbl_801FF66D);
    fn_8010A040();
    fn_8010A058(lbl_801FF668);
    fn_8010A064(1);
    fn_801076AC(lbl_801AD2F0, 0);
    p = (Unk90D60 *)lbl_801FF650;
    lbl_801FF65C = 1;
    r = (s32)p;
    if (p != 0 && p->cb != 0) {
        r = p->flags & 1;
        if (r != 0) {
            r = ((s32 (*)(void))p->cb)();
        }
    }
    return r;
}

s32 fn_80090DE4(void) {
    extern char lbl_801AD320[];
    extern s32 lbl_801FF650;
    extern s32 lbl_801FF65C;
    Unk90D60 *p;
    s32 r;
    fn_8010A324(0);
    fn_8010A350(0);
    fn_8010A064(0);
    fn_801076AC(lbl_801AD320, 0);
    p = (Unk90D60 *)lbl_801FF650;
    lbl_801FF65C = 2;
    r = (s32)p;
    if (p != 0 && p->cb != 0) {
        r = p->flags & 0x20;
        if (r != 0) {
            r = ((s32 (*)(void))p->cb)();
        }
    }
    return r;
}

#pragma scheduling off
void fn_80090E5C(s32 arg0) {
    extern Unk90E5C *lbl_801FF650;
    extern Unk90E5C *lbl_801FF654;
    extern s32 lbl_801FF65C;
    extern s32 lbl_801FF660;
    extern s32 lbl_801FF664;
    extern u32 lbl_801FF674;
    extern char lbl_801AD350[];
    extern s32 fn_80090D60(void);
    extern void fn_801056F0(void *, s32, s32, void *);
    extern s32 fn_80107768(void *, void *);
    Unk90E5C *p;
    lbl_801FF664 = arg0;
    if (lbl_801FF674 != 0) {
        p = lbl_801FF650;
        lbl_801FF674 = 0;
        if (p != 0 && p->cb != 0 && (p->flags & 0x10)) {
            p->cb();
        }
        lbl_801FF65C = 3;
        switch (lbl_801FF660) {
        case 0:
            p = lbl_801FF650;
            if (p != 0) {
                if (p->next != 0) {
                    lbl_801FF650 = p->next;
                    fn_8010A324(0);
                    fn_8010A350(0);
                    fn_8010A064(0);
                    fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
                } else {
                    lbl_801FF650 = lbl_801FF654;
                    fn_8010A324(0);
                    fn_8010A350(0);
                    fn_8010A064(0);
                    lbl_801FF65C = 0;
                }
            }
            break;
        case 1:
            p = lbl_801FF650;
            if (p != 0) {
                if (p->next != 0) {
                    lbl_801FF650 = p->next;
                    fn_8010A324(0);
                    fn_8010A350(0);
                    fn_8010A064(0);
                    fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
                } else {
                    lbl_801FF650 = lbl_801FF654;
                    fn_8010A324(0);
                    fn_8010A350(0);
                    fn_8010A064(0);
                    fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
                }
            }
            break;
        case 2:
            if (lbl_801FF650 != 0) {
                fn_8010A324(0);
                fn_8010A350(0);
                fn_8010A064(0);
                fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
            }
            break;
        }
    } else {
        fn_80107768(lbl_801AD350, fn_80090D44);
    }
}
#pragma scheduling reset
void fn_80091058(s32 arg0) {
    extern char lbl_801AD380[];
    extern u32 lbl_801FF650;
    extern s32 lbl_801FF668;
    fn_8010A058(arg0 + lbl_801FF668);
    if (lbl_801FF650 != 0) {
        fn_80107824(lbl_801AD380, fn_80090E5C);
    }
}

void fn_800910A0(int a, int b) {
    extern void fn_80104FBC(void *);
    extern void fn_8010A064(int);
    extern s32 lbl_801FF650;
    extern u8 *lbl_801FF654;
    extern s32 lbl_801FF658;
    extern u32 lbl_801FF65C;
    extern s32 lbl_801FF670;
    extern void (*lbl_801FF678)(void);
    u8 *p;

    fn_8010A064(0);
    p = lbl_801FF654;
    while (p != NULL) {
        fn_80104FBC(p + 0x14);
        p = *(u8 **)(p + 4);
    }
    lbl_801FF654 = NULL;
    lbl_801FF658 = 0;
    lbl_801FF650 = 0;
    lbl_801FF65C = 0;
    if (lbl_801FF678 != NULL) {
        lbl_801FF678();
        lbl_801FF678 = NULL;
    }
    lbl_801FF65C = 0;
    lbl_801FF670 = 0;
}

extern void OSReport(const char *, ...);
s32 fn_80091120(void) {
    extern char lbl_80188DC8[];
    extern Unk90D60 *lbl_801FF650;
    extern s32 lbl_801FF65C;
    Unk90D60 *p;
    s32 r;
    OSReport(lbl_80188DC8);
    p = lbl_801FF650;
    r = (s32)p;
    if (p != 0 && p->cb != 0) {
        r = p->flags & 2;
        if (r != 0) {
            r = ((s32 (*)(void))p->cb)();
        }
    }
    lbl_801FF65C = 0;
    return r;
}

void fn_80091180(void) {
    extern s32 lbl_801FF650, lbl_801FF654, lbl_801FF658, lbl_801FF65C, lbl_801FF660, lbl_801FF664, lbl_801FF668;
    extern u8 lbl_801FF66C, lbl_801FF66D;
    lbl_801FF65C = 0;
    lbl_801FF660 = 0;
    lbl_801FF664 = 0;
    lbl_801FF668 = 0xBB80;
    lbl_801FF66C = 0xFF;
    lbl_801FF650 = 0;
    lbl_801FF654 = 0;
    lbl_801FF658 = 0;
    lbl_801FF66D = 0xFF;
    fn_8010A324(0);
    fn_8010A350(0);
    fn_80109FFC(fn_80091058);
    fn_8010A040();
    fn_8010A064(0);
}

s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void)) {
    extern s32 fn_80104EF4(s32, void *);
    extern s32 fn_80090D60(void);
    extern void fn_801056F0(void *, s32, s32, void *);
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    extern Unk911F8 *lbl_801FF650;
    extern Unk911F8 *lbl_801FF654;
    extern Unk911F8 *lbl_801FF658;
    extern u32 lbl_801FF65C;
    u32 start = 0;
    s32 level;
    s32 r;
    if (fn_80104EF4(arg0, (u8 *)arg1 + 0x14) == 0) {
        return 1;
    }
    level = OSDisableInterrupts();
    arg1->a = arg0;
    arg1->flags = arg2;
    arg1->cb = arg3;
    if (lbl_801FF654 == NULL) {
        lbl_801FF654 = arg1;
        lbl_801FF658 = arg1;
        arg1->prev = NULL;
        arg1->next = NULL;
        if (lbl_801FF65C == 1) {
            start = 1;
        }
    } else {
        lbl_801FF658->next = arg1;
        arg1->prev = lbl_801FF658;
        lbl_801FF658 = arg1;
        arg1->next = NULL;
    }
    if (lbl_801FF650 == NULL) {
        lbl_801FF650 = arg1;
    }
    OSRestoreInterrupts(level);
    if (arg1 != NULL && arg1->cb != NULL) {
        r = arg1->flags & 8;
        if (r != 0) {
            r = arg1->cb();
        }
    }
    if (start != 0) {
        lbl_801FF65C = 3;
        fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
    }
    return 0;
}

extern void fn_800910A0(int, int);
extern void fn_801075F0(void *, void (*)(int, int));
void fn_80091314(s32 arg0) {
    extern char lbl_801AD3B0[];
    extern u32 lbl_801FF65C;
    extern s32 lbl_801FF678;
    if (lbl_801FF65C != 3) {
        u32 prev = *(volatile u32 *)&lbl_801FF65C;
        lbl_801FF678 = arg0;
        lbl_801FF65C = 3;
        if (prev == 1) {
            fn_801075F0(lbl_801AD3B0, fn_800910A0);
        } else {
            fn_800910A0(0, 0);
        }
    }
}

void fn_80091378(s32 arg0) {
    extern s32 lbl_801FF660;
    lbl_801FF660 = arg0;
}

s32 fn_80091380(s32 arg0) {
    extern char lbl_801AD3E0[];
    extern Unk90D60 *lbl_801FF650;
    extern volatile u32 lbl_801FF65C;
    extern s32 lbl_801FF668;
    extern u8 lbl_801FF66C;
    extern u8 lbl_801FF66D;
    extern s32 lbl_801FF674;
    extern s32 fn_80090D60(void);
    extern s32 fn_80090DE4(void);
    extern s32 fn_80091120(void);
    extern s32 fn_801056F0(void *, s32, s32, void *);
    extern s32 fn_801075F0(void *, void *);
    Unk90D60 *p;
    s32 r = arg0;
    if (lbl_801FF65C != arg0) {
        if (lbl_801FF65C == 3) {
            return r;
        }
        switch (arg0) {
        case 0:
            if (lbl_801FF650 != 0) {
                lbl_801FF65C = 3;
                fn_8010A324(0);
                fn_8010A350(0);
                fn_8010A064(0);
                return fn_801075F0(lbl_801AD3E0, fn_80091120);
            }
            break;
        case 1:
            if (lbl_801FF65C == 2) {
                fn_8010A324(lbl_801FF66C);
                fn_8010A350(lbl_801FF66D);
                fn_8010A040();
                fn_8010A058(lbl_801FF668);
                fn_8010A064(1);
                p = lbl_801FF650;
                lbl_801FF65C = 1;
                r = (s32)p;
                if (p != 0 && p != 0 && p->cb != 0) {
                    r = p->flags & 1;
                    if (r != 0) {
                        r = ((s32 (*)(void))p->cb)();
                    }
                }
            } else if (lbl_801FF650 != 0) {
                lbl_801FF65C = 3;
                r = fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
            } else {
                lbl_801FF65C = 1;
            }
            lbl_801FF674 = 0;
            break;
        case 4:
            if (lbl_801FF65C == 0) {
                p = lbl_801FF650;
                if (p != 0) {
                    lbl_801FF65C = 3;
                    r = fn_801056F0((u8 *)p + 0x14, 0, 0, fn_80090DE4);
                }
                lbl_801FF674 = 0;
            }
            break;
        case 2:
            fn_8010A064(0);
            if (lbl_801FF65C == 1) {
                lbl_801FF65C = 2;
            }
            p = lbl_801FF650;
            r = (s32)p;
            if (p != 0 && p->cb != 0) {
                r = p->flags & 4;
                if (r != 0) {
                    r = ((s32 (*)(void))p->cb)();
                }
            }
            break;
        }
    }
    return r;
}

s32 fn_80091380_tmp(s32 arg0) {
    extern char lbl_801AD3E0[];
    extern Unk90D60 *lbl_801FF650;
    extern u32 lbl_801FF65C;
    extern s32 lbl_801FF668;
    extern u8 lbl_801FF66C;
    extern u8 lbl_801FF66D;
    extern s32 lbl_801FF674;
    extern s32 fn_80090D60(void);
    extern s32 fn_80090DE4(void);
    extern s32 fn_80091120(void);
    extern void fn_801056F0(void *, s32, s32, void *);
    extern void fn_801075F0(void *, void *);
    Unk90D60 *p;
    if (lbl_801FF65C == arg0) {
        return;
    }
    if (lbl_801FF65C == 3) {
        return;
    }
    switch (arg0) {
    case 0:
        if (lbl_801FF650 != 0) {
            lbl_801FF65C = 3;
            fn_8010A324(0);
            fn_8010A350(0);
            fn_8010A064(0);
            fn_801075F0(lbl_801AD3E0, fn_80091120);
        }
        break;
    case 1:
        if (lbl_801FF65C == 2) {
            fn_8010A324(lbl_801FF66C);
            fn_8010A350(lbl_801FF66D);
            fn_8010A040();
            fn_8010A058(lbl_801FF668);
            fn_8010A064(1);
            p = lbl_801FF650;
            lbl_801FF65C = 1;
            if (p != 0 && p->cb != 0) {
                if (p->flags & 1) {
                    ((s32 (*)(void))p->cb)();
                }
            }
        } else if (lbl_801FF650 != 0) {
            lbl_801FF65C = 3;
            fn_801056F0((u8 *)lbl_801FF650 + 0x14, 0, 0, fn_80090D60);
        } else {
            lbl_801FF65C = 1;
        }
        lbl_801FF674 = 0;
        break;
    case 2:
        fn_8010A064(0);
        if (lbl_801FF65C == 1) {
            lbl_801FF65C = 2;
        }
        p = lbl_801FF650;
        if (p != 0 && p->cb != 0) {
            if (p->flags & 4) {
                ((s32 (*)(void))p->cb)();
            }
        }
        break;
    case 4:
        if (lbl_801FF65C == 0) {
            p = lbl_801FF650;
            if (p != 0) {
                lbl_801FF65C = 3;
                fn_801056F0((u8 *)p + 0x14, 0, 0, fn_80090DE4);
            }
            lbl_801FF674 = 0;
        }
        break;
    }
}

s32 fn_80091560(void) {
    extern s32 lbl_801FF65C;
    return lbl_801FF65C;
}

s32 fn_80091568(void) {
    extern s32 lbl_801FF650;
    return lbl_801FF650;
}

void fn_80091570(u8 arg0, u8 arg1) {
    extern void fn_8010A324(void);
    extern void fn_8010A350(u8);
    extern u32 lbl_801FF65C;
    extern u8 lbl_801FF66C[2];
    lbl_801FF66C[0] = arg0;
    lbl_801FF66C[1] = arg1;
    if (lbl_801FF65C == 1) {
        fn_8010A324();
        fn_8010A350(arg1);
    }
}

void fn_80091948(void *arg0) {
    extern void fn_80102FE4(void *, void *, void *);
    extern void fn_8011DC60(void *, s32);
    extern void fn_8014D598(void *);
    extern f32 lbl_80200EB8, lbl_80200EC8;
    u8 sp14[0x30];
    s32 sp8[1];
    EObj *p = arg0;
    f32 x, y, z;

    sp8[0] = 0;
    fn_8014DE0C(0, 2);
    fn_8013CCF0(6, 5);
    fn_8014428C(fn_80145108(), (void *)sp14);
    fn_8011DC60(sp14, 0);
    fn_80119668(0xA8, 0, 2);
    z = *(f32 *)((char *)p + 0x70);
    y = *(f32 *)((char *)p + 0x60);
    x = *(f32 *)((char *)p + 0x50);
    PV_80091CEC(x, y, z, 0x40, 0x40, 0x40, 0xFF)
    PV_80091CEC(x, lbl_80200EB8, z, 0x40, 0x40, 0x40, 0xFF)
    fn_8014428C(fn_80145108(), (void *)sp14);
    if (p != NULL) {
        if (eobj_check4(p)) {
            fn_8014D598(p);
        }
    }
    fn_80102FE4(sp14, (char *)p + 0x44, sp14);
    fn_8011DC60(sp14, 0);
    fn_80119668(0xA8, 0, 6);
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EB8, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(lbl_80200EC8, lbl_80200EB8, lbl_80200EB8, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EB8, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EC8, lbl_80200EB8, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EB8, 0, 0, 0xFF, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EC8, 0, 0, 0xFF, 0xFF)
}

void fn_80091B40(f32 *p, s32 r, s32 g, s32 b, s32 a) {
    extern f32 lbl_80200EB8;
    extern f32 lbl_80200ECC;
    u8 sp30[0x30];
    f32 x, y, z;
    fn_8014DE0C(0, 2);
    fn_8014428C(fn_80145108(), (void *)sp30);
    fn_8011DC60(sp30, 0);
    fn_8013CCF0(6, 5);
    fn_80119668(0xA8, 0, 6);
    x = p[0]; y = p[1]; z = p[2];
    PV_80091CEC(x + lbl_80200ECC, y, z, r, g, b, a)
    PV_80091CEC(x - lbl_80200ECC, y, z, r, g, b, a)
    PV_80091CEC(x, y + lbl_80200ECC, z, r, g, b, a)
    PV_80091CEC(x, y - lbl_80200ECC, z, r, g, b, a)
    PV_80091CEC(x, y, z + lbl_80200ECC, r, g, b, a)
    PV_80091CEC(x, y, z - lbl_80200ECC, r, g, b, a)
    fn_80119668(0xA8, 0, 2);
    PV_80091CEC(p[0], p[1], p[2], 0x40, 0x40, 0x40, 0xFF)
    PV_80091CEC(p[0], lbl_80200EB8, p[2], 0x40, 0x40, 0x40, 0xFF)
}

extern f32 lbl_80200EB8;
extern f32 lbl_80200EC8;
void fn_80091CEC(void) {
    u8 sp8[0x30];
    fn_8014DE0C(0, 2);
    fn_8014428C(fn_80145108(), (void *)sp8);
    fn_8011DC60(sp8, 0);
    fn_8013CCF0(6, 5);
    fn_80119668(0xA8, 0, 6);
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EB8, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(lbl_80200EC8, lbl_80200EB8, lbl_80200EB8, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EB8, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EC8, lbl_80200EB8, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EB8, 0, 0, 0xFF, 0xFF)
    PV_80091CEC(lbl_80200EB8, lbl_80200EB8, lbl_80200EC8, 0, 0, 0xFF, 0xFF)
}

extern f32 lbl_80200ED0;
extern f64 lbl_80200ED8;
void fn_8013CE34(s32, s32, s32);
void fn_80091E04(void) {
    u8 sp8[0x38];
    s32 i;
    f32 nlim;
    f32 lim;
    fn_8014DE0C(0, 2);
    fn_8013CE34(1, 3, 1);
    fn_8014428C(fn_80145108(), (void *)sp8);
    fn_8011DC60(sp8, 0);
    fn_8013CCF0(6, 5);
    fn_80119668(0xA8, 0, 0xA4);
    lim = lbl_80200ED0;
    nlim = -lim;
    for (i = -20; i < 21; i++) {
        f32 x = lbl_80200ED8 * (f64)i;
        PV_80091CEC(x, lbl_80200EB8, nlim, 0x40, 0x40, 0x40, 0x40)
        PV_80091CEC(x, lbl_80200EB8, lim, 0x40, 0x40, 0x40, 0x40)
        PV_80091CEC(nlim, lbl_80200EB8, x, 0x40, 0x40, 0x40, 0x40)
        PV_80091CEC(lim, lbl_80200EB8, x, 0x40, 0x40, 0x40, 0x40)
    }
}

extern f32 lbl_80200EB8;
extern f64 lbl_80200EE8;
extern f64 lbl_80200EF0;
extern f64 lbl_80200EF8;
extern f64 lbl_80200F00;
static inline f32 fsqrt_80091F30(f32 d) {
    if (d > lbl_80200EB8) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
        r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
        r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

void fn_80091F30(s32 arg0, void *arg1) {
    extern f32 lbl_80200EB8;
    extern f64 lbl_80200EE8;
    extern f64 lbl_80200EF0;
    extern f64 lbl_80200EF8;
    extern f64 lbl_80200F00;
    void fn_80103B58(s32, s32, void *);
    void fn_80103310(void *, void *, f32);
    void fn_801038DC(void *, void *, void *);
    void fn_80103B98(void *, void *);
    f32 a[3];
    f32 b[3];
    char q[16];
    char m[48];
    f32 d;
    f64 t;
    fn_80103B58(arg0 + 0x14, arg0 + 8, a);
    fn_80103B98(a, a);
    t = lbl_80200EE8;
    if (t - __fabs(a[1]) < lbl_80200EF0) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_80200EB8) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
            r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
            r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_80200EB8) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
            r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
            r = lbl_80200EF8 * r * -(((f64) d * (r * r)) - lbl_80200F00);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    fn_80103310(m, a, -*(f32 *)(arg0 + 0x28));
    fn_801038DC(m, b, q);
    fn_80103B98(q, arg1);
}

void fn_8009210C(s32 arg0, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f lbl_80179D70;
    extern f32 lbl_80200EB8, lbl_80200ECC, lbl_80200F08, lbl_80200F0C, lbl_80200F10, lbl_80200F14;
    f32 fn_800F01A4(void);
    void fn_80103310(void *, void *, f32);
    void fn_80103888(void *, void *, void *);
    void fn_80103B58(s32, void *, void *);
    void fn_80103B7C(void *, void *, f32);
    void fn_80103B98(void *, void *);
    f32 fn_80103BF4(void *);
    void fn_80103C30(void *, void *);
    void fn_80103C50(void *, void *, void *);
    f32 sp48[12];
    V3f sp3C;
    V3f sp30;
    V3f sp24 = lbl_80179D70;
    V3f sp18;
    f32 sp14;
    f32 b, a;
    if (lbl_80200EB8 != farg0 || lbl_80200EB8 != farg1) {
        fn_80103B58(arg0 + 0x14, (void *)(arg0 + 8), &sp3C);
        fn_80103B98(&sp3C, &sp3C);
        fn_80103C30(&sp3C, &sp24);
        a = lbl_80200F08 * fn_800F01A4();
        b = lbl_80200F0C * farg1;
        if (a + b > lbl_80200F10) b = lbl_80200F10 - a;
        if (a + b < lbl_80200ECC) b = lbl_80200ECC - a;
        fn_80103C50(&sp24, &sp3C, &sp30);
        fn_80103B98(&sp30, &sp30);
        fn_80103310(sp48, &sp30, lbl_80200F14 * b);
        fn_80103888(sp48, &sp3C, &sp3C);
        fn_80103B58(arg0 + 0x14, (void *)(arg0 + 8), &sp18);
        b = fn_80103BF4(&sp18);
        fn_80103310(sp48, &sp24, lbl_80200F14 * (lbl_80200F0C * farg0));
        fn_80103888(sp48, &sp3C, &sp3C);
        fn_80103B7C(&sp3C, &sp3C, b);
        fn_80103B58(arg0 + 0x14, &sp3C, (void *)(arg0 + 8));
    }
}

void fn_80092A5C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_80092A88(void) {
    s32 fn_80145110();
    void fn_801450D8(s32, s32);
    void fn_80145064(s32, s32);
    void fn_80144F78(s32, void *);
    void fn_80144F24(s32, void *);
    void fn_80145030(s32, f32, f32, f32, f32);
    void fn_80144F5C(s32, s32, s32, s32, s32);
    void fn_80143814(s32, f32 *);
    void fn_8014373C(s32, f32 *);
    void fn_80144888(s32, f32);
    void fn_80144EEC(s32, f32);
    void fn_80144F14(s32, f32);
    void fn_801450B4(s32, f32, f32, f32, f32);
    void fn_80145074(s32, f32, f32);
    void fn_80162AD4(s32, void *, s32);
    void fn_80161F10(s32, void *, s32);
    void fn_80163294(s32, s32, void *, void *);
    void fn_801437A8(s32, void *);
    void fn_801436D0(s32, void *);
    f32 fn_80144C08(s32);
    f32 fn_801446C4(s32);
    extern void *fn_80007870(void *, s32);
    extern u8 lbl_8020000B;
    extern f32 lbl_80200EB4;
    extern f32 lbl_80200EB8;
    extern f32 lbl_80200F18;
    extern f32 lbl_80200F34;
    extern f32 lbl_80200F40;
    extern f32 lbl_80200F44;
    extern f32 lbl_80200F48;
    extern f32 lbl_80200F4C;
    extern f32 lbl_80200F50;
    extern void fn_800132CC(void);
    extern void fn_80092444(void);
    extern void fn_80092A5C(void);
    f32 v[3];
    u8 sp18[16];
    u8 sp10[8];
    u8 sp8[8];
    s32 cam2;
    u8 *blk;
    f32 *p;
    s32 cam;
    s32 obj;

    obj = fn_801623A4(0, 0, 0x80);
    cam = fn_80145110();
    fn_801450D8(cam, 0);
    fn_80145064(cam, 1);
    fn_80144F78(cam, sp18);
    fn_80144F24(cam, sp10);
    fn_80145030(cam, lbl_80200EB8, lbl_80200F40, lbl_80200EB8, lbl_80200F44);
    fn_80144F5C(cam, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_80200EB8;
    p[1] = lbl_80200EB4;
    p[2] = lbl_80200F34;
    fn_80143814(cam, p);
    p[0] = lbl_80200EB8;
    p[1] = lbl_80200EB4;
    p[2] = lbl_80200EB8;
    fn_8014373C(cam, p);
    fn_80144888(cam, lbl_80200EB8);
    fn_80144EEC(cam, lbl_80200F18);
    fn_80144F14(cam, lbl_80200F48);
    fn_801450B4(cam, lbl_80200EB8, lbl_80200F44, lbl_80200EB8, lbl_80200F40);
    fn_80145074(cam, lbl_80200F4C, lbl_80200F50);
    cam2 = cam;
    fn_801631CC(obj, lbl_8020000B, cam2);
    fn_80162AD4(obj, fn_800132CC, 0xA);
    *(u32 *)(obj + 0x24) = 0x40100401;
    *(s32 *)(obj + 0x20) = 0;
    fn_80161F10(obj, fn_80092444, 0);
    blk = fn_80007870(lbl_801A8760, 0x2C);
    fn_80163294(obj, 0, fn_80092A5C, blk);
    *(s32 *)(blk + 0) = 0;
    *(s16 *)(blk + 4) = 0;
    fn_801437A8(cam2, blk + 8);
    fn_801436D0(cam2, blk + 0x14);
    *(f32 *)(blk + 0x24) = fn_80144C08(cam2);
    *(f32 *)(blk + 0x28) = fn_801446C4(cam2);
    *(f32 *)(blk + 0x20) = lbl_80200F18;
}

void fn_80092C8C(void) {
    if (fn_8016317C(0) != 0U) {
        fn_8016247C();
    }
}

extern char lbl_80188F68[];
void fn_80092CBC(void *arg0) {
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
            h = fn_801623A4(0x6000, 10, 0x80);
            fn_801631CC(h, lbl_8020000A, r);
            fn_801628D4(h, (void *)fn_800135B4, 0, 0x80);
        }
    } else {
        h2 = fn_801623A4(0x6000, 10, 0x80);
        s = fn_80142634(lbl_80188F68);
        fn_801631CC(h2, lbl_8020000A, s);
        fn_801628D4(h2, (void *)fn_800135B4, 0, 0x80);
    }
}

void fn_80092D94(void) {
    M2C_UNK fn_8001356C();
    fn_8001356C();
}

void fn_80092DB4(u8 *arg0) {
    if (*(u32 *)(arg0 + 0x34) != 0) {
        fn_800077F8(lbl_801A8760, *(u32 *)(arg0 + 0x34));
    }
    fn_800077F8(lbl_801A8760, (s32)arg0);
}

extern void fn_80015AD8(void *);
extern void fn_8001695C(void *);
extern f64 lbl_80200F58;
extern f32 lbl_80200F60;
void fn_80092E04(F92E04 *self) {
    F92E04A *a = self->a;
    F92E04B *b = self->b;
    f32 f, x;
    s32 k[2];
    if (lbl_801AA1F8[0] == 0) {
        f = b->f28;
        if (a == NULL) {
            fn_801615F4(&lbl_801FEAF8, 0x40F, &lbl_801FEB00);
        }
        a->f20 = a->f20 + f;
        if (!(a->f14 & 0x2000000)) {
            if (a != NULL) {
                if (!eobj_check4((EObj *)a)) {
                    fn_8014D808(a);
                }
            }
        }
        b->f1C = b->f1C + lbl_80200F58;
        if (a == NULL) {
            fn_801615F4(&lbl_801FEAF8, 0x3EC, &lbl_801FEB00);
        }
        x = b->f1C + a->f3C;
        f = x;
        if (x < lbl_80200EB8) {
            f = f - b->f1C;
            b->f1C = b->f1C * lbl_80200F60;
        }
        if (a == NULL) {
            fn_801615F4(&lbl_801FEAF8, 0x3B1, &lbl_801FEB00);
        }
        a->f3C = f;
        if (!(a->f14 & 0x2000000)) {
            if (a != NULL) {
                if (!eobj_check4((EObj *)a)) {
                    fn_8014D808(a);
                }
            }
        }
        if (b->f34 != NULL) {
            fn_80015AD8(&b->f34[0]);
            fn_80015AD8(&b->f34[1]);
            fn_80015AD8(&b->f34[2]);
            fn_80015AD8(&b->f34[3]);
        }
        fn_80011750((EOwner *)b->f30);
    }
    if (b->f34 != NULL) {
        if (((u32 *)b->f34)[0] & 0x10) fn_8001695C(&b->f34[0]);
        if (((u32 *)b->f34)[0x10] & 0x10) fn_8001695C(&b->f34[1]);
        if (((u32 *)b->f34)[0x20] & 0x10) fn_8001695C(&b->f34[2]);
        if (((u32 *)b->f34)[0x30] & 0x10) fn_8001695C(&b->f34[3]);
    }
}

void fn_80093494(void) {
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern void fn_80093034(void *, s32, s32);
    extern void fn_80092CBC(void *, s32, s32);
    extern s16 lbl_801AA188[];
    extern s32 lbl_801AD410[];
    extern u8 lbl_801FEB24;
    extern s32 lbl_801FF680;
    u8 sp8[0x100];

    lbl_801AD410[0] = 0;
    lbl_801AD410[1] = 0;
    lbl_801AD410[2] = 0;
    switch (lbl_801FF680) {
    case 0:
        fn_80036D40(sp8, lbl_801AA188[0x56 / 2], lbl_801AA188[0x58 / 2], lbl_801AA188[0x5C / 2], lbl_801AA188[0x5A / 2], &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        fn_80092CBC(sp8, -1, 0);
        break;
    case 1:
        fn_80036D40(sp8, lbl_801AA188[0x56 / 2], lbl_801AA188[0x58 / 2], lbl_801AA188[0x5C / 2], lbl_801AA188[0x5A / 2], &lbl_801FEB24);
        fn_80093034(sp8, -1, 1);
        fn_80092CBC(sp8, -1, 0);
        break;
    case 2:
        fn_80036D40(sp8, 1, lbl_801AA188[0x36 / 2], lbl_801AA188[0x3E / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        fn_80092CBC(sp8, -1, 0);
        fn_80036D40(sp8, 1, lbl_801AA188[0x38 / 2], lbl_801AA188[0x40 / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        fn_80036D40(sp8, 1, lbl_801AA188[0x3A / 2], lbl_801AA188[0x42 / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        fn_80036D40(sp8, 1, lbl_801AA188[0x3C / 2], lbl_801AA188[0x44 / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        break;
    case -1:
        break;
    }
}

void fn_80093650(f32 *arg0, s32 arg1, f32 *arg2) {
    extern f32 lbl_80200F14;
    if ((arg0 != NULL) && (*(u32 *)((u8 *)arg0 + 0xA8) != 0U)) {
        switch (arg1) {
        case 0:
            arg0[1] = arg2[0];
            arg0[2] = arg2[1];
            arg0[3] = arg2[2];
            arg0[4] = arg2[3];
            break;
        case 1:
            arg0[5] = arg2[0];
            arg0[6] = arg2[1];
            arg0[7] = arg2[2];
            arg0[8] = arg2[3];
            break;
        case 2: {
            f32 s = lbl_80200F14;
            arg0[13] = s * arg2[0];
            arg0[14] = s * arg2[1];
            arg0[15] = s * arg2[2];
            break;
        }
        }
        *(u32 *)arg0 |= 0x1C0;
        *(u32 *)arg0 |= 5;
    }
}

void fn_80094694(EObj *o) {
    if (o == NULL) {
        return;
    }
    if (eobj_check(o) != 0) {
        fn_8014D598(o);
        return;
    }
}

void fn_80094704(EObj *o) {
    extern s32 lbl_801FF684;
    typedef struct N3 { void *a; struct N3 *next; void *c; } N3;
    s32 ok;
    N3 *n;
    if (o->f14 & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        if (o->f18 != NULL) {
            for (n = o->f18; n != NULL; n = n->next) {
                void **c = *(void ***)((u8 *)n + 8);
                if (c != NULL && c[2] != NULL) {
                    u8 *q = c[2];
                    while (q != NULL) {
                        lbl_801FF684++;
                        q = *(u8 **)(q + 8);
                    }
                }
            }
        }
    }
}

void fn_80094780(EObj *o) {
    extern s32 lbl_801FF684;
    extern s32 lbl_801FF688;
    extern void *lbl_801FF68C;
    typedef struct N3 { void *a; struct N3 *next; void *c; } N3;
    s32 ok;
    N3 *n;
    if (o->f14 & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        if (o->f18 != NULL) {
            for (n = o->f18; n != NULL; n = n->next) {
                void **c = *(void ***)((u8 *)n + 8);
                if (c != NULL && c[2] != NULL) {
                    u8 *q = c[2];
                    while (q != NULL) {
                        if (lbl_801FF684 == lbl_801FF688) {
                            lbl_801FF68C = q;
                        }
                        lbl_801FF684++;
                        q = *(u8 **)(q + 8);
                    }
                }
            }
        }
    }
}

void fn_80094810(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_80094B6C(void) {
    extern void *fn_801623A4(s32, s32, s32);
    extern void fn_80161F10(void *, void *, s32);
    extern void fn_801628D4(void *, void *, s32, s32);
    extern void *fn_80007870(void *, s32);
    extern void fn_80163294(void *, s32, void *, void *);
    extern void fn_8000A300(void *, void *, s32);
    extern void fn_8009483C(void);
    extern void fn_80094D00(void);
    extern void fn_80094810(void);
    extern void fn_80093714(void);
    extern void fn_80094DF4(void);
    extern void fn_800953E4(void);
    extern void fn_80095954(void);
    extern s32 lbl_801FF680;
    void *h = fn_801623A4(0x9000, 0x14, 0x80);
    Obj94B6C *p;
    s32 z;
    s32 one;

    fn_80161F10(h, fn_8009483C, 0);
    fn_801628D4(h, fn_80094D00, 0x1E, 0x80);
    p = fn_80007870(lbl_801A8760, 0xFC);
    fn_80163294(h, 0, fn_80094810, p);
    p->fA8 = 0;
    p->fBC = 0;
    switch (lbl_801FF680) {
    case 3:
        p->fBC = 4;
        break;
    default:
        break;
    }
    z = 0;
    p->fAC = z;
    p->fB0 = z;
    fn_8000A300(p, fn_80093714, 6);
    one = 1;
    p->f5 = one;
    p->f10 = p;
    fn_8000A300((u8 *)p + 0x1C, fn_80094DF4, 6);
    p->f21 = one;
    p->f2C = p;
    fn_8000A300((u8 *)p + 0x38, fn_800953E4, 1);
    p->f3D = one;
    p->f48 = p;
    fn_8000A300((u8 *)p + 0x54, fn_80095954, 4);
    p->f59 = one;
    p->f64 = p;
    p->fBE = z;
    p->fC0 = -1;
    p->fC2 = z;
    p->fC4 = z;
    p->fC6 = z;
    p->fC8 = one;
    p->fCA = z;
    p->fCC = z;
    p->fCE = one;
    p->fD0 = 0x64;
    p->fB4 = z;
    p->fD2 = z;
    p->fB8 = z;
    p->fEA = z;
    p->fEC = z;
    p->fEE = z;
    p->fF0 = z;
}

void fn_80094D00(u8 *arg0, u32 arg1) {
    extern s32 lbl_801FF680;
    void fn_80091B40(f32 *, s32, s32, s32, s32);
    void fn_80091948(void *);
    void fn_80091E04(void);
    void fn_80091CEC(void);
    void fn_800915B8(void *);
    void fn_8001A908(void *, s32, s32, s32, s32);
    void fn_801436D0(s32, f32 *);
    void *fn_8016317C(s32);
    u8 *p;
    f32 sp[3];
    s32 pad;
    if (arg1 == 0) {
        p = *(u8 **)(arg0 + 0x2C);
        if (lbl_801FF680 != -1 && lbl_801FF680 >= -1 && lbl_801FF680 < 4) {
            fn_801436D0(*(s32 *)((u8 *)fn_8016317C(0) + 0x28), sp);
            fn_80091B40(sp, 0x80, 0x80, 0x80, 0x80);
            if (*(void **)(p + 0xAC) != NULL) {
                fn_80091948(*(void **)(p + 0xAC));
            }
            if (lbl_801AA188[0x17] & 2) {
                fn_80091E04();
                fn_80091CEC();
            }
            if (*(s16 *)(p + 0xBC) == 3 && *(void **)(p + 0xAC) != NULL && *(void **)(p + 0xB4) != NULL) {
                fn_800915B8(*(void **)(p + 0xB4));
            }
            if (*(s16 *)(p + 0xBC) == 4 && *(void **)(p + 0xB8) != NULL) {
                fn_8001A908(*(void **)(p + 0xB8), *(s16 *)(p + 0xEC), *(s16 *)(p + 0xEE), *(s16 *)(p + 0xF0), 0);
            }
        }
    }
}

s32 fn_80095BF8(s32 arg0) {
    extern s32 lbl_801FF680;
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FEB80;
    extern f32 lbl_80200EB8;
    extern f32 lbl_80200F80;
    extern f32 lbl_80200F84;
    extern void fn_80096314(s32);
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern void fn_8001A3C4(void *, s32);
    extern void fn_80092A88(void);
    extern void fn_80094B6C(void);
    extern void fn_80093494(void);
    extern void fn_800B1B6C(s32, f32, f32, f32);
    extern void fn_800B1A68(s32, s32);
    extern void fn_8016247C(void);
    extern u32 fn_8016317C(s32);
    extern void fn_8000FD54(s32);
    extern void fn_800C9A68(void);
    extern void fn_8000AC94(s32);
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800A3C58(s32, s32);
    extern u8 fn_801507F8(void);
    extern void fn_80009DF8(void);
    extern s32 fn_8000AD80(void *);
    extern void fn_800083E8(s32);
    extern void fn_80008310(s32, s32);
    extern void fn_80163388(void);
    extern void fn_80007108(void);
    extern void fn_8000D294(s32);
    extern void fn_800072EC(void);
    extern void fn_800082A8(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_8001356C(void);
    extern void fn_800105A8(void);
    extern void fn_8000EDFC(s32, s32);
    s32 *res;
    s32 neg;
    s32 *cnt;
    u8 *g;
    u8 sp[0xF8];

    lbl_801FF680 = arg0;
    fn_80096314(0);
    switch (lbl_801FF680) {
    case 3:
        fn_80036D40(sp, lbl_801AA188[0x56 / 2], lbl_801AA188[0x58 / 2], lbl_801AA188[0x5C / 2], lbl_801AA188[0x5A / 2], &lbl_801FEB80);
        fn_8001A3C4(sp, 0x800);
        break;
    }
    fn_80092A88();
    fn_80094B6C();
    fn_80093494();
    fn_8000FD54(0);
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    fn_8000AC94(1);
    fn_80007420(0);
    fn_8000709C();
    fn_800B1B6C(0, lbl_80200F80, lbl_80200EB8, lbl_80200F84);
    fn_800B1B6C(1, lbl_80200EB8, lbl_80200EB8, lbl_80200EB8);
    fn_800B1A68(0, 4);
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    cnt = (s32 *)(g + 0x3C);
    while (*res >= 0) {
        *cnt = fn_801507F8();
        neg = -1;
        while ((u32)*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                fn_800083E8(1);
                *res = neg;
            }
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        fn_80007108();
        fn_8000D294(0);
        *cnt = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            fn_800083E8(1);
            *res = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800072EC();
    }
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_800105A8();
    if (fn_8016317C(0x10000 - 0x7000) != 0) {
        fn_8016247C();
    }
    fn_8001356C();
    if (fn_8016317C(0) != 0) {
        fn_8016247C();
    }
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

extern u32 lbl_801AD420[624];
extern s32 lbl_801FEB88;
extern u32 *lbl_801FF690;
u32 fn_80096184(void) {
    u32 *dst = lbl_801AD420;
    u32 *nxt = lbl_801AD420 + 2;
    u32 *src = lbl_801AD420 + 397;
    u32 *p;
    u32 prev, cur, y, t;
    s32 n;

    if (lbl_801FEB88 < -1) {
        u32 v = 0x1105;
        lbl_801FEB88 = 0;
        lbl_801AD420[0] = v;
        p = lbl_801AD420 + 1;
        n = 624;
        while (--n) {
            v *= 0x10DCD;
            *p++ = v;
        }
    }
    lbl_801FF690 = lbl_801AD420 + 1;
    lbl_801FEB88 = 623;
    prev = lbl_801AD420[0];
    cur = lbl_801AD420[1];
    n = 228;
    while (--n) {
        y = (prev & 0x80000000) | (cur & 0x7FFFFFFF);
        *dst++ = *src++ ^ (y >> 1) ^ ((cur & 1) ? 0x9908B0DF : 0);
        prev = cur;
        cur = *nxt++;
    }
    src = lbl_801AD420;
    n = 397;
    while (--n) {
        y = (prev & 0x80000000) | (cur & 0x7FFFFFFF);
        *dst++ = *src++ ^ (y >> 1) ^ ((cur & 1) ? 0x9908B0DF : 0);
        prev = cur;
        cur = *nxt++;
    }
    t = lbl_801AD420[0];
    y = (prev & 0x80000000) | (t & 0x7FFFFFFF);
    *dst = *src ^ (y >> 1) ^ ((t & 1) ? 0x9908B0DF : 0);
    y = t ^ (t >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    return y ^ (y >> 18);
}

void fn_80096F38(void *a, s32 b);
void fn_80096D9C(void *a);
void fn_80096D34(void) {
    extern s16 lbl_801FEB90;
    u16 fn_8009775C(s16);
    if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x800)) {
        lbl_801FEB90 += 1;
        if (lbl_801FEB90 > fn_8009775C(0)) {
            lbl_801FEB90 = 1;
        }
    }
}

void fn_80096D9C(void *arg0) {
    M2C_UNK fn_801031F8(M2C_UNK *, M2C_UNK, f32);
    M2C_UNK fn_801038DC(M2C_UNK *, f32 *, f32 *);
    s32 fn_80143690(s32);
    M2C_UNK fn_80143814(s32, f32 *);
    M2C_UNK fn_801564C8(s32, f32);
    M2C_UNK fn_8015659C(s32, f32);
    M2C_UNK fn_80156670(s32, f32);
    f32 fn_8015682C(s32);
    f32 fn_801568F0(s32);
    f32 fn_801569B4(s32);
    extern f32 lbl_80200FA8;
    extern f32 lbl_80200FB0;
    void *temp_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 var_r31;
    f32 v[3];
    M2C_UNK sp34[12];
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 pad[7];

    temp_r31 = M2C_FIELD(arg0, void **, 0x2C);
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x28);
    temp_r29 = fn_80143690(M2C_FIELD(temp_r31, s32 *, 0x20));
    v[1] = lbl_80200FA8;
    v[0] = lbl_80200FA8;
    v[2] = M2C_FIELD(temp_r31, f32 *, 0x10);
    fn_801031F8(sp34, 0x78, M2C_FIELD(temp_r31, f32 *, 8));
    fn_801038DC(sp34, v, v);
    fn_801031F8(sp34, 0x79, M2C_FIELD(temp_r31, f32 *, 0xC));
    fn_801038DC(sp34, v, v);
    var_r31 = 0;
    sp30 = fn_8015682C(temp_r29);
    *(u32 *)&sp30 &= 0x7FFFFFFF;
    if (sp30 > lbl_80200FB0) {
        var_r31 |= 1;
    }
    sp2C = fn_8015682C(temp_r29);
    *(u32 *)&sp2C &= 0x7FFFFFFF;
    if (sp2C > lbl_80200FB0) {
        var_r31 |= 2;
    }
    sp28 = fn_8015682C(temp_r29);
    *(u32 *)&sp28 &= 0x7FFFFFFF;
    if (sp28 > lbl_80200FB0) {
        var_r31 |= 4;
    }
    if (var_r31 != 0) {
        fn_801564C8(temp_r29, lbl_80200FA8);
        fn_8015659C(temp_r29, lbl_80200FA8);
        fn_80156670(temp_r29, lbl_80200FA8);
    } else {
        v[0] += fn_8015682C(temp_r29);
        v[1] += fn_801568F0(temp_r29);
        v[2] += fn_801569B4(temp_r29);
    }
    fn_80143814(temp_r30, v);
}

void fn_80097244(void *arg0) {
    fn_80096F38(arg0, 0);
    fn_80096D9C(arg0);
}

void fn_80096F38(void *a, s32 b);
void fn_80096D9C(void *a);
void fn_8009727C(void *arg0) {
    fn_80096F38(arg0, 1);
    fn_80096D9C(arg0);
}

void fn_800972B4(void *arg0) {
    fn_80096F38(arg0, 2);
    fn_80096D9C(arg0);
}

void fn_800972EC(void *arg0) {
    typedef struct { s16 a, b, c, d; } R972EC;
    typedef struct { u16 a, b, c, d; } U972EC;
    extern s16 lbl_801FEB92, lbl_801FEB94, lbl_801FF69E, lbl_801FF6A0;
    extern s32 lbl_80200FF0, lbl_80200FF4, lbl_80200FF8, lbl_80200FFC;
    extern void fn_80144F40(s32, s16 *);
    extern void fn_80144FA4(s32, s16 *);
    U972EC sp10;
    R972EC sp18;
    s32 h = *(s32 *)((u8 *)arg0 + 0x28);
    s32 t, u;
    ((s32 *)&sp18)[0] = lbl_80200FF0;
    ((s32 *)&sp10)[0] = lbl_80200FF8;
    ((s32 *)&sp18)[1] = lbl_80200FF4;
    ((s32 *)&sp10)[1] = lbl_80200FFC;
    if (lbl_801FF69E != 0) {
        lbl_801FEB92 -= 0x18;
        if (lbl_801FEB92 <= 0) {
            lbl_801FEB92 = 0;
            lbl_801FF69E = 0;
        }
    } else {
        lbl_801FEB92 += 0x18;
        if (lbl_801FEB92 >= 0x1400) {
            lbl_801FEB92 -= lbl_801FEB92 - 0x1400;
            lbl_801FF69E = 1;
        }
    }
    if (lbl_801FF6A0 != 0) {
        lbl_801FEB94 -= 0x18;
        if (lbl_801FEB94 <= 0) {
            lbl_801FEB94 = 0;
            lbl_801FF6A0 = 0;
        }
    } else {
        lbl_801FEB94 += 0x18;
        if (lbl_801FEB94 >= 0xF00) {
            lbl_801FEB94 -= lbl_801FEB94 - 0xF00;
            lbl_801FF6A0 = 1;
        }
    }
    t = lbl_801FEB92 >> 4;
    sp18.a += t;
    sp10.a += t;
    u = lbl_801FEB94 >> 4;
    sp18.b += t;
    sp10.b += t;
    sp18.c += u;
    sp10.c += u;
    sp18.d += u;
    sp10.d += u;
    fn_80144FA4(h, (s16 *)&sp18);
    fn_80144F40(h, (s16 *)&sp10);
    fn_80096F38(arg0, 0);
    fn_80096D9C(arg0);
}

void fn_80097714(void *arg0) {
    fn_80096F38(arg0, 0);
    if (lbl_801AA1F8[0] != 0) {
        fn_80096D9C(arg0);
    }
}

u16 fn_8009775C(s16 arg0) {
    extern s16 lbl_801FF69C;
    if (arg0 != 0) {
        lbl_801FF69C += arg0;
    }
    return (u16) lbl_801FF69C;
}

void fn_80097B88(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_80096F38(void *a, s32 b);
void fn_80096D9C(void *a);
s32 fn_80097E1C(void *arg0) {
    u32 *p = *(u32 **)((char *)arg0 + 8);
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

s32 fn_80097E40(s32 arg0, s32 arg1, u32 arg2) {
    extern void fn_800B34CC(void);
    extern void fn_800B1104(void);
    extern void fn_800B1108(void);
    extern s32 fn_800B36B4(void *);
    extern f32 lbl_80200FA8;
    H97E40 *h;
    E97E40 **list;
    E97E40 **p;
    s32 n;
    s32 i;
    s32 w;
    s32 obj;
    P97E40 *pk;
    h = fn_8000F478(arg1, 1);
    if (h == NULL) {
        return 0;
    }
    list = h->unk28->list;
    p = list;
    n = 0;
    while (*p != NULL) {
        p++;
        n++;
    }
    for (i = 0; i < n; i++) {
        w = fn_801623A4(0x6000, 10, 0x80);
        obj = fn_800B36B4(*(void **)list[i]);
        fn_801631CC(w, lbl_8020000A, obj);
        pk = (P97E40 *)fn_80007870(lbl_801A8760, 8);
        pk->b = arg2 >> 16;
        pk->a = 0;
        pk->d = 0;
        pk->e = 0;
        fn_80163294((void *)w, 5, fn_80097B88, pk);
        fn_801628D4(w, fn_800B34CC, arg0, 0x80);
        if (list[i]->unk4 != NULL) {
            u32 **q = list[i]->unk4;
            s32 c = 0;
            u32 **r = q;
            while (*r != NULL) {
                r++;
                c++;
            }
            if (c > 0) {
                fn_80142730((void *)obj, (s32)q[c - 1]);
            }
            fn_801409F0((void *)obj, lbl_80200FA8);
            fn_80161F10((void *)w, fn_800B1108, 0);
        } else {
            fn_80142730((void *)obj, 0);
            fn_801409F0((void *)obj, lbl_80200FA8);
            fn_80161F10((void *)w, fn_800B1104, 0);
        }
    }
    return n;
}

void fn_80098018(s32 arg0) {
    extern s32 lbl_801FEF20;
    extern s32 lbl_801FF6AC;
    extern u32 lbl_801FF6B0;
    extern u8 lbl_8018960C[];
    s32 fn_800F7478(s32, s32);
    void fn_800F7574(s32, s32);
    void fn_80119668(s32, s32, s32);
    void fn_8011D708(s32, s32);
    u32 fn_8011D7D0();
    void fn_8011D8A4(s32, u32);
    void DCFlushRange(s32, s32);
    void DCInvalidateRange(s32, s32);
    s32 i;

    switch (arg0) {
    case 0: case 1: case 2: case 4: case 5:
        lbl_801FF6AC = fn_800F7478(lbl_801FEF20, 0xA0);
        DCInvalidateRange(lbl_801FF6AC, 0xA0);
        fn_8011D708(lbl_801FF6AC, 0x80);
        fn_80119668(0x98, 0, 0xE);
        for (i = 0; i < 0xE; i++) {
            GXWGFifoF.u8 = i;
            GXWGFifoF.u8 = i;
            GXWGFifoF.u8 = i;
        }
        lbl_801FF6B0 = fn_8011D7D0();
        DCFlushRange(lbl_801FF6AC, 0xA0);
        *(u16 *)(lbl_8018960C + 0xE) = lbl_801FF6B0 >> 5;
        *(s32 *)(lbl_8018960C + 0x10) = lbl_801FF6AC;
        break;
    case 6: case 7: case 8:
        fn_8011D8A4(lbl_801FF6AC, lbl_801FF6B0);
        break;
    case 14: case 15:
        fn_800F7574(lbl_801FEF20, lbl_801FF6AC);
        break;
    }
}

extern char fn_801636B8[];
extern s32 fn_8009F248(u8, u32);
extern s32 fn_800B3714();
void fn_80098BCC(s32 arg0, s32 arg1, u32 arg2) {
    s32 sp20[2];
    s32 sp1C;
    u32 **p;
    s32 i;
    s32 n29;
    s32 n28;
    u32 ***obj;
    u8 *r23;
    u32 j;
    s32 *e;
    u32 h;
    u8 *t;

    t = fn_8000F478(arg1, 1);
    if (t == 0) return;
    obj = *(u32 ****)(t + 0x28);
    i = 0;
    p = *obj + i;
    for (; i < fn_800101EC((u32 **)obj); i++, p++) {
        n28 = fn_800B3714(**p);
        n29 = fn_801623A4(0x8000, 0x1E, 0x80);
        fn_801631CC(n29, lbl_80200009, n28);
        if (arg2 == 0) {
            r23 = (u8 *)fn_8009F248(5, n29);
            for (j = 0; j < *(u32 *)(r23 + 0x14); j++) {
                e = (*(s32 ***)(r23 + 0x18))[j];
                if (e != 0) {
                    h = e ? e[2] : 0;
                    if (h != 0) {
                        fn_8013DFE0(h, fn_8013DFC8(h) | 0x40000000);
                        fn_8013EE44(h);
                    }
                }
            }
        }
        fn_801628D4(n29, fn_801636B8, arg0, 0x80);
        fn_8014C584(n28, sp20, &sp1C);
    }
}

void fn_80098D20(u8 *arg0, Out98 *arg1) {
    extern void fn_800B116C(void);
    extern u32 fn_800B1188(s32);
    extern void fn_800B11CC(u32, u32, s32);
    extern void fn_800B12B8(u32, s32);
    extern Node98 **fn_800F7478(s32, s32);
    extern Node98 *fn_8014C0CC(void);
    extern void DCInvalidateRange(void *, s32);
    extern s32 lbl_801FEF20;
    extern f32 lbl_80200FA8;
    u32 n;
    s32 off;
    u32 var_r29;
    u32 i, cnt;
    Node98 *p;
    arg1->b = 0;
    arg1->a = 0;
    arg1->d = 0;
    arg1->c = 0;
    arg1->f = lbl_80200FA8;
    arg1->u0 = 0;
    arg1->u1 = 0;
    if (arg0 != 0) {
        var_r29 = *(u32 *)(arg0 + 0x28);
    }
    if (var_r29 != 0) {
        fn_800B116C();
        fn_800B12B8(var_r29, 0xFF);
        n = fn_800B1188(0);
        arg1->count = fn_800B1188(1);
        arg1->arr = fn_800F7478(lbl_801FEF20, arg1->count * 4);
        DCInvalidateRange(arg1->arr, arg1->count * 4);
        cnt = 0;
        off = cnt * 4;
        for (i = 0; i < n; i++) {
            s32 k;
            fn_800B116C();
            fn_800B11CC(var_r29, i, 0);
            p = fn_8014C0CC();
            k = off;
            while (p != 0) {
                if (cnt >= arg1->count) break;
                cnt++;
                *(Node98 **)((u8 *)arg1->arr + k) = p;
                k += 4;
                off += 4;
                p = p ? p->next : 0;
            }
        }
    } else {
        arg1->count = 0;
        arg1->arr = 0;
    }
}

extern char lbl_80189460[];
extern char lbl_801FEBDC, lbl_801FEBE4, lbl_801FEBEC, lbl_801FEBF4, lbl_801FEBFC;
extern f32 lbl_802010EC, lbl_802010F0, lbl_802010F4;
void fn_800AEDB8(void *, void *, f32);
void fn_8009AA78(F9AA78 *p) {
    char *s = lbl_80189460;
    s32 *pa = &p->f64;
    s32 *pb = &p->f68;
    s32 *pc = &p->f6C;
    f32 *pq = p->f74;
    s32 *pf = &p->f60;
    s32 i;
    fn_8000885C(p->f8, p->fA, 0);
    fn_80008910(lbl_802010EC, lbl_802010F0);
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008924(s + 0xC76C);
    fn_80008924(s + 0xC77C, *pf & 1);
    for (i = 0; i < 7; i++) {
        if (i == p->f10) {
            fn_80008924(&lbl_801FEBDC);
        } else {
            fn_80008924(&lbl_801FEBE4);
        }
        switch (i) {
        case 0:
            fn_80008924(s + 0xC78C, *pa);
            break;
        case 1:
            fn_80008924(s + 0xC79C, *pb);
            break;
        case 2:
            fn_80008924(s + 0xC7AC);
            switch (*pc) {
            case 0:
                fn_80008924(&lbl_801FEBEC);
                break;
            case 1:
                fn_80008924(&lbl_801FEBF4);
                break;
            case 2:
                fn_80008924(&lbl_801FEBFC);
                break;
            }
            break;
        case 3:
            fn_80008924(s + 0xC7B8, pq[0]);
            break;
        case 4:
            fn_80008924(s + 0xC7CC, pq[1]);
            break;
        case 5:
            fn_80008924(s + 0xC7E0, pq[2]);
            break;
        case 6:
            fn_80008924(s + 0xC7F4, pq[3]);
            break;
        }
    }
    if (p->f84 != NULL) {
        fn_800AEDB8(0, p->f84, lbl_802010F4);
    }
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008910(lbl_802010F0, lbl_802010F0);
    fn_8000885C(0, 0, 1);
}

extern void fn_8009D098();
extern f32 lbl_80201078;
void *fn_8009E05C(s32 arg0, f32 *arg1, f32 *arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 *p = (f32 *)fn_80007F88(0xF, fn_8009D098, 0x48);
    if (arg1 != NULL && arg2 != NULL) {
        f32 h = lbl_80201078;
        p[10] = h * (arg1[0] + arg2[0]);
        p[11] = h * (arg1[1] + arg2[1]);
        p[12] = h * (arg1[2] + arg2[2]);
    } else if (arg1 != NULL) {
        p[10] = arg1[0];
        p[11] = arg1[1];
        p[12] = arg1[2];
    } else {
        p[10] = arg2[0];
        p[11] = arg2[1];
        p[12] = arg2[2];
    }
    p[13] = farg0;
    p[14] = farg1;
    p[15] = farg2;
    ((s32 *)p)[0] = 0;
    ((s32 *)p)[1] = arg0;
    fn_800083A0(p);
    return p;
}

s32 fn_8009E198(void) {
    return 0;
}

s32 fn_8009E1A0(s32 *arg0, u32 arg1) {
    extern char lbl_80196078[];
    extern char lbl_80196088[];
    extern s32 fn_800EACF0();
    extern void *fn_800E82B4(s32);
    extern void fn_800E8C14(s32, s32);
    extern void fn_8008F00C();
    extern void fn_800085D0(void *);
    void *r;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[6] = 0xC;
        arg0[0] = arg0[0] + 1;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            if (fn_800EACF0() == 5) {
                if (lbl_801A8C34[8] & 0x40001) {
                    arg0[6] = arg0[6] - 1;
                } else if (lbl_801A8C34[8] & 0x80002) {
                    arg0[6] = arg0[6] + 1;
                } else if (lbl_801A8C34[10] & 0x100) {
                    if (fn_800E82B4(arg0[6]) != 0) {
                        fn_800E8C14(arg0[6], 0);
                    }
                } else if (lbl_801A8C34[10] & 0x400) {
                    fn_8008F5E8(0x203, arg0[6], 0, 0);
                    fn_8008F5E8(0x200, arg0[6], 0, 0);
                } else if (lbl_801A8C34[10] & 0x800) {
                    fn_8008F00C();
                }
            }
            if (arg0[6] < 0xC) {
                arg0[6] = 0xC;
            }
        }
        fn_8000885C(0x10, 0x168, 0);
        fn_80008924(lbl_80196078, arg0[6]);
        r = fn_800E82B4(arg0[6]);
        if (r != 0) {
            fn_80008924(lbl_80196088, r);
        }
        fn_8000885C(0, 0, 1);
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

void fn_8009EB24(void) {
    M2C_UNK fn_8009EE9C(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8009EFB8(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8009F0D0(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8009F248(M2C_UNK, M2C_UNK);
    M2C_UNK fn_800B3510();
    extern s32 lbl_801FEC5C;
    if ((s32) lbl_801FEC5C != 0) {
        fn_8009EE9C(0, 0, 0);
        fn_8009EFB8(0, 0);
        fn_8009F0D0(0, 0);
        fn_8009F248(0, 0);
        lbl_801FEC5C = 0;
    }
    fn_800B3510();
}

void fn_8009EB8C(void) {
    extern u32 lbl_801A8C34[];
    void fn_8014EF50(s32, s32);
    u32 pad[2];
    if (lbl_801A8C34[9] & 0x800) {
        if (lbl_801A8C34[10] & 1) {
            fn_8014EF50(1, 1);
        }
        if (lbl_801A8C34[10] & 2) {
            fn_8014EF50(0, 0);
        }
    }
}

void fn_8009EBF8(f32 *p, u32 c0, u32 c1, f32 d) {
    void fn_801472A8();
    void fn_801189AC(u32, u32, u32, u32, u32);
    void fn_8013D768();
    void fn_8013CC18(u32);
    void fn_80118498(u32, u32);
    void fn_8011DCDC(u32);
    u32 fn_80145108();
    void fn_8014428C(void *);
    void fn_8011DC60(void *, u32);
    void fn_8013CCF0(u32, u32);
    f32 pad[6];
    f32 sp30[12];
    f32 x, y, z;

    fn_801472A8();
    fn_801189AC(0, 9, 1, 4, 0);
    fn_801189AC(0, 0xB, 1, 5, 0);
    fn_8013D768();
    fn_8013CC18(0x48000002);
    fn_80118498(9, 1);
    fn_80118498(0xB, 1);
    fn_8011DCDC(0);
    fn_80145108();
    fn_8014428C(sp30);
    fn_8011DC60(sp30, 0);
    fn_8013CCF0(6, 5);
    fn_80119668(0xA8, 0, 6);
    x = p[0];
    z = p[2];
    y = p[1];
    GXWGFifoF.f32 = x + d; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; GXWGFifoF.u32 = c0;
    GXWGFifoF.f32 = x - d; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; GXWGFifoF.u32 = c0;
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y + d; GXWGFifoF.f32 = z; GXWGFifoF.u32 = c0;
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y - d; GXWGFifoF.f32 = z; GXWGFifoF.u32 = c0;
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z + d; GXWGFifoF.u32 = c1;
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z - d; GXWGFifoF.u32 = c1;
}

void fn_8009ED64(u32 arg0, u32 arg1) {
    void fn_8009EBF8(void *, s32, s32, f32);
    void *fn_80143690();
    u32 fn_80145108();
    void fn_80156744(void *, void *);
    extern f32 lbl_80201080;
    u32 sp10[4];
    u32 temp_r3;
    void *p;

    temp_r3 = fn_80145108();
    if ((arg1 == 0U) && (temp_r3 != 0U) && ((p = fn_80143690()) != 0)) {
        fn_80156744(p, sp10);
        fn_8009EBF8(sp10, -0x80, 0xFF000080, lbl_80201080);
    }
}

void fn_8009EDCC(s32 arg0) {
    extern char lbl_801ADE0C[];
    void fn_80154378(void *, s32);
    fn_80154378(lbl_801ADE0C, arg0);
}

void fn_8009EDF8(s32 arg0) {
    extern char lbl_801ADE38[];
    void fn_80154378(void *, s32);
    fn_80154378(lbl_801ADE38, arg0);
}

void fn_8009EE24(s32 arg0) {
    extern char lbl_801ADE64[];
    void fn_80154378(void *, s32);
    fn_80154378(lbl_801ADE64, arg0);
}

void fn_8009EE50(s32 arg0) {
    void fn_800F7574(s32, u32);
    void fn_80154378(void *, s32);
    extern u32 lbl_801ADE90[];
    extern s32 lbl_801FEF20;
    u32 v = *(u32 *)(arg0 + 0x18);
    if (v != 0U) {
        fn_800F7574(lbl_801FEF20, v);
    }
    fn_80154378(lbl_801ADE90, arg0);
}

void *fn_8009EE9C(u8 arg0, u32 arg1, s32 arg2) {
    extern u8 lbl_801ADDE8[];
    extern f32 lbl_80200FA8;
    extern f32 lbl_80200FAC;
    extern void *fn_80154220(void *);
    u8 *q = lbl_801ADDE8;
    u16 *var_r31;
    f32 z;
    switch (arg0) {
    case 0:
        fn_801543A0(q + 0x24, 0x24, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = fn_80154220(q + 0x24);
        if (var_r31 != 0) {
            var_r31[3] = 0;
            var_r31[1] = 0;
            var_r31[0] = 0;
            z = lbl_80200FA8;
            *(f32 *)(var_r31 + 4) = z;
            *(f32 *)(var_r31 + 6) = z;
            *(f32 *)(var_r31 + 8) = lbl_80200FAC;
            *(s32 *)(var_r31 + 16) = arg2;
        }
        break;
    case 5:
        var_r31 = fn_80154220(q + 0x24);
        if (var_r31 != 0) {
            var_r31[3] = 0;
            var_r31[1] = 0;
            var_r31[0] = 0;
            z = lbl_80200FA8;
            *(f32 *)(var_r31 + 4) = z;
            *(f32 *)(var_r31 + 6) = z;
            *(f32 *)(var_r31 + 8) = lbl_80200FAC;
            *(s32 *)(var_r31 + 16) = arg2;
            if (arg1 != 0) {
                fn_80163294((void *)arg1, 0, fn_8009EDCC, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *fn_8009EFB8(u8 arg0, void *arg1) {
    extern void fn_800B08A0(void *);
    extern void *fn_80154220(void *);
    extern void fn_801543A0(void *, s32, s32);
    extern u8 lbl_801ADDE8[];
    extern f32 lbl_80200FA8;
    u8 *q = lbl_801ADDE8;
    f32 *var_r31;
    f32 z;
    switch (arg0) {
    case 0:
        fn_801543A0(q + 0x50, 0x78, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = fn_80154220(q + 0x50);
        if (var_r31 != 0) {
            z = lbl_80200FA8;
            var_r31[2] = z;
            var_r31[1] = z;
            var_r31[0] = z;
            var_r31[5] = z;
            var_r31[4] = z;
            var_r31[3] = z;
            fn_800B08A0(var_r31 + 6);
            fn_800B08A0(var_r31 + 18);
        }
        break;
    case 5:
        var_r31 = fn_80154220(q + 0x50);
        if (var_r31 != 0) {
            z = lbl_80200FA8;
            var_r31[2] = z;
            var_r31[1] = z;
            var_r31[0] = z;
            var_r31[5] = z;
            var_r31[4] = z;
            var_r31[3] = z;
            fn_800B08A0(var_r31 + 6);
            fn_800B08A0(var_r31 + 18);
            if (arg1 != 0) {
                fn_80163294(arg1, 1, fn_8009EDF8, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *fn_8009F0D0(u8 arg0, u8 *arg1) {
    extern u8 lbl_801ADDE8[];
    extern void *fn_80154220(void *);
    extern void fn_800B116C(void);
    extern void fn_800B12B8(u8 *, s32);
    extern s32 fn_800B1188(s32);
    extern void fn_8009EE24(void);
    u8 *q = lbl_801ADDE8;
    u8 *var_r31;
    u16 *var_r30;
    s32 pad[2];
    switch (arg0) {
    case 0:
        fn_801543A0(q + 0x7C, 0x10, 4);
        var_r30 = 0;
        break;
    case 4:
        var_r30 = fn_80154220(q + 0x7C);
        if (var_r30 != 0) {
            var_r30[1] = 0;
            var_r30[0] = 0;
            var_r30[3] = 0;
            var_r30[2] = 0;
            if (arg1 != 0) {
                var_r31 = *(u8 **)(arg1 + 0x28);
            }
            if (var_r31 != 0) {
                fn_800B116C();
                fn_800B12B8(var_r31, 0xFF);
                var_r30[4] = (s16)fn_800B1188(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
        }
        break;
    case 5:
        var_r30 = fn_80154220(q + 0x7C);
        if (var_r30 != 0) {
            var_r30[1] = 0;
            var_r30[0] = 0;
            var_r30[3] = 0;
            var_r30[2] = 0;
            if (arg1 != 0) {
                var_r31 = *(u8 **)(arg1 + 0x28);
            }
            if (var_r31 != 0) {
                fn_800B116C();
                fn_800B12B8(var_r31, 0xFF);
                var_r30[4] = (s16)fn_800B1188(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
            if (arg1 != 0) {
                fn_80163294(arg1, 2, fn_8009EE24, var_r30);
            }
        }
        break;
    }
    return var_r30;
}

s32 fn_8009F248(u8 arg0, u32 arg1) {
    extern void fn_80098D20(u32, s32);
    extern s32 fn_80154220(void *);
    extern void fn_801543A0(void *, s32, s32);
    extern void fn_8009EE50(void);
    extern u8 lbl_801ADDE8[];
    u8 *q = lbl_801ADDE8;
    s32 var_r31;
    switch (arg0) {
    case 0:
        fn_801543A0(q + 0xA8, 0x1C, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = fn_80154220(q + 0xA8);
        if (var_r31 != 0) {
            fn_80098D20(arg1, var_r31);
        }
        break;
    case 5:
        var_r31 = fn_80154220(q + 0xA8);
        if (var_r31 != 0) {
            fn_80098D20(arg1, var_r31);
            if (arg1 != 0U) {
                fn_80163294((void *)arg1, 3, fn_8009EE50, (void *)var_r31);
            }
        }
        break;
    }
    return var_r31;
}

s32 fn_8009F320(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000B278(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_80098540(s32, s32);
    extern void fn_8009F554(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800A5C18(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
    extern void fn_800C0414(s32);
    extern void fn_800C1678(s32);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void fn_80163388(void);
    extern u8 fn_801507F8(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;
    s32 pad;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800BF774(0);
        fn_800C9A68();
        fn_8009F554();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *st = *st + 1;
        fn_800B37D8();
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_8000B278();
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        if (lbl_801A8C34[9] & 0x10) {
            if (lbl_801A8C34[10] & 0x200) {
                fn_800C0414(0);
            } else if (lbl_801A8C34[10] & 0x400) {
                fn_800C1678(0);
            }
        }
        fn_800A5C18();
        fn_800072EC();
        *cnt = fn_801507F8();
        while (*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        fn_80098018(0xE);
        fn_80098540(0xE, 0);
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    pad = 0;
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

void fn_8009FAE4(void) {
    extern void fn_8009EB8C(void);
    extern void fn_8009ED64(void);
    extern void fn_800B1104(void);
    extern void fn_8009ACAC(void);
    extern void fn_8009A770(void);
    extern void fn_80099AF8(void);
    extern void fn_80096D34(void);
    s32 buf[6];
    s32 h;
    s32 *p;
    h = fn_801623A4(0x9000, 0x14, 0);
    fn_80161F10(h, fn_8009EB8C, 0);
    h = fn_801623A4(0x9000, 0x14, 0x80);
    fn_80161F10(h, fn_80096D34, 0);
    h = fn_801623A4(0x8000, 0x1E, 0x80);
    fn_801628D4(h, fn_8009ED64, 0x14, 0xFF);
    fn_80161F10(h, fn_800B1104, 0);
    p = fn_80007F88(0xF, fn_80099AF8, 0x28);
    *p = 0;
    p = fn_80007F88(0xF, fn_8009A770, 0x38);
    *p = 0;
    p = fn_80007F88(0xF, fn_8009ACAC, 0xA8);
    *p = 0;
}

s32 fn_8009FBD4(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800A5C18(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
    extern void fn_8000B278(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void fn_80163388(void);
    extern u8 fn_801507F8(void);
    extern void fn_800B21F8(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800C9A68();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *fn_80007F88(0xF, fn_800B21F8, 0x38) = 0;
        fn_800B37D8();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_8000B278();
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800A5C18();
        fn_800072EC();
        *cnt = fn_801507F8();
        while (*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

s32 fn_8009FDC4(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
    extern void fn_8000B278(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void fn_80163388(void);
    extern u8 fn_801507F8(void);
    extern void fn_8009BFA0(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800C9A68();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *fn_80007F88(0xF, fn_8009BFA0, 0xA8) = 0;
        fn_800B37D8();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_8000B278();
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800072EC();
        *cnt = fn_801507F8();
        while (*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

#pragma inline_depth(0)
s32 fn_8009FFB0(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern s32 fn_80007108();
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800B1598(u8);
    extern void fn_800B37D8(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void fn_800FD558(void);
    extern void fn_80163388(void);
    extern void fn_8009E1A0(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800C9A68();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *fn_80007F88(0x13, fn_8009E1A0, 0x38) = 0;
        fn_800B37D8();
        fn_800FD558();
        *st = *st + 1;
        break;
    case 1:
        fn_80007108();
        *(s32 *)(lbl_801A8D78 + 0x3C) = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800072EC();
        break;
    case -1:
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}
#pragma inline_depth(1000)
extern void fn_800B16DC(s32 *, s32, s16, s16);
void fn_800A3484(void) {
    extern void fn_8009EB8C(void);
    extern void fn_8009ED64(void);
    extern void fn_800B1104(void);
    extern void fn_8009ACAC(void);
    extern void fn_800A2D60(void);
    extern void fn_800A0128(void);
    extern void fn_80096D34(void);
    s32 h;
    s32 *p;
    h = fn_801623A4(0x9000, 0x14, 0);
    fn_80161F10(h, fn_8009EB8C, 0);
    h = fn_801623A4(0x9000, 0x14, 0x80);
    fn_80161F10(h, fn_80096D34, 0);
    h = fn_801623A4(0x8000, 0x1E, 0x80);
    fn_801628D4(h, fn_8009ED64, 0x14, 0xFF);
    fn_80161F10(h, fn_800B1104, 0);
    p = fn_80007F88(0xF, fn_800A2D60, 0xA8);
    p[1] = 0;
    p[0] = 0;
    fn_800B16DC(p, (s32)fn_800A0128, 8, 0xF0);
    p = fn_80007F88(0xF, fn_8009ACAC, 0xA8);
    *p = 0;
}

extern s32 *fn_80007F88(s32, void *, s32);
void fn_800A3B80(void) {
    extern void fn_8009EB8C(void);
    extern void fn_8009ED64(void);
    extern void fn_800B1104(void);
    extern void fn_8009ACAC(void);
    extern void fn_800A3574(void);
    extern void fn_80096D34(void);
    s32 h;
    s32 *p;
    h = fn_801623A4(0x9000, 0x14, 0);
    fn_80161F10(h, fn_8009EB8C, 0);
    h = fn_801623A4(0x9000, 0x14, 0x80);
    fn_80161F10(h, fn_80096D34, 0);
    h = fn_801623A4(0x8000, 0x1E, 0x80);
    fn_801628D4(h, fn_8009ED64, 0x14, 0xFF);
    fn_80161F10(h, fn_800B1104, 0);
    p = fn_80007F88(0xF, fn_8009ACAC, 0xA8);
    *p = 0;
    p = fn_80007F88(0xF, fn_800A3574, 0x38);
    *p = 0;
}

void fn_800A3C58(s32 arg0, s32 arg1) {
    extern char lbl_80196940[];
    extern char lbl_801A8760[];
    extern char lbl_801AEEC0[];
    extern void fn_800B3510(void *);
    extern s32 fn_80007870(void *, s32);
    extern void fn_800A58DC(void *, s32);
    extern void fn_800A59F8(void *);
    extern void fn_800AABD0(void);
    extern void fn_800AB394(void);
    extern void fn_800A671C(void);
    extern s32 fn_800AAA18(s32);
    extern void fn_800AA594(s32, s32, s32);
    extern void fn_800AA5EC(s32, s32, s32, s32);
    extern void fn_800AA4D4(s32);
    extern void fn_800AEB08(s32);
    extern s32 fn_8001A3C4(void *, s32);
    extern void fn_800A678C(s32, s32, s32, void *);
    extern void fn_800A5A24(s32, s32);
    extern void fn_800A51E4(s32);
    extern s32 *fn_80007F88(s32, void *, s32);
    extern void fn_800B1CEC(void);
    extern void fn_800083A0(void);
    extern void fn_800AFAB8(s32);
    char *h = lbl_801AEEC0;
    char *b = lbl_80196940;
    s32 *p;
    s32 i;
    s32 t;
    fn_800B3510(b);
    t = fn_80007870(lbl_801A8760, 0x40000);
    *(s32 *)(h + 0x68) = t;
    *(s32 *)(h + 0x64) = t;
    *(s32 *)(h + 0x6C) = 0;
    *(s32 *)(h + 0x70) = 0;
    fn_800A58DC(h, arg0);
    fn_800A59F8(h + 0x4C);
    fn_800AABD0();
    fn_800AB394();
    fn_800A671C();
    i = 0;
    p = (s32 *)(b + 0x1C4);
    do {
        *p = fn_800AAA18(i + 1);
        switch (i) {
        case 1:
            fn_800AA594(*p, i + 1, 1);
            fn_800AA5EC(*p, i + 1, 0x140, 0);
            break;
        case 2:
            fn_800AA594(*p, i + 1, 1);
            fn_800AA5EC(*p, i + 1, 0, 0xF0);
            break;
        case 3:
            fn_800AA594(*p, i + 1, 1);
            fn_800AA5EC(*p, i + 1, 0x140, 0xF0);
            break;
        }
        i++;
        p++;
    } while (i < 4);
    fn_800AA4D4(0x3000);
    fn_800AEB08(1);
    if (!(arg1 & 0xF)) {
        h = (char *)fn_8001A3C4(b + 0x2F4, 0x800);
        fn_800A678C(0, (s32)h, 0x100800, b + 0x14);
        fn_800A5A24((s32)h, 0x8000);
    }
    fn_800A51E4(4);
    *fn_80007F88(0x13, fn_800B1CEC, 0x50) = 0;
    fn_800083A0();
    if (arg1 & 0x30) {
        if (arg1 & 0x10) {
            fn_800AFAB8(0);
            return;
        }
        fn_800AFAB8(1);
    }
}

void fn_800A3E4C(void) {
    extern u8 lbl_801AEEC0[];
    extern u8 lbl_80196AF4[];
    extern s32 lbl_801FF708;
    extern void fn_800A5DA8(void *);
    extern void fn_800A6734(void);
    extern void fn_800AB404(void);
    *(s32 *)(lbl_801AEEC0 + 0x68) = *(s32 *)(lbl_801AEEC0 + 0x64);
    *(s32 *)(lbl_801AEEC0 + 0x6C) = 0;
    *(s32 *)(lbl_801AEEC0 + 0x70) = 0;
    fn_800A5DA8(lbl_801AEEC0);
    fn_800A6734();
    lbl_801FF708 = 0;
    fn_800AB404();
    *(s32 *)(lbl_80196AF4 + 0xC) = 0;
}

extern void *fn_800A51E4(s32);
extern s32 fn_800AFCE0(void);
extern void fn_800A5994(u8 *);
extern void fn_800AABD0(void);
extern void fn_800AB394(void);
extern void fn_800A6728(void);
extern s32 fn_800B15EC(s32);
extern void fn_800B1CC0(void);
void fn_800A3EA8(void) {
    typedef struct { u8 pad[0x64]; u32 f64; s32 f68; s32 f6C; s32 f70; } BlkA;
    typedef struct { u8 pad[0x1C4]; s32 f1C4; s32 f1C8; s32 f1CC; s32 f1D0; } BlkB;
    extern BlkA lbl_801AEEC0;
    extern BlkB lbl_80196940;
    BlkB *b = &lbl_80196940;
    BlkA *a = &lbl_801AEEC0;
    if (a->f64 != 0U) {
        fn_800077F8(lbl_801A8760, a->f64);
    }
    a->f68 = 0;
    a->f64 = 0;
    a->f6C = 0;
    a->f70 = 0;
    fn_800A5994((u8 *)a);
    fn_800AABD0();
    fn_800AB394();
    fn_800A6728();
    fn_800B15EC(0xB000);
    fn_800B15EC(0x4000);
    b->f1C4 = 0;
    b->f1C8 = 0;
    b->f1CC = 0;
    b->f1D0 = 0;
    fn_800A51E4(0xE);
    fn_800B1C18(2);
    fn_800B1CC0();
    fn_800AFCE0();
}

extern void fn_801198DC(s32);
extern void fn_80118960(void);
extern void fn_80118498(s32, s32);
extern void fn_801189AC(s32, s32, s32, s32, u8);
extern void fn_80118DA4(s32, s32, u8);
void fn_800A3F68(s32 *p) {
    if (p != NULL) {
        fn_801198DC(0);
        fn_80118960();
        while (p[0] != 0xFF) {
            fn_80118498(p[0], p[1]);
            fn_801189AC(0, p[0], p[2], p[3], *(u8 *)(p + 4));
            if (p[1] != 1) {
                fn_80118DA4(p[0], p[5], (u8)*(u16 *)((u8 *)p + 0x12));
            }
            p += 6;
        }
    }
}

s32 fn_800A5B60(u16 arg0);
s32 fn_800A518C(u16 arg0, u32 arg1) {
    u32 *p = (u32 *)fn_800A5B60(arg0);
    if (p != NULL) {
        if (*p <= arg1) {
            arg1 = 0;
        }
        return p[arg1 + 1];
    }
    return 0;
}

extern void *lbl_801FF734;
extern void *lbl_801FF738;
extern void *fn_8011AD30();
extern void fn_80119A54();
extern void fn_80119B58();
extern void fn_8011A260();
extern void fn_80119280();
void *fn_800A51E4(s32 arg0) {
    void *ret = 0;
    switch (arg0) {
    case 0:
    case 4:
        lbl_801FF734 = (void *)fn_80007870(lbl_801A8760, fn_8011AD30(0x280, 0x1E0, 4, 0, 0));
        lbl_801FF738 = (void *)fn_80007870(lbl_801A8760, fn_8011AD30(0x280, 0x1E0, 0, 0, 0));
        break;
    case 6:
    case 7:
        if (lbl_801FF734 == 0) break;
        fn_80119A54(0, 0, 0x280, 0x1E0);
        fn_80119B58(0x280, 0x1E0, 4, 0);
        fn_8011A260(lbl_801FF734, 0);
        ret = lbl_801FF734;
        break;
    case 8:
        if (lbl_801FF738 == 0) break;
        fn_80119A54(0, 0, 0x280, 0x1E0);
        fn_80119B58(0x280, 0x1E0, 0, 0);
        fn_8011A260(lbl_801FF738, 0);
        ret = lbl_801FF738;
        break;
    case 9:
        fn_80119280();
        break;
    case 10:
    case 11:
        ret = lbl_801FF734;
        break;
    case 12:
        ret = lbl_801FF738;
        break;
    case 14:
    case 15:
        if (lbl_801FF734 != 0) {
            fn_800077F8(lbl_801A8760, (s32)lbl_801FF734);
            lbl_801FF734 = 0;
        }
        if (lbl_801FF738 != 0) {
            fn_800077F8(lbl_801A8760, (s32)lbl_801FF738);
            lbl_801FF738 = 0;
        }
        break;
    }
    return ret;
}

void fn_800A58DC(S800A58DC *p, u16 n) {
    s32 pad[4];
    p->unk0 = n;
    p->unk2 = 0;
    p->unk4 = (void *)fn_80007870(lbl_801A8760, n << 2);
    p->unk8 = (void *)fn_80007870(lbl_801A8760, n << 1);
    p->unk2C = 0;
    *(s32 *)&p->unkC = 0;
    p->unk30 = 0;
    *(s32 *)&p->unk10 = 0;
    p->unk34 = 0;
    p->unk14 = 0;
    p->unk38 = 0;
    p->unk18 = 0;
    p->unk3C = 0;
    p->unk1C = 0;
    p->unk40 = 0;
    p->unk20 = 0;
    p->unk44 = 0;
    p->unk24 = 0;
    p->unk48 = 0;
    p->unk28 = 0;
}

void fn_800A5994(u8 *p) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, *(s32 *)(p + 4));
    fn_800077F8(lbl_801A8760, *(s32 *)(p + 8));
    *(u16 *)(p + 0) = 0;
    *(u16 *)(p + 2) = 0;
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 8) = 0;
}

void fn_800A59F8(u8 *p) {
    *(s32 *)(p + 0) = 0;
    *(u8 *)(p + 9) = 0x80;
    *(u8 *)(p + 8) = 0x80;
    *(s32 *)(p + 0x10) = 0;
    *(s32 *)(p + 4) = 0;
    *(u8 *)(p + 0xD) = 0x80;
    *(u8 *)(p + 0xC) = 0x80;
    *(s32 *)(p + 0x14) = 0;
}

s32 fn_800A5A24(u32 arg0, u16 arg1) {
    extern IdTable800A lbl_801AEEC0;
    IdTable800A *t = &lbl_801AEEC0;
    u32 i;
    u16 *p;
    if (arg0 != 0 && arg1 != 0) {
        if (t->count < t->cap) {
            p = t->ids;
            for (i = 0; i < t->count; i++, p++) {
                if (arg1 == *p) return 2;
            }
            t->vals[i] = arg0;
            t->ids[i] = arg1;
            t->count++;
            return 0;
        }
        return 1;
    }
    return -1;
}

s32 fn_800A5AC4(s32 arg0, s32 arg1) {
    extern IdTable800A lbl_801AEEC0;
    IdTable800A *t = &lbl_801AEEC0;
    if ((u32)arg0 != 0 && (u16)arg1 != 0) {
        u32 i = 0;
        u16 *cnt = &t->count;
        u16 *ids = t->ids;
        u16 *p = ids;
        for (; i < *cnt; i++, p++) {
            if ((u16)arg1 == *p) break;
        }
        if (i == *cnt) {
            if (*cnt >= t->cap) return 1;
            ids[i] = arg1;
            (*cnt)++;
        }
        t->vals[i] = arg0;
        return 0;
    }
    return -1;
}

s32 fn_800A5B60(u16 arg0) {
    extern IdTable800A lbl_801AEEC0;
    s32 ret = 0;
    u16 *p;
    u32 i;
    IdTable800A *t = &lbl_801AEEC0;
    if (arg0 != 0) {
        p = t->ids;
        for (i = 0; i < t->count; p++, i++) {
            if (arg0 == *p) {
                ret = t->vals[i];
                break;
            }
        }
    }
    return ret;
}

s32 fn_800A5BB8(s32 arg0, u32 arg1) {
    extern struct { s32 pad[25]; s32 start; s32 cur; s32 used; s32 count; } lbl_801AEEC0;
    s32 base;
    s32 end;
    s32 start = lbl_801AEEC0.start;
    base = lbl_801AEEC0.cur;
    end = base + arg0;
    if ((u32)(end - start) > 0x40000) {
        return 0;
    }
    lbl_801AEEC0.cur = end;
    lbl_801AEEC0.used = lbl_801AEEC0.cur - lbl_801AEEC0.start;
    if (arg1 != 0) {
        lbl_801AEEC0.count++;
    }
    return base;
}

void fn_800A5C18(void) {

}

u8 *fn_800A5C1C(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern Pool800A5C lbl_801AEEC0;
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    Pool800A5C *p = &lbl_801AEEC0;
    Ent800A5C *e;
    u8 **t;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    if (arg0 > 7) {
        arg0 = 7;
    }
    t = p->tail[arg0];
    if (t != NULL) {
        e = (Ent800A5C *)Pool800A5C_alloc(p);
        *t = (u8 *)e;
    } else {
        e = (Ent800A5C *)Pool800A5C_alloc(p);
        p->head[arg0] = (u8 *)e;
    }
    if (e != NULL) {
        p->tail[arg0] = (u8 **)e;
        e->next = NULL;
        e->a = 0;
        e->b = 0;
        if (arg1 == 0) {
            e->c = 0;
            e->dC = 0;
            e->dA = 0;
            e->d8 = 0;
            e->dE = 0;
            e->d12 = 0;
            e->d10 = 0;
            e->d14 = -1;
            e->d18 = 0;
            e->d1F = 0;
            e->d1E = 0;
            e->d1D = 0;
            e->f20 = lbl_80201160;
            e->f24 = lbl_8020114C;
            e->f28 = lbl_8020114C;
            e->f2C = lbl_8020114C;
        }
    }
    return (u8 *)e;
}

void fn_800A5D7C(u32 arg0) {
    extern s32 lbl_801AEEC0[];
    u32 i = arg0;
    s32 *p;
    if (i > 7) {
        i = 7;
    }
    p = lbl_801AEEC0 + i;
    p[11] = 0;
    p[3] = 0;
}

void fn_800A5DA8(void) {
    extern s32 lbl_801AEEC0[];
    u32 i;
    for (i = 0; i < 8; i++) {
        u32 idx = i;
        if (idx > 7) {
            idx = 7;
        }
        idx = (u32)lbl_801AEEC0 + idx * 4;
        *(s32 *)(idx + 0x2C) = 0;
        *(s32 *)(idx + 0xC) = 0;
    }
}

    extern u8 *fn_800A5C1C(u32, u32);

void fn_800A5F34(s16 arg0, s32 arg1) {
    extern u8 *lbl_801FF704;
    lbl_801FF704 = fn_800A5C1C(arg1, 0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0x100;
    }
}

void fn_800A5F90(s8 a, s8 b, s8 c) {
    extern Unk800A5 *lbl_801FF704;
    Unk800A5 *p = lbl_801FF704;
    if (p != NULL) {
        p->unk1D = a;
        p->unk1E = b;
        p->unk1F = c;
    }
}

void fn_800A5FAC(s16 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags = a;
    }
}

void fn_800A5FC0(s32 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags &= a;
    }
}

void fn_800A5FDC(s32 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags |= a;
    }
}

void fn_800A5FF8(s8 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s8 *)((u8 *)lbl_801FF704 + 7) = arg0;
    }
}

void fn_800A600C(s16 arg0, s16 arg1) {
    extern u8 *lbl_801FF704;
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        *(s16 *)(p + 8) = arg0;
        *(s16 *)(p + 0xA) = arg1;
    }
}

void fn_800A6024(s16 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s16 *)((u8 *)lbl_801FF704 + 0xC) = arg0;
    }
}

void fn_800A6038(s16 arg0, s16 arg1) {
    extern u8 *lbl_801FF704;
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        *(s16 *)(p + 0x10) = arg0;
        *(s16 *)(p + 0x12) = arg1;
    }
}

void fn_800A6050(s32 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s32 *)((u8 *)lbl_801FF704 + 0x14) = arg0;
    }
}

void fn_800A6064(u8 arg0, u8 arg1, u8 arg2) {
    extern UnkObj800A6 *lbl_801FF704;
    UnkObj800A6 *o = lbl_801FF704;
    if (o != NULL) {
        u32 c = o->color;
        o->color = (arg0 << 24) | (arg1 << 16) | (arg2 << 8) | (c & 0xFF);
    }
}

void fn_800A608C(u8 arg0) {
    extern UnkObj800A6 *lbl_801FF704;
    UnkObj800A6 *o = lbl_801FF704;
    if (o != NULL) {
        u32 c = o->color;
        o->color = (c & ~0xFF) | arg0;
    }
}

void fn_800A60AC(f32 farg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(f32 *)((u8 *)lbl_801FF704 + 0x20) = farg0;
    }
}

void fn_800A60C0(f32 farg0) {
    extern u8 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x2C) = farg0;
    }
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 4) |= 0x800;
    }
}

void fn_800A60EC(s32 arg0, f32 farg0) {
    extern u8 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 4) |= arg0;
    }
    if ((arg0 & 0x200) && lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x24) = farg0;
    }
    if ((arg0 & 0x400) && lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x28) = farg0;
    }
    if ((arg0 & 0x800) && lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x2C) = farg0;
    }
}

void fn_800A6150(f32 *arg0) {
    extern u8 *lbl_801FF704;
    void *fn_800A5BB8(s32, s32);
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        if (*(u16 *)(p + 4) & 0x2000) {
            *(f32 **)(p + 0x18) = fn_800A5BB8(0x20, 0);
            if (*(f32 **)(p + 0x18) != NULL) {
                (*(f32 **)(p + 0x18))[0] = arg0[0];
                (*(f32 **)(p + 0x18))[1] = arg0[1];
                (*(f32 **)(p + 0x18))[2] = arg0[2];
                (*(f32 **)(p + 0x18))[3] = arg0[3];
                (*(f32 **)(p + 0x18))[4] = arg0[4];
                (*(f32 **)(p + 0x18))[5] = arg0[5];
                (*(f32 **)(p + 0x18))[6] = arg0[6];
                (*(f32 **)(p + 0x18))[7] = arg0[7];
            }
        } else {
            *(f32 **)(p + 0x18) = arg0;
        }
    }
    {
        volatile s32 pad;
    }
}

void fn_800A6218(void) {
    extern s32 lbl_801FF704;
    lbl_801FF704 = 0;
}

static inline void put32(u32 v) {
    extern u8 *lbl_801FF710;
    u8 *p = *(u8 **)(lbl_801FF710 + 0x2C);
    p[3] = v;
    p[2] = v >> 8;
    p[1] = v >> 16;
    p[0] = v >> 24;
    *(u8 **)(lbl_801FF710 + 0x2C) = p + 4;
}

void fn_800A671C(void) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
}

void fn_800A6728(void) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
}

void fn_800A6734(void) {
    extern SndObj *lbl_801FF710;
    #define P ((S800A58DC *)lbl_801FF710)
    if (lbl_801FF710 != NULL) {
        P->unk2C = P->unk28;
        P->unkC = *(f32 *)&P->unk14;
        P->unk10 = *(f32 *)&P->unk18;
        P->unk1C = 0;
        fn_800A6AD4();
    }
    #undef P
}

void fn_800A678C(u8 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern SndObj *lbl_801FF710;
    extern u32 lbl_801AEEC0[];
    u8 *e = (u8 *)lbl_801AEEC0;
    u8 b;
    if (lbl_801FF710 == NULL) {
        return;
    }
    if (arg0 >= 2) {
        arg0 = 0;
    }
    b = arg2 >> 16;
    e += arg0 * 4;
    *(s32 *)(e + 0x4C) = arg1;
    e[0x54] = 0x80 / b;
    e[0x55] = 0x80 / (u8)(arg2 >> 8);
    e[0x56] = b;
    e[0x57] = arg2;
    *(s32 *)(e + 0x5C) = arg3;
}

#pragma dont_inline on
void fn_800A67E8(u32 arg0) {
    extern SndObj *lbl_801FF710;
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->flags & 0x30) {
            lbl_801FF710->flags &= arg0;
            if (!(lbl_801FF710->flags & 0x30)) {
                fn_800A6868(lbl_801FF710->unk33);
            }
        } else {
            lbl_801FF710->flags &= arg0;
        }
    }
}

#pragma dont_inline reset
void fn_800A684C(u32 arg0) {
    extern SndObj *lbl_801FF710;
    if (lbl_801FF710 != NULL) {
        lbl_801FF710->flags |= arg0;
    }
}

void fn_800A6868(u8 arg0) {
    extern SndObj *lbl_801FF710;
    extern s32 lbl_801FF728;
    extern u32 lbl_801AEF0C[];
    if (lbl_801FF710 != NULL) {
        if (arg0 >= 2) {
            arg0 = 0;
        }
        lbl_801FF710->unk33 = arg0;
        fn_800A497C(lbl_801AEF0C[arg0], 0x10, lbl_801FF710->unk35, lbl_801FF710->unk36, lbl_801FF710->unk37);
        lbl_801FF728 = 0;
    }
}

void fn_800A68D8(SndO68D8 *arg0, s32 arg1) {
    extern SndO68D8 *lbl_801FF710;
    extern u8 lbl_80196940[], lbl_80196B74[];
    extern f32 lbl_8020114C;
    extern void *fn_80007870(void *, s32);
    extern void *memset(void *, int, u32);
    f32 z;
    lbl_801FF710 = arg0;
    if (arg1 != 0) {
        arg0->unk0 = fn_80007870(lbl_801A8760, arg1);
        arg0->unk4 = arg1;
        arg0->unk28 = arg0->unk0;
        arg0->unk2C = arg0->unk28;
        memset(arg0->unk2C, 0, arg1);
    } else {
        arg0->unk2C = 0;
        arg0->unk28 = 0;
        arg0->unk0 = 0;
        arg0->unk4 = 0;
    }
    arg0->unk8 = 0;
    z = lbl_8020114C;
    arg0->unk18 = z;
    arg0->unk14 = z;
    arg0->unk10 = z;
    arg0->unkC = z;
    arg0->unk1C = 0;
    arg0->unk20 = (SndSub68D8 *)lbl_80196940;
    arg0->unk24 = lbl_80196B74;
    arg0->unk33 = 0;
    arg0->unk37 = 0;
    arg0->unk36 = 0;
    arg0->unk35 = 0;
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->unk20 != NULL) {
            lbl_801FF710->unk20->b4 = 0x10;
            lbl_801FF710->unk20->b2 = 0x10;
            lbl_801FF710->unk20->b7 = 0x10;
            lbl_801FF710->unk20->b5 = 0x10;
        }
        lbl_801FF710->unk30 = 0x10;
        lbl_801FF710->unk31 = 0x10;
        lbl_801FF710->unk32 = 0;
    }
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->unk20 != NULL) {
            lbl_801FF710->unk20->w8 = -1;
        }
    }
}

void fn_800A6A30(u32 *p) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
    if (*p != 0) {
        fn_800077F8(lbl_801A8760, *p);
    }
    fn_800077F8(lbl_801A8760, (s32)p);
}

s32 fn_800A6A88(u8 *arg0, u8 arg1) {
    s32 r = 0;
    s32 i;
    u8 n = arg1;
    if (n > 4) {
        n = 4;
    }
    for (i = 0; i < n; ) {
        if (i != 0) {
            r <<= 8;
        }
        r |= *arg0;
        i++;
        arg0++;
    }
    return r;
}

void fn_800A6B0C(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        q = *(u8 **)(lbl_801FF710 + 0x2C);
        if (q != NULL) {
            *(u8 **)(lbl_801FF710 + 0x2C) = q + 1;
            *q = 0x81;
            q = *(u8 **)(lbl_801FF710 + 0x2C);
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            *(u8 **)(lbl_801FF710 + 0x2C) = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = *(u8 **)(lbl_801FF710 + 0x2C);
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A6BB0(const char *arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    extern int strlen(const char *);
    extern void fn_800EF0E8(void *, const char *);
    u32 p;
    u32 len;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
        len = strlen(arg0);
        *lbl_801FF710->cur++ = 0x9D;
        p = (u32)lbl_801FF710->cur;
        fn_800EF0E8((void *)p, arg0);
        lbl_801FF710->cur = (u8 *)(len + (u32)lbl_801FF710->cur) + 1;
        *lbl_801FF710->cur++ = 0x81;
        q = lbl_801FF710->cur;
        q[3] = p;
        q[2] = p >> 8;
        q[1] = p >> 16;
        q[0] = p >> 24;
        lbl_801FF710->cur = q + 4;
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
            q = lbl_801FF710->cur;
            if (q != NULL) {
                *q = 0;
            }
        }
    }
}

void fn_800A711C(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x83;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            *lbl_801FF710->cur++ = arg2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A71CC(u8 arg0, u8 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x84;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7268(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x85;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A72F0(u32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        q = *(u8 **)(lbl_801FF710 + 0x2C);
        if (q != NULL) {
            *(u8 **)(lbl_801FF710 + 0x2C) = q + 1;
            *q = 0x86;
            q = *(u8 **)(lbl_801FF710 + 0x2C);
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            *(u8 **)(lbl_801FF710 + 0x2C) = q + 4;
            **(u32 **)(lbl_801FF710 + 0x2C) = arg1;
            *(u8 **)(lbl_801FF710 + 0x2C) += 4;
            q = *(u8 **)(lbl_801FF710 + 0x2C);
            q[3] = arg2;
            q[2] = arg2 >> 8;
            q[1] = arg2 >> 16;
            q[0] = arg2 >> 24;
            *(u8 **)(lbl_801FF710 + 0x2C) = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = *(u8 **)(lbl_801FF710 + 0x2C);
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A73DC(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x87;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7480(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x88;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            *lbl_801FF710->cur++ = arg2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7530(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x89;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A75B8(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8A;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7640(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x92;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            *lbl_801FF710->cur++ = arg2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A76F0(s16 arg0, s16 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u8 *p;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8B;
            p = lbl_801FF710->cur;
            p[1] = arg0;
            p[0] = (u32)arg0 >> 8;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = arg1;
            p[0] = (u32)arg1 >> 8;
            lbl_801FF710->cur = p + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A77B4(s16 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u8 *p;
    u32 lo, hi;
    s32 v;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9E;
            v = arg0;
            lo = v & 0xFF;
            hi = (u32)v >> 8;
            p = lbl_801FF710->cur;
            p[1] = lo;
            p[0] = hi;
            lbl_801FF710->cur = p + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7850(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8C;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A78D8(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8D;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7960(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8E;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A79E8(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8F;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            q += 4;
            lbl_801FF710->cur = q;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7A8C(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x90;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7B30(u32 arg0) {
    extern struct { u8 pad[0x2C]; u8 *cur; } *lbl_801FF710;
    u8 *p;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        p = lbl_801FF710->cur;
        if (p != NULL) {
            lbl_801FF710->cur = p + 1;
            *p = 0x91;
            p = lbl_801FF710->cur;
            *(p + 3) = arg0;
            *(p + 2) = arg0 >> 8;
            *(p + 1) = arg0 >> 16;
            *p = arg0 >> 24;
            lbl_801FF710->cur = p + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                p = lbl_801FF710->cur;
                if (p != NULL) {
                    *p = 0;
                }
            }
        }
    }
}

void fn_800A7BD4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u8 *p;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x93;
            p = lbl_801FF710->cur;
            p[1] = arg0;
            p[0] = (u32)arg0 >> 8;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = arg1;
            p[0] = (u32)arg1 >> 8;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = arg2;
            p[0] = (u32)arg2 >> 8;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = arg3;
            p[0] = (u32)arg3 >> 8;
            lbl_801FF710->cur = p + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7CE0(u32 arg0, s16 arg1, s16 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u8 *p;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x94;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            lbl_801FF710->cur = q + 4;
            p = lbl_801FF710->cur;
            p[1] = arg1;
            p[0] = (u32)arg1 >> 8;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = arg2;
            p[0] = (u32)arg2 >> 8;
            lbl_801FF710->cur = p + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7DD0(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    #define SP (*(u8 **)(lbl_801FF710 + 0x2C))
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && SP != NULL) {
        *SP++ = 0x95;
        SP[3] = arg0; SP[2] = arg0 >> 8; SP[1] = arg0 >> 16; SP[0] = arg0 >> 24;
        SP += 4;
        SP[3] = arg1; SP[2] = arg1 >> 8; SP[1] = arg1 >> 16; SP[0] = arg1 >> 24;
        SP += 4;
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && SP != NULL) {
            *SP = 0;
        }
    }
    #undef SP
}

void fn_800A7EA4(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    #define SP (*(u8 **)(lbl_801FF710 + 0x2C))
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && SP != NULL) {
        *SP++ = 0x96;
        SP[3] = arg0; SP[2] = arg0 >> 8; SP[1] = arg0 >> 16; SP[0] = arg0 >> 24;
        SP += 4;
        SP[3] = arg1; SP[2] = arg1 >> 8; SP[1] = arg1 >> 16; SP[0] = arg1 >> 24;
        SP += 4;
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && SP != NULL) {
            *SP = 0;
        }
    }
    #undef SP
}

void fn_800A7F78(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    u32 *flag = (u32 *)(lbl_801A8D78 + 0x3C);
    u8 *p;
    if (*flag == 0 && lbl_801FF710 != NULL) {
        u8 **wp = (u8 **)(lbl_801FF710 + 0x2C);
        if (*wp != NULL) {
            p = (*wp)++;
            *p = 0x97;
            p = *(u8 **)(lbl_801FF710 + 0x2C);
            p[0] = arg0 >> 24; p[1] = arg0 >> 16; p[2] = arg0 >> 8; p[3] = arg0;
            *(u8 **)(lbl_801FF710 + 0x2C) = p + 4;
            p = *(u8 **)(lbl_801FF710 + 0x2C);
            p[0] = arg1 >> 24; p[1] = arg1 >> 16; p[2] = arg1 >> 8; p[3] = arg1;
            *(u8 **)(lbl_801FF710 + 0x2C) = p + 4;
            if (*flag == 0 && lbl_801FF710 != NULL) {
                p = *(u8 **)(lbl_801FF710 + 0x2C);
                if (p != NULL) {
                    *p = 0;
                }
            }
        }
    }
}

void fn_800A804C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x98;
            q = lbl_801FF710->cur;
            q[1] = arg0;
            q[0] = arg0 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg1;
            q[0] = arg1 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg2;
            q[0] = arg2 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg3;
            q[0] = arg3 >> 8;
            lbl_801FF710->cur = q + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A8158(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u32 a, b, c, d;
    u8 a0, b0, c0, d0;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x99;
            if (arg0 < 0) arg0 = 0;
            if (arg2 < 0) arg2 = 0;
            a = arg0;
            a0 = a;
            q = lbl_801FF710->cur;
            q[1] = a0;
            q[0] = a >> 8;
            lbl_801FF710->cur = q + 2;
            b = arg1;
            b0 = b;
            q = lbl_801FF710->cur;
            q[1] = b0;
            q[0] = b >> 8;
            lbl_801FF710->cur = q + 2;
            c = arg2;
            c0 = c;
            q = lbl_801FF710->cur;
            q[1] = c0;
            q[0] = c >> 8;
            lbl_801FF710->cur = q + 2;
            d = arg3;
            d0 = d;
            q = lbl_801FF710->cur;
            q[1] = d0;
            q[0] = d >> 8;
            lbl_801FF710->cur = q + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A8278(s16 arg0, s16 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u32 a, b;
    u8 a0, b0;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9A;
            a = arg0;
            b = arg1;
            a0 = a;
            b0 = b;
            q = lbl_801FF710->cur;
            q[1] = a0;
            q[0] = a >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = b0;
            q[0] = b >> 8;
            lbl_801FF710->cur = q + 2;
            lbl_801FF710->cur += 0x14;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A834C(void) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9B;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A83C0(u16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9C;
            q = lbl_801FF710->cur;
            q[1] = arg0;
            q[0] = arg0 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg1;
            q[0] = (u32)arg1 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg2;
            q[0] = (u32)arg2 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[3] = arg3;
            q[2] = arg3 >> 8;
            q[1] = arg3 >> 16;
            q[0] = arg3 >> 24;
            lbl_801FF710->cur = q + 4;
            q = lbl_801FF710->cur;
            q[1] = arg4;
            q[0] = (u32)arg4 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg5;
            q[0] = (u32)arg5 >> 8;
            lbl_801FF710->cur = q + 2;
            *lbl_801FF710->cur++ = arg6 >> 16;
            *lbl_801FF710->cur++ = arg6 >> 8;
            *lbl_801FF710->cur++ = arg6;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800AA4D4(s32 arg0) {
    extern u32 lbl_801FF710;
    extern s32 fn_801623A4(s32, s32, s32);
    extern void fn_800A68D8(s32, s32);
    extern void fn_80163294(s32, s32, void *, s32);
    extern void fn_801628D4(s32, void *, s32, s32);
    extern void fn_80161F10(s32, void *, s32);
    extern char fn_800AA1E4[], fn_800B1104[];
    s32 b, a;
    if (lbl_801FF710 == 0) {
        a = fn_801623A4(0xB000, 0x28, 0xFF);
        b = fn_80007870(lbl_801A8760, 0x38);
        fn_800A68D8(b, arg0);
        fn_80163294(a, 0xE3, (void *)fn_800A6A30, b);
        fn_801628D4(a, (void *)fn_800AA1E4, 0x3C, 0xF7);
        fn_80161F10(a, (void *)fn_800B1104, 0);
    }
}

void fn_800AA594(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = arg2;
    }
}

void fn_800AA5AC(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = (s32) (M2C_FIELD(temp_r3, s32 *, 0) | arg2);
    }
}

void fn_800AA5CC(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = (s32) (M2C_FIELD(temp_r3, s32 *, 0) & arg2);
    }
}

void fn_800AA5EC(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s16 *, 8) = arg2;
        M2C_FIELD(temp_r3, s16 *, 0xA) = arg3;
    }
}

void fn_800AA608(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    extern void fn_80144F40(s32, s16 *);
    extern void fn_80144FA4(s32, s16 *);
    s16 v[4];
    s32 pad[2];
    s32 p = *(s32 *)(arg0 + 0x28);
    v[0] = arg1;
    v[1] = arg2;
    v[2] = arg3;
    v[3] = arg4;
    fn_80144FA4(p, v);
    fn_80144F40(p, v);
}

void fn_800AA658(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern void fn_80102CDC();
    extern void fn_8011DD9C(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DEB8(f32, f32, f32, f32, f32, f32);
    extern u8 lbl_801FAEA0[];
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    f32 sx, sy, x, y, w, h;
    u16 a = *(u16 *)(lbl_801FAEA0 + 4);
    u16 b = *(u16 *)(lbl_801FAEA0 + 6);
    u16 c = *(u16 *)(lbl_801FAEA0 + 0xE);
    u16 d = *(u16 *)(lbl_801FAEA0 + 0x10);
    sx = (f32)a / (f32)c;
    sy = (f32)b / (f32)d;
    x = (f32)arg0 * sx;
    y = (f32)arg2 * sy;
    w = (f32)arg1 * sx - x;
    h = (f32)arg3 * sy - y;
    if (lbl_801FAEA0[0x18] != 0) {
        fn_80102CDC();
        fn_8011DD9C(x, y, w, h, lbl_8020114C, lbl_80201160);
    } else {
        fn_8011DEB8(x, y, w, h, lbl_8020114C, lbl_80201160);
    }
}

extern void fn_800B1104(void);
extern s32 fn_800B3660(char *, s32, s32);
void fn_800AA7D4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern void fn_8011DF28(s32, s32, s32, s32);
    extern void fn_8011DFD8(s32 *, s32 *, s32 *, s32 *);
    extern s32 fn_800EC0A0(f32);
    extern u8 lbl_801FAEA0[];
    extern s32 lbl_801FF73C, lbl_801FF740, lbl_801FF744, lbl_801FF748;
    f32 sx, sy, y, x, w, h, w2, h2;
    s32 pad[2];
    if (arg1 == 0) {
        fn_8011DF28(lbl_801FF73C, lbl_801FF740, lbl_801FF744, lbl_801FF748);
        return;
    }
    sx = (f32)*(u16 *)(lbl_801FAEA0 + 4) / (f32)*(u16 *)(lbl_801FAEA0 + 0xE);
    sy = (f32)*(u16 *)(lbl_801FAEA0 + 6) / (f32)*(u16 *)(lbl_801FAEA0 + 0x10);
    x = (f32)arg0 * sx;
    w = (f32)arg1 * sx;
    y = (f32)arg2 * sy;
    h = (f32)arg3 * sy;
    w2 = w - x;
    h2 = h - y;
    fn_8011DFD8(&lbl_801FF73C, &lbl_801FF740, &lbl_801FF744, &lbl_801FF748);
    fn_8011DF28(fn_800EC0A0(x), fn_800EC0A0(y), fn_800EC0A0(w2), fn_800EC0A0(h2));
}

void fn_800AA97C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800AA9A8(u8 *arg0) {
    extern s32 fn_801434BC(s32);
    extern void fn_8016351C(void *, s32);
    extern void fn_8014366C();
    extern void fn_800AB444(s32);
    extern void fn_800AEC00(void *);
    extern void fn_800AB470(s32);
    s32 pad[2];
    if (!(**(u32 **)(arg0 + 0x2c) & 1) && fn_801434BC(*(s32 *)(arg0 + 0x28)) != 0) {
        fn_8016351C(arg0, 7);
        fn_8014366C();
        fn_800AB444(1);
        fn_800AEC00(arg0);
        fn_800AB470(-2);
    }
}

s32 fn_800AAA18(s32 arg0) {
    s32 a[5] = {0, 0, 0, 0x43000000, 0};
    s32 b[5] = {0, 0, 0, 0, 0};
    s32 c[16] = {0, 3, 0x280, 0x1E0, 0x280, 0x1E0, 0, 0, 0, 0, 0x3DCCCCCD, 0x47000000, 0, 0x43F00000, 0, 0x44200000};
    s32 *p;
    s32 *h = (s32 *)fn_801623A4(0x4000, 0, 0);
    fn_801631CC((s32)h, lbl_8020000B, fn_800B3660((char *)c, (s32)a, (s32)b));
    p = (s32 *)fn_80007870(lbl_801A8760, 0xC);
    p[0] = 0;
    p[1] = arg0;
    ((s16 *)p)[5] = 0;
    ((s16 *)p)[4] = 0;
    fn_80163294(h, 0xE0, fn_800AA97C, p);
    fn_80162AD4(h, fn_800AA9A8, 0x12);
    h[9] = 0;
    h[8] = 0x10000000;
    fn_80161F10(h, fn_800B1104, 0);
    return (s32)h;
}

typedef struct Pool800AA { u8 pad[0x64]; u8 *start; u8 *cur; s32 used; s32 count; } Pool800AA;
typedef struct Hdr800AA { u8 pad[0xC]; u8 *head; u8 **tail; } Hdr800AA;
typedef struct Ent800AA { u8 *next; s16 a; u8 b; u8 c; s16 d8; s16 dA; s16 dC; s16 dE; s16 d10; s16 d12; s32 d14; s32 d18; u8 d1C; u8 d1D; u8 d1E; u8 d1F; f32 f20; f32 f24; f32 f28; f32 f2C; } Ent800AA;

static inline u8 *Pool800AA_alloc(Pool800AA *p) {
    u8 *r = p->cur;
    u8 *n = r + 0x30;
    if ((u32)(n - p->start) > 0x40000) {
        return NULL;
    }
    p->cur = n;
    p->used = p->cur - p->start;
    p->count++;
    return r;
}

void fn_800AABD0(void) {
    extern s32 lbl_801FF704;
    extern s32 lbl_801FF708;
    lbl_801FF704 = 0;
    lbl_801FF708 = 0;
}

void fn_800AABE0(s32 arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF708;
    extern void fn_800077F8(void *, s32);
    lbl_801FF708 = 0;
    fn_800077F8(lbl_801A8760, arg0);
}

u8 *fn_800AAC14(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern Pool800AA lbl_801AEEC0;
    extern Hdr800AA *lbl_801FF708;
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    Ent800AA *e;
    Pool800AA *p = &lbl_801AEEC0;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    if (lbl_801FF708->tail != NULL) {
        e = (Ent800AA *)p->cur;
        if ((u32)((u8 *)e + 0x30 - p->start) > 0x40000) {
            e = NULL;
        } else {
            p->cur = (u8 *)e + 0x30;
            p->used = p->cur - p->start;
            p->count++;
        }
        *(Ent800AA **)lbl_801FF708->tail = e;
    } else {
        e = (Ent800AA *)p->cur;
        if ((u32)((u8 *)e + 0x30 - p->start) > 0x40000) {
            e = NULL;
        } else {
            p->cur = (u8 *)e + 0x30;
            p->used = p->cur - p->start;
            p->count++;
        }
        lbl_801FF708->head = (u8 *)e;
    }
    if (e != NULL) {
        lbl_801FF708->tail = (u8 **)e;
        e->next = NULL;
        e->a = 0;
        e->b = 0;
        if (arg0 == 0) {
            e->c = 0;
            e->dC = 0;
            e->dA = 0;
            e->d8 = 0;
            e->dE = 0;
            e->d12 = 0;
            e->d10 = 0;
            e->d14 = -1;
            e->d18 = 0;
            e->d1F = 0;
            e->d1E = 0;
            e->d1D = 0;
            e->f20 = lbl_80201160;
            e->f24 = lbl_8020114C;
            e->f28 = lbl_8020114C;
            e->f2C = lbl_8020114C;
        }
    }
    return (u8 *)e;
}

void fn_800AAD70(s16 arg0) {
    extern u8 *lbl_801FF704;
    extern u8 *fn_800AAC14();
    lbl_801FF704 = fn_800AAC14(0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0;
    }
}

void fn_800AADC8(s16 arg0) {
    extern u8 *lbl_801FF704;
    extern u8 *fn_800AAC14();
    lbl_801FF704 = fn_800AAC14(0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0x100;
    }
}

void fn_800AB0BC(void *arg0, u32 arg1) {
    typedef struct Ent { s32 a; s32 b; s32 c; s32 d; u8 e; u8 pad; u16 f; s32 g; } Ent;
    typedef struct Sub { s32 x0; s32 key; } Sub;
    typedef struct Obj { char pad[0x28]; s32 v28; Sub *sub; } Obj;
    typedef struct Cmd { s32 id; s32 flags; s32 key; s32 arg; } Cmd;
    typedef struct Blk { char pad[0x1C4]; Obj *objs[4]; Ent ents[1]; } Blk;
    extern void fn_80013B80();
    extern void fn_80013BC4();
    extern void fn_800A6224(s32, s32);
    extern void fn_800AAE20(s32);
    extern void fn_80118498(s32, s32);
    extern void fn_80118960();
    extern void fn_801189AC(s32, s32, s32, s32, u8);
    extern void fn_80118DA4(s32, s32, u8);
    extern void fn_801198DC(s32);
    extern void fn_8011C220(s32);
    extern void fn_8011CA18(s32, s32, s32);
    extern void fn_8011CA70(s32, s32, s32, s32, s32);
    extern void fn_8011DCDC(s32);
    extern void fn_8013D240(s32);
    extern int fn_80145108();
    extern Blk lbl_80196940;
    extern s32 lbl_801FF700;
    extern s32 lbl_801FF74C;
    Blk *b = &lbl_80196940;
    Ent *e;
    s32 temp_r26;
    Obj **var_r29;
    s32 i;
    Cmd *c;

    c = *(Cmd **)((u8 *)arg0 + 0x2c);
    if (arg1 == (u32)c->key) {
        var_r29 = b->objs;
        for (i = 0; i < 4; i++, var_r29++) {
            if (*var_r29 != NULL && (c->id == -1 || (*var_r29)->sub->key == c->id)) {
                fn_80013BC4();
                lbl_801FF74C = fn_80145108();
                temp_r26 = (*var_r29)->v28;
                fn_800AAE20(temp_r26);
                if (b->ents != NULL) {
                    fn_801198DC(0);
                    fn_80118960();
                    e = b->ents;
                    while (e->a != 0xFF) {
                        fn_80118498(e->a, e->b);
                        fn_801189AC(0, e->a, e->c, e->d, e->e);
                        if (e->b != 1) {
                            fn_80118DA4(e->a, e->g, (u8)e->f);
                        }
                        e++;
                    }
                }
                fn_8011DCDC(0);
                fn_800A6224(c->arg, temp_r26);
                fn_8013D240(-1);
                lbl_801FF700 &= ~0x90;
                if (lbl_801FF700 & 0x20) {
                    fn_8011CA70(0, 0, 1, 2, 3);
                    fn_8011CA18(0, 0, 0);
                    lbl_801FF700 &= ~0x20;
                }
                if (lbl_801FF700 & 0x40) {
                    fn_8011C220(0);
                    lbl_801FF700 &= ~0x40;
                }
                fn_80013B80();
                fn_800AAE20(lbl_801FF74C);
            }
        }
        c->flags |= 1;
    }
}

void fn_800AB268(void *arg0) {
    extern void fn_8016247C();
    u32 *q = *(u32 **)((u8 *)arg0 + 0x2C);
    u32 f = q[1];
    if (f & 1) {
        fn_8016247C();
    }
}

void fn_800AB298(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern u32 *lbl_801FF708;
    extern void fn_800AABE0();
    extern void fn_800AB0BC();
    extern void fn_80163294();
    extern void fn_80161F10();
    extern void fn_8016247C();
    s32 h;
    u32 *p;
    if (lbl_801FF708 == NULL && (h = fn_801623A4(0xB000, 0x28, 0xFF)) != 0) {
        p = (u32 *)fn_80007870(lbl_801A8760, 0x14);
        if (p != NULL) {
            p[0] = arg3;
            p[1] = 0;
            if (arg2 != 0U) {
                p[2] = arg2;
            } else {
                p[2] = 0;
            }
            p[4] = 0;
            p[3] = 0;
            lbl_801FF708 = p;
            fn_80163294(h, 0xE0, fn_800AABE0);
            fn_801628D4(h, fn_800AB0BC, arg0, arg1);
            fn_80161F10(h, fn_800AB268, 0);
            return;
        }
        fn_8016247C(h);
    }
}

void fn_800AB388(void) {
    extern s32 lbl_801FF708;
    lbl_801FF708 = 0;
}

void fn_800AB394(void) {
    extern char lbl_80196940[];
    extern s32 lbl_801FF70C;
    lbl_801FF70C = 0;
    *(s32 *)(lbl_80196940 + 0x1B4) = 0;
    *(s32 *)(lbl_80196940 + 0x1B8) = 0;
    *(s32 *)(lbl_80196940 + 0x1BC) = 0;
    *(s32 *)(lbl_80196940 + 0x1C0) = 0;
}

void fn_800AB3B8(s32 arg0) {
    extern char lbl_80196940[];
    extern char lbl_801A8760[];
    extern s32 lbl_801FF70C;
    void fn_800077F8(void *, s32);
    lbl_801FF70C = 0;
    *(s32 *)(lbl_80196940 + 0x1B4) = 0;
    *(s32 *)(lbl_80196940 + 0x1B8) = 0;
    *(s32 *)(lbl_80196940 + 0x1BC) = 0;
    *(s32 *)(lbl_80196940 + 0x1C0) = 0;
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800AB404(void) {
    extern s32 *lbl_801FF70C;
    if (lbl_801FF70C != NULL) {
        lbl_801FF70C[2] = 0;
        lbl_801FF70C[1] = 0;
        lbl_801FF70C[4] = 0;
        lbl_801FF70C[3] = 0;
        lbl_801FF70C[0] &= ~1;
    }
}

s32 fn_800AB444(s32 arg0) {
    extern s32 *lbl_801FF70C;
    if ((s32 *) lbl_801FF70C != NULL) {
        *lbl_801FF70C |= arg0;
        return *lbl_801FF70C;
    }
    return 0;
}

s32 fn_800AB470(s32 arg0) {
    extern s32 *lbl_801FF70C;
    if ((s32 *) lbl_801FF70C != NULL) {
        *lbl_801FF70C &= arg0;
        return *lbl_801FF70C;
    }
    return 0;
}

void fn_800AB744(u32 *arg0) {
    extern u32 *lbl_801FF70C;
    if (lbl_801FF70C != NULL && arg0 != NULL) {
        if (lbl_801FF70C[0] & 1) {
            if (lbl_801FF70C[3] != 0) {
                *(u32 *)lbl_801FF70C[4] = (u32)arg0;
                lbl_801FF70C[4] = (u32)arg0;
                return;
            }
            lbl_801FF70C[4] = (u32)arg0;
            lbl_801FF70C[3] = (u32)arg0;
            return;
        }
        if (lbl_801FF70C[1] != 0) {
            *(u32 *)lbl_801FF70C[2] = (u32)arg0;
            lbl_801FF70C[2] = (u32)arg0;
            return;
        }
        lbl_801FF70C[2] = (u32)arg0;
        lbl_801FF70C[1] = (u32)arg0;
    }
}

void fn_800AB7C4(f32 *p, f32 *q, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    extern void *fn_800AB49C(s32);
    extern u32 *lbl_801FF70C;
    u8 *r = (u8 *)fn_800AB49C(1);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(f32 *)(r + 0x14) = q[0];
        *(f32 *)(r + 0x18) = q[1];
        *(f32 *)(r + 0x1C) = q[2];
        *(s32 *)(r + 0x20) = arg2;
        *(s32 *)(r + 0x24) = arg3;
        r[7] = arg4;
        *(s16 *)(r + 4) = arg5 & 0xFFFFFCFF;
        if (lbl_801FF70C != NULL && r != NULL) {
            if (lbl_801FF70C[0] & 1) {
                if (lbl_801FF70C[3] != 0) {
                    *(u32 *)lbl_801FF70C[4] = (u32)r;
                    lbl_801FF70C[4] = (u32)r;
                    return;
                }
                lbl_801FF70C[4] = (u32)r;
                lbl_801FF70C[3] = (u32)r;
                return;
            }
            if (lbl_801FF70C[1] != 0) {
                *(u32 *)lbl_801FF70C[2] = (u32)r;
                lbl_801FF70C[2] = (u32)r;
                return;
            }
            lbl_801FF70C[2] = (u32)r;
            lbl_801FF70C[1] = (u32)r;
        }
    }
}

void fn_800ACF38(f32 *p, s32 arg1, s8 arg2, s8 arg3, s16 arg4, f32 a) {
    extern void *fn_800AB49C(s32);
    extern u32 *lbl_801FF70C;
    u8 *r = (u8 *)fn_800AB49C(6);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(s32 *)(r + 0x14) = arg1;
        *(f32 *)(r + 0x18) = a;
        r[0x1C] = arg2;
        r[7] = arg3;
        *(s16 *)(r + 4) = arg4;
        r[0x1D] = 0;
        *(s16 *)(r + 0x1E) = 0;
        if (lbl_801FF70C != NULL && r != NULL) {
            if (lbl_801FF70C[0] & 1) {
                if (lbl_801FF70C[3] != 0) {
                    *(u32 *)lbl_801FF70C[4] = (u32)r;
                    lbl_801FF70C[4] = (u32)r;
                    return;
                }
                lbl_801FF70C[4] = (u32)r;
                lbl_801FF70C[3] = (u32)r;
                return;
            }
            if (lbl_801FF70C[1] != 0) {
                *(u32 *)lbl_801FF70C[2] = (u32)r;
                lbl_801FF70C[2] = (u32)r;
                return;
            }
            lbl_801FF70C[2] = (u32)r;
            lbl_801FF70C[1] = (u32)r;
        }
    }
}

void fn_800AD4FC(u8 *arg0, s32 arg1, u8 arg2) {
    f32 *v = *(f32 **)(arg0 + 8);
    u32 *c = *(u32 **)(arg0 + 0xC);
    u32 i;
    if (arg2 != 1 && arg2 != 2 && arg2 != 6) {
        fn_800A497C(0, 0, 0, 0, 0);
    }
    fn_8011DC60((M2C_UNK *)arg1, 0);
    fn_801197CC(arg0[7], 5);
    fn_80119668(0xB0, 0, *(u16 *)(arg0 + 0x10));
    for (i = 0; i < *(u16 *)(arg0 + 0x10); i++) {
        f32 x = v[0];
        f32 y = v[1];
        f32 z = v[2];
        v += 3;
        GXWGFifoF.f32 = x;
        GXWGFifoF.f32 = y;
        GXWGFifoF.f32 = z;
        if (!(*(u16 *)(arg0 + 4) & 0x100)) {
            GXWGFifoF.u32 = *c++;
        } else {
            GXWGFifoF.u32 = (u32)c;
        }
        GXWGFifoF.f32 = lbl_8020114C;
        GXWGFifoF.f32 = lbl_8020114C;
    }
}

extern f32 lbl_802011A0, lbl_802011A4;
void fn_800AE160(u8 *arg0, void *arg1, u8 arg2) {
    void fn_800A497C(s32, s32, s32, s32, s32);
    void fn_80102F84(void *);
    void fn_800B0AD8(void *, f32, f32, f32);
    void fn_80102FE4(void *, void *, void *);
    void fn_8011DC60(void *, s32);
    void fn_80119668(s32, s32, s32);
    f32 n[12];
    f32 m[12];
    f32 f, step;
    u32 i;
    if (arg2 != 1 && arg2 != 2 && arg2 != 6) {
        fn_800A497C(0, 0, 0, 0, 0);
    }
    fn_80102F84(m);
    fn_800B0AD8(m, *(f32 *)(arg0 + 8), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    fn_80102FE4(arg1, m, m);
    fn_80102F84(n);
    n[3] = m[3];
    n[7] = m[7];
    n[11] = m[11];
    fn_8011DC60(n, 0);
    fn_801197CC(arg0[7], 5);
    step = lbl_802011A0 / (f32)arg0[0x1C];
    fn_80119668(0xB0, 0, arg0[0x1C] + 1);
    for (f = lbl_8020114C, i = 0; i < arg0[0x1C] + 1; i++) {
        f32 r = *(f32 *)(arg0 + 0x18);
        s32 j = (s32)f;
        s32 k = ((s32)(lbl_802011A4 * (f32)j) + 2) >> 2;
        GXWGFifoF.f32 = r * lbl_801FF46C[k & 0x3FFF];
        GXWGFifoF.f32 = r * lbl_801FF46C[(k + 0x1000) & 0x3FFF];
        GXWGFifoF.f32 = lbl_8020114C;
        GXWGFifoF.u32 = *(u32 *)(arg0 + 0x14);
        GXWGFifoF.f32 = lbl_8020114C;
        GXWGFifoF.f32 = lbl_8020114C;
        if (f >= lbl_802011A0) {
            f -= lbl_802011A0;
        }
        f += step;
    }
}

void fn_800AEB08(u32 arg0) {
    extern char lbl_801A8760[];
    extern char lbl_80196940[];
    extern u32 lbl_801FF70C;
    extern void fn_80161F10(s32, void *, s32);
    extern void fn_800AE6FC(void);
    extern void fn_800B1104(void);
    extern void fn_800AB3B8(void);
    char *b = lbl_80196940;
    s32 h;
    s32 *n;
    if (lbl_801FF70C == 0) {
        h = fn_801623A4(0xB000, 0x28, 0xFF);
        n = (s32 *)fn_80007870(lbl_801A8760, 0x14);
        n[0] = 0;
        n[2] = 0;
        n[1] = 0;
        n[4] = 0;
        n[3] = 0;
        lbl_801FF70C = (u32)n;
        fn_80163294((void *)h, 0xE2, (void *)fn_800AB3B8, n);
        if (arg0 != 0) {
            *(s32 *)(b + 0x1B4) = h;
            *(s32 *)(b + 0x1B8) = 0x14;
            *(s32 *)(b + 0x1BC) = 0x3C;
        } else {
            fn_801628D4(h, (void *)fn_800AE6FC, 0x14, 0xF7);
        }
        fn_80161F10(h, (void *)fn_800B1104, 0);
    }
}

void fn_800AEC00(char *arg0) {
    typedef struct { char pad[0x1B4]; u32 a; s32 b; s32 c; u32 d; } BlkEC;
    extern BlkEC lbl_80196940;
    extern s32 *lbl_801FF70C;
    extern void fn_800AAE20(u32);
    extern void fn_800AE6FC(u32, s32);
    extern unsigned long long fn_800EC534(unsigned long long, s32);
    BlkEC *p = &lbl_80196940;
    u32 *pd;
    s32 i;
    unsigned long long m;
    u32 t;
    if (p->a != 0) {
        pd = &p->d;
        m = *(unsigned long long *)(arg0 + 0x20);
        for (i = 0; m != 0; m = fn_800EC534(m, 1)) {
            if ((m & 1) != 0) {
                s32 f = lbl_801FF70C != 0 ? (*lbl_801FF70C & 1) : 0;
                if (f != 0) {
                    if (i == p->c && *pd != 0) {
                        t = fn_80145108();
                        fn_800AAE20(*pd);
                        fn_800AE6FC(p->a, 2);
                        fn_800AAE20(t);
                    }
                } else if (i == p->b) {
                    fn_800AE6FC(p->a, 2);
                    p->d = fn_80145108();
                }
            }
            i++;
        }
    }
}

void fn_800AED1C(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    extern char *fn_800AB49C(s32);
    extern void fn_800AB744(char *);
    char *p = fn_800AB49C(1);
    if (p != NULL) {
        *(f32 *)(p + 8) = arg1[0];
        *(f32 *)(p + 0xC) = arg1[1];
        *(f32 *)(p + 0x10) = arg1[2];
        *(f32 *)(p + 0x14) = arg2[0];
        *(f32 *)(p + 0x18) = arg2[1];
        *(f32 *)(p + 0x1C) = arg2[2];
        *(s32 *)(p + 0x20) = arg3;
        *(s32 *)(p + 0x24) = arg3;
        *(s8 *)(p + 7) = 6;
        *(s16 *)(p + 4) = 0x17;
        fn_800AB744(p);
    }
}

void fn_800B08DC(void *, u8, void *);
void fn_800AEDB8(void *arg0, void *arg1, f32 farg0) {
    extern void *fn_800AB49C(s32);
    f32 v[3];
    f32 sp2C[3], sp20[3], sp14[3];
    f32 *p;

    v[0] = ((f32 *)arg1)[3];
    v[1] = ((f32 *)arg1)[7];
    v[2] = ((f32 *)arg1)[11];
    fn_800B08DC(arg1, 0x78, sp2C);
    fn_800B08DC(arg1, 0x79, sp20);
    fn_800B08DC(arg1, 0x7A, sp14);
    fn_80103B7C(sp2C, sp2C, farg0);
    fn_80103B7C(sp20, sp20, farg0);
    fn_80103B7C(sp14, sp14, farg0);
    fn_80103B34(sp2C, v, sp2C);
    fn_80103B34(sp20, v, sp20);
    fn_80103B34(sp14, v, sp14);
    p = (f32 *)fn_800AB49C(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp2C[0]; p[6] = sp2C[1]; p[7] = sp2C[2];
        *(u32 *)(p + 8) = 0xFF0000FF;
        *(u32 *)(p + 9) = 0xFF000000;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        fn_800AB744((u32 *)p);
    }
    p = (f32 *)fn_800AB49C(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp20[0]; p[6] = sp20[1]; p[7] = sp20[2];
        *(u32 *)(p + 8) = 0xFF00FF;
        *(u32 *)(p + 9) = 0xFF0000;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        fn_800AB744((u32 *)p);
    }
    p = (f32 *)fn_800AB49C(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp14[0]; p[6] = sp14[1]; p[7] = sp14[2];
        *(u32 *)(p + 8) = 0xFFFF;
        *(u32 *)(p + 9) = 0xFF00;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        fn_800AB744((u32 *)p);
    }
}

void fn_800AEFC4(void *unused, f32 *pos, s32 arg, f32 r) {
    f32 a[3];
    f32 b[3];
    a[0] = pos[0] - r;
    a[1] = pos[1];
    a[2] = pos[2];
    b[0] = pos[0] + r;
    b[1] = pos[1];
    b[2] = pos[2];
    fn_800AB7C4(a, b, arg, arg, 6, 0x17);
    a[0] = pos[0];
    a[1] = pos[1] - r;
    b[0] = pos[0];
    b[1] = pos[1] + r;
    fn_800AB7C4(a, b, arg, arg, 6, 0x17);
    a[1] = pos[1];
    a[2] = pos[2] - r;
    b[1] = pos[1];
    b[2] = pos[2] + r;
    fn_800AB7C4(a, b, arg, arg, 6, 0x17);
}

void fn_800AF63C(s32 unused, f32 *p, s32 arg2, f32 a) {
    extern void *fn_800AB49C(s32);
    extern void fn_800AB744(u32 *);
    u8 *r = (u8 *)fn_800AB49C(6);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(s32 *)(r + 0x14) = arg2;
        *(f32 *)(r + 0x18) = a;
        r[0x1C] = 0x20;
        r[7] = 6;
        *(s16 *)(r + 4) = 0x17;
        r[0x1D] = 0;
        *(s16 *)(r + 0x1E) = 0;
        fn_800AB744((u32 *)r);
    }
}

void fn_800AF6D4(s32 unused, void *arg1, void *arg2, f32 a, f32 b) {
    extern void fn_800B083C(f32 *);
    extern void fn_80103888(void *, f32 *, f32 *);
    extern void fn_800AB8D0(void *, void *, s32, s32, s32);
    Vec3_ v[4];
    u32 i;
    for (i = 0; i < 4; i++) {
        fn_800B083C((f32 *)&v[i]);
    }
    ((f32 *)v)[5] = a;
    ((f32 *)v)[7] = b;
    for (i = 0; i < 4; i++) {
        fn_80103888(arg1, (f32 *)&v[i], (f32 *)&v[i]);
    }
    fn_800AB8D0(v, arg2, 4, 6, 0x300);
}

extern void fn_800B083C(f32 *);
extern void fn_80103888(void *, f32 *, f32 *);
extern void fn_800AB744(u32 *);
extern void fn_800AC108(void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void fn_800AB8D0(void *, void *, s32, s32, s32);
extern void *fn_800AB49C(s32);
void fn_800AF7A8(s32 unused, void *arg1, void *arg2, f32 a, f32 b) {
    extern void fn_800B083C(f32 *);
    extern void fn_80103888(void *, f32 *, f32 *);
    extern void fn_800AC108(void *, void *, s32, s32, s32, s32, s32, s32, s32);
    Vec3_ v[3];
    u32 i;
    s32 k = 0x300;
    for (i = 0; i < 3; i++) {
        fn_800B083C((f32 *)&v[i]);
    }
    ((f32 *)v)[5] = a;
    ((f32 *)v)[7] = b;
    for (i = 0; i < 3; i++) {
        fn_80103888(arg1, (f32 *)&v[i], (f32 *)&v[i]);
    }
    fn_800AC108(v, arg2, 0, 0, 0, 3, 0, 0, k);
}

extern f32 lbl_802011A0;
extern f32 lbl_802011A4;
extern f64 lbl_802011A8;
extern f32 lbl_802011B0;
extern void fn_800AC820(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void fn_800AF878(s32 a0, void *a1, s32 a2, s32 a3, f32 off) {
    f32 mtx[14];
    V3 v[18];
    s32 list[18];
    f32 ang;
    f32 *w;
    s32 i;
    list[0] = a2;
    for (i = 1; i < 18; i++) list[i] = a3;
    fn_800B083C((f32 *)v);
    ang = lbl_8020114C;
    w = (f32 *)v;
    for (i = 0; i < 17; i++) {
        f32 y = lbl_8020114C;
        s32 k = ((s32)(lbl_802011A4 * (f32)(s32)ang) + 2) >> 2;
        w[3] = lbl_802011A8 * lbl_801FF46C[k & 0x3FFF];
        w[4] = y;
        w[5] = lbl_802011A8 * lbl_801FF46C[(k + 0x1000) & 0x3FFF];
        if (ang >= lbl_802011A0) ang -= lbl_802011A0;
        ang += lbl_802011B0;
        w += 3;
    }
    fn_80102FB0(a1, mtx);
    mtx[7] += off;
    for (i = 0; i < 18; i++) fn_80103888(mtx, (f32 *)&v[i], (f32 *)&v[i]);
    fn_800AC820(v, list, 0, 0, 0, 18, 0, 0, 0x216);
    for (i = 0; i < 16; i++) fn_800AB7C4((f32 *)v, (f32 *)&v[i + 1], a3, a3, 6, 0x17);
}

void fn_800AFAA4(s32 arg0) {
    extern s32 lbl_801FF714;
    lbl_801FF714 = (lbl_801FF714 & 0x3F & ~0xFFFFFFC0) | (arg0 & 0xFFFFFFC0);
}

void fn_800AFAB8(s32 arg0) {
    extern s32 lbl_801FF714;
    extern u8 *lbl_801FF718;
    extern void *lbl_801FF71C;
    extern s32 lbl_801FF720;
    extern s32 lbl_801FF724;
    extern u16 fn_800F919C();
    extern void fn_800F9280(void *, void *);
    extern s32 fn_800F9B44(void *);
    void *var_r30;

    fn_800AFCE0();
    if (!(lbl_801FF714 & 0x30)) {
        lbl_801FF714 &= 0xFFFFFFF0;
        lbl_801FF714 |= arg0;
        if (arg0 != 0) {
            if (fn_800F919C() == 1) {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x90EE4);
                var_r30 = (void *)fn_80007870(lbl_801A8760, 0x4D000);
            } else {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x10120);
                var_r30 = (void *)fn_80007870(lbl_801A8760, 0x3000);
            }
            if ((lbl_801FF718 != NULL) && (var_r30 != NULL)) {
                fn_800F9280(lbl_801FF718, var_r30);
                lbl_801FF724 = ((s32) *(u16 *)(lbl_801FF718 + 0x10) / 2) * *(u16 *)(lbl_801FF718 + 0x12);
                lbl_801FF720 = lbl_801FF724 << 8;
                lbl_801FF71C = (void *)fn_80007870(lbl_801A8760, lbl_801FF720);
                if (lbl_801FF71C == NULL) {
                    fn_800077F8(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                } else {
                    lbl_801FF714 |= 0x20;
                }
            }
            if (var_r30 == NULL) {
                if (lbl_801FF718 != NULL) {
                    fn_800077F8(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                }
            } else {
                fn_800077F8(lbl_801A8760, (s32)var_r30);
            }
        } else {
            lbl_801FF71C = NULL;
            if (fn_800F919C() == 1) {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x120F00);
            } else {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x20120);
            }
            if (lbl_801FF718 != NULL) {
                if (fn_800F9B44(lbl_801FF718) == 0) {
                    fn_800077F8(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                    return;
                }
                lbl_801FF714 |= 0x10;
            }
        }
    }
}

void fn_800AFCDC(void) {

}

s32 fn_800AFCE0(void) {
    extern void fn_800077F8(void *, void *);
    extern char lbl_801A8760[];
    extern s32 lbl_801FF714;
    extern void *lbl_801FF718;
    extern void *lbl_801FF71C;
    if (!(lbl_801FF714 & 0x100)) {
        if (lbl_801FF718 != NULL) {
            fn_800077F8(lbl_801A8760, lbl_801FF718);
            lbl_801FF718 = NULL;
        }
        if (lbl_801FF71C != NULL) {
            fn_800077F8(lbl_801A8760, lbl_801FF71C);
            lbl_801FF71C = NULL;
        }
        lbl_801FF714 &= 0xFFFFFFCF;
        return 0;
    }
    return 1;
}

extern void fn_800A537C(s32);
extern void fn_80118E40(s32, s32, s32, s32, s32, s32);
extern void fn_80119110(s32);
extern void fn_8011AF54(void *, s32, u16, u16, u16, s32, s32, s32);
extern void fn_8011B210(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void fn_8011B554(void *, s32);
extern void fn_8011CBE4(s32, s32, s32, s32);
extern void fn_8011CDC0(s32);
extern void fn_8011DD18(void *, s32, s32);
extern u8 *lbl_801FF718;
void fn_800AFD60(s32 arg0, s32 arg1) {
    u8 sp40[0x20];
    u8 sp10[0x30];

    if (lbl_801FF718 != NULL) {
        fn_80119110(1);
        fn_80102F84(&sp10);
        fn_8011DD18(&sp10, 0x1E, 1);
        fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
        fn_8011AF54(&sp40, arg0, *(u16 *)(lbl_801FF718 + 0x10), *(u16 *)(lbl_801FF718 + 0x12), *(u16 *)(lbl_801FF718 + 0x18), 0, 0, 0);
        fn_8011B210(&sp40, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
        fn_8011B554(&sp40, 0);
        fn_8011CDC0(1);
        fn_8011CBE4(0, 0, 0, 4);
        fn_800A537C(arg1);
        return;
    }
    fn_80119110(0);
    fn_8011CDC0(1);
    fn_8011CBE4(0, 0xFF, 0xFF, 4);
    fn_800A537C(0xF);
}

extern u32 lbl_801FF728;
void fn_800AFE8C(u32 arg0, s32 arg1) {
    u8 sp40[0x20];
    u8 sp10[0x30];

    if (lbl_801FF728 != arg0) {
        lbl_801FF728 = arg0;
        if (lbl_801FF718 != NULL) {
            fn_80119110(1);
            fn_80102F84(&sp10);
            fn_8011DD18(&sp10, 0x1E, 1);
            fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
            fn_8011AF54(&sp40, arg0, *(u16 *)(lbl_801FF718 + 0x1E), *(u16 *)(lbl_801FF718 + 0x20), *(u16 *)(lbl_801FF718 + 0x18), 0, 0, 0);
            fn_8011B210(&sp40, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            fn_8011B554(&sp40, 0);
            fn_8011CDC0(1);
            fn_8011CBE4(0, 0, 0, 4);
            fn_800A537C(arg1);
            return;
        }
        fn_80119110(0);
        fn_8011CDC0(1);
        fn_8011CBE4(0, 0xFF, 0xFF, 4);
        fn_800A537C(0xF);
    }
}

void fn_800B083C(f32 *v) {
    extern f32 lbl_802011B8;
    f32 z = lbl_802011B8;
    v[2] = z;
    v[1] = z;
    v[0] = z;
}

void fn_800B0850(f32 *v) {
    extern f32 lbl_802011B8;
    f32 z = lbl_802011B8;
    v[3] = z;
    v[2] = z;
    v[1] = z;
    v[0] = z;
}

void fn_800B0868(f32 *v) {
    extern f32 lbl_802011B8;
    extern f32 lbl_802011BC;
    f32 z = lbl_802011B8;
    v[3] = z;
    v[2] = z;
    v[1] = z;
    v[0] = lbl_802011BC;
}

void fn_800B0884(f32 *v) {
    extern f32 lbl_802011B8;
    extern f32 lbl_802011BC;
    f32 z = lbl_802011B8;
    v[3] = z;
    v[2] = z;
    v[0] = z;
    v[1] = lbl_802011BC;
}

void fn_800B08A0(f32 *p) {
    extern f32 lbl_802011B8;
    extern f32 lbl_802011BC;
    f32 v = lbl_802011BC;
    p[10] = v;
    p[5] = v;
    p[0] = v;
    v = lbl_802011B8;
    p[11] = v;
    p[9] = v;
    p[8] = v;
    p[7] = v;
    p[6] = v;
    p[4] = v;
    p[3] = v;
    p[2] = v;
    p[1] = v;
}

void fn_800B08DC(void *arg0, u8 arg1, void *arg2) {
    switch ((s32) arg1) {                           /* irregular */
    case 0x78:
    case 0x58:
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x10);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x20);
        return;
    case 0x79:
    case 0x59:
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 4);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x14);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x24);
        return;
    case 0x7A:
    case 0x5A:
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 8);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x18);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x28);
        return;
    }
}

void fn_800B0974(f32 *arg0, f32 *arg1, f32 lo, f32 hi) {
    if (arg0[0] < lo) {
        arg1[0] = lo;
    }
    if (arg0[1] < lo) {
        arg1[1] = lo;
    }
    if (arg0[2] < lo) {
        arg1[2] = lo;
    }
    if (arg0[0] > hi) {
        arg1[0] = hi;
    }
    if (arg0[1] > hi) {
        arg1[1] = hi;
    }
    if (arg0[2] > hi) {
        arg1[2] = hi;
    }
}

void fn_800B09D8(f32 *arg0, f32 *arg1, f32 lo, f32 hi) {
    if (arg0[1] < lo) {
        arg1[1] = lo;
    }
    if (arg0[2] < lo) {
        arg1[2] = lo;
    }
    if (arg0[1] > hi) {
        arg1[1] = hi;
    }
    if (arg0[2] > hi) {
        arg1[2] = hi;
    }
}

void fn_800B0A1C(void *arg0, s32 arg1, void *arg2) {
    f32 fn_800B0B30(s32, f32);
    M2C_FIELD(arg2, f32 *, 0) = fn_800B0B30(arg1, M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg2, f32 *, 4) = fn_800B0B30(arg1, M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(arg2, f32 *, 8) = fn_800B0B30(arg1, M2C_FIELD(arg0, f32 *, 8));
}

#pragma dont_inline on
void fn_800B0A8C(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
}

void fn_800B0AA8(f32 *arg0) {
    extern f32 lbl_802011B8;
    f32 z = lbl_802011B8;
    arg0[0xB] = z;
    arg0[7] = z;
    arg0[3] = z;
}
#pragma dont_inline reset

void fn_800B0ABC(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg1, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 8);
}

void fn_800B0AD8(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0xC) = farg0;
    M2C_FIELD(arg0, f32 *, 0x1C) = farg1;
    M2C_FIELD(arg0, f32 *, 0x2C) = farg2;
}

void fn_800B0AE8(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
}

void fn_800B0B04(void *arg0, void *arg1) {
    extern char lbl_801973C0[];
    void fn_80102FE4(void *, void *, void *);
    fn_80102FE4(arg0, lbl_801973C0, arg1);
}

f32 fn_800B0B30(u32 arg0, f32 farg0) {
    extern f32 lbl_801973F0[][2];
    u32 i;
    f32 res;
    f64 tmp;
    if (arg0 != 0U) {
        i = arg0 - 1;
        if (i > 7U) {
            i = 7;
        }
        res = (f32) (s32) (farg0 * lbl_801973F0[i][0]) * lbl_801973F0[i][1];
    } else {
        res = (f32) (s32) farg0;
    }
    return res;
}

void fn_800B0BC8(f32 *out, void *a, f32 *v) {
    extern f32 lbl_802011B8;
    void fn_80103888(void *, f32 *, f32 *);
    f32 zero = lbl_802011B8;
    f32 z, x, y;
    y = v[1];
    *(u32 *)&y &= 0x7FFFFFFF;
    x = v[0];
    *(u32 *)&x &= 0x7FFFFFFF;
    z = v[2];
    *(u32 *)&z &= 0x7FFFFFFF;
    if (zero == z + (x + y)) {
        out[0] = zero;
        out[1] = zero;
        out[2] = zero;
        return;
    }
    fn_80103888(a, v, out);
}

void fn_800B0C64(f32 *out, f32 *m, f32 *v) {
    extern f32 lbl_802011B8;
    void fn_80103888(void *, f32 *, f32 *);
    f32 t[16];
    f32 y = v[1];
    f32 x, z;
    *(u32 *)&y &= 0x7FFFFFFF;
    x = v[0];
    *(u32 *)&x &= 0x7FFFFFFF;
    z = v[2];
    *(u32 *)&z &= 0x7FFFFFFF;
    if (lbl_802011B8 == z + (x + y)) {
        out[0] = lbl_802011B8;
        out[1] = lbl_802011B8;
        out[2] = lbl_802011B8;
        return;
    }
    t[0] = m[0]; t[4] = m[4]; t[8] = m[8];
    t[1] = m[1]; t[5] = m[5]; t[9] = m[9];
    t[2] = m[2]; t[6] = m[6]; t[10] = m[10];
    t[11] = lbl_802011B8; t[7] = lbl_802011B8; t[3] = lbl_802011B8;
    fn_80103888(t, v, out);
}

s32 fn_800B0D54(f32 *arg0, f32 *arg1, u8 arg2) {
    extern f32 fn_80103BF4(void *);
    extern f32 lbl_802011BC;
    f32 *y = arg1 + 1;
    f32 *z = arg1 + 2;
    f32 len, inv;

    len = fabs_bits(arg1[0]) + fabs_bits(arg1[1]) + fabs_bits(arg1[2]);
    if (len != lbl_802011B8) {
        len = fn_80103BF4(arg1);
        if (lbl_802011B8 != len) {
            inv = lbl_802011BC / len;
            arg0[0] = arg1[0] * inv;
            arg0[1] = *y * inv;
            arg0[2] = *z * inv;
        }
        return 1;
    }
    switch (arg2) {
    case 0x78:
    case 0x58:
        arg0[0] = lbl_802011BC;
        arg0[1] = arg0[2] = lbl_802011B8;
        break;
    case 0x79:
    case 0x59:
        arg0[1] = lbl_802011BC;
        arg0[0] = arg0[2] = lbl_802011B8;
        break;
    case 0x7A:
    case 0x5A:
        arg0[2] = lbl_802011BC;
        arg0[0] = arg0[1] = lbl_802011B8;
        break;
    }
    return 0;
}

f32 fn_800B0ED0(void *arg0) {
    extern f32 lbl_802011C8;
    return lbl_802011C8 * (f32) fn_80006854(M2C_FIELD(arg0, f32 *, 0), -M2C_FIELD(arg0, f32 *, 8));
}

void fn_800B0F20(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_802011C8;
    f32 y = arg1[1];
    arg0[1] = lbl_802011C8 * (f32) fn_80006854(arg1[2], y);
    arg0[0] = lbl_802011C8 * (f32) fn_80006854(arg1[0], fsqrt_802011B8(y * y + arg1[2] * arg1[2]));
    arg0[2] = lbl_802011B8;
    arg0[3] = arg1[3];
}

extern f32 lbl_802011E0;
extern f32 lbl_802011E4;
void fn_800B1038(f32 *out, f32 *in) {
    extern f32 *lbl_801FF46C;
    extern f32 lbl_802011E0;
    extern f32 lbl_802011E4;
    f32 *tbl = lbl_801FF46C;
    f32 y;
    f32 pad[2];
    s32 a = ((s32)(lbl_802011E0 * in[0]) + 2) >> 2;
    s32 b = ((s32)(lbl_802011E0 * in[1]) + 2) >> 2;
    f32 c = tbl[(a + 0x1000) & 0x3FFF];
    f32 d = tbl[a & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = c;
    y = in[1];
    *(u32 *)&y &= 0x7FFFFFFF;
    if (y > lbl_802011E4) {
        out[1] = e * d;
    } else {
        out[1] = e * -d;
    }
    out[2] = f * c;
    out[3] = in[3];
}

#pragma dont_inline on
s32 fn_800B10FC(s32 arg0) {
    return arg0 + 0x44;
}
#pragma dont_inline reset

void fn_800B1104(void) {

}

void fn_800B1108(u8 *p) {
    extern u8 lbl_80200009;
    extern u8 lbl_8020000A;
    u8 t = p[6];
    if (t == lbl_80200009) {
        void *q = *(void **)(p + 0x28);
        if (q != 0) {
            fn_8014B2F0(q);
        }
    } else if (t == lbl_8020000A) {
        void *q = *(void **)(p + 0x28);
        if (q != 0) {
            fn_8014097C(q);
        }
    }
}

void fn_800B116C(void) {
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF75C;
    extern s32 lbl_801FF760;
    extern s32 lbl_801FF764;
    extern s32 lbl_801FF768;
    lbl_801FF760 = 0;
    lbl_801FF75C = 0;
    lbl_801FF758 = 0;
    lbl_801FF764 = 0;
    lbl_801FF768 = 0;
}

s32 fn_800B1188(s32 arg0) {
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF75C;
    extern s32 lbl_801FF760;
    extern s32 lbl_801FF764;
    switch (arg0) {
    default:
        return lbl_801FF758;
    case 1:
        return lbl_801FF75C;
    case 2:
        return lbl_801FF760;
    case 3:
        return lbl_801FF764;
    }
}

extern s32 lbl_801FF758;
extern s32 lbl_801FF75C;
extern s32 lbl_801FF760;
extern s32 lbl_801FF764;
extern void *lbl_801FF768;
extern s32 *lbl_801FFFEC;
void *fn_800B11CC(Node800B *arg0, u32 arg1, s32 arg2) {
    extern s32 lbl_801FF758;
    extern s32 lbl_801FF764;
    extern void *lbl_801FF768;
    if (arg0 == NULL || lbl_801FF768 != NULL) {
        return lbl_801FF768;
    }
    if (lbl_801FF768 == NULL && (u32)lbl_801FF758 == arg1) {
        lbl_801FF768 = arg0;
        return arg0;
    }
    lbl_801FF758 += 1;
    if ((arg0 = (arg0 == NULL) ? NULL : arg0->child) != NULL) {
        lbl_801FF764 += 1;
        while (arg0 != NULL) {
            fn_800B11CC(arg0, arg1, arg2);
            arg0 = (arg0 == NULL) ? NULL : arg0->next;
        }
        lbl_801FF764 -= 1;
    }
    return lbl_801FF768;
}

s32 fn_800B1598(u8 arg0) {
    extern s32 *lbl_801FFFEC;
    s32 n = 0;
    s32 v;
    while ((v = lbl_801FFFEC[arg0]) != 0) {
        fn_8016247C(v);
        n++;
    }
    return n;
}

s32 fn_800B15EC(s32 arg0) {
    extern void fn_8016247C();
    extern s32 fn_8016317C(s32);
    s32 n = 0;
    while (fn_8016317C(arg0) != 0) {
        fn_8016247C();
        n++;
    }
    return n;
}

void fn_800B1640(s32 arg0, s32 *arg1, u32 arg2) {
    extern void fn_800EF078(s32, void *);
    extern char lbl_801FED08;
    s32 *p = arg1;
    u8 first = 0;
    u8 i = 0;
    u8 bit = 1;
    u8 sh = 1;
    for (; i < 0x20; p++, i++) {
        if (arg2 & bit) {
            if (first) {
                fn_800EF078(arg0, &lbl_801FED08);
            }
            fn_800EF078(arg0, (void *)*p);
            first = 1;
        }
        bit <<= sh;
    }
}

void fn_800B16DC(s32 *p, s32 arg1, s16 arg2, s16 arg3) {
    extern f32 lbl_802011B8;
    f32 f;
    *(s16 *)((char *)p + 8) = arg2;
    *(s16 *)((char *)p + 0xA) = arg3;
    p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[8] = 0; p[7] = 0;
    p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0; p[14] = 0;
    p[15] = 0; p[16] = 0; p[17] = 0; p[18] = 0; p[19] = 0; p[20] = 0;
    p[21] = 0; p[22] = 0; p[23] = 0; p[24] = 0; p[25] = 0; p[26] = 0;
    p[27] = 0; p[28] = 0;
    f = lbl_802011B8;
    ((f32 *)p)[29] = f;
    ((f32 *)p)[30] = f;
    ((f32 *)p)[31] = f;
    ((f32 *)p)[32] = f;
    p[33] = 0; p[34] = 0; p[35] = 0; p[36] = 0;
    p[37] = 0; p[38] = 0; p[39] = 0; p[40] = 0;
    p[41] = arg1;
}

s32 fn_800B178C(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = lbl_801A8C34[8];
    if (flags & 8) {
        *arg0 -= arg1;
        if (arg2 != 0 && *arg0 < 0) {
            *arg0 = arg2 - 1;
        }
        return 1;
    }
    if (flags & 4) {
        *arg0 += arg1;
        if (arg2 != 0 && *arg0 >= arg2) {
            *arg0 = 0;
        }
        return 1;
    }
    return 0;
}

s32 fn_800B1810(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = lbl_801A8C34[8];
    if (flags & 1) {
        *arg0 -= arg1;
        if (arg2 != 0 && *arg0 < 0) {
            *arg0 = 0;
        }
        return 1;
    }
    if (flags & 2) {
        *arg0 += arg1;
        if (arg2 != 0 && *arg0 >= arg2) {
            *arg0 = arg2 - 1;
        }
        return 1;
    }
    return 0;
}

s32 fn_800B1894(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = lbl_801A8C34[8];
    if (flags & 1) {
        *arg0 -= arg1;
        if (arg2 != 0 && *arg0 < 0) {
            *arg0 = arg2 - 1;
        }
        return 1;
    }
    if (flags & 2) {
        *arg0 += arg1;
        if (arg2 != 0 && *arg0 >= arg2) {
            *arg0 = 0;
        }
        return 1;
    }
    return 0;
}

s32 fn_800B1918(f32 *p, f32 a, f32 b) {
    extern f32 lbl_802011B8;
    u32 f = lbl_801A8C34[8];
    if (f & 1) {
        *p -= a;
        if (b != lbl_802011B8 && *p < lbl_802011B8) {
            *p = lbl_802011B8;
        }
        return 1;
    }
    if (f & 2) {
        *p += a;
        if (b != lbl_802011B8 && *p > b) {
            *p = b;
        }
        return 1;
    }
    return 0;
}

s32 fn_800B199C(u32 *p, u32 m, u32 v) {
    if (lbl_801A8C34[10] & m) {
        *p |= v;
        return 1;
    }
    return 0;
}

s32 fn_800B19CC(u32 *p, u32 m, u32 v) {
    if (lbl_801A8C34[10] & m) {
        *p &= ~v;
        return 1;
    }
    return 0;
}

s32 fn_800B19FC(u32 *p, u32 m, u32 v) {
    if (lbl_801A8C34[10] & m) {
        *p ^= v;
        return 1;
    }
    return 0;
}

typedef void (*Fn)(void);
s32 fn_800B1A2C(u8 *arg0) {
    if (*(Fn *)(arg0 + 0xA4) != NULL) {
        (*(Fn *)(arg0 + 0xA4))();
        return 1;
    }
    return 0;
}

void fn_800B1A68(s16 arg0, u16 arg1) {
    extern LblObj *lbl_801FF76C;
    if (lbl_801FF76C != NULL) {
        if (arg1 & 0x400) {
            lbl_801FF76C->flags = arg1 & ~0x400;
        } else {
            lbl_801FF76C->flags = arg1 | 0x400;
        }
        lbl_801FF76C->unkA = 0;
        lbl_801FF76C->unkC = arg0;
        fn_800A67E8(-5);
    }
}

void fn_800B1ACC(s16 arg0) {
    extern void *lbl_801FF76C;
    if ((void *) lbl_801FF76C != NULL) {
        M2C_FIELD(lbl_801FF76C, s16 *, 0xE) = arg0;
    }
}

void fn_800B1AE0(u32 arg0, f32 farg0, f32 farg1) {
    extern LblObj *lbl_801FF76C;
    LblEnt *q;
    if (lbl_801FF76C != NULL && arg0 < 4U && !(lbl_801FF76C->flags & 0x800)) {
        lbl_801FF76C->unk4 &= ~(1 << arg0);
        lbl_801FF76C->e[arg0].v2 = farg0;
        lbl_801FF76C->e[arg0].v0 = farg1;
        q = &lbl_801FF76C->e[arg0];
        q->v1 = (q->v2 - q->v3) / q->v0;
        lbl_801FF76C->unkA &= ~(1 << arg0);
    }
}

void fn_800B1B6C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    extern LblObj *lbl_801FF76C;
    LblEnt *q;
    if (lbl_801FF76C != NULL && arg0 < 4U && !(lbl_801FF76C->flags & 0x800)) {
        lbl_801FF76C->unk4 &= ~(1 << arg0);
        lbl_801FF76C->e[arg0].v3 = farg0;
        lbl_801FF76C->e[arg0].v2 = farg1;
        lbl_801FF76C->e[arg0].v0 = farg2;
        q = &lbl_801FF76C->e[arg0];
        q->v1 = (q->v2 - q->v3) / q->v0;
        lbl_801FF76C->unkA &= ~(1 << arg0);
    }
}

void fn_800B1C04(s8 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(s8 *)(p + 0xB) = arg0;
    }
}

void fn_800B1C18(s16 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(s16 *)(p + 6) = arg0;
    }
}

void fn_800B1C2C(s32 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(u16 *)(p + 6) |= arg0;
    }
}

void fn_800B1C48(s32 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        *(u16 *)(p + 6) &= arg0;
    }
}

s32 fn_800B1C64(u16 arg0) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        return *(u16 *)(p + 6) & arg0;
    }
    return 0;
}

u8 fn_800B1C88(void) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        return *(u8 *)(p + 0xA);
    }
    return 0;
}

extern u8 *lbl_801FF76C;
void fn_800083A0();
u16 fn_800B1CA4(void) {
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        return *(u16 *)(p + 0xE);
    }
    return 0;
}

extern u8 *lbl_801FF76C;
void fn_800083A0(void);
void fn_800B1CC0(void) {
    extern u8 *lbl_801FF76C;
    u8 *p = lbl_801FF76C;
    if (p != NULL) {
        fn_800083A0();
    }
}

void fn_800B2094(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) M2C_FIELD(arg1, f32 *, 8);
}

void fn_800B20B0(s32 arg0, s32 arg1) {
    extern void fn_80042B80(s32, f32, f32);
    extern void fn_80042D08(s32, void *, f32, f32, f32);
    extern void fn_80042DA8(s32, f32, f32);
    extern f32 lbl_802011B8;
    extern f64 lbl_802011D0;
    s32 obj = arg0;
#define B ((Blk_801A8C74 *)lbl_801A8C74)

    if (arg1 & 1) {
        if (!(B->f24 & 0x10)) {
            fn_80042B80(obj, B->f4, B->f8);
        } else {
            fn_80042DA8(obj, lbl_802011D0 * B->f4, lbl_802011D0 * B->f8);
        }
        if (!(arg1 & 0x10)) {
            f32 t = B->f18 + B->f58;
            fn_80042D08(obj, B, lbl_802011B8, (t - B->f14) - B->f54, t);
        }
    } else {
        if (!(B->f24 & 0x10)) {
            fn_80042B80(obj, B->fC, B->f10);
        } else {
            fn_80042DA8(obj, lbl_802011D0 * B->fC, lbl_802011D0 * B->f10);
        }
        if (!(arg1 & 0x10)) {
            f32 t = B->f18 + B->f58;
            fn_80042D08(obj, B, lbl_802011B8, (t - B->f14) - B->f54, t);
        }
    }
#undef B
}

void fn_800B2EB4(BufState *s) {
    s->data = 0;
    s->count = 0;
    s->flags = 0;
    s->rem = 0;
    s->pos = 0;
    s->hi = 0;
    s->lo = 0xFFFF;
}

void fn_800B2EE0(BufState *s, s32 size, u32 flags, s32 alloc) {
    if (alloc != 0) {
        s->data = (u32 *)fn_80007870(lbl_801A8760, size + 4);
        s->count = size / 4;
    }
    s->flags = flags;
    s->rem = 0;
    s->pos = 0;
    s->hi = 0;
    s->lo = 0xFFFF;
}

void fn_800B2F68(s32 *arg0, s32 arg1) {
    *arg0 &= arg1;
}

s32 fn_800B2F78(RunBuf *buf, u16 val) {
    s32 ret;
    if (!(buf->flags & 0x80000000)) {
        if (!(buf->flags & 2)) {
            if (val & 0x3A7F) {
                buf->flags |= 0x80000000;
            }
        } else {
            buf->flags |= 0x80000000;
        }
        buf->value = val;
        buf->count = 0;
        buf->total = 1;
        buf->pos = 0;
        return 0;
    }
    if (buf->pos >= buf->size) {
        if (buf->flags & 1) {
            buf->flags |= 0x40000000;
            buf->pos = 0;
            ret = 1;
        } else {
            buf->data[buf->size] = 0xFFFF;
            buf->count = 0;
            buf->value = 0xFFFF;
            buf->flags |= 0x20000000;
            return -1;
        }
    } else {
        ret = 0;
    }
    if (val == buf->value) {
        if (buf->count < 0xFFFF) {
            buf->count++;
        } else {
            if (buf->flags & 0x40000000) {
                buf->total -= (buf->data[buf->pos] >> 16) + 1;
            }
            buf->data[buf->pos] = (buf->count << 16) | val;
            buf->count = 0;
            buf->pos++;
        }
    } else {
        if (buf->flags & 0x40000000) {
            buf->total -= (buf->data[buf->pos] >> 16) + 1;
        }
        buf->data[buf->pos] = (buf->count << 16) + buf->value;
        buf->count = 0;
        buf->pos++;
        buf->value = val;
    }
    buf->total++;
    return ret;
}

s32 fn_800B313C(BufState *s) {
    if (s->flags & 0x20000000) {
        return s->rem;
    }
    if (s->pos < s->count) {
        if (s->flags & 0x40000000) {
            s->rem -= (s->data[s->pos] >> 16) + 1;
        }
        s->data[s->pos] = (s->hi << 16) + s->lo;
        s->pos++;
        if (s->flags & 0x40000000) {
            s->rem -= (s->data[s->pos] >> 16) + 1;
        }
    }
    s->data[s->pos] = 0xFFFF;
    s->hi = 0;
    s->lo = 0xFFFF;
    s->flags |= 0x20000000;
    return s->rem;
}

s32 fn_800B321C(void *arg0, s32 arg1) {
    if (!(M2C_FIELD(arg0, s32 *, 0) & 0x40000000)) {
        if (arg1 == 1) {
            return (s32) (M2C_FIELD(arg0, s32 *, 0x14) * 0x64) / (s32) M2C_FIELD(arg0, s32 *, 0x10);
        }
        if (arg1 != 0) {
            return (s32) (M2C_FIELD(arg0, s32 *, 0x14) * 0x64) / (s32) M2C_FIELD(arg0, s32 *, 8);
        }
        return (s32) (M2C_FIELD(arg0, s32 *, 0x10) * 0x64) / (s32) M2C_FIELD(arg0, s32 *, 8);
    }
    return 0;
}

u16 fn_800B327C(Seq800B *s) {
    u32 ret = 0xFFFF;
    if (s->data != NULL) {
        u32 f = s->flags;
        if (f & 0x20000000) {
            if (!(f & 0x10000000)) {
                if (f & 1) {
                    if (f & 0x40000000) {
                        s32 n = s->last + 1;
                        if (n >= s->count) {
                            s->idx = 0;
                        } else {
                            s->idx = n;
                        }
                    } else {
                        s->idx = 0;
                    }
                } else {
                    s->idx = 0;
                }
                s->wait = 0;
                s->val = 0xFFFF;
                s->flags |= 0x10000000;
            }
            if (s->wait != 0) {
                s->wait--;
                ret = s->val;
            } else {
                u32 d = s->data[s->idx];
                if (d != 0xFFFF) {
                    s->wait = d >> 16;
                    ret = (u16)d;
                    s->val = d;
                    s->idx++;
                    if (s->idx > s->count) {
                        s->idx = 0;
                    }
                }
            }
        }
    }
    return (u16)ret;
}

extern u16 fn_8003A930(void *, s32);
u32 fn_800B3384(BufState *s, char *arg1, s32 arg2) {
    s32 neg = 0;
    u32 ret = 0;
    u32 v = 0;
    s32 t = fn_800468F4(0);
    if (!(s->flags & 0x10)) {
        if ((((t + *(s32 *)(arg1 + 0x18C)) << 16) >> 16) < 0) {
            neg = 0;
        } else {
            neg = 1;
        }
        ret = fn_8003A930(lbl_801AA6A0 + *(s32 *)((char *)s + 4) * 16 + 0x914, arg2);
        if (neg != 0) {
            v = ret & ~3;
            if (ret & 2) v |= 1;
            if (ret & 1) v |= 2;
            ret = v;
        }
    }
    return ret;
}

void fn_800B3454(char *arg0) {
    s32 pad[2];
    if (!(*(u16 *)(*(char **)(arg0 + 0x2c) + 6) & 1)) {
        fn_8013D240(-1);
        if (fn_801434BC(*(s32 *)(arg0 + 0x28)) != 0) {
            fn_8016351C(arg0, 7);
            fn_8014366C();
            fn_800AEC00(arg0);
            fn_8014195C(0);
            fn_80156E5C(0);
        }
    }
}

extern u16 lbl_801FF770;
extern s32 lbl_801B0D60[];
void fn_800B34CC(char *arg0, u32 arg1) {
    u16 *p = *(u16 **)(arg0 + 0x2c);
    if (arg1 == 0 && !(*p & 1)) {
        fn_8014179C(*(void **)(arg0 + 0x28));
        fn_80145108();
        fn_80141220();
    }
}

void fn_800B3510(void) {
    u32 i;
    int k;

    (&lbl_801FF770)[0] = 0;
    (&lbl_801FF770)[1] = 0;
    (&lbl_801FF770)[2] = 0;
    (&lbl_801FF770)[3] = 0;
    for (i = 0; i < 4; i++) {
        s32 *row = &lbl_801B0D60[i * 256];
        for (k = 0; k < 256; k++) {
            row[k] = 0;
        }
    }
}

s32 fn_800B3660(char *arg0, s32 arg1, s32 arg2) {
    s32 r;
    *(s32 *)(arg0 + 0x18) = arg1;
    *(s32 *)(arg0 + 0x1c) = arg2;
    r = fn_80145544(arg0);
    if (lbl_801FF770 < 0x80) {
        lbl_801B0D60[lbl_801FF770] = r;
        lbl_801FF770++;
    }
    return r;
}

s32 fn_800B36B4(void) {
    void *u;
    s32 r = fn_80142634(u);
    if ((&lbl_801FF770)[1] < 0x80) {
        lbl_801B0D60[0x100 + (&lbl_801FF770)[1]] = r;
        (&lbl_801FF770)[1]++;
    }
    return r;
}

#pragma dont_inline reset
void fn_800B3704(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s32 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0x18) = arg3;
}

s32 fn_800B3714(void) {
    s32 fn_8014B7B0();
    s32 r = fn_8014B7B0();
    if ((&lbl_801FF770)[2] < 0x80) {
        lbl_801B0D60[0x200 + (&lbl_801FF770)[2]] = r;
        (&lbl_801FF770)[2]++;
    }
    return r;
}

u8 fn_800B3764(void) {
    s32 fn_801507F8();
    void fn_80157650();
    void fn_801576A8();
    void fn_801577BC();
    void fn_800BBD78();
    extern s16 lbl_801AA188[];
    u8 r;

    if (*lbl_801AA188 != 0) {
        fn_801577BC();
    }
    do {
        if (*lbl_801AA188 != 0) {
            fn_80157650();
        }
        r = fn_801507F8();
    } while (!r);
    if (*lbl_801AA188 != 0) {
        fn_801576A8();
    }
    fn_800BBD78();
    return r;
}

void fn_800B37D8(void) {
    s32 fn_801507F8();
    void fn_80157650();
    void fn_801576A8();
    void fn_801577BC();
    void fn_800BBD78();
    void fn_80009DF8();
    void fn_800072EC();
    extern s16 lbl_801AA188[];

    if (lbl_801AA188[0] != 0) {
        fn_801577BC();
    }
    do {
        if (lbl_801AA188[0] != 0) {
            fn_80157650();
        }
    } while ((u8)fn_801507F8() == 0);
    if (lbl_801AA188[0] != 0) {
        fn_801576A8();
    }
    fn_800BBD78();
    fn_80009DF8();
    fn_800072EC();
}

void fn_800B6CD4(char *arg0, s32 arg1, u32 arg2, f32 *arg3) {
    char *a = *(char **)(arg0 + 0x100);
    char *b = *(char **)(arg0 + 0x38);
    char *p, *q;
    if (a == NULL) return;
    p = a + (arg1 << 7);
    q = b + arg1 * 0xB4;
    switch (arg2) {
    case 0:
        *(f32 *)(p + 0x34) = arg3[0];
        *(f32 *)(p + 0x38) = arg3[1];
        *(f32 *)(p + 0x3C) = arg3[2];
        *(f32 *)(p + 0x40) = arg3[3];
        break;
    case 1:
        *(f32 *)(p + 0x24) = arg3[0];
        *(f32 *)(p + 0x28) = arg3[1];
        *(f32 *)(p + 0x2C) = arg3[2];
        *(f32 *)(p + 0x30) = arg3[3];
        break;
    case 2:
        fn_800B7A10((f32 *)(p + 0x34), arg3);
        *(f32 *)(p + 0x40) = arg3[3];
        break;
    case 3:
        fn_800B7A10((f32 *)(p + 0x24), arg3);
        *(f32 *)(p + 0x30) = arg3[3];
        break;
    case 8:
        *(f32 *)(q + 0x24) = arg3[0];
        *(f32 *)(q + 0x28) = arg3[1];
        *(f32 *)(q + 0x2C) = arg3[2];
        *(f32 *)(q + 0x30) = arg3[3];
        break;
    case 9:
        fn_800B7A10((f32 *)(q + 0x24), arg3);
        *(f32 *)(q + 0x30) = arg3[3];
        break;
    }
}

void fn_800B6DFC(u8 *obj, s32 i, s32 k, s32 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 1) p->w7C[k] = v;
            break;
        case 1: p->f10 = v; break;
        case 2: p->f50 = v; break;
        case 3: p->f8 = v; break;
        case 4: p->fC = v; break;
        }
    }
}

u32 fn_800B76E4(s32, u8 *);
void fn_800B6E70(u8 *obj, s32 i, s32 k, f32 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        if (k != 4) {
            if (k < 4) {
                p->f6C[k] = v;
            }
        } else {
            p->f54 = v;
        }
    }
}

void fn_800B6EA8(u8 *obj, s32 i, s32 k, s16 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 8) p->h5C[k] = v;
            break;
        case 8: p->f58 = v; break;
        case 9: p->f5A = v; break;
        }
    }
}

f32 fn_800B6EF8(void *arg0) {
    extern f32 lbl_80201288;
    return lbl_80201288 * (f32) fn_80006854(M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 0));
}

void fn_800B6F44(f32 *out, f32 x) {
    extern f32 lbl_8020128C;
    extern f32 lbl_802011F8;
    s32 a = ((s32)(lbl_8020128C * x) + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[a & 0x3FFF];
    out[2] = out[3] = lbl_802011F8;
}

s32 fn_800B6F9C(B6F9C_Ctx *arg0, s32 arg1, s32 arg2) {
    extern void fn_801544DC(void *);
    extern void fn_801544F4(void *, u32);
    extern void fn_8015450C(void *, u32);
    extern void fn_80155530(void *);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FED58;
    extern char lbl_801FED60;
    B6F9C_Obj *q;
    B6F9C_Node *p;
    s32 ok;
    s32 pad[2];

    if (arg1 >= arg0->count) {
        return 0;
    }
    p = arg0->ents[arg1].node;
    if (!(arg2 & 0x100)) {
        p = (p == NULL) ? NULL : p->next;
    }
    if (p != NULL) {
        if (p == NULL) {
            fn_801615F4(&lbl_801FED58, 0x193, &lbl_801FED60);
        }
        if ((q = p->obj) != NULL) {
            fn_801544DC(q);
            if (!(q->flags & 0x70000000)) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                if (arg2 & 0x10) {
                    if (arg2 & 1) {
                        fn_801544F4(q, 0x80000000);
                    } else {
                        fn_8015450C(q, 0x80000000);
                    }
                } else {
                    fn_80155530(q);
                    p->obj = NULL;
                }
                return 1;
            }
        }
    }
    return 0;
}

void fn_800B70B4(char *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *base = *(char **)(arg0 + 0x100);
    if (base != 0) {
        u32 *p = (u32 *)(base + (arg1 << 7));
        p[1] |= 9;
        p[2] = arg2;
        if (arg3 & 1) {
            fn_800B7170((s32 *)(*(char **)(arg0 + 0x38) + arg1 * 0xB4));
        }
        if (arg3 & 2) {
            p[1] |= 0x02000000;
        }
        if (arg3 & 4) {
            p[1] |= 0x4000;
        }
        if (arg3 & 8) {
            p[1] |= 0x8000;
        }
        if (arg3 & 0x10) {
            p[1] |= 0x20;
        }
    }
}

void fn_800B7170(s32 *arg0) {
    *arg0 |= 1;
}

void fn_800B7180(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 = arg0;
}

void fn_800B7188(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 |= arg0;
}

void fn_800B7198(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 &= ~arg0;
}

void fn_800B71A8(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    c[arg1].b |= arg2;
}

void fn_800B71C4(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    s32 m = ~arg2;
    c[arg1].b &= m;
}

void fn_800B71E0(void *arg0, s32 arg1, s32 arg2) {
    s32 *p = (s32 *)(*(char **)((char *)arg0 + 0x100) + (arg1 << 7));
    p[0] |= arg2;
}

void fn_800B71F8(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    s32 m = ~arg2;
    c[arg1].a &= m;
}

extern f32 lbl_80197548[4];
extern f32 lbl_801B1D60[32];
void fn_800B7210(f32 x, f32 y, f32 z) {
    f32 *s = lbl_80197548;
    f32 *d = lbl_801B1D60;
    s32 i;
    s[0] = x;
    s[1] = y;
    s[2] = z;
    for (i = 0; i < 8; i++) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d += 4;
    }
}

#pragma inline_depth(0)
#pragma auto_inline off
void fn_800B7340(char *p, s32 n, s32 unused) {
    extern f32 lbl_802011F8;
    s32 i;
    f32 z = lbl_802011F8;
    for (i = 0; i < n; i++) {
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x4) = 0;
        *(s32 *)(p + 0x8) = 0;
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 0x10) = 0;
        fn_800B0868((f32 *)(p + 0x14));
        fn_800B0850((f32 *)(p + 0x24));
        fn_800B0850((f32 *)(p + 0x34));
        fn_800B083C((f32 *)(p + 0x44));
        *(s32 *)(p + 0x50) = 0;
        *(f32 *)(p + 0x54) = z;
        *(s16 *)(p + 0x5A) = 0;
        *(s16 *)(p + 0x58) = 0;
        *(s16 *)(p + 0x5C) = 0;
        *(s16 *)(p + 0x5E) = 0;
        *(s16 *)(p + 0x60) = 0;
        *(s16 *)(p + 0x62) = -1;
        *(s16 *)(p + 0x64) = -1;
        *(s16 *)(p + 0x66) = -1;
        *(s16 *)(p + 0x68) = -1;
        *(s16 *)(p + 0x6A) = -1;
        *(f32 *)(p + 0x6C) = z;
        *(f32 *)(p + 0x70) = z;
        *(f32 *)(p + 0x74) = z;
        *(f32 *)(p + 0x78) = z;
        *(s32 *)(p + 0x7C) = 0;
        p += 0x80;
    }
}

extern f32 lbl_802011F8, lbl_80201218, lbl_80201248;
void fn_800B0868(f32 *);
void fn_800B083C(f32 *);
void fn_800B7AA0(f32 *, f32 *);
extern f32 fabsf(f32);
void fn_800B7428(char *arg0, char *arg1, s32 arg2, s32 arg3) {
    char *a = *(char **)(arg0 + 0x100);
    char *p;
    f32 sp34[4];
    f32 sp44[12];
    s32 t;
    if (a == NULL) return;
    p = a + (arg2 << 7);
    *(u32 *)(p + 4) |= 0x17;
    fn_800B0868((f32 *)(p + 0x14));
    fn_800B0850((f32 *)(p + 0x24));
    fn_800B083C((f32 *)(p + 0x44));
    *(s16 *)(p + 0x5A) = 0;
    *(f32 *)(p + 0x54) = lbl_802011F8;
    if (arg3 != 0) {
        t = arg2 * 0xB4;
        *(u32 *)(*(char **)(arg0 + 0x38) + t) |= 1;
    }
    *(char **)(p + 0xC) = arg1;
    if (*(f32 *)(arg1 + 0x10) != lbl_802011F8) {
        *(u32 *)p |= 1;
    }
    switch (*(u32 *)arg1 & 0xF) {
    case 0:
        fn_800B0850((f32 *)(p + 0x34));
        break;
    case 1: {
        f32 x = *(f32 *)(arg1 + 0x24);
        f32 y = *(f32 *)(arg1 + 0x28);
        f32 z = lbl_802011F8;
        *(f32 *)(p + 0x34) = z;
        *(f32 *)(p + 0x38) = z;
        *(f32 *)(p + 0x3C) = x;
        *(f32 *)(p + 0x40) = y;
        break;
    }
    case 2: {
        f32 y = *(f32 *)(arg1 + 0x28);
        f32 z = lbl_802011F8;
        if (y != z) {
            if (y < z) {
                f32 v = fabsf(y);
                f32 w = v;
                if (v > lbl_80201218) w -= lbl_80201248;
                sp34[0] = *(f32 *)(arg1 + 0x24);
                sp34[1] = w;
                sp34[2] = z;
                sp34[3] = z;
            } else {
                sp34[0] = *(f32 *)(arg1 + 0x24);
                sp34[1] = *(f32 *)(p + 0x54);
                sp34[2] = z;
                sp34[3] = z;
            }
        } else {
            f32 x = *(f32 *)(arg1 + 0x24);
            f32 c = lbl_80201218;
            sp34[0] = x;
            sp34[1] = z;
            sp34[2] = z;
            sp34[3] = z;
            if (sp34[0] > c) {
                sp34[0] = c - (sp34[0] - c);
                sp34[1] += c;
            } else if (sp34[0] < z) {
                sp34[0] = -sp34[0];
                sp34[1] += c;
            }
        }
        fn_800B7A10(sp34, sp34);
        fn_800B7AA0(sp34, sp44);
        {
            char *m = *(char **)(arg0 + 0x38) + arg2 * 0xB4 + 0x74;
            fn_80102FE4(m, sp44, m);
        }
        fn_800B0850((f32 *)(p + 0x34));
        break;
    }
    }
}

void fn_800B764C(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0x100);
    u8 *q = *(u8 **)(obj + 0x38);
    s32 i;
    if (p != NULL) {
        for (i = 0; i < *(s32 *)(obj + 0x34); i++) {
            fn_800B76E4(*(s32 *)(q + i * 0xB4 + 0xA8), p + i * 0x80);
        }
        *(s32 *)(obj + 0x108) = 0;
        *(s32 *)(obj + 0x104) = 0;
    }
}

u32 fn_800B76E4(s32 a0, u8 *a1) {
    extern char lbl_801FED58, lbl_801FED60;
    s32 pad[2];
    u8 *arg0 = (u8 *)a0;
    u8 *arg1 = a1;
    u32 v;
    if (arg0 != NULL) {
        if (arg0 == NULL) {
            fn_801615F4(&lbl_801FED58, 0x476, &lbl_801FED60);
        }
        fn_80094694((struct EObj *)arg0);
        if (arg0 == NULL) {
            v = 0;
        } else {
            v = *(u32 *)(arg0 + 0xC);
        }
        if (v != 0) {
            *(u32 *)(arg1 + 0x50) = v;
            return v;
        }
    }
    *(u32 *)(arg1 + 0x50) = 0;
    return 0;
}

extern char lbl_801FED58, lbl_801FED60;

s32 fn_800B7768(f32 *a, f32 *b, f32 f) {
    extern f32 lbl_802011F8;
    extern f32 lbl_80201200;
    *a -= f;
    if (*a <= lbl_802011F8) {
        *a = *b = lbl_802011F8;
        return 1;
    }
    *b = lbl_80201200 / *a;
    return 0;
}

void fn_800B77AC(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[3];
    f32 *p;
    int i;
    p = d;
    for (i = 0; i < 3; i++) p[i] = b[i] - a[i];
    for (i = 0; i < 3; i++) p[i] *= t;
    for (i = 0; i < 3; i++) c[i] = a[i] + p[i];
}

extern f32 lbl_80201200;
void fn_800B783C(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[4];
    f32 *p;
    int i;
    p = d;
    for (i = 0; i < 4; i++) p[i] = b[i] - a[i];
    for (i = 0; i < 4; i++) p[i] *= t;
    for (i = 0; i < 4; i++) c[i] = a[i] + p[i];
}

#pragma auto_inline on
#pragma inline_depth(1000)
void fn_800B78F8(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_802011F8;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    extern f32 lbl_80201288;
    f32 y = arg1[1];
    f32 d;
    arg0[1] = lbl_80201288 * (f32) fn_80006854(arg1[2], y);
    d = y * y + arg1[2] * arg1[2];
    if (d > lbl_802011F8) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        s = (f32) ((f64) d * r);
        d = s;
    }
    arg0[0] = lbl_80201288 * (f32) fn_80006854(d, arg1[0]);
    arg0[2] = lbl_802011F8;
    arg0[3] = arg1[3];
}

extern f32 lbl_8020128C;
void fn_800B7A10(f32 *out, f32 *in) {
    f32 *tbl = lbl_801FF46C;
    s32 a = ((s32)(lbl_8020128C * in[0]) + 2) >> 2;
    s32 b = ((s32)(lbl_8020128C * in[1]) + 2) >> 2;
    f32 c = tbl[a & 0x3FFF];
    f32 d = tbl[(a + 0x1000) & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = d;
    out[1] = c * e;
    out[2] = c * f;
    out[3] = in[3];
}

extern f32 lbl_802011F8, lbl_80201200, lbl_8020128C;
extern f64 lbl_80201290, lbl_80201298;
void fn_800B7AA0(f32 *in, f32 *out) {
    f32 m[11];
    f32 xx = in[0] * in[0];
    f32 yy = in[1] * in[1];
    f32 zz = in[2] * in[2];
    f32 d = zz + (xx + yy);
    f32 inv, one, zero;
    if (d > lbl_802011F8) {
        volatile f32 t;
        f64 r = __frsqrte(d);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        t = (f32) ((f64) d * r);
        d = t;
    }
    one = lbl_80201200;
    inv = one / d;
    out[0] = in[0] * inv;
    out[4] = in[1] * inv;
    out[8] = in[2] * inv;
    {
        f32 bb = out[4] * out[4];
        f32 cc = out[8] * out[8];
        f32 s = bb + cc;
        zero = lbl_802011F8;
        if (zero != s) {
            f32 k;
            out[1] = -out[4];
            k = (one - out[0]) / s;
            out[5] = cc * k + out[0];
            out[9] = k * (-out[8] * out[4]);
            out[2] = -out[8];
            out[6] = k * (-out[8] * out[4]);
            out[10] = bb * k + out[0];
            if (zero != in[3]) {
                s32 a = ((s32)(lbl_8020128C * in[3]) + 2) >> 2;
                f32 sn = *(f32 *)((char *)lbl_801FF46C + ((a * 4) & 0xFFFC));
                f32 cs = *(f32 *)((char *)lbl_801FF46C + (((a + 0x1000) * 4) & 0xFFFC));
                m[0] = one;
                m[1] = zero;
                m[2] = zero;
                m[4] = zero;
                m[5] = cs;
                m[6] = -sn;
                m[8] = zero;
                m[9] = sn;
                m[10] = cs;
                fn_80102FE4(out, m, out);
            }
        } else {
            s32 a = ((s32)(lbl_8020128C * in[3]) + 2) >> 2;
            f32 sn = *(f32 *)((char *)lbl_801FF46C + ((a * 4) & 0xFFFC));
            f32 cs = *(f32 *)((char *)lbl_801FF46C + (((a + 0x1000) * 4) & 0xFFFC));
            out[1] = zero;
            out[2] = zero;
            out[5] = cs;
            out[6] = -sn;
            out[9] = sn;
            out[10] = cs;
        }
    }
    out[3] = lbl_802011F8;
    out[7] = lbl_802011F8;
    out[11] = lbl_802011F8;
}

void fn_800B7CD4(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
}

void fn_800B7D38(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) | 0x1C0);
}

void fn_800B7DA8(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
}

s32 fn_800B7E0C(f32 *a, f32 f1, f32 f2) {
    extern f32 lbl_802011F8;
    *a += f2;
    if (*a >= f1 || f2 == lbl_802011F8) {
        return 1;
    }
    return 0;
}

extern void fn_80103100(void *, void *);
extern f32 lbl_802012A0;
extern f64 lbl_802012A8;
void fn_800B80A0(u8 *arg0, u8 *arg1) {
    u8 *g;
    u8 *m1;
    u8 *m2;
    f32 *b;
    f32 *ax;
    f32 *ay;
    f32 *az;
    f32 f;
    f32 s;
    u8 *r31;
    s32 t;

    r31 = *(u8 **)(arg0 + 0xC);
    if (*(u32 *)(arg0 + 0x50) != 0) {
        fn_80102FE4((void *)fn_800B10FC(*(s32 *)(arg0 + 0x50)), arg1 + 0x74, lbl_801A8D78 + 0xC60);
    } else {
        fn_80102FB0(arg1 + 0x74, lbl_801A8D78 + 0xC60);
    }
    g = lbl_801A8D78;
    m1 = g + 0xC60;
    m2 = g + 0xC90;
    fn_80103100(m1, m2);
    fn_80102FB0(m1, g + 0xCC0);
    fn_800B0AA8((f32 *)m1);
    fn_800B0AA8((f32 *)m2);
    t = fn_800B10FC(*(s32 *)(arg1 + 0xA8));
    b = (f32 *)(g + 0x1060);
    fn_800B0A8C((void *)t, b);
    ax = (f32 *)(g + 0x1070);
    ay = ax + 1;
    az = ax + 2;
    *(f32 *)(g + 0x1070) = *(f32 *)(arg0 + 0x44) - b[0];
    *(f32 *)(g + 0x1074) = *(f32 *)(arg0 + 0x48) - b[1];
    *(f32 *)(g + 0x1078) = *(f32 *)(arg0 + 0x4C) - b[2];
    if (*(u32 *)r31 & 0x10) {
        *(f32 *)(g + 0xFE0) = *ax + *(f32 *)(arg0 + 0x24);
        *(f32 *)(g + 0xFE4) = *ay + *(f32 *)(arg0 + 0x28);
        *(f32 *)(g + 0xFE8) = *az + *(f32 *)(arg0 + 0x2C);
        *(f32 *)(g + 0xFF0) = *(f32 *)(arg0 + 0x24) + *(f32 *)(g + 0xFE0);
        *(f32 *)(g + 0xFF4) = *(f32 *)(arg0 + 0x28) + *(f32 *)(g + 0xFE4);
        *(f32 *)(g + 0xFF8) = *(f32 *)(arg0 + 0x2C) + *(f32 *)(g + 0xFE8);
        *(f32 *)(arg0 + 0x24) = *(f32 *)(g + 0xFF0) * (s = lbl_802012A0);
        *(f32 *)(arg0 + 0x28) = *(f32 *)(g + 0xFF4) * s;
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(g + 0xFF8) * s;
    } else {
        *(f32 *)(g + 0xFE0) = *ax;
        *(f32 *)(g + 0xFE4) = *ay;
        *(f32 *)(g + 0xFE8) = *az;
        *(f32 *)(g + 0xFEC) = ax[3];
    }
    f = lbl_802012A8 * *(f32 *)(r31 + 8);
    {
        f32 *c = (f32 *)(lbl_801A8D78 + 0xFE0);
        c[0] = c[0] * f;
        c[1] = c[1] * f;
        c[2] = c[2] * f;
    }
}

extern f32 lbl_80201204;
extern f32 lbl_80201208;
#pragma push
#pragma inline_depth(0)
void fn_800B8288(u8 *arg0, B8288Ent *arg1, s32 arg2, f32 *arg3) {
    f32 a[3];
    f32 b[3];
    u8 *p = *(u8 **)(arg0 + 0xC);

    if (*(u32 *)p & 0x200) {
        fn_800B0A8C((void *)fn_800B10FC(arg1[(u8)*(s16 *)(p + 0x22)].unkA8), a);
        fn_800B0A8C((void *)fn_800B10FC(arg1[(*(s16 *)(p + 0x22) >> 8) & 0xFF].unkA8), b);
        a[0] = a[0] + b[0];
        a[1] = a[1] + b[1];
        a[2] = a[2] + b[2];
        a[0] = a[0] * lbl_80201204;
        a[1] = a[1] * lbl_80201204;
        a[2] = a[2] * lbl_80201204;
        fn_800B0A8C((void *)fn_800B10FC(arg1[arg2].unkA8), b);
        a[0] = b[0] - a[0];
        a[1] = b[1] - a[1];
        a[2] = b[2] - a[2];
        a[0] = a[0] * lbl_80201208;
        a[1] = a[1] * lbl_80201208;
        a[2] = a[2] * lbl_80201208;
        arg3[0] = arg3[0] + a[0];
        arg3[1] = arg3[1] + a[1];
        arg3[2] = arg3[2] + a[2];
    }
    if (*(u32 *)p & 0x2000) {
        f32 s;
        switch (*(s16 *)(p + 0x22)) {
        case 0:
            fn_800B08DC((void *)fn_800B10FC(arg1->unkA8), 0x79, a);
            s = *(f32 *)(arg0 + 0x6C);
            a[0] = a[0] * s;
            a[1] = a[1] * s;
            a[2] = a[2] * s;
            arg3[0] = arg3[0] + a[0];
            arg3[1] = arg3[1] + a[1];
            arg3[2] = arg3[2] + a[2];
            break;
        }
    }
}

void fn_800B848C(u8 *arg0, B8288Ent *arg1, s32 arg2) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_802011F8;
    extern f32 lbl_80201218;
    extern f32 lbl_80201248;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    extern f32 lbl_80201288;
    f32 w[3];
    f32 v[3];
    s16 i;
    if (*(u32 *)(arg0 + 4) & 0x10) {
        i = *(s16 *)(*(u8 **)(arg0 + 0xC) + 0x20);
        if (i >= 0) {
            f32 d, y;
            fn_800B0A8C((void *)fn_800B10FC(arg1[i].unkA8), v);
            fn_800B0A8C((void *)fn_800B10FC(arg1[arg2].unkA8), w);
            v[0] -= w[0];
            v[1] -= w[1];
            v[2] -= w[2];
            fn_800B0D54(v, v, 0x78);
            fn_800B0BC8(v, lbl_801A8D78 + 0xC90, v);
            y = v[1];
            v[1] = lbl_80201288 * (f32) fn_80006854(v[2], y);
            d = y * y + v[2] * v[2];
            if (d > lbl_802011F8) {
                volatile f32 s;
                f64 r = __frsqrte(d);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                s = (f32) ((f64) d * r);
                d = s;
            }
            v[0] = lbl_80201288 * (f32) fn_80006854(d, v[0]);
            v[2] = lbl_802011F8;
            *(f32 *)(arg0 + 0x54) = v[1];
        } else {
            f32 a = fabs_bits((f32) i);
            if (a > lbl_80201218) {
                a -= lbl_80201248;
            }
            *(f32 *)(arg0 + 0x54) = a;
        }
        *(u32 *)(arg0 + 4) &= ~0x10;
    }
}

#pragma pop
void fn_800BB0CC(char *arg0, s32 arg1) {
    char *p;
    u32 *q;
    s32 i;
    if (arg0 == NULL) return;
    p = *(char **)(arg0 + 0x104);
    if (p != NULL) {
        q = *(u32 **)(p + 0x3C);
        i = 0;
        if (arg1 != 0) {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q &= ~3;
                q += 0x10;
            }
        } else {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q |= 3;
                q += 0x10;
            }
        }
    }
    p = *(char **)(arg0 + 0x108);
    if (p != NULL) {
        q = *(u32 **)(p + 0x3C);
        i = 0;
        if (arg1 != 0) {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q &= ~3;
                q += 0x10;
            }
        } else {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q |= 3;
                q += 0x10;
            }
        }
    }
}

void fn_800BB9A0(char *arg0) {
    if (*(u32 *)(arg0 + 0x100) == 0) {
        if (*(s32 *)(arg0 + 0x34) != 0) {
            *(void **)(arg0 + 0x100) = (void *)fn_80007870(lbl_801A8760, *(s32 *)(arg0 + 0x34) << 7);
            fn_800B7340(*(char **)(arg0 + 0x100), *(s32 *)(arg0 + 0x34), 0);
        } else {
            *(u32 *)(arg0 + 0x100) = 0;
        }
    }
    *(u32 *)(arg0 + 0x108) = 0;
    *(u32 *)(arg0 + 0x104) = 0;
}

void fn_800BBA1C(u8 *arg0) {
    extern void fn_800077F8(void *, void *);
    extern void fn_80017030(void *, void *);
    extern char lbl_801A8760[];
    extern char lbl_801AA480[];
    if (*(void **)(arg0 + 0x100) != NULL) {
        if (*(void **)(arg0 + 0x104) != NULL) {
            fn_80017030(*(void **)(arg0 + 0x104), lbl_801AA480 + 0xA8);
            *(void **)(arg0 + 0x104) = NULL;
        }
        if (*(void **)(arg0 + 0x108) != NULL) {
            fn_80017030(*(void **)(arg0 + 0x108), lbl_801AA480 + 0xA8);
            *(void **)(arg0 + 0x108) = NULL;
        }
        fn_800077F8(lbl_801A8760, *(void **)(arg0 + 0x100));
        *(void **)(arg0 + 0x100) = NULL;
    }
}

extern void fn_80017030();
extern char lbl_801AA480[];
extern s32 lbl_801B1DE0[];
void fn_800BBAB0(u8 *arg0) {
    u32 *base = *(u32 **)(arg0 + 0x100);
    u32 *p;
    s32 i;
    if (base != NULL) {
        for (p = base, i = 0; i < *(s32 *)(arg0 + 0x34); p += 0x20, i++) {
            u32 f = p[1];
            if ((f & 1) && (f & 4)) {
                p[1] = f | 2;
            }
        }
    }
}

void fn_800BBAFC(u8 *arg0) {
    u32 *base = *(u32 **)(arg0 + 0x100);
    u32 *p;
    s32 i;
    if (base != NULL) {
        for (p = base, i = 0; i < *(s32 *)(arg0 + 0x34); p += 0x20, i++) {
            u32 f = p[1];
            if ((f & 1) && (f & 0x4004)) {
                p[1] = f | 0x2000;
            }
        }
    }
}

void fn_800BBB48(void) {

}

s32 fn_800BBB4C(s32 arg0) {
    extern s32 lbl_801FF798;
    lbl_801FF798 = arg0;
    return 0;
}

void fn_800BBB58(s32 arg0) {
    extern s32 lbl_801B1DE0[];
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7A8;
    s32 n = lbl_801FF7A0;
    if (n <= 0x100) {
        if (arg0 == 5 && n != 0) {
            if (lbl_801B1DE0[(n + lbl_801FF7A4 - 1) % 256] == 5) {
                lbl_801FF7A8++;
                return;
            }
        }
        lbl_801B1DE0[(lbl_801FF7A4 + n) % 256] = arg0;
        lbl_801FF7A0++;
    }
}

void fn_800BBBF8(void) {
    M2C_UNK fn_800BBC24(M2C_UNK);
    M2C_UNK fn_800BBC94(M2C_UNK);
    fn_800BBC94(-1);
    fn_800BBC24(0);
}

void fn_800BBC24(void) {
    extern s32 lbl_801FF7AC;
    s32 fn_8011591C();
    void fn_800BBB58(s32);
    s32 v, r;
    if (lbl_801FF7AC == 0) {
        v = 1;
    } else if (fn_8011591C() == 0) {
        v = 3;
    } else {
        v = 0;
    }
    if (v == 0) {
        r = 0;
    } else if (v == 1) {
        r = 0;
    } else {
        fn_800BBB58(1);
        r = 1;
    }
    if (r != 0) {
    }
}

s32 fn_800BBC94(s32 arg0) {
    extern s32 fn_80114328(s32, s32, void *);
    extern void fn_80114694(void *);
    extern void fn_801146EC(void);
    extern s32 fn_800BBB4C(s32);
    extern s32 fn_800BBB58(s32);
    extern s32 lbl_801FF798;
    extern s32 lbl_801FF79C;
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7A8;
    extern s32 lbl_801FF7AC;
    extern s32 lbl_801FF7B0;
    extern s32 lbl_801FF7B4;
    s32 var_r3;
    s32 pad[2];

    var_r3 = arg0;
    if (var_r3 < 0) {
        lbl_801FF798 = -1;
        fn_80114694(&fn_800BBB4C);
        var_r3 = lbl_801FF798;
        if (var_r3 < 0) {
            var_r3 = 0;
        }
    }
    lbl_801FF79C = var_r3;
    lbl_801FF7B4 = 1;
    lbl_801FF7AC = 0;
    lbl_801FF7A8 = 0;
    lbl_801FF7A0 = 0;
    lbl_801FF7A4 = 0;
    if (fn_80114328(lbl_801FF79C, 0, &fn_800BBB58) == 0) {
        fn_801146EC();
        return 0;
    }
    lbl_801FF7B0 = 1;
    return 1;
}

void fn_800BBD34(void) {
    extern s32 lbl_801FF790;
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7AC;
    extern s32 lbl_801FF7B0;
    extern void fn_801145CC(void);
    extern void fn_801158B0(void);
    lbl_801FF790 = 0;
    lbl_801FF7AC = 0;
    lbl_801FF7A0 = 0;
    lbl_801FF7A4 = 0;
    fn_801158B0();
    fn_801145CC();
    lbl_801FF7B0 = 0;
}

s32 fn_800BBD78(void) {
    s32 fn_80114328(s32, M2C_UNK, void (*)(s32));
    M2C_UNK fn_801145CC();
    M2C_UNK fn_801146EC();
    s32 fn_801157F4(s32, M2C_UNK, M2C_UNK);
    M2C_UNK fn_801158B0();
    extern s32 lbl_801B1DE0[];
    extern s32 lbl_801FF79C;
    extern s32 lbl_801FF7A0;
    extern s32 lbl_801FF7A4;
    extern s32 lbl_801FF7A8;
    extern s32 lbl_801FF7AC;
    extern s32 lbl_801FF7B0;
    extern s32 lbl_801FF7B8;
    s32 cmd;
    s32 pos;
    while (lbl_801FF7A0 != 0) {
        pos = lbl_801FF7A4;
        cmd = lbl_801B1DE0[pos];
        lbl_801FF7A0 -= 1;
        lbl_801FF7A4 = (pos + 1) % 256;
        switch (cmd) {
        case 2:
            if (lbl_801FF7B0 != 0 && fn_801157F4(lbl_801FF79C, 1, 10) != 0) {
                lbl_801FF7AC = 1;
                lbl_801FF7B8 = 0;
            }
            break;
        case 1:
            if (lbl_801FF7B8 != 0) {
                lbl_801FF7AC = 0;
                lbl_801FF7A0 = 0;
                lbl_801FF7A4 = 0;
                fn_801158B0();
                fn_801145CC();
                lbl_801FF7B0 = 0;
                if (fn_80114328(lbl_801FF79C, 0, fn_800BBB58) == 0) {
                    fn_801146EC();
                    return 0;
                }
                lbl_801FF7B0 = 1;
            } else {
                lbl_801FF7B8 = 1;
            }
            break;
        case 3:
            lbl_801FF7B8 = 1;
            break;
        case 4:
            lbl_801FF7B8 = 1;
            break;
        case 5:
            lbl_801FF7A8 = 0;
            lbl_801FF7B8 = 1;
            break;
        case 0:
            lbl_801FF7B8 = 1;
            break;
        }
    }
    return 1;
}

s32 fn_800BBF08(char *arg0, void **arg1, u32 *arg2) {
    extern s32 lbl_801FF7AC;
    extern char lbl_801A8760[];
    extern s32 OSGetTick();
    extern void fn_800077F8(void *, void *);
    extern void *fn_80007870(void *, s32);
    extern void fn_800BBB58(s32);
    extern s32 fn_8011591C();
    extern s32 fn_80115A3C(char *, s32);
    extern void fn_80115B44(s32);
    extern u32 fn_80115BF8(s32, u32);
    extern s32 fn_80115DA8(s32, void *);
    struct { u8 pad[0x1C]; u32 f1c; u32 f20; } info;
    s32 t[6];
    s32 fd;
    s32 start;
    u32 size;
    char *path = arg0;
    {
        s32 state = 0;
        s32 bad;
        *arg1 = 0;
        if (lbl_801FF7AC == 0) {
            state = 1;
        } else if (fn_8011591C() == 0) {
            state = 3;
        }
        if (state != 0) {
            if (state != 1) {
                fn_800BBB58(1);
            }
            bad = 1;
        } else {
            bad = 0;
        }
        if (bad != 0) {
            return -5;
        }
    }
    if (*path == 0x2F) {
        path++;
    }
    start = OSGetTick();
    fd = fn_80115A3C(path, 1);
    if ((u32)(fd + 0x10000) == 0xFFFF) {
        return -1;
    }
    if (fn_80115DA8(fd, &info) == 0) {
        return -4;
    }
    if (info.f1c != 0) {
        return -5;
    }
    size = info.f20;
    *arg1 = fn_80007870(lbl_801A8760, (size + 0x1FFF) & ~0x1FFF);
    if (*arg1 == 0) {
        fn_80115B44(fd);
        return -2;
    }
    if (size != fn_80115BF8(fd, size)) {
        fn_80115B44(fd);
        fn_800077F8(lbl_801A8760, *arg1);
        *arg1 = 0;
        return -3;
    }
    fn_80115B44(fd);
    t[5] = OSGetTick() - start;
    t[4] = size;
    t[3] = *(u32 *)0x800000F8 >> 2;
    t[2] = 0x43300000;
    t[1] = 0x43300000;
    t[0] = 0x43300000;
    if (arg2 != 0) {
        *arg2 = size;
    }
    return 0;
}

s32 fn_800BC0C0(u8 *arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern s32 lbl_801FED68;
    extern s32 lbl_801FF7AC;
    extern s32 fn_8011591C();
    extern void fn_800BBB58(s32);
    extern s32 fn_80115A3C(u8 *, s32);
    extern void fn_80115B44(s32);
    extern u32 fn_80115CD0(s32, s32, u32);
    extern u32 fn_80116078();
    extern s32 fn_8011609C(s32, s32, u32);
    extern s32 fn_80116178(u32 *);
    extern void fn_800BBD78();
    u32 sp18;
    u32 i;
    s32 v, r;

    if (lbl_801FF7AC == 0) {
        v = 1;
    } else if (fn_8011591C() == 0) {
        v = 3;
    } else {
        v = 0;
    }
    if (v != 0) {
        if (v != 1) {
            fn_800BBB58(1);
        }
        r = 1;
    } else {
        r = 0;
    }
    if (r != 0) {
        return -5;
    }
    switch (arg3) {
    case 0:
        if ((s32)*arg0 == 0x2F) {
            arg0++;
        }
        lbl_801FED68 = fn_80115A3C(arg0, 0x203);
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        break;
    case 1:
    case 2:
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (arg2 != fn_80115CD0(lbl_801FED68, arg1, arg2)) {
            fn_80115B44(lbl_801FED68);
            lbl_801FED68 = -1;
            return -3;
        }
        break;
    case 3:
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (arg2 > fn_80116078()) {
            return -3;
        }
        if (fn_8011609C(lbl_801FED68, arg1, arg2) == 1) {
            for (i = 0; fn_80116178(&sp18) == 0; ) {
                fn_800BBD78();
                i++;
                if (i > 0x10000000) break;
            }
            if (sp18 != arg2) {
                fn_80115B44(lbl_801FED68);
                lbl_801FED68 = -1;
                return -3;
            }
        } else {
            fn_80115B44(lbl_801FED68);
            lbl_801FED68 = -1;
            return -3;
        }
        break;
    case 4:
        if ((u32)(lbl_801FED68 + 0x10000) == 0xFFFF) {
            return -1;
        }
        fn_80115B44(lbl_801FED68);
        break;
    }
    return 0;
}

void fn_800BCB94(void) {
    extern s32 lbl_801FF790;
    lbl_801FF790 = 0;
}

void fn_800BCBA0(FNode *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern u32 lbl_801FF794;
    FNode *n;
    if (lbl_801FF794 != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF794);
        lbl_801FF794 = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
}

void fn_800BD64C(void) {
    extern s32 lbl_801FF788;
    lbl_801FF788 = 0;
}

void fn_800BD658(FNode *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern u32 lbl_801FF78C;
    FNode *n;
    if (lbl_801FF78C != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF78C);
        lbl_801FF78C = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
}

void fn_800BD6EC(void) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern FNode *lbl_801FF788;
    extern u32 lbl_801FF78C;
    extern FNode *lbl_801FF790;
    extern u32 lbl_801FF794;
    FNode *a = lbl_801FF788;
    FNode *n;
    if (lbl_801FF78C != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF78C);
        lbl_801FF78C = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
    lbl_801FF788 = NULL;
    a = lbl_801FF790;
    if (lbl_801FF794 != 0) {
        fn_800077F8(lbl_801A8760, (void *)lbl_801FF794);
        lbl_801FF794 = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            fn_800077F8(lbl_801A8760, n->data);
        }
        fn_800077F8(lbl_801A8760, n);
    }
    lbl_801FF790 = NULL;
}

void fn_800BD7EC(void) {
    extern s32 lbl_801FF7C8;
    extern s32 lbl_801FF7F8;
    if (lbl_801FF7C8 & 4) {
        lbl_801FF7F8 = 0x18;
    } else if (lbl_801FF7C8 & 2) {
        lbl_801FF7F8 = 0x17;
    } else {
        lbl_801FF7F8 = 0x16;
    }
    lbl_801FF7C8 = 0;
}

void fn_800BD82C(void) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    if (lbl_801FF7C8[1] & 4) {
        lbl_801FF7F8[1] = 0x18;
    } else if (lbl_801FF7C8[1] & 2) {
        lbl_801FF7F8[1] = 0x17;
    } else {
        lbl_801FF7F8[1] = 0x16;
    }
    lbl_801FF7C8[1] = 0;
}

void fn_800BD87C(s32 arg0) {
    extern void fn_8010D038(void);
    extern s32 lbl_801FED90;
    extern char lbl_801B21E0[];
    extern s32 lbl_801FF7C8[2];
    extern s16 lbl_801FF7D0[2];
    extern s32 lbl_801FF7D4[2];
    extern char *lbl_801FF7DC[2];
    extern u16 lbl_801FF7E4[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F0[2];
    extern s32 lbl_801FF7F8[2];
    if (arg0 != 0 && lbl_801FED90 != 0) {
        fn_8010D038();
        lbl_801FED90 = 0;
    }
    lbl_801FF7D4[0] = 0;
    lbl_801FF7D0[0] = 0;
    lbl_801FF7C8[0] = 0;
    lbl_801FF7DC[0] = lbl_801B21E0;
    lbl_801FF7E4[0] = 0xFFFF;
    lbl_801FF7E8[0] = -1;
    lbl_801FF7F0[0] = 0;
    lbl_801FF7F8[0] = 0;
    lbl_801FF7D4[1] = 0;
    lbl_801FF7D0[1] = 0;
    lbl_801FF7C8[1] = 0;
    lbl_801FF7DC[1] = lbl_801B21E0 + 0xA000;
    lbl_801FF7E4[1] = 0xFFFF;
    lbl_801FF7E8[1] = -1;
    lbl_801FF7F0[1] = 0;
    lbl_801FF7F8[1] = 0;
}

s32 fn_8010FFC0(void);
void fn_800BDFE8(s32 arg0);
s32 fn_800BE6C8(s32);
s32 fn_801107E0(s32);
void fn_800BD940(s32 arg0) {
    extern char lbl_801FF7C8;
    extern char lbl_801FF7F8;
    s32 off;
    if (fn_8010FFC0() == 1) {
        off = arg0 * 4;
        *(s32 *)(&lbl_801FF7C8 + off) = 1;
        *(s32 *)(&lbl_801FF7F8 + off) = 0;
    } else {
        off = arg0 * 4;
        *(s32 *)(&lbl_801FF7C8 + off) = 0;
        *(s32 *)(&lbl_801FF7F8 + off) = 1;
    }
}

s32 fn_800BD9B0(s32 arg0) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r31;
    s32 temp_r3;

    temp_r3 = fn_8010FFC0();
    if (temp_r3 == 1) {
        lbl_801FF7C8[arg0] |= 1;
        lbl_801FF7F8[arg0] = 0;
    } else {
        temp_r31 = &lbl_801FF7C8[arg0];
        if (*temp_r31 & 2) {
            fn_800BDFE8(arg0);
        }
        *temp_r31 = 0;
        lbl_801FF7F8[arg0] = 1;
    }
    return temp_r3;
}

s32 fn_800BDA5C(s32 arg0) {
    extern u32 lbl_801FF7C8[2];
    if (lbl_801FF7C8[arg0] & 1) {
        return 0;
    }
    return 1;
}

s32 fn_800BDB24(s32 arg0);
s32 fn_800BDA80(s32 arg0) {
    if (fn_800BDA5C(arg0) != 0) {
        switch (fn_800BDB24(arg0)) {
        case 0x17:
        case 0x18:
            fn_800BDFE8(arg0);
            break;
        }
        return 1;
    }
    return 0;
}

s32 fn_800BDB00(s32 arg0) {
    extern u32 lbl_801FF7C8[2];
    if (lbl_801FF7C8[arg0] & 2) {
        return 0;
    }
    return 1;
}

extern char lbl_801C61E0[];
#pragma dont_inline on
s32 fn_800BDB24(s32 arg0) {
    extern M2C_UNK lbl_801FF7F8;
    return *(s32 *)(&lbl_801FF7F8 + arg0);
}
#pragma dont_inline reset

u16 fn_800BDB34(s32 arg0) {
    extern M2C_UNK lbl_801FF7D0;
    return *(u16 *)((char *)&lbl_801FF7D0 + (arg0 * 2));
}

s32 fn_800BDB44(s32 arg0) {
    extern M2C_UNK lbl_801FF7D4;
    return *(s32 *)(&lbl_801FF7D4 + arg0);
}

u16 fn_800BDB54(s32 arg0) {
    extern M2C_UNK lbl_801FF7E4;
    return *(u16 *)((char *)&lbl_801FF7E4 + (arg0 * 2));
}

void *fn_800BDB64(s32 arg0) {
    return lbl_801C61E0 + arg0 * 0x6C;
}

s32 fn_800BDB78(s32 arg0) {
    extern void fn_800BDDAC(s32, s32);
    extern void fn_800BDF24(s32);
    extern s32 fn_8010D228(s32);
    extern s32 fn_801105A4(s32, u32, s32, s32);
    extern s32 lbl_801FED88[2];
    extern s32 lbl_801FF7C8[2];
    extern u32 lbl_801FF7DC[2];
    extern s32 lbl_801FF7F8[2];
    s32 var_r26;
    s32 var_r25;
    s32 var_r24;
    s32 temp_r0;

    var_r24 = 0x7FFFFFFF;
    var_r25 = 1;
    if (lbl_801FF7DC[arg0] != 0U) {
        do {
            if (var_r25 != 0) {
                var_r26 = fn_801105A4(arg0, lbl_801FF7DC[arg0], lbl_801FED88[arg0], 0);
            } else {
                var_r26 = fn_8010D228(arg0);
            }
            var_r24 -= 1;
            switch (var_r26) {
            case 0:
                if (var_r25 != 0) {
                    var_r24 = 0x7FFFFFFF;
                    var_r25 = 0;
                    goto zero;
                }
                var_r24 = 0;
                lbl_801FF7C8[arg0] |= 2;
                fn_800BDF24(arg0);
                fn_800BDDAC(arg0, 1);
                if (lbl_801FF7F8[arg0] != 0) {
                    lbl_801FF7F8[arg0] = 8;
                } else {
                    fn_800BDDAC(arg0, 0);
                    temp_r0 = lbl_801FF7F8[arg0];
                    if (temp_r0 != 0) {
                        if (temp_r0 == 4) {
                            lbl_801FF7F8[arg0] = 9;
                        } else {
                            lbl_801FF7F8[arg0] = 0xA;
                        }
                    } else {
zero:
                        lbl_801FF7F8[arg0] = 0;
                    }
                }
                break;
            case -6:
                lbl_801FF7C8[arg0] |= 0x10;
            case -13:
                var_r24 = 0;
                lbl_801FF7C8[arg0] |= 2;
                fn_800BDDAC(arg0, 0);
                temp_r0 = lbl_801FF7F8[arg0];
                if (temp_r0 != 0) {
                    if (temp_r0 == 4) {
                        lbl_801FF7F8[arg0] = 0xB;
                    } else {
                        lbl_801FF7F8[arg0] = 0xC;
                    }
                } else {
                    lbl_801FF7F8[arg0] = 1;
                }
                break;
            case -1:
                lbl_801FF7F8[arg0] = 2;
                break;
            case -5:
                lbl_801FF7C8[arg0] |= 0x10;
            case -128:
            default:
                var_r24 = 0;
                lbl_801FF7C8[arg0] &= ~2;
                lbl_801FF7F8[arg0] = 1;
                break;
            }
        } while (var_r24 != 0);
    } else {
        lbl_801FF7C8[arg0] &= ~2;
        var_r26 = 0;
        lbl_801FF7F8[arg0] = 7;
    }
    return var_r26;
}

u16 fn_800BDDAC(s32 arg0, s32 arg1) {
    extern u16 lbl_801FF7D0[2];
    extern u32 lbl_801FF7D4[2];
    extern s32 lbl_801FF7F8[2];
    extern s32 fn_8010D430(s32, u16 *);
    extern s32 fn_8010D4B4(s32, u32 *);
    s32 n = 0x7FFFFFFF;
    if (arg1 != 0) {
        u16 *p = lbl_801FF7D0 + arg0;
        s32 *q = lbl_801FF7F8 + arg0;
        do {
            n--;
            switch (fn_8010D430(arg0, p)) {
            case 0:
                *q = 0;
                n = 0;
                break;
            case -1:
                *q = 2;
                break;
            case -2:
            case -128:
            default:
                *q = 3;
                n = 0;
                break;
            }
        } while (n != 0);
        return *p;
    } else {
        u32 *p = lbl_801FF7D4 + arg0;
        s32 *q = lbl_801FF7F8 + arg0;
        do {
            n--;
            switch (fn_8010D4B4(arg0, p)) {
            case 0:
                n = 0;
                if (*p != 0x2000) {
                    *q = 5;
                } else {
                    *q = 0;
                }
                break;
            case -1:
                *q = 2;
                break;
            case -2:
            case -128:
            default:
                *q = 4;
                n = 0;
                break;
            }
        } while (n != 0);
        return *p;
    }
}

u16 fn_800BDF24(s32 arg0) {
    extern M2C_UNK lbl_801FF7E4;
    extern M2C_UNK lbl_801FF7F8;
    s32 fn_8010D3A8(s32, u16 *);
    s32 *temp_r30;
    s32 var_r28;
    u16 *temp_r29;

    temp_r29 = (u16 *)((char *)&lbl_801FF7E4 + (arg0 * 2));
    var_r28 = 0x7FFFFFFF;
    temp_r30 = (s32 *)(&lbl_801FF7F8 + arg0 * 4);
    do {
        var_r28 -= 1;
        switch (fn_8010D3A8(arg0, temp_r29)) {
        case 0:
            *temp_r30 = 0;
            var_r28 = 0;
            break;
        case -1:
            *temp_r30 = 2;
            break;
        default:
        case -2:
        case -128:
            *temp_r29 = 0xFFFF;
            var_r28 = 0;
            *temp_r30 = 6;
            break;
        }
    } while (var_r28 != 0);
    return *temp_r29;
}

void fn_800BDFE8(s32 arg0) {
    extern char lbl_801FF7C8;
    extern char lbl_801FF7F8;
    s32 *temp_r30;
    s32 *temp_r31;
    s32 temp_r29;
    s32 temp_r3;
    s32 var_r28;

    temp_r29 = arg0 * 4;
    temp_r30 = (s32 *)(&lbl_801FF7C8 + temp_r29);
    var_r28 = 0x7FFFFFFF;
    if (*temp_r30 & 4) {
        fn_800BE6C8(arg0);
    }
    temp_r31 = (s32 *)(&lbl_801FF7F8 + temp_r29);
    do {
        var_r28 -= 1;
        temp_r3 = fn_801107E0(arg0);
        switch (temp_r3) {
        case 0:
        case -3:
            var_r28 = 0;
            *temp_r30 &= ~2;
            *temp_r31 = 0;
            break;
        case -1:
            *temp_r31 = 2;
            break;
        default:
        case -2:
        case -128:
            *temp_r31 = 1;
            var_r28 = 0;
            break;
        }
    } while (var_r28 != 0);
}

s32 fn_800BE0BC(s32 arg0) {
    extern s32 fn_80111028(s32, s32);
    extern s32 fn_8010D228(s32);
    extern void fn_800BDDAC(s32, s32);
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 var_r26;
    s32 var_r27;
    s32 var_r28;
    s32 *temp_r30;
    s32 *temp_r29;
    s32 t;

    var_r26 = 0x7FFFFFFF;
    temp_r30 = &lbl_801FF7F8[arg0];
    temp_r29 = &lbl_801FF7C8[arg0];
    var_r27 = 1;
    do {
        if (var_r27 != 0) {
            var_r28 = fn_80111028(arg0, 0);
        } else {
            var_r28 = fn_8010D228(arg0);
        }
        var_r26 -= 1;
        switch (var_r28) {
        case 0:
            if (var_r27 != 0) {
                var_r26 = 0x7FFFFFFF;
                var_r27 = 0;
                goto clear;
            }
            var_r26 = 0;
            fn_800BDDAC(arg0, 1);
            if (*temp_r30 != 0) {
                *temp_r30 = 0xD;
            } else {
                fn_800BDDAC(arg0, 0);
                t = *temp_r30;
                if (t != 0) {
                    if (t == 4) {
                        *temp_r30 = 0xE;
                    } else {
                        *temp_r30 = 0xF;
                    }
                } else {
clear:
                    *temp_r29 &= ~0x10;
                    *temp_r30 = 0;
                }
            }
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -5:
            *temp_r29 |= 0x10;
        default:
        case -3:
        case -128:
            *temp_r30 = 1;
            var_r26 = 0;
            break;
        }
    } while (var_r26 != 0);
    return var_r28;
}

void fn_800BE228(s32 arg0) {
    extern s32 fn_8010D228(s32);
    extern s32 fn_8010FF98(s32, s32);
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r30;
    s32 *temp_r29;
    s32 var_r28;
    s32 var_r27;
    s32 var_r3;

    var_r27 = 0x7FFFFFFF;
    temp_r30 = &lbl_801FF7F8[arg0];
    temp_r29 = &lbl_801FF7C8[arg0];
    var_r28 = 1;
    do {
        if (var_r28 != 0) {
            var_r3 = fn_8010FF98(arg0, 0);
        } else {
            var_r3 = fn_8010D228(arg0);
        }
        var_r27 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r28 != 0) {
                var_r27 = 0x7FFFFFFF;
                var_r28 = 0;
            } else {
                var_r27 = 0;
            }
            *temp_r30 = 0;
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -6:
            *temp_r29 |= 0x10;
        default:
        case -3:
        case -13:
        case -128:
            *temp_r30 = 1;
            var_r27 = 0;
            break;
        }
    } while (var_r27 != 0);
}

void fn_800BE328(s32 arg0, s32 arg1) {
    extern s32 fn_801112F0(s32, s32, void *);
    extern char lbl_801C62B8[];
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r26;
    s32 *temp_r27;
    s32 *temp_r28;
    s32 var_r25;
    s32 *temp_r29;

    temp_r29 = (s32 *)(lbl_801C62B8 + arg0 * 0x14);
    var_r25 = 0x7FFFFFFF;
    temp_r28 = &lbl_801FF7F8[arg0];
    temp_r27 = &lbl_801FF7E8[arg0];
    temp_r26 = &lbl_801FF7C8[arg0];
    do {
        var_r25 -= 1;
        switch (fn_801112F0(arg0, arg1, temp_r29)) {
        case -4:
            *temp_r28 = 0x10;
            var_r25 = 0;
            break;
        case 0:
            var_r25 = 0;
            *temp_r27 = temp_r29[1];
            *temp_r26 |= 4;
            *temp_r28 = 0;
            break;
        case -1:
            *temp_r28 = 2;
            break;
        case -6:
            *temp_r26 |= 0x10;
        default:
        case -2:
        case -10:
        case -13:
        case -128:
            *temp_r28 = 1;
            var_r25 = 0;
            break;
        }
    } while (var_r25 != 0);
}

void fn_800BE454(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 fn_8010D258(s32, u32 *, s32 *);
    u32 sp14;
    s32 sp10;
    s32 var_r28;
    s32 *temp_r31;
    s32 *temp_r30;

    var_r28 = 0x7FFFFFFF;
    temp_r31 = &lbl_801FF7C8[arg0];
    temp_r30 = &lbl_801FF7F8[arg0];
    do {
        var_r28 -= 1;
        switch (fn_8010D258(arg0, &sp14, &sp10)) {
        case 0:
            var_r28 = 0;
            if (sp10 <= 0) {
                *temp_r31 |= 8;
                *temp_r30 = 0x11;
            } else if (sp14 < (u32)(arg1 << 13)) {
                *temp_r31 |= 8;
                *temp_r30 = 0x12;
            } else {
                *temp_r30 = 0;
            }
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -6:
            *temp_r31 |= 0x10;
        default:
        case -3:
        case -128:
            *temp_r30 = 1;
            var_r28 = 0;
            break;
        }
    } while (var_r28 != 0);
}

s32 fn_800BE6C8(s32 arg0) {
    extern s32 fn_80111468(void *);
    extern s32 lbl_801C62B8[];
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r31;
    void *temp_r30;
    s32 *temp_r29;
    s32 *temp_r28;
    s32 var_r27;
    s32 temp_r3;

    temp_r31 = &lbl_801FF7C8[arg0];
    var_r27 = 0x7FFFFFFF;
    if (!(*temp_r31 & 4)) {
        lbl_801FF7F8[arg0] = 0x13;
        return 0;
    }
    temp_r30 = (char *)lbl_801C62B8 + arg0 * 0x14;
    temp_r29 = &lbl_801FF7E8[arg0];
    temp_r28 = &lbl_801FF7F8[arg0];
    do {
        var_r27 -= 1;
        temp_r3 = fn_80111468(temp_r30);
        switch (temp_r3) {
        case 0:
            *temp_r29 = -1;
            var_r27 = 0;
            *temp_r31 &= ~4;
            *temp_r28 = 0;
            break;
        case -1:
            *temp_r28 = 2;
            break;
        default:
        case -2:
        case -128:
            *temp_r28 = 1;
            var_r27 = 0;
            break;
        }
    } while (var_r27 != 0);
    return temp_r3;
}

void fn_800BE7BC(s32 arg0, s32 arg1) {
    extern s32 fn_8010D228(s32);
    extern s32 fn_8011201C(s32, s32, s32);
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r30;
    s32 var_r29;
    s32 var_r28;
    s32 var_r3;

    var_r28 = 0x7FFFFFFF;
    temp_r30 = &lbl_801FF7F8[arg0];
    var_r29 = 1;
    do {
        if (var_r29 != 0) {
            var_r3 = fn_8011201C(arg0, arg1, 0);
        } else {
            var_r3 = fn_8010D228(arg0);
        }
        var_r28 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r29 != 0) {
                var_r28 = 0x7FFFFFFF;
                var_r29 = 0;
            } else {
                var_r28 = 0;
            }
            *temp_r30 = 0;
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -2:
        default:
        case -10:
        case -128:
            *temp_r30 = 1;
            var_r28 = 0;
            break;
        }
    } while (var_r28 != 0);
}

extern char lbl_801C62B8[];
extern M2C_UNK lbl_801FF7C8;
extern M2C_UNK lbl_801FF7D4;
extern M2C_UNK lbl_801FF7F8;
s32 fn_8010D228(s32);
s32 fn_8010D258(s32, s32, s32);
void fn_800BEDA4(void *, s32);
s32 fn_80112450(s32, s32, void *, s32);
extern M2C_UNK lbl_801FF7E8;
s32 fn_80111AFC(void *, s32, s32, s32, s32);
s32 fn_800BE8A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r30;
    char *ptr;
    s32 temp_r28;
    s32 *temp_r27;
    s32 *temp_r26;
    s32 var_r25;
    s32 var_r24;
    s32 temp_r23;
    s32 temp_r22;
    s32 temp_r8;
    s32 var_r3;

    var_r24 = 0x7FFFFFFF;
    var_r25 = 1;
    if (arg1 & 0x1F) {
        *(s32 *)(&lbl_801FF7F8 + arg0) = 0x14;
        return 0;
    }
    temp_r8 = *(s32 *)(&lbl_801FF7D4 + arg0);
    temp_r22 = arg2 * temp_r8;
    temp_r23 = arg3 * temp_r8;
    ptr = lbl_801C62B8 + arg0 * 0x14;
    temp_r30 = arg4 & 1;
    temp_r28 = arg4 & 2;
    temp_r27 = (s32 *)(&lbl_801FF7F8 + arg0);
    temp_r26 = (s32 *)(&lbl_801FF7C8 + arg0);
    do {
        if ((temp_r30 != 0) || (var_r25 == 0)) {
            var_r3 = fn_8010D228(arg0);
        } else {
            var_r3 = fn_80111AFC(ptr, arg1, temp_r22, temp_r23, 0);
        }
        var_r24 -= 1;
        switch (var_r3) {
        case 0:
            if ((var_r25 != 0) && (temp_r30 == 0) && (temp_r28 != 0)) {
                var_r24 = 0x7FFFFFFF;
                var_r25 = 0;
            } else {
                var_r24 = 0;
            }
            *temp_r27 = 0;
            break;
        case -1:
            *temp_r27 = 2;
            if (temp_r28 == 0) {
                var_r24 = 0;
            }
            break;
        case -5:
            *temp_r26 |= 0x10;
        default:
        case -9:
        case -14:
        case -128:
        case 1:
            *temp_r27 = 1;
            var_r24 = 0;
            break;
        }
    } while (var_r24 != 0);
    return var_r3;
}

s32 fn_800BEBA4(s32 arg0) {
    extern s32 fn_80112324(s32, s32, void *);
    extern M2C_UNK lbl_801FF7C8;
    extern M2C_UNK lbl_801FF7E8;
    extern M2C_UNK lbl_801FF7F8;
    s32 temp_r3;
    s32 *temp_r28;
    s32 *temp_r29;
    s32 var_r27;

    var_r27 = 0x7FFFFFFF;
    if (!(*(s32 *)(&lbl_801FF7C8 + arg0) & 4) || (temp_r28 = (s32 *)(&lbl_801FF7E8 + arg0), *temp_r28 == -1)) {
        *(s32 *)(&lbl_801FF7F8 + arg0) = 0x15;
        return 0;
    }
    temp_r29 = (s32 *)(&lbl_801FF7F8 + arg0);
    do {
        var_r27 -= 1;
        temp_r3 = fn_80112324(arg0, *temp_r28, lbl_801C61E0 + arg0 * 0x6C);
        switch (temp_r3) {
        case 0:
            *temp_r29 = 0;
            var_r27 = 0;
            break;
        case -1:
            *temp_r29 = 2;
            break;
        default:
        case -10:
        case -128:
            *temp_r29 = 1;
            var_r27 = 0;
            break;
        }
    } while (var_r27 != 0);
    return temp_r3;
}

void fn_800BECA4(s32 arg0) {
    s32 *temp_r29;
    s32 *temp_r28;
    s32 var_r27;
    s32 var_r26;
    s32 var_r3;

    var_r26 = 0x7FFFFFFF;
    var_r27 = 1;
    temp_r29 = (s32 *)(&lbl_801FF7E8 + arg0);
    temp_r28 = (s32 *)(&lbl_801FF7F8 + arg0);
    do {
        if (var_r27 != 0) {
            var_r3 = fn_80112450(arg0, *temp_r29, lbl_801C61E0 + arg0 * 0x6C, 0);
        } else {
            var_r3 = fn_8010D228(arg0);
        }
        var_r26 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r27 != 0) {
                var_r26 = 0x7FFFFFFF;
                var_r27 = 0;
            } else {
                var_r26 = 0;
            }
            *temp_r28 = 0;
            break;
        case -1:
            *temp_r28 = 2;
            break;
        case -2:
        default:
        case -10:
        case -128:
            *temp_r28 = 1;
            var_r26 = 0;
            break;
        }
    } while (var_r26 != 0);
}

s32 fn_800BF068(s32 arg0, void *arg1, u32 arg2, s32 arg3, s32 arg4) {
    s32 var_r8;
    s32 temp_r7;

    if (arg2 == 0U) {
        return 1;
    }
    var_r8 = 0x1C0;
    if (*(u32 *)((char *)arg1 + 0x144) != 0U) {
        if (*(u32 *)((char *)arg1 + 0x148) != 0U) {
            var_r8 = 0xFC0;
        } else {
            var_r8 = 0x19C0;
        }
    }
    if (*(u32 *)((char *)arg1 + 0x16C) != 0U) {
        var_r8 = (*(s32 *)((char *)arg1 + 0x140) << 10) + var_r8 + 0x200;
    } else {
        var_r8 = var_r8 + (*(s32 *)((char *)arg1 + 0x140) << 11);
    }
    if (var_r8 > arg4) {
        return var_r8 - arg4;
    }
    temp_r7 = arg0 * 0x6C;
    fn_800BEDA4(lbl_801C61E0 + temp_r7, temp_r7);
    return 0;
}

void fn_800BF110(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_r31;
    s32 *temp_r30;
    s32 var_r29;

    var_r29 = 0x7FFFFFFF;
    temp_r31 = (s32 *)(&lbl_801FF7F8 + arg0);
    temp_r30 = (s32 *)(&lbl_801FF7C8 + arg0);
    do {
        var_r29 -= 1;
        switch (fn_8010D258(arg0, arg1, arg2)) {
        case 0:
            *temp_r31 = 0;
            var_r29 = 0;
            break;
        case -1:
            *temp_r31 = 2;
            break;
        case -6:
            *temp_r30 |= 0x10;
        default:
        case -3:
        case -128:
            *temp_r31 = 1;
            var_r29 = 0;
            break;
        }
    } while (var_r29 != 0);
}

s32 fn_800BF1E8(s32 arg0) {
    extern s32 lbl_801FED98;
    lbl_801FED98 &= arg0;
    return lbl_801FED98;
}

s32 fn_800BF1FC(s32 arg0) {
    extern s32 lbl_801FED98;
    return lbl_801FED98 & arg0;
}

u32 fn_800BF208(s32 arg0) {
    s32 var_r4 = 0x1C0;
    switch (arg0 & 3) {
    case 1:
        var_r4 = 0x19C0;
        break;
    case 2:
        var_r4 = 0xFC0;
        break;
    case 3:
        var_r4 = 0x19C0;
        break;
    }
    switch (arg0 & 0xF0) {
    default:
        var_r4 += 0x800;
        break;
    case 16:
        var_r4 += 0x2200;
        break;
    case 32:
        var_r4 += 0x2000;
        break;
    }
    return (u32) (var_r4 + 0x1FFF) >> 13;
}

typedef struct { u8 p[0x320]; u32 h[2]; u8 q[0x74]; } Tbl80197A98;
extern Tbl80197A98 lbl_80197A98;
void fn_800BF6CC(s32 arg0, s32 arg1);
s32 fn_800C52C8(void *arg0, s32 arg1);
s32 fn_800BF5A8(u8 *arg0) {
    s32 i;
    s32 **r;
    s32 k = 0;
    s32 z = 0;
    u32 *b = (u32 *)&lbl_80197A98;
    *(s32 *)(arg0 + 0x144) = z;
    *(s32 *)(arg0 + 0x148) = z;
    fn_800BF6CC((s32)&lbl_80197A98 + 0x39C, k);
    if (b[200] == 0) return 0;
    r = (s32 **)fn_800C52C8((void *)b[k + 200], 0);
    if (r == 0) return 0;
    k = 1;
    *(s32 *)(arg0 + 0x144) = (*r)[2];
    *(s32 *)(arg0 + 0x148) = z;
    fn_800BF6CC((s32)&lbl_80197A98 + 0x3AC, k);
    if (b[201] == 0) return 0;
    *(s32 *)(arg0 + 0x140) = 8;
    for (i = 0; i < *(s32 *)(arg0 + 0x140); i++) {
        r = (s32 **)fn_800C52C8((void *)b[k + 200], i);
        if (r == 0) return 0;
        *(s32 *)(arg0 + 0x14C + i * 4) = (*r)[2];
    }
    *(s32 *)(arg0 + 0x16C) = r[1][2];
    return 0x5555;
}

void fn_800C5284(s32 *, s32);
void fn_800BF6CC(s32 arg0, s32 arg1) {
    if (arg1 < 4 && (u32) lbl_80197DB8[arg1] == 0) {
        fn_800C5284(&lbl_80197DB8[arg1], arg0);
    }
}

extern s32 lbl_80197DB8[];
extern char fn_800BFDD4[];
void fn_800C52D8(s32 *, s32);
void fn_800BF718(void) {
    s32 i;
    for (i = 2; i < 4; i++) {
        fn_800C52D8(&lbl_80197DB8[i], i);
    }
}

void fn_800C0414(s32 arg0) {
    s32 *p = fn_80007F88(0x13, fn_800BFDD4, 0x38);
    p[0] = 0;
    p[1] = arg0;
}

extern char fn_800C0D64[];
void fn_800C1678(s32 arg0) {
    s32 *p = fn_80007F88(0x13, fn_800C0D64, 0x38);
    p[0] = 0;
    p[1] = arg0;
}

extern s32 fn_800BDA80(s32);
extern s32 fn_800C3F88(s32);
extern void fn_800BDFE8(s32);
extern void fn_800C4480(s32, s32, s32);
#pragma inline_depth(0)
s32 fn_800C16C0(S800C16C0 *s, u32 cmd, s32 *p) {
    s16 t;
    s32 r;
    s32 v;
    switch (cmd) {
    case 0:
        if (fn_800BDA80(0)) {
            s->f8 = 0;
            return 1;
        }
        s->f8 = 30;
        fn_800C4480(0, 0x28, 8);
        fn_800C4480(0, 0x15, 0);
        s->f0++;
        break;
    case 1:
        t = s->f8 - 1;
        s->f8 = t;
        if (t <= 0) {
            s->f0++;
        } else {
            fn_800C4480(0, 0x28, 8);
            fn_800C4480(0, 0x15, 0);
        }
        break;
    case 2:
        if (fn_800BDA80(0)) {
            s->f8 = 0;
            return 1;
        }
        fn_800C4480(0, 0x28, 8);
        fn_800C4480(0, 0x15, 0);
        r = fn_800C3F88(0);
        *p = r;
        if (r) {
            s->f0 += 10;
        } else {
            fn_800BDFE8(0);
            s->f0 += 6;
        }
        s->f8 = 0x78;
        break;
    case 8:
        if (fn_800BDA80(0)) {
            s->f8 = 0;
            return 1;
        }
        fn_800C4480(0, 0x2a, 8);
        v = s->f8;
        if (v != 0) {
            t = v - 1;
            s->f8 = t;
            if (t > 0) {
                break;
            }
        }
        s->f8 = 30;
        return -1;
    case 12:
        if (fn_800BDA80(0)) {
            s->f8 = 0;
            return 1;
        }
        if (*p == 0x46) {
            return 2;
        }
        fn_800C4480(0, *p, 8);
        v = s->f8;
        if (v != 0) {
            t = v - 1;
            s->f8 = t;
            if (t > 0) {
                break;
            }
        }
        s->f8 = 30;
        return -1;
    }
    return 0;
}
#pragma inline_depth(1000)
s32 fn_800C3D4C(u8 *arg0, u32 arg1) {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < arg1; i++) {
        sum += arg0[i];
    }
    return sum;
}

s32 fn_800C3DD0(void) {
    s32 fn_800BD940();
    if (fn_800BD940() == 1) {
        return 0;
    }
    return 1;
}

s32 fn_800C3E04(void) {
    s32 fn_800BD9B0();
    if (fn_800BD9B0() == 1) {
        return 0;
    }
    return 1;
}

s32 fn_800C3E38(s32 arg0) {
    s32 fn_800BDA5C(void);
    s32 fn_800BDB00(s32);
    s32 fn_800BDB24(s32);
    s32 fn_800BDB78(s32);
    s32 fn_800BDDAC(s32, s32);
    s32 e;
    s32 i;
    if (fn_800BDA5C() != 0) {
        return 0x42;
    }
    e = fn_800BDB78(arg0);
    switch (fn_800BDB24(arg0)) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        if (fn_800BDB00(arg0) != 0) {
            switch (e) {
            default:
                return 0x42;
            case -2:
                return 0x45;
            case -5:
                return 0x46;
            }
        }
        switch (e) {
        default:
            return 0x2e;
        case -0xd:
            return 0x44;
        }
    case 7:
        return 0x42;
    case 8:
        i = 0;
        do {
            if (fn_800BDDAC(arg0, 1) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
    case 9:
    case 11:
        i = 0;
        do {
            if (fn_800BDDAC(arg0, 0) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
        return 0;
    case 10:
    case 12:
        return 0x47;
    }
}

s32 fn_800C3F88(s32 arg0) {
    s32 fn_800BDB00(s32);
    s32 fn_800BDB24(s32);
    s32 fn_800BDDAC(s32, s32);
    s32 fn_800BE0BC(s32);
    s32 e;
    s32 i;
    if (fn_800BDB00(arg0) != 0) {
        return 0x42;
    }
    e = fn_800BE0BC(arg0);
    switch (fn_800BDB24(arg0)) {
    case 0:
        return 0;
    case 1:
    default:
        if (e != -5) {
            return 0x42;
        }
        return 0x46;
    case 13:
        i = 0;
        do {
            if (fn_800BDDAC(arg0, 1) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
    case 14:
        i = 0;
        do {
            if (fn_800BDDAC(arg0, 0) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
        return 0;
    case 15:
        return 0x47;
    }
}

s32 fn_800C40A8(s32 arg0) {
    s32 fn_800BDB24(s32);
    s32 fn_800BE228(void);
    s32 e = fn_800BE228();
    switch (fn_800BDB24(arg0)) {
    case 0:
        return 0;
    case 1:
    default:
        switch (e) {
        case -3:
            return 0x42;
        case -6:
        case -128:
        default:
            return 0x43;
        case -13:
            return 0x44;
        }
    }
}

s32 fn_800C414C(s32 arg0) {
    s32 fn_800BDB24(s32);
    s32 fn_800BE328(void);
    s32 pad[2];
    s32 e = fn_800BE328();
    switch (fn_800BDB24(arg0)) {
    case 0:
        return 0;
    case 0x10:
        return 0x23;
    case 1:
    default:
        switch (e) {
        case -10:
        case -3:
        case -128:
        default:
            return 0x42;
        case -6:
            return 0x43;
        case -13:
            return 0x44;
        }
    }
}

s32 fn_800C420C(s32 arg0) {
    int fn_800BE570();
    s32 var_r31;

    var_r31 = fn_800BE570();
    switch (fn_800BDB24(arg0)) {
    case 0:
        var_r31 = 0;
        break;
    default:
    case 1:
        switch (var_r31) {
        case -3:
        case -12:
        case -128:
            var_r31 = 0x42;
            break;
        case -8:
            var_r31 = 0x38;
            break;
        case -9:
            var_r31 = 0x3A;
            break;
        case -5:
            var_r31 = 0x46;
            break;
        case -4:
        case -6:
            break;
        }
        break;
    }
    return var_r31;
}

s32 fn_800BE8A4(s32, s32, s32, s32, s32);
s32 fn_800BE570();
s32 fn_800BEA24(s32, s32, s32, s32, s32);
void fn_800C42E0(s32 a, s32 b, s32 c, s32 d) {
    fn_800BE8A4(a, b, c, d, 0);
}

s32 fn_800BE8A4(s32, s32, s32, s32, s32);
s32 fn_800BE570();
s32 fn_800BEA24(s32, s32, s32, s32, s32);
s32 fn_800C4304(s32 a, s32 b, s32 c, s32 d) {
    s32 r = fn_800BE8A4(a, b, c, d, 1);
    s32 ret;
    switch (fn_800BDB24(a)) {
    case 0:
        ret = 0;
        break;
    case 2:
        ret = 0x16;
        break;
    default:
    case 1:
        switch (r) {
        case -5:
            ret = 0x46;
            break;
        case -14:
        case -128:
        default:
            ret = 0x1A;
            break;
        }
        break;
    }
    return ret;
}

void fn_800C43B0(s32 a, s32 b, s32 c, s32 d) {
    fn_800BEA24(a, b, c, d, 0);
}

s32 fn_800BE8A4(s32, s32, s32, s32, s32);
s32 fn_800BE570();
s32 fn_800BEA24(s32, s32, s32, s32, s32);
s32 fn_800C43D4(s32 a, s32 b, s32 c, s32 d) {
    s32 r = fn_800BEA24(a, b, c, d, 1);
    s32 ret;
    switch (fn_800BDB24(a)) {
    case 0:
        ret = 0;
        break;
    case 2:
        ret = 0x16;
        break;
    default:
    case 1:
        switch (r) {
        case -5:
            ret = 0x46;
            break;
        case -14:
        case -128:
        default:
            ret = 0x1F;
            break;
        }
        break;
    }
    return ret;
}

extern char lbl_80198E6C[];
extern char lbl_80198E78[];
extern void fn_800F8BAC(char *, int, char *, ...);
void fn_800C5158(RelocHdr2 *hdr) {
    u16 i;
    if (hdr->magic != 0x20AF30) {
        fn_800F8BAC(lbl_80198E6C, 0x1008, lbl_80198E78);
    }
    hdr->table = (RelocPair *)((u32)hdr->table + (u32)hdr);
    for (i = 0; i < hdr->count; i++) {
        if (hdr->table[i].a != 0) {
            hdr->table[i].a = (RelocA *)((u32)hdr + (u32)hdr->table[i].a);
            if (hdr->table[i].a->flag == 0) {
                hdr->table[i].a->ptr = (u32)hdr + hdr->table[i].a->ptr;
                hdr->table[i].a->flag = 1;
            }
        }
        if (hdr->table[i].b != 0) {
            hdr->table[i].b = (RelocB *)((u32)hdr + (u32)hdr->table[i].b);
            if (hdr->table[i].b->flag == 0) {
                hdr->table[i].b->ptr = (u32)hdr + hdr->table[i].b->ptr;
                hdr->table[i].b->flag = 1;
            }
        }
    }
}

void fn_800C5284(s32 *arg0, s32 arg1) {
    void fn_800C5158(s32);
    *arg0 = fn_8000BC78(arg1);
    if ((u32)*arg0 != 0) {
        fn_800C5158(*arg0);
    }
}

s32 fn_800C52C8(void *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 8) + (arg1 * 8);
}

void fn_800C52D8(s32 *arg0, s32 arg1) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    if ((u32)*arg0 != 0) {
        fn_800077F8(lbl_801A8760, *arg0);
        *arg0 = 0;
    }
}

void fn_800C5320(f32 *out, s32 x, s32 y) {
    s32 b, a;
    a = (x + 2) >> 2;
    b = (y + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[a & 0x3FFF];
    out[2] = lbl_801FF46C[(a + 0x1000) & 0x3FFF] * lbl_801FF46C[b & 0x3FFF];
}

extern f32 lbl_80201300;
void fn_800C5380(f32 *out, f32 x, f32 y) {
    s32 xi = (s32)(lbl_80201300 * x);
    s32 yi = (s32)(lbl_80201300 * y);
    s32 a = (xi + 2) >> 2;
    s32 b = (yi + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
}

void fn_800C540C(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
}

#pragma dont_inline on
void fn_800C546C(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    s32 b;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    b = (y + 2) >> 2;
    out[1] = s * lbl_801FF46C[b & 0x3FFF];
    out[2] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
}
#pragma dont_inline reset

void fn_800C54CC(void *arg0, void *arg1, void *arg2, f32 farg0) {
    extern f32 lbl_80201318;
    f32 temp_f3;

    temp_f3 = lbl_80201318 - farg0;
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 0)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 0)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 4)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 4)));
}

void fn_800C5500(f32 *out, f32 *in) {
    extern f32 fn_80103BF4(void *);
    extern f32 lbl_80201304;
    extern f32 lbl_80201318;
    extern f32 lbl_8020131C;
    V3C5500 a, c, b;
    V3C5500 *pa = &a;
    f32 len;
    f32 y;
    pa->x = in[0];
    pa->y = in[1];
    pa->z = in[2];
    y = pa->y;
    *(u32 *)&y &= 0x7FFFFFFF;
    if (y > lbl_8020131C) {
        c.x = lbl_80201318;
        c.y = lbl_80201304;
        c.z = lbl_80201304;
    } else {
        c.x = lbl_80201304;
        c.y = lbl_80201318;
        c.z = lbl_80201304;
    }
    cross_C5500(&c, pa, &c);
    len = fn_80103BF4(&c);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        c.x *= len; c.y *= len; c.z *= len;
    }
    cross_C5500(&c, pa, &b);
    len = fn_80103BF4(&b);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        b.x *= len; b.y *= len; b.z *= len;
    }
    out[0] = c.x; out[4] = c.y; out[8] = c.z;
    out[1] = pa->x; out[5] = pa->y; out[9] = pa->z;
    out[2] = b.x; out[6] = b.y; out[10] = b.z;
}

void fn_800C56D0(f32 *arg0, f32 *arg1) {
    extern f32 fn_80103BF4(void *);
    extern f32 lbl_80201304;
    extern f32 lbl_80201318;
    extern f32 lbl_8020131C;
    V3_c56 c, a, b;
    f32 ab;
    f32 len;
    f32 t;

    len = fn_80103BF4(arg1);
    if (lbl_80201304 != len) {
        t = lbl_80201318 / len;
        c.x = arg1[0] * t;
        c.y = arg1[1] * t;
        c.z = arg1[2] * t;
    }
    ab = c.y;
    *(u32 *)&ab &= 0x7FFFFFFF;
    if (ab > lbl_8020131C) {
        a.x = lbl_80201318;
        a.y = lbl_80201304;
        a.z = lbl_80201304;
    } else {
        a.x = lbl_80201304;
        a.y = lbl_80201318;
        a.z = lbl_80201304;
    }
    cross_c56(&a, &c, &a);
    len = fn_80103BF4(&a);
    if (lbl_80201304 != len) {
        t = lbl_80201318 / len;
        a.x *= t;
        a.y *= t;
        a.z *= t;
    }
    cross_c56(&a, &c, &b);
    len = fn_80103BF4(&b);
    if (lbl_80201304 != len) {
        t = lbl_80201318 / len;
        b.x *= t;
        b.y *= t;
        b.z *= t;
    }
    arg0[0] = a.x;
    arg0[4] = a.y;
    arg0[8] = a.z;
    arg0[1] = c.x;
    arg0[5] = c.y;
    arg0[9] = c.z;
    arg0[2] = b.x;
    arg0[6] = b.y;
    arg0[10] = b.z;
}

s32 fn_800C5B7C(void *arg0, F7Src *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32)arg1->recs[arg2].p + 0x44;
}

s32 fn_800C5BC4(void *arg0, F7Src *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32)arg1->recs[arg2].p;
}

void fn_800C5C08(EObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check(o)) {
            fn_8014D598(o);
        }
    }
}

void fn_800C5DA4(EOwner *, s32);
void fn_800C5C74(EOwner *p) {
    s32 off, i;
    EObj *o;
    ESlot *s;
    fn_800C5DA4(p, 0);
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x08000000)) {
        if (p->flags & 0x20) {
            fn_80149E88(p->f30, fn_800C5C08, 0);
        } else if (p->flags & 0x10) {
            i = 0;
            off = 0;
            for (; i < p->count; i++) {
                o = *(EObj **)((char *)p->slots + off + 0xA8);
                if (o != NULL) {
                    if (o != NULL) {
                        if (eobj_check(o)) {
                            fn_8014D598(o);
                        }
                    }
                }
                off += 0xB4;
            }
        }
    }
    if (p->slots != NULL) {
        s = p->slots;
        if (*(void **)((char *)s + 0xA8) != NULL) {
            fn_80102FB0(*(char **)((char *)s + 0xA8) + 0x44, (char *)p + 0x6C);
        }
    }
}

void fn_800C5DA4(EOwner *p, s32 arg1) {
    s32 off, i;
    ESlot *s;
    EObj *o;
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x08000000)) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            s = (ESlot *)((char *)p->slots + off);
            o = s->obj;
            if (o != NULL) {
                if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                    s->flags &= ~0x1C0;
                    if (o != NULL) {
                        if (!eobj_check3(o)) {
                            fn_8014D808(o);
                        }
                    }
                }
            }
            off += 0xB4;
        }
    }
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x10000000)) {
        if (p->flags & 0x40) {
            fn_8014B2F0(p->f30);
        } else {
            fn_80149CB0(p->f30);
        }
    }
}

s32 fn_800C5ED8(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_80007108(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern s32 fn_8000AD80(void *);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800C6044(void);
    extern void fn_800C6074(void);
    extern void fn_800C9A70(void);
    extern void fn_800C9AA4(void);
    extern u8 fn_801507F8(void);
    extern void fn_80163388(void);

    fn_800C9A70();
    fn_8000AC94(0);
    fn_80007420(0);
    fn_8000709C();
    fn_800C6044();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(u32 *)(lbl_801A8D78 + 0x3C) = fn_801507F8();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                fn_800083E8(1);
                *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
            }
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_80007108();
        *(u32 *)(lbl_801A8D78 + 0x3C) = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            fn_800083E8(1);
            *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        }
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800072EC();
    }
    fn_800C6074();
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800C9AA4();
    fn_8000EDFC(0xFF, 0x10000);
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

extern void fn_800C8E70(void);
extern void fn_800C6144(void);
extern void fn_800C6B20(void);
extern void fn_800C6BA4(void);
extern void fn_800C6E5C(void);
extern void fn_8016C370(int);
void fn_800C6044(void) {
    fn_800C8E70();
    fn_800C6144();
    fn_800C6B20();
    fn_800C6BA4();
    fn_800C6E5C();
}

void fn_800C6074(void) {
    u8 *p;
    while ((void *)lbl_801FFFEC[0x28 / 4] != 0) {
        fn_8016247C();
    }
    while ((p = (u8 *)lbl_801FFFEC[0x2C / 4]) != 0) {
        fn_8016C370(0);
        p[6] = 0xFF;
        fn_8016247C(p);
    }
    while ((void *)lbl_801FFFEC[0x30 / 4] != 0) {
        fn_8016247C();
    }
    while ((void *)lbl_801FFFEC[0x34 / 4] != 0) {
        fn_8016247C();
    }
    while ((void *)lbl_801FFFEC[0x38 / 4] != 0) {
        fn_8016247C();
    }
    while ((void *)lbl_801FFFEC[0x40 / 4] != 0) {
        fn_8016247C();
    }
}

extern char lbl_801997B0[], lbl_801FEE10;
extern f32 fn_800F0344(f32);
extern f32 fn_800F04D8(f32);
extern f32 lbl_80201304, lbl_80201308, lbl_80201320, lbl_80201324;
extern void fn_800C631C(void), fn_800C6800(void);
extern void fn_800C679C(void *);
extern void fn_800C6AF4(s32);
void fn_800C6144(void) {
    f32 v[3];
    char *o;
    char *p;
    int r;
    o = (char *)fn_801623A4(0xC, 0xB, 0);
    r = fn_80145544((s32)lbl_801997B0);
    fn_801631CC((s32)o, lbl_8020000B, r);
    fn_80162AD4(o, fn_800C679C, 0);
    p = (char *)fn_80007870(lbl_801A8760, 0x2C);
    memset(p, 0, 0x2C);
    fn_80163294(o, 4, fn_800C6AF4, p);
    fn_800C8FB4(1, &lbl_801FEE10, o, fn_800C631C, 0);
    *(int *)(o + 0x24) = 0x40107C00;
    *(int *)(o + 0x20) = 0;
    *(f32 *)(p + 8) = lbl_80201304;
    *(f32 *)(p + 0xC) = lbl_80201320;
    *(f32 *)(p + 0x10) = lbl_80201324;
    v[0] = fn_800F0344(lbl_80201308 * *(f32 *)(p + 8)) * fn_800F0344(lbl_80201308 * *(f32 *)(p + 0xC));
    v[1] = fn_800F04D8(lbl_80201308 * *(f32 *)(p + 8));
    v[2] = fn_800F0344(lbl_80201308 * *(f32 *)(p + 8)) * fn_800F04D8(lbl_80201308 * *(f32 *)(p + 0xC));
    fn_80103B7C(v, v, *(f32 *)(p + 0x10));
    fn_80103B34(p + 0x20, v, p + 0x14);
    fn_80143814(r, (f32 *)(p + 0x14));
    fn_8014373C(r, (f32 *)(p + 0x20));
    fn_801628D4(fn_801623A4(0xC, 0xB, 0), fn_800C6800, 0xC, 0);
    fn_8016C370(r);
}

void fn_800C679C(void *arg0) {
    M2C_UNK fn_800C9458(void *);
    M2C_UNK fn_8013D240(M2C_UNK);
    s32 fn_801434BC(s32);
    M2C_UNK fn_8014366C();
    M2C_UNK fn_8016351C(void *, M2C_UNK);
    s32 temp_r31;
    s32 pad[2];

    temp_r31 = *(s32 *)((u8 *)arg0 + 0x28);
    fn_8013D240(-1);
    if (fn_801434BC(temp_r31) != 0) {
        fn_8016351C(arg0, 7);
        fn_8014366C();
        fn_800C9458(arg0);
    }
}

void fn_800C6AF4(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C6B20(void) {
    extern char lbl_8019982C[];
    extern u8 lbl_8020000A;
    void *fn_801623A4(s32, s32, s32);
    s32 fn_80142634(void *);
    void fn_801631CC(void *, u8, s32);
    void fn_801628D4(void *, void *, s32, s32);
    void fn_80141AB0(s32);
    void fn_8016368C();
    void *a;
    s32 n;
    a = fn_801623A4(0xD, 0xC, 0);
    n = fn_80142634(lbl_8019982C);
    fn_801631CC(a, lbl_8020000A, n);
    fn_801628D4(a, fn_8016368C, 0xA, 0);
    fn_80141AB0(n);
}

void fn_800C6BA4(void) {
    M2C_UNK fn_800C6BC4();
    fn_800C6BC4();
}

void fn_800C6BC4(void) {
    void *fn_801623A4(s32, s32, s32);
    void fn_801628D4(void *, void *, s32, s32);
    void fn_800C6C04();
    void *a = fn_801623A4(0xE, 0xD, 0);
    fn_801628D4(a, fn_800C6C04, 0xB, 0);
}

void fn_800C6E5C(void) {
    M2C_UNK fn_800C6E84();
    M2C_UNK fn_800C8A90();
    M2C_UNK fn_800C8B94();
    fn_800C6E84();
    fn_800C8A90();
    fn_800C8B94();
}

void fn_800C6E84(void) {
    extern char lbl_801A8760[];
    extern char lbl_80199848[];
    extern char lbl_801FEE38;
    void *fn_80007870(void *, s32);
    void fn_800C8FB4(s32, void *, void *, void *, void *);
    void fn_800EF0E8(void *, void *);
    void *memset(void *, s32, u32);
    void fn_800C6F04();
    void fn_800C732C();
    char *p = fn_80007870(lbl_801A8760, 0x2D0);
    fn_800C8FB4(0, lbl_80199848, p, fn_800C6F04, fn_800C732C);
    memset(p, 0, 0x2D0);
    fn_800EF0E8(p + *(s32 *)(p + 0x240) * 0x18, &lbl_801FEE38);
}

void fn_800C732C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

extern void fn_800C87AC(void *, s32);
extern void fn_800C77A8();
extern void fn_800C882C();
typedef s32 (*Fn3)(void *, s32, s32);
void fn_800C75D4(s32 arg0, s32 arg1, f32 *arg2) {
    s32 *h;
    Obj75D4 *o;
    s32 i;
    s32 *p;
    s32 j;
    f32 *v;
    h = fn_80010210((void *)(arg0 + 0x258), 0, 0);
    if (h == 0) return;
    if (fn_8001066C(h, arg1) == 0) {
        fn_80010494((u32)h);
    }
    for (i = 0; i < arg1; i++) {
        o = (Obj75D4 *)fn_80010700(h, -1);
        o->flags |= 0x20000;
        o->flags &= ~1;
        o->unk2C = fn_801623A4(0xE, 0xD, 0);
        fn_801631CC(o->unk2C, lbl_80200009, o->unk30);
        fn_801628D4(o->unk2C, fn_800C87AC, 0xB, 0);
        p = (s32 *)fn_80007870(lbl_801A8760, 0x38);
        memset(p, 0, 0x38);
        p[0] = (s32)o;
        p[1] = fn_800C8FB4(2, (void *)(arg0 + 0x258), p, fn_800C77A8, fn_800C882C);
        o->flags |= 0x40;
        fn_80013C70(o, 0);
        if (o->count != 0) {
            o->arr->flags |= 0x1E4;
            o->arr->flags &= ~0xA;
            v = (f32 *)((u8 *)o->arr + 0x74);
            v[3] = arg2[0];
            v[7] = arg2[1];
            v[11] = arg2[2];
            for (j = 1; j < o->count; j++) {
                *(u32 *)((u8 *)o->arr + j * 0xB4) |= 6;
            }
        }
    }
}

void fn_800C8034(u32 *p, s32 arg1, s32 *arg2) {
    extern char lbl_80198EC0[];
    extern void fn_800C81D8(void *, s32, s32 *);
    extern void fn_800C83AC(void *, s32, s32 *);
    extern void fn_800C84A0(void *, s32, s32 *);
    char *s = lbl_80198EC0;
    fn_80008924(s + 0xC3C);
    *arg2 += 1;
    fn_80008924(s + 0xC4C, p[1]);
    *arg2 += 1;
    fn_80008924(s + 0xC60, p[2]);
    *arg2 += 1;
    fn_80008924(s + 0xC74, p[3]);
    *arg2 += 1;
    fn_80008924(s + 0xC88, p[4]);
    *arg2 += 1;
    fn_80008924(s + 0xC9C, p[5]);
    *arg2 += 1;
    fn_80008924(s + 0xCB0, p[6]);
    *arg2 += 1;
    fn_80008924(s + 0xCC4, p[7]);
    *arg2 += 1;
    if (p[2] != 0) {
        fn_80008924(s + 0xCD8);
        fn_800C83AC((void *)p[2], arg1, arg2);
    }
    if (p[5] != 0) {
        fn_80008924(s + 0xCD8);
        fn_800C81D8((void *)p[5], arg1, arg2);
    }
    if (p[3] != 0) {
        fn_80008924(s + 0xCD8);
        fn_800C84A0((void *)p[3], arg1, arg2);
    }
}

void fn_800C81D8(void *a, s32 arg1, s32 *arg2) {
    extern f32 lbl_80201350;
    extern u8 lbl_801A8C74[];
    extern char lbl_80198EC0[];
    u8 *arg0 = a;
    char *s = lbl_80198EC0;
    f32 *p;
    s32 d = *(s32 *)arg1 - *arg2;
    switch (d) {
    case 2:
        p = (f32 *)(arg0 + 4);
        break;
    case 3:
        p = (f32 *)(arg0 + 8);
        break;
    case 4:
        p = (f32 *)(arg0 + 0xC);
        break;
    case 5:
        p = (f32 *)(arg0 + 0x10);
        break;
    }
    switch (d) {
    case 2:
    case 3:
    case 4:
    case 5:
        *p += *(f32 *)(lbl_801A8C74 + 4);
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *p += lbl_80201350;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *p -= lbl_80201350;
        }
        break;
    }
    fn_80008924(s + 0xCE4);
    *arg2 += 1;
    fn_80008924(s + 0xCF4, *(s32 *)arg0);
    *arg2 += 1;
    fn_80008924(s + 0xD0C, *(f32 *)(arg0 + 4));
    *arg2 += 1;
    fn_80008924(s + 0xD24, *(f32 *)(arg0 + 8));
    *arg2 += 1;
    fn_80008924(s + 0xD3C, *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    fn_80008924(s + 0xD54, *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
    fn_80008924(s + 0xD6C, *(s32 *)(arg0 + 0x14));
    *arg2 += 1;
    fn_80008924(s + 0xD84, *(s32 *)(arg0 + 0x18));
    *arg2 += 1;
}

extern char lbl_80198EC0[];
extern void fn_800C81D8(void *, s32, s32 *);
void fn_800C83AC(u32 *p, s32 arg1, s32 *arg2) {
    char *s = lbl_80198EC0;
    while (p != NULL) {
        fn_80008924(s + 0x10A8);
        *arg2 += 1;
        fn_80008924(s + 0x10B8, p[2]);
        *arg2 += 1;
        fn_80008924(s + 0x10CC, p[3]);
        *arg2 += 1;
        fn_80008924(s + 0x10E0, p[0x19]);
        *arg2 += 1;
        if (p[0x19] != 0) {
            fn_80008924(s + 0x10F4);
            fn_800C81D8((void *)p[0x19], arg1, arg2);
        }
        p = (u32 *)p[2];
    }
}

void fn_800C84A0(u8 *arg0, s32 *arg1, s32 *arg2) {
    extern f32 lbl_80201350;
    extern f32 lbl_80201354;
    extern u8 lbl_801A8C74[];
    extern void fn_800C8668(void *);
    char *s = lbl_80198EC0;
    switch (*arg1 - *arg2) {
    case 1:
        fn_800C8668(arg0);
        break;
    case 2:
        fn_800C8668(arg0 + 4);
        break;
    case 3:
        fn_800C8668(arg0 + 8);
        break;
    case 4:
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *(f32 *)(arg0 + 0xC) += lbl_80201354;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *(f32 *)(arg0 + 0xC) -= lbl_80201354;
        }
        break;
    case 5:
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *(f32 *)(arg0 + 0x10) += lbl_80201350;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *(f32 *)(arg0 + 0x10) -= lbl_80201350;
        }
        break;
    }
    fn_80008924(s + 0x1100);
    *arg2 += 1;
    fn_80008924(s + 0x1114, *(s32 *)arg0);
    *arg2 += 1;
    fn_80008924(s + 0x112C, *(s32 *)(arg0 + 4));
    *arg2 += 1;
    fn_80008924(s + 0x1144, *(s32 *)(arg0 + 8));
    *arg2 += 1;
    fn_80008924(s + 0x115C, *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    fn_80008924(s + 0x1174, *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
}

void fn_800C8668(u8 *arg0) {
    extern f32 lbl_8020139C;
    extern f32 lbl_802013A0;
    f32 *p;

    p = &((f32 *)lbl_801A8C74)[1];
    if (((f32 *)lbl_801A8C74)[1] > lbl_8020139C) {
        arg0[0]++;
    }
    if (*p < lbl_802013A0) {
        arg0[0]--;
    }
    p = &((f32 *)lbl_801A8C74)[2];
    if (((f32 *)lbl_801A8C74)[2] > lbl_8020139C) {
        arg0[1]++;
    }
    if (*p < lbl_802013A0) {
        arg0[1]--;
    }
    p = &((f32 *)lbl_801A8C74)[3];
    if (((f32 *)lbl_801A8C74)[3] > lbl_8020139C) {
        arg0[2]++;
    }
    if (*p < lbl_802013A0) {
        arg0[2]--;
    }
    p = &((f32 *)lbl_801A8C74)[4];
    if (((f32 *)lbl_801A8C74)[4] > lbl_8020139C) {
        arg0[3]++;
    }
    if (*p < lbl_802013A0) {
        arg0[3]--;
    }
    if (((s32 *)lbl_801A8C74)[8] & 2) {
        *(s32 *)arg0 = -1;
    }
    if (((s32 *)lbl_801A8C74)[8] & 1) {
        *(s32 *)arg0 = 0;
    }
}

void fn_800C87AC(void *arg0, s32 arg1) {
    M2C_UNK fn_8011D26C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8011D3F0(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8013D240(M2C_UNK);
    M2C_UNK fn_8014B3A4(s32, M2C_UNK, s32, M2C_UNK);
    s32 fn_80163504(s32);
    s32 temp_r31;

    fn_8011D3F0(1, 1, 1);
    fn_8011D26C(1, 4, 1, 0);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    fn_8014B3A4(temp_r31, 0, fn_80163504(arg1), 0);
    fn_8013D240(-1);
}

extern s32 fn_800C8FB4(s32, void *, void *, void *, void *);
extern char lbl_8019A04C[];
extern char lbl_8019A060[];
extern char lbl_8019A078[];
extern char lbl_80199908[];
extern char lbl_801FEE6C[4];
extern void fn_800C89D4(void);
extern void fn_800C89D8(void);
extern void fn_800C89DC(s32);
void fn_800C882C(s32 *arg0) {
    fn_80010494(*arg0);
    fn_800077F8(lbl_801A8760, (s32)arg0);
}

void fn_800C886C(char *arg0) {
    fn_800087DC(0x28, 0x24);
    fn_80008924(lbl_8019A04C, arg0 + 0x258);
    fn_80008924(lbl_801FEE6C);
    fn_80008924(lbl_801FEE6C);
    fn_80008924(lbl_80199908);
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
        fn_800C8914(arg0);
    } else if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

int fn_800C8914(char *arg0) {
    s32 r;
    s32 *p;
    r = fn_8001A3C4((s32)(arg0 + 0x258), 0);
    if (r != 0) {
        p = (s32 *)fn_80007870(lbl_801A8760, 0x2C);
        memset(p, 0, 0x2C);
        p[0] = r;
        p[1] = fn_801623A4(0xA, 0xE, 0);
        fn_801628D4(p[1], fn_800C89D8, 0xC, 0);
        p[2] = fn_800C8FB4(2, arg0 + 0x258, p, fn_800C89D4, fn_800C89DC);
    }
}

void fn_800C89D4(void) {

}

void fn_800C89D8(void) {

}

void fn_800C89DC(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C8A08(char *arg0) {
    fn_800087DC(0x1E, 0x24);
    fn_80008924(lbl_8019A060, arg0 + 0x258);
    fn_80008924(lbl_8019A078);
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    } else if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

extern void fn_801654D4(u16, void *, s32, s32, s32);
void fn_800C8A90(void) {
    s32 i;
    char *s = lbl_80198EC0;
    u8 *o;
    s32 *v;
    o = fn_8000F478((s32)(s + 0x12DC), 4);
    if (o == 0) v = 0; else v = *(s32 **)(o + 0x34);
    fn_801654D4(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
    o = fn_8000F478((s32)(s + 0x12EC), 4);
    if (o == 0) v = 0; else v = *(s32 **)(o + 0x34);
    fn_801654D4(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
    i = 0;
    s += i * 0x10;
    s += 0x11CC;
    do {
        o = fn_8000F478((s32)s, 4);
        if (o == 0) v = 0; else v = *(s32 **)(o + 0x34);
        if (v) {
            fn_801654D4(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
        }
        i++;
        s += 0x10;
    } while (i < 0x10);
}

void fn_800C8B94(void) {
    extern char fn_800C8E1C[], fn_800C8C20[], fn_800C8E44[], lbl_8019A70C[], lbl_801A8760[];
    void *fn_80007870(void *, s32);
    void fn_800C8FB4(s32, void *, void *, void *, void *);
    void fn_801628D4(s32, void *, s32, s32);
    void *p;
    s32 h = fn_801623A4(0x13, 0x10, 0);
    fn_801628D4(h, fn_800C8E1C, 0xD, 0);
    p = fn_80007870(lbl_801A8760, 0x18);
    memset(p, 0, 0x18);
    fn_800C8FB4(0, lbl_8019A70C, p, fn_800C8C20, fn_800C8E44);
}

extern void fn_80165BC8(s32, s32, s32);
extern char lbl_801FEE84[4];
void fn_800C8C20(s32 *arg0) {
    extern u8 lbl_801A8C74[];
    s32 *p;
    u32 *flags = (u32 *)(lbl_801A8C74 + 0x20);
    char *s = lbl_80198EC0;

    if (*flags & 8) {
        arg0[2]--;
    }
    if (*flags & 4) {
        arg0[2]++;
    }
    if (arg0[2] < 0) {
        arg0[2] = 2;
    }
    if (arg0[2] > 2) {
        arg0[2] = 0;
    }
    switch (arg0[2]) {
    case 0:
        p = &arg0[3];
        break;
    case 1:
        p = &arg0[4];
        break;
    case 2:
        p = &arg0[5];
        break;
    }
    if (*flags & 1) {
        *p -= 1;
    }
    if (*flags & 2) {
        *p += 1;
    }
    if (*p < 0) {
        *p = 0;
    }
    fn_800087DC(0x14, (arg0[2] + 3) * 0xC);
    fn_80008924(lbl_801FEE84);
    fn_800087DC(0x28, 0x24);
    fn_80008924(s + 0x185C, arg0[3]);
    fn_80008924(s + 0x1868, arg0[4]);
    fn_80008924(s + 0x1874, arg0[5]);
    fn_80008924(lbl_801FEE6C);
    fn_80008924(s + 0x1880);
    fn_80008924(s + 0x18A8);
    if (*flags & 0x100) {
        fn_8016BC70(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x200) {
        fn_80165BC8(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x40) {
        fn_8016A2A4();
    }
    if (*flags & 0x20) {
        fn_80165D98();
    }
}

void fn_800C8E1C(void) {
    M2C_UNK fn_8016C954(M2C_UNK);
    fn_8016C954(0xFFFF);
}

void fn_800C8E44(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C8E70(void) {
    extern char fn_800C91A4[], fn_800C8F24[], lbl_801A8760[];
    extern s32 lbl_801FF820;
    s32 fn_80007DC4(s32, s32);
    void fn_80161F10(s32, void *, s32);
    void fn_80163294(s32, s32, void *, void *);
    void *fn_80007870(void *, s32);
    s32 h;
    s32 *p;
    lbl_801FF820 = fn_80007DC4(0x20, 0x44);
    h = fn_801623A4(0xB, 0xA, 0);
    fn_80161F10(h, fn_800C91A4, 0);
    p = fn_80007870(lbl_801A8760, 0x18);
    fn_80163294(h, 5, fn_800C8F24, p);
    p[0] = 0x80;
    p[1] = 1;
    p[2] = (s32)(p + 1);
    p[3] = (s32)(p + 1);
    p[5] = 0;
    p[4] = 0;
}

void fn_800C8F24(char *arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF820;
    char *n = *(char **)(arg0 + 0xC);
    char *e;
    while ((e = *(char **)n) != (char *)1) {
        char *a = *(char **)(e + 8);
        char *b = *(char **)(e + 0xC);
        *(char **)(a + 8) = b;
        *(char **)(b + 4) = a;
        if (*(void **)(e + 0x40) != NULL) {
            (*(void (**)(s32))(e + 0x40))(*(s32 *)(e + 0x38));
        }
        n = *(char **)(n + 8);
    }
    fn_800077F8(lbl_801A8760, lbl_801FF820);
    fn_800077F8(lbl_801A8760, (s32)arg0);
}

s32 fn_800C8FB4(s32 arg0, void *arg1v, void *arg2v, void *arg3v, void *arg4v) {
    extern s32 **lbl_801FF820;
    extern char lbl_801FEE88[];
    extern char *fn_80163148(s32, s32);
    extern void fn_800EF0E8(void *, const char *);
    extern s32 fn_800EEF54(const char *, void *);
    extern void fn_800ED4AC(void *, void *, s32, s32, s32, ...);
    char *arg1 = arg1v;
    char *t;
    s32 *f;
    char *it;
    char *e;
    s32 n;
    char *node;
    char *cnt;
    if ((u32)strlen(arg1) >= 0x20) {
        return 0;
    }
    t = fn_80163148(0xB, 0xA);
    if (t == NULL) {
        return 0;
    }
    cnt = *(char **)(t + 0x2C);
    f = *lbl_801FF820;
    if (f == NULL) {
        node = NULL;
    } else {
        node = (char *)(f + 1);
        *lbl_801FF820 = (s32 *)*f;
    }
    if (node == NULL) {
        return 0;
    }
    memset(node, 0, 0x44);
    *(s32 *)node = arg0;
    fn_800EF0E8(node + 0x10, arg1);
    *(void **)(node + 0x38) = arg2v;
    *(void **)(node + 0x3C) = arg3v;
    n = 0;
    *(void **)(node + 0x40) = arg4v;
    *(char **)(*(char **)(cnt + 0xC) + 4) = node + 4;
    *(char **)(node + 4) = node;
    *(char **)(node + 8) = cnt + 4;
    *(char **)(node + 0xC) = *(char **)(cnt + 0xC);
    *(char **)(cnt + 0xC) = node + 4;
    *(s32 *)(cnt + 0x10) = *(s32 *)(cnt + 0x10) + 1;
    it = *(char **)(cnt + 0xC);
    while ((e = *(char **)it) != (char *)1) {
        if (fn_800EEF54(arg1, e + 0x10) == 0) {
            n++;
        }
        it = *(char **)(it + 8);
    }
    if (n > 1) {
        fn_800ED4AC(node + 0x30, lbl_801FEE88, 0x28, n, 0x29);
    }
    return (s32)node;
}

extern char *fn_80163148(s32, s32);
extern s32 **lbl_801FF820;
void fn_800C9110(char *arg0) {
    char *t = fn_80163148(0xB, 0xA);
    s32 *cnt;
    char *prev;
    char *next;
    s32 **head;
    s32 *node;
    if (t == NULL) {
        return;
    } else {
        cnt = *(s32 **)(t + 0x2C);
        next = *(char **)(arg0 + 0xC);
        prev = *(char **)(arg0 + 8);
        *(char **)(prev + 8) = next;
        *(char **)(next + 4) = prev;
        if (*(void (**)(s32))(arg0 + 0x40) != NULL) {
            (*(void (**)(s32))(arg0 + 0x40))(*(s32 *)(arg0 + 0x38));
        }
        head = lbl_801FF820;
        node = (s32 *)(arg0 - 4);
        *node = (s32)*head;
        *head = node;
        cnt[4]--;
    }
}

void fn_800C91A4(C91List *l) {
    C91Node *n;
    C91Item *it;
    s32 i;
    s32 pad[2];
    l = ((C91Arg *)l)->list;
    if (l->count != 0) {
        if (((C91Glob *)lbl_801A8C74)->unk24 & 0x400) {
            if (((C91Glob *)lbl_801A8C74)->unk20 & 8) {
                i = 0;
                for (n = l->head; (u32)n->item != 1; n = n->next) {
                    if (n->item->flags & 1) l->cur = i;
                    i++;
                }
            } else {
                if (((C91Glob *)lbl_801A8C74)->unk20 & 1) l->cur--;
                if (((C91Glob *)lbl_801A8C74)->unk20 & 2) l->cur++;
                if (l->cur < 0) l->cur = l->count - 1;
                if (l->cur >= l->count) l->cur = 0;
            }
        }
        i = 0;
        for (n = l->head; (u32)n->item != 1; n = n->next) {
            if (n->item->flags & 2) {
                n->item->flags &= ~2;
                l->cur = i;
            }
            i++;
        }
        n = l->head;
        for (i = 0; i < l->cur; i++) n = n->next;
        it = n->item;
        fn_800087DC(0x14, 0xC);
        fn_80008924(lbl_8019A830, (char *)it + 0x10, (char *)it + 0x30);
        if (!(((C91Glob *)lbl_801A8C74)->unk24 & 0x400)) {
            it->unk3C(it->unk38);
        }
    }
}

void fn_800C9390(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF828;
    extern s32 *lbl_801FF82C;
    extern char lbl_8019A860[];
    M2C_UNK fn_8016553C();
    M2C_UNK fn_80169FE4(s32);
    M2C_UNK fn_8017050C(s32, s32);
    M2C_UNK fn_80166184(void *);
    M2C_UNK fn_8014F02C(void *);
    M2C_UNK fn_8014D924(void *);
    M2C_UNK fn_8014D934(void *);
    M2C_UNK fn_8016C2C8();
    M2C_UNK fn_8016BBD8();
    M2C_UNK fn_80165EF0();
    M2C_UNK fn_800C9588();
    void *fn_80007F88(s32, void *, s32);
    void *memset(void *, s32, u32);
    lbl_801FF828 = 1;
    fn_8016553C();
    fn_80169FE4(arg1);
    fn_8017050C(arg2, 0xA4);
    fn_80166184(lbl_8019A860);
    fn_8014F02C(fn_8016C2C8);
    fn_8014D924(fn_8016BBD8);
    fn_8014D934(fn_80165EF0);
    lbl_801FF82C = fn_80007F88(0x10, fn_800C9588, 0x14);
    memset(lbl_801FF82C, 0, 0x14);
    lbl_801FF82C[0] = 1;
    lbl_801FF82C[1] = 0;
}

void fn_800C9458(char *arg0) {
    extern s32 lbl_801FF828;
    extern void fn_8016C954(int, int);
    if (lbl_801FF828 != 0 && (*(unsigned long long *)(arg0 + 0x20) & 0x40000000ULL) != 0) {
        fn_8016C954(0xFFFF, 0);
        fn_8016C954(0xFFFF, 1);
        fn_8016C954(0xFFFF, 2);
    }
}

void fn_800C94D8(void) {
    extern s32 lbl_801FF82C;
    M2C_UNK fn_800C9700(s32);
    M2C_UNK fn_80165D98();
    M2C_UNK fn_8016A2A4();
    M2C_UNK fn_8016569C();
    M2C_UNK fn_8016A07C();
    M2C_UNK fn_801705B0();
    fn_800C9700(lbl_801FF82C);
    fn_80165D98();
    fn_8016A2A4();
    fn_8016569C();
    fn_8016A07C();
    fn_801705B0();
}

extern void *lbl_801FCDC8[16];
void fn_80165CC0();
void fn_800C9510(u32 lo, u32 hi) {
    void *next;
    void *n;
    s32 i;
    for (i = 0; i < 16; i++) {
        n = lbl_801FCDC8[i];
        while (n != NULL) {
            u8 k = *(u8 *)((u8 *)n + 8);
            next = *(void **)n;
            if (k >= lo && k <= hi) {
                fn_80165CC0();
            }
            n = next;
        }
    }
}

s32 fn_800C9588(St588 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x58) == 0x3E9) {
            fn_800C9660();
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->state = 1;
    case 1:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        fn_80169EEC(0);
        fn_8016B984(0);
        break;
    case 0xF0:
    case 0xF1:
        fn_800C9700();
        break;
    }
    return 0;
}

extern void *lbl_801FCDC8[];
extern void *lbl_8020007C;
extern void fn_80165CC0();
extern void fn_8016A200();
extern void fn_800C9700(void);
void fn_800C9660(void) {
    void **p = lbl_801FCDC8;
    void *next;
    s32 i;
    void *n;
    void *m;
    for (i = 0; i < 16; i++, p++) {
        for (n = *p; n != NULL; n = next) {
            next = *(void **)n;
            if (*((u8 *)n + 8) < 0x1C) {
                fn_80165CC0();
            }
        }
    }
    for (m = lbl_8020007C; m != NULL; m = next) {
        next = *(void **)m;
        if (*((u8 *)m + 0x18) < 0x1C) {
            fn_8016A200();
        }
    }
}

void fn_800C9700(void) {
    M2C_UNK fn_800085D0();
    extern s32 lbl_801FF828;
    if ((s32) lbl_801FF828 != 0) {
        fn_800085D0();
        lbl_801FF828 = 0;
    }
}

s32 fn_800C9734(Obj90 *arg0) {
    extern void **lbl_801FF838;
    void **pool = lbl_801FF838;
    void **head = (void **)*pool;
    PoolEnt *e;
    if (head == NULL) {
        e = NULL;
    } else {
        e = (PoolEnt *)(head + 1);
        *pool = *head;
    }
    if (e != NULL) {
        u8 *t;
        f32 *q;
        arg0->m90 = e;
        t = arg0->m20;
        t[0] = 0xE1;
        t[1] = 2;
        e->a = arg0->m2A;
        e->p = (f32 *)(arg0->m88->m10 + 0x44);
        q = e->p;
        e->x = q[3];
        e->y = q[7];
        e->z = q[11];
    }
    return 0;
}

s32 fn_800C97B4(Obj90 *arg0) {
    extern void **lbl_801FF838;
    void **pool;
    void **p;
    void **ent = (void **)arg0->m90;
    if (ent != NULL) {
        pool = lbl_801FF838;
        p = ent - 1;
        *p = *pool;
        *pool = p;
        arg0->m90 = NULL;
    }
    return 0;
}

s32 fn_800C97E4(BndC *a, u8 idx, f32 val) {
    if (a->f90 != NULL) {
        *(f32 *)((u8 *)a->f90 + idx) = val;
    }
    return 0;
}

s32 fn_800C9800(BndC *a) {
    u8 *q;
    a->f90 = a->f88->f28;
    q = a->f20;
    q[0] = 0xE1;
    q[1] = 4;
    return 0;
}

s32 fn_800C9828(BndA *a) {
    BndB *p = *(BndB **)((char *)&lbl_801AAFF8 + 0x668);
    f32 v;
    if (p == NULL) {
        v = lbl_802013A8;
    } else {
        v = p->f154;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

extern f32 lbl_802013A8;
s32 fn_800C986C(BndA *a) {
    BndB *p = *(BndB **)((char *)&lbl_801AAFF8 + 0x66c);
    f32 v;
    if (p == NULL) {
        v = lbl_802013A8;
    } else {
        v = p->f154;
    }
    if (a->f44 < v) {
        a->f44 = v;
        a->f30 = -a->f30;
    }
    return 0;
}

s32 fn_800C98B0(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x90);
    f32 *m = *(f32 **)(p + 4);
    f32 *pos = (f32 *)(arg0 + 0x40);
    f32 *old = (f32 *)(p + 8);
    f32 cur[3];
    f32 d[3];
    f32 t;
    s32 i;
    cur[0] = m[3];
    cur[1] = m[7];
    cur[2] = m[11];
    t = (f32)*(u16 *)(arg0 + 0x2A) / (f32)*(s32 *)p;
    for (i = 0; i < 3; i++) {
        d[i] = cur[i] - old[i];
    }
    for (i = 0; i < 3; i++) {
        d[i] *= t;
    }
    for (i = 0; i < 3; i++) {
        pos[i] += d[i];
    }
    for (i = 0; i < 3; i++) {
        old[i] = cur[i];
    }
    return 0;
}

s32 fn_800C99C0(f32 *arg0) {
    M2C_UNK fn_80008544(s32, s32, s32, f32 *);
    u16 fn_80159278();
    extern f32 lbl_802013C0;
    if (arg0[0x44 / 4] < arg0[0x90 / 4]) {
        if ((s32) (fn_80159278() * 0x64) / 65536 < 0x28) {
            f32 *p = (f32 *)lbl_801A8D78;
            ((s32 *)p)[0x54 / 4] = 0;
            ((s32 *)p)[0x58 / 4] = 0x17;
            p[0x464 / 4] = lbl_802013C0;
            p[0xF60 / 4] = arg0[0x40 / 4];
            p[0xF64 / 4] = arg0[0x44 / 4];
            p[0xF68 / 4] = arg0[0x48 / 4];
            fn_80008544(0x10, 0x800, 1, p);
        }
        return -1;
    }
    return 0;
}

void fn_800C9A68(void) {

}

void fn_800C9A6C(void) {

}

void fn_800C9A70(void) {
    M2C_UNK fn_800C9390(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_800C9AD4();
    M2C_UNK fn_800C9C24();
    fn_800C9C24();
    fn_800C9390(0x4B0, 0x78, 0x78);
    fn_800C9AD4();
}

void fn_800C9AA4(void) {
    M2C_UNK fn_800C94D8();
    M2C_UNK fn_800C9D50();
    extern void *lbl_801FF830;
    fn_8016247C(M2C_FIELD(lbl_801FF830, s32 *, 4));
    fn_800C94D8();
    fn_800C9D50();
}

void fn_800C9AD4(void) {
    extern char lbl_8019A8F0[];
    extern char lbl_801A8760[];
    extern s32 *lbl_801FF830;
    extern u8 lbl_8020000B;
    s32 *a;
    s32 *b;
    s32 n;
    void *fn_801623A4(s32, s32, s32);
    s32 fn_80145544(void *);
    M2C_UNK fn_801631CC(void *, u8, s32);
    M2C_UNK fn_80162AD4(void *, void *, s32);
    M2C_UNK fn_800C9B9C();
    M2C_UNK fn_800C9BF8();
    void *fn_80007870(void *, s32);
    M2C_UNK fn_80163294(void *, s32, void *, void *);
    void *memset(void *, s32, u32);
    a = fn_801623A4(0xA06E, 0xA, 0);
    n = fn_80145544(lbl_8019A8F0);
    fn_801631CC(a, lbl_8020000B, n);
    fn_80162AD4(a, fn_800C9B9C, 0xE);
    a[9] = 0;
    a[8] = 0x1000;
    b = fn_80007870(lbl_801A8760, 8);
    memset(b, 0, 8);
    b[1] = (s32)a;
    fn_80163294(a, 0x14, fn_800C9BF8, b);
    lbl_801FF830 = b;
}

void fn_800C9B9C(void *arg0) {
    M2C_UNK fn_8013D240(M2C_UNK);
    s32 fn_801434BC(s32);
    M2C_UNK fn_8014366C();
    M2C_UNK fn_8016351C(void *, M2C_UNK);
    s32 temp_r31;
    s32 pad[2];

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    fn_8013D240(-1);
    if (fn_801434BC(temp_r31) != 0) {
        fn_8016351C(arg0, 7);
        fn_8014366C();
    }
}

void fn_800C9BF8(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800C9C24(void) {
    s32 fn_80007DC4(M2C_UNK, M2C_UNK);
    s32 fn_80008040(M2C_UNK, M2C_UNK);
    extern s32 lbl_801FF834;
    extern s32 lbl_801FF838;
    extern s32 lbl_801FF83C;
    extern s32 lbl_801FF840;
    extern s32 lbl_801FF844;
    extern s32 lbl_801FF848;
    extern s32 lbl_801FF84C;
    extern s32 lbl_801FF850;
    extern s32 lbl_801FF854;
    extern s32 lbl_801FF858;
    extern s32 lbl_801FF85C;
    extern s32 lbl_801FF860;
    extern s32 lbl_801FF864;
    extern s32 lbl_801FF868;
    extern s32 lbl_801FF86C;
    extern s32 lbl_801FF870;
    extern s32 lbl_801FF874;
    lbl_801FF874 = fn_80008040(0x3C, 0x70);
    lbl_801FF870 = fn_80008040(0x18, 0x78);
    lbl_801FF86C = fn_80008040(0x10, 0x38);
    lbl_801FF868 = fn_80008040(0x10, 0x11C);
    lbl_801FF864 = fn_80008040(0x10, 0x48);
    lbl_801FF860 = fn_80008040(0x18, 0x58);
    lbl_801FF85C = fn_80008040(0x18, 0x70);
    lbl_801FF858 = fn_80008040(0x28, 0x90);
    lbl_801FF854 = fn_80007DC4(0x320, 0x18);
    lbl_801FF850 = fn_80007DC4(0x12C, 0x70);
    lbl_801FF84C = fn_80007DC4(0x78, 0x44);
    lbl_801FF848 = fn_80007DC4(0x8C, 0x70);
    lbl_801FF844 = fn_80007DC4(0x8C, 0x10);
    lbl_801FF840 = fn_80007DC4(0x78, 0xA4);
    lbl_801FF83C = fn_80007DC4(0x190, 0x48);
    lbl_801FF838 = fn_80007DC4(4, 0x14);
    lbl_801FF834 = fn_80007DC4(0x20, 0x40);
}

void fn_800C9D50(void) {
    M2C_UNK fn_800077F8(void *, s32);
    extern char lbl_801A8760[];
    extern s32 lbl_801FF834, lbl_801FF838, lbl_801FF83C, lbl_801FF840, lbl_801FF844, lbl_801FF848, lbl_801FF84C, lbl_801FF850, lbl_801FF854, lbl_801FF858, lbl_801FF85C, lbl_801FF860, lbl_801FF864, lbl_801FF868, lbl_801FF86C, lbl_801FF870, lbl_801FF874;
    fn_800077F8(lbl_801A8760, lbl_801FF874);
    fn_800077F8(lbl_801A8760, lbl_801FF870);
    fn_800077F8(lbl_801A8760, lbl_801FF86C);
    fn_800077F8(lbl_801A8760, lbl_801FF868);
    fn_800077F8(lbl_801A8760, lbl_801FF864);
    fn_800077F8(lbl_801A8760, lbl_801FF860);
    fn_800077F8(lbl_801A8760, lbl_801FF85C);
    fn_800077F8(lbl_801A8760, lbl_801FF858);
    fn_800077F8(lbl_801A8760, lbl_801FF854);
    fn_800077F8(lbl_801A8760, lbl_801FF850);
    fn_800077F8(lbl_801A8760, lbl_801FF84C);
    fn_800077F8(lbl_801A8760, lbl_801FF848);
    fn_800077F8(lbl_801A8760, lbl_801FF844);
    fn_800077F8(lbl_801A8760, lbl_801FF840);
    fn_800077F8(lbl_801A8760, lbl_801FF83C);
    fn_800077F8(lbl_801A8760, lbl_801FF838);
    fn_800077F8(lbl_801A8760, lbl_801FF834);
}

void fn_800C9E48(void) {

}

extern void fn_8011B1C8(void *, s32, u16, u16, s32, s32, s32, s32, s32);
extern void fn_8011B5A8(void *, s32, s32, u16);
extern void fn_8011B5F0(void *, s32);
extern char lbl_8019A930[];
extern char lbl_801FEE90[];
#pragma push
#pragma dont_inline on
void fn_800C9E4C(void *arg0, s32 a1, s32 arg2, s32 arg3) {
    S9E4C *arg1 = (S9E4C *)a1;
    char sp20[16];
    u16 var;

    switch (arg1->type) {
    case 8:
    case 9:
        var = (arg1->type == 8) ? 0x10 : 0x100;
        fn_8011B5A8(sp20, (arg1->items + arg1->count)[arg3], arg1->unk8, var);
        fn_8011B5F0(sp20, 0);
        fn_8011B1C8(arg0, arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0, 0);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        fn_8011AF54(arg0, arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, 0, 0, 0, 0);
        break;
    default:
        fn_801615F4(lbl_8019A930, 0x140, lbl_801FEE90);
        break;
    }
}

void fn_800C9F8C(s32 a0, s32 arg1, s32 arg2, s32 arg3) {
    extern char lbl_8019A930[];
    extern char lbl_801FEE90[1];
    extern void fn_8011AF54(void *, s32, u16, u16, s32, s32, s32, s32);
    extern void fn_8011B1C8(void *, s32, u16, u16, s32, s32, s32, s32, s32);
    extern void fn_8011B554(void *, s32);
    extern void fn_8011B5A8(void *, s32, s32, u16);
    extern void fn_8011B5F0(void *, s32);
    extern void fn_801615F4(void *, s32, void *);
    s32 *arg0 = (s32 *)a0;
    char sp40[16];
    char sp20[32];
    s32 *base;
    u16 var;

    switch (arg0[1]) {
    case 8: case 9:
        base = &arg0[arg0[0] + 6];
        if ((u32)arg0[1] == 8) {
            var = 0x10;
        } else {
            var = 0x100;
        }
        fn_8011B5A8(sp40, base[arg2], arg0[2], var);
        fn_8011B5F0(sp40, 0);
        fn_8011B1C8(sp20, arg0[arg1 + 6], (u16)arg0[3], (u16)arg0[4], arg0[1], 0, 0, 0, 0);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        fn_8011AF54(sp20, arg0[arg1 + 6], (u16)arg0[3], (u16)arg0[4], arg0[1], 0, 0, 0);
        break;
    default:
        fn_801615F4(lbl_8019A930, 0x16C, lbl_801FEE90);
        break;
    }
    fn_8011B554(sp20, arg3);
}

#pragma pop

extern void fn_800CA2C0(void *, void *);
extern void fn_8011D914(void *, void *, void *, void *, void *, void *, f32, f32, f32);
s32 fn_800CA174(char *p, s32 arg1);
void fn_800CA234(f32 *d, f32 *s, s32 n);

void fn_800CA0D8(char *a, char *b, f32 *c) {
    char sp94[0x30];
    char sp54[0x40];
    char sp34[0x20];
    char sp14[0x20];
    fn_8014428C(b, sp94);
    fn_800CA234((f32 *)sp34, (f32 *)sp54, fn_800CA174(b, (s32)sp54));
    fn_800CA2C0(sp14, b);
    fn_8011D914(sp94, sp34, sp14, a, a + 4, a + 8, c[0], c[1], c[2]);
}

extern void fn_80103930(s32, f32, f32, f32, f32, f32, f32);
extern void fn_801039CC(s32, f32, f32, f32, f32);
extern void fn_80103A9C(s32, f32, f32, f32, f32, f32, f32);

s32 fn_800CA174(char *p, s32 arg1) {
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        fn_801039CC(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        fn_80103930(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        fn_80103A9C(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

extern void fn_800CA2C0(void *, void *);
extern void fn_8011D914(void *, void *, void *, void *, void *, void *, f32, f32, f32);
extern f32 lbl_802013C8;
extern f32 lbl_802013CC;
void fn_800CA234(f32 *d, f32 *s, s32 n);
void fn_800CA234(f32 *d, f32 *s, s32 n) {
    switch (n) {
    case 0:
        d[0] = lbl_802013C8;
        d[1] = s[0];
        d[2] = s[2];
        d[3] = s[5];
        d[4] = s[6];
        d[5] = s[10];
        d[6] = s[11];
        break;
    case 1:
        d[0] = lbl_802013CC;
        d[1] = s[0];
        d[2] = s[3];
        d[3] = s[5];
        d[4] = s[7];
        d[5] = s[10];
        d[6] = s[11];
        break;
    }
}

void fn_800CA2C0(void *arg0, void *arg1) {
    extern f32 lbl_802013C8;
    extern f32 lbl_802013CC;
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_802013C8;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_802013CC;
}

extern f32 lbl_802013D0;
extern void fn_801193E4(u32, u32, u32 *);
s32 fn_800CA2F4(char *p, f32 *c, u32 arg2) {
    char spB8[0x20];
    f32 sp98[8];
    char sp68[0x30];
    char sp28[0x40];
    f32 o[3];
    u32 sp18[2];
    s32 n;
    f32 t;
    s32 a, b, m;
    fn_8014428C((s32)p, sp68);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        n = 0;
        fn_801039CC((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        n = 0;
        fn_80103930((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        n = 1;
        fn_80103A9C((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    fn_800CA234((f32 *)spB8, (f32 *)sp28, n);
    sp98[0] = *(f32 *)(p + 0xC);
    sp98[1] = *(f32 *)(p + 0x14);
    sp98[2] = *(f32 *)(p + 0x10);
    sp98[3] = *(f32 *)(p + 0x18);
    sp98[4] = lbl_802013C8;
    sp98[5] = lbl_802013CC;
    fn_8011D914(sp68, spB8, sp98, &o[0], &o[1], &o[2], c[0], c[1], c[2]);
    if (o[0] < *(f32 *)(p + 0xC) || o[0] > *(f32 *)(p + 0x10)) {
        return 1;
    }
    if (o[1] < *(f32 *)(p + 0x14) || o[1] > *(f32 *)(p + 0x18)) {
        return 1;
    }
    fn_801193E4((s32)o[0], (s32)o[1], &sp18[1]);
    t = lbl_802013D0 * o[2];
    a = fn_800EC0A0(t);
    if (sp18[1] < fn_800EC0A0(t)) {
        b = sp18[1] - a;
        m = b >> 31;
        if ((u32)((m ^ b) - m) > arg2) {
            return 1;
        }
    }
    return 0;
}

extern void fn_800CB8A4(void);
u8 *fn_800CAC80(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 **lbl_801FF844;
    extern s32 **lbl_801FF848;
    extern s32 lbl_801FF874;
    extern void *fn_80008064(s32, void *, s32);
    extern void *memset(void *, s32, u32);
    extern void fn_800085D0(void *);
    u8 *obj;
    s32 cnt;
    u8 *p;
    s32 i;
    if (arg1 > 8) {
        return 0;
    }
    if (arg2 > 8) {
        return 0;
    }
    obj = fn_80008064(arg3, (void *)fn_800CB8A4, lbl_801FF874);
    if (obj == 0) {
        return 0;
    }
    memset(obj, 0, 0x70);
    p = obj;
    cnt = arg1 + 1;
    for (i = 0; i < cnt; p += 4, i++) {
        s32 *n = *lbl_801FF848;
        s32 *r;
        if (n == 0) {
            r = 0;
        } else {
            r = n + 1;
            *lbl_801FF848 = (s32 *)*n;
        }
        *(s32 **)(p + 0x10) = r;
        if (r == 0) {
            goto fail;
        }
        memset(*(void **)(p + 0x10), 0, 0x70);
        *(u8 **)(*(u8 **)(p + 0x10) + 0x54) = obj;
        *(s32 *)(obj + 0x30) += 1;
    }
    *(void **)(*(u8 **)(obj + 0x10) + 0x50) = arg0;
    p = obj;
    for (i = 0; i < arg2; p += 4, i++) {
        s32 *n = *lbl_801FF844;
        s32 *r;
        if (n == 0) {
            r = 0;
        } else {
            r = n + 1;
            *lbl_801FF844 = (s32 *)*n;
        }
        *(s32 **)(p + 0x34) = r;
        if (r == 0) {
            goto fail;
        }
        *(s32 *)(obj + 0x54) += 1;
        **(s32 **)(p + 0x34) = 0;
        *(s32 *)(*(u8 **)(p + 0x34) + 0xc) = 0;
    }
    *(s32 *)obj = 0;
    *(s32 *)(obj + 4) = 0;
    *(s32 *)(obj + 0x58) = 1;
    *(u8 **)(obj + 0x5c) = obj + 0x58;
    *(u8 **)(obj + 0x60) = obj + 0x58;
    *(s32 *)(obj + 0x64) = 1;
    *(u8 **)(obj + 0x68) = obj + 0x64;
    *(u8 **)(obj + 0x6c) = obj + 0x64;
    return obj;
fail:
    p = obj;
    for (i = 0; i < *(s32 *)(obj + 0x30); p += 4, i++) {
        s32 **h = lbl_801FF848;
        s32 *n = *(s32 **)(p + 0x10);
        *--n = (s32)*h;
        *h = n;
    }
    p = obj;
    for (i = 0; i < *(s32 *)(obj + 0x54); p += 4, i++) {
        s32 **h = lbl_801FF844;
        s32 *n = *(s32 **)(p + 0x34);
        *--n = (s32)*h;
        *h = n;
    }
    fn_800085D0(obj);
    return 0;
}

s32 fn_800CAE94(u8 *arg0, s32 arg1, u32 arg2) {
    extern u8 lbl_8019A940[];
    extern s32 *lbl_801FF844;
    extern s32 *lbl_801FF848;
    extern u8 *fn_80010700(s32, s32);
    extern void *memcpy(void *, const void *, u32);
    extern void fn_80102F84(void *);
    extern void fn_800085D0(void *);
    u8 *obj;
    s32 i;
    if (arg2 >= *(u32 *)(arg0 + 0x54)) {
        return 0;
    }
    obj = fn_80010700(arg1, -1);
    if (obj != 0) {
        u8 *slot = arg0 + arg2 * 4;
        **(s32 **)(slot + 0x34) = 1;
        *(u8 **)(*(u8 **)(slot + 0x34) + 4) = obj;
        *(s32 *)(*(u8 **)(slot + 0x34) + 8) = arg1;
        for (i = 0; i < *(s32 *)(obj + 0x34); i++) {
            memcpy(*(u8 **)(obj + 0x38) + i * 0xB4 + 4, lbl_8019A940, 0x40);
            fn_80102F84(*(u8 **)(obj + 0x38) + i * 0xB4 + 0x74);
        }
        *(u32 *)obj = *(u32 *)obj & 0x10001;
        *(u32 *)obj = *(u32 *)obj | 0x20000;
        *(u32 *)obj = *(u32 *)obj & ~1;
        return 1;
    }
    {
        u8 *p = arg0;
        s32 j;
        for (j = 0; j < *(s32 *)(arg0 + 0x30); j++, p += 4) {
            s32 *n = *(s32 **)(p + 0x10);
            s32 *h = lbl_801FF848;
            *--n = *h;
            *h = (s32)n;
        }
    }
    {
        u8 *p = arg0;
        s32 j;
        for (j = 0; j < *(s32 *)(arg0 + 0x54); j++, p += 4) {
            s32 *n;
            s32 *h;
            if (**(s32 **)(p + 0x34) != 0) {
                **(u32 **)(*(u8 **)(p + 0x34) + 4) &= 0xFFFDFFFF;
                **(u32 **)(*(u8 **)(p + 0x34) + 4) |= 1;
            }
            n = *(s32 **)(p + 0x34);
            h = lbl_801FF844;
            *--n = *h;
            *h = (s32)n;
        }
    }
    fn_800085D0(arg0);
    return 0;
}

void fn_800CB03C(u8 *arg0) {
    u8 *q;
    s32 i;
    u8 *r;
    s32 j;
    s32 k;
    for (i = 0, q = arg0; i < *(s32 *)(arg0 + 0x54); q += 4, i++) {
        u8 *o = *(u8 **)(q + 0x34);
        if (o != 0) {
            u32 flags = *(u32 *)o;
            if (flags & 3) {
                s32 doA = flags & 1;
                s32 doB = flags & 2;
                for (k = *(s32 *)(*(u8 **)(o + 8) + 0x34) - 1; k >= 0; k--) {
                    u8 *s = *(u8 **)(*(u8 **)(q + 0x34) + 8);
                    u8 *d = *(u8 **)(*(u8 **)(q + 0x34) + 4);
                    u8 *sn = *(u8 **)(*(u8 **)(s + 0x38) + k * 0xb4 + 0xb0);
                    u8 *dn = *(u8 **)(*(u8 **)(d + 0x38) + k * 0xb4 + 0xb0);
                    u8 *n;
                    if (doA != 0) {
                        for (n = dn; n != 0; n = *(u8 **)(n + 4)) {
                            memcpy(*(void **)(*(u8 **)(n + 8) + 0xc), *(void **)(*(u8 **)(sn + 8) + 0xc), 0x14);
                        }
                    }
                    if (doB != 0) {
                        for (n = dn; n != 0; n = *(u8 **)(n + 4)) {
                            memcpy(*(void **)(*(u8 **)(n + 8) + 0x10), *(void **)(*(u8 **)(sn + 8) + 0x10), 0xc);
                        }
                    }
                }
            }
        }
    }
    for (j = 0, r = arg0; j < *(s32 *)(arg0 + 0x54); r += 4, j++) {
        if (*(u8 **)(r + 0x34) != 0) {
            if (*(u8 *)(*(u8 **)(*(u8 **)(*(u8 **)(r + 0x34) + 4) + 0x2c) + 3) != 0xff) {
                fn_80162C3C();
            }
            *(u32 *)(*(u8 **)(*(u8 **)(r + 0x34) + 4)) &= 0xFFFDFFFF;
            *(u32 *)(*(u8 **)(*(u8 **)(r + 0x34) + 4)) |= 1;
        }
    }
}

extern s32 **lbl_801FF834;
extern s32 **lbl_801FF83C;
extern s32 **lbl_801FF844;
extern s32 **lbl_801FF848;
void fn_800CB1BC(s32 *arg0) {
    s32 **p;
    s32 **q;
    s32 *m;
    s32 i;

    p = (s32 **) arg0[0x60 / 4];
    while ((u32) *p != 1U) {
        push_free(lbl_801FF83C, *p);
        p = (s32 **) p[2];
    }
    q = (s32 **) arg0;
    for (i = 0; i < arg0[0x30 / 4]; i++) {
        push_free(lbl_801FF848, q[0x10 / 4]);
        q++;
    }
    q = (s32 **) arg0;
    for (i = 0; i < arg0[0x54 / 4]; i++) {
        push_free(lbl_801FF844, q[0x34 / 4]);
        m = ((s32 **) q[0x34 / 4])[0xc / 4];
        if (m != 0) {
            push_free(lbl_801FF834, m);
        }
        q++;
    }
    fn_800085D0();
}

void fn_800CBB40(s32 c, s32 *out) {
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801AA0EC[];
    switch (c) {
    case 0x1D: *out = (s32)lbl_801A8D78; break;
    case 0x1E: *out = (s32)lbl_801A8C74; break;
    case 0x1F: *out = (s32)lbl_801A8C34; break;
    case 0x20: *out = (s32)lbl_801AA0EC; break;
    case 0x21: *out = (s32)lbl_801AA12C; break;
    case 0x22: *out = (s32)lbl_801AA188; break;
    case 0x23: *out = (s32)lbl_801AA1F8; break;
    case 0x24: *out = (s32)&lbl_801AAFF8; break;
    }
}

extern f64 lbl_802013E0;
u32 *fn_800CBBE4(s32 *regs, s32 **out, u32 *p) {
    u32 op = *p & 0xFF;
    if ((s32)op < 0x1C) {
        *out = (s32 *)((u8 *)regs + op * 4);
        p += 1;
    } else if ((s32)op < 0x25) {
        fn_800CBB40(op, (s32 *)out);
        p += 1;
    } else if ((s32)op == 0x26) {
        *out = (s32 *)(p + 1);
        p += 2;
    } else if ((s32)op == 0x27) {
        u32 r = p[2];
        if (r < 0x1C) {
            s32 off = p[1];
            p += 3;
            *out = (s32 *)(off + regs[r]);
        } else if (r < 0x25) {
            s32 off;
            fn_800CBB40(r, (s32 *)out);
            off = p[1];
            p += 3;
            *(s32 *)out = off + *(s32 *)out;
        } else {
            u32 off = p[1];
            p = fn_800CBBE4(regs, out, p + 2);
            *(s32 *)out = off + **out;
        }
    } else if ((s32)op == 0x28) {
        *(f32 *)(lbl_801A8D78 + 0x780) = *(f32 *)(p + 1) * lbl_802013E0;
        p += 2;
        *out = (s32 *)(lbl_801A8D78 + 0x780);
    }
    return p;
}

extern void fn_80012E54();
extern u32 *fn_800CBD24(void *, u32 ***, u32 **, u32 *);
extern u8 *fn_800CA500(s32, void *, s32, s32, s32);
extern u8 *fn_800CAC80(void *, s32, s32, s32);
u32 *fn_800CC7B0(u8 *arg0, u8 *arg1, u32 *arg2) {
    u32 **sp18;
    u32 *sp14;
    u32 *q;
    u8 *obj;
    u8 *t;
    u32 v;
    s32 i;

    switch ((arg2[0] >> 16) & 0xFF) {
    case 0:
        q = fn_800CBBE4((s32 *)arg1, (s32 **)&sp18, arg2);
        obj = fn_800CA500(*(s32 *)sp18, (u8 *)q + q[0], q[1], q[2], q[3]);
        if (obj != NULL) {
            *(s32 *)(obj + 8) = *(s32 *)(arg0 + 8);
            *(s32 *)(obj + 0xC) = *(s32 *)(arg0 + 0xC);
            for (i = 0; i < *(s32 *)(obj + 0x54); i++) {
                fn_801628D4(*(s32 *)(*(u8 **)(*(u8 **)(obj + i * 4 + 0x34) + 4) + 0x2C), (void *)fn_80012E54, 0x14, 0xF0);
            }
        }
        *(u8 **)(arg1 + 0x5C) = obj;
        arg2 = q + 4;
        *(u8 **)(arg1 + 0x58) = obj;
        break;
    case 1:
        t = (u8 *)arg2 + arg2[1];
        obj = fn_800CAC80(t + 4, arg2[2], arg2[3], arg2[4]);
        if (obj != NULL) {
            *(s32 *)(obj + 8) = *(s32 *)(arg0 + 8);
            *(s32 *)(obj + 0xC) = *(s32 *)(arg0 + 0xC);
        }
        *(u8 **)(arg1 + 0x5C) = obj;
        arg2 += 5;
        *(u8 **)(arg1 + 0x58) = obj;
        break;
    case 2:
        q = fn_800CBD24(arg1, &sp18, &sp14, arg2);
        *(s32 *)(arg1 + 0x58) = fn_800CAE94((u8 *)*sp18, *sp14, *q);
        arg2 = q + 1;
        break;
    case 3:
        arg2 = fn_800CBBE4((s32 *)arg1, (s32 **)&sp18, arg2);
        {
            extern void fn_800083A0(void *);
            fn_800083A0((void *)*sp18);
        }
        break;
    case 4:
        q = fn_800CBD24(arg1, &sp18, &sp14, arg2);
        v = *q;
        t = (u8 *)*sp18 + ((v >> 22) & 0x3FC);
        memcpy(*(u8 **)(t + 0x10) + ((v >> 14) & 0x3FC), sp14, (v >> 6) & 0x3FC);
        arg2 = q + 1;
        break;
    }
    return arg2;
}

u32 *fn_800CBBE4();
u32 *fn_800CBD24(void *, u32 ***, u32 **, u32 *);
u32 *fn_800CDC48(void *unused, void *ctx, u32 *p) {
    u32 **dst;
    u32 *val;
    u32 *q;
    u32 t;

    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_800CBBE4(ctx, &dst);
        break;
    case 1:
        p = fn_800CBD24(ctx, &dst, &val, p);
        t = *val;
        *(u32 *)dst = t;
        *(u32 *)((u8 *)ctx + 0x58) = t;
        break;
    case 2:
        p = fn_800CBD24(ctx, &dst, &val, p);
        *dst = val;
        break;
    case 3:
        q = fn_800CBBE4(ctx, &dst);
        p = q + 1;
        *dst = (u32 *)((u8 *)q + *q);
        break;
    }
    return p;
}

void fn_800D8B2C(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4, s32 arg5) {
    extern void (*lbl_8019AF10[])(s32, s32, s32);
    if (arg3 == NULL) {
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    } else {
        *(s32 *)(lbl_801A8D78 + 0x54) = arg3[5] + 1;
    }
    *(s32 *)(lbl_801A8D78 + 0x58) = arg1;
    *(s32 *)(lbl_801A8D78 + 0x860) = arg4;
    lbl_8019AF10[arg2](arg0, arg4, arg5);
}

extern void (*lbl_8019AF10[])(s32, s32, s32);
s32 fn_800D8BAC(s32 a, s32 b, s32 arg2) {
    extern void fn_80008544(s32, s32, s32);
    fn_80008544(0x10, 0x800, 1);
    return arg2;
}

s32 *fn_800D8BE8(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    s32 (*f)(void *, void *, s32) = (s32 (*)(void *, void *, s32))fn_800C5B7C;
    *(s32 *)(lbl_801A8D78 + 0x60) = *arg2;
    *(s32 *)(lbl_801A8D78 + 0x864) = f(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    if (*(s32 *)(lbl_801A8D78 + 0x864) != 0) {
        fn_80008544(0x10, 0x800, 1);
    }
    return arg2 + 1;
}

s32 *fn_800D8C58(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    s32 (*f)(void *, void *, s32) = (s32 (*)(void *, void *, s32))fn_800C5B7C;
    s32 r = f(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    *(s32 *)(lbl_801A8D78 + 0x864) = r;
    if (r != 0) {
        *(s32 *)(lbl_801A8D78 + 0x60) = arg2[1];
        *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[1];
        *(s32 *)(lbl_801A8D78 + 0x64) = arg2[0];
        fn_80008544(0x10, 0x800, 1);
    }
    return arg2 + 2;
}

s32 *fn_800D8CD0(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x868) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (*(u32 *)(lbl_801A8D78 + 0x864) != 0 && *(u32 *)(lbl_801A8D78 + 0x868) != 0) {
        fn_80008544(0x10, 0x800, 1);
    }
    return arg2 + 2;
}

s32 *fn_800D8FD4(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[0];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fn_800D9048(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[2];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fn_800D90C8(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0xF60) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0xF64) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0xF68) = *(f32 *)&arg2[4];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fn_800D9150(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[2];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 3;
}

extern void fn_800C546C(f32 *, s32, s32);
#pragma inline_depth(0)
u8 *fn_800D91B8(void *arg0, u8 *arg1, u8 *arg2) {
    u8 *g;
    s32 t;
    f32 sp[2];
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)arg2);
    g = lbl_801A8D78;
    *(s32 *)(g + 0x60) = *(s32 *)(arg2 + 4);
    *(s32 *)(g + 0x64) = *(s32 *)(arg2 + 8);
    *(s32 *)(g + 0x68) = *(s32 *)(arg2 + 0xC);
    *(s32 *)(g + 0x6C) = *(s32 *)(arg2 + 0x10);
    *(f32 *)(g + 0x460) = (f32)(u8)*(s32 *)(arg2 + 4) / 255.0f;
    *(f32 *)(g + 0x464) = *(f32 *)(arg2 + 0x14);
    t = *(s32 *)(arg2 + 8);
    switch (t) {
    case 0:
    case 1:
    case 2:
    case 3:
        arg2 += 0x18;
        break;
    case 4: {
        s32 r = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(arg2 + 0x18));
        fn_800C546C(sp, -(*(s32 *)(arg2 + 0x1C) * 16 - 0x8000), *(s32 *)(arg2 + 0x20) * 16 + 0x4000);
        fn_801038DC(r, sp, g + 0xF60);
        arg2 += 0x24;
        break;
    }
    }
    fn_80008544(0x10, 0x800, 1);
    return arg2;
}
#pragma inline_depth(1000)
void *fn_800D9540(void *unused, u8 *arg0, u8 *arg1) {
    extern s16 lbl_801AA188[];
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DB7BC(u8 *, s32, s32, s32, s32);
    u8 *r;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fn_800DB7BC(arg0, fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), *(s32 *)arg1), *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
    if (r != NULL) {
        u32 v;
        *(f32 *)(r + 0x38) = *(f32 *)(arg1 + 0x10);
        *(f32 *)(r + 0x3C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(r + 0x40) = *(f32 *)(arg1 + 0x18);
        v = *(u32 *)(arg1 + 0x1C);
        r[0x4C] = v >> 24;
        r[0x4D] = (v >> 16) & 0xFF;
        r[0x4E] = (v >> 8) & 0xFF;
        r[0x4F] = v & 0xFF;
        v = *(u32 *)(arg1 + 0x20);
        r[0x50] = v >> 24;
        r[0x51] = (v >> 16) & 0xFF;
        r[0x52] = (v >> 8) & 0xFF;
        r[0x53] = v & 0xFF;
        *(f32 *)(r + 0x68) = *(f32 *)(arg1 + 0x24);
        *(f32 *)(r + 0x6C) = *(f32 *)(arg1 + 0x28);
        *(s16 *)(r + 0x5C) = *(s32 *)(arg1 + 0x2C);
        *(s16 *)(r + 0x5E) = *(s32 *)(arg1 + 0x30);
        *(s32 *)(r + 0x74) = *(s32 *)(arg1 + 0x34);
    }
    return arg1 + 0x38;
}

extern void *fn_800E2AB0();
void *fn_800D964C(void *arg0, s32 arg1, void *arg2) {
    s32 *p = (s32 *)(*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x10) + 0x5c) + *(s32 *)arg2);
    u8 *o;
    s16 *a;
    f32 *c;
    s32 *d;
    u8 *ent;
    void **n;
    s32 r;
    s32 v;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return (u8 *)arg2 + 0x10;
    }
    r = fn_8001A3C4((s32)p, 0);
    while (1) {
        v = *p;
        if (!(v & 0xFF000000) || !(v & 0xFF0000) || !(v & 0xFF00) || !(v & 0xFF)) {
            break;
        }
        p++;
    }
    o = fn_800E2AB0(r, p[1], p[2]);
    if (o != 0) {
        a = (s16 *)(p + 4);
        c = (f32 *)a;
        d = p;
        *(f32 *)(o + 0x24) = ((f32 *)arg2)[1];
        *(f32 *)(o + 0x28) = ((f32 *)arg2)[2];
        *(f32 *)(o + 0x2c) = ((f32 *)arg2)[3];
        *(f32 *)(o + 0x3c) = ((f32 *)p)[3];
        n = *(void ***)(o + 0x10);
        while ((ent = (u8 *)*n) != (u8 *)1) {
            *(s16 *)(ent + 0x30) = *a;
            *(s16 *)(ent + 0x32) = a[*(s32 *)(o + 0x20)];
            a++;
            *(f32 *)(ent + 0x34) = c[*(s32 *)(o + 0x20)];
            c++;
            *(s32 *)(ent + 0x38) = d[*(s32 *)(o + 0x20) * 2 + 4];
            d++;
            n = (void **)n[2];
        }
    }
    return (u8 *)arg2 + 0x10;
}

extern u8 *fn_800E0F10(s32, s32, u8 *, s32, s32, s32);
#pragma inline_depth(0)
u8 *fn_800DA080(u8 *arg0, u8 *arg1, s32 *arg2) {
    u8 *n;
    u8 *q;
    u8 *p;
    u8 *e;
    u8 *r;
    u8 *tbl = (u8 *)lbl_8019AF10;
    s32 i;
    s32 id;

    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        switch (*arg2) {
        case 0:
            arg2 += 0x10;
            break;
        case 1:
            arg2 += 2;
            break;
        }
        return (u8 *)arg2;
    }
    switch (*arg2) {
    case 0:
        e = (u8 *)arg2 + 4;
        arg2 += 0x10;
        break;
    case 1:
        e = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[1];
        arg2 += 2;
        break;
    }
    id = fn_8001A3C4((s32)(tbl + 0xD4), 0);
    r = fn_800E0F10(*(s32 *)e, id, arg1, *(s32 *)(e + 4), *(s32 *)(e + 8), *(s32 *)(e + 0xC));
    if (r != NULL) {
        u8 *t = tbl + *(s32 *)(e + 0x10) * 4;
        i = 0;
        p = e + i * 16;
        q = e + 0x2C;
        *(s32 *)(r + 0x18) = (s32)*(f32 *)(t + 0x74);
        *(f32 *)(r + 0x1C) = *(f32 *)(t + 0x94);
        *(f32 *)(r + 0x20) = *(f32 *)(t + 0xB4);
        *(s16 *)(r + 0x3C) = *(s32 *)(e + 0x14);
        *(s16 *)(r + 0x3E) = *(s32 *)(e + 0x18);
        *(s32 *)(r + 0x44) = *(s32 *)(e + 0x1C);
        *(f32 *)(r + 0x4C) = *(f32 *)(e + 0x20);
        *(f32 *)(r + 0x50) = *(f32 *)(e + 0x24);
        *(f32 *)(r + 0x54) = *(f32 *)(e + 0x28);
        n = *(u8 **)(r + 0x10);
        while ((e = *(u8 **)n) != (u8 *)1) {
            *(s32 *)(e + 0x10) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(p + 0x2C));
            p += 0x10;
            *(f32 *)(e + 0x14) = *(f32 *)(q + 4);
            *(f32 *)(e + 0x18) = *(f32 *)(q + 8);
            *(f32 *)(e + 0x1C) = *(f32 *)(q + 0xC);
            q += 0x10;
            n = *(u8 **)(n + 8);
        }
    }
    return (u8 *)arg2;
}
#pragma inline_depth(1000)
void *fn_800DAA08(void *unused, void *unused2, u8 *arg1) {
    extern s16 lbl_801AA188[];
    extern u8 lbl_801A8D78[];
    u8 *fn_800DB7BC(u8 *, u8 *, s32, s32, s32);
    u8 *r;
    u32 v;
    u32 w;
    s32 pad[2];
    B_DAA08 *base = *(B_DAA08 **)(lbl_801A8D78 + 0x868);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fn_800DB7BC((u8 *)0, base->e[*(s32 *)arg1].p + 0x44, *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
    if (r != NULL) {
        *(f32 *)(r + 0x38) = *(f32 *)(arg1 + 0x10);
        *(f32 *)(r + 0x3C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(r + 0x40) = *(f32 *)(arg1 + 0x18);
        v = *(u32 *)(arg1 + 0x1C);
        r[0x4C] = v >> 24;
        r[0x4D] = (v >> 16) & 0xFF;
        r[0x4E] = (v >> 8) & 0xFF;
        r[0x4F] = v & 0xFF;
        w = *(u32 *)(arg1 + 0x20);
        r[0x50] = w >> 24;
        r[0x51] = (w >> 16) & 0xFF;
        r[0x52] = (w >> 8) & 0xFF;
        r[0x53] = w & 0xFF;
        *(f32 *)(r + 0x68) = *(f32 *)(arg1 + 0x24);
        *(f32 *)(r + 0x6C) = *(f32 *)(arg1 + 0x28);
        *(s16 *)(r + 0x5C) = *(s32 *)(arg1 + 0x2C);
        *(s16 *)(r + 0x5E) = *(s32 *)(arg1 + 0x30);
        *(s32 *)(r + 0x74) = *(s32 *)(arg1 + 0x34);
    }
    return arg1 + 0x38;
}

s32 *fn_800DAB18(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    u8 *p = *(u8 **)(arg1 + 0x38);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x868) = fn_800C5B7C(*(void **)(p + 0x10C), *(void **)(p + 0x108), arg2[1]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 2;
}

s32 *fn_800DB118(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    extern void fn_801038DC(s32, f32 *, void *);
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    fn_800C546C(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    fn_801038DC(r31, sp, lbl_801A8D78 + 0xF60);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[4];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fn_800DB214(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[3];
    *(s32 *)(lbl_801A8D78 + 0x70) = arg2[4];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0x470) = *(f32 *)&arg2[4];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 5;
}

void *fn_800E2374(char *, s32, s32, s32);
#pragma inline_depth(0)
void *fn_800DB2B4(void *unused, char *arg0, s32 *arg1) {
    s32 kind = arg1[0];
    s32 *p = arg1 + 1;
    u8 *r;

    if ((*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x18) != 0x18) {
        switch (kind) {
        case 0: p = (s32 *)((u8 *)p + 0x20); break;
        case 1: p = (s32 *)((u8 *)p + 0x2C); break;
        }
        return p;
    }
    r = fn_800E2374(arg0, 0, p[2], p[3]);
    if (r != NULL) {
        *(s32 *)(r + 0x14) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
        switch (p[1]) {
        case 0: *(s32 *)r = 0x10008; break;
        case 1: *(s32 *)r = 0x20008; break;
        }
        *(s32 *)(r + 0x48) = 5;
        *(s16 *)(r + 0x56) = p[4];
        *(s16 *)(r + 0x58) = p[5];
        *(s16 *)(r + 0x5A) = p[6];
        *(f32 *)(r + 0x4C) = *(f32 *)&p[7];
        if ((u32)kind == 1) {
            *(f32 *)(r + 0x18) = *(f32 *)&p[8];
            *(f32 *)(r + 0x1C) = *(f32 *)&p[9];
            *(f32 *)(r + 0x20) = *(f32 *)&p[10];
        }
    }
    switch (kind) {
    case 0: p = (s32 *)((u8 *)p + 0x20); break;
    case 1: p = (s32 *)((u8 *)p + 0x2C); break;
    }
    return p;
}
#pragma inline_depth(1000)
s32 *fn_800DB424(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[3];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0xF60) = *(f32 *)&arg2[4];
    *(f32 *)(lbl_801A8D78 + 0xF64) = *(f32 *)&arg2[5];
    *(f32 *)(lbl_801A8D78 + 0xF68) = *(f32 *)&arg2[6];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 7;
}

s32 *fn_800DB4CC(s32 a, u8 *arg1, s32 *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern s32 fn_800C5B7C(void *, void *, s32);
    extern void fn_801038DC(s32, f32 *, void *);
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    fn_800C546C(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    fn_801038DC(r31, sp, lbl_801A8D78 + 0xF60);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[4];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[5];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[6];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[4];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[5];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[6];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 7;
}

typedef struct E7BC {
    s32 unk0; s32 unk4; struct E7BC *unk8; s32 unkC; s32 unk10;
    u8 pad14[0x20]; s32 unk34; u8 pad38[0xC]; s32 unk44; s32 unk48;
    u8 pad4C[8]; s16 unk54; u8 pad56[4]; s16 unk5A; u8 pad5C[4];
    void *unk60; u8 pad64[8]; f32 unk6C; f32 unk70; s32 unk74;
} E7BC;

char *fn_800DB5F0(s32 a0, s32 a1, char *arg2) {
    extern void fn_80008544(s32, s32, s32);
    char *p = (char *)lbl_801A8D78;
    char *g = *(char **)(p + 0x870);
    char *r6 = *(char **)(p + 0x868);
    char *r7 = *(char **)(p + 0x86C);
    char *t = *(char **)(((char (*)[0xB4])*(char **)(g + 0x38))[*(s32 *)arg2] + 0xA8) + 0x44;
    *(char **)(p + 0x864) = t;
    *(s32 *)(p + 0x60) = *(s32 *)(arg2 + 0);
    *(s32 *)(p + 0x64) = *(s32 *)(arg2 + 4);
    *(s32 *)(p + 0x68) = *(s32 *)(arg2 + 8);
    *(f32 *)(p + 0x464) = *(f32 *)(arg2 + 4);
    *(f32 *)(p + 0x468) = *(f32 *)(arg2 + 8);
    *(f32 *)(p + 0xF60) = *(f32 *)(t + 0xC);
    *(f32 *)(p + 0xF64) = *(f32 *)(t + 0x1C);
    *(f32 *)(p + 0xF68) = *(f32 *)(t + 0x2C);
    if (r6 == 0) {
        *(s32 *)(p + 0x54) = 0;
    } else {
        *(s32 *)(p + 0x54) = *(s32 *)(r6 + 0x14) + 1;
    }
    *(u32 *)((char *)lbl_801A8D78 + 0x58) = *(u32 *)(arg2 - 4) >> 16;
    *(char **)((char *)lbl_801A8D78 + 0x860) = r7;
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 0xC;
}

char *fn_800DB6D4(s32 a0, s32 a1, char *arg2) {
    extern void fn_80008544(s32, s32, s32);
    extern char *fn_800C5B7C(void *, void *, s32);
    char *p;
    char *r30;
    char *r29;
    s32 r28;
    char *t;
    p = (char *)lbl_801A8D78;
    r29 = *(char **)(p + 0x86C);
    r28 = *(s32 *)(p + 0x870);
    r30 = *(char **)(p + 0x868);
    t = fn_800C5B7C(*(void **)(r29 + 0x10C), *(void **)(r29 + 0x108), r28);
    *(char **)(p + 0x864) = t;
    *(s32 *)(p + 0x60) = r28;
    *(s32 *)(p + 0x64) = *(s32 *)(arg2 + 0);
    *(s32 *)(p + 0x68) = *(s32 *)(arg2 + 4);
    *(s32 *)(p + 0x6C) = *(s32 *)(arg2 + 8);
    *(f32 *)(p + 0x464) = *(f32 *)(arg2 + 0);
    *(f32 *)(p + 0x468) = *(f32 *)(arg2 + 4);
    *(f32 *)(p + 0x46C) = *(f32 *)(arg2 + 8);
    *(f32 *)(p + 0xF60) = *(f32 *)(t + 0xC);
    *(f32 *)(p + 0xF64) = *(f32 *)(t + 0x1C);
    *(f32 *)(p + 0xF68) = *(f32 *)(t + 0x2C);
    if (r30 == 0) {
        *(s32 *)(p + 0x54) = 0;
    } else {
        *(s32 *)(p + 0x54) = *(s32 *)(r30 + 0x14) + 1;
    }
    *(u32 *)((char *)lbl_801A8D78 + 0x58) = *(u32 *)(arg2 - 4) >> 16;
    *(char **)((char *)lbl_801A8D78 + 0x860) = r29;
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 0xC;
}

E7BC *fn_800DB7BC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void fn_800DB918(void);
    extern void fn_800DC09C(void);
    extern void fn_800DD494(void);
    extern s32 lbl_801FF870;
    extern f32 lbl_80201478;
    extern s32 fn_801623A4(s32, s32, s32);
    extern void fn_801628D4(s32, void *, s32, s32);
    extern void fn_80163294(s32, s32, void *, void *);
    extern void *fn_80008064(s32, void *, s32);
    extern void *fn_80007870(void *, s32);
    s32 h;
    u8 *m;
    f32 z;
    E7BC *p = (E7BC *)fn_80008064(0x10, (void *)fn_800DB918, lbl_801FF870);
    if (p == NULL) {
        return NULL;
    }
    h = fn_801623A4(0x8000, 0x1E, 0);
    fn_801628D4(h, (void *)fn_800DC09C, 0x14, 0xFF);
    fn_80163294(h, 0x70, (void *)fn_800DD494, p);
    memset(p, 0, 0x78);
    p->unk0 = arg2;
    p->unk4 = 0;
    if (arg0 != NULL) {
        p->unk8 = (E7BC *)arg0;
        p->unkC = arg0[0x108 / 4];
    }
    p->unk10 = h;
    p->unk34 = arg1;
    p->unk54 = arg3 * arg4;
    p->unk5A = arg4;
    z = lbl_80201478;
    p->unk6C = z;
    p->unk74 = p->unk54;
    p->unk70 = z;
    p->unk60 = (u8 *)p + 0x64;
    if (p->unk8 == NULL) {
        p->unk0 |= 4;
        p->unk0 &= ~8;
    }
    m = fn_80007870(lbl_801A8760, p->unk54 * 0x10);
    p->unk44 = (s32)m;
    p->unk48 = (s32)(m + p->unk54 * 0xC);
    return p;
}

void fn_800DBEA0(s32 arg0, s32 *arg1) {
    extern s32 lbl_801FEEA0;
    extern void fn_80013BC4();
    s32 sp14[12];
    s32 sp10;
    s32 temp_r3;
    u32 temp_r4;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 1, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 1, 0, 0, 2);
    sp10 = lbl_801FEEA0;
    fn_8011A830(4, &sp10);
    temp_r3 = *arg1;
    temp_r4 = temp_r3 & 1;
    if ((temp_r4 != 0) && (temp_r3 & 2)) {
        fn_8011D3F0(1, 1, 1);
    } else if (temp_r4 != 0) {
        fn_8011D3F0(1, 1, 0);
    } else if (temp_r3 & 2) {
        fn_8011D3F0(0, 7, 1);
    } else {
        fn_8011D3F0(0, 7, 0);
    }
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(0);
    fn_8011CDC0(1);
    fn_8011CBE4(0, 0xFF, 0xFF, 4);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 0xF, 0xF, 0xA);
    fn_8011C5E0(0, 7, 7, 7, 5);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_8014428C(arg0, sp14);
    fn_8011DC60(sp14, 0);
    fn_8011DCDC(0);
    fn_801198DC(0);
    fn_80013BC4();
}

void fn_800DC09C(void *arg0, u32 arg1) {
    M2C_UNK fn_800DBEA0(s32, void *);
    M2C_UNK fn_800DC1AC(s32, void *);
    M2C_UNK fn_800DCA44(s32, void *);
    M2C_UNK fn_80118498(M2C_UNK, M2C_UNK);
    M2C_UNK fn_80118960();
    M2C_UNK fn_801189AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_801198DC(M2C_UNK);
    s32 fn_80145108();
    s32 *p;
    s32 r30;
    p = *(s32 **)((char *)arg0 + 0x2C);
    r30 = fn_80145108();
    if (arg1 == 2 && p[1] != 0 && *(s16 *)((char *)p + 0x56) >= 1) {
        if (!(p[0] & 0x10000)) {
            if ((p[0] & 0x100000) && (*(s32 *)(p[2] + 0x128) & 2)) {
                return;
            }
            fn_800DBEA0(r30, p);
            fn_80118960();
            fn_80118498(9, 1);
            fn_80118498(0xB, 1);
            fn_801189AC(0, 9, 1, 4, 0);
            fn_801189AC(0, 0xB, 1, 5, 0);
            if (!(p[0] & 0x20000)) {
                fn_800DC1AC(r30, p);
            } else {
                fn_800DCA44(r30, p);
            }
            fn_801198DC(2);
            fn_8013D240(-1);
        }
    }
}

void fn_800DD494(char *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, s32);
    extern void fn_800085D0(void *);
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x44));
    fn_800085D0(arg0);
}

extern void fn_800DD67C(void);
void fn_800DDFD4(void *arg0, u32 arg1);
void fn_800DE810(char *arg0);
extern AllocNode **lbl_801FF86C;
void *fn_800DD4D4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Fn800DD4D4Obj *obj;
    s32 temp;
    u8 *p;
    u8 *items;
    s32 i;
    s32 off;
    f32 zero;
    Fn800DD4D4Item *item;

    obj = (Fn800DD4D4Obj *)fn_80008064(0x10, (s32)fn_800DD67C, lbl_801FF86C);
    if (obj == NULL) {
        return NULL;
    }
    temp = fn_801623A4(0x8000, 0x1E, 0);
    fn_801628D4(temp, fn_800DDFD4, 0x14, 0xFF);
    fn_80163294((void *)temp, 0x70, fn_800DE810, obj);
    memset(obj, 0, 0x38);
    obj->flags = arg1;
    obj->unk4 = 0;
    obj->parent = arg0;
    if (arg0 != NULL) {
        obj->unkC = *(s32 *)((u8 *)arg0 + 0x108);
    }
    obj->unk10 = temp;
    obj->count = arg2;
    obj->unk1A = arg4 * arg5;
    obj->unk20 = arg5;
    obj->unk22 = arg3;
    zero = lbl_80201478;
    obj->unk2C = zero;
    obj->unk30 = zero;
    obj->unk34 = obj->unk1A;
    if (obj->parent == NULL) {
        obj->flags |= 4;
        obj->flags &= ~8;
    }
    off = arg2 * 0x34;
    items = (u8 *)fn_80007870(lbl_801A8760, off + obj->unk1A * (arg2 * 0xC));
    obj->items = items;
    p = items + off;
    for (i = 0, off = 0; i < arg2; i++) {
        item = (Fn800DD4D4Item *)(obj->items + off);
        memset(item, 0, 0x34);
        item->owner = obj;
        off += 0x34;
        item->unk2C = p;
        p += obj->unk1A * 0xC;
    }
    return obj;
}

#pragma scheduling off
void fn_800DDAB4(char *arg0) {
    char *e = *(char **)arg0;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 spC[3];
    s16 idx = *(s16 *)(e + 0x1E);
    f32 step = 1.0f / (f32)*(s16 *)(e + 0x20);
    f32 t = step;
    s32 i;
    fn_80103888(*(void **)(arg0 + 4), (f32 *)(arg0 + 8), sp30);
    for (i = 0; i < *(s16 *)(e + 0x20);) {
        f32 u = 1.0f - t;
        f32 b = u * t + 0.5f;
        f32 c = t * t * 0.5f;
        f32 a = u * u * 0.5f;
        f32 *dst;
        i++;
        t += step;
        sp24[0] = *(f32 *)(arg0 + 0x20) * a;
        sp24[1] = *(f32 *)(arg0 + 0x24) * a;
        sp24[2] = *(f32 *)(arg0 + 0x28) * a;
        sp18[0] = *(f32 *)(arg0 + 0x14) * b;
        sp18[1] = *(f32 *)(arg0 + 0x18) * b;
        sp18[2] = *(f32 *)(arg0 + 0x1C) * b;
        spC[0] = sp30[0] * c;
        spC[1] = sp30[1] * c;
        spC[2] = sp30[2] * c;
        sp24[0] += sp18[0];
        sp24[1] += sp18[1];
        sp24[2] += sp18[2];
        dst = (f32 *)(*(char **)(arg0 + 0x2C) + idx * 0xC);
        dst[0] = sp24[0] + spC[0];
        dst[1] = sp24[1] + spC[1];
        dst[2] = sp24[2] + spC[2];
        idx = (idx + 1) % *(s16 *)(e + 0x1A);
    }
    {
        f32 *dst = (f32 *)(*(char **)(arg0 + 0x2C) + idx * 0xC);
        dst[0] = sp30[0];
        dst[1] = sp30[1];
        dst[2] = sp30[2];
    }
    *(f32 *)(arg0 + 0x20) = *(f32 *)(arg0 + 0x14);
    *(f32 *)(arg0 + 0x24) = *(f32 *)(arg0 + 0x18);
    *(f32 *)(arg0 + 0x28) = *(f32 *)(arg0 + 0x1C);
    *(f32 *)(arg0 + 0x14) = sp30[0];
    *(f32 *)(arg0 + 0x18) = sp30[1];
    *(f32 *)(arg0 + 0x1C) = sp30[2];
}
#pragma scheduling reset
void fn_800DDFD4(void *arg0, u32 arg1) {
    s32 fn_800A51E4(M2C_UNK);
    M2C_UNK fn_800DDCBC(void *);
    M2C_UNK fn_800DE148(void *);
    M2C_UNK fn_800DE42C(void *);
    M2C_UNK fn_80118498(M2C_UNK, M2C_UNK);
    M2C_UNK fn_80118960();
    M2C_UNK fn_801189AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_801198DC(M2C_UNK);
    M2C_UNK fn_8011AF54(void *, s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8011B554(void *, M2C_UNK);
    u8 sp10[0x20];
    void *temp_r31;

    temp_r31 = M2C_FIELD(arg0, void **, 0x2C);
    if ((arg1 == 2U) && ((u32) M2C_FIELD(temp_r31, u32 *, 4) != 0U) && ((s16) M2C_FIELD(temp_r31, s16 *, 0x1C) >= 1)) {
        fn_800DDCBC(temp_r31);
        if (M2C_FIELD(temp_r31, s32 *, 0) & 0x10000) {
            fn_8011AF54(&sp10, fn_800A51E4(0xA), 0x280, 0x1E0, 4, 0, 0, 0);
            fn_8011B554(&sp10, 0);
            fn_80118960();
            fn_80118498(9, 1);
            fn_80118498(0xB, 1);
            fn_80118498(0xD, 1);
            fn_801189AC(0, 9, 1, 4, 0);
            fn_801189AC(0, 0xB, 1, 5, 0);
            fn_801189AC(0, 0xD, 1, 4, 0);
            fn_800DE42C(temp_r31);
        } else {
            fn_80118960();
            fn_80118498(9, 1);
            fn_80118498(0xB, 1);
            fn_801189AC(0, 9, 1, 4, 0);
            fn_801189AC(0, 0xB, 1, 5, 0);
            fn_800DE148(temp_r31);
        }
        fn_801198DC(2);
        fn_8013D240(-1);
    }
}

void fn_800DE810(char *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, s32);
    extern void fn_800085D0(void *);
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x14));
    fn_800085D0(arg0);
}

extern void fn_800C9F8C(s32, s32, s32, s32);
extern void fn_800DF6D4(s32, F9A4_Ctx *);
extern void fn_800DFACC(F9A4_Ctx *);
void fn_800DF9A4(F9A4_Arg *arg0, u32 arg1) {
    F9A4_Ctx *p = arg0->unk2C;
    F9A4_Ctx *ctx = (F9A4_Ctx *)&p->pad0[0];
    if (arg1 == 2 && p->unk4 != 0) {
        s32 i;
        s32 n = p->unk100;
        for (i = 0; i < n; i++, p = (F9A4_Ctx *)((char *)p + 0x4c)) {
            if (*(s16 *)((char *)p + 0x2c) < 2) return;
        }
        fn_800C9F8C(ctx->unk8->unk4, 0, 0, 0);
        fn_800C9F8C(ctx->unk8->unk4, 1, 0, 1);
        fn_800DF6D4(1, ctx);
        fn_80118960();
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        fn_80118498(0xD, 1);
        fn_801189AC(0, 9, 1, 4, 0);
        fn_801189AC(0, 0xB, 1, 5, 0);
        fn_801189AC(0, 0xD, 1, 4, 0);
        fn_800DFACC(ctx);
        fn_801198DC(2);
        fn_8013D240(-1);
    }
}

extern void *memset(void *, int, unsigned long);
extern char fn_800E2434[];
void fn_800DFE70(char *arg0) {
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x60));
    fn_800085D0(arg0);
}

E0 *fn_800DFEB0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void fn_800E007C(void);
    extern void fn_800E0790(void);
    extern void fn_800E0ED0(void);
    extern char lbl_801A8760[];
    extern s32 lbl_801FF864;
    extern f32 lbl_80201478;
    extern void *fn_80007870(void *, s32);
    extern s32 fn_801623A4(s32, s32, s32);
    extern void fn_801628D4(s32, void *, s32, s32);
    extern void fn_80163294(void *, s32, void *, void *);
    extern void *memset(void *, int, unsigned long);
    E1 *n;
    s32 h;
    E0 *p;
    E1 *next;
    s32 i;
    p = (E0 *)fn_80008064(0x10, (s32)fn_800E007C, (AllocNode **)lbl_801FF864);
    if (p == NULL) {
        return NULL;
    }
    h = fn_801623A4(0x8000, 0x1E, 0);
    fn_801628D4(h, (void *)fn_800E0790, 0x14, 0xFF);
    fn_80163294((void *)h, 0x70, (void *)fn_800E0ED0, p);
    n = (E1 *)fn_80007870(lbl_801A8760, (arg2 << 6) + arg2 * (arg4 * (arg3 * 0xC)));
    memset(p, 0, 0x48);
    p->unk8 = 1;
    p->unkC = (E1 *)&p->unk8;
    p->unk10 = (E1 *)&p->unk8;
    p->unk0 = 9;
    p->unk4 = 0;
    p->unk14 = arg1;
    p->unk18 = arg0;
    if (arg0 != NULL) {
        p->unk1C = arg0[5] + 1;
        p->unk20 = arg0[0x108 / 4];
    }
    p->unk24 = h;
    p->unk28 = n;
    p->unk2C = arg3 * arg4;
    p->unk2E = arg4;
    p->unk38 = p->unk2C;
    p->unk3C = lbl_80201478;
    if (p->unk18 == NULL) {
        p->unk0 |= 4;
        p->unk0 &= ~8;
    }
    for (i = 0; i < arg2; i++) {
        next = (E1 *)((char *)n + 0x40);
        memset(n, 0, 0x40);
        *(E1 **)((char *)p->unk10 + 4) = n;
        n->unk0 = n;
        n->unk4 = &p->unk8;
        n->unk8 = p->unk10;
        p->unk10 = n;
        n->unkC = p;
        n->unk38 = next;
        n = (E1 *)((char *)next + p->unk2C * 0xC);
    }
    return p;
}

extern f32 lbl_80201480;
void fn_800E0348(Spline800E *a, Trail800E *b) {
    f32 buf[13];
    f32 *u = buf + 1;
    f32 *q = buf + 4;
    f32 *t = buf + 7;
    f32 *p = buf + 10;
    f32 step = lbl_80201478 / (f32)a->steps;
    f32 s = step;
    s32 idx = b->head;
    s32 i;
    f32 half, one;
    fn_80103888(b->obj, b->pos, p);
    one = lbl_80201478;
    half = lbl_80201480;
    for (i = 0; i < a->steps; i++) {
        f32 om = one - s;
        f32 w1 = om * s + half;
        f32 w2 = s * s * half;
        f32 w0 = om * om * half;
        vscale3(t, b->prev, w0);
        vscale3(q, b->cur, w1);
        vscale3(u, p, w2);
        vadd3(t, t, q);
        vadd3((f32 *)&b->buf[idx], t, u);
        if (b->count < a->max) {
            b->count++;
        }
        s += step;
        idx = (idx + 1) % a->max;
    }
    {
        V3 *d = &b->buf[idx];
        d->x = p[0];
        d->y = p[1];
        d->z = p[2];
    }
    b->head = idx;
    b->prev[0] = b->cur[0];
    b->prev[1] = b->cur[1];
    b->prev[2] = b->cur[2];
    b->cur[0] = p[0];
    b->cur[1] = p[1];
    b->cur[2] = p[2];
}

void fn_800E0570(s32 arg0) {
    extern s32 lbl_801FEEB0;
    extern s32 lbl_801FEEB4;
    extern void fn_80013BC4();
    extern void fn_80102F84(s32 *);
    extern s32 fn_80145108();
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    u32 temp_r3;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 0, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEEB0;
    fn_8011A830(4, &sp10);
    spC = lbl_801FEEB4;
    fn_8011A998(0, &spC);
    temp_r3 = arg0 & 1;
    if ((temp_r3 != 0) && (arg0 & 2)) {
        fn_8011D3F0(1, 1, 1);
    } else if (temp_r3 != 0) {
        fn_8011D3F0(1, 1, 0);
    } else if (arg0 & 2) {
        fn_8011D3F0(0, 7, 1);
    } else {
        fn_8011D3F0(0, 7, 0);
    }
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(1);
    fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
    fn_8011CDC0(1);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 0xF, 0xF, 8);
    fn_8011C5E0(0, 7, 4, 5, 7);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_80102F84(sp14);
    fn_8011DD18(sp14, 0x1E, 1);
    fn_8014428C(fn_80145108(), sp14);
    fn_8011DC60(sp14, 0);
    fn_8011DCDC(0);
    fn_801198DC(0);
    fn_80013BC4();
}

void fn_800E0790(u8 *arg0, u32 arg1) {
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    s32 fn_80145108();
    void fn_800E0570(s32);
    void fn_800E0958(void *, void *, f32 *);
    f32 fn_80103BF4(void *);
    void fn_80118960(void);
    void fn_80118498(s32, s32);
    void fn_801189AC(s32, s32, s32, s32, s32);
    void fn_8011CBE4(s32, s32, s32, s32);
    void fn_800C9F8C(s32, s32, s32, s32);
    void fn_8013D240(s32);
    f32 v[3];
    u8 *p = *(u8 **)(arg0 + 0x2c);
    u8 *g = (u8 *)fn_80145108();
    if (arg1 == 2 && *(s32 *)(p + 4) >= 2) {
        f32 *a, *b;
        u32 *n;
        fn_800C9F8C(*(s32 *)(*(u8 **)(p + 0x14) + 4), 0, 0, 0);
        fn_800C9F8C(*(s32 *)(*(u8 **)(p + 0x14) + 4), 1, 0, 1);
        fn_8011CBE4(0, 0, 1, 4);
        fn_800E0570(*(s32 *)p);
        fn_80118960();
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        fn_80118498(0xD, 1);
        fn_801189AC(0, 9, 1, 4, 0);
        fn_801189AC(0, 0xB, 1, 5, 0);
        fn_801189AC(0, 0xD, 1, 4, 0);
        b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
        a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = fn_80103BF4(v);
            if (lbl_8020147C != len) {
                f32 inv = lbl_80201478 / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        n = *(u32 **)(p + 0x10);
        while (n[0] != 1) {
            if (*(s16 *)(n[0] + 0x3c) > 1) {
                fn_800E0958(p, (void *)n[0], v);
            }
            n = (u32 *)n[2];
        }
        fn_8013D240(-1);
    }
}

void fn_800E0ED0(char *arg0) {
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x28));
    fn_800085D0(arg0);
}

u8 *fn_800E0F10(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern void fn_800E10D8(void);
    extern void fn_800E1BA8(void);
    extern void fn_800E2334(void);
    extern s32 lbl_801FF860;
    E0F10_Node *n;
    s32 h;
    E0F10 *p;
    E0F10_Node *next;
    s32 i;
    p = (E0F10 *)fn_80008064(0x10, (s32)fn_800E10D8, (AllocNode **)lbl_801FF860);
    if (p == NULL) {
        return NULL;
    }
    h = fn_801623A4(0x8000, 0x1E, 0);
    fn_801628D4(h, (void *)fn_800E1BA8, 0x14, 0xFF);
    fn_80163294((void *)h, 0x70, (void *)fn_800E2334, p);
    n = (E0F10_Node *)fn_80007870(lbl_801A8760, (arg3 << 6) + arg4 * (arg3 * 0xC));
    memset(p, 0, 0x58);
    p->unk8 = 1;
    p->unkC = &p->unk8;
    p->unk10 = (E0F10_Node *)&p->unk8;
    p->unk0 = arg0;
    p->unk4 = 0;
    p->unk14 = arg1;
    p->unk24 = arg2;
    if (arg2 != NULL) {
        p->unk28 = *(s32 *)(arg2 + 0x14) + 1;
        p->unk2C = *(s32 *)(arg2 + 0x108);
    }
    p->unk30 = h;
    p->unk34 = n;
    p->unk38 = arg4;
    p->unk3A = arg5;
    p->unk44 = p->unk38;
    p->unk48 = lbl_80201478;
    if (p->unk24 == NULL) {
        p->unk0 |= 4;
        p->unk0 &= ~8;
    }
    for (i = 0; i < arg3; i++) {
        E0F10_Node *cur = n;
        next = n + 1;
        memset(n, 0, 0x40);
        p->unk10->unk4 = (s32)n;
        n->unk0 = n;
        n->unk4 = (s32)&p->unk8;
        n->unk8 = p->unk10;
        p->unk10 = n;
        n->unkC = p;
        n = (E0F10_Node *)((u8 *)next + p->unk38 * 0xC);
        cur->unk38 = next;
    }
    return (u8 *)p;
}

void fn_800E1970(s32 *arg0) {
    extern s32 lbl_801FEEB8;
    extern s32 lbl_801FEEBC;
    extern void fn_80013BC4();
    extern void fn_80102F84(s32 *);
    extern s32 fn_80145108();
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    u32 temp_r3;
    u32 temp_r4;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 0, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEEB8;
    fn_8011A830(4, &sp10);
    spC = lbl_801FEEBC;
    fn_8011A998(0, &spC);
    temp_r3 = *arg0;
    temp_r4 = temp_r3 & 1;
    if ((temp_r4 != 0) && (temp_r3 & 2)) {
        fn_8011D3F0(1, 1, 1);
    } else if (temp_r4 != 0) {
        fn_8011D3F0(1, 1, 0);
    } else if (temp_r3 & 2) {
        fn_8011D3F0(0, 7, 1);
    } else {
        fn_8011D3F0(0, 7, 0);
    }
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(1);
    fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
    fn_8011CDC0(1);
    fn_8011CBE4(0, 0, 0, 4);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 0xF, 0xF, 8);
    fn_8011C5E0(0, 7, 7, 7, 5);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_80102F84(sp14);
    fn_8011DD18(sp14, 0x1E, 1);
    fn_8014428C(fn_80145108(), sp14);
    fn_8011DC60(sp14, 0);
    fn_8011DCDC(0);
    fn_801198DC(0);
    fn_80013BC4();
}

void fn_800E1BA8(u8 *arg0, u32 arg1) {
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    s32 fn_80145108();
    void fn_800E1970(void *);
    void fn_800E1D48(void *, u32, f32 *);
    f32 fn_80103BF4(void *);
    void fn_80118960(void);
    void fn_80118498(s32, s32);
    void fn_801189AC(s32, s32, s32, s32, s32);
    void fn_800C9F8C(s32, s32, s32, s32);
    void fn_8013D240(s32);
    f32 v[3];
    u8 *g = (u8 *)fn_80145108();
    arg0 = *(u8 **)(arg0 + 0x2c);
    if (arg1 == 2 && *(s32 *)(arg0 + 4) != 0) {
        f32 *a, *b;
        u8 *n;
        if (*(s32 *)(arg0 + 4) == 1) {
            return;
        }
        fn_800E1970(arg0);
        fn_80118960();
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        fn_80118498(0xD, 1);
        fn_801189AC(0, 9, 1, 3, 4);
        fn_801189AC(0, 0xB, 1, 5, 0);
        fn_801189AC(0, 0xD, 1, 4, 0);
        fn_800C9F8C(*(s32 *)(*(u8 **)(arg0 + 0x14) + 4), *(s32 *)(arg0 + 0x18), 0, 0);
        b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
        a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = fn_80103BF4(v);
            if (lbl_8020147C != len) {
                f32 inv = lbl_80201478 / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        for (n = *(u8 **)(arg0 + 0x10); *(u32 *)n != 1; n = *(u8 **)(n + 8)) {
            fn_800E1D48(arg0, *(u32 *)n, v);
        }
        fn_8013D240(-1);
    }
}

void fn_800E2334(char *arg0) {
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x34));
    fn_800085D0(arg0);
}

void *fn_800E2374(char *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *r = (char *)fn_80007F88(0x10, fn_800E2434, 0x64);
    if (r == NULL) {
        return NULL;
    }
    memset(r, 0, 0x64);
    *(s32 *)(r + 4) = 0;
    *(char **)(r + 8) = arg0;
    if (arg0 != NULL) {
        *(s32 *)(r + 0xC) = *(s32 *)(arg0 + 0x14) + 1;
    }
    *(s32 *)(r + 0x10) = *(s32 *)(arg0 + 0x108);
    *(s32 *)(r + 0x48) = 8;
    *(s16 *)(r + 0x50) = arg1;
    *(s16 *)(r + 0x52) = arg2;
    *(s16 *)(r + 0x54) = arg3;
    *(s16 *)(r + 0x58) = -1;
    return r;
}

void fn_800E2A00(void *arg0) {
    void *fn_8016BC70(s16, s16, s16);
    void *temp_r3;

    temp_r3 = fn_8016BC70(M2C_FIELD(arg0, s16 *, 0x50), M2C_FIELD(arg0, s16 *, 0x52), M2C_FIELD(arg0, s16 *, 0x54));
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, f32 *, 0x24) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
        M2C_FIELD(temp_r3, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        M2C_FIELD(temp_r3, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    }
}

void fn_800E2A58(void *arg0) {
    void *fn_80165BC8(s16, s16, s16);
    void *temp_r3;

    temp_r3 = fn_80165BC8(M2C_FIELD(arg0, s16 *, 0x50), M2C_FIELD(arg0, s16 *, 0x52), M2C_FIELD(arg0, s16 *, 0x54));
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    }
}

s32 fn_800E2D6C(u8 *obj, u32 arg1) {
    u8 *n;
    u8 *e;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)(obj + 4) = 0xF1;
            return 1;
        }
        if ((*(u32 *)obj & 0x80) && (arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x54) == 0) {
            if (*(s32 *)(lbl_801A8D78 + 0x58) == 0x3F3) {
                *(u32 *)obj |= 0x10000;
            }
            if (*(s32 *)(lbl_801A8D78 + 0x58) == 0x3F2) {
                *(u32 *)obj &= ~0x10000;
            }
        }
        return 0;
    }
    switch (*(s32 *)(obj + 4)) {
    case 1:
        break;
    case 0:
        n = *(u8 **)(obj + 0x10);
        while ((e = *(u8 **)n) != (u8 *)1) {
            fn_800C9E4C(e + 0x10, *(s32 *)(*(u8 **)(obj + 0x14) + 4), *(s16 *)(e + 0x30), 0);
            n = *(u8 **)(n + 8);
        }
        *(s32 *)(obj + 4) = 1;
        break;
    case 0xF0:
    case 0xF1:
        fn_8016247C(*(s32 *)(obj + 0x18));
        break;
    }
    return 0;
}

extern s32 lbl_801FEEC0;
extern s32 lbl_801FEEC4;
#pragma dont_inline on
void fn_800E383C(void) {
    s32 sp10[12];
    s32 spC;
    s32 sp8;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 0, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 0, 0, 2, 2);
    spC = lbl_801FEEC0;
    fn_8011A830(4, &spC);
    sp8 = lbl_801FEEC4;
    fn_8011A998(4, &sp8);
    fn_8011D3F0(0, 7, 0);
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(1);
    fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
    fn_8011CDC0(1);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 2, 8, 0xF);
    fn_8011C5E0(0, 7, 1, 4, 7);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_80102F84(sp10);
    fn_8011DD18(sp10, 0x1E, 1);
    fn_8014428C(fn_80145108(), sp10);
    fn_8011DC60(sp10, 0);
    fn_8011DCDC(0);
    fn_801198DC(0);
    fn_80013BC4();
}
#pragma dont_inline reset
extern f32 lbl_80201478;
extern f32 lbl_8020147C;
void fn_800E39F4(s16 *arg0, f32 *arg1) {
    s16 h;
    f32 x, y;
    fn_80145108();
    h = arg0[0x32 / 2] / 2;
    fn_80119668(0x98, 0, 4);
    x = arg1[0];
    y = arg1[1];
    GXWGFifoF.u16 = (s32)x - h;
    GXWGFifoF.u16 = (s32)y - h;
    GXWGFifoF.f32 = lbl_8020147C;
    GXWGFifoF.f32 = lbl_8020147C;
    GXWGFifoF.u16 = (s32)x + h;
    GXWGFifoF.u16 = (s32)y - h;
    GXWGFifoF.f32 = lbl_80201478;
    GXWGFifoF.f32 = lbl_8020147C;
    GXWGFifoF.u16 = (s32)x - h;
    GXWGFifoF.u16 = (s32)y + h;
    GXWGFifoF.f32 = lbl_8020147C;
    GXWGFifoF.f32 = lbl_80201478;
    GXWGFifoF.u16 = (s32)x + h;
    GXWGFifoF.u16 = (s32)y + h;
    GXWGFifoF.f32 = lbl_80201478;
    GXWGFifoF.f32 = lbl_80201478;
}

void fn_800E3B08(s16 *arg0, f32 *arg1, s32 arg2) {
    f32 s;
    f32 x, y;
    s32 a;
    fn_80145108();
    s = (f32)arg0[0x32 / 2] * lbl_80201480;
    fn_80119668(0x98, 0, 4);
    x = arg1[0];
    y = arg1[1];
    a = (arg2 + 2) >> 2;
    GXWGFifoF.u16 = (s32)x + (s32)(s * lbl_801FF46C[(a + 0x1000) & 0x3FFF]);
    GXWGFifoF.u16 = (s32)y + (s32)(s * lbl_801FF46C[a & 0x3FFF]);
    GXWGFifoF.f32 = lbl_8020147C;
    GXWGFifoF.f32 = lbl_8020147C;
    a = (arg2 + 0x4002) >> 2;
    GXWGFifoF.u16 = (s32)x + (s32)(s * lbl_801FF46C[(a + 0x1000) & 0x3FFF]);
    GXWGFifoF.u16 = (s32)y + (s32)(s * lbl_801FF46C[a & 0x3FFF]);
    GXWGFifoF.f32 = lbl_80201478;
    GXWGFifoF.f32 = lbl_8020147C;
    a = (arg2 + 0xC002) >> 2;
    GXWGFifoF.u16 = (s32)x + (s32)(s * lbl_801FF46C[(a + 0x1000) & 0x3FFF]);
    GXWGFifoF.u16 = (s32)y + (s32)(s * lbl_801FF46C[a & 0x3FFF]);
    GXWGFifoF.f32 = lbl_8020147C;
    GXWGFifoF.f32 = lbl_80201478;
    a = (arg2 + 0x8002) >> 2;
    GXWGFifoF.u16 = (s32)x + (s32)(s * lbl_801FF46C[(a + 0x1000) & 0x3FFF]);
    GXWGFifoF.u16 = (s32)y + (s32)(s * lbl_801FF46C[a & 0x3FFF]);
    GXWGFifoF.f32 = lbl_80201478;
    GXWGFifoF.f32 = lbl_80201478;
}

void fn_800E3D40(char *arg0) {
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x1C));
    fn_800085D0(arg0);
}

void *fn_800E3D80(s32 a, s32 b, s32 c) {
    extern void fn_800E4040(void);
    extern void fn_800E435C(void);
    void *fn_80007870(void *, s32);
    s32 fn_801623A4(s32, s32, s32);
    void fn_801628D4(s32, void *, s32, s32);
    void fn_80163294(s32, s32, void *, void *);
    s32 h;
    s32 *p = fn_80007870(lbl_801A8760, 0x1C);
    if (p == 0) {
        return 0;
    }
    h = fn_801623A4(0x8000, 0x1E, 0);
    fn_801628D4(h, (void *)fn_800E4040, 0x14, 0xFF);
    fn_80163294(h, 0x75, (void *)fn_800E435C, p);
    memset(p, 0, 0x1C);
    p[0] = a;
    p[1] = 0;
    p[2] = h;
    p[3] = b;
    p[4] = c;
    return p;
}

void fn_800E3E44(s32 arg0) {
    extern s32 lbl_801FEEC8;
    extern s32 lbl_801FEECC;
    s32 sp10;
    s32 spC;
    u32 temp_r3;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 0, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 0, 0, 2, 2);
    sp10 = lbl_801FEEC8;
    fn_8011A830(4, &sp10);
    spC = lbl_801FEECC;
    fn_8011A998(4, &spC);
    temp_r3 = arg0 & 1;
    if ((temp_r3 != 0) && (arg0 & 2)) {
        fn_8011D3F0(1, 1, 1);
    } else if (temp_r3 != 0) {
        fn_8011D3F0(1, 1, 0);
    } else if (arg0 & 2) {
        fn_8011D3F0(0, 7, 1);
    } else {
        fn_8011D3F0(0, 7, 0);
    }
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(1);
    fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
    fn_8011CDC0(1);
    fn_8011CBE4(0, 0, 0, 4);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 0xC, 8, 0xF);
    fn_8011C5E0(0, 7, 1, 4, 7);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_801198DC(0);
    fn_80013BC4();
}

void fn_800E435C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

E4388 *fn_800E4388(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, u32 arg4) {
    extern void fn_800E44B4(void);
    extern void fn_800E5254(void);
    extern void fn_800E5914(void);
    extern s32 lbl_801FF858;
    extern f32 lbl_80201500;
    extern s32 fn_801623A4(s32, s32, s32);
    extern void fn_801628D4(s32, void *, s32, s32);
    s32 h;
    E4388 *p = (E4388 *)fn_80008064(0x10, (s32)fn_800E44B4, (AllocNode **)lbl_801FF858);
    if (p == NULL) {
        return NULL;
    }
    h = fn_801623A4(0xA074, 0xA, 0);
    fn_801628D4(h, (void *)fn_800E5254, 0x14, 0xFF);
    fn_80163294((void *)h, 0x74, (void *)fn_800E5914, p);
    memset(p, 0, 0x90);
    p->unk4 = 1;
    p->unk8 = &p->unk4;
    p->unkC = &p->unk4;
    p->unk0 = arg0;
    p->unk10 = arg2;
    p->unk20 = h;
    p->unk24 = arg1;
    if (arg1 != NULL) {
        p->unk28 = arg1[5] + 1;
    }
    if (arg3 != 0) {
        p->unk40 = arg3;
    }
    if (arg4 != 0) {
        p->unk44 = arg4;
    }
    p->unk78 = 0;
    p->unk7C = 0x8000;
    p->unk80 = lbl_80201500;
    p->unk8C = 1;
    return p;
}

void fn_800E4BEC(void *arg0) {
    extern void **lbl_801FF850;
    extern void **lbl_801FF854;
    void **n;
    void **e;
    void **h;
    void **prev;
    void **ent;
    void **next;
    n = ((void ***)arg0)[8];
    while ((e = (void **)n[0]) != (void **)1) {
        prev = (void **)e[1];
        ent = e - 1;
        next = (void **)e[2];
        prev[2] = next;
        next[1] = prev;
        h = lbl_801FF854;
        ent[0] = *h;
        *h = ent;
        n = (void **)n[2];
    }
    prev = ((void ***)arg0)[2];
    next = ((void ***)arg0)[3];
    ent = (void **)arg0 - 1;
    prev[2] = next;
    next[1] = prev;
    h = lbl_801FF850;
    ent[0] = *h;
    *h = ent;
}

void fn_800E5020(s32 arg0) {
    extern s32 lbl_801FEED0;
    extern s32 lbl_801FEED4;
    extern void fn_80013BC4();
    extern void fn_80102F84(s32 *);
    extern s32 fn_80145108();
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    u32 temp_r3;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 0, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEED0;
    fn_8011A830(4, &sp10);
    spC = lbl_801FEED4;
    fn_8011A998(0, &spC);
    temp_r3 = arg0 & 1;
    if ((temp_r3 != 0) && (arg0 & 2)) {
        fn_8011D3F0(1, 1, 1);
    } else if (temp_r3 != 0) {
        fn_8011D3F0(1, 1, 0);
    } else if (arg0 & 2) {
        fn_8011D3F0(0, 7, 1);
    } else {
        fn_8011D3F0(0, 7, 0);
    }
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(1);
    fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
    fn_8011CDC0(1);
    fn_8011CBE4(0, 0, 0, 4);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 0xF, 0xF, 8);
    fn_8011C5E0(0, 7, 7, 7, 5);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_80102F84(sp14);
    fn_8011DD18(sp14, 0x1E, 1);
    fn_8014428C(fn_80145108(), sp14);
    fn_8011DC60(sp14, 0);
    fn_8011DCDC(0);
    fn_801198DC(0);
    fn_80013BC4();
}

extern void fn_800E5020(s32);
extern void fn_800E53D0();
extern f32 lbl_80201504;
extern f32 lbl_80201508;
void fn_800E5254(u8 *arg0, u32 arg1) {
    f32 v[3];
    u8 *p = *(u8 **)(arg0 + 0x2c);
    u8 *g = (u8 *)fn_80145108();
    if (arg1 == 2) {
        f32 *a, *b;
        u8 *n;
        fn_800C9F8C(*(s32 *)(*(u8 **)(p + 0x10) + 4), *(s32 *)(p + 0x14), 0, 0);
        fn_800E5020(*(s32 *)p);
        fn_80118960();
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        fn_80118498(0xD, 1);
        fn_801189AC(0, 9, 1, 3, 4);
        fn_801189AC(0, 0xB, 1, 5, 0);
        fn_801189AC(0, 0xD, 1, 4, 0);
        b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
        a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = fn_80103BF4(v);
            if (lbl_80201504 != len) {
                f32 inv = lbl_80201508 / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        n = *(u8 **)(p + 0xc);
        while (*(u32 *)n != 1) {
            fn_800E53D0(*(u32 *)n, v);
            n = *(u8 **)(n + 8);
        }
        fn_8013D240(-1);
    }
}

void fn_800E5914(void *arg0) {
    extern void **lbl_801FF850;
    extern void **lbl_801FF854;
    void fn_800085D0(void);
    void **p;
    void **n;
    void **q;
    void **e;
    void **h;
    p = ((void ***)arg0)[3];
    while ((n = (void **)p[0]) != (void **)1) {
        q = (void **)n[8];
        while ((e = (void **)q[0]) != (void **)1) {
            void **prev = (void **)e[1];
            void **ent = e - 1;
            void **next = (void **)e[2];
            prev[2] = next;
            next[1] = prev;
            h = lbl_801FF854;
            ent[0] = *h;
            *h = ent;
            q = (void **)q[2];
        }
        {
            void **a = (void **)n[2];
            void **b = (void **)n[3];
            void **ent = n - 1;
            a[2] = b;
            b[1] = a;
            h = lbl_801FF850;
            ent[0] = *h;
            *h = ent;
        }
        p = (void **)p[2];
    }
    fn_800085D0();
}

extern void fn_800E5B4C(void);
extern void fn_800E6C6C(u8 *, u32);
extern void fn_800E79A4(void *);
E59AC *fn_800E59AC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 **lbl_801FF84C;
    extern s32 lbl_801FF85C;
    void *head;
    E59AC *p;
    s32 i;
    E59AC_Node *n;
    s32 h;
    p = (E59AC *)fn_80008064(0x10, (s32)fn_800E5B4C, (AllocNode **)lbl_801FF85C);
    if (p == NULL) {
        return NULL;
    }
    h = fn_801623A4(0x8000, 0x1E, 0);
    fn_801628D4(h, (void *)fn_800E6C6C, 0x14, 0xFF);
    fn_80163294((void *)h, 0xA, (void *)fn_800E79A4, p);
    memset(p, 0, 0x70);
    p->unk0 = 0;
    head = &p->unk8;
    p->unk4 = 0;
    p->unk8 = 1;
    p->unkC = (E59AC_Node *)head;
    p->unk10 = (E59AC_Node *)head;
    p->unk14 = h;
    p->unk18 = arg0;
    p->unk1C = arg0[5] + 1;
    p->unk24 = arg1;
    p->unk44 = arg2;
    p->unk48 = arg4;
    p->unk4A = arg4;
    p->unk68 = -1;
    for (i = 0; i < arg3; ) {
        s32 **l = lbl_801FF84C;
        s32 *t = *l;
        if (t == NULL) {
            n = NULL;
        } else {
            n = (E59AC_Node *)(t + 1);
            *l = (s32 *)*t;
        }
        if (n == NULL) break;
        memset(n, 0, 0x44);
        i++;
        p->unk10->unk4 = (E59AC_Node *)&n->unk4;
        n->unk4 = (E59AC_Node *)n;
        n->unk8 = head;
        n->unkC = p->unk10;
        p->unk10 = (E59AC_Node *)&n->unk4;
        p->unk46++;
    }
    if (p->unk46 == 0) {
        fn_800085D0(p);
        return NULL;
    }
    return p;
}

extern s32 lbl_801FEED8;
extern s32 lbl_801FEEDC;
#pragma dont_inline on
void fn_800E6AA0(void) {
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    s32 sp8;

    fn_8011AB00(1);
    fn_8011AB4C(0, 0, 0, 0, 0, 2, 2);
    fn_8011AB4C(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEED8;
    fn_8011A830(4, &sp10);
    spC = lbl_801FEEDC;
    fn_8011A998(0, &spC);
    fn_8011D3F0(1, 1, 0);
    fn_8011D26C(1, 4, 1, 0);
    fn_80119110(1);
    fn_80118E40(0, 1, 4, 0x1E, 0, 0x7D);
    fn_8011CDC0(1);
    fn_8011CBE4(0, 0, 0, 4);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011C560(0, 0xF, 0xF, 0xF, 8);
    fn_8011C5E0(0, 7, 7, 7, 5);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011D468(1);
    fn_8011D370(1);
    fn_8011D3B0(0);
    fn_80102F84(sp14);
    fn_8011DD18(sp14, 0x1E, 1);
    fn_8014428C(fn_80145108(), sp14);
    fn_8011DC60(sp14, 0);
    fn_8011DCDC(0);
    fn_801198DC(0);
    fn_80013BC4();
}
#pragma dont_inline reset
void fn_800E6C6C(u8 *arg0, u32 arg1) {
    extern s32 fn_80145108();
    extern f32 fn_80103BF4(void *);
    extern void fn_80118498(s32, s32);
    extern void fn_80118960(void);
    extern void fn_801189AC(s32, s32, s32, s32, s32);
    extern void fn_8013D240(s32);
    extern void fn_800C9F8C(s32, s32, s32, s32);
    extern void fn_800E6AA0(void *);
    extern void fn_800E6E2C(void *, void *);
    extern f32 lbl_80201504;
    extern f32 lbl_80201508;
    f32 v[3];
    u8 *g;
    u8 *q;
    if (arg1 == 2) {
        g = (u8 *)fn_80145108();
        arg0 = *(u8 **)(arg0 + 0x2c);
        q = *(u8 **)(arg0 + 0x18);
        if (!(*(u32 *)(q + 0x128) & 2) && ((*(u32 *)arg0 & 0x20000) || *(u32 *)(arg0 + 0x20) == *(u32 *)(q + 0x108))) {
            f32 *a, *b;
            s16 *h;
            fn_800C9F8C(*(s32 *)(*(u8 **)(arg0 + 0x24) + 4), *(s32 *)(arg0 + 0x28), 0, 0);
            fn_800E6AA0(arg0);
            fn_80118498(0xD, 1);
            fn_80118960();
            fn_80118498(9, 1);
            fn_80118498(0xB, 1);
            fn_80118498(0xD, 1);
            fn_801189AC(0, 9, 1, 3, 4);
            fn_801189AC(0, 0xB, 1, 5, 0);
            fn_801189AC(0, 0xD, 1, 4, 0);
            b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
            a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
            v[0] = a[0] - b[0];
            v[1] = a[1] - b[1];
            v[2] = a[2] - b[2];
            {
                f32 len = fn_80103BF4(v);
                if (lbl_80201504 != len) {
                    f32 inv = lbl_80201508 / len;
                    v[0] *= inv;
                    v[1] *= inv;
                    v[2] *= inv;
                }
            }
            for (arg0 = *(u8 **)(arg0 + 0x10); (u32)(h = *(s16 **)arg0) != 1; arg0 = *(u8 **)(arg0 + 8)) {
                if (*h != 0) {
                    fn_800E6E2C(h, v);
                }
            }
            fn_8013D240(-1);
        }
    }
}

void fn_800E79A4(void *arg0) {
    extern s32 **lbl_801FF84C;
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    void fn_800085D0(void *);
    s32 **node = *(s32 ***)((char *)arg0 + 0x10);
    s32 *p;
    while ((u32)(p = *node) != 1) {
        s32 **l = lbl_801FF84C;
        *--p = (s32)*l;
        *l = p;
        node = (s32 **)node[2];
    }
    if (*(u32 *)((char *)arg0 + 0x34) != 0) {
        fn_800077F8(lbl_801A8760, *(u32 *)((char *)arg0 + 0x34));
    }
    fn_800085D0(arg0);
}

s32 fn_800E7A18(u16 *arg0, u32 arg1) {
    extern s32 lbl_801FF87C;
    void *memset(void *, int, u32);
    void fn_800EA3D4(void *, int);
    void fn_80126080(s32, u32, int, int, int);
    u16 *buf;
    u32 off;
    u32 pad[4];
    off = ((arg1 + 0x1E0) / 960) * 0x3C0;
    if (off >= 0x4B00) {
        off -= 0x4B00;
    }
    buf = arg0 + off;
    memset(buf, 0, 0x780);
    fn_800EA3D4(buf, 0x3C0);
    fn_80126080(lbl_801FF87C, off, 0x3C0, 0, 0);
    return 0;
}

s32 fn_800E7AAC(u16 *arg0, u32 arg1) {
    extern s32 lbl_801FF880;
    void *memset(void *, int, u32);
    void fn_800EA64C(void *, int);
    void fn_80126080(s32, u32, int, int, int);
    u16 *buf;
    u32 off;
    u32 pad[4];
    off = ((arg1 + 0x1E0) / 960) * 0x3C0;
    if (off >= 0x4B00) {
        off -= 0x4B00;
    }
    buf = arg0 + off;
    memset(buf, 0, 0x780);
    fn_800EA64C(buf, 0x3C0);
    fn_80126080(lbl_801FF880, off, 0x3C0, 0, 0);
    return 0;
}

extern void (*fn_80109F08(void *))();
extern void fn_80101E0C(void);
extern s32 fn_8012632C(s32, void *, s32, s32, s32, u8, s32, s32, s32, s32, s32, void *, s32, s32);
extern void fn_80126784(s32, s32, u8, s32, s32, s32);
void fn_800E7CE8(void);
void fn_800E7B40(void) {
    extern s32 lbl_801FF87C, lbl_801FF880;
    extern void (*lbl_801FF88C)();
    extern void *lbl_801FF884, *lbl_801FF888;
    extern char lbl_801A8760[];
    extern s16 lbl_801AA12C[];
    s32 ints;
    s32 v2, v1;
    s32 i;
    ints = OSDisableInterrupts();
    lbl_801FF88C = fn_80109F08(fn_800E7CE8);
    OSRestoreInterrupts(ints);
    lbl_801FF884 = (void *)fn_80007870(lbl_801A8760, 0x9600);
    lbl_801FF888 = (void *)fn_80007870(lbl_801A8760, 0x9600);
    memset(lbl_801FF884, 0, 0x9600);
    memset(lbl_801FF888, 0, 0x9600);
    if (lbl_801AA12C[3] != 0) { v1 = 0; v2 = 0x7F; } else { v1 = 0x40; v2 = 0x40; }
    lbl_801FF87C = fn_8012632C(0xFF, lbl_801FF884, 0x4B00, 0xBB80, 0, v1, 0, 0, 0, 0, 0x20000, fn_800E7A18, 0, 0);
    lbl_801FF880 = fn_8012632C(0xFF, lbl_801FF888, 0x4B00, 0xBB80, 0, v2, 0, 0, 0, 0, 0x20000, fn_800E7AAC, 1, 0);
    for (i = 0; i < 8; i++) fn_80101E0C();
    fn_80126784(lbl_801FF87C, 0x7F, v1, 0, 0, 0);
    fn_80126784(lbl_801FF880, 0x7F, v2, 0, 0, 0);
}

void fn_800E7CE8(void) {
    M2C_UNK fn_800EA8C4();
    M2C_UNK fn_800EA968();
    extern M2C_UNK (*lbl_801FF88C)();
    fn_800EA968();
    lbl_801FF88C();
    fn_800EA8C4();
}

void fn_800E7D18(s32 arg0) {
    M2C_UNK fn_800098EC(s32);
    M2C_UNK fn_800EAA08();
    fn_800EAA08();
    fn_800098EC(arg0);
}

void *fn_800E828C(void) {
    extern void *lbl_801FEEE4[2];
    extern s32 lbl_801FF894;
    return lbl_801FEEE4[(lbl_801FF894 ^ 1) & 1];
}

u16 fn_800E82A4(void) {
    extern u16 lbl_801FF892;
    return lbl_801FF892;
}

u16 fn_800E82AC(void) {
    extern u16 lbl_801FF890;
    return lbl_801FF890;
}

void *fn_800E82B4(s32 arg0) {
    extern char lbl_8019C438[];
    if (arg0 < 0 || arg0 >= 0x3C) {
        return NULL;
    }
    return lbl_8019C438 + (arg0 << 7);
}

#pragma inline_depth(0)
s32 fn_800E82E0(s32 *arg0, u32 arg1) {
    extern s32 lbl_801FF894;
    s32 fn_800EACF0();
    s32 r;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    if (arg0[0] < 0xF0 && (lbl_801FF894 & 0x200)) {
        arg0[0] = 0xF0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[7] = 0;
        arg0[0] = arg0[0] + 1;
        break;
    case 1:
        r = fn_800EACF0();
        if (r != 2 && r != 5 && (lbl_801FF894 & 0x100)) {
            if (lbl_801AA1F8[0] == 0) {
                arg0[7] = arg0[7] + 1;
            }
            fn_800A5F34(0, 0);
            fn_800A5FDC(6);
            fn_800A600C(0x140, 0xF0);
            fn_800A6038(0x280, 0x1E0);
            fn_800A6050(-1);
            if (arg0[6] == 0) {
                fn_800A5FF8(0x40);
            } else {
                fn_800A5FF8(0x30);
            }
            fn_800A6218();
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
#pragma inline_depth(1000)
s32 fn_800E8ADC(void) {
    s32 fn_800EACF0();
    if (fn_800EACF0() == 5) {
        return 0;
    }
    if (fn_800EACF0() == 0) {
        return 1;
    }
    if (fn_800EACF0() == 1) {
        return -1;
    }
    if (fn_800EACF0() == 2) {
        return 2;
    }
    return 0;
}

s32 fn_800E8B4C(void) {
    extern s32 lbl_801FF894;
    return lbl_801FF894;
}

void fn_800E8B54(void) {
    s32 fn_800EACF0();
    void fn_800EAD50();
    void fn_800EB5AC();
    s32 fn_8000E92C();
    if (fn_800E8ADC() != 0 && (fn_800EB5AC(), fn_8000E92C() != 0) && (*(u32 *)(lbl_801A8D78 + 0x1370) & 0x10)) {
        if (fn_800EACF0() == 0) {
            fn_800EAD50();
            return;
        }
        if (fn_800EACF0() != 1) {
            fn_800EACF0();
        }
    }
}

void *fn_80008628(u32);
s32 fn_800EACF0(void);
    extern s32 fn_800E82E0(s32 *, u32);
extern char fn_800E8448[];
void *fn_800E8C14(s32 arg0, s32 arg1) {
    s32 *var_r31 = NULL;
    s32 var_r0;
    s32 *temp_r3;

    if (arg0 < 0x1E) {
        arg0 += 0x1E;
    }
    if (fn_80008628((u32)fn_800E8448) != 0) {
        return NULL;
    }
    if (fn_800EACF0() == 5) {
        var_r0 = 0;
    } else if (fn_800EACF0() == 0) {
        var_r0 = 1;
    } else if (fn_800EACF0() == 1) {
        var_r0 = -1;
    } else if (fn_800EACF0() == 2) {
        var_r0 = 2;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if (!(arg0 & 0x100)) {
            temp_r3 = fn_80007F88(0x13, fn_800E82E0, 0x38);
            temp_r3[0] = 0;
            temp_r3[1] = 0;
            temp_r3[6] = 0;
        }
        temp_r3 = fn_80007F88(0, fn_800E8448, 0x38);
        temp_r3[0] = 0;
        var_r31 = temp_r3;
        temp_r3[1] = arg1;
        temp_r3[6] = (u8)arg0;
    }
    return var_r31;
}

s32 fn_800E8D34(void) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000D294(s32);
    extern u8 fn_801507F8(void);
    extern void fn_800E8E4C(void *, s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_80163388(void);
    struct { s32 w[7]; s32 a; s32 tail[2]; } s;
    s32 pad;

    pad = 0;
    s.a = 0;
    fn_800A3C58(0x100, 0);
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_801507F8();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80008310(0, 5);
            fn_80163388();
            fn_80008310(5, 0x19);
            *(s32 *)(lbl_801A8D78 + 0x3C) = *(s32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_80007108();
        fn_8000D294(0);
        *(s32 *)(lbl_801A8D78 + 0x3C) = 0;
        fn_80009DF8();
        fn_800E8E4C(&s, 0);
        fn_80008310(0, 5);
        fn_80163388();
        fn_80008310(5, 0x19);
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    fn_800A3EA8();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

s32 fn_800E8E4C(u8 *arg0, u32 arg1) {
    extern u32 lbl_801A8C34[];
    extern void fn_800E8F4C(void);
    void fn_8008F00C();
    s32 fn_8008F5E8(s32, s32, s32, s32);
    s32 t;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8008F00C();
        fn_8000A300(arg0, (s32)fn_800E8F4C, 1);
        *(s16 *)(arg0 + 0x24) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((ObjA3 *)arg0);
        break;
    case 0xF0:
        t = -1;
        *(s32 *)(arg0 + 0x1C) = t;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x20);
        *(s32 *)(lbl_801A8D78 + 0x4C) = t;
        break;
    }
    return 0;
}

s32 fn_800E8F4C(struct { u8 pad[0x24]; s16 id; } *arg0, u16 arg1) {
    extern char lbl_8019E280[];
    extern char lbl_801FEEF0[8];
    extern void fn_80008924(char *, ...);
    extern void fn_8000A720(void *, s32, s32, s32);
    extern void fn_800E7D4C(s16, s32, s32);
    extern s32 fn_8008F5E8(s32, s32, s32, s32);
    extern void fn_8008F00C(void);
    s32 pad[2];
    switch (arg1) {
    case 0x100:
        fn_80008924(lbl_8019E280);
        break;
    case 0x1FF:
        break;
    case 1:
        fn_8000A720(&arg0->id, 0, 0x63, 1);
        if (lbl_801A8C34[10] & 0x100) {
            fn_800E7D4C(arg0->id, 0, 1);
        }
        if (lbl_801A8C34[10] & 0x400) {
            fn_8008F5E8(0x203, arg0->id, 0, 0);
            fn_8008F5E8(0x200, arg0->id, 0, 0);
        }
        if (lbl_801A8C34[10] & 0x800) {
            fn_8008F00C();
        }
        break;
    case 0x101:
        fn_80008924(lbl_801FEEF0, arg0->id);
        break;
    default:
        return 1;
    }
    return 0;
}

s32 fn_800E9068(u8 *a, u8 *b, u32 n) {
    extern void OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(void);
    s32 ret;
    u32 i;
    u8 **e;
    u32 cnt;
    OSDisableInterrupts();
    cnt = *(u32 *)(a + 0x12C);
    e = (u8 **)(b + 8);
    ret = -1;
    for (i = 2; i < cnt; i++, e++) {
        u8 *p = *e;
        u16 x = *(u16 *)(a + 0x15C);
        u16 *q = (u16 *)(p + 0xC);
        u16 y = *q;
        if (x == y) {
            if (n > *(u32 *)(p + 4)) {
                *q = *(u16 *)(a + 0x15A);
                *(u32 *)(*e + 8) = 0;
            }
        } else if ((s32)(y - x) != 1) {
            *q = *(u16 *)(a + 0x15A);
            *(u32 *)(*e + 8) = 0;
        }
    }
    e = (u8 **)(b + 8);
    for (i = 2; i < cnt; i++, e++) {
        if (*(u32 *)(*e + 8) == 0) {
            ret = i;
            break;
        }
    }
    OSRestoreInterrupts();
    return ret;
}

void fn_800E9174(u8 *arg0, u16 arg1, s32 arg2) {
    s32 sp14;
    Slot800E9174 **list;
    Slot800E9174 *s;
    s32 *p;
    s32 *data;
    s32 base;
    s32 idx;

    fn_800EB5F4(*(u8 **)(arg0 + 0x100), arg2);
    p = *(s32 **)(arg0 + 0x100);
    list = *(Slot800E9174 ***)(arg0 + 0xF4);
    base = *p;
    data = p + 1;
    while ((idx = fn_800E9068(arg0, (u8 *)list, *(u32 *)(arg0 + 0x118))) < 0) {
        fn_800FA854(lbl_801CC700, &sp14, 1);
    }
    switch (arg1) {
    case 0x10:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->unk8 = 0;
        fn_8017795C(arg0 + 0xA0, data, (s32)s->unk0);
        s->unk4 = base + *(s32 *)(arg0 + 0x114);
        s->unkC = *(u16 *)(arg0 + 0x15A);
        s->unk8 = 1;
        break;
    case 0x20:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->unk8 = 0;
        fn_80177E5C(arg0 + 0xA0, data, (s32)s->unk0, (s32)list[0]->unk0);
        s->unk4 = base + *(s32 *)(arg0 + 0x114);
        s->unkC = *(u16 *)(arg0 + 0x15A);
        s->unk8 = 1;
        break;
    case 0x30:
        s = list[idx];
        s->unk8 = 0;
        fn_80177E80(arg0 + 0xA0, data, (s32)s->unk0, (s32)list[0]->unk0, (s32)list[1]->unk0);
        s->unk4 = base + *(s32 *)(arg0 + 0x114);
        s->unkC = *(u16 *)(arg0 + 0x15A);
        s->unk8 = 1;
        break;
    }
    *(s32 *)(arg0 + 0x124) += 1;
}

void fn_800E959C(void) {
    extern u8 *lbl_801FF8B8;
    extern u8 lbl_801CA390[];
    void fn_800FA78C();
    void fn_800FA854();
    void fn_800EB5F4();
    void fn_800E9174();
    void fn_800E9328();
    u8 *b = lbl_801CA390;
    u8 *p = lbl_801FF8B8;
    s32 sp;
    fn_800FA78C(b + 0x2310, 5, 1);
    for (;;) {
        fn_800FA854(b + 0x2310, &sp, 1);
        switch (sp) {
        case 4: {
            u16 t = *(u16 *)(p + 0x15A);
            *(u16 *)(p + 0x15A) = t + 1;
            fn_800EB5F4(p, 0x44, t);
            *(s32 *)(p + 0x114) = 0;
            *(u32 *)(p + 0x120) = 0;
            *(u32 *)(p + 0x124) = 0;
            *(u32 *)(p + 0x128) = 0;
        }
        case 5:
            fn_800EB5F4(p + 0x60, 0x14);
        case 6:
            break;
        default:
            continue;
        }
        fn_800EB5F4(p + 0x80, 8);
        switch (*(u16 *)(p + 0x80)) {
        case 1:
            fn_800E9174(p, *(u16 *)(p + 0x82), *(s32 *)(p + 0x84));
            break;
        case 0:
            fn_800E9328(p, *(u16 *)(p + 0x82), *(s32 *)(p + 0x84));
            break;
        }
        if (*(u32 *)(p + 0x124) == *(u32 *)(p + 0x68) && *(u32 *)(p + 0x128) == *(u32 *)(p + 0x6C)) {
            *(s32 *)(p + 0x114) += *(u32 *)(p + 0x68);
            *(u32 *)(p + 0x120) += 1;
            *(u32 *)(p + 0x124) = 0;
            *(u32 *)(p + 0x128) = 0;
            if (*(u32 *)(p + 0x120) < *(u32 *)(p + 0x18)) {
                fn_800FA78C(b + 0x2310, 5, 1);
            } else {
                fn_800FA78C(b + 0x2310, 4, 1);
            }
        } else {
            fn_800FA78C(b + 0x2310, 6, 1);
        }
    }
}

void fn_800E9718(void) {
    extern char lbl_801CC700[];
    void fn_800FA78C(char *, s32, s32);
    fn_800FA78C(lbl_801CC700, 1, 0);
}

s32 fn_800E9748() {
    extern char lbl_801A8760[];
    extern char lbl_801CC6A0[];
    extern char lbl_801CC700[];
    extern u8 *lbl_801FF8B8;
    void OSCancelThread();
    void fn_800077F8(void *, s32);
    s32 fn_800FA854(void *, void *, s32);
    s32 sp, pad;
    if (lbl_801FF8B8 == 0) {
        return 0;
    }
    OSCancelThread();
    fn_800077F8(lbl_801A8760, *(s32 *)(lbl_801FF8B8 + 0xF0));
    while (fn_800FA854(lbl_801CC6A0, &sp, 0) != 0) {}
    while (fn_800FA854(lbl_801CC700, &sp, 0) != 0) {}
    return 1;
}

void fn_800E9CDC(void) {
    extern u8 lbl_801CA390[];
    void fn_800FA72C(void *, void *, int);
    fn_800FA72C(lbl_801CA390 + 0x2310, lbl_801CA390 + 0x2330, 0x10);
    fn_800FA72C(lbl_801CA390 + 0x2370, lbl_801CA390 + 0x2390, 0x10);
}

s32 fn_800E9D28(RingBuf *arg0, u32 arg1) {
    extern u32 lbl_801FF89C;
    s32 var_r4;
    u16 temp_r6;

    if (arg0->unk162 & 8) {
        temp_r6 = arg0->unk164;
        if (!(temp_r6 & 0x3C)) {
            if (arg0->ents[arg0->unk160].unkC == 0) {
                arg0->unk164 = temp_r6 | 0x38;
                return 2;
            }
        } else if (temp_r6 & 0x20) {
            return 2;
        }
    }
    if (lbl_801FF89C != 0) {
        if ((arg0->unk10C < arg0->unk108 && arg0->unk108 - arg0->unk10C > arg1) || (arg0->unk10C > arg0->unk108 && (arg0->unk110 + (arg0->unk108 - arg0->unk104)) - arg0->unk10C > arg1)) {
            var_r4 = arg0->unk15E - arg0->unk160;
            if (var_r4 < 0) {
                var_r4 += arg0->unk130;
            }
            if (var_r4 > 2) {
                return 1;
            }
        }
        return 2;
    }
    return 0;
}

s32 fn_800E9E00(FnObj800E9E00* obj, u32 arg1) {
    u32 count = obj->unk12C;
    u32 i;
    if (!(obj->unk162 & 8) && !(obj->unk164 & 0x1E) && arg1 >= obj->unk1C) {
        obj->unk164 |= 0x1A;
    }
    if (obj->unk164 & 2) {
        obj->unk138 += obj->unk140 - obj->unk148;
        return 0;
    }
    if (obj->unk164 & 1) {
        for (i = 0; i < count; i++) {
            if ((u32)obj->unkF0[i].state == 0) {
                lbl_801FF8B4 = 0;
                return 0;
            }
        }
        obj->unk164 &= ~1;
        obj->unk138 = obj->unk140;
        lbl_801FF8B4++;
    }
    if (lbl_801FF8B4 < 3) {
        lbl_801FF8B4++;
        return 1;
    }
    if (arg1 >= obj->unk1C) {
        arg1 = 0;
    }
    if ((obj->unk164 & 8) && arg1 != 0 && arg1 <= 4) {
        obj->unk164 &= ~8;
    }
    for (i = 0; i < count; i++) {
        u32 t = obj->unkF0[i].state;
        if ((t == 1 || t == 2) && arg1 == obj->unkF0[i].pos) {
            return 2;
        }
    }
    return 3;
}

void fn_800E9F80(RingBuf *arg0, RingOut *arg1) {
    RingEnt *temp_r5;
    u32 var_r7;
    u32 temp_r6;
    u32 temp_r8;
    s32 temp_r0;
    u16 idx;

    temp_r5 = &arg0->ents[arg0->unk160];
    arg1->unk4 = temp_r5->unkC;
    var_r7 = temp_r5->unk4;
    temp_r6 = arg0->unk10C;
    temp_r8 = temp_r6 + 0x3C0;
    if (var_r7 == arg0->unk104) {
        var_r7 = arg0->unk110;
    }
    if (temp_r8 > var_r7 && (temp_r0 = temp_r8 - var_r7, temp_r0 < 0x3C0)) {
        arg1->unk8 = (temp_r0 * 2) / 3;
    } else {
        arg1->unk8 = -1;
    }
    if (temp_r6 < var_r7 && var_r7 <= temp_r8) {
        idx = arg0->unk160 + 1;
        arg0->unk160 = idx;
        if (idx >= arg0->unk130) {
            arg0->unk160 = 0;
        }
    }
}

void fn_800EA028(RingBuf *arg0, u32 arg1) {
    extern void **lbl_801FF89C;
    extern void **lbl_801FF8A0;
    extern u16 lbl_801FF8B0;
    extern u16 lbl_801FF8B2;
    void **node;
    s16 *src;
    s16 *dst;
    u32 n;
    u32 i;
    s32 v;
    node = q_pop(&lbl_801FF89C);
    n = arg0->unk110 - arg0->unk10C;
    if (n > arg1) n = arg1;
    src = (s16 *)arg0->unk10C;
    dst = (s16 *)(node + 3);
    for (i = 0; (s32)i < (s32)n; i += 4) {
        v = (*src++ * lbl_801FF8B2) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * lbl_801FF8B0) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    src = (s16 *)arg0->unk104;
    for (; i < arg1; i += 4) {
        v = (*src++ * lbl_801FF8B2) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * lbl_801FF8B0) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    fn_800E9F80(arg0, (RingOut *)node);
    q_push(&lbl_801FF8A0, node);
    arg0->unk10C += arg1;
    if (arg0->unk10C >= arg0->unk110) {
        arg0->unk10C = arg0->unk104 + (arg0->unk10C - arg0->unk110);
    }
}

s32 fn_800EA258(Obj800EA *o, s32 arg1, u32 arg2) {
    u32 n;
    s32 i;
    s32 t0, t1;
    Ent800EA *e;
    o->unk118 = arg2;
    n = o->unk12C;
    if (!(o->unk162 & 8)) {
        if (o->unk118 >= o->unk1C) {
            o->unk15C++;
            t0 = o->unk140;
            t1 = o->unk144;
            o->unk13C = t1;
            o->unk138 = t0;
            o->unk118 = 0;
        }
    } else if (o->unk118 <= 10 && (o->unk164 & 0x40)) {
        o->unk15C++;
        t0 = o->unk140;
        t1 = o->unk144;
        o->unk13C = t1;
        o->unk138 = t0;
        o->unk118 = 0;
        o->unk164 &= ~0x40;
    } else if (o->unk118 >= o->unk1C - 2) {
        o->unk164 |= 0x40;
    }
    for (i = 0; i < n; i++) {
        e = &o->unkF0[i];
        if (o->unk118 == e->pos) {
            switch (e->state) {
            case 1:
                o->unkFC(o, o->unkF0[i].a, arg1);
                o->unkF0[i].state = 2;
                return 1;
            case 2:
                return 2;
            default:
                break;
            }
        }
    }
    return 0;
}

void fn_800EA8C4(void) {
    extern void *lbl_801FF8A4;
    extern void *lbl_801FF8A8;
    extern u32 lbl_801FF8B8;
    void **n;
    if (lbl_801FF8B8 != 0) {
        while ((n = q_pop(&lbl_801FF8A8)) != NULL) {
            q_push(&lbl_801FF8A4, n);
        }
    }
}

void fn_800EA968(void) {
    extern void *lbl_801FF89C;
    extern void *lbl_801FF8A4;
    extern u32 lbl_801FF8B8;
    void **n;
    if (lbl_801FF8B8 != 0) {
        n = q_pop(&lbl_801FF8A4);
        if (n != NULL) {
            q_push(&lbl_801FF89C, n);
        }
    }
}

void fn_800EAA08(void) {
    extern u8 *lbl_801FF8B8;
    extern u8 *lbl_801FF8A4;
    u8 *r = lbl_801FF8B8;
    if (r != NULL) {
        if (lbl_801FF8A4 != NULL) {
            *(s32 *)(r + 0x11C) = *(s32 *)(lbl_801FF8A4 + 4);
            if (*(s32 *)(lbl_801FF8A4 + 8) >= fn_80109FEC()) {
                *(s32 *)(r + 0x11C) = *(s32 *)(r + 0x11C) + 1;
            }
        }
        *(u64 *)(r + 0x148) = *(u64 *)(r + 0x140);
        *(s64 *)(r + 0x140) = OSGetTime();
    }
}

s32 fn_800EACF0(void) {
    extern u8 *lbl_801FF8B8;
    u16 t;
    if (lbl_801FF8B8 == NULL) {
        return 5;
    }
    t = *(u16 *)(lbl_801FF8B8 + 0x164);
    if (t & 0x10) {
        return 2;
    }
    if (t & 0x22) {
        return 1;
    }
    return 0;
}

void fn_800EAD30(void) {
    extern u8 *lbl_801FF8B8;
    u8 *p = lbl_801FF8B8;
    if (p != NULL) {
        *(u16 *)(p + 0x164) &= ~0x32;
    }
}

void fn_800EAD50(void) {
    extern u8 *lbl_801FF8B8;
    if (lbl_801FF8B8 != NULL) {
        *(u16 *)(lbl_801FF8B8 + 0x164) |= 0x22;
    }
}

void fn_800EAD6C(void) {
    extern u8 *lbl_801FF8B8;
    u8 *p = lbl_801FF8B8;
    if (p != NULL) {
        *(u16 *)(p + 0x164) &= ~4;
    }
}

s32 fn_800EAD88(void) {
    extern u8 *lbl_801FF8B8;
    u8 *p = lbl_801FF8B8;
    if (p == NULL) {
        return -1;
    }
    return *(u16 *)(p + 0x150);
}

s32 fn_800EADA4(void) {
    extern u8 *lbl_801FF8B8;
    if (lbl_801FF8B8 == NULL) {
        return -1;
    }
    return *(u16 *)(lbl_801FF8B8 + 0x152);
}

void fn_800EADC0(f32 farg0, f32 farg1) {
    extern s16 lbl_801FF8B0;
    extern s16 lbl_801FF8B2;
    extern f32 lbl_80201578;
    extern f32 lbl_8020157C;
    extern f32 lbl_80201580;
    extern f32 lbl_80201584;
    f32 var_f1;
    f32 var_f2;

    var_f1 = farg0;
    var_f2 = farg1;
    if (var_f1 < lbl_80201578) {
        var_f1 = lbl_80201578;
    } else if (var_f1 > lbl_8020157C) {
        var_f1 = lbl_8020157C;
    }
    if (var_f2 < lbl_80201578) {
        var_f2 = lbl_80201578;
    } else if (var_f2 > lbl_8020157C) {
        var_f2 = lbl_8020157C;
    }
    lbl_801FF8B0 = (s16) ((lbl_80201584 * var_f1) + lbl_80201580);
    lbl_801FF8B2 = (s16) ((lbl_80201584 * var_f2) + lbl_80201580);
}

s32 fn_800EAE44(void) {
    extern u8 *lbl_801FF8B8;
    extern char lbl_801A8760[];
    s32 fn_800EB6F4(s32);
    void fn_800077F8(void *, void *);
    if (lbl_801FF8B8 != NULL && ((s32 (*)(s32))fn_800E9748)(*(s32 *)(lbl_801FF8B8 + 0x168)) != 0 && fn_800EB6F4(*(s32 *)(lbl_801FF8B8 + 0x16C)) != 0) {
        fn_800077F8(lbl_801A8760, lbl_801FF8B8);
        lbl_801FF8B8 = NULL;
        return 1;
    }
    return 0;
}

void *fn_800EAEB4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s16 arg5) {
    extern void fn_800077F8(void *, void *);
    extern void *fn_80007870(void *, s32);
    extern u32 fn_800E97DC(void *, s32);
    extern void fn_800EB6F4(u32);
    extern u32 fn_800EB77C(void *, s32, s32, s32);
    extern void fn_80177440();
    extern char lbl_801A8760[];
    extern void **lbl_801FF898;
    extern void **lbl_801FF89C;
    extern s32 lbl_801FF8A0;
    extern s32 lbl_801FF8A4;
    extern s32 lbl_801FF8A8;
    extern s32 lbl_801FF8AC;
    extern s16 lbl_801FF8B0;
    extern s16 lbl_801FF8B2;
    extern u8 *lbl_801FF8B8;
    extern f32 lbl_80201588;
    u8 *p;
    void **node;
    int i;
    volatile s32 dummy;

    fn_80177440();
    if (lbl_801FF8B8 != NULL) {
        return NULL;
    }
    lbl_801FF8B8 = fn_80007870(lbl_801A8760, 0x1FE0);
    p = lbl_801FF8B8;
    if (lbl_801FF8B8 == NULL) {
        lbl_801FF8B8 = NULL;
        return NULL;
    }
    lbl_801FF898 = (void **)(p + 0x180);
    i = 0;
    lbl_801FF89C = NULL;
    node = lbl_801FF898;
    lbl_801FF8A0 = 0;
    lbl_801FF8A4 = 0;
    lbl_801FF8A8 = 0;
    lbl_801FF8AC = 0;
    do {
        q_push(&lbl_801FF89C, node);
        i++;
        node = (void **)((u8 *)node + 0x3CC);
    } while (i < 8);
    *(s32 *)(p + 0xFC) = arg4;
    *(s16 *)(p + 0x162) = arg5;
    *(s16 *)(p + 0x164) = 0x2B;
    *(u32 *)(p + 0x16C) = fn_800EB77C(p, arg0, arg1, arg2);
    if (*(u32 *)(p + 0x16C) == 0) {
        fn_800077F8(lbl_801A8760, p);
        lbl_801FF8B8 = NULL;
        return NULL;
    }
    *(u32 *)(p + 0x168) = fn_800E97DC(p, arg3);
    if (*(u32 *)(p + 0x168) == 0) {
        fn_800EB6F4(*(u32 *)(p + 0x16C));
        fn_800077F8(lbl_801A8760, p);
        lbl_801FF8B8 = NULL;
        return NULL;
    }
    *(s16 *)(p + 0x15C) = 0;
    lbl_801FF8B0 = (s16)lbl_80201588;
    lbl_801FF8B2 = (s16)lbl_80201588;
    return p;
}

void fn_800EB07C(void) {
    M2C_UNK fn_800E9CDC();
    M2C_UNK fn_800EB8EC();
    extern s32 lbl_801FF898;
    extern s32 lbl_801FF8B8;
    lbl_801FF8B8 = 0;
    lbl_801FF898 = 0;
    fn_800EB8EC();
    fn_800E9CDC();
}

void fn_800EB0AC(s32 arg0) {
    extern char lbl_801CDA70[];
    void fn_800FA78C(char *, s32, s32);
    if (arg0 == -1) {
        fn_800FA78C(lbl_801CDA70, 4, 0);
    } else {
        fn_800FA78C(lbl_801CDA70, 1, 0);
    }
}

s32 fn_800EB0FC(void *dst, s32 off, s32 size) {
    extern char lbl_801CC760[];
    extern u8 *lbl_801FF8B8;
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    void fn_800FAC54(void *);
    void fn_800FAD30(void *);
    void *memcpy(void *, const void *, u32);
    char *b = lbl_801CC760;
    u8 *base = lbl_801FF8B8;
    u8 *e;
    u32 i;
    fn_800FAC54(b + 0x1370);
    e = lbl_801FF8D0;
    for (i = 0; i < lbl_801FF8C8; i++, e += 0x14) {
        if (*(u16 *)(e + 0x12) == *(u16 *)(base + 0x15A) && *(u16 *)(e + 0x10) == 2
            && *(s32 *)(e + 8) <= off && off < *(s32 *)(e + 0xC)) {
            if (off + size > *(s32 *)(e + 0xC)) {
                size = *(s32 *)(e + 0xC) - off;
            }
            memcpy(dst, (u8 *)*(s32 *)e + off - *(s32 *)(e + 8), size);
            fn_800FAD30(b + 0x1370);
            return size;
        }
    }
    fn_800FAD30(b + 0x1370);
    return 0;
}

s32 fn_800EB1D4(s32 arg0) {
    extern char lbl_801CC760[];
    extern u8 *lbl_801FF8B8;
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    extern s32 lbl_801FF8D8;
    void fn_800FAC54(void *);
    void fn_800FAD30(void *);
    void fn_800FA78C(void *, s32, s32);
    char *b = lbl_801CC760;
    u8 *base = lbl_801FF8B8;
    u8 *e;
    u32 i;
    fn_800FAC54(b + 0x1370);
    e = lbl_801FF8D0;
    for (i = 0; i < lbl_801FF8C8; i++, e += 0x14) {
        if (*(u16 *)(e + 0x12) == *(u16 *)(base + 0x15A) && *(u16 *)(e + 0x10) == 2
            && *(s32 *)(e + 8) <= lbl_801FF8D8 && lbl_801FF8D8 < *(s32 *)(e + 0xC)
            && *(s32 *)(e + 0xC) <= lbl_801FF8D8 + arg0) {
            *(u16 *)(e + 0x10) = 0;
            lbl_801FF8D8 += arg0;
            fn_800FAD30(b + 0x1370);
            fn_800FA78C(b + 0x1310, 3, 1);
            return 1;
        }
    }
    fn_800FAD30(b + 0x1370);
    return 0;
}

s32 fn_800EB5AC(void) {
    s32 fn_80107924(void *);
    extern u32 lbl_801FF8CC;
    extern void *lbl_801FF8E0;
    if (lbl_801FF8E0 != NULL) {
        if (lbl_801FF8CC != 0) {
            return -1;
        }
        return fn_80107924(lbl_801FF8E0);
    }
    return -1;
}

s32 fn_800EB5F4(u8 *arg0, s32 arg1) {
    extern u8 lbl_801CC760[];
    extern u8 *lbl_801FF8B8;
    extern u32 lbl_801FF8C8;
    extern u8 *lbl_801FF8D0;
    extern s32 lbl_801FF8D4;
    extern s32 lbl_801FF8D8;
    extern s32 lbl_801FF8DC;
    void fn_800FA78C(void *, s32, s32);
    void fn_800FAC54(void *);
    void fn_800FAD30(void *);
    u8 *b = lbl_801CC760;
    u8 *p = lbl_801FF8B8;
    s32 left, n, off;
    u8 *e;
    u32 i;
    if (lbl_801FF8DC < lbl_801FF8D4 + arg1) {
        lbl_801FF8D4 = 0;
        fn_800FAC54(b + 0x1370);
        e = lbl_801FF8D0;
        for (i = 0; i < lbl_801FF8C8; i++) {
            u16 a = *(u16 *)(e + 0x12);
            u16 c = *(u16 *)(p + 0x15A);
            if (a != c && (u16)(a - c) > 0x8000) {
                *(u16 *)(e + 0x10) = 0;
            }
            e += 0x14;
        }
        fn_800FAD30(b + 0x1370);
        fn_800FA78C(b + 0x1310, 3, 1);
    }
    left = arg1;
    off = lbl_801FF8D4;
    while (1) {
        n = fn_800EB0FC(arg0, off, left);
        if (n == 0) continue;
        left -= n;
        off += n;
        arg0 += n;
        if (left <= 0) break;
    }
    off = lbl_801FF8D4;
    lbl_801FF8D8 = off;
    lbl_801FF8D4 = off + arg1;
    fn_800EB1D4(arg1);
    return arg1;
}

s32 fn_800EB6F4(void) {
    extern char lbl_801A8760[];
    extern char lbl_801CDA70[];
    extern u32 lbl_801FF8B8;
    extern s32 lbl_801FF8C0;
    extern s32 lbl_801FF8D0;
    extern s32 lbl_801FF8E0;
    void OSCancelThread();
    void fn_80104FBC(s32);
    void fn_800077F8(void *, s32);
    s32 fn_800FA854(void *, void *, s32);
    s32 sp, pad;
    if (lbl_801FF8B8 == 0) {
        return 0;
    }
    OSCancelThread();
    fn_80104FBC(lbl_801FF8E0);
    fn_800077F8(lbl_801A8760, lbl_801FF8C0);
    lbl_801FF8D0 = 0;
    lbl_801FF8C0 = 0;
    lbl_801FF8E0 = 0;
    while (fn_800FA854(lbl_801CDA70, &sp, 0) != 0) {}
    return 1;
}

void *fn_800EB77C(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_800077F8(void *, u32);
    extern void *fn_80007870(void *, s32);
    extern void fn_800EF0E8(void *, s32);
    extern s32 fn_800FA854(void *, void *, s32);
    extern s32 fn_800FCB14(void *, void *, s32, void *, s32, s32, s32);
    extern void fn_800FCED4(void *);
    extern s32 fn_80104EF4(s32, s32);
    extern char fn_800EB2C0[];
    extern char lbl_801A8760[];
    extern char lbl_801CC760[];
    extern u32 lbl_801FF8C0;
    extern s32 lbl_801FF8C4;
    extern s32 lbl_801FF8C8;
    extern s32 lbl_801FF8CC;
    extern s32 lbl_801FF8D0;
    extern s32 lbl_801FF8E0;
    char sp18[8];
    char *base = lbl_801CC760;
    s32 temp_r26;
    s32 temp_r27;

    if (lbl_801FF8C0 != 0) {
        return 0;
    }
    lbl_801FF8C4 = arg2;
    lbl_801FF8C8 = arg3;
    temp_r27 = ((arg2 * arg3) + 0x1F) & ~0x1F;
    temp_r26 = ((arg3 * 0x14) + 0x1F) & ~0x1F;
    lbl_801FF8C0 = (u32)fn_80007870(lbl_801A8760, temp_r27 + temp_r26 + 0x40);
    if (lbl_801FF8C0 == 0) {
        return 0;
    }
    lbl_801FF8D0 = lbl_801FF8C0 + temp_r27;
    lbl_801FF8E0 = lbl_801FF8D0 + temp_r26;
    fn_800EF0E8(base + 0x1388, arg1);
    if (fn_80104EF4(arg1, lbl_801FF8E0) == 0) {
        fn_800077F8(lbl_801A8760, lbl_801FF8C0);
        lbl_801FF8E0 = 0;
        lbl_801FF8D0 = 0;
        lbl_801FF8C0 = 0;
        return 0;
    }
    while (fn_800FA854(base + 0x1310, sp18, 0) != 0) {
    }
    *(s16 *)((char *)arg0 + 0x158) = 0;
    lbl_801FF8CC = 0;
    if (fn_800FCB14(base, fn_800EB2C0, arg1, base + 0x1310, 0x1000, 8, 1) == 0) {
        fn_800077F8(lbl_801A8760, lbl_801FF8C0);
        lbl_801FF8E0 = 0;
        lbl_801FF8D0 = 0;
        lbl_801FF8C0 = 0;
        return 0;
    }
    fn_800FCED4(base);
    return base;
}

void fn_800EB8EC(void) {
    void fn_800FA72C(void *, void *, s32);
    void fn_800FAC1C(void *);
    extern char lbl_801CC760[];
    extern s32 lbl_801FF8C0;
    extern s32 lbl_801FF8D0;
    extern s32 lbl_801FF8E0;
    lbl_801FF8C0 = 0;
    lbl_801FF8D0 = 0;
    lbl_801FF8E0 = 0;
    fn_800FA72C(lbl_801CC760 + 0x1310, lbl_801CC760 + 0x1330, 0x10);
    fn_800FAC1C(lbl_801CC760 + 0x1370);
}

extern void fn_800F7D94(void *, s32);
void fn_800EB940(char *arg0, u8 *arg1, u8 *arg2) {
    u16 w = *(u16 *)(arg0 + 0x150);
    u16 h = *(u16 *)(arg0 + 0x152);
    s32 hw = (s32)w / 2;
    u8 *y0 = arg1;
    u8 *y1 = arg1 + w;
    u8 *u = arg1 + w * h;
    u8 *v = u + hw * ((s32)h / 2);
    u32 *dst = (u32 *)(arg2 + (*(u16 *)(arg0 + 0x156) * 0x500 + *(u16 *)(arg0 + 0x154) * 2));
    s32 y, x, k;
    for (y = 0; y < h; y += 2) {
        for (x = 0; x < w; x += 8) {
            for (k = 0; k < 4; k++) {
                u32 c = ((u32)u[k] << 16) | v[k];
                dst[k] = ((u32)y0[2 * k] << 24) | ((u32)y0[2 * k + 1] << 8) | c;
                dst[k + 0x140] = ((u32)y1[2 * k] << 24) | ((u32)y1[2 * k + 1] << 8) | c;
            }
            u += 4;
            v += 4;
            y0 += 8;
            y1 += 8;
            dst += 4;
        }
        y0 = y1;
        y1 += w;
        dst += 0x280 - hw;
    }
    fn_800F7D94(arg2, 0x96000);
}

void *__va_arg(__va_list_struct *ap, unsigned char type) {
    char *addr;
    char *regp = &ap->gpr;
    int reg = *regp;
    int max_reg = 8;
    int size = 4;
    int inc = 1;
    int even = 0;
    int base = 0;
    int stride = 4;

    if (type == 4) {
        addr = (char *)(((int)ap->input_arg_area + 15) & ~15);
        ap->input_arg_area = addr + 16;
        return addr;
    }
    if (type == 3) {
        regp = &ap->fpr;
        reg = *regp;
        size = 8;
        base = 32;
        stride = 8;
    }
    if (type == 2) {
        size = 8;
        max_reg = 7;
        if (reg & 1) {
            even = 1;
        }
        inc = 2;
    }
    if (reg < max_reg) {
        reg += even;
        *regp = reg + inc;
        addr = ap->reg_save_area + (base + reg * stride);
    } else {
        int mask = ~(size - 1);
        *regp = 8;
        addr = (char *)(mask & ((size + (int)ap->input_arg_area) - 1));
        ap->input_arg_area = addr + size;
    }
    if (type == 0) {
        addr = *(char **)addr;
    }
    return addr;
}
typedef struct Ent { s32 a; s32 b; s32 c; s32 d; u8 e; u8 pad; u16 f; s32 g; } Ent;
extern void fn_800B1104(void);
