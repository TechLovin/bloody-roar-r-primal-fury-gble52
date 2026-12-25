/* 0x8013DFC0-0x8013F4C8. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "sysdolphin/baselib/texp.h"
#include "sysdolphin/baselib/tobj.h"
#include "string.h"

extern char hsdMObj[];
extern HSD_ClassInfo *mobjDefaultClass;
extern HSD_MObj *mobjCurrent;
extern HSD_TObj *mobjShadowTObjs;
extern HSD_TObj *mobjToonTObj;
extern char lbl_801A5E30[];
extern char lbl_801FF098;
extern char lbl_801FF0A0;
extern char lbl_801FF0A5;
extern char lbl_801FF0A8;
extern s32 lbl_801FF0B0;
extern s32 lbl_801FF0B4;

void HSD_MObjSetCurrent(HSD_MObj *mobj) {
    mobjCurrent = mobj;
}

u32 fn_8013DFC8(HSD_MObj *mobj) {
    if (mobj != NULL) {
        return mobj->rendermode;
    }
    return 0;
}

void HSD_MObjSetFlags(HSD_MObj *mobj, u32 flags) {
    if (mobj != NULL) {
        mobj->rendermode |= flags;
    }
}

void HSD_MObjAddAnim(HSD_MObj *mobj, HSD_MatAnim *matanim) {
    if (mobj != NULL && matanim != NULL) {
        if (mobj->aobj != NULL) {
            HSD_AObjRemove(mobj->aobj);
        }
        mobj->aobj = HSD_AObjLoadDesc(matanim->aobjdesc);
        HSD_TObjAddAnimAll(mobj->tobj, matanim->texanim);
    }
}

void HSD_MObjReqAnimByFlags(HSD_MObj *mobj, u32 flags, f32 frame) {
    if (mobj != NULL) {
        if (flags & 4) {
            HSD_AObjReqAnim(mobj->aobj, frame);
        }
        HSD_TObjReqAnimAllByFlags(mobj->tobj, flags, frame);
    }
}

void MObjUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_MObj *mobj = obj;
    if (mobj == NULL) {
        return;
    }
    switch (type) {
    case 1:
        mobj->mat->ambient.r = 255.0 * *val;
        break;
    case 2:
        mobj->mat->ambient.g = 255.0 * *val;
        break;
    case 3:
        mobj->mat->ambient.b = 255.0 * *val;
        break;
    case 4:
        mobj->mat->diffuse.r = 255.0 * *val;
        break;
    case 5:
        mobj->mat->diffuse.g = 255.0 * *val;
        break;
    case 6:
        mobj->mat->diffuse.b = 255.0 * *val;
        break;
    case 10:
        mobj->mat->alpha = 1.0f - *val;
        break;
    case 7:
        mobj->mat->specular.r = 255.0 * *val;
        break;
    case 8:
        mobj->mat->specular.g = 255.0 * *val;
        break;
    case 9:
        mobj->mat->specular.b = 255.0 * *val;
        break;
    case 11:
        if (mobj->pe != NULL) {
            mobj->pe->ref0 = 255.0 * *val;
        }
        break;
    case 12:
        if (mobj->pe != NULL) {
            mobj->pe->ref1 = 255.0 * *val;
        }
        break;
    case 13:
        if (mobj->pe != NULL) {
            mobj->pe->dst_alpha = 255.0 * *val;
        }
        break;
    case 0:
        break;
    }
}

void HSD_MObjAnim(HSD_MObj *mobj) {
    if (mobj != NULL) {
        HSD_AObjInterpretAnim(mobj->aobj, mobj, HSD_MOBJ_METHOD(mobj)->update);
        HSD_TObjAnimAll(mobj->tobj);
    }
}

s32 MObjLoad(HSD_MObj *mobj, HSD_MObjDesc *desc) {
    mobj->rendermode = desc->rendermode;
    mobj->tobj = HSD_TObjLoadDesc(desc->texdesc);
    mobj->mat = HSD_MaterialAlloc();
    memcpy(mobj->mat, desc->mat, sizeof(HSD_Material));
    mobj->rendermode |= 0x1000;
    if (desc->pedesc != NULL) {
        mobj->pe = hsdAllocMemPiece(sizeof(HSD_PEDesc));
        memcpy(mobj->pe, desc->pedesc, sizeof(HSD_PEDesc));
    }
    mobj->aobj = NULL;
    return 0;
}

HSD_MObj *HSD_MObjLoadDesc(HSD_MObjDesc *desc) {
    extern void HSD_MObjCompileTev(HSD_MObj *mobj);
    HSD_MObj *mobj;
    HSD_ClassInfo *info;

    if (desc != NULL) {
        if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
            mobj = HSD_MObjAlloc();
        } else {
            mobj = hsdNew(info);
            if (mobj == NULL) {
                __assert(&lbl_801FF098, 0x15D, &lbl_801FF0A0);
            }
        }
        HSD_MOBJ_METHOD(mobj)->load(mobj, desc);
        HSD_MObjCompileTev(mobj);
        return mobj;
    }
    return NULL;
}

HSD_TExp *MObjMakeTExp(HSD_MObj *mobj, HSD_TObj *tobj_top, HSD_TExp **list) {
    HSD_TExp *diff;
    HSD_TExp *spec;
    HSD_TExp *ext;
    HSD_TExp *alpha;
    int pad;
    HSD_TObj *tobj;
    HSD_TExp *cnst;
    u32 use_ras;
    int mode;
    HSD_TExp *texp;
    HSD_TObj *toon;
    int done;
    int kind;
    toon = NULL;
    done = 0;
    if (list == NULL) {
        __assert(&lbl_801FF098, 0x173, &lbl_801FF0A8);
    }
    *list = NULL;
    for (tobj = tobj_top; tobj != NULL; tobj = tobj->next) {
        if ((tobj->flags & 0xF) == 4) toon = tobj;
    }
    mode = mobj->rendermode & 3;
    if (mode == 0) mode = 1;
    kind = mobj->rendermode & 0x6000;
    if (kind == 0) kind = mode << 13;
    texp = HSD_TExpTev(list);
    if (mobj->rendermode & 4) {
        switch (mode) {
        case 2:
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 8, NULL);
            break;
        default:
            cnst = HSD_TExpCnst(&mobj->mat->diffuse, 1, 0, list);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, cnst);
            break;
        }
        switch (kind) {
        case 0x4000:
            cnst = HSD_TExpCnst(&lbl_801FF0A5, 6, 0, list);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 6, cnst);
            break;
        default:
            cnst = HSD_TExpCnst(&mobj->mat->alpha, 6, 3, list);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 6, cnst);
            break;
        }
    } else {
        switch (mode) {
        case 1:
            cnst = HSD_TExpCnst(&mobj->mat->diffuse, 1, 0, list);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, cnst);
            break;
        case 2:
            HSD_TExpOrder(texp, toon, 4);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, toon != NULL ? HSD_TEXP_TEX : HSD_TEXP_RAS);
            break;
        default:
            cnst = HSD_TExpCnst(&mobj->mat->diffuse, 1, 0, list);
            HSD_TExpOrder(texp, toon, 4);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 1, toon != NULL ? HSD_TEXP_TEX : HSD_TEXP_RAS, 7, NULL, 7, NULL, 1, cnst);
            break;
        }
        switch (kind) {
        case 0x2000:
            cnst = HSD_TExpCnst(&mobj->mat->alpha, 6, 3, list);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 6, cnst);
            break;
        case 0x4000:
            HSD_TExpOrder(texp, toon, 4);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 5, HSD_TEXP_RAS);
            break;
        default:
            cnst = HSD_TExpCnst(&mobj->mat->alpha, 6, 3, list);
            HSD_TExpOrder(texp, toon, 4);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 5, HSD_TEXP_RAS, 6, cnst, 7, NULL);
            break;
        }
    }
    diff = texp;
    alpha = texp;
    for (tobj = tobj_top; tobj != NULL; tobj = tobj->next) {
        if ((tobj->flags & 0x50) && tobj->id != GX_TEXMAP_NULL) {
            HSD_TOBJ_METHOD(tobj)->make_texp(tobj, 0x50, 0, &diff, &alpha, list);
        }
    }
    done |= 0x50;
    if (mobj->rendermode & 4) {
        use_ras = kind & 0x4000;
        if (use_ras) {
            texp = HSD_TExpTev(list);
            HSD_TExpOrder(texp, NULL, 5);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, diff);
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 5, alpha, 7, NULL, 5, HSD_TEXP_RAS, 7, NULL);
            diff = texp;
            alpha = texp;
        }
        texp = HSD_TExpTev(list);
        if (toon != NULL) {
            HSD_TExpOrder(texp, toon, 4);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 1, diff, 1, HSD_TEXP_TEX, 7, NULL);
        } else {
            HSD_TExpOrder(texp, NULL, 4);
            HSD_TExpColorOp(texp, 0, 0, 0, 1);
            HSD_TExpColorIn(texp, 7, NULL, 1, diff, 1, HSD_TEXP_RAS, 7, NULL);
        }
        diff = texp;
        if (use_ras) {
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 7, NULL, 5, alpha, 5, HSD_TEXP_RAS, 7, NULL);
        } else {
            HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
            HSD_TExpAlphaIn(texp, 5, alpha, 7, NULL, 5, HSD_TEXP_RAS, 7, NULL);
        }
        alpha = texp;
    }
    if (mobj->rendermode & 8) {
        cnst = HSD_TExpCnst(&mobj->mat->specular, 1, 0, list);
        texp = HSD_TExpTev(list);
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, cnst);
        spec = texp;
        for (tobj = tobj_top; tobj != NULL; tobj = tobj->next) {
            if ((tobj->flags & 0x20) && tobj->id != GX_TEXMAP_NULL) {
                HSD_TOBJ_METHOD(tobj)->make_texp(tobj, 0x20, done, &spec, &alpha, list);
            }
        }
        done |= 0x20;
        texp = HSD_TExpTev(list);
        HSD_TExpOrder(texp, NULL, 5);
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 7, NULL, 1, spec, 1, HSD_TEXP_RAS, 7, NULL);
        spec = texp;
        texp = HSD_TExpTev(list);
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 1, spec, 7, NULL, 7, NULL, 1, diff);
        diff = texp;
    }
    ext = diff;
    for (tobj = tobj_top; tobj != NULL; tobj = tobj->next) {
        if ((tobj->flags & 0x80) && tobj->id != GX_TEXMAP_NULL) {
            HSD_TOBJ_METHOD(tobj)->make_texp(tobj, 0x80, done, &ext, &alpha, list);
        }
    }
    if (ext != alpha || HSD_TExpGetType(ext) != 1 || HSD_TExpGetType(alpha) != 1) {
        texp = HSD_TExpTev(list);
        HSD_TExpColorOp(texp, 0, 0, 0, 1);
        HSD_TExpColorIn(texp, 7, NULL, 7, NULL, 7, NULL, 1, ext);
        HSD_TExpAlphaOp(texp, 0, 0, 0, 1);
        HSD_TExpAlphaIn(texp, 7, NULL, 7, NULL, 7, NULL, 5, alpha);
        return texp;
    }
    return ext;
}

void HSD_MObjCompileTev(HSD_MObj *mobj) {
    HSD_TObj **link = NULL;
    HSD_TObj *tobj;
    HSD_TExp *texp;
    if (mobj != NULL) {
        if (mobj->tevdesc != NULL) {
            HSD_TExpFreeTevDesc(mobj->tevdesc);
            mobj->tevdesc = NULL;
        }
        if (mobj->texp != NULL) {
            HSD_TExpFreeList(mobj->texp, 7, 1);
            mobj->texp = NULL;
        }
        tobj = mobj->tobj;
        if ((mobj->rendermode & 0x4000000) && mobjShadowTObjs != NULL) {
            link = &tobj;
            while (*link != NULL) {
                link = &(*link)->next;
            }
            *link = mobjShadowTObjs;
        }
        if ((mobj->rendermode & 0x1000) && mobjToonTObj != NULL && mobjToonTObj->imagedesc != NULL) {
            mobjToonTObj->next = tobj;
            tobj = mobjToonTObj;
        }
        HSD_TObjAssignResources(tobj);
        texp = HSD_MOBJ_METHOD(mobj)->make_texp(mobj, tobj, &mobj->texp);
        HSD_TExpCompile(texp, &mobj->tevdesc, &mobj->texp);
        if (link != NULL) {
            *link = NULL;
        }
    }
}

void MObjSetupTev(HSD_MObj *mobj, HSD_TObj *tobj, u32 rendermode) {
    if (mobj->tevdesc == NULL) {
        __assert(&lbl_801FF098, 0x306, lbl_801A5E30);
    }
    HSD_TExpSetupTev(mobj->tevdesc, mobj->texp);
    HSD_TObjSetupVolatileTev(tobj, rendermode);
}

void HSD_MObjSetup(HSD_MObj *mobj, u32 unusedRendermode) {
    HSD_TObj *tobj;
    HSD_TObj **link;
    u32 rendermode;
    HSD_StateInitTev();
    rendermode = mobj->rendermode;
    HSD_SetMaterialColor(mobj->mat->ambient, mobj->mat->diffuse, mobj->mat->specular, mobj->mat->alpha);
    if (rendermode & 8) {
        HSD_SetMaterialShininess(mobj->mat->shininess);
    }
    link = NULL;
    tobj = mobj->tobj;
    if ((rendermode & 0x4000000) && mobjShadowTObjs != NULL) {
        link = &tobj;
        while (*link != NULL) {
            link = &(*link)->next;
        }
        *link = mobjShadowTObjs;
    }
    if ((rendermode & 0x1000) && mobjToonTObj != NULL && mobjToonTObj->imagedesc != NULL) {
        mobjToonTObj->next = tobj;
        tobj = mobjToonTObj;
    }
    HSD_TObjSetup(tobj);
    HSD_TObjSetupTextureCoordGen(tobj);
    HSD_MOBJ_METHOD(mobj)->setup_tev(mobj, tobj, rendermode);
    HSD_SetupRenderModeWithCustomPE(rendermode, mobj->pe);
    if (link != NULL) {
        *link = NULL;
    }
}

void HSD_MObjUnset(HSD_MObj *mobj, u32 rendermode) {
    HSD_TObjSetup(NULL);
}

void HSD_MObjRemove(HSD_MObj *mobj) {
    hsdDelete(mobj);
}

HSD_MObj *HSD_MObjAlloc(void) {
    HSD_MObj *mobj = hsdNew(mobjDefaultClass != NULL ? mobjDefaultClass : HSD_CLASS_INFO(hsdMObj));
    if (mobj == NULL) {
        __assert(&lbl_801FF098, 0x432, &lbl_801FF0A0);
    }
    return mobj;
}

HSD_Material *HSD_MaterialAlloc(void) {
    HSD_Material *mat = hsdAllocMemPiece(sizeof(HSD_Material));
    if (mat == NULL) {
        __assert(&lbl_801FF098, 0x44E, &lbl_801FF0B0);
    }
    memset(mat, 0, sizeof(HSD_Material));
    mat->alpha = 1.0f;
    return mat;
}

void HSD_MObjAddShadowTexture(HSD_TObj *tobj) {
    HSD_TObj *p;
    if (tobj == NULL) {
        __assert(&lbl_801FF098, 0x47D, &lbl_801FF0B4);
    }
    for (p = mobjShadowTObjs; p != NULL; p = p->next) {
        if (p == tobj) {
            return;
        }
    }
    tobj->next = mobjShadowTObjs;
    mobjShadowTObjs = tobj;
}

/* Removes one shadow texture, or all of them. */
void HSD_MObjDeleteShadowTexture(HSD_TObj *tobj) {
    HSD_TObj **link;
    if (tobj != NULL) {
        for (link = &mobjShadowTObjs; *link != NULL; link = &(*link)->next) {
            if (*link == tobj) {
                *link = tobj->next;
                tobj->next = NULL;
                return;
            }
        }
    } else {
        while (mobjShadowTObjs != NULL) {
            HSD_TObj **next = &mobjShadowTObjs->next;
            HSD_TObj *rest = *next;
            *next = NULL;
            mobjShadowTObjs = rest;
        }
    }
}

