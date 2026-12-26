/* 0x800B083C-0x800B3848. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80017E34.h"
#include "auto/text_80021D60.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_800B083C.h"
#include "auto/text_800BBB4C.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/perf.h"
#include "dolphin/dtk.h"
#include "dolphin/mtx.h"
#include "string.h"

static s32 jobjCountJoints;
static s32 jobjCountDObjs;
static s32 jobjCountMObjs;
static s32 jobjFindDepth;
static void *jobjFindNthResult;
static Fade *fadeCur;
static u16 objListCounts[4]; /* objects in each list of objLists */
static s32 objLists[4][256]; /* cameras, lights, models and an unused list */

/* names of the flags of HSD_JObj, HSD_MObj (render mode) and HSD_PObj */
static char *jobjFlagNames[32] = {
    "JOBJ_SKELTON", "JOBJ_SKELTON_ROOT", "JOBJ_ENVELOPE_MODEL", "JOBJ_CLASSICAL_SCALING",
    "JOBJ_HIDDEN", "JOBJ_PTCL", "JOBJ_MTX_DIRTY", "JOBJ_LIGHTING", "JOBJ_TEXGEN",
    "JOBJ_BILLBOARD", "JOBJ_BILLBOARD", "JOBJ_BILLBOARD", "JOBJ_INSTANCE",
    "JOBJ_PBILLBOARD", "JOBJ_SPLINE", "JOBJ_FLIP_IK", "JOBJ_SPECULAR",
    "JOBJ_USE_QUATERNION", "JOBJ_OPA", "JOBJ_XLU", "JOBJ_TEXEDGE", "JOBJ_TYPE", "JOBJ_TYPE",
    "JOBJ_USER_DEFINED_MTX\011", "JOBJ_MTX_INDEPEND_PARENT", "JOBJ_MTX_INDEPEND_SRT\011",
    "JOBJ_26", "JOBJ_27", "JOBJ_ROOT_OPA", "JOBJ_ROOT_XLU", "JOBJ_ROOT_TEXEDGE",
    "JOBJ_SHADOW ",
};
static char *renderFlagNames[32] = {
    "RENDER_CONSTANT", "RENDER_VERTEX", "RENDER_DIFFUSE", "RENDER_SPECULAR", "RENDER_TEX0",
    "RENDER_TEX1", "RENDER_TEX2", "RENDER_TEX3", "RENDER_TEX4", "RENDER_TEX5",
    "RENDER_TEX6", "RENDER_TEX7", "RENDER_TOON", "RENDER_13", "RENDER_14", "RENDER_15",
    "RENDER_16", "RENDER_17", "RENDER_18", "RENDER_19", "RENDER_20", "RENDER_21",
    "RENDER_22", "RENDER_23", "RENDER_24", "RENDER_25", "RENDER_SHADOW",
    "RENDER_ZMODE_ALWAYS", "RENDER_DF_NONE", "RENDER_NO_ZUPDATE", "RENDER_XLU",
    "RENDER_USER",
};
static char *pobjFlagNames[16] = {
    "POBJ_00 ", "POBJ_01 ", "POBJ_02 ", "POBJ_03 ", "POBJ_04 ", "POBJ_05 ", "POBJ_06 ",
    "POBJ_07 ", "POBJ_08 ", "POBJ_09 ", "POBJ_10 ", "POBJ_11 ", "POBJ_SHAPEANIM",
    "POBJ_ENVELOPE", "POBJ_CULLFRONT", "POBJ_CULLBACK",
};
static char **objFlagNames[3] = {jobjFlagNames, renderFlagNames, pobjFlagNames};

static inline f32 absBits(f32 x) {
    *(u32 *)&x &= 0x7FFFFFFF;
    return x;
}

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

void vecZero(f32 *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

void vec4Zero(f32 *v) {
    v[0] = v[1] = v[2] = v[3] = 0.0f;
}

void vec4SetUnitX(f32 *v) {
    v[1] = v[2] = v[3] = 0.0f;
    v[0] = 1.0f;
}

void vec4SetUnitY(f32 *v) {
    v[0] = v[2] = v[3] = 0.0f;
    v[1] = 1.0f;
}

void mtxIdentity(f32 *p) {
    p[0] = p[5] = p[10] = 1.0f;
    p[1] = p[2] = p[3] = p[4] = p[6] = p[7] = p[8] = p[9] = p[11] = 0.0f;
}

void mtxGetAxis(void *arg0, u8 arg1, void *arg2) {
    switch ((s32) arg1) {                           /* irregular */
    case 0x78:
    case 0x58:
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x10);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x20);
        return;
    case 0x79:
    case 0x59:
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 4);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x14);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x24);
        return;
    case 0x7A:
    case 0x5A:
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 8);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x18);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x28);
        return;
    }
}

void vecClamp(f32 *arg0, f32 *arg1, f32 lo, f32 hi) {
    if (arg0[0] < lo) {
        arg1[0] = lo;
    }
    if (arg0[1] < lo) {
        arg1[1] = lo;
    }
    if (arg0[2] < lo) {
        arg1[2] = lo;
    }
    if (arg0[0] > hi) {
        arg1[0] = hi;
    }
    if (arg0[1] > hi) {
        arg1[1] = hi;
    }
    if (arg0[2] > hi) {
        arg1[2] = hi;
    }
}

void vecClampYZ(f32 *arg0, f32 *arg1, f32 lo, f32 hi) {
    if (arg0[1] < lo) {
        arg1[1] = lo;
    }
    if (arg0[2] < lo) {
        arg1[2] = lo;
    }
    if (arg0[1] > hi) {
        arg1[1] = hi;
    }
    if (arg0[2] > hi) {
        arg1[2] = hi;
    }
}

void vecTruncDecimals(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, f32 *, 0) = truncDecimals(arg1, M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg2, f32 *, 4) = truncDecimals(arg1, M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(arg2, f32 *, 8) = truncDecimals(arg1, M2C_FIELD(arg0, f32 *, 8));
}

void mtxGetTrans(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
}

