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
#include "auto/text_80013F24.h"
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

u32 *fxStart(Script *script, s32 msg, s32 index, Chr *target, Chr *chr, u32 *args) {
    if (target == NULL) {
        sysWork.msgTarget = 0;
    } else {
        sysWork.msgTarget = target->playerId + 1;
    }
    sysWork.msg = msg;
    sysWork.msgPtrs[0] = chr;
    return fxStartFuncs[index](script, chr, args);
}

s32 fxSendNone(s32 a, s32 b, s32 arg2) {
    taskSendList(0x10, 0x800, 1);
    return arg2;
}

s32 *fxSendJoint(s32 a, Chr *chr, s32 *args) {
    MtxPtr mtx;
    sysWork.msgArgs[0] = *args;
    mtx = modelGetMappedJointMtx(chr->motion, chr->model, *args);
    sysWork.msgPtrs[1] = mtx;
    if (mtx != NULL) {
        taskSendList(0x10, 0x800, 1);
    }
    return args + 1;
}

s32 *fxSendJointValue(s32 a, Chr *chr, s32 *args) {
    MtxPtr mtx = modelGetMappedJointMtx(chr->motion, chr->model, *args);
    sysWork.msgPtrs[1] = mtx;
    if (mtx != NULL) {
        sysWork.msgArgs[0] = args[1];
        sysWork.msgFloats[0] = *(f32 *)&args[1];
        sysWork.msgArgs[1] = args[0];
        taskSendList(0x10, 0x800, 1);
    }
    return args + 2;
}

s32 *fxSendTwoJoints(s32 a, Chr *chr, s32 *args) {
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgPtrs[2] = modelGetMappedJointMtx(chr->motion, chr->model, args[1]);
    if (sysWork.msgPtrs[1] != NULL && sysWork.msgPtrs[2] != NULL) {
        taskSendList(0x10, 0x800, 1);
    }
    return args + 2;
}

/* effect parameters at sysWork, read by taskSendList's generators */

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

s32 *fxSendPosDir(s32 unused, Chr *chr, s32 *args) {
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *dirY;
    f32 *dirZ;
    f32 *pos;
    f32 *t;
    HSD_Generator *o;
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        return args + 3;
    }
    t = (f32 *)modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.workVec[0].x = t[3];
    pos = &sysWork.workVec[0].x;
    *(y = &pos[1]) = t[7];
    *(z = &pos[2]) = t[11];
    dir = &sysWork.workVec[1].x;
    vecFromPolar((Vec *) dir, -(chr->attackAngle + 0x8000),
                -((((chr->modelAngle + chr->angleDiff + chr->attackDir) << 16) >> 16) - 0x4000));
    sysWork.msgArgs[0] = args[1];
    sysWork.msgArgs[1] = args[2];
    sysWork.msgFloats[0] = -(1.5f * (f32)(u32)args[1] + 10.0f);
    taskSendList(0x10, 0x800, 1);
    if (dbgOptions.flags & DBG_MOJI) {
        s32 st;
        if (optionData.blood != 0 && ((st = chr->trailKind) == 0xC || st == 2)) {
            o = psStartGenerator(0, 0, 2);
            dirY = &dir[1];
            dirZ = &dir[2];
            o->random = sysWork.msgFloats[0] / 2.0f;
            o->random *= 1.8f;
            setVector(&o->pos.x, pos, y, z);
            setVector(&o->vel.x, dir, dirY, dirZ);
            o = psStartGenerator(0, 0, 3);
            o->random = sysWork.msgFloats[0];
            o->random *= 1.2f;
            setVector(&o->pos.x, pos, y, z);
            setVector(&o->vel.x, dir, dirY, dirZ);
        } else {
            o = psStartGenerator(0, 5, 0);
            o->random = sysWork.msgFloats[0];
            setVector(&o->pos.x, pos, y, z);
            setVector(&o->vel.x, dir, &dir[1], &dir[2]);
        }
    }
    return args + 3;
}

s32 *fxSendValues(s32 a, Chr *chr, s32 *args) {
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[1];
    sysWork.msgArgs[2] = args[2];
    sysWork.msgFloats[0] = *(f32 *)&args[0];
    sysWork.msgFloats[1] = *(f32 *)&args[1];
    sysWork.msgFloats[2] = *(f32 *)&args[2];
    taskSendList(0x10, 0x800, 1);
    return args + 3;
}

s32 *fxSendJointValues(s32 a, Chr *chr, s32 *args) {
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[1];
    sysWork.msgArgs[2] = args[2];
    sysWork.msgFloats[0] = *(f32 *)&args[1];
    sysWork.msgFloats[1] = *(f32 *)&args[2];
    taskSendList(0x10, 0x800, 1);
    return args + 3;
}

