/* 0x80149B84-0x8014DDDC. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/spline.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "math.h"
#include "string.h"

void JObjInfoInit(void);

static HSD_JObjInfo hsdJObj = { JObjInfoInit };

typedef union HSD_ObjData {
    f32 fv;
    s32 iv;
    Vec p;
} HSD_ObjData;

typedef struct JObjUserCallback {
    struct JObjUserCallback *next;
    void (*func)(HSD_JObj *, s32, f32);
} JObjUserCallback;


static const Vec lbl_8017B2E8 = { 1.0f, 1.0f, 1.0f };
static const Vec lbl_8017B2F4 = { 0.0f, 0.0f, 0.0f };
static const Vec lbl_8017B300 = { 1.0f, 1.0f, 1.0f };
static HSD_ClassInfo *jobjDefaultClass;
static JObjUserCallback *jobjUserCallbacks;
static HSD_JObjDPtclCallback jobjDPtclCallback;
static HSD_JObjSoundCallback jobjSoundCallback;
static HSD_JObjPtclTargetCallback jobjPtclTargetCallback;
static HSD_JObj *jobjCurrent;

/* object.h inlines. strings is this file's data, which holds its copies of the header's strings. */
static inline void ref_INC(void *o) {
    if (o != NULL) {
        HSD_OBJ(o)->ref_count++;
        if (HSD_OBJ(o)->ref_count == HSD_OBJ_NOREF) {
            __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
        }
    }
}

static inline int ref_CNT(void *o) {
    if (HSD_OBJ(o)->ref_count == HSD_OBJ_NOREF) {
        return -1;
    }
    return HSD_OBJ(o)->ref_count;
}

#define union_type_dobj(jobj) ((jobj)->flags & 0x4020 ? FALSE : TRUE)

static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    if (jobj == NULL) {
        __assert("jobj.h", 0x232, "jobj");
    }
    return !(jobj->flags & 0x800000) && (jobj->flags & 0x40);
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj != NULL) {
        if (HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj != NULL && !HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline int union_type_ptcl(HSD_JObj *jobj) {
    return jobj->flags & 0x20 ? TRUE : FALSE;
}

static inline int union_type_spline(HSD_JObj *jobj) {
    return jobj->flags & 0x4000 ? TRUE : FALSE;
}

static inline HSD_JObj *jobjLoadJointSub(HSD_Joint *joint, HSD_JObj *parent) {
    HSD_ClassInfo *info;
    HSD_JObj *jobj;
    if (joint == NULL) {
        return NULL;
    }
    if (joint->class_name == NULL || (info = hsdSearchClassInfo(joint->class_name)) == NULL) {
        jobj = HSD_JObjAlloc();
    } else {
        jobj = hsdNew(info);
        if (jobj == NULL) {
            __assert("jobj.c", 0x3C3, "jobj");
        }
    }
    HSD_JOBJ_METHOD(jobj)->load(jobj, joint, parent);
    return jobj;
}

static inline BOOL jobjHasScale(HSD_JObj *jobj) {
    BOOL result = FALSE;
    if (jobj != NULL && jobj->scl != NULL) {
        result = TRUE;
    }
    return result;
}

void HSD_JObjCheckDepend(HSD_JObj *jobj) {
    if (jobj == NULL) {
        return;
    }
    /* needs a switch: with an if the branch around the default case is missing */
    switch (HSD_JObjMtxIsDirty(jobj)) {
    case FALSE:
        if (jobj->flags & 0x800000) {
            if (!(jobj->flags & 0x1000000) && jobj->parent != NULL && HSD_JObjMtxIsDirty(jobj->parent)) {
                jobj->flags |= 0x40;
            }
        } else if ((jobj->parent != NULL && (jobj->parent->flags & 0x40)) || (jobj->flags & 0x600000) == 0x200000 ||
                   (jobj->flags & 0x600000) == 0x400000 || (jobj->flags & 0x600000) == 0x600000 || jobj->robj != NULL) {
            jobj->flags |= 0x40;
        }
        break;
    }
}

void jobjCheckDependAll(HSD_JObj *jobj) {
    HSD_JObj *child;
    if (jobj != NULL) {
        HSD_JObjCheckDepend(jobj);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                HSD_JObj *c = child; /* needs the copy: r3 is set before the NULL check */
                jobjCheckDependAll(c);
            }
        }
    }
}

void HSD_JObjWalkTree0(HSD_JObj *jobj, HSD_JObjWalkTreeCallback cb, void *arg) {
    HSD_JObj *child;
    if (jobj != NULL) {
        s32 type;
        if (jobj->parent == NULL) {
            __assert("jobj.c", 0xAD, "jobj->parent");
        }
        type = jobj->parent->child == jobj ? 1 : 2;
        if (cb != NULL) {
            cb(jobj, arg, type);
        }
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                HSD_JObjWalkTree0(child, cb, arg);
            }
        }
    }
}

void HSD_JObjWalkTree(HSD_JObj *jobj, HSD_JObjWalkTreeCallback cb, void *arg) {
    HSD_JObj *child;
    if (jobj != NULL) {
        if (cb != NULL) {
            cb(jobj, arg, 0);
        }
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                HSD_JObjWalkTree0(child, cb, arg);
            }
        }
    }
}

void HSD_JObjMakeMatrix(HSD_JObj *jobj) {
    HSD_JObj *target;
    Vec pos;
    HSD_JObjSetupMatrix(jobj->parent);
    if (jobj->flags & 8) {
        if (jobj->parent != NULL && jobj->parent->scl != NULL) {
            if (jobj->scl == NULL) {
                jobj->scl = HSD_VecAlloc();
            }
            *jobj->scl = *jobj->parent->scl;
        } else if (jobj->scl != NULL) {
            HSD_VecFree(jobj->scl);
            jobj->scl = NULL;
        }
    } else {
        if (jobj->scl == NULL) {
            jobj->scl = HSD_VecAlloc();
        }
        if (jobj->parent != NULL && jobj->parent->scl != NULL) {
            jobj->scl->x = jobj->scale.x * jobj->parent->scl->x;
            jobj->scl->y = jobj->scale.y * jobj->parent->scl->y;
            jobj->scl->z = jobj->scale.z * jobj->parent->scl->z;
        } else {
            *jobj->scl = jobj->scale;
        }
    }
    if (jobj->flags & 0x20000) {
        Vec *scl;
        if (jobjHasScale(jobj->parent)) {
            scl = jobj->parent->scl;
        } else {
            scl = NULL;
        }
        HSD_MtxSRTQuat(jobj->mtx, &jobj->scale, &jobj->rotate, &jobj->translate, scl);
    } else {
        Vec *scl;
        if (jobjHasScale(jobj->parent)) {
            scl = jobj->parent->scl;
        } else {
            scl = NULL;
        }
        HSD_MtxSRT(jobj->mtx, &jobj->scale, (Vec *) &jobj->rotate, &jobj->translate, scl);
    }
    if (jobj->parent != NULL) {
        PSMTXConcat(jobj->parent->mtx, jobj->mtx, jobj->mtx);
    }
    if (jobj->aobj != NULL && (target = jobj->aobj->hsd_obj) != NULL) {
        HSD_JObjSetupMatrix(target);
        PSMTXMultVec(target->mtx, &jobj->translate, &pos);
        jobj->mtx[0][3] = pos.x;
        jobj->mtx[1][3] = pos.y;
        jobj->mtx[2][3] = pos.z;
    }
}

