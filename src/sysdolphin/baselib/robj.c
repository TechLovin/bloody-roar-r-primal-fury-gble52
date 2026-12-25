/* 0x80154480-0x80155E18. File name from an assert. */
#include "common.h"
#include "game/ochi_put.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/bytecode.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/util.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"

extern char lbl_801A6D68[];
extern char lbl_801FF258;
extern HSD_ObjAllocData robjAllocData;
extern HSD_ObjAllocData rvalueAllocData;
extern s32 lbl_801FF260;
extern s32 lbl_801FF268;

#define ROBJ_TYPE 0x70000000
#define ROBJ_TYPE_EXP 0x00000000
#define ROBJ_TYPE_JOBJ 0x10000000
#define ROBJ_TYPE_LIMIT 0x20000000
#define ROBJ_TYPE_BYTECODE 0x30000000
#define ROBJ_TYPE_IKHINT 0x40000000
#define ROBJ_ACTIVE 0x80000000
#define ROBJ_SUBTYPE 0x0FFFFFFF

/* 1 / sqrt(x), guarded against x == 0 */
static inline f32 robj_rsqrtf(f32 x) {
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

static inline BOOL robjIsType(HSD_RObj *robj, u32 type) {
    if ((robj->flags & ROBJ_TYPE) == type) {
        return 1;
    }
    return 0;
}

static inline BOOL robjIsActive(HSD_RObj *robj) {
    if (robj->flags & ROBJ_ACTIVE) {
        return 1;
    }
    return 0;
}

static inline u32 robjGetSubtype(HSD_RObj *robj) {
    if (robj == NULL) {
        return 0;
    }
    return robj->flags & ROBJ_SUBTYPE;
}

/* jobj.h inlines, with this file's copies of the header's strings */
static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    BOOL ret;
    if (jobj == NULL) {
        __assert(&lbl_801FF260, 0x232, &lbl_801FF268);
    }
    ret = 0;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        ret = 1;
    }
    return ret;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj != NULL && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

/* object.h inline: takes a reference that does not keep the object's own data alive; strings is this file's data,
 * which the callers keep in one register */
static inline void iref_INC(void *o, char *strings) {
    if (o != NULL) {
        HSD_OBJ(o)->ref_count_individual++;
        if (HSD_OBJ(o)->ref_count_individual == 0) {
            __assert(strings + 0x5C, 0x9E, strings + 0x68);
        }
    }
}

static inline f32 sqrt_154(f32 d) {
    volatile f32 y;
    if (d > 0.0f) {
        f64 r = __frsqrte(d);
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void HSD_RvalueResolveRefsAll(HSD_Rvalue *rvalue, HSD_RvalueObjDesc *desc);

void HSD_RObjInitAllocData(void) {
    HSD_ObjAllocInit(&robjAllocData, sizeof(HSD_RObj), 4);
    HSD_ObjAllocInit(&rvalueAllocData, sizeof(HSD_Rvalue), 4);
}

HSD_ObjAllocData *HSD_RObjGetAllocData(void) {
    return &robjAllocData;
}

HSD_ObjAllocData *HSD_RvalueObjGetAllocData(void) {
    return &rvalueAllocData;
}

s32 fn_801544DC(HSD_RObj *robj) {
    if (robj != NULL) {
        return robj->flags;
    }
    return 0;
}

void HSD_RObjSetFlags(HSD_RObj *robj, u32 flags) {
    if (robj != NULL) {
        robj->flags |= flags;
    }
}

void fn_8015450C(HSD_RObj *robj, u32 flags) {
    if (robj != NULL) {
        robj->flags &= ~flags;
    }
}

HSD_RObj *HSD_RObjGetByType(HSD_RObj *robj, u32 type, u32 subtype) {
    if (robj == NULL) {
        return NULL;
    }
    while (robj != NULL) {
        u32 flags = robj->flags;
        s32 active;
        if (flags & ROBJ_ACTIVE) {
            active = 1;
        } else {
            active = 0;
        }
        if (active != 0 && (flags & ROBJ_TYPE) == type) {
            if (subtype == 0 || subtype == (flags & ROBJ_SUBTYPE)) {
                return robj;
            }
        }
        robj = robj->next;
    }
    return NULL;
}

void RObjUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_RObj *robj = obj;
    if (robj != NULL && type == 1) {
        if (*val >= 0.5) {
            robj->flags |= ROBJ_ACTIVE;
        } else {
            robj->flags &= ~ROBJ_ACTIVE;
        }
    }
}

void HSD_RObjAnimAll(HSD_RObj *robj) {
    HSD_RObj *p;
    if (robj != NULL) {
        for (p = robj; p != NULL; p = p->next) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(p->aobj, p, RObjUpdateFunc);
            }
        }
    }
}

