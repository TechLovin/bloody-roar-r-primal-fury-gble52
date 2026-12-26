/* 0x800D8B2C-0x800DB7BC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_800315DC.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_800C5380.h"
#include "auto/text_800D8B2C.h"
#include "auto/text_800DB7BC.h"
#include "auto/text_800E4388.h"
#include "game/eft_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/psappsrt.h"
#include "sysdolphin/baselib/psinterpret.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "string.h"

u32 *(*fxStartFuncs[29])() = {
    (u32 *(*)()) fxSendNone,
    (u32 *(*)()) fxSendJoint,
    (u32 *(*)()) fxSendJointValue,
    (u32 *(*)()) fxSendTwoJoints,
    (u32 *(*)()) fxSendPosDir,
    (u32 *(*)()) fxSendValues,
    (u32 *(*)()) fxSendJointValues,
    (u32 *(*)()) fxSendJointVec,
    (u32 *(*)()) fxSendJointNumber,
    (u32 *(*)()) fxSendJointAlpha,
    (u32 *(*)()) fxStartSpark,
    (u32 *(*)()) fxStartTrail,
    (u32 *(*)()) fxStartFlare,
    (u32 *(*)()) fxStartTrailMulti,
    (u32 *(*)()) fxStartBolt,
    (u32 *(*)()) fxStartBolts,
    (u32 *(*)()) fxStartTrailBolt,
    (u32 *(*)()) fxStartGeneratorAt,
    (u32 *(*)()) fxSendPosDirAt,
    (u32 *(*)()) fxStartTrailPart,
    (u32 *(*)()) fxSendEnemyJoint,
    (u32 *(*)()) fxStartGenerator,
    (u32 *(*)()) fxSendJointDir,
    (u32 *(*)()) fxSendJointFour,
    (u32 *(*)()) fxStartTrailParticle,
    (u32 *(*)()) fxSendJointThreeVec,
    (u32 *(*)()) fxSendJointDirThree,
    (u32 *(*)()) fxSendChildJoint,
    (u32 *(*)()) fxSendChildValues,
};

/* image and texture position of each kind of bolt and spark */
static f32 boltImages[8] = {0.0f, 1.0f, 2.0f, 3.0f, 0.0f, 1.0f, 2.0f, 3.0f};
static f32 boltTexStarts[8] = {0.5f, 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f};
static f32 boltTexSpeeds[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

u32 *fxStart(Script *script, s32 msg, s32 index, s32 *target, s32 chr, u32 *args) {
    if (target == NULL) {
        sysWork.msgTarget = 0;
    } else {
        sysWork.msgTarget = target[5] + 1;
    }
    sysWork.msg = msg;
    sysWork.msgPtrs[0] = (void *) chr;
    return fxStartFuncs[index](script, chr, args);
}

s32 fxSendNone(s32 a, s32 b, s32 arg2) {
    taskSendList(0x10, 0x800, 1);
    return arg2;
}

s32 *fxSendJoint(s32 a, u8 *arg1, s32 *arg2) {
    extern u32 modelGetMappedJointMtx(void *, void *, s32);
    u32 r;
    sysWork.msgArgs[0] = *arg2;
    r = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    sysWork.msgPtrs[1] = (void *) r;
    if (r != 0) {
        taskSendList(0x10, 0x800, 1);
    }
    return arg2 + 1;
}

s32 *fxSendJointValue(s32 a, u8 *arg1, s32 *arg2) {
    extern u32 modelGetMappedJointMtx(void *, void *, s32);
    u32 r = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    sysWork.msgPtrs[1] = (void *) r;
    if (r != 0) {
        sysWork.msgArgs[0] = arg2[1];
        sysWork.msgFloats[0] = *(f32 *)&arg2[1];
        sysWork.msgArgs[1] = arg2[0];
        taskSendList(0x10, 0x800, 1);
    }
    return arg2 + 2;
}

s32 *fxSendTwoJoints(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgPtrs[2] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if ((u32) sysWork.msgPtrs[1] != 0 && (u32) sysWork.msgPtrs[2] != 0) {
        taskSendList(0x10, 0x800, 1);
    }
    return arg2 + 2;
}

typedef struct EffVec {
    f32 x, y, z, w;
} EffVec;

/* effect parameters at sysWork, read by taskSendList's generators */

typedef struct EffFlags {
    s32 unk0;
    u32 flags;
} EffFlags;

static inline f32 *getJointMtx(Model *src, s32 joint) {
    return src->joints[joint].jobj->mtx[0];
}

/* the arguments' opcode word is in front of them */
static inline void startEffect(s32 *args, void *obj) {
    sysWork.msg = (u32)args[-1] >> 16;
    sysWork.msgPtrs[0] = obj;
    taskSendList(0x10, 0x800, 1);
}

static inline void setVector(f32 *dst, f32 *x, f32 *y, f32 *z) {
    dst[0] = *x;
    dst[1] = *y;
    dst[2] = *z;
}

u8 *fxSendPosDir(u8 *unused, u8 *a, u8 *b) {
    extern u8 *psStartGenerator(s32, s32, s32);
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *dirY;
    f32 *dirZ;
    f32 *pos;
    f32 *t;
    u8 *o;
    if (!(((EffFlags *)dbgOptions)->flags & 8)) {
        return b + 0xC;
    }
    t = (f32 *)modelGetMappedJointMtx(*(void **)(a + 0x10C), *(void **)(a + 0x108), *(s32 *)b);
    sysWork.workVec[0].x = t[3];
    pos = &sysWork.workVec[0].x;
    *(y = &pos[1]) = t[7];
    *(z = &pos[2]) = t[11];
    dir = &sysWork.workVec[1].x;
    vecFromPolar(dir, -(*(s32 *)(a + 0x280) + 0x8000),
                -((((*(s32 *)(a + 0x190) + *(s32 *)(a + 0x19C) + *(s32 *)(a + 0x278)) << 16) >> 16) - 0x4000));
    sysWork.msgArgs[0] = *(s32 *)(b + 4);
    sysWork.msgArgs[1] = *(s32 *)(b + 8);
    sysWork.msgFloats[0] = -(1.5f * (f32)*(u32 *)(b + 4) + 10.0f);
    taskSendList(0x10, 0x800, 1);
    if (((EffFlags *)dbgOptions)->flags & 0x10) {
        s32 st;
        if (optionData.blood != 0 && ((st = *(s32 *)(a + 0x7F4)) == 0xC || st == 2)) {
            o = psStartGenerator(0, 0, 2);
            dirY = &dir[1];
            dirZ = &dir[2];
            *(f32 *)(o + 8) = sysWork.msgFloats[0] / 2.0f;
            *(f32 *)(o + 8) *= 1.8f;
            setVector((f32 *)(o + 0x24), pos, y, z);
            setVector((f32 *)(o + 0x30), dir, dirY, dirZ);
            o = psStartGenerator(0, 0, 3);
            *(f32 *)(o + 8) = sysWork.msgFloats[0];
            *(f32 *)(o + 8) *= 1.2f;
            setVector((f32 *)(o + 0x24), pos, y, z);
            setVector((f32 *)(o + 0x30), dir, dirY, dirZ);
        } else {
            o = psStartGenerator(0, 5, 0);
            *(f32 *)(o + 8) = sysWork.msgFloats[0];
            setVector((f32 *)(o + 0x24), pos, y, z);
            setVector((f32 *)(o + 0x30), dir, &dir[1], &dir[2]);
        }
    }
    return b + 0xC;
}

s32 *fxSendValues(s32 a, u8 *arg1, s32 *arg2) {
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[1];
    sysWork.msgArgs[2] = arg2[2];
    sysWork.msgFloats[0] = *(f32 *)&arg2[0];
    sysWork.msgFloats[1] = *(f32 *)&arg2[1];
    sysWork.msgFloats[2] = *(f32 *)&arg2[2];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fxSendJointValues(s32 a, u8 *arg1, s32 *arg2) {
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[1];
    sysWork.msgArgs[2] = arg2[2];
    sysWork.msgFloats[0] = *(f32 *)&arg2[1];
    sysWork.msgFloats[1] = *(f32 *)&arg2[2];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fxSendJointVec(s32 a, u8 *arg1, s32 *arg2) {
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[1];
    sysWork.msgFloats[1] = *(f32 *)&arg2[1];
    sysWork.workVec[0].x = *(f32 *)&arg2[2];
    sysWork.workVec[0].y = *(f32 *)&arg2[3];
    sysWork.workVec[0].z = *(f32 *)&arg2[4];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fxSendJointNumber(s32 a, u8 *arg1, s32 *arg2) {
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[1];
    sysWork.msgFloats[0] = *(f32 *)&arg2[2];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 3;
}

u8 *fxSendJointAlpha(void *arg0, u8 *arg1, u8 *arg2) {
    SysWork *g;
    s32 t;
    f32 sp[2];
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)arg2);
    g = &sysWork;
    g->msgArgs[0] = *(s32 *)(arg2 + 4);
    g->msgArgs[1] = *(s32 *)(arg2 + 8);
    g->msgArgs[2] = *(s32 *)(arg2 + 0xC);
    g->msgArgs[3] = *(s32 *)(arg2 + 0x10);
    g->msgFloats[0] = (f32)(u8)*(s32 *)(arg2 + 4) / 255.0f;
    g->msgFloats[1] = *(f32 *)(arg2 + 0x14);
    t = *(s32 *)(arg2 + 8);
    switch (t) {
    case 0:
    case 1:
    case 2:
    case 3:
        arg2 += 0x18;
        break;
    case 4: {
        s32 r = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(arg2 + 0x18));
        vecFromPolarX(sp, -(*(s32 *)(arg2 + 0x1C) * 16 - 0x8000), *(s32 *)(arg2 + 0x20) * 16 + 0x4000);
        PSMTXMultVecSR((f32 (*)[4]) r, (Vec *) sp, (Vec *) &g->workVec[0]);
        arg2 += 0x24;
        break;
    }
    }
    taskSendList(0x10, 0x800, 1);
    return arg2;
}

u8 *fxStartSpark(s32 unused, s32 *arg0, s32 *arg1) {
    s32 kind = arg1[0];
    s32 h;
    s16 *s;
    u8 *p = (u8 *)arg1;
    u8 *r;
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
        p += 4;
        switch (kind) {
        case 0: p += 0x28; break;
        case 1: p += 0x28; break;
        case 2: p += 0x34; break;
        case 3: p += 0x28; break;
        }
        return p;
    }
    p += 4;
    h = txgLoad((s32)("chr/cmn/1100"), 0);
    {
        s32 idx = *(s32 *)p;
        if (idx >= 100) {
            idx -= 100;
        }
        s = fxSparkPaths[idx];
    }
    for (;;) {
        r = (u8 *)fxSparkCreate(arg0, h, *s, *(s32 *)(p + 8), *(s32 *)(p + 0xC));
        if (r == 0) {
            break;
        }
        *(s16 **)(r + 0x4C) = s;
        if ((u32)*(s32 *)p >= 100) {
            *(u32 *)r |= 0x40000;
        }
        {
            s32 look = *(s32 *)(p + 4);
            *(s32 *)(r + 0x28) = (s32)boltImages[look];
            *(f32 *)(r + 0x2C) = boltTexStarts[look];
            *(f32 *)(r + 0x30) = boltTexSpeeds[look];
        }
        *(s32 **)(r + 0x18) = arg0;
        *(s16 *)(r + 0x4A) = *(s32 *)(p + 0x10);
        *(f32 *)(r + 0x50) = *(f32 *)(p + 0x14);
        *(f32 *)(r + 0x54) = *(f32 *)(p + 0x18);
        *(f32 *)(r + 0x58) = *(f32 *)(p + 0x1C);
        *(f32 *)(r + 0x5C) = *(f32 *)(p + 0x20);
        *(f32 *)(r + 0x60) = *(f32 *)(p + 0x24);
        switch (kind) {
        case 0: break;
        case 1: *(u32 *)r |= 4; break;
        case 2:
            *(u32 *)r |= 0x10000;
            *(s16 *)(r + 0x64) = *(s32 *)(p + 0x28);
            *(s32 *)(r + 0x68) = *(s32 *)(p + 0x2C);
            *(s32 *)(r + 0x6C) = *(s32 *)(p + 0x30);
            break;
        case 3: *(u32 *)r |= 0x20004; break;
        }
        s++;
        while (*s > 0) {
            s++;
        }
        if (*s < 0) {
            break;
        }
        s++;
    }
    switch (kind) {
    case 0: p += 0x28; break;
    case 1: p += 0x28; break;
    case 2: p += 0x34; break;
    case 3: p += 0x28; break;
    }
    return p;
}