void HSD_JObjReqAnimByFlags(HSD_JObj *jobj, u32 flags, f32 frame) {
    if (jobj != NULL) {
        if (flags & 1) {
            HSD_AObjReqAnim(jobj->aobj, frame);
        }
        if (union_type_dobj(jobj)) {
            HSD_DObjReqAnimAllByFlags(jobj->u.dobj, flags, frame);
        }
        HSD_RObjReqAnimAllByFlags(jobj->robj, flags, frame);
    }
}

#pragma push
#pragma inline_depth(1)
void HSD_JObjReqAnimAllByFlags(HSD_JObj *jobj, u32 flags, f32 frame) {
    HSD_JObj *child;
    if (jobj != NULL) {
        HSD_JObjReqAnimByFlags(jobj, flags, frame);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                HSD_JObjReqAnimAllByFlags(child, flags, frame);
            }
        }
    }
}

void HSD_JObjReqAnimAll(HSD_JObj *jobj, f32 frame) {
    HSD_JObjReqAnimAllByFlags(jobj, 0x7FF, frame);
}
#pragma pop

void JObjSortAnim(HSD_AObj *aobj) {
    HSD_FObj **fobj_ptr;
    HSD_FObj *fobj;

    if (aobj == NULL || aobj->fobj == NULL) {
        return;
    }
    for (fobj_ptr = &aobj->fobj; *fobj_ptr != NULL; fobj_ptr = &(*fobj_ptr)->next) {
        if ((*fobj_ptr)->obj_type == 12) {
            fobj = *fobj_ptr;
            *fobj_ptr = fobj->next;
            fobj->next = aobj->fobj;
            aobj->fobj = fobj;
            break;
        }
    }
}

void HSD_JObjAddAnim(HSD_JObj *jobj, HSD_AnimJoint *an_joint, HSD_MatAnimJoint *mat_joint, HSD_ShapeAnimJoint *sh_joint) {
    if (jobj != NULL) {
        if (an_joint != NULL) {
            if (jobj->aobj != NULL) {
                HSD_AObjRemove(jobj->aobj);
            }
            jobj->aobj = HSD_AObjLoadDesc(an_joint->aobjdesc);
            JObjSortAnim(jobj->aobj);
            HSD_RObjAddAnimAll(jobj->robj, an_joint->robj_anim);
            if (an_joint->flags & 1) {
                HSD_JObjSetFlags(jobj, 8);
            } else {
                HSD_JObjClearFlags(jobj, 8);
            }
        }
        if (union_type_dobj(jobj)) {
            HSD_DObjAddAnimAll(jobj->u.dobj, mat_joint != NULL ? mat_joint->matanim : NULL,
                               sh_joint != NULL ? sh_joint->shapeanimdobj : NULL);
        }
    }
}

void HSD_JObjAddAnimAll(HSD_JObj *jobj, HSD_AnimJoint *an_joint, HSD_MatAnimJoint *mat_joint, HSD_ShapeAnimJoint *sh_joint) {
    HSD_JObj *child;
    HSD_AnimJoint *an;
    HSD_MatAnimJoint *mat;
    HSD_ShapeAnimJoint *sh;

    if (jobj != NULL) {
        HSD_JObjAddAnim(jobj, an_joint, mat_joint, sh_joint);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child, an = an_joint != NULL ? an_joint->child : NULL,
                mat = mat_joint != NULL ? mat_joint->child : NULL, sh = sh_joint != NULL ? sh_joint->child : NULL;
                 child != NULL; child = child->next, an = an != NULL ? an->next : NULL,
                mat = mat != NULL ? mat->next : NULL, sh = sh != NULL ? sh->next : NULL) {
                HSD_JObjAddAnimAll(child, an, mat, sh);
            }
        }
    }
}

#define JOBJ_SETTER(name, field, line) \
static inline void name(HSD_JObj *jobj, f32 value) { \
    if (jobj == NULL) { \
        __assert("jobj.h", line, "jobj"); \
    } \
    jobj->field = value; \
    if (!(jobj->flags & 0x02000000)) { \
        HSD_JObjSetMtxDirty(jobj); \
    } \
}


/* Euler rotation setters also assert that the joint isn't using a quaternion. */
#define JOBJ_ROT_SETTER(name, field, line) \
static inline void name(HSD_JObj *jobj, f32 value) { \
    if (jobj == NULL) { \
        __assert("jobj.h", line, "jobj"); \
    } \
    if (jobj->flags & 0x20000) { \
        __assert("jobj.h", line + 1, "!(jobj->flags & JOBJ_USE_QUATERNION)"); \
    } \
    jobj->field = value; \
    if (!(jobj->flags & 0x02000000)) { \
        HSD_JObjSetMtxDirty(jobj); \
    } \
}

JOBJ_ROT_SETTER(HSD_JObjSetRotationX, rotate.x, 0x27D)
JOBJ_ROT_SETTER(HSD_JObjSetRotationY, rotate.y, 0x292)
JOBJ_ROT_SETTER(HSD_JObjSetRotationZ, rotate.z, 0x2A7)
JOBJ_SETTER(HSD_JObjSetScaleX, scale.x, 0x306)
JOBJ_SETTER(HSD_JObjSetScaleY, scale.y, 0x315)
JOBJ_SETTER(HSD_JObjSetScaleZ, scale.z, 0x324)
JOBJ_SETTER(HSD_JObjSetTranslateX, translate.x, 0x3A2)
JOBJ_SETTER(HSD_JObjSetTranslateY, translate.y, 0x3B1)
JOBJ_SETTER(HSD_JObjSetTranslateZ, translate.z, 0x3C0)

