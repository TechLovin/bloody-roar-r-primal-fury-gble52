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

static inline void Trail_VecSub(Vec_E1D48 *a, Vec_E1D48 *b, Vec_E1D48 *o) {
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Trail_VecAdd(Vec_E1D48 *a, Vec_E1D48 *b, Vec_E1D48 *o) {
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static inline void Trail_VecCross(Vec_E1D48 *a, Vec_E1D48 *b, Vec_E1D48 *o) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

void vec2Lerp(Vec_E1D48 *out, Vec_E1D48 *a, Vec_E1D48 *b, f32 t);


static inline f32 Trail_VecDot(Vec_E1D48 *a, Vec_E1D48 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Trail_VecCopy(Vec_E1D48 *a, Vec_E1D48 *o) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void Trail_VecSet(Vec_E1D48 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void Trail_MtxGetTranslate(f32 (*mtx)[4], Vec_E1D48 *o) {
    o->x = mtx[0][3];
    o->y = mtx[1][3];
    o->z = mtx[2][3];
}

static inline void Trail_VecScale(Vec_E1D48 *v, Vec_E1D48 *o, f32 s) {
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}

static inline void fxTrailDrawTip_norm(f32 *v, f32 *o) {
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
    s32 mtx;
    f32 pos[3];
    f32 curX, curY, curZ;
    f32 prevX, prevY, prevZ;
    f32 *points;
    s16 count;
    s16 head;
} E10D8Item;
typedef struct E10D8Node {
    E10D8Item *item;
    s32 pad4;
    struct E10D8Node *next;
} E10D8Node;
typedef struct E10D8Owner {
    char pad[0x108];
    u32 model;
    char pad2[0x120 - 0x10C];
    u32 actionFlags;
} E10D8Owner;
typedef struct E10D8Obj {
    u32 flags;
    s32 state;
    char pad8[8];
    E10D8Node *list;
    char pad14[0x10];
    E10D8Owner *owner;
    s32 targetNo;
    u32 ownerModel;
    s32 gobj;
    char pad34[8];
    s16 delay;
    s16 life;
    u32 stopMsg;
    s32 fadeTime;
    f32 alpha;
} E10D8Obj;
typedef struct DB918Obj {
    u32 flags; s32 state; struct { char pad[0x108]; u32 f108; char pad2[0x14]; u32 f120; } *owner; u32 ownerModel;
    s32 gobj; f32 cur[3]; f32 prev[3]; char pad2C[8]; s32 mtx; char pos[0x20];
    s16 head; s16 pad5A; s16 delay; s16 life; s32 *stop; char pad64[0xC]; f32 alpha; s32 fadeTime;
} DB918Obj;
typedef struct { char pad[0x54]; s32 msgTarget; s32 msg; } DB918Glob;
typedef struct D67CElem { char pad0[4]; s32 mtx; f32 pos[3]; f32 cur[3]; f32 prev[3]; char pad2C[8]; } D67CElem;
typedef struct D67CObj {
    u32 flags; s32 state; struct { char pad[0x14]; s32 f14; char pad18[0xF0]; u32 f108; char pad10C[0x14]; u32 f120; } *owner; u32 ownerModel;
    s32 gobj; D67CElem *items; s16 count; s16 maxPoints; s16 pointCount; s16 head; s16 steps; s16 pad22; s16 delay; s16 life; u32 stopMsg; char pad2C[4]; f32 alpha; s32 fadeTime;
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
typedef struct E2434Ref { u8 pad0[0x108]; u32 model; u8 pad10C[0x120-0x10C]; u32 actionFlags; } E2434Ref;
typedef struct E2434Out { u8 pad0[8]; f32 x; f32 y; f32 z; } E2434Out;
typedef struct E2434Flag { u8 pad[0x14]; s16 f14; } E2434Flag;
typedef struct E2434Glob { char pad[0x54]; s32 msgTarget; s32 msg; } E2434Glob;
typedef struct E2434Obj {
    u32 flags;
    s32 state;
    E2434Ref *ref;
    s32 targetNo;
    u32 ownerModel;
    void *mtx;
    f32 pos[3];
    f32 x, y, z;
    f32 x0, y0, z0;
    f32 x1, y1, z1;
    u8 pad48[0xE];
    s16 delay;
    s16 life;
    s16 stopMsg;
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
    s32 mtx;
    char pos[0xC];
    f32 curX;
    f32 curY;
    f32 curZ;
    f32 prevX;
    f32 prevY;
    f32 prevZ;
} E007CItem;
typedef struct E007CRef {
    char pad[0x108];
    u32 model;
} E007CRef;
typedef struct E007CObj {
    u32 flags;
    s32 state;
    char pad8[8];
    E007CNode *list;
    char pad14[4];
    E007CRef *owner;
    s32 targetNo;
    u32 ownerModel;
    s32 gobj;
    char pad28[8];
    s16 delay;
    s16 life;
    u32 stopMsg;
    s32 fadeTime;
    f32 alpha;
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
static inline int Pool_NodesSize(int count) {
    return count * sizeof(PoolNode);
}

static inline PoolNode *Pool_List(PoolHead *h) {
    return (PoolNode *)&h->a8;
}

static inline void Pool_InitList(PoolHead *h) {
    PoolNode *list = Pool_List(h);
    h->a8 = 1;
    h->aC = list;
    h->a10 = list;
}

static inline void Pool_AddNode(PoolHead *h, PoolNode *n) {
    PoolNode *list = Pool_List(h);
    h->a10->prev = n;
    n->next = n;
    n->prev = list;
    n->link = h->a10;
    h->a10 = n;
}

typedef struct E0 {
    u32 flags; s32 state; s32 unk8; struct E1 *unkC; struct E1 *unk10;
    s32 unk14; s32 *owner; s32 targetNo; s32 ownerModel; s32 gobj; void *items;
    s16 max; s16 steps; s32 pad30[2]; s32 fadeTime; f32 alpha;
} E0;
typedef struct E1 {
    struct E1 *self; void *unk4; struct E1 *unk8; E0 *effect; s32 pad[10]; void *points;
} E1;
typedef struct Fn800DD4D4Item {
    struct Fn800DD4D4Obj *owner;
    u8 pad4[0x28];
    void *points;
    u8 pad30[4];
} Fn800DD4D4Item;
typedef struct Fn800DD4D4Obj {
    u32 flags;
    s32 state;
    void *parent;
    s32 ownerModel;
    s32 gobj;
    u8 *items;
    s16 count;
    s16 maxPoints;
    u8 pad1C[4];
    s16 steps;
    s16 unk22;
    u8 pad24[8];
    f32 unk2C;
    f32 alpha;
    s32 fadeTime;
} Fn800DD4D4Obj;
extern f32 lbl_80201478;
typedef struct E0F10_Node { struct E0F10_Node *self; s32 unk4; struct E0F10_Node *unk8; struct E0F10 *effect; u8 pad10[0x28]; struct E0F10_Node *points; u8 pad3C[4]; } E0F10_Node;
typedef struct E0F10 {
    u32 flags; s32 state; s32 unk8; s32 *unkC; E0F10_Node *unk10; s32 unk14; u8 pad18[0xC];
    u8 *owner; s32 targetNo; s32 ownerModel; s32 gobj; E0F10_Node *items; s16 max; s16 steps; u8 pad3C[8];
    s32 fadeTime; f32 alpha; u8 pad4C[4]; f32 segLength; f32 jitter;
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
    f32 pos[3]; f32 scale; s16 count; s16 head; f32 cur[3]; f32 tipCur[3]; f32 prev[3]; f32 tipPrev[3];
    struct V3 *buf0; struct V3 *buf1;
} F9A4_Seg;
typedef struct F9A4_Ctx {
    char pad0[4]; int state; F9A4_Obj8 *unk8; char padC[0x1c-0xc]; F9A4_Seg seg[3];
    s16 cnt; s16 max; s16 unk104; s16 delay; s32 life; void *stop; s32 stopFlag; s32 fadeTime; f32 alpha;
} F9A4_Ctx;
typedef struct F9A4_Arg { char pad[0x2c]; F9A4_Ctx *unk2C; } F9A4_Arg;
typedef union { u8 u8; u16 u16; s16 s16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;
extern f32 lbl_8020147C;
extern f32 lbl_802014C4;

#define F_(p, o) (*(f32 *)((u8 *)(p) + (o)))

#define W32_(v) (*(volatile f32 *)0xCC008000 = (v))

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifoF.f32 = s; GXWGFifoF.f32 = t;
}

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);
typedef struct { f32 x, y, z; } V3_DE148;
typedef struct { u8 pad[0x2c]; V3_DE148 *v; u8 r, g, b, a; } S_DE148;
typedef struct { u8 pad[0x14]; S_DE148 *e; s16 cnt; s16 mod; s16 n; s16 cur; u8 pad2[2]; s16 sel; u8 pad3[8]; f32 t; f32 alpha; } O_DE148;
typedef struct V3 { f32 x, y, z; } V3;

static inline void Trail_VecLerp(V3_DE148 *b, V3_DE148 *a, f32 t, V3_DE148 *o) {
    o->x = t * (b->x - a->x) + a->x;
    o->y = t * (b->y - a->y) + a->y;
    o->z = t * (b->z - a->z) + a->z;
}


/* Index after idx in the segments' ring buffers. */
static inline s32 trail_nextPoint(F9A4_Ctx *ctx, s32 idx) {
    return (idx + 1) % ctx->max;
}

static inline void trail_strip_vtx(V3 *p, Col800DD07C *c, u8 alpha) {
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8(c->r, c->g, c->b, alpha);
}

typedef struct TrailStrip { u32 flags; u8 pad4[0x40]; Vec_E1D48 *points; s32 *breaks; Col800DD07C color; Col800DD07C tipColor; s16 max; s16 count; s16 head; s16 steps; u8 pad5C[0xC]; f32 width; f32 taper; f32 alpha; } TrailStrip;
typedef struct Spline800E { u8 pad0[0x2C]; s16 max; s16 steps; u8 pad30[0xC]; f32 alpha; f32 width; f32 taper; } Spline800E;
typedef struct Trail800D { u32 flags; u8 pad4[0x10]; f32 cur[3]; f32 prev[3]; s32 id; s32 id2; void *obj; f32 pos[3]; V3 *buf; s32 *ids; u8 pad4C[8]; s16 max; s16 count; s16 head; s16 steps; } Trail800D;
typedef struct Trail800E { u8 pad0[0x10]; void *obj; f32 pos[3]; f32 cur[3]; f32 prev[3]; V3 *buf; s16 count; s16 head; } Trail800E;
typedef struct SpriteTex { s32 unk0; void *tobj; } SpriteTex;
typedef struct Sprite800E { u32 flags; s32 unk4; s32 unk8; SpriteTex *tex; f32 (*mtx)[4]; f32 size; f32 alpha; } Sprite800E;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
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
extern f32 *sinTable;
extern char mainHeap[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
extern u8 sysWork[];
extern s16 pauseState[];
extern void PSMTXIdentity(void *);
s32 mathAtan2(f32 x, f32 y);
extern f32 *sinTable;
extern f32 *sinTable;
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreateFromPool(s32 arg0, s32 arg1, AllocNode **arg2);
s32 taskReply(void);
void taskDelete();
extern void heapFree(void *, s32);
extern void fogOff(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fogOff(void);
void PSMTXIdentity(void *);
extern void *memset(void *, int, u32);
extern int abs(int);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern s32 camGetCObj();
s32 camGetCObj();
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void taskDelete();
extern s32 *taskCreate(s32, void *, s32);
extern void *drawScreenCopy(s32);
extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void *drawScreenCopy(s32 arg0);
extern void PSMTXMultVec(void *, f32 *, f32 *);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXSetNumTexGens(s32);
extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
extern void GXLoadTexObj(void *, s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
void vecFromPolarDeg(f32 *out, f32 x, f32 y);
void mtxFromYAxis(f32 *out, f32 *in);
extern void psStartParticle(s32, s32, s32);
void fxTexInitObj(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3);
void fxTexLoad(s32 a0, s32 arg1, s32 arg2, s32 arg3);
void fxProject(char *a, char *b, f32 *c);
extern void GXPeekZ(u16, u16, u32 *);

s32 fxTestDepth(char *p, f32 *c, u32 arg2);
extern void *fxFlareCreate();
extern void *fxTrailMultiCreate(void *, s32, s32, s32, s32, s32);
extern u8 *fxTrailBoltCreate(s32, s32, u8 *, s32, s32, s32);
void *fxTrailParticleCreate(char *, s32, s32, s32);
typedef struct E7BC {
    s32 flags; s32 state; struct E7BC *owner; s32 ownerModel; s32 gobj;
    u8 pad14[0x20]; s32 mtx; u8 pad38[0xC]; s32 points; s32 ids;
    u8 pad4C[8]; s16 max; u8 pad56[4]; s16 steps; u8 pad5C[4];
    void *stop; u8 pad64[8]; f32 taper; f32 alpha; s32 fadeTime;
} E7BC;

static inline E7BC *E7BC_setBuffers(E7BC *p, s32 items) {
    s32 end = items;
    end += p->max * 0xC;
    p->points = items;
    p->ids = end;
    return p;
}

E7BC *fxTrailCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void fxTrailTask(void);
    extern void fxTrailGXProc(void);
    extern void fxTrailFree(void);
    extern s32 fxTrailTaskPool;
    extern f32 lbl_80201478;
    extern s32 GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void GObj_InitUserData(s32, s32, void *, void *);
    extern void *taskCreateFromPool(s32, void *, s32);
    extern s32 heapAlloc(void *, s32);
    s32 h;
    f32 z;
    s32 pad[6];
    E7BC *p = (E7BC *)taskCreateFromPool(0x10, (void *)fxTrailTask, fxTrailTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fxTrailGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x70, (void *)fxTrailFree, p);
    memset(p, 0, 0x78);
    p->flags = arg2;
    p->state = 0;
    if (arg0 != NULL) {
        p->owner = (E7BC *)arg0;
        p->ownerModel = arg0[0x108 / 4];
    }
    p->gobj = h;
    p->mtx = arg1;
    p->max = arg3 * arg4;
    p->steps = arg4;
    z = 1.0f;
    p->taper = z;
    p->fadeTime = p->max;
    p->alpha = z;
    p->stop = (u8 *)p + 0x64;
    if (p->owner == NULL) {
        p->flags |= 4;
        p->flags &= ~8;
    }
    return E7BC_setBuffers(p, heapAlloc(mainHeap, p->max * 0x10));
}

static void Trail_VecNormalize(Vec_E1D48 *v, Vec_E1D48 *o) {
    f32 l = PSVECMag(v);
    if (0.0f != l) {
        l = 1.0f / l;
        o->x = v->x * l;
        o->y = v->y * l;
        o->z = v->z * l;
    }
}

/* Point at t (u = 1 - t) on the quadratic B-spline segment through three trail positions.
   Not called yet: the constant pool has a 0.5f here, so the original had a static helper at this
   point. fxTrailAddPoint and fxTrailGlowAddPoint do the same step but don't match through this version. */
static void Trail_SplinePoint(Vec_E1D48 *prev, Vec_E1D48 *cur, Vec_E1D48 *pos, Vec_E1D48 *o, f32 t, f32 u) {
    f32 v[3];
    f32 d[3];
    f32 w[3];

    Trail_VecScale(prev, (Vec_E1D48 *)&v, u * u / 2);
    Trail_VecScale(cur, (Vec_E1D48 *)&d, u * t + 0.5f);
    Trail_VecScale(pos, (Vec_E1D48 *)&w, t * t / 2);
    Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&v);
    Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&w, o);
}

s32 fxTrailTask(DB918Obj *arg0, u32 arg1) {
    extern u8 sysWork[];
    extern s16 pauseState[];
    extern void taskReply(void);
    extern void fxTrailAddPoint(void *);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    #define G ((DB918Glob *)sysWork)
    if (arg1 != 0) {
        u32 f;
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            f = arg0->flags;
            if (!(f & 0x100) && G->msg == 0x3E9) {
                arg0->state = 0xF1;
                taskReply();
                return 1;
            }
            if ((f & 0x80) && (arg1 & 0x800) && G->msgTarget == 0) {
                if (G->msg == 0x3F3) {
                    arg0->flags |= 0x10000;
                }
                if (G->msg == 0x3F2) {
                    arg0->flags &= ~0x10000;
                }
            }
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
    case 1:
        if (pauseState[0] != 0) {
            return 0;
        }
        if (!(arg0->flags & 4) && arg0->ownerModel != arg0->owner->f108) {
            arg0->state = 0xF0;
            arg0->life = arg0->fadeTime;
        }
        if ((arg0->flags & 8) && !(arg0->owner->f120 & 0xC0000000)) {
            arg0->state = 0xF0;
            arg0->life = arg0->fadeTime;
        }
        break;
    case 0xF0:
        if (pauseState[0] != 0) {
            return 0;
        }
        break;
    }
    switch (arg0->state) {
    case 0:
        if (arg0->head == 0) {
            PSMTXMultVec(arg0->mtx, arg0->pos, arg0->cur);
            PSMTXMultVec(arg0->mtx, arg0->pos, arg0->prev);
            arg0->head++;
        }
        arg0->prev[0] = arg0->cur[0];
        arg0->prev[1] = arg0->cur[1];
        arg0->prev[2] = arg0->cur[2];
        PSMTXMultVec(arg0->mtx, arg0->pos, arg0->cur);
        if (--arg0->delay <= 0) {
            arg0->head = 0;
            arg0->state = 1;
        }
        break;
    case 1:
        fxTrailAddPoint(arg0);
        if (arg0->life > -1) {
            arg0->life--;
        }
        if (arg0->life == 0 || *arg0->stop != 0) {
            arg0->state = 0xF0;
            arg0->life = arg0->fadeTime;
        }
        break;
    case 0xF0:
        arg0->alpha = (f32)arg0->life / (f32)arg0->fadeTime;
        if (--arg0->life < 0) {
            arg0->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(arg0->gobj);
        break;
    }
    return 0;
}

void fxTrailAddPoint(Trail800D *a) {
    s32 i, idx;
    s32 id = 0;
    void *mtx;
    f32 one = 1.0f;
    f32 step, t, u;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];

    mtx = a->obj;
    step = one / a->steps;
    t = step;
    idx = a->head;
    PSMTXMultVec(mtx, a->pos, pos);
    if (a->flags & 0x40000) {
        id = fxTestDepth((char *)camGetCObj(0), pos, 0x3E8);
    }
    for (i = 0; i < a->steps; i++) {
        u = one - t;
        Trail_VecScale((Vec_E1D48 *)a->prev, (Vec_E1D48 *)&v, u * u / 2);
        Trail_VecScale((Vec_E1D48 *)a->cur, (Vec_E1D48 *)&d, u * t + 0.5f);
        Trail_VecScale((Vec_E1D48 *)&pos, (Vec_E1D48 *)&w, t * t / 2);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&v);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&w, (Vec_E1D48 *)&a->buf[idx]);
        a->ids[idx] = a->id;
        if (a->count < a->max) {
            a->count++;
        }
        t += step;
        idx = (idx + 1) % a->max;
    }
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)&a->buf[idx]);
    a->ids[idx] = id;
    a->head = idx;
    Trail_VecCopy((Vec_E1D48 *)a->cur, (Vec_E1D48 *)a->prev);
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)a->cur);
    a->id2 = a->id;
    a->id = id;
}