s32 *fxSendJointVec(s32 a, Chr *chr, s32 *args) {
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[1];
    sysWork.msgFloats[1] = *(f32 *)&args[1];
    sysWork.workVec[0].x = *(f32 *)&args[2];
    sysWork.workVec[0].y = *(f32 *)&args[3];
    sysWork.workVec[0].z = *(f32 *)&args[4];
    taskSendList(0x10, 0x800, 1);
    return args + 5;
}

s32 *fxSendJointNumber(s32 a, Chr *chr, s32 *args) {
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[1];
    sysWork.msgFloats[0] = *(f32 *)&args[2];
    taskSendList(0x10, 0x800, 1);
    return args + 3;
}

s32 *fxSendJointAlpha(s32 unused, Chr *chr, s32 *args) {
    SysWork *g;
    Vec dir;
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    g = &sysWork;
    g->msgArgs[0] = args[1];
    g->msgArgs[1] = args[2];
    g->msgArgs[2] = args[3];
    g->msgArgs[3] = args[4];
    g->msgFloats[0] = (f32)(u8)args[1] / 255.0f;
    g->msgFloats[1] = *(f32 *)&args[5];
    switch (args[2]) {
    case 0:
    case 1:
    case 2:
    case 3:
        args += 6;
        break;
    case 4: {
        MtxPtr mtx = modelGetMappedJointMtx(chr->motion, chr->model, args[6]);
        vecFromPolarX(&dir, -(args[7] * 16 - 0x8000), args[8] * 16 + 0x4000);
        PSMTXMultVecSR(mtx, &dir, (Vec *) &g->workVec[0]);
        args += 9;
        break;
    }
    }
    taskSendList(0x10, 0x800, 1);
    return args;
}

s32 *fxStartSpark(s32 unused, Chr *chr, s32 *args) {
    s32 kind = args[0];
    s32 h;
    s16 *s;
    s32 *p = args;
    FxSpark *r;
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        p++;
        switch (kind) {
        case 0: p += 10; break;
        case 1: p += 10; break;
        case 2: p += 13; break;
        case 3: p += 10; break;
        }
        return p;
    }
    p++;
    h = txgLoad((s32)("chr/cmn/1100"), 0);
    {
        s32 idx = ((FxSparkArgs *)p)->path;
        if (idx >= 100) {
            idx -= 100;
        }
        s = fxSparkPaths[idx];
    }
    for (;;) {
        r = fxSparkCreate(chr, (Txg *) h, *s, ((FxSparkArgs *)p)->itemCount, ((FxSparkArgs *)p)->maxPoints);
        if (r == NULL) {
            break;
        }
        r->path = s;
        if ((u32)((FxSparkArgs *)p)->path >= 100) {
            r->flags |= 0x40000;
        }
        {
            s32 look = ((FxSparkArgs *)p)->look;
            r->image = (s32)boltImages[look];
            r->texStart = boltTexStarts[look];
            r->texSpeed = boltTexSpeeds[look];
        }
        r->owner = chr;
        r->fadeTime = ((FxSparkArgs *)p)->fadeTime;
        r->maxSpeed = ((FxSparkArgs *)p)->maxSpeed;
        r->width = ((FxSparkArgs *)p)->width;
        r->pointDist = ((FxSparkArgs *)p)->pointDist;
        r->jitter = ((FxSparkArgs *)p)->jitter;
        r->alpha = ((FxSparkArgs *)p)->alpha;
        switch (kind) {
        case 0: break;
        case 1: r->flags |= 4; break;
        case 2:
            r->flags |= 0x10000;
            r->interval = ((FxSparkArgs *)p)->interval;
            r->life = ((FxSparkArgs *)p)->life;
            r->stopMsg = ((FxSparkArgs *)p)->stopMsg;
            break;
        case 3: r->flags |= 0x20004; break;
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
    case 0: p += 10; break;
    case 1: p += 10; break;
    case 2: p += 13; break;
    case 3: p += 10; break;
    }
    return p;
}