void JObjUpdateFunc(void *obj, u32 type, HSD_ObjData *val) {
    HSD_JObj *jobj = obj;

    if (jobj == NULL) {
        return;
    }
    switch (type) {
    case 4: {
        Vec p;
        HSD_JObj *jp;
        if (val->fv < 0.0) {
            val->fv = 0.0f;
        }
        if (1.0 < val->fv) {
            val->fv = 1.0f;
        }
        if (jobj->aobj == NULL) {
            __assert("jobj.c", 0x24E, "jobj->aobj");
        }
        jp = jobj->aobj->hsd_obj;
        if (jp == NULL) {
            __assert("jobj.c", 0x250, "jp");
        }
        if (jp->u.spline == NULL) {
            __assert("jobj.c", 0x251, "jp->u.spline");
        }
        splArcLengthPoint(&p, jp->u.spline, val->fv);
        HSD_JObjSetTranslateX(jobj, p.x);
        HSD_JObjSetTranslateY(jobj, p.y);
        HSD_JObjSetTranslateZ(jobj, p.z);
        break;
    }
    case 1:
        if (jobj->flags & 0x200000) {
            HSD_RObj *robj = HSD_RObjGetByType(jobj->robj, 0x40000000, 0);
            if (robj != NULL) {
                robj->u.ik_hint.rotate_x = val->fv;
            }
        }
        HSD_JObjSetRotationX(jobj, val->fv);
        break;
    case 2:
        HSD_JObjSetRotationY(jobj, val->fv);
        break;
    case 3:
        HSD_JObjSetRotationZ(jobj, val->fv);
        break;
    case 5:
        HSD_JObjSetTranslateX(jobj, val->fv);
        break;
    case 6:
        HSD_JObjSetTranslateY(jobj, val->fv);
        break;
    case 7:
        HSD_JObjSetTranslateZ(jobj, val->fv);
        break;
    case 8:
        HSD_JObjSetScaleX(jobj, val->fv);
        break;
    case 9:
        HSD_JObjSetScaleY(jobj, val->fv);
        break;
    case 10:
        HSD_JObjSetScaleZ(jobj, val->fv);
        break;
    case 12:
        if (val->fv > 0.5) {
            HSD_JObjClearFlagsAll(jobj, 0x10);
        } else {
            HSD_JObjSetFlagsAll(jobj, 0x10);
        }
        break;
    case 11:
        if (val->fv > 0.5) {
            HSD_JObjClearFlags(jobj, 0x10);
        } else {
            HSD_JObjSetFlags(jobj, 0x10);
        }
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29: {
        JObjUserCallback *cb;
        for (cb = jobjUserCallbacks; cb != NULL; cb = cb->next) {
            cb->func(jobj, type, val->iv);
        }
        break;
    }
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39: {
        JObjUserCallback *cb;
        for (cb = jobjUserCallbacks; cb != NULL; cb = cb->next) {
            cb->func(jobj, type, val->fv);
        }
        break;
    }
    case 40: {
        u32 bank = val->iv & 0x3F;
        u32 id = (val->iv >> 6) & 0xFFFFFF;
        if (jobjDPtclCallback != NULL) {
            jobjDPtclCallback(0, bank, id, jobj);
        }
        break;
    }
    case 41:
        if (jobjSoundCallback != NULL) {
            jobjSoundCallback(val->iv);
        }
        break;
    case 42:
        if (jobjPtclTargetCallback != NULL) {
            jobjPtclTargetCallback(jobj, val->iv);
        }
        break;
    case 50:
        jobj->mtx[0][0] = val->p.x;
        jobj->mtx[1][0] = val->p.y;
        jobj->mtx[2][0] = val->p.z;
        break;
    case 51:
        jobj->mtx[0][1] = val->p.x;
        jobj->mtx[1][1] = val->p.y;
        jobj->mtx[2][1] = val->p.z;
        break;
    case 52:
        jobj->mtx[0][2] = val->p.x;
        jobj->mtx[1][2] = val->p.y;
        jobj->mtx[2][2] = val->p.z;
        break;
    case 53:
        jobj->mtx[0][3] = val->p.x;
        jobj->mtx[1][3] = val->p.y;
        jobj->mtx[2][3] = val->p.z;
        break;
    case 54:
    case 55:
    case 56:
    case 57: {
        Mtx mtx;
        if (jobj->parent != NULL) {
            HSD_MtxInverseConcat(jobj->parent->mtx, jobj->mtx, mtx);
        } else {
            PSMTXCopy(jobj->mtx, mtx);
        }
        if (type == 54 || type == 56) {
            HSD_MtxGetTranslate(mtx, &jobj->translate);
        }
        if (type == 54 || type == 55) {
            HSD_MtxGetRotation(mtx, (Vec *) &jobj->rotate);
        }
        if (type == 54 || type == 57) {
            HSD_MtxGetScale(mtx, &jobj->scale);
        }
        break;
    }
    }
}

static inline void JObjAnim(HSD_JObj *jobj) {
    if (jobj != NULL) {
        HSD_JObjCheckDepend(jobj);
        HSD_AObjInterpretAnim(jobj->aobj, jobj, HSD_JOBJ_METHOD(jobj)->update);
        HSD_RObjAnimAll(jobj->robj);
        if (union_type_dobj(jobj)) {
            HSD_DObjAnimAll(jobj->u.dobj);
        }
    }
}

/* not in the game, but its assert string is; GUESS: the line number */
void HSD_JObjSetDefaultClass(HSD_JObjInfo *info) {
    if (info != NULL) {
        HSD_ASSERT("jobj.c", 0, hsdIsDescendantOf(info, &hsdJObj));
    }
    jobjDefaultClass = HSD_CLASS_INFO(info);
}

/* not in the game, but its assert strings are; GUESS: name and code */
void HSD_JObjSetDebugRoot(HSD_JObj *jobj_root) {
    HSD_ASSERT("jobj.c", 0, jobj_root);
    HSD_ASSERT("jobj.c", 0, jobj_root == NULL);
}

void JObjAnimAll(HSD_JObj *jobj) {
    HSD_JObj *child;
    if (jobj != NULL) {
        JObjAnim(jobj);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                JObjAnimAll(child);
            }
        }
    }
}

void HSD_JObjAnimAll(HSD_JObj *jobj) {
    if (jobj != NULL) {
        HSD_AObjInitEndCallBack();
        JObjAnimAll(jobj);
        HSD_AObjInvokeCallBacks();
    }
}