void fxTrailSetupGX(s32 arg0, s32 *arg1) {
    extern s32 lbl_801FEEA0;
    extern void fogOff();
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
    fogOff();
}

void fxTrailGXProc(void *arg0, u32 arg1) {
    M2C_UNK fxTrailSetupGX(s32, void *);
    M2C_UNK fxTrailDraw(s32, void *);
    M2C_UNK fxTrailDrawSingle(s32, void *);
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
            fxTrailSetupGX(r30, p);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            if (!(p[0] & 0x20000)) {
                fxTrailDraw(r30, p);
            } else {
                fxTrailDrawSingle(r30, p);
            }
            GXSetCullMode(2);
            HSD_StateInvalidate(-1);
        }
    }
}

void fxTrailDraw(char *arg0, TrailStrip *strip) {
    extern void fxTrailDrawTip(char *, char *, f32, f32);
    Vec_E1D48 up;
    Vec_E1D48 side;
    Vec_E1D48 prevRight;
    Vec_E1D48 prevLeft;
    Vec_E1D48 right;
    Vec_E1D48 left;
    u8 alpha[2];
    u8 tipAlpha[2];
    f32 t;
    s32 cur;
    s32 next;
    s32 prev;
    s32 i;
    V3 *point;
    Vec_E1D48 *pup = &up;
    Vec_E1D48 *pside = &side;
    Vec_E1D48 *pleft = &left;

    if (strip->flags & 0x80000) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    } else {
        Trail_VecSub((Vec_E1D48 *)(*(char **)(arg0 + 0x24) + 0xC), (Vec_E1D48 *)(*(char **)(arg0 + 0x28) + 0xC), &prevRight);
        Trail_VecNormalize(&prevRight, pup);
    }
    if (strip->count == strip->max) {
        cur = (strip->head + 1) % strip->max;
    } else {
        cur = 1;
    }
    next = (cur + 1) % strip->max;
    Trail_VecSub(&strip->points[cur], &strip->points[next], &prevLeft);
    prevLeft.x += 1e-5f;
    Trail_VecNormalize(&prevLeft, &prevRight);
    Trail_VecCross(&prevRight, pup, &prevLeft);
    prevLeft.x += 1e-5f;
    Trail_VecNormalize(&prevLeft, pside);
    Trail_VecScale(pside, &prevRight, strip->width * strip->taper);
    Trail_VecScale(pside, &prevLeft, -(strip->width * strip->taper));
    Trail_VecAdd(&prevRight, &strip->points[cur], &right);
    Trail_VecAdd(&prevLeft, &strip->points[cur], pleft);
    for (i = 0; i < strip->count - 1; i++) {
        Trail_VecCopy(&right, &prevRight);
        Trail_VecCopy(pleft, &prevLeft);
        t = (f32)(i + 1) / (strip->count - 1);
        prev = cur;
        cur = next;
        next = (cur + 1) % strip->max;
        if (i < strip->count - 2) {
            Trail_VecSub(&strip->points[cur], &strip->points[next], &right);
            right.x += 1e-5f;
            Trail_VecNormalize(&right, &right);
            Trail_VecCross(&right, pup, &right);
            right.x += 1e-5f;
            Trail_VecNormalize(&right, pside);
        }
        Trail_VecScale(pside, &right, strip->width * ((1.0f - strip->taper) * t + strip->taper));
        Trail_VecScale(pside, pleft, -strip->width * ((1.0f - strip->taper) * t + strip->taper));
        Trail_VecAdd(&right, &strip->points[cur], &right);
        Trail_VecAdd(pleft, &strip->points[cur], pleft);
        alpha[0] = strip->alpha * (strip->color.a * ((f32)i / (strip->count - 1)));
        alpha[1] = strip->alpha * (strip->color.a * ((f32)(i + 1) / (strip->count - 1)));
        tipAlpha[0] = strip->alpha * (strip->tipColor.a * ((f32)i / (strip->count - 1)));
        tipAlpha[1] = strip->alpha * (strip->tipColor.a * ((f32)(i + 1) / (strip->count - 1)));
        if (strip->breaks[prev] != 0) {
            alpha[0] = tipAlpha[0] = 0;
        }
        if (strip->breaks[cur] != 0) {
            alpha[1] = tipAlpha[1] = 0;
        }
        GXBegin(0x98, 0, 6);
        trail_strip_vtx((V3 *)&prevRight, &strip->tipColor, tipAlpha[0]);
        trail_strip_vtx((V3 *)&right, &strip->tipColor, tipAlpha[1]);
        point = (V3 *)&strip->points[prev];
        trail_strip_vtx(point, &strip->color, alpha[0]);
        point = (V3 *)&strip->points[cur];
        trail_strip_vtx(point, &strip->color, alpha[1]);
        trail_strip_vtx((V3 *)&prevLeft, &strip->tipColor, tipAlpha[0]);
        trail_strip_vtx((V3 *)&left, &strip->tipColor, tipAlpha[1]);
    }
    if (strip->breaks[strip->head] == 0) {
        fxTrailDrawTip(arg0, (char *)strip, alpha[1], tipAlpha[1]);
    }
}

