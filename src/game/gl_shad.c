/* 0x8001AD70-0x8001BE98. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_8001BE98.h"
#include "auto/text_800225B0.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80046AE8.h"
#include "game/gl_shad.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/shadow.h"
#include "math.h"

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

HSD_Shadow *shadowCreate(HSD_LObj *lobj, s32 unused1);
void shadowRender(HSD_Shadow *shadow, HSD_JObj *jobj, s32 intensity, s32 unused3);

/* shadow.h accessors */
static inline void HSD_ShadowSetIntensity(HSD_Shadow *shadow, u8 intensity) {
    HSD_ASSERT("shadow.h", 0x63, shadow);
    shadow->intensity = intensity;
}

static inline HSD_LObj *HSD_ShadowGetUserData(HSD_Shadow *shadow) {
    HSD_ASSERT("shadow.h", 0x7F, shadow);
    return shadow->user_data;
}

/* GUESS: a macro; as an inline it takes 4 bytes of shadowRender's frame. */
#define LIGHT_TYPE(light) ((u32) ((light)->flags & 3))

static inline int getLuminance(HSD_LObj *light) {
    f32 t = 0.114f * light->color.b + (0.299f * light->color.r + 0.587f * light->color.g);
    s32 v = t;
    if ((s32)t > 0xFF) {
        v = 0xFF;
    }
    return v;
}

void modelAddShadow(Model *model, HSD_LObj *lobj, s32 index, s32 unused3) {
    if (model != NULL) {
        model->shadows[index] = shadowCreate(lobj, unused3);
        HSD_ShadowAddObject(model->shadows[index], model->jobj);
        HSD_ShadowSetActive(model->shadows[index], 1);
    }
}

void modelUpdateShadows(Model *model, s32 unused1) {
    s32 i;
    if (model != NULL) {
        if (model->flags & 0x800) {
            modelShowDObj(model, model->shadowDObj, 1);
            modelShowOtherDObjs(model, model->shadowDObj, 0);
        }
        for (i = 0; i < 2; i++) {
            if (model->shadows[i] != NULL) {
                shadowRender(model->shadows[i], model->joints[3].jobj, model->shadowIntensities[i], unused1);
            }
        }
    }
}

