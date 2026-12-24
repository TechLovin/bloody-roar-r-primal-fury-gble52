/* 0x800DB7BC-0x800E4388. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern u32 HSD_Rand();

#define FLD(p, o, t) (*(t *)((u8 *)(p) + (o)))

typedef struct { f32 x, y, z; } V3F;
extern f32 PSVECMag(void *);

#define W32_(v) (*(volatile f32 *)0xCC008000 = (v))

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

extern f32 lbl_80201478;
extern f32 lbl_8020147C;
extern f32 PSVECMag(void *);
typedef struct { u8 r, g, b, a; } Col800DD07C;
typedef struct { f32 x, y, z; } Vec_E1D48;

static inline void fn_800E1D48_norm(Vec_E1D48 *v, Vec_E1D48 *o) {
    f32 l = PSVECMag(v);
    if (lbl_8020147C != l) {
        l = lbl_80201478 / l;
        o->x = v->x * l;
        o->y = v->y * l;
        o->z = v->z * l;
    }
}

static inline void fn_800E1D48_cross(Vec_E1D48 *a, f32 *b, Vec_E1D48 *o) {
    o->x = a->y * b[2] - a->z * b[1];
    o->y = a->z * b[0] - a->x * b[2];
    o->z = a->x * b[1] - a->y * b[0];
}

static inline void fn_800E1D48_scale(Vec_E1D48 *v, f32 s, Vec_E1D48 *o) {
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}

static inline void fn_800DD07C_norm(f32 *v, f32 *o) {
    f32 l = PSVECMag(v);
    if (0.0f != l) {
        l = 1.0f / l;
        o[0] = v[0] * l;
        o[1] = v[1] * l;
        o[2] = v[2] * l;
    }
}

typedef struct E10D8Item {
    char pad0[0x10];
    s32 f10;
    f32 f14[3];
    f32 f20, f24, f28;
    f32 f2C, f30, f34;
    f32 *f38;
    s16 f3C;
    s16 f3E;
} E10D8Item;
typedef struct E10D8Node {
    E10D8Item *item;
    s32 pad4;
    struct E10D8Node *next;
} E10D8Node;
typedef struct E10D8Owner {
    char pad[0x108];
    u32 f108;
    char pad2[0x120 - 0x10C];
    u32 f120;
} E10D8Owner;
typedef struct E10D8Obj {
    u32 f0;
    s32 state;
    char pad8[8];
    E10D8Node *list;
    char pad14[0x10];
    E10D8Owner *f24;
    s32 f28;
    u32 f2C;
    s32 f30;
    char pad34[8];
    s16 f3C;
    s16 f3E;
    u32 f40;
    s32 f44;
    f32 f48;
} E10D8Obj;
typedef struct DB918Obj {
    u32 f0; s32 state; struct { char pad[0x108]; u32 f108; char pad2[0x14]; u32 f120; } *f8; u32 fC;
    s32 f10; f32 f14[3]; f32 f20[3]; char pad2C[8]; s32 f34; char f38[0x20];
    s16 f58; s16 pad5A; s16 f5C; s16 f5E; s32 *f60; char pad64[0xC]; f32 f70; s32 f74;
} DB918Obj;
typedef struct { char pad[0x54]; s32 f54; s32 f58; } DB918Glob;
typedef struct D67CElem { char pad0[4]; s32 f4; f32 f8[3]; f32 f14[3]; f32 f20[3]; char pad2C[8]; } D67CElem;
typedef struct D67CObj {
    u32 f0; s32 state; struct { char pad[0x14]; s32 f14; char pad18[0xF0]; u32 f108; char pad10C[0x14]; u32 f120; } *f8; u32 fC;
    s32 f10; D67CElem *f14; s16 f18; s16 f1A; s16 f1C; s16 f1E; s16 f20; s16 pad22; s16 f24; s16 f26; u32 f28; char pad2C[4]; f32 f30; s32 f34;
} D67CObj;
typedef struct E2718 {
    u32 flags;
    u8 pad4[0x10];
    void *obj;
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 p[3];
    u32 n;
    f32 step;
} E2718;
typedef struct E2434Ref { u8 pad0[0x108]; u32 f108; u8 pad10C[0x120-0x10C]; u32 f120; } E2434Ref;
typedef struct E2434Out { u8 pad0[8]; f32 x; f32 y; f32 z; } E2434Out;
typedef struct E2434Flag { u8 pad[0x14]; s16 f14; } E2434Flag;
typedef struct E2434Glob { char pad[0x54]; s32 f54; s32 f58; } E2434Glob;
typedef struct E2434Obj {
    u32 flags;
    s32 state;
    E2434Ref *ref;
    s32 fC;
    u32 f10;
    void *f14;
    f32 pos[3];
    f32 x, y, z;
    f32 x0, y0, z0;
    f32 x1, y1, z1;
    u8 pad48[0xE];
    s16 f56;
    s16 f58;
    s16 f5A;
    E2434Flag *f5C;
    E2434Out *f60;
} E2434Obj;
typedef struct E007CNode {
    s32 f0;
    s32 pad4;
    struct E007CNode *next;
} E007CNode;
typedef struct E007CItem {
    char pad0[0x10];
    s32 f10;
    char f14[0xC];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
} E007CItem;
typedef struct E007CRef {
    char pad[0x108];
    u32 f108;
} E007CRef;
typedef struct E007CObj {
    u32 f0;
    s32 state;
    char pad8[8];
    E007CNode *list;
    char pad14[4];
    E007CRef *f18;
    s32 f1C;
    u32 f20;
    s32 f24;
    char pad28[8];
    s16 f30;
    s16 f32;
    u32 f34;
    s32 f38;
    f32 f3C;
} E007CObj;
typedef struct PoolNode {
    struct PoolNode *next;
    struct PoolNode *prev;
    struct PoolNode *link;
    struct PoolHead *owner;
    char pad[0x28];
    int tag;
} PoolNode;
typedef struct PoolHead {
    int a0;
    int pad4;
    int a8;
    void *aC;
    PoolNode *a10;
    int a14;
    int a18;
    PoolNode *a1C;
    int a20;
    char pad[0x1C];
} PoolHead;
typedef struct E0 {
    u32 unk0; s32 unk4; s32 unk8; struct E1 *unkC; struct E1 *unk10;
    s32 unk14; s32 *unk18; s32 unk1C; s32 unk20; s32 unk24; void *unk28;
    s16 unk2C; s16 unk2E; s32 pad30[2]; s32 unk38; f32 unk3C;
} E0;
typedef struct E1 {
    struct E1 *unk0; void *unk4; struct E1 *unk8; E0 *unkC; s32 pad[10]; void *unk38;
} E1;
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
extern f32 PSVECMag(void *);
typedef struct S9E4C {
    s32 count;
    s32 type;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 items[1];
} S9E4C;
typedef struct S9E4C *A9E4C;
typedef struct F9A4_Obj8 { int pad0; int unk4; } F9A4_Obj8;
typedef struct F9A4_Seg {
    f32 pos[3]; f32 scale; s16 count; s16 head; f32 a[3]; f32 b[3]; f32 c[3]; f32 d[3];
    struct V3 *buf0; struct V3 *buf1;
} F9A4_Seg;
typedef struct F9A4_Ctx {
    char pad0[4]; int unk4; F9A4_Obj8 *unk8; char padC[0x1c-0xc]; F9A4_Seg seg[3];
    s16 unk100; s16 unk102; s16 unk104; s16 unk106; s32 unk108; void *unk10C; s32 unk110; s32 unk114; f32 unk118;
} F9A4_Ctx;
typedef struct F9A4_Arg { char pad[0x2c]; F9A4_Ctx *unk2C; } F9A4_Arg;
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;
extern f32 lbl_8020147C;
extern f32 lbl_802014C4;

#define F_(p, o) (*(f32 *)((u8 *)(p) + (o)))

#define W32_(v) (*(volatile f32 *)0xCC008000 = (v))

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

static inline void vtx_dfacc(u8 *p, s32 c, f32 u, f32 v) {
    W32_(F_(p, 0)); W32_(F_(p, 4)); W32_(F_(p, 8));
    W8_(0); W8_(0); W8_(0); W8_(c); W32_(u); W32_(v);
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifoF.f32 = s; GXWGFifoF.f32 = t;
}

static inline void trail_vtx(struct V3 *buf, s32 idx, u8 alpha, f32 s, f32 t) {
    GXPosition3f32(((f32 *)buf)[idx * 3], ((f32 *)buf)[idx * 3 + 1], ((f32 *)buf)[idx * 3 + 2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(s, t);
}

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);
typedef struct { f32 x, y, z; } V3_DE148;
typedef struct { u8 pad[0x2c]; V3_DE148 *v; u8 r, g, b, a; } S_DE148;
typedef struct { u8 pad[0x14]; S_DE148 *e; s16 cnt; s16 mod; s16 n; s16 cur; u8 pad2[2]; s16 sel; u8 pad3[8]; f32 t; f32 alpha; } O_DE148;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Spline800E { u8 pad0[0x2C]; s16 max; s16 steps; } Spline800E;
typedef struct Trail800D { u32 flags; u8 pad4[0x10]; f32 cur[3]; f32 prev[3]; s32 id; s32 id2; void *obj; f32 pos[3]; V3 *buf; s32 *ids; u8 pad4C[8]; s16 max; s16 count; s16 head; s16 steps; } Trail800D;
typedef struct Trail800E { u8 pad0[0x10]; void *obj; f32 pos[3]; f32 cur[3]; f32 prev[3]; V3 *buf; s16 count; s16 head; } Trail800E;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct {
    u32 f0, f4, f8, fC, f10, f14, f18;
    u8 pad1C[0x44];
    u8 body[0xA0];
    s16 s100, s102, s104;
    u8 pad106[6];
    u8 *f10C;
    s32 f110;
    s32 f114;
    f32 f118;
} Obj800DE850;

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

extern s32 GObj_Create(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
s32 fn_80006854(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
s32 *fn_80008064(s32 arg0, s32 arg1, AllocNode **arg2);
s32 fn_800083D4(void);
void fn_800085D0();
extern void fn_800077F8(void *, s32);
extern void fn_80013BC4(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fn_80013BC4(void);
void PSMTXIdentity(void *);
extern void *memset(void *, int, u32);
extern int abs(int);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern s32 fn_80046868();
s32 fn_80046868();
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void fn_800085D0();
extern s32 *fn_80007F88(s32, void *, s32);
extern void *fn_800A51E4(s32);
extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void *fn_800A51E4(s32 arg0);
extern void PSMTXMultVec(void *, f32 *, f32 *);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXSetNumTexGens(s32);
extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
extern void GXLoadTexObj(void *, s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
void fn_800C5380(f32 *out, f32 x, f32 y);
void fn_800C54CC(void *arg0, void *arg1, void *arg2, f32 farg0);
void fn_800C5500(f32 *out, f32 *in);
extern void fn_80165BC8(s32, s32, s32);
void fn_800C9E4C(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3);
void fn_800C9F8C(s32 a0, s32 arg1, s32 arg2, s32 arg3);
extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32);
void fn_800CA0D8(char *a, char *b, f32 *c);
extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32);
extern void GXPeekZ(u32, u32, u32 *);
s32 fn_800CA2F4(char *p, f32 *c, u32 arg2);
extern void *fn_800E2AB0();
extern void *fn_800DD4D4(void *, s32, s32, s32, s32, s32);
extern u8 *fn_800E0F10(s32, s32, u8 *, s32, s32, s32);
void *fn_800E2374(char *, s32, s32, s32);
typedef struct E7BC {
    s32 unk0; s32 unk4; struct E7BC *unk8; s32 unkC; s32 unk10;
    u8 pad14[0x20]; s32 unk34; u8 pad38[0xC]; s32 unk44; s32 unk48;
    u8 pad4C[8]; s16 unk54; u8 pad56[4]; s16 unk5A; u8 pad5C[4];
    void *unk60; u8 pad64[8]; f32 unk6C; f32 unk70; s32 unk74;
} E7BC;

E7BC *fn_800DB7BC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void fn_800DB918(void);
    extern void fn_800DC09C(void);
    extern void fn_800DD494(void);
    extern s32 lbl_801FF870;
    extern f32 lbl_80201478;
    extern s32 GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void GObj_InitUserData(s32, s32, void *, void *);
    extern void *fn_80008064(s32, void *, s32);
    extern s32 fn_80007870(void *, s32);
    s32 h;
    f32 z;
    s32 pad[6];
    E7BC *p = (E7BC *)fn_80008064(0x10, (void *)fn_800DB918, lbl_801FF870);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fn_800DC09C, 0x14, 0xFF);
    GObj_InitUserData(h, 0x70, (void *)fn_800DD494, p);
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
    {
        s32 m = fn_80007870(lbl_801A8760, p->unk54 * 0x10);
        E7BC *q = p;
        q->unk44 = m;
        q->unk48 = m + q->unk54 * 0xC;
    }
    return p;
}

s32 fn_800DB918(DB918Obj *arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA1F8[];
    extern void fn_800083D4(void);
    extern void fn_800DBC2C(void *);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    #define G ((DB918Glob *)lbl_801A8D78)
    if (arg1 != 0) {
        u32 f;
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            f = arg0->f0;
            if (!(f & 0x100) && G->f58 == 0x3E9) {
                arg0->state = 0xF1;
                fn_800083D4();
                return 1;
            }
            if ((f & 0x80) && (arg1 & 0x800) && G->f54 == 0) {
                if (G->f58 == 0x3F3) {
                    arg0->f0 |= 0x10000;
                }
                if (G->f58 == 0x3F2) {
                    arg0->f0 &= ~0x10000;
                }
            }
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
    case 1:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        if (!(arg0->f0 & 4) && arg0->fC != arg0->f8->f108) {
            arg0->state = 0xF0;
            arg0->f5E = arg0->f74;
        }
        if ((arg0->f0 & 8) && !(arg0->f8->f120 & 0xC0000000)) {
            arg0->state = 0xF0;
            arg0->f5E = arg0->f74;
        }
        break;
    case 0xF0:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        break;
    }
    switch (arg0->state) {
    case 0:
        if (arg0->f58 == 0) {
            PSMTXMultVec(arg0->f34, arg0->f38, arg0->f14);
            PSMTXMultVec(arg0->f34, arg0->f38, arg0->f20);
            arg0->f58++;
        }
        arg0->f20[0] = arg0->f14[0];
        arg0->f20[1] = arg0->f14[1];
        arg0->f20[2] = arg0->f14[2];
        PSMTXMultVec(arg0->f34, arg0->f38, arg0->f14);
        if (--arg0->f5C <= 0) {
            arg0->f58 = 0;
            arg0->state = 1;
        }
        break;
    case 1:
        fn_800DBC2C(arg0);
        if (arg0->f5E > -1) {
            arg0->f5E--;
        }
        if (arg0->f5E == 0 || *arg0->f60 != 0) {
            arg0->state = 0xF0;
            arg0->f5E = arg0->f74;
        }
        break;
    case 0xF0:
        arg0->f70 = (f32)arg0->f5E / (f32)arg0->f74;
        if (--arg0->f5E < 0) {
            arg0->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(arg0->f10);
        break;
    }
    return 0;
}

void fn_800DBC2C(Trail800D *a) {
    extern f32 lbl_80201480;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    f32 p[3];
    f32 buf[9];
    f32 *u = buf;
    f32 *q = buf + 3;
    f32 *t = buf + 6;
    f32 step = lbl_80201478 / (f32)a->steps;
    f32 s = step;
    s32 idx = a->head;
    s32 id = 0;
    s32 i;
    f32 half, one;
    PSMTXMultVec(a->obj, a->pos, p);
    if (a->flags & 0x40000) {
        id = fn_800CA2F4((char *)fn_80046868(0), p, 0x3E8);
    }
    one = lbl_80201478;
    half = lbl_80201480;
    for (i = 0; i < a->steps; i++) {
        f32 om = one - s;
        f32 w1 = om * s + half;
        f32 w2 = s * s * half;
        f32 w0 = om * om * half;
        vscale3(t, a->prev, w0);
        vscale3(q, a->cur, w1);
        vscale3(u, p, w2);
        vadd3(t, t, q);
        vadd3((f32 *)&a->buf[idx], t, u);
        a->ids[idx] = a->id;
        if (a->count < a->max) {
            a->count++;
        }
        s += step;
        idx = (idx + 1) % a->max;
    }
    {
        V3 *d = &a->buf[idx];
        d->x = p[0];
        d->y = p[1];
        d->z = p[2];
    }
    a->ids[idx] = id;
    a->head = idx;
    a->prev[0] = a->cur[0];
    a->prev[1] = a->cur[1];
    a->prev[2] = a->cur[2];
    a->cur[0] = p[0];
    a->cur[1] = p[1];
    a->cur[2] = p[2];
    a->id2 = a->id;
    a->id = id;
}

void fn_800DBEA0(s32 arg0, s32 *arg1) {
    extern s32 lbl_801FEEA0;
    extern void fn_80013BC4();
    s32 sp14[12];
    s32 sp10;
    s32 temp_r3;
    u32 temp_r4;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 0, 2);
    sp10 = lbl_801FEEA0;
    GXSetChanAmbColor(4, &sp10);
    temp_r3 = *arg1;
    temp_r4 = temp_r3 & 1;
    if ((temp_r4 != 0) && (temp_r3 & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (temp_r4 != 0) {
        GXSetZMode(1, 1, 0);
    } else if (temp_r3 & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    HSD_CObjGetViewingMtx(arg0, sp14);
    GXLoadPosMtxImm(sp14, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

void fn_800DC09C(void *arg0, u32 arg1) {
    M2C_UNK fn_800DBEA0(s32, void *);
    M2C_UNK fn_800DC1AC(s32, void *);
    M2C_UNK fn_800DCA44(s32, void *);
    M2C_UNK GXSetVtxDesc(M2C_UNK, M2C_UNK);
    M2C_UNK GXClearVtxDesc();
    M2C_UNK GXSetVtxAttrFmt(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetCullMode(M2C_UNK);
    s32 HSD_CObjGetCurrent();
    s32 *p;
    s32 r30;
    p = *(s32 **)((char *)arg0 + 0x2C);
    r30 = HSD_CObjGetCurrent();
    if (arg1 == 2 && p[1] != 0 && *(s16 *)((char *)p + 0x56) >= 1) {
        if (!(p[0] & 0x10000)) {
            if ((p[0] & 0x100000) && (*(s32 *)(p[2] + 0x128) & 2)) {
                return;
            }
            fn_800DBEA0(r30, p);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            if (!(p[0] & 0x20000)) {
                fn_800DC1AC(r30, p);
            } else {
                fn_800DCA44(r30, p);
            }
            GXSetCullMode(2);
            HSD_StateInvalidate(-1);
        }
    }
}

void fn_800DC1AC(u8 *a0, u8 *a1) {
    extern void fn_800DD07C(void *, void *, f32, f32);
    extern void GXBegin(s32, s32, s32);
    extern f32 lbl_80201490;
    f32 dir[3], d[3], n[3], p0[3], p1[3], q0[3], q1[3], t[3];
    s32 i, cur, nxt, prev;
    f32 f;
    s32 c0, c1, c2, c3;
    s32 *flags;
    f32 *pts;
    if (*(u32 *)a1 & 0x80000) {
        dir[0] = lbl_8020147C;
        dir[1] = lbl_80201478;
        dir[2] = lbl_8020147C;
    } else {
        f32 *x = (f32 *)(*(u8 **)(a0 + 0x24) + 0xC);
        f32 *y = (f32 *)(*(u8 **)(a0 + 0x28) + 0xC);
        d[0] = x[0] - y[0];
        d[1] = x[1] - y[1];
        d[2] = x[2] - y[2];
        fn_800E1D48_norm((Vec_E1D48 *)d, (Vec_E1D48 *)dir);
    }
    if (*(s16 *)(a1 + 0x56) == *(s16 *)(a1 + 0x54)) {
        cur = (*(s16 *)(a1 + 0x58) + 1) % *(s16 *)(a1 + 0x54);
    } else {
        cur = 1;
    }
    nxt = (cur + 1) % *(s16 *)(a1 + 0x54);
    pts = *(f32 **)(a1 + 0x44);
    t[0] = pts[cur * 3] - pts[nxt * 3];
    t[1] = pts[cur * 3 + 1] - pts[nxt * 3 + 1];
    t[2] = pts[cur * 3 + 2] - pts[nxt * 3 + 2];
    t[0] = t[0] + lbl_80201490;
    fn_800E1D48_norm((Vec_E1D48 *)t, (Vec_E1D48 *)d);
    fn_800E1D48_cross((Vec_E1D48 *)d, dir, (Vec_E1D48 *)t);
    t[0] = t[0] + lbl_80201490;
    fn_800E1D48_norm((Vec_E1D48 *)t, (Vec_E1D48 *)n);
    f = *(f32 *)(a1 + 0x68) * *(f32 *)(a1 + 0x6C);
    fn_800E1D48_scale((Vec_E1D48 *)n, f, (Vec_E1D48 *)d);
    fn_800E1D48_scale((Vec_E1D48 *)n, -f, (Vec_E1D48 *)t);
    p0[0] = d[0] + (*(f32 **)(a1 + 0x44))[cur * 3];
    p0[1] = d[1] + (*(f32 **)(a1 + 0x44))[cur * 3 + 1];
    p0[2] = d[2] + (*(f32 **)(a1 + 0x44))[cur * 3 + 2];
    p1[0] = t[0] + (*(f32 **)(a1 + 0x44))[cur * 3];
    p1[1] = t[1] + (*(f32 **)(a1 + 0x44))[cur * 3 + 1];
    p1[2] = t[2] + (*(f32 **)(a1 + 0x44))[cur * 3 + 2];
    for (i = 0; i < *(s16 *)(a1 + 0x56) - 1; i++) {
        f32 r, k0, k1;
        d[0] = p0[0]; d[1] = p0[1]; d[2] = p0[2];
        t[0] = p1[0]; t[1] = p1[1]; t[2] = p1[2];
        prev = cur;
        cur = nxt;
        nxt = (nxt + 1) % *(s16 *)(a1 + 0x54);
        r = (f32)(i + 1) / (f32)(*(s16 *)(a1 + 0x56) - 1);
        if (i < *(s16 *)(a1 + 0x56) - 2) {
            pts = *(f32 **)(a1 + 0x44);
            q0[0] = pts[cur * 3] - pts[nxt * 3];
            q0[1] = pts[cur * 3 + 1] - pts[nxt * 3 + 1];
            q0[2] = pts[cur * 3 + 2] - pts[nxt * 3 + 2];
            q0[0] = q0[0] + lbl_80201490;
            fn_800E1D48_norm((Vec_E1D48 *)q0, (Vec_E1D48 *)q0);
            fn_800E1D48_cross((Vec_E1D48 *)q0, dir, (Vec_E1D48 *)q1);
            q1[0] = q1[0] + lbl_80201490;
            fn_800E1D48_norm((Vec_E1D48 *)q1, (Vec_E1D48 *)n);
        }
        k0 = *(f32 *)(a1 + 0x68) * (lbl_80201478 - *(f32 *)(a1 + 0x6C)) * r;
        k1 = -*(f32 *)(a1 + 0x68) * (lbl_80201478 - *(f32 *)(a1 + 0x6C)) * r;
        p0[0] = n[0] * k0; p0[1] = n[1] * k0; p0[2] = n[2] * k0;
        p1[0] = n[0] * k1; p1[1] = n[1] * k1; p1[2] = n[2] * k1;
        p0[0] += (*(f32 **)(a1 + 0x44))[cur * 3];
        p0[1] += (*(f32 **)(a1 + 0x44))[cur * 3 + 1];
        p0[2] += (*(f32 **)(a1 + 0x44))[cur * 3 + 2];
        p1[0] += (*(f32 **)(a1 + 0x44))[cur * 3];
        p1[1] += (*(f32 **)(a1 + 0x44))[cur * 3 + 1];
        p1[2] += (*(f32 **)(a1 + 0x44))[cur * 3 + 2];
        c0 = (s32)(*(f32 *)(a1 + 0x70) * ((f32)*(u8 *)(a1 + 0x4F) * ((f32)i / (f32)(*(s16 *)(a1 + 0x56) - 1))));
        c1 = (s32)(*(f32 *)(a1 + 0x70) * ((f32)*(u8 *)(a1 + 0x4F) * ((f32)(i + 1) / (f32)(*(s16 *)(a1 + 0x56) - 1))));
        c2 = (s32)(*(f32 *)(a1 + 0x70) * ((f32)*(u8 *)(a1 + 0x53) * ((f32)i / (f32)(*(s16 *)(a1 + 0x56) - 1))));
        c3 = (s32)(*(f32 *)(a1 + 0x70) * ((f32)*(u8 *)(a1 + 0x53) * ((f32)(i + 1) / (f32)(*(s16 *)(a1 + 0x56) - 1))));
        flags = *(s32 **)(a1 + 0x48);
        if (flags[prev] != 0) { c2 = 0; c0 = 0; }
        if (flags[cur] != 0) { c3 = 0; c1 = 0; }
        GXBegin(0x98, 0, 6);
        *(volatile f32 *)0xCC008000 = d[0];
        *(volatile f32 *)0xCC008000 = d[1];
        *(volatile f32 *)0xCC008000 = d[2];
        *(volatile u8 *)0xCC008000 = a1[0x50];
        *(volatile u8 *)0xCC008000 = a1[0x51];
        *(volatile u8 *)0xCC008000 = a1[0x52];
        *(volatile u8 *)0xCC008000 = c2;
        *(volatile f32 *)0xCC008000 = p0[0];
        *(volatile f32 *)0xCC008000 = p0[1];
        *(volatile f32 *)0xCC008000 = p0[2];
        *(volatile u8 *)0xCC008000 = a1[0x50];
        *(volatile u8 *)0xCC008000 = a1[0x51];
        *(volatile u8 *)0xCC008000 = a1[0x52];
        *(volatile u8 *)0xCC008000 = c3;
        pts = *(f32 **)(a1 + 0x44);
        *(volatile f32 *)0xCC008000 = pts[prev * 3];
        *(volatile f32 *)0xCC008000 = pts[prev * 3 + 1];
        *(volatile f32 *)0xCC008000 = pts[prev * 3 + 2];
        *(volatile u8 *)0xCC008000 = a1[0x4C];
        *(volatile u8 *)0xCC008000 = a1[0x4D];
        *(volatile u8 *)0xCC008000 = a1[0x4E];
        *(volatile u8 *)0xCC008000 = c0;
        *(volatile f32 *)0xCC008000 = pts[cur * 3];
        *(volatile f32 *)0xCC008000 = pts[cur * 3 + 1];
        *(volatile f32 *)0xCC008000 = pts[cur * 3 + 2];
        *(volatile u8 *)0xCC008000 = a1[0x4C];
        *(volatile u8 *)0xCC008000 = a1[0x4D];
        *(volatile u8 *)0xCC008000 = a1[0x4E];
        *(volatile u8 *)0xCC008000 = c1;
        *(volatile f32 *)0xCC008000 = t[0];
        *(volatile f32 *)0xCC008000 = t[1];
        *(volatile f32 *)0xCC008000 = t[2];
        *(volatile u8 *)0xCC008000 = a1[0x50];
        *(volatile u8 *)0xCC008000 = a1[0x51];
        *(volatile u8 *)0xCC008000 = a1[0x52];
        *(volatile u8 *)0xCC008000 = c2;
        *(volatile f32 *)0xCC008000 = p1[0];
        *(volatile f32 *)0xCC008000 = p1[1];
        *(volatile f32 *)0xCC008000 = p1[2];
        *(volatile u8 *)0xCC008000 = a1[0x50];
        *(volatile u8 *)0xCC008000 = a1[0x51];
        *(volatile u8 *)0xCC008000 = a1[0x52];
        *(volatile u8 *)0xCC008000 = c3;
    }
    if ((*(s32 **)(a1 + 0x48))[*(s16 *)(a1 + 0x58)] == 0) {
        fn_800DD07C(a0, a1, (f32)(u8)c1, (f32)(u8)c3);
    }
}

void fn_800DCA44(char *arg0, char *arg1) {
    extern void fn_800DD07C(char *, char *, f32, f32);
    extern f32 PSVECMag(void *);
    extern void GXBegin(s32, s32, s32);
    f32 v[12];
#define b (v)
#define a (v + 3)
#define c (v + 6)
#define d (v + 9)
    f32 t;
    f32 f;
    s32 i;
    s32 cur;
    s32 nxt;
    s32 col;
    f32 *p;
    f32 *q;
    s32 pad[10];
    volatile f32 *wf = (volatile f32 *)0xCC008000;
    volatile u8 *wb = (volatile u8 *)0xCC008000;

    if (*(u32 *)arg1 & 0x80000) {
        d[0] = 0.0f;
        d[1] = 1.0f;
        d[2] = 0.0f;
    } else {
        p = (f32 *)(*(char **)(arg0 + 0x24) + 0xC);
        q = (f32 *)(*(char **)(arg0 + 0x28) + 0xC);
        a[0] = p[0] - q[0];
        a[1] = p[1] - q[1];
        a[2] = p[2] - q[2];
        t = PSVECMag(a);
        if (0.0f != t) {
            t = 1.0f / t;
            d[0] = a[0] * t;
            d[1] = a[1] * t;
            d[2] = a[2] * t;
        }
    }
    if (*(s16 *)(arg1 + 0x56) == *(s16 *)(arg1 + 0x54)) {
        cur = (*(s16 *)(arg1 + 0x58) + 1) % *(s16 *)(arg1 + 0x54);
    } else {
        cur = 0;
    }
    GXBegin(0x98, 0, (*(s16 *)(arg1 + 0x56) * 2) & 0xFFFE);
    for (i = 0; i < *(s16 *)(arg1 + 0x56) - 1; i++) {
        nxt = (cur + 1) % *(s16 *)(arg1 + 0x54);
        p = (f32 *)(*(char **)(arg1 + 0x44) + cur * 0xC);
        q = (f32 *)(*(char **)(arg1 + 0x44) + nxt * 0xC);
        f = (f32)i / (f32)(*(s16 *)(arg1 + 0x56) - 1);
        a[0] = p[0] - q[0];
        a[1] = p[1] - q[1];
        a[2] = p[2] - q[2];
        a[0] = a[0] + 1e-5f;
        t = PSVECMag(a);
        if (0.0f != t) {
            t = 1.0f / t;
            b[0] = a[0] * t;
            b[1] = a[1] * t;
            b[2] = a[2] * t;
        }
        a[0] = b[1] * d[2] - b[2] * d[1];
        a[1] = b[2] * d[0] - b[0] * d[2];
        a[2] = b[0] * d[1] - b[1] * d[0];
        a[0] = a[0] + 1e-5f;
        t = PSVECMag(a);
        if (0.0f != t) {
            t = 1.0f / t;
            c[0] = a[0] * t;
            c[1] = a[1] * t;
            c[2] = a[2] * t;
        }
        t = *(f32 *)(arg1 + 0x68) * ((1.0f - *(f32 *)(arg1 + 0x6C)) * f + *(f32 *)(arg1 + 0x6C));
        a[0] = c[0] * t;
        a[1] = c[1] * t;
        a[2] = c[2] * t;
        t = -*(f32 *)(arg1 + 0x68) * ((1.0f - *(f32 *)(arg1 + 0x6C)) * f + *(f32 *)(arg1 + 0x6C));
        b[0] = c[0] * t;
        b[1] = c[1] * t;
        b[2] = c[2] * t;
        p = (f32 *)(*(char **)(arg1 + 0x44) + cur * 0xC);
        a[0] += p[0];
        a[1] += p[1];
        a[2] += p[2];
        p = (f32 *)(*(char **)(arg1 + 0x44) + cur * 0xC);
        b[0] += p[0];
        b[1] += p[1];
        b[2] += p[2];
        col = (s32)(*(f32 *)(arg1 + 0x70) * ((f32)*(u8 *)(arg1 + 0x4F) * ((f32)i / (f32)(*(s16 *)(arg1 + 0x56) - 1))));
        if (*(s32 *)(*(char **)(arg1 + 0x48) + nxt * 4) != 0) {
            col = 0;
        }
        cur = nxt;
        *wf = a[0];
        *wf = a[1];
        *wf = a[2];
        *wb = *(u8 *)(arg1 + 0x4C);
        *wb = *(u8 *)(arg1 + 0x4D);
        *wb = *(u8 *)(arg1 + 0x4E);
        *wb = col;
        *wf = b[0];
        *wf = b[1];
        *wf = b[2];
        *wb = *(u8 *)(arg1 + 0x4C);
        *wb = *(u8 *)(arg1 + 0x4D);
        *wb = *(u8 *)(arg1 + 0x4E);
        *wb = col;
    }
    t = *(f32 *)(arg1 + 0x68) * (1.0f - *(f32 *)(arg1 + 0x6C));
    a[0] = c[0] * t;
    a[1] = c[1] * t;
    a[2] = c[2] * t;
    t = -*(f32 *)(arg1 + 0x68) * (1.0f - *(f32 *)(arg1 + 0x6C));
    b[0] = c[0] * t;
    b[1] = c[1] * t;
    b[2] = c[2] * t;
    p = (f32 *)(*(char **)(arg1 + 0x44) + cur * 0xC);
    a[0] += p[0];
    a[1] += p[1];
    a[2] += p[2];
    p = (f32 *)(*(char **)(arg1 + 0x44) + cur * 0xC);
    b[0] += p[0];
    b[1] += p[1];
    b[2] += p[2];
    col = (s32)((f32)*(u8 *)(arg1 + 0x4F) * *(f32 *)(arg1 + 0x70));
    *wf = a[0];
    *wf = a[1];
    *wf = a[2];
    *wb = *(u8 *)(arg1 + 0x4C);
    *wb = *(u8 *)(arg1 + 0x4D);
    *wb = *(u8 *)(arg1 + 0x4E);
    *wb = col;
    *wf = b[0];
    *wf = b[1];
    *wf = b[2];
    *wb = *(u8 *)(arg1 + 0x4C);
    *wb = *(u8 *)(arg1 + 0x4D);
    *wb = *(u8 *)(arg1 + 0x4E);
    *wb = col;
    if (*(s32 *)(*(char **)(arg1 + 0x48) + *(s16 *)(arg1 + 0x58) * 4) == 0) {
        fn_800DD07C(arg0, arg1, (f32)(u8)col, (f32)(u8)col);
    }
#undef a
#undef b
#undef c
#undef d
}

extern f32 lbl_802014A0;
extern f32 lbl_802014A4;
extern f32 lbl_802014A8;
void fn_800DD07C(char *arg0, char *arg1, f32 farg0, f32 farg1) {
    f32 out[3];
    f32 v[3];
    f32 p[3];
    f32 up[3];
    f32 m[12];
    Col800DD07C colB;
    Col800DD07C colA;
    Col800DD07C both;
    f32 step;
    f32 ang;
    s32 n;
    s32 prev;
    s32 i;
    s32 idx;
    char *a;
    char *b;
    if (!(*(u32 *)arg1 & 0x20000)) {
        colA = *(Col800DD07C *)(arg1 + 0x4C);
        colB = *(Col800DD07C *)(arg1 + 0x50);
    } else {
        both = *(Col800DD07C *)(arg1 + 0x4C);
        colA = both;
        colB = both;
    }
    if (*(u32 *)arg1 & 0x80000) {
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
    } else {
        b = *(char **)(arg0 + 0x28) + 0xC;
        a = *(char **)(arg0 + 0x24) + 0xC;
        v[0] = *(f32 *)a - *(f32 *)b;
        v[1] = *(f32 *)(a + 4) - *(f32 *)(b + 4);
        v[2] = *(f32 *)(a + 8) - *(f32 *)(b + 8);
        fn_800DD07C_norm(v, up);
    }
    n = (*(s16 *)(arg1 + 0x5A) + 2) * 2;
    if (*(s16 *)(arg1 + 0x58) != 0) {
        prev = *(s16 *)(arg1 + 0x58) - 1;
    } else {
        prev = *(s16 *)(arg1 + 0x54) - 1;
    }
    a = *(char **)(arg1 + 0x44) + *(s16 *)(arg1 + 0x58) * 0xC;
    p[0] = *(f32 *)a;
    p[1] = *(f32 *)(a + 4);
    p[2] = *(f32 *)(a + 8);
    b = *(char **)(arg1 + 0x44) + prev * 0xC;
    v[0] = p[0] - *(f32 *)b;
    v[1] = p[1] - *(f32 *)(b + 4);
    v[2] = p[2] - *(f32 *)(b + 8);
    fn_800DD07C_norm(v, out);
    v[0] = out[1] * up[2] - out[2] * up[1];
    v[1] = out[2] * up[0] - out[0] * up[2];
    v[2] = out[0] * up[1] - out[1] * up[0];
    fn_800DD07C_norm(v, v);
    m[0] = out[0];
    m[4] = out[1];
    m[8] = out[2];
    m[1] = v[0];
    m[5] = v[1];
    m[9] = v[2];
    m[2] = up[0];
    m[6] = up[1];
    m[10] = up[2];
    ang = lbl_802014A4;
    step = lbl_802014A0 / (f32)n;
    GXBegin(0xA0, 0, n + 2);
    *(volatile f32 *)0xCC008000 = p[0];
    *(volatile f32 *)0xCC008000 = p[1];
    *(volatile f32 *)0xCC008000 = p[2];
    *(volatile u8 *)0xCC008000 = colA.r;
    *(volatile u8 *)0xCC008000 = colA.g;
    *(volatile u8 *)0xCC008000 = colA.b;
    *(volatile u8 *)0xCC008000 = (s32)farg0;
    for (i = 0; i <= n; i++) {
        idx = ((s32)(lbl_802014A8 * ang) + 2) >> 2;
        ang += step;
        v[0] = *(f32 *)(arg1 + 0x68) * *(f32 *)((char *)lbl_801FF46C + (((idx + 0x1000) * 4) & 0xFFFC));
        v[1] = *(f32 *)(arg1 + 0x68) * *(f32 *)((char *)lbl_801FF46C + ((idx * 4) & 0xFFFC));
        v[2] = 0.0f;
        PSMTXMultVecSR(m, v, out);
        v[0] = out[0] + p[0];
        v[1] = out[1] + p[1];
        v[2] = out[2] + p[2];
        *(volatile f32 *)0xCC008000 = v[0];
        *(volatile f32 *)0xCC008000 = v[1];
        *(volatile f32 *)0xCC008000 = v[2];
        *(volatile u8 *)0xCC008000 = colB.r;
        *(volatile u8 *)0xCC008000 = colB.g;
        *(volatile u8 *)0xCC008000 = colB.b;
        *(volatile u8 *)0xCC008000 = (s32)farg1;
    }
}

void fn_800DD494(char *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, s32);
    extern void fn_800085D0(void *);
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x44));
    fn_800085D0(arg0);
}

extern s32 fn_800DD67C(D67CObj *, u32);
void fn_800DDFD4(void *arg0, u32 arg1);
void fn_800DE810(char *arg0);
extern AllocNode **lbl_801FF86C;
void *fn_800DD4D4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 off;
    s32 temp;
    u8 *p;
    u8 *items;
    Fn800DD4D4Item *item;
    s32 i;
    f32 zero;
    Fn800DD4D4Obj *obj;
    s32 step;
    s32 pad[5];

    obj = (Fn800DD4D4Obj *)fn_80008064(0x10, (s32)fn_800DD67C, lbl_801FF86C);
    if (obj == NULL) {
        return NULL;
    }
    temp = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(temp, fn_800DDFD4, 0x14, 0xFF);
    GObj_InitUserData((void *)temp, 0x70, fn_800DE810, obj);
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
        step = obj->unk1A * 0xC;
        item->unk2C = p;
        p += step;
    }
    return obj;
}

s32 fn_800DD67C(D67CObj *arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA1F8[];
    extern void fn_800083D4(void);
    extern void fn_800DDAB4(void *);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    D67CElem *e;
    s32 i;
    s16 c;
    s16 m;
    #define G ((DB918Glob *)lbl_801A8D78)
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            if (G->f58 == 0x3E9) {
                arg0->state = 0xF1;
                fn_800083D4();
                return 1;
            }
            if (G->f54 == arg0->f8->f14 + 1 && (u32)G->f58 == arg0->f28) {
                arg0->state = 0xEF;
                fn_800083D4();
                return 1;
            }
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
    case 1:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        if (!(arg0->f0 & 4) && arg0->fC != arg0->f8->f108) {
            arg0->state = 0xEF;
        }
        if ((arg0->f0 & 8) && !(arg0->f8->f120 & 0xC0000000)) {
            arg0->state = 0xEF;
        }
        break;
    case 0xF0:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        break;
    }
    switch (arg0->state) {
    case 0:
        if (arg0->f1E == 0) {
            for (i = 0; i < arg0->f18; i++) {
                e = &arg0->f14[i];
                PSMTXMultVec(e->f4, e->f8, e->f14);
                PSMTXMultVec(e->f4, e->f8, e->f20);
            }
            arg0->f1E++;
        }
        for (i = 0; i < arg0->f18; i++) {
            e = &arg0->f14[i];
            e->f20[0] = e->f14[0];
            e->f20[1] = e->f14[1];
            e->f20[2] = e->f14[2];
            PSMTXMultVec(e->f4, e->f8, e->f14);
        }
        if (--arg0->f24 <= 0) {
            arg0->f1E = 0;
            arg0->state = 1;
        }
        break;
    case 1:
        for (i = 0; i < arg0->f18; i++) {
            fn_800DDAB4(&arg0->f14[i]);
        }
        arg0->f1E = (arg0->f1E + arg0->f20) % arg0->f1A;
        m = arg0->f1A;
        c = arg0->f1C;
        if (c < m) {
            arg0->f1C = (c + arg0->f20 < m) ? (c + arg0->f20) : m;
        }
        if (arg0->f26 > -1) {
            arg0->f26--;
        }
        if (arg0->f26 == 0) {
            arg0->state = 0xEF;
        }
        break;
    case 0xEF:
        arg0->state = 0xF0;
        arg0->f26 = arg0->f34;
        arg0->f28 = 0;
        /* fallthrough */
    case 0xF0:
        for (i = 0; i < arg0->f18; i++) {
            fn_800DDAB4(&arg0->f14[i]);
        }
        arg0->f1E = (arg0->f1E + arg0->f20) % arg0->f1A;
        m = arg0->f1A;
        c = arg0->f1C;
        if (c < m) {
            arg0->f1C = (c + arg0->f20 < m) ? (c + arg0->f20) : m;
        }
        arg0->f30 = (f32)arg0->f26 / (f32)arg0->f34;
        if (--arg0->f26 < 0) {
            arg0->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(arg0->f10);
        break;
    }
    return 0;
}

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
    PSMTXMultVec(*(void **)(arg0 + 4), (f32 *)(arg0 + 8), sp30);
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