void HSD_JObjDispAll(HSD_JObj *jobj, MtxPtr vmtx, u32 flags, u32 rendermode) {
    HSD_CObj *cobj;
    Mtx mtx;
    s32 pad[2];

    if (jobj != NULL) {
        if (jobj->flags & 0x1000) {
            if (!(jobj->flags & 0x10)) {
                HSD_JObjSetupMatrix(jobj);
                HSD_JObjSetupMatrix(jobj->child);
                PSMTXInverse(jobj->child->mtx, mtx);
                PSMTXConcat(jobj->mtx, mtx, mtx);
                cobj = HSD_CObjGetCurrent();
                if (cobj == NULL) {
                    __assert("jobj.c", 0x350, "cobj");
                }
                {
                    MtxPtr view_mtx = cobj->view_mtx;
                    PSMTXConcat(view_mtx, mtx, mtx);
                }
                HSD_JObjDispAll(jobj->child, mtx, flags, rendermode);
            }
        } else {
            if (jobj->flags & (flags << 18)) {
                HSD_JObjDisp(jobj, vmtx, flags, rendermode);
            }
            if (jobj->flags & (flags << 28)) {
                for (jobj = jobj->child; jobj != NULL; jobj = jobj->next) {
                    HSD_JObjDispAll(jobj, vmtx, flags, rendermode);
                }
            }
        }
    }
}

s32 JObjLoad(HSD_JObj *jobj, HSD_Joint *joint, HSD_JObj *parent) {
    HSD_PtclDesc *ptcl;
    if (!(joint->flags & 0x1000)) {
        jobj->child = jobjLoadJointSub(joint->child, jobj);
    }
    jobj->next = jobjLoadJointSub(joint->next, parent);
    jobj->parent = parent;
    jobj->flags |= joint->flags;
    if (union_type_spline(jobj)) {
        jobj->u.spline = joint->u.spline;
    } else if (union_type_ptcl(jobj)) {
        jobj->u.ptcl = joint->u.ptcl;
        for (ptcl = joint->u.ptcl; ptcl != NULL; ptcl = ptcl->next) {
            ptcl->flags |= 0x80000000;
        }
    } else {
        jobj->u.dobj = HSD_DObjLoadDesc(joint->u.dobjdesc);
    }
    jobj->robj = HSD_RObjLoadDesc(joint->robjdesc);
    jobj->rotate.x = joint->rotation.x;
    jobj->rotate.y = joint->rotation.y;
    jobj->rotate.z = joint->rotation.z;
    jobj->scale = joint->scale;
    jobj->translate = joint->position;
    PSMTXIdentity(jobj->mtx);
    jobj->scl = NULL;
    if (joint->mtx != NULL) {
        jobj->envelopemtx = HSD_MtxAlloc();
        memcpy(jobj->envelopemtx, joint->mtx, sizeof(Mtx));
    }
    HSD_IDInsertToTable(NULL, (u32) joint, jobj);
    jobj->id = joint;
    return 0;
}

HSD_JObj *HSD_JObjLoadJoint(HSD_Joint *joint) {
    extern void HSD_JObjResolveRefsAll(HSD_JObj *jobj, HSD_Joint *joint);
    HSD_JObj *jobj = jobjLoadJointSub(joint, NULL);
    HSD_JObjResolveRefsAll(jobj, joint);
    return jobj;
}

void HSD_JObjResolveRefs(HSD_JObj *jobj, HSD_Joint *joint) {
    s32 pad[2];

    if (jobj == NULL || joint == NULL) {
        return;
    }
    HSD_RObjResolveRefsAll(jobj->robj, joint->robjdesc);
    if (jobj->flags & 0x1000) {
        HSD_JObjUnref(jobj->child);
        jobj->child = HSD_IDGetDataFromTable(NULL, (u32) joint->child, NULL);
        if (jobj->child == NULL) {
            __assert("jobj.c", 0x440, "jobj->child");
        }
        ref_INC(jobj->child);
    }
    if (union_type_dobj(jobj)) {
        HSD_DObjResolveRefsAll(jobj->u.dobj, joint->u.dobjdesc);
    }
}

void HSD_JObjResolveRefsAll(HSD_JObj *jobj, HSD_Joint *joint) {
    s32 pad[2];

    for (; jobj != NULL && joint != NULL; jobj = jobj->next, joint = joint->next) {
        HSD_JObjResolveRefs(jobj, joint);
        if (!(jobj->flags & 0x1000)) {
            HSD_JObjResolveRefsAll(jobj->child, joint->child);
        }
    }
}

static inline void iref_INC(void *o) {
    HSD_OBJ(o)->ref_count_individual++;
    if (HSD_OBJ(o)->ref_count_individual == 0) {
        __assert("object.h", 0x9E, "HSD_OBJ(o)->ref_count_individual != 0");
    }
}

static inline void jobjUnref(HSD_JObj *jobj) {
    if (jobj != NULL) {
        if (ref_DEC(jobj)) {
            if (HSD_OBJ(jobj)->ref_count_individual - 1 < 0) {
                hsdDelete(jobj);
            } else {
                iref_INC(jobj);
                HSD_JOBJ_METHOD(jobj)->release_child(jobj);
                if (iref_DEC(jobj)) {
                    hsdDelete(jobj);
                }
            }
        }
    }
}

void HSD_JObjUnref(HSD_JObj *jobj) {
    jobjUnref(jobj);
}

void HSD_JObjUnrefThis(HSD_JObj *jobj) {
    if (jobj != NULL) {
        if (iref_DEC(jobj)) {
            if (ref_CNT(jobj) < 0) {
                hsdDelete(jobj);
            }
        }
    }
}

void HSD_JObjRemoveAll(HSD_JObj *jobj) {
    extern HSD_JObj *HSD_JObjGetPrev(HSD_JObj *jobj);
    HSD_JObj *prev;
    HSD_JObj *next;
    if (jobj == NULL) {
        return;
    }
    if (jobj->parent != NULL) {
        prev = HSD_JObjGetPrev(jobj);
        if (prev != NULL) {
            prev->next = NULL;
        } else {
            jobj->parent->child = NULL;
        }
    }
    for (; jobj != NULL; jobj = next) {
        next = jobj->next;
        jobj->parent = NULL;
        jobj->next = NULL;
        jobjUnref(jobj);
    }
}

void RecalcParentTrspBits(HSD_JObj *jobj) {
    HSD_JObj *child;
    while (jobj != NULL) {
        u32 flags = 0x8FFFFFFF;
        for (child = jobj->child; child != NULL; child = child->next) {
            flags |= (child->flags | (child->flags << 10)) & 0x70000000;
        }
        if ((jobj->flags & ~flags) == 0) {
            return;
        }
        jobj->flags &= flags;
        jobj = jobj->next;
    }
}