void *fxStartTrail(void *unused, Chr *arg0, u8 *arg1) {
    FxTrail *r;
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fxTrailCreate(arg0, (MtxPtr)modelGetMappedJointMtx(arg0->motion, arg0->model, *(s32 *)arg1), *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
    if (r != NULL) {
        u32 v;
        r->pos.x = *(f32 *)(arg1 + 0x10);
        r->pos.y = *(f32 *)(arg1 + 0x14);
        r->pos.z = *(f32 *)(arg1 + 0x18);
        v = *(u32 *)(arg1 + 0x1C);
        r->color.r = v >> 24;
        r->color.g = (v >> 16) & 0xFF;
        r->color.b = (v >> 8) & 0xFF;
        r->color.a = v & 0xFF;
        v = *(u32 *)(arg1 + 0x20);
        r->edgeColor.r = v >> 24;
        r->edgeColor.g = (v >> 16) & 0xFF;
        r->edgeColor.b = (v >> 8) & 0xFF;
        r->edgeColor.a = v & 0xFF;
        r->width = *(f32 *)(arg1 + 0x24);
        r->taper = *(f32 *)(arg1 + 0x28);
        r->delay = *(s32 *)(arg1 + 0x2C);
        r->life = *(s32 *)(arg1 + 0x30);
        r->fadeTime = *(s32 *)(arg1 + 0x34);
    }
    return arg1 + 0x38;
}

void *fxStartFlare(void *arg0, s32 arg1, void *arg2) {
    s32 *p = (s32 *)(*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x10) + 0x5c) + *(s32 *)arg2);
    u8 *o;
    s16 *a;
    f32 *c;
    s32 *d;
    u8 *ent;
    void **n;
    s32 r;
    s32 pad[2];
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
        return (u8 *)arg2 + 0x10;
    }
    r = txgLoad((s32)p, 0);
    while (1) {
        s32 v = *p;
        if (!(v & 0xFF000000) || !(v & 0xFF0000) || !(v & 0xFF00) || !(v & 0xFF)) {
            break;
        }
        p++;
    }
    o = fxFlareCreate(r, p[1], p[2]);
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