void MObjRelease(void *self) {
    HSD_MObj *mobj = self;
    HSD_AObjRemove(mobj->aobj);
    hsdFreeMemPiece(mobj->mat, sizeof(HSD_Material));
    HSD_TObjRemoveAll(mobj->tobj);
    if (mobj->tevdesc != NULL) {
        HSD_TExpFreeTevDesc(mobj->tevdesc);
    }
    if (mobj->texp != NULL) {
        HSD_TExpFreeList(mobj->texp, 7, 1);
    }
    if (mobj->pe != NULL) {
        hsdFreeMemPiece(mobj->pe, sizeof(HSD_PEDesc));
    }
    HSD_PARENT_INFO(hsdMObj)->release(self);
}

void MObjAmnesia(HSD_ClassInfo *info) {
    if (info == mobjDefaultClass) {
        mobjDefaultClass = NULL;
    }
    if (info == HSD_CLASS_INFO(hsdMObj)) {
        mobjToonTObj = NULL;
        mobjShadowTObjs = NULL;
    }
    HSD_PARENT_INFO(hsdMObj)->amnesia(info);
}

void MObjInfoInit(void) {
    hsdInitClassInfo(hsdMObj, &hsdClass, hsdMObj + 0x148, hsdMObj + 0x160, sizeof(HSD_MObjInfo), sizeof(HSD_MObj));
    HSD_CLASS_INFO(hsdMObj)->release = MObjRelease;
    HSD_CLASS_INFO(hsdMObj)->amnesia = MObjAmnesia;
    ((HSD_MObjInfo *) hsdMObj)->setup = HSD_MObjSetup;
    ((HSD_MObjInfo *) hsdMObj)->unset = HSD_MObjUnset;
    ((HSD_MObjInfo *) hsdMObj)->load = MObjLoad;
    ((HSD_MObjInfo *) hsdMObj)->make_texp = MObjMakeTExp;
    ((HSD_MObjInfo *) hsdMObj)->setup_tev = MObjSetupTev;
    ((HSD_MObjInfo *) hsdMObj)->update = MObjUpdateFunc;
}
