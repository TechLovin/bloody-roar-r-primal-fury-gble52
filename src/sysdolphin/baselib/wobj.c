/* 0x801560B8-0x80156E5C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/spline.h"
#include "sysdolphin/baselib/wobj.h"

void WObjInfoInit(void);

HSD_WObjInfo hsdWObj = { WObjInfoInit };
#include "dolphin/mtx.h"

static HSD_ClassInfo *wobjDefaultClass;

/* jobj.h inlines, with this file's copies of the header's strings */
static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    if (jobj == NULL) {
        __assert("jobj.h", 0x232, "jobj");
    }
    return !(jobj->flags & 0x800000) && (jobj->flags & 0x40);
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj != NULL && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

void HSD_WObjReqAnim(HSD_WObj *wobj, f32 frame) {
    if (wobj != NULL) {
        HSD_AObjReqAnim(wobj->aobj, frame);
        HSD_RObjReqAnimAll(wobj->robj, frame);
    }
}

void HSD_WObjAddAnim(HSD_WObj *wobj, HSD_WObjAnim *anim) {
    if (wobj != NULL && anim != NULL) {
        if (wobj->aobj != NULL) {
            HSD_AObjRemove(wobj->aobj);
        }
        wobj->aobj = HSD_AObjLoadDesc(anim->aobjdesc);
        HSD_RObjAddAnimAll(wobj->robj, anim->robjanim);
    }
}

void WObjUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_WObj *wobj = obj;
    Vec pos;
    HSD_JObj *jobj;

    if (wobj != NULL) {
        switch (type) {
        case 4:
            if (*val < 0.0) {
                *val = 0.0f;
            }
            if (1.0 < *val) {
                *val = 1.0f;
            }
            if (wobj->aobj == NULL) {
                __assert("wobj.c", 0x98, "wobj->aobj");
            }
            jobj = wobj->aobj->hsd_obj;
            if (jobj == NULL) {
                __assert("wobj.c", 0x9A, "jp");
            }
            if (jobj->u.spline == NULL) {
                __assert("wobj.c", 0x9B, "jp->u.spline");
            }
            splArcLengthPoint(&pos, jobj->u.spline, *val);
            HSD_WObjSetPosition(wobj, &pos);
            wobj->flags |= 1;
            break;
        case 5:
            HSD_WObjSetPositionX(wobj, *val);
            break;
        case 6:
            HSD_WObjSetPositionY(wobj, *val);
            break;
        case 7:
            HSD_WObjSetPositionZ(wobj, *val);
            break;
        }
    }
}

void HSD_WObjInterpretAnim(HSD_WObj *wobj) {
    if (wobj != NULL) {
        HSD_AObjInterpretAnim(wobj->aobj, wobj, HSD_WOBJ_METHOD(wobj)->update);
        HSD_RObjAnimAll(wobj->robj);
    }
}

s32 WObjLoad(HSD_WObj *wobj, HSD_WObjDesc *desc) {
    HSD_WObjSetPosition(wobj, &desc->pos);
    if (wobj->robj != NULL) {
        HSD_RObjRemoveAll(wobj->robj);
    }
    wobj->robj = HSD_RObjLoadDesc(desc->robjdesc);
    HSD_RObjResolveRefsAll(wobj->robj, desc->robjdesc);
    return 0;
}

void HSD_WObjInit(HSD_WObj *wobj, HSD_WObjDesc *desc) {
    if (wobj == NULL || desc == NULL) {
        return;
    }
    HSD_WObjSetPosition(wobj, &desc->pos);
    if (wobj->robj != NULL) {
        HSD_RObjRemoveAll(wobj->robj);
    }
    wobj->robj = HSD_RObjLoadDesc(desc->robjdesc);
    HSD_RObjResolveRefsAll(wobj->robj, desc->robjdesc);
}

/* not in the game, but its assert string is; GUESS: the line number */
void HSD_WObjSetDefaultClass(HSD_WObjInfo *info) {
    if (info != NULL) {
        HSD_ASSERT("wobj.c", 0, hsdIsDescendantOf(info, &hsdWObj));
    }
    wobjDefaultClass = HSD_CLASS_INFO(info);
}

HSD_WObj *HSD_WObjLoadDesc(HSD_WObjDesc *desc) {
    HSD_WObj *wobj;
    HSD_ClassInfo *info;

    if (desc != NULL) {
        if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
            wobj = HSD_WObjAlloc();
        } else {
            wobj = hsdNew(info);
            if (wobj == NULL) {
                __assert("wobj.c", 0x104, "wobj");
            }
        }
        HSD_WOBJ_METHOD(wobj)->load(wobj, desc);
        return wobj;
    }
    return NULL;
}