/* effect made of several parts (created by fxTrailMultiCreate) and its description in the data */
typedef struct EffPartDef {
    s32 joint;
    f32 pos[3];
    u8 color[4];
} EffPartDef;
typedef struct EffPartsDef {
    s32 flags;
    s32 count;
    s32 center;
    s32 points;
    s32 steps;
    f32 taper;
    s32 delay;
    s32 life;
    s32 fadeTime;
    s32 stopMsg;
    EffPartDef parts[1];
} EffPartsDef;

static inline void initEffPart(FxTrailMultiItem *part, EffPartDef *def) {
    int j;
    for (j = 0; j < 3; j++) {
        ((f32 *)&part->pos)[j] = def->pos[j];
    }
    for (j = 0; j < 4; j++) {
        ((u8 *)&part->color)[j] = def->color[j];
    }
}

u8 *fxStartTrailMulti(Script *script, Chr *chr, s32 *arg2) {
    EffPartsDef *q;
    FxTrailMultiItem *e;
    EffPartDef *s;
    FxTrailMulti *r;
    int i;

    if (!(((EffFlags *)dbgOptions)->flags & 8)) {
        switch (arg2[0]) {
        case 0:
            arg2 += 2;
            break;
        case 1:
            arg2 += 3;
            break;
        }
        return (u8 *)arg2;
    }
    switch (*arg2++) {
    case 0:
        q = (EffPartsDef *)(SCR_MAIN(script)->script.code + arg2[0]);
        r = fxTrailMultiCreate(chr, q->flags, q->count, q->center, q->points, q->steps);
        if (r != NULL) {
            r->taper = q->taper;
            r->delay = q->delay;
            r->life = q->life;
            r->fadeTime = q->fadeTime;
            r->stopMsg = q->stopMsg;
            for (i = 0, s = q->parts; i < r->count; i++) {
                e = &r->items[i];
                e->mtx = (MtxPtr)modelGetMappedJointMtx(chr->motion, chr->model, q->parts[i].joint);
                initEffPart(e, &s[i]);
            }
        }
        arg2++;
        break;
    case 1:
        if (*(u32 *)chr->motion & 4) {
            q = (EffPartsDef *)(SCR_MAIN(script)->script.code + arg2[1]);
        } else {
            q = (EffPartsDef *)(SCR_MAIN(script)->script.code + arg2[0]);
        }
        r = fxTrailMultiCreate(chr, q->flags, q->count, q->center, q->points, q->steps);
        if (r != NULL) {
            r->taper = q->taper;
            r->delay = q->delay;
            r->life = q->life;
            r->fadeTime = q->fadeTime;
            r->stopMsg = q->stopMsg;
            for (i = 0, s = q->parts; i < r->count; i++) {
                e = &r->items[i];
                e->mtx = chr->model->joints[s[i].joint].jobj->mtx;
                initEffPart(e, &s[i]);
            }
        }
        arg2 += 2;
        break;
    case 2:
        q = (EffPartsDef *)(SCR_MAIN(script)->script.code + arg2[0]);
        r = fxTrailMultiCreate(chr, q->flags, q->count, q->center, q->points, q->steps);
        if (r != NULL) {
            r->taper = q->taper;
            r->delay = arg2[1];
            r->life = arg2[2];
            r->fadeTime = arg2[3];
            r->stopMsg = q->stopMsg;
            for (i = 0, s = q->parts; i < r->count; i++) {
                e = &r->items[i];
                e->mtx = (MtxPtr)modelGetMappedJointMtx(chr->motion, chr->model, q->parts[i].joint);
                initEffPart(e, &s[i]);
            }
        }
        arg2 += 4;
        break;
    }
    return (u8 *)arg2;
}
/* effect object as set up by fxStartBolts */
typedef struct EffObj {
    u8 pad0[0x14];
    s32 unk14;
    f32 width;
    f32 unk1C;
    u8 pad20[0xC];
    s16 maxPoints;
    s32 step;
    f32 unk34;
    f32 length;
    f32 branchRate;
    u8 pad40[0x20];
    f32 pos[3];
    f32 dir[3];
    s32 spreadMin;
    s32 spreadMax;
    f32 bendAngle;
    s16 shots;
    s16 interval;
    s16 unk88;
    s16 fadeTime;
    s16 perShot;
} EffObj;

/* Translation column of a 3x4 matrix. */
static inline void mtxGetPos(f32 *m, EffVec *out) {
    out->x = m[3];
    out->y = m[7];
    out->z = m[11];
}

