/* 0x800E4388-0x800E7A18. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct FxSegA {
    u32 flags; u8 pad4[0x34]; f32 **nodes; f32 *unk3C; f32 *lens; s16 count; u8 pad46[4]; s16 unk4A; u8 pad4C[0xC]; f32 unk58; f32 unk5C;
} FxSegA;
typedef struct FxSegB {
    s16 unk0; s16 unk2; u8 pad4[0x10]; f32 unk14; f32 unk18; s32 unk1C; f32 *unk20; f32 *unk24; f32 *unk28; f32 unk2C; f32 unk30; f32 unk34; s16 *unk38; s16 unk3C; s16 unk3E; s16 unk40;
} FxSegB;
extern f32 PSVECMag(void *);
extern f32 lbl_80201504;
extern f32 lbl_80201510;
extern f32 lbl_8020152C;
extern f32 lbl_8020153C;
extern f32 lbl_80201540;
extern f64 lbl_80201548;
extern f64 lbl_80201550;
extern f64 lbl_80201558;
extern u32 HSD_Rand();

static inline f32 segLen_E61FC(FxSegA *a, s32 i) {
    f32 v[6];
    f32 l = a->lens[i];
    if (lbl_80201504 == l) {
        f32 *p = a->nodes[i];
        f32 *q;
        v[0] = p[3]; v[1] = p[7]; v[2] = p[11];
        q = a->nodes[i + 1];
        v[3] = q[3]; v[4] = q[7]; v[5] = q[11];
        v[0] = v[3] - v[0];
        v[1] = v[4] - v[1];
        v[2] = v[5] - v[2];
        l = PSVECMag(v);
        a->lens[i] = l;
    }
    return l;
}

typedef struct E5B4C_It { s16 a; s16 b; u8 p0[0x10]; f32 f14; f32 f18; s32 i1C; f32 *p20; f32 *p24; f32 *p28; f32 f2C; f32 f30; u8 p1[4]; s16 *p38; u8 p2[2]; s16 s3E; s16 s40; } E5B4C_It;
typedef struct E5B4C_Node { E5B4C_It *it; u8 p[4]; struct E5B4C_Node *next; } E5B4C_Node;
typedef struct E5B4C_Obj0 { u8 p[0x108]; u32 v108; } E5B4C_Obj0;
typedef struct E5B4C_Obj { u32 flags; s32 state; u8 p0[8]; E5B4C_Node *list; s32 i14; E5B4C_Obj0 *o18; s32 i1C; u32 u20; u8 p1[0x1C]; f32 *buf; s16 n44; u8 p2[10]; f32 f50; u8 p3[0x10]; s16 s64; s16 s66; u32 u68; u32 u6c; } E5B4C_Obj;
typedef struct E5B4C_G { u8 p[0x54]; s32 i54; u32 u58; } E5B4C_G;

#define FIFO_S16 (*(volatile s16 *)0xCC008000)

typedef struct Pt_E53D0 { u8 pad[0xC]; f32 x, y, z; } Pt_E53D0;
typedef struct Node_E53D0 { Pt_E53D0 *p; u32 pad; struct Node_E53D0 *next; } Node_E53D0;
extern f32 PSVECMag(void *);
extern f32 lbl_80201504;
extern f32 lbl_80201508;

#define W32_(v) (*(volatile f32 *)0xCC008000 = (v))

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

void fn_800E4C50();
void *fn_800E4768(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct E5Node {
    s16 f0;
    s16 f2;
    u8 pad4[0xC];
    void *f10;
    u8 pad14[0xC];
    f32 *f20;
    f32 *f24;
    void *f28;
    u8 pad2C[4];
    f32 f30;
    u8 pad34[4];
    void *f38;
    s16 f3C;
    s16 f3E;
} E5Node;
typedef struct E5List { E5Node *node; u8 pad[4]; struct E5List *next; } E5List;
typedef struct E5Src {
    u8 pad[0x18];
    s32 f18;
    u8 pad1c[0x2C];
    u32 f48;
    u8 pad4c[0x2C];
    u32 f78;
    u8 pad7c[0x5C];
    u32 fD8;
    u8 padDC[0x30];
    s32 f10C;
    u8 pad110[0x708];
    u32 f818;
} E5Src;
typedef struct E5Owner {
    u8 pad[0x10];
    E5List *list;
    u8 pad14[4];
    E5Src *src;
    u8 pad1c[4];
    u32 f20;
    u8 pad24[0x10];
    u8 *f34;
    u8 *f38;
    u8 *f3C;
    u8 *f40;
    s16 f44;
    s16 f46;
    s16 f48;
    u8 pad4A[2];
    s16 *f4C;
} E5Owner;
typedef struct E59AC_Node { struct E59AC_Node *unk0; struct E59AC_Node *unk4; void *unk8; void *unkC; } E59AC_Node;
typedef struct E59AC {
    s32 unk0; s32 unk4; s32 unk8; E59AC_Node *unkC; E59AC_Node *unk10; s32 unk14; s32 *unk18; s32 unk1C;
    s32 pad20; s32 unk24; u8 pad28[0x1C]; s16 unk44; s16 unk46; s16 unk48; s16 unk4A; u8 pad4C[0x1C]; s32 unk68; u8 pad6C[4];
} E59AC;
extern f32 PSVECMag(void *);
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

#define W32_(v) (*(volatile f32 *)0xCC008000 = (v))

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

void GXBegin(u32, u32, u16);
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern s32 GObj_Create(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern char lbl_801A8760[];
extern int fn_80007870();
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 *fn_80008064(s32 arg0, s32 arg1, AllocNode **arg2);
s32 fn_800083D4(void);
void fn_800085D0();
extern void fn_800077F8(void *, s32);
extern void fn_80013BC4(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fn_80013BC4(void);
void PSMTXIdentity(void *);
extern void *memset(void *, int, u32);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern void fn_800C56D0(f32 *, f32 *);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void fn_800085D0();
extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXSetNumTexGens(s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
void fn_800C540C(f32 *out, s32 x, s32 y);
void fn_800C56D0(f32 *arg0, f32 *arg1);
s32 fn_800C5B7C(void *arg0, F7Src *arg1, s32 arg2);
void fn_800C9F8C(s32 a0, s32 arg1, s32 arg2, s32 arg3);
extern E59AC *fn_800E59AC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern E4388 *fn_800E4388(s32, s32 *, s32, u32, u32);
extern void fn_800C9F8C(s32, s32, s32, s32);
extern void *memset(void *, int, unsigned long);
extern f32 PSVECMag(void *);

typedef struct BoltVec { f32 x, y, z; } BoltVec;
typedef struct BoltPoint { struct BoltPoint *self; struct BoltPoint *prev; struct BoltPoint *next; BoltVec pos; } BoltPoint;
typedef struct BoltParam { s16 max; s16 count; s32 step; f32 unk8; f32 length; f32 branchRate; } BoltParam;
typedef struct Bolt {
    s32 state;
    struct Bolt *self; struct Bolt *prev; struct Bolt *next;
    u8 *owner;
    struct Bolt *parent;
    BoltPoint *list; BoltPoint *listPrev; BoltPoint *points;
    f32 mtx[3][4];
    BoltParam param;
    f32 alpha; f32 fade;
} Bolt;

/* Random value between lo and hi. */
static inline f32 randRange_E4C50(f32 hi, f32 lo) {
    return lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
}

