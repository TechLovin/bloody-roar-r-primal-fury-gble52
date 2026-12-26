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

typedef struct BoltVec { f32 x, y, z; } BoltVec;

typedef struct FxBoltPoint {
    /* 0x00 */ struct FxBoltPoint *self; /* these three are an ListNode */
    /* 0x04 */ struct FxBoltPoint *prev;
    /* 0x08 */ struct FxBoltPoint *next;
    /* 0x0C */ BoltVec pos;
} FxBoltPoint; /* size 0x18 */

/* One bolt, or a branch of one. */
typedef struct FxBoltBranch {
    /* 0x00 */ s32 state;
    /* 0x04 */ ListNode node;
    /* 0x10 */ FxBolt *owner;
    /* 0x14 */ struct FxBoltBranch *parent;
    /* 0x18 */ FxBoltPoint *list; /* these three are an ListNode: the start of the ring of points */
    /* 0x1C */ FxBoltPoint *listPrev;
    /* 0x20 */ FxBoltPoint *points;
    /* 0x24 */ Mtx mtx;
    /* 0x54 */ FxBoltParam param;
    /* 0x68 */ f32 alpha;
    /* 0x6C */ f32 fade;
} FxBoltBranch; /* size 0x70 */

/* One spark. It leaves points behind, whose last maxPoints are kept in ring buffers. */
typedef struct FxSparkItem {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 state;
    /* 0x04 */ ListNode node;
    /* 0x10 */ FxSpark *owner;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 dist; /* from the joint it has passed */
    /* 0x1C */ u32 joint;
    /* 0x20 */ f32 *dists; /* of the points */
    /* 0x24 */ f32 *angles;
    /* 0x28 */ f32 *radii;
    /* 0x2C */ f32 rest; /* way since the last point */
    /* 0x30 */ f32 alpha;
    /* 0x34 */ f32 fade;
    /* 0x38 */ s16 *joints;
    /* 0x3C */ s16 maxPoints;
    /* 0x3E */ s16 count;
    /* 0x40 */ s16 head;
} FxSparkItem; /* size 0x44 */

