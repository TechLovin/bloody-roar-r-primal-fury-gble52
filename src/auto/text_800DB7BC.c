/* 0x800DB7BC-0x800E4388. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80013358.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_800C5380.h"
#include "auto/text_800DB7BC.h"
#include "game/d_put.h"
#include "game/eft_main.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "string.h"


static inline void Trail_VecSub(Vec *a, Vec *b, Vec *o) {
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Trail_VecAdd(Vec *a, Vec *b, Vec *o) {
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static inline void Trail_VecCross(Vec *a, Vec *b, Vec *o) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline f32 Trail_VecDot(Vec *a, Vec *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Trail_VecCopy(Vec *a, Vec *o) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void Trail_MtxGetTranslate(f32 (*mtx)[4], Vec *o) {
    o->x = mtx[0][3];
    o->y = mtx[1][3];
    o->z = mtx[2][3];
}

static inline void Trail_VecScale(Vec *v, Vec *o, f32 s) {
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}

static inline int Flare_PartsSize(int count) {
    return count * sizeof(FxFlarePart);
}

static inline ListNode *Flare_List(FxFlare *flare) {
    return &flare->list;
}

static inline void Flare_InitList(FxFlare *flare) {
    ListNode *list = Flare_List(flare);
    flare->list.item = LIST_END;
    flare->list.prev = list;
    flare->list.next = list;
}

static inline void Flare_AddPart(FxFlare *flare, FxFlarePart *part) {
    ListNode *list = Flare_List(flare);
    flare->list.next->prev = &part->node;
    part->node.item = part;
    part->node.prev = list;
    part->node.next = flare->list.next;
    flare->list.next = &part->node;
}


static inline void Trail_VecLerp(Vec *b, Vec *a, f32 t, Vec *o) {
    o->x = t * (b->x - a->x) + a->x;
    o->y = t * (b->y - a->y) + a->y;
    o->z = t * (b->z - a->z) + a->z;
}

/* Index after idx in the segments' ring buffers. */
static inline s32 trail_nextPoint(FxTrailClaw *ctx, s32 idx) {
    return (idx + 1) % ctx->max;
}

static inline void trail_strip_vtx(Vec *p, GXColor *c, u8 alpha) {
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8(c->r, c->g, c->b, alpha);
}


static inline void *Trail_Alloc(s32 size) {
    void *buf = (void *)heapAlloc(&mainHeap, size);
    return buf;
}

static inline Vec *Trail_AllocPoints(s32 count) {
    Vec *points = Trail_Alloc(count * (sizeof(Vec) + sizeof(s32)));
    return points;
}

static inline FxTrail *FxTrail_setBuffers(FxTrail *p, s32 items) {
    s32 end = items + p->max * sizeof(Vec);
    p->points = (Vec *)items;
    p->hidden = (s32 *)end;
    return p;
}

s32 fxTrailTask(FxTrail *trail, u32 msg);
FxTrail *fxTrailCreate(Chr *owner, MtxPtr mtx, s32 flags, s32 points, s32 steps) {
    HSD_GObj *h;
    f32 z;
    FxTrail *p = (FxTrail *)taskCreateFromPool(0x10, fxTrailTask, fxTrailTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, fxTrailGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x70, fxTrailFree, p);
    memset(p, 0, sizeof(FxTrail));
    p->flags = flags;
    p->state = 0;
    if (owner != NULL) {
        p->owner = owner;
        p->ownerModel = owner->model;
    }
    p->gobj = h;
    p->mtx = mtx;
    p->max = points * steps;
    p->steps = steps;
    z = 1.0f;
    p->taper = z;
    p->fadeTime = p->max;
    p->alpha = z;
    p->stop = &p->stopFlag;
    if (p->owner == NULL) {
        p->flags |= 4;
        p->flags &= ~8;
    }
    return FxTrail_setBuffers(p, (s32) Trail_AllocPoints(p->max));
}

static void Trail_VecNormalize(Vec *v, Vec *o) {
    f32 l = PSVECMag((Vec *) v);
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
static void Trail_SplinePoint(Vec *prev, Vec *cur, Vec *pos, Vec *o, f32 t, f32 u) {
    f32 v[3];
    f32 d[3];
    f32 w[3];

    Trail_VecScale(prev, (Vec *)&v, u * u / 2);
    Trail_VecScale(cur, (Vec *)&d, u * t + 0.5f);
    Trail_VecScale(pos, (Vec *)&w, t * t / 2);
    Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&v);
    Trail_VecAdd((Vec *)&v, (Vec *)&w, o);
}

void fxTrailAddPoint(FxTrail *a);
s32 fxTrailTask(FxTrail *trail, u32 msg) {
    if (msg != 0) {
        u32 f;
        if (msg & 1) {
            trail->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            f = trail->flags;
            if (!(f & 0x100) && sysWork.msg == 0x3E9) {
                trail->state = 0xF1;
                taskReply();
                return 1;
            }
            if ((f & 0x80) && (msg & 0x800) && sysWork.msgTarget == 0) {
                if (sysWork.msg == 0x3F3) {
                    trail->flags |= 0x10000;
                }
                if (sysWork.msg == 0x3F2) {
                    trail->flags &= ~0x10000;
                }
            }
        }
        return 0;
    }
    switch (trail->state) {
    case 0:
    case 1:
        if (pauseState.active != 0) {
            return 0;
        }
        if (!(trail->flags & 4) && trail->ownerModel != trail->owner->model) {
            trail->state = 0xF0;
            trail->life = trail->fadeTime;
        }
        if ((trail->flags & 8) && !(trail->owner->actionFlags & 0xC0000000)) {
            trail->state = 0xF0;
            trail->life = trail->fadeTime;
        }
        break;
    case 0xF0:
        if (pauseState.active != 0) {
            return 0;
        }
        break;
    }
    switch (trail->state) {
    case 0:
        if (trail->head == 0) {
            PSMTXMultVec(trail->mtx, &trail->pos, &trail->cur);
            PSMTXMultVec(trail->mtx, &trail->pos, &trail->prev);
            trail->head++;
        }
        trail->prev.x = trail->cur.x;
        trail->prev.y = trail->cur.y;
        trail->prev.z = trail->cur.z;
        PSMTXMultVec(trail->mtx, &trail->pos, &trail->cur);
        if (--trail->delay <= 0) {
            trail->head = 0;
            trail->state = 1;
        }
        break;
    case 1:
        fxTrailAddPoint(trail);
        if (trail->life > -1) {
            trail->life--;
        }
        if (trail->life == 0 || *trail->stop != 0) {
            trail->state = 0xF0;
            trail->life = trail->fadeTime;
        }
        break;
    case 0xF0:
        trail->alpha = (f32)trail->life / (f32)trail->fadeTime;
        if (--trail->life < 0) {
            trail->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(trail->gobj);
        break;
    }
    return 0;
}

void fxTrailAddPoint(FxTrail *a) {
    s32 i, idx;
    s32 id = 0;
    void *mtx;
    f32 one = 1.0f;
    f32 step, t, u;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];

    mtx = a->mtx;
    step = one / a->steps;
    t = step;
    idx = a->head;
    PSMTXMultVec(mtx, &a->pos, (Vec *) pos);
    if (a->flags & 0x40000) {
        id = fxTestDepth(camGetCObj(0), pos, 0x3E8);
    }
    for (i = 0; i < a->steps; i++) {
        u = one - t;
        Trail_VecScale(&a->prev, (Vec *)&v, u * u / 2);
        Trail_VecScale(&a->cur, (Vec *)&d, u * t + 0.5f);
        Trail_VecScale((Vec *)&pos, (Vec *)&w, t * t / 2);
        Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&v);
        Trail_VecAdd((Vec *)&v, (Vec *)&w, &a->points[idx]);
        a->hidden[idx] = a->curHidden;
        if (a->count < a->max) {
            a->count++;
        }
        t += step;
        idx = (idx + 1) % a->max;
    }
    Trail_VecCopy((Vec *)&pos, &a->points[idx]);
    a->hidden[idx] = id;
    a->head = idx;
    Trail_VecCopy(&a->cur, &a->prev);
    Trail_VecCopy((Vec *)&pos, &a->cur);
    a->prevHidden = a->curHidden;
    a->curHidden = id;
}

static GXColor fxTrailAmbient = { 0, 0, 0, 0xFF };