FxTrailArgs *fxStartTrail(s32 unused, Chr *chr, FxTrailArgs *args) {
    FxTrail *r;
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        return args + 1;
    }
    r = fxTrailCreate(chr, modelGetMappedJointMtx(chr->motion, chr->model, args->joint), args->flags, args->points, args->steps);
    if (r != NULL) {
        u32 v;
        r->pos.x = args->pos.x;
        r->pos.y = args->pos.y;
        r->pos.z = args->pos.z;
        v = args->color;
        r->color.r = v >> 24;
        r->color.g = (v >> 16) & 0xFF;
        r->color.b = (v >> 8) & 0xFF;
        r->color.a = v & 0xFF;
        v = args->edgeColor;
        r->edgeColor.r = v >> 24;
        r->edgeColor.g = (v >> 16) & 0xFF;
        r->edgeColor.b = (v >> 8) & 0xFF;
        r->edgeColor.a = v & 0xFF;
        r->width = args->width;
        r->taper = args->taper;
        r->delay = args->delay;
        r->life = args->life;
        r->fadeTime = args->fadeTime;
    }
    return args + 1;
}

s32 *fxStartFlare(Script *script, s32 unused, s32 *args) {
    /* the name of the texture file, then flags, number of parts and radius, then the parts' values */
    s32 *p = (s32 *)(SCR_MAIN(script)->script.code + args[0]);
    FxFlare *flare;
    s16 *image;
    f32 *dist;
    s32 *color;
    FxFlarePart *part;
    ListNode *n;
    s32 tex;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        return args + 4;
    }
    tex = txgLoad((s32)p, 0);
    while (1) {
        s32 v = *p;
        if (!(v & 0xFF000000) || !(v & 0xFF0000) || !(v & 0xFF00) || !(v & 0xFF)) {
            break;
        }
        p++;
    }
    flare = fxFlareCreate((Txg *)tex, p[1], p[2]);
    if (flare != NULL) {
        image = (s16 *)(p + 4);
        dist = (f32 *)image;
        color = p;
        flare->pos.v.x = ((f32 *)args)[1];
        flare->pos.v.y = ((f32 *)args)[2];
        flare->pos.v.z = ((f32 *)args)[3];
        flare->radius = ((f32 *)p)[3];
        n = flare->list.next;
        while ((part = n->item) != LIST_END) {
            part->image = *image;
            part->size = image[flare->count];
            image++;
            part->dist = dist[flare->count];
            dist++;
            *(s32 *)&part->color = color[flare->count * 2 + 4];
            color++;
            n = n->next;
        }
    }
    return args + 4;
}

/* effect made of several parts (created by fxTrailMultiCreate) and its description in the data */
typedef struct EffPartDef {
    /* 0x00 */ s32 joint;
    /* 0x04 */ f32 pos[3];
    /* 0x10 */ u8 color[4];
} EffPartDef;
typedef struct EffPartsDef {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 center;
    /* 0x0C */ s32 points;
    /* 0x10 */ s32 steps;
    /* 0x14 */ f32 taper;
    /* 0x18 */ s32 delay;
    /* 0x1C */ s32 life;
    /* 0x20 */ s32 fadeTime;
    /* 0x24 */ s32 stopMsg;
    /* 0x28 */ EffPartDef parts[1];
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

    if (!(dbgOptions.flags & DBG_EFFECT)) {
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
                e->mtx = modelGetMappedJointMtx(chr->motion, chr->model, q->parts[i].joint);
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
                e->mtx = modelGetMappedJointMtx(chr->motion, chr->model, q->parts[i].joint);
                initEffPart(e, &s[i]);
            }
        }
        arg2 += 4;
        break;
    }
    return (u8 *)arg2;
}
/* Translation column of a 3x4 matrix. */
static inline void mtxGetPos(f32 *m, Vec4 *out) {
    out->x = m[3];
    out->y = m[7];
    out->z = m[11];
}

/* Sine table index of a 16-bit angle, rounded to the nearest entry. */
static inline s32 angleToIndex(s32 angle) {
    return (angle + 2) >> 2;
}

