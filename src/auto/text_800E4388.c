/* 0x800E4388-0x800E7A18. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80013358.h"
#include "auto/text_8003CC08.h"
#include "auto/text_800C5380.h"
#include "auto/text_800E4388.h"
#include "game/eft_main.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "string.h"

typedef struct FxSegA {
    u32 flags; u8 pad4[0x28]; f32 unk2C; u8 pad30[8]; f32 **nodes; f32 *unk3C; f32 *lens; s16 count; u8 pad46[4]; s16 unk4A; u8 pad4C[8]; f32 unk54; f32 unk58; f32 unk5C; f32 unk60;
} FxSegA;
typedef struct FxSegB {
    s16 unk0; s16 unk2; u8 pad4[0xC]; FxSegA *owner; f32 speed; f32 unk18; u32 unk1C; f32 *unk20; f32 *unk24; f32 *unk28; f32 unk2C; f32 unk30; f32 unk34; s16 *unk38; s16 maxPoints; s16 count; s16 head;
} FxSegB;

typedef struct E5B4C_It { s16 a; s16 b; u8 p0[0x10]; f32 speed; f32 f18; s32 i1C; f32 *p20; f32 *p24; f32 *p28; f32 f2C; f32 f30; u8 p1[4]; s16 *p38; u8 p2[2]; s16 count; s16 head; } E5B4C_It;
typedef struct E5B4C_Node { E5B4C_It *it; u8 p[4]; struct E5B4C_Node *next; } E5B4C_Node;
typedef struct E5B4C_Obj0 { u8 p[0x108]; u32 v108; } E5B4C_Obj0;
typedef struct E5B4C_Obj { u32 flags; s32 state; u8 p0[8]; E5B4C_Node *list; HSD_GObj *gobj; E5B4C_Obj0 *o18; s32 targetNo; u32 ownerModel; u8 p1[0x1C]; f32 *buf; s16 n44; u8 p2[10]; f32 maxSpeed; u8 p3[0x10]; s16 interval; s16 timer; u32 u68; u32 u6c; } E5B4C_Obj;

void *fxBoltAddBranch();
typedef struct E5Node {
    s16 f0;
    s16 f2;
    u8 pad4[0xC];
    void *owner;
    u8 pad14[0xC];
    f32 *f20;
    f32 *f24;
    void *f28;
    u8 pad2C[4];
    f32 f30;
    u8 pad34[4];
    void *f38;
    s16 maxPoints;
    s16 count;
} E5Node;
typedef struct E5List { E5Node *node; u8 pad[4]; struct E5List *next; } E5List;
typedef struct E5Owner {
    u8 pad[0x10];
    E5List *list;
    u8 pad14[4];
    Chr *src;
    u8 pad1c[4];
    u32 ownerModel;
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

/* Random integer from lo up to hi. */
#define randRangeInt(lo, hi) ((lo) + ((hi) - (lo)) * (u16)HSD_Rand() / 65536)