void fxTrailSetupGX(HSD_CObj *cobj, s32 *flagsPtr) {
    s32 viewMtx[12];
    s32 flags;
    u32 zTest;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 0, 2);
    GXSetChanAmbColor(4, fxTrailAmbient);
    flags = *flagsPtr;
    zTest = flags & 1;
    if ((zTest != 0) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (zTest != 0) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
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
    HSD_CObjGetViewingMtx(cobj, (MtxPtr) viewMtx);
    GXLoadPosMtxImm((f32 (*)[4]) viewMtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxTrailGXProc(HSD_GObj *gobj, u32 pass) {
    void fxTrailDraw(HSD_CObj *, FxTrail *);
    void fxTrailDrawSingle(HSD_CObj *, FxTrail *);
    FxTrail *p;
    HSD_CObj *r30;
    p = gobj->user_data;
    r30 = HSD_CObjGetCurrent();
    if (pass == 2 && p->state != 0 && p->count >= 1) {
        if (!(p->flags & 0x10000)) {
            if ((p->flags & 0x100000) && (p->owner->moveSetFlags & 2)) {
                return;
            }
            fxTrailSetupGX(r30, (s32 *)p);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            if (!(p->flags & 0x20000)) {
                fxTrailDraw(r30, p);
            } else {
                fxTrailDrawSingle(r30, p);
            }
            GXSetCullMode(2);
            HSD_StateInvalidate(-1);
        }
    }
}

void fxTrailDraw(HSD_CObj *cobj, FxTrail *strip) {
    Vec up;
    Vec side;
    Vec prevRight;
    Vec prevLeft;
    Vec right;
    Vec left;
    u8 alpha[2];
    u8 tipAlpha[2];
    f32 t;
    s32 cur;
    s32 next;
    s32 prev;
    s32 i;
    Vec *point;
    Vec *pup = &up;
    Vec *pside = &side;
    Vec *pleft = &left;

    if (strip->flags & 0x80000) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    } else {
        Trail_VecSub((Vec *)&cobj->eyepos->pos, (Vec *)&cobj->interest->pos, &prevRight);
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
        tipAlpha[0] = strip->alpha * (strip->edgeColor.a * ((f32)i / (strip->count - 1)));
        tipAlpha[1] = strip->alpha * (strip->edgeColor.a * ((f32)(i + 1) / (strip->count - 1)));
        if (strip->hidden[prev] != 0) {
            alpha[0] = tipAlpha[0] = 0;
        }
        if (strip->hidden[cur] != 0) {
            alpha[1] = tipAlpha[1] = 0;
        }
        GXBegin(0x98, 0, 6);
        trail_strip_vtx((Vec *)&prevRight, &strip->edgeColor, tipAlpha[0]);
        trail_strip_vtx((Vec *)&right, &strip->edgeColor, tipAlpha[1]);
        point = &strip->points[prev];
        trail_strip_vtx(point, &strip->color, alpha[0]);
        point = &strip->points[cur];
        trail_strip_vtx(point, &strip->color, alpha[1]);
        trail_strip_vtx((Vec *)&prevLeft, &strip->edgeColor, tipAlpha[0]);
        trail_strip_vtx((Vec *)&left, &strip->edgeColor, tipAlpha[1]);
    }
    if (strip->hidden[strip->head] == 0) {
        fxTrailDrawTip(cobj, strip, alpha[1], tipAlpha[1]);
    }
}

void fxTrailDrawSingle(HSD_CObj *cobj, FxTrail *strip) {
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
        Trail_VecSub((Vec *)&cobj->eyepos->pos, (Vec *)&cobj->interest->pos, (Vec *)&right);
        Trail_VecNormalize((Vec *)&right, (Vec *)&up);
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
        Trail_VecSub(&strip->points[cur], &strip->points[next], (Vec *)&right);
        right[0] += 1e-5f;
        Trail_VecNormalize((Vec *)&right, (Vec *)&left);
        Trail_VecCross((Vec *)&left, (Vec *)&up, (Vec *)&right);
        right[0] += 1e-5f;
        Trail_VecNormalize((Vec *)&right, (Vec *)&side);
        Trail_VecScale((Vec *)&side, (Vec *)&right, strip->width * ((1.0f - strip->taper) * t + strip->taper));
        Trail_VecScale((Vec *)&side, (Vec *)&left, -strip->width * ((1.0f - strip->taper) * t + strip->taper));
        Trail_VecAdd((Vec *)&right, &strip->points[cur], (Vec *)&right);
        Trail_VecAdd((Vec *)&left, &strip->points[cur], (Vec *)&left);
        alpha = strip->alpha * (strip->color.a * ((f32)i / (strip->count - 1)));
        if (strip->hidden[next] != 0) {
            alpha = 0;
        }
        cur = next;
        GXPosition3f32(right[0], right[1], right[2]);
        GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
        GXPosition3f32(left[0], left[1], left[2]);
        GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
    }
    Trail_VecScale((Vec *)&side, (Vec *)&right, strip->width * (1.0f - strip->taper));
    Trail_VecScale((Vec *)&side, (Vec *)&left, -strip->width * (1.0f - strip->taper));
    Trail_VecAdd((Vec *)&right, &strip->points[cur], (Vec *)&right);
    Trail_VecAdd((Vec *)&left, &strip->points[cur], (Vec *)&left);
    alpha = strip->color.a * strip->alpha;
    GXPosition3f32(right[0], right[1], right[2]);
    GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
    GXPosition3f32(left[0], left[1], left[2]);
    GXColor4u8(strip->color.r, strip->color.g, strip->color.b, alpha);
    if (strip->hidden[strip->head] == 0) {
        fxTrailDrawTip(cobj, strip, alpha, alpha);
    }
}

void fxTrailDrawTip(HSD_CObj *cobj, FxTrail *trail, f32 alpha, f32 edgeAlpha) {
    GXColor colA;
    GXColor colB;
    f32 m[3][4];
    Vec up;
    Vec p;
    Vec v;
    Vec out;
    s32 i;
    s32 n;
    s32 prev;
    s32 idx;
    f32 step;
    f32 ang;
    Vec *pup = &up;
    Vec *pp = &p;

    if (!(trail->flags & 0x20000)) {
        colA = trail->color;
        colB = trail->edgeColor;
    } else {
        colA = trail->color;
        colB = trail->color;
    }
    if (trail->flags & 0x80000) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    } else {
        Trail_VecSub((Vec *)&cobj->eyepos->pos, (Vec *)&cobj->interest->pos, &v);
        Trail_VecNormalize(&v, pup);
    }
    n = (trail->steps + 2) * 2;
    if (trail->head != 0) {
        prev = trail->head - 1;
    } else {
        prev = trail->max - 1;
    }
    Trail_VecCopy(&trail->points[trail->head], pp);
    Trail_VecSub(pp, &trail->points[prev], &v);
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
    GXColor4u8(colA.r, colA.g, colA.b, (s32)alpha);
    for (i = 0; i <= n; i++) {
        idx = ((s32)(182.04444885253906f * ang) + 2) >> 2;
        ang += step;
        v.x = trail->width * sinTable[(idx + 0x1000) & 0x3FFF];
        v.y = trail->width * sinTable[idx & 0x3FFF];
        v.z = 0.0f;
        PSMTXMultVecSR(m, (Vec *) &v, (Vec *) &out);
        Trail_VecAdd(&out, pp, &v);
        GXPosition3f32(v.x, v.y, v.z);
        GXColor4u8(colB.r, colB.g, colB.b, edgeAlpha);
    }
}

void fxTrailFree(void *data) {
    heapFree(&mainHeap, ((FxTrail *)data)->points);
    taskDelete(data);
}

s32 fxTrailMultiTask(FxTrailMulti *trail, u32 msg);
static inline FxTrailMultiItem *Trail_AllocMultiItems(s32 count, s32 points) {
    FxTrailMultiItem *items = Trail_Alloc(count * sizeof(FxTrailMultiItem) + points * (count * sizeof(Vec)));
    return items;
}

FxTrailMulti *fxTrailMultiCreate(Chr *owner, s32 flags, s32 count, s32 center, s32 points, s32 steps) {
    s32 off;
    HSD_GObj *temp;
    u8 *p;
    u8 *items;
    FxTrailMultiItem *item;
    s32 i;
    FxTrailMulti *obj;
    s32 step;

    obj = (FxTrailMulti *)taskCreateFromPool(0x10, fxTrailMultiTask, fxTrailMultiTaskPool);
    if (obj == NULL) {
        return NULL;
    }
    temp = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(temp, fxTrailMultiGXProc, 0x14, 0xFF);
    GObj_InitUserData(temp, 0x70, fxTrailMultiFree, obj);
    memset(obj, 0, sizeof(FxTrailMulti));
    obj->flags = flags;
    obj->state = 0;
    obj->owner = owner;
    if (owner != NULL) {
        obj->ownerModel = owner->model;
    }
    obj->gobj = temp;
    obj->count = count;
    obj->maxPoints = points * steps;
    obj->steps = steps;
    obj->center = center;
    obj->alpha = obj->taper = 1.0f;
    obj->fadeTime = obj->maxPoints;
    if (obj->owner == NULL) {
        obj->flags |= 4;
        obj->flags &= ~8;
    }
    items = (u8 *)Trail_AllocMultiItems(count, obj->maxPoints);
    obj->items = (FxTrailMultiItem *)items;
    p = items + count * sizeof(FxTrailMultiItem);
    for (i = 0, off = 0; i < count; i++) {
        item = (FxTrailMultiItem *)((u8 *)obj->items + off);
        memset(item, 0, sizeof(FxTrailMultiItem));
        item->effect = obj;
        off += 0x34;
        step = obj->maxPoints * 0xC;
        item->points = (Vec *)p;
        p += step;
    }
    return obj;
}