void fxTrailDrawSingle(char *arg0, TrailStrip *strip) {
    extern void fxTrailDrawTip(char *, char *, f32, f32);
    f32 up[3];
    f32 side[3];
    f32 right[3];
    f32 left[3];
    f32 t;
    u8 alpha;
    s32 cur;
    s32 next;
    s32 i;

    if (strip->flags & 0x80000) {
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
    } else {
        Trail_VecSub((Vec_E1D48 *)(*(char **)(arg0 + 0x24) + 0xC), (Vec_E1D48 *)(*(char **)(arg0 + 0x28) + 0xC), (Vec_E1D48 *)&right);
        Trail_VecNormalize((Vec_E1D48 *)&right, (Vec_E1D48 *)&up);
    }
    if (strip->count == strip->max) {
        cur = (strip->head + 1) % strip->max;
    } else {
        cur = 0;
    }
    GXBegin(0x98, 0, strip->count * 2);
    for (i = 0; i < strip->count - 1; i++) {
        t = (f32)i / (strip->count - 1);
        next = (cur + 1) % strip->max;
        Trail_VecSub(&strip->points[cur], &strip->points[next], (Vec_E1D48 *)&right);
        right[0] += 1e-5f;
        Trail_VecNormalize((Vec_E1D48 *)&right, (Vec_E1D48 *)&left);
        Trail_VecCross((Vec_E1D48 *)&left, (Vec_E1D48 *)&up, (Vec_E1D48 *)&right);
        right[0] += 1e-5f;
        Trail_VecNormalize((Vec_E1D48 *)&right, (Vec_E1D48 *)&side);
        Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&right, strip->width * ((1.0f - strip->taper) * t + strip->taper));
        Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&left, -strip->width * ((1.0f - strip->taper) * t + strip->taper));
        Trail_VecAdd((Vec_E1D48 *)&right, &strip->points[cur], (Vec_E1D48 *)&right);
        Trail_VecAdd((Vec_E1D48 *)&left, &strip->points[cur], (Vec_E1D48 *)&left);
        alpha = strip->alpha * (strip->color.a * ((f32)i / (strip->count - 1)));
        if (strip->breaks[next] != 0) {
            alpha = 0;
        }
        cur = next;
        GXPosition3f32(right[0], right[1], right[2]);
        GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
        GXPosition3f32(left[0], left[1], left[2]);
        GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
    }
    Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&right, strip->width * (1.0f - strip->taper));
    Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&left, -strip->width * (1.0f - strip->taper));
    Trail_VecAdd((Vec_E1D48 *)&right, &strip->points[cur], (Vec_E1D48 *)&right);
    Trail_VecAdd((Vec_E1D48 *)&left, &strip->points[cur], (Vec_E1D48 *)&left);
    alpha = strip->color.a * strip->alpha;
    GXPosition3f32(right[0], right[1], right[2]);
    GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
    GXPosition3f32(left[0], left[1], left[2]);
    GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
    if (strip->breaks[strip->head] == 0) {
        fxTrailDrawTip(arg0, (char *)strip, alpha, alpha);
    }
}

extern f32 lbl_802014A0;
extern f32 lbl_802014A4;
extern f32 lbl_802014A8;
void fxTrailDrawTip(char *arg0, char *arg1, f32 farg0, f32 farg1) {
    Col800DD07C colA;
    Col800DD07C colB;
    f32 m[3][4];
    Vec_E1D48 up;
    Vec_E1D48 p;
    Vec_E1D48 v;
    Vec_E1D48 out;
    s32 i;
    s32 n;
    s32 prev;
    s32 idx;
    f32 step;
    f32 ang;
    Vec_E1D48 *pup = &up;
    Vec_E1D48 *pp = &p;

    if (!(*(u32 *)arg1 & 0x20000)) {
        colA = *(Col800DD07C *)(arg1 + 0x4C);
        colB = *(Col800DD07C *)(arg1 + 0x50);
    } else {
        colA = *(Col800DD07C *)(arg1 + 0x4C);
        colB = *(Col800DD07C *)(arg1 + 0x4C);
    }
    if (*(u32 *)arg1 & 0x80000) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    } else {
        Trail_VecSub((Vec_E1D48 *)(*(char **)(arg0 + 0x24) + 0xC), (Vec_E1D48 *)(*(char **)(arg0 + 0x28) + 0xC), &v);
        Trail_VecNormalize(&v, pup);
    }
    n = (*(s16 *)(arg1 + 0x5A) + 2) * 2;
    if (*(s16 *)(arg1 + 0x58) != 0) {
        prev = *(s16 *)(arg1 + 0x58) - 1;
    } else {
        prev = *(s16 *)(arg1 + 0x54) - 1;
    }
    Trail_VecCopy(&(*(Vec_E1D48 **)(arg1 + 0x44))[*(s16 *)(arg1 + 0x58)], pp);
    Trail_VecSub(pp, &(*(Vec_E1D48 **)(arg1 + 0x44))[prev], &v);
    Trail_VecNormalize(&v, &out);
    Trail_VecCross(&out, pup, &v);
    Trail_VecNormalize(&v, &v);
    m[0][0] = out.x;
    m[1][0] = out.y;
    m[2][0] = out.z;
    m[0][1] = v.x;
    m[1][1] = v.y;
    m[2][1] = v.z;
    m[0][2] = up.x;
    m[1][2] = pup->y;
    m[2][2] = pup->z;
    step = 180.0f / n;
    ang = -90.0f;
    GXBegin(0xA0, 0, n + 2);
    GXPosition3f32(p.x, p.y, p.z);
    GXColor4u8(colA.r, colA.g, colA.b, (s32)farg0);
    for (i = 0; i <= n; i++) {
        idx = ((s32)(182.04444885253906f * ang) + 2) >> 2;
        ang += step;
        v.x = *(f32 *)(arg1 + 0x68) * sinTable[(idx + 0x1000) & 0x3FFF];
        v.y = *(f32 *)(arg1 + 0x68) * sinTable[idx & 0x3FFF];
        v.z = 0.0f;
        PSMTXMultVecSR(m, &v, &out);
        Trail_VecAdd(&out, pp, &v);
        GXPosition3f32(v.x, v.y, v.z);
        GXColor4u8(colB.r, colB.g, colB.b, farg1);
    }
}

void fxTrailFree(char *arg0) {
    extern char mainHeap[];
    extern void heapFree(void *, s32);
    extern void taskDelete(void *);
    heapFree(mainHeap, *(s32 *)(arg0 + 0x44));
    taskDelete(arg0);
}

extern s32 fxTrailMultiTask(D67CObj *, u32);
void fxTrailMultiGXProc(void *arg0, u32 arg1);
void fxTrailMultiFree(char *arg0);
extern AllocNode **fxTrailMultiTaskPool;
void *fxTrailMultiCreate(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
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

    obj = (Fn800DD4D4Obj *)taskCreateFromPool(0x10, (s32)fxTrailMultiTask, fxTrailMultiTaskPool);
    if (obj == NULL) {
        return NULL;
    }
    temp = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(temp, fxTrailMultiGXProc, 0x14, 0xFF);
    GObj_InitUserData((void *)temp, 0x70, fxTrailMultiFree, obj);
    memset(obj, 0, 0x38);
    obj->flags = arg1;
    obj->state = 0;
    obj->parent = arg0;
    if (arg0 != NULL) {
        obj->ownerModel = *(s32 *)((u8 *)arg0 + 0x108);
    }
    obj->gobj = temp;
    obj->count = arg2;
    obj->maxPoints = arg4 * arg5;
    obj->steps = arg5;
    obj->unk22 = arg3;
    zero = 1.0f;
    obj->unk2C = zero;
    obj->alpha = zero;
    obj->fadeTime = obj->maxPoints;
    if (obj->parent == NULL) {
        obj->flags |= 4;
        obj->flags &= ~8;
    }
    off = arg2 * 0x34;
    items = (u8 *)heapAlloc(mainHeap, off + obj->maxPoints * (arg2 * 0xC));
    obj->items = items;
    p = items + off;
    for (i = 0, off = 0; i < arg2; i++) {
        item = (Fn800DD4D4Item *)(obj->items + off);
        memset(item, 0, 0x34);
        item->owner = obj;
        off += 0x34;
        step = obj->maxPoints * 0xC;
        item->points = p;
        p += step;
    }
    return obj;
}

s32 fxTrailMultiTask(D67CObj *arg0, u32 arg1) {
    extern u8 sysWork[];
    extern s16 pauseState[];
    extern void taskReply(void);
    extern void fxTrailMultiAddPoint(void *);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    D67CElem *e;
    s32 i;
    s16 c;
    s16 m;
    #define G ((DB918Glob *)sysWork)
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            if (G->msg == 0x3E9) {
                arg0->state = 0xF1;
                taskReply();
                return 1;
            }
            if (G->msgTarget == arg0->owner->f14 + 1 && (u32)G->msg == arg0->stopMsg) {
                arg0->state = 0xEF;
                taskReply();
                return 1;
            }
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
    case 1:
        if (pauseState[0] != 0) {
            return 0;
        }
        if (!(arg0->flags & 4) && arg0->ownerModel != arg0->owner->f108) {
            arg0->state = 0xEF;
        }
        if ((arg0->flags & 8) && !(arg0->owner->f120 & 0xC0000000)) {
            arg0->state = 0xEF;
        }
        break;
    case 0xF0:
        if (pauseState[0] != 0) {
            return 0;
        }
        break;
    }
    switch (arg0->state) {
    case 0:
        if (arg0->head == 0) {
            for (i = 0; i < arg0->count; i++) {
                e = &arg0->items[i];
                PSMTXMultVec(e->mtx, e->pos, e->cur);
                PSMTXMultVec(e->mtx, e->pos, e->prev);
            }
            arg0->head++;
        }
        for (i = 0; i < arg0->count; i++) {
            e = &arg0->items[i];
            e->prev[0] = e->cur[0];
            e->prev[1] = e->cur[1];
            e->prev[2] = e->cur[2];
            PSMTXMultVec(e->mtx, e->pos, e->cur);
        }
        if (--arg0->delay <= 0) {
            arg0->head = 0;
            arg0->state = 1;
        }
        break;
    case 1:
        for (i = 0; i < arg0->count; i++) {
            fxTrailMultiAddPoint(&arg0->items[i]);
        }
        arg0->head = (arg0->head + arg0->steps) % arg0->maxPoints;
        m = arg0->maxPoints;
        c = arg0->pointCount;
        if (c < m) {
            arg0->pointCount = (c + arg0->steps < m) ? (c + arg0->steps) : m;
        }
        if (arg0->life > -1) {
            arg0->life--;
        }
        if (arg0->life == 0) {
            arg0->state = 0xEF;
        }
        break;
    case 0xEF:
        arg0->state = 0xF0;
        arg0->life = arg0->fadeTime;
        arg0->stopMsg = 0;
        /* fallthrough */
    case 0xF0:
        for (i = 0; i < arg0->count; i++) {
            fxTrailMultiAddPoint(&arg0->items[i]);
        }
        arg0->head = (arg0->head + arg0->steps) % arg0->maxPoints;
        m = arg0->maxPoints;
        c = arg0->pointCount;
        if (c < m) {
            arg0->pointCount = (c + arg0->steps < m) ? (c + arg0->steps) : m;
        }
        arg0->alpha = (f32)arg0->life / (f32)arg0->fadeTime;
        if (--arg0->life < 0) {
            arg0->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(arg0->gobj);
        break;
    }
    return 0;
}

void fxTrailMultiAddPoint(char *arg0) {
    s32 i, idx;
    char *e;
    void *mtx;
    f32 one = 1.0f;
    f32 step, t, u;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];

    e = *(char **)arg0;
    mtx = *(void **)(arg0 + 4);
    step = one / *(s16 *)(e + 0x20);
    t = step;
    idx = *(s16 *)(e + 0x1E);
    PSMTXMultVec(mtx, (f32 *)(arg0 + 8), pos);
    for (i = 0; i < *(s16 *)(e + 0x20); i++) {
        u = one - t;
        Trail_VecScale((Vec_E1D48 *)(arg0 + 0x20), (Vec_E1D48 *)&v, u * u / 2);
        Trail_VecScale((Vec_E1D48 *)(arg0 + 0x14), (Vec_E1D48 *)&d, u * t + 0.5f);
        Trail_VecScale((Vec_E1D48 *)&pos, (Vec_E1D48 *)&w, t * t / 2);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&v);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&w, &(*(Vec_E1D48 **)(arg0 + 0x2C))[idx]);
        t += step;
        idx = (idx + 1) % *(s16 *)(e + 0x1A);
    }
    Trail_VecCopy((Vec_E1D48 *)&pos, &(*(Vec_E1D48 **)(arg0 + 0x2C))[idx]);
    Trail_VecCopy((Vec_E1D48 *)(arg0 + 0x14), (Vec_E1D48 *)(arg0 + 0x20));
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)(arg0 + 0x14));
}

void fxTrailMultiSetupGX(s32 *arg0) {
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
    fogOff();
}

void fxTrailMultiGXProc(void *arg0, u32 arg1) {
    s32 drawScreenCopy(M2C_UNK);
    M2C_UNK fxTrailMultiSetupGX(void *);
    M2C_UNK fxTrailMultiDraw(void *);
    M2C_UNK fxTrailMultiDrawScreen(void *);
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
        fxTrailMultiSetupGX(temp_r31);
        if (M2C_FIELD(temp_r31, s32 *, 0) & 0x10000) {
            GXInitTexObj(&sp10, drawScreenCopy(0xA), 0x280, 0x1E0, 4, 0, 0, 0);
            GXLoadTexObj(&sp10, 0);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
            fxTrailMultiDrawScreen(temp_r31);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            fxTrailMultiDraw(temp_r31);
        }
        GXSetCullMode(2);
        HSD_StateInvalidate(-1);
    }
}