/* Sine table index of a 16-bit angle, rounded to the nearest entry. */
static inline s32 angleToIndex(s32 angle) {
    return (angle + 2) >> 2;
}

static inline void vecCopy(EffVec *in, EffVec *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

s32 *fxStartBolt(s32 unused, u8 *arg0, s32 *arg1) {
    s32 r;
    s32 kind = arg1[0];
    s32 a;
    s32 b;
    s32 *p = arg1 + 1;
    s32 d;
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
        switch (kind) {
        case 0: p = (s32 *)((u8 *)p + 0x44); break;
        case 1: p = (s32 *)((u8 *)p + 0x48); break;
        }
        return p;
    }
    a = txgLoad((s32)("chr/cmn/1100"), 0);
    b = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
    {
        s32 c = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[1]);
        if (**(u32 **)(arg0 + 0x10C) & 4) {
            d = p[3] * 16;
            d = d + (0x8000 - d) * 2;
        } else {
            d = p[3] * 16;
        }
        switch (kind) {
        case 0:
        case 1:
            r = 0x120001;
            break;
        }
        r = (s32)fxBoltCreate(r, (s32 *)arg0, a, b, c);
    }
    if (r != 0) {
        u8 *e = (u8 *)r;
        s32 look;
        switch (kind) {
        case 1:
            *(s16 *)(e + 0x2A) = p[0x11];
        case 0:
            vecFromPolarX((f32 *)(e + 0x54), -(p[2] * 16 - 0x8000), d + 0x4000);
            *(s32 *)(e + 0x78) = 182.04445f * *(f32 *)&p[4];
            *(s32 *)(e + 0x7C) = 182.04445f * *(f32 *)&p[5];
            p += 6;
            break;
        }
        look = p[0];
        *(s32 *)(e + 0x14) = boltImages[look];
        *(f32 *)(e + 0x18) = boltTexStarts[look];
        *(f32 *)(e + 0x1C) = boltTexSpeeds[look];
        *(s16 *)(e + 0x84) = p[1];
        *(s16 *)(e + 0x8C) = p[2];
        *(s16 *)(e + 0x2C) = p[3];
        *(s32 *)(e + 0x30) = p[4];
        *(s16 *)(e + 0x86) = p[5];
        *(s16 *)(e + 0x8A) = p[6];
        *(f32 *)(e + 0x34) = *(f32 *)&p[7];
        *(f32 *)(e + 0x38) = *(f32 *)&p[8];
        *(f32 *)(e + 0x80) = *(f32 *)&p[9];
        *(f32 *)(e + 0x3C) = *(f32 *)&p[10];
    }
    switch (kind) {
    case 0: p = (s32 *)((u8 *)p + 0x2C); break;
    case 1: p = (s32 *)((u8 *)p + 0x30); break;
    }
    return p;
}

s32 *fxStartBolts(s32 unused, u8 *arg0, s32 *arg1) {
    EffObj *e;
    f32 *b;
    u32 n;
    s32 *q;
    s32 kind = arg1[0];
    s32 r;
    s32 a;
    s32 step;
    u32 i;
    s32 look;
    s32 *p = arg1 + 1;
    if (!(((EffFlags *)dbgOptions)->flags & 8)) {
        switch (kind) {
        case 0: p += 0x11; break;
        case 1: p += 0x11; break;
        }
        return p;
    }
    a = txgLoad((s32)("chr/cmn/1100"), 0);
    b = (f32 *)modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
    switch (kind) {
    case 0:
    case 1:
        r = 0x480001;
        break;
    }
    n = p[1];
    step = 0x10000 / n;
    for (i = 0; i < n; i++) {
        e = (EffObj *)fxBoltCreate(r, (s32 *)arg0, a, 0, 0);
        if (e == NULL) break;
        q = p;
        switch (kind) {
        case 0:
        case 1: {
            f32 v[3];
            f32 s;
            s32 ang = i * step;
            s32 idx;
            mtxGetPos(b, (EffVec *)v);
            s = ((f32 *)p)[3] + (((f32 *)p)[4] - ((f32 *)p)[3]) * (f32)(s32)HSD_Rand() / 65536.0f;
            idx = angleToIndex(ang);
            v[0] += s * sinTable[(idx + 0x1000) & 0x3FFF];
            v[1] = *(f32 *)(arg0 + 0x154);
            v[2] += s * sinTable[idx & 0x3FFF];
            vecCopy((EffVec *)v, (EffVec *)e->pos);
            vecFromPolar(e->dir, 182.04445f * ((f32 *)q)[2], 0x18000 - ang);
            e->spreadMin = 182.04445f * ((f32 *)p)[5];
            e->spreadMax = 182.04445f * ((f32 *)p)[6];
            q += 7;
            break;
        }
        }
        look = q[0];
        e->unk14 = boltImages[look];
        e->width = boltTexStarts[look];
        e->unk1C = boltTexSpeeds[look];
        e->shots = q[1];
        e->perShot = q[2];
        e->maxPoints = q[3];
        e->step = q[4];
        e->interval = q[5];
        e->fadeTime = q[6];
        e->unk34 = ((f32 *)q)[7];
        e->length = ((f32 *)q)[8];
        e->bendAngle = ((f32 *)q)[9];
        e->branchRate = ((f32 *)q)[10];
    }
    switch (kind) {
    case 0: p += 0x12; break;
    case 1: p += 0x12; break;
    }
    return p;
}


typedef struct TrailBoltItemDef {
    s32 joint;
    Vec pos;
} TrailBoltItemDef;

typedef struct TrailBoltDef {
    s32 flags;
    s32 count;
    s32 points;
    s32 steps;
    s32 kind; /* index into boltImages, boltTexStarts and boltTexSpeeds */
    s32 delay;
    s32 life;
    s32 fadeTime;
    f32 width;
    f32 segLength;
    f32 jitter;
    TrailBoltItemDef items[1];
} TrailBoltDef;