static inline void vecCopy(Vec4 *in, Vec4 *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

s32 *fxStartBolt(s32 unused, Chr *chr, s32 *args) {
    s32 flags;
    FxBolt *e;
    s32 kind = args[0];
    s32 a;
    MtxPtr b;
    s32 *p = args + 1;
    s32 d;
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        switch (kind) {
        case 0: p = p + 0x11; break;
        case 1: p = p + 0x12; break;
        }
        return p;
    }
    a = txgLoad((s32)("chr/cmn/1100"), 0);
    b = modelGetMappedJointMtx(chr->motion, chr->model, p[0]);
    {
        MtxPtr c = modelGetMappedJointMtx(chr->motion, chr->model, p[1]);
        if (chr->motion->flags & 4) {
            d = p[3] * 16;
            d = d + (0x8000 - d) * 2;
        } else {
            d = p[3] * 16;
        }
        switch (kind) {
        case 0:
        case 1:
            flags = 0x120001;
            break;
        }
        e = fxBoltCreate(flags, chr, (Txg *) a, b, c);
    }
    if (e != NULL) {
        s32 look;
        switch (kind) {
        case 1:
            e->stopMsg = p[0x11];
        case 0:
            vecFromPolarX(&e->dirOffset, -(p[2] * 16 - 0x8000), d + 0x4000);
            e->spreadMin = 182.04445f * *(f32 *)&p[4];
            e->spreadMax = 182.04445f * *(f32 *)&p[5];
            p += 6;
            break;
        }
        look = p[0];
        e->image = boltImages[look];
        e->texStart = boltTexStarts[look];
        e->texSpeed = boltTexSpeeds[look];
        e->shots = p[1];
        e->perShot = p[2];
        e->param.maxPoints = p[3];
        e->param.step = p[4];
        e->interval = p[5];
        e->fadeTime = p[6];
        e->param.width = *(f32 *)&p[7];
        e->param.length = *(f32 *)&p[8];
        e->bendAngle = *(f32 *)&p[9];
        e->param.branchRate = *(f32 *)&p[10];
    }
    switch (kind) {
    case 0: p = p + 11; break;
    case 1: p = p + 12; break;
    }
    return p;
}

s32 *fxStartBolts(s32 unused, Chr *chr, s32 *arg1) {
    FxBolt *e;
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
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        switch (kind) {
        case 0: p += 0x11; break;
        case 1: p += 0x11; break;
        }
        return p;
    }
    a = txgLoad((s32)("chr/cmn/1100"), 0);
    b = (f32 *)modelGetMappedJointMtx(chr->motion, chr->model, p[0]);
    switch (kind) {
    case 0:
    case 1:
        r = 0x480001;
        break;
    }
    n = p[1];
    step = 0x10000 / n;
    for (i = 0; i < n; i++) {
        e = fxBoltCreate(r, chr, (Txg *) a, NULL, NULL);
        if (e == NULL) break;
        q = p;
        switch (kind) {
        case 0:
        case 1: {
            f32 v[3];
            f32 s;
            s32 ang = i * step;
            s32 idx;
            mtxGetPos(b, (Vec4 *)v);
            s = ((f32 *)p)[3] + (((f32 *)p)[4] - ((f32 *)p)[3]) * (f32)(s32)HSD_Rand() / 65536.0f;
            idx = angleToIndex(ang);
            v[0] += s * sinTable[(idx + 0x1000) & 0x3FFF];
            v[1] = chr->groundY;
            v[2] += s * sinTable[idx & 0x3FFF];
            vecCopy((Vec4 *)v, (Vec4 *)&e->pos);
            vecFromPolar(&e->dir, 182.04445f * ((f32 *)q)[2], 0x18000 - ang);
            e->spreadMin = 182.04445f * ((f32 *)p)[5];
            e->spreadMax = 182.04445f * ((f32 *)p)[6];
            q += 7;
            break;
        }
        }
        look = q[0];
        e->image = boltImages[look];
        e->texStart = boltTexStarts[look];
        e->texSpeed = boltTexSpeeds[look];
        e->shots = q[1];
        e->perShot = q[2];
        e->param.maxPoints = q[3];
        e->param.step = q[4];
        e->interval = q[5];
        e->fadeTime = q[6];
        e->param.width = ((f32 *)q)[7];
        e->param.length = ((f32 *)q)[8];
        e->bendAngle = ((f32 *)q)[9];
        e->param.branchRate = ((f32 *)q)[10];
    }
    switch (kind) {
    case 0: p += 0x12; break;
    case 1: p += 0x12; break;
    }
    return p;
}


typedef struct TrailBoltItemDef {
    /* 0x00 */ s32 joint;
    /* 0x04 */ Vec pos;
} TrailBoltItemDef;

typedef struct TrailBoltDef {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 points;
    /* 0x0C */ s32 steps;
    /* 0x10 */ s32 kind; /* index into boltImages, boltTexStarts and boltTexSpeeds */
    /* 0x14 */ s32 delay;
    /* 0x18 */ s32 life;
    /* 0x1C */ s32 fadeTime;
    /* 0x20 */ f32 width;
    /* 0x24 */ f32 segLength;
    /* 0x28 */ f32 jitter;
    /* 0x2C */ TrailBoltItemDef items[1];
} TrailBoltDef;

u8 *fxStartTrailBolt(Script *script, Chr *chr, s32 *arg2) {
    TrailBoltDef *e;
    FxTrailItem *it;
    FxTrailNode *n;
    FxTrailBolt *r;
    s32 i;
    s32 id;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */

    if (!(dbgOptions.flags & DBG_EFFECT)) {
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
            it->mtx = modelGetMappedJointMtx(chr->motion, chr->model, base->items[i].joint);
            it->pos.x = q[i].pos.x;
            it->pos.y = q[i].pos.y;
            it->pos.z = q[i].pos.z;
        }
    }
    return (u8 *)arg2;
}