void fxTrailMultiDraw(O_DE148 *o) {
    V3_DE148 p0;
    V3_DE148 p1;
    S_DE148 *n0;
    S_DE148 *n1;
    S_DE148 *base;
    s32 a0;
    s32 a1;
    s32 start;
    s32 idx;
    s32 i;
    s32 j;
    f32 t;
    V3_DE148 *pp0 = &p0;
    V3_DE148 *pp1 = &p1;

    base = &o->e[o->sel];
    if (o->n == o->mod) {
        start = (o->cur + 1) % o->mod;
    } else {
        start = 1;
    }
    for (i = 0; i < o->cnt - 1; i++) {
        n0 = &o->e[i];
        n1 = &o->e[i + 1];
        idx = start;
        GXBegin(0x98, 0, o->n * 2);
        for (j = 0; j < o->n; j++) {
            t = 1.0 - (f32)j / (f32)(o->n - 1);
            t *= 1.0f - o->t;
            Trail_VecLerp(&base->v[idx], &n0->v[idx], t, pp0);
            Trail_VecLerp(&base->v[idx], &n1->v[idx], t, pp1);
            a0 = o->alpha * (n0->a * ((f32)j / (f32)(o->n - 1)));
            a1 = o->alpha * (n1->a * ((f32)j / (f32)(o->n - 1)));
            GXPosition3f32(p0.x, p0.y, p0.z);
            GXColor4u8(n0->r, n0->g, n0->b, a0);
            GXPosition3f32(p1.x, p1.y, p1.z);
            GXColor4u8(n1->r, n1->g, n1->b, a1);
            idx = (idx + 1) % o->mod;
        }
    }
}

void GXProject(f32 x, f32 y, f32 z, f32 mtx[3][4], f32 *pm, f32 *vp, f32 *sx, f32 *sy, f32 *sz);

static inline void Trail_PutPosition(const V3_DE148 *p) {
    GXPosition3f32(p->x, p->y, p->z);
}

static inline void Trail_Project(const V3_DE148 *p, f32 mtx[3][4], f32 *pm, f32 *vp, f32 *sx, f32 *sy, f32 *sz) {
    GXProject(p->x, p->y, p->z, mtx, pm, vp, sx, sy, sz);
}
void fxTrailMultiDrawScreen(O_DE148 *o) {
    extern void *HSD_CObjGetCurrent(void);
    extern void HSD_CObjGetViewingMtx(void *, void *);
    extern void GXGetProjectionv(void *);
    extern void GXGetViewportv(void *);
    V3_DE148 p0;
    V3_DE148 p1;
    f32 view[3][4];
    f32 proj[16];
    f32 vp[16];
    f32 sx, sy, sz;
    S_DE148 *n0;
    S_DE148 *n1;
    S_DE148 *base;
    s32 a0;
    s32 a1;
    s32 start;
    s32 idx;
    s32 i;
    s32 j;
    f32 t;
    V3_DE148 *pp0 = &p0;
    V3_DE148 *pp1 = &p1;

    base = &o->e[o->sel];
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), view);
    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    if (o->n == o->mod) {
        start = (o->cur + 1) % o->mod;
    } else {
        start = 1;
    }
    for (i = 0; i < o->cnt - 1; i++) {
        n0 = &o->e[i];
        n1 = &o->e[i + 1];
        idx = start;
        GXBegin(0x98, 0, o->n * 2);
        for (j = 0; j < o->n; j++) {
            t = 1.0 - (f32)j / (f32)(o->n - 1);
            t *= 1.0f - o->t;
            Trail_VecLerp(&base->v[idx], &n0->v[idx], t, pp0);
            Trail_VecLerp(&base->v[idx], &n1->v[idx], t, pp1);
            if (*(u32 *)o & 0x20000) {
                a0 = o->alpha * (n0->a * ((f32)j / (f32)(o->n - 1)));
                a1 = o->alpha * (n1->a * ((f32)j / (f32)(o->n - 1)));
            } else {
                a0 = n0->a * o->alpha;
                a1 = n1->a * o->alpha;
            }
            Trail_PutPosition(&p0);
            GXColor4u8(n0->r, n0->g, n0->b, a0);
            Trail_Project(&p0, view, proj, vp, &sx, &sy, &sz);
            GXTexCoord2f32(sx / 640.0f, sy / 480.0f);
            Trail_PutPosition(&p1);
            GXColor4u8(n1->r, n1->g, n1->b, a1);
            Trail_Project(&p1, view, proj, vp, &sx, &sy, &sz);
            GXTexCoord2f32(sx / 640.0f, sy / 480.0f);
            idx = (idx + 1) % o->mod;
        }
    }
}

void fxTrailMultiFree(char *arg0) {
    extern char mainHeap[];
    extern void heapFree(void *, s32);
    extern void taskDelete(void *);
    heapFree(mainHeap, *(s32 *)(arg0 + 0x14));
    taskDelete(arg0);
}

typedef struct TrailPoint {
    Vec_E1D48 pos;
    f32 scale;
    s16 count;
    s16 head;
    f32 cur[3];
    f32 tipCur[3];
    f32 prev[3];
    f32 tipPrev[3];
    Vec_E1D48 *buf0;
    Vec_E1D48 *buf1;
} TrailPoint;
typedef struct TrailObj {
    u32 flags;
    s32 state;
    s32 s8;
    u8 *owner;
    u32 ownerModel;
    s32 id;
    f32 (*mtx)[4];
    TrailPoint e[3];
    s16 cnt;
    s16 max;
    s16 steps;
    s16 delay;
    s16 life;
    s32 *stop;
    s32 stopFlag;
    s32 fadeTime;
    f32 alpha;
} TrailObj;

static inline void *Trail_Alloc(s32 size) {
    void *buf = (void *)heapAlloc(mainHeap, size);
    return buf;
}

static inline Vec_E1D48 *Trail_AllocBuffers(s32 count, s32 points, s32 steps) {
    Vec_E1D48 *buf = Trail_Alloc(count * (2 * sizeof(Vec_E1D48)) * points * steps);
    return buf;
}