static inline void UpdateParentTrspBits(HSD_JObj *jobj, HSD_JObj *child) {
    u32 flags = (child->flags | (child->flags << 10)) & 0x70000000;
    while (jobj != NULL) {
        if ((flags & ~jobj->flags) == 0) {
            break;
        }
        jobj->flags |= flags;
        jobj = jobj->parent;
    }
}

/* not in the game, but its assert string is; GUESS: name and code */
void HSD_JObjPrependChild(HSD_JObj *jobj, HSD_JObj *child) {
    HSD_ASSERT("jobj.c", 0, child->next == NULL);
    child->next = jobj->child;
    jobj->child = child;
}

void HSD_JObjAddChild(HSD_JObj *jobj, HSD_JObj *child) {
    HSD_JObj *c;
    if (jobj == NULL || child == NULL) {
        return;
    }
    if (child->parent != NULL) {
        OSReport("child should be a orphan.\n");
        __assert("jobj.c", 0x52A, "child->parent == NULL");
    }
    if (child->next != NULL) {
        OSReport("child should not have siblings");
        __assert("jobj.c", 0x52B, "child->next == NULL");
    }
    if (jobj->child == NULL) {
        jobj->child = child;
    } else {
        if (jobj->flags & 0x1000) {
            __assert("jobj.c", 0x531, "!(jobj->flags & JOBJ_INSTANCE)");
        }
        c = jobj->child;
        while (c->next != NULL) {
            if (c == child) {
                __assert("jobj.c", 0x534, "last != child");
            }
            c = c->next;
        }
        c->next = child;
    }
    child->parent = jobj;
    UpdateParentTrspBits(jobj, child);
}

HSD_JObj *HSD_JObjGetPrev(HSD_JObj *jobj) {
    HSD_JObj *prev;
    if (jobj == NULL || jobj->parent == NULL) {
        return NULL;
    }
    if (jobj == jobj->parent->child) {
        return NULL;
    }
    for (prev = jobj->parent->child; prev != NULL; prev = prev->next) {
        if (prev->next == jobj) {
            return prev;
        }
    }
    HSD_Panic("jobj.c", 0x5D0, "can not find specified jobj. maybe jobj tree is broken.\n");
    return NULL;
}

static inline void JObjReparent(HSD_JObj *jobj, HSD_JObj *parent) {
    HSD_JObj *next;
    HSD_JObj *prev;
    if (jobj == NULL) {
        return;
    }
    next = jobj->next;
    if (jobj->parent != NULL) {
        if (jobj->parent->child == jobj) {
            jobj->parent->child = next;
        } else {
            prev = HSD_JObjGetPrev(jobj);
            if (prev == NULL) {
                __assert("jobj.c", 0x553, "prev");
            }
            prev->next = next;
        }
        RecalcParentTrspBits((HSD_JObj *)jobj->parent);
        jobj->parent = NULL;
    }
    jobj->next = NULL;
    HSD_JObjAddChild(parent, jobj);
}

/* not in the game, but its assert string is; GUESS: name, as in Melee, and code */
void HSD_JObjReparent(HSD_JObj *jobj, HSD_JObj *parent) {
    JObjReparent(jobj, parent);
}

void *HSD_JObjGetDObj(HSD_JObj *jobj) {
    if (jobj == NULL || !union_type_dobj(jobj)) {
        return NULL;
    }
    return jobj->u.dobj;
}

u32 HSD_JObjGetFlags(HSD_JObj *jobj) {
    if (jobj != NULL) {
        return jobj->flags;
    }
    return 0;
}

void HSD_JObjSetFlags(HSD_JObj *jobj, u32 flags) {
    if (jobj != NULL) {
        if ((jobj->flags ^ flags) & 8) {
            if (jobj != NULL && !HSD_JObjMtxIsDirty(jobj)) {
                HSD_JObjSetMtxDirtySub(jobj);
            }
        }
        jobj->flags |= flags;
    }
}

void HSD_JObjSetFlagsAll(HSD_JObj *jobj, u32 flags) {
    HSD_JObj *child;
    if (jobj != NULL) {
        HSD_JObjSetFlags(jobj, flags);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                HSD_JObjSetFlagsAll(child, flags);
            }
        }
    }
}

void HSD_JObjClearFlags(HSD_JObj *jobj, u32 flags) {
    if (jobj != NULL) {
        if ((jobj->flags ^ flags) & 8) {
            if (jobj != NULL && !HSD_JObjMtxIsDirty(jobj)) {
                HSD_JObjSetMtxDirtySub(jobj);
            }
        }
        jobj->flags &= ~flags;
    }
}

void HSD_JObjClearFlagsAll(HSD_JObj *jobj, u32 flags) {
    HSD_JObj *child;
    if (jobj != NULL) {
        HSD_JObjClearFlags(jobj, flags);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != NULL; child = child->next) {
                HSD_JObjClearFlagsAll(child, flags);
            }
        }
    }
}

HSD_JObj *HSD_JObjAlloc(void) {
    HSD_JObj *jobj = hsdNew(jobjDefaultClass != NULL ? jobjDefaultClass : HSD_CLASS_INFO(&hsdJObj));
    if (jobj == NULL) {
        __assert("jobj.c", 0x7B7, "jobj");
    }
    return jobj;
}

void jobjCountPolygons(HSD_JObj *jobj, s32 *polygons, s32 *vertices) {
    HSD_JObj *child;
    s32 np = 0;
    s32 nv = 0;
    s32 child_np;
    s32 child_nv;
    if (jobj != NULL) {
        if (jobj->flags & 0x1000) {
            jobjCountPolygons(jobj->child, &np, &nv);
        } else {
            if (!(jobj->flags & 0x10) && union_type_dobj(jobj)) {
                dobjCountPolygons(jobj->u.dobj, &np, &nv);
            }
            for (child = jobj->child; child != NULL; child = child->next) {
                jobjCountPolygons(child, &child_np, &child_nv);
                np += child_np;
                nv += child_nv;
            }
        }
    }
    if (polygons != NULL) {
        *polygons = np;
    }
    if (vertices != NULL) {
        *vertices = nv;
    }
}

