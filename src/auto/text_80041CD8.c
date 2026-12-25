/* 0x80041CD8-0x80042844. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80041CD8.h"
#include "auto/text_80046AE8.h"
#include "dolphin/mtx.h"
#include "math.h"

static inline int throwUpdate_chk3(Chr *s, Chr *t, Chr *o);

static inline int throwUpdate_chk3(Chr *s, Chr *t, Chr *o) {
    int r = 0;
    if ((o->stateFlags & 0x80000) || s->groundY != t->groundY) {
        r = 1;
    } else if (o->formFlags & 0x200) {
        r = 1;
    } else if (o->throwTime > 0) {
                  u32 f;
        if ((o->damageFlags & 0x40000F) == 0x40000F) {
            r = 1;
        } else if (o->padPressed & 0x270) {
            o->throwTime = 0;
            f = o->damageFlags;
            if (f & 0x400000) {
                if (f & 1) {
                    if (o->padHeld & 1) r = 1;
                } else if (f & 2) {
                    if (o->padHeld & 2) r = 1;
                } else if (f & 4) {
                    if (o->padHeld & 4) r = 1;
                } else if (f & 8) {
                    if (o->padHeld & 8) r = 1;
                } else {
                    if (!(o->padHeld & 0xF)) r = 1;
                }
            }
        }
    }
    return r;
}

typedef struct { f32 x, y, z; } V3_39694;


static inline f32 (*modelGetJointMtx(Model *model, int joint))[4] {
    return model->joints[joint].jobj->mtx;
}

static inline void mtxGetPos(f32 (*mtx)[4], V3_39694 *pos) {
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}


f32 throwGetDistance(Chr *arg0, Chr *arg1) {
    Chr *self = arg0;
    f32 d1, d2;
    f32 a[3];
    f32 b[3];
    f32 c[3];

    mtxGetPos(modelGetJointMtx(self->model, 6), (V3_39694 *)a);
    mtxGetPos(modelGetJointMtx(arg1->model, 6), (V3_39694 *)b);
    mtxGetPos(modelGetJointMtx(arg1->model, 3), (V3_39694 *)c);
    c[1] = b[1] = a[1] = 0.0f;
    d1 = PSVECDistance((Vec *) a, (Vec *) b);
    d2 = PSVECDistance((Vec *) a, (Vec *) c);
    if (d1 > d2) {
        return d2;
    }
    return d1;
}

/* World height of one of the character's joints. */
static inline f32 charaGetJointPosY(Chr *chara, int joint) {
    return chara->model->joints[joint].jobj->mtx[1][3];
}

static f32 charaGetReachBonus(Chr *chara) {
    if (chara->formFlags & 0x2000000) return 1.0f;
    if (chara->formFlags & 0x4000000) return 2.0f;
    if (chara->formFlags & 0x8000000) return 4.0f;
    return 0.0f;
}

s32 throwCheck(Chr *a, Chr *other) {
    Chr *b = other;
    if (a->throwPriority < 0) return 0;
    if (a->throwFlags == 0) return 0;
    if (a->cancelTime > 0) return 0;
    if (!(a->padPressed & 0x200) && (a->padHeld & 0x200)) return 0;
    if (!(a->stateFlags & 0x80000) && (b->stateFlags & 0x80000)) return 0;
    if ((b->actionFlags & 0x10000000) && !(b->stateFlags & 0x40000) && !(b->attackFlags & 0x8000)) return 0;
    if (a->actionFlags & 0x1040000) return 0;
    if (a->actionFlags & 0x400) return 0;
    if (a->stateFlags & 0x40) return 0;
    if (a->throwFlags & 0x100) {
        f64 height = 15.0 + a->groundY;
        if (charaGetJointPosY(a, 3) < height) return 0;
        if (charaGetJointPosY(b, 3) < height) return 0;
        if (fabs(a->heightDiff) > a->throwDist + charaGetReachBonus(b)) return 0;
        if (!(a->stateFlags & 0x80)) return 0;
        if (!(a->actionFlags & 0x1000)) return 0;
        if (a->actionFlags & 0x4000) return 0;
    }
    if (a->throwFlags & 0x80) {
        if (fabs(a->heightDiff) > 5.0) return 0;
        if (a->actionFlags & 0x1000) {
            if (a->actionFlags & 0x2800) return 0;
        } else if (a->actionFlags & 0x800) return 0;
    }
    if ((a->actionFlags & 0x80000000) && (a->actionFlags & 0x20000000)) return 0;
    if (!(a->stateFlags & 0x4000)) return 0;
    if (b->getTime != 0) return -1;
    if (b->moveSetFlags & 0x40000000) return -1;
    if ((!(b->stateFlags & 0x400000) || ((b->actionFlags & 0x80000000) && (b->actionFlags & 0x80000)))
        && (!(b->actionFlags & 0x80000000) || !(b->attackFlags & 0x8000))
        && (b->actionFlags & 0x80000000) && b->attackAfter <= 0) return -1;
    if (throwGetDistance(a, b) > a->throwDist + charaGetReachBonus(b)) return -1;
    if (a->angleDiff < -0xAAA || a->angleDiff > 0xAAA) return -1;
    if ((!(a->throwFlags & 0x1000) || (b->stateFlags & 0x400000)) && (!(a->throwFlags & 0x2000) || !(b->stateFlags & 0x400000))) return -1;
    if (a->throwFlags & 0x200) {
        if (b->stateFlags & 0x40000) return -1;
        if (b->actionFlags & 1) return 1;
    }
    if (a->throwFlags & 0x400) {
        if (b->stateFlags & 0x40000) return -1;
        if (b->actionFlags & 0x30) return 1;
    }
    if ((a->throwFlags & 0x800) && (b->stateFlags & 0x40000)) return 1;
    return -1;
}

