/* 0x80046AE8-0x80048C78. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_80046AE8.h"
#include "auto/text_80048C78.h"
#include "auto/text_8008DFB4.h"
#include "game/gl_shad.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "dolphin/mtx.h"
#include "math.h"

/* debug report, compiled out: the arguments are still evaluated */
#define STAGE_REPORT (void)
static s32 stageCamAngle;
static HSD_CObj *stageCamCObj;
static f32 stageFighterDepth;

static inline s32 eobj_check2(HSD_JObj *o) {
    s32 r;
    if (o == NULL) {
        __assert("jobj.h", 0x232, "jobj");
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

static inline void eobj_setup_matrix(HSD_JObj *o) {
    if (o != NULL && eobj_check2(o)) {
        HSD_JObjSetupMatrixSub(o);
    }
}

static inline MtxPtr stageCenter(Stage **stage) {
    Stage *p = *stage;
    if (p == NULL) {
        return sysWork.identityMtx;
    }
    return p->centerMtx;
}

void stageInit(Stage *stage, s32 unused1) {
    s32 pad[4];
    stage->flags = 0;
    stage->unk4 = 0;
    stage->unk8 = 0;
    stage->models[0] = 0;
    stage->models[1] = 0;
    stage->models[2] = 0;
    stage->models[3] = 0;
    stage->models[4] = 0;
    stage->models[5] = 0;
    stage->wallCount = 0;
    stage->walls = 0;
    stage->chunkCount = 0;
    stage->chunks = 0;
    stage->sets[0] = 0;
    stage->sets[1] = 0;
    stage->sets[2] = 0;
    stage->shakeDelay = 2;
    stage->shakeTimer = 0;
    stage->breakCount = 0;
    stage->shardCount = 0;
    stage->unk64 = 0;
    stage->groundY = 0.0f;
    stage->unk6C = 0;
    stage->unk70[0] = -1;
    stage->unk70[1] = -1;
    stage->unk70[2] = -1;
    PSMTXIdentity(stage->centerMtx);
    stage->shardModels[0] = 0;
    stage->shardModels[1] = 0;
    stage->shardModels[2] = 0;
    stage->shardModels[3] = 0;
}

void stageFree(Stage *stage) {
    int i;
    if (stage->models[0] != 0) { modelFreeTree(stage->models[0]); }
    stage->models[0] = 0;
    if (stage->models[1] != 0) { modelFreeTree(stage->models[1]); }
    stage->models[1] = 0;
    if (stage->models[2] != 0) { modelFreeTree(stage->models[2]); }
    stage->models[2] = 0;
    if (stage->models[3] != 0) { modelFreeTree(stage->models[3]); }
    stage->models[3] = 0;
    if (stage->models[4] != 0) { modelFreeTree(stage->models[4]); }
    stage->models[4] = 0;
    if (stage->models[5] != 0) { modelFreeTree(stage->models[5]); }
    stage->models[5] = 0;
    for (i = 0; i < 4; i++) {
        modelFreeTree(stage->shardModels[i]);
        stage->shardModels[i] = 0;
    }
    if (stage->sets[0] != 0) { colSetFree(stage->sets[0], &btlHitWork[1]); }
    stage->sets[0] = 0;
    if (stage->sets[1] != 0) { colSetFree(stage->sets[1], &btlHitWork[1]); }
    stage->sets[1] = 0;
    if (stage->sets[2] != 0) { colSetFree(stage->sets[2], &btlHitWork[1]); }
    stage->sets[2] = 0;
}

static inline f32 fabsf80047BEC(f32 x) {
    return __fabsf(x);
}

static inline void set80046D0C(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void release80046D0C(Model *p, StageChunk *e) {
    if (e->flags & 0x20) {
        if (e->jointWhole >= 0) modelEnableJointShadow(p, e->jointWhole);
        if (e->jointCracked >= 0) modelEnableJointShadow(p, e->jointCracked);
        if (e->jointBroken >= 0) modelEnableJointShadow(p, e->jointBroken);
    }
}

void stageSetWalls(Stage *stage, s32 mode) {
    s32 i;
    if (stage->chunks != 0) {
        f32 v[3];
        set80046D0C(v, stage->centerMtx[0][3], 1000.0f, stage->centerMtx[2][3]);
        stageFindGround(v, &stage->groundY, 0);
        stage->flags &= ~3;
        if (gameWork.cheatsOn != 0 && (optionData.cheats & 8)) {
            mode = 3;
        }
        if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x10)) {
            mode = 0;
        }
        if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x20)) {
            mode = 2;
        }
        switch (mode) {
        case 0:
            stage->flags |= 3;
            break;
        case 4:
            stage->flags |= 0x43;
            break;
        case 5:
            stage->flags |= 0x83;
            break;
        case 6:
            colSetEnable(stage->sets[0], 0);
            for (i = 0; i < stage->sets[0]->count; i++) {
                stage->sets[0]->shapes[i].flags |= 3;
            }
            break;
        case 7:
            stage->flags |= 0x1000;
            break;
        }
        if (gameWork.mode == 4) {
            stage->flags = 0x1000;
            mode = 1;
        }
        if (gameWork.mode == 1) {
            stage->flags = 0x1000;
            mode = 1;
        }
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            if (gameWork.fight->flags & 0x100000) {
                stage->flags = 3;
            } else {
                stage->flags = 0x2000;
            }
            mode = 1;
        }
        for (i = 0; i < stage->chunkCount; i++) {
            StageChunk *e = &stage->chunks[i];
            switch (mode) {
            case 0:
            case 4:
            case 5:
                e->damage = 0;
                break;
            case 1:
                e->damage = 0;
                break;
            case 2:
                if (!(e->flags & 8)) {
                    e->damage = e->maxDamage - 1;
                }
                break;
            case 3:
                if (!(e->flags & 8)) {
                    e->damage = -1;
                    e->breakTime = 0;
                }
                break;
            case 6:
                if (!(e->flags & 8)) {
                    e->damage = -1;
                }
                break;
            case 7:
                e->damage = 0;
                break;
            }
            if (!(e->flags & 0x10)) {
                release80046D0C(stage->models[2], e);
            }
            if (e->flags & 0x10) {
                release80046D0C(stage->models[4], e);
            }
        }
    }
}