void fn_800DDCBC(s32 *arg0) {
    M2C_UNK PSMTXIdentity(M2C_UNK *);
    M2C_UNK GXSetTexCoordGen2(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetNumTexGens(M2C_UNK);
    M2C_UNK GXSetCullMode(M2C_UNK);
    M2C_UNK GXSetChanAmbColor(M2C_UNK, s32 *);
    M2C_UNK GXSetNumChans(M2C_UNK);
    M2C_UNK GXSetChanCtrl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevColorIn(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevAlphaIn(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevColorOp(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevAlphaOp(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetAlphaCompare(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetTevOrder(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetNumTevStages(M2C_UNK);
    M2C_UNK GXSetColorUpdate(M2C_UNK);
    M2C_UNK GXSetAlphaUpdate(M2C_UNK);
    M2C_UNK GXSetZCompLoc(M2C_UNK);
    M2C_UNK GXLoadPosMtxImm(M2C_UNK *, M2C_UNK);
    M2C_UNK GXSetCurrentMtx(M2C_UNK);
    M2C_UNK GXLoadTexMtxImm(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK HSD_CObjGetViewingMtx(M2C_UNK, M2C_UNK *);
    M2C_UNK HSD_CObjGetCurrent();
    extern s32 lbl_801FEEA4;
    s32 sp10[12];
    s32 spC;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 temp_r4;

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, (spC = lbl_801FEEA4, &spC));
    temp_r3 = *arg0;
    temp_r4 = temp_r3 & 1;
    if ((temp_r4 != 0) && (temp_r3 & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (temp_r4 != 0) {
        GXSetZMode(1, 1, 0);
    } else if (temp_r3 & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    if (*arg0 & 0x10000) {
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xC, 0xA, 8);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        PSMTXIdentity(sp10);
        GXLoadTexMtxImm(sp10, 0x1E, 1);
        GXSetBlendMode(1, 4, 5, 0);
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
        GXSetTevAlphaIn(0, 7, 7, 7, 5);
        temp_r3_2 = *arg0;
        if (temp_r3_2 & 0x40000) {
            GXSetBlendMode(2, 1, 1, 6);
        } else if (temp_r3_2 & 0x40) {
            GXSetBlendMode(1, 4, 5, 0);
        } else if (temp_r3_2 & 0x20) {
            GXSetBlendMode(3, 4, 3, 0);
        } else {
            GXSetBlendMode(1, 4, 1, 0);
        }
    }
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp10);
    GXLoadPosMtxImm(sp10, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

void fn_800DDFD4(void *arg0, u32 arg1) {
    s32 fn_800A51E4(M2C_UNK);
    M2C_UNK fn_800DDCBC(void *);
    M2C_UNK fn_800DE148(void *);
    M2C_UNK fn_800DE42C(void *);
    M2C_UNK GXSetVtxDesc(M2C_UNK, M2C_UNK);
    M2C_UNK GXClearVtxDesc();
    M2C_UNK GXSetVtxAttrFmt(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetCullMode(M2C_UNK);
    M2C_UNK GXInitTexObj(void *, s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXLoadTexObj(void *, M2C_UNK);
    u8 sp10[0x20];
    void *temp_r31;

    temp_r31 = M2C_FIELD(arg0, void **, 0x2C);
    if ((arg1 == 2U) && ((u32) M2C_FIELD(temp_r31, u32 *, 4) != 0U) && ((s16) M2C_FIELD(temp_r31, s16 *, 0x1C) >= 1)) {
        fn_800DDCBC(temp_r31);
        if (M2C_FIELD(temp_r31, s32 *, 0) & 0x10000) {
            GXInitTexObj(&sp10, fn_800A51E4(0xA), 0x280, 0x1E0, 4, 0, 0, 0);
            GXLoadTexObj(&sp10, 0);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
            fn_800DE42C(temp_r31);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            fn_800DE148(temp_r31);
        }
        GXSetCullMode(2);
        HSD_StateInvalidate(-1);
    }
}

void fn_800DE148(O_DE148 *o) {
    S_DE148 *base = o->e + o->sel;
    s32 start;
    s32 i;
    f32 one = 1.0f;
    if (o->n == o->mod) {
        start = (o->cur + 1) % o->mod;
    } else {
        start = 1;
    }
    for (i = 0; i < o->cnt - 1; i++) {
        S_DE148 *a = o->e + i;
        S_DE148 *b = o->e + (i + 1);
        s32 k = start;
        s32 j;
        GXBegin(0x98, 0, (u16)(o->n * 2));
        for (j = 0; j < o->n; j++) {
            f32 f = (f32)(1.0 - (f32)j / (f32)(o->n - 1)) * (one - o->t);
            V3_DE148 *pa = a->v + k;
            V3_DE148 *pb = base->v + k;
            V3_DE148 p, q;
            p.x = pa->x + f * (pb->x - pa->x);
            p.y = pa->y + f * (pb->y - pa->y);
            p.z = pa->z + f * (pb->z - pa->z);
            pa = b->v + k;
            pb = base->v + k;
            q.x = pa->x + f * (pb->x - pa->x);
            q.y = pa->y + f * (pb->y - pa->y);
            q.z = pa->z + f * (pb->z - pa->z);
            PV_80091CEC(p.x, p.y, p.z, a->r, a->g, a->b, (s32)(o->alpha * ((f32)a->a * ((f32)j / (f32)(o->n - 1)))));
            PV_80091CEC(q.x, q.y, q.z, b->r, b->g, b->b, (s32)(o->alpha * ((f32)b->a * ((f32)j / (f32)(o->n - 1)))));
            k = (k + 1) % o->mod;
        }
    }
}

void fn_800DE42C(u8 *arg0) {
    extern f32 lbl_80201478;
    extern f32 lbl_802014B8, lbl_802014BC;
    extern void *HSD_CObjGetCurrent(s32);
    extern void HSD_CObjGetViewingMtx(void *, void *);
    extern void GXGetProjectionv(void *);
    extern void GXGetViewportv(void *);
    extern void GXBegin(u32, u32, u16);
    extern void GXProject(void *, void *, void *, f32 *, f32 *, s32 *, f32, f32, f32);
    f32 m0[16];
    f32 m1[16];
    f32 m2[16];
    f32 p0[3];
    f32 p1[3];
    f32 u, v;
    s32 w;
    s32 pad[4];
    u8 *base = *(u8 **)(arg0 + 0x14) + *(s16 *)(arg0 + 0x22) * 0x34;
    s32 i, j, k, idx;
    s32 c0, c1;
    f32 t;
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(*(s32 *)(arg0 + 0x14)), m0);
    GXGetProjectionv(m1);
    GXGetViewportv(m2);
    if (*(s16 *)(arg0 + 0x1C) == *(s16 *)(arg0 + 0x1A)) {
        k = (*(s16 *)(arg0 + 0x1E) + 1) % *(s16 *)(arg0 + 0x1A);
    } else {
        k = 1;
    }
    for (i = 0; i < *(s16 *)(arg0 + 0x18) - 1; i++) {
        u8 *n0 = *(u8 **)(arg0 + 0x14) + i * 0x34;
        u8 *n1 = *(u8 **)(arg0 + 0x14) + (i + 1) * 0x34;
        idx = k;
        GXBegin(0x98, 0, (u16)(*(s16 *)(arg0 + 0x1C) * 2));
        for (j = 0; j < *(s16 *)(arg0 + 0x1C); j++) {
            f32 *a = (f32 *)(*(u8 **)(n0 + 0x2C) + idx * 12);
            f32 *b = (f32 *)(*(u8 **)(base + 0x2C) + idx * 12);
            f32 *c = (f32 *)(*(u8 **)(n1 + 0x2C) + idx * 12);
            f32 *d = (f32 *)(*(u8 **)(base + 0x2C) + idx * 12);
            t = (f32)(1.0 - (f64)((f32)j / (f32)(*(s16 *)(arg0 + 0x1C) - 1))) * (lbl_80201478 - *(f32 *)(arg0 + 0x2C));
            p0[0] = t * (b[0] - a[0]) + a[0];
            p0[1] = t * (b[1] - a[1]) + a[1];
            p0[2] = t * (b[2] - a[2]) + a[2];
            p1[0] = t * (d[0] - c[0]) + c[0];
            p1[1] = t * (d[1] - c[1]) + c[1];
            p1[2] = t * (d[2] - c[2]) + c[2];
            if (*(u32 *)arg0 & 0x20000) {
                f32 r = (f32)j / (f32)(*(s16 *)(arg0 + 0x1C) - 1);
                c0 = (s32)(*(f32 *)(arg0 + 0x30) * ((f32)n0[0x33] * r));
                c1 = (s32)(*(f32 *)(arg0 + 0x30) * ((f32)n1[0x33] * r));
            } else {
                c0 = (s32)((f32)n0[0x33] * *(f32 *)(arg0 + 0x30));
                c1 = (s32)((f32)n1[0x33] * *(f32 *)(arg0 + 0x30));
            }
            *(volatile f32 *)0xCC008000 = p0[0];
            *(volatile f32 *)0xCC008000 = p0[1];
            *(volatile f32 *)0xCC008000 = p0[2];
            *(volatile u8 *)0xCC008000 = n0[0x30];
            *(volatile u8 *)0xCC008000 = n0[0x31];
            *(volatile u8 *)0xCC008000 = n0[0x32];
            *(volatile u8 *)0xCC008000 = c0;
            GXProject(m0, m1, m2, &u, &v, &w, p0[0], p0[1], p0[2]);
            *(volatile f32 *)0xCC008000 = u / lbl_802014BC;
            *(volatile f32 *)0xCC008000 = v / lbl_802014B8;
            *(volatile f32 *)0xCC008000 = p1[0];
            *(volatile f32 *)0xCC008000 = p1[1];
            *(volatile f32 *)0xCC008000 = p1[2];
            *(volatile u8 *)0xCC008000 = n1[0x30];
            *(volatile u8 *)0xCC008000 = n1[0x31];
            *(volatile u8 *)0xCC008000 = n1[0x32];
            *(volatile u8 *)0xCC008000 = c1;
            GXProject(m0, m1, m2, &u, &v, &w, p1[0], p1[1], p1[2]);
            *(volatile f32 *)0xCC008000 = u / lbl_802014BC;
            *(volatile f32 *)0xCC008000 = v / lbl_802014B8;
            idx = (idx + 1) % *(s16 *)(arg0 + 0x1A);
        }
    }
}

void fn_800DE810(char *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, s32);
    extern void fn_800085D0(void *);
    fn_800077F8(lbl_801A8760, *(s32 *)(arg0 + 0x14));
    fn_800085D0(arg0);
}

s32 *fn_800DE850(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern void fn_800DEB04();
    extern void fn_800DF9A4();
    extern void fn_800DFE70();
    extern s32 lbl_801FF868;
    s32 pad[5];
    s32 i;
    s32 v;
    s32 h;
    Obj800DE850 *p;
    s32 *e;
    p = (Obj800DE850 *)fn_80008064(0x10, (s32)fn_800DEB04, (AllocNode **)lbl_801FF868);
    if (p == 0) {
        return 0;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, fn_800DF9A4, 0x14, 0xFF);
    v = (s32)fn_80007870(lbl_801A8760, arg3 * 0x18 * arg4 * arg5);
    GObj_InitUserData((void *)h, 0x70, fn_800DFE70, p);
    memset(p, 0, 0x11C);
    p->f0 = 9;
    p->f4 = 0;
    p->f14 = h;
    p->f8 = arg0;
    p->fC = (u32)arg1;
    if (arg1 != 0) {
        p->f10 = arg1[0x108 / 4];
    }
    p->s100 = arg3;
    p->s102 = arg4 * arg5;
    p->s104 = arg5;
    p->f114 = p->s102;
    p->f118 = lbl_80201478;
    p->f10C = (u8 *)&p->f110;
    p->f18 = arg2;
    if (p->fC == 0) {
        p->f0 |= 4;
        p->f0 &= ~8;
    }
    e = (s32 *)p;
    for (i = arg3; i > 0; i--) {
        e[0x60 / 4] = v;
        v += p->s102 * 0xC;
        e[0x64 / 4] = v;
        v += p->s102 * 0xC;
        e += 0x4c / 4;
    }
    return (s32 *)p;
}

s32 fn_800DEB04(u8 *p, u32 flags) {
    extern void PSMTXMultVec(void *, void *, void *);
    extern f32 PSVECMag(void *);
    extern void fn_800DF0C0(void *);
    extern void HSD_GObjFree(s32);
    typedef struct O {
        u32 flags;
        s32 state;
        u8 p8[4];
        u8 *owner;
        u32 u10;
        s32 id;
        u8 *cam;
        u8 p1c[0x2E - 0x1C];
        s16 s2e;
        u8 p30[0x100 - 0x30];
        s16 cnt;
        u8 p102[4];
        s16 s106;
        s16 s108;
        s32 *p10c;
        u8 p110[4];
        s32 s114;
        f32 f118;
    } O;
    O *o = (O *)p;
    V3F v[4];
    s32 i;
    u8 *e;
    f32 len;

    if (flags != 0) {
        if (flags & 1) {
            o->state = 0xF1;
            return 1;
        }
        if ((flags & 0x800) && FLD(lbl_801A8D78, 0x58, s32) == 0x3E9) {
            o->state = 0xF1;
            return 1;
        }
        return 0;
    }
    switch (o->state) {
    case 0:
    case 1:
        if (lbl_801AA1F8[0] != 0) return 0;
        if (!(o->flags & 4) && o->u10 != FLD(o->owner, 0x108, u32)) {
            o->state = 0xF0;
            o->s108 = o->s114;
        }
        break;
    case 0xF0:
        if (lbl_801AA1F8[0] != 0) return 0;
        break;
    }
    switch (o->state) {
    case 0:
        if (o->s2e == 0) {
            for (i = 0; i < o->cnt; i++) {
                f32 *d;
                e = p + i * 0x4C;
                PSMTXMultVec(o->cam, e + 0x1C, e + 0x30);
                PSMTXMultVec(o->cam, e + 0x1C, e + 0x3C);
                d = FLD(e, 0x60, f32 *);
                d[0] = FLD(e, 0x30, f32);
                d[1] = FLD(e, 0x34, f32);
                d[2] = FLD(e, 0x38, f32);
                d = FLD(e, 0x64, f32 *);
                d[0] = FLD(e, 0x3C, f32);
                d[1] = FLD(e, 0x40, f32);
                d[2] = FLD(e, 0x44, f32);
            }
            o->s2e = o->s2e + 1;
        }
        v[0].x = FLD(o->cam, 0xC, f32);
        v[0].y = FLD(o->cam, 0x1C, f32);
        v[0].z = FLD(o->cam, 0x2C, f32);
        for (i = 0; i < o->cnt; i++) {
            e = p + i * 0x4C;
            PSMTXMultVec(o->cam, e + 0x1C, &v[1]);
            v[3].x = v[1].x - v[0].x;
            v[3].y = v[1].y - v[0].y;
            v[3].z = v[1].z - v[0].z;
            v[3].x += 1.0f;
            len = PSVECMag(&v[3]);
            if (len != 0.0f) {
                len = 1.0f / len;
                v[2].x = v[3].x * len;
                v[2].y = v[3].y * len;
                v[2].z = v[3].z * len;
            }
            v[3].x = v[2].x * FLD(e, 0x28, f32);
            v[3].y = v[2].y * FLD(e, 0x28, f32);
            v[3].z = v[2].z * FLD(e, 0x28, f32);
            FLD(e, 0x48, f32) = FLD(e, 0x30, f32);
            FLD(e, 0x4C, f32) = FLD(e, 0x34, f32);
            FLD(e, 0x50, f32) = FLD(e, 0x38, f32);
            FLD(e, 0x54, f32) = FLD(e, 0x3C, f32);
            FLD(e, 0x58, f32) = FLD(e, 0x40, f32);
            FLD(e, 0x5C, f32) = FLD(e, 0x44, f32);
            FLD(e, 0x30, f32) = v[1].x;
            FLD(e, 0x34, f32) = v[1].y;
            FLD(e, 0x38, f32) = v[1].z;
            FLD(e, 0x3C, f32) = v[3].x + v[1].x;
            FLD(e, 0x40, f32) = v[3].y + v[1].y;
            FLD(e, 0x44, f32) = v[3].z + v[1].z;
        }
        o->s106 = o->s106 - 1;
        if (o->s106 <= 0) {
            o->s2e = 0;
            o->state = 1;
        }
        break;
    case 1:
        fn_800DF0C0(p);
        v[0].x = FLD(o->cam, 0xC, f32);
        v[0].y = FLD(o->cam, 0x1C, f32);
        v[0].z = FLD(o->cam, 0x2C, f32);
        for (i = 0; i < o->cnt; i++) {
            e = p + i * 0x4C;
            PSMTXMultVec(o->cam, e + 0x1C, &v[1]);
            v[3].x = v[1].x - v[0].x;
            v[3].y = v[1].y - v[0].y;
            v[3].z = v[1].z - v[0].z;
            v[3].x += 1.0f;
            len = PSVECMag(&v[3]);
            if (len != 0.0f) {
                len = 1.0f / len;
                v[2].x = v[3].x * len;
                v[2].y = v[3].y * len;
                v[2].z = v[3].z * len;
            }
            v[3].x = v[2].x * FLD(e, 0x28, f32);
            v[3].y = v[2].y * FLD(e, 0x28, f32);
            v[3].z = v[2].z * FLD(e, 0x28, f32);
            FLD(e, 0x48, f32) = FLD(e, 0x30, f32);
            FLD(e, 0x4C, f32) = FLD(e, 0x34, f32);
            FLD(e, 0x50, f32) = FLD(e, 0x38, f32);
            FLD(e, 0x54, f32) = FLD(e, 0x3C, f32);
            FLD(e, 0x58, f32) = FLD(e, 0x40, f32);
            FLD(e, 0x5C, f32) = FLD(e, 0x44, f32);
            FLD(e, 0x30, f32) = v[1].x;
            FLD(e, 0x34, f32) = v[1].y;
            FLD(e, 0x38, f32) = v[1].z;
            FLD(e, 0x3C, f32) = v[3].x + v[1].x;
            FLD(e, 0x40, f32) = v[3].y + v[1].y;
            FLD(e, 0x44, f32) = v[3].z + v[1].z;
        }
        if (o->s108 > -1) {
            o->s108 = o->s108 - 1;
        }
        if (o->s108 == 0 || *o->p10c != 0) {
            o->state = 0xF0;
            o->s108 = o->s114;
        }
        break;
    case 0xF0:
        o->f118 = (f32)o->s108 / (f32)o->s114;
        o->s108 = o->s108 - 1;
        if (o->s108 < 0) {
            o->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(o->id);
        break;
    }
    return 0;
}

void fn_800DF0C0(u8 *arg0) {
    extern void PSMTXMultVec(void *, void *, void *);
    extern f32 PSVECMag(void *);
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    extern f32 lbl_80201480;
    extern f32 lbl_80201490;
    extern f32 lbl_802014C0;
    typedef struct TrailEnt {
        u8 pad0[0x1C];
        f32 pos[3];
        f32 scale;
        s16 count;
        s16 head;
        f32 a[3];
        f32 b[3];
        f32 c[3];
        f32 d[3];
        f32 *buf0;
        f32 *buf1;
    } TrailEnt;
    f32 cur[3];
    f32 end[3];
    f32 t1[3];
    f32 t2[3];
    f32 t3[3];
    f32 base[3];
    f32 invSteps;
    f32 t;
    f32 len;
    f32 one = lbl_80201478;
    f32 inv;
    f32 omt, omt2, k1, k0;
    s32 i, j;
    s16 idx, last;
    TrailEnt *e = (TrailEnt *)arg0;
    f32 *src = *(f32 **)(arg0 + 0x18);

    i = 0;
    base[0] = src[3];
    base[1] = src[7];
    base[2] = src[11];
    invSteps = one / (f32)*(s16 *)(arg0 + 0x104);
    for (; i < *(s16 *)(arg0 + 0x100); i++, e++) {
        PSMTXMultVec(*(void **)(arg0 + 0x18), e->pos, cur);
        t1[0] = cur[0] - base[0];
        t1[1] = cur[1] - base[1];
        t1[2] = cur[2] - base[2];
        t1[0] += lbl_80201490;
        len = PSVECMag(t1);
        if (lbl_8020147C != len) {
            inv = one / len;
            t2[0] = t1[0] * inv;
            t2[1] = t1[1] * inv;
            t2[2] = t1[2] * inv;
        }
        t1[0] = t2[0] * e->scale;
        t1[1] = t2[1] * e->scale;
        t1[2] = t2[2] * e->scale;
        end[0] = t1[0] + cur[0];
        end[1] = t1[1] + cur[1];
        end[2] = t1[2] + cur[2];
        t = invSteps;
        idx = e->head;
        for (j = 0; j < *(s16 *)(arg0 + 0x104); j++) {
            omt = one - t;
            k1 = omt * t + lbl_80201480;
            omt2 = t * t * lbl_80201480;
            k0 = omt * omt * lbl_80201480;
            t1[0] = e->c[0] * k0;
            t1[1] = e->c[1] * k0;
            t1[2] = e->c[2] * k0;
            t2[0] = e->a[0] * k1;
            t2[1] = e->a[1] * k1;
            t2[2] = e->a[2] * k1;
            t3[0] = cur[0] * omt2;
            t3[1] = cur[1] * omt2;
            t3[2] = cur[2] * omt2;
            t1[0] += t2[0];
            t1[1] += t2[1];
            t1[2] += t2[2];
            ((f32 *)((u8 *)e->buf0 + idx * 12))[0] = t1[0] + t3[0];
            ((f32 *)((u8 *)e->buf0 + idx * 12))[1] = t1[1] + t3[1];
            ((f32 *)((u8 *)e->buf0 + idx * 12))[2] = t1[2] + t3[2];
            t1[0] = e->d[0] * k0;
            t1[1] = e->d[1] * k0;
            t1[2] = e->d[2] * k0;
            t2[0] = e->b[0] * k1;
            t2[1] = e->b[1] * k1;
            t2[2] = e->b[2] * k1;
            t3[0] = end[0] * omt2;
            t3[1] = end[1] * omt2;
            t3[2] = end[2] * omt2;
            t1[0] += t2[0];
            t1[1] += t2[1];
            t1[2] += t2[2];
            t += invSteps;
            last = idx;
            ((f32 *)((u8 *)e->buf1 + idx * 12))[0] = t1[0] + t3[0];
            ((f32 *)((u8 *)e->buf1 + idx * 12))[1] = t1[1] + t3[1];
            ((f32 *)((u8 *)e->buf1 + idx * 12))[2] = t1[2] + t3[2];
            idx = (idx + 1) % *(s16 *)(arg0 + 0x102);
            if (e->count < *(s16 *)(arg0 + 0x102)) {
                e->count = e->count + 1;
            }
        }
        {
            f32 *p0 = (f32 *)((u8 *)e->buf0 + last * 12);
            f32 *p1 = (f32 *)((u8 *)e->buf1 + last * 12);
            f32 l2;
            t1[0] = cur[0] - p0[0];
            t1[1] = cur[1] - p0[1];
            t1[2] = cur[2] - p0[2];
            t2[0] = end[0] - p1[0];
            t2[1] = end[1] - p1[1];
            t2[2] = end[2] - p1[2];
            l2 = PSVECMag(t1);
            t2[0] += lbl_80201490;
            len = PSVECMag(t2);
            if (lbl_8020147C != len) {
                inv = one / len;
                t1[0] = t2[0] * inv;
                t1[1] = t2[1] * inv;
                t1[2] = t2[2] * inv;
            }
            t2[0] = t1[0] * l2;
            t2[1] = t1[1] * l2;
            t2[2] = t1[2] * l2;
            p1 = (f32 *)((u8 *)e->buf1 + last * 12);
            end[0] = t2[0] + p1[0];
            end[1] = t2[1] + p1[1];
            end[2] = t2[2] + p1[2];
            t1[0] = end[0] - cur[0];
            t1[1] = end[1] - cur[1];
            t1[2] = end[2] - cur[2];
            t1[0] += lbl_80201490;
            len = PSVECMag(t1);
            if (lbl_8020147C != len) {
                inv = one / len;
                t2[0] = t1[0] * inv;
                t2[1] = t1[1] * inv;
                t2[2] = t1[2] * inv;
            }
        }
        t = lbl_802014C0 * e->scale;
        t1[0] = t2[0] * t;
        t1[1] = t2[1] * t;
        t1[2] = t2[2] * t;
        end[0] = t1[0] + cur[0];
        end[1] = t1[1] + cur[1];
        end[2] = t1[2] + cur[2];
        ((f32 *)((u8 *)e->buf0 + idx * 12))[0] = cur[0];
        ((f32 *)((u8 *)e->buf0 + idx * 12))[1] = cur[1];
        ((f32 *)((u8 *)e->buf0 + idx * 12))[2] = cur[2];
        ((f32 *)((u8 *)e->buf1 + idx * 12))[0] = end[0];
        ((f32 *)((u8 *)e->buf1 + idx * 12))[1] = end[1];
        ((f32 *)((u8 *)e->buf1 + idx * 12))[2] = end[2];
        e->head = idx;
    }
}

void fn_800DF6D4(s32 arg0, F9A4_Ctx *ctx) {
    extern s32 lbl_801FEEA8;
    extern s32 lbl_801FEEAC;
    extern void fn_80013BC4();
    extern void PSMTXIdentity(s32 *);
    extern s32 HSD_CObjGetCurrent();
    s32 *arg1 = (s32 *)ctx;
    s32 sp18[12];
    s32 sp14;
    s32 sp10;
    u32 temp_r3;
    u32 temp_r4;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    sp14 = lbl_801FEEA8;
    GXSetChanAmbColor(4, &sp14);
    sp10 = lbl_801FEEAC;
    GXSetChanMatColor(0, &sp10);
    temp_r3 = *arg1;
    temp_r4 = temp_r3 & 1;
    if ((temp_r4 != 0) && (temp_r3 & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (temp_r4 != 0) {
        GXSetZMode(1, 1, 0);
    } else if (temp_r3 & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, arg0, 4);
    if (*arg1 & 0x20) {
        GXSetTevColorOp(0, 1, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 1, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetBlendMode(1, 2, 4, 0);
    } else {
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetBlendMode(1, 4, 1, 0);
    }
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity(sp18);
    GXLoadTexMtxImm(sp18, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp18);
    GXLoadPosMtxImm(sp18, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

extern void fn_800C9F8C(s32, s32, s32, s32);
extern void fn_800DF6D4(s32, F9A4_Ctx *);
extern void fn_800DFACC(F9A4_Ctx *);
void fn_800DF9A4(F9A4_Arg *arg0, u32 arg1) {
    F9A4_Ctx *ctx;
    F9A4_Ctx *p;
    ctx = p = arg0->unk2C;
    if (arg1 == 2 && p->unk4 != 0) {
        s32 i;
        s32 n = p->unk100;
        for (i = 0; i < n; i++, p = (F9A4_Ctx *)((char *)p + 0x4c)) {
            if (*(s16 *)((char *)p + 0x2c) < 2) return;
        }
        fn_800C9F8C(ctx->unk8->unk4, 0, 0, 0);
        fn_800C9F8C(ctx->unk8->unk4, 1, 0, 1);
        fn_800DF6D4(1, ctx);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_800DFACC(ctx);
        GXSetCullMode(2);
        HSD_StateInvalidate(-1);
    }
}

void fn_800DFACC(F9A4_Ctx *ctx) {
    u8 c0, c1;
    s32 i, j, idx;

    for (i = 0; i < ctx->unk100; i++) {
        idx = ctx->seg[i].count == ctx->unk102 ? (ctx->seg[i].head + 1) % ctx->unk102 : 1;
        for (j = 0; j < ctx->seg[i].count - 2; j++) {
            c0 = ctx->unk118 * (200.0f * ((f32)j / (f32)(ctx->seg[i].count - 2)));
            c1 = ctx->unk118 * (200.0f * ((f32)(j + 1) / (f32)(ctx->seg[i].count - 2)));
            GXBegin(0x98, 0, 4);
            GXPosition3f32(ctx->seg[i].buf0[idx].x, ctx->seg[i].buf0[idx].y, ctx->seg[i].buf0[idx].z);
            GXColor4u8(0, 0, 0, c0);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(ctx->seg[i].buf1[idx].x, ctx->seg[i].buf1[idx].y, ctx->seg[i].buf1[idx].z);
            GXColor4u8(0, 0, 0, c0);
            GXTexCoord2f32(1.0f, 0.0f);
            idx = (idx + 1) % ctx->unk102;
            GXPosition3f32(ctx->seg[i].buf0[idx].x, ctx->seg[i].buf0[idx].y, ctx->seg[i].buf0[idx].z);
            GXColor4u8(0, 0, 0, c1);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(ctx->seg[i].buf1[idx].x, ctx->seg[i].buf1[idx].y, ctx->seg[i].buf1[idx].z);
            GXColor4u8(0, 0, 0, c1);
            GXTexCoord2f32(0.0f, 0.0f);
        }
    }
    GXSetTevOrder(0, 0, 0, 4);
    for (i = 0; i < ctx->unk100; i++) {
        s32 next;
        GXBegin(0x98, 0, 4);
        GXPosition3f32(ctx->seg[i].buf0[idx].x, ctx->seg[i].buf0[idx].y, ctx->seg[i].buf0[idx].z);
        GXColor4u8(0, 0, 0, c0);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(ctx->seg[i].buf1[idx].x, ctx->seg[i].buf1[idx].y, ctx->seg[i].buf1[idx].z);
        GXColor4u8(0, 0, 0, 0);
        GXTexCoord2f32(1.0f, 0.0f);
        next = (idx + 1) % ctx->unk102;
        GXPosition3f32(ctx->seg[i].buf0[next].x, ctx->seg[i].buf0[next].y, ctx->seg[i].buf0[next].z);
        GXColor4u8(0, 0, 0, c1);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(ctx->seg[i].buf1[next].x, ctx->seg[i].buf1[next].y, ctx->seg[i].buf1[next].z);
        GXColor4u8(0, 0, 0, 0);
        GXTexCoord2f32(0.0f, 0.0f);
    }
}

extern void *memset(void *, int, unsigned long);
s32 fn_800E2434(E2434Obj *o, u32 arg1);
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
    extern s32 GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void GObj_InitUserData(void *, s32, void *, void *);
    extern void *memset(void *, int, unsigned long);
    E1 *n;
    s32 h;
    E0 *p;
    E1 *next;
    s32 i;
    s32 pad[6];
    p = (E0 *)fn_80008064(0x10, (s32)fn_800E007C, (AllocNode **)lbl_801FF864);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fn_800E0790, 0x14, 0xFF);
    GObj_InitUserData((void *)h, 0x70, (void *)fn_800E0ED0, p);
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
        {
            E1 *prev = n;
            n = (E1 *)((char *)next + p->unk2C * 0xC);
            prev->unk38 = next;
        }
    }
    return p;
}

s32 fn_800E007C(E007CObj *arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA1F8[];
    extern void fn_800083D4(void);
    extern void fn_800E0348(void *, s32);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    E007CNode *n;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            struct { char pad[0x54]; s32 f54; s32 f58; } *g = (void *)lbl_801A8D78;
            if (g->f58 == 0x3E9) {
                arg0->state = 0xF1;
                return 1;
            }
            if (g->f54 == arg0->f1C && (u32)g->f58 == arg0->f34) {
                arg0->state = 0xF1;
                fn_800083D4();
                return 1;
            }
        }
        return 0;
    }
    switch (arg0->state) {
    case 0xF0:
    case 0:
    case 1:
    case 2:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        if (!(arg0->f0 & 4) && arg0->f20 != arg0->f18->f108) {
            arg0->state = 0xEF;
        }
        break;
    default:
        break;
    }
    switch (arg0->state) {
    case 0:
        for (n = arg0->list; (u32)n->f0 != 1; n = n->next) {
            E007CItem *it = (E007CItem *)n->f0;
            PSMTXMultVec(it->f10, it->f14, (char *)it + 0x20);
            PSMTXMultVec(it->f10, it->f14, (char *)it + 0x2C);
        }
        arg0->state = 1;
    case 1:
        for (n = arg0->list; (u32)n->f0 != 1; n = n->next) {
            E007CItem *it = (E007CItem *)n->f0;
            it->f2C = it->f20;
            it->f30 = it->f24;
            it->f34 = it->f28;
            PSMTXMultVec(it->f10, it->f14, (char *)it + 0x20);
        }
        if (--arg0->f30 <= 0) {
            arg0->state = 2;
        }
        break;
    case 2:
        for (n = arg0->list; (u32)n->f0 != 1; n = n->next) {
            fn_800E0348(arg0, n->f0);
        }
        if (arg0->f32 > -1) {
            if (--arg0->f32 < 0) {
                arg0->state = 0xEF;
            }
        }
        break;
    case 0xEF:
        arg0->state = 0xF0;
        arg0->f32 = arg0->f38;
        break;
    case 0xF0:
        arg0->f3C = (f32)arg0->f32 / (f32)arg0->f38;
        if (--arg0->f32 < 0) {
            arg0->state = 0xF1;
    case 0xF1:
            HSD_GObjFree(arg0->f24);
        }
        break;
    }
    return 0;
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
    PSMTXMultVec(b->obj, b->pos, p);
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
    extern void PSMTXIdentity(s32 *);
    extern s32 HSD_CObjGetCurrent();
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    u32 temp_r3;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEEB0;
    GXSetChanAmbColor(4, &sp10);
    spC = lbl_801FEEB4;
    GXSetChanMatColor(0, &spC);
    temp_r3 = arg0 & 1;
    if ((temp_r3 != 0) && (arg0 & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (temp_r3 != 0) {
        GXSetZMode(1, 1, 0);
    } else if (arg0 & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity(sp14);
    GXLoadTexMtxImm(sp14, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp14);
    GXLoadPosMtxImm(sp14, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

void fn_800E0790(u8 *arg0, u32 arg1) {
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    s32 HSD_CObjGetCurrent();
    void fn_800E0570(s32);
    void fn_800E0958(void *, s16 *, f32 *);
    f32 PSVECMag(void *);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void fn_800C9F8C(s32, s32, s32, s32);
    void HSD_StateInvalidate(s32);
    f32 v[3];
    u8 *p = *(u8 **)(arg0 + 0x2c);
    u8 *g = (u8 *)HSD_CObjGetCurrent();
    if (arg1 == 2 && *(s32 *)(p + 4) >= 2) {
        f32 *a, *b;
        u8 *n;
        s16 *e;
        fn_800C9F8C(*(s32 *)(*(u8 **)(p + 0x14) + 4), 0, 0, 0);
        fn_800C9F8C(*(s32 *)(*(u8 **)(p + 0x14) + 4), 1, 0, 1);
        GXSetTevOrder(0, 0, 1, 4);
        fn_800E0570(*(s32 *)p);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
        a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = PSVECMag(v);
            if (lbl_8020147C != len) {
                f32 inv = lbl_80201478 / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        for (n = *(u8 **)(p + 0x10); (u32)(e = *(s16 **)n) != 1; n = *(u8 **)(n + 8)) {
            if (e[0x1e] > 1) {
                fn_800E0958(p, e, v);
            }
        }
        HSD_StateInvalidate(-1);
    }
}

void fn_800E0958(u8 *a, u8 *b, f32 *up) {
    extern f32 PSVECMag(void *);
    extern void GXSetTevOrder();
    extern void GXBegin(s32, s32, s32);
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    extern f32 lbl_802014C8;
    f32 d[3];
    f32 n[3];
    f32 s[3];
    f32 e[3];
    f32 u0 = lbl_8020147C, u1 = lbl_80201478;
    s32 i, cur, nxt, off;
    u8 col;
    f32 tt, len, w;
    f32 *p0, *p1;
    s32 cnt = *(s16 *)(b + 0x3c);
    if (cnt == *(s16 *)(a + 0x2c)) {
        cur = (*(s16 *)(b + 0x3e) + 1) % *(s16 *)(a + 0x2c);
    } else {
        cur = 1;
    }
    nxt = cur;
    GXBegin(0x98, 0, ((cnt - 1) * 2) & 0xFFFE);
    for (i = 0; i < *(s16 *)(b + 0x3c) - 1; i++) {
        s32 base = *(s32 *)(b + 0x38);
        tt = (f32)i / (f32)(*(s16 *)(b + 0x3c) - 1);
        nxt = (cur + 1) % *(s16 *)(a + 0x2c);
        p0 = (f32 *)(base + cur * 12);
        p1 = (f32 *)(base + nxt * 12);
        d[0] = p0[0] - p1[0];
        d[1] = p0[1] - p1[1];
        d[2] = p0[2] - p1[2];
        len = PSVECMag(d);
        if (lbl_8020147C != len) {
            len = lbl_80201478 / len;
            n[0] = d[0] * len;
            n[1] = d[1] * len;
            n[2] = d[2] * len;
        }
        e[0] = n[1] * up[2] - n[2] * up[1];
        e[1] = n[2] * up[0] - n[0] * up[2];
        e[2] = n[0] * up[1] - n[1] * up[0];
        len = PSVECMag(e);
        if (lbl_8020147C != len) {
            len = lbl_80201478 / len;
            s[0] = e[0] * len;
            s[1] = e[1] * len;
            s[2] = e[2] * len;
        }
        off = cur * 12;
        cur = nxt;
        w = *(f32 *)(a + 0x40) * ((lbl_80201478 - *(f32 *)(a + 0x44)) * tt + *(f32 *)(a + 0x44));
        e[0] = s[0] * w; e[1] = s[1] * w; e[2] = s[2] * w;
        w = -*(f32 *)(a + 0x40) * ((lbl_80201478 - *(f32 *)(a + 0x44)) * tt + *(f32 *)(a + 0x44));
        d[0] = s[0] * w; d[1] = s[1] * w; d[2] = s[2] * w;
        p0 = (f32 *)(*(s32 *)(b + 0x38) + off);
        e[0] += p0[0]; e[1] += p0[1]; e[2] += p0[2];
        p0 = (f32 *)(*(s32 *)(b + 0x38) + off);
        d[0] += p0[0]; d[1] += p0[1]; d[2] += p0[2];
        W32_(e[0]); W32_(e[1]); W32_(e[2]);
        W8_(0); W8_(0);
        col = (s32)(*(f32 *)(a + 0x3c) * (lbl_802014C8 * ((f32)i / (f32)(*(s16 *)(b + 0x3c) - 1))));
        W8_(0); W8_(col);
        W32_(u0); W32_(lbl_8020147C);
        W32_(d[0]); W32_(d[1]); W32_(d[2]);
        W8_(0); W8_(0); W8_(0); W8_(col);
        W32_(u0); W32_(lbl_80201478);
        u0 = u1 - u0;
        u1 = u1 - u0;
        u0 = u0 + u1;
    }
    GXSetTevOrder(0, 0, 0, 4);
    GXBegin(0x98, 0, 4);
    W32_(e[0]); W32_(e[1]); W32_(e[2]);
    W8_(0); W8_(0); W8_(0); W8_(col);
    W32_(lbl_80201478); W32_(lbl_8020147C);
    W32_(d[0]); W32_(d[1]); W32_(d[2]);
    W8_(0); W8_(0); W8_(0); W8_(col);
    W32_(lbl_80201478); W32_(lbl_80201478);
    w = *(f32 *)(a + 0x40);
    e[0] = s[0] * w; e[1] = s[1] * w; e[2] = s[2] * w;
    w = -*(f32 *)(a + 0x40);
    d[0] = s[0] * w; d[1] = s[1] * w; d[2] = s[2] * w;
    p0 = (f32 *)(*(s32 *)(b + 0x38) + nxt * 12);
    e[0] += p0[0]; e[1] += p0[1]; e[2] += p0[2];
    p0 = (f32 *)(*(s32 *)(b + 0x38) + nxt * 12);
    d[0] += p0[0]; d[1] += p0[1]; d[2] += p0[2];
    W32_(e[0]); W32_(e[1]); W32_(e[2]);
    W8_(0); W8_(0); W8_(0); W8_(col);
    W32_(lbl_8020147C); W32_(lbl_8020147C);
    W32_(d[0]); W32_(d[1]); W32_(d[2]);
    W8_(0); W8_(0); W8_(0); W8_(col);
    W32_(lbl_8020147C); W32_(lbl_80201478);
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
    s32 pad[6];
    p = (E0F10 *)fn_80008064(0x10, (s32)fn_800E10D8, (AllocNode **)lbl_801FF860);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fn_800E1BA8, 0x14, 0xFF);
    GObj_InitUserData((void *)h, 0x70, (void *)fn_800E2334, p);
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
        next = n + 1;
        memset(n, 0, 0x40);
        p->unk10->unk4 = (s32)n;
        n->unk0 = n;
        n->unk4 = (s32)&p->unk8;
        n->unk8 = p->unk10;
        p->unk10 = n;
        n->unkC = p;
        {
            E0F10_Node *prev = n;
            n = (E0F10_Node *)((u8 *)next + p->unk38 * 0xC);
            prev->unk38 = next;
        }
    }
    return (u8 *)p;
}

s32 fn_800E10D8(E10D8Obj *arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA1F8[];
    extern void fn_800083D4(void);
    extern void fn_800E1428(void *, void *);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            struct { char pad[0x54]; s32 f54; s32 f58; } *g = (void *)lbl_801A8D78;
            if (g->f58 == 0x3E9) {
                arg0->state = 0xF1;
                return 1;
            }
            if (g->f54 == arg0->f28 && (u32)g->f58 == arg0->f40) {
                fn_800083D4();
                arg0->state = 0xEF;
                return 1;
            }
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
    case 1:
    case 2:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        if (!(arg0->f0 & 4) && arg0->f2C != arg0->f24->f108) {
            arg0->state = 0xEF;
        }
        if ((arg0->f0 & 8) && !(arg0->f24->f120 & 0xC0000000)) {
            arg0->state = 0xEF;
        }
        break;
    case 0xF0:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        break;
    default:
        break;
    }
    switch (arg0->state) {
    case 0: {
        E10D8Node *n;
        E10D8Item *it;
        n = arg0->list;
        while ((u32)(it = n->item) != 1) {
            PSMTXMultVec(it->f10, it->f14, &it->f20);
            it->f3C++;
            it->f3E++;
            n = n->next;
        }
        arg0->state = 1;
    }
    case 1: {
        E10D8Node *n;
        E10D8Item *it;
        n = arg0->list;
        while ((u32)(it = n->item) != 1) {
            f32 *py = &it->f24;
            f32 *pz = &it->f28;
            f32 *dst;
            it->f2C = it->f20;
            it->f30 = *py;
            it->f34 = *pz;
            PSMTXMultVec(it->f10, it->f14, &it->f20);
            dst = it->f38;
            dst[0] = it->f20;
            dst[1] = *py;
            dst[2] = *pz;
            n = n->next;
        }
        if (--arg0->f3C <= 0) {
            arg0->state = 2;
        } else {
            break;
        }
    }
    case 2: {
        E10D8Item *it2;
        E10D8Node *n2;
        for (n2 = arg0->list; (u32)(it2 = n2->item) != 1; n2 = n2->next) {
            fn_800E1428(arg0, it2);
            it2->f2C = it2->f20;
            it2->f30 = it2->f24;
            it2->f34 = it2->f28;
            PSMTXMultVec(it2->f10, it2->f14, &it2->f20);
        }
        if (arg0->f3E > -1) {
            if (--arg0->f3E <= 0) {
                arg0->state = 0xEF;
            }
        }
        break;
    }
    case 0xEF:
        arg0->state = 0xF0;
        arg0->f3E = arg0->f44;
    case 0xF0:
        arg0->f48 = (f32)arg0->f3E / (f32)arg0->f44;
        if (--arg0->f3E < 0) {
            arg0->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(arg0->f30);
        break;
    }
    return 0;
}

void fn_800E1428(u8 *a, u8 *b) {
    extern f32 lbl_80201478, lbl_8020147C, lbl_80201480, lbl_802014CC, lbl_802014D0, lbl_802014D4, lbl_802014D8;
    extern void PSMTXMultVec();
    extern f32 PSVECMag();
    extern void fn_800C5500();
    extern void fn_800C5380();
    extern void PSMTXMultVecSR();
    extern s32 HSD_Rand();
    f32 m10[12];
    f32 v40[3];
    f32 v4C[3];
    f32 v58[3];
    f32 v64[3];
    f32 v70[3];
    f32 v7C[3];
    f32 step, t, len, lim, s, k, r;
    s32 i, j, idx;
    f32 *pt;
    f32 *p70 = (f32 *)&v70;

    step = lbl_80201478 / (f32)*(s16 *)(a + 0x3A);
    PSMTXMultVec(*(s32 *)(b + 0x10), b + 0x14, v7C);
    idx = *(s16 *)(b + 0x3E);
    t = lbl_8020147C;
    if (*(s16 *)(b + 0x3C) != 0) {
        if (idx != 0) {
            pt = (f32 *)(*(u8 **)(b + 0x38) + (idx - 1) * 12);
            v70[0] = pt[0]; v70[1] = pt[1]; v70[2] = pt[2];
        } else {
            pt = (f32 *)(*(u8 **)(b + 0x38) + (*(s16 *)(a + 0x38) - 1) * 12);
            v70[0] = pt[0]; v70[1] = pt[1]; v70[2] = pt[2];
        }
    } else {
        pt = *(f32 **)(b + 0x38);
        v70[0] = pt[0]; v70[1] = pt[1]; v70[2] = pt[2];
    }
    for (i = 0; i < *(s16 *)(a + 0x3A); i++) {
        t += step;
        {
            f32 u = lbl_80201478 - t;
            f32 w = u * t + lbl_80201480;
            f32 tt = t * t * lbl_80201480;
            f32 uu = u * u * lbl_80201480;
            v58[0] = *(f32 *)(b + 0x2C) * uu;
            v58[1] = *(f32 *)(b + 0x30) * uu;
            v58[2] = *(f32 *)(b + 0x34) * uu;
            v4C[0] = *(f32 *)(b + 0x20) * w;
            v4C[1] = *(f32 *)(b + 0x24) * w;
            v4C[2] = *(f32 *)(b + 0x28) * w;
            v40[0] = v7C[0] * tt;
            v40[1] = v7C[1] * tt;
            v40[2] = v7C[2] * tt;
        }
        v4C[0] = v58[0] + v4C[0];
        v4C[1] = v58[1] + v4C[1];
        v4C[2] = v58[2] + v4C[2];
        v58[0] = v4C[0] + v40[0];
        v58[1] = v4C[1] + v40[1];
        v58[2] = v4C[2] + v40[2];
        v4C[0] = v58[0] - p70[0];
        v4C[1] = v58[1] - p70[1];
        v4C[2] = v58[2] - p70[2];
        len = PSVECMag(v4C);
        s = *(f32 *)(a + 0x50);
        k = s * lbl_80201480;
        lim = k + ((s - k) * (f32)HSD_Rand()) / lbl_802014CC;
        for (j = 0; len > lim; j++) {
            if (j == 0) {
                r = PSVECMag(v4C);
                if (lbl_8020147C != r) {
                    r = lbl_80201478 / r;
                    v64[0] = v4C[0] * r;
                    v64[1] = v4C[1] * r;
                    v64[2] = v4C[2] * r;
                }
                fn_800C5500(m10, v64);
            }
            fn_800C5380(v4C, lbl_802014D0, lbl_802014D4 + (lbl_802014D8 * (f32)HSD_Rand()) / lbl_802014CC);
            PSMTXMultVecSR(m10, v4C, v4C);
            r = PSVECMag(v4C);
            if (lbl_8020147C != r) {
                r = lbl_80201478 / r;
                v4C[0] *= r;
                v4C[1] *= r;
                v4C[2] *= r;
            }
            v58[0] = v64[0] * lim;
            v58[1] = v64[1] * lim;
            v58[2] = v64[2] * lim;
            s = *(f32 *)(a + 0x54);
            len -= lim;
            r = -s + (s + s) * (f32)HSD_Rand() / lbl_802014CC;
            v4C[0] *= r;
            v4C[1] *= r;
            v4C[2] *= r;
            v40[0] = v58[0] + v4C[0];
            v40[1] = v58[1] + v4C[1];
            v40[2] = v58[2] + v4C[2];
            pt = (f32 *)(*(u8 **)(b + 0x38) + idx * 12);
            pt[0] = v40[0] + p70[0];
            pt[1] = v40[1] + p70[1];
            pt[2] = v40[2] + p70[2];
            pt = (f32 *)(*(u8 **)(b + 0x38) + idx * 12);
            p70[0] = pt[0];
            p70[1] = pt[1];
            p70[2] = pt[2];
            s = *(f32 *)(a + 0x50);
            k = s * lbl_80201480;
            idx = (idx + 1) % *(s16 *)(a + 0x38);
            lim = k + ((s - k) * (f32)HSD_Rand()) / lbl_802014CC;
            if (*(s16 *)(b + 0x3C) < *(s16 *)(a + 0x38)) {
                *(s16 *)(b + 0x3C) = *(s16 *)(b + 0x3C) + 1;
            }
        }
    }
    pt = (f32 *)(*(u8 **)(b + 0x38) + idx * 12);
    pt[0] = v7C[0];
    pt[1] = v7C[1];
    pt[2] = v7C[2];
    *(s16 *)(b + 0x3E) = idx;
}

void fn_800E1970(s32 *arg0) {
    extern s32 lbl_801FEEB8;
    extern s32 lbl_801FEEBC;
    extern void fn_80013BC4();
    extern void PSMTXIdentity(s32 *);
    extern s32 HSD_CObjGetCurrent();
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    u32 temp_r3;
    u32 temp_r4;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEEB8;
    GXSetChanAmbColor(4, &sp10);
    spC = lbl_801FEEBC;
    GXSetChanMatColor(0, &spC);
    temp_r3 = *arg0;
    temp_r4 = temp_r3 & 1;
    if ((temp_r4 != 0) && (temp_r3 & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (temp_r4 != 0) {
        GXSetZMode(1, 1, 0);
    } else if (temp_r3 & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity(sp14);
    GXLoadTexMtxImm(sp14, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp14);
    GXLoadPosMtxImm(sp14, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

void fn_800E1BA8(u8 *arg0, u32 arg1) {
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    s32 HSD_CObjGetCurrent();
    void fn_800E1970(void *);
    void fn_800E1D48(void *, u32, f32 *);
    f32 PSVECMag(void *);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void fn_800C9F8C(s32, s32, s32, s32);
    void HSD_StateInvalidate(s32);
    f32 v[3];
    u8 *g = (u8 *)HSD_CObjGetCurrent();
    arg0 = *(u8 **)(arg0 + 0x2c);
    if (arg1 == 2) {
        s32 st = *(s32 *)(arg0 + 4);
        if (st != 0) {
            if (st != 1) {
            f32 *a, *b;
            u8 *n;
            u32 t;
            fn_800E1970(arg0);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 9, 1, 3, 4);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
            fn_800C9F8C(*(s32 *)(*(u8 **)(arg0 + 0x14) + 4), *(s32 *)(arg0 + 0x18), 0, 0);
            b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
            a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
            v[0] = a[0] - b[0];
            v[1] = a[1] - b[1];
            v[2] = a[2] - b[2];
            {
                f32 len = PSVECMag(v);
                if (lbl_8020147C != len) {
                    f32 inv = lbl_80201478 / len;
                    v[0] *= inv;
                    v[1] *= inv;
                    v[2] *= inv;
                }
            }
            n = *(u8 **)(arg0 + 0x10);
            for (; (t = *(u32 *)n) != 1; n = *(u8 **)(n + 8)) {
                fn_800E1D48(arg0, t, v);
            }
            HSD_StateInvalidate(-1);
            }
        }
    }
}

extern f32 lbl_802014DC;
extern f32 lbl_802014E0;
void fn_800E1D48(u8 *arg0, u8 *arg1, f32 *arg2) {
    f32 d[3];
    f32 a[3];
    f32 b[3];
    f32 r[3];
    f32 len, w, f24, f23, c;
    s32 i, cnt, cur, next, parity, al;
    f32 *p, *q;
    cnt = *(s16 *)(arg1 + 0x3c);
    if (cnt == *(s16 *)(arg0 + 0x38)) {
        cur = (*(s16 *)(arg1 + 0x3e) + 1) % *(s16 *)(arg0 + 0x38);
        cnt = cnt - 1;
        GXBegin(0x98, 0, (*(s16 *)(arg1 + 0x3c) * 2) & 0xFFFE);
    } else {
        cur = 0;
        GXBegin(0x98, 0, ((cnt + 1) * 2) & 0xFFFE);
    }
    parity = 0;
    i = 0;
    while (i < cnt) {
        next = (cur + 1) % *(s16 *)(arg0 + 0x38);
        p = (f32 *)(*(u8 **)(arg1 + 0x38) + cur * 12);
        q = (f32 *)(*(u8 **)(arg1 + 0x38) + next * 12);
        d[0] = p[0] - q[0];
        d[1] = p[1] - q[1];
        d[2] = p[2] - q[2];
        len = PSVECMag(d);
        if (len != 0.0f) {
            len = 1.0f / len;
            a[0] = d[0] * len;
            a[1] = d[1] * len;
            a[2] = d[2] * len;
        }
        b[0] = a[1] * arg2[2] - a[2] * arg2[1];
        b[1] = a[2] * arg2[0] - a[0] * arg2[2];
        b[2] = a[0] * arg2[1] - a[1] * arg2[0];
        len = PSVECMag(b);
        if (len != 0.0f) {
            len = 1.0f / len;
            r[0] = b[0] * len;
            r[1] = b[1] * len;
            r[2] = b[2] * len;
        }
        cur = next;
        w = *(f32 *)(arg0 + 0x4c);
        b[0] = r[0] * w;
        b[1] = r[1] * w;
        b[2] = r[2] * w;
        w = -*(f32 *)(arg0 + 0x4c);
        a[0] = r[0] * w;
        a[1] = r[1] * w;
        a[2] = r[2] * w;
        p = (f32 *)(*(u8 **)(arg1 + 0x38) + cur * 12);
        b[0] += p[0];
        b[1] += p[1];
        b[2] += p[2];
        p = (f32 *)(*(u8 **)(arg1 + 0x38) + cur * 12);
        a[0] += p[0];
        a[1] += p[1];
        a[2] += p[2];
        if ((parity++ & 1) == 0) {
            f24 = *(f32 *)(arg0 + 0x1c);
            c = 2.0f * (2.0f * (PSVECMag(d) / (0.5f * *(f32 *)(arg0 + 0x4c))));
            if (c < 0.0f) c = 0.0f;
            else if (c > 2.0f) c = 2.0f;
            f23 = f24 + c;
        }
        al = (s32)(*(f32 *)(arg0 + 0x48) * (1.0f * ((f32)i / (f32)(*(s16 *)(arg1 + 0x3c) - 1))));
        i++;
        *(volatile s16 *)0xCC008000 = (s32)(1.0f * b[0]);
        *(volatile s16 *)0xCC008000 = (s32)(1.0f * b[1]);
        *(volatile s16 *)0xCC008000 = (s32)(1.0f * b[2]);
        *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = al;
        *(volatile f32 *)0xCC008000 = f24;
        *(volatile f32 *)0xCC008000 = 0.0f;
        *(volatile s16 *)0xCC008000 = (s32)(1.0f * a[0]);
        *(volatile s16 *)0xCC008000 = (s32)(1.0f * a[1]);
        *(volatile s16 *)0xCC008000 = (s32)(1.0f * a[2]);
        *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = al;
        *(volatile f32 *)0xCC008000 = f24;
        f24 = f23 - f24;
        *(volatile f32 *)0xCC008000 = 1.0f;
        f23 = f23 - f24;
        f24 = f24 + f23;
    }
    p = (f32 *)(*(u8 **)(arg1 + 0x38) + cur * 12);
    b[0] = r[0] * *(f32 *)(arg0 + 0x4c);
    b[1] = r[1] * *(f32 *)(arg0 + 0x4c);
    b[2] = r[2] * *(f32 *)(arg0 + 0x4c);
    w = -*(f32 *)(arg0 + 0x4c);
    a[0] = r[0] * w;
    a[1] = r[1] * w;
    a[2] = r[2] * w;
    b[0] += p[0];
    b[1] += p[1];
    b[2] += p[2];
    p = (f32 *)(*(u8 **)(arg1 + 0x38) + cur * 12);
    a[0] += p[0];
    a[1] += p[1];
    a[2] += p[2];
    *(volatile s16 *)0xCC008000 = (s32)(1.0f * b[0]);
    *(volatile s16 *)0xCC008000 = (s32)(1.0f * b[1]);
    *(volatile s16 *)0xCC008000 = (s32)(1.0f * b[2]);
    *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0;
    *(volatile f32 *)0xCC008000 = f24;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile s16 *)0xCC008000 = (s32)(1.0f * a[0]);
    *(volatile s16 *)0xCC008000 = (s32)(1.0f * a[1]);
    *(volatile s16 *)0xCC008000 = (s32)(1.0f * a[2]);
    *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0; *(volatile u8 *)0xCC008000 = 0;
    *(volatile f32 *)0xCC008000 = f24;
    *(volatile f32 *)0xCC008000 = 1.0f;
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

extern void fn_800E2718(void *);
s32 fn_800E2434(E2434Obj *o, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            o->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            E2434Glob *g = (E2434Glob *)lbl_801A8D78;
            if (g->f58 == 0x3E9) {
                o->state = 0xF1;
                return 1;
            }
            if (g->f54 == o->fC && g->f58 == o->f5A) {
                o->state = 0xF1;
                fn_800083D4();
                return 1;
            }
        }
        return 0;
    }
    if (o->state != 0xF1) {
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        if (!(o->flags & 4) && o->f10 != o->ref->f108) {
            o->state = 0xF1;
        }
        if (o->flags & 8) {
            E2434Ref *r = o->ref;
            if (r != 0 && !(r->f120 & 0xC0000000)) {
                o->state = 0xF1;
            }
        }
    }
    switch (o->state) {
    case 0: {
        f32 *py, *pz;
        PSMTXMultVec(o->f14, o->pos, &o->x);
        py = &o->y;
        pz = &o->z;
        o->x0 = o->x;
        o->y0 = *py;
        o->z0 = *pz;
        o->x1 = o->x;
        o->y1 = *py;
        o->z1 = *pz;
        if (o->flags & 0x40000) {
            f32 *d = &o->f60->x;
            d[0] = o->x;
            d[1] = *py;
            d[2] = *pz;
        }
        o->state = 1;
        break;
    }
    case 1: {
        f32 *py, *pz;
        o->x1 = o->x0;
        o->y1 = o->y0;
        o->z1 = o->z0;
        py = &o->y;
        pz = &o->z;
        o->x0 = o->x;
        o->y0 = *py;
        o->z0 = *pz;
        PSMTXMultVec(o->f14, o->pos, &o->x);
        if (o->flags & 0x40000) {
            f32 *d = &o->f60->x;
            d[0] = o->x;
            d[1] = *py;
            d[2] = *pz;
        }
        if (--o->f56 > 0) {
            break;
        }
        o->state = 2;
    }
    case 2:
        fn_800E2718(o);
        if (o->flags & 0x40000) {
            f32 *d = &o->f60->x;
            d[0] = o->x;
            d[1] = o->y;
            d[2] = o->z;
        }
        if (o->f58 > -1) {
            if (--o->f58 < 0) {
                o->state = 0xF1;
            }
        }
        break;
    case 0xF1:
        if (o->flags & 0x40000) {
            o->f5C->f14 = 1;
        }
        fn_800085D0(o);
        break;
    }
    return 0;
}

extern void PSMTXMultVec(void *, f32 *, f32 *);
extern f32 PSVECMag(void *);
extern void fn_800E2A00(void *);
extern void fn_800E2A58(void *);
void fn_800E2718(void *arg) {
    E2718 *s = arg;
    f32 v[3];
    f32 t[3];
    f32 w[3];
    f32 q[3];
    f32 d;
    f32 f;
    f32 len;
    f32 inv;
    f32 om;
    f32 c1, c2, c3;
    u32 i;
    s32 k;

    d = 1.0f / (f32)s->n;
    f = d;
    PSMTXMultVec(s->obj, s->a, v);
    for (i = 0; i < s->n; i++) {
        om = 1.0f - f;
        c1 = om * om * 0.5f;
        c2 = om * f + 0.5f;
        c3 = f * f * 0.5f;
        t[0] = s->c[0] * c1;
        t[1] = s->c[1] * c1;
        t[2] = s->c[2] * c1;
        w[0] = s->b[0] * c2;
        w[1] = s->b[1] * c2;
        w[2] = s->b[2] * c2;
        q[0] = v[0] * c3;
        q[1] = v[1] * c3;
        q[2] = v[2] * c3;
        w[0] = t[0] + w[0];
        w[1] = t[1] + w[1];
        w[2] = t[2] + w[2];
        t[0] = w[0] + q[0];
        t[1] = w[1] + q[1];
        t[2] = w[2] + q[2];
        w[0] = t[0] - s->p[0];
        w[1] = t[1] - s->p[1];
        w[2] = t[2] - s->p[2];
        len = PSVECMag(w);
        for (k = 0; len > s->step; k++) {
            if (k == 0) {
                inv = PSVECMag(w);
                if (0.0f != inv) {
                    inv = 1.0f / inv;
                    t[0] = w[0] * inv;
                    t[1] = w[1] * inv;
                    t[2] = w[2] * inv;
                }
                w[0] = t[0] * s->step;
                w[1] = t[1] * s->step;
                w[2] = t[2] * s->step;
            }
            s->p[0] = s->p[0] + w[0];
            s->p[1] = s->p[1] + w[1];
            s->p[2] = s->p[2] + w[2];
            if (s->flags & 0x10000) {
                fn_800E2A58(s);
            } else {
                fn_800E2A00(s);
            }
            len -= s->step;
        }
        f += d;
    }
    s->c[0] = s->b[0];
    s->c[1] = s->b[1];
    s->c[2] = s->b[2];
    s->b[0] = v[0];
    s->b[1] = v[1];
    s->b[2] = v[2];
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

s32 fn_800E2D6C(u8 *obj, u32 arg1);
void fn_800E3D40(char *arg0);
void fn_800E2E90(void *arg0, u32 arg1);
s32 fn_800E2D6C(u8 *obj, u32 arg1);
void fn_800E3D40(char *arg0);
void *fn_800E2AB0(int arg0, int arg1, int arg2) {
    int size;
    int id;
    PoolNode *n;
    PoolHead *h;
    int i;
    void *e;
    PoolNode *c;
    int tag;
    int pad[4];

    h = (PoolHead *)fn_80007F88(0x10, (void *)fn_800E2D6C, 0x40);
    if (h == 0) {
        return 0;
    }
    id = GObj_Create(0xA073, 0x1E, 0);
    GObj_SetupGXLink(id, (void *)fn_800E2E90, 0x2C, 0);
    size = arg2 * 0x3C;
    n = (PoolNode *)fn_80007870(lbl_801A8760, size);
    GObj_InitUserData((void *)id, 0xA, (void *)fn_800E3D40, h);
    memset(h, 0, 0x40);
    memset(n, 0, size);
    h->a14 = arg0;
    e = &h->a8;
    h->a0 = arg1;
    i = arg2;
    h->a8 = 1;
    tag = -1;
    h->aC = e;
    h->a10 = (PoolNode *)e;
    h->a1C = n;
    h->a18 = id;
    h->a20 = arg2;
    for (; i > 0; i--) {
        c = n++;
        h->a10->prev = c;
        c->next = c;
        c->prev = e;
        c->link = h->a10;
        h->a10 = c;
        c->owner = h;
        c->tag = tag;
    }
    return h;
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
            fn_800C9E4C(e + 0x10, (A9E4C)*(s32 *)(*(u8 **)(obj + 0x14) + 4), *(s16 *)(e + 0x30), 0);
            n = *(u8 **)(n + 8);
        }
        *(s32 *)(obj + 4) = 1;
        break;
    case 0xF0:
    case 0xF1:
        HSD_GObjFree(*(s32 *)(obj + 0x18));
        break;
    }
    return 0;
}

extern f32 lbl_80201478, lbl_8020147C, lbl_80201480, lbl_802014DC, lbl_802014E0, lbl_802014E8, lbl_802014EC;
void fn_800E2E90(void *arg0, u32 arg1) {
    typedef struct V { u8 pad[0xC]; f32 x; f32 y; f32 z; } V;
    typedef struct B { u8 p0[0xC]; f32 x0, x1, y0, y1; u8 p1[8]; V *a; V *b; } B;
    typedef struct O { u8 p[0x34]; f32 f34; u32 c38; } O;
    typedef struct N { O *obj; void *u; struct N *next; } N;
    typedef struct E { u32 flags; s32 f4; u8 p8[8]; N *list; u8 pad[0x10]; f32 f24; f32 f28; f32 f2c; f32 px; f32 py; } E;
    typedef struct F3 { f32 x, y, z; } F3;
    extern f32 PSVECMag(f32 *);
    extern void *fn_80046868(int);
    extern void fn_800CA0D8(void *, void *, f32 *);
    extern f32 fn_800E3468(void *, f32 *, void *);
    extern void fn_800C54CC(f32 *, f32 *, f32 *, f32);
    extern void fn_800E383C(void);
    extern void GXClearVtxDesc(void);
    extern void GXSetVtxDesc(int, int);
    extern void GXSetVtxAttrFmt(int, int, int, int, int);
    extern void GXLoadTexObj(void *, int);
    extern void GXSetTevOrder(int, int, int, int);
    extern void GXSetTevColor(int, s32 *);
    extern int fn_80006854(f32, f32);
    extern void fn_800E3B08(void *, f32 *, int);
    extern void fn_800E39F4(void *, f32 *);
    extern void HSD_StateInvalidate(int);
    f32 p[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    s32 sp1C, sp18, sp14;
    s32 pad[1];
    E *e = *(E **)((u8 *)arg0 + 0x2C);
    E *e2 = e;
    B *b;
    F3 *va, *vb;
    f32 d, cx, cy, ax, ay, v28, v27, t, f31;
    s32 ix, iy;
    N *n;
    O *o;
    if (arg1 == 2 && e->f4 != 0 && !(e->flags & 0x10000)) {
        if (e->flags & 0x20000) {
            p[0] = e->f24; p[1] = e->f28; p[2] = e->f2c;
        } else if (e->flags & 0x40000) {
            p[0] = e->f24; p[1] = e->f28; p[2] = e->f2c;
        } else if (e->flags & 0x80000) {
            V *v = *(V **)&e->f24;
            p[0] = v->x; p[1] = *(f32 *)((u8 *)v + 0x1C); p[2] = *(f32 *)((u8 *)v + 0x2C);
        }
        b = (B *)fn_80046868(0);
        fn_800CA0D8(&e2->px, b, p);
        if (e->px < b->x0 || e->px > b->x1 || e->py < b->y0 || e->py > b->y1) return;
        vb = (F3 *)((u8 *)b->b + 0xC);
        va = (F3 *)((u8 *)b->a + 0xC);
        sp2C[0] = va->x - vb->x;
        sp2C[1] = va->y - vb->y;
        sp2C[2] = va->z - vb->z;
        va = (F3 *)((u8 *)b->a + 0xC);
        sp20[0] = va->x - p[0];
        sp20[1] = va->y - p[1];
        sp20[2] = va->z - p[2];
        d = PSVECMag(sp2C);
        if (d != lbl_8020147C) {
            d = lbl_80201478 / d;
            sp2C[0] *= d; sp2C[1] *= d; sp2C[2] *= d;
        }
        d = PSVECMag(sp20);
        if (d != lbl_8020147C) {
            d = lbl_80201478 / d;
            sp20[0] *= d; sp20[1] *= d; sp20[2] *= d;
        }
        if (sp2C[0] * sp20[0] + sp2C[1] * sp20[1] + sp2C[2] * sp20[2] < lbl_8020147C) return;
        f31 = fn_800E3468(e2, p, b);
        if (f31 <= lbl_8020147C) return;
        cx = (b->x0 + b->x1) * lbl_80201480;
        cy = (b->y0 + b->y1) * lbl_80201480;
        ix = (s32)(e2->px - cx);
        iy = (s32)(e2->py - cy);
        if (ix < 0) ix = -ix;
        if (iy < 0) iy = -iy;
        ax = ix;
        ay = iy;
        if (lbl_802014E8 * ax > ay) {
            d = cx - (lbl_802014EC + b->x0);
        } else {
            ax = ay;
            d = cy - (lbl_802014EC + b->y0);
        }
        if (e->px < lbl_802014EC + b->x0 || e->px > b->x1 - lbl_802014EC ||
            e->py < lbl_802014EC + b->y0 || e->py > b->y1 - lbl_802014EC) {
            v28 = lbl_80201478 - (ax - d) / lbl_802014EC;
        } else {
            v28 = ax / d;
        }
        v27 = lbl_802014E0;
        t = lbl_80201478 - ax / (lbl_802014EC + d);
        if (!(t < v27)) v27 = t;
        sp2C[0] = cx; sp2C[1] = cy; sp2C[2] = lbl_8020147C;
        sp20[0] = e->px; sp20[1] = e->py; sp20[2] = lbl_8020147C;
        fn_800C54CC(sp2C, sp2C, sp20, lbl_802014DC);
        fn_800E383C();
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 0, 3, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        n = e->list;
        o = n->obj;
        fn_800C54CC(sp38, sp2C, sp20, o->f34);
        GXLoadTexObj((u8 *)o + 0x10, 0);
        GXSetTevOrder(0, 0, 0, 4);
        sp1C = o->c38;
        ((u8 *)&sp1C)[3] = (u8)(f31 * (((u8 *)&sp1C)[3] * v27));
        sp18 = sp1C;
        GXSetTevColor(1, &sp18);
        fn_800E3B08(o, sp38, fn_80006854(e->px - cx, e->py - cy));
        n = n->next;
        while ((u32)(o = n->obj) != 1) {
            fn_800C54CC(sp38, sp2C, sp20, o->f34);
            GXLoadTexObj((u8 *)o + 0x10, 0);
            GXSetTevOrder(0, 0, 0, 4);
            sp1C = o->c38;
            ((u8 *)&sp1C)[3] = (u8)(f31 * (((u8 *)&sp1C)[3] * v28));
            sp14 = sp1C;
            GXSetTevColor(1, &sp14);
            fn_800E39F4(o, sp38);
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

extern f32 lbl_802014F0;
extern f32 lbl_802014F4;
extern f32 lbl_802014F8;
f32 fn_800E3468(char *arg0, f32 *arg1, char *arg2) {
    f32 m[3][4];
    f32 v[3];
    u32 z;
    s16 sy;
    s16 sx;
    s16 px;
    s16 py;
    f32 len;
    f32 res = 1.0f;
    f32 r;
    s32 x = *(f32 *)(arg0 + 0x30);
    s32 y = *(f32 *)(arg0 + 0x34);
    s32 i;
    s32 k;
    s32 ang;
    u32 ref = 16777215.0f * *(f32 *)(arg0 + 0x38);

    HSD_CObjGetViewingMtx(arg2, m);
    v[0] = v[2] = 0.0f;
    v[1] = *(f32 *)(arg0 + 0x3C);
    PSMTXMultVecSR(m, v, v);
    v[0] += arg1[0];
    v[1] += arg1[1];
    v[2] += arg1[2];
    fn_800CA0D8((char *)v, arg2, v);
    v[0] -= *(f32 *)(arg0 + 0x30);
    v[1] -= *(f32 *)(arg0 + 0x34);
    v[2] = 0.0f;
    len = PSVECMag(v);
    GXPeekZ(x, y, &z);
    if (z < ref && __abs((s32)(z - ref)) > 1000) {
        res -= 0.1f;
    }
    r = len / 2.0f;
    sx = x;
    sy = y;
    for (i = 0; i < 4; i++) {
        ang = i * 0x4000 + 0x2000;
        k = (ang + 2) >> 2;
        px = sx + (s16)(r * lbl_801FF46C[(k + 0x1000) & 0x3FFF]);
        py = sy + (s16)(r * lbl_801FF46C[k & 0x3FFF]);
        if (px < *(f32 *)(arg2 + 0xC) || px > *(f32 *)(arg2 + 0x10) || py < *(f32 *)(arg2 + 0x14) || py > *(f32 *)(arg2 + 0x18)) {
            res -= 0.075f;
        } else {
            GXPeekZ(px, py, &z);
            if (z < ref && __abs((s32)(z - ref)) > 1000) {
                res -= 0.075f;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        ang = i * 0x2000;
        k = (ang + 2) >> 2;
        px = sx + (s16)(len * lbl_801FF46C[(k + 0x1000) & 0x3FFF]);
        py = sy + (s16)(len * lbl_801FF46C[k & 0x3FFF]);
        if (px < *(f32 *)(arg2 + 0xC) || px > *(f32 *)(arg2 + 0x10) || py < *(f32 *)(arg2 + 0x14) || py > *(f32 *)(arg2 + 0x18)) {
            res -= 0.075f;
        } else {
            GXPeekZ(px, py, &z);
            if (z < ref && __abs((s32)(z - ref)) > 1000) {
                res -= 0.075f;
            }
        }
    }
    return res;
}

extern s32 lbl_801FEEC0;
extern s32 lbl_801FEEC4;
void fn_800E383C(void) {
    s32 sp10[12];
    s32 spC;
    s32 sp8;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    spC = lbl_801FEEC0;
    GXSetChanAmbColor(4, &spC);
    sp8 = lbl_801FEEC4;
    GXSetChanMatColor(4, &sp8);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 2, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 1, 4, 7);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity(sp10);
    GXLoadTexMtxImm(sp10, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp10);
    GXLoadPosMtxImm(sp10, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

extern f32 lbl_80201478;
extern f32 lbl_8020147C;

static inline void fn_800E39F4_vtx(f32 x, f32 y, s16 h, int px, int py, f32 u, f32 v) {
    GXWGFifoF.u16 = px ? (s32)x + h : (s32)x - h;
    GXWGFifoF.u16 = py ? (s32)y + h : (s32)y - h;
    GXWGFifoF.f32 = u;
    GXWGFifoF.f32 = v;
}

void fn_800E39F4(s16 *arg0, f32 *arg1) {
    s16 h;
    HSD_CObjGetCurrent();
    h = arg0[0x32 / 2] / 2;
    GXBegin(0x98, 0, 4);
    fn_800E39F4_vtx(arg1[0], arg1[1], h, 0, 0, lbl_8020147C, lbl_8020147C);
    fn_800E39F4_vtx(arg1[0], arg1[1], h, 1, 0, lbl_80201478, lbl_8020147C);
    fn_800E39F4_vtx(arg1[0], arg1[1], h, 0, 1, lbl_8020147C, lbl_80201478);
    fn_800E39F4_vtx(arg1[0], arg1[1], h, 1, 1, lbl_80201478, lbl_80201478);
}

void fn_800E3B08(s16 *arg0, f32 *arg1, s32 arg2) {
    f32 s;
    f32 x, y;
    s32 a;
    HSD_CObjGetCurrent();
    s = (f32)arg0[0x32 / 2] * lbl_80201480;
    GXBegin(0x98, 0, 4);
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
    s32 GObj_Create(s32, s32, s32);
    void GObj_SetupGXLink(s32, void *, s32, s32);
    void GObj_InitUserData(s32, s32, void *, void *);
    s32 h;
    s32 *p = fn_80007870(lbl_801A8760, 0x1C);
    if (p == 0) {
        return 0;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fn_800E4040, 0x14, 0xFF);
    GObj_InitUserData(h, 0x75, (void *)fn_800E435C, p);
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

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    sp10 = lbl_801FEEC8;
    GXSetChanAmbColor(4, &sp10);
    spC = lbl_801FEECC;
    GXSetChanMatColor(4, &spC);
    temp_r3 = arg0 & 1;
    if ((temp_r3 != 0) && (arg0 & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (temp_r3 != 0) {
        GXSetZMode(1, 1, 0);
    } else if (arg0 & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xC, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 1, 4, 7);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetCullMode(0);
    fn_80013BC4();
}

void fn_800E4040(void *arg0, u32 arg1) {
    extern void fn_800E3E44();
    extern void PSMTXIdentity();
    extern void PSMTXTranspose();
    extern void GXSetVtxDesc();
    extern void GXClearVtxDesc();
    extern void GXSetVtxAttrFmt();
    extern void GXBegin();
    extern void GXSetTevColor();
    extern void GXLoadPosMtxImm();
    extern void GXSetCurrentMtx();
    extern void GXLoadTexMtxImm();
    extern void HSD_StateInvalidate();
    extern void HSD_CObjGetViewingMtx();
    extern void fn_800C9F8C();
    extern s32 HSD_CObjGetCurrent();
    extern f32 lbl_80201478, lbl_8020147C, lbl_80201480;
    extern s32 lbl_802014FC;
    f32 v[9];
    s32 sp54;
    f32 m[12];
    s32 sp20;
    f32 pad[4];
    f32 *a = v;
    f32 *b = v + 3;
    f32 *c = v + 6;
    f32 *p;
    f32 s;
    s32 *o = *(s32 **)((char *)arg0 + 0x2C);
    s32 cam;
    sp54 = lbl_802014FC;
    cam = HSD_CObjGetCurrent();
    if (arg1 == 2) {
        fn_800E3E44(*(s32 *)o);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_800C9F8C(*(s32 *)(o[3] + 4), 0, 0, 0);
        PSMTXIdentity(m);
        GXLoadTexMtxImm(m, 0x1E, 1);
        HSD_CObjGetViewingMtx(cam, m);
        GXLoadPosMtxImm(m, 0);
        GXSetCurrentMtx(0);
        p = (f32 *)o[4];
        c[0] = p[3];
        c[1] = p[7];
        c[2] = p[11];
        s = *(f32 *)&o[5] * lbl_80201480;
        *((u8 *)&sp54 + 3) = (s32)*(f32 *)&o[6];
        sp20 = sp54;
        GXSetTevColor(1, &sp20);
        GXBegin(0x98, 0, 4);
        PSMTXTranspose(m, m);
        b[0] = m[0];
        b[1] = m[4];
        b[2] = m[8];
        a[0] = m[1];
        a[1] = m[5];
        a[2] = m[9];
        if (o[0] & 0x10000) {
            b[0] *= -s;
            b[1] *= -s;
            b[2] *= -s;
        } else {
            b[0] *= s;
            b[1] *= s;
            b[2] *= s;
        }
        if (o[0] & 0x20000) {
            a[0] *= -s;
            a[1] *= -s;
            a[2] *= -s;
        } else {
            a[0] *= s;
            a[1] *= s;
            a[2] *= s;
        }
        {
#define W(v) (*(f32 *)0xCC008000 = (v))
            f32 a0 = a[0], a1 = a[1], a2 = a[2];
            f32 x1 = c[0] - b[0], x2 = c[0] + b[0];
            f32 y1 = c[1] - b[1], y2 = c[1] + b[1];
            f32 z1 = c[2] - b[2], z2 = c[2] + b[2];
            W(a0 + x1); W(a1 + y1); W(a2 + z1);
            W(lbl_8020147C); W(lbl_8020147C);
            W(a0 + x2); W(a1 + y2); W(a2 + z2);
            W(lbl_80201478); W(lbl_8020147C);
            W(x1 - a0); W(y1 - a1); W(z1 - a2);
            W(lbl_8020147C); W(lbl_80201478);
            W(x2 - a0); W(y2 - a1); W(z2 - a2);
            W(lbl_80201478); W(lbl_80201478);
        }
        HSD_StateInvalidate(-1);
    }
}

void fn_800E435C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}