void mtxClearTrans(f32 *arg0) {
    arg0[3] = arg0[7] = arg0[0xB] = 0.0f;
}

void mtxSetTransVec(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg1, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 8);
}

void mtxSetTrans(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0xC) = farg0;
    M2C_FIELD(arg0, f32 *, 0x1C) = farg1;
    M2C_FIELD(arg0, f32 *, 0x2C) = farg2;
}

void mtxCopyTrans(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
}

/* not in the game, but their strings are; GUESS: names and code */
void mtxPrint(f32 (*m)[4]) {
    OSReport("Mtx %+2.4f,%+2.4f,%+2.4f:%+2.4f\n", m[0][0], m[0][1], m[0][2], m[0][3]);
    OSReport("    %+2.4f,%+2.4f,%+2.4f:%+2.4f\n", m[1][0], m[1][1], m[1][2], m[1][3]);
    OSReport("    %+2.4f,%+2.4f,%+2.4f:%+2.4f\n", m[2][0], m[2][1], m[2][2], m[2][3]);
}

void vecPrint(f32 *v) {
    OSReport("Vec %+2.4f,%+2.4f,%+2.4f\n", v[0], v[1], v[2]);
}

/* swaps the x and y axes */
static f32 mtxAxisSwap[3][4] = {
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {1.0f, 0.0f, 0.0f, 0.0f},
};

void mtxSwapAxes(void *arg0, void *arg1) {
    PSMTXConcat(arg0, mtxAxisSwap, arg1);
}

/* factor and its reciprocal for 1 to 8 decimals */
static f32 truncScales[8][2] = {
    {10.0f, 0.1f},
    {100.0f, 0.01f},
    {1000.0f, 0.001f},
    {10000.0f, 0.0001f},
    {100000.0f, 1e-05f},
    {1000000.0f, 1e-06f},
    {1e+07f, 1e-07f},
    {1e+08f, 1e-08f},
};

f32 truncDecimals(u32 arg0, f32 farg0) {
    u32 i;
    f32 res;
    f64 tmp;
    if (arg0 != 0U) {
        i = arg0 - 1;
        if (i > 7U) {
            i = 7;
        }
        res = (f32) (s32) (farg0 * truncScales[i][0]) * truncScales[i][1];
    } else {
        res = (f32) (s32) farg0;
    }
    return res;
}

void mtxMultVec(f32 *out, void *a, f32 *v) {
    if (0.0f == absBits(v[2]) + (absBits(v[0]) + absBits(v[1]))) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    PSMTXMultVec(a, (Vec *) v, (Vec *) out);
}

void mtxMultVecSR(f32 *out, f32 *m, f32 *v) {
    f32 t[12];
    if (0.0f == absBits(v[2]) + (absBits(v[0]) + absBits(v[1]))) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    t[0] = m[0]; t[4] = m[4]; t[8] = m[8];
    t[1] = m[1]; t[5] = m[5]; t[9] = m[9];
    t[2] = m[2]; t[6] = m[6]; t[10] = m[10];
    t[11] = 0.0f; t[7] = 0.0f; t[3] = 0.0f;
    PSMTXMultVec((f32 (*)[4]) t, (Vec *) v, (Vec *) out);
}

s32 vecNormalize(f32 *arg0, f32 *arg1, u8 arg2) {
    f32 *x = &arg1[0];
    f32 *y;
    f32 *z;
    f32 *out = arg0;
    f32 len;

    if (fabs_bits(arg1[0]) + fabs_bits(*(y = &arg1[1])) + fabs_bits(*(z = &arg1[2]))) {
        len = PSVECMag((Vec *) arg1);
        if (0.0f != len) {
            len = 1.0f / len;
            out[0] = *x * len;
            out[1] = *y * len;
            out[2] = *z * len;
        }
        return 1;
    }
    switch (arg2) {
    case 0x78:
    case 0x58:
        out[0] = 1.0f;
        out[1] = out[2] = 0.0f;
        break;
    case 0x79:
    case 0x59:
        out[1] = 1.0f;
        out[0] = out[2] = 0.0f;
        break;
    case 0x7A:
    case 0x5A:
        out[2] = 1.0f;
        out[0] = out[1] = 0.0f;
        break;
    }
    return 0;
}

f32 vecGetYawDeg(void *arg0) {
    return 0.0054931640625f * (f32) mathAtan2(M2C_FIELD(arg0, f32 *, 0), -M2C_FIELD(arg0, f32 *, 8));
}