void HSD_JObjSetCurrent(HSD_JObj *jobj) {
    HSD_JObj *cur;

    ref_INC(jobj);
    if ((cur = jobjCurrent) != NULL) {
        if (ref_DEC(cur)) {
            if (HSD_OBJ(cur)->ref_count_individual - 1 < 0) {
                hsdDelete(cur);
            } else {
                HSD_OBJ(cur)->ref_count_individual++;
                if (HSD_OBJ(cur)->ref_count_individual == 0) {
                    __assert("object.h", 0x9E, "HSD_OBJ(o)->ref_count_individual != 0");
                }
                HSD_JOBJ_METHOD(cur)->release_child(cur);
                if (iref_DEC(cur)) {
                    hsdDelete(cur);
                }
            }
        }
    }
    jobjCurrent = jobj;
}

HSD_JObj *HSD_JObjGetCurrent(void) {
    return jobjCurrent;
}

static inline HSD_JObj *jobj_get_joint2(HSD_JObj *jobj) {
    HSD_JObj *child;
    for (child = jobj->child; child != NULL; child = child->next) {
        if ((child->flags & 0x600000) == 0x400000) {
            return child;
        }
    }
    return NULL;
}

static inline HSD_JObj *jobj_get_effector(HSD_JObj *jobj) {
    HSD_JObj *child;
    for (child = jobj->child; child != NULL; child = child->next) {
        if ((child->flags & 0x600000) == 0x600000) {
            return child;
        }
    }
    return NULL;
}

static inline HSD_JObj *jobj_check_effector(HSD_JObj *eff) {
    if (eff == NULL) {
        __assert("jobj.c", 0x805, "eff");
    }
    if (HSD_RObjGetByType(eff->robj, 0x10000000, 1) != NULL) {
        return eff;
    }
    return NULL;
}

static inline HSD_JObj *jobj_get_effector_checked(HSD_JObj *jobj) {
    HSD_JObj *eff = jobj_get_effector(jobj);
    if (eff == NULL) {
        __assert("jobj.c", 0x805, "eff");
    }
    return HSD_RObjGetByType(eff->robj, 0x10000000, 1) != NULL ? eff : NULL;
}

/* not in the game, but its assert string is; GUESS: name and code */
HSD_JObj *HSD_JObjGetEffector(HSD_JObj *jobj) {
    return jobj_get_effector_checked(jobj);
}

static inline void mtx_get_column(Mtx mtx, int col, Vec *v) {
    v->x = mtx[0][col];
    v->y = mtx[1][col];
    v->z = mtx[2][col];
}

static inline f32 ik_rsqrtf(f32 x) {
    volatile f32 y;
    x = 1.0f / (1e-10f + x);
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

static inline void ik_rsqrtf_to(f32 x, f32 *out) {
    volatile f32 y;
    *out = 1.0f / (1e-10f + x);
    if (*out > 0.0f) {
        f64 guess = __frsqrte((f64) *out);
        guess = 0.5 * guess * (3.0 - guess * guess * *out);
        guess = 0.5 * guess * (3.0 - guess * guess * *out);
        guess = 0.5 * guess * (3.0 - guess * guess * *out);
        y = (f32) (*out * guess);
        *out = y;
    }
}

static inline void jobjUpdateRObj(HSD_JObj *jobj) {
    if (jobj != NULL && jobj->robj != NULL) {
        HSD_RObjUpdateAll(jobj->robj, jobj, HSD_JOBJ_METHOD(jobj)->update);
        if (HSD_JObjMtxIsDirty(jobj)) {
            HSD_JOBJ_METHOD(jobj)->make_mtx(jobj);
            jobj->flags &= ~0x40;
        }
    }
}

void resolveIKJoint1(HSD_JObj *jobj) {
    Vec scale;
    Vec pos;
    Vec unused;
    Vec xAxis;
    Vec dir;
    Vec zAxis;
    Vec yAxis;
    Vec axis;
    Vec up;
    Vec side;
    Mtx rot;
    f32 len;
    f32 len0;
    f32 len1 = 0.0f;
    f32 rotate;
    f32 distSq;
    f32 sq0;
    f32 sq1;
    f32 ySq;
    f32 x;
    f32 yLen;
    f32 xLen;
    s32 flip = 0;
    HSD_JObj *joint2;
    HSD_JObj *eff;
    HSD_RObj *robj;
    HSD_IKHint *ik;
    
    scale = lbl_8017B2E8;
    joint2 = jobj_get_joint2(jobj);
    pos = lbl_8017B2F4;
    if (jobj->scl != NULL) {
        scale = *jobj->scl;
    }
    robj = HSD_RObjGetByType(jobj->robj, 0x40000000, 0);
    if (robj == NULL) {
        __assert("jobj.c", 0x834, "robj");
    }
    ik = &robj->u.ik_hint;
    len0 = ik->bone_length * scale.x;
    rotate = ik->rotate_x;
    if (joint2 != NULL) {
        HSD_RObj *hint = HSD_RObjGetByType(joint2->robj, 0x40000000, 0);
        if (hint == NULL) {
            __assert("jobj.c", 0x83F, "robj");
        }
        len1 = scale.x * (hint->u.ik_hint.bone_length * joint2->scale.x);
        flip = (hint->flags & 4) ? 1 : 0;
        eff = jobj_check_effector(jobj_get_effector(joint2));
    } else {
        eff = jobj_check_effector(jobj_get_effector(jobj));
    }
    if (eff == NULL) {
        return;
    }
    if (HSD_RObjGetByType(jobj->robj, 0x10000000, 3) == NULL) {
        jobjUpdateRObj(jobj);
    }
    if (jobj->parent != NULL) {
        HSD_MtxGetTranslate(jobj->parent->mtx, &pos);
    }
    HSD_RObjGetGlobalPosition(eff->robj, 1, &eff->translate);
    PSVECSubtract(&eff->translate, &pos, &dir);
    distSq = PSVECDotProduct(&dir, &dir);
    if (distSq > 1e-8f) {
        axis = dir;
        if (HSD_RObjGetGlobalPosition(jobj->robj, 3, &up)) {
            PSVECSubtract(&up, &pos, &up);
            if (0.0f != rotate) {
                PSMTXRotAxisRad(rot, &axis, rotate);
                PSMTXMultVec(rot, &up, &up);
            }
            PSVECCrossProduct(&axis, &up, &side);
            PSVECCrossProduct(&side, &axis, &up);
        } else {
            side.x = jobj->mtx[0][2];
            side.y = jobj->mtx[1][2];
            side.z = jobj->mtx[2][2];
            PSVECCrossProduct(&side, &axis, &up);
            PSVECCrossProduct(&axis, &up, &side);
        }
        len = ik_rsqrtf(PSVECDotProduct(&side, &side));
        PSVECScale(&side, &zAxis, len);
        yLen = ik_rsqrtf(PSVECDotProduct(&up, &up));
        PSVECScale(&up, &yAxis, yLen);
        sq0 = len0 * len0;
        sq1 = len1 * len1;
        ySq = 0.25f * (2.0f * (sq0 + sq1) - distSq - (sq0 - sq1) * (sq0 - sq1) / distSq);
        if (ySq < 0.0f) {
            ySq = 0.0f;
        }
        sq0 = (sq0 - ySq) / distSq;
        ik_rsqrtf_to(sq0, &len);
        x = sq0 * len;
        ik_rsqrtf_to(ySq, &len);
        len1 = ySq * len;
    } else {
        x = 0.0f;
        len1 = len0;
    }
    if (flip) {
        len1 = -len1;
    }
    if (sq1 - ySq < distSq) {
        PSVECScale(&dir, &xAxis, x);
    } else {
        PSVECScale(&dir, &xAxis, -x);
    }
    PSVECScale(&yAxis, &up, len1);
    PSVECAdd(&xAxis, &up, &xAxis);
    xLen = ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis));
    PSVECScale(&xAxis, &xAxis, xLen);
    jobj->mtx[0][0] = xAxis.x * scale.x;
    jobj->mtx[1][0] = xAxis.y * scale.x;
    jobj->mtx[2][0] = xAxis.z * scale.x;
    PSVECCrossProduct(&zAxis, &xAxis, &up);
    jobj->mtx[0][1] = up.x * scale.y;
    jobj->mtx[1][1] = up.y * scale.y;
    jobj->mtx[2][1] = up.z * scale.y;
    jobj->mtx[0][2] = zAxis.x * scale.z;
    jobj->mtx[1][2] = zAxis.y * scale.z;
    jobj->mtx[2][2] = zAxis.z * scale.z;
    jobj->mtx[0][3] = pos.x;
    jobj->mtx[1][3] = pos.y;
    jobj->mtx[2][3] = pos.z;
}