/* Random value between lo and hi. */
static inline f32 randRange_E4C50(f32 hi, f32 lo) {
    return lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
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
    f32 len = PSVECMag((Vec *) in);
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

static inline void vecCross_E53D0(BoltVec *a, BoltVec *b, BoltVec *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Vector from point b to point a. */
static inline void vecSubPoints_E53D0(BoltPoint *a, BoltPoint *b, BoltVec *out) {
    out->x = ((f32 *)&a->pos)[0] - ((f32 *)&b->pos)[0];
    out->y = ((f32 *)&a->pos)[1] - ((f32 *)&b->pos)[1];
    out->z = ((f32 *)&a->pos)[2] - ((f32 *)&b->pos)[2];
}

/* Offset a vector by a point's position. */
static inline void vecAddPoint_E53D0(BoltVec *a, BoltPoint *pt, BoltVec *out) {
    out->x = a->x + ((f32 *)&pt->pos)[0];
    out->y = a->y + ((f32 *)&pt->pos)[1];
    out->z = a->z + ((f32 *)&pt->pos)[2];
}

/* Translation column of a 3x4 matrix. */
static inline void mtxGetPos_E61FC(f32 *m, BoltVec *out) {
    out->x = m[3];
    out->y = m[7];
    out->z = m[11];
}

/* Point out at the front of a buffer as an array; returns what is left after it. */
static inline u8 *assignArray_E5F70(void **out, u8 *buf, s32 count, u32 size) {
    *out = buf;
    return buf + count * size;
}

/* Same for an array with one element per point of a node. */
static inline u8 *assignNodeArray_E5F70(E5Owner *owner, void **out, u8 *buf, u32 size) {
    return assignArray_E5F70(out, buf, owner->f48, size);
}

/* Reset the nodes from *it on and share out the buffer among them. */
static inline void walkNodes_E5F70(E5Owner *owner, E5List **it, u8 *buf) {
    E5Node *n;

    for (; (n = (*it)->node) != (E5Node *)1; *it = (*it)->next) {
        n->f0 = 1;
        n->f2 = 0;
        n->owner = owner;
        buf = assignNodeArray_E5F70(owner, (void **)&n->f20, buf, sizeof(f32));
        buf = assignNodeArray_E5F70(owner, (void **)&n->f24, buf, sizeof(f32));
        buf = assignNodeArray_E5F70(owner, (void **)&n->f28, buf, sizeof(f32));
        buf = assignNodeArray_E5F70(owner, (void **)&n->f38, buf, sizeof(s16));
        n->f24[0] = randRange_E4C50(180.0f, -180.0f);
        n->f30 = 1.0f;
        n->maxPoints = owner->f48;
        n->count = 1;
    }
}


/* Limit t to the range 0 to 1. */
static inline f32 clamp01_E6E2C(f32 t) {
    return t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}

/* Y axis column of a 3x4 matrix. */
static inline void mtxGetAxisY_E6E2C(f32 *m, BoltVec *out) {
    out->x = m[1];
    out->y = m[5];
    out->z = m[9];
}

/* Set the three axis columns of a 3x4 matrix. */
static inline void mtxSetAxes_E6E2C(f32 (*m)[4], BoltVec *x, BoltVec *y, BoltVec *z) {
    m[0][0] = x->x;
    m[1][0] = x->y;
    m[2][0] = x->z;
    m[0][1] = y->x;
    m[1][1] = y->y;
    m[2][1] = y->z;
    m[0][2] = z->x;
    m[1][2] = z->y;
    m[2][2] = z->z;
}

/* Length of segment i, measured the first time it is needed. */
static inline f32 segLength_E61FC(FxSegA *a, u32 i) {
    f32 from[3];
    f32 to[4];
    f32 len;
    if (0.0f != a->lens[i]) {
        return a->lens[i];
    }
    mtxGetPos_E61FC(a->nodes[i], (BoltVec *)&from);
    mtxGetPos_E61FC(a->nodes[i + 1], (BoltVec *)&to);
    vecSub_E4768((BoltVec *)&to, (BoltVec *)&from, (BoltVec *)&from);
    len = PSVECMag((Vec *) from);
    a->lens[i] = len;
    return len;
}

/* Texture length covered by a segment len widths long. */
static inline f32 texLength_E53D0(f32 len) {
    return 0.4f * len;
}

typedef union GXWGPipeF {
    u8 u8;
    s16 s16;
    f32 f32;
} GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

static inline void GXPosition3s16_E53D0(s16 x, s16 y, s16 z) {
    GXWGFifoF.s16 = x;
    GXWGFifoF.s16 = y;
    GXWGFifoF.s16 = z;
}

static inline void GXColor4u8_E53D0(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifoF.u8 = r;
    GXWGFifoF.u8 = g;
    GXWGFifoF.u8 = b;
    GXWGFifoF.u8 = a;
}

static inline void GXTexCoord2f32_E53D0(f32 s, f32 t) {
    GXWGFifoF.f32 = s;
    GXWGFifoF.f32 = t;
}

/* Random angle within the owner's spread, to either side. */
static inline void randSpread_E4C50(u8 *owner, f32 *ang) {
    f32 range = *(f32 *)(owner + 0x80);
    *ang = -range + (range - -range) * (f32)(s32)HSD_Rand() / 65536.0f;
}

/* Unlink a bolt and all of its points and free them. */
static inline void releaseBolt_E4C50(void **bolt) {
    void **ent;
    void **prev;
    void **e;
    void **next;
    void **h;
    void **n;
    n = (void **)bolt[8];
    while ((e = (void **)n[0]) != (void **)1) {
        prev = (void **)e[1];
        next = (void **)e[2];
        prev[2] = next;
        next[1] = prev;
        poolFree_E4C50((void **) fxBoltEntryPool, e);
        n = (void **)n[2];
    }
    {
        void **boltPrev = (void **)bolt[2];
        void **boltNext = (void **)bolt[3];
        ent = bolt - 1;
        boltPrev[2] = boltNext;
        boltNext[1] = boltPrev;
        h = (void **) fxBoltPool;
        ent[0] = *h;
        *h = ent;
    }
}

E4388 *fxBoltCreate(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, u32 arg4) {
    HSD_GObj *h;
    E4388 *p = (E4388 *)taskCreateFromPool(0x10, (s32)fxBoltTask, (AllocNode **)fxBoltTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0xA074, 0xA, 0);
    GObj_SetupGXLink(h, fxBoltGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x74, fxBoltFree, p);
    memset(p, 0, 0x90);
    p->unk4 = 1;
    p->unk8 = &p->unk4;
    p->unkC = &p->unk4;
    p->flags = arg0;
    p->unk10 = arg2;
    p->gobj = h;
    p->owner = arg1;
    if (arg1 != NULL) {
        p->targetNo = arg1[5] + 1;
    }
    if (arg3 != 0) {
        p->posMtx = arg3;
    }
    if (arg4 != 0) {
        p->dirMtx = arg4;
    }
    p->spreadMin = 0;
    p->spreadMax = 0x8000;
    p->bendAngle = 65.0f;
    p->perShot = 1;
    return p;
}

s32 fxBoltTask(u8 *p, u32 flags) {
    u8 *q;
    s32 i;
    s16 v;
    s32 w;
    u32 k;
    if (flags != 0) {
        if (flags & 1) {
            HSD_GObjFree((HSD_GObj *) (*(void **)(p + 0x20)));
            taskReply();
            return 1;
        }
        if (flags & 0x800) {
            SysWork *g = &sysWork;
            if (g->msg == 0x3E9) {
                HSD_GObjFree((HSD_GObj *) (*(void **)(p + 0x20)));
                taskReply();
                return 1;
            }
            if (g->msgTarget == *(s16 *)(p + 0x28) && g->msg == *(s16 *)(p + 0x2A)) {
                *(s16 *)(p + 0x84) = 0;
                *(u32 *)p |= 0x800000;
                return 1;
            }
        }
        return 0;
    }
    if (pauseState.active != 0) {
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
            *(f32 *)(p + 0x6C) = 0.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(f32 *)(p + 0x74) = 0.0f;
        } else {
            PSMTXMultVecSR(*(void **)(p + 0x44), (Vec *) (p + 0x54), (Vec *) (p + 0x6C));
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
            PSMTXMultVecSR(*(void **)(p + 0x44), (Vec *) (p + 0x54), (Vec *) (p + 0x6C));
        }
        while (*(s16 *)(p + 0x84) != 0 && (v = *(s16 *)(p + 0x88) - 1, *(s16 *)(p + 0x88) = v, v < 0)) {
            *(s16 *)(p + 0x88) = *(s16 *)(p + 0x86);
            for (i = 0; i < *(s16 *)(p + 0x8C); i++) {
                fxBoltAddBranch(p, 0, p + 0x2C);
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
        fxBoltUpdateBranch((s32 *)k);
        q = *(u8 **)(q + 8);
        i++;
    }
    if (*(s16 *)(p + 0x84) == 0 && i == 0) {
        HSD_GObjFree((HSD_GObj *) (*(void **)(p + 0x20)));
    }
    return 0;
}

void *fxBoltAddBranch(u8 *owner, Bolt *parent, BoltParam *param) {
    Bolt *bolt;
    BoltPoint *ent;
    s32 i;
    BoltPoint *prev;
    BoltPoint *start;
    BoltVec dir;
    s32 n;
    BoltPoint *pt;

    bolt = poolAlloc_E4768((void **) fxBoltPool);
    if (bolt == NULL) {
        return NULL;
    }
    memset(bolt, 0, 0x70);
    (*(Bolt **)(owner + 0xC))->self = (Bolt *)&bolt->self;
    bolt->self = bolt;
    bolt->prev = (Bolt *)(owner + 4);
    bolt->next = *(Bolt **)(owner + 0xC);
    *(void **)(owner + 0xC) = &bolt->self;
    bolt->state = 0;
    bolt->owner = owner;
    bolt->parent = parent;
    bolt->alpha = 1.0f;
    bolt->list = (BoltPoint *)1;
    bolt->listPrev = (BoltPoint *)&bolt->list;
    bolt->points = (BoltPoint *)&bolt->list;
    if (parent == NULL) {
        s32 max = param->max;
        s32 lo = max / 2;
        n = randRangeInt(lo, max);
        if (n < 2) {
            n = 2;
        }
        bolt->param.max = n;
        bolt->param.step = param->step;
        bolt->param.unk8 = param->unk8;
        bolt->param.length = param->length;
        bolt->param.branchRate = param->branchRate;
        for (i = 0; i < bolt->param.max;) {
            ent = poolAlloc_E4768((void **) fxBoltEntryPool);
            if (ent == NULL) {
                bolt->param.max = i;
                break;
            }
            i++;
            bolt->points->prev = ent;
            ent->self = ent;
            ent->prev = (BoltPoint *)&bolt->list;
            ent->next = bolt->points;
            bolt->points = ent;
        }
        if (i < 2) {
            fxBoltRemoveBranch(bolt);
            return NULL;
        }
        start = bolt->points->self;
        vecCopy_E4768((BoltVec *)(owner + 0x60), &start->pos);
        bolt->param.count = 1;
        mtxFromYDir(bolt->mtx[0], (f32 *)(owner + 0x6C));
        {
            s32 ang = randRangeInt(0, 65536);
            s32 min = *(s32 *)(owner + 0x78);
            vecFromPolar(&dir.x, randRangeInt(min, *(s32 *)(owner + 0x7C)), ang);
        }
        PSMTXMultVecSR(bolt->mtx, (Vec *) &dir, (Vec *) &dir);
        mtxFromYDir(bolt->mtx[0], &dir.x);
    } else {
        s32 max = param->max;
        s32 lo = max / 4;
        n = randRangeInt(lo, max / 2);
        if (n < 2) {
            n = 2;
        }
        bolt->param.max = n;
        bolt->param.step = param->step;
        bolt->param.unk8 = randScaled_E4C50(param->unk8, 0.25f);
        bolt->param.length = randRange_E4C50(param->length, param->length / 4.0f);
        bolt->param.branchRate = 0.6f * param->branchRate;
        for (i = 0; i < bolt->param.max;) {
            ent = poolAlloc_E4768((void **) fxBoltEntryPool);
            if (ent == NULL) {
                bolt->param.max = i;
                break;
            }
            i++;
            bolt->points->prev = ent;
            ent->self = ent;
            ent->prev = (BoltPoint *)&bolt->list;
            ent->next = bolt->points;
            bolt->points = ent;
        }
        if (i < 2) {
            fxBoltRemoveBranch(bolt);
            return NULL;
        }
        pt = parent->points;
        advancePoints_E4C50(&pt, &prev, param->count - 1);
        {
            BoltPoint *dst = bolt->points->self;
            BoltPoint *src = pt->self;
            ((f32 *)&dst->pos)[0] = src->pos.x;
            ((f32 *)&dst->pos)[1] = src->pos.y;
            ((f32 *)&dst->pos)[2] = src->pos.z;
            bolt->param.count = 1;
            dir.x = ((f32 *)&dst->pos)[0] - prev->pos.x;
            dir.y = ((f32 *)&dst->pos)[1] - prev->pos.y;
            dir.z = ((f32 *)&dst->pos)[2] - prev->pos.z;
            mtxFromYDir(bolt->mtx[0], &dir.x);
        }
    }
    return bolt;
}

void fxBoltRemoveBranch(void *arg0) {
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
        h = (void **) fxBoltEntryPool;
        ent[0] = *h;
        *h = ent;
        n = (void **)n[2];
    }
    prev = ((void ***)arg0)[2];
    next = ((void ***)arg0)[3];
    ent = (void **)arg0 - 1;
    prev[2] = next;
    next[1] = prev;
    h = (void **) fxBoltPool;
    ent[0] = *h;
    *h = ent;
}

void fxBoltUpdateBranch(void *arg0) {
    BoltPoint *pt;
    BoltPoint *prev;
    u8 *owner;
    BoltParam *param;
    Bolt *bolt = arg0;
    BoltVec dir;
    BoltVec v;
    f32 ang;
    int i, n;

    owner = bolt->owner;
    param = &bolt->param;
    switch (bolt->state) {
    case 0:
        bolt->state = 1;
    case 1:
        pt = bolt->points;
        advancePoints_E4C50(&pt, &prev, param->count);
        n = randRangeInt(1, param->step);
        for (i = 0; i < n; i++) {
            BoltPoint *from;
            BoltPoint *to;
            randSpread_E4C50(owner, &ang);
            vecFromPolar(&dir.x, (s32)(182.04445f * ang), (s32)(182.04445f * randRange_E4C50(180.0f, -180.0f)));
            PSMTXMultVecSR(bolt->mtx, (Vec *) &dir, (Vec *) &v);
            vecNormalize_E4C50(&v, &dir);
            vecScale_E4C50(&dir, &v, randScaled_E4C50(param->length, 0.5f));
            from = prev->self;
            to = pt->self;
            vecAdd_E4C50(&from->pos, &v, &to->pos);
            if (randf_E4C50() < param->branchRate) {
                fxBoltAddBranch(owner, bolt, param);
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

static GXColor fxBoltAmbient = { 0, 0, 0, 0xFF };
static GXColor fxBoltColor = { 0xFF, 0xFF, 0xFF, 0 };

void fxBoltSetupGX(s32 arg0) {
    s32 sp14[12];
    u32 temp_r3;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, fxBoltAmbient);
    GXSetChanMatColor(0, fxBoltColor);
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
    PSMTXIdentity((f32 (*)[4]) sp14);
    GXLoadTexMtxImm((f32 (*)[4]) sp14, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp14);
    GXLoadPosMtxImm((f32 (*)[4]) sp14, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxBoltDraw(Bolt *bolt, BoltVec *dir);
void fxBoltGXProc(HSD_GObj *gobj, u32 pass) {
    f32 v[3];
    u8 *p = gobj->user_data;
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    if (pass == 2) {
        f32 *a, *b;
        u8 *n;
        fxTexLoad((S9E4C *) (*(s32 *)(*(u8 **)(p + 0x10) + 4)), *(s32 *)(p + 0x14), 0, 0);
        fxBoltSetupGX(*(s32 *)p);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 4);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        b = (f32 *) &cobj->interest->pos;
        a = (f32 *) &cobj->eyepos->pos;
        v[0] = a[0] - b[0];
        v[1] = a[1] - b[1];
        v[2] = a[2] - b[2];
        {
            f32 len = PSVECMag((Vec *) v);
            if (0.0f != len) {
                f32 inv = 1.0f / len;
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
            }
        }
        n = *(u8 **)(p + 0xc);
        while (*(u32 *)n != 1) {
            fxBoltDraw((Bolt *) (*(u32 *)n), (BoltVec *) v);
            n = *(u8 **)(n + 8);
        }
        HSD_StateInvalidate(-1);
    }
}

void fxBoltDraw(Bolt *bolt, BoltVec *dir) {
    u8 *owner = bolt->owner;
    BoltParam *param = &bolt->param;
    BoltPoint *prev;
    BoltPoint *cur;
    BoltPoint *pt;
    BoltPoint *next;
    f32 normal[3];
    f32 left[3];
    f32 right[3];
    f32 delta[3];
    f32 width;
    f32 s0;
    f32 s1;
    u8 alpha;
    s32 i;
    s32 side;

    if (param->count < 2) {
        return;
    }
    width = 2.0f * param->unk8;
    alpha = 255.0f * bolt->alpha;
    GXBegin(0x98, 0, param->count * 2);
    prev = bolt->points;
    cur = prev->next;
    side = 0;
    for (i = 0; i < param->count - 1; i++) {
        pt = prev->self;
        next = cur->self;
        vecSubPoints_E53D0(next, pt, (BoltVec *)&delta);
        vecNormalize_E4C50((BoltVec *)&delta, (BoltVec *)&right);
        vecCross_E53D0((BoltVec *)&right, dir, (BoltVec *)&left);
        vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&normal);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, param->unk8);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -param->unk8);
        vecAddPoint_E53D0((BoltVec *)&left, pt, (BoltVec *)&left);
        vecAddPoint_E53D0((BoltVec *)&right, pt, (BoltVec *)&right);
        if (!(side++ & 1)) {
            f32 len = PSVECMag((Vec *) delta) / width;
            s0 = *(f32 *)(owner + 0x18);
            s1 = 0.4f * texLength_E53D0(len);
            s1 = s0 + (s1 < 0.0f ? 0.0f : s1 > 0.4f ? 0.4f : s1);
        }
        GXPosition3s16_E53D0(16.0f * left[0], 16.0f * left[1], 16.0f * left[2]);
        GXColor4u8_E53D0(0, 0, 0, alpha);
        GXTexCoord2f32_E53D0(s0, 0.0f);
        GXPosition3s16_E53D0(16.0f * right[0], 16.0f * right[1], 16.0f * right[2]);
        GXColor4u8_E53D0(0, 0, 0, alpha);
        GXTexCoord2f32_E53D0(s0, 1.0f);
        s0 = s1 - s0;
        s1 = s1 - s0;
        s0 = s0 + s1;
        prev = cur;
        cur = cur->next;
    }
    pt = prev->self;
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, param->unk8);
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -param->unk8);
    vecAddPoint_E53D0((BoltVec *)&left, pt, (BoltVec *)&left);
    vecAddPoint_E53D0((BoltVec *)&right, pt, (BoltVec *)&right);
    GXPosition3s16_E53D0(16.0f * left[0], 16.0f * left[1], 16.0f * left[2]);
    GXColor4u8_E53D0(0, 0, 0, 0);
    GXTexCoord2f32_E53D0(s0, 0.0f);
    GXPosition3s16_E53D0(16.0f * right[0], 16.0f * right[1], 16.0f * right[2]);
    GXColor4u8_E53D0(0, 0, 0, 0);
    GXTexCoord2f32_E53D0(s0, 1.0f);
}

void fxBoltFree(void *data) {
    void **n;
    void **p;
    for (p = ((void ***) data)[3]; (n = (void **)p[0]) != (void **)1; p = (void **)p[2]) {
        releaseBolt_E4C50(n);
    }
    taskDelete(data);
}

s32 fxSparkTask(E5B4C_Obj *this, u32 arg1);

E59AC *fxSparkCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *head;
    E59AC *p;
    s32 i;
    E59AC_Node *n;
    HSD_GObj *h;
    p = (E59AC *)taskCreateFromPool(0x10, (s32)fxSparkTask, (AllocNode **)fxSparkTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, fxSparkGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0xA, fxSparkFree, p);
    memset(p, 0, 0x70);
    p->unk0 = 0;
    head = &p->unk8;
    p->state = 0;
    p->unk8 = 1;
    p->unkC = (E59AC_Node *)head;
    p->unk10 = (E59AC_Node *)head;
    p->gobj = h;
    p->owner = arg0;
    p->targetNo = arg0[5] + 1;
    p->unk24 = arg1;
    p->unk44 = arg2;
    p->unk48 = arg4;
    p->unk4A = arg4;
    p->unk68 = -1;
    for (i = 0; i < arg3; i++) {
        s32 **l = fxSparkPool;
        s32 *t = *l;
        void *m;
        if (t == NULL) {
            n = NULL;
        } else {
            n = (E59AC_Node *)(t + 1);
            *l = (s32 *)*t;
        }
        if ((m = n) == NULL) break;
        memset(m, 0, 0x44);
        p->unk10->unk4 = (E59AC_Node *)&n->unk4;
        n->unk4 = (E59AC_Node *)n;
        n->unk8 = head;
        n->unkC = p->unk10;
        p->unk10 = (E59AC_Node *)&n->unk4;
        p->unk46++;
    }
    if (p->unk46 == 0) {
        taskDelete(p);
        return NULL;
    }
    return p;
}