HSD_LObj *lightGetNth(s32 index, s32 unused1) {
    s32 i;
    s32 cnt = -1;
    HSD_LObj *s;
    HSD_GObj *n;
    HSD_LObj *next;
    for (i = 0; i <= HSD_GObjLibInitData.p_link_max; i++) {
        for (n = gobjPLinkHeads[i & 0xFF]; n != 0; n = n->next) {
            if (n->classifier == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->hsd_obj; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        cnt++;
                        if (cnt == index) {
                            return s;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void modelSetShadowActive(Model *model, s32 active) {
    s32 i;
    if (model != NULL) {
        for (i = 0; i < 2; i++) {
            if (model->shadows[i] != NULL) {
                HSD_ShadowSetActive(model->shadows[i], active);
            }
        }
    }
}

static inline void HSD_ShadowSetUserData(HSD_Shadow *shadow, void *user_data) {
    HSD_ASSERT("shadow.h", 0x73, shadow);
    shadow->user_data = user_data;
}

HSD_Shadow *shadowCreate(HSD_LObj *lobj, s32 unused1) {
    HSD_Shadow *shadow = HSD_ShadowAlloc();
    HSD_ShadowSetUserData(shadow, lobj);
    switch (LIGHT_TYPE(lobj)) {
    case 1:
        HSD_CObjSetProjectionType(shadow->camera, PROJ_ORTHO);
        break;
    case 2:
    case 3:
        HSD_CObjSetProjectionType(shadow->camera, PROJ_FRUSTUM);
        break;
    default:
        HSD_ASSERT("gl_shad.c", 0x12D, 0);
        break;
    }
    HSD_ShadowSetSize(shadow, 0x200, 0x200);
    HSD_CObjSetNear(shadow->camera, 0.1f);
    HSD_CObjSetFar(shadow->camera, 1000.0f);
    return shadow;
}

void shadowSetFrustum(HSD_Shadow *shadow, f32 top, f32 bottom, f32 left, f32 right) {
    HSD_CObj *cobj;
    f32 height;
    f32 distance;
    f32 width;
    f32 scale;

    HSD_ASSERT("gl_shad.c", 0x13D, shadow);
    cobj = shadow->camera;
    distance = HSD_CObjGetEyeDistance(cobj);
    if (!(distance > 0.0f)) {
        distance = 0.01f;
    }
    HSD_ASSERT("gl_shad.c", 0x14E, distance > 0.0F);
    switch (HSD_CObjGetProjectionType(cobj)) {
    case PROJ_PERSPECTIVE:
        if (fabs_bits(top) > fabs_bits(bottom)) {
            height = fabs_bits(top);
        } else {
            height = fabs_bits(bottom);
        }
        if (fabs_bits(left) > fabs_bits(right)) {
            width = fabs_bits(left);
        } else {
            width = fabs_bits(right);
        }
        HSD_CObjSetAspect(cobj, width / height);
        HSD_CObjSetFov(cobj, atan2(width, distance));
        return;
    case PROJ_ORTHO:
        HSD_CObjSetOrtho(cobj, top, bottom, left, right);
        return;
    case PROJ_FRUSTUM:
        scale = HSD_CObjGetNear(cobj) / distance;
        HSD_ASSERT("gl_shad.c", 0x16B, scale > 0.0F);
        HSD_CObjSetFrustum(cobj, scale * top, scale * bottom, scale * left, scale * right);
        return;
    default:
        HSD_ASSERT("gl_shad.c", 0x173, 0);
        return;
    }
}

void shadowRender(HSD_Shadow *shadow, HSD_JObj *jobj, s32 intensity, s32 unused3) {
    Vec interest;
    HSD_ViewingRect rect;
    Vec eye;
    Vec up;
    HSD_LObj *lobj;
    s32 v;

    lobj = HSD_ShadowGetUserData(shadow);
    if (!(lobj->flags & 0x20)) {
        if (jobj == NULL) {
            jobj = shadow->objects->data;
        }
        HSD_MtxGetTranslate(jobj->mtx, &interest);
        HSD_CObjSetInterest(shadow->camera, &interest);
        HSD_CObjGetEyePosition(shadow->camera, &eye);
        shadowSetupCamera(shadow, lobj, 100.0f);
        HSD_CObjGetUpVector(shadow->camera, &up);
        HSD_ViewingRectInit(&rect, &eye, &interest, &up, LIGHT_TYPE(lobj) == 1 ? 0 : 1);
        shadowSetFrustum(shadow, 15.0f, -12.0f, -10.0f, 10.0f);
        if (intensity < 0) {
            v = getLuminance(lobj);
            HSD_ShadowSetIntensity(shadow, 0xFF - v);
        } else {
            HSD_ShadowSetIntensity(shadow, intensity);
        }
        HSD_StartRender(3);
        HSD_ShadowInit(shadow);
        HSD_ShadowStartRender(shadow);
        HSD_ShadowEndRender(shadow);
        hsdEndRender();
    }
}

void jobjEnableShadow(HSD_JObj *jobj, void *unused1, s32 unused2) {
    HSD_DObj *n;
    int ok;
    if (jobj->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        for (n = jobj->u.dobj; n != 0; n = n->next) {
            if (n->mobj != 0) {
                n->mobj->rendermode |= 0x04000000;
            }
        }
    }
}

void jobjDisableShadow(HSD_JObj *jobj, void *unused1, s32 unused2) {
    HSD_DObj *n;
    int ok;
    if (jobj->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        for (n = jobj->u.dobj; n != 0; n = n->next) {
            if (n->mobj != 0) {
                n->mobj->rendermode &= ~0x04000000;
            }
        }
    }
}

void modelEnableShadow(Model *model) {
    if (model != NULL) {
        HSD_JObjWalkTree(model->jobj, jobjEnableShadow, NULL);
    }
}

void modelDisableShadow(Model *model) {
    if (model != NULL) {
        HSD_JObjWalkTree(model->jobj, jobjDisableShadow, NULL);
    }
}

void modelEnableJointShadow(Model *model, int index) {
    if (model != NULL) {
        HSD_JObjWalkTree(model->joints[index].jobj, jobjEnableShadow, NULL);
    }
}

void modelDisableJointShadow(Model *model, int index) {
    if (model != NULL) {
        HSD_JObjWalkTree(model->joints[index].jobj, jobjDisableShadow, NULL);
    }
}

void modelEnablePartShadow(Model *model, int index) {
    HSD_DObj *dobj;
    if (model != NULL) {
        for (dobj = model->joints[index].dobj; dobj != NULL; dobj = dobj->next) {
            if (dobj->mobj != NULL) {
                dobj->mobj->rendermode |= 0x04000000;
            }
        }
    }
}

void modelDisablePartShadow(Model *model, int index) {
    HSD_DObj *dobj;
    if (model != NULL) {
        for (dobj = model->joints[index].dobj; dobj != NULL; dobj = dobj->next) {
            if (dobj->mobj != NULL) {
                dobj->mobj->rendermode &= ~0x04000000;
            }
        }
    }
}

void chrClearState(Chr *p, s32 unused1) {
    p->actionFlags = 0;
    p->stateFlags = 0;
    p->moveSetFlags = 0;
    p->attackFlags = 0;
    p->damageFlags = 0;
    p->effectFlags = 0;
    p->flags138 = 0;
    p->rate = 0x100;
    p->action = -1;
    p->oldAction = -1;
    p->nextAction = -1;
    p->throwAction = -1;
    p->attack = -1;
    p->unk234 = -1;
    p->unk234 = -1;
    p->actionTime = 0;
    p->attackTime = 0;
    p->attackEnd = 0;
    p->attackDelay = 0;
    p->attackAfter = 0;
    p->attackDir = 0;
    p->attackPower = 0;
    p->attackAngle = 0;
    p->attackStun = 0;
    p->reversalDelay = 0;
    p->reversalTime = 0;
    p->guardTime = 0;
    p->downTime = 0;
    p->damageTime = 0;
    p->ukemiTime = 0;
    p->cancelTime = 0x1E00;
    p->getTime = 0;
    p->leverTime = 0;
    p->throwTime = 0;
    p->etcTime = 0;
    p->guardCount = 0;
    p->groundY = stageGetGroundY(0);
    p->weight = 0x208;
    p->motionRate = 0x100;
    p->attackScale = 0x100;
    p->damageScale = 0x100;
    chrClearStatusFlags(p, 0);
}

void chrRumble(Chr *chr, int pattern, int duration) {
    switch (replayState(-1)) {
    case 3:
    case 4:
    case 5:
        return;
    case 6:
    default:
        break;
    }
    if (chr->control == 0) {
        padRumblePlay(chr->index, pattern, duration);
    }
}

void chrUpdateInputTimers(Chr *a, int unused) {
    if (a->spAtkTime != 0) {
        a->spAtkTime--;
        if (a->spAtkTime == 0) {
            a->spAtkPriority = -1;
        }
    }
    if (a->jpAtkTime != 0) {
        a->jpAtkTime--;
        if (a->jpAtkTime == 0) {
            a->jpAtkPriority = -1;
        }
    }
    if (a->throwInputTime != 0 && !(a->throwFlags & 0x8000)) {
        a->throwInputTime--;
        if (a->throwInputTime == 0) {
            a->throwPriority = -1;
            a->throwIndex = -1;
        }
    }
    if (!(a->actionFlags & 0x80000000) && a->comboStep != a->comboCount) {
        a->comboCount = 0;
        a->comboStep = 0;
        a->bufferedStep = -1;
    }
    if ((a->padPressed & 0x200) && !(a->padHeld & 0x7F)) {
        a->moveSetFlags |= 0x40000;
        cmdClearStates(a->comboStates);
        a->effectFlags &= 0xFDFFFFFF;
    } else if (!(a->actionFlags & 0x80000000)) {
        a->moveSetFlags &= 0xFFFBFFFF;
    }
}

void chrClearStatusFlags(Chr *chr, s32 unused1) {
    chr->chrState &= 0xFFE07FFF;
    chr->stateFlags &= 0x7FF7FFFF;
}


static inline void getObjPos(Chr *chr, Vec *v) {
    Vec *pos = (Vec *) chr->pos;
    v->x = pos->x;
    v->y = pos->y;
    v->z = pos->z;
}

/* GUESS, like modelGetBodyY: chrCheckGround's frame has room for just these variables. */
static inline void mtxGetTrans(MtxPtr m, Vec *v) {
    v->x = m[0][3];
    v->y = m[1][3];
    v->z = m[2][3];
}

static inline f32 modelGetBodyY(Model *model) {
    f32 y = model->joints[3].jobj->mtx[1][3];
    return y;
}

static inline void sendEvent(Chr *p, s32 arg) {
    SysWork *work = &sysWork;
    work->msgArgs[0] = 12;
    work->msgArgs[1] = arg;
    work->msgArgs[2] = p->index;
    taskSendAll(0x200);
}

s32 chrCheckGround(Chr *p, s32 unused1) {
    s32 res;
    s32 ret = 0;
    s32 was;
    s32 ok = 3;
    u32 old0;
    f32 best;
    f32 out;
    Vec v;

    was = p->stateFlags & 0x80000;
    p->stateFlags &= ~0x80000;
    mtxGetTrans(p->model->joints[5].jobj->mtx, &v);
    v.y += 10.0;
    if (!stageFindGround((f32 *) &v, &out, 0)) {
        ok = 0;
        p->groundY = out;
    } else {
        best = out;
    }
    mtxGetTrans(p->model->joints[3].jobj->mtx, &v);
    v.y += 10.0;
    if (!stageFindGround((f32 *) &v, &out, 0)) {
        ok = 0;
        p->groundY = out;
    } else {
        best = out;
    }
    getObjPos(p, &v);
    v.y += 10.0;
    res = stageFindGround((f32 *) &v, &out, 1);
    if (!(res & 1)) {
        ok = 0;
        p->groundY = out;
    } else {
        best = out;
    }
    old0 = p->chrState;
    p->chrState &= ~0x1F8000;
    if (res & 0x1000) {
        if (!(old0 & 0x8000)) {
            sendEvent(p, 0x8000);
        }
        p->chrState |= 0x8000;
    } else if (res & 0x2000) {
        if (!(old0 & 0x10000)) {
            sendEvent(p, 0x10000);
        }
        p->chrState |= 0x10000;
    }
    if (res & 0x4000) {
        if (!(old0 & 0x20000)) {
            sendEvent(p, 0x20000);
        }
        p->chrState |= 0x20000;
    }
    if (res & 0x8000) {
        if (!(old0 & 0x40000)) {
            sendEvent(p, 0x40000);
        }
        p->chrState |= 0x40000;
    }
    if (res & 0x40000000) {
        p->chrState |= 0x80000;
    }
    if (ok != 0) {
        p->groundY = best;
        if (was == 0) {
            p->stateFlags &= ~0x1000000;
            p->effectFlags &= ~7;
            sendEvent(p, 0);
            ret = 1;
        }
        p->stateFlags |= 0x80000;
        best = stageGetGroundY(0);
        if ((p->effectFlags & 0x80000) && !(old0 & 0x20000) && (old0 & 0x40000)) {
            fn_8001C1B8(p, 0x40, 0);
        }
        if ((!(p->stateFlags & 0x80) || modelGetBodyY(p->model) <= best - 20.0) &&
            !(p->chrFlags & 2)) {
            p->chrState |= 0x10;
            p->damage = -1;
            p->fixedDamage = -1;
            p->shownDamage = -1;
        }
        if (p->chrState & 0x10) {
            p->downTime = -1;
            p->chrState |= 0x20;
        }
    }
    if (ret != 0) {
        p->damageDir = p->modelAngle + p->centerAngle + 0x8000;
        p->damageSpeed = 2.0f;
        p->damageBrake = 0.8f;
    }
    return ret;
}

s32 chrCheckRingOut(Chr *p, s32 unused1) {
    u32 old;
    u32 v;
    s32 ret;
    s32 was;
    old = p->stateFlags;
    ret = 0;
    p->stateFlags = old & 0x7FFFFFFF;
    was = old & 0x80000000;
    v = p->stateFlags;
    if (v & 0x80000) {
        p->stateFlags = v | 0x80000000;
    } else if ((p->chrState & 0x10000) && (p->enemy->chrState & 0x8000)) {
        p->stateFlags = v | 0x80000000;
        if (was == 0) {
            ret = 1;
        }
    }
    if (ret != 0) {
        p->damageDir = p->modelAngle + p->centerAngle + 0x8000;
        p->damageSpeed = 2.0f;
        p->damageBrake = 0.8f;
    }
    return ret;
}

void chrUpdateEnemyFlags(Chr *p, s32 unused1) {
    Chr *q;
    u32 f;
    p->effectFlags &= 0xFFFFF7FF;
    p->stateFlags &= 0xEFFFA5FC;
    q = p->enemy;
    if (q != 0) {
        if (q->actionFlags & 0x80000000) {
            p->stateFlags |= 0x1000;
        }
        f = p->enemy->actionFlags;
        if ((f & 0x30000) && !(f & 0x40800)) {
            p->stateFlags |= 0xA00;
        }
        f = p->enemy->actionFlags;
        if ((f & 0x08000000) && !(f & 0x40000)) {
            p->stateFlags |= 0x200;
        }
    }
}