void resolveIKJoint2(HSD_JObj *jobj) {
    Vec scale;
    Vec pos;
    Vec parentPos;
    Vec xAxis;
    Vec yAxis;
    Vec zAxis;
    Mtx rot;
    Vec parentX;
    Vec parentZ;
    f32 xScale = 1.0f;
    f32 xLen;
    f32 yLen;
    HSD_JObj *eff;
    HSD_JObj *parent;
    HSD_RObj *robj;

    scale = lbl_8017B300;
    eff = jobj_get_effector_checked(jobj);
    if (eff == NULL || jobj->parent == NULL) {
        return;
    }
    if (jobj->scl != NULL) {
        scale = *jobj->scl;
    }
    mtx_get_column(jobj->parent->mtx, 3, &parentPos);
    mtx_get_column(jobj->parent->mtx, 0, &xAxis);
    xLen = ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis));
    PSVECScale(&xAxis, &xAxis, xLen);
    parent = jobj->parent;
    if (parent->scl != NULL) {
        xScale = parent->scl->x;
    }
    robj = HSD_RObjGetByType(parent->robj, 0x40000000, 0);
    if (robj == NULL) {
        __assert("jobj.c", 0x8DD, "robj");
    }
    PSVECScale(&xAxis, &xAxis, robj->u.ik_hint.bone_length * xScale);
    PSVECAdd(&parentPos, &xAxis, &pos);
    PSVECSubtract(&eff->translate, &pos, &xAxis);
    PSVECScale(&xAxis, &xAxis, ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis)));
    {
        HSD_RObj *lower = HSD_RObjGetByType(jobj->robj, 0x20000000, 5);
        HSD_RObj *upper = HSD_RObjGetByType(jobj->robj, 0x20000000, 6);
        if (lower != NULL || upper != NULL) {
            f32 angle;
            s32 limited = 0;
            s32 flip;
            robj = HSD_RObjGetByType(jobj->robj, 0x40000000, 0);
            if (robj == NULL) {
                __assert("jobj.c", 0x8FF, "robj");
            }
            flip = (robj->flags & 4) ? 1 : 0;
            mtx_get_column(jobj->parent->mtx, 0, &parentX);
            PSVECNormalize(&parentX, &parentX);
            angle = PSVECDotProduct(&parentX, &xAxis);
            if (angle >= 1.0f) {
                angle = 0.0f;
            } else if (angle <= -1.0f) {
                angle = 3.1415927f;
            } else {
                angle = acosf(angle);
            }
            if (flip == 0) {
                angle = -angle;
            }
            if (lower != NULL && angle < lower->u.limit) {
                angle = lower->u.limit;
                limited = 1;
            } else if (upper != NULL && upper->u.limit < angle) {
                angle = upper->u.limit;
                limited = 1;
            }
            if (limited) {
                mtx_get_column(jobj->parent->mtx, 2, &parentZ);
                PSMTXRotAxisRad(rot, &parentZ, angle);
                PSMTXMultVec(rot, &parentX, &xAxis);
            }
        }
    }
    mtx_get_column(jobj->parent->mtx, 2, &zAxis);
    PSVECCrossProduct(&zAxis, &xAxis, &yAxis);
    yLen = ik_rsqrtf(PSVECDotProduct(&yAxis, &yAxis));
    PSVECScale(&yAxis, &yAxis, yLen);
    PSVECCrossProduct(&xAxis, &yAxis, &zAxis);
    jobj->mtx[0][0] = xAxis.x * scale.x;
    jobj->mtx[1][0] = xAxis.y * scale.x;
    jobj->mtx[2][0] = xAxis.z * scale.x;
    jobj->mtx[0][1] = yAxis.x * scale.y;
    jobj->mtx[1][1] = yAxis.y * scale.y;
    jobj->mtx[2][1] = yAxis.z * scale.y;
    jobj->mtx[0][2] = zAxis.x * scale.z;
    jobj->mtx[1][2] = zAxis.y * scale.z;
    jobj->mtx[2][2] = zAxis.z * scale.z;
    jobj->mtx[0][3] = pos.x;
    jobj->mtx[1][3] = pos.y;
    jobj->mtx[2][3] = pos.z;
}

static inline void resolveIKEffector(HSD_JObj *jobj) {
    Vec xAxis;
    Vec parentPos;
    Vec pos;
    HSD_JObj *parent = jobj->parent;
    f32 xScale = 1.0f;
    HSD_RObj *robj;

    if (parent != NULL) {
        robj = HSD_RObjGetByType(parent->robj, 0x40000000, 0);
        if (robj != NULL) {
            mtx_get_column(parent->mtx, 3, &parentPos);
            mtx_get_column(parent->mtx, 0, &xAxis);
            PSVECScale(&xAxis, &xAxis, ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis)));
            if (parent->scl != NULL) {
                xScale = parent->scl->x;
            }
            PSVECScale(&xAxis, &xAxis, robj->u.ik_hint.bone_length * xScale);
            PSVECAdd(&parentPos, &xAxis, &pos);
            jobj->mtx[0][3] = pos.x;
            jobj->mtx[1][3] = pos.y;
            jobj->mtx[2][3] = pos.z;
        }
    }
}

