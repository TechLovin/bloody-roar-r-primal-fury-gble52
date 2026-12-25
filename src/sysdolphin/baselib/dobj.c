/* 0x801391C8-0x801398E0. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/pobj.h"
#include "dolphin/os.h"

extern char hsdDObj[];
extern HSD_ClassInfo *dobjDefaultClass;
extern HSD_DObj *dobjCurrent;
extern char lbl_801A53E8[];
extern s32 lbl_801FF030;
extern s32 lbl_801FF038;
extern s32 lbl_801FF03C;

void HSD_DObjSetCurrent(HSD_DObj *dobj) {
    dobjCurrent = dobj;
}

void HSD_DObjSetFlags(HSD_DObj *dobj, u32 flags) {
    if (dobj != NULL) {
        dobj->flags |= flags;
    }
}

void HSD_DObjClearFlags(HSD_DObj *dobj, u32 flags) {
    if (dobj != NULL) {
        dobj->flags &= ~flags;
    }
}

void HSD_DObjAddAnimAll(HSD_DObj *dobj, HSD_MatAnim *matanim, HSD_ShapeAnimDObj *shapeanim) {
    HSD_DObj *d;
    HSD_MatAnim *m;
    HSD_ShapeAnimDObj *s;
    if (dobj == NULL) {
        return;
    }
    for (d = dobj, m = matanim, s = shapeanim; d != NULL;
         d = d->next, m = (m != NULL) ? m->next : NULL, s = (s != NULL) ? s->next : NULL) {
        if (d != NULL) {
            HSD_PObjAddAnimAll(d->pobj, s != NULL ? s->shapeanim : NULL);
            HSD_MObjAddAnim(d->mobj, m);
        }
    }
}

void HSD_DObjReqAnimAllByFlags(HSD_DObj *dobj, u32 flags, f32 frame) {
    HSD_DObj *d;
    if (dobj == NULL) {
        return;
    }
    for (d = dobj; d != NULL; d = d->next) {
        if (d != NULL) {
            HSD_PObjReqAnimAllByFlags(d->pobj, flags, frame);
            HSD_MObjReqAnimByFlags(d->mobj, flags, frame);
        }
    }
}

void HSD_DObjAnimAll(HSD_DObj *dobj) {
    HSD_DObj *d;
    if (dobj != NULL) {
        for (d = dobj; d != NULL; d = d->next) {
            if (d != NULL) {
                HSD_AObjInterpretAnim(d->aobj, d, HSD_DOBJ_METHOD(d)->update);
                HSD_PObjAnimAll(d->pobj);
                HSD_MObjAnim(d->mobj);
            }
        }
    }
}

static inline void HSD_DObjModifyFlags(HSD_DObj *dobj, u32 flags, u32 mask) {
    if (dobj != NULL) {
        dobj->flags = (dobj->flags & ~mask) | (flags & mask);
    }
}

s32 DObjLoad(HSD_DObj *dobj, HSD_DObjDesc *desc) {
    dobj->next = HSD_DObjLoadDesc(desc->next);
    dobj->mobj = HSD_MObjLoadDesc(desc->mobjdesc);
    dobj->pobj = HSD_PObjLoadDesc(desc->pobjdesc);
    if (dobj->mobj != NULL) {
        switch (dobj->mobj->rendermode & 0x60000000) {
        case 0:
            HSD_DObjModifyFlags(dobj, 2, 0xE);
            break;
        case 0x40000000:
            HSD_DObjModifyFlags(dobj, 8, 0xE);
            break;
        case 0x60000000:
            HSD_DObjModifyFlags(dobj, 4, 0xE);
            break;
        default:
            OSReport(lbl_801A53E8, dobj->mobj->rendermode);
            HSD_Panic(&lbl_801FF030, 0x13F, &lbl_801FF038);
            break;
        }
    }
    return 0;
}

HSD_DObj *HSD_DObjLoadDesc(HSD_DObjDesc *desc) {
    HSD_DObj *dobj;
    HSD_ClassInfo *info;

    if (desc == NULL) {
        return NULL;
    }
    if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
        dobj = HSD_DObjAlloc();
    } else {
        dobj = hsdNew(info);
        if (dobj == NULL) {
            __assert(&lbl_801FF030, 0x181, &lbl_801FF03C);
        }
    }
    HSD_DOBJ_METHOD(dobj)->load(dobj, desc);
    return dobj;
}

void HSD_DObjRemoveAll(HSD_DObj *dobj) {
    HSD_DObj *next;
    while (dobj != NULL) {
        next = dobj->next;
        hsdDelete(dobj);
        dobj = next;
    }
}

HSD_DObj *HSD_DObjAlloc(void) {
    HSD_DObj *dobj = hsdNew(dobjDefaultClass != NULL ? dobjDefaultClass : HSD_CLASS_INFO(hsdDObj));
    if (dobj == NULL) {
        __assert(&lbl_801FF030, 0x214, &lbl_801FF03C);
    }
    return dobj;
}

static inline void HSD_DObjResolveRefs(HSD_DObj *dobj, HSD_DObjDesc *desc) {
    if (dobj != NULL && desc != NULL) {
        HSD_PObjResolveRefsAll(dobj->pobj, desc->pobjdesc);
    }
}

void HSD_DObjResolveRefsAll(HSD_DObj *dobj, HSD_DObjDesc *desc) {
    for (; dobj != NULL && desc != NULL; dobj = dobj->next, desc = desc->next) {
        HSD_DObjResolveRefs(dobj, desc);
    }
}

void dobjCountPolygons(HSD_DObj *dobj, s32 *polygons, s32 *vertices) {
    s32 pobj_np;
    s32 pobj_nv;
    s32 np = 0;
    s32 nv = 0;
    while (dobj != NULL) {
        pobjCountPolygons(dobj->pobj, &pobj_np, &pobj_nv);
        dobj = dobj->next;
        np += pobj_np;
        nv += pobj_nv;
    }
    if (polygons != NULL) {
        *polygons = np;
    }
    if (vertices != NULL) {
        *vertices = nv;
    }
}

void HSD_DObjDisp(HSD_DObj *dobj, Mtx vmtx, Mtx pmtx, u32 rendermode) {
    HSD_PObj *pobj;
    u32 no_material;
    HSD_MObjSetCurrent(dobj->mobj);
    no_material = rendermode & 0x4000000;
    if (no_material == 0) {
        HSD_MOBJ_METHOD(dobj->mobj)->setup(dobj->mobj, rendermode);
    }
    for (pobj = dobj->pobj; pobj != NULL; pobj = pobj->next) {
        HSD_POBJ_METHOD(pobj)->disp(pobj, vmtx, pmtx, rendermode);
    }
    if (no_material == 0) {
        HSD_MOBJ_METHOD(dobj->mobj)->unset(dobj->mobj, rendermode);
    }
    HSD_MObjSetCurrent(NULL);
}

void DObjRelease(void *self) {
    HSD_DObj *dobj = self;
    HSD_MObjRemove(dobj->mobj);
    HSD_PObjRemoveAll(dobj->pobj);
    HSD_AObjRemove(dobj->aobj);
    HSD_PARENT_INFO(hsdDObj)->release(self);
}

void DObjAmnesia(HSD_ClassInfo *info) {
    if (info == dobjDefaultClass) {
        dobjDefaultClass = NULL;
    }
    HSD_PARENT_INFO(hsdDObj)->amnesia(info);
}

void DObjInfoInit(void) {
    hsdInitClassInfo(hsdDObj, &hsdClass, hsdDObj + 0xFC, hsdDObj + 0x114, sizeof(HSD_DObjInfo), sizeof(HSD_DObj));
    HSD_CLASS_INFO(hsdDObj)->release = DObjRelease;
    HSD_CLASS_INFO(hsdDObj)->amnesia = DObjAmnesia;
    ((HSD_DObjInfo *) hsdDObj)->disp = HSD_DObjDisp;
    ((HSD_DObjInfo *) hsdDObj)->load = DObjLoad;
}