static inline f32 sqrtf_inline(f32 d) {
    if (d > 0.0f) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = 0.5 * r * -(((f64) d * (r * r)) - 3.0);
        r = 0.5 * r * -(((f64) d * (r * r)) - 3.0);
        r = 0.5 * r * -(((f64) d * (r * r)) - 3.0);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

void vecDirToAngleDeg(f32 *arg0, f32 *arg1) {
    f32 y = arg1[1];
    arg0[1] = 0.0054931640625f * (f32) mathAtan2(arg1[2], y);
    arg0[0] = 0.0054931640625f * (f32) mathAtan2(arg1[0], sqrtf_inline(y * y + arg1[2] * arg1[2]));
    arg0[2] = 0.0f;
    arg0[3] = arg1[3];
}

void vecAngleToDirDeg(f32 *out, f32 *in) {
    f32 *tbl = sinTable;
    f32 y;
    f32 pad[2];
    s32 a = ((s32)(182.04445f * in[0]) + 2) >> 2;
    s32 b = ((s32)(182.04445f * in[1]) + 2) >> 2;
    f32 c = tbl[(a + 0x1000) & 0x3FFF];
    f32 d = tbl[a & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = c;
    y = in[1];
    *(u32 *)&y &= 0x7FFFFFFF;
    if (y > 90.0f) {
        out[1] = e * d;
    } else {
        out[1] = e * -d;
    }
    out[2] = f * c;
    out[3] = in[3];
}

MtxPtr jobjGetMtx(HSD_JObj *jobj) {
    return jobj->mtx;
}

void fn_800B1104(HSD_GObj *unused0) {

}

void gobjAnimAll(HSD_GObj *gobj) {
    u8 t = gobj->obj_kind;
    if (t == gobjKindJObj) {
        void *q = gobj->hsd_obj;
        if (q != 0) {
            HSD_JObjAnimAll(q);
        }
    } else if (t == gobjKindLObj) {
        void *q = gobj->hsd_obj;
        if (q != 0) {
            HSD_LObjAnimAll(q);
        }
    }
}

void jobjCountReset(void) {
    jobjCountMObjs = 0;
    jobjCountDObjs = 0;
    jobjCountJoints = 0;
    jobjFindDepth = 0;
    jobjFindNthResult = 0;
}

s32 jobjCountGet(s32 arg0) {
    switch (arg0) {
    default:
        return jobjCountJoints;
    case 1:
        return jobjCountDObjs;
    case 2:
        return jobjCountMObjs;
    case 3:
        return jobjFindDepth;
    }
}

void *jobjFindNth(Node800B *arg0, u32 arg1, s32 arg2) {
    if (arg0 == NULL || jobjFindNthResult != NULL) {
        return jobjFindNthResult;
    }
    if (jobjFindNthResult == NULL && (u32)jobjCountJoints == arg1) {
        jobjFindNthResult = arg0;
        return arg0;
    }
    jobjCountJoints += 1;
    if ((arg0 = (arg0 == NULL) ? NULL : arg0->child) != NULL) {
        jobjFindDepth += 1;
        while (arg0 != NULL) {
            jobjFindNth(arg0, arg1, arg2);
            arg0 = (arg0 == NULL) ? NULL : arg0->next;
        }
        jobjFindDepth -= 1;
    }
    return jobjFindNthResult;
}

/* debug output, compiled out in the release build */
#define JOBJ_REPORT (void)

static inline s32 ref_CNT(void *o) {
    if (((HSD_Obj *) o)->ref_count == HSD_OBJ_NOREF) {
        return -1;
    }
    return ((HSD_Obj *) o)->ref_count;
}

static inline HSD_JObj *HSD_JObjGetChild(HSD_JObj *jobj) {
    return (jobj == NULL) ? NULL : jobj->child;
}

static inline HSD_JObj *HSD_JObjGetNext(HSD_JObj *jobj) {
    return (jobj == NULL) ? NULL : jobj->next;
}

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : NULL;
}

static inline HSD_MObj *HSD_DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : NULL;
}

static inline void reportRefCount(void *o) {
    if (((HSD_Obj *) o)->ref_count != HSD_OBJ_NOREF) {
        JOBJ_REPORT(((HSD_Obj *) o)->ref_count);
    }
}

static inline void countMObjs(HSD_JObj *jobj) {
    HSD_DObj *dobj;

    for (dobj = HSD_JObjGetDObj(jobj); dobj != NULL; dobj = HSD_DObjGetNext(dobj)) {
        HSD_MObj *mobj;

        jobjCountDObjs += 1;
        mobj = HSD_DObjGetMObj(dobj);
        if (mobj != NULL) {
            jobjCountMObjs += 1;
        }
    }
}

static inline void countDObjs(HSD_JObj *jobj) {
    HSD_DObj *dobj = HSD_JObjGetDObj(jobj);

    if (dobj != NULL) {
        jobjCountDObjs += 1;
        for (dobj = HSD_DObjGetNext(dobj); dobj != NULL; dobj = HSD_DObjGetNext(dobj)) {
            jobjCountDObjs += 1;
        }
    }
}

void jobjCountTree(HSD_JObj *arg0, s32 arg1) {
    typedef struct { u8 d[0x100]; } Blk;

    if (arg0 == NULL) return;
    jobjCountJoints += 1;
    switch (arg1) {
    default:
        reportRefCount(arg0);
        break;
    case 1:
        if (ref_CNT(arg0) != 0) {
            reportRefCount(arg0);
        }
        break;
    case 2:
        countDObjs(arg0);
        break;
    case 3:
        countDObjs(arg0);
        break;
    case 0x10: {
        Blk buf = {
            {
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            },
        };
        s32 names;
        countDObjs(arg0);
        names = (s32) objFlagNames[0];
        strcatFlagNames((s32) &buf, (s32 *) names, HSD_JObjGetFlags(arg0));
        break;
    }
    case 0xFF:
        countMObjs(arg0);
        break;
    }
    if ((arg0 = HSD_JObjGetChild(arg0)) != NULL) {
        jobjFindDepth += 1;
        for (; arg0 != NULL; arg0 = HSD_JObjGetNext(arg0)) {
            jobjCountTree(arg0, arg1);
        }
        jobjFindDepth -= 1;
    }
}

s32 gobjFreeList(u8 arg0) {
    s32 n = 0;
    HSD_GObj *v;
    while ((s32) (v = gobjPLinkHeads[arg0]) != 0) {
        HSD_GObjFree(v);
        n++;
    }
    return n;
}

s32 gobjFreeByClass(u16 arg0) {
    s32 n = 0;
    HSD_GObj *gobj;
    while ((s32) (gobj = gobjFind(arg0)) != 0) {
        HSD_GObjFree(gobj);
        n++;
    }
    return n;
}

void strcatFlagNames(s32 arg0, s32 *arg1, u32 arg2) {
    u8 i;
    u8 first = 0;
    u8 bit = 1;
    for (i = 0; i < 0x20; i++) {
        if (arg2 & bit) {
            if (first) {
                strcat((char *) arg0, "|");
            }
            strcat((char *) arg0, (void *)arg1[i]);
            first = 1;
        }
        bit <<= 1;
    }
}

void testMenuInit(s32 *p, void *arg1, s16 arg2, s16 arg3) {
    f32 f;
    *(s16 *)((char *)p + 8) = arg2;
    *(s16 *)((char *)p + 0xA) = arg3;
    p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[8] = 0; p[7] = 0;
    p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0; p[14] = 0;
    p[15] = 0; p[16] = 0; p[17] = 0; p[18] = 0; p[19] = 0; p[20] = 0;
    p[21] = 0; p[22] = 0; p[23] = 0; p[24] = 0; p[25] = 0; p[26] = 0;
    p[27] = 0; p[28] = 0;
    f = 0.0f;
    ((f32 *)p)[29] = f;
    ((f32 *)p)[30] = f;
    ((f32 *)p)[31] = f;
    ((f32 *)p)[32] = f;
    p[33] = 0; p[34] = 0; p[35] = 0; p[36] = 0;
    p[37] = 0; p[38] = 0; p[39] = 0; p[40] = 0;
    p[41] = (s32) arg1;
}