void HSD_RObjReqAnimAllByFlags(HSD_RObj *robj, u32 flags, f32 frame) {
    if (robj == NULL) {
        return;
    }
    for (; robj != NULL; robj = robj->next) {
        if (robj != NULL && robj->aobj != NULL && (flags & 0x80)) {
            HSD_AObjReqAnim(robj->aobj, frame);
        }
    }
}

void HSD_RObjReqAnimAll(HSD_RObj *robj, f32 frame) {
    HSD_RObj *p = robj;
    if (robj == NULL) {
        return;
    }
    for (; p != NULL; p = p->next) {
        if (p != NULL && p->aobj != NULL) {
            HSD_AObjReqAnim(p->aobj, frame);
        }
    }
}

void HSD_RObjAddAnimAll(HSD_RObj *robj, HSD_RObjAnimJoint *anim) {
    HSD_RObj *p;
    HSD_RObjAnimJoint *q;
    if (robj == NULL || anim == NULL) {
        return;
    }
    for (p = robj, q = anim; p != NULL && q != NULL; p = p->next, q = q->next) {
        if (p != NULL && q != NULL) {
            if (p->aobj != NULL) {
                HSD_AObjRemove(p->aobj);
            }
            p->aobj = HSD_AObjLoadDesc(q->aobjdesc);
        }
    }
}

s32 HSD_RObjGetGlobalPosition(HSD_RObj *robj, s32 id, Vec *pos) {
    extern Vec lbl_8017B390;
    Vec sum = lbl_8017B390;
    HSD_RObj *p;
    s32 n = 0;
    if (robj == NULL) {
        return 0;
    }
    for (p = robj; p != NULL; p = p->next) {
        if (robjIsType(p, ROBJ_TYPE_JOBJ) && robjIsActive(p) && id == robjGetSubtype(p)) {
            if (p->u.jobj == NULL) {
                __assert(&lbl_801FF258, 0x1F2, lbl_801A6D68);
            }
            HSD_JObjSetupMatrix(p->u.jobj);
            n++;
            sum.x += p->u.jobj->mtx[0][3];
            sum.y += p->u.jobj->mtx[1][3];
            sum.z += p->u.jobj->mtx[2][3];
        }
    }
    if (n != 0) {
        f32 s = 1.0f / (f32) n;
        pos->x = s * sum.x;
        pos->y = s * sum.y;
        pos->z = s * sum.z;
    }
    return n;
}

void set_dirup_matrix(Vec *dir, Vec *up, Vec *scale, void *obj, HSD_ObjUpdateFunc update_func) {
    Vec right;
    Vec v;
    f32 dirLen;
    f32 rightLen;

    PSVECCrossProduct(dir, up, &right);
    dirLen = robj_rsqrtf(PSVECDotProduct(dir, dir));
    PSVECScale(dir, dir, dirLen);
    rightLen = robj_rsqrtf(PSVECDotProduct(&right, &right));
    PSVECScale(&right, &right, rightLen);
    PSVECCrossProduct(&right, dir, up);
    v.x = dir->x * scale->x;
    v.y = dir->y * scale->x;
    v.z = dir->z * scale->x;
    update_func(obj, 0x32, &v.x);
    v.x = up->x * scale->y;
    v.y = up->y * scale->y;
    v.z = up->z * scale->y;
    update_func(obj, 0x33, &v.x);
    v.x = right.x * scale->z;
    v.y = right.y * scale->z;
    v.z = right.z * scale->z;
    update_func(obj, 0x34, &v.x);
    update_func(obj, 0x37, NULL);
}