#pragma scheduling on
s32 *fxTrailClawCreate(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern void fxTrailClawTask();
    extern void fxTrailClawGXProc();
    extern void fxTrailClawFree();
    extern s32 fxTrailClawTaskPool;
    Vec_E1D48 *buf;
    Vec_E1D48 *next;
    s32 id;
    TrailObj *o;
    s32 i;

    o = (TrailObj *)taskCreateFromPool(0x10, (s32)fxTrailClawTask, (AllocNode **)fxTrailClawTaskPool);
    if (o == 0) {
        return 0;
    }
    id = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(id, fxTrailClawGXProc, 0x14, 0xFF);
    buf = Trail_AllocBuffers(arg3, arg4, arg5);
    GObj_InitUserData((void *)id, 0x70, fxTrailClawFree, o);
    memset(o, 0, sizeof(TrailObj));
    o->flags = 9;
    o->state = 0;
    o->id = id;
    o->s8 = arg0;
    o->owner = (u8 *)arg1;
    if (arg1 != 0) {
        o->ownerModel = FLD(arg1, 0x108, u32);
    }
    o->cnt = arg3;
    o->max = arg4 * arg5;
    o->steps = arg5;
    o->fadeTime = o->max;
    o->alpha = 1.0f;
    o->stop = &o->stopFlag;
    o->mtx = (f32 (*)[4])arg2;
    if (o->owner == 0) {
        o->flags |= 4;
        o->flags &= ~8;
    }
    for (i = 0; arg3 > 0; arg3--, i++) {
        next = buf + o->max;
        o->e[i].buf0 = buf;
        buf = next + o->max;
        o->e[i].buf1 = next;
    }
    return (s32 *)o;
}
#pragma scheduling reset
s32 fxTrailClawTask(u8 *p, u32 flags) {
    extern void PSMTXMultVec(void *, void *, void *);
    extern void fxTrailClawAddPoint(TrailObj *);
    extern void HSD_GObjFree(s32);
    TrailObj *o = (TrailObj *)p;
    Vec_E1D48 dir;
    Vec_E1D48 unit;
    Vec_E1D48 cur;
    Vec_E1D48 base;
    Vec_E1D48 *pbase = &base;
    Vec_E1D48 *punit = &unit;
    s32 i;

    if (flags != 0) {
        if (flags & 1) {
            o->state = 0xF1;
            return 1;
        }
        if ((flags & 0x800) && FLD(sysWork, 0x58, s32) == 0x3E9) {
            o->state = 0xF1;
            return 1;
        }
        return 0;
    }
    switch (o->state) {
    case 0:
    case 1:
        if (pauseState[0] != 0) return 0;
        if (!(o->flags & 4) && o->ownerModel != FLD(o->owner, 0x108, u32)) {
            o->state = 0xF0;
            o->life = o->fadeTime;
        }
        break;
    case 0xF0:
        if (pauseState[0] != 0) return 0;
        break;
    }
    switch (o->state) {
    case 0:
        if (o->e[0].head == 0) {
            for (i = 0; i < o->cnt; i++) {
                PSMTXMultVec(o->mtx, &o->e[i].pos, &o->e[i].cur);
                PSMTXMultVec(o->mtx, &o->e[i].pos, &o->e[i].tipCur);
                Trail_VecCopy((Vec_E1D48 *)&o->e[i].cur, o->e[i].buf0);
                Trail_VecCopy((Vec_E1D48 *)&o->e[i].tipCur, o->e[i].buf1);
            }
            o->e[0].head++;
        }
        Trail_MtxGetTranslate(o->mtx, pbase);
        for (i = 0; i < o->cnt; i++) {
            PSMTXMultVec(o->mtx, &o->e[i].pos, &cur);
            Trail_VecSub(&cur, pbase, &dir);
            dir.x += 0.00001f;
            Trail_VecNormalize(&dir, punit);
            Trail_VecScale(&unit, &dir, o->e[i].scale);
            Trail_VecCopy((Vec_E1D48 *)&o->e[i].cur, (Vec_E1D48 *)&o->e[i].prev);
            Trail_VecCopy((Vec_E1D48 *)&o->e[i].tipCur, (Vec_E1D48 *)&o->e[i].tipPrev);
            Trail_VecCopy(&cur, (Vec_E1D48 *)&o->e[i].cur);
            Trail_VecAdd(&dir, &cur, (Vec_E1D48 *)&o->e[i].tipCur);
        }
        if (--o->delay <= 0) {
            o->e[0].head = 0;
            o->state = 1;
        }
        break;
    case 1:
        fxTrailClawAddPoint(o);
        Trail_MtxGetTranslate(o->mtx, pbase);
        for (i = 0; i < o->cnt; i++) {
            PSMTXMultVec(o->mtx, &o->e[i].pos, &cur);
            Trail_VecSub(&cur, pbase, &dir);
            dir.x += 0.00001f;
            Trail_VecNormalize(&dir, punit);
            Trail_VecScale(&unit, &dir, o->e[i].scale);
            Trail_VecCopy((Vec_E1D48 *)&o->e[i].cur, (Vec_E1D48 *)&o->e[i].prev);
            Trail_VecCopy((Vec_E1D48 *)&o->e[i].tipCur, (Vec_E1D48 *)&o->e[i].tipPrev);
            Trail_VecCopy(&cur, (Vec_E1D48 *)&o->e[i].cur);
            Trail_VecAdd(&dir, &cur, (Vec_E1D48 *)&o->e[i].tipCur);
        }
        if (o->life > -1) {
            o->life--;
        }
        if (o->life == 0 || *o->stop != 0) {
            o->state = 0xF0;
            o->life = o->fadeTime;
        }
        break;
    case 0xF0:
        o->alpha = (f32)o->life / (f32)o->fadeTime;
        if (--o->life < 0) {
            o->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(o->id);
        break;
    }
    return 0;
}

void fxTrailClawAddPoint(TrailObj *o) {
    extern void PSMTXMultVec(void *, void *, void *);
    f32 dir[3];
    f32 unit[3];
    f32 w[3];
    f32 base[3];
    f32 cur[3];
    f32 end[3];
    s32 i, j;
    s32 idx, prev;
    f32 step, t, u, len;

    step = 1.0f / o->steps;
    Trail_MtxGetTranslate(o->mtx, (Vec_E1D48 *)&base);
    for (i = 0; i < o->cnt; i++) {
        PSMTXMultVec(o->mtx, &o->e[i].pos, cur);
        Trail_VecSub((Vec_E1D48 *)&cur, (Vec_E1D48 *)&base, (Vec_E1D48 *)&dir);
        dir[0] += 0.00001f;
        Trail_VecNormalize((Vec_E1D48 *)&dir, (Vec_E1D48 *)&unit);
        Trail_VecScale((Vec_E1D48 *)&unit, (Vec_E1D48 *)&dir, o->e[i].scale);
        Trail_VecAdd((Vec_E1D48 *)&dir, (Vec_E1D48 *)&cur, (Vec_E1D48 *)&end);
        t = step;
        idx = o->e[i].head;
        for (j = 0; j < o->steps; j++) {
            u = 1.0f - t;
            Trail_VecScale((Vec_E1D48 *)&o->e[i].prev, (Vec_E1D48 *)&dir, u * u / 2);
            Trail_VecScale((Vec_E1D48 *)&o->e[i].cur, (Vec_E1D48 *)&unit, u * t + 0.5f);
            Trail_VecScale((Vec_E1D48 *)&cur, (Vec_E1D48 *)&w, t * t / 2);
            Trail_VecAdd((Vec_E1D48 *)&dir, (Vec_E1D48 *)&unit, (Vec_E1D48 *)&dir);
            Trail_VecAdd((Vec_E1D48 *)&dir, (Vec_E1D48 *)&w, &o->e[i].buf0[idx]);
            Trail_VecScale((Vec_E1D48 *)&o->e[i].tipPrev, (Vec_E1D48 *)&dir, u * u / 2);
            Trail_VecScale((Vec_E1D48 *)&o->e[i].tipCur, (Vec_E1D48 *)&unit, u * t + 0.5f);
            Trail_VecScale((Vec_E1D48 *)&end, (Vec_E1D48 *)&w, t * t / 2);
            Trail_VecAdd((Vec_E1D48 *)&dir, (Vec_E1D48 *)&unit, (Vec_E1D48 *)&dir);
            Trail_VecAdd((Vec_E1D48 *)&dir, (Vec_E1D48 *)&w, &o->e[i].buf1[idx]);
            t += step;
            prev = idx;
            idx = (idx + 1) % o->max;
            if (o->e[i].count < o->max) {
                o->e[i].count++;
            }
        }
        Trail_VecSub((Vec_E1D48 *)&cur, &o->e[i].buf0[prev], (Vec_E1D48 *)&dir);
        Trail_VecSub((Vec_E1D48 *)&end, &o->e[i].buf1[prev], (Vec_E1D48 *)&unit);
        len = PSVECMag(dir);
        unit[0] += 0.00001f;
        Trail_VecNormalize((Vec_E1D48 *)&unit, (Vec_E1D48 *)&dir);
        Trail_VecScale((Vec_E1D48 *)&dir, (Vec_E1D48 *)&unit, len);
        Trail_VecAdd((Vec_E1D48 *)&unit, &o->e[i].buf1[prev], (Vec_E1D48 *)&end);
        Trail_VecSub((Vec_E1D48 *)&end, (Vec_E1D48 *)&cur, (Vec_E1D48 *)&dir);
        dir[0] += 0.00001f;
        Trail_VecNormalize((Vec_E1D48 *)&dir, (Vec_E1D48 *)&unit);
        Trail_VecScale((Vec_E1D48 *)&unit, (Vec_E1D48 *)&dir, 1.8f * o->e[i].scale);
        Trail_VecAdd((Vec_E1D48 *)&dir, (Vec_E1D48 *)&cur, (Vec_E1D48 *)&end);
        Trail_VecCopy((Vec_E1D48 *)&cur, &o->e[i].buf0[idx]);
        Trail_VecCopy((Vec_E1D48 *)&end, &o->e[i].buf1[idx]);
        o->e[i].head = idx;
    }
}

void fxTrailClawSetupGX(s32 arg0, F9A4_Ctx *ctx) {
    extern s32 lbl_801FEEA8;
    extern s32 lbl_801FEEAC;
    extern void fogOff();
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
    fogOff();
}

extern void fxTexLoad(s32, s32, s32, s32);
extern void fxTrailClawSetupGX(s32, F9A4_Ctx *);
extern void fxTrailClawDraw(F9A4_Ctx *);
void fxTrailClawGXProc(F9A4_Arg *arg0, u32 arg1) {
    F9A4_Ctx *ctx;
    F9A4_Ctx *p;
    ctx = p = arg0->unk2C;
    if (arg1 == 2 && p->state != 0) {
        s32 i;
        s32 n = p->cnt;
        for (i = 0; i < n; i++, p = (F9A4_Ctx *)((char *)p + 0x4c)) {
            if (*(s16 *)((char *)p + 0x2c) < 2) return;
        }
        fxTexLoad(ctx->unk8->unk4, 0, 0, 0);
        fxTexLoad(ctx->unk8->unk4, 1, 0, 1);
        fxTrailClawSetupGX(1, ctx);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fxTrailClawDraw(ctx);
        GXSetCullMode(2);
        HSD_StateInvalidate(-1);
    }
}

void fxTrailClawDraw(F9A4_Ctx *ctx) {
    u8 c0, c1;
    s32 i, j, idx, next;

    for (i = 0; i < ctx->cnt; i++) {
        idx = ctx->seg[i].count == ctx->max ? (ctx->seg[i].head + 1) % ctx->max : 1;
        for (j = 0; j < ctx->seg[i].count - 2; j++) {
            u8 alpha0 = ctx->alpha * (200.0f * ((f32)j / (f32)(ctx->seg[i].count - 2)));
            u8 alpha1 = ctx->alpha * (200.0f * ((f32)(j + 1) / (f32)(ctx->seg[i].count - 2)));

            GXBegin(0x98, 0, 4);
            GXPosition3f32(ctx->seg[i].buf0[idx].x, ctx->seg[i].buf0[idx].y, ctx->seg[i].buf0[idx].z);
            GXColor4u8(0, 0, 0, alpha0);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(ctx->seg[i].buf1[idx].x, ctx->seg[i].buf1[idx].y, ctx->seg[i].buf1[idx].z);
            GXColor4u8(0, 0, 0, alpha0);
            GXTexCoord2f32(1.0f, 0.0f);
            idx = trail_nextPoint(ctx, idx);
            GXPosition3f32(ctx->seg[i].buf0[idx].x, ctx->seg[i].buf0[idx].y, ctx->seg[i].buf0[idx].z);
            GXColor4u8(0, 0, 0, alpha1);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(ctx->seg[i].buf1[idx].x, ctx->seg[i].buf1[idx].y, ctx->seg[i].buf1[idx].z);
            GXColor4u8(0, 0, 0, alpha1);
            GXTexCoord2f32(0.0f, 0.0f);
            c0 = alpha0;
            c1 = alpha1;
        }
    }
    GXSetTevOrder(0, 0, 0, 4);
    for (i = 0; i < ctx->cnt; i++) {
        GXBegin(0x98, 0, 4);
        GXPosition3f32(ctx->seg[i].buf0[idx].x, ctx->seg[i].buf0[idx].y, ctx->seg[i].buf0[idx].z);
        GXColor4u8(0, 0, 0, c0);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(ctx->seg[i].buf1[idx].x, ctx->seg[i].buf1[idx].y, ctx->seg[i].buf1[idx].z);
        GXColor4u8(0, 0, 0, 0);
        GXTexCoord2f32(1.0f, 0.0f);
        next = (idx + 1) % ctx->max;
        GXPosition3f32(ctx->seg[i].buf0[next].x, ctx->seg[i].buf0[next].y, ctx->seg[i].buf0[next].z);
        GXColor4u8(0, 0, 0, c1);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(ctx->seg[i].buf1[next].x, ctx->seg[i].buf1[next].y, ctx->seg[i].buf1[next].z);
        GXColor4u8(0, 0, 0, 0);
        GXTexCoord2f32(0.0f, 0.0f);
    }
}

extern void *memset(void *, int, unsigned long);
s32 fxTrailParticleTask(E2434Obj *o, u32 arg1);
void fxTrailClawFree(char *arg0) {
    heapFree(mainHeap, *(s32 *)(arg0 + 0x60));
    taskDelete(arg0);
}

E0 *fxTrailGlowCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void fxTrailGlowTask(void);
    extern void fxTrailGlowGXProc(void);
    extern void fxTrailGlowFree(void);
    extern char mainHeap[];
    extern s32 fxTrailGlowTaskPool;
    extern f32 lbl_80201478;
    extern void *heapAlloc(void *, s32);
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
    p = (E0 *)taskCreateFromPool(0x10, (s32)fxTrailGlowTask, (AllocNode **)fxTrailGlowTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fxTrailGlowGXProc, 0x14, 0xFF);
    GObj_InitUserData((void *)h, 0x70, (void *)fxTrailGlowFree, p);
    n = (E1 *)heapAlloc(mainHeap, (arg2 << 6) + arg2 * (arg4 * (arg3 * 0xC)));
    memset(p, 0, 0x48);
    p->unk8 = 1;
    p->unkC = (E1 *)&p->unk8;
    p->unk10 = (E1 *)&p->unk8;
    p->flags = 9;
    p->state = 0;
    p->unk14 = arg1;
    p->owner = arg0;
    if (arg0 != NULL) {
        p->targetNo = arg0[5] + 1;
        p->ownerModel = arg0[0x108 / 4];
    }
    p->gobj = h;
    p->items = n;
    p->max = arg3 * arg4;
    p->steps = arg4;
    p->fadeTime = p->max;
    p->alpha = 1.0f;
    if (p->owner == NULL) {
        p->flags |= 4;
        p->flags &= ~8;
    }
    for (i = 0; i < arg2; i++) {
        next = (E1 *)((char *)n + 0x40);
        memset(n, 0, 0x40);
        *(E1 **)((char *)p->unk10 + 4) = n;
        n->self = n;
        n->unk4 = &p->unk8;
        n->unk8 = p->unk10;
        p->unk10 = n;
        n->effect = p;
        {
            E1 *prev = n;
            n = (E1 *)((char *)next + p->max * 0xC);
            prev->points = next;
        }
    }
    return p;
}

s32 fxTrailGlowTask(E007CObj *arg0, u32 arg1) {
    extern u8 sysWork[];
    extern s16 pauseState[];
    extern void taskReply(void);
    extern void fxTrailGlowAddPoint(void *, s32);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    E007CNode *n;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            struct { char pad[0x54]; s32 f54; s32 f58; } *g = (void *)sysWork;
            if (g->f58 == 0x3E9) {
                arg0->state = 0xF1;
                return 1;
            }
            if (g->f54 == arg0->targetNo && (u32)g->f58 == arg0->stopMsg) {
                arg0->state = 0xF1;
                taskReply();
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
        if (pauseState[0] != 0) {
            return 0;
        }
        if (!(arg0->flags & 4) && arg0->ownerModel != arg0->owner->model) {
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
            PSMTXMultVec(it->mtx, it->pos, (char *)it + 0x20);
            PSMTXMultVec(it->mtx, it->pos, (char *)it + 0x2C);
        }
        arg0->state = 1;
    case 1:
        for (n = arg0->list; (u32)n->f0 != 1; n = n->next) {
            E007CItem *it = (E007CItem *)n->f0;
            it->prevX = it->curX;
            it->prevY = it->curY;
            it->prevZ = it->curZ;
            PSMTXMultVec(it->mtx, it->pos, (char *)it + 0x20);
        }
        if (--arg0->delay <= 0) {
            arg0->state = 2;
        }
        break;
    case 2:
        for (n = arg0->list; (u32)n->f0 != 1; n = n->next) {
            fxTrailGlowAddPoint(arg0, n->f0);
        }
        if (arg0->life > -1) {
            if (--arg0->life < 0) {
                arg0->state = 0xEF;
            }
        }
        break;
    case 0xEF:
        arg0->state = 0xF0;
        arg0->life = arg0->fadeTime;
        break;
    case 0xF0:
        arg0->alpha = (f32)arg0->life / (f32)arg0->fadeTime;
        if (--arg0->life < 0) {
            arg0->state = 0xF1;
    case 0xF1:
            HSD_GObjFree(arg0->gobj);
        }
        break;
    }
    return 0;
}

extern f32 lbl_80201480;
void fxTrailGlowAddPoint(Spline800E *a, Trail800E *b) {
    s32 i, idx;
    void *mtx;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];
    f32 step, t, u;
    f32 one = 1.0f;

    mtx = b->obj;
    step = one / a->steps;
    t = step;
    idx = b->head;
    PSMTXMultVec(mtx, b->pos, pos);
    for (i = 0; i < a->steps; i++) {
        u = one - t;
        Trail_VecScale((Vec_E1D48 *)b->prev, (Vec_E1D48 *)&v, u * u / 2);
        Trail_VecScale((Vec_E1D48 *)b->cur, (Vec_E1D48 *)&d, u * t + 0.5f);
        Trail_VecScale((Vec_E1D48 *)&pos, (Vec_E1D48 *)&w, t * t / 2);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&v);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&w, (Vec_E1D48 *)&b->buf[idx]);
        if (b->count < a->max) {
            b->count++;
        }
        t += step;
        idx = (idx + 1) % a->max;
    }
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)&b->buf[idx]);
    b->head = idx;
    Trail_VecCopy((Vec_E1D48 *)b->cur, (Vec_E1D48 *)b->prev);
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)b->cur);
}

void fxTrailGlowSetupGX(s32 arg0) {
    extern s32 lbl_801FEEB0;
    extern s32 lbl_801FEEB4;
    extern void fogOff();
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
    fogOff();
}