#pragma push
#pragma inline_depth(0)
u8 *fxStartTrailBolt(Script *script, Chr *chr, s32 *arg2) {
    TrailBoltDef *e;
    FxTrailItem *it;
    FxTrailNode *n;
    FxTrailBolt *r;
    s32 i;
    s32 id;
    s32 pad[2];

    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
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
        e = (TrailBoltDef *)(arg2 + 1);
        arg2 += 0x10;
        break;
    case 1:
        e = (TrailBoltDef *)(SCR_MAIN(script)->script.code + arg2[1]);
        arg2 += 2;
        break;
    }
    id = txgLoad((s32)("chr/cmn/1100"), 0);
    r = fxTrailBoltCreate(e->flags, id, chr, e->count, e->points, e->steps);
    if (r != NULL) {
        TrailBoltDef *base = e;
        TrailBoltItemDef *q = e->items;
        s32 look = e->kind;
        r->image = (s32)boltImages[look];
        r->texStart = boltTexStarts[look];
        r->unk20 = boltTexSpeeds[look];
        r->delay = e->delay;
        r->life = e->life;
        r->fadeTime = e->fadeTime;
        r->width = e->width;
        r->segLength = e->segLength;
        r->jitter = e->jitter;
        n = r->list.next;
        for (i = 0; (it = n->item) != (FxTrailItem *)1; i++, n = n->next) {
            it->mtx = (MtxPtr)modelGetMappedJointMtx(chr->motion, chr->model, base->items[i].joint);
            it->pos.x = q[i].pos.x;
            it->pos.y = q[i].pos.y;
            it->pos.z = q[i].pos.z;
        }
    }
    return (u8 *)arg2;
}
#pragma pop

u8 *fxStartGeneratorAt(s32 a, s32 b, u8 *arg2) {
    extern u8 *psStartGenerator(s32, s32, s32);
    s32 t = *(s32 *)arg2;
    u8 *c28 = sysWork.msgPtrs[2];
    u8 *c31 = sysWork.msgPtrs[3];
    u8 *c29 = sysWork.msgPtrs[4];
    u8 *p = arg2 + 4;
    u8 *o;
    u8 *s;
    f32 sp20[3];
    f32 sp14[3];
    if ((*(u32 *)((u8 *)dbgOptions + 4) & 0x18) != 0x18) {
        switch (t) {
        case 0: p += 4; break;
        case 1: p += 0x10; break;
        case 2: p += 0x14; break;
        }
        return p;
    }
    if (optionData.blood == 0) {
        switch (t) {
        case 0: p += 4; break;
        case 1: p += 0x10; break;
        case 2: p += 0x14; break;
        }
        return p;
    }
    switch (t) {
    case 0:
        o = psStartGenerator(0, 0, 2);
        s = (u8 *)modelGetMappedJointMtx(*(void **)(c28 + 0x10C), *(void **)(c28 + 0x108), *(s32 *)p);
        *(f32 *)(o + 0x24) = *(f32 *)(s + 0xC);
        *(f32 *)(o + 0x28) = *(f32 *)(s + 0x1C);
        *(f32 *)(o + 0x2C) = *(f32 *)(s + 0x2C);
        vecFromPolar((f32 *)(o + 0x30), -(*(s32 *)(c31 + 0x280) + 0x8000), -((((*(s32 *)(c31 + 0x278) + (*(s32 *)(c31 + 0x190) + *(s32 *)(c31 + 0x19C))) << 16) >> 16) - 0x4000));
        p += 4;
        *(f32 *)(o + 8) = -(1.5f * (f32)*(s32 *)(c31 + 0x27C) + 10.0f);
        *(f32 *)(o + 8) *= 1.8f;
        break;
    case 1:
        o = psStartGenerator(0, 0, 2);
        s = (u8 *)modelGetMappedJointMtx(*(void **)(c28 + 0x10C), *(void **)(c28 + 0x108), *(s32 *)p);
        *(f32 *)(o + 0x24) = *(f32 *)(s + 0xC);
        *(f32 *)(o + 0x28) = *(f32 *)(s + 0x1C);
        *(f32 *)(o + 0x2C) = *(f32 *)(s + 0x2C);
        c29 = (u8 *) (*(Model **)(c29 + 0x108))->joints[0].jobj->mtx;
        vecFromPolarX(sp20, -(*(s32 *)(p + 4) * 16 - 0x8000), *(s32 *)(p + 8) * 16 + 0x4000);
        PSMTXMultVecSR((f32 (*)[4]) c29, (Vec *) sp20, (Vec *) (o + 0x30));
        *(f32 *)(o + 8) = -(f32)*(u32 *)(p + 0xC);
        p += 0x10;
        *(f32 *)(o + 8) *= 1.8f;
        break;
    case 2: {
        s16 *tbl;
        s32 idx = *(s32 *)p;
        s32 v;
        ModelJoint *joint;
        u8 *x = *(u8 **)(c29 + 0x10C);
        if (*(u32 *)x & 4) {
            tbl = *(s16 **)(x + 0x28);
        } else {
            tbl = *(s16 **)(x + 0x24);
        }
        if (idx < tbl[0]) {
            v = tbl[idx + 1];
        } else {
            v = idx;
        }
        joint = &(*(Model **)(c29 + 0x108))->joints[v];
        o = psStartGeneratorJObj(0, 0, 2, joint->jobj);
        *(f32 *)(o + 0x24) = *(f32 *)(o + 0x28) = *(f32 *)(o + 0x2C) = 0.0f;
        vecFromPolarX((f32 *)(o + 0x30), -(*(s32 *)(p + 4) * 16 - 0x8000), *(s32 *)(p + 8) * 16 + 0x4000);
        *(f32 *)(o + 8) = -*(f32 *)(p + 0xC);
        *(f32 *)(o + 8) *= 1.8f;
        *(u16 *)(o + 0x14) = (u16)*(u32 *)(p + 0x10);
        p += 0x14;
        break;
    }
    }
    return p;
}