extern Vec lbl_8017B39C;
extern Vec lbl_8017B3A8;
void resolveCnsDirUp(HSD_RObj *robj, HSD_JObj *jobj, HSD_ObjUpdateFunc update_func) {
    Vec scale = lbl_8017B39C;
    Vec up = lbl_8017B3A8;
    Vec dir;
    Vec pos;
    f32 d;
    f32 pad[2];
    if (HSD_RObjGetGlobalPosition(robj, 2, &dir) != 0) {
        pos.x = jobj->mtx[0][3];
        pos.y = jobj->mtx[1][3];
        pos.z = jobj->mtx[2][3];
        PSVECSubtract(&dir, &pos, &dir);
        if (HSD_RObjGetGlobalPosition(robj, 3, &up) != 0) {
            PSVECSubtract(&up, &pos, &up);
        } else {
            d = 1.0f - PSVECDotProduct(&dir, &up);
            *(u32 *)&d &= 0x7FFFFFFF;
            if (d < 1e-10f) {
                up.x = 0.0f;
                up.y = 0.0f;
                up.z = 1.0f;
            }
        }
        if (jobj->scl != NULL) {
            scale = *jobj->scl;
        }
        set_dirup_matrix(&dir, &up, &scale, jobj, update_func);
    }
}

/* jobj.h inline: world matrix of a joint, brought up to date first */
static inline MtxPtr robj_getJObjMtx(HSD_JObj *jobj) {
    if (jobj == NULL) {
        __assert(&lbl_801FF260, 0x476, &lbl_801FF268);
    }
    jobjSetupDirtyMtx(jobj);
    return jobj->mtx;
}

static inline u32 robjGetFlags(HSD_RObj *robj) {
    return robj->flags;
}

/* inlined copy of HSD_RObjGetByType */
static inline HSD_RObj *robj_getByType(HSD_RObj *list, u32 type, u32 id) {
    HSD_RObj *robj;
    if (list == NULL) {
        return NULL;
    }
    for (robj = list; robj != NULL; robj = robj->next) {
        s32 active;
        if (robjGetFlags(robj) & ROBJ_ACTIVE) {
            active = 1;
        } else {
            active = 0;
        }
        if (active != 0 && (robj->flags & ROBJ_TYPE) == type) {
            if (id == 0 || id == (robj->flags & ROBJ_SUBTYPE)) {
                return robj;
            }
        }
    }
    return NULL;
}

void robjUpdateRot(HSD_RObj *robj, HSD_JObj *jobj, HSD_ObjUpdateFunc update_func) {
    extern char lbl_801FF270;
    extern s32 lbl_801A6D74[];
    Mtx mtx;
    HSD_RObj *ref;
    Vec v;
    f32 len;
    s32 i;

    if (jobj == NULL) {
        __assert(&lbl_801FF258, 0x276, &lbl_801FF270);
    }
    ref = robj_getByType(robj, ROBJ_TYPE_JOBJ, 4);
    if (ref != NULL) {
        PSMTXCopy(robj_getJObjMtx(ref->u.jobj), mtx);
        for (i = 0; i < 3; i++) {
            v.x = mtx[0][i];
            v.y = mtx[1][i];
            v.z = mtx[2][i];
            len = PSVECMag(&v);
            if (len > 1e-10f) {
                len = 1.0f / len;
            }
            len *= sqrt_154(jobj->mtx[1][i] * jobj->mtx[1][i] + jobj->mtx[0][i] * jobj->mtx[0][i] +
                            jobj->mtx[2][i] * jobj->mtx[2][i]);
            v.x *= len;
            v.y *= len;
            v.z *= len;
            update_func(jobj, lbl_801A6D74[i], &v.x);
        }
        update_func(jobj, 0x37, NULL);
    }
}

#define CLAMP_MIN(val, limit) if ((val) < (limit)) { (val) = (limit); }
#define CLAMP_MAX(val, limit) if ((val) > (limit)) { (val) = (limit); }

static inline HSD_RObj *robjFindType(HSD_RObj *robj, u32 type) {
    for (; robj != NULL; robj = robj->next) {
        if (robjIsType(robj, type)) {
            break;
        }
    }
    return robj;
}

