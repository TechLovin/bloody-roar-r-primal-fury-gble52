/* 0x8013F4C8-0x8014070C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/fobj.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/wobj.h"

extern HSD_ObjAllocData aobjAllocData;
extern s32 aobjEndedCount;
extern s32 aobjRunningCount;
extern s32 lbl_801FF0C0;

static inline int visible_8013FD34(HSD_JObj *jobj) {
    if (jobj->flags & 0x4020) return 0;
    return 1;
}

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;
extern void *__va_arg(va_list, int);

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))

#define va_arg(ap, t) (*((t *)__va_arg(ap, _var_arg_typeof(t))))

typedef struct FBNode {
    u8 pad0[4];
    struct FBNode *next;
    struct FBNode *child;
    struct FBNode *list;
    void *f10;
    void *f14;
    void *f18;
    u8 pad1c[0x64 - 0x1C];
    void *f64;
} FBNode;
void HSD_AObjInitAllocData(void) {
    HSD_ObjAllocInit(&aobjAllocData, sizeof(HSD_AObj), 4);
}

HSD_ObjAllocData *HSD_AObjGetAllocData(void) {
    return &aobjAllocData;
}

void HSD_AObjInitEndCallBack(void) {
    aobjEndedCount = 0;
    aobjRunningCount = 0;
}

typedef struct AObjCallback {
    struct AObjCallback *next;
    void (*func)(void);
} AObjCallback;

void HSD_AObjInvokeCallBacks(void) {
    extern AObjCallback *aobjCallbacks;
    AObjCallback *callback;
    void (*func)(void);
    if (aobjEndedCount != 0 && aobjRunningCount == 0) {
        for (callback = aobjCallbacks; callback != NULL; callback = callback->next) {
            func = callback->func;
            func();
        }
    }
}

void HSD_AObjReqAnim(HSD_AObj *aobj, f32 frame) {
    if (aobj != NULL) {
        aobj->curr_frame = frame;
        aobj->flags = (aobj->flags & ~0x40000000) | 0x08000000;
        HSD_FObjReqAnimAll(aobj->fobj, frame);
    }
}

static inline void HSD_AObjStopAnim(HSD_AObj *aobj, void *obj, HSD_ObjUpdateFunc update_func) {
    if (aobj != NULL) {
        HSD_FObjStopAnimAll(aobj->fobj, obj, update_func, aobj->framerate);
        aobj->flags |= 0x40000000;
    }
}

void HSD_AObjInterpretAnim(HSD_AObj *aobj, void *obj, HSD_ObjUpdateFunc update_func) {
    f32 rate;

    if (aobj == NULL || (aobj->flags & 0x40000000)) {
        return;
    }
    if (aobj->flags & 0x08000000) {
        aobj->flags &= ~0x08000000;
        rate = 0.0f;
    } else {
        rate = aobj->framerate;
        aobj->curr_frame += rate;
    }
    if ((aobj->flags & 0x20000000) && aobj->end_frame <= aobj->curr_frame) {
        if (aobj->rewind_frame < aobj->end_frame) {
            f32 length;
            HSD_FObjStopAnimAll(aobj->fobj, obj, update_func, rate);
            length = aobj->end_frame - aobj->rewind_frame;
            aobj->curr_frame = aobj->rewind_frame + aobjFmod(aobj->curr_frame - aobj->rewind_frame, length);
            HSD_FObjReqAnimAll(aobj->fobj, aobj->curr_frame);
        } else {
            aobj->curr_frame = aobj->end_frame;
        }
        rate = 0.0f;
        aobj->flags |= 0x04000000;
    } else {
        aobj->flags &= ~0x04000000;
    }
    if (aobj->flags & 0x10000000) {
        HSD_FObjInterpretAnimAll(aobj->fobj, obj, NULL, rate);
    } else {
        HSD_FObjInterpretAnimAll(aobj->fobj, obj, update_func, rate);
    }
    if (!(aobj->flags & 0x20000000) && aobj->end_frame <= aobj->curr_frame) {
        HSD_AObjStopAnim(aobj, obj, update_func);
    }
    if (aobj->flags & 0x40000000) {
        aobjEndedCount++;
    } else {
        aobjRunningCount++;
    }
}

f32 aobjFmod(f32 x, f32 m) {
    s64 i;
    if (__fabsf(m) > __fabsf(x)) {
        return x;
    }
    i = x / m;
    return x - m * (f32)i;
}

extern u8 lbl_801A5EF0[];
extern u8 lbl_801A5EFC[];

static inline void ref_INC(void *o) {
    if (o != NULL) {
        HSD_OBJ(o)->ref_count++;
        if (HSD_OBJ(o)->ref_count == HSD_OBJ_NOREF) {
            __assert(lbl_801A5EF0, 0x5D, lbl_801A5EFC);
        }
    }
}

static inline void HSD_AObjSetFlags(HSD_AObj *aobj, u32 flags) {
    if (aobj != NULL) {
        flags &= 0x30000000;
        aobj->flags |= flags;
    }
}

static inline void HSD_AObjSetFObj(HSD_AObj *aobj, HSD_FObj *fobj) {
    if (aobj != NULL) {
        if (aobj->fobj != NULL) {
            HSD_FObjRemoveAll(aobj->fobj);
        }
        aobj->fobj = fobj;
    }
}

static inline void HSD_AObjSetHSDObj(HSD_AObj *aobj, void *obj) {
    if (aobj != NULL) {
        if (aobj->hsd_obj != NULL) {
            HSD_JObjUnref(aobj->hsd_obj);
        }
        aobj->hsd_obj = obj;
    }
}

HSD_AObj *HSD_AObjLoadDesc(HSD_AObjDesc *desc) {
    HSD_AObj *aobj;
    void *r;
    void *obj;
    if (desc != NULL) {
        aobj = HSD_AObjAlloc();
        HSD_AObjSetFlags(aobj, desc->flags);
        HSD_AObjSetRewindFrame(aobj, 0.0f);
        HSD_AObjSetEndFrame(aobj, desc->end_frame);
        r = HSD_FObjLoadDesc(desc->fobjdesc);
        HSD_AObjSetFObj(aobj, r);
        if (desc->obj_id != NULL) {
            obj = HSD_IDGetDataFromTable(NULL, (u32) desc->obj_id, NULL);
            r = obj;
            if (obj != NULL) {
                ref_INC(obj);
            } else {
                r = HSD_JObjLoadJoint(desc->obj_id);
            }
            HSD_AObjSetHSDObj(aobj, r);
        }
        return aobj;
    }
    return NULL;
}

void HSD_AObjRemove(HSD_AObj *aobj) {
    if (aobj != NULL) {
        HSD_AObjSetFObj(aobj, NULL);
        HSD_AObjSetHSDObj(aobj, NULL);
        HSD_AObjFree(aobj);
    }
}

HSD_AObj *HSD_AObjAlloc(void) {
    extern M2C_UNK lbl_801FF0C8;
    HSD_AObj *aobj = HSD_ObjAlloc(&aobjAllocData);
    if (aobj == NULL) {
        __assert(&lbl_801FF0C0, 0x1E9, &lbl_801FF0C8);
    }
    memset(aobj, 0, sizeof(HSD_AObj));
    aobj->flags = 0x40000000;
    aobj->framerate = 1.0f;
    return aobj;
}

void HSD_AObjFree(HSD_AObj *aobj) {
    if (aobj != NULL) {
        HSD_ObjFree(&aobjAllocData, aobj);
    }
}

#pragma push
#pragma dont_inline off
void callbackForeachFunc(void *a, void *b, s32 c, HSD_ForeachAnimFunc fn, s32 idx, s32 args) {
    switch (idx) {
    case 0: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 1: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 2: ((void (*)(void *, s32, s32))fn)(a, *(s32 *)args, c); break;
    case 3: ((void (*)(void *, void *, s32))fn)(a, *(void **)args, c); break;
    case 4: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 8: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 5: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 6: ((void (*)(void *, void *, s32))fn)(a, b, *(s32 *)args); break;
    case 7: ((void (*)(void *, void *, s32))fn)(a, b, *(s32 *)args); break;
    case 9: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 10: ((void (*)(void *, void *, s32, s32))fn)(a, b, c, *(s32 *)args); break;
    case 11: ((void (*)(void *, void *, s32, s32))fn)(a, b, c, *(s32 *)args); break;
    }
}
#pragma pop

extern char lbl_801FF0CC;

void TObjForeachAnim(FBNode *tobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    for (; tobj != NULL; tobj = tobj->child) {
        if ((mask & 0x400) && tobj->f64 != NULL) callbackForeachFunc(tobj->f64, tobj, 11, func, type, arg);
    }
}

void RObjForeachAnim(HSD_RObj *robj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    for (; robj != NULL; robj = robj->next) {
        if ((mask & 0x200) && robj->aobj != NULL) callbackForeachFunc(robj->aobj, robj, 10, func, type, arg);
    }
}

static inline void MObjForeachAnim(FBNode *mobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    if (mobj != NULL) {
        if ((mask & 0x80) && mobj->f14 != NULL) callbackForeachFunc(mobj->f14, mobj, 8, func, type, arg);
        TObjForeachAnim(mobj->child, mask, func, type, arg);
    }
}

static inline void PObjForeachAnim(FBNode *pobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    for (; pobj != NULL; pobj = pobj->next) {
        if ((mask & 0x100) && pobj->f18 != NULL) callbackForeachFunc(pobj->f18, pobj, 9, func, type, arg);
    }
}

void DObjForeachAnim(FBNode *dobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    for (; dobj != NULL; dobj = dobj->next) {
        if ((mask & 4) && dobj->f10 != NULL) callbackForeachFunc(dobj->f10, dobj, 3, func, type, arg);
        MObjForeachAnim(dobj->child, mask, func, type, arg);
        PObjForeachAnim(dobj->list, mask, func, type, arg);
    }
}

void JObjForeachAnim(HSD_JObj *jobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    if (jobj == NULL) __assert(&lbl_801FF0C0, 0x2CB, &lbl_801FF0CC);
    if ((mask & 0x20) && jobj->aobj != NULL) callbackForeachFunc(jobj->aobj, jobj, 6, func, type, arg);
    if (visible_8013FD34(jobj)) DObjForeachAnim(jobj->u.dobj, mask, func, type, arg);
    RObjForeachAnim(jobj->robj, mask, func, type, arg);
    if (!(jobj->flags & 0x1000)) {
        for (jobj = jobj->child; jobj != NULL; jobj = jobj->next) JObjForeachAnim(jobj, mask, func, type, arg);
    }
}

typedef struct AnimCObj {
    char pad0[0x24];
    HSD_WObj *eye;
    HSD_WObj *interest;
    char pad2C[0x58];
    void *aobj;
} AnimCObj;

static inline void WObjForeachAnim(HSD_WObj *wobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    if (wobj != NULL) {
        if ((mask & 0x800) && wobj->aobj != NULL) callbackForeachFunc(wobj->aobj, wobj, 12, func, type, arg);
        RObjForeachAnim(wobj->robj, mask, func, type, arg);
    }
}

static inline void LObjForeachAnim(HSD_LObj *lobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    for (; lobj != NULL; lobj = lobj->next) {
        if ((mask & 0x40) && lobj->aobj != NULL) callbackForeachFunc(lobj->aobj, lobj, 7, func, type, arg);
        WObjForeachAnim(lobj->position, mask, func, type, arg);
        WObjForeachAnim(lobj->interest, mask, func, type, arg);
    }
}

static inline void CObjForeachAnim(AnimCObj *cobj, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    if (cobj != NULL) {
        if ((mask & 2) && cobj->aobj != NULL) callbackForeachFunc(cobj->aobj, cobj, 2, func, type, arg);
        WObjForeachAnim(cobj->eye, mask, func, type, arg);
        WObjForeachAnim(cobj->interest, mask, func, type, arg);
    }
}

static inline void FogForeachAnim(HSD_Fog *fog, s32 mask, HSD_ForeachAnimFunc func, s32 type, s32 arg) {
    if ((mask & 0x10) && fog != NULL && fog->aobj != NULL) callbackForeachFunc(fog->aobj, fog, 5, func, type, arg);
}

#pragma push
#pragma dont_inline off
void HSD_ForeachAnim(void *obj, u32 type, s32 mask, HSD_ForeachAnimFunc func, u32 arg_type, ...) {
    va_list ap;
    union { f32 f; s32 i; } arg;
    if (obj == NULL) return;
    va_start(ap, arg_type);
    switch (arg_type) {
    case 1: case 5: case 9:
        arg.f = va_arg(ap, f64);
        break;
    case 2: case 6: case 10:
        arg.i = va_arg(ap, s32);
        break;
    case 3: case 7: case 11:
        arg.i = va_arg(ap, s32);
        break;
    case 0: case 4: case 8:
        break;
    default:
        HSD_Panic(&lbl_801FF0C0, 0x33a, "unexpected argument format.\n");
        break;
    }
    switch (type) {
    case 6:
        JObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 3:
        DObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 8:
        MObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 9:
        PObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 11:
        TObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 7:
        LObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 2:
        CObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 10:
        RObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 12:
        WObjForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    case 5:
        FogForeachAnim(obj, mask, func, arg_type, (s32)&arg);
        break;
    default:
        HSD_Panic(&lbl_801FF0C0, 0x35e, "unexpected type of object.\n");
        break;
    }
}
#pragma pop

void HSD_AObjSetRewindFrame(HSD_AObj *aobj, f32 frame) {
    if (aobj != NULL) {
        aobj->rewind_frame = frame;
    }
}

void HSD_AObjSetEndFrame(HSD_AObj *aobj, f32 frame) {
    if (aobj != NULL) {
        aobj->end_frame = frame;
    }
}
