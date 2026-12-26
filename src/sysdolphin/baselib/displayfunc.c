/* 0x8014DDDC-0x8014F034. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

/* A joint whose translucent or cut-out shapes are drawn after the opaque ones. */
typedef struct HSD_ZList {
    /* 0x00 */ Mtx pmtx;
    /* 0x30 */ MtxPtr vmtx;
    /* 0x34 */ HSD_JObj *jobj;
    /* 0x38 */ u32 rendermode;
    /* 0x3C */ struct HSD_ZList *next_texedge;
    /* 0x40 */ struct HSD_ZList *next_xlu;
    /* 0x44 */ struct HSD_ZList *next;
} HSD_ZList;

static HSD_ObjAllocData zlistAllocData;
static HSD_JObjSPtclCallback jobjSPtclCallback;
static s32 zlistEnabled;
static s32 zlistSortEnabled;
static HSD_ZList *zlistTop;
static HSD_ZList *zlistTexEdgeTop;
static s32 zlistTexEdgeCount;
static HSD_ZList *zlistXluTop;
static s32 zlistXluCount;
static HSD_ZList **zlistBottom = &zlistTop;
static HSD_ZList **zlistTexEdgeBottom = &zlistTexEdgeTop;
static HSD_ZList **zlistXluBottom = &zlistXluTop;

void HSD_ZListInitAllocData(void) {
    HSD_ObjAllocInit(&zlistAllocData, sizeof(HSD_ZList), 4);
}