u8 *fxSendPosDirAt(s32 d0, s32 d1, s32 *arg0) {
    f32 sp[4];
    f32 pad[6];
    s32 t;
    u8 *a;
    u8 *b;
    s32 v;
    s32 flag;
    u8 *p;
    u8 *m;
    s32 r;
    u8 *q;
    p = (u8 *)(arg0 + 1);
    flag = 0;
    t = arg0[0];
    a = sysWork.msgPtrs[2];
    b = sysWork.msgPtrs[3];
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
        switch (t) {
        case 0: p += 0xC; break;
        case 1:
        case 2: p += 0x1C; break;
        }
        return p;
    }
    m = (u8 *)modelGetMappedJointMtx(*(void **)(a + 0x10C), *(void **)(a + 0x108), *(s32 *)p);
    ((Vec *) &sysWork.workVec[0])->x = *(f32 *)(m + 0xC);
    ((Vec *) &sysWork.workVec[0])->y = *(f32 *)(m + 0x1C);
    ((Vec *) &sysWork.workVec[0])->z = *(f32 *)(m + 0x2C);
    if (**(u32 **)(a + 0x10C) & 4) {
        s32 k = *(s32 *)(p + 0x10) * 16;
        r = k + ((0x8000 - k) * 2);
    } else {
        r = *(s32 *)(p + 0x10) * 16;
    }
    switch (t) {
    case 0:
        vecFromPolar(&sysWork.workVec[1].x, -(*(s32 *)(b + 0x280) + 0x8000),
                    -((((*(s32 *)(b + 0x190) + *(s32 *)(b + 0x19C)) + *(s32 *)(b + 0x278)) << 16 >> 16) - 0x4000));
        v = *(s32 *)(b + 0x27C);
        if (optionData.blood != 0) {
            s32 w = *(s32 *)(b + 0x7F4);
            if (w == 0xC || w == 2) flag = 1;
        }
        break;
    case 1: {
        void *mat = (*(Model **)(b + 0x108))->joints[0].jobj->mtx;
        vecFromPolarX(sp, -(*(s32 *)(p + 0xC) * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, (Vec *) sp, (Vec *) &sysWork.workVec[1]);
        v = *(s32 *)(p + 0x14);
        if (optionData.blood != 0 && *(u32 *)(p + 0x18) == 1) flag = 1;
        break;
    }
    case 2: {
        void *mat = (*(Model **)(a + 0x108))->joints[0].jobj->mtx;
        vecFromPolarX(sp, -(*(s32 *)(p + 0xC) * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, (Vec *) sp, (Vec *) &sysWork.workVec[1]);
        v = *(s32 *)(p + 0x14);
        if (optionData.blood != 0 && *(u32 *)(p + 0x18) == 1) flag = 1;
        break;
    }
    }
    sysWork.msgTarget = 0;
    sysWork.msgPtrs[0] = a;
    sysWork.msgArgs[0] = v;
    if (*(u32 *)(p + 4) == 0) {
        sysWork.msg = 0;
    } else {
        sysWork.msg = 0xE;
        sysWork.msgArgs[1] = *(s32 *)(p + 8);
    }
    taskSendList(0x10, 0x800, 1);
    if (*(u32 *)((u8 *)dbgOptions + 4) & 0x10) {
        if (flag == 0) {
            q = (u8 *)psStartGenerator(0, 5, 0);
            *(f32 *)(q + 8) = -(1.5f * (f32)v + 10.0f);
            *(f32 *)(q + 0x24) = ((Vec *) &sysWork.workVec[0])->x;
            *(f32 *)(q + 0x28) = ((Vec *) &sysWork.workVec[0])->y;
            *(f32 *)(q + 0x2C) = ((Vec *) &sysWork.workVec[0])->z;
            *(f32 *)(q + 0x30) = ((Vec *) &sysWork.workVec[1])->x;
            *(f32 *)(q + 0x34) = ((Vec *) &sysWork.workVec[1])->y;
            *(f32 *)(q + 0x38) = ((Vec *) &sysWork.workVec[1])->z;
        } else {
            q = (u8 *)psStartGenerator(0, 0, 2);
            *(f32 *)(q + 8) = -(8.0f + (f32)v);
            *(f32 *)(q + 8) *= 1.8f;
            *(f32 *)(q + 0x24) = ((Vec *) &sysWork.workVec[0])->x;
            *(f32 *)(q + 0x28) = ((Vec *) &sysWork.workVec[0])->y;
            *(f32 *)(q + 0x2C) = ((Vec *) &sysWork.workVec[0])->z;
            *(f32 *)(q + 0x30) = ((Vec *) &sysWork.workVec[1])->x;
            *(f32 *)(q + 0x34) = ((Vec *) &sysWork.workVec[1])->y;
            *(f32 *)(q + 0x38) = ((Vec *) &sysWork.workVec[1])->z;
            q = (u8 *)psStartGenerator(0, 0, 3);
            *(f32 *)(q + 8) = -(1.5f * (f32)v + 10.0f);
            *(f32 *)(q + 8) *= 1.2f;
            *(f32 *)(q + 0x24) = ((Vec *) &sysWork.workVec[0])->x;
            *(f32 *)(q + 0x28) = ((Vec *) &sysWork.workVec[0])->y;
            *(f32 *)(q + 0x2C) = ((Vec *) &sysWork.workVec[0])->z;
            *(f32 *)(q + 0x30) = ((Vec *) &sysWork.workVec[1])->x;
            *(f32 *)(q + 0x34) = ((Vec *) &sysWork.workVec[1])->y;
            *(f32 *)(q + 0x38) = ((Vec *) &sysWork.workVec[1])->z;
        }
    }
    switch (t) {
    case 0: p += 0xC; break;
    case 1:
    case 2: p += 0x1C; break;
    }
    return p;
}

void *fxStartTrailPart(void *unused, void *unused2, u8 *arg1) {
    FxTrail *r;
    u32 v;
    u32 w;
    s32 pad[2];
    Model *base = sysWork.msgPtrs[2];
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fxTrailCreate(NULL, base->joints[*(s32 *)arg1].jobj->mtx, *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
    if (r != NULL) {
        r->pos.x = *(f32 *)(arg1 + 0x10);
        r->pos.y = *(f32 *)(arg1 + 0x14);
        r->pos.z = *(f32 *)(arg1 + 0x18);
        v = *(u32 *)(arg1 + 0x1C);
        r->color.r = v >> 24;
        r->color.g = (v >> 16) & 0xFF;
        r->color.b = (v >> 8) & 0xFF;
        r->color.a = v & 0xFF;
        w = *(u32 *)(arg1 + 0x20);
        r->edgeColor.r = w >> 24;
        r->edgeColor.g = (w >> 16) & 0xFF;
        r->edgeColor.b = (w >> 8) & 0xFF;
        r->edgeColor.a = w & 0xFF;
        r->width = *(f32 *)(arg1 + 0x24);
        r->taper = *(f32 *)(arg1 + 0x28);
        r->delay = *(s32 *)(arg1 + 0x2C);
        r->life = *(s32 *)(arg1 + 0x30);
        r->fadeTime = *(s32 *)(arg1 + 0x34);
    }
    return arg1 + 0x38;
}

s32 *fxSendEnemyJoint(s32 a, u8 *arg1, s32 *arg2) {
    u8 *p = *(u8 **)(arg1 + 0x38);
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgPtrs[2] = (void *) modelGetMappedJointMtx(*(void **)(p + 0x10C), *(void **)(p + 0x108), arg2[1]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[1];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 2;
}

/* Moves p past the arguments of an effect generator command. */
#define SKIP_GENERATOR_ARGS(p, type) \
    switch (type) { \
    case 0: \
    case 2: \
    case 3: \
    case 5: \
    case 6: \
    case 8: \
        p += 7; \
        break; \
    case 1: \
    case 4: \
    case 7: \
        p += 10; \
        break; \
    case 9: \
        p += 8; \
        break; \
    case 10: \
        p += 11; \
        break; \
    case 11: \
        p += 8; \
        break; \
    case 12: \
        p += 8; \
        break; \
    case 13: \
        p += 11; \
        break; \
    case 14: \
        p += 8; \
        break; \
    }

u32 *fxStartGenerator(int unused, u8 *obj, u32 *args) {
    extern u8 *psStartGenerator(s32, s32, s32);
    u8 *mtx;
    s32 n;
    u8 *appGen;
    s32 type = args[0];
    s32 sub = args[2];
    u8 *gen;
    u8 *srt;
    u32 *p = args + 1;
    s32 event;
    if ((*(u32 *)((u8 *)dbgOptions + 4) & 0x18) != 0x18) {
        SKIP_GENERATOR_ARGS(p, type);
        return p;
    }
    mtx = (u8 *)modelGetMappedJointMtx(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[0]);
    switch (type) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 9:
    case 10:
    case 12:
    case 13:
        if (sub == 1) {
            gen = psStartGeneratorJObj(0, p[2], p[3], (HSD_JObj *) (modelGetMappedPart(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[0])));
        } else {
            gen = psStartGenerator(0, p[2], p[3]);
            *(f32 *)(gen + 0x24) = *(f32 *)(mtx + 0xC);
            *(f32 *)(gen + 0x28) = *(f32 *)(mtx + 0x1C);
            *(f32 *)(gen + 0x2C) = *(f32 *)(mtx + 0x2C);
        }
        if (sub == 3) {
            *(f32 *)(gen + 0x28) = *(f32 *)(obj + 0x154);
        }
        if (p[4] != 0) {
            *(u16 *)(gen + 0x14) = p[4];
        }
        if (0.0f != *(f32 *)&p[5]) {
            *(f32 *)(gen + 8) = *(f32 *)&p[5];
        }
        if (0.0f != *(f32 *)&p[6]) {
            *(f32 *)(gen + 0x44) = *(f32 *)&p[6];
        }
        if (type % 3 == 1) {
            f32 dir[3];
            u8 *m = (u8 *)modelGetMappedJointMtx(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[7]);
            vecFromPolarX(dir, -((s32)p[8] * 16 - 0x8000), (s32)p[9] * 16 + 0x4000);
            PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) dir, (Vec *) (gen + 0x30));
        }
        if (type >= 9) {
            if (type < 12) {
                u8 *cmd;
                switch (type) {
                case 9:
                    n = 7;
                    break;
                case 10:
                    n = 10;
                    break;
                case 11:
                    n = 7;
                    break;
                }
                cmd = *(u8 **)(gen + 0x20);
                cmd[0] = 0xE1;
                cmd[1] = p[n];
            } else {
                switch (type) {
                case 12:
                    n = 7;
                    break;
                case 13:
                    n = 10;
                    break;
                case 14:
                    n = 7;
                    break;
                }
                psSetUserFunc(gen, (s32) parUserFuncs[p[n]]);
            }
        }
        n = 0;
        switch (type) {
        case 0:
        case 1:
        case 9:
        case 10:
        case 12:
        case 13:
            if (sub == 2) {
                sysWork.msgPtrs[1] = gen;
                sysWork.msgArgs[0] = p[0];
                sysWork.msgArgs[1] = sub;
                taskSendList(0x10, 0x800, 1);
            }
            break;
        case 6:
        case 7:
            n = 4;
        case 3:
        case 4:
            event = n;
            event += sub;
            *(u16 *)(gen + 0x14) = 0;
            sysWork.msgPtrs[1] = gen;
            sysWork.msgArgs[0] = p[0];
            sysWork.msgArgs[1] = event + 4;
            sysWork.msgArgs[2] = p[4];
            taskSendList(0x10, 0x800, 1);
            break;
        }
        break;
    case 2:
    case 5:
    case 8:
    case 11:
    case 14:
        appGen = psStartGenerator(0, p[2], p[3]);
        switch (sub) {
        case 0:
            srt = (u8 *) psAddGeneratorAppSRT_begin(appGen, 1);
            break;
        case 1:
            srt = (u8 *) psAddGeneratorAppSRT_begin(appGen, 0);
            break;
        case 2:
            srt = (u8 *) psAddGeneratorAppSRT_begin(appGen, 0);
            break;
        case 3:
            srt = (u8 *) psAddGeneratorAppSRT_begin(appGen, 1);
            break;
        }
        *(f32 *)(srt + 8) = *(f32 *)(mtx + 0xC);
        *(f32 *)(srt + 0xC) = *(f32 *)(mtx + 0x1C);
        *(f32 *)(srt + 0x10) = *(f32 *)(mtx + 0x2C);
        if (sub == 3) {
            *(f32 *)(srt + 0xC) = *(f32 *)(obj + 0x154);
        }
        if (p[4] != 0) {
            *(u16 *)(appGen + 0x14) = p[4];
        }
        if (0.0f != *(f32 *)&p[5]) {
            *(f32 *)(appGen + 8) = *(f32 *)&p[5];
        }
        if (0.0f != *(f32 *)&p[6]) {
            f32 scale = *(f32 *)&p[6];
            *(f32 *)(srt + 0x24) *= scale;
            *(f32 *)(srt + 0x28) *= scale;
            *(f32 *)(srt + 0x2C) *= scale;
        }
        n = 0;
        switch (type) {
        case 2:
        case 11:
        case 14:
            if (sub == 1 || sub == 2) {
                sysWork.msgPtrs[1] = appGen;
                sysWork.msgPtrs[2] = srt;
                sysWork.msgPtrs[3] = mtx;
                sysWork.msgArgs[0] = p[0];
                sysWork.msgArgs[1] = sub;
                taskSendList(0x10, 0x800, 1);
            }
            break;
        case 8:
            n = 4;
        case 5:
            event = n;
            event += sub;
            *(u16 *)(appGen + 0x14) = 0;
            sysWork.msgPtrs[1] = appGen;
            sysWork.msgPtrs[2] = srt;
            sysWork.msgPtrs[3] = mtx;
            sysWork.msgArgs[0] = p[0];
            sysWork.msgArgs[1] = event + 4;
            sysWork.msgArgs[2] = p[4];
            taskSendList(0x10, 0x800, 1);
            break;
        }
        break;
    }
    SKIP_GENERATOR_ARGS(p, type);
    return p;
}