void fxTrailGlowGXProc(u8 *arg0, u32 arg1) {
    extern f32 lbl_80201478;
    extern f32 lbl_8020147C;
    s32 HSD_CObjGetCurrent();
    void fxTrailGlowSetupGX(s32);
    void fxTrailGlowDraw(void *, s16 *, f32 *);
    f32 PSVECMag(void *);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void fxTexLoad(s32, s32, s32, s32);
    void HSD_StateInvalidate(s32);
    f32 v[3];
    u8 *p = *(u8 **)(arg0 + 0x2c);
    u8 *g = (u8 *)HSD_CObjGetCurrent();
    if (arg1 == 2 && *(s32 *)(p + 4) >= 2) {
        f32 *a, *b;
        u8 *n;
        fxTexLoad(*(s32 *)(*(u8 **)(p + 0x14) + 4), 0, 0, 0);
        fxTexLoad(*(s32 *)(*(u8 **)(p + 0x14) + 4), 1, 0, 1);
        GXSetTevOrder(0, 0, 1, 4);
        fxTrailGlowSetupGX(*(s32 *)p);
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
            if (0.0f != len) {
                f32 inv = 1.0f / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        n = *(u8 **)(p + 0x10);
        while ((u32)*(s16 **)n != 1) {
            s16 *e = *(s16 **)n;
            if (e[0x1e] > 1) {
                fxTrailGlowDraw(p, e, v);
            }
            n = *(u8 **)(n + 8);
        }
        HSD_StateInvalidate(-1);
    }
}

void fxTrailGlowDraw(Spline800E *a, Trail800E *b, Vec_E1D48 *up) {
    f32 side[3];
    f32 right[3];
    f32 left[3];
    f32 dir[3];
    f32 t;
    f32 s0;
    f32 s1;
    u8 alpha;
    s32 i;
    s32 cur;
    s32 next;

    if (b->count == a->max) {
        cur = (b->head + 1) % a->max;
    } else {
        cur = 1;
    }
    s0 = 0.0f;
    s1 = 1.0f;
    GXBegin(0x98, 0, (b->count - 1) * 2);
    for (i = 0; i < b->count - 1; i++) {
        t = (f32)i / (b->count - 1);
        next = (cur + 1) % a->max;
        Trail_VecSub((Vec_E1D48 *)&b->buf[cur], (Vec_E1D48 *)&b->buf[next], (Vec_E1D48 *)&dir);
        Trail_VecNormalize((Vec_E1D48 *)&dir, (Vec_E1D48 *)&left);
        Trail_VecCross((Vec_E1D48 *)&left, up, (Vec_E1D48 *)&right);
        Trail_VecNormalize((Vec_E1D48 *)&right, (Vec_E1D48 *)&side);
        Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&right, a->width * ((1.0f - a->taper) * t + a->taper));
        Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&left, -a->width * ((1.0f - a->taper) * t + a->taper));
        Trail_VecAdd((Vec_E1D48 *)&right, (Vec_E1D48 *)&b->buf[cur], (Vec_E1D48 *)&right);
        Trail_VecAdd((Vec_E1D48 *)&left, (Vec_E1D48 *)&b->buf[cur], (Vec_E1D48 *)&left);
        cur = next;
        alpha = a->alpha * (255.0f * ((f32)i / (b->count - 1)));
        GXPosition3f32(right[0], right[1], right[2]);
        GXColor4u8(0, 0, 0, alpha);
        GXTexCoord2f32(s0, 0.0f);
        GXPosition3f32(left[0], left[1], left[2]);
        GXColor4u8(0, 0, 0, alpha);
        GXTexCoord2f32(s0, 1.0f);
        s0 = s1 - s0;
        s1 = s1 - s0;
        s0 = s0 + s1;
    }
    GXSetTevOrder(0, 0, 0, 4);
    GXBegin(0x98, 0, 4);
    GXPosition3f32(right[0], right[1], right[2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(left[0], left[1], left[2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(1.0f, 1.0f);
    Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&right, a->width);
    Trail_VecScale((Vec_E1D48 *)&side, (Vec_E1D48 *)&left, -a->width);
    Trail_VecAdd((Vec_E1D48 *)&right, (Vec_E1D48 *)&b->buf[next], (Vec_E1D48 *)&right);
    Trail_VecAdd((Vec_E1D48 *)&left, (Vec_E1D48 *)&b->buf[next], (Vec_E1D48 *)&left);
    GXPosition3f32(right[0], right[1], right[2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(left[0], left[1], left[2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(0.0f, 1.0f);
}

void fxTrailGlowFree(char *arg0) {
    heapFree(mainHeap, *(s32 *)(arg0 + 0x28));
    taskDelete(arg0);
}

u8 *fxTrailBoltCreate(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern void fxTrailBoltTask(void);
    extern void fxTrailBoltGXProc(void);
    extern void fxTrailBoltFree(void);
    extern s32 fxTrailBoltTaskPool;
    E0F10_Node *n;
    s32 h;
    E0F10 *p;
    E0F10_Node *next;
    s32 i;
    s32 pad[6];
    p = (E0F10 *)taskCreateFromPool(0x10, (s32)fxTrailBoltTask, (AllocNode **)fxTrailBoltTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fxTrailBoltGXProc, 0x14, 0xFF);
    GObj_InitUserData((void *)h, 0x70, (void *)fxTrailBoltFree, p);
    n = (E0F10_Node *)heapAlloc(mainHeap, (arg3 << 6) + arg4 * (arg3 * 0xC));
    memset(p, 0, 0x58);
    p->unk8 = 1;
    p->unkC = &p->unk8;
    p->unk10 = (E0F10_Node *)&p->unk8;
    p->flags = arg0;
    p->state = 0;
    p->unk14 = arg1;
    p->owner = arg2;
    if (arg2 != NULL) {
        p->targetNo = *(s32 *)(arg2 + 0x14) + 1;
        p->ownerModel = *(s32 *)(arg2 + 0x108);
    }
    p->gobj = h;
    p->items = n;
    p->max = arg4;
    p->steps = arg5;
    p->fadeTime = p->max;
    p->alpha = 1.0f;
    if (p->owner == NULL) {
        p->flags |= 4;
        p->flags &= ~8;
    }
    for (i = 0; i < arg3; i++) {
        next = n + 1;
        memset(n, 0, 0x40);
        p->unk10->unk4 = (s32)n;
        n->self = n;
        n->unk4 = (s32)&p->unk8;
        n->unk8 = p->unk10;
        p->unk10 = n;
        n->effect = p;
        {
            E0F10_Node *prev = n;
            n = (E0F10_Node *)((u8 *)next + p->max * 0xC);
            prev->points = next;
        }
    }
    return (u8 *)p;
}

s32 fxTrailBoltTask(E10D8Obj *arg0, u32 arg1) {
    extern u8 sysWork[];
    extern s16 pauseState[];
    extern void taskReply(void);
    extern void fxTrailBoltAddPoint(void *, void *);
    extern void PSMTXMultVec(s32, void *, void *);
    extern void HSD_GObjFree(s32);
    E10D8Item *it;
    f32 *py;
    f32 *pz;
    E10D8Node *n1;
    E10D8Node *n0;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            struct { char pad[0x54]; s32 f54; s32 f58; } *g = (void *)sysWork;
            if (g->f58 == 0x3E9) {
                arg0->state = 0xF1;
                return 1;
            }
            if (g->f54 == arg0->targetNo && (u32)g->f58 == arg0->stopMsg) {
                taskReply();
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
        if (pauseState[0] != 0) {
            return 0;
        }
        if (!(arg0->flags & 4) && arg0->ownerModel != arg0->owner->model) {
            arg0->state = 0xEF;
        }
        if ((arg0->flags & 8) && !(arg0->owner->actionFlags & 0xC0000000)) {
            arg0->state = 0xEF;
        }
        break;
    case 0xF0:
        if (pauseState[0] != 0) {
            return 0;
        }
        break;
    default:
        break;
    }
    switch (arg0->state) {
    case 0:
        for (n0 = arg0->list; (u32)(it = n0->item) != 1; n0 = n0->next) {
            PSMTXMultVec(it->mtx, it->pos, &it->curX);
            it->count++;
            it->head++;
        }
        arg0->state = 1;
    case 1:
        for (n1 = arg0->list; (u32)(it = n1->item) != 1; n1 = n1->next) {
            f32 *dst;
            py = &it->curY;
            pz = &it->curZ;
            it->prevX = it->curX;
            it->prevY = *py;
            it->prevZ = *pz;
            PSMTXMultVec(it->mtx, it->pos, &it->curX);
            dst = it->points;
            dst[0] = it->curX;
            dst[1] = *py;
            dst[2] = *pz;
        }
        if (--arg0->delay > 0) {
            break;
        }
        arg0->state = 2;
    case 2: {
        E10D8Item *it2;
        E10D8Node *n2;
        for (n2 = arg0->list; (u32)(it2 = n2->item) != 1; n2 = n2->next) {
            fxTrailBoltAddPoint(arg0, it2);
            it2->prevX = it2->curX;
            it2->prevY = it2->curY;
            it2->prevZ = it2->curZ;
            PSMTXMultVec(it2->mtx, it2->pos, &it2->curX);
        }
        if (arg0->life > -1) {
            if (--arg0->life <= 0) {
                arg0->state = 0xEF;
            }
        }
        break;
    }
    case 0xEF:
        arg0->state = 0xF0;
        arg0->life = arg0->fadeTime;
    case 0xF0:
        arg0->alpha = (f32)arg0->life / (f32)arg0->fadeTime;
        if (--arg0->life < 0) {
            arg0->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(arg0->gobj);
        break;
    }
    return 0;
}

/* Random value between lo and hi. */
static inline f32 Trail_RandRange(f32 hi, f32 lo) {
    return lo + (hi - lo) * (s32)HSD_Rand() / 65536.0f;
}

void fxTrailBoltAddPoint(E0F10 *a, Trail800E *b) {
    s32 i, j, idx;
    void *mtx;
    f32 pos[3];
    f32 last[3];
    f32 dir[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];
    f32 m[12];
    f32 seg, step, t, len, r;

    mtx = b->obj;
    step = 1.0f / a->steps;
    PSMTXMultVec(mtx, b->pos, pos);
    idx = b->head;
    t = 0.0f;
    if (b->count != 0) {
        if (idx != 0) {
            Trail_VecCopy((Vec_E1D48 *)&b->buf[idx - 1], (Vec_E1D48 *)&last);
        } else {
            Trail_VecCopy((Vec_E1D48 *)&b->buf[a->max - 1], (Vec_E1D48 *)&last);
        }
    } else {
        Trail_VecCopy((Vec_E1D48 *)&b->buf[0], (Vec_E1D48 *)&last);
    }
    for (i = 0; i < a->steps; i++) {
        t += step;
        Trail_VecScale((Vec_E1D48 *)b->prev, (Vec_E1D48 *)&v, (1.0f - t) * (1.0f - t) / 2);
        Trail_VecScale((Vec_E1D48 *)b->cur, (Vec_E1D48 *)&d, (1.0f - t) * t + 0.5f);
        Trail_VecScale((Vec_E1D48 *)&pos, (Vec_E1D48 *)&w, t * t / 2);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&d);
        Trail_VecAdd((Vec_E1D48 *)&d, (Vec_E1D48 *)&w, (Vec_E1D48 *)&v);
        Trail_VecSub((Vec_E1D48 *)&v, (Vec_E1D48 *)&last, (Vec_E1D48 *)&d);
        len = PSVECMag(d);
        seg = a->segLength;
        r = seg / 2;
        seg = Trail_RandRange(seg, r);
        for (j = 0; len > seg; j++) {
            if (j == 0) {
                Trail_VecNormalize((Vec_E1D48 *)&d, (Vec_E1D48 *)&dir);
                mtxFromYAxis(m, dir);
            }
            vecFromPolarDeg(d, 90.0f, -180.0f + 360.0f * (s32)HSD_Rand() / 65536.0f);
            PSMTXMultVecSR(m, d, d);
            Trail_VecNormalize((Vec_E1D48 *)&d, (Vec_E1D48 *)&d);
            Trail_VecScale((Vec_E1D48 *)&dir, (Vec_E1D48 *)&v, seg);
            r = a->jitter;
            Trail_VecScale((Vec_E1D48 *)&d, (Vec_E1D48 *)&d, -r + (r + r) * (s32)HSD_Rand() / 65536.0f);
            len -= seg;
            Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&w);
            Trail_VecAdd((Vec_E1D48 *)&w, (Vec_E1D48 *)&last, (Vec_E1D48 *)&b->buf[idx]);
            Trail_VecCopy((Vec_E1D48 *)&b->buf[idx], (Vec_E1D48 *)&last);
            seg = a->segLength;
            seg = seg / 2 + (seg - seg / 2) * (s32)HSD_Rand() / 65536.0f;
            idx = (idx + 1) % a->max;
            if (b->count < a->max) {
                b->count++;
            }
        }
    }
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)&b->buf[idx]);
    b->head = idx;
}

void fxTrailBoltSetupGX(s32 *arg0) {
    extern s32 lbl_801FEEB8;
    extern s32 lbl_801FEEBC;
    extern void fogOff();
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
    fogOff();
}

static inline void *gobj_get_user_data(u8 *gobj) {
    return *(void **)(gobj + 0x2c);
}

void fxTrailBoltGXProc(u8 *arg0, u32 arg1) {
    s32 HSD_CObjGetCurrent();
    void fxTrailBoltSetupGX(void *);
    void fxTrailBoltDraw(void *, void *, void *);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void fxTexLoad(s32, s32, s32, s32);
    void HSD_StateInvalidate(s32);
    f32 v[3];
    u8 *g = (u8 *)HSD_CObjGetCurrent();
    E10D8Obj *p = gobj_get_user_data(arg0);

    if (arg1 == 2) {
        f32 *a, *b;
        E10D8Node *n;
        if (p->state == 0 || p->state == 1) {
            return;
        }
        fxTrailBoltSetupGX(p);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 4);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fxTexLoad(*(s32 *)(*(u8 **)((u8 *)p + 0x14) + 4), *(s32 *)((u8 *)p + 0x18), 0, 0);
        b = (f32 *)(*(u8 **)(g + 0x28) + 0xc);
        a = (f32 *)(*(u8 **)(g + 0x24) + 0xc);
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = PSVECMag(v);
            if (0.0f != len) {
                f32 inv = 1.0f / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        n = p->list;
        while ((u32)n->item != 1) {
            E10D8Item *it = n->item;
            fxTrailBoltDraw(p, it, v);
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

typedef struct RibbonObj {
    u8 pad0[0x1C];
    f32 texStart;
    u8 pad20[0x18];
    s16 max;
    u8 pad3A[0xE];
    f32 alpha;
    f32 width;
} RibbonObj;

typedef struct RibbonTrail {
    u8 pad0[0x38];
    Vec_E1D48 *points;
    s16 count;
    s16 head;
} RibbonTrail;

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifoF.s16 = x;
    GXWGFifoF.s16 = y;
    GXWGFifoF.s16 = z;
}

static inline void GXPosition2s16(s16 x, s16 y) {
    GXWGFifoF.s16 = x;
    GXWGFifoF.s16 = y;
}

/* Texture length covered by a segment len widths long. */
static inline f32 Ribbon_TexLength(f32 len) {
    return 0.4f * len;
}

void fxTrailBoltDraw(RibbonObj *obj, RibbonTrail *trail, Vec_E1D48 *dir) {
    Vec_E1D48 normal;
    Vec_E1D48 left;
    Vec_E1D48 right;
    Vec_E1D48 delta;
    Vec_E1D48 *pn = &normal;
    Vec_E1D48 *pl = &left;
    Vec_E1D48 *pr = &right;
    Vec_E1D48 *pd = &delta;
    f32 width;
    f32 s0;
    f32 s1;
    u8 alpha;
    s32 i;
    s32 side;
    s32 cur;
    s32 next;
    s32 n;

    if (trail->count == obj->max) {
        cur = (trail->head + 1) % obj->max;
        n = trail->count - 1;
        GXBegin(0x98, 0, trail->count * 2);
    } else {
        cur = 0;
        n = trail->count;
        GXBegin(0x98, 0, (trail->count + 1) * 2);
    }
    width = 2.0f * obj->width;
    side = 0;
    for (i = 0; i < n; i++) {
        next = (cur + 1) % obj->max;
        Trail_VecSub(&trail->points[cur], &trail->points[next], pd);
        Trail_VecNormalize(&delta, pr);
        Trail_VecCross(pr, dir, pl);
        Trail_VecNormalize(&left, pn);
        Trail_VecScale(pn, pl, obj->width);
        Trail_VecScale(pn, pr, -obj->width);
        Trail_VecAdd(pl, &trail->points[cur], pl);
        Trail_VecAdd(pr, &trail->points[cur], pr);
        cur = next;
        if (!(side++ & 1)) {
            f32 len = PSVECMag(&delta) / width;
            s0 = obj->texStart;
            s1 = 0.4f * Ribbon_TexLength(len);
            s1 = s0 + (s1 < 0.0f ? 0.0f : s1 > 0.4f ? 0.4f : s1);
        }
        alpha = obj->alpha * (255.0f * ((f32)i / (f32)(trail->count - 1)));
        GXPosition3s16(16.0f * left.x, 16.0f * left.y, 16.0f * left.z);
        GXColor4u8(0, 0, 0, alpha);
        GXTexCoord2f32(s0, 0.0f);
        GXPosition3s16(16.0f * right.x, 16.0f * right.y, 16.0f * right.z);
        GXColor4u8(0, 0, 0, alpha);
        GXTexCoord2f32(s0, 1.0f);
        s0 = s1 - s0;
        s1 = s1 - s0;
        s0 = s0 + s1;
    }
    Trail_VecScale(&normal, pl, obj->width);
    Trail_VecScale(&normal, pr, -obj->width);
    Trail_VecAdd(&left, &trail->points[next], pl);
    Trail_VecAdd(pr, &trail->points[next], pr);
    GXPosition3s16(16.0f * left.x, 16.0f * left.y, 16.0f * left.z);
    GXColor4u8(0, 0, 0, 0);
    GXTexCoord2f32(s0, 0.0f);
    GXPosition3s16(16.0f * right.x, 16.0f * right.y, 16.0f * right.z);
    GXColor4u8(0, 0, 0, 0);
    GXTexCoord2f32(s0, 1.0f);
}

void fxTrailBoltFree(char *arg0) {
    heapFree(mainHeap, *(s32 *)(arg0 + 0x34));
    taskDelete(arg0);
}

void *fxTrailParticleCreate(char *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *r = (char *)taskCreate(0x10, fxTrailParticleTask, 0x64);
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

extern void fxTrailParticleAdd();
s32 fxTrailParticleTask(E2434Obj *o, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            o->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            E2434Glob *g = (E2434Glob *)sysWork;
            if (g->msg == 0x3E9) {
                o->state = 0xF1;
                return 1;
            }
            if (g->msgTarget == o->targetNo && g->msg == o->stopMsg) {
                o->state = 0xF1;
                taskReply();
                return 1;
            }
        }
        return 0;
    }
    if (o->state != 0xF1) {
        if (pauseState[0] != 0) {
            return 0;
        }
        if (!(o->flags & 4) && o->ownerModel != o->ref->model) {
            o->state = 0xF1;
        }
        if (o->flags & 8) {
            E2434Ref *r = o->ref;
            if (r != 0 && !(r->actionFlags & 0xC0000000)) {
                o->state = 0xF1;
            }
        }
    }
    switch (o->state) {
    case 0: {
        f32 *py, *pz;
        PSMTXMultVec(o->mtx, o->pos, &o->x);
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
        PSMTXMultVec(o->mtx, o->pos, &o->x);
        if (o->flags & 0x40000) {
            f32 *d = &o->f60->x;
            d[0] = o->x;
            d[1] = *py;
            d[2] = *pz;
        }
        if (--o->delay > 0) {
            break;
        }
        o->state = 2;
    }
    case 2:
        fxTrailParticleAdd(o);
        if (o->flags & 0x40000) {
            f32 *d = &o->f60->x;
            d[0] = o->x;
            d[1] = o->y;
            d[2] = o->z;
        }
        if (o->life > -1) {
            if (--o->life < 0) {
                o->state = 0xF1;
            }
        }
        break;
    case 0xF1:
        if (o->flags & 0x40000) {
            o->f5C->f14 = 1;
        }
        taskDelete(o);
        break;
    }
    return 0;
}

extern void PSMTXMultVec(void *, f32 *, f32 *);
extern f32 PSVECMag(void *);
extern void fxTrailParticleAddGenerator(void *);
extern void fxTrailParticleAddParticle(void *);
void fxTrailParticleAdd(E2718 *s) {
    u32 i;
    s32 k;
    void *mtx;
    f32 one = 1.0f;
    f32 step, t, u;
    f32 len;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];

    mtx = s->obj;
    step = one / s->n;
    t = step;
    PSMTXMultVec(mtx, s->a, pos);
    for (i = 0; i < s->n; i++) {
        u = one - t;
        Trail_VecScale((Vec_E1D48 *)s->c, (Vec_E1D48 *)&v, u * u / 2);
        Trail_VecScale((Vec_E1D48 *)s->b, (Vec_E1D48 *)&d, u * t + 0.5f);
        Trail_VecScale((Vec_E1D48 *)&pos, (Vec_E1D48 *)&w, t * t / 2);
        Trail_VecAdd((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, (Vec_E1D48 *)&d);
        Trail_VecAdd((Vec_E1D48 *)&d, (Vec_E1D48 *)&w, (Vec_E1D48 *)&v);
        Trail_VecSub((Vec_E1D48 *)&v, (Vec_E1D48 *)s->p, (Vec_E1D48 *)&d);
        len = PSVECMag(d);
        for (k = 0; len > s->step; k++) {
            if (k == 0) {
                Trail_VecNormalize((Vec_E1D48 *)&d, (Vec_E1D48 *)&v);
                Trail_VecScale((Vec_E1D48 *)&v, (Vec_E1D48 *)&d, s->step);
            }
            Trail_VecAdd((Vec_E1D48 *)s->p, (Vec_E1D48 *)&d, (Vec_E1D48 *)s->p);
            if (s->flags & 0x10000) {
                fxTrailParticleAddParticle(s);
            } else {
                fxTrailParticleAddGenerator(s);
            }
            len -= s->step;
        }
        t += step;
    }
    Trail_VecCopy((Vec_E1D48 *)s->b, (Vec_E1D48 *)s->c);
    Trail_VecCopy((Vec_E1D48 *)&pos, (Vec_E1D48 *)s->b);
}

void fxTrailParticleAddGenerator(void *arg0) {
    void *psStartGenerator(s16, s16, s16);
    void *temp_r3;

    temp_r3 = psStartGenerator(M2C_FIELD(arg0, s16 *, 0x50), M2C_FIELD(arg0, s16 *, 0x52), M2C_FIELD(arg0, s16 *, 0x54));
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, f32 *, 0x24) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
        M2C_FIELD(temp_r3, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        M2C_FIELD(temp_r3, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    }
}

void fxTrailParticleAddParticle(void *arg0) {
    void *psStartParticle(s16, s16, s16);
    void *temp_r3;

    temp_r3 = psStartParticle(M2C_FIELD(arg0, s16 *, 0x50), M2C_FIELD(arg0, s16 *, 0x52), M2C_FIELD(arg0, s16 *, 0x54));
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    }
}

s32 fxFlareTask(u8 *obj, u32 arg1);
void fxFlareFree(char *arg0);
void fxFlareGXProc(void *arg0, u32 arg1);
s32 fxFlareTask(u8 *obj, u32 arg1);
void fxFlareFree(char *arg0);
#pragma scheduling on
void *fxFlareCreate(int arg0, int arg1, int arg2) {
    int size;
    int id;
    PoolNode *n;
    PoolHead *h;
    PoolNode *c;

    h = (PoolHead *)taskCreate(0x10, (void *)fxFlareTask, 0x40);
    if (h == 0) {
        return 0;
    }
    id = GObj_Create(0xA073, 0x1E, 0);
    GObj_SetupGXLink(id, (void *)fxFlareGXProc, 0x2C, 0);
    size = Pool_NodesSize(arg2);
    n = (PoolNode *)heapAlloc(mainHeap, size);
    GObj_InitUserData((void *)id, 0xA, (void *)fxFlareFree, h);
    memset(h, 0, 0x40);
    memset(n, 0, size);
    h->a14 = arg0;
    h->a0 = arg1;
    Pool_InitList(h);
    h->a1C = n;
    h->a18 = id;
    h->a20 = arg2;
    for (; arg2 > 0; arg2--) {
        c = n++;
        Pool_AddNode(h, c);
        c->owner = h;
        c->tag = -1;
    }
    return h;
}
#pragma scheduling reset
s32 fxFlareTask(u8 *obj, u32 arg1) {
    u8 *n;
    u8 *e;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)(obj + 4) = 0xF1;
            return 1;
        }
        if ((*(u32 *)obj & 0x80) && (arg1 & 0x800) && *(s32 *)(sysWork + 0x54) == 0) {
            if (*(s32 *)(sysWork + 0x58) == 0x3F3) {
                *(u32 *)obj |= 0x10000;
            }
            if (*(s32 *)(sysWork + 0x58) == 0x3F2) {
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
            fxTexInitObj(e + 0x10, (A9E4C)*(s32 *)(*(u8 **)(obj + 0x14) + 4), *(s16 *)(e + 0x30), 0);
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
void fxFlareGXProc(void *arg0, u32 arg1) {
    typedef struct B { u8 p0[0xC]; f32 x0, x1, y0, y1; u8 p1[8]; u8 *a; u8 *b; } B;
    typedef struct O { u8 p[0x10]; u8 tex[0x20]; s16 w; s16 h; f32 f34; Col800DD07C c38; } O;
    typedef struct N { O *obj; void *u; struct N *next; } N;
    typedef struct E {
        u32 flags;
        s32 f4;
        u8 p8[8];
        N *list;
        u8 pad[0x10];
        union { Vec_E1D48 v; Vec_E1D48 *p; f32 (*m)[4]; } pos;
        f32 px;
        f32 py;
    } E;
    extern void fxFlareSetupGX(void);
    extern void GXSetTevColor(s32, Col800DD07C);
    extern void fxFlareDrawPartRot(O *, Vec_E1D48 *, s32);
    extern void fxFlareDrawPart(O *, Vec_E1D48 *);
    extern void HSD_StateInvalidate(s32);
    extern f32 fxFlareGetVisible(E *, Vec_E1D48 *, B *);
    f32 p[3];
    f32 pos[3];
    f32 center[3];
    f32 point[3];
    Col800DD07C color;
    E *e = *(E **)((u8 *)arg0 + 0x2C);
    E *e2 = e;
    B *b;
    f32 cx, cy, len, d, ax, ay, v28, v27, f31;
    f32 dx, dy;
    O *o;
    N *n;

    if (arg1 == 2 && e->f4 != 0 && !(e->flags & 0x10000)) {
        if (e->flags & 0x20000) {
            p[0] = e->pos.v.x;
            p[1] = e->pos.v.y;
            p[2] = e->pos.v.z;
        } else if (e->flags & 0x40000) {
            p[0] = e->pos.v.x;
            p[1] = e->pos.v.y;
            p[2] = e->pos.v.z;
        } else if (e->flags & 0x80000) {
            f32 (*m)[4] = e->pos.m;
            p[0] = m[0][3];
            p[1] = m[1][3];
            p[2] = m[2][3];
        }
        b = (B *)camGetCObj(0);
        fxProject((char *)&e2->px, (char *)b, p);
        if (e->px < b->x0 || e->px > b->x1) {
            return;
        }
        if (e->py < b->y0 || e->py > b->y1) {
            return;
        }
        Trail_VecSub((Vec_E1D48 *)(b->a + 0xC), (Vec_E1D48 *)(b->b + 0xC), (Vec_E1D48 *)&center);
        Trail_VecSub((Vec_E1D48 *)(b->a + 0xC), (Vec_E1D48 *)&p, (Vec_E1D48 *)&point);
        Trail_VecNormalize((Vec_E1D48 *)&center, (Vec_E1D48 *)&center);
        Trail_VecNormalize((Vec_E1D48 *)&point, (Vec_E1D48 *)&point);
        if (Trail_VecDot((Vec_E1D48 *)&center, (Vec_E1D48 *)&point) < 0.0f) {
            return;
        }
        f31 = fxFlareGetVisible(e2, (Vec_E1D48 *)&p, b);
        if (f31 <= 0.0f) {
            return;
        }
        cx = (b->x0 + b->x1) / 2.0f;
        cy = (b->y0 + b->y1) / 2.0f;
        ax = __abs((s32)(e2->px - cx));
        ay = __abs((s32)(e2->py - cy));
        if (0.75f * ax > ay) {
            d = cx - (30.0f + b->x0);
            len = ax;
        } else {
            d = cy - (30.0f + b->y0);
            len = ay;
        }
        if (e->px < 30.0f + b->x0 || e->px > b->x1 - 30.0f ||
            e->py < 30.0f + b->y0 || e->py > b->y1 - 30.0f) {
            v28 = 1.0f - (len - d) / 30.0f;
        } else {
            v28 = len / d;
        }
        v27 = 1.0f - len / (30.0f + d);
        v27 = v27 < 0.4f ? 0.4f : v27;
        center[0] = cx;
        center[1] = cy;
        center[2] = 0.0f;
        point[0] = e->px;
        point[1] = e->py;
        point[2] = 0.0f;
        vec2Lerp((Vec_E1D48 *)&center, (Vec_E1D48 *)&center, (Vec_E1D48 *)&point, 2.0f);
        fxFlareSetupGX();
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 0, 3, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        n = e->list;
        o = n->obj;
        vec2Lerp((Vec_E1D48 *)&pos, (Vec_E1D48 *)&center, (Vec_E1D48 *)&point, o->f34);
        GXLoadTexObj(o->tex, 0);
        GXSetTevOrder(0, 0, 0, 4);
        color = o->c38;
        color.a = f31 * (color.a * v27);
        GXSetTevColor(1, color);
        dx = e->px - cx;
        dy = e->py - cy;
        fxFlareDrawPartRot(o, (Vec_E1D48 *)&pos, mathAtan2(dy, dx));
        n = n->next;
        while ((u32)(o = n->obj) != 1) {
            vec2Lerp((Vec_E1D48 *)&pos, (Vec_E1D48 *)&center, (Vec_E1D48 *)&point, o->f34);
            GXLoadTexObj(o->tex, 0);
            GXSetTevOrder(0, 0, 0, 4);
            color = o->c38;
            color.a = f31 * (color.a * v28);
            GXSetTevColor(1, color);
            fxFlareDrawPart(o, (Vec_E1D48 *)&pos);
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

extern f32 lbl_802014F0;
extern f32 lbl_802014F4;
extern f32 lbl_802014F8;
f32 fxFlareGetVisible(char *arg0, f32 *arg1, char *arg2) {
    f32 m[3][4];
    f32 v[3];
    f32 res = 1.0f;
    s16 x = *(f32 *)(arg0 + 0x30);
    s16 y = *(f32 *)(arg0 + 0x34);
    u32 ref = 16777215.0f * *(f32 *)(arg0 + 0x38);
    f32 len;
    f32 r;
    s32 i;
    s32 ang;
    u32 z;

    HSD_CObjGetViewingMtx(arg2, m);
    v[0] = v[2] = 0.0f;
    v[1] = *(f32 *)(arg0 + 0x3C);
    PSMTXMultVecSR(m, v, v);
    v[0] += arg1[0];
    v[1] += arg1[1];
    v[2] += arg1[2];
    fxProject((char *)v, arg2, v);
    v[0] -= *(f32 *)(arg0 + 0x30);
    v[1] -= *(f32 *)(arg0 + 0x34);
    v[2] = 0.0f;
    len = PSVECMag(v);
    GXPeekZ(x, y, &z);
    if (z < ref && __abs((s32)(z - ref)) > 1000) {
        res -= 0.1f;
    }
    r = len / 2.0f;
    for (i = 0; i < 4; i++) {
        s16 px;
        s16 py;
        ang = i * 0x4000 + 0x2000;
        px = x + (s16)(r * sinTable[(((ang + 2) >> 2) + 0x1000) & 0x3FFF]);
        py = y + (s16)(r * sinTable[((ang + 2) >> 2) & 0x3FFF]);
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
        s16 px;
        s16 py;
        ang = i * 0x2000;
        px = x + (s16)(len * sinTable[(((ang + 2) >> 2) + 0x1000) & 0x3FFF]);
        py = y + (s16)(len * sinTable[((ang + 2) >> 2) & 0x3FFF]);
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
void fxFlareSetupGX(void) {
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
    fogOff();
}

extern f32 lbl_80201478;
extern f32 lbl_8020147C;

void fxFlareDrawPart(s16 *arg0, f32 *arg1) {
    u8 *cobj = (u8 *)HSD_CObjGetCurrent();
    s16 h = arg0[0x32 / 2] / 2;

    GXBegin(0x98, 0, 4);
    GXPosition2s16((s16)arg1[0] - h, (s16)arg1[1] - h);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2s16((s16)arg1[0] + h, (s16)arg1[1] - h);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2s16((s16)arg1[0] - h, (s16)arg1[1] + h);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2s16((s16)arg1[0] + h, (s16)arg1[1] + h);
    GXTexCoord2f32(1.0f, 1.0f);
}

void fxFlareDrawPartRot(s16 *arg0, f32 *arg1, s32 arg2) {
    u8 *cobj = (u8 *)HSD_CObjGetCurrent();
    s16 size = arg0[0x32 / 2];
    f32 r = size / 2.0f;
    s16 dx;
    s16 dy;

    GXBegin(0x98, 0, 4);
    dx = r * sinTable[(((arg2 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((arg2 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)arg1[0] + dx, (s16)arg1[1] + dy);
    GXTexCoord2f32(0.0f, 0.0f);
    dx = r * sinTable[(((arg2 + 0x4000 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((arg2 + 0x4000 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)arg1[0] + dx, (s16)arg1[1] + dy);
    GXTexCoord2f32(1.0f, 0.0f);
    dx = r * sinTable[(((arg2 + 0xC000 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((arg2 + 0xC000 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)arg1[0] + dx, (s16)arg1[1] + dy);
    GXTexCoord2f32(0.0f, 1.0f);
    dx = r * sinTable[(((arg2 + 0x8000 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((arg2 + 0x8000 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)arg1[0] + dx, (s16)arg1[1] + dy);
    GXTexCoord2f32(1.0f, 1.0f);
}

void fxFlareFree(char *arg0) {
    heapFree(mainHeap, *(s32 *)(arg0 + 0x1C));
    taskDelete(arg0);
}

void *fxSpriteCreate(s32 a, s32 b, s32 c) {
    extern void fxSpriteGXProc(void);
    extern void fxSpriteFree(void);
    void *heapAlloc(void *, s32);
    s32 GObj_Create(s32, s32, s32);
    void GObj_SetupGXLink(s32, void *, s32, s32);
    void GObj_InitUserData(s32, s32, void *, void *);
    s32 h;
    s32 *p = heapAlloc(mainHeap, 0x1C);
    if (p == 0) {
        return 0;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, (void *)fxSpriteGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x75, (void *)fxSpriteFree, p);
    memset(p, 0, 0x1C);
    p[0] = a;
    p[1] = 0;
    p[2] = h;
    p[3] = b;
    p[4] = c;
    return p;
}

void fxSpriteSetupGX(s32 arg0) {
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
    fogOff();
}

void fxSpriteGXProc(void *arg0, u32 arg1) {
    extern void fxSpriteSetupGX();
    extern void PSMTXIdentity();
    extern void PSMTXTranspose();
    extern void GXSetVtxDesc();
    extern void GXClearVtxDesc();
    extern void GXSetVtxAttrFmt();
    extern void GXSetTevColor();
    extern void GXLoadPosMtxImm();
    extern void GXSetCurrentMtx();
    extern void GXLoadTexMtxImm();
    extern void HSD_StateInvalidate();
    extern void HSD_CObjGetViewingMtx();
    extern void fxTexLoad();
    extern s32 HSD_CObjGetCurrent();
    Sprite800E *sprite = *(Sprite800E **)((u8 *)arg0 + 0x2C);
    V3 pos;
    Vec_E1D48 right;
    Vec_E1D48 up;
    Col800DD07C color = { 0, 0, 0, 0 };
    f32 m[3][4];
    Vec_E1D48 *pright = &right;
    Vec_E1D48 *pup = &up;
    f32 size;
    s32 cobj;

    cobj = HSD_CObjGetCurrent();
    if (arg1 == 2) {
        fxSpriteSetupGX(sprite->flags);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fxTexLoad(sprite->tex->tobj, 0, 0, 0);
        PSMTXIdentity(m);
        GXLoadTexMtxImm(m, 0x1E, 1);
        HSD_CObjGetViewingMtx(cobj, m);
        GXLoadPosMtxImm(m, 0);
        GXSetCurrentMtx(0);
        Trail_MtxGetTranslate(sprite->mtx, (Vec_E1D48 *)&pos);
        size = sprite->size / 2;
        color.a = sprite->alpha;
        GXSetTevColor(1, color);
        GXBegin(0x98, 0, 4);
        PSMTXTranspose(m, m);
        right.x = m[0][0];
        right.y = m[1][0];
        right.z = m[2][0];
        up.x = m[0][1];
        up.y = m[1][1];
        up.z = m[2][1];
        if (sprite->flags & 0x10000) {
            Trail_VecScale(pright, pright, -size);
        } else {
            Trail_VecScale(pright, pright, size);
        }
        if (sprite->flags & 0x20000) {
            Trail_VecScale(pup, pup, -size);
        } else {
            Trail_VecScale(pup, pup, size);
        }
        GXPosition3f32(pos.x - right.x + up.x, pos.y - right.y + up.y, pos.z - right.z + up.z);
        GXWGFifoF.f32 = 0.0f;
        GXWGFifoF.f32 = 0.0f;
        GXPosition3f32(pos.x + right.x + up.x, pos.y + right.y + up.y, pos.z + right.z + up.z);
        GXWGFifoF.f32 = 1.0f;
        GXWGFifoF.f32 = 0.0f;
        GXPosition3f32(pos.x - right.x - up.x, pos.y - right.y - up.y, pos.z - right.z - up.z);
        GXWGFifoF.f32 = 0.0f;
        GXWGFifoF.f32 = 1.0f;
        GXPosition3f32(pos.x + right.x - up.x, pos.y + right.y - up.y, pos.z + right.z - up.z);
        GXWGFifoF.f32 = 1.0f;
        GXWGFifoF.f32 = 1.0f;
        HSD_StateInvalidate(-1);
    }
}

void fxSpriteFree(s32 arg0) {
    extern char mainHeap[];
    void heapFree(void *, s32);
    heapFree(mainHeap, arg0);
}