/* Random value between -range and range. */
static inline f32 randSpread_E4C50(f32 range) {
    return randRange_E4C50(range, -range);
}

/* Random value between hi * ratio and hi. */
static inline f32 randScaled_E4C50(f32 hi, f32 ratio) {
    return randRange_E4C50(hi, hi * ratio);
}

/* Random value from 0 up to 1. */
static inline f32 randf_E4C50(void) {
    return (f32)(s32)HSD_Rand() / 65536.0f;
}

static inline void vecAdd_E4C50(BoltVec *a, BoltVec *b, BoltVec *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vecScale_E4C50(BoltVec *in, BoltVec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline void vecNormalize_E4C50(BoltVec *in, BoltVec *out) {
    f32 len = PSVECMag(in);
    if (0.0f != len) {
        vecScale_E4C50(in, out, 1.0f / len);
    }
}

/* Move pt count points down the list; prev follows one behind. */
static inline void advancePoints_E4C50(BoltPoint **pt, BoltPoint **prev, int count) {
    for (; count > 0; count--) {
        *prev = *pt;
        *pt = (*pt)->next;
    }
}

/* Give an object (its pool link sits just before it) back to its pool. */
static inline void poolFree_E4C50(void **pool, void *obj) {
    void **ent = (void **)obj - 1;
    *ent = *pool;
    *pool = ent;
}

/* Random integer from lo up to hi. */
static inline s32 randInt_E4768(s32 hi, s32 lo) {
    return lo + ((hi - lo) * (u16)HSD_Rand()) / 65536;
}

/* Take an object (its pool link sits just before it) from its pool. */
static inline void *poolAlloc_E4768(void **pool) {
    void **ent = *pool;
    if (ent == NULL) {
        return NULL;
    }
    *pool = *ent;
    return ent + 1;
}

static inline void vecSub_E4768(BoltVec *a, BoltVec *b, BoltVec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vecCopy_E4768(BoltVec *in, BoltVec *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Allocate the points of a bolt; a bolt needs at least two. */
static inline BOOL allocPoints_E4768(Bolt *bolt) {
    extern void **lbl_801FF854;
    BoltPoint *pt;
    s32 i;
    for (i = 0; i < bolt->param.max; i++) {
        pt = poolAlloc_E4768(lbl_801FF854);
        if (pt == NULL) {
            bolt->param.max = i;
            break;
        }
        bolt->points->prev = pt;
        pt->self = pt;
        pt->prev = (BoltPoint *)&bolt->list;
        pt->next = bolt->points;
        bolt->points = pt;
    }
    return i >= 2;
}

/* Unlink a bolt and all of its points and free them. */
static inline void releaseBolt_E4C50(void **bolt) {
    extern void **lbl_801FF850;
    extern void **lbl_801FF854;
    void **e;
    void **prev;
    void **next;
    void **n = (void **)bolt[8];
    while ((e = (void **)n[0]) != (void **)1) {
        prev = (void **)e[1];
        next = (void **)e[2];
        prev[2] = next;
        next[1] = prev;
        poolFree_E4C50(lbl_801FF854, e);
        n = (void **)n[2];
    }
    prev = (void **)bolt[2];
    next = (void **)bolt[3];
    prev[2] = next;
    next[1] = prev;
    poolFree_E4C50(lbl_801FF850, bolt);
}

E4388 *fn_800E4388(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, u32 arg4) {
    extern void fn_800E44B4(void);
    extern void fn_800E5254(void);
    extern void fn_800E5914(void);
    extern s32 lbl_801FF858;
    extern f32 lbl_80201500;
    extern s32 GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    s32 h;
    E4388 *p = (E4388 *)fn_80008064(0x10, (s32)fn_800E44B4, (AllocNode **)lbl_801FF858);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0xA074, 0xA, 0);
    GObj_SetupGXLink(h, (void *)fn_800E5254, 0x14, 0xFF);
    GObj_InitUserData((void *)h, 0x74, (void *)fn_800E5914, p);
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

s32 fn_800E44B4(u8 *p, u32 flags) {
    extern f32 lbl_80201504;
    extern f32 lbl_80201508;
    u8 *q;
    s32 i;
    f32 a;
    s16 v;
    s32 w;
    u32 k;
    if (flags != 0) {
        if (flags & 1) {
            HSD_GObjFree(*(void **)(p + 0x20));
            fn_800083D4();
            return 1;
        }
        if (flags & 0x800) {
            s32 *g = (s32 *)lbl_801A8D78;
            if (g[0x16] == 0x3E9) {
                HSD_GObjFree(*(void **)(p + 0x20));
                fn_800083D4();
                return 1;
            }
            if (g[0x15] == *(s16 *)(p + 0x28) && g[0x16] == *(s16 *)(p + 0x2A)) {
                *(s16 *)(p + 0x84) = 0;
                *(u32 *)p |= 0x800000;
                return 1;
            }
        }
        return 0;
    }
    if (lbl_801AA1F8[0] != 0) {
        return 0;
    }
    if (!(*(u32 *)p & 0x10000)) {
        *(u32 *)p |= 0x10000;
        if (!(*(u32 *)p & 0x80000)) {
            q = *(u8 **)(p + 0x40);
            *(f32 *)(p + 0x60) = *(f32 *)(q + 0xC);
            *(f32 *)(p + 0x64) = *(f32 *)(q + 0x1C);
            *(f32 *)(p + 0x68) = *(f32 *)(q + 0x2C);
            *(f32 *)(p + 0x60) = *(f32 *)(p + 0x60) + *(f32 *)(p + 0x48);
            *(f32 *)(p + 0x64) = *(f32 *)(p + 0x64) + *(f32 *)(p + 0x4C);
            *(f32 *)(p + 0x68) = *(f32 *)(p + 0x68) + *(f32 *)(p + 0x50);
        }
        if (*(u32 *)p & 0x400000) {
            a = lbl_80201504;
            *(f32 *)(p + 0x6C) = a;
            *(f32 *)(p + 0x70) = lbl_80201508;
            *(f32 *)(p + 0x74) = a;
        } else {
            PSMTXMultVecSR(*(void **)(p + 0x44), p + 0x54, p + 0x6C);
        }
    }
    if (!(*(u32 *)p & 0x800000)) {
        if (*(u32 *)p & 0x20000) {
            q = *(u8 **)(p + 0x40);
            *(f32 *)(p + 0x60) = *(f32 *)(q + 0xC);
            *(f32 *)(p + 0x64) = *(f32 *)(q + 0x1C);
            *(f32 *)(p + 0x68) = *(f32 *)(q + 0x2C);
            *(f32 *)(p + 0x60) = *(f32 *)(p + 0x60) + *(f32 *)(p + 0x48);
            *(f32 *)(p + 0x64) = *(f32 *)(p + 0x64) + *(f32 *)(p + 0x4C);
            *(f32 *)(p + 0x68) = *(f32 *)(p + 0x68) + *(f32 *)(p + 0x50);
        }
        if (*(u32 *)p & 0x100000) {
            PSMTXMultVecSR(*(void **)(p + 0x44), p + 0x54, p + 0x6C);
        }
        while (*(s16 *)(p + 0x84) != 0 && (v = *(s16 *)(p + 0x88) - 1, *(s16 *)(p + 0x88) = v, v < 0)) {
            *(s16 *)(p + 0x88) = *(s16 *)(p + 0x86);
            for (i = 0; i < *(s16 *)(p + 0x8C); i++) {
                fn_800E4768(p, 0, p + 0x2C);
            }
            if ((w = *(s16 *)(p + 0x84)) > 0) {
                v = w - 1;
                *(s16 *)(p + 0x84) = v;
                if (v <= 0) {
                    break;
                }
            }
        }
    }
    q = *(u8 **)(p + 0xC);
    i = 0;
    while ((k = *(u32 *)q) != 1) {
        fn_800E4C50((s32 *)k);
        q = *(u8 **)(q + 8);
        i++;
    }
    if (*(s16 *)(p + 0x84) == 0 && i == 0) {
        HSD_GObjFree(*(void **)(p + 0x20));
    }
    return 0;
}

void *fn_800E4768(void *p0, void *p1, void *p2) {
    extern s32 HSD_Rand();
    extern void fn_800C540C(f32 *, s32, s32);
    extern void fn_801038DC(void *, f32 *, f32 *);
    extern void fn_800C56D0();
    extern void fn_800E4BEC(void *);
    extern s32 **lbl_801FF850;
    extern s32 **lbl_801FF854;
    extern f32 lbl_80201508;
    extern f32 lbl_8020150C;
    extern f32 lbl_80201510;
    extern f32 lbl_80201514;
    u8 *arg0 = p0;
    u8 *arg1 = p1;
    u8 *arg2 = p2;
    s32 *a;
    u8 *obj;
    s32 *ent;
    s32 i;
    s32 *c30;
    s32 *c5;
    f32 v[4];
    s32 t;
    s32 *a3;

    a = *lbl_801FF850;
    if (a == 0) {
        obj = 0;
    } else {
        *lbl_801FF850 = (s32 *)*a;
        obj = (u8 *)(a + 1);
    }
    if (obj == 0) {
        return 0;
    }
    memset(obj, 0, 0x70);
    (*(s32 ***)(arg0 + 0xC))[1] = (s32 *)(obj + 4);
    *(void **)(obj + 4) = obj;
    *(void **)(obj + 8) = arg0 + 4;
    *(void **)(obj + 0xC) = *(void **)(arg0 + 0xC);
    *(void **)(arg0 + 0xC) = obj + 4;
    *(s32 *)obj = 0;
    *(void **)(obj + 0x10) = arg0;
    *(void **)(obj + 0x14) = arg1;
    *(f32 *)(obj + 0x68) = lbl_80201508;
    *(s32 *)(obj + 0x18) = 1;
    *(void **)(obj + 0x1C) = obj + 0x18;
    *(void **)(obj + 0x20) = obj + 0x18;
    if (arg1 == 0) {
        s32 h = *(s16 *)arg2;
        s32 lo = h / 2;
        t = lo + ((h - lo) * (u16)HSD_Rand()) / 65536;
        if (t < 2) {
            t = 2;
        }
        *(s16 *)(obj + 0x54) = t;
        *(s32 *)(obj + 0x58) = *(s32 *)(arg2 + 4);
        *(f32 *)(obj + 0x5C) = *(f32 *)(arg2 + 8);
        *(f32 *)(obj + 0x60) = *(f32 *)(arg2 + 0xC);
        *(f32 *)(obj + 0x64) = *(f32 *)(arg2 + 0x10);
        i = 0;
        while (i < *(s16 *)(obj + 0x54)) {
            s32 **hd = (s32 **)lbl_801FF854;
            s32 *x = *hd;
            if (x == 0) {
                ent = 0;
            } else {
                *hd = (s32 *)*x;
                ent = x + 1;
            }
            if (ent == 0) {
                *(s16 *)(obj + 0x54) = i;
                break;
            }
            i++;
            (*(s32 ***)(obj + 0x20))[1] = ent;
            ent[0] = (s32)ent;
            ent[1] = (s32)(obj + 0x18);
            ent[2] = *(s32 *)(obj + 0x20);
            *(s32 **)(obj + 0x20) = ent;
        }
        if (i < 2) {
            fn_800E4BEC(obj);
            return 0;
        }
        c5 = **(s32 ***)(obj + 0x20);
        ((f32 *)c5)[3] = *(f32 *)(arg0 + 0x60);
        ((f32 *)c5)[4] = *(f32 *)(arg0 + 0x64);
        ((f32 *)c5)[5] = *(f32 *)(arg0 + 0x68);
        *(s16 *)(obj + 0x56) = 1;
        fn_800C56D0(obj + 0x24, arg0 + 0x6C, c5);
        {
            s32 ang = (HSD_Rand() << 16) / 65536;
            s32 lo = *(s32 *)(arg0 + 0x78);
            fn_800C540C(v, lo + ((*(s32 *)(arg0 + 0x7C) - lo) * (u16)HSD_Rand()) / 65536, ang);
        }
        fn_801038DC(obj + 0x24, v, v);
        fn_800C56D0(obj + 0x24, v);
    } else {
        s32 h = *(s16 *)arg2;
        s32 lo = h / 4;
        f32 f30, f31;
        t = lo + ((h / 2 - lo) * (u16)HSD_Rand()) / 65536;
        if (t < 2) {
            t = 2;
        }
        *(s16 *)(obj + 0x54) = t;
        *(s32 *)(obj + 0x58) = *(s32 *)(arg2 + 4);
        f31 = *(f32 *)(arg2 + 8);
        f30 = f31 * lbl_8020150C;
        *(f32 *)(obj + 0x5C) = f30 + ((f31 - f30) * (f32)HSD_Rand()) / lbl_80201510;
        f30 = *(f32 *)(arg2 + 0xC);
        f31 = f30 * lbl_8020150C;
        *(f32 *)(obj + 0x60) = f31 + ((f30 - f31) * (f32)HSD_Rand()) / lbl_80201510;
        *(f32 *)(obj + 0x64) = lbl_80201514 * *(f32 *)(arg2 + 0x10);
        i = 0;
        while (i < *(s16 *)(obj + 0x54)) {
            s32 **hd = (s32 **)lbl_801FF854;
            s32 *x = *hd;
            if (x == 0) {
                ent = 0;
            } else {
                *hd = (s32 *)*x;
                ent = x + 1;
            }
            if (ent == 0) {
                *(s16 *)(obj + 0x54) = i;
                break;
            }
            i++;
            (*(s32 ***)(obj + 0x20))[1] = ent;
            ent[0] = (s32)ent;
            ent[1] = (s32)(obj + 0x18);
            ent[2] = *(s32 *)(obj + 0x20);
            *(s32 **)(obj + 0x20) = ent;
        }
        if (i < 2) {
            fn_800E4BEC(obj);
            return 0;
        }
        a3 = *(s32 **)(arg1 + 0x20);
        for (t = *(s16 *)(arg2 + 2) - 1; t > 0; t--) {
            c30 = a3;
            a3 = (s32 *)a3[2];
        }
        {
            s32 *src = (s32 *)*a3;
            s32 *dst = **(s32 ***)(obj + 0x20);
            ((f32 *)dst)[3] = ((f32 *)src)[3];
            ((f32 *)dst)[4] = ((f32 *)src)[4];
            ((f32 *)dst)[5] = ((f32 *)src)[5];
            *(s16 *)(obj + 0x56) = 1;
            v[0] = ((f32 *)dst)[3] - ((f32 *)c30)[3];
            v[1] = ((f32 *)dst)[4] - ((f32 *)c30)[4];
            v[2] = ((f32 *)dst)[5] - ((f32 *)c30)[5];
            fn_800C56D0(obj + 0x24, v);
        }
    }
    return obj;
}

void fn_800E4BEC(void *arg0) {
    extern void **lbl_801FF850;
    extern void **lbl_801FF854;
    void **e;
    void **prev;
    void **ent;
    void **next;
    void **h;
    void **n;
    n = ((void ***)arg0)[8];
    while ((e = (void **)n[0]) != (void **)1) {
        prev = (void **)e[1];
        next = (void **)e[2];
        ent = e - 1;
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

void fn_800E4C50(Bolt *bolt) {
    extern void PSMTXMultVecSR(void *, void *, void *);
    BoltPoint *pt;
    BoltPoint *prev;
    u8 *owner = bolt->owner;
    BoltParam *param = &bolt->param;
    int i, n;
    BoltVec dir;
    BoltVec v;
    f32 ang, range;

    switch (bolt->state) {
    case 0:
        bolt->state = 1;
    case 1:
        pt = bolt->points;
        for (i = param->count; i > 0; i--) {
            prev = pt;
            pt = pt->next;
        }
        n = (param->step - 1) * (u16)HSD_Rand() / 65536;
        n++;
        for (i = 0; i < n; i++) {
            range = *(f32 *)(owner + 0x80);
            ang = randRange_E4C50(range, -range);
            fn_800C540C(&dir.x, (s32)(182.04444f * ang), (s32)(182.04444f * randRange_E4C50(180.0f, -180.0f)));
            PSMTXMultVecSR(bolt->mtx, &dir, &v);
            vecNormalize_E4C50(&v, &dir);
            vecScale_E4C50(&dir, &v, randScaled_E4C50(param->length, 0.5f));
            vecAdd_E4C50(&prev->self->pos, &v, &pt->self->pos);
            if (randf_E4C50() < param->branchRate) {
                fn_800E4768(owner, bolt, param);
            }
            if (++param->count >= param->max) {
                bolt->state = 0xF0;
                bolt->fade = bolt->alpha / (f32)*(s16 *)(owner + 0x8A);
                return;
            }
            prev = pt;
            pt = pt->next;
        }
        break;
    case 0xF0:
        bolt->alpha -= bolt->fade;
        if (bolt->alpha <= 0.0f) {
            releaseBolt_E4C50((void **)bolt);
        }
        break;
    }
}

void fn_800E5020(s32 arg0) {
    extern s32 lbl_801FEED0;
    extern s32 lbl_801FEED4;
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
    sp10 = lbl_801FEED0;
    GXSetChanAmbColor(4, &sp10);
    spC = lbl_801FEED4;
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

extern void fn_800E5020(s32);
extern void fn_800E53D0();
extern f32 lbl_80201504;
extern f32 lbl_80201508;
void fn_800E5254(u8 *arg0, u32 arg1) {
    f32 v[3];
    u8 *p = *(u8 **)(arg0 + 0x2c);
    u8 *g = (u8 *)HSD_CObjGetCurrent();
    if (arg1 == 2) {
        f32 *a, *b;
        u8 *n;
        fn_800C9F8C(*(s32 *)(*(u8 **)(p + 0x10) + 4), *(s32 *)(p + 0x14), 0, 0);
        fn_800E5020(*(s32 *)p);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 4);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
        a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = PSVECMag(v);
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
        HSD_StateInvalidate(-1);
    }
}

extern f32 lbl_80201530;
extern f32 lbl_80201534;
extern f32 lbl_80201538;
extern f32 lbl_8020153C;
void fn_800E53D0(u8 *self, f32 *dir) {
    struct { f32 d[3], n[3], c[3], a[3]; } v;
    f32 pad[4];
    f32 t0, tex, w, t1;
    f32 zero, one, half, scale;
    s32 k, i;
    s8 alpha;
    Node_E53D0 *prev, *cur;
    Pt_E53D0 *p, *p2;
    f32 *py, *pz;
    u8 *obj = *(u8 **)(self + 0x10);
    u8 *info = self + 0x54;

    if (*(s16 *)(self + 0x56) < 2) return;
    w = lbl_80201530 * *(f32 *)(info + 8);
    alpha = (s8)(lbl_80201534 * *(f32 *)(self + 0x68));
    GXBegin(0x98, 0, (u16)(*(s16 *)(info + 2) * 2));
    prev = *(Node_E53D0 **)(self + 0x20);
    k = 0;
    i = 0;
    cur = prev->next;
    half = lbl_80201538;
    zero = lbl_80201504;
    one = lbl_80201508;
    scale = lbl_8020153C;
    while (i < *(s16 *)(info + 2) - 1) {
        f32 q;
        p = prev->p;
        py = &p->y;
        pz = &p->z;
        p2 = cur->p;
        v.d[0] = p2->x - p->x;
        v.d[1] = p2->y - *py;
        v.d[2] = p2->z - *pz;
        q = PSVECMag(v.d);
        if (q != zero) {
            q = one / q;
            v.n[0] = v.d[0] * q;
            v.n[1] = v.d[1] * q;
            v.n[2] = v.d[2] * q;
        }
        v.c[0] = v.n[1] * dir[2] - v.n[2] * dir[1];
        v.c[1] = v.n[2] * dir[0] - v.n[0] * dir[2];
        v.c[2] = v.n[0] * dir[1] - v.n[1] * dir[0];
        q = PSVECMag(v.c);
        if (q != zero) {
            q = one / q;
            v.a[0] = v.c[0] * q;
            v.a[1] = v.c[1] * q;
            v.a[2] = v.c[2] * q;
        }
        t1 = *(f32 *)(info + 8);
        v.c[0] = v.a[0] * t1;
        v.c[1] = v.a[1] * t1;
        v.c[2] = v.a[2] * t1;
        t1 = -*(f32 *)(info + 8);
        v.n[0] = v.a[0] * t1;
        v.n[1] = v.a[1] * t1;
        v.n[2] = v.a[2] * t1;
        v.c[0] += p->x;
        v.c[1] += *py;
        v.c[2] += *pz;
        v.n[0] += p->x;
        v.n[1] += *py;
        v.n[2] += *pz;
        if ((k++ & 1) == 0) {
            t0 = *(f32 *)(obj + 0x18);
            tex = half * (half * (PSVECMag(v.d) / w));
            if (tex < zero) tex = zero;
            else if (tex > half) tex = half;
            tex = t0 + tex;
        }
        prev = cur;
        i++;
        FIFO_S16 = (s16)(scale * v.c[0]);
        FIFO_S16 = (s16)(scale * v.c[1]);
        FIFO_S16 = (s16)(scale * v.c[2]);
        W8_(0); W8_(0); W8_(0); W8_(alpha);
        W32_(t0);
        W32_(zero);
        FIFO_S16 = (s16)(scale * v.n[0]);
        FIFO_S16 = (s16)(scale * v.n[1]);
        FIFO_S16 = (s16)(scale * v.n[2]);
        W8_(0); W8_(0); W8_(0); W8_(alpha);
        W32_(t0);
        t0 = tex - t0;
        W32_(one);
        tex = tex - t0;
        cur = cur->next;
        t0 = t0 + tex;
    }
    p = prev->p;
    v.c[0] = v.a[0] * *(f32 *)(info + 8);
    v.c[1] = v.a[1] * *(f32 *)(info + 8);
    v.c[2] = v.a[2] * *(f32 *)(info + 8);
    t1 = -*(f32 *)(info + 8);
    v.n[0] = v.a[0] * t1;
    v.n[1] = v.a[1] * t1;
    v.n[2] = v.a[2] * t1;
    v.c[0] += p->x;
    v.c[1] += p->y;
    v.c[2] += p->z;
    v.n[0] += p->x;
    v.n[1] += p->y;
    v.n[2] += p->z;
    FIFO_S16 = (s16)(lbl_8020153C * v.c[0]);
    FIFO_S16 = (s16)(lbl_8020153C * v.c[1]);
    FIFO_S16 = (s16)(lbl_8020153C * v.c[2]);
    W8_(0); W8_(0); W8_(0); W8_(0);
    W32_(t0);
    W32_(lbl_80201504);
    FIFO_S16 = (s16)(lbl_8020153C * v.n[0]);
    FIFO_S16 = (s16)(lbl_8020153C * v.n[1]);
    FIFO_S16 = (s16)(lbl_8020153C * v.n[2]);
    W8_(0); W8_(0); W8_(0); W8_(0);
    W32_(t0);
    W32_(lbl_80201508);
}

void fn_800E5914(void **arg0) {
    extern void **lbl_801FF850;
    extern void **lbl_801FF854;
    void fn_800085D0(void);
    void **h;
    void **e;
    void **q;
    void **n;
    arg0 = (void **)arg0[3];
    while ((n = (void **)arg0[0]) != (void **)1) {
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
        arg0 = (void **)arg0[2];
    }
    fn_800085D0();
}

extern s32 fn_800E5B4C(E5B4C_Obj *, u32);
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
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fn_800E6C6C, 0x14, 0xFF);
    GObj_InitUserData((void *)h, 0xA, (void *)fn_800E79A4, p);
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
        void *m;
        if (t == NULL) {
            n = NULL;
        } else {
            n = (E59AC_Node *)(t + 1);
            *l = (s32 *)*t;
        }
        m = n;
        if (m != NULL) {
            memset(m, 0, 0x44);
            i++;
            p->unk10->unk4 = (E59AC_Node *)&n->unk4;
            n->unk4 = (E59AC_Node *)n;
            n->unk8 = head;
            n->unkC = p->unk10;
            p->unk10 = (E59AC_Node *)&n->unk4;
            p->unk46++;
        } else {
            break;
        }
    }
    if (p->unk46 == 0) {
        fn_800085D0(p);
        return NULL;
    }
    return p;
}

s32 fn_800E5B4C(E5B4C_Obj *this, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA1F8[];
    extern void fn_800083D4(void);
    extern void fn_800E5F70(void *);
    extern void fn_800E61FC(void *, void *);
    extern u32 HSD_Rand();
    extern void HSD_GObjFree(void *);
    extern void *memset(void *, int, unsigned long);
    s32 i;
    if (arg1 != 0) {
        if (arg1 & 1) {
            this->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            E5B4C_G *g = (E5B4C_G *)lbl_801A8D78;
            if ((s32)g->u58 == 0x3E9) {
                this->state = 0xF1;
                fn_800083D4();
                return 1;
            }
            if (g->i54 == this->i1C && g->u58 == this->u6c) {
                this->state = 2;
                fn_800083D4();
                return 1;
            }
        }
        return 0;
    }
    switch (this->state) {
    case 1:
    case 2:
    case 0xF0:
        if (lbl_801AA1F8[0] != 0) {
            return 0;
        }
        if (!(this->flags & 4) && this->u20 != this->o18->v108) {
            this->state = 0xF0;
        }
    }
    switch (this->state) {
    case 0: {
        E5B4C_It *it;
        E5B4C_Node *n;
        fn_800E5F70(this);
        for (n = this->list; (it = n->it) != (E5B4C_It *)1; n = n->next) {
            f32 max, min;
            if (this->flags & 0x10000) {
                it->a = 0;
            }
            max = this->f50;
            min = max / 2.0f;
            it->f14 = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        this->state = 1;
        break;
    }
    case 1: {
        E5B4C_It *it;
        E5B4C_Node *n;
        memset(this->buf, 0, this->n44 * 4);
        if (this->flags & 0x10000) {
            if (++this->s66 > this->s64) {
                /* Restart the first idle segment. */
                E5B4C_It *idle;
                E5B4C_Node *node;
                for (node = this->list; (idle = node->it) != (E5B4C_It *)1; node = node->next) {
                    if (idle->a == 0) {
                        f32 max, min;
                        this->s66 = 0;
                        idle->a = 1;
                        idle->b = 0;
                        max = this->f50;
                        min = max / 2.0f;
                        idle->f14 = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
                        idle->f18 = 0.0f;
                        idle->i1C = 0;
                        idle->f2C = 0.0f;
                        idle->f30 = 1.0f;
                        idle->s3E = 1;
                        idle->s40 = 0;
                        *idle->p38 = 0;
                        *idle->p20 = 0.0f;
                        *idle->p28 = 0.0f;
                        *idle->p24 = -180.0f + (360.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
                        break;
                    }
                }
            }
        }
        i = 0;
        for (n = this->list; (it = n->it) != (E5B4C_It *)1; n = n->next) {
            if (it->a != 0) {
                fn_800E61FC(this, it);
                i++;
            }
        }
        if (!(this->flags & 0x10000)) {
            if (i == 0) {
                this->state = 0xF0;
            }
        } else if (this->u68 != 0) {
            if (--this->u68 == 0) {
                this->state = 2;
            }
        }
        break;
    }
    case 2: {
        E5B4C_It *it;
        E5B4C_Node *n;
        for (i = 0; i < this->n44; i++) {
            this->buf[i] = 0.0f;
        }
        i = 0;
        for (n = this->list; (it = n->it) != (E5B4C_It *)1; n = n->next) {
            if (it->a != 0) {
                fn_800E61FC(this, it);
                i++;
            }
        }
        if (i != 0) {
            break;
        }
        this->state = 0xF0;
    }
        /* fallthrough */
    case 0xF0:
        this->state = 0xF1;
        /* fallthrough */
    case 0xF1:
        HSD_GObjFree((void *)this->i14);
        break;
    }
    return 0;
}

extern f32 lbl_8019B4CC[];
extern f32 lbl_8019B514[];
extern f32 lbl_8019B754[];
extern f32 lbl_80201510;
void fn_800E5F70(E5Owner *arg0) {
    extern s32 fn_800C5B7C(s32, u32);
    extern s32 HSD_Rand();
    extern void *fn_80007870(void *, s32);
    s16 *sp;
    s32 h;
    s32 off;
    f32 scale;
    u32 v;
    E5Src *s;
    E5Node *n;
    E5List *it;
    u8 *p;
    s32 sz;
    s32 pad[20];

    sz = arg0->f44 * 4 + (arg0->f44 * 4 + arg0->f44 * 4 + arg0->f48 * (arg0->f46 * 4) + arg0->f48 * (arg0->f46 * 4) + arg0->f48 * (arg0->f46 * 4) + arg0->f48 * (arg0->f46 * 2));
    p = (u8 *)fn_80007870(lbl_801A8760, sz);
    memset(p, 0, sz);
    arg0->f34 = p;
    arg0->f38 = p;
    arg0->f3C = p + arg0->f44 * 4;
    arg0->f40 = arg0->f3C + arg0->f44 * 4;
    p = arg0->f40 + arg0->f44 * 4;
    for (it = arg0->list; (n = it->node) != (E5Node *)1; it = it->next) {
        n->f0 = 1;
        n->f2 = 0;
        n->f10 = arg0;
        n->f20 = (f32 *)p;
        n->f24 = (f32 *)(p + arg0->f48 * 4);
        n->f28 = (u8 *)n->f24 + arg0->f48 * 4;
        n->f38 = (u8 *)n->f28 + arg0->f48 * 4;
        p = (u8 *)n->f38 + arg0->f48 * 2;
        n->f24[0] = -180.0f + 360.0f * (f32)(s32)HSD_Rand() / 65536.0f;
        n->f30 = 1.0f;
        n->f3C = arg0->f48;
        n->f3E = 1;
    }
    s = arg0->src;
    if (s->f818 & 1) {
        v = s->f48;
        scale = lbl_8019B4CC[s->f18];
    } else if (s->f818 & 6) {
        v = s->f78;
        scale = lbl_8019B514[s->f18];
    } else {
        if (s->fD8 != 0) {
            v = s->fD8;
        } else {
            v = s->f78;
        }
        scale = lbl_8019B514[s->f18];
    }
    arg0->f20 = v;
    off = 0;
    h = arg0->src->f10C;
    sp = arg0->f4C + 1;
    while (*sp > 0) {
        *(s32 *)(arg0->f38 + off) = fn_800C5B7C(h, v);
        *(f32 *)(arg0->f3C + off) = scale * lbl_8019B754[*sp];
        sp++;
        off += 4;
    }
}

void fn_800E61FC(FxSegA *a, FxSegB *b) {
    f32 d, lim, t, rem, sum, x, y, len, acc;
    s32 cur;
    switch (b->unk2) {
    case 0:
        b->unk2 = 1;
    case 1:
        len = segLen_E61FC(a, b->unk1C);
        d = (len > b->unk18) ? len - b->unk18 : lbl_80201504;
        if (a->flags & 0x40000) {
            t = b->unk14;
        } else {
            f32 f = b->unk14;
            f32 g = f * lbl_8020152C;
            t = g + ((f - g) * (f32)(s32)HSD_Rand()) / lbl_80201510;
        }
        sum = t;
        while (t > d) {
            if (b->unk1C == a->count - 2) {
                b->unk2 = 2;
                b->unk18 = segLen_E61FC(a, b->unk1C);
                break;
            }
            b->unk18 = lbl_80201504;
            t -= d;
            b->unk1C = b->unk1C + 1;
            d = segLen_E61FC(a, b->unk1C);
        }
        if (b->unk2 == 1) b->unk18 = b->unk18 + t;
        acc = sum + b->unk2C;
        if (a->flags & 0x40000) {
            lim = a->unk58;
        } else {
            f32 f = a->unk58;
            f32 g = f * lbl_8020152C;
            lim = g + ((f - g) * (f32)(s32)HSD_Rand()) / lbl_80201510;
        }
        rem = lim;
        {
        f32 zero = lbl_80201504;
        f32 half = lbl_8020152C;
        f32 k510 = lbl_80201510;
        f32 k540 = lbl_80201540;
        while (acc > lim) {
            s16 n = b->unk38[b->unk40];
            f32 off = b->unk20[b->unk40];
            f32 l2 = segLen_E61FC(a, n);
            f32 target = off + lim;
            f32 s;
            if (target > l2) {
                s = l2;
                do {
                    n++;
                    rem = s;
                    if (n > a->count - 2) {
                        lim = acc;
                        n = a->count - 2;
                        rem = target - s;
                        break;
                    }
                    s += segLen_E61FC(a, n);
                } while (target > s);
                rem = target - rem;
            } else {
                rem = target;
            }
            if (b->unk3E < b->unk3C) b->unk3E = b->unk3E + 1;
            b->unk40 = (b->unk40 + 1) % b->unk3C;
            cur = b->unk40;
            b->unk38[cur] = n;
            x = segLen_E61FC(a, n);
            if (x < k540) {
                b->unk20[cur] = k540;
                b->unk28[cur] = a->unk3C[n];
            } else {
                f32 *p = &a->unk3C[n];
                b->unk20[cur] = rem;
                b->unk28[cur] = (b->unk20[cur] / x) * (p[1] - p[0]) + p[0];
            }
            if (a->flags & 0x40000) {
                b->unk24[cur] = (f32)((f64)lbl_8020153C * (lbl_80201548 + lbl_80201548 / (f64)b->unk28[cur]) * (lbl_80201550 + lbl_80201550 / (f64)lim)) + b->unk24[b->unk40];
            } else {
                f32 f = a->unk5C;
                f32 g = f * half;
                b->unk28[cur] += -g + ((f + g) * (f32)(s32)HSD_Rand()) / k510;
                y = (f32)(lbl_80201548 + lbl_80201558 / (f64)b->unk28[cur]);
                b->unk24[cur] = b->unk24[b->unk40] + (-y + ((y + y) * (f32)(s32)HSD_Rand()) / k510);
            }
            acc -= lim;
        }
        }
        b->unk2C = acc;
        return;
    case 2:
        b->unk2 = 0xF0;
        b->unk34 = b->unk30 / (f32)a->unk4A;
    case 0xF0:
        b->unk30 = b->unk30 - b->unk34;
        if (b->unk30 < lbl_80201504) {
            b->unk2 = 0xF1;
            b->unk0 = 0;
        }
        return;
    case 0xF1:
        b->unk0 = 0;
        break;
    }
}

extern s32 lbl_801FEED8;
extern s32 lbl_801FEEDC;
void fn_800E6AA0(void) {
    s32 sp14[12];
    s32 sp10;
    s32 spC;
    s32 sp8;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    sp10 = lbl_801FEED8;
    GXSetChanAmbColor(4, &sp10);
    spC = lbl_801FEEDC;
    GXSetChanMatColor(0, &spC);
    GXSetZMode(1, 1, 0);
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

void fn_800E6C6C(u8 *arg0, u32 arg1) {
    extern s32 HSD_CObjGetCurrent();
    extern f32 PSVECMag(void *);
    extern void GXSetVtxDesc(s32, s32);
    extern void GXClearVtxDesc(void);
    extern void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    extern void HSD_StateInvalidate(s32);
    extern void fn_800C9F8C(s32, s32, s32, s32);
    extern void fn_800E6AA0(void *);
    extern void fn_800E6E2C(void *, void *);
    extern f32 lbl_80201504;
    extern f32 lbl_80201508;
    u8 *q;
    u8 *g;
    f32 v[3];
    if (arg1 == 2) {
        g = (u8 *)HSD_CObjGetCurrent();
        arg0 = *(u8 **)(arg0 + 0x2c);
        q = *(u8 **)(arg0 + 0x18);
        if (!(*(u32 *)(q + 0x128) & 2) && ((*(u32 *)arg0 & 0x20000) || *(u32 *)(arg0 + 0x20) == *(u32 *)(q + 0x108))) {
            f32 *a, *b;
            s16 *h;
            fn_800C9F8C(*(s32 *)(*(u8 **)(arg0 + 0x24) + 4), *(s32 *)(arg0 + 0x28), 0, 0);
            fn_800E6AA0(arg0);
            GXSetVtxDesc(0xD, 1);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 9, 1, 3, 4);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
            b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
            a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
            v[0] = a[0] - b[0];
            v[1] = a[1] - b[1];
            v[2] = a[2] - b[2];
            {
                f32 len = PSVECMag(v);
                if (lbl_80201504 != len) {
                    f32 inv = lbl_80201508 / len;
                    v[0] *= inv;
                    v[1] *= inv;
                    v[2] *= inv;
                }
            }
            h = *(s16 **)(arg0 + 0x10);
            while ((u32)h != 1) {
                if (*h != 0) {
                    fn_800E6E2C(h, v);
                }
                arg0 = *(u8 **)(arg0 + 8);
                h = *(s16 **)arg0;
            }
            HSD_StateInvalidate(-1);
        }
    }
}

void fn_800E6E2C(void *arg0, void *arg1) {
}

void fn_800E79A4(void *a) {
    extern s32 **lbl_801FF84C;
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    void fn_800085D0(void *);
    u8 *arg0 = a;
    s32 **node = *(s32 ***)(arg0 + 0x10);
    while (*node != (s32 *)1) {
        s32 *p = *node;
        s32 **l = lbl_801FF84C;
        *--p = (s32)*l;
        *l = p;
        node = (s32 **)node[2];
    }
    if (*(u32 *)(arg0 + 0x34) != 0) {
        fn_800077F8(lbl_801A8760, *(u32 *)(arg0 + 0x34));
    }
    fn_800085D0(arg0);
}