void fxSparkInitPath(E5Owner *arg0);
void fxSparkMove(FxSegA *a, FxSegB *b);
s32 fxSparkTask(E5B4C_Obj *this, u32 arg1) {
    s32 i;
    if (arg1 != 0) {
        if (arg1 & 1) {
            this->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            SysWork *g = &sysWork;
            if ((s32)g->msg == 0x3E9) {
                this->state = 0xF1;
                taskReply();
                return 1;
            }
            if (g->msgTarget == this->targetNo && g->msg == this->u6c) {
                this->state = 2;
                taskReply();
                return 1;
            }
        }
        return 0;
    }
    switch (this->state) {
    case 1:
    case 2:
    case 0xF0:
        if (pauseState.active != 0) {
            return 0;
        }
        if (!(this->flags & 4) && this->ownerModel != this->o18->v108) {
            this->state = 0xF0;
        }
    }
    switch (this->state) {
    case 0: {
        E5B4C_It *it;
        E5B4C_Node *n;
        fxSparkInitPath((E5Owner *) this);
        for (n = this->list; (it = n->it) != (E5B4C_It *)1; n = n->next) {
            f32 max, min;
            if (this->flags & 0x10000) {
                it->a = 0;
            }
            max = this->maxSpeed;
            min = max / 2.0f;
            it->speed = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        this->state = 1;
        break;
    }
    case 1: {
        E5B4C_It *it;
        E5B4C_Node *n;
        memset(this->buf, 0, this->n44 * 4);
        if (this->flags & 0x10000) {
            if (++this->timer > this->interval) {
                /* Restart the first idle segment. */
                E5B4C_It *idle;
                E5B4C_Node *node;
                for (node = this->list; (idle = node->it) != (E5B4C_It *)1; node = node->next) {
                    if (idle->a == 0) {
                        f32 max, min;
                        this->timer = 0;
                        idle->a = 1;
                        idle->b = 0;
                        max = this->maxSpeed;
                        min = max / 2.0f;
                        idle->speed = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
                        idle->f18 = 0.0f;
                        idle->i1C = 0;
                        idle->f2C = 0.0f;
                        idle->f30 = 1.0f;
                        idle->count = 1;
                        idle->head = 0;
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
                fxSparkMove((FxSegA *) this, (FxSegB *) it);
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
                fxSparkMove((FxSegA *) this, (FxSegB *) it);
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
        HSD_GObjFree(this->gobj);
        break;
    }
    return 0;
}

void fxSparkInitPath(E5Owner *arg0) {
    E5List *it;
    u32 v;
    u8 *p;
    u32 sz;
    s16 *sp;
    s32 h;
    s32 ofs;
    f32 scale;

    sz = arg0->f44 * sizeof(s32) + arg0->f44 * sizeof(f32) + arg0->f44 * sizeof(f32) + arg0->f48 * (arg0->f46 * sizeof(f32)) + arg0->f48 * (arg0->f46 * sizeof(f32)) + arg0->f48 * (arg0->f46 * sizeof(f32)) + arg0->f48 * (arg0->f46 * sizeof(s16));
    p = (u8 *)heapAlloc((Blk **) mainHeap, sz);
    memset(p, 0, sz);
    arg0->f34 = p;
    p = assignArray_E5F70((void **)&arg0->f38, p, arg0->f44, sizeof(s32));
    p = assignArray_E5F70((void **)&arg0->f3C, p, arg0->f44, sizeof(f32));
    p = assignArray_E5F70((void **)&arg0->f40, p, arg0->f44, sizeof(f32));
    it = arg0->list;
    walkNodes_E5F70(arg0, &it, p);
    if (arg0->src->formFlags & 1) {
        v = (u32) arg0->src->forms[0].model;
        scale = fxSparkScales[arg0->src->type];
    } else if (arg0->src->formFlags & 6) {
        v = (u32) arg0->src->forms[1].model;
        scale = fxSparkBeastScales[arg0->src->type];
    } else {
        if (arg0->src->forms[3].model != NULL) {
            v = (u32) arg0->src->forms[3].model;
        } else {
            v = (u32) arg0->src->forms[1].model;
        }
        scale = fxSparkBeastScales[arg0->src->type];
    }
    arg0->ownerModel = v;
    h = (s32) arg0->src->motion;
    sp = arg0->f4C;
    sp++;
    for (ofs = 0; *sp > 0; ofs += sizeof(f32)) {
        *(s32 *)(arg0->f38 + ofs) = modelGetMappedJointMtx((void *) h, (Model *) v, *sp);
        *(f32 *)(arg0->f3C + ofs) = scale * fxSparkJointScales[*sp++];
    }
}

void fxSparkMove(FxSegA *a, FxSegB *b) {
    f32 lim, rem, acc, max, min, moved, step, total, rest;
    s32 prev, idx, n;

    switch (b->unk2) {
    case 0:
        b->unk2 = 1;
        /* fallthrough */
    case 1:
        rest = segLength_E61FC(a, b->unk1C);
        rest = (rest > b->unk18) ? rest - b->unk18 : 0.0f;
        if (a->flags & 0x40000) {
            step = b->speed;
        } else {
            max = b->speed;
            min = max / 2.0f;
            step = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        total = step;
        moved = 0.0f;
        while (step > rest) {
            if (b->unk1C == a->count - 2) {
                b->unk2 = 2;
                b->unk18 = segLength_E61FC(a, b->unk1C);
                break;
            }
            b->unk18 = 0.0f;
            step -= rest;
            moved += rest;
            b->unk1C++;
            rest = segLength_E61FC(a, b->unk1C);
        }
        if (b->unk2 == 1) {
            b->unk18 += step;
        }

        acc = total + b->unk2C;
        idx = b->head;
        if (a->flags & 0x40000) {
            lim = a->unk58;
        } else {
            max = a->unk58;
            min = max / 2.0f;
            lim = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        rem = lim;
        while (acc > lim) {
            f32 pos, seg, dist;

            pos = b->unk20[idx];
            n = b->unk38[idx];
            seg = segLength_E61FC(a, n);
            dist = pos + lim;
            if (dist > seg) {
                while (dist > seg) {
                    rem = seg;
                    n++;
                    if (n > a->count - 2) {
                        lim = acc;
                        n = a->count - 2;
                        rem = dist - seg;
                        break;
                    }
                    seg += segLength_E61FC(a, n);
                }
                rem = dist - rem;
            } else {
                rem = dist;
            }

            prev = idx;
            if (b->count < b->maxPoints) {
                b->count++;
            }
            b->head = (b->head + 1) % b->maxPoints;
            idx = b->head;
            b->unk38[idx] = n;
            seg = segLength_E61FC(a, n);
            if (seg < 0.01f) {
                b->unk20[idx] = 0.01f;
                b->unk28[idx] = a->unk3C[n];
            } else {
                b->unk20[idx] = rem;
                b->unk28[idx] = a->unk3C[n] + (b->unk20[idx] / seg) * (a->unk3C[n + 1] - a->unk3C[n]);
            }
            if (a->flags & 0x40000) {
                max = 16.0f;
                max *= 1.0 + 1.0 / b->unk28[idx];
                max *= 1.5 * 0.4 + 1.5 * 0.4 / lim;
                b->unk24[idx] = max + b->unk24[prev];
            } else {
                max = a->unk5C;
                min = max / 2.0f;
                b->unk28[idx] += -min + ((max + min) * (f32)(s32)HSD_Rand()) / 65536.0f;
                max = 1.0 + 80.0 / b->unk28[idx];
                b->unk24[idx] = b->unk24[prev] + (-max + ((max + max) * (f32)(s32)HSD_Rand()) / 65536.0f);
            }
            acc -= lim;
        }
        b->unk2C = acc;
        break;
    case 2:
        b->unk2 = 0xF0;
        b->unk34 = b->unk30 / a->unk4A;
        /* fallthrough */
    case 0xF0:
        b->unk30 -= b->unk34;
        if (b->unk30 < 0.0f) {
            b->unk2 = 0xF1;
            b->unk0 = 0;
        }
        break;
    case 0xF1:
        b->unk0 = 0;
        break;
    }
}

static GXColor fxSparkAmbient = { 0, 0, 0, 0 };
static GXColor fxSparkColor = { 0xFF, 0xFF, 0xFF, 0 };

void fxSparkSetupGX() {
    /* the unused stack space below the colours does not come out with GXColor by value */
    extern void GXSetChanAmbColor(s32, GXColor *);
    extern void GXSetChanMatColor(s32, GXColor *);
    s32 sp14[12];
    GXColor sp10;
    GXColor spC;
    s32 sp8;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    sp10 = fxSparkAmbient;
    GXSetChanAmbColor(4, &sp10);
    spC = fxSparkColor;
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
    PSMTXIdentity((f32 (*)[4]) sp14);
    GXLoadTexMtxImm((f32 (*)[4]) sp14, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp14);
    GXLoadPosMtxImm((f32 (*)[4]) sp14, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxSparkDraw(FxSegB *seg, BoltVec *dir);
void fxSparkGXProc(HSD_GObj *gobj, u32 pass) {
    f32 v[3];
    u8 *p;
    HSD_CObj *cobj;
    u8 *q;
    if (pass == 2) {
        cobj = HSD_CObjGetCurrent();
        q = *(u8 **)((p = ((u8 *) gobj->user_data)) + 0x18);
        if (!(*(u32 *)(q + 0x128) & 2) && ((*(u32 *)p & 0x20000) || *(u32 *)(p + 0x20) == *(u32 *)(q + 0x108))) {
            f32 *a, *b;
            u8 *n;
            s16 *h;
            fxTexLoad((S9E4C *) (*(s32 *)(*(u8 **)(p + 0x24) + 4)), *(s32 *)(p + 0x28), 0, 0);
            fxSparkSetupGX(p);
            GXSetVtxDesc(0xD, 1);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 9, 1, 3, 4);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
            b = (f32 *) &cobj->interest->pos;
            a = (f32 *) &cobj->eyepos->pos;
            v[0] = a[0] - b[0];
            v[1] = a[1] - b[1];
            v[2] = a[2] - b[2];
            {
                f32 len = PSVECMag((Vec *) v);
                if (0.0f != len) {
                    f32 inv = 1.0f / len;
                    v[0] *= inv;
                    v[1] *= inv;
                    v[2] *= inv;
                }
            }
            n = *(u8 **)(p + 0x10);
            while ((u32)(h = *(s16 **)n) != 1) {
                if (*h != 0) {
                    fxSparkDraw((FxSegB *) h, (BoltVec *) v);
                }
                n = *(u8 **)(n + 8);
            }
            HSD_StateInvalidate(-1);
        }
    }
}

void fxSparkDraw(FxSegB *seg, BoltVec *dir) {
    s32 next;
    FxSegA *obj = seg->owner;
    s32 cur;
    s32 i;
    s32 node;
    f32 mtx[3][4];
    f32 axis[3];
    f32 normal[3];
    f32 prevPt[3];
    f32 curPt[3];
    f32 pos[3];
    f32 nextPos[3];
    f32 left[3];
    f32 right[3];
    f32 alpha;
    f32 half;
    f32 s0;
    f32 s1;
    f32 width;
    u8 a;

    if (seg->count < 2) {
        return;
    }
    if (seg->count == seg->maxPoints) {
        cur = (seg->head + 1) % seg->maxPoints;
    } else {
        cur = 0;
    }
    PSMTXIdentity(mtx);
    width = 2.0f * obj->unk54;
    alpha = 255.0f * obj->unk60 * seg->unk30;
    half = (f32)(seg->count - 1) / 2.0f;

    node = seg->unk38[cur];
    mtxGetPos_E61FC(obj->nodes[node], (BoltVec *)&pos);
    mtxGetPos_E61FC(obj->nodes[node + 1], (BoltVec *)&nextPos);
    vecSub_E4768((BoltVec *)&nextPos, (BoltVec *)&pos, (BoltVec *)&left);
    left[1] += 0.00001f;
    vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&axis);
    mtxGetAxisY_E6E2C(obj->nodes[node], (BoltVec *)&left);
    vecCross_E53D0((BoltVec *)&axis, (BoltVec *)&left, (BoltVec *)&right);
    mtxSetAxes_E6E2C(mtx, (BoltVec *)&left, (BoltVec *)&axis, (BoltVec *)&right);
    vecFromPolar(left, 0x4000, (s32)(182.04445f * seg->unk24[cur]));
    PSMTXMultVecSR(mtx, (Vec *) left, (Vec *) right);
    vecNormalize_E4C50((BoltVec *)&right, (BoltVec *)&left);
    vecScale_E4C50((BoltVec *)&left, (BoltVec *)&right, seg->unk28[cur]);
    vecScale_E4C50((BoltVec *)&axis, (BoltVec *)&left, seg->unk20[cur]);
    vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&right, (BoltVec *)&prevPt);
    vecAdd_E4C50((BoltVec *)&prevPt, (BoltVec *)&pos, (BoltVec *)&curPt);
    next = (cur + 1) % seg->maxPoints;

    GXBegin(0x98, 0, seg->count * 2);
    for (i = 0; i < seg->count - 1; i++) {
        vecCopy_E4768((BoltVec *)&curPt, (BoltVec *)&prevPt);
        if (seg->unk38[cur] != seg->unk38[next]) {
            node = seg->unk38[next];
            mtxGetPos_E61FC(obj->nodes[node], (BoltVec *)&pos);
            mtxGetPos_E61FC(obj->nodes[node + 1], (BoltVec *)&nextPos);
            vecSub_E4768((BoltVec *)&nextPos, (BoltVec *)&pos, (BoltVec *)&left);
            left[1] += 0.00001f;
            vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&axis);
            mtxGetAxisY_E6E2C(obj->nodes[node], (BoltVec *)&left);
            vecCross_E53D0((BoltVec *)&axis, (BoltVec *)&left, (BoltVec *)&right);
            mtxSetAxes_E6E2C(mtx, (BoltVec *)&left, (BoltVec *)&axis, (BoltVec *)&right);
        }
        vecFromPolar(left, 0x4000, (s32)(182.04445f * seg->unk24[next]));
        PSMTXMultVecSR(mtx, (Vec *) left, (Vec *) right);
        vecNormalize_E4C50((BoltVec *)&right, (BoltVec *)&left);
        vecScale_E4C50((BoltVec *)&left, (BoltVec *)&right, seg->unk28[next]);
        vecScale_E4C50((BoltVec *)&axis, (BoltVec *)&left, seg->unk20[next]);
        vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&right, (BoltVec *)&curPt);
        vecAdd_E4C50((BoltVec *)&curPt, (BoltVec *)&pos, (BoltVec *)&curPt);
        cur = next;
        next = (cur + 1) % seg->maxPoints;
        vecSub_E4768((BoltVec *)&curPt, (BoltVec *)&prevPt, (BoltVec *)&left);
        if (!(i & 1)) {
            f32 len = PSVECMag((Vec *) left) / width;
            s0 = obj->unk2C;
            s1 = 0.4f * texLength_E53D0(len);
            s1 = s0 + (s1 < 0.0f ? 0.0f : s1 > 0.4f ? 0.4f : s1);
        }
        vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&right);
        vecCross_E53D0((BoltVec *)&right, dir, (BoltVec *)&left);
        vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&normal);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, obj->unk54);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -obj->unk54);
        vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&prevPt, (BoltVec *)&left);
        vecAdd_E4C50((BoltVec *)&right, (BoltVec *)&prevPt, (BoltVec *)&right);
        a = alpha * clamp01_E6E2C((f32)i / half);
        GXPosition3s16_E53D0(16.0f * left[0], 16.0f * left[1], 16.0f * left[2]);
        GXColor4u8_E53D0(0, 0, 0, a);
        GXTexCoord2f32_E53D0(s0, 0.0f);
        GXPosition3s16_E53D0(16.0f * right[0], 16.0f * right[1], 16.0f * right[2]);
        GXColor4u8_E53D0(0, 0, 0, a);
        GXTexCoord2f32_E53D0(s0, 1.0f);
        s0 = s1 - s0;
        s1 = s1 - s0;
        s0 = s0 + s1;
    }
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, obj->unk54);
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -obj->unk54);
    vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&curPt, (BoltVec *)&left);
    vecAdd_E4C50((BoltVec *)&right, (BoltVec *)&curPt, (BoltVec *)&right);
    GXPosition3s16_E53D0(16.0f * left[0], 16.0f * left[1], 16.0f * left[2]);
    GXColor4u8_E53D0(0, 0, 0, 0);
    GXTexCoord2f32_E53D0(s0, 0.0f);
    GXPosition3s16_E53D0(16.0f * right[0], 16.0f * right[1], 16.0f * right[2]);
    GXColor4u8_E53D0(0, 0, 0, 0);
    GXTexCoord2f32_E53D0(s0, 1.0f);
}