void HSD_WObjSetPosition(HSD_WObj *wobj, Vec *pos) {
    if (wobj == NULL || pos == NULL) {
        return;
    }
    wobj->pos = *pos;
    wobj->flags |= 2;
    wobj->flags &= ~1;
}

/* A position on a spline is relative to the spline's joint; makes it a world position. */
static inline void WObjUpdatePosition(HSD_WObj *wobj) {
    if (wobj->flags & 1) {
        HSD_JObj *jobj;
        if (wobj->aobj != NULL && (jobj = wobj->aobj->hsd_obj) != NULL) {
            HSD_JObjSetupMatrix(jobj);
            PSMTXMultVec(jobj->mtx, &wobj->pos, &wobj->pos);
        }
        wobj->flags &= ~1;
    }
}

void HSD_WObjSetPositionX(HSD_WObj *wobj, f32 x) {
    if (wobj != NULL) {
        WObjUpdatePosition(wobj);
        wobj->pos.x = x;
        wobj->flags |= 2;
    }
}

void HSD_WObjSetPositionY(HSD_WObj *wobj, f32 y) {
    if (wobj != NULL) {
        WObjUpdatePosition(wobj);
        wobj->pos.y = y;
        wobj->flags |= 2;
    }
}

void HSD_WObjSetPositionZ(HSD_WObj *wobj, f32 z) {
    if (wobj != NULL) {
        WObjUpdatePosition(wobj);
        wobj->pos.z = z;
        wobj->flags |= 2;
    }
}

void HSD_WObjGetPosition(HSD_WObj *wobj, Vec *pos) {
    if (wobj == NULL || pos == NULL) {
        return;
    }
    WObjUpdatePosition(wobj);
    *pos = wobj->pos;
}

f32 HSD_WObjGetPositionX(HSD_WObj *wobj) {
    if (wobj == NULL) {
        return 3.4028235e38f;
    }
    WObjUpdatePosition(wobj);
    return wobj->pos.x;
}

f32 HSD_WObjGetPositionY(HSD_WObj *wobj) {
    if (wobj == NULL) {
        return 3.4028235e38f;
    }
    WObjUpdatePosition(wobj);
    return wobj->pos.y;
}

f32 HSD_WObjGetPositionZ(HSD_WObj *wobj) {
    if (wobj == NULL) {
        return 3.4028235e38f;
    }
    WObjUpdatePosition(wobj);
    return wobj->pos.z;
}

void wobjAddPositionX(HSD_WObj *wobj, f32 x) {
    if (wobj != NULL) {
        WObjUpdatePosition(wobj);
        wobj->pos.x += x;
    }
}

void wobjAddPositionY(HSD_WObj *wobj, f32 y) {
    if (wobj != NULL) {
        WObjUpdatePosition(wobj);
        wobj->pos.y += y;
    }
}

void wobjAddPositionZ(HSD_WObj *wobj, f32 z) {
    if (wobj != NULL) {
        WObjUpdatePosition(wobj);
        wobj->pos.z += z;
    }
}

HSD_WObj *HSD_WObjAlloc(void) {
    HSD_WObj *wobj;

    wobj = hsdNew(wobjDefaultClass ? wobjDefaultClass : HSD_CLASS_INFO(&hsdWObj));
    if (wobj == NULL) {
        __assert("wobj.c", 0x257, "wobj");
    }
    return wobj;
}

void WObjRelease(void *self) {
    HSD_WObj *wobj = self;

    HSD_RObjRemoveAll(wobj->robj);
    HSD_AObjRemove(wobj->aobj);
    HSD_PARENT_INFO(&hsdWObj)->release(self);
}

void WObjAmnesia(HSD_ClassInfo *info) {
    if (info == wobjDefaultClass) {
        wobjDefaultClass = NULL;
    }
    HSD_PARENT_INFO(&hsdWObj)->amnesia(info);
}

void WObjInfoInit(void) {
    hsdInitClassInfo(&hsdWObj, &hsdObj, "sysdolphin_base_library", "had_wobj", sizeof(HSD_WObjInfo), sizeof(HSD_WObj));
    HSD_CLASS_INFO(&hsdWObj)->release = WObjRelease;
    HSD_CLASS_INFO(&hsdWObj)->amnesia = WObjAmnesia;
    hsdWObj.load = WObjLoad;
    hsdWObj.update = WObjUpdateFunc;
}