s32 fxTrailMultiTask(FxTrailMulti *trail, u32 msg) {
    FxTrailMultiItem *e;
    s32 i;
    s16 c;
    s16 m;
    if (msg != 0) {
        if (msg & 1) {
            trail->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            if (sysWork.msg == 0x3E9) {
                trail->state = 0xF1;
                taskReply();
                return 1;
            }
            if (sysWork.msgTarget == trail->owner->playerId + 1 && (u32)sysWork.msg == trail->stopMsg) {
                trail->state = 0xEF;
                taskReply();
                return 1;
            }
        }
        return 0;
    }
    switch (trail->state) {
    case 0:
    case 1:
        if (pauseState.active != 0) {
            return 0;
        }
        if (!(trail->flags & 4) && trail->ownerModel != trail->owner->model) {
            trail->state = 0xEF;
        }
        if ((trail->flags & 8) && !(trail->owner->actionFlags & 0xC0000000)) {
            trail->state = 0xEF;
        }
        break;
    case 0xF0:
        if (pauseState.active != 0) {
            return 0;
        }
        break;
    }
    switch (trail->state) {
    case 0:
        if (trail->head == 0) {
            for (i = 0; i < trail->count; i++) {
                e = &trail->items[i];
                PSMTXMultVec(e->mtx, &e->pos, &e->cur);
                PSMTXMultVec(e->mtx, &e->pos, &e->prev);
            }
            trail->head++;
        }
        for (i = 0; i < trail->count; i++) {
            e = &trail->items[i];
            e->prev.x = e->cur.x;
            e->prev.y = e->cur.y;
            e->prev.z = e->cur.z;
            PSMTXMultVec(e->mtx, &e->pos, &e->cur);
        }
        if (--trail->delay <= 0) {
            trail->head = 0;
            trail->state = 1;
        }
        break;
    case 1:
        for (i = 0; i < trail->count; i++) {
            fxTrailMultiAddPoint(&trail->items[i]);
        }
        trail->head = (trail->head + trail->steps) % trail->maxPoints;
        m = trail->maxPoints;
        c = trail->pointCount;
        if (c < m) {
            trail->pointCount = (c + trail->steps < m) ? (c + trail->steps) : m;
        }
        if (trail->life > -1) {
            trail->life--;
        }
        if (trail->life == 0) {
            trail->state = 0xEF;
        }
        break;
    case 0xEF:
        trail->state = 0xF0;
        trail->life = trail->fadeTime;
        trail->stopMsg = 0;
        /* fallthrough */
    case 0xF0:
        for (i = 0; i < trail->count; i++) {
            fxTrailMultiAddPoint(&trail->items[i]);
        }
        trail->head = (trail->head + trail->steps) % trail->maxPoints;
        m = trail->maxPoints;
        c = trail->pointCount;
        if (c < m) {
            trail->pointCount = (c + trail->steps < m) ? (c + trail->steps) : m;
        }
        trail->alpha = (f32)trail->life / (f32)trail->fadeTime;
        if (--trail->life < 0) {
            trail->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(trail->gobj);
        break;
    }
    return 0;
}

void fxTrailMultiAddPoint(FxTrailMultiItem *item) {
    s32 i, idx;
    FxTrailMulti *e;
    void *mtx;
    f32 one = 1.0f;
    f32 step, t, u;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];

    e = item->effect;
    mtx = item->mtx;
    step = one / e->steps;
    t = step;
    idx = e->head;
    PSMTXMultVec(mtx, &item->pos, (Vec *) pos);
    for (i = 0; i < e->steps; i++) {
        u = one - t;
        Trail_VecScale(&item->prev, (Vec *)&v, u * u / 2);
        Trail_VecScale(&item->cur, (Vec *)&d, u * t + 0.5f);
        Trail_VecScale((Vec *)&pos, (Vec *)&w, t * t / 2);
        Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&v);
        Trail_VecAdd((Vec *)&v, (Vec *)&w, &item->points[idx]);
        t += step;
        idx = (idx + 1) % e->maxPoints;
    }
    Trail_VecCopy((Vec *)&pos, &item->points[idx]);
    Trail_VecCopy(&item->cur, &item->prev);
    Trail_VecCopy((Vec *)&pos, &item->cur);
}

static GXColor fxTrailMultiAmbient = { 0, 0, 0, 0x80 };

void fxTrailMultiSetupGX(s32 *flagsPtr) {
    s32 mtx[12];
    s32 flags;
    s32 blendFlags;
    u32 zTest;

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, fxTrailMultiAmbient);
    flags = *flagsPtr;
    zTest = flags & 1;
    if ((zTest != 0) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (zTest != 0) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    if (*flagsPtr & 0x10000) {
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xC, 0xA, 8);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        PSMTXIdentity((f32 (*)[4]) mtx);
        GXLoadTexMtxImm((f32 (*)[4]) mtx, 0x1E, 1);
        GXSetBlendMode(1, 4, 5, 0);
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
        GXSetTevAlphaIn(0, 7, 7, 7, 5);
        blendFlags = *flagsPtr;
        if (blendFlags & 0x40000) {
            GXSetBlendMode(2, 1, 1, 6);
        } else if (blendFlags & 0x40) {
            GXSetBlendMode(1, 4, 5, 0);
        } else if (blendFlags & 0x20) {
            GXSetBlendMode(3, 4, 3, 0);
        } else {
            GXSetBlendMode(1, 4, 1, 0);
        }
    }
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) mtx);
    GXLoadPosMtxImm((f32 (*)[4]) mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxTrailMultiGXProc(HSD_GObj *gobj, u32 pass) {
    void fxTrailMultiDraw(FxTrailMulti *);
    void fxTrailMultiDrawScreen(FxTrailMulti *);
    u8 texObj[0x20];
    FxTrailMulti *trail;

    trail = gobj->user_data;
    if ((pass == 2U) && (u32)trail->state != 0 && trail->pointCount >= 1) {
        fxTrailMultiSetupGX((s32 *)trail);
        if (trail->flags & 0x10000) {
            GXInitTexObj((GXTexObj *) &texObj, (void *) drawScreenCopy(0xA), 0x280, 0x1E0, 4, 0, 0, 0);
            GXLoadTexObj((GXTexObj *) &texObj, 0);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
            fxTrailMultiDrawScreen(trail);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            fxTrailMultiDraw(trail);
        }
        GXSetCullMode(2);
        HSD_StateInvalidate(-1);
    }
}

void fxTrailMultiDraw(FxTrailMulti *o) {
    Vec p0;
    Vec p1;
    FxTrailMultiItem *n0;
    FxTrailMultiItem *n1;
    FxTrailMultiItem *base;
    s32 a0;
    s32 a1;
    s32 start;
    s32 idx;
    s32 i;
    s32 j;
    f32 t;
    Vec *pp0 = &p0;
    Vec *pp1 = &p1;

    base = &o->items[o->center];
    if (o->pointCount == o->maxPoints) {
        start = (o->head + 1) % o->maxPoints;
    } else {
        start = 1;
    }
    for (i = 0; i < o->count - 1; i++) {
        n0 = &o->items[i];
        n1 = &o->items[i + 1];
        idx = start;
        GXBegin(0x98, 0, o->pointCount * 2);
        for (j = 0; j < o->pointCount; j++) {
            t = 1.0 - (f32)j / (f32)(o->pointCount - 1);
            t *= 1.0f - o->taper;
            Trail_VecLerp(&base->points[idx], &n0->points[idx], t, pp0);
            Trail_VecLerp(&base->points[idx], &n1->points[idx], t, pp1);
            a0 = o->alpha * (n0->color.a * ((f32)j / (f32)(o->pointCount - 1)));
            a1 = o->alpha * (n1->color.a * ((f32)j / (f32)(o->pointCount - 1)));
            GXPosition3f32(p0.x, p0.y, p0.z);
            GXColor4u8(n0->color.r, n0->color.g, n0->color.b, a0);
            GXPosition3f32(p1.x, p1.y, p1.z);
            GXColor4u8(n1->color.r, n1->color.g, n1->color.b, a1);
            idx = (idx + 1) % o->maxPoints;
        }
    }
}

static inline void Trail_PutPosition(const Vec *p) {
    GXPosition3f32(p->x, p->y, p->z);
}

static inline void Trail_Project(const Vec *p, f32 mtx[3][4], f32 *pm, f32 *vp, f32 *sx, f32 *sy, f32 *sz) {
    GXProject(p->x, p->y, p->z, mtx, pm, vp, sx, sy, sz);
}
void fxTrailMultiDrawScreen(FxTrailMulti *o) {
    Vec p0;
    Vec p1;
    f32 view[3][4];
    f32 proj[16];
    f32 vp[16];
    f32 sx, sy, sz;
    FxTrailMultiItem *n0;
    FxTrailMultiItem *n1;
    FxTrailMultiItem *base;
    s32 a0;
    s32 a1;
    s32 start;
    s32 idx;
    s32 i;
    s32 j;
    f32 t;
    Vec *pp0 = &p0;
    Vec *pp1 = &p1;

    base = &o->items[o->center];
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), view);
    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    if (o->pointCount == o->maxPoints) {
        start = (o->head + 1) % o->maxPoints;
    } else {
        start = 1;
    }
    for (i = 0; i < o->count - 1; i++) {
        n0 = &o->items[i];
        n1 = &o->items[i + 1];
        idx = start;
        GXBegin(0x98, 0, o->pointCount * 2);
        for (j = 0; j < o->pointCount; j++) {
            t = 1.0 - (f32)j / (f32)(o->pointCount - 1);
            t *= 1.0f - o->taper;
            Trail_VecLerp(&base->points[idx], &n0->points[idx], t, pp0);
            Trail_VecLerp(&base->points[idx], &n1->points[idx], t, pp1);
            if (o->flags & 0x20000) {
                a0 = o->alpha * (n0->color.a * ((f32)j / (f32)(o->pointCount - 1)));
                a1 = o->alpha * (n1->color.a * ((f32)j / (f32)(o->pointCount - 1)));
            } else {
                a0 = n0->color.a * o->alpha;
                a1 = n1->color.a * o->alpha;
            }
            Trail_PutPosition(&p0);
            GXColor4u8(n0->color.r, n0->color.g, n0->color.b, a0);
            Trail_Project(&p0, view, proj, vp, &sx, &sy, &sz);
            GXTexCoord2f32(sx / 640.0f, sy / 480.0f);
            Trail_PutPosition(&p1);
            GXColor4u8(n1->color.r, n1->color.g, n1->color.b, a1);
            Trail_Project(&p1, view, proj, vp, &sx, &sy, &sz);
            GXTexCoord2f32(sx / 640.0f, sy / 480.0f);
            idx = (idx + 1) % o->maxPoints;
        }
    }
}

void fxTrailMultiFree(void *data) {
    heapFree(&mainHeap, ((FxTrailMulti *)data)->items);
    taskDelete(data);
}

static inline Vec *Trail_AllocBuffers(s32 count, s32 points, s32 steps) {
    Vec *buf = Trail_Alloc(count * (2 * sizeof(Vec)) * points * steps);
    return buf;
}