void fxSparkFree(void *a) {
    u8 *arg0 = a;
    s32 **node = *(s32 ***)(arg0 + 0x10);
    while (*node != (s32 *)1) {
        s32 *p = *node;
        s32 **l = fxSparkPool;
        *--p = (s32)*l;
        *l = p;
        node = (s32 **)node[2];
    }
    if (*(u32 *)(arg0 + 0x34) != 0) {
        heapFree((Blk **) mainHeap, (Blk *) (*(u32 *)(arg0 + 0x34)));
    }
    taskDelete(arg0);
}

/* The rest is data only. The functions do not address it from one base, so it comes after them or
 * from a file without functions (GUESS). */

/* colour of each character's plain trail */
GXColor chrTrailColors[18] = {
    {0xFF, 0xFF, 0xFF, 0xA0},
    {0xFF, 0x28, 0xFF, 0xA0},
    {0xFF, 0x28, 0x28, 0xA0},
    {0x28, 0xFF, 0x28, 0xA0},
    {0xFF, 0xFF, 0x28, 0xA0},
    {0xFF, 0x50, 0x14, 0xA0},
    {0xFF, 0x80, 0x28, 0xA0},
    {0x50, 0x50, 0x50, 0xA0},
    {0xB4, 0x28, 0x80, 0xA0},
    {0x70, 0xC8, 0xFF, 0xA0},
    {0x80, 0xFF, 0x28, 0xA0},
    {0xFF, 0x80, 0x28, 0xA0},
    {0xB4, 0x28, 0xFF, 0xA0},
    {0x28, 0x28, 0xFF, 0xA0},
    {0x28, 0xFF, 0xFF, 0xA0},
    {0x28, 0xFA, 0xFF, 0xA0},
    {0xFF, 0x14, 0x28, 0xA0},
    {0xFF, 0x50, 0x14, 0xA0},
};