void resolveLimits(HSD_RObj *robj, void *obj, HSD_ObjUpdateFunc update_func) {
    HSD_JObj *jobj = (HSD_JObj *) obj; /* needs the cast: without it obj and jobj share a register */
    BOOL changed = 0;
    HSD_RObj *p;
    if (obj == NULL) {
        __assert(&lbl_801FF258, 0x29E, &lbl_801FF268);
    }
    if (robjFindType(robj, ROBJ_TYPE_LIMIT) == NULL) {
        return;
    }
    for (p = robj; p != NULL; p = p->next) {
        if (robjIsType(p, ROBJ_TYPE_LIMIT)) {
            switch (p->flags & ROBJ_SUBTYPE) {
            case 1:
                CLAMP_MIN(jobj->rotate.x, p->u.limit);
                break;
            case 2:
                CLAMP_MAX(jobj->rotate.x, p->u.limit);
                break;
            case 3:
                CLAMP_MIN(jobj->rotate.y, p->u.limit);
                break;
            case 4:
                CLAMP_MAX(jobj->rotate.y, p->u.limit);
                break;
            case 5:
                CLAMP_MIN(jobj->rotate.z, p->u.limit);
                break;
            case 6:
                CLAMP_MAX(jobj->rotate.z, p->u.limit);
                break;
            case 7:
                CLAMP_MIN(jobj->translate.x, p->u.limit);
                break;
            case 8:
                CLAMP_MAX(jobj->translate.x, p->u.limit);
                break;
            case 9:
                CLAMP_MIN(jobj->translate.y, p->u.limit);
                break;
            case 10:
                CLAMP_MAX(jobj->translate.y, p->u.limit);
                break;
            case 11:
                CLAMP_MIN(jobj->translate.y, p->u.limit);
                break;
            case 12:
                CLAMP_MAX(jobj->translate.y, p->u.limit);
                break;
            case 0:
            default:
                continue;
            }
            changed = 1;
        }
    }
    if (changed) {
        HSD_JObjMakeMatrix(jobj);
    }
}

void expEvaluate(HSD_Exp *exp, u32 type, void *obj, HSD_ObjUpdateFunc update_func);

void HSD_RObjUpdateAll(HSD_RObj *robj, void *obj, HSD_ObjUpdateFunc update_func) {
    Vec pos;
    HSD_RObj *p;
    if ((p = robj) != NULL) {
        if (HSD_RObjGetGlobalPosition(p, 1, &pos) != 0) {
            update_func(obj, 0x35, &pos.x);
            update_func(obj, 0x38, NULL);
        }
        resolveCnsDirUp(p, obj, update_func);
        robjUpdateRot(p, obj, update_func);
        resolveLimits(p, obj, update_func);
        for (; p != NULL; p = p->next) {
            if (robjIsType(p, ROBJ_TYPE_EXP) && robjIsActive(p)) {
                expEvaluate(&p->u.exp, p->flags & ROBJ_SUBTYPE, obj, update_func);
            }
        }
    }
}

void HSD_RObjResolveRefsAll(HSD_RObj *robj, HSD_RObjDesc *desc) {
    char *strings = lbl_801A6D68;
    s32 pad[2];

    for (; robj != NULL && desc != NULL; robj = robj->next, desc = desc->next) {
        if (robj != NULL && desc != NULL) {
            switch (robj->flags & ROBJ_TYPE) {
            case ROBJ_TYPE_JOBJ:
                HSD_JObjUnrefThis(robj->u.jobj);
                robj->u.jobj = HSD_IDGetDataFromTable(NULL, (u32) desc->u.jobj_id, NULL);
                if (robj->u.jobj == NULL) {
                    __assert(&lbl_801FF258, 0x330, strings + 0x4C);
                }
                iref_INC(robj->u.jobj, strings);
                break;
            case ROBJ_TYPE_EXP:
                HSD_RvalueResolveRefsAll(robj->u.exp.rvalue, desc->u.exp->rvalue);
                break;
            }
        }
    }
}

HSD_RObj *HSD_RObjLoadDesc(HSD_RObjDesc *desc) {
    extern char lbl_801A6DF8[];
    HSD_RObj *robj;
    if (desc != NULL) {
        s32 subtype;
        robj = HSD_RObjAlloc();
        robj->next = HSD_RObjLoadDesc(desc->next);
        robj->flags = desc->flags;
        switch ((s32) robj->flags & ROBJ_TYPE) {
        case ROBJ_TYPE_LIMIT:
            subtype = robj->flags & ROBJ_SUBTYPE;
            switch (subtype) {
            case 1: case 2: case 3: case 4: case 5: case 6:
                robj->u.limit = 0.017453292f * desc->u.limit;
                break;
            default:
                robj->u.limit = desc->u.limit;
                break;
            }
            break;
        case ROBJ_TYPE_EXP:
            expLoadDesc(&robj->u.exp, desc->u.exp);
            break;
        case ROBJ_TYPE_BYTECODE:
            bcexpLoadDesc(&robj->u.exp, desc->u.bcexp);
            robj->flags &= ~ROBJ_TYPE;
            break;
        case ROBJ_TYPE_IKHINT:
            robj->u.ik_hint.bone_length = desc->u.ik_hint[0];
            robj->u.ik_hint.rotate_x = desc->u.ik_hint[1];
            break;
        case ROBJ_TYPE_JOBJ:
            break;
        default:
            HSD_Panic(&lbl_801FF258, 0x37D, lbl_801A6DF8);
            break;
        }
        return robj;
    }
    return NULL;
}