s32 padAdjustWrapV(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = padAll.repeat;
    if (flags & 8) {
        *arg0 -= arg1;
        if (arg2 != 0 && *arg0 < 0) {
            *arg0 = arg2 - 1;
        }
        return 1;
    }
    if (flags & 4) {
        *arg0 += arg1;
        if (arg2 != 0 && *arg0 >= arg2) {
            *arg0 = 0;
        }
        return 1;
    }
    return 0;
}

s32 padAdjustClampH(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = padAll.repeat;
    if (flags & 1) {
        *arg0 -= arg1;
        if (arg2 != 0 && *arg0 < 0) {
            *arg0 = 0;
        }
        return 1;
    }
    if (flags & 2) {
        *arg0 += arg1;
        if (arg2 != 0 && *arg0 >= arg2) {
            *arg0 = arg2 - 1;
        }
        return 1;
    }
    return 0;
}

s32 padAdjustWrapH(s32 *arg0, s32 arg1, s32 arg2) {
    u32 flags = padAll.repeat;
    if (flags & 1) {
        *arg0 -= arg1;
        if (arg2 != 0 && *arg0 < 0) {
            *arg0 = arg2 - 1;
        }
        return 1;
    }
    if (flags & 2) {
        *arg0 += arg1;
        if (arg2 != 0 && *arg0 >= arg2) {
            *arg0 = 0;
        }
        return 1;
    }
    return 0;
}

s32 padAdjustClampHF(f32 *p, f32 a, f32 b) {
    u32 f = padAll.repeat;
    if (f & 1) {
        *p -= a;
        if (b && *p < 0.0f) {
            *p = 0.0f;
        }
        return 1;
    }
    if (f & 2) {
        *p += a;
        if (b && *p > b) {
            *p = b;
        }
        return 1;
    }
    return 0;
}

s32 padSetFlagOnPress(u32 *p, u32 m, u32 v) {
    if (padAll.pressed & m) {
        *p |= v;
        return 1;
    }
    return 0;
}

s32 padClearFlagOnPress(u32 *p, u32 m, u32 v) {
    if (padAll.pressed & m) {
        *p &= ~v;
        return 1;
    }
    return 0;
}

s32 padToggleFlagOnPress(u32 *p, u32 m, u32 v) {
    if (padAll.pressed & m) {
        *p ^= v;
        return 1;
    }
    return 0;
}

typedef void (*Fn)(void);
s32 testMenuDraw(u8 *arg0) {
    if (*(Fn *)(arg0 + 0xA4) != NULL) {
        (*(Fn *)(arg0 + 0xA4))();
        return 1;
    }
    return 0;
}

void fadeStart(s16 arg0, u16 arg1) {
    if (fadeCur != NULL) {
        if (arg1 & 0x400) {
            fadeCur->flags = arg1 & ~0x400;
        } else {
            fadeCur->flags = arg1 | 0x400;
        }
        fadeCur->done = 0;
        fadeCur->delay = arg0;
        textFlagsAnd(-5);
    }
}

void fadeSetHold(s16 arg0) {
    if (fadeCur != NULL) {
        fadeCur->hold = arg0;
    }
}

/* Per-frame step that takes v3 to its target v2 in v0 frames. */
static inline void setEntryStep(LblEnt *e) {
    e->v1 = (e->v2 - e->v3) / e->v0;
}

void fadeTo(u32 arg0, f32 farg0, f32 farg1) {
    if (fadeCur != NULL && arg0 < 4U && !(fadeCur->flags & 0x800)) {
        fadeCur->active &= ~(1 << arg0);
        fadeCur->e[arg0].v2 = farg0;
        fadeCur->e[arg0].v0 = farg1;
        setEntryStep(&fadeCur->e[arg0]);
        fadeCur->done &= ~(1 << arg0);
    }
}

void fadeFromTo(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    if (fadeCur != NULL && arg0 < 4U && !(fadeCur->flags & 0x800)) {
        fadeCur->active &= ~(1 << arg0);
        fadeCur->e[arg0].v3 = farg0;
        fadeCur->e[arg0].v2 = farg1;
        fadeCur->e[arg0].v0 = farg2;
        setEntryStep(&fadeCur->e[arg0]);
        fadeCur->done &= ~(1 << arg0);
    }
}

void fadeSetLayer(u8 arg0) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->layer = arg0;
    }
}

void fadeSetFlags(s16 arg0) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->flags = arg0;
    }
}

void fadeFlagsOr(s16 arg0) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->flags |= arg0;
    }
}

void fadeFlagsAnd(s16 arg0) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->flags &= arg0;
    }
}

s32 fadeFlagsTest(u16 arg0) {
    Fade *p = fadeCur;
    if (p != NULL) {
        return p->flags & arg0;
    }
    return 0;
}

u8 fadeGetDone(void) {
    Fade *p = fadeCur;
    if (p != NULL) {
        return p->done;
    }
    return 0;
}

u16 fadeGetHold(void) {
    Fade *p = fadeCur;
    if (p != NULL) {
        return p->hold;
    }
    return 0;
}

void fadeRun(void) {
    if (fadeCur != NULL) {
        taskRun((s32 *) fadeCur);
    }
}