/* Joints a spark runs along: runs of joint numbers that end with 0, the whole ends with -1.
 * The first number of a run is the number of joints in it. */
static s16 fxSparkPath0[] = {
    10, 66, 10, 32, 30, 5, 4, 40, 42, 17, 45, 0,
    10, 81, 14, 37, 35, 5, 4, 46, 48, 20, 51, -1,
};
static s16 fxSparkPath1[] = {
    10, 45, 17, 42, 40, 4, 5, 30, 32, 10, 66, 0,
    10, 51, 20, 48, 46, 4, 5, 35, 37, 14, 81, -1,
};
static s16 fxSparkPath2[] = {
    7, 66, 10, 32, 30, 5, 4, 3, 0,
    7, 81, 14, 37, 35, 5, 4, 3, -1,
};
static s16 fxSparkPath3[] = {
    10, 45, 17, 42, 40, 4, 5, 30, 32, 10, 66, 0,
    10, 51, 20, 48, 46, 4, 5, 30, 32, 10, 66, -1,
};
static s16 fxSparkPath4[] = {
    10, 45, 17, 42, 40, 4, 5, 35, 37, 14, 81, 0,
    10, 51, 20, 48, 46, 4, 5, 35, 37, 14, 81, -1,
};
static s16 fxSparkPath5[] = {
    10, 66, 10, 32, 30, 5, 4, 40, 42, 17, 45, 0,
    10, 66, 10, 32, 30, 5, 4, 46, 48, 20, 51, -1,
};
static s16 fxSparkPath6[] = {
    10, 81, 14, 37, 35, 5, 4, 40, 42, 17, 45, 0,
    10, 81, 14, 37, 35, 5, 4, 46, 48, 20, 51, -1,
};
static s16 fxSparkPath7[] = {
    10, 45, 17, 42, 40, 4, 5, 30, 32, 10, 66, 0,
    10, 45, 17, 42, 40, 4, 5, 35, 37, 14, 81, -1,
};
static s16 fxSparkPath8[] = {
    10, 51, 20, 48, 46, 4, 5, 30, 32, 10, 66, 0,
    10, 51, 20, 48, 46, 4, 5, 35, 37, 14, 81, -1,
};
static s16 fxSparkPath9[] = {
    9, 66, 10, 32, 30, 21, 35, 37, 14, 81, -1,
};
static s16 fxSparkPath10[] = {
    9, 81, 14, 37, 35, 21, 30, 32, 10, 66, -1,
};
static s16 fxSparkPath11[] = {
    10, 66, 10, 32, 30, 5, 4, 40, 42, 17, 45, 0,
    10, 81, 14, 37, 35, 5, 4, 40, 42, 17, 45, -1,
};
static s16 fxSparkPath12[] = {
    10, 66, 10, 32, 30, 5, 4, 46, 48, 20, 51, 0,
    10, 81, 14, 37, 35, 5, 4, 46, 48, 20, 51, -1,
};
static s16 fxSparkPath13[] = {
    5, 5, 30, 32, 10, 66, 0,
    5, 5, 35, 37, 14, 81, 0,
    6, 5, 4, 40, 42, 17, 45, 0,
    6, 5, 4, 46, 48, 20, 51, -1,
};
static s16 fxSparkPath14[] = {
    5, 66, 10, 32, 30, 5, 0,
    5, 81, 14, 37, 35, 5, 0,
    6, 45, 17, 42, 40, 4, 5, 0,
    6, 51, 20, 48, 46, 4, 5, -1,
};
static s16 fxSparkPath20[] = {
    4, 132, 133, 134, 135, 0,
    4, 136, 137, 138, 139, 0,
    2, 140, 141, 0,
    2, 142, 143, 0,
    4, 90, 144, 145, 146, 0,
    4, 90, 147, 148, 149, -1,
};
static s16 fxSparkPath21[] = {
    2, 134, 138, 0,
    2, 135, 139, 0,
    2, 141, 143, 0,
    2, 149, 146, -1,
};
s16 *fxSparkPaths[22] = {
    fxSparkPath0,
    fxSparkPath1,
    fxSparkPath2,
    fxSparkPath3,
    fxSparkPath4,
    fxSparkPath5,
    fxSparkPath6,
    fxSparkPath7,
    fxSparkPath8,
    fxSparkPath9,
    fxSparkPath10,
    fxSparkPath11,
    fxSparkPath12,
    fxSparkPath13,
    fxSparkPath14,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    fxSparkPath20,
    fxSparkPath21,
};