void HSD_JObjSetupMatrixSub(HSD_JObj *jobj) {
    HSD_JOBJ_METHOD(jobj)->make_mtx(jobj);
    jobj->flags &= ~0x40;
    if (!(jobj->flags & 0x800000)) {
        switch (jobj->flags & 0x600000) {
        case 0x200000:
            resolveIKJoint1(jobj);
            break;
        case 0x400000:
            resolveIKJoint2(jobj);
            break;
        case 0x600000:
            resolveIKEffector(jobj);
            break;
        default:
            if (jobj->robj != NULL) {
                jobjUpdateRObj(jobj);
            }
            break;
        }
        jobj->flags &= ~0x40;
    }
}

void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj) {
    HSD_JObj *child;

    jobj->flags |= 0x40;
    if (!(jobj->flags & 0x1000)) {
        for (child = jobj->child; child != NULL; child = child->next) {
            if (!(child->flags & 0x1000000) && !HSD_JObjMtxIsDirty(child)) {
                HSD_JObjSetMtxDirtySub(child);
            }
        }
    }
}

void HSD_JObjSetDPtclCallback(HSD_JObjDPtclCallback cb) {
    jobjDPtclCallback = cb;
}

void jobjSetSoundCallback(HSD_JObjSoundCallback cb) {
    jobjSoundCallback = cb;
}

void jobjSetPtclTargetCallback(HSD_JObjPtclTargetCallback cb) {
    jobjPtclTargetCallback = cb;
}

s32 JObjInit(void *self) {
    HSD_JObj *jobj = self;
    s32 ret = HSD_PARENT_INFO(&hsdJObj)->init(self);
    if (ret >= 0) {
        jobj->flags = 0x40;
        jobj->scale.z = jobj->scale.y = jobj->scale.x = 1.0f;
        ret = 0;
    }
    return ret;
}

#pragma push
#pragma inline_depth(1)
void JObjReleaseChild(HSD_JObj *jobj) {
    HSD_JObj *child;
    if ((child = jobj->child) != NULL) {
        if (jobj->flags & 0x1000) {
            /* jobjUnref by hand */
            if (child != NULL) {
                if (ref_DEC(child)) {
                    if (HSD_OBJ(child)->ref_count_individual - 1 < 0) {
                        hsdDelete(child);
                    } else {
                        HSD_OBJ(child)->ref_count_individual++;
                        if (HSD_OBJ(child)->ref_count_individual == 0) {
                            __assert("object.h", 0x9E, "HSD_OBJ(o)->ref_count_individual != 0");
                        }
                        HSD_JOBJ_METHOD(child)->release_child(child);
                        if (iref_DEC(child)) {
                            hsdDelete(child);
                        }
                    }
                }
            }
        } else {
            child->parent = NULL;
            HSD_JObjRemoveAll(jobj->child);
        }
        jobj->child = NULL;
    }
    if (jobj->parent != NULL) {
        JObjReparent(jobj, NULL);
    }
    if (union_type_dobj(jobj) && jobj->u.dobj != NULL) {
        HSD_DObjRemoveAll(jobj->u.dobj);
        jobj->u.dobj = NULL;
    }
    if (jobj->robj != NULL) {
        HSD_RObjRemoveAll(jobj->robj);
        jobj->robj = NULL;
    }
    if (jobj->aobj != NULL) {
        HSD_AObjRemove(jobj->aobj);
        jobj->aobj = NULL;
    }
}
#pragma pop

void JObjRelease(void *self) {
    HSD_JObj *jobj = self;
    HSD_JOBJ_METHOD(self)->release_child(self);
    if (HSD_IDGetDataFromTable(NULL, (u32) jobj->id, NULL) == jobj) {
        HSD_IDRemoveByID((u32) jobj->id);
    }
    if (jobj->scl != NULL) {
        HSD_VecFree(jobj->scl);
    }
    if (jobj->envelopemtx != NULL) {
        HSD_MtxFree(jobj->envelopemtx);
    }
    HSD_PARENT_INFO(&hsdJObj)->release(self);
}

void JObjAmnesia(HSD_ClassInfo *info) {
    if (info == jobjDefaultClass) {
        jobjDefaultClass = NULL;
    }
    if (info == HSD_CLASS_INFO(&hsdJObj)) {
        jobjUserCallbacks = NULL;
        jobjCurrent = NULL;
    }
    HSD_PARENT_INFO(&hsdJObj)->amnesia(info);
}

/* Not in the game, but its strings are; GUESS: name and code */
void HSD_JObjDump(HSD_JObj *jobj, s32 depth, s32 index) {
    OSReport("jobj[%d,%d]", depth, index);
    if (jobj->flags & 2) {
        OSReport("SKELETON_ROOT ");
    }
    if (jobj->flags & 1) {
        OSReport("SKELETON ");
    }
    if (jobj->flags & 4) {
        OSReport("ENVELOPE_MODEL ");
    }
    if ((jobj->flags & 0x600000) == 0x600000) {
        OSReport("EFFECTOR ");
    }
    OSReport("  rot(L): ");
    OSReport("  sca(L): ");
    OSReport("  tra(L): ");
    OSReport("  rot(G): ");
    OSReport("  sca(G): ");
    OSReport("  tra(G): ");
}

void JObjInfoInit(void) {
    hsdInitClassInfo(&hsdJObj, &hsdObj, "sysdolphin_base_library", "hsd_jobj", sizeof(HSD_JObjInfo), sizeof(HSD_JObj));
    HSD_CLASS_INFO(&hsdJObj)->init = JObjInit;
    HSD_CLASS_INFO(&hsdJObj)->release = JObjRelease;
    HSD_CLASS_INFO(&hsdJObj)->amnesia = JObjAmnesia;
    hsdJObj.make_mtx = HSD_JObjMakeMatrix;
    hsdJObj.make_pmtx = HSD_JObjMakePositionMtx;
    hsdJObj.disp = HSD_JObjDispSub;
    hsdJObj.load = JObjLoad;
    hsdJObj.release_child = JObjReleaseChild;
    hsdJObj.update = (HSD_ObjUpdateFunc) JObjUpdateFunc;
}