void stageShake(s32 arg0) {
    sysWork.msgArgs[0] = 7;
    sysWork.msgArgs[1] = arg0;
    taskSendAll(0x200);
}

void fn_800470B0(s32 arg0, s32 unused1) {
    sysWork.msgArgs[0] = 6;
    sysWork.msgArgs[1] = arg0;
    taskSendAll(0x200);
}

s32 stageCheckWall(Model *arg0, s32 arg1, s32 arg2, s32 arg3);

static inline void *getEntMtx(HSD_JObj *obj) {
    return obj->mtx;
}

void stageShowWall(Stage *stage, StageChunk *in, ColShape *shape, s32 unused_arg) {
    Model *m;
    s32 st = 0;
    s32 idx = in->jointWhole;
    HSD_JObj *obj;
    u32 t = in->flags & 0x10;
    if (t == 0) {
        m = stage->models[2];
    }
    if (t != 0) {
        m = stage->models[4];
    }
    if (in->damage < 0) {
        idx = in->jointBroken;
        st = 2;
    } else if (in->damage > in->maxDamage / 2) {
        st = 1;
        idx = in->jointCracked;
    }
    if (in->jointWhole >= 0) {
        set80046D0C(&m->joints[in->jointWhole].translate.x, 0.0f, 0.0f, 0.0f);
        m->joints[in->jointWhole].flags |= 0x40;
        m->joints[in->jointWhole].flags &= ~6;
        obj = m->joints[in->jointWhole].jobj;
        m->joints[in->jointWhole].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
        if (idx != in->jointWhole) {
            shape->mtx = getEntMtx(m->joints[in->jointWhole].jobj);
        }
    }
    if (in->jointCracked >= 0) {
        set80046D0C(&m->joints[in->jointCracked].translate.x, 0.0f, 0.0f, 0.0f);
        m->joints[in->jointCracked].flags |= 0x40;
        m->joints[in->jointCracked].flags &= ~6;
        obj = m->joints[in->jointCracked].jobj;
        m->joints[in->jointCracked].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
        if (idx != in->jointCracked) {
            shape->mtx = getEntMtx(m->joints[in->jointCracked].jobj);
        }
    }
    if (in->jointBroken >= 0) {
        obj = m->joints[in->jointBroken].jobj;
        m->joints[in->jointBroken].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
    }
    if (in->jointIntact >= 0) {
        obj = m->joints[in->jointIntact].jobj;
        HSD_JObjClearFlagsAll(obj, 0x10);
        if (((stage->flags & 0x10) && !(in->flags & 0x10)) || st == 2) {
            HSD_JObjSetFlagsAll(obj, 0x10);
        }
    }
    if (in->jointRubble >= 0) {
        obj = m->joints[in->jointRubble].jobj;
        HSD_JObjClearFlagsAll(obj, 0x10);
        if (st < 2) {
            HSD_JObjSetFlagsAll(obj, 0x10);
        }
    }
    if (idx >= 0) {
        obj = m->joints[idx].jobj;
        m->joints[idx].flags &= ~0x30000;
        HSD_JObjClearFlagsAll(obj, 0x10);
        set80046D0C(&m->joints[idx].translate.x, 0.0f, 0.0f, 0.0f);
        if (st != 2) {
            if (in->shakeZ < 0.0f) {
                m->joints[idx].translate.z = 1.5 * in->shakeZ;
            }
        }
        m->joints[idx].flags |= 0x40;
        m->joints[idx].flags &= ~6;
        if (!(in->flags & 0x100)) {
            if (!(stage->flags & 0x80)) {
                s32 r = 0;
                if (stage->flags & 0x40) {
                    r |= 1;
                }
                if (in->flags & 0x80) {
                    r |= 0x10;
                }
                stageCheckWall(m, idx, 0x38E3, r);
            }
        }
    }
}