s32 *fxStartGeneratorAt(s32 unused, s32 unused2, s32 *args) {
    s32 t = args[0];
    Chr *target = sysWork.msgPtrs[2];
    Chr *attacker = sysWork.msgPtrs[3];
    Chr *chr = sysWork.msgPtrs[4];
    s32 *p = args + 1;
    HSD_Generator *o;
    MtxPtr mtx;
    Vec dir;
    Vec pad; /* needs 12 more bytes of frame here; cause unknown */
    if ((dbgOptions.flags & (DBG_EFFECT | DBG_MOJI)) != (DBG_EFFECT | DBG_MOJI)) {
        switch (t) {
        case 0: p++; break;
        case 1: p += 4; break;
        case 2: p += 5; break;
        }
        return p;
    }
    if (optionData.blood == 0) {
        switch (t) {
        case 0: p++; break;
        case 1: p += 4; break;
        case 2: p += 5; break;
        }
        return p;
    }
    switch (t) {
    case 0:
        o = psStartGenerator(0, 0, 2);
        mtx = modelGetMappedJointMtx(target->motion, target->model, p[0]);
        o->pos.x = mtx[0][3];
        o->pos.y = mtx[1][3];
        o->pos.z = mtx[2][3];
        vecFromPolar(&o->vel, -(attacker->attackAngle + 0x8000), -((((attacker->attackDir + (attacker->modelAngle + attacker->angleDiff)) << 16) >> 16) - 0x4000));
        p++;
        o->random = -(1.5f * (f32)attacker->attackPower + 10.0f);
        o->random *= 1.8f;
        break;
    case 1:
        o = psStartGenerator(0, 0, 2);
        mtx = modelGetMappedJointMtx(target->motion, target->model, p[0]);
        o->pos.x = mtx[0][3];
        o->pos.y = mtx[1][3];
        o->pos.z = mtx[2][3];
        mtx = chr->model->joints[0].jobj->mtx;
        vecFromPolarX(&dir, -(p[1] * 16 - 0x8000), p[2] * 16 + 0x4000);
        PSMTXMultVecSR(mtx, &dir, &o->vel);
        o->random = -(f32)(u32)p[3];
        p += 4;
        o->random *= 1.8f;
        break;
    case 2: {
        s16 *tbl;
        s32 idx = p[0];
        s32 v;
        ModelJoint *joint;
        Motion *motion = chr->motion;
        if (motion->flags & 4) {
            tbl = motion->mirrorMap;
        } else {
            tbl = motion->map;
        }
        if (idx < tbl[0]) {
            v = tbl[idx + 1];
        } else {
            v = idx;
        }
        joint = &chr->model->joints[v];
        o = psStartGeneratorJObj(0, 0, 2, joint->jobj);
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        vecFromPolarX(&o->vel, -(p[1] * 16 - 0x8000), p[2] * 16 + 0x4000);
        o->random = -*(f32 *)&p[3];
        o->random *= 1.8f;
        o->genLife = (u16)(u32)p[4];
        p += 5;
        break;
    }
    }
    return p;
}