void HSD_RObjRemoveAll(HSD_RObj *robj) {
    HSD_RObj *next;
    HSD_RObj *p;
    for (p = robj; p != NULL; p = next) {
        next = p->next;
        if (p != NULL) {
            switch (p->flags & ROBJ_TYPE) {
            case ROBJ_TYPE_JOBJ:
                HSD_JObjUnrefThis(p->u.jobj);
                break;
            case ROBJ_TYPE_EXP:
                HSD_RvalueRemoveAll(p->u.exp.rvalue);
                break;
            }
            HSD_AObjRemove(p->aobj);
            HSD_RObjFree(p);
        }
    }
}

HSD_RObj *HSD_RObjAlloc(void) {
    extern char lbl_801FF274;
    HSD_RObj *robj = HSD_ObjAlloc(&robjAllocData);
    if (robj == NULL) {
        __assert(&lbl_801FF258, 0x3C5, &lbl_801FF274);
    }
    memset(robj, 0, sizeof(HSD_RObj));
    return robj;
}

void HSD_RObjFree(HSD_RObj *robj) {
    HSD_ObjFree(&robjAllocData, robj);
}

void expEvaluate(HSD_Exp *exp, u32 type, void *obj, HSD_ObjUpdateFunc update_func) {
    extern f32 *robjExpArgs;
    extern u32 robjExpArgsMax;
    extern char lbl_801A6E2C[];
    extern M2C_UNK lbl_801FF278;
    Vec scale;
    s32 pad2;
    Vec rotate;
    f32 val[4];
    s32 pad[1];
    s32 bit;
    u32 nb_args;
    HSD_Rvalue *q;
    HSD_JObj *jobj;
    HSD_Rvalue *rvalue;
    f32 *args;
    if (exp->nb_args == (u32) -1) {
        q = exp->rvalue;
        nb_args = 0;
        for (; q != NULL; q = q->next) {
            nb_args += HSD_GetNbBits(q->flags);
        }
        exp->nb_args = nb_args;
    }
    if (robjExpArgs == NULL) {
        if (robjExpArgsMax == 0) {
            robjExpArgsMax = 100;
        }
        robjExpArgs = (f32 *) HSD_MemAlloc(robjExpArgsMax * 4);
    }
    if (robjExpArgsMax < exp->nb_args) {
        OSReport(lbl_801A6E2C, exp->nb_args, robjExpArgsMax);
        HSD_Panic(&lbl_801FF258, 0x41B, &lbl_801FF278);
    }
    args = robjExpArgs;
    rvalue = exp->rvalue;
    for (; rvalue != NULL; rvalue = rvalue->next) {
        jobj = rvalue->jobj;
        if (jobj == NULL) {
            __assert(&lbl_801FF258, 0x424, &lbl_801FF268);
        }
        HSD_JObjSetupMatrix(rvalue->jobj);
        for (bit = 1; bit != 0 && (u32) bit <= rvalue->flags; bit <<= 1) {
            switch (rvalue->flags & bit) {
            case 0x1: *args = 57.29578f * jobj->rotate.x; args++; break;
            case 0x2: *args = 57.29578f * jobj->rotate.y; args++; break;
            case 0x4: *args = 57.29578f * jobj->rotate.z; args++; break;
            case 0x8: break;
            case 0x10: *args = jobj->translate.x; args++; break;
            case 0x20: *args = jobj->translate.y; args++; break;
            case 0x40: *args = jobj->translate.z; args++; break;
            case 0x80: *args = jobj->scale.x; args++; break;
            case 0x100: *args = jobj->scale.y; args++; break;
            case 0x200: *args = jobj->scale.z; args++; break;
            case 0x400: break;
            case 0x800: break;
            case 0x10000: HSD_MtxGetRotation(jobj->mtx, &rotate); *args = 57.29578f * rotate.x; args++; break;
            case 0x20000: HSD_MtxGetRotation(jobj->mtx, &rotate); *args = 57.29578f * rotate.y; args++; break;
            case 0x40000: HSD_MtxGetRotation(jobj->mtx, &rotate); *args = 57.29578f * rotate.z; args++; break;
            case 0x100000: *args = jobj->mtx[0][3]; args++; break;
            case 0x200000: *args = jobj->mtx[1][3]; args++; break;
            case 0x400000: *args = jobj->mtx[2][3]; args++; break;
            case 0x800000: HSD_MtxGetScale(jobj->mtx, &scale); *args = scale.x; args++; break;
            case 0x1000000: HSD_MtxGetScale(jobj->mtx, &scale); *args = scale.y; args++; break;
            case 0x2000000: HSD_MtxGetScale(jobj->mtx, &scale); *args = scale.z; args++; break;
            }
        }
    }
    if (exp->is_bytecode) {
        val[0] = HSD_ByteCodeEval((u8 *) exp->func, robjExpArgs, exp->nb_args);
    } else {
        val[0] = exp->func(robjExpArgs);
    }
    if (type - 1 <= 2) {
        val[0] = 0.017453292f * val[0];
    }
    update_func(obj, type, val);
}