s32 fadeTask(Fade *obj, u32 arg1) {
    int i, done;
    if (arg1 != 0) {
        return 0;
    }
    switch (obj->state) {
    case 0:
        if (fadeCur != 0) {
            taskDelete(obj);
            break;
        }
        fadeCur = obj;
        obj->active = 0;
        obj->flags = 1;
        obj->unk8 = 0;
        obj->done = 0;
        obj->layer = 7;
        obj->delay = 0;
        obj->hold = 0;
        for (i = 0; i < 4; i++) {
            obj->e[i].v0 = obj->e[i].v1 = obj->e[i].v2 = obj->e[i].v3 = 0.0f;
        }
        obj->state++;
        break;
    case 1:
        if (obj->flags & 2) {
            obj->state = 0xF0;
            goto f0;
        }
        if (obj->flags & 1) {
            if (obj->unk8 & 1) {
                obj->unk8 &= ~1;
                textFlagsAnd(-5);
            }
            return 0;
        }
        if (pauseState.active == 0 || !(obj->flags & 0x40)) {
            if (obj->delay != 0) {
                obj->delay--;
            } else {
                for (i = done = 0; i < 4; i++) {
                    if (obj->e[i].v0 > 0.0f) {
                        obj->e[i].v3 += obj->e[i].v1;
                        obj->e[i].v0 -= 1.0f;
                        if (obj->e[i].v0 <= 0.0f) {
                            obj->e[i].v3 = obj->e[i].v2;
                            done++;
                            obj->done |= 1 << i;
                        }
                    } else {
                        done++;
                    }
                }
                if (i == done) {
                    if (obj->flags & 4) {
                        obj->flags |= 1;
                    } else if (obj->hold != 0) {
                        obj->hold--;
                        if (obj->hold == 0) {
                            obj->flags |= 1;
                        }
                    }
                }
            }
        }
        if (!(obj->flags & 0x1000) && obj->layer != 7) {
            obj->layer = 7;
        }
        if (obj->flags & 0x400) {
            obj->unk8 |= 1;
            textFlagsOr(4);
        } else {
            obj->unk8 &= ~1;
            textFlagsAnd(-5);
        }
        spriteBeginCentered(0, obj->layer);
        if (obj->flags & 0x80) {
            spriteCurFlagsOr(0x26);
        } else if (obj->flags & 0x100) {
            spriteCurFlagsOr(0x36);
        } else if (obj->flags & 0x200) {
            spriteCurFlagsOr(0x46);
        }
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetSize(0x280, 0x1E0);
        if (obj->flags & 8) {
            spriteCurSetTexFlags(0x10);
            if (obj->flags & 0x10) {
                spriteCurSetRotZ(obj->e[2].v3);
            }
            if (obj->flags & 0x20) {
                spriteCurSetScale(obj->e[3].v3);
            }
        }
        spriteCurSetAlpha(obj->e[0].v3);
        spriteCurSetRGB(obj->e[1].v3, obj->e[1].v3, obj->e[1].v3);
        spriteCurClear();
        break;
    case 0xF0:
    f0:
        obj->state = 0xF1;
    case 0xF1:
        fadeCur = 0;
        taskDelete(obj);
        break;
    }
    return 0;
}

void testCamSetTarget(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) M2C_FIELD(arg1, f32 *, 8);
}

void testCamControl(s32 arg0, s32 arg1) {
    extern void fightCamPan(s32, f32, f32);
    s32 obj = arg0;
    if (arg1 & 1) {
        if (!(padStates[0].held & 0x10)) {
            fightCamOrbit(obj, padStates[0].stickX, padStates[0].stickY);
        } else {
            fightCamPan(obj, 0.5 * padStates[0].stickX, 0.5 * padStates[0].stickY);
        }
        if (!(arg1 & 0x10)) {
            fightCamDolly(obj, 0.0f, padStates[0].analogR + padStates[1].analogR - padStates[0].analogL - padStates[1].analogL);
        }
    } else {
        if (!(padStates[0].held & 0x10)) {
            fightCamOrbit(obj, padStates[0].subStickX, padStates[0].subStickY);
        } else {
            fightCamPan(obj, 0.5 * padStates[0].subStickX, 0.5 * padStates[0].subStickY);
        }
        if (!(arg1 & 0x10)) {
            fightCamDolly(obj, 0.0f, padStates[0].analogR + padStates[1].analogR - padStates[0].analogL - padStates[1].analogL);
        }
    }
}

/* Texture viewer (debug menu) */

typedef struct TexInfo {
    u32 unk0;
    u8 pad4[8];
    u32 width;
    u32 height;
    u16 unk14;
} TexInfo;