void *fxBoltAddBranch(FxBolt *owner, FxBoltBranch *parent, FxBoltParam *param);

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
static inline void advancePoints_E4C50(FxBoltPoint **pt, FxBoltPoint **prev, int count) {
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
static inline void vecSubPoints_E53D0(FxBoltPoint *a, FxBoltPoint *b, BoltVec *out) {
    out->x = ((f32 *)&a->pos)[0] - ((f32 *)&b->pos)[0];
    out->y = ((f32 *)&a->pos)[1] - ((f32 *)&b->pos)[1];
    out->z = ((f32 *)&a->pos)[2] - ((f32 *)&b->pos)[2];
}

/* Offset a vector by a point's position. */
static inline void vecAddPoint_E53D0(BoltVec *a, FxBoltPoint *pt, BoltVec *out) {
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
static inline u8 *assignNodeArray_E5F70(FxSpark *owner, void **out, u8 *buf, u32 size) {
    return assignArray_E5F70(out, buf, owner->maxPoints, size);
}

/* Reset the nodes from *it on and share out the buffer among them. */
static inline void walkNodes_E5F70(FxSpark *owner, ListNode **it, u8 *buf) {
    FxSparkItem *n;

    for (; (n = (*it)->item) != LIST_END; *it = (*it)->next) {
        n->active = 1;
        n->state = 0;
        n->owner = owner;
        buf = assignNodeArray_E5F70(owner, (void **)&n->dists, buf, sizeof(f32));
        buf = assignNodeArray_E5F70(owner, (void **)&n->angles, buf, sizeof(f32));
        buf = assignNodeArray_E5F70(owner, (void **)&n->radii, buf, sizeof(f32));
        buf = assignNodeArray_E5F70(owner, (void **)&n->joints, buf, sizeof(s16));
        n->angles[0] = randRange_E4C50(180.0f, -180.0f);
        n->alpha = 1.0f;
        n->maxPoints = owner->maxPoints;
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
static inline f32 segLength_E61FC(FxSpark *a, u32 i) {
    f32 from[3];
    f32 to[4];
    f32 len;
    if (0.0f != a->lengths[i]) {
        return a->lengths[i];
    }
    mtxGetPos_E61FC(a->mtxs[i][0], (BoltVec *)&from);
    mtxGetPos_E61FC(a->mtxs[i + 1][0], (BoltVec *)&to);
    vecSub_E4768((BoltVec *)&to, (BoltVec *)&from, (BoltVec *)&from);
    len = PSVECMag((Vec *) from);
    a->lengths[i] = len;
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

static inline void GXPosition3s16_E53D0(s16 x, s16 y, s16 z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}

static inline void GXColor4u8_E53D0(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}

static inline void GXTexCoord2f32_E53D0(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

/* Random angle within the owner's spread, to either side. */
static inline void randSpread_E4C50(FxBolt *owner, f32 *ang) {
    f32 range = owner->bendAngle;
    *ang = -range + (range - -range) * (f32)(s32)HSD_Rand() / 65536.0f;
}

/* Unlink a bolt and all of its points and free them. */
static inline void releaseBolt_E4C50(FxBoltBranch *bolt) {
    FxBoltPoint *prev;
    FxBoltPoint *e;
    FxBoltPoint *next;
    FxBoltPoint *n;
    n = bolt->points;
    while ((e = n->self) != LIST_END) {
        prev = e->prev;
        next = e->next;
        prev->next = next;
        next->prev = prev;
        poolFree_E4C50((void **) fxBoltEntryPool, e);
        n = n->next;
    }
    {
        ListNode *boltPrev = bolt->node.prev;
        ListNode *boltNext = bolt->node.next;
        boltPrev->next = boltNext;
        boltNext->prev = boltPrev;
        poolFree_E4C50((void **) fxBoltPool, bolt);
    }
}

FxBolt *fxBoltCreate(s32 flags, Chr *owner, Txg *tex, MtxPtr posMtx, MtxPtr dirMtx) {
    HSD_GObj *h;
    FxBolt *p = taskCreateFromPool(0x10, fxBoltTask, fxBoltTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0xA074, 0xA, 0);
    GObj_SetupGXLink(h, fxBoltGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x74, fxBoltFree, p);
    memset(p, 0, sizeof(FxBolt));
    p->list.item = LIST_END;
    p->list.prev = &p->list;
    p->list.next = &p->list;
    p->flags = flags;
    p->tex = tex;
    p->gobj = h;
    p->owner = owner;
    if (owner != NULL) {
        p->targetNo = owner->playerId + 1;
    }
    if (posMtx != NULL) {
        p->posMtx = posMtx;
    }
    if (dirMtx != NULL) {
        p->dirMtx = dirMtx;
    }
    p->spreadMin = 0;
    p->spreadMax = 0x8000;
    p->bendAngle = 65.0f;
    p->perShot = 1;
    return p;
}

s32 fxBoltTask(FxBolt *fx, u32 msg) {
    ListNode *n;
    s32 count;
    s32 i;
    s16 v;
    s32 w;
    FxBoltBranch *k;
    if (msg != 0) {
        if (msg & 1) {
            HSD_GObjFree(fx->gobj);
            taskReply();
            return 1;
        }
        if (msg & 0x800) {
            SysWork *g = &sysWork;
            if (g->msg == 0x3E9) {
                HSD_GObjFree(fx->gobj);
                taskReply();
                return 1;
            }
            if (g->msgTarget == fx->targetNo && g->msg == fx->stopMsg) {
                fx->shots = 0;
                fx->flags |= 0x800000;
                return 1;
            }
        }
        return 0;
    }
    if (pauseState.active != 0) {
        return 0;
    }
    if (!(fx->flags & 0x10000)) {
        fx->flags |= 0x10000;
        if (!(fx->flags & 0x80000)) {
            MtxPtr m = fx->posMtx;
            fx->pos.x = m[0][3];
            fx->pos.y = m[1][3];
            fx->pos.z = m[2][3];
            fx->pos.x = fx->pos.x + fx->posOffset.x;
            fx->pos.y = fx->pos.y + fx->posOffset.y;
            fx->pos.z = fx->pos.z + fx->posOffset.z;
        }
        if (fx->flags & 0x400000) {
            fx->dir.x = 0.0f;
            fx->dir.y = 1.0f;
            fx->dir.z = 0.0f;
        } else {
            PSMTXMultVecSR(fx->dirMtx, &fx->dirOffset, &fx->dir);
        }
    }
    if (!(fx->flags & 0x800000)) {
        if (fx->flags & 0x20000) {
            MtxPtr m = fx->posMtx;
            fx->pos.x = m[0][3];
            fx->pos.y = m[1][3];
            fx->pos.z = m[2][3];
            fx->pos.x = fx->pos.x + fx->posOffset.x;
            fx->pos.y = fx->pos.y + fx->posOffset.y;
            fx->pos.z = fx->pos.z + fx->posOffset.z;
        }
        if (fx->flags & 0x100000) {
            PSMTXMultVecSR(fx->dirMtx, &fx->dirOffset, &fx->dir);
        }
        while (fx->shots != 0 && (v = fx->timer - 1, fx->timer = v, v < 0)) {
            fx->timer = fx->interval;
            for (i = 0; i < fx->perShot; i++) {
                fxBoltAddBranch(fx, NULL, &fx->param);
            }
            if ((w = fx->shots) > 0) {
                v = w - 1;
                fx->shots = v;
                if (v <= 0) {
                    break;
                }
            }
        }
    }
    n = fx->list.next;
    count = 0;
    while ((k = n->item) != LIST_END) {
        fxBoltUpdateBranch(k);
        n = n->next;
        count++;
    }
    if (fx->shots == 0 && count == 0) {
        HSD_GObjFree(fx->gobj);
    }
    return 0;
}

void *fxBoltAddBranch(FxBolt *owner, FxBoltBranch *parent, FxBoltParam *param) {
    FxBoltBranch *bolt;
    FxBoltPoint *ent;
    s32 i;
    FxBoltPoint *prev;
    FxBoltPoint *start;
    BoltVec dir;
    s32 n;
    FxBoltPoint *pt;

    bolt = poolAlloc_E4768((void **) fxBoltPool);
    if (bolt == NULL) {
        return NULL;
    }
    memset(bolt, 0, sizeof(FxBoltBranch));
    owner->list.next->prev = &bolt->node;
    bolt->node.item = bolt;
    bolt->node.prev = &owner->list;
    bolt->node.next = owner->list.next;
    owner->list.next = &bolt->node;
    bolt->state = 0;
    bolt->owner = owner;
    bolt->parent = parent;
    bolt->alpha = 1.0f;
    bolt->list = LIST_END;
    bolt->listPrev = (FxBoltPoint *)&bolt->list;
    bolt->points = (FxBoltPoint *)&bolt->list;
    if (parent == NULL) {
        s32 max = param->maxPoints;
        s32 lo = max / 2;
        n = randRangeInt(lo, max);
        if (n < 2) {
            n = 2;
        }
        bolt->param.maxPoints = n;
        bolt->param.step = param->step;
        bolt->param.width = param->width;
        bolt->param.length = param->length;
        bolt->param.branchRate = param->branchRate;
        for (i = 0; i < bolt->param.maxPoints;) {
            ent = poolAlloc_E4768((void **) fxBoltEntryPool);
            if (ent == NULL) {
                bolt->param.maxPoints = i;
                break;
            }
            i++;
            bolt->points->prev = ent;
            ent->self = ent;
            ent->prev = (FxBoltPoint *)&bolt->list;
            ent->next = bolt->points;
            bolt->points = ent;
        }
        if (i < 2) {
            fxBoltRemoveBranch(bolt);
            return NULL;
        }
        start = bolt->points->self;
        vecCopy_E4768((BoltVec *)&owner->pos, &start->pos);
        bolt->param.count = 1;
        mtxFromYDir(bolt->mtx[0], &owner->dir.x);
        {
            s32 ang = randRangeInt(0, 65536);
            s32 min = owner->spreadMin;
            vecFromPolar(&dir.x, randRangeInt(min, owner->spreadMax), ang);
        }
        PSMTXMultVecSR(bolt->mtx, (Vec *) &dir, (Vec *) &dir);
        mtxFromYDir(bolt->mtx[0], &dir.x);
    } else {
        s32 max = param->maxPoints;
        s32 lo = max / 4;
        n = randRangeInt(lo, max / 2);
        if (n < 2) {
            n = 2;
        }
        bolt->param.maxPoints = n;
        bolt->param.step = param->step;
        bolt->param.width = randScaled_E4C50(param->width, 0.25f);
        bolt->param.length = randRange_E4C50(param->length, param->length / 4.0f);
        bolt->param.branchRate = 0.6f * param->branchRate;
        for (i = 0; i < bolt->param.maxPoints;) {
            ent = poolAlloc_E4768((void **) fxBoltEntryPool);
            if (ent == NULL) {
                bolt->param.maxPoints = i;
                break;
            }
            i++;
            bolt->points->prev = ent;
            ent->self = ent;
            ent->prev = (FxBoltPoint *)&bolt->list;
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
            FxBoltPoint *dst = bolt->points->self;
            FxBoltPoint *src = pt->self;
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
    FxBoltPoint *pt;
    FxBoltPoint *prev;
    FxBolt *owner;
    FxBoltParam *param;
    FxBoltBranch *bolt = arg0;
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
            FxBoltPoint *from;
            FxBoltPoint *to;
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
            if (++param->count >= param->maxPoints) {
                bolt->state = 0xF0;
                bolt->fade = bolt->alpha / (f32)owner->fadeTime;
                return;
            }
            prev = pt;
            pt = pt->next;
        }
        break;
    case 0xF0:
        bolt->alpha -= bolt->fade;
        if (bolt->alpha <= 0.0f) {
            releaseBolt_E4C50(bolt);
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

void fxBoltDraw(FxBoltBranch *bolt, BoltVec *dir);
void fxBoltGXProc(HSD_GObj *gobj, u32 pass) {
    f32 v[3];
    FxBolt *p = gobj->user_data;
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    if (pass == 2) {
        f32 *a, *b;
        ListNode *n;
        fxTexLoad(p->tex->entries[0], p->image, 0, 0);
        fxBoltSetupGX(p->flags);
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
        n = p->list.next;
        while (n->item != LIST_END) {
            fxBoltDraw(n->item, (BoltVec *) v);
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

void fxBoltDraw(FxBoltBranch *bolt, BoltVec *dir) {
    FxBolt *owner = bolt->owner;
    FxBoltParam *param = &bolt->param;
    FxBoltPoint *prev;
    FxBoltPoint *cur;
    FxBoltPoint *pt;
    FxBoltPoint *next;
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
    width = 2.0f * param->width;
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
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, param->width);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -param->width);
        vecAddPoint_E53D0((BoltVec *)&left, pt, (BoltVec *)&left);
        vecAddPoint_E53D0((BoltVec *)&right, pt, (BoltVec *)&right);
        if (!(side++ & 1)) {
            f32 len = PSVECMag((Vec *) delta) / width;
            s0 = owner->texStart;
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
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, param->width);
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -param->width);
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
    FxBolt *fx = data;
    FxBoltBranch *bolt;
    ListNode *n;
    for (n = fx->list.next; (bolt = n->item) != LIST_END; n = n->next) {
        releaseBolt_E4C50(bolt);
    }
    taskDelete(fx);
}

s32 fxSparkTask(FxSpark *this, u32 msg);

FxSpark *fxSparkCreate(Chr *owner, Txg *tex, s32 jointCount, s32 itemCount, s32 maxPoints) {
    ListNode *head;
    FxSpark *p;
    s32 i;
    FxSparkItem *n;
    HSD_GObj *h;
    p = taskCreateFromPool(0x10, fxSparkTask, fxSparkTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, fxSparkGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0xA, fxSparkFree, p);
    memset(p, 0, sizeof(FxSpark));
    p->flags = 0;
    head = &p->list;
    p->state = 0;
    p->list.item = LIST_END;
    p->list.prev = head;
    p->list.next = head;
    p->gobj = h;
    p->owner = owner;
    p->targetNo = owner->playerId + 1;
    p->tex = tex;
    p->jointCount = jointCount;
    p->maxPoints = maxPoints;
    p->fadeTime = maxPoints;
    p->life = -1;
    for (i = 0; i < itemCount; i++) {
        s32 **l = fxSparkPool;
        s32 *t = *l;
        void *m;
        if (t == NULL) {
            n = NULL;
        } else {
            n = (FxSparkItem *)(t + 1);
            *l = (s32 *)*t;
        }
        if ((m = n) == NULL) break;
        memset(m, 0, sizeof(FxSparkItem));
        p->list.next->prev = &n->node;
        n->node.item = n;
        n->node.prev = head;
        n->node.next = p->list.next;
        p->list.next = &n->node;
        p->itemCount++;
    }
    if (p->itemCount == 0) {
        taskDelete(p);
        return NULL;
    }
    return p;
}

void fxSparkInitPath(FxSpark *fx);
void fxSparkMove(FxSpark *fx, FxSparkItem *item);
s32 fxSparkTask(FxSpark *this, u32 msg) {
    s32 i;
    if (msg != 0) {
        if (msg & 1) {
            this->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            SysWork *g = &sysWork;
            if ((s32)g->msg == 0x3E9) {
                this->state = 0xF1;
                taskReply();
                return 1;
            }
            if (g->msgTarget == this->targetNo && g->msg == this->stopMsg) {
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
        if (!(this->flags & 4) && this->ownerModel != this->owner->model) {
            this->state = 0xF0;
        }
    }
    switch (this->state) {
    case 0: {
        FxSparkItem *it;
        ListNode *n;
        fxSparkInitPath(this);
        for (n = this->list.next; (it = n->item) != LIST_END; n = n->next) {
            f32 max, min;
            if (this->flags & 0x10000) {
                it->active = 0;
            }
            max = this->maxSpeed;
            min = max / 2.0f;
            it->speed = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        this->state = 1;
        break;
    }
    case 1: {
        FxSparkItem *it;
        ListNode *n;
        memset(this->lengths, 0, this->jointCount * 4);
        if (this->flags & 0x10000) {
            if (++this->timer > this->interval) {
                /* Restart the first idle segment. */
                FxSparkItem *idle;
                ListNode *node;
                for (node = this->list.next; (idle = node->item) != LIST_END; node = node->next) {
                    if (idle->active == 0) {
                        f32 max, min;
                        this->timer = 0;
                        idle->active = 1;
                        idle->state = 0;
                        max = this->maxSpeed;
                        min = max / 2.0f;
                        idle->speed = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
                        idle->dist = 0.0f;
                        idle->joint = 0;
                        idle->rest = 0.0f;
                        idle->alpha = 1.0f;
                        idle->count = 1;
                        idle->head = 0;
                        *idle->joints = 0;
                        *idle->dists = 0.0f;
                        *idle->radii = 0.0f;
                        *idle->angles = -180.0f + (360.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
                        break;
                    }
                }
            }
        }
        i = 0;
        for (n = this->list.next; (it = n->item) != LIST_END; n = n->next) {
            if (it->active != 0) {
                fxSparkMove(this, it);
                i++;
            }
        }
        if (!(this->flags & 0x10000)) {
            if (i == 0) {
                this->state = 0xF0;
            }
        } else if (this->life != 0) {
            if (--this->life == 0) {
                this->state = 2;
            }
        }
        break;
    }
    case 2: {
        FxSparkItem *it;
        ListNode *n;
        for (i = 0; i < this->jointCount; i++) {
            this->lengths[i] = 0.0f;
        }
        i = 0;
        for (n = this->list.next; (it = n->item) != LIST_END; n = n->next) {
            if (it->active != 0) {
                fxSparkMove(this, it);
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

void fxSparkInitPath(FxSpark *fx) {
    ListNode *it;
    Model *v;
    u8 *p;
    u32 sz;
    s16 *sp;
    s32 h;
    s32 ofs;
    f32 scale;

    sz = fx->jointCount * sizeof(s32) + fx->jointCount * sizeof(f32) + fx->jointCount * sizeof(f32) + fx->maxPoints * (fx->itemCount * sizeof(f32)) + fx->maxPoints * (fx->itemCount * sizeof(f32)) + fx->maxPoints * (fx->itemCount * sizeof(f32)) + fx->maxPoints * (fx->itemCount * sizeof(s16));
    p = (u8 *)heapAlloc(&mainHeap, sz);
    memset(p, 0, sz);
    fx->buf = p;
    p = assignArray_E5F70((void **)&fx->mtxs, p, fx->jointCount, sizeof(s32));
    p = assignArray_E5F70((void **)&fx->radii, p, fx->jointCount, sizeof(f32));
    p = assignArray_E5F70((void **)&fx->lengths, p, fx->jointCount, sizeof(f32));
    it = fx->list.next;
    walkNodes_E5F70(fx, &it, p);
    if (fx->owner->formFlags & 1) {
        v = fx->owner->forms[0].model;
        scale = fxSparkScales[fx->owner->type];
    } else if (fx->owner->formFlags & 6) {
        v = fx->owner->forms[1].model;
        scale = fxSparkBeastScales[fx->owner->type];
    } else {
        if (fx->owner->forms[3].model != NULL) {
            v = fx->owner->forms[3].model;
        } else {
            v = fx->owner->forms[1].model;
        }
        scale = fxSparkBeastScales[fx->owner->type];
    }
    fx->ownerModel = v;
    h = (s32) fx->owner->motion;
    sp = fx->path;
    sp++;
    for (ofs = 0; *sp > 0; ofs += sizeof(f32)) {
        *(s32 *)((u8 *)fx->mtxs + ofs) = modelGetMappedJointMtx((void *) h, v, *sp);
        *(f32 *)((u8 *)fx->radii + ofs) = scale * fxSparkJointScales[*sp++];
    }
}

void fxSparkMove(FxSpark *fx, FxSparkItem *item) {
    f32 lim, rem, acc, max, min, moved, step, total, rest;
    s32 prev, idx, n;

    switch (item->state) {
    case 0:
        item->state = 1;
        /* fallthrough */
    case 1:
        rest = segLength_E61FC(fx, item->joint);
        rest = (rest > item->dist) ? rest - item->dist : 0.0f;
        if (fx->flags & 0x40000) {
            step = item->speed;
        } else {
            max = item->speed;
            min = max / 2.0f;
            step = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        total = step;
        moved = 0.0f;
        while (step > rest) {
            if (item->joint == fx->jointCount - 2) {
                item->state = 2;
                item->dist = segLength_E61FC(fx, item->joint);
                break;
            }
            item->dist = 0.0f;
            step -= rest;
            moved += rest;
            item->joint++;
            rest = segLength_E61FC(fx, item->joint);
        }
        if (item->state == 1) {
            item->dist += step;
        }

        acc = total + item->rest;
        idx = item->head;
        if (fx->flags & 0x40000) {
            lim = fx->pointDist;
        } else {
            max = fx->pointDist;
            min = max / 2.0f;
            lim = min + ((max - min) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        rem = lim;
        while (acc > lim) {
            f32 pos, seg, dist;

            pos = item->dists[idx];
            n = item->joints[idx];
            seg = segLength_E61FC(fx, n);
            dist = pos + lim;
            if (dist > seg) {
                while (dist > seg) {
                    rem = seg;
                    n++;
                    if (n > fx->jointCount - 2) {
                        lim = acc;
                        n = fx->jointCount - 2;
                        rem = dist - seg;
                        break;
                    }
                    seg += segLength_E61FC(fx, n);
                }
                rem = dist - rem;
            } else {
                rem = dist;
            }

            prev = idx;
            if (item->count < item->maxPoints) {
                item->count++;
            }
            item->head = (item->head + 1) % item->maxPoints;
            idx = item->head;
            item->joints[idx] = n;
            seg = segLength_E61FC(fx, n);
            if (seg < 0.01f) {
                item->dists[idx] = 0.01f;
                item->radii[idx] = fx->radii[n];
            } else {
                item->dists[idx] = rem;
                item->radii[idx] = fx->radii[n] + (item->dists[idx] / seg) * (fx->radii[n + 1] - fx->radii[n]);
            }
            if (fx->flags & 0x40000) {
                max = 16.0f;
                max *= 1.0 + 1.0 / item->radii[idx];
                max *= 1.5 * 0.4 + 1.5 * 0.4 / lim;
                item->angles[idx] = max + item->angles[prev];
            } else {
                max = fx->jitter;
                min = max / 2.0f;
                item->radii[idx] += -min + ((max + min) * (f32)(s32)HSD_Rand()) / 65536.0f;
                max = 1.0 + 80.0 / item->radii[idx];
                item->angles[idx] = item->angles[prev] + (-max + ((max + max) * (f32)(s32)HSD_Rand()) / 65536.0f);
            }
            acc -= lim;
        }
        item->rest = acc;
        break;
    case 2:
        item->state = 0xF0;
        item->fade = item->alpha / fx->fadeTime;
        /* fallthrough */
    case 0xF0:
        item->alpha -= item->fade;
        if (item->alpha < 0.0f) {
            item->state = 0xF1;
            item->active = 0;
        }
        break;
    case 0xF1:
        item->active = 0;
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

void fxSparkDraw(FxSparkItem *seg, BoltVec *dir);
void fxSparkGXProc(HSD_GObj *gobj, u32 pass) {
    f32 v[3];
    FxSpark *p;
    HSD_CObj *cobj;
    Chr *q;
    if (pass == 2) {
        cobj = HSD_CObjGetCurrent();
        q = (p = gobj->user_data)->owner;
        if (!(q->moveSetFlags & 2) && ((p->flags & 0x20000) || p->ownerModel == q->model)) {
            f32 *a, *b;
            ListNode *n;
            FxSparkItem *h;
            fxTexLoad(p->tex->entries[0], p->image, 0, 0);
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
            n = p->list.next;
            while ((h = n->item) != LIST_END) {
                if (h->active != 0) {
                    fxSparkDraw(h, (BoltVec *) v);
                }
                n = n->next;
            }
            HSD_StateInvalidate(-1);
        }
    }
}

void fxSparkDraw(FxSparkItem *seg, BoltVec *dir) {
    s32 next;
    FxSpark *obj = seg->owner;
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
    width = 2.0f * obj->width;
    alpha = 255.0f * obj->alpha * seg->alpha;
    half = (f32)(seg->count - 1) / 2.0f;

    node = seg->joints[cur];
    mtxGetPos_E61FC(obj->mtxs[node][0], (BoltVec *)&pos);
    mtxGetPos_E61FC(obj->mtxs[node + 1][0], (BoltVec *)&nextPos);
    vecSub_E4768((BoltVec *)&nextPos, (BoltVec *)&pos, (BoltVec *)&left);
    left[1] += 0.00001f;
    vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&axis);
    mtxGetAxisY_E6E2C(obj->mtxs[node][0], (BoltVec *)&left);
    vecCross_E53D0((BoltVec *)&axis, (BoltVec *)&left, (BoltVec *)&right);
    mtxSetAxes_E6E2C(mtx, (BoltVec *)&left, (BoltVec *)&axis, (BoltVec *)&right);
    vecFromPolar(left, 0x4000, (s32)(182.04445f * seg->angles[cur]));
    PSMTXMultVecSR(mtx, (Vec *) left, (Vec *) right);
    vecNormalize_E4C50((BoltVec *)&right, (BoltVec *)&left);
    vecScale_E4C50((BoltVec *)&left, (BoltVec *)&right, seg->radii[cur]);
    vecScale_E4C50((BoltVec *)&axis, (BoltVec *)&left, seg->dists[cur]);
    vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&right, (BoltVec *)&prevPt);
    vecAdd_E4C50((BoltVec *)&prevPt, (BoltVec *)&pos, (BoltVec *)&curPt);
    next = (cur + 1) % seg->maxPoints;

    GXBegin(0x98, 0, seg->count * 2);
    for (i = 0; i < seg->count - 1; i++) {
        vecCopy_E4768((BoltVec *)&curPt, (BoltVec *)&prevPt);
        if (seg->joints[cur] != seg->joints[next]) {
            node = seg->joints[next];
            mtxGetPos_E61FC(obj->mtxs[node][0], (BoltVec *)&pos);
            mtxGetPos_E61FC(obj->mtxs[node + 1][0], (BoltVec *)&nextPos);
            vecSub_E4768((BoltVec *)&nextPos, (BoltVec *)&pos, (BoltVec *)&left);
            left[1] += 0.00001f;
            vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&axis);
            mtxGetAxisY_E6E2C(obj->mtxs[node][0], (BoltVec *)&left);
            vecCross_E53D0((BoltVec *)&axis, (BoltVec *)&left, (BoltVec *)&right);
            mtxSetAxes_E6E2C(mtx, (BoltVec *)&left, (BoltVec *)&axis, (BoltVec *)&right);
        }
        vecFromPolar(left, 0x4000, (s32)(182.04445f * seg->angles[next]));
        PSMTXMultVecSR(mtx, (Vec *) left, (Vec *) right);
        vecNormalize_E4C50((BoltVec *)&right, (BoltVec *)&left);
        vecScale_E4C50((BoltVec *)&left, (BoltVec *)&right, seg->radii[next]);
        vecScale_E4C50((BoltVec *)&axis, (BoltVec *)&left, seg->dists[next]);
        vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&right, (BoltVec *)&curPt);
        vecAdd_E4C50((BoltVec *)&curPt, (BoltVec *)&pos, (BoltVec *)&curPt);
        cur = next;
        next = (cur + 1) % seg->maxPoints;
        vecSub_E4768((BoltVec *)&curPt, (BoltVec *)&prevPt, (BoltVec *)&left);
        if (!(i & 1)) {
            f32 len = PSVECMag((Vec *) left) / width;
            s0 = obj->texStart;
            s1 = 0.4f * texLength_E53D0(len);
            s1 = s0 + (s1 < 0.0f ? 0.0f : s1 > 0.4f ? 0.4f : s1);
        }
        vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&right);
        vecCross_E53D0((BoltVec *)&right, dir, (BoltVec *)&left);
        vecNormalize_E4C50((BoltVec *)&left, (BoltVec *)&normal);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, obj->width);
        vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -obj->width);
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
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&left, obj->width);
    vecScale_E4C50((BoltVec *)&normal, (BoltVec *)&right, -obj->width);
    vecAdd_E4C50((BoltVec *)&left, (BoltVec *)&curPt, (BoltVec *)&left);
    vecAdd_E4C50((BoltVec *)&right, (BoltVec *)&curPt, (BoltVec *)&right);
    GXPosition3s16_E53D0(16.0f * left[0], 16.0f * left[1], 16.0f * left[2]);
    GXColor4u8_E53D0(0, 0, 0, 0);
    GXTexCoord2f32_E53D0(s0, 0.0f);
    GXPosition3s16_E53D0(16.0f * right[0], 16.0f * right[1], 16.0f * right[2]);
    GXColor4u8_E53D0(0, 0, 0, 0);
    GXTexCoord2f32_E53D0(s0, 1.0f);
}

void fxSparkFree(void *data) {
    FxSpark *fx = data;
    ListNode *node = fx->list.next;
    while (node->item != LIST_END) {
        s32 *p = node->item;
        s32 **l = fxSparkPool;
        *--p = (s32)*l;
        *l = p;
        node = node->next;
    }
    if (fx->buf != NULL) {
        heapFree(&mainHeap, fx->buf);
    }
    taskDelete(fx);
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