void fxTrailClawGXProc(HSD_GObj *gobj, u32 pass);
FxTrailClaw *fxTrailClawCreate(s32 tex, Chr *owner, MtxPtr mtx, s32 count, s32 points, s32 steps) {
    Vec *buf;
    Vec *next;
    HSD_GObj *id;
    FxTrailClaw *o;
    s32 i;

    o = (FxTrailClaw *)taskCreateFromPool(0x10, fxTrailClawTask, fxTrailClawTaskPool);
    if (o == 0) {
        return 0;
    }
    id = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(id, fxTrailClawGXProc, 0x14, 0xFF);
    buf = Trail_AllocBuffers(count, points, steps);
    GObj_InitUserData(id, 0x70, fxTrailClawFree, o);
    memset(o, 0, sizeof(FxTrailClaw));
    o->flags = 9;
    o->state = 0;
    o->gobj = id;
    o->tex = (Txg *)tex;
    o->owner = owner;
    if (owner != 0) {
        o->ownerModel = owner->model;
    }
    o->count = count;
    o->max = points * steps;
    o->steps = steps;
    o->fadeTime = o->max;
    o->alpha = 1.0f;
    o->stop = &o->stopFlag;
    o->mtx = mtx;
    if (o->owner == 0) {
        o->flags |= 4;
        o->flags &= ~8;
    }
    for (i = 0; count > 0; count--, i++) {
        next = buf + o->max;
        o->items[i].points = buf;
        buf = next + o->max;
        o->items[i].tipPoints = next;
    }
    return o;
}
void fxTrailClawAddPoint(FxTrailClaw *o);
s32 fxTrailClawTask(FxTrailClaw *o, u32 flags) {
    Vec dir;
    Vec unit;
    Vec cur;
    Vec base;
    Vec *pbase = &base;
    Vec *punit = &unit;
    s32 i;

    if (flags != 0) {
        if (flags & 1) {
            o->state = 0xF1;
            return 1;
        }
        if ((flags & 0x800) && sysWork.msg == 0x3E9) {
            o->state = 0xF1;
            return 1;
        }
        return 0;
    }
    switch (o->state) {
    case 0:
    case 1:
        if (pauseState.active != 0) return 0;
        if (!(o->flags & 4) && o->ownerModel != o->owner->model) {
            o->state = 0xF0;
            o->life = o->fadeTime;
        }
        break;
    case 0xF0:
        if (pauseState.active != 0) return 0;
        break;
    }
    switch (o->state) {
    case 0:
        if (o->items[0].head == 0) {
            for (i = 0; i < o->count; i++) {
                PSMTXMultVec(o->mtx, &o->items[i].pos, (Vec *)&o->items[i].cur);
                PSMTXMultVec(o->mtx, &o->items[i].pos, (Vec *)&o->items[i].tipCur);
                Trail_VecCopy((Vec *)&o->items[i].cur, o->items[i].points);
                Trail_VecCopy((Vec *)&o->items[i].tipCur, o->items[i].tipPoints);
            }
            o->items[0].head++;
        }
        Trail_MtxGetTranslate(o->mtx, pbase);
        for (i = 0; i < o->count; i++) {
            PSMTXMultVec(o->mtx, &o->items[i].pos, (Vec *) &cur);
            Trail_VecSub(&cur, pbase, &dir);
            dir.x += 0.00001f;
            Trail_VecNormalize(&dir, punit);
            Trail_VecScale(&unit, &dir, o->items[i].length);
            Trail_VecCopy((Vec *)&o->items[i].cur, (Vec *)&o->items[i].prev);
            Trail_VecCopy((Vec *)&o->items[i].tipCur, (Vec *)&o->items[i].tipPrev);
            Trail_VecCopy(&cur, (Vec *)&o->items[i].cur);
            Trail_VecAdd(&dir, &cur, (Vec *)&o->items[i].tipCur);
        }
        if (--o->delay <= 0) {
            o->items[0].head = 0;
            o->state = 1;
        }
        break;
    case 1:
        fxTrailClawAddPoint(o);
        Trail_MtxGetTranslate(o->mtx, pbase);
        for (i = 0; i < o->count; i++) {
            PSMTXMultVec(o->mtx, &o->items[i].pos, (Vec *) &cur);
            Trail_VecSub(&cur, pbase, &dir);
            dir.x += 0.00001f;
            Trail_VecNormalize(&dir, punit);
            Trail_VecScale(&unit, &dir, o->items[i].length);
            Trail_VecCopy((Vec *)&o->items[i].cur, (Vec *)&o->items[i].prev);
            Trail_VecCopy((Vec *)&o->items[i].tipCur, (Vec *)&o->items[i].tipPrev);
            Trail_VecCopy(&cur, (Vec *)&o->items[i].cur);
            Trail_VecAdd(&dir, &cur, (Vec *)&o->items[i].tipCur);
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
        HSD_GObjFree(o->gobj);
        break;
    }
    return 0;
}

void fxTrailClawAddPoint(FxTrailClaw *o) {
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
    Trail_MtxGetTranslate(o->mtx, (Vec *)&base);
    for (i = 0; i < o->count; i++) {
        PSMTXMultVec(o->mtx, &o->items[i].pos, (Vec *) cur);
        Trail_VecSub((Vec *)&cur, (Vec *)&base, (Vec *)&dir);
        dir[0] += 0.00001f;
        Trail_VecNormalize((Vec *)&dir, (Vec *)&unit);
        Trail_VecScale((Vec *)&unit, (Vec *)&dir, o->items[i].length);
        Trail_VecAdd((Vec *)&dir, (Vec *)&cur, (Vec *)&end);
        t = step;
        idx = o->items[i].head;
        for (j = 0; j < o->steps; j++) {
            u = 1.0f - t;
            Trail_VecScale((Vec *)&o->items[i].prev, (Vec *)&dir, u * u / 2);
            Trail_VecScale((Vec *)&o->items[i].cur, (Vec *)&unit, u * t + 0.5f);
            Trail_VecScale((Vec *)&cur, (Vec *)&w, t * t / 2);
            Trail_VecAdd((Vec *)&dir, (Vec *)&unit, (Vec *)&dir);
            Trail_VecAdd((Vec *)&dir, (Vec *)&w, &o->items[i].points[idx]);
            Trail_VecScale((Vec *)&o->items[i].tipPrev, (Vec *)&dir, u * u / 2);
            Trail_VecScale((Vec *)&o->items[i].tipCur, (Vec *)&unit, u * t + 0.5f);
            Trail_VecScale((Vec *)&end, (Vec *)&w, t * t / 2);
            Trail_VecAdd((Vec *)&dir, (Vec *)&unit, (Vec *)&dir);
            Trail_VecAdd((Vec *)&dir, (Vec *)&w, &o->items[i].tipPoints[idx]);
            t += step;
            prev = idx;
            idx = (idx + 1) % o->max;
            if (o->items[i].count < o->max) {
                o->items[i].count++;
            }
        }
        Trail_VecSub((Vec *)&cur, &o->items[i].points[prev], (Vec *)&dir);
        Trail_VecSub((Vec *)&end, &o->items[i].tipPoints[prev], (Vec *)&unit);
        len = PSVECMag((Vec *) dir);
        unit[0] += 0.00001f;
        Trail_VecNormalize((Vec *)&unit, (Vec *)&dir);
        Trail_VecScale((Vec *)&dir, (Vec *)&unit, len);
        Trail_VecAdd((Vec *)&unit, &o->items[i].tipPoints[prev], (Vec *)&end);
        Trail_VecSub((Vec *)&end, (Vec *)&cur, (Vec *)&dir);
        dir[0] += 0.00001f;
        Trail_VecNormalize((Vec *)&dir, (Vec *)&unit);
        Trail_VecScale((Vec *)&unit, (Vec *)&dir, 1.8f * o->items[i].length);
        Trail_VecAdd((Vec *)&dir, (Vec *)&cur, (Vec *)&end);
        Trail_VecCopy((Vec *)&cur, &o->items[i].points[idx]);
        Trail_VecCopy((Vec *)&end, &o->items[i].tipPoints[idx]);
        o->items[i].head = idx;
    }
}

static GXColor fxTrailClawAmbient = { 0, 0, 0, 0xFF };
static GXColor fxTrailClawColor = { 0x80, 0x80, 0x80, 0xFF };

void fxTrailClawSetupGX(s32 map, FxTrailClaw *ctx) {
    s32 *flagsPtr = (s32 *)ctx;
    s32 mtx[12];
    u32 flags;
    u32 zTest;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, fxTrailClawAmbient);
    GXSetChanMatColor(0, fxTrailClawColor);
    flags = *flagsPtr;
    zTest = flags & 1;
    if ((zTest != 0) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (zTest != 0) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, map, 4);
    if (*flagsPtr & 0x20) {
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
    PSMTXIdentity((f32 (*)[4]) mtx);
    GXLoadTexMtxImm((f32 (*)[4]) mtx, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) mtx);
    GXLoadPosMtxImm((f32 (*)[4]) mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxTrailClawDraw(FxTrailClaw *ctx);
void fxTrailClawGXProc(HSD_GObj *gobj, u32 pass) {
    FxTrailClaw *ctx;
    FxTrailClaw *p;
    ctx = p = gobj->user_data;
    if (pass == 2 && p->state != 0) {
        s32 i;
        s32 n = p->count;
        for (i = 0; i < n; i++, p = (FxTrailClaw *)((char *)p + sizeof(FxTrailClawItem))) {
            if (p->items[0].count < 2) return;
        }
        fxTexLoad(ctx->tex->entries[0], 0, 0, 0);
        fxTexLoad(ctx->tex->entries[0], 1, 0, 1);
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

void fxTrailClawDraw(FxTrailClaw *ctx) {
    u8 c0, c1;
    s32 i, j, idx, next;

    for (i = 0; i < ctx->count; i++) {
        idx = ctx->items[i].count == ctx->max ? (ctx->items[i].head + 1) % ctx->max : 1;
        for (j = 0; j < ctx->items[i].count - 2; j++) {
            u8 alpha0 = ctx->alpha * (200.0f * ((f32)j / (f32)(ctx->items[i].count - 2)));
            u8 alpha1 = ctx->alpha * (200.0f * ((f32)(j + 1) / (f32)(ctx->items[i].count - 2)));

            GXBegin(0x98, 0, 4);
            GXPosition3f32(ctx->items[i].points[idx].x, ctx->items[i].points[idx].y, ctx->items[i].points[idx].z);
            GXColor4u8(0, 0, 0, alpha0);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(ctx->items[i].tipPoints[idx].x, ctx->items[i].tipPoints[idx].y, ctx->items[i].tipPoints[idx].z);
            GXColor4u8(0, 0, 0, alpha0);
            GXTexCoord2f32(1.0f, 0.0f);
            idx = trail_nextPoint(ctx, idx);
            GXPosition3f32(ctx->items[i].points[idx].x, ctx->items[i].points[idx].y, ctx->items[i].points[idx].z);
            GXColor4u8(0, 0, 0, alpha1);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(ctx->items[i].tipPoints[idx].x, ctx->items[i].tipPoints[idx].y, ctx->items[i].tipPoints[idx].z);
            GXColor4u8(0, 0, 0, alpha1);
            GXTexCoord2f32(0.0f, 0.0f);
            c0 = alpha0;
            c1 = alpha1;
        }
    }
    GXSetTevOrder(0, 0, 0, 4);
    for (i = 0; i < ctx->count; i++) {
        GXBegin(0x98, 0, 4);
        GXPosition3f32(ctx->items[i].points[idx].x, ctx->items[i].points[idx].y, ctx->items[i].points[idx].z);
        GXColor4u8(0, 0, 0, c0);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(ctx->items[i].tipPoints[idx].x, ctx->items[i].tipPoints[idx].y, ctx->items[i].tipPoints[idx].z);
        GXColor4u8(0, 0, 0, 0);
        GXTexCoord2f32(1.0f, 0.0f);
        next = (idx + 1) % ctx->max;
        GXPosition3f32(ctx->items[i].points[next].x, ctx->items[i].points[next].y, ctx->items[i].points[next].z);
        GXColor4u8(0, 0, 0, c1);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(ctx->items[i].tipPoints[next].x, ctx->items[i].tipPoints[next].y, ctx->items[i].tipPoints[next].z);
        GXColor4u8(0, 0, 0, 0);
        GXTexCoord2f32(0.0f, 0.0f);
    }
}

s32 fxTrailParticleTask(FxTrailParticle *o, u32 msg);
void fxTrailClawFree(void *data) {
    heapFree(&mainHeap, ((FxTrailClaw *)data)->items[0].points);
    taskDelete(data);
}

s32 fxTrailGlowTask(FxTrailGlow *trail, u32 msg);
static inline void Trail_InitList(FxTrailNode *list) {
    list->item = (FxTrailItem *) LIST_END;
    list->prev = list;
    list->next = list;
}

static inline void Trail_AddItem(FxTrailNode *list, FxTrailItem *item) {
    list->next->prev = &item->node;
    item->node.item = item;
    item->node.prev = list;
    item->node.next = list->next;
    list->next = &item->node;
}

/* Gives an item the buffer behind it; returns the item after that. */
static inline FxTrailItem *Trail_SetPoints(FxTrailItem *item, Vec *points, s32 max) {
    item->points = points;
    return (FxTrailItem *) (points + max);
}

static inline FxTrailItem *Trail_AllocGlowItems(s32 count, s32 points, s32 steps) {
    FxTrailItem *items = Trail_Alloc(count * sizeof(FxTrailItem) + count * (steps * (points * sizeof(Vec))));
    return items;
}

FxTrailGlow *fxTrailGlowCreate(Chr *owner, s32 tex, s32 count, s32 points, s32 steps) {
    FxTrailItem *n;
    HSD_GObj *h;
    FxTrailGlow *p;
    FxTrailItem *next;
    s32 i;
    p = (FxTrailGlow *)taskCreateFromPool(0x10, fxTrailGlowTask, fxTrailGlowTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, fxTrailGlowGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x70, fxTrailGlowFree, p);
    n = Trail_AllocGlowItems(count, points, steps);
    memset(p, 0, sizeof(FxTrailGlow));
    Trail_InitList(&p->list);
    p->flags = 9;
    p->state = 0;
    p->tex = (Txg *)tex;
    p->owner = owner;
    if (owner != NULL) {
        p->targetNo = owner->playerId + 1;
        p->ownerModel = owner->model;
    }
    p->gobj = h;
    p->items = n;
    p->max = points * steps;
    p->steps = steps;
    p->fadeTime = p->max;
    p->alpha = 1.0f;
    if (p->owner == NULL) {
        p->flags |= 4;
        p->flags &= ~8;
    }
    for (i = 0; i < count; i++) {
        next = n + 1;
        memset(n, 0, sizeof(FxTrailItem));
        Trail_AddItem(&p->list, n);
        n->effect = p;
        n = Trail_SetPoints(n, (Vec *) next, p->max);
    }
    return p;
}

void fxTrailGlowAddPoint(FxTrailGlow *a, FxTrailItem *b);
s32 fxTrailGlowTask(FxTrailGlow *trail, u32 msg) {
    FxTrailNode *n;

    if (msg != 0) {
        if (msg & 1) {
            trail->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            SysWork *g = &sysWork;
            if (g->msg == 0x3E9) {
                trail->state = 0xF1;
                return 1;
            }
            if (g->msgTarget == trail->targetNo && (u32)g->msg == trail->stopMsg) {
                trail->state = 0xF1;
                taskReply();
                return 1;
            }
        }
        return 0;
    }
    switch (trail->state) {
    case 0xF0:
    case 0:
    case 1:
    case 2:
        if (pauseState.active != 0) {
            return 0;
        }
        if (!(trail->flags & 4) && trail->ownerModel != trail->owner->model) {
            trail->state = 0xEF;
        }
        break;
    default:
        break;
    }
    switch (trail->state) {
    case 0:
        for (n = trail->list.next; (u32)n->item != 1; n = n->next) {
            FxTrailItem *it = n->item;
            PSMTXMultVec(it->mtx, &it->pos, &it->cur);
            PSMTXMultVec(it->mtx, &it->pos, &it->prev);
        }
        trail->state = 1;
    case 1:
        for (n = trail->list.next; (u32)n->item != 1; n = n->next) {
            FxTrailItem *it = n->item;
            it->prev.x = it->cur.x;
            it->prev.y = it->cur.y;
            it->prev.z = it->cur.z;
            PSMTXMultVec(it->mtx, &it->pos, &it->cur);
        }
        if (--trail->delay <= 0) {
            trail->state = 2;
        }
        break;
    case 2:
        for (n = trail->list.next; (u32)n->item != 1; n = n->next) {
            fxTrailGlowAddPoint(trail, n->item);
        }
        if (trail->life > -1) {
            if (--trail->life < 0) {
                trail->state = 0xEF;
            }
        }
        break;
    case 0xEF:
        trail->state = 0xF0;
        trail->life = trail->fadeTime;
        break;
    case 0xF0:
        trail->alpha = (f32)trail->life / (f32)trail->fadeTime;
        if (--trail->life < 0) {
            trail->state = 0xF1;
    case 0xF1:
            HSD_GObjFree(trail->gobj);
        }
        break;
    }
    return 0;
}

void fxTrailGlowAddPoint(FxTrailGlow *a, FxTrailItem *b) {
    s32 i, idx;
    void *mtx;
    f32 pos[3];
    f32 v[3];
    f32 d[3];
    f32 w[3];
    f32 step, t, u;
    f32 one = 1.0f;

    mtx = b->mtx;
    step = one / a->steps;
    t = step;
    idx = b->head;
    PSMTXMultVec(mtx, &b->pos, (Vec *) pos);
    for (i = 0; i < a->steps; i++) {
        u = one - t;
        Trail_VecScale(&b->prev, (Vec *)&v, u * u / 2);
        Trail_VecScale(&b->cur, (Vec *)&d, u * t + 0.5f);
        Trail_VecScale((Vec *)&pos, (Vec *)&w, t * t / 2);
        Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&v);
        Trail_VecAdd((Vec *)&v, (Vec *)&w, &b->points[idx]);
        if (b->count < a->max) {
            b->count++;
        }
        t += step;
        idx = (idx + 1) % a->max;
    }
    Trail_VecCopy((Vec *)&pos, &b->points[idx]);
    b->head = idx;
    Trail_VecCopy(&b->cur, &b->prev);
    Trail_VecCopy((Vec *)&pos, &b->cur);
}

static GXColor fxTrailGlowAmbient = { 0, 0, 0, 0 };
static GXColor fxTrailGlowColor = { 0xFF, 0xFF, 0xFF, 0 };

void fxTrailGlowSetupGX(s32 flags) {
    s32 mtx[12];
    u32 zTest;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, fxTrailGlowAmbient);
    GXSetChanMatColor(0, fxTrailGlowColor);
    zTest = flags & 1;
    if ((zTest != 0) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (zTest != 0) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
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
    PSMTXIdentity((f32 (*)[4]) mtx);
    GXLoadTexMtxImm((f32 (*)[4]) mtx, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) mtx);
    GXLoadPosMtxImm((f32 (*)[4]) mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxTrailGlowGXProc(HSD_GObj *gobj, u32 pass) {
    void fxTrailGlowDraw(FxTrailGlow *, FxTrailItem *, Vec *);
    f32 v[3];
    FxTrailGlow *p = gobj->user_data;
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    if (pass == 2 && p->state >= 2) {
        f32 *a, *b;
        FxTrailNode *n;
        fxTexLoad(p->tex->entries[0], 0, 0, 0);
        fxTexLoad(p->tex->entries[0], 1, 0, 1);
        GXSetTevOrder(0, 0, 1, 4);
        fxTrailGlowSetupGX(p->flags);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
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
        while ((u32)n->item != 1) {
            FxTrailItem *e = n->item;
            if (e->count > 1) {
                fxTrailGlowDraw(p, e, (Vec *)v);
            }
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

void fxTrailGlowDraw(FxTrailGlow *a, FxTrailItem *b, Vec *up) {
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
        Trail_VecSub(&b->points[cur], &b->points[next], (Vec *)&dir);
        Trail_VecNormalize((Vec *)&dir, (Vec *)&left);
        Trail_VecCross((Vec *)&left, up, (Vec *)&right);
        Trail_VecNormalize((Vec *)&right, (Vec *)&side);
        Trail_VecScale((Vec *)&side, (Vec *)&right, a->width * ((1.0f - a->taper) * t + a->taper));
        Trail_VecScale((Vec *)&side, (Vec *)&left, -a->width * ((1.0f - a->taper) * t + a->taper));
        Trail_VecAdd((Vec *)&right, &b->points[cur], (Vec *)&right);
        Trail_VecAdd((Vec *)&left, &b->points[cur], (Vec *)&left);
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
    Trail_VecScale((Vec *)&side, (Vec *)&right, a->width);
    Trail_VecScale((Vec *)&side, (Vec *)&left, -a->width);
    Trail_VecAdd((Vec *)&right, &b->points[next], (Vec *)&right);
    Trail_VecAdd((Vec *)&left, &b->points[next], (Vec *)&left);
    GXPosition3f32(right[0], right[1], right[2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(left[0], left[1], left[2]);
    GXColor4u8(0, 0, 0, alpha);
    GXTexCoord2f32(0.0f, 1.0f);
}

void fxTrailGlowFree(void *data) {
    heapFree(&mainHeap, ((FxTrailGlow *)data)->items);
    taskDelete(data);
}

s32 fxTrailBoltTask(FxTrailBolt *trail, u32 msg);
static inline FxTrailItem *Trail_AllocBoltItems(s32 count, s32 points) {
    FxTrailItem *items = Trail_Alloc(count * sizeof(FxTrailItem) + points * (count * sizeof(Vec)));
    return items;
}

FxTrailBolt *fxTrailBoltCreate(s32 flags, s32 tex, Chr *owner, s32 count, s32 points, s32 steps) {
    FxTrailItem *n;
    HSD_GObj *h;
    FxTrailBolt *p;
    FxTrailItem *next;
    s32 i;
    p = (FxTrailBolt *)taskCreateFromPool(0x10, fxTrailBoltTask, fxTrailBoltTaskPool);
    if (p == NULL) {
        return NULL;
    }
    h = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(h, fxTrailBoltGXProc, 0x14, 0xFF);
    GObj_InitUserData(h, 0x70, fxTrailBoltFree, p);
    n = Trail_AllocBoltItems(count, points);
    memset(p, 0, sizeof(FxTrailBolt));
    Trail_InitList(&p->list);
    p->flags = flags;
    p->state = 0;
    p->tex = (Txg *)tex;
    p->owner = owner;
    if (owner != NULL) {
        p->targetNo = owner->playerId + 1;
        p->ownerModel = owner->model;
    }
    p->gobj = h;
    p->items = n;
    p->max = points;
    p->steps = steps;
    p->fadeTime = p->max;
    p->alpha = 1.0f;
    if (p->owner == NULL) {
        p->flags |= 4;
        p->flags &= ~8;
    }
    for (i = 0; i < count; i++) {
        next = n + 1;
        memset(n, 0, sizeof(FxTrailItem));
        Trail_AddItem(&p->list, n);
        n->effect = p;
        {
            FxTrailItem *prev = n;
            n = (FxTrailItem *)((u8 *)next + p->max * 0xC);
            prev->points = (Vec *)next;
        }
    }
    return p;
}

void fxTrailBoltAddPoint(FxTrailBolt *a, FxTrailItem *b);
s32 fxTrailBoltTask(FxTrailBolt *trail, u32 msg) {
    FxTrailItem *it;
    f32 *py;
    f32 *pz;
    FxTrailNode *n1;
    FxTrailNode *n0;

    if (msg != 0) {
        if (msg & 1) {
            trail->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            SysWork *g = &sysWork;
            if (g->msg == 0x3E9) {
                trail->state = 0xF1;
                return 1;
            }
            if (g->msgTarget == trail->targetNo && (u32)g->msg == trail->stopMsg) {
                taskReply();
                trail->state = 0xEF;
                return 1;
            }
        }
        return 0;
    }
    switch (trail->state) {
    case 0:
    case 1:
    case 2:
        if (pauseState.active != 0) {
            return 0;
        }
        if (!(trail->flags & 4) && trail->ownerModel != trail->owner->model) {
            trail->state = 0xEF;
        }
        if ((trail->flags & 8) && !(trail->owner->actionFlags & 0xC0000000)) {
            trail->state = 0xEF;
        }
        break;
    case 0xF0:
        if (pauseState.active != 0) {
            return 0;
        }
        break;
    default:
        break;
    }
    switch (trail->state) {
    case 0:
        for (n0 = trail->list.next; (u32)(it = n0->item) != 1; n0 = n0->next) {
            PSMTXMultVec(it->mtx, &it->pos, &it->cur);
            it->count++;
            it->head++;
        }
        trail->state = 1;
    case 1:
        for (n1 = trail->list.next; (u32)(it = n1->item) != 1; n1 = n1->next) {
            f32 *dst;
            py = &it->cur.y;
            pz = &it->cur.z;
            it->prev.x = it->cur.x;
            it->prev.y = *py;
            it->prev.z = *pz;
            PSMTXMultVec(it->mtx, &it->pos, &it->cur);
            dst = (f32 *)it->points;
            dst[0] = it->cur.x;
            dst[1] = *py;
            dst[2] = *pz;
        }
        if (--trail->delay > 0) {
            break;
        }
        trail->state = 2;
    case 2: {
        FxTrailItem *it2;
        FxTrailNode *n2;
        for (n2 = trail->list.next; (u32)(it2 = n2->item) != 1; n2 = n2->next) {
            fxTrailBoltAddPoint(trail, it2);
            it2->prev.x = it2->cur.x;
            it2->prev.y = it2->cur.y;
            it2->prev.z = it2->cur.z;
            PSMTXMultVec(it2->mtx, &it2->pos, &it2->cur);
        }
        if (trail->life > -1) {
            if (--trail->life <= 0) {
                trail->state = 0xEF;
            }
        }
        break;
    }
    case 0xEF:
        trail->state = 0xF0;
        trail->life = trail->fadeTime;
    case 0xF0:
        trail->alpha = (f32)trail->life / (f32)trail->fadeTime;
        if (--trail->life < 0) {
            trail->state = 0xF1;
        }
        break;
    case 0xF1:
        HSD_GObjFree(trail->gobj);
        break;
    }
    return 0;
}

/* Random value between lo and hi. */
static inline f32 Trail_RandRange(f32 hi, f32 lo) {
    return lo + (hi - lo) * (s32)HSD_Rand() / 65536.0f;
}

void fxTrailBoltAddPoint(FxTrailBolt *a, FxTrailItem *b) {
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

    mtx = b->mtx;
    step = 1.0f / a->steps;
    PSMTXMultVec(mtx, &b->pos, (Vec *) pos);
    idx = b->head;
    t = 0.0f;
    if (b->count != 0) {
        if (idx != 0) {
            Trail_VecCopy(&b->points[idx - 1], (Vec *)&last);
        } else {
            Trail_VecCopy(&b->points[a->max - 1], (Vec *)&last);
        }
    } else {
        Trail_VecCopy(&b->points[0], (Vec *)&last);
    }
    for (i = 0; i < a->steps; i++) {
        t += step;
        Trail_VecScale(&b->prev, (Vec *)&v, (1.0f - t) * (1.0f - t) / 2);
        Trail_VecScale(&b->cur, (Vec *)&d, (1.0f - t) * t + 0.5f);
        Trail_VecScale((Vec *)&pos, (Vec *)&w, t * t / 2);
        Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&d);
        Trail_VecAdd((Vec *)&d, (Vec *)&w, (Vec *)&v);
        Trail_VecSub((Vec *)&v, (Vec *)&last, (Vec *)&d);
        len = PSVECMag((Vec *) d);
        seg = a->segLength;
        r = seg / 2;
        seg = Trail_RandRange(seg, r);
        for (j = 0; len > seg; j++) {
            if (j == 0) {
                Trail_VecNormalize((Vec *)&d, (Vec *)&dir);
                mtxFromYAxis(m, dir);
            }
            vecFromPolarDeg((Vec *) d, 90.0f, -180.0f + 360.0f * (s32)HSD_Rand() / 65536.0f);
            PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) d, (Vec *) d);
            Trail_VecNormalize((Vec *)&d, (Vec *)&d);
            Trail_VecScale((Vec *)&dir, (Vec *)&v, seg);
            r = a->jitter;
            Trail_VecScale((Vec *)&d, (Vec *)&d, -r + (r + r) * (s32)HSD_Rand() / 65536.0f);
            len -= seg;
            Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&w);
            Trail_VecAdd((Vec *)&w, (Vec *)&last, &b->points[idx]);
            Trail_VecCopy(&b->points[idx], (Vec *)&last);
            seg = a->segLength;
            seg = seg / 2 + (seg - seg / 2) * (s32)HSD_Rand() / 65536.0f;
            idx = (idx + 1) % a->max;
            if (b->count < a->max) {
                b->count++;
            }
        }
    }
    Trail_VecCopy((Vec *)&pos, &b->points[idx]);
    b->head = idx;
}

static GXColor fxTrailBoltAmbient = { 0, 0, 0, 0x80 };
static GXColor fxTrailBoltColor = { 0xFF, 0xFF, 0xFF, 0 };

void fxTrailBoltSetupGX(s32 *flagsPtr) {
    s32 mtx[12];
    u32 flags;
    u32 zTest;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, fxTrailBoltAmbient);
    GXSetChanMatColor(0, fxTrailBoltColor);
    flags = *flagsPtr;
    zTest = flags & 1;
    if ((zTest != 0) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (zTest != 0) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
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
    PSMTXIdentity((f32 (*)[4]) mtx);
    GXLoadTexMtxImm((f32 (*)[4]) mtx, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) mtx);
    GXLoadPosMtxImm((f32 (*)[4]) mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxTrailBoltGXProc(HSD_GObj *gobj, u32 pass) {
    void fxTrailBoltDraw(FxTrailBolt *, FxTrailItem *, Vec *);
    f32 v[3];
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    FxTrailBolt *p = HSD_GObjGetUserData(gobj);

    if (pass == 2) {
        f32 *a, *b;
        FxTrailNode *n;
        if (p->state == 0 || p->state == 1) {
            return;
        }
        fxTrailBoltSetupGX((s32 *) p);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 4);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fxTexLoad(p->tex->entries[0], p->image, 0, 0);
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
        while ((u32)n->item != 1) {
            FxTrailItem *it = n->item;
            fxTrailBoltDraw(p, it, (Vec *)v);
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

/* Texture length covered by a segment len widths long. */
static inline f32 Ribbon_TexLength(f32 len) {
    return 0.4f * len;
}

void fxTrailBoltDraw(FxTrailBolt *obj, FxTrailItem *trail, Vec *dir) {
    Vec normal;
    Vec left;
    Vec right;
    Vec delta;
    Vec *pn = &normal;
    Vec *pl = &left;
    Vec *pr = &right;
    Vec *pd = &delta;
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
            f32 len = PSVECMag((Vec *) &delta) / width;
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

void fxTrailBoltFree(void *data) {
    heapFree(&mainHeap, ((FxTrailBolt *)data)->items);
    taskDelete(data);
}

FxTrailParticle *fxTrailParticleCreate(Chr *owner, s32 linkNo, s32 bank, s32 id) {
    FxTrailParticle *r = (FxTrailParticle *)taskCreate(0x10, fxTrailParticleTask, sizeof(FxTrailParticle));
    if (r == NULL) {
        return NULL;
    }
    memset(r, 0, sizeof(FxTrailParticle));
    r->state = 0;
    r->owner = owner;
    if (owner != NULL) {
        r->targetNo = owner->playerId + 1;
    }
    r->ownerModel = owner->model;
    r->steps = 8;
    r->linkNo = linkNo;
    r->bank = bank;
    r->id = id;
    r->life = -1;
    return r;
}

void fxTrailParticleAdd(FxTrailParticle *s);
s32 fxTrailParticleTask(FxTrailParticle *o, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            o->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            SysWork *g = &sysWork;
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
        if (pauseState.active != 0) {
            return 0;
        }
        if (!(o->flags & 4) && o->ownerModel != o->owner->model) {
            o->state = 0xF1;
        }
        if (o->flags & 8) {
            Chr *r = o->owner;
            if (r != 0 && !(r->actionFlags & 0xC0000000)) {
                o->state = 0xF1;
            }
        }
    }
    switch (o->state) {
    case 0: {
        f32 *py, *pz;
        PSMTXMultVec(o->mtx, &o->pos, &o->cur);
        py = &o->cur.y;
        pz = &o->cur.z;
        o->prev.x = o->cur.x;
        o->prev.y = *py;
        o->prev.z = *pz;
        o->last[0] = o->cur.x;
        o->last[1] = *py;
        o->last[2] = *pz;
        if (o->flags & 0x40000) {
            f32 *d = &o->genSRT->translate.x;
            d[0] = o->cur.x;
            d[1] = *py;
            d[2] = *pz;
        }
        o->state = 1;
        break;
    }
    case 1: {
        f32 *py, *pz;
        o->last[0] = o->prev.x;
        o->last[1] = o->prev.y;
        o->last[2] = o->prev.z;
        py = &o->cur.y;
        pz = &o->cur.z;
        o->prev.x = o->cur.x;
        o->prev.y = *py;
        o->prev.z = *pz;
        PSMTXMultVec(o->mtx, &o->pos, &o->cur);
        if (o->flags & 0x40000) {
            f32 *d = &o->genSRT->translate.x;
            d[0] = o->cur.x;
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
            f32 *d = &o->genSRT->translate.x;
            d[0] = o->cur.x;
            d[1] = o->cur.y;
            d[2] = o->cur.z;
        }
        if (o->life > -1) {
            if (--o->life < 0) {
                o->state = 0xF1;
            }
        }
        break;
    case 0xF1:
        if (o->flags & 0x40000) {
            o->gen->genLife = 1;
        }
        taskDelete(o);
        break;
    }
    return 0;
}

void fxTrailParticleAdd(FxTrailParticle *s) {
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

    mtx = s->mtx;
    step = one / s->steps;
    t = step;
    PSMTXMultVec(mtx, &s->pos, (Vec *) pos);
    for (i = 0; i < s->steps; i++) {
        u = one - t;
        Trail_VecScale(&s->prev, (Vec *)&v, u * u / 2);
        Trail_VecScale(&s->cur, (Vec *)&d, u * t + 0.5f);
        Trail_VecScale((Vec *)&pos, (Vec *)&w, t * t / 2);
        Trail_VecAdd((Vec *)&v, (Vec *)&d, (Vec *)&d);
        Trail_VecAdd((Vec *)&d, (Vec *)&w, (Vec *)&v);
        Trail_VecSub((Vec *)&v, (Vec *)s->last, (Vec *)&d);
        len = PSVECMag((Vec *) d);
        for (k = 0; len > s->spacing; k++) {
            if (k == 0) {
                Trail_VecNormalize((Vec *)&d, (Vec *)&v);
                Trail_VecScale((Vec *)&v, (Vec *)&d, s->spacing);
            }
            Trail_VecAdd((Vec *)s->last, (Vec *)&d, (Vec *)s->last);
            if (s->flags & 0x10000) {
                fxTrailParticleAddParticle(s);
            } else {
                fxTrailParticleAddGenerator(s);
            }
            len -= s->spacing;
        }
        t += step;
    }
    /* the casts to the same type put the epilogue in the original order */
    Trail_VecCopy((Vec *)&s->cur, &s->prev);
    Trail_VecCopy((Vec *)&pos, (Vec *)&s->cur);
}

void fxTrailParticleAddGenerator(FxTrailParticle *s) {

    HSD_Generator *gen;

    gen = psStartGenerator(s->linkNo, s->bank, s->id);
    if (gen != NULL) {
        gen->pos.x = s->last[0];
        gen->pos.y = s->last[1];
        gen->pos.z = s->last[2];
    }
}

void fxTrailParticleAddParticle(FxTrailParticle *s) {
    HSD_Particle *particle;

    particle = psStartParticle(s->linkNo, s->bank, s->id);
    if (particle != NULL) {
        particle->pos.x = s->last[0];
        particle->pos.y = s->last[1];
        particle->pos.z = s->last[2];
    }
}

FxFlare *fxFlareCreate(Txg *tex, int flags, int count) {
    int size;
    HSD_GObj *gobj;
    FxFlarePart *parts;
    FxFlare *flare;
    FxFlarePart *part;

    flare = (FxFlare *)taskCreate(0x10, (void *)fxFlareTask, sizeof(FxFlare));
    if (flare == NULL) {
        return NULL;
    }
    gobj = GObj_Create(0xA073, 0x1E, 0);
    GObj_SetupGXLink(gobj, fxFlareGXProc, 0x2C, 0);
    size = Flare_PartsSize(count);
    parts = (FxFlarePart *)heapAlloc(&mainHeap, size);
    GObj_InitUserData(gobj, 0xA, fxFlareFree, flare);
    memset(flare, 0, sizeof(FxFlare));
    memset(parts, 0, size);
    flare->tex = tex;
    flare->flags = flags;
    Flare_InitList(flare);
    flare->parts = parts;
    flare->gobj = gobj;
    flare->count = count;
    for (; count > 0; count--) {
        part = parts++;
        Flare_AddPart(flare, part);
        part->owner = flare;
        *(s32 *)&part->color = -1;
    }
    return flare;
}
s32 fxFlareTask(FxFlare *flare, u32 msg) {
    ListNode *n;
    FxFlarePart *part;
    if (msg != 0) {
        if (msg & 1) {
            flare->state = 0xF1;
            return 1;
        }
        if ((flare->flags & 0x80) && (msg & 0x800) && sysWork.msgTarget == 0) {
            if (sysWork.msg == 0x3F3) {
                flare->flags |= 0x10000;
            }
            if (sysWork.msg == 0x3F2) {
                flare->flags &= ~0x10000;
            }
        }
        return 0;
    }
    switch (flare->state) {
    case 1:
        break;
    case 0:
        n = flare->list.next;
        while ((part = n->item) != LIST_END) {
            fxTexInitObj(&part->texObj, flare->tex->entries[0], part->image, 0);
            n = n->next;
        }
        flare->state = 1;
        break;
    case 0xF0:
    case 0xF1:
        HSD_GObjFree(flare->gobj);
        break;
    }
    return 0;
}

void fxFlareGXProc(HSD_GObj *gobj, u32 pass) {
    Vec p;
    Vec pos;
    f32 center[3];
    f32 point[3];
    GXColor color;
    FxFlare *flare = gobj->user_data;
    FxFlare *e2 = flare;
    HSD_CObj *cobj;
    f32 cx, cy, len, d, ax, ay, v28, v27, f31;
    f32 dx, dy;
    FxFlarePart *part;
    ListNode *n;

    if (pass == 2 && flare->state != 0 && !(flare->flags & 0x10000)) {
        if (flare->flags & 0x20000) {
            p.x = flare->pos.v.x;
            p.y = flare->pos.v.y;
            p.z = flare->pos.v.z;
        } else if (flare->flags & 0x40000) {
            p.x = flare->pos.v.x;
            p.y = flare->pos.v.y;
            p.z = flare->pos.v.z;
        } else if (flare->flags & 0x80000) {
            f32 (*m)[4] = flare->pos.mtx;
            p.x = m[0][3];
            p.y = m[1][3];
            p.z = m[2][3];
        }
        cobj = camGetCObj(0);
        fxProject(&e2->screenPos, cobj, &p);
        if (flare->screenPos.x < cobj->viewport.left || flare->screenPos.x > cobj->viewport.right) {
            return;
        }
        if (flare->screenPos.y < cobj->viewport.top || flare->screenPos.y > cobj->viewport.bottom) {
            return;
        }
        Trail_VecSub((Vec *)&cobj->eyepos->pos, (Vec *)&cobj->interest->pos, (Vec *)&center);
        Trail_VecSub((Vec *)&cobj->eyepos->pos, &p, (Vec *)&point);
        Trail_VecNormalize((Vec *)&center, (Vec *)&center);
        Trail_VecNormalize((Vec *)&point, (Vec *)&point);
        if (Trail_VecDot((Vec *)&center, (Vec *)&point) < 0.0f) {
            return;
        }
        f31 = fxFlareGetVisible(e2, &p, cobj);
        if (f31 <= 0.0f) {
            return;
        }
        cx = (cobj->viewport.left + cobj->viewport.right) / 2.0f;
        cy = (cobj->viewport.top + cobj->viewport.bottom) / 2.0f;
        ax = __abs((s32)(e2->screenPos.x - cx));
        ay = __abs((s32)(e2->screenPos.y - cy));
        if (0.75f * ax > ay) {
            d = cx - (30.0f + cobj->viewport.left);
            len = ax;
        } else {
            d = cy - (30.0f + cobj->viewport.top);
            len = ay;
        }
        if (flare->screenPos.x < 30.0f + cobj->viewport.left || flare->screenPos.x > cobj->viewport.right - 30.0f ||
            flare->screenPos.y < 30.0f + cobj->viewport.top || flare->screenPos.y > cobj->viewport.bottom - 30.0f) {
            v28 = 1.0f - (len - d) / 30.0f;
        } else {
            v28 = len / d;
        }
        v27 = 1.0f - len / (30.0f + d);
        v27 = v27 < 0.4f ? 0.4f : v27;
        center[0] = cx;
        center[1] = cy;
        center[2] = 0.0f;
        point[0] = flare->screenPos.x;
        point[1] = flare->screenPos.y;
        point[2] = 0.0f;
        vec2Lerp((Vec *)&center, (Vec *)&center, (Vec *)&point, 2.0f);
        fxFlareSetupGX();
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 0, 3, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        n = flare->list.next;
        part = n->item;
        vec2Lerp(&pos, (Vec *)&center, (Vec *)&point, part->dist);
        GXLoadTexObj(&part->texObj, 0);
        GXSetTevOrder(0, 0, 0, 4);
        color = part->color;
        color.a = f31 * (color.a * v27);
        GXSetTevColor(1, color);
        dx = flare->screenPos.x - cx;
        dy = flare->screenPos.y - cy;
        fxFlareDrawPartRot(part, &pos, mathAtan2(dy, dx));
        n = n->next;
        while ((part = n->item) != LIST_END) {
            vec2Lerp(&pos, (Vec *)&center, (Vec *)&point, part->dist);
            GXLoadTexObj(&part->texObj, 0);
            GXSetTevOrder(0, 0, 0, 4);
            color = part->color;
            color.a = f31 * (color.a * v28);
            GXSetTevColor(1, color);
            fxFlareDrawPart(part, &pos);
            n = n->next;
        }
        HSD_StateInvalidate(-1);
    }
}

f32 fxFlareGetVisible(FxFlare *flare, Vec *pos, HSD_CObj *cobj) {
    f32 m[3][4];
    Vec v;
    f32 res = 1.0f;
    s16 x = flare->screenPos.x;
    s16 y = flare->screenPos.y;
    u32 ref = 16777215.0f * flare->screenPos.z;
    f32 len;
    f32 r;
    s32 i;
    s32 ang;
    u32 z;

    HSD_CObjGetViewingMtx(cobj, m);
    v.x = v.z = 0.0f;
    v.y = flare->radius;
    PSMTXMultVecSR(m, &v, &v);
    v.x += pos->x;
    v.y += pos->y;
    v.z += pos->z;
    fxProject(&v, cobj, &v);
    v.x -= flare->screenPos.x;
    v.y -= flare->screenPos.y;
    v.z = 0.0f;
    len = PSVECMag(&v);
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
        if (px < cobj->viewport.left || px > cobj->viewport.right || py < cobj->viewport.top || py > cobj->viewport.bottom) {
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
        if (px < cobj->viewport.left || px > cobj->viewport.right || py < cobj->viewport.top || py > cobj->viewport.bottom) {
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

static GXColor fxFlareAmbient = { 0, 0, 0, 0x80 };
static GXColor fxFlareColor = { 0xFF, 0xFF, 0xFF, 0 };

void fxFlareSetupGX(void) {
    s32 mtx[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, fxFlareAmbient);
    GXSetChanMatColor(4, fxFlareColor);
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
    PSMTXIdentity((f32 (*)[4]) mtx);
    GXLoadTexMtxImm((f32 (*)[4]) mtx, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) mtx);
    GXLoadPosMtxImm((f32 (*)[4]) mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fogOff();
}

void fxFlareDrawPart(FxFlarePart *part, Vec *pos) {
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    s16 h = part->size / 2;

    GXBegin(0x98, 0, 4);
    GXPosition2s16((s16)pos->x - h, (s16)pos->y - h);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2s16((s16)pos->x + h, (s16)pos->y - h);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2s16((s16)pos->x - h, (s16)pos->y + h);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2s16((s16)pos->x + h, (s16)pos->y + h);
    GXTexCoord2f32(1.0f, 1.0f);
}

void fxFlareDrawPartRot(FxFlarePart *part, Vec *pos, s32 angle) {
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    s16 size = part->size;
    f32 r = size / 2.0f;
    s16 dx;
    s16 dy;

    GXBegin(0x98, 0, 4);
    dx = r * sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((angle + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)pos->x + dx, (s16)pos->y + dy);
    GXTexCoord2f32(0.0f, 0.0f);
    dx = r * sinTable[(((angle + 0x4000 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((angle + 0x4000 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)pos->x + dx, (s16)pos->y + dy);
    GXTexCoord2f32(1.0f, 0.0f);
    dx = r * sinTable[(((angle + 0xC000 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((angle + 0xC000 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)pos->x + dx, (s16)pos->y + dy);
    GXTexCoord2f32(0.0f, 1.0f);
    dx = r * sinTable[(((angle + 0x8000 + 2) >> 2) + 0x1000) & 0x3FFF];
    dy = r * sinTable[((angle + 0x8000 + 2) >> 2) & 0x3FFF];
    GXPosition2s16((s16)pos->x + dx, (s16)pos->y + dy);
    GXTexCoord2f32(1.0f, 1.0f);
}

void fxFlareFree(void *data) {
    heapFree(&mainHeap, ((FxFlare *) data)->parts);
    taskDelete(data);
}

FxSprite *fxSpriteCreate(s32 flags, Txg *tex, MtxPtr mtx) {
    HSD_GObj *gobj;
    FxSprite *sprite = (FxSprite *) heapAlloc(&mainHeap, sizeof(FxSprite));
    if (sprite == NULL) {
        return NULL;
    }
    gobj = GObj_Create(0x8000, 0x1E, 0);
    GObj_SetupGXLink(gobj, fxSpriteGXProc, 0x14, 0xFF);
    GObj_InitUserData(gobj, 0x75, fxSpriteFree, sprite);
    memset(sprite, 0, sizeof(FxSprite));
    sprite->flags = flags;
    sprite->unk4 = 0;
    sprite->gobj = gobj;
    sprite->tex = tex;
    sprite->mtx = mtx;
    return sprite;
}

static GXColor fxSpriteAmbient = { 0, 0, 0, 0 };
static GXColor fxSpriteColor = { 0xFF, 0xFF, 0xFF, 0 };

void fxSpriteSetupGX(s32 flags) {
    u32 zTest;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, fxSpriteAmbient);
    GXSetChanMatColor(4, fxSpriteColor);
    zTest = flags & 1;
    if ((zTest != 0) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (zTest != 0) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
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

void fxSpriteGXProc(HSD_GObj *gobj, u32 pass) {
    FxSprite *sprite = gobj->user_data;
    Vec pos;
    Vec right;
    Vec up;
    GXColor color = { 0, 0, 0, 0 };
    f32 m[3][4];
    Vec *pright = &right;
    Vec *pup = &up;
    f32 size;
    HSD_CObj *cobj;

    cobj = HSD_CObjGetCurrent();
    if (pass == 2) {
        fxSpriteSetupGX(sprite->flags);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fxTexLoad(sprite->tex->entries[0], 0, 0, 0);
        PSMTXIdentity(m);
        GXLoadTexMtxImm(m, 0x1E, 1);
        HSD_CObjGetViewingMtx(cobj, m);
        GXLoadPosMtxImm(m, 0);
        GXSetCurrentMtx(0);
        Trail_MtxGetTranslate(sprite->mtx, (Vec *)&pos);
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
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = 0.0f;
        GXPosition3f32(pos.x + right.x + up.x, pos.y + right.y + up.y, pos.z + right.z + up.z);
        GXWGFifo.f32 = 1.0f;
        GXWGFifo.f32 = 0.0f;
        GXPosition3f32(pos.x - right.x - up.x, pos.y - right.y - up.y, pos.z - right.z - up.z);
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = 1.0f;
        GXPosition3f32(pos.x + right.x - up.x, pos.y + right.y - up.y, pos.z + right.z - up.z);
        GXWGFifo.f32 = 1.0f;
        GXWGFifo.f32 = 1.0f;
        HSD_StateInvalidate(-1);
    }
}

void fxSpriteFree(void *data) {
    heapFree(&mainHeap, data);
}