s32 *fxSendPosDirAt(s32 unused, s32 unused2, s32 *args) {
    f32 sp[4];
    f32 pad[6]; /* needs 24 more bytes of frame here; cause unknown */
    s32 t;
    Chr *target;
    Chr *attacker;
    s32 v;
    s32 flag;
    s32 *p;
    MtxPtr mtx;
    s32 r;
    HSD_Generator *q;
    p = args + 1;
    flag = 0;
    t = args[0];
    target = sysWork.msgPtrs[2];
    attacker = sysWork.msgPtrs[3];
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        switch (t) {
        case 0: p += 3; break;
        case 1:
        case 2: p += 7; break;
        }
        return p;
    }
    mtx = modelGetMappedJointMtx(target->motion, target->model, p[0]);
    ((Vec *) &sysWork.workVec[0])->x = mtx[0][3];
    ((Vec *) &sysWork.workVec[0])->y = mtx[1][3];
    ((Vec *) &sysWork.workVec[0])->z = mtx[2][3];
    if (target->motion->flags & 4) {
        s32 k = p[4] * 16;
        r = k + ((0x8000 - k) * 2);
    } else {
        r = p[4] * 16;
    }
    switch (t) {
    case 0:
        vecFromPolar((Vec *) &sysWork.workVec[1], -(attacker->attackAngle + 0x8000),
                    -((((attacker->modelAngle + attacker->angleDiff) + attacker->attackDir) << 16 >> 16) - 0x4000));
        v = attacker->attackPower;
        if (optionData.blood != 0) {
            s32 w = attacker->trailKind;
            if (w == 0xC || w == 2) flag = 1;
        }
        break;
    case 1: {
        MtxPtr mat = attacker->model->joints[0].jobj->mtx;
        vecFromPolarX((Vec *) sp, -(p[3] * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, (Vec *) sp, (Vec *) &sysWork.workVec[1]);
        v = p[5];
        if (optionData.blood != 0 && (u32)p[6] == 1) flag = 1;
        break;
    }
    case 2: {
        MtxPtr mat = target->model->joints[0].jobj->mtx;
        vecFromPolarX((Vec *) sp, -(p[3] * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, (Vec *) sp, (Vec *) &sysWork.workVec[1]);
        v = p[5];
        if (optionData.blood != 0 && (u32)p[6] == 1) flag = 1;
        break;
    }
    }
    sysWork.msgTarget = 0;
    sysWork.msgPtrs[0] = target;
    sysWork.msgArgs[0] = v;
    if ((u32)p[1] == 0) {
        sysWork.msg = 0;
    } else {
        sysWork.msg = 0xE;
        sysWork.msgArgs[1] = p[2];
    }
    taskSendList(0x10, 0x800, 1);
    if (dbgOptions.flags & DBG_MOJI) {
        if (flag == 0) {
            q = psStartGenerator(0, 5, 0);
            q->random = -(1.5f * (f32)v + 10.0f);
            q->pos.x = ((Vec *) &sysWork.workVec[0])->x;
            q->pos.y = ((Vec *) &sysWork.workVec[0])->y;
            q->pos.z = ((Vec *) &sysWork.workVec[0])->z;
            q->vel.x = ((Vec *) &sysWork.workVec[1])->x;
            q->vel.y = ((Vec *) &sysWork.workVec[1])->y;
            q->vel.z = ((Vec *) &sysWork.workVec[1])->z;
        } else {
            q = psStartGenerator(0, 0, 2);
            q->random = -(8.0f + (f32)v);
            q->random *= 1.8f;
            q->pos.x = ((Vec *) &sysWork.workVec[0])->x;
            q->pos.y = ((Vec *) &sysWork.workVec[0])->y;
            q->pos.z = ((Vec *) &sysWork.workVec[0])->z;
            q->vel.x = ((Vec *) &sysWork.workVec[1])->x;
            q->vel.y = ((Vec *) &sysWork.workVec[1])->y;
            q->vel.z = ((Vec *) &sysWork.workVec[1])->z;
            q = psStartGenerator(0, 0, 3);
            q->random = -(1.5f * (f32)v + 10.0f);
            q->random *= 1.2f;
            q->pos.x = ((Vec *) &sysWork.workVec[0])->x;
            q->pos.y = ((Vec *) &sysWork.workVec[0])->y;
            q->pos.z = ((Vec *) &sysWork.workVec[0])->z;
            q->vel.x = ((Vec *) &sysWork.workVec[1])->x;
            q->vel.y = ((Vec *) &sysWork.workVec[1])->y;
            q->vel.z = ((Vec *) &sysWork.workVec[1])->z;
        }
    }
    switch (t) {
    case 0: p += 3; break;
    case 1:
    case 2: p += 7; break;
    }
    return p;
}

FxTrailArgs *fxStartTrailPart(s32 unused, s32 unused2, FxTrailArgs *args) {
    FxTrail *r;
    u32 v;
    u32 w;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    Model *base = sysWork.msgPtrs[2];
    if (!(dbgOptions.flags & DBG_EFFECT)) {
        return args + 1;
    }
    r = fxTrailCreate(NULL, base->joints[args->joint].jobj->mtx, args->flags, args->points, args->steps);
    if (r != NULL) {
        r->pos.x = args->pos.x;
        r->pos.y = args->pos.y;
        r->pos.z = args->pos.z;
        v = args->color;
        r->color.r = v >> 24;
        r->color.g = (v >> 16) & 0xFF;
        r->color.b = (v >> 8) & 0xFF;
        r->color.a = v & 0xFF;
        w = args->edgeColor;
        r->edgeColor.r = w >> 24;
        r->edgeColor.g = (w >> 16) & 0xFF;
        r->edgeColor.b = (w >> 8) & 0xFF;
        r->edgeColor.a = w & 0xFF;
        r->width = args->width;
        r->taper = args->taper;
        r->delay = args->delay;
        r->life = args->life;
        r->fadeTime = args->fadeTime;
    }
    return args + 1;
}

s32 *fxSendEnemyJoint(s32 a, Chr *chr, s32 *args) {
    Chr *enemy = chr->enemy;
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgPtrs[2] = modelGetMappedJointMtx(enemy->motion, enemy->model, args[1]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[1];
    taskSendList(0x10, 0x800, 1);
    return args + 2;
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

u32 *fxStartGenerator(int unused, Chr *chr, u32 *args) {
    MtxPtr mtx;
    s32 n;
    HSD_Generator *appGen;
    s32 type = args[0];
    s32 sub = args[2];
    HSD_Generator *gen;
    HSD_psAppSRT *srt;
    u32 *p = args + 1;
    s32 event;
    if ((dbgOptions.flags & (DBG_EFFECT | DBG_MOJI)) != (DBG_EFFECT | DBG_MOJI)) {
        SKIP_GENERATOR_ARGS(p, type);
        return p;
    }
    mtx = modelGetMappedJointMtx(chr->motion, chr->model, p[0]);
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
            gen = psStartGeneratorJObj(0, p[2], p[3], modelGetMappedPart(chr->motion, chr->model, p[0]));
        } else {
            gen = psStartGenerator(0, p[2], p[3]);
            gen->pos.x = mtx[0][3];
            gen->pos.y = mtx[1][3];
            gen->pos.z = mtx[2][3];
        }
        if (sub == 3) {
            gen->pos.y = chr->groundY;
        }
        if (p[4] != 0) {
            gen->genLife = p[4];
        }
        if (0.0f != *(f32 *)&p[5]) {
            gen->random = *(f32 *)&p[5];
        }
        if (0.0f != *(f32 *)&p[6]) {
            gen->size = *(f32 *)&p[6];
        }
        if (type % 3 == 1) {
            Vec dir;
            MtxPtr m = modelGetMappedJointMtx(chr->motion, chr->model, p[7]);
            vecFromPolarX(&dir, -((s32)p[8] * 16 - 0x8000), (s32)p[9] * 16 + 0x4000);
            PSMTXMultVecSR(m, &dir, &gen->vel);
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
                cmd = gen->cmdList;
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
                psSetUserFunc(gen, parUserFuncs[p[n]]);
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
            gen->genLife = 0;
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
            srt = psAddGeneratorAppSRT_begin(appGen, 1);
            break;
        case 1:
            srt = psAddGeneratorAppSRT_begin(appGen, 0);
            break;
        case 2:
            srt = psAddGeneratorAppSRT_begin(appGen, 0);
            break;
        case 3:
            srt = psAddGeneratorAppSRT_begin(appGen, 1);
            break;
        }
        srt->translate.x = mtx[0][3];
        srt->translate.y = mtx[1][3];
        srt->translate.z = mtx[2][3];
        if (sub == 3) {
            srt->translate.y = chr->groundY;
        }
        if (p[4] != 0) {
            appGen->genLife = p[4];
        }
        if (0.0f != *(f32 *)&p[5]) {
            appGen->random = *(f32 *)&p[5];
        }
        if (0.0f != *(f32 *)&p[6]) {
            f32 scale = *(f32 *)&p[6];
            srt->scale.x *= scale;
            srt->scale.y *= scale;
            srt->scale.z *= scale;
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
            appGen->genLife = 0;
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

s32 *fxSendJointDir(s32 a, Chr *chr, s32 *args) {
    s32 y;
    MtxPtr mtx;
    Vec dir;
    mtx = modelGetMappedJointMtx(chr->motion, chr->model, args[1]);
    if (chr->motion->flags & 4) {
        s32 t = args[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = args[3] * 16;
    }
    vecFromPolarX(&dir, -(args[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR(mtx, &dir, (Vec *) &sysWork.workVec[0]);
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgFloats[0] = *(f32 *)&args[4];
    taskSendList(0x10, 0x800, 1);
    return args + 5;
}

s32 *fxSendJointFour(s32 a, Chr *chr, s32 *args) {
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[1];
    sysWork.msgArgs[2] = args[2];
    sysWork.msgArgs[3] = args[3];
    sysWork.msgArgs[4] = args[4];
    sysWork.msgFloats[1] = *(f32 *)&args[1];
    sysWork.msgFloats[2] = *(f32 *)&args[2];
    sysWork.msgFloats[3] = *(f32 *)&args[3];
    sysWork.msgFloats[4] = *(f32 *)&args[4];
    taskSendList(0x10, 0x800, 1);
    return args + 5;
}

s32 *fxStartTrailParticle(s32 unused, Chr *chr, s32 *args) {
    s32 kind = args[0];
    s32 *p = args + 1;
    FxTrailParticle *r;

    if ((dbgOptions.flags & (DBG_EFFECT | DBG_MOJI)) != (DBG_EFFECT | DBG_MOJI)) {
        switch (kind) {
        case 0: p = p + 8; break;
        case 1: p = p + 11; break;
        }
        return p;
    }
    r = fxTrailParticleCreate(chr, 0, p[2], p[3]);
    if (r != NULL) {
        r->mtx = modelGetMappedJointMtx(chr->motion, chr->model, p[0]);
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
    case 0: p = p + 8; break;
    case 1: p = p + 11; break;
    }
    return p;
}

s32 *fxSendJointThreeVec(s32 a, Chr *chr, s32 *args) {
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[1];
    sysWork.msgArgs[2] = args[2];
    sysWork.msgArgs[3] = args[3];
    sysWork.msgFloats[1] = *(f32 *)&args[1];
    sysWork.msgFloats[2] = *(f32 *)&args[2];
    sysWork.msgFloats[3] = *(f32 *)&args[3];
    sysWork.workVec[0].x = *(f32 *)&args[4];
    sysWork.workVec[0].y = *(f32 *)&args[5];
    sysWork.workVec[0].z = *(f32 *)&args[6];
    taskSendList(0x10, 0x800, 1);
    return args + 7;
}

s32 *fxSendJointDirThree(s32 a, Chr *chr, s32 *args) {
    s32 y;
    MtxPtr mtx;
    Vec dir;
    mtx = modelGetMappedJointMtx(chr->motion, chr->model, args[1]);
    if (chr->motion->flags & 4) {
        s32 t = args[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = args[3] * 16;
    }
    vecFromPolarX(&dir, -(args[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR(mtx, &dir, (Vec *) &sysWork.workVec[0]);
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, args[0]);
    sysWork.msgArgs[0] = args[0];
    sysWork.msgArgs[1] = args[4];
    sysWork.msgArgs[2] = args[5];
    sysWork.msgArgs[3] = args[6];
    sysWork.msgFloats[1] = *(f32 *)&args[4];
    sysWork.msgFloats[2] = *(f32 *)&args[5];
    sysWork.msgFloats[3] = *(f32 *)&args[6];
    taskSendList(0x10, 0x800, 1);
    return args + 7;
}

s32 *fxSendChildJoint(s32 a, s32 b, s32 *args) {
    SysWork *params = &sysWork;
    f32 *arg = (f32 *)&args[1];
    Model *src = params->msgPtrs[4];
    Chr *target = params->msgPtrs[2];
    void *obj = params->msgPtrs[3];
    f32 *mtx = getJointMtx(src, args[0]);

    params->msgPtrs[1] = mtx;
    params->msgArgs[0] = args[0];
    params->msgArgs[1] = args[1];
    params->msgArgs[2] = args[2];
    params->msgFloats[1] = *arg;
    params->msgFloats[2] = *++arg;
    setVector(&params->workVec[0].x, &mtx[3], &mtx[7], &mtx[11]);
    if (target == NULL) {
        params->msgTarget = 0;
    } else {
        params->msgTarget = target->playerId + 1;
    }
    startEffect(args, obj);
    return args + 3;
}

s32 *fxSendChildValues(s32 unused, s32 unused2, s32 *args) {
    SysWork *p;
    Chr *target;
    Chr *chr;
    s32 joint;
    MtxPtr mtx;
    p = &sysWork;
    chr = p->msgPtrs[3];
    joint = (s32) p->msgPtrs[4];
    target = p->msgPtrs[2];
    mtx = modelGetMappedJointMtx(chr->motion, chr->model, joint);
    p->msgPtrs[1] = mtx;
    p->msgArgs[0] = joint;
    p->msgArgs[1] = args[0];
    p->msgArgs[2] = args[1];
    p->msgArgs[3] = args[2];
    p->msgFloats[1] = *(f32 *)&args[0];
    p->msgFloats[2] = *(f32 *)&args[1];
    p->msgFloats[3] = *(f32 *)&args[2];
    p->workVec[0].x = mtx[0][3];
    p->workVec[0].y = mtx[1][3];
    p->workVec[0].z = mtx[2][3];
    if (target == NULL) {
        p->msgTarget = 0;
    } else {
        p->msgTarget = target->playerId + 1;
    }
    sysWork.msg = (u32)args[-1] >> 16;
    sysWork.msgPtrs[0] = chr;
    taskSendList(0x10, 0x800, 1);
    return args + 3;
}