s32 *fxSendJointDir(s32 a, u8 *arg1, s32 *arg2) {
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    vecFromPolarX(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR((f32 (*)[4]) r31, (Vec *) sp, (Vec *) &sysWork.workVec[0]);
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgFloats[0] = *(f32 *)&arg2[4];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fxSendJointFour(s32 a, u8 *arg1, s32 *arg2) {
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[1];
    sysWork.msgArgs[2] = arg2[2];
    sysWork.msgArgs[3] = arg2[3];
    sysWork.msgArgs[4] = arg2[4];
    sysWork.msgFloats[1] = *(f32 *)&arg2[1];
    sysWork.msgFloats[2] = *(f32 *)&arg2[2];
    sysWork.msgFloats[3] = *(f32 *)&arg2[3];
    sysWork.msgFloats[4] = *(f32 *)&arg2[4];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 5;
}

void *fxStartTrailParticle(void *unused, Chr *arg0, s32 *arg1) {
    s32 kind = arg1[0];
    s32 *p = arg1 + 1;
    FxTrailParticle *r;

    if ((*(u32 *)((u8 *)dbgOptions + 4) & 0x18) != 0x18) {
        switch (kind) {
        case 0: p = (s32 *)((u8 *)p + 0x20); break;
        case 1: p = (s32 *)((u8 *)p + 0x2C); break;
        }
        return p;
    }
    r = fxTrailParticleCreate(arg0, 0, p[2], p[3]);
    if (r != NULL) {
        r->mtx = (MtxPtr)modelGetMappedJointMtx(arg0->motion, arg0->model, p[0]);
        switch (p[1]) {
        case 0: r->flags = 0x10008; break;
        case 1: r->flags = 0x20008; break;
        }
        r->steps = 5;
        r->delay = p[4];
        r->life = p[5];
        r->stopMsg = p[6];
        r->spacing = *(f32 *)&p[7];
        if ((u32)kind == 1) {
            r->pos.x = *(f32 *)&p[8];
            r->pos.y = *(f32 *)&p[9];
            r->pos.z = *(f32 *)&p[10];
        }
    }
    switch (kind) {
    case 0: p = (s32 *)((u8 *)p + 0x20); break;
    case 1: p = (s32 *)((u8 *)p + 0x2C); break;
    }
    return p;
}

s32 *fxSendJointThreeVec(s32 a, u8 *arg1, s32 *arg2) {
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[1];
    sysWork.msgArgs[2] = arg2[2];
    sysWork.msgArgs[3] = arg2[3];
    sysWork.msgFloats[1] = *(f32 *)&arg2[1];
    sysWork.msgFloats[2] = *(f32 *)&arg2[2];
    sysWork.msgFloats[3] = *(f32 *)&arg2[3];
    sysWork.workVec[0].x = *(f32 *)&arg2[4];
    sysWork.workVec[0].y = *(f32 *)&arg2[5];
    sysWork.workVec[0].z = *(f32 *)&arg2[6];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 7;
}

s32 *fxSendJointDirThree(s32 a, u8 *arg1, s32 *arg2) {
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    vecFromPolarX(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR((f32 (*)[4]) r31, (Vec *) sp, (Vec *) &sysWork.workVec[0]);
    sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    sysWork.msgArgs[0] = arg2[0];
    sysWork.msgArgs[1] = arg2[4];
    sysWork.msgArgs[2] = arg2[5];
    sysWork.msgArgs[3] = arg2[6];
    sysWork.msgFloats[1] = *(f32 *)&arg2[4];
    sysWork.msgFloats[2] = *(f32 *)&arg2[5];
    sysWork.msgFloats[3] = *(f32 *)&arg2[6];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 7;
}

s32 *fxSendChildJoint(s32 a, s32 b, s32 *args) {
    SysWork *params = &sysWork;
    f32 *arg = (f32 *)&args[1];
    Model *src = params->msgPtrs[4];
    s32 *node = params->msgPtrs[2];
    void *obj = params->msgPtrs[3];
    f32 *mtx = getJointMtx(src, args[0]);

    params->msgPtrs[1] = mtx;
    params->msgArgs[0] = args[0];
    params->msgArgs[1] = args[1];
    params->msgArgs[2] = args[2];
    params->msgFloats[1] = *arg;
    params->msgFloats[2] = *++arg;
    setVector(&params->workVec[0].x, &mtx[3], &mtx[7], &mtx[11]);
    if (node == NULL) {
        params->msgTarget = 0;
    } else {
        params->msgTarget = node[5] + 1;
    }
    startEffect(args, obj);
    return args + 3;
}

char *fxSendChildValues(s32 a0, s32 a1, char *arg2) {
    SysWork *p;
    char *r30;
    char *r29;
    s32 r28;
    char *t;
    p = &sysWork;
    r29 = p->msgPtrs[3];
    r28 = (s32) p->msgPtrs[4];
    r30 = p->msgPtrs[2];
    t = (char *) (modelGetMappedJointMtx(*(void **)(r29 + 0x10C), *(void **)(r29 + 0x108), r28));
    p->msgPtrs[1] = t;
    p->msgArgs[0] = r28;
    p->msgArgs[1] = *(s32 *)(arg2 + 0);
    p->msgArgs[2] = *(s32 *)(arg2 + 4);
    p->msgArgs[3] = *(s32 *)(arg2 + 8);
    p->msgFloats[1] = *(f32 *)(arg2 + 0);
    p->msgFloats[2] = *(f32 *)(arg2 + 4);
    p->msgFloats[3] = *(f32 *)(arg2 + 8);
    p->workVec[0].x = *(f32 *)(t + 0xC);
    p->workVec[0].y = *(f32 *)(t + 0x1C);
    p->workVec[0].z = *(f32 *)(t + 0x2C);
    if (r30 == 0) {
        p->msgTarget = 0;
    } else {
        p->msgTarget = *(s32 *)(r30 + 0x14) + 1;
    }
    sysWork.msg = *(u32 *)(arg2 - 4) >> 16;
    sysWork.msgPtrs[0] = r29;
    taskSendList(0x10, 0x800, 1);
    return arg2 + 0xC;
}