void HSD_StateInitDirect(s32 arg0, s32 arg1) {
    HSD_ClearVtxDesc();
    GXSetVtxAttrFmt(arg0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(arg0, 0xB, 1, 5, 0);
    HSD_StateInitTev();
    HSD_SetupRenderMode(arg1 | 0x28000000);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetCurrentMtx(0);
}

static inline f32 sqrt_inl(f32 d) {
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

static inline f32 mtx_col_len(Mtx m, s32 col) {
    return sqrt_inl(m[2][col] * m[2][col] + (m[1][col] * m[1][col] + m[0][col] * m[0][col]));
}

static Vec billboardAxisV = { 0.0f, 0.0f, 1.0f };
static Vec billboardAxisH = { 0.0f, 1.0f, 0.0f };
static Vec billboardAxis = { 0.0f, 0.0f, 1.0f };

void mkVBillBoardMtx(HSD_JObj *jobj, Mtx mtx, Mtx pmtx) {
    Vec pos;
    Vec ax;
    Vec ay;
    Vec az;
    f32 a, b;
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    ay.x = mtx[0][1];
    ay.y = mtx[1][1];
    ay.z = mtx[2][1];
    a = mtx_col_len(mtx, 0);
    b = mtx_col_len(mtx, 2);
    if (jobj->flags & 0x2000) {
        PSVECCrossProduct(&pos, &ay, &ax);
    } else {
        PSVECCrossProduct(&ay, &billboardAxisV, &ax);
    }
    PSVECCrossProduct(&ax, &ay, &az);
    a /= PSVECMag(&ax);
    b /= PSVECMag(&az);
    pmtx[0][0] = a * ax.x;
    pmtx[1][0] = a * ax.y;
    pmtx[2][0] = a * ax.z;
    pmtx[0][1] = ay.x;
    pmtx[1][1] = ay.y;
    pmtx[2][1] = ay.z;
    pmtx[0][2] = b * az.x;
    pmtx[1][2] = b * az.y;
    pmtx[2][2] = b * az.z;
    pmtx[0][3] = pos.x;
    pmtx[1][3] = pos.y;
    pmtx[2][3] = pos.z;
}

void mkHBillBoardMtx(HSD_JObj *jobj, Mtx mtx, Mtx pmtx) {
    Vec pos;
    Vec ax;
    Vec ay;
    Vec az;
    Vec up;
    f32 a, b;
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    ax.x = mtx[0][0];
    ax.y = mtx[1][0];
    ax.z = mtx[2][0];
    a = mtx_col_len(mtx, 1);
    b = mtx_col_len(mtx, 2);
    if (jobj->flags & 0x2000) {
        up.y = sqrt_inl(pos.x * pos.x + pos.z * pos.z);
        up.x = pos.x * (-pos.y / up.y);
        up.z = pos.z * (-pos.y / up.y);
        PSVECCrossProduct(&ax, &up, &az);
    } else {
        PSVECCrossProduct(&ax, &billboardAxisH, &az);
    }
    PSVECCrossProduct(&az, &ax, &ay);
    a /= PSVECMag(&ay);
    b /= PSVECMag(&az);
    pmtx[0][0] = ax.x;
    pmtx[1][0] = ax.y;
    pmtx[2][0] = ax.z;
    pmtx[0][1] = a * ay.x;
    pmtx[1][1] = a * ay.y;
    pmtx[2][1] = a * ay.z;
    pmtx[0][2] = b * az.x;
    pmtx[1][2] = b * az.y;
    pmtx[2][2] = b * az.z;
    pmtx[0][3] = pos.x;
    pmtx[1][3] = pos.y;
    pmtx[2][3] = pos.z;
}

void mkBillBoardMtx(HSD_JObj *jobj, Mtx mtx, Mtx pmtx) {
    Vec ax;
    Vec ay;
    Vec pos;
    Vec *az;
    f32 a, b, c;
    a = mtx_col_len(mtx, 0);
    b = mtx_col_len(mtx, 2);
    ay.x = mtx[0][1];
    ay.y = mtx[1][1];
    ay.z = mtx[2][1];
    c = PSVECMag(&ay);
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    if (jobj->flags & 0x2000) {
        PSVECCrossProduct(&pos, &ay, &ax);
        PSVECCrossProduct(&ax, &pos, &ay);
        az = &pos;
        b /= -PSVECMag(az);
    } else {
        PSVECCrossProduct(&ay, &billboardAxis, &ax);
        PSVECCrossProduct(&billboardAxis, &ax, &ay);
        az = &billboardAxis;
        b /= PSVECMag(az);
    }
    a /= PSVECMag(&ax);
    c /= PSVECMag(&ay);
    pmtx[0][0] = a * ax.x;
    pmtx[1][0] = a * ax.y;
    pmtx[2][0] = a * ax.z;
    pmtx[0][1] = c * ay.x;
    pmtx[1][1] = c * ay.y;
    pmtx[2][1] = c * ay.z;
    pmtx[0][2] = b * az->x;
    pmtx[1][2] = b * az->y;
    pmtx[2][2] = b * az->z;
    pmtx[0][3] = pos.x;
    pmtx[1][3] = pos.y;
    pmtx[2][3] = pos.z;
}

void HSD_JObjMakePositionMtx(HSD_JObj *jobj, Mtx vmtx, Mtx pmtx) {
    Mtx m;
    Mtx r;
    Mtx q;
    f32 b, a;
    if (jobj->flags & 0xE00) {
        PSMTXConcat(vmtx, jobj->mtx, m);
        switch (jobj->flags & 0xE00) {
        case 0x200:
            mkBillBoardMtx(jobj, m, pmtx);
            return;
        case 0x400:
            mkVBillBoardMtx(jobj, m, pmtx);
            return;
        case 0x600:
            mkHBillBoardMtx(jobj, m, pmtx);
            return;
        case 0x800:
            a = dispSqrtf(m[1][0] * m[1][0] + m[0][0] * m[0][0] + m[2][0] * m[2][0]);
            b = dispSqrtf(m[1][1] * m[1][1] + m[0][1] * m[0][1] + m[2][1] * m[2][1]);
            PSMTXScale(r, a, b, dispSqrtf(m[1][2] * m[1][2] + m[0][2] * m[0][2] + m[2][2] * m[2][2]));
            PSMTXRotRad(q, 0x7A, jobj->rotate.z);
            q[0][3] = m[0][3];
            q[1][3] = m[1][3];
            q[2][3] = m[2][3];
            PSMTXConcat(q, r, pmtx);
            return;
        default:
            HSD_Panic("displayfunc.c", 0x142, "unkown type of billboard.\n");
            return;
        }
    } else {
        PSMTXConcat(vmtx, jobj->mtx, pmtx);
    }
}

f32 dispSqrtf(f32 d) {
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

static inline HSD_JObj *HSD_JObjFindSkeleton(HSD_JObj *jobj) {
    if (jobj == NULL) {
        __assert("displayfunc.c", 0x156, "jobj");
    }
    while (jobj != NULL) {
        if (jobj->flags & 3) {
            return jobj;
        }
        jobj = jobj->parent;
    }
    return NULL;
}

MtxPtr _HSD_mkEnvelopeModelNodeMtx(HSD_JObj *jobj, Mtx mtx) {
    Mtx tmp;
    HSD_JObj *skel;
    if (jobj->flags & 2) {
        return NULL;
    }
    skel = HSD_JObjFindSkeleton(jobj);
    if (skel == NULL) {
        __assert("displayfunc.c", 0x1A6, "x");
    }
    if (skel == jobj) {
        PSMTXInverse(skel->envelopemtx, mtx);
    } else if (skel->flags & 2) {
        HSD_MtxInverseConcat(skel->mtx, jobj->mtx, mtx);
    } else {
        PSMTXConcat(skel->mtx, skel->envelopemtx, tmp);
        HSD_MtxInverseConcat(tmp, jobj->mtx, mtx);
    }
    return mtx;
}

/* jobj.h inlines, with this file's copies of the header's strings */
static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    BOOL result;
    if (jobj == NULL) {
        __assert("jobj.h", 0x232, "jobj");
    }
    result = FALSE;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        result = TRUE;
    }
    return result;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj != NULL && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

void HSD_JObjDispSub(HSD_JObj *jobj, Mtx vmtx, Mtx pmtx, s32 trsp_mask, u32 rendermode) {
    HSD_DObj *dobj;
    s32 mask;
    HSD_JObjSetCurrent(jobj);
    mask = trsp_mask << 1;
    if (!(rendermode & 0x4000000) && (jobj->flags & 0x10000)) {
        HSD_LObjSetupSpecularInit(pmtx);
    }
    HSD_PObjClearMtxMark(0, 0);
    for (dobj = jobj->u.dobj; dobj != NULL; dobj = dobj->next) {
        if (!(dobj->flags & 1) && (dobj->flags & mask)) {
            HSD_DObjSetCurrent(dobj);
            HSD_DOBJ_METHOD(dobj)->disp(dobj, vmtx, pmtx, rendermode);
        }
    }
    HSD_DObjSetCurrent(NULL);
    HSD_JObjSetCurrent(NULL);
}

void HSD_JObjDispDObj(HSD_JObj *jobj, MtxPtr vmtx, u32 flags, u32 rendermode) {
    Mtx pmtx;
    s32 pad[3];
    u32 trsp;
    if (!(jobj->flags & 0x10) && (trsp = jobj->flags & (flags << 18))) {
        HSD_JObjSetupMatrix(jobj);
        if (vmtx == NULL) {
            vmtx = HSD_CObjGetCurrent()->view_mtx;
        }
        HSD_JOBJ_METHOD(jobj)->make_pmtx(jobj, vmtx, pmtx);
        if (trsp & 0x40000) {
            HSD_JOBJ_METHOD(jobj)->disp(jobj, vmtx, pmtx, 1, rendermode);
        }
        if (zlistEnabled == 0) {
            if (trsp & 0x100000) {
                HSD_JOBJ_METHOD(jobj)->disp(jobj, vmtx, pmtx, 4, rendermode);
            }
            if (trsp & 0x80000) {
                HSD_JOBJ_METHOD(jobj)->disp(jobj, vmtx, pmtx, 2, rendermode);
            }
        } else if (trsp & 0x180000) {
            HSD_ZList *zlist = HSD_ObjAlloc(&zlistAllocData);
            MtxPtr dst;
            memset(&zlist->vmtx, 0, sizeof(HSD_ZList) - sizeof(Mtx));
            dst = zlist->pmtx; /* needs dst: the call sets r4 first */
            PSMTXCopy(pmtx, dst);
            if (vmtx != NULL) {
                zlist->vmtx = HSD_MtxAlloc();
                PSMTXCopy(vmtx, zlist->vmtx);
            }
            zlist->jobj = jobj;
            zlist->rendermode = rendermode;
            *zlistBottom = zlist;
            zlistBottom = &zlist->next;
            if (trsp & 0x100000) {
                *zlistTexEdgeBottom = zlist;
                zlistTexEdgeBottom = &zlist->next_texedge;
                zlistTexEdgeCount++;
            }
            if (trsp & 0x80000) {
                *zlistXluBottom = zlist;
                zlistXluBottom = &zlist->next_xlu;
                zlistXluCount++;
            }
        }
    }
}

/* next is the offset of the link the list uses. */
#define ZLIST_NEXT(zlist) (*(HSD_ZList **) ((u8 *) (zlist) + next))

HSD_ZList *zlist_sort(HSD_ZList *list, s32 nb, s32 next) {
    s32 half;
    s32 i;
    HSD_ZList **tail;
    HSD_ZList *a;
    s32 rest;
    HSD_ZList *b;
    HSD_ZList *p;

    if (nb <= 1) {
        if (list != NULL) {
            ZLIST_NEXT(list) = NULL;
        }
        return list;
    }
    half = nb / 2;
    rest = nb - half;
    p = list;
    for (i = 0; i < half; i++) {
        p = ZLIST_NEXT(p);
    }
    a = zlist_sort(list, half, next);
    b = zlist_sort(p, rest, next);
    list = NULL;
    tail = &list;
    while (a != NULL && b != NULL) {
        if (a->pmtx[2][3] <= b->pmtx[2][3]) {
            *tail = a;
            a = ZLIST_NEXT(a);
        } else {
            *tail = b;
            b = ZLIST_NEXT(b);
        }
        tail = &ZLIST_NEXT(*tail);
    }
    if (a != NULL) {
        *tail = a;
    } else if (b != NULL) {
        *tail = b;
    }
    return list;
}

void _HSD_ZListSort(void) {
    if (zlistSortEnabled != 0) {
        zlistTexEdgeTop = zlist_sort(zlistTexEdgeTop, zlistTexEdgeCount, (s32) &((HSD_ZList *) 0)->next_texedge);
        zlistXluTop = zlist_sort(zlistXluTop, zlistXluCount, (s32) &((HSD_ZList *) 0)->next_xlu);
    }
}

void _HSD_ZListDisp(void) {
    s32 pad[2];
    MtxPtr vmtx = HSD_CObjGetCurrent()->view_mtx;
    HSD_ZList *te;
    HSD_ZList *xlu;
    for (te = zlistTexEdgeTop; te != NULL; te = te->next_texedge) {
        HSD_JOBJ_METHOD(te->jobj)->disp(te->jobj, te->vmtx != NULL ? te->vmtx : vmtx, te->pmtx, 4, te->rendermode);
    }
    for (xlu = zlistXluTop; xlu != NULL; xlu = xlu->next_xlu) {
        HSD_JOBJ_METHOD(xlu->jobj)->disp(xlu->jobj, xlu->vmtx != NULL ? xlu->vmtx : vmtx, xlu->pmtx, 2, xlu->rendermode);
    }
    _HSD_ZListClear();
}

#pragma push
#pragma dont_inline off
void _HSD_ZListClear(void) {
    HSD_ZList *zlist = zlistTop;
    HSD_ZList *next;
    while (zlist != NULL) {
        next = zlist->next;
        if (zlist->vmtx != NULL) {
            HSD_MtxFree(zlist->vmtx);
        }
        HSD_ObjFree(&zlistAllocData, zlist);
        zlist = next;
    }
    zlistTop = NULL;
    zlistBottom = &zlistTop;
    zlistTexEdgeTop = NULL;
    zlistTexEdgeBottom = &zlistTexEdgeTop;
    zlistTexEdgeCount = 0;
    zlistXluTop = NULL;
    zlistXluBottom = &zlistXluTop;
    zlistXluCount = 0;
}
#pragma pop

void zlistSetMode(s32 arg0, s32 arg1) {
    zlistEnabled = arg0;
    zlistSortEnabled = arg1;
}

static inline BOOL HSD_JObjHasDObj(HSD_JObj *jobj) {
    if (jobj->flags & 0x4020) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL HSD_JObjHasPtcl(HSD_JObj *jobj) {
    if (jobj->flags & 0x20) {
        return TRUE;
    }
    return FALSE;
}

static inline void HSD_JObjDispPtcl(HSD_JObj *jobj) {
    HSD_PtclDesc *ptcl;

    if (jobjSPtclCallback != NULL) {
        for (ptcl = jobj->u.ptcl; ptcl != NULL; ptcl = ptcl->next) {
            if (ptcl->flags & 0x80000000) {
                s32 bank = ptcl->flags & 0x3F;
                s32 offset = (ptcl->flags & 0x3FFFFFC0) >> 6;
                jobjSPtclCallback(0, bank, offset, jobj);
            }
            ptcl->flags &= 0x7FFFFFFF;
        }
    }
}

void HSD_JObjDisp(HSD_JObj *jobj, Mtx vmtx, u32 flags, u32 rendermode) {
    if (jobj != NULL) {
        if (HSD_JObjHasDObj(jobj)) {
            HSD_JObjDispDObj(jobj, vmtx, flags, rendermode);
        } else if (HSD_JObjHasPtcl(jobj)) {
            HSD_JObjDispPtcl(jobj);
        }
    }
}

void HSD_JObjSetSPtclCallback(HSD_JObjSPtclCallback cb) {
    jobjSPtclCallback = cb;
}

/* Nothing in the game uses this table; GUESS: that it belongs to this file, and its type. */
s32 displayfuncUnusedTable[36] = {
    0, 0, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};