s32 testTxgTask(TexTest *obj, u32 arg1) {
    extern u32 *texIdFind(u16);
    extern void spriteCurSetTex(u8, u8, u8);
    u16 *no = &obj->no;
    s16 *idx = &obj->idx;
    s16 *pal = &obj->pal;
    s16 *lod = &obj->lod;
    s16 *timer = &obj->timer;
    s16 *msg = &obj->msg;
    Vec2S *pos = &obj->pos;
    Vec2S *uv = &obj->uv;
    Vec2S *size = &obj->size;
    Vec2S *ofs = &obj->ofs;
    f32 *rot = &obj->rot;
    f32 st[8];
    char name[0x100];
    u32 *tex;
    TexInfo *info;
    s32 file;
    f32 s0, t0, s1, t1;

    if (arg1 != 0) {
        if (arg1 & 1) {
            obj->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (obj->state) {
    case 0:
        obj->flags = 0;
        *no = 0;
        *idx = 0;
        *pal = 0;
        *lod = 0;
        *timer = 0;
        *msg = 0;
        pos->x = 0x140;
        pos->y = 0xF0;
        uv->x = 0;
        uv->y = 0;
        size->x = 0x10;
        size->y = 0x10;
        ofs->x = 0;
        ofs->y = 0;
        *rot = 1.0f;
        obj->state++;
        break;
    case 1:
        tex = texIdFind(*no);
        dbgSetPos(0x10, 0x158, 0);
        if (!(padAll.held & 0x10)) {
            dbgPrintf("TEX_ID %x:GROUP %d:TEX %d:TLUT %d:", *no, *idx, *pal, *lod);
            if (obj->flags & 1) {
                dbgPrintf("NEAR ");
            }
            if (obj->flags & 2) {
                dbgPrintf("BACK ");
            }
            if (obj->flags & 4) {
                dbgPrintf("OFF ");
            }
            if (!(obj->flags & 8)) {
                dbgPrintf("LINK ");
            }
            dbgPrintf("\nUV ");
            if (uv->x % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, "%3d", uv->x);
            } else {
                dbgPrintf("%3d", uv->x);
            }
            dbgPrintf(",");
            if (uv->y % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, "%3d", uv->y);
            } else {
                dbgPrintf("%3d", uv->y);
            }
            dbgPrintf(":SIZE ");
            if (size->x % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, "%3d", size->x);
            } else {
                dbgPrintf("%3d", size->x);
            }
            dbgPrintf(",");
            if (size->y % 8 == 0) {
                dbgPrintfColor(0xFFFF00FF, "%3d", size->y);
            } else {
                dbgPrintf("%3d", size->y);
            }
            dbgPrintf(":SCALE %2.2f\n", *rot);
        } else {
            dbgPrintf("POS %3d %3d:", ofs->x, ofs->y);
            if (obj->flags & 1) {
                dbgPrintf("NEAR ");
            }
            if (obj->flags & 2) {
                dbgPrintf("BACK ");
            }
            if (obj->flags & 4) {
                dbgPrintf("OFF ");
            }
            if (!(obj->flags & 8)) {
                dbgPrintf("LINK ");
            }
            dbgPrintf("\n");
        }
        if (*timer != 0) {
            (*timer)--;
            switch (*msg) {
            case 0:
                dbgPrintf("file load Tex_id : %x\n", *no);
                break;
            case 1:
                dbgPrintf("file load error\n");
                break;
            case 2:
                dbgPrintf("fileserver error\n");
                break;
            case 16:
                dbgPrintf("file load Tex_id : %x\n", *no);
                break;
            case 17:
                dbgPrintf("file load error\n");
                break;
            case 18:
                dbgPrintf("filefind error\n");
                break;
            }
        }
        if (tex != NULL) {
            info = (TexInfo *) texIdGetTexture(*no, *idx);
            s0 = (f32)uv->x / (f32)info->width;
            t0 = (f32)uv->y / (f32)info->height;
            s1 = (f32)(uv->x + size->x) / (f32)info->width;
            t1 = (f32)(uv->y + size->y) / (f32)info->height;
            st[0] = s0;
            st[1] = t0;
            st[2] = s1;
            st[3] = t0;
            st[4] = s1;
            st[5] = t1;
            st[6] = s0;
            st[7] = t1;
            if (!(obj->flags & 4)) {
                spriteBegin(*no, 4);
                spriteCurSetTex(*idx, *pal, *lod);
                spriteCurSetPos(ofs->x, ofs->y);
                if (!(obj->flags & 8)) {
                    spriteCurSetTexFlags(0x20);
                }
                spriteCurClear();
            }
            spriteBeginCentered(*no, 4);
            spriteCurSetTex(*idx, *pal, *lod);
            spriteCurFlagsOr(0x3000);
            if (!(obj->flags & 8)) {
                if (obj->flags & 1) {
                    spriteCurSetTexFlags(0x60);
                } else {
                    spriteCurSetTexFlags(0x20);
                }
            } else if (obj->flags & 1) {
                spriteCurSetTexFlags(0x40);
            }
            spriteCurSetPos(pos->x, pos->y);
            spriteCurSetSize(size->x, size->y);
            spriteCurSetUV(st);
            spriteCurSetScale(*rot);
            spriteCurClear();
            if (!(padAll.held & 0x10)) {
                if (!(obj->flags & 4)) {
                    spriteBegin(0, 4);
                    spriteCurSetPos(uv->x + ofs->x, uv->y + ofs->y);
                    if ((sysWork.frame >> 4) & 1) {
                        spriteCurSetColor(0x60);
                    } else {
                        spriteCurSetColor(0xFFFFFF60);
                    }
                    spriteCurSetSize(size->x, size->y);
                    spriteCurClear();
                }
                if (*tex <= *idx) {
                    dbgPrintfColor(0xFF0000FF, "%d ", *tex);
                } else {
                    dbgPrintf("%d ", *tex);
                }
                if (info->unk0 <= *pal) {
                    dbgPrintfColor(0xFF0000FF, "%d ", info->unk0);
                } else {
                    dbgPrintf("%d ", info->unk0);
                }
                if (*lod != 0 && info->unk14 <= *lod) {
                    dbgPrintfColor(0xFF0000FF, "%d", info->unk14);
                } else {
                    dbgPrintf("%d", info->unk14);
                }
                dbgPrintf(":ST (%4.4f,%4.4f)(%4.4f,%4.4f):%3d,%3d\n", pos->x, pos->y, s0, t0, s1, t1);
            }
            if (obj->flags & 2) {
                spriteBegin(0, 3);
                spriteCurSetPos(0, 0);
                spriteCurSetSize(0x280, 0x1E0);
                spriteCurSetColor(0xFF);
                spriteCurClear();
            }
        }
        dbgSetPos(0, 0, 1);
        if (padAll.held & 0x10) {
            if (padAll.held & 0x100) {
                if (padAll.pressed & 0x400) {
                    *timer = 0xB4;
                    if (dvdSelectFile(name, (s32) "txg", 0x10) != 0) {
                        file = txgLoad((s32) name, 0x800);
                        if (file != 0) {
                            for (*no = 1; texIdAdd(file, *no) == 2; (*no)++) {
                            }
                            *msg = 0x10;
                        }
                    } else {
                        *msg = 0x12;
                    }
                } else if (padAll.pressed & 0x200) {
                    *timer = 0xB4;
                    if (hostSelectFile(name, (s32) "txg", 0x10) != 0) {
                        file = txgLoad((s32) name, 0x800);
                        if (file != 0) {
                            for (*no = 1; texIdAdd(file, *no) == 2; (*no)++) {
                            }
                            *msg = 0;
                        }
                    } else {
                        *msg = 2;
                    }
                }
            } else {
                if (padAll.repeat & 8) {
                    ofs->y--;
                } else if (padAll.repeat & 4) {
                    ofs->y++;
                }
                if (padAll.repeat & 1) {
                    ofs->x--;
                } else if (padAll.repeat & 2) {
                    ofs->x++;
                }
                if (padAll.pressed & 0x200) {
                    obj->flags ^= 2;
                }
                if (padAll.pressed & 0x400) {
                    obj->flags ^= 4;
                }
            }
        } else if (padAll.held & 0x800) {
            if (padAll.held & 0x100) {
                if (padAll.repeat & 8) {
                    (*idx)--;
                } else if (padAll.repeat & 4) {
                    (*idx)++;
                }
                if (padAll.repeat & 1) {
                    (*pal)--;
                } else if (padAll.repeat & 2) {
                    (*pal)++;
                }
                if (padAll.repeat & 0x200) {
                    (*lod)--;
                }
                if (padAll.repeat & 0x400) {
                    (*lod)++;
                }
                if (*idx < 0) {
                    *idx = 0;
                }
                if (*pal < 0) {
                    *pal = 0;
                }
                if (*lod < 0) {
                    *lod = 0;
                }
            } else {
                if (padAll.repeat & 8) {
                    size->y--;
                } else if (padAll.repeat & 4) {
                    size->y++;
                }
                if (padAll.repeat & 1) {
                    size->x--;
                } else if (padAll.repeat & 2) {
                    size->x++;
                }
                if (padAll.pressed & 0x400) {
                    obj->flags ^= 1;
                }
                if (padAll.pressed & 0x200) {
                    obj->flags ^= 8;
                }
            }
        } else if (padAll.held & 0x100) {
            if (padAll.repeat & 8) {
                pos->y -= 4;
            } else if (padAll.repeat & 4) {
                pos->y += 4;
            }
            if (padAll.repeat & 1) {
                pos->x -= 4;
            } else if (padAll.repeat & 2) {
                pos->x += 4;
            }
            if (padAll.repeat & 0x200) {
                *rot -= 0.01f;
            }
            if (padAll.repeat & 0x400) {
                *rot += 0.01f;
            }
        } else {
            if (padAll.repeat & 8) {
                uv->y--;
            } else if (padAll.repeat & 4) {
                uv->y++;
            }
            if (padAll.repeat & 1) {
                uv->x--;
            } else if (padAll.repeat & 2) {
                uv->x++;
            }
            if (padAll.repeat & 0x200) {
                do {
                    (*no)--;
                } while (texIdFind(*no) == NULL);
            }
            if (padAll.repeat & 0x400) {
                do {
                    (*no)++;
                } while (texIdFind(*no) == NULL);
            }
        }
        break;
    case 0xF0:
        fileSelectFree();
        obj->state = 0xF1;
    case 0xF1:
        taskDelete(obj);
        break;
    }
    return 0;
}

