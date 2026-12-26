/* 0x801458F8-0x8014683C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/fobj.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/spline.h"

static HSD_ObjAllocData fobjAllocData;

HSD_ObjAllocData *HSD_FObjGetAllocData(void) {
    return &fobjAllocData;
}
void HSD_FObjInitAllocData(void) {
    HSD_ObjAllocInit(&fobjAllocData, 0x30, 4);
}
void HSD_FObjFree(HSD_FObj *fobj);
void HSD_FObjRemove(HSD_FObj *fobj) {
    if (fobj != NULL) {
        HSD_FObjFree(fobj);
    }
}
void HSD_FObjRemoveAll(HSD_FObj *fobj) {
    if (fobj != NULL) {
        HSD_FObjRemoveAll(fobj->next);
        HSD_FObjRemove(fobj);
    }
}
u32 HSD_FObjSetState(HSD_FObj *fobj, u32 state) {
    if (fobj != NULL) {
        fobj->flags = (fobj->flags & 0xF0) | (state & 0xF);
    }
    return state;
}
u32 HSD_FObjGetState(void *obj) {
    HSD_FObj *fobj = obj; /* needs the copy: the functions that inline this have a smaller frame without it */
    if (fobj == NULL) {
        return 0;
    }
    return fobj->flags & 0xF;
}
void HSD_FObjReqAnimAll(HSD_FObj *fobj, f32 frame) {
    if (fobj != NULL) {
        while (fobj != NULL) {
            if (fobj != NULL) {
                fobj->ad = fobj->ad_head;
                fobj->time = (f32) fobj->startframe + frame;
                fobj->op = 0;
                fobj->op_intrp = 0;
                fobj->flags &= ~0x40;
                fobj->nb_pack = 0;
                fobj->fterm = 0;
                fobj->p0 = 0.0f;
                fobj->p1 = 0.0f;
                fobj->d0 = 0.0f;
                fobj->d1 = 0.0f;
                HSD_FObjSetState(fobj, 1);
            }
            fobj = fobj->next;
        }
    }
}
void HSD_FObjStopAnimAll(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func, f32 rate) {
    for (; fobj != NULL; fobj = fobj->next) {
        if (fobj != NULL) {
            if (fobj->op_intrp == 6) {
                HSD_FObjInterpretAnim(fobj, obj, update_func, rate);
            }
            HSD_FObjSetState(fobj, 0);
        }
    }
}
f32 parseFloat(u8 **p, u8 mode) {
    s32 v;
    f32 n;
    s32 d;
    u8 *q;
    if (mode == 0) {
        v = *(*p)++;
        v |= *(*p)++ << 8;
        v |= *(*p)++ << 16;
        v |= *(*p)++ << 24;
        return *(f32 *)&v;
    }
    d = 1 << (mode & 0x1F);
    switch (mode & 0xE0) {
    case 0x60:
        q = *p;
        n = (s8)*q;
        *p = q + 1;
        break;
    case 0x80:
        q = *p;
        n = *q;
        *p = q + 1;
        break;
    case 0x20:
        q = *p;
        n = (s32)((((s8)q[1]) << 8) | q[0]);
        *p = q + 2;
        break;
    case 0x40:
        q = *p;
        n = (s32)((q[1] << 8) | q[0]);
        *p = q + 2;
        break;
    default:
        return 0.0f;
    }
    return n / (f32)d;
}
s32 parsePackInfo(u8 **arg0) {
    s32 var_r5;
    s32 var_r6;
    u8 *temp_r4;
    u8 *temp_r4_4;
    u8 temp_r4_2;
    u8 temp_r4_3;

    temp_r4 = *arg0;
    var_r6 = 3;
    *arg0 = temp_r4 + 1;
    temp_r4_2 = *temp_r4;
    var_r5 = ((temp_r4_2 >> 4U) & 7) + 1;
    if (!(temp_r4_2 & 0x80)) {
        return var_r5;
    }
    do {
        temp_r4_4 = *arg0;
        *arg0 = temp_r4_4 + 1;
        temp_r4_3 = *temp_r4_4;
        var_r5 += (temp_r4_3 & 0x7F) << var_r6;
        var_r6 += 7;
    } while (temp_r4_3 & 0x80);
    return var_r5;
}
void FObjLaunchKeyData(HSD_FObj *fobj) {
    if (!(fobj->flags & 0x40)) {
        return;
    }
    fobj->op_intrp = fobj->op;
    fobj->flags &= ~0x40;
    fobj->flags |= 0x80;
    fobj->p0 = fobj->p1;
}
void FObjUpdateAnim(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func) {
    f32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    f32 val;
    if (update_func == NULL) return;
    switch (fobj->op_intrp) {
    case 6:
        if (fobj->flags & 0x80) {
            val = fobj->p0;
            fobj->flags &= ~0x80;
            break;
        }
        return;
    case 1:
        val = (fobj->time >= (f32) fobj->fterm) ? fobj->p1 : fobj->p0;
        break;
    case 2:
        if (fobj->flags & 0x20) {
            fobj->flags &= ~0x20;
            if (fobj->fterm != 0) {
                fobj->d0 = (fobj->p1 - fobj->p0) / (f32) fobj->fterm;
            } else {
                fobj->d0 = 0.0f;
                fobj->p0 = fobj->p1;
            }
        }
        val = fobj->d0 * fobj->time + fobj->p0;
        break;
    case 3:
    case 4:
    case 5:
        if (fobj->fterm != 0) {
            val = splGetHelmite(1.0 / fobj->fterm, fobj->time, fobj->p0, fobj->p1, fobj->d0, fobj->d1);
        } else {
            val = fobj->p1;
        }
        break;
    default:
        break;
    }
    update_func(obj, fobj->obj_type, &val);
}
enum {
    FOBJ_LOAD_DATA0 = 1,
    FOBJ_LOAD_DATA = 2,
    FOBJ_LOAD_WAIT = 3
};
static u32 FObjLoadWait(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);
    u32 wait;
    s32 shift;
    u8 data;

    HSD_ASSERT("fobj.c", 0x16C, st == FOBJ_LOAD_WAIT);
    if ((u32)(fobj->ad - fobj->ad_head) >= fobj->length) {
        return 6;
    }
    wait = 0;
    shift = 0;
    do {
        data = *fobj->ad++;
        wait |= (data & 0x7F) << shift;
        shift += 7;
    } while (data & 0x80);
    fobj->fterm = wait;
    fobj->flags |= 0x20;
    HSD_FObjSetState(fobj, 2);
    return 2;
}
static inline u32 FObjAnimSPL0(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    HSD_ASSERT("fobj.c", 0x1A7, st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA);
    fobj->p0 = fobj->p1;
    fobj->d0 = fobj->d1;
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    fobj->d1 = 0.0f;
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjAnimSPL(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    HSD_ASSERT("fobj.c", 0x1B9, st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA);
    fobj->p0 = fobj->p1;
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    fobj->d0 = fobj->d1;
    fobj->d1 = parseFloat(&fobj->ad, fobj->frac_slope);
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjAnimSLP(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    HSD_ASSERT("fobj.c", 0x1CC, st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA);
    fobj->d0 = fobj->d1;
    fobj->d1 = parseFloat(&fobj->ad, fobj->frac_slope);
    return HSD_FObjGetState(fobj);
}
static inline u32 FObjAnimKEY(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    HSD_ASSERT("fobj.c", 0x1E9, st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA);
    FObjLaunchKeyData(fobj);
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    fobj->flags |= 0x40;
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjLoadData(HSD_FObj *fobj) {
    u32 st;

    if ((u32)(fobj->ad - fobj->ad_head) >= fobj->length) {
        return 6;
    }
    fobj->op_intrp = fobj->op;
    if (fobj->nb_pack == 0) {
        fobj->op = *fobj->ad & 0xF;
        fobj->nb_pack = parsePackInfo(&fobj->ad);
    }
    fobj->nb_pack--;
    switch (fobj->op) {
    case 1:
        st = HSD_FObjGetState(fobj);
        HSD_ASSERT("fobj.c", 0x17F, st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA);
        fobj->p0 = fobj->p1;
        fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
        if (fobj->op_intrp != 5) {
            fobj->d0 = fobj->d1;
            fobj->d1 = 0.0f;
        }
        return HSD_FObjSetState(fobj, st == FOBJ_LOAD_DATA0 ? 3 : 4);
    case 2:
        st = HSD_FObjGetState(fobj);
        HSD_ASSERT("fobj.c", 0x193, st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA);
        fobj->p0 = fobj->p1;
        fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
        if (fobj->op_intrp != 5) {
            fobj->d0 = fobj->d1;
            fobj->d1 = 0.0f;
        }
        return HSD_FObjSetState(fobj, st == FOBJ_LOAD_DATA0 ? 3 : 4);
    case 3:
        return FObjAnimSPL0(fobj);
    case 4:
        return FObjAnimSPL(fobj);
    case 5:
        return FObjAnimSLP(fobj);
    case 6:
        return FObjAnimKEY(fobj);
    }
    return 0;
}
void HSD_FObjInterpretAnim(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func, f32 rate) {
    f32 fterm = 0.0f;
    u32 state;

    state = fobj != NULL ? HSD_FObjGetState(fobj) : 0;
    if (state == 0) {
        return;
    }
    fobj->time += rate;
    if (fobj->time < 0.0) {
        return;
    }
    for (;;) {
        switch (state) {
        case 6:
            fobj->time += fterm;
            FObjLaunchKeyData(fobj);
            FObjUpdateAnim(fobj, obj, update_func);
            return;
        case 1:
        case 2:
            state = FObjLoadData(fobj);
            break;
        case 3:
            if (fobj->flags & 0x80) {
                FObjUpdateAnim(fobj, obj, update_func);
            }
            state = FObjLoadWait(fobj);
            break;
        case 4:
            if (fobj->fterm <= fobj->time) {
                fterm = fobj->fterm;
                fobj->time -= fobj->fterm;
                HSD_FObjSetState(fobj, state = 3);
                break;
            }
            FObjUpdateAnim(fobj, obj, update_func);
            HSD_FObjSetState(fobj, state = 5);
            return;
        case 5:
            HSD_FObjSetState(fobj, state = 4);
            break;
        case 0:
            return;
        }
    }
}
void HSD_FObjInterpretAnimAll(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func, f32 rate) {
    HSD_FObj *p;
    for (p = fobj; p != NULL; p = p->next) {
        HSD_FObjInterpretAnim(p, obj, update_func, rate);
    }
}
HSD_FObj *HSD_FObjLoadDesc(HSD_FObjDesc *desc) {
    HSD_FObj *fobj;

    if (desc != NULL) {
        fobj = HSD_FObjAlloc();
        fobj->next = HSD_FObjLoadDesc(desc->next);
        fobj->startframe = (s16)desc->startframe;
        fobj->obj_type = desc->obj_type;
        fobj->frac_value = desc->frac_value;
        fobj->frac_slope = desc->frac_slope;
        fobj->ad_head = desc->ad;
        fobj->length = desc->length;
        fobj->flags = 0;
        return fobj;
    }
    return NULL;
}
HSD_FObj *HSD_FObjAlloc(void) {
    HSD_FObj *new = HSD_ObjAlloc(&fobjAllocData);
    HSD_ASSERT("fobj.c", 0x2F3, new);
    memset(new, 0, sizeof(HSD_FObj));
    return new;
}
void HSD_FObjFree(HSD_FObj *fobj) {
    HSD_ObjFree(&fobjAllocData, fobj);
}