void throwUpdate(Chr *a, s32 unused) {
    s32 ra, rb;
    Chr *b;
    b = a->enemy;

    if (b != NULL && b->model != NULL) {
        if (!(a->chrState & 0x200) && !(b->chrState & 0x200)) {
            a->chrState |= 0x200;
            b->chrState |= 0x200;
            if (fn_80047FFC(0) != 0) {
                if (!(a->throwFlags & 0x8000)) chrClearThrow(a);
                if (!(b->throwFlags & 0x8000)) chrClearThrow(b);
            }
            if (a->throwFlags & 0x8000) {
                a->throwFlags = 0;
                a->effectFlags |= 0x400000;
                b->effectFlags |= 0x800000;
                b->caughtBy = a->throwPriority;
                motApplyFlip((s32 *) a->motion);
                motApplyFlip((s32 *) b->motion);
                return;
            }
            if (b->throwFlags & 0x8000) {
                b->throwFlags = 0;
                b->effectFlags |= 0x400000;
                a->effectFlags |= 0x800000;
                a->caughtBy = b->throwPriority;
                motApplyFlip((s32 *) a->motion);
                motApplyFlip((s32 *) b->motion);
                return;
            }
            if (!(a->moveSetFlags & 0x10000)) {
                u32 fl = a->actionFlags;
                if (!(fl & 0x40100000) && !(b->actionFlags & 0x40100000)) {
                    if (!(a->stateFlags & 0x6000000) && !(b->stateFlags & 0x6000000)) {
                        ra = throwCheck(a, b);
                        rb = throwCheck(b, a);
                        if ((ra | rb) != 0) {
                            if (ra == rb) {
                                if (a->throwFlags & 0x4000) a->effectFlags |= 0x600000;
                                if (b->throwFlags & 0x4000) b->effectFlags |= 0x600000;
                                a->throwFlags = 0;
                                b->throwFlags = 0;
                                return;
                            }
                            switch (ra) {
                            case 0:
                                break;
                            case -1:
                                if (a->throwFlags & 0x4000) a->effectFlags |= 0x600000;
                                a->throwFlags = 0;
                                break;
                            case 1:
                                if (a->throwFlags & 0x100000) a->effectFlags |= 0x100;
                                a->effectFlags |= 0x400000;
                                b->effectFlags |= 0x800000;
                                b->caughtBy = a->throwPriority;
                                a->throwFlags = 0;
                                motApplyFlip((s32 *) a->motion);
                                motApplyFlip((s32 *) b->motion);
                                break;
                            }
                            switch (rb) {
                            case 0:
                                break;
                            case -1:
                                if (b->throwFlags & 0x4000) b->effectFlags |= 0x600000;
                                b->throwFlags = 0;
                                break;
                            case 1:
                                if (b->throwFlags & 0x100000) b->effectFlags |= 0x100;
                                b->effectFlags |= 0x400000;
                                a->effectFlags |= 0x800000;
                                a->caughtBy = b->throwPriority;
                                b->throwFlags = 0;
                                motApplyFlip((s32 *) a->motion);
                                motApplyFlip((s32 *) b->motion);
                                break;
                            }
                        }
                    }
                    return;
                }
                if ((fl & 0x40000000) && (b->actionFlags & 0x100000)) {
                    if (throwUpdate_chk3(a, b, b)) {
                        b->leverTime = 0;
                        b->throwTime = 0;
                        a->effectFlags |= 0x4000000;
                        b->effectFlags |= 0x4000000;
                    }
                    return;
                }
                if ((b->actionFlags & 0x40000000) && (fl & 0x100000)) {
                    if (throwUpdate_chk3(a, b, a)) {
                        a->leverTime = 0;
                        a->throwTime = 0;
                        b->effectFlags |= 0x4000000;
                        a->effectFlags |= 0x4000000;
                    }
                }
            }
        }
    }
}