void keyRecClear(BufState *s) {
    s->data = 0;
    s->count = 0;
    s->flags = 0;
    s->rem = 0;
    s->pos = 0;
    s->hi = 0;
    s->lo = 0xFFFF;
}

void keyRecAlloc(BufState *s, s32 size, u32 flags, s32 alloc) {
    extern int heapAlloc(); /* used differently here than in its header */
    if (alloc != 0) {
        s->data = (u32 *)heapAlloc(mainHeap, size + 4);
        s->count = size / 4;
    }
    s->flags = flags;
    s->rem = 0;
    s->pos = 0;
    s->hi = 0;
    s->lo = 0xFFFF;
}

void keyRecFlagsAnd(s32 *arg0, s32 arg1) {
    *arg0 &= arg1;
}

/* A run is stored as its repeat count and its value. */
static inline u32 packRun(u32 count, u32 value) {
    value |= count << 16;
    return value;
}

s32 keyRecWrite(RunBuf *buf, u16 val) {
    s32 ret;
    if (!(buf->flags & 0x80000000)) {
        if (!(buf->flags & 2)) {
            if (val & 0x3A7F) {
                buf->flags |= 0x80000000;
            }
        } else {
            buf->flags |= 0x80000000;
        }
        buf->value = val;
        buf->count = 0;
        buf->total = 1;
        buf->pos = 0;
        return 0;
    }
    if (buf->pos >= buf->size) {
        if (buf->flags & 1) {
            buf->flags |= 0x40000000;
            buf->pos = 0;
            ret = 1;
        } else {
            buf->data[buf->size] = 0xFFFF;
            buf->count = 0;
            buf->value = 0xFFFF;
            buf->flags |= 0x20000000;
            return -1;
        }
    } else {
        ret = 0;
    }
    if (val == buf->value) {
        if (buf->count < 0xFFFF) {
            buf->count++;
        } else {
            if (buf->flags & 0x40000000) {
                buf->total -= (buf->data[buf->pos] >> 16) + 1;
            }
            buf->data[buf->pos] = packRun(buf->count, val);
            buf->count = 0;
            buf->pos++;
        }
    } else {
        u32 run;
        if (buf->flags & 0x40000000) {
            buf->total -= (buf->data[buf->pos] >> 16) + 1;
        }
        run = buf->value;
        run |= (buf->count << 16) & 0xFFFF0000;
        buf->data[buf->pos] = run;
        buf->count = 0;
        buf->pos++;
        buf->value = val;
    }
    buf->total++;
    return ret;
}

s32 keyRecFinish(BufState *s) {
    if (s->flags & 0x20000000) {
        return s->rem;
    }
    if (s->pos < s->count) {
        if (s->flags & 0x40000000) {
            s->rem -= (s->data[s->pos] >> 16) + 1;
        }
        s->data[s->pos] = packRun(s->hi, s->lo);
        s->pos++;
        if (s->flags & 0x40000000) {
            s->rem -= (s->data[s->pos] >> 16) + 1;
        }
    }
    s->data[s->pos] = 0xFFFF;
    s->hi = 0;
    s->lo = 0xFFFF;
    s->flags |= 0x20000000;
    return s->rem;
}