f32 dummy_func(f32 *args) {
    return 0.0f;
}

void HSD_RvalueRemoveAll(HSD_Rvalue *rvalue) {
    HSD_Rvalue *next;
    HSD_Rvalue *p = rvalue;
    while (p != NULL) {
        next = p->next;
        if (p != NULL) {
            HSD_JObjUnrefThis(p->jobj);
            HSD_ObjFree(&rvalueAllocData, p);
        }
        p = next;
    }
}

static inline HSD_Rvalue *HSD_RvalueAlloc(void) {
    extern char lbl_801FF27C;
    HSD_Rvalue *rvalue = HSD_ObjAlloc(&rvalueAllocData);
    if (rvalue == NULL) {
        __assert(&lbl_801FF258, 0x485, &lbl_801FF27C);
    }
    memset(rvalue, 0, sizeof(HSD_Rvalue));
    return rvalue;
}

static inline HSD_Rvalue *loadRvalue(HSD_RvalueObjDesc *desc) {
    HSD_Rvalue *rvalue;
    HSD_Rvalue *list = NULL;
    HSD_Rvalue **p = &list;

    if (desc == NULL) {
        return NULL;
    }
    for (; desc->jobj_id != NULL; desc++) {
        rvalue = HSD_RvalueAlloc();
        *p = rvalue;
        (*p)->flags = desc->flags;
        p = &(*p)->next;
    }
    return list;
}

void expLoadDesc(HSD_Exp *exp, HSD_ExpDesc *desc) {
    memset(exp, 0, sizeof(HSD_Exp));
    if (desc != NULL) {
        if (desc->func != NULL) {
            exp->func = desc->func;
        } else {
            exp->func = dummy_func;
        }
        exp->rvalue = loadRvalue(desc->rvalue);
        exp->nb_args = -1;
    }
}

void bcexpLoadDesc(HSD_Exp *exp, HSD_ExpDesc *desc) {
    memset(exp, 0, sizeof(HSD_Exp));
    if (desc != NULL) {
        if (desc->func != NULL) {
            exp->func = desc->func;
        } else {
            exp->func = NULL;
        }
        exp->rvalue = loadRvalue(desc->rvalue);
        exp->nb_args = -1;
        exp->is_bytecode = 1;
    }
}

void HSD_RvalueResolveRefsAll(HSD_Rvalue *rvalue, HSD_RvalueObjDesc *desc) {
    char *strings = lbl_801A6D68;
    s32 pad[2];

    if (desc == NULL) {
        return;
    }
    for (; rvalue != NULL && desc->jobj_id != NULL; rvalue = rvalue->next, desc++) {
        if (rvalue != NULL && desc != NULL) {
            HSD_JObjUnrefThis(rvalue->jobj);
            rvalue->jobj = HSD_IDGetDataFromTable(NULL, (u32) desc->jobj_id, NULL);
            if (rvalue->jobj == NULL) {
                __assert(&lbl_801FF258, 0x4F2, strings + 0x130);
            }
            iref_INC(rvalue->jobj, strings);
        }
    }
}
