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
#include <math.h>

static s32 jobjCountJoints;
static s32 jobjCountDObjs;
static s32 jobjCountMObjs;
static s32 jobjFindDepth;
static HSD_JObj *jobjFindNthResult;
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

void mtxGetAxis(MtxPtr m, u8 axis, Vec *out) {
    switch ((s32) axis) {
    case 'x':
    case 'X':
        out->x = m[0][0];
        out->y = m[1][0];
        out->z = m[2][0];
        return;
    case 'y':
    case 'Y':
        out->x = m[0][1];
        out->y = m[1][1];
        out->z = m[2][1];
        return;
    case 'z':
    case 'Z':
        out->x = m[0][2];
        out->y = m[1][2];
        out->z = m[2][2];
        return;
    }
}

void vecClamp(f32 *src, f32 *dst, f32 lo, f32 hi) {
    if (src[0] < lo) {
        dst[0] = lo;
    }
    if (src[1] < lo) {
        dst[1] = lo;
    }
    if (src[2] < lo) {
        dst[2] = lo;
    }
    if (src[0] > hi) {
        dst[0] = hi;
    }
    if (src[1] > hi) {
        dst[1] = hi;
    }
    if (src[2] > hi) {
        dst[2] = hi;
    }
}

void vecClampYZ(f32 *src, f32 *dst, f32 lo, f32 hi) {
    if (src[1] < lo) {
        dst[1] = lo;
    }
    if (src[2] < lo) {
        dst[2] = lo;
    }
    if (src[1] > hi) {
        dst[1] = hi;
    }
    if (src[2] > hi) {
        dst[2] = hi;
    }
}

void vecTruncDecimals(Vec *v, s32 decimals, Vec *out) {
    out->x = truncDecimals(decimals, v->x);
    out->y = truncDecimals(decimals, v->y);
    out->z = truncDecimals(decimals, v->z);
}

void mtxGetTrans(MtxPtr m, Vec *out) {
    out->x = m[0][3];
    out->y = m[1][3];
    out->z = m[2][3];
}

void mtxClearTrans(MtxPtr m) {
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
}

void mtxSetTransVec(Vec *v, MtxPtr m) {
    m[0][3] = v->x;
    m[1][3] = v->y;
    m[2][3] = v->z;
}