s32 keyRecGetPercent(void *arg0, s32 arg1) {
    if (!(M2C_FIELD(arg0, s32 *, 0) & 0x40000000)) {
        if (arg1 == 1) {
            return (s32) (M2C_FIELD(arg0, s32 *, 0x14) * 0x64) / (s32) M2C_FIELD(arg0, s32 *, 0x10);
        }
        if (arg1 != 0) {
            return (s32) (M2C_FIELD(arg0, s32 *, 0x14) * 0x64) / (s32) M2C_FIELD(arg0, s32 *, 8);
        }
        return (s32) (M2C_FIELD(arg0, s32 *, 0x10) * 0x64) / (s32) M2C_FIELD(arg0, s32 *, 8);
    }
    return 0;
}

u32 keyRecRead(Seq800B *s) {
    u32 ret = 0xFFFF;
    if (s->data != NULL) {
        u32 f = s->flags;
        if (f & 0x20000000) {
            if (!(f & 0x10000000)) {
                if (f & 1) {
                    if (f & 0x40000000) {
                        s32 n = s->last + 1;
                        if (n >= s->count) {
                            s->idx = 0;
                        } else {
                            s->idx = n;
                        }
                    } else {
                        s->idx = 0;
                    }
                } else {
                    s->idx = 0;
                }
                s->wait = 0;
                s->val = 0xFFFF;
                s->flags |= 0x10000000;
            }
            if (s->wait != 0) {
                s->wait--;
                ret = s->val;
            } else {
                u32 d = s->data[s->idx];
                if (d != 0xFFFF) {
                    s->wait = d >> 16;
                    ret = (u16)d;
                    s->val = d;
                    s->idx++;
                    if (s->idx > s->count) {
                        s->idx = 0;
                    }
                }
            }
        }
    }
    return ret;
}

u32 inputMapMirror(Chr *s, Chr *arg1, s32 arg2) {
    s32 pad[2];
    s32 neg = 0;
    u32 ret = 0;
    s32 t = camGetAngleY(0);
    if (!(s->chrState & 0x10)) {
        if ((((t + arg1->angle) << 16) >> 16) < 0) {
            neg = 0;
        } else {
            neg = 1;
        }
        ret = inputMapButtons((u8 *)&saveData + s->index * 16 + 0x914, arg2);
        if (neg != 0) {
            arg2 = ret & ~3;
            if (ret & 2) arg2 |= 1;
            if (ret & 1) arg2 |= 2;
            ret = arg2;
        }
    }
    return ret;
}

void testCamGXProc(HSD_GObj *gobj, u32 unused1) {
    s32 pad[2];
    if (!(*(u16 *)((char *) gobj->user_data + 6) & 1)) {
        HSD_StateInvalidate(-1);
        if (HSD_CObjSetCurrent(gobj->hsd_obj) != 0) {
            gobjRunGXLinks(gobj, 7);
            HSD_CObjEndCurrent();
            primRender(gobj);
            HSD_LObjDeleteCurrentAll(0);
            HSD_FogSet(0);
        }
    }
}

void testLightGXProc(HSD_GObj *gobj, u32 pass) {
    u16 *p = gobj->user_data;
    if (pass == 0 && !(*p & 1)) {
        lobjAddCurrentAll(gobj->hsd_obj);
        HSD_CObjGetCurrent();
        HSD_LObjSetupInit();
    }
}

void objListClear(void) {
    u32 i;
    int k;

    objListCounts[0] = 0;
    objListCounts[1] = 0;
    objListCounts[2] = 0;
    objListCounts[3] = 0;
    for (i = 0; i < 4; i++) {
        s32 *row = objLists[i];
        for (k = 0; k < 256; k++) {
            row[k] = 0;
        }
    }
}

HSD_CObj *objListLoadCObj(HSD_CObjDesc *desc, HSD_WObjDesc *eye, HSD_WObjDesc *interest) {
    HSD_CObj *r;
    desc->eye_desc = eye;
    desc->interest_desc = interest;
    r = HSD_CObjLoadDesc(desc);
    if (objListCounts[0] < 0x80) {
        objLists[0][objListCounts[0]] = (s32) r;
        objListCounts[0]++;
    }
    return r;
}

HSD_LObj *objListLoadLObj(HSD_LObjDesc *desc) {
    HSD_LObj *lobj = HSD_LObjLoadDesc(desc);
    if (objListCounts[1] < 0x80) {
        objLists[1][objListCounts[1]] = (s32) lobj;
        objListCounts[1]++;
    }
    return lobj;
}

void lightDescSet(HSD_LObjDesc *desc, HSD_LObjDesc *next, HSD_WObjDesc *position, HSD_LightAttn *attn) {
    desc->next = next;
    desc->position = position;
    desc->u.attn = attn;
}

s32 objListLoadJObj(HSD_Joint *joint) {
    s32 r = (s32) HSD_JObjLoadJoint(joint);
    if (objListCounts[2] < 0x80) {
        objLists[2][objListCounts[2]] = r;
        objListCounts[2]++;
    }
    return r;
}

u8 testFrameWait(void) {
    s32 HSD_PadGetRawQueueCount();
    u8 r;

    if (dbgOptions[0] != 0) {
        HSD_PerfSetTotalTime();
    }
    if (dbgOptions[0] != 0) {
        HSD_PerfInitStat();
    }
    do {
        r = HSD_PadGetRawQueueCount();
    } while (r == 0);
    if (dbgOptions[0] != 0) {
        HSD_PerfSetStartTime();
    }
    hostUpdate();
    return r;
}

void testFrameStart(void) {
    s32 HSD_PadGetRawQueueCount();

    if (dbgOptions[0] != 0) {
        HSD_PerfSetTotalTime();
    }
    if (dbgOptions[0] != 0) {
        HSD_PerfInitStat();
    }
    while ((u8)HSD_PadGetRawQueueCount() == 0) {
    }
    if (dbgOptions[0] != 0) {
        HSD_PerfSetStartTime();
    }
    hostUpdate();
    padUpdate();
    frameDraw();
}

/* not in the game, but its string is; GUESS: name and code (an inline of that header without its usual "data") */
void testObjAllocCheck(HSD_ObjAllocData *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xCD, NULL);
    }
}