/* size of each character as a human and as a beast */
f32 fxSparkScales[18] = {
    0.0f, 0.96f, 1.25f, 1.4f, 1.1f, 1.0f,
    1.35f, 2.2f, 0.96f, 1.25f, 1.25f, 1.0f,
    1.1f, 2.0f, 0.96f, 0.96f, 1.05f, 1.1f,
};
f32 fxSparkBeastScales[18] = {
    0.0f, 1.6f, 1.55f, 2.0f, 1.82f, 1.4f,
    1.4f, 2.9f, 1.1f, 1.6f, 2.0f, 1.6f,
    2.0f, 2.6f, 1.1f, 2.3f, 1.3f, 1.4f,
};

/* not used by any function left in the game */
static f32 fxSparkUnused1[18] = {0.0f};
static f32 fxSparkUnused2[18] = {0.0f};
f32 *fxSparkUnused[18][5] = {
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused2, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
    {fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1, fxSparkUnused1},
};

/* size of a spark at each joint */
f32 fxSparkJointScales[150] = {
    0.0f, 0.0f, 0.0f, 1.4f, 1.2f, 1.6f, 1.2f, 1.7f, 0.6f, 0.6f,
    0.52f, 1.7f, 0.6f, 0.6f, 0.52f, 1.2f, 0.8f, 0.6f, 1.2f, 0.8f,
    0.6f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    1.2f, 0.6f, 0.74f, 0.6f, 0.0f, 1.2f, 0.6f, 0.74f, 0.6f, 0.0f,
    1.3f, 1.2f, 1.0f, 0.8f, 0.0f, 0.5f, 1.3f, 1.2f, 1.0f, 0.8f,
    0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.2f, 0.15f, 0.15f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f,
    0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.2f, 0.15f, 0.15f, 0.1f, 0.1f,
    0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.1f, 0.1f, 0.6f, 0.5f, 0.4f, 0.1f, 0.6f, 0.5f, 0.4f, 0.1f,
    0.4f, 0.3f, 0.4f, 0.3f, 0.4f, 0.3f, 0.1f, 0.4f, 0.3f, 0.1f,
};