void mtxSetTrans(MtxPtr m, f32 x, f32 y, f32 z) {
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

void mtxCopyTrans(MtxPtr src, MtxPtr dst) {
    dst[0][3] = src[0][3];
    dst[1][3] = src[1][3];
    dst[2][3] = src[2][3];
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

void mtxSwapAxes(void *src, void *dst) {
    PSMTXConcat(src, mtxAxisSwap, dst);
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

f32 truncDecimals(u32 decimals, f32 value) {
    u32 i;
    f32 res;
    f64 tmp;
    if (decimals != 0U) {
        i = decimals - 1;
        if (i > 7U) {
            i = 7;
        }
        res = (f32) (s32) (value * truncScales[i][0]) * truncScales[i][1];
    } else {
        res = (f32) (s32) value;
    }
    return res;
}

void mtxMultVec(f32 *out, MtxPtr m, f32 *v) {
    if (0.0f == absBits(v[2]) + (absBits(v[0]) + absBits(v[1]))) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    PSMTXMultVec(m, (Vec *) v, (Vec *) out);
}

void mtxMultVecSR(f32 *out, MtxPtr m, f32 *v) {
    Mtx t;
    if (0.0f == absBits(v[2]) + (absBits(v[0]) + absBits(v[1]))) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    t[0][0] = m[0][0]; t[1][0] = m[1][0]; t[2][0] = m[2][0];
    t[0][1] = m[0][1]; t[1][1] = m[1][1]; t[2][1] = m[2][1];
    t[0][2] = m[0][2]; t[1][2] = m[1][2]; t[2][2] = m[2][2];
    t[2][3] = 0.0f; t[1][3] = 0.0f; t[0][3] = 0.0f;
    PSMTXMultVec(t, (Vec *) v, (Vec *) out);
}

s32 vecNormalize(f32 *dst, f32 *src, u8 axis) {
    f32 *x = &src[0];
    f32 *y;
    f32 *z;
    f32 *out = dst;
    f32 len;

    if (fabs_bits(src[0]) + fabs_bits(*(y = &src[1])) + fabs_bits(*(z = &src[2]))) {
        len = PSVECMag((Vec *) src);
        if (0.0f != len) {
            len = 1.0f / len;
            out[0] = *x * len;
            out[1] = *y * len;
            out[2] = *z * len;
        }
        return 1;
    }
    switch (axis) {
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

f32 vecGetYawDeg(Vec *v) {
    return 0.0054931640625f * (f32) mathAtan2(v->x, -v->z);
}

void vecDirToAngleDeg(f32 *angle, f32 *dir) {
    f32 y = dir[1];
    angle[1] = 0.0054931640625f * (f32) mathAtan2(dir[2], y);
    angle[0] = 0.0054931640625f * (f32) mathAtan2(dir[0], sqrtf(y * y + dir[2] * dir[2]));
    angle[2] = 0.0f;
    angle[3] = dir[3];
}

void vecAngleToDirDeg(f32 *out, f32 *in) {
    f32 *tbl = sinTable;
    s32 a = ((s32)(182.04445f * in[0]) + 2) >> 2;
    s32 b = ((s32)(182.04445f * in[1]) + 2) >> 2;
    f32 c = tbl[(a + 0x1000) & 0x3FFF];
    f32 d = tbl[a & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = c;
    if (fabs_bits(in[1]) > 90.0f) {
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

s32 jobjCountGet(s32 kind) {
    switch (kind) {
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

HSD_JObj *jobjFindNth(HSD_JObj *jobj, u32 index, s32 unused2) {
    if (jobj == NULL || jobjFindNthResult != NULL) {
        return jobjFindNthResult;
    }
    if (jobjFindNthResult == NULL && (u32)jobjCountJoints == index) {
        jobjFindNthResult = jobj;
        return jobj;
    }
    jobjCountJoints += 1;
    if ((jobj = (jobj == NULL) ? NULL : jobj->child) != NULL) {
        jobjFindDepth += 1;
        while (jobj != NULL) {
            jobjFindNth(jobj, index, unused2);
            jobj = (jobj == NULL) ? NULL : jobj->next;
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

void jobjCountTree(HSD_JObj *jobj, s32 mode) {

    if (jobj == NULL) return;
    jobjCountJoints += 1;
    switch (mode) {
    default:
        reportRefCount(jobj);
        break;
    case 1:
        if (ref_CNT(jobj) != 0) {
            reportRefCount(jobj);
        }
        break;
    case 2:
        countDObjs(jobj);
        break;
    case 3:
        countDObjs(jobj);
        break;
    case 0x10: {
        char buf[0x100] = "";
        s32 names;
        countDObjs(jobj);
        names = (s32) objFlagNames[0];
        strcatFlagNames((s32) buf, (s32 *) names, HSD_JObjGetFlags(jobj));
        break;
    }
    case 0xFF:
        countMObjs(jobj);
        break;
    }
    if ((jobj = HSD_JObjGetChild(jobj)) != NULL) {
        jobjFindDepth += 1;
        for (; jobj != NULL; jobj = HSD_JObjGetNext(jobj)) {
            jobjCountTree(jobj, mode);
        }
        jobjFindDepth -= 1;
    }
}

s32 gobjFreeList(u8 pLink) {
    s32 n = 0;
    HSD_GObj *v;
    while ((s32) (v = gobjPLinkHeads[pLink]) != 0) {
        HSD_GObjFree(v);
        n++;
    }
    return n;
}

s32 gobjFreeByClass(u16 classifier) {
    s32 n = 0;
    HSD_GObj *gobj;
    while ((s32) (gobj = gobjFind(classifier)) != 0) {
        HSD_GObjFree(gobj);
        n++;
    }
    return n;
}

void strcatFlagNames(s32 dst, s32 *names, u32 flags) {
    u8 i;
    u8 first = 0;
    u8 bit = 1;
    for (i = 0; i < 0x20; i++) {
        if (flags & bit) {
            if (first) {
                strcat((char *) dst, "|");
            }
            strcat((char *) dst, (void *)names[i]);
            first = 1;
        }
        bit <<= 1;
    }
}

void testMenuInit(TestMenu *p, void (*draw)(), s16 x, s16 y) {
    f32 f;
    p->x = x;
    p->y = y;
    p->work[0] = 0; p->work[1] = 0; p->work[2] = 0; p->work[3] = 0; p->work[5] = 0; p->work[4] = 0;
    p->work[6] = 0; p->work[7] = 0; p->work[8] = 0; p->work[9] = 0; p->work[10] = 0; p->work[11] = 0;
    p->work[12] = 0; p->work[13] = 0; p->work[14] = 0; p->work[15] = 0; p->work[16] = 0; p->work[17] = 0;
    p->work[18] = 0; p->work[19] = 0; p->work[20] = 0; p->work[21] = 0; p->work[22] = 0; p->work[23] = 0;
    p->work[24] = 0; p->work[25] = 0;
    f = 0.0f;
    p->floats[0] = f;
    p->floats[1] = f;
    p->floats[2] = f;
    p->floats[3] = f;
    p->work2[0] = 0; p->work2[1] = 0; p->work2[2] = 0; p->work2[3] = 0;
    p->work2[4] = 0; p->work2[5] = 0; p->work2[6] = 0; p->work2[7] = 0;
    p->draw = draw;
}

s32 padAdjustWrapV(s32 *value, s32 step, s32 count) {
    u32 flags = padAll.repeat;
    if (flags & 8) {
        *value -= step;
        if (count != 0 && *value < 0) {
            *value = count - 1;
        }
        return 1;
    }
    if (flags & 4) {
        *value += step;
        if (count != 0 && *value >= count) {
            *value = 0;
        }
        return 1;
    }
    return 0;
}

s32 padAdjustClampH(s32 *value, s32 step, s32 count) {
    u32 flags = padAll.repeat;
    if (flags & 1) {
        *value -= step;
        if (count != 0 && *value < 0) {
            *value = 0;
        }
        return 1;
    }
    if (flags & 2) {
        *value += step;
        if (count != 0 && *value >= count) {
            *value = count - 1;
        }
        return 1;
    }
    return 0;
}

s32 padAdjustWrapH(s32 *value, s32 step, s32 count) {
    u32 flags = padAll.repeat;
    if (flags & 1) {
        *value -= step;
        if (count != 0 && *value < 0) {
            *value = count - 1;
        }
        return 1;
    }
    if (flags & 2) {
        *value += step;
        if (count != 0 && *value >= count) {
            *value = 0;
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

s32 testMenuDraw(TestMenu *menu) {
    if (menu->draw != NULL) {
        menu->draw(menu);
        return 1;
    }
    return 0;
}

void fadeStart(s16 delay, u16 flags) {
    if (fadeCur != NULL) {
        if (flags & 0x400) {
            fadeCur->flags = flags & ~0x400;
        } else {
            fadeCur->flags = flags | 0x400;
        }
        fadeCur->done = 0;
        fadeCur->delay = delay;
        textFlagsAnd(-5);
    }
}

void fadeSetHold(s16 hold) {
    if (fadeCur != NULL) {
        fadeCur->hold = hold;
    }
}

/* Per-frame step that takes v3 to its target v2 in v0 frames. */
static inline void setEntryStep(FadeValue *e) {
    e->step = (e->target - e->value) / e->time;
}

void fadeTo(u32 channel, f32 target, f32 time) {
    if (fadeCur != NULL && channel < 4U && !(fadeCur->flags & 0x800)) {
        fadeCur->active &= ~(1 << channel);
        fadeCur->e[channel].target = target;
        fadeCur->e[channel].time = time;
        setEntryStep(&fadeCur->e[channel]);
        fadeCur->done &= ~(1 << channel);
    }
}

void fadeFromTo(u32 channel, f32 from, f32 target, f32 time) {
    if (fadeCur != NULL && channel < 4U && !(fadeCur->flags & 0x800)) {
        fadeCur->active &= ~(1 << channel);
        fadeCur->e[channel].value = from;
        fadeCur->e[channel].target = target;
        fadeCur->e[channel].time = time;
        setEntryStep(&fadeCur->e[channel]);
        fadeCur->done &= ~(1 << channel);
    }
}

void fadeSetLayer(u8 layer) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->layer = layer;
    }
}

void fadeSetFlags(s16 flags) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->flags = flags;
    }
}

void fadeFlagsOr(s16 flags) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->flags |= flags;
    }
}

void fadeFlagsAnd(s16 mask) {
    Fade *p = fadeCur;
    if (p != NULL) {
        p->flags &= mask;
    }
}

s32 fadeFlagsTest(u16 mask) {
    Fade *p = fadeCur;
    if (p != NULL) {
        return p->flags & mask;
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

s32 fadeTask(Fade *obj, u32 msg) {
    int i, done;
    if (msg != 0) {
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
            obj->e[i].time = obj->e[i].step = obj->e[i].target = obj->e[i].value = 0.0f;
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
                    if (obj->e[i].time > 0.0f) {
                        obj->e[i].value += obj->e[i].step;
                        obj->e[i].time -= 1.0f;
                        if (obj->e[i].time <= 0.0f) {
                            obj->e[i].value = obj->e[i].target;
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
                spriteCurSetRotZ(obj->e[2].value);
            }
            if (obj->flags & 0x20) {
                spriteCurSetScale(obj->e[3].value);
            }
        }
        spriteCurSetAlpha(obj->e[0].value);
        spriteCurSetRGB(obj->e[1].value, obj->e[1].value, obj->e[1].value);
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

void testCamSetTarget(FightCam *cam, f32 *pos) {
    cam->at.x = pos[0];
    cam->at.y = pos[1];
    cam->at.z = pos[2];
}

void testCamControl(FightCam *camera, s32 flags) {
    FightCam *cam = camera;
    if (flags & 1) {
        if (!(padStates[0].held & 0x10)) {
            fightCamOrbit(cam, padStates[0].stickX, padStates[0].stickY);
        } else {
            fightCamPan(cam, 0.5 * padStates[0].stickX, 0.5 * padStates[0].stickY);
        }
        if (!(flags & 0x10)) {
            fightCamDolly(cam, 0.0f, padStates[0].analogR + padStates[1].analogR - padStates[0].analogL - padStates[1].analogL);
        }
    } else {
        if (!(padStates[0].held & 0x10)) {
            fightCamOrbit(cam, padStates[0].subStickX, padStates[0].subStickY);
        } else {
            fightCamPan(cam, 0.5 * padStates[0].subStickX, 0.5 * padStates[0].subStickY);
        }
        if (!(flags & 0x10)) {
            fightCamDolly(cam, 0.0f, padStates[0].analogR + padStates[1].analogR - padStates[0].analogL - padStates[1].analogL);
        }
    }
}

/* Texture viewer (debug menu) */


s32 testTxgTask(TexTest *obj, u32 taskMsg) {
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
    TxgEntry *info;
    s32 file;
    f32 s0, t0, s1, t1;

    if (taskMsg != 0) {
        if (taskMsg & 1) {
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
        tex = (u32 *) texIdFind(*no);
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
            info = (TxgEntry *) texIdGetTexture(*no, *idx);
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
                if (info->count <= *pal) {
                    dbgPrintfColor(0xFF0000FF, "%d ", info->count);
                } else {
                    dbgPrintf("%d ", info->count);
                }
                if (*lod != 0 && info->paletteCount <= *lod) {
                    dbgPrintfColor(0xFF0000FF, "%d", info->paletteCount);
                } else {
                    dbgPrintf("%d", info->paletteCount);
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
                } while ((u32 *) texIdFind(*no) == NULL);
            }
            if (padAll.repeat & 0x400) {
                do {
                    (*no)++;
                } while ((u32 *) texIdFind(*no) == NULL);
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

void keyRecClear(KeyRec *rec) {
    rec->data = 0;
    rec->size = 0;
    rec->flags = 0;
    rec->total = 0;
    rec->pos = 0;
    rec->count = 0;
    rec->value = 0xFFFF;
}

void keyRecAlloc(KeyRec *rec, s32 size, u32 flags, s32 alloc) {
    if (alloc != 0) {
        rec->data = (u32 *)heapAlloc(&mainHeap, size + 4);
        rec->size = size / 4;
    }
    rec->flags = flags;
    rec->total = 0;
    rec->pos = 0;
    rec->count = 0;
    rec->value = 0xFFFF;
}

void keyRecFlagsAnd(KeyRec *rec, s32 mask) {
    rec->flags &= mask;
}

/* A run is stored as its repeat count and its value. */
static inline u32 packRun(u32 count, u32 value) {
    value |= count << 16;
    return value;
}

s32 keyRecWrite(KeyRec *rec, u16 val) {
    s32 ret;
    if (!(rec->flags & 0x80000000)) {
        if (!(rec->flags & 2)) {
            if (val & 0x3A7F) {
                rec->flags |= 0x80000000;
            }
        } else {
            rec->flags |= 0x80000000;
        }
        rec->value = val;
        rec->count = 0;
        rec->total = 1;
        rec->pos = 0;
        return 0;
    }
    if (rec->pos >= rec->size) {
        if (rec->flags & 1) {
            rec->flags |= 0x40000000;
            rec->pos = 0;
            ret = 1;
        } else {
            rec->data[rec->size] = 0xFFFF;
            rec->count = 0;
            rec->value = 0xFFFF;
            rec->flags |= 0x20000000;
            return -1;
        }
    } else {
        ret = 0;
    }
    if (val == rec->value) {
        if (rec->count < 0xFFFF) {
            rec->count++;
        } else {
            if (rec->flags & 0x40000000) {
                rec->total -= (rec->data[rec->pos] >> 16) + 1;
            }
            rec->data[rec->pos] = packRun(rec->count, val);
            rec->count = 0;
            rec->pos++;
        }
    } else {
        u32 run;
        if (rec->flags & 0x40000000) {
            rec->total -= (rec->data[rec->pos] >> 16) + 1;
        }
        run = rec->value;
        run |= (rec->count << 16) & 0xFFFF0000;
        rec->data[rec->pos] = run;
        rec->count = 0;
        rec->pos++;
        rec->value = val;
    }
    rec->total++;
    return ret;
}

s32 keyRecFinish(KeyRec *rec) {
    if (rec->flags & 0x20000000) {
        return rec->total;
    }
    if (rec->pos < rec->size) {
        if (rec->flags & 0x40000000) {
            rec->total -= (rec->data[rec->pos] >> 16) + 1;
        }
        rec->data[rec->pos] = packRun(rec->count, rec->value);
        rec->pos++;
        if (rec->flags & 0x40000000) {
            rec->total -= (rec->data[rec->pos] >> 16) + 1;
        }
    }
    rec->data[rec->pos] = 0xFFFF;
    rec->count = 0;
    rec->value = 0xFFFF;
    rec->flags |= 0x20000000;
    return rec->total;
}

s32 keyRecGetPercent(KeyRec *rec, s32 kind) {
    if (!(rec->flags & 0x40000000)) {
        if (kind == 1) {
            return rec->total * 100 / rec->pos;
        }
        if (kind != 0) {
            return rec->total * 100 / rec->size;
        }
        return rec->pos * 100 / rec->size;
    }
    return 0;
}

u32 keyRecRead(KeyRec *rec) {
    u32 ret = 0xFFFF;
    if (rec->data != NULL) {
        u32 f = rec->flags;
        if (f & 0x20000000) {
            if (!(f & 0x10000000)) {
                if (f & 1) {
                    if (f & 0x40000000) {
                        s32 n = rec->pos + 1;
                        if (n >= rec->size) {
                            rec->total = 0;
                        } else {
                            rec->total = n;
                        }
                    } else {
                        rec->total = 0;
                    }
                } else {
                    rec->total = 0;
                }
                rec->count = 0;
                rec->value = 0xFFFF;
                rec->flags |= 0x10000000;
            }
            if (rec->count != 0) {
                rec->count--;
                ret = rec->value;
            } else {
                u32 d = rec->data[rec->total];
                if (d != 0xFFFF) {
                    rec->count = d >> 16;
                    ret = (u16)d;
                    rec->value = d;
                    rec->total++;
                    if (rec->total > rec->size) {
                        rec->total = 0;
                    }
                }
            }
        }
    }
    return ret;
}

u32 inputMapMirror(Chr *s, Chr *chr, s32 buttons) {
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    s32 neg = 0;
    u32 ret = 0;
    s32 t = camGetAngleY(0);
    if (!(s->chrState & 0x10)) {
        if ((((t + chr->angle) << 16) >> 16) < 0) {
            neg = 0;
        } else {
            neg = 1;
        }
        ret = inputMapButtons(saveData.padMaps[s->index], buttons);
        if (neg != 0) {
            buttons = ret & ~3;
            if (ret & 2) buttons |= 1;
            if (ret & 1) buttons |= 2;
            ret = buttons;
        }
    }
    return ret;
}

void testCamGXProc(HSD_GObj *gobj, u32 unused1) {
    if (!(((TestCam *) HSD_GObjGetUserData(gobj))->flags & 1)) {
        HSD_StateInvalidate(-1);
        if (HSD_CObjSetCurrent(HSD_GObjGetHSDObj(gobj)) != 0) {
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
        HSD_LObjSetupInit(HSD_CObjGetCurrent());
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

    if (dbgOptions.debug != 0) {
        HSD_PerfSetTotalTime();
    }
    if (dbgOptions.debug != 0) {
        HSD_PerfInitStat();
    }
    do {
        r = HSD_PadGetRawQueueCount();
    } while (r == 0);
    if (dbgOptions.debug != 0) {
        HSD_PerfSetStartTime();
    }
    hostUpdate();
    return r;
}

void testFrameStart(void) {
    s32 HSD_PadGetRawQueueCount();

    if (dbgOptions.debug != 0) {
        HSD_PerfSetTotalTime();
    }
    if (dbgOptions.debug != 0) {
        HSD_PerfInitStat();
    }
    while ((u8)HSD_PadGetRawQueueCount() == 0) {
    }
    if (dbgOptions.debug != 0) {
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