f32 stageGetGroundY(s32 unused) {
    Stage *stage = gameWork.fight->stage;
    if (stage == NULL) {
        return 0.0f;
    }
    return stage->groundY;
}

f32 *stageGetCenterMtx(s32 unused0) {
    Stage *stage = gameWork.fight->stage;
    if (stage == NULL) {
        return sysWork.identityMtx[0];
    }
    return stage->centerMtx[0];
}

typedef struct Vec474AC { f32 x, y, z; } Vec474AC;

static inline void copyVec800474AC(Vec474AC *dst, Vec474AC *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

s32 stageFindGround(f32 *arg0, f32 *arg1, s32 arg2) {
    ColShape hit;
    ColShape *p;
    s32 r = 0;
    if (gameWork.fight->stage == 0) {
        return 0;
    }
    p = &hit;
    p->flags = 8;
    p->mtx = sysWork.identityMtx;
    p->mtx2 = sysWork.identityMtx;
    copyVec800474AC((Vec474AC *)hit.start, (Vec474AC *)arg0);
    copyVec800474AC((Vec474AC *)hit.end, (Vec474AC *)arg0);
    hit.start[1] = -1000.0f;
    hit.end[1] = 1000.0f;
    hit.radius = 0.0f;
    hit.blend = 0.0f;
    *arg1 = 0.0f;
    if (colTestShapeList(&hit, 2, 0, &btlHitWork[1]) != NULL) {
        if (colFindGround(arg0, &btlHitWork[1], 1000.0f) > 0.0f) {
            r = 0;
            *arg1 = (((ColShape *) sysWork.msgPtrs[1]))->pos[1];
        }
    } else if (colTestShapeList(&hit, 4, 0, &btlHitWork[1]) != NULL) {
        if (colFindGround(arg0, &btlHitWork[1], arg0[1]) > 0.0f) {
            r = 1;
            *arg1 = (((ColShape *) sysWork.msgPtrs[1]))->pos[1];
        }
    }
    if (arg2 != 0) {
        ColSet *n = btlHitWork[1].hits;
        for (; n != NULL; n = n->nextHit) {
            ColShape *s = n->shapes;
            s32 i;
            for (i = 0; i < n->count; i++, s++) {
                if (!(s->flags & 3) && 0.0f != s->depth) {
                    r |= s->flags & 0xC000F000;
                }
            }
        }
    }
    return r;
}

void stagePlayWallSound(StageChunk *chunk, s32 kind) {
    s16 a = chunk->soundA;
    s16 b;
    if (a >= 0 && chunk->soundB >= 0) {
        sndRequest(0x300, a, 0x7F00, 0);
        return;
    }
    if (a >= 0) {
        sndRequest(0x300, a + kind, 0x7F00, 0);
    }
    b = chunk->soundB;
    if (b >= 0) {
        switch (kind) {
        case 0: kind = 0; break;
        case 1: kind = 1; break;
        case 2: kind = 1; break;
        case 3: kind = 2; break;
        }
        sndRequest(0x300, b + kind, 0x7F00, 0);
    }
}

void stageDamageWalls(Stage *stage, s32 a, s32 mode) {
    s32 i;
    if (stage->sets[1] != NULL) {
        for (i = 0; i < stage->chunkCount; i++) {
            StageChunk *e = &stage->chunks[i];
            if (e->damage >= 0) {
                if (0.0f != stage->sets[1]->shapes[i].depth) {
                    if (stage->flags & 0x2000000) {
                        stage->flags &= ~0x2000000;
                        stagePlayWallSound(e, 0);
                    }
                    switch (mode) {
                    case 0:
                        if (!(e->flags & 1)) {
                            if (!(e->flags & 8) && e->damage >= 0) {
                                if (a >= 0x14) {
                                    s32 n = e->damage + a;
                                    if (n < e->maxDamage) {
                                        if (n <= e->maxDamage / 2) {
                                            stagePlayWallSound(e, 0);
                                        } else {
                                            stagePlayWallSound(e, 1);
                                        }
                                    }
                                }
                                if (!(stage->flags & 0x2000)) {
                                    e->damage += a;
                                }
                                if (e->damage >= e->maxDamage) {
                                    if (e->flags & 4) {
                                        e->damage = -1;
                                        e->breakTime = 0x1E;
                                    } else {
                                        e->damage = e->maxDamage - 1;
                                    }
                                }
                            }
                            if (!(e->flags & 2)) {
                                if (a > 0x64) {
                                    a = 0x64;
                                }
                                e->shakeX = 0.0f;
                                e->shakeY = 0.0f;
                                e->shakeZ = 0.1 * (f32)a;
                                e->flags |= 1;
                            }
                        }
                        break;
                    case 1:
                        if (!(e->flags & 1)) {
                    case 2:
                            if (!(e->flags & 8) && e->damage >= 0) {
                                stagePlayWallSound(e, 1);
                                if (!(stage->flags & 0x2000)) {
                                    e->damage += a;
                                }
                                if (e->flags & 4) {
                                    e->damage = -1;
                                    e->breakTime = 0x1E;
                                } else if (e->damage >= e->maxDamage) {
                                    if ((stage->flags & 0x1000) || (stage->flags & 1) || (e->flags & 0x40)) {
                                        e->damage = e->maxDamage - 1;
                                    } else {
                                        e->damage = -1;
                                        e->breakTime = 0x1E;
                                    }
                                }
                            }
                            if (!(e->flags & 2)) {
                                a *= 2;
                                if (a > 0x64) {
                                    a = 0x64;
                                }
                                e->shakeX = 0.0f;
                                e->shakeY = 0.0f;
                                e->shakeZ = 0.1 * (f32)a;
                                e->flags |= 1;
                            }
                        }
                        break;
                    case 3:
                        if (!(e->flags & 8) && e->damage >= 0) {
                            stagePlayWallSound(e, 1);
                            if (!(stage->flags & 0x2000)) {
                                e->damage += a;
                            }
                            if (e->flags & 4) {
                                e->damage = -1;
                                e->breakTime = 0x1E;
                            } else if (e->damage >= e->maxDamage) {
                                if (stage->flags & 0x1000) {
                                    e->damage = e->maxDamage - 1;
                                } else {
                                    e->damage = -1;
                                    e->breakTime = 0;
                                }
                            }
                        }
                        break;
                    }
                    if (e->damage < 0) {
                        s32 j;
                        stagePlayWallSound(e, 2);
                        e->shakeX = 0.0f;
                        e->shakeY = 0.0f;
                        e->shakeZ = 0.0f;
                        if (e->shardModel >= 0) {
                            shardCreate(stage, e, mode);
                        }
                        if (e->flags & 0x200) {
                            for (j = 0; j < stage->chunkCount; j++) {
                                StageChunk *f = &stage->chunks[j];
                                if (e != f && e->group == f->group && !(f->flags & 8) && f->damage >= 0) {
                                    f->flags |= 0x400;
                                }
                            }
                        }
                    }
                }
                if (e->flags & 0x400) {
                    e->damage = -1;
                    e->breakTime = 0x1E;
                    e->shakeX = 0.0f;
                    e->shakeY = 0.0f;
                    e->shakeZ = 0.0f;
                    if (e->shardModel >= 0) {
                        shardCreate(stage, e, mode);
                    }
                }
            }
        }
    }
}

void stageUpdateWalls(Stage *stage, s32 arg1) {
    f32 pos[3];
    f32 a, b;
    f32 *py;
    f32 *pz;
    s32 i;
    if (stage->flags & 0x4000) {
        return;
    }
    if (stage->models[0]->flags & 0x40) {
        modelGetAnimFrame(stage->models[0], &a, &b);
        stage->animFrame = a;
    }
    stageCamCObj = camGetCObj(0);
    stageCamAngle = camGetAngleY(0);
    if (pauseState.active == 0) {
        if (stage->shakeTimer == 0) {
            stage->shakeTimer = stage->shakeDelay;
            for (i = 0; i < stage->chunkCount; i++) {
                StageChunk *e = &stage->chunks[i];
                if (e->flags & 1) {
                    py = &e->shakeY;
                    pz = &e->shakeZ;
                    e->shakeX *= -0.8f;
                    *py *= -0.8f;
                    *pz *= -0.8f;
                    if (fabsf80047BEC(e->shakeX) < 0.1 * 0.1f && fabsf80047BEC(e->shakeY) < 0.1 * 0.1f && fabsf80047BEC(e->shakeZ) < 0.1 * 0.1f) {
                        e->flags &= ~1;
                        e->shakeX = 0.0f;
                        *py = 0.0f;
                        *pz = 0.0f;
                    }
                }
            }
        } else {
            stage->shakeTimer -= 1;
        }
    }
    stageFighterDepth = stageGetFighterDepth(gameWork.fight->camera, arg1);
    for (i = 0; i < stage->chunkCount; i++) {
        StageChunk *e = &stage->chunks[i];
        ColShape *f = &stage->sets[1]->shapes[i];
        f->flags &= ~1;
        stageShowWall(stage, e, f, 0);
        if (e->damage < 0) {
            if (e->breakTime > 0) {
                e->breakTime--;
            }
            if (e->breakTime == 0) {
                f->flags |= 1;
            }
        }
    }
    if (pauseState.active == 0 && !(stage->flags & 0x10) && stage->breakCount >= 0x7D0) {
        Chr *p1 = gameWork.chrs[0];
        Chr *p2 = gameWork.chrs[1];
        s32 r1 = 0;
        s32 r2 = 0;
        f32 mid[3];
        if (p1 == NULL) {
            return;
        }
        if (p2 == NULL) {
            return;
        }
        if (!(p1->actionFlags & 0x40100000) && ((p1->stateFlags & 0x10000000) || (p1->stateFlags & 0x80) || (p1->actionFlags & 0x8000))) {
            r1 = 1;
        }
        if (!(p2->actionFlags & 0x40100000) && ((p2->stateFlags & 0x10000000) || (p2->stateFlags & 0x80) || (p2->actionFlags & 0x8000))) {
            r2 = 1;
        }
        if (p1->moveSetFlags & 0x810000) {
            r1 = 0;
        }
        if (p2->moveSetFlags & 0x810000) {
            r2 = 0;
        }
        if (p1->stateFlags & 0x80000) {
            r1 = 0;
        }
        if (p2->stateFlags & 0x80000) {
            r2 = 0;
        }
        mid[0] = 0.5f * (p1->pos[0] - p2->pos[0]) + p2->pos[0];
        mid[1] = 0.5f * (p1->pos[1] - p2->pos[1]) + p2->pos[1];
        mid[2] = 0.5f * (p1->pos[2] - p2->pos[2]) + p2->pos[2];
        stageBreakCreate(stage, stage->models[1], mid);
        if (r1 != 0 && r2 != 0) {
            stage->flags |= 0x10;
            stage->flags |= 0x60000;
            stage->sets[0]->shapes[5].flags &= ~1;
            stage->sets[0]->shapes[0].flags |= 1;
            sndRequest(0x300, 0x406, 0x7F00, 0);
        }
    }
    set80046D0C(pos, stage->centerMtx[0][3], 1000.0f, stage->centerMtx[2][3]);
    stageFindGround(pos, &stage->groundY, 0);
}

s32 fn_80047FB8(Stage *stage, s32 arg1) {
    u32 flags = stage->flags;
    if (flags & 0x20) {
        return;
    }
    if (stage->breakCount >= 0x7D0) {
        return;
    }
    if (!(flags & 0x2000)) {
        stage->breakCount = stage->breakCount + arg1;
    }
    if (stage->breakCount >= 0x7D0) {
        stage->flags |= 0x20;
    }
}

s32 fn_80047FFC(s32 unused0) {
    Stage *stage = gameWork.fight->stage;
    s32 f;
    if (stage == NULL) {
        return 0;
    }
    f = stage->flags;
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

void fn_80048058(s32 unused0, s32 unused1) {

}

s32 stageCheckBehindFlag(Model *arg0, s32 arg1) {
    f32 buf[16];
    s32 var_r31;
    char *p;

    var_r31 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix(arg0->joints[arg1].jobj);
    p = (char *) arg0->joints[arg1].jobj->mtx;
    PSMTXConcat(stageCamCObj->view_mtx, (MtxPtr) p, (MtxPtr) &buf[3]);
    if (buf[14] >= 0.0f) {
        var_r31 = 1;
    }
    if (var_r31 != 0) {
        arg0->flags |= 2;
    } else {
        arg0->flags &= ~2;
    }
    return var_r31;
}

s32 stageCheckBehind(Model *arg0, s32 arg1) {
    f32 buf[16];
    s32 var_r30;
    HSD_JObj *o;
    char *p;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = arg0->joints[arg1].jobj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    p = (char *) arg0->joints[arg1].jobj->mtx;
    PSMTXConcat(stageCamCObj->view_mtx, (MtxPtr) p, (MtxPtr) &buf[3]);
    if (buf[14] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->joints[arg1].jobj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->joints[arg1].jobj, 0x10);
    }
    return var_r30;
}

static inline void normalizeVec(Vec474AC *v) {
    f32 len = PSVECMag((Vec *) v);
    if (0.0f != len) {
        len = 1.0f / len;
        v->x *= len;
        v->y *= len;
        v->z *= len;
    }
}

static inline void subVec80048284(Vec474AC *dst, Vec474AC *a, Vec474AC *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline f32 *getObjMtx(HSD_JObj *obj) {
    return obj->mtx[0];
}

static inline void getObjPos(HSD_JObj *obj, Vec474AC *pos) {
    f32 *mtx = getObjMtx(obj);
    pos->x = mtx[3];
    pos->y = mtx[7];
    pos->z = mtx[11];
}

static inline void getCamPosArray(f32 *v) {
    FightWork *fight = gameWork.fight;
    Stage **stage = &fight->stage;
    v[0] = stageCenter(stage)[0][3];
    v[1] = 0.0f;
    v[2] = stageCenter(stage)[2][3];
}

static inline s32 getDirAngle(f32 *dir) {
    return ((-vecGetYaw(dir) + 0x4000) << 16) >> 16;
}

static inline s32 angle_diff(s32 a, s32 b) {
    s32 d = ((a - b) << 16) >> 16;
    return __abs(d);
}

s32 stageCheckAngleFlag(Model *arg0, s32 arg1, s32 arg2) {
    f32 m[3][4];
    f32 pos[3];
    f32 cam[3];
    s32 var_r30;
    s32 angle;
    f32 *mtx;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix(arg0->joints[arg1].jobj);
    mtx = getObjMtx(arg0->joints[arg1].jobj);
    PSMTXConcat(stageCamCObj->view_mtx, (MtxPtr) mtx, m);
    if (m[2][3] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        getObjPos(arg0->joints[arg1].jobj, (Vec474AC *)pos);
        if (0.0f == pos[0] && 0.0f == pos[1] && 0.0f == pos[2]) {
            return var_r30;
        }
        getCamPosArray(cam);
        subVec80048284((Vec474AC *)pos, (Vec474AC *)pos, (Vec474AC *)cam);
        normalizeVec((Vec474AC *)pos);
        angle = getDirAngle(pos);
        if (angle_diff(angle, stageCamAngle) < arg2) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        arg0->flags |= 2;
    } else {
        arg0->flags &= ~2;
    }
    return var_r30;
}

s32 stageCheckAngle(Model *arg0, s32 arg1, s32 arg2) {
    f32 m[3][4];
    f32 pos[3];
    f32 cam[3];
    s32 var_r30;
    s32 angle;
    f32 *mtx;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix(arg0->joints[arg1].jobj);
    mtx = getObjMtx(arg0->joints[arg1].jobj);
    PSMTXConcat(stageCamCObj->view_mtx, (MtxPtr) mtx, m);
    if (m[2][3] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        getObjPos(arg0->joints[arg1].jobj, (Vec474AC *)pos);
        if (0.0f == pos[0] && 0.0f == pos[1] && 0.0f == pos[2]) {
            return var_r30;
        }
        getCamPosArray(cam);
        subVec80048284((Vec474AC *)pos, (Vec474AC *)pos, (Vec474AC *)cam);
        normalizeVec((Vec474AC *)pos);
        angle = getDirAngle(pos);
        if (angle_diff(angle, stageCamAngle) < arg2) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->joints[arg1].jobj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->joints[arg1].jobj, 0x10);
    }
    return var_r30;
}

s32 stageCheckDir(Model *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r30 = 0;
    HSD_JObj *o;

    if (arg1 < 0) {
        return 0;
    }
    if ((o = arg0->joints[arg1].jobj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    if (angle_diff(((arg2 + 0x4000) << 16) >> 16, stageCamAngle) < arg3) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->joints[arg1].jobj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->joints[arg1].jobj, 0x10);
    }
    return var_r30;
}

s32 stageCheckWall(Model *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 m[3][4];
    f32 limit;
    f32 pos[3];
    f32 cam[3];
    s32 var_r30;
    s32 var_r29;
    s32 angle;
    s32 diff;
    f32 *mtx;

    var_r30 = 0;
    var_r29 = 0;
    if (arg1 < 0) {
        return 0;
    }
    eobj_setup_matrix(arg0->joints[arg1].jobj);
    mtx = getObjMtx(arg0->joints[arg1].jobj);
    PSMTXConcat(stageCamCObj->view_mtx, (MtxPtr) mtx, m);
    if (m[2][3] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        if (arg3 & 0x10) {
            getObjPos(arg0->joints[arg1].jobj, (Vec474AC *)pos);
            if (0.0f == pos[0] && 0.0f == pos[1] && 0.0f == pos[2]) {
                return 0;
            }
            getCamPosArray(cam);
            subVec80048284((Vec474AC *)pos, (Vec474AC *)pos, (Vec474AC *)cam);
            normalizeVec((Vec474AC *)pos);
            angle = ((-vecGetYaw(pos) + 0x4000) << 16) >> 16;
        } else {
            pos[0] = getObjMtx(arg0->joints[arg1].jobj)[2];
            pos[1] = getObjMtx(arg0->joints[arg1].jobj)[6];
            pos[2] = getObjMtx(arg0->joints[arg1].jobj)[10];
            angle = ((-vecGetYaw(pos) - 0x4000) << 16) >> 16;
        }
        diff = angle_diff(angle, stageCamAngle);
        if (diff < arg2) {
            var_r29 = 1;
        }
        if (!(arg3 & 1)) {
            limit = stageFighterDepth - 10.0f;
            if (m[2][3] < limit) {
                var_r29 = 0;
            }
        }
    }
    if (var_r30 != 0 || var_r29 != 0) {
        HSD_JObjSetFlagsAll(arg0->joints[arg1].jobj, 0x10);
        if (!(arg3 & 1)) {
            arg0->joints[arg1].flags |= 0x10000;
        }
    } else {
        HSD_JObjClearFlagsAll(arg0->joints[arg1].jobj, 0x10);
        if (!(arg3 & 1)) {
            arg0->joints[arg1].flags |= 0x20000;
        }
    }
    return var_r29;
}

void stageCheckValues(Stage *stage, s32 unused1) {
    s32 i;
    for (i = 0; i < stage->wallCount; i++) {
        STAGE_REPORT(stage->walls[i].flags);
        STAGE_REPORT(stage->walls[i].unk4);
    }
    for (i = 0; i < stage->chunkCount; i++) {
        STAGE_REPORT(stage->chunks[i].maxDamage);
    }
}