/* Trails of the hits, one row per character: textures, number of points, image, particles and
 * positions at the hands, the feet and the joints of the coloured trail. */
char fxTrailTexNames[18][16] = {
    "chr/cmn/1101",
    "chr/ali/1100",
    "chr/bak/1100",
    "chr/bus/1100",
    "chr/chr/1100",
    "chr/fan/1100",
    "chr/gad/1100",
    "chr/gan/1100",
    "chr/jen/1100",
    "chr/cmn/1100",
    "chr/lon/1100",
    "chr/mar/1100",
    "chr/she/1100",
    "chr/cmn/1100",
    "chr/uli/1100",
    "chr/ura/1100",
    "chr/cmn/1100",
    "chr/yug/1100",
};
s16 chrTrailPoints[18][2] = {
    {0, 0},
    {2, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {3, 3},
    {2, 3},
    {3, 3},
    {3, 3},
    {3, 3},
};
s16 chrTrailImages[18] = {
    0, 2, 3, 1, 3, 3, 3, 0, 2,
    3, 1, 3, 0, 0, 0, 0, 2, 3,
};
ChrTrailParticle chrTrailParticles[18] = {
    {0, 0, 0, 0, 0},
    {0, 11, 0, 0, 0},
    {0, 12, 0, 0, 0},
    {0, 13, 0, 0, 0},
    {0, 14, 11, 0, 0},
    {0, 27, 0, 0, 0},
    {0, 15, 0, 0, 0},
    {0, 16, 0, 0, 0},
    {0, 17, 0, 0, 0},
    {0, 18, 0, 0, 0},
    {0, 19, 0, 0, 0},
    {0, 20, 0, 0, 0},
    {0, 21, 0, 0, 0},
    {0, 22, 0, 0, 0},
    {1, 23, 15, 0, 0},
    {0, 24, 0, 0, 0},
    {0, 25, 0, 0, 0},
    {0, 26, 0, 0, 0},
};
ChrTrailParticle chrTrailBeastParticles[18] = {
    {0, 0, 0, 0, 0},
    {0, 11, 0, 0, 0},
    {0, 12, 0, 0, 0},
    {0, 13, 0, 0, 0},
    {0, 14, 23, 14, 22},
    {0, 27, 0, 0, 0},
    {0, 15, 0, 0, 0},
    {0, 16, 0, 0, 0},
    {0, 17, 0, 0, 0},
    {0, 18, 0, 0, 0},
    {0, 19, 0, 0, 0},
    {0, 20, 0, 0, 0},
    {0, 21, 0, 0, 0},
    {0, 22, 0, 0, 0},
    {1, 23, 15, 0, 0},
    {0, 24, 0, 0, 0},
    {0, 25, 0, 0, 0},
    {0, 26, 0, 0, 0},
};
Vec chrTrailHandPos[18][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.2f, 0.6f, 0.0f}, {1.4f, 0.0f, 0.0f}, {1.2f, -0.6f, 0.0f}},
    {{0.01f, 0.0f, 0.0f}, {0.01f, 0.0f, 0.0f}, {0.01f, 0.0f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{4.2f, 1.0f, 0.0f}, {4.5f, 0.0f, 0.0f}, {4.2f, -1.0f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{3.2f, 0.8f, 0.3f}, {3.4f, 0.0f, 0.3f}, {3.2f, -0.8f, 0.3f}},
    {{0.6f, 0.3f, 0.0f}, {0.7f, 0.0f, 0.0f}, {0.6f, -0.3f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
    {{1.6f, 0.6f, 0.0f}, {1.8f, 0.0f, 0.0f}, {1.6f, -0.6f, 0.0f}},
};
Vec chrTrailFootPos[18][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{0.01f, 0.0f, 0.3f}, {0.2f, 0.0f, 0.0f}, {0.01f, 0.0f, -0.3f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{2.6f, 0.0f, 1.2f}, {2.6f, 0.0f, 0.0f}, {2.6f, 0.0f, -1.2f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{3.0f, 0.5f, 1.6f}, {3.0f, 0.5f, -1.6f}, {3.4f, 0.5f, 0.0f}},
    {{0.6f, 0.0f, 0.4f}, {0.8f, 0.0f, 0.0f}, {0.6f, 0.0f, -0.4f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
};
Vec chrTrailColoredPos[18][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{0.01f, 0.0f, 0.3f}, {0.2f, 0.0f, 0.0f}, {0.01f, 0.0f, -0.3f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{0.6f, 0.0f, 0.6f}, {0.8f, 0.0f, 0.0f}, {0.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
    {{1.6f, 0.0f, 0.6f}, {1.8f, 0.0f, 0.0f}, {1.6f, 0.0f, -0.6f}},
};
